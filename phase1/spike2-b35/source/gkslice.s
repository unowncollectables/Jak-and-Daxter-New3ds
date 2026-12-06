	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text
	.set __gk_symoff_vector_length, 16
	.set __gk_symoff_gk_suspend, 24
	.set __gk_symoff_gk_throw, 32
	.set __gk_symoff_gk_pool_alloc, 40
	.set __gk_symoff_gk_exit_process, 48
	.set __gk_symoff_vector_dot, 56
	.set __gk_symoff_vector_plus_bang, 64
	.set __gk_symoff_vector_plus_star_bang, 72
	.set __gk_symoff_vector_cross_bang, 80
	.set __gk_symoff_vector_normalize_bang, 88
	.set __gk_symoff_vector_matrix_star_bang, 96
	.set __gk_symoff_quaternion_star_bang, 104
	.set __gk_symoff_matrix_star_bang, 112
	.set __gk_symoff_gk_proc_suspend_test, 120
	.set __gk_symoff_gk_proc_throw_test, 128
	.set __gk_symoff_gk_proc_pool_test, 136

	.global gkfn_vector_dot
	.type gkfn_vector_dot, %function
gkfn_vector_dot:
	push {lr}
.Lgk0_0:
.Lgk0_1:
.Lgk0_2:
.Lgk0_3:
	ldr r12, =gk_static_0
	vldr s12, [r12]
.Lgk0_4:
.Lgk0_5:
.Lgk0_6:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk0_7:
.Lgk0_8:
	add r12, r10, r1
	vldr s4, [r12]
.Lgk0_9:
	vmul.f32 s8, s8, s4
.Lgk0_10:
	vadd.f32 s12, s12, s8
.Lgk0_11:
.Lgk0_12:
.Lgk0_13:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk0_14:
.Lgk0_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s4, [r12]
.Lgk0_16:
	vmul.f32 s8, s8, s4
.Lgk0_17:
	vadd.f32 s12, s12, s8
.Lgk0_18:
.Lgk0_19:
.Lgk0_20:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk0_21:
.Lgk0_22:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk0_23:
	vmul.f32 s8, s8, s4
.Lgk0_24:
	vadd.f32 s12, s12, s8
.Lgk0_25:
.Lgk0_26:
.Lgk0_27:
	vmov r0, s12
.Lgk0_28:
.Lgk0_29:
	pop {pc}
	.size gkfn_vector_dot, .-gkfn_vector_dot
	.ltorg

	.global gkfn_vector_length
	.type gkfn_vector_length, %function
gkfn_vector_length:
	push {lr}
.Lgk1_0:
.Lgk1_1:
.Lgk1_2:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk1_3:
.Lgk1_4:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk1_5:
	vmul.f32 s12, s12, s8
.Lgk1_6:
.Lgk1_7:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk1_8:
.Lgk1_9:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk1_10:
	vmul.f32 s8, s8, s4
.Lgk1_11:
	vadd.f32 s12, s12, s8
.Lgk1_12:
.Lgk1_13:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk1_14:
.Lgk1_15:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk1_16:
	vmul.f32 s8, s8, s4
.Lgk1_17:
	vadd.f32 s12, s12, s8
.Lgk1_18:
	mov r3, #0
.Lgk1_19:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk1_20:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk1_41
.Lgk1_21:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk1_22:
.Lgk1_23:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk1_24:
	vmul.f32 s12, s12, s8
.Lgk1_25:
.Lgk1_26:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk1_27:
.Lgk1_28:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk1_29:
	vmul.f32 s8, s8, s4
.Lgk1_30:
	vadd.f32 s12, s12, s8
.Lgk1_31:
.Lgk1_32:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk1_33:
.Lgk1_34:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk1_35:
	vmul.f32 s8, s8, s4
.Lgk1_36:
	vadd.f32 s12, s12, s8
.Lgk1_37:
	ldr r12, =gk_static_1
	vldr s8, [r12]
.Lgk1_38:
	vsub.f32 s8, s8, s12
.Lgk1_39:
	vmov r3, s8
.Lgk1_40:
	b .Lgk1_58
.Lgk1_41:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk1_42:
.Lgk1_43:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk1_44:
	vmul.f32 s12, s12, s8
.Lgk1_45:
.Lgk1_46:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk1_47:
.Lgk1_48:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk1_49:
	vmul.f32 s8, s8, s4
.Lgk1_50:
	vadd.f32 s12, s12, s8
.Lgk1_51:
.Lgk1_52:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk1_53:
.Lgk1_54:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk1_55:
	vmul.f32 s8, s8, s4
.Lgk1_56:
	vadd.f32 s12, s12, s8
.Lgk1_57:
	vmov r3, s12
.Lgk1_58:
	vmov s12, r3
.Lgk1_59:
	vsqrt.f32 s12, s12
.Lgk1_60:
	vmov r0, s12
.Lgk1_61:
.Lgk1_62:
	pop {pc}
	.size gkfn_vector_length, .-gkfn_vector_length
	.ltorg

	.global gkfn_vector_plus_bang
	.type gkfn_vector_plus_bang, %function
gkfn_vector_plus_bang:
	push {lr}
.Lgk2_0:
.Lgk2_1:
.Lgk2_2:
.Lgk2_3:
.Lgk2_4:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk2_5:
.Lgk2_6:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk2_7:
	vadd.f32 s12, s12, s8
.Lgk2_8:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk2_9:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk2_10:
.Lgk2_11:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk2_12:
	vadd.f32 s12, s12, s8
.Lgk2_13:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk2_14:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk2_15:
.Lgk2_16:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk2_17:
	vadd.f32 s12, s12, s8
.Lgk2_18:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk2_19:
	add r12, r10, r1
	add r12, r12, #12
	vldr s12, [r12]
.Lgk2_20:
.Lgk2_21:
	add r12, r10, r2
	add r12, r12, #12
	vldr s8, [r12]
.Lgk2_22:
	vadd.f32 s12, s12, s8
.Lgk2_23:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk2_24:
.Lgk2_25:
	pop {pc}
	.size gkfn_vector_plus_bang, .-gkfn_vector_plus_bang
	.ltorg

	.global gkfn_vector_plus_star_bang
	.type gkfn_vector_plus_star_bang, %function
gkfn_vector_plus_star_bang:
	push {lr}
.Lgk3_0:
.Lgk3_1:
.Lgk3_2:
.Lgk3_3:
.Lgk3_4:
.Lgk3_5:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk3_6:
.Lgk3_7:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk3_8:
.Lgk3_9:
	vmov s4, r3
