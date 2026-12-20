#include <stdbool.h>
#include <stdint.h>
#include "native-opaque-fps.h"
static void quit(int r) {
    register int r7 asm("r7")=1;register int r0 asm("r0")=r;
    asm volatile("svc 0"::"r"(r0),"r"(r7):"memory");for(;;){}
}
#define CHECK(k) do { if(!(k))quit(__LINE__); } while(0)
void _start(void) {
    unsigned pass=0;
    for(unsigned bits=0;bits<8;++bits) for(unsigned param=0;param<=0x3fffu;++param){
        unsigned mode=0x24002504u | ((bits&3u)<<16) | ((bits&4u)<<26);
        unsigned got=source_opaque_fps_state(mode,param,0,true);
        bool admissible=param==6||param==0x206||param==0x2006||param==0x2206;
        CHECK(got==(admissible?mode-0x2504u:mode));
        pass+=got!=mode;
        CHECK(source_opaque_fps_state(mode,param,0,false)==mode);
        CHECK(source_opaque_fps_state(mode,param,1,true)==mode);
        CHECK(source_opaque_fps_state(mode,param,0x10000u,true)==mode);
    }
    CHECK(pass==32u);
    for(unsigned b=0;b<32;++b) {
        const uint32_t mode=0x24002504u^(1u<<b);
        const unsigned got=source_opaque_fps_state(mode,6,0,true);
        CHECK(got==((b==16||b==17||b==28)?mode-0x2504u:mode));
    }
    CHECK(source_opaque_fps_state(0x2c002504u,6,0,true)==0x2c002504u); /* lake */
    CHECK(source_opaque_fps_state(0x64002504u,6,0,true)==0x64002504u); /* cloud */
    CHECK(source_opaque_fps_state(0x24002505u,6,0,true)==0x24002505u); /* blend */
    CHECK(source_opaque_fps_state(0x2400ff04u,6,0,true)==0x2400ff04u); /* different threshold */
    quit(0);
}