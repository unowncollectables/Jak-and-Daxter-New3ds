/* Run the original gameplay tail from the game's real draw-hook slot so
 * the stock display process and GOAL symbol context stay intact. */
extern void gk_source_training_native_draw_hook(void);
extern uint32_t gk_source_scope_beach_actor_births(uint32_t level);
#if JAK_LEVEL_ACTORS
extern uint32_t gk_source_take_refused_births(void);
extern void gk_source_watch_step(void);
#endif
static uint32_t source_training_draw_hook_level(void)
{
#if !JAK_OPENING_GAME
    if(gk_source_intro_owns_level_boundaries())return 0;
#endif
    /* (with JAK_OPENING_GAME the opening is drawn from the game itself, so
       its frames need the draw hook as any other: its actors, light, sky,
       sea, textures and births) */
    const uint32_t gi=gk_sym_value("*game-info*"),target=gk_sym_value("*target*");
    const uint32_t target_t=gk_type_offset("target"),level_t=gk_type_offset("level");
#if JAK_TITLE_GAME
    const uint32_t level=source_title_or_own_level(source_vs_word(target+472));
#else
    const uint32_t level=source_vs_word(target+472);
#endif
    if(!target_t||!level_t||!source_vs_span(target,476)||source_vs_word(target-4)!=target_t||
        source_vs_word(gi)!=source_lv_symbol("play")||!source_vs_span(level,48)||
        source_vs_word(level-4)!=level_t||
        (source_vs_word(level)!=source_lv_symbol("training")&&source_vs_word(level)!=source_lv_symbol("beach")&&
         source_vs_word(level)!=source_lv_symbol("village1")
#if JAK_LEVEL_ACTORS
         &&!source_bg3_level_name(source_vs_word(level))
#endif
         )||
        source_vs_word(level+16)!=source_lv_symbol("active"))return 0;
    /* Training becomes active before the stock new-game target continues.
     * Do not attach the supplementary actor/touch dispatch while that
     * startup state is still constructing the original draw connections.
     * The stock display loop and visibility processing are unmodified. */
    const uint32_t resume=gk_sym_value("target-continue");
    if(!resume||resume==GK_SYMTAB_OFF||
       source_vs_word(target+52u)==resume||source_vs_word(target+72u)==resume)
        return 0;
    return level;
}
static uint32_t source_training_draw_hook_pointer(void)
{
    return (uint32_t)(uintptr_t)gk_source_training_native_draw_hook-
           (uint32_t)(uintptr_t)gk_ee_base;
}
#if defined(JAK_ORB_VISIBILITY) && JAK_ORB_VISIBILITY
static void money_feedback_begin(uint32_t level);
static void money_feedback_end(void);
#endif
#ifndef JAK_QA_PICKUPS
#define JAK_QA_PICKUPS 0
#endif
#if JAK_QA_PICKUPS
/* JAK_QA_PICKUPS (test builds only): the nearest pickup of each kind that is
 * still there, and the stick that walks Jak straight to it, so a run can be
 * steered from the log with ordinary input. Reads only. */
/* the eco in a loose eco, a vent or a crate (its 'eco-info): 1 yellow, 2 red,
 * 3 blue, 4 green, as pickup-type counts them; 0 for anything else */
static unsigned source_qa_eco_kind(uint32_t entity)
{
    const uint32_t n=source_vs_word(entity),base=source_vs_word(entity+8),tag=source_vs_word(entity+24);
    if(!n||n>64u||!source_vs_span(tag,n*16u))return 0;
    for(uint32_t i=0;i<n;++i){
        if(strcmp(gk_symbol_name(source_vs_word(tag+16u*i)),"eco-info"))continue;
        const uint32_t at=base+(source_vs_word(tag+16u*i+12)&0xffffu);
        const uint32_t kind=source_vs_span(at,4)?source_vs_word(at):0;
        return kind<=4u?kind:0;
    }
    return 0;
}
static void source_log_nearest_pickups(uint32_t actor)
{
    /* The names the level files use: "eco" is any loose eco (it picks its
     * kind when it is born), "ecovent" the blue vent. */
    static const char *const kinds[]={"crate","money","fuel-cell","eco","ecovent",
                                      "ventblue","ventyellow","ventred","warp-gate-switch","water-vol",
                                      /* whatever holds that eco: loose, a vent, a crate */
                                      "yellow-eco","red-eco"};
    enum { KINDS=sizeof kinds/sizeof kinds[0], YELLOW=KINDS-2 };
    const uint32_t group=gk_sym_value("*level*"),cam=gk_sym_value("*math-camera*");
    const uint32_t root=source_vs_word(actor+108);
    if(!source_vs_span(group,4)||!source_vs_span(cam,860)||!source_vs_span(root,24))return;
    float jak[3],eye[3];
    memcpy(jak,gk_ee_base+root+12,12);
    memcpy(eye,gk_ee_base+cam+844,12);
    float f[2]={jak[0]-eye[0],jak[2]-eye[2]};
    const float fl=sqrtf(f[0]*f[0]+f[1]*f[1]);
    if(!(fl>1.f))return;
    f[0]/=fl;f[1]/=fl;
    float best[KINDS];
    uint32_t aid[KINDS];
    for(unsigned k=0;k<KINDS;++k)best[k]=1e30f;
    for(unsigned s=0;s<3u&&s<source_vs_word(group);++s){
        const uint32_t level=group+0x60u+0xa30u*s;
        if(!source_vs_span(level,284)||source_vs_word(level+16)!=source_lv_symbol("active"))continue;
        const uint32_t list=source_vs_word(level+280),n=source_vs_span(list,12)?source_vs_word(list):0;
        if(!n||n>2048u||!source_vs_span(list,12+n*64))continue;
        for(uint32_t i=0;i<n;++i){
            const uint32_t link=list+12+i*64,e=source_vs_word(link+8);
            if((source_vs_word(link+56)&4u)||!source_vs_span(e,56))continue;
            const uint32_t type=source_vs_word(e+52);
            const unsigned eco=type==gk_type_offset("eco")||type==gk_type_offset("ecovent")||type==gk_type_offset("crate")?
                source_qa_eco_kind(e):0;
            for(unsigned k=0;k<KINDS;++k){
                if(k<YELLOW?type!=gk_type_offset(kinds[k]):eco!=k-YELLOW+1u)continue;
                float at[3];
                memcpy(at,gk_ee_base+link+32,12);
                const float dx=at[0]-jak[0],dz=at[2]-jak[2],dy=at[1]-jak[1],d=dx*dx+dy*dy+dz*dz;
                if(d<best[k]){best[k]=d;aid[k]=link;}
            }
        }
    }
    gk_logf("QASEEK jak=(%.1f,%.1f,%.1f)m",(double)(jak[0]/4096.f),(double)(jak[1]/4096.f),(double)(jak[2]/4096.f));
    for(unsigned k=0;k<KINDS;++k){
        if(best[k]>1e29f)continue;
        const uint32_t link=aid[k];
        float at[3];
        memcpy(at,gk_ee_base+link+32,12);
        const float dx=at[0]-jak[0],dz=at[2]-jak[2],flat=sqrtf(dx*dx+dz*dz);
        const float ahead=flat>1.f?(dx*f[0]+dz*f[1])/flat:0.f,right=flat>1.f?(dz*f[0]-dx*f[1])/flat:0.f;
        const uint32_t p=source_vs_word(link+12);
        gk_logf("QASEEK %s (%s) aid=%lu %.1fm away %+.1fm up born=%u axis=%d %d",kinds[k],
                p!=GK_SYMTAB_OFF&&source_vs_span(p,52)?gk_type_name_any(source_vs_word(p-4)):"not born",
                (unsigned long)source_vs_word(link+60),(double)(sqrtf(best[k])/4096.f),
                (double)((at[1]-jak[1])/4096.f),source_vs_word(link+12)!=GK_SYMTAB_OFF,
                (int)(right*32000.f),(int)(-ahead*32000.f));
    }
}
#endif

