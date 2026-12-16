#ifndef GK_TRAINING_GPU_BUDGET_H
#define GK_TRAINING_GPU_BUDGET_H
#include <stdbool.h>
#include <float.h>
#include <stdint.h>
#include <string.h>

enum { GK_TRAINING_GPU_WINDOW = 60 };
typedef struct {
    double queue_ms, scene_ms, work_ms, interval_ms, acquire_ms;
    double draws, triangles;
    float peak_queue_ms;
    unsigned samples, queue_over_33, work_over_33, interval_over_50;
} GkTrainingGpuReport;

typedef struct {
    uint32_t serial;
    uint64_t submitted, work;
    uint64_t draws, triangles;
    bool pending;
    GkTrainingGpuReport sum;
} GkTrainingGpuBudget;

static inline void gk_training_gpu_clear(GkTrainingGpuBudget *s)
{
    memset(s, 0, sizeof(*s));
}

/* One previous submission, consumed at the next already-synchronous
 * Training acquire. Never wait or submit to the queue from this probe. */
static inline bool gk_training_gpu_take(GkTrainingGpuBudget *s,
    uint32_t serial, uint64_t acquired, uint64_t wait, float queue_ms,
    float scene_ms, double ticks_per_ms, GkTrainingGpuReport *out)
{
    if (!s->pending || s->serial + 1u != serial || acquired < s->submitted ||
        !(queue_ms > 0.f && queue_ms <= 5000.f) ||
        !(scene_ms > 0.f && scene_ms <= 5000.f) ||
        !(ticks_per_ms > 0.0 && ticks_per_ms <= DBL_MAX)) {
        gk_training_gpu_clear(s);
        return false;
    }
    s->pending = false;
    GkTrainingGpuReport *a = &s->sum;
    const double work_ms = s->work / ticks_per_ms;
    const double interval_ms = (acquired - s->submitted) / ticks_per_ms;
    a->queue_ms += queue_ms;
    a->scene_ms += scene_ms;
    a->work_ms += work_ms;
    a->interval_ms += interval_ms;
    a->acquire_ms += wait / ticks_per_ms;
    a->draws += (double)s->draws;
    a->triangles += (double)s->triangles;
    if (queue_ms > a->peak_queue_ms) a->peak_queue_ms = queue_ms;
    a->queue_over_33 += queue_ms > (1000.f / 30.f);
    a->work_over_33 += work_ms > (1000.0 / 30.0);
    a->interval_over_50 += interval_ms > 50.0;
    if (++a->samples < GK_TRAINING_GPU_WINDOW) return false;
    *out = *a;
    memset(a, 0, sizeof(*a));
    return true;
}

static inline void gk_training_gpu_submit(GkTrainingGpuBudget *s,
    uint32_t serial, uint64_t submitted, uint64_t work,
    uint64_t draws, uint64_t triangles)
{
    s->serial = serial;
    s->submitted = submitted;
    s->work = work;
    s->draws = draws;
    s->triangles = triangles;
    s->pending = true;
}
#endif
