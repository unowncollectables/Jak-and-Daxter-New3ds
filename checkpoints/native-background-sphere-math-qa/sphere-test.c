#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <limits.h>
#include <time.h>
static uint32_t seed=0x68c8e93du;
static uint32_t rng(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static __attribute__((noinline)) bool old(const int32_t lo[3],const int32_t hi[3], const float s[4]){
  if(!isfinite(s[3])||s[3]<0)return false;
  float dist2=0;
  for(unsigned j=0;j<3;++j){
    if(!isfinite(s[j]))return false;
    const float d=fmaxf((float)lo[j]-s[j],s[j]-(float)hi[j]);
    if(d>0)dist2+=d*d;
  }
  return dist2<=s[3]*s[3];
}
static __attribute__((noinline)) bool candidate(const float lo[3],const float hi[3], const float s[4]){
  if(!isfinite(s[3])||s[3]<0)return false;
  float dist2=0;
  for(unsigned j=0;j<3;++j){
    if(!isfinite(s[j]))return false;
    const float a=lo[j]-s[j],b=s[j]-hi[j];
    const float d=a>b?a:b;
    if(d>0)dist2+=d*d;
  }
  return dist2<=s[3]*s[3];
}
static void check(unsigned rounds,unsigned* hits){
  for(unsigned n=0;n<rounds;++n){
    int32_t lo[3],hi[3];float lf[3],hf[3],s[4];
    for(unsigned j=0;j<3;++j){
      int32_t a=(int32_t)rng(),b=(int32_t)rng();
      if(n%3==0){a%=100000;b%=100000;}
      lo[j]=a<b?a:b;hi[j]=a>b?a:b;
      lf[j]=(float)lo[j];hf[j]=(float)hi[j];
    }
    for(unsigned j=0;j<4;++j){
      const uint32_t bits=rng();
      if(n%3==1)memcpy(s+j,&bits,4);
      else if(n%3==2)s[j]=(float)(int32_t)bits;
      else s[j]=(float)((int32_t)bits%150000);
    }
    if(n%13==0)s[n%4]=-0.f;
    if(n%17==0)s[3]=fabsf(s[3]);
    if(n%19==0)s[n%3]=lf[n%3];
    const bool a=old(lo,hi,s),b=candidate(lf,hf,s);
    assert(a==b);*hits+=b;
  }
}
int main(void){
  unsigned hits=0;check(2621440,&hits);
  printf("2,621,440 paired finite/exceptions/tangent decisions matched; hits=%u\n",hits);
}
