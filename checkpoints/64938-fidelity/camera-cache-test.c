#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
static void *source_training_view_batches;
static unsigned calls; static float generation;
static void source_training_camera_clip_uncached(float eye[3],const float focus[3]){++calls;for(unsigned i=0;i<3;++i)eye[i]+=(focus[i]+generation)*0.25f;}
static struct {
    float input_eye[3],focus[3],result[3];
    bool valid;
} source_clip_cache[2];
static unsigned source_clip_next;
static void source_training_camera_forget(void)
{
    memset(source_clip_cache,0,sizeof source_clip_cache);
    source_clip_next=0;
}

static void source_training_camera_clip(float eye[3],const float focus[3])
{
    if(!source_training_view_batches){source_training_camera_clip_uncached(eye,focus);return;}
    for(unsigned i=0;i<2;++i)
        if(source_clip_cache[i].valid&&
           !memcmp(source_clip_cache[i].input_eye,eye,3*sizeof(float))&&
           !memcmp(source_clip_cache[i].focus,focus,3*sizeof(float))){
            memcpy(eye,source_clip_cache[i].result,3*sizeof(float));
            return;
        }
    const unsigned i=source_clip_next++&1u;
    memcpy(source_clip_cache[i].input_eye,eye,3*sizeof(float));
    memcpy(source_clip_cache[i].focus,focus,3*sizeof(float));
    source_training_camera_clip_uncached(eye,focus);
    memcpy(source_clip_cache[i].result,eye,3*sizeof(float));
    source_clip_cache[i].valid=true;
}


static void run(float x,float y,float g){
    float eye[3]={x,2,3},want[3]={x,2,3},focus[3]={y,5,6};
    for(unsigned i=0;i<3;++i)want[i]+=(focus[i]+g)*0.25f;
    source_training_camera_clip(eye,focus);assert(!memcmp(eye,want,sizeof eye));
}
int main(void){
    for(unsigned i=0;i<5;++i)run(1,4,0);
    assert(calls==5);
    source_training_view_batches=&calls;
    for(unsigned i=0;i<1000;++i)run(i%2?3:1,4,0);
    assert(calls==7);
    run(1,5,0);assert(calls==8);
    generation=10;source_training_camera_forget();
    run(1,4,10);run(1,4,10);assert(calls==9);
    source_training_view_batches=0;run(1,4,10);assert(calls==10);
    puts("PASS exact duplicate rays, changed focus, new geometry, unloaded world");
}

