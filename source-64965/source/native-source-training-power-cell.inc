/* Original common GAME Power Cell model and first authored idle pose.
 * Bind only live retail Training fuel-cell processes. Never spawn a cell,
 * alter collision, or commit collection from the renderer. */
static int source_cell_char=-1;
static bool source_cell_seen;
static int source_cell_victory_char=-1;
static AnimClip source_cell_victory_pose;
static uint16_t source_cell_victory_reject;
static unsigned source_cell_victory_key=16u;
static uint32_t source_movie_power_entity;
static unsigned source_movie_power_frame;
static void source_power_cell_load_mode(bool bare_scene)
{
    clipFree(&source_cell_victory_pose);
    source_cell_victory_key=16u;
    source_cell_victory_reject=0;
    source_cell_victory_char=-1;
    source_cell_victory_slot_reserved=false;
    source_cell_char=-1;
    source_cell_seen=false;
    if(num_chars<0||(!bare_scene&&num_chars<2)||num_chars>=MAX_CHARS)return;
    const int slot=num_chars++;
    Char *c=chars+slot;
    memset(c,0,sizeof *c);
    c->name="fuel-cell-lod0";
    c->attach=-1;
    c->rate_div=1;
    c->t_override_on=true;
    mIdent(c->invmain);
    mIdent(c->attach_off);
    if(loadMercFor(c,"sdmc:/jak3ds/fuel-cell-lod0.j3dm",c->name)&&
       loadAnimFor(c,"sdmc:/jak3ds/fuel-cell-lod0.j3da","fuel-cell-idle")&&
       // The source has 10 joints and 10 mesh bones; loadAnimFor
       // reserves the extra identity slot in the actual palette.
       c->frames==31&&c->joints==10&&c->bones==c->joints+1&&c->vcount==899&&c->icount==2160&&c->dcount==2&&
       !strcmp(c->clip,"fuel-cell-idle")&&source_world_inline_textures("fuel-cell-lod0.j3dl",c))
        source_cell_char=slot;
    /* The CPU-skinned position buffer is consumed asynchronously. Use
       a dedicated prop buffer so later idle Cell draws in this same
       frame cannot overwrite the held pose. Reuse the original atlas. */
    if(!bare_scene&&source_cell_char>=0&&num_chars<MAX_CHARS){
        const int extra=num_chars++;
        source_cell_victory_slot_reserved=true;
        Char *v=chars+extra;
        memset(v,0,sizeof *v);
        v->name=c->name;
        v->attach=-1;
        v->rate_div=1;
        v->t_override_on=true;
        mIdent(v->invmain);mIdent(v->attach_off);
        if(loadMercFor(v,"sdmc:/jak3ds/fuel-cell-lod0.j3dm",c->name)&&
           v->vcount==c->vcount&&v->dcount==c->dcount&&v->pos!=c->pos){
            for(unsigned i=0;i<v->dcount;++i)v->draws[i].tex_id=c->draws[i].tex_id;
            source_cell_victory_char=extra;
        }
    }
    if(bare_scene)gk_logf("SOURCE original D2 Beach cell assets valid=%u frames=%d joints=%d palette=%d",
                         source_cell_char>=0,c->frames,c->joints,c->bones);
}
static void source_power_cell_load(void){source_power_cell_load_mode(false);}

/* The stock name API only sees active BSP actor tables. While a movie
 * level is coming through its authored display transition, the exact
 * entity can already be present in the typed level link array. Resolve
 * the original res-lump 'name tag there, never an index or nearest actor. */
