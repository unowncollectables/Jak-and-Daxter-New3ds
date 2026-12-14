/* Exact emulator experiment: once a real Training score exhausts its initial
   ring, let the original stop path run, then retry that same bank once after
   the native scene settles. Keep the real underrun count and normal unload. */
.syntax unified
.arch armv6k
.arm
.section .text
.set TRACK,0x93a1c0
.set SCORE,0x6ca270
.global startup_after_frame
startup_after_frame:
    push {r0-r5,r12,lr}
    ldr r4,=TRACK
    ldr r3,[r4]
    cmp r3,#1
    bne frame_exit
    bl current_training
    ldr r3,[r4,#4]
    cmp r0,r3
    bne disarm
    ldr r5,=SCORE
    ldrb r3,[r5,#45]
    cmp r3,#0
    bne disarm
    ldr r3,[r4,#8]
    cmp r3,#0
    addeq r3,r6,#48
    streq r3,[r4,#8]
    beq frame_exit
    subs r3,r6,r3
    bmi frame_exit
    mov r3,#2
    str r3,[r4]
    mov r0,r5
    adr r1,original_bank
    ldr ip,=0x46dc28
    blx ip
    mov r1,r0
    adr r0,result_msg
    ldr ip,=0x48de18
    blx ip
    b frame_exit
disarm:
    mov r3,#2
    str r3,[r4]
frame_exit:
    pop {r0-r5,r12,lr}
    ldr ip,=0x48b700
    bx ip

.global startup_witness_underrun
startup_witness_underrun:
    /* Site is just before the original underrun counter load/increment.
       All original cleanup still happens; we only note matching first underrun. */
    push {r0-r5,r12,lr}
    ldr r4,=TRACK
    ldr r3,[r4]
    cmp r3,#0
    bne miss_exit
    ldr r3,[sl,#76]
    cmp r3,#12
    bne miss_exit
    ldrb r3,[sl,#45]
    cmp r3,#1
    bne miss_exit
    ldr r1,[sl,#64]
    ldr r2,=0x6c6c6976
    cmp r1,r2
    bne miss_exit
    ldr r1,[sl,#68]
    ldr r2,=0x31656761
    cmp r1,r2
    bne miss_exit
    ldrb r1,[sl,#72]
    cmp r1,#0
    bne miss_exit
    bl current_training
    cmp r0,#0
    beq miss_exit
    mov r1,#1
    str r1,[r4]
    str r0,[r4,#4]
    mov r1,#0
    str r1,[r4,#8]
miss_exit:
    pop {r0-r5,r12,lr}
    ldr r3,[sl,#80]
    ldr pc,=0x46d8b4

current_training:
    ldr r1,=0x6cac44
    ldr r1,[r1]
    cmp r1,#0
    beq no_target
    ldr r2,=0x2110
    ldr r0,[r1,r2]
    cmp r0,#0x1000
    blo no_target
    ldr r3,=0x3fffe00
    cmp r0,r3
    bhi no_target
    tst r0,#3
    bne no_target
    add r1,r1,r0
    ldr r2,[r1,#472]
    ldr r3,=0x65404
    cmp r2,r3
    bxeq lr
no_target:
    mov r0,#0
    bx lr
.balign 4
original_bank:
    .asciz "village1"
result_msg:
    .asciz "QA SCORE original startup recovery rc=%d"
.balign 4
.ltorg
