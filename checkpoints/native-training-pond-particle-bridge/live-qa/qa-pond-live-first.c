/* Private development fixture: real source-defined first 3D emissions
 * only. 2D drops, child launchers and later native callbacks are deliberately
 * unfinished. Never compile this fixture into a production installer. */
#include <string.h>
#include "gklite.h"
#include "pond-native-fields.h"
#include "pond-sprite-step.h"
#include "pond-launch-accumulator.h"
#include "pond-sprite-packet.h"

enum {QCAP=64, QLIMIT=8};
static struct {
    GkPondSprite data;
    GkPondNativeFields fields;
    uint32_t tracker,system,pid;
    uint32_t texture;
    unsigned ticks;
} Qlive[QCAP];
static struct {
    uint32_t tracker,state;
    float rate_balance;
} Qacc[32];
static unsigned qwritten, qdiverted, qtick,qtransition;
static uint32_t qlast;

static float fl(uint32_t word) {float f;memcpy(&f,&word,4);return f;}
static bool span(uint32_t p,uint32_t n)
{ return p>=0x10000u&&!(p&3u)&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n; }

/* Called only from the already authenticated original water tracker,
 * after both the real system-3D pointer and original launcher identity
 * have been checked. Locally reserve bounded slots; don't mutate game
 * allocation tables while the original process-block functions are gaps. */
void qa_pond_first_emit(uint32_t tracker,uint32_t state,uint32_t launcher,uint32_t origin,
                        uint32_t rate_bits,unsigned id,uint32_t system,uint32_t pid)
{
    if((id!=124u&&id!=126u&&id!=130u&&id!=131u)||!span(origin,12))return;
    GkPondNativeFields f;
    uint32_t next;
    if(!pond_native_misc(tracker,launcher,&f,&next))return;
    if(!pond_sprite_atlas_id(f.misc[0]))return;
    unsigned slot=32;
    for(unsigned i=0;i<32u;i++){
        if(Qacc[i].tracker==tracker&&Qacc[i].state==state){slot=i;break;}
        if(!Qacc[i].tracker&&slot==32u)slot=i;
    }
    if(slot>=32u)return;
    if(!Qacc[slot].tracker){Qacc[slot].tracker=tracker;Qacc[slot].state=state;}
    if(!pond_launch_accrue(&Qacc[slot].rate_balance,fl(f.misc[5]),fl(rate_bits)))return;
    for(unsigned i=0;i<QLIMIT&&pond_launch_due(Qacc[slot].rate_balance);++i){
        unsigned k=0;while(k<QCAP&&Qlive[k].ticks)++k;
        if(k==QCAP||!pond_native_sprite_cpu(tracker,next,&f,true))return;
        const int32_t life=(int32_t)f.cpu[25];
        if(life<=0||life>9000)return;
        GkPondSprite v={0};
        float pos[3];memcpy(pos,gk_ee_base+origin,sizeof pos);
        for(unsigned j=0;j<4u;++j){
            v.xyz_sx[j]=fl(f.sprite[j])+(j<3u?pos[j]:0.f);
            v.rot_sy[j]=fl(f.sprite[4u+j]);
            v.rgba[j]=fl(f.sprite[8u+j]);
            v.xyzvel_sxvel[j]=fl(f.cpu[4u+j]);v.rotvel_syvel[j]=fl(f.cpu[8u+j]);v.fade[j]=fl(f.cpu[12u+j]);
            if(j<3u)v.acc[j]=fl(f.cpu[16u+j]);
        }
        v.friction=fl(f.cpu[24]);
        if(!isfinite(v.xyz_sx[0])||!isfinite(v.xyz_sx[1])||!isfinite(v.xyz_sx[2]))return;
        Qlive[k].data=v;Qlive[k].texture=f.misc[0];Qlive[k].ticks=(unsigned)life;
        Qlive[k].fields=f;Qlive[k].tracker=tracker;Qlive[k].system=system;Qlive[k].pid=pid;
        (void)pond_launch_commit_one(&Qacc[slot].rate_balance);
        if(qwritten++<12u)gk_logf("QA LIVE POND emission id=%u tex=%08lx pos=%.3f,%.3f,%.3f life=%ld",
             id,(unsigned long)f.misc[0],v.xyz_sx[0]/4096.f,v.xyz_sx[1]/4096.f,v.xyz_sx[2]/4096.f,(long)life);
    }
}