/* What the player picked up and broke, read from the game's own counts, for
 * the log: the wallet, the Orbs, Scout Flies and Power Cells of the save, the
 * eco Jak carries, and each active level's crates by the dead bit of their
 * entity. Nothing here writes to the game. */
static void source_log_pickups(void)
{
    static float was[4];
    static uint32_t eco_was,crates_was[3],crates_level[3],info_was;
    const uint32_t info=gk_sym_value("*game-info*"),actor=gk_sym_value("*target*");
    if(!source_vs_span(info,96)||source_vs_word(info-4)!=gk_type_offset("game-info"))return;
    static const uint8_t at[4]={16,20,88,92};
    float now[4];
    for(unsigned i=0;i<4;++i)memcpy(now+i,gk_ee_base+info+at[i],4);
    if(info!=info_was||memcmp(now,was,sizeof now)){
        gk_logf("PICKUP orbs=%.0f (%+.0f) all-time=%.0f scout-flies=%.0f (%+.0f) power-cells=%.0f (%+.0f)",
                (double)now[0],(double)(now[0]-was[0]),(double)now[1],(double)now[2],(double)(now[2]-was[2]),
                (double)now[3],(double)(now[3]-was[3]));
        memcpy(was,now,sizeof was);
        info_was=info;
    }
    if(source_vs_span(actor,144)&&source_vs_word(actor-4)==gk_type_offset("target")){
        const uint32_t fact=source_vs_word(actor+140u);
        if(source_vs_span(fact,72)&&source_vs_word(fact-4)==gk_type_offset("fact-info-target")){
            float level;memcpy(&level,gk_ee_base+fact+40u,4);
            const uint32_t eco=level>0.f?source_vs_word(fact+36u):0;
            if(eco!=eco_was){
                static const char *const names[8]={"none","yellow","red","blue","green","orb","power cell","green pill"};
                gk_logf("PICKUP eco now %s",eco<8u?names[eco]:"?");
                eco_was=eco;
            }
        }
    }
    static unsigned turn;
    if(++turn&7u)return;
#if JAK_QA_PICKUPS
    if(!(turn&31u)&&source_vs_span(actor,144)&&source_vs_word(actor-4)==gk_type_offset("target"))
        source_log_nearest_pickups(actor);
#endif
    const uint32_t group=gk_sym_value("*level*"),crate=gk_type_offset("crate");
    if(!source_vs_span(group,4)||source_vs_word(group-4)!=gk_type_offset("level-group"))return;
    for(unsigned s=0;s<3u&&s<source_vs_word(group);++s){
        const uint32_t level=group+0x60u+0xa30u*s;
        if(!source_vs_span(level,284)||source_vs_word(level+16)!=source_lv_symbol("active"))continue;
        const uint32_t list=source_vs_word(level+280);
        if(!source_vs_span(list,12))continue;
        const uint32_t n=source_vs_word(list);
        if(n>2048u||!source_vs_span(list,12+n*64))continue;
        uint32_t broken=0,all=0,alive=0;
        for(uint32_t i=0;i<n;++i){
            const uint32_t link=list+12+i*64,e=source_vs_word(link+8);
            if(!source_vs_span(e,56)||source_vs_word(e+52)!=crate)continue;
            ++all;
            broken+=(source_vs_word(link+56)>>2)&1u;
            alive+=source_vs_word(link+12)!=GK_SYMTAB_OFF;
        }
        const uint32_t name=source_vs_word(level);
        if(crates_level[s]!=name||crates_was[s]!=broken){
            gk_logf("PICKUP crates in %s: %lu broken of %lu, %lu standing near",gk_symbol_name(name),
                    (unsigned long)broken,(unsigned long)all,(unsigned long)alive);
            crates_level[s]=name;crates_was[s]=broken;
        }
    }
}
static uint32_t source_training_begin_native_draw_tail(void)
{
    const uint32_t noop=gk_sym_value("nothing");
#if defined(JAK_ORB_VISIBILITY) && JAK_ORB_VISIBILITY
    const uint32_t owned_level=noop&&gk_sym_value("*draw-hook*")==noop?
        source_training_draw_hook_level():0;
    money_feedback_begin(owned_level);
    if(!owned_level)return 0;
#else
    if(!noop||gk_sym_value("*draw-hook*")!=noop||!source_training_draw_hook_level())return 0;
#endif
    gk_set_sym_value("*draw-hook*",source_training_draw_hook_pointer());
    return noop;
}
static void source_training_end_native_draw_tail(uint32_t previous)
{
#if defined(JAK_ORB_VISIBILITY) && JAK_ORB_VISIBILITY
    if(previous)money_feedback_end();
#endif
    if(previous&&gk_sym_value("*draw-hook*")==source_training_draw_hook_pointer())
        gk_set_sym_value("*draw-hook*",previous);
}
#if !JAK_ALL_EYES /* otherwise the game's own update-eyes draws every slot */
static void source_training_eye_dma(uint32_t pp,uint32_t symtab)
{
    const unsigned demand=source_hero_eye_demand();
    gs_hero_eye_request(0,0);
    if(!demand)return;
    const uint32_t disp=gk_sym_value("*display*"),dt=gk_type_offset("display");
    const uint32_t work=gk_sym_value("*eye-work*"),array=gk_sym_value("*eye-control-array*");
    const uint32_t eyepage=gk_sym_value("*eyes-base-page*");
    const uint32_t fn=gk_sym_value("update-eyes");
    if(!source_vs_span(disp-4,636)||!dt||source_vs_word(disp-4)!=dt||
       !fn||fn==GK_SYMTAB_OFF||fn!=gk_func_value("update-eyes")||
       !source_vs_span(work,256)||!source_vs_span(array-4,16+11*96)||
       source_vs_word(array-4)!=gk_type_offset("eye-control-array")||!eyepage||eyepage>=512)
        return;
    const uint32_t fi=source_vs_word(disp+556);
    if(fi>=2)return;
    const uint32_t frame=source_vs_word(disp+0x244+32*fi);
    if(!source_vs_span(frame,44))return;
    const uint32_t buf=source_vs_word(frame+36),bucket=source_vs_word(frame+40);
    const uint32_t bt=gk_type_offset("dma-buffer");
    if(!bt||!source_vs_span(buf-4,16)||source_vs_word(buf-4)!=bt||
       (bucket&15u)||!source_vs_span(bucket,0x800))return;
    const uint32_t base=source_vs_word(buf+4),end=source_vs_word(buf+8);
    if((base&15u)||end<base||end-base<16384||!source_vs_span(base,16384))return;
    const uint32_t actor=gk_sym_value("*target*"),side=source_vs_word(source_vs_word(actor+204));
    uint32_t draw_state[2]={0,0}, layer_array[2]={0,0};
    unsigned owners=0;
    for(unsigned i=0;i<11;++i){
        const uint32_t slot=array+12+i*96, owner=source_vs_word(source_vs_word(slot));
        if(!source_vs_span(owner,40)||owner==GK_SYMTAB_OFF||
           !source_vs_word(slot+4)||source_vs_word(slot+4)!=source_vs_word(owner+36))continue;
        const uint32_t shaders=source_vs_word(slot+16);
        if(!source_vs_span(shaders,320)||shaders==GK_SYMTAB_OFF)continue;
        if(i==0&&(demand&1u)&&owner==actor){owners|=1u;draw_state[0]=source_vs_word(owner+116);layer_array[0]=shaders;}
        if(i==1&&(demand&2u)&&owner==side){owners|=2u;draw_state[1]=source_vs_word(owner+116);layer_array[1]=shaders;}
    }
    if(!owners)return;
    uint8_t saved_shader[2][240];
    const uint32_t encode=gk_sym_value("adgif-shader<-texture!");
    const uint32_t remap=gk_sym_value("level-remap-texture");
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    uint32_t tex[2][3]={0};
    bool patch=encode&&encode==gk_func_value("adgif-shader<-texture!")&&remap&&
        remap==gk_func_value("level-remap-texture")&&(!layer_array[0]||!layer_array[1]||layer_array[0]!=layer_array[1]);
    static const uint32_t expected[2][3]={{0x03e00614,0x1cf06a14,0x1cf06114},
                                          {0x03e00614,0x1cf06a14,0x5fc00914}};
    for(unsigned i=0;i<2&&patch;++i)if(owners&(1u<<i))for(unsigned k=0;k<3&&patch;++k){
        const uint32_t sh=layer_array[i]+80u*k,id=source_vs_word(sh+24);
        if(id!=expected[i][k]){patch=false;break;}
        const uint32_t resolved=gk_call1((const void *)(uintptr_t)(uint32_t)(ee+remap),gk_ee_base,pp,symtab,id);
        const uint32_t pageid=resolved>>20,idx=(resolved>>8)&4095u;
        const uint32_t dir=gk_sym_value("*texture-page-dir*");
        const bool okdir=source_vs_span(dir-4,8)&&source_vs_word(dir-4)==gk_type_offset("texture-page-dir")&&
            pageid<source_vs_word(dir)&&source_vs_span(dir+8+12u*pageid,4);
        const uint32_t page=okdir?source_vs_word(dir+8+12u*pageid):0;
        const bool valid=source_vs_span(page-4,128)&&source_vs_word(page-4)==gk_type_offset("texture-page")&&
                     source_vs_word(page+8)==(resolved>>20)&&idx<source_vs_word(page+12)&&
                     source_vs_span(page+124+4u*idx,4);
        const uint32_t t=valid?source_vs_word(page+124+4u*idx):0;
        if(resolved!=id||!source_vs_span(t,32)||source_vs_word(t)!=0x00100010||
           ((source_vs_word(t+4)>>16)&255u)!=0x13){patch=false;break;}
        tex[i][k]=t;
    }
    if(!patch)return;
    for(unsigned i=0;i<2;++i)if(owners&(1u<<i)){
        if(!source_vs_span(draw_state[i],1))return;
    }
    for(unsigned i=0;i<2;++i)if(owners&(1u<<i)){
        memcpy(saved_shader[i],gk_ee_base+layer_array[i],240);
        for(unsigned k=0;k<3;++k)
            (void)gk_call2((const void *)(uintptr_t)(uint32_t)(ee+encode),gk_ee_base,pp,symtab,
                           layer_array[i]+80u*k,tex[i][k]);
    }
    uint8_t prior[2]={0,0};
    for(unsigned i=0;i<2;++i)if(owners&(1u<<i)){
        prior[i]=gk_ee_base[draw_state[i]];
        gk_ee_base[draw_state[i]]=prior[i]|8u;
    }
    gs_hero_eye_request(owners,eyepage);
    (void)gk_call1((const void *)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+fn),
                   gk_ee_base,pp,symtab,0);
    for(unsigned i=0;i<2;++i)if(owners&(1u<<i)){
        gk_ee_base[draw_state[i]]=prior[i];
        memcpy(gk_ee_base+layer_array[i],saved_shader[i],240);
    }
}
#endif

