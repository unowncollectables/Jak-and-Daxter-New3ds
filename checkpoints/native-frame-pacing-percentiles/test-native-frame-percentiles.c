#include "native-frame-window.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 JakFrameWindow w={0}; JakFrameStats s={0};uint64_t t=1;
 assert(!jak_frame_sample(&w,3,t,&s));
 for(unsigned i=0;i<120;++i){
  t+=(120-i)*1000u;
  assert(jak_frame_sample(&w,3,t,&s)==(i==119));
 }
 assert(s.intervals==120&&s.median_ticks==60500u&&s.p95_ticks==114000u&&s.worst==120000u);
 t+=JAK_PERF_HZ*6;assert(!jak_frame_sample(&w,3,t,&s));
 for(unsigned i=0;i<119;++i){t+=1234u;assert(!jak_frame_sample(&w,3,t,&s));}
 t+=100;assert(!jak_frame_sample(&w,4,t,&s));
 for(unsigned i=0;i<120;++i){t+=90000u;assert(jak_frame_sample(&w,4,t,&s)==(i==119));}
 assert(s.intervals==120&&s.median_ticks==90000u&&s.p95_ticks==90000u);
 puts("PASS: p50, p95, worst, suspend and separate scene windows");
}
