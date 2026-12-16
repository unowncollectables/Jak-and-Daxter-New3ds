#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <time.h>
#include "gk-name-index.h"
#include "gkmanifest.h"

static void exercise(const char *label, const char *const *names, size_t n) {
    uint16_t table[2*n+1];
    const size_t cap=sizeof table/sizeof *table;
    assert(gk_name_index_build(names,n,table,cap));
    uint64_t probe[2]={0}, ns[2]={0};
    for(int use=0;use<=1;++use){
        struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
        for(unsigned pass=0;pass<6u;++pass) for(size_t i=0;i<n;++i){
            const int index=gk_name_index_lookup(names,n,table,cap,use,names[i]);
            assert(index>=0&&(size_t)index<=i);
            assert(strcmp(names[index],names[i])==0);
            probe[use]=probe[use]*31u+(unsigned)index;
        }
        clock_gettime(CLOCK_MONOTONIC,&b);
        ns[use]=(uint64_t)((b.tv_sec-a.tv_sec)*1000000000ll + b.tv_nsec-a.tv_nsec);
    }
    assert(probe[0]==probe[1]);
    for(size_t i=0;i<n;++i){
        char key[256];
        assert(snprintf(key,sizeof key,"%s-probe-missing",names[i])<(int)sizeof key);
        assert(gk_name_index_lookup(names,n,table,cap,1,key)==gk_name_linear(names,n,key));
    }
    printf("%s n=%zu matched exact ordinals, six full passes: %.3f → %.3f ms\n",
           label,n,(double)ns[0]/1e6,(double)ns[1]/1e6);
}
int main(void){
    static const char *const duplicate[]={"same","other","same","","last"};
    exercise("duplicates and empty key",duplicate,sizeof duplicate/sizeof*duplicate);
    exercise("symbols",gk_sym_names,GK_SYM_COUNT);
    exercise("functions",gk_func_names,GK_FUNC_COUNT);
    exercise("types",gk_type_names,GK_TYPE_COUNT);
    exercise("empty secondary functions",gk_func1_names,GK_FUNC1_COUNT);
}