#include "native-training-actor-feedback.inc"

#if JAK_MERC
/* The foreground half of the game's real-main-draw-hook (drawable.gc), in
 * its order: both level-default foreground engines, then
 * bones-mtx-calc-execute. Each visible process-drawable's draw-bones then
 * sends its pc-merc-draw-request, which native-merc.inc draws. Generic
 * (mercneric), shadow and sprite execution are not run yet. */
static void source_merc_foreground(uint32_t pp,uint32_t symtab)
{
    static uint32_t fe,bm,engine_t,frame_t,display_t,group_t;
    if(!fe){
        fe=gk_func_value("foreground-engine-execute");
        bm=gk_func_value("bones-mtx-calc-execute");
        engine_t=gk_type_offset("engine");
        frame_t=gk_type_offset("display-frame");
        display_t=gk_type_offset("display");
        group_t=gk_type_offset("level-group");
    }
    if(!fe||!bm||!engine_t||!frame_t||!display_t||!group_t)return;
    const uint32_t group=gk_sym_value("*level*"),disp=gk_sym_value("*display*");
    if(!source_vs_span(group,0x60u+3u*0xa30u)||source_vs_word(group-4)!=group_t||
       !source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t)return;
    const uint32_t on=source_vs_word(disp+556u);
    if(on>5u)return;
    const uint32_t frame=source_vs_word(disp+564u+32u*on+16u);
    if(!source_vs_span(frame,8)||source_vs_word(frame-4)!=frame_t)return;
    /* The hook's merc reset, before the foreground: *merc-global-array*
       count 0 and *merc-globals* back to its first entry (its globals at
       +4), and the shadow queue's cur-run (+4) 0. foreground-engine-execute
       adds one to cur-run each call, so without this the run index passes
       the queue's 15 runs within a few frames and writes past it. */
    const uint32_t mga=gk_sym_value("*merc-global-array*"),sq=gk_sym_value("*shadow-queue*");
    if(!source_vs_span(mga,0x84u)||!source_vs_span(sq,0xf8u))return;
    memset(gk_ee_base+mga,0,4);
    gk_set_sym_value("*merc-globals*",mga+4u);
    memset(gk_ee_base+sq+4u,0,4);
    /* level-default is the third inline level; foreground-draw-engine is
       its engine array (layout offset 272, basic-relative 268). */
    const uint32_t lev=group+0x60u+2u*0xa30u;
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    for(uint32_t i=0;i<2u;++i){
        const uint32_t engine=source_vs_word(lev+268u+4u*i);
        if(!source_vs_span(engine,4)||source_vs_word(engine-4)!=engine_t)continue;
        (void)gk_call4((const void *)(uintptr_t)(uint32_t)(ee+fe),gk_ee_base,pp,symtab,engine,frame,2u,i);
    }
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+bm),gk_ee_base,pp,symtab,0u);
}
#endif

