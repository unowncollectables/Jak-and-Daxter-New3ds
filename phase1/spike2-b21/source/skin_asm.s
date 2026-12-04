@ skin_asm.s -- VFP assembly fast path for the merc skinning buckets
@ 1+2 (Jak 1 New 3DS port, Phase 1, Build 10).
@
@ The ARM11 MPCore has no NEON; its VFPv2 is the only float SIMD-ish
@ resource, and GCC's compiled version of the C bucket loops reloads
@ every matrix element with individual vldr instructions and keeps
@ the three row chains mostly serial (~64 instructions for a
@ bucket-1 vertex). These loops batch-load each 3x4 matrix with one
@ vldmia and interleave the three independent row chains so the VFP
@ pipeline stays fed.
@
@ void skinopt_buckets12_asm(const skinopt_layout* L, const float* pal,
@                            float* out)
@   r0 = L, r1 = pal (the including TU's skinopt_pal), r2 = out.
@   Layout offsets (asserted in skin_opt.h for 32-bit builds):
@   n1=4, n2=8, pos=16, b1=20, w1=24, b2=28, w2=32.
@
@ Numerics: the instruction sequences reproduce the C bucket loops'
@ expression trees exactly -- per row ((M0 x + M1 y) + M2 z) + M3,
@ then x weight; bucket 2 forms wa*tA and wb*tB and adds them.
@ vmla on VFPv2 is a rounded multiply followed by a rounded add
@ (the fused VFMA does not exist on this core), so asm and C agree
@ bit for bit; bench_skin.c under qemu-arm verifies this over the
@ full 90 s idle cycle.
@
@ Register use: s0-s15 scratch, s16-s27 (bucket 2's second matrix)
@ -- d8-d15 are callee-saved per AAPCS and are pushed/popped.

	.syntax unified
	.arch armv6k
	.fpu vfpv2
	.text
	.align 2
	.global skinopt_buckets12_asm
	.type skinopt_buckets12_asm, %function
skinopt_buckets12_asm:
	push {r4-r9, lr}
	vpush {d8-d15}

	@ ---- Bucket 1 -------------------------------------------------
	ldr r3, [r0, #4]            @ n1
	cmp r3, #0
	beq .Lb2_setup
	ldr r4, [r0, #16]           @ pos cursor
	ldr r5, [r0, #20]           @ b1 cursor
	ldr r6, [r0, #24]           @ w1 cursor
	mov r7, r2                  @ out cursor
.Lb1_loop:
	ldrb r8, [r5], #1           @ bone index
	add r9, r1, r8, lsl #4
	add r9, r9, r8, lsl #5      @ pal + idx*48
	vldmia r4!, {s12-s14}       @ x, y, z
	vldmia r9, {s0-s11}         @ the 3x4 matrix
	vldr s15, [r6]              @ w
	add r6, r6, #4
	vmul.f32 s0, s0, s12
	vmul.f32 s4, s4, s12
	vmul.f32 s8, s8, s12
	vmla.f32 s0, s1, s13
	vmla.f32 s4, s5, s13
	vmla.f32 s8, s9, s13
	vmla.f32 s0, s2, s14
	vmla.f32 s4, s6, s14
	vmla.f32 s8, s10, s14
	vadd.f32 s0, s0, s3
	vadd.f32 s4, s4, s7
	vadd.f32 s8, s8, s11
	vmul.f32 s0, s0, s15
	vmul.f32 s4, s4, s15
	vmul.f32 s8, s8, s15
	vstr s0, [r7]
	vstr s4, [r7, #4]
	vstr s8, [r7, #8]
	add r7, r7, #12
	subs r3, r3, #1
	bne .Lb1_loop

	@ ---- Bucket 2 -------------------------------------------------
.Lb2_setup:
	ldr r3, [r0, #8]            @ n2
	cmp r3, #0
	beq .Ldone
	ldr r4, [r0, #4]            @ n1
	ldr r5, [r0, #16]           @ pos base
	add r5, r5, r4, lsl #2
	add r5, r5, r4, lsl #3      @ pos + n1*12
	mov r7, r2
	add r7, r7, r4, lsl #2
	add r7, r7, r4, lsl #3      @ out + n1*12
	mov r4, r5                  @ pos cursor
	ldr r5, [r0, #28]           @ b2 cursor
	ldr r6, [r0, #32]           @ w2 cursor
	push {r10, r11}
.Lb2_loop:
	ldrb r8, [r5], #1           @ bone A
	ldrb r9, [r5], #1           @ bone B
	add r10, r1, r8, lsl #4
	add r10, r10, r8, lsl #5    @ pal + A*48
	add r11, r1, r9, lsl #4
	add r11, r11, r9, lsl #5    @ pal + B*48
	vldmia r4!, {s12-s14}       @ x, y, z
	vldmia r10, {s0-s11}        @ A
	vldmia r11, {s16-s27}       @ B
	vldr s15, [r6]              @ wa
	vldr s28, [r6, #4]          @ wb
	add r6, r6, #8
	@ row 0: A s0-s3, B s16-s19
	vmul.f32 s0, s0, s12
	vmul.f32 s16, s16, s12
	vmla.f32 s0, s1, s13
	vmla.f32 s16, s17, s13
	vmla.f32 s0, s2, s14
	vmla.f32 s16, s18, s14
	vadd.f32 s0, s0, s3
	vadd.f32 s16, s16, s19
	vmul.f32 s0, s0, s15
	vmla.f32 s0, s16, s28       @ tA*wa + tB*wb (vmla: rounded product, then add)
	@ row 1: A s4-s7, B s20-s23
	vmul.f32 s4, s4, s12
	vmul.f32 s20, s20, s12
	vmla.f32 s4, s5, s13
	vmla.f32 s20, s21, s13
	vmla.f32 s4, s6, s14
	vmla.f32 s20, s22, s14
	vadd.f32 s4, s4, s7
	vadd.f32 s20, s20, s23
	vmul.f32 s4, s4, s15
	vmla.f32 s4, s20, s28
	@ row 2: A s8-s11, B s24-s27
	vmul.f32 s8, s8, s12
	vmul.f32 s24, s24, s12
	vmla.f32 s8, s9, s13
	vmla.f32 s24, s25, s13
	vmla.f32 s8, s10, s14
	vmla.f32 s24, s26, s14
	vadd.f32 s8, s8, s11
	vadd.f32 s24, s24, s27
	vmul.f32 s8, s8, s15
	vmla.f32 s8, s24, s28
	vstr s0, [r7]
	vstr s4, [r7, #4]
	vstr s8, [r7, #8]
	add r7, r7, #12
	subs r3, r3, #1
	bne .Lb2_loop
	pop {r10, r11}
.Ldone:
	vpop {d8-d15}
	pop {r4-r9, pc}
	.size skinopt_buckets12_asm, .-skinopt_buckets12_asm

@ ---- Lane C round 2: split entries --------------------------------
@ skinopt_bucket1_unit_asm: bucket 1 for layouts whose every bucket-1
@ weight is exactly 1.0f (skinopt_layout.b1_unit, checked at load).
@ Same expression trees as the bucket-1 loop above minus the weight
@ load and the final multiply by w: multiplication by 1.0f is exact
@ in IEEE arithmetic, so the output is bit-identical to the weighted
@ path for all finite inputs (qemu-verified, skin-round2.md).
	.align 2
	.global skinopt_bucket1_unit_asm
	.type skinopt_bucket1_unit_asm, %function
skinopt_bucket1_unit_asm:
	push {r4-r9, lr}
	ldr r3, [r0, #4]            @ n1
	cmp r3, #0
	beq .Lu_done
	ldr r4, [r0, #16]           @ pos cursor
	ldr r5, [r0, #20]           @ b1 cursor
	mov r7, r2                  @ out cursor
.Lu_loop:
	ldrb r8, [r5], #1           @ bone index
	add r9, r1, r8, lsl #4
	add r9, r9, r8, lsl #5      @ pal + idx*48
	vldmia r4!, {s12-s14}       @ x, y, z
	vldmia r9, {s0-s11}         @ the 3x4 matrix
	vmul.f32 s0, s0, s12
	vmul.f32 s4, s4, s12
	vmul.f32 s8, s8, s12
	vmla.f32 s0, s1, s13
	vmla.f32 s4, s5, s13
	vmla.f32 s8, s9, s13
	vmla.f32 s0, s2, s14
	vmla.f32 s4, s6, s14
	vmla.f32 s8, s10, s14
	vadd.f32 s0, s0, s3
	vadd.f32 s4, s4, s7
	vadd.f32 s8, s8, s11
	vstr s0, [r7]
	vstr s4, [r7, #4]
	vstr s8, [r7, #8]
	add r7, r7, #12
	subs r3, r3, #1
	bne .Lu_loop
.Lu_done:
	pop {r4-r9, pc}
	.size skinopt_bucket1_unit_asm, .-skinopt_bucket1_unit_asm

@ skinopt_bucket2_asm: bucket 2 standalone -- the identical
@ instruction sequence to the bucket-2 half of skinopt_buckets12_asm
@ above, with its own prologue/epilogue.
	.align 2
	.global skinopt_bucket2_asm
	.type skinopt_bucket2_asm, %function
skinopt_bucket2_asm:
	push {r4-r9, lr}
	vpush {d8-d15}
	ldr r3, [r0, #8]            @ n2
	cmp r3, #0
	beq .Lv_done
	ldr r4, [r0, #4]            @ n1
	ldr r5, [r0, #16]           @ pos base
	add r5, r5, r4, lsl #2
	add r5, r5, r4, lsl #3      @ pos + n1*12
	mov r7, r2
	add r7, r7, r4, lsl #2
	add r7, r7, r4, lsl #3      @ out + n1*12
	mov r4, r5                  @ pos cursor
	ldr r5, [r0, #28]           @ b2 cursor
	ldr r6, [r0, #32]           @ w2 cursor
	push {r10, r11}
.Lv_loop:
	ldrb r8, [r5], #1           @ bone A
	ldrb r9, [r5], #1           @ bone B
	add r10, r1, r8, lsl #4
	add r10, r10, r8, lsl #5    @ pal + A*48
	add r11, r1, r9, lsl #4
	add r11, r11, r9, lsl #5    @ pal + B*48
	vldmia r4!, {s12-s14}       @ x, y, z
	vldmia r10, {s0-s11}        @ A
	vldmia r11, {s16-s27}       @ B
	vldr s15, [r6]              @ wa
	vldr s28, [r6, #4]          @ wb
	add r6, r6, #8
	vmul.f32 s0, s0, s12
	vmul.f32 s16, s16, s12
	vmla.f32 s0, s1, s13
	vmla.f32 s16, s17, s13
	vmla.f32 s0, s2, s14
	vmla.f32 s16, s18, s14
	vadd.f32 s0, s0, s3
	vadd.f32 s16, s16, s19
	vmul.f32 s0, s0, s15
	vmla.f32 s0, s16, s28
	vmul.f32 s4, s4, s12
	vmul.f32 s20, s20, s12
	vmla.f32 s4, s5, s13
	vmla.f32 s20, s21, s13
	vmla.f32 s4, s6, s14
	vmla.f32 s20, s22, s14
	vadd.f32 s4, s4, s7
	vadd.f32 s20, s20, s23
	vmul.f32 s4, s4, s15
	vmla.f32 s4, s20, s28
	vmul.f32 s8, s8, s12
	vmul.f32 s24, s24, s12
	vmla.f32 s8, s9, s13
	vmla.f32 s24, s25, s13
	vmla.f32 s8, s10, s14
	vmla.f32 s24, s26, s14
	vadd.f32 s8, s8, s11
	vadd.f32 s24, s24, s27
	vmul.f32 s8, s8, s15
	vmla.f32 s8, s24, s28
	vstr s0, [r7]
	vstr s4, [r7, #4]
	vstr s8, [r7, #8]
	add r7, r7, #12
	subs r3, r3, #1
	bne .Lv_loop
	pop {r10, r11}
.Lv_done:
	vpop {d8-d15}
	pop {r4-r9, pc}
	.size skinopt_bucket2_asm, .-skinopt_bucket2_asm
	.section .note.GNU-stack,"",%progbits
