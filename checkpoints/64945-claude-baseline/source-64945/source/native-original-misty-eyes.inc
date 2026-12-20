/* One 30 Hz two-eye sequence per actual original cast segment. Texture
 * pixels come from the original MERC shaders and original BSP remap. */
typedef struct {
    unsigned first,count,tile_count,left,right;
    uint16_t frame_to_tile[500],last[2];
    uint8_t *tiles;
    int material[2],gpu[2];
    bool known,ready;
} SourceMistEye;
static SourceMistEye source_misty_eyes[5];
static void source_opening_eyes_clear(void)
{
    for(unsigned i=0;i<5;++i)free(source_misty_eyes[i].tiles);
    memset(source_misty_eyes,0,sizeof source_misty_eyes);
}
static void source_opening_eyes_actor(unsigned i,unsigned part,const struct SourceOpenCast *a,unsigned first_tex)
{
    if(part>=5||i>=5)return;
    static const struct {const char *name;unsigned a,b;} eye_material[]={
        {"eichar",11,12},{"sidekick",2,3},{"sidekick-human",11,12},
        {"evilbro",13,12},{"evilsis",0,1},{"sage",24,25},{"assistant",19,20}};
    SourceMistEye *e=source_misty_eyes+i;
    for(unsigned n=0;n<sizeof eye_material/sizeof eye_material[0];++n){
        if(strcmp(a->master,eye_material[n].name))continue;
        e->left=eye_material[n].a;e->right=eye_material[n].b;
        e->material[0]=(int)(first_tex+e->left);
        e->material[1]=(int)(first_tex+e->right);
        e->known=true;
        break;
    }
}
static bool source_opening_eyes_segment(unsigned i,unsigned part,unsigned segment,
                                        const char *name,unsigned base,unsigned span)
{
    SourceMistEye *e=source_misty_eyes+i;
    static const char *const token[]={"b","c","d1","d2","e"};
    if(!e->known||part>=sizeof token/sizeof token[0])return false;
    free(e->tiles);e->tiles=NULL;
    char path[100];
    snprintf(path,sizeof path,"sdmc:/jak3ds/%s-live-%s-%u.j3ey",name,token[part],segment);
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    char magic[4];
    uint32_t h[5];uint16_t sides[2];
    bool good=fread(magic,4,1,f)==1&&!memcmp(magic,"J3EY",4)&&
        fread(h,sizeof h,1,f)==1&&h[0]==2&&h[1]==base&&h[2]==span&&
        span>0&&span<=250&&h[3]>0&&h[3]<=512&&h[4]==4096&&
        fread(sides,sizeof sides,1,f)==1&&sides[0]==e->left&&sides[1]==e->right&&
        fread(e->frame_to_tile,sizeof e->frame_to_tile[0],span*2u,f)==span*2u;
    if(good)for(unsigned j=0;j<span*2u;++j)if(e->frame_to_tile[j]>=h[3]){good=false;break;}
    if(good){
        e->tiles=malloc(h[3]*4096u);
        good=e->tiles&&fread(e->tiles,4096,h[3],f)==h[3]&&fgetc(f)==EOF&&!ferror(f);
    }
    fclose(f);
    if(!good){free(e->tiles);e->tiles=NULL;return false;}
    e->first=base;e->count=span;e->tile_count=h[3];e->last[0]=e->last[1]=0xffffu;
    return true;
}

/* Same verified tile format, sourced from a single contiguous scene pack. */
static bool source_opening_eyes_memory(unsigned i,unsigned base,unsigned span,
                                       const uint8_t *data,size_t bytes)
{
    SourceMistEye *e=source_misty_eyes+i;
    if(!e->known||!data||bytes<28u||memcmp(data,"J3EY",4))return false;
    uint32_t h[5];uint16_t sides[2];
    memcpy(h,data+4,sizeof h);memcpy(sides,data+24,sizeof sides);
    if(h[0]!=2||h[1]!=base||h[2]!=span||!span||span>250||!h[3]||h[3]>512||
       h[4]!=4096||sides[0]!=e->left||sides[1]!=e->right||
       bytes!=28u+span*4u+h[3]*4096u)return false;
    uint16_t map[500];
    memcpy(map,data+28,span*4u);
    for(unsigned j=0;j<span*2u;++j)if(map[j]>=h[3])return false;
    uint8_t *tiles=malloc(h[3]*4096u);
    if(!tiles)return false;
    memcpy(tiles,data+28u+span*4u,h[3]*4096u);
    free(e->tiles);e->tiles=tiles;
    memcpy(e->frame_to_tile,map,span*4u);
    e->first=base;e->count=span;e->tile_count=h[3];e->last[0]=e->last[1]=0xffffu;
    return true;
}
/* Caller has acquired the C3D frame with C3D_FRAME_SYNCDRAW. */
static bool source_opening_eyes_frame(unsigned i,Char *ch,unsigned artist)
{
    SourceMistEye *e=source_misty_eyes+i;
    if(!e->tiles||artist<e->first||artist-e->first>=e->count)return false;
    if(!e->ready){
        if(tex_count_loaded>MAX_TEXTURES-2u)return false;
        bool has[2]={false,false};
        for(unsigned k=0;k<ch->dcount;++k)
            for(unsigned j=0;j<2;++j)has[j]|=ch->draws[k].tex_id==e->material[j];
        if(!has[0]||!has[1])return false;
        unsigned n=tex_count_loaded;
        if(!C3D_TexInit(&bundle_tex[n],32,32,GPU_RGBA8))return false;
        if(!C3D_TexInit(&bundle_tex[n+1],32,32,GPU_RGBA8)){
            C3D_TexDelete(&bundle_tex[n]);return false;
        }
        for(unsigned j=0;j<2;++j){
            e->gpu[j]=(int)(n+j);
            C3D_TexSetWrap(&bundle_tex[n+j],GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
            C3D_TexSetFilter(&bundle_tex[n+j],GPU_LINEAR,GPU_LINEAR);
            tex_has_mips[n+j]=false;
        }
        tex_count_loaded+=2;
        for(unsigned k=0;k<ch->dcount;++k)
            for(unsigned j=0;j<2;++j)
                if(ch->draws[k].tex_id==e->material[j])ch->draws[k].tex_id=e->gpu[j];
        e->ready=true;
    }
    for(unsigned j=0;j<2;++j){
        const unsigned t=e->frame_to_tile[(artist-e->first)*2u+j];
        if(t==e->last[j])continue;
        C3D_Tex *tex=&bundle_tex[e->gpu[j]];
        memcpy(tex->data,e->tiles+t*4096u,4096);
        C3D_TexFlush(tex);
        e->last[j]=(uint16_t)t;
    }
    return true;
}
