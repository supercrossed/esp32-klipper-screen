/*
 * Works out from the cell voltage alone whether the board runs from USB or
 * from the battery. Plain C with no ESP-IDF calls, so tools/battery_test/ can
 * run it on a PC against simulated cells.
 *
 * On battery the board's load pulls the cell down by load x resistance; on USB
 * the charger carries the load. A big cell has little resistance, so that
 * difference can be as small as 20 mV. Every limit here is therefore scaled to
 * the cell size and the load instead of being a fixed number of millivolts.
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>

#define BAT_FULL_MV 4170    /* charging and at or above this: charged */

typedef struct {
    bool present;           /* a battery is connected */
    bool usb;               /* running from USB (charging or charged) */
    bool full;              /* usb, and the charge has finished */
    bool confirmed;         /* false while usb is only the best guess after starting */
    float ema;              /* filtered cell voltage, mV */
    int boot_mv;            /* reading before the display and Wi-Fi started */
    int boot_drop;          /* how far the cell fell since then */
    const char *why;        /* what decided the current state (diagnostics) */

    int win[30], win_sag[30];       /* last 30 one-second readings, and the sag expected at each */
    int nwin, ok_s, bad_s;
    uint32_t t;                     /* seconds since the start */
    float fast[13], slow[21];       /* filtered value every 10 s / every minute */
    int nfast, nslow, trend_s;
    int trend_sag;                  /* sag the trends were started at */
} bat_detect_t;

void bat_detect_init(bat_detect_t *d, int boot_mv);

/* Call once a second with the cell voltage and the sag (mV) expected from the
 * present load when running on battery. Returns true when a charge % worked out
 * so far no longer counts: a battery was just connected, or the state was wrong
 * until now. */
bool bat_detect_step(bat_detect_t *d, int mv, int sag_mv);
