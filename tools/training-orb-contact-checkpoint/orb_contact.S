/* Route an already computed Training Orb contact through the real GOAL drain.
 * Only the exact original AID. No synthetic collision, fact or save update.
 */
.syntax unified
.arch armv6k
.arm
.section .text,"ax"
.global training_orb_contact
.macro valid reg, label
    cmp \reg,#0x03f00000
    bhs \label
.endm
training_orb_contact:
    push {r0-r9,lr}
    sub sp,sp,#36
    ldr r4,=0x6cac44
    ldr r4,[r4]
    /* This exact call frame carries the exact live Training level object in fp. */
    ldr r3,=0x65404
    cmp fp,r3
    bne out
    ldr r0,=0x563aa0
    bl get_value
    valid r0,out
    add r0,r4,r0
    ldr r6,[r0,#108]
    ldr r0,=0x5643a0
    bl get_value
    valid r0,out
    add r5,r4,r0
    ldr r7,[r5]
    sub r2,r7,#1
    cmp r2,#31
    bhi out
    add r8,r5,#8
loop:
    ldr r0,[r8]
    cmp r0,r6
    bne next
    ldr r9,[r8,#4]
    valid r9,next
    add r0,r4,r9
    ldr r3,[r0,#136]
    valid r3,next
    add r3,r4,r3
    ldr r2,[r3,#48]
    valid r2,next
    add r2,r4,r2
    ldr r1,[r2,#44]
    ldr ip,=17601
    cmp r1,ip
    bne next
    ldr r1,[r3,#108]
    cmp r1,r9
    bne next
    ldr r1,[r8,#12]
    valid r1,next
    add r1,r4,r1
    ldr r2,[r1,#128]
    ldr r0,[r0,#156]
    cmp r2,r0
    bne next
    ldr r2,[r1,#16]
    valid r2,next
    ldr r1,[r4,r2]
    cmp r1,r6
    bne next
    /* The pair head contains both real matching current primitive pointers. */
    mov r3,#1
    str r3,[sp,#4]
    ldr r3,[r5,#4]
    str r3,[sp,#8]
    ldmia r8,{r0-r3}
    add ip,sp,#12
    stmia ip,{r0-r3}
    add ip,sp,#4
    sub ip,ip,r4
    str ip,[sp]
    ldr r0,=0x6ca5d0
    ldr r0,[r0,#596]
    cmp r0,#0
    beq out

    add r0,r0,r4
    mov r1,r4
    ldr r2,[sp,#44]
    mov r3,#0x1000
    bl call_goal1
    b out
next:
    subs r7,r7,#1
    add r8,r8,#16
    bne loop
out:
    add sp,sp,#36
    pop {r0-r9,lr}
    b call_goal1
.ltorg