#if JAK_TIME_OF_DAY
/* The time-of-day part of real-main-draw-hook (drawable.gc): the game's own
 * update-time-of-day runs each level's mood function (lights, fog, sky
 * colours, the mood times the ground's colours follow), blends the two
 * levels' moods into *time-of-day-context* (the light groups merc draws
 * use) and makes the sky textures. gs_ps2.c is told which framebuffer is
 * the display, so the sky textures' render-to-texture draws stay off the
 * picture. */
static void source_time_of_day_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t tod,ctx_t,display_t;
    if(!tod){
        tod=gk_func_value("update-time-of-day");
        ctx_t=gk_type_offset("time-of-day-context");
        display_t=gk_type_offset("display");
    }
    if(!tod||!ctx_t||!display_t)return;
    const uint32_t ctx=gk_sym_value("*time-of-day-context*"),disp=gk_sym_value("*display*");
    if(!source_vs_span(ctx,16)||source_vs_word(ctx-4)!=ctx_t||
       !source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t)return;
    const uint32_t on=source_vs_word(disp+556u);
    if(on>5u)return;
    /* virtual-frame (20 bytes, 32 apart in display frames, as bg-clear-color
       at 760 shows): display, display-last, gif, draw, frame; draw-env
       starts with FRAME_1 */
    const uint32_t draw=source_vs_word(disp+564u+32u*on+12u);
    if(source_vs_span(draw,8))gs_set_display_fbp(source_vs_word(draw)&0x1FFu);
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+tod),gk_ee_base,pp,symtab,ctx);
}
#endif

