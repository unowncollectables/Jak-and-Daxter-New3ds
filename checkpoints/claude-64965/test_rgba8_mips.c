/* Host check of source_training_make_rgba8_mips (exact code, extracted from
   native-source-world.inc) against an independent linear-layout reference,
   for every RGBA8 size in the 64945 Training atlas census. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
typedef uint8_t u8; typedef uint32_t u32;
typedef enum { GPU_RGBA8=0, GPU_RGB8=1 } GPU_TEXCOLOR;
typedef struct { void *data; int fmt; u32 size; unsigned short width,height; int maxLevel; } C3D_Tex;
static int C3D_TexCalcMaxLevel(u32 w,u32 h){return (31-__builtin_clz(w<h?w:h))-3;}
static u32 C3D_TexCalcTotalSize(u32 s,int ml){u32 t=0;for(int l=0;l<=ml;l++)t+=s>>(2*l);return t;}
static bool C3D_TexInitMipmap(C3D_Tex*t,u32 w,u32 h,GPU_TEXCOLOR f){t->width=w;t->height=h;t->fmt=f;t->size=w*h*4;t->maxLevel=C3D_TexCalcMaxLevel(w,h);t->data=calloc(C3D_TexCalcTotalSize(t->size,t->maxLevel),1);return t->data!=0;}
static void C3D_TexDelete(C3D_Tex*t){free(t->data);t->data=0;}
#include "mips_rgba8.inc"
static size_t lin_to_tiled(unsigned x,unsigned y,unsigned w){
    unsigned m=0;for(unsigned b=0;b<3;b++)m|=((x>>b)&1)<<(2*b)|((y>>b)&1)<<(2*b+1);
    return 4*(((size_t)(y/8)*(w/8)+(x/8))*64+m);
}
int main(void){
    static const unsigned dims[][2]={{16,16},{32,32},{64,64},{64,128},{128,32},{128,64},{128,128},{256,128}};
    int fails=0; srand(64965);
    for(unsigned d=0;d<sizeof dims/sizeof*dims;d++)for(int pattern=0;pattern<3;pattern++){
        unsigned W=dims[d][0],H=dims[d][1];
        u8 *lin=malloc(W*H*4);
        for(unsigned i=0;i<W*H;i++){
            u8 a = pattern==0? rand()&255 : pattern==1? ((rand()&1)?255:0) : 0; /* random, cutout, all-clear */
            lin[4*i]=a; for(int c=1;c<4;c++)lin[4*i+c]=rand()&255;
        }
        C3D_Tex t={0}; t.width=W;t.height=H;t.fmt=GPU_RGBA8;t.size=W*H*4;t.maxLevel=0;t.data=malloc(t.size);
        for(unsigned y=0;y<H;y++)for(unsigned x=0;x<W;x++)memcpy((u8*)t.data+lin_to_tiled(x,y,W),lin+4*(y*W+x),4);
        unsigned added=0;
        if(!source_training_make_rgba8_mips(&t,&added)){printf("FAILED to build %ux%u\n",W,H);fails++;continue;}
        int ml=C3D_TexCalcMaxLevel(W,H);
        if((int)t.maxLevel!=ml||added!=C3D_TexCalcTotalSize(W*H*4,ml)-W*H*4){printf("bad header %ux%u\n",W,H);fails++;}
        /* level 0 unchanged */
        for(unsigned y=0;y<H;y++)for(unsigned x=0;x<W;x++)if(memcmp((u8*)t.data+lin_to_tiled(x,y,W),lin+4*(y*W+x),4)){fails++;break;}
        u8 *lvl=(u8*)t.data; unsigned w=W,h=H;
        for(int l=1;l<=ml;l++){
            lvl+=4u*w*h; unsigned nw=w/2,nh=h/2; u8 *nl=malloc(nw*nh*4);
            for(unsigned y=0;y<nh;y++)for(unsigned x=0;x<nw;x++){
                const u8 *p[4]={lin+4*((2*y)*w+2*x),lin+4*((2*y)*w+2*x+1),lin+4*((2*y+1)*w+2*x),lin+4*((2*y+1)*w+2*x+1)};
                unsigned A=p[0][0]+p[1][0]+p[2][0]+p[3][0]; u8 e[4]; e[0]=(A+2)/4;
                for(int c=1;c<4;c++){unsigned wsum=0,ps=0;for(int k=0;k<4;k++){wsum+=p[k][0]*p[k][c];ps+=p[k][c];}
                    e[c]= A? (wsum+A/2)/A : (ps+2)/4;}
                memcpy(nl+4*(y*nw+x),e,4);
                if(memcmp(lvl+lin_to_tiled(x,y,nw),e,4)){if(fails++<5)printf("MISMATCH %ux%u p%d l%d (%u,%u)\n",W,H,pattern,l,x,y);}
            }
            free(lin);lin=nl;w=nw;h=nh;
        }
        printf("%4ux%-4u pattern=%d levels=%d added=%u ok\n",W,H,pattern,ml,added);
        free(lin);C3D_TexDelete(&t);
    }
    /* refusals */
    C3D_Tex r={0}; r.fmt=GPU_RGB8; r.data=malloc(16); r.width=r.height=16; unsigned a=0;
    if(source_training_make_rgba8_mips(&r,&a)){puts("accepted RGB8");fails++;}
    r.fmt=GPU_RGBA8; r.maxLevel=1; if(source_training_make_rgba8_mips(&r,&a)){puts("accepted mipped");fails++;}
    r.maxLevel=0; r.width=r.height=8; if(source_training_make_rgba8_mips(&r,&a)){puts("accepted 8x8");fails++;}
    printf(fails?"FAIL %d\n":"ALL PASS\n",fails); return fails!=0;
}
