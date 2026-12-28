/* The port's render-sky-tng (source-64966/source/gk-native-sky-tng.c) on made-up game
 * memory, printing every call and every word of DMA in the form goal_ref.py
 * prints them for the game's own source. Built -no-pie: code and the memory
 * block both sit below 4 GiB, as on the 3DS. */
#define _GNU_SOURCE
#define JAK_SKY 1
#include <stdio.h>
#include <sys/mman.h>
#include "../../source-64966/source/gk-native-sky-tng.c"
unsigned char *gk_ee_base;
void gk_logf(const char *f,...){(void)f;}
enum { DISP=0x20004, DATA=0x21004, BUF=0x22004, GROUP=0x23000, START=0x40000, FNBASE=0x50000, F=GK_SYMTAB_OFF };
static int now;
static const char *const fns[]={"init-sky-regs","set-sky-vf27","set-sky-vf23-value","set-tex-offset",
    "render-sky-tri","render-sky-quad","close-sky-buffer","dma-bucket-insert-tag"};
static const int nargs[]={0,1,1,2,2,2,1,4};
/* The game's own symbol table (gkmanifest.h): the six helpers aren't in it,
 * which once kept the sky from being drawn at all. */
#include "../../source-64966/source/gkmanifest.h"
static int in_table(const char *n)
{
    for(unsigned i=0;i<GK_SYM_COUNT;++i)if(!strcmp(n,gk_sym_names[i]))return 1;
    return 0;
}
uint32_t gk_game_function(const char *n)
{
    for(unsigned i=0;i<8;++i)if(!strcmp(n,fns[i]))return FNBASE+16u*i;
    return gk_sym_value(n);
}
uint32_t gk_sym_value(const char *n)
{
    if(!in_table(n)){fprintf(stderr,"no symbol %s\n",n);return 0;}
    for(unsigned i=0;i<8;++i)if(!strcmp(n,fns[i]))return FNBASE+16u*i;
    if(!strcmp(n,"*display*"))return DISP;
    if(!strcmp(n,"*sky-tng-data*"))return DATA;
    if(!strcmp(n,"*sky-drawn*"))return F+8u*(now&1);
    if(!strcmp(n,"*cloud-drawn*"))return F+8u*((now>>1)&1);
    if(!strcmp(n,"*sky-base-block*"))return 0x2fc0u+(uint32_t)now;
    if(!strcmp(n,"sky-roof-polygons"))return 0x30000u;
    if(!strcmp(n,"sky-cloud-polygons"))return 0x31000u;
    if(!strcmp(n,"sky-base-polygons"))return 0x33000u;
    fprintf(stderr,"unknown symbol %s\n",n);
    return 0;
}
static uint32_t call(const void *fn,uint32_t pp,const uint32_t *a)
{
    const uint32_t k=((uint32_t)(uintptr_t)fn-(uint32_t)(uintptr_t)gk_ee_base-FNBASE)/16u;
    if(k>7u||pp!=0x77u)return 0;
    if(k!=6u){printf("%s ",fns[k]);for(int i=0;i<nargs[k];++i)printf(i?" %x":"%x",a[i]);putchar('\n');}
    if(k==4u||k==5u){
        const uint32_t base=rd(a[1]+4u),n=1u+a[0]/48u%5u;
        for(uint32_t i=0;i<4u*n;++i)wr(base+4u*i,a[0]+i);
        wr(a[1]+4u,base+16u*n);
    }
    if(k==6u){ /* close-sky-buffer: one empty gif tag with eop */
        const uint32_t base=rd(a[0]+4u);
        wr(base,0x8000u);wr(base+4u,0);wr(base+8u,0);wr(base+12u,0);
        wr(a[0]+4u,base+16u);
    }
    return 0;
}
uint32_t gk_call1(const void *f,const void *ee,uint32_t pp,uint32_t st,uint32_t a)
{(void)ee;(void)st;return call(f,pp,(uint32_t[4]){a});}
uint32_t gk_call2(const void *f,const void *ee,uint32_t pp,uint32_t st,uint32_t a,uint32_t b)
{(void)ee;(void)st;return call(f,pp,(uint32_t[4]){a,b});}
uint32_t gk_call4(const void *f,const void *ee,uint32_t pp,uint32_t st,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{(void)ee;(void)st;return call(f,pp,(uint32_t[4]){a,b,c,d});}
int main(void)
{
    gk_ee_base=mmap(NULL,GK_EE_SIZE,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT,-1,0);
    if(gk_ee_base==MAP_FAILED)return 1;
    for(now=0;now<8;++now){
        memset(gk_ee_base+0x20000,0xCD,0x40000);
        const uint32_t on=(uint32_t)now>>2;
        wr(DISP+556,on);wr(DISP+564+32*on+16,0x24004);
        wr(0x24004+36,BUF);wr(0x24004+40,GROUP);wr(BUF+4,START);
        static const uint16_t off[4]={0x10,0xffe0,0xffeb,0x2a};
        memcpy(gk_ee_base+DATA+112,off,8);
        if(!gk_render_sky_tng(0x77u)){puts("refused");return 1;}
        const uint32_t end=rd(BUF+4);
        printf("case %d end %x\n",now,end);
        for(uint32_t a=START;a<end;a+=16)
            printf("%x: %08x %08x %08x %08x\n",a,rd(a),rd(a+4),rd(a+8),rd(a+12));
    }
    return 0;
}
