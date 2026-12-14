.syntax unified
.arch armv6k
.arm
.global beach_eco_candidate_admission
.section .text
/* The original actor birth selected entity-viewer in a cold Beach run.
   Probe native dispatch for only this original actor while explicitly armed.
   Leave every nonmatching original choice (including Sage) untouched. */
beach_eco_candidate_admission:
    cmp r3,fp
    bne unchanged_sage_gate
    ldr ip,=0x11da60
    cmp r6,ip
    bne unchanged_sage_gate
    ldr ip,=0x1dee434
    cmp r5,ip
    bne unchanged_sage_gate
    ldr ip,=0xae2eb4
    ldr ip,[ip]
    cmp ip,#1
    bne unchanged_sage_gate
    push {r0,r1}
    add ip,sl,r5
    ldr r0,[ip,#44]
    ldr r1,=14465
    cmp r0,r1
    bne 1f
    add ip,sl,r6
    ldr r0,[ip,#60]
    ldr r1,=0xae2ec4
    str r0,[r1]
    add r0,sl,r0
    cmp r0,#0x100000
    blo 1f
    ldr ip,=0x5a6000
    cmp r0,ip
    addlo r3,fp,#8
1:  pop {r0,r1}
    b unchanged_sage_gate
.ltorg
