/*
 * Spool QR codes scanned with the panel camera.
 *
 * A label holds "web+spoolman:s-<id>" (Spoolman's own labels and this screen's
 * default), the same in upper case (Spoolman's newer label designer), or a link
 * ending in /spool/show/<id>. Filament codes ("f-<id>", /filament/show/<id>) are
 * recognised and refused, so a filament id is never used as a spool id.
 *
 * The spool goes to the printer the scan was started from:
 *   AFC         SET_NEXT_SPOOL_ID SPOOL_ID=<id>      next lane loaded gets the spool
 *   Happy Hare  MMU_GATE_MAP NEXT_SPOOLID=<id>       next gate (pre)loaded gets the spool
 *   no MMU      Moonraker /server/spoolman/spool_id  becomes the active spool
 * None of these moves the printer.
 */
#include "spool_scan.h"
#include "printers.h"
#include "spoolman.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "esp_heap_caps.h"

static int read_id(const char *p)
{
    if (!isdigit((unsigned char)*p)) return -1;
    char *end;
    long v = strtol(p, &end, 10);
    while (*end == '/' || isspace((unsigned char)*end)) end++;
    if (*end && *end != '?' && *end != '#') return -1;
    return v > 0 && v < 100000000 ? (int)v : -1;
}

spool_code_t spool_code_parse(const char *text, int *id)
{
    *id = -1;
    if (!text) return SPOOL_CODE_OTHER;
    while (isspace((unsigned char)*text)) text++;
    static const char scheme[] = "web+spoolman:";
    if (!strncasecmp(text, scheme, sizeof(scheme) - 1)) {
        const char *p = text + sizeof(scheme) - 1;
        char kind = (char)tolower((unsigned char)p[0]);
        if ((kind == 's' || kind == 'f') && p[1] == '-' && (*id = read_id(p + 2)) > 0)
            return kind == 's' ? SPOOL_CODE_SPOOL : SPOOL_CODE_FILAMENT;
        return SPOOL_CODE_OTHER;
    }
    if (strncasecmp(text, "http://", 7) && strncasecmp(text, "https://", 8)) return SPOOL_CODE_OTHER;
    const char *p;
    if ((p = strcasestr(text, "/spool/show/")) && (*id = read_id(p + 12)) > 0) return SPOOL_CODE_SPOOL;
    if ((p = strcasestr(text, "/filament/show/")) && (*id = read_id(p + 15)) > 0) return SPOOL_CODE_FILAMENT;
    *id = -1;
    return SPOOL_CODE_OTHER;
}

spool_target_t spool_scan_target(int printer_idx)
{
    printer_state_t *st = heap_caps_malloc(sizeof(*st), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    spool_target_t t = SPOOL_TARGET_NONE;
    if (st && printers_get_state(printer_idx, st) && st->online) {
        if (st->mmu.type == MMU_AFC) t = SPOOL_TARGET_AFC;
        else if (st->mmu.type == MMU_HAPPY_HARE) t = SPOOL_TARGET_HAPPY_HARE;
        else if (st->has_spoolman) t = SPOOL_TARGET_ACTIVE;
    }
    heap_caps_free(st);
    return t;
}

spool_target_t spool_scan_send(int printer_idx, int spool_id)
{
    spool_target_t t = spool_scan_target(printer_idx);
    char gcode[64];
    switch (t) {
    case SPOOL_TARGET_AFC:
        snprintf(gcode, sizeof(gcode), "SET_NEXT_SPOOL_ID SPOOL_ID=%d", spool_id);
        printers_gcode(printer_idx, gcode, "Spool scan", false);
        break;
    case SPOOL_TARGET_HAPPY_HARE:
        snprintf(gcode, sizeof(gcode), "MMU_GATE_MAP NEXT_SPOOLID=%d", spool_id);
        printers_gcode(printer_idx, gcode, "Spool scan", false);
        break;
    case SPOOL_TARGET_ACTIVE:
        spoolman_set_active(printer_idx, spool_id);
        break;
    default:
        break;
    }
    return t;
}
