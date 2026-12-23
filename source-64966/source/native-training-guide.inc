/* Private Training communicator. Observe the live scene. Never spawn a
 * replacement actor, set a save bit, take the controller or redirect the lens. */
#include "gk-native-sound-packet.h"
#include "gk-cinema-vag.h"
enum { G_INTRO,G_ORB,G_CELL,G_BLUE,G_DOOR,G_VENT,G_GREEN,G_JUMP,
       G_FLY,G_ALL,G_TIME,G_OPEN,G_IRON,G_BLOCK,G_RETURN,G_COUNT=27 };
static const char *const guide_names[G_COUNT]={
    "ASSTVB40","ASSTVB41","ASSTVB42","SAGEVB22","SAGEVB24","ASSTVB48","SAGEVB21","SAGEVB27",
    "ASSTVB44","ASSTVB45","SAGEVB23","SAGEVB25","SAGEVB36","SAGEVB38","SAGEVB39",
    "ASSTVB46","ASSTVB47","SAGEVB26","SAGEVB28","SAGEVB29","SAGEVB30","SAGEVB31",
    "SAGEVB32","SAGEVB33","SAGEVB34","SAGEVB35","SAGEVB37"
};
static int guide_slot=-1;
static struct {
    u32 level,actor,pid,list,seen,failed,events,tasks,now,stream,group,queued,qid,qgroup;
    u64 jump_at,return_at,start;
    unsigned cue,duration,orb_frames;
    bool speaking,drawn,initialized;
} guide;
static u32 guide_published;
static unsigned guide_bit(unsigned i){return 1u<<i;}

static void guide_finish(bool complete)
{
    if(!guide.speaking)return;
    gk_guide_voice_stop();
    if(complete){guide.seen|=guide_bit(guide.cue);guide.events&=~guide_bit(guide.cue);}
    gk_logf("GUIDE %s %s ticks=%lu model=%u",complete?"end":"cancel",guide_names[guide.cue],
        (unsigned long)guide.now,guide.drawn);
    guide.stream=0;guide.speaking=false;
}
static void guide_leave(void)
{
    guide_finish(false);
    memset(&guide,0,sizeof guide);
}
/* Only pending, never-submitted data may be discarded here. Once committed,
 * the ordinary scene unload owns this slot and all its textures. */
