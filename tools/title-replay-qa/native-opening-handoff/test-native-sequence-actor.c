#include "native-sequence-actor-check.h"
#include <assert.h>
int main(void)
{
    const uint32_t b=0x1000,c=0x1210,bfn=0xf834ab00,cfn=0xf834ac00;
    assert(source_sequence_actor_exact(b,bfn,b,bfn,c,cfn));
    assert(source_sequence_actor_exact(c,cfn,b,bfn,c,cfn));
    assert(!source_sequence_actor_exact(b,cfn,b,bfn,c,cfn));
    assert(!source_sequence_actor_exact(c,bfn,b,bfn,c,cfn));
    assert(!source_sequence_actor_exact(b,bfn+4,b,bfn,c,cfn));
    assert(!source_sequence_actor_exact(0,bfn,0,bfn,c,cfn));
    assert(!source_sequence_actor_exact(b,0,b,0,c,cfn));
    assert(!source_sequence_actor_exact(0x1420,bfn,b,bfn,c,cfn));
}
