/* Read the original pre-menu animation clock. Include in gklite_dgo.c.
 * This does not load a frame, change the game state, or take over input.
 * Call source_startup_note_play from the real PLAYSTR dispatch and
 * source_startup_note_stop from its STOP dispatch. Use the unchanged
 * game's published STR clock rather than counting 3DS screen refreshes. */
#include <stdbool.h>

static const char *const source_startup_names[] = {
    "ndi-intro", "logo-intro", "logo-intro-2", "logo-loop"
};
static uint32_t source_startup_voice;
static unsigned source_startup_sequence;

static void source_startup_note_stop(void)
{
    source_startup_voice=0;
}

static void source_startup_note_play(const char *name,size_t capacity,uint32_t id)
{
    source_startup_note_stop();
    if(!name||!id)return;
    for(unsigned i=0;i<sizeof source_startup_names/sizeof source_startup_names[0];++i){
        const size_t len=strlen(source_startup_names[i]);
        if(len>=capacity||memcmp(name,source_startup_names[i],len+1u)!=0)continue;
        source_startup_sequence=i;
        source_startup_voice=id;
        return;
    }
}

static bool source_startup_clock_span(uint32_t off,uint32_t width)
{
    return off>=0x10000u&&off<GK_EE_SIZE&&width<=GK_EE_SIZE-off;
}

bool gk_source_startup_position(unsigned *sequence,uint32_t *ticks)
{
    if(!gk_ee_base||!sequence||!ticks||!source_startup_voice)return false;
    const uint32_t info=gk_sym_value("*sound-iop-info*");
    if(!source_startup_clock_span(info,24u)||(info&3u)||
       ee_rd32(info+20u)!=source_startup_voice)return false;
    const uint32_t art=gk_sym_value("*art-control*");
    const uint32_t kind=gk_type_offset("external-art-control");
    if(!kind||!source_startup_clock_span(art,176u)||(art&3u)||ee_rd32(art-4u)!=kind)
        return false;
    /* Same live active-stream field as the original logo queue repair. */
    const uint32_t label=ee_rd32(art+172u);
    const char *name=source_startup_names[source_startup_sequence];
    const uint32_t len=(uint32_t)strlen(name);
    if(!source_startup_clock_span(label,5u+len)||(label&3u)||
       ee_rd32(label)!=len||memcmp(gk_ee_base+label+4u,name,len+1u)!=0)
        return false;
    const uint32_t position=ee_rd32(info+16u);
    if(position>100u*1024u)return false;
    *sequence=source_startup_sequence;
    *ticks=position;
    return true;
}