static void guide_revoke(void)
{
    guide_leave();
    guide_slot=-1;
}
static bool guide_file(u8 *bytes,const char *path,size_t size,u32 want)
{
    FILE *file=fopen(path,"rb");
    if(!file)return false;
    bool ok=fread(bytes,1,size,file)==size&&fgetc(file)==EOF&&!ferror(file);
    fclose(file);
    if(!ok)return false;
    u32 crc=~0u;
    for(size_t j=0;j<size;++j){
        crc^=bytes[j];
        for(unsigned k=0;k<8;++k)crc=(crc>>1)^((0u-(crc&1u))&0xedb88320u);
    }
    return ~crc==want;
}
static void guide_discard_pending(Char *c,unsigned base)
{
    /* Atlas failure can already have popped its own tail. */
    while(tex_count_loaded>base)C3D_TexDelete(&bundle_tex[--tex_count_loaded]);
    for(unsigned i=base;i<base+7;++i){
        tex_has_mips[i]=false;
        tex_maxlvl_orig[i]=0;
    }
    free(c->tq);
    free(c->fm_frame[0]);free(c->fm_frame[1]);
    if(c->loaded){
        linearFree(c->pos);linearFree(c->sbuf);linearFree(c->idx);
        skinopt_layout_free(&c->layout);
        free(c->draws);
    }
    memset(c,0,sizeof *c);
}
static void guide_load(void)
{
    /* Never backfill an absent Training actor or replace a published slot. */
    if(guide_slot>=0)return;
    guide_leave();
    const unsigned base=tex_count_loaded;
    /* The speaker takes the next free slot after every other Training
       actor (the count depends on which optional props loaded); it must
       stay the last slot, which guide_tick checks. */
    if(num_chars<2||num_chars>=MAX_CHARS||base>MAX_TEXTURES-7||
       !base||!textures_loaded)return;
    int slot=num_chars;
    Char *c=chars+slot;
    u8 *bytes=malloc(63112);
    if(!bytes)return;
    memset(c,0,sizeof *c);
    c->name="speaker-lod0";c->attach=-1;c->rate_div=1;
    mIdent(c->invmain);mIdent(c->attach_off);
    /* Parse exactly the verified bytes. All three readers copy their data. */
    bool ok=guide_file(bytes,"sdmc:/jak3ds/speaker-lod0.j3dm",63112,0xa613aa72u)&&
        loadMercForBytes(c,bytes,63112,c->name)&&c->loaded&&
        guide_file(bytes,"sdmc:/jak3ds/speaker-lod0.j3da",3198,0xc3f56abeu)&&
        loadAnimForBytes(c,bytes,3198,"speaker-idle")&&c->anim_loaded&&
        c->frames==21&&c->joints==4&&c->bones==5&&c->vcount==1112&&
        c->icount==2553&&c->dcount==7&&!strcmp(c->clip,"speaker-idle")&&
        guide_file(bytes,"sdmc:/jak3ds/speaker-lod0.j3dl",48324,0xc9477eb3u)&&
        crate_atlas_stream(bytes,48324,"speaker-lod0.j3dl",c)&&tex_count_loaded==base+7;
    free(bytes);
    if(!ok){guide_discard_pending(c,base);return;}
    num_chars=slot+1;
    guide_slot=slot;
    gk_logf("GUIDE original speaker slot=%d idle=%d",slot,c->frames);
}
static bool guide_match(const char *n,const char *s)
{
    for(unsigned j=0;j<8;++j){
        if(!n[j]||!(n[j]==s[j]||(n[j]>='a'&&n[j]<='z'&&n[j]-32==s[j])))return false;
    }
    return !n[8];
}
void gk_training_hint_event(const char *n,u32 id,unsigned action,unsigned group)
{
    if(!guide.level)return;
    if(action!=GK_SFX_PLAY){
        bool all=action==GK_SFX_GROUP_PAUSE||action==GK_SFX_GROUP_STOP;
        if(guide.stream&&(all?(group&guide.group):id==guide.stream))guide_finish(false);
        if(guide.qid&&(all?(group&guide.qgroup):id==guide.qid))guide.qid=0;
        return;
    }
    if(!n||!id)return;
    if(!strcmp(n,"b-eco-pickup"))guide.events|=guide_bit(G_TIME);
    else if(!strcmp(n,"buzzer-pickup"))guide.events|=guide_bit(G_FLY);
    else if(!strcmp(n,"icrate-nobreak"))guide.events|=guide_bit(G_IRON);
    else if(!guide.qid&&id!=guide.stream){
        for(unsigned i=0;i<G_COUNT;++i)if(guide_match(n,guide_names[i])){
            guide.queued=i;guide.qid=id;guide.qgroup=group;
            break;
        }
    }
}
#if JAK_SFX
#include "gk-native-sfx.h"
/* The game says this line itself (the sound player streams it): the guide's
 * own voice gives way and does not repeat it. */
void gk_training_hint_spoken(const char *n)
{
    if(!guide.level)return;
    guide_finish(false);
    for(unsigned i=0;i<G_COUNT;++i)if(guide_match(n,guide_names[i])){
        guide.seen|=guide_bit(i);
        guide.events&=~guide_bit(i);
        break;
    }
}
#endif
/* Only a real sound-player request may own a GOAL stream id. Never publish
 * the local fallback or overwrite a running port-5 cinematic. */
