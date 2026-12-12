.syntax unified
.arch armv6k
.fpu vfp
.arm
.text
.global qa_birth_once
qa_birth_once:
    push {r0-r6,ip,lr}
    sub sp,sp,#4
    ldr r0,=0x0816c000
    cmp r10,r0
    bne exit_post
    ldr r0,=0x2110
    ldr r0,[r10,r0]
    cmp r9,r0
    bne exit_post
    add ip,r10,r9
    ldr r0,[ip,#472]
    ldr r1,=0x65e34
    cmp r0,r1
    bne exit_post
    ldr r6,=0xae2f00
    ldr r0,[r6]
    cmp r0,#0
    bne exit_post
    ldr r4,=0x28c63a4
    add ip,r10,r4
    ldr r0,[ip,#20]
    ldr r1,=0x2a370e0
    cmp r0,r1
    bne exit_post
    add r5,r10,r1
    ldr r0,[r5,#12]
    cmp r0,fp
    bne exit_post
    b within_route
commit_birth:
    mov r0,#1
    str r0,[r6]
    ldr r0,=0x1002f4
    mov r1,r10
    mov r2,#0
    mov r3,fp
    vpush {d0-d7}
    sub sp,sp,#8
    str r4,[sp]
    bl gk_call1
    add sp,sp,#8
    vpop {d0-d7}
exit_post:
    add sp,sp,#4
    pop {r0-r6,ip,lr}
    pop {r4,pc}
.ltorg
.section .gate,"ax"
.global validate_ropebridge
/* Only replace a failing generic validity check for the exact authored
   stock bridge whose native type, allocated process and init method agree.
   Let the original engine allocate the process/collider and do initialization. */
validate_ropebridge:
    cmp r3,fp
    bne old_gate
    ldr ip,=0x138fa0
    cmp r6,ip
    bne old_gate
    ldr ip,=0x28c63a4
    cmp r5,ip
    bne old_gate
    add ip,r10,r7
    ldr ip,[ip,#-4]
    cmp ip,r6
    bne old_gate
    add ip,r10,r6
    ldr ip,[ip,#60]
    add ip,ip,r10
    push {r0}
    ldr r0,=0x2d1268
    cmp ip,r0
    pop {r0}
    bne old_gate
    mov r2,fp
    add r3,fp,#8
    b original_init_test
.ltorg

within_route:
    add ip,r10,r9
    ldr r0,[ip,#108]
    add ip,r10,r0
    ldr r0,[ip,#20]
    ldr r1,=0x49350000
    cmp r0,r1
    bhi exit_post
    ldr r0,[ip,#16]
    ldr r1,=0x47fc0000
    cmp r0,r1
    bhi exit_post
    b commit_birth
.ltorg
