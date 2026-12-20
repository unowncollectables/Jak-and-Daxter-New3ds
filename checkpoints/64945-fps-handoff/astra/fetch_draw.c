/* ARM point test. No files. Consume one immutable source chunk at a time via stdin. */
#include <3ds.h>
#include <citro3d.h>
#include "fetch_remap.h"
#define AL __attribute__((aligned(128)))
static FetchVertex v[36753] AL,rv[36753] AL;
static u16 ix[113568] AL,ri[113568] AL,map[36753];
static u32 buf[2][256] AL;
static void quit(int r){
    register int r7 asm("r7")=1;register int r0 asm("r0")=r;
    asm volatile("svc 0"::"r"(r0),"r"(r7):"memory");for(;;){}
}
#define CHECK(x) do{if(!(x))quit(__LINE__);}while(0)
static void take(void *p,u32 n){
    while(n){
        register int r7 asm("r7")=3;register int r0 asm("r0")=0;
        register void *r1 asm("r1")=p;register unsigned r2 asm("r2")=n;
        asm volatile("svc 0":"+r"(r0):"r"(r7),"r"(r1),"r"(r2):"memory");
        CHECK(r0>0&&(u32)r0<=n);p=(u8*)p+r0;n-=r0;
    }
}
u32 __wrap_osConvertVirtToPhys(const void *p){return 0x20000000+(u32)p;}
/* Isolate the real index encoder from all unrelated shader and dirty-state loads. */
void __wrap_C3Di_UpdateContext(void){}
static u32 encode(int mode,u32 first,u32 n){
    C3D_BufInfo *bi=C3D_GetBufInfo();CHECK(bi);BufInfo_Init(bi);
    const FetchVertex *vb=mode?rv:v;
    const u16 *p=(mode?ri:ix)+first;
    CHECK(BufInfo_Add(bi,vb,32,3,0x210)==0);
    CHECK(bi->buffers[0].flags[0]==0x210&&bi->buffers[0].flags[1]==0x30200000);
    CHECK(bi->buffers[0].offset+bi->base_paddr==__wrap_osConvertVirtToPhys(vb));
    GPUCMD_SetBuffer(buf[mode],256,0);
    C3D_DrawElements(GPU_TRIANGLES,n,C3D_UNSIGNED_SHORT,p);
    CHECK(gpuCmdBufOffset==30&&buf[mode][6]==n&&buf[mode][5]==0xf0227);
    return (__wrap_osConvertVirtToPhys(p)-bi->base_paddr)|0x80000000;
}
extern struct {gxCmdQueue_s queue;u32 *base;u32 size;float usage;u32 flags;} __C3D_Context;
void _start(void){__C3D_Context.flags=1;
    u32 calls=0,refs=0;
    for(unsigned c=1;c<=49;++c){
        u32 h[3];take(h,sizeof(h));u32 nv=h[0],ni=h[1];
        CHECK(nv&&nv<=36753&&ni&&ni<=113568&&h[2]<512);
        take(v,nv*32);take(ix,ni*2);
        CHECK(fetch_stage((FetchInput){v,ix,nv,ni},(FetchOutput){rv,ri,nv,ni},map,36753));
        for(unsigned j=0;j<ni;++j)CHECK(ri[j]==map[ix[j]]&&!memcmp(v+ix[j],rv+ri[j],32));
        for(unsigned i=0;i<h[2];++i){
            u32 r[2];take(r,sizeof(r));CHECK(r[0]<ni&&r[1]<=ni-r[0]&&r[1]&&r[1]%3==0);
            for(int k=0;k<2;++k){u32 expected=encode(k,r[0],r[1]);CHECK(buf[k][4]==expected);}
            CHECK(buf[0][4]!=buf[1][4]);
            for(unsigned j=0;j<30;++j)if(j!=4)CHECK(buf[0][j]==buf[1][j]);
            ++calls;refs+=r[1];
        }
    }
    CHECK(calls==508&&refs==946056);quit(0);
}


