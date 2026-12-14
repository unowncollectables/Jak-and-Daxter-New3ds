#include "gk-geyser-effect-defs.h"
#include <string.h>

typedef struct { uint8_t *base; size_t cursor; } NativeFxWriter;

static void put32(uint8_t *p,uint32_t x)
{
    p[0]=x;p[1]=x>>8;p[2]=x>>16;p[3]=x>>24;
}
static bool word_pointer(uint32_t p){return p>=0x1000u&&p<0x04000000u&&!(p&3u);}
static size_t alloc(NativeFxWriter *w,size_t bytes)
{
    const size_t at=(w->cursor+15u)&~15u;
    if(bytes>GK_GEYSER_EE_ARENA_BYTES-at)return SIZE_MAX;
    w->cursor=at+bytes;
    return at;
}

bool gk_geyser_fx_materialize(const GkGeyserFxDefs *defs,const GkGeyserFxBindings *b,
                              uint8_t *arena,size_t bytes,uint32_t ee,
                              GkGeyserFxAddresses *out)
{
    if(!defs||!b||!arena||!out||bytes<GK_GEYSER_EE_ARENA_BYTES||
       !word_pointer(ee)||ee&15u||ee>0x04000000u-GK_GEYSER_EE_ARENA_BYTES||
       !word_pointer(b->group_type)||!word_pointer(b->launcher_type)||
       !word_pointer(b->string_type)||!word_pointer(b->sound_type)||!defs->sound)return false;
    for(unsigned i=0;i<GK_GEYSER_CALLBACKS;++i)
        if(!word_pointer(b->callback_cells[i])||b->callback_cells[i]<0x1008u||
           b->callback_cells[i]>=0xc000u||b->callback_cells[i]&7u)return false;
    NativeFxWriter w={arena,0};
    GkGeyserFxAddresses a={0};
    size_t go[GK_GEYSER_GROUPS],label[GK_GEYSER_GROUPS],items[GK_GEYSER_GROUPS];
    size_t lo[GK_GEYSER_LAUNCHERS],fields[GK_GEYSER_LAUNCHERS];
    size_t fix_at[GK_GEYSER_FIELD_LINKS];
    unsigned nitems=0,nfields=0;
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i)
    {
        const GkGeyserFxGroup *v=defs->group+i;
        if(!v->name||!v->config||!v->items||!v->name_len||v->name_len>64||
           !v->count||v->count>512)return false;
        go[i]=alloc(&w,48);
        label[i]=alloc(&w,9u+v->name_len);
        items[i]=alloc(&w,v->count*GK_GEYSER_ITEM_STRIDE);
        if(go[i]==SIZE_MAX||label[i]==SIZE_MAX||items[i]==SIZE_MAX)return false;
        a.group[i]=ee+(uint32_t)go[i]+4u;
        nitems+=v->count;
    }
    for(unsigned i=0;i<GK_GEYSER_LAUNCHERS;++i)
    {
        const GkGeyserFxLauncher *v=defs->launcher+i;
        if(!v->setup||!v->fields||!v->count||v->count>128)return false;
        lo[i]=alloc(&w,16);
        fields[i]=alloc(&w,v->count*GK_GEYSER_FIELD_STRIDE);
        if(lo[i]==SIZE_MAX||fields[i]==SIZE_MAX)return false;
        a.launcher[i]=ee+(uint32_t)lo[i]+4u;
        nfields+=v->count;
    }
    const size_t snd=alloc(&w,4+GK_GEYSER_SOUND_BODY);
    if(snd==SIZE_MAX||nitems!=302||nfields!=731)return false;
    for(unsigned j=0;j<GK_GEYSER_FIELD_LINKS;++j)
    {
        const GkGeyserFxLink *l=defs->link+j;
        unsigned i;
        for(i=0;i<GK_GEYSER_LAUNCHERS&&defs->launcher[i].id!=l->launcher;++i){}
        if(i==GK_GEYSER_LAUNCHERS||l->field>=defs->launcher[i].count||
           !((l->kind==1&&l->index<GK_GEYSER_CALLBACKS)||(l->kind==2&&l->index==0)))return false;
        fix_at[j]=fields[i]+l->field*GK_GEYSER_FIELD_STRIDE+4;
    }
    /* No source input is changed. No writes happen before all allocation
     * and reference checks succeed. The live tables are not in this arena. */
    memset(w.base,0,GK_GEYSER_EE_ARENA_BYTES);
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i)
    {
        const GkGeyserFxGroup *v=defs->group+i;
        uint8_t *g=w.base+go[i],*name=w.base+label[i];
        put32(g,b->group_type); memcpy(g+4,v->config,8);
        put32(g+12,ee+(uint32_t)label[i]+4);
        put32(g+16,ee+(uint32_t)items[i]);
        memcpy(g+32,v->config+8,16);
        put32(name,b->string_type);put32(name+4,v->name_len);
        memcpy(name+8,v->name,v->name_len);
        memcpy(w.base+items[i],v->items,v->count*GK_GEYSER_ITEM_STRIDE);
    }
    for(unsigned i=0;i<GK_GEYSER_LAUNCHERS;++i)
    {
        const GkGeyserFxLauncher *v=defs->launcher+i;
        uint8_t *p=w.base+lo[i];
        put32(p,b->launcher_type);memcpy(p+4,v->setup,8);
        put32(p+12,ee+(uint32_t)fields[i]);
        memcpy(w.base+fields[i],v->fields,v->count*GK_GEYSER_FIELD_STRIDE);
    }
    put32(w.base+snd,b->sound_type);
    memcpy(w.base+snd+4,defs->sound,GK_GEYSER_SOUND_BODY);
    for(unsigned i=0;i<GK_GEYSER_FIELD_LINKS;++i)
    {
        const GkGeyserFxLink *l=defs->link+i;
        const uint32_t target=l->kind==1?b->callback_cells[l->index]:ee+(uint32_t)snd+4u;
        put32(w.base+fix_at[i],target);
    }
    *out=a;
    return true;
}
