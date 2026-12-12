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
#include "hw_egl.h"

struct variable { const char *key,*value; };
struct game_info { const char *path; const void *data; size_t size; const char *meta; };
struct opt_val { const char *value,*label; };
struct opt_def { const char *key,*desc,*desc_cat,*info,*info_cat,*category_key; struct opt_val values[128]; const char *default_value; };
struct options { const void *categories; const struct opt_def *definitions; };
struct opts_intl { const struct options *us,*local; };
static char dir[1024],shots[1100];
static unsigned step,pixfmt,mask,snapshot,forced,seen,quiet;
static int pad_x,pad_y;
static uint64_t audio_frames,audio_nonzero,audio_clip;
static uint64_t audio_energy;
static const struct opt_def *opts;
static unsigned times[10000][3],windows;
static void log_cb(int level,const char *fmt,...) {
 if(quiet && level<2) return;
 va_list ap; va_start(ap,fmt); vfprintf(stderr,fmt,ap); va_end(ap);
}
static bool env_cb(unsigned cmd,void*p) {
 switch(cmd & 0xffff) {
 case RETRO_ENVIRONMENT_GET_PREFERRED_HW_RENDER:
  *(enum retro_hw_context_type *)p=RETRO_HW_CONTEXT_OPENGL_CORE;
  return true;
 case RETRO_ENVIRONMENT_SET_HW_RENDER: return qa_egl(p);
 case 9: case 30: case 31: *(const char**)p=dir;return true;
 case 10: pixfmt=*(unsigned*)p;return true;
 case 11: case 18: case 37: case 51: case 55:return true;
 case 15: {
  struct variable*v=p;
  if(!strcmp(v->key,"citra_graphics_api"))v->value="OpenGL";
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
 seen++;
 if(!forced&&(!snapshot||step%snapshot))return;
 forced=0;
 char p[1200];snprintf(p,sizeof p,"%s/f%06u.ppm",shots,step);FILE*f=fopen(p,"wb");if(!f)return;
 fprintf(f,"P6\n%u %u\n255\n",w,h);
 if(d==RETRO_HW_FRAME_BUFFER_VALID) {
  if(!qa_snapshot_gl(f,w,h)) fprintf(stderr,"QA GL readback failed frame=%u\n",step);
  fclose(f);
  return;
 }
 unsigned char row[8192]; if(w*3>sizeof row){fclose(f);return;}
 for(unsigned y=0;y<h;y++){
  const unsigned char*b=(const unsigned char*)d+y*pitch;
  for(unsigned x=0;x<w;x++){
   unsigned char *a=row+x*3;
   if(pixfmt==1){uint32_t c;memcpy(&c,b+x*4,4);a[0]=c>>16;a[1]=c>>8;a[2]=c;}
   else{uint16_t c;memcpy(&c,b+x*2,2);a[0]=((c>>(pixfmt==2?11:10))&31)*255/31;a[1]=((c>>5)&(pixfmt==2?63:31))*255/(pixfmt==2?63:31);a[2]=(c&31)*255/31;}
  }
  fwrite(row,3,w,f);
 }
 fclose(f);
}
static void audio(int16_t l,int16_t r){}
static size_t batch(const int16_t*d,size_t n) {
 for (size_t i=0;i<n;i++) {
  int l=d[2*i],r=d[2*i+1];
  audio_nonzero+=(l!=0 || r!=0);
  audio_energy+=(uint64_t)(l*l)+(uint64_t)(r*r);
  audio_clip+=(l==32767 || l==-32768 || r==32767 || r==-32768);
 }
 audio_frames+=n;
 return n;
}
static void poll(void){}
static int16_t input(unsigned p,unsigned d,unsigned i,unsigned id) {
 if(p)return 0;
 if((d&255)==5 && i==0) return id==0?(int16_t)pad_x:id==1?(int16_t)pad_y:0;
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
 snapshot=atoi(argv[6]);quiet=getenv("QA_QUIET")!=NULL;
 FILE*k=fopen(argv[5],"r");
 if(k){while(windows<10000&&fscanf(k,"%u %u %x",&times[windows][0],&times[windows][1],&times[windows][2])==3)windows++;fclose(k);}
 void*lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib){fputs(dlerror(),stderr);return 3;}
 CB(retro_set_environment,env_cb);CB(retro_set_video_refresh,video);CB(retro_set_audio_sample,audio);CB(retro_set_audio_sample_batch,batch);CB(retro_set_input_poll,poll);CB(retro_set_input_state,input);
 CALL(retro_init);
 struct game_info g={.path=argv[2]};
 GET(retro_load_game) if(!((bool(*)(const struct game_info*))retro_load_game)(&g))return 4;
 if(qa_hw.context_reset)qa_hw.context_reset();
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
  if(line[0]=='t'){
   void *system=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t(*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!system||!memory||!rd)continue;
   void *mem=memory(system);
   const uint32_t e=rd(mem,0x6cac44);
   if(!e)continue;
   const uint32_t holder=rd(mem,e+0x28e8);
   const uint32_t ctx=rd(mem,e+0x2640);
   const uint32_t mood=rd(mem,e+0xa548);
   if(holder<0x1004||holder>=0x3fffe00||holder&3||
      ctx<0x1004||ctx>=0x3fffe00||ctx&3||
      mood<0x1004||mood>=0x3fff000||mood&3)continue;
   const uint32_t t=rd(mem,e+holder);
   if(t<0x1004||t>=0x3fffe00||t&3)continue;
   uint32_t hourBits=rd(mem,e+t+140);float hours;memcpy(&hours,&hourBits,4);
   fprintf(stderr,"QA TRAINING SKY frame=%u ctx=%08x mood=%08x native=%02u:%02u:%02u hours=%.6f weights=",step,ctx,mood,rd(mem,e+t+124),rd(mem,e+t+128),rd(mem,e+t+132),hours);
   for(unsigned j=0;j<8;j++){uint32_t q=rd(mem,e+mood+0x71c+4*j);float f;memcpy(&f,&q,4);fprintf(stderr,"%.7f%s",f,j==7?"":",");}
   const uint32_t key=rd(mem,0xada1c0);
   const uint32_t d=rd(mem,0xada124);
   uint32_t ptr=0,sample=0;
   if(d>0x07000000&&d<0x14000000&&!(d&3)){
     ptr=rd(mem,d);
     if(ptr>=0x14000000&&ptr<0x1c000000&&!(ptr&3))sample=rd(mem,ptr+2048);
   }
   const uint32_t sky=rd(mem,e+0x3178);
   uint32_t s0=0,s1=0;
   if(sky>0x1000&&sky<0x3fffe00&&!(sky&3)){s0=rd(mem,e+sky+112);s1=rd(mem,e+sky+116);}
   fprintf(stderr," native-sky-key=%08x descriptor=%08x texture=%08x sample=%08x cloud-proc=%08x cloud-UV=%04x,%04x,%04x,%04x\n",key,d,ptr,sample,sky,s0&65535,s0>>16,s1&65535,s1>>16);
   fprintf(stderr,"QA CLOUD STAGE frame=%u ptr=%08x updated=%u drawn=%u uv=%08x\n",step,rd(mem,0xada1d0),rd(mem,0xada1d4),rd(mem,0xada1d8),rd(mem,0xada1dc));
   float cc[6];
   const uint32_t offs[]={0x1e0,0x1e4,0x1e8,0x1f4,0x1f8,0x1fc};
   for(unsigned i=0;i<6;i++){uint32_t q=rd(mem,0xada000+offs[i]);memcpy(cc+i,&q,4);}
   fprintf(stderr,"QA CAMERA frame=%u eye=%.5f,%.5f,%.5f target=%.5f,%.5f,%.5f\n",step,cc[2],cc[1],cc[0],cc[5],cc[4],cc[3]);
   const uint32_t layer=rd(mem,0xada1d0);
   if(layer>=0x08000000&&layer<0x14000000&&!(layer&3)){
     const uint32_t v=rd(mem,layer);
     if(v>=0x14000000&&v<0x1bff0000&&!(v&31)){
       float c[6];for(unsigned i=0;i<6;i++){uint32_t q=rd(mem,v+(i>=3?384:0)+4*(i%3));memcpy(c+i,&q,4);}
       fprintf(stderr,"QA CAMERA layer frame=%u roof=%.5f,%.5f,%.5f clouds=%.5f,%.5f,%.5f\n",step,c[0],c[1],c[2],c[3],c[4],c[5]); 
     }
   }
   fprintf(stderr,"QA STAGE layout frame=%u values=",step);
   for(unsigned i=0;i<8;i++)fprintf(stderr,"%08x%s",rd(mem,0xada1e0+4*i),i==7?"\n":",");
   continue;
  }
  if(line[0]=='r'){
   unsigned p=0;
   if(sscanf(line,"r %x",&p)!=1||p<0x1004||p>=0x3fffe00||(p&3))continue;
   void *system=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t(*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!system||!memory||!rd)continue;
   void *mem=memory(system);
   const uint32_t e=rd(mem,0x6cac44);
   if(!e)continue;
   fprintf(stderr,"QA PROGRESS DATA frame=%u ee=%08x process=%08x type=%08x",step,e,p,rd(mem,e+p-4));
   for(unsigned k=0;k<480;k+=4)fprintf(stderr," %08x",rd(mem,e+p+k));
   fprintf(stderr,"\n");
   continue;
  }
  if(line[0]=='m'){
   void *system=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t(*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!system||!memory||!rd){fprintf(stderr,"QA ORB OBSERVE unavailable\n");continue;}
   void *mem=memory(system);
   const uint32_t b=rd(mem,0x6cac44);
   const uint32_t m=rd(mem,0x6ca5d0+908);
   const uint32_t h=rd(mem,0x6ca5d0+596);
   const uint32_t g=rd(mem,b+0x1a30);
   if(g>=0x1004 && g<0x3f00000 && (g&3)==0) {
    const uint32_t wallet=rd(mem,b+g+16), lifetime=rd(mem,b+g+20), area=rd(mem,b+g+24);
    float sw,sl; memcpy(&sw,&wallet,4);memcpy(&sl,&lifetime,4);
    fprintf(stderr,"QA ORB ACCOUNT frame %u wallet %.2f lifetime %.2f geyser %u\n",step,sw,sl,area&255);
   }
   fprintf(stderr,"QA ORB OBSERVE frame %u EE=%08x seen=%08x glue=%08x\n",step,b,m,h);
   continue;
  }
  if(line[0]=='s'){
   size_t n=((size_t(*)(void))retro_serialize_size)();void*b=n?malloc(n):NULL;bool ok=b&&((bool(*)(void*,size_t))retro_serialize)(b,n);
   if(ok){snprintf(path,sizeof path,"%s/play.state",dir);FILE*f=fopen(path,"wb");if(f){ok=fwrite(b,1,n,f)==n;fclose(f);}else ok=false;}
   free(b);fprintf(stderr,"QA SAVE frame %u ok %d bytes %zu\n",step,ok,n);continue;
  }
  if(line[0]=='p') {
   if(sscanf(line,"p %d %d %x %u %u",&pad_x,&pad_y,&mask,&ticks,&settle)!=5 ||
      pad_x< -32767 || pad_x>32767 || pad_y< -32767 || pad_y>32767 ||
      ticks>5000 || settle>5000) {pad_x=pad_y=0;mask=0;continue;}
  } else {
   if(sscanf(line,"%x %u %u",&mask,&ticks,&settle)!=3||ticks>5000||settle>5000)continue;
  }
  uint64_t n0=audio_frames,hit0=audio_nonzero,e0=audio_energy;
  for(unsigned i=0;i<ticks;i++,step++)((void(*)(void))retro_run)();
  pad_x=pad_y=0;mask=0;for(unsigned i=0;i<settle;i++,step++)((void(*)(void))retro_run)();
  forced=1;((void(*)(void))retro_run)();step++;fprintf(stderr,"QA AUDIO WINDOW frame=%u samples=%llu nonzero=%llu energy=%llu\n",step, (unsigned long long)(audio_frames-n0), (unsigned long long)(audio_nonzero-hit0), (unsigned long long)(audio_energy-e0));
  fprintf(stderr,"QA READY frame %u\n",step);
 }
 fclose(control);
 fprintf(stderr,"QA AUDIO frames=%llu nonzero=%llu fullscale=%llu\n",
         (unsigned long long)audio_frames,(unsigned long long)audio_nonzero,(unsigned long long)audio_clip);
 fprintf(stderr,"QA END frames displayed %u\n",seen);CALL(retro_unload_game);CALL(retro_deinit);qa_egl_close();return 0;
}
