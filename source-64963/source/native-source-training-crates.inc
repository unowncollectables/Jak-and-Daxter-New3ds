/* Exact shared crate-idle from the retail GAME art group. Each authored
 * crate's appearance and transforms are read from its actual live process.
 * These models never create entities, open crates, or award collectibles. */
enum { SOURCE_CRATE_WOOD, SOURCE_CRATE_IRON, SOURCE_CRATE_TYPES };
static int source_crate_slots[SOURCE_CRATE_TYPES]={-1,-1};
static bool source_crate_draw_seen[SOURCE_CRATE_TYPES];

static void source_crates_load(void)
{
    static const struct {
        const char *mesh,*animation,*atlas,*name;
        unsigned vertices,indices,draw_groups;
    } content[SOURCE_CRATE_TYPES]={
        {"sdmc:/jak3ds/crate-wood-lod0.j3dm","sdmc:/jak3ds/crate-wood-lod0.j3da",
         "crate-wood-lod0.j3dl","crate-wood-lod0",403,244*3,8},
        {"sdmc:/jak3ds/crate-iron-lod0.j3dm","sdmc:/jak3ds/crate-iron-lod0.j3da",
         "crate-iron-lod0.j3dl","crate-iron-lod0",492,278*3,6},
    };
    static const size_t expected[6]={22625u,646u,27417u,646u,112900u,36028u};
    static const u32 pinned[6]={0x22160f99u, 0xd9d0d242u, 0xa5441bdcu, 0x93e18bc7u, 0x827018dcu, 0x2f115e94u};
    /* Optional owner-local stock inputs, validated completely before use.
       Legacy packages keep the same individual-file path. */
    size_t packed_size=0;
    u8 *packet=NULL;
    FILE *file=fopen("sdmc:/jak3ds/training-crates.cpq","rb");
    if(file) {
        if(!fseek(file,0,SEEK_END)&&ftell(file)==200314L&&!fseek(file,0,SEEK_SET)) {
            packet=malloc(200314u);
            if(packet)packed_size=fread(packet,1,200314u,file);
        }
        fclose(file);
    }
    const u8 *chunk[6]={0};
    bool accepted_pack=packet&&packed_size==200314u&&!memcmp(packet,"CPQ2",4);
    for(unsigned i=0,off=52;accepted_pack&&i<6;++i){
        const size_t len=expected[i];
        if(rd32(packet+4u+8u*i)!=len||rd32(packet+8u+8u*i)!=pinned[i]||len>packed_size-off){
            accepted_pack=false;break;
        }
        // Verify the exact asset before any code trusts its existing loader formats.
        u32 crc=0xffffffffu;
        for(size_t j=0;j<len;++j){
            crc^=packet[off+j];
            for(unsigned k=0;k<8;++k)crc=(crc>>1)^((0u-(crc&1u))&0xedb88320u);
        }
        if((crc^0xffffffffu)!=pinned[i]){accepted_pack=false;break;}
        chunk[i]=packet+off;
        off+=(unsigned)len;
    }
    for(unsigned i=0;i<SOURCE_CRATE_TYPES;++i) {
        source_crate_slots[i]=-1;
        source_crate_draw_seen[i]=false;
        if(num_chars<2||num_chars>=MAX_CHARS)continue;
        const int slot=num_chars++;
        Char *c=chars+slot;
        memset(c,0,sizeof *c);
        c->name=content[i].name;
        c->attach=-1;
        c->rate_div=1;
        c->t_override_on=true;
        mIdent(c->invmain);
        mIdent(c->attach_off);
        const bool mesh=accepted_pack
            ? loadMercForBytes(c,chunk[2u*i],expected[2u*i],content[i].name)
            : loadMercFor(c,content[i].mesh,content[i].name);
        const bool anim=mesh&&(accepted_pack
            ? loadAnimForBytes(c,chunk[2u*i+1u],expected[2u*i+1u],"crate-idle")
            : loadAnimFor(c,content[i].animation,"crate-idle"));
        if(anim&&c->frames==1&&c->joints==3&&c->bones==4&&!strcmp(c->clip,"crate-idle")&&
           c->vcount==content[i].vertices&&c->icount==content[i].indices&&c->dcount==content[i].draw_groups&&
           ((accepted_pack&&crate_atlas_stream(chunk[4u+i],expected[4u+i],content[i].atlas,c))||
            source_world_inline_textures(content[i].atlas,c)))source_crate_slots[i]=slot;
    }
    free(packet);
}

