#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define GK_EE_SIZE (1u<<20)
static uint8_t ee[GK_EE_SIZE],*const gk_ee_base=ee;
static unsigned opens,reads;
static unsigned variant;
static FILE *str_open_file(const char *name)
{
    ++opens;
    if(variant==1&&strcmp(name,"NDINTRO.STR")==0)return NULL;
    FILE *f=tmpfile();assert(f);
    unsigned char index[512]={0}, data[2048];
    index[0]=1; index[4]=(variant==3 ? 255 : 2);
    index[256]=7; index[260]=100;
    if(variant==2){assert(fwrite(index,1,33,f)==33);rewind(f);return f;}
    if(variant==4){assert(fseek(f,2*1024*1024,SEEK_SET)==0);assert(fputc(0,f)!=EOF);rewind(f);return f;}
    assert(fwrite(index,1,sizeof index,f)==sizeof index);
    assert(fseek(f,2048,SEEK_SET)==0);
    for(unsigned i=0;i<sizeof data;++i)data[i]=(uint8_t)(i*17u);
    assert(fwrite(data,1,sizeof data,f)==sizeof data);
    assert(fwrite(data,1,100,f)==100);
    rewind(f);return f;
}
static int read_to_host(FILE *f,uint8_t *p,size_t n){
    ++reads;
    if(variant==5) return -1;
    return fread(p,1,n,f)==n?0:-1;
}
#include "startup-str-prime.inc"
int main(void){
    assert(gk_startup_str_prime()==2&&opens==2&&reads==2);
    assert(gk_startup_str_prime()==2&&opens==2&&reads==2);
    for(unsigned j=0;j<1200;++j){
        uint32_t n=UINT32_MAX;
        const unsigned chunk=j%2;
        assert(gk_startup_str_read(j%3?"NDINTRO.STR":"LOINTRO.STR",chunk,16,100,&n));
        assert(n==(chunk?100u:7u));
        for(unsigned i=0;i<n;++i)assert(ee[16+i]==(uint8_t)(i*17u));
    }
    uint32_t n=UINT32_MAX;
    assert(!gk_startup_str_read("SAISD1.STR",0,16,100,&n)&&n==UINT32_MAX);
    assert(gk_startup_str_read("NDINTRO.STR",0,GK_EE_SIZE-6,100,&n)&&n==0);
    assert(gk_startup_str_read("NDINTRO.STR",0,16,6,&n)&&n==0);
    assert(gk_startup_str_read("NDINTRO.STR",64,16,100,&n)&&n==0);
    assert(gk_startup_str_read("NDINTRO.STR",2,16,100,&n)&&n==0);
    assert(opens==2&&reads==2);
    gk_startup_str_clear();
    for(variant=1;variant<=5;++variant){
        assert(gk_startup_str_prime()==(variant==1?1u:0u));
        assert(!gk_startup_str_read("NDINTRO.STR",0,16,100,&n));
        gk_startup_str_clear();
    }
    gk_startup_str_clear();
    puts("1200 byte-exact startup reads; no file calls during playback; five fallback cases passed");
}
