/* ROM-free guard tests, sequence and checked flush extent. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "runtime_wave_hook.c"

static int calls, failure;
static float *expected;

static int witness_flush(const void *addr,size_t size)
{
    assert(addr==expected && size==32*OUTER_WAVE_COUNT);
    calls++;
    return failure;
}

int main(void)
{
    static int8_t heights[65536];
    static uint16_t sample[OUTER_WAVE_COUNT];
    static float weights[OUTER_WAVE_COUNT];
    for (unsigned k=0;k<64;++k) heights[k*1024]=(int8_t)(k-17);
    for (unsigned n=0;n<OUTER_WAVE_COUNT;++n) weights[n]=1;
    BeachVertices b={calloc(OUTER_WAVE_NV,32),OUTER_WAVE_NV,OUTER_WAVE_NI};
    assert(b.vertices);
    expected=b.vertices+OUTER_WAVE_FIRST*8;
    CoastWaveInput wave={heights,65536,sample,weights,OUTER_WAVE_FIRST,OUTER_WAVE_COUNT};
    CoastWaveState s={0};
    assert(!apply_cutaway_wave(&s,b,&wave,1160,1,0,witness_flush));
    assert(!apply_cutaway_wave(&s,b,&wave,1159,1,1,witness_flush));
    assert(!apply_cutaway_wave(&s,b,&wave,1313,1,1,witness_flush));
    assert(!calls && expected[1]==0.f);
    assert(apply_cutaway_wave(&s,b,&wave,1160,1,1,witness_flush));
    assert(calls==1 && s.tick==2320 && expected[1]!=0.f && s.valid);
    assert(apply_cutaway_wave(&s,b,&wave,1160,1,1,witness_flush) && calls==1);
    assert(apply_cutaway_wave(&s,b,&wave,1160,2,1,witness_flush) && calls==2);
    float last_y=expected[1];
    assert(apply_cutaway_wave(&s,b,&wave,1161,2,1,witness_flush) && calls==3);
    assert(expected[1]!=last_y && expected[-1]==0.f && expected[0]==0.f);
    failure=1;
    assert(!apply_cutaway_wave(&s,b,&wave,1162,2,1,witness_flush) && !s.valid);
    assert(calls==4);
    failure=0;
    assert(apply_cutaway_wave(&s,b,&wave,1162,2,1,witness_flush) && s.valid);
    assert(calls==5);
    b.index_count--;
    assert(!apply_cutaway_wave(&s,b,&wave,1180,3,1,witness_flush) && calls==5);
    free(b.vertices);
    puts("Wave runtime glue: queue guard, artist bounds, phase/scene cache, exact flush and error fallback passed.");
}
