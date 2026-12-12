.syntax unified
.arch armv6k
.fpu vfp
.arm

/* Scope this native cache test to the verified original first-bridge mesh.
   The engine already selects overlapping foreground primitives. It currently
   lacks the three PS2-only mesh insertion methods. Feed original transformed
   24 triangles into the normal bounded cache without adjusting target state. */
.section .install,"ax"
.global install_board_cache_qa
install_board_cache_qa:
    push {r4,lr}
    mov r4,r0
    blx ip
    add r3,r10,r4
    ldr r3,[r3,#-4]
    ldr ip,=0x138fa0
    cmp r3,ip
    bne 1f
    ldr r3,=0x113da0
    add r3,r3,r10
    ldr ip,=cache_board_qa
    sub ip,ip,r10
    str ip,[r3,#0x40]
    str ip,[r3,#0x44]
    str ip,[r3,#0x48]
1:  pop {r4,pc}
.ltorg

.section .entry,"ax"
.global cache_board_qa
cache_board_qa:
    add r2,r10,r0
    ldr r3,[r2,#0x44]
    ldr ip,=0x224b374
    cmp r3,ip
    movne r0,fp
    bxne lr
    add ip,r10,r1
    ldr r3,[ip,#4]
    cmp r3,#100
    movhs r0,fp
    bxhs lr
    ldr r3,[ip]
    cmp r3,#436
    movhi r0,fp
    bxhi lr
    push {r4-r8,lr}
    mov r4,r2
    mov r5,ip
    sub sp,sp,#2304
    b authored_board_transform
.ltorg

.section .pose,"ax"
authored_board_transform:
    ldr r0,[r4,#0x44]
    add r3,r10,r0
    ldr ip,[r3,#4]
    cmp ip,#24
    bne cache_done
    ldr r2,[r4]
    ldrb r3,[r4,#8]
    sub ip,r3,#4
    cmp ip,#15
    bhi cache_done
    add r2,r2,r10
    ldr r2,[r2,#0x88]
    add r2,r2,r10
    ldr r2,[r2,#0x70]
    add r2,r2,r10
    add r2,r2,#28
    ldr r2,[r2,r3,lsl #5]
    sub r1,sp,r10
    ldr ip,=0x1adc44
    blx ip
    b seed_cache_prim
.ltorg

.section .header,"ax"
seed_cache_prim:
    ldr r1,[r5,#4]
    add r6,r1,r1,lsl #1
    add r6,r5,r6,lsl #4
    add r6,r6,#0x6c
    add r0,r4,#12
    vldmia r0,{s0-s7}
    vstmia r6,{s0-s7}
    sub r0,r5,r10
    str r0,[r6,#32]
    sub r0,r4,r10
    str r0,[r6,#36]
    ldr r2,[r5]
    strh r2,[r6,#40]
    mov r8,#24
    strh r8,[r6,#42]
    mov r0,#0
    str r0,[r6,#44]
    ldr r3,=0x132c
    add r3,r5,r3
    add r3,r3,r2,lsl #6
    mov r7,sp
    b write_cache_faces
.ltorg

.section .faces,"ax"
write_cache_faces:
    vldmia r7,{s0-s11}
    vstmia r3,{s0-s11}
    ldr ip,[r7,#60]
    str ip,[r3,#48]
    strh r1,[r3,#52]
    strh r0,[r3,#54]
    str r0,[r3,#56]
    str r0,[r3,#60]
    add r7,r7,#96
    add r3,r3,#64
    subs r8,r8,#1
    bne write_cache_faces
    add r2,r2,#24
    add r1,r1,#1
    str r2,[r5]
    str r1,[r5,#4]
    ldr r3,=0xae2f10
    ldr ip,[r3]
    add ip,ip,#1
    str ip,[r3]
cache_done:
    add sp,sp,#2304
    mov r0,fp
    pop {r4-r8,pc}
.ltorg
