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
        if(loadMercFor(c,content[i].mesh,content[i].name)&&
           loadAnimFor(c,content[i].animation,"crate-idle")&&c->frames==1&&
           c->joints==3&&c->bones==4&&!strcmp(c->clip,"crate-idle")&&
           c->vcount==content[i].vertices&&c->icount==content[i].indices&&
           c->dcount==content[i].draw_groups&&source_world_inline_textures(content[i].atlas,c))
            source_crate_slots[i]=slot;
    }
}

static void source_crates_draw(uint32_t level,const C3D_Mtx *camera)
{
    if((source_crate_slots[0]<0&&source_crate_slots[1]<0)||!source_vs_span(level,284)||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16)!=source_lv_symbol("active"))return;
    const uint32_t array=source_vs_word(level+280);
    if(!source_vs_span(array,12))return;
    const uint32_t n=source_vs_word(array);
    if(!n||n>2048u||!source_vs_span(array,12+n*64))return;
    const uint32_t entity_type=gk_type_offset("entity-actor"),crate=gk_type_offset("crate");
    const uint32_t scout=gk_type_offset("crate-buzzer"),root_type=gk_type_offset("collide-shape-moving");
    const uint32_t draw_type=gk_type_offset("draw-control"),dead=source_lv_symbol("dead");
    const uint32_t wood=source_lv_symbol("wood"),iron=source_lv_symbol("iron");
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
