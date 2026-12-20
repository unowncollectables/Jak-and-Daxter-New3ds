/* Host check: citro3d 9f21cf7's RGB8 mip downscale (exact code, extracted)
   against an independent untile -> 2x2 box -> retile reference, for every
   RGB8 size in the 64945 Training atlas census. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "c3d_downscale.inc"
/* PICA 8x8 tile, Morton order inside the tile, tiles row-major from the top. */
static size_t tiled(unsigned x,unsigned y,unsigned w){
    unsigned m=0;for(unsigned b=0;b<3;b++)m|=((x>>b)&1)<<(2*b)|((y>>b)&1)<<(2*b+1);
    return ((size_t)(y/8)*(w/8)+(x/8))*64+m;
}
/* The generation loop of C3D_TexGenerateMipmap, RGB8 case, verbatim logic. */
static void gen(u8*src,unsigned W,unsigned H,int maxLevel){
    size_t block=(8*8*24)/8;u32 level=W*H*3,sw=W,sh=H;
    for(int l=0;l<maxLevel;l++){u8*dst=src+level;u32 dw=sw>>1,dh=sh>>1;u32 ss=sw/8,ds=dw/8;
        for(u32 j=0;j<dh/8;j++)for(u32 i=0;i<ds;i++){const u8*s[4]={src+block*(2*i+(2*j)*ss),src+block*(2*i+1+(2*j)*ss),src+block*(2*i+(2*j+1)*ss),src+block*(2*i+1+(2*j+1)*ss)};
            C3Di_DownscaleRGB8(dst+block*(i+j*ds),s);}
        level>>=2;src=dst;sw=dw;sh=dh;}
}
int main(void){
    static const unsigned dims[][2]={{8,8},{8,16},{16,16},{16,64},{32,32},{32,64},{64,16},{64,64},{64,128},{128,32},{128,128},{256,128},{512,256}};
    int fails=0;srand(64945);
    for(unsigned d=0;d<sizeof dims/sizeof*dims;d++){
        unsigned W=dims[d][0],H=dims[d][1],mn=W<H?W:H;int ml=(31-__builtin_clz(mn))-3;
        size_t total=0;for(int l=0;l<=ml;l++)total+=(size_t)(W>>l)*(H>>l)*3;
        u8*t=calloc(total,1);u8*lin=malloc(W*H*3);
        for(size_t i=0;i<(size_t)W*H*3;i++)lin[i]=rand()&255;
        for(unsigned y=0;y<H;y++)for(unsigned x=0;x<W;x++)memcpy(t+3*tiled(x,y,W),lin+3*(y*W+x),3);
        gen(t,W,H,ml);
        u8*off=t;unsigned w=W,h=H;
        for(int l=1;l<=ml;l++){
            off+=(size_t)w*h*3;unsigned nw=w/2,nh=h/2;u8*nl=malloc(nw*nh*3);
            for(unsigned y=0;y<nh;y++)for(unsigned x=0;x<nw;x++)for(int c=0;c<3;c++){
                unsigned s=lin[3*((2*y)*w+2*x)+c]+lin[3*((2*y)*w+2*x+1)+c]+lin[3*((2*y+1)*w+2*x)+c]+lin[3*((2*y+1)*w+2*x+1)+c];
                nl[3*(y*nw+x)+c]=s>>2;
                if(off[3*tiled(x,y,nw)+c]!=(u8)(s>>2)){if(fails++<5)printf("MISMATCH %ux%u level %d at %u,%u\n",W,H,l,x,y);}
            }
            free(lin);lin=nl;w=nw;h=nh;
        }
        printf("%4ux%-4u levels=%d bytes=%zu extra=%zu ok\n",W,H,ml,total,total-(size_t)W*H*3);
        free(t);free(lin);
    }
    printf(fails?"FAIL %d\n":"ALL PASS\n",fails);return fails!=0;
}