#if JAK_MERC || JAK_SPRITE || JAK_TEX_UPLOAD || JAK_TIME_OF_DAY || JAK_SKY || JAK_SHADOW || JAK_OCEAN
/* The first lines of real-main-draw-hook (drawable.gc): the render enables
 * from the menu masks. *vu1-enable-user* is defined as 0 and only the hook
 * sets it, so without this every step that checks it sends nothing:
 * draw-bones' pc-merc-draw-request (merc), its generic and shadow parts,
 * shadow-execute-all. */
static void source_render_enables_step(void)
{
    gk_set_sym_value("*vu1-enable-user*",gk_sym_value("*vu1-enable-user-menu*"));
    gk_set_sym_value("*texture-enable-user*",gk_sym_value("*texture-enable-user-menu*"));
}
#endif

#if JAK_SKY || JAK_SHADOW || JAK_OCEAN || JAK_GENERIC || JAK_SPRITE_DISTORT || JAK_DIRECT
/* gs_ps2.c is given this frame's bucket tags (display-frame bucket-group,
 * layout 44), so it knows which bucket each packet of the chain is in: the
 * sky-draw bucket and the sky blends, the shadow bucket, the generic
 * buckets. */
static void source_bucket_group_step(void)
{
    static uint32_t display_t,frame_t;
    if(!display_t){
        display_t=gk_type_offset("display");
        frame_t=gk_type_offset("display-frame");
    }
    if(!display_t||!frame_t)return;
    const uint32_t disp=gk_sym_value("*display*");
    if(!source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t)return;
    const uint32_t on=source_vs_word(disp+556u);
    if(on>5u)return;
    const uint32_t frame=source_vs_word(disp+564u+32u*on+16u);
    if(!source_vs_span(frame,48)||source_vs_word(frame-4)!=frame_t)return;
    const uint32_t buckets=source_vs_word(frame+40u);
    if(source_vs_span(buckets,16u*70u))gs_set_bucket_group(buckets);
}
#endif

#if JAK_SKY
/* The sky part of real-main-draw-hook (drawable.gc), before its
 * update-time-of-day: with the sky renderer bit set in the enable mask, the
 * game's render-sky-tng (gk-native-sky-tng.c: the compiled game code lacks
 * it) when the level's mood has a sky and the sky
 * textures were made (*sky-drawn*), otherwise the hook's screen-gradient
 * fill with the mood's erase colour; with the bit clear, the fill with the
 * display's clear colour. gs_ps2.c is told the choice, which native-sky.inc
 * draws. */
bool gk_render_sky_tng(uint32_t pp);
static void source_sky_step(uint32_t pp,uint32_t symtab)
{
    (void)symtab;
    static uint32_t ctx_t,display_t;
    if(!ctx_t||!display_t){
        ctx_t=gk_type_offset("time-of-day-context");
        display_t=gk_type_offset("display");
    }
    if(!ctx_t||!display_t)return;
    const uint32_t ctx=gk_sym_value("*time-of-day-context*"),disp=gk_sym_value("*display*");
    /* time-of-day-context: erase-color at layout 2088, sky at 2108;
       display: bg-clear-color at 760 */
    if(!source_vs_span(ctx,2112u)||source_vs_word(ctx-4)!=ctx_t||
       !source_vs_span(disp,760u)||source_vs_word(disp-4)!=display_t)return;
    if(!(gk_sym_value("*vu1-enable-user-menu*")&8u)){ /* vu1-renderer-mask sky */
        gs_set_sky_choice(2u,source_vs_word(disp+756u));
        return;
    }
    if(source_vs_word(ctx+2104u)!=GK_SYMTAB_OFF&&gk_sym_value("*sky-drawn*")!=GK_SYMTAB_OFF){
        gs_set_sky_choice(1u,0u);
        (void)gk_render_sky_tng(pp);
    }else
        gs_set_sky_choice(2u,source_vs_word(ctx+2084u));
}
#endif

#if JAK_TEX_UPLOAD
/* The texture-upload part of real-main-draw-hook (drawable.gc), in its
 * order, with the enable mask it copies from *texture-enable-user-menu*:
 * every active level's tfrag (1), pris (2), shrub (4), then alpha (8) with
 * the first common page in the common-page mask, then water (16). The game's
 * add-tex-to-dma! and upload-one-common! send their uploads to the texture
 * buckets as pc-port packets, which gs_ps2.c applies. */
static void source_texture_upload_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t add,common,pool_t,level_t,group_t;
    if(!add){
        add=gk_func_value("(method add-tex-to-dma! texture-pool)");
        common=gk_func_value("(method upload-one-common! texture-pool)");
        pool_t=gk_type_offset("texture-pool");
        level_t=gk_type_offset("level");
        group_t=gk_type_offset("level-group");
    }
    if(!add||!common||!pool_t||!level_t||!group_t)return;
    /* method table slots: add-tex-to-dma! is method 14, upload-one-common! 21 */
    if(source_vs_word(pool_t+16u+4u*14u)!=add||source_vs_word(pool_t+16u+4u*21u)!=common)return;
    const uint32_t pool=gk_sym_value("*texture-pool*"),group=gk_sym_value("*level*");
    if(!source_vs_span(pool,32)||source_vs_word(pool-4)!=pool_t||
       !source_vs_span(group,0x60u+3u*0xa30u)||source_vs_word(group-4)!=group_t)return;
    const uint32_t length=source_vs_word(group);
    if(length>3u)return;
    const uint32_t mask=gk_sym_value("*texture-enable-user-menu*");
    const uint32_t active=source_lv_symbol("active");
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    const uint32_t level0=group+0x60u;
    static const uint32_t bits[5]={1u,2u,4u,8u,16u};
    for(uint32_t kind=0;kind<5u;++kind){
        if(!(mask&bits[kind]))continue;
        bool uploaded_common=false;
        for(uint32_t i=0;i<length;++i){
            const uint32_t lev=group+0x60u+0xa30u*i;
            if(source_vs_word(lev-4)!=level_t||source_vs_word(lev+16u)!=active)continue;
            (void)gk_call3((const void *)(uintptr_t)(uint32_t)(ee+add),gk_ee_base,pp,symtab,pool,lev,kind);
            if(kind==3u&&!uploaded_common){
                (void)gk_call2((const void *)(uintptr_t)(uint32_t)(ee+common),gk_ee_base,pp,symtab,pool,level0);
                uploaded_common=true;
            }
        }
        if(kind==3u&&!uploaded_common)
            (void)gk_call2((const void *)(uintptr_t)(uint32_t)(ee+common),gk_ee_base,pp,symtab,pool,level0);
    }
}
#endif

