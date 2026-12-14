/* Original MERC base material and pose. A single immutable local-space
 * skin is shared between the original live process instances; translation,
 * bob, spin and scale come from each process, never a renderer clock. */
static uint32_t source_money_level;
static int source_money_slot=-1;
static bool source_money_reported;
static void source_money_load(void)
{
    source_money_level=0;
    source_money_slot=-1;
    source_money_reported=false;
    if(num_chars<2||num_chars>=MAX_CHARS)return;
    const int slot=num_chars++;
    Char *c=chars+slot;
    memset(c,0,sizeof *c);
    c->name="money-lod0";
    c->attach=-1;
    c->rate_div=1;
    c->t_override_on=true;
    mIdent(c->invmain);
    mIdent(c->attach_off);
    if(loadMercFor(c,"sdmc:/jak3ds/money-lod0.j3dm",c->name)&&
       loadAnimFor(c,"sdmc:/jak3ds/money-lod0.j3da","money-idle")&&
       c->frames==1&&c->joints==3&&c->bones==4&&!strcmp(c->clip,"money-idle")&&
       c->vcount==134&&c->icount==224*3&&
       source_world_inline_textures("money-lod0.j3dl",c))
        source_money_slot=slot;
}
static void source_money_draw(const C3D_Mtx *camera)
{
    const uint32_t lev=source_money_level;
    if(source_money_slot<0||!source_vs_span(lev,284)||
       source_vs_word(lev)!=source_lv_symbol("training")||
       source_vs_word(lev+16)!=source_lv_symbol("active"))return;
    const uint32_t list=source_vs_word(lev+280),n=source_vs_word(list);
    const uint32_t actor=gk_type_offset("entity-actor"),kind=gk_type_offset("money");
    const uint32_t root_type=gk_type_offset("collide-shape-moving");
    const uint32_t draw_type=gk_type_offset("draw-control");
    if(!actor||!kind||!root_type||!draw_type||!n||n>2048||
       !source_vs_span(list,12+n*64))return;
    const uint32_t wait=source_vs_word(kind+104),notice=source_vs_word(kind+108);
    if(!source_vs_span(wait,32)||!source_vs_span(notice,32))return;
    Char *c=chars+source_money_slot;
    float local[16];
    mIdent(local);
    for(uint32_t i=0;i<n;++i)
    {
        const uint32_t link=list+12+i*64,ent=source_vs_word(link+8),p=source_vs_word(link+12);
        if((source_vs_word(link+56)&4u)||source_vs_word(link+16)!=lev||
           !source_vs_span(ent,56)||source_vs_word(ent-4)!=actor||
           source_vs_word(ent+20)!=link||source_vs_word(ent+44)!=source_vs_word(link+60)||
           source_vs_word(ent+52)!=kind||!source_vs_span(p,124)||
           source_vs_word(p-4)!=kind||!source_vs_word(p+36)||source_vs_word(p+48)!=ent)
            continue;
        const uint32_t state=source_vs_word(p+52),root=source_vs_word(p+108);
        const uint32_t draw=source_vs_word(p+116);
        if((state!=wait&&state!=notice)||!source_vs_span(root,60)||
           source_vs_word(root-4)!=root_type||!source_vs_span(draw,4)||
           source_vs_word(draw-4)!=draw_type||(source_vs_word(draw)&2u))
            continue;
        float trans[3],q[4],scale[3];
        if(!source_vs_vector(root+12,trans)||!source_vs_vector(root+44,scale))
            continue;
        memcpy(q,gk_ee_base+root+28,sizeof q);
        const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
        if(!(norm>.85f&&norm<1.15f)||!(scale[0]>0.f&&scale[0]<8.f)||
           !(scale[1]>0.f&&scale[1]<8.f)||!(scale[2]>0.f&&scale[2]<8.f))
            continue;
        const float maxs=fmaxf(scale[0],fmaxf(scale[1], scale[2]));
        j3d_sphere sphere={{trans[0]/4096.f,trans[1]/4096.f,trans[2]/4096.f},2.f*maxs};
        if(frustum_valid&&!sphereVisible(&sphere))continue;
        const float inv=1.f/sqrtf(norm);
        C3D_Mtx model,view;
        Mtx_FromQuat(&model,Quat_New(q[0]*inv,q[1]*inv,q[2]*inv,q[3]*inv));
        Mtx_Translate(&model,sphere.c[0],sphere.c[1],sphere.c[2],false);
        Mtx_Scale(&model,scale[0],scale[1],scale[2]);
        Mtx_Multiply(&view,camera,&model);
        cmdbufGuard();
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
        drawChar(c,source_money_slot,0.f,local);
        if(!source_money_reported)
        {
            source_money_reported=true;
            gk_logf("SOURCE original money base material drew live AID %lu",
                    (unsigned long)source_vs_word(link+60));
        }
    }
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
}
