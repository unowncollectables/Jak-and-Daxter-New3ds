#include "gk-native-sbk-meta.h"
#include <string.h>
enum { CUE_CATALOG=24,CATALOG_ITEM=20,CUE_ITEM=12,TONE_ITEM=40,BLOCK=16 };

static unsigned r16(const uint8_t *p) {
    return (unsigned)p[0] | ((unsigned)p[1]<<8);
}
static size_t r32(const uint8_t *p) {
    return (size_t)r16(p) | ((size_t)r16(p+2)<<16);
}
static int16_t s16(const uint8_t *p) {
    const unsigned v=r16(p);
    return (int16_t)(v<32768u?(int)v:(int)v-65536);
}
static int8_t s8(uint8_t v){return (int8_t)(v<128u?(int)v:(int)v-256);}
static bool interval(size_t base,size_t len,size_t end) {
    return base<=end && len<=end-base;
}
bool gk_sbk_open(GkSbk *out,const void *bytes,size_t size) {
    if(!out)return false;
    *out=(GkSbk){0};
    if(!bytes||size<=48||size>=16u*1024u*1024u)return false;
    const uint8_t *b=bytes;
    const size_t n=r32(b+20);
    if(!n||n>2048||!interval(CUE_CATALOG,CATALOG_ITEM*n,size))return false;
    GkSbk found={0};
    for(size_t at=2048;at<size-56;at+=2048){
        if(at<CUE_CATALOG+CATALOG_ITEM*n||memcmp(b+at+24,"SBlk",4)||
           r32(b+at)!=3||r32(b+at+4)!=2||r32(b+at+8)!=24)continue;
        const size_t head_size=r32(b+at+12),data_off=r32(b+at+16),data_size=r32(b+at+20);
        const size_t h=at+24;
        if(data_off<24||head_size<52||head_size>data_off-24||
           !interval(at,data_off,size)||!data_size||!interval(at+data_off,data_size,size)||
           r32(b+h+4)!=1||r16(b+h+22)!=n)continue;
        const unsigned nt=r16(b+h+24);
        const size_t cue=r32(b+h+28),tone=r32(b+h+32);
        if(!nt||cue<52||!interval(cue,CUE_ITEM*n,tone)||
           !interval(tone,TONE_ITEM*nt,head_size))continue;
        if(found.data)return false;
        found=(GkSbk){b,size,at+data_off,data_size,h+tone,h+cue,nt,(unsigned)n};
    }
    if(!found.data)return false;
    *out=found;
    return true;
}
static bool tone_read(const GkSbk *p,const uint8_t *g,const uint8_t *cue,uint32_t falloff,GkSbkTone *out) {
    const size_t off=r32(g+24), delay=r32(g+4);
    if(r32(g)!=1||off%16||off>=p->sample_size||delay>2400)return false;
    size_t end=p->sample_size;
    const uint8_t *b=p->data;
    for(unsigned i=0;i<p->tone_count;++i){
        const uint8_t *ref=b+p->tone_table+i*TONE_ITEM;
        const size_t here=r32(ref+24);
        if(r32(ref)==1 && here>off && here<end && here%16==0)end=here;
    }
    const uint8_t *start=b+p->sample_base+off;
    static const uint8_t empty[16]={0};
    size_t count=0;
    bool repeat=false,nonzero=false,ambiguous=false,repeat_end=false;
    uint32_t loop=UINT32_MAX;
    for(size_t i=off;interval(i,BLOCK,end);i+=BLOCK){
        const uint8_t *s=b+p->sample_base+i;
        if((s[0]>>4)>4u||(s[0]&15u)>12u)return false;
        const bool zero=!memcmp(s,empty,BLOCK);
        if(i!=off&&zero)break;
        if(!zero)nonzero=true;
        if(s[1]&4u){
            if(loop!=UINT32_MAX)ambiguous=true;
            else loop=(uint32_t)count;
        }
        ++count;
        repeat|=(s[1]&2u)!=0;
        if(s[1]&1u){repeat_end=(s[1]&2u)!=0;break;}
    }
    if(!nonzero||count<2)return false;
    if(ambiguous||!repeat_end||loop>=count-1u)loop=UINT32_MAX;
    *out=(GkSbkTone){start,(uint32_t)count,(uint32_t)delay,(uint32_t)off,g[10],g[11],g[9],cue[0],repeat,
                   s8(g[16]),s8(g[17]),s16(g+12),s16(cue+2),falloff,loop};
    return true;
}
unsigned gk_sbk_find(const GkSbk *p,const char *name,GkSbkTone *out) {
    if(!p||!p->data||!name||!out||!p->cue_count||p->cue_count>2048||!p->tone_count||
       p->tone_count>UINT16_MAX||!p->sample_size||
       !interval(CUE_CATALOG,CATALOG_ITEM*p->cue_count,p->length)||
       !interval(p->cue_table,CUE_ITEM*p->cue_count,p->length)||
       !interval(p->tone_table,TONE_ITEM*p->tone_count,p->length)||
       !interval(p->sample_base,p->sample_size,p->length))return 0;
    size_t n=0;
    while(n<=16 && name[n])++n;
    if(n<1||n>16)return 0;
    const uint8_t *catalog=p->data+CUE_CATALOG;
    unsigned key=p->cue_count;
    for(unsigned k=0;k<p->cue_count;++k){
        const uint8_t *row=catalog+k*CATALOG_ITEM;
        if(memcmp(row,name,n)||(n<16&&row[n]))continue;
        if(key!=p->cue_count)return 0;
        key=k;
    }
    if(key==p->cue_count)return 0;
    const uint8_t *cue=p->data+p->cue_table+CUE_ITEM*key;
    const unsigned count=cue[4];
    const size_t relative=r32(cue+8);
    if(!count||count>GK_SBK_MAX_TONES||relative%TONE_ITEM||
       !interval(relative,TONE_ITEM*count,TONE_ITEM*p->tone_count))return 0;
    const uint8_t *tones=p->data+p->tone_table+relative;
    const uint32_t falloff=(uint32_t)r32(catalog+key*CATALOG_ITEM+16);
    GkSbkTone resolved[GK_SBK_MAX_TONES];
    for(unsigned i=0;i<count;++i)
        if(!tone_read(p,tones+i*TONE_ITEM,cue,falloff,resolved+i))return 0;
    memcpy(out,resolved,count*sizeof(*out));
    return count;
}
