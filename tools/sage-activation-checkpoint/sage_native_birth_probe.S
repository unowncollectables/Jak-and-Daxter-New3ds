/* Isolate the original Sage birth path in the exact B250 preview.
   Original rejection remains for every other actor and any mismatched
   initializer. No save, story stage, actor data, or collision writes. */
.syntax unified
.arch armv6k
.arm
.section .text
.global sage_native_birth_probe
sage_native_birth_probe:
    mov r2,fp
    cmp r3,r2
    bne resume
    ldr ip,=0x1395d0
    cmp r6,ip
    bne resume
    push {r0}
    add ip,sl,r5
    ldr ip,[ip,#44]
    ldr r0,=15730
    cmp ip,r0
    ldreq r0,=0x93a1b0
    ldreq r0,[r0]
    cmpeq r0,#1
    bne saved
    add ip,sl,r6
    ldr ip,[ip,#60]
    add ip,sl,ip
    ldr r0,=0x407e34
    cmp ip,r0
    addeq r3,fp,#8
saved:
    pop {r0}
resume:
    ldr pc,=0x21d238
.ltorg
