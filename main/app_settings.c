#include "app_settings.h"
#include "board.h"
#include <string.h>
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"

static const char *TAG = "settings";
app_settings_t g_settings;

static void defaults(app_settings_t *s)
{
    memset(s, 0, sizeof(*s));
    s->camera_fps = 5;
    s->camera_quality = 70;
    s->brightness = 80;
    s->orientation = 0;
    s->language = UI_LANG_EN;
    s->poll_ms = 1000;
    s->poll_bg_ms = 3000;
    strcpy(s->tz, "UTC0");
    s->tz_auto = 1;
    s->theme_mode = 0;
    s->accent = ACCENT_THEME;
    s->theme = 0;
    s->alert_vol = 70;
    s->alerts = 1;
    s->bat_cap_mah = BOARD_HAS_BATTERY ? 2000 : 0;
    s->bat_cut_mv = BOARD_HAS_BATTERY ? 3300 : 0;
    strcpy(s->device_name, "KlipperRemote");
}

static void get_str(nvs_handle_t h, const char *k, char *dst, size_t cap)
{
    size_t len = cap;
    if (nvs_get_str(h, k, dst, &len) != ESP_OK) return;
    dst[cap - 1] = 0;
}

void settings_load(void)
{
    defaults(&g_settings);
    nvs_handle_t h;
    if (nvs_open("cfg", NVS_READONLY, &h) != ESP_OK) {
        ESP_LOGI(TAG, "no stored settings, using defaults");
        return;
    }
    nvs_get_u8(h, "ipstatic", &g_settings.ipv4_static);
    get_str(h, "ipaddr", g_settings.ipv4_addr, sizeof(g_settings.ipv4_addr));
    get_str(h, "ipmask", g_settings.ipv4_mask, sizeof(g_settings.ipv4_mask));
    get_str(h, "ipgw", g_settings.ipv4_gateway, sizeof(g_settings.ipv4_gateway));
    get_str(h, "ipdns", g_settings.ipv4_dns, sizeof(g_settings.ipv4_dns));
    nvs_get_u8(h, "camen", &g_settings.camera_enabled);
    nvs_get_u8(h, "camsize", &g_settings.camera_size);
    nvs_get_u8(h, "camfps", &g_settings.camera_fps);
    nvs_get_u8(h, "camquality", &g_settings.camera_quality);
    nvs_get_u8(h, "camrotate", &g_settings.camera_rotate);
    nvs_get_u8(h, "cammirror", &g_settings.camera_mirror);
    if (g_settings.camera_size > 1) g_settings.camera_size = 0;
    if (g_settings.camera_fps < 1 || g_settings.camera_fps > 10) g_settings.camera_fps = 5;
    if (g_settings.camera_quality < 30 || g_settings.camera_quality > 90) g_settings.camera_quality = 70;
    get_str(h, "ssid", g_settings.wifi_ssid, sizeof(g_settings.wifi_ssid));
    get_str(h, "pass", g_settings.wifi_pass, sizeof(g_settings.wifi_pass));
    get_str(h, "tz", g_settings.tz, sizeof(g_settings.tz));
    get_str(h, "name", g_settings.device_name, sizeof(g_settings.device_name));
    nvs_get_u8(h, "bright", &g_settings.brightness);
    nvs_get_u8(h, "orient", &g_settings.orientation);
    nvs_get_u8(h, "lang", &g_settings.language);
    if (g_settings.language > UI_LANG_DE) g_settings.language = UI_LANG_EN;
    nvs_get_u8(h, "tzauto", &g_settings.tz_auto);
    nvs_get_u8(h, "light", &g_settings.light_mode);
    nvs_get_u8(h, "thmode", &g_settings.theme_mode);
    nvs_get_u8(h, "accent", &g_settings.accent);
    nvs_get_u8(h, "theme", &g_settings.theme);
    nvs_get_u8(h, "hasloc", &g_settings.has_loc);
    {
        size_t l = sizeof(float);
        nvs_get_blob(h, "lat", &g_settings.lat, &l);
        l = sizeof(float);
        nvs_get_blob(h, "lon", &g_settings.lon, &l);
    }
    nvs_get_u8(h, "alvol", &g_settings.alert_vol);
    nvs_get_u8(h, "alerts", &g_settings.alerts);
    if (g_settings.theme_mode == 0 && g_settings.light_mode) g_settings.theme_mode = 1;   /* from <= v0.3.0 */
    nvs_get_u16(h, "poll", &g_settings.poll_ms);
    nvs_get_u16(h, "pollbg", &g_settings.poll_bg_ms);
    nvs_get_u16(h, "batcap", &g_settings.bat_cap_mah);
    nvs_get_u16(h, "batcut", &g_settings.bat_cut_mv);
    nvs_get_u8(h, "battype", &g_settings.bat_type);
    nvs_close(h);
    if (g_settings.brightness < 5) g_settings.brightness = 5;
    if (g_settings.poll_ms < 250) g_settings.poll_ms = 250;
    if (g_settings.poll_bg_ms < 500) g_settings.poll_bg_ms = 500;
}

