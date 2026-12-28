/* Original Misty snapshots, selected by the native mood weights.
 * Sky geometry is the stock four-triangle roof/base after uniform scaling
 * and a rotation-only viewport; gameplay position cannot move the horizon. */
enum {MSKI_SIZE=32,MSKI_BYTES=32*32*4};
static unsigned char misty_original_sky[8][MSKI_BYTES];
static C3D_Tex misty_roof,misty_cloud_tex;
static vertex *misty_cloud_verts;
static float misty_cloud_base_uv[108][2];
static bool misty_cloud_ready,misty_cloud_first;
static uint16_t misty_cloud_previous[4];
static vertex *misty_sky_verts;
static int misty_sky_status;
static uint8_t misty_sky_last[8];
static bool misty_sky_blended;
static bool source_misty_sky_load(void)
{
    if(misty_sky_status)return misty_sky_status==1;
    misty_sky_status=-1;
    FILE *f=fopen("sdmc:/jak3ds/misty-native-opening-clouds.j3sk","rb");
    if(!f)f=fopen("sdmc:/jak3ds/misty-native-opening-sky.j3sk","rb");
    if(!f)return false;
    char m[4];uint32_t h[3];
    bool ok=fread(m,4,1,f)==1&&!memcmp(m,"MTSK",4)&&
        fread(h,4,3,f)==3&&(h[0]==1||h[0]==2)&&h[1]==8&&h[2]==32&&
        fread(misty_original_sky,sizeof misty_original_sky,1,f)==1;
    if(ok&&h[0]==2&&C3D_TexInit(&misty_cloud_tex,64,64,GPU_RGBA8))
    {
        misty_cloud_verts=linearAlloc(sizeof(vertex)*108u);
        misty_cloud_ready=misty_cloud_verts&&fread(misty_cloud_tex.data,64*64*4,1,f)==1&&
            fread(misty_cloud_verts,sizeof(vertex),108,f)==108;
        if(misty_cloud_ready)for(unsigned j=0;j<108;++j){
            vertex *v=misty_cloud_verts+j;
            for(unsigned d=0;d<3;++d)
                if(!isfinite(v->position[d])||fabsf(v->position[d])>560.f||
                   !isfinite(v->color[d])||v->color[d]<0.f||v->color[d]>.12f)
                    misty_cloud_ready=false;
            for(unsigned d=0;d<2;++d){
                if(!isfinite(v->texcoord[d])||v->texcoord[d]<-4.f||v->texcoord[d]>5.f)
                    misty_cloud_ready=false;
                misty_cloud_base_uv[j][d]=v->texcoord[d];
            }
        }
        if(misty_cloud_ready){
            C3D_TexSetWrap(&misty_cloud_tex,GPU_REPEAT,GPU_REPEAT);
            C3D_TexSetFilter(&misty_cloud_tex,GPU_LINEAR,GPU_LINEAR);
            C3D_TexFlush(&misty_cloud_tex);
        }else{
            if(misty_cloud_verts)linearFree(misty_cloud_verts);
            misty_cloud_verts=NULL;
            C3D_TexDelete(&misty_cloud_tex);
        }
    }
    fclose(f);
    if(!ok)return false;
    for(unsigned s=0;s<8;++s)for(unsigned i=0;i<MSKI_BYTES;i+=4)
        if(misty_original_sky[s][i]!=128)return false;
    misty_sky_verts=linearAlloc(sizeof(vertex)*24u);
    if(!misty_sky_verts)return false;
    if(!C3D_TexInit(&misty_roof,32,32,GPU_RGBA8)){
        linearFree(misty_sky_verts);misty_sky_verts=NULL;return false;
    }
    C3D_TexSetWrap(&misty_roof,GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
    C3D_TexSetFilter(&misty_roof,GPU_LINEAR,GPU_LINEAR);
    /* Authored y apex is exactly one quarter of the horizontal extent;
       scale to the actual 3DS far plane without changing the visible shape. */
    static const float pos[6][3]={{0,0,-800},{800,0,0},{0,0,800},{-800,0,0},
                                     {0,200,0},{0,-800,0}};
    static const float uv[6][2]={{0,0},{1,0},{1,1},{0,1},{.5f,.5f},{.5f,.5f}};
    for(unsigned h=0;h<2;++h)for(unsigned t=0;t<4;++t)
    {
        const unsigned tri[3]={t,(t+1u)&3u,4u+h};
        for(unsigned j=0;j<3;++j)
        {
            vertex *v=misty_sky_verts+h*12u+t*3u+j;
            memcpy(v->position,pos[tri[j]],sizeof v->position);
            memcpy(v->texcoord,uv[tri[j]],sizeof v->texcoord);
            v->color[0]=h?3.f/255.f:1.f;
            v->color[1]=h?18.f/255.f:1.f;
            v->color[2]=h?113.f/255.f:1.f;
        }
    }
    GSPGPU_FlushDataCache(misty_sky_verts,24u*sizeof(vertex));
    misty_sky_status=1;
    gk_logf("SOURCE original Misty sky texture set and authored roof ready");
    return true;
}
static bool source_misty_sky_weights(float w[8])
{
    const uint32_t mood=gk_sym_value("*misty-mood*"),kind=gk_type_offset("mood-context");
    /* Original compiled update-mood-sky-texture writes sky-times at +0x71c. */
    const bool valid_mood=kind&&source_vs_span(mood,0x73c)&&source_vs_word(mood-4)==kind;
    if(valid_mood)
    {
        float sum=0.f;
        bool valid=true;
        memcpy(w,gk_ee_base+mood+0x71c,8*sizeof(float));
        for(unsigned j=0;j<8;++j){
            if(!isfinite(w[j])||w[j]<0.f||w[j]>1.001f)valid=false;
            sum+=w[j];
        }
        if(valid&&sum>=.98f&&sum<=1.02f)return true;
    }
    /* If the port bypasses the original display update, evaluate the same
       immutable original interpolation table against the original clock.
       Never select a synthetic sky, time or authored key. */
    uint32_t clock=source_vs_word(gk_sym_value("*time-of-day-proc*"));
    const uint32_t t=gk_type_offset("time-of-day-proc");
    if(!t||!source_vs_span(clock,144)||source_vs_word(clock-4)!=t)return false;
    const uint32_t h=source_vs_word(clock+124),m=source_vs_word(clock+128),sec=source_vs_word(clock+132);
    if(h>=24||m>=60||sec>=60)return false;
    uint32_t tab=valid_mood?source_vs_word(mood+20):0;
    if(!source_vs_span(tab,24u*16u))tab=gk_sym_value("*default-interp-table*");
    if(!source_vs_span(tab,24u*16u))return false;
    const uint32_t row=tab+h*16u;
    const uint32_t a=source_vs_word(row),b=source_vs_word(row+4);
    float start,end;
    memcpy(&start,gk_ee_base+row+8,4);memcpy(&end,gk_ee_base+row+12,4);
    if(a>=8||b>=8||!isfinite(start)||!isfinite(end)||start<0.f||start>1.f||end<0.f||end>1.f)return false;
    const float frac=(m*60.f+sec)/3600.f;
    const float x=(1.f-frac)*start+frac*end;
    memset(w,0,8*sizeof *w);
    w[a]=1.f-x;w[b]+=x;
    static bool logged;
    if(!logged){
        logged=true;
        gk_logf("SOURCE original Misty sky uses stock mood table clock %lu:%02lu keys %lu/%lu",
                (unsigned long)h,(unsigned long)m,(unsigned long)a,(unsigned long)b);
    }
    return true;
}
static bool source_misty_sky_blend(void)
{
    float w[8];
    if(!source_misty_sky_weights(w))return false;
    uint8_t key[8];
    for(unsigned j=0;j<8;++j)key[j]=(uint8_t)lroundf(w[j]*255.f);
    if(misty_sky_blended&&!memcmp(key,misty_sky_last,sizeof key))return true;
    uint8_t *tex=misty_roof.data;
    for(unsigned i=0;i<MSKI_BYTES;i+=4)
    {
        tex[i]=255u;
        for(unsigned k=1;k<4;++k){
            unsigned rgb=0;
            for(unsigned j=0;j<8;++j)rgb+=key[j]*misty_original_sky[j][i+k];
            rgb=(rgb+127u)/255u;
            tex[i+k]=(uint8_t)(rgb>255u?255u:rgb);
        }
    }
    C3D_TexFlush(&misty_roof);
    if(!misty_sky_blended)
        gk_logf("SOURCE original Misty sky blend weights %u/%u/%u/%u/%u/%u/%u/%u",
                 key[0],key[1],key[2],key[3],key[4],key[5],key[6],key[7]);
    memcpy(misty_sky_last,key,sizeof key);
    return misty_sky_blended=true;
}
static void source_draw_misty_cloud_layers(void)
{
    if(!misty_cloud_ready)return;
    const uint32_t data=gk_sym_value("*sky-tng-data*");
    if(!source_vs_span(data,120))return;
    uint16_t scroll[4];
    memcpy(scroll,gk_ee_base+data+112,sizeof scroll);
    if(!misty_cloud_first||memcmp(scroll,misty_cloud_previous,sizeof scroll)){
        memcpy(misty_cloud_previous,scroll,sizeof scroll);
        for(unsigned k=0;k<108;++k){
            const unsigned lay=k>=54?1:0;
            for(unsigned a=0;a<2;++a)
                misty_cloud_verts[k].texcoord[a]=misty_cloud_base_uv[k][a]+scroll[lay*2+a]/65536.f;
        }
        GSPGPU_FlushDataCache(misty_cloud_verts,108*sizeof(vertex));
    }
    if(!misty_cloud_first){
        misty_cloud_first=true;
        gk_logf("SOURCE native Misty cloud layers initial offsets %u/%u/%u/%u",scroll[0],scroll[1],scroll[2],scroll[3]);
    }
    C3D_BufInfo *bi=C3D_GetBufInfo();
    BufInfo_Init(bi);BufInfo_Add(bi,misty_cloud_verts,sizeof(vertex),3,0x210);
    C3D_TexBind(0,&misty_cloud_tex);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE,GPU_ONE,GPU_ONE);
    C3D_DrawArrays(GPU_TRIANGLES,0,108);
}