#if JAK_OCEAN
/* The ocean part of real-main-draw-hook (drawable.gc), after
 * update-time-of-day: the game's own update-ocean (which level's ocean
 * map is active) and draw-ocean (the wave heights, the ocean texture, the
 * far, mid and near ocean and the transition, into buckets 4 and 63; its
 * wave heights are also what ocean-get-height reads for the game's
 * objects). gs_ps2.c is first given the GS state reset-display-gs-state
 * sets for this frame (display.gc: SCISSOR_1 0..511 x 0..screen-masky,
 * XYOFFSET_1 0x7000 and screen-miny * 16 plus the half-line *oddeven*
 * offset, FRAME_1 the on-screen frame's FBP with FBW 8 in CT32, TEST_1
 * ZTST greater-or-equal, ZBUF_1 at 0x1c0 in CT24 with depth written),
 * which native-ocean.inc puts back after the ocean
 * texture as the PS2 game does. */
static void source_ocean_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t update,draw,display_t;
    if(!draw){
        update=gk_func_value("update-ocean");
        draw=gk_func_value("draw-ocean");
        display_t=gk_type_offset("display");
    }
    if(!update||!draw||!display_t)return;
    const uint32_t disp=gk_sym_value("*display*"),vp=gk_sym_value("*video-parms*");
    if(!source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t||!source_vs_span(vp,28u))return;
    const uint32_t on=source_vs_word(disp+556u);
    if(on>5u)return;
    const uint32_t drawenv=source_vs_word(disp+564u+32u*on+12u);
    if(!source_vs_span(drawenv,8))return;
    const uint32_t fbp=source_vs_word(drawenv)&0x1FFu;
    const uint32_t miny=source_vs_word(vp+16u),masky=source_vs_word(vp+24u)&0x7FFu;
    const uint32_t oddeven=gk_sym_value("*oddeven*");
    const uint64_t scissor=((uint64_t)0x1FFu<<16)|((uint64_t)masky<<48);
    const uint64_t xyoffset=0x7000u|((uint64_t)((miny*16u+oddeven*8u)&0xFFFFu)<<32);
    const uint64_t frame=(uint64_t)fbp|((uint64_t)8u<<16);
    const uint64_t test=(7u<<1)|(1u<<16)|(2u<<17);
    const uint64_t zbuf=0x1C0u|((uint64_t)1u<<24); /* ZBP 0x1c0, CT24, depth written */
    gs_set_display_reset(scissor,xyoffset,frame,test,zbuf);
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+update),gk_ee_base,pp,symtab,0u);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+draw),gk_ee_base,pp,symtab,0u);
}
#endif

#if JAK_GENERIC
/* The generic parts of real-main-draw-hook (drawable.gc). At its start,
 * before the texture uploads, the game's own generic-init-buffers: each
 * generic sink's bucket gets generic-init-buf's setup (GS test and zbuf,
 * the VU1 constants: fog and hvdf) and the sink's state is reset. After the
 * bones, generic-merc-execute-all on the frame's global buffer: mercneric
 * (OpenGOAL's own mips2c, JAK_MIPS2C_GENERIC) turns every model draw-bones
 * sent to generic into generic DMA in those buckets, which gs_ps2.c keeps
 * fragment by fragment and native-generic.inc draws. */
static void source_generic_init_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t fn;
    if(!fn)fn=gk_func_value("generic-init-buffers");
    if(!fn)return;
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+fn),gk_ee_base,pp,symtab,0u);
}
static void source_generic_merc_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t exec,display_t,frame_t;
    if(!exec){
        exec=gk_func_value("generic-merc-execute-all");
        display_t=gk_type_offset("display");
        frame_t=gk_type_offset("display-frame");
    }
    if(!exec||!display_t||!frame_t)return;
    const uint32_t disp=gk_sym_value("*display*");
    if(!source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t)return;
    const uint32_t on=source_vs_word(disp+556u);
    if(on>5u)return;
    const uint32_t frame=source_vs_word(disp+564u+32u*on+16u);
    if(!source_vs_span(frame,48)||source_vs_word(frame-4)!=frame_t)return;
    const uint32_t buf=source_vs_word(frame+36u); /* global-buf, layout 40 */
    if(!source_vs_span(buf,16))return;
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+exec),gk_ee_base,pp,symtab,buf);
}
#endif

#if JAK_SHADOW
/* The shadow part of real-main-draw-hook (drawable.gc), after the bones:
 * the game's own shadow-execute-all on the frame's global buffer and
 * *shadow-queue*, which the foreground's draw-bones filled. Its DMA goes
 * to the shadow bucket, which gs_ps2.c runs through the game's shadow VU1
 * program and native-shadow.inc draws. */
