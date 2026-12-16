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
    static unsigned qa_frame;
    const bool sample=(++qa_frame%180u)==1u;
    float here[3]={0},closest[3]={0},anchor[3]={0},range=INFINITY,arange=INFINITY;
    uint32_t closest_aid=0,closest_state=0,closest_perm=0;
    uint32_t anchor_aid=0, anchor_link=0, anchor_ent=0, anchor_proc=0;
    uint32_t anchor_status=0, anchor_perm=0, anchor_fin=0;
    const bool have_here=sample&&source_vs_vector(source_vs_word(gk_sym_value("*target*")+108u)+12u,here);
    Char *c=chars+source_money_slot;
    float local[16];
    mIdent(local);
    for(uint32_t i=0;i<n;++i)
    {
        const uint32_t link=list+12+i*64,ent=source_vs_word(link+8),p=source_vs_word(link+12);
        if(source_vs_word(link+16)!=lev||
           !source_vs_span(ent,56)||source_vs_word(ent-4)!=actor||
           source_vs_word(ent+20)!=link||source_vs_word(ent+44)!=source_vs_word(link+60)||
           source_vs_word(ent+52)!=kind)continue;
        if(have_here){
            float q[3];
            if(source_vs_vector(link+32u,q)){
                const float x=q[0]-here[0],y=q[1]-here[1],z=q[2]-here[2],d=x*x+y*y+z*z;
                if(d<arange){
                    arange=d;memcpy(anchor,q,sizeof anchor);
                    anchor_link=link;anchor_ent=ent;anchor_proc=p;
                    anchor_aid=source_vs_word(link+60u);
                    anchor_perm=source_vs_word(link+56u);
                    anchor_status=source_vs_word(link);
                    anchor_fin=source_vs_word(link+4u);
                }
            }
        }
        if((source_vs_word(link+56)&4u)||!source_vs_span(p,124)||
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
        if(have_here){
            const float x=(trans[0]-here[0])/4096.f,y=(trans[1]-here[1])/4096.f,z=(trans[2]-here[2])/4096.f;
            const float d=x*x+y*y+z*z;
            if(d<range){
                range=d;memcpy(closest,trans,sizeof closest);
                closest_aid=source_vs_word(link+60u);closest_state=state;closest_perm=source_vs_word(link+56u);
            }
        }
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
    if(have_here&&anchor_aid){
        const uint32_t p=anchor_proc;
        const bool live=source_vs_span(p,124);
        const uint32_t owner=live?source_vs_word(p+20u):0u;
        const uint32_t root=live?source_vs_word(p+108u):0u;
        const uint32_t draw=live?source_vs_word(p+116u):0u;
        const uint32_t st=live?source_vs_word(p+52u):0u;
        const uint32_t nx=live?source_vs_word(p+56u):0u;
        const uint32_t gen=live?source_vs_word(p+36u):0u;
        extern uint32_t gk_qa_orb_holder(uint32_t aid);
        const uint32_t original_owner=gk_qa_orb_holder(anchor_aid);
        const uint32_t original_actor=source_vs_word(original_owner);
        if(original_owner)
            gk_logf("QA Orb retained aid=%lu slot=%lx ptr=%lx tag=%lx back=%lx pid=%lx link-p=%lx",
                    (unsigned long)anchor_aid,(unsigned long)original_owner,(unsigned long)original_actor,
                    (unsigned long)(original_actor>=4u?source_vs_word(original_actor-4u):0u),
                    (unsigned long)source_vs_word(original_actor+48u),
                    (unsigned long)source_vs_word(original_actor+36u),(unsigned long)p);
        gk_logf("QA Orb anchor aid=%lu d=%.2f link=%lx ent=%lx p=%lx perm=%lx link0=%lx link4=%lx tag=%lx pid=%lx owner=%lx/%lx back=%lx state=%lx next=%lx wait=%lx notice=%lx root=%lx/%lx draw=%lx/%lx/%lx",
            (unsigned long)anchor_aid,sqrtf(arange)/4096.f,(unsigned long)anchor_link,(unsigned long)anchor_ent,
            (unsigned long)p,(unsigned long)anchor_perm,(unsigned long)anchor_status,(unsigned long)anchor_fin,
            (unsigned long)(live?source_vs_word(p-4u):0u),(unsigned long)gen,
            (unsigned long)owner,(unsigned long)source_vs_word(owner),(unsigned long)(live?source_vs_word(p+48u):0u),
            (unsigned long)st,(unsigned long)nx,(unsigned long)wait,(unsigned long)notice,
            (unsigned long)root,(unsigned long)(root>=4u?source_vs_word(root-4u):0u),
            (unsigned long)draw,(unsigned long)(draw>=4u?source_vs_word(draw-4u):0u),(unsigned long)source_vs_word(draw));
    }
    if(have_here)
        gk_logf("QA stock Orb nearest aid=%lu hero=%.2f,%.2f,%.2f orb=%.2f,%.2f,%.2f d=%.2f state=%lx perm=%lx authored=%lu:%.2f,%.2f,%.2f",
            (unsigned long)closest_aid,here[0]/4096.f,here[1]/4096.f,here[2]/4096.f,
            closest[0]/4096.f,closest[1]/4096.f,closest[2]/4096.f,closest_aid?sqrtf(range):-1.f,
            (unsigned long)closest_state,(unsigned long)closest_perm,(unsigned long)anchor_aid,
            anchor[0]/4096.f,anchor[1]/4096.f,anchor[2]/4096.f);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
}
