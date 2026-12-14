    .syntax unified
    .arm
    .section .text
    .balign 4
    .global gk_swim_align_dispatch_arm
    .type gk_swim_align_dispatch_arm, %function
gk_swim_align_dispatch_arm:
    push {r0-r3, r10, lr}
    bl gk_source_authored_swim_align
    cmp r0, #0
    mov r12, r0
    pop {r0-r3, r10, lr}
    movne r0, r12
    bxne lr
    b gkfn_cspace_lt_matrix_no_push_joint_bang
    .size gk_swim_align_dispatch_arm, .-gk_swim_align_dispatch_arm
    .section .note.GNU-stack,"",%progbits
