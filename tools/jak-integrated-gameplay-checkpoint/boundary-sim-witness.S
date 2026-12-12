.syntax unified
.arch armv6k
.arm
.text
.global boundary_sim_witness
/* Native GOAL post-state tail. Only the ordinary player path runs the
   original boundary update. No call from the graphics submission path. */
boundary_sim_witness:
    push {r0-r3,ip,lr}
    ldr r0,=0x31a0
    ldr r0,[sl,r0]
    cmp r0,fp
    beq leave
    ldr r1,=0x2110
    ldr r1,[sl,r1]
    cmp r9,r1
    bleq original_boundary_update
leave:
    pop {r0-r3,ip,lr}
    pop {r4,pc}
.ltorg
