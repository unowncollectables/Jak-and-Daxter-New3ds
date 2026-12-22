.syntax unified
.arch armv6k
.arm
.text
.align 2
.global gk_source_opening_native_birth
.type gk_source_opening_native_birth,%function
gk_source_opening_native_birth:
    push {r4,lr}
    mov r1,r9
    mov r2,r11
    bl source_opening_birth_no_kill
    pop {r4,pc}
.size gk_source_opening_native_birth,.-gk_source_opening_native_birth
.section .note.GNU-stack,"",%progbits
