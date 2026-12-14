/* The original Geyser Rock lift wears the original unlit / lit art groups.
 * Both exported rigs have the same one-frame, identity idle pose. Draw from
 * the native collision joint, not a new scripted motion or location. */
static int source_eco_lift_models[2]={-1,-1};
static unsigned source_eco_lift_drawn_bits;
static void source_eco_lift_load(void)
{
    static const char *const names[2]={"plat-eco-lod0","plat-eco-lit-lod0"};
    source_eco_lift_drawn_bits=0;
    for(unsigned j=0;j<2u;++j){
        source_eco_lift_models[j]=-1;
        if(num_chars<2||num_chars>=MAX_CHARS)continue;
        const int slot=num_chars++;
        Char *c=chars+slot;
        memset(c,0,sizeof *c);
        c->name=names[j];c->attach=-1;c->rate_div=1;
        c->native_world_palette=true;
        mIdent(c->invmain);mIdent(c->attach_off);
        char path[96];snprintf(path,sizeof path,"sdmc:/jak3ds/%s.j3dm",names[j]);
        if(!loadMercFor(c,path,c->name)||c->vcount!=262u||c->icount!=456u||
           c->dcount!=5u||c->bones<1||c->bones>4)continue;
        for(int k=0;k<c->bones;++k)mIdent(c->pal[k]);
        snprintf(path,sizeof path,"%s.j3dl",names[j]);
        if(source_world_inline_textures(path,c))source_eco_lift_models[j]=slot;
    }
}
static void source_eco_lift_draw(uint32_t level,const C3D_Mtx *camera)
{
    if((source_eco_lift_models[0]<0&&source_eco_lift_models[1]<0)||
       !source_vs_span(level,284)||source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16u)!=source_lv_symbol("active"))return;
    const uint32_t list=source_vs_word(level+280u);
    if(!source_vs_span(list,12u))return;
    const uint32_t n=source_vs_word(list),et=gk_type_offset("entity-actor"),
       plat=gk_type_offset("plat-eco"), moving=gk_type_offset("collide-shape-moving"),
       drawtype=gk_type_offset("draw-control"), dead=source_lv_symbol("dead"),
       activepath=source_lv_symbol("plat-path-active");
    if(n>2048u||!source_vs_span(list,12u+n*64u)||!et||!plat||!moving||!drawtype||!dead||!activepath)return;
    for(uint32_t k=0;k<n;++k){
        const uint32_t link=list+12u+k*64u;
        if(source_vs_word(link+60u)!=17717u||source_vs_word(link+16u)!=level||
           (source_vs_word(link+56u)&4u))continue;
        const uint32_t ent=source_vs_word(link+8u),who=source_vs_word(link+12u);
        if(!source_vs_span(ent,56u)||source_vs_word(ent-4u)!=et||source_vs_word(ent+20u)!=link||
           source_vs_word(ent+44u)!=17717u||source_vs_word(ent+52u)!=plat||
           !source_vs_span(who,124u)||source_vs_word(who-4u)!=plat||source_vs_word(who+48u)!=ent||
           !source_vs_word(who+36u)||source_vs_word(who+32u)==dead)return;
        const uint32_t root=source_vs_word(who+108u),nodes=source_vs_word(who+112u),
                       draw=source_vs_word(who+116u),state=source_vs_word(who+52u);
        if(!source_vs_span(root,60u)||source_vs_word(root-4u)!=moving||
           !source_vs_span(draw,4u)||source_vs_word(draw-4u)!=drawtype||(source_vs_word(draw)&2u)||
           !source_vs_span(nodes,32u)||source_vs_word(nodes)!=4u||!source_vs_span(state,8u))return;
        const uint32_t addr=source_vs_word(nodes+28u);
        if(!source_vs_span(addr,64u))return;
        float m[4][4];memcpy(m,gk_ee_base+addr,sizeof m);
        if(m[3][3]!=1.f)return;
        for(int n=0;n<4;++n)for(int i=0;i<4;++i)if(!isfinite(m[n][i]))return;
        const j3d_sphere bounds={{m[3][0]/4096.f,m[3][1]/4096.f,m[3][2]/4096.f},4.5f};
        if(frustum_valid&&!sphereVisible(&bounds))return;
        const unsigned lit=(source_vs_word(state)==activepath);
        const int slot=source_eco_lift_models[lit];
        if(slot<0)return;
        C3D_Mtx model,view;
        for(int row=0;row<4;++row)
            model.r[row]=FVec4_New(m[0][row],m[1][row],m[2][row],row==3?m[3][3]:bounds.c[row]);
        Mtx_Multiply(&view,camera,&model);
        float local[16];mIdent(local);
        cmdbufGuard();C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&view);
        drawChar(chars+slot,slot,0.f,local);
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
        if(!(source_eco_lift_drawn_bits&(1u<<lit))){
            source_eco_lift_drawn_bits|=1u<<lit;
            gk_logf("SOURCE original Geyser Rock lift rig drew at published collision root lit=%u",lit);
        }
        return;
    }
}