static void source_shadow_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t exec,display_t,frame_t;
    if(!exec){
        exec=gk_func_value("shadow-execute-all");
        display_t=gk_type_offset("display");
        frame_t=gk_type_offset("display-frame");
    }
    if(!exec||!display_t||!frame_t)return;
    const uint32_t disp=gk_sym_value("*display*"),sq=gk_sym_value("*shadow-queue*");
    if(!source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t||!source_vs_span(sq,0xf8u))return;
    const uint32_t on=source_vs_word(disp+556u);
    if(on>5u)return;
    const uint32_t frame=source_vs_word(disp+564u+32u*on+16u);
    if(!source_vs_span(frame,48)||source_vs_word(frame-4)!=frame_t)return;
    const uint32_t buf=source_vs_word(frame+36u); /* global-buf, layout 40 */
    if(!source_vs_span(buf,16))return;
    /* shadow-execute (mips2c) works in *gsf-buffer* (9216 bytes, the
     * shadow-dcache) and reads the camera matrix from *math-camera*; run 2's
     * build F faulted in shadow-init-vars reading host address 0x314, so
     * both are checked and logged once before the first call. */
    {
        static unsigned shown;
        const uint32_t gsf=gk_sym_value("*gsf-buffer*"),cam=gk_sym_value("*math-camera*");
        /* *gsf-buffer* is a kmalloc'd block (16-aligned); *math-camera* is a
         * basic, whose quadword fields sit at offsets that are 12 mod 16, so
         * the object itself is 4 mod 16 */
        const bool ok=source_vs_span(gsf,9216u)&&!(gsf&15u)&&source_vs_span(cam,428u)&&(cam&15u)==4u;
        if(shown<2u&&(!shown||!ok)){
            shown++;
            extern uint32_t gk_m2c_stack_room(void);
            gk_logf("SHADOW inputs gsf-buffer=%08lx math-camera=%08lx ee=%p queue=%08lx buf=%08lx stack_room=%lu %s",
                    (unsigned long)gsf,(unsigned long)cam,(void *)gk_ee_base,(unsigned long)sq,
                    (unsigned long)buf,(unsigned long)gk_m2c_stack_room(),
                    ok?"ok":"outside game memory: shadows not run");
        }
        if(!ok)return;
    }
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    (void)gk_call2((const void *)(uintptr_t)(uint32_t)(ee+exec),gk_ee_base,pp,symtab,buf,sq);
}
#endif

#if JAK_SPRITE
/* The sprite part of real-main-draw-hook (drawable.gc): when the sprite
 * renderer bit is set in the enable mask the hook copies from
 * *vu1-enable-user-menu*, run the game's own swap-fake-shadow-buffers and
 * sprite-draw. sprite-draw builds the sprite bucket's DMA (particles, 3d
 * sprites, fake shadows, HUD sprites); gs_ps2.c captures its VU1 chunks
 * and native-sprite.inc draws them. */
static void source_sprite_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t swap,draw,display_t;
    if(!draw){
        swap=gk_func_value("swap-fake-shadow-buffers");
        draw=gk_func_value("sprite-draw");
        display_t=gk_type_offset("display");
    }
    if(!swap||!draw||!display_t)return;
    if(!(gk_sym_value("*vu1-enable-user-menu*")&(1u<<16)))return; /* vu1-renderer-mask sprite */
    const uint32_t disp=gk_sym_value("*display*");
    if(!source_vs_span(disp,564u+6u*32u)||source_vs_word(disp-4)!=display_t)return;
    if(source_vs_word(disp+556u)>5u)return;
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+swap),gk_ee_base,pp,symtab,0u);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+draw),gk_ee_base,pp,symtab,disp);
}
#endif

#if JAK_ALL_EYES
/* The eyes part of real-main-draw-hook (after the shadows): the game's own
 * update-eyes, which draws every eye slot's iris, pupil and lids into the
 * eye page. gs_ps2.c keeps each slot's row (gs-hero-eyes.inc) and
 * native-merc.inc gives merc eye draws those textures. */
static void source_eyes_step(uint32_t pp,uint32_t symtab)
{
    static uint32_t fn;
    if(!fn)fn=gk_func_value("update-eyes");
    const uint32_t eyepage=gk_sym_value("*eyes-base-page*");
    if(!fn||!eyepage||eyepage>=512u){gs_hero_eye_request(0,0);return;}
    gs_hero_eye_request(0x7ffu,eyepage);
    (void)gk_call1((const void *)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+fn),gk_ee_base,pp,symtab,0);
}
#endif

#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
/* Time spent in each of the draw tail's steps (the game's own functions
 * they run, and any mips2c helpers and VU1 models those call), summed until
 * the frame report prints and clears them. */
enum { SOURCE_TAIL_STEPS=10 };
static const char *const source_tail_names[SOURCE_TAIL_STEPS]={"generic_init","texture_upload","sky","time_of_day","ocean","merc_foreground","generic_merc","shadow","eyes","sprite"};
static u64 source_tail_ticks[SOURCE_TAIL_STEPS];
#define SOURCE_TAIL_TIME(i,call) do{const u64 t0_=svcGetSystemTick();call;source_tail_ticks[i]+=svcGetSystemTick()-t0_;}while(0)
static void source_tail_report(unsigned n)
{
    char line[256];
    int k=0;
    for(unsigned i=0;i<SOURCE_TAIL_STEPS&&k<(int)sizeof line-24;++i){
        k+=snprintf(line+k,sizeof line-(size_t)k," %s=%llu",source_tail_names[i],
                    (unsigned long long)(source_tail_ticks[i]*1000000ULL/268123480ULL/(n?n:1u)));
        source_tail_ticks[i]=0;
    }
    gk_logf("TAILPERF us per frame:%s",line);
}
#else
#define SOURCE_TAIL_TIME(i,call) call
#endif

