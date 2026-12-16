#include <assert.h>
#include <stdio.h>
#include "gk-entity-deactivate.h"
static void put(uint8_t *x,unsigned i,uint32_t value){memcpy(x+i,&value,4);}
static uint32_t get(uint8_t *x,unsigned i){uint32_t v;memcpy(&v,x+i,4);return v;}
int main(void)
{
    uint8_t link[64],old[64];
    memset(link,0xa5,sizeof link);
    put(link,8,0x1ae1a24);put(link,12,0x1115bc4);put(link,56,0x0100044eu);
    memcpy(old,link,sizeof link);
    assert(!gk_entity_unlink_process(link,63,0x1ae1a24,0x1115bc4,0x1000));
    assert(!gk_entity_unlink_process(link,64,0x1ae1a24,0x1115bc5,0x1000));
    assert(!gk_entity_unlink_process(link,64,0x1ae1a25,0x1115bc4,0x1000));
    assert(!memcmp(old,link,64));
    assert(gk_entity_unlink_process(link,64,0x1ae1a24,0x1115bc4,0x1000));
    assert(get(link,56)==0x01000444u&&get(link,12)==0x1000);
    put(old,12,0x1000);put(old,56,0x01000444u);
    assert(!memcmp(old,link,64));
    puts("Entity cleanup clears only the original two bits and the matching link; collected stays collected.");
}
