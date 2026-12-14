/* Host contract test. No game files or compiled title required.
 * cc -std=c11 -g -fsanitize=address,undefined test-native-original-gameplay-pose.c -lm */
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t u8;
enum { MERC_MAX_BONES=96, GK_EE_SIZE=256*1024 };
static u8 heap[GK_EE_SIZE];
static u8 *gk_ee_base=heap;
typedef struct {
 bool anim_loaded,skinned_once,t_override_on;
 int bones,joints,frames,parent[128];
 float pos3[3], fps,t_override;
 char clip[64];
 const char *name;
 float pal[MERC_MAX_BONES][16],world[MERC_MAX_BONES][16],invbind[MERC_MAX_BONES][16];
 u8 pal_flags[MERC_MAX_BONES],pal_referenced[MERC_MAX_BONES];
 void *tq;
} Char;
typedef struct {char clip[64];void *tq;} AnimClip;
static uint32_t rd32(const void *p){uint32_t x;memcpy(&x,p,4);return x;}
static void w32(uint32_t p,uint32_t x){memcpy(heap+p,&x,4);}
static uint32_t gk_type_offset(const char *n){
 static const char *const names[]={"target","cspace-array","joint-control","art-joint-anim","string"};
 for(unsigned i=0;i<sizeof(names)/sizeof(*names);++i)if(!strcmp(n,names[i]))return i+1;
 return 0;
}
static void gk_logf(const char *fmt,...){(void)fmt;}
static void mIdent(float *m){memset(m,0,16*sizeof(*m));for(unsigned i=0;i<4;++i)m[5*i]=1;}
static void mMul(float *out,const float *a,const float *b){
 for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c){
  out[4*r+c]=0;for(unsigned k=0;k<4;++k)out[4*r+c]+=a[4*r+k]*b[4*k+c];
 }
}
static void mMul_affine_full(float *out,const float *a,const float *b){mMul(out,a,b);}
static void mtxFromStorage(float *out,const u8 *p){
 float a[16];memcpy(a,p,sizeof a);
 for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c)out[4*r+c]=a[r+4*c];
 out[3]/=4096;out[7]/=4096;out[11]/=4096;
}
static void clipSnapshot(Char *ch,AnimClip *out){
 assert(!out->tq&&ch->tq);memcpy(out->clip,ch->clip,sizeof out->clip);out->tq=ch->tq;ch->tq=NULL;
}
static void clipCommit(Char *ch,AnimClip *in){
 assert(!ch->tq&&in->tq);memcpy(ch->clip,in->clip,sizeof ch->clip);ch->tq=in->tq;in->tq=NULL;ch->anim_loaded=true;
}
static void clipFree(AnimClip *c){free(c->tq);c->tq=NULL;}
static u8 *readAnimBytes(const char *path,size_t *n){
 if(strstr(path,"training"))return NULL;
 *n=1;return calloc(*n,1);
}
static bool loadAnimForBytes(Char *ch,const u8 *buf,size_t bytes,const char *name){
 assert(buf&&bytes==1);assert(!ch->tq&&!ch->anim_loaded);snprintf(ch->clip,sizeof ch->clip,"%s",name);
 ch->tq=malloc(1);return ch->anim_loaded=ch->tq!=NULL;
}
static uint32_t gk_func_value(const char *x){(void)x;return 0;}
static void tqLocal(float *a,const float *b){(void)a;(void)b;}
bool gk_original_gameplay_draw_pose(uint32_t a,unsigned b,float (*c)[4][4],uint8_t *v)
{(void)a;(void)b;(void)c;(void)v;return false;}
bool gk_original_sidekick_draw_pose(uint32_t a,uint32_t b,unsigned c,const int *d,float (*e)[4][4])
{(void)a;(void)b;(void)c;(void)d;(void)e;return false;}
#include "native-original-gameplay-pose.inc"

