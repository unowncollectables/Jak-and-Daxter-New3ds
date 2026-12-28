@ GOAL call into new-bones-mtx-calc-asm: r0..r4 the arguments, r9 the process,
@ r10 the memory base, r11 the symbol table.
 .arch armv6k
 .fpu vfpv2
 .syntax unified
 .arm
 .global callit
callit: push {r4-r11,lr}
 vpush {d8-d15}
 sub sp,sp,#4
 ldr r4,[sp,#104]
 ldr r10,[sp,#108]
 mov r11,#0
 mov r9,#0
 bl gkfn_new_bones_mtx_calc_asm
 add sp,sp,#4
 vpop {d8-d15}
 pop {r4-r11,pc}
