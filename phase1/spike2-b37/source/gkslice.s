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
	.set __gk_symoff_gk_catch_begin, 144
	.set __gk_symoff_gk_catch_end, 152
	.set __gk_symoff_gk_catch_depth, 160
	.set __gk_symoff_gk_throw2, 168
	.set __gk_symoff_gk_format, 176
	.set __gk_symoff_gk_kmalloc, 184
	.set __gk_symoff_gk_kfree, 192
	.set __gk_symoff_gk_pool_free, 200
	.set __gk_symoff_gk_new, 208
	.set __gk_symoff__starproper_rec_star, 216
	.set __gk_symoff_proper_pair, 224
	.set __gk_symoff_proper_rec, 232
	.set __gk_symoff_gk_proc_catch_test, 240
	.set __gk_symoff_gk_proc_catch_nested_test, 248
	.set __gk_symoff_gk_proc_catch_miss_test, 256
	.set __gk_symoff_gk_fmt_test, 264
	.set __gk_symoff_gk_make_pair, 272
	.set __gk_symoff_gk_rec_num, 280
	.set __gk_symoff_gk_proc_pool_fl_test, 288
	.set __gk_symoff__starproper_fmt_star, 296
	.set __gk_symoff__starproper_str_star, 304
	.set __gk_symoff__starproper_rec2_star, 312
	.set __gk_symoff_format, 320
	.set __gk_symoff__starproper_str2_star, 328
	.set __gk_symoff_gk_catch_frame, 336
	.set __gk_symoff_gk_catch_arm, 344
	.set __gk_symoff_gk_catch_form_thrower, 352
	.set __gk_symoff_gk_catch_disarm, 360
	.set __gk_symoff_gk_soak_step, 368
	.set __gk_symoff_gk_rec2_num, 376
	.set __gk_symoff_gk_fmt2_test, 384
	.set __gk_symoff_gk_fmt2_dest, 392
	.set __gk_symoff_gk_proc_catch_form_test, 400
	.set __gk_symoff_gk_proc_catch_form_disarm_test, 408
	.set __gk_symoff_gk_soak_worker, 416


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
.Lgk0_30:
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
	ldr r3, =0x0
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
.Lgk1_63:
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
.Lgk2_26:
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
.Lgk3_39:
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
.Lgk4_41:
	pop {pc}
	.size gkfn_vector_cross_bang, .-gkfn_vector_cross_bang
	.ltorg

	.global gkfn_vector_normalize_bang
	.type gkfn_vector_normalize_bang, %function
gkfn_vector_normalize_bang:
	push {r4, lr}
	vpush {d8, d9}
	vpush {d8, d9}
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
.Lgk5_44:
	vpop {d8, d9}
	vpop {d8, d9}
	pop {r4, pc}
	.size gkfn_vector_normalize_bang, .-gkfn_vector_normalize_bang
	.ltorg

	.global gkfn_vector_matrix_star_bang
	.type gkfn_vector_matrix_star_bang, %function
gkfn_vector_matrix_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d12, d13}
	vpush {d14, d15}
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
.Lgk6_91:
	vpop {d14, d15}
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d10, d11}
	vpop {d8, d9}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_matrix_star_bang, .-gkfn_vector_matrix_star_bang
	.ltorg

	.global gkfn_quaternion_star_bang
	.type gkfn_quaternion_star_bang, %function
gkfn_quaternion_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d12, d13}
	vpush {d14, d15}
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
.Lgk7_83:
	add sp, sp, #56
	vpop {d14, d15}
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d10, d11}
	vpop {d8, d9}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_star_bang, .-gkfn_quaternion_star_bang
	.ltorg

	.global gkfn_matrix_star_bang
	.type gkfn_matrix_star_bang, %function
gkfn_matrix_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d12, d13}
	vpush {d14, d15}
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
.Lgk8_391:
	add sp, sp, #312
	vpop {d14, d15}
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d10, d11}
	vpop {d8, d9}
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
	str r3, [r10, r4]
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
	str r3, [r10, r4]
.Lgk9_10:
	ldr r0, =0xde
.Lgk9_11:
.Lgk9_12:
.Lgk9_13:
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
	str r3, [r10, r4]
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
	str r3, [r10, r4]
.Lgk10_12:
	ldr r0, =0x1bc
.Lgk10_13:
.Lgk10_14:
.Lgk10_15:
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
	str r0, [r10, r4]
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
	str r3, [r10, r4]
.Lgk11_17:
	ldr r0, =0x0
.Lgk11_18:
.Lgk11_19:
.Lgk11_20:
.Lgk11_21:
	pop {r4, r5, pc}
	.size gkfn_gk_proc_pool_test, .-gkfn_gk_proc_pool_test
	.ltorg

	.global gkfn_gk_make_pair
	.type gkfn_gk_make_pair, %function
gkfn_gk_make_pair:
	push {r4, r5, lr}
.Lgk12_0:
.Lgk12_1:
	mov r5, r0
.Lgk12_2:
	mov r4, r1
.Lgk12_3:
	ldr r12, =__gk_symoff_gk_new
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk12_4:
	ldr r12, =__gk_symoff_proper_pair
	add r0, r12, r11
.Lgk12_5:
.Lgk12_6:
	ldr r1, =0x0
.Lgk12_7:
.Lgk12_8:
.Lgk12_9:
.Lgk12_10:
	add r12, r10, r3
	blx r12
.Lgk12_11:
.Lgk12_12:
.Lgk12_13:
	ldr r3, =0x0
.Lgk12_14:
	cmp r0, r3
	beq .Lgk12_21
.Lgk12_15:
	mov r3, r0
