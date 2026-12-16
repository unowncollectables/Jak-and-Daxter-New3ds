#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "gk-guest-memmove.h"
int main(void)
{
    uint8_t actual[16384], desired[sizeof actual], previous[sizeof actual];
    const uint32_t sizes[]={0,1,15,16,2559,2560,3072,4096,8192};
    for(unsigned i=0;i<sizeof sizes/sizeof sizes[0];++i)
      for(unsigned direction=0;direction<4;++direction){
        for(size_t k=0;k<sizeof actual;++k)actual[k]=desired[k]=(uint8_t)(k^k/257);
        uint32_t dst=direction==0?1024:direction==1?1300:direction==2?5024:0;
        uint32_t src=direction==0?1300:direction==1?1024:direction==2?5024:8000;
        uint32_t size=sizes[i];
        memmove(desired+dst,desired+src,size);
        assert(gk_guest_memmove(actual,sizeof actual,dst,src,size));
        assert(!memcmp(actual,desired,sizeof actual));
      }
    memcpy(previous,actual,sizeof actual);
    assert(!gk_guest_memmove(actual,sizeof actual,1,UINT32_MAX,1));
    assert(!gk_guest_memmove(actual,sizeof actual,UINT32_MAX,1,1));
    assert(!gk_guest_memmove(actual,sizeof actual,0,1,UINT32_MAX));
    assert(!gk_guest_memmove(actual,sizeof actual,sizeof actual-1,0,2));
    assert(!memcmp(previous,actual,sizeof actual));
    assert(!gk_guest_memmove(NULL,sizeof actual,0,1,1));
    assert(gk_guest_memmove(NULL,0,0,0,0));
    puts("Native guest memmove: 36 exact writes; rejection leaves all bytes untouched.");
}