/* Original Geyser Rock Scout Flies are children of their own iron crates
 * while free in the world. The renderer consumes the stock live actor, not
 * the collectible count, and never changes a pickup or save. */
enum { SOURCE_SCOUT_FIRST_AID=17627, SOURCE_SCOUT_COUNT=7 };
static int source_scout_slots[SOURCE_SCOUT_COUNT];
static unsigned source_scout_seen;
static void source_scout_load(void)
{
    for(unsigned i=0;i<SOURCE_SCOUT_COUNT;++i)source_scout_slots[i]=-1;
    source_scout_seen=0;
    if(num_chars<2||num_chars>=MAX_CHARS)return;
    for(unsigned i=0;i<SOURCE_SCOUT_COUNT&&num_chars<MAX_CHARS;++i){
        const int slot=num_chars++;
        Char *c=chars+slot;
        memset(c,0,sizeof *c);
        c->name="buzzer-lod0";
        c->attach=-1;
        c->rate_div=1;
        mIdent(c->invmain);
        mIdent(c->attach_off);
        if(!loadMercFor(c,"sdmc:/jak3ds/buzzer-lod0.j3dm",c->name)||
           !loadAnimFor(c,"sdmc:/jak3ds/buzzer-lod0.j3da","buzzer-idle")||
           c->frames!=18||c->joints!=15||c->bones!=16||c->vcount!=274||
           c->icount!=960||c->dcount!=4||strcmp(c->clip,"buzzer-idle")||
           !isfinite(c->fps)||!(c->fps>0.f))break;
        if(!i){
            if(!source_world_inline_textures("buzzer-lod0.j3dl",c))break;
        }else{
            const Char *ref=chars+source_scout_slots[0];
            for(unsigned j=0;j<c->dcount;++j)c->draws[j].tex_id=ref->draws[j].tex_id;
        }
        source_scout_slots[i]=slot;
    }
}
static uint32_t source_scout_process(uint32_t link)
{
    if(!source_vs_span(link,4))return 0;
    const uint32_t p=source_vs_word(link);
    if(!source_vs_span(p,124)||source_vs_word(p+20)!=link||
       source_vs_word(p+24)!=p||!source_vs_word(p+36))return 0;
    return p;
}
/* Linked art does not publish buzzer-idle-ja in the global symbol table.
 * Validate the exact typed animation on this owned Scout's live channel. */
static bool source_scout_idle_channel(u32 chan,u32 art_type,u32 string_type)
{
    if(!art_type||!string_type||!source_vs_span(chan,24))return false;
    const u32 anim=source_vs_word(chan+12);
    if(anim<4u||!source_vs_span(anim-4,12)||source_vs_word(anim-4)!=art_type)return false;
    const u32 name=source_vs_word(anim+4);
    if(name<4u||!source_vs_span(name-4,8)||source_vs_word(name-4)!=string_type)return false;
    const unsigned len=source_vs_word(name);
    if((len!=11&&len!=14)||!source_vs_span(name,len+5u))return false;
    const char *s=(const char*)gk_ee_base+name+4;
    return s[len]=='\0'&&(!memcmp(s,"buzzer-idle",11))&&(len==11||!memcmp(s+11,"-ja",3));
}