static void source_draw_misty_original_sky(const struct opening_pose *pose)
{
    if(!source_misty_sky_load()||!source_misty_sky_blend())return;
    C3D_Mtx rot;
    Mtx_LookAt(&rot,FVec4_New(0.f,0.f,0.f,1.f),
               FVec4_New(pose->direction[0],pose->direction[1],pose->direction[2],1.f),
               FVec4_New(pose->up[0],pose->up[1],pose->up[2],0.f),false);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&rot);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_projection,&projection);
    C3D_BufInfo *bi=C3D_GetBufInfo();
    BufInfo_Init(bi);BufInfo_Add(bi,misty_sky_verts,sizeof(vertex),3,0x210);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
    C3D_AlphaTest(false,GPU_ALWAYS,0);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ZERO,GPU_ONE,GPU_ZERO);
    C3D_TexEnv *e=C3D_GetTexEnv(0);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    C3D_TexEnvInit(e);
    C3D_TexEnvSrc(e,C3D_Both,GPU_PRIMARY_COLOR,0,0);
    C3D_TexEnvFunc(e,C3D_Both,GPU_REPLACE);
    C3D_DrawArrays(GPU_TRIANGLES,12,12);
    C3D_TexBind(0,&misty_roof);
    /* Citro3D's accessor marks the combiner dirty for the next draw.
       An old pointer write after DrawArrays is not submitted to PICA. */
    e=C3D_GetTexEnv(0);
    C3D_TexEnvSrc(e,C3D_Both,GPU_TEXTURE0,0,0);
    C3D_DrawArrays(GPU_TRIANGLES,0,12);
    e=C3D_GetTexEnv(0);
    C3D_TexEnvSrc(e,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);
    C3D_TexEnvFunc(e,C3D_Both,GPU_MODULATE);
    source_draw_misty_cloud_layers();
    source_lake_color_active=source_original_rgb_active=false;
    bound_tex_id=-2; /* the first world draw must bind its own texture */
}
