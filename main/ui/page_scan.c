/*
 * Spool scanner (arg: printer idx). Fullscreen camera preview on the top layer;
 * a spool label's QR code is decoded by the camera task (panel_camera.c) and the
 * spool goes to the printer this page was opened from (spool_scan.c): AFC and
 * Happy Hare get it for the next lane loaded, a printer without an MMU makes it
 * the active spool. Nothing on the printer moves.
 */
#include "ui.h"
#include "icons.h"
#include <stdio.h>
#include <string.h>
#include "esp_timer.h"
#include "printers.h"
#include "panel_camera.h"
#include "spool_scan.h"

static lv_obj_t *s_root, *s_img, *s_head, *s_status, *s_result, *s_result_txt;
static lv_image_dsc_t s_dsc;
static lv_timer_t *s_timer;
static uint32_t s_prev_seq, s_res_seq;
static int s_idx;
static bool s_paused, s_err_shown;
static char s_name[64], s_last[256];
static int64_t s_resume_us;

static void close_async(void *u) { ui_nav_back(); }
static void close_cb(lv_event_t *e) { lv_async_call(close_async, NULL); }

static const char *target_text(spool_target_t t)
{
    switch (t) {
    case SPOOL_TARGET_AFC:         return "AFC: the next lane you load gets the spool.";
    case SPOOL_TARGET_HAPPY_HARE:  return "Happy Hare: the next gate you load gets the spool.";
    case SPOOL_TARGET_ACTIVE:      return "No MMU: the spool becomes the active spool.";
    default:                       return "This printer is offline, or has no MMU and no Spoolman.";
    }
}

static void again_cb(lv_event_t *e)
{
    s_paused = false;
    s_resume_us = esp_timer_get_time();   /* the same label right away is ignored for a moment */
    lv_obj_add_flag(s_result, LV_OBJ_FLAG_HIDDEN);
    ui_set_text(s_status, ui_tr("Point the back of the screen at a spool's QR code"));
}

static void show_result(const char *title, const char *detail, bool ok)
{
    char t[320];
    snprintf(t, sizeof(t), "%s %s\n%s", ok ? ICON_CHECK : ICON_ALERT, title, detail);
    ui_set_text(s_result_txt, t);
    lv_obj_set_style_text_color(s_result_txt, ok ? COL_OK : COL_ERR, 0);
    lv_obj_remove_flag(s_result, LV_OBJ_FLAG_HIDDEN);
    s_paused = true;
}

static void handle_code(const char *text)
{
    if (!strcmp(text, s_last) && esp_timer_get_time() - s_resume_us < 3000000) return;
    strlcpy(s_last, text, sizeof(s_last));
    int id;
    spool_code_t kind = spool_code_parse(text, &id);
    char msg[200];
    if (kind == SPOOL_CODE_FILAMENT) {
        ui_set_text(s_status, ui_tr("That's a filament label, not a spool. Scan the spool's label."));
        return;
    }
    if (kind != SPOOL_CODE_SPOOL) {
        snprintf(msg, sizeof(msg), ui_tr("Not a spool label: %.40s"), text);
        ui_set_text(s_status, msg);
        return;
    }
    spool_target_t t = spool_scan_send(s_idx, id);
    char title[96];
    snprintf(title, sizeof(title), ui_tr("Spool #%d sent to %s"), id, s_name);
    if (t == SPOOL_TARGET_NONE) {
        snprintf(title, sizeof(title), ui_tr("Spool #%d not sent"), id);
        show_result(title, ui_tr(target_text(t)), false);
    } else show_result(title, ui_tr(target_text(t)), true);
}

static void tick_cb(lv_timer_t *tm)
{
    if (!s_img) return;
    const uint16_t *buf; int w, h;
    if (panel_camera_scan_preview(&buf, &w, &h, &s_prev_seq)) {
        bool first = !lv_image_get_src(s_img);
        s_dsc.header.magic = LV_IMAGE_HEADER_MAGIC;
        s_dsc.header.cf = LV_COLOR_FORMAT_RGB565;
        s_dsc.header.w = w;
        s_dsc.header.h = h;
        s_dsc.header.stride = w * 2;
        s_dsc.data = (const uint8_t *)buf;
        s_dsc.data_size = w * h * 2;
        lv_image_cache_drop(&s_dsc);
        if (first) {
            lv_image_set_src(s_img, &s_dsc);
            int sh = lv_display_get_vertical_resolution(NULL);
            lv_image_set_scale(s_img, 256 * (sh * 3 / 4) / h);
            lv_obj_center(s_img);
            ui_set_text(s_status, ui_tr("Point the back of the screen at a spool's QR code"));
        } else lv_obj_invalidate(s_img);
    }
    char text[256];
    if (panel_camera_scan_result(text, sizeof(text), &s_res_seq) && !s_paused) handle_code(text);
}

