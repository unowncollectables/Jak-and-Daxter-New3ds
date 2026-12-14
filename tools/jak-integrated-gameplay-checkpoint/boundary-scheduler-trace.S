.syntax unified
.arch armv6k
.arm
.text
.macro witness name, cell, original, first
.global \name
\name:
    push {r0,ip}
    ldr ip,=0xae2f00
    ldr r0,[ip,#\cell]
    add r0,r0,#1
    str r0,[ip,#\cell]
    pop {r0,ip}
    .word \first
    b \original
.endm
witness trace_main,     0, main_body, 0xe92d4170
witness trace_boundary, 4, boundary_body, 0xe92d4030
witness trace_hook,     8, hook_body, 0xe92d4010
.ltorg