.Lgk3_10:
	vmul.f32 s8, s8, s4
.Lgk3_11:
	vadd.f32 s12, s12, s8
.Lgk3_12:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk3_13:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk3_14:
.Lgk3_15:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk3_16:
.Lgk3_17:
	vmov s4, r3
.Lgk3_18:
	vmul.f32 s8, s8, s4
.Lgk3_19:
	vadd.f32 s12, s12, s8
.Lgk3_20:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk3_21:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk3_22:
.Lgk3_23:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk3_24:
.Lgk3_25:
	vmov s4, r3
.Lgk3_26:
	vmul.f32 s8, s8, s4
.Lgk3_27:
	vadd.f32 s12, s12, s8
.Lgk3_28:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk3_29:
	add r12, r10, r1
	add r12, r12, #12
	vldr s12, [r12]
.Lgk3_30:
.Lgk3_31:
	add r12, r10, r2
	add r12, r12, #12
	vldr s8, [r12]
.Lgk3_32:
.Lgk3_33:
	vmov s4, r3
.Lgk3_34:
	vmul.f32 s8, s8, s4
.Lgk3_35:
	vadd.f32 s12, s12, s8
.Lgk3_36:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk3_37:
.Lgk3_38:
	pop {pc}
	.size gkfn_vector_plus_star_bang, .-gkfn_vector_plus_star_bang
	.ltorg

	.global gkfn_vector_cross_bang
	.type gkfn_vector_cross_bang, %function
gkfn_vector_cross_bang:
	push {lr}
.Lgk4_0:
.Lgk4_1:
.Lgk4_2:
.Lgk4_3:
.Lgk4_4:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk4_5:
.Lgk4_6:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk4_7:
	vmul.f32 s12, s12, s8
.Lgk4_8:
.Lgk4_9:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk4_10:
.Lgk4_11:
	add r12, r10, r2
	add r12, r12, #4
	vldr s4, [r12]
.Lgk4_12:
	vmul.f32 s8, s8, s4
.Lgk4_13:
	vsub.f32 s12, s12, s8
.Lgk4_14:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk4_15:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk4_16:
.Lgk4_17:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk4_18:
	vmul.f32 s12, s12, s8
.Lgk4_19:
.Lgk4_20:
	add r12, r10, r1
	vldr s8, [r12]
.Lgk4_21:
.Lgk4_22:
	add r12, r10, r2
	add r12, r12, #8
	vldr s4, [r12]
.Lgk4_23:
	vmul.f32 s8, s8, s4
.Lgk4_24:
	vsub.f32 s12, s12, s8
.Lgk4_25:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk4_26:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk4_27:
.Lgk4_28:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk4_29:
	vmul.f32 s12, s12, s8
.Lgk4_30:
.Lgk4_31:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk4_32:
.Lgk4_33:
	add r12, r10, r2
	vldr s4, [r12]
.Lgk4_34:
	vmul.f32 s8, s8, s4
.Lgk4_35:
	vsub.f32 s12, s12, s8
.Lgk4_36:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk4_37:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk4_38:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk4_39:
.Lgk4_40:
	pop {pc}
	.size gkfn_vector_cross_bang, .-gkfn_vector_cross_bang
	.ltorg

	.global gkfn_vector_normalize_bang
	.type gkfn_vector_normalize_bang, %function
gkfn_vector_normalize_bang:
	push {r4, lr}
.Lgk5_0:
.Lgk5_1:
	mov r4, r0
.Lgk5_2:
.Lgk5_3:
	vmov s16, r1
.Lgk5_4:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk5_5:
	mov r0, r4
.Lgk5_6:
.Lgk5_7:
	add r12, r10, r3
	blx r12
.Lgk5_8:
.Lgk5_9:
	vmov s12, r0
.Lgk5_10:
	ldr r12, =gk_static_2
	vldr s8, [r12]
.Lgk5_11:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk5_15
.Lgk5_12:
.Lgk5_13:
	vdiv.f32 s16, s16, s12
.Lgk5_14:
	b .Lgk5_24
.Lgk5_15:
	ldr r3, =0x7f7fffff
.Lgk5_16:
	ldr r2, =0x80000000
.Lgk5_17:
	vmov r1, s16
.Lgk5_18:
	and r1, r1, r2
.Lgk5_19:
	eor r3, r3, r1
.Lgk5_20:
	vmov r1, s12
.Lgk5_21:
	and r1, r1, r2
.Lgk5_22:
	eor r3, r3, r1
.Lgk5_23:
	vmov s16, r3
.Lgk5_24:
.Lgk5_25:
	add r12, r10, r4
	vldr s12, [r12]
.Lgk5_26:
.Lgk5_27:
	vmul.f32 s12, s12, s16
.Lgk5_28:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk5_29:
	add r12, r10, r4
	add r12, r12, #4
	vldr s12, [r12]
.Lgk5_30:
.Lgk5_31:
	vmul.f32 s12, s12, s16
.Lgk5_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk5_33:
	add r12, r10, r4
	add r12, r12, #8
	vldr s12, [r12]
.Lgk5_34:
.Lgk5_35:
	vmul.f32 s12, s12, s16
.Lgk5_36:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk5_37:
	add r12, r10, r4
	add r12, r12, #12
	vldr s12, [r12]
.Lgk5_38:
.Lgk5_39:
	vmul.f32 s12, s12, s16
.Lgk5_40:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk5_41:
.Lgk5_42:
	mov r0, r4
.Lgk5_43:
	pop {r4, pc}
	.size gkfn_vector_normalize_bang, .-gkfn_vector_normalize_bang
	.ltorg

	.global gkfn_vector_matrix_star_bang
	.type gkfn_vector_matrix_star_bang, %function
gkfn_vector_matrix_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
.Lgk6_0:
.Lgk6_1:
.Lgk6_2:
.Lgk6_3:
.Lgk6_4:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk6_5:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk6_6:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk6_7:
	add r12, r10, r1
	add r12, r12, #12
	vldr s0, [r12]
.Lgk6_8:
.Lgk6_9:
.Lgk6_10:
.Lgk6_11:
.Lgk6_12:
	vmov.f32 s16, s12
.Lgk6_13:
	add r12, r10, r2
	vldr s20, [r12]
.Lgk6_14:
	vmul.f32 s16, s16, s20
.Lgk6_15:
.Lgk6_16:
	vmov.f32 s20, s8