void gk_training_hint_publish(u32 info,u32 last_movie)
{
    if(!guide_published&&!guide.stream)return;
    if(!source_vs_span(info,24))return;
    u32 current=source_vs_word(info+20);
    if(guide_published&&current==guide_published&&guide.stream!=current){
        u32 done[2]={~0u,0};memcpy(gk_ee_base+info+16,done,8);
        current=0;
    }
    guide_published=0;
    if(guide.stream&&(!current||current==~0u||current==last_movie||current==guide.stream)){
        u32 state[2]={guide.now,guide.stream};
        memcpy(gk_ee_base+info+16,state,8);
        guide_published=guide.stream;
    }
}
static bool guide_play(unsigned cue,float gain,u32 id,unsigned group)
{
    if(!gk_guide_voice_available()||cue>=G_COUNT||guide.speaking||(guide.failed&guide_bit(cue)))return false;
    char path[48];
    const char *name=guide_names[cue];
    snprintf(path,sizeof path,"sdmc:/jak3ds/VAG/%s.VAG",name);
    FILE *f=fopen(path,"rb");
    u8 hdr[48];u32 bytes,hz;
    if(!f||fread(hdr,1,48,f)!=48||!cinema_vag_header(hdr,&bytes,&hz)||
       hz!=48000||bytes>1024*1024||memcmp(hdr+40,".eng",4)||
       !guide_match((char[9]){hdr[32],hdr[33],hdr[34],hdr[35],hdr[36],hdr[37],hdr[38],hdr[39],0},name)||
       fseek(f,0,SEEK_END)||ftell(f)!=(long)(48+bytes)||fseek(f,0,SEEK_SET)){
        if(f)fclose(f);
        guide.failed|=guide_bit(cue);
        gk_logf("GUIDE unavailable %s",name);return false;
    }
    if(!gk_guide_voice_start(f,name,gain)){guide.failed|=guide_bit(cue);return false;}
    guide.duration=(u32)((u64)(bytes/16)*28*1024/hz);
    guide.cue=cue;guide.speaking=true;guide.drawn=false;
    guide.stream=id;guide.group=group;guide.now=0;guide.start=svcGetSystemTick();
    guide.events&=~guide_bit(cue);
    gk_logf("GUIDE start %s id=%lu f=%u",name,(unsigned long)id,source_world_frames);
    return true;
}
static u32 guide_row(unsigned row,unsigned aid)
{
    u32 l=guide.list+12u+row*64u,e=source_vs_word(l+8);
    if(!source_vs_span(e,60)||source_vs_word(l+60)!=aid||
       source_vs_word(l+16)!=guide.level||source_vs_word(e+20)!=l||
       source_vs_word(e+44)!=aid||source_vs_word(e-4)!=gk_type_offset("entity-actor"))return 0;
    return l;
}
static bool guide_near(const float *a,const float *b,float r)
{
    float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];
    return x*x+y*y+z*z<r*r;
}
static bool guide_zone(unsigned i,const float *pos)
{
    static const unsigned rows[7]={131,132,133,134,135,149,151};
    static const unsigned ids[7]={20726,20727,20728,20729,20730,20903,23118};
    static const unsigned alt[3]={17609,18827,17618},indices[3]={33,96,42};
    u32 row=guide_row(rows[i],ids[i]);
    if(!row||(source_vs_word(row+56)&4u))return false;
    float center[3];
    if(!source_vs_vector(row+32,center)||!guide_near(pos,center,(i?20.f:10.f)*4096.f))return false;
    u32 e=source_vs_word(row+8),data=source_vs_word(e+8),type=source_vs_word(e+52);
    if(!source_vs_span(type,4))return false;
    u32 sym=source_vs_word(type);
    if(sym<GK_SYMTAB_OFF||sym>=GK_SYMTAB_END||(sym&7u))return false;
    u32 label=source_vs_word(sym+GK_SYMSTR_DELTA);
    if(!source_vs_span(label,16)||source_vs_word(label)!=12||
       memcmp(gk_ee_base+label+4,"training-cam",12))return false;
    if(!source_vs_span(data,56)||source_vs_word(data+4)!=i)return false;
    if(i<3){
        if(source_vs_word(data+(i?48:52))!=alt[i])return false;
        u32 ref=guide_row(indices[i],alt[i]);
        if(!ref||(source_vs_word(ref+56)&4u))return false;
    }
    if(!i&&source_vs_word(data+48)!=0x47200000u)return false;
    if(i==6&&(guide.tasks&4u))return false;
    return true;
}
/* Inspect the existing touch pairs before native dispatch frees them.
 * Never infer a switch press from being close to the gate. */