static uint32_t source_power_cell_named_beach(uint32_t actor,uint32_t cell,uint32_t strtype)
{
    const uint32_t group=gk_sym_value("*level*"), n=source_vs_word(group);
    const uint32_t lt=gk_type_offset("level"),beach=source_lv_symbol("beach"),name=source_lv_symbol("name");
    static const char key[]="fuel-cell-42";
    if(!lt||!beach||!name||!n||n>3||!source_vs_span(group,4))return 0;
    uint32_t match=0;
    for(uint32_t j=0;j<n;++j){
        const uint32_t lv=group+0x60u+0xa30u*j;
        if(!source_vs_span(lv,284u)||source_vs_word(lv-4u)!=lt||source_vs_word(lv)!=beach)continue;
        const uint32_t list=source_vs_word(lv+280u),count=source_vs_word(list);
        if(!count||count>2048u||!source_vs_span(list,12u+64u*count))continue;
        for(uint32_t k=0;k<count;++k){
            const uint32_t link=list+12u+64u*k,ent=source_vs_word(link+8u);
            if(source_vs_word(link+16u)!=lv||!source_vs_span(ent,76u)||source_vs_word(ent-4u)!=actor||
               source_vs_word(ent+20u)!=link||source_vs_word(ent+44u)!=source_vs_word(link+60u)||
               source_vs_word(ent+52u)!=cell)continue;
            const uint32_t len=source_vs_word(ent),cap=source_vs_word(ent+4u);
            const uint32_t data=source_vs_word(ent+8u),size=source_vs_word(ent+16u),tags=source_vs_word(ent+24u);
            if(!len||len>cap||cap>64u||size>65536u||!source_vs_span(data,size)||
               !source_vs_span(tags,16u*len))continue;
            for(uint32_t t=0;t<len;++t){
                const uint32_t tag=tags+16u*t,packed=source_vs_word(tag+12u),offset=packed&0xffffu;
                if(source_vs_word(tag)!=name||(packed>>16)!=1u||offset>size||size-offset<4u)continue;
                const uint32_t ref=source_vs_word(data+offset);
                if(!source_vs_span(ref,GK_STR_CHARS+sizeof key)||source_vs_word(ref-4u)!=strtype||
                   source_vs_word(ref+GK_STR_LEN)<sizeof(key)-1u||
                   memcmp(gk_ee_base+ref+GK_STR_CHARS,key,sizeof key))continue;
                if(match&&match!=ent)return 0;
                match=ent;
            }
        }
    }
    return match;
}

static uint32_t source_power_cell_movie_entity(void)
{
    static uint32_t name;
    const uint32_t lookup=gk_sym_value("entity-by-name"),kind=gk_type_offset("string");
    const uint32_t actor=gk_type_offset("entity-actor"),cell=gk_type_offset("fuel-cell");
    if(source_cell_char<0||!lookup||!kind||!actor||!cell)return 0;
    if(!source_vs_span(name,20u)||source_vs_word(name-4u)!=kind){
        static const char key[]="fuel-cell-42";
        const uint32_t n=(uint32_t)(sizeof(key)-1u);
        const uint32_t raw=gk_kmalloc_common(32u);
        if(!source_vs_span(raw,32u))return 0;
        name=raw+4u;
        memcpy(gk_ee_base+raw,&kind,4u);
        memcpy(gk_ee_base+name+GK_STR_LEN,&n,4u);
        memcpy(gk_ee_base+name+GK_STR_CHARS,key,sizeof(key));
    }
    uint32_t candidate=gk_call1(gk_ee_base+lookup,gk_ee_base,0,GK_SYMTAB_OFF,name);
    if(!source_vs_span(candidate,76u)||source_vs_word(candidate-4u)!=actor||
       source_vs_word(candidate+52u)!=cell)candidate=source_power_cell_named_beach(actor,cell,kind);
    if(!candidate){
        static bool reported_missing;
        if(!reported_missing){reported_missing=true;gk_logf("SOURCE original D2 Beach cell lookup unresolved");}
        return 0;
    }
    const uint32_t link=source_vs_word(candidate+20u),level=source_vs_word(link+16u);
    if(!source_vs_span(link,64u)||source_vs_word(link+8u)!=candidate||
       !source_vs_span(level,284u)||source_vs_word(level)!=source_lv_symbol("beach"))return 0;
    return candidate;
}

/* A movie level can be absent from the interactive entity list even
 * though its source DGO is on the SD. The exact owner-built USA Rev1
 * archive contains the named actor, resource tag, and placement. Read
 * just those bounded records; no packaged duplicate or hard-coded pose. */
