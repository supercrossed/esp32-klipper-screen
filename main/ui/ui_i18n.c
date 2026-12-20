#include "ui.h"
#include "app_settings.h"
#include <string.h>
#include <stddef.h>
#include "ui_i18n_catalog.inc"

const char *ui_tr(const char *english)
{
    if (!english || g_settings.language != UI_LANG_DE) return english;
    size_t lo = 0, hi = sizeof(translations) / sizeof(translations[0]);
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        int cmp = strcmp(english, translations[mid].en);
        if (!cmp) return translations[mid].de;
        if (cmp < 0) hi = mid; else lo = mid + 1;
    }
    return english;
}

static void free_buttonmap(lv_event_t *event)
{
    /* Not right away: if a finger is still on the matrix, LVGL resets the touch
     * after this event, and that redraw reads the map once more. */
    void *map = lv_event_get_user_data(event);
    if (lv_async_call(lv_free, map) != LV_RESULT_OK) LV_LOG_WARN("button map not freed");
}

void ui_set_buttonmap(lv_obj_t *matrix, const char *const *map)
{
    size_t count = 0;
    while (map[count][0]) count++;
    const char **translated = lv_malloc((count + 1) * sizeof(*translated));
    if (!translated) { lv_buttonmatrix_set_map(matrix, map); return; }
    for (size_t i = 0; i <= count; i++) translated[i] = ui_tr(map[i]);
    lv_buttonmatrix_set_map(matrix, translated);
    lv_obj_add_event_cb(matrix, free_buttonmap, LV_EVENT_DELETE, translated);
}
