.syntax unified
.arch armv6k
.fpu vfp
.arm
.global log_and_reframe_village_lens
.section .hook,"ax"
log_and_reframe_village_lens:
    push {r0-r7,ip,lr}
    ldr ip,=0x93a400
    cmp r0,ip
    bne .Ldraw
    mov r4,r3
    ldr r5,[sp,#40]
    ldr r6,=0xada000+0x88c0
    add r0,r4,#4
    ldm r0,{r1-r3}
    stmia r6!,{r1-r3}
    add r0,r5,#4
    ldm r0,{r1-r3}
    stmia r6!,{r1-r3}
    vpush {d0-d7}
    mov r0,r4
    mov r1,r5
    bl village_west_clearance
    vpop {d0-d7}
    str r0,[r6,#12]
    add r0,r4,#4
    ldm r0,{r1-r3}
    stm r6,{r1-r3}
.Ldraw:
    pop {r0-r7,ip,lr}
    b stock_village_draw
.ltorg
