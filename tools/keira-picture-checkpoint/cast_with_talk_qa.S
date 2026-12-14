/* Private, same-image QA; no retail assets. A command performs one stock
   operation only for the exact authored live Village and Assistant links. */
.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .text
.global actor_phase_probe
actor_phase_probe:
    push {r0-r7,ip,lr}
    ldr ip,=0x93a400
    cmp r0,ip
    bne tail
    ldr r6,=0xae2900
    ldr r7,[r6]
    cmp r7,#4
    bne tail
    mov r0,#0
    str r0,[r6]
    ldr r1,=0x6cac44
    ldr r5,[r1]
    ldr r0,=0x0816c000
    cmp r5,r0
    bne tail
    ldr r4,=0x28f2094
    add r3,r5,r4
    ldr r0,[r3,#44]
    ldr r2,=15731
    cmp r0,r2
    bne tail
    ldr r0,[r3,#20]
    ldr ip,=0x2a39560
    cmp r0,ip
    bne tail
    add r3,r5,r0
    ldr r0,[r3,#8]
    cmp r0,r4
    ldreq r0,[r3,#60]
    cmpeq r0,r2
    bne tail
    ldr r0,[r3,#16]
    ldr r2,=0x65e34
    cmp r0,r2
    bne tail
    add ip,r5,r2
    ldr r0,[ip,#16]
    ldr r2,=0x1c48
    cmp r0,r2
    bne tail
    ldr r0,[ip,#0x174]
    ldr r2,=0x3430
    cmp r0,r2
    bne tail
    ldr r0,[r3,#12]
    cmp r0,#0x1000
    bne tail
    ldr r0,[r3,#56]
    tst r0,#5
    bne tail
    str r7,[r6,#4]
    str r0,[r6,#8]
    push {r3,ip}
birth:
    add r0,r5,r4
    ldr r0,[r0,#-4]
    add r0,r5,r0
    ldr r0,[r0,#104]
    str r0,[r6,#16]
    ldr ip,=0xf7f942f4
    cmp r0,ip
    bne done
    ldr r0,=0x1002f4
invoke:
    mov r1,r5
    mov r2,#0
    mov r3,#0x1000
    vpush {d0-d7}
    sub sp,sp,#8
    str r4,[sp]
    bl gk_call1
    add sp,sp,#8
    vpop {d0-d7}
    str r0,[r6,#20]
done:
    pop {r3,ip}
    ldr r0,[r3,#12]
    str r0,[r6,#24]
tail:
    pop {r0-r7,ip,lr}
    b original_lens
.ltorg

/* Only the original Assistant, when explicitly requested by the isolated
   workshop probe. Every stock check remains for Sage and all other actors. */
.global assistant_exact_gate
assistant_exact_gate:
    cmp r3,fp
    bne unchanged_sage_gate
    ldr ip,=0x10a710
    cmp r6,ip
    bne unchanged_sage_gate
    ldr ip,=0x28f2094
    cmp r5,ip
    bne unchanged_sage_gate
    push {r0}
    add ip,sl,r5
    ldr ip,[ip,#44]
    ldr r0,=15731
    cmp ip,r0
    bne gate_done
    add ip,sl,r6
    ldr ip,[ip,#60]
    ldr r0,=0xf829068c
    cmp ip,r0
    bne gate_done
    ldr r0,=0xae2904
    ldr ip,[r0]
    cmp ip,#4
    bne gate_done
    add r3,fp,#8
gate_done:
    pop {r0}
    b unchanged_sage_gate
.ltorg

.global cast_dispatch
cast_dispatch:
    sub ip,r7,#6
    cmp ip,#1
    bhi original_scene_draw
    b original_scene_cast

.global stage_beach_window
stage_beach_window:
    ldr r0,[r9,#-3076]
    cmp r7,#7
    bxne lr
    ldr ip,=734
    sub ip,r0,ip
    cmp ip,#211
    bhs keep_workshop_stage
    b load_original_beach_stage

.global pick_cast
pick_cast:
    cmp r7,#7
    ldreq r9,=0xae2a00
    ldreq ip,=0xae2e00
    addeq r4,r4,ip
    bxeq lr
    ldr r9,=0x5a541c
    add r4,r4,#0x990000
    add r4,r4,#0x1ec0
    bx lr

.global pick_starts
pick_starts:
    tst r9,#0x00800000
    ldreq r3,=0x5a5238
    ldrne r3,=0xae2c80
    bx lr

.global pick_skin
pick_skin:
    tst r9,#0x00800000
    beq original_sage_skin
    ldr r1,=0xae2d00
    b original_model_skin

.global pick_overlay
pick_overlay:
    cmp r7,#7
    moveq r0,#0
    bxeq lr
    b original_sage_overlay
.ltorg
