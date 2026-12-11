/* Optional local CSI camera. Capture, JPEG and HTTP never run on the LVGL task.
 * Sensor frames and the bounded latest JPEG live in PSRAM; no SD card is needed.
 * HTTP 8081: snapshot/info, HTTP 8082: up to two concurrent MJPEG viewers.
 * Scan mode (QR codes) runs the same capture without sharing: a half-size preview
 * for the screen and quirc decoding of the full 800 x 640 frame, both in PSRAM.
 */
#include "panel_camera.h"
#include "app_settings.h"
#include "wifi_mgr.h"
#include "board.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/idf_additions.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_http_server.h"

static SemaphoreHandle_t s_lock;
static panel_camera_status_t s_status;
static TaskHandle_t s_task;
static unsigned s_revision;
typedef struct { bool enabled, rotate, mirror, scan; uint8_t size, fps, quality; } cam_config_t;
static cam_config_t s_cfg;
/* Scan mode. Preview buffers are allocated once and never freed, so the screen can
 * keep showing one while a capture session stops or restarts. */
#define PREVIEW_W 400
#define PREVIEW_H 320
static bool s_scan_on;
static uint16_t *s_prev[2];
static int s_prev_front = -1;
static uint32_t s_prev_seq, s_scan_seq;
static char s_scan_text[256];
bool panel_camera_supported(void) {
#if BOARD_HAS_PANEL_CAMERA
    return true;
#else
    return false;
#endif
}
void panel_camera_get(panel_camera_status_t *out)
{
    if (!s_lock) { memset(out, 0, sizeof(*out)); return; }
    xSemaphoreTake(s_lock, portMAX_DELAY); *out = s_status; xSemaphoreGive(s_lock);
}
bool panel_camera_scan(bool on)
{
    if (!s_lock || !panel_camera_supported()) return false;
    if (on && !s_prev[0]) {
        for (int i = 0; i < 2; i++)
            if (!s_prev[i]) s_prev[i] = heap_caps_calloc(PREVIEW_W * PREVIEW_H, 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (!s_prev[0] || !s_prev[1]) return false;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    if (s_scan_on != on) {
        s_scan_on = on; s_cfg.scan = on; s_revision++;
        if (on) { s_prev_front = -1; s_scan_text[0] = 0; }
    }
    xSemaphoreGive(s_lock);
    if (s_task) xTaskNotifyGive(s_task);
    return true;
}
bool panel_camera_scan_preview(const uint16_t **buf, int *w, int *h, uint32_t *seq)
{
    if (!s_lock) return false;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    bool ok = s_prev_front >= 0 && s_prev_seq != *seq;
    if (ok) { *buf = s_prev[s_prev_front]; *w = PREVIEW_W; *h = PREVIEW_H; *seq = s_prev_seq; }
    xSemaphoreGive(s_lock);
    return ok;
}
bool panel_camera_scan_result(char *out, size_t cap, uint32_t *seq)
{
    if (!s_lock) return false;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    bool ok = s_scan_seq != *seq && s_scan_text[0];
    if (ok) { strlcpy(out, s_scan_text, cap); *seq = s_scan_seq; }
    xSemaphoreGive(s_lock);
    return ok;
}
void panel_camera_scan_inject(const char *text)   /* test hook: as if the camera had read text */
{
    if (!s_lock) return;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    strlcpy(s_scan_text, text, sizeof(s_scan_text)); s_scan_seq++;
    xSemaphoreGive(s_lock);
}
void panel_camera_urls(char *snapshot, size_t nc, char *stream, size_t ns)
{
    esp_netif_ip_info_t ip;
    if (wifi_mgr_ip(&ip)) {
        snprintf(snapshot, nc, "http://" IPSTR ":8081/snapshot.jpg", IP2STR(&ip.ip));
        snprintf(stream, ns, "http://" IPSTR ":8082/stream", IP2STR(&ip.ip));
    } else { if (nc) snapshot[0] = 0; if (ns) stream[0] = 0; }
}

#if BOARD_HAS_PANEL_CAMERA
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/videodev2.h>
#include "esp_video_init.h"
#include "esp_video_device.h"
#include "esp_video_ioctl.h"
#include "driver/jpeg_encode.h"
#include "bsp/esp-bsp.h"
#include "quirc.h"

#define JPEG_MAX (1024 * 1024)
#define QR_STACK (24 * 1024)   /* quirc_decode keeps a ~9 KB datastream on the stack */
static const char *TAG = "panel_cam";
static uint8_t *s_jpeg;
static size_t s_len;
static uint32_t s_frame;
static bool s_serving;
static unsigned s_clients;
static httpd_handle_t s_http, s_stream;

static bool current(unsigned rev)
{
    xSemaphoreTake(s_lock, portMAX_DELAY); bool same = s_revision == rev; xSemaphoreGive(s_lock); return same;
}
static void state(panel_cam_state_t st, const char *error)
{
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_status.state = st;
    strlcpy(s_status.error, error ? error : "", sizeof(s_status.error));
    xSemaphoreGive(s_lock);
}
/* Decode every QR code in q's current image; returns true and the first payload. */
typedef struct { struct quirc_code code; struct quirc_data data; } qr_work_t;
static bool qr_decode(struct quirc *q, qr_work_t *wk, char *out, size_t cap)
{
    int n = quirc_count(q);
    for (int i = 0; i < n; i++) {
        quirc_extract(q, i, &wk->code);
        quirc_decode_error_t e = quirc_decode(&wk->code, &wk->data);
        if (e == QUIRC_ERROR_DATA_ECC) { quirc_flip(&wk->code); e = quirc_decode(&wk->code, &wk->data); }
        if (e != QUIRC_SUCCESS || wk->data.payload_len <= 0) continue;
        size_t len = (size_t)wk->data.payload_len < cap - 1 ? (size_t)wk->data.payload_len : cap - 1;
        memcpy(out, wk->data.payload, len); out[len] = 0;
        return true;
    }
    return false;
}
static uint8_t *copy_jpeg(size_t *len, uint32_t *frame)
{
    xSemaphoreTake(s_lock, portMAX_DELAY);
    uint8_t *p = s_serving && s_len ? heap_caps_malloc(s_len, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) : NULL;
    if (p) { *len = s_len; memcpy(p, s_jpeg, s_len); if (frame) *frame = s_frame; }
    xSemaphoreGive(s_lock);
    return p;
}
static esp_err_t snapshot_handler(httpd_req_t *req)
{
    size_t n = 0; uint8_t *p = copy_jpeg(&n, NULL);
    if (!p) { httpd_resp_set_status(req, "503 Service Unavailable"); return httpd_resp_sendstr(req, "Camera not ready"); }
    httpd_resp_set_type(req, "image/jpeg");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    esp_err_t e = httpd_resp_send(req, (const char *)p, n); free(p); return e;
}
static esp_err_t info_handler(httpd_req_t *req)
{
    panel_camera_status_t st; panel_camera_get(&st);
    char b[220]; snprintf(b, sizeof(b), "{\"state\":%d,\"width\":%u,\"height\":%u,\"frames\":%lu,\"fps\":%.2f,\"jpeg_bytes\":%lu}",
        st.state, st.width, st.height, (unsigned long)st.frames, st.fps, (unsigned long)st.jpeg_bytes);
    httpd_resp_set_type(req, "application/json"); return httpd_resp_sendstr(req, b);
}
static esp_err_t stream_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "multipart/x-mixed-replace;boundary=panel-frame");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    uint32_t last = 0; esp_err_t err = ESP_OK;
    int64_t last_sent = esp_timer_get_time();
    for (;;) {
        xSemaphoreTake(s_lock, portMAX_DELAY); bool running = s_serving; uint32_t frame = s_frame; xSemaphoreGive(s_lock);
        if (!running || esp_timer_get_time() - last_sent > 6000000) break;
        if (frame == last) { vTaskDelay(pdMS_TO_TICKS(20)); continue; }
        size_t n = 0; uint8_t *p = copy_jpeg(&n, &last);
        if (!p) { vTaskDelay(pdMS_TO_TICKS(20)); continue; }
        char header[120]; int hn = snprintf(header, sizeof(header), "--panel-frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", (unsigned)n);
        err = httpd_resp_send_chunk(req, header, hn);
        if (err == ESP_OK) err = httpd_resp_send_chunk(req, (const char *)p, n);
        free(p);
        if (err == ESP_OK) err = httpd_resp_send_chunk(req, "\r\n", 2);
        if (err != ESP_OK) break;
        last_sent = esp_timer_get_time();
    }
    if (err == ESP_OK) err = httpd_resp_send_chunk(req, NULL, 0);
    return err;
}
static void stream_worker(void *arg)
{
    httpd_req_t *req = arg;
    if (stream_handler(req) != ESP_OK) httpd_sess_trigger_close(req->handle, httpd_req_to_sockfd(req));
    httpd_req_async_handler_complete(req);
    xSemaphoreTake(s_lock, portMAX_DELAY); s_clients--; xSemaphoreGive(s_lock);
    vTaskDeleteWithCaps(NULL);
}
static esp_err_t stream_async(httpd_req_t *req)
{
    xSemaphoreTake(s_lock, portMAX_DELAY);
    bool allowed = s_serving && s_clients < 2;
    if (allowed) s_clients++;
    xSemaphoreGive(s_lock);
    if (!allowed) { httpd_resp_set_status(req, "503 Service Unavailable"); return httpd_resp_sendstr(req, "Camera busy or disabled"); }
    httpd_req_t *async_req = NULL;
    esp_err_t err = httpd_req_async_handler_begin(req, &async_req);
    if (err == ESP_OK && xTaskCreateWithCaps(stream_worker, "cam_stream", 4096, async_req, 3, NULL, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) == pdPASS)
        return ESP_OK;
    if (async_req) {
        httpd_resp_set_status(async_req, "503 Service Unavailable"); httpd_resp_sendstr(async_req, "Not enough memory");
        httpd_req_async_handler_complete(async_req);
    }
    xSemaphoreTake(s_lock, portMAX_DELAY); s_clients--; xSemaphoreGive(s_lock);
    return err == ESP_OK ? ESP_OK : err;
}
static esp_err_t start_http(void)
{
    httpd_config_t h = HTTPD_DEFAULT_CONFIG(); h.server_port = 8081; h.ctrl_port = 32770;
    h.stack_size = 6144; h.max_open_sockets = 3; h.lru_purge_enable = true; h.send_wait_timeout = 3; h.recv_wait_timeout = 3;
    esp_err_t e = httpd_start(&s_http, &h); if (e != ESP_OK) return e;
    httpd_uri_t snap = { .uri = "/snapshot.jpg", .method = HTTP_GET, .handler = snapshot_handler };
    httpd_uri_t info = { .uri = "/status", .method = HTTP_GET, .handler = info_handler };
    if ((e = httpd_register_uri_handler(s_http, &snap)) != ESP_OK || (e = httpd_register_uri_handler(s_http, &info)) != ESP_OK) return e;
    h.server_port = 8082; h.ctrl_port = 32771; h.max_open_sockets = 3;
    if ((e = httpd_start(&s_stream, &h)) != ESP_OK) return e;
    httpd_uri_t stream = { .uri = "/stream", .method = HTTP_GET, .handler = stream_async };
    return httpd_register_uri_handler(s_stream, &stream);
}
static void session(cam_config_t cfg, unsigned rev)
{
    int fd = -1, type = V4L2_BUF_TYPE_VIDEO_CAPTURE; bool video = false, capturing = false;
    void *buffers[2] = {0};
    jpeg_encoder_handle_t encoder = NULL;
    uint16_t *pixels = NULL; uint8_t *jpeg = NULL;
    struct quirc *qr = NULL; qr_work_t *wk = NULL;
    size_t pixel_alloc = 0, jpeg_alloc = 0;
    const char *stage = "sensor initialization"; esp_err_t err = ESP_FAIL;
    state(PANEL_CAM_STARTING, NULL);
    /* The display owns the 2.5 V DPHY rail and the touch I2C bus. Never reset either. */
    esp_video_init_csi_config_t csi = {
        .sccb_config = {.init_sccb = false, .i2c_handle = bsp_i2c_get_handle(), .freq = 100000},
        .reset_pin = -1, .pwdn_pin = -1, .dont_init_ldo = true,
    };
    esp_video_init_config_t init = {.csi = &csi};
    err = esp_video_init(&init);
    if (err != ESP_OK) goto done;
    video = true;
    stage = "capture device"; fd = open(ESP_VIDEO_MIPI_CSI_DEVICE_NAME, O_RDONLY);
    if (fd < 0) { err = ESP_FAIL; goto done; }
    struct timeval timeout = {.tv_sec = 2};
    if (ioctl(fd, VIDIOC_S_DQBUF_TIMEOUT, &timeout)) { err = ESP_FAIL; goto done; }
    struct v4l2_format format = {.type = type};
    if (ioctl(fd, VIDIOC_G_FMT, &format)) { err = ESP_FAIL; goto done; }
    format.fmt.pix.pixelformat = V4L2_PIX_FMT_RGB565;
    if (ioctl(fd, VIDIOC_S_FMT, &format)) { err = ESP_FAIL; goto done; }
    unsigned sw = format.fmt.pix.width, sh = format.fmt.pix.height;
    stage = "capture format";
    if (sw != 800 || sh != 640 || (format.fmt.pix.bytesperline && format.fmt.pix.bytesperline != sw * 2)) { err = ESP_ERR_NOT_SUPPORTED; goto done; }
    unsigned step = cfg.size ? 1 : 2, w = sw / step, h = sh / step;
    struct v4l2_requestbuffers request = {.count = 2, .type = type, .memory = V4L2_MEMORY_MMAP};
    stage = "capture buffers";
    if (ioctl(fd, VIDIOC_REQBUFS, &request) || request.count < 2) { err = ESP_ERR_NO_MEM; goto done; }
    for (unsigned i = 0; i < 2; i++) {
        struct v4l2_buffer b = {.type = type, .memory = V4L2_MEMORY_MMAP, .index = i};
        if (ioctl(fd, VIDIOC_QUERYBUF, &b)) { err = ESP_FAIL; goto done; }
        buffers[i] = mmap(NULL, b.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, b.m.offset);
        if (buffers[i] == MAP_FAILED || !buffers[i]) { buffers[i] = NULL; err = ESP_ERR_NO_MEM; goto done; }
        if (ioctl(fd, VIDIOC_QBUF, &b)) { err = ESP_FAIL; goto done; }
    }
    bool share = cfg.enabled;
    if (cfg.scan) {
        stage = "QR decoder";
        qr = quirc_new(); wk = heap_caps_malloc(sizeof(*wk), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (!qr || !wk || quirc_resize(qr, sw, sh) < 0) { err = ESP_ERR_NO_MEM; goto done; }
    }
    if (share) {
    stage = "JPEG buffers";
    jpeg_encode_memory_alloc_cfg_t mem = {.buffer_direction = JPEG_ENC_ALLOC_INPUT_BUFFER};
    pixels = jpeg_alloc_encoder_mem(w * h * 2, &mem, &pixel_alloc);
    mem.buffer_direction = JPEG_ENC_ALLOC_OUTPUT_BUFFER;
    jpeg = jpeg_alloc_encoder_mem(JPEG_MAX, &mem, &jpeg_alloc);
    s_jpeg = heap_caps_malloc(JPEG_MAX, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!pixels || !jpeg || !s_jpeg) { err = ESP_ERR_NO_MEM; goto done; }
    jpeg_encode_engine_cfg_t engine = {.timeout_ms = 1000};
    stage = "JPEG encoder"; err = jpeg_new_encoder_engine(&engine, &encoder); if (err != ESP_OK) goto done;
    }
    jpeg_encode_cfg_t enc = {.width = w, .height = h, .src_type = JPEG_ENCODE_IN_FORMAT_RGB565, .sub_sample = JPEG_DOWN_SAMPLING_YUV422, .image_quality = cfg.quality};
    stage = "capture start";
    if (ioctl(fd, VIDIOC_STREAMON, &type)) { err = ESP_FAIL; goto done; }
    capturing = true;
    xSemaphoreTake(s_lock, portMAX_DELAY); s_serving = share; s_frame = 0; s_len = 0; memset(&s_status, 0, sizeof(s_status));
    s_status.state = PANEL_CAM_STARTING; s_status.width = w; s_status.height = h; xSemaphoreGive(s_lock);
    if (share) { stage = "HTTP server"; err = start_http(); if (err != ESP_OK) goto done; }
    ESP_LOGI(TAG, "OV5647 capture %ux%u, output %ux%u at <=%u fps%s%s", sw, sh, w, h, cfg.fps, share ? ", sharing" : "", cfg.scan ? ", scanning" : "");
    int64_t next = 0, start = esp_timer_get_time(); unsigned frames = 0;
    while (current(rev)) {
        struct v4l2_buffer b = {.type = type, .memory = V4L2_MEMORY_MMAP};
        stage = "capture frame";
        if (ioctl(fd, VIDIOC_DQBUF, &b)) { err = ESP_ERR_TIMEOUT; goto done; }
        if (b.index >= 2 || b.bytesused < sw * sh * 2) { err = ESP_FAIL; goto done; }
        int64_t now = esp_timer_get_time();
        if (cfg.scan) {
            const uint16_t *src = buffers[b.index];
            /* Preview: half size, turned like the shared picture, into the back buffer. */
            xSemaphoreTake(s_lock, portMAX_DELAY); int back = s_prev_front == 0 ? 1 : 0; xSemaphoreGive(s_lock);
            uint16_t *pv = s_prev[back];
            for (unsigned y = 0; y < PREVIEW_H; y++) {
                unsigned sy = cfg.rotate ? sh - 1 - y * 2 : y * 2;
                for (unsigned x = 0; x < PREVIEW_W; x++) {
                    unsigned sx = (cfg.rotate != cfg.mirror) ? sw - 1 - x * 2 : x * 2;
                    pv[y * PREVIEW_W + x] = src[sy * sw + sx];
                }
            }
            /* Decoder: full-resolution luma. quirc finds codes at any angle or mirrored. */
            int qw, qh; uint8_t *g = quirc_begin(qr, &qw, &qh);
            for (unsigned i = 0; i < sw * sh; i++) {
                uint16_t c = src[i];
                g[i] = (uint8_t)((((c >> 11) & 0x1F) * 8 * 77 + ((c >> 5) & 0x3F) * 4 * 150 + (c & 0x1F) * 8 * 29) >> 8);
            }
            quirc_end(qr);
            char text[sizeof(s_scan_text)];
            bool found = qr_decode(qr, wk, text, sizeof(text));
            xSemaphoreTake(s_lock, portMAX_DELAY);
            s_prev_front = back; s_prev_seq++;
            if (found) { strlcpy(s_scan_text, text, sizeof(s_scan_text)); s_scan_seq++; }
            s_status.state = PANEL_CAM_RUNNING; if (!share) s_status.frames++;
            xSemaphoreGive(s_lock);
            if (found) ESP_LOGI(TAG, "QR: %s", text);
        }
        if (share && now >= next) {
            const uint16_t *src = buffers[b.index];
            for (unsigned y = 0; y < h; y++) {
                unsigned sy = cfg.rotate ? sh - 1 - y * step : y * step;
                for (unsigned x = 0; x < w; x++) {
                    unsigned sx = (cfg.rotate != cfg.mirror) ? sw - 1 - x * step : x * step;
                    pixels[y * w + x] = src[sy * sw + sx];
                }
            }
            uint32_t bytes = 0; stage = "JPEG encode";
            err = jpeg_encoder_process(encoder, &enc, (const uint8_t *)pixels, w * h * 2, jpeg, jpeg_alloc, &bytes);
            if (err != ESP_OK || bytes > JPEG_MAX) { if (err == ESP_OK) err = ESP_ERR_INVALID_SIZE; goto done; }
            xSemaphoreTake(s_lock, portMAX_DELAY);
            memcpy(s_jpeg, jpeg, bytes); s_len = bytes; s_frame++; frames++;
            s_status.state = PANEL_CAM_RUNNING; s_status.frames = frames; s_status.jpeg_bytes = bytes;
            s_status.fps = frames * 1000000.0f / (esp_timer_get_time() - start);
            xSemaphoreGive(s_lock);
            next = now + 1000000 / cfg.fps;
        }
        if (ioctl(fd, VIDIOC_QBUF, &b)) { err = ESP_FAIL; goto done; }
        vTaskDelay(1);
    }
    err = ESP_OK;
done:
    xSemaphoreTake(s_lock, portMAX_DELAY); s_serving = false; s_len = 0; xSemaphoreGive(s_lock);
    for (;;) {
        xSemaphoreTake(s_lock, portMAX_DELAY); unsigned clients = s_clients; xSemaphoreGive(s_lock);
        if (!clients) break;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    if (s_stream) { httpd_stop(s_stream); s_stream = NULL; }
    if (s_http) { httpd_stop(s_http); s_http = NULL; }
    if (capturing) ioctl(fd, VIDIOC_STREAMOFF, &type);
    if (fd >= 0) close(fd); /* V4L2 MMAP buffers belong to the video device. */
    if (video) esp_video_deinit();
    if (encoder) jpeg_del_encoder_engine(encoder);
    if (qr) quirc_destroy(qr);
    heap_caps_free(wk);
    free(pixels); free(jpeg);
    xSemaphoreTake(s_lock, portMAX_DELAY); free(s_jpeg); s_jpeg = NULL; xSemaphoreGive(s_lock);
    if (err != ESP_OK && current(rev)) {
        char message[96]; snprintf(message, sizeof(message), "%s: %s", stage, esp_err_to_name(err));
        ESP_LOGW(TAG, "%s", message); state(PANEL_CAM_ERROR, message);
    } else state(PANEL_CAM_OFF, NULL);
}
static void camera_task(void *arg)
{
    unsigned seen = 0;
    for (;;) {
        xSemaphoreTake(s_lock, portMAX_DELAY); unsigned rev = s_revision; cam_config_t cfg = s_cfg; xSemaphoreGive(s_lock);
        if (rev != seen) { seen = rev; if (cfg.enabled || cfg.scan) session(cfg, rev); else state(PANEL_CAM_OFF, NULL); }
        ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(250));
    }
}
/* Self-test without a camera: draw text as a QR code into an 800 x 640 frame
 * (light grey on darker grey, slightly blurred like a real picture) and decode it. */
#include "src/libs/qrcode/qrcodegen.h"
typedef struct { const char *text; char *out; size_t cap; int ms; bool ok; SemaphoreHandle_t done; } selftest_t;
static bool qr_selftest_run(const char *text, char *out, size_t cap, int *ms);
static void selftest_task(void *arg)
{
    selftest_t *t = arg;
    t->ok = qr_selftest_run(t->text, t->out, t->cap, &t->ms);
    xSemaphoreGive(t->done);
    vTaskDeleteWithCaps(NULL);
}
/* quirc_decode keeps ~9 KB on the stack, so the test runs in its own task. */
bool panel_camera_qr_selftest(const char *text, char *out, size_t cap, int *ms)
{
    selftest_t t = {.text = text, .out = out, .cap = cap, .ms = -1, .done = xSemaphoreCreateBinary()};
    out[0] = 0; *ms = -1;
    if (!t.done) return false;
    if (xTaskCreateWithCaps(selftest_task, "qr_test", QR_STACK, &t, 3, NULL, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) != pdPASS) {
        vSemaphoreDelete(t.done); return false;
    }
    xSemaphoreTake(t.done, portMAX_DELAY);
    vSemaphoreDelete(t.done);
    *ms = t.ms;
    return t.ok;
}
static bool qr_selftest_run(const char *text, char *out, size_t cap, int *ms)
{
    static uint8_t qrbuf[qrcodegen_BUFFER_LEN_FOR_VERSION(10)], tmp[qrcodegen_BUFFER_LEN_FOR_VERSION(10)];
    out[0] = 0; *ms = -1;
    if (!qrcodegen_encodeText(text, tmp, qrbuf, qrcodegen_Ecc_MEDIUM, 1, 10, qrcodegen_Mask_AUTO, true)) return false;
    struct quirc *q = quirc_new();
    qr_work_t *wk = heap_caps_malloc(sizeof(*wk), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    bool ok = false;
    if (q && wk && quirc_resize(q, 800, 640) >= 0) {
        int w, h, n = qrcodegen_getSize(qrbuf), mod = 6, x0 = 230, y0 = 150;
        uint8_t *g = quirc_begin(q, &w, &h);
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                int mx = (x - x0) / mod, my = (y - y0) / mod;
                bool black = x >= x0 && y >= y0 && mx < n && my < n && qrcodegen_getModule(qrbuf, mx, my);
                g[y * w + x] = black ? 40 : 200;
            }
        for (int y = 1; y < h - 1; y++)   /* light blur */
            for (int x = 1; x < w - 1; x++)
                g[y * w + x] = (g[y * w + x] * 2 + g[y * w + x - 1] + g[y * w + x + 1]) / 4;
        int64_t t0 = esp_timer_get_time();
        quirc_end(q);
        ok = qr_decode(q, wk, out, cap);
        *ms = (int)((esp_timer_get_time() - t0) / 1000);
    }
    if (q) quirc_destroy(q);
    heap_caps_free(wk);
    return ok;
}
#else
bool panel_camera_qr_selftest(const char *text, char *out, size_t cap, int *ms) { out[0] = 0; *ms = -1; return false; }
#endif

void panel_camera_apply(void)
{
    if (!s_lock) return;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_cfg = (cam_config_t){.enabled = g_settings.camera_enabled != 0, .size = g_settings.camera_size == 1,
        .fps = g_settings.camera_fps >= 1 && g_settings.camera_fps <= 10 ? g_settings.camera_fps : 5,
        .quality = g_settings.camera_quality >= 30 && g_settings.camera_quality <= 90 ? g_settings.camera_quality : 70,
        .rotate = g_settings.camera_rotate != 0, .mirror = g_settings.camera_mirror != 0, .scan = s_scan_on};
    s_revision++;
    xSemaphoreGive(s_lock);
    if (s_task) xTaskNotifyGive(s_task);
}
void panel_camera_init(void)
{
    s_lock = xSemaphoreCreateMutex();
    if (!s_lock) return;
#if BOARD_HAS_PANEL_CAMERA
    if (xTaskCreateWithCaps(camera_task, "panel_cam", QR_STACK, NULL, 4, &s_task, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) != pdPASS)
        state(PANEL_CAM_ERROR, "Camera task allocation failed");
#endif
    panel_camera_apply();
}
