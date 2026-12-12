#include "gk-geyser-effect-defs.h"
#include <string.h>

typedef struct { const uint8_t *ptr; size_t remaining; } Reader;

static const uint8_t *get(Reader *r,size_t n)
{
    if(n>r->remaining)return NULL;
    const uint8_t *b=r->ptr;
    r->ptr+=n;r->remaining-=n;
    return b;
}
static uint16_t u16(const uint8_t *b){return (uint16_t)(b[0]+256u*b[1]);}
static uint32_t u32(const uint8_t *b){return u16(b)+((uint32_t)u16(b+2)<<16);}
static bool same(const uint8_t *s,size_t n,const char *name)
{
    return s&&strlen(name)==n&&!memcmp(s,name,n);
}
static bool group_name(GkGeyserFxGroup *g,unsigned i)
{
    static const char *const names[GK_GEYSER_GROUPS]={
        "group-training-geyser-2","group-training-geyser-5","group-training-geyser-4",
        "group-training-geyser-6","group-training-warpgate","group-training-butterflies",
        "group-training-birds","group-training-waterfall-21","group-training-waterfall-20"
    };
    return same(g->name,g->name_len,names[i]);
}
static int launcher_slot(const GkGeyserFxDefs *d,uint32_t id)
{
    for(unsigned i=0;i<GK_GEYSER_LAUNCHERS;++i)if(d->launcher[i].id==id)return (int)i;
    return -1;
}

bool gk_geyser_fx_decode(const uint8_t *packet,size_t size,GkGeyserFxDefs *out)
{
    static const uint8_t origin[32]={
        0xaf,0x19,0x4e,0xac,0xe7,0xa6,0xe7,0x0d,0x7a,0xa3,0xd0,0x3b,0xa9,0x0d,0x6b,0x74,
        0x84,0x4e,0xce,0x8d,0x19,0xd4,0xe6,0x09,0xb7,0x1a,0xf5,0x44,0xbf,0x72,0x26,0x0d
    };
    static const char *const names[GK_GEYSER_CALLBACKS]={
        "birth-func-copy-omega-to-z","birth-func-copy-rot-color","birth-func-copy2-rot-color",
        "birth-func-random-next-time","check-drop-level-training-mist",
        "check-drop-level-training-spout-rain","tra-bird-bob-func","tra-sparticle-seagull-moon"
    };
    if(!packet||!out||size!=22810)return false;
    /* Exact owner-generated North American v1 data, not alternate or
     * corrupted particle parameters. This is an integrity check. */
    uint64_t hash=UINT64_C(0xcbf29ce484222325);
    for(size_t i=0;i<size;++i)hash=(hash^packet[i])*UINT64_C(0x100000001b3);
    if(hash!=UINT64_C(0xd8f63349d9bd33a6))return false;
    Reader r={packet,size};
    GkGeyserFxDefs result={0};
    const uint8_t *head=get(&r,48);
    if(!head||memcmp(head,"J3FP",4)||u16(head+4)!=1||
       u16(head+6)!=GK_GEYSER_GROUPS||u16(head+8)!=GK_GEYSER_LAUNCHERS||
       u16(head+10)!=GK_GEYSER_CALLBACKS||u16(head+12)!=1||
       u16(head+14)!=GK_GEYSER_FIELD_LINKS||memcmp(head+16,origin,32))return false;
    unsigned items=0,fields=0;
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i)
    {
        GkGeyserFxGroup *v=result.group+i;
        const uint8_t *h=get(&r,6);
        if(!h)return false;
        v->id=u16(h);v->name_len=u16(h+2);v->count=u16(h+4);
        if(v->id!=146+i||!v->name_len||v->name_len>64||!v->count||v->count>512)return false;
        v->name=get(&r,v->name_len);
        if(!group_name(v,i))return false;
        v->config=get(&r,24);
        if(!v->config||u16(v->config)!=v->count)return false;
        v->items=get(&r,v->count*GK_GEYSER_ITEM_STRIDE);
        if(!v->items)return false;
        items+=v->count;
    }
    for(unsigned i=0;i<GK_GEYSER_LAUNCHERS;++i)
    {
        GkGeyserFxLauncher *v=result.launcher+i;
        const uint8_t *h=get(&r,4);
        if(!h)return false;
        v->id=u16(h);v->count=u16(h+2);
        if(v->id<752||v->id>797||(i&&v->id<=v[-1].id)||!v->count||v->count>128)return false;
        v->setup=get(&r,8);
        v->fields=get(&r,v->count*GK_GEYSER_FIELD_STRIDE);
        if(!v->setup||!v->fields)return false;
        for(unsigned k=0;k<v->count;++k)
        {
            unsigned tag=u16(v->fields+k*GK_GEYSER_FIELD_STRIDE);
            if(k+1==v->count?tag!=67:tag>=67)return false;
        }
        fields+=v->count;
    }
    if(items!=302||fields!=731)return false;
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i)
        for(unsigned k=0;k<result.group[i].count;++k)
            if(launcher_slot(&result,u32(result.group[i].items+k*GK_GEYSER_ITEM_STRIDE))<0)return false;
    for(unsigned i=0;i<GK_GEYSER_CALLBACKS;++i)
    {
        const uint8_t *len=get(&r,1);
        if(!len||!*len||*len>64)return false;
        result.callback[i].count=*len;
        result.callback[i].name=get(&r,*len);
        if(!same(result.callback[i].name,*len,names[i]))return false;
    }
    result.sound=get(&r,GK_GEYSER_SOUND_BODY);
    if(!result.sound)return false;
    unsigned sound_count=0;
    for(unsigned i=0;i<GK_GEYSER_FIELD_LINKS;++i)
    {
        GkGeyserFxLink *v=result.link+i;
        const uint8_t *a=get(&r,7);
        if(!a)return false;
        v->launcher=u16(a);v->field=u16(a+2);v->kind=a[4];v->index=u16(a+5);
        const int slot=launcher_slot(&result,v->launcher);
        if(slot<0||v->field>=result.launcher[slot].count)return false;
        const uint8_t *field=result.launcher[slot].fields+v->field*GK_GEYSER_FIELD_STRIDE;
        const uint16_t tag=u16(field),flags=u16(field+2);
        if(u32(field+4))return false;
        if(v->kind==1)
        {
            if(v->index>=GK_GEYSER_CALLBACKS||(tag!=4&&tag!=49)||flags!=5)return false;
        }
        else if(v->kind==2)
        {
            if(v->index||tag!=7||flags!=4)return false;
            ++sound_count;
        }
        else return false;
        for(unsigned k=0;k<i;++k)
            if(result.link[k].launcher==v->launcher&&result.link[k].field==v->field)return false;
    }
    if(r.remaining||sound_count!=1)return false;
    *out=result;
    return true;
}
