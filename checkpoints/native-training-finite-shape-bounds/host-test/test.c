#include "gklite.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
void gk_logf(const char *format,...){(void)format;}
enum {WORK=0x10100,ROOT=0x10200,NEST=0x10300,L1=0x10400,L2=0x10500,L3=0x10600,TAG=0x11000,FALSE=0x1000};
static uint8_t space[GK_EE_SIZE];
uint8_t *gk_ee_base=space;
uint32_t gk_sym_value(const char *str){return strcmp(str,"*pc-bounding-box-work*")?0:WORK;}
uint32_t gk_type_offset(const char *str){return strcmp(str,"collide-shape-prim-group")?0:TAG;}
uint32_t gk_native_group_shape_bounds(uint32_t,uint32_t,uint32_t);
static void put(uint32_t p,uint32_t v){memcpy(space+p,&v,4);}
static void group(uint32_t p,unsigned n,unsigned mask){put(p-4,TAG);put(p+68,n);put(p+72,n);put(p+60,mask);}
static void leaf(uint32_t p,unsigned mask,float x,float y,float z,float r){
    const float a[]={x,y,z,r};memcpy(space+p+12,a,sizeof a);put(p+60,mask);
}
int main(void){
    float expand=2.0f;memcpy(space+WORK+32,&expand,4);
    group(ROOT,3,1); put(ROOT+76,L1);put(ROOT+80,L2);put(ROOT+84,NEST);
    group(NEST,1,1);put(NEST+76,L3);
    leaf(L1,1,10,20,-30,3);
    leaf(L2,2,800,900,1000,400);
    leaf(L3,1,16,10,-25,1);
    assert(gk_native_group_shape_bounds(ROOT,1,FALSE)==FALSE+8);
    const float expected[]={5,7,-35,1,19,25,-22,1};
    assert(!memcmp(space+WORK,expected,sizeof expected));
    assert(gk_native_group_shape_bounds(ROOT,4,FALSE)==FALSE);
    assert(!memcmp(space+WORK,expected,sizeof expected));
    put(NEST+76,ROOT);
    assert(gk_native_group_shape_bounds(ROOT,1,FALSE)==0);
    assert(!memcmp(space+WORK,expected,sizeof expected));
    put(NEST+76,4);
    assert(gk_native_group_shape_bounds(ROOT,1,FALSE)==0);
    assert(!memcmp(space+WORK,expected,sizeof expected));
    put(NEST+76,L3);
    leaf(L1,1,10,20,NAN,3); /* Shows that a partial invalid leaf cannot poison valid siblings. */
    assert(gk_native_group_shape_bounds(ROOT,1,FALSE)==FALSE+8);
    const float sibling[]={13,7,-28,1,19,13,-22,1};
    assert(!memcmp(space+WORK,sibling,sizeof sibling));
    leaf(L3,1,INFINITY,10,-25,1);
    assert(gk_native_group_shape_bounds(ROOT,1,FALSE)==FALSE);
    assert(!memcmp(space+WORK,sibling,sizeof sibling));
    puts("PASS: translated sphere bounds, expansion, masks, nested union, empty preserving output, malformed fallback");
}
