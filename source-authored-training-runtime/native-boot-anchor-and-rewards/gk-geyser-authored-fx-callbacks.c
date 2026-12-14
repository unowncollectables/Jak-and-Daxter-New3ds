/* Authored order and parameters as defined in the original Training particle
 * callbacks, verified against the independent OpenGOAL training-part.gc.
 * Outside inputs/graphics stay in the stock engine's EE address space. */
#include "gk-geyser-authored-fx-callbacks.h"
#include "gk-geyser-authored-fx-math.h"

bool gk_geyser_training_mist(const float *xyz,float surface_y,const GkGeyserDropBindings *b) {
    if(!xyz||!b||!b->kill||!gk_geyser_fx_drop_crossed(xyz[1],surface_y))return false;
    b->kill(b->context);
    return true;
}

bool gk_geyser_training_spout_rain(const float *xyz,float surface_y,const GkGeyserDropBindings *b) {
    if(!xyz||!b||!b->kill||!b->stock_random||!b->play_drop_at_target||!b->launch||
       !gk_geyser_fx_drop_crossed(xyz[1],surface_y))return false;
    b->kill(b->context);
    if(b->stock_random(b->context)<0.25f)
        b->play_drop_at_target(b->context);
    const float location[4]={xyz[0],surface_y,xyz[2],1.0f};
    b->launch(b->context,false,763,location,1.0f);
    b->launch(b->context,true,764,location,1.0f);
    return true;
}

bool gk_geyser_training_bird_bob(float owner_y,int32_t ticks,float *xyz) {
    return xyz&&gk_geyser_fx_birds_bob(owner_y,ticks,&xyz[1]);
}

bool gk_geyser_training_seagull_moon(float omega,float *m) {
    return m&&gk_geyser_fx_seagull_moon(omega,&m[6]);
}
