/* Present the original moving/tilting Training pontoons using real positions
 * and orientations from the three live rigid-body actors. The renderer does
 * not move any platform or alter its shape, contacts, riders, or buoyancy. */
static int source_pontoon_char=-1;
static unsigned source_pontoon_seen;
static void source_pontoon_load(void)
{
    source_pontoon_char=-1;
    source_pontoon_seen=0;
    if(num_chars<2||num_chars>=MAX_CHARS)return;
    const int slot=num_chars++;
    Char *c=chars+slot;
    memset(c,0,sizeof *c);
    c->name="pontoonfive-lod0";
    c->attach=-1;
    c->rate_div=1;
    c->t_override_on=true;
    mIdent(c->invmain);
    mIdent(c->attach_off);
    if(loadMercFor(c,"sdmc:/jak3ds/pontoonfive-lod0.j3dm",c->name)&&
       loadAnimFor(c,"sdmc:/jak3ds/pontoonfive-lod0.j3da","pontoonfive-idle")&&
       c->frames==1&&c->joints==3&&c->bones==4&&c->vcount==620&&c->icount==1116&&
       c->dcount==4&&!strcmp(c->clip,"pontoonfive-idle")&&
       source_world_inline_textures("pontoonfive-lod0.j3dl",c))source_pontoon_char=slot;
}
static void source_pontoon_draw(uint32_t level,const C3D_Mtx *camera)
{
    if(source_pontoon_char<0||!source_vs_span(level,284)||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16)!=source_lv_symbol("active"))return;
    const uint32_t list=source_vs_word(level+280);
    if(!source_vs_span(list,12))return;
    const uint32_t n=source_vs_word(list),actor=gk_type_offset("entity-actor");
    extern uint32_t gk_dgo_find_linked_type(const char *);
    const uint32_t type=gk_dgo_find_linked_type("tra-pontoon"),root_type=gk_type_offset("collide-shape-moving");
    const uint32_t draw_type=gk_type_offset("draw-control"),dead=source_lv_symbol("dead");
    if(!n||n>2048u||!source_vs_span(list,12+64u*n)||!type||!actor||!root_type||!draw_type||!dead)return;
    float local[16];mIdent(local);
    for(uint32_t i=0;i<n;++i){
        const uint32_t link=list+12+i*64,aid=source_vs_word(link+60);
        if(aid<20721u||aid>20723u||(source_vs_word(link+56)&4u)||source_vs_word(link+16)!=level)continue;
        const uint32_t ent=source_vs_word(link+8),p=source_vs_word(link+12);
        if(!source_vs_span(ent,56)||source_vs_word(ent-4)!=actor||
           source_vs_word(ent+20)!=link||source_vs_word(ent+44)!=aid||source_vs_word(ent+52)!=type||
           !source_vs_span(p,124)||(source_vs_word(p-4)!=type&&source_vs_word(p-4)!=gk_type_offset("rigid-body-platform"))||source_vs_word(p+48)!=ent||
           !source_vs_word(p+36)||source_vs_word(p+32)==dead)continue;
        const uint32_t root=source_vs_word(p+108),draw=source_vs_word(p+116);
        if(!source_vs_span(root,60)||source_vs_word(root-4)!=root_type||
           !source_vs_span(draw,4)||source_vs_word(draw-4)!=draw_type||(source_vs_word(draw)&2u))continue;
        float xyz[3],q[4],scale[3];
        if(!source_vs_vector(root+12,xyz)||!source_vs_vector(root+44,scale))continue;
        memcpy(q,gk_ee_base+root+28,sizeof q);
        const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
        if(!(norm>.85f&&norm<1.15f)||!(scale[0]>.015f&&scale[0]<8.f)||
           !(scale[1]>.015f&&scale[1]<8.f)||!(scale[2]>.015f&&scale[2]<8.f))continue;
        const j3d_sphere bounds={{xyz[0]/4096.f,xyz[1]/4096.f,xyz[2]/4096.f},
                                 5.5f*fmaxf(scale[0],fmaxf(scale[1],scale[2]))};
        if(frustum_valid&&!sphereVisible(&bounds))continue;
        const float inv=1.f/sqrtf(norm);
        C3D_Mtx model,view;
        Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
        Mtx_Translate(&model,bounds.c[0],bounds.c[1],bounds.c[2],false);
        Mtx_Scale(&model,scale[0],scale[1],scale[2]);
        Mtx_Multiply(&view,camera,&model);
        cmdbufGuard();
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
        drawChar(chars+source_pontoon_char,source_pontoon_char,0.f,local);
        const unsigned index=aid-20721u;
        if(!(source_pontoon_seen&(1u<<index))){
            source_pontoon_seen|=1u<<index;
            gk_logf("SOURCE original live Training pontoon AID %lu drew from native root",
                    (unsigned long)aid);
        }
    }
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
}
