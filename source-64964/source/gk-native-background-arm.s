.syntax unified
.arm
.text
.align 2
.global gk_native_background_arm
.type gk_native_background_arm,%function
gk_native_background_arm:
    /* Preserve the incoming GOAL process before the C compiler uses r9. */
    mov r3,r9
    b gk_native_background_dispatch
.size gk_native_background_arm, .-gk_native_background_arm
.section .note.GNU-stack,"",%progbits
