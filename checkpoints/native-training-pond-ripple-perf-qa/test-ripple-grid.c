#include "gk-training-ripple.h"
#include <stdio.h>
#include <assert.h>
static float direct(unsigned i,uint16_t t,float x,float z){
 const GktWave *w=gkt_training_pond+i;
 return cosf(gkt_turn((float)t+4096.f*(w->xdiv*x+w->zdiv*z)));
}
int main(int argc,char**argv){
 assert(argc==2);
 FILE *f=fopen(argv[1],"rb"); assert(f);
 float point[2]; unsigned grounds=0,samples=0;
 float max_error=0.f, peak=0.f; unsigned out=0, above=0, large_error=0;
 const GktRippleGrid g={-262144.f,-131072.f,8192.f,0.f};
 while(fread(point,sizeof point,1,f)==1){
  ++grounds;
  float lx=(point[0]+1240.f)*4096.f,lz=(point[1]-936.f)*4096.f;
  float x=(lx-g.xbase)/g.step,z=(lz-g.zbase)/g.step;
  float ix=truncf(x),iz=truncf(z),tx=x-ix,tz=z-iz;
  out+=(x<0.f||z<0.f);
  const GktRippleBasis prep=gkt_make_basis(g,lx,lz);
  for(unsigned time=0;time<777;time+=13){
   float value=0,si[3],co[3];
   for(unsigned i=0;i<3;++i){
    const uint16_t t=gkt_advance_phase(0,gkt_training_pond+i,(float)time);
    si[i]=sinf(gkt_turn(t));co[i]=cosf(gkt_turn(t));
    const float a=gkt_lerp(direct(i,t,ix,iz),direct(i,t,ix+1.f,iz),tx);
    const float b=gkt_lerp(direct(i,t,ix,iz+1.f),direct(i,t,ix+1.f,iz+1.f),tx);
    value+=gkt_training_pond[i].scale*gkt_lerp(a,b,tz);
   }
   const float ground=gkt_pond_height(&prep,si,co,.75f);
   const float error=fabsf(ground-value*.75f/128.f);
   above+=fabsf(ground)>.75f*100.f/128.f+1e-5f;
   large_error+=error>=1e-5f;
   if(fabsf(ground)>peak)peak=fabsf(ground);
   if(error>max_error)max_error=error;
   ++samples;
  }
 }
 fclose(f);assert(grounds==1271 && samples==76260 && large_error==0 && peak<.65f);
 printf("%u outside grid, %u over nominal amplitude, %u over numerical tolerance, peak %.9g m\n",out,above,large_error,peak);
 printf("%u mesh vertices, %u paired height samples, worst absolute error %.9g m\n",grounds,samples,max_error);
}
