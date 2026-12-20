/* Freestanding functional test. SDK service boundaries deliberately mocked. */
#include <3ds.h>
#include <citro3d.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static void quit(int x){
    register int n asm("r7")=1;register int r asm("r0")=x;
    asm volatile("svc 0"::"r"(n),"r"(r):"memory");for(;;){}
}
#define CHECK(x) do{if(!(x))quit(__LINE__);}while(0)
static void stream(int op,void*p,u32 n){
    while(n){
        register int r7 asm("r7")=op;register int r0 asm("r0")=op-3;
        register void *r1 asm("r1")=p;register unsigned r2 asm("r2")=n;
        asm volatile("svc 0":"+r"(r0):"r"(r7),"r"(r1),"r"(r2):"memory");
        CHECK(r0>0&&(u32)r0<=n);p=(u8*)p+r0;n-=r0;
    }
}
enum {LEN=17793926,V=10101668,I=V+1176096,D=I+227136};
static u8 source[LEN],arena[20000000] __attribute__((aligned(128)));
static struct Slot {void *p;u32 n,k;bool dirty;} mem[512];
static u32 stats[10],at,allocs,livebytes[3],peak[3],fpos0,flushes,opens,mode,attempts,verified;
static bool working,closed;
static void guard(void);
static struct Slot *find(void*p){for(u32 i=0;i<allocs;i++)if(mem[i].p==p)return mem+i;return NULL;}
static void *reserve(u32 n,u32 k){
    guard();CHECK(n&&allocs<512);
    if((mode==1&&!allocs)||(mode==2&&k==1&&n==1176096)||(mode==3&&k==1&&n==227136)||
       (mode==4&&k==0&&n==992)||(mode==5&&k==2))return NULL;
    void *p=arena+at;at+=(n+127)&~127u;CHECK(at<=sizeof arena);
    memset(p,0,n);mem[allocs++]=(struct Slot){p,n,k,true};
    livebytes[k]+=n;if(livebytes[k]>peak[k])peak[k]=livebytes[k];return p;
}
static void drop(void*p,u32 k){
    guard();if(!p)return;
    struct Slot*h=find(p);CHECK(h&&h->k==k&&h->n<=livebytes[k]);livebytes[k]-=h->n;h->p=NULL;
}
static bool tex(C3D_Tex *p,u16 w,u16 h,GPU_TEXCOLOR f){
    u32 n=(u32)w*h*(f==GPU_RGB8?3:4);
    *p=(C3D_Tex){.width=w,.height=h,.size=n,.fmt=f,.data=reserve(n,2)};return p->data!=NULL;
}
static FILE token;
static FILE *openit(const char*n,const char*t){(void)n;(void)t;guard();CHECK(!opens++);return &token;}
static int seekit(FILE*f,long off,int mode0){CHECK(f==&token&&off==0);fpos0=mode0==SEEK_END?LEN:0;return 0;}
static int closeit(FILE*f){CHECK(f==&token&&!closed);closed=true;return mode==6?-1:0;}
static size_t readit(void*p,size_t sz,size_t n,FILE*f){
    guard();CHECK(f==&token&&sz==1&&n<=LEN-fpos0&&!closed);
    if(mode==7&&fpos0==I)return n-1;
    memcpy(p,source+fpos0,n);
    if((mode==8&&fpos0==V)||(mode==9&&fpos0==I)||(mode==10&&fpos0==D)||
       (mode==11&&fpos0==22)||(mode==12&&fpos0+n==LEN))((u8*)p)[n-1]^=1;
    fpos0+=n;return n;
}
static bool verified_span(size_t start,const void *p,size_t n){
    CHECK(start==verified&&start+n<=LEN);verified+=n;
    return !memcmp(source+start,p,n);
}
u32 __wrap_osConvertVirtToPhys(const void *p){return mode==13?0:0x20000000+(u32)p;}
static Result flush(void*p,u32 n){
    guard();struct Slot*h=find(p);CHECK(h&&h->n==n&&h->k);
    flushes++;
    if((mode==14&&flushes==1)||(mode==15&&n==1176096)||(mode==16&&n==227136))return -1;
    h->dirty=false;return 0;
}
#define JAK_STOCK_SCENE_STAGE_PROTOTYPE 1
#define JAK_TRAINING_RGB8 1
#define malloc(n) reserve((n),0)
#define calloc(n,m) reserve((n)*(m),0)
#define linearAlloc(n) reserve((n),1)
#define free(p) drop((p),0)
#define linearFree(p) drop((p),1)
#define C3D_TexDelete(t) drop((t)->data,2)
#define C3D_TexInit tex
#define GSPGPU_FlushDataCache flush
#define fopen openit
#define fseek seekit
#define ftell(f) ((long)fpos0)
#define fclose closeit
#undef ferror
#define ferror(f) 0
#define fgetc(f) (mode==17?0:EOF)
#define fread readit
#include "cold.inc"
#include "one_owner.h"
#include "cold_publish.h"
static ColdSlot slot;
static OneScratch work;
static void guard(void){CHECK(working&&!current(&slot));}
static bool review(const j3d_chunk*c,const OneScratch*s,bool plain){
    guard();CHECK(verified==LEN&&closed);
    if(memcmp(c->draws,source+D,ND*16))return false;
    if(plain)return !memcmp(c->verts,source+V,NV*32)&&!memcmp(c->indices,source+I,NI*2);
    CHECK(s&&c->verts&&c->indices);u8 *seen=work.seen;memset(seen,0,sizeof work.seen);
    for(u32 j=0;j<NV;j++){
        u32 k=s->to[j];if(k>=NV||seen[k>>3]&(1u<<(k&7))||memcmp(c->verts+j,source+V+k*32,32))return false;
        seen[k>>3]|=1u<<(k&7);
    }
    for(u32 j=0;j<NI;j++){
        u16 k=c->indices[j],old;memcpy(&old,source+I+2*j,2);
        if(k>=NV||s->to[k]!=old)return false;
    }
    return true;
}
static bool sync_now(void*p,u32 n){
    ++attempts;if(mode==43&&attempts==1)CHECK(cancel_build(&slot));
    if((mode==18&&attempts==1)||(mode==19&&attempts==2)||
       (mode==20&&attempts<=2)||(mode==21&&(attempts==1||attempts==3)))return false;
    return flush(p,n)==0;
}
extern void cold_refs(const void*,unsigned);
static void edge(ColdSlot*p,unsigned k){
    if(mode==0&&k==1)cold_refs(p->table,0);
    guard();if(k==2){
        j3d_chunk *c=p->table+OC;
        find(c->verts)->dirty=true;find(c->indices)->dirty=true;
        if(mode==22)c->indices[0]=65535;
        if(mode==23)work.to[1]=65535;
        if(mode==24)c->draws[0].flags^=1;
        if(mode==25)c->verts[1].rgb[0]+=10.f;
    }
    if(mode==26+k)CHECK(cancel_build(p));
    if(mode==40&&k==4)p->table[OC].indices[2]=65535;
    if(mode==41&&k==4)p->table[OC].draws[0].flags^=1;
    if(mode==42&&k==1)CHECK(!isolated_work(p,p->raw,(OneScratch*)p->table[50].verts));
}
static bool ready(const ColdSlot*p){
    guard();CHECK(p->raw&&closed&&verified==LEN&&opens==1);
    for(u32 j=0;j<allocs;j++)if(mem[j].p&&mem[j].k)CHECK(!mem[j].dirty);
    CHECK(livebytes[1]==14862976&&livebytes[2]==2605056);
    if(!mode||mode==18||mode==31)cold_refs(p->table,!mode?1:mode==18?2:3);
    return mode!=31;
}
static const ColdChecks checks={review,sync_now,ready,edge};
void _start(void){
    stream(3,source,LEN);
    for(mode=0;mode<=44;mode++){
        /* Independent test process fixtures. Published owners are never discarded. */
        memset(&slot,0,sizeof slot);memset(livebytes,0,sizeof livebytes);
        memset(peak,0,sizeof peak);at=allocs=flushes=opens=attempts=verified=0;closed=false;working=true;
        StcLive busy={.world=mode==33,.meshes=mode==34,.textures=mode==35,.streaming=mode==36,.transfer_pending=mode==37};
        OneScope g={.pinned_training=mode!=38,.exclusive=mode!=39,.unused_by_gpu=true,.identity_not_exported=true};
        bool ok=stage_cold(&slot,"private",busy,g,mode==32?NULL:mode==42?(OneScratch*)&slot:&work,mode==44?sizeof work-1:sizeof work,&checks);
        CHECK(ok==(mode==0||mode==18||mode==19||mode==32||mode==44));
        CHECK((current(&slot)!=NULL)==ok&&(!opens||closed));
        if(ok){
            CHECK(slot.remapped==(mode==0));CHECK(!cancel_build(&slot));
            CHECK(!stage_cold(&slot,"private",busy,g,&work,sizeof work,&checks));
            CHECK(slot.raw&&current(&slot)==&slot);
            if(mode==0){stats[0]++;stats[5]=livebytes[0];stats[6]=livebytes[1];stats[7]=livebytes[2];stats[8]=flushes;stats[9]=allocs;}
            else if(mode==32||mode==44)stats[1]++;else stats[2]++;
        }else{
            CHECK(!slot.raw&&!livebytes[0]&&!livebytes[1]&&!livebytes[2]);
            CHECK(mode>=33&&mode<=39?(slot.state==VIRGIN&&!opens):slot.state==DISCARDED);
            if(mode>=33&&mode<=39)stats[3]++;else stats[4]++;
        }
        working=false;
    }
    stream(4,stats,sizeof stats);quit(0);
}