uint32_t source_training_native_draw_hook(uint32_t pp,uint32_t symtab)
{
    const uint32_t level=source_training_draw_hook_level();
    if(!level||symtab!=GK_SYMTAB_OFF)return GK_SYMTAB_OFF;
#if JAK_MERC || JAK_SPRITE || JAK_TEX_UPLOAD || JAK_TIME_OF_DAY || JAK_SKY || JAK_SHADOW || JAK_OCEAN
    /* real-main-draw-hook's steps, in its order */
    source_render_enables_step();
#endif
#if JAK_SKY || JAK_SHADOW || JAK_OCEAN || JAK_GENERIC || JAK_SPRITE_DISTORT || JAK_DIRECT
    source_bucket_group_step();
#endif
#if JAK_GENERIC
    SOURCE_TAIL_TIME(0,source_generic_init_step(pp,symtab));
#endif
#if JAK_TEX_UPLOAD
    SOURCE_TAIL_TIME(1,source_texture_upload_step(pp,symtab));
#endif
#if JAK_SKY
    SOURCE_TAIL_TIME(2,source_sky_step(pp,symtab));
#endif
#if JAK_TIME_OF_DAY
    SOURCE_TAIL_TIME(3,source_time_of_day_step(pp,symtab));
#endif
#if JAK_OCEAN
    SOURCE_TAIL_TIME(4,source_ocean_step(pp,symtab));
#endif
#if JAK_MERC
    SOURCE_TAIL_TIME(5,source_merc_foreground(pp,symtab));
#endif
#if JAK_GENERIC
    SOURCE_TAIL_TIME(6,source_generic_merc_step(pp,symtab));
#endif
#if JAK_SHADOW
    SOURCE_TAIL_TIME(7,source_shadow_step(pp,symtab));
#endif
#if JAK_ALL_EYES
    SOURCE_TAIL_TIME(8,source_eyes_step(pp,symtab));
#endif
#if JAK_SPRITE
    SOURCE_TAIL_TIME(9,source_sprite_step(pp,symtab));
#endif
#if !JAK_LEVEL_ACTORS
    /* Sandover gets only the same authored eye DMA submission. Never
     * run the extra Training/Beach contact or actor pass in Sandover. */
    if(source_vs_word(level)==source_lv_symbol("village1")){
#if !JAK_ALL_EYES
        source_training_eye_dma(pp,symtab);
#endif
        return GK_SYMTAB_OFF;
    }
#endif
    /* With JAK_LEVEL_ACTORS, Sandover and every level after Sentinel Beach
     * run the same tail of the game's real-main-draw-hook: touching-list
     * events, then the game's own actors-update (births, kills, budgets). */
    const bool training=source_vs_word(level)==source_lv_symbol("training");
    const uint32_t group=gk_sym_value("*level*"), gt=gk_type_offset("level-group");
    const uint32_t t=gk_type_offset("touching-list"),list=gk_sym_value("*touching-list*");
    const uint32_t actors=gk_func_value("(method actors-update level-group)");
    const uint32_t send=gk_func_value("(method send-events-for-touching-shapes touching-list)");
    const uint32_t release=gk_func_value("(method free-all-prim-nodes touching-list)");
    if(!gt||!t||!actors||!send||!release||
       !source_vs_span(group,4)||source_vs_word(group-4)!=gt||
       !source_vs_span(list,8)||source_vs_word(list-4)!=t||
       source_vs_word(gt+76)!=actors||source_vs_word(t+64)!=send||
       source_vs_word(t+72)!=release)return GK_SYMTAB_OFF;
    const unsigned length=source_vs_word(group);
    if(!length||length>3||level<group+0x60u||
       level>=group+0x60u+0xa30u*length||(level-group-0x60u)%0xa30u)return GK_SYMTAB_OFF;
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    static bool noted;
    if(!noted){
        noted=true;
        gk_logf("SOURCE Training original draw context pp=%lx actors=%lx send=%lx free=%lx",
                (unsigned long)pp,(unsigned long)actors,(unsigned long)send,(unsigned long)release);
    }
#if JAK_BG3_HUB
    /* With the Beach drawn as every later level is (its file, the game's
       actors), its births are the game's too, as at Sandover and Jungle:
       not only crates, Orbs and eco. */
    const bool beach=false;
#else
    const bool beach=source_vs_word(level)==source_lv_symbol("beach");
#endif
    if(training)guide_touch(level,list);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+send),gk_ee_base,pp,symtab,list);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+release),gk_ee_base,pp,symtab,list);
    /* The stock debug switch skips optional compaction, while retaining
     * real actor births, kills, budgets, authored visibility and touch
     * dispatch. Do not let the PS2 relocation pass move ARM pinned
     * process storage; isolate this from the permanent gameplay settings. */
    const uint32_t compact=gk_sym_value("*compact-actors*");
    if(compact&&compact!=GK_SYMTAB_OFF)gk_set_sym_value("*compact-actors*",GK_SYMTAB_OFF);
    const uint32_t scope=beach?gk_source_scope_beach_actor_births(level):0;
    const uint32_t sample=training?jak_actor_work_sample(source_training_previous_work):0;
    const uint32_t slot=sample?source_training_begin_feedback(sample):0;
#if JAK_LEVEL_ACTORS
    /* An actor whose code isn't in the build is asked for again every frame,
     * and actors-update counts it as one of the frame's births (25 at most).
     * Give those births back, or the actors behind them never come. The bank
     * moves by at most 10 a frame towards the 25 the game wants. */
    const uint32_t refused=training?0:gk_source_take_refused_births();
    const uint32_t bank=refused?gk_sym_value("*ACTOR-bank*"):0;
    if(bank&&source_vs_span(bank,12)&&source_vs_word(bank-4)==gk_type_offset("actor-bank")){
        const uint32_t births=25u+refused+10u;
        memcpy(gk_ee_base+bank+8,&births,sizeof births);
    }
#endif
    source_log_pickups();
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+actors),gk_ee_base,pp,symtab,group);
#if JAK_LEVEL_ACTORS
    gk_source_watch_step();
#endif
    if(slot)source_training_end_feedback(slot,sample);
    if(beach)(void)gk_source_scope_beach_actor_births(scope);
    if(compact&&compact!=GK_SYMTAB_OFF)gk_set_sym_value("*compact-actors*",compact);
#if !JAK_ALL_EYES
    source_training_eye_dma(pp,symtab);
#endif
    return GK_SYMTAB_OFF;
}
