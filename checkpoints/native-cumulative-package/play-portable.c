#include <stdbool.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <GL/gl.h>
static void *qa_open_core(const char *path) {
 return (void*)LoadLibraryExA(path,NULL,LOAD_WITH_ALTERED_SEARCH_PATH);
}
static void *qa_fn(void *lib,const char *name) {
 return (void*)GetProcAddress((HMODULE)lib,name);
}
static void qa_core_error(const char *arg) {
 fprintf(stderr,"QA Windows loader error %lu: %s\n",(unsigned long)GetLastError(),arg);
}
#define qa_mkdir(path) _mkdir(path)
#else
#include <dlfcn.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
static void *qa_open_core(const char *path) { return dlopen(path,RTLD_NOW|RTLD_LOCAL); }
static void *qa_fn(void *lib,const char *name) { return dlsym(lib,name); }
static void qa_core_error(const char *arg) { (void)arg;fputs(dlerror(),stderr); }
#define qa_mkdir(path) mkdir(path,0700)
#endif
#include "stall-guard.h"

struct variable { const char *key,*value; };
struct game_info { const char *path; const void *data; size_t size; const char *meta; };
struct opt_val { const char *value,*label; };
struct opt_def { const char *key,*desc,*desc_cat,*info,*info_cat,*category_key; struct opt_val values[128]; const char *default_value; };
struct options { const void *categories; const struct opt_def *definitions; };
struct opts_intl { const struct options *us,*local; };
struct av_info {
 struct { unsigned base_width,base_height,max_width,max_height; float aspect; } geometry;
 struct { double fps,sample_rate; } timing;
};

/* Optional headless GL capture for a second emulator render comparison. */
typedef void *EGLHandle;
#ifndef _WIN32
extern EGLHandle eglGetDisplay(void *);
extern unsigned eglInitialize(EGLHandle,int*,int*);
extern unsigned eglBindAPI(unsigned);
extern unsigned eglChooseConfig(EGLHandle,const int*,EGLHandle*,int,int*);
extern EGLHandle eglCreatePbufferSurface(EGLHandle,EGLHandle,const int*);
extern EGLHandle eglCreateContext(EGLHandle,EGLHandle,EGLHandle,const int*);
extern unsigned eglMakeCurrent(EGLHandle,EGLHandle,EGLHandle,EGLHandle);
extern void (*eglGetProcAddress(const char*))(void);
#endif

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
#ifndef _WIN32
static EGLHandle display, surface, context;
#endif
static unsigned fbo,tex,ds;
static void (*qa_glBindFramebuffer)(unsigned,unsigned);
static void (*qa_glReadPixels)(int,int,int,int,unsigned,unsigned,void*);
static void (*qa_glGetIntegerv)(unsigned,int*);
static unsigned char *pixels;

