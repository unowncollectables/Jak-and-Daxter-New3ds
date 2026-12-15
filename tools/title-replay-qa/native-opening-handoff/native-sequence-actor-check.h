#include <stdbool.h>
#include <stdint.h>
/* Compiled ARM function offsets are relative to the guest base and lie
 * outside GOAL data space. They are not guest function objects. Admit
 * only an exact stock sequence class and its already-bound entry point.
 * All other actors keep the original valid? check. */
static inline bool source_sequence_actor_exact(uint32_t type,uint32_t fn,
                                                uint32_t b,uint32_t b_init,
                                                uint32_t c,uint32_t c_init)
{
    return type!=0u&&fn!=0u&&((type==b&&fn==b_init)||(type==c&&fn==c_init));
}
