#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <time.h>
#include "gkmanifest.h"
#include "gk-native-name-index.h"

static uint16_t slots[16384];
static void check(const char *const *names,unsigned n,const char *tag)
{
    assert(gk_name_build(names,n,slots,16384));
    for(unsigned i=0;i<n;++i)
        assert(gk_name_find(names[i],names,n,slots,16384)==gk_name_find(names[i],names,n,NULL,0));
    char miss[128];
    for(unsigned i=0;i<5000;++i){
        snprintf(miss,sizeof miss,"test-unknown-%u-p",i);
        assert(gk_name_find(miss,names,n,slots,16384)==-1);
    }
    printf("%s: %u identical name/first-slot results, plus 5000 miss cases\n",tag,n);
}
static double tick(void)
{
    struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
    return (double)t.tv_sec+(double)t.tv_nsec*1.e-9;
}
int main(void)
{
    static const char *const dupe[]={"a","b","a","Z","z"};
    check(dupe,5,"duplicate and case");
    assert(gk_name_find("a",dupe,5,slots,16384)==0);
    assert(!gk_name_build(dupe,5,slots,7));
    check(gk_sym_names,GK_SYM_COUNT,"symbols");
    check(gk_func1_names,GK_FUNC1_COUNT,"secondary functions");
    check(gk_type_names,GK_TYPE_COUNT,"types");
    check(gk_func_names,GK_FUNC_COUNT,"compiled functions");
    for(unsigned j=0;j<2;++j){
        unsigned sum=0;double t=tick();
        for(unsigned i=0;i<250000;++i){
            const char *name=i%17?gk_func_names[((uint32_t)i*257u)%GK_FUNC_COUNT]:"__unknown__";
            sum+=(unsigned)(gk_name_find(name,gk_func_names,GK_FUNC_COUNT,j?slots:NULL,16384)+1);
        }
        printf("%s repeated function lookups: checksum=%u CPU wall=%.4fs\n",j?"indexed":"linear",sum,tick()-t);
    }
}
