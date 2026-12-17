/* Private integration probe, not the final authored particle system. */
#include "pond-pica-draw.h"
#include "pond-pica-atlas.h"
#include "pond_sprite_shbin.h"
extern unsigned qa_pond_first_packets(GkPondSpritePacket *,unsigned);
static GkPondPica qa_pond_gpu;
static C3D_Tex qa_pond_tiles[3];
static int qa_pond_gpu_loaded;
static bool qa_pond_gpu_assets(void)
{
    if(qa_pond_gpu_loaded)return qa_pond_gpu_loaded>0;
    FILE *f=fopen("sdmc:/jak3ds/qa-pond-effects.j3fx","rb");
    uint8_t header[8];uint32_t row[3][4];
    uint8_t *scratch=malloc(64u*64u*4u);
    const unsigned size[]={32,64,64};
    const unsigned id[]={0x20009,0x20010,0x2001e};
    uint32_t at=56;
    unsigned made=0;
    bool ok=f&&scratch&&fread(header,1,8,f)==8&&!memcmp(header,"J3FX\x01\x00\x03\x00",8)
        &&fread(row,16,3,f)==3;
    for(unsigned i=0;i<3u&&ok;++i){
        const unsigned bytes=4u*size[i]*size[i];
        ok=row[i][0]==id[i]&&row[i][1]==(size[i]|(size[i]<<16))&&row[i][2]==at&&row[i][3]==bytes
            &&fread(scratch,1,bytes,f)==bytes&&C3D_TexInit(qa_pond_tiles+i,size[i],size[i],GPU_RGBA8);
        if(ok){++made;ok=pond_atlas_upload_bytes(qa_pond_tiles[i].data,bytes,scratch,bytes,size[i],size[i]);}
        if(ok){
            C3D_TexSetWrap(qa_pond_tiles+i,GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
            C3D_TexSetFilter(qa_pond_tiles+i,GPU_LINEAR,GPU_LINEAR);
            C3D_TexFlush(qa_pond_tiles+i);
        }
        at+=bytes;
    }
    if(f){if(ok)ok=fgetc(f)==EOF;fclose(f);}
    free(scratch);
    if(ok)ok=pond_pica_init(&qa_pond_gpu,(const uint32_t*)pond_sprite_shbin,pond_sprite_shbin_size,64u);
    if(!ok)while(made)C3D_TexDelete(qa_pond_tiles+--made);
    qa_pond_gpu_loaded=ok?1:-1;
    gk_logf("QA LIVE POND private atlas/shader=%s",ok?"ready":"rejected");
    return ok;
}
static void qa_pond_gpu_tail(const C3D_Mtx *mv)
{
    static GkPondSpritePacket out[64];
    const unsigned n=qa_pond_first_packets(out,64u);
    if(!n||!qa_pond_gpu_assets())return;
    C3D_Tex *tex[]={qa_pond_tiles,qa_pond_tiles+1,qa_pond_tiles+2};
    const bool drawn=pond_pica_tail_draw(&qa_pond_gpu,&projection,mv,out,n,tex,&program);
    static unsigned reports;
    if(reports++<8u)gk_logf("QA LIVE POND GPU in original Geyser frame count=%u drawn=%u",n,(unsigned)drawn);
    applyDrawState(0);
    C3D_CullFace(GPU_CULL_NONE);
}
