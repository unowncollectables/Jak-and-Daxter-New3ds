#include <assert.h>
#include <stdalign.h>
#include <string.h>
#define HOST_TEST
#include "live_scene_router.c"
alignas(4) unsigned char test_context[0x700];
struct scene_slots test_slots;
uint32_t warp_seen, *program_ee;
static uint32_t ee[0x67000 / 4];

static void stage(unsigned at,unsigned name,unsigned display) {
    ee[at/4]=name; ee[(at+16)/4]=0x1c48; ee[(at+0x174)/4]=display;
}
int main(void) {
    uint32_t *h=(void *)test_context;
    program_ee=ee;
    stage(0x65404,0x2af8,0x3430); /* Training at same pointer as Beach. */
    stage(0x65e34,0x2d98,0x3430);
    assert(!select_play_scene(0x65404));
    assert(!select_play_scene(0x65e34)); /* Title/no real gameplay. */
    warp_seen=1;
    assert(select_play_scene(0x65e34)==test_context);
    assert(test_slots.active==VILLAGE && !h[0]);
    for(unsigned i=0;i<HEADER_WORDS;i++)h[i]=0x100+i;
    test_context[1729]=1; test_context[465]=1; test_context[476]=23;
    stage(0x65404,0x2dc0,0x1000);
    assert(!select_play_scene(0x65404)); /* Resident but not displayed. */
    assert(h[0]==0x100);
    stage(0x65404,0x2dc0,0x3430);
    assert(select_play_scene(0x65404)==test_context);
    assert(test_slots.active==BEACH && test_slots.parked[7]==0x107);
    assert(!h[0] && !test_context[1729] && !test_context[465]);
    for(unsigned i=0;i<HEADER_WORDS;i++)h[i]=0x200+i;
    test_context[1729]=1; test_context[465]=1;
    assert(select_play_scene(0x65404)==test_context && h[7]==0x207);
    assert(select_play_scene(0x65e34)==test_context && h[7]==0x107);
    assert(select_play_scene(0x65404)==test_context && h[7]==0x207);
    assert(test_context[1729]&&test_context[465]&&test_context[476]==23);
    memset(&test_slots,0,sizeof(test_slots)); memset(test_context,0,sizeof(test_context));
    warp_seen=0; ee[(0x653a4+36)/4]=0x1008;
    assert(select_play_scene(0x65404)==test_context); /* Cold native continue. */
    ee[(0x65404+16)/4]=0x3370;
    assert(!select_play_scene(0x65404)); /* Stage only loaded, not active. */
    assert(!select_play_scene(0x1002b));
}
