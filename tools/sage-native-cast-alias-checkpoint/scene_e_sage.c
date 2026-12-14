/* Exact emulator bridge: only genuine Sequence E actor data. */
#include <stdint.h>
typedef uint32_t U;
typedef uint8_t B;
#define INTAT(b,x) (*(U *)((B *)(b)+(x)))
#define BYTAT(b,x) (*((B *)(b)+(x)))
#define HALFAT(b,x) (*(uint16_t *)((B *)(b)+(x)))
typedef struct {B *model; U segment, attempted, applied; U draw[8];} State;
#define states ((State *)0x991ec0)
typedef struct {const char *mesh,*material,*model,*path,*clip; U vertices,last_bone_segment;} Key;
extern B *game_alloc(unsigned,unsigned);
extern void game_free(void *);
extern void mesh_free(B *);
extern int texture_load(U *,const char *);
extern int mesh_load(B *,const char *,const char *);
extern int clip_load(B *,const char *,const char *);
extern int clip_matches(const char *,const char *);
extern void clip_swap(B *,U *);
extern void sample_time(B *,float) __attribute__((pcs("aapcs-vfp")));
extern void skin_model(B *,const float *);
extern int upload_vertices(U *,U,U,U);
extern int fmt(char *,unsigned,const char *,...);
extern void debug_line(const char *);
static const Key actors[]={
 {"sdmc:/jak3ds/sage-intro.j3dm","sdmc:/jak3ds/sage.j3dl","sage-lod0","sdmc:/jak3ds/sage-opening-e-%u.j3da","sage-sage-intro-sequence-e",4153,12},
 {"sdmc:/jak3ds/game-merc.j3dm","sdmc:/jak3ds/eichar.j3dl","eichar-lod0","sdmc:/jak3ds/eichar-opening-e-%u.j3da","eichar-sage-intro-sequence-e",3328,2},
 {"sdmc:/jak3ds/game-merc.j3dm","sdmc:/jak3ds/sidekick.j3dl","sidekick-lod0","sdmc:/jak3ds/sidekick-opening-e-%u.j3da","sidekick-sage-intro-sequence-e",1311,6}
};
static const uint16_t starts[]={0,118,236,354,471,589,707,824,942,1060,1177,1295,1413,1531};
static const float placement[16]={1,0,0,-132.659f,0,1,0,46.198f,0,0,1,213.468f,0,0,0,1};
__attribute__((noinline,section(".cast_init"))) static B *init_actor(const Key *key,State *s){
    B *m=game_alloc(1,0x7da0);
    if(!m)return 0;
    INTAT(m,0)=(U)key->model;
    HALFAT(m,0x1b34)=1;
    INTAT(m,0x1aa4)=0x3f800000;
    INTAT(m,0x1a90)=0x3f800000;
    INTAT(m,0x1a7c)=0x3f800000;
    INTAT(m,0x1a68)=0x3f800000;
    if(mesh_load(m,key->mesh,key->model)&&INTAT(m,0x7c)==key->vertices&&
       texture_load(s->draw,key->material)&&s->draw[2]==key->vertices)return m;
    mesh_free(m);
    return 0;
}
__attribute__((noinline,section(".cast_release"))) static void drop_clip(B *m){
    U old[73];
    clip_swap(m,old);
    game_free((void *)old[0]);game_free((void *)old[69]);game_free((void *)old[70]);
    BYTAT(m,0x1c50)=0;
}
__attribute__((noinline,section(".cast_prepare"))) U *prepare_sage(U artist,U i){
    if(artist>=1531 || i>=3)return 0;
    const Key *key=actors+i;
    State *s=states+i;
    if(!s->attempted){
        s->attempted=1;
        s->model=init_actor(key,s);
    }
    B *m=s->model;
    if(!m)return 0;
    U seg=key->last_bone_segment;
    while(artist<starts[seg])--seg;
    if(s->segment!=seg+1){
        if(s->segment)drop_clip(m);
        char path[64];
        fmt(path,sizeof(path),key->path,seg);
        s->segment=seg+1;
        s->applied=clip_load(m,path,key->clip)&&!clip_matches((const char *)m+0x1a28,key->clip);
        debug_line(s->applied ? key->clip : "SCENE-E original actor bone segment failed");
    }
    if(!s->applied)return 0;
    sample_time(m,(float)(artist-starts[seg])*(1.0f/30.0f));
    skin_model(m,placement);
    return upload_vertices(s->draw,INTAT(m,0x7c),INTAT(m,0x30),INTAT(m,0x6c)) ? s->draw:0;
}
