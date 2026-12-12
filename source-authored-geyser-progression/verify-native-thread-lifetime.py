#!/usr/bin/env python3
"""Build the exact changed native C policy under an isolated fake GOAL heap."""
import subprocess,sys
from pathlib import Path
from tempfile import TemporaryDirectory
native=Path(sys.argv[1]).read_text()
a=native.index('static bool gt_valid_word')
b=native.index('static void gt_entry(gt_rec* r);',a)
fragment=native[a:b]
front=r'''
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define GK_EE_SIZE (64u*1024u*1024u)
#define GT_STACK 64u
#define TH_PROCESS 4u
#define PR_STATUS 32u
#define PR_PID 36u
#define GT_MAX 64
typedef struct {uint32_t thread,pp,owner_pid; int running,live; uint8_t *stack;} gt_rec;
static gt_rec gt_recs[GT_MAX],*gt_stack[32];
static int gt_depth;
static uint32_t mem[GK_EE_SIZE/4u];
static uint32_t ee32(uint32_t o){ assert(o<GK_EE_SIZE&&!(o&3u)); return mem[o/4u]; }
static void wr(uint32_t o,uint32_t x){mem[o/4u]=x;}
static void gk_logf(const char *f,...){(void)f;}
static uint32_t gk_symoff(const char *n){assert(!strcmp(n,"dead"));return 0x1418u;}
static void *memalign(size_t alignment,size_t size){(void)alignment;return malloc(size);}
'''
back=r'''
int main(void){
    for(unsigned i=0;i<GT_MAX;++i){
        const unsigned p=0x10000u+128u*i,t=0x20000u+128u*i;
        gt_recs[i]=(gt_rec){t,p,1u+i,0,1,NULL};
        wr(t+TH_PROCESS,p); wr(p+PR_PID,i+1u);wr(p+PR_STATUS,0x1d58);
        assert(!gt_stale_record(gt_recs+i));
    }
    assert(!gt_find(0x31000u));
    wr(gt_recs[63].pp+PR_PID,0);wr(gt_recs[63].pp+PR_STATUS,0x1418u);
    gt_recs[63].running=1;assert(!gt_find(0x31000u));
    gt_recs[63].running=0;
    assert(gt_find(0x31000u)==gt_recs+63);
    assert(gt_recs[63].thread==0x31000u&&!gt_recs[63].live);
    for(unsigned i=0;i<4;++i){
        gt_recs[i].running=gt_recs[i].live=1;
        gt_stack[i]=gt_recs+i;
    }
    gt_depth=4; gt_abandon_to_depth(2);
    assert(gt_depth==2&&gt_recs[0].running&&gt_recs[1].live);
    assert(!gt_recs[2].running&&!gt_recs[2].live&&!gt_stack[2]&&!gt_stack[3]);
    assert(gt_find(gt_recs[2].thread)==gt_recs+2);
    // A recycled PID is retired only when the process still belongs to
    // the same original thread and the older owner has a real PID.
    const unsigned p=gt_recs[7].pp,t=gt_recs[7].thread;
    wr(p+PR_PID,900u); assert(gt_stale_record(gt_recs+7));
    wr(t+TH_PROCESS,p+128); assert(!gt_stale_record(gt_recs+7));
    wr(t+TH_PROCESS,p); gt_recs[7].owner_pid=0;assert(!gt_stale_record(gt_recs+7));
    gt_recs[7].pp=0xfffffffcu;assert(!gt_stale_record(gt_recs+7));
    free(gt_recs[63].stack);
    return 0;
}
'''
with TemporaryDirectory(prefix='jak-thread-fixture-') as d:
    p=Path(d)
    (p/'test.c').write_text(front+fragment+back)
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror',str(p/'test.c'),'-o',str(p/'test')],check=True)
    subprocess.run([str(p/'test')],check=True)
print('Native C fixture passed: retain active/unknown contexts, reclaim retired/reused slots and unwind abandoned children.')
