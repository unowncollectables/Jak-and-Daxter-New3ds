/* Host-only synthetic guest-layout fixture. No game data or save file. */
#include <assert.h>
#include <math.h>
#include "gk-native-world-joints.c"

static uint8_t memory[0x20000];
uint8_t *gk_ee_base=memory;
enum { WHO=0x10204, ENT=0x10404, ROOT=0x10804, ARR=0x10c04,
       PRIM=0x11004, OUT=0x11404, OFFSET=0x11804,
       ENTITY_KIND=0x12004, ARRAY_KIND=0x12204,
       ROOT_CB=0xf1234000u, PLUS_CB=0xf1234010u, WORLD_CB=0xf1234020u };
static void wr(uint32_t p,uint32_t v){memcpy(memory+p,&v,4);}
static void expect_root(float x,float y,float z){
    float m[4][4];memcpy(m,memory+OUT,sizeof m);
    assert(m[0][0]==1.f&&m[1][1]==1.f&&m[2][2]==1.f&&m[3][3]==1.f);
    assert(m[3][0]==x&&m[3][1]==y&&m[3][2]==z);
}
static void set_root(float x,float y,float z) {
    const float t[3][4]={{x,y,z,1.f},{0.f,0.f,0.f,1.f},{1.f,1.f,1.f,0.f}};
    memcpy(memory+ROOT+12,t,sizeof t);
}
int main(void)
{
    entity_actor_kind=ENTITY_KIND;nodes_kind=ARRAY_KIND;
    root_tr=ROOT_CB;root_tr_plus=PLUS_CB;root_tr_world=WORLD_CB;
    wr(WHO+48,ENT);wr(WHO+108,ROOT);wr(ENT-4,ENTITY_KIND);wr(ENT+44,17717);
    wr(ARR-4,ARRAY_KIND);wr(ARR,4);
    wr(ROOT+156,PRIM);wr(PRIM,ROOT);
    wr(ARR+28,OUT);wr(ARR+32,ROOT_CB);wr(ARR+36,ROOT+12);
    set_root(-1299.f,52.f,1009.f);
    assert(publish_training_lift_root(WHO,ARR));expect_root(-1299.f,52.f,1009.f);
    set_root(-1299.f,49.f,1011.f);
    assert(publish_training_lift_root(WHO,ARR));expect_root(-1299.f,49.f,1011.f);
    const float off[4]={.125f,-.25f,.5f,0.f};memcpy(memory+OFFSET,off,sizeof off);
    wr(ARR+32,WORLD_CB);wr(ARR+40,OFFSET);
    assert(publish_training_lift_root(WHO,ARR));expect_root(-1298.875f,48.75f,1011.5f);
    wr(ENT+44,17718);assert(!publish_training_lift_root(WHO,ARR));wr(ENT+44,17717);
    wr(ENT-4,0);assert(!publish_training_lift_root(WHO,ARR));wr(ENT-4,ENTITY_KIND);
    wr(ARR,3);assert(!publish_training_lift_root(WHO,ARR));wr(ARR,4);
    wr(PRIM+8,1);assert(!publish_training_lift_root(WHO,ARR));wr(PRIM+8,0);
    wr(PRIM,OUT);assert(!publish_training_lift_root(WHO,ARR));wr(PRIM,ROOT);
    wr(ARR+32,ROOT_CB+48);assert(!publish_training_lift_root(WHO,ARR));wr(ARR+32,ROOT_CB);
    wr(ARR+36,ROOT+16);assert(!publish_training_lift_root(WHO,ARR));wr(ARR+36,ROOT+12);
    set_root(NAN,49.f,1011.f);assert(!publish_training_lift_root(WHO,ARR));
    expect_root(-1298.875f,48.75f,1011.5f);
}
