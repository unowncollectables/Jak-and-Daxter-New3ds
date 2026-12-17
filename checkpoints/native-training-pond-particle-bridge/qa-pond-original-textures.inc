#include <stdio.h>
/* QA only. Read already-uploaded authentic effects page. Verify the exact
 * names and selected segment's pixel/CLUT address coverage before decoding.
 * Raw RGBA stays on the owner's private disposable SD profile. */
typedef struct { uint32_t id,w,h; uint64_t tex; } QaPondTex;
static int qa_pond_text_eq(const uint8_t *ee, uint32_t bytes,uint32_t at,const char *name)
{
    size_t n=strlen(name);
    return at>=0x10000u&&at<=bytes-32u&&ee_word(ee,bytes,at)==n&&!memcmp(ee+at+4u,name,n+1u);
}
static int qa_tex_log2(uint32_t n)
{
    for(int i=3;i<=7;++i)if(n==(1u<<i))return i;
    return -1;
}
static int qa_tex_is_covered(const QaPondTex *q,uint32_t lo,uint32_t hi)
{
    uint32_t base=(uint32_t)(q->tex&16383u)*256u;
    uint32_t width=(uint32_t)((q->tex>>14)&63u)*64u;
    uint32_t psm=(uint32_t)((q->tex>>20)&63u);
    uint32_t pal=(uint32_t)((q->tex>>37)&16383u)*256u;
    uint32_t cpsm=(uint32_t)((q->tex>>51)&15u);
    unsigned pxbytes=0;
    if(psm<=1)pxbytes=4u;
    else if(psm==2u||psm==10u)pxbytes=2u;
    else if(psm==0x13u||psm==0x14u)pxbytes=1u;
    else return 0;
    if(!width)width=64u;
    for(unsigned y=0;y<q->h;++y)for(unsigned x=0;x<q->w;++x){
        uint32_t p=base;
        switch(psm){
        case 0:case 1:p+=gs_addr32(x,y,width);break;
        case 2:case 10:p+=gs_addr16(x,y,width);break;
        case 0x13:p+=gs_addr8(x,y,width<128?128:width);break;
        case 0x14:p+=gs_addr4(x,y,width<128?128:width)/2u;break;
        }
        if(p<lo||p>hi-pxbytes)return 0;
    }
    if(psm==0x13||psm==0x14){
        if(cpsm!=0&&cpsm!=2)return 0;
        /* 256 CLUT entries fit in the first 16x16 texels of the palette
         * swizzle; check that full small region instead of allowing stale GS pages. */
        unsigned lim=psm==0x13?16u:8u;
        for(unsigned y=0;y<lim;++y)for(unsigned x=0;x<lim;++x){
            uint32_t p=pal+(cpsm==0?gs_addr32(x,y,64):gs_addr16(x,y,64));
            if(p<lo||p>hi-(cpsm==0?4u:2u))return 0;
        }
    }
    return 1;
}
static void qa_pond_extract_page(const uint8_t *ee,uint32_t bytes,uint32_t page,int mode)
{
    static int emitted, reports;
    if(emitted||page<0x10000u||page>bytes-256u||ee_word(ee,bytes,page+8u)!=2u)return;
    if(reports++<8)gk_logf("QA POND effects page=%08lx upload-mode=%d",(unsigned long)page,mode);
    uint32_t seg=page+24u;
    unsigned start=mode>0?(unsigned)mode:0u;
    if(start>2u||mode< -2)return;
    uint32_t total=mode==-2?ee_word(ee,bytes,seg+4u)+ee_word(ee,bytes,seg+16u):
        mode==-1?ee_word(ee,bytes,page+20u):ee_word(ee,bytes,seg+start*12u+4u);
    if(!total||total>GS_VRAM_BYTES/4u)return;
    uint32_t lo=(ee_word(ee,bytes,seg+start*12u+8u)>>6)*256u;
    uint32_t rows=((total/64u+63u)/64u)*32u;
    if(lo>=GS_VRAM_BYTES||rows>(GS_VRAM_BYTES-lo)/512u)return;
    uint32_t hi=lo+rows*512u;
    if(hi<=lo+4u)return;
    const unsigned idx[]={9,16,30};
    const char *const names[]={"lakedrop","water-splash","water-ring"};
    QaPondTex q[3];
    for(unsigned i=0;i<3;++i){
        if(idx[i]>=ee_word(ee,bytes,page+12u))return;
        uint32_t t=ee_word(ee,bytes,page+124u+4u*idx[i]);
        if(!t||t>bytes-48u||!qa_pond_text_eq(ee,bytes,ee_word(ee,bytes,t+36u),names[i]))return;
        const uint32_t wh=ee_word(ee,bytes,t);
        q[i].id=0x20000u+idx[i];q[i].w=wh&65535u;q[i].h=wh>>16;
        const int tw=qa_tex_log2(q[i].w),th=qa_tex_log2(q[i].h);
        if(tw<0||th<0)return;
        const uint32_t cdb=ee_word(ee,bytes,t+24)&65535u;
        q[i].tex=((ee_word(ee,bytes,t+8)>>16)&16383u) | ((uint64_t)ee[t+26]<<14) |
          ((uint64_t)ee[t+6]<<20) | ((uint64_t)tw<<26) | ((uint64_t)th<<30) |
          ((uint64_t)(cdb&16383u)<<37) | ((uint64_t)(ee[t+8]&15u)<<51);
        if(!qa_tex_is_covered(q+i,lo,hi))return;
    }
    uint32_t *pixels=malloc(128u*128u*4u);
    if(!pixels)return;
    FILE *f=fopen("sdmc:/jak3ds/qa-pond-effects.j3fx","wb");
    if(!f){free(pixels);return;}
    const unsigned char head[8]={'J','3','F','X',1,0,3,0};
    int ok=fwrite(head,1,sizeof head,f)==sizeof head;
    uint32_t offset=8u+16u*3u;
    for(unsigned i=0;i<3;++i){
        const uint32_t count=q[i].w*q[i].h*4u;
        const uint32_t row[]={q[i].id,q[i].w|(q[i].h<<16),offset,count};
        ok=ok&&fwrite(row,1,sizeof row,f)==sizeof row;
        offset+=count;
    }
    for(unsigned i=0;i<3&&ok;++i){
        uint32_t w=0,h=0;
        ok=gs_decode_tex0_mode(q[i].tex,pixels,&w,&h,1)&&w==q[i].w&&h==q[i].h&&
           fwrite(pixels,4,(size_t)w*h,f)==(size_t)w*h;
    }
    free(pixels);
    ok=fclose(f)==0&&ok;
    if(ok){emitted=1;gk_logf("QA POND original effects page captured 3 textures, raw PS2 alpha");}
    else remove("sdmc:/jak3ds/qa-pond-effects.j3fx");
}
