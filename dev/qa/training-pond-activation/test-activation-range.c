#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "gk-training-water-logic-visible.h"
int main(void){
    const float o[3]={-1240*4096.f,16*4096.f,936*4096.f};
    const float near[3]={-1244.52f*4096.f,18.48f*4096.f,910.60f*4096.f};
    const float far_pond_vertex[3]={-1307.497f*4096.f,8.821f*4096.f,961.194f*4096.f};
    const float distant[3]={-1321*4096.f,16*4096.f,936*4096.f};
    const float high[3]={-1240*4096.f,46*4096.f,936*4096.f};
    const float invalid[3]={NAN,0,0};
    assert(gk_training_water_logic_near(near,o));
    assert(gk_training_water_logic_near(far_pond_vertex,o));
    assert(!gk_training_water_logic_near(distant,o));
    assert(!gk_training_water_logic_near(high,o));
    assert(!gk_training_water_logic_near(invalid,o));
    puts("Authored pond activation envelope fixture passed.");
}
