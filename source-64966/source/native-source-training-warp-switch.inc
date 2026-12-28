/* Original Training switch, live cspace palette; no collision or quest writes. */
static int source_warp_switch_slot=-1;
static void source_warp_switch_load(void)
{
    source_warp_switch_slot=-1;
    if(num_chars<2||num_chars>=MAX_CHARS)return;
    const int slot=num_chars++;
    Char *c=chars+slot;memset(c,0,sizeof *c);
    c->name="warp-gate-switch-lod0";c->attach=-1;c->rate_div=1;
    mIdent(c->invmain);mIdent(c->attach_off);
    if(loadMercFor(c,"sdmc:/jak3ds/warp-gate-switch-lod0.j3dm",c->name)&&
       c->bones==5&&c->vcount==99u&&c->icount==180u&&c->dcount==3u&&
       source_world_inline_textures("warp-gate-switch-lod0.j3dl",c))
        source_warp_switch_slot=slot;
}
static void source_warp_switch_draw(uint32_t level,const C3D_Mtx *camera)
{
    if(source_warp_switch_slot<0||!source_vs_span(level,284u)||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16u)!=source_lv_symbol("active"))return;
    const uint32_t list=source_vs_word(level+280u);
    if(!source_vs_span(list,12u))return;
    const uint32_t n=source_vs_word(list),et=gk_type_offset("entity-actor"),
       sw=gk_type_offset("warp-gate-switch"),dt=gk_type_offset("draw-control"),
       ct=gk_type_offset("cspace-array");
    if(!et||!sw||!dt||!ct||n>2048u||!source_vs_span(list,12u+n*64u))return;
    for(uint32_t k=0;k<n;++k){
        const uint32_t l=list+12u+k*64u;
        if(source_vs_word(l+60u)!=19015u||source_vs_word(l+16u)!=level||
           (source_vs_word(l+56u)&4u))continue;
        const uint32_t e=source_vs_word(l+8u),w=source_vs_word(l+12u);
        if(!source_vs_span(e,56u)||source_vs_word(e-4u)!=et||
           source_vs_word(e+20u)!=l||source_vs_word(e+44u)!=19015u||
           source_vs_word(e+52u)!=sw||!source_vs_span(w,124u)||
           source_vs_word(w-4u)!=sw||source_vs_word(w+48u)!=e||
           !source_vs_word(w+36u))return;
        const uint32_t draw=source_vs_word(w+116u),nodes=source_vs_word(w+112u);
        if(!source_vs_span(draw,88u)||source_vs_word(draw-4u)!=dt||
           source_vs_word(draw+84u)!=w||(source_vs_word(draw)&2u)||
           !source_vs_span(nodes,12u+32u*5u)||source_vs_word(nodes-4u)!=ct||
           source_vs_word(nodes)!=5u)return;
        Char *c=chars+source_warp_switch_slot;
        /* All 99 packed vertices use only the original button joint.
         * The export adds one to JOINTS_0; native cspace index zero is root. */
        const uint32_t a=source_vs_word(nodes+12u+4u*32u+16u);
        if(!source_vs_span(a,64u))return;
        float m[4][4];memcpy(m,gk_ee_base+a,sizeof m);
        if(m[3][3]!=1.f)return;
        for(int row=0;row<4;row++)for(int col=0;col<4;col++)
            if(!isfinite(m[col][row]))return;
        const j3d_sphere bounds={{m[3][0]/4096.f,m[3][1]/4096.f,m[3][2]/4096.f},4.f};
        if(frustum_valid&&!sphereVisible(&bounds))return;
        const float authored_inverse_bind_y=-2.6333325e-7f;
        for(int row=0;row<4;row++)for(int col=0;col<4;col++)
            c->pal[4][4*row+col]=col<3?m[col][row]:
                (row==3?1.f:m[3][row]/4096.f+m[1][row]*authored_inverse_bind_y);
        for(unsigned j=0;j<4;++j)mIdent(c->pal[j]);
        float local[16];mIdent(local);
        cmdbufGuard();C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
        drawCharPalette(c,source_warp_switch_slot,0.f,local,true);
        return;
    }
}

