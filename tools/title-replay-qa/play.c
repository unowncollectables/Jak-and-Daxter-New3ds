#include <stdbool.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "stall-guard.h"

struct variable { const char *key,*value; };
struct game_info { const char *path; const void *data; size_t size; const char *meta; };
struct opt_val { const char *value,*label; };
struct opt_def { const char *key,*desc,*desc_cat,*info,*info_cat,*category_key; struct opt_val values[128]; const char *default_value; };
struct options { const void *categories; const struct opt_def *definitions; };
struct opts_intl { const struct options *us,*local; };

/* Optional headless GL capture for a second emulator render comparison. */
typedef void *EGLHandle;
extern EGLHandle eglGetDisplay(void *);
extern unsigned eglInitialize(EGLHandle,int*,int*);
extern unsigned eglBindAPI(unsigned);
extern unsigned eglChooseConfig(EGLHandle,const int*,EGLHandle*,int,int*);
extern EGLHandle eglCreatePbufferSurface(EGLHandle,EGLHandle,const int*);
extern EGLHandle eglCreateContext(EGLHandle,EGLHandle,EGLHandle,const int*);
extern unsigned eglMakeCurrent(EGLHandle,EGLHandle,EGLHandle,EGLHandle);
extern void (*eglGetProcAddress(const char*))(void);

struct hw_cb {
 int context_type; void (*context_reset)(void);
 uintptr_t (*get_current_framebuffer)(void);
 void (*(*get_proc_address)(const char*))(void);
 bool depth,stencil,bottom_left_origin; unsigned version_major, version_minor;
 bool cache_context; void (*context_destroy)(void); bool debug_context;
};
static bool use_gl;
static struct hw_cb hw;
static unsigned width=400,height=480;
static EGLHandle display, surface, context;
static unsigned fbo, tex, ds;
static void (*glBindFramebuffer)(unsigned,unsigned);
static void (*glReadPixels)(int,int,int,int,unsigned,unsigned,void*);
static void (*glGetIntegerv)(unsigned,int*);
static unsigned char *pixels;

static uintptr_t current_fbo(void){return fbo;}

static bool start_gl(void){
 if(!hw.context_reset || hw.context_type!=3) return false;
 display=eglGetDisplay(NULL);
 if(!display||!eglInitialize(display,NULL,NULL)||!eglBindAPI(0x30a2)) return false;
 const int attrs[]={0x3033,1,0x3040,8,0x3024,8,0x3023,8,0x3022,8,0x3038};
 EGLHandle cfg=NULL; int n=0;
 if(!eglChooseConfig(display,attrs,&cfg,1,&n)||n!=1) return false;
 const int dimensions[]={0x3057,(int)width,0x3056,(int)height,0x3038};
 surface=eglCreatePbufferSurface(display,cfg,dimensions);
 const int ctxattrs[]={0x3098,(int)hw.version_major,0x30fb,(int)hw.version_minor,0x30fd,1,0x3038};
 context=eglCreateContext(display,cfg,NULL,ctxattrs);
 if(!surface||!context||!eglMakeCurrent(display,surface,surface,context))return false;
 #define GL_GET(name,ret,...) ret (*name)(__VA_ARGS__)=(void*)eglGetProcAddress(#name); if(!name)return false
 GL_GET(glGenFramebuffers,void,int,unsigned*);
 GL_GET(glGenTextures,void,int,unsigned*);
 GL_GET(glBindTexture,void,unsigned,unsigned);
 GL_GET(glTexImage2D,void,unsigned,int,int,int,int,int,unsigned,unsigned,const void*);
 GL_GET(glTexParameteri,void,unsigned,unsigned,int);
 GL_GET(glFramebufferTexture2D,void,unsigned,unsigned,unsigned,unsigned,int);
 GL_GET(glGenRenderbuffers,void,int,unsigned*);
 GL_GET(glBindRenderbuffer,void,unsigned,unsigned);
 GL_GET(glRenderbufferStorage,void,unsigned,unsigned,int,int);
 GL_GET(glFramebufferRenderbuffer,void,unsigned,unsigned,unsigned,unsigned);
 GL_GET(glCheckFramebufferStatus,unsigned,unsigned);
 #undef GL_GET
 glBindFramebuffer=(void*)eglGetProcAddress("glBindFramebuffer");
 glReadPixels=(void*)eglGetProcAddress("glReadPixels");
 glGetIntegerv=(void*)eglGetProcAddress("glGetIntegerv");
 if(!glBindFramebuffer||!glReadPixels||!glGetIntegerv)return false;
 glGenFramebuffers(1,&fbo);
 glBindFramebuffer(0x8d40,fbo);
 glGenTextures(1,&tex);
 glBindTexture(0x0de1,tex);
 glTexParameteri(0x0de1,0x2801,0x2600);glTexParameteri(0x0de1,0x2800,0x2600);
 glTexImage2D(0x0de1,0,0x8058,width,height,0,0x1908,0x1401,NULL);
 glFramebufferTexture2D(0x8d40,0x8ce0,0x0de1,tex,0);
 if(hw.depth||hw.stencil){
  glGenRenderbuffers(1,&ds);glBindRenderbuffer(0x8d41,ds);
  glRenderbufferStorage(0x8d41,0x88f0,width,height);
  glFramebufferRenderbuffer(0x8d40,0x821a,0x8d41,ds);
 }
 if(glCheckFramebufferStatus(0x8d40)!=0x8cd5)return false;
 glBindFramebuffer(0x8d40,0);
 pixels=malloc((size_t)width*height*4);
 if(!pixels)return false;
 hw.context_reset();
 fprintf(stderr,"QA GL ready %ux%u core %u.%u\n",width,height,hw.version_major,hw.version_minor);
 return true;
}

