/* USB or battery, from the cell voltage: see battery_detect.h. */
#include "battery_detect.h"
#include <string.h>

/* Measured after boot: the drop is ~55 mV on battery with an 18650 and at most
 * 12 mV on USB. Both shrink with a bigger cell; where they get close, the result
 * is only a guess that the next minutes confirm or correct. */
static int boot_limit(int sag)
{
    int l = sag * 45 / 100;       /* the boot reading already has part of the load */
    return l < 8 ? 8 : l > 30 ? 30 : l;
}
#define BOOT_SURE 15    /* with a limit below this (big cell, dim display) the boot test is only a guess */

/* A step smaller than this can be the load changing a little or noise. */
static int step_limit(int sag)
{
    int l = sag * 65 / 100;
    return l < 10 ? 10 : l > 60 ? 60 : l;
}

static void restart_trends(bat_detect_t *d, int sag)
{
    d->nfast = d->nslow = 0;
    d->trend_s = 0;
    d->trend_sag = sag;
}

static bool set_usb(bat_detect_t *d, bool usb, const char *why)
{
    if (usb == d->usb) return false;
    d->usb = usb;
    d->full = false;
    d->why = why;
    return true;
}

/* Mean of 5 readings, the newest of them `ago` seconds old. */
static int mean5(const bat_detect_t *d, const int *w, int ago)
{
    int sum = 0;
    for (int i = 0; i < 5; i++) sum += w[(d->nwin - 1 - ago - i) % 30];
    return sum / 5;
}

void bat_detect_init(bat_detect_t *d, int boot_mv)
{
    memset(d, 0, sizeof(*d));
    d->boot_mv = boot_mv;
    d->why = "start";
}

bool bat_detect_step(bat_detect_t *d, int mv, int sag)
{
    bool restart = false;
    d->win[d->nwin % 30] = mv;
    d->win_sag[d->nwin % 30] = sag;
    d->nwin++;
    uint32_t t = d->t++;

    /* steady and in range? (an empty connector reads ~0 V or jumps around) */
    int n = d->nwin < 10 ? d->nwin : 10, lo = 99999, hi = 0;
    for (int i = 0; i < n; i++) {
        int v = d->win[(d->nwin - 1 - i) % 30];
        if (v < lo) lo = v;
        if (v > hi) hi = v;
    }
    bool plausible = mv > 2600 && mv < 4400 && hi - lo < 250;
    if (plausible) { d->ok_s++; d->bad_s = 0; } else { d->bad_s++; d->ok_s = 0; }

    if (!d->present && d->ok_s >= 5) {
        restart = d->present = true;
        d->ema = mean5(d, d->win, 0);
        d->usb = d->full = false;
        d->why = "start";
        restart_trends(d, sag);
        /* A battery that appears while the screen is already running was
         * connected on USB power: nothing else could be running it. */
        d->confirmed = false;
        if (t >= 20) d->confirmed = set_usb(d, true, "connected while running");
        /* No usable boot reading: wait for a step or a trend. */
        else if (d->boot_mv > 2600) set_usb(d, true, "boot: no drop");
    }
    if (d->present && d->bad_s >= 5) d->present = false;
    if (!d->present) return false;

    if (plausible) d->ema += (mv - d->ema) * 0.1f;

    /* On battery the display and Wi-Fi pull the cell down from its boot
     * reading. A nearly full cell gets the same test: a high voltage alone
     * does not mean USB is connected. */
    if (t < 20 && d->boot_mv > 2600) {
        int mean = mean5(d, d->win, 0);
        if (d->nwin >= 15) mean = (mean + mean5(d, d->win, 5)) / 2;
        d->boot_drop = d->boot_mv - mean;
        bool drop = d->boot_drop >= boot_limit(sag);      /* the last look in this window counts */
        restart |= set_usb(d, !drop, drop ? "boot: drop" : "boot: no drop");
        if (t == 19 && boot_limit(sag) >= BOOT_SURE) d->confirmed = true;
    }

    /* step: mean of the last 5 s against 20..25 s ago */
    if (d->nwin >= 30) {
        int step = mean5(d, d->win, 0) - mean5(d, d->win, 20);
        int now = mean5(d, d->win_sag, 0), before = mean5(d, d->win_sag, 20);
        int limit = step_limit(now > before ? now : before);
        /* dimming the display lets a cell on battery recover: not a charger */
        int eased = before > now ? 2 * (before - now) : 0;
        bool up = !d->usb && step > limit + eased, down = d->usb && step < -limit;
        if (up || down) {
            set_usb(d, up, up ? "step up" : "step down");
            restart_trends(d, sag);
            if (!d->confirmed) restart = d->confirmed = true;   /* maybe not a plug: the guess was wrong */
        }
    }

    /* Trends, in case the step was missed: over 2 minutes for small cells, over
     * 20 for big ones. A change of brightness starts them again. */
    int dsag = sag - d->trend_sag;
    if (dsag > 4 || dsag < -4) restart_trends(d, sag);
    /* A cell on USB settles by several mV when its charge finishes; one on battery
     * falls much faster than that near the top. */
    int top_fall = d->ema > 4100 ? 15 + sag / 2 : 0;
    if (++d->trend_s > 40) {      /* let the filter settle first */
        int s = d->trend_s - 41;
        if (s % 10 == 0) {
            d->fast[d->nfast % 13] = d->ema;
            if (++d->nfast > 12) {
                float c = d->ema - d->fast[(d->nfast - 13) % 13];
                if (c > 12 + sag / 4) restart |= set_usb(d, true, "rising");
                else if (c < -(top_fall ? top_fall : 8)) restart |= set_usb(d, false, "falling");
            }
        }
        if (s % 60 == 0) {
            d->slow[d->nslow % 21] = d->ema;
            d->nslow++;
            /* Only a guess so far: five minutes tell, as charging climbs faster
             * than this and a cell on battery falls faster. Near the top the
             * charger holds the voltage level instead, and it drops once when the
             * charge finishes: there, only a fall that goes on counts. */
            if (!d->confirmed && d->nslow > 5) {
                float c = d->ema - d->slow[(d->nslow - 6) % 21];
                bool rise = c > 3, fall = c < -2.5f;
                if (top_fall) {
                    rise = c > -1;
                    fall = d->nslow > 10 && c < -3.5f &&
                           d->slow[(d->nslow - 6) % 21] - d->slow[(d->nslow - 11) % 21] < -3.5f;
                }
                if (rise || fall) {
                    restart |= set_usb(d, rise, rise ? "rising after start" : "falling after start");
                    d->confirmed = true;
                }
            }
            if (d->nslow > 20) {
                float c = d->ema - d->slow[(d->nslow - 21) % 21];
                if (c > 10) restart |= set_usb(d, true, "rising slowly");
                else if (c < -(top_fall ? top_fall : 6)) restart |= set_usb(d, false, "falling slowly");
            }
        }
    }
    if (d->usb && d->ema >= BAT_FULL_MV) d->full = true;
    return restart;
}
