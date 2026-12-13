.syntax unified
.text
.arm
.align 2
.global gk_native_sparticle_adgif_arm
.type gk_native_sparticle_adgif_arm, %function
/* GOAL's current process register is not an AAPCS argument. */
gk_native_sparticle_adgif_arm:
    mov r2,r9
    b gk_native_sparticle_adgif_arm_c
.size gk_native_sparticle_adgif_arm,.-gk_native_sparticle_adgif_arm
.section .note.GNU-stack,"",%progbits
