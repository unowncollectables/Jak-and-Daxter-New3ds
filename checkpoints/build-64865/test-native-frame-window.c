#include "native-frame-window.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    JakFrameWindow w={0};
    JakFrameStats s={0};
    const uint64_t tick=JAK_PERF_HZ/60u;
    uint64_t now=11;
    assert(!jak_frame_sample(&w, 0, now, &s));
    for(unsigned i=0;i<JAK_PERF_WINDOW;++i)
        assert(jak_frame_sample(&w, 0, now+=tick, &s)==(i==JAK_PERF_WINDOW-1));
    assert(s.intervals==120 && s.ticks==120*tick && s.worst==tick && !s.above_50 && !s.above_100);
    for(unsigned i=0;i<47u;++i) assert(!jak_frame_sample(&w, 0, now+=tick, &s));
    assert(!jak_frame_sample(&w, 1, now+=JAK_PERF_HZ, &s));
    assert(!w.recent.intervals);
    assert(!jak_frame_sample(&w, 1, now+=JAK_PERF_50MS, &s));
    assert(!jak_frame_sample(&w, 1, now+=JAK_PERF_50MS+1, &s));
    assert(!jak_frame_sample(&w, 1, now+=JAK_PERF_100MS, &s));
    assert(!jak_frame_sample(&w, 1, now+=JAK_PERF_100MS+1, &s));
    for(unsigned i=4;i<JAK_PERF_WINDOW;++i)
        assert(jak_frame_sample(&w, 1, now+=tick, &s)==(i==JAK_PERF_WINDOW-1));
    assert(s.above_50==3 && s.above_100==1 && s.worst==JAK_PERF_100MS+1);
    assert(s.ticks==2*JAK_PERF_50MS+2*JAK_PERF_100MS+2+116*tick);
    assert(!jak_frame_sample(&w, 1, now+=6*JAK_PERF_HZ, &s) && !w.recent.intervals);
    assert(!jak_frame_sample(&w, 1, 0, &s) && !w.recent.intervals);
    for(unsigned i=0;i<JAK_PERF_WINDOW;++i)
        assert(jak_frame_sample(&w, 1, (i+1)*tick, &s)==(i==JAK_PERF_WINDOW-1));
    puts("PASS 120-interval means and worst interval; 50/100ms edges; scene/suspend isolation; cold clock restart");
}
