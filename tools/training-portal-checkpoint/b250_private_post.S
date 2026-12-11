/* Private emulator adapter for the EXACT retained Build 250 image only.
   No task writes, level changes, position changes, or draw-status writes.
   The original target-warp-out event handler owns hiding and the warp. */
.syntax unified
.arch armv6k
.arm
.section .text
.global b250_private_post
b250_private_post:
    push {r0-r12,lr}
    /* Check native player, state, and original state event identity. */
    ldr r4, =0x1110
    add r4, r4, r11
    ldr r4, [r10, r4]
    cmp r4, r9
    bne clear
    ldr r4, =0x03fffe00
    cmp r9, r4
    bhi clear
    cmp r9, #0x1000
    blo clear
    add r4, r10, r9
    ldr r5, [r4,#52]
    ldr r6, =0x625c4
    cmp r5,r6
    bne clear
    add r5,r5,r10
    ldr r6,[r5,#28]
    add r6,r6,r10
    ldr r5,=0x2bcd98
    cmp r5,r6
    bne clear
    /* Audit target->current-level and the original level's name. */
    ldr r5,[r4,#472]
    cmp r5,#0x1000
    blo clear
    ldr r6,=0x03fffff0
    cmp r5,r6
    bhi clear
    ldr r5,[r10,r5]
    ldr r6,=0x1af8
    add r6,r6,r11
    cmp r5,r6
    bne clear
    /* Scope to the real stock warp fade, owned by this drawable. */
    ldr r4,[r4,#116]
    cmp r4,#0x1000
    blo clear
    ldr r6,=0x03ffffac
    cmp r4,r6
    bhi clear
    add r5,r4,r10
    ldr r6,[r5,#84]
    cmp r6,r9
    bne clear
    ldr r6,[r5,#76]
    cmp r6,#0x29
    bne clear
    ldrb r6,[r5]
    tst r6,#2
    bne clear
    ldrb r6,[r5,#72]
    ldrb r7,[r5,#73]
    cmp r6,#1
    bls clear
    cmp r6,r7
    bhi clear
    /* Honor the original paused? implementation. */
    ldr r0,=0x17d8
    add r0,r0,r11
    ldr r0,[r10,r0]
    add r0,r0,r10
    tst r0,#3
    bne tail
    cmp r0,#0x100000
    blo tail
    ldr r12,=0x4fd8a8
    cmp r0,r12
    bhs tail
    blx r0
    cmp r0,r11
    bne tail
    /* Track one step per game clock and never double-step stock advances.
       The snapshot lives in an added zeroed page past the exact old BSS. */
    ldr r8,=0x93a000
    mov r0,#0x1b8
    add r0,r0,r11
    ldr r0,[r10,r0]
    cmp r0,#0x1000
    blo clear
    ldr r1,=0x03fffc00
    cmp r0,r1
    bhi clear
    add r0,r0,r10
    ldr r0,[r0,#780]
    ldr r1,[r8]
    cmp r1,r4
    ldreq r1,[r8,#4]
    cmpeq r1,r7
    bne observe
    ldr r1,[r8,#8]
    cmp r0,r1
    beq tail
    ldr r1,[r8,#12]
    cmp r1,r6
    bne observe
    sub r6,r6,#1
    strb r6,[r5,#72]
    str r0,[r8,#8]
    str r6,[r8,#12]
    cmp r6,#1
    bhi tail
    /* The verified exact event branch inspects only self and message. */
    mov r0,r9
    mov r1,#1
    ldr r2,=0x53c8
    add r2,r2,r11
    mov r3,r11
    ldr ip,=0x2bcd98
    blx ip
    b tail
observe:
    str r4,[r8]
    str r7,[r8,#4]
    str r0,[r8,#8]
    str r6,[r8,#12]
    b tail
clear:
    ldr r8,=0x93a000
    mov r0,#0
    str r0,[r8]
tail:
    /* Run the original post unchanged with its original input registers.
       r12 is call-clobbered; r0-r11 and return address are restored. */
    pop {r0-r12,lr}
    ldr ip,=0x6138
    add ip,ip,r11
    ldr ip,[r10,ip]
    add ip,ip,r10
    bx ip
.ltorg