static int source_cell_file_result;
static float source_cell_file_xyz[3],source_cell_file_quat[4];
static bool source_cell_file_block(FILE *f,long offset,void *out,size_t len,uint32_t expected)
{
    if(fseek(f,offset,SEEK_SET)||fread(out,1,len,f)!=len)return false;
    uint32_t h=2166136261u;
    const uint8_t *b=out;
    for(size_t i=0;i<len;++i)h=(h^b[i])*16777619u;
    return h==expected;
}
static void source_power_cell_prime_file_pose(void)
{
    if(source_cell_file_result)return;
    source_cell_file_result=-1;
    FILE *f=fopen("sdmc:/jak3ds/BEA.DGO","rb");
    if(!f)return;
    uint8_t hdr[80],actor[80],tag[16],ref[4],name[24];
    const bool ok=!fseek(f,0,SEEK_END)&&ftell(f)==10502432L&&
        source_cell_file_block(f,4123392L,hdr,sizeof hdr,0xea4f33a0u)&&
        source_cell_file_block(f,10300656L,actor,sizeof actor,0x89ea6f5bu)&&
        source_cell_file_block(f,10300736L,tag,sizeof tag,0x8b481f41u)&&
        source_cell_file_block(f,10300992L,ref,sizeof ref,0x465b872cu)&&
        source_cell_file_block(f,10437424L,name,sizeof name,0x0aa112bdu);
    fclose(f);
    if(!ok||rd32(actor+48u)!=14516u||memcmp(name+8u,"fuel-cell-42",13u))return;
    memcpy(source_cell_file_xyz,actor+32u,sizeof source_cell_file_xyz);
    memcpy(source_cell_file_quat,actor+64u,sizeof source_cell_file_quat);
    for(unsigned i=0;i<3;++i)if(!isfinite(source_cell_file_xyz[i]))return;
    source_cell_file_result=1;
    gk_logf("SOURCE original Beach movie actor placement read from verified owner DGO");
}

/* Apply the same authored transform used by process-drawable-from-entity!
 * if a native actor does not reach the renderer during the movie cut.
 * It is a film-only draw at the stock alive window, never an entity spawn,
 * a collision proxy, or a fabricated pickup. */
static void source_power_cell_film_draw(uint32_t ent,const C3D_Mtx *camera)
{
    if(!source_movie_power_only||source_movie_power_frame<1246u||source_movie_power_frame>=1369u||
       source_cell_char<0)return;
    float xyz[3],q[4],local[16];
    uint32_t aid=14516u;
    if(ent){
        if(!source_vs_span(ent,76u))return;
        const uint32_t link=source_vs_word(ent+20u);
        if(!source_vs_span(link,64u)||source_vs_word(link+8u)!=ent||
           !source_vs_vector(link+32u,xyz))return;
        memcpy(q,gk_ee_base+ent+60u,sizeof q);
        aid=source_vs_word(ent+44u);
    }else{
        if(source_cell_file_result!=1)return;
        memcpy(xyz,source_cell_file_xyz,sizeof xyz);
        memcpy(q,source_cell_file_quat,sizeof q);
    }
    const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
    if(!(norm>.85f&&norm<1.15f))return;
    const float inv=1.f/sqrtf(norm);
    C3D_Mtx model,view;
    Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
    Mtx_Translate(&model,xyz[0]/4096.f,xyz[1]/4096.f,xyz[2]/4096.f,false);
    Mtx_Multiply(&view,camera,&model);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
    Char *c=chars+source_cell_char;
    const float phase=c->fps>0.f?fmodf((source_movie_power_frame-1245u)/30.f,c->frames/c->fps):0.f;
    c->t_override=phase;
    mIdent(local);
    drawChar(c,source_cell_char,0.f,local);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
    if(!source_cell_seen){
        source_cell_seen=true;
        gk_logf("SOURCE original Power Cell D2 Beach drew authored AID %lu source=%s",
                (unsigned long)aid,ent?"live-BSP-placement":"owned-BEA.DGO");
    }
}

/* Original task 95's reward is a live child of the final Scout Fly,
 * not a second BSP row. It inherits the crate's authored entity. Do
 * not create a process here or replace native collection bookkeeping. */
