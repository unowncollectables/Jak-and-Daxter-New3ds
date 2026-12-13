#include <assert.h>
#include <stdio.h>
#include "gk-entity-retire.h"

int main(void)
{
    const uint32_t e=0x1aece04u, aid=17716u,p=0x1115144u,
                   other=0x1117b64u,f=0x1000u;
    assert(gk_entity_retire_match(e,aid,e,aid,p,p));
    assert(gk_entity_retire_match(e,aid,e,aid,f,f));
    assert(!gk_entity_retire_match(e,aid,e,aid,p,other));
    assert(!gk_entity_retire_match(e,aid,e+4,aid,p,p));
    assert(!gk_entity_retire_match(e,aid,e,aid+1,p,p));
    assert(!gk_entity_retire_match(e,0,e,0,p,p));
    assert(gk_entity_retire_flags(0x5d00000fu)==0x5d000005u);
    assert(gk_entity_retire_flags(0x5d000600u)==0x5d000600u);
    /* M3's real order had more stale/invisible retire candidates before
       the vent than the original frame budget. Matching retire events
       must consume the row once, not be retried forever. */
    uint32_t links[54]={0};
    for(unsigned i=0;i<53u;++i)links[i]=0x1110000u+16u*i;
    links[53]=f;
    unsigned vent_frame=0;
    for(unsigned frame=1;frame<=4 && !vent_frame;++frame){
        unsigned used=0;
        for(unsigned i=0;i<54u && used<25u;++i){
            if(i==53u){vent_frame=frame;break;}
            uint32_t proc=links[i];
            if(proc!=f&&gk_entity_retire_match(e+i*4u,19000u+i,e+i*4u,19000u+i,proc,proc)){
                links[i]=f;
                ++used;
            }
        }
    }
    assert(vent_frame==3u);
    puts("Entity retirement matches ownership, preserves flags, and stops repeated cleanup blocking the scheduler");
    return 0;
}
