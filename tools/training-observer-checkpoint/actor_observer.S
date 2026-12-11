/* Exact B250 experimental landmark observer. The old array is 44 u32s,
   but six address calculations index 25 actor/flags pairs. Move all
   accesses to a separate 50-word zeroed region; don't alter actor state,
   save flags, diagnostic counters, or the original control flow. */
.syntax unified
.arch armv6k
.arm
.section .text
.set observer_array,0x93a080
.macro redirect dst,idx,shift,resume
    push {r12}
    ldr r12,=observer_array-0x470
    add \dst,r12,\idx,lsl #\shift
    pop {r12}
    ldr pc,=\resume
.endm
.global observer_redirects
observer_redirects:
    redirect r0,r0,2,0x48bcfc
    redirect r3,r3,0,0x48bd08
    redirect r3,r3,3,0x48bdf8
    redirect r3,r2,2,0x48be08
    redirect r0,r0,2,0x48c3c0
    redirect r3,r3,0,0x48c3cc
.ltorg