static uint32_t source_power_cell_find_owned_child(uint32_t parent,uint32_t ent,
                                                  uint32_t type,uint32_t dead)
{
    const uint32_t holder=source_vs_word(parent+20u);
    if(source_scout_process(holder)!=parent)return 0;
    uint32_t slot=source_vs_word(parent+16u);
    uint32_t match=0;
    for(unsigned i=0;slot&&i<12u;++i){
        const uint32_t child=source_scout_process(slot);
        if(!child||source_vs_word(child+8u)!=holder)return match;
        if(source_vs_word(child-4u)==type&&source_vs_word(child+48u)==ent&&
           source_vs_word(child+32u)!=dead){
            if(match)return 0;
            match=child;
        }
        const uint32_t next=source_vs_word(child+12u);
        if(next==slot)break;
        slot=next;
    }
    return match;
}

static uint32_t source_power_cell_find_scout_reward(uint32_t link,uint32_t ent,
                                                   uint32_t cell,uint32_t dead)
{
    const uint32_t aid=source_vs_word(ent+44u);
    if(aid<SOURCE_SCOUT_FIRST_AID||aid>=SOURCE_SCOUT_FIRST_AID+SOURCE_SCOUT_COUNT)return 0;
    const uint32_t crate_type=gk_type_offset("crate"),scout_type=gk_type_offset("crate-buzzer");
    const uint32_t buzzer_type=gk_type_offset("buzzer");
    const uint32_t crate=source_vs_word(link+12u);
    if(!crate_type||!scout_type||!buzzer_type||source_vs_word(ent+52u)!=crate_type||
       !source_vs_span(crate,124u)||source_vs_word(crate-4u)!=scout_type||
       source_vs_word(crate+48u)!=ent||source_vs_word(crate+32u)==dead)return 0;
    const uint32_t fly=source_power_cell_find_owned_child(crate,ent,buzzer_type,dead);
    if(!fly)return 0;
    const uint32_t reward=source_power_cell_find_owned_child(fly,ent,cell,dead);
    if(!source_vs_span(reward,144u))return 0;
    const uint32_t fact=source_vs_word(reward+140u);
    /* In fuel-cell-init-by-other the stock initializer copies type 6
     * and the authored task as a float to the reward's own FACT. */
    if(!source_vs_span(fact,12u)||source_vs_word(fact+4u)!=6u||
       source_vs_word(fact+8u)!=UINT32_C(0x42be0000))return 0;
    return reward;
}

/* The original fuel-cell pickup marks its entity dead before the
 * still-live actor animates this prop. Draw only the exact owner of
 * target-clone-anim, not all dead Cell links or any preloaded cue. */
typedef struct {
    uint32_t bytes,fnv;
    unsigned base,step,count;
} SourceCellVictoryAsset;
static const SourceCellVictoryAsset source_cell_victory_asset[16]={
    {25259u,0xdd4ec1ccu,0u,2u,51u},
    {21259u,0xca1e369fu,100u,2u,51u},
    {27151u,0xe1f9aec3u,0u,2u,55u},
    {22831u,0x13815187u,108u,2u,55u},
    {52639u,0x5d728fabu,0u,1u,109u},
    {43999u,0xaa7e6b8au,108u,1u,109u},
    {48863u,0x64476892u,0u,1u,101u},
    {40863u,0xcf68accfu,100u,1u,101u},
    {40407u,0x41597912u,0u,1u,86u},
    {30871u,0x43271c2fu,85u,1u,86u},
    {50895u,0xbccf3f4au,0u,1u,109u},
    {43999u,0x1d916d58u,108u,1u,109u},
    {52639u,0x1f0db83bu,0u,1u,109u},
    {43999u,0x26d6e196u,108u,1u,109u},
    {50911u,0x10345cfdu,0u,1u,109u},
    {42271u,0x56ec0807u,108u,1u,109u}
};
static uint32_t source_power_cell_victory_owner(uint32_t level)
{
    const uint32_t actor=gk_sym_value("*target*"),state=gk_sym_value("target-clone-anim");
    if(!state||!source_hero_channel_typed(state,32u,"state")||
       !source_hero_channel_typed(actor,476u,"target")||source_vs_word(actor+52u)!=state||
       source_vs_word(actor+472u)!=level)return 0;
    const uint32_t control=source_vs_word(actor+108u);
    if(!source_hero_channel_typed(control,2180u,"control-info")||
       source_vs_word(control+136u)!=actor)return 0;
    /* This is target-clone-anim.enter's process->handle field. On the
       current ARM build the high PID word is zero-filled. In that case
       require the original current state, live reciprocal handle,
       typed Fuel Cell pickup and its actual streaming art below. */
    const uint32_t slot=source_vs_word(control+2172u),pid=source_vs_word(control+2176u);
    const uint32_t p=source_scout_process(slot);
    if(!source_hero_channel_typed(p,144u,"fuel-cell")||
       (pid&&pid!=source_vs_word(p+36u))||
       source_vs_word(p+32u)==source_lv_symbol("dead"))return 0;
    const uint32_t typ=gk_type_offset("fuel-cell");
    const unsigned method=23u;
    const uint32_t pickup=source_vs_word(typ+(uint32_t)offsetof(gk_type_obj,methods)+4u*method);
    if(!source_hero_channel_typed(pickup,32u,"state")||
       source_vs_word(p+52u)!=pickup)return 0;
    const uint32_t ent=source_vs_word(p+48u),link=source_vs_word(ent+20u);
    if(!source_hero_channel_typed(ent,56u,"entity-actor")||!source_vs_span(link,64u)||
       source_vs_word(link+8u)!=ent||source_vs_word(link+16u)!=level||
       source_vs_word(ent+44u)!=source_vs_word(link+60u))return 0;
    return p;
}

