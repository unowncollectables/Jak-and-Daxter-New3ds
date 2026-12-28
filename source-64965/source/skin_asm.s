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

@ ------------------------------------------------------------------
@ Build 24 (skinning round 3): run-loop buckets over the sorted
@ layout's run tables (phase1/skinning-r3/). Adapted from the
@ lane's prototype (skin_r3_asm.s, flat-arg ABI) to this file's
@ (L, pal, out) layout-struct ABI. One run = consecutive vertices
@ sharing a bone key: the run's palette matrix is loaded ONCE into
@ VFP registers and kept across the run (the round-2 loops above
@ re-load 48 B per vertex). Per-vertex arithmetic is the identical
@ instruction sequence per row as the proven loops, so outputs are
@ bit-identical to the C reference (host-gated, bench_r3.c).
@
@ Layout offsets (asserted in skin_opt.h): n1=4, pos=16, w2=32,
@ nruns1=52, r1_bone=56, r1_len=60, nruns2=64, r2_a=68, r2_b=72,
@ r2_len=76.
@
@ void skinr3_b1_unit_asm(const skinopt_layout* L, const float* pal,
@                         float* out)
@   Bucket 1, unit weights (caller guarantees layout.b1_unit).
@   Matrix in s16-s27 (d8-d13 pushed), pos s12-s14, rows s0-s2.
	.align 2
	.global skinr3_b1_unit_asm
	.type skinr3_b1_unit_asm, %function
skinr3_b1_unit_asm:
	push {r4-r9, lr}
	vpush {d8-d13}
	mov r4, r1                  @ pal
	mov r5, r2                  @ out cursor
	ldr r6, [r0, #16]           @ pos cursor
	ldr r7, [r0, #56]           @ r1_bone cursor
	ldr r8, [r0, #60]           @ r1_len cursor
	ldr r9, [r0, #52]           @ nruns1
	cmp r9, #0
	beq .Lr1_done
.Lr1_run:
	ldrb r0, [r7], #1           @ run bone
	add r3, r4, r0, lsl #4
	add r3, r3, r0, lsl #5      @ pal + bone*48
	vldmia r3, {s16-s27}        @ the run's 3x4, loaded ONCE
	ldr r0, [r8], #4            @ run length
.Lr1_vert:
	vldmia r6!, {s12-s14}       @ x, y, z
	vmul.f32 s0, s16, s12
	vmla.f32 s0, s17, s13
	vmla.f32 s0, s18, s14
	vadd.f32 s0, s0, s19
	vmul.f32 s1, s20, s12
	vmla.f32 s1, s21, s13
	vmla.f32 s1, s22, s14
	vadd.f32 s1, s1, s23
	vmul.f32 s2, s24, s12
	vmla.f32 s2, s25, s13
	vmla.f32 s2, s26, s14
	vadd.f32 s2, s2, s27
	vstr s0, [r5]
	vstr s1, [r5, #4]
	vstr s2, [r5, #8]
	add r5, r5, #12
	subs r0, r0, #1
	bne .Lr1_vert
	subs r9, r9, #1
	bne .Lr1_run
.Lr1_done:
	vpop {d8-d13}
	pop {r4-r9, pc}
	.size skinr3_b1_unit_asm, .-skinr3_b1_unit_asm

@ void skinr3_b2_asm(const skinopt_layout* L, const float* pal,
@                    float* out)
@   Bucket 2 over the run tables. A in s8-s19, B in s20-s31 (both
@   loaded once per run), pos s2-s4, weights s5-s6, rows s0-s1.
@   d8-d15 pushed (they cover s16-s31).
	.align 2
	.global skinr3_b2_asm
	.type skinr3_b2_asm, %function
skinr3_b2_asm:
	push {r4-r11, lr}
	vpush {d8-d15}
	ldr r3, [r0, #4]            @ n1
	ldr r6, [r0, #16]           @ pos base
	add r6, r6, r3, lsl #2
	add r6, r6, r3, lsl #3      @ pos + n1*12 (bucket-2 segment)
	mov r8, r2
	add r8, r8, r3, lsl #2
	add r8, r8, r3, lsl #3      @ out + n1*12
	ldr r7, [r0, #32]           @ w2 cursor
	ldr r11, [r0, #68]          @ r2_a cursor
	ldr r3, [r0, #72]           @ r2_b cursor
	ldr r4, [r0, #76]           @ r2_len cursor
	ldr r5, [r0, #64]           @ nruns2
	mov r10, r1                 @ pal
	cmp r5, #0
	beq .Lr2_done
.Lr2_run:
	ldrb r9, [r11], #1          @ bone A
	add r0, r10, r9, lsl #4
	add r0, r0, r9, lsl #5      @ pal + A*48
	vldmia r0, {s8-s19}         @ A, loaded ONCE per run
	ldrb r9, [r3], #1           @ bone B
	add r0, r10, r9, lsl #4
	add r0, r0, r9, lsl #5      @ pal + B*48
	vldmia r0, {s20-s31}        @ B, loaded ONCE per run
	ldr r9, [r4], #4            @ run length
.Lr2_vert:
	vldmia r6!, {s2-s4}         @ x, y, z
	vldr s5, [r7]               @ wa
	vldr s6, [r7, #4]           @ wb
	add r7, r7, #8
	@ row 0: A s8-s11, B s20-s23
	vmul.f32 s0, s8, s2
	vmul.f32 s1, s20, s2
	vmla.f32 s0, s9, s3
	vmla.f32 s1, s21, s3
	vmla.f32 s0, s10, s4
	vmla.f32 s1, s22, s4
	vadd.f32 s0, s0, s11
	vadd.f32 s1, s1, s23
	vmul.f32 s0, s0, s5
	vmla.f32 s0, s1, s6
	vstr s0, [r8]
	@ row 1: A s12-s15, B s24-s27
	vmul.f32 s0, s12, s2
	vmul.f32 s1, s24, s2
	vmla.f32 s0, s13, s3
	vmla.f32 s1, s25, s3
	vmla.f32 s0, s14, s4
	vmla.f32 s1, s26, s4
	vadd.f32 s0, s0, s15
	vadd.f32 s1, s1, s27
	vmul.f32 s0, s0, s5
	vmla.f32 s0, s1, s6
	vstr s0, [r8, #4]
	@ row 2: A s16-s19, B s28-s31
	vmul.f32 s0, s16, s2
	vmul.f32 s1, s28, s2
	vmla.f32 s0, s17, s3
	vmla.f32 s1, s29, s3
	vmla.f32 s0, s18, s4
	vmla.f32 s1, s30, s4
	vadd.f32 s0, s0, s19
	vadd.f32 s1, s1, s31
	vmul.f32 s0, s0, s5
	vmla.f32 s0, s1, s6
	vstr s0, [r8, #8]
	add r8, r8, #12
	subs r9, r9, #1
	bne .Lr2_vert
	subs r5, r5, #1
	bne .Lr2_run
.Lr2_done:
	vpop {d8-d15}
	pop {r4-r11, pc}
	.size skinr3_b2_asm, .-skinr3_b2_asm
	.section .note.GNU-stack,"",%progbits
