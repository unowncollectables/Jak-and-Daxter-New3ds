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
    cmp r7,#1
    blo tail
    cmp r7,#4
    bhi tail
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
    cmp r7,#2
    beq birth
    cmp r7,#4
    beq birth
    cmp r7,#3
    bne stock
    /* One scoped PVS command for this test only. No global toggles. */
    ldr r0,=0x145435a
    add ip,r5,r0
    ldrb r0,[ip]
    str r0,[r6,#12]
    orr r0,r0,#1
    strb r0,[ip]
stock:
    ldr r0,=0x1a38
    ldr r4,[r5,r0]
    ldr r0,=0x653a4
    cmp r4,r0
    bne done
    /* The stock method address confirmed by the original scheduler trace.
       The current table entry is logged separately, not silently trusted. */
    ldr r0,=0x12aed0+0x44
    ldr r0,[r5,r0]
    str r0,[r6,#16]
    ldr r0,=0x21e5fc
    b invoke
birth:
    add r0,r5,r4
    ldr r0,[r0,#-4]
    add r0,r5,r0
    ldr r0,[r0,#104]
    str r0,[r6,#16]
    add r0,r5,r0
    ldr ip,=0x100000
    cmp r0,ip
    blo done
    ldr ip,=0x5a6000
    cmp r0,ip
    bhs done
invoke:
    str r0,[r6,#28]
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
    cmp r7,#3
    ldreq r0,=0x145435a
    addeq ip,r5,r0
    ldreq r0,[r6,#12]
    strbeq r0,[ip]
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
    mov ip,#1
    str ip,[r0,#8]
    add r3,fp,#8
gate_done:
    pop {r0}
    b unchanged_sage_gate
.ltorg

/* Keep the normal debug call, and mirror the Assistant fixture request in
   already mapped QA scratch so a warm Azahar replay can audit it. */
.global watch_assistant_stream
watch_assistant_stream:
    push {r0-r5,ip,lr}
    ldr r4,[r1]
    ldr ip,=0x69737361
    cmp r4,ip
    bne .Lstream_tail
    ldr r4,[r1,#4]
    ldr ip,=0x6e617473
    cmp r4,ip
    bne .Lstream_tail
    ldr r0,=0xae2930
    str r3,[r0,#0]
    mov r4,#0
.Lcopy_name:
    ldrb r5,[r2,r4]
    add ip,r0,#4
    strb r5,[ip,r4]
    add r4,r4,#1
    cmp r5,#0
    beq .Lstream_tail
    cmp r4,#15
    bcc .Lcopy_name
.Lstream_tail:
    pop {r0-r5,ip,lr}
    b gk_log
.ltorg
