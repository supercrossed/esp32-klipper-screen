#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
typedef enum { PANEL_CAM_OFF, PANEL_CAM_STARTING, PANEL_CAM_RUNNING, PANEL_CAM_ERROR } panel_cam_state_t;
typedef struct {
    panel_cam_state_t state;
    uint32_t frames, jpeg_bytes;
    uint16_t width, height;
    float fps;
    char error[96];
} panel_camera_status_t;
bool panel_camera_supported(void);
void panel_camera_init(void);
void panel_camera_apply(void); /* snapshot persisted settings, restart asynchronously */
void panel_camera_get(panel_camera_status_t *out);
void panel_camera_urls(char *snapshot, size_t snapshot_cap, char *stream, size_t stream_cap);
/* QR scan mode: runs the camera (even with sharing off) for the scan screen.
 * Preview frames are RGB565, owned by the camera module and never freed. */
bool panel_camera_scan(bool on);
bool panel_camera_scan_preview(const uint16_t **buf, int *w, int *h, uint32_t *seq); /* true when newer than *seq */
bool panel_camera_scan_result(char *out, size_t cap, uint32_t *seq);                 /* true for a newly decoded code */
bool panel_camera_qr_selftest(const char *text, char *out, size_t cap, int *ms); /* no camera needed */
void panel_camera_scan_inject(const char *text);   /* test hook for the serial console */
