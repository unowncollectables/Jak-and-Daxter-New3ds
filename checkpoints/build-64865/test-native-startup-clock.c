#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define GK_EE_SIZE 0x11000u
static uint8_t memory[GK_EE_SIZE];
static uint8_t *gk_ee_base=memory;
static uint32_t control=0x10200u,sound=0x10100u,kind=0x10700u;
static uint32_t gk_sym_value(const char *name)
{
    if(strcmp(name,"*sound-iop-info*")==0)return sound;
    if(strcmp(name,"*art-control*")==0)return control;
    return 0;
}
static uint32_t gk_type_offset(const char *name)
{
    return strcmp(name,"external-art-control")==0?kind:0;
}
static uint32_t ee_rd32(uint32_t p)
{
    uint32_t v;
    assert(p<=sizeof memory-4u);
    memcpy(&v,memory+p,4);
    return v;
}
static void write32(uint32_t p,uint32_t v)
{
    assert(p<=sizeof memory-4u);
    memcpy(memory+p,&v,4);
}

#include "native-startup-clock.inc"

int main(void)
{
    const uint32_t ptr=0x10400u;
    uint32_t clock=42u;
    unsigned sequence=42u;
    assert(!gk_source_startup_position(&sequence,&clock));
    write32(control-4u,kind);
    write32(control+172u,ptr);
    for(unsigned phase=0;phase<4u;++phase){
        const uint32_t id=900u+phase;
        const char *name=source_startup_names[phase];
        const uint32_t n=(uint32_t)strlen(name);
        source_startup_note_play(name,n+1u,id);
        write32(sound+20u,id);
        write32(ptr,n);
        memcpy(memory+ptr+4u,name,n+1u);
        for(unsigned step=0;step<4;++step){
            const uint32_t t=step*151u;
            write32(sound+16u,t);
            assert(gk_source_startup_position(&sequence,&clock));
            assert(sequence==phase&&clock==t);
        }
        write32(sound+20u,id+9u);
        assert(!gk_source_startup_position(&sequence,&clock));
        assert(sequence==phase&&clock==453u); /* stale clock cannot change output */
        write32(sound+20u,id);
        write32(sound+16u,100u*1024u+1u);
        assert(!gk_source_startup_position(&sequence,&clock));
        write32(sound+16u,1u);
        write32(control+172u,GK_EE_SIZE-4u);
        assert(!gk_source_startup_position(&sequence,&clock));
        write32(control+172u,ptr);
        memory[ptr+4u+n]='!';
        assert(!gk_source_startup_position(&sequence,&clock));
        memory[ptr+4u+n]=0;
        write32(control-4u,0x10004u);
        assert(!gk_source_startup_position(&sequence,&clock));
        write32(control-4u,kind);
        assert(gk_source_startup_position(&sequence,&clock));
        source_startup_note_stop();
        assert(!gk_source_startup_position(&sequence,&clock));
    }
    source_startup_note_play("sage-intro-sequence-a",sizeof "sage-intro-sequence-a",900);
    assert(!gk_source_startup_position(&sequence,&clock));
    source_startup_note_play("ndi-intro",4u,900);
    assert(!gk_source_startup_position(&sequence,&clock));
    return 0;
}
