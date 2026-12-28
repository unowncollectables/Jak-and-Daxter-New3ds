.syntax unified
.arch armv6k
.arm
.text
.align 2
.global gk_source_training_native_draw_hook
.type gk_source_training_native_draw_hook,%function
gk_source_training_native_draw_hook:
    push {r4,lr}
    mov r0,r9
    mov r1,r11
    bl source_training_native_draw_hook
    pop {r4,pc}
.size gk_source_training_native_draw_hook,.-gk_source_training_native_draw_hook
.section .note.GNU-stack,"",%progbits