static bool source_power_cell_victory_pose(Char *c,unsigned k,const char *name)
{
    if(source_cell_victory_key==k&&source_cell_victory_pose.tq)return true;
    if(source_cell_victory_reject&(1u<<k))return false;
    const SourceCellVictoryAsset *proof=&source_cell_victory_asset[k];
    char path[55];
    snprintf(path,sizeof path,"sdmc:/jak3ds/fuel-cell-victory-%u-%u.j3da",k/2u+1u,k&1u);
    size_t len=0;
    uint8_t *data=readAnimBytes(path,&len);
    bool ok=data&&len==proof->bytes;
    if(ok){
        uint32_t h=2166136261u;
        for(size_t i=0;i<len;++i)h=(h^data[i])*16777619u;
        ok=h==proof->fnv;
    }
    if(ok){
        AnimClip keep={0},tmp={0};
        clipSnapshot(c,&keep);
        c->anim_loaded=false;
        ok=loadAnimForBytes(c,data,len,name)&&c->anim_loaded&&c->tq&&
            !strcmp(c->clip,name)&&c->frames==(int)proof->count&&c->fps>0.f;
        clipSnapshot(c,&tmp);
        clipCommit(c,&keep);
        if(ok){
            clipFree(&source_cell_victory_pose);
            source_cell_victory_pose=tmp;
            source_cell_victory_key=k;
        }else clipFree(&tmp);
    }
    free(data);
    if(!ok)source_cell_victory_reject|=(uint16_t)(1u<<k);
    return ok;
}

