.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .text.hud_tick,"ax"
.global hud_live_tick
hud_live_tick:
    add r6,r6,#1
    tst r6,#7
    bxne lr
    push {r0-r3,ip,lr}
    vpush {d0-d7}
    bl hud_present
    vpop {d0-d7}
    pop {r0-r3,ip,pc}