static lv_obj_t *pill(lv_obj_t *parent, const lv_font_t *font)
{
    lv_obj_t *l = ui_label(parent, font, lv_color_white(), "");
    lv_obj_set_style_bg_color(l, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(l, LV_OPA_70, 0);
    lv_obj_set_style_pad_hor(l, 16, 0);
    lv_obj_set_style_pad_ver(l, 8, 0);
    lv_obj_set_style_radius(l, 10, 0);
    return l;
}

static void create(lv_obj_t *parent, int arg)
{
    s_idx = arg;
    s_prev_seq = s_res_seq = 0;
    s_paused = s_err_shown = false;
    s_last[0] = 0;
    s_resume_us = 0;
    printer_cfg_t cfg;
    if (!printers_get_cfg(s_idx, &cfg)) { ui_label(parent, FONT_M, COL_ERR, ui_tr(ICON_ALERT "  Printer not found")); return; }
    strlcpy(s_name, cfg.name, sizeof(s_name));
    ui_set_title(cfg.name);

    int sw = lv_display_get_horizontal_resolution(NULL);
    int sh = lv_display_get_vertical_resolution(NULL);
    s_root = lv_obj_create(lv_layer_top());
    lv_obj_set_size(s_root, sw, sh);
    lv_obj_set_pos(s_root, 0, 0);
    lv_obj_set_style_bg_color(s_root, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(s_root, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_root, 0, 0);
    lv_obj_set_style_radius(s_root, 0, 0);
    lv_obj_set_style_pad_all(s_root, 0, 0);
    lv_obj_remove_flag(s_root, LV_OBJ_FLAG_SCROLLABLE);

    memset(&s_dsc, 0, sizeof(s_dsc));
    s_img = lv_image_create(s_root);
    lv_image_set_antialias(s_img, false);
    lv_obj_center(s_img);

    spool_target_t t = spool_scan_target(s_idx);
    char head[200];
    snprintf(head, sizeof(head), "%s  %s: %s\n%s", ICON_SCAN, ui_tr("Scan a spool"), s_name, ui_tr(target_text(t)));
    s_head = pill(s_root, FONT_M);
    lv_label_set_text(s_head, head);
    lv_obj_set_style_text_align(s_head, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_head, LV_ALIGN_TOP_MID, 0, 12);

    s_status = pill(s_root, FONT_M);
    lv_label_set_text(s_status, ui_tr("Starting the camera..."));
    lv_obj_align(s_status, LV_ALIGN_BOTTOM_LEFT, 12, -12);

    lv_obj_t *close = ui_button(s_root, ICON_CLOSE, ui_tr("Close"), COL_CARD2, close_cb, NULL);
    lv_obj_align(close, LV_ALIGN_BOTTOM_RIGHT, -12, -12);

    /* Result card, hidden until a spool is scanned. */
    s_result = lv_obj_create(s_root);
    lv_obj_set_size(s_result, LV_PCT(60), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(s_result, COL_CARD, 0);
    lv_obj_set_style_radius(s_result, 16, 0);
    lv_obj_set_style_pad_all(s_result, 20, 0);
    lv_obj_set_style_pad_gap(s_result, 16, 0);
    lv_obj_set_flex_flow(s_result, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(s_result, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_center(s_result);
    s_result_txt = ui_label(s_result, FONT_L, COL_OK, "");
    lv_label_set_long_mode(s_result_txt, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_result_txt, LV_PCT(100));
    lv_obj_set_style_text_align(s_result_txt, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_t *row = lv_obj_create(s_result);
    lv_obj_set_size(row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(row, 0, 0);
    lv_obj_set_style_border_width(row, 0, 0);
    lv_obj_set_style_pad_all(row, 0, 0);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(row, 16, 0);
    ui_button(row, ICON_SCAN, ui_tr("Scan another"), COL_ACCENT, again_cb, NULL);
    ui_button(row, ICON_CHECK, ui_tr("Done"), COL_CARD2, close_cb, NULL);
    lv_obj_add_flag(s_result, LV_OBJ_FLAG_HIDDEN);

    if (!panel_camera_scan(true)) ui_set_text(s_status, ui_tr(ICON_ALERT "  Camera not available"));
    s_timer = lv_timer_create(tick_cb, 50, NULL);
}

static void refresh(void)
{
    if (!s_root || !s_status) return;
    panel_camera_status_t st;
    panel_camera_get(&st);
    if (st.state == PANEL_CAM_ERROR && !s_err_shown) {   /* once, so scan messages are not overwritten */
        s_err_shown = true;
        char m[200];
        snprintf(m, sizeof(m), "%s  %s: %s\n%s", ICON_ALERT, ui_tr("Camera error"), st.error, ui_tr("Is a camera connected to the board?"));
        ui_set_text(s_status, m);
    }
}

static void destroy(void)
{
    if (s_timer) lv_timer_delete(s_timer);
    s_timer = NULL;
    if (s_img) {
        lv_image_set_src(s_img, NULL);
        lv_image_cache_drop(&s_dsc);
    }
    if (s_root) lv_obj_delete(s_root);
    s_root = s_img = s_head = s_status = s_result = s_result_txt = NULL;
    panel_camera_scan(false);
}

const ui_page_t page_scan = { "Scan", create, refresh, destroy };