static uint32_t source_power_cell_victory_draw(uint32_t level,const C3D_Mtx *camera)
{
    const uint32_t p=source_power_cell_victory_owner(level);
    if(!p||source_cell_victory_char<0)return 0;
    const uint32_t root=source_vs_word(p+108u),draw=source_vs_word(p+116u);
    if(!source_hero_channel_typed(root,60u,"collide-shape-moving")||
       !source_hero_channel_typed(draw,4u,"draw-control")||
       (source_vs_word(draw)&(2u|32u)))return 0; /* original hidden/skip-bones */
    static const char stem[]="fuel-cell-fuel-cell-victory";
    char name[64];float phase=0.f;
    if(!source_hero_channel(p,name,&phase)||strncmp(name,stem,sizeof stem-1u))return 0;
    const char *suffix=name+sizeof stem-1u;
    const unsigned v=!*suffix?1u:(suffix[0]=='-'&&suffix[1]>='2'&&suffix[1]<='8'&&!suffix[2]
        ?(unsigned)(suffix[1]-'0'):0u);
    if(!v)return 0;
    const uint32_t joint=source_vs_word(p+120u),chan=source_vs_word(joint+12u),art=source_vs_word(chan+12u);
    if(!source_hero_channel_typed(art,48u,"art-joint-anim"))return 0;
    float base,step;memcpy(&base,gk_ee_base+art+20u,4u);memcpy(&step,gk_ee_base+art+24u,4u);
    const unsigned count=source_vs_word(source_vs_word(art+40u));
    unsigned k=16u;
    for(unsigned i=2u*(v-1u);i<2u*v;++i){
        const SourceCellVictoryAsset *a=&source_cell_victory_asset[i];
        if(base==(float)a->base&&step==(float)a->step&&count==a->count&&
           phase<(float)count+1.f){k=i;break;}
    }
    if(k==16u)return 0;
    float xyz[3],q[4],scale[3];
    if(!source_vs_vector(root+12u,xyz)||!source_vs_vector(root+44u,scale))return 0;
    memcpy(q,gk_ee_base+root+28u,sizeof q);
    const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
    if(!(norm>.85f&&norm<1.15f)||!(scale[0]>.015f&&scale[0]<8.f)||
       !(scale[1]>.015f&&scale[1]<8.f)||!(scale[2]>.015f&&scale[2]<8.f))return 0;

    Char *c=chars+source_cell_victory_char;
    if(!source_power_cell_victory_pose(c,k,name))return 0;
    C3D_Mtx model,view;
    const float inv=1.f/sqrtf(norm);
    Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
    Mtx_Translate(&model,xyz[0]/4096.f,xyz[1]/4096.f,xyz[2]/4096.f,false);
    Mtx_Scale(&model,scale[0],scale[1],scale[2]);
    Mtx_Multiply(&view,camera,&model);
    float local[16];mIdent(local);
    AnimClip idle={0};
    const float old_t=c->t_override;
    const bool old_mtx=c->apply_mtx;
    clipSnapshot(c,&idle);
    clipCommit(c,&source_cell_victory_pose);
    c->apply_mtx=true;
    c->t_override=fminf(phase,c->frames-.001f)/c->fps;
    c->skinned_once=false;
    cmdbufGuard();
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
    drawChar(c,source_cell_victory_char,0.f,local);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
    clipSnapshot(c,&source_cell_victory_pose);
    clipCommit(c,&idle);
    c->apply_mtx=old_mtx;
    c->t_override=old_t;
    c->skinned_once=false;
    return p;
}