void settings_save(void)
{
    nvs_handle_t h;
    if (nvs_open("cfg", NVS_READWRITE, &h) != ESP_OK) {
        ESP_LOGE(TAG, "nvs_open failed");
        return;
    }
    nvs_set_u8(h, "ipstatic", g_settings.ipv4_static);
    nvs_set_str(h, "ipaddr", g_settings.ipv4_addr);
    nvs_set_str(h, "ipmask", g_settings.ipv4_mask);
    nvs_set_str(h, "ipgw", g_settings.ipv4_gateway);
    nvs_set_str(h, "ipdns", g_settings.ipv4_dns);
    nvs_set_u8(h, "camen", g_settings.camera_enabled);
    nvs_set_u8(h, "camsize", g_settings.camera_size);
    nvs_set_u8(h, "camfps", g_settings.camera_fps);
    nvs_set_u8(h, "camquality", g_settings.camera_quality);
    nvs_set_u8(h, "camrotate", g_settings.camera_rotate);
    nvs_set_u8(h, "cammirror", g_settings.camera_mirror);
    nvs_set_str(h, "ssid", g_settings.wifi_ssid);
    nvs_set_str(h, "pass", g_settings.wifi_pass);
    nvs_set_str(h, "tz", g_settings.tz);
    nvs_set_str(h, "name", g_settings.device_name);
    nvs_set_u8(h, "bright", g_settings.brightness);
    nvs_set_u8(h, "orient", g_settings.orientation);
    nvs_set_u8(h, "lang", g_settings.language);
    nvs_set_u8(h, "tzauto", g_settings.tz_auto);
    nvs_set_u8(h, "light", g_settings.light_mode);
    nvs_set_u8(h, "thmode", g_settings.theme_mode);
    nvs_set_u8(h, "accent", g_settings.accent);
    nvs_set_u8(h, "theme", g_settings.theme);
    nvs_set_u8(h, "hasloc", g_settings.has_loc);
    nvs_set_blob(h, "lat", &g_settings.lat, sizeof(float));
    nvs_set_blob(h, "lon", &g_settings.lon, sizeof(float));
    nvs_set_u8(h, "alvol", g_settings.alert_vol);
    nvs_set_u8(h, "alerts", g_settings.alerts);
    nvs_set_u16(h, "poll", g_settings.poll_ms);
    nvs_set_u16(h, "pollbg", g_settings.poll_bg_ms);
    nvs_set_u16(h, "batcap", g_settings.bat_cap_mah);
    nvs_set_u16(h, "batcut", g_settings.bat_cut_mv);
    nvs_set_u8(h, "battype", g_settings.bat_type);
    nvs_commit(h);
    nvs_close(h);
}

void settings_factory_reset(void)
{
    nvs_flash_erase();
    nvs_flash_init();
    defaults(&g_settings);
}
