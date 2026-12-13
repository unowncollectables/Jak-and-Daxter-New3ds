/* Original common GAME Power Cell model and first authored idle pose.
 * Bind only live retail Training fuel-cell processes. Never spawn a cell,
 * alter collision, or commit collection from the renderer. */
static int source_cell_char=-1;
static bool source_cell_seen;
static void source_power_cell_load(void)
{
    source_cell_char=-1;
    source_cell_seen=false;
    if(num_chars<2||num_chars>=MAX_CHARS)return;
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
       c->frames==31&&c->joints==10&&c->bones==c->joints+1&&c->vcount==899&&c->icount==2160&&c->dcount==2&&
       !strcmp(c->clip,"fuel-cell-idle")&&source_world_inline_textures("fuel-cell-lod0.j3dl",c))
    {
        source_cell_char=slot;
        gk_logf("SOURCE original Power Cell mesh and idle admitted with native palette");
    }
}
static void source_power_cell_draw(uint32_t level,const C3D_Mtx *camera)
{
    if(source_cell_char<0||!source_vs_span(level,284)||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16)!=source_lv_symbol("active"))return;
    const uint32_t list=source_vs_word(level+280);
    if(!source_vs_span(list,12))return;
    const uint32_t n=source_vs_word(list);
    const uint32_t actor=gk_type_offset("entity-actor"),cell=gk_type_offset("fuel-cell");
    const uint32_t root_type=gk_type_offset("collide-shape-moving"),draw_type=gk_type_offset("draw-control");
    const uint32_t dead=source_lv_symbol("dead");
    if(!actor||!cell||!root_type||!draw_type||!dead||!n||n>2048u||!source_vs_span(list,12+n*64))
        return;
    Char *c=chars+source_cell_char;
    float local[16];mIdent(local);
    for(uint32_t i=0;i<n;++i){
        const uint32_t link=list+12+i*64;
        if((source_vs_word(link+56)&4u)||source_vs_word(link+16)!=level)continue;
        const uint32_t ent=source_vs_word(link+8),p=source_vs_word(link+12);
        if(!source_vs_span(ent,56)||source_vs_word(ent-4)!=actor||source_vs_word(ent+20)!=link||
           source_vs_word(ent+44)!=source_vs_word(link+60)||source_vs_word(ent+52)!=cell||
           !source_vs_span(p,124)||source_vs_word(p-4)!=cell||!source_vs_word(p+36)||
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
        if(!source_cell_seen){
            source_cell_seen=true;
            gk_logf("SOURCE original Power Cell base drew live AID %lu",
                    (unsigned long)source_vs_word(link+60));
        }
    }
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
}