static void source_power_cell_draw(uint32_t level,const C3D_Mtx *camera)
{
    const uint32_t only=source_movie_power_entity;
    if(source_movie_power_only&&!only){source_power_cell_film_draw(0,camera);return;}
    if(only)level=source_vs_word(source_vs_word(only+20u)+16u);
    if(source_cell_char<0||!source_vs_span(level,284)||
       source_vs_word(level)!=source_lv_symbol(only?"beach":"training")||
       source_vs_word(level+16)!=source_lv_symbol("active")){
        if(only)source_power_cell_film_draw(only,camera);
        return;
    }
    const uint32_t list=source_vs_word(level+280);
    if(!source_vs_span(list,12))return;
    const uint32_t n=source_vs_word(list);
    const uint32_t actor=gk_type_offset("entity-actor"),cell=gk_type_offset("fuel-cell");
    const uint32_t root_type=gk_type_offset("collide-shape-moving"),draw_type=gk_type_offset("draw-control");
    const uint32_t dead=source_lv_symbol("dead");
    if(!actor||!cell||!root_type||!draw_type||!dead||!n||n>2048u||!source_vs_span(list,12+n*64))
        return;
    const uint32_t ceremony=only?0:source_power_cell_victory_draw(level,camera);
    Char *c=chars+source_cell_char;
    float local[16];mIdent(local);
    bool drew=false;
    for(uint32_t i=0;i<n;++i){
        const uint32_t link=list+12+i*64;
        if(source_vs_word(link+16)!=level)continue;
        const uint32_t ent=source_vs_word(link+8);
        if(only&&ent!=only)continue;
        if(!source_vs_span(ent,56)||source_vs_word(ent-4)!=actor||source_vs_word(ent+20)!=link||
           source_vs_word(ent+44)!=source_vs_word(link+60))continue;
        const bool reward=source_vs_word(ent+52)!=cell;
        if(reward?only!=0u:(source_vs_word(link+56)&4u)!=0u)continue;
        const uint32_t p=reward?source_power_cell_find_scout_reward(link,ent,cell,dead):
                                source_vs_word(link+12);
        if((ceremony&&p==ceremony)||!source_vs_span(p,124)||source_vs_word(p-4)!=cell||!source_vs_word(p+36)||
           source_vs_word(p+32)==dead||source_vs_word(p+48)!=ent)continue;
        const uint32_t root=source_vs_word(p+108),draw=source_vs_word(p+116);
        if(!source_vs_span(root,60)||source_vs_word(root-4)!=root_type||
           !source_vs_span(draw,4)||source_vs_word(draw-4)!=draw_type||(source_vs_word(draw)&2u))
            continue;
        float xyz[3],q[4],scale[3];
        if(!source_vs_vector(root+12,xyz)||!source_vs_vector(root+44,scale))continue;
        memcpy(q,gk_ee_base+root+28,sizeof q);
        const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
        if(!(norm>.85f&&norm<1.15f)||!(scale[0]>.015f&&scale[0]<8.f)||
           !(scale[1]>.015f&&scale[1]<8.f)||!(scale[2]>.015f&&scale[2]<8.f))continue;
        const j3d_sphere bounds={{xyz[0]/4096.f,xyz[1]/4096.f,xyz[2]/4096.f},
                                 2.5f*fmaxf(scale[0],fmaxf(scale[1],scale[2]))};
        if(frustum_valid&&!sphereVisible(&bounds))continue;
        const float inv=1.f/sqrtf(norm);
        C3D_Mtx model,view;
        Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
        Mtx_Translate(&model,bounds.c[0],bounds.c[1],bounds.c[2],false);
        Mtx_Scale(&model,scale[0],scale[1],scale[2]);
        Mtx_Multiply(&view,camera,&model);
        cmdbufGuard();
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
        drawChar(c,source_cell_char,0.f,local);
        drew=true;
        if(!source_cell_seen&&!reward){
            source_cell_seen=true;
            gk_logf("SOURCE original Power Cell %s drew live AID %lu",
                    only?"D2 Beach":"base",(unsigned long)source_vs_word(link+60));
        }
    }
    if(only&&!drew)source_power_cell_film_draw(only,camera);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
}

