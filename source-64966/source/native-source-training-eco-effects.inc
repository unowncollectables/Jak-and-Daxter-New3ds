/* Scoped visual adapter for original Geyser Rock Blue/Green Eco launchers.
 * Stock pickup actor, collision, source position, mode and clock remain owned
 * by GOAL. Depth-tested subset of retail visual effect, not a port of the
 * complete VU1 sprite launcher. collectables-part.gc: group42 (3/5/7-9),
 * group58 (203/204), group59 (210/211/212), collect groups43/60/61 (11/216).
 * Pickup flashes use real native tracker ownership and phase. GAME.CGO art.
 * No new game actors, marker models, keys, saves, or reward behavior. */
enum { ECO_FX_NTEX=6, ECO_FX_STYLES=11, ECO_FX_QUADS=48, ECO_FX_OWNERS=12 };
enum { ECO_ART_PUFF, ECO_ART_HOTDOT, ECO_ART_STARFLASH,
       ECO_ART_LIGHTNING, ECO_ART_LIGHTNING2, ECO_ART_LIGHTNING3 };
static struct {
    bool tried,ready;
    C3D_Tex art[ECO_FX_NTEX];
    vertex *v;
} source_eco_fx;

static void source_eco_world_load(void)
{
    if(source_eco_fx.tried)return;
    source_eco_fx.tried=true;
    FILE *f=fopen("sdmc:/jak3ds/original-eco-pickups.j3fx","rb");
    if(!f)return;
    const unsigned widths[ECO_FX_NTEX]={64,32,64,64,64,64}, heights[ECO_FX_NTEX]={64,32,64,16,16,16};
    uint32_t header[2+2u*ECO_FX_NTEX];
    bool ok=fread(header,sizeof header,1,f)==1&&header[0]==0x5846334au&&header[1]==3u;
    unsigned n=0;
    for(unsigned i=0;ok&&i<ECO_FX_NTEX;++i){
        C3D_Tex *tex=&source_eco_fx.art[i];
        const unsigned w=widths[i],h=heights[i],size=w*h*4u;
        if(header[2+2u*i]!=w||header[3+2u*i]!=h||!C3D_TexInit(tex,w,h,GPU_RGBA8)){ok=false;break;}
        ++n;
        if(fread(tex->data,1,size,f)!=size){ok=false;break;}
        C3D_TexSetFilter(tex,GPU_LINEAR,GPU_LINEAR);
        C3D_TexSetWrap(tex,GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
        C3D_TexFlush(tex);
    }
    ok=ok&&fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(ok){
        source_eco_fx.v=(vertex*)linearAlloc(2u*ECO_FX_STYLES*ECO_FX_QUADS*6u*sizeof(vertex));
        ok=source_eco_fx.v!=NULL;
    }
    if(!ok){while(n)C3D_TexDelete(&source_eco_fx.art[--n]);return;}
    source_eco_fx.ready=true;
}

typedef struct {
    uint32_t type[3], group[3], collect_group[3], fact, move, sphere, dead, pickup, hidden;
    uint32_t tracker, control, trsqv;
} SourceEcoFxKinds;

static int source_eco_fx_kind(uint32_t p,const SourceEcoFxKinds *k,float at[3],bool *pickup)
{
    if(!source_vs_span(p,316u)||!source_vs_word(p+36u)||
       source_vs_word(p+32u)==k->dead||
       source_vs_word(p+24u)!=p||
       source_vs_word(source_vs_word(p+20u))!=p)return -1;
    const uint32_t type=source_vs_word(p-4u);
    unsigned i=0;
    while(i<3&&k->type[i]!=type)++i;
    if(i==3||!k->group[i]||source_vs_word(p+312u)!=k->group[i])return -1;
    /* After native pickup/kill or while fading the original idle group is
       no longer visible. Never render a synthetic prop from level coords. */
    const uint32_t now=source_vs_word(source_vs_word(p+72u));
    const uint32_t next=source_vs_word(source_vs_word(p+52u));
    *pickup=now==k->pickup||next==k->pickup;
    if(!*pickup&&(now==k->hidden||next==k->hidden||
       (source_vs_word(p+160u)&1u)))return -1;
    const uint32_t fact=source_vs_word(p+140u);
    static const uint32_t kind[3]={3u,4u,1u};
    if(!source_vs_span(fact,28u)||source_vs_word(fact-4u)!=k->fact||
       source_vs_word(fact)!=p||source_vs_word(fact+4u)!=kind[i])return -1;
    const uint32_t root=source_vs_word(p+108u),prim=source_vs_word(root+156u);
    if(!source_vs_span(root,160u)||source_vs_word(root-4u)!=k->move||
       !source_vs_span(prim,72u)||source_vs_word(prim-4u)!=k->sphere||
       source_vs_word(prim)!=root||!source_vs_vector(prim+12u,at))return -1;
    for(unsigned j=0;j<3;++j){at[j]/=4096.f;if(fabsf(at[j])>100000.f)return -1;}
    return i;
}

/* Original launcher init/fade parameters. Fixed-budget visuals reproduce
 * key sprite layers; do not interpret the native launch stream or claim its
 * exact random sequence, tracker transitions, or lightning subeffects. */
typedef struct {
    unsigned tex,count;
    float scale,scale_jitter,radius,radius_jitter;
    float r,g,b,dr,dg,db,alpha,decay;
    bool additive;
} SourceEcoFxStyle;
static const SourceEcoFxStyle source_eco_fx_style[ECO_FX_STYLES]={
    {ECO_ART_PUFF,6,2.f,1.f,.30f,.15f, 0,32,128,32,96,128,32,.21333334f,false},
    {ECO_ART_PUFF,6,2.f,1.f,.30f,.25f,32,128,0,92,128,0,24,.16f,false},
    {ECO_ART_PUFF,4,.6f,.4f,.20f,.10f,32,128,0,92,128,0,24,.16f,true},
    {ECO_ART_STARFLASH,1,.8f,.4f,.20f,.10f,96,96,192,0,0,0,48,.16f,true},
    {ECO_ART_HOTDOT,1,.3f,.2f,.30f,0.f,64,255,0,64,0,0,64,.42666668f,true},
    {ECO_ART_HOTDOT,1,.2f,.05f,.08f,0.f,128,255,0,0,0,0,127,.8466667f,true},
    {ECO_ART_LIGHTNING,1,.2f,1.f,0,0,64,64,128,0,0,0,128,1.6f,true},
    {ECO_ART_LIGHTNING2,1,.2f,1.f,0,0,64,64,128,0,0,0,128,1.6f,true},
    {ECO_ART_LIGHTNING3,1,.2f,1.f,0,0,64,64,128,0,0,0,128,1.6f,true},
    {ECO_ART_STARFLASH,1,4.f,0,0,0,96,96,192,0,0,0,64,3.2f,true},
    {ECO_ART_STARFLASH,1,4.f,0,0,0,32,128,0,92,128,0,64,3.2f,true},
};

static float source_eco_fx_rand(uint32_t x)
{
    x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;
    return (float)(x&0xffffu)/65535.f;
}

static void source_eco_fx_quad(vertex *buffer,unsigned counts[ECO_FX_STYLES],unsigned idx,
                               const float at[3],float w,float h,float angle,
                               float r,float g,float b,const C3D_Mtx *camera)
{
    if(counts[idx]>=ECO_FX_QUADS)return;
    static const float uv[6][2]={{0,1},{1,1},{0,0},{1,1},{1,0},{0,0}};
    const C3D_FVec right=camera->r[0],up=camera->r[1];
    vertex *v=buffer+(idx*ECO_FX_QUADS+counts[idx]++)*6u;
    const float c=cosf(angle),q=sinf(angle);
    for(unsigned j=0;j<6;++j){
        const float x=(uv[j][0]-.5f)*w,y=(uv[j][1]-.5f)*h;
        const float sx=x*c-y*q, sy=x*q+y*c;
        v[j]=(vertex){{at[0]+sx*right.x+sy*up.x,at[1]+sx*right.y+sy*up.y,
                       at[2]+sx*right.z+sy*up.z},{uv[j][0],uv[j][1]},{r,g,b}};
    }
}

static void source_eco_fx_emit(vertex *buffer,unsigned counts[ECO_FX_STYLES],
                               unsigned kind,uint32_t seed,uint32_t ticks,
                               const float p[3],const C3D_Mtx *camera)
{
    for(unsigned layer=0;layer<2u;++layer){
        const unsigned idx=kind+3u*layer;
        const SourceEcoFxStyle *s=&source_eco_fx_style[idx];
        for(unsigned k=0;k<s->count&&counts[idx]<ECO_FX_QUADS;++k){
            const uint32_t id=seed*29u+37u*k+391u*idx;
            const uint32_t phased=ticks+17u*k+(id&127u),cycle=phased/150u;
            const float life=(float)(phased%150u);
            const uint32_t rnd=id+157u*cycle;
            const float ang=6.2831853f*source_eco_fx_rand(rnd);
            const float rot=6.2831853f*source_eco_fx_rand(rnd+3u)+(life/150.f)*.5f;
            const float dist=s->radius+s->radius_jitter*source_eco_fx_rand(rnd+5u);
            const float scale=s->scale+s->scale_jitter*source_eco_fx_rand(rnd+7u);
            const float f=source_eco_fx_rand(rnd+11u);
            const float center[3]={p[0]+dist*cosf(ang),p[1],p[2]+dist*sinf(ang)};
            const float decay=fmaxf(0.f,1.f-life*s->decay/s->alpha);
            const float gain=s->additive?decay:1.f;
            const float r=fminf(1.f,(s->r+f*s->dr)*gain/128.f);
            const float g=fminf(1.f,(s->g+f*s->dg)*gain/128.f);
            const float b=fminf(1.f,(s->b+f*s->db)*gain/128.f);
            source_eco_fx_quad(buffer,counts,idx,center,scale,scale,rot,r,g,b,camera);
        }
    }
    if(kind==0u){
        const uint32_t phase=ticks+(seed&255u),life=phase%90u,id=seed*131u+phase/90u;
        const float rate=source_eco_fx_rand(id),h=source_eco_fx_rand(id+11u);
        if(rate>.40f&&life<75u){
            const unsigned i=6u+(id%3u);
            const float a=6.2831853f*source_eco_fx_rand(id+5u);
            const float gain=fmaxf(0.f,1.f-(float)life*1.6f/128.f);
            source_eco_fx_quad(buffer,counts,i,p,.2f+rate,.15f+.1f*h,a,.5f*gain,.5f*gain,gain,camera);
        }
    }
}

/* Tracker is created by the real eco-collectable pickup code only. Draw
   the original launcher 11/216 leading flash at its live tracked center.
   Later child launches are not synthesized. */
static bool source_eco_fx_collect(vertex *buffer,unsigned counts[ECO_FX_STYLES],uint32_t owner,
                                 unsigned kind,const SourceEcoFxKinds *k,uint32_t now,
                                 const C3D_Mtx *camera)
{
    const uint32_t parent=source_vs_word(owner+20u);
    uint32_t link=source_vs_word(owner+16u);
    for(unsigned i=0;i<8u;++i){
        const uint32_t t=source_scout_process(link);
        if(!t||source_vs_word(t+8u)!=parent)return false;
        if(source_vs_span(t,156u)&&source_vs_word(t-4u)==k->tracker&&source_vs_word(t+32u)!=k->dead){
            const uint32_t control=source_vs_word(t+112u);
            if(source_vs_span(control,20u)&&source_vs_word(control-4u)==k->control&&
               source_vs_word(control+12u)==k->collect_group[kind]&&source_vs_word(control+16u)==t){
                const uint32_t life=now-source_vs_word(t+148u);
                if(source_vs_word(t+132u)!=150u||life>=15u)return false;
                const uint32_t root=source_vs_word(t+108u);
                float at[3];
                if(!source_vs_span(root,28u)||source_vs_word(root-4u)!=k->trsqv||
                   !source_vs_vector(root+12u,at))return false;
                for(unsigned j=0;j<3;++j){at[j]/=4096.f;if(fabsf(at[j])>100000.f)return false;}
                const j3d_sphere bounds={{at[0],at[1],at[2]},3.f};
                if(frustum_valid&&!sphereVisible(&bounds))return false;
                const unsigned idx=kind?10u:9u;
                const SourceEcoFxStyle *s=&source_eco_fx_style[idx];
                const uint32_t id=source_vs_word(t+36u);
                const float a=6.2831853f*source_eco_fx_rand(id),f=source_eco_fx_rand(id+1u);
                const float gain=fmaxf(0.f,1.f-life*s->decay/s->alpha);
                source_eco_fx_quad(buffer,counts,idx,at,s->scale,s->scale,a,
                    fminf(1.f,(s->r+f*s->dr)/128.f)*gain,fminf(1.f,(s->g+f*s->dg)/128.f)*gain,
                    fminf(1.f,(s->b+f*s->db)/128.f)*gain,camera);
                return true;
            }
        }
        const uint32_t next=source_vs_word(t+12u);
        if(next==link)return false;
        link=next;
    }
    return false;
}

static void source_eco_fx_consider(vertex *buffer,unsigned counts[ECO_FX_STYLES],
                                   uint32_t seen[ECO_FX_OWNERS],unsigned *owners,
                                   const SourceEcoFxKinds *k,uint32_t p,uint32_t ticks,
                                   uint32_t now,const C3D_Mtx *camera)
{
    if(*owners>=ECO_FX_OWNERS)return;
    for(unsigned i=0;i<*owners;++i)if(seen[i]==p)return;
    float at[3];
    bool pickup=false;
    const int kind=source_eco_fx_kind(p,k,at,&pickup);
    if(kind<0)return;
    const float x=at[0]-walk_eye[0],y=at[1]-walk_eye[1],z=at[2]-walk_eye[2];
    if(!isfinite(x)||!isfinite(y)||!isfinite(z)||x*x+y*y+z*z>3600.f)return;
    if(pickup){
        if(k->tracker&&k->control&&k->trsqv&&k->collect_group[kind]&&
           source_eco_fx_collect(buffer,counts,p,(unsigned)kind,k,now,camera))
            seen[(*owners)++]=p;
        return;
    }
    const j3d_sphere bounds={{at[0],at[1],at[2]},kind==2?1.2f:2.25f};
    if(!frustum_valid||sphereVisible(&bounds)){
        seen[(*owners)++]=p;
        source_eco_fx_emit(buffer,counts,(unsigned)kind,source_vs_word(p+36u),ticks,at,camera);
    }
}

static void source_eco_world_draw(uint32_t level,const C3D_Mtx *camera)
{
    const uint32_t info=gk_sym_value("*game-info*"),display=gk_sym_value("*display*");
    if(!source_eco_fx.ready||source_movie_power_only||!source_vs_span(level,284u)||
       source_vs_word(info)!=source_lv_symbol("play")||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16u)!=source_lv_symbol("active")||
       !source_vs_span(display,792u))return;
    const uint32_t table=gk_sym_value("*part-group-id-table*");
    if(!source_vs_span(table,260u))return;
    const uint32_t group_type=gk_type_offset("sparticle-launch-group"),entity_type=gk_type_offset("entity-actor");
    const SourceEcoFxKinds k={
        {gk_type_offset("eco-blue"),gk_type_offset("health"),gk_type_offset("eco-pill")},
        {source_vs_word(table+180u),source_vs_word(table+244u),source_vs_word(table+236u)},
        {source_vs_word(table+184u),source_vs_word(table+256u),source_vs_word(table+240u)},
        gk_type_offset("fact-info"),gk_type_offset("collide-shape-moving"),gk_type_offset("collide-shape-prim-sphere"),
        source_lv_symbol("dead"),source_lv_symbol("pickup"),source_lv_symbol("hidden"),
        gk_type_offset("part-tracker"),gk_type_offset("sparticle-launch-control"),gk_type_offset("trsqv")
    };
    if(!entity_type||!group_type||!k.fact||!k.move||!k.sphere||!k.dead||!k.pickup||!k.hidden)return;
    for(unsigned j=0;j<3u;++j)
        if(!k.type[j]||!source_vs_span(k.group[j],48u)||source_vs_word(k.group[j]-4u)!=group_type)return;
    const uint32_t list=source_vs_word(level+280u),n=source_vs_word(list);
    if(!n||n>2048u||!source_vs_span(list,12u+64u*n))return;
    const uint32_t ticks=source_vs_word(display+788u),now=source_vs_word(display+780u);
    unsigned count[ECO_FX_STYLES]={0},owners=0;
    uint32_t seen[ECO_FX_OWNERS];
    vertex *buffer=source_eco_fx.v+(source_world_frames&1u)*(ECO_FX_STYLES*ECO_FX_QUADS*6u);
    for(uint32_t i=0;i<n&&owners<ECO_FX_OWNERS;++i){
        const uint32_t link=list+12u+64u*i,entity=source_vs_word(link+8u);
        uint32_t p=source_vs_word(link+12u);
        if(source_vs_word(link+16u)!=level||!source_vs_span(entity,56u)||
           source_vs_word(entity-4u)!=entity_type||source_vs_word(entity+20u)!=link||
           source_vs_word(entity+44u)!=source_vs_word(link+60u)||
           !source_vs_span(p,124u)||source_vs_word(p+48u)!=entity||source_vs_word(p+32u)==k.dead||
           !source_vs_word(p+36u)||source_vs_word(source_vs_word(p+20u))!=p)continue;
        const uint32_t parent=source_vs_word(p+20u);
        for(unsigned c=0;c<13u&&owners<ECO_FX_OWNERS;++c){
            source_eco_fx_consider(buffer,count,seen,&owners,&k,p,ticks,now,camera);
            const uint32_t holder=c?source_vs_word(p+12u):source_vs_word(p+16u);
            const uint32_t child=source_scout_process(holder);
            if(!child||child==p||source_vs_word(child+8u)!=parent)break;
            p=child;
        }
    }
    /* Ordinary wooden crates release Green Eco to the native entity pool
       tree, not to the crate. Scan authenticated live children only. */
    const uint32_t pool=gk_sym_value("*entity-pool*"),pool_type=gk_type_offset("process-tree");
    if(pool_type&&source_vs_span(pool,32u)&&source_vs_word(pool-4u)==pool_type){
        const uint32_t parent=source_vs_word(pool+20u);
        if(source_vs_word(parent)==pool){
            uint32_t link=source_vs_word(pool+16u);
            for(unsigned i=0;i<512u&&owners<ECO_FX_OWNERS;++i){
                const uint32_t p=source_scout_process(link);
                if(!p||source_vs_word(p+8u)!=parent)break;
                source_eco_fx_consider(buffer,count,seen,&owners,&k,p,ticks,now,camera);
                const uint32_t next=source_vs_word(p+12u);
                if(next==link)break;
                link=next;
            }
        }
    }
    if(!owners)return;
    cmdbufGuard();
    C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_COLOR);
    C3D_AlphaTest(false,GPU_ALWAYS,0);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_TexEnv *env=C3D_GetTexEnv(0),*alpha=C3D_GetTexEnv(1);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);
    C3D_TexEnvFunc(env,C3D_Both,GPU_MODULATE);
    C3D_TexEnvInit(alpha);
    C3D_TexEnvSrc(alpha,C3D_Alpha,GPU_PREVIOUS,GPU_CONSTANT,0);
    C3D_TexEnvFunc(alpha,C3D_Alpha,GPU_MODULATE);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,camera);
    for(unsigned i=0;i<ECO_FX_STYLES;++i)if(count[i]){
        const SourceEcoFxStyle *s=&source_eco_fx_style[i];
        vertex *p=&buffer[i*ECO_FX_QUADS*6u];
        GSPGPU_FlushDataCache(p,count[i]*6u*sizeof(vertex));
        C3D_BufInfo *bi=C3D_GetBufInfo();
        BufInfo_Init(bi);
        BufInfo_Add(bi,p,sizeof(vertex),3,0x210);
        alpha=C3D_GetTexEnv(1); /* again: citro3d sends it only after a fresh get */
        C3D_TexEnvColor(alpha,((unsigned)fminf(255.f,s->alpha*2.f)<<24)|0xffffffu);
        C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_SRC_ALPHA,
                       s->additive?GPU_ONE:GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
        C3D_TexBind(0,&source_eco_fx.art[s->tex]);
        C3D_DrawArrays(GPU_TRIANGLES,0,count[i]*6u);
    }
    alpha=C3D_GetTexEnv(1);
    C3D_TexEnvInit(alpha);
    source_original_rgb_active=source_lake_color_active=false;
    bound_tex_id=-2;
    applied_state=0xffffffffu;
    applyDrawState(0u);
}

