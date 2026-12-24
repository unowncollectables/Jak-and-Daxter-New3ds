/* The console's side of the game's option menu.
 *
 * scf-get-time: the console's clock, as sceCdReadClock gives it. The game
 * writes the date into each save and shows it on the file screens; without
 * this every save said 0/0/2000 00:00.
 *
 * JAK_PS2_MENU (off until tested): the menu as the PS2 game has it. The
 * compiled engine is OpenGOAL's, whose PC side changes three things that
 * its own PC option screens then make up for, and this port has none of
 * those screens:
 *  - progress-pc.gc replaces the menu's drawing with smaller, tighter rows
 *    for its longer lists. The game's own handlers go back in.
 *  - with use-vis? off, the PC side works out the aspect ratio from its
 *    window and sets the HUD's and the camera's every frame, so the menu's
 *    "Aspect ratio" did nothing. use-vis? on is OpenGOAL's name for the PS2
 *    way: 16:9 narrows the camera's height and the HUD's width, and the HUD
 *    here then takes the whole screen (gk_hud_window). It also brings the
 *    PS2's first-person view sprites and file screen layout.
 *    The title keeps the PC way (its logo scene has a version for screens
 *    wider than 4:3) and is given the player's ratio directly.
 *  - "Center screen" moved the PS2's picture on the television
 *    (set-display-env). Here it moves the picture on the top screen. */
#include "gk-native-options.h"
#include "gklite.h"
#include <string.h>
#include <time.h>
#ifndef JAK_PS2_MENU
#define JAK_PS2_MENU 0
#endif

static uint8_t bcd(int v) { return (uint8_t)(v / 10 % 10 << 4 | v % 10); }

static uint32_t scf_get_time(uint32_t out)
{
    /* scf-time: stat second minute hour week day month year; stat 0 is good.
     * GOAL passes a process stack address too, always as host - EE base. */
    if (!out || out >= 0xC0000000u) return 0;
    uint8_t *p = gk_ee_base + out;
    const time_t now = time(NULL);
    struct tm t;
    memset(p, 0, 8);
    if (now == (time_t)-1 || !localtime_r(&now, &t)) {
        p[0] = 1;
        return 0;
    }
    p[1] = bcd(t.tm_sec);
    p[2] = bcd(t.tm_min);
    p[3] = bcd(t.tm_hour);
    p[4] = bcd(t.tm_wday);
    p[5] = bcd(t.tm_mday);
    p[6] = bcd(t.tm_mon + 1);
    p[7] = bcd(t.tm_year % 100);
    return 0;
}

void gk_native_options_register(void)
{
    gk_set_sym_value("scf-get-time", (uint32_t)((uintptr_t)scf_get_time - (uintptr_t)gk_ee_base));
}

#if JAK_PS2_MENU
/* setting-control: current at +12, default at +428 (setting-data, 208 bytes
 * each, target between them); aspect-ratio +72, screenx +32, screeny +36 */
enum { CURRENT = 12, DEFAULT = 428, SCREENX = 32, SCREENY = 36, ASPECT = 72,
       PC_ASPECT = 96, PC_USE_VIS = 320, STATE_CODE = 12, STATE_POST = 20, STATE_ENTER = 24 };

static uint32_t rd(uint32_t p)
{
    uint32_t v = 0;
    if (p >= 0x10000u && p <= GK_EE_SIZE - 4u) memcpy(&v, gk_ee_base + p, 4);
    return v;
}
static float rdf(uint32_t p)
{
    const uint32_t v = rd(p);
    float f;
    memcpy(&f, &v, 4);
    return f;
}
static void wr(uint32_t p, uint32_t v) { memcpy(gk_ee_base + p, &v, 4); }
static void wrf(uint32_t p, float f) { memcpy(gk_ee_base + p, &f, 4); }
static uint32_t symbol(const char *name)
{
    const int i = gk_sym_index(name);
    return i < 0 ? 0 : GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)i) * GK_SYM_SLOT;
}
static uint32_t typed(const char *name, const char *type)
{
    const uint32_t p = gk_sym_value(name), t = gk_type_offset(type);
    return t && p >= 0x10004u && p < GK_EE_SIZE - 1024u && rd(p - 4u) == t ? p : 0;
}

