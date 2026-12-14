#ifndef JAK_NATIVE_FRAME_WINDOW_H
#define JAK_NATIVE_FRAME_WINDOW_H
#include <stdbool.h>
#include <stdint.h>

enum { JAK_PERF_WINDOW = 120 };
#define JAK_PERF_HZ UINT64_C(268123480)
#define JAK_PERF_50MS (JAK_PERF_HZ / 20u)
#define JAK_PERF_100MS (JAK_PERF_HZ / 10u)

typedef struct {
    uint64_t ticks, worst;
    unsigned intervals, above_50, above_100;
} JakFrameStats;

typedef struct {
    uint64_t prev;
    unsigned scene;
    bool started;
    JakFrameStats recent;
} JakFrameWindow;

/* Compare completed loop iterations of the same render path. A scene change,
   suspend, or first sample should not be counted as a normal interval. */
static inline bool jak_frame_sample(JakFrameWindow *w, unsigned scene, uint64_t now, JakFrameStats *out)
{
    if (!w->started || scene != w->scene || now < w->prev ||
        now - w->prev > JAK_PERF_HZ * 5u) {
        w->started = true;
        w->scene = scene;
        w->prev = now;
        w->recent = (JakFrameStats){0};
        return false;
    }
    const uint64_t dt = now - w->prev;
    w->prev = now;
    w->recent.ticks += dt;
    if (dt > w->recent.worst) w->recent.worst = dt;
    w->recent.above_50 += dt > JAK_PERF_50MS;
    w->recent.above_100 += dt > JAK_PERF_100MS;
    if (++w->recent.intervals < JAK_PERF_WINDOW) return false;
    *out = w->recent;
    w->recent = (JakFrameStats){0};
    return true;
}
#endif
