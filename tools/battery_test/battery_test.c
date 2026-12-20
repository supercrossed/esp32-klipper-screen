/*
 * Runs main/battery_detect.c against simulated cells.
 *   gcc -O1 -Imain -o battery_test tools/battery_test/battery_test.c main/battery_detect.c -lm
 *
 * A cell is a Li-ion or LiPo curve, a resistance, a slow part that recovers over
 * minutes, and the reading noise seen on a 5" board (3 mV steps). The charger
 * gives 500 mA, then holds 4.2 V while the current falls, then stops. The
 * resistance differs from the firmware's estimate by a factor of 0.75 to 2.
 */
#include "battery_detect.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/* Own generator, so every PC gives the same result. */
static unsigned s_seed = 1;
static int rnd(int n)
{
    s_seed = s_seed * 1103515245u + 12345u;
    return (int)((s_seed >> 16) % (unsigned)n);
}

static const float CURVE[][2] = {
    { 100, 4200 }, { 95, 4095 }, { 90, 4059 }, { 85, 4024 }, { 80, 3976 }, { 75, 3923 }, { 70, 3878 }, { 65, 3837 },
    { 60, 3788 }, { 55, 3733 }, { 50, 3690 }, { 45, 3654 }, { 40, 3624 }, { 35, 3599 }, { 30, 3570 }, { 25, 3534 },
    { 20, 3494 }, { 15, 3442 }, { 10, 3376 }, { 5, 3300 }, { 0, 3000 },
};
static const float LIPO[][2] = {
    { 100, 4200 }, { 90, 4100 }, { 79, 4000 }, { 70, 3930 }, { 60, 3870 }, { 50, 3820 }, { 42, 3790 }, { 35, 3770 },
    { 27, 3740 }, { 19, 3700 }, { 12, 3660 }, { 6, 3600 }, { 4, 3500 }, { 1, 3300 }, { 0, 3000 },
};
static int s_lipo;
static float ocv(float soc)
{
    if (s_lipo) {
        if (soc >= 100) return 4200;
        for (int i = 1; i < 15; i++)
            if (soc >= LIPO[i][0])
                return LIPO[i][1] + (soc - LIPO[i][0]) / (LIPO[i - 1][0] - LIPO[i][0]) * (LIPO[i - 1][1] - LIPO[i][1]);
        return 3000;
    }
    if (soc >= 100) return 4200;
    for (int i = 1; i < 21; i++)
        if (soc >= CURVE[i][0])
            return CURVE[i][1] + (soc - CURVE[i][0]) / 5 * (CURVE[i - 1][1] - CURVE[i][1]);
    return 3000;
}

typedef struct { float cap, soc, r, slow_mv; bool usb, done; int bright; } cell_t;

static int mohm(const cell_t *c) { return 40 + 100000 / (int)c->cap; }      /* as in battery.c */
static int load(const cell_t *c) { return 220 + 3 * c->bright; }

/* One second; returns the reading. */
static int sim(cell_t *c, float load_ma)
{
    float i = -load_ma;       /* mA into the cell */
    float rest = ocv(c->soc) + c->slow_mv;
    if (c->usb) {
        i = (4200 - rest) / c->r * 1000;
        if (i > 500) i = 500;
        if (i < 50) c->done = true;
        if (c->done) i = 0;
    } else c->done = false;
    c->soc += i / 3600 / c->cap * 100;
    if (c->soc < 0) c->soc = 0;
    c->slow_mv += (i * c->r / 1000 * 0.4f - c->slow_mv) / 150;
    float noise = (rnd(1000) + rnd(1000)) / 1000.0f * 3 - 3;
    float wobble = c->usb ? 0 : -rnd(40) * c->r / 1000;     /* Wi-Fi and printer traffic */
    return (int)((rest + i * c->r / 1000 + noise + wobble) / 3 + 0.5f) * 3;
}

static int runs, fails;

static void run(cell_t *c, bat_detect_t *d, int secs)
{
    while (secs--) bat_detect_step(d, sim(c, load(c)), load(c) * mohm(c) / 1000);
}

/* The state must be right after `grace` s and stay right to the end. */
static void expect(const char *what, cell_t *c, bat_detect_t *d, int grace, int secs)
{
    int wrong = 0, last = 0;
    for (int s = 1; s <= secs; s++) {
        run(c, d, 1);
        if (d->present ? d->usb != c->usb : s > 10) { last = s; wrong++; }
    }
    runs++;
    if (last > grace) {
        fails++;
        if (fails <= 25)
            printf("FAIL %s %-24s cap %.0f, %.0f%%, brightness %d, R %.0f/%d mOhm: wrong for %d s, last at %d s (%s)\n",
                   s_lipo ? "LiPo" : "Li-ion", what, c->cap, c->soc, c->bright, c->r, mohm(c), wrong, last, d->why);
    }
}

static void boot(cell_t *c, bat_detect_t *d)
{
    int mv = 0;
    c->done = false;
    for (int i = 0; i < 3; i++) mv = sim(c, 120);      /* before the display is on */
    if (c->usb) mv += rnd(c->r > 100 ? 7 : 5);         /* a small drop is normal on USB too */
    bat_detect_init(d, mv);
}

int main(int argc, char **argv)
{
    if (argc > 1) s_seed = strtoul(argv[1], NULL, 10);
    static const int CAPS[] = { 1000, 2000, 3000, 4000, 5000 };
    static const int BRIGHT[] = { 5, 48, 100 };
    static const int SOCS[] = { 8, 32, 50, 75, 92, 99 };
    static const float RF[] = { 0.75f, 1, 1.5f, 2 };
    for (s_lipo = 0; s_lipo < 2; s_lipo++)
    for (int a = 0; a < 5; a++) for (int b = 0; b < 3; b++) for (int s = 0; s < 6; s++) for (int f = 0; f < 4; f++) {
        cell_t c0 = { .cap = CAPS[a], .soc = SOCS[s], .bright = BRIGHT[b] };
        c0.r = mohm(&c0) * RF[f];
        bat_detect_t d;
        cell_t c = c0;
        int hour = c.soc > 20 ? 3600 : 600;

        boot(&c, &d);
        expect("start on battery", &c, &d, c.bright > 5 ? 30 : 900, hour);

        c = c0; c.usb = true;
        boot(&c, &d);
        expect("start on USB", &c, &d, c.bright > 5 ? 30 : 900, 3600);
        c.usb = false;
        expect("unplug", &c, &d, 30, hour);
        c.usb = true;
        expect("plug in", &c, &d, 30, 3600);
        c.bright = 5;   expect("dim on USB", &c, &d, 0, 1800);
        c.bright = 100; expect("brighten on USB", &c, &d, 0, 1800);

        c = c0; c.usb = true; c.soc = 99.5f;
        boot(&c, &d);
        run(&c, &d, 7200);      /* charger finished */
        expect("charged, left on USB", &c, &d, 0, 7200);
        c.usb = false;
        expect("unplug when charged", &c, &d, 30, 3600);
        c.bright = 5;   expect("dim on battery", &c, &d, 0, 1200);
        c.bright = 100; expect("brighten on battery", &c, &d, 0, 1200);
        c.bright = 5;   expect("dim again on battery", &c, &d, 0, 1200);
    }
    printf("%d checks, %d failed\n", runs, fails);
    return fails ? 1 : 0;
}