static void source_scout_draw_child(uint32_t crate,uint32_t aid,const C3D_Mtx *camera,
                                    uint32_t buzzer_type,uint32_t root_type,uint32_t draw_type,
                                    uint32_t joint_ctrl_type,uint32_t anim_type,uint32_t string_type,uint32_t dead)
{
    if(aid<SOURCE_SCOUT_FIRST_AID||aid>=SOURCE_SCOUT_FIRST_AID+SOURCE_SCOUT_COUNT)return;
    const unsigned index=aid-SOURCE_SCOUT_FIRST_AID;
    const int slot=source_scout_slots[index];
    if(slot<0||!buzzer_type||!joint_ctrl_type||!anim_type||!string_type)return;
    const uint32_t parent=source_vs_word(crate+20);
    if(!source_vs_span(parent,4)||source_vs_word(parent)!=crate)return;
    uint32_t link=source_vs_word(crate+16),p=0;
    for(unsigned child=0;child<12;++child){
        p=source_scout_process(link);
        if(!p||source_vs_word(p+8)!=parent)return;
        if(source_vs_word(p-4)==buzzer_type)break;
        const uint32_t next=source_vs_word(p+12);
        if(next==link)return;
        link=next;
        p=0;
    }
    if(!p||source_vs_word(p+32)==dead)return;
    const uint32_t root=source_vs_word(p+108),draw=source_vs_word(p+116);
    const uint32_t joint=source_vs_word(p+120);
    if(!source_vs_span(root,60)||source_vs_word(root-4)!=root_type||
       !source_vs_span(draw,4)||source_vs_word(draw-4)!=draw_type||(source_vs_word(draw)&2u)||
       !source_vs_span(joint,16)||source_vs_word(joint-4)!=joint_ctrl_type)return;
    /* The emitted original buzzer.animate reads joint-control.root-channel
       through joint+12. The channel contains group at +12 and frame at +16. */
    const uint32_t chan=source_vs_word(joint+12);
    if(!source_scout_idle_channel(chan,anim_type,string_type))return;
    float frame;
    memcpy(&frame,gk_ee_base+chan+16,sizeof frame);
    if(!isfinite(frame)||frame<0.f||frame>=18.f)return;
    float xyz[3],q[4],scale[3];
    if(!source_vs_vector(root+12,xyz)||!source_vs_vector(root+44,scale))return;
    memcpy(q,gk_ee_base+root+28,sizeof q);
    const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
    if(!(norm>.85f&&norm<1.15f)||!(scale[0]>.015f&&scale[0]<8.f)||
       !(scale[1]>.015f&&scale[1]<8.f)||!(scale[2]>.015f&&scale[2]<8.f))return;
    const j3d_sphere bounds={{xyz[0]/4096.f,xyz[1]/4096.f,xyz[2]/4096.f},
                             2.5f*fmaxf(scale[0],fmaxf(scale[1],scale[2]))};
    if(frustum_valid&&!sphereVisible(&bounds))return;
    const float inv=1.f/sqrtf(norm);
    C3D_Mtx model,view;
    Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
    Mtx_Translate(&model,bounds.c[0],bounds.c[1],bounds.c[2],false);
    Mtx_Scale(&model,scale[0],scale[1],scale[2]);
    Mtx_Multiply(&view,camera,&model);
    float local[16];mIdent(local);
    cmdbufGuard();
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
    drawChar(chars+slot,slot,frame/chars[slot].fps,local);
    if(!(source_scout_seen&(1u<<index))){
        source_scout_seen|=1u<<index;
        gk_logf("SOURCE original live Scout Fly model and authored idle from crate AID %lu",
                (unsigned long)aid);
    }
}

