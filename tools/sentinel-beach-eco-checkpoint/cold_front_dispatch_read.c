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
  if(line[0]=='r'){
   void *sys=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t (*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   void (*wr)(void*,uint32_t,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem7Write32Ejj");
   uint32_t a=0xae2eb0;void *m=memory(sys);
   fprintf(stderr,"QA BEACH BIRTH frame=%u armed=%x called=%x method=%x ret=%x native=%x\n",
      step,rd(m,a),rd(m,a+4),rd(m,a+8),rd(m,a+12),rd(m,a+16));
   if(line[1]==' '&&line[2]=='1'&&!rd(m,a)&&!rd(m,a+4)&&!rd(m,a+8)&&!rd(m,a+12)&&!rd(m,a+16))
      wr(m,a,1);
   continue;
  }
  if(line[0]=='u'){
   void *sys=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t (*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   void *m=memory(sys);
   uint32_t ee=rd(m,0x6cac44),target=rd(m,ee+0x2110),eco=rd(m,ee+0x2a56130+12);
   uint32_t tr=target>0x10000&&target<0x3fff000?rd(m,ee+target+108):0;
   uint32_t er=eco>0x10000&&eco<0x3fff000?rd(m,ee+eco+108):0;
   int ok=tr>0x10000&&tr<0x3fff000&&er>0x10000&&er<0x3fff000;
   fprintf(stderr,"QA BEACH CONTACT frame=%u target=%x eco=%x root=%x/%x admitted=%x slots=%x calls=%x method=%x nativeEntity=%x",step,target,eco,tr,er,rd(m,0xae2ec4),rd(m,ee+0x1405004),rd(m,0xae2ec8),rd(m,0x6ca5d0+596),eco>0x10000&&eco<0x3fff000?rd(m,ee+eco+48):0);
   if(ok){
    uint32_t prims[2]={rd(m,ee+tr+0x9c),rd(m,ee+er+0x9c)};
    for(unsigned j=0;j<2;j++){
     uint32_t q=prims[j];
     if(q>0x10000&&q<0x3fff000){
      float v[4];
      for(unsigned i=0;i<4;i++){uint32_t x=rd(m,ee+q+12+i*4);memcpy(&v[i],&x,4);}
      fprintf(stderr," sphere%u=%.4f,%.4f,%.4f,%.4f masks=%x/%x",j,v[0]/4096.,v[1]/4096.,v[2]/4096.,v[3]/4096.,rd(m,ee+q+28),rd(m,ee+q+60));
     }
    }
    uint32_t count=rd(m,ee+0x1405004);
    if(count<=32)
     for(unsigned k=0;k<count;k++){
      uint32_t o=ee+0x140500c+k*16,a=rd(m,o),b=rd(m,o+4),c=rd(m,o+12);
      if((a==tr&&b==er)||(a==er&&b==tr))
        fprintf(stderr," pair%u=%x:%x:%x:%x:%x:%x:%x",k,a,b,rd(m,o+8),c,rd(m,ee+c+16),rd(m,ee+c+128),rd(m,ee+er+0x9c));
     }
   }
   fputc('\n',stderr);continue;
  }
  if(line[0]=='m'){
   void *sys=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t (*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   void *m=memory(sys);
   uint32_t ee=rd(m,0x6cac44),p=rd(m,ee+0x2110),id[4]={14465,14481,2230,15725};
   unsigned found=0;
   if(p>0x10000&&p<0x3fffe00){
    uint32_t lvl=rd(m,ee+p+472);
    if(lvl>0x10000&&lvl<0x3fff000&&rd(m,ee+lvl)==0x2dc0){
     for(unsigned k=0;k<0x250;k+=4){
      uint32_t q=rd(m,ee+lvl+k);
      if(q<0x10000||q>0x3ff0000||(q&3))continue;
      uint32_t n0=rd(m,ee+q),n1=rd(m,ee+q+4),n2=rd(m,ee+q+8);
      if(n0<100||n0>1024){if(n1<100||n1>1024){if(n2<100||n2>1024)continue;else n0=n2;}else n0=n1;}
      for(unsigned base=4;base<=28;base+=4){
       for(unsigned i=0;i<n0&&q+base+i*64<0x3fffe00;i++){
        uint32_t l=q+base+i*64;
        if(rd(m,ee+l+16)!=lvl)continue;
        uint32_t aid=rd(m,ee+l+60),ent=rd(m,ee+l+8),proc=rd(m,ee+l+12);
        if(ent<0x10000||ent>0x3fffe00||rd(m,ee+ent+44)!=aid)continue;
        for(unsigned j=0;j<4;j++)if(aid==id[j]){
          fprintf(stderr,"QA BEACH ENTITY frame=%u aid=%u field=%x array=%x rows=%u link=%x entity=%x etype=%x proc=%x perm=%08x type=%x state=%x\n",
            step,aid,k,q,n0,l,ent,rd(m,ee+ent+52),proc,rd(m,ee+l+56),
            proc>0x10000&&proc<0x3fffe00?rd(m,ee+proc-4):0,
            proc>0x10000&&proc<0x3fffe00?rd(m,ee+proc+52):0);
          found++;
        }
       }
      }
     }
    }
   }
   fprintf(stderr,"QA BEACH ENTITY END frame=%u found=%u\n",step,found);
   continue;
  }
  if(line[0]=='b'){
   void *sys=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t (*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   void *m=memory(sys);
   uint32_t ee=rd(m,0x6cac44),p=rd(m,ee+0x2110);
   if(p<=0x10000||p>=0x3fff000){fprintf(stderr,"QA BEACH frame=%u target=invalid\n",step);continue;}
   uint32_t root=rd(m,ee+p+0x6c),level=rd(m,ee+p+472);
   float v[3]={0,0,0};
   for(unsigned i=0;i<3&&root>0x10000&&root<0x3fff000;i++){
    uint32_t x=rd(m,ee+root+12+4*i);memcpy(v+i,&x,4);
   }
   fprintf(stderr,"QA BEACH frame=%u target=%x state=%x level=%x name=%x xyz=%.4f,%.4f,%.4f draw=%u stagegate=%x attempted=%x\n",
    step,p,rd(m,ee+p+52),level,level>0x10000&&level<0x3fff000?rd(m,ee+level):0,
    v[0]/4096.,v[1]/4096.,v[2]/4096.,rd(m,0x93a408),rd(m,0x93a1b0),rd(m,0x93a400+1728));
   continue;
  }
  if(line[0]=='t'){
   void *system=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t(*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!system||!memory||!rd){fprintf(stderr,"QA VILLAGE BASIS unavailable\n");continue;}
   void *mem=memory(system);
   float v[6];
   for(unsigned k=0;k<6;k++){uint32_t q=rd(mem,0xada000+0x88c0+4*k);memcpy(v+k,&q,4);}
   fprintf(stderr,"QA VILLAGE BASIS frame=%u eye=%.6f,%.6f,%.6f focus=%.6f,%.6f,%.6f\n",step,v[2],v[1],v[0],v[5],v[4],v[3]);
   float e[3];for(unsigned k=0;k<3;k++){uint32_t q=rd(mem,0xada000+0x88d8+4*k);memcpy(e+k,&q,4);}
   uint32_t adjusted=rd(mem,0xada000+0x88e4);
   fprintf(stderr,"QA VILLAGE FRAMING frame=%u actual=%.6f,%.6f,%.6f adjusted=%u\n",step,e[2],e[1],e[0],adjusted);
   fprintf(stderr,"QA VILLAGE SECTOR frame=%u vertices=%u indices=%u draws=%u\n",step,rd(mem,0x93a408),rd(mem,0x93a40c),rd(mem,0x93a414));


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
