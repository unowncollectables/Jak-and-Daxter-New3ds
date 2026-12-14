/* Only the title flyover has a wide enough authored camera to expose the
 * baked opening sky polygon's edges. Use the exact same roof vertices and
 * texture, centered in the title camera; the lower cap closes the horizon.
 * No terrain, logo, gameplay camera or authored timing is modified. */
#define SOURCE_TITLE_HORIZON 0x20000000u
static bool source_title_sky_active;
static vertex *source_title_sky;
static void source_title_sky_release(void)
{
    if(source_title_sky){linearFree(source_title_sky);source_title_sky=NULL;}
}
static bool source_title_sky_prepare(void)
{
    if(num_chunks!=5||!textures_loaded)return false;
    const j3d_chunk *ch=chunks;
    if(!ch->dcount||!ch->draws||!ch->verts||!ch->indices||ch->icount<12)return false;
    const j3d_draw *dr=ch->draws;
    if(dr->index_start!=0||dr->index_count!=12||
       dr->flags!=(SOURCE_TITLE_HORIZON|0x30000u)||dr->tex_id!=58||
       tex_count_loaded<=58u)return false;
    if(!source_title_sky)source_title_sky=linearAlloc(sizeof(vertex)*24u);
    if(!source_title_sky)return false;
    static const float center[3]={-145.f,37.f,205.f};
    for(unsigned i=0;i<12u;++i){
        const unsigned ix=ch->indices[i];
        if(ix>=ch->vcount)goto bad;
        vertex v=ch->verts[ix];
        for(unsigned a=0;a<3u;++a){
            v.position[a]=(v.position[a]-center[a])*5.f;
            if(!isfinite(v.position[a])||fabsf(v.position[a])>800.f)goto bad;
        }
        if(v.position[1]!=(i%3u==2u?200.f:0.f))goto bad;
        source_title_sky[i]=source_title_sky[12u+i]=v;
        if(i%3u==2u){
            vertex *bottom=&source_title_sky[12u+i];
            bottom->position[1]=-800.f;
            /* Stretch only the background underneath the authored horizon.
               The upper edge uses the roof's exact UVs and vertex colours. */
        }
    }
    GSPGPU_FlushDataCache(source_title_sky,24u*sizeof(vertex));
    return true;
bad:
    source_title_sky_release();
    return false;
}
static bool source_draw_title_sky(const C3D_Mtx *camera)
{
    if(!source_title_sky_active||!source_title_sky)return false;
    C3D_Mtx rot=*camera;
    for(unsigned i=0;i<3u;++i)rot.r[i].w=0.f;
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&rot);
    C3D_BufInfo *bi=C3D_GetBufInfo();
    BufInfo_Init(bi);BufInfo_Add(bi,source_title_sky,sizeof(vertex),3,0x210);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
    C3D_AlphaTest(false,GPU_ALWAYS,0);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ZERO,GPU_ONE,GPU_ZERO);
    C3D_TexEnv *env=C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);
    C3D_TexEnvFunc(env,C3D_Both,GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    sourceBindTrainingMaterialTexture(58,0x30000u,true);
    C3D_DrawArrays(GPU_TRIANGLES,0,24);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
    applied_state=0xFFFFFFFFu;
    source_lake_color_active=source_original_rgb_active=false;
    bound_tex_id=-2;
    return true;
}