static uintptr_t current_fbo(void){return fbo;}
#ifdef _WIN32
static HWND gl_window;
static HDC gl_dc;
static HGLRC gl_context;
static void (*qa_gl_proc(const char *name))(void)
{
 PROC p=wglGetProcAddress(name);
 const uintptr_t n=(uintptr_t)p;
 if(n==0||n==1||n==2||n==3||n==UINTPTR_MAX){
  const HMODULE gl=GetModuleHandleW(L"opengl32.dll");
  p=gl?GetProcAddress(gl,name):NULL;
 }
 return (void(*)(void))p;
}
static bool qa_start_platform_gl(void)
{
 const wchar_t *cls=L"JakAzaharHeadlessQA";
 HINSTANCE inst=GetModuleHandleW(NULL);
 WNDCLASSW wc={0};wc.style=CS_OWNDC;wc.lpfnWndProc=DefWindowProcW;
 wc.hInstance=inst;wc.lpszClassName=cls;
 if(!RegisterClassW(&wc))return false;
 gl_window=CreateWindowExW(0,cls,cls,WS_POPUP,0,0,(int)width,(int)height,
                          NULL,NULL,inst,NULL);
 if(!gl_window)return false; // no WS_VISIBLE and never shown
 gl_dc=GetDC(gl_window);
 if(!gl_dc)return false;
 PIXELFORMATDESCRIPTOR pfd={.nSize=sizeof pfd,.nVersion=1,
                           .dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL,
                           .iPixelType=PFD_TYPE_RGBA,.cColorBits=32,.cDepthBits=24,
                           .cStencilBits=8,.iLayerType=PFD_MAIN_PLANE};
 const int pf=ChoosePixelFormat(gl_dc,&pfd);
 if(!pf||!SetPixelFormat(gl_dc,pf,&pfd))return false;
 const HGLRC bootstrap=wglCreateContext(gl_dc);
 if(!bootstrap||!wglMakeCurrent(gl_dc,bootstrap))return false;
 typedef HGLRC(WINAPI *MakeCore)(HDC,HGLRC,const int*);
 const MakeCore make=(MakeCore)qa_gl_proc("wglCreateContextAttribsARB");
 if(!make){wglMakeCurrent(NULL,NULL);wglDeleteContext(bootstrap);return false;}
 const int attrs[]={0x2091,(int)hw.version_major,0x2092,(int)hw.version_minor,
                    0x9126,1,0}; // WGL_CONTEXT_CORE_PROFILE_BIT_ARB
 gl_context=make(gl_dc,NULL,attrs);
 wglMakeCurrent(NULL,NULL);wglDeleteContext(bootstrap);
 if(!gl_context||!wglMakeCurrent(gl_dc,gl_context))return false;
 const char *renderer=(const char*)glGetString(GL_RENDERER);
 if(!renderer||strstr(renderer,"GDI Generic")||strstr(renderer,"llvmpipe"))return false;
 fprintf(stderr,"QA renderer OpenGL: %.180s\n",renderer);
 return true;
}
#else
#define qa_gl_proc eglGetProcAddress
static bool qa_start_platform_gl(void)
{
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
 return true;
}
#endif
static bool start_gl(void){
 if(!hw.context_reset || hw.context_type!=3||!qa_start_platform_gl())return false;
 #define GL_GET(name,ret,...) ret (*name)(__VA_ARGS__)=(void*)qa_gl_proc(#name); if(!name)return false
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
 qa_glBindFramebuffer=(void*)qa_gl_proc("glBindFramebuffer");
 qa_glReadPixels=(void*)qa_gl_proc("glReadPixels");
 qa_glGetIntegerv=(void*)qa_gl_proc("glGetIntegerv");
 if(!qa_glBindFramebuffer||!qa_glReadPixels||!qa_glGetIntegerv)return false;
 glGenFramebuffers(1,&fbo);
 qa_glBindFramebuffer(0x8d40,fbo);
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
 qa_glBindFramebuffer(0x8d40,0);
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
typedef struct {unsigned first,last,bits;int x,y;bool analog;} PadWindow;
static PadWindow times[10000];
static unsigned windows;
static bool qa_read_keys(const char *path)
{
 FILE *f=fopen(path,"r");char buf[128],tail;
 if(!f)return false;
 bool ok=true;
 while(fgets(buf,sizeof(buf),f)){
  PadWindow w={0};
  int at=0;
  const int n=sscanf(buf,"%u %u %x %n",&w.first,&w.last,&w.bits,&at);
  if(n==3&&buf[at]){
   if(sscanf(buf+at,"%d %d %c",&w.x,&w.y,&tail)!=2){ok=false;break;}
   w.analog=true;
  }
  if(n!=3||w.first>w.last||w.bits>0xffffu||windows>=10000u||
     w.x< -32767||w.x>32767||w.y< -32767||w.y>32767){ok=false;break;}
  times[windows++]=w;
 }
 if(ferror(f))ok=false;
 fclose(f);
 return ok;
}
static bool live_inputs;
static unsigned live_id,live_end;

/* A normal controller mailbox in the new replay profile. No memory,
   scene flags, saves or frame skipping can be controlled through it. */
static void qa_live_input(void)
{
 if(!live_inputs)return;
 if(live_end&&step>=live_end){
  mask=0;axis_x=axis_y=0;live_end=0;forced=1;
 }
 if(live_end||(step&15u))return;
 char path[1120],line[128],extra;
 const int bytes=snprintf(path,sizeof path,"%s/qa-controller.txt",dir);
 if(bytes<=0||(size_t)bytes>=sizeof path)return;
 FILE *f=fopen(path,"rb");
 if(!f)return;
 const bool read=fgets(line,sizeof line,f)!=NULL;
 fclose(f);
 if(!read||!strchr(line,'\n'))return;
 unsigned id,bits,ticks;int x,y;
 if(sscanf(line,"%u %x %u %d %d %c",&id,&bits,&ticks,&x,&y,&extra)!=5||
    id<=live_id||id>1000u||bits>0xffffu||!ticks||ticks>600u||
    x< -32767||x>32767||y< -32767||y>32767||step>UINT32_MAX-ticks)return;
 live_id=id;live_end=step+ticks;mask=bits;axis_x=x;axis_y=y;
 fprintf(stderr,"QA PAD id=%u step=%u mask=%x frames=%u x=%d y=%d\n",id,step,bits,ticks,x,y);
}

static atomic_uint unmapped_accesses,guest_exceptions;
enum { MAX_UNMAPPED_ACCESS=128, MAX_GUEST_EXCEPTION=3 };
static bool fault_budget_exceeded(void) {
 return atomic_load(&unmapped_accesses)>=MAX_UNMAPPED_ACCESS||
        atomic_load(&guest_exceptions)>=MAX_GUEST_EXCEPTION;
}
static void log_cb(int level,const char *fmt,...) {
 if(quiet && level<2) return;
 char line[4096];
 va_list ap; va_start(ap,fmt); vsnprintf(line,sizeof line,fmt,ap); va_end(ap);
 if(level>=3&&strstr(line,"HW.Memory")&&strstr(line,"UnmappedAccess")){
  if(atomic_fetch_add(&unmapped_accesses,1u)>=MAX_UNMAPPED_ACCESS)return;
 }
 if(level>=3&&(strstr(line,"Exception Type:")||strstr(line,"exception_handler.cpp:LogException"))){
  if(atomic_fetch_add(&guest_exceptions,1u)>=MAX_GUEST_EXCEPTION)return;
 }
 fputs(line,stderr);
}
static bool env_cb(unsigned cmd,void*p) {
 switch(cmd & 0xffff) {
 case 9: case 30: case 31: *(const char**)p=dir;return true;
 case 10: pixfmt=*(unsigned*)p;return true;
 
 case 14: {
  if(!use_gl)return false;
  struct hw_cb*c=p;if(c->context_type!=3)return false;
  c->get_current_framebuffer=current_fbo;c->get_proc_address=qa_gl_proc;hw=*c;return true;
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
  int old=0;qa_glGetIntegerv(0x8caa,&old);qa_glBindFramebuffer(0x8ca8,fbo);
  qa_glReadPixels(0,0,w,h,0x1908,0x1401,pixels);
  qa_glBindFramebuffer(0x8ca8,(unsigned)old);d=pixels;pitch=w*4;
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
/* Optional owner-local PCM capture, paired to emulator frames. This
 * measures actual callback output rather than assuming that a voice
 * queue receipt implies audible, synchronized sound. */
static FILE *audio_pcm,*audio_steps;
static uint64_t audio_frames,audio_previous;
static unsigned audio_peak;
static const uint64_t audio_limit=UINT64_C(100000000);
static size_t batch(const int16_t *d,size_t n)
{
 if(!audio_pcm||!d||n>audio_limit-audio_frames)return n;
 const size_t wrote=fwrite(d,sizeof(*d)*2u,n,audio_pcm);
 for(size_t i=0;i<wrote*2u;i++){
  const int32_t v=d[i];
  const unsigned a=(unsigned)(v<0?-v:v);
  if(a>audio_peak)audio_peak=a;
 }
 audio_frames+=wrote;
 return n;
}
static void audio(int16_t l,int16_t r){const int16_t lr[]={l,r};(void)batch(lr,1);}
static int audio_begin(void *lib)
{
 const char *want=getenv("QA_AUDIO_CAPTURE");
 if(!want||strcmp(want,"1"))return 0;
 void (*get_av)(struct av_info *)=(void(*)(struct av_info*))qa_fn(lib,"retro_get_system_av_info");
 struct av_info av={0};
 if(!get_av)return 1;
 get_av(&av);
 if(!(av.timing.sample_rate>=8000.0&&av.timing.sample_rate<=192000.0))return 1;
 char p[1200];
 snprintf(p,sizeof p,"%s/azahar-audio.s16le",dir);
 audio_pcm=fopen(p,"wbx");
 snprintf(p,sizeof p,"%s/azahar-audio-steps.csv",dir);
 audio_steps=fopen(p,"wx");
 if(!audio_pcm||!audio_steps)return 1;
 fprintf(audio_steps,"sample_rate=%.9g,channels=2\nstep,first_sample,end_sample,peak\n",av.timing.sample_rate);
 fprintf(stderr,"QA CAPTURE audio rate %.9g channels 2\n",av.timing.sample_rate);
 return 0;
}
static void audio_end_step(void)
{
 if(!audio_steps)return;
 fprintf(audio_steps,"%u,%llu,%llu,%u\n",step,(unsigned long long)audio_previous,
         (unsigned long long)audio_frames,audio_peak);
 audio_previous=audio_frames;
 audio_peak=0;
 if(!(step%240u)){fflush(audio_pcm);fflush(audio_steps);}
}
static void audio_finish(void)
{
 if(audio_pcm)fclose(audio_pcm);
 if(audio_steps)fclose(audio_steps);
 audio_pcm=audio_steps=NULL;
}
static void poll(void){}
static int16_t input(unsigned p,unsigned d,unsigned i,unsigned id) {
 if(p)return 0;
 if((d&255)==5u&&i==0u){
  int x=axis_x,y=axis_y;
  if(!live_end)for(unsigned k=0;k<windows;k++)
   if(times[k].analog&&step>=times[k].first&&step<=times[k].last){x=times[k].x;y=times[k].y;}
  return id==0u?x:(id==1u?y:0);
 }
 if((d&255)!=1)return 0;
 unsigned m=mask;
 for(unsigned k=0;k<windows;k++)if(step>=times[k].first&&step<=times[k].last)m|=times[k].bits;
 return id==256?m:(id<16&&((m>>id)&1));
}
#define GET(N) void*N=qa_fn(lib,#N);if(!N){qa_core_error(#N);return 3;}
#define CB(N,F) {GET(N) ((void(*)(void*))N)((void*)F);}
#define CALL(N) {GET(N) ((void(*)(void))N)();}
int main(int argc,char**argv) {
 if(argc!=7)return 2;
#ifdef _WIN32
 char exe[1200];
 DWORD exe_n=GetModuleFileNameA(NULL,exe,sizeof exe);
 char *slash=exe_n&&exe_n<sizeof(exe)?strrchr(exe,'\\'):NULL;
 if(!slash||sizeof(exe)-(size_t)(slash-exe)<sizeof("\\user"))return 10;
 memcpy(slash,"\\user",sizeof("\\user"));
 DWORD profile=GetFileAttributesA(exe);
 if(profile==INVALID_FILE_ATTRIBUTES||!(profile&FILE_ATTRIBUTE_DIRECTORY)||
    (profile&FILE_ATTRIBUTE_REPARSE_POINT)||!getenv("QA_AUTOCLOSE")){
    fputs("QA refusing to run without an isolated portable user directory\n",stderr);
    return 10;
 }
#endif
 snprintf(dir,sizeof dir,"%s",argv[3]);snprintf(shots,sizeof shots,"%s/shots",dir);qa_mkdir(shots);
 use_gl=getenv("QA_GL")!=NULL;snapshot=atoi(argv[6]);quiet=getenv("QA_QUIET")!=NULL;live_inputs=getenv("QA_LIVE_INPUT")!=NULL;
 if(!qa_read_keys(argv[5])){fputs("QA invalid controller fixture\n",stderr);return 15;}
 void*lib=qa_open_core(argv[1]);if(!lib){qa_core_error(argv[1]);return 3;}
 CB(retro_set_environment,env_cb);CB(retro_set_video_refresh,video);CB(retro_set_audio_sample,audio);CB(retro_set_audio_sample_batch,batch);CB(retro_set_input_poll,poll);CB(retro_set_input_state,input);
 CALL(retro_init);
 struct game_info g={.path=argv[2]};
 const char *nonce=getenv("QA_EXEC_NONCE"), *digest=getenv("QA_EXEC_CXI_SHA256");
 if((nonce||digest)&&(!nonce||!digest||strlen(nonce)!=32||strlen(digest)!=64||
    strspn(nonce,"0123456789abcdef")!=32||strspn(digest,"0123456789abcdef")!=64))return 9;
 GET(retro_load_game) if(!((bool(*)(const struct game_info*))retro_load_game)(&g))return 4;
 if(nonce)fprintf(stderr,"QA EXEC nonce=%s cxi_sha256=%s\n",nonce,digest);
 if(use_gl && !start_gl()){fputs("QA GL failed\n",stderr);return 7;}
 if(getenv("QA_AUTOCLOSE")) {
  if(audio_begin(lib)){fputs("QA cannot start audio capture\n",stderr);audio_finish();return 14;}
  GET(retro_run)
  const char *stall_path=getenv("QA_STALL_LOG");
  TitleStallGuard guard={.enabled=stall_path!=NULL};
  long stall_offset=0;bool stalled=false;
  for(step=0;step<(unsigned)atoi(argv[4]);step++){
   qa_live_input();
   if(step+1==(unsigned)atoi(argv[4]))forced=1;
   ((void(*)(void))retro_run)();
   audio_end_step();
   if(stall_path && (step%100u)==0u && title_stall_poll(&guard,stall_path,&stall_offset)){
    fprintf(stderr,"QA STOP known repeated title stall at frame %u: %s (%u receipts)\n",
            step,guard.signature,guard.consecutive);
    stalled=true;break;
   }
   if(fault_budget_exceeded())break;
  }
  if(fault_budget_exceeded()){
   fprintf(stderr,"QA STOP repeated guest fault at frame %u\n",step);
   audio_finish();
   return 13;
  }
  audio_finish();
  fprintf(stderr,"QA END frames displayed %u\n",seen);
  CALL(retro_unload_game);CALL(retro_deinit);return stalled?12:(seen?0:8);
 }
#ifdef _WIN32
 fputs("QA Windows requires QA_AUTOCLOSE (bounded replay, no interactive FIFO)\n",stderr);
 CALL(retro_unload_game);CALL(retro_deinit);return 6;
#else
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
 fclose(control);fprintf(stderr,"QA END frames displayed %u\n",seen);CALL(retro_unload_game);CALL(retro_deinit);return 0;
#endif
}
