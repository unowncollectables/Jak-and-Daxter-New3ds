#include <assert.h>
#include <stdio.h>
#include "pond-splash-auth.h"

static uint8_t mem[0x20000];
static void write_u32(uint32_t a,uint32_t v){memcpy(mem+a,&v,4);}
int main(void)
{
    const uint32_t t=0x10104,g=0x10204,ctrl=0x10304,items=0x10420;
    const uint32_t launcher=0x10504,group_table=0x10604,launcher_table=0x10804;
    const uint32_t a=0x10b04,b=0x10c04;
    const uint32_t tagtracker=0x14004,tagctrl=0x14104,taggroup=0x14204,taglauncher=0x14304;
    const uint32_t state=ctrl+60u+32u;
    const uint32_t item=items+32u;
    const GkPondSplashAuth orig={.ee=mem,.size=sizeof(mem),.tracker=t,.pid=917,
        .tracker_type=tagtracker,.control_type=tagctrl,.group_type=taggroup,.launcher_type=taglauncher,
        .callback=0xf872ab00,.groups=group_table,.launchers=launcher_table,
        .system_2d=a,.system_3d=b};
    write_u32(t-4,tagtracker);write_u32(ctrl-4,tagctrl);
    write_u32(g-4,taggroup);write_u32(launcher-4,taglauncher);
    write_u32(t+36,orig.pid);
    write_u32(t+112,ctrl);write_u32(t+124,orig.callback);
    write_u32(ctrl+12,g);write_u32(ctrl+16,t);
    write_u32(group_table+172,g);
    write_u32(g,3u);
    write_u32(g+12,items);
    write_u32(state,item);
    write_u32(item,128u);
    write_u32(launcher_table+12+128*4,launcher);
    assert(pond_splash_auth(&orig,a,launcher,state,ctrl));
    assert(!pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(item+12,0x350001u);
    assert(pond_splash_auth(&orig,b,launcher,state,ctrl));
    assert(!pond_splash_auth(&orig,a,launcher,state,ctrl));
    write_u32(t+36,orig.pid+1);
    assert(!pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(t+36,orig.pid);
    write_u32(t+124,orig.callback+4);
    assert(!pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(t+124,orig.callback);
    write_u32(group_table+172,0);
    assert(!pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(group_table+176,g); /* group 41 */
    assert(pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(state,items+64);
    assert(!pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(state,item);
    write_u32(item,134u);
    assert(!pond_splash_auth(&orig,b,launcher,state,ctrl));
    write_u32(item,128u);
    assert(!pond_splash_auth(&orig,b,launcher,state+4,ctrl));
    assert(!pond_splash_auth(&orig,b,launcher,state,0xfffffffc));
    assert(!pond_splash_auth(&orig,b,0xfffffffc,state,ctrl));
    assert(!pond_splash_auth(&orig,b,launcher,0xfffffffc,ctrl));
    assert(pond_splash_auth(&orig,b,launcher,state,ctrl));
    puts("PASS: typed live tracker, authentic 40/41 group/state and original launcher, wrong-layer/stale/bounds cases");
}
