#include "gk-training-gpu-budget.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    GkTrainingGpuBudget s;
    GkTrainingGpuReport r;
    gk_training_gpu_clear(&s);
    assert(!gk_training_gpu_take(&s,0,1000,100,10.f,5.f,1000.,&r));
    unsigned start = UINT32_MAX-5u;
    for (unsigned i=0;i<61;i++) {
        const uint32_t n=start+i;
        const uint64_t t=(uint64_t)i*100000u;
        assert(gk_training_gpu_take(&s,n,t,20000,i%2?42.f:4.f,11.f,1000.,&r) == (i==60));
        gk_training_gpu_submit(&s,n,t+20000,45000,100+i,50000+i);
    }
    assert(r.samples==60 && r.queue_ms==1380.0 && r.scene_ms==660.0);
    assert(r.work_ms==2700.0 && r.interval_ms==4800.0 && r.acquire_ms==1200.0);
    assert(r.peak_queue_ms==42.f && r.queue_over_33==30 && r.work_over_33==60);
    assert(r.interval_over_50==60 && r.draws==7770.0 && r.triangles==3001770.0);
    assert(!gk_training_gpu_take(&s,start+62u,7000000,500,10.f,5.f,1000.,&r));
    assert(!s.pending && !s.sum.samples);
    gk_training_gpu_submit(&s,1,500,30,5,10);
    assert(!gk_training_gpu_take(&s,2,800,10,NAN,5.f,1000.,&r) && !s.pending);
    gk_training_gpu_submit(&s,2,500,30,5,10);
    assert(!gk_training_gpu_take(&s,3,499,10,10.f,5.f,1000.,&r) && !s.pending);
    gk_training_gpu_submit(&s,3,800,30,5,10);
    assert(!gk_training_gpu_take(&s,4,900,10,0.f,5.f,1000.,&r) && !s.pending);
    puts("60 correctly paired queue samples; serial wrap, interloper gap, reversed time, absent and invalid counters passed");
}