static char dir[1024],shots[1100];
static unsigned step,pixfmt,mask,snapshot,forced,seen,quiet;
static const struct opt_def *opts;
static int axis_x,axis_y;
static unsigned times[10000][3],windows;
static void log_cb(int level,const char *fmt,...) {
 if(quiet && level<2) return;
 va_list ap; va_start(ap,fmt); vfprintf(stderr,fmt,ap); va_end(ap);
}
static bool env_cb(unsigned cmd,void*p) {
 switch(cmd & 0xffff) {
 case 9: case 30: case 31: *(const char**)p=dir;return true;
 case 10: pixfmt=*(unsigned*)p;return true;
 
 case 14: {
  if(!use_gl)return false;
  struct hw_cb*c=p;if(c->context_type!=3)return false;
  c->get_current_framebuffer=current_fbo;c->get_proc_address=eglGetProcAddress;hw=*c;return true;
 }
 case 56: *(unsigned*)p=3;return true;
 case 11: case 18: case 37: case 51: case 55:return true;
 case 15: {
  struct variable*v=p;
  if(!strcmp(v->key,"citra_graphics_api"))v->value=use_gl?"OpenGL":"Software";
  else if(!strcmp(v->key,"citra_is_new_3ds"))v->value="New 3DS";
  else if(!strcmp(v->key,"citra_use_virtual_sd")||!strcmp(v->key,"citra_use_libretro_save_path"))v->value="enabled";
  else if(opts)for(const struct opt_def*o=opts;o->key;o++)if(!strcmp(v->key,o->key)){v->value=o->default_value;break;}
  return v->value!=NULL;
 }
 case 17:*(bool*)p=false;return true;
 case 27:*(void**)p=(void*)log_cb;return true;
 case 39:*(unsigned*)p=0;return true;
 case 47:*(unsigned*)p=3;return true;
 case 52:*(unsigned*)p=2;return true;
 case 53:case 54:return true;
 case 67:opts=((struct options*)p)->definitions;return true;
 case 68:{const struct opts_intl*q=p;opts=q->us->definitions;return true;}
 default:return false;
 }
}
static void video(const void*d,unsigned w,unsigned h,size_t pitch) {
 
 if(!d)return;
 bool gl_frame=d==(void*)-1;
 if(gl_frame&&(!use_gl||!pixels||w>width||h>height))return;
 seen++;
 if(!forced&&(!snapshot||step%snapshot))return;
 forced=0;
 if(gl_frame){
  int old=0;glGetIntegerv(0x8caa,&old);glBindFramebuffer(0x8ca8,fbo);
  glReadPixels(0,0,w,h,0x1908,0x1401,pixels);
  glBindFramebuffer(0x8ca8,(unsigned)old);d=pixels;pitch=w*4;
 }
 char p[1200];snprintf(p,sizeof p,"%s/f%06u.ppm",shots,step);FILE*f=fopen(p,"wb");if(!f)return;
 fprintf(f,"P6\n%u %u\n255\n",w,h);
 unsigned char row[8192]; if(w*3>sizeof row){fclose(f);return;}
 for(unsigned y=0;y<h;y++){
  const unsigned char*b=(const unsigned char*)d+(gl_frame&&hw.bottom_left_origin?h-y-1:y)*pitch;
  for(unsigned x=0;x<w;x++){
   unsigned char *a=row+x*3;
   if(gl_frame){memcpy(a,b+x*4,3);}
   else if(pixfmt==1){uint32_t c;memcpy(&c,b+x*4,4);a[0]=c>>16;a[1]=c>>8;a[2]=c;}
   else{uint16_t c;memcpy(&c,b+x*2,2);a[0]=((c>>(pixfmt==2?11:10))&31)*255/31;a[1]=((c>>5)&(pixfmt==2?63:31))*255/(pixfmt==2?63:31);a[2]=(c&31)*255/31;}
  }
  fwrite(row,3,w,f);
 }
 fclose(f);
}
/* QA_WAV=path keeps what the build plays, and prints how loud each ten
 * seconds were (0 is silence). */
