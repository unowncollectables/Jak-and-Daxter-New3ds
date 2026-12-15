#include "native-training-actor-feedback.h"
/* Use an existing validated display-frame slot only during the original
   actors-update call. The rest of GOAL continues to see its existing timing. */
static uint32_t source_training_begin_feedback(uint32_t sample)
{
    const uint32_t disp=gk_sym_value("*display*");
    const uint32_t disp_t=gk_type_offset("display");
    const uint32_t frame_t=gk_type_offset("display-frame");
    if(!sample||!disp_t||!frame_t||!source_vs_span(disp,564u)||
       source_vs_word(disp-4u)!=disp_t)return 0;
    const uint32_t prior=source_vs_word(disp+560u);
    if(prior>=6u)return 0;
    const uint32_t frame=source_vs_word(disp+0x234u+prior*32u+16u);
    if(!source_vs_span(frame,56u)||source_vs_word(frame-4u)!=frame_t||
       source_vs_word(frame+52u))return 0;
    const uint32_t slot=frame+52u;
    memcpy(gk_ee_base+slot,&sample,4);
    return slot;
}
static void source_training_end_feedback(uint32_t slot,uint32_t sample)
{
    if(slot&&source_vs_word(slot)==sample){
        const uint32_t zero=0;
        memcpy(gk_ee_base+slot,&zero,4);
    }
}
