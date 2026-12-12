.syntax unified
.arch armv6k
.arm
.text
.global qa_bind_original_group
/* Local QA: same bridge entity, already verified authored group cell.
   Bypass the generic by-name resolution only, not stock GOAL initialization. */
qa_bind_original_group:
    push {r3,ip}
    ldr r3,=0x0816c000
    cmp r10,r3
    bne original
    add r3,r10,r0
    ldr r3,[r3,#-4]
    ldr ip,=0x138fa0
    cmp r3,ip
    bne original
    ldr ip,=0xa060
    ldr ip,[r10,ip]
    ldr r3,=0x63f54
    cmp ip,r3
    bne original
    mov r1,ip
    add r3,r10,r0
    ldr r3,[r3,#-4]
    add r3,r10,r3
    ldr ip,[r3,#0x48]
    add ip,r10,ip
    ldr r3,=0xae2f0c
    str ip,[r3]
    pop {r3}
    add sp,sp,#4
    bx ip
original:
    pop {r3,ip}
    bx ip
.ltorg