/* Recover only an empty native Training Cell joint from the original idle clip. */
uint32_t gk_source_cell_joint_matrix(uint32_t prim,uint32_t stock)
{
    if(source_cell_char<0||!source_vs_span(stock,64u)||
       !source_hero_channel_typed(prim,72u,"collide-shape-prim-sphere")||gk_ee_base[prim+8u]!=3u||
       source_vs_word(prim+28u)!=0x40u||source_vs_word(prim+60u)!=0x10u)return 0;
    for(unsigned i=0;i<16u;++i)if(source_vs_word(stock+4u*i)&0x7fffffffu)return 0;
    if((source_vs_word(prim+44u)|source_vs_word(prim+48u)|source_vs_word(prim+52u))&0x7fffffffu||
       source_vs_word(prim+56u)!=0x4599999au)return 0;
    const uint32_t shape=source_vs_word(prim),owner=source_vs_word(shape+136u);
    if(!source_hero_channel_typed(shape,160u,"collide-shape-moving")||
       source_vs_word(shape+156u)!=prim||
       !source_hero_channel_typed(owner,124u,"fuel-cell")||source_vs_word(owner+108u)!=shape)return 0;
    const uint32_t ent=source_vs_word(owner+48u),link=source_vs_word(ent+20u),level=source_vs_word(link+16u);
    if(!source_hero_channel_typed(ent,56u,"entity-actor")||
       !source_vs_span(link,64u)||source_vs_word(link+8u)!=ent||
       source_vs_word(ent+44u)!=source_vs_word(link+60u)||
       !source_hero_channel_typed(level,284u,"level")||
       source_vs_word(level)!=source_lv_symbol("training")||source_vs_word(level+16u)!=source_lv_symbol("active"))return 0;
    const bool placed=source_vs_word(ent+44u)==18827u&&source_vs_word(link+12u)==owner;
    if(!placed){
        const uint32_t cell=gk_type_offset("fuel-cell"),dead=source_lv_symbol("dead");
        if(!cell||!dead||source_power_cell_find_scout_reward(link,ent,cell,dead)!=owner)return 0;
    }
    const uint32_t nodes=source_vs_word(owner+112u);
    if(!source_hero_channel_typed(nodes,128u,"cspace-array")||source_vs_word(nodes)<=3u||
       source_vs_word(nodes+4u)<=3u||source_vs_word(nodes+28u+3u*32u)!=stock)return 0;
    char clip[64]=""; float phase=0.f;
    const bool have=source_hero_channel(owner,clip,&phase);
    if(!have||strcmp(clip,"fuel-cell-idle"))return 0;
    const Char *ch=chars+source_cell_char;
    if(strcmp(ch->clip,clip)||ch->joints!=10||ch->frames!=31||ch->K!=8||!ch->tq||
       ch->parent[2]!=2||ch->parent[3]!=3||!ch->fm_have_fixed[0]||!ch->fm_have_fixed[1]||
       ch->fm_frame[0]||ch->fm_frame[1]||phase>=32.f)return 0;
    for(unsigned i=0;i<16u;++i)
        if(ch->fm_fixed[1][i]!=(i%5u==0u?1.f:0.f))return 0;
    phase=fminf(phase,30.999f);
    const unsigned a=(unsigned)phase,b=(a+1u)%31u;
    const float f=phase-a;
    float accum[16];mIdent(accum);
    for(unsigned k=0;k<2u;++k){
        const float *A=ch->tq+((size_t)a*8u+k)*10u,*B=ch->tq+((size_t)b*8u+k)*10u;
        const float sign=(A[3]*B[3]+A[4]*B[4]+A[5]*B[5]+A[6]*B[6])<0.f?-1.f:1.f;
        float v[10],L[16],next[16];
        for(unsigned i=0;i<10u;++i)v[i]=A[i]*(1.f-f)+(i>=3u&&i<7u?sign*B[i]:B[i])*f;
        const float norm=sqrtf(v[3]*v[3]+v[4]*v[4]+v[5]*v[5]+v[6]*v[6]);
        if(!(norm>.000001f)||!isfinite(norm))return 0;
        for(unsigned i=3u;i<7u;++i)v[i]/=norm;
        tqLocal(L,v);mMul(next,accum,L);memcpy(accum,next,sizeof accum);
    }
    float root[10],W[16];
    memcpy(root,gk_ee_base+shape+12u,12u);memcpy(root+3,gk_ee_base+shape+28u,16u);
    memcpy(root+7,gk_ee_base+shape+44u,12u);
    const float norm=sqrtf(root[3]*root[3]+root[4]*root[4]+root[5]*root[5]+root[6]*root[6]);
    if(!(norm>.85f&&norm<1.15f))return 0;
    for(unsigned i=3u;i<7u;++i)root[i]/=norm;
    for(unsigned i=0;i<3u;++i)if(!isfinite(root[i])||fabsf(root[i])>1.e8f||
        !(root[7u+i]>.015f&&root[7u+i]<8.f))return 0;
    if(root[0]==0.f&&root[1]==0.f&&root[2]==0.f)return 0;
    tqLocal(W,root);
    const float x=accum[3]*4096.f,y=accum[7]*4096.f,z=accum[11]*4096.f;
    if(!isfinite(x)||!isfinite(y)||!isfinite(z)||x*x+y*y+z*z>4096.f*4096.f)return 0;
    static float mat[16] __attribute__((aligned(16)));
    mat[0]=mat[5]=mat[10]=mat[15]=1.f;
    for(unsigned i=0;i<3u;++i)mat[12u+i]=W[4u*i]*x+W[4u*i+1u]*y+W[4u*i+2u]*z+W[4u*i+3u];
    return (uint32_t)((uintptr_t)mat-(uintptr_t)gk_ee_base);
}
