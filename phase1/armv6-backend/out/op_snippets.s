	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text
	.global jak_armv6_op_snippets
jak_armv6_op_snippets:
	bx lr
	ldr r4, =0x12345678
	add r4, r11, #32
	str r4, [r11, #32]
	ldr r4, [r11, #32]
	mov r4, r5
	add r12, r10, r6
	blx r12
	str r5, [sp, #-4]!
	mov r4, sp
	ldr r4, =0x00000800
	ldr r4, [r10, #2048]
	ldr r4, =0x00002000
	add r4, r5, r6
	mul r4, r5, r6
	asr r4, r5, r6
	vmul.f32 s8, s9, s10
	vdiv.f32 s8, s9, s10
	b .Lsnippet_end
	cmp r4, r5
	blt .Lsnippet_end
	mov r4, #0
	mov r4, #0
	vcvt.s32.f32 s8, s8
	vmov r4, s8
	vmov s8, r4
	vcvt.f32.s32 s8, s8
	add r4, sp, #16
	nop
	add r12, r10, r5
	ldr r4, [r12, #8]
	add r12, r10, r5
	str r4, [r12, #8]
	bx lr
	push {r4}
	pop {r4}
	sub r4, r5, r6
	add r4, r5, r6
	bkpt #0
	nop
	ldr r4, [r11, #32]
	add r12, r10, r6
	bx r12
	mov r4, r5
	vmul.f32 s4, s8, s12
	vmul.f32 s5, s9, s13
	vmul.f32 s6, s10, s14
	vmul.f32 s7, s11, s15
	vabs.f32 s4, s8
	vabs.f32 s5, s9
	vabs.f32 s6, s10
	vabs.f32 s7, s11
	tst r4, #1
	vmovne.f32 s4, s12
	vmoveq.f32 s4, s8
	tst r4, #2
	vmovne.f32 s5, s13
	vmoveq.f32 s5, s9
	tst r4, #4
	vmovne.f32 s6, s14
	vmoveq.f32 s6, s10
	tst r4, #8
	vmovne.f32 s7, s15
	vmoveq.f32 s7, s11
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
	vmov.f32 s4, s10
	vmov.f32 s5, s9
	vmov.f32 s6, s8
	vmov.f32 s7, s11
	vsqrt.f32 s4, s8
	vsqrt.f32 s5, s9
	vsqrt.f32 s6, s10
	vsqrt.f32 s7, s11
.Lsnippet_end:
	bx lr
