.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .cast_entry,"ax"
.global scene_e_draw
scene_e_draw:
    cmp r7,#6
    bne draw_scene
    /* Keep the caller's stock VS arguments, including the two stack
     * pointers and the FOV in s0. Draw the original scene exactly once. */
    push {r0-r3,r4,r5,ip,lr}
    vpush {d0}
    sub sp,sp,#8
    ldr r0,[r9,#-3076]
    bl prepare_sage
    mov r4,r0
    ldr r5,[sp,#48]
    str r5,[sp]
    ldr r5,[sp,#52]
    str r5,[sp,#4]
    add r5,sp,#16
    ldm r5,{r0-r3}
    vldr s0,[sp,#8]
    bl draw_scene
    cmp r4,#0
    beq 2f
    mov r5,r0
    mov r0,r4
    ldr r1,[sp,#20]
    ldr r2,[sp,#24]
    ldr r3,[sp,#28]
    vldr s0,[sp,#8]
    bl draw_scene
    mov r0,r5
2:
    add sp,sp,#32
    pop {r4,r5,ip,pc}
