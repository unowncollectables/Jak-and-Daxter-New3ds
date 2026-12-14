	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text
	.macro PARTICLE_BLOCK name, spatial
	.global \name
	.type \name,%function
\name:
	@ GOAL r0..r5: system, CPU scratch, sprite scratch, index, count, paused.
	push {r4, r5, r6, lr}
	sub sp, sp, #16
	str r4, [sp, #0]
	str r5, [sp, #4]
	str r9, [sp, #8]
	mov r6, #\spatial
	str r6, [sp, #12]
	bl gk_native_sparticle_block
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size \name, .-\name
	.endm
	PARTICLE_BLOCK gk_native_sparticle_block_2d, 0
	PARTICLE_BLOCK gk_native_sparticle_block_3d, 1
	.section .note.GNU-stack,"",%progbits
