	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text
@ goal_trampoline.s — AAPCS-clean trampolines into IGenARMv6-generated
@ code. Added in Build 7; replaces ALL inline-asm call wrappers.
@
@ WHY THIS FILE EXISTS (Build 6 post-mortem, dump 00000020):
@ the harness used to call generated code through C inline asm that
@ installed the EE base with "mov r10, %[ee]" BEFORE moving the
@ argument operands into r0..r3. Nothing in that pattern stops GCC
@ from allocating one of the operands to r10 itself — and at the
@ goal_vector_cross call site in the Build 6 ELF it did exactly that:
@ the b operand (constant 16) was materialised in sl, the wrapper's
@ "mov sl, r4" (r10 <- ee) destroyed it, and the following
@ "mov r2, sl" copied the EE base pointer into r2 instead of 16.
@ cross then computed ip = ee + ee = 0x0040bc40 and faulted at its
@ second vldmia (PC 0x00100178 = goal_vector_cross+0xC, DFSR=5
@ translation fault/section, FAR=0x0040bc40 — all confirmed against
@ the dump). Every multi-operand wrapper site carried the same
@ latent bug: all five call_goal_3 sites in the Build 6 ELF show
@ "mov r2, sl", and call_goal_madd's b operand sat in sl too.
@ dot survived by construction (immediate args, single input read
@ first); length survived by allocation luck. The mechanism was the
@ bug, so the mechanism is what got replaced: real functions, real
@ ABI, no inline asm anywhere in the generated-code call path.
@
@ Generated-code convention (see math_slice_armv6.s): GOAL offsets
@ in r0..r3, r10 = EE offset base, VFP s0..s31 treated as scratch by
@ the emitter, float results returned as bits in r0. Generated code
@ is NOT AAPCS-clean — it may trash callee-saved VFP regs d8-d15 —
@ so each trampoline saves/restores r10 and d8-d15 around the call.
@ From C these are ordinary functions; surrounding libc/C state is
@ safe by construction, not by clobber-list bookkeeping.
@
@ Stack discipline: push {r4, r5, r10, lr} (16 B) + vpush {d8-d15}
@ (64 B) keep sp 8-byte aligned throughout; caller stack args for
@ goal_call_3/goal_call_4 therefore sit at [sp, #80] / [sp, #84]
@ inside the body.

@ uint32_t goal_call_1f(void *fn, const void *ee, uint32_t a)
@   generated args: r0 = a. Returns generated r0 (float bits).
	.global goal_call_1f
	.type goal_call_1f, %function
goal_call_1f:
	push {r4, r5, r10, lr}
	vpush {d8-d15}
	mov r4, r0		@ fn
	mov r10, r1		@ EE offset base
	mov r0, r2		@ a
	blx r4
	vpop {d8-d15}
	pop {r4, r5, r10, lr}
	bx lr

@ uint32_t goal_call_2f(void *fn, const void *ee, uint32_t a, uint32_t b)
@   generated args: r0 = a, r1 = b. Returns generated r0.
	.global goal_call_2f
	.type goal_call_2f, %function
goal_call_2f:
	push {r4, r5, r10, lr}
	vpush {d8-d15}
	mov r4, r0		@ fn
	mov r10, r1		@ EE offset base
	mov r0, r2		@ a
	mov r1, r3		@ b
	blx r4
	vpop {d8-d15}
	pop {r4, r5, r10, lr}
	bx lr

@ void goal_call_3(void *fn, const void *ee, uint32_t d, uint32_t a, uint32_t b)
@   generated args: r0 = d, r1 = a, r2 = b (b arrives on the stack).
	.global goal_call_3
	.type goal_call_3, %function
goal_call_3:
	push {r4, r5, r10, lr}
	vpush {d8-d15}
	mov r4, r0		@ fn
	mov r10, r1		@ EE offset base
	mov r0, r2		@ d
	mov r1, r3		@ a
	ldr r2, [sp, #80]	@ b
	blx r4
	vpop {d8-d15}
	pop {r4, r5, r10, lr}
	bx lr

@ void goal_call_4(void *fn, const void *ee, uint32_t d, uint32_t a,
@                  uint32_t b, uint32_t s)
@   generated args: r0 = d, r1 = a, r2 = b, r3 = s (b, s on the stack).
	.global goal_call_4
	.type goal_call_4, %function
goal_call_4:
	push {r4, r5, r10, lr}
	vpush {d8-d15}
	mov r4, r0		@ fn
	mov r10, r1		@ EE offset base
	mov r0, r2		@ d
	mov r1, r3		@ a
	ldr r2, [sp, #80]	@ b
	ldr r3, [sp, #84]	@ s
	blx r4
	vpop {d8-d15}
	pop {r4, r5, r10, lr}
	bx lr
