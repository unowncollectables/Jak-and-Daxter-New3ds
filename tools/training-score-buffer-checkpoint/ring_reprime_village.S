/* Re-prime the existing sequencer on at most two consecutive Training underruns.
   Keep the song position, account for the gap, and use the original rate,
   board commands, decoder and prefill. Not a new score-bank load. */
.syntax unified
.arch armv6k
.arm
.section .text
.set COUNT,0x93a1f0
.global ring_reprime
ring_reprime:
    push {r0-r7,r12,lr}
    ldr r4,=COUNT
    ldrb r2,[sl,#45]
    cmp r2,#1
    bne original
    ldrb r2,[sl,#44]
    cmp r2,#1
    bne original
    ldr r2,[sl]
    cmp r2,#0
    ldrne r2,[sl,#40]
    cmpne r2,#0
    beq original
    ldr r2,[sl,#64]
    ldr r3,=0x6c6c6976
    cmp r2,r3
    bne original
    ldr r2,[sl,#68]
    ldr r3,=0x31656761
    cmp r2,r3
    bne original
    ldrb r2,[sl,#72]
    cmp r2,#0
    bne original
    ldr r1,=0x6cac44
    ldr r1,[r1]
    cmp r1,#0
    beq original
    ldr r2,=0x2110
    ldr r0,[r1,r2]
    cmp r0,#0x1000
    blo original
    ldr r3,=0x3fffe00
    cmp r0,r3
    bhi original
    tst r0,#3
    bne original
    add r1,r1,r0
    ldr r2,[r1,#472]
    ldr r3,=0x65404
    cmp r2,r3
    beq valid_scene
    ldr r3,=0x65e34
    cmp r2,r3
    bne original
    /* Same active original bank; only a real post-warp native Village. */
    ldr r1,=0x93a1b0
    ldr r3,[r1]
    ldr r1,[r1,#0x250]
    cmp r3,#1
    bne original
    cmp r1,#0
    beq original
valid_scene:
    /* Never uncap a retry loop based on the prefill itself. Only restore
       the budget after 64 blocks rendered beyond a successful prefill. */
    ldr r2,[r4]
    cmp r2,#0
    beq take_attempt
    ldr r3,[r4,#4]
    ldr r5,[sl,#76]
    cmp r3,#0
    beq take_attempt
    sub r5,r5,r3
    cmp r5,#64
    movhs r2,#0
take_attempt:
    cmp r2,#2
    bhs original
    add r2,r2,#1
    str r2,[r4]
    /* Stop the same native PCM channel before touching its ring. */
    mov r0,#15
    mov r1,#0
    ldr ip,=0x4d19ac
    blx ip
    mov r0,#1
    ldr ip,=0x4d18e4
    blx ip
    mov r1,#0
    strb r1,[sl,#45]
    mov r0,sl
    adr r1,track
    bl .Lstock_prefill_existing
    cmp r0,#1
    bne original
    ldr r3,[sl,#76]
    str r3,[r4,#4]
    ldr r1,[sl,#80]
    add r1,r1,#1
    str r1,[sl,#80]
    adr r0,survived
    ldr ip,=0x48de18
    blx ip
    pop {r0-r7,r12,lr}
    ldr pc,=0x46d67c
original:
    pop {r0-r7,r12,lr}
    ldr r3,[sl,#80]
    ldr pc,=0x46d8b4


.Lstock_prefill_existing:
    /* Same frame and two live arguments as the guarded original prefill
       block. The original tail returns to the native caller. */
    push {r4-r11,lr}
    sub sp,sp,#52
    mov r8,r0
    mov r4,r1
    ldr pc,=0x46df8c
track:
    .asciz "village1"
survived:
    .asciz "QA SCORE REPRIME preserved decoder; underruns=%u"
.balign 4
.ltorg