int main(int argc,char **argv){
 enum { actor=0x10004,nodes=0x11004,root_bone=0x12004,joint=0x15004,chan=0x16004,anim=0x17004,str=0x18004 };
 static Char ch;
 ch.name="eichar";ch.bones=84;ch.joints=83;ch.anim_loaded=ch.skinned_once=true;ch.frames=30;ch.fps=30;
 ch.pos3[0]=-1316;ch.pos3[1]=8;ch.pos3[2]=1057;ch.tq=malloc(1);assert(ch.tq);
 snprintf(ch.clip,sizeof ch.clip,"eichar-stance-loop");
 w32(actor-4,1);w32(actor+112,nodes);w32(nodes-4,2);w32(nodes,84);
 for(unsigned k=0;k<84;++k){
  float m[16];mIdent(m);m[12]=ch.pos3[0]*4096;m[13]=(ch.pos3[1]+((float)k/64.f))*4096;
  m[14]=ch.pos3[2]*4096;memcpy(heap+root_bone+k*64,m,sizeof m);w32(nodes+28+k*32,root_bone+k*64);
  if(k)mIdent(ch.invbind[k-1]);
 }
 ch.pal_referenced[0]=ch.pal_referenced[5]=ch.pal_referenced[83]=1;ch.pal_flags[5]=1;ch.pal_flags[83]=2;
 ch.invbind[4][3]=0.5f;
 assert(native_hero_live_palette(&ch,actor));assert(ch.pal[0][3]==-1316&&ch.pal[5][3]==-1315.5f&&ch.pal[83][7]==8+83.f/64);
 assert(ch.world[14][7]==8+14.f/64); /* Real shoulder, even when not directly skinned. */
 w32(nodes+28+83*32,GK_EE_SIZE-4);assert(!native_hero_live_palette(&ch,actor));
 w32(nodes+28+83*32,root_bone+83*64);w32(nodes,83);assert(!native_hero_live_palette(&ch,actor));w32(nodes,84);
 const float big=(ch.pos3[0]+32.f)*4096.f;memcpy(heap+root_bone+48,&big,4);
 assert(!native_hero_live_palette(&ch,actor));assert(!native_hero_live_palette(&ch,0));
 assert(!native_hero_live_palette(&ch,GK_EE_SIZE-4));
 native_hero_bank_load(&ch,0,"fake");
 assert(native_hero_bank[0].ready);
 w32(actor+120,joint);w32(joint-4,3);w32(joint+12,chan);w32(joint+20,1);w32(chan+12,anim);
 float frame=12.5f;memcpy(heap+chan+16,&frame,4);w32(anim-4,4);w32(anim+4,str);w32(str-4,5);
 const char walk[]="eichar-walk";w32(str,sizeof walk-1);memcpy(heap+str+4,walk,sizeof walk);
 native_hero_bank_frame(&ch,0,actor);
 assert(!strcmp(ch.clip,walk)&&ch.t_override_on&&fabsf(ch.t_override-12.5f/30)<1e-6f&&!ch.skinned_once);
 const char jump[]="eichar-jump-loop";w32(str,sizeof jump-1);memcpy(heap+str+4,jump,sizeof jump);
 native_hero_bank_frame(&ch,0,actor);assert(!strcmp(ch.clip,jump));
 const char unavailable[]="eichar-jump-land";
 w32(str,sizeof unavailable-1);memcpy(heap+str+4,unavailable,sizeof unavailable);
 native_hero_bank_frame(&ch,0,actor);
 assert(!strcmp(ch.clip,"eichar-stance-loop")&&!ch.t_override_on);
 w32(str,sizeof jump-1);memcpy(heap+str+4,jump,sizeof jump);
 native_hero_bank_frame(&ch,0,actor);
 assert(!strcmp(ch.clip,jump)&&ch.t_override_on);
 const char unknown[]="eichar-original-transient";
 w32(str,sizeof unknown-1);memcpy(heap+str+4,unknown,sizeof unknown);
 native_hero_bank_frame(&ch,0,actor);
 assert(!strcmp(ch.clip,"eichar-stance-loop")&&!ch.t_override_on);
 w32(str,sizeof jump-1);memcpy(heap+str+4,jump,sizeof jump);
 native_hero_bank_frame(&ch,0,actor);
 w32(str,65000);native_hero_bank_frame(&ch,0,actor);
 assert(!strcmp(ch.clip,"eichar-stance-loop")&&!ch.t_override_on);
 native_hero_banks_clear();free(ch.tq);
 if(argc==3)for(unsigned i=0;i<2;++i){
  FILE *f=fopen(argv[i+1],"rb");assert(f);assert(fseek(f,0,SEEK_END)==0);long length=ftell(f);rewind(f);
  assert(length>0);u8 *bytes=malloc((size_t)length);assert(bytes);
  assert(fread(bytes,1,(size_t)length,f)==(size_t)length);fclose(f);
  assert(native_hero_training_pack(bytes,(size_t)length,i));
  assert(!native_hero_training_pack(bytes,(size_t)length-1u,i));
  bytes[22]^=4u;
  assert(!native_hero_training_pack(bytes,(size_t)length,i));
  free(bytes);
 }
 assert(native_hero_process==0);
 puts("PASS: native world-palette bounds, inverse bind, shoulder, clip switching and ownership");
 return 0;
}