.Lgk6_17:
	add r12, r10, r2
	add r12, r12, #16
	vldr s24, [r12]
.Lgk6_18:
	vmul.f32 s20, s20, s24
.Lgk6_19:
	vadd.f32 s16, s16, s20
.Lgk6_20:
.Lgk6_21:
	vmov.f32 s20, s4
.Lgk6_22:
	add r12, r10, r2
	add r12, r12, #32
	vldr s24, [r12]
.Lgk6_23:
	vmul.f32 s20, s20, s24
.Lgk6_24:
.Lgk6_25:
	vmov.f32 s24, s0
.Lgk6_26:
	add r12, r10, r2
	add r12, r12, #48
	vldr s28, [r12]
.Lgk6_27:
	vmul.f32 s24, s24, s28
.Lgk6_28:
	vadd.f32 s20, s20, s24
.Lgk6_29:
	vadd.f32 s16, s16, s20
.Lgk6_30:
	add r12, r10, r0
	vstr s16, [r12]
.Lgk6_31:
	vmov.f32 s16, s12
.Lgk6_32:
	add r12, r10, r2
	add r12, r12, #4
	vldr s20, [r12]
.Lgk6_33:
	vmul.f32 s16, s16, s20
.Lgk6_34:
.Lgk6_35:
	vmov.f32 s20, s8
.Lgk6_36:
	add r12, r10, r2
	add r12, r12, #20
	vldr s24, [r12]
.Lgk6_37:
	vmul.f32 s20, s20, s24
.Lgk6_38:
	vadd.f32 s16, s16, s20
.Lgk6_39:
.Lgk6_40:
	vmov.f32 s20, s4
.Lgk6_41:
	add r12, r10, r2
	add r12, r12, #36
	vldr s24, [r12]
.Lgk6_42:
	vmul.f32 s20, s20, s24
.Lgk6_43:
.Lgk6_44:
	vmov.f32 s24, s0
.Lgk6_45:
	add r12, r10, r2
	add r12, r12, #52
	vldr s28, [r12]
.Lgk6_46:
	vmul.f32 s24, s24, s28
.Lgk6_47:
	vadd.f32 s20, s20, s24
.Lgk6_48:
	vadd.f32 s16, s16, s20
.Lgk6_49:
	add r12, r10, r0
	add r12, r12, #4
	vstr s16, [r12]
.Lgk6_50:
	vmov.f32 s16, s12
.Lgk6_51:
	add r12, r10, r2
	add r12, r12, #8
	vldr s20, [r12]
.Lgk6_52:
	vmul.f32 s16, s16, s20
.Lgk6_53:
.Lgk6_54:
	vmov.f32 s20, s8
.Lgk6_55:
	add r12, r10, r2
	add r12, r12, #24
	vldr s24, [r12]
.Lgk6_56:
	vmul.f32 s20, s20, s24
.Lgk6_57:
	vadd.f32 s16, s16, s20
.Lgk6_58:
.Lgk6_59:
	vmov.f32 s20, s4
.Lgk6_60:
	add r12, r10, r2
	add r12, r12, #40
	vldr s24, [r12]
.Lgk6_61:
	vmul.f32 s20, s20, s24
.Lgk6_62:
.Lgk6_63:
	vmov.f32 s24, s0
.Lgk6_64:
	add r12, r10, r2
	add r12, r12, #56
	vldr s28, [r12]
.Lgk6_65:
	vmul.f32 s24, s24, s28
.Lgk6_66:
	vadd.f32 s20, s20, s24
.Lgk6_67:
	vadd.f32 s16, s16, s20
.Lgk6_68:
	add r12, r10, r0
	add r12, r12, #8
	vstr s16, [r12]
.Lgk6_69:
.Lgk6_70:
	add r12, r10, r2
	add r12, r12, #12
	vldr s16, [r12]
.Lgk6_71:
	vmul.f32 s12, s12, s16
.Lgk6_72:
.Lgk6_73:
.Lgk6_74:
	add r12, r10, r2
	add r12, r12, #28
	vldr s16, [r12]
.Lgk6_75:
	vmul.f32 s8, s8, s16
.Lgk6_76:
	vadd.f32 s12, s12, s8
.Lgk6_77:
.Lgk6_78:
.Lgk6_79:
	add r12, r10, r2
	add r12, r12, #44
	vldr s8, [r12]
.Lgk6_80:
	vmul.f32 s4, s4, s8
.Lgk6_81:
.Lgk6_82:
.Lgk6_83:
	add r12, r10, r2
	add r12, r12, #60
	vldr s8, [r12]
.Lgk6_84:
	vmul.f32 s0, s0, s8
.Lgk6_85:
	vadd.f32 s4, s4, s0
.Lgk6_86:
	vadd.f32 s12, s12, s4
.Lgk6_87:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk6_88:
.Lgk6_89:
.Lgk6_90:
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_matrix_star_bang, .-gkfn_vector_matrix_star_bang
	.ltorg

	.global gkfn_quaternion_star_bang
	.type gkfn_quaternion_star_bang, %function
