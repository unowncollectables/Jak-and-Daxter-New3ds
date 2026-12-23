/* Private 64953 test. Slabs are immutable and pinned until exit, even
 * when a frame fails or a scene unloads. Never replace bundle_tex owners.
 * With JAK_BG3_BOTH other levels' textures need the VRAM (native-bg3.inc),
 * so there the slabs (3.4 MB) are given back when Geyser Rock unloads, after
 * gpu_drain, and uploaded again the same way when it is next loaded. */
#if defined(JAK_BG3_BOTH) && JAK_BG3_BOTH
/* Waits until the GPU has finished everything it was given; C3D_FrameSync
 * alone waits for one vertical blank, and a frame can take longer. Not
 * during a frame. citro3d's own (renderqueue.c), used by C3D_Fini. */
extern void C3Di_RenderQueueWaitDone(void);
static void gpu_drain(void){C3Di_RenderQueueWaitDone();}
#else
static void gpu_drain(void){}
#endif
#if JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
/* 64965: the 35 RGBA8 atlas textures other than slot 34 carry mip chains. */
enum { EX_N=69, EX_A=2213120, EX_B=1251840 };
#else
enum { EX_N=69, EX_A=1673216, EX_B=1251840 };
#endif
static struct { const void *owner; C3D_Tex view[4]; } ex_tex[EX_N];
static u8 *ex_stage,*ex_check,*ex_bank[2];
static unsigned ex_state;
static bool ex_scope;
static bool ex_phys(const void *p,u32 n,u32 lo,u32 hi)
{
    if(!p||!n||n>hi-lo)return false;
    u32 a=osConvertVirtToPhys(p);
    return !(a&127)&&a>=lo&&a<=hi-n&&osConvertVirtToPhys((const u8*)p+n-1)==a+n-1;
}
static unsigned ex_tile(unsigned x,unsigned y,unsigned w)
{
    unsigned k=(y/8*(w/8)+x/8)*64;
    for(unsigned j=0;j<3;j++)k+=(((x>>j)&1)+2*((y>>j)&1))<<(2*j);
    return 4*k;
}
static bool ex_cut(const u8 *a,u8 *b)
{
    unsigned crc=~0u;
    for(unsigned j=0;j<32768;j++){
        crc^=a[j];
        for(unsigned k=0;k<8;k++)crc=(crc>>1)^((0u-(crc&1u))&0xedb88320u);
    }
    if(~crc!=0x467ff427u)return false;
    for(unsigned j=0;j<64;j++)for(unsigned i=0;i<32;i++){
        unsigned alpha=0, weighted[3]={0};
        for(unsigned k=0;k<4;k++){
            const u8 *x=a+ex_tile(2*i+(k&1),2*j+(k>>1),64);
            alpha+=x[0];
            for(unsigned c=0;c<3;c++)weighted[c]+=x[0]*x[c+1];
        }
        u8 *y=b+ex_tile(i,j,32);
        y[0]=(((alpha+2)/4)*38+32)/64;
        for(unsigned c=0;c<3;c++)y[c+1]=alpha?(weighted[c]+alpha/2)/alpha:0;
    }
    return true;
}
static const u32 ex_sizes[]={EX_A,EX_B};
static bool ex_upload(unsigned bank)
{
    const u32 n=ex_sizes[bank],lo=0x18000000u+0x300000u*bank;
    if(!bank){
        ex_stage=linearMemAlign(EX_A,128);
        ex_check=linearMemAlign(EX_A,128);
        if(!ex_phys(ex_stage,EX_A,0x20000000,0x30000000)||
           !ex_phys(ex_check,EX_A,0x20000000,0x30000000))return false;
    }
    ex_bank[bank]=vramAllocAt(n,bank?VRAM_ALLOC_B:VRAM_ALLOC_A);
    if(!ex_phys(ex_bank[bank],n,lo,lo+0x300000u))return false;
    memset(ex_stage,0xa5,n);memset(ex_check,0x3c,n);
    u32 used=0;
    for(unsigned i=0;i<EX_N;i++){
        C3D_Tex *owner=bundle_tex+i;
        if(!owner->data||owner->fmt>GPU_RGB8||owner->maxLevel>7||
           C3D_TexGetType(owner)!=GPU_TEX_2D)return false;
        if(owner->fmt!=bank)continue;
        const bool cut=(i==34);
        u32 original=C3D_TexCalcTotalSize(owner->size,owner->maxLevel);
        if(!ex_phys(owner->data,original,0x20000000,0x30000000))return false;
        if(cut&&(owner->width!=64||owner->height!=128||original!=32768||
                 owner->fmt!=GPU_RGBA8||owner->lodParam))return false;
        const u32 sz=original+(cut?8192:0),pad=(sz+127)&~127u;
        if(pad<sz||pad>n-used)return false;
        memcpy(ex_stage+used,owner->data,original);
        if(cut&&!ex_cut(owner->data,ex_stage+used+original))return false;
        ex_tex[i].owner=owner->data;
        for(unsigned s=0;s<4;s++){
            C3D_Tex *v=&ex_tex[i].view[s];
            *v=*owner;
            v->data=ex_bank[bank]+used;
            C3D_TexSetWrap(v,(s&1)?GPU_CLAMP_TO_EDGE:GPU_REPEAT,
                             (s&2)?GPU_CLAMP_TO_EDGE:GPU_REPEAT);
            if(cut){v->maxLevel=1;C3D_TexSetFilterMipmap(v,GPU_LINEAR);}
        }
        used+=pad;
    }
    if(used!=n||GSPGPU_FlushDataCache(ex_stage,n)||GSPGPU_FlushDataCache(ex_check,n))return false;
    gk_logf("ASTRAEXP 64959 upload begin bank=%u bytes=%lu",bank,(unsigned long)n);
    return !GX_TextureCopy((u32*)ex_stage,0,(u32*)ex_bank[bank],0,n,8)&&
           !GX_TextureCopy((u32*)ex_bank[bank],0,(u32*)ex_check,0,n,8);
}
static void ex_tick(unsigned f)
{
    if(ex_state>=4||f<114||f>117)return;
    unsigned step=f-114,bank=step/2;
    const u32 n=ex_sizes[bank];
    if(step!=ex_state||!textures_loaded||tex_count_loaded<EX_N||
       !(step&1?(!GSPGPU_InvalidateDataCache(ex_check,n)&&!memcmp(ex_stage,ex_check,n)):ex_upload(bank))){
        gk_logf("ASTRAEXP 64959 VRAM not admitted phase=%u; using original atlas",step);
        ex_state=99;return;
    }
    if(++ex_state==4){
        gk_logf("ASTRAEXP 64959 VRAM active textures=69 cutout-mip=slot34 opaque-guard=on free=%lu",(unsigned long)vramSpaceFree());
        /* Both copies retired and were byte-verified after their corresponding normal acquire. */
        linearFree(ex_stage);linearFree(ex_check);ex_stage=ex_check=NULL;
        bound_tex_id=-2;
    }
}
static void ex_revoke(void)
{
#if defined(JAK_BG3_BOTH) && JAK_BG3_BOTH
    /* Scenes change between frames, so the GPU can be waited for here; not
     * once the app is closing, when it may never answer and nothing needs the
     * room. An upload that was refused or cut short gives its staging copies
     * back too. */
    if(ex_state&&!aptShouldClose()){
        gpu_drain();
        for(unsigned b=0;b<2;b++){if(ex_bank[b])vramFree(ex_bank[b]);ex_bank[b]=NULL;}
        if(ex_stage)linearFree(ex_stage);
        if(ex_check)linearFree(ex_check);
        ex_stage=ex_check=NULL;
        memset(ex_tex,0,sizeof ex_tex);
        ex_state=0;ex_scope=false;bound_tex_id=-2;
        gk_logf("ASTRAEXP 64959 VRAM given back at scene unload, vram_free=%lu",(unsigned long)vramSpaceFree());
        return;
    }
#endif
    if(ex_state){
        ex_state=99;ex_scope=false;bound_tex_id=-2;
        gk_logf("ASTRAEXP 64959 VRAM retired at scene unload; slabs pinned to exit");
    }
}
static C3D_Tex *ex_view(s32 id,u32 wrap)
{
    if(ex_state!=4||id<0||id>=EX_N||!textures_loaded||(u32)id>=tex_count_loaded||
       bundle_tex[id].data!=ex_tex[id].owner)return NULL;
    return &ex_tex[id].view[(wrap>>16)&3];
}