static FILE *wav;static unsigned wav_rate=32728;static uint32_t wav_frames;
static double wav_sum;static unsigned wav_part;
static void put32(uint8_t*p,uint32_t v){for(int i=0;i<4;i++)p[i]=v>>(8*i);}
static void wav_header(void){
 uint8_t h[44]={'R','I','F','F',0,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,2,0};
 put32(h+4,36u+wav_frames*4u);put32(h+24,wav_rate);put32(h+28,wav_rate*4u);h[32]=4;h[34]=16;
 memcpy(h+36,"data",4);put32(h+40,wav_frames*4u);
 fseek(wav,0,SEEK_SET);fwrite(h,1,44,wav);fseek(wav,0,SEEK_END);
}
static size_t batch(const int16_t*d,size_t n){
 if(!wav)return n;
 fwrite(d,4,n,wav);
 for(size_t i=0;i<n;i++){
  wav_frames++;wav_sum+=(double)d[2*i]*d[2*i]+(double)d[2*i+1]*d[2*i+1];
  if(++wav_part==wav_rate*10u){
   fprintf(stderr,"QA AUDIO to %u s: rms %.0f\n",wav_frames/wav_rate,__builtin_sqrt(wav_sum/(2.0*wav_part)));
   wav_part=0;wav_sum=0;wav_header();
  }
 }
 return n;
}
static void audio(int16_t l,int16_t r){const int16_t d[2]={l,r};batch(d,1);}
static void poll(void){}
static int16_t input(unsigned p,unsigned d,unsigned i,unsigned id) {
 if(p)return 0;
 if((d&255)==5u&&i==0u)return id==0u?axis_x:(id==1u?axis_y:0);
 if((d&255)!=1)return 0;
 unsigned m=mask;
 for(unsigned k=0;k<windows;k++)if(step>=times[k][0]&&step<=times[k][1])m|=times[k][2];
 return id==256?m:(id<16&&((m>>id)&1));
}
#define GET(N) void*N=dlsym(lib,#N);if(!N){fputs(dlerror(),stderr);return 3;}
#define CB(N,F) {GET(N) ((void(*)(void*))N)((void*)F);}
#define CALL(N) {GET(N) ((void(*)(void))N)();}
int main(int argc,char**argv) {
 if(argc!=7)return 2;
 snprintf(dir,sizeof dir,"%s",argv[3]);snprintf(shots,sizeof shots,"%s/shots",dir);mkdir(shots,0700);
 use_gl=getenv("QA_GL")!=NULL;snapshot=atoi(argv[6]);quiet=getenv("QA_QUIET")!=NULL;
 FILE*k=fopen(argv[5],"r");
 if(k){while(windows<10000&&fscanf(k,"%u %u %x",&times[windows][0],&times[windows][1],&times[windows][2])==3)windows++;fclose(k);}
 void*lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib){fputs(dlerror(),stderr);return 3;}
 CB(retro_set_environment,env_cb);CB(retro_set_video_refresh,video);CB(retro_set_audio_sample,audio);CB(retro_set_audio_sample_batch,batch);CB(retro_set_input_poll,poll);CB(retro_set_input_state,input);
 CALL(retro_init);
 struct game_info g={.path=argv[2]};
 GET(retro_load_game) if(!((bool(*)(const struct game_info*))retro_load_game)(&g))return 4;
 if(getenv("QA_WAV")){
  struct{struct{unsigned w,h,mw,mh;float aspect;}g;struct{double fps,rate;}t;}av;memset(&av,0,sizeof av);
  GET(retro_get_system_av_info) ((void(*)(void*))retro_get_system_av_info)(&av);
  if(av.t.rate>8000&&av.t.rate<200000)wav_rate=(unsigned)(av.t.rate+.5);
  wav=fopen(getenv("QA_WAV"),"wb");if(wav)wav_header();
 }
 if(use_gl && !start_gl()){fputs("QA GL failed\n",stderr);return 7;}
 if(getenv("QA_AUTOCLOSE")) {
  GET(retro_run)
  const char *stall_path=getenv("QA_STALL_LOG");
  TitleStallGuard guard={.enabled=stall_path!=NULL};
  long stall_offset=0;bool stalled=false;
  for(step=0;step<(unsigned)atoi(argv[4]);step++){
   if(step+1==(unsigned)atoi(argv[4]))forced=1;
   ((void(*)(void))retro_run)();
   if(stall_path && (step%100u)==0u && title_stall_poll(&guard,stall_path,&stall_offset)){
    fprintf(stderr,"QA STOP known repeated title stall at frame %u: %s (%u receipts)\n",
            step,guard.signature,guard.consecutive);
    stalled=true;break;
   }
  }
  fprintf(stderr,"QA END frames displayed %u\n",seen);
  if(wav){wav_header();fclose(wav);wav=NULL;}CALL(retro_unload_game);CALL(retro_deinit);return stalled?12:(seen?0:8);
 }
 GET(retro_run) GET(retro_serialize_size) GET(retro_serialize) GET(retro_unserialize)
 char path[1200];
 snprintf(path,sizeof path,"%s/load.state",dir);FILE*load=fopen(path,"rb");
 if(load){fseek(load,0,SEEK_END);long n=ftell(load);rewind(load);void*b=n>0?malloc(n):NULL;bool ok=b&&fread(b,1,n,load)==(size_t)n&&((bool(*)(const void*,size_t))retro_unserialize)(b,n);free(b);fclose(load);fprintf(stderr,"QA RESTORE %d\n",ok);if(!ok)return 5;}
 for(step=0;step<(unsigned)atoi(argv[4]);step++){if(step+1==(unsigned)atoi(argv[4]))forced=1;((void(*)(void))retro_run)();}
 windows=0;
 snprintf(path,sizeof path,"%s/control",dir);FILE*control=fdopen(open(path,O_RDWR),"r");
 if(!control)return 6;
 fprintf(stderr,"QA READY frame %u\n",step);
 char line[256];unsigned ticks,settle;
 while(fgets(line,sizeof line,control)&&line[0]!='q'){
  if(line[0]=='s'){
   size_t n=((size_t(*)(void))retro_serialize_size)();void*b=n?malloc(n):NULL;bool ok=b&&((bool(*)(void*,size_t))retro_serialize)(b,n);
   if(ok){snprintf(path,sizeof path,"%s/play.state",dir);FILE*f=fopen(path,"wb");if(f){ok=fwrite(b,1,n,f)==n;fclose(f);}else ok=false;}
   free(b);fprintf(stderr,"QA SAVE frame %u ok %d bytes %zu\n",step,ok,n);continue;
  }
  axis_x=axis_y=0;
  if(sscanf(line,"%x %u %u %d %d",&mask,&ticks,&settle,&axis_x,&axis_y)<3||ticks>5000||settle>5000||axis_x< -32767||axis_x>32767||axis_y< -32767||axis_y>32767){mask=0;axis_x=axis_y=0;continue;}
  for(unsigned i=0;i<ticks;i++,step++)((void(*)(void))retro_run)();
  mask=0;axis_x=axis_y=0;for(unsigned i=0;i<settle;i++,step++)((void(*)(void))retro_run)();
  forced=1;((void(*)(void))retro_run)();step++;fprintf(stderr,"QA READY frame %u\n",step);
 }
 fclose(control);fprintf(stderr,"QA END frames displayed %u\n",seen);if(wav){wav_header();fclose(wav);wav=NULL;}CALL(retro_unload_game);CALL(retro_deinit);return 0;
}