static void guide_touch(u32 level,u32 list)
{
    if(level!=guide.level||guide.tasks==15||((guide.seen|guide.events)&guide_bit(G_BLOCK))||
       guide.actor!=gk_sym_value("*target*")||source_vs_word(guide.actor+36)!=guide.pid)return;
    u32 n=source_vs_word(list);
    if(!n||n>32||!source_vs_span(list,8+16*n))return;
    u32 row=guide_row(122,19015);
    if(!row||(source_vs_word(row+56)&(4|64)))return;
    u32 target=source_vs_word(guide.actor+108),proc=source_vs_word(row+12);
    if(!source_vs_span(proc,112)||source_vs_word(proc-4)!=gk_type_offset("warp-gate-switch")||
       source_vs_word(proc+48)!=source_vs_word(row+8)||!source_vs_word(proc+36))return;
    u32 gate=source_vs_word(proc+108);
    if(!source_vs_span(gate,140)||source_vs_word(gate+136)!=proc||
       !source_vs_span(target,140)||source_vs_word(target+136)!=guide.actor)return;
    for(unsigned i=0;i<n;++i){
        u32 a=source_vs_word(list+8+16*i),b=source_vs_word(list+12+16*i);
        if((a==gate&&b==target)||(a==target&&b==gate)){
            guide.events|=guide_bit(G_BLOCK);
            return;
        }
    }
}
static void guide_tick(u32 level,u32 actor,u32 info,unsigned show)
{
    if(guide_slot<2||guide_slot>=MAX_CHARS||num_chars!=guide_slot+1||!chars[guide_slot].loaded||
       !chars[guide_slot].anim_loaded){guide_leave();return;}
    unsigned prior=guide.orb_frames;guide.orb_frames=0;
    u32 list=source_vs_word(level+280),pid=source_vs_word(actor+36);
    if(!pid||!source_vs_span(list,12+152*64)||source_vs_word(list)!=152){guide_leave();return;}
    if(guide.actor!=actor||guide.pid!=pid||guide.level!=level||guide.list!=list){
        guide_leave();prior=0;guide.actor=actor;guide.pid=pid;guide.level=level;guide.list=list;
    }
    u32 sc=gk_sym_value("*setting-control*");
    float volume=0;
    if(source_vs_span(sc,80)&&source_vs_word(sc-4)==gk_type_offset("setting-control"))
        memcpy(&volume,gk_ee_base+sc+24,4);
    bool allow=show&&volume>0&&volume<=100.f&&source_vs_word(sc+56)==GK_SYMTAB_OFF+8&&
        gk_sym_value("*master-mode*")==source_lv_symbol("game")&&
        gk_sym_value("*progress-process*")==GK_SYMTAB_OFF;
    if(!allow){
        guide_finish(false);guide.qid=guide.events=0;
        return;
    }
    u64 now=svcGetSystemTick();
    u32 arr=source_vs_word(info+100),tasks=0;
    if(!source_vs_span(arr,12+116*16)||source_vs_word(arr-4)!=gk_type_offset("entity-perm-array")||
       source_vs_word(arr)!=116){guide_finish(false);return;}
    for(unsigned i=0;i<4;++i){
        u32 bits=source_vs_word(arr+12+(92u+i)*16+8);
        if((bits>>24)!=(92u+i)){guide_finish(false);return;}
        if(bits&256)tasks|=1u<<i;
    }
    if(guide.initialized){
        if((tasks&2)&&!(guide.tasks&2))guide.events|=guide_bit(G_OPEN);
        if((tasks&8)&&!(guide.tasks&8))guide.events|=guide_bit(G_ALL);
    }
    guide.initialized=true;guide.tasks=tasks;
    if(tasks==15)guide.events&=~guide_bit(G_BLOCK);
    else guide.events&=~guide_bit(G_RETURN);
    if(tasks!=15)guide.return_at=0;
    else if(!guide.return_at)guide.return_at=now+60ULL*SYSCLOCK_ARM11;
    else if(now>=guide.return_at)guide.events|=guide_bit(G_RETURN);
    float gain=fminf(1.f,volume*.0104f);
    if(guide.speaking){
        if(!gk_guide_voice_clock(&guide.now)){
            /* A revoked channel, error or short read is not a successful lesson. */
            bool done=guide.now>0&&guide.now+384u>=guide.duration;
            guide_finish(done);
        }else if(now-guide.start>25ULL*SYSCLOCK_ARM11)guide_finish(false);
    }
    if(guide.qid){
        if(guide.speaking&&!guide.stream)guide_finish(false);
        if(!guide.speaking)guide_play(guide.queued,gain,guide.qid,guide.qgroup);
        guide.qid=0;
    }
    for(unsigned i=60;i<=76;i+=4)if(source_vs_word(sc+i)!=GK_SYMTAB_OFF)return;
    if(gk_sym_value("*hint-semaphore*")!=GK_SYMTAB_OFF)return;
    float pos[3];
    u32 root=source_vs_word(actor+108);
    if(!source_vs_span(root,24)||!source_vs_vector(root+12,pos))return;
    if(now>=guide.jump_at)guide.seen&=~guide_bit(G_JUMP);
    if(now>=guide.return_at)guide.seen&=~guide_bit(G_RETURN);
    u32 omit=guide.seen|guide.failed;
    /* Recheck the Orb radius, actual alternate and settings every frame.
     * Never deliver a queued Orb message after leaving the zone. */
    guide.events&=~guide_bit(G_ORB);
    if(!guide.speaking&&!(omit&guide_bit(G_ORB))&&guide_zone(0,pos)){
        guide.orb_frames=prior<2?prior+1:2;
        if(prior<2)gk_logf("GUIDE eligible f=%u run=%u alternate=17609 live=1 hints=1 free=1 heroXZ=%.2f,%.2f",
            source_world_frames,guide.orb_frames,pos[0]/4096.f,pos[2]/4096.f);
        if(prior)guide.events|=guide_bit(G_ORB);
    }
    /* Preserve an eligible crossing while a previous spoken lesson ends.
     * Validate the alternate before queuing, as training-cam does. */
    for(unsigned i=1;i<7;++i){
        const u32 bit=guide_bit(i+1);
        if(!((omit|guide.events)&bit)&&!(guide.speaking&&guide.cue==i+1)&&
           guide_zone(i,pos))guide.events|=bit;
    }
    if(tasks&4u)guide.events&=~guide_bit(G_JUMP);
    if(guide.speaking)return;
#if JAK_SFX
    if(gk_native_sfx_speaking())return;
#endif
    unsigned cue=G_COUNT;
    for(unsigned i=G_FLY;i<G_COUNT;++i)if((guide.events&~omit)&guide_bit(i)){cue=i;break;}
    /* Training ambient 20724, text 0x900. Sphere in original EE units. */
    static const u32 bits[4]={0xcaa11d60u,0x46e51906u,0x4a805debu,0x48185bbfu};
    float sphere[4];memcpy(sphere,bits,sizeof sphere);
    if(cue==G_COUNT&&!(omit&1)&&guide_near(pos,sphere,sphere[3]))cue=G_INTRO;
    for(unsigned i=0;cue==G_COUNT&&i<7;++i)
        if(((guide.events&~omit)&guide_bit(i+1)))cue=i+1;
    if(cue<G_COUNT&&guide_play(cue,gain,0,0)){
        if(cue==G_JUMP)guide.jump_at=now+30ULL*SYSCLOCK_ARM11;
        if(cue==G_RETURN)guide.return_at=now+60ULL*SYSCLOCK_ARM11;
    }
}
static void guide_draw(u32 level,const C3D_Mtx *camera)
{
    if(!level||level!=guide.level||!guide.speaking||guide_slot<0)return;
    Char *ch=chars+guide_slot;
    if(!ch->loaded||!ch->anim_loaded)return;
    float dx=walk_tgt[0]-walk_eye[0],dz=walk_tgt[2]-walk_eye[2];
    float len=sqrtf(dx*dx+dz*dz);
    if(!(len>.01f))return;
    dx/=len;dz/=len;
    const float seconds=guide.now*(1.f/1024.f);
    const float tail=(guide.duration>guide.now?guide.duration-guide.now:0)*(1.f/1024.f);
    float enter=fminf(fminf(seconds,tail)*2.5f,1.f);
    enter=enter*enter*(3.f-2.f*enter);
    float side=2.25f*enter;
    float p[3]={chars[0].pos3[0]+dz*side-dx*1.4f,
                chars[0].pos3[1]+2.45f+.4f*sinf(6.2831853f*seconds),
                chars[0].pos3[2]-dx*side-dz*1.4f};
    float vx=p[0]-walk_eye[0],vy=p[1]-walk_eye[1],vz=p[2]-walk_eye[2];
    if(vx*vx+vy*vy+vz*vz<4.f||vx*dx+vz*dz<1.f||enter<.05f)return;
    C3D_Mtx model,view;
    Mtx_Identity(&model);
    Mtx_Translate(&model,p[0],p[1],p[2],false);
    Mtx_RotateY(&model,atan2f(chars[0].pos3[0]-p[0],chars[0].pos3[2]-p[2]),true);
    Mtx_Scale(&model,enter,enter,enter);
    Mtx_Multiply(&view,camera,&model);
    float local[16];mIdent(local);
    cmdbufGuard();
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
    drawChar(ch,guide_slot,seconds,local);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
    if(!guide.drawn){guide.drawn=true;gk_logf("GUIDE draw %s speaker-idle f=%u",guide_names[guide.cue],source_world_frames);}
}

