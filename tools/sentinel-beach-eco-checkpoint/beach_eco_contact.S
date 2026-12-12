.syntax unified
.arch armv6k
.arm
.global select_genuine_beach_eco_contact
.section .text
/* Only select the Beach Eco from the existing real touching-list relay.
   Its caller already verifies both root shapes and both current primitives.
   No overlap, pickup, state, or save data is synthesized. */
select_genuine_beach_eco_contact:
    push {r0,r2}
    ldr ip,=17601
    ldr r0,=14465
    cmp r1,r0
    bne ret
    ldr r0,[r4,fp]
    ldr r2,=0x2dc0
    cmp r0,r2
    bne ret
    ldr r0,[r3,#-4]
    ldr r2,=0x11dc70
    cmp r0,r2
    bne ret
    ldr r0,[r3,#48]
    ldr r2,=0x1dee434
    cmp r0,r2
    bne ret
    ldr r0,=0x2a56130
    add r0,r0,r4
    ldr r2,[r0,#12]
    sub r0,r3,r4
    cmp r2,r0
    moveq ip,r1
ret:
    pop {r0,r2}
    bx lr
.ltorg
