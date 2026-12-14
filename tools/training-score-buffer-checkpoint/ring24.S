/* Exact emulator experiment: 24-slot original PCM ring.
   At the single native ring lookup, r3:r4 is the unwrapped block position.
   The stock renderer/timing path is unchanged outside the ring size.
   For UInt64 n, n mod 24 = low3(n) + 8 * ((n >> 3) mod 3). */
.syntax unified
.arch armv6k
.arm
.section .text
.global slot24
slot24:
    ldr ip,=0xaaaaaaab
    umull r0,r1,r3,ip
    mov r1,r1,lsr #1
    add r1,r1,r1,lsl #1
    sub r0,r3,r1              /* high word mod 3 */
    mov r3,r4,lsr #3
    umull r1,r2,r3,ip
    mov r2,r2,lsr #1
    add r2,r2,r2,lsl #1
    sub r3,r3,r2
    add r3,r3,r0,lsl #1       /* 2^29 mod 3 == 2 */
    cmp r3,#3
    subcs r3,r3,#3
    cmp r3,#3
    subcs r3,r3,#3
    and r4,r4,#7
    orr r4,r4,r3,lsl #3
    ldr pc,=0x46d724
.ltorg
