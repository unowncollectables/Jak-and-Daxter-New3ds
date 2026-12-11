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
	.set __gk_symoff_abs, 376
	.set __gk_symoff__star_x5fvu_reg_R_x5f_star, 384
	.set __gk_symoff_pc_rand, 392
	.set __gk_symoff_rand_vu, 400
	.set __gk_symoff_rand_vu_float_range, 408
	.set __gk_symoff_vector_float_star_bang, 416
	.set __gk_symoff__stardisplay_star, 424
	.set __gk_symoff_vector_plusfloat_star_bang, 432
	.set __gk_symoff_vector_xz_length, 440
	.set __gk_symoff_cos, 448
	.set __gk_symoff_sin, 456
	.set __gk_symoff_atan, 464
	.set __gk_symoff_deg_lerp_clamp, 472
	.set __gk_symoff_vector_rotate_star_bang, 480
	.set __gk_symoff_matrix_transpose_bang, 488
	.set __gk_symoff_matrix_identity_bang, 496
	.set __gk_symoff_matrix_rotate_x_bang, 504
	.set __gk_symoff_matrix_rotate_y_bang, 512
	.set __gk_symoff_matrix_rotate_z_bang, 520
	.set __gk_symoff_vector_sincos_bang, 528
	.set __gk_symoff_matrix_axis_sin_cos_bang, 536
	.set __gk_symoff_matrix_3x3_determinant, 544
	.set __gk_symoff_matrix_4x4_determinant, 552
	.set __gk_symoff_acos_rad, 560
	.set __gk_symoff_quaternion_float_star_bang, 568
	.set __gk_symoff_matrix__gtquaternion, 576
	.set __gk_symoff_quaternion_vector_len, 584
	.set __gk_symoff_atan2_rad, 592
	.set __gk_symoff_sincos_rad_bang, 600
	.set __gk_symoff_quaternion_dot, 608
	.set __gk_symoff_quaternion_normalize_bang, 616
	.set __gk_symoff_atan_series_rad, 624
	.set __gk_symoff_vector_sin_rad_bang, 632
	.set __gk_symoff_vector_rad_lt_vector_deg_sl2_bang, 640
	.set __gk_symoff_vector_sincos_rad_bang, 648
	.set __gk_symoff_quaternion__gtmatrix, 656
	.set __gk_symoff_vector_z_quaternion_bang, 664
	.set __gk_symoff_quaternion_y_angle, 672
	.set __gk_symoff_deg_diff, 680
	.set __gk_symoff_quaternion_vector_angle_bang, 688
	.set __gk_symoff_vector_x_quaternion_bang, 696
	.set __gk_symoff_acos, 704
	.set __gk_symoff_vector_xz_normalize_bang, 712
	.set __gk_symoff_quaternion_from_two_vectors_max_angle_bang, 720
	.set __gk_symoff_vector_y_angle, 728
	.set __gk_symoff_deg_, 736
	.set __gk_symoff__starsin_poly_vec2_star, 744
	.set __gk_symoff__starsin_poly_vec_star, 752
	.set __gk_symoff__starcos_poly_vec_star, 760
	.set __gk_symoff_vector_rad_lt_vector_deg_bang, 768
	.set __gk_symoff_sign, 776
	.set __gk_symoff_exp_slead, 784
	.set __gk_symoff_exp_strail, 792
	.set __gk_symoff_atan0, 800
	.set __gk_symoff_asin, 808
	.set __gk_symoff_lerp, 816
	.set __gk_symoff_sinerp, 824
	.set __gk_symoff_coserp, 832
	.set __gk_symoff_coserp180, 840
	.set __gk_symoff_gk_rec2_num, 848
	.set __gk_symoff_gk_fmt2_test, 856
	.set __gk_symoff_gk_fmt2_dest, 864
	.set __gk_symoff_gk_proc_catch_form_test, 872
	.set __gk_symoff_gk_proc_catch_form_disarm_test, 880
	.set __gk_symoff_gk_soak_worker, 888
	.set __gk_symoff_truncate, 896
	.set __gk_symoff_integral_q, 904
	.set __gk_symoff_fractional_part, 912
	.set __gk_symoff_log2, 920
	.set __gk_symoff_seek, 928
	.set __gk_symoff_lerp_scale, 936
	.set __gk_symoff_lerp_clamp, 944
	.set __gk_symoff_seekl, 952
	.set __gk_symoff_rand_vu_init, 960
	.set __gk_symoff_rand_vu_nostep, 968
	.set __gk_symoff_rand_vu_percent_q, 976
	.set __gk_symoff_rand_vu_int_range, 984
	.set __gk_symoff_rand_vu_int_count, 992
	.set __gk_symoff__starnull_vector_star, 1000
	.set __gk_symoff__staridentity_vector_star, 1008
	.set __gk_symoff__starx_vector_star, 1016
	.set __gk_symoff__stary_vector_star, 1024
	.set __gk_symoff__starz_vector_star, 1032
	.set __gk_symoff__starup_vector_star, 1040
	.set __gk_symoff_vector_dot_vu, 1048
	.set __gk_symoff_vector4_dot, 1056
	.set __gk_symoff_vector4_dot_vu, 1064
	.set __gk_symoff_vector__bang, 1072
	.set __gk_symoff_vector_zero_bang, 1080
	.set __gk_symoff_vector_reset_bang, 1088
	.set __gk_symoff_vector_copy_bang, 1096
	.set __gk_symoff__starzero_vector_star, 1104
	.set __gk_symoff_matrix_copy_bang, 1112
	.set __gk_symoff__starunity_quaternion_star, 1120
	.set __gk_symoff_vector_plusfloat_bang, 1128
	.set __gk_symoff_vector_star_bang, 1136
	.set __gk_symoff_vector__star_bang, 1144
	.set __gk_symoff_vector_sl_bang, 1152
	.set __gk_symoff_vector_average_bang, 1160
	.set __gk_symoff_vector__float_star_bang, 1168
	.set __gk_symoff_vector_float_sl_bang, 1176
	.set __gk_symoff_vector_negate_bang, 1184
	.set __gk_symoff_vector_negate_in_place_bang, 1192
	.set __gk_symoff_vector_delta, 1200
	.set __gk_symoff_vector_seek_bang, 1208
	.set __gk_symoff_vector_seek_2d_xz_smooth_bang, 1216
	.set __gk_symoff_vector_seek_2d_yz_smooth_bang, 1224
	.set __gk_symoff_vector_seek_3d_smooth_bang, 1232
	.set __gk_symoff_seek_with_smooth, 1240
	.set __gk_symoff_vector_identity_bang, 1248
	.set __gk_symoff_vector_seconds, 1256
	.set __gk_symoff_vector_seconds_bang, 1264
	.set __gk_symoff_vector_v_bang, 1272
	.set __gk_symoff_vector_v_plus_bang, 1280
	.set __gk_symoff_vector_v_starfloat_plus_bang, 1288
	.set __gk_symoff_vector_v_plus_plus_bang, 1296
	.set __gk_symoff_vector_v_starfloat_bang, 1304
	.set __gk_symoff_vector_v_starfloat_plus_plus_bang, 1312
	.set __gk_symoff_vector_to_ups_bang, 1320
	.set __gk_symoff_vector_from_ups_bang, 1328
	.set __gk_symoff_vector_length_squared, 1336
	.set __gk_symoff_vector_xz_length_squared, 1344
	.set __gk_symoff_vector_vector_distance, 1352
	.set __gk_symoff_vector_vector_distance_squared, 1360
	.set __gk_symoff_vector_vector_xz_distance, 1368
	.set __gk_symoff_vector_vector_xz_distance_squared, 1376
	.set __gk_symoff_vector_normalize_ret_len_bang, 1384
	.set __gk_symoff_vector_normalize_copy_bang, 1392
	.set __gk_symoff_vector_length_max_bang, 1400
	.set __gk_symoff_vector_xz_length_max_bang, 1408
	.set __gk_symoff_vector_rotate_around_y_bang, 1416
	.set __gk_symoff_rotate_y_lt_vector_plusvector, 1424
	.set __gk_symoff_vector_cvt_x2ew_x2es_bang, 1432
	.set __gk_symoff_vector_cvt_x2es_x2ew_bang, 1440
	.set __gk_symoff_rot_zxy_from_vector_bang, 1448
	.set __gk_symoff_rot_zyx_from_vector_bang, 1456
	.set __gk_symoff_vector_lerp_bang, 1464
	.set __gk_symoff_vector_lerp_clamp_bang, 1472
	.set __gk_symoff_vector4_lerp_bang, 1480
	.set __gk_symoff_vector4_lerp_clamp_bang, 1488
	.set __gk_symoff_vector_deg_lerp_clamp_bang, 1496
	.set __gk_symoff_vector3s_copy_bang, 1504
	.set __gk_symoff_vector3s_plus_bang, 1512
	.set __gk_symoff_vector3s_starfloat_bang, 1520
	.set __gk_symoff_vector3s__bang, 1528
	.set __gk_symoff_spheres_overlap_q, 1536
	.set __gk_symoff_sphere_lt_vector_bang, 1544
	.set __gk_symoff_sphere_lt_vector_plusr_bang, 1552
	.set __gk_symoff_rand_vu_sphere_point_bang, 1560
	.set __gk_symoff_matrix_plus_bang, 1568
	.set __gk_symoff_matrix__bang, 1576
	.set __gk_symoff_matrixp_star_bang, 1584
	.set __gk_symoff_vector3s_matrix_star_bang, 1592
	.set __gk_symoff_vector3s_rotate_star_bang, 1600
	.set __gk_symoff_matrix_inverse_of_rot_trans_bang, 1608
	.set __gk_symoff_matrix_4x4_inverse_bang, 1616
	.set __gk_symoff_matrix_translate_bang, 1624
	.set __gk_symoff_matrix_translate_plus_bang, 1632
	.set __gk_symoff_matrix_scale_bang, 1640
	.set __gk_symoff_scale_matrix_bang, 1648
	.set __gk_symoff_matrix_inv_scale_bang, 1656
	.set __gk_symoff_column_scale_matrix_bang, 1664
	.set __gk_symoff_matrix_rotate_zyx_bang, 1672
	.set __gk_symoff_matrix_rotate_xyz_bang, 1680
	.set __gk_symoff_matrix_rotate_zxy_bang, 1688
	.set __gk_symoff_matrix_rotate_yxz_bang, 1696
	.set __gk_symoff_matrix_rotate_yzx_bang, 1704
	.set __gk_symoff_matrix_rotate_yxy_bang, 1712
	.set __gk_symoff_matrix_rotate_yx_bang, 1720
	.set __gk_symoff_matrix_axis_sin_cos_vu_bang, 1728
	.set __gk_symoff_matrix_axis_angle_bang, 1736
	.set __gk_symoff_matrix_lerp_bang, 1744
	.set __gk_symoff_matrix3_determinant, 1752
	.set __gk_symoff_matrix_3x3_inverse_bang, 1760
	.set __gk_symoff_matrix_3x3_inverse_transpose_bang, 1768
	.set __gk_symoff_matrix3_inverse_transpose_bang, 1776
	.set __gk_symoff_matrix_4x4_inverse_transpose_bang, 1784
	.set __gk_symoff_matrix_y_angle, 1792
	.set __gk_symoff_quaternion_axis_angle_bang, 1800
	.set __gk_symoff_vector_angle_lt_quaternion_bang, 1808
	.set __gk_symoff_quaternion_zero_bang, 1816
	.set __gk_symoff_quaternion_identity_bang, 1824
	.set __gk_symoff_quaternion_i_bang, 1832
	.set __gk_symoff_quaternion_j_bang, 1840
	.set __gk_symoff_quaternion_k_bang, 1848
	.set __gk_symoff_quaternion_copy_bang, 1856
	.set __gk_symoff_quaternion_set_bang, 1864
	.set __gk_symoff_quaternion_plus_bang, 1872
	.set __gk_symoff_quaternion__bang, 1880
	.set __gk_symoff_quaternion_negate_bang, 1888
	.set __gk_symoff_quaternion_conjugate_bang, 1896
	.set __gk_symoff_quaternion_float_sl_bang, 1904
	.set __gk_symoff_quaternion_norm2, 1912
	.set __gk_symoff_quaternion_norm, 1920
	.set __gk_symoff_quaternion_inverse_bang, 1928
	.set __gk_symoff_quaternion_right_mult_matrix_bang, 1936
	.set __gk_symoff_quaternion_left_mult_matrix_bang, 1944
	.set __gk_symoff_matrix_with_scale__gtquaternion, 1952
	.set __gk_symoff_quaternion_log_bang, 1960
	.set __gk_symoff_quaternion_exp_bang, 1968
	.set __gk_symoff_quaternion_slerp_bang, 1976
	.set __gk_symoff_quaternion_pseudo_slerp_bang, 1984
	.set __gk_symoff_quaternion_zxy_bang, 1992
	.set __gk_symoff_vector_y_quaternion_bang, 2000
	.set __gk_symoff_quaternion_vector_y_angle, 2008
	.set __gk_symoff_quaternion_rotate_local_x_bang, 2016
	.set __gk_symoff_quaternion_rotate_local_y_bang, 2024
	.set __gk_symoff_quaternion_rotate_local_z_bang, 2032
	.set __gk_symoff_quaternion_rotate_y_bang, 2040
	.set __gk_symoff_quaternion_rotate_x_bang, 2048
	.set __gk_symoff_quaternion_rotate_z_bang, 2056
	.set __gk_symoff_quaternion_delta_y, 2064
	.set __gk_symoff_quaternion_rotate_y_to_vector_bang, 2072
	.set __gk_symoff_vector_rotate_y_bang, 2080
	.set __gk_symoff_vector_x_angle, 2088
	.set __gk_symoff_quaterion_lt_rotate_y_vector, 2096
	.set __gk_symoff_quaternion_xz_angle, 2104
	.set __gk_symoff_radmod, 2112
	.set __gk_symoff_deg_seek_smooth, 2120
	.set __gk_symoff_binary_table, 2128
	.set __gk_symoff_sincos_table, 2136
	.set __gk_symoff_sin_rad, 2144
	.set __gk_symoff_cos_rad, 2152
	.set __gk_symoff_vector_cos_rad_bang, 2160
	.set __gk_symoff_sincos_bang, 2168
	.set __gk_symoff_tan_rad, 2176
	.set __gk_symoff_tan, 2184
	.set __gk_symoff_atan_rad, 2192
	.set __gk_symoff_exp, 2200
	.set __gk_symoff_sinerp_clamp, 2208
	.set __gk_symoff_coserp_clamp, 2216
	.set __gk_symoff_coserp180_clamp, 2224
	.set __gk_symoff_ease_in_out, 2232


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
.Lgk6_91:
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
.Lgk7_83:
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
	b .Lgkpool_0
	.ltorg
.Lgkpool_0:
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

	.global gkfn_truncate
	.type gkfn_truncate, %function
gkfn_truncate:
	push {lr}
.Lgk27_0:
.Lgk27_1:
.Lgk27_2:
	vmov s12, r0
.Lgk27_3:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk27_4:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk27_5:
	vmov r0, s12
.Lgk27_6:
.Lgk27_7:
.Lgk27_8:
	pop {pc}
	.size gkfn_truncate, .-gkfn_truncate
	.ltorg

	.global gkfn_integral_q
	.type gkfn_integral_q, %function
gkfn_integral_q:
	push {lr}
.Lgk28_0:
.Lgk28_1:
.Lgk28_2:
	vmov s12, r0
.Lgk28_3:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk28_4:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk28_5:
.Lgk28_6:
	vmov s8, r0
.Lgk28_7:
	mov r0, r11
.Lgk28_8:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk28_11
.Lgk28_9:
	add r0, r11, #8
.Lgk28_10:
.Lgk28_11:
.Lgk28_12:
.Lgk28_13:
	pop {pc}
	.size gkfn_integral_q, .-gkfn_integral_q
	.ltorg

	.global gkfn_fractional_part
	.type gkfn_fractional_part, %function
gkfn_fractional_part:
	push {lr}
.Lgk29_0:
.Lgk29_1:
.Lgk29_2:
	vmov s12, r0
.Lgk29_3:
.Lgk29_4:
	vmov s8, r0
.Lgk29_5:
	vcvt.s32.f32 s8, s8
	vmov r3, s8
.Lgk29_6:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk29_7:
.Lgk29_8:
	vsub.f32 s12, s12, s8
.Lgk29_9:
	vmov r0, s12
.Lgk29_10:
.Lgk29_11:
.Lgk29_12:
	pop {pc}
	.size gkfn_fractional_part, .-gkfn_fractional_part
	.ltorg

	.global gkfn_log2
	.type gkfn_log2, %function
gkfn_log2:
	push {lr}
.Lgk30_0:
.Lgk30_1:
.Lgk30_2:
	vmov s12, r0
	vcvt.f32.s32 s12, s12
.Lgk30_3:
.Lgk30_4:
	vmov r0, s12
.Lgk30_5:
.Lgk30_6:
	asr r0, r0, #23
.Lgk30_7:
.Lgk30_8:
	ldr r3, =0x7f
.Lgk30_9:
	sub r0, r0, r3
.Lgk30_10:
.Lgk30_11:
.Lgk30_12:
	pop {pc}
	.size gkfn_log2, .-gkfn_log2
	.ltorg

	.global gkfn_seek
	.type gkfn_seek, %function
gkfn_seek:
	push {lr}
.Lgk31_0:
.Lgk31_1:
.Lgk31_2:
.Lgk31_3:
.Lgk31_4:
	vmov s12, r1
.Lgk31_5:
.Lgk31_6:
	vmov s8, r0
.Lgk31_7:
	vsub.f32 s12, s12, s8
.Lgk31_8:
.Lgk31_9:
	ldr r3, =0x0
.Lgk31_10:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk31_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk31_16
.Lgk31_12:
	ldr r12, =gk_static_3
	vldr s8, [r12]
.Lgk31_13:
	vsub.f32 s8, s8, s12
.Lgk31_14:
	vmov r3, s8
.Lgk31_15:
	b .Lgk31_17
.Lgk31_16:
	vmov r3, s12
.Lgk31_17:
	vmov s8, r2
.Lgk31_18:
	vmov s4, r3
.Lgk31_19:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk31_22
.Lgk31_20:
.Lgk31_21:
	b .Lgk31_36
.Lgk31_22:
	ldr r3, =0x0
.Lgk31_23:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk31_24:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk31_31
.Lgk31_25:
	vmov s12, r0
.Lgk31_26:
.Lgk31_27:
	vmov s8, r2
.Lgk31_28:
	vadd.f32 s12, s12, s8
.Lgk31_29:
	vmov r1, s12
.Lgk31_30:
	b .Lgk31_36
.Lgk31_31:
	vmov s12, r0
.Lgk31_32:
.Lgk31_33:
	vmov s8, r2
.Lgk31_34:
	vsub.f32 s12, s12, s8
.Lgk31_35:
	vmov r1, s12
.Lgk31_36:
.Lgk31_37:
	mov r0, r1
.Lgk31_38:
.Lgk31_39:
	pop {pc}
	.size gkfn_seek, .-gkfn_seek
	.ltorg

	.global gkfn_lerp
	.type gkfn_lerp, %function
gkfn_lerp:
	push {lr}
.Lgk32_0:
.Lgk32_1:
.Lgk32_2:
.Lgk32_3:
.Lgk32_4:
	vmov s12, r0
.Lgk32_5:
.Lgk32_6:
	vmov s8, r2
.Lgk32_7:
.Lgk32_8:
	vmov s4, r1
.Lgk32_9:
.Lgk32_10:
	vmov s0, r0
.Lgk32_11:
	vsub.f32 s4, s4, s0
.Lgk32_12:
	vmul.f32 s8, s8, s4
.Lgk32_13:
	vadd.f32 s12, s12, s8
.Lgk32_14:
	vmov r0, s12
.Lgk32_15:
.Lgk32_16:
.Lgk32_17:
	pop {pc}
	.size gkfn_lerp, .-gkfn_lerp
	.ltorg

	.global gkfn_lerp_scale
	.type gkfn_lerp_scale, %function
gkfn_lerp_scale:
	push {r4, r8, lr}
	vpush {d8, d9}
.Lgk33_0:
.Lgk33_1:
.Lgk33_2:
.Lgk33_3:
.Lgk33_4:
.Lgk33_5:
.Lgk33_6:
	ldr r12, =gk_static_4
	vldr s12, [r12]
.Lgk33_7:
.Lgk33_8:
	ldr r12, =gk_static_5
	vldr s8, [r12]
.Lgk33_9:
.Lgk33_10:
	vmov s4, r2
.Lgk33_11:
.Lgk33_12:
	vmov s0, r3
.Lgk33_13:
	vsub.f32 s4, s4, s0
.Lgk33_14:
	vmov s0, r4
.Lgk33_15:
.Lgk33_16:
	vmov s16, r3
.Lgk33_17:
	vsub.f32 s0, s0, s16
.Lgk33_18:
	ldr r12, =gk_static_6
	vldr s16, [r12]
.Lgk33_19:
	vcmp.f32 s16, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk33_23
.Lgk33_20:
.Lgk33_21:
	vdiv.f32 s4, s4, s0
.Lgk33_22:
	b .Lgk33_32
.Lgk33_23:
	ldr r3, =0x7f7fffff
.Lgk33_24:
	ldr r2, =0x80000000
.Lgk33_25:
	vmov r8, s4
.Lgk33_26:
	and r8, r8, r2
.Lgk33_27:
	eor r3, r3, r8
.Lgk33_28:
	vmov r8, s0
.Lgk33_29:
	and r8, r8, r2
.Lgk33_30:
	eor r3, r3, r8
.Lgk33_31:
	vmov s4, r3
.Lgk33_32:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	vmovpl.f32 s8, s4
.Lgk33_33:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	vmovle.f32 s12, s8
.Lgk33_34:
.Lgk33_35:
	ldr r12, =gk_static_7
	vldr s8, [r12]
.Lgk33_36:
.Lgk33_37:
	vsub.f32 s8, s8, s12
.Lgk33_38:
.Lgk33_39:
	vmov s4, r0
.Lgk33_40:
	vmul.f32 s8, s8, s4
.Lgk33_41:
.Lgk33_42:
.Lgk33_43:
	vmov s4, r1
.Lgk33_44:
	vmul.f32 s12, s12, s4
.Lgk33_45:
	vadd.f32 s8, s8, s12
.Lgk33_46:
.Lgk33_47:
	vmov r0, s8
.Lgk33_48:
.Lgk33_49:
.Lgk33_50:
	vpop {d8, d9}
	pop {r4, r8, pc}
	.size gkfn_lerp_scale, .-gkfn_lerp_scale
	.ltorg

	.global gkfn_lerp_clamp
	.type gkfn_lerp_clamp, %function
gkfn_lerp_clamp:
	push {lr}
.Lgk34_0:
.Lgk34_1:
.Lgk34_2:
.Lgk34_3:
.Lgk34_4:
	ldr r12, =gk_static_8
	vldr s12, [r12]
.Lgk34_5:
	vmov s8, r2
.Lgk34_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk34_9
.Lgk34_7:
.Lgk34_8:
	b .Lgk34_28
.Lgk34_9:
	vmov s12, r2
.Lgk34_10:
	ldr r12, =gk_static_9
	vldr s8, [r12]
.Lgk34_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk34_14
.Lgk34_12:
	mov r0, r1
.Lgk34_13:
	b .Lgk34_28
.Lgk34_14:
	ldr r12, =gk_static_10
	vldr s12, [r12]
.Lgk34_15:
.Lgk34_16:
	vmov s8, r2
.Lgk34_17:
	vsub.f32 s12, s12, s8
.Lgk34_18:
.Lgk34_19:
	vmov s8, r0
.Lgk34_20:
	vmul.f32 s12, s12, s8
.Lgk34_21:
.Lgk34_22:
	vmov s8, r2
.Lgk34_23:
.Lgk34_24:
	vmov s4, r1
.Lgk34_25:
	vmul.f32 s8, s8, s4
.Lgk34_26:
	vadd.f32 s12, s12, s8
.Lgk34_27:
	vmov r0, s12
.Lgk34_28:
.Lgk34_29:
.Lgk34_30:
	pop {pc}
	.size gkfn_lerp_clamp, .-gkfn_lerp_clamp
	.ltorg

	.global gkfn_seekl
	.type gkfn_seekl, %function
gkfn_seekl:
	push {r4, r5, r6, r7, lr}
.Lgk35_0:
.Lgk35_1:
	mov r4, r0
.Lgk35_2:
	mov r7, r1
.Lgk35_3:
	mov r5, r2
.Lgk35_4:
	mov r6, r7
.Lgk35_5:
	sub r6, r6, r4
.Lgk35_6:
.Lgk35_7:
	ldr r12, =__gk_symoff_abs
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk35_8:
	mov r0, r6
.Lgk35_9:
.Lgk35_10:
	add r12, r10, r3
	blx r12
.Lgk35_11:
.Lgk35_12:
	cmp r0, r5
	bge .Lgk35_16
.Lgk35_13:
	mov r0, r7
.Lgk35_14:
	b .Lgk35_28
.Lgk35_15:
	b .Lgk35_17
.Lgk35_16:
	mov r3, r11
.Lgk35_17:
	ldr r3, =0x0
.Lgk35_18:
	cmp r6, r3
	blt .Lgk35_23
.Lgk35_19:
.Lgk35_20:
	add r4, r4, r5
.Lgk35_21:
	mov r0, r4
.Lgk35_22:
	b .Lgk35_26
.Lgk35_23:
.Lgk35_24:
	sub r4, r4, r5
.Lgk35_25:
	mov r0, r4
.Lgk35_26:
.Lgk35_27:
.Lgk35_28:
.Lgk35_29:
	pop {r4, r5, r6, r7, pc}
	.size gkfn_seekl, .-gkfn_seekl
	.ltorg

	.global gkfn_rand_vu_init
	.type gkfn_rand_vu_init, %function
gkfn_rand_vu_init:
	push {lr}
.Lgk36_0:
.Lgk36_1:
.Lgk36_2:
	ldr r3, =0x3f800000
.Lgk36_3:
.Lgk36_4:
.Lgk36_5:
	ldr r2, =0x7fffff
.Lgk36_6:
.Lgk36_7:
	and r0, r0, r2
.Lgk36_8:
	orr r3, r3, r0
.Lgk36_9:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk36_10:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk36_11:
.Lgk36_12:
.Lgk36_13:
.Lgk36_14:
	pop {pc}
	.size gkfn_rand_vu_init, .-gkfn_rand_vu_init
	.ltorg

	.global gkfn_rand_vu
	.type gkfn_rand_vu, %function
gkfn_rand_vu:
	push {r4, lr}
.Lgk37_0:
.Lgk37_1:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk37_2:
.Lgk37_3:
	ldr r3, =0x1
.Lgk37_4:
	mov r2, r4
.Lgk37_5:
	lsr r2, r2, #4
.Lgk37_6:
.Lgk37_7:
	and r3, r3, r2
.Lgk37_8:
	ldr r2, =0x1
.Lgk37_9:
	mov r1, r4
.Lgk37_10:
	lsr r1, r1, #22
.Lgk37_11:
.Lgk37_12:
	and r2, r2, r1
.Lgk37_13:
.Lgk37_14:
.Lgk37_15:
.Lgk37_16:
	lsl r4, r4, #1
.Lgk37_17:
.Lgk37_18:
.Lgk37_19:
	eor r3, r3, r2
.Lgk37_20:
.Lgk37_21:
	eor r4, r4, r3
.Lgk37_22:
.Lgk37_23:
	ldr r12, =__gk_symoff_pc_rand
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk37_24:
.Lgk37_25:
	add r12, r10, r3
	blx r12
.Lgk37_26:
.Lgk37_27:
.Lgk37_28:
	eor r4, r4, r0
.Lgk37_29:
.Lgk37_30:
	ldr r3, =0x3f800000
.Lgk37_31:
.Lgk37_32:
	ldr r2, =0x7fffff
.Lgk37_33:
.Lgk37_34:
	and r4, r4, r2
.Lgk37_35:
	orr r3, r3, r4
.Lgk37_36:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk37_37:
.Lgk37_38:
.Lgk37_39:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk37_40:
.Lgk37_41:
	vmov s12, r3
.Lgk37_42:
.Lgk37_43:
	ldr r12, =gk_static_12
	vldr s8, [r12]
.Lgk37_44:
	vsub.f32 s12, s12, s8
.Lgk37_45:
	vmov r0, s12
.Lgk37_46:
.Lgk37_47:
.Lgk37_48:
	pop {r4, pc}
	.size gkfn_rand_vu, .-gkfn_rand_vu
	.ltorg

	.global gkfn_rand_vu_nostep
	.type gkfn_rand_vu_nostep, %function
gkfn_rand_vu_nostep:
	push {lr}
.Lgk38_0:
.Lgk38_1:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk38_2:
.Lgk38_3:
	vmov s12, r3
.Lgk38_4:
.Lgk38_5:
	ldr r12, =gk_static_13
	vldr s8, [r12]
.Lgk38_6:
	vsub.f32 s12, s12, s8
.Lgk38_7:
	vmov r0, s12
.Lgk38_8:
.Lgk38_9:
.Lgk38_10:
	pop {pc}
	.size gkfn_rand_vu_nostep, .-gkfn_rand_vu_nostep
	.ltorg

	.global gkfn_rand_vu_float_range
	.type gkfn_rand_vu_float_range, %function
gkfn_rand_vu_float_range:
	push {r4, r5, lr}
	vpush {d8, d9}
.Lgk39_0:
.Lgk39_1:
	mov r4, r0
.Lgk39_2:
	mov r5, r1
.Lgk39_3:
	vmov s16, r4
.Lgk39_4:
.Lgk39_5:
	ldr r12, =__gk_symoff_rand_vu
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk39_6:
.Lgk39_7:
	add r12, r10, r3
	blx r12
.Lgk39_8:
.Lgk39_9:
	vmov s12, r0
.Lgk39_10:
.Lgk39_11:
	vmov s8, r5
.Lgk39_12:
.Lgk39_13:
	vmov s4, r4
.Lgk39_14:
	vsub.f32 s8, s8, s4
.Lgk39_15:
	vmul.f32 s12, s12, s8
.Lgk39_16:
	vadd.f32 s16, s16, s12
.Lgk39_17:
	vmov r0, s16
.Lgk39_18:
.Lgk39_19:
.Lgk39_20:
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_rand_vu_float_range, .-gkfn_rand_vu_float_range
	.ltorg

	.global gkfn_rand_vu_percent_q
	.type gkfn_rand_vu_percent_q, %function
gkfn_rand_vu_percent_q:
	push {r4, lr}
.Lgk40_0:
.Lgk40_1:
	mov r4, r0
.Lgk40_2:
	ldr r12, =__gk_symoff_rand_vu
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk40_3:
.Lgk40_4:
	add r12, r10, r3
	blx r12
.Lgk40_5:
.Lgk40_6:
	vmov s12, r4
.Lgk40_7:
	vmov s8, r0
.Lgk40_8:
	mov r0, r11
.Lgk40_9:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk40_12
.Lgk40_10:
	add r0, r11, #8
.Lgk40_11:
.Lgk40_12:
.Lgk40_13:
.Lgk40_14:
	pop {r4, pc}
	.size gkfn_rand_vu_percent_q, .-gkfn_rand_vu_percent_q
	.ltorg

	.global gkfn_rand_vu_int_range
	.type gkfn_rand_vu_int_range, %function
gkfn_rand_vu_int_range:
	push {lr}
.Lgk41_0:
.Lgk41_1:
.Lgk41_2:
.Lgk41_3:
	cmp r0, r1
	bge .Lgk41_10
.Lgk41_4:
	mov r3, r1
.Lgk41_5:
	ldr r2, =0x1
.Lgk41_6:
	add r3, r3, r2
.Lgk41_7:
	mov r1, r3
.Lgk41_8:
.Lgk41_9:
	b .Lgk41_15
.Lgk41_10:
	mov r3, r0
.Lgk41_11:
	ldr r2, =0x1
.Lgk41_12:
	add r3, r3, r2
.Lgk41_13:
	mov r0, r3
.Lgk41_14:
.Lgk41_15:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk41_16:
	vmov s12, r0
	vcvt.f32.s32 s12, s12
.Lgk41_17:
	vmov s8, r1
	vcvt.f32.s32 s8, s8
.Lgk41_18:
	vmov r0, s12
.Lgk41_19:
	vmov r1, s8
.Lgk41_20:
.Lgk41_21:
	add r12, r10, r3
	blx r12
.Lgk41_22:
.Lgk41_23:
	vmov s12, r0
.Lgk41_24:
	ldr r3, =0x0
.Lgk41_25:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk41_26:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk41_33
.Lgk41_27:
	ldr r12, =gk_static_14
	vldr s8, [r12]
.Lgk41_28:
.Lgk41_29:
	vadd.f32 s8, s8, s12
.Lgk41_30:
	vmov.f32 s12, s8
.Lgk41_31:
	vmov r3, s8
.Lgk41_32:
	b .Lgk41_34
.Lgk41_33:
	mov r3, r11
.Lgk41_34:
	vcvt.s32.f32 s12, s12
	vmov r0, s12
.Lgk41_35:
.Lgk41_36:
.Lgk41_37:
	pop {pc}
	.size gkfn_rand_vu_int_range, .-gkfn_rand_vu_int_range
	.ltorg

	.global gkfn_rand_vu_int_count
	.type gkfn_rand_vu_int_count, %function
gkfn_rand_vu_int_count:
	push {r4, lr}
.Lgk42_0:
.Lgk42_1:
	mov r4, r0
.Lgk42_2:
	ldr r12, =__gk_symoff_rand_vu
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk42_3:
.Lgk42_4:
	add r12, r10, r3
	blx r12
.Lgk42_5:
.Lgk42_6:
	vmov s12, r0
.Lgk42_7:
.Lgk42_8:
	vmov s8, r4
	vcvt.f32.s32 s8, s8
.Lgk42_9:
	vmul.f32 s12, s12, s8
.Lgk42_10:
	vcvt.s32.f32 s12, s12
	vmov r0, s12
.Lgk42_11:
.Lgk42_12:
.Lgk42_13:
	pop {r4, pc}
	.size gkfn_rand_vu_int_count, .-gkfn_rand_vu_int_count
	.ltorg

	.global gkfn_vector_dot_vu
	.type gkfn_vector_dot_vu, %function
gkfn_vector_dot_vu:
	push {lr}
.Lgk43_0:
.Lgk43_1:
.Lgk43_2:
.Lgk43_3:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk43_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk43_5:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk43_6:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk43_7:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk43_8:
	vmov.f32 s12, s8
.Lgk43_9:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk43_10:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk43_11:
	vmov.f32 s12, s8
.Lgk43_12:
	vmov.f32 s12, s12
.Lgk43_13:
	vmov r0, s12
.Lgk43_14:
.Lgk43_15:
.Lgk43_16:
	pop {pc}
	.size gkfn_vector_dot_vu, .-gkfn_vector_dot_vu
	.ltorg

	.global gkfn_vector4_dot
	.type gkfn_vector4_dot, %function
gkfn_vector4_dot:
	push {lr}
.Lgk44_0:
.Lgk44_1:
.Lgk44_2:
.Lgk44_3:
	ldr r12, =gk_static_15
	vldr s12, [r12]
.Lgk44_4:
.Lgk44_5:
.Lgk44_6:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk44_7:
.Lgk44_8:
	add r12, r10, r1
	vldr s4, [r12]
.Lgk44_9:
	vmul.f32 s8, s8, s4
.Lgk44_10:
	vadd.f32 s12, s12, s8
.Lgk44_11:
.Lgk44_12:
.Lgk44_13:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk44_14:
.Lgk44_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s4, [r12]
.Lgk44_16:
	vmul.f32 s8, s8, s4
.Lgk44_17:
	vadd.f32 s12, s12, s8
.Lgk44_18:
.Lgk44_19:
.Lgk44_20:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk44_21:
.Lgk44_22:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk44_23:
	vmul.f32 s8, s8, s4
.Lgk44_24:
	vadd.f32 s12, s12, s8
.Lgk44_25:
.Lgk44_26:
.Lgk44_27:
	add r12, r10, r0
	add r12, r12, #12
	vldr s8, [r12]
.Lgk44_28:
.Lgk44_29:
	add r12, r10, r1
	add r12, r12, #12
	vldr s4, [r12]
.Lgk44_30:
	vmul.f32 s8, s8, s4
.Lgk44_31:
	vadd.f32 s12, s12, s8
.Lgk44_32:
.Lgk44_33:
.Lgk44_34:
	vmov r0, s12
.Lgk44_35:
.Lgk44_36:
.Lgk44_37:
	pop {pc}
	.size gkfn_vector4_dot, .-gkfn_vector4_dot
	.ltorg

	.global gkfn_vector4_dot_vu
	.type gkfn_vector4_dot_vu, %function
gkfn_vector4_dot_vu:
	push {lr}
	vpush {d8, d9}
.Lgk45_0:
.Lgk45_1:
.Lgk45_2:
.Lgk45_3:
	ldr r12, =0xc140
	add r12, r12, r10
	vldmia r12, {s16-s19}
.Lgk45_4:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk45_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk45_6:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk45_7:
	push {r0}
	vmov r0, s4
	vmov r12, s4
	eor r12, r12, r0
	vmov s4, r12
	pop {r0}
	push {r0}
	vmov r0, s5
	vmov r12, s5
	eor r12, r12, r0
	vmov s5, r12
	pop {r0}
	push {r0}
	vmov r0, s6
	vmov r12, s6
	eor r12, r12, r0
	vmov s6, r12
	pop {r0}
	push {r0}
	vmov r0, s7
	vmov r12, s7
	eor r12, r12, r0
	vmov s7, r12
	pop {r0}
.Lgk45_8:
	vmov.f32 s8, s19
	vmov.f32 s9, s19
	vmov.f32 s10, s19
	vmov.f32 s11, s19
.Lgk45_9:
	vadd.f32 s8, s16, s8
	vadd.f32 s9, s17, s9
	vadd.f32 s10, s18, s10
	vadd.f32 s11, s19, s11
.Lgk45_10:
	vmov.f32 s4, s8
.Lgk45_11:
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk45_12:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk45_13:
	vmov.f32 s0, s8
.Lgk45_14:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk45_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk45_16:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk45_17:
	vmov.f32 s0, s8
.Lgk45_18:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk45_19:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk45_20:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk45_21:
	vmov.f32 s0, s8
.Lgk45_22:
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk45_23:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk45_24:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk45_25:
	vmov.f32 s12, s8
.Lgk45_26:
	vmov.f32 s12, s12
.Lgk45_27:
	vmov r0, s12
.Lgk45_28:
.Lgk45_29:
.Lgk45_30:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector4_dot_vu, .-gkfn_vector4_dot_vu
	.ltorg

	.global gkfn_vector__bang
	.type gkfn_vector__bang, %function
gkfn_vector__bang:
	push {lr}
.Lgk46_0:
.Lgk46_1:
.Lgk46_2:
.Lgk46_3:
.Lgk46_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk46_5:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk46_6:
	ldr r12, =0xc150
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk46_7:
	vsub.f32 s8, s8, s4
	vsub.f32 s9, s9, s5
	vsub.f32 s10, s10, s6
	vsub.f32 s11, s11, s7
.Lgk46_8:
	vmov.f32 s11, s15
.Lgk46_9:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk46_10:
.Lgk46_11:
.Lgk46_12:
	pop {pc}
	.size gkfn_vector__bang, .-gkfn_vector__bang
	.ltorg

	.global gkfn_vector_zero_bang
	.type gkfn_vector_zero_bang, %function
gkfn_vector_zero_bang:
	push {lr}
.Lgk47_0:
.Lgk47_1:
.Lgk47_2:
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
.Lgk47_3:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk47_4:
.Lgk47_5:
.Lgk47_6:
	pop {pc}
	.size gkfn_vector_zero_bang, .-gkfn_vector_zero_bang
	.ltorg

	.global gkfn_vector_reset_bang
	.type gkfn_vector_reset_bang, %function
gkfn_vector_reset_bang:
	push {lr}
.Lgk48_0:
.Lgk48_1:
.Lgk48_2:
	mov r3, r0
.Lgk48_3:
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
.Lgk48_4:
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk48_5:
.Lgk48_6:
	ldr r12, =gk_static_16
	vldr s12, [r12]
.Lgk48_7:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk48_8:
.Lgk48_9:
.Lgk48_10:
	pop {pc}
	.size gkfn_vector_reset_bang, .-gkfn_vector_reset_bang
	.ltorg

	.global gkfn_vector_copy_bang
	.type gkfn_vector_copy_bang, %function
gkfn_vector_copy_bang:
	push {lr}
.Lgk49_0:
.Lgk49_1:
.Lgk49_2:
.Lgk49_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk49_4:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk49_5:
.Lgk49_6:
.Lgk49_7:
	pop {pc}
	.size gkfn_vector_copy_bang, .-gkfn_vector_copy_bang
	.ltorg

	.global gkfn_matrix_copy_bang
	.type gkfn_matrix_copy_bang, %function
gkfn_matrix_copy_bang:
	push {lr}
.Lgk50_0:
.Lgk50_1:
.Lgk50_2:
.Lgk50_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk50_4:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s8-s11}
.Lgk50_5:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk50_6:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s0-s3}
.Lgk50_7:
.Lgk50_8:
.Lgk50_9:
.Lgk50_10:
.Lgk50_11:
.Lgk50_12:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk50_13:
.Lgk50_14:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s8-s11}
.Lgk50_15:
.Lgk50_16:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk50_17:
.Lgk50_18:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk50_19:
.Lgk50_20:
.Lgk50_21:
.Lgk50_22:
	pop {pc}
	.size gkfn_matrix_copy_bang, .-gkfn_matrix_copy_bang
	.ltorg

	.global gkfn_vector_plusfloat_bang
	.type gkfn_vector_plusfloat_bang, %function
gkfn_vector_plusfloat_bang:
	push {lr}
	vpush {d8, d9}
.Lgk51_0:
.Lgk51_1:
.Lgk51_2:
.Lgk51_3:
.Lgk51_4:
	ldr r12, =0xc180
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk51_5:
	vmov s0, r2
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk51_6:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk51_7:
	vmov.f32 s16, s12
	vmov.f32 s17, s12
	vmov.f32 s18, s12
	vmov.f32 s19, s12
.Lgk51_8:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk51_9:
	vmov.f32 s7, s19
.Lgk51_10:
	vmov.f32 s12, s0
	vmov.f32 s13, s0
	vmov.f32 s14, s0
	vmov.f32 s15, s0
.Lgk51_11:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk51_12:
	vmov.f32 s4, s12
	vmov.f32 s5, s13
	vmov.f32 s6, s14
.Lgk51_13:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk51_14:
.Lgk51_15:
.Lgk51_16:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_plusfloat_bang, .-gkfn_vector_plusfloat_bang
	.ltorg

	.global gkfn_vector_star_bang
	.type gkfn_vector_star_bang, %function
gkfn_vector_star_bang:
	push {lr}
	vpush {d8, d9}
.Lgk52_0:
.Lgk52_1:
.Lgk52_2:
.Lgk52_3:
.Lgk52_4:
	ldr r12, =0xc190
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk52_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk52_6:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk52_7:
	vmov.f32 s16, s12
	vmov.f32 s17, s12
	vmov.f32 s18, s12
	vmov.f32 s19, s12
.Lgk52_8:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk52_9:
	vmov.f32 s3, s19
.Lgk52_10:
	vmul.f32 s12, s8, s4
	vmul.f32 s13, s9, s5
	vmul.f32 s14, s10, s6
	vmul.f32 s15, s11, s7
.Lgk52_11:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk52_12:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk52_13:
.Lgk52_14:
.Lgk52_15:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_star_bang, .-gkfn_vector_star_bang
	.ltorg

	.global gkfn_vector__star_bang
	.type gkfn_vector__star_bang, %function
gkfn_vector__star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk53_0:
.Lgk53_1:
.Lgk53_2:
.Lgk53_3:
.Lgk53_4:
.Lgk53_5:
	ldr r12, =0xc1a0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk53_6:
	vmov s20, r3
	mov r12, #0
	vmov s21, r12
	vmov s22, r12
	vmov s23, r12
.Lgk53_7:
	add r12, r10, r2
	vldmia r12, {s0-s3}
.Lgk53_8:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk53_9:
	vmov.f32 s24, s8
	vmov.f32 s25, s8
	vmov.f32 s26, s8
	vmov.f32 s27, s8
.Lgk53_10:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk53_11:
	vmov.f32 s19, s27
.Lgk53_12:
	vmov.f32 s8, s11
	vmov.f32 s9, s11
	vmov.f32 s10, s11
	vmov.f32 s11, s11
.Lgk53_13:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk53_14:
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
.Lgk53_15:
	vmov.f32 s8, s20
	vmov.f32 s9, s20
	vmov.f32 s10, s20
	vmov.f32 s11, s20
.Lgk53_16:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk53_17:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk53_18:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk53_19:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk53_20:
.Lgk53_21:
.Lgk53_22:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector__star_bang, .-gkfn_vector__star_bang
	.ltorg

	.global gkfn_vector_sl_bang
	.type gkfn_vector_sl_bang, %function
gkfn_vector_sl_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
.Lgk54_0:
.Lgk54_1:
.Lgk54_2:
.Lgk54_3:
.Lgk54_4:
	ldr r12, =0xc1b0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk54_5:
	add r12, r10, r2
	vldmia r12, {s0-s3}
.Lgk54_6:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk54_7:
	vmov.f32 s4, s1
	vmov.f32 s5, s1
	vmov.f32 s6, s1
	vmov.f32 s7, s1
.Lgk54_8:
	vdiv.f32 s12, s12, s4
	vdiv.f32 s13, s13, s5
	vdiv.f32 s14, s14, s6
	vdiv.f32 s15, s15, s7
.Lgk54_9:
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk54_10:
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk54_11:
	vmov.f32 s19, s7
.Lgk54_12:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk54_13:
	add r12, r10, r1
	vldr s20, [r12]
.Lgk54_14:
	add r12, r10, r2
	vldr s24, [r12]
.Lgk54_15:
	ldr r12, =gk_static_17
	vldr s28, [r12]
.Lgk54_16:
	vcmp.f32 s28, s24
	vmrs apsr_nzcv, fpscr
	beq .Lgk54_20
.Lgk54_17:
.Lgk54_18:
	vdiv.f32 s20, s20, s24
.Lgk54_19:
	b .Lgk54_29
.Lgk54_20:
	ldr r3, =0x7f7fffff
.Lgk54_21:
	ldr r2, =0x80000000
.Lgk54_22:
	vmov r1, s20
.Lgk54_23:
	and r1, r1, r2
.Lgk54_24:
	eor r3, r3, r1
.Lgk54_25:
	vmov r1, s24
.Lgk54_26:
	and r1, r1, r2
.Lgk54_27:
	eor r3, r3, r1
.Lgk54_28:
	vmov s20, r3
.Lgk54_29:
.Lgk54_30:
.Lgk54_31:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk54_32:
	vmov.f32 s17, s13
.Lgk54_33:
	nop
.Lgk54_34:
	nop
.Lgk54_35:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk54_36:
	vmov.f32 s0, s2
	vmov.f32 s1, s2
	vmov.f32 s2, s2
	vmov.f32 s3, s2
.Lgk54_37:
	vdiv.f32 s12, s12, s0
	vdiv.f32 s13, s13, s1
	vdiv.f32 s14, s14, s2
	vdiv.f32 s15, s15, s3
.Lgk54_38:
	vmov.f32 s0, s20
.Lgk54_39:
.Lgk54_40:
	vmov.f32 s0, s0
	vmov.f32 s1, s0
	vmov.f32 s2, s0
	vmov.f32 s3, s0
.Lgk54_41:
	vadd.f32 s0, s8, s0
	vadd.f32 s1, s9, s1
	vadd.f32 s2, s10, s2
	vadd.f32 s3, s11, s3
.Lgk54_42:
	vmov.f32 s16, s0
.Lgk54_43:
.Lgk54_44:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk54_45:
	vmov.f32 s18, s14
.Lgk54_46:
	nop
.Lgk54_47:
	nop
.Lgk54_48:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk54_49:
.Lgk54_50:
.Lgk54_51:
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_sl_bang, .-gkfn_vector_sl_bang
	.ltorg

	.global gkfn_vector_float_star_bang
	.type gkfn_vector_float_star_bang, %function
gkfn_vector_float_star_bang:
	push {lr}
.Lgk55_0:
.Lgk55_1:
.Lgk55_2:
.Lgk55_3:
.Lgk55_4:
	ldr r12, =0xc1c0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk55_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk55_6:
	vmov s4, r2
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk55_7:
	vmov.f32 s0, s12
	vmov.f32 s1, s12
	vmov.f32 s2, s12
	vmov.f32 s3, s12
.Lgk55_8:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk55_9:
	vmov.f32 s11, s3
.Lgk55_10:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk55_11:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk55_12:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk55_13:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk55_14:
.Lgk55_15:
.Lgk55_16:
	pop {pc}
	.size gkfn_vector_float_star_bang, .-gkfn_vector_float_star_bang
	.ltorg

	.global gkfn_vector_average_bang
	.type gkfn_vector_average_bang, %function
gkfn_vector_average_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk56_0:
.Lgk56_1:
.Lgk56_2:
.Lgk56_3:
.Lgk56_4:
	ldr r12, =0xc1d0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk56_5:
	ldr r3, =0x3f000000
.Lgk56_6:
.Lgk56_7:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk56_8:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk56_9:
	vmov s0, r3
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk56_10:
.Lgk56_11:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk56_12:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk56_13:
	vmov.f32 s19, s23
.Lgk56_14:
	vmov.f32 s12, s0
	vmov.f32 s13, s0
	vmov.f32 s14, s0
	vmov.f32 s15, s0
.Lgk56_15:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk56_16:
	vmov.f32 s8, s0
	vmov.f32 s9, s0
	vmov.f32 s10, s0
	vmov.f32 s11, s0
.Lgk56_17:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk56_18:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk56_19:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk56_20:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk56_21:
.Lgk56_22:
.Lgk56_23:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_average_bang, .-gkfn_vector_average_bang
	.ltorg

	.global gkfn_vector_plusfloat_star_bang
	.type gkfn_vector_plusfloat_star_bang, %function
gkfn_vector_plusfloat_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk57_0:
.Lgk57_1:
.Lgk57_2:
.Lgk57_3:
.Lgk57_4:
.Lgk57_5:
	ldr r12, =0xc1e0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk57_6:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk57_7:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk57_8:
	vmov s0, r3
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk57_9:
	vmov.f32 s20, s8
	vmov.f32 s21, s8
	vmov.f32 s22, s8
	vmov.f32 s23, s8
.Lgk57_10:
	vadd.f32 s20, s8, s20
	vadd.f32 s21, s9, s21
	vadd.f32 s22, s10, s22
	vadd.f32 s23, s11, s23
.Lgk57_11:
	vmov.f32 s19, s23
.Lgk57_12:
	vmov.f32 s0, s0
	vmov.f32 s1, s0
	vmov.f32 s2, s0
	vmov.f32 s3, s0
.Lgk57_13:
	vmul.f32 s12, s12, s0
	vmul.f32 s13, s13, s1
	vmul.f32 s14, s14, s2
	vmul.f32 s15, s15, s3
.Lgk57_14:
	vmov.f32 s8, s11
	vmov.f32 s9, s11
	vmov.f32 s10, s11
	vmov.f32 s11, s11
.Lgk57_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk57_16:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk57_17:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk57_18:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk57_19:
.Lgk57_20:
.Lgk57_21:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_plusfloat_star_bang, .-gkfn_vector_plusfloat_star_bang
	.ltorg

	.global gkfn_vector__float_star_bang
	.type gkfn_vector__float_star_bang, %function
gkfn_vector__float_star_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk58_0:
.Lgk58_1:
.Lgk58_2:
.Lgk58_3:
.Lgk58_4:
.Lgk58_5:
	ldr r12, =0xc1f0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk58_6:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk58_7:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk58_8:
	vmov s0, r3
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk58_9:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk58_10:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk58_11:
	vmov.f32 s19, s23
.Lgk58_12:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk58_13:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk58_14:
	vmov.f32 s8, s0
	vmov.f32 s9, s0
	vmov.f32 s10, s0
	vmov.f32 s11, s0
.Lgk58_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk58_16:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk58_17:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk58_18:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk58_19:
.Lgk58_20:
.Lgk58_21:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector__float_star_bang, .-gkfn_vector__float_star_bang
	.ltorg

	.global gkfn_vector_float_sl_bang
	.type gkfn_vector_float_sl_bang, %function
gkfn_vector_float_sl_bang:
	push {lr}
	vpush {d8, d9}
.Lgk59_0:
.Lgk59_1:
.Lgk59_2:
.Lgk59_3:
.Lgk59_4:
	ldr r12, =0xc200
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk59_5:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk59_6:
	vmov.f32 s4, s11
	vmov.f32 s5, s11
	vmov.f32 s6, s11
	vmov.f32 s7, s11
.Lgk59_7:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk59_8:
	vdiv.f32 s12, s4, s12
	vdiv.f32 s13, s5, s13
	vdiv.f32 s14, s6, s14
	vdiv.f32 s15, s7, s15
.Lgk59_9:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk59_10:
	vmov.f32 s16, s8
	vmov.f32 s17, s8
	vmov.f32 s18, s8
	vmov.f32 s19, s8
.Lgk59_11:
	vadd.f32 s16, s8, s16
	vadd.f32 s17, s9, s17
	vadd.f32 s18, s10, s18
	vadd.f32 s19, s11, s19
.Lgk59_12:
	vmov.f32 s3, s19
.Lgk59_13:
.Lgk59_14:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk59_15:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk59_16:
	nop
.Lgk59_17:
	nop
.Lgk59_18:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk59_19:
.Lgk59_20:
.Lgk59_21:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_float_sl_bang, .-gkfn_vector_float_sl_bang
	.ltorg

	.global gkfn_vector_negate_bang
	.type gkfn_vector_negate_bang, %function
gkfn_vector_negate_bang:
	push {lr}
.Lgk60_0:
.Lgk60_1:
.Lgk60_2:
.Lgk60_3:
	ldr r12, =0xc210
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk60_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk60_5:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk60_6:
	vmov.f32 s4, s8
	vmov.f32 s5, s9
	vmov.f32 s6, s10
.Lgk60_7:
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk60_8:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk60_9:
	vmov.f32 s7, s11
.Lgk60_10:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk60_11:
.Lgk60_12:
.Lgk60_13:
	pop {pc}
	.size gkfn_vector_negate_bang, .-gkfn_vector_negate_bang
	.ltorg

	.global gkfn_vector_negate_in_place_bang
	.type gkfn_vector_negate_in_place_bang, %function
gkfn_vector_negate_in_place_bang:
	push {lr}
.Lgk61_0:
.Lgk61_1:
.Lgk61_2:
	ldr r12, =0xc220
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk61_3:
	add r12, r10, r0
	vldmia r12, {s8-s11}
.Lgk61_4:
	vsub.f32 s12, s12, s8
	vsub.f32 s13, s13, s9
	vsub.f32 s14, s14, s10
	vsub.f32 s15, s15, s11
.Lgk61_5:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk61_6:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk61_7:
.Lgk61_8:
.Lgk61_9:
	pop {pc}
	.size gkfn_vector_negate_in_place_bang, .-gkfn_vector_negate_in_place_bang
	.ltorg

	.global gkfn_vector_delta
	.type gkfn_vector_delta, %function
gkfn_vector_delta:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk62_0:
.Lgk62_1:
.Lgk62_2:
.Lgk62_3:
	ldr r12, =0xc230
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk62_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk62_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk62_6:
	vsub.f32 s4, s0, s4
	vsub.f32 s5, s1, s5
	vsub.f32 s6, s2, s6
	vsub.f32 s7, s3, s7
.Lgk62_7:
	push {r0}
	vmov r0, s20
	vmov r12, s20
	eor r12, r12, r0
	vmov s20, r12
	pop {r0}
	push {r0}
	vmov r0, s21
	vmov r12, s21
	eor r12, r12, r0
	vmov s21, r12
	pop {r0}
	push {r0}
	vmov r0, s22
	vmov r12, s22
	eor r12, r12, r0
	vmov s22, r12
	pop {r0}
	push {r0}
	vmov r0, s23
	vmov r12, s23
	eor r12, r12, r0
	vmov s23, r12
	pop {r0}
.Lgk62_8:
	vsub.f32 s20, s20, s4
	vsub.f32 s21, s21, s5
	vsub.f32 s22, s22, s6
	vsub.f32 s23, s23, s7
.Lgk62_9:
	vcmp.f32 s4, s20
	vmrs apsr_nzcv, fpscr
	vmovle.f32 s4, s20
	vcmp.f32 s5, s21
	vmrs apsr_nzcv, fpscr
	vmovle.f32 s5, s21
	vcmp.f32 s6, s22
	vmrs apsr_nzcv, fpscr
	vmovle.f32 s6, s22
	vcmp.f32 s7, s23
	vmrs apsr_nzcv, fpscr
	vmovle.f32 s7, s23
.Lgk62_10:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk62_11:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk62_12:
	vmov.f32 s15, s3
.Lgk62_13:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk62_14:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk62_15:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk62_16:
	vmov.f32 s15, s3
.Lgk62_17:
	vmov.f32 s4, s6
	vmov.f32 s5, s6
	vmov.f32 s6, s6
	vmov.f32 s7, s6
.Lgk62_18:
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk62_19:
	vadd.f32 s4, s12, s4
	vadd.f32 s5, s13, s5
	vadd.f32 s6, s14, s6
	vadd.f32 s7, s15, s7
.Lgk62_20:
	vmov.f32 s19, s7
.Lgk62_21:
	vmov.f32 s12, s19
	vmov.f32 s13, s19
	vmov.f32 s14, s19
	vmov.f32 s15, s19
.Lgk62_22:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk62_23:
	vmov.f32 s16, s12
.Lgk62_24:
	vmov.f32 s12, s16
.Lgk62_25:
	vmov r0, s12
.Lgk62_26:
.Lgk62_27:
.Lgk62_28:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_delta, .-gkfn_vector_delta
	.ltorg

	.global gkfn_vector_seek_bang
	.type gkfn_vector_seek_bang, %function
gkfn_vector_seek_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk63_0:
.Lgk63_1:
.Lgk63_2:
.Lgk63_3:
.Lgk63_4:
	ldr r12, =0xc240
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk63_5:
	vmov s16, r2
	mov r12, #0
	vmov s17, r12
	vmov s18, r12
	vmov s19, r12
.Lgk63_6:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk63_7:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk63_8:
	vmov.f32 s24, s12
	vmov.f32 s25, s12
	vmov.f32 s26, s12
	vmov.f32 s27, s12
.Lgk63_9:
	vadd.f32 s24, s12, s24
	vadd.f32 s25, s13, s25
	vadd.f32 s26, s14, s26
	vadd.f32 s27, s15, s27
.Lgk63_10:
	vmov.f32 s11, s27
.Lgk63_11:
	vmov.f32 s24, s16
	vmov.f32 s25, s16
	vmov.f32 s26, s16
	vmov.f32 s27, s16
.Lgk63_12:
	vsub.f32 s24, s12, s24
	vsub.f32 s25, s13, s25
	vsub.f32 s26, s14, s26
	vsub.f32 s27, s15, s27
.Lgk63_13:
	vmov.f32 s20, s24
.Lgk63_14:
	vsub.f32 s12, s8, s4
	vsub.f32 s13, s9, s5
	vsub.f32 s14, s10, s6
	vsub.f32 s15, s11, s7
.Lgk63_15:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk63_16:
	vmov.f32 s12, s16
	vmov.f32 s13, s16
	vmov.f32 s14, s16
	vmov.f32 s15, s16
.Lgk63_17:
	vcmp.f32 s0, s12
	vmrs apsr_nzcv, fpscr
	vmovmi.f32 s12, s0
	vcmp.f32 s1, s13
	vmrs apsr_nzcv, fpscr
	vmovmi.f32 s13, s1
	vcmp.f32 s2, s14
	vmrs apsr_nzcv, fpscr
	vmovmi.f32 s14, s2
	vcmp.f32 s3, s15
	vmrs apsr_nzcv, fpscr
	vmovmi.f32 s15, s3
.Lgk63_18:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk63_19:
	vmov.f32 s12, s20
	vmov.f32 s13, s20
	vmov.f32 s14, s20
	vmov.f32 s15, s20
.Lgk63_20:
	vcmp.f32 s0, s12
	vmrs apsr_nzcv, fpscr
	vmovgt.f32 s12, s0
	vcmp.f32 s1, s13
	vmrs apsr_nzcv, fpscr
	vmovgt.f32 s13, s1
	vcmp.f32 s2, s14
	vmrs apsr_nzcv, fpscr
	vmovgt.f32 s14, s2
	vcmp.f32 s3, s15
	vmrs apsr_nzcv, fpscr
	vmovgt.f32 s15, s3
.Lgk63_21:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk63_22:
	vadd.f32 s12, s4, s0
	vadd.f32 s13, s5, s1
	vadd.f32 s14, s6, s2
	vadd.f32 s15, s7, s3
.Lgk63_23:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk63_24:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk63_25:
.Lgk63_26:
.Lgk63_27:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_seek_bang, .-gkfn_vector_seek_bang
	.ltorg

	.global gkfn_vector_seek_2d_xz_smooth_bang
	.type gkfn_vector_seek_2d_xz_smooth_bang, %function
gkfn_vector_seek_2d_xz_smooth_bang:
	push {r8, lr}
	vpush {d8, d9}
.Lgk64_0:
.Lgk64_1:
.Lgk64_2:
.Lgk64_3:
.Lgk64_4:
.Lgk64_5:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk64_6:
.Lgk64_7:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk64_8:
	vsub.f32 s12, s12, s8
.Lgk64_9:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk64_10:
.Lgk64_11:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk64_12:
	vsub.f32 s8, s8, s4
.Lgk64_13:
.Lgk64_14:
.Lgk64_15:
	ldr r12, =gk_static_18
	vldr s4, [r12]
.Lgk64_16:
	mov r1, r11
.Lgk64_17:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk64_20
.Lgk64_18:
	add r1, r11, #8
.Lgk64_19:
.Lgk64_20:
.Lgk64_21:
	mov r8, r11
.Lgk64_22:
	cmp r1, r8
	bne .Lgk64_29
.Lgk64_23:
	ldr r12, =gk_static_19
	vldr s4, [r12]
.Lgk64_24:
	mov r1, r11
.Lgk64_25:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk64_28
.Lgk64_26:
	add r1, r11, #8
.Lgk64_27:
.Lgk64_28:
.Lgk64_29:
	mov r8, r11
.Lgk64_30:
	cmp r1, r8
	beq .Lgk64_115
.Lgk64_31:
.Lgk64_32:
	vmov s4, r3
.Lgk64_33:
	vmul.f32 s12, s12, s4
.Lgk64_34:
.Lgk64_35:
.Lgk64_36:
	vmov s4, r3
.Lgk64_37:
	vmul.f32 s8, s8, s4
.Lgk64_38:
.Lgk64_39:
	vmov.f32 s4, s12
.Lgk64_40:
	vmul.f32 s4, s4, s12
.Lgk64_41:
.Lgk64_42:
	vmov.f32 s0, s8
.Lgk64_43:
	vmul.f32 s0, s0, s8
.Lgk64_44:
	vadd.f32 s4, s4, s0
.Lgk64_45:
	ldr r3, =0x0
.Lgk64_46:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk64_47:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk64_58
.Lgk64_48:
	vmov.f32 s4, s12
.Lgk64_49:
	vmul.f32 s4, s4, s12
.Lgk64_50:
.Lgk64_51:
	vmov.f32 s0, s8
.Lgk64_52:
	vmul.f32 s0, s0, s8
.Lgk64_53:
	vadd.f32 s4, s4, s0
.Lgk64_54:
	ldr r12, =gk_static_20
	vldr s0, [r12]
.Lgk64_55:
	vsub.f32 s0, s0, s4
.Lgk64_56:
	vmov r3, s0
.Lgk64_57:
	b .Lgk64_65
.Lgk64_58:
	vmov.f32 s4, s12
.Lgk64_59:
	vmul.f32 s4, s4, s12
.Lgk64_60:
.Lgk64_61:
	vmov.f32 s0, s8
.Lgk64_62:
	vmul.f32 s0, s0, s8
.Lgk64_63:
	vadd.f32 s4, s4, s0
.Lgk64_64:
	vmov r3, s4
.Lgk64_65:
	vmov s4, r3
.Lgk64_66:
	vsqrt.f32 s4, s4
.Lgk64_67:
.Lgk64_68:
	vmov s0, r2
.Lgk64_69:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk64_80
.Lgk64_70:
	add r12, r10, r0
	vldr s4, [r12]
.Lgk64_71:
.Lgk64_72:
	vadd.f32 s4, s4, s12
.Lgk64_73:
	add r12, r10, r0
	vstr s4, [r12]
.Lgk64_74:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk64_75:
.Lgk64_76:
	vadd.f32 s12, s12, s8
.Lgk64_77:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk64_78:
	vmov r3, s12
.Lgk64_79:
	b .Lgk64_110
.Lgk64_80:
	vmov s0, r2
.Lgk64_81:
	ldr r12, =gk_static_21
	vldr s16, [r12]
.Lgk64_82:
	vcmp.f32 s16, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk64_86
.Lgk64_83:
.Lgk64_84:
	vdiv.f32 s0, s0, s4
.Lgk64_85:
	b .Lgk64_95
.Lgk64_86:
	ldr r3, =0x7f7fffff
.Lgk64_87:
	ldr r2, =0x80000000
.Lgk64_88:
	vmov r1, s0
.Lgk64_89:
	and r1, r1, r2
.Lgk64_90:
	eor r3, r3, r1
.Lgk64_91:
	vmov r1, s4
.Lgk64_92:
	and r1, r1, r2
.Lgk64_93:
	eor r3, r3, r1
.Lgk64_94:
	vmov s0, r3
.Lgk64_95:
.Lgk64_96:
	add r12, r10, r0
	vldr s4, [r12]
.Lgk64_97:
.Lgk64_98:
	vmov.f32 s16, s0
.Lgk64_99:
	vmul.f32 s16, s16, s12
.Lgk64_100:
	vadd.f32 s4, s4, s16
.Lgk64_101:
	add r12, r10, r0
	vstr s4, [r12]
.Lgk64_102:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk64_103:
.Lgk64_104:
.Lgk64_105:
	vmul.f32 s0, s0, s8
.Lgk64_106:
	vadd.f32 s12, s12, s0
.Lgk64_107:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk64_108:
.Lgk64_109:
	vmov r3, s12
.Lgk64_110:
.Lgk64_111:
.Lgk64_112:
.Lgk64_113:
.Lgk64_114:
	b .Lgk64_116
.Lgk64_115:
	mov r3, r11
.Lgk64_116:
.Lgk64_117:
.Lgk64_118:
.Lgk64_119:
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_seek_2d_xz_smooth_bang, .-gkfn_vector_seek_2d_xz_smooth_bang
	.ltorg

	.global gkfn_vector_seek_2d_yz_smooth_bang
	.type gkfn_vector_seek_2d_yz_smooth_bang, %function
gkfn_vector_seek_2d_yz_smooth_bang:
	push {r8, lr}
	vpush {d8, d9}
.Lgk65_0:
.Lgk65_1:
.Lgk65_2:
.Lgk65_3:
.Lgk65_4:
.Lgk65_5:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk65_6:
.Lgk65_7:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk65_8:
	vsub.f32 s12, s12, s8
.Lgk65_9:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk65_10:
.Lgk65_11:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk65_12:
	vsub.f32 s8, s8, s4
.Lgk65_13:
.Lgk65_14:
.Lgk65_15:
	ldr r12, =gk_static_22
	vldr s4, [r12]
.Lgk65_16:
	mov r1, r11
.Lgk65_17:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk65_20
.Lgk65_18:
	add r1, r11, #8
.Lgk65_19:
.Lgk65_20:
.Lgk65_21:
	mov r8, r11
.Lgk65_22:
	cmp r1, r8
	bne .Lgk65_29
.Lgk65_23:
	ldr r12, =gk_static_23
	vldr s4, [r12]
.Lgk65_24:
	mov r1, r11
.Lgk65_25:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk65_28
.Lgk65_26:
	add r1, r11, #8
.Lgk65_27:
.Lgk65_28:
.Lgk65_29:
	mov r8, r11
.Lgk65_30:
	cmp r1, r8
	beq .Lgk65_119
.Lgk65_31:
.Lgk65_32:
	vmov s4, r3
.Lgk65_33:
	vmul.f32 s12, s12, s4
.Lgk65_34:
.Lgk65_35:
.Lgk65_36:
	vmov s4, r3
.Lgk65_37:
	vmul.f32 s8, s8, s4
.Lgk65_38:
.Lgk65_39:
	vmov.f32 s4, s12
.Lgk65_40:
	vmul.f32 s4, s4, s12
.Lgk65_41:
.Lgk65_42:
	vmov.f32 s0, s8
.Lgk65_43:
	vmul.f32 s0, s0, s8
.Lgk65_44:
	vadd.f32 s4, s4, s0
.Lgk65_45:
	ldr r3, =0x0
.Lgk65_46:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk65_47:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk65_58
.Lgk65_48:
	vmov.f32 s4, s12
.Lgk65_49:
	vmul.f32 s4, s4, s12
.Lgk65_50:
.Lgk65_51:
	vmov.f32 s0, s8
.Lgk65_52:
	vmul.f32 s0, s0, s8
.Lgk65_53:
	vadd.f32 s4, s4, s0
.Lgk65_54:
	ldr r12, =gk_static_24
	vldr s0, [r12]
.Lgk65_55:
	vsub.f32 s0, s0, s4
.Lgk65_56:
	vmov r3, s0
.Lgk65_57:
	b .Lgk65_65
.Lgk65_58:
	vmov.f32 s4, s12
.Lgk65_59:
	vmul.f32 s4, s4, s12
.Lgk65_60:
.Lgk65_61:
	vmov.f32 s0, s8
.Lgk65_62:
	vmul.f32 s0, s0, s8
.Lgk65_63:
	vadd.f32 s4, s4, s0
.Lgk65_64:
	vmov r3, s4
.Lgk65_65:
	vmov s4, r3
.Lgk65_66:
	vsqrt.f32 s4, s4
.Lgk65_67:
.Lgk65_68:
	vmov s0, r2
.Lgk65_69:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk65_82
.Lgk65_70:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk65_71:
.Lgk65_72:
	vadd.f32 s4, s4, s12
.Lgk65_73:
	add r12, r10, r0
	add r12, r12, #4
	vstr s4, [r12]
.Lgk65_74:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk65_75:
.Lgk65_76:
	vadd.f32 s12, s12, s8
.Lgk65_77:
.Lgk65_78:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk65_79:
.Lgk65_80:
	vmov r3, s12
.Lgk65_81:
	b .Lgk65_114
.Lgk65_82:
	vmov s0, r2
.Lgk65_83:
	ldr r12, =gk_static_25
	vldr s16, [r12]
.Lgk65_84:
	vcmp.f32 s16, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk65_88
.Lgk65_85:
.Lgk65_86:
	vdiv.f32 s0, s0, s4
.Lgk65_87:
	b .Lgk65_97
.Lgk65_88:
	ldr r3, =0x7f7fffff
.Lgk65_89:
	ldr r2, =0x80000000
.Lgk65_90:
	vmov r1, s0
.Lgk65_91:
	and r1, r1, r2
.Lgk65_92:
	eor r3, r3, r1
.Lgk65_93:
	vmov r1, s4
.Lgk65_94:
	and r1, r1, r2
.Lgk65_95:
	eor r3, r3, r1
.Lgk65_96:
	vmov s0, r3
.Lgk65_97:
.Lgk65_98:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk65_99:
.Lgk65_100:
	vmov.f32 s16, s0
.Lgk65_101:
	vmul.f32 s16, s16, s12
.Lgk65_102:
	vadd.f32 s4, s4, s16
.Lgk65_103:
	add r12, r10, r0
	add r12, r12, #4
	vstr s4, [r12]
.Lgk65_104:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk65_105:
.Lgk65_106:
.Lgk65_107:
	vmul.f32 s0, s0, s8
.Lgk65_108:
	vadd.f32 s12, s12, s0
.Lgk65_109:
.Lgk65_110:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk65_111:
.Lgk65_112:
.Lgk65_113:
	vmov r3, s12
.Lgk65_114:
.Lgk65_115:
.Lgk65_116:
.Lgk65_117:
.Lgk65_118:
	b .Lgk65_120
.Lgk65_119:
	mov r3, r11
.Lgk65_120:
.Lgk65_121:
.Lgk65_122:
.Lgk65_123:
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_seek_2d_yz_smooth_bang, .-gkfn_vector_seek_2d_yz_smooth_bang
	.ltorg

	.global gkfn_vector_seek_3d_smooth_bang
	.type gkfn_vector_seek_3d_smooth_bang, %function
gkfn_vector_seek_3d_smooth_bang:
	push {r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk66_0:
.Lgk66_1:
.Lgk66_2:
.Lgk66_3:
.Lgk66_4:
.Lgk66_5:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk66_6:
.Lgk66_7:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk66_8:
	vsub.f32 s12, s12, s8
.Lgk66_9:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk66_10:
.Lgk66_11:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk66_12:
	vsub.f32 s8, s8, s4
.Lgk66_13:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk66_14:
.Lgk66_15:
	add r12, r10, r0
	add r12, r12, #8
	vldr s0, [r12]
.Lgk66_16:
	vsub.f32 s4, s4, s0
.Lgk66_17:
.Lgk66_18:
.Lgk66_19:
.Lgk66_20:
	ldr r12, =gk_static_26
	vldr s0, [r12]
.Lgk66_21:
	mov r1, r11
.Lgk66_22:
	vcmp.f32 s12, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk66_25
.Lgk66_23:
	add r1, r11, #8
.Lgk66_24:
.Lgk66_25:
.Lgk66_26:
	mov r8, r11
.Lgk66_27:
	cmp r1, r8
	bne .Lgk66_42
.Lgk66_28:
	ldr r12, =gk_static_27
	vldr s0, [r12]
.Lgk66_29:
	mov r1, r11
.Lgk66_30:
	vcmp.f32 s8, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk66_33
.Lgk66_31:
	add r1, r11, #8
.Lgk66_32:
.Lgk66_33:
.Lgk66_34:
	mov r8, r11
.Lgk66_35:
	cmp r1, r8
	bne .Lgk66_42
.Lgk66_36:
	ldr r12, =gk_static_28
	vldr s0, [r12]
.Lgk66_37:
	mov r1, r11
.Lgk66_38:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk66_41
.Lgk66_39:
	add r1, r11, #8
.Lgk66_40:
.Lgk66_41:
.Lgk66_42:
	mov r8, r11
.Lgk66_43:
	cmp r1, r8
	beq .Lgk66_159
.Lgk66_44:
.Lgk66_45:
	vmov s0, r3
.Lgk66_46:
	vmul.f32 s12, s12, s0
.Lgk66_47:
.Lgk66_48:
.Lgk66_49:
	vmov s0, r3
.Lgk66_50:
	vmul.f32 s8, s8, s0
.Lgk66_51:
.Lgk66_52:
.Lgk66_53:
	vmov s0, r3
.Lgk66_54:
	vmul.f32 s4, s4, s0
.Lgk66_55:
.Lgk66_56:
	vmov.f32 s0, s12
.Lgk66_57:
	vmul.f32 s0, s0, s12
.Lgk66_58:
.Lgk66_59:
	vmov.f32 s16, s8
.Lgk66_60:
	vmul.f32 s16, s16, s8
.Lgk66_61:
	vadd.f32 s0, s0, s16
.Lgk66_62:
.Lgk66_63:
	vmov.f32 s16, s4
.Lgk66_64:
	vmul.f32 s16, s16, s4
.Lgk66_65:
	vadd.f32 s0, s0, s16
.Lgk66_66:
	ldr r3, =0x0
.Lgk66_67:
	vmov s16, r3
	vcvt.f32.s32 s16, s16
.Lgk66_68:
	vcmp.f32 s0, s16
	vmrs apsr_nzcv, fpscr
	bge .Lgk66_83
.Lgk66_69:
	vmov.f32 s0, s12
.Lgk66_70:
	vmul.f32 s0, s0, s12
.Lgk66_71:
.Lgk66_72:
	vmov.f32 s16, s8
.Lgk66_73:
	vmul.f32 s16, s16, s8
.Lgk66_74:
	vadd.f32 s0, s0, s16
.Lgk66_75:
.Lgk66_76:
	vmov.f32 s16, s4
.Lgk66_77:
	vmul.f32 s16, s16, s4
.Lgk66_78:
	vadd.f32 s0, s0, s16
.Lgk66_79:
	ldr r12, =gk_static_29
	vldr s16, [r12]
.Lgk66_80:
	vsub.f32 s16, s16, s0
.Lgk66_81:
	vmov r3, s16
.Lgk66_82:
	b .Lgk66_94
.Lgk66_83:
	vmov.f32 s0, s12
.Lgk66_84:
	vmul.f32 s0, s0, s12
.Lgk66_85:
.Lgk66_86:
	vmov.f32 s16, s8
.Lgk66_87:
	vmul.f32 s16, s16, s8
.Lgk66_88:
	vadd.f32 s0, s0, s16
.Lgk66_89:
.Lgk66_90:
	vmov.f32 s16, s4
.Lgk66_91:
	vmul.f32 s16, s16, s4
.Lgk66_92:
	vadd.f32 s0, s0, s16
.Lgk66_93:
	vmov r3, s0
.Lgk66_94:
	vmov s0, r3
.Lgk66_95:
	vsqrt.f32 s0, s0
.Lgk66_96:
.Lgk66_97:
	vmov s16, r2
.Lgk66_98:
	vcmp.f32 s16, s0
	vmrs apsr_nzcv, fpscr
	blt .Lgk66_115
.Lgk66_99:
	add r12, r10, r0
	vldr s0, [r12]
.Lgk66_100:
.Lgk66_101:
	vadd.f32 s0, s0, s12
.Lgk66_102:
	add r12, r10, r0
	vstr s0, [r12]
.Lgk66_103:
	add r12, r10, r0
	add r12, r12, #4
	vldr s12, [r12]
.Lgk66_104:
.Lgk66_105:
	vadd.f32 s12, s12, s8
.Lgk66_106:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk66_107:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk66_108:
.Lgk66_109:
	vadd.f32 s12, s12, s4
.Lgk66_110:
.Lgk66_111:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk66_112:
.Lgk66_113:
	vmov r3, s12
.Lgk66_114:
	b .Lgk66_153
.Lgk66_115:
	vmov s16, r2
.Lgk66_116:
	ldr r12, =gk_static_30
	vldr s20, [r12]
.Lgk66_117:
	vcmp.f32 s20, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk66_121
.Lgk66_118:
.Lgk66_119:
	vdiv.f32 s16, s16, s0
.Lgk66_120:
	b .Lgk66_130
.Lgk66_121:
	ldr r3, =0x7f7fffff
.Lgk66_122:
	ldr r2, =0x80000000
.Lgk66_123:
	vmov r1, s16
.Lgk66_124:
	and r1, r1, r2
.Lgk66_125:
	eor r3, r3, r1
.Lgk66_126:
	vmov r1, s0
.Lgk66_127:
	and r1, r1, r2
.Lgk66_128:
	eor r3, r3, r1
.Lgk66_129:
	vmov s16, r3
.Lgk66_130:
.Lgk66_131:
	add r12, r10, r0
	vldr s0, [r12]
.Lgk66_132:
.Lgk66_133:
	vmov.f32 s20, s16
.Lgk66_134:
	vmul.f32 s20, s20, s12
.Lgk66_135:
	vadd.f32 s0, s0, s20
.Lgk66_136:
	add r12, r10, r0
	vstr s0, [r12]
.Lgk66_137:
	add r12, r10, r0
	add r12, r12, #4
	vldr s12, [r12]
.Lgk66_138:
.Lgk66_139:
	vmov.f32 s0, s16
.Lgk66_140:
	vmul.f32 s0, s0, s8
.Lgk66_141:
	vadd.f32 s12, s12, s0
.Lgk66_142:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk66_143:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk66_144:
.Lgk66_145:
.Lgk66_146:
	vmul.f32 s16, s16, s4
.Lgk66_147:
	vadd.f32 s12, s12, s16
.Lgk66_148:
.Lgk66_149:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk66_150:
.Lgk66_151:
.Lgk66_152:
	vmov r3, s12
.Lgk66_153:
.Lgk66_154:
.Lgk66_155:
.Lgk66_156:
.Lgk66_157:
.Lgk66_158:
	b .Lgk66_160
.Lgk66_159:
	mov r3, r11
.Lgk66_160:
.Lgk66_161:
.Lgk66_162:
.Lgk66_163:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_seek_3d_smooth_bang, .-gkfn_vector_seek_3d_smooth_bang
	.ltorg

	.global gkfn_seek_with_smooth
	.type gkfn_seek_with_smooth, %function
gkfn_seek_with_smooth:
	push {r4, r8, lr}
.Lgk67_0:
.Lgk67_1:
.Lgk67_2:
.Lgk67_3:
.Lgk67_4:
.Lgk67_5:
.Lgk67_6:
	vmov s12, r1
.Lgk67_7:
.Lgk67_8:
	vmov s8, r0
.Lgk67_9:
	vsub.f32 s12, s12, s8
.Lgk67_10:
.Lgk67_11:
	ldr r8, =0x0
.Lgk67_12:
	vmov s8, r8
	vcvt.f32.s32 s8, s8
.Lgk67_13:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk67_18
.Lgk67_14:
	ldr r12, =gk_static_31
	vldr s8, [r12]
.Lgk67_15:
	vsub.f32 s8, s8, s12
.Lgk67_16:
	vmov r8, s8
.Lgk67_17:
	b .Lgk67_19
.Lgk67_18:
	vmov r8, s12
.Lgk67_19:
	vmov s8, r4
.Lgk67_20:
	vmov s4, r8
.Lgk67_21:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk67_24
.Lgk67_22:
.Lgk67_23:
	b .Lgk67_48
.Lgk67_24:
.Lgk67_25:
	vmov s8, r3
.Lgk67_26:
	vmul.f32 s12, s12, s8
.Lgk67_27:
.Lgk67_28:
	ldr r12, =gk_static_32
	vldr s8, [r12]
.Lgk67_29:
	vmov s4, r2
.Lgk67_30:
	vsub.f32 s8, s8, s4
.Lgk67_31:
.Lgk67_32:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk67_36
.Lgk67_33:
	vmov.f32 s12, s8
.Lgk67_34:
	vmov r3, s8
.Lgk67_35:
	b .Lgk67_42
.Lgk67_36:
	vmov s8, r2
.Lgk67_37:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk67_41
.Lgk67_38:
	vmov s12, r2
.Lgk67_39:
	mov r3, r2
.Lgk67_40:
	b .Lgk67_42
.Lgk67_41:
	mov r3, r11
.Lgk67_42:
.Lgk67_43:
.Lgk67_44:
	vmov s8, r0
.Lgk67_45:
	vadd.f32 s12, s12, s8
.Lgk67_46:
.Lgk67_47:
	vmov r1, s12
.Lgk67_48:
.Lgk67_49:
	mov r0, r1
.Lgk67_50:
.Lgk67_51:
	pop {r4, r8, pc}
	.size gkfn_seek_with_smooth, .-gkfn_seek_with_smooth
	.ltorg

	.global gkfn_vector_identity_bang
	.type gkfn_vector_identity_bang, %function
gkfn_vector_identity_bang:
	push {lr}
.Lgk68_0:
.Lgk68_1:
.Lgk68_2:
	ldr r12, =gk_static_33
	vldr s12, [r12]
.Lgk68_3:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk68_4:
	ldr r12, =gk_static_34
	vldr s12, [r12]
.Lgk68_5:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk68_6:
	ldr r12, =gk_static_35
	vldr s12, [r12]
.Lgk68_7:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk68_8:
	ldr r12, =gk_static_36
	vldr s12, [r12]
.Lgk68_9:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk68_10:
.Lgk68_11:
.Lgk68_12:
	pop {pc}
	.size gkfn_vector_identity_bang, .-gkfn_vector_identity_bang
	.ltorg

	.global gkfn_vector_seconds
	.type gkfn_vector_seconds, %function
gkfn_vector_seconds:
	push {lr}
.Lgk69_0:
.Lgk69_1:
.Lgk69_2:
.Lgk69_3:
	ldr r12, =gk_static_37
	vldr s12, [r12]
.Lgk69_4:
.Lgk69_5:
	ldr r3, =0x12c
.Lgk69_6:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk69_7:
	vmul.f32 s12, s12, s8
.Lgk69_8:
	add r12, r10, r1
	vldr s8, [r12]
.Lgk69_9:
	vmul.f32 s12, s12, s8
.Lgk69_10:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk69_11:
	ldr r12, =gk_static_38
	vldr s12, [r12]
.Lgk69_12:
.Lgk69_13:
	ldr r3, =0x12c
.Lgk69_14:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk69_15:
	vmul.f32 s12, s12, s8
.Lgk69_16:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk69_17:
	vmul.f32 s12, s12, s8
.Lgk69_18:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk69_19:
	ldr r12, =gk_static_39
	vldr s12, [r12]
.Lgk69_20:
.Lgk69_21:
	ldr r3, =0x12c
.Lgk69_22:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk69_23:
	vmul.f32 s12, s12, s8
.Lgk69_24:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk69_25:
	vmul.f32 s12, s12, s8
.Lgk69_26:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk69_27:
.Lgk69_28:
.Lgk69_29:
	pop {pc}
	.size gkfn_vector_seconds, .-gkfn_vector_seconds
	.ltorg

	.global gkfn_vector_seconds_bang
	.type gkfn_vector_seconds_bang, %function
gkfn_vector_seconds_bang:
	push {lr}
.Lgk70_0:
.Lgk70_1:
.Lgk70_2:
	ldr r12, =gk_static_40
	vldr s12, [r12]
.Lgk70_3:
.Lgk70_4:
	ldr r3, =0x12c
.Lgk70_5:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk70_6:
	vmul.f32 s12, s12, s8
.Lgk70_7:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk70_8:
	vmul.f32 s12, s12, s8
.Lgk70_9:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk70_10:
	ldr r12, =gk_static_41
	vldr s12, [r12]
.Lgk70_11:
.Lgk70_12:
	ldr r3, =0x12c
.Lgk70_13:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk70_14:
	vmul.f32 s12, s12, s8
.Lgk70_15:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk70_16:
	vmul.f32 s12, s12, s8
.Lgk70_17:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk70_18:
	ldr r12, =gk_static_42
	vldr s12, [r12]
.Lgk70_19:
.Lgk70_20:
	ldr r3, =0x12c
.Lgk70_21:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk70_22:
	vmul.f32 s12, s12, s8
.Lgk70_23:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk70_24:
	vmul.f32 s12, s12, s8
.Lgk70_25:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk70_26:
.Lgk70_27:
.Lgk70_28:
	pop {pc}
	.size gkfn_vector_seconds_bang, .-gkfn_vector_seconds_bang
	.ltorg

	.global gkfn_vector_v_bang
	.type gkfn_vector_v_bang, %function
gkfn_vector_v_bang:
	push {r4, lr}
.Lgk71_0:
.Lgk71_1:
	mov r4, r0
.Lgk71_2:
	ldr r12, =__gk_symoff_vector_float_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk71_3:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk71_4:
	add r12, r10, r2
	add r12, r12, #908
	vldr s12, [r12]
.Lgk71_5:
	mov r0, r4
.Lgk71_6:
	mov r1, r4
.Lgk71_7:
	vmov r2, s12
.Lgk71_8:
.Lgk71_9:
	add r12, r10, r3
	blx r12
.Lgk71_10:
.Lgk71_11:
	mov r0, r4
.Lgk71_12:
.Lgk71_13:
	pop {r4, pc}
	.size gkfn_vector_v_bang, .-gkfn_vector_v_bang
	.ltorg

	.global gkfn_vector_v_plus_bang
	.type gkfn_vector_v_plus_bang, %function
gkfn_vector_v_plus_bang:
	push {r4, r8, lr}
.Lgk72_0:
.Lgk72_1:
	mov r4, r0
.Lgk72_2:
.Lgk72_3:
.Lgk72_4:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk72_5:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk72_6:
	add r12, r10, r3
	add r12, r12, #908
	vldr s12, [r12]
.Lgk72_7:
	mov r0, r4
.Lgk72_8:
.Lgk72_9:
.Lgk72_10:
	vmov r3, s12
.Lgk72_11:
.Lgk72_12:
	add r12, r10, r8
	blx r12
.Lgk72_13:
.Lgk72_14:
	mov r0, r4
.Lgk72_15:
.Lgk72_16:
	pop {r4, r8, pc}
	.size gkfn_vector_v_plus_bang, .-gkfn_vector_v_plus_bang
	.ltorg

	.global gkfn_vector_v_starfloat_plus_bang
	.type gkfn_vector_v_starfloat_plus_bang, %function
gkfn_vector_v_starfloat_plus_bang:
	push {r4, r8, lr}
.Lgk73_0:
.Lgk73_1:
	mov r4, r0
.Lgk73_2:
.Lgk73_3:
.Lgk73_4:
.Lgk73_5:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk73_6:
	vmov s12, r3
.Lgk73_7:
.Lgk73_8:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk73_9:
	add r12, r10, r3
	add r12, r12, #908
	vldr s8, [r12]
.Lgk73_10:
	vmul.f32 s12, s12, s8
.Lgk73_11:
	mov r0, r4
.Lgk73_12:
.Lgk73_13:
.Lgk73_14:
	vmov r3, s12
.Lgk73_15:
.Lgk73_16:
	add r12, r10, r8
	blx r12
.Lgk73_17:
.Lgk73_18:
	mov r0, r4
.Lgk73_19:
.Lgk73_20:
	pop {r4, r8, pc}
	.size gkfn_vector_v_starfloat_plus_bang, .-gkfn_vector_v_starfloat_plus_bang
	.ltorg

	.global gkfn_vector_v_plus_plus_bang
	.type gkfn_vector_v_plus_plus_bang, %function
gkfn_vector_v_plus_plus_bang:
	push {r4, r8, lr}
.Lgk74_0:
.Lgk74_1:
	mov r4, r0
.Lgk74_2:
	mov r2, r1
.Lgk74_3:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk74_4:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk74_5:
	add r12, r10, r3
	add r12, r12, #908
	vldr s12, [r12]
.Lgk74_6:
	mov r0, r4
.Lgk74_7:
	mov r1, r4
.Lgk74_8:
.Lgk74_9:
	vmov r3, s12
.Lgk74_10:
.Lgk74_11:
	add r12, r10, r8
	blx r12
.Lgk74_12:
.Lgk74_13:
	mov r0, r4
.Lgk74_14:
.Lgk74_15:
	pop {r4, r8, pc}
	.size gkfn_vector_v_plus_plus_bang, .-gkfn_vector_v_plus_plus_bang
	.ltorg

	.global gkfn_vector_v_starfloat_bang
	.type gkfn_vector_v_starfloat_bang, %function
gkfn_vector_v_starfloat_bang:
	push {lr}
.Lgk75_0:
.Lgk75_1:
.Lgk75_2:
.Lgk75_3:
.Lgk75_4:
	ldr r12, =__gk_symoff_vector_float_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk75_5:
	vmov s12, r2
.Lgk75_6:
.Lgk75_7:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk75_8:
	add r12, r10, r2
	add r12, r12, #908
	vldr s8, [r12]
.Lgk75_9:
	vmul.f32 s12, s12, s8
.Lgk75_10:
.Lgk75_11:
.Lgk75_12:
	vmov r2, s12
.Lgk75_13:
.Lgk75_14:
	add r12, r10, r3
	blx r12
.Lgk75_15:
.Lgk75_16:
.Lgk75_17:
.Lgk75_18:
	pop {pc}
	.size gkfn_vector_v_starfloat_bang, .-gkfn_vector_v_starfloat_bang
	.ltorg

	.global gkfn_vector_v_starfloat_plus_plus_bang
	.type gkfn_vector_v_starfloat_plus_plus_bang, %function
gkfn_vector_v_starfloat_plus_plus_bang:
	push {r4, r8, lr}
.Lgk76_0:
.Lgk76_1:
	mov r4, r0
.Lgk76_2:
	mov r3, r1
.Lgk76_3:
.Lgk76_4:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk76_5:
	vmov s12, r2
.Lgk76_6:
.Lgk76_7:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk76_8:
	add r12, r10, r2
	add r12, r12, #908
	vldr s8, [r12]
.Lgk76_9:
	vmul.f32 s12, s12, s8
.Lgk76_10:
	mov r0, r4
.Lgk76_11:
	mov r1, r4
.Lgk76_12:
	mov r2, r3
.Lgk76_13:
	vmov r3, s12
.Lgk76_14:
.Lgk76_15:
	add r12, r10, r8
	blx r12
.Lgk76_16:
.Lgk76_17:
	mov r0, r4
.Lgk76_18:
.Lgk76_19:
	pop {r4, r8, pc}
	.size gkfn_vector_v_starfloat_plus_plus_bang, .-gkfn_vector_v_starfloat_plus_plus_bang
	.ltorg

	.global gkfn_vector_to_ups_bang
	.type gkfn_vector_to_ups_bang, %function
gkfn_vector_to_ups_bang:
	push {lr}
.Lgk77_0:
.Lgk77_1:
.Lgk77_2:
.Lgk77_3:
	ldr r12, =0xc250
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk77_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk77_5:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk77_6:
	add r12, r10, r3
	add r12, r12, #912
	vldr s4, [r12]
.Lgk77_7:
.Lgk77_8:
	vmov r3, s4
.Lgk77_9:
.Lgk77_10:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk77_11:
	vmov.f32 s11, s15
.Lgk77_12:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk77_13:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk77_14:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk77_15:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk77_16:
.Lgk77_17:
.Lgk77_18:
	pop {pc}
	.size gkfn_vector_to_ups_bang, .-gkfn_vector_to_ups_bang
	.ltorg

	.global gkfn_vector_from_ups_bang
	.type gkfn_vector_from_ups_bang, %function
gkfn_vector_from_ups_bang:
	push {lr}
.Lgk78_0:
.Lgk78_1:
.Lgk78_2:
.Lgk78_3:
	ldr r12, =0xc260
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk78_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk78_5:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk78_6:
	add r12, r10, r3
	add r12, r12, #908
	vldr s4, [r12]
.Lgk78_7:
.Lgk78_8:
	vmov r3, s4
.Lgk78_9:
.Lgk78_10:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk78_11:
	vmov.f32 s11, s15
.Lgk78_12:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk78_13:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk78_14:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk78_15:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk78_16:
.Lgk78_17:
.Lgk78_18:
	pop {pc}
	.size gkfn_vector_from_ups_bang, .-gkfn_vector_from_ups_bang
	.ltorg

	.global gkfn_vector_length_squared
	.type gkfn_vector_length_squared, %function
gkfn_vector_length_squared:
	push {lr}
	vpush {d8, d9}
.Lgk79_0:
.Lgk79_1:
.Lgk79_2:
	ldr r12, =0xc270
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk79_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk79_4:
	vmov.f32 s16, s11
	vmov.f32 s17, s11
	vmov.f32 s18, s11
	vmov.f32 s19, s11
.Lgk79_5:
	vadd.f32 s16, s8, s16
	vadd.f32 s17, s9, s17
	vadd.f32 s18, s10, s18
	vadd.f32 s19, s11, s19
.Lgk79_6:
	vmov.f32 s0, s16
.Lgk79_7:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk79_8:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk79_9:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk79_10:
	vmov.f32 s12, s8
.Lgk79_11:
	vmov.f32 s8, s5
	vmov.f32 s9, s5
	vmov.f32 s10, s5
	vmov.f32 s11, s5
.Lgk79_12:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk79_13:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk79_14:
	vmov.f32 s12, s8
.Lgk79_15:
	vmov.f32 s8, s6
	vmov.f32 s9, s6
	vmov.f32 s10, s6
	vmov.f32 s11, s6
.Lgk79_16:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk79_17:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk79_18:
	vmov.f32 s4, s8
.Lgk79_19:
	vmov.f32 s12, s4
.Lgk79_20:
	vmov r0, s12
.Lgk79_21:
.Lgk79_22:
.Lgk79_23:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_length_squared, .-gkfn_vector_length_squared
	.ltorg

	.global gkfn_vector_xz_length_squared
	.type gkfn_vector_xz_length_squared, %function
gkfn_vector_xz_length_squared:
	push {lr}
.Lgk80_0:
.Lgk80_1:
.Lgk80_2:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk80_3:
.Lgk80_4:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk80_5:
	vmul.f32 s12, s12, s8
.Lgk80_6:
.Lgk80_7:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk80_8:
.Lgk80_9:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk80_10:
	vmul.f32 s8, s8, s4
.Lgk80_11:
	vadd.f32 s12, s12, s8
.Lgk80_12:
	vmov r0, s12
.Lgk80_13:
.Lgk80_14:
.Lgk80_15:
	pop {pc}
	.size gkfn_vector_xz_length_squared, .-gkfn_vector_xz_length_squared
	.ltorg

	.global gkfn_vector_xz_length
	.type gkfn_vector_xz_length, %function
gkfn_vector_xz_length:
	push {lr}
.Lgk81_0:
.Lgk81_1:
.Lgk81_2:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk81_3:
.Lgk81_4:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk81_5:
	vmul.f32 s12, s12, s8
.Lgk81_6:
.Lgk81_7:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk81_8:
.Lgk81_9:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk81_10:
	vmul.f32 s8, s8, s4
.Lgk81_11:
	vadd.f32 s12, s12, s8
.Lgk81_12:
	ldr r3, =0x0
.Lgk81_13:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk81_14:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk81_29
.Lgk81_15:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk81_16:
.Lgk81_17:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk81_18:
	vmul.f32 s12, s12, s8
.Lgk81_19:
.Lgk81_20:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk81_21:
.Lgk81_22:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk81_23:
	vmul.f32 s8, s8, s4
.Lgk81_24:
	vadd.f32 s12, s12, s8
.Lgk81_25:
	ldr r12, =gk_static_43
	vldr s8, [r12]
.Lgk81_26:
	vsub.f32 s8, s8, s12
.Lgk81_27:
	vmov r3, s8
.Lgk81_28:
	b .Lgk81_40
.Lgk81_29:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk81_30:
.Lgk81_31:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk81_32:
	vmul.f32 s12, s12, s8
.Lgk81_33:
.Lgk81_34:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk81_35:
.Lgk81_36:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk81_37:
	vmul.f32 s8, s8, s4
.Lgk81_38:
	vadd.f32 s12, s12, s8
.Lgk81_39:
	vmov r3, s12
.Lgk81_40:
	vmov s12, r3
.Lgk81_41:
	vsqrt.f32 s12, s12
.Lgk81_42:
	vmov r0, s12
.Lgk81_43:
.Lgk81_44:
.Lgk81_45:
	pop {pc}
	.size gkfn_vector_xz_length, .-gkfn_vector_xz_length
	.ltorg

	.global gkfn_vector_vector_distance
	.type gkfn_vector_vector_distance, %function
gkfn_vector_vector_distance:
	push {lr}
.Lgk82_0:
.Lgk82_1:
.Lgk82_2:
.Lgk82_3:
	ldr r12, =0xc280
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk82_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk82_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk82_6:
	vsub.f32 s4, s0, s4
	vsub.f32 s5, s1, s5
	vsub.f32 s6, s2, s6
	vsub.f32 s7, s3, s7
.Lgk82_7:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk82_8:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk82_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk82_10:
	vmov.f32 s15, s3
.Lgk82_11:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk82_12:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk82_13:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk82_14:
	vmov.f32 s15, s3
.Lgk82_15:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk82_16:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk82_17:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk82_18:
	vmov.f32 s7, s3
.Lgk82_19:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk82_20:
	vsqrt.f32 s12, s12
	vsqrt.f32 s13, s13
	vsqrt.f32 s14, s14
	vsqrt.f32 s15, s15
.Lgk82_21:
	vmov.f32 s0, s11
	vmov.f32 s1, s11
	vmov.f32 s2, s11
	vmov.f32 s3, s11
.Lgk82_22:
	vadd.f32 s0, s8, s0
	vadd.f32 s1, s9, s1
	vadd.f32 s2, s10, s2
	vadd.f32 s3, s11, s3
.Lgk82_23:
	vmov.f32 s4, s0
.Lgk82_24:
.Lgk82_25:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk82_26:
	vmov.f32 s4, s12
.Lgk82_27:
	nop
.Lgk82_28:
	nop
.Lgk82_29:
	vmov.f32 s12, s4
.Lgk82_30:
	vmov r0, s12
.Lgk82_31:
.Lgk82_32:
.Lgk82_33:
	pop {pc}
	.size gkfn_vector_vector_distance, .-gkfn_vector_vector_distance
	.ltorg

	.global gkfn_vector_vector_distance_squared
	.type gkfn_vector_vector_distance_squared, %function
gkfn_vector_vector_distance_squared:
	push {lr}
.Lgk83_0:
.Lgk83_1:
.Lgk83_2:
.Lgk83_3:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk83_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk83_5:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk83_6:
	vmul.f32 s12, s12, s12
	vmul.f32 s13, s13, s13
	vmul.f32 s14, s14, s14
	vmul.f32 s15, s15, s15
.Lgk83_7:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk83_8:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk83_9:
	vmov.f32 s12, s8
.Lgk83_10:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk83_11:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk83_12:
	vmov.f32 s12, s8
.Lgk83_13:
	vmov.f32 s12, s12
.Lgk83_14:
	vmov r0, s12
.Lgk83_15:
.Lgk83_16:
.Lgk83_17:
	pop {pc}
	.size gkfn_vector_vector_distance_squared, .-gkfn_vector_vector_distance_squared
	.ltorg

	.global gkfn_vector_vector_xz_distance
	.type gkfn_vector_vector_xz_distance, %function
gkfn_vector_vector_xz_distance:
	push {lr}
.Lgk84_0:
.Lgk84_1:
.Lgk84_2:
.Lgk84_3:
	ldr r12, =0xc290
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk84_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk84_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk84_6:
	vsub.f32 s4, s0, s4
	vsub.f32 s5, s1, s5
	vsub.f32 s6, s2, s6
	vsub.f32 s7, s3, s7
.Lgk84_7:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk84_8:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk84_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk84_10:
	vmov.f32 s15, s3
.Lgk84_11:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk84_12:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk84_13:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk84_14:
	vmov.f32 s7, s3
.Lgk84_15:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk84_16:
	vsqrt.f32 s12, s12
	vsqrt.f32 s13, s13
	vsqrt.f32 s14, s14
	vsqrt.f32 s15, s15
.Lgk84_17:
	vmov.f32 s0, s11
	vmov.f32 s1, s11
	vmov.f32 s2, s11
	vmov.f32 s3, s11
.Lgk84_18:
	vadd.f32 s0, s8, s0
	vadd.f32 s1, s9, s1
	vadd.f32 s2, s10, s2
	vadd.f32 s3, s11, s3
.Lgk84_19:
	vmov.f32 s4, s0
.Lgk84_20:
.Lgk84_21:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk84_22:
	vmov.f32 s4, s12
.Lgk84_23:
	nop
.Lgk84_24:
	nop
.Lgk84_25:
	vmov.f32 s12, s4
.Lgk84_26:
	vmov r0, s12
.Lgk84_27:
.Lgk84_28:
.Lgk84_29:
	pop {pc}
	.size gkfn_vector_vector_xz_distance, .-gkfn_vector_vector_xz_distance
	.ltorg

	.global gkfn_vector_vector_xz_distance_squared
	.type gkfn_vector_vector_xz_distance_squared, %function
gkfn_vector_vector_xz_distance_squared:
	push {lr}
.Lgk85_0:
.Lgk85_1:
.Lgk85_2:
.Lgk85_3:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk85_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk85_5:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk85_6:
	vmul.f32 s12, s12, s12
	vmul.f32 s13, s13, s13
	vmul.f32 s14, s14, s14
	vmul.f32 s15, s15, s15
.Lgk85_7:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk85_8:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk85_9:
	vmov.f32 s12, s8
.Lgk85_10:
	vmov.f32 s12, s12
.Lgk85_11:
	vmov r0, s12
.Lgk85_12:
.Lgk85_13:
.Lgk85_14:
	pop {pc}
	.size gkfn_vector_vector_xz_distance_squared, .-gkfn_vector_vector_xz_distance_squared
	.ltorg

	.global gkfn_vector_normalize_ret_len_bang
	.type gkfn_vector_normalize_ret_len_bang, %function
gkfn_vector_normalize_ret_len_bang:
	push {r4, r5, lr}
.Lgk86_0:
.Lgk86_1:
	mov r4, r0
.Lgk86_2:
	mov r5, r1
.Lgk86_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk86_4:
	mov r0, r4
.Lgk86_5:
.Lgk86_6:
	add r12, r10, r3
	blx r12
.Lgk86_7:
.Lgk86_8:
	vmov s12, r0
.Lgk86_9:
	vmov s8, r5
.Lgk86_10:
	ldr r12, =gk_static_44
	vldr s4, [r12]
.Lgk86_11:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk86_15
.Lgk86_12:
.Lgk86_13:
	vdiv.f32 s8, s8, s12
.Lgk86_14:
	b .Lgk86_24
.Lgk86_15:
	ldr r3, =0x7f7fffff
.Lgk86_16:
	ldr r2, =0x80000000
.Lgk86_17:
	vmov r1, s8
.Lgk86_18:
	and r1, r1, r2
.Lgk86_19:
	eor r3, r3, r1
.Lgk86_20:
	vmov r1, s12
.Lgk86_21:
	and r1, r1, r2
.Lgk86_22:
	eor r3, r3, r1
.Lgk86_23:
	vmov s8, r3
.Lgk86_24:
.Lgk86_25:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk86_26:
.Lgk86_27:
	vmul.f32 s4, s4, s8
.Lgk86_28:
	add r12, r10, r4
	vstr s4, [r12]
.Lgk86_29:
	add r12, r10, r4
	add r12, r12, #4
	vldr s4, [r12]
.Lgk86_30:
.Lgk86_31:
	vmul.f32 s4, s4, s8
.Lgk86_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s4, [r12]
.Lgk86_33:
	add r12, r10, r4
	add r12, r12, #8
	vldr s4, [r12]
.Lgk86_34:
.Lgk86_35:
	vmul.f32 s4, s4, s8
.Lgk86_36:
	add r12, r10, r4
	add r12, r12, #8
	vstr s4, [r12]
.Lgk86_37:
.Lgk86_38:
.Lgk86_39:
	vmov r0, s12
.Lgk86_40:
.Lgk86_41:
.Lgk86_42:
	pop {r4, r5, pc}
	.size gkfn_vector_normalize_ret_len_bang, .-gkfn_vector_normalize_ret_len_bang
	.ltorg

	.global gkfn_vector_normalize_copy_bang
	.type gkfn_vector_normalize_copy_bang, %function
gkfn_vector_normalize_copy_bang:
	push {r4, r5, r6, lr}
.Lgk87_0:
.Lgk87_1:
	mov r4, r0
.Lgk87_2:
	mov r5, r1
.Lgk87_3:
	mov r6, r2
.Lgk87_4:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk87_5:
	mov r0, r5
.Lgk87_6:
.Lgk87_7:
	add r12, r10, r3
	blx r12
.Lgk87_8:
.Lgk87_9:
	vmov s12, r0
.Lgk87_10:
	ldr r12, =gk_static_45
	vldr s8, [r12]
.Lgk87_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk87_17
.Lgk87_12:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk87_13:
.Lgk87_14:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk87_15:
	vmov r3, s12
.Lgk87_16:
	b .Lgk87_49
.Lgk87_17:
	vmov s8, r6
.Lgk87_18:
	ldr r12, =gk_static_46
	vldr s4, [r12]
.Lgk87_19:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk87_23
.Lgk87_20:
.Lgk87_21:
	vdiv.f32 s8, s8, s12
.Lgk87_22:
	b .Lgk87_32
.Lgk87_23:
	ldr r3, =0x7f7fffff
.Lgk87_24:
	ldr r2, =0x80000000
.Lgk87_25:
	vmov r1, s8
.Lgk87_26:
	and r1, r1, r2
.Lgk87_27:
	eor r3, r3, r1
.Lgk87_28:
	vmov r1, s12
.Lgk87_29:
	and r1, r1, r2
.Lgk87_30:
	eor r3, r3, r1
.Lgk87_31:
	vmov s8, r3
.Lgk87_32:
.Lgk87_33:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk87_34:
.Lgk87_35:
	vmul.f32 s12, s12, s8
.Lgk87_36:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk87_37:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk87_38:
.Lgk87_39:
	vmul.f32 s12, s12, s8
.Lgk87_40:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk87_41:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk87_42:
.Lgk87_43:
	vmul.f32 s12, s12, s8
.Lgk87_44:
.Lgk87_45:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk87_46:
.Lgk87_47:
.Lgk87_48:
	vmov r3, s12
.Lgk87_49:
.Lgk87_50:
	ldr r12, =gk_static_47
	vldr s12, [r12]
.Lgk87_51:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk87_52:
	mov r0, r4
.Lgk87_53:
.Lgk87_54:
	pop {r4, r5, r6, pc}
	.size gkfn_vector_normalize_copy_bang, .-gkfn_vector_normalize_copy_bang
	.ltorg

	.global gkfn_vector_xz_normalize_bang
	.type gkfn_vector_xz_normalize_bang, %function
gkfn_vector_xz_normalize_bang:
	push {r4, r5, lr}
.Lgk88_0:
.Lgk88_1:
	mov r4, r0
.Lgk88_2:
	mov r5, r1
.Lgk88_3:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk88_4:
	mov r0, r4
.Lgk88_5:
.Lgk88_6:
	add r12, r10, r3
	blx r12
.Lgk88_7:
.Lgk88_8:
	vmov s12, r0
.Lgk88_9:
	ldr r12, =gk_static_48
	vldr s8, [r12]
.Lgk88_10:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk88_38
.Lgk88_11:
	vmov s8, r5
.Lgk88_12:
	ldr r12, =gk_static_49
	vldr s4, [r12]
.Lgk88_13:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk88_17
.Lgk88_14:
.Lgk88_15:
	vdiv.f32 s8, s8, s12
.Lgk88_16:
	b .Lgk88_26
.Lgk88_17:
	ldr r3, =0x7f7fffff
.Lgk88_18:
	ldr r2, =0x80000000
.Lgk88_19:
	vmov r1, s8
.Lgk88_20:
	and r1, r1, r2
.Lgk88_21:
	eor r3, r3, r1
.Lgk88_22:
	vmov r1, s12
.Lgk88_23:
	and r1, r1, r2
.Lgk88_24:
	eor r3, r3, r1
.Lgk88_25:
	vmov s8, r3
.Lgk88_26:
.Lgk88_27:
	add r12, r10, r4
	vldr s12, [r12]
.Lgk88_28:
.Lgk88_29:
	vmul.f32 s12, s12, s8
.Lgk88_30:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk88_31:
	add r12, r10, r4
	add r12, r12, #8
	vldr s12, [r12]
.Lgk88_32:
.Lgk88_33:
	vmul.f32 s12, s12, s8
.Lgk88_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk88_35:
.Lgk88_36:
	vmov r3, s12
.Lgk88_37:
	b .Lgk88_39
.Lgk88_38:
	mov r3, r11
.Lgk88_39:
.Lgk88_40:
	mov r0, r4
.Lgk88_41:
.Lgk88_42:
	pop {r4, r5, pc}
	.size gkfn_vector_xz_normalize_bang, .-gkfn_vector_xz_normalize_bang
	.ltorg

	.global gkfn_vector_length_max_bang
	.type gkfn_vector_length_max_bang, %function
gkfn_vector_length_max_bang:
	push {r4, r5, lr}
.Lgk89_0:
.Lgk89_1:
	mov r4, r0
.Lgk89_2:
	mov r5, r1
.Lgk89_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk89_4:
	mov r0, r4
.Lgk89_5:
.Lgk89_6:
	add r12, r10, r3
	blx r12
.Lgk89_7:
.Lgk89_8:
	vmov s12, r0
.Lgk89_9:
	ldr r12, =gk_static_50
	vldr s8, [r12]
.Lgk89_10:
	mov r3, r11
.Lgk89_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk89_14
.Lgk89_12:
	add r3, r11, #8
.Lgk89_13:
.Lgk89_14:
.Lgk89_15:
	mov r2, r11
.Lgk89_16:
	cmp r3, r2
	bne .Lgk89_23
.Lgk89_17:
	vmov s8, r5
.Lgk89_18:
	mov r3, r11
.Lgk89_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk89_22
.Lgk89_20:
	add r3, r11, #8
.Lgk89_21:
.Lgk89_22:
.Lgk89_23:
	mov r2, r11
.Lgk89_24:
	cmp r3, r2
	bne .Lgk89_96
.Lgk89_25:
	vmov s8, r5
.Lgk89_26:
	ldr r12, =gk_static_51
	vldr s4, [r12]
.Lgk89_27:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk89_31
.Lgk89_28:
.Lgk89_29:
	vdiv.f32 s12, s12, s8
.Lgk89_30:
	b .Lgk89_40
.Lgk89_31:
	ldr r3, =0x7f7fffff
.Lgk89_32:
	ldr r2, =0x80000000
.Lgk89_33:
	vmov r1, s12
.Lgk89_34:
	and r1, r1, r2
.Lgk89_35:
	eor r3, r3, r1
.Lgk89_36:
	vmov r1, s8
.Lgk89_37:
	and r1, r1, r2
.Lgk89_38:
	eor r3, r3, r1
.Lgk89_39:
	vmov s12, r3
.Lgk89_40:
.Lgk89_41:
	ldr r12, =gk_static_52
	vldr s8, [r12]
.Lgk89_42:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk89_93
.Lgk89_43:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk89_44:
	ldr r12, =gk_static_53
	vldr s4, [r12]
.Lgk89_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk89_49
.Lgk89_46:
.Lgk89_47:
	vdiv.f32 s8, s8, s12
.Lgk89_48:
	b .Lgk89_58
.Lgk89_49:
	ldr r3, =0x7f7fffff
.Lgk89_50:
	ldr r2, =0x80000000
.Lgk89_51:
	vmov r1, s8
.Lgk89_52:
	and r1, r1, r2
.Lgk89_53:
	eor r3, r3, r1
.Lgk89_54:
	vmov r1, s12
.Lgk89_55:
	and r1, r1, r2
.Lgk89_56:
	eor r3, r3, r1
.Lgk89_57:
	vmov s8, r3
.Lgk89_58:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk89_59:
	add r12, r10, r4
	add r12, r12, #4
	vldr s8, [r12]
.Lgk89_60:
	ldr r12, =gk_static_54
	vldr s4, [r12]
.Lgk89_61:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk89_65
.Lgk89_62:
.Lgk89_63:
	vdiv.f32 s8, s8, s12
.Lgk89_64:
	b .Lgk89_74
.Lgk89_65:
	ldr r3, =0x7f7fffff
.Lgk89_66:
	ldr r2, =0x80000000
.Lgk89_67:
	vmov r1, s8
.Lgk89_68:
	and r1, r1, r2
.Lgk89_69:
	eor r3, r3, r1
.Lgk89_70:
	vmov r1, s12
.Lgk89_71:
	and r1, r1, r2
.Lgk89_72:
	eor r3, r3, r1
.Lgk89_73:
	vmov s8, r3
.Lgk89_74:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk89_75:
	add r12, r10, r4
	add r12, r12, #8
	vldr s8, [r12]
.Lgk89_76:
	ldr r12, =gk_static_55
	vldr s4, [r12]
.Lgk89_77:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk89_81
.Lgk89_78:
.Lgk89_79:
	vdiv.f32 s8, s8, s12
.Lgk89_80:
	b .Lgk89_90
.Lgk89_81:
	ldr r3, =0x7f7fffff
.Lgk89_82:
	ldr r2, =0x80000000
.Lgk89_83:
	vmov r1, s8
.Lgk89_84:
	and r1, r1, r2
.Lgk89_85:
	eor r3, r3, r1
.Lgk89_86:
	vmov r1, s12
.Lgk89_87:
	and r1, r1, r2
.Lgk89_88:
	eor r3, r3, r1
.Lgk89_89:
	vmov s8, r3
.Lgk89_90:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk89_91:
	vmov r3, s8
.Lgk89_92:
	b .Lgk89_94
.Lgk89_93:
	mov r3, r11
.Lgk89_94:
.Lgk89_95:
	b .Lgk89_97
.Lgk89_96:
	mov r3, r11
.Lgk89_97:
.Lgk89_98:
	mov r0, r4
.Lgk89_99:
.Lgk89_100:
	pop {r4, r5, pc}
	.size gkfn_vector_length_max_bang, .-gkfn_vector_length_max_bang
	.ltorg

	.global gkfn_vector_xz_length_max_bang
	.type gkfn_vector_xz_length_max_bang, %function
gkfn_vector_xz_length_max_bang:
	push {r4, r5, lr}
.Lgk90_0:
.Lgk90_1:
	mov r4, r0
.Lgk90_2:
	mov r5, r1
.Lgk90_3:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk90_4:
	mov r0, r4
.Lgk90_5:
.Lgk90_6:
	add r12, r10, r3
	blx r12
.Lgk90_7:
.Lgk90_8:
	vmov s12, r0
.Lgk90_9:
	ldr r12, =gk_static_56
	vldr s8, [r12]
.Lgk90_10:
	mov r3, r11
.Lgk90_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk90_14
.Lgk90_12:
	add r3, r11, #8
.Lgk90_13:
.Lgk90_14:
.Lgk90_15:
	mov r2, r11
.Lgk90_16:
	cmp r3, r2
	bne .Lgk90_23
.Lgk90_17:
	vmov s8, r5
.Lgk90_18:
	mov r3, r11
.Lgk90_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk90_22
.Lgk90_20:
	add r3, r11, #8
.Lgk90_21:
.Lgk90_22:
.Lgk90_23:
	mov r2, r11
.Lgk90_24:
	cmp r3, r2
	bne .Lgk90_82
.Lgk90_25:
	vmov s8, r5
.Lgk90_26:
	ldr r12, =gk_static_57
	vldr s4, [r12]
.Lgk90_27:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk90_31
.Lgk90_28:
.Lgk90_29:
	vdiv.f32 s12, s12, s8
.Lgk90_30:
	b .Lgk90_40
.Lgk90_31:
	ldr r3, =0x7f7fffff
.Lgk90_32:
	ldr r2, =0x80000000
.Lgk90_33:
	vmov r1, s12
.Lgk90_34:
	and r1, r1, r2
.Lgk90_35:
	eor r3, r3, r1
.Lgk90_36:
	vmov r1, s8
.Lgk90_37:
	and r1, r1, r2
.Lgk90_38:
	eor r3, r3, r1
.Lgk90_39:
	vmov s12, r3
.Lgk90_40:
.Lgk90_41:
	ldr r12, =gk_static_58
	vldr s8, [r12]
.Lgk90_42:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk90_79
.Lgk90_43:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk90_44:
	ldr r12, =gk_static_59
	vldr s4, [r12]
.Lgk90_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk90_49
.Lgk90_46:
.Lgk90_47:
	vdiv.f32 s8, s8, s12
.Lgk90_48:
	b .Lgk90_58
.Lgk90_49:
	ldr r3, =0x7f7fffff
.Lgk90_50:
	ldr r2, =0x80000000
.Lgk90_51:
	vmov r1, s8
.Lgk90_52:
	and r1, r1, r2
.Lgk90_53:
	eor r3, r3, r1
.Lgk90_54:
	vmov r1, s12
.Lgk90_55:
	and r1, r1, r2
.Lgk90_56:
	eor r3, r3, r1
.Lgk90_57:
	vmov s8, r3
.Lgk90_58:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk90_59:
	add r12, r10, r4
	add r12, r12, #8
	vldr s8, [r12]
.Lgk90_60:
	ldr r12, =gk_static_60
	vldr s4, [r12]
.Lgk90_61:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk90_65
.Lgk90_62:
.Lgk90_63:
	vdiv.f32 s8, s8, s12
.Lgk90_64:
	b .Lgk90_74
.Lgk90_65:
	ldr r3, =0x7f7fffff
.Lgk90_66:
	ldr r2, =0x80000000
.Lgk90_67:
	vmov r1, s8
.Lgk90_68:
	and r1, r1, r2
.Lgk90_69:
	eor r3, r3, r1
.Lgk90_70:
	vmov r1, s12
.Lgk90_71:
	and r1, r1, r2
.Lgk90_72:
	eor r3, r3, r1
.Lgk90_73:
	vmov s8, r3
.Lgk90_74:
.Lgk90_75:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk90_76:
.Lgk90_77:
	vmov r3, s8
.Lgk90_78:
	b .Lgk90_80
.Lgk90_79:
	mov r3, r11
.Lgk90_80:
.Lgk90_81:
	b .Lgk90_83
.Lgk90_82:
	mov r3, r11
.Lgk90_83:
.Lgk90_84:
	mov r0, r4
.Lgk90_85:
.Lgk90_86:
	pop {r4, r5, pc}
	.size gkfn_vector_xz_length_max_bang, .-gkfn_vector_xz_length_max_bang
	.ltorg

	.global gkfn_vector_rotate_around_y_bang
	.type gkfn_vector_rotate_around_y_bang, %function
gkfn_vector_rotate_around_y_bang:
	push {r4, r5, r6, r7, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk91_0:
.Lgk91_1:
	mov r4, r0
.Lgk91_2:
	mov r5, r1
.Lgk91_3:
	mov r6, r2
.Lgk91_4:
	add r12, r10, r5
	add r12, r12, #8
	vldr s16, [r12]
.Lgk91_5:
	add r12, r10, r5
	vldr s20, [r12]
.Lgk91_6:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk91_7:
	mov r0, r6
.Lgk91_8:
.Lgk91_9:
	add r12, r10, r3
	blx r12
.Lgk91_10:
	mov r7, r0
.Lgk91_11:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk91_12:
	mov r0, r6
.Lgk91_13:
.Lgk91_14:
	add r12, r10, r3
	blx r12
.Lgk91_15:
.Lgk91_16:
.Lgk91_17:
.Lgk91_18:
	vmov s12, r7
.Lgk91_19:
	vmov s8, r0
.Lgk91_20:
	add r12, r10, r5
	vldmia r12, {s4-s7}
.Lgk91_21:
.Lgk91_22:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk91_23:
	vmov.f32 s4, s16
.Lgk91_24:
	vmul.f32 s4, s4, s12
.Lgk91_25:
.Lgk91_26:
	vmov.f32 s0, s20
.Lgk91_27:
	vmul.f32 s0, s0, s8
.Lgk91_28:
	vsub.f32 s4, s4, s0
.Lgk91_29:
	add r12, r10, r4
	add r12, r12, #8
	vstr s4, [r12]
.Lgk91_30:
.Lgk91_31:
	vmul.f32 s16, s16, s8
.Lgk91_32:
.Lgk91_33:
.Lgk91_34:
	vmul.f32 s20, s20, s12
.Lgk91_35:
	vadd.f32 s16, s16, s20
.Lgk91_36:
	add r12, r10, r4
	vstr s16, [r12]
.Lgk91_37:
.Lgk91_38:
	mov r0, r4
.Lgk91_39:
.Lgk91_40:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, r7, pc}
	.size gkfn_vector_rotate_around_y_bang, .-gkfn_vector_rotate_around_y_bang
	.ltorg

	.global gkfn_rotate_y_lt_vector_plusvector
	.type gkfn_rotate_y_lt_vector_plusvector, %function
gkfn_rotate_y_lt_vector_plusvector:
	push {lr}
.Lgk92_0:
.Lgk92_1:
.Lgk92_2:
.Lgk92_3:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk92_4:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk92_5:
.Lgk92_6:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk92_7:
	vsub.f32 s12, s12, s8
.Lgk92_8:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk92_9:
.Lgk92_10:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk92_11:
	vsub.f32 s8, s8, s4
.Lgk92_12:
	vmov r0, s12
.Lgk92_13:
	vmov r1, s8
.Lgk92_14:
.Lgk92_15:
	add r12, r10, r3
	blx r12
.Lgk92_16:
.Lgk92_17:
.Lgk92_18:
.Lgk92_19:
	pop {pc}
	.size gkfn_rotate_y_lt_vector_plusvector, .-gkfn_rotate_y_lt_vector_plusvector
	.ltorg

	.global gkfn_vector_cvt_x2ew_x2es_bang
	.type gkfn_vector_cvt_x2ew_x2es_bang, %function
gkfn_vector_cvt_x2ew_x2es_bang:
	push {lr}
.Lgk93_0:
.Lgk93_1:
.Lgk93_2:
.Lgk93_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk93_4:
	vcvt.s32.f32 s12, s12
	vcvt.s32.f32 s13, s13
	vcvt.s32.f32 s14, s14
	vcvt.s32.f32 s15, s15
.Lgk93_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk93_6:
.Lgk93_7:
.Lgk93_8:
	pop {pc}
	.size gkfn_vector_cvt_x2ew_x2es_bang, .-gkfn_vector_cvt_x2ew_x2es_bang
	.ltorg

	.global gkfn_vector_cvt_x2es_x2ew_bang
	.type gkfn_vector_cvt_x2es_x2ew_bang, %function
gkfn_vector_cvt_x2es_x2ew_bang:
	push {lr}
.Lgk94_0:
.Lgk94_1:
.Lgk94_2:
.Lgk94_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk94_4:
	vcvt.f32.s32 s12, s12
	vcvt.f32.s32 s13, s13
	vcvt.f32.s32 s14, s14
	vcvt.f32.s32 s15, s15
.Lgk94_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk94_6:
.Lgk94_7:
.Lgk94_8:
	pop {pc}
	.size gkfn_vector_cvt_x2es_x2ew_bang, .-gkfn_vector_cvt_x2es_x2ew_bang
	.ltorg

	.global gkfn_rot_zxy_from_vector_bang
	.type gkfn_rot_zxy_from_vector_bang, %function
gkfn_rot_zxy_from_vector_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk95_0:
.Lgk95_1:
	mov r4, r0
.Lgk95_2:
	mov r5, r1
.Lgk95_3:
	add r12, r10, r5
	add r12, r12, #8
	vldr s20, [r12]
.Lgk95_4:
.Lgk95_5:
	add r12, r10, r5
	vldr s16, [r12]
.Lgk95_6:
.Lgk95_7:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk95_8:
	vmov r0, s16
.Lgk95_9:
	vmov r1, s20
.Lgk95_10:
.Lgk95_11:
	add r12, r10, r3
	blx r12
.Lgk95_12:
.Lgk95_13:
	vmov s12, r0
.Lgk95_14:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk95_15:
	ldr r12, =gk_static_61
	vldr s24, [r12]
.Lgk95_16:
	vsub.f32 s24, s24, s12
.Lgk95_17:
.Lgk95_18:
.Lgk95_19:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk95_20:
	vmov r0, s24
.Lgk95_21:
.Lgk95_22:
	add r12, r10, r3
	blx r12
.Lgk95_23:
.Lgk95_24:
	vmov s12, r0
.Lgk95_25:
	vmul.f32 s20, s20, s12
.Lgk95_26:
.Lgk95_27:
.Lgk95_28:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk95_29:
	vmov r0, s24
.Lgk95_30:
.Lgk95_31:
	add r12, r10, r3
	blx r12
.Lgk95_32:
.Lgk95_33:
	vmov s12, r0
.Lgk95_34:
	vmul.f32 s16, s16, s12
.Lgk95_35:
	vsub.f32 s20, s20, s16
.Lgk95_36:
.Lgk95_37:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk95_38:
	ldr r12, =gk_static_62
	vldr s12, [r12]
.Lgk95_39:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk95_40:
	vsub.f32 s12, s12, s8
.Lgk95_41:
	vmov r0, s12
.Lgk95_42:
	vmov r1, s20
.Lgk95_43:
.Lgk95_44:
	add r12, r10, r3
	blx r12
.Lgk95_45:
.Lgk95_46:
	vmov s12, r0
.Lgk95_47:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk95_48:
.Lgk95_49:
.Lgk95_50:
.Lgk95_51:
.Lgk95_52:
.Lgk95_53:
.Lgk95_54:
	ldr r12, =gk_static_63
	vldr s12, [r12]
.Lgk95_55:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk95_56:
	mov r0, r4
.Lgk95_57:
.Lgk95_58:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_rot_zxy_from_vector_bang, .-gkfn_rot_zxy_from_vector_bang
	.ltorg

	.global gkfn_rot_zyx_from_vector_bang
	.type gkfn_rot_zyx_from_vector_bang, %function
gkfn_rot_zyx_from_vector_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk96_0:
.Lgk96_1:
	mov r4, r0
.Lgk96_2:
	mov r5, r1
.Lgk96_3:
	add r12, r10, r5
	add r12, r12, #8
	vldr s20, [r12]
.Lgk96_4:
.Lgk96_5:
	ldr r12, =gk_static_64
	vldr s16, [r12]
.Lgk96_6:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk96_7:
	vsub.f32 s16, s16, s12
.Lgk96_8:
.Lgk96_9:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk96_10:
	vmov r0, s16
.Lgk96_11:
	vmov r1, s20
.Lgk96_12:
.Lgk96_13:
	add r12, r10, r3
	blx r12
.Lgk96_14:
.Lgk96_15:
	vmov s12, r0
.Lgk96_16:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk96_17:
	ldr r12, =gk_static_65
	vldr s24, [r12]
.Lgk96_18:
	vsub.f32 s24, s24, s12
.Lgk96_19:
.Lgk96_20:
.Lgk96_21:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk96_22:
	vmov r0, s24
.Lgk96_23:
.Lgk96_24:
	add r12, r10, r3
	blx r12
.Lgk96_25:
.Lgk96_26:
	vmov s12, r0
.Lgk96_27:
	vmul.f32 s20, s20, s12
.Lgk96_28:
.Lgk96_29:
.Lgk96_30:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk96_31:
	vmov r0, s24
.Lgk96_32:
.Lgk96_33:
	add r12, r10, r3
	blx r12
.Lgk96_34:
.Lgk96_35:
	vmov s12, r0
.Lgk96_36:
	vmul.f32 s16, s16, s12
.Lgk96_37:
	vsub.f32 s20, s20, s16
.Lgk96_38:
.Lgk96_39:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk96_40:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk96_41:
	vmov r0, s12
.Lgk96_42:
	vmov r1, s20
.Lgk96_43:
.Lgk96_44:
	add r12, r10, r3
	blx r12
.Lgk96_45:
.Lgk96_46:
	vmov s12, r0
.Lgk96_47:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk96_48:
.Lgk96_49:
.Lgk96_50:
.Lgk96_51:
.Lgk96_52:
.Lgk96_53:
.Lgk96_54:
	ldr r12, =gk_static_66
	vldr s12, [r12]
.Lgk96_55:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk96_56:
	mov r0, r4
.Lgk96_57:
.Lgk96_58:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_rot_zyx_from_vector_bang, .-gkfn_rot_zyx_from_vector_bang
	.ltorg

	.global gkfn_vector_lerp_bang
	.type gkfn_vector_lerp_bang, %function
gkfn_vector_lerp_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk97_0:
.Lgk97_1:
.Lgk97_2:
.Lgk97_3:
.Lgk97_4:
.Lgk97_5:
	ldr r12, =0xc2a0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk97_6:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk97_7:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk97_8:
	vmov s16, r3
	mov r12, #0
	vmov s17, r12
	vmov s18, r12
	vmov s19, r12
.Lgk97_9:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk97_10:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk97_11:
	vmov.f32 s3, s23
.Lgk97_12:
	vsub.f32 s4, s4, s8
	vsub.f32 s5, s5, s9
	vsub.f32 s6, s6, s10
	vsub.f32 s7, s7, s11
.Lgk97_13:
	vmov.f32 s12, s16
	vmov.f32 s13, s16
	vmov.f32 s14, s16
	vmov.f32 s15, s16
.Lgk97_14:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk97_15:
	vadd.f32 s12, s8, s4
	vadd.f32 s13, s9, s5
	vadd.f32 s14, s10, s6
	vadd.f32 s15, s11, s7
.Lgk97_16:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk97_17:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk97_18:
.Lgk97_19:
.Lgk97_20:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_lerp_bang, .-gkfn_vector_lerp_bang
	.ltorg

	.global gkfn_vector_lerp_clamp_bang
	.type gkfn_vector_lerp_clamp_bang, %function
gkfn_vector_lerp_clamp_bang:
	push {r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk98_0:
.Lgk98_1:
.Lgk98_2:
.Lgk98_3:
.Lgk98_4:
.Lgk98_5:
	ldr r12, =0xc2b0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk98_6:
	ldr r12, =gk_static_67
	vldr s8, [r12]
.Lgk98_7:
	vmov s4, r3
.Lgk98_8:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk98_14
.Lgk98_9:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk98_10:
.Lgk98_11:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk98_12:
	vmov r3, s12
.Lgk98_13:
	b .Lgk98_40
.Lgk98_14:
	vmov s8, r3
.Lgk98_15:
	ldr r12, =gk_static_68
	vldr s4, [r12]
.Lgk98_16:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk98_22
.Lgk98_17:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk98_18:
.Lgk98_19:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk98_20:
	vmov r3, s12
.Lgk98_21:
	b .Lgk98_40
.Lgk98_22:
	mov r8, r0
.Lgk98_23:
	vmov s16, r3
.Lgk98_24:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk98_25:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk98_26:
.Lgk98_27:
	vmov.f32 s16, s16
.Lgk98_28:
.Lgk98_29:
.Lgk98_30:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk98_31:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk98_32:
	vmov.f32 s3, s23
.Lgk98_33:
	vsub.f32 s4, s4, s8
	vsub.f32 s5, s5, s9
	vsub.f32 s6, s6, s10
	vsub.f32 s7, s7, s11
.Lgk98_34:
	vmov.f32 s12, s16
	vmov.f32 s13, s16
	vmov.f32 s14, s16
	vmov.f32 s15, s16
.Lgk98_35:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk98_36:
	vadd.f32 s12, s8, s4
	vadd.f32 s13, s9, s5
	vadd.f32 s14, s10, s6
	vadd.f32 s15, s11, s7
.Lgk98_37:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk98_38:
	add r12, r10, r8
	vstmia r12, {s0-s3}
.Lgk98_39:
.Lgk98_40:
.Lgk98_41:
.Lgk98_42:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_lerp_clamp_bang, .-gkfn_vector_lerp_clamp_bang
	.ltorg

	.global gkfn_vector4_lerp_bang
	.type gkfn_vector4_lerp_bang, %function
gkfn_vector4_lerp_bang:
	push {lr}
.Lgk99_0:
.Lgk99_1:
.Lgk99_2:
.Lgk99_3:
.Lgk99_4:
.Lgk99_5:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk99_6:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk99_7:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk99_8:
	vsub.f32 s8, s8, s12
	vsub.f32 s9, s9, s13
	vsub.f32 s10, s10, s14
	vsub.f32 s11, s11, s15
.Lgk99_9:
	vmov.f32 s4, s4
	vmov.f32 s5, s4
	vmov.f32 s6, s4
	vmov.f32 s7, s4
.Lgk99_10:
	vmul.f32 s8, s8, s4
	vmul.f32 s9, s9, s5
	vmul.f32 s10, s10, s6
	vmul.f32 s11, s11, s7
.Lgk99_11:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk99_12:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk99_13:
.Lgk99_14:
.Lgk99_15:
	pop {pc}
	.size gkfn_vector4_lerp_bang, .-gkfn_vector4_lerp_bang
	.ltorg

	.global gkfn_vector4_lerp_clamp_bang
	.type gkfn_vector4_lerp_clamp_bang, %function
gkfn_vector4_lerp_clamp_bang:
	push {r8, lr}
.Lgk100_0:
.Lgk100_1:
.Lgk100_2:
.Lgk100_3:
.Lgk100_4:
.Lgk100_5:
	ldr r12, =gk_static_69
	vldr s12, [r12]
.Lgk100_6:
	vmov s8, r3
.Lgk100_7:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk100_13
.Lgk100_8:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk100_9:
.Lgk100_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk100_11:
	vmov r3, s12
.Lgk100_12:
	b .Lgk100_35
.Lgk100_13:
	vmov s12, r3
.Lgk100_14:
	ldr r12, =gk_static_70
	vldr s8, [r12]
.Lgk100_15:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk100_21
.Lgk100_16:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk100_17:
.Lgk100_18:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk100_19:
	vmov r3, s12
.Lgk100_20:
	b .Lgk100_35
.Lgk100_21:
	mov r8, r0
.Lgk100_22:
	vmov s4, r3
.Lgk100_23:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk100_24:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk100_25:
.Lgk100_26:
	vmov.f32 s4, s4
.Lgk100_27:
.Lgk100_28:
.Lgk100_29:
	vsub.f32 s8, s8, s12
	vsub.f32 s9, s9, s13
	vsub.f32 s10, s10, s14
	vsub.f32 s11, s11, s15
.Lgk100_30:
	vmov.f32 s4, s4
	vmov.f32 s5, s4
	vmov.f32 s6, s4
	vmov.f32 s7, s4
.Lgk100_31:
	vmul.f32 s8, s8, s4
	vmul.f32 s9, s9, s5
	vmul.f32 s10, s10, s6
	vmul.f32 s11, s11, s7
.Lgk100_32:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk100_33:
	add r12, r10, r8
	vstmia r12, {s12-s15}
.Lgk100_34:
.Lgk100_35:
.Lgk100_36:
.Lgk100_37:
	pop {r8, pc}
	.size gkfn_vector4_lerp_clamp_bang, .-gkfn_vector4_lerp_clamp_bang
	.ltorg

	.global gkfn_vector_deg_lerp_clamp_bang
	.type gkfn_vector_deg_lerp_clamp_bang, %function
gkfn_vector_deg_lerp_clamp_bang:
	push {r4, r5, r6, r7, lr}
.Lgk101_0:
.Lgk101_1:
	mov r4, r0
.Lgk101_2:
	mov r6, r1
.Lgk101_3:
	mov r7, r2
.Lgk101_4:
	mov r5, r3
.Lgk101_5:
	ldr r12, =gk_static_71
	vldr s12, [r12]
.Lgk101_6:
	vmov s8, r5
.Lgk101_7:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk101_15
.Lgk101_8:
	mov r3, r4
.Lgk101_9:
	add r12, r10, r6
	vldmia r12, {s12-s15}
.Lgk101_10:
.Lgk101_11:
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk101_12:
.Lgk101_13:
	vmov r3, s12
.Lgk101_14:
	b .Lgk101_58
.Lgk101_15:
	vmov s12, r5
.Lgk101_16:
	ldr r12, =gk_static_72
	vldr s8, [r12]
.Lgk101_17:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk101_25
.Lgk101_18:
	mov r3, r4
.Lgk101_19:
	add r12, r10, r7
	vldmia r12, {s12-s15}
.Lgk101_20:
.Lgk101_21:
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk101_22:
.Lgk101_23:
	vmov r3, s12
.Lgk101_24:
	b .Lgk101_58
.Lgk101_25:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk101_26:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk101_27:
	add r12, r10, r7
	vldr s8, [r12]
.Lgk101_28:
	vmov r0, s12
.Lgk101_29:
	vmov r1, s8
.Lgk101_30:
	mov r2, r5
.Lgk101_31:
.Lgk101_32:
	add r12, r10, r3
	blx r12
.Lgk101_33:
.Lgk101_34:
	str r0, [r10, r4]
.Lgk101_35:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk101_36:
	add r12, r10, r6
	add r12, r12, #4
	vldr s12, [r12]
.Lgk101_37:
	add r12, r10, r7
	add r12, r12, #4
	vldr s8, [r12]
.Lgk101_38:
	vmov r0, s12
.Lgk101_39:
	vmov r1, s8
.Lgk101_40:
	mov r2, r5
.Lgk101_41:
.Lgk101_42:
	add r12, r10, r3
	blx r12
.Lgk101_43:
.Lgk101_44:
	add r12, r10, r4
	str r0, [r12, #4]
.Lgk101_45:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk101_46:
	add r12, r10, r6
	add r12, r12, #8
	vldr s12, [r12]
.Lgk101_47:
	add r12, r10, r7
	add r12, r12, #8
	vldr s8, [r12]
.Lgk101_48:
	vmov r0, s12
.Lgk101_49:
	vmov r1, s8
.Lgk101_50:
	mov r2, r5
.Lgk101_51:
.Lgk101_52:
	add r12, r10, r3
	blx r12
.Lgk101_53:
.Lgk101_54:
	add r12, r10, r4
	str r0, [r12, #8]
.Lgk101_55:
	ldr r12, =gk_static_73
	vldr s12, [r12]
.Lgk101_56:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk101_57:
	vmov r3, s12
.Lgk101_58:
	mov r0, r4
.Lgk101_59:
.Lgk101_60:
	pop {r4, r5, r6, r7, pc}
	.size gkfn_vector_deg_lerp_clamp_bang, .-gkfn_vector_deg_lerp_clamp_bang
	.ltorg

	.global gkfn_vector3s_copy_bang
	.type gkfn_vector3s_copy_bang, %function
gkfn_vector3s_copy_bang:
	push {lr}
.Lgk102_0:
.Lgk102_1:
.Lgk102_2:
.Lgk102_3:
	ldr r3, =0xc2c0
.Lgk102_4:
.Lgk102_5:
.Lgk102_6:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk102_7:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk102_8:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk102_9:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk102_10:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk102_11:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk102_12:
.Lgk102_13:
.Lgk102_14:
	pop {pc}
	.size gkfn_vector3s_copy_bang, .-gkfn_vector3s_copy_bang
	.ltorg

	.global gkfn_vector3s_plus_bang
	.type gkfn_vector3s_plus_bang, %function
gkfn_vector3s_plus_bang:
	push {lr}
.Lgk103_0:
.Lgk103_1:
.Lgk103_2:
.Lgk103_3:
.Lgk103_4:
	ldr r3, =0xc2e0
.Lgk103_5:
.Lgk103_6:
.Lgk103_7:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk103_8:
.Lgk103_9:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk103_10:
	vadd.f32 s12, s12, s8
.Lgk103_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk103_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk103_13:
.Lgk103_14:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk103_15:
	vadd.f32 s12, s12, s8
.Lgk103_16:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk103_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk103_18:
.Lgk103_19:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk103_20:
	vadd.f32 s12, s12, s8
.Lgk103_21:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk103_22:
.Lgk103_23:
.Lgk103_24:
	pop {pc}
	.size gkfn_vector3s_plus_bang, .-gkfn_vector3s_plus_bang
	.ltorg

	.global gkfn_vector3s_starfloat_bang
	.type gkfn_vector3s_starfloat_bang, %function
gkfn_vector3s_starfloat_bang:
	push {lr}
.Lgk104_0:
.Lgk104_1:
.Lgk104_2:
.Lgk104_3:
.Lgk104_4:
	ldr r3, =0xc300
.Lgk104_5:
.Lgk104_6:
.Lgk104_7:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk104_8:
.Lgk104_9:
	vmov s8, r2
.Lgk104_10:
	vmul.f32 s12, s12, s8
.Lgk104_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk104_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk104_13:
.Lgk104_14:
	vmov s8, r2
.Lgk104_15:
	vmul.f32 s12, s12, s8
.Lgk104_16:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk104_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk104_18:
.Lgk104_19:
	vmov s8, r2
.Lgk104_20:
	vmul.f32 s12, s12, s8
.Lgk104_21:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk104_22:
.Lgk104_23:
.Lgk104_24:
	pop {pc}
	.size gkfn_vector3s_starfloat_bang, .-gkfn_vector3s_starfloat_bang
	.ltorg

	.global gkfn_vector3s__bang
	.type gkfn_vector3s__bang, %function
gkfn_vector3s__bang:
	push {lr}
.Lgk105_0:
.Lgk105_1:
.Lgk105_2:
.Lgk105_3:
.Lgk105_4:
	ldr r3, =0xc320
.Lgk105_5:
.Lgk105_6:
.Lgk105_7:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk105_8:
.Lgk105_9:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk105_10:
	vsub.f32 s12, s12, s8
.Lgk105_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk105_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk105_13:
.Lgk105_14:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk105_15:
	vsub.f32 s12, s12, s8
.Lgk105_16:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk105_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk105_18:
.Lgk105_19:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk105_20:
	vsub.f32 s12, s12, s8
.Lgk105_21:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk105_22:
.Lgk105_23:
.Lgk105_24:
	pop {pc}
	.size gkfn_vector3s__bang, .-gkfn_vector3s__bang
	.ltorg

	.global gkfn_spheres_overlap_q
	.type gkfn_spheres_overlap_q, %function
gkfn_spheres_overlap_q:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk106_0:
.Lgk106_1:
.Lgk106_2:
.Lgk106_3:
	ldr r12, =0xc350
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk106_4:
	add r12, r10, r0
	vldmia r12, {s8-s11}
.Lgk106_5:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk106_6:
	vsub.f32 s20, s8, s4
	vsub.f32 s21, s9, s5
	vsub.f32 s22, s10, s6
	vsub.f32 s23, s11, s7
.Lgk106_7:
	vmov.f32 s0, s20
	vmov.f32 s1, s21
	vmov.f32 s2, s22
.Lgk106_8:
	vmul.f32 s20, s0, s0
	vmul.f32 s21, s1, s1
	vmul.f32 s22, s2, s2
	vmul.f32 s23, s3, s3
.Lgk106_9:
	vmov.f32 s0, s20
	vmov.f32 s1, s21
	vmov.f32 s2, s22
.Lgk106_10:
	vmov.f32 s4, s7
	vmov.f32 s5, s7
	vmov.f32 s6, s7
	vmov.f32 s7, s7
.Lgk106_11:
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk106_12:
	vmov.f32 s19, s7
.Lgk106_13:
	vmov.f32 s8, s19
	vmov.f32 s9, s19
	vmov.f32 s10, s19
	vmov.f32 s11, s19
.Lgk106_14:
	vmul.f32 s8, s16, s8
	vmul.f32 s9, s17, s9
	vmul.f32 s10, s18, s10
	vmul.f32 s11, s19, s11
.Lgk106_15:
	vmov.f32 s19, s11
.Lgk106_16:
	vmov.f32 s8, s1
	vmov.f32 s9, s1
	vmov.f32 s10, s1
	vmov.f32 s11, s1
.Lgk106_17:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk106_18:
	vmov.f32 s0, s8
.Lgk106_19:
	vmov.f32 s8, s2
	vmov.f32 s9, s2
	vmov.f32 s10, s2
	vmov.f32 s11, s2
.Lgk106_20:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk106_21:
	vmov.f32 s0, s8
.Lgk106_22:
	vmov.f32 s8, s19
	vmov.f32 s9, s19
	vmov.f32 s10, s19
	vmov.f32 s11, s19
.Lgk106_23:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk106_24:
	vmov.f32 s16, s8
.Lgk106_25:
	vmov.f32 s8, s16
.Lgk106_26:
	vmov.f32 s12, s0
.Lgk106_27:
	mov r0, r11
.Lgk106_28:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	blt .Lgk106_31
.Lgk106_29:
	add r0, r11, #8
.Lgk106_30:
.Lgk106_31:
.Lgk106_32:
.Lgk106_33:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_spheres_overlap_q, .-gkfn_spheres_overlap_q
	.ltorg

	.global gkfn_sphere_lt_vector_bang
	.type gkfn_sphere_lt_vector_bang, %function
gkfn_sphere_lt_vector_bang:
	push {lr}
.Lgk107_0:
.Lgk107_1:
.Lgk107_2:
.Lgk107_3:
	add r12, r10, r0
	add r12, r12, #12
	vldr s12, [r12]
.Lgk107_4:
.Lgk107_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk107_6:
.Lgk107_7:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk107_8:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk107_9:
.Lgk107_10:
.Lgk107_11:
.Lgk107_12:
	pop {pc}
	.size gkfn_sphere_lt_vector_bang, .-gkfn_sphere_lt_vector_bang
	.ltorg

	.global gkfn_sphere_lt_vector_plusr_bang
	.type gkfn_sphere_lt_vector_plusr_bang, %function
gkfn_sphere_lt_vector_plusr_bang:
	push {lr}
.Lgk108_0:
.Lgk108_1:
.Lgk108_2:
.Lgk108_3:
.Lgk108_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk108_5:
.Lgk108_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk108_7:
	add r12, r10, r0
	str r2, [r12, #12]
.Lgk108_8:
.Lgk108_9:
.Lgk108_10:
	pop {pc}
	.size gkfn_sphere_lt_vector_plusr_bang, .-gkfn_sphere_lt_vector_plusr_bang
	.ltorg

	.global gkfn_rand_vu_sphere_point_bang
	.type gkfn_rand_vu_sphere_point_bang, %function
gkfn_rand_vu_sphere_point_bang:
	push {r4, r5, r6, lr}
.Lgk109_0:
.Lgk109_1:
	mov r4, r0
.Lgk109_2:
	mov r5, r1
.Lgk109_3:
	mov r6, r4
.Lgk109_4:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk109_5:
	ldr r12, =gk_static_74
	vldr s12, [r12]
.Lgk109_6:
	ldr r12, =gk_static_75
	vldr s8, [r12]
.Lgk109_7:
	vmov r0, s12
.Lgk109_8:
	vmov r1, s8
.Lgk109_9:
.Lgk109_10:
	add r12, r10, r3
	blx r12
.Lgk109_11:
.Lgk109_12:
	str r0, [r10, r6]
.Lgk109_13:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk109_14:
	ldr r12, =gk_static_76
	vldr s12, [r12]
.Lgk109_15:
	ldr r12, =gk_static_77
	vldr s8, [r12]
.Lgk109_16:
	vmov r0, s12
.Lgk109_17:
	vmov r1, s8
.Lgk109_18:
.Lgk109_19:
	add r12, r10, r3
	blx r12
.Lgk109_20:
.Lgk109_21:
	add r12, r10, r6
	str r0, [r12, #4]
.Lgk109_22:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk109_23:
	ldr r12, =gk_static_78
	vldr s12, [r12]
.Lgk109_24:
	ldr r12, =gk_static_79
	vldr s8, [r12]
.Lgk109_25:
	vmov r0, s12
.Lgk109_26:
	vmov r1, s8
.Lgk109_27:
.Lgk109_28:
	add r12, r10, r3
	blx r12
.Lgk109_29:
.Lgk109_30:
	add r12, r10, r6
	str r0, [r12, #8]
.Lgk109_31:
	ldr r12, =gk_static_80
	vldr s12, [r12]
.Lgk109_32:
	add r12, r10, r6
	add r12, r12, #12
	vstr s12, [r12]
.Lgk109_33:
.Lgk109_34:
	ldr r12, =__gk_symoff_vector_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk109_35:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk109_36:
	ldr r12, =gk_static_81
	vldr s12, [r12]
.Lgk109_37:
	vmov r0, s12
.Lgk109_38:
	mov r1, r5
.Lgk109_39:
.Lgk109_40:
	add r12, r10, r3
	blx r12
.Lgk109_41:
	mov r1, r0
.Lgk109_42:
	mov r0, r4
.Lgk109_43:
.Lgk109_44:
.Lgk109_45:
	add r12, r10, r6
	blx r12
.Lgk109_46:
.Lgk109_47:
.Lgk109_48:
.Lgk109_49:
	pop {r4, r5, r6, pc}
	.size gkfn_rand_vu_sphere_point_bang, .-gkfn_rand_vu_sphere_point_bang
	.ltorg

	.global gkfn_matrix_identity_bang
	.type gkfn_matrix_identity_bang, %function
gkfn_matrix_identity_bang:
	push {lr}
.Lgk110_0:
.Lgk110_1:
.Lgk110_2:
	ldr r3, =0x0
.Lgk110_3:
.Lgk110_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk110_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk110_6:
	ldr r3, =0x0
.Lgk110_7:
.Lgk110_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk110_9:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk110_10:
	ldr r3, =0x0
.Lgk110_11:
.Lgk110_12:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk110_13:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk110_14:
	ldr r3, =0x0
.Lgk110_15:
.Lgk110_16:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk110_17:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk110_18:
	ldr r12, =gk_static_82
	vldr s12, [r12]
.Lgk110_19:
.Lgk110_20:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk110_21:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk110_22:
	add r12, r10, r0
	add r12, r12, #20
	vstr s12, [r12]
.Lgk110_23:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk110_24:
.Lgk110_25:
.Lgk110_26:
.Lgk110_27:
	pop {pc}
	.size gkfn_matrix_identity_bang, .-gkfn_matrix_identity_bang
	.ltorg

	.global gkfn_matrix_plus_bang
	.type gkfn_matrix_plus_bang, %function
gkfn_matrix_plus_bang:
	push {r4, r8, lr}
.Lgk111_0:
.Lgk111_1:
.Lgk111_2:
.Lgk111_3:
.Lgk111_4:
	ldr r3, =0x0
.Lgk111_5:
.Lgk111_6:
	b .Lgk111_31
.Lgk111_7:
	mov r8, r3
.Lgk111_8:
	lsl r8, r8, #2
.Lgk111_9:
.Lgk111_10:
	mov r4, r1
.Lgk111_11:
	add r8, r8, r4
.Lgk111_12:
	add r12, r10, r8
	vldr s12, [r12]
.Lgk111_13:
.Lgk111_14:
	mov r8, r3
.Lgk111_15:
	lsl r8, r8, #2
.Lgk111_16:
.Lgk111_17:
	mov r4, r2
.Lgk111_18:
	add r8, r8, r4
.Lgk111_19:
	add r12, r10, r8
	vldr s8, [r12]
.Lgk111_20:
	vadd.f32 s12, s12, s8
.Lgk111_21:
	mov r8, r3
.Lgk111_22:
	lsl r8, r8, #2
.Lgk111_23:
.Lgk111_24:
	mov r4, r0
.Lgk111_25:
	add r8, r8, r4
.Lgk111_26:
	add r12, r10, r8
	vstr s12, [r12]
.Lgk111_27:
.Lgk111_28:
	ldr r8, =0x1
.Lgk111_29:
	add r3, r3, r8
.Lgk111_30:
.Lgk111_31:
	ldr r8, =0x10
.Lgk111_32:
	cmp r3, r8
	blt .Lgk111_7
.Lgk111_33:
	mov r3, r11
.Lgk111_34:
.Lgk111_35:
.Lgk111_36:
.Lgk111_37:
	pop {r4, r8, pc}
	.size gkfn_matrix_plus_bang, .-gkfn_matrix_plus_bang
	.ltorg

	.global gkfn_matrix__bang
	.type gkfn_matrix__bang, %function
gkfn_matrix__bang:
	push {r4, r8, lr}
.Lgk112_0:
.Lgk112_1:
.Lgk112_2:
.Lgk112_3:
.Lgk112_4:
	ldr r3, =0x0
.Lgk112_5:
.Lgk112_6:
	b .Lgk112_31
.Lgk112_7:
	mov r8, r3
.Lgk112_8:
	lsl r8, r8, #2
.Lgk112_9:
.Lgk112_10:
	mov r4, r1
.Lgk112_11:
	add r8, r8, r4
.Lgk112_12:
	add r12, r10, r8
	vldr s12, [r12]
.Lgk112_13:
.Lgk112_14:
	mov r8, r3
.Lgk112_15:
	lsl r8, r8, #2
.Lgk112_16:
.Lgk112_17:
	mov r4, r2
.Lgk112_18:
	add r8, r8, r4
.Lgk112_19:
	add r12, r10, r8
	vldr s8, [r12]
.Lgk112_20:
	vsub.f32 s12, s12, s8
.Lgk112_21:
	mov r8, r3
.Lgk112_22:
	lsl r8, r8, #2
.Lgk112_23:
.Lgk112_24:
	mov r4, r0
.Lgk112_25:
	add r8, r8, r4
.Lgk112_26:
	add r12, r10, r8
	vstr s12, [r12]
.Lgk112_27:
.Lgk112_28:
	ldr r8, =0x1
.Lgk112_29:
	add r3, r3, r8
.Lgk112_30:
.Lgk112_31:
	ldr r8, =0x10
.Lgk112_32:
	cmp r3, r8
	blt .Lgk112_7
.Lgk112_33:
	mov r3, r11
.Lgk112_34:
.Lgk112_35:
.Lgk112_36:
.Lgk112_37:
	pop {r4, r8, pc}
	.size gkfn_matrix__bang, .-gkfn_matrix__bang
	.ltorg

	.global gkfn_matrixp_star_bang
	.type gkfn_matrixp_star_bang, %function
gkfn_matrixp_star_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk113_0:
.Lgk113_1:
	mov r4, r0
.Lgk113_2:
.Lgk113_3:
.Lgk113_4:
	mov r5, sp
	sub r5, r5, r10
.Lgk113_5:
.Lgk113_6:
	ldr r3, =0x0
.Lgk113_7:
.Lgk113_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk113_9:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk113_10:
	ldr r3, =0x0
.Lgk113_11:
.Lgk113_12:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk113_13:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk113_14:
	ldr r3, =0x0
.Lgk113_15:
.Lgk113_16:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk113_17:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk113_18:
	ldr r3, =0x0
.Lgk113_19:
.Lgk113_20:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk113_21:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk113_22:
.Lgk113_23:
.Lgk113_24:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk113_25:
	mov r0, r5
.Lgk113_26:
.Lgk113_27:
.Lgk113_28:
.Lgk113_29:
	add r12, r10, r3
	blx r12
.Lgk113_30:
.Lgk113_31:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk113_32:
.Lgk113_33:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk113_34:
	add r12, r10, r5
	add r12, r12, #16
	vldmia r12, {s12-s15}
.Lgk113_35:
.Lgk113_36:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk113_37:
	add r12, r10, r5
	add r12, r12, #32
	vldmia r12, {s12-s15}
.Lgk113_38:
.Lgk113_39:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk113_40:
	add r12, r10, r5
	add r12, r12, #48
	vldmia r12, {s12-s15}
.Lgk113_41:
.Lgk113_42:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk113_43:
.Lgk113_44:
	mov r0, r4
.Lgk113_45:
.Lgk113_46:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_matrixp_star_bang, .-gkfn_matrixp_star_bang
	.ltorg

	.global gkfn_vector_rotate_star_bang
	.type gkfn_vector_rotate_star_bang, %function
gkfn_vector_rotate_star_bang:
	push {lr}
	vpush {d8, d9}
.Lgk114_0:
.Lgk114_1:
.Lgk114_2:
.Lgk114_3:
.Lgk114_4:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk114_5:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk114_6:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s8-s11}
.Lgk114_7:
	vmov.f32 s4, s0
	vmov.f32 s5, s0
	vmov.f32 s6, s0
	vmov.f32 s7, s0
.Lgk114_8:
	vmul.f32 s12, s12, s4
	vmul.f32 s13, s13, s5
	vmul.f32 s14, s14, s6
	vmul.f32 s15, s15, s7
.Lgk114_9:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk114_10:
	vmov.f32 s16, s1
	vmov.f32 s17, s1
	vmov.f32 s18, s1
	vmov.f32 s19, s1
.Lgk114_11:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk114_12:
	vadd.f32 s12, s12, s16
	vadd.f32 s13, s13, s17
	vadd.f32 s14, s14, s18
	vadd.f32 s15, s15, s19
.Lgk114_13:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s8-s11}
.Lgk114_14:
	vmov.f32 s8, s2
	vmov.f32 s9, s2
	vmov.f32 s10, s2
	vmov.f32 s11, s2
.Lgk114_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk114_16:
	vadd.f32 s0, s12, s8
	vadd.f32 s1, s13, s9
	vadd.f32 s2, s14, s10
	vadd.f32 s3, s15, s11
.Lgk114_17:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk114_18:
.Lgk114_19:
.Lgk114_20:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_rotate_star_bang, .-gkfn_vector_rotate_star_bang
	.ltorg

	.global gkfn_vector3s_matrix_star_bang
	.type gkfn_vector3s_matrix_star_bang, %function
gkfn_vector3s_matrix_star_bang:
	push {r4, r5, lr}
	sub sp, sp, #16
.Lgk115_0:
.Lgk115_1:
	mov r4, r0
.Lgk115_2:
.Lgk115_3:
.Lgk115_4:
	mov r5, sp
	sub r5, r5, r10
.Lgk115_5:
.Lgk115_6:
	ldr r3, =0x0
.Lgk115_7:
.Lgk115_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk115_9:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk115_10:
.Lgk115_11:
.Lgk115_12:
	mov r3, r5
.Lgk115_13:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk115_14:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk115_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk115_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk115_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk115_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk115_19:
	ldr r12, =gk_static_83
	vldr s12, [r12]
.Lgk115_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk115_21:
.Lgk115_22:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk115_23:
	mov r0, r5
.Lgk115_24:
	mov r1, r5
.Lgk115_25:
.Lgk115_26:
.Lgk115_27:
	add r12, r10, r3
	blx r12
.Lgk115_28:
.Lgk115_29:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk115_30:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk115_31:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk115_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk115_33:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk115_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk115_35:
.Lgk115_36:
	mov r0, r4
.Lgk115_37:
.Lgk115_38:
	add sp, sp, #16
	pop {r4, r5, pc}
	.size gkfn_vector3s_matrix_star_bang, .-gkfn_vector3s_matrix_star_bang
	.ltorg

	.global gkfn_vector3s_rotate_star_bang
	.type gkfn_vector3s_rotate_star_bang, %function
gkfn_vector3s_rotate_star_bang:
	push {r4, r5, lr}
	sub sp, sp, #16
.Lgk116_0:
.Lgk116_1:
	mov r4, r0
.Lgk116_2:
.Lgk116_3:
.Lgk116_4:
	mov r5, sp
	sub r5, r5, r10
.Lgk116_5:
.Lgk116_6:
	ldr r3, =0x0
.Lgk116_7:
.Lgk116_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk116_9:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk116_10:
.Lgk116_11:
.Lgk116_12:
	mov r3, r5
.Lgk116_13:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk116_14:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk116_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk116_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk116_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk116_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk116_19:
	ldr r12, =gk_static_84
	vldr s12, [r12]
.Lgk116_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk116_21:
.Lgk116_22:
	ldr r12, =__gk_symoff_vector_rotate_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk116_23:
	mov r0, r5
.Lgk116_24:
	mov r1, r5
.Lgk116_25:
.Lgk116_26:
.Lgk116_27:
	add r12, r10, r3
	blx r12
.Lgk116_28:
.Lgk116_29:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk116_30:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk116_31:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk116_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk116_33:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk116_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk116_35:
.Lgk116_36:
	mov r0, r4
.Lgk116_37:
.Lgk116_38:
	add sp, sp, #16
	pop {r4, r5, pc}
	.size gkfn_vector3s_rotate_star_bang, .-gkfn_vector3s_rotate_star_bang
	.ltorg

	.global gkfn_matrix_inverse_of_rot_trans_bang
	.type gkfn_matrix_inverse_of_rot_trans_bang, %function
gkfn_matrix_inverse_of_rot_trans_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk117_0:
.Lgk117_1:
	mov r4, r0
.Lgk117_2:
	mov r5, r1
.Lgk117_3:
	ldr r12, =0xc360
	add r12, r12, r10
	vldmia r12, {s16-s19}
.Lgk117_4:
	ldr r12, =__gk_symoff_matrix_transpose_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk117_5:
	mov r0, r4
.Lgk117_6:
	mov r1, r5
.Lgk117_7:
.Lgk117_8:
	add r12, r10, r3
	blx r12
.Lgk117_9:
.Lgk117_10:
	add r12, r10, r4
	vldmia r12, {s8-s11}
.Lgk117_11:
	add r12, r10, r4
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk117_12:
	add r12, r10, r4
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk117_13:
	vsub.f32 s12, s8, s8
	vsub.f32 s13, s9, s9
	vsub.f32 s14, s10, s10
	vsub.f32 s15, s11, s11
.Lgk117_14:
	vmov.f32 s11, s15
.Lgk117_15:
	vsub.f32 s12, s4, s4
	vsub.f32 s13, s5, s5
	vsub.f32 s14, s6, s6
	vsub.f32 s15, s7, s7
.Lgk117_16:
	vmov.f32 s7, s15
.Lgk117_17:
	vsub.f32 s12, s0, s0
	vsub.f32 s13, s1, s1
	vsub.f32 s14, s2, s2
	vsub.f32 s15, s3, s3
.Lgk117_18:
	vmov.f32 s3, s15
.Lgk117_19:
	add r12, r10, r5
	add r12, r12, #48
	vldmia r12, {s20-s23}
.Lgk117_20:
	vmov.f32 s12, s20
	vmov.f32 s13, s20
	vmov.f32 s14, s20
	vmov.f32 s15, s20
.Lgk117_21:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk117_22:
	vmov.f32 s24, s21
	vmov.f32 s25, s21
	vmov.f32 s26, s21
	vmov.f32 s27, s21
.Lgk117_23:
	vmul.f32 s24, s4, s24
	vmul.f32 s25, s5, s25
	vmul.f32 s26, s6, s26
	vmul.f32 s27, s7, s27
.Lgk117_24:
	vadd.f32 s12, s12, s24
	vadd.f32 s13, s13, s25
	vadd.f32 s14, s14, s26
	vadd.f32 s15, s15, s27
.Lgk117_25:
	vmov.f32 s20, s22
	vmov.f32 s21, s22
	vmov.f32 s22, s22
	vmov.f32 s23, s22
.Lgk117_26:
	vmul.f32 s20, s0, s20
	vmul.f32 s21, s1, s21
	vmul.f32 s22, s2, s22
	vmul.f32 s23, s3, s23
.Lgk117_27:
	vadd.f32 s12, s12, s20
	vadd.f32 s13, s13, s21
	vadd.f32 s14, s14, s22
	vadd.f32 s15, s15, s23
.Lgk117_28:
	vsub.f32 s12, s16, s12
	vsub.f32 s13, s17, s13
	vsub.f32 s14, s18, s14
	vsub.f32 s15, s19, s15
.Lgk117_29:
	vmov.f32 s15, s19
.Lgk117_30:
	add r12, r10, r4
	vstmia r12, {s8-s11}
.Lgk117_31:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk117_32:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk117_33:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk117_34:
	mov r0, r4
.Lgk117_35:
.Lgk117_36:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_matrix_inverse_of_rot_trans_bang, .-gkfn_matrix_inverse_of_rot_trans_bang
	.ltorg

	.global gkfn_matrix_4x4_inverse_bang
	.type gkfn_matrix_4x4_inverse_bang, %function
gkfn_matrix_4x4_inverse_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #416
.Lgk118_0:
.Lgk118_1:
	str r0, [sp, #16]
.Lgk118_2:
.Lgk118_3:
	add r12, sp, #176
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #176
	vstmia r12, {s12-s15}
.Lgk118_4:
	add r12, sp, #192
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #192
	vstmia r12, {s12-s15}
.Lgk118_5:
	add r12, sp, #208
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #208
	vstmia r12, {s12-s15}
.Lgk118_6:
	add r12, sp, #224
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #224
	vstmia r12, {s12-s15}
.Lgk118_7:
	add r12, sp, #256
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #256
	vstmia r12, {s12-s15}
.Lgk118_8:
	add r12, sp, #272
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #272
	vstmia r12, {s12-s15}
.Lgk118_9:
	vldmia sp, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	vstmia sp, {s12-s15}
.Lgk118_10:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #48
	vstmia r12, {s12-s15}
.Lgk118_11:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk118_12:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #128
	vstmia r12, {s12-s15}
.Lgk118_13:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #80
	vstmia r12, {s12-s15}
.Lgk118_14:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk118_15:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk118_16:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk118_17:
	ldr r12, =0xc370
	add r12, r12, r10
	vldmia r12, {s12-s15}
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk118_18:
	add r12, r10, r1
	vldmia r12, {s12-s15}
	add r12, sp, #128
	vstmia r12, {s12-s15}
.Lgk118_19:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
	add r12, sp, #144
	vstmia r12, {s12-s15}
.Lgk118_20:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s12-s15}
	add r12, sp, #160
	vstmia r12, {s12-s15}
.Lgk118_21:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s12-s15}
	add r12, sp, #400
	vstmia r12, {s12-s15}
.Lgk118_22:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s12
	vmov.f32 s1, s12
	vmov.f32 s2, s12
	vmov.f32 s3, s12
.Lgk118_23:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s0
	vmul.f32 s9, s13, s1
	vmul.f32 s10, s14, s2
	vmul.f32 s11, s15, s3
	add r12, sp, #336
	vstmia r12, {s8-s11}
.Lgk118_24:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s13
	vmov.f32 s1, s13
	vmov.f32 s2, s13
	vmov.f32 s3, s13
.Lgk118_25:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s0
	vmul.f32 s9, s13, s1
	vmul.f32 s10, s14, s2
	vmul.f32 s11, s15, s3
	add r12, sp, #352
	vstmia r12, {s8-s11}
.Lgk118_26:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s14
	vmov.f32 s1, s14
	vmov.f32 s2, s14
	vmov.f32 s3, s14
.Lgk118_27:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s0
	vmul.f32 s9, s13, s1
	vmul.f32 s10, s14, s2
	vmul.f32 s11, s15, s3
	add r12, sp, #368
	vstmia r12, {s8-s11}
.Lgk118_28:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s12
	vmov.f32 s1, s12
	vmov.f32 s2, s12
	vmov.f32 s3, s12
.Lgk118_29:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s12, s8, s0
	vmul.f32 s13, s9, s1
	vmul.f32 s14, s10, s2
	vmul.f32 s15, s11, s3
.Lgk118_30:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s0, s9
	vmov.f32 s1, s9
	vmov.f32 s2, s9
	vmov.f32 s3, s9
.Lgk118_31:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk118_32:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s16, s10
	vmov.f32 s17, s10
	vmov.f32 s18, s10
	vmov.f32 s19, s10
.Lgk118_33:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk118_34:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s20, s8
	vmov.f32 s21, s8
	vmov.f32 s22, s8
	vmov.f32 s23, s8
.Lgk118_35:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s20, s8, s20
	vmul.f32 s21, s9, s21
	vmul.f32 s22, s10, s22
	vmul.f32 s23, s11, s23
.Lgk118_36:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s24, s9
	vmov.f32 s25, s9
	vmov.f32 s26, s9
	vmov.f32 s27, s9
.Lgk118_37:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s24, s8, s24
	vmul.f32 s25, s9, s25
	vmul.f32 s26, s10, s26
	vmul.f32 s27, s11, s27
.Lgk118_38:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s28, s10
	vmov.f32 s29, s10
	vmov.f32 s30, s10
	vmov.f32 s31, s10
.Lgk118_39:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s28, s8, s28
	vmul.f32 s29, s9, s29
	vmul.f32 s30, s10, s30
	vmul.f32 s31, s11, s31
.Lgk118_40:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
	add r12, sp, #384
	vstmia r12, {s4-s7}
.Lgk118_41:
	add r12, sp, #336
	vldmia r12, {s8-s11}
	add r12, sp, #384
	vldmia r12, {s4-s7}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
	add r12, sp, #384
	vstmia r12, {s4-s7}
.Lgk118_42:
	add r12, sp, #176
	vldmia r12, {s8-s11}
	add r12, sp, #384
	vldmia r12, {s4-s7}
	vmov.f32 s9, s5
	add r12, sp, #176
	vstmia r12, {s8-s11}
.Lgk118_43:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk118_44:
	vmul.f32 s4, s0, s4
	vmul.f32 s5, s1, s5
	vmul.f32 s6, s2, s6
	vmul.f32 s7, s3, s7
.Lgk118_45:
	add r12, sp, #192
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #192
	vstmia r12, {s8-s11}
.Lgk118_46:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk118_47:
	add r12, sp, #368
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk118_48:
	add r12, sp, #208
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #208
	vstmia r12, {s8-s11}
.Lgk118_49:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk118_50:
	vmul.f32 s4, s24, s4
	vmul.f32 s5, s25, s5
	vmul.f32 s6, s26, s6
	vmul.f32 s7, s27, s7
	b .Lgkpool_1
	.ltorg
.Lgkpool_1:
.Lgk118_51:
	add r12, sp, #224
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #224
	vstmia r12, {s8-s11}
.Lgk118_52:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk118_53:
	add r12, sp, #352
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk118_54:
	add r12, sp, #256
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #256
	vstmia r12, {s8-s11}
.Lgk118_55:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk118_56:
	add r12, sp, #336
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk118_57:
	add r12, sp, #272
	vldmia r12, {s8-s11}
	vmov.f32 s10, s6
	add r12, sp, #272
	vstmia r12, {s8-s11}
.Lgk118_58:
	add r12, sp, #176
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk118_59:
	add r12, sp, #192
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk118_60:
	vldmia sp, {s8-s11}
	vmov.f32 s8, s4
	vstmia sp, {s8-s11}
.Lgk118_61:
	add r12, sp, #32
	vldmia r12, {s8-s11}
	add r12, sp, #400
	vldmia r12, {s4-s7}
	vsub.f32 s4, s8, s4
	vsub.f32 s5, s9, s5
	vsub.f32 s6, s10, s6
	vsub.f32 s7, s11, s7
	add r12, sp, #400
	vstmia r12, {s4-s7}
.Lgk118_62:
	add r12, sp, #256
	vldmia r12, {s8-s11}
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk118_63:
	add r12, sp, #224
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk118_64:
	add r12, sp, #48
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #48
	vstmia r12, {s8-s11}
.Lgk118_65:
	add r12, sp, #272
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk118_66:
	add r12, sp, #208
	vldmia r12, {s8-s11}
	vsub.f32 s4, s8, s4
	vsub.f32 s5, s9, s5
	vsub.f32 s6, s10, s6
	vsub.f32 s7, s11, s7
.Lgk118_67:
	add r12, sp, #64
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #64
	vstmia r12, {s8-s11}
.Lgk118_68:
	vmov.f32 s4, s29
	vmov.f32 s5, s29
	vmov.f32 s6, s29
	vmov.f32 s7, s29
.Lgk118_69:
	vsub.f32 s4, s24, s4
	vsub.f32 s5, s25, s5
	vsub.f32 s6, s26, s6
	vsub.f32 s7, s27, s7
.Lgk118_70:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s10, s6
	add r12, sp, #128
	vstmia r12, {s8-s11}
.Lgk118_71:
	vmov.f32 s4, s22
	vmov.f32 s5, s22
	vmov.f32 s6, s22
	vmov.f32 s7, s22
.Lgk118_72:
	vsub.f32 s4, s28, s4
	vsub.f32 s5, s29, s5
	vsub.f32 s6, s30, s6
	vsub.f32 s7, s31, s7
.Lgk118_73:
	add r12, sp, #176
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #176
	vstmia r12, {s8-s11}
.Lgk118_74:
	vmov.f32 s4, s24
	vmov.f32 s5, s24
	vmov.f32 s6, s24
	vmov.f32 s7, s24
.Lgk118_75:
	vsub.f32 s4, s20, s4
	vsub.f32 s5, s21, s5
	vsub.f32 s6, s22, s6
	vsub.f32 s7, s23, s7
.Lgk118_76:
	add r12, sp, #224
	vldmia r12, {s8-s11}
	vmov.f32 s9, s5
	add r12, sp, #224
	vstmia r12, {s8-s11}
.Lgk118_77:
	vldmia sp, {s8-s11}
	add r12, sp, #48
	vldmia r12, {s20-s23}
	vsub.f32 s4, s8, s20
	vsub.f32 s5, s9, s21
	vsub.f32 s6, s10, s22
	vsub.f32 s7, s11, s23
.Lgk118_78:
	add r12, sp, #80
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #80
	vstmia r12, {s8-s11}
.Lgk118_79:
	vmov.f32 s4, s2
	vmov.f32 s5, s2
	vmov.f32 s6, s2
	vmov.f32 s7, s2
.Lgk118_80:
	vsub.f32 s4, s16, s4
	vsub.f32 s5, s17, s5
	vsub.f32 s6, s18, s6
	vsub.f32 s7, s19, s7
.Lgk118_81:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s9, s5
	add r12, sp, #144
	vstmia r12, {s8-s11}
.Lgk118_82:
	vmov.f32 s4, s16
	vmov.f32 s5, s16
	vmov.f32 s6, s16
	vmov.f32 s7, s16
.Lgk118_83:
	vsub.f32 s4, s12, s4
	vsub.f32 s5, s13, s5
	vsub.f32 s6, s14, s6
	vsub.f32 s7, s15, s7
.Lgk118_84:
	add r12, sp, #192
	vldmia r12, {s8-s11}
	vmov.f32 s10, s6
	add r12, sp, #192
	vstmia r12, {s8-s11}
.Lgk118_85:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk118_86:
	vsub.f32 s8, s0, s8
	vsub.f32 s9, s1, s9
	vsub.f32 s10, s2, s10
	vsub.f32 s11, s3, s11
.Lgk118_87:
	add r12, sp, #256
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #256
	vstmia r12, {s12-s15}
.Lgk118_88:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	add r12, sp, #80
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk118_89:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s12, s4
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk118_90:
	add r12, sp, #368
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk118_91:
	add r12, sp, #352
	vldmia r12, {s12-s15}
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk118_92:
	add r12, sp, #160
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #160
	vstmia r12, {s12-s15}
.Lgk118_93:
	add r12, sp, #336
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk118_94:
	add r12, sp, #368
	vldmia r12, {s12-s15}
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk118_95:
	add r12, sp, #208
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #208
	vstmia r12, {s12-s15}
.Lgk118_96:
	add r12, sp, #352
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk118_97:
	add r12, sp, #336
	vldmia r12, {s12-s15}
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk118_98:
	add r12, sp, #272
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #272
	vstmia r12, {s12-s15}
.Lgk118_99:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk118_100:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk118_101:
	vdiv.f32 s12, s8, s4
	vdiv.f32 s13, s9, s5
	vdiv.f32 s14, s10, s6
	vdiv.f32 s15, s11, s7
.Lgk118_102:
	add r12, sp, #240
	vldmia r12, {s8-s11}
	push {r0}
	vmov r0, s8
	vmov r12, s8
	eor r12, r12, r0
	vmov s8, r12
	pop {r0}
	push {r0}
	vmov r0, s9
	vmov r12, s9
	eor r12, r12, r0
	vmov s9, r12
	pop {r0}
	push {r0}
	vmov r0, s10
	vmov r12, s10
	eor r12, r12, r0
	vmov s10, r12
	pop {r0}
	push {r0}
	vmov r0, s11
	vmov r12, s11
	eor r12, r12, r0
	vmov s11, r12
	pop {r0}
	add r12, sp, #240
	vstmia r12, {s8-s11}
.Lgk118_103:
	add r12, sp, #288
	vldmia r12, {s8-s11}
	push {r0}
	vmov r0, s8
	vmov r12, s8
	eor r12, r12, r0
	vmov s8, r12
	pop {r0}
	push {r0}
	vmov r0, s9
	vmov r12, s9
	eor r12, r12, r0
	vmov s9, r12
	pop {r0}
	push {r0}
	vmov r0, s10
	vmov r12, s10
	eor r12, r12, r0
	vmov s10, r12
	pop {r0}
	push {r0}
	vmov r0, s11
	vmov r12, s11
	eor r12, r12, r0
	vmov s11, r12
	pop {r0}
	add r12, sp, #288
	vstmia r12, {s8-s11}
.Lgk118_104:
	add r12, sp, #304
	vldmia r12, {s8-s11}
	push {r0}
	vmov r0, s8
	vmov r12, s8
	eor r12, r12, r0
	vmov s8, r12
	pop {r0}
	push {r0}
	vmov r0, s9
	vmov r12, s9
	eor r12, r12, r0
	vmov s9, r12
	pop {r0}
	push {r0}
	vmov r0, s10
	vmov r12, s10
	eor r12, r12, r0
	vmov s10, r12
	pop {r0}
	push {r0}
	vmov r0, s11
	vmov r12, s11
	eor r12, r12, r0
	vmov s11, r12
	pop {r0}
	add r12, sp, #304
	vstmia r12, {s8-s11}
.Lgk118_105:
	add r12, sp, #32
	vldmia r12, {s8-s11}
	add r12, sp, #320
	vldmia r12, {s0-s3}
	vmov.f32 s3, s11
	add r12, sp, #320
	vstmia r12, {s0-s3}
.Lgk118_106:
.Lgk118_107:
	add r12, sp, #32
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk118_108:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmov.f32 s12, s4
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk118_109:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk118_110:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk118_111:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk118_112:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk118_113:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_114:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk118_115:
	add r12, sp, #176
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk118_116:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_117:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk118_118:
	add r12, sp, #224
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk118_119:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_120:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk118_121:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk118_122:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_123:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk118_124:
	add r12, sp, #192
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk118_125:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_126:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk118_127:
	add r12, sp, #256
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk118_128:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_129:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk118_130:
	add r12, sp, #160
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk118_131:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_132:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk118_133:
	add r12, sp, #208
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk118_134:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_135:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk118_136:
	add r12, sp, #272
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk118_137:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk118_138:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk118_139:
	add r12, sp, #400
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk118_140:
	add r12, sp, #240
	vldmia r12, {s8-s11}
	vmul.f32 s12, s8, s4
	vmul.f32 s13, s9, s5
	vmul.f32 s14, s10, s6
	vmul.f32 s15, s11, s7
.Lgk118_141:
	ldr r3, [sp, #16]
	add r12, sp, #240
	vldmia r12, {s8-s11}
	add r12, r10, r3
	vstmia r12, {s8-s11}
.Lgk118_142:
	add r12, sp, #400
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk118_143:
	add r12, sp, #288
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk118_144:
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
.Lgk118_145:
	ldr r3, [sp, #16]
	add r12, sp, #288
	vldmia r12, {s8-s11}
	add r12, r10, r3
	add r12, r12, #16
	vstmia r12, {s8-s11}
.Lgk118_146:
	add r12, sp, #400
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk118_147:
	add r12, sp, #304
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk118_148:
	vadd.f32 s4, s12, s4
	vadd.f32 s5, s13, s5
	vadd.f32 s6, s14, s6
	vadd.f32 s7, s15, s7
.Lgk118_149:
	add r12, sp, #320
	vldmia r12, {s12-s15}
	vmov.f32 s12, s4
	vmov.f32 s13, s5
	vmov.f32 s14, s6
	add r12, sp, #320
	vstmia r12, {s12-s15}
	b .Lgkpool_2
	.ltorg
.Lgkpool_2:
.Lgk118_150:
	ldr r3, [sp, #16]
	add r12, sp, #304
	vldmia r12, {s12-s15}
	add r12, r10, r3
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk118_151:
	ldr r3, [sp, #16]
	add r12, sp, #320
	vldmia r12, {s12-s15}
	add r12, r10, r3
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk118_152:
	ldr r0, [sp, #16]
.Lgk118_153:
.Lgk118_154:
	add sp, sp, #416
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_4x4_inverse_bang, .-gkfn_matrix_4x4_inverse_bang
	.ltorg

	.global gkfn_matrix_translate_bang
	.type gkfn_matrix_translate_bang, %function
gkfn_matrix_translate_bang:
	push {r4, r5, lr}
.Lgk119_0:
.Lgk119_1:
	mov r4, r0
.Lgk119_2:
	mov r5, r1
.Lgk119_3:
	ldr r12, =__gk_symoff_matrix_identity_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk119_4:
	mov r0, r4
.Lgk119_5:
.Lgk119_6:
	add r12, r10, r3
	blx r12
.Lgk119_7:
.Lgk119_8:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk119_9:
	add r12, r10, r4
	add r12, r12, #48
	vstr s12, [r12]
.Lgk119_10:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk119_11:
	add r12, r10, r4
	add r12, r12, #52
	vstr s12, [r12]
.Lgk119_12:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk119_13:
	add r12, r10, r4
	add r12, r12, #56
	vstr s12, [r12]
.Lgk119_14:
	mov r0, r4
.Lgk119_15:
.Lgk119_16:
	pop {r4, r5, pc}
	.size gkfn_matrix_translate_bang, .-gkfn_matrix_translate_bang
	.ltorg

	.global gkfn_matrix_translate_plus_bang
	.type gkfn_matrix_translate_plus_bang, %function
gkfn_matrix_translate_plus_bang:
	push {lr}
.Lgk120_0:
.Lgk120_1:
.Lgk120_2:
.Lgk120_3:
.Lgk120_4:
	add r12, r10, r1
	add r12, r12, #48
	vldr s12, [r12]
.Lgk120_5:
.Lgk120_6:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk120_7:
	vadd.f32 s12, s12, s8
.Lgk120_8:
	add r12, r10, r0
	add r12, r12, #48
	vstr s12, [r12]
.Lgk120_9:
	add r12, r10, r1
	add r12, r12, #52
	vldr s12, [r12]
.Lgk120_10:
.Lgk120_11:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk120_12:
	vadd.f32 s12, s12, s8
.Lgk120_13:
	add r12, r10, r0
	add r12, r12, #52
	vstr s12, [r12]
.Lgk120_14:
	add r12, r10, r1
	add r12, r12, #56
	vldr s12, [r12]
.Lgk120_15:
.Lgk120_16:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk120_17:
	vadd.f32 s12, s12, s8
.Lgk120_18:
	add r12, r10, r0
	add r12, r12, #56
	vstr s12, [r12]
.Lgk120_19:
	cmp r0, r1
	beq .Lgk120_31
.Lgk120_20:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk120_21:
.Lgk120_22:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk120_23:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
.Lgk120_24:
.Lgk120_25:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk120_26:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s12-s15}
.Lgk120_27:
.Lgk120_28:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk120_29:
.Lgk120_30:
	b .Lgk120_32
.Lgk120_31:
	vmov s12, r11
.Lgk120_32:
.Lgk120_33:
.Lgk120_34:
	pop {pc}
	.size gkfn_matrix_translate_plus_bang, .-gkfn_matrix_translate_plus_bang
	.ltorg

	.global gkfn_matrix_scale_bang
	.type gkfn_matrix_scale_bang, %function
gkfn_matrix_scale_bang:
	push {lr}
.Lgk121_0:
.Lgk121_1:
.Lgk121_2:
.Lgk121_3:
	ldr r3, =0x0
.Lgk121_4:
.Lgk121_5:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk121_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk121_7:
	ldr r3, =0x0
.Lgk121_8:
.Lgk121_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk121_10:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk121_11:
	ldr r3, =0x0
.Lgk121_12:
.Lgk121_13:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk121_14:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk121_15:
	ldr r3, =0x0
.Lgk121_16:
.Lgk121_17:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk121_18:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk121_19:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk121_20:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk121_21:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk121_22:
	add r12, r10, r0
	add r12, r12, #20
	vstr s12, [r12]
.Lgk121_23:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk121_24:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk121_25:
	ldr r12, =gk_static_85
	vldr s12, [r12]
.Lgk121_26:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk121_27:
.Lgk121_28:
.Lgk121_29:
	pop {pc}
	.size gkfn_matrix_scale_bang, .-gkfn_matrix_scale_bang
	.ltorg

	.global gkfn_scale_matrix_bang
	.type gkfn_scale_matrix_bang, %function
gkfn_scale_matrix_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk122_0:
.Lgk122_1:
.Lgk122_2:
.Lgk122_3:
.Lgk122_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk122_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk122_6:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk122_7:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk122_8:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s16-s19}
.Lgk122_9:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk122_10:
	vmul.f32 s8, s8, s20
	vmul.f32 s9, s9, s21
	vmul.f32 s10, s10, s22
	vmul.f32 s11, s11, s23
.Lgk122_11:
	vmov.f32 s20, s13
	vmov.f32 s21, s13
	vmov.f32 s22, s13
	vmov.f32 s23, s13
.Lgk122_12:
	vmul.f32 s4, s4, s20
	vmul.f32 s5, s5, s21
	vmul.f32 s6, s6, s22
	vmul.f32 s7, s7, s23
.Lgk122_13:
	vmov.f32 s20, s14
	vmov.f32 s21, s14
	vmov.f32 s22, s14
	vmov.f32 s23, s14
.Lgk122_14:
	vmul.f32 s0, s0, s20
	vmul.f32 s1, s1, s21
	vmul.f32 s2, s2, s22
	vmul.f32 s3, s3, s23
.Lgk122_15:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk122_16:
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk122_17:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk122_18:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk122_19:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk122_20:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s16-s19}
.Lgk122_21:
.Lgk122_22:
.Lgk122_23:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_scale_matrix_bang, .-gkfn_scale_matrix_bang
	.ltorg

	.global gkfn_matrix_inv_scale_bang
	.type gkfn_matrix_inv_scale_bang, %function
gkfn_matrix_inv_scale_bang:
	push {r8, lr}
.Lgk123_0:
.Lgk123_1:
.Lgk123_2:
.Lgk123_3:
	ldr r3, =0x0
.Lgk123_4:
.Lgk123_5:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk123_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk123_7:
	ldr r3, =0x0
.Lgk123_8:
.Lgk123_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk123_10:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk123_11:
	ldr r3, =0x0
.Lgk123_12:
.Lgk123_13:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk123_14:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk123_15:
	ldr r3, =0x0
.Lgk123_16:
.Lgk123_17:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk123_18:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk123_19:
	ldr r12, =gk_static_86
	vldr s12, [r12]
.Lgk123_20:
	add r12, r10, r1
	vldr s8, [r12]
.Lgk123_21:
	ldr r12, =gk_static_87
	vldr s4, [r12]
.Lgk123_22:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk123_26
.Lgk123_23:
.Lgk123_24:
	vdiv.f32 s12, s12, s8
.Lgk123_25:
	b .Lgk123_35
.Lgk123_26:
	ldr r3, =0x7f7fffff
.Lgk123_27:
	ldr r2, =0x80000000
.Lgk123_28:
	vmov r8, s12
.Lgk123_29:
	and r8, r8, r2
.Lgk123_30:
	eor r3, r3, r8
.Lgk123_31:
	vmov r8, s8
.Lgk123_32:
	and r8, r8, r2
.Lgk123_33:
	eor r3, r3, r8
.Lgk123_34:
	vmov s12, r3
.Lgk123_35:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk123_36:
	ldr r12, =gk_static_88
	vldr s12, [r12]
.Lgk123_37:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk123_38:
	ldr r12, =gk_static_89
	vldr s4, [r12]
.Lgk123_39:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk123_43
.Lgk123_40:
.Lgk123_41:
	vdiv.f32 s12, s12, s8
.Lgk123_42:
	b .Lgk123_52
.Lgk123_43:
	ldr r3, =0x7f7fffff
.Lgk123_44:
	ldr r2, =0x80000000
.Lgk123_45:
	vmov r8, s12
.Lgk123_46:
	and r8, r8, r2
.Lgk123_47:
	eor r3, r3, r8
.Lgk123_48:
	vmov r8, s8
.Lgk123_49:
	and r8, r8, r2
.Lgk123_50:
	eor r3, r3, r8
.Lgk123_51:
	vmov s12, r3
.Lgk123_52:
	add r12, r10, r0
	add r12, r12, #20
	vstr s12, [r12]
.Lgk123_53:
	ldr r12, =gk_static_90
	vldr s12, [r12]
.Lgk123_54:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk123_55:
	ldr r12, =gk_static_91
	vldr s4, [r12]
.Lgk123_56:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk123_60
.Lgk123_57:
.Lgk123_58:
	vdiv.f32 s12, s12, s8
.Lgk123_59:
	b .Lgk123_69
.Lgk123_60:
	ldr r3, =0x7f7fffff
.Lgk123_61:
	ldr r2, =0x80000000
.Lgk123_62:
	vmov r1, s12
.Lgk123_63:
	and r1, r1, r2
.Lgk123_64:
	eor r3, r3, r1
.Lgk123_65:
	vmov r1, s8
.Lgk123_66:
	and r1, r1, r2
.Lgk123_67:
	eor r3, r3, r1
.Lgk123_68:
	vmov s12, r3
.Lgk123_69:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk123_70:
	ldr r12, =gk_static_92
	vldr s12, [r12]
.Lgk123_71:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk123_72:
.Lgk123_73:
.Lgk123_74:
	pop {r8, pc}
	.size gkfn_matrix_inv_scale_bang, .-gkfn_matrix_inv_scale_bang
	.ltorg

	.global gkfn_column_scale_matrix_bang
	.type gkfn_column_scale_matrix_bang, %function
gkfn_column_scale_matrix_bang:
	push {lr}
	vpush {d8, d9}
.Lgk124_0:
.Lgk124_1:
.Lgk124_2:
.Lgk124_3:
.Lgk124_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk124_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk124_6:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk124_7:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk124_8:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s16-s19}
.Lgk124_9:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk124_10:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk124_11:
	vmul.f32 s0, s0, s12
	vmul.f32 s1, s1, s13
	vmul.f32 s2, s2, s14
	vmul.f32 s3, s3, s15
.Lgk124_12:
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk124_13:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk124_14:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk124_15:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk124_16:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s16-s19}
.Lgk124_17:
.Lgk124_18:
.Lgk124_19:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_column_scale_matrix_bang, .-gkfn_column_scale_matrix_bang
	.ltorg

	.global gkfn_matrix_rotate_x_bang
	.type gkfn_matrix_rotate_x_bang, %function
gkfn_matrix_rotate_x_bang:
	push {r4, r5, r6, lr}
.Lgk125_0:
.Lgk125_1:
	mov r4, r0
.Lgk125_2:
	mov r5, r1
.Lgk125_3:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk125_4:
	mov r0, r5
.Lgk125_5:
.Lgk125_6:
	add r12, r10, r3
	blx r12
.Lgk125_7:
	mov r6, r0
.Lgk125_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk125_9:
	mov r0, r5
.Lgk125_10:
.Lgk125_11:
	add r12, r10, r3
	blx r12
.Lgk125_12:
.Lgk125_13:
	vmov s12, r6
.Lgk125_14:
	vmov s8, r0
.Lgk125_15:
	ldr r3, =0x0
.Lgk125_16:
.Lgk125_17:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk125_18:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk125_19:
	ldr r3, =0x0
.Lgk125_20:
.Lgk125_21:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk125_22:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk125_23:
	ldr r3, =0x0
.Lgk125_24:
.Lgk125_25:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk125_26:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk125_27:
	ldr r3, =0x0
.Lgk125_28:
.Lgk125_29:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk125_30:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s4-s7}
.Lgk125_31:
	ldr r12, =gk_static_93
	vldr s4, [r12]
.Lgk125_32:
	add r12, r10, r4
	vstr s4, [r12]
.Lgk125_33:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk125_34:
	add r12, r10, r4
	add r12, r12, #24
	vstr s12, [r12]
.Lgk125_35:
	ldr r12, =gk_static_94
	vldr s4, [r12]
.Lgk125_36:
	vsub.f32 s4, s4, s12
.Lgk125_37:
	add r12, r10, r4
	add r12, r12, #36
	vstr s4, [r12]
.Lgk125_38:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk125_39:
.Lgk125_40:
	ldr r12, =gk_static_95
	vldr s12, [r12]
.Lgk125_41:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk125_42:
	mov r0, r4
.Lgk125_43:
.Lgk125_44:
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_x_bang, .-gkfn_matrix_rotate_x_bang
	.ltorg

	.global gkfn_matrix_rotate_y_bang
	.type gkfn_matrix_rotate_y_bang, %function
gkfn_matrix_rotate_y_bang:
	push {r4, r5, r6, lr}
.Lgk126_0:
.Lgk126_1:
	mov r4, r0
.Lgk126_2:
	mov r5, r1
.Lgk126_3:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk126_4:
	mov r0, r5
.Lgk126_5:
.Lgk126_6:
	add r12, r10, r3
	blx r12
.Lgk126_7:
	mov r6, r0
.Lgk126_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk126_9:
	mov r0, r5
.Lgk126_10:
.Lgk126_11:
	add r12, r10, r3
	blx r12
.Lgk126_12:
.Lgk126_13:
	vmov s12, r6
.Lgk126_14:
	vmov s8, r0
.Lgk126_15:
	ldr r3, =0x0
.Lgk126_16:
.Lgk126_17:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk126_18:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk126_19:
	ldr r3, =0x0
.Lgk126_20:
.Lgk126_21:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk126_22:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk126_23:
	ldr r3, =0x0
.Lgk126_24:
.Lgk126_25:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk126_26:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk126_27:
	ldr r3, =0x0
.Lgk126_28:
.Lgk126_29:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk126_30:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s4-s7}
.Lgk126_31:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk126_32:
	ldr r12, =gk_static_96
	vldr s4, [r12]
.Lgk126_33:
	vsub.f32 s4, s4, s12
.Lgk126_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s4, [r12]
.Lgk126_35:
	ldr r12, =gk_static_97
	vldr s4, [r12]
.Lgk126_36:
	add r12, r10, r4
	add r12, r12, #20
	vstr s4, [r12]
.Lgk126_37:
	add r12, r10, r4
	add r12, r12, #32
	vstr s12, [r12]
.Lgk126_38:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk126_39:
.Lgk126_40:
	ldr r12, =gk_static_98
	vldr s12, [r12]
.Lgk126_41:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk126_42:
	mov r0, r4
.Lgk126_43:
.Lgk126_44:
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_y_bang, .-gkfn_matrix_rotate_y_bang
	.ltorg

	.global gkfn_matrix_rotate_z_bang
	.type gkfn_matrix_rotate_z_bang, %function
gkfn_matrix_rotate_z_bang:
	push {r4, r5, r6, lr}
.Lgk127_0:
.Lgk127_1:
	mov r4, r0
.Lgk127_2:
	mov r5, r1
.Lgk127_3:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk127_4:
	mov r0, r5
.Lgk127_5:
.Lgk127_6:
	add r12, r10, r3
	blx r12
.Lgk127_7:
	mov r6, r0
.Lgk127_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk127_9:
	mov r0, r5
.Lgk127_10:
.Lgk127_11:
	add r12, r10, r3
	blx r12
.Lgk127_12:
.Lgk127_13:
	vmov s12, r6
.Lgk127_14:
	vmov s8, r0
.Lgk127_15:
	ldr r3, =0x0
.Lgk127_16:
.Lgk127_17:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk127_18:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk127_19:
	ldr r3, =0x0
.Lgk127_20:
.Lgk127_21:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk127_22:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk127_23:
	ldr r3, =0x0
.Lgk127_24:
.Lgk127_25:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk127_26:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk127_27:
	ldr r3, =0x0
.Lgk127_28:
.Lgk127_29:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk127_30:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s4-s7}
.Lgk127_31:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk127_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk127_33:
	ldr r12, =gk_static_99
	vldr s4, [r12]
.Lgk127_34:
	vsub.f32 s4, s4, s12
.Lgk127_35:
	add r12, r10, r4
	add r12, r12, #16
	vstr s4, [r12]
.Lgk127_36:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk127_37:
.Lgk127_38:
	ldr r12, =gk_static_100
	vldr s12, [r12]
.Lgk127_39:
	add r12, r10, r4
	add r12, r12, #40
	vstr s12, [r12]
.Lgk127_40:
	ldr r12, =gk_static_101
	vldr s12, [r12]
.Lgk127_41:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk127_42:
	mov r0, r4
.Lgk127_43:
.Lgk127_44:
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_z_bang, .-gkfn_matrix_rotate_z_bang
	.ltorg

	.global gkfn_matrix_rotate_zyx_bang
	.type gkfn_matrix_rotate_zyx_bang, %function
gkfn_matrix_rotate_zyx_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk128_0:
.Lgk128_1:
	mov r4, r0
.Lgk128_2:
	mov r5, r1
.Lgk128_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk128_4:
.Lgk128_5:
	ldr r3, =0x0
.Lgk128_6:
.Lgk128_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk128_9:
	ldr r3, =0x0
.Lgk128_10:
.Lgk128_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk128_13:
	ldr r3, =0x0
.Lgk128_14:
.Lgk128_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk128_17:
	ldr r3, =0x0
.Lgk128_18:
.Lgk128_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk128_21:
.Lgk128_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk128_23:
.Lgk128_24:
	ldr r3, =0x0
.Lgk128_25:
.Lgk128_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk128_28:
	ldr r3, =0x0
.Lgk128_29:
.Lgk128_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk128_32:
	ldr r3, =0x0
.Lgk128_33:
.Lgk128_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk128_36:
	ldr r3, =0x0
.Lgk128_37:
.Lgk128_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk128_40:
.Lgk128_41:
.Lgk128_42:
.Lgk128_43:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk128_44:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk128_45:
	mov r0, r4
.Lgk128_46:
	vmov r1, s12
.Lgk128_47:
.Lgk128_48:
	add r12, r10, r3
	blx r12
.Lgk128_49:
.Lgk128_50:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk128_51:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk128_52:
	mov r0, r6
.Lgk128_53:
	vmov r1, s12
.Lgk128_54:
.Lgk128_55:
	add r12, r10, r3
	blx r12
.Lgk128_56:
.Lgk128_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk128_58:
	mov r0, r7
.Lgk128_59:
	mov r1, r6
.Lgk128_60:
	mov r2, r4
.Lgk128_61:
.Lgk128_62:
	add r12, r10, r3
	blx r12
.Lgk128_63:
.Lgk128_64:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk128_65:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk128_66:
	mov r0, r6
.Lgk128_67:
	vmov r1, s12
.Lgk128_68:
.Lgk128_69:
	add r12, r10, r3
	blx r12
.Lgk128_70:
.Lgk128_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk128_72:
	mov r0, r4
.Lgk128_73:
	mov r1, r6
.Lgk128_74:
	mov r2, r7
.Lgk128_75:
.Lgk128_76:
	add r12, r10, r3
	blx r12
.Lgk128_77:
.Lgk128_78:
.Lgk128_79:
	mov r0, r4
.Lgk128_80:
.Lgk128_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_zyx_bang, .-gkfn_matrix_rotate_zyx_bang
	.ltorg

	.global gkfn_matrix_rotate_xyz_bang
	.type gkfn_matrix_rotate_xyz_bang, %function
gkfn_matrix_rotate_xyz_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk129_0:
.Lgk129_1:
	mov r4, r0
.Lgk129_2:
	mov r5, r1
.Lgk129_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk129_4:
.Lgk129_5:
	ldr r3, =0x0
.Lgk129_6:
.Lgk129_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk129_9:
	ldr r3, =0x0
.Lgk129_10:
.Lgk129_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk129_13:
	ldr r3, =0x0
.Lgk129_14:
.Lgk129_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk129_17:
	ldr r3, =0x0
.Lgk129_18:
.Lgk129_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk129_21:
.Lgk129_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk129_23:
.Lgk129_24:
	ldr r3, =0x0
.Lgk129_25:
.Lgk129_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk129_28:
	ldr r3, =0x0
.Lgk129_29:
.Lgk129_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk129_32:
	ldr r3, =0x0
.Lgk129_33:
.Lgk129_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk129_36:
	ldr r3, =0x0
.Lgk129_37:
.Lgk129_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk129_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk129_40:
.Lgk129_41:
.Lgk129_42:
.Lgk129_43:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk129_44:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk129_45:
	mov r0, r4
.Lgk129_46:
	vmov r1, s12
.Lgk129_47:
.Lgk129_48:
	add r12, r10, r3
	blx r12
.Lgk129_49:
.Lgk129_50:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk129_51:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk129_52:
	mov r0, r6
.Lgk129_53:
	vmov r1, s12
.Lgk129_54:
.Lgk129_55:
	add r12, r10, r3
	blx r12
.Lgk129_56:
.Lgk129_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk129_58:
	mov r0, r7
.Lgk129_59:
	mov r1, r6
.Lgk129_60:
	mov r2, r4
.Lgk129_61:
.Lgk129_62:
	add r12, r10, r3
	blx r12
.Lgk129_63:
.Lgk129_64:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk129_65:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk129_66:
	mov r0, r6
.Lgk129_67:
	vmov r1, s12
.Lgk129_68:
.Lgk129_69:
	add r12, r10, r3
	blx r12
.Lgk129_70:
.Lgk129_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk129_72:
	mov r0, r4
.Lgk129_73:
	mov r1, r6
.Lgk129_74:
	mov r2, r7
.Lgk129_75:
.Lgk129_76:
	add r12, r10, r3
	blx r12
.Lgk129_77:
.Lgk129_78:
.Lgk129_79:
	mov r0, r4
.Lgk129_80:
.Lgk129_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_xyz_bang, .-gkfn_matrix_rotate_xyz_bang
	.ltorg

	.global gkfn_matrix_rotate_zxy_bang
	.type gkfn_matrix_rotate_zxy_bang, %function
gkfn_matrix_rotate_zxy_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk130_0:
.Lgk130_1:
	mov r4, r0
.Lgk130_2:
	mov r5, r1
.Lgk130_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk130_4:
.Lgk130_5:
	ldr r3, =0x0
.Lgk130_6:
.Lgk130_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk130_9:
	ldr r3, =0x0
.Lgk130_10:
.Lgk130_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk130_13:
	ldr r3, =0x0
.Lgk130_14:
.Lgk130_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk130_17:
	ldr r3, =0x0
.Lgk130_18:
.Lgk130_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk130_21:
.Lgk130_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk130_23:
.Lgk130_24:
	ldr r3, =0x0
.Lgk130_25:
.Lgk130_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk130_28:
	ldr r3, =0x0
.Lgk130_29:
.Lgk130_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk130_32:
	ldr r3, =0x0
.Lgk130_33:
.Lgk130_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk130_36:
	ldr r3, =0x0
.Lgk130_37:
.Lgk130_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk130_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk130_40:
.Lgk130_41:
.Lgk130_42:
.Lgk130_43:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk130_44:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk130_45:
	mov r0, r4
.Lgk130_46:
	vmov r1, s12
.Lgk130_47:
.Lgk130_48:
	add r12, r10, r3
	blx r12
.Lgk130_49:
.Lgk130_50:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk130_51:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk130_52:
	mov r0, r6
.Lgk130_53:
	vmov r1, s12
.Lgk130_54:
.Lgk130_55:
	add r12, r10, r3
	blx r12
.Lgk130_56:
.Lgk130_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk130_58:
	mov r0, r7
.Lgk130_59:
	mov r1, r6
.Lgk130_60:
	mov r2, r4
.Lgk130_61:
.Lgk130_62:
	add r12, r10, r3
	blx r12
.Lgk130_63:
.Lgk130_64:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk130_65:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk130_66:
	mov r0, r6
.Lgk130_67:
	vmov r1, s12
.Lgk130_68:
.Lgk130_69:
	add r12, r10, r3
	blx r12
.Lgk130_70:
.Lgk130_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk130_72:
	mov r0, r4
.Lgk130_73:
	mov r1, r6
.Lgk130_74:
	mov r2, r7
.Lgk130_75:
.Lgk130_76:
	add r12, r10, r3
	blx r12
.Lgk130_77:
.Lgk130_78:
.Lgk130_79:
	mov r0, r4
.Lgk130_80:
.Lgk130_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_zxy_bang, .-gkfn_matrix_rotate_zxy_bang
	.ltorg

	.global gkfn_matrix_rotate_yxz_bang
	.type gkfn_matrix_rotate_yxz_bang, %function
gkfn_matrix_rotate_yxz_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk131_0:
.Lgk131_1:
	mov r4, r0
.Lgk131_2:
	mov r5, r1
.Lgk131_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk131_4:
.Lgk131_5:
	ldr r3, =0x0
.Lgk131_6:
.Lgk131_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk131_9:
	ldr r3, =0x0
.Lgk131_10:
.Lgk131_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk131_13:
	ldr r3, =0x0
.Lgk131_14:
.Lgk131_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk131_17:
	ldr r3, =0x0
.Lgk131_18:
.Lgk131_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk131_21:
.Lgk131_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk131_23:
.Lgk131_24:
	ldr r3, =0x0
.Lgk131_25:
.Lgk131_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk131_28:
	ldr r3, =0x0
.Lgk131_29:
.Lgk131_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk131_32:
	ldr r3, =0x0
.Lgk131_33:
.Lgk131_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk131_36:
	ldr r3, =0x0
.Lgk131_37:
.Lgk131_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk131_40:
.Lgk131_41:
.Lgk131_42:
.Lgk131_43:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk131_44:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk131_45:
	mov r0, r4
.Lgk131_46:
	vmov r1, s12
.Lgk131_47:
.Lgk131_48:
	add r12, r10, r3
	blx r12
.Lgk131_49:
.Lgk131_50:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk131_51:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk131_52:
	mov r0, r6
.Lgk131_53:
	vmov r1, s12
.Lgk131_54:
.Lgk131_55:
	add r12, r10, r3
	blx r12
.Lgk131_56:
.Lgk131_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk131_58:
	mov r0, r7
.Lgk131_59:
	mov r1, r6
.Lgk131_60:
	mov r2, r4
.Lgk131_61:
.Lgk131_62:
	add r12, r10, r3
	blx r12
.Lgk131_63:
.Lgk131_64:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk131_65:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk131_66:
	mov r0, r6
.Lgk131_67:
	vmov r1, s12
.Lgk131_68:
.Lgk131_69:
	add r12, r10, r3
	blx r12
.Lgk131_70:
.Lgk131_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk131_72:
	mov r0, r4
.Lgk131_73:
	mov r1, r6
.Lgk131_74:
	mov r2, r7
.Lgk131_75:
.Lgk131_76:
	add r12, r10, r3
	blx r12
.Lgk131_77:
.Lgk131_78:
.Lgk131_79:
	mov r0, r4
.Lgk131_80:
.Lgk131_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_yxz_bang, .-gkfn_matrix_rotate_yxz_bang
	.ltorg

	.global gkfn_matrix_rotate_yzx_bang
	.type gkfn_matrix_rotate_yzx_bang, %function
gkfn_matrix_rotate_yzx_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk132_0:
.Lgk132_1:
	mov r4, r0
.Lgk132_2:
	mov r5, r1
.Lgk132_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk132_4:
.Lgk132_5:
	ldr r3, =0x0
.Lgk132_6:
.Lgk132_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk132_9:
	ldr r3, =0x0
.Lgk132_10:
.Lgk132_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk132_13:
	ldr r3, =0x0
.Lgk132_14:
.Lgk132_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk132_17:
	ldr r3, =0x0
.Lgk132_18:
.Lgk132_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk132_21:
.Lgk132_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk132_23:
.Lgk132_24:
	ldr r3, =0x0
.Lgk132_25:
.Lgk132_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk132_28:
	ldr r3, =0x0
.Lgk132_29:
.Lgk132_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk132_32:
	ldr r3, =0x0
.Lgk132_33:
.Lgk132_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk132_36:
	ldr r3, =0x0
.Lgk132_37:
.Lgk132_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk132_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk132_40:
.Lgk132_41:
.Lgk132_42:
.Lgk132_43:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk132_44:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk132_45:
	mov r0, r4
.Lgk132_46:
	vmov r1, s12
.Lgk132_47:
.Lgk132_48:
	add r12, r10, r3
	blx r12
.Lgk132_49:
.Lgk132_50:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk132_51:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk132_52:
	mov r0, r6
.Lgk132_53:
	vmov r1, s12
.Lgk132_54:
.Lgk132_55:
	add r12, r10, r3
	blx r12
.Lgk132_56:
.Lgk132_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk132_58:
	mov r0, r7
.Lgk132_59:
	mov r1, r6
.Lgk132_60:
	mov r2, r4
.Lgk132_61:
.Lgk132_62:
	add r12, r10, r3
	blx r12
.Lgk132_63:
.Lgk132_64:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk132_65:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk132_66:
	mov r0, r6
.Lgk132_67:
	vmov r1, s12
.Lgk132_68:
.Lgk132_69:
	add r12, r10, r3
	blx r12
.Lgk132_70:
.Lgk132_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk132_72:
	mov r0, r4
.Lgk132_73:
	mov r1, r6
.Lgk132_74:
	mov r2, r7
.Lgk132_75:
.Lgk132_76:
	add r12, r10, r3
	blx r12
.Lgk132_77:
.Lgk132_78:
.Lgk132_79:
	mov r0, r4
.Lgk132_80:
.Lgk132_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_yzx_bang, .-gkfn_matrix_rotate_yzx_bang
	.ltorg

	.global gkfn_matrix_rotate_yxy_bang
	.type gkfn_matrix_rotate_yxy_bang, %function
gkfn_matrix_rotate_yxy_bang:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #48
.Lgk133_0:
.Lgk133_1:
	mov r4, r0
.Lgk133_2:
.Lgk133_3:
	mov r2, sp
	sub r2, r2, r10
.Lgk133_4:
	add r5, sp, #16
	sub r5, r5, r10
.Lgk133_5:
	add r6, sp, #32
	sub r6, r6, r10
.Lgk133_6:
.Lgk133_7:
.Lgk133_8:
.Lgk133_9:
	mov r3, r2
.Lgk133_10:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk133_11:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk133_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk133_13:
.Lgk133_14:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk133_15:
	vsub.f32 s12, s12, s8
.Lgk133_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk133_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk133_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk133_19:
	ldr r12, =gk_static_102
	vldr s12, [r12]
.Lgk133_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk133_21:
.Lgk133_22:
	ldr r12, =__gk_symoff_vector_sincos_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk133_23:
	mov r0, r5
.Lgk133_24:
	mov r1, r6
.Lgk133_25:
.Lgk133_26:
.Lgk133_27:
	add r12, r10, r3
	blx r12
.Lgk133_28:
.Lgk133_29:
	add r12, r10, r6
	add r12, r12, #4
	vldr s12, [r12]
.Lgk133_30:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk133_31:
	add r12, r10, r6
	vldr s4, [r12]
.Lgk133_32:
	add r12, r10, r5
	vldr s0, [r12]
.Lgk133_33:
	add r12, r10, r6
	add r12, r12, #8
	vldr s16, [r12]
.Lgk133_34:
	add r12, r10, r5
	add r12, r12, #8
	vldr s20, [r12]
.Lgk133_35:
.Lgk133_36:
.Lgk133_37:
.Lgk133_38:
.Lgk133_39:
.Lgk133_40:
.Lgk133_41:
	vmov.f32 s24, s12
.Lgk133_42:
	vmul.f32 s24, s24, s16
.Lgk133_43:
.Lgk133_44:
	vmov.f32 s28, s8
.Lgk133_45:
	vmul.f32 s28, s28, s4
.Lgk133_46:
.Lgk133_47:
	vmul.f32 s28, s28, s20
.Lgk133_48:
	vsub.f32 s24, s24, s28
.Lgk133_49:
	add r12, r10, r4
	vstr s24, [r12]
.Lgk133_50:
	vmov.f32 s24, s8
.Lgk133_51:
	vmul.f32 s24, s24, s0
.Lgk133_52:
	add r12, r10, r4
	add r12, r12, #4
	vstr s24, [r12]
.Lgk133_53:
	vmov.f32 s24, s12
.Lgk133_54:
	vmul.f32 s24, s24, s20
.Lgk133_55:
.Lgk133_56:
	vmov.f32 s28, s8
.Lgk133_57:
	vmul.f32 s28, s28, s4
.Lgk133_58:
.Lgk133_59:
	vmul.f32 s28, s28, s16
.Lgk133_60:
	vadd.f32 s24, s24, s28
.Lgk133_61:
	ldr r12, =gk_static_103
	vldr s28, [r12]
.Lgk133_62:
	vsub.f32 s28, s28, s24
.Lgk133_63:
	add r12, r10, r4
	add r12, r12, #8
	vstr s28, [r12]
.Lgk133_64:
	ldr r12, =gk_static_104
	vldr s24, [r12]
.Lgk133_65:
	add r12, r10, r4
	add r12, r12, #12
	vstr s24, [r12]
.Lgk133_66:
	vmov.f32 s24, s0
.Lgk133_67:
	vmul.f32 s24, s24, s20
.Lgk133_68:
	add r12, r10, r4
	add r12, r12, #16
	vstr s24, [r12]
.Lgk133_69:
	add r12, r10, r4
	add r12, r12, #20
	vstr s4, [r12]
.Lgk133_70:
	vmov.f32 s24, s0
.Lgk133_71:
	vmul.f32 s24, s24, s16
.Lgk133_72:
	add r12, r10, r4
	add r12, r12, #24
	vstr s24, [r12]
.Lgk133_73:
	ldr r12, =gk_static_105
	vldr s24, [r12]
.Lgk133_74:
	add r12, r10, r4
	add r12, r12, #28
	vstr s24, [r12]
.Lgk133_75:
	vmov.f32 s24, s8
.Lgk133_76:
	vmul.f32 s24, s24, s16
.Lgk133_77:
.Lgk133_78:
	vmov.f32 s28, s12
.Lgk133_79:
	vmul.f32 s28, s28, s4
.Lgk133_80:
.Lgk133_81:
	vmul.f32 s28, s28, s20
.Lgk133_82:
	vadd.f32 s24, s24, s28
.Lgk133_83:
	add r12, r10, r4
	add r12, r12, #32
	vstr s24, [r12]
.Lgk133_84:
	vmov.f32 s24, s12
.Lgk133_85:
	vmul.f32 s24, s24, s0
.Lgk133_86:
	ldr r12, =gk_static_106
	vldr s0, [r12]
.Lgk133_87:
	vsub.f32 s0, s0, s24
.Lgk133_88:
	add r12, r10, r4
	add r12, r12, #36
	vstr s0, [r12]
.Lgk133_89:
.Lgk133_90:
	vmul.f32 s12, s12, s4
.Lgk133_91:
.Lgk133_92:
	vmul.f32 s12, s12, s16
.Lgk133_93:
.Lgk133_94:
.Lgk133_95:
	vmul.f32 s8, s8, s20
.Lgk133_96:
	vsub.f32 s12, s12, s8
.Lgk133_97:
	add r12, r10, r4
	add r12, r12, #40
	vstr s12, [r12]
.Lgk133_98:
.Lgk133_99:
.Lgk133_100:
	ldr r12, =gk_static_107
	vldr s12, [r12]
.Lgk133_101:
	add r12, r10, r4
	add r12, r12, #44
	vstr s12, [r12]
.Lgk133_102:
	ldr r12, =gk_static_108
	vldr s12, [r12]
.Lgk133_103:
	add r12, r10, r4
	add r12, r12, #48
	vstr s12, [r12]
.Lgk133_104:
	ldr r12, =gk_static_109
	vldr s12, [r12]
.Lgk133_105:
	add r12, r10, r4
	add r12, r12, #52
	vstr s12, [r12]
.Lgk133_106:
	ldr r12, =gk_static_110
	vldr s12, [r12]
.Lgk133_107:
	add r12, r10, r4
	add r12, r12, #56
	vstr s12, [r12]
.Lgk133_108:
	ldr r12, =gk_static_111
	vldr s12, [r12]
.Lgk133_109:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk133_110:
	mov r0, r4
.Lgk133_111:
.Lgk133_112:
	add sp, sp, #48
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_yxy_bang, .-gkfn_matrix_rotate_yxy_bang
	.ltorg

	.global gkfn_matrix_rotate_yx_bang
	.type gkfn_matrix_rotate_yx_bang, %function
gkfn_matrix_rotate_yx_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #64
.Lgk134_0:
.Lgk134_1:
	mov r4, r0
.Lgk134_2:
.Lgk134_3:
	mov r5, r2
.Lgk134_4:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk134_5:
	mov r0, r4
.Lgk134_6:
.Lgk134_7:
.Lgk134_8:
	add r12, r10, r3
	blx r12
.Lgk134_9:
.Lgk134_10:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk134_11:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk134_12:
	mov r0, sp
	sub r0, r0, r10
.Lgk134_13:
.Lgk134_14:
	ldr r2, =0x0
.Lgk134_15:
.Lgk134_16:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk134_17:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk134_18:
	ldr r2, =0x0
.Lgk134_19:
.Lgk134_20:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk134_21:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk134_22:
	ldr r2, =0x0
.Lgk134_23:
.Lgk134_24:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk134_25:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk134_26:
	ldr r2, =0x0
.Lgk134_27:
.Lgk134_28:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk134_29:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk134_30:
.Lgk134_31:
.Lgk134_32:
	mov r1, r5
.Lgk134_33:
.Lgk134_34:
	add r12, r10, r3
	blx r12
.Lgk134_35:
	mov r1, r0
.Lgk134_36:
	mov r0, r4
.Lgk134_37:
.Lgk134_38:
	mov r2, r4
.Lgk134_39:
.Lgk134_40:
	add r12, r10, r6
	blx r12
.Lgk134_41:
.Lgk134_42:
	mov r0, r4
.Lgk134_43:
.Lgk134_44:
	add sp, sp, #64
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_yx_bang, .-gkfn_matrix_rotate_yx_bang
	.ltorg

	.global gkfn_matrix_axis_sin_cos_vu_bang
	.type gkfn_matrix_axis_sin_cos_vu_bang, %function
gkfn_matrix_axis_sin_cos_vu_bang:
	push {lr}
.Lgk135_0:
.Lgk135_1:
.Lgk135_2:
.Lgk135_3:
.Lgk135_4:
.Lgk135_5:
	ldr r3, =0x0
.Lgk135_6:
.Lgk135_7:
	ldr r2, =0x0
.Lgk135_8:
	push {r0, r1, lr}
	mov r0, r3
	mov r1, r2
	bl __aeabi_idiv
	mov r12, r0
	pop {r0, r1, lr}
	mov r3, r12
.Lgk135_9:
.Lgk135_10:
.Lgk135_11:
	pop {pc}
	.size gkfn_matrix_axis_sin_cos_vu_bang, .-gkfn_matrix_axis_sin_cos_vu_bang
	.ltorg

	.global gkfn_matrix_axis_angle_bang
	.type gkfn_matrix_axis_angle_bang, %function
gkfn_matrix_axis_angle_bang:
	push {r4, r5, r6, r7, r8, lr}
.Lgk136_0:
.Lgk136_1:
	mov r5, r0
.Lgk136_2:
	mov r6, r1
.Lgk136_3:
	mov r7, r2
.Lgk136_4:
	ldr r12, =__gk_symoff_matrix_axis_sin_cos_bang
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk136_5:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk136_6:
	mov r0, r7
.Lgk136_7:
.Lgk136_8:
	add r12, r10, r3
	blx r12
.Lgk136_9:
	mov r8, r0
.Lgk136_10:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk136_11:
	mov r0, r7
.Lgk136_12:
.Lgk136_13:
	add r12, r10, r3
	blx r12
.Lgk136_14:
	mov r3, r0
.Lgk136_15:
	mov r0, r5
.Lgk136_16:
	mov r1, r6
.Lgk136_17:
	mov r2, r8
.Lgk136_18:
.Lgk136_19:
.Lgk136_20:
	add r12, r10, r4
	blx r12
.Lgk136_21:
.Lgk136_22:
.Lgk136_23:
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_matrix_axis_angle_bang, .-gkfn_matrix_axis_angle_bang
	.ltorg

	.global gkfn_matrix_lerp_bang
	.type gkfn_matrix_lerp_bang, %function
gkfn_matrix_lerp_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #80
.Lgk137_0:
.Lgk137_1:
	str r0, [sp, #16]
.Lgk137_2:
.Lgk137_3:
.Lgk137_4:
.Lgk137_5:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
	vstmia sp, {s12-s15}
.Lgk137_6:
	add r12, r10, r1
	vldmia r12, {s12-s15}
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk137_7:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk137_8:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk137_9:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s0-s3}
.Lgk137_10:
	add r12, r10, r2
	vldmia r12, {s16-s19}
.Lgk137_11:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s20-s23}
.Lgk137_12:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s24-s27}
.Lgk137_13:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s28-s31}
.Lgk137_14:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vsub.f32 s16, s16, s12
	vsub.f32 s17, s17, s13
	vsub.f32 s18, s18, s14
	vsub.f32 s19, s19, s15
.Lgk137_15:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vsub.f32 s20, s20, s12
	vsub.f32 s21, s21, s13
	vsub.f32 s22, s22, s14
	vsub.f32 s23, s23, s15
.Lgk137_16:
	vsub.f32 s24, s24, s4
	vsub.f32 s25, s25, s5
	vsub.f32 s26, s26, s6
	vsub.f32 s27, s27, s7
.Lgk137_17:
	vsub.f32 s28, s28, s0
	vsub.f32 s29, s29, s1
	vsub.f32 s30, s30, s2
	vsub.f32 s31, s31, s3
.Lgk137_18:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
	add r12, sp, #48
	vstmia r12, {s8-s11}
.Lgk137_19:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk137_20:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_21:
	vmul.f32 s20, s20, s8
	vmul.f32 s21, s21, s9
	vmul.f32 s22, s22, s10
	vmul.f32 s23, s23, s11
.Lgk137_22:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_23:
	vmul.f32 s24, s24, s8
	vmul.f32 s25, s25, s9
	vmul.f32 s26, s26, s10
	vmul.f32 s27, s27, s11
.Lgk137_24:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_25:
	vmul.f32 s28, s28, s8
	vmul.f32 s29, s29, s9
	vmul.f32 s30, s30, s10
	vmul.f32 s31, s31, s11
.Lgk137_26:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s16
	vadd.f32 s13, s13, s17
	vadd.f32 s14, s14, s18
	vadd.f32 s15, s15, s19
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk137_27:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s20
	vadd.f32 s13, s13, s21
	vadd.f32 s14, s14, s22
	vadd.f32 s15, s15, s23
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk137_28:
	vadd.f32 s4, s4, s24
	vadd.f32 s5, s5, s25
	vadd.f32 s6, s6, s26
	vadd.f32 s7, s7, s27
.Lgk137_29:
	vadd.f32 s0, s0, s28
	vadd.f32 s1, s1, s29
	vadd.f32 s2, s2, s30
	vadd.f32 s3, s3, s31
.Lgk137_30:
	ldr r3, [sp, #16]
	add r12, sp, #32
	vldmia r12, {s12-s15}
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk137_31:
	ldr r3, [sp, #16]
	add r12, sp, #64
	vldmia r12, {s12-s15}
	add r12, r10, r3
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk137_32:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk137_33:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk137_34:
	ldr r0, [sp, #16]
.Lgk137_35:
.Lgk137_36:
	add sp, sp, #80
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_lerp_bang, .-gkfn_matrix_lerp_bang
	.ltorg

	.global gkfn_matrix_3x3_determinant
	.type gkfn_matrix_3x3_determinant, %function
gkfn_matrix_3x3_determinant:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #72
.Lgk138_0:
.Lgk138_1:
	str r0, [sp, #8]
.Lgk138_2:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #16]
.Lgk138_3:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #32]
.Lgk138_4:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk138_5:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk138_6:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk138_7:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk138_8:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk138_9:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk138_10:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk138_11:
	vldr s12, [sp, #16]
	vmov.f32 s8, s12
	vstr s8, [sp, #24]
.Lgk138_12:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
	vstr s8, [sp, #48]
.Lgk138_13:
	vstr s4, [sp, #64]
.Lgk138_14:
.Lgk138_15:
.Lgk138_16:
.Lgk138_17:
.Lgk138_18:
.Lgk138_19:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #40]
.Lgk138_20:
	vldr s12, [sp, #24]
	vmov.f32 s8, s12
.Lgk138_21:
	vmul.f32 s8, s8, s16
.Lgk138_22:
.Lgk138_23:
	vldr s12, [sp, #40]
	vmul.f32 s8, s8, s12
.Lgk138_24:
.Lgk138_25:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
	vstr s4, [sp, #56]
.Lgk138_26:
	vldr s12, [sp, #56]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #56]
.Lgk138_27:
	vldr s12, [sp, #56]
	vmov.f32 s4, s12
.Lgk138_28:
	vmul.f32 s4, s4, s24
.Lgk138_29:
	vadd.f32 s8, s8, s4
.Lgk138_30:
.Lgk138_31:
	vldr s12, [sp, #64]
	vmov.f32 s4, s12
.Lgk138_32:
	vmul.f32 s4, s4, s0
.Lgk138_33:
.Lgk138_34:
	vmul.f32 s4, s4, s28
.Lgk138_35:
	vadd.f32 s8, s8, s4
.Lgk138_36:
.Lgk138_37:
	vldr s12, [sp, #24]
	vmov.f32 s4, s12
.Lgk138_38:
	vmul.f32 s4, s4, s20
.Lgk138_39:
.Lgk138_40:
	vmul.f32 s4, s4, s28
.Lgk138_41:
.Lgk138_42:
	vldr s12, [sp, #64]
	vmov.f32 s20, s12
.Lgk138_43:
	vmul.f32 s20, s20, s16
.Lgk138_44:
.Lgk138_45:
	vmul.f32 s20, s20, s24
.Lgk138_46:
	vadd.f32 s4, s4, s20
.Lgk138_47:
.Lgk138_48:
	vldr s12, [sp, #48]
	vmov.f32 s16, s12
.Lgk138_49:
	vmul.f32 s16, s16, s0
.Lgk138_50:
.Lgk138_51:
	vldr s12, [sp, #40]
	vmul.f32 s16, s16, s12
.Lgk138_52:
	vadd.f32 s4, s4, s16
.Lgk138_53:
	vsub.f32 s8, s8, s4
.Lgk138_54:
.Lgk138_55:
	vmov r0, s8
.Lgk138_56:
.Lgk138_57:
.Lgk138_58:
	add sp, sp, #72
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_3x3_determinant, .-gkfn_matrix_3x3_determinant
	.ltorg

	.global gkfn_matrix3_determinant
	.type gkfn_matrix3_determinant, %function
gkfn_matrix3_determinant:
	push {lr}
	vpush {d8, d9}
.Lgk139_0:
.Lgk139_1:
.Lgk139_2:
	add r12, r10, r0
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk139_3:
	add r12, r10, r0
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk139_4:
	add r12, r10, r0
	vldmia r12, {s8-s11}
.Lgk139_5:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk139_6:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s16, [sp, #8]
	vldr s17, [sp, #0]
	vldr s18, [sp, #4]
	vldr s19, [sp, #0]
	add sp, sp, #16
.Lgk139_7:
	vmul.f32 s12, s12, s16
	vmul.f32 s13, s13, s17
	vmul.f32 s14, s14, s18
	vmul.f32 s15, s15, s19
.Lgk139_8:
.Lgk139_9:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s0, [sp, #4]
	vldr s1, [sp, #8]
	vldr s2, [sp, #0]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk139_10:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s4, [sp, #8]
	vldr s5, [sp, #0]
	vldr s6, [sp, #4]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk139_11:
	vmul.f32 s0, s0, s4
	vmul.f32 s1, s1, s5
	vmul.f32 s2, s2, s6
	vmul.f32 s3, s3, s7
.Lgk139_12:
	vsub.f32 s0, s12, s0
	vsub.f32 s1, s13, s1
	vsub.f32 s2, s14, s2
	vsub.f32 s3, s15, s3
.Lgk139_13:
	vmov.f32 s12, s0
	vmov.f32 s13, s1
	vmov.f32 s14, s2
	vmov.f32 s15, s3
.Lgk139_14:
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk139_15:
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
.Lgk139_16:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk139_17:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk139_18:
	vmov.f32 s12, s8
.Lgk139_19:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk139_20:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk139_21:
	vmov.f32 s12, s8
.Lgk139_22:
	vmov r0, s12
.Lgk139_23:
.Lgk139_24:
.Lgk139_25:
.Lgk139_26:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix3_determinant, .-gkfn_matrix3_determinant
	.ltorg

	.global gkfn_matrix_3x3_inverse_bang
	.type gkfn_matrix_3x3_inverse_bang, %function
gkfn_matrix_3x3_inverse_bang:
	push {r4, r5, lr}
.Lgk140_0:
.Lgk140_1:
	mov r4, r0
.Lgk140_2:
	mov r5, r1
.Lgk140_3:
	ldr r12, =__gk_symoff_matrix_3x3_determinant
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk140_4:
	mov r0, r5
.Lgk140_5:
.Lgk140_6:
	add r12, r10, r3
	blx r12
.Lgk140_7:
.Lgk140_8:
	vmov s12, r0
.Lgk140_9:
	add r12, r10, r5
	add r12, r12, #20
	vldr s8, [r12]
.Lgk140_10:
.Lgk140_11:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk140_12:
	vmul.f32 s8, s8, s4
.Lgk140_13:
.Lgk140_14:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk140_15:
.Lgk140_16:
	add r12, r10, r5
	add r12, r12, #36
	vldr s0, [r12]
.Lgk140_17:
	vmul.f32 s4, s4, s0
.Lgk140_18:
	vsub.f32 s8, s8, s4
.Lgk140_19:
	ldr r12, =gk_static_112
	vldr s4, [r12]
.Lgk140_20:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_24
.Lgk140_21:
.Lgk140_22:
	vdiv.f32 s8, s8, s12
.Lgk140_23:
	b .Lgk140_33
.Lgk140_24:
	ldr r3, =0x7f7fffff
.Lgk140_25:
	ldr r2, =0x80000000
.Lgk140_26:
	vmov r1, s8
.Lgk140_27:
	and r1, r1, r2
.Lgk140_28:
	eor r3, r3, r1
.Lgk140_29:
	vmov r1, s12
.Lgk140_30:
	and r1, r1, r2
.Lgk140_31:
	eor r3, r3, r1
.Lgk140_32:
	vmov s8, r3
.Lgk140_33:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk140_34:
	add r12, r10, r5
	add r12, r12, #24
	vldr s8, [r12]
.Lgk140_35:
.Lgk140_36:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk140_37:
	vmul.f32 s8, s8, s4
.Lgk140_38:
.Lgk140_39:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk140_40:
.Lgk140_41:
	add r12, r10, r5
	add r12, r12, #40
	vldr s0, [r12]
.Lgk140_42:
	vmul.f32 s4, s4, s0
.Lgk140_43:
	vsub.f32 s8, s8, s4
.Lgk140_44:
	ldr r12, =gk_static_113
	vldr s4, [r12]
.Lgk140_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_49
.Lgk140_46:
.Lgk140_47:
	vdiv.f32 s8, s8, s12
.Lgk140_48:
	b .Lgk140_58
.Lgk140_49:
	ldr r3, =0x7f7fffff
.Lgk140_50:
	ldr r2, =0x80000000
.Lgk140_51:
	vmov r1, s8
.Lgk140_52:
	and r1, r1, r2
.Lgk140_53:
	eor r3, r3, r1
.Lgk140_54:
	vmov r1, s12
.Lgk140_55:
	and r1, r1, r2
.Lgk140_56:
	eor r3, r3, r1
.Lgk140_57:
	vmov s8, r3
.Lgk140_58:
	add r12, r10, r4
	add r12, r12, #16
	vstr s8, [r12]
.Lgk140_59:
	add r12, r10, r5
	add r12, r12, #16
	vldr s8, [r12]
.Lgk140_60:
.Lgk140_61:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk140_62:
	vmul.f32 s8, s8, s4
.Lgk140_63:
.Lgk140_64:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk140_65:
.Lgk140_66:
	add r12, r10, r5
	add r12, r12, #32
	vldr s0, [r12]
.Lgk140_67:
	vmul.f32 s4, s4, s0
.Lgk140_68:
	vsub.f32 s8, s8, s4
.Lgk140_69:
	ldr r12, =gk_static_114
	vldr s4, [r12]
.Lgk140_70:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_74
.Lgk140_71:
.Lgk140_72:
	vdiv.f32 s8, s8, s12
.Lgk140_73:
	b .Lgk140_83
.Lgk140_74:
	ldr r3, =0x7f7fffff
.Lgk140_75:
	ldr r2, =0x80000000
.Lgk140_76:
	vmov r1, s8
.Lgk140_77:
	and r1, r1, r2
.Lgk140_78:
	eor r3, r3, r1
.Lgk140_79:
	vmov r1, s12
.Lgk140_80:
	and r1, r1, r2
.Lgk140_81:
	eor r3, r3, r1
.Lgk140_82:
	vmov s8, r3
.Lgk140_83:
	add r12, r10, r4
	add r12, r12, #32
	vstr s8, [r12]
.Lgk140_84:
	add r12, r10, r5
	add r12, r12, #36
	vldr s8, [r12]
.Lgk140_85:
.Lgk140_86:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk140_87:
	vmul.f32 s8, s8, s4
.Lgk140_88:
.Lgk140_89:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk140_90:
.Lgk140_91:
	add r12, r10, r5
	add r12, r12, #4
	vldr s0, [r12]
.Lgk140_92:
	vmul.f32 s4, s4, s0
.Lgk140_93:
	vsub.f32 s8, s8, s4
.Lgk140_94:
	ldr r12, =gk_static_115
	vldr s4, [r12]
.Lgk140_95:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_99
.Lgk140_96:
.Lgk140_97:
	vdiv.f32 s8, s8, s12
.Lgk140_98:
	b .Lgk140_108
.Lgk140_99:
	ldr r3, =0x7f7fffff
.Lgk140_100:
	ldr r2, =0x80000000
.Lgk140_101:
	vmov r1, s8
.Lgk140_102:
	and r1, r1, r2
.Lgk140_103:
	eor r3, r3, r1
.Lgk140_104:
	vmov r1, s12
.Lgk140_105:
	and r1, r1, r2
.Lgk140_106:
	eor r3, r3, r1
.Lgk140_107:
	vmov s8, r3
.Lgk140_108:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk140_109:
	add r12, r10, r5
	add r12, r12, #40
	vldr s8, [r12]
.Lgk140_110:
.Lgk140_111:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk140_112:
	vmul.f32 s8, s8, s4
.Lgk140_113:
.Lgk140_114:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk140_115:
.Lgk140_116:
	add r12, r10, r5
	add r12, r12, #8
	vldr s0, [r12]
.Lgk140_117:
	vmul.f32 s4, s4, s0
.Lgk140_118:
	vsub.f32 s8, s8, s4
.Lgk140_119:
	ldr r12, =gk_static_116
	vldr s4, [r12]
.Lgk140_120:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_124
.Lgk140_121:
.Lgk140_122:
	vdiv.f32 s8, s8, s12
.Lgk140_123:
	b .Lgk140_133
.Lgk140_124:
	ldr r3, =0x7f7fffff
.Lgk140_125:
	ldr r2, =0x80000000
.Lgk140_126:
	vmov r1, s8
.Lgk140_127:
	and r1, r1, r2
.Lgk140_128:
	eor r3, r3, r1
.Lgk140_129:
	vmov r1, s12
.Lgk140_130:
	and r1, r1, r2
.Lgk140_131:
	eor r3, r3, r1
.Lgk140_132:
	vmov s8, r3
.Lgk140_133:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk140_134:
	add r12, r10, r5
	add r12, r12, #32
	vldr s8, [r12]
.Lgk140_135:
.Lgk140_136:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk140_137:
	vmul.f32 s8, s8, s4
.Lgk140_138:
.Lgk140_139:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk140_140:
.Lgk140_141:
	add r12, r10, r5
	vldr s0, [r12]
.Lgk140_142:
	vmul.f32 s4, s4, s0
.Lgk140_143:
	vsub.f32 s8, s8, s4
.Lgk140_144:
	ldr r12, =gk_static_117
	vldr s4, [r12]
.Lgk140_145:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_149
.Lgk140_146:
.Lgk140_147:
	vdiv.f32 s8, s8, s12
.Lgk140_148:
	b .Lgk140_158
.Lgk140_149:
	ldr r3, =0x7f7fffff
.Lgk140_150:
	ldr r2, =0x80000000
.Lgk140_151:
	vmov r1, s8
.Lgk140_152:
	and r1, r1, r2
.Lgk140_153:
	eor r3, r3, r1
.Lgk140_154:
	vmov r1, s12
.Lgk140_155:
	and r1, r1, r2
.Lgk140_156:
	eor r3, r3, r1
.Lgk140_157:
	vmov s8, r3
.Lgk140_158:
	add r12, r10, r4
	add r12, r12, #36
	vstr s8, [r12]
.Lgk140_159:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk140_160:
.Lgk140_161:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk140_162:
	vmul.f32 s8, s8, s4
.Lgk140_163:
.Lgk140_164:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk140_165:
.Lgk140_166:
	add r12, r10, r5
	add r12, r12, #20
	vldr s0, [r12]
.Lgk140_167:
	vmul.f32 s4, s4, s0
.Lgk140_168:
	vsub.f32 s8, s8, s4
.Lgk140_169:
	ldr r12, =gk_static_118
	vldr s4, [r12]
.Lgk140_170:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_174
.Lgk140_171:
.Lgk140_172:
	vdiv.f32 s8, s8, s12
.Lgk140_173:
	b .Lgk140_183
.Lgk140_174:
	ldr r3, =0x7f7fffff
.Lgk140_175:
	ldr r2, =0x80000000
.Lgk140_176:
	vmov r1, s8
.Lgk140_177:
	and r1, r1, r2
.Lgk140_178:
	eor r3, r3, r1
.Lgk140_179:
	vmov r1, s12
.Lgk140_180:
	and r1, r1, r2
.Lgk140_181:
	eor r3, r3, r1
.Lgk140_182:
	vmov s8, r3
.Lgk140_183:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk140_184:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk140_185:
.Lgk140_186:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk140_187:
	vmul.f32 s8, s8, s4
.Lgk140_188:
.Lgk140_189:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk140_190:
.Lgk140_191:
	add r12, r10, r5
	add r12, r12, #24
	vldr s0, [r12]
.Lgk140_192:
	vmul.f32 s4, s4, s0
.Lgk140_193:
	vsub.f32 s8, s8, s4
.Lgk140_194:
	ldr r12, =gk_static_119
	vldr s4, [r12]
.Lgk140_195:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_199
.Lgk140_196:
.Lgk140_197:
	vdiv.f32 s8, s8, s12
.Lgk140_198:
	b .Lgk140_208
.Lgk140_199:
	ldr r3, =0x7f7fffff
.Lgk140_200:
	ldr r2, =0x80000000
.Lgk140_201:
	vmov r1, s8
.Lgk140_202:
	and r1, r1, r2
.Lgk140_203:
	eor r3, r3, r1
.Lgk140_204:
	vmov r1, s12
.Lgk140_205:
	and r1, r1, r2
.Lgk140_206:
	eor r3, r3, r1
.Lgk140_207:
	vmov s8, r3
.Lgk140_208:
	add r12, r10, r4
	add r12, r12, #24
	vstr s8, [r12]
.Lgk140_209:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk140_210:
.Lgk140_211:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk140_212:
	vmul.f32 s8, s8, s4
.Lgk140_213:
.Lgk140_214:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk140_215:
.Lgk140_216:
	add r12, r10, r5
	add r12, r12, #16
	vldr s0, [r12]
.Lgk140_217:
	vmul.f32 s4, s4, s0
.Lgk140_218:
	vsub.f32 s8, s8, s4
.Lgk140_219:
	ldr r12, =gk_static_120
	vldr s4, [r12]
.Lgk140_220:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk140_224
.Lgk140_221:
.Lgk140_222:
	vdiv.f32 s8, s8, s12
.Lgk140_223:
	b .Lgk140_233
.Lgk140_224:
	ldr r3, =0x7f7fffff
.Lgk140_225:
	ldr r2, =0x80000000
.Lgk140_226:
	vmov r1, s8
.Lgk140_227:
	and r1, r1, r2
.Lgk140_228:
	eor r3, r3, r1
.Lgk140_229:
	vmov r1, s12
.Lgk140_230:
	and r1, r1, r2
.Lgk140_231:
	eor r3, r3, r1
.Lgk140_232:
	vmov s8, r3
.Lgk140_233:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk140_234:
.Lgk140_235:
	mov r0, r4
.Lgk140_236:
.Lgk140_237:
	pop {r4, r5, pc}
	.size gkfn_matrix_3x3_inverse_bang, .-gkfn_matrix_3x3_inverse_bang
	.ltorg

	.global gkfn_matrix_3x3_inverse_transpose_bang
	.type gkfn_matrix_3x3_inverse_transpose_bang, %function
gkfn_matrix_3x3_inverse_transpose_bang:
	push {r4, r5, lr}
.Lgk141_0:
.Lgk141_1:
	mov r4, r0
.Lgk141_2:
	mov r5, r1
.Lgk141_3:
	ldr r12, =__gk_symoff_matrix_3x3_determinant
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk141_4:
	mov r0, r5
.Lgk141_5:
.Lgk141_6:
	add r12, r10, r3
	blx r12
.Lgk141_7:
.Lgk141_8:
	vmov s12, r0
.Lgk141_9:
	add r12, r10, r5
	add r12, r12, #20
	vldr s8, [r12]
.Lgk141_10:
.Lgk141_11:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk141_12:
	vmul.f32 s8, s8, s4
.Lgk141_13:
.Lgk141_14:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk141_15:
.Lgk141_16:
	add r12, r10, r5
	add r12, r12, #36
	vldr s0, [r12]
.Lgk141_17:
	vmul.f32 s4, s4, s0
.Lgk141_18:
	vsub.f32 s8, s8, s4
.Lgk141_19:
	ldr r12, =gk_static_121
	vldr s4, [r12]
.Lgk141_20:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_24
.Lgk141_21:
.Lgk141_22:
	vdiv.f32 s8, s8, s12
.Lgk141_23:
	b .Lgk141_33
.Lgk141_24:
	ldr r3, =0x7f7fffff
.Lgk141_25:
	ldr r2, =0x80000000
.Lgk141_26:
	vmov r1, s8
.Lgk141_27:
	and r1, r1, r2
.Lgk141_28:
	eor r3, r3, r1
.Lgk141_29:
	vmov r1, s12
.Lgk141_30:
	and r1, r1, r2
.Lgk141_31:
	eor r3, r3, r1
.Lgk141_32:
	vmov s8, r3
.Lgk141_33:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk141_34:
	add r12, r10, r5
	add r12, r12, #24
	vldr s8, [r12]
.Lgk141_35:
.Lgk141_36:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk141_37:
	vmul.f32 s8, s8, s4
.Lgk141_38:
.Lgk141_39:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk141_40:
.Lgk141_41:
	add r12, r10, r5
	add r12, r12, #40
	vldr s0, [r12]
.Lgk141_42:
	vmul.f32 s4, s4, s0
.Lgk141_43:
	vsub.f32 s8, s8, s4
.Lgk141_44:
	ldr r12, =gk_static_122
	vldr s4, [r12]
.Lgk141_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_49
.Lgk141_46:
.Lgk141_47:
	vdiv.f32 s8, s8, s12
.Lgk141_48:
	b .Lgk141_58
.Lgk141_49:
	ldr r3, =0x7f7fffff
.Lgk141_50:
	ldr r2, =0x80000000
.Lgk141_51:
	vmov r1, s8
.Lgk141_52:
	and r1, r1, r2
.Lgk141_53:
	eor r3, r3, r1
.Lgk141_54:
	vmov r1, s12
.Lgk141_55:
	and r1, r1, r2
.Lgk141_56:
	eor r3, r3, r1
.Lgk141_57:
	vmov s8, r3
.Lgk141_58:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk141_59:
	add r12, r10, r5
	add r12, r12, #16
	vldr s8, [r12]
.Lgk141_60:
.Lgk141_61:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk141_62:
	vmul.f32 s8, s8, s4
.Lgk141_63:
.Lgk141_64:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk141_65:
.Lgk141_66:
	add r12, r10, r5
	add r12, r12, #32
	vldr s0, [r12]
.Lgk141_67:
	vmul.f32 s4, s4, s0
.Lgk141_68:
	vsub.f32 s8, s8, s4
.Lgk141_69:
	ldr r12, =gk_static_123
	vldr s4, [r12]
.Lgk141_70:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_74
.Lgk141_71:
.Lgk141_72:
	vdiv.f32 s8, s8, s12
.Lgk141_73:
	b .Lgk141_83
.Lgk141_74:
	ldr r3, =0x7f7fffff
.Lgk141_75:
	ldr r2, =0x80000000
.Lgk141_76:
	vmov r1, s8
.Lgk141_77:
	and r1, r1, r2
.Lgk141_78:
	eor r3, r3, r1
.Lgk141_79:
	vmov r1, s12
.Lgk141_80:
	and r1, r1, r2
.Lgk141_81:
	eor r3, r3, r1
.Lgk141_82:
	vmov s8, r3
.Lgk141_83:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk141_84:
	add r12, r10, r5
	add r12, r12, #36
	vldr s8, [r12]
.Lgk141_85:
.Lgk141_86:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk141_87:
	vmul.f32 s8, s8, s4
.Lgk141_88:
.Lgk141_89:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk141_90:
.Lgk141_91:
	add r12, r10, r5
	add r12, r12, #4
	vldr s0, [r12]
.Lgk141_92:
	vmul.f32 s4, s4, s0
.Lgk141_93:
	vsub.f32 s8, s8, s4
.Lgk141_94:
	ldr r12, =gk_static_124
	vldr s4, [r12]
.Lgk141_95:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_99
.Lgk141_96:
.Lgk141_97:
	vdiv.f32 s8, s8, s12
.Lgk141_98:
	b .Lgk141_108
.Lgk141_99:
	ldr r3, =0x7f7fffff
.Lgk141_100:
	ldr r2, =0x80000000
.Lgk141_101:
	vmov r1, s8
.Lgk141_102:
	and r1, r1, r2
.Lgk141_103:
	eor r3, r3, r1
.Lgk141_104:
	vmov r1, s12
.Lgk141_105:
	and r1, r1, r2
.Lgk141_106:
	eor r3, r3, r1
.Lgk141_107:
	vmov s8, r3
.Lgk141_108:
	add r12, r10, r4
	add r12, r12, #16
	vstr s8, [r12]
.Lgk141_109:
	add r12, r10, r5
	add r12, r12, #40
	vldr s8, [r12]
.Lgk141_110:
.Lgk141_111:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk141_112:
	vmul.f32 s8, s8, s4
.Lgk141_113:
.Lgk141_114:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk141_115:
.Lgk141_116:
	add r12, r10, r5
	add r12, r12, #8
	vldr s0, [r12]
.Lgk141_117:
	vmul.f32 s4, s4, s0
.Lgk141_118:
	vsub.f32 s8, s8, s4
.Lgk141_119:
	ldr r12, =gk_static_125
	vldr s4, [r12]
.Lgk141_120:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_124
.Lgk141_121:
.Lgk141_122:
	vdiv.f32 s8, s8, s12
.Lgk141_123:
	b .Lgk141_133
.Lgk141_124:
	ldr r3, =0x7f7fffff
.Lgk141_125:
	ldr r2, =0x80000000
.Lgk141_126:
	vmov r1, s8
.Lgk141_127:
	and r1, r1, r2
.Lgk141_128:
	eor r3, r3, r1
.Lgk141_129:
	vmov r1, s12
.Lgk141_130:
	and r1, r1, r2
.Lgk141_131:
	eor r3, r3, r1
.Lgk141_132:
	vmov s8, r3
.Lgk141_133:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk141_134:
	add r12, r10, r5
	add r12, r12, #32
	vldr s8, [r12]
.Lgk141_135:
.Lgk141_136:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk141_137:
	vmul.f32 s8, s8, s4
.Lgk141_138:
.Lgk141_139:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk141_140:
.Lgk141_141:
	add r12, r10, r5
	vldr s0, [r12]
.Lgk141_142:
	vmul.f32 s4, s4, s0
.Lgk141_143:
	vsub.f32 s8, s8, s4
.Lgk141_144:
	ldr r12, =gk_static_126
	vldr s4, [r12]
.Lgk141_145:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_149
.Lgk141_146:
.Lgk141_147:
	vdiv.f32 s8, s8, s12
.Lgk141_148:
	b .Lgk141_158
.Lgk141_149:
	ldr r3, =0x7f7fffff
.Lgk141_150:
	ldr r2, =0x80000000
.Lgk141_151:
	vmov r1, s8
.Lgk141_152:
	and r1, r1, r2
.Lgk141_153:
	eor r3, r3, r1
.Lgk141_154:
	vmov r1, s12
.Lgk141_155:
	and r1, r1, r2
.Lgk141_156:
	eor r3, r3, r1
.Lgk141_157:
	vmov s8, r3
.Lgk141_158:
	add r12, r10, r4
	add r12, r12, #24
	vstr s8, [r12]
.Lgk141_159:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk141_160:
.Lgk141_161:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk141_162:
	vmul.f32 s8, s8, s4
.Lgk141_163:
.Lgk141_164:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk141_165:
.Lgk141_166:
	add r12, r10, r5
	add r12, r12, #20
	vldr s0, [r12]
.Lgk141_167:
	vmul.f32 s4, s4, s0
.Lgk141_168:
	vsub.f32 s8, s8, s4
.Lgk141_169:
	ldr r12, =gk_static_127
	vldr s4, [r12]
.Lgk141_170:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_174
.Lgk141_171:
.Lgk141_172:
	vdiv.f32 s8, s8, s12
.Lgk141_173:
	b .Lgk141_183
.Lgk141_174:
	ldr r3, =0x7f7fffff
.Lgk141_175:
	ldr r2, =0x80000000
.Lgk141_176:
	vmov r1, s8
.Lgk141_177:
	and r1, r1, r2
.Lgk141_178:
	eor r3, r3, r1
.Lgk141_179:
	vmov r1, s12
.Lgk141_180:
	and r1, r1, r2
.Lgk141_181:
	eor r3, r3, r1
.Lgk141_182:
	vmov s8, r3
.Lgk141_183:
	add r12, r10, r4
	add r12, r12, #32
	vstr s8, [r12]
.Lgk141_184:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk141_185:
.Lgk141_186:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk141_187:
	vmul.f32 s8, s8, s4
.Lgk141_188:
.Lgk141_189:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk141_190:
.Lgk141_191:
	add r12, r10, r5
	add r12, r12, #24
	vldr s0, [r12]
.Lgk141_192:
	vmul.f32 s4, s4, s0
.Lgk141_193:
	vsub.f32 s8, s8, s4
.Lgk141_194:
	ldr r12, =gk_static_128
	vldr s4, [r12]
.Lgk141_195:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_199
.Lgk141_196:
.Lgk141_197:
	vdiv.f32 s8, s8, s12
.Lgk141_198:
	b .Lgk141_208
.Lgk141_199:
	ldr r3, =0x7f7fffff
.Lgk141_200:
	ldr r2, =0x80000000
.Lgk141_201:
	vmov r1, s8
.Lgk141_202:
	and r1, r1, r2
.Lgk141_203:
	eor r3, r3, r1
.Lgk141_204:
	vmov r1, s12
.Lgk141_205:
	and r1, r1, r2
.Lgk141_206:
	eor r3, r3, r1
.Lgk141_207:
	vmov s8, r3
.Lgk141_208:
	add r12, r10, r4
	add r12, r12, #36
	vstr s8, [r12]
.Lgk141_209:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk141_210:
.Lgk141_211:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk141_212:
	vmul.f32 s8, s8, s4
.Lgk141_213:
.Lgk141_214:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk141_215:
.Lgk141_216:
	add r12, r10, r5
	add r12, r12, #16
	vldr s0, [r12]
.Lgk141_217:
	vmul.f32 s4, s4, s0
.Lgk141_218:
	vsub.f32 s8, s8, s4
.Lgk141_219:
	ldr r12, =gk_static_129
	vldr s4, [r12]
.Lgk141_220:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk141_224
.Lgk141_221:
.Lgk141_222:
	vdiv.f32 s8, s8, s12
.Lgk141_223:
	b .Lgk141_233
.Lgk141_224:
	ldr r3, =0x7f7fffff
.Lgk141_225:
	ldr r2, =0x80000000
.Lgk141_226:
	vmov r1, s8
.Lgk141_227:
	and r1, r1, r2
.Lgk141_228:
	eor r3, r3, r1
.Lgk141_229:
	vmov r1, s12
.Lgk141_230:
	and r1, r1, r2
.Lgk141_231:
	eor r3, r3, r1
.Lgk141_232:
	vmov s8, r3
.Lgk141_233:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk141_234:
.Lgk141_235:
	mov r0, r4
.Lgk141_236:
.Lgk141_237:
	pop {r4, r5, pc}
	.size gkfn_matrix_3x3_inverse_transpose_bang, .-gkfn_matrix_3x3_inverse_transpose_bang
	.ltorg

	.global gkfn_matrix3_inverse_transpose_bang
	.type gkfn_matrix3_inverse_transpose_bang, %function
gkfn_matrix3_inverse_transpose_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
.Lgk142_0:
.Lgk142_1:
.Lgk142_2:
.Lgk142_3:
	ldr r12, =0xc380
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk142_4:
	push {r0}
	vmov r0, s24
	vmov r12, s24
	eor r12, r12, r0
	vmov s24, r12
	pop {r0}
	push {r0}
	vmov r0, s25
	vmov r12, s25
	eor r12, r12, r0
	vmov s25, r12
	pop {r0}
	push {r0}
	vmov r0, s26
	vmov r12, s26
	eor r12, r12, r0
	vmov s26, r12
	pop {r0}
	push {r0}
	vmov r0, s27
	vmov r12, s27
	eor r12, r12, r0
	vmov s27, r12
	pop {r0}
.Lgk142_5:
	push {r0}
	vmov r0, s20
	vmov r12, s20
	eor r12, r12, r0
	vmov s20, r12
	pop {r0}
	push {r0}
	vmov r0, s21
	vmov r12, s21
	eor r12, r12, r0
	vmov s21, r12
	pop {r0}
	push {r0}
	vmov r0, s22
	vmov r12, s22
	eor r12, r12, r0
	vmov s22, r12
	pop {r0}
	push {r0}
	vmov r0, s23
	vmov r12, s23
	eor r12, r12, r0
	vmov s23, r12
	pop {r0}
.Lgk142_6:
	push {r0}
	vmov r0, s0
	vmov r12, s0
	eor r12, r12, r0
	vmov s0, r12
	pop {r0}
	push {r0}
	vmov r0, s1
	vmov r12, s1
	eor r12, r12, r0
	vmov s1, r12
	pop {r0}
	push {r0}
	vmov r0, s2
	vmov r12, s2
	eor r12, r12, r0
	vmov s2, r12
	pop {r0}
	push {r0}
	vmov r0, s3
	vmov r12, s3
	eor r12, r12, r0
	vmov s3, r12
	pop {r0}
.Lgk142_7:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk142_8:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s16-s19}
.Lgk142_9:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s20-s23}
.Lgk142_10:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk142_11:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk142_12:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk142_13:
.Lgk142_14:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #4]
	vldr s25, [sp, #8]
	vldr s26, [sp, #0]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk142_15:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s28, [sp, #8]
	vldr s29, [sp, #0]
	vldr s30, [sp, #4]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk142_16:
	vmul.f32 s24, s24, s28
	vmul.f32 s25, s25, s29
	vmul.f32 s26, s26, s30
	vmul.f32 s27, s27, s31
.Lgk142_17:
	vsub.f32 s24, s12, s24
	vsub.f32 s25, s13, s25
	vsub.f32 s26, s14, s26
	vsub.f32 s27, s15, s27
.Lgk142_18:
.Lgk142_19:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk142_20:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s28, [sp, #8]
	vldr s29, [sp, #0]
	vldr s30, [sp, #4]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk142_21:
	vmul.f32 s12, s12, s28
	vmul.f32 s13, s13, s29
	vmul.f32 s14, s14, s30
	vmul.f32 s15, s15, s31
.Lgk142_22:
.Lgk142_23:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s28, [sp, #4]
	vldr s29, [sp, #8]
	vldr s30, [sp, #0]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk142_24:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s20, [sp, #8]
	vldr s21, [sp, #0]
	vldr s22, [sp, #4]
	vldr s23, [sp, #0]
	add sp, sp, #16
.Lgk142_25:
	vmul.f32 s28, s28, s20
	vmul.f32 s29, s29, s21
	vmul.f32 s30, s30, s22
	vmul.f32 s31, s31, s23
.Lgk142_26:
	vsub.f32 s28, s12, s28
	vsub.f32 s29, s13, s29
	vsub.f32 s30, s14, s30
	vsub.f32 s31, s15, s31
.Lgk142_27:
	vmov.f32 s20, s28
	vmov.f32 s21, s29
	vmov.f32 s22, s30
	vmov.f32 s23, s31
.Lgk142_28:
	vmul.f32 s12, s0, s24
	vmul.f32 s13, s1, s25
	vmul.f32 s14, s2, s26
	vmul.f32 s15, s3, s27
.Lgk142_29:
	vmov.f32 s4, s12
	vmov.f32 s5, s13
	vmov.f32 s6, s14
.Lgk142_30:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk142_31:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s28, [sp, #8]
	vldr s29, [sp, #0]
	vldr s30, [sp, #4]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk142_32:
	vmul.f32 s12, s12, s28
	vmul.f32 s13, s13, s29
	vmul.f32 s14, s14, s30
	vmul.f32 s15, s15, s31
.Lgk142_33:
.Lgk142_34:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s16, [sp, #4]
	vldr s17, [sp, #8]
	vldr s18, [sp, #0]
	vldr s19, [sp, #0]
	add sp, sp, #16
.Lgk142_35:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s0, [sp, #8]
	vldr s1, [sp, #0]
	vldr s2, [sp, #4]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk142_36:
	vmul.f32 s16, s16, s0
	vmul.f32 s17, s17, s1
	vmul.f32 s18, s18, s2
	vmul.f32 s19, s19, s3
.Lgk142_37:
	vsub.f32 s16, s12, s16
	vsub.f32 s17, s13, s17
	vsub.f32 s18, s14, s18
	vsub.f32 s19, s15, s19
.Lgk142_38:
	vmov.f32 s0, s16
	vmov.f32 s1, s17
	vmov.f32 s2, s18
	vmov.f32 s3, s19
.Lgk142_39:
	nop
.Lgk142_40:
	vmov.f32 s12, s5
	vmov.f32 s13, s5
	vmov.f32 s14, s5
	vmov.f32 s15, s5
.Lgk142_41:
	vadd.f32 s12, s4, s12
	vadd.f32 s13, s5, s13
	vadd.f32 s14, s6, s14
	vadd.f32 s15, s7, s15
.Lgk142_42:
	vmov.f32 s4, s12
.Lgk142_43:
	nop
.Lgk142_44:
	nop
.Lgk142_45:
	nop
.Lgk142_46:
	vmov.f32 s12, s6
	vmov.f32 s13, s6
	vmov.f32 s14, s6
	vmov.f32 s15, s6
.Lgk142_47:
	vadd.f32 s12, s4, s12
	vadd.f32 s13, s5, s13
	vadd.f32 s14, s6, s14
	vadd.f32 s15, s7, s15
.Lgk142_48:
	vmov.f32 s4, s12
.Lgk142_49:
	nop
.Lgk142_50:
	nop
.Lgk142_51:
	nop
.Lgk142_52:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk142_53:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk142_54:
	vdiv.f32 s12, s12, s8
	vdiv.f32 s13, s13, s9
	vdiv.f32 s14, s14, s10
	vdiv.f32 s15, s15, s11
.Lgk142_55:
.Lgk142_56:
	vmul.f32 s24, s24, s12
	vmul.f32 s25, s25, s13
	vmul.f32 s26, s26, s14
	vmul.f32 s27, s27, s15
.Lgk142_57:
	vmul.f32 s20, s20, s12
	vmul.f32 s21, s21, s13
	vmul.f32 s22, s22, s14
	vmul.f32 s23, s23, s15
.Lgk142_58:
	vmul.f32 s0, s0, s12
	vmul.f32 s1, s1, s13
	vmul.f32 s2, s2, s14
	vmul.f32 s3, s3, s15
.Lgk142_59:
	nop
.Lgk142_60:
	nop
.Lgk142_61:
	add r12, r10, r0
	vstmia r12, {s24-s27}
.Lgk142_62:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s20-s23}
.Lgk142_63:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk142_64:
.Lgk142_65:
.Lgk142_66:
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix3_inverse_transpose_bang, .-gkfn_matrix3_inverse_transpose_bang
	.ltorg

	.global gkfn_matrix_4x4_determinant
	.type gkfn_matrix_4x4_determinant, %function
gkfn_matrix_4x4_determinant:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #208
.Lgk143_0:
.Lgk143_1:
	str r0, [sp, #8]
.Lgk143_2:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #16]
.Lgk143_3:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #88]
.Lgk143_4:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk143_5:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #12
	vldr s0, [r12]
.Lgk143_6:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #16
	vldr s16, [r12]
.Lgk143_7:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vldr s20, [r12]
.Lgk143_8:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #24
	vldr s24, [r12]
.Lgk143_9:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk143_10:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #32
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk143_11:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vldr s12, [r12]
	vstr s12, [sp, #24]
.Lgk143_12:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
	vstr s12, [sp, #32]
.Lgk143_13:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #40]
.Lgk143_14:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #48
	vldr s12, [r12]
	vstr s12, [sp, #48]
.Lgk143_15:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #52
	vldr s12, [r12]
	vstr s12, [sp, #56]
.Lgk143_16:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #64]
.Lgk143_17:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #72]
.Lgk143_18:
	vldr s12, [sp, #16]
	vmov.f32 s8, s12
	vstr s8, [sp, #80]
.Lgk143_19:
	vldr s12, [sp, #88]
	vmov.f32 s8, s12
	vstr s8, [sp, #104]
.Lgk143_20:
	vstr s4, [sp, #120]
.Lgk143_21:
	vstr s0, [sp, #136]
.Lgk143_22:
	vstr s16, [sp, #152]
.Lgk143_23:
	vstr s20, [sp, #168]
.Lgk143_24:
	vstr s24, [sp, #184]
.Lgk143_25:
	vstr s28, [sp, #200]
.Lgk143_26:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #96]
.Lgk143_27:
	vldr s12, [sp, #24]
	vmov.f32 s8, s12
.Lgk143_28:
	vldr s12, [sp, #32]
	vmov.f32 s4, s12
	vstr s4, [sp, #112]
.Lgk143_29:
	vldr s12, [sp, #40]
	vmov.f32 s4, s12
.Lgk143_30:
	vldr s12, [sp, #48]
	vmov.f32 s0, s12
	vstr s0, [sp, #128]
.Lgk143_31:
	vldr s12, [sp, #56]
	vmov.f32 s0, s12
.Lgk143_32:
	vldr s12, [sp, #64]
	vmov.f32 s16, s12
	vstr s16, [sp, #144]
.Lgk143_33:
	vldr s12, [sp, #72]
	vmov.f32 s16, s12
.Lgk143_34:
	vldr s12, [sp, #80]
	vmov.f32 s20, s12
	vstr s20, [sp, #160]
.Lgk143_35:
	vldr s12, [sp, #168]
	vldr s20, [sp, #160]
	vmul.f32 s20, s20, s12
	vstr s20, [sp, #160]
.Lgk143_36:
	vldr s12, [sp, #112]
	vldr s20, [sp, #160]
	vmul.f32 s20, s20, s12
	vstr s20, [sp, #160]
.Lgk143_37:
	vldr s12, [sp, #160]
	vmul.f32 s12, s12, s16
	vstr s12, [sp, #160]
.Lgk143_38:
	vldr s12, [sp, #160]
	vmov.f32 s20, s12
.Lgk143_39:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
	vstr s24, [sp, #176]
.Lgk143_40:
	vldr s12, [sp, #184]
	vldr s24, [sp, #176]
	vmul.f32 s24, s24, s12
	vstr s24, [sp, #176]
.Lgk143_41:
	vldr s12, [sp, #176]
	vmul.f32 s12, s12, s4
	vstr s12, [sp, #176]
.Lgk143_42:
	vldr s12, [sp, #176]
	vmul.f32 s12, s12, s0
	vstr s12, [sp, #176]
.Lgk143_43:
	vldr s12, [sp, #176]
	vadd.f32 s20, s20, s12
.Lgk143_44:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
.Lgk143_45:
	vldr s12, [sp, #200]
	vmul.f32 s24, s24, s12
.Lgk143_46:
	vmul.f32 s24, s24, s8
.Lgk143_47:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk143_48:
	vadd.f32 s20, s20, s24
.Lgk143_49:
	vldr s12, [sp, #104]
	vmov.f32 s24, s12
.Lgk143_50:
	vldr s12, [sp, #152]
	vmul.f32 s24, s24, s12
.Lgk143_51:
	vmul.f32 s24, s24, s4
.Lgk143_52:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk143_53:
	vadd.f32 s20, s20, s24
.Lgk143_54:
	vldr s12, [sp, #104]
	vmov.f32 s24, s12
.Lgk143_55:
	vldr s12, [sp, #184]
	vmul.f32 s24, s24, s12
.Lgk143_56:
	vldr s12, [sp, #96]
	vmul.f32 s24, s24, s12
.Lgk143_57:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk143_58:
	vadd.f32 s20, s20, s24
.Lgk143_59:
	vldr s12, [sp, #104]
	vmov.f32 s24, s12
.Lgk143_60:
	vldr s12, [sp, #200]
	vmul.f32 s24, s24, s12
.Lgk143_61:
	vldr s12, [sp, #112]
	vmul.f32 s24, s24, s12
.Lgk143_62:
	vldr s12, [sp, #128]
	vmul.f32 s24, s24, s12
.Lgk143_63:
	vadd.f32 s20, s20, s24
.Lgk143_64:
	vldr s12, [sp, #120]
	vmov.f32 s24, s12
.Lgk143_65:
	vldr s12, [sp, #152]
	vmul.f32 s24, s24, s12
.Lgk143_66:
	vmul.f32 s24, s24, s8
.Lgk143_67:
	vmul.f32 s24, s24, s16
.Lgk143_68:
	vadd.f32 s20, s20, s24
.Lgk143_69:
	vldr s12, [sp, #120]
	vmov.f32 s24, s12
.Lgk143_70:
	vldr s12, [sp, #168]
	vmul.f32 s24, s24, s12
.Lgk143_71:
	vmul.f32 s24, s24, s4
.Lgk143_72:
	vldr s12, [sp, #128]
	vmul.f32 s24, s24, s12
.Lgk143_73:
	vadd.f32 s20, s20, s24
.Lgk143_74:
	vldr s12, [sp, #120]
	vmov.f32 s24, s12
.Lgk143_75:
	vldr s12, [sp, #200]
	vmul.f32 s24, s24, s12
.Lgk143_76:
	vldr s12, [sp, #96]
	vmul.f32 s24, s24, s12
.Lgk143_77:
	vmul.f32 s24, s24, s0
.Lgk143_78:
	vadd.f32 s20, s20, s24
.Lgk143_79:
	vldr s12, [sp, #136]
	vmov.f32 s24, s12
.Lgk143_80:
	vldr s12, [sp, #152]
	vmul.f32 s24, s24, s12
.Lgk143_81:
	vmul.f32 s24, s24, s8
.Lgk143_82:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk143_83:
	vadd.f32 s20, s20, s24
.Lgk143_84:
	vldr s12, [sp, #136]
	vmov.f32 s24, s12
.Lgk143_85:
	vldr s12, [sp, #168]
	vmul.f32 s24, s24, s12
.Lgk143_86:
	vldr s12, [sp, #112]
	vmul.f32 s24, s24, s12
.Lgk143_87:
	vldr s12, [sp, #128]
	vmul.f32 s24, s24, s12
.Lgk143_88:
	vadd.f32 s20, s20, s24
.Lgk143_89:
	vldr s12, [sp, #136]
	vmov.f32 s24, s12
.Lgk143_90:
	vldr s12, [sp, #184]
	vmul.f32 s24, s24, s12
.Lgk143_91:
	vldr s12, [sp, #96]
	vmul.f32 s24, s24, s12
.Lgk143_92:
	vmul.f32 s24, s24, s0
.Lgk143_93:
	vadd.f32 s20, s20, s24
.Lgk143_94:
.Lgk143_95:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
.Lgk143_96:
	vldr s12, [sp, #168]
	vmul.f32 s24, s24, s12
.Lgk143_97:
	vmul.f32 s24, s24, s4
.Lgk143_98:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk143_99:
.Lgk143_100:
	vldr s12, [sp, #80]
	vmov.f32 s28, s12
	vstr s28, [sp, #192]
.Lgk143_101:
	vldr s12, [sp, #184]
	vldr s28, [sp, #192]
	vmul.f32 s28, s28, s12
	vstr s28, [sp, #192]
.Lgk143_102:
	vldr s12, [sp, #192]
	vmul.f32 s12, s12, s8
	vstr s12, [sp, #192]
.Lgk143_103:
	vldr s12, [sp, #192]
	vmul.f32 s12, s12, s16
	vstr s12, [sp, #192]
.Lgk143_104:
	vldr s12, [sp, #192]
	vadd.f32 s24, s24, s12
.Lgk143_105:
	vldr s12, [sp, #80]
	vmov.f32 s28, s12
.Lgk143_106:
	vldr s12, [sp, #200]
	vmul.f32 s28, s28, s12
.Lgk143_107:
	vldr s12, [sp, #112]
	vmul.f32 s28, s28, s12
.Lgk143_108:
	vmul.f32 s28, s28, s0
.Lgk143_109:
	vadd.f32 s24, s24, s28
.Lgk143_110:
	vldr s12, [sp, #104]
	vmov.f32 s28, s12
.Lgk143_111:
	vldr s12, [sp, #152]
	vmul.f32 s28, s28, s12
.Lgk143_112:
	vldr s12, [sp, #112]
	vmul.f32 s28, s28, s12
.Lgk143_113:
	vmul.f32 s28, s28, s16
.Lgk143_114:
	vadd.f32 s24, s24, s28
.Lgk143_115:
	vldr s12, [sp, #104]
	vmov.f32 s28, s12
.Lgk143_116:
	vldr s12, [sp, #184]
	vmul.f32 s28, s28, s12
.Lgk143_117:
	vmul.f32 s28, s28, s4
.Lgk143_118:
	vldr s12, [sp, #128]
	vmul.f32 s28, s28, s12
.Lgk143_119:
	vadd.f32 s24, s24, s28
.Lgk143_120:
	vldr s12, [sp, #104]
	vmov.f32 s28, s12
.Lgk143_121:
	vldr s12, [sp, #200]
	vmul.f32 s28, s28, s12
.Lgk143_122:
	vldr s12, [sp, #96]
	vmul.f32 s28, s28, s12
.Lgk143_123:
	vldr s12, [sp, #144]
	vmul.f32 s28, s28, s12
.Lgk143_124:
	vadd.f32 s24, s24, s28
.Lgk143_125:
	vldr s12, [sp, #120]
	vmov.f32 s28, s12
.Lgk143_126:
	vldr s12, [sp, #152]
	vmul.f32 s28, s28, s12
.Lgk143_127:
	vmul.f32 s28, s28, s4
.Lgk143_128:
	vmul.f32 s28, s28, s0
.Lgk143_129:
	vadd.f32 s24, s24, s28
.Lgk143_130:
	vldr s12, [sp, #120]
	vmov.f32 s4, s12
.Lgk143_131:
	vldr s12, [sp, #168]
	vmul.f32 s4, s4, s12
.Lgk143_132:
	vldr s12, [sp, #96]
	vmul.f32 s4, s4, s12
.Lgk143_133:
	vmul.f32 s4, s4, s16
.Lgk143_134:
	vadd.f32 s24, s24, s4
.Lgk143_135:
	vldr s12, [sp, #120]
	vmov.f32 s4, s12
.Lgk143_136:
	vldr s12, [sp, #200]
	vmul.f32 s4, s4, s12
.Lgk143_137:
	vmul.f32 s4, s4, s8
.Lgk143_138:
	vldr s12, [sp, #128]
	vmul.f32 s4, s4, s12
.Lgk143_139:
	vadd.f32 s24, s24, s4
.Lgk143_140:
	vldr s12, [sp, #136]
	vmov.f32 s4, s12
.Lgk143_141:
	vldr s12, [sp, #152]
	vmul.f32 s4, s4, s12
.Lgk143_142:
	vldr s12, [sp, #112]
	vmul.f32 s4, s4, s12
.Lgk143_143:
	vmul.f32 s4, s4, s0
.Lgk143_144:
	vadd.f32 s24, s24, s4
.Lgk143_145:
	vldr s12, [sp, #136]
	vmov.f32 s4, s12
.Lgk143_146:
	vldr s12, [sp, #168]
	vmul.f32 s4, s4, s12
.Lgk143_147:
	vldr s12, [sp, #96]
	vmul.f32 s4, s4, s12
.Lgk143_148:
	vldr s12, [sp, #144]
	vmul.f32 s4, s4, s12
.Lgk143_149:
	vadd.f32 s24, s24, s4
.Lgk143_150:
	vldr s12, [sp, #136]
	vmov.f32 s4, s12
.Lgk143_151:
	vldr s12, [sp, #184]
	vmul.f32 s4, s4, s12
.Lgk143_152:
	vmul.f32 s4, s4, s8
.Lgk143_153:
	vldr s12, [sp, #128]
	vmul.f32 s4, s4, s12
.Lgk143_154:
	vadd.f32 s24, s24, s4
.Lgk143_155:
	vsub.f32 s20, s20, s24
.Lgk143_156:
.Lgk143_157:
	vmov r0, s20
.Lgk143_158:
.Lgk143_159:
.Lgk143_160:
	add sp, sp, #208
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_4x4_determinant, .-gkfn_matrix_4x4_determinant
	.ltorg

	.global gkfn_matrix_4x4_inverse_transpose_bang
	.type gkfn_matrix_4x4_inverse_transpose_bang, %function
gkfn_matrix_4x4_inverse_transpose_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	ldr r12, =1048
	sub sp, sp, r12
.Lgk144_0:
.Lgk144_1:
	str r0, [sp, #8]
.Lgk144_2:
	str r1, [sp, #16]
.Lgk144_3:
	ldr r12, =__gk_symoff_matrix_4x4_determinant
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk144_4:
	ldr r2, [sp, #16]
	mov r0, r2
.Lgk144_5:
.Lgk144_6:
	add r12, r10, r3
	blx r12
.Lgk144_7:
.Lgk144_8:
	vmov s12, r0
	vstr s12, [sp, #24]
.Lgk144_9:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s8, [r12]
.Lgk144_10:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s4, [r12]
.Lgk144_11:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s0, [r12]
.Lgk144_12:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk144_13:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s20, [r12]
.Lgk144_14:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s24, [r12]
.Lgk144_15:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_16:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk144_17:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #32]
.Lgk144_18:
	vstr s8, [sp, #48]
.Lgk144_19:
	vstr s4, [sp, #64]
.Lgk144_20:
	vstr s0, [sp, #80]
.Lgk144_21:
.Lgk144_22:
.Lgk144_23:
.Lgk144_24:
.Lgk144_25:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #40]
.Lgk144_26:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
.Lgk144_27:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
	vstr s4, [sp, #56]
.Lgk144_28:
	vldr s12, [sp, #56]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #56]
.Lgk144_29:
	vldr s12, [sp, #56]
	vmul.f32 s12, s12, s8
	vstr s12, [sp, #56]
.Lgk144_30:
	vldr s12, [sp, #56]
	vmov.f32 s4, s12
.Lgk144_31:
	vldr s12, [sp, #64]
	vmov.f32 s0, s12
	vstr s0, [sp, #72]
.Lgk144_32:
	vldr s12, [sp, #72]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #72]
.Lgk144_33:
	vldr s12, [sp, #72]
	vmul.f32 s12, s12, s28
	vstr s12, [sp, #72]
.Lgk144_34:
	vldr s12, [sp, #72]
	vadd.f32 s4, s4, s12
.Lgk144_35:
	vldr s12, [sp, #80]
	vmov.f32 s0, s12
.Lgk144_36:
	vmul.f32 s0, s0, s16
.Lgk144_37:
	vldr s12, [sp, #40]
	vmul.f32 s0, s0, s12
.Lgk144_38:
	vadd.f32 s4, s4, s0
.Lgk144_39:
.Lgk144_40:
	vldr s12, [sp, #48]
	vmov.f32 s0, s12
.Lgk144_41:
	vmul.f32 s0, s0, s24
.Lgk144_42:
	vldr s12, [sp, #40]
	vmul.f32 s0, s0, s12
.Lgk144_43:
.Lgk144_44:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
.Lgk144_45:
	vmul.f32 s24, s24, s20
.Lgk144_46:
	vmul.f32 s24, s24, s28
.Lgk144_47:
	vadd.f32 s0, s0, s24
.Lgk144_48:
	vldr s12, [sp, #64]
	vmov.f32 s20, s12
.Lgk144_49:
	vmul.f32 s20, s20, s16
.Lgk144_50:
	vmul.f32 s20, s20, s8
.Lgk144_51:
	vadd.f32 s0, s0, s20
.Lgk144_52:
	vsub.f32 s4, s4, s0
.Lgk144_53:
	ldr r12, =gk_static_130
	vldr s8, [r12]
.Lgk144_54:
	vldr s12, [sp, #24]
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_58
.Lgk144_55:
.Lgk144_56:
	vldr s12, [sp, #24]
	vdiv.f32 s4, s4, s12
.Lgk144_57:
	b .Lgk144_67
.Lgk144_58:
	ldr r3, =0x7f7fffff
.Lgk144_59:
	ldr r2, =0x80000000
.Lgk144_60:
	vmov r1, s4
.Lgk144_61:
	and r1, r1, r2
.Lgk144_62:
	eor r3, r3, r1
.Lgk144_63:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_64:
	and r1, r1, r2
.Lgk144_65:
	eor r3, r3, r1
.Lgk144_66:
	vmov s4, r3
.Lgk144_67:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s4, [r12]
.Lgk144_68:
.Lgk144_69:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
	vstr s12, [sp, #96]
.Lgk144_70:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s12, [r12]
	vstr s12, [sp, #112]
.Lgk144_71:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s4, [r12]
.Lgk144_72:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk144_73:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk144_74:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk144_75:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_76:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk144_77:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #88]
.Lgk144_78:
	vldr s12, [sp, #96]
	vmov.f32 s8, s12
	vstr s8, [sp, #104]
.Lgk144_79:
	vldr s12, [sp, #112]
	vmov.f32 s8, s12
	vstr s8, [sp, #128]
.Lgk144_80:
	vstr s4, [sp, #144]
.Lgk144_81:
.Lgk144_82:
.Lgk144_83:
.Lgk144_84:
.Lgk144_85:
.Lgk144_86:
	vldr s12, [sp, #88]
	vmov.f32 s8, s12
	vstr s8, [sp, #120]
.Lgk144_87:
	vldr s12, [sp, #104]
	vmov.f32 s8, s12
.Lgk144_88:
	vmul.f32 s8, s8, s16
.Lgk144_89:
	vldr s12, [sp, #120]
	vmul.f32 s8, s8, s12
.Lgk144_90:
.Lgk144_91:
	vldr s12, [sp, #128]
	vmov.f32 s4, s12
	vstr s4, [sp, #136]
.Lgk144_92:
	vldr s12, [sp, #136]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #136]
.Lgk144_93:
	vldr s12, [sp, #136]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #136]
.Lgk144_94:
	vldr s12, [sp, #136]
	vadd.f32 s8, s8, s12
.Lgk144_95:
	vldr s12, [sp, #144]
	vmov.f32 s4, s12
.Lgk144_96:
	vmul.f32 s4, s4, s0
.Lgk144_97:
	vmul.f32 s4, s4, s28
.Lgk144_98:
	vadd.f32 s8, s8, s4
.Lgk144_99:
.Lgk144_100:
	vldr s12, [sp, #104]
	vmov.f32 s4, s12
.Lgk144_101:
	vmul.f32 s4, s4, s20
.Lgk144_102:
	vmul.f32 s4, s4, s28
.Lgk144_103:
.Lgk144_104:
	vldr s12, [sp, #144]
	vmov.f32 s20, s12
.Lgk144_105:
	vmul.f32 s20, s20, s16
.Lgk144_106:
	vmul.f32 s20, s20, s24
.Lgk144_107:
	vadd.f32 s4, s4, s20
.Lgk144_108:
	vldr s12, [sp, #128]
	vmov.f32 s16, s12
.Lgk144_109:
	vmul.f32 s16, s16, s0
.Lgk144_110:
	vldr s12, [sp, #120]
	vmul.f32 s16, s16, s12
.Lgk144_111:
	vadd.f32 s4, s4, s16
.Lgk144_112:
	vsub.f32 s8, s8, s4
.Lgk144_113:
	ldr r12, =gk_static_131
	vldr s4, [r12]
.Lgk144_114:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_118
.Lgk144_115:
.Lgk144_116:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_117:
	b .Lgk144_127
.Lgk144_118:
	ldr r3, =0x7f7fffff
.Lgk144_119:
	ldr r2, =0x80000000
.Lgk144_120:
	vmov r1, s8
.Lgk144_121:
	and r1, r1, r2
.Lgk144_122:
	eor r3, r3, r1
.Lgk144_123:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_124:
	and r1, r1, r2
.Lgk144_125:
	eor r3, r3, r1
.Lgk144_126:
	vmov s8, r3
.Lgk144_127:
	ldr r12, =gk_static_132
	vldr s12, [r12]
.Lgk144_128:
	vsub.f32 s12, s12, s8
.Lgk144_129:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk144_130:
.Lgk144_131:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
	vstr s12, [sp, #160]
.Lgk144_132:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s12, [r12]
	vstr s12, [sp, #176]
.Lgk144_133:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s4, [r12]
.Lgk144_134:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk144_135:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk144_136:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk144_137:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_138:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_139:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #152]
.Lgk144_140:
	vldr s12, [sp, #160]
	vmov.f32 s8, s12
	vstr s8, [sp, #168]
.Lgk144_141:
	vldr s12, [sp, #176]
	vmov.f32 s8, s12
	vstr s8, [sp, #192]
.Lgk144_142:
	vstr s4, [sp, #208]
.Lgk144_143:
.Lgk144_144:
.Lgk144_145:
.Lgk144_146:
.Lgk144_147:
.Lgk144_148:
	vldr s12, [sp, #152]
	vmov.f32 s8, s12
	vstr s8, [sp, #184]
.Lgk144_149:
	vldr s12, [sp, #168]
	vmov.f32 s8, s12
.Lgk144_150:
	vmul.f32 s8, s8, s16
.Lgk144_151:
	vldr s12, [sp, #184]
	vmul.f32 s8, s8, s12
.Lgk144_152:
.Lgk144_153:
	vldr s12, [sp, #192]
	vmov.f32 s4, s12
	vstr s4, [sp, #200]
.Lgk144_154:
	vldr s12, [sp, #200]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #200]
.Lgk144_155:
	vldr s12, [sp, #200]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #200]
.Lgk144_156:
	vldr s12, [sp, #200]
	vadd.f32 s8, s8, s12
.Lgk144_157:
	vldr s12, [sp, #208]
	vmov.f32 s4, s12
.Lgk144_158:
	vmul.f32 s4, s4, s0
.Lgk144_159:
	vmul.f32 s4, s4, s28
.Lgk144_160:
	vadd.f32 s8, s8, s4
.Lgk144_161:
.Lgk144_162:
	vldr s12, [sp, #168]
	vmov.f32 s4, s12
.Lgk144_163:
	vmul.f32 s4, s4, s20
.Lgk144_164:
	vmul.f32 s4, s4, s28
.Lgk144_165:
.Lgk144_166:
	vldr s12, [sp, #208]
	vmov.f32 s20, s12
.Lgk144_167:
	vmul.f32 s20, s20, s16
.Lgk144_168:
	vmul.f32 s20, s20, s24
.Lgk144_169:
	vadd.f32 s4, s4, s20
.Lgk144_170:
	vldr s12, [sp, #192]
	vmov.f32 s16, s12
.Lgk144_171:
	vmul.f32 s16, s16, s0
.Lgk144_172:
	vldr s12, [sp, #184]
	vmul.f32 s16, s16, s12
.Lgk144_173:
	vadd.f32 s4, s4, s16
.Lgk144_174:
	vsub.f32 s8, s8, s4
.Lgk144_175:
	ldr r12, =gk_static_133
	vldr s4, [r12]
.Lgk144_176:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_180
.Lgk144_177:
.Lgk144_178:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_179:
	b .Lgk144_189
.Lgk144_180:
	ldr r3, =0x7f7fffff
.Lgk144_181:
	ldr r2, =0x80000000
.Lgk144_182:
	vmov r1, s8
.Lgk144_183:
	and r1, r1, r2
.Lgk144_184:
	eor r3, r3, r1
.Lgk144_185:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_186:
	and r1, r1, r2
.Lgk144_187:
	eor r3, r3, r1
.Lgk144_188:
	vmov s8, r3
.Lgk144_189:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vstr s8, [r12]
.Lgk144_190:
.Lgk144_191:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
	vstr s12, [sp, #224]
.Lgk144_192:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s12, [r12]
	vstr s12, [sp, #240]
.Lgk144_193:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s4, [r12]
.Lgk144_194:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk144_195:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk144_196:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s20, [r12]
.Lgk144_197:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_198:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_199:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #216]
.Lgk144_200:
	vldr s12, [sp, #224]
	vmov.f32 s8, s12
	vstr s8, [sp, #232]
.Lgk144_201:
	vldr s12, [sp, #240]
	vmov.f32 s8, s12
	vstr s8, [sp, #256]
.Lgk144_202:
	vstr s4, [sp, #272]
.Lgk144_203:
.Lgk144_204:
.Lgk144_205:
.Lgk144_206:
.Lgk144_207:
.Lgk144_208:
	vldr s12, [sp, #216]
	vmov.f32 s8, s12
	vstr s8, [sp, #248]
.Lgk144_209:
	vldr s12, [sp, #232]
	vmov.f32 s8, s12
.Lgk144_210:
	vmul.f32 s8, s8, s16
.Lgk144_211:
	vldr s12, [sp, #248]
	vmul.f32 s8, s8, s12
.Lgk144_212:
.Lgk144_213:
	vldr s12, [sp, #256]
	vmov.f32 s4, s12
	vstr s4, [sp, #264]
.Lgk144_214:
	vldr s12, [sp, #264]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #264]
.Lgk144_215:
	vldr s12, [sp, #264]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #264]
.Lgk144_216:
	vldr s12, [sp, #264]
	vadd.f32 s8, s8, s12
.Lgk144_217:
	vldr s12, [sp, #272]
	vmov.f32 s4, s12
.Lgk144_218:
	vmul.f32 s4, s4, s0
.Lgk144_219:
	vmul.f32 s4, s4, s28
.Lgk144_220:
	vadd.f32 s8, s8, s4
.Lgk144_221:
.Lgk144_222:
	vldr s12, [sp, #232]
	vmov.f32 s4, s12
.Lgk144_223:
	vmul.f32 s4, s4, s20
.Lgk144_224:
	vmul.f32 s4, s4, s28
.Lgk144_225:
.Lgk144_226:
	vldr s12, [sp, #272]
	vmov.f32 s20, s12
.Lgk144_227:
	vmul.f32 s20, s20, s16
.Lgk144_228:
	vmul.f32 s20, s20, s24
.Lgk144_229:
	vadd.f32 s4, s4, s20
.Lgk144_230:
	vldr s12, [sp, #256]
	vmov.f32 s16, s12
.Lgk144_231:
	vmul.f32 s16, s16, s0
.Lgk144_232:
	vldr s12, [sp, #248]
	vmul.f32 s16, s16, s12
.Lgk144_233:
	vadd.f32 s4, s4, s16
.Lgk144_234:
	vsub.f32 s8, s8, s4
.Lgk144_235:
	ldr r12, =gk_static_134
	vldr s4, [r12]
.Lgk144_236:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_240
.Lgk144_237:
.Lgk144_238:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_239:
	b .Lgk144_249
.Lgk144_240:
	ldr r3, =0x7f7fffff
.Lgk144_241:
	ldr r2, =0x80000000
.Lgk144_242:
	vmov r1, s8
.Lgk144_243:
	and r1, r1, r2
.Lgk144_244:
	eor r3, r3, r1
.Lgk144_245:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_246:
	and r1, r1, r2
.Lgk144_247:
	eor r3, r3, r1
.Lgk144_248:
	vmov s8, r3
.Lgk144_249:
	ldr r12, =gk_static_135
	vldr s12, [r12]
.Lgk144_250:
	vsub.f32 s12, s12, s8
.Lgk144_251:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk144_252:
.Lgk144_253:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #288]
.Lgk144_254:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #304]
.Lgk144_255:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_256:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s0, [r12]
.Lgk144_257:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk144_258:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk144_259:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s24, [r12]
.Lgk144_260:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk144_261:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #280]
.Lgk144_262:
	vldr s12, [sp, #288]
	vmov.f32 s8, s12
	vstr s8, [sp, #296]
.Lgk144_263:
	vldr s12, [sp, #304]
	vmov.f32 s8, s12
	vstr s8, [sp, #320]
.Lgk144_264:
	vstr s4, [sp, #336]
.Lgk144_265:
.Lgk144_266:
.Lgk144_267:
.Lgk144_268:
.Lgk144_269:
.Lgk144_270:
	vldr s12, [sp, #280]
	vmov.f32 s8, s12
	vstr s8, [sp, #312]
.Lgk144_271:
	vldr s12, [sp, #296]
	vmov.f32 s8, s12
.Lgk144_272:
	vmul.f32 s8, s8, s16
.Lgk144_273:
	vldr s12, [sp, #312]
	vmul.f32 s8, s8, s12
.Lgk144_274:
.Lgk144_275:
	vldr s12, [sp, #320]
	vmov.f32 s4, s12
	vstr s4, [sp, #328]
.Lgk144_276:
	vldr s12, [sp, #328]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #328]
.Lgk144_277:
	vldr s12, [sp, #328]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #328]
.Lgk144_278:
	vldr s12, [sp, #328]
	vadd.f32 s8, s8, s12
.Lgk144_279:
	vldr s12, [sp, #336]
	vmov.f32 s4, s12
.Lgk144_280:
	vmul.f32 s4, s4, s0
.Lgk144_281:
	vmul.f32 s4, s4, s28
.Lgk144_282:
	vadd.f32 s8, s8, s4
.Lgk144_283:
.Lgk144_284:
	vldr s12, [sp, #296]
	vmov.f32 s4, s12
.Lgk144_285:
	vmul.f32 s4, s4, s20
.Lgk144_286:
	vmul.f32 s4, s4, s28
.Lgk144_287:
.Lgk144_288:
	vldr s12, [sp, #336]
	vmov.f32 s20, s12
.Lgk144_289:
	vmul.f32 s20, s20, s16
.Lgk144_290:
	vmul.f32 s20, s20, s24
.Lgk144_291:
	vadd.f32 s4, s4, s20
.Lgk144_292:
	vldr s12, [sp, #320]
	vmov.f32 s16, s12
.Lgk144_293:
	vmul.f32 s16, s16, s0
.Lgk144_294:
	vldr s12, [sp, #312]
	vmul.f32 s16, s16, s12
.Lgk144_295:
	vadd.f32 s4, s4, s16
.Lgk144_296:
	vsub.f32 s8, s8, s4
.Lgk144_297:
	ldr r12, =gk_static_136
	vldr s4, [r12]
.Lgk144_298:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_302
.Lgk144_299:
.Lgk144_300:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_301:
	b .Lgk144_311
.Lgk144_302:
	ldr r3, =0x7f7fffff
.Lgk144_303:
	ldr r2, =0x80000000
.Lgk144_304:
	vmov r1, s8
.Lgk144_305:
	and r1, r1, r2
.Lgk144_306:
	eor r3, r3, r1
.Lgk144_307:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_308:
	and r1, r1, r2
.Lgk144_309:
	eor r3, r3, r1
.Lgk144_310:
	vmov s8, r3
.Lgk144_311:
	ldr r12, =gk_static_137
	vldr s12, [r12]
.Lgk144_312:
	vsub.f32 s12, s12, s8
.Lgk144_313:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #16
	vstr s12, [r12]
.Lgk144_314:
.Lgk144_315:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #352]
.Lgk144_316:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #368]
.Lgk144_317:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_318:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk144_319:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk144_320:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk144_321:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
	b .Lgkpool_3
	.ltorg
.Lgkpool_3:
.Lgk144_322:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk144_323:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #344]
.Lgk144_324:
	vldr s12, [sp, #352]
	vmov.f32 s8, s12
	vstr s8, [sp, #360]
.Lgk144_325:
	vldr s12, [sp, #368]
	vmov.f32 s8, s12
	vstr s8, [sp, #384]
.Lgk144_326:
	vstr s4, [sp, #400]
.Lgk144_327:
.Lgk144_328:
.Lgk144_329:
.Lgk144_330:
.Lgk144_331:
.Lgk144_332:
	vldr s12, [sp, #344]
	vmov.f32 s8, s12
	vstr s8, [sp, #376]
.Lgk144_333:
	vldr s12, [sp, #360]
	vmov.f32 s8, s12
.Lgk144_334:
	vmul.f32 s8, s8, s16
.Lgk144_335:
	vldr s12, [sp, #376]
	vmul.f32 s8, s8, s12
.Lgk144_336:
.Lgk144_337:
	vldr s12, [sp, #384]
	vmov.f32 s4, s12
	vstr s4, [sp, #392]
.Lgk144_338:
	vldr s12, [sp, #392]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #392]
.Lgk144_339:
	vldr s12, [sp, #392]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #392]
.Lgk144_340:
	vldr s12, [sp, #392]
	vadd.f32 s8, s8, s12
.Lgk144_341:
	vldr s12, [sp, #400]
	vmov.f32 s4, s12
.Lgk144_342:
	vmul.f32 s4, s4, s0
.Lgk144_343:
	vmul.f32 s4, s4, s28
.Lgk144_344:
	vadd.f32 s8, s8, s4
.Lgk144_345:
.Lgk144_346:
	vldr s12, [sp, #360]
	vmov.f32 s4, s12
.Lgk144_347:
	vmul.f32 s4, s4, s20
.Lgk144_348:
	vmul.f32 s4, s4, s28
.Lgk144_349:
.Lgk144_350:
	vldr s12, [sp, #400]
	vmov.f32 s20, s12
.Lgk144_351:
	vmul.f32 s20, s20, s16
.Lgk144_352:
	vmul.f32 s20, s20, s24
.Lgk144_353:
	vadd.f32 s4, s4, s20
.Lgk144_354:
	vldr s12, [sp, #384]
	vmov.f32 s16, s12
.Lgk144_355:
	vmul.f32 s16, s16, s0
.Lgk144_356:
	vldr s12, [sp, #376]
	vmul.f32 s16, s16, s12
.Lgk144_357:
	vadd.f32 s4, s4, s16
.Lgk144_358:
	vsub.f32 s8, s8, s4
.Lgk144_359:
	ldr r12, =gk_static_138
	vldr s4, [r12]
.Lgk144_360:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_364
.Lgk144_361:
.Lgk144_362:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_363:
	b .Lgk144_373
.Lgk144_364:
	ldr r3, =0x7f7fffff
.Lgk144_365:
	ldr r2, =0x80000000
.Lgk144_366:
	vmov r1, s8
.Lgk144_367:
	and r1, r1, r2
.Lgk144_368:
	eor r3, r3, r1
.Lgk144_369:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_370:
	and r1, r1, r2
.Lgk144_371:
	eor r3, r3, r1
.Lgk144_372:
	vmov s8, r3
.Lgk144_373:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vstr s8, [r12]
.Lgk144_374:
.Lgk144_375:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #416]
.Lgk144_376:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #432]
.Lgk144_377:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_378:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk144_379:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk144_380:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk144_381:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_382:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_383:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #408]
.Lgk144_384:
	vldr s12, [sp, #416]
	vmov.f32 s8, s12
	vstr s8, [sp, #424]
.Lgk144_385:
	vldr s12, [sp, #432]
	vmov.f32 s8, s12
	vstr s8, [sp, #448]
.Lgk144_386:
	vstr s4, [sp, #464]
.Lgk144_387:
.Lgk144_388:
.Lgk144_389:
.Lgk144_390:
.Lgk144_391:
.Lgk144_392:
	vldr s12, [sp, #408]
	vmov.f32 s8, s12
	vstr s8, [sp, #440]
.Lgk144_393:
	vldr s12, [sp, #424]
	vmov.f32 s8, s12
.Lgk144_394:
	vmul.f32 s8, s8, s16
.Lgk144_395:
	vldr s12, [sp, #440]
	vmul.f32 s8, s8, s12
.Lgk144_396:
.Lgk144_397:
	vldr s12, [sp, #448]
	vmov.f32 s4, s12
	vstr s4, [sp, #456]
.Lgk144_398:
	vldr s12, [sp, #456]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #456]
.Lgk144_399:
	vldr s12, [sp, #456]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #456]
.Lgk144_400:
	vldr s12, [sp, #456]
	vadd.f32 s8, s8, s12
.Lgk144_401:
	vldr s12, [sp, #464]
	vmov.f32 s4, s12
.Lgk144_402:
	vmul.f32 s4, s4, s0
.Lgk144_403:
	vmul.f32 s4, s4, s28
.Lgk144_404:
	vadd.f32 s8, s8, s4
.Lgk144_405:
.Lgk144_406:
	vldr s12, [sp, #424]
	vmov.f32 s4, s12
.Lgk144_407:
	vmul.f32 s4, s4, s20
.Lgk144_408:
	vmul.f32 s4, s4, s28
.Lgk144_409:
.Lgk144_410:
	vldr s12, [sp, #464]
	vmov.f32 s20, s12
.Lgk144_411:
	vmul.f32 s20, s20, s16
.Lgk144_412:
	vmul.f32 s20, s20, s24
.Lgk144_413:
	vadd.f32 s4, s4, s20
.Lgk144_414:
	vldr s12, [sp, #448]
	vmov.f32 s16, s12
.Lgk144_415:
	vmul.f32 s16, s16, s0
.Lgk144_416:
	vldr s12, [sp, #440]
	vmul.f32 s16, s16, s12
.Lgk144_417:
	vadd.f32 s4, s4, s16
.Lgk144_418:
	vsub.f32 s8, s8, s4
.Lgk144_419:
	ldr r12, =gk_static_139
	vldr s4, [r12]
.Lgk144_420:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_424
.Lgk144_421:
.Lgk144_422:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_423:
	b .Lgk144_433
.Lgk144_424:
	ldr r3, =0x7f7fffff
.Lgk144_425:
	ldr r2, =0x80000000
.Lgk144_426:
	vmov r1, s8
.Lgk144_427:
	and r1, r1, r2
.Lgk144_428:
	eor r3, r3, r1
.Lgk144_429:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_430:
	and r1, r1, r2
.Lgk144_431:
	eor r3, r3, r1
.Lgk144_432:
	vmov s8, r3
.Lgk144_433:
	ldr r12, =gk_static_140
	vldr s12, [r12]
.Lgk144_434:
	vsub.f32 s12, s12, s8
.Lgk144_435:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #24
	vstr s12, [r12]
.Lgk144_436:
.Lgk144_437:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #480]
.Lgk144_438:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #496]
.Lgk144_439:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk144_440:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk144_441:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk144_442:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s20, [r12]
.Lgk144_443:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_444:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_445:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #472]
.Lgk144_446:
	vldr s12, [sp, #480]
	vmov.f32 s8, s12
	vstr s8, [sp, #488]
.Lgk144_447:
	vldr s12, [sp, #496]
	vmov.f32 s8, s12
	vstr s8, [sp, #512]
.Lgk144_448:
	vstr s4, [sp, #528]
.Lgk144_449:
.Lgk144_450:
.Lgk144_451:
.Lgk144_452:
.Lgk144_453:
.Lgk144_454:
	vldr s12, [sp, #472]
	vmov.f32 s8, s12
	vstr s8, [sp, #504]
.Lgk144_455:
	vldr s12, [sp, #488]
	vmov.f32 s8, s12
.Lgk144_456:
	vmul.f32 s8, s8, s16
.Lgk144_457:
	vldr s12, [sp, #504]
	vmul.f32 s8, s8, s12
.Lgk144_458:
.Lgk144_459:
	vldr s12, [sp, #512]
	vmov.f32 s4, s12
	vstr s4, [sp, #520]
.Lgk144_460:
	vldr s12, [sp, #520]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #520]
.Lgk144_461:
	vldr s12, [sp, #520]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #520]
.Lgk144_462:
	vldr s12, [sp, #520]
	vadd.f32 s8, s8, s12
.Lgk144_463:
	vldr s12, [sp, #528]
	vmov.f32 s4, s12
.Lgk144_464:
	vmul.f32 s4, s4, s0
.Lgk144_465:
	vmul.f32 s4, s4, s28
.Lgk144_466:
	vadd.f32 s8, s8, s4
.Lgk144_467:
.Lgk144_468:
	vldr s12, [sp, #488]
	vmov.f32 s4, s12
.Lgk144_469:
	vmul.f32 s4, s4, s20
.Lgk144_470:
	vmul.f32 s4, s4, s28
.Lgk144_471:
.Lgk144_472:
	vldr s12, [sp, #528]
	vmov.f32 s20, s12
.Lgk144_473:
	vmul.f32 s20, s20, s16
.Lgk144_474:
	vmul.f32 s20, s20, s24
.Lgk144_475:
	vadd.f32 s4, s4, s20
.Lgk144_476:
	vldr s12, [sp, #512]
	vmov.f32 s16, s12
.Lgk144_477:
	vmul.f32 s16, s16, s0
.Lgk144_478:
	vldr s12, [sp, #504]
	vmul.f32 s16, s16, s12
.Lgk144_479:
	vadd.f32 s4, s4, s16
.Lgk144_480:
	vsub.f32 s8, s8, s4
.Lgk144_481:
	ldr r12, =gk_static_141
	vldr s4, [r12]
.Lgk144_482:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_486
.Lgk144_483:
.Lgk144_484:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_485:
	b .Lgk144_495
.Lgk144_486:
	ldr r3, =0x7f7fffff
.Lgk144_487:
	ldr r2, =0x80000000
.Lgk144_488:
	vmov r1, s8
.Lgk144_489:
	and r1, r1, r2
.Lgk144_490:
	eor r3, r3, r1
.Lgk144_491:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_492:
	and r1, r1, r2
.Lgk144_493:
	eor r3, r3, r1
.Lgk144_494:
	vmov s8, r3
.Lgk144_495:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #28
	vstr s8, [r12]
.Lgk144_496:
.Lgk144_497:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #544]
.Lgk144_498:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #560]
.Lgk144_499:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_500:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s0, [r12]
.Lgk144_501:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk144_502:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk144_503:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s24, [r12]
.Lgk144_504:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk144_505:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #536]
.Lgk144_506:
	vldr s12, [sp, #544]
	vmov.f32 s8, s12
	vstr s8, [sp, #552]
.Lgk144_507:
	vldr s12, [sp, #560]
	vmov.f32 s8, s12
	vstr s8, [sp, #576]
.Lgk144_508:
	vstr s4, [sp, #592]
.Lgk144_509:
.Lgk144_510:
.Lgk144_511:
.Lgk144_512:
.Lgk144_513:
.Lgk144_514:
	vldr s12, [sp, #536]
	vmov.f32 s8, s12
	vstr s8, [sp, #568]
.Lgk144_515:
	vldr s12, [sp, #552]
	vmov.f32 s8, s12
.Lgk144_516:
	vmul.f32 s8, s8, s16
.Lgk144_517:
	vldr s12, [sp, #568]
	vmul.f32 s8, s8, s12
.Lgk144_518:
.Lgk144_519:
	vldr s12, [sp, #576]
	vmov.f32 s4, s12
	vstr s4, [sp, #584]
.Lgk144_520:
	vldr s12, [sp, #584]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #584]
.Lgk144_521:
	vldr s12, [sp, #584]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #584]
.Lgk144_522:
	vldr s12, [sp, #584]
	vadd.f32 s8, s8, s12
.Lgk144_523:
	vldr s12, [sp, #592]
	vmov.f32 s4, s12
.Lgk144_524:
	vmul.f32 s4, s4, s0
.Lgk144_525:
	vmul.f32 s4, s4, s28
.Lgk144_526:
	vadd.f32 s8, s8, s4
.Lgk144_527:
.Lgk144_528:
	vldr s12, [sp, #552]
	vmov.f32 s4, s12
.Lgk144_529:
	vmul.f32 s4, s4, s20
.Lgk144_530:
	vmul.f32 s4, s4, s28
.Lgk144_531:
.Lgk144_532:
	vldr s12, [sp, #592]
	vmov.f32 s20, s12
.Lgk144_533:
	vmul.f32 s20, s20, s16
.Lgk144_534:
	vmul.f32 s20, s20, s24
.Lgk144_535:
	vadd.f32 s4, s4, s20
.Lgk144_536:
	vldr s12, [sp, #576]
	vmov.f32 s16, s12
.Lgk144_537:
	vmul.f32 s16, s16, s0
.Lgk144_538:
	vldr s12, [sp, #568]
	vmul.f32 s16, s16, s12
.Lgk144_539:
	vadd.f32 s4, s4, s16
.Lgk144_540:
	vsub.f32 s8, s8, s4
.Lgk144_541:
	ldr r12, =gk_static_142
	vldr s4, [r12]
.Lgk144_542:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_546
.Lgk144_543:
.Lgk144_544:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_545:
	b .Lgk144_555
.Lgk144_546:
	ldr r3, =0x7f7fffff
.Lgk144_547:
	ldr r2, =0x80000000
.Lgk144_548:
	vmov r1, s8
.Lgk144_549:
	and r1, r1, r2
.Lgk144_550:
	eor r3, r3, r1
.Lgk144_551:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_552:
	and r1, r1, r2
.Lgk144_553:
	eor r3, r3, r1
.Lgk144_554:
	vmov s8, r3
.Lgk144_555:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #32
	vstr s8, [r12]
.Lgk144_556:
.Lgk144_557:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #608]
.Lgk144_558:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #624]
.Lgk144_559:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_560:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk144_561:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk144_562:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk144_563:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_564:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk144_565:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #600]
.Lgk144_566:
	vldr s12, [sp, #608]
	vmov.f32 s8, s12
	vstr s8, [sp, #616]
.Lgk144_567:
	vldr s12, [sp, #624]
	vmov.f32 s8, s12
	vstr s8, [sp, #640]
.Lgk144_568:
	vstr s4, [sp, #656]
.Lgk144_569:
.Lgk144_570:
.Lgk144_571:
.Lgk144_572:
.Lgk144_573:
.Lgk144_574:
	vldr s12, [sp, #600]
	vmov.f32 s8, s12
	vstr s8, [sp, #632]
.Lgk144_575:
	vldr s12, [sp, #616]
	vmov.f32 s8, s12
.Lgk144_576:
	vmul.f32 s8, s8, s16
.Lgk144_577:
	vldr s12, [sp, #632]
	vmul.f32 s8, s8, s12
.Lgk144_578:
.Lgk144_579:
	vldr s12, [sp, #640]
	vmov.f32 s4, s12
	vstr s4, [sp, #648]
.Lgk144_580:
	vldr s12, [sp, #648]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #648]
.Lgk144_581:
	vldr s12, [sp, #648]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #648]
.Lgk144_582:
	vldr s12, [sp, #648]
	vadd.f32 s8, s8, s12
.Lgk144_583:
	vldr s12, [sp, #656]
	vmov.f32 s4, s12
.Lgk144_584:
	vmul.f32 s4, s4, s0
.Lgk144_585:
	vmul.f32 s4, s4, s28
.Lgk144_586:
	vadd.f32 s8, s8, s4
.Lgk144_587:
.Lgk144_588:
	vldr s12, [sp, #616]
	vmov.f32 s4, s12
.Lgk144_589:
	vmul.f32 s4, s4, s20
.Lgk144_590:
	vmul.f32 s4, s4, s28
.Lgk144_591:
.Lgk144_592:
	vldr s12, [sp, #656]
	vmov.f32 s20, s12
.Lgk144_593:
	vmul.f32 s20, s20, s16
.Lgk144_594:
	vmul.f32 s20, s20, s24
.Lgk144_595:
	vadd.f32 s4, s4, s20
.Lgk144_596:
	vldr s12, [sp, #640]
	vmov.f32 s16, s12
.Lgk144_597:
	vmul.f32 s16, s16, s0
.Lgk144_598:
	vldr s12, [sp, #632]
	vmul.f32 s16, s16, s12
.Lgk144_599:
	vadd.f32 s4, s4, s16
.Lgk144_600:
	vsub.f32 s8, s8, s4
.Lgk144_601:
	ldr r12, =gk_static_143
	vldr s4, [r12]
.Lgk144_602:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_606
.Lgk144_603:
.Lgk144_604:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_605:
	b .Lgk144_615
.Lgk144_606:
	ldr r3, =0x7f7fffff
.Lgk144_607:
	ldr r2, =0x80000000
.Lgk144_608:
	vmov r1, s8
.Lgk144_609:
	and r1, r1, r2
.Lgk144_610:
	eor r3, r3, r1
.Lgk144_611:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_612:
	and r1, r1, r2
.Lgk144_613:
	eor r3, r3, r1
.Lgk144_614:
	vmov s8, r3
.Lgk144_615:
	ldr r12, =gk_static_144
	vldr s12, [r12]
.Lgk144_616:
	vsub.f32 s12, s12, s8
.Lgk144_617:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vstr s12, [r12]
.Lgk144_618:
.Lgk144_619:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #672]
.Lgk144_620:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #688]
.Lgk144_621:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_622:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk144_623:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk144_624:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk144_625:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_626:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_627:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #664]
.Lgk144_628:
	vldr s12, [sp, #672]
	vmov.f32 s8, s12
	vstr s8, [sp, #680]
.Lgk144_629:
	vldr s12, [sp, #688]
	vmov.f32 s8, s12
	vstr s8, [sp, #704]
.Lgk144_630:
	vstr s4, [sp, #720]
.Lgk144_631:
.Lgk144_632:
.Lgk144_633:
.Lgk144_634:
.Lgk144_635:
.Lgk144_636:
	vldr s12, [sp, #664]
	vmov.f32 s8, s12
	vstr s8, [sp, #696]
.Lgk144_637:
	vldr s12, [sp, #680]
	vmov.f32 s8, s12
.Lgk144_638:
	vmul.f32 s8, s8, s16
.Lgk144_639:
	vldr s12, [sp, #696]
	vmul.f32 s8, s8, s12
.Lgk144_640:
.Lgk144_641:
	vldr s12, [sp, #704]
	vmov.f32 s4, s12
	vstr s4, [sp, #712]
.Lgk144_642:
	vldr s12, [sp, #712]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #712]
.Lgk144_643:
	vldr s12, [sp, #712]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #712]
.Lgk144_644:
	vldr s12, [sp, #712]
	vadd.f32 s8, s8, s12
.Lgk144_645:
	vldr s12, [sp, #720]
	vmov.f32 s4, s12
.Lgk144_646:
	vmul.f32 s4, s4, s0
.Lgk144_647:
	vmul.f32 s4, s4, s28
.Lgk144_648:
	vadd.f32 s8, s8, s4
.Lgk144_649:
.Lgk144_650:
	vldr s12, [sp, #680]
	vmov.f32 s4, s12
.Lgk144_651:
	vmul.f32 s4, s4, s20
.Lgk144_652:
	vmul.f32 s4, s4, s28
.Lgk144_653:
.Lgk144_654:
	vldr s12, [sp, #720]
	vmov.f32 s20, s12
.Lgk144_655:
	vmul.f32 s20, s20, s16
.Lgk144_656:
	vmul.f32 s20, s20, s24
.Lgk144_657:
	vadd.f32 s4, s4, s20
.Lgk144_658:
	vldr s12, [sp, #704]
	vmov.f32 s16, s12
.Lgk144_659:
	vmul.f32 s16, s16, s0
.Lgk144_660:
	vldr s12, [sp, #696]
	vmul.f32 s16, s16, s12
	b .Lgkpool_4
	.ltorg
.Lgkpool_4:
.Lgk144_661:
	vadd.f32 s4, s4, s16
.Lgk144_662:
	vsub.f32 s8, s8, s4
.Lgk144_663:
	ldr r12, =gk_static_145
	vldr s4, [r12]
.Lgk144_664:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_668
.Lgk144_665:
.Lgk144_666:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_667:
	b .Lgk144_677
.Lgk144_668:
	ldr r3, =0x7f7fffff
.Lgk144_669:
	ldr r2, =0x80000000
.Lgk144_670:
	vmov r1, s8
.Lgk144_671:
	and r1, r1, r2
.Lgk144_672:
	eor r3, r3, r1
.Lgk144_673:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_674:
	and r1, r1, r2
.Lgk144_675:
	eor r3, r3, r1
.Lgk144_676:
	vmov s8, r3
.Lgk144_677:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #40
	vstr s8, [r12]
.Lgk144_678:
.Lgk144_679:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #736]
.Lgk144_680:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #752]
.Lgk144_681:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk144_682:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk144_683:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk144_684:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk144_685:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk144_686:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk144_687:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #728]
.Lgk144_688:
	vldr s12, [sp, #736]
	vmov.f32 s8, s12
	vstr s8, [sp, #744]
.Lgk144_689:
	vldr s12, [sp, #752]
	vmov.f32 s8, s12
	vstr s8, [sp, #768]
.Lgk144_690:
	vstr s4, [sp, #784]
.Lgk144_691:
.Lgk144_692:
.Lgk144_693:
.Lgk144_694:
.Lgk144_695:
.Lgk144_696:
	vldr s12, [sp, #728]
	vmov.f32 s8, s12
	vstr s8, [sp, #760]
.Lgk144_697:
	vldr s12, [sp, #744]
	vmov.f32 s8, s12
.Lgk144_698:
	vmul.f32 s8, s8, s16
.Lgk144_699:
	vldr s12, [sp, #760]
	vmul.f32 s8, s8, s12
.Lgk144_700:
.Lgk144_701:
	vldr s12, [sp, #768]
	vmov.f32 s4, s12
	vstr s4, [sp, #776]
.Lgk144_702:
	vldr s12, [sp, #776]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #776]
.Lgk144_703:
	vldr s12, [sp, #776]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #776]
.Lgk144_704:
	vldr s12, [sp, #776]
	vadd.f32 s8, s8, s12
.Lgk144_705:
	vldr s12, [sp, #784]
	vmov.f32 s4, s12
.Lgk144_706:
	vmul.f32 s4, s4, s0
.Lgk144_707:
	vmul.f32 s4, s4, s28
.Lgk144_708:
	vadd.f32 s8, s8, s4
.Lgk144_709:
.Lgk144_710:
	vldr s12, [sp, #744]
	vmov.f32 s4, s12
.Lgk144_711:
	vmul.f32 s4, s4, s20
.Lgk144_712:
	vmul.f32 s4, s4, s28
.Lgk144_713:
.Lgk144_714:
	vldr s12, [sp, #784]
	vmov.f32 s20, s12
.Lgk144_715:
	vmul.f32 s20, s20, s16
.Lgk144_716:
	vmul.f32 s20, s20, s24
.Lgk144_717:
	vadd.f32 s4, s4, s20
.Lgk144_718:
	vldr s12, [sp, #768]
	vmov.f32 s16, s12
.Lgk144_719:
	vmul.f32 s16, s16, s0
.Lgk144_720:
	vldr s12, [sp, #760]
	vmul.f32 s16, s16, s12
.Lgk144_721:
	vadd.f32 s4, s4, s16
.Lgk144_722:
	vsub.f32 s8, s8, s4
.Lgk144_723:
	ldr r12, =gk_static_146
	vldr s4, [r12]
.Lgk144_724:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_728
.Lgk144_725:
.Lgk144_726:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_727:
	b .Lgk144_737
.Lgk144_728:
	ldr r3, =0x7f7fffff
.Lgk144_729:
	ldr r2, =0x80000000
.Lgk144_730:
	vmov r1, s8
.Lgk144_731:
	and r1, r1, r2
.Lgk144_732:
	eor r3, r3, r1
.Lgk144_733:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_734:
	and r1, r1, r2
.Lgk144_735:
	eor r3, r3, r1
.Lgk144_736:
	vmov s8, r3
.Lgk144_737:
	ldr r12, =gk_static_147
	vldr s12, [r12]
.Lgk144_738:
	vsub.f32 s12, s12, s8
.Lgk144_739:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #44
	vstr s12, [r12]
.Lgk144_740:
.Lgk144_741:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #800]
.Lgk144_742:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #816]
.Lgk144_743:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_744:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s0, [r12]
.Lgk144_745:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk144_746:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk144_747:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s24, [r12]
.Lgk144_748:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk144_749:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #792]
.Lgk144_750:
	vldr s12, [sp, #800]
	vmov.f32 s8, s12
	vstr s8, [sp, #808]
.Lgk144_751:
	vldr s12, [sp, #816]
	vmov.f32 s8, s12
	vstr s8, [sp, #832]
.Lgk144_752:
	vstr s4, [sp, #848]
.Lgk144_753:
.Lgk144_754:
.Lgk144_755:
.Lgk144_756:
.Lgk144_757:
.Lgk144_758:
	vldr s12, [sp, #792]
	vmov.f32 s8, s12
	vstr s8, [sp, #824]
.Lgk144_759:
	vldr s12, [sp, #808]
	vmov.f32 s8, s12
.Lgk144_760:
	vmul.f32 s8, s8, s16
.Lgk144_761:
	vldr s12, [sp, #824]
	vmul.f32 s8, s8, s12
.Lgk144_762:
.Lgk144_763:
	vldr s12, [sp, #832]
	vmov.f32 s4, s12
	vstr s4, [sp, #840]
.Lgk144_764:
	vldr s12, [sp, #840]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #840]
.Lgk144_765:
	vldr s12, [sp, #840]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #840]
.Lgk144_766:
	vldr s12, [sp, #840]
	vadd.f32 s8, s8, s12
.Lgk144_767:
	vldr s12, [sp, #848]
	vmov.f32 s4, s12
.Lgk144_768:
	vmul.f32 s4, s4, s0
.Lgk144_769:
	vmul.f32 s4, s4, s28
.Lgk144_770:
	vadd.f32 s8, s8, s4
.Lgk144_771:
.Lgk144_772:
	vldr s12, [sp, #808]
	vmov.f32 s4, s12
.Lgk144_773:
	vmul.f32 s4, s4, s20
.Lgk144_774:
	vmul.f32 s4, s4, s28
.Lgk144_775:
.Lgk144_776:
	vldr s12, [sp, #848]
	vmov.f32 s20, s12
.Lgk144_777:
	vmul.f32 s20, s20, s16
.Lgk144_778:
	vmul.f32 s20, s20, s24
.Lgk144_779:
	vadd.f32 s4, s4, s20
.Lgk144_780:
	vldr s12, [sp, #832]
	vmov.f32 s16, s12
.Lgk144_781:
	vmul.f32 s16, s16, s0
.Lgk144_782:
	vldr s12, [sp, #824]
	vmul.f32 s16, s16, s12
.Lgk144_783:
	vadd.f32 s4, s4, s16
.Lgk144_784:
	vsub.f32 s8, s8, s4
.Lgk144_785:
	ldr r12, =gk_static_148
	vldr s4, [r12]
.Lgk144_786:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_790
.Lgk144_787:
.Lgk144_788:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_789:
	b .Lgk144_799
.Lgk144_790:
	ldr r3, =0x7f7fffff
.Lgk144_791:
	ldr r2, =0x80000000
.Lgk144_792:
	vmov r1, s8
.Lgk144_793:
	and r1, r1, r2
.Lgk144_794:
	eor r3, r3, r1
.Lgk144_795:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_796:
	and r1, r1, r2
.Lgk144_797:
	eor r3, r3, r1
.Lgk144_798:
	vmov s8, r3
.Lgk144_799:
	ldr r12, =gk_static_149
	vldr s12, [r12]
.Lgk144_800:
	vsub.f32 s12, s12, s8
.Lgk144_801:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #48
	vstr s12, [r12]
.Lgk144_802:
.Lgk144_803:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #864]
.Lgk144_804:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #880]
.Lgk144_805:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_806:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk144_807:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk144_808:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk144_809:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk144_810:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk144_811:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #856]
.Lgk144_812:
	vldr s12, [sp, #864]
	vmov.f32 s8, s12
	vstr s8, [sp, #872]
.Lgk144_813:
	vldr s12, [sp, #880]
	vmov.f32 s8, s12
	vstr s8, [sp, #896]
.Lgk144_814:
	vstr s4, [sp, #912]
.Lgk144_815:
.Lgk144_816:
.Lgk144_817:
.Lgk144_818:
.Lgk144_819:
.Lgk144_820:
	vldr s12, [sp, #856]
	vmov.f32 s8, s12
	vstr s8, [sp, #888]
.Lgk144_821:
	vldr s12, [sp, #872]
	vmov.f32 s8, s12
.Lgk144_822:
	vmul.f32 s8, s8, s16
.Lgk144_823:
	vldr s12, [sp, #888]
	vmul.f32 s8, s8, s12
.Lgk144_824:
.Lgk144_825:
	vldr s12, [sp, #896]
	vmov.f32 s4, s12
	vstr s4, [sp, #904]
.Lgk144_826:
	vldr s12, [sp, #904]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #904]
.Lgk144_827:
	vldr s12, [sp, #904]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #904]
.Lgk144_828:
	vldr s12, [sp, #904]
	vadd.f32 s8, s8, s12
.Lgk144_829:
	vldr s12, [sp, #912]
	vmov.f32 s4, s12
.Lgk144_830:
	vmul.f32 s4, s4, s0
.Lgk144_831:
	vmul.f32 s4, s4, s28
.Lgk144_832:
	vadd.f32 s8, s8, s4
.Lgk144_833:
.Lgk144_834:
	vldr s12, [sp, #872]
	vmov.f32 s4, s12
.Lgk144_835:
	vmul.f32 s4, s4, s20
.Lgk144_836:
	vmul.f32 s4, s4, s28
.Lgk144_837:
.Lgk144_838:
	vldr s12, [sp, #912]
	vmov.f32 s20, s12
.Lgk144_839:
	vmul.f32 s20, s20, s16
.Lgk144_840:
	vmul.f32 s20, s20, s24
.Lgk144_841:
	vadd.f32 s4, s4, s20
.Lgk144_842:
	vldr s12, [sp, #896]
	vmov.f32 s16, s12
.Lgk144_843:
	vmul.f32 s16, s16, s0
.Lgk144_844:
	vldr s12, [sp, #888]
	vmul.f32 s16, s16, s12
.Lgk144_845:
	vadd.f32 s4, s4, s16
.Lgk144_846:
	vsub.f32 s8, s8, s4
.Lgk144_847:
	ldr r12, =gk_static_150
	vldr s4, [r12]
.Lgk144_848:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_852
.Lgk144_849:
.Lgk144_850:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_851:
	b .Lgk144_861
.Lgk144_852:
	ldr r3, =0x7f7fffff
.Lgk144_853:
	ldr r2, =0x80000000
.Lgk144_854:
	vmov r1, s8
.Lgk144_855:
	and r1, r1, r2
.Lgk144_856:
	eor r3, r3, r1
.Lgk144_857:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_858:
	and r1, r1, r2
.Lgk144_859:
	eor r3, r3, r1
.Lgk144_860:
	vmov s8, r3
.Lgk144_861:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #52
	vstr s8, [r12]
.Lgk144_862:
.Lgk144_863:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #928]
.Lgk144_864:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #944]
.Lgk144_865:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk144_866:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk144_867:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk144_868:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk144_869:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk144_870:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk144_871:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #920]
.Lgk144_872:
	vldr s12, [sp, #928]
	vmov.f32 s8, s12
	vstr s8, [sp, #936]
.Lgk144_873:
	vldr s12, [sp, #944]
	vmov.f32 s8, s12
	vstr s8, [sp, #960]
.Lgk144_874:
	vstr s4, [sp, #976]
.Lgk144_875:
.Lgk144_876:
.Lgk144_877:
.Lgk144_878:
.Lgk144_879:
.Lgk144_880:
	vldr s12, [sp, #920]
	vmov.f32 s8, s12
	vstr s8, [sp, #952]
.Lgk144_881:
	vldr s12, [sp, #936]
	vmov.f32 s8, s12
.Lgk144_882:
	vmul.f32 s8, s8, s16
.Lgk144_883:
	vldr s12, [sp, #952]
	vmul.f32 s8, s8, s12
.Lgk144_884:
.Lgk144_885:
	vldr s12, [sp, #960]
	vmov.f32 s4, s12
	vstr s4, [sp, #968]
.Lgk144_886:
	vldr s12, [sp, #968]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #968]
.Lgk144_887:
	vldr s12, [sp, #968]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #968]
.Lgk144_888:
	vldr s12, [sp, #968]
	vadd.f32 s8, s8, s12
.Lgk144_889:
	vldr s12, [sp, #976]
	vmov.f32 s4, s12
.Lgk144_890:
	vmul.f32 s4, s4, s0
.Lgk144_891:
	vmul.f32 s4, s4, s28
.Lgk144_892:
	vadd.f32 s8, s8, s4
.Lgk144_893:
.Lgk144_894:
	vldr s12, [sp, #936]
	vmov.f32 s4, s12
.Lgk144_895:
	vmul.f32 s4, s4, s20
.Lgk144_896:
	vmul.f32 s4, s4, s28
.Lgk144_897:
.Lgk144_898:
	vldr s12, [sp, #976]
	vmov.f32 s20, s12
.Lgk144_899:
	vmul.f32 s20, s20, s16
.Lgk144_900:
	vmul.f32 s20, s20, s24
.Lgk144_901:
	vadd.f32 s4, s4, s20
.Lgk144_902:
	vldr s12, [sp, #960]
	vmov.f32 s16, s12
.Lgk144_903:
	vmul.f32 s16, s16, s0
.Lgk144_904:
	vldr s12, [sp, #952]
	vmul.f32 s16, s16, s12
.Lgk144_905:
	vadd.f32 s4, s4, s16
.Lgk144_906:
	vsub.f32 s8, s8, s4
.Lgk144_907:
	ldr r12, =gk_static_151
	vldr s4, [r12]
.Lgk144_908:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_912
.Lgk144_909:
.Lgk144_910:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_911:
	b .Lgk144_921
.Lgk144_912:
	ldr r3, =0x7f7fffff
.Lgk144_913:
	ldr r2, =0x80000000
.Lgk144_914:
	vmov r1, s8
.Lgk144_915:
	and r1, r1, r2
.Lgk144_916:
	eor r3, r3, r1
.Lgk144_917:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_918:
	and r1, r1, r2
.Lgk144_919:
	eor r3, r3, r1
.Lgk144_920:
	vmov s8, r3
.Lgk144_921:
	ldr r12, =gk_static_152
	vldr s12, [r12]
.Lgk144_922:
	vsub.f32 s12, s12, s8
.Lgk144_923:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #56
	vstr s12, [r12]
.Lgk144_924:
.Lgk144_925:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #992]
.Lgk144_926:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #1008]
.Lgk144_927:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk144_928:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk144_929:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk144_930:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk144_931:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk144_932:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk144_933:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
	vstr s12, [sp, #984]
.Lgk144_934:
	vldr s12, [sp, #992]
	vmov.f32 s8, s12
	vstr s8, [sp, #1000]
.Lgk144_935:
	vldr s12, [sp, #1008]
	vmov.f32 s8, s12
	add r12, sp, #1024
	vstr s8, [r12]
.Lgk144_936:
	add r12, sp, #1040
	vstr s4, [r12]
.Lgk144_937:
.Lgk144_938:
.Lgk144_939:
.Lgk144_940:
.Lgk144_941:
.Lgk144_942:
	vldr s12, [sp, #984]
	vmov.f32 s8, s12
	vstr s8, [sp, #1016]
.Lgk144_943:
	vldr s12, [sp, #1000]
	vmov.f32 s8, s12
.Lgk144_944:
	vmul.f32 s8, s8, s16
.Lgk144_945:
	vldr s12, [sp, #1016]
	vmul.f32 s8, s8, s12
.Lgk144_946:
.Lgk144_947:
	add r12, sp, #1024
	vldr s12, [r12]
	vmov.f32 s4, s12
	ldr r12, =1032
	add r12, sp, r12
	vstr s4, [r12]
.Lgk144_948:
	ldr r12, =1032
	add r12, sp, r12
	vldr s12, [r12]
	vmul.f32 s12, s12, s20
	ldr r12, =1032
	add r12, sp, r12
	vstr s12, [r12]
.Lgk144_949:
	ldr r12, =1032
	add r12, sp, r12
	vldr s12, [r12]
	vmul.f32 s12, s12, s24
	ldr r12, =1032
	add r12, sp, r12
	vstr s12, [r12]
.Lgk144_950:
	ldr r12, =1032
	add r12, sp, r12
	vldr s12, [r12]
	vadd.f32 s8, s8, s12
.Lgk144_951:
	add r12, sp, #1040
	vldr s12, [r12]
	vmov.f32 s4, s12
.Lgk144_952:
	vmul.f32 s4, s4, s0
.Lgk144_953:
	vmul.f32 s4, s4, s28
.Lgk144_954:
	vadd.f32 s8, s8, s4
.Lgk144_955:
.Lgk144_956:
	vldr s12, [sp, #1000]
	vmov.f32 s4, s12
.Lgk144_957:
	vmul.f32 s4, s4, s20
.Lgk144_958:
	vmul.f32 s4, s4, s28
.Lgk144_959:
.Lgk144_960:
	add r12, sp, #1040
	vldr s12, [r12]
	vmov.f32 s20, s12
.Lgk144_961:
	vmul.f32 s20, s20, s16
.Lgk144_962:
	vmul.f32 s20, s20, s24
.Lgk144_963:
	vadd.f32 s4, s4, s20
.Lgk144_964:
	add r12, sp, #1024
	vldr s12, [r12]
	vmov.f32 s16, s12
.Lgk144_965:
	vmul.f32 s16, s16, s0
.Lgk144_966:
	vldr s12, [sp, #1016]
	vmul.f32 s16, s16, s12
.Lgk144_967:
	vadd.f32 s4, s4, s16
.Lgk144_968:
	vsub.f32 s8, s8, s4
.Lgk144_969:
	ldr r12, =gk_static_153
	vldr s4, [r12]
.Lgk144_970:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk144_974
.Lgk144_971:
.Lgk144_972:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk144_973:
	b .Lgk144_983
.Lgk144_974:
	ldr r3, =0x7f7fffff
.Lgk144_975:
	ldr r2, =0x80000000
.Lgk144_976:
	vmov r1, s8
.Lgk144_977:
	and r1, r1, r2
.Lgk144_978:
	eor r3, r3, r1
.Lgk144_979:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk144_980:
	and r1, r1, r2
.Lgk144_981:
	eor r3, r3, r1
.Lgk144_982:
	vmov s8, r3
.Lgk144_983:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #60
	vstr s8, [r12]
.Lgk144_984:
.Lgk144_985:
.Lgk144_986:
	ldr r0, [sp, #8]
.Lgk144_987:
.Lgk144_988:
	ldr r12, =1048
	add sp, sp, r12
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_4x4_inverse_transpose_bang, .-gkfn_matrix_4x4_inverse_transpose_bang
	.ltorg

	.global gkfn_matrix_y_angle
	.type gkfn_matrix_y_angle, %function
gkfn_matrix_y_angle:
	push {lr}
.Lgk145_0:
.Lgk145_1:
.Lgk145_2:
	ldr r3, =0x20
.Lgk145_3:
	add r3, r3, r0
.Lgk145_4:
.Lgk145_5:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk145_6:
	add r12, r10, r3
	vldr s12, [r12]
.Lgk145_7:
	add r12, r10, r3
	add r12, r12, #8
	vldr s8, [r12]
.Lgk145_8:
	vmov r0, s12
.Lgk145_9:
	vmov r1, s8
.Lgk145_10:
.Lgk145_11:
	add r12, r10, r2
	blx r12
.Lgk145_12:
.Lgk145_13:
.Lgk145_14:
.Lgk145_15:
.Lgk145_16:
	pop {pc}
	.size gkfn_matrix_y_angle, .-gkfn_matrix_y_angle
	.ltorg

	.global gkfn_quaternion_axis_angle_bang
	.type gkfn_quaternion_axis_angle_bang, %function
gkfn_quaternion_axis_angle_bang:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk146_0:
.Lgk146_1:
	mov r5, r0
.Lgk146_2:
	mov r8, r1
.Lgk146_3:
	mov r7, r2
.Lgk146_4:
	mov r6, r3
.Lgk146_5:
.Lgk146_6:
	ldr r12, =gk_static_154
	vldr s20, [r12]
.Lgk146_7:
.Lgk146_8:
	vmov s12, r4
.Lgk146_9:
	vmul.f32 s20, s20, s12
.Lgk146_10:
.Lgk146_11:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk146_12:
	vmov r0, s20
.Lgk146_13:
.Lgk146_14:
	add r12, r10, r3
	blx r12
.Lgk146_15:
.Lgk146_16:
	vmov s16, r0
.Lgk146_17:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk146_18:
	vmov r0, s20
.Lgk146_19:
.Lgk146_20:
	add r12, r10, r3
	blx r12
.Lgk146_21:
.Lgk146_22:
	vmov s12, r0
.Lgk146_23:
	vmov s8, r8
.Lgk146_24:
.Lgk146_25:
	vmul.f32 s8, s8, s16
.Lgk146_26:
	add r12, r10, r5
	vstr s8, [r12]
.Lgk146_27:
	vmov s8, r7
.Lgk146_28:
.Lgk146_29:
	vmul.f32 s8, s8, s16
.Lgk146_30:
	add r12, r10, r5
	add r12, r12, #4
	vstr s8, [r12]
.Lgk146_31:
	vmov s8, r6
.Lgk146_32:
.Lgk146_33:
	vmul.f32 s8, s8, s16
.Lgk146_34:
	add r12, r10, r5
	add r12, r12, #8
	vstr s8, [r12]
.Lgk146_35:
	add r12, r10, r5
	add r12, r12, #12
	vstr s12, [r12]
.Lgk146_36:
.Lgk146_37:
.Lgk146_38:
.Lgk146_39:
	mov r0, r5
.Lgk146_40:
.Lgk146_41:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_axis_angle_bang, .-gkfn_quaternion_axis_angle_bang
	.ltorg

	.global gkfn_quaternion_vector_angle_bang
	.type gkfn_quaternion_vector_angle_bang, %function
gkfn_quaternion_vector_angle_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk147_0:
.Lgk147_1:
	mov r4, r0
.Lgk147_2:
	mov r5, r1
.Lgk147_3:
.Lgk147_4:
	ldr r12, =gk_static_155
	vldr s20, [r12]
.Lgk147_5:
.Lgk147_6:
	vmov s12, r2
.Lgk147_7:
	vmul.f32 s20, s20, s12
.Lgk147_8:
.Lgk147_9:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_10:
	vmov r0, s20
.Lgk147_11:
.Lgk147_12:
	add r12, r10, r3
	blx r12
.Lgk147_13:
.Lgk147_14:
	vmov s16, r0
.Lgk147_15:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_16:
	vmov r0, s20
.Lgk147_17:
.Lgk147_18:
	add r12, r10, r3
	blx r12
.Lgk147_19:
.Lgk147_20:
	vmov s12, r0
.Lgk147_21:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk147_22:
.Lgk147_23:
	vmul.f32 s8, s8, s16
.Lgk147_24:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk147_25:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk147_26:
.Lgk147_27:
	vmul.f32 s8, s8, s16
.Lgk147_28:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk147_29:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk147_30:
.Lgk147_31:
	vmul.f32 s8, s8, s16
.Lgk147_32:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk147_33:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk147_34:
.Lgk147_35:
.Lgk147_36:
.Lgk147_37:
	mov r0, r4
.Lgk147_38:
.Lgk147_39:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_quaternion_vector_angle_bang, .-gkfn_quaternion_vector_angle_bang
	.ltorg

	.global gkfn_vector_angle_lt_quaternion_bang
	.type gkfn_vector_angle_lt_quaternion_bang, %function
gkfn_vector_angle_lt_quaternion_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk148_0:
.Lgk148_1:
	mov r4, r0
.Lgk148_2:
	mov r5, r1
.Lgk148_3:
	ldr r12, =gk_static_156
	vldr s12, [r12]
.Lgk148_4:
.Lgk148_5:
	ldr r12, =gk_static_157
	vldr s8, [r12]
.Lgk148_6:
.Lgk148_7:
	add r12, r10, r5
	add r12, r12, #12
	vldr s4, [r12]
.Lgk148_8:
.Lgk148_9:
	vmov.f32 s0, s8
.Lgk148_10:
	vmov.f32 s16, s4
.Lgk148_11:
	vmul.f32 s16, s16, s4
.Lgk148_12:
	vsub.f32 s0, s0, s16
.Lgk148_13:
	ldr r3, =0x0
.Lgk148_14:
	vmov s16, r3
	vcvt.f32.s32 s16, s16
.Lgk148_15:
	vcmp.f32 s0, s16
	vmrs apsr_nzcv, fpscr
	bge .Lgk148_24
.Lgk148_16:
.Lgk148_17:
	vmov.f32 s0, s4
.Lgk148_18:
	vmul.f32 s0, s0, s4
.Lgk148_19:
	vsub.f32 s8, s8, s0
.Lgk148_20:
	ldr r12, =gk_static_158
	vldr s4, [r12]
.Lgk148_21:
	vsub.f32 s4, s4, s8
.Lgk148_22:
	vmov r3, s4
.Lgk148_23:
	b .Lgk148_29
.Lgk148_24:
.Lgk148_25:
	vmov.f32 s0, s4
.Lgk148_26:
	vmul.f32 s0, s0, s4
.Lgk148_27:
	vsub.f32 s8, s8, s0
.Lgk148_28:
	vmov r3, s8
.Lgk148_29:
	vmov s8, r3
.Lgk148_30:
	vsqrt.f32 s8, s8
.Lgk148_31:
	ldr r12, =gk_static_159
	vldr s4, [r12]
.Lgk148_32:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk148_36
.Lgk148_33:
	vmov.f32 s16, s12
.Lgk148_34:
	vdiv.f32 s16, s16, s8
.Lgk148_35:
	b .Lgk148_45
.Lgk148_36:
	ldr r3, =0x7f7fffff
.Lgk148_37:
	ldr r2, =0x80000000
.Lgk148_38:
	vmov r1, s12
.Lgk148_39:
	and r1, r1, r2
.Lgk148_40:
	eor r3, r3, r1
.Lgk148_41:
	vmov r1, s8
.Lgk148_42:
	and r1, r1, r2
.Lgk148_43:
	eor r3, r3, r1
.Lgk148_44:
	vmov s16, r3
.Lgk148_45:
.Lgk148_46:
	ldr r12, =gk_static_160
	vldr s20, [r12]
.Lgk148_47:
.Lgk148_48:
	ldr r12, =__gk_symoff_acos_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk148_49:
	add r12, r10, r5
	add r12, r12, #12
	vldr s12, [r12]
.Lgk148_50:
	vmov r0, s12
.Lgk148_51:
.Lgk148_52:
	add r12, r10, r3
	blx r12
.Lgk148_53:
.Lgk148_54:
	vmov s12, r0
.Lgk148_55:
	vmul.f32 s20, s20, s12
.Lgk148_56:
.Lgk148_57:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk148_58:
.Lgk148_59:
	vmul.f32 s12, s12, s16
.Lgk148_60:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk148_61:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk148_62:
.Lgk148_63:
	vmul.f32 s12, s12, s16
.Lgk148_64:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk148_65:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk148_66:
.Lgk148_67:
	vmul.f32 s12, s12, s16
.Lgk148_68:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk148_69:
	add r12, r10, r4
	add r12, r12, #12
	vstr s20, [r12]
.Lgk148_70:
.Lgk148_71:
.Lgk148_72:
.Lgk148_73:
.Lgk148_74:
.Lgk148_75:
	mov r0, r4
.Lgk148_76:
.Lgk148_77:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_vector_angle_lt_quaternion_bang, .-gkfn_vector_angle_lt_quaternion_bang
	.ltorg

	.global gkfn_quaternion_zero_bang
	.type gkfn_quaternion_zero_bang, %function
gkfn_quaternion_zero_bang:
	push {lr}
.Lgk149_0:
.Lgk149_1:
.Lgk149_2:
	ldr r3, =0x0
.Lgk149_3:
.Lgk149_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk149_6:
.Lgk149_7:
.Lgk149_8:
	pop {pc}
	.size gkfn_quaternion_zero_bang, .-gkfn_quaternion_zero_bang
	.ltorg

	.global gkfn_quaternion_identity_bang
	.type gkfn_quaternion_identity_bang, %function
gkfn_quaternion_identity_bang:
	push {lr}
.Lgk150_0:
.Lgk150_1:
.Lgk150_2:
	ldr r3, =0x0
.Lgk150_3:
.Lgk150_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk150_6:
	ldr r12, =gk_static_161
	vldr s12, [r12]
.Lgk150_7:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk150_8:
.Lgk150_9:
.Lgk150_10:
	pop {pc}
	.size gkfn_quaternion_identity_bang, .-gkfn_quaternion_identity_bang
	.ltorg

	.global gkfn_quaternion_i_bang
	.type gkfn_quaternion_i_bang, %function
gkfn_quaternion_i_bang:
	push {lr}
.Lgk151_0:
.Lgk151_1:
.Lgk151_2:
	ldr r3, =0x0
.Lgk151_3:
.Lgk151_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk151_6:
	ldr r12, =gk_static_162
	vldr s12, [r12]
.Lgk151_7:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk151_8:
.Lgk151_9:
.Lgk151_10:
	pop {pc}
	.size gkfn_quaternion_i_bang, .-gkfn_quaternion_i_bang
	.ltorg

	.global gkfn_quaternion_j_bang
	.type gkfn_quaternion_j_bang, %function
gkfn_quaternion_j_bang:
	push {lr}
.Lgk152_0:
.Lgk152_1:
.Lgk152_2:
	ldr r3, =0x0
.Lgk152_3:
.Lgk152_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk152_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk152_6:
	ldr r12, =gk_static_163
	vldr s12, [r12]
.Lgk152_7:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk152_8:
.Lgk152_9:
.Lgk152_10:
	pop {pc}
	.size gkfn_quaternion_j_bang, .-gkfn_quaternion_j_bang
	.ltorg

	.global gkfn_quaternion_k_bang
	.type gkfn_quaternion_k_bang, %function
gkfn_quaternion_k_bang:
	push {lr}
.Lgk153_0:
.Lgk153_1:
.Lgk153_2:
	ldr r3, =0x0
.Lgk153_3:
.Lgk153_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk153_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk153_6:
	ldr r12, =gk_static_164
	vldr s12, [r12]
.Lgk153_7:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk153_8:
.Lgk153_9:
.Lgk153_10:
	pop {pc}
	.size gkfn_quaternion_k_bang, .-gkfn_quaternion_k_bang
	.ltorg

	.global gkfn_quaternion_copy_bang
	.type gkfn_quaternion_copy_bang, %function
gkfn_quaternion_copy_bang:
	push {lr}
.Lgk154_0:
.Lgk154_1:
.Lgk154_2:
.Lgk154_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk154_4:
.Lgk154_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk154_6:
.Lgk154_7:
.Lgk154_8:
	pop {pc}
	.size gkfn_quaternion_copy_bang, .-gkfn_quaternion_copy_bang
	.ltorg

	.global gkfn_quaternion_set_bang
	.type gkfn_quaternion_set_bang, %function
gkfn_quaternion_set_bang:
	push {r4, lr}
.Lgk155_0:
.Lgk155_1:
.Lgk155_2:
.Lgk155_3:
.Lgk155_4:
.Lgk155_5:
.Lgk155_6:
	str r1, [r10, r0]
.Lgk155_7:
	add r12, r10, r0
	str r2, [r12, #4]
.Lgk155_8:
	add r12, r10, r0
	str r3, [r12, #8]
.Lgk155_9:
	add r12, r10, r0
	str r4, [r12, #12]
.Lgk155_10:
.Lgk155_11:
.Lgk155_12:
	pop {r4, pc}
	.size gkfn_quaternion_set_bang, .-gkfn_quaternion_set_bang
	.ltorg

	.global gkfn_quaternion_plus_bang
	.type gkfn_quaternion_plus_bang, %function
gkfn_quaternion_plus_bang:
	push {lr}
.Lgk156_0:
.Lgk156_1:
.Lgk156_2:
.Lgk156_3:
.Lgk156_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk156_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk156_6:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk156_7:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk156_8:
.Lgk156_9:
.Lgk156_10:
	pop {pc}
	.size gkfn_quaternion_plus_bang, .-gkfn_quaternion_plus_bang
	.ltorg

	.global gkfn_quaternion__bang
	.type gkfn_quaternion__bang, %function
gkfn_quaternion__bang:
	push {lr}
.Lgk157_0:
.Lgk157_1:
.Lgk157_2:
.Lgk157_3:
.Lgk157_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk157_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk157_6:
	vsub.f32 s12, s12, s8
	vsub.f32 s13, s13, s9
	vsub.f32 s14, s14, s10
	vsub.f32 s15, s15, s11
.Lgk157_7:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk157_8:
.Lgk157_9:
.Lgk157_10:
	pop {pc}
	.size gkfn_quaternion__bang, .-gkfn_quaternion__bang
	.ltorg

	.global gkfn_quaternion_negate_bang
	.type gkfn_quaternion_negate_bang, %function
gkfn_quaternion_negate_bang:
	push {lr}
.Lgk158_0:
.Lgk158_1:
.Lgk158_2:
.Lgk158_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk158_4:
	push {r0}
	vmov r0, s8
	vmov r12, s8
	eor r12, r12, r0
	vmov s8, r12
	pop {r0}
	push {r0}
	vmov r0, s9
	vmov r12, s9
	eor r12, r12, r0
	vmov s9, r12
	pop {r0}
	push {r0}
	vmov r0, s10
	vmov r12, s10
	eor r12, r12, r0
	vmov s10, r12
	pop {r0}
	push {r0}
	vmov r0, s11
	vmov r12, s11
	eor r12, r12, r0
	vmov s11, r12
	pop {r0}
.Lgk158_5:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk158_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk158_7:
.Lgk158_8:
.Lgk158_9:
	pop {pc}
	.size gkfn_quaternion_negate_bang, .-gkfn_quaternion_negate_bang
	.ltorg

	.global gkfn_quaternion_conjugate_bang
	.type gkfn_quaternion_conjugate_bang, %function
gkfn_quaternion_conjugate_bang:
	push {lr}
.Lgk159_0:
.Lgk159_1:
.Lgk159_2:
.Lgk159_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk159_4:
	push {r0}
	vmov r0, s8
	vmov r12, s8
	eor r12, r12, r0
	vmov s8, r12
	pop {r0}
	push {r0}
	vmov r0, s9
	vmov r12, s9
	eor r12, r12, r0
	vmov s9, r12
	pop {r0}
	push {r0}
	vmov r0, s10
	vmov r12, s10
	eor r12, r12, r0
	vmov s10, r12
	pop {r0}
	push {r0}
	vmov r0, s11
	vmov r12, s11
	eor r12, r12, r0
	vmov s11, r12
	pop {r0}
.Lgk159_5:
	vsub.f32 s4, s8, s12
	vsub.f32 s5, s9, s13
	vsub.f32 s6, s10, s14
	vsub.f32 s7, s11, s15
.Lgk159_6:
	vmov.f32 s8, s4
	vmov.f32 s9, s5
	vmov.f32 s10, s6
.Lgk159_7:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk159_8:
	vmov.f32 s11, s15
.Lgk159_9:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk159_10:
.Lgk159_11:
.Lgk159_12:
	pop {pc}
	.size gkfn_quaternion_conjugate_bang, .-gkfn_quaternion_conjugate_bang
	.ltorg

	.global gkfn_quaternion_float_star_bang
	.type gkfn_quaternion_float_star_bang, %function
gkfn_quaternion_float_star_bang:
	push {lr}
.Lgk160_0:
.Lgk160_1:
.Lgk160_2:
.Lgk160_3:
.Lgk160_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk160_5:
	vmov s8, r2
	mov r12, #0
	vmov s9, r12
	vmov s10, r12
	vmov s11, r12
.Lgk160_6:
	vmov.f32 s8, s8
	vmov.f32 s9, s8
	vmov.f32 s10, s8
	vmov.f32 s11, s8
.Lgk160_7:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk160_8:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk160_9:
.Lgk160_10:
.Lgk160_11:
	pop {pc}
	.size gkfn_quaternion_float_star_bang, .-gkfn_quaternion_float_star_bang
	.ltorg

	.global gkfn_quaternion_float_sl_bang
	.type gkfn_quaternion_float_sl_bang, %function
gkfn_quaternion_float_sl_bang:
	push {r4, lr}
.Lgk161_0:
.Lgk161_1:
	mov r4, r0
.Lgk161_2:
.Lgk161_3:
.Lgk161_4:
	ldr r12, =gk_static_165
	vldr s12, [r12]
.Lgk161_5:
	vmov s8, r2
.Lgk161_6:
	ldr r12, =gk_static_166
	vldr s4, [r12]
.Lgk161_7:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_11
.Lgk161_8:
.Lgk161_9:
	vdiv.f32 s12, s12, s8
.Lgk161_10:
	b .Lgk161_20
.Lgk161_11:
	ldr r3, =0x7f7fffff
.Lgk161_12:
	ldr r2, =0x80000000
.Lgk161_13:
	vmov r0, s12
.Lgk161_14:
	and r0, r0, r2
.Lgk161_15:
	eor r3, r3, r0
.Lgk161_16:
	vmov r0, s8
.Lgk161_17:
	and r0, r0, r2
.Lgk161_18:
	eor r3, r3, r0
.Lgk161_19:
	vmov s12, r3
.Lgk161_20:
.Lgk161_21:
	ldr r12, =__gk_symoff_quaternion_float_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk161_22:
	mov r0, r4
.Lgk161_23:
.Lgk161_24:
	vmov r2, s12
.Lgk161_25:
.Lgk161_26:
	add r12, r10, r3
	blx r12
.Lgk161_27:
.Lgk161_28:
.Lgk161_29:
	mov r0, r4
.Lgk161_30:
.Lgk161_31:
	pop {r4, pc}
	.size gkfn_quaternion_float_sl_bang, .-gkfn_quaternion_float_sl_bang
	.ltorg

	.global gkfn_quaternion_norm2
	.type gkfn_quaternion_norm2, %function
gkfn_quaternion_norm2:
	push {lr}
.Lgk162_0:
.Lgk162_1:
.Lgk162_2:
	ldr r12, =0xc390
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk162_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk162_4:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk162_5:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk162_6:
	vadd.f32 s0, s4, s0
	vadd.f32 s1, s5, s1
	vadd.f32 s2, s6, s2
	vadd.f32 s3, s7, s3
.Lgk162_7:
	vmov.f32 s15, s3
.Lgk162_8:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk162_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk162_10:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk162_11:
	vmov.f32 s15, s3
.Lgk162_12:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk162_13:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk162_14:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk162_15:
	vmov.f32 s7, s3
.Lgk162_16:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk162_17:
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk162_18:
	vmov.f32 s12, s4
.Lgk162_19:
	vmov r0, s12
.Lgk162_20:
.Lgk162_21:
.Lgk162_22:
	pop {pc}
	.size gkfn_quaternion_norm2, .-gkfn_quaternion_norm2
	.ltorg

	.global gkfn_quaternion_norm
	.type gkfn_quaternion_norm, %function
gkfn_quaternion_norm:
	push {lr}
.Lgk163_0:
.Lgk163_1:
.Lgk163_2:
	ldr r12, =0xc3a0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk163_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk163_4:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk163_5:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk163_6:
	vadd.f32 s0, s4, s0
	vadd.f32 s1, s5, s1
	vadd.f32 s2, s6, s2
	vadd.f32 s3, s7, s3
.Lgk163_7:
	vmov.f32 s15, s3
.Lgk163_8:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk163_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk163_10:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk163_11:
	vmov.f32 s15, s3
.Lgk163_12:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk163_13:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk163_14:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk163_15:
	vmov.f32 s7, s3
.Lgk163_16:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk163_17:
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk163_18:
	vmov.f32 s12, s4
.Lgk163_19:
	ldr r3, =0x0
.Lgk163_20:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk163_21:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk163_26
.Lgk163_22:
	ldr r12, =gk_static_167
	vldr s8, [r12]
.Lgk163_23:
	vsub.f32 s8, s8, s12
.Lgk163_24:
	vmov r3, s8
.Lgk163_25:
	b .Lgk163_27
.Lgk163_26:
	vmov r3, s12
.Lgk163_27:
	vmov s12, r3
.Lgk163_28:
	vsqrt.f32 s12, s12
.Lgk163_29:
	vmov r0, s12
.Lgk163_30:
.Lgk163_31:
.Lgk163_32:
	pop {pc}
	.size gkfn_quaternion_norm, .-gkfn_quaternion_norm
	.ltorg

	.global gkfn_quaternion_normalize_bang
	.type gkfn_quaternion_normalize_bang, %function
gkfn_quaternion_normalize_bang:
	push {lr}
	vpush {d8, d9}
.Lgk164_0:
.Lgk164_1:
.Lgk164_2:
	ldr r12, =0xc3b0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk164_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk164_4:
	vmul.f32 s0, s4, s4
	vmul.f32 s1, s5, s5
	vmul.f32 s2, s6, s6
	vmul.f32 s3, s7, s7
.Lgk164_5:
	vmov.f32 s16, s2
	vmov.f32 s17, s2
	vmov.f32 s18, s2
	vmov.f32 s19, s2
.Lgk164_6:
	vadd.f32 s16, s0, s16
	vadd.f32 s17, s1, s17
	vadd.f32 s18, s2, s18
	vadd.f32 s19, s3, s19
.Lgk164_7:
	vmov.f32 s15, s19
.Lgk164_8:
	vmov.f32 s16, s1
	vmov.f32 s17, s1
	vmov.f32 s18, s1
	vmov.f32 s19, s1
.Lgk164_9:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk164_10:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk164_11:
	vmov.f32 s15, s19
.Lgk164_12:
	vmov.f32 s16, s0
	vmov.f32 s17, s0
	vmov.f32 s18, s0
	vmov.f32 s19, s0
.Lgk164_13:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk164_14:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk164_15:
	vmov.f32 s3, s19
.Lgk164_16:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk164_17:
	vmov.f32 s8, s3
	vmov.f32 s9, s3
	vmov.f32 s10, s3
	vmov.f32 s11, s3
.Lgk164_18:
	vsqrt.f32 s8, s8
	vsqrt.f32 s9, s9
	vsqrt.f32 s10, s10
	vsqrt.f32 s11, s11
.Lgk164_19:
	vdiv.f32 s12, s12, s8
	vdiv.f32 s13, s13, s9
	vdiv.f32 s14, s14, s10
	vdiv.f32 s15, s15, s11
.Lgk164_20:
	vmul.f32 s0, s4, s12
	vmul.f32 s1, s5, s13
	vmul.f32 s2, s6, s14
	vmul.f32 s3, s7, s15
.Lgk164_21:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk164_22:
.Lgk164_23:
.Lgk164_24:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_normalize_bang, .-gkfn_quaternion_normalize_bang
	.ltorg

	.global gkfn_quaternion_inverse_bang
	.type gkfn_quaternion_inverse_bang, %function
gkfn_quaternion_inverse_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk165_0:
.Lgk165_1:
.Lgk165_2:
.Lgk165_3:
	ldr r12, =0xc3c0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk165_4:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk165_5:
	vmul.f32 s0, s4, s4
	vmul.f32 s1, s5, s5
	vmul.f32 s2, s6, s6
	vmul.f32 s3, s7, s7
.Lgk165_6:
	push {r0}
	vmov r0, s16
	vmov r12, s16
	eor r12, r12, r0
	vmov s16, r12
	pop {r0}
	push {r0}
	vmov r0, s17
	vmov r12, s17
	eor r12, r12, r0
	vmov s17, r12
	pop {r0}
	push {r0}
	vmov r0, s18
	vmov r12, s18
	eor r12, r12, r0
	vmov s18, r12
	pop {r0}
	push {r0}
	vmov r0, s19
	vmov r12, s19
	eor r12, r12, r0
	vmov s19, r12
	pop {r0}
.Lgk165_7:
	vmov.f32 s20, s2
	vmov.f32 s21, s2
	vmov.f32 s22, s2
	vmov.f32 s23, s2
.Lgk165_8:
	vadd.f32 s20, s0, s20
	vadd.f32 s21, s1, s21
	vadd.f32 s22, s2, s22
	vadd.f32 s23, s3, s23
.Lgk165_9:
	vmov.f32 s15, s23
.Lgk165_10:
	vmov.f32 s20, s1
	vmov.f32 s21, s1
	vmov.f32 s22, s1
	vmov.f32 s23, s1
.Lgk165_11:
	vmul.f32 s20, s8, s20
	vmul.f32 s21, s9, s21
	vmul.f32 s22, s10, s22
	vmul.f32 s23, s11, s23
.Lgk165_12:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk165_13:
	vmov.f32 s15, s23
.Lgk165_14:
	vmov.f32 s20, s0
	vmov.f32 s21, s0
	vmov.f32 s22, s0
	vmov.f32 s23, s0
.Lgk165_15:
	vmul.f32 s20, s8, s20
	vmul.f32 s21, s9, s21
	vmul.f32 s22, s10, s22
	vmul.f32 s23, s11, s23
.Lgk165_16:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk165_17:
	vmov.f32 s3, s23
.Lgk165_18:
	vsub.f32 s12, s16, s4
	vsub.f32 s13, s17, s5
	vsub.f32 s14, s18, s6
	vsub.f32 s15, s19, s7
.Lgk165_19:
	vmov.f32 s16, s12
	vmov.f32 s17, s13
	vmov.f32 s18, s14
.Lgk165_20:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk165_21:
	vmov.f32 s8, s3
	vmov.f32 s9, s3
	vmov.f32 s10, s3
	vmov.f32 s11, s3
.Lgk165_22:
	vdiv.f32 s12, s12, s8
	vdiv.f32 s13, s13, s9
	vdiv.f32 s14, s14, s10
	vdiv.f32 s15, s15, s11
.Lgk165_23:
	vadd.f32 s8, s16, s4
	vadd.f32 s9, s17, s5
	vadd.f32 s10, s18, s6
	vadd.f32 s11, s19, s7
.Lgk165_24:
	vmov.f32 s19, s11
.Lgk165_25:
.Lgk165_26:
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk165_27:
	nop
.Lgk165_28:
	nop
.Lgk165_29:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk165_30:
.Lgk165_31:
.Lgk165_32:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_inverse_bang, .-gkfn_quaternion_inverse_bang
	.ltorg

	.global gkfn_quaternion_dot
	.type gkfn_quaternion_dot, %function
gkfn_quaternion_dot:
	push {lr}
.Lgk166_0:
.Lgk166_1:
.Lgk166_2:
.Lgk166_3:
	ldr r12, =0xc3d0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk166_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk166_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk166_6:
	vmul.f32 s4, s4, s0
	vmul.f32 s5, s5, s1
	vmul.f32 s6, s6, s2
	vmul.f32 s7, s7, s3
.Lgk166_7:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk166_8:
	vadd.f32 s0, s4, s0
	vadd.f32 s1, s5, s1
	vadd.f32 s2, s6, s2
	vadd.f32 s3, s7, s3
.Lgk166_9:
	vmov.f32 s15, s3
.Lgk166_10:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk166_11:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk166_12:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk166_13:
	vmov.f32 s15, s3
.Lgk166_14:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk166_15:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk166_16:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk166_17:
	vmov.f32 s7, s3
.Lgk166_18:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk166_19:
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk166_20:
	vmov.f32 s12, s4
.Lgk166_21:
	vmov r0, s12
.Lgk166_22:
.Lgk166_23:
.Lgk166_24:
	pop {pc}
	.size gkfn_quaternion_dot, .-gkfn_quaternion_dot
	.ltorg

	.global gkfn_quaternion_right_mult_matrix_bang
	.type gkfn_quaternion_right_mult_matrix_bang, %function
gkfn_quaternion_right_mult_matrix_bang:
	push {lr}
	vpush {d8, d9}
.Lgk167_0:
.Lgk167_1:
.Lgk167_2:
.Lgk167_3:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk167_4:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk167_5:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk167_6:
	add r12, r10, r1
	add r12, r12, #12
	vldr s0, [r12]
.Lgk167_7:
.Lgk167_8:
.Lgk167_9:
.Lgk167_10:
.Lgk167_11:
	add r12, r10, r0
	vstr s0, [r12]
.Lgk167_12:
	add r12, r10, r0
	add r12, r12, #4
	vstr s4, [r12]
.Lgk167_13:
	ldr r12, =gk_static_168
	vldr s16, [r12]
.Lgk167_14:
	vsub.f32 s16, s16, s8
.Lgk167_15:
	add r12, r10, r0
	add r12, r12, #8
	vstr s16, [r12]
.Lgk167_16:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk167_17:
	ldr r12, =gk_static_169
	vldr s16, [r12]
.Lgk167_18:
	vsub.f32 s16, s16, s4
.Lgk167_19:
	add r12, r10, r0
	add r12, r12, #16
	vstr s16, [r12]
.Lgk167_20:
	add r12, r10, r0
	add r12, r12, #20
	vstr s0, [r12]
.Lgk167_21:
	add r12, r10, r0
	add r12, r12, #24
	vstr s12, [r12]
.Lgk167_22:
	add r12, r10, r0
	add r12, r12, #28
	vstr s8, [r12]
.Lgk167_23:
	add r12, r10, r0
	add r12, r12, #32
	vstr s8, [r12]
.Lgk167_24:
	ldr r12, =gk_static_170
	vldr s16, [r12]
.Lgk167_25:
	vsub.f32 s16, s16, s12
.Lgk167_26:
	add r12, r10, r0
	add r12, r12, #36
	vstr s16, [r12]
.Lgk167_27:
	add r12, r10, r0
	add r12, r12, #40
	vstr s0, [r12]
.Lgk167_28:
	add r12, r10, r0
	add r12, r12, #44
	vstr s4, [r12]
.Lgk167_29:
	ldr r12, =gk_static_171
	vldr s16, [r12]
.Lgk167_30:
	vsub.f32 s16, s16, s12
.Lgk167_31:
	add r12, r10, r0
	add r12, r12, #48
	vstr s16, [r12]
.Lgk167_32:
	ldr r12, =gk_static_172
	vldr s12, [r12]
.Lgk167_33:
	vsub.f32 s12, s12, s8
.Lgk167_34:
	add r12, r10, r0
	add r12, r12, #52
	vstr s12, [r12]
.Lgk167_35:
	ldr r12, =gk_static_173
	vldr s12, [r12]
.Lgk167_36:
	vsub.f32 s12, s12, s4
.Lgk167_37:
	add r12, r10, r0
	add r12, r12, #56
	vstr s12, [r12]
.Lgk167_38:
	add r12, r10, r0
	add r12, r12, #60
	vstr s0, [r12]
.Lgk167_39:
.Lgk167_40:
.Lgk167_41:
.Lgk167_42:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_right_mult_matrix_bang, .-gkfn_quaternion_right_mult_matrix_bang
	.ltorg

	.global gkfn_quaternion_left_mult_matrix_bang
	.type gkfn_quaternion_left_mult_matrix_bang, %function
gkfn_quaternion_left_mult_matrix_bang:
	push {lr}
	vpush {d8, d9}
.Lgk168_0:
.Lgk168_1:
.Lgk168_2:
.Lgk168_3:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk168_4:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk168_5:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk168_6:
.Lgk168_7:
.Lgk168_8:
.Lgk168_9:
	add r12, r10, r1
	add r12, r12, #12
	vldr s0, [r12]
.Lgk168_10:
.Lgk168_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk168_12:
	add r12, r10, r0
	add r12, r12, #4
	vstr s0, [r12]
.Lgk168_13:
	ldr r12, =gk_static_174
	vldr s16, [r12]
.Lgk168_14:
	vsub.f32 s16, s16, s4
.Lgk168_15:
	add r12, r10, r0
	add r12, r12, #8
	vstr s16, [r12]
.Lgk168_16:
	add r12, r10, r0
	add r12, r12, #12
	vstr s8, [r12]
.Lgk168_17:
	add r12, r10, r0
	add r12, r12, #16
	vstr s8, [r12]
.Lgk168_18:
	add r12, r10, r0
	add r12, r12, #20
	vstr s4, [r12]
.Lgk168_19:
	add r12, r10, r0
	add r12, r12, #24
	vstr s0, [r12]
.Lgk168_20:
	ldr r12, =gk_static_175
	vldr s16, [r12]
.Lgk168_21:
	vsub.f32 s16, s16, s0
.Lgk168_22:
	add r12, r10, r0
	add r12, r12, #28
	vstr s16, [r12]
.Lgk168_23:
	add r12, r10, r0
	add r12, r12, #32
	vstr s4, [r12]
.Lgk168_24:
	ldr r12, =gk_static_176
	vldr s16, [r12]
.Lgk168_25:
	vsub.f32 s16, s16, s8
.Lgk168_26:
	add r12, r10, r0
	add r12, r12, #36
	vstr s16, [r12]
.Lgk168_27:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk168_28:
	add r12, r10, r0
	add r12, r12, #44
	vstr s0, [r12]
.Lgk168_29:
	add r12, r10, r0
	add r12, r12, #48
	vstr s0, [r12]
.Lgk168_30:
.Lgk168_31:
	ldr r12, =gk_static_177
	vldr s0, [r12]
.Lgk168_32:
	vsub.f32 s0, s0, s12
.Lgk168_33:
	add r12, r10, r0
	add r12, r12, #52
	vstr s0, [r12]
.Lgk168_34:
	ldr r12, =gk_static_178
	vldr s12, [r12]
.Lgk168_35:
	vsub.f32 s12, s12, s8
.Lgk168_36:
	add r12, r10, r0
	add r12, r12, #56
	vstr s12, [r12]
.Lgk168_37:
	ldr r12, =gk_static_179
	vldr s12, [r12]
.Lgk168_38:
	vsub.f32 s12, s12, s4
.Lgk168_39:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk168_40:
.Lgk168_41:
.Lgk168_42:
.Lgk168_43:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_left_mult_matrix_bang, .-gkfn_quaternion_left_mult_matrix_bang
	.ltorg

	.global gkfn_quaternion__gtmatrix
	.type gkfn_quaternion__gtmatrix, %function
gkfn_quaternion__gtmatrix:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk169_0:
.Lgk169_1:
.Lgk169_2:
.Lgk169_3:
	ldr r12, =0xc3e0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk169_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk169_5:
	vadd.f32 s20, s12, s12
	vadd.f32 s21, s13, s13
	vadd.f32 s22, s14, s14
	vadd.f32 s23, s15, s15
.Lgk169_6:
	vmov.f32 s24, s15
	vmov.f32 s25, s15
	vmov.f32 s26, s15
	vmov.f32 s27, s15
.Lgk169_7:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk169_8:
	vmov.f32 s4, s24
.Lgk169_9:
	vmov.f32 s24, s14
	vmov.f32 s25, s14
	vmov.f32 s26, s14
	vmov.f32 s27, s14
.Lgk169_10:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk169_11:
	vmov.f32 s5, s25
.Lgk169_12:
	vmov.f32 s24, s13
	vmov.f32 s25, s13
	vmov.f32 s26, s13
	vmov.f32 s27, s13
.Lgk169_13:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk169_14:
	vmov.f32 s6, s26
.Lgk169_15:
	vmov.f32 s24, s11
	vmov.f32 s25, s11
	vmov.f32 s26, s11
	vmov.f32 s27, s11
.Lgk169_16:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk169_17:
	vmov.f32 s7, s27
.Lgk169_18:
	vmov.f32 s24, s14
	vmov.f32 s25, s14
	vmov.f32 s26, s14
	vmov.f32 s27, s14
.Lgk169_19:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk169_20:
	vmov.f32 s0, s24
.Lgk169_21:
	vmov.f32 s24, s15
	vmov.f32 s25, s15
	vmov.f32 s26, s15
	vmov.f32 s27, s15
.Lgk169_22:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk169_23:
	vmov.f32 s1, s25
.Lgk169_24:
	vmov.f32 s24, s12
	vmov.f32 s25, s12
	vmov.f32 s26, s12
	vmov.f32 s27, s12
.Lgk169_25:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk169_26:
	vmov.f32 s2, s26
.Lgk169_27:
	vmov.f32 s24, s11
	vmov.f32 s25, s11
	vmov.f32 s26, s11
	vmov.f32 s27, s11
.Lgk169_28:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk169_29:
	vmov.f32 s3, s27
.Lgk169_30:
	vmov.f32 s24, s13
	vmov.f32 s25, s13
	vmov.f32 s26, s13
	vmov.f32 s27, s13
.Lgk169_31:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk169_32:
	vmov.f32 s16, s24
.Lgk169_33:
	vmov.f32 s24, s12
	vmov.f32 s25, s12
	vmov.f32 s26, s12
	vmov.f32 s27, s12
.Lgk169_34:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk169_35:
	vmov.f32 s17, s25
.Lgk169_36:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk169_37:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk169_38:
	vmov.f32 s18, s14
.Lgk169_39:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk169_40:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk169_41:
	vmov.f32 s19, s15
.Lgk169_42:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk169_43:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk169_44:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk169_45:
.Lgk169_46:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s4, [sp, #4]
	vldr s5, [sp, #8]
	vldr s6, [sp, #0]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk169_47:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk169_48:
	vmul.f32 s4, s4, s24
	vmul.f32 s5, s5, s25
	vmul.f32 s6, s6, s26
	vmul.f32 s7, s7, s27
.Lgk169_49:
	vsub.f32 s4, s12, s4
	vsub.f32 s5, s13, s5
	vsub.f32 s6, s14, s6
	vsub.f32 s7, s15, s7
.Lgk169_50:
.Lgk169_51:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk169_52:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk169_53:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk169_54:
.Lgk169_55:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s0, [sp, #4]
	vldr s1, [sp, #8]
	vldr s2, [sp, #0]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk169_56:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk169_57:
	vmul.f32 s0, s0, s24
	vmul.f32 s1, s1, s25
	vmul.f32 s2, s2, s26
	vmul.f32 s3, s3, s27
.Lgk169_58:
	vsub.f32 s0, s12, s0
	vsub.f32 s1, s13, s1
	vsub.f32 s2, s14, s2
	vsub.f32 s3, s15, s3
.Lgk169_59:
.Lgk169_60:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk169_61:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk169_62:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk169_63:
.Lgk169_64:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s16, [sp, #4]
	vldr s17, [sp, #8]
	vldr s18, [sp, #0]
	vldr s19, [sp, #0]
	add sp, sp, #16
.Lgk169_65:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s20, [sp, #8]
	vldr s21, [sp, #0]
	vldr s22, [sp, #4]
	vldr s23, [sp, #0]
	add sp, sp, #16
.Lgk169_66:
	vmul.f32 s16, s16, s20
	vmul.f32 s17, s17, s21
	vmul.f32 s18, s18, s22
	vmul.f32 s19, s19, s23
.Lgk169_67:
	vsub.f32 s16, s12, s16
	vsub.f32 s17, s13, s17
	vsub.f32 s18, s14, s18
	vsub.f32 s19, s15, s19
.Lgk169_68:
.Lgk169_69:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk169_70:
	vadd.f32 s12, s4, s12
	vadd.f32 s13, s5, s13
	vadd.f32 s14, s6, s14
	vadd.f32 s15, s7, s15
.Lgk169_71:
	vmov.f32 s4, s12
.Lgk169_72:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk169_73:
	vadd.f32 s12, s0, s12
	vadd.f32 s13, s1, s13
	vadd.f32 s14, s2, s14
	vadd.f32 s15, s3, s15
.Lgk169_74:
	vmov.f32 s1, s13
.Lgk169_75:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk169_76:
	vadd.f32 s12, s16, s12
	vadd.f32 s13, s17, s13
	vadd.f32 s14, s18, s14
	vadd.f32 s15, s19, s15
.Lgk169_77:
	vmov.f32 s18, s14
.Lgk169_78:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s8-s11}
.Lgk169_79:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk169_80:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s0-s3}
.Lgk169_81:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s16-s19}
.Lgk169_82:
.Lgk169_83:
.Lgk169_84:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion__gtmatrix, .-gkfn_quaternion__gtmatrix
	.ltorg

	.global gkfn_matrix__gtquaternion
	.type gkfn_matrix__gtquaternion, %function
gkfn_matrix__gtquaternion:
	push {r4, r5, r6, r8, lr}
.Lgk170_0:
.Lgk170_1:
.Lgk170_2:
.Lgk170_3:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk170_4:
.Lgk170_5:
	add r12, r10, r1
	add r12, r12, #20
	vldr s8, [r12]
.Lgk170_6:
	vadd.f32 s12, s12, s8
.Lgk170_7:
	add r12, r10, r1
	add r12, r12, #40
	vldr s8, [r12]
.Lgk170_8:
	vadd.f32 s12, s12, s8
.Lgk170_9:
.Lgk170_10:
	ldr r12, =gk_static_180
	vldr s8, [r12]
.Lgk170_11:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk170_77
.Lgk170_12:
	ldr r12, =gk_static_181
	vldr s8, [r12]
.Lgk170_13:
.Lgk170_14:
	vadd.f32 s8, s8, s12
.Lgk170_15:
	ldr r3, =0x0
.Lgk170_16:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk170_17:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk170_25
.Lgk170_18:
	ldr r12, =gk_static_182
	vldr s8, [r12]
.Lgk170_19:
.Lgk170_20:
	vadd.f32 s8, s8, s12
.Lgk170_21:
	ldr r12, =gk_static_183
	vldr s12, [r12]
.Lgk170_22:
	vsub.f32 s12, s12, s8
.Lgk170_23:
	vmov r3, s12
.Lgk170_24:
	b .Lgk170_29
.Lgk170_25:
	ldr r12, =gk_static_184
	vldr s8, [r12]
.Lgk170_26:
.Lgk170_27:
	vadd.f32 s8, s8, s12
.Lgk170_28:
	vmov r3, s8
.Lgk170_29:
	vmov s12, r3
.Lgk170_30:
	vsqrt.f32 s12, s12
.Lgk170_31:
.Lgk170_32:
	ldr r12, =gk_static_185
	vldr s8, [r12]
.Lgk170_33:
.Lgk170_34:
	vmul.f32 s8, s8, s12
.Lgk170_35:
	add r12, r10, r0
	add r12, r12, #12
	vstr s8, [r12]
.Lgk170_36:
	ldr r12, =gk_static_186
	vldr s8, [r12]
.Lgk170_37:
	ldr r12, =gk_static_187
	vldr s4, [r12]
.Lgk170_38:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk170_42
.Lgk170_39:
.Lgk170_40:
	vdiv.f32 s8, s8, s12
.Lgk170_41:
	b .Lgk170_51
.Lgk170_42:
	ldr r3, =0x7f7fffff
.Lgk170_43:
	ldr r2, =0x80000000
.Lgk170_44:
	vmov r8, s8
.Lgk170_45:
	and r8, r8, r2
.Lgk170_46:
	eor r3, r3, r8
.Lgk170_47:
	vmov r8, s12
.Lgk170_48:
	and r8, r8, r2
.Lgk170_49:
	eor r3, r3, r8
.Lgk170_50:
	vmov s8, r3
.Lgk170_51:
.Lgk170_52:
	vmov.f32 s12, s8
.Lgk170_53:
	add r12, r10, r1
	add r12, r12, #24
	vldr s4, [r12]
.Lgk170_54:
.Lgk170_55:
	add r12, r10, r1
	add r12, r12, #36
	vldr s0, [r12]
.Lgk170_56:
	vsub.f32 s4, s4, s0
.Lgk170_57:
	vmul.f32 s12, s12, s4
.Lgk170_58:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk170_59:
	vmov.f32 s12, s8
.Lgk170_60:
	add r12, r10, r1
	add r12, r12, #32
	vldr s4, [r12]
.Lgk170_61:
.Lgk170_62:
	add r12, r10, r1
	add r12, r12, #8
	vldr s0, [r12]
.Lgk170_63:
	vsub.f32 s4, s4, s0
.Lgk170_64:
	vmul.f32 s12, s12, s4
.Lgk170_65:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk170_66:
.Lgk170_67:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk170_68:
.Lgk170_69:
	add r12, r10, r1
	add r12, r12, #16
	vldr s4, [r12]
.Lgk170_70:
	vsub.f32 s12, s12, s4
.Lgk170_71:
	vmul.f32 s8, s8, s12
.Lgk170_72:
	add r12, r10, r0
	add r12, r12, #8
	vstr s8, [r12]
.Lgk170_73:
.Lgk170_74:
.Lgk170_75:
	vmov r3, s8
.Lgk170_76:
	b .Lgk170_372
.Lgk170_77:
	ldr r3, =0x0
.Lgk170_78:
	ldr r2, =0x1
.Lgk170_79:
	ldr r8, =0x2
.Lgk170_80:
.Lgk170_81:
.Lgk170_82:
.Lgk170_83:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk170_84:
	add r12, r10, r1
	add r12, r12, #20
	vldr s8, [r12]
.Lgk170_85:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk170_94
.Lgk170_86:
	ldr r3, =0x1
.Lgk170_87:
.Lgk170_88:
	ldr r2, =0x2
.Lgk170_89:
.Lgk170_90:
	ldr r4, =0x0
.Lgk170_91:
	mov r8, r4
.Lgk170_92:
.Lgk170_93:
	b .Lgk170_95
.Lgk170_94:
	mov r4, r11
.Lgk170_95:
	mov r4, r3
.Lgk170_96:
	lsl r4, r4, #2
.Lgk170_97:
.Lgk170_98:
	mov r5, r3
.Lgk170_99:
	lsl r5, r5, #4
.Lgk170_100:
	add r4, r4, r5
.Lgk170_101:
.Lgk170_102:
	mov r5, r1
.Lgk170_103:
	add r4, r4, r5
.Lgk170_104:
.Lgk170_105:
	add r12, r10, r4
	vldr s12, [r12]
.Lgk170_106:
	add r12, r10, r1
	add r12, r12, #40
	vldr s8, [r12]
.Lgk170_107:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk170_116
.Lgk170_108:
	ldr r3, =0x2
.Lgk170_109:
.Lgk170_110:
	ldr r2, =0x0
.Lgk170_111:
.Lgk170_112:
	ldr r4, =0x1
.Lgk170_113:
	mov r8, r4
.Lgk170_114:
.Lgk170_115:
	b .Lgk170_117
.Lgk170_116:
	mov r4, r11
.Lgk170_117:
	ldr r12, =gk_static_188
	vldr s12, [r12]
.Lgk170_118:
.Lgk170_119:
	mov r4, r2
.Lgk170_120:
	lsl r4, r4, #2
.Lgk170_121:
.Lgk170_122:
	mov r5, r2
.Lgk170_123:
	lsl r5, r5, #4
.Lgk170_124:
	add r4, r4, r5
.Lgk170_125:
.Lgk170_126:
	mov r5, r1
.Lgk170_127:
	add r4, r4, r5
.Lgk170_128:
.Lgk170_129:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_130:
.Lgk170_131:
	mov r4, r8
.Lgk170_132:
	lsl r4, r4, #2
.Lgk170_133:
.Lgk170_134:
	mov r5, r8
.Lgk170_135:
	lsl r5, r5, #4
.Lgk170_136:
	add r4, r4, r5
.Lgk170_137:
.Lgk170_138:
	mov r5, r1
.Lgk170_139:
	add r4, r4, r5
.Lgk170_140:
.Lgk170_141:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk170_142:
	vadd.f32 s8, s8, s4
.Lgk170_143:
	vsub.f32 s12, s12, s8
.Lgk170_144:
.Lgk170_145:
	mov r4, r3
.Lgk170_146:
	lsl r4, r4, #2
.Lgk170_147:
.Lgk170_148:
	mov r5, r3
.Lgk170_149:
	lsl r5, r5, #4
.Lgk170_150:
	add r4, r4, r5
.Lgk170_151:
.Lgk170_152:
	mov r5, r1
.Lgk170_153:
	add r4, r4, r5
.Lgk170_154:
.Lgk170_155:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_156:
	vadd.f32 s12, s12, s8
.Lgk170_157:
	ldr r4, =0x0
.Lgk170_158:
	vmov s8, r4
	vcvt.f32.s32 s8, s8
.Lgk170_159:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk170_204
.Lgk170_160:
	ldr r12, =gk_static_189
	vldr s12, [r12]
.Lgk170_161:
.Lgk170_162:
	mov r4, r2
.Lgk170_163:
	lsl r4, r4, #2
.Lgk170_164:
.Lgk170_165:
	mov r5, r2
.Lgk170_166:
	lsl r5, r5, #4
.Lgk170_167:
	add r4, r4, r5
.Lgk170_168:
.Lgk170_169:
	mov r5, r1
.Lgk170_170:
	add r4, r4, r5
.Lgk170_171:
.Lgk170_172:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_173:
.Lgk170_174:
	mov r4, r8
.Lgk170_175:
	lsl r4, r4, #2
.Lgk170_176:
.Lgk170_177:
	mov r5, r8
.Lgk170_178:
	lsl r5, r5, #4
.Lgk170_179:
	add r4, r4, r5
.Lgk170_180:
.Lgk170_181:
	mov r5, r1
.Lgk170_182:
	add r4, r4, r5
.Lgk170_183:
.Lgk170_184:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk170_185:
	vadd.f32 s8, s8, s4
.Lgk170_186:
	vsub.f32 s12, s12, s8
.Lgk170_187:
.Lgk170_188:
	mov r4, r3
.Lgk170_189:
	lsl r4, r4, #2
.Lgk170_190:
.Lgk170_191:
	mov r5, r3
.Lgk170_192:
	lsl r5, r5, #4
.Lgk170_193:
	add r4, r4, r5
.Lgk170_194:
.Lgk170_195:
	mov r5, r1
.Lgk170_196:
	add r4, r4, r5
.Lgk170_197:
.Lgk170_198:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_199:
	vadd.f32 s12, s12, s8
.Lgk170_200:
	ldr r12, =gk_static_190
	vldr s8, [r12]
.Lgk170_201:
	vsub.f32 s8, s8, s12
.Lgk170_202:
	vmov r4, s8
.Lgk170_203:
	b .Lgk170_245
.Lgk170_204:
	ldr r12, =gk_static_191
	vldr s12, [r12]
.Lgk170_205:
.Lgk170_206:
	mov r4, r2
.Lgk170_207:
	lsl r4, r4, #2
.Lgk170_208:
.Lgk170_209:
	mov r5, r2
.Lgk170_210:
	lsl r5, r5, #4
.Lgk170_211:
	add r4, r4, r5
.Lgk170_212:
.Lgk170_213:
	mov r5, r1
.Lgk170_214:
	add r4, r4, r5
.Lgk170_215:
.Lgk170_216:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_217:
.Lgk170_218:
	mov r4, r8
.Lgk170_219:
	lsl r4, r4, #2
.Lgk170_220:
.Lgk170_221:
	mov r5, r8
.Lgk170_222:
	lsl r5, r5, #4
.Lgk170_223:
	add r4, r4, r5
.Lgk170_224:
.Lgk170_225:
	mov r5, r1
.Lgk170_226:
	add r4, r4, r5
.Lgk170_227:
.Lgk170_228:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk170_229:
	vadd.f32 s8, s8, s4
.Lgk170_230:
	vsub.f32 s12, s12, s8
.Lgk170_231:
.Lgk170_232:
	mov r4, r3
.Lgk170_233:
	lsl r4, r4, #2
.Lgk170_234:
.Lgk170_235:
	mov r5, r3
.Lgk170_236:
	lsl r5, r5, #4
.Lgk170_237:
	add r4, r4, r5
.Lgk170_238:
.Lgk170_239:
	mov r5, r1
.Lgk170_240:
	add r4, r4, r5
.Lgk170_241:
.Lgk170_242:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_243:
	vadd.f32 s12, s12, s8
.Lgk170_244:
	vmov r4, s12
.Lgk170_245:
	vmov s12, r4
.Lgk170_246:
	vsqrt.f32 s12, s12
.Lgk170_247:
.Lgk170_248:
	ldr r12, =gk_static_192
	vldr s8, [r12]
.Lgk170_249:
.Lgk170_250:
	vmul.f32 s8, s8, s12
.Lgk170_251:
	mov r4, r3
.Lgk170_252:
	lsl r4, r4, #2
.Lgk170_253:
.Lgk170_254:
	mov r5, r0
.Lgk170_255:
	add r4, r4, r5
.Lgk170_256:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk170_257:
	ldr r12, =gk_static_193
	vldr s8, [r12]
.Lgk170_258:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk170_277
.Lgk170_259:
	ldr r12, =gk_static_194
	vldr s8, [r12]
.Lgk170_260:
	ldr r12, =gk_static_195
	vldr s4, [r12]
.Lgk170_261:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk170_265
.Lgk170_262:
.Lgk170_263:
	vdiv.f32 s8, s8, s12
.Lgk170_264:
	b .Lgk170_274
.Lgk170_265:
	ldr r4, =0x7f7fffff
.Lgk170_266:
	ldr r5, =0x80000000
.Lgk170_267:
	vmov r6, s8
.Lgk170_268:
	and r6, r6, r5
.Lgk170_269:
	eor r4, r4, r6
.Lgk170_270:
	vmov r6, s12
.Lgk170_271:
	and r6, r6, r5
.Lgk170_272:
	eor r4, r4, r6
.Lgk170_273:
	vmov s8, r4
.Lgk170_274:
	vmov.f32 s12, s8
.Lgk170_275:
	vmov r4, s8
.Lgk170_276:
	b .Lgk170_278
.Lgk170_277:
	mov r4, r11
.Lgk170_278:
	mov r4, r8
.Lgk170_279:
	lsl r4, r4, #2
.Lgk170_280:
.Lgk170_281:
	mov r5, r2
.Lgk170_282:
	lsl r5, r5, #4
.Lgk170_283:
	add r4, r4, r5
.Lgk170_284:
.Lgk170_285:
	mov r5, r1
.Lgk170_286:
	add r4, r4, r5
.Lgk170_287:
.Lgk170_288:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_289:
.Lgk170_290:
	mov r4, r2
.Lgk170_291:
	lsl r4, r4, #2
.Lgk170_292:
.Lgk170_293:
	mov r5, r8
.Lgk170_294:
	lsl r5, r5, #4
.Lgk170_295:
	add r4, r4, r5
.Lgk170_296:
.Lgk170_297:
	mov r5, r1
.Lgk170_298:
	add r4, r4, r5
.Lgk170_299:
.Lgk170_300:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk170_301:
	vsub.f32 s8, s8, s4
.Lgk170_302:
.Lgk170_303:
	vmul.f32 s8, s8, s12
.Lgk170_304:
	add r12, r10, r0
	add r12, r12, #12
	vstr s8, [r12]
.Lgk170_305:
	mov r4, r2
.Lgk170_306:
	lsl r4, r4, #2
.Lgk170_307:
.Lgk170_308:
	mov r5, r3
.Lgk170_309:
	lsl r5, r5, #4
.Lgk170_310:
	add r4, r4, r5
.Lgk170_311:
.Lgk170_312:
	mov r5, r1
.Lgk170_313:
	add r4, r4, r5
.Lgk170_314:
.Lgk170_315:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk170_316:
.Lgk170_317:
	mov r4, r3
.Lgk170_318:
	lsl r4, r4, #2
.Lgk170_319:
.Lgk170_320:
	mov r5, r2
.Lgk170_321:
	lsl r5, r5, #4
.Lgk170_322:
	add r4, r4, r5
.Lgk170_323:
.Lgk170_324:
	mov r5, r1
.Lgk170_325:
	add r4, r4, r5
.Lgk170_326:
.Lgk170_327:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk170_328:
	vadd.f32 s8, s8, s4
.Lgk170_329:
.Lgk170_330:
	vmul.f32 s8, s8, s12
.Lgk170_331:
.Lgk170_332:
	lsl r2, r2, #2
.Lgk170_333:
.Lgk170_334:
	mov r4, r0
.Lgk170_335:
	add r2, r2, r4
.Lgk170_336:
	add r12, r10, r2
	vstr s8, [r12]
.Lgk170_337:
	mov r2, r8
.Lgk170_338:
	lsl r2, r2, #2
.Lgk170_339:
.Lgk170_340:
	mov r4, r3
.Lgk170_341:
	lsl r4, r4, #4
.Lgk170_342:
	add r2, r2, r4
.Lgk170_343:
.Lgk170_344:
	mov r4, r1
.Lgk170_345:
	add r2, r2, r4
.Lgk170_346:
.Lgk170_347:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk170_348:
.Lgk170_349:
.Lgk170_350:
	lsl r3, r3, #2
.Lgk170_351:
.Lgk170_352:
	mov r2, r8
.Lgk170_353:
	lsl r2, r2, #4
.Lgk170_354:
	add r3, r3, r2
.Lgk170_355:
.Lgk170_356:
.Lgk170_357:
	add r3, r3, r1
.Lgk170_358:
.Lgk170_359:
	add r12, r10, r3
	vldr s4, [r12]
.Lgk170_360:
	vadd.f32 s8, s8, s4
.Lgk170_361:
.Lgk170_362:
	vmul.f32 s8, s8, s12
.Lgk170_363:
.Lgk170_364:
	lsl r8, r8, #2
.Lgk170_365:
.Lgk170_366:
	mov r3, r0
.Lgk170_367:
	add r8, r8, r3
.Lgk170_368:
	add r12, r10, r8
	vstr s8, [r12]
.Lgk170_369:
.Lgk170_370:
.Lgk170_371:
	vmov r3, s8
.Lgk170_372:
.Lgk170_373:
.Lgk170_374:
.Lgk170_375:
	pop {r4, r5, r6, r8, pc}
	.size gkfn_matrix__gtquaternion, .-gkfn_matrix__gtquaternion
	.ltorg

	.global gkfn_matrix_with_scale__gtquaternion
	.type gkfn_matrix_with_scale__gtquaternion, %function
gkfn_matrix_with_scale__gtquaternion:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #64
.Lgk171_0:
.Lgk171_1:
	mov r4, r0
.Lgk171_2:
	mov r6, r1
.Lgk171_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk171_4:
.Lgk171_5:
	ldr r3, =0x0
.Lgk171_6:
.Lgk171_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk171_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk171_9:
	ldr r3, =0x0
.Lgk171_10:
.Lgk171_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk171_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk171_13:
	ldr r3, =0x0
.Lgk171_14:
.Lgk171_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk171_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk171_17:
	ldr r3, =0x0
.Lgk171_18:
.Lgk171_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk171_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk171_21:
.Lgk171_22:
.Lgk171_23:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk171_24:
	mov r0, r6
.Lgk171_25:
	mov r1, r6
.Lgk171_26:
.Lgk171_27:
.Lgk171_28:
.Lgk171_29:
	add r12, r10, r3
	blx r12
.Lgk171_30:
.Lgk171_31:
	vmov s20, r0
.Lgk171_32:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk171_33:
	ldr r0, =0x10
.Lgk171_34:
	add r0, r0, r6
.Lgk171_35:
	ldr r1, =0x10
.Lgk171_36:
	add r1, r1, r6
.Lgk171_37:
.Lgk171_38:
.Lgk171_39:
.Lgk171_40:
	add r12, r10, r3
	blx r12
.Lgk171_41:
.Lgk171_42:
	vmov s16, r0
.Lgk171_43:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk171_44:
	ldr r0, =0x20
.Lgk171_45:
	add r0, r0, r6
.Lgk171_46:
	ldr r1, =0x20
.Lgk171_47:
	add r1, r1, r6
.Lgk171_48:
.Lgk171_49:
.Lgk171_50:
.Lgk171_51:
	add r12, r10, r3
	blx r12
.Lgk171_52:
.Lgk171_53:
	vmov s12, r0
.Lgk171_54:
	ldr r12, =gk_static_196
	vldr s8, [r12]
.Lgk171_55:
	ldr r3, =0x0
.Lgk171_56:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk171_57:
	vcmp.f32 s20, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk171_62
.Lgk171_58:
	ldr r12, =gk_static_197
	vldr s4, [r12]
.Lgk171_59:
	vsub.f32 s4, s4, s20
.Lgk171_60:
	vmov r3, s4
.Lgk171_61:
	b .Lgk171_63
.Lgk171_62:
	vmov r3, s20
.Lgk171_63:
	vmov s4, r3
.Lgk171_64:
	vsqrt.f32 s4, s4
.Lgk171_65:
	ldr r12, =gk_static_198
	vldr s0, [r12]
.Lgk171_66:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk171_70
.Lgk171_67:
.Lgk171_68:
	vdiv.f32 s8, s8, s4
.Lgk171_69:
	b .Lgk171_79
.Lgk171_70:
	ldr r3, =0x7f7fffff
.Lgk171_71:
	ldr r2, =0x80000000
.Lgk171_72:
	vmov r1, s8
.Lgk171_73:
	and r1, r1, r2
.Lgk171_74:
	eor r3, r3, r1
.Lgk171_75:
	vmov r1, s4
.Lgk171_76:
	and r1, r1, r2
.Lgk171_77:
	eor r3, r3, r1
.Lgk171_78:
	vmov s8, r3
.Lgk171_79:
	vmov.f32 s20, s8
.Lgk171_80:
	ldr r12, =gk_static_199
	vldr s8, [r12]
.Lgk171_81:
	ldr r3, =0x0
.Lgk171_82:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk171_83:
	vcmp.f32 s16, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk171_88
.Lgk171_84:
	ldr r12, =gk_static_200
	vldr s4, [r12]
.Lgk171_85:
	vsub.f32 s4, s4, s16
.Lgk171_86:
	vmov r3, s4
.Lgk171_87:
	b .Lgk171_89
.Lgk171_88:
	vmov r3, s16
.Lgk171_89:
	vmov s4, r3
.Lgk171_90:
	vsqrt.f32 s4, s4
.Lgk171_91:
	ldr r12, =gk_static_201
	vldr s0, [r12]
.Lgk171_92:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk171_96
.Lgk171_93:
.Lgk171_94:
	vdiv.f32 s8, s8, s4
.Lgk171_95:
	b .Lgk171_105
.Lgk171_96:
	ldr r3, =0x7f7fffff
.Lgk171_97:
	ldr r2, =0x80000000
.Lgk171_98:
	vmov r1, s8
.Lgk171_99:
	and r1, r1, r2
.Lgk171_100:
	eor r3, r3, r1
.Lgk171_101:
	vmov r1, s4
.Lgk171_102:
	and r1, r1, r2
.Lgk171_103:
	eor r3, r3, r1
.Lgk171_104:
	vmov s8, r3
.Lgk171_105:
	vmov.f32 s24, s8
.Lgk171_106:
	ldr r12, =gk_static_202
	vldr s8, [r12]
.Lgk171_107:
	ldr r3, =0x0
.Lgk171_108:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk171_109:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk171_114
.Lgk171_110:
	ldr r12, =gk_static_203
	vldr s4, [r12]
.Lgk171_111:
	vsub.f32 s4, s4, s12
.Lgk171_112:
	vmov r3, s4
.Lgk171_113:
	b .Lgk171_115
.Lgk171_114:
	vmov r3, s12
.Lgk171_115:
	vmov s12, r3
.Lgk171_116:
	vsqrt.f32 s12, s12
.Lgk171_117:
	ldr r12, =gk_static_204
	vldr s4, [r12]
.Lgk171_118:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk171_122
.Lgk171_119:
.Lgk171_120:
	vdiv.f32 s8, s8, s12
.Lgk171_121:
	b .Lgk171_131
.Lgk171_122:
	ldr r3, =0x7f7fffff
.Lgk171_123:
	ldr r2, =0x80000000
.Lgk171_124:
	vmov r1, s8
.Lgk171_125:
	and r1, r1, r2
.Lgk171_126:
	eor r3, r3, r1
.Lgk171_127:
	vmov r1, s12
.Lgk171_128:
	and r1, r1, r2
.Lgk171_129:
	eor r3, r3, r1
.Lgk171_130:
	vmov s8, r3
.Lgk171_131:
	vmov.f32 s28, s8
.Lgk171_132:
	add r12, r10, r6
	vldmia r12, {s12-s15}
.Lgk171_133:
	add r12, r10, r6
	add r12, r12, #16
	vldmia r12, {s8-s11}
.Lgk171_134:
	add r12, r10, r6
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk171_135:
	add r12, r10, r6
	add r12, r12, #48
	vldmia r12, {s0-s3}
.Lgk171_136:
.Lgk171_137:
	vmov.f32 s16, s20
.Lgk171_138:
.Lgk171_139:
.Lgk171_140:
	vmov.f32 s20, s24
.Lgk171_141:
.Lgk171_142:
.Lgk171_143:
	vmov.f32 s24, s28
.Lgk171_144:
.Lgk171_145:
.Lgk171_146:
.Lgk171_147:
.Lgk171_148:
.Lgk171_149:
.Lgk171_150:
.Lgk171_151:
	vmov.f32 s16, s16
	vmov.f32 s17, s16
	vmov.f32 s18, s16
	vmov.f32 s19, s16
.Lgk171_152:
	vmul.f32 s12, s12, s16
	vmul.f32 s13, s13, s17
	vmul.f32 s14, s14, s18
	vmul.f32 s15, s15, s19
.Lgk171_153:
	vmov.f32 s16, s20
	vmov.f32 s17, s20
	vmov.f32 s18, s20
	vmov.f32 s19, s20
.Lgk171_154:
	vmul.f32 s8, s8, s16
	vmul.f32 s9, s9, s17
	vmul.f32 s10, s10, s18
	vmul.f32 s11, s11, s19
.Lgk171_155:
	vmov.f32 s16, s24
	vmov.f32 s17, s24
	vmov.f32 s18, s24
	vmov.f32 s19, s24
.Lgk171_156:
	vmul.f32 s4, s4, s16
	vmul.f32 s5, s5, s17
	vmul.f32 s6, s6, s18
	vmul.f32 s7, s7, s19
.Lgk171_157:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk171_158:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s8-s11}
.Lgk171_159:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk171_160:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk171_161:
	ldr r12, =__gk_symoff_matrix__gtquaternion
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk171_162:
	mov r0, r4
.Lgk171_163:
	mov r1, r5
.Lgk171_164:
.Lgk171_165:
	add r12, r10, r3
	blx r12
.Lgk171_166:
.Lgk171_167:
.Lgk171_168:
.Lgk171_169:
.Lgk171_170:
	add sp, sp, #64
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_with_scale__gtquaternion, .-gkfn_matrix_with_scale__gtquaternion
	.ltorg

	.global gkfn_quaternion_vector_len
	.type gkfn_quaternion_vector_len, %function
gkfn_quaternion_vector_len:
	push {lr}
.Lgk172_0:
.Lgk172_1:
.Lgk172_2:
	ldr r12, =gk_static_205
	vldr s12, [r12]
.Lgk172_3:
	add r12, r10, r0
	add r12, r12, #12
	vldr s8, [r12]
.Lgk172_4:
.Lgk172_5:
.Lgk172_6:
	vmov.f32 s4, s12
.Lgk172_7:
	vmov.f32 s0, s8
.Lgk172_8:
	vmul.f32 s0, s0, s8
.Lgk172_9:
	vsub.f32 s4, s4, s0
.Lgk172_10:
	ldr r3, =0x0
.Lgk172_11:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk172_12:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk172_21
.Lgk172_13:
.Lgk172_14:
	vmov.f32 s4, s8
.Lgk172_15:
	vmul.f32 s4, s4, s8
.Lgk172_16:
	vsub.f32 s12, s12, s4
.Lgk172_17:
	ldr r12, =gk_static_206
	vldr s8, [r12]
.Lgk172_18:
	vsub.f32 s8, s8, s12
.Lgk172_19:
	vmov r3, s8
.Lgk172_20:
	b .Lgk172_26
.Lgk172_21:
.Lgk172_22:
	vmov.f32 s4, s8
.Lgk172_23:
	vmul.f32 s4, s4, s8
.Lgk172_24:
	vsub.f32 s12, s12, s4
.Lgk172_25:
	vmov r3, s12
.Lgk172_26:
	vmov s12, r3
.Lgk172_27:
	vsqrt.f32 s12, s12
.Lgk172_28:
.Lgk172_29:
	vmov r0, s12
.Lgk172_30:
.Lgk172_31:
.Lgk172_32:
	pop {pc}
	.size gkfn_quaternion_vector_len, .-gkfn_quaternion_vector_len
	.ltorg

	.global gkfn_quaternion_log_bang
	.type gkfn_quaternion_log_bang, %function
gkfn_quaternion_log_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
.Lgk173_0:
.Lgk173_1:
	mov r4, r0
.Lgk173_2:
	mov r5, r1
.Lgk173_3:
	add r12, r10, r5
	add r12, r12, #12
	vldr s12, [r12]
.Lgk173_4:
	ldr r12, =gk_static_207
	vldr s8, [r12]
.Lgk173_5:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk173_23
.Lgk173_6:
	ldr r12, =gk_static_208
	vldr s12, [r12]
.Lgk173_7:
.Lgk173_8:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk173_9:
	vmul.f32 s12, s12, s8
.Lgk173_10:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk173_11:
	ldr r12, =gk_static_209
	vldr s12, [r12]
.Lgk173_12:
.Lgk173_13:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk173_14:
	vmul.f32 s12, s12, s8
.Lgk173_15:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk173_16:
	ldr r12, =gk_static_210
	vldr s12, [r12]
.Lgk173_17:
.Lgk173_18:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk173_19:
	vmul.f32 s12, s12, s8
.Lgk173_20:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk173_21:
	vmov r3, s12
.Lgk173_22:
	b .Lgk173_67
.Lgk173_23:
	ldr r12, =__gk_symoff_quaternion_vector_len
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk173_24:
	mov r0, r5
.Lgk173_25:
.Lgk173_26:
	add r12, r10, r3
	blx r12
.Lgk173_27:
.Lgk173_28:
	vmov s16, r0
.Lgk173_29:
	ldr r12, =__gk_symoff_atan2_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk173_30:
	add r12, r10, r5
	add r12, r12, #12
	vldr s12, [r12]
.Lgk173_31:
	vmov r0, s12
.Lgk173_32:
	vmov r1, s16
.Lgk173_33:
.Lgk173_34:
	add r12, r10, r3
	blx r12
.Lgk173_35:
.Lgk173_36:
	vmov s12, r0
.Lgk173_37:
	ldr r12, =gk_static_211
	vldr s8, [r12]
.Lgk173_38:
	vcmp.f32 s8, s16
	vmrs apsr_nzcv, fpscr
	beq .Lgk173_42
.Lgk173_39:
.Lgk173_40:
	vdiv.f32 s12, s12, s16
.Lgk173_41:
	b .Lgk173_51
.Lgk173_42:
	ldr r3, =0x7f7fffff
.Lgk173_43:
	ldr r2, =0x80000000
.Lgk173_44:
	vmov r1, s12
.Lgk173_45:
	and r1, r1, r2
.Lgk173_46:
	eor r3, r3, r1
.Lgk173_47:
	vmov r1, s16
.Lgk173_48:
	and r1, r1, r2
.Lgk173_49:
	eor r3, r3, r1
.Lgk173_50:
	vmov s12, r3
.Lgk173_51:
.Lgk173_52:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk173_53:
.Lgk173_54:
	vmul.f32 s8, s8, s12
.Lgk173_55:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk173_56:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk173_57:
.Lgk173_58:
	vmul.f32 s8, s8, s12
.Lgk173_59:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk173_60:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk173_61:
.Lgk173_62:
	vmul.f32 s8, s8, s12
.Lgk173_63:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk173_64:
.Lgk173_65:
.Lgk173_66:
	vmov r3, s8
.Lgk173_67:
	mov r0, r4
.Lgk173_68:
.Lgk173_69:
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_quaternion_log_bang, .-gkfn_quaternion_log_bang
	.ltorg

	.global gkfn_quaternion_exp_bang
	.type gkfn_quaternion_exp_bang, %function
gkfn_quaternion_exp_bang:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
	sub sp, sp, #16
.Lgk174_0:
.Lgk174_1:
	mov r4, r0
.Lgk174_2:
	mov r5, r1
.Lgk174_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk174_4:
	mov r0, r5
.Lgk174_5:
.Lgk174_6:
.Lgk174_7:
	add r12, r10, r3
	blx r12
.Lgk174_8:
.Lgk174_9:
	vmov s16, r0
.Lgk174_10:
	ldr r12, =gk_static_212
	vldr s12, [r12]
.Lgk174_11:
	vcmp.f32 s16, s12
	vmrs apsr_nzcv, fpscr
	bne .Lgk174_22
.Lgk174_12:
	ldr r12, =gk_static_213
	vldr s12, [r12]
.Lgk174_13:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk174_14:
	ldr r12, =gk_static_214
	vldr s12, [r12]
.Lgk174_15:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk174_16:
	ldr r12, =gk_static_215
	vldr s12, [r12]
.Lgk174_17:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk174_18:
	ldr r12, =gk_static_216
	vldr s12, [r12]
.Lgk174_19:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk174_20:
	vmov r3, s12
.Lgk174_21:
	b .Lgk174_64
.Lgk174_22:
	mov r6, sp
	sub r6, r6, r10
.Lgk174_23:
.Lgk174_24:
	ldr r12, =__gk_symoff_sincos_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk174_25:
	mov r0, r6
.Lgk174_26:
.Lgk174_27:
	vmov r1, s16
.Lgk174_28:
.Lgk174_29:
	add r12, r10, r3
	blx r12
.Lgk174_30:
.Lgk174_31:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk174_32:
	ldr r12, =gk_static_217
	vldr s8, [r12]
.Lgk174_33:
	vcmp.f32 s8, s16
	vmrs apsr_nzcv, fpscr
	beq .Lgk174_37
.Lgk174_34:
.Lgk174_35:
	vdiv.f32 s12, s12, s16
.Lgk174_36:
	b .Lgk174_46
.Lgk174_37:
	ldr r3, =0x7f7fffff
.Lgk174_38:
	ldr r2, =0x80000000
.Lgk174_39:
	vmov r1, s12
.Lgk174_40:
	and r1, r1, r2
.Lgk174_41:
	eor r3, r3, r1
.Lgk174_42:
	vmov r1, s16
.Lgk174_43:
	and r1, r1, r2
.Lgk174_44:
	eor r3, r3, r1
.Lgk174_45:
	vmov s12, r3
.Lgk174_46:
.Lgk174_47:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk174_48:
.Lgk174_49:
	vmul.f32 s8, s8, s12
.Lgk174_50:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk174_51:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk174_52:
.Lgk174_53:
	vmul.f32 s8, s8, s12
.Lgk174_54:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk174_55:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk174_56:
.Lgk174_57:
	vmul.f32 s8, s8, s12
.Lgk174_58:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk174_59:
.Lgk174_60:
	add r12, r10, r6
	add r12, r12, #4
	vldr s12, [r12]
.Lgk174_61:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk174_62:
.Lgk174_63:
	vmov r3, s12
.Lgk174_64:
.Lgk174_65:
	mov r0, r4
.Lgk174_66:
.Lgk174_67:
	add sp, sp, #16
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_exp_bang, .-gkfn_quaternion_exp_bang
	.ltorg

	.global gkfn_quaternion_slerp_bang
	.type gkfn_quaternion_slerp_bang, %function
gkfn_quaternion_slerp_bang:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	sub sp, sp, #16
.Lgk175_0:
.Lgk175_1:
	mov r4, r0
.Lgk175_2:
	mov r5, r1
.Lgk175_3:
	mov r6, r2
.Lgk175_4:
	mov r7, r3
.Lgk175_5:
	ldr r12, =__gk_symoff_quaternion_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk175_6:
	mov r0, r5
.Lgk175_7:
	mov r1, r6
.Lgk175_8:
.Lgk175_9:
	add r12, r10, r3
	blx r12
.Lgk175_10:
.Lgk175_11:
	ldr r12, =gk_static_218
	vldr s16, [r12]
.Lgk175_12:
	vmov s12, r0
.Lgk175_13:
.Lgk175_14:
	ldr r12, =gk_static_219
	vldr s8, [r12]
.Lgk175_15:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk175_23
.Lgk175_16:
	ldr r12, =gk_static_220
	vldr s8, [r12]
.Lgk175_17:
	vsub.f32 s8, s8, s12
.Lgk175_18:
	vmov.f32 s12, s8
.Lgk175_19:
	ldr r12, =gk_static_221
	vldr s8, [r12]
.Lgk175_20:
	vmov.f32 s16, s8
.Lgk175_21:
	vmov r3, s8
.Lgk175_22:
	b .Lgk175_24
.Lgk175_23:
	mov r3, r11
.Lgk175_24:
	ldr r12, =gk_static_222
	vldr s8, [r12]
.Lgk175_25:
.Lgk175_26:
	vsub.f32 s8, s8, s12
.Lgk175_27:
	ldr r12, =gk_static_223
	vldr s4, [r12]
.Lgk175_28:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk175_57
.Lgk175_29:
	ldr r12, =gk_static_224
	vldr s12, [r12]
.Lgk175_30:
.Lgk175_31:
	vmov s8, r7
.Lgk175_32:
	vsub.f32 s12, s12, s8
.Lgk175_33:
.Lgk175_34:
	vmov.f32 s8, s12
.Lgk175_35:
.Lgk175_36:
	vmov s12, r7
.Lgk175_37:
.Lgk175_38:
	vmul.f32 s12, s12, s16
.Lgk175_39:
.Lgk175_40:
	vmov.f32 s4, s12
.Lgk175_41:
.Lgk175_42:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk175_43:
	add r12, r10, r6
	vldmia r12, {s0-s3}
.Lgk175_44:
	vmov.f32 s8, s8
	vmov.f32 s9, s8
	vmov.f32 s10, s8
	vmov.f32 s11, s8
.Lgk175_45:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk175_46:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk175_47:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk175_48:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk175_49:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk175_50:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk175_51:
	mov r0, r4
.Lgk175_52:
.Lgk175_53:
	add r12, r10, r3
	blx r12
.Lgk175_54:
.Lgk175_55:
.Lgk175_56:
	b .Lgk175_165
.Lgk175_57:
	ldr r12, =gk_static_225
	vldr s8, [r12]
.Lgk175_58:
.Lgk175_59:
	vmov.f32 s4, s12
.Lgk175_60:
	vmov.f32 s0, s8
.Lgk175_61:
	vmov.f32 s20, s4
.Lgk175_62:
	vmul.f32 s20, s20, s4
.Lgk175_63:
	vsub.f32 s0, s0, s20
.Lgk175_64:
	ldr r3, =0x0
.Lgk175_65:
	vmov s20, r3
	vcvt.f32.s32 s20, s20
.Lgk175_66:
	vcmp.f32 s0, s20
	vmrs apsr_nzcv, fpscr
	bge .Lgk175_75
.Lgk175_67:
.Lgk175_68:
	vmov.f32 s0, s4
.Lgk175_69:
	vmul.f32 s0, s0, s4
.Lgk175_70:
	vsub.f32 s8, s8, s0
.Lgk175_71:
	ldr r12, =gk_static_226
	vldr s4, [r12]
.Lgk175_72:
	vsub.f32 s4, s4, s8
.Lgk175_73:
	vmov r3, s4
.Lgk175_74:
	b .Lgk175_80
.Lgk175_75:
.Lgk175_76:
	vmov.f32 s0, s4
.Lgk175_77:
	vmul.f32 s0, s0, s4
.Lgk175_78:
	vsub.f32 s8, s8, s0
.Lgk175_79:
	vmov r3, s8
.Lgk175_80:
	vmov s8, r3
.Lgk175_81:
	vsqrt.f32 s8, s8
.Lgk175_82:
.Lgk175_83:
	vmov.f32 s4, s8
.Lgk175_84:
	vsub.f32 s4, s4, s12
.Lgk175_85:
	vmov.f32 s0, s8
.Lgk175_86:
	vadd.f32 s0, s0, s12
.Lgk175_87:
	ldr r12, =gk_static_227
	vldr s12, [r12]
.Lgk175_88:
	vcmp.f32 s12, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk175_92
.Lgk175_89:
.Lgk175_90:
	vdiv.f32 s4, s4, s0
.Lgk175_91:
	b .Lgk175_101
.Lgk175_92:
	ldr r3, =0x7f7fffff
.Lgk175_93:
	ldr r2, =0x80000000
.Lgk175_94:
	vmov r1, s4
.Lgk175_95:
	and r1, r1, r2
.Lgk175_96:
	eor r3, r3, r1
.Lgk175_97:
	vmov r1, s0
.Lgk175_98:
	and r1, r1, r2
.Lgk175_99:
	eor r3, r3, r1
.Lgk175_100:
	vmov s4, r3
.Lgk175_101:
.Lgk175_102:
	ldr r12, =gk_static_228
	vldr s12, [r12]
.Lgk175_103:
	ldr r12, =gk_static_229
	vldr s0, [r12]
.Lgk175_104:
	vcmp.f32 s0, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk175_108
.Lgk175_105:
	vmov.f32 s20, s12
.Lgk175_106:
	vdiv.f32 s20, s20, s8
.Lgk175_107:
	b .Lgk175_117
.Lgk175_108:
	ldr r3, =0x7f7fffff
.Lgk175_109:
	ldr r2, =0x80000000
.Lgk175_110:
	vmov r1, s12
.Lgk175_111:
	and r1, r1, r2
.Lgk175_112:
	eor r3, r3, r1
.Lgk175_113:
	vmov r1, s8
.Lgk175_114:
	and r1, r1, r2
.Lgk175_115:
	eor r3, r3, r1
.Lgk175_116:
	vmov s20, r3
.Lgk175_117:
.Lgk175_118:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk175_119:
	vmov r0, s4
.Lgk175_120:
.Lgk175_121:
	add r12, r10, r3
	blx r12
.Lgk175_122:
.Lgk175_123:
	mov r8, sp
	sub r8, r8, r10
.Lgk175_124:
	vmov s12, r0
.Lgk175_125:
.Lgk175_126:
	ldr r12, =gk_static_230
	vldr s8, [r12]
.Lgk175_127:
.Lgk175_128:
	vmov s4, r7
.Lgk175_129:
	vsub.f32 s8, s8, s4
.Lgk175_130:
.Lgk175_131:
	vmul.f32 s8, s8, s12
.Lgk175_132:
	add r12, r10, r8
	vstr s8, [r12]
.Lgk175_133:
	vmov s8, r7
.Lgk175_134:
.Lgk175_135:
	vmul.f32 s8, s8, s12
.Lgk175_136:
	vmul.f32 s8, s8, s16
.Lgk175_137:
	add r12, r10, r8
	add r12, r12, #4
	vstr s8, [r12]
.Lgk175_138:
	ldr r12, =__gk_symoff_vector_sin_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk175_139:
	mov r0, r8
.Lgk175_140:
	mov r1, r8
.Lgk175_141:
.Lgk175_142:
	add r12, r10, r3
	blx r12
.Lgk175_143:
.Lgk175_144:
	add r12, r10, r8
	vldmia r12, {s8-s11}
.Lgk175_145:
.Lgk175_146:
.Lgk175_147:
	vmov.f32 s4, s20
.Lgk175_148:
.Lgk175_149:
.Lgk175_150:
.Lgk175_151:
.Lgk175_152:
.Lgk175_153:
.Lgk175_154:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk175_155:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk175_156:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk175_157:
	add r12, r10, r6
	vldmia r12, {s0-s3}
.Lgk175_158:
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk175_159:
	vmul.f32 s12, s12, s4
	vmul.f32 s13, s13, s5
	vmul.f32 s14, s14, s6
	vmul.f32 s15, s15, s7
.Lgk175_160:
	vmov.f32 s8, s9
	vmov.f32 s9, s9
	vmov.f32 s10, s9
	vmov.f32 s11, s9
.Lgk175_161:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk175_162:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk175_163:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk175_164:
	vmov.f32 s12, s12
.Lgk175_165:
.Lgk175_166:
	mov r0, r4
.Lgk175_167:
.Lgk175_168:
	add sp, sp, #16
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_slerp_bang, .-gkfn_quaternion_slerp_bang
	.ltorg

	.global gkfn_quaternion_pseudo_slerp_bang
	.type gkfn_quaternion_pseudo_slerp_bang, %function
gkfn_quaternion_pseudo_slerp_bang:
	push {r4, r5, r6, r7, lr}
.Lgk176_0:
.Lgk176_1:
	mov r4, r0
.Lgk176_2:
	mov r5, r1
.Lgk176_3:
	mov r6, r2
.Lgk176_4:
	mov r7, r3
.Lgk176_5:
	ldr r12, =__gk_symoff_quaternion_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk176_6:
	mov r0, r5
.Lgk176_7:
	mov r1, r6
.Lgk176_8:
.Lgk176_9:
	add r12, r10, r3
	blx r12
.Lgk176_10:
.Lgk176_11:
	ldr r12, =gk_static_231
	vldr s12, [r12]
.Lgk176_12:
	vmov s8, r0
.Lgk176_13:
	vmov.f32 s4, s12
.Lgk176_14:
	ldr r12, =gk_static_232
	vldr s12, [r12]
.Lgk176_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk176_22
.Lgk176_16:
	ldr r12, =gk_static_233
	vldr s12, [r12]
.Lgk176_17:
	vsub.f32 s12, s12, s8
.Lgk176_18:
	ldr r12, =gk_static_234
	vldr s12, [r12]
.Lgk176_19:
	vmov.f32 s4, s12
.Lgk176_20:
	vmov r3, s12
.Lgk176_21:
	b .Lgk176_23
.Lgk176_22:
	mov r3, r11
.Lgk176_23:
	ldr r12, =gk_static_235
	vldr s12, [r12]
.Lgk176_24:
.Lgk176_25:
	vmov s8, r7
.Lgk176_26:
	vsub.f32 s12, s12, s8
.Lgk176_27:
.Lgk176_28:
	vmov.f32 s12, s12
.Lgk176_29:
.Lgk176_30:
	vmov s8, r7
.Lgk176_31:
.Lgk176_32:
	vmul.f32 s8, s8, s4
.Lgk176_33:
.Lgk176_34:
	vmov.f32 s8, s8
.Lgk176_35:
.Lgk176_36:
.Lgk176_37:
	add r12, r10, r5
	vldmia r12, {s4-s7}
.Lgk176_38:
	add r12, r10, r6
	vldmia r12, {s0-s3}
.Lgk176_39:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk176_40:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk176_41:
	vmov.f32 s8, s8
	vmov.f32 s9, s8
	vmov.f32 s10, s8
	vmov.f32 s11, s8
.Lgk176_42:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk176_43:
	vadd.f32 s4, s12, s8
	vadd.f32 s5, s13, s9
	vadd.f32 s6, s14, s10
	vadd.f32 s7, s15, s11
.Lgk176_44:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk176_45:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk176_46:
	mov r0, r4
.Lgk176_47:
.Lgk176_48:
	add r12, r10, r3
	blx r12
.Lgk176_49:
.Lgk176_50:
	mov r0, r4
.Lgk176_51:
.Lgk176_52:
	pop {r4, r5, r6, r7, pc}
	.size gkfn_quaternion_pseudo_slerp_bang, .-gkfn_quaternion_pseudo_slerp_bang
	.ltorg

	.global gkfn_quaternion_zxy_bang
	.type gkfn_quaternion_zxy_bang, %function
gkfn_quaternion_zxy_bang:
	push {r4, r5, r6, r7, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	sub sp, sp, #48
.Lgk177_0:
.Lgk177_1:
	mov r4, r0
.Lgk177_2:
.Lgk177_3:
	ldr r12, =0xc3f0
	add r12, r12, r10
	vldmia r12, {s24-s27}
.Lgk177_4:
	mov r7, sp
	sub r7, r7, r10
.Lgk177_5:
	add r5, sp, #16
	sub r5, r5, r10
.Lgk177_6:
	add r6, sp, #32
	sub r6, r6, r10
.Lgk177_7:
.Lgk177_8:
.Lgk177_9:
.Lgk177_10:
	ldr r12, =__gk_symoff_vector_rad_lt_vector_deg_sl2_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk177_11:
	mov r0, r7
.Lgk177_12:
.Lgk177_13:
.Lgk177_14:
	add r12, r10, r3
	blx r12
.Lgk177_15:
.Lgk177_16:
	ldr r12, =__gk_symoff_vector_sincos_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk177_17:
	mov r0, r5
.Lgk177_18:
	mov r1, r6
.Lgk177_19:
	mov r2, r7
.Lgk177_20:
.Lgk177_21:
	add r12, r10, r3
	blx r12
.Lgk177_22:
.Lgk177_23:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk177_24:
	add r12, r10, r6
	vldmia r12, {s8-s11}
.Lgk177_25:
.Lgk177_26:
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk177_27:
	vmul.f32 s4, s24, s4
	vmul.f32 s5, s25, s5
	vmul.f32 s6, s26, s6
	vmul.f32 s7, s27, s7
.Lgk177_28:
	vmov.f32 s23, s7
.Lgk177_29:
	vadd.f32 s4, s24, s8
	vadd.f32 s5, s25, s9
	vadd.f32 s6, s26, s10
	vadd.f32 s7, s27, s11
.Lgk177_30:
	vmov.f32 s20, s4
	vmov.f32 s21, s5
	vmov.f32 s22, s6
.Lgk177_31:
	vsub.f32 s4, s24, s20
	vsub.f32 s5, s25, s21
	vsub.f32 s6, s26, s22
	vsub.f32 s7, s27, s23
.Lgk177_32:
	vmov.f32 s21, s5
	vmov.f32 s22, s6
.Lgk177_33:
	vadd.f32 s4, s24, s12
	vadd.f32 s5, s25, s13
	vadd.f32 s6, s26, s14
	vadd.f32 s7, s27, s15
.Lgk177_34:
	vmov.f32 s16, s4
	vmov.f32 s17, s5
	vmov.f32 s18, s6
.Lgk177_35:
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk177_36:
	vmul.f32 s4, s24, s4
	vmul.f32 s5, s25, s5
	vmul.f32 s6, s26, s6
	vmul.f32 s7, s27, s7
.Lgk177_37:
	vmov.f32 s19, s7
.Lgk177_38:
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	vldr s4, [sp, #4]
	vldr s5, [sp, #8]
	vldr s6, [sp, #0]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk177_39:
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	vldr s12, [sp, #8]
	vldr s13, [sp, #0]
	vldr s14, [sp, #4]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk177_40:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk177_41:
	vmov.f32 s12, s4
	vmov.f32 s13, s5
	vmov.f32 s14, s6
	vmov.f32 s15, s7
.Lgk177_42:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s4, [sp, #4]
	vldr s5, [sp, #8]
	vldr s6, [sp, #0]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk177_43:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s0, [sp, #8]
	vldr s1, [sp, #0]
	vldr s2, [sp, #4]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk177_44:
	vmul.f32 s4, s4, s0
	vmul.f32 s5, s5, s1
	vmul.f32 s6, s6, s2
	vmul.f32 s7, s7, s3
.Lgk177_45:
	vsub.f32 s4, s12, s4
	vsub.f32 s5, s13, s5
	vsub.f32 s6, s14, s6
	vsub.f32 s7, s15, s7
.Lgk177_46:
.Lgk177_47:
	sub sp, sp, #16
	vstmia sp, {s8-s11}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk177_48:
	sub sp, sp, #16
	vstmia sp, {s8-s11}
	vldr s8, [sp, #8]
	vldr s9, [sp, #0]
	vldr s10, [sp, #4]
	vldr s11, [sp, #0]
	add sp, sp, #16
.Lgk177_49:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk177_50:
.Lgk177_51:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s8, [sp, #4]
	vldr s9, [sp, #8]
	vldr s10, [sp, #0]
	vldr s11, [sp, #0]
	add sp, sp, #16
.Lgk177_52:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s0, [sp, #8]
	vldr s1, [sp, #0]
	vldr s2, [sp, #4]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk177_53:
	vmul.f32 s8, s8, s0
	vmul.f32 s9, s9, s1
	vmul.f32 s10, s10, s2
	vmul.f32 s11, s11, s3
.Lgk177_54:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk177_55:
.Lgk177_56:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk177_57:
	vmul.f32 s12, s24, s12
	vmul.f32 s13, s25, s13
	vmul.f32 s14, s26, s14
	vmul.f32 s15, s27, s15
.Lgk177_58:
	vmov.f32 s7, s15
.Lgk177_59:
	vmov.f32 s12, s8
	vmov.f32 s13, s8
	vmov.f32 s14, s8
	vmov.f32 s15, s8
.Lgk177_60:
	vmul.f32 s12, s24, s12
	vmul.f32 s13, s25, s13
	vmul.f32 s14, s26, s14
	vmul.f32 s15, s27, s15
.Lgk177_61:
	vmov.f32 s11, s15
.Lgk177_62:
	vmul.f32 s12, s4, s20
	vmul.f32 s13, s5, s21
	vmul.f32 s14, s6, s22
	vmul.f32 s15, s7, s23
.Lgk177_63:
	vmul.f32 s8, s8, s16
	vmul.f32 s9, s9, s17
	vmul.f32 s10, s10, s18
	vmul.f32 s11, s11, s19
.Lgk177_64:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk177_65:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk177_66:
	mov r0, r4
.Lgk177_67:
.Lgk177_68:
	add sp, sp, #48
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, r7, pc}
	.size gkfn_quaternion_zxy_bang, .-gkfn_quaternion_zxy_bang
	.ltorg

	.global gkfn_vector_x_quaternion_bang
	.type gkfn_vector_x_quaternion_bang, %function
gkfn_vector_x_quaternion_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk178_0:
.Lgk178_1:
	mov r4, r0
.Lgk178_2:
.Lgk178_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk178_4:
.Lgk178_5:
	ldr r3, =0x0
.Lgk178_6:
.Lgk178_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk178_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk178_9:
	ldr r3, =0x0
.Lgk178_10:
.Lgk178_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk178_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk178_13:
	ldr r3, =0x0
.Lgk178_14:
.Lgk178_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk178_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk178_17:
	ldr r3, =0x0
.Lgk178_18:
.Lgk178_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk178_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk178_21:
.Lgk178_22:
.Lgk178_23:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk178_24:
	mov r0, r5
.Lgk178_25:
.Lgk178_26:
.Lgk178_27:
	add r12, r10, r3
	blx r12
.Lgk178_28:
.Lgk178_29:
.Lgk178_30:
.Lgk178_31:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk178_32:
.Lgk178_33:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk178_34:
.Lgk178_35:
	mov r0, r4
.Lgk178_36:
.Lgk178_37:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_vector_x_quaternion_bang, .-gkfn_vector_x_quaternion_bang
	.ltorg

	.global gkfn_vector_y_quaternion_bang
	.type gkfn_vector_y_quaternion_bang, %function
gkfn_vector_y_quaternion_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk179_0:
.Lgk179_1:
	mov r4, r0
.Lgk179_2:
.Lgk179_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk179_4:
.Lgk179_5:
	ldr r3, =0x0
.Lgk179_6:
.Lgk179_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk179_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk179_9:
	ldr r3, =0x0
.Lgk179_10:
.Lgk179_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk179_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk179_13:
	ldr r3, =0x0
.Lgk179_14:
.Lgk179_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk179_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk179_17:
	ldr r3, =0x0
.Lgk179_18:
.Lgk179_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk179_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk179_21:
.Lgk179_22:
.Lgk179_23:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk179_24:
	mov r0, r5
.Lgk179_25:
.Lgk179_26:
.Lgk179_27:
	add r12, r10, r3
	blx r12
.Lgk179_28:
.Lgk179_29:
	ldr r3, =0x10
.Lgk179_30:
	add r3, r3, r5
.Lgk179_31:
.Lgk179_32:
	add r12, r10, r3
	vldmia r12, {s12-s15}
.Lgk179_33:
.Lgk179_34:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk179_35:
.Lgk179_36:
	mov r0, r4
.Lgk179_37:
.Lgk179_38:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_vector_y_quaternion_bang, .-gkfn_vector_y_quaternion_bang
	.ltorg

	.global gkfn_vector_z_quaternion_bang
	.type gkfn_vector_z_quaternion_bang, %function
gkfn_vector_z_quaternion_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk180_0:
.Lgk180_1:
	mov r4, r0
.Lgk180_2:
.Lgk180_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk180_4:
.Lgk180_5:
	ldr r3, =0x0
.Lgk180_6:
.Lgk180_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk180_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk180_9:
	ldr r3, =0x0
.Lgk180_10:
.Lgk180_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk180_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk180_13:
	ldr r3, =0x0
.Lgk180_14:
.Lgk180_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk180_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk180_17:
	ldr r3, =0x0
.Lgk180_18:
.Lgk180_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk180_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk180_21:
.Lgk180_22:
.Lgk180_23:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk180_24:
	mov r0, r5
.Lgk180_25:
.Lgk180_26:
.Lgk180_27:
	add r12, r10, r3
	blx r12
.Lgk180_28:
.Lgk180_29:
	ldr r3, =0x20
.Lgk180_30:
	add r3, r3, r5
.Lgk180_31:
.Lgk180_32:
	add r12, r10, r3
	vldmia r12, {s12-s15}
.Lgk180_33:
.Lgk180_34:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk180_35:
.Lgk180_36:
	mov r0, r4
.Lgk180_37:
.Lgk180_38:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_vector_z_quaternion_bang, .-gkfn_vector_z_quaternion_bang
	.ltorg

	.global gkfn_quaternion_y_angle
	.type gkfn_quaternion_y_angle, %function
gkfn_quaternion_y_angle:
	push {lr}
	sub sp, sp, #16
.Lgk181_0:
.Lgk181_1:
	mov r1, r0
.Lgk181_2:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk181_3:
	mov r0, sp
	sub r0, r0, r10
.Lgk181_4:
.Lgk181_5:
.Lgk181_6:
.Lgk181_7:
	add r12, r10, r3
	blx r12
.Lgk181_8:
.Lgk181_9:
.Lgk181_10:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk181_11:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk181_12:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk181_13:
	vmov r0, s12
.Lgk181_14:
	vmov r1, s8
.Lgk181_15:
.Lgk181_16:
	add r12, r10, r3
	blx r12
.Lgk181_17:
.Lgk181_18:
.Lgk181_19:
.Lgk181_20:
.Lgk181_21:
	add sp, sp, #16
	pop {pc}
	.size gkfn_quaternion_y_angle, .-gkfn_quaternion_y_angle
	.ltorg

	.global gkfn_quaternion_vector_y_angle
	.type gkfn_quaternion_vector_y_angle, %function
gkfn_quaternion_vector_y_angle:
	push {r4, r5, lr}
.Lgk182_0:
.Lgk182_1:
.Lgk182_2:
	mov r5, r1
.Lgk182_3:
	ldr r12, =__gk_symoff_quaternion_y_angle
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk182_4:
.Lgk182_5:
.Lgk182_6:
	add r12, r10, r3
	blx r12
.Lgk182_7:
	mov r4, r0
.Lgk182_8:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk182_9:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk182_10:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk182_11:
	vmov r0, s12
.Lgk182_12:
	vmov r1, s8
.Lgk182_13:
.Lgk182_14:
	add r12, r10, r3
	blx r12
.Lgk182_15:
.Lgk182_16:
	vmov s12, r4
.Lgk182_17:
	vmov s8, r0
.Lgk182_18:
	ldr r12, =__gk_symoff_deg_diff
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk182_19:
	vmov r0, s12
.Lgk182_20:
	vmov r1, s8
.Lgk182_21:
.Lgk182_22:
	add r12, r10, r3
	blx r12
.Lgk182_23:
.Lgk182_24:
.Lgk182_25:
.Lgk182_26:
.Lgk182_27:
	pop {r4, r5, pc}
	.size gkfn_quaternion_vector_y_angle, .-gkfn_quaternion_vector_y_angle
	.ltorg

	.global gkfn_quaternion_rotate_local_x_bang
	.type gkfn_quaternion_rotate_local_x_bang, %function
gkfn_quaternion_rotate_local_x_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk183_0:
.Lgk183_1:
	mov r4, r0
.Lgk183_2:
	mov r5, r1
.Lgk183_3:
.Lgk183_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk183_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk183_6:
.Lgk183_7:
	ldr r1, =0x0
.Lgk183_8:
.Lgk183_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk183_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk183_11:
.Lgk183_12:
	ldr r1, =0xc400
.Lgk183_13:
.Lgk183_14:
.Lgk183_15:
.Lgk183_16:
.Lgk183_17:
	add r12, r10, r3
	blx r12
.Lgk183_18:
.Lgk183_19:
	mov r2, r0
.Lgk183_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk183_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk183_22:
	mov r0, r4
.Lgk183_23:
	mov r1, r5
.Lgk183_24:
.Lgk183_25:
.Lgk183_26:
	add r12, r10, r3
	blx r12
.Lgk183_27:
.Lgk183_28:
.Lgk183_29:
.Lgk183_30:
	add r12, r10, r6
	blx r12
.Lgk183_31:
.Lgk183_32:
.Lgk183_33:
.Lgk183_34:
.Lgk183_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_local_x_bang, .-gkfn_quaternion_rotate_local_x_bang
	.ltorg

	.global gkfn_quaternion_rotate_local_y_bang
	.type gkfn_quaternion_rotate_local_y_bang, %function
gkfn_quaternion_rotate_local_y_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk184_0:
.Lgk184_1:
	mov r4, r0
.Lgk184_2:
	mov r5, r1
.Lgk184_3:
.Lgk184_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk184_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk184_6:
.Lgk184_7:
	ldr r1, =0x0
.Lgk184_8:
.Lgk184_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk184_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk184_11:
.Lgk184_12:
	ldr r1, =0xc410
.Lgk184_13:
.Lgk184_14:
.Lgk184_15:
.Lgk184_16:
.Lgk184_17:
	add r12, r10, r3
	blx r12
.Lgk184_18:
.Lgk184_19:
	mov r2, r0
.Lgk184_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk184_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk184_22:
	mov r0, r4
.Lgk184_23:
	mov r1, r5
.Lgk184_24:
.Lgk184_25:
.Lgk184_26:
	add r12, r10, r3
	blx r12
.Lgk184_27:
.Lgk184_28:
.Lgk184_29:
.Lgk184_30:
	add r12, r10, r6
	blx r12
.Lgk184_31:
.Lgk184_32:
.Lgk184_33:
.Lgk184_34:
.Lgk184_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_local_y_bang, .-gkfn_quaternion_rotate_local_y_bang
	.ltorg

	.global gkfn_quaternion_rotate_local_z_bang
	.type gkfn_quaternion_rotate_local_z_bang, %function
gkfn_quaternion_rotate_local_z_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk185_0:
.Lgk185_1:
	mov r4, r0
.Lgk185_2:
	mov r5, r1
.Lgk185_3:
.Lgk185_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk185_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk185_6:
.Lgk185_7:
	ldr r1, =0x0
.Lgk185_8:
.Lgk185_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk185_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk185_11:
.Lgk185_12:
	ldr r1, =0xc420
.Lgk185_13:
.Lgk185_14:
.Lgk185_15:
.Lgk185_16:
.Lgk185_17:
	add r12, r10, r3
	blx r12
.Lgk185_18:
.Lgk185_19:
	mov r2, r0
.Lgk185_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk185_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk185_22:
	mov r0, r4
.Lgk185_23:
	mov r1, r5
.Lgk185_24:
.Lgk185_25:
.Lgk185_26:
	add r12, r10, r3
	blx r12
.Lgk185_27:
.Lgk185_28:
.Lgk185_29:
.Lgk185_30:
	add r12, r10, r6
	blx r12
.Lgk185_31:
.Lgk185_32:
.Lgk185_33:
.Lgk185_34:
.Lgk185_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_local_z_bang, .-gkfn_quaternion_rotate_local_z_bang
	.ltorg

	.global gkfn_quaternion_rotate_y_bang
	.type gkfn_quaternion_rotate_y_bang, %function
gkfn_quaternion_rotate_y_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk186_0:
.Lgk186_1:
	mov r5, r0
.Lgk186_2:
	mov r4, r1
.Lgk186_3:
.Lgk186_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk186_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk186_6:
.Lgk186_7:
	ldr r1, =0x0
.Lgk186_8:
.Lgk186_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk186_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk186_11:
.Lgk186_12:
	ldr r1, =0xc430
.Lgk186_13:
.Lgk186_14:
.Lgk186_15:
.Lgk186_16:
.Lgk186_17:
	add r12, r10, r3
	blx r12
.Lgk186_18:
.Lgk186_19:
	mov r1, r0
.Lgk186_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk186_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk186_22:
	mov r0, r5
.Lgk186_23:
.Lgk186_24:
	mov r2, r4
.Lgk186_25:
.Lgk186_26:
	add r12, r10, r3
	blx r12
.Lgk186_27:
.Lgk186_28:
.Lgk186_29:
.Lgk186_30:
	add r12, r10, r6
	blx r12
.Lgk186_31:
.Lgk186_32:
.Lgk186_33:
.Lgk186_34:
.Lgk186_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_y_bang, .-gkfn_quaternion_rotate_y_bang
	.ltorg

	.global gkfn_quaternion_rotate_x_bang
	.type gkfn_quaternion_rotate_x_bang, %function
gkfn_quaternion_rotate_x_bang:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #32
.Lgk187_0:
.Lgk187_1:
	mov r5, r0
.Lgk187_2:
	mov r4, r1
.Lgk187_3:
	mov r6, r2
.Lgk187_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r7, [r10, r12]
.Lgk187_5:
	mov r8, sp
	sub r8, r8, r10
.Lgk187_6:
.Lgk187_7:
	ldr r3, =0x0
.Lgk187_8:
.Lgk187_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk187_10:
	add r12, r10, r8
	vstmia r12, {s12-s15}
.Lgk187_11:
.Lgk187_12:
	ldr r12, =__gk_symoff_vector_x_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk187_13:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk187_14:
.Lgk187_15:
	ldr r2, =0x0
.Lgk187_16:
.Lgk187_17:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk187_18:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk187_19:
.Lgk187_20:
.Lgk187_21:
	mov r1, r4
.Lgk187_22:
.Lgk187_23:
	add r12, r10, r3
	blx r12
.Lgk187_24:
	mov r1, r0
.Lgk187_25:
	mov r0, r8
.Lgk187_26:
.Lgk187_27:
	mov r2, r6
.Lgk187_28:
.Lgk187_29:
	add r12, r10, r7
	blx r12
.Lgk187_30:
.Lgk187_31:
	mov r1, r0
.Lgk187_32:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk187_33:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk187_34:
	mov r0, r5
.Lgk187_35:
.Lgk187_36:
	mov r2, r4
.Lgk187_37:
.Lgk187_38:
	add r12, r10, r3
	blx r12
.Lgk187_39:
.Lgk187_40:
.Lgk187_41:
.Lgk187_42:
	add r12, r10, r6
	blx r12
.Lgk187_43:
.Lgk187_44:
.Lgk187_45:
.Lgk187_46:
.Lgk187_47:
	add sp, sp, #32
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_rotate_x_bang, .-gkfn_quaternion_rotate_x_bang
	.ltorg

	.global gkfn_quaternion_rotate_z_bang
	.type gkfn_quaternion_rotate_z_bang, %function
gkfn_quaternion_rotate_z_bang:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #32
.Lgk188_0:
.Lgk188_1:
	mov r5, r0
.Lgk188_2:
	mov r4, r1
.Lgk188_3:
	mov r6, r2
.Lgk188_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r7, [r10, r12]
.Lgk188_5:
	mov r8, sp
	sub r8, r8, r10
.Lgk188_6:
.Lgk188_7:
	ldr r3, =0x0
.Lgk188_8:
.Lgk188_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk188_10:
	add r12, r10, r8
	vstmia r12, {s12-s15}
.Lgk188_11:
.Lgk188_12:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk188_13:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk188_14:
.Lgk188_15:
	ldr r2, =0x0
.Lgk188_16:
.Lgk188_17:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk188_18:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk188_19:
.Lgk188_20:
.Lgk188_21:
	mov r1, r4
.Lgk188_22:
.Lgk188_23:
	add r12, r10, r3
	blx r12
.Lgk188_24:
	mov r1, r0
.Lgk188_25:
	mov r0, r8
.Lgk188_26:
.Lgk188_27:
	mov r2, r6
.Lgk188_28:
.Lgk188_29:
	add r12, r10, r7
	blx r12
.Lgk188_30:
.Lgk188_31:
	mov r1, r0
.Lgk188_32:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk188_33:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk188_34:
	mov r0, r5
.Lgk188_35:
.Lgk188_36:
	mov r2, r4
.Lgk188_37:
.Lgk188_38:
	add r12, r10, r3
	blx r12
.Lgk188_39:
.Lgk188_40:
.Lgk188_41:
.Lgk188_42:
	add r12, r10, r6
	blx r12
.Lgk188_43:
.Lgk188_44:
.Lgk188_45:
.Lgk188_46:
.Lgk188_47:
	add sp, sp, #32
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_rotate_z_bang, .-gkfn_quaternion_rotate_z_bang
	.ltorg

	.global gkfn_quaternion_delta_y
	.type gkfn_quaternion_delta_y, %function
gkfn_quaternion_delta_y:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #32
.Lgk189_0:
.Lgk189_1:
	mov r3, r0
.Lgk189_2:
	mov r6, r1
.Lgk189_3:
	ldr r12, =__gk_symoff_acos
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk189_4:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r5, [r10, r12]
.Lgk189_5:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk189_6:
	mov r0, sp
	sub r0, r0, r10
.Lgk189_7:
.Lgk189_8:
	mov r1, r3
.Lgk189_9:
.Lgk189_10:
	add r12, r10, r2
	blx r12
.Lgk189_11:
	mov r7, r0
.Lgk189_12:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk189_13:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk189_14:
.Lgk189_15:
	mov r1, r6
.Lgk189_16:
.Lgk189_17:
	add r12, r10, r3
	blx r12
.Lgk189_18:
	mov r1, r0
.Lgk189_19:
	mov r0, r7
.Lgk189_20:
.Lgk189_21:
.Lgk189_22:
	add r12, r10, r5
	blx r12
.Lgk189_23:
.Lgk189_24:
.Lgk189_25:
.Lgk189_26:
	add r12, r10, r4
	blx r12
.Lgk189_27:
.Lgk189_28:
.Lgk189_29:
.Lgk189_30:
	add sp, sp, #32
	pop {r4, r5, r6, r7, pc}
	.size gkfn_quaternion_delta_y, .-gkfn_quaternion_delta_y
	.ltorg

	.global gkfn_quaternion_rotate_y_to_vector_bang
	.type gkfn_quaternion_rotate_y_to_vector_bang, %function
gkfn_quaternion_rotate_y_to_vector_bang:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #56
.Lgk190_0:
.Lgk190_1:
	mov r5, r0
.Lgk190_2:
	mov r4, r1
.Lgk190_3:
.Lgk190_4:
	mov r7, r3
.Lgk190_5:
	mov r6, sp
	sub r6, r6, r10
.Lgk190_6:
.Lgk190_7:
	ldr r12, =__gk_symoff_vector_xz_normalize_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk190_8:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk190_9:
.Lgk190_10:
.Lgk190_11:
	add r12, r10, r2
	vldr s12, [r12]
.Lgk190_12:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk190_13:
	ldr r12, =gk_static_236
	vldr s12, [r12]
.Lgk190_14:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk190_15:
	add r12, r10, r2
	add r12, r12, #8
	vldr s12, [r12]
.Lgk190_16:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk190_17:
	ldr r12, =gk_static_237
	vldr s12, [r12]
.Lgk190_18:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk190_19:
	ldr r12, =gk_static_238
	vldr s12, [r12]
.Lgk190_20:
.Lgk190_21:
	vmov r1, s12
.Lgk190_22:
.Lgk190_23:
	add r12, r10, r3
	blx r12
.Lgk190_24:
.Lgk190_25:
	mov r3, r0
	str r3, [sp, #48]
.Lgk190_26:
	ldr r12, =__gk_symoff_quaternion_from_two_vectors_max_angle_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk190_27:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk190_28:
	add r0, sp, #32
	sub r0, r0, r10
.Lgk190_29:
.Lgk190_30:
.Lgk190_31:
	mov r1, r4
.Lgk190_32:
.Lgk190_33:
	add r12, r10, r3
	blx r12
.Lgk190_34:
	mov r1, r0
.Lgk190_35:
	mov r0, r6
.Lgk190_36:
.Lgk190_37:
	ldr r2, [sp, #48]
.Lgk190_38:
	mov r3, r7
.Lgk190_39:
.Lgk190_40:
	add r12, r10, r8
	blx r12
.Lgk190_41:
.Lgk190_42:
.Lgk190_43:
.Lgk190_44:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r7, [r10, r12]
.Lgk190_45:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk190_46:
	mov r0, r5
.Lgk190_47:
	mov r1, r6
.Lgk190_48:
	mov r2, r4
.Lgk190_49:
.Lgk190_50:
	add r12, r10, r3
	blx r12
.Lgk190_51:
.Lgk190_52:
.Lgk190_53:
.Lgk190_54:
	add r12, r10, r7
	blx r12
.Lgk190_55:
.Lgk190_56:
.Lgk190_57:
.Lgk190_58:
.Lgk190_59:
	add sp, sp, #56
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_rotate_y_to_vector_bang, .-gkfn_quaternion_rotate_y_to_vector_bang
	.ltorg

	.global gkfn_vector_rotate_y_bang
	.type gkfn_vector_rotate_y_bang, %function
gkfn_vector_rotate_y_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #80
.Lgk191_0:
.Lgk191_1:
	mov r4, r0
.Lgk191_2:
	mov r5, r1
.Lgk191_3:
.Lgk191_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk191_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk191_6:
	ldr r1, =0xc440
.Lgk191_7:
.Lgk191_8:
.Lgk191_9:
.Lgk191_10:
.Lgk191_11:
	add r12, r10, r3
	blx r12
.Lgk191_12:
.Lgk191_13:
	add r6, sp, #16
	sub r6, r6, r10
.Lgk191_14:
	mov r1, r0
.Lgk191_15:
.Lgk191_16:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk191_17:
	mov r0, r6
.Lgk191_18:
.Lgk191_19:
.Lgk191_20:
	add r12, r10, r3
	blx r12
.Lgk191_21:
.Lgk191_22:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk191_23:
	mov r0, r4
.Lgk191_24:
	mov r1, r5
.Lgk191_25:
	mov r2, r6
.Lgk191_26:
.Lgk191_27:
	add r12, r10, r3
	blx r12
.Lgk191_28:
.Lgk191_29:
.Lgk191_30:
.Lgk191_31:
.Lgk191_32:
	add sp, sp, #80
	pop {r4, r5, r6, pc}
	.size gkfn_vector_rotate_y_bang, .-gkfn_vector_rotate_y_bang
	.ltorg

	.global gkfn_vector_y_angle
	.type gkfn_vector_y_angle, %function
gkfn_vector_y_angle:
	push {lr}
.Lgk192_0:
.Lgk192_1:
.Lgk192_2:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk192_3:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk192_4:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk192_5:
	vmov r0, s12
.Lgk192_6:
	vmov r1, s8
.Lgk192_7:
.Lgk192_8:
	add r12, r10, r3
	blx r12
.Lgk192_9:
.Lgk192_10:
.Lgk192_11:
.Lgk192_12:
	pop {pc}
	.size gkfn_vector_y_angle, .-gkfn_vector_y_angle
	.ltorg

	.global gkfn_vector_x_angle
	.type gkfn_vector_x_angle, %function
gkfn_vector_x_angle:
	push {r4, lr}
	vpush {d8, d9}
.Lgk193_0:
.Lgk193_1:
.Lgk193_2:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk193_3:
	add r12, r10, r0
	add r12, r12, #4
	vldr s16, [r12]
.Lgk193_4:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk193_5:
.Lgk193_6:
.Lgk193_7:
	add r12, r10, r3
	blx r12
.Lgk193_8:
	mov r1, r0
.Lgk193_9:
	vmov r0, s16
.Lgk193_10:
.Lgk193_11:
.Lgk193_12:
	add r12, r10, r4
	blx r12
.Lgk193_13:
.Lgk193_14:
.Lgk193_15:
.Lgk193_16:
	vpop {d8, d9}
	pop {r4, pc}
	.size gkfn_vector_x_angle, .-gkfn_vector_x_angle
	.ltorg

	.global gkfn_quaterion_lt_rotate_y_vector
	.type gkfn_quaterion_lt_rotate_y_vector, %function
gkfn_quaterion_lt_rotate_y_vector:
	push {r4, r5, r6, lr}
.Lgk194_0:
.Lgk194_1:
	mov r5, r0
.Lgk194_2:
.Lgk194_3:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk194_4:
	ldr r6, =0xc450
.Lgk194_5:
	ldr r12, =__gk_symoff_vector_y_angle
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk194_6:
	mov r0, r1
.Lgk194_7:
.Lgk194_8:
	add r12, r10, r3
	blx r12
.Lgk194_9:
	mov r2, r0
.Lgk194_10:
	mov r0, r5
.Lgk194_11:
	mov r1, r6
.Lgk194_12:
.Lgk194_13:
.Lgk194_14:
	add r12, r10, r4
	blx r12
.Lgk194_15:
.Lgk194_16:
.Lgk194_17:
.Lgk194_18:
	pop {r4, r5, r6, pc}
	.size gkfn_quaterion_lt_rotate_y_vector, .-gkfn_quaterion_lt_rotate_y_vector
	.ltorg

	.global gkfn_quaternion_xz_angle
	.type gkfn_quaternion_xz_angle, %function
gkfn_quaternion_xz_angle:
	push {r4, r5, lr}
	sub sp, sp, #80
.Lgk195_0:
.Lgk195_1:
	mov r1, r0
.Lgk195_2:
	mov r5, sp
	sub r5, r5, r10
.Lgk195_3:
	add r4, sp, #64
	sub r4, r4, r10
.Lgk195_4:
.Lgk195_5:
.Lgk195_6:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk195_7:
	mov r0, r5
.Lgk195_8:
.Lgk195_9:
.Lgk195_10:
	add r12, r10, r3
	blx r12
.Lgk195_11:
.Lgk195_12:
	mov r3, r4
.Lgk195_13:
	ldr r12, =gk_static_239
	vldr s12, [r12]
.Lgk195_14:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk195_15:
	ldr r12, =gk_static_240
	vldr s12, [r12]
.Lgk195_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk195_17:
	ldr r12, =gk_static_241
	vldr s12, [r12]
.Lgk195_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk195_19:
	ldr r12, =gk_static_242
	vldr s12, [r12]
.Lgk195_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk195_21:
.Lgk195_22:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk195_23:
	mov r0, r4
.Lgk195_24:
	mov r1, r4
.Lgk195_25:
	mov r2, r5
.Lgk195_26:
.Lgk195_27:
	add r12, r10, r3
	blx r12
.Lgk195_28:
.Lgk195_29:
	ldr r12, =__gk_symoff_vector_y_angle
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk195_30:
	mov r0, r4
.Lgk195_31:
.Lgk195_32:
	add r12, r10, r3
	blx r12
.Lgk195_33:
.Lgk195_34:
.Lgk195_35:
.Lgk195_36:
.Lgk195_37:
	add sp, sp, #80
	pop {r4, r5, pc}
	.size gkfn_quaternion_xz_angle, .-gkfn_quaternion_xz_angle
	.ltorg

	.global gkfn_radmod
	.type gkfn_radmod, %function
gkfn_radmod:
	push {lr}
.Lgk196_0:
.Lgk196_1:
.Lgk196_2:
	ldr r3, =0x40490fda
.Lgk196_3:
.Lgk196_4:
	vmov s12, r3
.Lgk196_5:
.Lgk196_6:
	vmov s8, r0
.Lgk196_7:
	vadd.f32 s12, s12, s8
.Lgk196_8:
.Lgk196_9:
	ldr r12, =gk_static_243
	vldr s8, [r12]
.Lgk196_10:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk196_28
.Lgk196_11:
	ldr r3, =0xc0490fda
.Lgk196_12:
.Lgk196_13:
	vmov s8, r3
.Lgk196_14:
.Lgk196_15:
	vmov.f32 s4, s12
.Lgk196_16:
	ldr r12, =gk_static_244
	vldr s0, [r12]
.Lgk196_17:
.Lgk196_18:
	vdiv.f32 s12, s12, s0
.Lgk196_19:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk196_20:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk196_21:
.Lgk196_22:
	ldr r12, =gk_static_245
	vldr s0, [r12]
.Lgk196_23:
	vmul.f32 s12, s12, s0
.Lgk196_24:
	vsub.f32 s4, s4, s12
.Lgk196_25:
	vadd.f32 s8, s8, s4
.Lgk196_26:
	vmov r0, s8
.Lgk196_27:
	b .Lgk196_44
.Lgk196_28:
	ldr r3, =0x40490fda
.Lgk196_29:
.Lgk196_30:
	vmov s8, r3
.Lgk196_31:
.Lgk196_32:
	vmov.f32 s4, s12
.Lgk196_33:
	ldr r12, =gk_static_246
	vldr s0, [r12]
.Lgk196_34:
.Lgk196_35:
	vdiv.f32 s12, s12, s0
.Lgk196_36:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk196_37:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk196_38:
.Lgk196_39:
	ldr r12, =gk_static_247
	vldr s0, [r12]
.Lgk196_40:
	vmul.f32 s12, s12, s0
.Lgk196_41:
	vsub.f32 s4, s4, s12
.Lgk196_42:
	vadd.f32 s8, s8, s4
.Lgk196_43:
	vmov r0, s8
.Lgk196_44:
.Lgk196_45:
.Lgk196_46:
.Lgk196_47:
	pop {pc}
	.size gkfn_radmod, .-gkfn_radmod
	.ltorg

	.global gkfn_deg_
	.type gkfn_deg_, %function
gkfn_deg_:
	push {lr}
.Lgk197_0:
.Lgk197_1:
.Lgk197_2:
.Lgk197_3:
	vmov s12, r0
.Lgk197_4:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk197_5:
.Lgk197_6:
	lsl r3, r3, #16
.Lgk197_7:
.Lgk197_8:
	vmov s12, r1
.Lgk197_9:
	vcvt.s32.f32 s12, s12
	vmov r2, s12
.Lgk197_10:
.Lgk197_11:
	lsl r2, r2, #16
.Lgk197_12:
	sub r3, r3, r2
.Lgk197_13:
.Lgk197_14:
	asr r3, r3, #16
.Lgk197_15:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk197_16:
	vmov r0, s12
.Lgk197_17:
.Lgk197_18:
.Lgk197_19:
	pop {pc}
	.size gkfn_deg_, .-gkfn_deg_
	.ltorg

	.global gkfn_deg_diff
	.type gkfn_deg_diff, %function
gkfn_deg_diff:
	push {lr}
.Lgk198_0:
.Lgk198_1:
.Lgk198_2:
.Lgk198_3:
	vmov s12, r1
.Lgk198_4:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk198_5:
.Lgk198_6:
	lsl r3, r3, #16
.Lgk198_7:
.Lgk198_8:
	vmov s12, r0
.Lgk198_9:
	vcvt.s32.f32 s12, s12
	vmov r2, s12
.Lgk198_10:
.Lgk198_11:
	lsl r2, r2, #16
.Lgk198_12:
	sub r3, r3, r2
.Lgk198_13:
.Lgk198_14:
	asr r3, r3, #16
.Lgk198_15:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk198_16:
	vmov r0, s12
.Lgk198_17:
.Lgk198_18:
.Lgk198_19:
	pop {pc}
	.size gkfn_deg_diff, .-gkfn_deg_diff
	.ltorg

	.global gkfn_deg_seek_smooth
	.type gkfn_deg_seek_smooth, %function
gkfn_deg_seek_smooth:
	push {r4, r5, r6, lr}
.Lgk199_0:
.Lgk199_1:
	mov r4, r0
.Lgk199_2:
.Lgk199_3:
	mov r5, r2
.Lgk199_4:
	mov r6, r3
.Lgk199_5:
	ldr r12, =__gk_symoff_deg_
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk199_6:
	mov r0, r1
.Lgk199_7:
	mov r1, r4
.Lgk199_8:
.Lgk199_9:
	add r12, r10, r3
	blx r12
.Lgk199_10:
.Lgk199_11:
	vmov s12, r0
.Lgk199_12:
.Lgk199_13:
	vmov s8, r6
.Lgk199_14:
	vmul.f32 s12, s12, s8
.Lgk199_15:
.Lgk199_16:
	ldr r3, =0x0
.Lgk199_17:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk199_18:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk199_23
.Lgk199_19:
	ldr r12, =gk_static_248
	vldr s8, [r12]
.Lgk199_20:
	vsub.f32 s8, s8, s12
.Lgk199_21:
	vmov r3, s8
.Lgk199_22:
	b .Lgk199_24
.Lgk199_23:
	vmov r3, s12
.Lgk199_24:
	vmov s8, r5
.Lgk199_25:
	vmov s4, r3
.Lgk199_26:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk199_38
.Lgk199_27:
	ldr r12, =gk_static_249
	vldr s8, [r12]
.Lgk199_28:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk199_31
.Lgk199_29:
.Lgk199_30:
	b .Lgk199_35
.Lgk199_31:
	ldr r12, =gk_static_250
	vldr s12, [r12]
.Lgk199_32:
	vmov s8, r5
.Lgk199_33:
	vsub.f32 s12, s12, s8
.Lgk199_34:
	vmov r5, s12
.Lgk199_35:
	vmov s12, r5
.Lgk199_36:
.Lgk199_37:
	b .Lgk199_39
.Lgk199_38:
	mov r5, r11
.Lgk199_39:
	vmov s8, r4
.Lgk199_40:
.Lgk199_41:
	vadd.f32 s8, s8, s12
.Lgk199_42:
.Lgk199_43:
	vmov r0, s8
.Lgk199_44:
.Lgk199_45:
.Lgk199_46:
	pop {r4, r5, r6, pc}
	.size gkfn_deg_seek_smooth, .-gkfn_deg_seek_smooth
	.ltorg

	.global gkfn_deg_lerp_clamp
	.type gkfn_deg_lerp_clamp, %function
gkfn_deg_lerp_clamp:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk200_0:
.Lgk200_1:
.Lgk200_2:
.Lgk200_3:
.Lgk200_4:
	ldr r12, =gk_static_251
	vldr s12, [r12]
.Lgk200_5:
	vmov s8, r2
.Lgk200_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk200_9
.Lgk200_7:
.Lgk200_8:
	b .Lgk200_34
.Lgk200_9:
	vmov s12, r2
.Lgk200_10:
	ldr r12, =gk_static_252
	vldr s8, [r12]
.Lgk200_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk200_14
.Lgk200_12:
	mov r0, r1
.Lgk200_13:
	b .Lgk200_34
.Lgk200_14:
	vmov s16, r0
.Lgk200_15:
.Lgk200_16:
	vmov s20, r2
.Lgk200_17:
.Lgk200_18:
	ldr r12, =__gk_symoff_deg_diff
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk200_19:
.Lgk200_20:
.Lgk200_21:
.Lgk200_22:
	add r12, r10, r3
	blx r12
.Lgk200_23:
.Lgk200_24:
	vmov s12, r0
.Lgk200_25:
	vmul.f32 s20, s20, s12
.Lgk200_26:
	vadd.f32 s16, s16, s20
.Lgk200_27:
	vcvt.s32.f32 s16, s16
	vmov r3, s16
.Lgk200_28:
.Lgk200_29:
	lsl r3, r3, #16
.Lgk200_30:
.Lgk200_31:
	asr r3, r3, #16
.Lgk200_32:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk200_33:
	vmov r0, s12
.Lgk200_34:
.Lgk200_35:
.Lgk200_36:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_deg_lerp_clamp, .-gkfn_deg_lerp_clamp
	.ltorg

	.global gkfn_sin
	.type gkfn_sin, %function
gkfn_sin:
	push {lr}
.Lgk201_0:
.Lgk201_1:
.Lgk201_2:
	ldr r12, =gk_static_253
	vldr s12, [r12]
.Lgk201_3:
.Lgk201_4:
	vmov s8, r0
.Lgk201_5:
	vcvt.s32.f32 s8, s8
	vmov r3, s8
.Lgk201_6:
.Lgk201_7:
	lsl r3, r3, #16
.Lgk201_8:
.Lgk201_9:
	asr r3, r3, #16
.Lgk201_10:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk201_11:
	vmul.f32 s12, s12, s8
.Lgk201_12:
.Lgk201_13:
	vmov.f32 s8, s12
.Lgk201_14:
.Lgk201_15:
	ldr r12, =gk_static_254
	vldr s8, [r12]
.Lgk201_16:
.Lgk201_17:
	vmul.f32 s8, s8, s12
.Lgk201_18:
.Lgk201_19:
	vmov.f32 s4, s12
.Lgk201_20:
	vmul.f32 s4, s4, s12
.Lgk201_21:
.Lgk201_22:
.Lgk201_23:
	vmul.f32 s12, s12, s4
.Lgk201_24:
.Lgk201_25:
.Lgk201_26:
	ldr r12, =gk_static_255
	vldr s0, [r12]
.Lgk201_27:
.Lgk201_28:
	vmul.f32 s0, s0, s12
.Lgk201_29:
	vadd.f32 s8, s8, s0
.Lgk201_30:
.Lgk201_31:
.Lgk201_32:
	vmul.f32 s12, s12, s4
.Lgk201_33:
.Lgk201_34:
.Lgk201_35:
	ldr r12, =gk_static_256
	vldr s0, [r12]
.Lgk201_36:
.Lgk201_37:
	vmul.f32 s0, s0, s12
.Lgk201_38:
	vadd.f32 s8, s8, s0
.Lgk201_39:
.Lgk201_40:
.Lgk201_41:
	vmul.f32 s12, s12, s4
.Lgk201_42:
.Lgk201_43:
.Lgk201_44:
	ldr r12, =gk_static_257
	vldr s0, [r12]
.Lgk201_45:
.Lgk201_46:
	vmul.f32 s0, s0, s12
.Lgk201_47:
	vadd.f32 s8, s8, s0
.Lgk201_48:
.Lgk201_49:
.Lgk201_50:
	vmul.f32 s12, s12, s4
.Lgk201_51:
.Lgk201_52:
.Lgk201_53:
	ldr r12, =gk_static_258
	vldr s4, [r12]
.Lgk201_54:
.Lgk201_55:
	vmul.f32 s4, s4, s12
.Lgk201_56:
	vadd.f32 s8, s8, s4
.Lgk201_57:
.Lgk201_58:
.Lgk201_59:
.Lgk201_60:
.Lgk201_61:
.Lgk201_62:
.Lgk201_63:
.Lgk201_64:
.Lgk201_65:
.Lgk201_66:
.Lgk201_67:
	vmov r0, s8
.Lgk201_68:
.Lgk201_69:
.Lgk201_70:
	pop {pc}
	.size gkfn_sin, .-gkfn_sin
	.ltorg

	.global gkfn_sin_rad
	.type gkfn_sin_rad, %function
gkfn_sin_rad:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #40
.Lgk202_0:
.Lgk202_1:
	str r0, [sp, #8]
.Lgk202_2:
	ldr r3, [sp, #8]
	vmov s12, r3
.Lgk202_3:
.Lgk202_4:
	ldr r3, [sp, #8]
	vmov s8, r3
.Lgk202_5:
	vmul.f32 s12, s12, s8
.Lgk202_6:
.Lgk202_7:
	ldr r3, =0x3f7fffde
.Lgk202_8:
.Lgk202_9:
	vmov s16, r3
.Lgk202_10:
	ldr r3, =0xbe2aa8f5
.Lgk202_11:
.Lgk202_12:
	vmov s20, r3
.Lgk202_13:
	ldr r3, [sp, #8]
	vmov s4, r3
.Lgk202_14:
.Lgk202_15:
	vmul.f32 s4, s4, s12
.Lgk202_16:
	vmov.f32 s8, s4
	vstr s8, [sp, #16]
.Lgk202_17:
	vmov.f32 s4, s12
.Lgk202_18:
	vmul.f32 s4, s4, s12
.Lgk202_19:
.Lgk202_20:
	ldr r3, =0x3c086bf6
.Lgk202_21:
.Lgk202_22:
	vmov s24, r3
.Lgk202_23:
	vldr s8, [sp, #16]
	vmov.f32 s0, s8
.Lgk202_24:
	vmul.f32 s0, s0, s12
.Lgk202_25:
	vstr s0, [sp, #32]
.Lgk202_26:
	vmov.f32 s0, s4
.Lgk202_27:
	vldr s8, [sp, #16]
	vmul.f32 s0, s0, s8
.Lgk202_28:
.Lgk202_29:
	ldr r3, =0xb94d2072
.Lgk202_30:
.Lgk202_31:
	vmov s28, r3
.Lgk202_32:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
.Lgk202_33:
	vmul.f32 s8, s8, s4
.Lgk202_34:
	vmov.f32 s4, s8
.Lgk202_35:
	ldr r3, =0x361aa27f
.Lgk202_36:
.Lgk202_37:
	vmov s8, r3
	vstr s8, [sp, #0]
.Lgk202_38:
	ldr r3, [sp, #8]
	vmov s8, r3
.Lgk202_39:
.Lgk202_40:
	vmul.f32 s8, s8, s16
.Lgk202_41:
.Lgk202_42:
	vmov.f32 s16, s8
.Lgk202_43:
	vldr s8, [sp, #16]
	vmov.f32 s12, s8
	vstr s12, [sp, #24]
.Lgk202_44:
	vldr s12, [sp, #24]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #24]
.Lgk202_45:
	vldr s12, [sp, #24]
	vadd.f32 s16, s16, s12
.Lgk202_46:
	vmov.f32 s8, s16
.Lgk202_47:
.Lgk202_48:
	vldr s12, [sp, #32]
	vmov.f32 s16, s12
.Lgk202_49:
	vmul.f32 s16, s16, s24
.Lgk202_50:
	vadd.f32 s8, s8, s16
.Lgk202_51:
.Lgk202_52:
.Lgk202_53:
.Lgk202_54:
	vmul.f32 s0, s0, s28
.Lgk202_55:
	vadd.f32 s8, s8, s0
.Lgk202_56:
.Lgk202_57:
.Lgk202_58:
.Lgk202_59:
	vldr s12, [sp, #0]
	vmul.f32 s4, s4, s12
.Lgk202_60:
	vadd.f32 s8, s8, s4
.Lgk202_61:
	vmov r0, s8
.Lgk202_62:
.Lgk202_63:
.Lgk202_64:
	add sp, sp, #40
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_sin_rad, .-gkfn_sin_rad
	.ltorg

	.global gkfn_vector_sin_rad_bang
	.type gkfn_vector_sin_rad_bang, %function
gkfn_vector_sin_rad_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk203_0:
.Lgk203_1:
.Lgk203_2:
.Lgk203_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk203_4:
	vmul.f32 s8, s12, s12
	vmul.f32 s9, s13, s13
	vmul.f32 s10, s14, s14
	vmul.f32 s11, s15, s15
.Lgk203_5:
	ldr r12, =__gk_symoff__starsin_poly_vec2_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk203_6:
	add r12, r10, r3
	vldmia r12, {s20-s23}
.Lgk203_7:
	ldr r12, =__gk_symoff__starsin_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk203_8:
	add r12, r10, r3
	vldmia r12, {s16-s19}
.Lgk203_9:
	vmul.f32 s4, s8, s12
	vmul.f32 s5, s9, s13
	vmul.f32 s6, s10, s14
	vmul.f32 s7, s11, s15
.Lgk203_10:
	vmul.f32 s0, s8, s8
	vmul.f32 s1, s9, s9
	vmul.f32 s2, s10, s10
	vmul.f32 s3, s11, s11
.Lgk203_11:
	vmov.f32 s20, s20
	vmov.f32 s21, s20
	vmov.f32 s22, s20
	vmov.f32 s23, s20
.Lgk203_12:
	vmul.f32 s20, s12, s20
	vmul.f32 s21, s13, s21
	vmul.f32 s22, s14, s22
	vmul.f32 s23, s15, s23
.Lgk203_13:
	vmul.f32 s12, s4, s8
	vmul.f32 s13, s5, s9
	vmul.f32 s14, s6, s10
	vmul.f32 s15, s7, s11
.Lgk203_14:
	vmul.f32 s8, s0, s4
	vmul.f32 s9, s1, s5
	vmul.f32 s10, s2, s6
	vmul.f32 s11, s3, s7
.Lgk203_15:
	vmov.f32 s24, s16
	vmov.f32 s25, s16
	vmov.f32 s26, s16
	vmov.f32 s27, s16
.Lgk203_16:
	vmul.f32 s24, s4, s24
	vmul.f32 s25, s5, s25
	vmul.f32 s26, s6, s26
	vmul.f32 s27, s7, s27
.Lgk203_17:
	vadd.f32 s20, s20, s24
	vadd.f32 s21, s21, s25
	vadd.f32 s22, s22, s26
	vadd.f32 s23, s23, s27
.Lgk203_18:
	vmul.f32 s4, s12, s0
	vmul.f32 s5, s13, s1
	vmul.f32 s6, s14, s2
	vmul.f32 s7, s15, s3
.Lgk203_19:
	vmov.f32 s0, s17
	vmov.f32 s1, s17
	vmov.f32 s2, s17
	vmov.f32 s3, s17
.Lgk203_20:
	vmul.f32 s0, s12, s0
	vmul.f32 s1, s13, s1
	vmul.f32 s2, s14, s2
	vmul.f32 s3, s15, s3
.Lgk203_21:
	vadd.f32 s20, s20, s0
	vadd.f32 s21, s21, s1
	vadd.f32 s22, s22, s2
	vadd.f32 s23, s23, s3
.Lgk203_22:
	vmov.f32 s12, s18
	vmov.f32 s13, s18
	vmov.f32 s14, s18
	vmov.f32 s15, s18
.Lgk203_23:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk203_24:
	vadd.f32 s20, s20, s12
	vadd.f32 s21, s21, s13
	vadd.f32 s22, s22, s14
	vadd.f32 s23, s23, s15
.Lgk203_25:
	vmov.f32 s12, s19
	vmov.f32 s13, s19
	vmov.f32 s14, s19
	vmov.f32 s15, s19
.Lgk203_26:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk203_27:
	vadd.f32 s12, s20, s12
	vadd.f32 s13, s21, s13
	vadd.f32 s14, s22, s14
	vadd.f32 s15, s23, s15
.Lgk203_28:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk203_29:
.Lgk203_30:
.Lgk203_31:
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_sin_rad_bang, .-gkfn_vector_sin_rad_bang
	.ltorg

	.global gkfn_cos_rad
	.type gkfn_cos_rad, %function
gkfn_cos_rad:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #16
.Lgk204_0:
.Lgk204_1:
.Lgk204_2:
	vmov s8, r0
.Lgk204_3:
.Lgk204_4:
	vmov s12, r0
.Lgk204_5:
	vmul.f32 s8, s8, s12
.Lgk204_6:
	vmov.f32 s12, s8
	vstr s12, [sp, #8]
.Lgk204_7:
	ldr r12, =gk_static_259
	vldr s16, [r12]
.Lgk204_8:
.Lgk204_9:
	ldr r3, =0xbefffd62
.Lgk204_10:
.Lgk204_11:
	vmov s20, r3
.Lgk204_12:
	vldr s12, [sp, #8]
	vmov.f32 s8, s12
.Lgk204_13:
	vldr s12, [sp, #8]
	vmul.f32 s8, s8, s12
.Lgk204_14:
.Lgk204_15:
	ldr r3, =0x3d2a7a28
.Lgk204_16:
.Lgk204_17:
	vmov s24, r3
.Lgk204_18:
	ldr r3, =0xbab2bc31
.Lgk204_19:
.Lgk204_20:
	vmov s28, r3
.Lgk204_21:
	vmov.f32 s4, s8
.Lgk204_22:
	vldr s12, [sp, #8]
	vmul.f32 s4, s4, s12
.Lgk204_23:
.Lgk204_24:
	vmov.f32 s0, s8
.Lgk204_25:
	vmul.f32 s0, s0, s8
.Lgk204_26:
.Lgk204_27:
	ldr r3, =0x37a933eb
.Lgk204_28:
.Lgk204_29:
	vmov s12, r3
	vstr s12, [sp, #0]
.Lgk204_30:
	vmov.f32 s12, s16
.Lgk204_31:
	vmul.f32 s12, s12, s16
.Lgk204_32:
.Lgk204_33:
	vmov.f32 s16, s12
.Lgk204_34:
.Lgk204_35:
	vldr s12, [sp, #8]
	vmul.f32 s20, s20, s12
.Lgk204_36:
	vadd.f32 s16, s16, s20
.Lgk204_37:
	vmov.f32 s12, s16
.Lgk204_38:
.Lgk204_39:
.Lgk204_40:
	vmul.f32 s24, s24, s8
.Lgk204_41:
	vadd.f32 s12, s12, s24
.Lgk204_42:
.Lgk204_43:
.Lgk204_44:
.Lgk204_45:
	vmul.f32 s28, s28, s4
.Lgk204_46:
	vadd.f32 s12, s12, s28
.Lgk204_47:
.Lgk204_48:
	vmov.f32 s8, s12
.Lgk204_49:
	vldr s12, [sp, #0]
	vmov.f32 s4, s12
.Lgk204_50:
	vmul.f32 s4, s4, s0
.Lgk204_51:
	vadd.f32 s8, s8, s4
.Lgk204_52:
	vmov r0, s8
.Lgk204_53:
.Lgk204_54:
.Lgk204_55:
	add sp, sp, #16
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_cos_rad, .-gkfn_cos_rad
	.ltorg

	.global gkfn_vector_cos_rad_bang
	.type gkfn_vector_cos_rad_bang, %function
gkfn_vector_cos_rad_bang:
	push {lr}
	vpush {d8, d9}
.Lgk205_0:
.Lgk205_1:
.Lgk205_2:
.Lgk205_3:
	ldr r12, =0xc5b0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk205_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk205_5:
	push {r0}
	vmov r0, s4
	vmov r12, s4
	eor r12, r12, r0
	vmov s4, r12
	pop {r0}
	push {r0}
	vmov r0, s5
	vmov r12, s5
	eor r12, r12, r0
	vmov s5, r12
	pop {r0}
	push {r0}
	vmov r0, s6
	vmov r12, s6
	eor r12, r12, r0
	vmov s6, r12
	pop {r0}
	push {r0}
	vmov r0, s7
	vmov r12, s7
	eor r12, r12, r0
	vmov s7, r12
	pop {r0}
.Lgk205_6:
	ldr r12, =__gk_symoff__starcos_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk205_7:
	add r12, r10, r3
	vldmia r12, {s0-s3}
.Lgk205_8:
	vmul.f32 s8, s8, s8
	vmul.f32 s9, s9, s9
	vmul.f32 s10, s10, s10
	vmul.f32 s11, s11, s11
.Lgk205_9:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk205_10:
	vadd.f32 s4, s4, s12
	vadd.f32 s5, s5, s13
	vadd.f32 s6, s6, s14
	vadd.f32 s7, s7, s15
.Lgk205_11:
	vmul.f32 s12, s8, s8
	vmul.f32 s13, s9, s9
	vmul.f32 s14, s10, s10
	vmul.f32 s15, s11, s11
.Lgk205_12:
	vmov.f32 s16, s0
	vmov.f32 s17, s0
	vmov.f32 s18, s0
	vmov.f32 s19, s0
.Lgk205_13:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk205_14:
	vadd.f32 s4, s4, s16
	vadd.f32 s5, s5, s17
	vadd.f32 s6, s6, s18
	vadd.f32 s7, s7, s19
.Lgk205_15:
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk205_16:
	vmov.f32 s16, s1
	vmov.f32 s17, s1
	vmov.f32 s18, s1
	vmov.f32 s19, s1
.Lgk205_17:
	vmul.f32 s16, s12, s16
	vmul.f32 s17, s13, s17
	vmul.f32 s18, s14, s18
	vmul.f32 s19, s15, s19
.Lgk205_18:
	vadd.f32 s4, s4, s16
	vadd.f32 s5, s5, s17
	vadd.f32 s6, s6, s18
	vadd.f32 s7, s7, s19
.Lgk205_19:
	vmul.f32 s12, s12, s12
	vmul.f32 s13, s13, s13
	vmul.f32 s14, s14, s14
	vmul.f32 s15, s15, s15
.Lgk205_20:
	vmov.f32 s16, s2
	vmov.f32 s17, s2
	vmov.f32 s18, s2
	vmov.f32 s19, s2
.Lgk205_21:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk205_22:
	vadd.f32 s4, s4, s16
	vadd.f32 s5, s5, s17
	vadd.f32 s6, s6, s18
	vadd.f32 s7, s7, s19
.Lgk205_23:
	vmov.f32 s8, s3
	vmov.f32 s9, s3
	vmov.f32 s10, s3
	vmov.f32 s11, s3
.Lgk205_24:
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk205_25:
	vadd.f32 s4, s4, s8
	vadd.f32 s5, s5, s9
	vadd.f32 s6, s6, s10
	vadd.f32 s7, s7, s11
.Lgk205_26:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk205_27:
.Lgk205_28:
.Lgk205_29:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_cos_rad_bang, .-gkfn_vector_cos_rad_bang
	.ltorg

	.global gkfn_vector_sincos_rad_bang
	.type gkfn_vector_sincos_rad_bang, %function
gkfn_vector_sincos_rad_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #144
.Lgk206_0:
.Lgk206_1:
	str r0, [sp, #16]
.Lgk206_2:
	str r1, [sp, #24]
.Lgk206_3:
.Lgk206_4:
	ldr r12, =0xc5c0
	add r12, r12, r10
	vldmia r12, {s12-s15}
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk206_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk206_6:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	push {r0}
	vmov r0, s12
	vmov r12, s12
	eor r12, r12, r0
	vmov s12, r12
	pop {r0}
	push {r0}
	vmov r0, s13
	vmov r12, s13
	eor r12, r12, r0
	vmov s13, r12
	pop {r0}
	push {r0}
	vmov r0, s14
	vmov r12, s14
	eor r12, r12, r0
	vmov s14, r12
	pop {r0}
	push {r0}
	vmov r0, s15
	vmov r12, s15
	eor r12, r12, r0
	vmov s15, r12
	pop {r0}
	add r12, sp, #80
	vstmia r12, {s12-s15}
.Lgk206_7:
	ldr r12, =__gk_symoff__starsin_poly_vec2_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk206_8:
	add r12, r10, r3
	vldmia r12, {s0-s3}
.Lgk206_9:
	vmul.f32 s12, s8, s8
	vmul.f32 s13, s9, s9
	vmul.f32 s14, s10, s10
	vmul.f32 s15, s11, s11
	add r12, sp, #128
	vstmia r12, {s12-s15}
.Lgk206_10:
	ldr r12, =__gk_symoff__starsin_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk206_11:
	add r12, r10, r3
	vldmia r12, {s12-s15}
	add r12, sp, #48
	vstmia r12, {s12-s15}
.Lgk206_12:
	ldr r12, =__gk_symoff__starcos_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk206_13:
	add r12, r10, r3
	vldmia r12, {s12-s15}
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk206_14:
	vmov.f32 s0, s0
	vmov.f32 s1, s0
	vmov.f32 s2, s0
	vmov.f32 s3, s0
.Lgk206_15:
	vmul.f32 s12, s8, s0
	vmul.f32 s13, s9, s1
	vmul.f32 s14, s10, s2
	vmul.f32 s15, s11, s3
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_16:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk206_17:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s0, s12, s12
	vmul.f32 s1, s13, s13
	vmul.f32 s2, s14, s14
	vmul.f32 s3, s15, s15
.Lgk206_18:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s16, s8, s12
	vmul.f32 s17, s9, s13
	vmul.f32 s18, s10, s14
	vmul.f32 s19, s11, s15
.Lgk206_19:
	vmul.f32 s20, s8, s8
	vmul.f32 s21, s9, s9
	vmul.f32 s22, s10, s10
	vmul.f32 s23, s11, s11
.Lgk206_20:
	vmul.f32 s24, s0, s8
	vmul.f32 s25, s1, s9
	vmul.f32 s26, s2, s10
	vmul.f32 s27, s3, s11
.Lgk206_21:
	vmul.f32 s28, s0, s0
	vmul.f32 s29, s1, s1
	vmul.f32 s30, s2, s2
	vmul.f32 s31, s3, s3
.Lgk206_22:
	vmul.f32 s12, s16, s0
	vmul.f32 s13, s17, s1
	vmul.f32 s14, s18, s2
	vmul.f32 s15, s19, s3
	vstmia sp, {s12-s15}
.Lgk206_23:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
	add r12, sp, #112
	vstmia r12, {s4-s7}
.Lgk206_24:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk206_25:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	add r12, sp, #112
	vldmia r12, {s8-s11}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_26:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk206_27:
	vmul.f32 s8, s16, s8
	vmul.f32 s9, s17, s9
	vmul.f32 s10, s18, s10
	vmul.f32 s11, s19, s11
.Lgk206_28:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_29:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk206_30:
	vmul.f32 s8, s24, s8
	vmul.f32 s9, s25, s9
	vmul.f32 s10, s26, s10
	vmul.f32 s11, s27, s11
.Lgk206_31:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_32:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk206_33:
	vldmia sp, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk206_34:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk206_35:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vmov.f32 s4, s15
	vmov.f32 s5, s15
	vmov.f32 s6, s15
	vmov.f32 s7, s15
.Lgk206_36:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	vadd.f32 s16, s12, s4
	vadd.f32 s17, s13, s5
	vadd.f32 s18, s14, s6
	vadd.f32 s19, s15, s7
	add r12, sp, #96
	vstmia r12, {s16-s19}
.Lgk206_37:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk206_38:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s4, s12, s4
	vmul.f32 s5, s13, s5
	vmul.f32 s6, s14, s6
	vmul.f32 s7, s15, s7
.Lgk206_39:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_40:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s4, s13
	vmov.f32 s5, s13
	vmov.f32 s6, s13
	vmov.f32 s7, s13
.Lgk206_41:
	vmul.f32 s4, s0, s4
	vmul.f32 s5, s1, s5
	vmul.f32 s6, s2, s6
	vmul.f32 s7, s3, s7
.Lgk206_42:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_43:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s4, s14
	vmov.f32 s5, s14
	vmov.f32 s6, s14
	vmov.f32 s7, s14
.Lgk206_44:
	vmul.f32 s4, s20, s4
	vmul.f32 s5, s21, s5
	vmul.f32 s6, s22, s6
	vmul.f32 s7, s23, s7
.Lgk206_45:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk206_46:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s0, s15
	vmov.f32 s1, s15
	vmov.f32 s2, s15
	vmov.f32 s3, s15
.Lgk206_47:
	vmul.f32 s0, s28, s0
	vmul.f32 s1, s29, s1
	vmul.f32 s2, s30, s2
	vmul.f32 s3, s31, s3
.Lgk206_48:
	add r12, sp, #96
	vldmia r12, {s4-s7}
	vadd.f32 s12, s4, s0
	vadd.f32 s13, s5, s1
	vadd.f32 s14, s6, s2
	vadd.f32 s15, s7, s3
	add r12, sp, #80
	vstmia r12, {s12-s15}
.Lgk206_49:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vstmia r12, {s8-s11}
.Lgk206_50:
	ldr r3, [sp, #24]
	add r12, sp, #80
	vldmia r12, {s12-s15}
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk206_51:
	ldr r0, =0x0
.Lgk206_52:
.Lgk206_53:
.Lgk206_54:
	add sp, sp, #144
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_sincos_rad_bang, .-gkfn_vector_sincos_rad_bang
	.ltorg

	.global gkfn_sincos_rad_bang
	.type gkfn_sincos_rad_bang, %function
gkfn_sincos_rad_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #88
.Lgk207_0:
.Lgk207_1:
	str r0, [sp, #8]
.Lgk207_2:
.Lgk207_3:
	vmov s16, r1
.Lgk207_4:
	ldr r3, =0x0
.Lgk207_5:
.Lgk207_6:
	vmov s12, r3
.Lgk207_7:
	ldr r3, =0x3f7fffde
.Lgk207_8:
.Lgk207_9:
	vmov s12, r3
.Lgk207_10:
	ldr r3, =0xbe2aa8f5
.Lgk207_11:
.Lgk207_12:
	vmov s8, r3
	vstr s8, [sp, #16]
.Lgk207_13:
	vmov.f32 s20, s16
.Lgk207_14:
	vmul.f32 s20, s20, s16
.Lgk207_15:
.Lgk207_16:
	ldr r3, =0x3c086bf6
.Lgk207_17:
.Lgk207_18:
	vmov s8, r3
	vstr s8, [sp, #80]
.Lgk207_19:
	ldr r3, =0xb94d2072
.Lgk207_20:
.Lgk207_21:
	vmov s0, r3
.Lgk207_22:
	vmov.f32 s8, s16
.Lgk207_23:
	vmul.f32 s8, s8, s12
.Lgk207_24:
	vmov.f32 s12, s8
	vstr s12, [sp, #48]
.Lgk207_25:
	vmov.f32 s12, s20
.Lgk207_26:
	vmul.f32 s12, s12, s16
.Lgk207_27:
	vmov.f32 s16, s12
.Lgk207_28:
	vmov.f32 s24, s20
.Lgk207_29:
	vmul.f32 s24, s24, s20
.Lgk207_30:
.Lgk207_31:
	ldr r3, =0x361aa27f
.Lgk207_32:
.Lgk207_33:
	vmov s12, r3
.Lgk207_34:
	ldr r3, =0x3f800000
.Lgk207_35:
.Lgk207_36:
	vmov s8, r3
	vstr s8, [sp, #56]
.Lgk207_37:
	ldr r3, =0xbeff0000
.Lgk207_38:
.Lgk207_39:
	vmov s8, r3
	vstr s8, [sp, #64]
.Lgk207_40:
	vmov.f32 s28, s16
.Lgk207_41:
	vmul.f32 s28, s28, s20
.Lgk207_42:
.Lgk207_43:
	vmov.f32 s8, s16
	vstr s8, [sp, #72]
.Lgk207_44:
	vldr s8, [sp, #72]
	vmul.f32 s8, s8, s16
	vstr s8, [sp, #72]
.Lgk207_45:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
	vstr s8, [sp, #0]
.Lgk207_46:
	vmov.f32 s4, s24
.Lgk207_47:
	vmul.f32 s4, s4, s16
.Lgk207_48:
	vmov.f32 s8, s4
	vstr s8, [sp, #24]
.Lgk207_49:
	vmov.f32 s4, s24
.Lgk207_50:
	vmul.f32 s4, s4, s24
.Lgk207_51:
	vmov.f32 s8, s4
	vstr s8, [sp, #32]
.Lgk207_52:
	vmov.f32 s4, s28
.Lgk207_53:
	vmul.f32 s4, s4, s24
.Lgk207_54:
	vmov.f32 s8, s4
	vstr s8, [sp, #40]
.Lgk207_55:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk207_56:
.Lgk207_57:
	vldr s8, [sp, #16]
	vmul.f32 s16, s16, s8
.Lgk207_58:
	vadd.f32 s4, s4, s16
.Lgk207_59:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk207_60:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk207_61:
.Lgk207_62:
	vldr s8, [sp, #80]
	vmul.f32 s28, s28, s8
.Lgk207_63:
	vadd.f32 s4, s4, s28
.Lgk207_64:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk207_65:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk207_66:
	vldr s8, [sp, #24]
	vmov.f32 s16, s8
.Lgk207_67:
	vmul.f32 s16, s16, s0
.Lgk207_68:
	vadd.f32 s4, s4, s16
.Lgk207_69:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk207_70:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk207_71:
	vldr s8, [sp, #40]
	vmov.f32 s0, s8
.Lgk207_72:
	vmul.f32 s0, s0, s12
.Lgk207_73:
	vadd.f32 s4, s4, s0
.Lgk207_74:
	vmov.f32 s8, s4
.Lgk207_75:
	ldr r3, =0x3d2a7a28
.Lgk207_76:
.Lgk207_77:
	vmov s4, r3
.Lgk207_78:
	ldr r3, =0xbab2bc31
.Lgk207_79:
.Lgk207_80:
	vmov s0, r3
.Lgk207_81:
	ldr r3, =0x37a933eb
.Lgk207_82:
.Lgk207_83:
	vmov s16, r3
.Lgk207_84:
	vldr s12, [sp, #56]
	vmov.f32 s28, s12
.Lgk207_85:
	vldr s12, [sp, #56]
	vmul.f32 s28, s28, s12
.Lgk207_86:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk207_87:
	vldr s12, [sp, #48]
	vmov.f32 s28, s12
.Lgk207_88:
.Lgk207_89:
	vldr s12, [sp, #64]
	vmul.f32 s20, s20, s12
.Lgk207_90:
	vadd.f32 s28, s28, s20
.Lgk207_91:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk207_92:
	vldr s12, [sp, #48]
	vmov.f32 s20, s12
.Lgk207_93:
.Lgk207_94:
	vmul.f32 s24, s24, s4
.Lgk207_95:
	vadd.f32 s20, s20, s24
.Lgk207_96:
	vmov.f32 s12, s20
	vstr s12, [sp, #48]
.Lgk207_97:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk207_98:
	vldr s12, [sp, #0]
	vmov.f32 s20, s12
.Lgk207_99:
	vmul.f32 s20, s20, s0
.Lgk207_100:
	vadd.f32 s4, s4, s20
.Lgk207_101:
	vmov.f32 s12, s4
	vstr s12, [sp, #48]
.Lgk207_102:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk207_103:
	vldr s12, [sp, #32]
	vmov.f32 s0, s12
.Lgk207_104:
	vmul.f32 s0, s0, s16
.Lgk207_105:
	vadd.f32 s4, s4, s0
.Lgk207_106:
	vmov.f32 s12, s4
.Lgk207_107:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s8, [r12]
.Lgk207_108:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk207_109:
	ldr r0, =0x0
.Lgk207_110:
.Lgk207_111:
.Lgk207_112:
	add sp, sp, #88
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_sincos_rad_bang, .-gkfn_sincos_rad_bang
	.ltorg

	.global gkfn_sincos_bang
	.type gkfn_sincos_bang, %function
gkfn_sincos_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #88
.Lgk208_0:
.Lgk208_1:
	str r0, [sp, #8]
.Lgk208_2:
.Lgk208_3:
	ldr r3, =0x38c90fda
.Lgk208_4:
.Lgk208_5:
	vmov s16, r3
.Lgk208_6:
.Lgk208_7:
	vmov s12, r1
.Lgk208_8:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk208_9:
.Lgk208_10:
	lsl r3, r3, #16
.Lgk208_11:
.Lgk208_12:
	asr r3, r3, #16
.Lgk208_13:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk208_14:
	vmul.f32 s16, s16, s12
.Lgk208_15:
.Lgk208_16:
	ldr r3, =0x0
.Lgk208_17:
.Lgk208_18:
	vmov s12, r3
.Lgk208_19:
	ldr r3, =0x3f7fffde
.Lgk208_20:
.Lgk208_21:
	vmov s12, r3
.Lgk208_22:
	ldr r3, =0xbe2aa8f5
.Lgk208_23:
.Lgk208_24:
	vmov s8, r3
	vstr s8, [sp, #16]
.Lgk208_25:
	vmov.f32 s20, s16
.Lgk208_26:
	vmul.f32 s20, s20, s16
.Lgk208_27:
.Lgk208_28:
	ldr r3, =0x3c086bf6
.Lgk208_29:
.Lgk208_30:
	vmov s8, r3
	vstr s8, [sp, #80]
.Lgk208_31:
	ldr r3, =0xb94d2072
.Lgk208_32:
.Lgk208_33:
	vmov s0, r3
.Lgk208_34:
	vmov.f32 s8, s16
.Lgk208_35:
	vmul.f32 s8, s8, s12
.Lgk208_36:
	vmov.f32 s12, s8
	vstr s12, [sp, #48]
.Lgk208_37:
	vmov.f32 s12, s20
.Lgk208_38:
	vmul.f32 s12, s12, s16
.Lgk208_39:
	vmov.f32 s16, s12
.Lgk208_40:
	vmov.f32 s24, s20
.Lgk208_41:
	vmul.f32 s24, s24, s20
.Lgk208_42:
.Lgk208_43:
	ldr r3, =0x361aa27f
.Lgk208_44:
.Lgk208_45:
	vmov s12, r3
.Lgk208_46:
	ldr r3, =0x3f800000
.Lgk208_47:
.Lgk208_48:
	vmov s8, r3
	vstr s8, [sp, #56]
.Lgk208_49:
	ldr r3, =0xbeff0000
.Lgk208_50:
.Lgk208_51:
	vmov s8, r3
	vstr s8, [sp, #64]
.Lgk208_52:
	vmov.f32 s28, s16
.Lgk208_53:
	vmul.f32 s28, s28, s20
.Lgk208_54:
.Lgk208_55:
	vmov.f32 s8, s16
	vstr s8, [sp, #72]
.Lgk208_56:
	vldr s8, [sp, #72]
	vmul.f32 s8, s8, s16
	vstr s8, [sp, #72]
.Lgk208_57:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
	vstr s8, [sp, #0]
.Lgk208_58:
	vmov.f32 s4, s24
.Lgk208_59:
	vmul.f32 s4, s4, s16
.Lgk208_60:
	vmov.f32 s8, s4
	vstr s8, [sp, #24]
.Lgk208_61:
	vmov.f32 s4, s24
.Lgk208_62:
	vmul.f32 s4, s4, s24
.Lgk208_63:
	vmov.f32 s8, s4
	vstr s8, [sp, #32]
.Lgk208_64:
	vmov.f32 s4, s28
.Lgk208_65:
	vmul.f32 s4, s4, s24
.Lgk208_66:
	vmov.f32 s8, s4
	vstr s8, [sp, #40]
.Lgk208_67:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk208_68:
.Lgk208_69:
	vldr s8, [sp, #16]
	vmul.f32 s16, s16, s8
.Lgk208_70:
	vadd.f32 s4, s4, s16
.Lgk208_71:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk208_72:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk208_73:
.Lgk208_74:
	vldr s8, [sp, #80]
	vmul.f32 s28, s28, s8
.Lgk208_75:
	vadd.f32 s4, s4, s28
.Lgk208_76:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk208_77:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk208_78:
	vldr s8, [sp, #24]
	vmov.f32 s16, s8
.Lgk208_79:
	vmul.f32 s16, s16, s0
.Lgk208_80:
	vadd.f32 s4, s4, s16
.Lgk208_81:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk208_82:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk208_83:
	vldr s8, [sp, #40]
	vmov.f32 s0, s8
.Lgk208_84:
	vmul.f32 s0, s0, s12
.Lgk208_85:
	vadd.f32 s4, s4, s0
.Lgk208_86:
	vmov.f32 s8, s4
.Lgk208_87:
	ldr r3, =0x3d2a7a28
.Lgk208_88:
.Lgk208_89:
	vmov s4, r3
.Lgk208_90:
	ldr r3, =0xbab2bc31
.Lgk208_91:
.Lgk208_92:
	vmov s0, r3
.Lgk208_93:
	ldr r3, =0x37a933eb
.Lgk208_94:
.Lgk208_95:
	vmov s16, r3
.Lgk208_96:
	vldr s12, [sp, #56]
	vmov.f32 s28, s12
.Lgk208_97:
	vldr s12, [sp, #56]
	vmul.f32 s28, s28, s12
.Lgk208_98:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk208_99:
	vldr s12, [sp, #48]
	vmov.f32 s28, s12
.Lgk208_100:
.Lgk208_101:
	vldr s12, [sp, #64]
	vmul.f32 s20, s20, s12
.Lgk208_102:
	vadd.f32 s28, s28, s20
.Lgk208_103:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk208_104:
	vldr s12, [sp, #48]
	vmov.f32 s20, s12
.Lgk208_105:
.Lgk208_106:
	vmul.f32 s24, s24, s4
.Lgk208_107:
	vadd.f32 s20, s20, s24
.Lgk208_108:
	vmov.f32 s12, s20
	vstr s12, [sp, #48]
.Lgk208_109:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk208_110:
	vldr s12, [sp, #0]
	vmov.f32 s20, s12
.Lgk208_111:
	vmul.f32 s20, s20, s0
.Lgk208_112:
	vadd.f32 s4, s4, s20
.Lgk208_113:
	vmov.f32 s12, s4
	vstr s12, [sp, #48]
.Lgk208_114:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk208_115:
	vldr s12, [sp, #32]
	vmov.f32 s0, s12
.Lgk208_116:
	vmul.f32 s0, s0, s16
.Lgk208_117:
	vadd.f32 s4, s4, s0
.Lgk208_118:
	vmov.f32 s12, s4
.Lgk208_119:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s8, [r12]
.Lgk208_120:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk208_121:
	ldr r0, =0x0
.Lgk208_122:
.Lgk208_123:
.Lgk208_124:
	add sp, sp, #88
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_sincos_bang, .-gkfn_sincos_bang
	.ltorg

	.global gkfn_vector_sincos_bang
	.type gkfn_vector_sincos_bang, %function
gkfn_vector_sincos_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #16
.Lgk209_0:
.Lgk209_1:
	mov r4, r0
.Lgk209_2:
	mov r5, r1
.Lgk209_3:
.Lgk209_4:
	mov r6, sp
	sub r6, r6, r10
.Lgk209_5:
.Lgk209_6:
	ldr r12, =__gk_symoff_vector_rad_lt_vector_deg_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk209_7:
	mov r0, r6
.Lgk209_8:
	mov r1, r2
.Lgk209_9:
.Lgk209_10:
	add r12, r10, r3
	blx r12
.Lgk209_11:
.Lgk209_12:
	ldr r12, =__gk_symoff_vector_sincos_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk209_13:
	mov r0, r4
.Lgk209_14:
	mov r1, r5
.Lgk209_15:
	mov r2, r6
.Lgk209_16:
.Lgk209_17:
	add r12, r10, r3
	blx r12
.Lgk209_18:
.Lgk209_19:
.Lgk209_20:
.Lgk209_21:
.Lgk209_22:
	add sp, sp, #16
	pop {r4, r5, r6, r7, pc}
	.size gkfn_vector_sincos_bang, .-gkfn_vector_sincos_bang
	.ltorg

	.global gkfn_tan_rad
	.type gkfn_tan_rad, %function
gkfn_tan_rad:
	push {r4, lr}
	vpush {d8, d9}
.Lgk210_0:
.Lgk210_1:
	mov r4, r0
.Lgk210_2:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk210_3:
	mov r0, r4
.Lgk210_4:
.Lgk210_5:
	add r12, r10, r3
	blx r12
.Lgk210_6:
.Lgk210_7:
	vmov s16, r0
.Lgk210_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk210_9:
	mov r0, r4
.Lgk210_10:
.Lgk210_11:
	add r12, r10, r3
	blx r12
.Lgk210_12:
.Lgk210_13:
	vmov s12, r0
.Lgk210_14:
	ldr r12, =gk_static_260
	vldr s8, [r12]
.Lgk210_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk210_19
.Lgk210_16:
.Lgk210_17:
	vdiv.f32 s16, s16, s12
.Lgk210_18:
	b .Lgk210_28
.Lgk210_19:
	ldr r3, =0x7f7fffff
.Lgk210_20:
	ldr r2, =0x80000000
.Lgk210_21:
	vmov r1, s16
.Lgk210_22:
	and r1, r1, r2
.Lgk210_23:
	eor r3, r3, r1
.Lgk210_24:
	vmov r1, s12
.Lgk210_25:
	and r1, r1, r2
.Lgk210_26:
	eor r3, r3, r1
.Lgk210_27:
	vmov s16, r3
.Lgk210_28:
	vmov r0, s16
.Lgk210_29:
.Lgk210_30:
.Lgk210_31:
	vpop {d8, d9}
	pop {r4, pc}
	.size gkfn_tan_rad, .-gkfn_tan_rad
	.ltorg

	.global gkfn_cos
	.type gkfn_cos, %function
gkfn_cos:
	push {lr}
.Lgk211_0:
.Lgk211_1:
.Lgk211_2:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk211_3:
	ldr r12, =gk_static_261
	vldr s12, [r12]
.Lgk211_4:
.Lgk211_5:
	vmov s8, r0
.Lgk211_6:
	vadd.f32 s12, s12, s8
.Lgk211_7:
	vmov r0, s12
.Lgk211_8:
.Lgk211_9:
	add r12, r10, r3
	blx r12
.Lgk211_10:
.Lgk211_11:
.Lgk211_12:
.Lgk211_13:
	pop {pc}
	.size gkfn_cos, .-gkfn_cos
	.ltorg

	.global gkfn_tan
	.type gkfn_tan, %function
gkfn_tan:
	push {r4, lr}
	vpush {d8, d9}
.Lgk212_0:
.Lgk212_1:
	mov r4, r0
.Lgk212_2:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk212_3:
	mov r0, r4
.Lgk212_4:
.Lgk212_5:
	add r12, r10, r3
	blx r12
.Lgk212_6:
.Lgk212_7:
	vmov s16, r0
.Lgk212_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk212_9:
	mov r0, r4
.Lgk212_10:
.Lgk212_11:
	add r12, r10, r3
	blx r12
.Lgk212_12:
.Lgk212_13:
	vmov s12, r0
.Lgk212_14:
	ldr r12, =gk_static_262
	vldr s8, [r12]
.Lgk212_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk212_19
.Lgk212_16:
.Lgk212_17:
	vdiv.f32 s16, s16, s12
.Lgk212_18:
	b .Lgk212_28
.Lgk212_19:
	ldr r3, =0x7f7fffff
.Lgk212_20:
	ldr r2, =0x80000000
.Lgk212_21:
	vmov r1, s16
.Lgk212_22:
	and r1, r1, r2
.Lgk212_23:
	eor r3, r3, r1
.Lgk212_24:
	vmov r1, s12
.Lgk212_25:
	and r1, r1, r2
.Lgk212_26:
	eor r3, r3, r1
.Lgk212_27:
	vmov s16, r3
.Lgk212_28:
	vmov r0, s16
.Lgk212_29:
.Lgk212_30:
.Lgk212_31:
	vpop {d8, d9}
	pop {r4, pc}
	.size gkfn_tan, .-gkfn_tan
	.ltorg

	.global gkfn_atan0
	.type gkfn_atan0, %function
gkfn_atan0:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #112
.Lgk213_0:
.Lgk213_1:
.Lgk213_2:
.Lgk213_3:
	vmov s12, r1
.Lgk213_4:
	vmov s8, r0
.Lgk213_5:
	vmov.f32 s4, s8
.Lgk213_6:
	vsub.f32 s4, s4, s12
.Lgk213_7:
	vstr s4, [sp, #72]
.Lgk213_8:
.Lgk213_9:
	vadd.f32 s8, s8, s12
.Lgk213_10:
	vmov.f32 s12, s8
.Lgk213_11:
	ldr r12, =gk_static_263
	vldr s8, [r12]
.Lgk213_12:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk213_16
.Lgk213_13:
	vldr s4, [sp, #72]
.Lgk213_14:
	vdiv.f32 s4, s4, s12
.Lgk213_15:
	b .Lgk213_25
.Lgk213_16:
	ldr r3, =0x7f7fffff
.Lgk213_17:
	ldr r2, =0x80000000
.Lgk213_18:
	vldr s8, [sp, #72]
	vmov r1, s8
.Lgk213_19:
	and r1, r1, r2
.Lgk213_20:
	eor r3, r3, r1
.Lgk213_21:
	vmov r1, s12
.Lgk213_22:
	and r1, r1, r2
.Lgk213_23:
	eor r3, r3, r1
.Lgk213_24:
	vmov s4, r3
.Lgk213_25:
	vstr s4, [sp, #72]
.Lgk213_26:
	ldr r3, =0x46000000
.Lgk213_27:
.Lgk213_28:
	vmov s12, r3
	vstr s12, [sp, #0]
.Lgk213_29:
	ldr r3, =0x4622f97c
.Lgk213_30:
.Lgk213_31:
	vmov s0, r3
.Lgk213_32:
	ldr r3, =0xc55946e1
.Lgk213_33:
.Lgk213_34:
	vmov s12, r3
	vstr s12, [sp, #8]
.Lgk213_35:
	ldr r3, =0x450207fd
.Lgk213_36:
.Lgk213_37:
	vmov s12, r3
	vstr s12, [sp, #16]
.Lgk213_38:
	ldr r3, =0xc4b556ce
.Lgk213_39:
.Lgk213_40:
	vmov s12, r3
	vstr s12, [sp, #24]
.Lgk213_41:
	ldr r3, =0x447b6ca4
.Lgk213_42:
.Lgk213_43:
	vmov s12, r3
	vstr s12, [sp, #32]
.Lgk213_44:
	vldr s8, [sp, #72]
	vmov.f32 s12, s8
.Lgk213_45:
	vldr s8, [sp, #72]
	vmul.f32 s12, s12, s8
.Lgk213_46:
.Lgk213_47:
	ldr r3, =0xc411ca52
.Lgk213_48:
.Lgk213_49:
	vmov s8, r3
	vstr s8, [sp, #40]
.Lgk213_50:
	ldr r3, =0x43640558
.Lgk213_51:
.Lgk213_52:
	vmov s8, r3
	vstr s8, [sp, #48]
.Lgk213_53:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
.Lgk213_54:
	vmul.f32 s8, s8, s12
.Lgk213_55:
	vstr s8, [sp, #88]
.Lgk213_56:
	vldr s4, [sp, #72]
.Lgk213_57:
	vmul.f32 s4, s4, s0
.Lgk213_58:
	vstr s4, [sp, #72]
.Lgk213_59:
	vmov.f32 s0, s12
.Lgk213_60:
	vmul.f32 s0, s0, s12
.Lgk213_61:
.Lgk213_62:
	ldr r3, =0xc2292434
.Lgk213_63:
.Lgk213_64:
	vmov s16, r3
	vstr s16, [sp, #56]
.Lgk213_65:
	vldr s8, [sp, #88]
	vmov.f32 s16, s8
.Lgk213_66:
	vmul.f32 s16, s16, s12
.Lgk213_67:
	vstr s16, [sp, #104]
.Lgk213_68:
	vmov.f32 s16, s0
.Lgk213_69:
	vldr s8, [sp, #88]
	vmul.f32 s16, s16, s8
.Lgk213_70:
.Lgk213_71:
	vldr s12, [sp, #104]
	vmov.f32 s20, s12
.Lgk213_72:
	vmul.f32 s20, s20, s0
.Lgk213_73:
.Lgk213_74:
	vmov.f32 s24, s16
.Lgk213_75:
	vmul.f32 s24, s24, s0
.Lgk213_76:
.Lgk213_77:
	vmov.f32 s28, s20
.Lgk213_78:
	vmul.f32 s28, s28, s0
.Lgk213_79:
.Lgk213_80:
	vmov.f32 s4, s24
	vstr s4, [sp, #64]
.Lgk213_81:
	vldr s4, [sp, #64]
	vmul.f32 s4, s4, s0
	vstr s4, [sp, #64]
.Lgk213_82:
	vldr s0, [sp, #64]
.Lgk213_83:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
	vstr s8, [sp, #80]
.Lgk213_84:
	vldr s4, [sp, #0]
	vldr s8, [sp, #80]
	vadd.f32 s8, s8, s4
	vstr s8, [sp, #80]
.Lgk213_85:
	vldr s4, [sp, #80]
.Lgk213_86:
.Lgk213_87:
	vldr s8, [sp, #88]
	vmov.f32 s12, s8
	vstr s12, [sp, #96]
.Lgk213_88:
	vldr s8, [sp, #8]
	vldr s12, [sp, #96]
	vmul.f32 s12, s12, s8
	vstr s12, [sp, #96]
.Lgk213_89:
	vldr s12, [sp, #96]
	vadd.f32 s4, s4, s12
.Lgk213_90:
.Lgk213_91:
.Lgk213_92:
	vldr s12, [sp, #104]
	vmov.f32 s8, s12
.Lgk213_93:
	vldr s12, [sp, #16]
	vmul.f32 s8, s8, s12
.Lgk213_94:
	vadd.f32 s4, s4, s8
.Lgk213_95:
.Lgk213_96:
.Lgk213_97:
.Lgk213_98:
	vldr s12, [sp, #24]
	vmul.f32 s16, s16, s12
.Lgk213_99:
	vadd.f32 s4, s4, s16
.Lgk213_100:
.Lgk213_101:
.Lgk213_102:
.Lgk213_103:
	vldr s12, [sp, #32]
	vmul.f32 s20, s20, s12
.Lgk213_104:
	vadd.f32 s4, s4, s20
.Lgk213_105:
.Lgk213_106:
.Lgk213_107:
.Lgk213_108:
	vldr s12, [sp, #40]
	vmul.f32 s24, s24, s12
.Lgk213_109:
	vadd.f32 s4, s4, s24
.Lgk213_110:
.Lgk213_111:
.Lgk213_112:
.Lgk213_113:
	vldr s12, [sp, #48]
	vmul.f32 s28, s28, s12
.Lgk213_114:
	vadd.f32 s4, s4, s28
.Lgk213_115:
.Lgk213_116:
.Lgk213_117:
.Lgk213_118:
	vldr s12, [sp, #56]
	vmul.f32 s0, s0, s12
.Lgk213_119:
	vadd.f32 s4, s4, s0
.Lgk213_120:
	vmov r0, s4
.Lgk213_121:
.Lgk213_122:
.Lgk213_123:
	add sp, sp, #112
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_atan0, .-gkfn_atan0
	.ltorg

	.global gkfn_atan_series_rad
	.type gkfn_atan_series_rad, %function
gkfn_atan_series_rad:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #112
.Lgk214_0:
.Lgk214_1:
.Lgk214_2:
	vmov s12, r0
.Lgk214_3:
.Lgk214_4:
	vmov s8, r0
.Lgk214_5:
	vmul.f32 s12, s12, s8
.Lgk214_6:
.Lgk214_7:
	ldr r3, =0x3f7ffff5
.Lgk214_8:
.Lgk214_9:
	vmov s8, r3
	vstr s8, [sp, #0]
.Lgk214_10:
	ldr r3, =0xbeaaa61c
.Lgk214_11:
.Lgk214_12:
	vmov s8, r3
	vstr s8, [sp, #8]
.Lgk214_13:
	vmov s8, r0
.Lgk214_14:
.Lgk214_15:
	vmul.f32 s8, s8, s12
.Lgk214_16:
	vstr s8, [sp, #88]
.Lgk214_17:
	vmov.f32 s4, s12
.Lgk214_18:
	vmul.f32 s4, s4, s12
.Lgk214_19:
.Lgk214_20:
	ldr r3, =0x3e4c40a6
.Lgk214_21:
.Lgk214_22:
	vmov s0, r3
	vstr s0, [sp, #16]
.Lgk214_23:
	vldr s8, [sp, #88]
	vmov.f32 s0, s8
.Lgk214_24:
	vmul.f32 s0, s0, s12
.Lgk214_25:
	vstr s0, [sp, #104]
.Lgk214_26:
	vmov.f32 s16, s4
.Lgk214_27:
	vldr s12, [sp, #88]
	vmul.f32 s16, s16, s12
.Lgk214_28:
.Lgk214_29:
	ldr r3, =0xbe0e6c63
.Lgk214_30:
.Lgk214_31:
	vmov s12, r3
	vstr s12, [sp, #24]
.Lgk214_32:
	vldr s12, [sp, #104]
	vmov.f32 s20, s12
.Lgk214_33:
	vmul.f32 s20, s20, s4
.Lgk214_34:
.Lgk214_35:
	vmov.f32 s24, s16
.Lgk214_36:
	vmul.f32 s24, s24, s4
.Lgk214_37:
.Lgk214_38:
	ldr r3, =0x3dc577df
.Lgk214_39:
.Lgk214_40:
	vmov s12, r3
	vstr s12, [sp, #32]
.Lgk214_41:
	vmov.f32 s28, s20
.Lgk214_42:
	vmul.f32 s28, s28, s4
.Lgk214_43:
.Lgk214_44:
	vmov.f32 s12, s24
.Lgk214_45:
	vmul.f32 s12, s12, s4
.Lgk214_46:
	vmov.f32 s4, s12
.Lgk214_47:
	ldr r3, =0xbd6501c4
.Lgk214_48:
.Lgk214_49:
	vmov s12, r3
	vstr s12, [sp, #40]
.Lgk214_50:
	ldr r3, =0x3f490fdb
.Lgk214_51:
.Lgk214_52:
	vmov s12, r3
	vstr s12, [sp, #72]
.Lgk214_53:
	vmov s8, r0
.Lgk214_54:
	vmov.f32 s12, s8
	vstr s12, [sp, #80]
.Lgk214_55:
	vldr s12, [sp, #0]
	vldr s8, [sp, #80]
	vmul.f32 s8, s8, s12
	vstr s8, [sp, #80]
.Lgk214_56:
	vldr s8, [sp, #80]
	vmov.f32 s12, s8
	vstr s12, [sp, #56]
.Lgk214_57:
	ldr r3, =0x3cb31652
.Lgk214_58:
.Lgk214_59:
	vmov s12, r3
	vstr s12, [sp, #48]
.Lgk214_60:
	ldr r3, =0xbb84d7e7
.Lgk214_61:
.Lgk214_62:
	vmov s12, r3
	vstr s12, [sp, #64]
.Lgk214_63:
	vldr s12, [sp, #56]
	vmov.f32 s8, s12
.Lgk214_64:
	vldr s12, [sp, #72]
	vadd.f32 s8, s8, s12
.Lgk214_65:
	vmov.f32 s12, s8
.Lgk214_66:
	vmov.f32 s8, s12
.Lgk214_67:
	vldr s12, [sp, #88]
	vmov.f32 s0, s12
	vstr s0, [sp, #96]
.Lgk214_68:
	vldr s12, [sp, #8]
	vldr s0, [sp, #96]
	vmul.f32 s0, s0, s12
	vstr s0, [sp, #96]
.Lgk214_69:
	vldr s12, [sp, #96]
	vadd.f32 s8, s8, s12
.Lgk214_70:
	vmov.f32 s12, s8
.Lgk214_71:
	vmov.f32 s8, s12
.Lgk214_72:
	vldr s12, [sp, #104]
	vmov.f32 s0, s12
.Lgk214_73:
	vldr s12, [sp, #16]
	vmul.f32 s0, s0, s12
.Lgk214_74:
	vadd.f32 s8, s8, s0
.Lgk214_75:
	vmov.f32 s12, s8
.Lgk214_76:
	vmov.f32 s8, s12
.Lgk214_77:
.Lgk214_78:
	vldr s12, [sp, #24]
	vmul.f32 s16, s16, s12
.Lgk214_79:
	vadd.f32 s8, s8, s16
.Lgk214_80:
	vmov.f32 s12, s8
.Lgk214_81:
	vmov.f32 s8, s12
.Lgk214_82:
.Lgk214_83:
	vldr s12, [sp, #32]
	vmul.f32 s20, s20, s12
.Lgk214_84:
	vadd.f32 s8, s8, s20
.Lgk214_85:
	vmov.f32 s12, s8
.Lgk214_86:
	vmov.f32 s8, s12
.Lgk214_87:
.Lgk214_88:
	vldr s12, [sp, #40]
	vmul.f32 s24, s24, s12
.Lgk214_89:
	vadd.f32 s8, s8, s24
.Lgk214_90:
	vmov.f32 s12, s8
.Lgk214_91:
	vmov.f32 s8, s12
.Lgk214_92:
.Lgk214_93:
	vldr s12, [sp, #48]
	vmul.f32 s28, s28, s12
.Lgk214_94:
	vadd.f32 s8, s8, s28
.Lgk214_95:
	vmov.f32 s12, s8
.Lgk214_96:
	vmov.f32 s8, s12
.Lgk214_97:
.Lgk214_98:
	vldr s12, [sp, #64]
	vmul.f32 s4, s4, s12
.Lgk214_99:
	vadd.f32 s8, s8, s4
.Lgk214_100:
	vmov.f32 s12, s8
.Lgk214_101:
	vmov r0, s12
.Lgk214_102:
.Lgk214_103:
.Lgk214_104:
	add sp, sp, #112
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_atan_series_rad, .-gkfn_atan_series_rad
	.ltorg

	.global gkfn_atan_rad
	.type gkfn_atan_rad, %function
gkfn_atan_rad:
	push {lr}
.Lgk215_0:
.Lgk215_1:
.Lgk215_2:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk215_3:
	ldr r12, =gk_static_264
	vldr s12, [r12]
.Lgk215_4:
.Lgk215_5:
	vmov s8, r0
.Lgk215_6:
	vadd.f32 s12, s12, s8
.Lgk215_7:
	ldr r12, =gk_static_265
	vldr s8, [r12]
.Lgk215_8:
.Lgk215_9:
	vmov s4, r0
.Lgk215_10:
	vadd.f32 s8, s8, s4
.Lgk215_11:
	ldr r12, =gk_static_266
	vldr s4, [r12]
.Lgk215_12:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk215_16
.Lgk215_13:
.Lgk215_14:
	vdiv.f32 s12, s12, s8
.Lgk215_15:
	b .Lgk215_25
.Lgk215_16:
	ldr r2, =0x7f7fffff
.Lgk215_17:
	ldr r1, =0x80000000
.Lgk215_18:
	vmov r0, s12
.Lgk215_19:
	and r0, r0, r1
.Lgk215_20:
	eor r2, r2, r0
.Lgk215_21:
	vmov r0, s8
.Lgk215_22:
	and r0, r0, r1
.Lgk215_23:
	eor r2, r2, r0
.Lgk215_24:
	vmov s12, r2
.Lgk215_25:
	vmov r0, s12
.Lgk215_26:
.Lgk215_27:
	add r12, r10, r3
	blx r12
.Lgk215_28:
.Lgk215_29:
.Lgk215_30:
.Lgk215_31:
	pop {pc}
	.size gkfn_atan_rad, .-gkfn_atan_rad
	.ltorg

	.global gkfn_sign
	.type gkfn_sign, %function
gkfn_sign:
	push {lr}
.Lgk216_0:
.Lgk216_1:
.Lgk216_2:
	ldr r12, =gk_static_267
	vldr s12, [r12]
.Lgk216_3:
	vmov s8, r0
.Lgk216_4:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk216_8
.Lgk216_5:
	ldr r12, =gk_static_268
	vldr s12, [r12]
.Lgk216_6:
	vmov r0, s12
.Lgk216_7:
	b .Lgk216_16
.Lgk216_8:
	vmov s12, r0
.Lgk216_9:
	ldr r12, =gk_static_269
	vldr s8, [r12]
.Lgk216_10:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk216_14
.Lgk216_11:
	ldr r12, =gk_static_270
	vldr s12, [r12]
.Lgk216_12:
	vmov r0, s12
.Lgk216_13:
	b .Lgk216_16
.Lgk216_14:
	ldr r12, =gk_static_271
	vldr s12, [r12]
.Lgk216_15:
	vmov r0, s12
.Lgk216_16:
.Lgk216_17:
.Lgk216_18:
	pop {pc}
	.size gkfn_sign, .-gkfn_sign
	.ltorg

	.global gkfn_atan2_rad
	.type gkfn_atan2_rad, %function
gkfn_atan2_rad:
	push {lr}
	vpush {d8, d9}
.Lgk217_0:
.Lgk217_1:
.Lgk217_2:
.Lgk217_3:
	vmov s12, r1
.Lgk217_4:
	ldr r12, =gk_static_272
	vldr s8, [r12]
.Lgk217_5:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk217_17
.Lgk217_6:
	ldr r12, =gk_static_273
	vldr s16, [r12]
.Lgk217_7:
.Lgk217_8:
	ldr r12, =__gk_symoff_sign
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_9:
.Lgk217_10:
.Lgk217_11:
	add r12, r10, r3
	blx r12
.Lgk217_12:
.Lgk217_13:
	vmov s12, r0
.Lgk217_14:
	vmul.f32 s16, s16, s12
.Lgk217_15:
	vmov r0, s16
.Lgk217_16:
	b .Lgk217_240
.Lgk217_17:
	vmov s12, r0
.Lgk217_18:
	ldr r12, =gk_static_274
	vldr s8, [r12]
.Lgk217_19:
	mov r3, r11
.Lgk217_20:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk217_23
.Lgk217_21:
	add r3, r11, #8
.Lgk217_22:
.Lgk217_23:
.Lgk217_24:
	mov r2, r11
.Lgk217_25:
	cmp r3, r2
	beq .Lgk217_33
.Lgk217_26:
	vmov s12, r1
.Lgk217_27:
	ldr r12, =gk_static_275
	vldr s8, [r12]
.Lgk217_28:
	mov r3, r11
.Lgk217_29:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk217_32
.Lgk217_30:
	add r3, r11, #8
.Lgk217_31:
.Lgk217_32:
.Lgk217_33:
	mov r2, r11
.Lgk217_34:
	cmp r3, r2
	beq .Lgk217_86
.Lgk217_35:
	ldr r3, =0xc0490fda
.Lgk217_36:
.Lgk217_37:
	vmov s12, r0
.Lgk217_38:
	vmov s8, r1
.Lgk217_39:
	ldr r12, =gk_static_276
	vldr s4, [r12]
.Lgk217_40:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_44
.Lgk217_41:
.Lgk217_42:
	vdiv.f32 s12, s12, s8
.Lgk217_43:
	b .Lgk217_53
.Lgk217_44:
	ldr r2, =0x7f7fffff
.Lgk217_45:
	ldr r1, =0x80000000
.Lgk217_46:
	vmov r0, s12
.Lgk217_47:
	and r0, r0, r1
.Lgk217_48:
	eor r2, r2, r0
.Lgk217_49:
	vmov r0, s8
.Lgk217_50:
	and r0, r0, r1
.Lgk217_51:
	eor r2, r2, r0
.Lgk217_52:
	vmov s12, r2
.Lgk217_53:
	vmov s16, r3
.Lgk217_54:
.Lgk217_55:
.Lgk217_56:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_57:
	ldr r12, =gk_static_277
	vldr s8, [r12]
.Lgk217_58:
.Lgk217_59:
	vadd.f32 s8, s8, s12
.Lgk217_60:
	ldr r12, =gk_static_278
	vldr s4, [r12]
.Lgk217_61:
.Lgk217_62:
	vadd.f32 s4, s4, s12
.Lgk217_63:
	ldr r12, =gk_static_279
	vldr s12, [r12]
.Lgk217_64:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_68
.Lgk217_65:
.Lgk217_66:
	vdiv.f32 s8, s8, s4
.Lgk217_67:
	b .Lgk217_77
.Lgk217_68:
	ldr r2, =0x7f7fffff
.Lgk217_69:
	ldr r1, =0x80000000
.Lgk217_70:
	vmov r0, s8
.Lgk217_71:
	and r0, r0, r1
.Lgk217_72:
	eor r2, r2, r0
.Lgk217_73:
	vmov r0, s4
.Lgk217_74:
	and r0, r0, r1
.Lgk217_75:
	eor r2, r2, r0
.Lgk217_76:
	vmov s8, r2
.Lgk217_77:
	vmov r0, s8
.Lgk217_78:
.Lgk217_79:
	add r12, r10, r3
	blx r12
.Lgk217_80:
.Lgk217_81:
	vmov s12, r0
.Lgk217_82:
	vadd.f32 s16, s16, s12
.Lgk217_83:
.Lgk217_84:
	vmov r0, s16
.Lgk217_85:
	b .Lgk217_239
.Lgk217_86:
	vmov s12, r0
.Lgk217_87:
	ldr r12, =gk_static_280
	vldr s8, [r12]
.Lgk217_88:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk217_139
.Lgk217_89:
	vmov s12, r0
.Lgk217_90:
	vmov s8, r1
.Lgk217_91:
	ldr r12, =gk_static_281
	vldr s4, [r12]
.Lgk217_92:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_96
.Lgk217_93:
.Lgk217_94:
	vdiv.f32 s12, s12, s8
.Lgk217_95:
	b .Lgk217_105
.Lgk217_96:
	ldr r3, =0x7f7fffff
.Lgk217_97:
	ldr r2, =0x80000000
.Lgk217_98:
	vmov r1, s12
.Lgk217_99:
	and r1, r1, r2
.Lgk217_100:
	eor r3, r3, r1
.Lgk217_101:
	vmov r1, s8
.Lgk217_102:
	and r1, r1, r2
.Lgk217_103:
	eor r3, r3, r1
.Lgk217_104:
	vmov s12, r3
.Lgk217_105:
	ldr r12, =gk_static_282
	vldr s8, [r12]
.Lgk217_106:
	vsub.f32 s8, s8, s12
.Lgk217_107:
.Lgk217_108:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_109:
	ldr r12, =gk_static_283
	vldr s12, [r12]
.Lgk217_110:
.Lgk217_111:
	vadd.f32 s12, s12, s8
.Lgk217_112:
	ldr r12, =gk_static_284
	vldr s4, [r12]
.Lgk217_113:
.Lgk217_114:
	vadd.f32 s4, s4, s8
.Lgk217_115:
	ldr r12, =gk_static_285
	vldr s8, [r12]
.Lgk217_116:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_120
.Lgk217_117:
.Lgk217_118:
	vdiv.f32 s12, s12, s4
.Lgk217_119:
	b .Lgk217_129
.Lgk217_120:
	ldr r2, =0x7f7fffff
.Lgk217_121:
	ldr r1, =0x80000000
.Lgk217_122:
	vmov r0, s12
.Lgk217_123:
	and r0, r0, r1
.Lgk217_124:
	eor r2, r2, r0
.Lgk217_125:
	vmov r0, s4
.Lgk217_126:
	and r0, r0, r1
.Lgk217_127:
	eor r2, r2, r0
.Lgk217_128:
	vmov s12, r2
.Lgk217_129:
	vmov r0, s12
.Lgk217_130:
.Lgk217_131:
	add r12, r10, r3
	blx r12
.Lgk217_132:
.Lgk217_133:
	ldr r12, =gk_static_286
	vldr s12, [r12]
.Lgk217_134:
	vmov s8, r0
.Lgk217_135:
	vsub.f32 s12, s12, s8
.Lgk217_136:
.Lgk217_137:
	vmov r0, s12
.Lgk217_138:
	b .Lgk217_239
.Lgk217_139:
	vmov s12, r1
.Lgk217_140:
	ldr r12, =gk_static_287
	vldr s8, [r12]
.Lgk217_141:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk217_195
.Lgk217_142:
	ldr r3, =0x40490fda
.Lgk217_143:
.Lgk217_144:
	vmov s12, r0
.Lgk217_145:
	vmov s8, r1
.Lgk217_146:
	ldr r12, =gk_static_288
	vldr s4, [r12]
.Lgk217_147:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_151
.Lgk217_148:
.Lgk217_149:
	vdiv.f32 s12, s12, s8
.Lgk217_150:
	b .Lgk217_160
.Lgk217_151:
	ldr r2, =0x7f7fffff
.Lgk217_152:
	ldr r1, =0x80000000
.Lgk217_153:
	vmov r0, s12
.Lgk217_154:
	and r0, r0, r1
.Lgk217_155:
	eor r2, r2, r0
.Lgk217_156:
	vmov r0, s8
.Lgk217_157:
	and r0, r0, r1
.Lgk217_158:
	eor r2, r2, r0
.Lgk217_159:
	vmov s12, r2
.Lgk217_160:
	ldr r12, =gk_static_289
	vldr s8, [r12]
.Lgk217_161:
	vsub.f32 s8, s8, s12
.Lgk217_162:
	vmov s16, r3
.Lgk217_163:
.Lgk217_164:
.Lgk217_165:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_166:
	ldr r12, =gk_static_290
	vldr s12, [r12]
.Lgk217_167:
.Lgk217_168:
	vadd.f32 s12, s12, s8
.Lgk217_169:
	ldr r12, =gk_static_291
	vldr s4, [r12]
.Lgk217_170:
.Lgk217_171:
	vadd.f32 s4, s4, s8
.Lgk217_172:
	ldr r12, =gk_static_292
	vldr s8, [r12]
.Lgk217_173:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_177
.Lgk217_174:
.Lgk217_175:
	vdiv.f32 s12, s12, s4
.Lgk217_176:
	b .Lgk217_186
.Lgk217_177:
	ldr r2, =0x7f7fffff
.Lgk217_178:
	ldr r1, =0x80000000
.Lgk217_179:
	vmov r0, s12
.Lgk217_180:
	and r0, r0, r1
.Lgk217_181:
	eor r2, r2, r0
.Lgk217_182:
	vmov r0, s4
.Lgk217_183:
	and r0, r0, r1
.Lgk217_184:
	eor r2, r2, r0
.Lgk217_185:
	vmov s12, r2
.Lgk217_186:
	vmov r0, s12
.Lgk217_187:
.Lgk217_188:
	add r12, r10, r3
	blx r12
.Lgk217_189:
.Lgk217_190:
	vmov s12, r0
.Lgk217_191:
	vsub.f32 s16, s16, s12
.Lgk217_192:
.Lgk217_193:
	vmov r0, s16
.Lgk217_194:
	b .Lgk217_239
.Lgk217_195:
	vmov s12, r0
.Lgk217_196:
	vmov s8, r1
.Lgk217_197:
	ldr r12, =gk_static_293
	vldr s4, [r12]
.Lgk217_198:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_202
.Lgk217_199:
.Lgk217_200:
	vdiv.f32 s12, s12, s8
.Lgk217_201:
	b .Lgk217_211
.Lgk217_202:
	ldr r3, =0x7f7fffff
.Lgk217_203:
	ldr r2, =0x80000000
.Lgk217_204:
	vmov r1, s12
.Lgk217_205:
	and r1, r1, r2
.Lgk217_206:
	eor r3, r3, r1
.Lgk217_207:
	vmov r1, s8
.Lgk217_208:
	and r1, r1, r2
.Lgk217_209:
	eor r3, r3, r1
.Lgk217_210:
	vmov s12, r3
.Lgk217_211:
.Lgk217_212:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_213:
	ldr r12, =gk_static_294
	vldr s8, [r12]
.Lgk217_214:
.Lgk217_215:
	vadd.f32 s8, s8, s12
.Lgk217_216:
	ldr r12, =gk_static_295
	vldr s4, [r12]
.Lgk217_217:
.Lgk217_218:
	vadd.f32 s4, s4, s12
.Lgk217_219:
	ldr r12, =gk_static_296
	vldr s12, [r12]
.Lgk217_220:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk217_224
.Lgk217_221:
.Lgk217_222:
	vdiv.f32 s8, s8, s4
.Lgk217_223:
	b .Lgk217_233
.Lgk217_224:
	ldr r2, =0x7f7fffff
.Lgk217_225:
	ldr r1, =0x80000000
.Lgk217_226:
	vmov r0, s8
.Lgk217_227:
	and r0, r0, r1
.Lgk217_228:
	eor r2, r2, r0
.Lgk217_229:
	vmov r0, s4
.Lgk217_230:
	and r0, r0, r1
.Lgk217_231:
	eor r2, r2, r0
.Lgk217_232:
	vmov s8, r2
.Lgk217_233:
	vmov r0, s8
.Lgk217_234:
.Lgk217_235:
	add r12, r10, r3
	blx r12
.Lgk217_236:
.Lgk217_237:
.Lgk217_238:
.Lgk217_239:
.Lgk217_240:
.Lgk217_241:
.Lgk217_242:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_atan2_rad, .-gkfn_atan2_rad
	.ltorg

	.global gkfn_exp
	.type gkfn_exp, %function
gkfn_exp:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
.Lgk218_0:
.Lgk218_1:
	mov r5, r0
.Lgk218_2:
	vmov s12, r5
.Lgk218_3:
	ldr r3, =0x0
.Lgk218_4:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk218_5:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk218_10
.Lgk218_6:
	ldr r12, =gk_static_297
	vldr s8, [r12]
.Lgk218_7:
	vsub.f32 s8, s8, s12
.Lgk218_8:
	vmov r3, s8
.Lgk218_9:
	b .Lgk218_11
.Lgk218_10:
	vmov r3, s12
.Lgk218_11:
	vmov s12, r3
.Lgk218_12:
	ldr r3, =0x435c6bba
.Lgk218_13:
.Lgk218_14:
	vmov s8, r3
.Lgk218_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk218_28
.Lgk218_16:
	ldr r12, =gk_static_298
	vldr s12, [r12]
.Lgk218_17:
.Lgk218_18:
	vmov s8, r5
.Lgk218_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk218_24
.Lgk218_20:
	ldr r3, =0x7f7fffff
.Lgk218_21:
.Lgk218_22:
	vmov s12, r3
.Lgk218_23:
	b .Lgk218_27
.Lgk218_24:
	ldr r3, =0x0
.Lgk218_25:
.Lgk218_26:
	vmov s12, r3
.Lgk218_27:
	b .Lgk218_177
.Lgk218_28:
	ldr r3, =0x33000000
.Lgk218_29:
.Lgk218_30:
	vmov s8, r3
.Lgk218_31:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk218_41
.Lgk218_32:
	ldr r3, =0x3f800000
.Lgk218_33:
.Lgk218_34:
	vmov s12, r3
.Lgk218_35:
	vmov s8, r5
.Lgk218_36:
.Lgk218_37:
	vadd.f32 s12, s12, s8
.Lgk218_38:
.Lgk218_39:
.Lgk218_40:
	b .Lgk218_177
.Lgk218_41:
	ldr r3, =0x4238aa3b
.Lgk218_42:
.Lgk218_43:
	vmov s8, r3
.Lgk218_44:
	ldr r3, =0x3cb17200
.Lgk218_45:
.Lgk218_46:
	vmov s28, r3
.Lgk218_47:
	ldr r3, =0x333fbe8e
.Lgk218_48:
.Lgk218_49:
	vmov s24, r3
.Lgk218_50:
	ldr r3, =0x3f000044
.Lgk218_51:
.Lgk218_52:
	vmov s16, r3
.Lgk218_53:
	ldr r3, =0x3e2aaaec
.Lgk218_54:
.Lgk218_55:
	vmov s20, r3
.Lgk218_56:
	vmov s12, r5
.Lgk218_57:
.Lgk218_58:
	vmul.f32 s12, s12, s8
.Lgk218_59:
.Lgk218_60:
	vcvt.s32.f32 s12, s12
	vmov r6, s12
.Lgk218_61:
.Lgk218_62:
	ldr r3, =0x1f
.Lgk218_63:
	mov r4, r6
.Lgk218_64:
	and r4, r4, r3
.Lgk218_65:
.Lgk218_66:
	mov r7, r6
.Lgk218_67:
	sub r7, r7, r4
.Lgk218_68:
.Lgk218_69:
	ldr r8, =0x200
.Lgk218_70:
.Lgk218_71:
	mov r3, r6
.Lgk218_72:
	ldr r12, =__gk_symoff_abs
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk218_73:
	mov r0, r3
.Lgk218_74:
.Lgk218_75:
	add r12, r10, r2
	blx r12
.Lgk218_76:
.Lgk218_77:
	mov r3, r0
.Lgk218_78:
	cmp r8, r3
	bge .Lgk218_97
.Lgk218_79:
	vmov s8, r7
	vcvt.f32.s32 s8, s8
.Lgk218_80:
.Lgk218_81:
	vmov s4, r4
	vcvt.f32.s32 s4, s4
.Lgk218_82:
.Lgk218_83:
.Lgk218_84:
	vmul.f32 s8, s8, s28
.Lgk218_85:
.Lgk218_86:
.Lgk218_87:
	vmul.f32 s4, s4, s28
.Lgk218_88:
.Lgk218_89:
	vmov s12, r5
.Lgk218_90:
.Lgk218_91:
	vsub.f32 s12, s12, s8
.Lgk218_92:
	vmov.f32 s8, s12
.Lgk218_93:
.Lgk218_94:
	vsub.f32 s8, s8, s4
.Lgk218_95:
	vmov.f32 s12, s8
.Lgk218_96:
	b .Lgk218_106
.Lgk218_97:
	vmov s8, r6
	vcvt.f32.s32 s8, s8
.Lgk218_98:
.Lgk218_99:
.Lgk218_100:
	vmul.f32 s8, s8, s28
.Lgk218_101:
.Lgk218_102:
	vmov s12, r5
.Lgk218_103:
.Lgk218_104:
	vsub.f32 s12, s12, s8
.Lgk218_105:
.Lgk218_106:
	ldr r3, =0x0
.Lgk218_107:
	sub r3, r3, r6
.Lgk218_108:
.Lgk218_109:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk218_110:
.Lgk218_111:
.Lgk218_112:
	vmul.f32 s8, s8, s24
.Lgk218_113:
.Lgk218_114:
.Lgk218_115:
	asr r7, r7, #5
.Lgk218_116:
	mov r3, r7
.Lgk218_117:
	vmov.f32 s4, s12
.Lgk218_118:
	vadd.f32 s4, s4, s8
.Lgk218_119:
.Lgk218_120:
	vmov.f32 s0, s4
.Lgk218_121:
	vmul.f32 s0, s0, s20
.Lgk218_122:
.Lgk218_123:
.Lgk218_124:
	vadd.f32 s16, s16, s0
.Lgk218_125:
	vmov.f32 s0, s16
.Lgk218_126:
	vmov.f32 s16, s4
.Lgk218_127:
	vmul.f32 s16, s16, s0
.Lgk218_128:
	vmov.f32 s0, s16
.Lgk218_129:
.Lgk218_130:
	vmul.f32 s4, s4, s0
.Lgk218_131:
	vmov.f32 s0, s4
.Lgk218_132:
.Lgk218_133:
	vadd.f32 s8, s8, s0
.Lgk218_134:
.Lgk218_135:
.Lgk218_136:
	vadd.f32 s12, s12, s8
.Lgk218_137:
	vmov.f32 s8, s12
.Lgk218_138:
	mov r2, r4
.Lgk218_139:
	lsl r2, r2, #2
.Lgk218_140:
.Lgk218_141:
	ldr r12, =__gk_symoff_exp_slead
	add r12, r12, r11
	ldr r1, [r10, r12]
.Lgk218_142:
	add r2, r2, r1
.Lgk218_143:
	add r12, r10, r2
	vldr s4, [r12]
.Lgk218_144:
.Lgk218_145:
.Lgk218_146:
	lsl r4, r4, #2
.Lgk218_147:
.Lgk218_148:
	ldr r12, =__gk_symoff_exp_strail
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk218_149:
	add r4, r4, r2
.Lgk218_150:
	add r12, r10, r4
	vldr s0, [r12]
.Lgk218_151:
.Lgk218_152:
	vmov.f32 s12, s4
.Lgk218_153:
	vadd.f32 s12, s12, s0
.Lgk218_154:
.Lgk218_155:
.Lgk218_156:
	vmul.f32 s12, s12, s8
.Lgk218_157:
.Lgk218_158:
.Lgk218_159:
	vadd.f32 s0, s0, s12
.Lgk218_160:
	vmov.f32 s12, s0
.Lgk218_161:
.Lgk218_162:
	vadd.f32 s12, s12, s4
.Lgk218_163:
.Lgk218_164:
.Lgk218_165:
	vmov r4, s12
.Lgk218_166:
	ldr r2, =0x1ff
.Lgk218_167:
.Lgk218_168:
	and r3, r3, r2
.Lgk218_169:
.Lgk218_170:
.Lgk218_171:
	lsl r3, r3, #23
.Lgk218_172:
.Lgk218_173:
.Lgk218_174:
	add r4, r4, r3
.Lgk218_175:
.Lgk218_176:
	vmov s12, r4
.Lgk218_177:
	vmov r0, s12
.Lgk218_178:
.Lgk218_179:
.Lgk218_180:
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_exp, .-gkfn_exp
	.ltorg

	.global gkfn_atan
	.type gkfn_atan, %function
gkfn_atan:
	push {lr}
	vpush {d8, d9}
.Lgk219_0:
.Lgk219_1:
.Lgk219_2:
.Lgk219_3:
	vmov s12, r1
.Lgk219_4:
	ldr r12, =gk_static_299
	vldr s8, [r12]
.Lgk219_5:
	mov r3, r11
.Lgk219_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk219_9
.Lgk219_7:
	add r3, r11, #8
.Lgk219_8:
.Lgk219_9:
.Lgk219_10:
	mov r2, r11
.Lgk219_11:
	cmp r3, r2
	beq .Lgk219_19
.Lgk219_12:
	vmov s12, r0
.Lgk219_13:
	ldr r12, =gk_static_300
	vldr s8, [r12]
.Lgk219_14:
	mov r3, r11
.Lgk219_15:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk219_18
.Lgk219_16:
	add r3, r11, #8
.Lgk219_17:
.Lgk219_18:
.Lgk219_19:
	mov r2, r11
.Lgk219_20:
	cmp r3, r2
	beq .Lgk219_24
.Lgk219_21:
	ldr r12, =gk_static_301
	vldr s12, [r12]
.Lgk219_22:
	vmov r0, s12
.Lgk219_23:
	b .Lgk219_103
.Lgk219_24:
	vmov s12, r1
.Lgk219_25:
	ldr r12, =gk_static_302
	vldr s8, [r12]
.Lgk219_26:
	mov r3, r11
.Lgk219_27:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk219_30
.Lgk219_28:
	add r3, r11, #8
.Lgk219_29:
.Lgk219_30:
.Lgk219_31:
	mov r2, r11
.Lgk219_32:
	cmp r3, r2
	beq .Lgk219_40
.Lgk219_33:
	vmov s12, r0
.Lgk219_34:
	ldr r12, =gk_static_303
	vldr s8, [r12]
.Lgk219_35:
	mov r3, r11
.Lgk219_36:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk219_39
.Lgk219_37:
	add r3, r11, #8
.Lgk219_38:
.Lgk219_39:
.Lgk219_40:
	mov r2, r11
.Lgk219_41:
	cmp r3, r2
	beq .Lgk219_60
.Lgk219_42:
	ldr r12, =gk_static_304
	vldr s16, [r12]
.Lgk219_43:
.Lgk219_44:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk219_45:
	ldr r12, =gk_static_305
	vldr s12, [r12]
.Lgk219_46:
	vmov s8, r0
.Lgk219_47:
	vsub.f32 s12, s12, s8
.Lgk219_48:
	ldr r12, =gk_static_306
	vldr s8, [r12]
.Lgk219_49:
	vmov s4, r1
.Lgk219_50:
	vsub.f32 s8, s8, s4
.Lgk219_51:
	vmov r0, s12
.Lgk219_52:
	vmov r1, s8
.Lgk219_53:
.Lgk219_54:
	add r12, r10, r3
	blx r12
.Lgk219_55:
.Lgk219_56:
	vmov s12, r0
.Lgk219_57:
	vadd.f32 s16, s16, s12
.Lgk219_58:
	vmov r0, s16
.Lgk219_59:
	b .Lgk219_102
.Lgk219_60:
	vmov s12, r0
.Lgk219_61:
	ldr r12, =gk_static_307
	vldr s8, [r12]
.Lgk219_62:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk219_77
.Lgk219_63:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk219_64:
	ldr r12, =gk_static_308
	vldr s12, [r12]
.Lgk219_65:
	vmov s8, r0
.Lgk219_66:
	vsub.f32 s12, s12, s8
.Lgk219_67:
	vmov r0, s12
.Lgk219_68:
.Lgk219_69:
.Lgk219_70:
	add r12, r10, r3
	blx r12
.Lgk219_71:
.Lgk219_72:
	ldr r12, =gk_static_309
	vldr s12, [r12]
.Lgk219_73:
	vmov s8, r0
.Lgk219_74:
	vsub.f32 s12, s12, s8
.Lgk219_75:
	vmov r0, s12
.Lgk219_76:
	b .Lgk219_102
.Lgk219_77:
	vmov s12, r1
.Lgk219_78:
	ldr r12, =gk_static_310
	vldr s8, [r12]
.Lgk219_79:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk219_95
.Lgk219_80:
	ldr r12, =gk_static_311
	vldr s16, [r12]
.Lgk219_81:
.Lgk219_82:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk219_83:
	ldr r12, =gk_static_312
	vldr s12, [r12]
.Lgk219_84:
	vmov s8, r1
.Lgk219_85:
	vsub.f32 s12, s12, s8
.Lgk219_86:
.Lgk219_87:
	vmov r1, s12
.Lgk219_88:
.Lgk219_89:
	add r12, r10, r3
	blx r12
.Lgk219_90:
.Lgk219_91:
	vmov s12, r0
.Lgk219_92:
	vsub.f32 s16, s16, s12
.Lgk219_93:
	vmov r0, s16
.Lgk219_94:
	b .Lgk219_102
.Lgk219_95:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk219_96:
.Lgk219_97:
.Lgk219_98:
.Lgk219_99:
	add r12, r10, r3
	blx r12
.Lgk219_100:
.Lgk219_101:
.Lgk219_102:
.Lgk219_103:
.Lgk219_104:
.Lgk219_105:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_atan, .-gkfn_atan
	.ltorg

	.global gkfn_asin
	.type gkfn_asin, %function
gkfn_asin:
	push {r4, lr}
.Lgk220_0:
.Lgk220_1:
.Lgk220_2:
	mov r4, r11
.Lgk220_3:
.Lgk220_4:
	ldr r12, =gk_static_313
	vldr s12, [r12]
.Lgk220_5:
.Lgk220_6:
.Lgk220_7:
	vmov s12, r0
.Lgk220_8:
	ldr r12, =gk_static_314
	vldr s8, [r12]
.Lgk220_9:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk220_18
.Lgk220_10:
	ldr r12, =gk_static_315
	vldr s12, [r12]
.Lgk220_11:
	vmov s8, r0
.Lgk220_12:
	vsub.f32 s12, s12, s8
.Lgk220_13:
	vmov r0, s12
.Lgk220_14:
	add r3, r11, #8
.Lgk220_15:
	mov r4, r3
.Lgk220_16:
.Lgk220_17:
	b .Lgk220_19
.Lgk220_18:
	mov r3, r11
.Lgk220_19:
	ldr r12, =gk_static_316
	vldr s12, [r12]
.Lgk220_20:
	vmov s8, r0
.Lgk220_21:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk220_25
.Lgk220_22:
	ldr r12, =gk_static_317
	vldr s12, [r12]
.Lgk220_23:
	vmov r3, s12
.Lgk220_24:
	b .Lgk220_61
.Lgk220_25:
	ldr r12, =gk_static_318
	vldr s12, [r12]
.Lgk220_26:
.Lgk220_27:
	vmov s8, r0
.Lgk220_28:
	vmov.f32 s4, s12
.Lgk220_29:
	vmov.f32 s0, s8
.Lgk220_30:
	vmul.f32 s0, s0, s8
.Lgk220_31:
	vsub.f32 s4, s4, s0
.Lgk220_32:
	ldr r3, =0x0
.Lgk220_33:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk220_34:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk220_43
.Lgk220_35:
.Lgk220_36:
	vmov.f32 s4, s8
.Lgk220_37:
	vmul.f32 s4, s4, s8
.Lgk220_38:
	vsub.f32 s12, s12, s4
.Lgk220_39:
	ldr r12, =gk_static_319
	vldr s8, [r12]
.Lgk220_40:
	vsub.f32 s8, s8, s12
.Lgk220_41:
	vmov r3, s8
.Lgk220_42:
	b .Lgk220_48
.Lgk220_43:
.Lgk220_44:
	vmov.f32 s4, s8
.Lgk220_45:
	vmul.f32 s4, s4, s8
.Lgk220_46:
	vsub.f32 s12, s12, s4
.Lgk220_47:
	vmov r3, s12
.Lgk220_48:
	vmov s12, r3
.Lgk220_49:
	vsqrt.f32 s12, s12
.Lgk220_50:
.Lgk220_51:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk220_52:
.Lgk220_53:
	vmov r1, s12
.Lgk220_54:
.Lgk220_55:
	add r12, r10, r3
	blx r12
.Lgk220_56:
.Lgk220_57:
.Lgk220_58:
.Lgk220_59:
.Lgk220_60:
	mov r3, r0
.Lgk220_61:
	vmov s12, r3
.Lgk220_62:
	mov r3, r11
.Lgk220_63:
	cmp r4, r3
	beq .Lgk220_68
.Lgk220_64:
	ldr r12, =gk_static_320
	vldr s8, [r12]
.Lgk220_65:
	vsub.f32 s8, s8, s12
.Lgk220_66:
	vmov r0, s8
.Lgk220_67:
	b .Lgk220_69
.Lgk220_68:
	vmov r0, s12
.Lgk220_69:
.Lgk220_70:
.Lgk220_71:
.Lgk220_72:
.Lgk220_73:
	pop {r4, pc}
	.size gkfn_asin, .-gkfn_asin
	.ltorg

	.global gkfn_acos
	.type gkfn_acos, %function
gkfn_acos:
	push {lr}
	vpush {d8, d9}
.Lgk221_0:
.Lgk221_1:
.Lgk221_2:
	ldr r12, =gk_static_321
	vldr s16, [r12]
.Lgk221_3:
.Lgk221_4:
	ldr r12, =__gk_symoff_asin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk221_5:
.Lgk221_6:
.Lgk221_7:
	add r12, r10, r3
	blx r12
.Lgk221_8:
.Lgk221_9:
	vmov s12, r0
.Lgk221_10:
	vsub.f32 s16, s16, s12
.Lgk221_11:
.Lgk221_12:
	ldr r12, =gk_static_322
	vldr s12, [r12]
.Lgk221_13:
	vcmp.f32 s16, s12
	vmrs apsr_nzcv, fpscr
	bne .Lgk221_18
.Lgk221_14:
	ldr r12, =gk_static_323
	vldr s12, [r12]
.Lgk221_15:
	vmov.f32 s16, s12
.Lgk221_16:
	vmov r3, s12
.Lgk221_17:
	b .Lgk221_19
.Lgk221_18:
	mov r3, r11
.Lgk221_19:
.Lgk221_20:
	vmov r0, s16
.Lgk221_21:
.Lgk221_22:
.Lgk221_23:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_acos, .-gkfn_acos
	.ltorg

	.global gkfn_acos_rad
	.type gkfn_acos_rad, %function
gkfn_acos_rad:
	push {lr}
	vpush {d8, d9}
.Lgk222_0:
.Lgk222_1:
.Lgk222_2:
	vmov s12, r0
.Lgk222_3:
	ldr r12, =gk_static_324
	vldr s8, [r12]
.Lgk222_4:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk222_63
.Lgk222_5:
	ldr r12, =gk_static_325
	vldr s12, [r12]
.Lgk222_6:
.Lgk222_7:
	vmov s8, r0
.Lgk222_8:
	vmov.f32 s4, s12
.Lgk222_9:
	vmov.f32 s0, s8
.Lgk222_10:
	vmul.f32 s0, s0, s8
.Lgk222_11:
	vsub.f32 s4, s4, s0
.Lgk222_12:
	ldr r3, =0x0
.Lgk222_13:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk222_14:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk222_23
.Lgk222_15:
.Lgk222_16:
	vmov.f32 s4, s8
.Lgk222_17:
	vmul.f32 s4, s4, s8
.Lgk222_18:
	vsub.f32 s12, s12, s4
.Lgk222_19:
	ldr r12, =gk_static_326
	vldr s8, [r12]
.Lgk222_20:
	vsub.f32 s8, s8, s12
.Lgk222_21:
	vmov r3, s8
.Lgk222_22:
	b .Lgk222_28
.Lgk222_23:
.Lgk222_24:
	vmov.f32 s4, s8
.Lgk222_25:
	vmul.f32 s4, s4, s8
.Lgk222_26:
	vsub.f32 s12, s12, s4
.Lgk222_27:
	vmov r3, s12
.Lgk222_28:
	vmov s12, r3
.Lgk222_29:
	vsqrt.f32 s12, s12
.Lgk222_30:
.Lgk222_31:
	vmov.f32 s8, s12
.Lgk222_32:
	vmov s4, r0
.Lgk222_33:
	vsub.f32 s8, s8, s4
.Lgk222_34:
.Lgk222_35:
	vmov s4, r0
.Lgk222_36:
	vadd.f32 s12, s12, s4
.Lgk222_37:
	ldr r12, =gk_static_327
	vldr s4, [r12]
.Lgk222_38:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk222_42
.Lgk222_39:
.Lgk222_40:
	vdiv.f32 s8, s8, s12
.Lgk222_41:
	b .Lgk222_51
.Lgk222_42:
	ldr r3, =0x7f7fffff
.Lgk222_43:
	ldr r2, =0x80000000
.Lgk222_44:
	vmov r1, s8
.Lgk222_45:
	and r1, r1, r2
.Lgk222_46:
	eor r3, r3, r1
.Lgk222_47:
	vmov r1, s12
.Lgk222_48:
	and r1, r1, r2
.Lgk222_49:
	eor r3, r3, r1
.Lgk222_50:
	vmov s8, r3
.Lgk222_51:
.Lgk222_52:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk222_53:
	vmov r0, s8
.Lgk222_54:
.Lgk222_55:
	add r12, r10, r3
	blx r12
.Lgk222_56:
.Lgk222_57:
.Lgk222_58:
.Lgk222_59:
.Lgk222_60:
.Lgk222_61:
.Lgk222_62:
	b .Lgk222_126
.Lgk222_63:
	ldr r12, =gk_static_328
	vldr s12, [r12]
.Lgk222_64:
.Lgk222_65:
	vmov s8, r0
.Lgk222_66:
	vmov.f32 s4, s12
.Lgk222_67:
	vmov.f32 s0, s8
.Lgk222_68:
	vmul.f32 s0, s0, s8
.Lgk222_69:
	vsub.f32 s4, s4, s0
.Lgk222_70:
	ldr r3, =0x0
.Lgk222_71:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk222_72:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk222_81
.Lgk222_73:
.Lgk222_74:
	vmov.f32 s4, s8
.Lgk222_75:
	vmul.f32 s4, s4, s8
.Lgk222_76:
	vsub.f32 s12, s12, s4
.Lgk222_77:
	ldr r12, =gk_static_329
	vldr s8, [r12]
.Lgk222_78:
	vsub.f32 s8, s8, s12
.Lgk222_79:
	vmov r3, s8
.Lgk222_80:
	b .Lgk222_86
.Lgk222_81:
.Lgk222_82:
	vmov.f32 s4, s8
.Lgk222_83:
	vmul.f32 s4, s4, s8
.Lgk222_84:
	vsub.f32 s12, s12, s4
.Lgk222_85:
	vmov r3, s12
.Lgk222_86:
	vmov s12, r3
.Lgk222_87:
	vsqrt.f32 s12, s12
.Lgk222_88:
.Lgk222_89:
	vmov.f32 s8, s12
.Lgk222_90:
	vmov s4, r0
.Lgk222_91:
	vadd.f32 s8, s8, s4
.Lgk222_92:
.Lgk222_93:
	vmov s4, r0
.Lgk222_94:
	vsub.f32 s12, s12, s4
.Lgk222_95:
	ldr r12, =gk_static_330
	vldr s4, [r12]
.Lgk222_96:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk222_100
.Lgk222_97:
.Lgk222_98:
	vdiv.f32 s8, s8, s12
.Lgk222_99:
	b .Lgk222_109
.Lgk222_100:
	ldr r3, =0x7f7fffff
.Lgk222_101:
	ldr r2, =0x80000000
.Lgk222_102:
	vmov r1, s8
.Lgk222_103:
	and r1, r1, r2
.Lgk222_104:
	eor r3, r3, r1
.Lgk222_105:
	vmov r1, s12
.Lgk222_106:
	and r1, r1, r2
.Lgk222_107:
	eor r3, r3, r1
.Lgk222_108:
	vmov s8, r3
.Lgk222_109:
.Lgk222_110:
	ldr r3, =0x40490fda
.Lgk222_111:
.Lgk222_112:
	vmov s16, r3
.Lgk222_113:
.Lgk222_114:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk222_115:
	vmov r0, s8
.Lgk222_116:
.Lgk222_117:
	add r12, r10, r3
	blx r12
.Lgk222_118:
.Lgk222_119:
	vmov s12, r0
.Lgk222_120:
	vsub.f32 s16, s16, s12
.Lgk222_121:
.Lgk222_122:
.Lgk222_123:
.Lgk222_124:
.Lgk222_125:
	vmov r0, s16
.Lgk222_126:
.Lgk222_127:
.Lgk222_128:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_acos_rad, .-gkfn_acos_rad
	.ltorg

	.global gkfn_sinerp
	.type gkfn_sinerp, %function
gkfn_sinerp:
	push {r4, r5, r6, lr}
.Lgk223_0:
.Lgk223_1:
	mov r4, r0
.Lgk223_2:
	mov r5, r1
.Lgk223_3:
.Lgk223_4:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk223_5:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk223_6:
	ldr r12, =gk_static_331
	vldr s12, [r12]
.Lgk223_7:
.Lgk223_8:
	vmov s8, r2
.Lgk223_9:
	vmul.f32 s12, s12, s8
.Lgk223_10:
	vmov r0, s12
.Lgk223_11:
.Lgk223_12:
	add r12, r10, r3
	blx r12
.Lgk223_13:
	mov r2, r0
.Lgk223_14:
	mov r0, r4
.Lgk223_15:
	mov r1, r5
.Lgk223_16:
.Lgk223_17:
.Lgk223_18:
	add r12, r10, r6
	blx r12
.Lgk223_19:
.Lgk223_20:
.Lgk223_21:
.Lgk223_22:
	pop {r4, r5, r6, pc}
	.size gkfn_sinerp, .-gkfn_sinerp
	.ltorg

	.global gkfn_sinerp_clamp
	.type gkfn_sinerp_clamp, %function
gkfn_sinerp_clamp:
	push {lr}
.Lgk224_0:
.Lgk224_1:
.Lgk224_2:
.Lgk224_3:
.Lgk224_4:
	ldr r12, =gk_static_332
	vldr s12, [r12]
.Lgk224_5:
	vmov s8, r2
.Lgk224_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk224_9
.Lgk224_7:
.Lgk224_8:
	b .Lgk224_22
.Lgk224_9:
	vmov s12, r2
.Lgk224_10:
	ldr r12, =gk_static_333
	vldr s8, [r12]
.Lgk224_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk224_14
.Lgk224_12:
	mov r0, r1
.Lgk224_13:
	b .Lgk224_22
.Lgk224_14:
	ldr r12, =__gk_symoff_sinerp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk224_15:
.Lgk224_16:
.Lgk224_17:
.Lgk224_18:
.Lgk224_19:
	add r12, r10, r3
	blx r12
.Lgk224_20:
.Lgk224_21:
.Lgk224_22:
.Lgk224_23:
.Lgk224_24:
	pop {pc}
	.size gkfn_sinerp_clamp, .-gkfn_sinerp_clamp
	.ltorg

	.global gkfn_coserp
	.type gkfn_coserp, %function
gkfn_coserp:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
.Lgk225_0:
.Lgk225_1:
	mov r4, r0
.Lgk225_2:
	mov r5, r1
.Lgk225_3:
.Lgk225_4:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk225_5:
	ldr r12, =gk_static_334
	vldr s16, [r12]
.Lgk225_6:
.Lgk225_7:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk225_8:
	ldr r12, =gk_static_335
	vldr s12, [r12]
.Lgk225_9:
.Lgk225_10:
	vmov s8, r2
.Lgk225_11:
	vmul.f32 s12, s12, s8
.Lgk225_12:
	vmov r0, s12
.Lgk225_13:
.Lgk225_14:
	add r12, r10, r3
	blx r12
.Lgk225_15:
.Lgk225_16:
	vmov s12, r0
.Lgk225_17:
	vsub.f32 s16, s16, s12
.Lgk225_18:
	mov r0, r4
.Lgk225_19:
	mov r1, r5
.Lgk225_20:
	vmov r2, s16
.Lgk225_21:
.Lgk225_22:
	add r12, r10, r6
	blx r12
.Lgk225_23:
.Lgk225_24:
.Lgk225_25:
.Lgk225_26:
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_coserp, .-gkfn_coserp
	.ltorg

	.global gkfn_coserp_clamp
	.type gkfn_coserp_clamp, %function
gkfn_coserp_clamp:
	push {lr}
.Lgk226_0:
.Lgk226_1:
.Lgk226_2:
.Lgk226_3:
.Lgk226_4:
	ldr r12, =gk_static_336
	vldr s12, [r12]
.Lgk226_5:
	vmov s8, r2
.Lgk226_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk226_9
.Lgk226_7:
.Lgk226_8:
	b .Lgk226_22
.Lgk226_9:
	vmov s12, r2
.Lgk226_10:
	ldr r12, =gk_static_337
	vldr s8, [r12]
.Lgk226_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk226_14
.Lgk226_12:
	mov r0, r1
.Lgk226_13:
	b .Lgk226_22
.Lgk226_14:
	ldr r12, =__gk_symoff_coserp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk226_15:
.Lgk226_16:
.Lgk226_17:
.Lgk226_18:
.Lgk226_19:
	add r12, r10, r3
	blx r12
.Lgk226_20:
.Lgk226_21:
.Lgk226_22:
.Lgk226_23:
.Lgk226_24:
	pop {pc}
	.size gkfn_coserp_clamp, .-gkfn_coserp_clamp
	.ltorg

	.global gkfn_coserp180
	.type gkfn_coserp180, %function
gkfn_coserp180:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk227_0:
.Lgk227_1:
	mov r4, r0
.Lgk227_2:
	mov r5, r1
.Lgk227_3:
.Lgk227_4:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk227_5:
	ldr r12, =gk_static_338
	vldr s16, [r12]
.Lgk227_6:
.Lgk227_7:
	ldr r12, =gk_static_339
	vldr s20, [r12]
.Lgk227_8:
.Lgk227_9:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk227_10:
	ldr r12, =gk_static_340
	vldr s12, [r12]
.Lgk227_11:
.Lgk227_12:
	vmov s8, r2
.Lgk227_13:
	vmul.f32 s12, s12, s8
.Lgk227_14:
	vmov r0, s12
.Lgk227_15:
.Lgk227_16:
	add r12, r10, r3
	blx r12
.Lgk227_17:
.Lgk227_18:
	vmov s12, r0
.Lgk227_19:
	vsub.f32 s20, s20, s12
.Lgk227_20:
	vmul.f32 s16, s16, s20
.Lgk227_21:
	mov r0, r4
.Lgk227_22:
	mov r1, r5
.Lgk227_23:
	vmov r2, s16
.Lgk227_24:
.Lgk227_25:
	add r12, r10, r6
	blx r12
.Lgk227_26:
.Lgk227_27:
.Lgk227_28:
.Lgk227_29:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_coserp180, .-gkfn_coserp180
	.ltorg

	.global gkfn_coserp180_clamp
	.type gkfn_coserp180_clamp, %function
gkfn_coserp180_clamp:
	push {lr}
.Lgk228_0:
.Lgk228_1:
.Lgk228_2:
.Lgk228_3:
.Lgk228_4:
	ldr r12, =gk_static_341
	vldr s12, [r12]
.Lgk228_5:
	vmov s8, r2
.Lgk228_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk228_9
.Lgk228_7:
.Lgk228_8:
	b .Lgk228_22
.Lgk228_9:
	vmov s12, r2
.Lgk228_10:
	ldr r12, =gk_static_342
	vldr s8, [r12]
.Lgk228_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk228_14
.Lgk228_12:
	mov r0, r1
.Lgk228_13:
	b .Lgk228_22
.Lgk228_14:
	ldr r12, =__gk_symoff_coserp180
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk228_15:
.Lgk228_16:
.Lgk228_17:
.Lgk228_18:
.Lgk228_19:
	add r12, r10, r3
	blx r12
.Lgk228_20:
.Lgk228_21:
.Lgk228_22:
.Lgk228_23:
.Lgk228_24:
	pop {pc}
	.size gkfn_coserp180_clamp, .-gkfn_coserp180_clamp
	.ltorg

	.global gkfn_ease_in_out
	.type gkfn_ease_in_out, %function
gkfn_ease_in_out:
	push {r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk229_0:
.Lgk229_1:
.Lgk229_2:
.Lgk229_3:
	cmp r1, r0
	blt .Lgk229_7
.Lgk229_4:
	ldr r12, =gk_static_343
	vldr s12, [r12]
.Lgk229_5:
	vmov r0, s12
.Lgk229_6:
	b .Lgk229_92
.Lgk229_7:
	ldr r3, =0x0
.Lgk229_8:
	cmp r1, r3
	bgt .Lgk229_12
.Lgk229_9:
	ldr r12, =gk_static_344
	vldr s12, [r12]
.Lgk229_10:
	vmov r0, s12
.Lgk229_11:
	b .Lgk229_92
.Lgk229_12:
	mov r3, r0
.Lgk229_13:
	asr r3, r3, #1
.Lgk229_14:
.Lgk229_15:
	mov r2, r11
.Lgk229_16:
	cmp r3, r1
	bge .Lgk229_19
.Lgk229_17:
	add r2, r11, #8
.Lgk229_18:
.Lgk229_19:
	mov r8, r11
.Lgk229_20:
	cmp r2, r8
	beq .Lgk229_60
.Lgk229_21:
.Lgk229_22:
	sub r1, r1, r0
.Lgk229_23:
.Lgk229_24:
	ldr r12, =gk_static_345
	vldr s16, [r12]
.Lgk229_25:
.Lgk229_26:
	ldr r12, =gk_static_346
	vldr s20, [r12]
.Lgk229_27:
.Lgk229_28:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk229_29:
	ldr r12, =gk_static_347
	vldr s12, [r12]
.Lgk229_30:
.Lgk229_31:
	ldr r12, =gk_static_348
	vldr s8, [r12]
.Lgk229_32:
.Lgk229_33:
	vmov s4, r1
	vcvt.f32.s32 s4, s4
.Lgk229_34:
	vmul.f32 s8, s8, s4
.Lgk229_35:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk229_36:
	ldr r12, =gk_static_349
	vldr s0, [r12]
.Lgk229_37:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk229_41
.Lgk229_38:
.Lgk229_39:
	vdiv.f32 s8, s8, s4
.Lgk229_40:
	b .Lgk229_50
.Lgk229_41:
	ldr r3, =0x7f7fffff
.Lgk229_42:
	ldr r1, =0x80000000
.Lgk229_43:
	vmov r0, s8
.Lgk229_44:
	and r0, r0, r1
.Lgk229_45:
	eor r3, r3, r0
.Lgk229_46:
	vmov r0, s4
.Lgk229_47:
	and r0, r0, r1
.Lgk229_48:
	eor r3, r3, r0
.Lgk229_49:
	vmov s8, r3
.Lgk229_50:
	vsub.f32 s12, s12, s8
.Lgk229_51:
	vmov r0, s12
.Lgk229_52:
.Lgk229_53:
	add r12, r10, r2
	blx r12
.Lgk229_54:
.Lgk229_55:
	vmov s12, r0
.Lgk229_56:
	vmul.f32 s20, s20, s12
.Lgk229_57:
	vadd.f32 s16, s16, s20
.Lgk229_58:
	vmov r0, s16
.Lgk229_59:
	b .Lgk229_92
.Lgk229_60:
	ldr r12, =gk_static_350
	vldr s16, [r12]
.Lgk229_61:
.Lgk229_62:
	ldr r12, =gk_static_351
	vldr s20, [r12]
.Lgk229_63:
.Lgk229_64:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk229_65:
	ldr r12, =gk_static_352
	vldr s12, [r12]
.Lgk229_66:
.Lgk229_67:
	vmov s8, r1
	vcvt.f32.s32 s8, s8
.Lgk229_68:
	vmul.f32 s12, s12, s8
.Lgk229_69:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk229_70:
	ldr r12, =gk_static_353
	vldr s4, [r12]
.Lgk229_71:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk229_75
.Lgk229_72:
.Lgk229_73:
	vdiv.f32 s12, s12, s8
.Lgk229_74:
	b .Lgk229_84
.Lgk229_75:
	ldr r3, =0x7f7fffff
.Lgk229_76:
	ldr r1, =0x80000000
.Lgk229_77:
	vmov r0, s12
.Lgk229_78:
	and r0, r0, r1
.Lgk229_79:
	eor r3, r3, r0
.Lgk229_80:
	vmov r0, s8
.Lgk229_81:
	and r0, r0, r1
.Lgk229_82:
	eor r3, r3, r0
.Lgk229_83:
	vmov s12, r3
.Lgk229_84:
	vmov r0, s12
.Lgk229_85:
.Lgk229_86:
	add r12, r10, r2
	blx r12
.Lgk229_87:
.Lgk229_88:
	vmov s12, r0
.Lgk229_89:
	vmul.f32 s20, s20, s12
.Lgk229_90:
	vsub.f32 s16, s16, s20
.Lgk229_91:
	vmov r0, s16
.Lgk229_92:
.Lgk229_93:
.Lgk229_94:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_ease_in_out, .-gkfn_ease_in_out
	.ltorg

	.global gkfn_top_level
	.type gkfn_top_level, %function
gkfn_top_level:
	push {lr}
.Lgk230_0:
	ldr r3, =gkfn_vector_dot
	sub r3, r3, r10
.Lgk230_1:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_2:
	ldr r3, =gkfn_vector_length
	sub r3, r3, r10
.Lgk230_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_4:
	ldr r3, =gkfn_vector_plus_bang
	sub r3, r3, r10
.Lgk230_5:
	ldr r12, =__gk_symoff_vector_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_6:
	ldr r3, =gkfn_vector_plus_star_bang
	sub r3, r3, r10
.Lgk230_7:
	ldr r12, =__gk_symoff_vector_plus_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_8:
	ldr r3, =gkfn_vector_cross_bang
	sub r3, r3, r10
.Lgk230_9:
	ldr r12, =__gk_symoff_vector_cross_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_10:
	ldr r3, =gkfn_vector_normalize_bang
	sub r3, r3, r10
.Lgk230_11:
	ldr r12, =__gk_symoff_vector_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_12:
	ldr r3, =gkfn_vector_matrix_star_bang
	sub r3, r3, r10
.Lgk230_13:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_14:
	ldr r3, =gkfn_quaternion_star_bang
	sub r3, r3, r10
.Lgk230_15:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_16:
	ldr r3, =gkfn_matrix_star_bang
	sub r3, r3, r10
.Lgk230_17:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_18:
	ldr r3, =gkfn_gk_proc_suspend_test
	sub r3, r3, r10
.Lgk230_19:
	ldr r12, =__gk_symoff_gk_proc_suspend_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_20:
	ldr r3, =gkfn_gk_proc_throw_test
	sub r3, r3, r10
.Lgk230_21:
	ldr r12, =__gk_symoff_gk_proc_throw_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_22:
	ldr r3, =gkfn_gk_proc_pool_test
	sub r3, r3, r10
.Lgk230_23:
	ldr r12, =__gk_symoff_gk_proc_pool_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_24:
	ldr r3, =0xc000
.Lgk230_25:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_26:
	ldr r12, =__gk_symoff_vector_dot
	add r3, r12, r11
.Lgk230_27:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk230_28:
	add r12, r10, r2
	str r3, [r12, #4]
.Lgk230_29:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk230_30:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk230_31:
	add r12, r10, r2
	str r3, [r12, #8]
.Lgk230_32:
	ldr r12, =__gk_symoff_proper_pair
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk230_33:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk230_34:
	add r12, r10, r2
	str r3, [r12, #12]
.Lgk230_35:
	ldr r3, =0x4d2
.Lgk230_36:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk230_37:
	add r12, r10, r2
	str r3, [r12, #16]
.Lgk230_38:
	ldr r3, =0xc020
.Lgk230_39:
	ldr r12, =__gk_symoff__starproper_fmt_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_40:
	ldr r3, =0xc050
.Lgk230_41:
	ldr r12, =__gk_symoff__starproper_str_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_42:
	ldr r3, =gkfn_gk_make_pair
	sub r3, r3, r10
.Lgk230_43:
	ldr r12, =__gk_symoff_gk_make_pair
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_44:
	ldr r3, =gkfn_gk_rec_num
	sub r3, r3, r10
.Lgk230_45:
	ldr r12, =__gk_symoff_gk_rec_num
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_46:
	ldr r3, =gkfn_gk_fmt_test
	sub r3, r3, r10
.Lgk230_47:
	ldr r12, =__gk_symoff_gk_fmt_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_48:
	ldr r3, =gkfn_gk_proc_catch_test
	sub r3, r3, r10
.Lgk230_49:
	ldr r12, =__gk_symoff_gk_proc_catch_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_50:
	ldr r3, =gkfn_gk_proc_catch_nested_test
	sub r3, r3, r10
.Lgk230_51:
	ldr r12, =__gk_symoff_gk_proc_catch_nested_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_52:
	ldr r3, =gkfn_gk_proc_catch_miss_test
	sub r3, r3, r10
.Lgk230_53:
	ldr r12, =__gk_symoff_gk_proc_catch_miss_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_54:
	ldr r3, =gkfn_gk_proc_pool_fl_test
	sub r3, r3, r10
.Lgk230_55:
	ldr r12, =__gk_symoff_gk_proc_pool_fl_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_56:
	ldr r3, =0xc060
.Lgk230_57:
	ldr r12, =__gk_symoff__starproper_rec2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_58:
	ldr r3, =gkfn_gk_rec2_num
	sub r3, r3, r10
.Lgk230_59:
	ldr r12, =__gk_symoff_gk_rec2_num
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_60:
	ldr r3, =0xc080
.Lgk230_61:
	ldr r12, =__gk_symoff__starproper_str2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_62:
	ldr r3, =gkfn_gk_fmt2_test
	sub r3, r3, r10
.Lgk230_63:
	ldr r12, =__gk_symoff_gk_fmt2_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_64:
	ldr r3, =gkfn_gk_fmt2_dest
	sub r3, r3, r10
.Lgk230_65:
	ldr r12, =__gk_symoff_gk_fmt2_dest
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_66:
	ldr r3, =gkfn_gk_catch_form_thrower
	sub r3, r3, r10
.Lgk230_67:
	ldr r12, =__gk_symoff_gk_catch_form_thrower
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_68:
	ldr r3, =gkfn_gk_proc_catch_form_test
	sub r3, r3, r10
.Lgk230_69:
	ldr r12, =__gk_symoff_gk_proc_catch_form_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_70:
	ldr r3, =gkfn_gk_proc_catch_form_disarm_test
	sub r3, r3, r10
.Lgk230_71:
	ldr r12, =__gk_symoff_gk_proc_catch_form_disarm_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_72:
	ldr r3, =gkfn_gk_soak_step
	sub r3, r3, r10
.Lgk230_73:
	ldr r12, =__gk_symoff_gk_soak_step
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_74:
	ldr r3, =gkfn_gk_soak_worker
	sub r3, r3, r10
.Lgk230_75:
	ldr r12, =__gk_symoff_gk_soak_worker
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_76:
	ldr r3, =gkfn_truncate
	sub r3, r3, r10
.Lgk230_77:
	ldr r12, =__gk_symoff_truncate
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_78:
	ldr r3, =gkfn_integral_q
	sub r3, r3, r10
.Lgk230_79:
	ldr r12, =__gk_symoff_integral_q
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_80:
	ldr r3, =gkfn_fractional_part
	sub r3, r3, r10
.Lgk230_81:
	ldr r12, =__gk_symoff_fractional_part
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_82:
	ldr r3, =gkfn_log2
	sub r3, r3, r10
.Lgk230_83:
	ldr r12, =__gk_symoff_log2
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_84:
	ldr r3, =gkfn_seek
	sub r3, r3, r10
.Lgk230_85:
	ldr r12, =__gk_symoff_seek
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_86:
	ldr r3, =gkfn_lerp
	sub r3, r3, r10
.Lgk230_87:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_88:
	ldr r3, =gkfn_lerp_scale
	sub r3, r3, r10
.Lgk230_89:
	ldr r12, =__gk_symoff_lerp_scale
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_90:
	ldr r3, =gkfn_lerp_clamp
	sub r3, r3, r10
.Lgk230_91:
	ldr r12, =__gk_symoff_lerp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_92:
	ldr r3, =gkfn_seekl
	sub r3, r3, r10
.Lgk230_93:
	ldr r12, =__gk_symoff_seekl
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_94:
	ldr r3, =0x0
.Lgk230_95:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_96:
	ldr r3, =gkfn_rand_vu_init
	sub r3, r3, r10
.Lgk230_97:
	ldr r12, =__gk_symoff_rand_vu_init
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_98:
	ldr r12, =__gk_symoff_rand_vu_init
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk230_99:
	ldr r12, =gk_static_11
	vldr s12, [r12]
.Lgk230_100:
	vmov r0, s12
.Lgk230_101:
.Lgk230_102:
	add r12, r10, r3
	blx r12
.Lgk230_103:
.Lgk230_104:
	ldr r3, =gkfn_rand_vu
	sub r3, r3, r10
.Lgk230_105:
	ldr r12, =__gk_symoff_rand_vu
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_106:
	ldr r3, =gkfn_rand_vu_nostep
	sub r3, r3, r10
.Lgk230_107:
	ldr r12, =__gk_symoff_rand_vu_nostep
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_108:
	ldr r3, =gkfn_rand_vu_float_range
	sub r3, r3, r10
.Lgk230_109:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_110:
	ldr r3, =gkfn_rand_vu_percent_q
	sub r3, r3, r10
.Lgk230_111:
	ldr r12, =__gk_symoff_rand_vu_percent_q
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_112:
	ldr r3, =gkfn_rand_vu_int_range
	sub r3, r3, r10
.Lgk230_113:
	ldr r12, =__gk_symoff_rand_vu_int_range
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_114:
	ldr r3, =gkfn_rand_vu_int_count
	sub r3, r3, r10
.Lgk230_115:
	ldr r12, =__gk_symoff_rand_vu_int_count
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_116:
	ldr r3, =0xc0e0
.Lgk230_117:
	ldr r12, =__gk_symoff__starnull_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_118:
	ldr r3, =0xc0f0
.Lgk230_119:
	ldr r12, =__gk_symoff__staridentity_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_120:
	ldr r3, =0xc100
.Lgk230_121:
	ldr r12, =__gk_symoff__starx_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_122:
	ldr r3, =0xc110
.Lgk230_123:
	ldr r12, =__gk_symoff__stary_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_124:
	ldr r3, =0xc120
.Lgk230_125:
	ldr r12, =__gk_symoff__starz_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_126:
	ldr r3, =0xc130
.Lgk230_127:
	ldr r12, =__gk_symoff__starup_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_128:
	ldr r3, =gkfn_vector_dot_vu
	sub r3, r3, r10
.Lgk230_129:
	ldr r12, =__gk_symoff_vector_dot_vu
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_130:
	ldr r3, =gkfn_vector4_dot
	sub r3, r3, r10
.Lgk230_131:
	ldr r12, =__gk_symoff_vector4_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_132:
	ldr r3, =gkfn_vector4_dot_vu
	sub r3, r3, r10
.Lgk230_133:
	ldr r12, =__gk_symoff_vector4_dot_vu
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_134:
	ldr r3, =gkfn_vector__bang
	sub r3, r3, r10
.Lgk230_135:
	ldr r12, =__gk_symoff_vector__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_136:
	ldr r3, =gkfn_vector_zero_bang
	sub r3, r3, r10
.Lgk230_137:
	ldr r12, =__gk_symoff_vector_zero_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_138:
	ldr r3, =gkfn_vector_reset_bang
	sub r3, r3, r10
.Lgk230_139:
	ldr r12, =__gk_symoff_vector_reset_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_140:
	ldr r3, =gkfn_vector_copy_bang
	sub r3, r3, r10
.Lgk230_141:
	ldr r12, =__gk_symoff_vector_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_142:
	ldr r3, =0xc160
.Lgk230_143:
	ldr r12, =__gk_symoff__starzero_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_144:
	ldr r3, =gkfn_matrix_copy_bang
	sub r3, r3, r10
.Lgk230_145:
	ldr r12, =__gk_symoff_matrix_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_146:
	ldr r3, =0xc170
.Lgk230_147:
	ldr r12, =__gk_symoff__starunity_quaternion_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_148:
	ldr r3, =gkfn_vector_plusfloat_bang
	sub r3, r3, r10
.Lgk230_149:
	ldr r12, =__gk_symoff_vector_plusfloat_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_150:
	ldr r3, =gkfn_vector_star_bang
	sub r3, r3, r10
.Lgk230_151:
	ldr r12, =__gk_symoff_vector_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_152:
	ldr r3, =gkfn_vector__star_bang
	sub r3, r3, r10
.Lgk230_153:
	ldr r12, =__gk_symoff_vector__star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_154:
	ldr r3, =gkfn_vector_sl_bang
	sub r3, r3, r10
.Lgk230_155:
	ldr r12, =__gk_symoff_vector_sl_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_156:
	ldr r3, =gkfn_vector_float_star_bang
	sub r3, r3, r10
.Lgk230_157:
	ldr r12, =__gk_symoff_vector_float_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_158:
	ldr r3, =gkfn_vector_average_bang
	sub r3, r3, r10
.Lgk230_159:
	ldr r12, =__gk_symoff_vector_average_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_160:
	ldr r3, =gkfn_vector_plusfloat_star_bang
	sub r3, r3, r10
.Lgk230_161:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_162:
	ldr r3, =gkfn_vector__float_star_bang
	sub r3, r3, r10
.Lgk230_163:
	ldr r12, =__gk_symoff_vector__float_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_164:
	ldr r3, =gkfn_vector_float_sl_bang
	sub r3, r3, r10
.Lgk230_165:
	ldr r12, =__gk_symoff_vector_float_sl_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_166:
	ldr r3, =gkfn_vector_negate_bang
	sub r3, r3, r10
.Lgk230_167:
	ldr r12, =__gk_symoff_vector_negate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_168:
	ldr r3, =gkfn_vector_negate_in_place_bang
	sub r3, r3, r10
.Lgk230_169:
	ldr r12, =__gk_symoff_vector_negate_in_place_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_170:
	ldr r3, =gkfn_vector_delta
	sub r3, r3, r10
.Lgk230_171:
	ldr r12, =__gk_symoff_vector_delta
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_172:
	ldr r3, =gkfn_vector_seek_bang
	sub r3, r3, r10
.Lgk230_173:
	ldr r12, =__gk_symoff_vector_seek_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_174:
	ldr r3, =gkfn_vector_seek_2d_xz_smooth_bang
	sub r3, r3, r10
.Lgk230_175:
	ldr r12, =__gk_symoff_vector_seek_2d_xz_smooth_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_176:
	ldr r3, =gkfn_vector_seek_2d_yz_smooth_bang
	sub r3, r3, r10
.Lgk230_177:
	ldr r12, =__gk_symoff_vector_seek_2d_yz_smooth_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_178:
	ldr r3, =gkfn_vector_seek_3d_smooth_bang
	sub r3, r3, r10
.Lgk230_179:
	ldr r12, =__gk_symoff_vector_seek_3d_smooth_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_180:
	ldr r3, =gkfn_seek_with_smooth
	sub r3, r3, r10
.Lgk230_181:
	ldr r12, =__gk_symoff_seek_with_smooth
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_182:
	ldr r3, =gkfn_vector_identity_bang
	sub r3, r3, r10
.Lgk230_183:
	ldr r12, =__gk_symoff_vector_identity_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_184:
	ldr r3, =gkfn_vector_seconds
	sub r3, r3, r10
.Lgk230_185:
	ldr r12, =__gk_symoff_vector_seconds
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_186:
	ldr r3, =gkfn_vector_seconds_bang
	sub r3, r3, r10
.Lgk230_187:
	ldr r12, =__gk_symoff_vector_seconds_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_188:
	ldr r3, =gkfn_vector_v_bang
	sub r3, r3, r10
.Lgk230_189:
	ldr r12, =__gk_symoff_vector_v_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_190:
	ldr r3, =gkfn_vector_v_plus_bang
	sub r3, r3, r10
.Lgk230_191:
	ldr r12, =__gk_symoff_vector_v_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_192:
	ldr r3, =gkfn_vector_v_starfloat_plus_bang
	sub r3, r3, r10
.Lgk230_193:
	ldr r12, =__gk_symoff_vector_v_starfloat_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_194:
	ldr r3, =gkfn_vector_v_plus_plus_bang
	sub r3, r3, r10
.Lgk230_195:
	ldr r12, =__gk_symoff_vector_v_plus_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_196:
	ldr r3, =gkfn_vector_v_starfloat_bang
	sub r3, r3, r10
.Lgk230_197:
	ldr r12, =__gk_symoff_vector_v_starfloat_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_198:
	ldr r3, =gkfn_vector_v_starfloat_plus_plus_bang
	sub r3, r3, r10
.Lgk230_199:
	ldr r12, =__gk_symoff_vector_v_starfloat_plus_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_200:
	ldr r3, =gkfn_vector_to_ups_bang
	sub r3, r3, r10
.Lgk230_201:
	ldr r12, =__gk_symoff_vector_to_ups_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_202:
	ldr r3, =gkfn_vector_from_ups_bang
	sub r3, r3, r10
.Lgk230_203:
	ldr r12, =__gk_symoff_vector_from_ups_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_204:
	ldr r3, =gkfn_vector_length_squared
	sub r3, r3, r10
.Lgk230_205:
	ldr r12, =__gk_symoff_vector_length_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_206:
	ldr r3, =gkfn_vector_xz_length_squared
	sub r3, r3, r10
.Lgk230_207:
	ldr r12, =__gk_symoff_vector_xz_length_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_208:
	ldr r3, =gkfn_vector_xz_length
	sub r3, r3, r10
.Lgk230_209:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_210:
	ldr r3, =gkfn_vector_vector_distance
	sub r3, r3, r10
.Lgk230_211:
	ldr r12, =__gk_symoff_vector_vector_distance
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_212:
	ldr r3, =gkfn_vector_vector_distance_squared
	sub r3, r3, r10
.Lgk230_213:
	ldr r12, =__gk_symoff_vector_vector_distance_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_214:
	ldr r3, =gkfn_vector_vector_xz_distance
	sub r3, r3, r10
.Lgk230_215:
	ldr r12, =__gk_symoff_vector_vector_xz_distance
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_216:
	ldr r3, =gkfn_vector_vector_xz_distance_squared
	sub r3, r3, r10
.Lgk230_217:
	ldr r12, =__gk_symoff_vector_vector_xz_distance_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_218:
	ldr r3, =gkfn_vector_normalize_ret_len_bang
	sub r3, r3, r10
.Lgk230_219:
	ldr r12, =__gk_symoff_vector_normalize_ret_len_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_220:
	ldr r3, =gkfn_vector_normalize_copy_bang
	sub r3, r3, r10
.Lgk230_221:
	ldr r12, =__gk_symoff_vector_normalize_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_222:
	ldr r3, =gkfn_vector_xz_normalize_bang
	sub r3, r3, r10
.Lgk230_223:
	ldr r12, =__gk_symoff_vector_xz_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_224:
	ldr r3, =gkfn_vector_length_max_bang
	sub r3, r3, r10
.Lgk230_225:
	ldr r12, =__gk_symoff_vector_length_max_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_226:
	ldr r3, =gkfn_vector_xz_length_max_bang
	sub r3, r3, r10
.Lgk230_227:
	ldr r12, =__gk_symoff_vector_xz_length_max_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_228:
	ldr r3, =gkfn_vector_rotate_around_y_bang
	sub r3, r3, r10
.Lgk230_229:
	ldr r12, =__gk_symoff_vector_rotate_around_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_230:
	ldr r3, =gkfn_rotate_y_lt_vector_plusvector
	sub r3, r3, r10
.Lgk230_231:
	ldr r12, =__gk_symoff_rotate_y_lt_vector_plusvector
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_232:
	ldr r3, =gkfn_vector_cvt_x2ew_x2es_bang
	sub r3, r3, r10
.Lgk230_233:
	ldr r12, =__gk_symoff_vector_cvt_x2ew_x2es_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_234:
	ldr r3, =gkfn_vector_cvt_x2es_x2ew_bang
	sub r3, r3, r10
.Lgk230_235:
	ldr r12, =__gk_symoff_vector_cvt_x2es_x2ew_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_236:
	ldr r3, =gkfn_rot_zxy_from_vector_bang
	sub r3, r3, r10
.Lgk230_237:
	ldr r12, =__gk_symoff_rot_zxy_from_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_238:
	ldr r3, =gkfn_rot_zyx_from_vector_bang
	sub r3, r3, r10
.Lgk230_239:
	ldr r12, =__gk_symoff_rot_zyx_from_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_240:
	ldr r3, =gkfn_vector_lerp_bang
	sub r3, r3, r10
.Lgk230_241:
	ldr r12, =__gk_symoff_vector_lerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_242:
	ldr r3, =gkfn_vector_lerp_clamp_bang
	sub r3, r3, r10
.Lgk230_243:
	ldr r12, =__gk_symoff_vector_lerp_clamp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_244:
	ldr r3, =gkfn_vector4_lerp_bang
	sub r3, r3, r10
.Lgk230_245:
	ldr r12, =__gk_symoff_vector4_lerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_246:
	ldr r3, =gkfn_vector4_lerp_clamp_bang
	sub r3, r3, r10
.Lgk230_247:
	ldr r12, =__gk_symoff_vector4_lerp_clamp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_248:
	ldr r3, =gkfn_vector_deg_lerp_clamp_bang
	sub r3, r3, r10
	b .Lgkpool_5
	.ltorg
.Lgkpool_5:
.Lgk230_249:
	ldr r12, =__gk_symoff_vector_deg_lerp_clamp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_250:
	ldr r3, =gkfn_vector3s_copy_bang
	sub r3, r3, r10
.Lgk230_251:
	ldr r12, =__gk_symoff_vector3s_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_252:
	ldr r3, =gkfn_vector3s_plus_bang
	sub r3, r3, r10
.Lgk230_253:
	ldr r12, =__gk_symoff_vector3s_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_254:
	ldr r3, =gkfn_vector3s_starfloat_bang
	sub r3, r3, r10
.Lgk230_255:
	ldr r12, =__gk_symoff_vector3s_starfloat_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_256:
	ldr r3, =gkfn_vector3s__bang
	sub r3, r3, r10
.Lgk230_257:
	ldr r12, =__gk_symoff_vector3s__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_258:
	ldr r3, =gkfn_spheres_overlap_q
	sub r3, r3, r10
.Lgk230_259:
	ldr r12, =__gk_symoff_spheres_overlap_q
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_260:
	ldr r3, =gkfn_sphere_lt_vector_bang
	sub r3, r3, r10
.Lgk230_261:
	ldr r12, =__gk_symoff_sphere_lt_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_262:
	ldr r3, =gkfn_sphere_lt_vector_plusr_bang
	sub r3, r3, r10
.Lgk230_263:
	ldr r12, =__gk_symoff_sphere_lt_vector_plusr_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_264:
	ldr r3, =gkfn_rand_vu_sphere_point_bang
	sub r3, r3, r10
.Lgk230_265:
	ldr r12, =__gk_symoff_rand_vu_sphere_point_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_266:
	ldr r3, =gkfn_matrix_identity_bang
	sub r3, r3, r10
.Lgk230_267:
	ldr r12, =__gk_symoff_matrix_identity_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_268:
	ldr r3, =gkfn_matrix_plus_bang
	sub r3, r3, r10
.Lgk230_269:
	ldr r12, =__gk_symoff_matrix_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_270:
	ldr r3, =gkfn_matrix__bang
	sub r3, r3, r10
.Lgk230_271:
	ldr r12, =__gk_symoff_matrix__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_272:
	ldr r3, =gkfn_matrixp_star_bang
	sub r3, r3, r10
.Lgk230_273:
	ldr r12, =__gk_symoff_matrixp_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_274:
	ldr r3, =gkfn_vector_rotate_star_bang
	sub r3, r3, r10
.Lgk230_275:
	ldr r12, =__gk_symoff_vector_rotate_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_276:
	ldr r3, =gkfn_vector3s_matrix_star_bang
	sub r3, r3, r10
.Lgk230_277:
	ldr r12, =__gk_symoff_vector3s_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_278:
	ldr r3, =gkfn_vector3s_rotate_star_bang
	sub r3, r3, r10
.Lgk230_279:
	ldr r12, =__gk_symoff_vector3s_rotate_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_280:
	ldr r3, =gkfn_matrix_inverse_of_rot_trans_bang
	sub r3, r3, r10
.Lgk230_281:
	ldr r12, =__gk_symoff_matrix_inverse_of_rot_trans_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_282:
	ldr r3, =gkfn_matrix_4x4_inverse_bang
	sub r3, r3, r10
.Lgk230_283:
	ldr r12, =__gk_symoff_matrix_4x4_inverse_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_284:
	ldr r3, =gkfn_matrix_translate_bang
	sub r3, r3, r10
.Lgk230_285:
	ldr r12, =__gk_symoff_matrix_translate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_286:
	ldr r3, =gkfn_matrix_translate_plus_bang
	sub r3, r3, r10
.Lgk230_287:
	ldr r12, =__gk_symoff_matrix_translate_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_288:
	ldr r3, =gkfn_matrix_scale_bang
	sub r3, r3, r10
.Lgk230_289:
	ldr r12, =__gk_symoff_matrix_scale_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_290:
	ldr r3, =gkfn_scale_matrix_bang
	sub r3, r3, r10
.Lgk230_291:
	ldr r12, =__gk_symoff_scale_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_292:
	ldr r3, =gkfn_matrix_inv_scale_bang
	sub r3, r3, r10
.Lgk230_293:
	ldr r12, =__gk_symoff_matrix_inv_scale_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_294:
	ldr r3, =gkfn_column_scale_matrix_bang
	sub r3, r3, r10
.Lgk230_295:
	ldr r12, =__gk_symoff_column_scale_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_296:
	ldr r3, =gkfn_matrix_rotate_x_bang
	sub r3, r3, r10
.Lgk230_297:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_298:
	ldr r3, =gkfn_matrix_rotate_y_bang
	sub r3, r3, r10
.Lgk230_299:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_300:
	ldr r3, =gkfn_matrix_rotate_z_bang
	sub r3, r3, r10
.Lgk230_301:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_302:
	ldr r3, =gkfn_matrix_rotate_zyx_bang
	sub r3, r3, r10
.Lgk230_303:
	ldr r12, =__gk_symoff_matrix_rotate_zyx_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_304:
	ldr r3, =gkfn_matrix_rotate_xyz_bang
	sub r3, r3, r10
.Lgk230_305:
	ldr r12, =__gk_symoff_matrix_rotate_xyz_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_306:
	ldr r3, =gkfn_matrix_rotate_zxy_bang
	sub r3, r3, r10
.Lgk230_307:
	ldr r12, =__gk_symoff_matrix_rotate_zxy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_308:
	ldr r3, =gkfn_matrix_rotate_yxz_bang
	sub r3, r3, r10
.Lgk230_309:
	ldr r12, =__gk_symoff_matrix_rotate_yxz_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_310:
	ldr r3, =gkfn_matrix_rotate_yzx_bang
	sub r3, r3, r10
.Lgk230_311:
	ldr r12, =__gk_symoff_matrix_rotate_yzx_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_312:
	ldr r3, =gkfn_matrix_rotate_yxy_bang
	sub r3, r3, r10
.Lgk230_313:
	ldr r12, =__gk_symoff_matrix_rotate_yxy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_314:
	ldr r3, =gkfn_matrix_rotate_yx_bang
	sub r3, r3, r10
.Lgk230_315:
	ldr r12, =__gk_symoff_matrix_rotate_yx_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_316:
	ldr r3, =gkfn_matrix_axis_sin_cos_vu_bang
	sub r3, r3, r10
.Lgk230_317:
	ldr r12, =__gk_symoff_matrix_axis_sin_cos_vu_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_318:
	ldr r3, =gkfn_matrix_axis_angle_bang
	sub r3, r3, r10
.Lgk230_319:
	ldr r12, =__gk_symoff_matrix_axis_angle_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_320:
	ldr r3, =gkfn_matrix_lerp_bang
	sub r3, r3, r10
.Lgk230_321:
	ldr r12, =__gk_symoff_matrix_lerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_322:
	ldr r3, =gkfn_matrix_3x3_determinant
	sub r3, r3, r10
.Lgk230_323:
	ldr r12, =__gk_symoff_matrix_3x3_determinant
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_324:
	ldr r3, =gkfn_matrix3_determinant
	sub r3, r3, r10
.Lgk230_325:
	ldr r12, =__gk_symoff_matrix3_determinant
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_326:
	ldr r3, =gkfn_matrix_3x3_inverse_bang
	sub r3, r3, r10
.Lgk230_327:
	ldr r12, =__gk_symoff_matrix_3x3_inverse_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_328:
	ldr r3, =gkfn_matrix_3x3_inverse_transpose_bang
	sub r3, r3, r10
.Lgk230_329:
	ldr r12, =__gk_symoff_matrix_3x3_inverse_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_330:
	ldr r3, =gkfn_matrix3_inverse_transpose_bang
	sub r3, r3, r10
.Lgk230_331:
	ldr r12, =__gk_symoff_matrix3_inverse_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_332:
	ldr r3, =gkfn_matrix_4x4_determinant
	sub r3, r3, r10
.Lgk230_333:
	ldr r12, =__gk_symoff_matrix_4x4_determinant
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_334:
	ldr r3, =gkfn_matrix_4x4_inverse_transpose_bang
	sub r3, r3, r10
.Lgk230_335:
	ldr r12, =__gk_symoff_matrix_4x4_inverse_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_336:
	ldr r3, =gkfn_matrix_y_angle
	sub r3, r3, r10
.Lgk230_337:
	ldr r12, =__gk_symoff_matrix_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_338:
	ldr r3, =gkfn_quaternion_axis_angle_bang
	sub r3, r3, r10
.Lgk230_339:
	ldr r12, =__gk_symoff_quaternion_axis_angle_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_340:
	ldr r3, =gkfn_quaternion_vector_angle_bang
	sub r3, r3, r10
.Lgk230_341:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_342:
	ldr r3, =gkfn_vector_angle_lt_quaternion_bang
	sub r3, r3, r10
.Lgk230_343:
	ldr r12, =__gk_symoff_vector_angle_lt_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_344:
	ldr r3, =gkfn_quaternion_zero_bang
	sub r3, r3, r10
.Lgk230_345:
	ldr r12, =__gk_symoff_quaternion_zero_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_346:
	ldr r3, =gkfn_quaternion_identity_bang
	sub r3, r3, r10
.Lgk230_347:
	ldr r12, =__gk_symoff_quaternion_identity_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_348:
	ldr r3, =gkfn_quaternion_i_bang
	sub r3, r3, r10
.Lgk230_349:
	ldr r12, =__gk_symoff_quaternion_i_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_350:
	ldr r3, =gkfn_quaternion_j_bang
	sub r3, r3, r10
.Lgk230_351:
	ldr r12, =__gk_symoff_quaternion_j_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_352:
	ldr r3, =gkfn_quaternion_k_bang
	sub r3, r3, r10
.Lgk230_353:
	ldr r12, =__gk_symoff_quaternion_k_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_354:
	ldr r3, =gkfn_quaternion_copy_bang
	sub r3, r3, r10
.Lgk230_355:
	ldr r12, =__gk_symoff_quaternion_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_356:
	ldr r3, =gkfn_quaternion_set_bang
	sub r3, r3, r10
.Lgk230_357:
	ldr r12, =__gk_symoff_quaternion_set_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_358:
	ldr r3, =gkfn_quaternion_plus_bang
	sub r3, r3, r10
.Lgk230_359:
	ldr r12, =__gk_symoff_quaternion_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_360:
	ldr r3, =gkfn_quaternion__bang
	sub r3, r3, r10
.Lgk230_361:
	ldr r12, =__gk_symoff_quaternion__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_362:
	ldr r3, =gkfn_quaternion_negate_bang
	sub r3, r3, r10
.Lgk230_363:
	ldr r12, =__gk_symoff_quaternion_negate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_364:
	ldr r3, =gkfn_quaternion_conjugate_bang
	sub r3, r3, r10
.Lgk230_365:
	ldr r12, =__gk_symoff_quaternion_conjugate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_366:
	ldr r3, =gkfn_quaternion_float_star_bang
	sub r3, r3, r10
.Lgk230_367:
	ldr r12, =__gk_symoff_quaternion_float_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_368:
	ldr r3, =gkfn_quaternion_float_sl_bang
	sub r3, r3, r10
.Lgk230_369:
	ldr r12, =__gk_symoff_quaternion_float_sl_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_370:
	ldr r3, =gkfn_quaternion_norm2
	sub r3, r3, r10
.Lgk230_371:
	ldr r12, =__gk_symoff_quaternion_norm2
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_372:
	ldr r3, =gkfn_quaternion_norm
	sub r3, r3, r10
.Lgk230_373:
	ldr r12, =__gk_symoff_quaternion_norm
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_374:
	ldr r3, =gkfn_quaternion_normalize_bang
	sub r3, r3, r10
.Lgk230_375:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_376:
	ldr r3, =gkfn_quaternion_inverse_bang
	sub r3, r3, r10
.Lgk230_377:
	ldr r12, =__gk_symoff_quaternion_inverse_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_378:
	ldr r3, =gkfn_quaternion_dot
	sub r3, r3, r10
.Lgk230_379:
	ldr r12, =__gk_symoff_quaternion_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_380:
	ldr r3, =gkfn_quaternion_right_mult_matrix_bang
	sub r3, r3, r10
.Lgk230_381:
	ldr r12, =__gk_symoff_quaternion_right_mult_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_382:
	ldr r3, =gkfn_quaternion_left_mult_matrix_bang
	sub r3, r3, r10
.Lgk230_383:
	ldr r12, =__gk_symoff_quaternion_left_mult_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_384:
	ldr r3, =gkfn_quaternion__gtmatrix
	sub r3, r3, r10
.Lgk230_385:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_386:
	ldr r3, =gkfn_matrix__gtquaternion
	sub r3, r3, r10
.Lgk230_387:
	ldr r12, =__gk_symoff_matrix__gtquaternion
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_388:
	ldr r3, =gkfn_matrix_with_scale__gtquaternion
	sub r3, r3, r10
.Lgk230_389:
	ldr r12, =__gk_symoff_matrix_with_scale__gtquaternion
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_390:
	ldr r3, =gkfn_quaternion_vector_len
	sub r3, r3, r10
.Lgk230_391:
	ldr r12, =__gk_symoff_quaternion_vector_len
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_392:
	ldr r3, =gkfn_quaternion_log_bang
	sub r3, r3, r10
.Lgk230_393:
	ldr r12, =__gk_symoff_quaternion_log_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_394:
	ldr r3, =gkfn_quaternion_exp_bang
	sub r3, r3, r10
.Lgk230_395:
	ldr r12, =__gk_symoff_quaternion_exp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_396:
	ldr r3, =gkfn_quaternion_slerp_bang
	sub r3, r3, r10
.Lgk230_397:
	ldr r12, =__gk_symoff_quaternion_slerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_398:
	ldr r3, =gkfn_quaternion_pseudo_slerp_bang
	sub r3, r3, r10
.Lgk230_399:
	ldr r12, =__gk_symoff_quaternion_pseudo_slerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_400:
	ldr r3, =gkfn_quaternion_zxy_bang
	sub r3, r3, r10
.Lgk230_401:
	ldr r12, =__gk_symoff_quaternion_zxy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_402:
	ldr r3, =gkfn_vector_x_quaternion_bang
	sub r3, r3, r10
.Lgk230_403:
	ldr r12, =__gk_symoff_vector_x_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_404:
	ldr r3, =gkfn_vector_y_quaternion_bang
	sub r3, r3, r10
.Lgk230_405:
	ldr r12, =__gk_symoff_vector_y_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_406:
	ldr r3, =gkfn_vector_z_quaternion_bang
	sub r3, r3, r10
.Lgk230_407:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_408:
	ldr r3, =gkfn_quaternion_y_angle
	sub r3, r3, r10
.Lgk230_409:
	ldr r12, =__gk_symoff_quaternion_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_410:
	ldr r3, =gkfn_quaternion_vector_y_angle
	sub r3, r3, r10
.Lgk230_411:
	ldr r12, =__gk_symoff_quaternion_vector_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_412:
	ldr r3, =gkfn_quaternion_rotate_local_x_bang
	sub r3, r3, r10
.Lgk230_413:
	ldr r12, =__gk_symoff_quaternion_rotate_local_x_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_414:
	ldr r3, =gkfn_quaternion_rotate_local_y_bang
	sub r3, r3, r10
.Lgk230_415:
	ldr r12, =__gk_symoff_quaternion_rotate_local_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_416:
	ldr r3, =gkfn_quaternion_rotate_local_z_bang
	sub r3, r3, r10
.Lgk230_417:
	ldr r12, =__gk_symoff_quaternion_rotate_local_z_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_418:
	ldr r3, =gkfn_quaternion_rotate_y_bang
	sub r3, r3, r10
.Lgk230_419:
	ldr r12, =__gk_symoff_quaternion_rotate_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_420:
	ldr r3, =gkfn_quaternion_rotate_x_bang
	sub r3, r3, r10
.Lgk230_421:
	ldr r12, =__gk_symoff_quaternion_rotate_x_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_422:
	ldr r3, =gkfn_quaternion_rotate_z_bang
	sub r3, r3, r10
.Lgk230_423:
	ldr r12, =__gk_symoff_quaternion_rotate_z_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_424:
	ldr r3, =gkfn_quaternion_delta_y
	sub r3, r3, r10
.Lgk230_425:
	ldr r12, =__gk_symoff_quaternion_delta_y
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_426:
	ldr r3, =gkfn_quaternion_rotate_y_to_vector_bang
	sub r3, r3, r10
.Lgk230_427:
	ldr r12, =__gk_symoff_quaternion_rotate_y_to_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_428:
	ldr r3, =gkfn_vector_rotate_y_bang
	sub r3, r3, r10
.Lgk230_429:
	ldr r12, =__gk_symoff_vector_rotate_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_430:
	ldr r3, =gkfn_vector_y_angle
	sub r3, r3, r10
.Lgk230_431:
	ldr r12, =__gk_symoff_vector_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_432:
	ldr r3, =gkfn_vector_x_angle
	sub r3, r3, r10
.Lgk230_433:
	ldr r12, =__gk_symoff_vector_x_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_434:
	ldr r3, =gkfn_quaterion_lt_rotate_y_vector
	sub r3, r3, r10
.Lgk230_435:
	ldr r12, =__gk_symoff_quaterion_lt_rotate_y_vector
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_436:
	ldr r3, =gkfn_quaternion_xz_angle
	sub r3, r3, r10
.Lgk230_437:
	ldr r12, =__gk_symoff_quaternion_xz_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_438:
	ldr r3, =gkfn_radmod
	sub r3, r3, r10
.Lgk230_439:
	ldr r12, =__gk_symoff_radmod
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_440:
	ldr r3, =gkfn_deg_
	sub r3, r3, r10
.Lgk230_441:
	ldr r12, =__gk_symoff_deg_
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_442:
	ldr r3, =gkfn_deg_diff
	sub r3, r3, r10
.Lgk230_443:
	ldr r12, =__gk_symoff_deg_diff
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_444:
	ldr r3, =gkfn_deg_seek_smooth
	sub r3, r3, r10
.Lgk230_445:
	ldr r12, =__gk_symoff_deg_seek_smooth
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_446:
	ldr r3, =gkfn_deg_lerp_clamp
	sub r3, r3, r10
.Lgk230_447:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_448:
	ldr r3, =0xc460
.Lgk230_449:
	ldr r12, =__gk_symoff_binary_table
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_450:
	ldr r3, =0xc4f0
.Lgk230_451:
	ldr r12, =__gk_symoff_sincos_table
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_452:
	ldr r3, =gkfn_sin
	sub r3, r3, r10
.Lgk230_453:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_454:
	ldr r3, =gkfn_sin_rad
	sub r3, r3, r10
.Lgk230_455:
	ldr r12, =__gk_symoff_sin_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_456:
	ldr r3, =0xc580
.Lgk230_457:
	ldr r12, =__gk_symoff__starsin_poly_vec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_458:
	ldr r3, =0xc590
.Lgk230_459:
	ldr r12, =__gk_symoff__starsin_poly_vec2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_460:
	ldr r3, =gkfn_vector_sin_rad_bang
	sub r3, r3, r10
.Lgk230_461:
	ldr r12, =__gk_symoff_vector_sin_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_462:
	ldr r3, =gkfn_cos_rad
	sub r3, r3, r10
.Lgk230_463:
	ldr r12, =__gk_symoff_cos_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_464:
	ldr r3, =0xc5a0
.Lgk230_465:
	ldr r12, =__gk_symoff__starcos_poly_vec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_466:
	ldr r3, =gkfn_vector_cos_rad_bang
	sub r3, r3, r10
.Lgk230_467:
	ldr r12, =__gk_symoff_vector_cos_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_468:
	ldr r3, =gkfn_vector_sincos_rad_bang
	sub r3, r3, r10
.Lgk230_469:
	ldr r12, =__gk_symoff_vector_sincos_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_470:
	ldr r3, =gkfn_sincos_rad_bang
	sub r3, r3, r10
.Lgk230_471:
	ldr r12, =__gk_symoff_sincos_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_472:
	ldr r3, =gkfn_sincos_bang
	sub r3, r3, r10
.Lgk230_473:
	ldr r12, =__gk_symoff_sincos_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_474:
	ldr r3, =gkfn_vector_sincos_bang
	sub r3, r3, r10
.Lgk230_475:
	ldr r12, =__gk_symoff_vector_sincos_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_476:
	ldr r3, =gkfn_tan_rad
	sub r3, r3, r10
.Lgk230_477:
	ldr r12, =__gk_symoff_tan_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_478:
	ldr r3, =gkfn_cos
	sub r3, r3, r10
.Lgk230_479:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_480:
	ldr r3, =gkfn_tan
	sub r3, r3, r10
.Lgk230_481:
	ldr r12, =__gk_symoff_tan
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_482:
	ldr r3, =gkfn_atan0
	sub r3, r3, r10
.Lgk230_483:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_484:
	ldr r3, =gkfn_atan_series_rad
	sub r3, r3, r10
.Lgk230_485:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_486:
	ldr r3, =gkfn_atan_rad
	sub r3, r3, r10
.Lgk230_487:
	ldr r12, =__gk_symoff_atan_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_488:
	ldr r3, =gkfn_sign
	sub r3, r3, r10
.Lgk230_489:
	ldr r12, =__gk_symoff_sign
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_490:
	ldr r3, =gkfn_atan2_rad
	sub r3, r3, r10
	b .Lgkpool_6
	.ltorg
.Lgkpool_6:
.Lgk230_491:
	ldr r12, =__gk_symoff_atan2_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_492:
	ldr r3, =0xc5d0
.Lgk230_493:
	ldr r12, =__gk_symoff_exp_slead
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_494:
	ldr r3, =0xc650
.Lgk230_495:
	ldr r12, =__gk_symoff_exp_strail
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_496:
	ldr r3, =gkfn_exp
	sub r3, r3, r10
.Lgk230_497:
	ldr r12, =__gk_symoff_exp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_498:
	ldr r3, =gkfn_atan
	sub r3, r3, r10
.Lgk230_499:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_500:
	ldr r3, =gkfn_asin
	sub r3, r3, r10
.Lgk230_501:
	ldr r12, =__gk_symoff_asin
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_502:
	ldr r3, =gkfn_acos
	sub r3, r3, r10
.Lgk230_503:
	ldr r12, =__gk_symoff_acos
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_504:
	ldr r3, =gkfn_acos_rad
	sub r3, r3, r10
.Lgk230_505:
	ldr r12, =__gk_symoff_acos_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_506:
	ldr r3, =gkfn_sinerp
	sub r3, r3, r10
.Lgk230_507:
	ldr r12, =__gk_symoff_sinerp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_508:
	ldr r3, =gkfn_sinerp_clamp
	sub r3, r3, r10
.Lgk230_509:
	ldr r12, =__gk_symoff_sinerp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_510:
	ldr r3, =gkfn_coserp
	sub r3, r3, r10
.Lgk230_511:
	ldr r12, =__gk_symoff_coserp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_512:
	ldr r3, =gkfn_coserp_clamp
	sub r3, r3, r10
.Lgk230_513:
	ldr r12, =__gk_symoff_coserp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_514:
	ldr r3, =gkfn_coserp180
	sub r3, r3, r10
.Lgk230_515:
	ldr r12, =__gk_symoff_coserp180
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_516:
	ldr r3, =gkfn_coserp180_clamp
	sub r3, r3, r10
.Lgk230_517:
	ldr r12, =__gk_symoff_coserp180_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk230_518:
	ldr r0, =gkfn_ease_in_out
	sub r0, r0, r10
.Lgk230_519:
	ldr r12, =__gk_symoff_ease_in_out
	add r12, r12, r11
	str r0, [r10, r12]
.Lgk230_520:
.Lgk230_521:
.Lgk230_522:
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
	.global gk_static_3
gk_static_3:
	.word 0x0
	.balign 16
	.global gk_static_4
gk_static_4:
	.word 0x0
	.balign 16
	.global gk_static_5
gk_static_5:
	.word 0x3f800000
	.balign 16
	.global gk_static_6
gk_static_6:
	.word 0x0
	.balign 16
	.global gk_static_7
gk_static_7:
	.word 0x3f800000
	.balign 16
	.global gk_static_8
gk_static_8:
	.word 0x0
	.balign 16
	.global gk_static_9
gk_static_9:
	.word 0x3f800000
	.balign 16
	.global gk_static_10
gk_static_10:
	.word 0x3f800000
	.balign 16
	.global gk_static_11
gk_static_11:
	.word 0x3fb58402
	.balign 16
	.global gk_static_12
gk_static_12:
	.word 0x3f800000
	.balign 16
	.global gk_static_13
gk_static_13:
	.word 0x3f800000
	.balign 16
	.global gk_static_14
gk_static_14:
	.word 0xbf800000
	.balign 16
	.global gk_static_15
gk_static_15:
	.word 0x0
	.balign 16
	.global gk_static_16
gk_static_16:
	.word 0x3f800000
	.balign 16
	.global gk_static_17
gk_static_17:
	.word 0x0
	.balign 16
	.global gk_static_18
gk_static_18:
	.word 0x0
	.balign 16
	.global gk_static_19
gk_static_19:
	.word 0x0
	.balign 16
	.global gk_static_20
gk_static_20:
	.word 0x0
	.balign 16
	.global gk_static_21
gk_static_21:
	.word 0x0
	.balign 16
	.global gk_static_22
gk_static_22:
	.word 0x0
	.balign 16
	.global gk_static_23
gk_static_23:
	.word 0x0
	.balign 16
	.global gk_static_24
gk_static_24:
	.word 0x0
	.balign 16
	.global gk_static_25
gk_static_25:
	.word 0x0
	.balign 16
	.global gk_static_26
gk_static_26:
	.word 0x0
	.balign 16
	.global gk_static_27
gk_static_27:
	.word 0x0
	.balign 16
	.global gk_static_28
gk_static_28:
	.word 0x0
	.balign 16
	.global gk_static_29
gk_static_29:
	.word 0x0
	.balign 16
	.global gk_static_30
gk_static_30:
	.word 0x0
	.balign 16
	.global gk_static_31
gk_static_31:
	.word 0x0
	.balign 16
	.global gk_static_32
gk_static_32:
	.word 0x0
	.balign 16
	.global gk_static_33
gk_static_33:
	.word 0x3f800000
	.balign 16
	.global gk_static_34
gk_static_34:
	.word 0x3f800000
	.balign 16
	.global gk_static_35
gk_static_35:
	.word 0x3f800000
	.balign 16
	.global gk_static_36
gk_static_36:
	.word 0x3f800000
	.balign 16
	.global gk_static_37
gk_static_37:
	.word 0x3f800000
	.balign 16
	.global gk_static_38
gk_static_38:
	.word 0x3f800000
	.balign 16
	.global gk_static_39
gk_static_39:
	.word 0x3f800000
	.balign 16
	.global gk_static_40
gk_static_40:
	.word 0x3f800000
	.balign 16
	.global gk_static_41
gk_static_41:
	.word 0x3f800000
	.balign 16
	.global gk_static_42
gk_static_42:
	.word 0x3f800000
	.balign 16
	.global gk_static_43
gk_static_43:
	.word 0x0
	.balign 16
	.global gk_static_44
gk_static_44:
	.word 0x0
	.balign 16
	.global gk_static_45
gk_static_45:
	.word 0x0
	.balign 16
	.global gk_static_46
gk_static_46:
	.word 0x0
	.balign 16
	.global gk_static_47
gk_static_47:
	.word 0x3f800000
	.balign 16
	.global gk_static_48
gk_static_48:
	.word 0x0
	.balign 16
	.global gk_static_49
gk_static_49:
	.word 0x0
	.balign 16
	.global gk_static_50
gk_static_50:
	.word 0x0
	.balign 16
	.global gk_static_51
gk_static_51:
	.word 0x0
	.balign 16
	.global gk_static_52
gk_static_52:
	.word 0x0
	.balign 16
	.global gk_static_53
gk_static_53:
	.word 0x0
	.balign 16
	.global gk_static_54
gk_static_54:
	.word 0x0
	.balign 16
	.global gk_static_55
gk_static_55:
	.word 0x0
	.balign 16
	.global gk_static_56
gk_static_56:
	.word 0x0
	.balign 16
	.global gk_static_57
gk_static_57:
	.word 0x0
	.balign 16
	.global gk_static_58
gk_static_58:
	.word 0x0
	.balign 16
	.global gk_static_59
gk_static_59:
	.word 0x0
	.balign 16
	.global gk_static_60
gk_static_60:
	.word 0x0
	.balign 16
	.global gk_static_61
gk_static_61:
	.word 0x0
	.balign 16
	.global gk_static_62
gk_static_62:
	.word 0x0
	.balign 16
	.global gk_static_63
gk_static_63:
	.word 0x0
	.balign 16
	.global gk_static_64
gk_static_64:
	.word 0x0
	.balign 16
	.global gk_static_65
gk_static_65:
	.word 0x0
	.balign 16
	.global gk_static_66
gk_static_66:
	.word 0x0
	.balign 16
	.global gk_static_67
gk_static_67:
	.word 0x0
	.balign 16
	.global gk_static_68
gk_static_68:
	.word 0x3f800000
	.balign 16
	.global gk_static_69
gk_static_69:
	.word 0x0
	.balign 16
	.global gk_static_70
gk_static_70:
	.word 0x3f800000
	.balign 16
	.global gk_static_71
gk_static_71:
	.word 0x0
	.balign 16
	.global gk_static_72
gk_static_72:
	.word 0x3f800000
	.balign 16
	.global gk_static_73
gk_static_73:
	.word 0x3f800000
	.balign 16
	.global gk_static_74
gk_static_74:
	.word 0xbf800000
	.balign 16
	.global gk_static_75
gk_static_75:
	.word 0x3f800000
	.balign 16
	.global gk_static_76
gk_static_76:
	.word 0xbf800000
	.balign 16
	.global gk_static_77
gk_static_77:
	.word 0x3f800000
	.balign 16
	.global gk_static_78
gk_static_78:
	.word 0xbf800000
	.balign 16
	.global gk_static_79
gk_static_79:
	.word 0x3f800000
	.balign 16
	.global gk_static_80
gk_static_80:
	.word 0x3f800000
	.balign 16
	.global gk_static_81
gk_static_81:
	.word 0x0
	.balign 16
	.global gk_static_82
gk_static_82:
	.word 0x3f800000
	.balign 16
	.global gk_static_83
gk_static_83:
	.word 0x3f800000
	.balign 16
	.global gk_static_84
gk_static_84:
	.word 0x3f800000
	.balign 16
	.global gk_static_85
gk_static_85:
	.word 0x3f800000
	.balign 16
	.global gk_static_86
gk_static_86:
	.word 0x3f800000
	.balign 16
	.global gk_static_87
gk_static_87:
	.word 0x0
	.balign 16
	.global gk_static_88
gk_static_88:
	.word 0x3f800000
	.balign 16
	.global gk_static_89
gk_static_89:
	.word 0x0
	.balign 16
	.global gk_static_90
gk_static_90:
	.word 0x3f800000
	.balign 16
	.global gk_static_91
gk_static_91:
	.word 0x0
	.balign 16
	.global gk_static_92
gk_static_92:
	.word 0x3f800000
	.balign 16
	.global gk_static_93
gk_static_93:
	.word 0x3f800000
	.balign 16
	.global gk_static_94
gk_static_94:
	.word 0x0
	.balign 16
	.global gk_static_95
gk_static_95:
	.word 0x3f800000
	.balign 16
	.global gk_static_96
gk_static_96:
	.word 0x0
	.balign 16
	.global gk_static_97
gk_static_97:
	.word 0x3f800000
	.balign 16
	.global gk_static_98
gk_static_98:
	.word 0x3f800000
	.balign 16
	.global gk_static_99
gk_static_99:
	.word 0x0
	.balign 16
	.global gk_static_100
gk_static_100:
	.word 0x3f800000
	.balign 16
	.global gk_static_101
gk_static_101:
	.word 0x3f800000
	.balign 16
	.global gk_static_102
gk_static_102:
	.word 0x3f800000
	.balign 16
	.global gk_static_103
gk_static_103:
	.word 0x0
	.balign 16
	.global gk_static_104
gk_static_104:
	.word 0x0
	.balign 16
	.global gk_static_105
gk_static_105:
	.word 0x0
	.balign 16
	.global gk_static_106
gk_static_106:
	.word 0x0
	.balign 16
	.global gk_static_107
gk_static_107:
	.word 0x0
	.balign 16
	.global gk_static_108
gk_static_108:
	.word 0x0
	.balign 16
	.global gk_static_109
gk_static_109:
	.word 0x0
	.balign 16
	.global gk_static_110
gk_static_110:
	.word 0x0
	.balign 16
	.global gk_static_111
gk_static_111:
	.word 0x3f800000
	.balign 16
	.global gk_static_112
gk_static_112:
	.word 0x0
	.balign 16
	.global gk_static_113
gk_static_113:
	.word 0x0
	.balign 16
	.global gk_static_114
gk_static_114:
	.word 0x0
	.balign 16
	.global gk_static_115
gk_static_115:
	.word 0x0
	.balign 16
	.global gk_static_116
gk_static_116:
	.word 0x0
	.balign 16
	.global gk_static_117
gk_static_117:
	.word 0x0
	.balign 16
	.global gk_static_118
gk_static_118:
	.word 0x0
	.balign 16
	.global gk_static_119
gk_static_119:
	.word 0x0
	.balign 16
	.global gk_static_120
gk_static_120:
	.word 0x0
	.balign 16
	.global gk_static_121
gk_static_121:
	.word 0x0
	.balign 16
	.global gk_static_122
gk_static_122:
	.word 0x0
	.balign 16
	.global gk_static_123
gk_static_123:
	.word 0x0
	.balign 16
	.global gk_static_124
gk_static_124:
	.word 0x0
	.balign 16
	.global gk_static_125
gk_static_125:
	.word 0x0
	.balign 16
	.global gk_static_126
gk_static_126:
	.word 0x0
	.balign 16
	.global gk_static_127
gk_static_127:
	.word 0x0
	.balign 16
	.global gk_static_128
gk_static_128:
	.word 0x0
	.balign 16
	.global gk_static_129
gk_static_129:
	.word 0x0
	.balign 16
	.global gk_static_130
gk_static_130:
	.word 0x0
	.balign 16
	.global gk_static_131
gk_static_131:
	.word 0x0
	.balign 16
	.global gk_static_132
gk_static_132:
	.word 0x0
	.balign 16
	.global gk_static_133
gk_static_133:
	.word 0x0
	.balign 16
	.global gk_static_134
gk_static_134:
	.word 0x0
	.balign 16
	.global gk_static_135
gk_static_135:
	.word 0x0
	.balign 16
	.global gk_static_136
gk_static_136:
	.word 0x0
	.balign 16
	.global gk_static_137
gk_static_137:
	.word 0x0
	.balign 16
	.global gk_static_138
gk_static_138:
	.word 0x0
	.balign 16
	.global gk_static_139
gk_static_139:
	.word 0x0
	.balign 16
	.global gk_static_140
gk_static_140:
	.word 0x0
	.balign 16
	.global gk_static_141
gk_static_141:
	.word 0x0
	.balign 16
	.global gk_static_142
gk_static_142:
	.word 0x0
	.balign 16
	.global gk_static_143
gk_static_143:
	.word 0x0
	.balign 16
	.global gk_static_144
gk_static_144:
	.word 0x0
	.balign 16
	.global gk_static_145
gk_static_145:
	.word 0x0
	.balign 16
	.global gk_static_146
gk_static_146:
	.word 0x0
	.balign 16
	.global gk_static_147
gk_static_147:
	.word 0x0
	.balign 16
	.global gk_static_148
gk_static_148:
	.word 0x0
	.balign 16
	.global gk_static_149
gk_static_149:
	.word 0x0
	.balign 16
	.global gk_static_150
gk_static_150:
	.word 0x0
	.balign 16
	.global gk_static_151
gk_static_151:
	.word 0x0
	.balign 16
	.global gk_static_152
gk_static_152:
	.word 0x0
	.balign 16
	.global gk_static_153
gk_static_153:
	.word 0x0
	.balign 16
	.global gk_static_154
gk_static_154:
	.word 0x3f000000
	.balign 16
	.global gk_static_155
gk_static_155:
	.word 0x3f000000
	.balign 16
	.global gk_static_156
gk_static_156:
	.word 0x3f800000
	.balign 16
	.global gk_static_157
gk_static_157:
	.word 0x3f800000
	.balign 16
	.global gk_static_158
gk_static_158:
	.word 0x0
	.balign 16
	.global gk_static_159
gk_static_159:
	.word 0x0
	.balign 16
	.global gk_static_160
gk_static_160:
	.word 0x40000000
	.balign 16
	.global gk_static_161
gk_static_161:
	.word 0x3f800000
	.balign 16
	.global gk_static_162
gk_static_162:
	.word 0x3f800000
	.balign 16
	.global gk_static_163
gk_static_163:
	.word 0x3f800000
	.balign 16
	.global gk_static_164
gk_static_164:
	.word 0x3f800000
	.balign 16
	.global gk_static_165
gk_static_165:
	.word 0x3f800000
	.balign 16
	.global gk_static_166
gk_static_166:
	.word 0x0
	.balign 16
	.global gk_static_167
gk_static_167:
	.word 0x0
	.balign 16
	.global gk_static_168
gk_static_168:
	.word 0x0
	.balign 16
	.global gk_static_169
gk_static_169:
	.word 0x0
	.balign 16
	.global gk_static_170
gk_static_170:
	.word 0x0
	.balign 16
	.global gk_static_171
gk_static_171:
	.word 0x0
	.balign 16
	.global gk_static_172
gk_static_172:
	.word 0x0
	.balign 16
	.global gk_static_173
gk_static_173:
	.word 0x0
	.balign 16
	.global gk_static_174
gk_static_174:
	.word 0x0
	.balign 16
	.global gk_static_175
gk_static_175:
	.word 0x0
	.balign 16
	.global gk_static_176
gk_static_176:
	.word 0x0
	.balign 16
	.global gk_static_177
gk_static_177:
	.word 0x0
	.balign 16
	.global gk_static_178
gk_static_178:
	.word 0x0
	.balign 16
	.global gk_static_179
gk_static_179:
	.word 0x0
	.balign 16
	.global gk_static_180
gk_static_180:
	.word 0x0
	.balign 16
	.global gk_static_181
gk_static_181:
	.word 0x3f800000
	.balign 16
	.global gk_static_182
gk_static_182:
	.word 0x3f800000
	.balign 16
	.global gk_static_183
gk_static_183:
	.word 0x0
	.balign 16
	.global gk_static_184
gk_static_184:
	.word 0x3f800000
	.balign 16
	.global gk_static_185
gk_static_185:
	.word 0x3f000000
	.balign 16
	.global gk_static_186
gk_static_186:
	.word 0x3f000000
	.balign 16
	.global gk_static_187
gk_static_187:
	.word 0x0
	.balign 16
	.global gk_static_188
gk_static_188:
	.word 0x3f800000
	.balign 16
	.global gk_static_189
gk_static_189:
	.word 0x3f800000
	.balign 16
	.global gk_static_190
gk_static_190:
	.word 0x0
	.balign 16
	.global gk_static_191
gk_static_191:
	.word 0x3f800000
	.balign 16
	.global gk_static_192
gk_static_192:
	.word 0x3f000000
	.balign 16
	.global gk_static_193
gk_static_193:
	.word 0x0
	.balign 16
	.global gk_static_194
gk_static_194:
	.word 0x3f000000
	.balign 16
	.global gk_static_195
gk_static_195:
	.word 0x0
	.balign 16
	.global gk_static_196
gk_static_196:
	.word 0x3f800000
	.balign 16
	.global gk_static_197
gk_static_197:
	.word 0x0
	.balign 16
	.global gk_static_198
gk_static_198:
	.word 0x0
	.balign 16
	.global gk_static_199
gk_static_199:
	.word 0x3f800000
	.balign 16
	.global gk_static_200
gk_static_200:
	.word 0x0
	.balign 16
	.global gk_static_201
gk_static_201:
	.word 0x0
	.balign 16
	.global gk_static_202
gk_static_202:
	.word 0x3f800000
	.balign 16
	.global gk_static_203
gk_static_203:
	.word 0x0
	.balign 16
	.global gk_static_204
gk_static_204:
	.word 0x0
	.balign 16
	.global gk_static_205
gk_static_205:
	.word 0x3f800000
	.balign 16
	.global gk_static_206
gk_static_206:
	.word 0x0
	.balign 16
	.global gk_static_207
gk_static_207:
	.word 0x0
	.balign 16
	.global gk_static_208
gk_static_208:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_209
gk_static_209:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_210
gk_static_210:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_211
gk_static_211:
	.word 0x0
	.balign 16
	.global gk_static_212
gk_static_212:
	.word 0x0
	.balign 16
	.global gk_static_213
gk_static_213:
	.word 0x0
	.balign 16
	.global gk_static_214
gk_static_214:
	.word 0x0
	.balign 16
	.global gk_static_215
gk_static_215:
	.word 0x0
	.balign 16
	.global gk_static_216
gk_static_216:
	.word 0x3f800000
	.balign 16
	.global gk_static_217
gk_static_217:
	.word 0x0
	.balign 16
	.global gk_static_218
gk_static_218:
	.word 0x3f800000
	.balign 16
	.global gk_static_219
gk_static_219:
	.word 0x0
	.balign 16
	.global gk_static_220
gk_static_220:
	.word 0x0
	.balign 16
	.global gk_static_221
gk_static_221:
	.word 0xbf800000
	.balign 16
	.global gk_static_222
gk_static_222:
	.word 0x3f800000
	.balign 16
	.global gk_static_223
gk_static_223:
	.word 0x38d1b717
	.balign 16
	.global gk_static_224
gk_static_224:
	.word 0x3f800000
	.balign 16
	.global gk_static_225
gk_static_225:
	.word 0x3f800000
	.balign 16
	.global gk_static_226
gk_static_226:
	.word 0x0
	.balign 16
	.global gk_static_227
gk_static_227:
	.word 0x0
	.balign 16
	.global gk_static_228
gk_static_228:
	.word 0x3f800000
	.balign 16
	.global gk_static_229
gk_static_229:
	.word 0x0
	.balign 16
	.global gk_static_230
gk_static_230:
	.word 0x3f800000
	.balign 16
	.global gk_static_231
gk_static_231:
	.word 0x3f800000
	.balign 16
	.global gk_static_232
gk_static_232:
	.word 0x0
	.balign 16
	.global gk_static_233
gk_static_233:
	.word 0x0
	.balign 16
	.global gk_static_234
gk_static_234:
	.word 0xbf800000
	.balign 16
	.global gk_static_235
gk_static_235:
	.word 0x3f800000
	.balign 16
	.global gk_static_236
gk_static_236:
	.word 0x0
	.balign 16
	.global gk_static_237
gk_static_237:
	.word 0x3f800000
	.balign 16
	.global gk_static_238
gk_static_238:
	.word 0x3f800000
	.balign 16
	.global gk_static_239
gk_static_239:
	.word 0x0
	.balign 16
	.global gk_static_240
gk_static_240:
	.word 0x0
	.balign 16
	.global gk_static_241
gk_static_241:
	.word 0x3f800000
	.balign 16
	.global gk_static_242
gk_static_242:
	.word 0x3f800000
	.balign 16
	.global gk_static_243
gk_static_243:
	.word 0x0
	.balign 16
	.global gk_static_244
gk_static_244:
	.word 0x40c90fda
	.balign 16
	.global gk_static_245
gk_static_245:
	.word 0x40c90fda
	.balign 16
	.global gk_static_246
gk_static_246:
	.word 0x40c90fda
	.balign 16
	.global gk_static_247
gk_static_247:
	.word 0x40c90fda
	.balign 16
	.global gk_static_248
gk_static_248:
	.word 0x0
	.balign 16
	.global gk_static_249
gk_static_249:
	.word 0x0
	.balign 16
	.global gk_static_250
gk_static_250:
	.word 0x0
	.balign 16
	.global gk_static_251
gk_static_251:
	.word 0x0
	.balign 16
	.global gk_static_252
gk_static_252:
	.word 0x3f800000
	.balign 16
	.global gk_static_253
gk_static_253:
	.word 0x38c90fda
	.balign 16
	.global gk_static_254
gk_static_254:
	.word 0x3f7fffde
	.balign 16
	.global gk_static_255
gk_static_255:
	.word 0xbe2aa8f5
	.balign 16
	.global gk_static_256
gk_static_256:
	.word 0x3c086bf6
	.balign 16
	.global gk_static_257
gk_static_257:
	.word 0xb94d2072
	.balign 16
	.global gk_static_258
gk_static_258:
	.word 0x361aa27f
	.balign 16
	.global gk_static_259
gk_static_259:
	.word 0x3f800000
	.balign 16
	.global gk_static_260
gk_static_260:
	.word 0x0
	.balign 16
	.global gk_static_261
gk_static_261:
	.word 0x46800000
	.balign 16
	.global gk_static_262
gk_static_262:
	.word 0x0
	.balign 16
	.global gk_static_263
gk_static_263:
	.word 0x0
	.balign 16
	.global gk_static_264
gk_static_264:
	.word 0xbf800000
	.balign 16
	.global gk_static_265
gk_static_265:
	.word 0x3f800000
	.balign 16
	.global gk_static_266
gk_static_266:
	.word 0x0
	.balign 16
	.global gk_static_267
gk_static_267:
	.word 0x0
	.balign 16
	.global gk_static_268
gk_static_268:
	.word 0x3f800000
	.balign 16
	.global gk_static_269
gk_static_269:
	.word 0x0
	.balign 16
	.global gk_static_270
gk_static_270:
	.word 0xbf800000
	.balign 16
	.global gk_static_271
gk_static_271:
	.word 0x0
	.balign 16
	.global gk_static_272
gk_static_272:
	.word 0x0
	.balign 16
	.global gk_static_273
gk_static_273:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_274
gk_static_274:
	.word 0x0
	.balign 16
	.global gk_static_275
gk_static_275:
	.word 0x0
	.balign 16
	.global gk_static_276
gk_static_276:
	.word 0x0
	.balign 16
	.global gk_static_277
gk_static_277:
	.word 0xbf800000
	.balign 16
	.global gk_static_278
gk_static_278:
	.word 0x3f800000
	.balign 16
	.global gk_static_279
gk_static_279:
	.word 0x0
	.balign 16
	.global gk_static_280
gk_static_280:
	.word 0x0
	.balign 16
	.global gk_static_281
gk_static_281:
	.word 0x0
	.balign 16
	.global gk_static_282
gk_static_282:
	.word 0x0
	.balign 16
	.global gk_static_283
gk_static_283:
	.word 0xbf800000
	.balign 16
	.global gk_static_284
gk_static_284:
	.word 0x3f800000
	.balign 16
	.global gk_static_285
gk_static_285:
	.word 0x0
	.balign 16
	.global gk_static_286
gk_static_286:
	.word 0x0
	.balign 16
	.global gk_static_287
gk_static_287:
	.word 0x0
	.balign 16
	.global gk_static_288
gk_static_288:
	.word 0x0
	.balign 16
	.global gk_static_289
gk_static_289:
	.word 0x0
	.balign 16
	.global gk_static_290
gk_static_290:
	.word 0xbf800000
	.balign 16
	.global gk_static_291
gk_static_291:
	.word 0x3f800000
	.balign 16
	.global gk_static_292
gk_static_292:
	.word 0x0
	.balign 16
	.global gk_static_293
gk_static_293:
	.word 0x0
	.balign 16
	.global gk_static_294
gk_static_294:
	.word 0xbf800000
	.balign 16
	.global gk_static_295
gk_static_295:
	.word 0x3f800000
	.balign 16
	.global gk_static_296
gk_static_296:
	.word 0x0
	.balign 16
	.global gk_static_297
gk_static_297:
	.word 0x0
	.balign 16
	.global gk_static_298
gk_static_298:
	.word 0x0
	.balign 16
	.global gk_static_299
gk_static_299:
	.word 0x0
	.balign 16
	.global gk_static_300
gk_static_300:
	.word 0x0
	.balign 16
	.global gk_static_301
gk_static_301:
	.word 0x0
	.balign 16
	.global gk_static_302
gk_static_302:
	.word 0x0
	.balign 16
	.global gk_static_303
gk_static_303:
	.word 0x0
	.balign 16
	.global gk_static_304
gk_static_304:
	.word 0xc7000000
	.balign 16
	.global gk_static_305
gk_static_305:
	.word 0x0
	.balign 16
	.global gk_static_306
gk_static_306:
	.word 0x0
	.balign 16
	.global gk_static_307
gk_static_307:
	.word 0x0
	.balign 16
	.global gk_static_308
gk_static_308:
	.word 0x0
	.balign 16
	.global gk_static_309
gk_static_309:
	.word 0x0
	.balign 16
	.global gk_static_310
gk_static_310:
	.word 0x0
	.balign 16
	.global gk_static_311
gk_static_311:
	.word 0x47000000
	.balign 16
	.global gk_static_312
gk_static_312:
	.word 0x0
	.balign 16
	.global gk_static_313
gk_static_313:
	.word 0x0
	.balign 16
	.global gk_static_314
gk_static_314:
	.word 0x0
	.balign 16
	.global gk_static_315
gk_static_315:
	.word 0x0
	.balign 16
	.global gk_static_316
gk_static_316:
	.word 0x3f800000
	.balign 16
	.global gk_static_317
gk_static_317:
	.word 0x467ffffc
	.balign 16
	.global gk_static_318
gk_static_318:
	.word 0x3f800000
	.balign 16
	.global gk_static_319
gk_static_319:
	.word 0x0
	.balign 16
	.global gk_static_320
gk_static_320:
	.word 0x0
	.balign 16
	.global gk_static_321
gk_static_321:
	.word 0x46800000
	.balign 16
	.global gk_static_322
gk_static_322:
	.word 0x0
	.balign 16
	.global gk_static_323
gk_static_323:
	.word 0x2d2febff
	.balign 16
	.global gk_static_324
gk_static_324:
	.word 0x0
	.balign 16
	.global gk_static_325
gk_static_325:
	.word 0x3f800000
	.balign 16
	.global gk_static_326
gk_static_326:
	.word 0x0
	.balign 16
	.global gk_static_327
gk_static_327:
	.word 0x0
	.balign 16
	.global gk_static_328
gk_static_328:
	.word 0x3f800000
	.balign 16
	.global gk_static_329
gk_static_329:
	.word 0x0
	.balign 16
	.global gk_static_330
gk_static_330:
	.word 0x0
	.balign 16
	.global gk_static_331
gk_static_331:
	.word 0x46800000
	.balign 16
	.global gk_static_332
gk_static_332:
	.word 0x0
	.balign 16
	.global gk_static_333
gk_static_333:
	.word 0x3f800000
	.balign 16
	.global gk_static_334
gk_static_334:
	.word 0x3f800000
	.balign 16
	.global gk_static_335
gk_static_335:
	.word 0x46800000
	.balign 16
	.global gk_static_336
gk_static_336:
	.word 0x0
	.balign 16
	.global gk_static_337
gk_static_337:
	.word 0x3f800000
	.balign 16
	.global gk_static_338
gk_static_338:
	.word 0x3f000000
	.balign 16
	.global gk_static_339
gk_static_339:
	.word 0x3f800000
	.balign 16
	.global gk_static_340
gk_static_340:
	.word 0x47000000
	.balign 16
	.global gk_static_341
gk_static_341:
	.word 0x0
	.balign 16
	.global gk_static_342
gk_static_342:
	.word 0x3f800000
	.balign 16
	.global gk_static_343
gk_static_343:
	.word 0x3f800000
	.balign 16
	.global gk_static_344
gk_static_344:
	.word 0x0
	.balign 16
	.global gk_static_345
gk_static_345:
	.word 0x3f000000
	.balign 16
	.global gk_static_346
gk_static_346:
	.word 0x3f000000
	.balign 16
	.global gk_static_347
gk_static_347:
	.word 0x46800000
	.balign 16
	.global gk_static_348
gk_static_348:
	.word 0x46800000
	.balign 16
	.global gk_static_349
gk_static_349:
	.word 0x0
	.balign 16
	.global gk_static_350
gk_static_350:
	.word 0x3f000000
	.balign 16
	.global gk_static_351
gk_static_351:
	.word 0x3f000000
	.balign 16
	.global gk_static_352
gk_static_352:
	.word 0x46800000
	.balign 16
	.global gk_static_353
gk_static_353:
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
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x3f800000
	.word 0x3f800000
	.word 0x3f800000
	.word 0x3f800000
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0xf
	.word 0x79706f43
	.word 0x76206120
	.word 0x6f746365
	.word 0x733372
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0xf
	.word 0x20646441
	.word 0x65762032
	.word 0x726f7463
	.word 0x2e3373
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x16
	.word 0x746c756d
	.word 0x63657620
	.word 0x73726f74
	.word 0x79622033
	.word 0x6f6c6620
	.word 0x7461
	.word 0x0
	.word 0x21
	.word 0x74627553
	.word 0x74636172
	.word 0x76203220
	.word 0x6f746365
	.word 0x3a337372
	.word 0x3d206320
	.word 0x20612820
	.word 0x2962202d
	.word 0x2e
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x20
	.word 0x20
	.word 0x0
	.word 0x3f800000
	.word 0x3f000000
	.word 0x3e800000
	.word 0x3e000000
	.word 0x3d800000
	.word 0x3d000000
	.word 0x3c800000
	.word 0x3c000000
	.word 0x3b800000
	.word 0x3b000000
	.word 0x3a800000
	.word 0x3a000000
	.word 0x39800000
	.word 0x39000000
	.word 0x38800000
	.word 0x38000000
	.word 0x37800000
	.word 0x37000000
	.word 0x36800000
	.word 0x36000000
	.word 0x35800000
	.word 0x35000000
	.word 0x34800000
	.word 0x34000000
	.word 0x33800000
	.word 0x33000000
	.word 0x32800000
	.word 0x32000000
	.word 0x31800000
	.word 0x31000000
	.word 0x30800000
	.word 0x30000000
	.word 0x0
	.word 0x20
	.word 0x20
	.word 0x0
	.word 0x3f490fdb
	.word 0x3eed6338
	.word 0x3e7adbb0
	.word 0x3dfeadd5
	.word 0x3d7faade
	.word 0x3cffeaae
	.word 0x3c7ffaab
	.word 0x3bfffeab
	.word 0x3b7fffab
	.word 0x3affffeb
	.word 0x3a7ffffb
	.word 0x39fffffe
	.word 0x39800000
	.word 0x39000000
	.word 0x38800000
	.word 0x38000000
	.word 0x37800000
	.word 0x37000000
	.word 0x36800000
	.word 0x36000000
	.word 0x35800000
	.word 0x35000000
	.word 0x34800000
	.word 0x34000000
	.word 0x33800000
	.word 0x33000000
	.word 0x32800000
	.word 0x32000000
	.word 0x31800000
	.word 0x31000000
	.word 0x30800000
	.word 0x30000000
	.word 0xbe2aa8f5
	.word 0x3c086bf6
	.word 0xb94d2072
	.word 0x361aa27f
	.word 0x3f7fffde
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0xbefffd62
	.word 0x3d2a7a28
	.word 0xbab2bc31
	.word 0x37a933eb
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x3f800000
	.word 0x3f800000
	.word 0x3f82cd80
	.word 0x3f85aac0
	.word 0x3f889800
	.word 0x3f8b95c0
	.word 0x3f8ea400
	.word 0x3f91c3c0
	.word 0x3f94f4c0
	.word 0x3f9837c0
	.word 0x3f9b8d00
	.word 0x3f9ef500
	.word 0x3fa27040
	.word 0x3fa5fec0
	.word 0x3fa9a140
	.word 0x3fad5800
	.word 0x3fb123c0
	.word 0x3fb504c0
	.word 0x3fb8fb80
	.word 0x3fbd0880
	.word 0x3fc12c40
	.word 0x3fc56700
	.word 0x3fc9b980
	.word 0x3fce2480
	.word 0x3fd2a800
	.word 0x3fd744c0
	.word 0x3fdbfb80
	.word 0x3fe0ccc0
	.word 0x3fe5b900
	.word 0x3feac0c0
	.word 0x3fefe480
	.word 0x3ff52540
	.word 0x3ffa8380
	.word 0x0
	.word 0x35531585
	.word 0x34d9f312
	.word 0x35e8092e
	.word 0x3471f546
	.word 0x36e62d17
	.word 0x361b9d59
	.word 0x36bea3fc
	.word 0x36c14637
	.word 0x36e6e755
	.word 0x36c98247
	.word 0x34c0c312
	.word 0x36354d8b
	.word 0x3655a754
	.word 0x36fba90b
	.word 0x36d6074b
	.word 0x36cccfe7
	.word 0x36bd1d8c
	.word 0x368e7d60
	.word 0x35cca667
	.word 0x36a84554
	.word 0x36f619b9
	.word 0x35c151f8
	.word 0x366c8f89
	.word 0x36f32b5a
	.word 0x36de5f6c
	.word 0x36776155
	.word 0x355cef90
	.word 0x355cfba5
	.word 0x36e66f73
	.word 0x36f45492
	.word 0x36cb6dc9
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
	.word gkfn_truncate
	.word gkfn_integral_q
	.word gkfn_fractional_part
	.word gkfn_log2
	.word gkfn_seek
	.word gkfn_lerp
	.word gkfn_lerp_scale
	.word gkfn_lerp_clamp
	.word gkfn_seekl
	.word gkfn_rand_vu_init
	.word gkfn_rand_vu
	.word gkfn_rand_vu_nostep
	.word gkfn_rand_vu_float_range
	.word gkfn_rand_vu_percent_q
	.word gkfn_rand_vu_int_range
	.word gkfn_rand_vu_int_count
	.word gkfn_vector_dot_vu
	.word gkfn_vector4_dot
	.word gkfn_vector4_dot_vu
	.word gkfn_vector__bang
	.word gkfn_vector_zero_bang
	.word gkfn_vector_reset_bang
	.word gkfn_vector_copy_bang
	.word gkfn_matrix_copy_bang
	.word gkfn_vector_plusfloat_bang
	.word gkfn_vector_star_bang
	.word gkfn_vector__star_bang
	.word gkfn_vector_sl_bang
	.word gkfn_vector_float_star_bang
	.word gkfn_vector_average_bang
	.word gkfn_vector_plusfloat_star_bang
	.word gkfn_vector__float_star_bang
	.word gkfn_vector_float_sl_bang
	.word gkfn_vector_negate_bang
	.word gkfn_vector_negate_in_place_bang
	.word gkfn_vector_delta
	.word gkfn_vector_seek_bang
	.word gkfn_vector_seek_2d_xz_smooth_bang
	.word gkfn_vector_seek_2d_yz_smooth_bang
	.word gkfn_vector_seek_3d_smooth_bang
	.word gkfn_seek_with_smooth
	.word gkfn_vector_identity_bang
	.word gkfn_vector_seconds
	.word gkfn_vector_seconds_bang
	.word gkfn_vector_v_bang
	.word gkfn_vector_v_plus_bang
	.word gkfn_vector_v_starfloat_plus_bang
	.word gkfn_vector_v_plus_plus_bang
	.word gkfn_vector_v_starfloat_bang
	.word gkfn_vector_v_starfloat_plus_plus_bang
	.word gkfn_vector_to_ups_bang
	.word gkfn_vector_from_ups_bang
	.word gkfn_vector_length_squared
	.word gkfn_vector_xz_length_squared
	.word gkfn_vector_xz_length
	.word gkfn_vector_vector_distance
	.word gkfn_vector_vector_distance_squared
	.word gkfn_vector_vector_xz_distance
	.word gkfn_vector_vector_xz_distance_squared
	.word gkfn_vector_normalize_ret_len_bang
	.word gkfn_vector_normalize_copy_bang
	.word gkfn_vector_xz_normalize_bang
	.word gkfn_vector_length_max_bang
	.word gkfn_vector_xz_length_max_bang
	.word gkfn_vector_rotate_around_y_bang
	.word gkfn_rotate_y_lt_vector_plusvector
	.word gkfn_vector_cvt_x2ew_x2es_bang
	.word gkfn_vector_cvt_x2es_x2ew_bang
	.word gkfn_rot_zxy_from_vector_bang
	.word gkfn_rot_zyx_from_vector_bang
	.word gkfn_vector_lerp_bang
	.word gkfn_vector_lerp_clamp_bang
	.word gkfn_vector4_lerp_bang
	.word gkfn_vector4_lerp_clamp_bang
	.word gkfn_vector_deg_lerp_clamp_bang
	.word gkfn_vector3s_copy_bang
	.word gkfn_vector3s_plus_bang
	.word gkfn_vector3s_starfloat_bang
	.word gkfn_vector3s__bang
	.word gkfn_spheres_overlap_q
	.word gkfn_sphere_lt_vector_bang
	.word gkfn_sphere_lt_vector_plusr_bang
	.word gkfn_rand_vu_sphere_point_bang
	.word gkfn_matrix_identity_bang
	.word gkfn_matrix_plus_bang
	.word gkfn_matrix__bang
	.word gkfn_matrixp_star_bang
	.word gkfn_vector_rotate_star_bang
	.word gkfn_vector3s_matrix_star_bang
	.word gkfn_vector3s_rotate_star_bang
	.word gkfn_matrix_inverse_of_rot_trans_bang
	.word gkfn_matrix_4x4_inverse_bang
	.word gkfn_matrix_translate_bang
	.word gkfn_matrix_translate_plus_bang
	.word gkfn_matrix_scale_bang
	.word gkfn_scale_matrix_bang
	.word gkfn_matrix_inv_scale_bang
	.word gkfn_column_scale_matrix_bang
	.word gkfn_matrix_rotate_x_bang
	.word gkfn_matrix_rotate_y_bang
	.word gkfn_matrix_rotate_z_bang
	.word gkfn_matrix_rotate_zyx_bang
	.word gkfn_matrix_rotate_xyz_bang
	.word gkfn_matrix_rotate_zxy_bang
	.word gkfn_matrix_rotate_yxz_bang
	.word gkfn_matrix_rotate_yzx_bang
	.word gkfn_matrix_rotate_yxy_bang
	.word gkfn_matrix_rotate_yx_bang
	.word gkfn_matrix_axis_sin_cos_vu_bang
	.word gkfn_matrix_axis_angle_bang
	.word gkfn_matrix_lerp_bang
	.word gkfn_matrix_3x3_determinant
	.word gkfn_matrix3_determinant
	.word gkfn_matrix_3x3_inverse_bang
	.word gkfn_matrix_3x3_inverse_transpose_bang
	.word gkfn_matrix3_inverse_transpose_bang
	.word gkfn_matrix_4x4_determinant
	.word gkfn_matrix_4x4_inverse_transpose_bang
	.word gkfn_matrix_y_angle
	.word gkfn_quaternion_axis_angle_bang
	.word gkfn_quaternion_vector_angle_bang
	.word gkfn_vector_angle_lt_quaternion_bang
	.word gkfn_quaternion_zero_bang
	.word gkfn_quaternion_identity_bang
	.word gkfn_quaternion_i_bang
	.word gkfn_quaternion_j_bang
	.word gkfn_quaternion_k_bang
	.word gkfn_quaternion_copy_bang
	.word gkfn_quaternion_set_bang
	.word gkfn_quaternion_plus_bang
	.word gkfn_quaternion__bang
	.word gkfn_quaternion_negate_bang
	.word gkfn_quaternion_conjugate_bang
	.word gkfn_quaternion_float_star_bang
	.word gkfn_quaternion_float_sl_bang
	.word gkfn_quaternion_norm2
	.word gkfn_quaternion_norm
	.word gkfn_quaternion_normalize_bang
	.word gkfn_quaternion_inverse_bang
	.word gkfn_quaternion_dot
	.word gkfn_quaternion_right_mult_matrix_bang
	.word gkfn_quaternion_left_mult_matrix_bang
	.word gkfn_quaternion__gtmatrix
	.word gkfn_matrix__gtquaternion
	.word gkfn_matrix_with_scale__gtquaternion
	.word gkfn_quaternion_vector_len
	.word gkfn_quaternion_log_bang
	.word gkfn_quaternion_exp_bang
	.word gkfn_quaternion_slerp_bang
	.word gkfn_quaternion_pseudo_slerp_bang
	.word gkfn_quaternion_zxy_bang
	.word gkfn_vector_x_quaternion_bang
	.word gkfn_vector_y_quaternion_bang
	.word gkfn_vector_z_quaternion_bang
	.word gkfn_quaternion_y_angle
	.word gkfn_quaternion_vector_y_angle
	.word gkfn_quaternion_rotate_local_x_bang
	.word gkfn_quaternion_rotate_local_y_bang
	.word gkfn_quaternion_rotate_local_z_bang
	.word gkfn_quaternion_rotate_y_bang
	.word gkfn_quaternion_rotate_x_bang
	.word gkfn_quaternion_rotate_z_bang
	.word gkfn_quaternion_delta_y
	.word gkfn_quaternion_rotate_y_to_vector_bang
	.word gkfn_vector_rotate_y_bang
	.word gkfn_vector_y_angle
	.word gkfn_vector_x_angle
	.word gkfn_quaterion_lt_rotate_y_vector
	.word gkfn_quaternion_xz_angle
	.word gkfn_radmod
	.word gkfn_deg_
	.word gkfn_deg_diff
	.word gkfn_deg_seek_smooth
	.word gkfn_deg_lerp_clamp
	.word gkfn_sin
	.word gkfn_sin_rad
	.word gkfn_vector_sin_rad_bang
	.word gkfn_cos_rad
	.word gkfn_vector_cos_rad_bang
	.word gkfn_vector_sincos_rad_bang
	.word gkfn_sincos_rad_bang
	.word gkfn_sincos_bang
	.word gkfn_vector_sincos_bang
	.word gkfn_tan_rad
	.word gkfn_cos
	.word gkfn_tan
	.word gkfn_atan0
	.word gkfn_atan_series_rad
	.word gkfn_atan_rad
	.word gkfn_sign
	.word gkfn_atan2_rad
	.word gkfn_exp
	.word gkfn_atan
	.word gkfn_asin
	.word gkfn_acos
	.word gkfn_acos_rad
	.word gkfn_sinerp
	.word gkfn_sinerp_clamp
	.word gkfn_coserp
	.word gkfn_coserp_clamp
	.word gkfn_coserp180
	.word gkfn_coserp180_clamp
	.word gkfn_ease_in_out
	.word gkfn_top_level

	.global gk_func_table1
gk_func_table1:
	.word 0
