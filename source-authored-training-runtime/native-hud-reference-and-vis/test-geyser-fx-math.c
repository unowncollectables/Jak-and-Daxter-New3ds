#include "gk-geyser-authored-fx-math.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void)
{
    float y;
    assert(gk_geyser_fx_birds_bob(4096,0,&y)&&y==4096);
    assert(gk_geyser_fx_birds_bob(4096,75,&y)&&fabsf(y-2048)<.001f);
    assert(gk_geyser_fx_birds_bob(4096,225,&y)&&fabsf(y-6144)<.001f);
    float a,b;
    assert(gk_geyser_fx_birds_bob(4096,55,&a));
    assert(gk_geyser_fx_birds_bob(4096,355,&b)&&a==b);
    assert(!gk_geyser_fx_birds_bob(NAN,75,&y));
    assert(gk_geyser_fx_seagull_moon(0,&y)&&y==-16384);
    assert(gk_geyser_fx_seagull_moon(16384,&y)&&y==0);
    assert(gk_geyser_fx_seagull_moon(49152,&y)&&y==-32768);
    assert(gk_geyser_fx_seagull_moon(65535.9f,&y)&&y==-16385);
    assert(!gk_geyser_fx_seagull_moon(INFINITY,&y));
    assert(gk_geyser_fx_drop_crossed(66559,66560));
    assert(!gk_geyser_fx_drop_crossed(66560,66560));
    assert(!gk_geyser_fx_drop_crossed(NAN,66560));
    puts("PASS: original bird periodicity, signed 16-bit phase and strict lake-surface crossing");
}
