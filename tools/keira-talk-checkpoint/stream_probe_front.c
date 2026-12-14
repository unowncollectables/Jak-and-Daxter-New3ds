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
#include "actor_offsets.h"
#include "probe_generated.h"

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
 const char *reload=getenv("JAK_PRIVATE_LOAD");if(reload&&*reload) snprintf(path,sizeof path,"%s",reload);else snprintf(path,sizeof path,"%s/load.state",dir);FILE*load=fopen(path,"rb");
 if(load){fseek(load,0,SEEK_END);long n=ftell(load);rewind(load);void*b=n>0?malloc(n):NULL;bool ok=b&&fread(b,1,n,load)==(size_t)n&&((bool(*)(const void*,size_t))retro_unserialize)(b,n);free(b);fclose(load);fprintf(stderr,"QA RESTORE %d\n",ok);if(!ok)return 5;}

 void *qa_system=dlsym(lib,"_ZN4Core6System10s_instanceE");
 void *(*qa_memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
 uint32_t(*qa_rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
 void(*qa_wr)(void*,uint32_t,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem7Write32Ejj");
 if(!qa_system||!qa_memory||!qa_rd||!qa_wr)return 12;
 void *qa_m=qa_memory(qa_system);
 if(qa_rd(qa_m,0x4b2bd8)!=0xeb03cb48u||qa_rd(qa_m,0x6cac44)!=0x0816c000u)return 13;
 for(size_t i=0;i<sizeof qa_ops/sizeof qa_ops[0];++i)
     if(qa_rd(qa_m,0x5a5c00+4*i))return 14;
 for(unsigned i=0;i<8;i++)if(qa_rd(qa_m,0xae2900+4*i))return 15;
 for(size_t i=0;i<sizeof qa_ops/sizeof qa_ops[0];++i)qa_wr(qa_m,0x5a5c00+4*i,qa_ops[i]);
 if(qa_rd(qa_m,0x21d234)!=0xea0b834du)return 17;
 qa_wr(qa_m,0x21d234,QA_ASSISTANT_GATE);
 if(qa_rd(qa_m,0x4988a0)!=0xebffd55cu)return 18;
 for(unsigned i=0;i<5;i++)if(qa_rd(qa_m,0xae2930+4*i))return 19;
 qa_wr(qa_m,0x4988a0,QA_STREAM_GATE);
 qa_wr(qa_m,0x4b2bd8,0xeb03cc08u);
 if(qa_rd(qa_m,0x4b2bd8)!=0xeb03cc08u||qa_rd(qa_m,0x5a5c00)!=qa_ops[0])return 16;
 fprintf(stderr,"QA PROBE installed in disposable guest only\n");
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


  if(line[0]=='r'){
   unsigned cmd;
   if(sscanf(line,"r %u",&cmd)==1 && (cmd==2 || cmd==4) && qa_rd(qa_m,0xae2900)==0){
     for(unsigned i=1;i<8;i++)qa_wr(qa_m,0xae2900+4*i,0);
     qa_wr(qa_m,0xae2900,cmd);
     fprintf(stderr,"QA PROBE armed=%u\n",cmd);
   }
   continue;
  }
  if(line[0]=='o'){
   uint32_t d[8];for(unsigned i=0;i<8;i++)d[i]=qa_rd(qa_m,0xae2900+4*i);
   fprintf(stderr,"QA PROBE result pending=%u attempted=%u flags=%08x pvs=%02x method=%08x return=%08x actor=%08x fn=%08x\n",
    d[0],d[1],d[2],d[3],d[4],d[5],d[6],d[7]);continue;
  }

  if(line[0]=='j'){
    char filename[17]={0};
    for(unsigned n=0;n<4;n++){uint32_t word=qa_rd(qa_m,0xae2934+4*n);memcpy(filename+4*n,&word,4);}
    fprintf(stderr,"QA ASSISTANT STREAM chunk=%u file=%s\n",qa_rd(qa_m,0xae2930),filename);
    continue;
  }
  if(line[0]=='g'){
   const uint32_t ee=qa_rd(qa_m,0x6cac44),e=0x28f2094,l=0x2a39560;
   if(ee!=0x0816c000||qa_rd(qa_m,ee+e+44)!=15731||qa_rd(qa_m,ee+e+20)!=l||
      qa_rd(qa_m,ee+l+8)!=e||qa_rd(qa_m,ee+l+16)!=0x65e34)continue;
   const uint32_t pr=qa_rd(qa_m,ee+l+12);
   if(pr<0x10000||pr>0x3fff000||qa_rd(qa_m,ee+pr-4)!=0x10a710||qa_rd(qa_m,ee+pr+48)!=e)continue;
   const uint32_t root=qa_rd(qa_m,ee+pr+0x6c);
   if(root<0x10000||root>0x3fff000)continue;
   const uint32_t sp=qa_rd(qa_m,ee+root+0x9c);
   if(sp<0x10000||sp>0x3fff000||qa_rd(qa_m,ee+sp)!=root)continue;
   uint32_t ix=qa_rd(qa_m,ee+sp+8),a[4],x[4],b[4];
   for(unsigned j=0;j<4;j++){
      a[j]=qa_rd(qa_m,ee+sp+0xc+4*j);
      b[j]=qa_rd(qa_m,ee+sp+0x2c+4*j);
      x[j]=qa_rd(qa_m,ee+root+0xc+4*j);
   }
   fprintf(stderr,"QA SPHERE read ref=%08x ix=%08x world=%08x,%08x,%08x,%08x local=%08x,%08x,%08x,%08x root=%08x,%08x,%08x,%08x\n",
     sp,ix,a[0],a[1],a[2],a[3],b[0],b[1],b[2],b[3],x[0],x[1],x[2],x[3]);
   unsigned mode=0;
   if(sscanf(line,"g %u",&mode)==1&&(ix&255)==3&&b[0]==0&&b[1]==0&&b[2]==0&&b[3]==0x45800000&&
      (a[0]&0x7f800000)==0x7f800000&&(a[1]&0x7f800000)==0x7f800000&&(a[2]&0x7f800000)==0x7f800000&&
      (x[0]&0x7f800000)!=0x7f800000&&(x[1]&0x7f800000)!=0x7f800000&&(x[2]&0x7f800000)!=0x7f800000){
      if(mode==1||mode==2){
         qa_wr(qa_m,ee+sp+8,(ix&0xffffff00)|0xfe);
         if(mode==2){
            for(unsigned j=0;j<3;j++)qa_wr(qa_m,ee+sp+0xc+4*j,x[j]);
            qa_wr(qa_m,ee+sp+0x18,b[3]);
         }
         fprintf(stderr,"QA SPHERE applied disposable mode=%u\n",mode);
      }
   }
   continue;
  }
  if(line[0]=='a'){
   const uint32_t ee=qa_rd(qa_m,0x6cac44);
   for(unsigned i=0;i<2;++i){
     const uint32_t l=0x2a39520+0x40*i,p=qa_rd(qa_m,ee+l+12);
     if(p<0x10000||p>0x3fff000)continue;
     const uint32_t st=qa_rd(qa_m,ee+p+52);
     fprintf(stderr,"QA TALK role=%s frame=%u proc=%08x state=%08x root=%08x draw=%08x tasks=%08x",
       i?"keira":"sage",step,p,st,qa_rd(qa_m,ee+p+0x6c),qa_rd(qa_m,ee+p+0x74),qa_rd(qa_m,ee+p+0xac));
     for(unsigned k=0;k<0x38;k+=4)fprintf(stderr," s%02x=%08x",k,qa_rd(qa_m,ee+st+k));
     const uint32_t root=qa_rd(qa_m,ee+p+0x6c), tasks=qa_rd(qa_m,ee+p+0xac);
     if(root>0x10000&&root<0x3fff000){
       for(unsigned k=0;k<0x54;k+=4)fprintf(stderr," r%02x=%08x",k,qa_rd(qa_m,ee+root+k));
     }
     if(tasks>0x10000&&tasks<0x3fff000){
       const uint32_t a=qa_rd(qa_m,ee+tasks+4);
       fprintf(stderr," tc=%08x ta=%08x",qa_rd(qa_m,ee+tasks),a);
       if(a>0x10000&&a<0x3fff000){
         for(unsigned k=0;k<0x20;k+=4)fprintf(stderr," t%02x=%08x",k,qa_rd(qa_m,ee+a+k));
       }
     }
     for(unsigned k=0x104;k<0x174;k+=4)fprintf(stderr," p%02x=%08x",k,qa_rd(qa_m,ee+p+k));
     fputc('\n',stderr);
   }
   const uint32_t disp=qa_rd(qa_m,ee+0x11b8),lvl=qa_rd(qa_m,ee+0x1a38),game=qa_rd(qa_m,ee+0x1a30);
   const uint32_t h=qa_rd(qa_m,ee+game+0x12c), id=qa_rd(qa_m,ee+game+0x130);
   uint32_t oc=h>0x1000&&h<0x3ffff80?qa_rd(qa_m,ee+h):0;
   uint32_t ocid=oc>0x1000&&oc<0x3ffff80?qa_rd(qa_m,ee+oc+0x24):0;
   const uint32_t art=qa_rd(qa_m,ee+0x2a18),prog=qa_rd(qa_m,ee+0x2068);
   fprintf(stderr,"QA TETHER frame=%u display=%08x clock=%u level=%08x load=%08x game=%08x cam=%08x/%u proc=%08x/%u art=%08x progress=%08x\n",
     step,disp,qa_rd(qa_m,ee+disp+0x314),lvl,qa_rd(qa_m,ee+lvl+8),game,h,id,oc,ocid,art,prog);
   const uint32_t ap=qa_rd(qa_m,ee+0x2a39560+12), tp=qa_rd(qa_m,ee+0x2110);
   if(ap>0x10000&&ap<0x3fff000&&tp>0x10000&&tp<0x3fff000){
      uint32_t ar=qa_rd(qa_m,ee+ap+0x6c), tr=qa_rd(qa_m,ee+tp+0x6c), cs=qa_rd(qa_m,ee+ar+0x9c);
      if(cs>0x10000&&cs<0x3fff000){
        float target[3],sphere[3];
        for(unsigned i=0;i<3;i++){
          uint32_t a=qa_rd(qa_m,ee+tr+0xc+4*i),b=qa_rd(qa_m,ee+cs+0xc+4*i);
          memcpy(&target[i],&a,4);memcpy(&sphere[i],&b,4);
        }
        fprintf(stderr,"QA CONTACT frame=%u target=%.3f,%.3f,%.3f sphere=%.3f,%.3f,%.3f\n",
         step,target[0]/4096.,target[1]/4096.,target[2]/4096.,sphere[0]/4096.,sphere[1]/4096.,sphere[2]/4096.);
      }
   }
   fprintf(stderr,"QA KEIRA INPUT frame=%u",step);
   for(unsigned k=0;k<0x48;k+=4)fprintf(stderr," pad%02x=%08x",k,qa_rd(qa_m,ee+0x67c8c4+k));
   fputc('\n',stderr);
   continue;
  }
  if(line[0]=='k'){
   void *system=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t(*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!system||!memory||!rd)continue;
   void *mem=memory(system);
   uint32_t ee=rd(mem,0x6cac44);
   if(ee>=0x07000000&&ee<0x14000000){
    for(unsigned j=0;j<sizeof target_links/sizeof target_links[0];j++){
     const uint32_t id=target_links[j][0],e=target_links[j][1];
     if(rd(mem,ee+e+44)!=id){fprintf(stderr,"QA VILLAGE ENTITY AID=%u stale offset\n",id);continue;}
     const uint32_t l=rd(mem,ee+e+20);
     if(l<0x1000||l>0x3ffffc0||(l&15)||rd(mem,ee+l+8)!=e||rd(mem,ee+l+60)!=id||rd(mem,ee+l+16)!=0x65e34){
      fprintf(stderr,"QA VILLAGE ENTITY AID=%u not linked to current Village, link=%08x\n",id,l);continue;
     }
     uint32_t p=rd(mem,ee+l+12);
     const uint32_t mode=rd(mem,ee+0x65e34+16), flags=rd(mem,ee+l+56);
     uint32_t actor_type=rd(mem,ee+e+52),proc_state=0,actual=0,valid=0,level_flag=rd(mem,ee+0x65e34+44);
     if(p>=0x1000&&p<0x3ffff00&&(p&3)==0&&rd(mem,ee+p+48)==e){
         valid=1;actual=rd(mem,ee+p-4);proc_state=rd(mem,ee+p+52);
     }
     fprintf(stderr,"QA VILLAGE ENTITY AID=%u native-link=%08x process=%08x identity=%u type=%08x flags=%08x state=%08x actual=%08x level-status=%08x bsp=%08x\n",id,l,p,valid,actor_type,flags,proc_state,actual,mode,level_flag);
    }
   }
   continue;
  }
  if(line[0]=='s'){
   size_t n=((size_t(*)(void))retro_serialize_size)();void*b=n?malloc(n):NULL;bool ok=b&&((bool(*)(void*,size_t))retro_serialize)(b,n);
   if(ok){const char *out=getenv("JAK_PRIVATE_STATE");if(out&&*out)snprintf(path,sizeof path,"%s",out);else snprintf(path,sizeof path,"%s/play.state",dir);FILE*f=fopen(path,"wb");if(f){ok=fwrite(b,1,n,f)==n;fclose(f);}else ok=false;}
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