static unsigned qa_pond_follow_id(uint32_t launcher)
{
    const uint32_t table=gk_sym_value("*part-id-table*");
    if(!span(table,12u+141u*4u))return 0;
    for(unsigned j=134;j<=140;++j){
        uint32_t known;
        memcpy(&known,gk_ee_base+table+12u+j*4u,4);
        if(known==launcher)return j;
    }
    return 0;
}

static void qa_pond_live_relaunch(unsigned i,unsigned dt)
{
    GkPondNativeFields *f=&Qlive[i].fields;
    const uint32_t follow=f->cpu[30];
    if(!follow)return;
    int32_t remaining=(int32_t)f->cpu[29];
    if(remaining>=0)remaining-=(int32_t)dt;
    f->cpu[29]=(uint32_t)remaining;
    if(remaining>=0)return;
    unsigned id=qa_pond_follow_id(follow);
    uint32_t pid=0;
    if(span(Qlive[i].tracker,112u))memcpy(&pid,gk_ee_base+Qlive[i].tracker+36u,4);
    if(!id||pid!=Qlive[i].pid||!pid){f->cpu[30]=0;return;}
    GkPondSprite *v=&Qlive[i].data;
    memcpy(f->sprite,v->xyz_sx,16);
    memcpy(f->sprite+4,v->rot_sy,16);
    memcpy(f->sprite+8,v->rgba,16);
    memcpy(f->cpu+4,v->xyzvel_sxvel,16);
    memcpy(f->cpu+8,v->rotvel_syvel,16);
    memcpy(f->cpu+12,v->fade,16);
    memcpy(f->cpu+16,v->acc,12);
    memcpy(f->cpu+24,&v->friction,4);
    f->cpu[25]=Qlive[i].ticks;
    if(!pond_native_relaunch(Qlive[i].tracker,Qlive[i].system,follow,f,true)){f->cpu[30]=0;return;}
    memcpy(v->xyz_sx,f->sprite,16);
    memcpy(v->rot_sy,f->sprite+4,16);
    memcpy(v->rgba,f->sprite+8,16);
    memcpy(v->xyzvel_sxvel,f->cpu+4,16);
    memcpy(v->rotvel_syvel,f->cpu+8,16);
    memcpy(v->fade,f->cpu+12,16);
    memcpy(v->acc,f->cpu+16,12);
    memcpy(&v->friction,f->cpu+24,4);
    if(f->cpu[25]<=9000u)Qlive[i].ticks=f->cpu[25];
    if(qtransition++<28u)gk_logf("QA LIVE POND original relaunch id=%u life=%lu syvel=%.5f fade=%.5f",
        id,(unsigned long)Qlive[i].ticks,v->rotvel_syvel[3],v->fade[3]);
}

unsigned qa_pond_first_packets(GkPondSpritePacket *out,unsigned cap)
{
    if(!qwritten)return 0;
    const uint32_t clock=gk_sym_value("*particle-300hz-timer*"),time=gk_sym_value("*sp-frame-time*");
    unsigned n=0;
    if(!span(time,16u))return 0;
    uint32_t u[4];memcpy(u,gk_ee_base+time,16);
    const bool tick=clock!=qlast;
    if(tick){qlast=clock;qtick=u[0]&255u;}
    const GkPondSpriteTime t={fl(u[1]),fl(u[2]),fl(u[3])};
    for(unsigned i=0;i<QCAP&&n<cap;++i){
       if(!Qlive[i].ticks)continue;
       if(tick){
           if(Qlive[i].ticks<=qtick){Qlive[i].ticks=0;continue;}
           Qlive[i].ticks-=qtick;
           qa_pond_live_relaunch(i,qtick);
           if(!gk_pond_sprite_step(&Qlive[i].data,t,true)){Qlive[i].ticks=0;continue;}
       }
       const GkPondSprite *v=&Qlive[i].data;
       if(v->rgba[3]>0.f&&pond_sprite_packet_world(out+n,Qlive[i].texture,v->xyz_sx,v->rot_sy,v->rgba,1.f))++n;
    }
    if(n&&qdiverted++<8u)gk_logf("QA LIVE POND packet count=%u clock=%08lx",n,(unsigned long)clock);
    return n;
}
