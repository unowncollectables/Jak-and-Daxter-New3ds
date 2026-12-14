#include "gk-geyser-effect-register.h"

/* GOAL boxed arrays use length, capacity, element type, then the slots.
 * Source: stock lookup-part-group-by-name and part-launch-birth, Jak 1. */
enum { ARRAY_CAP=4, ARRAY_CONTENT=8, ARRAY_DATA=12 };
static bool span(size_t len,uint32_t p,size_t width)
{
    return p>=0x10000u&&!(p&3u)&&p<=len&&width<=len-p&&p<=UINT32_MAX-width;
}
static uint32_t get32(const uint8_t *ee,uint32_t p)
{
    return (uint32_t)ee[p]|(uint32_t)ee[p+1]<<8|(uint32_t)ee[p+2]<<16|(uint32_t)ee[p+3]<<24;
}
static void put32(uint8_t *ee,uint32_t p,uint32_t x)
{
    for(unsigned i=0;i<4;++i)ee[p+i]=(uint8_t)(x>>(i*8u));
}
static bool table_ok(const uint8_t *ee,size_t n,uint32_t t,uint32_t array_type,
                     uint32_t element_type,uint32_t retail_capacity)
{
    if(!array_type||!element_type||!span(n,t-4,4u+ARRAY_DATA+retail_capacity*4u))return false;
    return get32(ee,t-4)==array_type&&get32(ee,t)==retail_capacity&&
           get32(ee,t+ARRAY_CAP)>=retail_capacity&&get32(ee,t+ARRAY_CONTENT)==element_type;
}
static bool stage_slot(const uint8_t *ee,size_t n,uint32_t slot,uint32_t object,
                       uint32_t type,uint32_t false_symbol,GkGeyserFxSlot *entry)
{
    if(!span(n,object-4,8)||get32(ee,object-4)!=type)return false;
    const uint32_t old=get32(ee,slot);
    if(old&&old!=false_symbol&&old!=object)return false;
    *entry=(GkGeyserFxSlot){slot,old,object};
    return true;
}
bool gk_geyser_fx_publish(uint8_t *ee,size_t n,uint32_t gt,uint32_t lt,
                           uint32_t array_type,uint32_t false_symbol,
                           const GkGeyserFxBindings *b,const GkGeyserFxDefs *d,
                           const GkGeyserFxAddresses *a,GkGeyserFxPublication *pub)
{
    if(!ee||!b||!d||!a||!false_symbol||!pub||pub->active||
       !table_ok(ee,n,gt,array_type,b->group_type,1024)||
       !table_ok(ee,n,lt,array_type,b->launcher_type,3584))return false;
    const uint32_t end_group=gt+ARRAY_DATA+1024u*4u,end_launcher=lt+ARRAY_DATA+3584u*4u;
    if(gt-4u<end_launcher&&lt-4u<end_group)return false;
    GkGeyserFxPublication staged={0};
    unsigned k=0;
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i){
        const unsigned id=d->group[i].id;
        if(id!=146u+i||!stage_slot(ee,n,gt+ARRAY_DATA+id*4u,a->group[i],b->group_type,false_symbol,&staged.refs[k]))
            return false;
        ++k;
    }
    for(unsigned i=0;i<GK_GEYSER_LAUNCHERS;++i){
        const unsigned id=d->launcher[i].id;
        if(id<752u||id>797u||(i&&id<=d->launcher[i-1].id)||
           !stage_slot(ee,n,lt+ARRAY_DATA+id*4u,a->launcher[i],b->launcher_type,false_symbol,&staged.refs[k]))
            return false;
        ++k;
    }
    for(unsigned i=0;i<k;++i){
        const GkGeyserFxSlot *r=staged.refs+i;
        if((r->to>=gt-4u&&r->to<end_group)||(r->to>=lt-4u&&r->to<end_launcher))return false;
        for(unsigned j=0;j<i;++j)if(r->to==staged.refs[j].to)return false;
    }
    for(unsigned i=0;i<k;++i)put32(ee,staged.refs[i].slot,staged.refs[i].to);
    staged.active=true;
    *pub=staged;
    return true;
}
bool gk_geyser_fx_unpublish(uint8_t *ee,size_t n,GkGeyserFxPublication *pub)
{
    if(!ee||!pub||!pub->active)return false;
    bool intact=true;
    for(unsigned i=0;i<GK_GEYSER_TABLE_REFS;++i){
        const GkGeyserFxSlot *r=pub->refs+i;
        if(!span(n,r->slot,4)||get32(ee,r->slot)!=r->to){
            intact=false;
            continue;
        }
        put32(ee,r->slot,r->from);
    }
    pub->active=false;
    return intact;
}