.Lgk12_16:
	add r12, r10, r3
	str r5, [r12, #4]
.Lgk12_17:
	mov r3, r0
.Lgk12_18:
	add r12, r10, r3
	str r4, [r12, #8]
.Lgk12_19:
.Lgk12_20:
	b .Lgk12_22
.Lgk12_21:
	mov r4, r11
.Lgk12_22:
.Lgk12_23:
.Lgk12_24:
.Lgk12_25:
	pop {r4, r5, pc}
	.size gkfn_gk_make_pair, .-gkfn_gk_make_pair
	.ltorg

	.global gkfn_gk_rec_num
	.type gkfn_gk_rec_num, %function
gkfn_gk_rec_num:
	push {lr}
.Lgk13_0:
.Lgk13_1:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk13_2:
	add r12, r10, r3
	ldr r0, [r12, #16]
.Lgk13_3:
.Lgk13_4:
.Lgk13_5:
	pop {pc}
	.size gkfn_gk_rec_num, .-gkfn_gk_rec_num
	.ltorg

	.global gkfn_gk_fmt_test
	.type gkfn_gk_fmt_test, %function
gkfn_gk_fmt_test:
	push {r8, lr}
.Lgk14_0:
.Lgk14_1:
	ldr r12, =__gk_symoff_gk_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk14_2:
	ldr r12, =__gk_symoff__starproper_fmt_star
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk14_3:
	ldr r1, =0x1092
.Lgk14_4:
	ldr r2, =0xabc
.Lgk14_5:
	ldr r12, =__gk_symoff__starproper_str_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk14_6:
.Lgk14_7:
.Lgk14_8:
.Lgk14_9:
.Lgk14_10:
.Lgk14_11:
	add r12, r10, r8
	blx r12
.Lgk14_12:
.Lgk14_13:
.Lgk14_14:
.Lgk14_15:
	pop {r8, pc}
	.size gkfn_gk_fmt_test, .-gkfn_gk_fmt_test
	.ltorg

	.global gkfn_gk_proc_catch_test
	.type gkfn_gk_proc_catch_test, %function
gkfn_gk_proc_catch_test:
	push {r4, lr}
.Lgk15_0:
.Lgk15_1:
	mov r4, r0
.Lgk15_2:
	ldr r3, =0x0
.Lgk15_3:
	str r3, [r10, r4]
.Lgk15_4:
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk15_5:
	ldr r0, =0x37
.Lgk15_6:
.Lgk15_7:
.Lgk15_8:
	add r12, r10, r3
	blx r12
.Lgk15_9:
.Lgk15_10:
.Lgk15_11:
	ldr r3, =0x0
.Lgk15_12:
	cmp r0, r3
	beq .Lgk15_16
.Lgk15_13:
	str r0, [r10, r4]
.Lgk15_14:
.Lgk15_15:
	b .Lgk15_26
.Lgk15_16:
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk15_17:
	ldr r0, =0x37
.Lgk15_18:
	ldr r1, =0x309
.Lgk15_19:
.Lgk15_20:
.Lgk15_21:
.Lgk15_22:
	add r12, r10, r3
	blx r12
.Lgk15_23:
.Lgk15_24:
	ldr r0, =0xffffffff
.Lgk15_25:
.Lgk15_26:
.Lgk15_27:
.Lgk15_28:
.Lgk15_29:
	pop {r4, pc}
	.size gkfn_gk_proc_catch_test, .-gkfn_gk_proc_catch_test
	.ltorg

	.global gkfn_gk_proc_catch_nested_test
	.type gkfn_gk_proc_catch_nested_test, %function
gkfn_gk_proc_catch_nested_test:
	push {r4, lr}
.Lgk16_0:
.Lgk16_1:
	mov r4, r0
.Lgk16_2:
	ldr r3, =0x0
.Lgk16_3:
	str r3, [r10, r4]
.Lgk16_4:
	ldr r3, =0x0
.Lgk16_5:
	add r12, r10, r4
	str r3, [r12, #4]
.Lgk16_6:
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk16_7:
	ldr r0, =0xb
.Lgk16_8:
.Lgk16_9:
.Lgk16_10:
	add r12, r10, r3
	blx r12
.Lgk16_11:
.Lgk16_12:
.Lgk16_13:
	ldr r3, =0x0
.Lgk16_14:
	cmp r0, r3
	beq .Lgk16_19
.Lgk16_15:
	add r12, r10, r4
	str r0, [r12, #4]
.Lgk16_16:
	ldr r0, =0x3e7
.Lgk16_17:
.Lgk16_18:
	b .Lgk16_52
.Lgk16_19:
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk16_20:
	ldr r0, =0x16
.Lgk16_21:
.Lgk16_22:
.Lgk16_23:
	add r12, r10, r3
	blx r12
.Lgk16_24:
.Lgk16_25:
.Lgk16_26:
	ldr r3, =0x0
.Lgk16_27:
	cmp r0, r3
	beq .Lgk16_40
.Lgk16_28:
	str r0, [r10, r4]
.Lgk16_29:
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk16_30:
	ldr r0, =0xb
.Lgk16_31:
	ldr r1, =0x29a
.Lgk16_32:
.Lgk16_33:
.Lgk16_34:
.Lgk16_35:
	add r12, r10, r3
	blx r12
.Lgk16_36:
.Lgk16_37:
	ldr r0, =0xfffffffe
.Lgk16_38:
.Lgk16_39:
	b .Lgk16_50
.Lgk16_40:
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk16_41:
	ldr r0, =0x16
.Lgk16_42:
	ldr r1, =0x22b
.Lgk16_43:
.Lgk16_44:
.Lgk16_45:
.Lgk16_46:
	add r12, r10, r3
	blx r12
.Lgk16_47:
.Lgk16_48:
	ldr r0, =0xffffffff
.Lgk16_49:
.Lgk16_50:
.Lgk16_51:
.Lgk16_52:
.Lgk16_53:
.Lgk16_54:
.Lgk16_55:
	pop {r4, pc}
	.size gkfn_gk_proc_catch_nested_test, .-gkfn_gk_proc_catch_nested_test
	.ltorg

	.global gkfn_gk_proc_catch_miss_test
	.type gkfn_gk_proc_catch_miss_test, %function
gkfn_gk_proc_catch_miss_test:
	push {lr}
.Lgk17_0:
.Lgk17_1:
.Lgk17_2:
	ldr r3, =0x0
.Lgk17_3:
	str r3, [r10, r0]
.Lgk17_4:
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk17_5:
	ldr r0, =0x21
.Lgk17_6:
.Lgk17_7:
.Lgk17_8:
	add r12, r10, r3
	blx r12
.Lgk17_9:
.Lgk17_10:
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk17_11:
	ldr r0, =0x2c
.Lgk17_12:
	ldr r1, =0x378
.Lgk17_13:
.Lgk17_14:
.Lgk17_15:
.Lgk17_16:
	add r12, r10, r3
	blx r12
.Lgk17_17:
.Lgk17_18:
	ldr r0, =0xffffffff
.Lgk17_19:
.Lgk17_20:
.Lgk17_21:
	pop {pc}
	.size gkfn_gk_proc_catch_miss_test, .-gkfn_gk_proc_catch_miss_test
	.ltorg

	.global gkfn_gk_proc_pool_fl_test
	.type gkfn_gk_proc_pool_fl_test, %function
gkfn_gk_proc_pool_fl_test:
	push {r4, r5, r6, lr}
.Lgk18_0:
.Lgk18_1:
	mov r4, r0
.Lgk18_2:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_3:
	ldr r0, =0x40
.Lgk18_4:
.Lgk18_5:
.Lgk18_6:
	add r12, r10, r3
	blx r12
.Lgk18_7:
	mov r6, r0
.Lgk18_8:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_9:
	ldr r0, =0x20
.Lgk18_10:
.Lgk18_11:
.Lgk18_12:
	add r12, r10, r3
	blx r12
.Lgk18_13:
.Lgk18_14:
.Lgk18_15:
	mov r5, r0
.Lgk18_16:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_17:
	mov r0, r6
.Lgk18_18:
.Lgk18_19:
	add r12, r10, r3
	blx r12
.Lgk18_20:
.Lgk18_21:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_22:
	ldr r0, =0x30
.Lgk18_23:
.Lgk18_24:
.Lgk18_25:
	add r12, r10, r3
	blx r12
.Lgk18_26:
.Lgk18_27:
.Lgk18_28:
.Lgk18_29:
	str r6, [r10, r4]
.Lgk18_30:
.Lgk18_31:
	add r12, r10, r4
	str r5, [r12, #4]
.Lgk18_32:
.Lgk18_33:
	add r12, r10, r4
	str r0, [r12, #8]
.Lgk18_34:
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_35:
	ldr r0, =0x63
.Lgk18_36:
.Lgk18_37:
.Lgk18_38:
	add r12, r10, r3
	blx r12
.Lgk18_39:
.Lgk18_40:
.Lgk18_41:
	ldr r3, =0x0
.Lgk18_42:
	cmp r0, r3
	beq .Lgk18_46
.Lgk18_43:
	add r12, r10, r4
	str r0, [r12, #12]
.Lgk18_44:
.Lgk18_45:
	b .Lgk18_60
.Lgk18_46:
	ldr r12, =__gk_symoff_gk_catch_depth
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_47:
.Lgk18_48:
	add r12, r10, r3
	blx r12
.Lgk18_49:
.Lgk18_50:
	add r12, r10, r4
	str r0, [r12, #12]
.Lgk18_51:
	ldr r12, =__gk_symoff_gk_catch_end
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk18_52:
	ldr r0, =0x63
.Lgk18_53:
.Lgk18_54:
.Lgk18_55:
	add r12, r10, r3
	blx r12
.Lgk18_56:
.Lgk18_57:
	add r12, r10, r4
	str r0, [r12, #16]
.Lgk18_58:
	ldr r0, =0x1092
.Lgk18_59:
.Lgk18_60:
.Lgk18_61:
.Lgk18_62:
.Lgk18_63:
.Lgk18_64:
.Lgk18_65:
	pop {r4, r5, r6, pc}
	.size gkfn_gk_proc_pool_fl_test, .-gkfn_gk_proc_pool_fl_test
	.ltorg

	.global gkfn_gk_rec2_num
	.type gkfn_gk_rec2_num, %function
gkfn_gk_rec2_num:
	push {lr}
.Lgk19_0:
.Lgk19_1:
	ldr r12, =__gk_symoff__starproper_rec2_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk19_2:
	add r12, r10, r3
	ldr r0, [r12, #16]
.Lgk19_3:
.Lgk19_4:
.Lgk19_5:
	pop {pc}
	.size gkfn_gk_rec2_num, .-gkfn_gk_rec2_num
	.ltorg

	.global gkfn_gk_fmt2_test
	.type gkfn_gk_fmt2_test, %function
gkfn_gk_fmt2_test:
	push {r4, r5, r8, lr}
.Lgk20_0:
.Lgk20_1:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk20_2:
	add r0, r11, #8
.Lgk20_3:
	ldr r1, =0xc090
.Lgk20_4:
	ldr r2, =0x1092
.Lgk20_5:
	ldr r3, =0xabc
.Lgk20_6:
	ldr r4, =0x41
.Lgk20_7:
	ldr r12, =__gk_symoff__starproper_str2_star
	add r12, r12, r11
	ldr r5, [r10, r12]
.Lgk20_8:
.Lgk20_9:
.Lgk20_10:
.Lgk20_11:
.Lgk20_12:
.Lgk20_13:
.Lgk20_14:
.Lgk20_15:
	add r12, r10, r8
	blx r12
.Lgk20_16:
.Lgk20_17:
.Lgk20_18:
.Lgk20_19:
	pop {r4, r5, r8, pc}
	.size gkfn_gk_fmt2_test, .-gkfn_gk_fmt2_test
	.ltorg

	.global gkfn_gk_fmt2_dest
	.type gkfn_gk_fmt2_dest, %function
gkfn_gk_fmt2_dest:
	push {r8, lr}
.Lgk21_0:
.Lgk21_1:
.Lgk21_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk21_3:
	ldr r1, =0xc0c0
.Lgk21_4:
	ldr r2, =0x309
.Lgk21_5:
	ldr r12, =__gk_symoff__starproper_str2_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk21_6:
.Lgk21_7:
.Lgk21_8:
.Lgk21_9:
.Lgk21_10:
.Lgk21_11:
	add r12, r10, r8
	blx r12
.Lgk21_12:
.Lgk21_13:
.Lgk21_14:
.Lgk21_15:
	pop {r8, pc}
	.size gkfn_gk_fmt2_dest, .-gkfn_gk_fmt2_dest
	.ltorg

	.global gkfn_gk_catch_form_thrower
	.type gkfn_gk_catch_form_thrower, %function
gkfn_gk_catch_form_thrower:
	push {lr}
.Lgk22_0:
.Lgk22_1:
.Lgk22_2:
.Lgk22_3:
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk22_4:
.Lgk22_5:
.Lgk22_6:
.Lgk22_7:
	add r12, r10, r3
	blx r12
.Lgk22_8:
.Lgk22_9:
	ldr r0, =0xfffffff7
.Lgk22_10:
.Lgk22_11:
.Lgk22_12:
	pop {pc}
	.size gkfn_gk_catch_form_thrower, .-gkfn_gk_catch_form_thrower
	.ltorg

	.global gkfn_gk_proc_catch_form_test
	.type gkfn_gk_proc_catch_form_test, %function
gkfn_gk_proc_catch_form_test:
	push {r4, r5, lr}
.Lgk23_0:
.Lgk23_1:
	mov r4, r0
.Lgk23_2:
	ldr r3, =0x0
.Lgk23_3:
	str r3, [r10, r4]
.Lgk23_4:
	ldr r12, =__gk_symoff_gk_new
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk23_5:
	ldr r12, =__gk_symoff_gk_catch_frame
	add r0, r12, r11
.Lgk23_6:
.Lgk23_7:
	ldr r1, =0x1
.Lgk23_8:
.Lgk23_9:
.Lgk23_10:
.Lgk23_11:
	add r12, r10, r3
	blx r12
.Lgk23_12:
.Lgk23_13:
	mov r5, r0
.Lgk23_14:
	mov r3, r5
.Lgk23_15:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk23_16:
	ldr r3, =0x42
.Lgk23_17:
	mov r2, r5
.Lgk23_18:
	add r12, r10, r2
	str r3, [r12, #4]
.Lgk23_19:
	ldr r12, =__gk_symoff_gk_catch_arm
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk23_20:
	mov r0, r5
.Lgk23_21:
.Lgk23_22:
.Lgk23_23:
	add r12, r10, r3
	blx r12
.Lgk23_24:
.Lgk23_25:
.Lgk23_26:
	ldr r3, =0x0
.Lgk23_27:
	cmp r0, r3
	beq .Lgk23_35
.Lgk23_28:
	str r0, [r10, r4]
.Lgk23_29:
.Lgk23_30:
	add r12, r10, r5
	ldr r3, [r12, #8]
.Lgk23_31:
	add r12, r10, r4
	str r3, [r12, #4]
.Lgk23_32:
	ldr r0, =0x7e9
.Lgk23_33:
.Lgk23_34:
	b .Lgk23_45
.Lgk23_35:
	ldr r12, =__gk_symoff_gk_catch_form_thrower
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk23_36:
	ldr r0, =0x42
.Lgk23_37:
	ldr r1, =0x7e9
.Lgk23_38:
.Lgk23_39:
.Lgk23_40:
.Lgk23_41:
	add r12, r10, r3
	blx r12
.Lgk23_42:
.Lgk23_43:
	ldr r0, =0xffffffff
.Lgk23_44:
.Lgk23_45:
.Lgk23_46:
.Lgk23_47:
.Lgk23_48:
.Lgk23_49:
	pop {r4, r5, pc}
	.size gkfn_gk_proc_catch_form_test, .-gkfn_gk_proc_catch_form_test
	.ltorg

	.global gkfn_gk_proc_catch_form_disarm_test
	.type gkfn_gk_proc_catch_form_disarm_test, %function
gkfn_gk_proc_catch_form_disarm_test:
	push {r4, r5, lr}
.Lgk24_0:
.Lgk24_1:
	mov r4, r0
.Lgk24_2:
	ldr r12, =__gk_symoff_gk_new
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk24_3:
	ldr r12, =__gk_symoff_gk_catch_frame
	add r0, r12, r11
.Lgk24_4:
.Lgk24_5:
	ldr r1, =0x1
.Lgk24_6:
.Lgk24_7:
.Lgk24_8:
.Lgk24_9:
	add r12, r10, r3
	blx r12
.Lgk24_10:
.Lgk24_11:
	mov r5, r0
.Lgk24_12:
	mov r3, r5
.Lgk24_13:
	add r12, r10, r4
	str r3, [r12, #4]
.Lgk24_14:
	ldr r3, =0x43
.Lgk24_15:
	mov r2, r5
.Lgk24_16:
	add r12, r10, r2
	str r3, [r12, #4]
.Lgk24_17:
	ldr r12, =__gk_symoff_gk_catch_arm
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk24_18:
	mov r0, r5
.Lgk24_19:
.Lgk24_20:
.Lgk24_21:
	add r12, r10, r3
	blx r12
.Lgk24_22:
.Lgk24_23:
.Lgk24_24:
	ldr r3, =0x0
.Lgk24_25:
	cmp r0, r3
	beq .Lgk24_31
.Lgk24_26:
	ldr r3, =0xfffffff9
.Lgk24_27:
	str r3, [r10, r4]
.Lgk24_28:
	ldr r0, =0xfffffff9
.Lgk24_29:
.Lgk24_30:
	b .Lgk24_45
.Lgk24_31:
	ldr r12, =__gk_symoff_gk_catch_disarm
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk24_32:
.Lgk24_33:
	mov r0, r5
.Lgk24_34:
.Lgk24_35:
	add r12, r10, r3
	blx r12
.Lgk24_36:
.Lgk24_37:
	str r0, [r10, r4]
.Lgk24_38:
	ldr r12, =__gk_symoff_gk_catch_depth
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk24_39:
.Lgk24_40:
	add r12, r10, r3
	blx r12
.Lgk24_41:
.Lgk24_42:
	add r12, r10, r4
	str r0, [r12, #8]
.Lgk24_43:
	ldr r0, =0xc3b
.Lgk24_44:
.Lgk24_45:
.Lgk24_46:
.Lgk24_47:
.Lgk24_48:
.Lgk24_49:
	pop {r4, r5, pc}
	.size gkfn_gk_proc_catch_form_disarm_test, .-gkfn_gk_proc_catch_form_disarm_test
	.ltorg

	.global gkfn_gk_soak_step
	.type gkfn_gk_soak_step, %function
gkfn_gk_soak_step:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #24
.Lgk25_0:
.Lgk25_1:
	mov r4, r0
.Lgk25_2:
	ldr r5, [r10, r4]
.Lgk25_3:
	add r12, r10, r4
	ldr r6, [r12, #16]
.Lgk25_4:
.Lgk25_5:
.Lgk25_6:
	add r12, r10, r4
	ldr r3, [r12, #12]
.Lgk25_7:
	cmp r5, r3
	blt .Lgk25_17
.Lgk25_8:
	ldr r3, =0x1388
.Lgk25_9:
.Lgk25_10:
	add r3, r3, r6
.Lgk25_11:
	add r12, r10, r4
	str r3, [r12, #20]
.Lgk25_12:
	ldr r0, =0x1388
.Lgk25_13:
.Lgk25_14:
	add r0, r0, r6
.Lgk25_15:
.Lgk25_16:
	b .Lgk25_333
.Lgk25_17:
	ldr r0, =0x28
.Lgk25_18:
.Lgk25_19:
	mov r3, r6
.Lgk25_20:
	ldr r2, =0x3
.Lgk25_21:
	add r3, r3, r2
.Lgk25_22:
.Lgk25_23:
	mov r2, r5
.Lgk25_24:
	ldr r1, =0x5
.Lgk25_25:
	add r2, r2, r1
.Lgk25_26:
	mul r3, r3, r2
.Lgk25_27:
	ldr r2, =0x7f
.Lgk25_28:
.Lgk25_29:
	and r3, r3, r2
.Lgk25_30:
	add r0, r0, r3
.Lgk25_31:
	ldr r2, =0x18
.Lgk25_32:
.Lgk25_33:
	mov r3, r6
.Lgk25_34:
	ldr r1, =0x7
.Lgk25_35:
	add r3, r3, r1
.Lgk25_36:
.Lgk25_37:
	mov r1, r5
.Lgk25_38:
	ldr r8, =0xb
.Lgk25_39:
	add r1, r1, r8
.Lgk25_40:
	mul r3, r3, r1
.Lgk25_41:
	ldr r1, =0x3f
.Lgk25_42:
.Lgk25_43:
	and r3, r3, r1
.Lgk25_44:
	add r2, r2, r3
.Lgk25_45:
	ldr r7, =0x38
.Lgk25_46:
.Lgk25_47:
	mov r3, r6
.Lgk25_48:
	ldr r1, =0xd
.Lgk25_49:
	add r3, r3, r1
.Lgk25_50:
.Lgk25_51:
	mov r1, r5
.Lgk25_52:
	ldr r8, =0x7
.Lgk25_53:
	add r1, r1, r8
.Lgk25_54:
	mul r3, r3, r1
.Lgk25_55:
	ldr r1, =0xff
.Lgk25_56:
.Lgk25_57:
	and r3, r3, r1
.Lgk25_58:
	add r7, r7, r3
.Lgk25_59:
.Lgk25_60:
	mov r3, r2
	str r3, [sp, #8]
.Lgk25_61:
.Lgk25_62:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_63:
.Lgk25_64:
.Lgk25_65:
	add r12, r10, r3
	blx r12
.Lgk25_66:
	mov r8, r0
.Lgk25_67:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_68:
	ldr r0, [sp, #8]
.Lgk25_69:
.Lgk25_70:
	add r12, r10, r3
	blx r12
.Lgk25_71:
	str r0, [sp, #16]
.Lgk25_72:
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_73:
	mov r0, r7
.Lgk25_74:
.Lgk25_75:
	add r12, r10, r3
	blx r12
.Lgk25_76:
.Lgk25_77:
	mov r7, r8
.Lgk25_78:
	ldr r8, [sp, #16]
.Lgk25_79:
	mov r3, r0
	str r3, [sp, #0]
.Lgk25_80:
	ldr r3, =0x0
.Lgk25_81:
	cmp r7, r3
	bne .Lgk25_89
.Lgk25_82:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_83:
.Lgk25_84:
	ldr r2, =0x64
.Lgk25_85:
	add r3, r3, r2
.Lgk25_86:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_87:
.Lgk25_88:
	b .Lgk25_212
.Lgk25_89:
	ldr r3, =0x0
.Lgk25_90:
	cmp r8, r3
	bne .Lgk25_98
.Lgk25_91:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_92:
.Lgk25_93:
	ldr r2, =0x64
.Lgk25_94:
	add r3, r3, r2
.Lgk25_95:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_96:
.Lgk25_97:
	b .Lgk25_211
.Lgk25_98:
	ldr r2, =0x0
.Lgk25_99:
	ldr r3, [sp, #0]
	cmp r3, r2
	bne .Lgk25_107
.Lgk25_100:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_101:
.Lgk25_102:
	ldr r2, =0x64
.Lgk25_103:
	add r3, r3, r2
.Lgk25_104:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_105:
.Lgk25_106:
	b .Lgk25_210
.Lgk25_107:
	mov r3, r6
.Lgk25_108:
	add r3, r3, r5
.Lgk25_109:
	mov r2, r7
.Lgk25_110:
	str r3, [r10, r2]
.Lgk25_111:
	mov r3, r6
.Lgk25_112:
	mov r2, r5
.Lgk25_113:
	lsl r2, r2, #1
.Lgk25_114:
	add r3, r3, r2
.Lgk25_115:
	mov r2, r8
.Lgk25_116:
	str r3, [r10, r2]
.Lgk25_117:
	mov r2, r6
.Lgk25_118:
	mov r3, r5
.Lgk25_119:
	ldr r1, =0x3
.Lgk25_120:
	mul r3, r3, r1
.Lgk25_121:
	add r2, r2, r3
.Lgk25_122:
	ldr r3, [sp, #0]
	mov r1, r3
.Lgk25_123:
	str r2, [r10, r1]
.Lgk25_124:
	mov r3, r6
.Lgk25_125:
	add r3, r3, r5
.Lgk25_126:
	mov r2, r7
.Lgk25_127:
	ldr r2, [r10, r2]
.Lgk25_128:
	cmp r2, r3
	beq .Lgk25_136
.Lgk25_129:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_130:
.Lgk25_131:
	ldr r2, =0x1
.Lgk25_132:
	add r3, r3, r2
.Lgk25_133:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_134:
.Lgk25_135:
	b .Lgk25_138
.Lgk25_136:
	ldr r3, =0x0
.Lgk25_137:
.Lgk25_138:
	mov r3, r6
.Lgk25_139:
	mov r2, r5
.Lgk25_140:
	lsl r2, r2, #1
.Lgk25_141:
	add r3, r3, r2
.Lgk25_142:
	mov r2, r8
.Lgk25_143:
	ldr r2, [r10, r2]
.Lgk25_144:
	cmp r2, r3
	beq .Lgk25_152
.Lgk25_145:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_146:
.Lgk25_147:
	ldr r2, =0x1
.Lgk25_148:
	add r3, r3, r2
.Lgk25_149:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_150:
.Lgk25_151:
	b .Lgk25_154
.Lgk25_152:
	ldr r3, =0x0
.Lgk25_153:
.Lgk25_154:
	mov r2, r6
.Lgk25_155:
	mov r3, r5
.Lgk25_156:
	ldr r1, =0x3
.Lgk25_157:
	mul r3, r3, r1
.Lgk25_158:
	add r2, r2, r3
.Lgk25_159:
	ldr r3, [sp, #0]
	mov r1, r3
.Lgk25_160:
	ldr r3, [r10, r1]
.Lgk25_161:
	cmp r3, r2
	beq .Lgk25_169
.Lgk25_162:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_163:
.Lgk25_164:
	ldr r2, =0x1
.Lgk25_165:
	add r3, r3, r2
.Lgk25_166:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_167:
.Lgk25_168:
	b .Lgk25_171
.Lgk25_169:
	ldr r3, =0x0
.Lgk25_170:
.Lgk25_171:
	ldr r3, =0x1
.Lgk25_172:
	mov r2, r5
.Lgk25_173:
	and r2, r2, r3
.Lgk25_174:
	ldr r3, =0x0
.Lgk25_175:
	cmp r2, r3
	bne .Lgk25_193
.Lgk25_176:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_177:
	mov r0, r8
.Lgk25_178:
.Lgk25_179:
	add r12, r10, r3
	blx r12
.Lgk25_180:
.Lgk25_181:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_182:
	mov r0, r7
.Lgk25_183:
.Lgk25_184:
	add r12, r10, r3
	blx r12
.Lgk25_185:
.Lgk25_186:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_187:
	ldr r0, [sp, #0]
.Lgk25_188:
.Lgk25_189:
	add r12, r10, r3
	blx r12
.Lgk25_190:
.Lgk25_191:
.Lgk25_192:
	b .Lgk25_209
.Lgk25_193:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_194:
	ldr r0, [sp, #0]
.Lgk25_195:
.Lgk25_196:
	add r12, r10, r3
	blx r12
.Lgk25_197:
.Lgk25_198:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_199:
	mov r0, r8
.Lgk25_200:
.Lgk25_201:
	add r12, r10, r3
	blx r12
.Lgk25_202:
.Lgk25_203:
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_204:
	mov r0, r7
.Lgk25_205:
.Lgk25_206:
	add r12, r10, r3
	blx r12
.Lgk25_207:
.Lgk25_208:
.Lgk25_209:
	mov r3, r0
.Lgk25_210:
.Lgk25_211:
.Lgk25_212:
.Lgk25_213:
.Lgk25_214:
	ldr r3, =0x3
.Lgk25_215:
	mov r2, r5
.Lgk25_216:
	and r2, r2, r3
.Lgk25_217:
	ldr r3, =0x0
.Lgk25_218:
	cmp r2, r3
	bne .Lgk25_266
.Lgk25_219:
	ldr r12, =__gk_symoff_gk_kmalloc
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_220:
	ldr r0, =0x60
.Lgk25_221:
.Lgk25_222:
	add r0, r0, r6
.Lgk25_223:
.Lgk25_224:
.Lgk25_225:
	add r12, r10, r3
	blx r12
.Lgk25_226:
.Lgk25_227:
.Lgk25_228:
	ldr r3, =0x0
.Lgk25_229:
	cmp r0, r3
	bne .Lgk25_237
.Lgk25_230:
	add r12, r10, r4
	ldr r3, [r12, #28]
.Lgk25_231:
.Lgk25_232:
	ldr r2, =0x1
.Lgk25_233:
	add r3, r3, r2
.Lgk25_234:
	add r12, r10, r4
	str r3, [r12, #28]
.Lgk25_235:
.Lgk25_236:
	b .Lgk25_263
.Lgk25_237:
	ldr r3, =0x2328
.Lgk25_238:
.Lgk25_239:
	add r3, r3, r5
.Lgk25_240:
	mov r2, r0
.Lgk25_241:
	str r3, [r10, r2]
.Lgk25_242:
	ldr r3, =0x2328
.Lgk25_243:
.Lgk25_244:
	add r3, r3, r5
.Lgk25_245:
	mov r2, r0
.Lgk25_246:
	ldr r2, [r10, r2]
.Lgk25_247:
	cmp r2, r3
	beq .Lgk25_255
.Lgk25_248:
	add r12, r10, r4
	ldr r3, [r12, #28]
.Lgk25_249:
.Lgk25_250:
	ldr r2, =0x1
.Lgk25_251:
	add r3, r3, r2
.Lgk25_252:
	add r12, r10, r4
	str r3, [r12, #28]
.Lgk25_253:
.Lgk25_254:
	b .Lgk25_257
.Lgk25_255:
	ldr r3, =0x0
.Lgk25_256:
.Lgk25_257:
	ldr r12, =__gk_symoff_gk_kfree
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_258:
.Lgk25_259:
.Lgk25_260:
	add r12, r10, r3
	blx r12
.Lgk25_261:
.Lgk25_262:
	mov r3, r0
.Lgk25_263:
.Lgk25_264:
.Lgk25_265:
	b .Lgk25_268
.Lgk25_266:
	ldr r3, =0x0
.Lgk25_267:
.Lgk25_268:
	ldr r3, =0x7
.Lgk25_269:
	mov r2, r5
.Lgk25_270:
	and r2, r2, r3
.Lgk25_271:
	ldr r3, =0x3
.Lgk25_272:
	cmp r2, r3
	bne .Lgk25_312
.Lgk25_273:
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_274:
	ldr r0, =0xc8
.Lgk25_275:
.Lgk25_276:
	add r0, r0, r6
.Lgk25_277:
.Lgk25_278:
.Lgk25_279:
	add r12, r10, r3
	blx r12
.Lgk25_280:
.Lgk25_281:
.Lgk25_282:
	ldr r3, =0x0
.Lgk25_283:
	cmp r0, r3
	beq .Lgk25_291
.Lgk25_284:
	add r12, r10, r4
	ldr r3, [r12, #24]
.Lgk25_285:
.Lgk25_286:
	ldr r2, =0x1
.Lgk25_287:
	add r3, r3, r2
.Lgk25_288:
	add r12, r10, r4
	str r3, [r12, #24]
.Lgk25_289:
.Lgk25_290:
	b .Lgk25_309
.Lgk25_291:
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_292:
	ldr r0, =0xc8
.Lgk25_293:
.Lgk25_294:
	add r0, r0, r6
.Lgk25_295:
	ldr r1, =0x12c
.Lgk25_296:
.Lgk25_297:
	add r1, r1, r6
.Lgk25_298:
.Lgk25_299:
.Lgk25_300:
.Lgk25_301:
	add r12, r10, r3
	blx r12
.Lgk25_302:
.Lgk25_303:
	add r12, r10, r4
	ldr r3, [r12, #8]
.Lgk25_304:
.Lgk25_305:
	ldr r2, =0x3e8
.Lgk25_306:
	add r3, r3, r2
.Lgk25_307:
	add r12, r10, r4
	str r3, [r12, #8]
.Lgk25_308:
.Lgk25_309:
.Lgk25_310:
.Lgk25_311:
	b .Lgk25_314
.Lgk25_312:
	ldr r3, =0x0
.Lgk25_313:
.Lgk25_314:
.Lgk25_315:
	ldr r3, =0x1
.Lgk25_316:
	add r5, r5, r3
.Lgk25_317:
	str r5, [r10, r4]
.Lgk25_318:
	add r12, r10, r4
	ldr r3, [r12, #4]
.Lgk25_319:
.Lgk25_320:
	ldr r2, =0x1
.Lgk25_321:
	add r3, r3, r2
.Lgk25_322:
	add r12, r10, r4
	str r3, [r12, #4]
.Lgk25_323:
	ldr r12, =__gk_symoff_gk_suspend
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_324:
.Lgk25_325:
	add r12, r10, r3
	blx r12
.Lgk25_326:
.Lgk25_327:
	ldr r12, =__gk_symoff_gk_soak_step
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk25_328:
	mov r0, r4
.Lgk25_329:
.Lgk25_330:
	add r12, r10, r3
	blx r12
.Lgk25_331:
.Lgk25_332:
.Lgk25_333:
.Lgk25_334:
.Lgk25_335:
.Lgk25_336:
	add sp, sp, #24
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_gk_soak_step, .-gkfn_gk_soak_step
	.ltorg

	.global gkfn_gk_soak_worker
	.type gkfn_gk_soak_worker, %function
gkfn_gk_soak_worker:
	push {lr}
.Lgk26_0:
.Lgk26_1:
.Lgk26_2:
	ldr r12, =__gk_symoff_gk_soak_step
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk26_3:
.Lgk26_4:
.Lgk26_5:
	add r12, r10, r3
	blx r12
.Lgk26_6:
.Lgk26_7:
.Lgk26_8:
.Lgk26_9:
	pop {pc}
	.size gkfn_gk_soak_worker, .-gkfn_gk_soak_worker
	.ltorg

	.global gkfn_top_level
	.type gkfn_top_level, %function
gkfn_top_level:
	push {lr}
.Lgk27_0:
	ldr r3, =gkfn_vector_dot
	sub r3, r3, r10
.Lgk27_1:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_2:
	ldr r3, =gkfn_vector_length
	sub r3, r3, r10
.Lgk27_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_4:
	ldr r3, =gkfn_vector_plus_bang
	sub r3, r3, r10
.Lgk27_5:
	ldr r12, =__gk_symoff_vector_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_6:
	ldr r3, =gkfn_vector_plus_star_bang
	sub r3, r3, r10
.Lgk27_7:
	ldr r12, =__gk_symoff_vector_plus_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_8:
	ldr r3, =gkfn_vector_cross_bang
	sub r3, r3, r10
.Lgk27_9:
	ldr r12, =__gk_symoff_vector_cross_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_10:
	ldr r3, =gkfn_vector_normalize_bang
	sub r3, r3, r10
.Lgk27_11:
	ldr r12, =__gk_symoff_vector_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_12:
	ldr r3, =gkfn_vector_matrix_star_bang
	sub r3, r3, r10
.Lgk27_13:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_14:
	ldr r3, =gkfn_quaternion_star_bang
	sub r3, r3, r10
.Lgk27_15:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_16:
	ldr r3, =gkfn_matrix_star_bang
	sub r3, r3, r10
.Lgk27_17:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_18:
	ldr r3, =gkfn_gk_proc_suspend_test
	sub r3, r3, r10
.Lgk27_19:
	ldr r12, =__gk_symoff_gk_proc_suspend_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_20:
	ldr r3, =gkfn_gk_proc_throw_test
	sub r3, r3, r10
.Lgk27_21:
	ldr r12, =__gk_symoff_gk_proc_throw_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_22:
	ldr r3, =gkfn_gk_proc_pool_test
	sub r3, r3, r10
.Lgk27_23:
	ldr r12, =__gk_symoff_gk_proc_pool_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_24:
	ldr r3, =0xc000
.Lgk27_25:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_26:
	ldr r12, =__gk_symoff_vector_dot
	add r3, r12, r11
.Lgk27_27:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk27_28:
	add r12, r10, r2
	str r3, [r12, #4]
.Lgk27_29:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk27_30:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk27_31:
	add r12, r10, r2
	str r3, [r12, #8]
.Lgk27_32:
	ldr r12, =__gk_symoff_proper_pair
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk27_33:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk27_34:
	add r12, r10, r2
	str r3, [r12, #12]
.Lgk27_35:
	ldr r3, =0x4d2
.Lgk27_36:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk27_37:
	add r12, r10, r2
	str r3, [r12, #16]
.Lgk27_38:
	ldr r3, =0xc020
.Lgk27_39:
	ldr r12, =__gk_symoff__starproper_fmt_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_40:
	ldr r3, =0xc050
.Lgk27_41:
	ldr r12, =__gk_symoff__starproper_str_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_42:
	ldr r3, =gkfn_gk_make_pair
	sub r3, r3, r10
.Lgk27_43:
	ldr r12, =__gk_symoff_gk_make_pair
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_44:
	ldr r3, =gkfn_gk_rec_num
	sub r3, r3, r10
.Lgk27_45:
	ldr r12, =__gk_symoff_gk_rec_num
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_46:
	ldr r3, =gkfn_gk_fmt_test
	sub r3, r3, r10
.Lgk27_47:
	ldr r12, =__gk_symoff_gk_fmt_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_48:
	ldr r3, =gkfn_gk_proc_catch_test
	sub r3, r3, r10
.Lgk27_49:
	ldr r12, =__gk_symoff_gk_proc_catch_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_50:
	ldr r3, =gkfn_gk_proc_catch_nested_test
	sub r3, r3, r10
.Lgk27_51:
	ldr r12, =__gk_symoff_gk_proc_catch_nested_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_52:
	ldr r3, =gkfn_gk_proc_catch_miss_test
	sub r3, r3, r10
.Lgk27_53:
	ldr r12, =__gk_symoff_gk_proc_catch_miss_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_54:
	ldr r3, =gkfn_gk_proc_pool_fl_test
	sub r3, r3, r10
.Lgk27_55:
	ldr r12, =__gk_symoff_gk_proc_pool_fl_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_56:
	ldr r3, =0xc060
.Lgk27_57:
	ldr r12, =__gk_symoff__starproper_rec2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_58:
	ldr r3, =gkfn_gk_rec2_num
	sub r3, r3, r10
.Lgk27_59:
	ldr r12, =__gk_symoff_gk_rec2_num
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_60:
	ldr r3, =0xc080
.Lgk27_61:
	ldr r12, =__gk_symoff__starproper_str2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_62:
	ldr r3, =gkfn_gk_fmt2_test
	sub r3, r3, r10
.Lgk27_63:
	ldr r12, =__gk_symoff_gk_fmt2_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_64:
	ldr r3, =gkfn_gk_fmt2_dest
	sub r3, r3, r10
.Lgk27_65:
	ldr r12, =__gk_symoff_gk_fmt2_dest
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_66:
	ldr r3, =gkfn_gk_catch_form_thrower
	sub r3, r3, r10
.Lgk27_67:
	ldr r12, =__gk_symoff_gk_catch_form_thrower
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_68:
	ldr r3, =gkfn_gk_proc_catch_form_test
	sub r3, r3, r10
.Lgk27_69:
	ldr r12, =__gk_symoff_gk_proc_catch_form_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_70:
	ldr r3, =gkfn_gk_proc_catch_form_disarm_test
	sub r3, r3, r10
.Lgk27_71:
	ldr r12, =__gk_symoff_gk_proc_catch_form_disarm_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_72:
	ldr r3, =gkfn_gk_soak_step
	sub r3, r3, r10
.Lgk27_73:
	ldr r12, =__gk_symoff_gk_soak_step
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk27_74:
	ldr r0, =gkfn_gk_soak_worker
	sub r0, r0, r10
.Lgk27_75:
	ldr r12, =__gk_symoff_gk_soak_worker
	add r12, r12, r11
	str r0, [r10, r12]
.Lgk27_76:
.Lgk27_77:
.Lgk27_78:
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
	.balign 16
	.global gk_static_image
gk_static_image:
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x23
	.word 0x504f5250
	.word 0x462d5245
	.word 0x7620544d
	.word 0x253d6c61
	.word 0x65682064
	.word 0x78253d78
	.word 0x72747320
	.word 0x2073253d
	.word 0x646e65
	.word 0x0
	.word 0x0
	.word 0x7
	.word 0x2d6b616a
	.word 0x656e6f
	.word 0x0
	.word 0xffffffff
	.word 0x0
	.word 0x0
	.word 0x309
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x7
	.word 0x2d6b616a
	.word 0x6f7774
	.word 0x0
	.word 0x26
	.word 0x504f5250
	.word 0x462d5245
	.word 0x2032544d
	.word 0x447e3d6e
	.word 0x78656820
	.word 0x20587e3d
	.word 0x7e3d6863
	.word 0x3d732043
	.word 0x6520537e
	.word 0x646e
	.word 0x0
	.word 0xf
	.word 0x32544d46
	.word 0x3d762044
	.word 0x7320447e
	.word 0x537e3d
	.global gk_static_image_end
gk_static_image_end:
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
	.word gkfn_gk_make_pair
	.word gkfn_gk_rec_num
	.word gkfn_gk_fmt_test
	.word gkfn_gk_proc_catch_test
	.word gkfn_gk_proc_catch_nested_test
	.word gkfn_gk_proc_catch_miss_test
	.word gkfn_gk_proc_pool_fl_test
	.word gkfn_gk_rec2_num
	.word gkfn_gk_fmt2_test
	.word gkfn_gk_fmt2_dest
	.word gkfn_gk_catch_form_thrower
	.word gkfn_gk_proc_catch_form_test
	.word gkfn_gk_proc_catch_form_disarm_test
	.word gkfn_gk_soak_step
	.word gkfn_gk_soak_worker
	.word gkfn_top_level

	.global gk_func_table1
gk_func_table1:
	.word 0
