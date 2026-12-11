@ gk_trampoline.s -- PROPER-0 (Build 33): harness -> GOAL call
@ trampolines, the Build 7 goal_trampoline.s pattern (the Build 6
@ post-mortem proved inline-asm wrappers corrupt arguments via
@ r10 allocation; these save the full callee-saved file, install
@ the kernel environment, and only then shuffle arguments).
@
@   uint32_t gk_call1(fn, ee, proc, symtab, a0)
@   uint32_t gk_call2(fn, ee, proc, symtab, a0, a1)
@   uint32_t gk_call3(fn, ee, proc, symtab, a0, a1, a2)
@   uint32_t gk_call4(fn, ee, proc, symtab, a0, a1, a2, a3)
@
@ fn/ee are host pointers; proc/symtab are EE offsets installed in
@ r9/r11; r10 = ee. ALL scalar GOAL arguments and results travel
@ in r0-r3 -- goalc's convention (compilation/Function.cpp) sends
@ scalar float arguments as bit patterns in GPR argument
@ registers and returns scalar results in the GPR return
@ register; only 128-bit values use the simd registers. The
@ PROPER-0 host gate established this against the generated code
@ (an earlier simd-arg/return trampoline read stale s0 values).
@
@ Frame: push {r4-r11, lr} (36) + vpush {d8-d15} (64) + pad (4)
@ = 104, so entry stack arguments sit at [sp, #104] onward and sp
@ stays 8-byte aligned at the call.

	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text

	.global gk_call3
	.type gk_call3, %function
gk_call3:
	push {r4-r11, lr}
	vpush {d8-d15}
	sub sp, sp, #4
	mov r12, r0
	mov r10, r1
	mov r9, r2
	mov r11, r3
	ldr r0, [sp, #104]
	ldr r1, [sp, #108]
	ldr r2, [sp, #112]
	blx r12
	add sp, sp, #4
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_call3, .-gk_call3

	.global gk_call4
	.type gk_call4, %function
gk_call4:
	push {r4-r11, lr}
	vpush {d8-d15}
	sub sp, sp, #4
	mov r12, r0
	mov r10, r1
	mov r9, r2
	mov r11, r3
	ldr r0, [sp, #104]
	ldr r1, [sp, #108]
	ldr r2, [sp, #112]
	ldr r3, [sp, #116]
	blx r12
	add sp, sp, #4
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_call4, .-gk_call4

	@ Build 40: five scalar arguments (seek-with-smooth); the fifth
	@ goes in r4, goalc's fifth GPR argument register.
	.global gk_call5
	.type gk_call5, %function
gk_call5:
	push {r4-r11, lr}
	vpush {d8-d15}
	sub sp, sp, #4
	mov r12, r0
	mov r10, r1
	mov r9, r2
	mov r11, r3
	ldr r0, [sp, #104]
	ldr r1, [sp, #108]
	ldr r2, [sp, #112]
	ldr r3, [sp, #116]
	ldr r4, [sp, #120]
	blx r12
	add sp, sp, #4
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_call5, .-gk_call5

	.global gk_call1
	.type gk_call1, %function
gk_call1:
	push {r4-r11, lr}
	vpush {d8-d15}
	sub sp, sp, #4
	mov r12, r0
	mov r10, r1
	mov r9, r2
	mov r11, r3
	ldr r0, [sp, #104]
	blx r12
	add sp, sp, #4
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_call1, .-gk_call1

	.global gk_call2
	.type gk_call2, %function
gk_call2:
	push {r4-r11, lr}
	vpush {d8-d15}
	sub sp, sp, #4
	mov r12, r0
	mov r10, r1
	mov r9, r2
	mov r11, r3
	ldr r0, [sp, #104]
	ldr r1, [sp, #108]
	blx r12
	add sp, sp, #4
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_call2, .-gk_call2
