/* Optional native hero mesh skinning. The native simulation owns the pose.
 * Each GPU batch preserves original draw/triangle order and material.
 * CPU positions remain available for unsupported meshes or failed setup. */
#include "hero_gpu_shbin.h"
typedef struct {float pos[3],uv[2],color[3],weight[3];uint8_t row[4];} HeroGpuVertex;
typedef struct {HeroGpuVertex *v;uint16_t *ix;unsigned draw,first,count,group;} HeroGpuRange;
typedef struct {uint8_t bone[28];unsigned n;} HeroGpuGroup;
typedef struct {
    const u16 *owner; bool ready;
    unsigned nr,ng;
    HeroGpuRange ranges[64];
    HeroGpuGroup groups[32];
} HeroGpuMesh;
static HeroGpuMesh hero_mesh[2];
static DVLB_s *hero_skin_blob;
static shaderProgram_s hero_skin_program;
static const C3D_Mtx *hero_skin_view;
static unsigned hero_skin_at(const skinopt_layout *l,unsigned i,const uint8_t **b,const float **w)
{
    const unsigned n1=l->n1,n12=n1+l->n2;
    if(i<n1){*b=l->b1+i;*w=l->w1+i;return 1u;}
    if(i<n12){const unsigned k=2u*(i-n1);*b=l->b2+k;*w=l->w2+k;return 2u;}
    const unsigned k=3u*(i-n12);*b=l->b3+k;*w=l->w3+k;return 3u;
}
static bool hero_finish_range(HeroGpuMesh *m,unsigned d,unsigned first,unsigned count,unsigned g)
{
    if(!count||count%3u||m->nr>=64u)return false;
    m->ranges[m->nr++]=(HeroGpuRange){.draw=d,.first=first,.count=count,.group=g};
    return true;
}
static bool hero_gpu_mesh_prepare(Char *ch,unsigned id)
{
    HeroGpuMesh *m=hero_mesh+id;
    if(m->owner)return m->owner==ch->idx&&m->ready;
    if(!ch->idx||!ch->sbuf||ch->vcount!=(id?1311u:3328u)||ch->dcount!=(id?14u:13u))return false;
    m->owner=ch->idx;
    const skinopt_layout *l=&ch->layout;
    if(l->n!=(int)ch->vcount||l->n1<0||l->n2<0||l->n3<0||l->n1+l->n2+l->n3!=l->n)return false;
    m->ng=1;
    bool has[SKINOPT_MAX_BONES]={0};
    for(unsigned d=0;d<ch->dcount;++d){
        const merc_draw *a=ch->draws+d;
        if(a->index_start>ch->icount||a->index_count>ch->icount-a->index_start||
           !a->index_count||a->index_count%3u)return false;
        unsigned first=a->index_start;
        const unsigned end=first+a->index_count;
        for(unsigned at=first;at<end;at+=3u){
            uint8_t need[9];unsigned n=0;
            for(unsigned k=0;k<3u;++k){
                const unsigned vi=ch->idx[at+k];
                if(vi>=ch->vcount)return false;
                const uint8_t *bone;const float *weight;
                const unsigned count=hero_skin_at(l,vi,&bone,&weight);
                for(unsigned j=0;j<count;++j){
                    if(bone[j]>=ch->bones||bone[j]>=SKINOPT_MAX_BONES||!isfinite(weight[j]))return false;
                    bool repeat=false;
                    for(unsigned i=0;i<n;++i)repeat|=need[i]==bone[j];
                    if(!repeat)need[n++]=bone[j];
                }
            }
            HeroGpuGroup *g=m->groups+m->ng-1;
            unsigned extra=0;
            for(unsigned j=0;j<n;++j)extra+=!has[need[j]];
            if(g->n+extra>28u){
                if(at>first&&!hero_finish_range(m,d,first,at-first,m->ng-1))return false;
                if(m->ng>=32u)return false;
                first=at;g=m->groups+m->ng++;
                memset(has,0,sizeof has);
            }
            for(unsigned j=0;j<n;++j)if(!has[need[j]]){has[need[j]]=true;g->bone[g->n++]=need[j];}
        }
        if(!hero_finish_range(m,d,first,end-first,m->ng-1))return false;
    }
    unsigned expected=0,d0=0;
    for(unsigned ri=0;ri<m->nr;++ri){
        HeroGpuRange *r=m->ranges+ri;const HeroGpuGroup *g=m->groups+r->group;
        const merc_draw *a=ch->draws+r->draw;
        if(ri==0||d0!=r->draw){d0=r->draw;expected=a->index_start;}
        if(r->first!=expected||r->first+r->count>a->index_start+a->index_count)return false;
        expected+=r->count;
        int16_t row[SKINOPT_MAX_BONES], remap[3328];
        memset(row,0xff,sizeof row);memset(remap,0xff,sizeof remap);
        for(unsigned j=0;j<g->n;++j)row[g->bone[j]]=(int16_t)(3u*j);
        unsigned nv=0;
        r->v=linearAlloc(sizeof(HeroGpuVertex)*(r->count<ch->vcount?r->count:ch->vcount));
        r->ix=linearAlloc(sizeof(uint16_t)*r->count);
        if(!r->v||!r->ix)return false;
        for(unsigned k=0;k<r->count;++k){
            const unsigned vi=ch->idx[r->first+k];
            if(remap[vi]<0){
                remap[vi]=(int16_t)nv;
                HeroGpuVertex *out=r->v+nv++;
                memcpy(out->pos,l->pos+3u*vi,sizeof out->pos);
                memcpy(out->uv,ch->sbuf[vi].uv,sizeof out->uv);
                memcpy(out->color,ch->sbuf[vi].color,sizeof out->color);
                memset(out->row,0,sizeof out->row);memset(out->weight,0,sizeof out->weight);
                const uint8_t *bone;const float *weight;
                const unsigned n=hero_skin_at(l,vi,&bone,&weight);
                for(unsigned j=0;j<n;++j){
                    if(row[bone[j]]<0)return false;
                    out->row[j]=(uint8_t)row[bone[j]];
                    out->weight[j]=weight[j];
                }
            }
            r->ix[k]=(uint16_t)remap[vi];
        }
        GSPGPU_FlushDataCache(r->v,sizeof(HeroGpuVertex)*nv);
        GSPGPU_FlushDataCache(r->ix,sizeof(uint16_t)*r->count);
    }
    m->ready=true;
    return true;
}
static bool hero_skin_draw(Char *ch,const float *Wf,unsigned id)
{
    if(!hero_skin_view||id>=2u||!hero_mesh[id].ready||hero_mesh[id].owner!=ch->idx)return false;
    if(!hero_skin_blob)return false;
    skinopt_palette(&ch->pal[0][0],ch->bones,Wf);
    C3D_AttrInfo old=*C3D_GetAttrInfo();
    C3D_BindProgram(&hero_skin_program);
    DVLE_s *d=&hero_skin_blob->DVLE[0];
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,DVLE_GetUniformRegister(d,"projection"),&projection);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,DVLE_GetUniformRegister(d,"modelView"),hero_skin_view);
    const int loc=DVLE_GetUniformRegister(d,"boneRows");
    C3D_AttrInfo *a=C3D_GetAttrInfo();AttrInfo_Init(a);
    AttrInfo_AddLoader(a,0,GPU_FLOAT,3);AttrInfo_AddLoader(a,1,GPU_FLOAT,2);
    AttrInfo_AddLoader(a,2,GPU_FLOAT,3);AttrInfo_AddLoader(a,4,GPU_FLOAT,3);
    AttrInfo_AddLoader(a,3,GPU_UNSIGNED_BYTE,3);
    const HeroGpuMesh *m=hero_mesh+id;
    unsigned prev=UINT32_MAX;
    for(unsigned i=0;i<m->nr;++i){
        const HeroGpuRange *r=m->ranges+i;
        if(r->group!=prev){
            const HeroGpuGroup *g=m->groups+r->group;
            for(unsigned j=0;j<g->n;++j){
                const float *p=skinopt_pal+g->bone[j]*12u;
                for(unsigned k=0;k<3u;++k)
                    C3D_FVUnifSet(GPU_VERTEX_SHADER,loc+j*3u+k,p[k*4],p[k*4+1],p[k*4+2],p[k*4+3]);
            }
            prev=r->group;
        }
        const merc_draw *b=ch->draws+r->draw;
        C3D_BufInfo *bi=C3D_GetBufInfo();BufInfo_Init(bi);
        BufInfo_Add(bi,r->v,sizeof(HeroGpuVertex),5,0x43210);
        const int eye=source_hero_eye_material(ch,b->eye_id);
        if(eye>=0&&(source_hero_eye_valid&(1u<<eye))){
            C3D_TexBind(0,&source_hero_eye_tex[eye]);bound_tex_id=-2;
        }else bindDrawTexture(b->tex_id);
        applyDrawState(b->flags);
        C3D_DrawElements(GPU_TRIANGLES,r->count,C3D_UNSIGNED_SHORT,r->ix);
        if(eye>=0)source_hero_eye_draws|=1u<<eye;
    }
    C3D_BindProgram(&program);
    static unsigned issued_hero_mask;
    if(!(issued_hero_mask&(1u<<id))){
        issued_hero_mask|=1u<<id;
        gk_logf("SOURCE Training native GPU hero draw actor=%u groups=%u ranges=%u",id,m->ng,m->nr);
    }
    *C3D_GetAttrInfo()=old;
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_projection,&projection);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,hero_skin_view);
    return true;
}
static void hero_gpu_release(void)
{
    if(hero_mesh[0].ready||hero_mesh[1].ready)C3D_FrameSync();
    for(unsigned i=0;i<2u;++i){
        HeroGpuMesh *m=hero_mesh+i;
        for(unsigned j=0;j<m->nr;++j){
            if(m->ranges[j].v)linearFree(m->ranges[j].v);
            if(m->ranges[j].ix)linearFree(m->ranges[j].ix);
        }
        memset(m,0,sizeof(*m));
    }
    hero_skin_view=NULL;
}
static bool hero_gpu_preload(void)
{
    if(num_chars<2||!chars[0].loaded||!chars[1].loaded)return false;
    if(!hero_gpu_mesh_prepare(chars,0)||!hero_gpu_mesh_prepare(chars+1,1)){
        hero_gpu_release();
        return false;
    }
    if(!hero_skin_blob){
        hero_skin_blob=DVLB_ParseFile((u32*)hero_gpu_shbin,hero_gpu_shbin_size);
        if(!hero_skin_blob){hero_gpu_release();return false;}
        shaderProgramInit(&hero_skin_program);
        shaderProgramSetVsh(&hero_skin_program,&hero_skin_blob->DVLE[0]);
    }

    return true;
}
static void hero_gpu_shutdown(void)
{
    hero_gpu_release();
    if(hero_skin_blob){shaderProgramFree(&hero_skin_program);DVLB_Free(hero_skin_blob);hero_skin_blob=NULL;}
}
