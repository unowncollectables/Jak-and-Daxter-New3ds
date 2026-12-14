/* Two mutually exclusive live render banks, one game simulation and actor rig.
   The 32-byte header is the native terrain loader's owning mesh/texture handle.
   Never destroy or alias a live GPU handle while changing scenes. A parked
   header stays resident, while all non-terrain runtime data stays in context. */
#include <stdint.h>

enum { NONE, VILLAGE, BEACH, HEADER_WORDS=8 };
struct scene_slots {
    uint32_t parked[HEADER_WORDS];
    uint32_t active;
    unsigned char attempted;
    unsigned char ready;
};
_Static_assert(sizeof(struct scene_slots)==40,"reserved scene slot size");

#ifdef HOST_TEST
uint32_t *program_ee;
extern unsigned char test_context[0x700];
extern struct scene_slots test_slots;
extern uint32_t warp_seen;
#define CTX test_context
#define SLOTS (&test_slots)
#define EE program_ee
#define WARP_SEEN warp_seen
#else
#define CTX ((unsigned char *)0x93a400)
#define SLOTS ((struct scene_slots *)0xae2eb0)
#define EE (*(uint32_t *volatile *)0x6cac44)
#define WARP_SEEN (*(uint32_t volatile *)0x93a1b0)
#endif

/* Called only from the normal gameplay renderer. Verify the original named
   level as well as the level object: the original reuses level storage. */
void *select_play_scene(uint32_t level) {
    unsigned scene;
    uint32_t *ee=EE;
    if (!ee) return 0;
    if (level==0x65e34 && ee[level/4]==0x2d98) scene=VILLAGE;
    else if (level==0x65404 && ee[level/4]==0x2dc0) scene=BEACH;
    else return 0;
    if (ee[(level+16)/4]!=0x1c48) return 0;
    if (ee[(level+0x174)/4]==0x1000) return 0;
    /* No change to gameplay or title routing. The real Training warp is
       still accepted; a genuinely active save-loaded level also works. */
    if (WARP_SEEN!=1 && ee[(0x653a4+36)/4]!=0x1008) return 0;
    struct scene_slots *s=SLOTS;
    unsigned old=s->active;
    if (old>BEACH) return 0;
    if (old && old!=scene) {
        uint32_t *front=(uint32_t *)(void *)CTX;
        for (unsigned i=0;i<HEADER_WORDS;i++) {
            uint32_t saved=front[i];
            front[i]=s->parked[i];
            s->parked[i]=saved;
        }
        unsigned char tmp=CTX[1729]; CTX[1729]=s->attempted; s->attempted=tmp;
        tmp=CTX[465]; CTX[465]=s->ready; s->ready=tmp;
    }
    s->active=scene;
    return CTX;
}