gkfn_quaternion_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #56
.Lgk7_0:
.Lgk7_1:
	str r0, [sp, #8]
.Lgk7_2:
.Lgk7_3:
.Lgk7_4:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk7_5:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk7_6:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk7_7:
	add r12, r10, r1
	add r12, r12, #12
	vldr s0, [r12]
.Lgk7_8:
	add r12, r10, r2
	vldr s16, [r12]
.Lgk7_9:
	add r12, r10, r2
	add r12, r12, #4
	vldr s20, [r12]
.Lgk7_10:
	add r12, r10, r2
	add r12, r12, #8
	vldr s24, [r12]
.Lgk7_11:
	add r12, r10, r2
	add r12, r12, #12
	vldr s28, [r12]
.Lgk7_12:
	vstr s12, [sp, #16]
.Lgk7_13:
	vstr s8, [sp, #32]
.Lgk7_14:
	vstr s4, [sp, #48]
.Lgk7_15:
.Lgk7_16:
.Lgk7_17:
.Lgk7_18:
.Lgk7_19:
.Lgk7_20:
	vmov.f32 s12, s0
	vstr s12, [sp, #0]
.Lgk7_21:
	vldr s12, [sp, #0]
	vmul.f32 s12, s12, s16
	vstr s12, [sp, #0]
.Lgk7_22:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #24]
.Lgk7_23:
	vldr s12, [sp, #16]
	vmov.f32 s8, s12
.Lgk7_24:
	vmul.f32 s8, s8, s28
.Lgk7_25:
	vldr s12, [sp, #24]
	vadd.f32 s12, s12, s8
	vstr s12, [sp, #24]
.Lgk7_26:
	vldr s12, [sp, #24]
	vmov.f32 s8, s12
.Lgk7_27:
	vldr s12, [sp, #32]
	vmov.f32 s4, s12
	vstr s4, [sp, #40]
.Lgk7_28:
	vldr s12, [sp, #40]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #40]
.Lgk7_29:
	vldr s12, [sp, #40]
	vadd.f32 s8, s8, s12
.Lgk7_30:
.Lgk7_31:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk7_32:
	vmul.f32 s4, s4, s20
.Lgk7_33:
	vsub.f32 s8, s8, s4
.Lgk7_34:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s8, [r12]
.Lgk7_35:
	vmov.f32 s12, s0
.Lgk7_36:
	vmul.f32 s12, s12, s20
.Lgk7_37:
	vmov.f32 s8, s12
.Lgk7_38:
	vldr s12, [sp, #16]
	vmov.f32 s4, s12
.Lgk7_39:
	vmul.f32 s4, s4, s24
.Lgk7_40:
	vsub.f32 s8, s8, s4
.Lgk7_41:
.Lgk7_42:
	vldr s12, [sp, #32]
	vmov.f32 s4, s12
.Lgk7_43:
	vmul.f32 s4, s4, s28
.Lgk7_44:
	vadd.f32 s8, s8, s4
.Lgk7_45:
.Lgk7_46:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk7_47:
	vmul.f32 s4, s4, s16
.Lgk7_48:
	vsub.f32 s8, s8, s4
.Lgk7_49:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s8, [r12]
.Lgk7_50:
	vmov.f32 s12, s0
.Lgk7_51:
	vmul.f32 s12, s12, s24
.Lgk7_52:
	vmov.f32 s8, s12
.Lgk7_53:
	vldr s12, [sp, #16]
	vmov.f32 s4, s12
.Lgk7_54:
	vmul.f32 s4, s4, s20
.Lgk7_55:
	vsub.f32 s8, s8, s4
.Lgk7_56:
.Lgk7_57:
	vldr s12, [sp, #32]
	vmov.f32 s4, s12
.Lgk7_58:
	vmul.f32 s4, s4, s16
.Lgk7_59:
	vadd.f32 s8, s8, s4
.Lgk7_60:
.Lgk7_61:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk7_62:
	vmul.f32 s4, s4, s28
.Lgk7_63:
	vsub.f32 s8, s8, s4
.Lgk7_64:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vstr s8, [r12]
.Lgk7_65:
.Lgk7_66:
	vmul.f32 s0, s0, s28
.Lgk7_67:
.Lgk7_68:
	vldr s12, [sp, #16]
	vmov.f32 s8, s12
.Lgk7_69:
	vmul.f32 s8, s8, s16
.Lgk7_70:
	vsub.f32 s0, s0, s8
.Lgk7_71:
.Lgk7_72:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
.Lgk7_73:
	vmul.f32 s8, s8, s20
.Lgk7_74:
	vsub.f32 s0, s0, s8
.Lgk7_75:
.Lgk7_76:
	vldr s12, [sp, #48]
	vmov.f32 s8, s12
.Lgk7_77:
	vmul.f32 s8, s8, s24
.Lgk7_78:
	vsub.f32 s0, s0, s8
.Lgk7_79:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #12
	vstr s0, [r12]
.Lgk7_80:
.Lgk7_81:
	ldr r0, [sp, #8]
.Lgk7_82:
	add sp, sp, #56
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_star_bang, .-gkfn_quaternion_star_bang
	.ltorg

	.global gkfn_matrix_star_bang
	.type gkfn_matrix_star_bang, %function
gkfn_matrix_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #312
.Lgk8_0:
.Lgk8_1:
	str r0, [sp, #8]
.Lgk8_2:
	str r1, [sp, #16]
.Lgk8_3:
	str r2, [sp, #24]
.Lgk8_4:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
.Lgk8_5:
.Lgk8_6:
	ldr r3, [sp, #24]
	add r12, r10, r3
	vldr s8, [r12]
.Lgk8_7:
	vmul.f32 s12, s12, s8
.Lgk8_8:
.Lgk8_9:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s8, [r12]
.Lgk8_10:
.Lgk8_11:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #16
	vldr s4, [r12]
.Lgk8_12:
	vmul.f32 s8, s8, s4
.Lgk8_13:
	vadd.f32 s12, s12, s8
.Lgk8_14:
	vstr s12, [sp, #32]
.Lgk8_15:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s8, [r12]
.Lgk8_16:
.Lgk8_17:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #32
	vldr s4, [r12]
.Lgk8_18:
	vmul.f32 s8, s8, s4
.Lgk8_19:
.Lgk8_20:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk8_21:
.Lgk8_22:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #48
	vldr s0, [r12]
.Lgk8_23:
	vmul.f32 s4, s4, s0
.Lgk8_24:
	vadd.f32 s8, s8, s4
.Lgk8_25:
	vldr s12, [sp, #32]
	vadd.f32 s12, s12, s8
	vstr s12, [sp, #32]
.Lgk8_26:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s8, [r12]
.Lgk8_27:
.Lgk8_28:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #4
	vldr s4, [r12]
.Lgk8_29:
	vmul.f32 s8, s8, s4
.Lgk8_30:
.Lgk8_31:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s4, [r12]
.Lgk8_32:
.Lgk8_33:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #20
	vldr s0, [r12]
.Lgk8_34:
	vmul.f32 s4, s4, s0
.Lgk8_35:
	vadd.f32 s8, s8, s4
.Lgk8_36:
	vstr s8, [sp, #48]
.Lgk8_37:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk8_38:
.Lgk8_39:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #36
	vldr s0, [r12]
.Lgk8_40:
	vmul.f32 s4, s4, s0
.Lgk8_41:
.Lgk8_42:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s0, [r12]
.Lgk8_43:
.Lgk8_44:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #52
	vldr s16, [r12]
.Lgk8_45:
	vmul.f32 s0, s0, s16
.Lgk8_46:
	vadd.f32 s4, s4, s0
.Lgk8_47:
	vldr s12, [sp, #48]
	vadd.f32 s12, s12, s4
	vstr s12, [sp, #48]
.Lgk8_48:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s4, [r12]
.Lgk8_49:
.Lgk8_50:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #8
	vldr s0, [r12]
.Lgk8_51:
	vmul.f32 s4, s4, s0
.Lgk8_52:
.Lgk8_53:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s0, [r12]
.Lgk8_54:
.Lgk8_55:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk8_56:
	vmul.f32 s0, s0, s16
.Lgk8_57:
	vadd.f32 s4, s4, s0
.Lgk8_58:
	vstr s4, [sp, #64]
.Lgk8_59:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s0, [r12]
.Lgk8_60:
.Lgk8_61:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk8_62:
	vmul.f32 s0, s0, s16
.Lgk8_63:
.Lgk8_64:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s16, [r12]
.Lgk8_65:
.Lgk8_66:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #56
	vldr s20, [r12]
.Lgk8_67:
	vmul.f32 s16, s16, s20
.Lgk8_68:
	vadd.f32 s0, s0, s16
.Lgk8_69:
	vldr s12, [sp, #64]
	vadd.f32 s12, s12, s0
	vstr s12, [sp, #64]
.Lgk8_70:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s0, [r12]
.Lgk8_71:
.Lgk8_72:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #12
	vldr s16, [r12]
.Lgk8_73:
	vmul.f32 s0, s0, s16
.Lgk8_74:
.Lgk8_75:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s16, [r12]
.Lgk8_76:
.Lgk8_77:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk8_78:
	vmul.f32 s16, s16, s20
.Lgk8_79:
	vadd.f32 s0, s0, s16
.Lgk8_80:
	vstr s0, [sp, #80]
.Lgk8_81:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s16, [r12]
.Lgk8_82:
.Lgk8_83:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk8_84:
	vmul.f32 s16, s16, s20
.Lgk8_85:
.Lgk8_86:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s20, [r12]
.Lgk8_87:
.Lgk8_88:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #60
	vldr s24, [r12]
.Lgk8_89:
	vmul.f32 s20, s20, s24
.Lgk8_90:
	vadd.f32 s16, s16, s20
.Lgk8_91:
	vldr s12, [sp, #80]
	vadd.f32 s12, s12, s16
	vstr s12, [sp, #80]
.Lgk8_92:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s16, [r12]
.Lgk8_93:
.Lgk8_94:
	ldr r3, [sp, #24]
	add r12, r10, r3
	vldr s20, [r12]
.Lgk8_95:
	vmul.f32 s16, s16, s20
.Lgk8_96:
.Lgk8_97:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s20, [r12]
.Lgk8_98:
.Lgk8_99:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #16
	vldr s24, [r12]
.Lgk8_100:
	vmul.f32 s20, s20, s24
.Lgk8_101:
	vadd.f32 s16, s16, s20
.Lgk8_102:
	vstr s16, [sp, #96]
.Lgk8_103:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk8_104:
.Lgk8_105:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk8_106:
	vmul.f32 s20, s20, s24
.Lgk8_107:
.Lgk8_108:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s24, [r12]
.Lgk8_109:
.Lgk8_110:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #48
	vldr s28, [r12]
.Lgk8_111:
	vmul.f32 s24, s24, s28
.Lgk8_112:
	vadd.f32 s20, s20, s24
.Lgk8_113:
	vldr s12, [sp, #96]
	vadd.f32 s12, s12, s20
	vstr s12, [sp, #96]
.Lgk8_114:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s20, [r12]
.Lgk8_115:
.Lgk8_116:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #4
	vldr s24, [r12]
.Lgk8_117:
	vmul.f32 s20, s20, s24
.Lgk8_118:
.Lgk8_119:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s24, [r12]
.Lgk8_120:
.Lgk8_121:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #20
	vldr s28, [r12]
.Lgk8_122:
	vmul.f32 s24, s24, s28
.Lgk8_123:
	vadd.f32 s20, s20, s24
.Lgk8_124:
	vstr s20, [sp, #112]
.Lgk8_125:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s24, [r12]
.Lgk8_126:
.Lgk8_127:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk8_128:
	vmul.f32 s24, s24, s28
.Lgk8_129:
.Lgk8_130:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk8_131:
.Lgk8_132:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #52
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk8_133:
	vldr s12, [sp, #0]
	vmul.f32 s28, s28, s12
.Lgk8_134:
	vadd.f32 s24, s24, s28
.Lgk8_135:
	vldr s12, [sp, #112]
	vadd.f32 s12, s12, s24
	vstr s12, [sp, #112]
.Lgk8_136:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
.Lgk8_137:
.Lgk8_138:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #8
	vldr s24, [r12]
.Lgk8_139:
	vmul.f32 s12, s12, s24
.Lgk8_140:
.Lgk8_141:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s24, [r12]
.Lgk8_142:
.Lgk8_143:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #24
	vldr s28, [r12]
.Lgk8_144:
	vmul.f32 s24, s24, s28
.Lgk8_145:
	vadd.f32 s12, s12, s24
.Lgk8_146:
	vstr s12, [sp, #128]
.Lgk8_147:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s12, [r12]
.Lgk8_148:
.Lgk8_149:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk8_150:
	vmul.f32 s12, s12, s28
.Lgk8_151:
.Lgk8_152:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk8_153:
.Lgk8_154:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #56
	vldr s8, [r12]
	vstr s8, [sp, #40]
.Lgk8_155:
	vldr s8, [sp, #40]
	vmul.f32 s28, s28, s8
.Lgk8_156:
	vadd.f32 s12, s12, s28
.Lgk8_157:
	vldr s8, [sp, #128]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #128]
.Lgk8_158:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
.Lgk8_159:
.Lgk8_160:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #12
	vldr s8, [r12]
.Lgk8_161:
	vmul.f32 s12, s12, s8
.Lgk8_162:
.Lgk8_163:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s8, [r12]
.Lgk8_164:
.Lgk8_165:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk8_166:
	vmul.f32 s8, s8, s28
.Lgk8_167:
	vadd.f32 s12, s12, s8
.Lgk8_168:
	vstr s12, [sp, #144]
.Lgk8_169:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s12, [r12]
.Lgk8_170:
.Lgk8_171:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_172:
	vmul.f32 s12, s12, s28
.Lgk8_173:
.Lgk8_174:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk8_175:
.Lgk8_176:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #60
	vldr s4, [r12]
	vstr s4, [sp, #56]
.Lgk8_177:
	vldr s4, [sp, #56]
	vmul.f32 s28, s28, s4
.Lgk8_178:
	vadd.f32 s12, s12, s28
.Lgk8_179:
	vldr s8, [sp, #144]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #144]
.Lgk8_180:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s12, [r12]
.Lgk8_181:
.Lgk8_182:
	ldr r3, [sp, #24]
	add r12, r10, r3
	vldr s4, [r12]
.Lgk8_183:
	vmul.f32 s12, s12, s4
.Lgk8_184:
.Lgk8_185:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s4, [r12]
.Lgk8_186:
.Lgk8_187:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #16
	vldr s28, [r12]
.Lgk8_188:
	vmul.f32 s4, s4, s28
.Lgk8_189:
	vadd.f32 s12, s12, s4
.Lgk8_190:
	vstr s12, [sp, #160]
.Lgk8_191:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
.Lgk8_192:
.Lgk8_193:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #32
	vldr s28, [r12]
.Lgk8_194:
	vmul.f32 s12, s12, s28
.Lgk8_195:
.Lgk8_196:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_197:
.Lgk8_198:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #48
	vldr s0, [r12]
	vstr s0, [sp, #72]
.Lgk8_199:
	vldr s0, [sp, #72]
	vmul.f32 s28, s28, s0
.Lgk8_200:
	vadd.f32 s12, s12, s28
.Lgk8_201:
	vldr s8, [sp, #160]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #160]
.Lgk8_202:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s12, [r12]
.Lgk8_203:
.Lgk8_204:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #4
	vldr s0, [r12]
.Lgk8_205:
	vmul.f32 s12, s12, s0
.Lgk8_206:
.Lgk8_207:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s0, [r12]
.Lgk8_208:
.Lgk8_209:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #20
	vldr s28, [r12]
.Lgk8_210:
	vmul.f32 s0, s0, s28
.Lgk8_211:
	vadd.f32 s12, s12, s0
.Lgk8_212:
	vstr s12, [sp, #176]
.Lgk8_213:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
.Lgk8_214:
.Lgk8_215:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk8_216:
	vmul.f32 s12, s12, s28
.Lgk8_217:
.Lgk8_218:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_219:
.Lgk8_220:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #52
	vldr s16, [r12]
	vstr s16, [sp, #88]
.Lgk8_221:
	vldr s16, [sp, #88]
	vmul.f32 s28, s28, s16
.Lgk8_222:
	vadd.f32 s12, s12, s28
.Lgk8_223:
	vldr s8, [sp, #176]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #176]
.Lgk8_224:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s12, [r12]
.Lgk8_225:
.Lgk8_226:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #8
	vldr s16, [r12]
.Lgk8_227:
	vmul.f32 s12, s12, s16
.Lgk8_228:
.Lgk8_229:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk8_230:
.Lgk8_231:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #24
	vldr s28, [r12]
.Lgk8_232:
	vmul.f32 s16, s16, s28
.Lgk8_233:
	vadd.f32 s12, s12, s16
.Lgk8_234:
	vstr s12, [sp, #192]
.Lgk8_235:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
.Lgk8_236:
.Lgk8_237:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk8_238:
	vmul.f32 s12, s12, s28
.Lgk8_239:
.Lgk8_240:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_241:
.Lgk8_242:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #56
	vldr s20, [r12]
	vstr s20, [sp, #104]
.Lgk8_243:
	vldr s20, [sp, #104]
	vmul.f32 s28, s28, s20
.Lgk8_244:
	vadd.f32 s12, s12, s28
.Lgk8_245:
	vldr s8, [sp, #192]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #192]
.Lgk8_246:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s12, [r12]
.Lgk8_247:
.Lgk8_248:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #12
	vldr s20, [r12]
.Lgk8_249:
	vmul.f32 s12, s12, s20
.Lgk8_250:
.Lgk8_251:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s20, [r12]
.Lgk8_252:
.Lgk8_253:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk8_254:
	vmul.f32 s20, s20, s28
.Lgk8_255:
	vadd.f32 s12, s12, s20
.Lgk8_256:
	vstr s12, [sp, #208]
.Lgk8_257:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
.Lgk8_258:
.Lgk8_259:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_260:
	vmul.f32 s12, s12, s28
.Lgk8_261:
.Lgk8_262:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_263:
.Lgk8_264:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #60
	vldr s24, [r12]
	vstr s24, [sp, #120]
.Lgk8_265:
	vldr s24, [sp, #120]
	vmul.f32 s28, s28, s24
.Lgk8_266:
	vadd.f32 s12, s12, s28
.Lgk8_267:
	vldr s8, [sp, #208]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #208]
.Lgk8_268:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s12, [r12]
.Lgk8_269:
.Lgk8_270:
	ldr r3, [sp, #24]
	add r12, r10, r3
	vldr s24, [r12]
.Lgk8_271:
	vmul.f32 s12, s12, s24
.Lgk8_272:
.Lgk8_273:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s24, [r12]
.Lgk8_274:
.Lgk8_275:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #16
	vldr s28, [r12]
.Lgk8_276:
	vmul.f32 s24, s24, s28
.Lgk8_277:
	vadd.f32 s12, s12, s24
.Lgk8_278:
	vstr s12, [sp, #224]
.Lgk8_279:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
.Lgk8_280:
.Lgk8_281:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #32
	vldr s28, [r12]
.Lgk8_282:
	vmul.f32 s12, s12, s28
.Lgk8_283:
.Lgk8_284:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s28, [r12]
.Lgk8_285:
.Lgk8_286:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #48
	vldr s8, [r12]
	vstr s8, [sp, #136]
.Lgk8_287:
	vldr s8, [sp, #136]
	vmul.f32 s28, s28, s8
.Lgk8_288:
	vadd.f32 s12, s12, s28
.Lgk8_289:
	vldr s8, [sp, #224]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #224]
.Lgk8_290:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s12, [r12]
.Lgk8_291:
.Lgk8_292:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #4
	vldr s8, [r12]
.Lgk8_293:
	vmul.f32 s12, s12, s8
.Lgk8_294:
.Lgk8_295:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s8, [r12]
.Lgk8_296:
.Lgk8_297:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #20
	vldr s28, [r12]
.Lgk8_298:
	vmul.f32 s8, s8, s28
.Lgk8_299:
	vadd.f32 s12, s12, s8
.Lgk8_300:
	vstr s12, [sp, #240]
.Lgk8_301:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
.Lgk8_302:
.Lgk8_303:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk8_304:
	vmul.f32 s12, s12, s28
.Lgk8_305:
.Lgk8_306:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s28, [r12]
.Lgk8_307:
.Lgk8_308:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #52
	vldr s4, [r12]
	vstr s4, [sp, #152]
.Lgk8_309:
	vldr s4, [sp, #152]
	vmul.f32 s28, s28, s4
.Lgk8_310:
	vadd.f32 s12, s12, s28
.Lgk8_311:
	vldr s8, [sp, #240]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #240]
.Lgk8_312:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s12, [r12]
.Lgk8_313:
.Lgk8_314:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk8_315:
	vmul.f32 s12, s12, s4
.Lgk8_316:
.Lgk8_317:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s4, [r12]
.Lgk8_318:
.Lgk8_319:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #24
	vldr s28, [r12]
.Lgk8_320:
	vmul.f32 s4, s4, s28
.Lgk8_321:
	vadd.f32 s12, s12, s4
.Lgk8_322:
	vstr s12, [sp, #256]
.Lgk8_323:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
.Lgk8_324:
.Lgk8_325:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk8_326:
	vmul.f32 s12, s12, s28
.Lgk8_327:
.Lgk8_328:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s28, [r12]
.Lgk8_329:
.Lgk8_330:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #56
	vldr s0, [r12]
	vstr s0, [sp, #168]
.Lgk8_331:
	vldr s0, [sp, #168]
	vmul.f32 s28, s28, s0
.Lgk8_332:
	vadd.f32 s12, s12, s28
.Lgk8_333:
	vldr s8, [sp, #256]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #256]
.Lgk8_334:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s12, [r12]
.Lgk8_335:
.Lgk8_336:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #12
	vldr s0, [r12]
.Lgk8_337:
	vmul.f32 s12, s12, s0
.Lgk8_338:
.Lgk8_339:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s0, [r12]
.Lgk8_340:
.Lgk8_341:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk8_342:
	vmul.f32 s0, s0, s28
.Lgk8_343:
	vadd.f32 s12, s12, s0
.Lgk8_344:
	vstr s12, [sp, #272]
.Lgk8_345:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
.Lgk8_346:
.Lgk8_347:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #44
	vldr s28, [r12]
.Lgk8_348:
	vmul.f32 s12, s12, s28
.Lgk8_349:
.Lgk8_350:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s28, [r12]
.Lgk8_351:
.Lgk8_352:
	ldr r3, [sp, #24]
	add r12, r10, r3
	add r12, r12, #60
	vldr s16, [r12]
	vstr s16, [sp, #184]
.Lgk8_353:
	vldr s16, [sp, #184]
	vmul.f32 s28, s28, s16
.Lgk8_354:
	vadd.f32 s12, s12, s28
.Lgk8_355:
	vldr s8, [sp, #272]
	vadd.f32 s8, s8, s12
	vstr s8, [sp, #272]
.Lgk8_356:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
	vstr s8, [sp, #288]
.Lgk8_357:
	vldr s12, [sp, #48]
	vmov.f32 s8, s12
	vstr s8, [sp, #304]
.Lgk8_358:
	vldr s12, [sp, #64]
	vmov.f32 s20, s12
	vstr s20, [sp, #200]
.Lgk8_359:
	vldr s12, [sp, #80]
	vmov.f32 s20, s12
.Lgk8_360:
	vldr s12, [sp, #96]
	vmov.f32 s24, s12
	vstr s24, [sp, #216]
.Lgk8_361:
	vldr s12, [sp, #112]
	vmov.f32 s24, s12
.Lgk8_362:
	vldr s12, [sp, #128]
	vmov.f32 s8, s12
	vstr s8, [sp, #232]
.Lgk8_363:
	vldr s12, [sp, #144]
	vmov.f32 s8, s12
.Lgk8_364:
	vldr s12, [sp, #160]
	vmov.f32 s4, s12
	vstr s4, [sp, #248]
.Lgk8_365:
	vldr s12, [sp, #176]
	vmov.f32 s4, s12
.Lgk8_366:
	vldr s12, [sp, #192]
	vmov.f32 s0, s12
	vstr s0, [sp, #264]
.Lgk8_367:
	vldr s12, [sp, #208]
	vmov.f32 s0, s12
.Lgk8_368:
	vldr s12, [sp, #224]
	vmov.f32 s16, s12
	vstr s16, [sp, #280]
.Lgk8_369:
	vldr s12, [sp, #240]
	vmov.f32 s16, s12
.Lgk8_370:
	vldr s12, [sp, #256]
	vmov.f32 s28, s12
	vstr s28, [sp, #296]
.Lgk8_371:
	vldr s12, [sp, #272]
	vmov.f32 s28, s12
.Lgk8_372:
	ldr r3, [sp, #8]
	vldr s12, [sp, #288]
	add r12, r10, r3
	vstr s12, [r12]
.Lgk8_373:
	ldr r3, [sp, #8]
	vldr s12, [sp, #304]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk8_374:
	ldr r3, [sp, #8]
	vldr s12, [sp, #200]
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk8_375:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #12
	vstr s20, [r12]
.Lgk8_376:
	ldr r3, [sp, #8]
	vldr s12, [sp, #216]
	add r12, r10, r3
	add r12, r12, #16
	vstr s12, [r12]
.Lgk8_377:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vstr s24, [r12]
.Lgk8_378:
	ldr r3, [sp, #8]
	vldr s12, [sp, #232]
	add r12, r10, r3
	add r12, r12, #24
	vstr s12, [r12]
.Lgk8_379:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #28
	vstr s8, [r12]
.Lgk8_380:
	ldr r3, [sp, #8]
	vldr s12, [sp, #248]
	add r12, r10, r3
	add r12, r12, #32
	vstr s12, [r12]
.Lgk8_381:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vstr s4, [r12]
.Lgk8_382:
	ldr r3, [sp, #8]
	vldr s12, [sp, #264]
	add r12, r10, r3
	add r12, r12, #40
	vstr s12, [r12]
.Lgk8_383:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #44
	vstr s0, [r12]
.Lgk8_384:
	ldr r3, [sp, #8]
	vldr s12, [sp, #280]
	add r12, r10, r3
	add r12, r12, #48
	vstr s12, [r12]
.Lgk8_385:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #52
	vstr s16, [r12]
.Lgk8_386:
	ldr r3, [sp, #8]
	vldr s12, [sp, #296]
	add r12, r10, r3
	add r12, r12, #56
	vstr s12, [r12]
.Lgk8_387:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #60
	vstr s28, [r12]
.Lgk8_388:
.Lgk8_389:
	ldr r0, [sp, #8]
.Lgk8_390:
	add sp, sp, #312
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_star_bang, .-gkfn_matrix_star_bang
	.ltorg

	.global gkfn_gk_proc_suspend_test
	.type gkfn_gk_proc_suspend_test, %function
gkfn_gk_proc_suspend_test:
	push {r4, r5, lr}
.Lgk9_0:
.Lgk9_1:
	mov r4, r0
.Lgk9_2:
	ldr r3, =0x6f
.Lgk9_3:
	add r12, r10, r4
	str r3, [r12]
.Lgk9_4:
	ldr r12, =__gk_symoff_gk_suspend
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk9_5:
.Lgk9_6:
	add r12, r10, r3
	blx r12
.Lgk9_7:
.Lgk9_8:
	ldr r3, =0xde
.Lgk9_9:
	add r12, r10, r4
	str r3, [r12]
.Lgk9_10:
	ldr r0, =0xde
.Lgk9_11:
.Lgk9_12:
	pop {r4, r5, pc}
	.size gkfn_gk_proc_suspend_test, .-gkfn_gk_proc_suspend_test
	.ltorg

	.global gkfn_gk_proc_throw_test
	.type gkfn_gk_proc_throw_test, %function
gkfn_gk_proc_throw_test:
	push {r4, lr}
.Lgk10_0:
.Lgk10_1:
	mov r4, r0
.Lgk10_2:
	ldr r3, =0x14d
.Lgk10_3:
	add r12, r10, r4
	str r3, [r12]
.Lgk10_4:
	ldr r12, =__gk_symoff_gk_throw
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk10_5:
	ldr r0, =0x4d
.Lgk10_6:
.Lgk10_7:
.Lgk10_8:
	add r12, r10, r3
	blx r12
.Lgk10_9:
.Lgk10_10:
	ldr r3, =0x1bc
.Lgk10_11:
	add r12, r10, r4
	str r3, [r12]
.Lgk10_12:
	ldr r0, =0x1bc
.Lgk10_13:
.Lgk10_14:
	pop {r4, pc}
	.size gkfn_gk_proc_throw_test, .-gkfn_gk_proc_throw_test
	.ltorg

	.global gkfn_gk_proc_pool_test
	.type gkfn_gk_proc_pool_test, %function
gkfn_gk_proc_pool_test:
	push {r4, r5, lr}
.Lgk11_0:
.Lgk11_1:
	mov r4, r0
.Lgk11_2:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk11_3:
	ldr r0, =0x40
.Lgk11_4:
.Lgk11_5:
.Lgk11_6:
	add r12, r10, r3
	blx r12
.Lgk11_7:
.Lgk11_8:
.Lgk11_9:
.Lgk11_10:
	add r12, r10, r4
	str r0, [r12]
.Lgk11_11:
	ldr r12, =__gk_symoff_gk_exit_process
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk11_12:
.Lgk11_13:
	add r12, r10, r3
	blx r12
.Lgk11_14:
.Lgk11_15:
	ldr r3, =0xffffffff
.Lgk11_16:
	add r12, r10, r4
	str r3, [r12]
.Lgk11_17:
	mov r0, #0
.Lgk11_18:
.Lgk11_19:
.Lgk11_20:
	pop {r4, r5, pc}
	.size gkfn_gk_proc_pool_test, .-gkfn_gk_proc_pool_test
	.ltorg

	.global gkfn_top_level
	.type gkfn_top_level, %function
gkfn_top_level:
	push {lr}
.Lgk12_0:
	ldr r3, =gkfn_vector_dot
	sub r3, r3, r10
.Lgk12_1:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_2:
	ldr r3, =gkfn_vector_length
	sub r3, r3, r10
.Lgk12_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_4:
	ldr r3, =gkfn_vector_plus_bang
	sub r3, r3, r10
.Lgk12_5:
	ldr r12, =__gk_symoff_vector_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_6:
	ldr r3, =gkfn_vector_plus_star_bang
	sub r3, r3, r10
.Lgk12_7:
	ldr r12, =__gk_symoff_vector_plus_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_8:
	ldr r3, =gkfn_vector_cross_bang
	sub r3, r3, r10
.Lgk12_9:
	ldr r12, =__gk_symoff_vector_cross_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_10:
	ldr r3, =gkfn_vector_normalize_bang
	sub r3, r3, r10
.Lgk12_11:
	ldr r12, =__gk_symoff_vector_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_12:
	ldr r3, =gkfn_vector_matrix_star_bang
	sub r3, r3, r10
.Lgk12_13:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_14:
	ldr r3, =gkfn_quaternion_star_bang
	sub r3, r3, r10
.Lgk12_15:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_16:
	ldr r3, =gkfn_matrix_star_bang
	sub r3, r3, r10
.Lgk12_17:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_18:
	ldr r3, =gkfn_gk_proc_suspend_test
	sub r3, r3, r10
.Lgk12_19:
	ldr r12, =__gk_symoff_gk_proc_suspend_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_20:
	ldr r3, =gkfn_gk_proc_throw_test
	sub r3, r3, r10
.Lgk12_21:
	ldr r12, =__gk_symoff_gk_proc_throw_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk12_22:
	ldr r0, =gkfn_gk_proc_pool_test
	sub r0, r0, r10
.Lgk12_23:
	ldr r12, =__gk_symoff_gk_proc_pool_test
	add r12, r12, r11
	str r0, [r10, r12]
.Lgk12_24:
.Lgk12_25:
	pop {pc}
	.size gkfn_top_level, .-gkfn_top_level
	.ltorg

	.section .data
	.balign 16
	.global gk_static_0
gk_static_0:
	.word 0x0
	.balign 16
	.global gk_static_1
gk_static_1:
	.word 0x0
	.balign 16
	.global gk_static_2
gk_static_2:
	.word 0x0
	.text

	.global gk_func_table
gk_func_table:
	.word gkfn_vector_dot
	.word gkfn_vector_length
	.word gkfn_vector_plus_bang
	.word gkfn_vector_plus_star_bang
	.word gkfn_vector_cross_bang
	.word gkfn_vector_normalize_bang
	.word gkfn_vector_matrix_star_bang
	.word gkfn_quaternion_star_bang
	.word gkfn_matrix_star_bang
	.word gkfn_gk_proc_suspend_test
	.word gkfn_gk_proc_throw_test
	.word gkfn_gk_proc_pool_test
	.word gkfn_top_level
