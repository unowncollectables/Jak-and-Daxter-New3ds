/* Exact emulator bridge: authenticated Scene E only, no gameplay/save edits. */
#include <stdint.h>
typedef uint32_t U;
typedef uint8_t B;
#define INTAT(b,x) (*(U *)((B *)(b)+(x)))
#define BYTAT(b,x) (*((B *)(b)+(x)))
#define HALFAT(b,x) (*(uint16_t *)((B *)(b)+(x)))
typedef struct {B *model; U segment, attempted, applied; U draw[8];} State;
#define state ((State *)0x991ec0)
extern B *game_alloc(unsigned n,unsigned size);
extern void game_free(void *);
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
static const char model_path[]="sdmc:/jak3ds/sage-intro.j3dm";
static const char material_path[]="sdmc:/jak3ds/sage.j3dl";
static const char model_name[]="sage-lod0";
static const char clip_fmt[]="sdmc:/jak3ds/sage-opening-e-%u.j3da";
static const char clip_name[]="sage-sage-intro-sequence-e";
static const uint16_t starts[]={0,118,236,354,471,589,707,824,942,1060,1177,1295,1413,1531};
static const float placement[16]={
   1,0,0,-132.659f, 0,1,0,46.198f, 0,0,1,213.468f, 0,0,0,1
};
__attribute__((noinline,section(".cast_init"))) static B *init_sage(void){
    B *m=game_alloc(1,0x7da0);
    if(!m)return 0;
    INTAT(m,0)=(U)model_name;
    HALFAT(m,0x1b34)=1;
    INTAT(m,0x1aa4)=0x3f800000;
    INTAT(m,0x1a90)=0x3f800000;
    INTAT(m,0x1a7c)=0x3f800000;
    INTAT(m,0x1a68)=0x3f800000;
    if(!mesh_load(m,model_path,model_name)||INTAT(m,0x7c)!=4153||
       !texture_load(state->draw,material_path)||state->draw[2]!=4153)return 0;
    return m;
}
__attribute__((noinline,section(".cast_release"))) static void drop_clip(B *m){
    U old[73];
    clip_swap(m,old);
    game_free((void *)old[0]);game_free((void *)old[69]);game_free((void *)old[70]);
    BYTAT(m,0x1c50)=0;
}
__attribute__((noinline,section(".cast_prepare"))) U *prepare_sage(U artist){
    if(artist>=1531)return 0;
    State *s=state;
    if(!s->attempted){
        s->attempted=1;
        s->model=init_sage();
        debug_line(s->model?"SCENE-E SAGE original mesh and material ready":"SCENE-E SAGE mesh or material failed");
    }
    B *m=s->model;
    if(!m)return 0;
    U seg=12;
    while(artist<starts[seg])--seg;
    if(s->segment!=seg+1) {
        drop_clip(m);
        char path[72];
        fmt(path,sizeof(path),clip_fmt,seg);
        s->segment=seg+1;
        s->applied=clip_load(m,path,clip_name)&&!clip_matches((const char *)m+0x1a28,clip_name);
        debug_line(s->applied?"SCENE-E SAGE original bone segment activated":"SCENE-E SAGE bone segment failed");
    }
    if(!s->applied)return 0;
    sample_time(m,(float)(artist-starts[seg])*(1.0f/30.0f));
    skin_model(m,placement);
    if(!upload_vertices(s->draw,INTAT(m,0x7c),INTAT(m,0x30),INTAT(m,0x6c)))return 0;
    return s->draw;
}
