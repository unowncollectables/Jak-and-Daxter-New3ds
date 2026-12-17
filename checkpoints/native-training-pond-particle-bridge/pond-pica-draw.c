#include <string.h>
#include "pond-pica-draw.h"

/* Called only inside the already-owned end-of-scene frame after
 * C3D_FRAME_SYNCDRAW. Never open, submit, or synchronize a second frame. */

bool pond_pica_init(GkPondPica *p,const uint32_t *bin,uint32_t size,uint32_t cap)
{
    if(!p||!bin||!size||!cap||cap>256u||p->shader)return false;
    memset(p,0,sizeof *p);
    p->shader=DVLB_ParseFile((uint32_t *)bin,size);
    if(!p->shader)return false;
    shaderProgramInit(&p->program);
    if(shaderProgramSetVsh(&p->program,&p->shader->DVLE[0]))goto fail;
    p->projection_location=shaderInstanceGetUniformLocation(p->program.vertexShader,"projection");
    p->modelview_location=shaderInstanceGetUniformLocation(p->program.vertexShader,"modelView");
    if(p->projection_location<0||p->modelview_location<0)goto fail;
    p->vertices=linearAlloc(sizeof(*p->vertices)*6u*cap);
    if(!p->vertices)goto fail;
    AttrInfo_Init(&p->attrs);
    AttrInfo_AddLoader(&p->attrs,0,GPU_FLOAT,3);
    AttrInfo_AddLoader(&p->attrs,1,GPU_FLOAT,2);
    AttrInfo_AddLoader(&p->attrs,2,GPU_FLOAT,4);
    BufInfo_Init(&p->buffers);
    if(BufInfo_Add(&p->buffers,p->vertices,sizeof(*p->vertices),3,0x210)<0)goto fail;
    p->capacity=cap;
    return true;
fail:
    pond_pica_release(p);
    return false;
}

void pond_pica_release(GkPondPica *p)
{
    if(!p)return;
    if(p->vertices)linearFree(p->vertices);
    if(p->shader){shaderProgramFree(&p->program);DVLB_Free(p->shader);}
    memset(p,0,sizeof *p);
}

static int texture_index(uint32_t key)
{
    switch(key){
    case 0x20009u:return 0;
    case 0x20010u:return 1;
    case 0x2001eu:return 2;
    default:return -1;
    }
}

bool pond_pica_tail_draw(GkPondPica *p,const C3D_Mtx *pr,const C3D_Mtx *mv,
                        const GkPondSpritePacket *packet,uint32_t n,
                        C3D_Tex *const tex[3],shaderProgram_s *restore)
{
    if(!p||!p->shader||!p->vertices||!pr||!mv||!packet||!tex||!restore||
       !n||n>p->capacity)return false;
    static const unsigned order[]={0,1,2,0,2,3};
    for(unsigned i=0;i<n;++i){
        const int id=texture_index(packet[i].texture_id);
        if(id<0||!tex[id])return false;
        for(unsigned j=0;j<6u;++j){
            GkPondGpuVertex *v=&p->vertices[i*6u+j];
            const unsigned a=order[j];
            for(unsigned k=0;k<3u;++k){
                if(!isfinite(packet[i].xyz[a][k]))return false;
                v->xyz[k]=packet[i].xyz[a][k]*(1.f/4096.f);
            }
            v->uv[0]=packet[i].uv[a][0];
            v->uv[1]=1.f-packet[i].uv[a][1];
            for(unsigned k=0;k<4u;++k)v->rgba[k]=(float)packet[i].rgba[k]*(1.f/255.f);
        }
    }
    GSPGPU_FlushDataCache(p->vertices,6u*n*sizeof(*p->vertices));
    /* Save reusable attribute/vertex bindings. Caller owns the tail pass
     * and must reestablish normal blend/depth/TEV state if drawing more. */
    C3D_AttrInfo saved_attr=*C3D_GetAttrInfo();
    C3D_BufInfo saved_buf=*C3D_GetBufInfo();
    C3D_BindProgram(&p->program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,p->projection_location,pr);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,p->modelview_location,mv);
    C3D_SetAttrInfo(&p->attrs);
    C3D_SetBufInfo(&p->buffers);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_COLOR);
    C3D_AlphaTest(false,GPU_ALWAYS,0);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_SRC_ALPHA,GPU_ONE_MINUS_SRC_ALPHA,
                  GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
    C3D_TexEnv *env=C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);
    C3D_TexEnvFunc(env,C3D_Both,GPU_MODULATE);
    for(unsigned e=1;e<6;++e)C3D_TexEnvInit(C3D_GetTexEnv(e));
    for(unsigned first=0;first<n;){
        unsigned end=first+1;
        const uint32_t id=packet[first].texture_id;
        /* Merge adjacent same-texture packets only, retain alpha order. */
        while(end<n&&packet[end].texture_id==id)++end;
        C3D_TexBind(0,tex[texture_index(id)]);
        C3D_DrawArrays(GPU_TRIANGLES,6u*first,6u*(end-first));
        first=end;
    }
    C3D_BindProgram(restore);
    C3D_SetAttrInfo(&saved_attr);
    C3D_SetBufInfo(&saved_buf);
    return true;
}
