#ifndef GK_POND_SPLASH_AUTH_H
#define GK_POND_SPLASH_AUTH_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* Pure read-only admission helpers using stock Jak 1 object layout.
 * Basic references start after the type word, structures do not.
 * The integration supplies a tracker/PID captured by the actual native
 * Training pond create-splash stack entry (not from renderer visibility).
 * Never infer identity from a screen position or an address alone. */
typedef struct {
    const uint8_t *ee;
    uint32_t size;
    uint32_t tracker, pid, tracker_type, callback;
    uint32_t control_type, group_type, launcher_type;
    uint32_t groups, launchers, system_2d, system_3d;
} GkPondSplashAuth;

static inline bool pond_ee_span(const GkPondSplashAuth *scope, uint32_t p, uint32_t n)
{
    return scope && scope->ee && p>=0x10000u && !(p&3u)
       && n<=scope->size && p<=scope->size-n;
}
static inline uint32_t pond_ee_word(const GkPondSplashAuth *scope,uint32_t p)
{
    uint32_t v=0;
    if(pond_ee_span(scope,p,4u))memcpy(&v,scope->ee+p,4u);
    return v;
}
static inline bool pond_splash_auth(const GkPondSplashAuth *s, uint32_t system,
    uint32_t launcher,uint32_t state,uint32_t control)
{
    if(!s||!s->tracker_type||!s->control_type||!s->group_type||!s->launcher_type||
       !s->callback||!s->pid||s->system_2d==s->system_3d||
       !pond_ee_span(s,s->tracker,128)||!pond_ee_span(s,control,64)||
       !pond_ee_span(s,s->groups,180)||!pond_ee_span(s,s->launchers,552)||
       !pond_ee_span(s,launcher,12)||!pond_ee_span(s,state,32))return false;
    if(pond_ee_word(s,s->tracker-4)!=s->tracker_type||
       pond_ee_word(s,s->tracker+36)!=s->pid||pond_ee_word(s,s->tracker+112)!=control||
       pond_ee_word(s,s->tracker+124)!=s->callback||
       pond_ee_word(s,control-4)!=s->control_type||
       pond_ee_word(s,control+16)!=s->tracker||!pond_ee_span(s,system,12)||
       pond_ee_word(s,launcher-4)!=s->launcher_type)return false;

    const uint32_t group=pond_ee_word(s,control+12);
    if(!pond_ee_span(s,group,40)||pond_ee_word(s,group-4)!=s->group_type||
       (group!=pond_ee_word(s,s->groups+172)&&group!=pond_ee_word(s,s->groups+176)))return false;
    const uint32_t n=pond_ee_word(s,group)&0xffffu;
    if(!n||n>64u||state<control+60u||(state-(control+60u))%32u)return false;
    const uint32_t index=(state-(control+60u))/32u;
    if(!pond_ee_span(s,control,60u+32u*n)||index>=n)return false;

    const uint32_t items=pond_ee_word(s,group+12u);
    if(!pond_ee_span(s,items,32u*n))return false;
    /* Inline group items occupy 32 bytes in the compiled GOAL array. */
    const uint32_t item=items+index*32u;
    if(pond_ee_word(s,state)!=item)return false;
    const uint32_t id=pond_ee_word(s,item);
    /* These original entry/small-group launcher IDs are contiguous in
     * the standard page-2 water group, not alternate ambient effects. */
    if(id<124u||id>133u||pond_ee_word(s,s->launchers+12u+id*4u)!=launcher)return false;
    const bool is_3d=(pond_ee_word(s,item+12)&1u)!=0;
    return system==(is_3d?s->system_3d:s->system_2d);
}

#endif
