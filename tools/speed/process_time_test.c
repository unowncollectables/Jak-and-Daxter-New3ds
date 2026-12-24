/* gklite.c's clock for each type of process (WORLDPERF ... processes): the
 * block itself, cut from gklite.c by process_time_test.sh, with a clock and a
 * GOAL memory made up here. Threads that run threads, a throw that leaves
 * several at once, more types than places. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define JAK_FRAME_TRACE 1
#define GKF(o) ((uint32_t)(o) - 4u)
#define MEM 0x40000u
static uint8_t mem[MEM], *gk_ee_base = mem;
static uint64_t now;
uint64_t svcGetSystemTick(void) { return now; }
static uint32_t ee32(uint32_t o) { uint32_t v; memcpy(&v, mem + o, 4); return v; }
static void put32(uint32_t o, uint32_t v) { memcpy(mem + o, &v, 4); }
static bool gt_valid_word(uint32_t o) { return !(o & 3u) && o >= 0x1000u && o <= MEM - 4u; }
/* kinds: 0x100 process, 0x200 string, others by number */
static uint32_t gk_type_offset(const char *n) { return !strcmp(n, "process") ? 0x100u : !strcmp(n, "string") ? 0x200u : 0u; }
static const char *gk_symbol_name(uint32_t v) { return v == 0x44u ? "display" : "?"; }
static const char *source_actor_type_name(uint32_t k)
{
    static char b[4][16]; static int i; char *o = b[i++ & 3];
    if (k == 0x100u) return "process";
    if (!k) return NULL;
    snprintf(o, 16, "type-%u", (unsigned)k); return o;
}
static int gt_depth;
#include "process_time_block.inc"
static uint32_t proc(uint32_t at, uint32_t kind, uint32_t name) { put32(at - 4u, kind); put32(at, name); return at; }
/* gt_run's two halves, and gt_abandon_to_depth */
static void enter(uint32_t pp)
{
    GT_TIME_CHARGE();
    gt_time_at[gt_depth] = (uint8_t)gt_time_slot(pp);
    gt_times[gt_time_at[gt_depth]].runs++;
    gt_depth++;
}
static void leave(void) { GT_TIME_CHARGE(); gt_depth--; }
#define US(n) (now += (uint64_t)(n) * 268123480ull / 1000000ull + 1u)
static int bad;
static void want(const char *got, const char *w) { if (strcmp(got, w)) { printf("got  %s\nwant %s\n", got, w); bad = 1; } }
int main(void)
{
    char line[420];
    put32(0x2000 - 4, 0x200u); put32(0x2000, 6u); memcpy(mem + 0x2004, "ticker", 7);
    const uint32_t farmer = proc(0x3000, 7u, 0), disp = proc(0x3100, 0x100u, 0x44u), tick = proc(0x3200, 0x100u, 0x2000u),
                   crab = proc(0x3300, 8u, 0), crab2 = proc(0x3400, 8u, 0);
    for (int f = 0; f < 2; ++f) {
        US(5000); /* outside every thread: not counted */
        enter(disp); US(300); enter(farmer); US(1000); leave(); US(200); leave();
        enter(tick); US(50); leave();
        enter(crab); US(40); enter(crab2); US(60); leave(); leave();
        /* a throw out of two threads at once: both had their time */
        enter(crab); US(10); enter(farmer); US(20); GT_TIME_CHARGE(); gt_depth = 0; US(777);
    }
    uint64_t all = gk_process_times(line, sizeof line, 2u);
    want(line, " type-7=1020/2.0 process(display)=500/1.0 type-8=110/3.0 process(ticker)=50/1.0");
    if (all * 1000000ull / 268123480ull / 2u != 1680u) { printf("all %llu\n", (unsigned long long)(all / 536u)); bad = 1; }
    if (gk_process_times(line, sizeof line, 2u) || line[0]) { printf("not reset: %s\n", line); bad = 1; }
    /* asked for while a thread runs: that thread keeps its place */
    enter(farmer); US(30);
    (void)gk_process_times(line, sizeof line, 1u);
    US(100); leave();
    (void)gk_process_times(line, sizeof line, 1u);
    if (strncmp(line, " type-7=1", 9)) { printf("running: %s\n", line); bad = 1; }
    /* more types than places, and a short line */
    for (uint32_t i = 0; i < 400u; ++i) { enter(proc(0x5000u + 16u * i, 1000u + i, 0)); US(i + 1u); leave(); }
    char small[40];
    all = gk_process_times(small, sizeof small, 1u);
    if (strlen(small) >= sizeof small || all * 1000000ull / 268123480ull < 80200u) { printf("many: %s %llu\n", small, (unsigned long long)all); bad = 1; }
    puts(bad ? "process times: WRONG" : "process times: ALL PASS");
    return bad;
}
