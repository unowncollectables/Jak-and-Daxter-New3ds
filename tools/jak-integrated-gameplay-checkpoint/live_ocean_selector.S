.syntax unified
.arch armv6k
.arm
.section .text
.global choose_live_ocean_phase
/* Adjust only the CPU draw descriptor in the two-bank live renderer.
   The original sky, far sea and terrain draw ranges never move. */
choose_live_ocean_phase:
    ldr ip,=0x93a400
    cmp r0,ip
    ldreq ip,[r0,#12]
    cmpeq ip,#0x42000
    bne draw_world
    push {r1-r3,lr}
    ldr r2,[r0,#28]
    cmp r2,#0
    beq done
    ldr r1,[r2,#36]
    cmp r1,#1152
    bne done
    mov r3,#74
    str r3,[r0,#20]
    ldr ip,=0x6cac44
    ldr r1,[ip]
    cmp r1,#0
    moveq r3,#0
    beq apply
    ldr ip,=0x11b8
    ldr r3,[r1,ip]
    cmp r3,#0x10000
    movlo r3,#0
    blo apply
    cmp r3,#0x3f00000
    movhs r3,#0
    bhs apply
    add r3,r3,r1
    ldr r3,[r3,#0x32c]       /* advancing original display actual-frame-counter */
apply:
    and r3,r3,#0x7e0
    mov r3,r3,lsl #6
    add r3,r3,#0x21000
    str r3,[r2,#32]
done:
    pop {r1-r3,lr}
    b draw_world
.ltorg
