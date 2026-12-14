#include "gk-native-sbk-meta.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void put32(uint8_t *p,uint32_t n) {
    for(unsigned i=0;i<4;++i)p[i]=(uint8_t)(n>>(8*i));
}
int main(void) {
    uint8_t b[4992]={0};
    const unsigned base=2048,head=base+24,sample=base+512;
    put32(b+20,2);
    memcpy(b+24,"synthetic",9);
    memcpy(b+44,"other",5);put32(b+40,0x71230003u);
    put32(b+base,3);put32(b+base+4,2);put32(b+base+8,24);
    put32(b+base+12,256);put32(b+base+16,512);put32(b+base+20,64);
    memcpy(b+head,"SBlk",4);put32(b+head+4,1);
    b[head+22]=2;b[head+24]=2;
    put32(b+head+28,52);put32(b+head+32,76);
    b[head+52]=95;b[head+56]=1;b[head+54]=47;
    b[head+64]=109;b[head+68]=1;put32(b+head+72,40);
    uint8_t *g=b+head+76;
    put32(g,1);put32(g+4,4);g[9]=73;g[10]=86;g[11]=124;g[12]=220;g[16]=2;g[17]=0xfe;
    put32(g+40,1);put32(g+64,32);g[49]=115;g[50]=104;
    for(unsigned i=0;i<4;++i){
        b[sample+16*i]=0x1a;
        b[sample+16*i+2]=(uint8_t)(0x10+i);
    }
    b[sample+17]=1;b[sample+33]=6;b[sample+49]=3;
    GkSbk bank;
    GkSbkTone q[GK_SBK_MAX_TONES];
    assert(gk_sbk_open(&bank,b,sizeof(b)));
    assert(gk_sbk_find(&bank,"synthetic",q)==1);
    assert(q[0].adpcm==b+sample && q[0].blocks==2 && q[0].delay_ticks==4 && !q[0].repeat);
    assert(q[0].tone_gain==73 && q[0].cue_gain==95 && q[0].center_note==86 && q[0].center_fine==124);
    assert(q[0].pitch_bend_low==2 && q[0].pitch_bend_high==-2 && q[0].falloff==0x71230003u && q[0].tone_pan==220 && q[0].cue_pan==47);
    assert(gk_sbk_find(&bank,"other",q)==1 && q[0].repeat && q[0].sample_offset==32 && q[0].loop_block==0);
    assert(!gk_sbk_find(&bank,"synthetic-longer",q));
    b[sample+33]=2;
    assert(gk_sbk_find(&bank,"other",q)==1 && q[0].loop_block==UINT32_MAX);
    b[sample+33]=6; b[sample+49]=7;
    assert(gk_sbk_find(&bank,"other",q)==1 && q[0].loop_block==UINT32_MAX);
    b[sample+49]=3;
    b[sample+16]=0x1f;assert(!gk_sbk_find(&bank,"synthetic",q));b[sample+16]=0x1a;
    put32(g+24,0xffffffffu);assert(!gk_sbk_find(&bank,"synthetic",q));put32(g+24,0);
    put32(g+4,2401);assert(!gk_sbk_find(&bank,"synthetic",q));put32(g+4,4);
    put32(b+head+60,640);assert(!gk_sbk_find(&bank,"synthetic",q));put32(b+head+60,0);
    memcpy(b+44,"synthetic",9);assert(!gk_sbk_find(&bank,"synthetic",q));
    assert(!gk_sbk_open(&bank,b,sample+63) && !bank.data);
    assert(!gk_sbk_open(&bank,b,2048) && !bank.data);
    puts("SBK catalog, sample boundaries, repeat/end flags, and corrupt spans passed.");
}
