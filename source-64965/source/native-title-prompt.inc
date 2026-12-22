/* Composite only the game's own title-font quads over its native 3D scene.
   Active title wait and blinking remain original GOAL commands. */
static C3D_Tex native_title_glyphs;
static vertex *native_title_quad;
static bool native_title_has_texture;
static uint32_t native_title_last_glyph_key;
static bool native_title_last_visible;
static uint8_t native_title_rgba[GS_RASTER_W*GS_TITLE_TEXT_H*4u];

static uint32_t native_title_hash(uint32_t h,const void *p,size_t size)
{
    const uint8_t *const bytes=p;
    for(size_t i=0;i<size;++i)h=(h^bytes[i])*16777619u;
    return h;
}

static unsigned native_title_morton(unsigned x,unsigned y)
{
    unsigned n=0;
    for(unsigned i=0;i<3;++i)n|=(((x>>i)&1u)<<(2u*i))|(((y>>i)&1u)<<(2u*i+1u));
    return n;
}
static bool source_title_prompt_texture(void)
{
    if(native_title_has_texture)return true;
    if(!C3D_TexInit(&native_title_glyphs,512,128,GPU_RGBA8))return false;
    C3D_TexSetFilter(&native_title_glyphs,GPU_NEAREST,GPU_NEAREST);
    C3D_TexSetWrap(&native_title_glyphs,GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
    native_title_quad=linearAlloc(6u*sizeof *native_title_quad);
    if(!native_title_quad){C3D_TexDelete(&native_title_glyphs);return false;}
    const float bottom=1.f-(GS_TITLE_TEXT_Y+GS_TITLE_TEXT_H)/120.f;
    const float top=1.f-GS_TITLE_TEXT_Y/120.f;
    const float u=(float)GS_RASTER_W/512.f;
    const float xyuv[6][4]={
        {-1,top,0,1},{1,top,u,1},{-1,bottom,0,0},
        {1,top,u,1},{1,bottom,u,0},{-1,bottom,0,0}
    };
    for(unsigned i=0;i<6u;++i){
        vertex *v=native_title_quad+i;
        v->position[0]=xyuv[i][0];v->position[1]=xyuv[i][1];v->position[2]=0.f;
        v->texcoord[0]=xyuv[i][2];v->texcoord[1]=xyuv[i][3];
        v->color[0]=v->color[1]=v->color[2]=1.f;
    }
    GSPGPU_FlushDataCache(native_title_quad,6u*sizeof *native_title_quad);
    return native_title_has_texture=true;
}

static bool source_upload_title_prompt(const gs_frame *f)
{
    if(!f||f->draws>GS_MAX_DRAWS||f->verts>GS_MAX_VERTS)return false;
    uint32_t key=native_title_hash(2166136261u,&gs_vram_gen,sizeof gs_vram_gen);
    key=native_title_hash(key,&f->frame_w,sizeof f->frame_w);
    key=native_title_hash(key,&f->frame_h,sizeof f->frame_h);
    unsigned count=0;
    for(unsigned i=0;i<f->draws;++i){
        const gs_draw *d=f->draws_buf+i;
        if(!gs_title_font_draw(d)||d->first>f->verts||d->count>f->verts-d->first)continue;
        key=native_title_hash(key,d,sizeof *d);
        key=native_title_hash(key,f->verts_buf+d->first,d->count*sizeof(gs_vert));
        count+=d->count;
    }
    if(!count)return false;
    if(native_title_has_texture&&key==native_title_last_glyph_key)
        return native_title_last_visible;
    if(!source_title_prompt_texture())return false;
    gs_raster_title_overlay(f,native_title_rgba);
    bool any=false;
    memset(native_title_glyphs.data,0,512u*128u*4u);
    uint8_t *const dst=native_title_glyphs.data;
    for(unsigned y=0;y<GS_TITLE_TEXT_H;++y)for(unsigned x=0;x<GS_RASTER_W;++x){
        const uint8_t *src=native_title_rgba+4u*(y*GS_RASTER_W+x);
        if(!src[3])continue;
        any=true;
        unsigned tile=(y>>3)*64u+(x>>3);
        uint8_t *p=dst+4u*(tile*64u+native_title_morton(x,y));
        p[0]=src[3];p[1]=src[2];p[2]=src[1];p[3]=src[0];
    }
    C3D_TexFlush(&native_title_glyphs);
    native_title_last_glyph_key=key;
    native_title_last_visible=any;
    return any;
}

static void source_draw_title_prompt(const gs_frame *f)
{
    if(!source_upload_title_prompt(f))return;
    C3D_Mtx identity,ortho;
    Mtx_Identity(&identity);
    /* The top-screen framebuffer is rotated; keep the stock GS overlay upright. */
    Mtx_OrthoTilt(&ortho,-1.f,1.f,-1.f,1.f,-1.f,1.f,false);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_projection,&ortho);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&identity);
    C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
    C3D_AlphaTest(false,GPU_ALWAYS,0);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,
        GPU_SRC_ALPHA,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_TexBind(0,&native_title_glyphs);
    C3D_TexEnv *env=C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);C3D_TexEnvSrc(env,C3D_Both,GPU_TEXTURE0,0,0);
    C3D_TexEnvFunc(env,C3D_Both,GPU_REPLACE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    C3D_BufInfo *v=C3D_GetBufInfo();
    BufInfo_Init(v);
    BufInfo_Add(v,native_title_quad,sizeof(vertex),3,0x210);
    C3D_DrawArrays(GPU_TRIANGLES,0,6);
    /* Reacquire the combiner after submitting the overlay: the accessor marks it dirty. */
    env=C3D_GetTexEnv(0);
    C3D_TexEnvSrc(env,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);
    C3D_TexEnvFunc(env,C3D_Both,GPU_MODULATE);
    bound_tex_id=-2;
    applied_state=0xFFFFFFFFu;
    source_original_rgb_active=false;
    source_lake_color_active=false;
    static bool shown;
    if(!shown){gk_logf("SOURCE original live title glyphs composited");shown=true;}
}
