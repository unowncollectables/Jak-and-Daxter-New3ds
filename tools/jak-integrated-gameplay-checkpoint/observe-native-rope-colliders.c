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
   if(!sys||!memory||!rd)continue;
   void *m=memory(sys);
   uint32_t ee=rd(m,0x6cac44);
   if(ee!=0x0816c000)continue;
   uint32_t type=rd(m,ee+0x4c38),rope=rd(m,ee+0x9e38);
   fprintf(stderr,"QA ROPE TYPES ent=%x rope=%x tuning=%x rest=%x skel=%x idle=%x\n",
    type,rope,rd(m,ee+0x66c0),rd(m,ee+0xa530),rd(m,ee+0x9e08),rd(m,ee+0x66d0));
   fprintf(stderr,"QA ROPE TRY %u value=%x process=%x\n",rd(m,0xae2f00),rd(m,0xae2f04),rd(m,0xae2f08));
   const char *wanted[]={"ropebridge","*ropebridge-tunings*","*ropebridge-32-rest-state*",
                         "*ropebridge-32-sg*","ropebridge-idle","actors-update",
                         "main-draw-hook","load-boundary-from-template"};
   for(unsigned off=0x1000;off<0xc000;off+=8){
    uint32_t ptr=rd(m,ee+off+0x1ef000);
    if(ptr<0x170000||ptr>=0x1f0000)continue;
    uint32_t n=rd(m,ee+ptr);
    if(n<1||n>64)continue;
    char str[68]={0};
    for(unsigned k=0;k<n;k+=4){uint32_t x=rd(m,ee+ptr+4+k);memcpy(str+k,&x,4);}
    str[n]=0;
    for(unsigned k=0;k<sizeof(wanted)/sizeof(*wanted);k++)
     if(strcmp(str,wanted[k])==0)fprintf(stderr,"QA ROPE BIND %s cell=%x value=%x\n",str,off,rd(m,ee+off));
   }
   for(unsigned i=0x1900000;i+128<0x3200000;i+=16){
    if(rd(m,ee+i)!=type)continue;
    unsigned e=i+4, aid=rd(m,ee+e+44);
    if(aid!=764&&aid!=765)continue;
    uint32_t l=rd(m,ee+e+20),t=rd(m,ee+e+52);
    if(l<0x10000||l>0x3fffe00||rd(m,ee+l+8)!=e||rd(m,ee+l+60)!=aid)continue;
    float xyz[3];
    for(unsigned k=0;k<3;k++){
     uint32_t f=rd(m,ee+e+28+k*4);memcpy(xyz+k,&f,4);
    }
    uint32_t pr=rd(m,ee+l+12), root=0, procType=0;
    if(pr>0x10000&&pr<0x3fffe00){ procType=rd(m,ee+pr-4);root=rd(m,ee+pr+108); }
    fprintf(stderr,"QA ROPE ACTOR aid=%u e=%x link=%x level=%x etype=%x flags=%x proc=%x ptype=%x root=%x xyz=%.3f,%.3f,%.3f init=%x\n",
      aid,e,l,rd(m,ee+l+16),t,rd(m,ee+l+56),pr,procType,root,
      xyz[0]/4096.,xyz[1]/4096.,xyz[2]/4096.,
      rope>0x10000&&rope<0x3fffe00?rd(m,ee+rope+0x48):0);

    if(root>0x10000 && root<0x3fff000) {
     uint32_t g=rd(m,ee+root+0x9c);
     fprintf(stderr,"QA ROPE ROOT aid=%u tag=%x group=%x skel=%x draw=%x tune=%x\n",aid,rd(m,ee+root-4),g,rd(m,ee+pr+0x74),rd(m,ee+pr+0x78),rd(m,ee+pr+0xe4));
     if(g>0x10000 && g<0x3fff000) {
      fprintf(stderr,"QA ROPE GROUP tag=%x words",rd(m,ee+g-4));
      for(unsigned j=0;j<=0x58;j+=4)fprintf(stderr," %x:%x",j,rd(m,ee+g+j));
      fprintf(stderr,"\n");
      uint32_t count=rd(m,ee+g+0x44),cap=rd(m,ee+g+0x48);
      if(count>0&&count<=cap&&cap<=32){
       for(unsigned j=0;j<count;j++){
        uint32_t p=rd(m,ee+g+0x4c+j*4);
        if(p<0x10000||p>0x3fff000)continue;
        fprintf(stderr,"QA ROPE PRIM i=%u tag=%x words",j,rd(m,ee+p-4));
        for(unsigned k=0;k<=0x60;k+=4)fprintf(stderr," %x:%x",k,rd(m,ee+p+k));
        fprintf(stderr,"\n");
       }
      }
     }
    }
    if(t>=0x100000&&t<0x150000) {
     fprintf(stderr,"QA ROPE ACTUALTYPE aid=%u tag=%x header=",aid,rd(m,ee+t-4));
     for(unsigned q=0;q<16;q+=4)fprintf(stderr,"%x/",rd(m,ee+t+q));
     fprintf(stderr," methods=");
     for(unsigned q=0;q<128;q++){
      uint32_t g=rd(m,ee+t+16+q*4);uint32_t addr=ee+g;
      if(q<5||addr==0x2d1268||addr==0x2d0db8||addr==0x2d0af8)fprintf(stderr,"%u:%x,",q,addr);
     }
     fprintf(stderr,"\n");
    }
   }
   fprintf(stderr,"QA ROPE SCAN DONE frame=%u\n",step);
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
   if(ee==0x0816c000){
    uint32_t vil=0x65e34, bea=0x65404;
    fprintf(stderr,"QA BOUNDARY WITNESS frame=%u main=%u boundary=%u hook=%u loadtype=%x allocator=%x launch=%x\n",
       step,rd(m,0xae2f00),rd(m,0xae2f04),rd(m,0xae2f08),rd(m,ee+0x31c8),rd(m,ee+0x33e0),rd(m,ee+0x9518));
    uint32_t group=rd(m,ee+0x1a38), ls=rd(m,ee+0x1a28), bt=rd(m,ee+0x3200), bl=rd(m,ee+0x31a0);
    if(bl>=0x10000&&bl<0x3fffe00) {
       fprintf(stderr,"QA BOUNDARY OBJECT frame=%u tag=%x obj=%x nfg=%x top=%x bottom=%x tri=%x next=%x f=%x,%x,%x b=%x,%x,%x points=",step,rd(m,ee+bl-4),bl,rd(m,ee+bl),rd(m,ee+bl+4),rd(m,ee+bl+8),rd(m,ee+bl+12),rd(m,ee+bl+16),rd(m,ee+bl+20),rd(m,ee+bl+24),rd(m,ee+bl+28),rd(m,ee+bl+32),rd(m,ee+bl+36),rd(m,ee+bl+40));
       for(unsigned i=0;i<4;i++)fprintf(stderr,"%x/%x/%x,",rd(m,ee+bl+60+i*16),rd(m,ee+bl+68+i*16),rd(m,ee+bl+72+i*16));
       fprintf(stderr,"\n");
    }
    uint32_t vals[9]; int k=0;
    for(uint32_t sym=0x4aa0;sym<=0x4ab8;sym+=8) vals[k++]=rd(m,ee+sym);
    vals[k++]=rd(m,ee+0x6af8);
    for(uint32_t sym=0x1a28;sym<=0x1a38;sym+=16) vals[k++]=rd(m,ee+sym);
    vals[k++]=bt;vals[k]=bl;
    fprintf(stderr,"QA BOUNDARY CONTROL frame=%u sym=%x,%x,%x,%x,%x group=%x flag=%x load=%x d0=%x,%x d1=%x,%x vectors=%x list=%x\n",step,
      vals[0],vals[1],vals[2],vals[3],vals[4],group,rd(m,ee+group+16),ls,rd(m,ee+ls),rd(m,ee+ls+4),rd(m,ee+ls+16),rd(m,ee+ls+20),bt,bl);
    if(bt>0x10000&&bt<0x3fff000){
      float xyz[12];
      for(unsigned j=0;j<12;j++){uint32_t v=rd(m,ee+bt+4*j);memcpy(&xyz[j],&v,4);}
      fprintf(stderr,"QA BOUNDARY TARGET frame=%u P=%.4f,%.4f,%.4f C=%.4f,%.4f,%.4f\n",step,
       xyz[4]/4096.,xyz[5]/4096.,xyz[6]/4096.,xyz[0]/4096.,xyz[1]/4096.,xyz[2]/4096.);
    }
    fprintf(stderr,"QA LIVE LEVELS frame=%u VI1=%x,%x,%x,%x,%x,%x,%x BEA=%x,%x,%x,%x,%x,%x,%x\n",step,
        rd(m,ee+vil),rd(m,ee+vil+16),rd(m,ee+vil+20),rd(m,ee+vil+0x168),rd(m,ee+vil+0x16c),rd(m,ee+vil+0x170),rd(m,ee+vil+0x174),
        rd(m,ee+bea),rd(m,ee+bea+16),rd(m,ee+bea+20),rd(m,ee+bea+0x168),rd(m,ee+bea+0x16c),rd(m,ee+bea+0x170),rd(m,ee+bea+0x174));
   }
   continue;
  }
  if(line[0]=='f'){
   void *sys=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t (*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!sys||!memory||!rd)continue;
   void *m=memory(sys);
   uint32_t ee=rd(m,0x6cac44),cam=ee+0x67d2c4;
   if(ee!=0x0816c000)continue;
   float s[16],n[16];
   for(int i=0;i<16;i++){uint32_t a=rd(m,cam+0x1ec+4*i), b=rd(m,cam+0x1ac+4*i);
    memcpy(&s[i],&a,4);memcpy(&n[i],&b,4);}
   fprintf(stderr,"QA BEACH CONTROL frame=%u sm=%.5f,%.5f,%.5f,%.5f,%.5f,%.5f ns=%.5f,%.5f,%.5f,%.5f,%.5f,%.5f\n",
    step,s[0],s[2],s[8],s[10],s[3],s[11],n[0],n[2],n[8],n[10],n[3],n[11]);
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
  if(line[0]=='j'){
   forced=1;((void(*)(void))retro_run)();step++;fprintf(stderr,"QA CAPTURE frame %u\n",step-1);continue;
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
  forced=ticks>=190 || mask;((void(*)(void))retro_run)();step++;fprintf(stderr,"QA AUDIO WINDOW frame=%u samples=%llu nonzero=%llu energy=%llu\n",step, (unsigned long long)(audio_frames-n0), (unsigned long long)(audio_nonzero-hit0), (unsigned long long)(audio_energy-e0));
  fprintf(stderr,"QA READY frame %u\n",step);
 }
 fclose(control);
 fprintf(stderr,"QA AUDIO frames=%llu nonzero=%llu fullscale=%llu\n",
         (unsigned long long)audio_frames,(unsigned long long)audio_nonzero,(unsigned long long)audio_clip);
 fprintf(stderr,"QA END frames displayed %u\n",seen);CALL(retro_unload_game);CALL(retro_deinit);qa_egl_close();return 0;
}
