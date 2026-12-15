#include "gklite.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
uint8_t *gk_ee_base;
uint32_t gk_type_offset(const char *s){return strcmp(s,"entity-info")?0:0x120000u;}
void gk_logf(const char *fmt,...){(void)fmt;}
bool gk_source_entity_info_cached(uint32_t,uint32_t);
static void wr(uint32_t off,uint32_t x){memcpy(gk_ee_base+off,&x,4);}
int main(void){
    gk_ee_base=calloc(1,GK_EE_SIZE);
    assert(gk_ee_base);
    assert(gk_source_entity_info_cached(0x132000,GK_SYMTAB_OFF));
    assert(!gk_source_entity_info_cached(0x132000,0));
    assert(!gk_source_entity_info_cached(0x132000,0xf8204000u));
    assert(!gk_source_entity_info_cached(0x132000,0x4000000u-4));
    assert(!gk_source_entity_info_cached(0x132000,0x200001u));
    wr(0x1ffffc,0x120000); wr(0x200000,0x132000);
    assert(gk_source_entity_info_cached(0x132000,0x200000u));
    assert(!gk_source_entity_info_cached(0x132004,0x200000u));
    wr(0x1ffffc,0x122000);
    assert(!gk_source_entity_info_cached(0x132000,0x200000u));
    free(gk_ee_base);
}
