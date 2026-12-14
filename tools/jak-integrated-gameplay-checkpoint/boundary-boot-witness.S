.syntax unified
.arch armv6k
.fpu vfp
.arm
.text
.global boundary_boot_witness
/* Read only native ABI, except one original typed object in the owned heap.
   No level/state/camera writes and no render/actor/gameplay dispatch. */
boundary_boot_witness:
    push {r0-r11,lr}
    sub sp,sp,#4
    vpush {d0-d15}
    ldr r10,=0x6cac44
    ldr r10,[r10]
    mov fp,#0x1000
    ldr r7,=0x31a0
    ldr r6,[r10,r7]
    cmp r6,fp
    bne done
    ldr ip,=0x31c8
    ldr r1,[r10,ip]
    ldr ip,=0x12bf50
    cmp r1,ip
    bne done
    add ip,r10,r1
    ldr ip,[ip,#16]
    add ip,ip,r10
    ldr r8,=original_new
    cmp ip,r8
    bne done
    ldr r0,=0x13a8
    mov r2,#4
    mov r3,fp
    mov r4,fp
    mov r9,#0
    bl original_new
    cmp r0,#0x10000
    blo done
    cmp r0,#0x4000000
    bhs done
    b fill
.ltorg
.section .tail,"ax"
fill:
    add r8,r10,r0
    ldr r9,=0xae2f40
    ldmia r9!,{r1-r3}
    strb r1,[r8,#2]
    str r2,[r8,#4]
    str r3,[r8,#8]
    ldmia r9!,{r1-r6}
    add ip,r8,#20
    stmia ip,{r1-r6}
    add r8,r8,#60
    mov r6,#4
points:
    ldmia r9!,{r1,r2}
    str r1,[r8]
    str r2,[r8,#8]
    add r8,r8,#16
    subs r6,r6,#1
    bne points
    str r0,[r10,r7]
done:
    vpop {d0-d15}
    add sp,sp,#4
    pop {r0-r11,lr}
    mov r1,r5
    b resume
.ltorg