static void source_crates_draw(uint32_t level,const C3D_Mtx *camera)
{
    if((source_crate_slots[0]<0&&source_crate_slots[1]<0)||!source_vs_span(level,284)||
       (source_vs_word(level)!=source_lv_symbol("training")&&source_vs_word(level)!=source_lv_symbol("beach"))||
       source_vs_word(level+16)!=source_lv_symbol("active"))return;
    const uint32_t array=source_vs_word(level+280);
    if(!source_vs_span(array,12))return;
    const uint32_t n=source_vs_word(array);
    if(!n||n>2048u||!source_vs_span(array,12+n*64))return;
    const uint32_t entity_type=gk_type_offset("entity-actor"),crate=gk_type_offset("crate");
    const uint32_t scout=gk_type_offset("crate-buzzer"),root_type=gk_type_offset("collide-shape-moving");
    const uint32_t draw_type=gk_type_offset("draw-control"),dead=source_lv_symbol("dead");
    const uint32_t wood=source_lv_symbol("wood"),iron=source_lv_symbol("iron");
    const uint32_t buzzer=gk_type_offset("buzzer"),joint_ctrl=gk_type_offset("joint-control");
    const uint32_t anim_type=gk_type_offset("art-joint-anim"), string_type=gk_type_offset("string");
    if(!entity_type||!crate||!scout||!root_type||!draw_type||!dead||!wood||!iron)return;
    float local[16]; mIdent(local);
    for(uint32_t i=0;i<n;++i) {
        const uint32_t link=array+12+i*64;
        if((source_vs_word(link+56)&4u)||source_vs_word(link+16)!=level)continue;
        const uint32_t e=source_vs_word(link+8),p=source_vs_word(link+12);
        if(!source_vs_span(e,56)||source_vs_word(e-4)!=entity_type||
           source_vs_word(e+20)!=link||source_vs_word(e+44)!=source_vs_word(link+60)||
           source_vs_word(e+52)!=crate||!source_vs_span(p,224)||
           !source_vs_word(p+36)||source_vs_word(p+32)==dead||source_vs_word(p+48)!=e)continue;
        const uint32_t type=source_vs_word(p-4);
        if(type!=crate&&type!=scout)continue;
        if(type==scout&&source_vs_word(level)==source_lv_symbol("training"))source_scout_draw_child(p,source_vs_word(link+60),camera,buzzer,
                                              root_type,draw_type,joint_ctrl,anim_type,string_type,dead);
        const uint32_t look=source_vs_word(p+220);
        const int kind=look==wood?SOURCE_CRATE_WOOD:look==iron?SOURCE_CRATE_IRON:-1;
        if(kind<0||source_crate_slots[kind]<0)continue;
        const uint32_t root=source_vs_word(p+108),draw=source_vs_word(p+116);
        if(!source_vs_span(root,60)||source_vs_word(root-4)!=root_type||
           !source_vs_span(draw,4)||source_vs_word(draw-4)!=draw_type||
           (source_vs_word(draw)&2u))continue;
        float xyz[3],q[4],scale[3];
        if(!source_vs_vector(root+12,xyz)||!source_vs_vector(root+44,scale))continue;
        memcpy(q,gk_ee_base+root+28,sizeof q);
        const float nq=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
        if(!(nq>.85f&&nq<1.15f)||!(scale[0]>.015f&&scale[0]<8.f)||
           !(scale[1]>.015f&&scale[1]<8.f)||!(scale[2]>.015f&&scale[2]<8.f))continue;
        const j3d_sphere view_bounds={{xyz[0]/4096.f,xyz[1]/4096.f+scale[1],xyz[2]/4096.f},
                                     2.65f*fmaxf(scale[0],fmaxf(scale[1],scale[2]))};
        if(frustum_valid&&!sphereVisible(&view_bounds))continue;
        const float inv=1.f/sqrtf(nq);
        C3D_Mtx model,view;
        Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
        Mtx_Translate(&model,xyz[0]/4096.f,xyz[1]/4096.f,xyz[2]/4096.f,false);
        Mtx_Scale(&model,scale[0],scale[1],scale[2]);
        Mtx_Multiply(&view,camera,&model);
        cmdbufGuard();
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
        const int slot=source_crate_slots[kind];
        drawChar(chars+slot,slot,0.f,local);
        if(!source_crate_draw_seen[kind]){
            source_crate_draw_seen[kind]=true;
            gk_logf("SOURCE original %s crate drew live AID %lu",
                kind==SOURCE_CRATE_WOOD?"wood":"iron",(unsigned long)source_vs_word(link+60));
        }
    }
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
}
