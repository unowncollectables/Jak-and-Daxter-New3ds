.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .drawband,"ax"

/* Wrap the same native functions with the same parameters. The private
   image builder audits and redirects every inbound branch to these labels. */
.macro entry name,num,target
.global \name
\name:
    mov ip,#\num
    b \target
.endm
entry draw_static,0,regular
entry draw_scene,1,regular
entry draw_scene_eyes,2,regular
entry draw_no_depth,3,regular
entry draw_reset,4,regular
entry draw_tinted,5,tinted
entry draw_tinted_extra,6,tinted

regular:
    push {r4,lr}
    mov r4,ip
    ldr ip,[r0]
    cmp ip,#0
    beq regular_empty
    sub sp,sp,#32
    ldr lr,[sp,#40]
    str lr,[sp]
    mov lr,#0
    str lr,[sp,#16]
    str lr,[sp,#20]
    str lr,[sp,#24]
    cmp r4,#4
    ldreq lr,[sp,#44]
    str lr,[sp,#4]
    mov lr,#0
    cmp r4,#2
    ldreq lr,[sp,#48]
    str lr,[sp,#28]
    sub lr,r4,#1
    cmp lr,#2
    ldrls lr,[sp,#44]
    movhi lr,#0
    str lr,[sp,#8]
    cmp r4,#3
    movne lr,#1
    moveq lr,#0
    str lr,[sp,#12]
    cmp r4,#4
    beq regular_reset_fp
    cmp r4,#0
    vldreq s1,scene_fp
    vmovne.f32 s1,s0
    vldr s0,zero_fp
    b regular_run
regular_reset_fp:
    vldr s1,scene_fp
regular_run:
    bl native_draw
    add sp,sp,#32
regular_empty:
    cmp r4,#4
    popne {r4,pc}
    mov r2,#0
    mov r1,#1
    mov r0,#0
    pop {r4,lr}
    b native_reset

tinted:
    push {r4,lr}
    mov r4,ip
    ldr ip,[r0]
    sub sp,sp,#48
    cmp ip,#0
    vstr s0,[sp,#32]
    vstr s1,[sp,#36]
    vstr s2,[sp,#40]
    vstr s3,[sp,#44]
    beq tinted_restore
    ldr lr,[sp,#64]
    str lr,[sp,#20]
    ldr lr,[sp,#60]
    str lr,[sp,#4]
    ldr lr,[sp,#56]
    str lr,[sp]
    mov lr,#0
    str lr,[sp,#8]
    str lr,[sp,#28]
    cmp r4,#6
    addeq lr,sp,#68
    str lr,[sp,#24]
    mov lr,#1
    str lr,[sp,#12]
    add lr,sp,#32
    str lr,[sp,#16]
    vldr s1,scene_fp
    vldr s0,zero_fp
    bl native_draw
tinted_restore:
    mov r2,#0
    mov r1,#1
    mov r0,#0
    bl native_reset
    cmp r4,#6
    bne tinted_done
    mov r2,#31
    mov r1,#6
    mov r0,#1
    bl native_restore_depth
    mov r3,#0
    mov r2,#1
    mov r1,#0
    mov r0,#0
    str r3,[sp,#4]
    str r2,[sp]
    bl native_restore_blend
tinted_done:
    add sp,sp,#48
    pop {r4,pc}
.balign 4
scene_fp: .word 0x3f860a92
zero_fp: .word 0