/* The handlers defstate gave the menu's states, by the compiler's names for
 * them; the PC ones they go in for are checked first. */
static void stock_menu_handlers(void)
{
    static const struct { const char *state; unsigned at; const char *pc, *ps2; } swap[] = {
        { "progress-normal", STATE_CODE, "anon-function-1204", "anon-function-594" },
        { "progress-normal", STATE_POST, "anon-function-1202", "anon-function-592" },
        { "progress-coming-in", STATE_POST, "anon-function-1202", "anon-function-592" },
        { "progress-going-out", STATE_POST, "anon-function-1202", "anon-function-592" },
        { "progress-going-out", STATE_ENTER, "anon-function-1203", "anon-function-93" },
    };
    const unsigned n = sizeof swap / sizeof *swap;
    for (unsigned i = 0; i < n; ++i) {
        const uint32_t s = typed(swap[i].state, "state"), pc = gk_func_value(swap[i].pc);
        if (!s || !pc || !gk_func_value(swap[i].ps2) || rd(s + swap[i].at) != pc) {
            gk_logf("MENU keeps the PC game's drawing: %s +%u is not the one expected", swap[i].state, swap[i].at);
            return;
        }
    }
    for (unsigned i = 0; i < n; ++i)
        wr(typed(swap[i].state, "state") + swap[i].at, gk_func_value(swap[i].ps2));
    gk_logf("MENU drawn by the PS2 game's own handlers");
}

void gk_native_options_frame(void)
{
    static uint32_t title, wide;
    static int shown = -1;
    if (!gk_ee_base) return;
    const uint32_t set = typed("*setting-control*", "setting-control");
    const uint32_t pc = typed("*pc-settings*", "pc-settings-jak1");
    if (!set || !pc) return;
    if (!title) {
        title = symbol("title");
        wide = symbol("aspect16x9");
        stock_menu_handlers();
    }
    const uint32_t target = gk_sym_value("*target*");
    const uint32_t level = target == GK_SYMTAB_OFF ? 0 : rd(target + 472u);
    const int play = level >= 0x10000u && rd(level) != title;
    wr(pc + PC_USE_VIS, GK_SYMTAB_OFF + (play ? GK_SYM_SLOT : 0u));
    if (!play) {
        const float a = rd(set + DEFAULT + ASPECT) == wide ? 16.f / 9.f : 4.f / 3.f;
        wrf(pc + PC_ASPECT, a);
        wrf(pc + PC_ASPECT + 4u, a * 0.75f);
        wrf(pc + PC_ASPECT + 8u, 1.f / (a * 0.75f));
    }
    const int now = play | (rdf(pc + PC_ASPECT) > 1.5f) << 1;
    if (now != shown) {
        gk_logf("MENU screen: %s, HUD %s", play ? "PS2" : "title", now & 2 ? "16:9" : "4:3");
        shown = now;
    }
}
#else
void gk_native_options_frame(void) {}
#endif

void gk_hud_window(float *left, float *width)
{
    *left = 40.f;
    *width = 320.f;
#if JAK_PS2_MENU
    const uint32_t pc = typed("*pc-settings*", "pc-settings-jak1");
    if (pc && rdf(pc + PC_ASPECT) > 1.5f) {
        *left = 0.f;
        *width = 400.f;
    }
#endif
}

void gk_screen_shift(int *x, int *y)
{
    *x = *y = 0;
#if JAK_PS2_MENU
    const uint32_t set = typed("*setting-control*", "setting-control");
    if (!set) return;
    /* The menu allows 96 and 48 each way from 0; NTSC's middle is y = 8
     * (set-video-mode). update-settings halves screenx into pixels of the
     * 512-wide picture; screeny counts the 448 lines of the television. */
    const int sx = (int32_t)rd(set + CURRENT + SCREENX), sy = (int32_t)rd(set + CURRENT + SCREENY) - 8;
    if (sx < -96 || sx > 96 || sy < -96 || sy > 96) return;
    float left, width;
    gk_hud_window(&left, &width);
    *x = (int)((float)sx * 0.5f * width / 512.f + (sx < 0 ? -0.5f : 0.5f));
    *y = (int)((float)sy * 240.f / 448.f + (sy < 0 ? -0.5f : 0.5f));
#endif
}
