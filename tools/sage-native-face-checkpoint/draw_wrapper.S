.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .cast_entry,"ax"
.global scene_e_draw
scene_e_draw:
    cmp r7,#6
    bne draw_scene
    push {r0-r6,lr}
    vpush {d0}
    sub sp,sp,#16
    ldr r5,[sp,#56]
    str r5,[sp]
    ldr r5,[sp,#60]
    str r5,[sp,#4]
    mov r4,r0
    ldr r0,[r9,#-3076]
    ldr r5,=937
    sub r0,r0,r5
    cmp r0,#376
    bhs 3f
    bl beach_context
    cmp r0,#0
    movne r4,r0
3:
    mov r0,r4
    ldr r1,[sp,#28]
    ldr r2,[sp,#32]
    ldr r3,[sp,#36]
    vldr s0,[sp,#16]
    bl draw_scene
    mov r5,r0
    mov r6,#0
1:
    ldr r0,[r9,#-3076]
    mov r1,r6
    bl prepare_sage
    cmp r0,#0
    beq 2f
    mov r4,r0
    mov r1,r0
    mov r0,#0
    mov r2,r6
    ldr r3,[r9,#-3076]
    bl eye_frame
    str r0,[sp,#8]
    mov r0,r4
    ldr r1,[sp,#28]
    ldr r2,[sp,#32]
    ldr r3,[sp,#36]
    vldr s0,[sp,#16]
    bl draw_scene_eyes
2:
    add r6,r6,#1
    cmp r6,#3
    blo 1b
    mov r0,r5
    add sp,sp,#40
    pop {r4-r6,pc}
.section .beach_load,"ax"
.global beach_context
beach_context:
    ldr r0,=0x991f50
    ldr r1,[r0,#32]
    cmp r1,#0
    bne 4f
    push {r4,lr}
    mov r1,#1
    str r1,[r0,#32]
    ldr r1,=beach_asset
    bl texture_load
    ldr r0,=0x991f50
    pop {r4,lr}
4:
    ldr r1,[r0]
    cmp r1,#0
    moveq r0,#0
    bx lr
.ltorg
.section .rodata.beach,"a"
beach_asset:
    .asciz "sdmc:/jak3ds/beach-original-cut.j3dl"
