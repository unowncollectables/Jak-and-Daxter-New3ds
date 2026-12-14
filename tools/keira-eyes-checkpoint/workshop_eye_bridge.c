/* Generic private eye bridge: exact D2, Sage, and Keira contracts. */
#include <stdint.h>
typedef uint32_t U;
typedef uint16_t H;
typedef uint8_t B;
typedef struct {B *data; U pad; H w,h; U flags,pad2,pad3;} Tex;
typedef struct {U pad[4], textures, pad2; Tex *texture;} Draw;
typedef struct {
    Tex tex[2]; B *payload; B reserved[480];
    H slots[2], cached[2];
    U start,count;
    B tried;
} Eye;
typedef struct {U magic,version,start,frames,tiles,size; H left,right;} Header;
_Static_assert(__builtin_offsetof(Eye,payload)==0x30,"payload");
_Static_assert(__builtin_offsetof(Eye,slots)==0x214,"atlas slots");
_Static_assert(__builtin_offsetof(Eye,tried)==0x224,"legacy layout");
_Static_assert(sizeof(Tex)==24 && sizeof(Header)==28,"native alignment");

extern void *native_open(const char *,const char *);
extern unsigned native_read(void *,unsigned,unsigned,void *);
extern void native_close(void *);
extern void *game_alloc(U,U);
extern void game_free(void *);
extern void *game_copy(void *,const void *,U);
extern int native_tex(Tex *,int,U,int);
extern void native_drop(Tex *);
extern void native_flush(Tex *);

typedef struct { Eye **state; const char *path; U frames; } ActorEyes;
#define ACTORS ((const ActorEyes *)0xae2d40)
#define READ_MODE ((const char *)0x5a53c5)
#define WORDS(s) ((H *)(s)->payload)

__attribute__((section(".eyes"),noinline))
Eye *eye_frame(Eye *s, const Draw *draw, const char *path, U artist) {
    U first=356,n=119,version=1,budget=238;
    if(!s){
        unsigned actor=(unsigned)(uintptr_t)path;
        if(actor>=6)return 0;
        const ActorEyes *bound=ACTORS+actor;
        n=bound->frames;
        if(artist>=n)return 0;
        Eye **state=bound->state;
        s=*state;
        if(!s){
            s=game_alloc(1,sizeof(*s));
            *state=s;
            if(!s)return 0;
        }
        path=bound->path;first=0;version=2;budget=512;
    }
    unsigned frame=artist-first;
    if(frame>=n)return 0;
    B *p=0;
    if(!s->tried){
        s->tried=1;
        void *f=native_open(path,READ_MODE);
        if(!f)return 0;
        Header h;
        if(native_read(&h,28,1,f)==1 && h.magic==0x5945334a && h.version==version &&
           h.start==first && h.frames==n && h.tiles-1<budget && h.size==4096 &&
           h.left!=h.right && h.left<draw->textures && h.right<draw->textures &&
           (draw->texture[h.left].w|(draw->texture[h.left].h<<16))==0x80008 &&
           (draw->texture[h.right].w|(draw->texture[h.right].h<<16))==0x80008){
            U size=4*n+4096*h.tiles;
            p=game_alloc(1,size);
            if(p && native_read(p,1,size,f)==size){
                U i=0;
                while(i<2*n && ((H *)p)[i]<h.tiles)++i;
                if(i==2*n)goto validated;
            }
        }
        native_close(f);
        game_free(p);
        return 0;
validated:
        native_close(f);
        if(!native_tex(s->tex,0,0x200020,0))goto fail;
        if(!native_tex(s->tex+1,0,0x200020,0)){
            native_drop(s->tex);
            goto fail;
        }
        s->payload=p;
        s->start=first;s->count=n;
        s->slots[0]=h.left;s->slots[1]=h.right;
        for(U i=0;i<2;++i){
            s->tex[i].flags=(s->tex[i].flags&~0x3300)|6;
            s->cached[i]=65535;
        }
    }
    if(!s->payload)return 0;
    const B *tiles=s->payload+4*n;
    for(U i=0;i<2;++i){
        H ix=WORDS(s)[2*frame+i];
        if(s->cached[i]!=ix){
            game_copy(s->tex[i].data,tiles+4096*ix,4096);
            native_flush(s->tex+i);
            s->cached[i]=ix;
        }
    }
    return s;
fail:
    game_free(p);
    return 0;
}
