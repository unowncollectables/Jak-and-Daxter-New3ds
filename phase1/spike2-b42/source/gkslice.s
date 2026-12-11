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
	.set __gk_symoff_object, 416
	.set __gk_symoff_ash, 424
	.set __gk_symoff_vector_float_star_bang, 432
	.set __gk_symoff__stardisplay_star, 440
	.set __gk_symoff_vector_plusfloat_star_bang, 448
	.set __gk_symoff_vector_xz_length, 456
	.set __gk_symoff_cos, 464
	.set __gk_symoff_sin, 472
	.set __gk_symoff_atan, 480
	.set __gk_symoff_deg_lerp_clamp, 488
	.set __gk_symoff_vector_rotate_star_bang, 496
	.set __gk_symoff_matrix_transpose_bang, 504
	.set __gk_symoff_matrix_identity_bang, 512
	.set __gk_symoff_matrix_rotate_x_bang, 520
	.set __gk_symoff_matrix_rotate_y_bang, 528
	.set __gk_symoff_matrix_rotate_z_bang, 536
	.set __gk_symoff_vector_sincos_bang, 544
	.set __gk_symoff_matrix_axis_sin_cos_bang, 552
	.set __gk_symoff_matrix_3x3_determinant, 560
	.set __gk_symoff_matrix_4x4_determinant, 568
	.set __gk_symoff_acos, 576
	.set __gk_symoff_acos_rad, 584
	.set __gk_symoff_quaternion_float_star_bang, 592
	.set __gk_symoff_matrix__gtquaternion, 600
	.set __gk_symoff_quaternion_vector_len, 608
	.set __gk_symoff_atan2_rad, 616
	.set __gk_symoff_sincos_rad_bang, 624
	.set __gk_symoff_quaternion_dot, 632
	.set __gk_symoff_quaternion_normalize_bang, 640
	.set __gk_symoff_atan_series_rad, 648
	.set __gk_symoff_vector_sin_rad_bang, 656
	.set __gk_symoff_vector_rad_lt_vector_deg_sl2_bang, 664
	.set __gk_symoff_vector_sincos_rad_bang, 672
	.set __gk_symoff_quaternion__gtmatrix, 680
	.set __gk_symoff_vector_z_quaternion_bang, 688
	.set __gk_symoff_quaternion_y_angle, 696
	.set __gk_symoff_deg_diff, 704
	.set __gk_symoff_quaternion_vector_angle_bang, 712
	.set __gk_symoff_vector_x_quaternion_bang, 720
	.set __gk_symoff_vector_xz_normalize_bang, 728
	.set __gk_symoff_quaternion_from_two_vectors_max_angle_bang, 736
	.set __gk_symoff_vector_y_angle, 744
	.set __gk_symoff_quaternion_norm, 752
	.set __gk_symoff_type_type_q, 760
	.set __gk_symoff_process_tree, 768
	.set __gk_symoff_deg_, 776
	.set __gk_symoff__starsin_poly_vec2_star, 784
	.set __gk_symoff__starsin_poly_vec_star, 792
	.set __gk_symoff__starcos_poly_vec_star, 800
	.set __gk_symoff_vector_rad_lt_vector_deg_bang, 808
	.set __gk_symoff_sign, 816
	.set __gk_symoff_exp_slead, 824
	.set __gk_symoff_exp_strail, 832
	.set __gk_symoff_atan0, 840
	.set __gk_symoff_asin, 848
	.set __gk_symoff_lerp, 856
	.set __gk_symoff_sinerp, 864
	.set __gk_symoff_coserp, 872
	.set __gk_symoff_coserp180, 880
	.set __gk_symoff_gk_rec2_num, 888
	.set __gk_symoff_gk_fmt2_test, 896
	.set __gk_symoff_gk_fmt2_dest, 904
	.set __gk_symoff_gk_proc_catch_form_test, 912
	.set __gk_symoff_gk_proc_catch_form_disarm_test, 920
	.set __gk_symoff_gk_soak_worker, 928
	.set __gk_symoff_truncate, 936
	.set __gk_symoff_integral_q, 944
	.set __gk_symoff_fractional_part, 952
	.set __gk_symoff_log2, 960
	.set __gk_symoff_seek, 968
	.set __gk_symoff_lerp_scale, 976
	.set __gk_symoff_lerp_clamp, 984
	.set __gk_symoff_seekl, 992
	.set __gk_symoff_rand_vu_init, 1000
	.set __gk_symoff_rand_vu_nostep, 1008
	.set __gk_symoff_rand_vu_percent_q, 1016
	.set __gk_symoff_rand_vu_int_range, 1024
	.set __gk_symoff_rand_vu_int_count, 1032
	.set __gk_symoff_global, 1040
	.set __gk_symoff_random_generator, 1048
	.set __gk_symoff__starrandom_generator_star, 1056
	.set __gk_symoff_rand_uint31_gen, 1064
	.set __gk_symoff_bit_array, 1072
	.set __gk_symoff_method_set_bang, 1080
	.set __gk_symoff_vector4w, 1088
	.set __gk_symoff_vector, 1096
	.set __gk_symoff__starnull_vector_star, 1104
	.set __gk_symoff__staridentity_vector_star, 1112
	.set __gk_symoff__starx_vector_star, 1120
	.set __gk_symoff__stary_vector_star, 1128
	.set __gk_symoff__starz_vector_star, 1136
	.set __gk_symoff__starup_vector_star, 1144
	.set __gk_symoff_vector_array, 1152
	.set __gk_symoff_box8s_array, 1160
	.set __gk_symoff_vector_dot_vu, 1168
	.set __gk_symoff_vector4_dot, 1176
	.set __gk_symoff_vector4_dot_vu, 1184
	.set __gk_symoff_vector__bang, 1192
	.set __gk_symoff_vector_zero_bang, 1200
	.set __gk_symoff_vector_reset_bang, 1208
	.set __gk_symoff_vector_copy_bang, 1216
	.set __gk_symoff__starzero_vector_star, 1224
	.set __gk_symoff_matrix_copy_bang, 1232
	.set __gk_symoff__starunity_quaternion_star, 1240
	.set __gk_symoff_vector_plusfloat_bang, 1248
	.set __gk_symoff_vector_star_bang, 1256
	.set __gk_symoff_vector__star_bang, 1264
	.set __gk_symoff_vector_sl_bang, 1272
	.set __gk_symoff_vector_average_bang, 1280
	.set __gk_symoff_vector__float_star_bang, 1288
	.set __gk_symoff_vector_float_sl_bang, 1296
	.set __gk_symoff_vector_negate_bang, 1304
	.set __gk_symoff_vector_negate_in_place_bang, 1312
	.set __gk_symoff_vector_eq, 1320
	.set __gk_symoff_vector_delta, 1328
	.set __gk_symoff_vector_seek_bang, 1336
	.set __gk_symoff_vector_seek_2d_xz_smooth_bang, 1344
	.set __gk_symoff_vector_seek_2d_yz_smooth_bang, 1352
	.set __gk_symoff_vector_seek_3d_smooth_bang, 1360
	.set __gk_symoff_seek_with_smooth, 1368
	.set __gk_symoff_vector_identity_bang, 1376
	.set __gk_symoff_vector_seconds, 1384
	.set __gk_symoff_vector_seconds_bang, 1392
	.set __gk_symoff_vector_v_bang, 1400
	.set __gk_symoff_vector_v_plus_bang, 1408
	.set __gk_symoff_vector_v_starfloat_plus_bang, 1416
	.set __gk_symoff_vector_v_plus_plus_bang, 1424
	.set __gk_symoff_vector_v_starfloat_bang, 1432
	.set __gk_symoff_vector_v_starfloat_plus_plus_bang, 1440
	.set __gk_symoff_vector_to_ups_bang, 1448
	.set __gk_symoff_vector_from_ups_bang, 1456
	.set __gk_symoff_vector_length_squared, 1464
	.set __gk_symoff_vector_xz_length_squared, 1472
	.set __gk_symoff_vector_vector_distance, 1480
	.set __gk_symoff_vector_vector_distance_squared, 1488
	.set __gk_symoff_vector_vector_xz_distance, 1496
	.set __gk_symoff_vector_vector_xz_distance_squared, 1504
	.set __gk_symoff_vector_normalize_ret_len_bang, 1512
	.set __gk_symoff_vector_normalize_copy_bang, 1520
	.set __gk_symoff_vector_length_max_bang, 1528
	.set __gk_symoff_vector_xz_length_max_bang, 1536
	.set __gk_symoff_vector_rotate_around_y_bang, 1544
	.set __gk_symoff_rotate_y_lt_vector_plusvector, 1552
	.set __gk_symoff_vector_cvt_x2ew_x2es_bang, 1560
	.set __gk_symoff_vector_cvt_x2es_x2ew_bang, 1568
	.set __gk_symoff_rot_zxy_from_vector_bang, 1576
	.set __gk_symoff_rot_zyx_from_vector_bang, 1584
	.set __gk_symoff_vector_lerp_bang, 1592
	.set __gk_symoff_vector_lerp_clamp_bang, 1600
	.set __gk_symoff_vector4_lerp_bang, 1608
	.set __gk_symoff_vector4_lerp_clamp_bang, 1616
	.set __gk_symoff_vector_degi, 1624
	.set __gk_symoff_vector_degf, 1632
	.set __gk_symoff_vector_degmod, 1640
	.set __gk_symoff_vector_deg_diff, 1648
	.set __gk_symoff_vector_deg_lerp_clamp_bang, 1656
	.set __gk_symoff_vector3s_copy_bang, 1664
	.set __gk_symoff_vector3s_plus_bang, 1672
	.set __gk_symoff_vector3s_starfloat_bang, 1680
	.set __gk_symoff_vector3s__bang, 1688
	.set __gk_symoff_spheres_overlap_q, 1696
	.set __gk_symoff_sphere_lt_vector_bang, 1704
	.set __gk_symoff_sphere_lt_vector_plusr_bang, 1712
	.set __gk_symoff_rand_vu_sphere_point_bang, 1720
	.set __gk_symoff_matrix, 1728
	.set __gk_symoff_matrix3, 1736
	.set __gk_symoff__staridentity_matrix_star, 1744
	.set __gk_symoff_matrix_plus_bang, 1752
	.set __gk_symoff_matrix__bang, 1760
	.set __gk_symoff_matrixp_star_bang, 1768
	.set __gk_symoff_vector3s_matrix_star_bang, 1776
	.set __gk_symoff_vector3s_rotate_star_bang, 1784
	.set __gk_symoff_matrix_inverse_of_rot_trans_bang, 1792
	.set __gk_symoff_matrix_4x4_inverse_bang, 1800
	.set __gk_symoff_matrix_translate_bang, 1808
	.set __gk_symoff_matrix_translate_plus_bang, 1816
	.set __gk_symoff_matrix_scale_bang, 1824
	.set __gk_symoff_scale_matrix_bang, 1832
	.set __gk_symoff_matrix_inv_scale_bang, 1840
	.set __gk_symoff_column_scale_matrix_bang, 1848
	.set __gk_symoff_matrix_rotate_zyx_bang, 1856
	.set __gk_symoff_matrix_rotate_xyz_bang, 1864
	.set __gk_symoff_matrix_rotate_zxy_bang, 1872
	.set __gk_symoff_matrix_rotate_yxz_bang, 1880
	.set __gk_symoff_matrix_rotate_yzx_bang, 1888
	.set __gk_symoff_matrix_rotate_yxy_bang, 1896
	.set __gk_symoff_matrix_rotate_yx_bang, 1904
	.set __gk_symoff_matrix_axis_sin_cos_vu_bang, 1912
	.set __gk_symoff_matrix_axis_angle_bang, 1920
	.set __gk_symoff_matrix_lerp_bang, 1928
	.set __gk_symoff_matrix3_determinant, 1936
	.set __gk_symoff_matrix_3x3_inverse_bang, 1944
	.set __gk_symoff_matrix_3x3_inverse_transpose_bang, 1952
	.set __gk_symoff_matrix3_inverse_transpose_bang, 1960
	.set __gk_symoff_matrix_4x4_inverse_transpose_bang, 1968
	.set __gk_symoff_matrix_y_angle, 1976
	.set __gk_symoff_quaternion, 1984
	.set __gk_symoff_quaternion_axis_angle_bang, 1992
	.set __gk_symoff_vector_angle_lt_quaternion_bang, 2000
	.set __gk_symoff_quaternion_zero_bang, 2008
	.set __gk_symoff_quaternion_identity_bang, 2016
	.set __gk_symoff_quaternion_i_bang, 2024
	.set __gk_symoff_quaternion_j_bang, 2032
	.set __gk_symoff_quaternion_k_bang, 2040
	.set __gk_symoff_quaternion_copy_bang, 2048
	.set __gk_symoff_quaternion_set_bang, 2056
	.set __gk_symoff_quaternion_plus_bang, 2064
	.set __gk_symoff_quaternion__bang, 2072
	.set __gk_symoff_quaternion_negate_bang, 2080
	.set __gk_symoff_quaternion_conjugate_bang, 2088
	.set __gk_symoff_quaternion_float_sl_bang, 2096
	.set __gk_symoff_quaternion_norm2, 2104
	.set __gk_symoff_quaternion_inverse_bang, 2112
	.set __gk_symoff_quaternion_right_mult_matrix_bang, 2120
	.set __gk_symoff_quaternion_left_mult_matrix_bang, 2128
	.set __gk_symoff_matrix_with_scale__gtquaternion, 2136
	.set __gk_symoff_quaternion_log_bang, 2144
	.set __gk_symoff_quaternion_exp_bang, 2152
	.set __gk_symoff_quaternion_slerp_bang, 2160
	.set __gk_symoff_quaternion_pseudo_slerp_bang, 2168
	.set __gk_symoff_quaternion_zxy_bang, 2176
	.set __gk_symoff_vector_y_quaternion_bang, 2184
	.set __gk_symoff_quaternion_vector_y_angle, 2192
	.set __gk_symoff_quaternion_rotate_local_x_bang, 2200
	.set __gk_symoff_quaternion_rotate_local_y_bang, 2208
	.set __gk_symoff_quaternion_rotate_local_z_bang, 2216
	.set __gk_symoff_quaternion_rotate_y_bang, 2224
	.set __gk_symoff_quaternion_rotate_x_bang, 2232
	.set __gk_symoff_quaternion_rotate_z_bang, 2240
	.set __gk_symoff_quaternion_delta_y, 2248
	.set __gk_symoff_quaternion_rotate_y_to_vector_bang, 2256
	.set __gk_symoff_vector_rotate_y_bang, 2264
	.set __gk_symoff_vector_x_angle, 2272
	.set __gk_symoff_quaterion_lt_rotate_y_vector, 2280
	.set __gk_symoff__stardebug_segment_star, 2288
	.set __gk_symoff_quaternion_validate, 2296
	.set __gk_symoff_nothing, 2304
	.set __gk_symoff_quaternion_xz_angle, 2312
	.set __gk_symoff_radmod, 2320
	.set __gk_symoff_deg_seek, 2328
	.set __gk_symoff_deg_seek_smooth, 2336
	.set __gk_symoff_binary_table, 2344
	.set __gk_symoff_sincos_table, 2352
	.set __gk_symoff_sin_rad, 2360
	.set __gk_symoff_cos_rad, 2368
	.set __gk_symoff_vector_cos_rad_bang, 2376
	.set __gk_symoff_sincos_bang, 2384
	.set __gk_symoff_tan_rad, 2392
	.set __gk_symoff_tan, 2400
	.set __gk_symoff_atan_rad, 2408
	.set __gk_symoff_exp, 2416
	.set __gk_symoff_sinerp_clamp, 2424
	.set __gk_symoff_coserp_clamp, 2432
	.set __gk_symoff_coserp180_clamp, 2440
	.set __gk_symoff_ease_in_out, 2448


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

	.global gkfn_rand_uint31_gen
	.type gkfn_rand_uint31_gen, %function
gkfn_rand_uint31_gen:
	push {r8, lr}
.Lgk43_0:
.Lgk43_1:
.Lgk43_2:
	add r12, r10, r0
	ldr r3, [r12, #4]
.Lgk43_3:
.Lgk43_4:
	ldr r2, =0x41a7
.Lgk43_5:
.Lgk43_6:
	push {r0, r1}
	mov r0, r2
	mov r1, r3
	umull r0, r1, r0, r1
	mov r2, r0
	push {r1}
.Lgk43_7:
.Lgk43_8:
	mov r3, r2
.Lgk43_9:
	pop {r0}
	mov r3, r0
.Lgk43_10:
.Lgk43_11:
.Lgk43_12:
.Lgk43_13:
.Lgk43_14:
.Lgk43_15:
.Lgk43_16:
	mov r1, r3
.Lgk43_17:
	add r1, r1, r3
.Lgk43_18:
.Lgk43_19:
	ldr r3, =0xffffffff
.Lgk43_20:
	mov r8, r2
.Lgk43_21:
	lsr r8, r8, #31
.Lgk43_22:
.Lgk43_23:
	and r3, r3, r8
.Lgk43_24:
.Lgk43_25:
.Lgk43_26:
.Lgk43_27:
	orr r1, r1, r3
.Lgk43_28:
	add r2, r2, r1
.Lgk43_29:
.Lgk43_30:
	ldr r3, =0xffffffff
.Lgk43_31:
.Lgk43_32:
	lsl r2, r2, #1
.Lgk43_33:
.Lgk43_34:
	and r3, r3, r2
.Lgk43_35:
.Lgk43_36:
	lsr r3, r3, #1
.Lgk43_37:
	mov r2, r3
.Lgk43_38:
	add r12, r10, r0
	str r2, [r12, #4]
.Lgk43_39:
	mov r0, r2
.Lgk43_40:
.Lgk43_41:
.Lgk43_42:
.Lgk43_43:
.Lgk43_44:
.Lgk43_45:
.Lgk43_46:
.Lgk43_47:
.Lgk43_48:
.Lgk43_49:
	pop {r8, pc}
	.size gkfn_rand_uint31_gen, .-gkfn_rand_uint31_gen
	.ltorg

	.global gkfn__x28method_x20new_x20bit_array_x29
	.type gkfn__x28method_x20new_x20bit_array_x29, %function
gkfn__x28method_x20new_x20bit_array_x29:
	push {r4, r5, r8, lr}
.Lgk44_0:
.Lgk44_1:
.Lgk44_2:
.Lgk44_3:
	mov r4, r2
.Lgk44_4:
	ldr r12, =__gk_symoff_object
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk44_5:
	add r12, r10, r3
	ldr r3, [r12, #16]
.Lgk44_6:
	ldr r2, =0xfffffff8
.Lgk44_7:
	mov r8, r4
.Lgk44_8:
	ldr r5, =0x7
.Lgk44_9:
	add r8, r8, r5
.Lgk44_10:
.Lgk44_11:
	and r2, r2, r8
.Lgk44_12:
.Lgk44_13:
	asr r2, r2, #3
.Lgk44_14:
.Lgk44_15:
	ldr r8, =0xffffffff
.Lgk44_16:
	add r2, r2, r8
.Lgk44_17:
.Lgk44_18:
	add r12, r10, r1
	ldrh r8, [r12, #12]
.Lgk44_19:
.Lgk44_20:
	add r2, r2, r8
.Lgk44_21:
.Lgk44_22:
.Lgk44_23:
.Lgk44_24:
.Lgk44_25:
	add r12, r10, r3
	blx r12
.Lgk44_26:
.Lgk44_27:
.Lgk44_28:
.Lgk44_29:
	add r12, r10, r0
	str r4, [r12, #4]
.Lgk44_30:
	add r12, r10, r0
	str r4, [r12, #8]
.Lgk44_31:
.Lgk44_32:
.Lgk44_33:
.Lgk44_34:
	pop {r4, r5, r8, pc}
	.size gkfn__x28method_x20new_x20bit_array_x29, .-gkfn__x28method_x20new_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20length_x20bit_array_x29
	.type gkfn__x28method_x20length_x20bit_array_x29, %function
gkfn__x28method_x20length_x20bit_array_x29:
	push {lr}
.Lgk45_0:
.Lgk45_1:
.Lgk45_2:
	add r12, r10, r0
	ldr r0, [r12, #4]
.Lgk45_3:
.Lgk45_4:
.Lgk45_5:
	pop {pc}
	.size gkfn__x28method_x20length_x20bit_array_x29, .-gkfn__x28method_x20length_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20asize_of_x20bit_array_x29
	.type gkfn__x28method_x20asize_of_x20bit_array_x29, %function
gkfn__x28method_x20asize_of_x20bit_array_x29:
	push {lr}
.Lgk46_0:
.Lgk46_1:
.Lgk46_2:
	ldr r3, [r10, r0]
.Lgk46_3:
	add r12, r10, r3
	ldrh r3, [r12, #12]
.Lgk46_4:
.Lgk46_5:
	ldr r2, =0xfffffff8
.Lgk46_6:
	add r12, r10, r0
	ldr r1, [r12, #8]
.Lgk46_7:
.Lgk46_8:
	ldr r0, =0x7
.Lgk46_9:
	add r1, r1, r0
.Lgk46_10:
.Lgk46_11:
	and r2, r2, r1
.Lgk46_12:
.Lgk46_13:
	asr r2, r2, #3
.Lgk46_14:
	add r3, r3, r2
.Lgk46_15:
	mov r0, r3
.Lgk46_16:
.Lgk46_17:
.Lgk46_18:
	pop {pc}
	.size gkfn__x28method_x20asize_of_x20bit_array_x29, .-gkfn__x28method_x20asize_of_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20get_bit_x20bit_array_x29
	.type gkfn__x28method_x20get_bit_x20bit_array_x29, %function
gkfn__x28method_x20get_bit_x20bit_array_x29:
	push {r4, lr}
.Lgk47_0:
.Lgk47_1:
.Lgk47_2:
.Lgk47_3:
	mov r3, r1
.Lgk47_4:
	asr r3, r3, #3
.Lgk47_5:
.Lgk47_6:
.Lgk47_7:
	ldr r2, =0xc
.Lgk47_8:
	add r2, r2, r0
.Lgk47_9:
	add r3, r3, r2
.Lgk47_10:
	ldrb r4, [r10, r3]
.Lgk47_11:
.Lgk47_12:
	ldr r12, =__gk_symoff_ash
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk47_13:
	ldr r0, =0x1
.Lgk47_14:
	ldr r2, =0x7
.Lgk47_15:
.Lgk47_16:
	and r1, r1, r2
.Lgk47_17:
.Lgk47_18:
.Lgk47_19:
.Lgk47_20:
	add r12, r10, r3
	blx r12
.Lgk47_21:
.Lgk47_22:
.Lgk47_23:
	and r4, r4, r0
.Lgk47_24:
	ldr r3, =0x0
.Lgk47_25:
	mov r0, r11
.Lgk47_26:
	cmp r4, r3
	beq .Lgk47_29
.Lgk47_27:
	add r0, r11, #8
.Lgk47_28:
.Lgk47_29:
.Lgk47_30:
.Lgk47_31:
.Lgk47_32:
	pop {r4, pc}
	.size gkfn__x28method_x20get_bit_x20bit_array_x29, .-gkfn__x28method_x20get_bit_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20clear_bit_x20bit_array_x29
	.type gkfn__x28method_x20clear_bit_x20bit_array_x29, %function
gkfn__x28method_x20clear_bit_x20bit_array_x29:
	push {r4, r5, r6, lr}
.Lgk48_0:
.Lgk48_1:
	mov r4, r0
.Lgk48_2:
	mov r5, r1
.Lgk48_3:
	mov r3, r5
.Lgk48_4:
	asr r3, r3, #3
.Lgk48_5:
.Lgk48_6:
.Lgk48_7:
	ldr r2, =0xc
.Lgk48_8:
	add r2, r2, r4
.Lgk48_9:
	add r3, r3, r2
.Lgk48_10:
	ldrb r6, [r10, r3]
.Lgk48_11:
	ldr r12, =__gk_symoff_ash
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk48_12:
	ldr r0, =0x1
.Lgk48_13:
	ldr r2, =0x7
.Lgk48_14:
	mov r1, r5
.Lgk48_15:
	and r1, r1, r2
.Lgk48_16:
.Lgk48_17:
.Lgk48_18:
.Lgk48_19:
	add r12, r10, r3
	blx r12
.Lgk48_20:
.Lgk48_21:
.Lgk48_22:
	mvn r0, r0
.Lgk48_23:
.Lgk48_24:
	and r6, r6, r0
.Lgk48_25:
.Lgk48_26:
	asr r5, r5, #3
.Lgk48_27:
.Lgk48_28:
.Lgk48_29:
	ldr r3, =0xc
.Lgk48_30:
	add r3, r3, r4
.Lgk48_31:
	add r5, r5, r3
.Lgk48_32:
	strb r6, [r10, r5]
.Lgk48_33:
	ldr r0, =0x0
.Lgk48_34:
.Lgk48_35:
.Lgk48_36:
	pop {r4, r5, r6, pc}
	.size gkfn__x28method_x20clear_bit_x20bit_array_x29, .-gkfn__x28method_x20clear_bit_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20set_bit_x20bit_array_x29
	.type gkfn__x28method_x20set_bit_x20bit_array_x29, %function
gkfn__x28method_x20set_bit_x20bit_array_x29:
	push {r4, r5, r6, lr}
.Lgk49_0:
.Lgk49_1:
	mov r4, r0
.Lgk49_2:
	mov r5, r1
.Lgk49_3:
	mov r3, r5
.Lgk49_4:
	asr r3, r3, #3
.Lgk49_5:
.Lgk49_6:
.Lgk49_7:
	ldr r2, =0xc
.Lgk49_8:
	add r2, r2, r4
.Lgk49_9:
	add r3, r3, r2
.Lgk49_10:
	ldrb r6, [r10, r3]
.Lgk49_11:
.Lgk49_12:
	ldr r12, =__gk_symoff_ash
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk49_13:
	ldr r0, =0x1
.Lgk49_14:
	ldr r2, =0x7
.Lgk49_15:
	mov r1, r5
.Lgk49_16:
	and r1, r1, r2
.Lgk49_17:
.Lgk49_18:
.Lgk49_19:
.Lgk49_20:
	add r12, r10, r3
	blx r12
.Lgk49_21:
.Lgk49_22:
	orr r6, r6, r0
.Lgk49_23:
.Lgk49_24:
	asr r5, r5, #3
.Lgk49_25:
.Lgk49_26:
.Lgk49_27:
	ldr r3, =0xc
.Lgk49_28:
	add r3, r3, r4
.Lgk49_29:
	add r5, r5, r3
.Lgk49_30:
	strb r6, [r10, r5]
.Lgk49_31:
	ldr r0, =0x0
.Lgk49_32:
.Lgk49_33:
.Lgk49_34:
	pop {r4, r5, r6, pc}
	.size gkfn__x28method_x20set_bit_x20bit_array_x29, .-gkfn__x28method_x20set_bit_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20clear_all_bang_x20bit_array_x29
	.type gkfn__x28method_x20clear_all_bang_x20bit_array_x29, %function
gkfn__x28method_x20clear_all_bang_x20bit_array_x29:
	push {r8, lr}
.Lgk50_0:
.Lgk50_1:
.Lgk50_2:
	ldr r3, =0xfffffff8
.Lgk50_3:
	add r12, r10, r0
	ldr r2, [r12, #8]
.Lgk50_4:
.Lgk50_5:
	ldr r1, =0x7
.Lgk50_6:
	add r2, r2, r1
.Lgk50_7:
.Lgk50_8:
	and r3, r3, r2
.Lgk50_9:
.Lgk50_10:
	asr r3, r3, #3
.Lgk50_11:
.Lgk50_12:
	b .Lgk50_25
.Lgk50_13:
.Lgk50_14:
	ldr r2, =0x1
.Lgk50_15:
	sub r3, r3, r2
.Lgk50_16:
.Lgk50_17:
	ldr r2, =0x0
.Lgk50_18:
.Lgk50_19:
	mov r1, r3
.Lgk50_20:
.Lgk50_21:
	ldr r8, =0xc
.Lgk50_22:
	add r8, r8, r0
.Lgk50_23:
	add r1, r1, r8
.Lgk50_24:
	strb r2, [r10, r1]
.Lgk50_25:
	ldr r2, =0x0
.Lgk50_26:
	cmp r3, r2
	bne .Lgk50_13
.Lgk50_27:
	mov r3, r11
.Lgk50_28:
.Lgk50_29:
.Lgk50_30:
.Lgk50_31:
	pop {r8, pc}
	.size gkfn__x28method_x20clear_all_bang_x20bit_array_x29, .-gkfn__x28method_x20clear_all_bang_x20bit_array_x29
	.ltorg

	.global gkfn__x28method_x20print_x20vector4w_x29
	.type gkfn__x28method_x20print_x20vector4w_x29, %function
gkfn__x28method_x20print_x20vector4w_x29:
	push {r4, r5, r6, r7, r8, lr}
.Lgk51_0:
.Lgk51_1:
	mov r7, r0
.Lgk51_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk51_3:
	add r0, r11, #8
.Lgk51_4:
	ldr r1, =0xc0e0
.Lgk51_5:
	ldr r2, [r10, r7]
.Lgk51_6:
	add r12, r10, r7
	ldr r3, [r12, #4]
.Lgk51_7:
	add r12, r10, r7
	ldr r4, [r12, #8]
.Lgk51_8:
	add r12, r10, r7
	ldr r5, [r12, #12]
.Lgk51_9:
.Lgk51_10:
.Lgk51_11:
.Lgk51_12:
.Lgk51_13:
.Lgk51_14:
.Lgk51_15:
	mov r6, r7
.Lgk51_16:
.Lgk51_17:
	add r12, r10, r8
	blx r12
.Lgk51_18:
.Lgk51_19:
	mov r0, r7
.Lgk51_20:
.Lgk51_21:
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn__x28method_x20print_x20vector4w_x29, .-gkfn__x28method_x20print_x20vector4w_x29
	.ltorg

	.global gkfn__x28method_x20inspect_x20vector_x29
	.type gkfn__x28method_x20inspect_x20vector_x29, %function
gkfn__x28method_x20inspect_x20vector_x29:
	push {r4, r5, r6, r8, lr}
.Lgk52_0:
.Lgk52_1:
	mov r6, r0
.Lgk52_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk52_3:
	add r0, r11, #8
.Lgk52_4:
	ldr r1, =0xc110
.Lgk52_5:
.Lgk52_6:
.Lgk52_7:
	mov r2, r6
.Lgk52_8:
.Lgk52_9:
	add r12, r10, r3
	blx r12
.Lgk52_10:
.Lgk52_11:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk52_12:
	add r0, r11, #8
.Lgk52_13:
	ldr r1, =0xc130
.Lgk52_14:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk52_15:
	add r12, r10, r6
	add r12, r12, #4
	vldr s8, [r12]
.Lgk52_16:
	add r12, r10, r6
	add r12, r12, #8
	vldr s4, [r12]
.Lgk52_17:
	add r12, r10, r6
	add r12, r12, #12
	vldr s0, [r12]
.Lgk52_18:
.Lgk52_19:
.Lgk52_20:
	vmov r2, s12
.Lgk52_21:
	vmov r3, s8
.Lgk52_22:
	vmov r4, s4
.Lgk52_23:
	vmov r5, s0
.Lgk52_24:
.Lgk52_25:
	add r12, r10, r8
	blx r12
.Lgk52_26:
.Lgk52_27:
	mov r0, r6
.Lgk52_28:
.Lgk52_29:
	pop {r4, r5, r6, r8, pc}
	.size gkfn__x28method_x20inspect_x20vector_x29, .-gkfn__x28method_x20inspect_x20vector_x29
	.ltorg

	.global gkfn__x28method_x20print_x20vector_x29
	.type gkfn__x28method_x20print_x20vector_x29, %function
gkfn__x28method_x20print_x20vector_x29:
	push {r4, r5, r6, r7, r8, lr}
.Lgk53_0:
.Lgk53_1:
	mov r7, r0
.Lgk53_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk53_3:
	add r0, r11, #8
.Lgk53_4:
	ldr r1, =0xc150
.Lgk53_5:
	add r12, r10, r7
	vldr s12, [r12]
.Lgk53_6:
	add r12, r10, r7
	add r12, r12, #4
	vldr s8, [r12]
.Lgk53_7:
	add r12, r10, r7
	add r12, r12, #8
	vldr s4, [r12]
.Lgk53_8:
	add r12, r10, r7
	add r12, r12, #12
	vldr s0, [r12]
.Lgk53_9:
.Lgk53_10:
.Lgk53_11:
	vmov r2, s12
.Lgk53_12:
	vmov r3, s8
.Lgk53_13:
	vmov r4, s4
.Lgk53_14:
	vmov r5, s0
.Lgk53_15:
	mov r6, r7
.Lgk53_16:
.Lgk53_17:
	add r12, r10, r8
	blx r12
.Lgk53_18:
.Lgk53_19:
	mov r0, r7
.Lgk53_20:
.Lgk53_21:
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn__x28method_x20print_x20vector_x29, .-gkfn__x28method_x20print_x20vector_x29
	.ltorg

	.global gkfn_vector_dot_vu
	.type gkfn_vector_dot_vu, %function
gkfn_vector_dot_vu:
	push {lr}
.Lgk54_0:
.Lgk54_1:
.Lgk54_2:
.Lgk54_3:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk54_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk54_5:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk54_6:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk54_7:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk54_8:
	vmov.f32 s12, s8
.Lgk54_9:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk54_10:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk54_11:
	vmov.f32 s12, s8
.Lgk54_12:
	vmov.f32 s12, s12
.Lgk54_13:
	vmov r0, s12
.Lgk54_14:
.Lgk54_15:
.Lgk54_16:
	pop {pc}
	.size gkfn_vector_dot_vu, .-gkfn_vector_dot_vu
	.ltorg

	.global gkfn_vector4_dot
	.type gkfn_vector4_dot, %function
gkfn_vector4_dot:
	push {lr}
.Lgk55_0:
.Lgk55_1:
.Lgk55_2:
.Lgk55_3:
	ldr r12, =gk_static_15
	vldr s12, [r12]
.Lgk55_4:
.Lgk55_5:
.Lgk55_6:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk55_7:
.Lgk55_8:
	add r12, r10, r1
	vldr s4, [r12]
.Lgk55_9:
	vmul.f32 s8, s8, s4
.Lgk55_10:
	vadd.f32 s12, s12, s8
.Lgk55_11:
.Lgk55_12:
.Lgk55_13:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk55_14:
.Lgk55_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s4, [r12]
.Lgk55_16:
	vmul.f32 s8, s8, s4
.Lgk55_17:
	vadd.f32 s12, s12, s8
.Lgk55_18:
.Lgk55_19:
.Lgk55_20:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk55_21:
.Lgk55_22:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk55_23:
	vmul.f32 s8, s8, s4
.Lgk55_24:
	vadd.f32 s12, s12, s8
.Lgk55_25:
.Lgk55_26:
.Lgk55_27:
	add r12, r10, r0
	add r12, r12, #12
	vldr s8, [r12]
.Lgk55_28:
.Lgk55_29:
	add r12, r10, r1
	add r12, r12, #12
	vldr s4, [r12]
.Lgk55_30:
	vmul.f32 s8, s8, s4
.Lgk55_31:
	vadd.f32 s12, s12, s8
.Lgk55_32:
.Lgk55_33:
.Lgk55_34:
	vmov r0, s12
.Lgk55_35:
.Lgk55_36:
.Lgk55_37:
	pop {pc}
	.size gkfn_vector4_dot, .-gkfn_vector4_dot
	.ltorg

	.global gkfn_vector4_dot_vu
	.type gkfn_vector4_dot_vu, %function
gkfn_vector4_dot_vu:
	push {lr}
	vpush {d8, d9}
.Lgk56_0:
.Lgk56_1:
.Lgk56_2:
.Lgk56_3:
	ldr r12, =0xc1e0
	add r12, r12, r10
	vldmia r12, {s16-s19}
.Lgk56_4:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk56_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk56_6:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk56_7:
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
.Lgk56_8:
	vmov.f32 s8, s19
	vmov.f32 s9, s19
	vmov.f32 s10, s19
	vmov.f32 s11, s19
.Lgk56_9:
	vadd.f32 s8, s16, s8
	vadd.f32 s9, s17, s9
	vadd.f32 s10, s18, s10
	vadd.f32 s11, s19, s11
.Lgk56_10:
	vmov.f32 s4, s8
.Lgk56_11:
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk56_12:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk56_13:
	vmov.f32 s0, s8
.Lgk56_14:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk56_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk56_16:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk56_17:
	vmov.f32 s0, s8
.Lgk56_18:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk56_19:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk56_20:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk56_21:
	vmov.f32 s0, s8
.Lgk56_22:
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk56_23:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk56_24:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk56_25:
	vmov.f32 s12, s8
.Lgk56_26:
	vmov.f32 s12, s12
.Lgk56_27:
	vmov r0, s12
.Lgk56_28:
.Lgk56_29:
.Lgk56_30:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector4_dot_vu, .-gkfn_vector4_dot_vu
	.ltorg

	.global gkfn_vector__bang
	.type gkfn_vector__bang, %function
gkfn_vector__bang:
	push {lr}
.Lgk57_0:
.Lgk57_1:
.Lgk57_2:
.Lgk57_3:
.Lgk57_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk57_5:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk57_6:
	ldr r12, =0xc1f0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk57_7:
	vsub.f32 s8, s8, s4
	vsub.f32 s9, s9, s5
	vsub.f32 s10, s10, s6
	vsub.f32 s11, s11, s7
.Lgk57_8:
	vmov.f32 s11, s15
.Lgk57_9:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk57_10:
.Lgk57_11:
.Lgk57_12:
	pop {pc}
	.size gkfn_vector__bang, .-gkfn_vector__bang
	.ltorg

	.global gkfn_vector_zero_bang
	.type gkfn_vector_zero_bang, %function
gkfn_vector_zero_bang:
	push {lr}
.Lgk58_0:
.Lgk58_1:
.Lgk58_2:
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
.Lgk58_3:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk58_4:
.Lgk58_5:
.Lgk58_6:
	pop {pc}
	.size gkfn_vector_zero_bang, .-gkfn_vector_zero_bang
	.ltorg

	.global gkfn_vector_reset_bang
	.type gkfn_vector_reset_bang, %function
gkfn_vector_reset_bang:
	push {lr}
.Lgk59_0:
.Lgk59_1:
.Lgk59_2:
	mov r3, r0
.Lgk59_3:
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
.Lgk59_4:
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk59_5:
.Lgk59_6:
	ldr r12, =gk_static_16
	vldr s12, [r12]
.Lgk59_7:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk59_8:
.Lgk59_9:
.Lgk59_10:
	pop {pc}
	.size gkfn_vector_reset_bang, .-gkfn_vector_reset_bang
	.ltorg

	.global gkfn_vector_copy_bang
	.type gkfn_vector_copy_bang, %function
gkfn_vector_copy_bang:
	push {lr}
.Lgk60_0:
.Lgk60_1:
.Lgk60_2:
.Lgk60_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk60_4:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk60_5:
.Lgk60_6:
.Lgk60_7:
	pop {pc}
	.size gkfn_vector_copy_bang, .-gkfn_vector_copy_bang
	.ltorg

	.global gkfn_matrix_copy_bang
	.type gkfn_matrix_copy_bang, %function
gkfn_matrix_copy_bang:
	push {lr}
.Lgk61_0:
.Lgk61_1:
.Lgk61_2:
.Lgk61_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk61_4:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s8-s11}
.Lgk61_5:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk61_6:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s0-s3}
.Lgk61_7:
.Lgk61_8:
.Lgk61_9:
.Lgk61_10:
.Lgk61_11:
.Lgk61_12:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk61_13:
.Lgk61_14:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s8-s11}
.Lgk61_15:
.Lgk61_16:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk61_17:
.Lgk61_18:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk61_19:
.Lgk61_20:
.Lgk61_21:
.Lgk61_22:
	pop {pc}
	.size gkfn_matrix_copy_bang, .-gkfn_matrix_copy_bang
	.ltorg

	.global gkfn_vector_plusfloat_bang
	.type gkfn_vector_plusfloat_bang, %function
gkfn_vector_plusfloat_bang:
	push {lr}
	vpush {d8, d9}
.Lgk62_0:
.Lgk62_1:
.Lgk62_2:
.Lgk62_3:
.Lgk62_4:
	ldr r12, =0xc220
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk62_5:
	vmov s0, r2
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk62_6:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk62_7:
	vmov.f32 s16, s12
	vmov.f32 s17, s12
	vmov.f32 s18, s12
	vmov.f32 s19, s12
.Lgk62_8:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk62_9:
	vmov.f32 s7, s19
.Lgk62_10:
	vmov.f32 s12, s0
	vmov.f32 s13, s0
	vmov.f32 s14, s0
	vmov.f32 s15, s0
.Lgk62_11:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk62_12:
	vmov.f32 s4, s12
	vmov.f32 s5, s13
	vmov.f32 s6, s14
.Lgk62_13:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk62_14:
.Lgk62_15:
.Lgk62_16:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_plusfloat_bang, .-gkfn_vector_plusfloat_bang
	.ltorg

	.global gkfn_vector_star_bang
	.type gkfn_vector_star_bang, %function
gkfn_vector_star_bang:
	push {lr}
	vpush {d8, d9}
.Lgk63_0:
.Lgk63_1:
.Lgk63_2:
.Lgk63_3:
.Lgk63_4:
	ldr r12, =0xc230
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk63_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk63_6:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk63_7:
	vmov.f32 s16, s12
	vmov.f32 s17, s12
	vmov.f32 s18, s12
	vmov.f32 s19, s12
.Lgk63_8:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk63_9:
	vmov.f32 s3, s19
.Lgk63_10:
	vmul.f32 s12, s8, s4
	vmul.f32 s13, s9, s5
	vmul.f32 s14, s10, s6
	vmul.f32 s15, s11, s7
.Lgk63_11:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk63_12:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk63_13:
.Lgk63_14:
.Lgk63_15:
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
.Lgk64_0:
.Lgk64_1:
.Lgk64_2:
.Lgk64_3:
.Lgk64_4:
.Lgk64_5:
	ldr r12, =0xc240
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk64_6:
	vmov s20, r3
	mov r12, #0
	vmov s21, r12
	vmov s22, r12
	vmov s23, r12
.Lgk64_7:
	add r12, r10, r2
	vldmia r12, {s0-s3}
.Lgk64_8:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk64_9:
	vmov.f32 s24, s8
	vmov.f32 s25, s8
	vmov.f32 s26, s8
	vmov.f32 s27, s8
.Lgk64_10:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk64_11:
	vmov.f32 s19, s27
.Lgk64_12:
	vmov.f32 s8, s11
	vmov.f32 s9, s11
	vmov.f32 s10, s11
	vmov.f32 s11, s11
.Lgk64_13:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk64_14:
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
.Lgk64_15:
	vmov.f32 s8, s20
	vmov.f32 s9, s20
	vmov.f32 s10, s20
	vmov.f32 s11, s20
.Lgk64_16:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk64_17:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk64_18:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk64_19:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk64_20:
.Lgk64_21:
.Lgk64_22:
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
.Lgk65_0:
.Lgk65_1:
.Lgk65_2:
.Lgk65_3:
.Lgk65_4:
	ldr r12, =0xc250
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk65_5:
	add r12, r10, r2
	vldmia r12, {s0-s3}
.Lgk65_6:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk65_7:
	vmov.f32 s4, s1
	vmov.f32 s5, s1
	vmov.f32 s6, s1
	vmov.f32 s7, s1
.Lgk65_8:
	vdiv.f32 s12, s12, s4
	vdiv.f32 s13, s13, s5
	vdiv.f32 s14, s14, s6
	vdiv.f32 s15, s15, s7
.Lgk65_9:
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk65_10:
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk65_11:
	vmov.f32 s19, s7
.Lgk65_12:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk65_13:
	add r12, r10, r1
	vldr s20, [r12]
.Lgk65_14:
	add r12, r10, r2
	vldr s24, [r12]
.Lgk65_15:
	ldr r12, =gk_static_17
	vldr s28, [r12]
.Lgk65_16:
	vcmp.f32 s28, s24
	vmrs apsr_nzcv, fpscr
	beq .Lgk65_20
.Lgk65_17:
.Lgk65_18:
	vdiv.f32 s20, s20, s24
.Lgk65_19:
	b .Lgk65_29
.Lgk65_20:
	ldr r3, =0x7f7fffff
.Lgk65_21:
	ldr r2, =0x80000000
.Lgk65_22:
	vmov r1, s20
.Lgk65_23:
	and r1, r1, r2
.Lgk65_24:
	eor r3, r3, r1
.Lgk65_25:
	vmov r1, s24
.Lgk65_26:
	and r1, r1, r2
.Lgk65_27:
	eor r3, r3, r1
.Lgk65_28:
	vmov s20, r3
.Lgk65_29:
.Lgk65_30:
.Lgk65_31:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk65_32:
	vmov.f32 s17, s13
.Lgk65_33:
	nop
.Lgk65_34:
	nop
.Lgk65_35:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk65_36:
	vmov.f32 s0, s2
	vmov.f32 s1, s2
	vmov.f32 s2, s2
	vmov.f32 s3, s2
.Lgk65_37:
	vdiv.f32 s12, s12, s0
	vdiv.f32 s13, s13, s1
	vdiv.f32 s14, s14, s2
	vdiv.f32 s15, s15, s3
.Lgk65_38:
	vmov.f32 s0, s20
.Lgk65_39:
.Lgk65_40:
	vmov.f32 s0, s0
	vmov.f32 s1, s0
	vmov.f32 s2, s0
	vmov.f32 s3, s0
.Lgk65_41:
	vadd.f32 s0, s8, s0
	vadd.f32 s1, s9, s1
	vadd.f32 s2, s10, s2
	vadd.f32 s3, s11, s3
.Lgk65_42:
	vmov.f32 s16, s0
.Lgk65_43:
.Lgk65_44:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk65_45:
	vmov.f32 s18, s14
.Lgk65_46:
	nop
.Lgk65_47:
	nop
.Lgk65_48:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk65_49:
.Lgk65_50:
.Lgk65_51:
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
.Lgk66_0:
.Lgk66_1:
.Lgk66_2:
.Lgk66_3:
.Lgk66_4:
	ldr r12, =0xc260
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk66_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk66_6:
	vmov s4, r2
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk66_7:
	vmov.f32 s0, s12
	vmov.f32 s1, s12
	vmov.f32 s2, s12
	vmov.f32 s3, s12
.Lgk66_8:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk66_9:
	vmov.f32 s11, s3
.Lgk66_10:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk66_11:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk66_12:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk66_13:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk66_14:
.Lgk66_15:
.Lgk66_16:
	pop {pc}
	.size gkfn_vector_float_star_bang, .-gkfn_vector_float_star_bang
	.ltorg

	.global gkfn_vector_average_bang
	.type gkfn_vector_average_bang, %function
gkfn_vector_average_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk67_0:
.Lgk67_1:
.Lgk67_2:
.Lgk67_3:
.Lgk67_4:
	ldr r12, =0xc270
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk67_5:
	ldr r3, =0x3f000000
.Lgk67_6:
.Lgk67_7:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk67_8:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk67_9:
	vmov s0, r3
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk67_10:
.Lgk67_11:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk67_12:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk67_13:
	vmov.f32 s19, s23
.Lgk67_14:
	vmov.f32 s12, s0
	vmov.f32 s13, s0
	vmov.f32 s14, s0
	vmov.f32 s15, s0
.Lgk67_15:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk67_16:
	vmov.f32 s8, s0
	vmov.f32 s9, s0
	vmov.f32 s10, s0
	vmov.f32 s11, s0
.Lgk67_17:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk67_18:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk67_19:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk67_20:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk67_21:
.Lgk67_22:
.Lgk67_23:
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
.Lgk68_0:
.Lgk68_1:
.Lgk68_2:
.Lgk68_3:
.Lgk68_4:
.Lgk68_5:
	ldr r12, =0xc280
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk68_6:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk68_7:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk68_8:
	vmov s0, r3
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk68_9:
	vmov.f32 s20, s8
	vmov.f32 s21, s8
	vmov.f32 s22, s8
	vmov.f32 s23, s8
.Lgk68_10:
	vadd.f32 s20, s8, s20
	vadd.f32 s21, s9, s21
	vadd.f32 s22, s10, s22
	vadd.f32 s23, s11, s23
.Lgk68_11:
	vmov.f32 s19, s23
.Lgk68_12:
	vmov.f32 s0, s0
	vmov.f32 s1, s0
	vmov.f32 s2, s0
	vmov.f32 s3, s0
.Lgk68_13:
	vmul.f32 s12, s12, s0
	vmul.f32 s13, s13, s1
	vmul.f32 s14, s14, s2
	vmul.f32 s15, s15, s3
.Lgk68_14:
	vmov.f32 s8, s11
	vmov.f32 s9, s11
	vmov.f32 s10, s11
	vmov.f32 s11, s11
.Lgk68_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk68_16:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk68_17:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk68_18:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk68_19:
.Lgk68_20:
.Lgk68_21:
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
.Lgk69_0:
.Lgk69_1:
.Lgk69_2:
.Lgk69_3:
.Lgk69_4:
.Lgk69_5:
	ldr r12, =0xc290
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk69_6:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk69_7:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk69_8:
	vmov s0, r3
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk69_9:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk69_10:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk69_11:
	vmov.f32 s19, s23
.Lgk69_12:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk69_13:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk69_14:
	vmov.f32 s8, s0
	vmov.f32 s9, s0
	vmov.f32 s10, s0
	vmov.f32 s11, s0
.Lgk69_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk69_16:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk69_17:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk69_18:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk69_19:
.Lgk69_20:
.Lgk69_21:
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
.Lgk70_0:
.Lgk70_1:
.Lgk70_2:
.Lgk70_3:
.Lgk70_4:
	ldr r12, =0xc2a0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk70_5:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk70_6:
	vmov.f32 s4, s11
	vmov.f32 s5, s11
	vmov.f32 s6, s11
	vmov.f32 s7, s11
.Lgk70_7:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk70_8:
	vdiv.f32 s12, s4, s12
	vdiv.f32 s13, s5, s13
	vdiv.f32 s14, s6, s14
	vdiv.f32 s15, s7, s15
.Lgk70_9:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk70_10:
	vmov.f32 s16, s8
	vmov.f32 s17, s8
	vmov.f32 s18, s8
	vmov.f32 s19, s8
.Lgk70_11:
	vadd.f32 s16, s8, s16
	vadd.f32 s17, s9, s17
	vadd.f32 s18, s10, s18
	vadd.f32 s19, s11, s19
.Lgk70_12:
	vmov.f32 s3, s19
.Lgk70_13:
.Lgk70_14:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk70_15:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk70_16:
	nop
.Lgk70_17:
	nop
.Lgk70_18:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk70_19:
.Lgk70_20:
.Lgk70_21:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_float_sl_bang, .-gkfn_vector_float_sl_bang
	.ltorg

	.global gkfn_vector_negate_bang
	.type gkfn_vector_negate_bang, %function
gkfn_vector_negate_bang:
	push {lr}
.Lgk71_0:
.Lgk71_1:
.Lgk71_2:
.Lgk71_3:
	ldr r12, =0xc2b0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk71_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk71_5:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk71_6:
	vmov.f32 s4, s8
	vmov.f32 s5, s9
	vmov.f32 s6, s10
.Lgk71_7:
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk71_8:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk71_9:
	vmov.f32 s7, s11
.Lgk71_10:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk71_11:
.Lgk71_12:
.Lgk71_13:
	pop {pc}
	.size gkfn_vector_negate_bang, .-gkfn_vector_negate_bang
	.ltorg

	.global gkfn_vector_negate_in_place_bang
	.type gkfn_vector_negate_in_place_bang, %function
gkfn_vector_negate_in_place_bang:
	push {lr}
.Lgk72_0:
.Lgk72_1:
.Lgk72_2:
	ldr r12, =0xc2c0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk72_3:
	add r12, r10, r0
	vldmia r12, {s8-s11}
.Lgk72_4:
	vsub.f32 s12, s12, s8
	vsub.f32 s13, s13, s9
	vsub.f32 s14, s14, s10
	vsub.f32 s15, s15, s11
.Lgk72_5:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk72_6:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk72_7:
.Lgk72_8:
.Lgk72_9:
	pop {pc}
	.size gkfn_vector_negate_in_place_bang, .-gkfn_vector_negate_in_place_bang
	.ltorg

	.global gkfn_vector_eq
	.type gkfn_vector_eq, %function
gkfn_vector_eq:
	push {lr}
.Lgk73_0:
.Lgk73_1:
.Lgk73_2:
.Lgk73_3:
	ldr r3, =0xffff
.Lgk73_4:
.Lgk73_5:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk73_6:
.Lgk73_7:
.Lgk73_8:
	lsl r3, r3, #16
.Lgk73_9:
.Lgk73_10:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk73_11:
.Lgk73_12:
	ldr r2, =0x0
.Lgk73_13:
.Lgk73_14:
	vmov s4, r2
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk73_15:
	ldr r2, =0x0
.Lgk73_16:
.Lgk73_17:
	vmov s0, r2
	mov r12, #0
	vmov s1, r12
	vmov s2, r12
	vmov s3, r12
.Lgk73_18:
	push {r0, r1}
	vmov r0, s12
	vmov r1, s8
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s4, r0
	vmov r0, s13
	vmov r1, s9
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s5, r0
	vmov r0, s14
	vmov r1, s10
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s6, r0
	vmov r0, s15
	vmov r1, s11
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s7, r0
	pop {r0, r1}
.Lgk73_19:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	ldrh r0, [sp, #0]
	strh r0, [sp, #0]
	ldrh r0, [sp, #4]
	strh r0, [sp, #2]
	ldrh r0, [sp, #0]
	strh r0, [sp, #4]
	ldrh r0, [sp, #4]
	strh r0, [sp, #6]
	vldmia sp, {s12-s15}
	add sp, sp, #16
	pop {r0}
.Lgk73_20:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	ldrh r0, [sp, #0]
	strh r0, [sp, #0]
	ldrh r0, [sp, #4]
	strh r0, [sp, #2]
	ldrh r0, [sp, #0]
	strh r0, [sp, #4]
	ldrh r0, [sp, #4]
	strh r0, [sp, #6]
	vldmia sp, {s4-s7}
	add sp, sp, #16
	pop {r0}
.Lgk73_21:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	ldrh r0, [sp, #4]
	strh r0, [sp, #4]
	ldrh r0, [sp, #8]
	strh r0, [sp, #6]
	ldrh r0, [sp, #4]
	strh r0, [sp, #8]
	ldrh r0, [sp, #8]
	strh r0, [sp, #10]
	vldmia sp, {s12-s15}
	add sp, sp, #16
	pop {r0}
.Lgk73_22:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	ldrh r0, [sp, #4]
	strh r0, [sp, #4]
	ldrh r0, [sp, #8]
	strh r0, [sp, #6]
	ldrh r0, [sp, #4]
	strh r0, [sp, #8]
	ldrh r0, [sp, #8]
	strh r0, [sp, #10]
	vldmia sp, {s4-s7}
	add sp, sp, #16
	pop {r0}
.Lgk73_23:
	push {r0, r1}
	sub sp, sp, #32
	vstmia sp, {s12-s15}
	mov r0, #0
	strb r0, [sp, #16]
	mov r0, #0
	strb r0, [sp, #17]
	mov r0, #0
	strb r0, [sp, #18]
	mov r0, #0
	strb r0, [sp, #19]
	ldrh r0, [sp, #0]
	strh r0, [sp, #20]
	ldrh r0, [sp, #0]
	lsr r0, r0, #8
	strb r0, [sp, #21]
	ldrh r0, [sp, #2]
	strh r0, [sp, #22]
	ldrh r0, [sp, #2]
	lsr r0, r0, #8
	strb r0, [sp, #23]
	ldrh r0, [sp, #4]
	strh r0, [sp, #24]
	ldrh r0, [sp, #4]
	lsr r0, r0, #8
	strb r0, [sp, #25]
	ldrh r0, [sp, #6]
	strh r0, [sp, #26]
	ldrh r0, [sp, #6]
	lsr r0, r0, #8
	strb r0, [sp, #27]
	ldrh r0, [sp, #8]
	strh r0, [sp, #28]
	ldrh r0, [sp, #8]
	lsr r0, r0, #8
	strb r0, [sp, #29]
	ldrh r0, [sp, #10]
	strh r0, [sp, #30]
	ldrh r0, [sp, #10]
	lsr r0, r0, #8
	strb r0, [sp, #31]
	vldmia sp!, {s12-s15}
	pop {r0, r1}
.Lgk73_24:
	push {r0, r1}
	sub sp, sp, #32
	vstmia sp, {s4-s7}
	mov r0, #0
	strb r0, [sp, #16]
	mov r0, #0
	strb r0, [sp, #17]
	mov r0, #0
	strb r0, [sp, #18]
	mov r0, #0
	strb r0, [sp, #19]
	ldrh r0, [sp, #0]
	strh r0, [sp, #20]
	ldrh r0, [sp, #0]
	lsr r0, r0, #8
	strb r0, [sp, #21]
	ldrh r0, [sp, #2]
	strh r0, [sp, #22]
	ldrh r0, [sp, #2]
	lsr r0, r0, #8
	strb r0, [sp, #23]
	ldrh r0, [sp, #4]
	strh r0, [sp, #24]
	ldrh r0, [sp, #4]
	lsr r0, r0, #8
	strb r0, [sp, #25]
	ldrh r0, [sp, #6]
	strh r0, [sp, #26]
	ldrh r0, [sp, #6]
	lsr r0, r0, #8
	strb r0, [sp, #27]
	ldrh r0, [sp, #8]
	strh r0, [sp, #28]
	ldrh r0, [sp, #8]
	lsr r0, r0, #8
	strb r0, [sp, #29]
	ldrh r0, [sp, #10]
	strh r0, [sp, #30]
	ldrh r0, [sp, #10]
	lsr r0, r0, #8
	strb r0, [sp, #31]
	vldmia sp!, {s4-s7}
	pop {r0, r1}
.Lgk73_25:
	sub sp, sp, #32
	vstmia sp, {s4-s7}
	add r12, sp, #16
	vstmia r12, {s12-s15}
	vldr s4, [sp, #0]
	vldr s5, [sp, #4]
	vldr s6, [sp, #16]
	vldr s7, [sp, #20]
	add sp, sp, #32
.Lgk73_26:
.Lgk73_27:
	vmov r2, s4
.Lgk73_28:
.Lgk73_29:
	orr r2, r2, r3
.Lgk73_30:
	mov r3, r2
.Lgk73_31:
.Lgk73_32:
	ldr r2, =0x1
.Lgk73_33:
	add r3, r3, r2
.Lgk73_34:
.Lgk73_35:
	ldr r2, =0x0
.Lgk73_36:
	mov r0, r11
.Lgk73_37:
	cmp r3, r2
	bne .Lgk73_40
.Lgk73_38:
	add r0, r11, #8
.Lgk73_39:
.Lgk73_40:
.Lgk73_41:
.Lgk73_42:
.Lgk73_43:
.Lgk73_44:
.Lgk73_45:
.Lgk73_46:
.Lgk73_47:
.Lgk73_48:
	pop {pc}
	.size gkfn_vector_eq, .-gkfn_vector_eq
	.ltorg

	.global gkfn_vector_delta
	.type gkfn_vector_delta, %function
gkfn_vector_delta:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk74_0:
.Lgk74_1:
.Lgk74_2:
.Lgk74_3:
	ldr r12, =0xc2d0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk74_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk74_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk74_6:
	vsub.f32 s4, s0, s4
	vsub.f32 s5, s1, s5
	vsub.f32 s6, s2, s6
	vsub.f32 s7, s3, s7
.Lgk74_7:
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
.Lgk74_8:
	vsub.f32 s20, s20, s4
	vsub.f32 s21, s21, s5
	vsub.f32 s22, s22, s6
	vsub.f32 s23, s23, s7
.Lgk74_9:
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
.Lgk74_10:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk74_11:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk74_12:
	vmov.f32 s15, s3
.Lgk74_13:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk74_14:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk74_15:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk74_16:
	vmov.f32 s15, s3
.Lgk74_17:
	vmov.f32 s4, s6
	vmov.f32 s5, s6
	vmov.f32 s6, s6
	vmov.f32 s7, s6
.Lgk74_18:
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk74_19:
	vadd.f32 s4, s12, s4
	vadd.f32 s5, s13, s5
	vadd.f32 s6, s14, s6
	vadd.f32 s7, s15, s7
.Lgk74_20:
	vmov.f32 s19, s7
.Lgk74_21:
	vmov.f32 s12, s19
	vmov.f32 s13, s19
	vmov.f32 s14, s19
	vmov.f32 s15, s19
.Lgk74_22:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk74_23:
	vmov.f32 s16, s12
.Lgk74_24:
	vmov.f32 s12, s16
.Lgk74_25:
	vmov r0, s12
.Lgk74_26:
.Lgk74_27:
.Lgk74_28:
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
.Lgk75_0:
.Lgk75_1:
.Lgk75_2:
.Lgk75_3:
.Lgk75_4:
	ldr r12, =0xc2e0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk75_5:
	vmov s16, r2
	mov r12, #0
	vmov s17, r12
	vmov s18, r12
	vmov s19, r12
.Lgk75_6:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk75_7:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk75_8:
	vmov.f32 s24, s12
	vmov.f32 s25, s12
	vmov.f32 s26, s12
	vmov.f32 s27, s12
.Lgk75_9:
	vadd.f32 s24, s12, s24
	vadd.f32 s25, s13, s25
	vadd.f32 s26, s14, s26
	vadd.f32 s27, s15, s27
.Lgk75_10:
	vmov.f32 s11, s27
.Lgk75_11:
	vmov.f32 s24, s16
	vmov.f32 s25, s16
	vmov.f32 s26, s16
	vmov.f32 s27, s16
.Lgk75_12:
	vsub.f32 s24, s12, s24
	vsub.f32 s25, s13, s25
	vsub.f32 s26, s14, s26
	vsub.f32 s27, s15, s27
.Lgk75_13:
	vmov.f32 s20, s24
.Lgk75_14:
	vsub.f32 s12, s8, s4
	vsub.f32 s13, s9, s5
	vsub.f32 s14, s10, s6
	vsub.f32 s15, s11, s7
.Lgk75_15:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk75_16:
	vmov.f32 s12, s16
	vmov.f32 s13, s16
	vmov.f32 s14, s16
	vmov.f32 s15, s16
.Lgk75_17:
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
.Lgk75_18:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk75_19:
	vmov.f32 s12, s20
	vmov.f32 s13, s20
	vmov.f32 s14, s20
	vmov.f32 s15, s20
.Lgk75_20:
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
.Lgk75_21:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk75_22:
	vadd.f32 s12, s4, s0
	vadd.f32 s13, s5, s1
	vadd.f32 s14, s6, s2
	vadd.f32 s15, s7, s3
.Lgk75_23:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk75_24:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk75_25:
.Lgk75_26:
.Lgk75_27:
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
.Lgk76_0:
.Lgk76_1:
.Lgk76_2:
.Lgk76_3:
.Lgk76_4:
.Lgk76_5:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk76_6:
.Lgk76_7:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk76_8:
	vsub.f32 s12, s12, s8
.Lgk76_9:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk76_10:
.Lgk76_11:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk76_12:
	vsub.f32 s8, s8, s4
.Lgk76_13:
.Lgk76_14:
.Lgk76_15:
	ldr r12, =gk_static_18
	vldr s4, [r12]
.Lgk76_16:
	mov r1, r11
.Lgk76_17:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk76_20
.Lgk76_18:
	add r1, r11, #8
.Lgk76_19:
.Lgk76_20:
.Lgk76_21:
	mov r8, r11
.Lgk76_22:
	cmp r1, r8
	bne .Lgk76_29
.Lgk76_23:
	ldr r12, =gk_static_19
	vldr s4, [r12]
.Lgk76_24:
	mov r1, r11
.Lgk76_25:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk76_28
.Lgk76_26:
	add r1, r11, #8
.Lgk76_27:
.Lgk76_28:
.Lgk76_29:
	mov r8, r11
.Lgk76_30:
	cmp r1, r8
	beq .Lgk76_115
.Lgk76_31:
.Lgk76_32:
	vmov s4, r3
.Lgk76_33:
	vmul.f32 s12, s12, s4
.Lgk76_34:
.Lgk76_35:
.Lgk76_36:
	vmov s4, r3
.Lgk76_37:
	vmul.f32 s8, s8, s4
.Lgk76_38:
.Lgk76_39:
	vmov.f32 s4, s12
.Lgk76_40:
	vmul.f32 s4, s4, s12
.Lgk76_41:
.Lgk76_42:
	vmov.f32 s0, s8
.Lgk76_43:
	vmul.f32 s0, s0, s8
.Lgk76_44:
	vadd.f32 s4, s4, s0
.Lgk76_45:
	ldr r3, =0x0
.Lgk76_46:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk76_47:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk76_58
.Lgk76_48:
	vmov.f32 s4, s12
.Lgk76_49:
	vmul.f32 s4, s4, s12
.Lgk76_50:
.Lgk76_51:
	vmov.f32 s0, s8
.Lgk76_52:
	vmul.f32 s0, s0, s8
.Lgk76_53:
	vadd.f32 s4, s4, s0
.Lgk76_54:
	ldr r12, =gk_static_20
	vldr s0, [r12]
.Lgk76_55:
	vsub.f32 s0, s0, s4
.Lgk76_56:
	vmov r3, s0
.Lgk76_57:
	b .Lgk76_65
.Lgk76_58:
	vmov.f32 s4, s12
.Lgk76_59:
	vmul.f32 s4, s4, s12
.Lgk76_60:
.Lgk76_61:
	vmov.f32 s0, s8
.Lgk76_62:
	vmul.f32 s0, s0, s8
.Lgk76_63:
	vadd.f32 s4, s4, s0
.Lgk76_64:
	vmov r3, s4
.Lgk76_65:
	vmov s4, r3
.Lgk76_66:
	vsqrt.f32 s4, s4
.Lgk76_67:
.Lgk76_68:
	vmov s0, r2
.Lgk76_69:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk76_80
.Lgk76_70:
	add r12, r10, r0
	vldr s4, [r12]
.Lgk76_71:
.Lgk76_72:
	vadd.f32 s4, s4, s12
.Lgk76_73:
	add r12, r10, r0
	vstr s4, [r12]
.Lgk76_74:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk76_75:
.Lgk76_76:
	vadd.f32 s12, s12, s8
.Lgk76_77:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk76_78:
	vmov r3, s12
.Lgk76_79:
	b .Lgk76_110
.Lgk76_80:
	vmov s0, r2
.Lgk76_81:
	ldr r12, =gk_static_21
	vldr s16, [r12]
.Lgk76_82:
	vcmp.f32 s16, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk76_86
.Lgk76_83:
.Lgk76_84:
	vdiv.f32 s0, s0, s4
.Lgk76_85:
	b .Lgk76_95
.Lgk76_86:
	ldr r3, =0x7f7fffff
.Lgk76_87:
	ldr r2, =0x80000000
.Lgk76_88:
	vmov r1, s0
.Lgk76_89:
	and r1, r1, r2
.Lgk76_90:
	eor r3, r3, r1
.Lgk76_91:
	vmov r1, s4
.Lgk76_92:
	and r1, r1, r2
.Lgk76_93:
	eor r3, r3, r1
.Lgk76_94:
	vmov s0, r3
.Lgk76_95:
.Lgk76_96:
	add r12, r10, r0
	vldr s4, [r12]
.Lgk76_97:
.Lgk76_98:
	vmov.f32 s16, s0
.Lgk76_99:
	vmul.f32 s16, s16, s12
.Lgk76_100:
	vadd.f32 s4, s4, s16
.Lgk76_101:
	add r12, r10, r0
	vstr s4, [r12]
.Lgk76_102:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk76_103:
.Lgk76_104:
.Lgk76_105:
	vmul.f32 s0, s0, s8
.Lgk76_106:
	vadd.f32 s12, s12, s0
.Lgk76_107:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk76_108:
.Lgk76_109:
	vmov r3, s12
.Lgk76_110:
.Lgk76_111:
.Lgk76_112:
.Lgk76_113:
.Lgk76_114:
	b .Lgk76_116
.Lgk76_115:
	mov r3, r11
.Lgk76_116:
.Lgk76_117:
.Lgk76_118:
.Lgk76_119:
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_seek_2d_xz_smooth_bang, .-gkfn_vector_seek_2d_xz_smooth_bang
	.ltorg

	.global gkfn_vector_seek_2d_yz_smooth_bang
	.type gkfn_vector_seek_2d_yz_smooth_bang, %function
gkfn_vector_seek_2d_yz_smooth_bang:
	push {r8, lr}
	vpush {d8, d9}
.Lgk77_0:
.Lgk77_1:
.Lgk77_2:
.Lgk77_3:
.Lgk77_4:
.Lgk77_5:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk77_6:
.Lgk77_7:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk77_8:
	vsub.f32 s12, s12, s8
.Lgk77_9:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk77_10:
.Lgk77_11:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk77_12:
	vsub.f32 s8, s8, s4
.Lgk77_13:
.Lgk77_14:
.Lgk77_15:
	ldr r12, =gk_static_22
	vldr s4, [r12]
.Lgk77_16:
	mov r1, r11
.Lgk77_17:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk77_20
.Lgk77_18:
	add r1, r11, #8
.Lgk77_19:
.Lgk77_20:
.Lgk77_21:
	mov r8, r11
.Lgk77_22:
	cmp r1, r8
	bne .Lgk77_29
.Lgk77_23:
	ldr r12, =gk_static_23
	vldr s4, [r12]
.Lgk77_24:
	mov r1, r11
.Lgk77_25:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk77_28
.Lgk77_26:
	add r1, r11, #8
.Lgk77_27:
.Lgk77_28:
.Lgk77_29:
	mov r8, r11
.Lgk77_30:
	cmp r1, r8
	beq .Lgk77_119
.Lgk77_31:
.Lgk77_32:
	vmov s4, r3
.Lgk77_33:
	vmul.f32 s12, s12, s4
.Lgk77_34:
.Lgk77_35:
.Lgk77_36:
	vmov s4, r3
.Lgk77_37:
	vmul.f32 s8, s8, s4
.Lgk77_38:
.Lgk77_39:
	vmov.f32 s4, s12
.Lgk77_40:
	vmul.f32 s4, s4, s12
.Lgk77_41:
.Lgk77_42:
	vmov.f32 s0, s8
.Lgk77_43:
	vmul.f32 s0, s0, s8
.Lgk77_44:
	vadd.f32 s4, s4, s0
.Lgk77_45:
	ldr r3, =0x0
.Lgk77_46:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk77_47:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk77_58
.Lgk77_48:
	vmov.f32 s4, s12
.Lgk77_49:
	vmul.f32 s4, s4, s12
.Lgk77_50:
.Lgk77_51:
	vmov.f32 s0, s8
.Lgk77_52:
	vmul.f32 s0, s0, s8
.Lgk77_53:
	vadd.f32 s4, s4, s0
.Lgk77_54:
	ldr r12, =gk_static_24
	vldr s0, [r12]
.Lgk77_55:
	vsub.f32 s0, s0, s4
.Lgk77_56:
	vmov r3, s0
.Lgk77_57:
	b .Lgk77_65
.Lgk77_58:
	vmov.f32 s4, s12
.Lgk77_59:
	vmul.f32 s4, s4, s12
.Lgk77_60:
.Lgk77_61:
	vmov.f32 s0, s8
.Lgk77_62:
	vmul.f32 s0, s0, s8
.Lgk77_63:
	vadd.f32 s4, s4, s0
.Lgk77_64:
	vmov r3, s4
.Lgk77_65:
	vmov s4, r3
.Lgk77_66:
	vsqrt.f32 s4, s4
.Lgk77_67:
.Lgk77_68:
	vmov s0, r2
.Lgk77_69:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk77_82
.Lgk77_70:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk77_71:
.Lgk77_72:
	vadd.f32 s4, s4, s12
.Lgk77_73:
	add r12, r10, r0
	add r12, r12, #4
	vstr s4, [r12]
.Lgk77_74:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk77_75:
.Lgk77_76:
	vadd.f32 s12, s12, s8
.Lgk77_77:
.Lgk77_78:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk77_79:
.Lgk77_80:
	vmov r3, s12
.Lgk77_81:
	b .Lgk77_114
.Lgk77_82:
	vmov s0, r2
.Lgk77_83:
	ldr r12, =gk_static_25
	vldr s16, [r12]
.Lgk77_84:
	vcmp.f32 s16, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk77_88
.Lgk77_85:
.Lgk77_86:
	vdiv.f32 s0, s0, s4
.Lgk77_87:
	b .Lgk77_97
.Lgk77_88:
	ldr r3, =0x7f7fffff
.Lgk77_89:
	ldr r2, =0x80000000
.Lgk77_90:
	vmov r1, s0
.Lgk77_91:
	and r1, r1, r2
.Lgk77_92:
	eor r3, r3, r1
.Lgk77_93:
	vmov r1, s4
.Lgk77_94:
	and r1, r1, r2
.Lgk77_95:
	eor r3, r3, r1
.Lgk77_96:
	vmov s0, r3
.Lgk77_97:
.Lgk77_98:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk77_99:
.Lgk77_100:
	vmov.f32 s16, s0
.Lgk77_101:
	vmul.f32 s16, s16, s12
.Lgk77_102:
	vadd.f32 s4, s4, s16
.Lgk77_103:
	add r12, r10, r0
	add r12, r12, #4
	vstr s4, [r12]
.Lgk77_104:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk77_105:
.Lgk77_106:
.Lgk77_107:
	vmul.f32 s0, s0, s8
.Lgk77_108:
	vadd.f32 s12, s12, s0
.Lgk77_109:
.Lgk77_110:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk77_111:
.Lgk77_112:
.Lgk77_113:
	vmov r3, s12
.Lgk77_114:
.Lgk77_115:
.Lgk77_116:
.Lgk77_117:
.Lgk77_118:
	b .Lgk77_120
.Lgk77_119:
	mov r3, r11
.Lgk77_120:
.Lgk77_121:
.Lgk77_122:
.Lgk77_123:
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
.Lgk78_0:
.Lgk78_1:
.Lgk78_2:
.Lgk78_3:
.Lgk78_4:
.Lgk78_5:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk78_6:
.Lgk78_7:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk78_8:
	vsub.f32 s12, s12, s8
.Lgk78_9:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk78_10:
.Lgk78_11:
	add r12, r10, r0
	add r12, r12, #4
	vldr s4, [r12]
.Lgk78_12:
	vsub.f32 s8, s8, s4
.Lgk78_13:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk78_14:
.Lgk78_15:
	add r12, r10, r0
	add r12, r12, #8
	vldr s0, [r12]
.Lgk78_16:
	vsub.f32 s4, s4, s0
.Lgk78_17:
.Lgk78_18:
.Lgk78_19:
.Lgk78_20:
	ldr r12, =gk_static_26
	vldr s0, [r12]
.Lgk78_21:
	mov r1, r11
.Lgk78_22:
	vcmp.f32 s12, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk78_25
.Lgk78_23:
	add r1, r11, #8
.Lgk78_24:
.Lgk78_25:
.Lgk78_26:
	mov r8, r11
.Lgk78_27:
	cmp r1, r8
	bne .Lgk78_42
.Lgk78_28:
	ldr r12, =gk_static_27
	vldr s0, [r12]
.Lgk78_29:
	mov r1, r11
.Lgk78_30:
	vcmp.f32 s8, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk78_33
.Lgk78_31:
	add r1, r11, #8
.Lgk78_32:
.Lgk78_33:
.Lgk78_34:
	mov r8, r11
.Lgk78_35:
	cmp r1, r8
	bne .Lgk78_42
.Lgk78_36:
	ldr r12, =gk_static_28
	vldr s0, [r12]
.Lgk78_37:
	mov r1, r11
.Lgk78_38:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk78_41
.Lgk78_39:
	add r1, r11, #8
.Lgk78_40:
.Lgk78_41:
.Lgk78_42:
	mov r8, r11
.Lgk78_43:
	cmp r1, r8
	beq .Lgk78_159
.Lgk78_44:
.Lgk78_45:
	vmov s0, r3
.Lgk78_46:
	vmul.f32 s12, s12, s0
.Lgk78_47:
.Lgk78_48:
.Lgk78_49:
	vmov s0, r3
.Lgk78_50:
	vmul.f32 s8, s8, s0
.Lgk78_51:
.Lgk78_52:
.Lgk78_53:
	vmov s0, r3
.Lgk78_54:
	vmul.f32 s4, s4, s0
.Lgk78_55:
.Lgk78_56:
	vmov.f32 s0, s12
.Lgk78_57:
	vmul.f32 s0, s0, s12
.Lgk78_58:
.Lgk78_59:
	vmov.f32 s16, s8
.Lgk78_60:
	vmul.f32 s16, s16, s8
.Lgk78_61:
	vadd.f32 s0, s0, s16
.Lgk78_62:
.Lgk78_63:
	vmov.f32 s16, s4
.Lgk78_64:
	vmul.f32 s16, s16, s4
.Lgk78_65:
	vadd.f32 s0, s0, s16
.Lgk78_66:
	ldr r3, =0x0
.Lgk78_67:
	vmov s16, r3
	vcvt.f32.s32 s16, s16
.Lgk78_68:
	vcmp.f32 s0, s16
	vmrs apsr_nzcv, fpscr
	bge .Lgk78_83
.Lgk78_69:
	vmov.f32 s0, s12
.Lgk78_70:
	vmul.f32 s0, s0, s12
.Lgk78_71:
.Lgk78_72:
	vmov.f32 s16, s8
.Lgk78_73:
	vmul.f32 s16, s16, s8
.Lgk78_74:
	vadd.f32 s0, s0, s16
.Lgk78_75:
.Lgk78_76:
	vmov.f32 s16, s4
.Lgk78_77:
	vmul.f32 s16, s16, s4
.Lgk78_78:
	vadd.f32 s0, s0, s16
.Lgk78_79:
	ldr r12, =gk_static_29
	vldr s16, [r12]
.Lgk78_80:
	vsub.f32 s16, s16, s0
.Lgk78_81:
	vmov r3, s16
.Lgk78_82:
	b .Lgk78_94
.Lgk78_83:
	vmov.f32 s0, s12
.Lgk78_84:
	vmul.f32 s0, s0, s12
.Lgk78_85:
.Lgk78_86:
	vmov.f32 s16, s8
.Lgk78_87:
	vmul.f32 s16, s16, s8
.Lgk78_88:
	vadd.f32 s0, s0, s16
.Lgk78_89:
.Lgk78_90:
	vmov.f32 s16, s4
.Lgk78_91:
	vmul.f32 s16, s16, s4
.Lgk78_92:
	vadd.f32 s0, s0, s16
.Lgk78_93:
	vmov r3, s0
.Lgk78_94:
	vmov s0, r3
.Lgk78_95:
	vsqrt.f32 s0, s0
.Lgk78_96:
.Lgk78_97:
	vmov s16, r2
.Lgk78_98:
	vcmp.f32 s16, s0
	vmrs apsr_nzcv, fpscr
	blt .Lgk78_115
.Lgk78_99:
	add r12, r10, r0
	vldr s0, [r12]
.Lgk78_100:
.Lgk78_101:
	vadd.f32 s0, s0, s12
.Lgk78_102:
	add r12, r10, r0
	vstr s0, [r12]
.Lgk78_103:
	add r12, r10, r0
	add r12, r12, #4
	vldr s12, [r12]
.Lgk78_104:
.Lgk78_105:
	vadd.f32 s12, s12, s8
.Lgk78_106:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk78_107:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk78_108:
.Lgk78_109:
	vadd.f32 s12, s12, s4
.Lgk78_110:
.Lgk78_111:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk78_112:
.Lgk78_113:
	vmov r3, s12
.Lgk78_114:
	b .Lgk78_153
.Lgk78_115:
	vmov s16, r2
.Lgk78_116:
	ldr r12, =gk_static_30
	vldr s20, [r12]
.Lgk78_117:
	vcmp.f32 s20, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk78_121
.Lgk78_118:
.Lgk78_119:
	vdiv.f32 s16, s16, s0
.Lgk78_120:
	b .Lgk78_130
.Lgk78_121:
	ldr r3, =0x7f7fffff
.Lgk78_122:
	ldr r2, =0x80000000
.Lgk78_123:
	vmov r1, s16
.Lgk78_124:
	and r1, r1, r2
.Lgk78_125:
	eor r3, r3, r1
.Lgk78_126:
	vmov r1, s0
.Lgk78_127:
	and r1, r1, r2
.Lgk78_128:
	eor r3, r3, r1
.Lgk78_129:
	vmov s16, r3
.Lgk78_130:
.Lgk78_131:
	add r12, r10, r0
	vldr s0, [r12]
.Lgk78_132:
.Lgk78_133:
	vmov.f32 s20, s16
.Lgk78_134:
	vmul.f32 s20, s20, s12
.Lgk78_135:
	vadd.f32 s0, s0, s20
.Lgk78_136:
	add r12, r10, r0
	vstr s0, [r12]
.Lgk78_137:
	add r12, r10, r0
	add r12, r12, #4
	vldr s12, [r12]
.Lgk78_138:
.Lgk78_139:
	vmov.f32 s0, s16
.Lgk78_140:
	vmul.f32 s0, s0, s8
.Lgk78_141:
	vadd.f32 s12, s12, s0
.Lgk78_142:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk78_143:
	add r12, r10, r0
	add r12, r12, #8
	vldr s12, [r12]
.Lgk78_144:
.Lgk78_145:
.Lgk78_146:
	vmul.f32 s16, s16, s4
.Lgk78_147:
	vadd.f32 s12, s12, s16
.Lgk78_148:
.Lgk78_149:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk78_150:
.Lgk78_151:
.Lgk78_152:
	vmov r3, s12
.Lgk78_153:
.Lgk78_154:
.Lgk78_155:
.Lgk78_156:
.Lgk78_157:
.Lgk78_158:
	b .Lgk78_160
.Lgk78_159:
	mov r3, r11
.Lgk78_160:
.Lgk78_161:
.Lgk78_162:
.Lgk78_163:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_seek_3d_smooth_bang, .-gkfn_vector_seek_3d_smooth_bang
	.ltorg

	.global gkfn_seek_with_smooth
	.type gkfn_seek_with_smooth, %function
gkfn_seek_with_smooth:
	push {r4, r8, lr}
.Lgk79_0:
.Lgk79_1:
.Lgk79_2:
.Lgk79_3:
.Lgk79_4:
.Lgk79_5:
.Lgk79_6:
	vmov s12, r1
.Lgk79_7:
.Lgk79_8:
	vmov s8, r0
.Lgk79_9:
	vsub.f32 s12, s12, s8
.Lgk79_10:
.Lgk79_11:
	ldr r8, =0x0
.Lgk79_12:
	vmov s8, r8
	vcvt.f32.s32 s8, s8
.Lgk79_13:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk79_18
.Lgk79_14:
	ldr r12, =gk_static_31
	vldr s8, [r12]
.Lgk79_15:
	vsub.f32 s8, s8, s12
.Lgk79_16:
	vmov r8, s8
.Lgk79_17:
	b .Lgk79_19
.Lgk79_18:
	vmov r8, s12
.Lgk79_19:
	vmov s8, r4
.Lgk79_20:
	vmov s4, r8
.Lgk79_21:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk79_24
.Lgk79_22:
.Lgk79_23:
	b .Lgk79_48
.Lgk79_24:
.Lgk79_25:
	vmov s8, r3
.Lgk79_26:
	vmul.f32 s12, s12, s8
.Lgk79_27:
.Lgk79_28:
	ldr r12, =gk_static_32
	vldr s8, [r12]
.Lgk79_29:
	vmov s4, r2
.Lgk79_30:
	vsub.f32 s8, s8, s4
.Lgk79_31:
.Lgk79_32:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk79_36
.Lgk79_33:
	vmov.f32 s12, s8
.Lgk79_34:
	vmov r3, s8
.Lgk79_35:
	b .Lgk79_42
.Lgk79_36:
	vmov s8, r2
.Lgk79_37:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk79_41
.Lgk79_38:
	vmov s12, r2
.Lgk79_39:
	mov r3, r2
.Lgk79_40:
	b .Lgk79_42
.Lgk79_41:
	mov r3, r11
.Lgk79_42:
.Lgk79_43:
.Lgk79_44:
	vmov s8, r0
.Lgk79_45:
	vadd.f32 s12, s12, s8
.Lgk79_46:
.Lgk79_47:
	vmov r1, s12
.Lgk79_48:
.Lgk79_49:
	mov r0, r1
.Lgk79_50:
.Lgk79_51:
	pop {r4, r8, pc}
	.size gkfn_seek_with_smooth, .-gkfn_seek_with_smooth
	.ltorg

	.global gkfn_vector_identity_bang
	.type gkfn_vector_identity_bang, %function
gkfn_vector_identity_bang:
	push {lr}
.Lgk80_0:
.Lgk80_1:
.Lgk80_2:
	ldr r12, =gk_static_33
	vldr s12, [r12]
.Lgk80_3:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk80_4:
	ldr r12, =gk_static_34
	vldr s12, [r12]
.Lgk80_5:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk80_6:
	ldr r12, =gk_static_35
	vldr s12, [r12]
.Lgk80_7:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk80_8:
	ldr r12, =gk_static_36
	vldr s12, [r12]
.Lgk80_9:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk80_10:
.Lgk80_11:
.Lgk80_12:
	pop {pc}
	.size gkfn_vector_identity_bang, .-gkfn_vector_identity_bang
	.ltorg

	.global gkfn_vector_seconds
	.type gkfn_vector_seconds, %function
gkfn_vector_seconds:
	push {lr}
.Lgk81_0:
.Lgk81_1:
.Lgk81_2:
.Lgk81_3:
	ldr r12, =gk_static_37
	vldr s12, [r12]
.Lgk81_4:
.Lgk81_5:
	ldr r3, =0x12c
.Lgk81_6:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk81_7:
	vmul.f32 s12, s12, s8
.Lgk81_8:
	add r12, r10, r1
	vldr s8, [r12]
.Lgk81_9:
	vmul.f32 s12, s12, s8
.Lgk81_10:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk81_11:
	ldr r12, =gk_static_38
	vldr s12, [r12]
.Lgk81_12:
.Lgk81_13:
	ldr r3, =0x12c
.Lgk81_14:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk81_15:
	vmul.f32 s12, s12, s8
.Lgk81_16:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk81_17:
	vmul.f32 s12, s12, s8
.Lgk81_18:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk81_19:
	ldr r12, =gk_static_39
	vldr s12, [r12]
.Lgk81_20:
.Lgk81_21:
	ldr r3, =0x12c
.Lgk81_22:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk81_23:
	vmul.f32 s12, s12, s8
.Lgk81_24:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk81_25:
	vmul.f32 s12, s12, s8
.Lgk81_26:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk81_27:
.Lgk81_28:
.Lgk81_29:
	pop {pc}
	.size gkfn_vector_seconds, .-gkfn_vector_seconds
	.ltorg

	.global gkfn_vector_seconds_bang
	.type gkfn_vector_seconds_bang, %function
gkfn_vector_seconds_bang:
	push {lr}
.Lgk82_0:
.Lgk82_1:
.Lgk82_2:
	ldr r12, =gk_static_40
	vldr s12, [r12]
.Lgk82_3:
.Lgk82_4:
	ldr r3, =0x12c
.Lgk82_5:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk82_6:
	vmul.f32 s12, s12, s8
.Lgk82_7:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk82_8:
	vmul.f32 s12, s12, s8
.Lgk82_9:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk82_10:
	ldr r12, =gk_static_41
	vldr s12, [r12]
.Lgk82_11:
.Lgk82_12:
	ldr r3, =0x12c
.Lgk82_13:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk82_14:
	vmul.f32 s12, s12, s8
.Lgk82_15:
	add r12, r10, r0
	add r12, r12, #4
	vldr s8, [r12]
.Lgk82_16:
	vmul.f32 s12, s12, s8
.Lgk82_17:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk82_18:
	ldr r12, =gk_static_42
	vldr s12, [r12]
.Lgk82_19:
.Lgk82_20:
	ldr r3, =0x12c
.Lgk82_21:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk82_22:
	vmul.f32 s12, s12, s8
.Lgk82_23:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk82_24:
	vmul.f32 s12, s12, s8
.Lgk82_25:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk82_26:
.Lgk82_27:
.Lgk82_28:
	pop {pc}
	.size gkfn_vector_seconds_bang, .-gkfn_vector_seconds_bang
	.ltorg

	.global gkfn_vector_v_bang
	.type gkfn_vector_v_bang, %function
gkfn_vector_v_bang:
	push {r4, lr}
.Lgk83_0:
.Lgk83_1:
	mov r4, r0
.Lgk83_2:
	ldr r12, =__gk_symoff_vector_float_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk83_3:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk83_4:
	add r12, r10, r2
	add r12, r12, #908
	vldr s12, [r12]
.Lgk83_5:
	mov r0, r4
.Lgk83_6:
	mov r1, r4
.Lgk83_7:
	vmov r2, s12
.Lgk83_8:
.Lgk83_9:
	add r12, r10, r3
	blx r12
.Lgk83_10:
.Lgk83_11:
	mov r0, r4
.Lgk83_12:
.Lgk83_13:
	pop {r4, pc}
	.size gkfn_vector_v_bang, .-gkfn_vector_v_bang
	.ltorg

	.global gkfn_vector_v_plus_bang
	.type gkfn_vector_v_plus_bang, %function
gkfn_vector_v_plus_bang:
	push {r4, r8, lr}
.Lgk84_0:
.Lgk84_1:
	mov r4, r0
.Lgk84_2:
.Lgk84_3:
.Lgk84_4:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk84_5:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk84_6:
	add r12, r10, r3
	add r12, r12, #908
	vldr s12, [r12]
.Lgk84_7:
	mov r0, r4
.Lgk84_8:
.Lgk84_9:
.Lgk84_10:
	vmov r3, s12
.Lgk84_11:
.Lgk84_12:
	add r12, r10, r8
	blx r12
.Lgk84_13:
.Lgk84_14:
	mov r0, r4
.Lgk84_15:
.Lgk84_16:
	pop {r4, r8, pc}
	.size gkfn_vector_v_plus_bang, .-gkfn_vector_v_plus_bang
	.ltorg

	.global gkfn_vector_v_starfloat_plus_bang
	.type gkfn_vector_v_starfloat_plus_bang, %function
gkfn_vector_v_starfloat_plus_bang:
	push {r4, r8, lr}
.Lgk85_0:
.Lgk85_1:
	mov r4, r0
.Lgk85_2:
.Lgk85_3:
.Lgk85_4:
.Lgk85_5:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk85_6:
	vmov s12, r3
.Lgk85_7:
.Lgk85_8:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk85_9:
	add r12, r10, r3
	add r12, r12, #908
	vldr s8, [r12]
.Lgk85_10:
	vmul.f32 s12, s12, s8
.Lgk85_11:
	mov r0, r4
.Lgk85_12:
.Lgk85_13:
.Lgk85_14:
	vmov r3, s12
.Lgk85_15:
.Lgk85_16:
	add r12, r10, r8
	blx r12
.Lgk85_17:
.Lgk85_18:
	mov r0, r4
.Lgk85_19:
.Lgk85_20:
	pop {r4, r8, pc}
	.size gkfn_vector_v_starfloat_plus_bang, .-gkfn_vector_v_starfloat_plus_bang
	.ltorg

	.global gkfn_vector_v_plus_plus_bang
	.type gkfn_vector_v_plus_plus_bang, %function
gkfn_vector_v_plus_plus_bang:
	push {r4, r8, lr}
.Lgk86_0:
.Lgk86_1:
	mov r4, r0
.Lgk86_2:
	mov r2, r1
.Lgk86_3:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk86_4:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk86_5:
	add r12, r10, r3
	add r12, r12, #908
	vldr s12, [r12]
.Lgk86_6:
	mov r0, r4
.Lgk86_7:
	mov r1, r4
.Lgk86_8:
.Lgk86_9:
	vmov r3, s12
.Lgk86_10:
.Lgk86_11:
	add r12, r10, r8
	blx r12
.Lgk86_12:
.Lgk86_13:
	mov r0, r4
.Lgk86_14:
.Lgk86_15:
	pop {r4, r8, pc}
	.size gkfn_vector_v_plus_plus_bang, .-gkfn_vector_v_plus_plus_bang
	.ltorg

	.global gkfn_vector_v_starfloat_bang
	.type gkfn_vector_v_starfloat_bang, %function
gkfn_vector_v_starfloat_bang:
	push {lr}
.Lgk87_0:
.Lgk87_1:
.Lgk87_2:
.Lgk87_3:
.Lgk87_4:
	ldr r12, =__gk_symoff_vector_float_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk87_5:
	vmov s12, r2
.Lgk87_6:
.Lgk87_7:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk87_8:
	add r12, r10, r2
	add r12, r12, #908
	vldr s8, [r12]
.Lgk87_9:
	vmul.f32 s12, s12, s8
.Lgk87_10:
.Lgk87_11:
.Lgk87_12:
	vmov r2, s12
.Lgk87_13:
.Lgk87_14:
	add r12, r10, r3
	blx r12
.Lgk87_15:
.Lgk87_16:
.Lgk87_17:
.Lgk87_18:
	pop {pc}
	.size gkfn_vector_v_starfloat_bang, .-gkfn_vector_v_starfloat_bang
	.ltorg

	.global gkfn_vector_v_starfloat_plus_plus_bang
	.type gkfn_vector_v_starfloat_plus_plus_bang, %function
gkfn_vector_v_starfloat_plus_plus_bang:
	push {r4, r8, lr}
.Lgk88_0:
.Lgk88_1:
	mov r4, r0
.Lgk88_2:
	mov r3, r1
.Lgk88_3:
.Lgk88_4:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk88_5:
	vmov s12, r2
.Lgk88_6:
.Lgk88_7:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk88_8:
	add r12, r10, r2
	add r12, r12, #908
	vldr s8, [r12]
.Lgk88_9:
	vmul.f32 s12, s12, s8
.Lgk88_10:
	mov r0, r4
.Lgk88_11:
	mov r1, r4
.Lgk88_12:
	mov r2, r3
.Lgk88_13:
	vmov r3, s12
.Lgk88_14:
.Lgk88_15:
	add r12, r10, r8
	blx r12
.Lgk88_16:
.Lgk88_17:
	mov r0, r4
.Lgk88_18:
.Lgk88_19:
	pop {r4, r8, pc}
	.size gkfn_vector_v_starfloat_plus_plus_bang, .-gkfn_vector_v_starfloat_plus_plus_bang
	.ltorg

	.global gkfn_vector_to_ups_bang
	.type gkfn_vector_to_ups_bang, %function
gkfn_vector_to_ups_bang:
	push {lr}
.Lgk89_0:
.Lgk89_1:
.Lgk89_2:
.Lgk89_3:
	ldr r12, =0xc2f0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk89_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk89_5:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk89_6:
	add r12, r10, r3
	add r12, r12, #912
	vldr s4, [r12]
.Lgk89_7:
.Lgk89_8:
	vmov r3, s4
.Lgk89_9:
.Lgk89_10:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk89_11:
	vmov.f32 s11, s15
.Lgk89_12:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk89_13:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk89_14:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk89_15:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk89_16:
.Lgk89_17:
.Lgk89_18:
	pop {pc}
	.size gkfn_vector_to_ups_bang, .-gkfn_vector_to_ups_bang
	.ltorg

	.global gkfn_vector_from_ups_bang
	.type gkfn_vector_from_ups_bang, %function
gkfn_vector_from_ups_bang:
	push {lr}
.Lgk90_0:
.Lgk90_1:
.Lgk90_2:
.Lgk90_3:
	ldr r12, =0xc300
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk90_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk90_5:
	ldr r12, =__gk_symoff__stardisplay_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk90_6:
	add r12, r10, r3
	add r12, r12, #908
	vldr s4, [r12]
.Lgk90_7:
.Lgk90_8:
	vmov r3, s4
.Lgk90_9:
.Lgk90_10:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk90_11:
	vmov.f32 s11, s15
.Lgk90_12:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk90_13:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk90_14:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
.Lgk90_15:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk90_16:
.Lgk90_17:
.Lgk90_18:
	pop {pc}
	.size gkfn_vector_from_ups_bang, .-gkfn_vector_from_ups_bang
	.ltorg

	.global gkfn_vector_length_squared
	.type gkfn_vector_length_squared, %function
gkfn_vector_length_squared:
	push {lr}
	vpush {d8, d9}
.Lgk91_0:
.Lgk91_1:
.Lgk91_2:
	ldr r12, =0xc310
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk91_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk91_4:
	vmov.f32 s16, s11
	vmov.f32 s17, s11
	vmov.f32 s18, s11
	vmov.f32 s19, s11
.Lgk91_5:
	vadd.f32 s16, s8, s16
	vadd.f32 s17, s9, s17
	vadd.f32 s18, s10, s18
	vadd.f32 s19, s11, s19
.Lgk91_6:
	vmov.f32 s0, s16
.Lgk91_7:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk91_8:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk91_9:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk91_10:
	vmov.f32 s12, s8
.Lgk91_11:
	vmov.f32 s8, s5
	vmov.f32 s9, s5
	vmov.f32 s10, s5
	vmov.f32 s11, s5
.Lgk91_12:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk91_13:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk91_14:
	vmov.f32 s12, s8
.Lgk91_15:
	vmov.f32 s8, s6
	vmov.f32 s9, s6
	vmov.f32 s10, s6
	vmov.f32 s11, s6
.Lgk91_16:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk91_17:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk91_18:
	vmov.f32 s4, s8
.Lgk91_19:
	vmov.f32 s12, s4
.Lgk91_20:
	vmov r0, s12
.Lgk91_21:
.Lgk91_22:
.Lgk91_23:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_length_squared, .-gkfn_vector_length_squared
	.ltorg

	.global gkfn_vector_xz_length_squared
	.type gkfn_vector_xz_length_squared, %function
gkfn_vector_xz_length_squared:
	push {lr}
.Lgk92_0:
.Lgk92_1:
.Lgk92_2:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk92_3:
.Lgk92_4:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk92_5:
	vmul.f32 s12, s12, s8
.Lgk92_6:
.Lgk92_7:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk92_8:
.Lgk92_9:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk92_10:
	vmul.f32 s8, s8, s4
.Lgk92_11:
	vadd.f32 s12, s12, s8
.Lgk92_12:
	vmov r0, s12
.Lgk92_13:
.Lgk92_14:
.Lgk92_15:
	pop {pc}
	.size gkfn_vector_xz_length_squared, .-gkfn_vector_xz_length_squared
	.ltorg

	.global gkfn_vector_xz_length
	.type gkfn_vector_xz_length, %function
gkfn_vector_xz_length:
	push {lr}
.Lgk93_0:
.Lgk93_1:
.Lgk93_2:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk93_3:
.Lgk93_4:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk93_5:
	vmul.f32 s12, s12, s8
.Lgk93_6:
.Lgk93_7:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk93_8:
.Lgk93_9:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk93_10:
	vmul.f32 s8, s8, s4
.Lgk93_11:
	vadd.f32 s12, s12, s8
.Lgk93_12:
	ldr r3, =0x0
.Lgk93_13:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk93_14:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk93_29
.Lgk93_15:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk93_16:
.Lgk93_17:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk93_18:
	vmul.f32 s12, s12, s8
.Lgk93_19:
.Lgk93_20:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk93_21:
.Lgk93_22:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk93_23:
	vmul.f32 s8, s8, s4
.Lgk93_24:
	vadd.f32 s12, s12, s8
.Lgk93_25:
	ldr r12, =gk_static_43
	vldr s8, [r12]
.Lgk93_26:
	vsub.f32 s8, s8, s12
.Lgk93_27:
	vmov r3, s8
.Lgk93_28:
	b .Lgk93_40
.Lgk93_29:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk93_30:
.Lgk93_31:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk93_32:
	vmul.f32 s12, s12, s8
.Lgk93_33:
.Lgk93_34:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk93_35:
.Lgk93_36:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk93_37:
	vmul.f32 s8, s8, s4
.Lgk93_38:
	vadd.f32 s12, s12, s8
.Lgk93_39:
	vmov r3, s12
.Lgk93_40:
	vmov s12, r3
.Lgk93_41:
	vsqrt.f32 s12, s12
.Lgk93_42:
	vmov r0, s12
.Lgk93_43:
.Lgk93_44:
.Lgk93_45:
	pop {pc}
	.size gkfn_vector_xz_length, .-gkfn_vector_xz_length
	.ltorg

	.global gkfn_vector_vector_distance
	.type gkfn_vector_vector_distance, %function
gkfn_vector_vector_distance:
	push {lr}
.Lgk94_0:
.Lgk94_1:
.Lgk94_2:
.Lgk94_3:
	ldr r12, =0xc320
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk94_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk94_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk94_6:
	vsub.f32 s4, s0, s4
	vsub.f32 s5, s1, s5
	vsub.f32 s6, s2, s6
	vsub.f32 s7, s3, s7
.Lgk94_7:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk94_8:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk94_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk94_10:
	vmov.f32 s15, s3
.Lgk94_11:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk94_12:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk94_13:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk94_14:
	vmov.f32 s15, s3
.Lgk94_15:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk94_16:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk94_17:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk94_18:
	vmov.f32 s7, s3
.Lgk94_19:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk94_20:
	vsqrt.f32 s12, s12
	vsqrt.f32 s13, s13
	vsqrt.f32 s14, s14
	vsqrt.f32 s15, s15
.Lgk94_21:
	vmov.f32 s0, s11
	vmov.f32 s1, s11
	vmov.f32 s2, s11
	vmov.f32 s3, s11
.Lgk94_22:
	vadd.f32 s0, s8, s0
	vadd.f32 s1, s9, s1
	vadd.f32 s2, s10, s2
	vadd.f32 s3, s11, s3
.Lgk94_23:
	vmov.f32 s4, s0
.Lgk94_24:
.Lgk94_25:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk94_26:
	vmov.f32 s4, s12
.Lgk94_27:
	nop
.Lgk94_28:
	nop
.Lgk94_29:
	vmov.f32 s12, s4
.Lgk94_30:
	vmov r0, s12
.Lgk94_31:
.Lgk94_32:
.Lgk94_33:
	pop {pc}
	.size gkfn_vector_vector_distance, .-gkfn_vector_vector_distance
	.ltorg

	.global gkfn_vector_vector_distance_squared
	.type gkfn_vector_vector_distance_squared, %function
gkfn_vector_vector_distance_squared:
	push {lr}
.Lgk95_0:
.Lgk95_1:
.Lgk95_2:
.Lgk95_3:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk95_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk95_5:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk95_6:
	vmul.f32 s12, s12, s12
	vmul.f32 s13, s13, s13
	vmul.f32 s14, s14, s14
	vmul.f32 s15, s15, s15
.Lgk95_7:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk95_8:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk95_9:
	vmov.f32 s12, s8
.Lgk95_10:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk95_11:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk95_12:
	vmov.f32 s12, s8
.Lgk95_13:
	vmov.f32 s12, s12
.Lgk95_14:
	vmov r0, s12
.Lgk95_15:
.Lgk95_16:
.Lgk95_17:
	pop {pc}
	.size gkfn_vector_vector_distance_squared, .-gkfn_vector_vector_distance_squared
	.ltorg

	.global gkfn_vector_vector_xz_distance
	.type gkfn_vector_vector_xz_distance, %function
gkfn_vector_vector_xz_distance:
	push {lr}
.Lgk96_0:
.Lgk96_1:
.Lgk96_2:
.Lgk96_3:
	ldr r12, =0xc330
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk96_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk96_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk96_6:
	vsub.f32 s4, s0, s4
	vsub.f32 s5, s1, s5
	vsub.f32 s6, s2, s6
	vsub.f32 s7, s3, s7
.Lgk96_7:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk96_8:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk96_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk96_10:
	vmov.f32 s15, s3
.Lgk96_11:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk96_12:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk96_13:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk96_14:
	vmov.f32 s7, s3
.Lgk96_15:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk96_16:
	vsqrt.f32 s12, s12
	vsqrt.f32 s13, s13
	vsqrt.f32 s14, s14
	vsqrt.f32 s15, s15
.Lgk96_17:
	vmov.f32 s0, s11
	vmov.f32 s1, s11
	vmov.f32 s2, s11
	vmov.f32 s3, s11
.Lgk96_18:
	vadd.f32 s0, s8, s0
	vadd.f32 s1, s9, s1
	vadd.f32 s2, s10, s2
	vadd.f32 s3, s11, s3
.Lgk96_19:
	vmov.f32 s4, s0
.Lgk96_20:
.Lgk96_21:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk96_22:
	vmov.f32 s4, s12
.Lgk96_23:
	nop
.Lgk96_24:
	nop
.Lgk96_25:
	vmov.f32 s12, s4
.Lgk96_26:
	vmov r0, s12
.Lgk96_27:
.Lgk96_28:
.Lgk96_29:
	pop {pc}
	.size gkfn_vector_vector_xz_distance, .-gkfn_vector_vector_xz_distance
	.ltorg

	.global gkfn_vector_vector_xz_distance_squared
	.type gkfn_vector_vector_xz_distance_squared, %function
gkfn_vector_vector_xz_distance_squared:
	push {lr}
.Lgk97_0:
.Lgk97_1:
.Lgk97_2:
.Lgk97_3:
	add r12, r10, r0
	vldmia r12, {s12-s15}
.Lgk97_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk97_5:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk97_6:
	vmul.f32 s12, s12, s12
	vmul.f32 s13, s13, s13
	vmul.f32 s14, s14, s14
	vmul.f32 s15, s15, s15
.Lgk97_7:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk97_8:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk97_9:
	vmov.f32 s12, s8
.Lgk97_10:
	vmov.f32 s12, s12
.Lgk97_11:
	vmov r0, s12
.Lgk97_12:
.Lgk97_13:
.Lgk97_14:
	pop {pc}
	.size gkfn_vector_vector_xz_distance_squared, .-gkfn_vector_vector_xz_distance_squared
	.ltorg

	.global gkfn_vector_normalize_ret_len_bang
	.type gkfn_vector_normalize_ret_len_bang, %function
gkfn_vector_normalize_ret_len_bang:
	push {r4, r5, lr}
.Lgk98_0:
.Lgk98_1:
	mov r4, r0
.Lgk98_2:
	mov r5, r1
.Lgk98_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk98_4:
	mov r0, r4
.Lgk98_5:
.Lgk98_6:
	add r12, r10, r3
	blx r12
.Lgk98_7:
.Lgk98_8:
	vmov s12, r0
.Lgk98_9:
	vmov s8, r5
.Lgk98_10:
	ldr r12, =gk_static_44
	vldr s4, [r12]
.Lgk98_11:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk98_15
.Lgk98_12:
.Lgk98_13:
	vdiv.f32 s8, s8, s12
.Lgk98_14:
	b .Lgk98_24
.Lgk98_15:
	ldr r3, =0x7f7fffff
.Lgk98_16:
	ldr r2, =0x80000000
.Lgk98_17:
	vmov r1, s8
.Lgk98_18:
	and r1, r1, r2
.Lgk98_19:
	eor r3, r3, r1
.Lgk98_20:
	vmov r1, s12
.Lgk98_21:
	and r1, r1, r2
.Lgk98_22:
	eor r3, r3, r1
.Lgk98_23:
	vmov s8, r3
.Lgk98_24:
.Lgk98_25:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk98_26:
.Lgk98_27:
	vmul.f32 s4, s4, s8
.Lgk98_28:
	add r12, r10, r4
	vstr s4, [r12]
.Lgk98_29:
	add r12, r10, r4
	add r12, r12, #4
	vldr s4, [r12]
.Lgk98_30:
.Lgk98_31:
	vmul.f32 s4, s4, s8
.Lgk98_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s4, [r12]
.Lgk98_33:
	add r12, r10, r4
	add r12, r12, #8
	vldr s4, [r12]
.Lgk98_34:
.Lgk98_35:
	vmul.f32 s4, s4, s8
.Lgk98_36:
	add r12, r10, r4
	add r12, r12, #8
	vstr s4, [r12]
.Lgk98_37:
.Lgk98_38:
.Lgk98_39:
	vmov r0, s12
.Lgk98_40:
.Lgk98_41:
.Lgk98_42:
	pop {r4, r5, pc}
	.size gkfn_vector_normalize_ret_len_bang, .-gkfn_vector_normalize_ret_len_bang
	.ltorg

	.global gkfn_vector_normalize_copy_bang
	.type gkfn_vector_normalize_copy_bang, %function
gkfn_vector_normalize_copy_bang:
	push {r4, r5, r6, lr}
.Lgk99_0:
.Lgk99_1:
	mov r4, r0
.Lgk99_2:
	mov r5, r1
.Lgk99_3:
	mov r6, r2
.Lgk99_4:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk99_5:
	mov r0, r5
.Lgk99_6:
.Lgk99_7:
	add r12, r10, r3
	blx r12
.Lgk99_8:
.Lgk99_9:
	vmov s12, r0
.Lgk99_10:
	ldr r12, =gk_static_45
	vldr s8, [r12]
.Lgk99_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk99_17
.Lgk99_12:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk99_13:
.Lgk99_14:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk99_15:
	vmov r3, s12
.Lgk99_16:
	b .Lgk99_49
.Lgk99_17:
	vmov s8, r6
.Lgk99_18:
	ldr r12, =gk_static_46
	vldr s4, [r12]
.Lgk99_19:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk99_23
.Lgk99_20:
.Lgk99_21:
	vdiv.f32 s8, s8, s12
.Lgk99_22:
	b .Lgk99_32
.Lgk99_23:
	ldr r3, =0x7f7fffff
.Lgk99_24:
	ldr r2, =0x80000000
.Lgk99_25:
	vmov r1, s8
.Lgk99_26:
	and r1, r1, r2
.Lgk99_27:
	eor r3, r3, r1
.Lgk99_28:
	vmov r1, s12
.Lgk99_29:
	and r1, r1, r2
.Lgk99_30:
	eor r3, r3, r1
.Lgk99_31:
	vmov s8, r3
.Lgk99_32:
.Lgk99_33:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk99_34:
.Lgk99_35:
	vmul.f32 s12, s12, s8
.Lgk99_36:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk99_37:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk99_38:
.Lgk99_39:
	vmul.f32 s12, s12, s8
.Lgk99_40:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk99_41:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk99_42:
.Lgk99_43:
	vmul.f32 s12, s12, s8
.Lgk99_44:
.Lgk99_45:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk99_46:
.Lgk99_47:
.Lgk99_48:
	vmov r3, s12
.Lgk99_49:
.Lgk99_50:
	ldr r12, =gk_static_47
	vldr s12, [r12]
.Lgk99_51:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk99_52:
	mov r0, r4
.Lgk99_53:
.Lgk99_54:
	pop {r4, r5, r6, pc}
	.size gkfn_vector_normalize_copy_bang, .-gkfn_vector_normalize_copy_bang
	.ltorg

	.global gkfn_vector_xz_normalize_bang
	.type gkfn_vector_xz_normalize_bang, %function
gkfn_vector_xz_normalize_bang:
	push {r4, r5, lr}
.Lgk100_0:
.Lgk100_1:
	mov r4, r0
.Lgk100_2:
	mov r5, r1
.Lgk100_3:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk100_4:
	mov r0, r4
.Lgk100_5:
.Lgk100_6:
	add r12, r10, r3
	blx r12
.Lgk100_7:
.Lgk100_8:
	vmov s12, r0
.Lgk100_9:
	ldr r12, =gk_static_48
	vldr s8, [r12]
.Lgk100_10:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk100_38
.Lgk100_11:
	vmov s8, r5
.Lgk100_12:
	ldr r12, =gk_static_49
	vldr s4, [r12]
.Lgk100_13:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk100_17
.Lgk100_14:
.Lgk100_15:
	vdiv.f32 s8, s8, s12
.Lgk100_16:
	b .Lgk100_26
.Lgk100_17:
	ldr r3, =0x7f7fffff
.Lgk100_18:
	ldr r2, =0x80000000
.Lgk100_19:
	vmov r1, s8
.Lgk100_20:
	and r1, r1, r2
.Lgk100_21:
	eor r3, r3, r1
.Lgk100_22:
	vmov r1, s12
.Lgk100_23:
	and r1, r1, r2
.Lgk100_24:
	eor r3, r3, r1
.Lgk100_25:
	vmov s8, r3
.Lgk100_26:
.Lgk100_27:
	add r12, r10, r4
	vldr s12, [r12]
.Lgk100_28:
.Lgk100_29:
	vmul.f32 s12, s12, s8
.Lgk100_30:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk100_31:
	add r12, r10, r4
	add r12, r12, #8
	vldr s12, [r12]
.Lgk100_32:
.Lgk100_33:
	vmul.f32 s12, s12, s8
.Lgk100_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk100_35:
.Lgk100_36:
	vmov r3, s12
.Lgk100_37:
	b .Lgk100_39
.Lgk100_38:
	mov r3, r11
.Lgk100_39:
.Lgk100_40:
	mov r0, r4
.Lgk100_41:
.Lgk100_42:
	pop {r4, r5, pc}
	.size gkfn_vector_xz_normalize_bang, .-gkfn_vector_xz_normalize_bang
	.ltorg

	.global gkfn_vector_length_max_bang
	.type gkfn_vector_length_max_bang, %function
gkfn_vector_length_max_bang:
	push {r4, r5, lr}
.Lgk101_0:
.Lgk101_1:
	mov r4, r0
.Lgk101_2:
	mov r5, r1
.Lgk101_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk101_4:
	mov r0, r4
.Lgk101_5:
.Lgk101_6:
	add r12, r10, r3
	blx r12
.Lgk101_7:
.Lgk101_8:
	vmov s12, r0
.Lgk101_9:
	ldr r12, =gk_static_50
	vldr s8, [r12]
.Lgk101_10:
	mov r3, r11
.Lgk101_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk101_14
.Lgk101_12:
	add r3, r11, #8
.Lgk101_13:
.Lgk101_14:
.Lgk101_15:
	mov r2, r11
.Lgk101_16:
	cmp r3, r2
	bne .Lgk101_23
.Lgk101_17:
	vmov s8, r5
.Lgk101_18:
	mov r3, r11
.Lgk101_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk101_22
.Lgk101_20:
	add r3, r11, #8
.Lgk101_21:
.Lgk101_22:
.Lgk101_23:
	mov r2, r11
.Lgk101_24:
	cmp r3, r2
	bne .Lgk101_96
.Lgk101_25:
	vmov s8, r5
.Lgk101_26:
	ldr r12, =gk_static_51
	vldr s4, [r12]
.Lgk101_27:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk101_31
.Lgk101_28:
.Lgk101_29:
	vdiv.f32 s12, s12, s8
.Lgk101_30:
	b .Lgk101_40
.Lgk101_31:
	ldr r3, =0x7f7fffff
.Lgk101_32:
	ldr r2, =0x80000000
.Lgk101_33:
	vmov r1, s12
.Lgk101_34:
	and r1, r1, r2
.Lgk101_35:
	eor r3, r3, r1
.Lgk101_36:
	vmov r1, s8
.Lgk101_37:
	and r1, r1, r2
.Lgk101_38:
	eor r3, r3, r1
.Lgk101_39:
	vmov s12, r3
.Lgk101_40:
.Lgk101_41:
	ldr r12, =gk_static_52
	vldr s8, [r12]
.Lgk101_42:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk101_93
.Lgk101_43:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk101_44:
	ldr r12, =gk_static_53
	vldr s4, [r12]
.Lgk101_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk101_49
.Lgk101_46:
.Lgk101_47:
	vdiv.f32 s8, s8, s12
.Lgk101_48:
	b .Lgk101_58
.Lgk101_49:
	ldr r3, =0x7f7fffff
.Lgk101_50:
	ldr r2, =0x80000000
.Lgk101_51:
	vmov r1, s8
.Lgk101_52:
	and r1, r1, r2
.Lgk101_53:
	eor r3, r3, r1
.Lgk101_54:
	vmov r1, s12
.Lgk101_55:
	and r1, r1, r2
.Lgk101_56:
	eor r3, r3, r1
.Lgk101_57:
	vmov s8, r3
.Lgk101_58:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk101_59:
	add r12, r10, r4
	add r12, r12, #4
	vldr s8, [r12]
.Lgk101_60:
	ldr r12, =gk_static_54
	vldr s4, [r12]
.Lgk101_61:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk101_65
.Lgk101_62:
.Lgk101_63:
	vdiv.f32 s8, s8, s12
.Lgk101_64:
	b .Lgk101_74
.Lgk101_65:
	ldr r3, =0x7f7fffff
.Lgk101_66:
	ldr r2, =0x80000000
.Lgk101_67:
	vmov r1, s8
.Lgk101_68:
	and r1, r1, r2
.Lgk101_69:
	eor r3, r3, r1
.Lgk101_70:
	vmov r1, s12
.Lgk101_71:
	and r1, r1, r2
.Lgk101_72:
	eor r3, r3, r1
.Lgk101_73:
	vmov s8, r3
.Lgk101_74:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk101_75:
	add r12, r10, r4
	add r12, r12, #8
	vldr s8, [r12]
.Lgk101_76:
	ldr r12, =gk_static_55
	vldr s4, [r12]
.Lgk101_77:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk101_81
.Lgk101_78:
.Lgk101_79:
	vdiv.f32 s8, s8, s12
.Lgk101_80:
	b .Lgk101_90
.Lgk101_81:
	ldr r3, =0x7f7fffff
.Lgk101_82:
	ldr r2, =0x80000000
.Lgk101_83:
	vmov r1, s8
.Lgk101_84:
	and r1, r1, r2
.Lgk101_85:
	eor r3, r3, r1
.Lgk101_86:
	vmov r1, s12
.Lgk101_87:
	and r1, r1, r2
.Lgk101_88:
	eor r3, r3, r1
.Lgk101_89:
	vmov s8, r3
.Lgk101_90:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk101_91:
	vmov r3, s8
.Lgk101_92:
	b .Lgk101_94
.Lgk101_93:
	mov r3, r11
.Lgk101_94:
.Lgk101_95:
	b .Lgk101_97
.Lgk101_96:
	mov r3, r11
.Lgk101_97:
.Lgk101_98:
	mov r0, r4
.Lgk101_99:
.Lgk101_100:
	pop {r4, r5, pc}
	.size gkfn_vector_length_max_bang, .-gkfn_vector_length_max_bang
	.ltorg

	.global gkfn_vector_xz_length_max_bang
	.type gkfn_vector_xz_length_max_bang, %function
gkfn_vector_xz_length_max_bang:
	push {r4, r5, lr}
.Lgk102_0:
.Lgk102_1:
	mov r4, r0
.Lgk102_2:
	mov r5, r1
.Lgk102_3:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk102_4:
	mov r0, r4
.Lgk102_5:
.Lgk102_6:
	add r12, r10, r3
	blx r12
.Lgk102_7:
.Lgk102_8:
	vmov s12, r0
.Lgk102_9:
	ldr r12, =gk_static_56
	vldr s8, [r12]
.Lgk102_10:
	mov r3, r11
.Lgk102_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk102_14
.Lgk102_12:
	add r3, r11, #8
.Lgk102_13:
.Lgk102_14:
.Lgk102_15:
	mov r2, r11
.Lgk102_16:
	cmp r3, r2
	bne .Lgk102_23
.Lgk102_17:
	vmov s8, r5
.Lgk102_18:
	mov r3, r11
.Lgk102_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk102_22
.Lgk102_20:
	add r3, r11, #8
.Lgk102_21:
.Lgk102_22:
.Lgk102_23:
	mov r2, r11
.Lgk102_24:
	cmp r3, r2
	bne .Lgk102_82
.Lgk102_25:
	vmov s8, r5
.Lgk102_26:
	ldr r12, =gk_static_57
	vldr s4, [r12]
.Lgk102_27:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk102_31
.Lgk102_28:
.Lgk102_29:
	vdiv.f32 s12, s12, s8
.Lgk102_30:
	b .Lgk102_40
.Lgk102_31:
	ldr r3, =0x7f7fffff
.Lgk102_32:
	ldr r2, =0x80000000
.Lgk102_33:
	vmov r1, s12
.Lgk102_34:
	and r1, r1, r2
.Lgk102_35:
	eor r3, r3, r1
.Lgk102_36:
	vmov r1, s8
.Lgk102_37:
	and r1, r1, r2
.Lgk102_38:
	eor r3, r3, r1
.Lgk102_39:
	vmov s12, r3
.Lgk102_40:
.Lgk102_41:
	ldr r12, =gk_static_58
	vldr s8, [r12]
.Lgk102_42:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk102_79
.Lgk102_43:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk102_44:
	ldr r12, =gk_static_59
	vldr s4, [r12]
.Lgk102_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk102_49
.Lgk102_46:
.Lgk102_47:
	vdiv.f32 s8, s8, s12
.Lgk102_48:
	b .Lgk102_58
.Lgk102_49:
	ldr r3, =0x7f7fffff
.Lgk102_50:
	ldr r2, =0x80000000
.Lgk102_51:
	vmov r1, s8
.Lgk102_52:
	and r1, r1, r2
.Lgk102_53:
	eor r3, r3, r1
.Lgk102_54:
	vmov r1, s12
.Lgk102_55:
	and r1, r1, r2
.Lgk102_56:
	eor r3, r3, r1
.Lgk102_57:
	vmov s8, r3
.Lgk102_58:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk102_59:
	add r12, r10, r4
	add r12, r12, #8
	vldr s8, [r12]
.Lgk102_60:
	ldr r12, =gk_static_60
	vldr s4, [r12]
.Lgk102_61:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk102_65
.Lgk102_62:
.Lgk102_63:
	vdiv.f32 s8, s8, s12
.Lgk102_64:
	b .Lgk102_74
.Lgk102_65:
	ldr r3, =0x7f7fffff
.Lgk102_66:
	ldr r2, =0x80000000
.Lgk102_67:
	vmov r1, s8
.Lgk102_68:
	and r1, r1, r2
.Lgk102_69:
	eor r3, r3, r1
.Lgk102_70:
	vmov r1, s12
.Lgk102_71:
	and r1, r1, r2
.Lgk102_72:
	eor r3, r3, r1
.Lgk102_73:
	vmov s8, r3
.Lgk102_74:
.Lgk102_75:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk102_76:
.Lgk102_77:
	vmov r3, s8
.Lgk102_78:
	b .Lgk102_80
.Lgk102_79:
	mov r3, r11
.Lgk102_80:
.Lgk102_81:
	b .Lgk102_83
.Lgk102_82:
	mov r3, r11
.Lgk102_83:
.Lgk102_84:
	mov r0, r4
.Lgk102_85:
.Lgk102_86:
	pop {r4, r5, pc}
	.size gkfn_vector_xz_length_max_bang, .-gkfn_vector_xz_length_max_bang
	.ltorg

	.global gkfn_vector_rotate_around_y_bang
	.type gkfn_vector_rotate_around_y_bang, %function
gkfn_vector_rotate_around_y_bang:
	push {r4, r5, r6, r7, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk103_0:
.Lgk103_1:
	mov r4, r0
.Lgk103_2:
	mov r5, r1
.Lgk103_3:
	mov r6, r2
.Lgk103_4:
	add r12, r10, r5
	add r12, r12, #8
	vldr s16, [r12]
.Lgk103_5:
	add r12, r10, r5
	vldr s20, [r12]
.Lgk103_6:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk103_7:
	mov r0, r6
.Lgk103_8:
.Lgk103_9:
	add r12, r10, r3
	blx r12
.Lgk103_10:
	mov r7, r0
.Lgk103_11:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk103_12:
	mov r0, r6
.Lgk103_13:
.Lgk103_14:
	add r12, r10, r3
	blx r12
.Lgk103_15:
.Lgk103_16:
.Lgk103_17:
.Lgk103_18:
	vmov s12, r7
.Lgk103_19:
	vmov s8, r0
.Lgk103_20:
	add r12, r10, r5
	vldmia r12, {s4-s7}
.Lgk103_21:
.Lgk103_22:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk103_23:
	vmov.f32 s4, s16
.Lgk103_24:
	vmul.f32 s4, s4, s12
.Lgk103_25:
.Lgk103_26:
	vmov.f32 s0, s20
.Lgk103_27:
	vmul.f32 s0, s0, s8
.Lgk103_28:
	vsub.f32 s4, s4, s0
.Lgk103_29:
	add r12, r10, r4
	add r12, r12, #8
	vstr s4, [r12]
.Lgk103_30:
.Lgk103_31:
	vmul.f32 s16, s16, s8
.Lgk103_32:
.Lgk103_33:
.Lgk103_34:
	vmul.f32 s20, s20, s12
.Lgk103_35:
	vadd.f32 s16, s16, s20
.Lgk103_36:
	add r12, r10, r4
	vstr s16, [r12]
.Lgk103_37:
.Lgk103_38:
	mov r0, r4
.Lgk103_39:
.Lgk103_40:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, r7, pc}
	.size gkfn_vector_rotate_around_y_bang, .-gkfn_vector_rotate_around_y_bang
	.ltorg

	.global gkfn_rotate_y_lt_vector_plusvector
	.type gkfn_rotate_y_lt_vector_plusvector, %function
gkfn_rotate_y_lt_vector_plusvector:
	push {lr}
.Lgk104_0:
.Lgk104_1:
.Lgk104_2:
.Lgk104_3:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk104_4:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk104_5:
.Lgk104_6:
	add r12, r10, r0
	vldr s8, [r12]
.Lgk104_7:
	vsub.f32 s12, s12, s8
.Lgk104_8:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk104_9:
.Lgk104_10:
	add r12, r10, r0
	add r12, r12, #8
	vldr s4, [r12]
.Lgk104_11:
	vsub.f32 s8, s8, s4
.Lgk104_12:
	vmov r0, s12
.Lgk104_13:
	vmov r1, s8
.Lgk104_14:
.Lgk104_15:
	add r12, r10, r3
	blx r12
.Lgk104_16:
.Lgk104_17:
.Lgk104_18:
.Lgk104_19:
	pop {pc}
	.size gkfn_rotate_y_lt_vector_plusvector, .-gkfn_rotate_y_lt_vector_plusvector
	.ltorg

	.global gkfn_vector_cvt_x2ew_x2es_bang
	.type gkfn_vector_cvt_x2ew_x2es_bang, %function
gkfn_vector_cvt_x2ew_x2es_bang:
	push {lr}
.Lgk105_0:
.Lgk105_1:
.Lgk105_2:
.Lgk105_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk105_4:
	vcvt.s32.f32 s12, s12
	vcvt.s32.f32 s13, s13
	vcvt.s32.f32 s14, s14
	vcvt.s32.f32 s15, s15
.Lgk105_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk105_6:
.Lgk105_7:
.Lgk105_8:
	pop {pc}
	.size gkfn_vector_cvt_x2ew_x2es_bang, .-gkfn_vector_cvt_x2ew_x2es_bang
	.ltorg

	.global gkfn_vector_cvt_x2es_x2ew_bang
	.type gkfn_vector_cvt_x2es_x2ew_bang, %function
gkfn_vector_cvt_x2es_x2ew_bang:
	push {lr}
.Lgk106_0:
.Lgk106_1:
.Lgk106_2:
.Lgk106_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk106_4:
	vcvt.f32.s32 s12, s12
	vcvt.f32.s32 s13, s13
	vcvt.f32.s32 s14, s14
	vcvt.f32.s32 s15, s15
.Lgk106_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk106_6:
.Lgk106_7:
.Lgk106_8:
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
.Lgk107_0:
.Lgk107_1:
	mov r4, r0
.Lgk107_2:
	mov r5, r1
.Lgk107_3:
	add r12, r10, r5
	add r12, r12, #8
	vldr s20, [r12]
.Lgk107_4:
.Lgk107_5:
	add r12, r10, r5
	vldr s16, [r12]
.Lgk107_6:
.Lgk107_7:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk107_8:
	vmov r0, s16
.Lgk107_9:
	vmov r1, s20
.Lgk107_10:
.Lgk107_11:
	add r12, r10, r3
	blx r12
.Lgk107_12:
.Lgk107_13:
	vmov s12, r0
.Lgk107_14:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk107_15:
	ldr r12, =gk_static_61
	vldr s24, [r12]
.Lgk107_16:
	vsub.f32 s24, s24, s12
.Lgk107_17:
.Lgk107_18:
.Lgk107_19:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk107_20:
	vmov r0, s24
.Lgk107_21:
.Lgk107_22:
	add r12, r10, r3
	blx r12
.Lgk107_23:
.Lgk107_24:
	vmov s12, r0
.Lgk107_25:
	vmul.f32 s20, s20, s12
.Lgk107_26:
.Lgk107_27:
.Lgk107_28:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk107_29:
	vmov r0, s24
.Lgk107_30:
.Lgk107_31:
	add r12, r10, r3
	blx r12
.Lgk107_32:
.Lgk107_33:
	vmov s12, r0
.Lgk107_34:
	vmul.f32 s16, s16, s12
.Lgk107_35:
	vsub.f32 s20, s20, s16
.Lgk107_36:
.Lgk107_37:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk107_38:
	ldr r12, =gk_static_62
	vldr s12, [r12]
.Lgk107_39:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk107_40:
	vsub.f32 s12, s12, s8
.Lgk107_41:
	vmov r0, s12
.Lgk107_42:
	vmov r1, s20
.Lgk107_43:
.Lgk107_44:
	add r12, r10, r3
	blx r12
.Lgk107_45:
.Lgk107_46:
	vmov s12, r0
.Lgk107_47:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk107_48:
.Lgk107_49:
.Lgk107_50:
.Lgk107_51:
.Lgk107_52:
.Lgk107_53:
.Lgk107_54:
	ldr r12, =gk_static_63
	vldr s12, [r12]
.Lgk107_55:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk107_56:
	mov r0, r4
.Lgk107_57:
.Lgk107_58:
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
.Lgk108_0:
.Lgk108_1:
	mov r4, r0
.Lgk108_2:
	mov r5, r1
.Lgk108_3:
	add r12, r10, r5
	add r12, r12, #8
	vldr s20, [r12]
.Lgk108_4:
.Lgk108_5:
	ldr r12, =gk_static_64
	vldr s16, [r12]
.Lgk108_6:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk108_7:
	vsub.f32 s16, s16, s12
.Lgk108_8:
.Lgk108_9:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk108_10:
	vmov r0, s16
.Lgk108_11:
	vmov r1, s20
.Lgk108_12:
.Lgk108_13:
	add r12, r10, r3
	blx r12
.Lgk108_14:
.Lgk108_15:
	vmov s12, r0
.Lgk108_16:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk108_17:
	ldr r12, =gk_static_65
	vldr s24, [r12]
.Lgk108_18:
	vsub.f32 s24, s24, s12
.Lgk108_19:
.Lgk108_20:
.Lgk108_21:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk108_22:
	vmov r0, s24
.Lgk108_23:
.Lgk108_24:
	add r12, r10, r3
	blx r12
.Lgk108_25:
.Lgk108_26:
	vmov s12, r0
.Lgk108_27:
	vmul.f32 s20, s20, s12
.Lgk108_28:
.Lgk108_29:
.Lgk108_30:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk108_31:
	vmov r0, s24
.Lgk108_32:
.Lgk108_33:
	add r12, r10, r3
	blx r12
.Lgk108_34:
.Lgk108_35:
	vmov s12, r0
.Lgk108_36:
	vmul.f32 s16, s16, s12
.Lgk108_37:
	vsub.f32 s20, s20, s16
.Lgk108_38:
.Lgk108_39:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk108_40:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk108_41:
	vmov r0, s12
.Lgk108_42:
	vmov r1, s20
.Lgk108_43:
.Lgk108_44:
	add r12, r10, r3
	blx r12
.Lgk108_45:
.Lgk108_46:
	vmov s12, r0
.Lgk108_47:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk108_48:
.Lgk108_49:
.Lgk108_50:
.Lgk108_51:
.Lgk108_52:
.Lgk108_53:
.Lgk108_54:
	ldr r12, =gk_static_66
	vldr s12, [r12]
.Lgk108_55:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk108_56:
	mov r0, r4
.Lgk108_57:
.Lgk108_58:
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
.Lgk109_0:
.Lgk109_1:
.Lgk109_2:
.Lgk109_3:
.Lgk109_4:
.Lgk109_5:
	ldr r12, =0xc340
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk109_6:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk109_7:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk109_8:
	vmov s16, r3
	mov r12, #0
	vmov s17, r12
	vmov s18, r12
	vmov s19, r12
.Lgk109_9:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk109_10:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk109_11:
	vmov.f32 s3, s23
.Lgk109_12:
	vsub.f32 s4, s4, s8
	vsub.f32 s5, s5, s9
	vsub.f32 s6, s6, s10
	vsub.f32 s7, s7, s11
.Lgk109_13:
	vmov.f32 s12, s16
	vmov.f32 s13, s16
	vmov.f32 s14, s16
	vmov.f32 s15, s16
.Lgk109_14:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk109_15:
	vadd.f32 s12, s8, s4
	vadd.f32 s13, s9, s5
	vadd.f32 s14, s10, s6
	vadd.f32 s15, s11, s7
.Lgk109_16:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk109_17:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk109_18:
.Lgk109_19:
.Lgk109_20:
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
.Lgk110_0:
.Lgk110_1:
.Lgk110_2:
.Lgk110_3:
.Lgk110_4:
.Lgk110_5:
	ldr r12, =0xc350
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk110_6:
	ldr r12, =gk_static_67
	vldr s8, [r12]
.Lgk110_7:
	vmov s4, r3
.Lgk110_8:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk110_14
.Lgk110_9:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk110_10:
.Lgk110_11:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk110_12:
	vmov r3, s12
.Lgk110_13:
	b .Lgk110_40
.Lgk110_14:
	vmov s8, r3
.Lgk110_15:
	ldr r12, =gk_static_68
	vldr s4, [r12]
.Lgk110_16:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	blt .Lgk110_22
.Lgk110_17:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk110_18:
.Lgk110_19:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk110_20:
	vmov r3, s12
.Lgk110_21:
	b .Lgk110_40
.Lgk110_22:
	mov r8, r0
.Lgk110_23:
	vmov s16, r3
.Lgk110_24:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk110_25:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk110_26:
.Lgk110_27:
	vmov.f32 s16, s16
.Lgk110_28:
.Lgk110_29:
.Lgk110_30:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk110_31:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk110_32:
	vmov.f32 s3, s23
.Lgk110_33:
	vsub.f32 s4, s4, s8
	vsub.f32 s5, s5, s9
	vsub.f32 s6, s6, s10
	vsub.f32 s7, s7, s11
.Lgk110_34:
	vmov.f32 s12, s16
	vmov.f32 s13, s16
	vmov.f32 s14, s16
	vmov.f32 s15, s16
.Lgk110_35:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk110_36:
	vadd.f32 s12, s8, s4
	vadd.f32 s13, s9, s5
	vadd.f32 s14, s10, s6
	vadd.f32 s15, s11, s7
.Lgk110_37:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
.Lgk110_38:
	add r12, r10, r8
	vstmia r12, {s0-s3}
.Lgk110_39:
.Lgk110_40:
.Lgk110_41:
.Lgk110_42:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_vector_lerp_clamp_bang, .-gkfn_vector_lerp_clamp_bang
	.ltorg

	.global gkfn_vector4_lerp_bang
	.type gkfn_vector4_lerp_bang, %function
gkfn_vector4_lerp_bang:
	push {lr}
.Lgk111_0:
.Lgk111_1:
.Lgk111_2:
.Lgk111_3:
.Lgk111_4:
.Lgk111_5:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk111_6:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk111_7:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk111_8:
	vsub.f32 s8, s8, s12
	vsub.f32 s9, s9, s13
	vsub.f32 s10, s10, s14
	vsub.f32 s11, s11, s15
.Lgk111_9:
	vmov.f32 s4, s4
	vmov.f32 s5, s4
	vmov.f32 s6, s4
	vmov.f32 s7, s4
.Lgk111_10:
	vmul.f32 s8, s8, s4
	vmul.f32 s9, s9, s5
	vmul.f32 s10, s10, s6
	vmul.f32 s11, s11, s7
.Lgk111_11:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk111_12:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk111_13:
.Lgk111_14:
.Lgk111_15:
	pop {pc}
	.size gkfn_vector4_lerp_bang, .-gkfn_vector4_lerp_bang
	.ltorg

	.global gkfn_vector4_lerp_clamp_bang
	.type gkfn_vector4_lerp_clamp_bang, %function
gkfn_vector4_lerp_clamp_bang:
	push {r8, lr}
.Lgk112_0:
.Lgk112_1:
.Lgk112_2:
.Lgk112_3:
.Lgk112_4:
.Lgk112_5:
	ldr r12, =gk_static_69
	vldr s12, [r12]
.Lgk112_6:
	vmov s8, r3
.Lgk112_7:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk112_13
.Lgk112_8:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk112_9:
.Lgk112_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk112_11:
	vmov r3, s12
.Lgk112_12:
	b .Lgk112_35
.Lgk112_13:
	vmov s12, r3
.Lgk112_14:
	ldr r12, =gk_static_70
	vldr s8, [r12]
.Lgk112_15:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk112_21
.Lgk112_16:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk112_17:
.Lgk112_18:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk112_19:
	vmov r3, s12
.Lgk112_20:
	b .Lgk112_35
.Lgk112_21:
	mov r8, r0
.Lgk112_22:
	vmov s4, r3
.Lgk112_23:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk112_24:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk112_25:
.Lgk112_26:
	vmov.f32 s4, s4
.Lgk112_27:
.Lgk112_28:
.Lgk112_29:
	vsub.f32 s8, s8, s12
	vsub.f32 s9, s9, s13
	vsub.f32 s10, s10, s14
	vsub.f32 s11, s11, s15
.Lgk112_30:
	vmov.f32 s4, s4
	vmov.f32 s5, s4
	vmov.f32 s6, s4
	vmov.f32 s7, s4
.Lgk112_31:
	vmul.f32 s8, s8, s4
	vmul.f32 s9, s9, s5
	vmul.f32 s10, s10, s6
	vmul.f32 s11, s11, s7
.Lgk112_32:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk112_33:
	add r12, r10, r8
	vstmia r12, {s12-s15}
.Lgk112_34:
.Lgk112_35:
.Lgk112_36:
.Lgk112_37:
	pop {r8, pc}
	.size gkfn_vector4_lerp_clamp_bang, .-gkfn_vector4_lerp_clamp_bang
	.ltorg

	.global gkfn_vector_degi
	.type gkfn_vector_degi, %function
gkfn_vector_degi:
	push {lr}
.Lgk113_0:
.Lgk113_1:
.Lgk113_2:
.Lgk113_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk113_4:
	vcvt.s32.f32 s12, s12
	vcvt.s32.f32 s13, s13
	vcvt.s32.f32 s14, s14
	vcvt.s32.f32 s15, s15
.Lgk113_5:
.Lgk113_6:
	push {r0}
	vmov r0, s12
	lsl r0, r0, #16
	vmov s12, r0
	vmov r0, s13
	lsl r0, r0, #16
	vmov s13, r0
	vmov r0, s14
	lsl r0, r0, #16
	vmov s14, r0
	vmov r0, s15
	lsl r0, r0, #16
	vmov s15, r0
	pop {r0}
.Lgk113_7:
.Lgk113_8:
.Lgk113_9:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk113_10:
.Lgk113_11:
.Lgk113_12:
	pop {pc}
	.size gkfn_vector_degi, .-gkfn_vector_degi
	.ltorg

	.global gkfn_vector_degf
	.type gkfn_vector_degf, %function
gkfn_vector_degf:
	push {lr}
.Lgk114_0:
.Lgk114_1:
.Lgk114_2:
.Lgk114_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk114_4:
.Lgk114_5:
	push {r0}
	vmov r0, s12
	asr r0, r0, #16
	vmov s12, r0
	vmov r0, s13
	asr r0, r0, #16
	vmov s13, r0
	vmov r0, s14
	asr r0, r0, #16
	vmov s14, r0
	vmov r0, s15
	asr r0, r0, #16
	vmov s15, r0
	pop {r0}
.Lgk114_6:
.Lgk114_7:
.Lgk114_8:
	vcvt.f32.s32 s12, s12
	vcvt.f32.s32 s13, s13
	vcvt.f32.s32 s14, s14
	vcvt.f32.s32 s15, s15
.Lgk114_9:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk114_10:
.Lgk114_11:
.Lgk114_12:
	pop {pc}
	.size gkfn_vector_degf, .-gkfn_vector_degf
	.ltorg

	.global gkfn_vector_degmod
	.type gkfn_vector_degmod, %function
gkfn_vector_degmod:
	push {lr}
.Lgk115_0:
.Lgk115_1:
.Lgk115_2:
.Lgk115_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk115_4:
	vcvt.s32.f32 s12, s12
	vcvt.s32.f32 s13, s13
	vcvt.s32.f32 s14, s14
	vcvt.s32.f32 s15, s15
.Lgk115_5:
.Lgk115_6:
	push {r0}
	vmov r0, s12
	lsl r0, r0, #16
	vmov s12, r0
	vmov r0, s13
	lsl r0, r0, #16
	vmov s13, r0
	vmov r0, s14
	lsl r0, r0, #16
	vmov s14, r0
	vmov r0, s15
	lsl r0, r0, #16
	vmov s15, r0
	pop {r0}
.Lgk115_7:
	push {r0}
	vmov r0, s12
	asr r0, r0, #16
	vmov s12, r0
	vmov r0, s13
	asr r0, r0, #16
	vmov s13, r0
	vmov r0, s14
	asr r0, r0, #16
	vmov s14, r0
	vmov r0, s15
	asr r0, r0, #16
	vmov s15, r0
	pop {r0}
.Lgk115_8:
.Lgk115_9:
	vcvt.f32.s32 s12, s12
	vcvt.f32.s32 s13, s13
	vcvt.f32.s32 s14, s14
	vcvt.f32.s32 s15, s15
.Lgk115_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk115_11:
.Lgk115_12:
.Lgk115_13:
	pop {pc}
	.size gkfn_vector_degmod, .-gkfn_vector_degmod
	.ltorg

	.global gkfn_vector_deg_diff
	.type gkfn_vector_deg_diff, %function
gkfn_vector_deg_diff:
	push {lr}
.Lgk116_0:
.Lgk116_1:
.Lgk116_2:
.Lgk116_3:
.Lgk116_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk116_5:
	add r12, r10, r2
	vldmia r12, {s4-s7}
.Lgk116_6:
	vcvt.s32.f32 s12, s12
	vcvt.s32.f32 s13, s13
	vcvt.s32.f32 s14, s14
	vcvt.s32.f32 s15, s15
.Lgk116_7:
	vcvt.s32.f32 s4, s4
	vcvt.s32.f32 s5, s5
	vcvt.s32.f32 s6, s6
	vcvt.s32.f32 s7, s7
.Lgk116_8:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
	vmov.f32 s11, s15
.Lgk116_9:
	vmov.f32 s12, s4
	vmov.f32 s13, s5
	vmov.f32 s14, s6
	vmov.f32 s15, s7
.Lgk116_10:
	push {r0}
	vmov r0, s8
	lsl r0, r0, #16
	vmov s8, r0
	vmov r0, s9
	lsl r0, r0, #16
	vmov s9, r0
	vmov r0, s10
	lsl r0, r0, #16
	vmov s10, r0
	vmov r0, s11
	lsl r0, r0, #16
	vmov s11, r0
	pop {r0}
.Lgk116_11:
	push {r0}
	vmov r0, s12
	lsl r0, r0, #16
	vmov s12, r0
	vmov r0, s13
	lsl r0, r0, #16
	vmov s13, r0
	vmov r0, s14
	lsl r0, r0, #16
	vmov s14, r0
	vmov r0, s15
	lsl r0, r0, #16
	vmov s15, r0
	pop {r0}
.Lgk116_12:
	push {r0}
	vmov r0, s8
	vmov r12, s12
	sub r0, r0, r12
	vmov s12, r0
	vmov r0, s9
	vmov r12, s13
	sub r0, r0, r12
	vmov s13, r0
	vmov r0, s10
	vmov r12, s14
	sub r0, r0, r12
	vmov s14, r0
	vmov r0, s11
	vmov r12, s15
	sub r0, r0, r12
	vmov s15, r0
	pop {r0}
.Lgk116_13:
	push {r0}
	vmov r0, s12
	asr r0, r0, #16
	vmov s12, r0
	vmov r0, s13
	asr r0, r0, #16
	vmov s13, r0
	vmov r0, s14
	asr r0, r0, #16
	vmov s14, r0
	vmov r0, s15
	asr r0, r0, #16
	vmov s15, r0
	pop {r0}
.Lgk116_14:
.Lgk116_15:
	vcvt.f32.s32 s12, s12
	vcvt.f32.s32 s13, s13
	vcvt.f32.s32 s14, s14
	vcvt.f32.s32 s15, s15
.Lgk116_16:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk116_17:
	vmov.f32 s12, s12
.Lgk116_18:
.Lgk116_19:
	pop {pc}
	.size gkfn_vector_deg_diff, .-gkfn_vector_deg_diff
	.ltorg

	.global gkfn_vector_deg_lerp_clamp_bang
	.type gkfn_vector_deg_lerp_clamp_bang, %function
gkfn_vector_deg_lerp_clamp_bang:
	push {r4, r5, r6, r7, lr}
.Lgk117_0:
.Lgk117_1:
	mov r4, r0
.Lgk117_2:
	mov r6, r1
.Lgk117_3:
	mov r7, r2
.Lgk117_4:
	mov r5, r3
.Lgk117_5:
	ldr r12, =gk_static_71
	vldr s12, [r12]
.Lgk117_6:
	vmov s8, r5
.Lgk117_7:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk117_15
.Lgk117_8:
	mov r3, r4
.Lgk117_9:
	add r12, r10, r6
	vldmia r12, {s12-s15}
.Lgk117_10:
.Lgk117_11:
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk117_12:
.Lgk117_13:
	vmov r3, s12
.Lgk117_14:
	b .Lgk117_58
.Lgk117_15:
	vmov s12, r5
.Lgk117_16:
	ldr r12, =gk_static_72
	vldr s8, [r12]
.Lgk117_17:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk117_25
.Lgk117_18:
	mov r3, r4
.Lgk117_19:
	add r12, r10, r7
	vldmia r12, {s12-s15}
.Lgk117_20:
.Lgk117_21:
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk117_22:
.Lgk117_23:
	vmov r3, s12
.Lgk117_24:
	b .Lgk117_58
.Lgk117_25:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk117_26:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk117_27:
	add r12, r10, r7
	vldr s8, [r12]
.Lgk117_28:
	vmov r0, s12
.Lgk117_29:
	vmov r1, s8
.Lgk117_30:
	mov r2, r5
.Lgk117_31:
.Lgk117_32:
	add r12, r10, r3
	blx r12
.Lgk117_33:
.Lgk117_34:
	str r0, [r10, r4]
.Lgk117_35:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk117_36:
	add r12, r10, r6
	add r12, r12, #4
	vldr s12, [r12]
.Lgk117_37:
	add r12, r10, r7
	add r12, r12, #4
	vldr s8, [r12]
.Lgk117_38:
	vmov r0, s12
.Lgk117_39:
	vmov r1, s8
.Lgk117_40:
	mov r2, r5
.Lgk117_41:
.Lgk117_42:
	add r12, r10, r3
	blx r12
.Lgk117_43:
.Lgk117_44:
	add r12, r10, r4
	str r0, [r12, #4]
.Lgk117_45:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk117_46:
	add r12, r10, r6
	add r12, r12, #8
	vldr s12, [r12]
.Lgk117_47:
	add r12, r10, r7
	add r12, r12, #8
	vldr s8, [r12]
.Lgk117_48:
	vmov r0, s12
.Lgk117_49:
	vmov r1, s8
.Lgk117_50:
	mov r2, r5
.Lgk117_51:
.Lgk117_52:
	add r12, r10, r3
	blx r12
.Lgk117_53:
.Lgk117_54:
	add r12, r10, r4
	str r0, [r12, #8]
.Lgk117_55:
	ldr r12, =gk_static_73
	vldr s12, [r12]
.Lgk117_56:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk117_57:
	vmov r3, s12
.Lgk117_58:
	mov r0, r4
.Lgk117_59:
.Lgk117_60:
	pop {r4, r5, r6, r7, pc}
	.size gkfn_vector_deg_lerp_clamp_bang, .-gkfn_vector_deg_lerp_clamp_bang
	.ltorg

	.global gkfn_vector3s_copy_bang
	.type gkfn_vector3s_copy_bang, %function
gkfn_vector3s_copy_bang:
	push {lr}
.Lgk118_0:
.Lgk118_1:
.Lgk118_2:
.Lgk118_3:
	ldr r3, =0xc360
.Lgk118_4:
.Lgk118_5:
.Lgk118_6:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk118_7:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk118_8:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk118_9:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk118_10:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk118_11:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk118_12:
.Lgk118_13:
.Lgk118_14:
	pop {pc}
	.size gkfn_vector3s_copy_bang, .-gkfn_vector3s_copy_bang
	.ltorg

	.global gkfn_vector3s_plus_bang
	.type gkfn_vector3s_plus_bang, %function
gkfn_vector3s_plus_bang:
	push {lr}
.Lgk119_0:
.Lgk119_1:
.Lgk119_2:
.Lgk119_3:
.Lgk119_4:
	ldr r3, =0xc380
.Lgk119_5:
.Lgk119_6:
.Lgk119_7:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk119_8:
.Lgk119_9:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk119_10:
	vadd.f32 s12, s12, s8
.Lgk119_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk119_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk119_13:
.Lgk119_14:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk119_15:
	vadd.f32 s12, s12, s8
.Lgk119_16:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk119_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk119_18:
.Lgk119_19:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk119_20:
	vadd.f32 s12, s12, s8
.Lgk119_21:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk119_22:
.Lgk119_23:
.Lgk119_24:
	pop {pc}
	.size gkfn_vector3s_plus_bang, .-gkfn_vector3s_plus_bang
	.ltorg

	.global gkfn_vector3s_starfloat_bang
	.type gkfn_vector3s_starfloat_bang, %function
gkfn_vector3s_starfloat_bang:
	push {lr}
.Lgk120_0:
.Lgk120_1:
.Lgk120_2:
.Lgk120_3:
.Lgk120_4:
	ldr r3, =0xc3a0
.Lgk120_5:
.Lgk120_6:
.Lgk120_7:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk120_8:
.Lgk120_9:
	vmov s8, r2
.Lgk120_10:
	vmul.f32 s12, s12, s8
.Lgk120_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk120_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk120_13:
.Lgk120_14:
	vmov s8, r2
.Lgk120_15:
	vmul.f32 s12, s12, s8
.Lgk120_16:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk120_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk120_18:
.Lgk120_19:
	vmov s8, r2
.Lgk120_20:
	vmul.f32 s12, s12, s8
.Lgk120_21:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk120_22:
.Lgk120_23:
.Lgk120_24:
	pop {pc}
	.size gkfn_vector3s_starfloat_bang, .-gkfn_vector3s_starfloat_bang
	.ltorg

	.global gkfn_vector3s__bang
	.type gkfn_vector3s__bang, %function
gkfn_vector3s__bang:
	push {lr}
.Lgk121_0:
.Lgk121_1:
.Lgk121_2:
.Lgk121_3:
.Lgk121_4:
	ldr r3, =0xc3c0
.Lgk121_5:
.Lgk121_6:
.Lgk121_7:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk121_8:
.Lgk121_9:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk121_10:
	vsub.f32 s12, s12, s8
.Lgk121_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk121_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk121_13:
.Lgk121_14:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk121_15:
	vsub.f32 s12, s12, s8
.Lgk121_16:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk121_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk121_18:
.Lgk121_19:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk121_20:
	vsub.f32 s12, s12, s8
.Lgk121_21:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk121_22:
.Lgk121_23:
.Lgk121_24:
	pop {pc}
	.size gkfn_vector3s__bang, .-gkfn_vector3s__bang
	.ltorg

	.global gkfn_spheres_overlap_q
	.type gkfn_spheres_overlap_q, %function
gkfn_spheres_overlap_q:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk122_0:
.Lgk122_1:
.Lgk122_2:
.Lgk122_3:
	ldr r12, =0xc3f0
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk122_4:
	add r12, r10, r0
	vldmia r12, {s8-s11}
.Lgk122_5:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk122_6:
	vsub.f32 s20, s8, s4
	vsub.f32 s21, s9, s5
	vsub.f32 s22, s10, s6
	vsub.f32 s23, s11, s7
.Lgk122_7:
	vmov.f32 s0, s20
	vmov.f32 s1, s21
	vmov.f32 s2, s22
.Lgk122_8:
	vmul.f32 s20, s0, s0
	vmul.f32 s21, s1, s1
	vmul.f32 s22, s2, s2
	vmul.f32 s23, s3, s3
.Lgk122_9:
	vmov.f32 s0, s20
	vmov.f32 s1, s21
	vmov.f32 s2, s22
.Lgk122_10:
	vmov.f32 s4, s7
	vmov.f32 s5, s7
	vmov.f32 s6, s7
	vmov.f32 s7, s7
.Lgk122_11:
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk122_12:
	vmov.f32 s19, s7
.Lgk122_13:
	vmov.f32 s8, s19
	vmov.f32 s9, s19
	vmov.f32 s10, s19
	vmov.f32 s11, s19
.Lgk122_14:
	vmul.f32 s8, s16, s8
	vmul.f32 s9, s17, s9
	vmul.f32 s10, s18, s10
	vmul.f32 s11, s19, s11
.Lgk122_15:
	vmov.f32 s19, s11
.Lgk122_16:
	vmov.f32 s8, s1
	vmov.f32 s9, s1
	vmov.f32 s10, s1
	vmov.f32 s11, s1
.Lgk122_17:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk122_18:
	vmov.f32 s0, s8
.Lgk122_19:
	vmov.f32 s8, s2
	vmov.f32 s9, s2
	vmov.f32 s10, s2
	vmov.f32 s11, s2
.Lgk122_20:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk122_21:
	vmov.f32 s0, s8
.Lgk122_22:
	vmov.f32 s8, s19
	vmov.f32 s9, s19
	vmov.f32 s10, s19
	vmov.f32 s11, s19
.Lgk122_23:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk122_24:
	vmov.f32 s16, s8
.Lgk122_25:
	vmov.f32 s8, s16
.Lgk122_26:
	vmov.f32 s12, s0
.Lgk122_27:
	mov r0, r11
.Lgk122_28:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	blt .Lgk122_31
.Lgk122_29:
	add r0, r11, #8
.Lgk122_30:
.Lgk122_31:
.Lgk122_32:
.Lgk122_33:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_spheres_overlap_q, .-gkfn_spheres_overlap_q
	.ltorg

	.global gkfn_sphere_lt_vector_bang
	.type gkfn_sphere_lt_vector_bang, %function
gkfn_sphere_lt_vector_bang:
	push {lr}
.Lgk123_0:
.Lgk123_1:
.Lgk123_2:
.Lgk123_3:
	add r12, r10, r0
	add r12, r12, #12
	vldr s12, [r12]
.Lgk123_4:
.Lgk123_5:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk123_6:
.Lgk123_7:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk123_8:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk123_9:
.Lgk123_10:
.Lgk123_11:
.Lgk123_12:
	pop {pc}
	.size gkfn_sphere_lt_vector_bang, .-gkfn_sphere_lt_vector_bang
	.ltorg

	.global gkfn_sphere_lt_vector_plusr_bang
	.type gkfn_sphere_lt_vector_plusr_bang, %function
gkfn_sphere_lt_vector_plusr_bang:
	push {lr}
.Lgk124_0:
.Lgk124_1:
.Lgk124_2:
.Lgk124_3:
.Lgk124_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk124_5:
.Lgk124_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk124_7:
	add r12, r10, r0
	str r2, [r12, #12]
.Lgk124_8:
.Lgk124_9:
.Lgk124_10:
	pop {pc}
	.size gkfn_sphere_lt_vector_plusr_bang, .-gkfn_sphere_lt_vector_plusr_bang
	.ltorg

	.global gkfn_rand_vu_sphere_point_bang
	.type gkfn_rand_vu_sphere_point_bang, %function
gkfn_rand_vu_sphere_point_bang:
	push {r4, r5, r6, lr}
.Lgk125_0:
.Lgk125_1:
	mov r4, r0
.Lgk125_2:
	mov r5, r1
.Lgk125_3:
	mov r6, r4
.Lgk125_4:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk125_5:
	ldr r12, =gk_static_74
	vldr s12, [r12]
.Lgk125_6:
	ldr r12, =gk_static_75
	vldr s8, [r12]
.Lgk125_7:
	vmov r0, s12
.Lgk125_8:
	vmov r1, s8
.Lgk125_9:
.Lgk125_10:
	add r12, r10, r3
	blx r12
.Lgk125_11:
.Lgk125_12:
	str r0, [r10, r6]
.Lgk125_13:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk125_14:
	ldr r12, =gk_static_76
	vldr s12, [r12]
.Lgk125_15:
	ldr r12, =gk_static_77
	vldr s8, [r12]
.Lgk125_16:
	vmov r0, s12
.Lgk125_17:
	vmov r1, s8
.Lgk125_18:
.Lgk125_19:
	add r12, r10, r3
	blx r12
.Lgk125_20:
.Lgk125_21:
	add r12, r10, r6
	str r0, [r12, #4]
.Lgk125_22:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk125_23:
	ldr r12, =gk_static_78
	vldr s12, [r12]
.Lgk125_24:
	ldr r12, =gk_static_79
	vldr s8, [r12]
.Lgk125_25:
	vmov r0, s12
.Lgk125_26:
	vmov r1, s8
.Lgk125_27:
.Lgk125_28:
	add r12, r10, r3
	blx r12
.Lgk125_29:
.Lgk125_30:
	add r12, r10, r6
	str r0, [r12, #8]
.Lgk125_31:
	ldr r12, =gk_static_80
	vldr s12, [r12]
.Lgk125_32:
	add r12, r10, r6
	add r12, r12, #12
	vstr s12, [r12]
.Lgk125_33:
.Lgk125_34:
	ldr r12, =__gk_symoff_vector_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk125_35:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk125_36:
	ldr r12, =gk_static_81
	vldr s12, [r12]
.Lgk125_37:
	vmov r0, s12
.Lgk125_38:
	mov r1, r5
.Lgk125_39:
.Lgk125_40:
	add r12, r10, r3
	blx r12
.Lgk125_41:
	mov r1, r0
.Lgk125_42:
	mov r0, r4
.Lgk125_43:
.Lgk125_44:
.Lgk125_45:
	add r12, r10, r6
	blx r12
.Lgk125_46:
.Lgk125_47:
.Lgk125_48:
.Lgk125_49:
	pop {r4, r5, r6, pc}
	.size gkfn_rand_vu_sphere_point_bang, .-gkfn_rand_vu_sphere_point_bang
	.ltorg

	.global gkfn__x28method_x20inspect_x20matrix_x29
	.type gkfn__x28method_x20inspect_x20matrix_x29, %function
gkfn__x28method_x20inspect_x20matrix_x29:
	push {r4, r5, r6, r8, lr}
.Lgk126_0:
.Lgk126_1:
	mov r6, r0
.Lgk126_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk126_3:
	add r0, r11, #8
.Lgk126_4:
	ldr r1, =0xc400
.Lgk126_5:
.Lgk126_6:
.Lgk126_7:
	mov r2, r6
.Lgk126_8:
.Lgk126_9:
	add r12, r10, r3
	blx r12
.Lgk126_10:
.Lgk126_11:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk126_12:
	add r0, r11, #8
.Lgk126_13:
	ldr r1, =0xc420
.Lgk126_14:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk126_15:
	add r12, r10, r6
	add r12, r12, #4
	vldr s8, [r12]
.Lgk126_16:
	add r12, r10, r6
	add r12, r12, #8
	vldr s4, [r12]
.Lgk126_17:
	add r12, r10, r6
	add r12, r12, #12
	vldr s0, [r12]
.Lgk126_18:
.Lgk126_19:
.Lgk126_20:
	vmov r2, s12
.Lgk126_21:
	vmov r3, s8
.Lgk126_22:
	vmov r4, s4
.Lgk126_23:
	vmov r5, s0
.Lgk126_24:
.Lgk126_25:
	add r12, r10, r8
	blx r12
.Lgk126_26:
.Lgk126_27:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk126_28:
	add r0, r11, #8
.Lgk126_29:
	ldr r1, =0xc440
.Lgk126_30:
	add r12, r10, r6
	add r12, r12, #16
	vldr s12, [r12]
.Lgk126_31:
	add r12, r10, r6
	add r12, r12, #20
	vldr s8, [r12]
.Lgk126_32:
	add r12, r10, r6
	add r12, r12, #24
	vldr s4, [r12]
.Lgk126_33:
	add r12, r10, r6
	add r12, r12, #28
	vldr s0, [r12]
.Lgk126_34:
.Lgk126_35:
.Lgk126_36:
	vmov r2, s12
.Lgk126_37:
	vmov r3, s8
.Lgk126_38:
	vmov r4, s4
.Lgk126_39:
	vmov r5, s0
.Lgk126_40:
.Lgk126_41:
	add r12, r10, r8
	blx r12
.Lgk126_42:
.Lgk126_43:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk126_44:
	add r0, r11, #8
.Lgk126_45:
	ldr r1, =0xc460
.Lgk126_46:
	add r12, r10, r6
	add r12, r12, #32
	vldr s12, [r12]
.Lgk126_47:
	add r12, r10, r6
	add r12, r12, #36
	vldr s8, [r12]
.Lgk126_48:
	add r12, r10, r6
	add r12, r12, #40
	vldr s4, [r12]
.Lgk126_49:
	add r12, r10, r6
	add r12, r12, #44
	vldr s0, [r12]
.Lgk126_50:
.Lgk126_51:
.Lgk126_52:
	vmov r2, s12
.Lgk126_53:
	vmov r3, s8
.Lgk126_54:
	vmov r4, s4
.Lgk126_55:
	vmov r5, s0
.Lgk126_56:
.Lgk126_57:
	add r12, r10, r8
	blx r12
.Lgk126_58:
.Lgk126_59:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk126_60:
	add r0, r11, #8
.Lgk126_61:
	ldr r1, =0xc480
.Lgk126_62:
	add r12, r10, r6
	add r12, r12, #48
	vldr s12, [r12]
.Lgk126_63:
	add r12, r10, r6
	add r12, r12, #52
	vldr s8, [r12]
.Lgk126_64:
	add r12, r10, r6
	add r12, r12, #56
	vldr s4, [r12]
.Lgk126_65:
	add r12, r10, r6
	add r12, r12, #60
	vldr s0, [r12]
.Lgk126_66:
.Lgk126_67:
.Lgk126_68:
	vmov r2, s12
.Lgk126_69:
	vmov r3, s8
.Lgk126_70:
	vmov r4, s4
.Lgk126_71:
	vmov r5, s0
.Lgk126_72:
.Lgk126_73:
	add r12, r10, r8
	blx r12
.Lgk126_74:
.Lgk126_75:
	mov r0, r6
.Lgk126_76:
.Lgk126_77:
	pop {r4, r5, r6, r8, pc}
	.size gkfn__x28method_x20inspect_x20matrix_x29, .-gkfn__x28method_x20inspect_x20matrix_x29
	.ltorg

	.global gkfn__x28method_x20inspect_x20matrix3_x29
	.type gkfn__x28method_x20inspect_x20matrix3_x29, %function
gkfn__x28method_x20inspect_x20matrix3_x29:
	push {r4, r5, r8, lr}
.Lgk127_0:
.Lgk127_1:
	mov r5, r0
.Lgk127_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk127_3:
	add r0, r11, #8
.Lgk127_4:
	ldr r1, =0xc4a0
.Lgk127_5:
.Lgk127_6:
.Lgk127_7:
	mov r2, r5
.Lgk127_8:
.Lgk127_9:
	add r12, r10, r3
	blx r12
.Lgk127_10:
.Lgk127_11:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk127_12:
	add r0, r11, #8
.Lgk127_13:
	ldr r1, =0xc4c0
.Lgk127_14:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk127_15:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk127_16:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk127_17:
.Lgk127_18:
.Lgk127_19:
	vmov r2, s12
.Lgk127_20:
	vmov r3, s8
.Lgk127_21:
	vmov r4, s4
.Lgk127_22:
.Lgk127_23:
	add r12, r10, r8
	blx r12
.Lgk127_24:
.Lgk127_25:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk127_26:
	add r0, r11, #8
.Lgk127_27:
	ldr r1, =0xc4e0
.Lgk127_28:
	add r12, r10, r5
	add r12, r12, #16
	vldr s12, [r12]
.Lgk127_29:
	add r12, r10, r5
	add r12, r12, #20
	vldr s8, [r12]
.Lgk127_30:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk127_31:
.Lgk127_32:
.Lgk127_33:
	vmov r2, s12
.Lgk127_34:
	vmov r3, s8
.Lgk127_35:
	vmov r4, s4
.Lgk127_36:
.Lgk127_37:
	add r12, r10, r8
	blx r12
.Lgk127_38:
.Lgk127_39:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk127_40:
	add r0, r11, #8
.Lgk127_41:
	ldr r1, =0xc500
.Lgk127_42:
	add r12, r10, r5
	add r12, r12, #32
	vldr s12, [r12]
.Lgk127_43:
	add r12, r10, r5
	add r12, r12, #36
	vldr s8, [r12]
.Lgk127_44:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk127_45:
.Lgk127_46:
.Lgk127_47:
	vmov r2, s12
.Lgk127_48:
	vmov r3, s8
.Lgk127_49:
	vmov r4, s4
.Lgk127_50:
.Lgk127_51:
	add r12, r10, r8
	blx r12
.Lgk127_52:
.Lgk127_53:
	mov r0, r5
.Lgk127_54:
.Lgk127_55:
	pop {r4, r5, r8, pc}
	.size gkfn__x28method_x20inspect_x20matrix3_x29, .-gkfn__x28method_x20inspect_x20matrix3_x29
	.ltorg

	.global gkfn_matrix_identity_bang
	.type gkfn_matrix_identity_bang, %function
gkfn_matrix_identity_bang:
	push {lr}
.Lgk128_0:
.Lgk128_1:
.Lgk128_2:
	ldr r3, =0x0
.Lgk128_3:
.Lgk128_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk128_6:
	ldr r3, =0x0
.Lgk128_7:
.Lgk128_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_9:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk128_10:
	ldr r3, =0x0
.Lgk128_11:
.Lgk128_12:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_13:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk128_14:
	ldr r3, =0x0
.Lgk128_15:
.Lgk128_16:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk128_17:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk128_18:
	ldr r12, =gk_static_82
	vldr s12, [r12]
.Lgk128_19:
.Lgk128_20:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk128_21:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk128_22:
	add r12, r10, r0
	add r12, r12, #20
	vstr s12, [r12]
.Lgk128_23:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk128_24:
.Lgk128_25:
.Lgk128_26:
.Lgk128_27:
	pop {pc}
	.size gkfn_matrix_identity_bang, .-gkfn_matrix_identity_bang
	.ltorg

	.global gkfn_matrix_plus_bang
	.type gkfn_matrix_plus_bang, %function
gkfn_matrix_plus_bang:
	push {r4, r8, lr}
.Lgk129_0:
.Lgk129_1:
.Lgk129_2:
.Lgk129_3:
.Lgk129_4:
	ldr r3, =0x0
.Lgk129_5:
.Lgk129_6:
	b .Lgk129_31
.Lgk129_7:
	mov r8, r3
.Lgk129_8:
	lsl r8, r8, #2
.Lgk129_9:
.Lgk129_10:
	mov r4, r1
.Lgk129_11:
	add r8, r8, r4
.Lgk129_12:
	add r12, r10, r8
	vldr s12, [r12]
.Lgk129_13:
.Lgk129_14:
	mov r8, r3
.Lgk129_15:
	lsl r8, r8, #2
.Lgk129_16:
.Lgk129_17:
	mov r4, r2
.Lgk129_18:
	add r8, r8, r4
.Lgk129_19:
	add r12, r10, r8
	vldr s8, [r12]
.Lgk129_20:
	vadd.f32 s12, s12, s8
.Lgk129_21:
	mov r8, r3
.Lgk129_22:
	lsl r8, r8, #2
.Lgk129_23:
.Lgk129_24:
	mov r4, r0
.Lgk129_25:
	add r8, r8, r4
.Lgk129_26:
	add r12, r10, r8
	vstr s12, [r12]
.Lgk129_27:
.Lgk129_28:
	ldr r8, =0x1
.Lgk129_29:
	add r3, r3, r8
.Lgk129_30:
.Lgk129_31:
	ldr r8, =0x10
.Lgk129_32:
	cmp r3, r8
	blt .Lgk129_7
.Lgk129_33:
	mov r3, r11
.Lgk129_34:
.Lgk129_35:
.Lgk129_36:
.Lgk129_37:
	pop {r4, r8, pc}
	.size gkfn_matrix_plus_bang, .-gkfn_matrix_plus_bang
	.ltorg

	.global gkfn_matrix__bang
	.type gkfn_matrix__bang, %function
gkfn_matrix__bang:
	push {r4, r8, lr}
.Lgk130_0:
.Lgk130_1:
.Lgk130_2:
.Lgk130_3:
.Lgk130_4:
	ldr r3, =0x0
.Lgk130_5:
.Lgk130_6:
	b .Lgk130_31
.Lgk130_7:
	mov r8, r3
.Lgk130_8:
	lsl r8, r8, #2
.Lgk130_9:
.Lgk130_10:
	mov r4, r1
.Lgk130_11:
	add r8, r8, r4
.Lgk130_12:
	add r12, r10, r8
	vldr s12, [r12]
.Lgk130_13:
.Lgk130_14:
	mov r8, r3
.Lgk130_15:
	lsl r8, r8, #2
.Lgk130_16:
.Lgk130_17:
	mov r4, r2
.Lgk130_18:
	add r8, r8, r4
.Lgk130_19:
	add r12, r10, r8
	vldr s8, [r12]
.Lgk130_20:
	vsub.f32 s12, s12, s8
.Lgk130_21:
	mov r8, r3
.Lgk130_22:
	lsl r8, r8, #2
.Lgk130_23:
.Lgk130_24:
	mov r4, r0
.Lgk130_25:
	add r8, r8, r4
.Lgk130_26:
	add r12, r10, r8
	vstr s12, [r12]
.Lgk130_27:
.Lgk130_28:
	ldr r8, =0x1
.Lgk130_29:
	add r3, r3, r8
.Lgk130_30:
.Lgk130_31:
	ldr r8, =0x10
.Lgk130_32:
	cmp r3, r8
	blt .Lgk130_7
.Lgk130_33:
	mov r3, r11
.Lgk130_34:
.Lgk130_35:
.Lgk130_36:
.Lgk130_37:
	pop {r4, r8, pc}
	.size gkfn_matrix__bang, .-gkfn_matrix__bang
	.ltorg

	.global gkfn_matrixp_star_bang
	.type gkfn_matrixp_star_bang, %function
gkfn_matrixp_star_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk131_0:
.Lgk131_1:
	mov r4, r0
.Lgk131_2:
.Lgk131_3:
.Lgk131_4:
	mov r5, sp
	sub r5, r5, r10
.Lgk131_5:
.Lgk131_6:
	ldr r3, =0x0
.Lgk131_7:
.Lgk131_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_9:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk131_10:
	ldr r3, =0x0
.Lgk131_11:
.Lgk131_12:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_13:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk131_14:
	ldr r3, =0x0
.Lgk131_15:
.Lgk131_16:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_17:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk131_18:
	ldr r3, =0x0
.Lgk131_19:
.Lgk131_20:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk131_21:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk131_22:
.Lgk131_23:
.Lgk131_24:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk131_25:
	mov r0, r5
.Lgk131_26:
.Lgk131_27:
.Lgk131_28:
.Lgk131_29:
	add r12, r10, r3
	blx r12
.Lgk131_30:
.Lgk131_31:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk131_32:
.Lgk131_33:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk131_34:
	add r12, r10, r5
	add r12, r12, #16
	vldmia r12, {s12-s15}
.Lgk131_35:
.Lgk131_36:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk131_37:
	add r12, r10, r5
	add r12, r12, #32
	vldmia r12, {s12-s15}
.Lgk131_38:
.Lgk131_39:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk131_40:
	add r12, r10, r5
	add r12, r12, #48
	vldmia r12, {s12-s15}
.Lgk131_41:
.Lgk131_42:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk131_43:
.Lgk131_44:
	mov r0, r4
.Lgk131_45:
.Lgk131_46:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_matrixp_star_bang, .-gkfn_matrixp_star_bang
	.ltorg

	.global gkfn_vector_rotate_star_bang
	.type gkfn_vector_rotate_star_bang, %function
gkfn_vector_rotate_star_bang:
	push {lr}
	vpush {d8, d9}
.Lgk132_0:
.Lgk132_1:
.Lgk132_2:
.Lgk132_3:
.Lgk132_4:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk132_5:
	add r12, r10, r2
	vldmia r12, {s12-s15}
.Lgk132_6:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s8-s11}
.Lgk132_7:
	vmov.f32 s4, s0
	vmov.f32 s5, s0
	vmov.f32 s6, s0
	vmov.f32 s7, s0
.Lgk132_8:
	vmul.f32 s12, s12, s4
	vmul.f32 s13, s13, s5
	vmul.f32 s14, s14, s6
	vmul.f32 s15, s15, s7
.Lgk132_9:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk132_10:
	vmov.f32 s16, s1
	vmov.f32 s17, s1
	vmov.f32 s18, s1
	vmov.f32 s19, s1
.Lgk132_11:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk132_12:
	vadd.f32 s12, s12, s16
	vadd.f32 s13, s13, s17
	vadd.f32 s14, s14, s18
	vadd.f32 s15, s15, s19
.Lgk132_13:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s8-s11}
.Lgk132_14:
	vmov.f32 s8, s2
	vmov.f32 s9, s2
	vmov.f32 s10, s2
	vmov.f32 s11, s2
.Lgk132_15:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk132_16:
	vadd.f32 s0, s12, s8
	vadd.f32 s1, s13, s9
	vadd.f32 s2, s14, s10
	vadd.f32 s3, s15, s11
.Lgk132_17:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk132_18:
.Lgk132_19:
.Lgk132_20:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_vector_rotate_star_bang, .-gkfn_vector_rotate_star_bang
	.ltorg

	.global gkfn_vector3s_matrix_star_bang
	.type gkfn_vector3s_matrix_star_bang, %function
gkfn_vector3s_matrix_star_bang:
	push {r4, r5, lr}
	sub sp, sp, #16
.Lgk133_0:
.Lgk133_1:
	mov r4, r0
.Lgk133_2:
.Lgk133_3:
.Lgk133_4:
	mov r5, sp
	sub r5, r5, r10
.Lgk133_5:
.Lgk133_6:
	ldr r3, =0x0
.Lgk133_7:
.Lgk133_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk133_9:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk133_10:
.Lgk133_11:
.Lgk133_12:
	mov r3, r5
.Lgk133_13:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk133_14:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk133_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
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
	ldr r12, =gk_static_83
	vldr s12, [r12]
.Lgk133_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk133_21:
.Lgk133_22:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk133_23:
	mov r0, r5
.Lgk133_24:
	mov r1, r5
.Lgk133_25:
.Lgk133_26:
.Lgk133_27:
	add r12, r10, r3
	blx r12
.Lgk133_28:
.Lgk133_29:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk133_30:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk133_31:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk133_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk133_33:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk133_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk133_35:
.Lgk133_36:
	mov r0, r4
.Lgk133_37:
.Lgk133_38:
	add sp, sp, #16
	pop {r4, r5, pc}
	.size gkfn_vector3s_matrix_star_bang, .-gkfn_vector3s_matrix_star_bang
	.ltorg

	.global gkfn_vector3s_rotate_star_bang
	.type gkfn_vector3s_rotate_star_bang, %function
gkfn_vector3s_rotate_star_bang:
	push {r4, r5, lr}
	sub sp, sp, #16
.Lgk134_0:
.Lgk134_1:
	mov r4, r0
.Lgk134_2:
.Lgk134_3:
.Lgk134_4:
	mov r5, sp
	sub r5, r5, r10
.Lgk134_5:
.Lgk134_6:
	ldr r3, =0x0
.Lgk134_7:
.Lgk134_8:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk134_9:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk134_10:
.Lgk134_11:
.Lgk134_12:
	mov r3, r5
.Lgk134_13:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk134_14:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk134_15:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk134_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk134_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk134_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk134_19:
	ldr r12, =gk_static_84
	vldr s12, [r12]
.Lgk134_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk134_21:
.Lgk134_22:
	ldr r12, =__gk_symoff_vector_rotate_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk134_23:
	mov r0, r5
.Lgk134_24:
	mov r1, r5
.Lgk134_25:
.Lgk134_26:
.Lgk134_27:
	add r12, r10, r3
	blx r12
.Lgk134_28:
.Lgk134_29:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk134_30:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk134_31:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk134_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk134_33:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk134_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk134_35:
.Lgk134_36:
	mov r0, r4
.Lgk134_37:
.Lgk134_38:
	add sp, sp, #16
	pop {r4, r5, pc}
	.size gkfn_vector3s_rotate_star_bang, .-gkfn_vector3s_rotate_star_bang
	.ltorg

	.global gkfn_matrix_transpose_bang
	.type gkfn_matrix_transpose_bang, %function
gkfn_matrix_transpose_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk135_0:
.Lgk135_1:
.Lgk135_2:
.Lgk135_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk135_4:
	vmov.f32 s8, s12
	vmov.f32 s9, s13
	vmov.f32 s10, s14
	vmov.f32 s11, s15
.Lgk135_5:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
.Lgk135_6:
	vmov.f32 s4, s12
	vmov.f32 s5, s13
	vmov.f32 s6, s14
	vmov.f32 s7, s15
.Lgk135_7:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s12-s15}
.Lgk135_8:
	vmov.f32 s0, s12
	vmov.f32 s1, s13
	vmov.f32 s2, s14
	vmov.f32 s3, s15
.Lgk135_9:
	sub sp, sp, #32
	vstmia sp, {s8-s11}
	add r12, sp, #16
	vstmia r12, {s4-s7}
	vldr s12, [sp, #0]
	vldr s13, [sp, #16]
	vldr s14, [sp, #4]
	vldr s15, [sp, #20]
	add sp, sp, #32
.Lgk135_10:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s16-s19}
.Lgk135_11:
	vmov.f32 s20, s16
	vmov.f32 s21, s17
	vmov.f32 s22, s18
	vmov.f32 s23, s19
.Lgk135_12:
	sub sp, sp, #32
	vstmia sp, {s8-s11}
	add r12, sp, #16
	vstmia r12, {s4-s7}
	vldr s8, [sp, #8]
	vldr s9, [sp, #24]
	vldr s10, [sp, #12]
	vldr s11, [sp, #28]
	add sp, sp, #32
.Lgk135_13:
	sub sp, sp, #32
	vstmia sp, {s0-s3}
	add r12, sp, #16
	vstmia r12, {s20-s23}
	vldr s16, [sp, #0]
	vldr s17, [sp, #16]
	vldr s18, [sp, #4]
	vldr s19, [sp, #20]
	add sp, sp, #32
.Lgk135_14:
	sub sp, sp, #32
	vstmia sp, {s0-s3}
	add r12, sp, #16
	vstmia r12, {s20-s23}
	vldr s4, [sp, #8]
	vldr s5, [sp, #24]
	vldr s6, [sp, #12]
	vldr s7, [sp, #28]
	add sp, sp, #32
.Lgk135_15:
.Lgk135_16:
.Lgk135_17:
.Lgk135_18:
.Lgk135_19:
	sub sp, sp, #32
	vstmia sp, {s12-s15}
	add r12, sp, #16
	vstmia r12, {s16-s19}
	vldr s0, [sp, #0]
	vldr s1, [sp, #4]
	vldr s2, [sp, #16]
	vldr s3, [sp, #20]
	add sp, sp, #32
.Lgk135_20:
	sub sp, sp, #32
	vstmia sp, {s16-s19}
	add r12, sp, #16
	vstmia r12, {s12-s15}
	vldr s12, [sp, #24]
	vldr s13, [sp, #28]
	vldr s14, [sp, #8]
	vldr s15, [sp, #12]
	add sp, sp, #32
.Lgk135_21:
.Lgk135_22:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk135_23:
	sub sp, sp, #32
	vstmia sp, {s8-s11}
	add r12, sp, #16
	vstmia r12, {s4-s7}
	vldr s0, [sp, #0]
	vldr s1, [sp, #4]
	vldr s2, [sp, #16]
	vldr s3, [sp, #20]
	add sp, sp, #32
.Lgk135_24:
.Lgk135_25:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk135_26:
	sub sp, sp, #32
	vstmia sp, {s4-s7}
	add r12, sp, #16
	vstmia r12, {s8-s11}
	vldr s12, [sp, #24]
	vldr s13, [sp, #28]
	vldr s14, [sp, #8]
	vldr s15, [sp, #12]
	add sp, sp, #32
.Lgk135_27:
.Lgk135_28:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk135_29:
.Lgk135_30:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk135_31:
.Lgk135_32:
.Lgk135_33:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_transpose_bang, .-gkfn_matrix_transpose_bang
	.ltorg

	.global gkfn_matrix_inverse_of_rot_trans_bang
	.type gkfn_matrix_inverse_of_rot_trans_bang, %function
gkfn_matrix_inverse_of_rot_trans_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
.Lgk136_0:
.Lgk136_1:
	mov r4, r0
.Lgk136_2:
	mov r5, r1
.Lgk136_3:
	ldr r12, =0xc520
	add r12, r12, r10
	vldmia r12, {s16-s19}
.Lgk136_4:
	ldr r12, =__gk_symoff_matrix_transpose_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk136_5:
	mov r0, r4
.Lgk136_6:
	mov r1, r5
.Lgk136_7:
.Lgk136_8:
	add r12, r10, r3
	blx r12
.Lgk136_9:
.Lgk136_10:
	add r12, r10, r4
	vldmia r12, {s8-s11}
.Lgk136_11:
	add r12, r10, r4
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk136_12:
	add r12, r10, r4
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk136_13:
	vsub.f32 s12, s8, s8
	vsub.f32 s13, s9, s9
	vsub.f32 s14, s10, s10
	vsub.f32 s15, s11, s11
.Lgk136_14:
	vmov.f32 s11, s15
.Lgk136_15:
	vsub.f32 s12, s4, s4
	vsub.f32 s13, s5, s5
	vsub.f32 s14, s6, s6
	vsub.f32 s15, s7, s7
.Lgk136_16:
	vmov.f32 s7, s15
.Lgk136_17:
	vsub.f32 s12, s0, s0
	vsub.f32 s13, s1, s1
	vsub.f32 s14, s2, s2
	vsub.f32 s15, s3, s3
.Lgk136_18:
	vmov.f32 s3, s15
.Lgk136_19:
	add r12, r10, r5
	add r12, r12, #48
	vldmia r12, {s20-s23}
.Lgk136_20:
	vmov.f32 s12, s20
	vmov.f32 s13, s20
	vmov.f32 s14, s20
	vmov.f32 s15, s20
.Lgk136_21:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk136_22:
	vmov.f32 s24, s21
	vmov.f32 s25, s21
	vmov.f32 s26, s21
	vmov.f32 s27, s21
.Lgk136_23:
	vmul.f32 s24, s4, s24
	vmul.f32 s25, s5, s25
	vmul.f32 s26, s6, s26
	vmul.f32 s27, s7, s27
.Lgk136_24:
	vadd.f32 s12, s12, s24
	vadd.f32 s13, s13, s25
	vadd.f32 s14, s14, s26
	vadd.f32 s15, s15, s27
.Lgk136_25:
	vmov.f32 s20, s22
	vmov.f32 s21, s22
	vmov.f32 s22, s22
	vmov.f32 s23, s22
.Lgk136_26:
	vmul.f32 s20, s0, s20
	vmul.f32 s21, s1, s21
	vmul.f32 s22, s2, s22
	vmul.f32 s23, s3, s23
.Lgk136_27:
	vadd.f32 s12, s12, s20
	vadd.f32 s13, s13, s21
	vadd.f32 s14, s14, s22
	vadd.f32 s15, s15, s23
.Lgk136_28:
	vsub.f32 s12, s16, s12
	vsub.f32 s13, s17, s13
	vsub.f32 s14, s18, s14
	vsub.f32 s15, s19, s15
.Lgk136_29:
	vmov.f32 s15, s19
.Lgk136_30:
	add r12, r10, r4
	vstmia r12, {s8-s11}
.Lgk136_31:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk136_32:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk136_33:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk136_34:
	mov r0, r4
.Lgk136_35:
.Lgk136_36:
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
.Lgk137_0:
.Lgk137_1:
	str r0, [sp, #16]
.Lgk137_2:
.Lgk137_3:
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
.Lgk137_4:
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
.Lgk137_5:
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
.Lgk137_6:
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
.Lgk137_7:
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
.Lgk137_8:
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
.Lgk137_9:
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
.Lgk137_10:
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
.Lgk137_11:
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
.Lgk137_12:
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
.Lgk137_13:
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
.Lgk137_14:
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
.Lgk137_15:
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
.Lgk137_16:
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
.Lgk137_17:
	ldr r12, =0xc530
	add r12, r12, r10
	vldmia r12, {s12-s15}
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk137_18:
	add r12, r10, r1
	vldmia r12, {s12-s15}
	add r12, sp, #128
	vstmia r12, {s12-s15}
.Lgk137_19:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
	add r12, sp, #144
	vstmia r12, {s12-s15}
.Lgk137_20:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s12-s15}
	add r12, sp, #160
	vstmia r12, {s12-s15}
.Lgk137_21:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s12-s15}
	add r12, sp, #400
	vstmia r12, {s12-s15}
.Lgk137_22:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s12
	vmov.f32 s1, s12
	vmov.f32 s2, s12
	vmov.f32 s3, s12
.Lgk137_23:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s0
	vmul.f32 s9, s13, s1
	vmul.f32 s10, s14, s2
	vmul.f32 s11, s15, s3
	add r12, sp, #336
	vstmia r12, {s8-s11}
.Lgk137_24:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s13
	vmov.f32 s1, s13
	vmov.f32 s2, s13
	vmov.f32 s3, s13
.Lgk137_25:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s0
	vmul.f32 s9, s13, s1
	vmul.f32 s10, s14, s2
	vmul.f32 s11, s15, s3
	add r12, sp, #352
	vstmia r12, {s8-s11}
.Lgk137_26:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s14
	vmov.f32 s1, s14
	vmov.f32 s2, s14
	vmov.f32 s3, s14
.Lgk137_27:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s0
	vmul.f32 s9, s13, s1
	vmul.f32 s10, s14, s2
	vmul.f32 s11, s15, s3
	add r12, sp, #368
	vstmia r12, {s8-s11}
.Lgk137_28:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s0, s12
	vmov.f32 s1, s12
	vmov.f32 s2, s12
	vmov.f32 s3, s12
.Lgk137_29:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s12, s8, s0
	vmul.f32 s13, s9, s1
	vmul.f32 s14, s10, s2
	vmul.f32 s15, s11, s3
.Lgk137_30:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s0, s9
	vmov.f32 s1, s9
	vmov.f32 s2, s9
	vmov.f32 s3, s9
.Lgk137_31:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk137_32:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s16, s10
	vmov.f32 s17, s10
	vmov.f32 s18, s10
	vmov.f32 s19, s10
.Lgk137_33:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk137_34:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s20, s8
	vmov.f32 s21, s8
	vmov.f32 s22, s8
	vmov.f32 s23, s8
.Lgk137_35:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s20, s8, s20
	vmul.f32 s21, s9, s21
	vmul.f32 s22, s10, s22
	vmul.f32 s23, s11, s23
.Lgk137_36:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s24, s9
	vmov.f32 s25, s9
	vmov.f32 s26, s9
	vmov.f32 s27, s9
.Lgk137_37:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s24, s8, s24
	vmul.f32 s25, s9, s25
	vmul.f32 s26, s10, s26
	vmul.f32 s27, s11, s27
.Lgk137_38:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s28, s10
	vmov.f32 s29, s10
	vmov.f32 s30, s10
	vmov.f32 s31, s10
.Lgk137_39:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmul.f32 s28, s8, s28
	vmul.f32 s29, s9, s29
	vmul.f32 s30, s10, s30
	vmul.f32 s31, s11, s31
.Lgk137_40:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
	add r12, sp, #384
	vstmia r12, {s4-s7}
.Lgk137_41:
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
.Lgk137_42:
	add r12, sp, #176
	vldmia r12, {s8-s11}
	add r12, sp, #384
	vldmia r12, {s4-s7}
	vmov.f32 s9, s5
	add r12, sp, #176
	vstmia r12, {s8-s11}
.Lgk137_43:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk137_44:
	vmul.f32 s4, s0, s4
	vmul.f32 s5, s1, s5
	vmul.f32 s6, s2, s6
	vmul.f32 s7, s3, s7
.Lgk137_45:
	add r12, sp, #192
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #192
	vstmia r12, {s8-s11}
.Lgk137_46:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk137_47:
	add r12, sp, #368
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk137_48:
	add r12, sp, #208
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #208
	vstmia r12, {s8-s11}
.Lgk137_49:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk137_50:
	vmul.f32 s4, s24, s4
	vmul.f32 s5, s25, s5
	vmul.f32 s6, s26, s6
	vmul.f32 s7, s27, s7
	b .Lgkpool_1
	.ltorg
.Lgkpool_1:
.Lgk137_51:
	add r12, sp, #224
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #224
	vstmia r12, {s8-s11}
.Lgk137_52:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk137_53:
	add r12, sp, #352
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk137_54:
	add r12, sp, #256
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #256
	vstmia r12, {s8-s11}
.Lgk137_55:
	add r12, sp, #160
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk137_56:
	add r12, sp, #336
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk137_57:
	add r12, sp, #272
	vldmia r12, {s8-s11}
	vmov.f32 s10, s6
	add r12, sp, #272
	vstmia r12, {s8-s11}
.Lgk137_58:
	add r12, sp, #176
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk137_59:
	add r12, sp, #192
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk137_60:
	vldmia sp, {s8-s11}
	vmov.f32 s8, s4
	vstmia sp, {s8-s11}
.Lgk137_61:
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
.Lgk137_62:
	add r12, sp, #256
	vldmia r12, {s8-s11}
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk137_63:
	add r12, sp, #224
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s4
	vadd.f32 s5, s9, s5
	vadd.f32 s6, s10, s6
	vadd.f32 s7, s11, s7
.Lgk137_64:
	add r12, sp, #48
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #48
	vstmia r12, {s8-s11}
.Lgk137_65:
	add r12, sp, #272
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk137_66:
	add r12, sp, #208
	vldmia r12, {s8-s11}
	vsub.f32 s4, s8, s4
	vsub.f32 s5, s9, s5
	vsub.f32 s6, s10, s6
	vsub.f32 s7, s11, s7
.Lgk137_67:
	add r12, sp, #64
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #64
	vstmia r12, {s8-s11}
.Lgk137_68:
	vmov.f32 s4, s29
	vmov.f32 s5, s29
	vmov.f32 s6, s29
	vmov.f32 s7, s29
.Lgk137_69:
	vsub.f32 s4, s24, s4
	vsub.f32 s5, s25, s5
	vsub.f32 s6, s26, s6
	vsub.f32 s7, s27, s7
.Lgk137_70:
	add r12, sp, #128
	vldmia r12, {s8-s11}
	vmov.f32 s10, s6
	add r12, sp, #128
	vstmia r12, {s8-s11}
.Lgk137_71:
	vmov.f32 s4, s22
	vmov.f32 s5, s22
	vmov.f32 s6, s22
	vmov.f32 s7, s22
.Lgk137_72:
	vsub.f32 s4, s28, s4
	vsub.f32 s5, s29, s5
	vsub.f32 s6, s30, s6
	vsub.f32 s7, s31, s7
.Lgk137_73:
	add r12, sp, #176
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #176
	vstmia r12, {s8-s11}
.Lgk137_74:
	vmov.f32 s4, s24
	vmov.f32 s5, s24
	vmov.f32 s6, s24
	vmov.f32 s7, s24
.Lgk137_75:
	vsub.f32 s4, s20, s4
	vsub.f32 s5, s21, s5
	vsub.f32 s6, s22, s6
	vsub.f32 s7, s23, s7
.Lgk137_76:
	add r12, sp, #224
	vldmia r12, {s8-s11}
	vmov.f32 s9, s5
	add r12, sp, #224
	vstmia r12, {s8-s11}
.Lgk137_77:
	vldmia sp, {s8-s11}
	add r12, sp, #48
	vldmia r12, {s20-s23}
	vsub.f32 s4, s8, s20
	vsub.f32 s5, s9, s21
	vsub.f32 s6, s10, s22
	vsub.f32 s7, s11, s23
.Lgk137_78:
	add r12, sp, #80
	vldmia r12, {s8-s11}
	vmov.f32 s8, s4
	add r12, sp, #80
	vstmia r12, {s8-s11}
.Lgk137_79:
	vmov.f32 s4, s2
	vmov.f32 s5, s2
	vmov.f32 s6, s2
	vmov.f32 s7, s2
.Lgk137_80:
	vsub.f32 s4, s16, s4
	vsub.f32 s5, s17, s5
	vsub.f32 s6, s18, s6
	vsub.f32 s7, s19, s7
.Lgk137_81:
	add r12, sp, #144
	vldmia r12, {s8-s11}
	vmov.f32 s9, s5
	add r12, sp, #144
	vstmia r12, {s8-s11}
.Lgk137_82:
	vmov.f32 s4, s16
	vmov.f32 s5, s16
	vmov.f32 s6, s16
	vmov.f32 s7, s16
.Lgk137_83:
	vsub.f32 s4, s12, s4
	vsub.f32 s5, s13, s5
	vsub.f32 s6, s14, s6
	vsub.f32 s7, s15, s7
.Lgk137_84:
	add r12, sp, #192
	vldmia r12, {s8-s11}
	vmov.f32 s10, s6
	add r12, sp, #192
	vstmia r12, {s8-s11}
.Lgk137_85:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk137_86:
	vsub.f32 s8, s0, s8
	vsub.f32 s9, s1, s9
	vsub.f32 s10, s2, s10
	vsub.f32 s11, s3, s11
.Lgk137_87:
	add r12, sp, #256
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #256
	vstmia r12, {s12-s15}
.Lgk137_88:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	add r12, sp, #80
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk137_89:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s12, s4
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk137_90:
	add r12, sp, #368
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk137_91:
	add r12, sp, #352
	vldmia r12, {s12-s15}
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk137_92:
	add r12, sp, #160
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #160
	vstmia r12, {s12-s15}
.Lgk137_93:
	add r12, sp, #336
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk137_94:
	add r12, sp, #368
	vldmia r12, {s12-s15}
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk137_95:
	add r12, sp, #208
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #208
	vstmia r12, {s12-s15}
.Lgk137_96:
	add r12, sp, #352
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_97:
	add r12, sp, #336
	vldmia r12, {s12-s15}
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk137_98:
	add r12, sp, #272
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #272
	vstmia r12, {s12-s15}
.Lgk137_99:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk137_100:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk137_101:
	vdiv.f32 s12, s8, s4
	vdiv.f32 s13, s9, s5
	vdiv.f32 s14, s10, s6
	vdiv.f32 s15, s11, s7
.Lgk137_102:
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
.Lgk137_103:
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
.Lgk137_104:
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
.Lgk137_105:
	add r12, sp, #32
	vldmia r12, {s8-s11}
	add r12, sp, #320
	vldmia r12, {s0-s3}
	vmov.f32 s3, s11
	add r12, sp, #320
	vstmia r12, {s0-s3}
.Lgk137_106:
.Lgk137_107:
	add r12, sp, #32
	vldmia r12, {s8-s11}
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk137_108:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmov.f32 s12, s4
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk137_109:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_110:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk137_111:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk137_112:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk137_113:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_114:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk137_115:
	add r12, sp, #176
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_116:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_117:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk137_118:
	add r12, sp, #224
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk137_119:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_120:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk137_121:
	add r12, sp, #144
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk137_122:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_123:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk137_124:
	add r12, sp, #192
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk137_125:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_126:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk137_127:
	add r12, sp, #256
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_128:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_129:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk137_130:
	add r12, sp, #160
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk137_131:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_132:
	add r12, sp, #240
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #240
	vstmia r12, {s12-s15}
.Lgk137_133:
	add r12, sp, #208
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk137_134:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_135:
	add r12, sp, #288
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #288
	vstmia r12, {s12-s15}
.Lgk137_136:
	add r12, sp, #272
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk137_137:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk137_138:
	add r12, sp, #304
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #304
	vstmia r12, {s12-s15}
.Lgk137_139:
	add r12, sp, #400
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk137_140:
	add r12, sp, #240
	vldmia r12, {s8-s11}
	vmul.f32 s12, s8, s4
	vmul.f32 s13, s9, s5
	vmul.f32 s14, s10, s6
	vmul.f32 s15, s11, s7
.Lgk137_141:
	ldr r3, [sp, #16]
	add r12, sp, #240
	vldmia r12, {s8-s11}
	add r12, r10, r3
	vstmia r12, {s8-s11}
.Lgk137_142:
	add r12, sp, #400
	vldmia r12, {s8-s11}
	vmov.f32 s4, s9
	vmov.f32 s5, s9
	vmov.f32 s6, s9
	vmov.f32 s7, s9
.Lgk137_143:
	add r12, sp, #288
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk137_144:
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
.Lgk137_145:
	ldr r3, [sp, #16]
	add r12, sp, #288
	vldmia r12, {s8-s11}
	add r12, r10, r3
	add r12, r12, #16
	vstmia r12, {s8-s11}
.Lgk137_146:
	add r12, sp, #400
	vldmia r12, {s8-s11}
	vmov.f32 s4, s10
	vmov.f32 s5, s10
	vmov.f32 s6, s10
	vmov.f32 s7, s10
.Lgk137_147:
	add r12, sp, #304
	vldmia r12, {s8-s11}
	vmul.f32 s4, s8, s4
	vmul.f32 s5, s9, s5
	vmul.f32 s6, s10, s6
	vmul.f32 s7, s11, s7
.Lgk137_148:
	vadd.f32 s4, s12, s4
	vadd.f32 s5, s13, s5
	vadd.f32 s6, s14, s6
	vadd.f32 s7, s15, s7
.Lgk137_149:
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
.Lgk137_150:
	ldr r3, [sp, #16]
	add r12, sp, #304
	vldmia r12, {s12-s15}
	add r12, r10, r3
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk137_151:
	ldr r3, [sp, #16]
	add r12, sp, #320
	vldmia r12, {s12-s15}
	add r12, r10, r3
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk137_152:
	ldr r0, [sp, #16]
.Lgk137_153:
.Lgk137_154:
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
.Lgk138_0:
.Lgk138_1:
	mov r4, r0
.Lgk138_2:
	mov r5, r1
.Lgk138_3:
	ldr r12, =__gk_symoff_matrix_identity_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk138_4:
	mov r0, r4
.Lgk138_5:
.Lgk138_6:
	add r12, r10, r3
	blx r12
.Lgk138_7:
.Lgk138_8:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk138_9:
	add r12, r10, r4
	add r12, r12, #48
	vstr s12, [r12]
.Lgk138_10:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk138_11:
	add r12, r10, r4
	add r12, r12, #52
	vstr s12, [r12]
.Lgk138_12:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk138_13:
	add r12, r10, r4
	add r12, r12, #56
	vstr s12, [r12]
.Lgk138_14:
	mov r0, r4
.Lgk138_15:
.Lgk138_16:
	pop {r4, r5, pc}
	.size gkfn_matrix_translate_bang, .-gkfn_matrix_translate_bang
	.ltorg

	.global gkfn_matrix_translate_plus_bang
	.type gkfn_matrix_translate_plus_bang, %function
gkfn_matrix_translate_plus_bang:
	push {lr}
.Lgk139_0:
.Lgk139_1:
.Lgk139_2:
.Lgk139_3:
.Lgk139_4:
	add r12, r10, r1
	add r12, r12, #48
	vldr s12, [r12]
.Lgk139_5:
.Lgk139_6:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk139_7:
	vadd.f32 s12, s12, s8
.Lgk139_8:
	add r12, r10, r0
	add r12, r12, #48
	vstr s12, [r12]
.Lgk139_9:
	add r12, r10, r1
	add r12, r12, #52
	vldr s12, [r12]
.Lgk139_10:
.Lgk139_11:
	add r12, r10, r2
	add r12, r12, #4
	vldr s8, [r12]
.Lgk139_12:
	vadd.f32 s12, s12, s8
.Lgk139_13:
	add r12, r10, r0
	add r12, r12, #52
	vstr s12, [r12]
.Lgk139_14:
	add r12, r10, r1
	add r12, r12, #56
	vldr s12, [r12]
.Lgk139_15:
.Lgk139_16:
	add r12, r10, r2
	add r12, r12, #8
	vldr s8, [r12]
.Lgk139_17:
	vadd.f32 s12, s12, s8
.Lgk139_18:
	add r12, r10, r0
	add r12, r12, #56
	vstr s12, [r12]
.Lgk139_19:
	cmp r0, r1
	beq .Lgk139_31
.Lgk139_20:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk139_21:
.Lgk139_22:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk139_23:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
.Lgk139_24:
.Lgk139_25:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk139_26:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s12-s15}
.Lgk139_27:
.Lgk139_28:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk139_29:
.Lgk139_30:
	b .Lgk139_32
.Lgk139_31:
	vmov s12, r11
.Lgk139_32:
.Lgk139_33:
.Lgk139_34:
	pop {pc}
	.size gkfn_matrix_translate_plus_bang, .-gkfn_matrix_translate_plus_bang
	.ltorg

	.global gkfn_matrix_scale_bang
	.type gkfn_matrix_scale_bang, %function
gkfn_matrix_scale_bang:
	push {lr}
.Lgk140_0:
.Lgk140_1:
.Lgk140_2:
.Lgk140_3:
	ldr r3, =0x0
.Lgk140_4:
.Lgk140_5:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk140_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk140_7:
	ldr r3, =0x0
.Lgk140_8:
.Lgk140_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk140_10:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk140_11:
	ldr r3, =0x0
.Lgk140_12:
.Lgk140_13:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk140_14:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk140_15:
	ldr r3, =0x0
.Lgk140_16:
.Lgk140_17:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk140_18:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk140_19:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk140_20:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk140_21:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk140_22:
	add r12, r10, r0
	add r12, r12, #20
	vstr s12, [r12]
.Lgk140_23:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk140_24:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk140_25:
	ldr r12, =gk_static_85
	vldr s12, [r12]
.Lgk140_26:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk140_27:
.Lgk140_28:
.Lgk140_29:
	pop {pc}
	.size gkfn_matrix_scale_bang, .-gkfn_matrix_scale_bang
	.ltorg

	.global gkfn_scale_matrix_bang
	.type gkfn_scale_matrix_bang, %function
gkfn_scale_matrix_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk141_0:
.Lgk141_1:
.Lgk141_2:
.Lgk141_3:
.Lgk141_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk141_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk141_6:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk141_7:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk141_8:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s16-s19}
.Lgk141_9:
	vmov.f32 s20, s12
	vmov.f32 s21, s12
	vmov.f32 s22, s12
	vmov.f32 s23, s12
.Lgk141_10:
	vmul.f32 s8, s8, s20
	vmul.f32 s9, s9, s21
	vmul.f32 s10, s10, s22
	vmul.f32 s11, s11, s23
.Lgk141_11:
	vmov.f32 s20, s13
	vmov.f32 s21, s13
	vmov.f32 s22, s13
	vmov.f32 s23, s13
.Lgk141_12:
	vmul.f32 s4, s4, s20
	vmul.f32 s5, s5, s21
	vmul.f32 s6, s6, s22
	vmul.f32 s7, s7, s23
.Lgk141_13:
	vmov.f32 s20, s14
	vmov.f32 s21, s14
	vmov.f32 s22, s14
	vmov.f32 s23, s14
.Lgk141_14:
	vmul.f32 s0, s0, s20
	vmul.f32 s1, s1, s21
	vmul.f32 s2, s2, s22
	vmul.f32 s3, s3, s23
.Lgk141_15:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk141_16:
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk141_17:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk141_18:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk141_19:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk141_20:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s16-s19}
.Lgk141_21:
.Lgk141_22:
.Lgk141_23:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_scale_matrix_bang, .-gkfn_scale_matrix_bang
	.ltorg

	.global gkfn_matrix_inv_scale_bang
	.type gkfn_matrix_inv_scale_bang, %function
gkfn_matrix_inv_scale_bang:
	push {r8, lr}
.Lgk142_0:
.Lgk142_1:
.Lgk142_2:
.Lgk142_3:
	ldr r3, =0x0
.Lgk142_4:
.Lgk142_5:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk142_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk142_7:
	ldr r3, =0x0
.Lgk142_8:
.Lgk142_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk142_10:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk142_11:
	ldr r3, =0x0
.Lgk142_12:
.Lgk142_13:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk142_14:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk142_15:
	ldr r3, =0x0
.Lgk142_16:
.Lgk142_17:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk142_18:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk142_19:
	ldr r12, =gk_static_86
	vldr s12, [r12]
.Lgk142_20:
	add r12, r10, r1
	vldr s8, [r12]
.Lgk142_21:
	ldr r12, =gk_static_87
	vldr s4, [r12]
.Lgk142_22:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk142_26
.Lgk142_23:
.Lgk142_24:
	vdiv.f32 s12, s12, s8
.Lgk142_25:
	b .Lgk142_35
.Lgk142_26:
	ldr r3, =0x7f7fffff
.Lgk142_27:
	ldr r2, =0x80000000
.Lgk142_28:
	vmov r8, s12
.Lgk142_29:
	and r8, r8, r2
.Lgk142_30:
	eor r3, r3, r8
.Lgk142_31:
	vmov r8, s8
.Lgk142_32:
	and r8, r8, r2
.Lgk142_33:
	eor r3, r3, r8
.Lgk142_34:
	vmov s12, r3
.Lgk142_35:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk142_36:
	ldr r12, =gk_static_88
	vldr s12, [r12]
.Lgk142_37:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk142_38:
	ldr r12, =gk_static_89
	vldr s4, [r12]
.Lgk142_39:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk142_43
.Lgk142_40:
.Lgk142_41:
	vdiv.f32 s12, s12, s8
.Lgk142_42:
	b .Lgk142_52
.Lgk142_43:
	ldr r3, =0x7f7fffff
.Lgk142_44:
	ldr r2, =0x80000000
.Lgk142_45:
	vmov r8, s12
.Lgk142_46:
	and r8, r8, r2
.Lgk142_47:
	eor r3, r3, r8
.Lgk142_48:
	vmov r8, s8
.Lgk142_49:
	and r8, r8, r2
.Lgk142_50:
	eor r3, r3, r8
.Lgk142_51:
	vmov s12, r3
.Lgk142_52:
	add r12, r10, r0
	add r12, r12, #20
	vstr s12, [r12]
.Lgk142_53:
	ldr r12, =gk_static_90
	vldr s12, [r12]
.Lgk142_54:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk142_55:
	ldr r12, =gk_static_91
	vldr s4, [r12]
.Lgk142_56:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk142_60
.Lgk142_57:
.Lgk142_58:
	vdiv.f32 s12, s12, s8
.Lgk142_59:
	b .Lgk142_69
.Lgk142_60:
	ldr r3, =0x7f7fffff
.Lgk142_61:
	ldr r2, =0x80000000
.Lgk142_62:
	vmov r1, s12
.Lgk142_63:
	and r1, r1, r2
.Lgk142_64:
	eor r3, r3, r1
.Lgk142_65:
	vmov r1, s8
.Lgk142_66:
	and r1, r1, r2
.Lgk142_67:
	eor r3, r3, r1
.Lgk142_68:
	vmov s12, r3
.Lgk142_69:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk142_70:
	ldr r12, =gk_static_92
	vldr s12, [r12]
.Lgk142_71:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk142_72:
.Lgk142_73:
.Lgk142_74:
	pop {r8, pc}
	.size gkfn_matrix_inv_scale_bang, .-gkfn_matrix_inv_scale_bang
	.ltorg

	.global gkfn_column_scale_matrix_bang
	.type gkfn_column_scale_matrix_bang, %function
gkfn_column_scale_matrix_bang:
	push {lr}
	vpush {d8, d9}
.Lgk143_0:
.Lgk143_1:
.Lgk143_2:
.Lgk143_3:
.Lgk143_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk143_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk143_6:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk143_7:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk143_8:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s16-s19}
.Lgk143_9:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk143_10:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk143_11:
	vmul.f32 s0, s0, s12
	vmul.f32 s1, s1, s13
	vmul.f32 s2, s2, s14
	vmul.f32 s3, s3, s15
.Lgk143_12:
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk143_13:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk143_14:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk143_15:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk143_16:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s16-s19}
.Lgk143_17:
.Lgk143_18:
.Lgk143_19:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_column_scale_matrix_bang, .-gkfn_column_scale_matrix_bang
	.ltorg

	.global gkfn_matrix_rotate_x_bang
	.type gkfn_matrix_rotate_x_bang, %function
gkfn_matrix_rotate_x_bang:
	push {r4, r5, r6, lr}
.Lgk144_0:
.Lgk144_1:
	mov r4, r0
.Lgk144_2:
	mov r5, r1
.Lgk144_3:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk144_4:
	mov r0, r5
.Lgk144_5:
.Lgk144_6:
	add r12, r10, r3
	blx r12
.Lgk144_7:
	mov r6, r0
.Lgk144_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk144_9:
	mov r0, r5
.Lgk144_10:
.Lgk144_11:
	add r12, r10, r3
	blx r12
.Lgk144_12:
.Lgk144_13:
	vmov s12, r6
.Lgk144_14:
	vmov s8, r0
.Lgk144_15:
	ldr r3, =0x0
.Lgk144_16:
.Lgk144_17:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk144_18:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk144_19:
	ldr r3, =0x0
.Lgk144_20:
.Lgk144_21:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk144_22:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk144_23:
	ldr r3, =0x0
.Lgk144_24:
.Lgk144_25:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk144_26:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk144_27:
	ldr r3, =0x0
.Lgk144_28:
.Lgk144_29:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk144_30:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s4-s7}
.Lgk144_31:
	ldr r12, =gk_static_93
	vldr s4, [r12]
.Lgk144_32:
	add r12, r10, r4
	vstr s4, [r12]
.Lgk144_33:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk144_34:
	add r12, r10, r4
	add r12, r12, #24
	vstr s12, [r12]
.Lgk144_35:
	ldr r12, =gk_static_94
	vldr s4, [r12]
.Lgk144_36:
	vsub.f32 s4, s4, s12
.Lgk144_37:
	add r12, r10, r4
	add r12, r12, #36
	vstr s4, [r12]
.Lgk144_38:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk144_39:
.Lgk144_40:
	ldr r12, =gk_static_95
	vldr s12, [r12]
.Lgk144_41:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk144_42:
	mov r0, r4
.Lgk144_43:
.Lgk144_44:
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_x_bang, .-gkfn_matrix_rotate_x_bang
	.ltorg

	.global gkfn_matrix_rotate_y_bang
	.type gkfn_matrix_rotate_y_bang, %function
gkfn_matrix_rotate_y_bang:
	push {r4, r5, r6, lr}
.Lgk145_0:
.Lgk145_1:
	mov r4, r0
.Lgk145_2:
	mov r5, r1
.Lgk145_3:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk145_4:
	mov r0, r5
.Lgk145_5:
.Lgk145_6:
	add r12, r10, r3
	blx r12
.Lgk145_7:
	mov r6, r0
.Lgk145_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk145_9:
	mov r0, r5
.Lgk145_10:
.Lgk145_11:
	add r12, r10, r3
	blx r12
.Lgk145_12:
.Lgk145_13:
	vmov s12, r6
.Lgk145_14:
	vmov s8, r0
.Lgk145_15:
	ldr r3, =0x0
.Lgk145_16:
.Lgk145_17:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk145_18:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk145_19:
	ldr r3, =0x0
.Lgk145_20:
.Lgk145_21:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk145_22:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk145_23:
	ldr r3, =0x0
.Lgk145_24:
.Lgk145_25:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk145_26:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk145_27:
	ldr r3, =0x0
.Lgk145_28:
.Lgk145_29:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk145_30:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s4-s7}
.Lgk145_31:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk145_32:
	ldr r12, =gk_static_96
	vldr s4, [r12]
.Lgk145_33:
	vsub.f32 s4, s4, s12
.Lgk145_34:
	add r12, r10, r4
	add r12, r12, #8
	vstr s4, [r12]
.Lgk145_35:
	ldr r12, =gk_static_97
	vldr s4, [r12]
.Lgk145_36:
	add r12, r10, r4
	add r12, r12, #20
	vstr s4, [r12]
.Lgk145_37:
	add r12, r10, r4
	add r12, r12, #32
	vstr s12, [r12]
.Lgk145_38:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk145_39:
.Lgk145_40:
	ldr r12, =gk_static_98
	vldr s12, [r12]
.Lgk145_41:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk145_42:
	mov r0, r4
.Lgk145_43:
.Lgk145_44:
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_y_bang, .-gkfn_matrix_rotate_y_bang
	.ltorg

	.global gkfn_matrix_rotate_z_bang
	.type gkfn_matrix_rotate_z_bang, %function
gkfn_matrix_rotate_z_bang:
	push {r4, r5, r6, lr}
.Lgk146_0:
.Lgk146_1:
	mov r4, r0
.Lgk146_2:
	mov r5, r1
.Lgk146_3:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk146_4:
	mov r0, r5
.Lgk146_5:
.Lgk146_6:
	add r12, r10, r3
	blx r12
.Lgk146_7:
	mov r6, r0
.Lgk146_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk146_9:
	mov r0, r5
.Lgk146_10:
.Lgk146_11:
	add r12, r10, r3
	blx r12
.Lgk146_12:
.Lgk146_13:
	vmov s12, r6
.Lgk146_14:
	vmov s8, r0
.Lgk146_15:
	ldr r3, =0x0
.Lgk146_16:
.Lgk146_17:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk146_18:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk146_19:
	ldr r3, =0x0
.Lgk146_20:
.Lgk146_21:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk146_22:
	add r12, r10, r4
	add r12, r12, #16
	vstmia r12, {s4-s7}
.Lgk146_23:
	ldr r3, =0x0
.Lgk146_24:
.Lgk146_25:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk146_26:
	add r12, r10, r4
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk146_27:
	ldr r3, =0x0
.Lgk146_28:
.Lgk146_29:
	vmov s4, r3
	mov r12, #0
	vmov s5, r12
	vmov s6, r12
	vmov s7, r12
.Lgk146_30:
	add r12, r10, r4
	add r12, r12, #48
	vstmia r12, {s4-s7}
.Lgk146_31:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk146_32:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk146_33:
	ldr r12, =gk_static_99
	vldr s4, [r12]
.Lgk146_34:
	vsub.f32 s4, s4, s12
.Lgk146_35:
	add r12, r10, r4
	add r12, r12, #16
	vstr s4, [r12]
.Lgk146_36:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk146_37:
.Lgk146_38:
	ldr r12, =gk_static_100
	vldr s12, [r12]
.Lgk146_39:
	add r12, r10, r4
	add r12, r12, #40
	vstr s12, [r12]
.Lgk146_40:
	ldr r12, =gk_static_101
	vldr s12, [r12]
.Lgk146_41:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk146_42:
	mov r0, r4
.Lgk146_43:
.Lgk146_44:
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_z_bang, .-gkfn_matrix_rotate_z_bang
	.ltorg

	.global gkfn_matrix_rotate_zyx_bang
	.type gkfn_matrix_rotate_zyx_bang, %function
gkfn_matrix_rotate_zyx_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk147_0:
.Lgk147_1:
	mov r4, r0
.Lgk147_2:
	mov r5, r1
.Lgk147_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk147_4:
.Lgk147_5:
	ldr r3, =0x0
.Lgk147_6:
.Lgk147_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk147_9:
	ldr r3, =0x0
.Lgk147_10:
.Lgk147_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk147_13:
	ldr r3, =0x0
.Lgk147_14:
.Lgk147_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk147_17:
	ldr r3, =0x0
.Lgk147_18:
.Lgk147_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk147_21:
.Lgk147_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk147_23:
.Lgk147_24:
	ldr r3, =0x0
.Lgk147_25:
.Lgk147_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk147_28:
	ldr r3, =0x0
.Lgk147_29:
.Lgk147_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk147_32:
	ldr r3, =0x0
.Lgk147_33:
.Lgk147_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk147_36:
	ldr r3, =0x0
.Lgk147_37:
.Lgk147_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk147_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk147_40:
.Lgk147_41:
.Lgk147_42:
.Lgk147_43:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_44:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk147_45:
	mov r0, r4
.Lgk147_46:
	vmov r1, s12
.Lgk147_47:
.Lgk147_48:
	add r12, r10, r3
	blx r12
.Lgk147_49:
.Lgk147_50:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_51:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk147_52:
	mov r0, r6
.Lgk147_53:
	vmov r1, s12
.Lgk147_54:
.Lgk147_55:
	add r12, r10, r3
	blx r12
.Lgk147_56:
.Lgk147_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_58:
	mov r0, r7
.Lgk147_59:
	mov r1, r6
.Lgk147_60:
	mov r2, r4
.Lgk147_61:
.Lgk147_62:
	add r12, r10, r3
	blx r12
.Lgk147_63:
.Lgk147_64:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_65:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk147_66:
	mov r0, r6
.Lgk147_67:
	vmov r1, s12
.Lgk147_68:
.Lgk147_69:
	add r12, r10, r3
	blx r12
.Lgk147_70:
.Lgk147_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk147_72:
	mov r0, r4
.Lgk147_73:
	mov r1, r6
.Lgk147_74:
	mov r2, r7
.Lgk147_75:
.Lgk147_76:
	add r12, r10, r3
	blx r12
.Lgk147_77:
.Lgk147_78:
.Lgk147_79:
	mov r0, r4
.Lgk147_80:
.Lgk147_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_zyx_bang, .-gkfn_matrix_rotate_zyx_bang
	.ltorg

	.global gkfn_matrix_rotate_xyz_bang
	.type gkfn_matrix_rotate_xyz_bang, %function
gkfn_matrix_rotate_xyz_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk148_0:
.Lgk148_1:
	mov r4, r0
.Lgk148_2:
	mov r5, r1
.Lgk148_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk148_4:
.Lgk148_5:
	ldr r3, =0x0
.Lgk148_6:
.Lgk148_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk148_9:
	ldr r3, =0x0
.Lgk148_10:
.Lgk148_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk148_13:
	ldr r3, =0x0
.Lgk148_14:
.Lgk148_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk148_17:
	ldr r3, =0x0
.Lgk148_18:
.Lgk148_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk148_21:
.Lgk148_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk148_23:
.Lgk148_24:
	ldr r3, =0x0
.Lgk148_25:
.Lgk148_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk148_28:
	ldr r3, =0x0
.Lgk148_29:
.Lgk148_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk148_32:
	ldr r3, =0x0
.Lgk148_33:
.Lgk148_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk148_36:
	ldr r3, =0x0
.Lgk148_37:
.Lgk148_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk148_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk148_40:
.Lgk148_41:
.Lgk148_42:
.Lgk148_43:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk148_44:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk148_45:
	mov r0, r4
.Lgk148_46:
	vmov r1, s12
.Lgk148_47:
.Lgk148_48:
	add r12, r10, r3
	blx r12
.Lgk148_49:
.Lgk148_50:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk148_51:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk148_52:
	mov r0, r6
.Lgk148_53:
	vmov r1, s12
.Lgk148_54:
.Lgk148_55:
	add r12, r10, r3
	blx r12
.Lgk148_56:
.Lgk148_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk148_58:
	mov r0, r7
.Lgk148_59:
	mov r1, r6
.Lgk148_60:
	mov r2, r4
.Lgk148_61:
.Lgk148_62:
	add r12, r10, r3
	blx r12
.Lgk148_63:
.Lgk148_64:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk148_65:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk148_66:
	mov r0, r6
.Lgk148_67:
	vmov r1, s12
.Lgk148_68:
.Lgk148_69:
	add r12, r10, r3
	blx r12
.Lgk148_70:
.Lgk148_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk148_72:
	mov r0, r4
.Lgk148_73:
	mov r1, r6
.Lgk148_74:
	mov r2, r7
.Lgk148_75:
.Lgk148_76:
	add r12, r10, r3
	blx r12
.Lgk148_77:
.Lgk148_78:
.Lgk148_79:
	mov r0, r4
.Lgk148_80:
.Lgk148_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_xyz_bang, .-gkfn_matrix_rotate_xyz_bang
	.ltorg

	.global gkfn_matrix_rotate_zxy_bang
	.type gkfn_matrix_rotate_zxy_bang, %function
gkfn_matrix_rotate_zxy_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk149_0:
.Lgk149_1:
	mov r4, r0
.Lgk149_2:
	mov r5, r1
.Lgk149_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk149_4:
.Lgk149_5:
	ldr r3, =0x0
.Lgk149_6:
.Lgk149_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk149_9:
	ldr r3, =0x0
.Lgk149_10:
.Lgk149_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk149_13:
	ldr r3, =0x0
.Lgk149_14:
.Lgk149_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk149_17:
	ldr r3, =0x0
.Lgk149_18:
.Lgk149_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk149_21:
.Lgk149_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk149_23:
.Lgk149_24:
	ldr r3, =0x0
.Lgk149_25:
.Lgk149_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk149_28:
	ldr r3, =0x0
.Lgk149_29:
.Lgk149_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk149_32:
	ldr r3, =0x0
.Lgk149_33:
.Lgk149_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk149_36:
	ldr r3, =0x0
.Lgk149_37:
.Lgk149_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk149_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk149_40:
.Lgk149_41:
.Lgk149_42:
.Lgk149_43:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk149_44:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk149_45:
	mov r0, r4
.Lgk149_46:
	vmov r1, s12
.Lgk149_47:
.Lgk149_48:
	add r12, r10, r3
	blx r12
.Lgk149_49:
.Lgk149_50:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk149_51:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk149_52:
	mov r0, r6
.Lgk149_53:
	vmov r1, s12
.Lgk149_54:
.Lgk149_55:
	add r12, r10, r3
	blx r12
.Lgk149_56:
.Lgk149_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk149_58:
	mov r0, r7
.Lgk149_59:
	mov r1, r6
.Lgk149_60:
	mov r2, r4
.Lgk149_61:
.Lgk149_62:
	add r12, r10, r3
	blx r12
.Lgk149_63:
.Lgk149_64:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk149_65:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk149_66:
	mov r0, r6
.Lgk149_67:
	vmov r1, s12
.Lgk149_68:
.Lgk149_69:
	add r12, r10, r3
	blx r12
.Lgk149_70:
.Lgk149_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk149_72:
	mov r0, r4
.Lgk149_73:
	mov r1, r6
.Lgk149_74:
	mov r2, r7
.Lgk149_75:
.Lgk149_76:
	add r12, r10, r3
	blx r12
.Lgk149_77:
.Lgk149_78:
.Lgk149_79:
	mov r0, r4
.Lgk149_80:
.Lgk149_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_zxy_bang, .-gkfn_matrix_rotate_zxy_bang
	.ltorg

	.global gkfn_matrix_rotate_yxz_bang
	.type gkfn_matrix_rotate_yxz_bang, %function
gkfn_matrix_rotate_yxz_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk150_0:
.Lgk150_1:
	mov r4, r0
.Lgk150_2:
	mov r5, r1
.Lgk150_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk150_4:
.Lgk150_5:
	ldr r3, =0x0
.Lgk150_6:
.Lgk150_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk150_9:
	ldr r3, =0x0
.Lgk150_10:
.Lgk150_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk150_13:
	ldr r3, =0x0
.Lgk150_14:
.Lgk150_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk150_17:
	ldr r3, =0x0
.Lgk150_18:
.Lgk150_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk150_21:
.Lgk150_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk150_23:
.Lgk150_24:
	ldr r3, =0x0
.Lgk150_25:
.Lgk150_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk150_28:
	ldr r3, =0x0
.Lgk150_29:
.Lgk150_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk150_32:
	ldr r3, =0x0
.Lgk150_33:
.Lgk150_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk150_36:
	ldr r3, =0x0
.Lgk150_37:
.Lgk150_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk150_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk150_40:
.Lgk150_41:
.Lgk150_42:
.Lgk150_43:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk150_44:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk150_45:
	mov r0, r4
.Lgk150_46:
	vmov r1, s12
.Lgk150_47:
.Lgk150_48:
	add r12, r10, r3
	blx r12
.Lgk150_49:
.Lgk150_50:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk150_51:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk150_52:
	mov r0, r6
.Lgk150_53:
	vmov r1, s12
.Lgk150_54:
.Lgk150_55:
	add r12, r10, r3
	blx r12
.Lgk150_56:
.Lgk150_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk150_58:
	mov r0, r7
.Lgk150_59:
	mov r1, r6
.Lgk150_60:
	mov r2, r4
.Lgk150_61:
.Lgk150_62:
	add r12, r10, r3
	blx r12
.Lgk150_63:
.Lgk150_64:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk150_65:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk150_66:
	mov r0, r6
.Lgk150_67:
	vmov r1, s12
.Lgk150_68:
.Lgk150_69:
	add r12, r10, r3
	blx r12
.Lgk150_70:
.Lgk150_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk150_72:
	mov r0, r4
.Lgk150_73:
	mov r1, r6
.Lgk150_74:
	mov r2, r7
.Lgk150_75:
.Lgk150_76:
	add r12, r10, r3
	blx r12
.Lgk150_77:
.Lgk150_78:
.Lgk150_79:
	mov r0, r4
.Lgk150_80:
.Lgk150_81:
	add sp, sp, #128
	pop {r4, r5, r6, r7, pc}
	.size gkfn_matrix_rotate_yxz_bang, .-gkfn_matrix_rotate_yxz_bang
	.ltorg

	.global gkfn_matrix_rotate_yzx_bang
	.type gkfn_matrix_rotate_yzx_bang, %function
gkfn_matrix_rotate_yzx_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #128
.Lgk151_0:
.Lgk151_1:
	mov r4, r0
.Lgk151_2:
	mov r5, r1
.Lgk151_3:
	mov r6, sp
	sub r6, r6, r10
.Lgk151_4:
.Lgk151_5:
	ldr r3, =0x0
.Lgk151_6:
.Lgk151_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_8:
	add r12, r10, r6
	vstmia r12, {s12-s15}
.Lgk151_9:
	ldr r3, =0x0
.Lgk151_10:
.Lgk151_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_12:
	add r12, r10, r6
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk151_13:
	ldr r3, =0x0
.Lgk151_14:
.Lgk151_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_16:
	add r12, r10, r6
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk151_17:
	ldr r3, =0x0
.Lgk151_18:
.Lgk151_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_20:
	add r12, r10, r6
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk151_21:
.Lgk151_22:
	add r7, sp, #64
	sub r7, r7, r10
.Lgk151_23:
.Lgk151_24:
	ldr r3, =0x0
.Lgk151_25:
.Lgk151_26:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_27:
	add r12, r10, r7
	vstmia r12, {s12-s15}
.Lgk151_28:
	ldr r3, =0x0
.Lgk151_29:
.Lgk151_30:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_31:
	add r12, r10, r7
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk151_32:
	ldr r3, =0x0
.Lgk151_33:
.Lgk151_34:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_35:
	add r12, r10, r7
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk151_36:
	ldr r3, =0x0
.Lgk151_37:
.Lgk151_38:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk151_39:
	add r12, r10, r7
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk151_40:
.Lgk151_41:
.Lgk151_42:
.Lgk151_43:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk151_44:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk151_45:
	mov r0, r4
.Lgk151_46:
	vmov r1, s12
.Lgk151_47:
.Lgk151_48:
	add r12, r10, r3
	blx r12
.Lgk151_49:
.Lgk151_50:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk151_51:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk151_52:
	mov r0, r6
.Lgk151_53:
	vmov r1, s12
.Lgk151_54:
.Lgk151_55:
	add r12, r10, r3
	blx r12
.Lgk151_56:
.Lgk151_57:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk151_58:
	mov r0, r7
.Lgk151_59:
	mov r1, r6
.Lgk151_60:
	mov r2, r4
.Lgk151_61:
.Lgk151_62:
	add r12, r10, r3
	blx r12
.Lgk151_63:
.Lgk151_64:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk151_65:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk151_66:
	mov r0, r6
.Lgk151_67:
	vmov r1, s12
.Lgk151_68:
.Lgk151_69:
	add r12, r10, r3
	blx r12
.Lgk151_70:
.Lgk151_71:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk151_72:
	mov r0, r4
.Lgk151_73:
	mov r1, r6
.Lgk151_74:
	mov r2, r7
.Lgk151_75:
.Lgk151_76:
	add r12, r10, r3
	blx r12
.Lgk151_77:
.Lgk151_78:
.Lgk151_79:
	mov r0, r4
.Lgk151_80:
.Lgk151_81:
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
.Lgk152_0:
.Lgk152_1:
	mov r4, r0
.Lgk152_2:
.Lgk152_3:
	mov r2, sp
	sub r2, r2, r10
.Lgk152_4:
	add r5, sp, #16
	sub r5, r5, r10
.Lgk152_5:
	add r6, sp, #32
	sub r6, r6, r10
.Lgk152_6:
.Lgk152_7:
.Lgk152_8:
.Lgk152_9:
	mov r3, r2
.Lgk152_10:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk152_11:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk152_12:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk152_13:
.Lgk152_14:
	add r12, r10, r1
	add r12, r12, #8
	vldr s8, [r12]
.Lgk152_15:
	vsub.f32 s12, s12, s8
.Lgk152_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk152_17:
	add r12, r10, r1
	add r12, r12, #8
	vldr s12, [r12]
.Lgk152_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk152_19:
	ldr r12, =gk_static_102
	vldr s12, [r12]
.Lgk152_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk152_21:
.Lgk152_22:
	ldr r12, =__gk_symoff_vector_sincos_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk152_23:
	mov r0, r5
.Lgk152_24:
	mov r1, r6
.Lgk152_25:
.Lgk152_26:
.Lgk152_27:
	add r12, r10, r3
	blx r12
.Lgk152_28:
.Lgk152_29:
	add r12, r10, r6
	add r12, r12, #4
	vldr s12, [r12]
.Lgk152_30:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk152_31:
	add r12, r10, r6
	vldr s4, [r12]
.Lgk152_32:
	add r12, r10, r5
	vldr s0, [r12]
.Lgk152_33:
	add r12, r10, r6
	add r12, r12, #8
	vldr s16, [r12]
.Lgk152_34:
	add r12, r10, r5
	add r12, r12, #8
	vldr s20, [r12]
.Lgk152_35:
.Lgk152_36:
.Lgk152_37:
.Lgk152_38:
.Lgk152_39:
.Lgk152_40:
.Lgk152_41:
	vmov.f32 s24, s12
.Lgk152_42:
	vmul.f32 s24, s24, s16
.Lgk152_43:
.Lgk152_44:
	vmov.f32 s28, s8
.Lgk152_45:
	vmul.f32 s28, s28, s4
.Lgk152_46:
.Lgk152_47:
	vmul.f32 s28, s28, s20
.Lgk152_48:
	vsub.f32 s24, s24, s28
.Lgk152_49:
	add r12, r10, r4
	vstr s24, [r12]
.Lgk152_50:
	vmov.f32 s24, s8
.Lgk152_51:
	vmul.f32 s24, s24, s0
.Lgk152_52:
	add r12, r10, r4
	add r12, r12, #4
	vstr s24, [r12]
.Lgk152_53:
	vmov.f32 s24, s12
.Lgk152_54:
	vmul.f32 s24, s24, s20
.Lgk152_55:
.Lgk152_56:
	vmov.f32 s28, s8
.Lgk152_57:
	vmul.f32 s28, s28, s4
.Lgk152_58:
.Lgk152_59:
	vmul.f32 s28, s28, s16
.Lgk152_60:
	vadd.f32 s24, s24, s28
.Lgk152_61:
	ldr r12, =gk_static_103
	vldr s28, [r12]
.Lgk152_62:
	vsub.f32 s28, s28, s24
.Lgk152_63:
	add r12, r10, r4
	add r12, r12, #8
	vstr s28, [r12]
.Lgk152_64:
	ldr r12, =gk_static_104
	vldr s24, [r12]
.Lgk152_65:
	add r12, r10, r4
	add r12, r12, #12
	vstr s24, [r12]
.Lgk152_66:
	vmov.f32 s24, s0
.Lgk152_67:
	vmul.f32 s24, s24, s20
.Lgk152_68:
	add r12, r10, r4
	add r12, r12, #16
	vstr s24, [r12]
.Lgk152_69:
	add r12, r10, r4
	add r12, r12, #20
	vstr s4, [r12]
.Lgk152_70:
	vmov.f32 s24, s0
.Lgk152_71:
	vmul.f32 s24, s24, s16
.Lgk152_72:
	add r12, r10, r4
	add r12, r12, #24
	vstr s24, [r12]
.Lgk152_73:
	ldr r12, =gk_static_105
	vldr s24, [r12]
.Lgk152_74:
	add r12, r10, r4
	add r12, r12, #28
	vstr s24, [r12]
.Lgk152_75:
	vmov.f32 s24, s8
.Lgk152_76:
	vmul.f32 s24, s24, s16
.Lgk152_77:
.Lgk152_78:
	vmov.f32 s28, s12
.Lgk152_79:
	vmul.f32 s28, s28, s4
.Lgk152_80:
.Lgk152_81:
	vmul.f32 s28, s28, s20
.Lgk152_82:
	vadd.f32 s24, s24, s28
.Lgk152_83:
	add r12, r10, r4
	add r12, r12, #32
	vstr s24, [r12]
.Lgk152_84:
	vmov.f32 s24, s12
.Lgk152_85:
	vmul.f32 s24, s24, s0
.Lgk152_86:
	ldr r12, =gk_static_106
	vldr s0, [r12]
.Lgk152_87:
	vsub.f32 s0, s0, s24
.Lgk152_88:
	add r12, r10, r4
	add r12, r12, #36
	vstr s0, [r12]
.Lgk152_89:
.Lgk152_90:
	vmul.f32 s12, s12, s4
.Lgk152_91:
.Lgk152_92:
	vmul.f32 s12, s12, s16
.Lgk152_93:
.Lgk152_94:
.Lgk152_95:
	vmul.f32 s8, s8, s20
.Lgk152_96:
	vsub.f32 s12, s12, s8
.Lgk152_97:
	add r12, r10, r4
	add r12, r12, #40
	vstr s12, [r12]
.Lgk152_98:
.Lgk152_99:
.Lgk152_100:
	ldr r12, =gk_static_107
	vldr s12, [r12]
.Lgk152_101:
	add r12, r10, r4
	add r12, r12, #44
	vstr s12, [r12]
.Lgk152_102:
	ldr r12, =gk_static_108
	vldr s12, [r12]
.Lgk152_103:
	add r12, r10, r4
	add r12, r12, #48
	vstr s12, [r12]
.Lgk152_104:
	ldr r12, =gk_static_109
	vldr s12, [r12]
.Lgk152_105:
	add r12, r10, r4
	add r12, r12, #52
	vstr s12, [r12]
.Lgk152_106:
	ldr r12, =gk_static_110
	vldr s12, [r12]
.Lgk152_107:
	add r12, r10, r4
	add r12, r12, #56
	vstr s12, [r12]
.Lgk152_108:
	ldr r12, =gk_static_111
	vldr s12, [r12]
.Lgk152_109:
	add r12, r10, r4
	add r12, r12, #60
	vstr s12, [r12]
.Lgk152_110:
	mov r0, r4
.Lgk152_111:
.Lgk152_112:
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
.Lgk153_0:
.Lgk153_1:
	mov r4, r0
.Lgk153_2:
.Lgk153_3:
	mov r5, r2
.Lgk153_4:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk153_5:
	mov r0, r4
.Lgk153_6:
.Lgk153_7:
.Lgk153_8:
	add r12, r10, r3
	blx r12
.Lgk153_9:
.Lgk153_10:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk153_11:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk153_12:
	mov r0, sp
	sub r0, r0, r10
.Lgk153_13:
.Lgk153_14:
	ldr r2, =0x0
.Lgk153_15:
.Lgk153_16:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk153_17:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk153_18:
	ldr r2, =0x0
.Lgk153_19:
.Lgk153_20:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk153_21:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk153_22:
	ldr r2, =0x0
.Lgk153_23:
.Lgk153_24:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk153_25:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk153_26:
	ldr r2, =0x0
.Lgk153_27:
.Lgk153_28:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk153_29:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk153_30:
.Lgk153_31:
.Lgk153_32:
	mov r1, r5
.Lgk153_33:
.Lgk153_34:
	add r12, r10, r3
	blx r12
.Lgk153_35:
	mov r1, r0
.Lgk153_36:
	mov r0, r4
.Lgk153_37:
.Lgk153_38:
	mov r2, r4
.Lgk153_39:
.Lgk153_40:
	add r12, r10, r6
	blx r12
.Lgk153_41:
.Lgk153_42:
	mov r0, r4
.Lgk153_43:
.Lgk153_44:
	add sp, sp, #64
	pop {r4, r5, r6, pc}
	.size gkfn_matrix_rotate_yx_bang, .-gkfn_matrix_rotate_yx_bang
	.ltorg

	.global gkfn_matrix_axis_sin_cos_vu_bang
	.type gkfn_matrix_axis_sin_cos_vu_bang, %function
gkfn_matrix_axis_sin_cos_vu_bang:
	push {lr}
.Lgk154_0:
.Lgk154_1:
.Lgk154_2:
.Lgk154_3:
.Lgk154_4:
.Lgk154_5:
	ldr r3, =0x0
.Lgk154_6:
.Lgk154_7:
	ldr r2, =0x0
.Lgk154_8:
	push {r0, r1, lr}
	mov r0, r3
	mov r1, r2
	bl __aeabi_idiv
	mov r12, r0
	pop {r0, r1, lr}
	mov r3, r12
.Lgk154_9:
.Lgk154_10:
.Lgk154_11:
	pop {pc}
	.size gkfn_matrix_axis_sin_cos_vu_bang, .-gkfn_matrix_axis_sin_cos_vu_bang
	.ltorg

	.global gkfn_matrix_axis_sin_cos_bang
	.type gkfn_matrix_axis_sin_cos_bang, %function
gkfn_matrix_axis_sin_cos_bang:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #128
.Lgk155_0:
.Lgk155_1:
	str r0, [sp, #80]
.Lgk155_2:
.Lgk155_3:
	str r2, [sp, #88]
.Lgk155_4:
.Lgk155_5:
	ldr r12, =0xc540
	add r12, r12, r10
	vldmia r12, {s0-s3}
.Lgk155_6:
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
.Lgk155_7:
	ldr r0, =0xffff
.Lgk155_8:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk155_9:
.Lgk155_10:
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_11:
.Lgk155_12:
	lsl r0, r0, #16
.Lgk155_13:
.Lgk155_14:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk155_15:
	add r12, sp, #64
	vldmia r12, {s8-s11}
	push {r0, r1}
	vmov r0, s8
	vmov r1, s4
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s12, r0
	vmov r0, s9
	vmov r1, s5
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s13, r0
	vmov r0, s10
	vmov r1, s6
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s14, r0
	vmov r0, s11
	vmov r1, s7
	cmp r0, r1
	mov r0, #0
	it eq
	mvneq r0, #0
	vmov s15, r0
	pop {r0, r1}
.Lgk155_16:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	ldrh r0, [sp, #0]
	strh r0, [sp, #0]
	ldrh r0, [sp, #4]
	strh r0, [sp, #2]
	ldrh r0, [sp, #0]
	strh r0, [sp, #4]
	ldrh r0, [sp, #4]
	strh r0, [sp, #6]
	vldmia sp, {s8-s11}
	add sp, sp, #16
	pop {r0}
.Lgk155_17:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	ldrh r0, [sp, #0]
	strh r0, [sp, #0]
	ldrh r0, [sp, #4]
	strh r0, [sp, #2]
	ldrh r0, [sp, #0]
	strh r0, [sp, #4]
	ldrh r0, [sp, #4]
	strh r0, [sp, #6]
	vldmia sp, {s12-s15}
	add sp, sp, #16
	pop {r0}
.Lgk155_18:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s8-s11}
	ldrh r0, [sp, #4]
	strh r0, [sp, #4]
	ldrh r0, [sp, #8]
	strh r0, [sp, #6]
	ldrh r0, [sp, #4]
	strh r0, [sp, #8]
	ldrh r0, [sp, #8]
	strh r0, [sp, #10]
	vldmia sp, {s8-s11}
	add sp, sp, #16
	pop {r0}
.Lgk155_19:
	push {r0}
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	ldrh r0, [sp, #4]
	strh r0, [sp, #4]
	ldrh r0, [sp, #8]
	strh r0, [sp, #6]
	ldrh r0, [sp, #4]
	strh r0, [sp, #8]
	ldrh r0, [sp, #8]
	strh r0, [sp, #10]
	vldmia sp, {s12-s15}
	add sp, sp, #16
	pop {r0}
.Lgk155_20:
	push {r0, r1}
	sub sp, sp, #32
	vstmia sp, {s8-s11}
	mov r0, #0
	strb r0, [sp, #16]
	mov r0, #0
	strb r0, [sp, #17]
	mov r0, #0
	strb r0, [sp, #18]
	mov r0, #0
	strb r0, [sp, #19]
	ldrh r0, [sp, #0]
	strh r0, [sp, #20]
	ldrh r0, [sp, #0]
	lsr r0, r0, #8
	strb r0, [sp, #21]
	ldrh r0, [sp, #2]
	strh r0, [sp, #22]
	ldrh r0, [sp, #2]
	lsr r0, r0, #8
	strb r0, [sp, #23]
	ldrh r0, [sp, #4]
	strh r0, [sp, #24]
	ldrh r0, [sp, #4]
	lsr r0, r0, #8
	strb r0, [sp, #25]
	ldrh r0, [sp, #6]
	strh r0, [sp, #26]
	ldrh r0, [sp, #6]
	lsr r0, r0, #8
	strb r0, [sp, #27]
	ldrh r0, [sp, #8]
	strh r0, [sp, #28]
	ldrh r0, [sp, #8]
	lsr r0, r0, #8
	strb r0, [sp, #29]
	ldrh r0, [sp, #10]
	strh r0, [sp, #30]
	ldrh r0, [sp, #10]
	lsr r0, r0, #8
	strb r0, [sp, #31]
	vldmia sp!, {s8-s11}
	pop {r0, r1}
.Lgk155_21:
	push {r0, r1}
	sub sp, sp, #32
	vstmia sp, {s12-s15}
	mov r0, #0
	strb r0, [sp, #16]
	mov r0, #0
	strb r0, [sp, #17]
	mov r0, #0
	strb r0, [sp, #18]
	mov r0, #0
	strb r0, [sp, #19]
	ldrh r0, [sp, #0]
	strh r0, [sp, #20]
	ldrh r0, [sp, #0]
	lsr r0, r0, #8
	strb r0, [sp, #21]
	ldrh r0, [sp, #2]
	strh r0, [sp, #22]
	ldrh r0, [sp, #2]
	lsr r0, r0, #8
	strb r0, [sp, #23]
	ldrh r0, [sp, #4]
	strh r0, [sp, #24]
	ldrh r0, [sp, #4]
	lsr r0, r0, #8
	strb r0, [sp, #25]
	ldrh r0, [sp, #6]
	strh r0, [sp, #26]
	ldrh r0, [sp, #6]
	lsr r0, r0, #8
	strb r0, [sp, #27]
	ldrh r0, [sp, #8]
	strh r0, [sp, #28]
	ldrh r0, [sp, #8]
	lsr r0, r0, #8
	strb r0, [sp, #29]
	ldrh r0, [sp, #10]
	strh r0, [sp, #30]
	ldrh r0, [sp, #10]
	lsr r0, r0, #8
	strb r0, [sp, #31]
	vldmia sp!, {s12-s15}
	pop {r0, r1}
.Lgk155_22:
	sub sp, sp, #32
	vstmia sp, {s12-s15}
	add r12, sp, #16
	vstmia r12, {s8-s11}
	vldr s12, [sp, #0]
	vldr s13, [sp, #4]
	vldr s14, [sp, #16]
	vldr s15, [sp, #20]
	add sp, sp, #32
.Lgk155_23:
	add r12, sp, #64
	vldmia r12, {s8-s11}
	vmov.f32 s4, s8
	vmov.f32 s5, s9
	vmov.f32 s6, s10
	vmov.f32 s7, s11
.Lgk155_24:
.Lgk155_25:
.Lgk155_26:
	vmov r3, s12
.Lgk155_27:
	orr r0, r0, r3
.Lgk155_28:
.Lgk155_29:
	ldr r3, [sp, #88]
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk155_30:
.Lgk155_31:
	ldr r3, =0x1
.Lgk155_32:
	add r0, r0, r3
.Lgk155_33:
.Lgk155_34:
	add r12, sp, #96
	vldmia r12, {s8-s11}
	vmov.f32 s12, s8
	vmov.f32 s13, s8
	vmov.f32 s14, s8
	vmov.f32 s15, s8
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_35:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vsub.f32 s12, s0, s12
	vsub.f32 s13, s1, s13
	vsub.f32 s14, s2, s14
	vsub.f32 s15, s3, s15
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_36:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	add r12, sp, #64
	vldmia r12, {s8-s11}
	vmov.f32 s15, s11
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk155_37:
	add r12, sp, #96
	vldmia r12, {s8-s11}
	vmov.f32 s12, s8
	vmov.f32 s13, s8
	vmov.f32 s14, s8
	vmov.f32 s15, s8
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_38:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s0, s12
	vadd.f32 s13, s1, s13
	vadd.f32 s14, s2, s14
	vadd.f32 s15, s3, s15
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_39:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	add r12, sp, #64
	vldmia r12, {s8-s11}
	vmov.f32 s13, s9
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk155_40:
	ldr r3, =0x0
.Lgk155_41:
	cmp r0, r3
	beq .Lgk155_100
.Lgk155_42:
.Lgk155_43:
.Lgk155_44:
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
.Lgk155_45:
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
.Lgk155_46:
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
.Lgk155_47:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk155_48:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk155_49:
	vmov.f32 s28, s8
	vmov.f32 s29, s9
	vmov.f32 s30, s10
.Lgk155_50:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
	add r12, sp, #64
	vstmia r12, {s8-s11}
.Lgk155_51:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s0, s12
	vadd.f32 s13, s1, s13
	vadd.f32 s14, s2, s14
	vadd.f32 s15, s3, s15
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_52:
	vldmia sp, {s8-s11}
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s8, s12
	vstmia sp, {s8-s11}
.Lgk155_53:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
	add r12, sp, #64
	vstmia r12, {s8-s11}
.Lgk155_54:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s0, s12
	vadd.f32 s13, s1, s13
	vadd.f32 s14, s2, s14
	vadd.f32 s15, s3, s15
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_55:
	add r12, sp, #16
	vldmia r12, {s8-s11}
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s9, s13
	add r12, sp, #16
	vstmia r12, {s8-s11}
.Lgk155_56:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
	add r12, sp, #64
	vstmia r12, {s8-s11}
.Lgk155_57:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s0, s12
	vadd.f32 s13, s1, s13
	vadd.f32 s14, s2, s14
	vadd.f32 s15, s3, s15
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk155_58:
	add r12, sp, #32
	vldmia r12, {s8-s11}
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s10, s14
	add r12, sp, #32
	vstmia r12, {s8-s11}
.Lgk155_59:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk155_60:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk155_61:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
	add r12, sp, #48
	vstmia r12, {s12-s15}
.Lgk155_62:
	vmov.f32 s8, s30
	vmov.f32 s9, s30
	vmov.f32 s10, s30
	vmov.f32 s11, s30
.Lgk155_63:
	vsub.f32 s8, s0, s8
	vsub.f32 s9, s1, s9
	vsub.f32 s10, s2, s10
	vsub.f32 s11, s3, s11
.Lgk155_64:
	vldmia sp, {s12-s15}
	vmov.f32 s13, s9
	vstmia sp, {s12-s15}
.Lgk155_65:
	vmov.f32 s8, s29
	vmov.f32 s9, s29
	vmov.f32 s10, s29
	vmov.f32 s11, s29
.Lgk155_66:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk155_67:
	vldmia sp, {s12-s15}
	vmov.f32 s14, s10
	vstmia sp, {s12-s15}
.Lgk155_68:
	vmov.f32 s8, s30
	vmov.f32 s9, s30
	vmov.f32 s10, s30
	vmov.f32 s11, s30
.Lgk155_69:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk155_70:
	add r12, sp, #16
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #16
	vstmia r12, {s12-s15}
.Lgk155_71:
	vmov.f32 s8, s28
	vmov.f32 s9, s28
	vmov.f32 s10, s28
	vmov.f32 s11, s28
.Lgk155_72:
	vsub.f32 s8, s0, s8
	vsub.f32 s9, s1, s9
	vsub.f32 s10, s2, s10
	vsub.f32 s11, s3, s11
.Lgk155_73:
	add r12, sp, #16
	vldmia r12, {s12-s15}
	vmov.f32 s14, s10
	add r12, sp, #16
	vstmia r12, {s12-s15}
.Lgk155_74:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk155_75:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk155_76:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk155_77:
	vmov.f32 s8, s5
	vmov.f32 s9, s5
	vmov.f32 s10, s5
	vmov.f32 s11, s5
.Lgk155_78:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk155_79:
	vmov.f32 s20, s8
	vmov.f32 s21, s9
	vmov.f32 s22, s10
.Lgk155_80:
	vmov.f32 s8, s6
	vmov.f32 s9, s6
	vmov.f32 s10, s6
	vmov.f32 s11, s6
.Lgk155_81:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk155_82:
	vmov.f32 s24, s8
	vmov.f32 s25, s9
	vmov.f32 s26, s10
.Lgk155_83:
	vmov.f32 s8, s29
	vmov.f32 s9, s29
	vmov.f32 s10, s29
	vmov.f32 s11, s29
.Lgk155_84:
	vsub.f32 s8, s0, s8
	vsub.f32 s9, s1, s9
	vsub.f32 s10, s2, s10
	vsub.f32 s11, s3, s11
.Lgk155_85:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vmov.f32 s12, s8
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk155_86:
	vmov.f32 s8, s28
	vmov.f32 s9, s28
	vmov.f32 s10, s28
	vmov.f32 s11, s28
.Lgk155_87:
	vadd.f32 s8, s0, s8
	vadd.f32 s9, s1, s9
	vadd.f32 s10, s2, s10
	vadd.f32 s11, s3, s11
.Lgk155_88:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vmov.f32 s13, s9
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk155_89:
	vldmia sp, {s12-s15}
	vadd.f32 s8, s16, s12
	vadd.f32 s9, s17, s13
	vadd.f32 s10, s18, s14
	vadd.f32 s11, s19, s15
.Lgk155_90:
	vmov.f32 s16, s8
	vmov.f32 s17, s9
	vmov.f32 s18, s10
.Lgk155_91:
	add r12, sp, #16
	vldmia r12, {s12-s15}
	vadd.f32 s8, s20, s12
	vadd.f32 s9, s21, s13
	vadd.f32 s10, s22, s14
	vadd.f32 s11, s23, s15
.Lgk155_92:
	vmov.f32 s20, s8
	vmov.f32 s21, s9
	vmov.f32 s22, s10
.Lgk155_93:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vadd.f32 s8, s24, s12
	vadd.f32 s9, s25, s13
	vadd.f32 s10, s26, s14
	vadd.f32 s11, s27, s15
	b .Lgkpool_3
	.ltorg
.Lgkpool_3:
.Lgk155_94:
	vmov.f32 s24, s8
	vmov.f32 s25, s9
	vmov.f32 s26, s10
.Lgk155_95:
	ldr r3, [sp, #80]
	add r12, r10, r3
	vstmia r12, {s16-s19}
.Lgk155_96:
	ldr r3, [sp, #80]
	add r12, r10, r3
	add r12, r12, #16
	vstmia r12, {s20-s23}
.Lgk155_97:
	ldr r3, [sp, #80]
	add r12, r10, r3
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk155_98:
	ldr r3, [sp, #80]
	add r12, r10, r3
	add r12, r12, #32
	vstmia r12, {s24-s27}
.Lgk155_99:
	b .Lgk155_105
.Lgk155_100:
	ldr r12, =__gk_symoff_matrix_identity_bang
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk155_101:
	ldr r3, [sp, #80]
	mov r0, r3
.Lgk155_102:
.Lgk155_103:
	add r12, r10, r2
	blx r12
.Lgk155_104:
.Lgk155_105:
	ldr r0, [sp, #80]
.Lgk155_106:
.Lgk155_107:
	add sp, sp, #128
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix_axis_sin_cos_bang, .-gkfn_matrix_axis_sin_cos_bang
	.ltorg

	.global gkfn_matrix_axis_angle_bang
	.type gkfn_matrix_axis_angle_bang, %function
gkfn_matrix_axis_angle_bang:
	push {r4, r5, r6, r7, r8, lr}
.Lgk156_0:
.Lgk156_1:
	mov r5, r0
.Lgk156_2:
	mov r6, r1
.Lgk156_3:
	mov r7, r2
.Lgk156_4:
	ldr r12, =__gk_symoff_matrix_axis_sin_cos_bang
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk156_5:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk156_6:
	mov r0, r7
.Lgk156_7:
.Lgk156_8:
	add r12, r10, r3
	blx r12
.Lgk156_9:
	mov r8, r0
.Lgk156_10:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk156_11:
	mov r0, r7
.Lgk156_12:
.Lgk156_13:
	add r12, r10, r3
	blx r12
.Lgk156_14:
	mov r3, r0
.Lgk156_15:
	mov r0, r5
.Lgk156_16:
	mov r1, r6
.Lgk156_17:
	mov r2, r8
.Lgk156_18:
.Lgk156_19:
.Lgk156_20:
	add r12, r10, r4
	blx r12
.Lgk156_21:
.Lgk156_22:
.Lgk156_23:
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
.Lgk157_0:
.Lgk157_1:
	str r0, [sp, #16]
.Lgk157_2:
.Lgk157_3:
.Lgk157_4:
.Lgk157_5:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
	vstmia sp, {s12-s15}
.Lgk157_6:
	add r12, r10, r1
	vldmia r12, {s12-s15}
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk157_7:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s12-s15}
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk157_8:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk157_9:
	add r12, r10, r1
	add r12, r12, #48
	vldmia r12, {s0-s3}
.Lgk157_10:
	add r12, r10, r2
	vldmia r12, {s16-s19}
.Lgk157_11:
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s20-s23}
.Lgk157_12:
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s24-s27}
.Lgk157_13:
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s28-s31}
.Lgk157_14:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vsub.f32 s16, s16, s12
	vsub.f32 s17, s17, s13
	vsub.f32 s18, s18, s14
	vsub.f32 s19, s19, s15
.Lgk157_15:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vsub.f32 s20, s20, s12
	vsub.f32 s21, s21, s13
	vsub.f32 s22, s22, s14
	vsub.f32 s23, s23, s15
.Lgk157_16:
	vsub.f32 s24, s24, s4
	vsub.f32 s25, s25, s5
	vsub.f32 s26, s26, s6
	vsub.f32 s27, s27, s7
.Lgk157_17:
	vsub.f32 s28, s28, s0
	vsub.f32 s29, s29, s1
	vsub.f32 s30, s30, s2
	vsub.f32 s31, s31, s3
.Lgk157_18:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
	add r12, sp, #48
	vstmia r12, {s8-s11}
.Lgk157_19:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk157_20:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk157_21:
	vmul.f32 s20, s20, s8
	vmul.f32 s21, s21, s9
	vmul.f32 s22, s22, s10
	vmul.f32 s23, s23, s11
.Lgk157_22:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk157_23:
	vmul.f32 s24, s24, s8
	vmul.f32 s25, s25, s9
	vmul.f32 s26, s26, s10
	vmul.f32 s27, s27, s11
.Lgk157_24:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk157_25:
	vmul.f32 s28, s28, s8
	vmul.f32 s29, s29, s9
	vmul.f32 s30, s30, s10
	vmul.f32 s31, s31, s11
.Lgk157_26:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s16
	vadd.f32 s13, s13, s17
	vadd.f32 s14, s14, s18
	vadd.f32 s15, s15, s19
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk157_27:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s20
	vadd.f32 s13, s13, s21
	vadd.f32 s14, s14, s22
	vadd.f32 s15, s15, s23
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk157_28:
	vadd.f32 s4, s4, s24
	vadd.f32 s5, s5, s25
	vadd.f32 s6, s6, s26
	vadd.f32 s7, s7, s27
.Lgk157_29:
	vadd.f32 s0, s0, s28
	vadd.f32 s1, s1, s29
	vadd.f32 s2, s2, s30
	vadd.f32 s3, s3, s31
.Lgk157_30:
	ldr r3, [sp, #16]
	add r12, sp, #32
	vldmia r12, {s12-s15}
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk157_31:
	ldr r3, [sp, #16]
	add r12, sp, #64
	vldmia r12, {s12-s15}
	add r12, r10, r3
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk157_32:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk157_33:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk157_34:
	ldr r0, [sp, #16]
.Lgk157_35:
.Lgk157_36:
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
.Lgk158_0:
.Lgk158_1:
	str r0, [sp, #8]
.Lgk158_2:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #16]
.Lgk158_3:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #32]
.Lgk158_4:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk158_5:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk158_6:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk158_7:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk158_8:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk158_9:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk158_10:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk158_11:
	vldr s12, [sp, #16]
	vmov.f32 s8, s12
	vstr s8, [sp, #24]
.Lgk158_12:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
	vstr s8, [sp, #48]
.Lgk158_13:
	vstr s4, [sp, #64]
.Lgk158_14:
.Lgk158_15:
.Lgk158_16:
.Lgk158_17:
.Lgk158_18:
.Lgk158_19:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #40]
.Lgk158_20:
	vldr s12, [sp, #24]
	vmov.f32 s8, s12
.Lgk158_21:
	vmul.f32 s8, s8, s16
.Lgk158_22:
.Lgk158_23:
	vldr s12, [sp, #40]
	vmul.f32 s8, s8, s12
.Lgk158_24:
.Lgk158_25:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
	vstr s4, [sp, #56]
.Lgk158_26:
	vldr s12, [sp, #56]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #56]
.Lgk158_27:
	vldr s12, [sp, #56]
	vmov.f32 s4, s12
.Lgk158_28:
	vmul.f32 s4, s4, s24
.Lgk158_29:
	vadd.f32 s8, s8, s4
.Lgk158_30:
.Lgk158_31:
	vldr s12, [sp, #64]
	vmov.f32 s4, s12
.Lgk158_32:
	vmul.f32 s4, s4, s0
.Lgk158_33:
.Lgk158_34:
	vmul.f32 s4, s4, s28
.Lgk158_35:
	vadd.f32 s8, s8, s4
.Lgk158_36:
.Lgk158_37:
	vldr s12, [sp, #24]
	vmov.f32 s4, s12
.Lgk158_38:
	vmul.f32 s4, s4, s20
.Lgk158_39:
.Lgk158_40:
	vmul.f32 s4, s4, s28
.Lgk158_41:
.Lgk158_42:
	vldr s12, [sp, #64]
	vmov.f32 s20, s12
.Lgk158_43:
	vmul.f32 s20, s20, s16
.Lgk158_44:
.Lgk158_45:
	vmul.f32 s20, s20, s24
.Lgk158_46:
	vadd.f32 s4, s4, s20
.Lgk158_47:
.Lgk158_48:
	vldr s12, [sp, #48]
	vmov.f32 s16, s12
.Lgk158_49:
	vmul.f32 s16, s16, s0
.Lgk158_50:
.Lgk158_51:
	vldr s12, [sp, #40]
	vmul.f32 s16, s16, s12
.Lgk158_52:
	vadd.f32 s4, s4, s16
.Lgk158_53:
	vsub.f32 s8, s8, s4
.Lgk158_54:
.Lgk158_55:
	vmov r0, s8
.Lgk158_56:
.Lgk158_57:
.Lgk158_58:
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
.Lgk159_0:
.Lgk159_1:
.Lgk159_2:
	add r12, r10, r0
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk159_3:
	add r12, r10, r0
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk159_4:
	add r12, r10, r0
	vldmia r12, {s8-s11}
.Lgk159_5:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk159_6:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s16, [sp, #8]
	vldr s17, [sp, #0]
	vldr s18, [sp, #4]
	vldr s19, [sp, #0]
	add sp, sp, #16
.Lgk159_7:
	vmul.f32 s12, s12, s16
	vmul.f32 s13, s13, s17
	vmul.f32 s14, s14, s18
	vmul.f32 s15, s15, s19
.Lgk159_8:
.Lgk159_9:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s0, [sp, #4]
	vldr s1, [sp, #8]
	vldr s2, [sp, #0]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk159_10:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s4, [sp, #8]
	vldr s5, [sp, #0]
	vldr s6, [sp, #4]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk159_11:
	vmul.f32 s0, s0, s4
	vmul.f32 s1, s1, s5
	vmul.f32 s2, s2, s6
	vmul.f32 s3, s3, s7
.Lgk159_12:
	vsub.f32 s0, s12, s0
	vsub.f32 s1, s13, s1
	vsub.f32 s2, s14, s2
	vsub.f32 s3, s15, s3
.Lgk159_13:
	vmov.f32 s12, s0
	vmov.f32 s13, s1
	vmov.f32 s14, s2
	vmov.f32 s15, s3
.Lgk159_14:
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk159_15:
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
.Lgk159_16:
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk159_17:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk159_18:
	vmov.f32 s12, s8
.Lgk159_19:
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk159_20:
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk159_21:
	vmov.f32 s12, s8
.Lgk159_22:
	vmov r0, s12
.Lgk159_23:
.Lgk159_24:
.Lgk159_25:
.Lgk159_26:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_matrix3_determinant, .-gkfn_matrix3_determinant
	.ltorg

	.global gkfn_matrix_3x3_inverse_bang
	.type gkfn_matrix_3x3_inverse_bang, %function
gkfn_matrix_3x3_inverse_bang:
	push {r4, r5, lr}
.Lgk160_0:
.Lgk160_1:
	mov r4, r0
.Lgk160_2:
	mov r5, r1
.Lgk160_3:
	ldr r12, =__gk_symoff_matrix_3x3_determinant
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk160_4:
	mov r0, r5
.Lgk160_5:
.Lgk160_6:
	add r12, r10, r3
	blx r12
.Lgk160_7:
.Lgk160_8:
	vmov s12, r0
.Lgk160_9:
	add r12, r10, r5
	add r12, r12, #20
	vldr s8, [r12]
.Lgk160_10:
.Lgk160_11:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk160_12:
	vmul.f32 s8, s8, s4
.Lgk160_13:
.Lgk160_14:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk160_15:
.Lgk160_16:
	add r12, r10, r5
	add r12, r12, #36
	vldr s0, [r12]
.Lgk160_17:
	vmul.f32 s4, s4, s0
.Lgk160_18:
	vsub.f32 s8, s8, s4
.Lgk160_19:
	ldr r12, =gk_static_112
	vldr s4, [r12]
.Lgk160_20:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_24
.Lgk160_21:
.Lgk160_22:
	vdiv.f32 s8, s8, s12
.Lgk160_23:
	b .Lgk160_33
.Lgk160_24:
	ldr r3, =0x7f7fffff
.Lgk160_25:
	ldr r2, =0x80000000
.Lgk160_26:
	vmov r1, s8
.Lgk160_27:
	and r1, r1, r2
.Lgk160_28:
	eor r3, r3, r1
.Lgk160_29:
	vmov r1, s12
.Lgk160_30:
	and r1, r1, r2
.Lgk160_31:
	eor r3, r3, r1
.Lgk160_32:
	vmov s8, r3
.Lgk160_33:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk160_34:
	add r12, r10, r5
	add r12, r12, #24
	vldr s8, [r12]
.Lgk160_35:
.Lgk160_36:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk160_37:
	vmul.f32 s8, s8, s4
.Lgk160_38:
.Lgk160_39:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk160_40:
.Lgk160_41:
	add r12, r10, r5
	add r12, r12, #40
	vldr s0, [r12]
.Lgk160_42:
	vmul.f32 s4, s4, s0
.Lgk160_43:
	vsub.f32 s8, s8, s4
.Lgk160_44:
	ldr r12, =gk_static_113
	vldr s4, [r12]
.Lgk160_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_49
.Lgk160_46:
.Lgk160_47:
	vdiv.f32 s8, s8, s12
.Lgk160_48:
	b .Lgk160_58
.Lgk160_49:
	ldr r3, =0x7f7fffff
.Lgk160_50:
	ldr r2, =0x80000000
.Lgk160_51:
	vmov r1, s8
.Lgk160_52:
	and r1, r1, r2
.Lgk160_53:
	eor r3, r3, r1
.Lgk160_54:
	vmov r1, s12
.Lgk160_55:
	and r1, r1, r2
.Lgk160_56:
	eor r3, r3, r1
.Lgk160_57:
	vmov s8, r3
.Lgk160_58:
	add r12, r10, r4
	add r12, r12, #16
	vstr s8, [r12]
.Lgk160_59:
	add r12, r10, r5
	add r12, r12, #16
	vldr s8, [r12]
.Lgk160_60:
.Lgk160_61:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk160_62:
	vmul.f32 s8, s8, s4
.Lgk160_63:
.Lgk160_64:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk160_65:
.Lgk160_66:
	add r12, r10, r5
	add r12, r12, #32
	vldr s0, [r12]
.Lgk160_67:
	vmul.f32 s4, s4, s0
.Lgk160_68:
	vsub.f32 s8, s8, s4
.Lgk160_69:
	ldr r12, =gk_static_114
	vldr s4, [r12]
.Lgk160_70:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_74
.Lgk160_71:
.Lgk160_72:
	vdiv.f32 s8, s8, s12
.Lgk160_73:
	b .Lgk160_83
.Lgk160_74:
	ldr r3, =0x7f7fffff
.Lgk160_75:
	ldr r2, =0x80000000
.Lgk160_76:
	vmov r1, s8
.Lgk160_77:
	and r1, r1, r2
.Lgk160_78:
	eor r3, r3, r1
.Lgk160_79:
	vmov r1, s12
.Lgk160_80:
	and r1, r1, r2
.Lgk160_81:
	eor r3, r3, r1
.Lgk160_82:
	vmov s8, r3
.Lgk160_83:
	add r12, r10, r4
	add r12, r12, #32
	vstr s8, [r12]
.Lgk160_84:
	add r12, r10, r5
	add r12, r12, #36
	vldr s8, [r12]
.Lgk160_85:
.Lgk160_86:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk160_87:
	vmul.f32 s8, s8, s4
.Lgk160_88:
.Lgk160_89:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk160_90:
.Lgk160_91:
	add r12, r10, r5
	add r12, r12, #4
	vldr s0, [r12]
.Lgk160_92:
	vmul.f32 s4, s4, s0
.Lgk160_93:
	vsub.f32 s8, s8, s4
.Lgk160_94:
	ldr r12, =gk_static_115
	vldr s4, [r12]
.Lgk160_95:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_99
.Lgk160_96:
.Lgk160_97:
	vdiv.f32 s8, s8, s12
.Lgk160_98:
	b .Lgk160_108
.Lgk160_99:
	ldr r3, =0x7f7fffff
.Lgk160_100:
	ldr r2, =0x80000000
.Lgk160_101:
	vmov r1, s8
.Lgk160_102:
	and r1, r1, r2
.Lgk160_103:
	eor r3, r3, r1
.Lgk160_104:
	vmov r1, s12
.Lgk160_105:
	and r1, r1, r2
.Lgk160_106:
	eor r3, r3, r1
.Lgk160_107:
	vmov s8, r3
.Lgk160_108:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk160_109:
	add r12, r10, r5
	add r12, r12, #40
	vldr s8, [r12]
.Lgk160_110:
.Lgk160_111:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk160_112:
	vmul.f32 s8, s8, s4
.Lgk160_113:
.Lgk160_114:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk160_115:
.Lgk160_116:
	add r12, r10, r5
	add r12, r12, #8
	vldr s0, [r12]
.Lgk160_117:
	vmul.f32 s4, s4, s0
.Lgk160_118:
	vsub.f32 s8, s8, s4
.Lgk160_119:
	ldr r12, =gk_static_116
	vldr s4, [r12]
.Lgk160_120:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_124
.Lgk160_121:
.Lgk160_122:
	vdiv.f32 s8, s8, s12
.Lgk160_123:
	b .Lgk160_133
.Lgk160_124:
	ldr r3, =0x7f7fffff
.Lgk160_125:
	ldr r2, =0x80000000
.Lgk160_126:
	vmov r1, s8
.Lgk160_127:
	and r1, r1, r2
.Lgk160_128:
	eor r3, r3, r1
.Lgk160_129:
	vmov r1, s12
.Lgk160_130:
	and r1, r1, r2
.Lgk160_131:
	eor r3, r3, r1
.Lgk160_132:
	vmov s8, r3
.Lgk160_133:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk160_134:
	add r12, r10, r5
	add r12, r12, #32
	vldr s8, [r12]
.Lgk160_135:
.Lgk160_136:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk160_137:
	vmul.f32 s8, s8, s4
.Lgk160_138:
.Lgk160_139:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk160_140:
.Lgk160_141:
	add r12, r10, r5
	vldr s0, [r12]
.Lgk160_142:
	vmul.f32 s4, s4, s0
.Lgk160_143:
	vsub.f32 s8, s8, s4
.Lgk160_144:
	ldr r12, =gk_static_117
	vldr s4, [r12]
.Lgk160_145:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_149
.Lgk160_146:
.Lgk160_147:
	vdiv.f32 s8, s8, s12
.Lgk160_148:
	b .Lgk160_158
.Lgk160_149:
	ldr r3, =0x7f7fffff
.Lgk160_150:
	ldr r2, =0x80000000
.Lgk160_151:
	vmov r1, s8
.Lgk160_152:
	and r1, r1, r2
.Lgk160_153:
	eor r3, r3, r1
.Lgk160_154:
	vmov r1, s12
.Lgk160_155:
	and r1, r1, r2
.Lgk160_156:
	eor r3, r3, r1
.Lgk160_157:
	vmov s8, r3
.Lgk160_158:
	add r12, r10, r4
	add r12, r12, #36
	vstr s8, [r12]
.Lgk160_159:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk160_160:
.Lgk160_161:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk160_162:
	vmul.f32 s8, s8, s4
.Lgk160_163:
.Lgk160_164:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk160_165:
.Lgk160_166:
	add r12, r10, r5
	add r12, r12, #20
	vldr s0, [r12]
.Lgk160_167:
	vmul.f32 s4, s4, s0
.Lgk160_168:
	vsub.f32 s8, s8, s4
.Lgk160_169:
	ldr r12, =gk_static_118
	vldr s4, [r12]
.Lgk160_170:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_174
.Lgk160_171:
.Lgk160_172:
	vdiv.f32 s8, s8, s12
.Lgk160_173:
	b .Lgk160_183
.Lgk160_174:
	ldr r3, =0x7f7fffff
.Lgk160_175:
	ldr r2, =0x80000000
.Lgk160_176:
	vmov r1, s8
.Lgk160_177:
	and r1, r1, r2
.Lgk160_178:
	eor r3, r3, r1
.Lgk160_179:
	vmov r1, s12
.Lgk160_180:
	and r1, r1, r2
.Lgk160_181:
	eor r3, r3, r1
.Lgk160_182:
	vmov s8, r3
.Lgk160_183:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk160_184:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk160_185:
.Lgk160_186:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk160_187:
	vmul.f32 s8, s8, s4
.Lgk160_188:
.Lgk160_189:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk160_190:
.Lgk160_191:
	add r12, r10, r5
	add r12, r12, #24
	vldr s0, [r12]
.Lgk160_192:
	vmul.f32 s4, s4, s0
.Lgk160_193:
	vsub.f32 s8, s8, s4
.Lgk160_194:
	ldr r12, =gk_static_119
	vldr s4, [r12]
.Lgk160_195:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_199
.Lgk160_196:
.Lgk160_197:
	vdiv.f32 s8, s8, s12
.Lgk160_198:
	b .Lgk160_208
.Lgk160_199:
	ldr r3, =0x7f7fffff
.Lgk160_200:
	ldr r2, =0x80000000
.Lgk160_201:
	vmov r1, s8
.Lgk160_202:
	and r1, r1, r2
.Lgk160_203:
	eor r3, r3, r1
.Lgk160_204:
	vmov r1, s12
.Lgk160_205:
	and r1, r1, r2
.Lgk160_206:
	eor r3, r3, r1
.Lgk160_207:
	vmov s8, r3
.Lgk160_208:
	add r12, r10, r4
	add r12, r12, #24
	vstr s8, [r12]
.Lgk160_209:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk160_210:
.Lgk160_211:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk160_212:
	vmul.f32 s8, s8, s4
.Lgk160_213:
.Lgk160_214:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk160_215:
.Lgk160_216:
	add r12, r10, r5
	add r12, r12, #16
	vldr s0, [r12]
.Lgk160_217:
	vmul.f32 s4, s4, s0
.Lgk160_218:
	vsub.f32 s8, s8, s4
.Lgk160_219:
	ldr r12, =gk_static_120
	vldr s4, [r12]
.Lgk160_220:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk160_224
.Lgk160_221:
.Lgk160_222:
	vdiv.f32 s8, s8, s12
.Lgk160_223:
	b .Lgk160_233
.Lgk160_224:
	ldr r3, =0x7f7fffff
.Lgk160_225:
	ldr r2, =0x80000000
.Lgk160_226:
	vmov r1, s8
.Lgk160_227:
	and r1, r1, r2
.Lgk160_228:
	eor r3, r3, r1
.Lgk160_229:
	vmov r1, s12
.Lgk160_230:
	and r1, r1, r2
.Lgk160_231:
	eor r3, r3, r1
.Lgk160_232:
	vmov s8, r3
.Lgk160_233:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk160_234:
.Lgk160_235:
	mov r0, r4
.Lgk160_236:
.Lgk160_237:
	pop {r4, r5, pc}
	.size gkfn_matrix_3x3_inverse_bang, .-gkfn_matrix_3x3_inverse_bang
	.ltorg

	.global gkfn_matrix_3x3_inverse_transpose_bang
	.type gkfn_matrix_3x3_inverse_transpose_bang, %function
gkfn_matrix_3x3_inverse_transpose_bang:
	push {r4, r5, lr}
.Lgk161_0:
.Lgk161_1:
	mov r4, r0
.Lgk161_2:
	mov r5, r1
.Lgk161_3:
	ldr r12, =__gk_symoff_matrix_3x3_determinant
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk161_4:
	mov r0, r5
.Lgk161_5:
.Lgk161_6:
	add r12, r10, r3
	blx r12
.Lgk161_7:
.Lgk161_8:
	vmov s12, r0
.Lgk161_9:
	add r12, r10, r5
	add r12, r12, #20
	vldr s8, [r12]
.Lgk161_10:
.Lgk161_11:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk161_12:
	vmul.f32 s8, s8, s4
.Lgk161_13:
.Lgk161_14:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk161_15:
.Lgk161_16:
	add r12, r10, r5
	add r12, r12, #36
	vldr s0, [r12]
.Lgk161_17:
	vmul.f32 s4, s4, s0
.Lgk161_18:
	vsub.f32 s8, s8, s4
.Lgk161_19:
	ldr r12, =gk_static_121
	vldr s4, [r12]
.Lgk161_20:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_24
.Lgk161_21:
.Lgk161_22:
	vdiv.f32 s8, s8, s12
.Lgk161_23:
	b .Lgk161_33
.Lgk161_24:
	ldr r3, =0x7f7fffff
.Lgk161_25:
	ldr r2, =0x80000000
.Lgk161_26:
	vmov r1, s8
.Lgk161_27:
	and r1, r1, r2
.Lgk161_28:
	eor r3, r3, r1
.Lgk161_29:
	vmov r1, s12
.Lgk161_30:
	and r1, r1, r2
.Lgk161_31:
	eor r3, r3, r1
.Lgk161_32:
	vmov s8, r3
.Lgk161_33:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk161_34:
	add r12, r10, r5
	add r12, r12, #24
	vldr s8, [r12]
.Lgk161_35:
.Lgk161_36:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk161_37:
	vmul.f32 s8, s8, s4
.Lgk161_38:
.Lgk161_39:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk161_40:
.Lgk161_41:
	add r12, r10, r5
	add r12, r12, #40
	vldr s0, [r12]
.Lgk161_42:
	vmul.f32 s4, s4, s0
.Lgk161_43:
	vsub.f32 s8, s8, s4
.Lgk161_44:
	ldr r12, =gk_static_122
	vldr s4, [r12]
.Lgk161_45:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_49
.Lgk161_46:
.Lgk161_47:
	vdiv.f32 s8, s8, s12
.Lgk161_48:
	b .Lgk161_58
.Lgk161_49:
	ldr r3, =0x7f7fffff
.Lgk161_50:
	ldr r2, =0x80000000
.Lgk161_51:
	vmov r1, s8
.Lgk161_52:
	and r1, r1, r2
.Lgk161_53:
	eor r3, r3, r1
.Lgk161_54:
	vmov r1, s12
.Lgk161_55:
	and r1, r1, r2
.Lgk161_56:
	eor r3, r3, r1
.Lgk161_57:
	vmov s8, r3
.Lgk161_58:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk161_59:
	add r12, r10, r5
	add r12, r12, #16
	vldr s8, [r12]
.Lgk161_60:
.Lgk161_61:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk161_62:
	vmul.f32 s8, s8, s4
.Lgk161_63:
.Lgk161_64:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk161_65:
.Lgk161_66:
	add r12, r10, r5
	add r12, r12, #32
	vldr s0, [r12]
.Lgk161_67:
	vmul.f32 s4, s4, s0
.Lgk161_68:
	vsub.f32 s8, s8, s4
.Lgk161_69:
	ldr r12, =gk_static_123
	vldr s4, [r12]
.Lgk161_70:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_74
.Lgk161_71:
.Lgk161_72:
	vdiv.f32 s8, s8, s12
.Lgk161_73:
	b .Lgk161_83
.Lgk161_74:
	ldr r3, =0x7f7fffff
.Lgk161_75:
	ldr r2, =0x80000000
.Lgk161_76:
	vmov r1, s8
.Lgk161_77:
	and r1, r1, r2
.Lgk161_78:
	eor r3, r3, r1
.Lgk161_79:
	vmov r1, s12
.Lgk161_80:
	and r1, r1, r2
.Lgk161_81:
	eor r3, r3, r1
.Lgk161_82:
	vmov s8, r3
.Lgk161_83:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk161_84:
	add r12, r10, r5
	add r12, r12, #36
	vldr s8, [r12]
.Lgk161_85:
.Lgk161_86:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk161_87:
	vmul.f32 s8, s8, s4
.Lgk161_88:
.Lgk161_89:
	add r12, r10, r5
	add r12, r12, #40
	vldr s4, [r12]
.Lgk161_90:
.Lgk161_91:
	add r12, r10, r5
	add r12, r12, #4
	vldr s0, [r12]
.Lgk161_92:
	vmul.f32 s4, s4, s0
.Lgk161_93:
	vsub.f32 s8, s8, s4
.Lgk161_94:
	ldr r12, =gk_static_124
	vldr s4, [r12]
.Lgk161_95:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_99
.Lgk161_96:
.Lgk161_97:
	vdiv.f32 s8, s8, s12
.Lgk161_98:
	b .Lgk161_108
.Lgk161_99:
	ldr r3, =0x7f7fffff
.Lgk161_100:
	ldr r2, =0x80000000
.Lgk161_101:
	vmov r1, s8
.Lgk161_102:
	and r1, r1, r2
.Lgk161_103:
	eor r3, r3, r1
.Lgk161_104:
	vmov r1, s12
.Lgk161_105:
	and r1, r1, r2
.Lgk161_106:
	eor r3, r3, r1
.Lgk161_107:
	vmov s8, r3
.Lgk161_108:
	add r12, r10, r4
	add r12, r12, #16
	vstr s8, [r12]
.Lgk161_109:
	add r12, r10, r5
	add r12, r12, #40
	vldr s8, [r12]
.Lgk161_110:
.Lgk161_111:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk161_112:
	vmul.f32 s8, s8, s4
.Lgk161_113:
.Lgk161_114:
	add r12, r10, r5
	add r12, r12, #32
	vldr s4, [r12]
.Lgk161_115:
.Lgk161_116:
	add r12, r10, r5
	add r12, r12, #8
	vldr s0, [r12]
.Lgk161_117:
	vmul.f32 s4, s4, s0
.Lgk161_118:
	vsub.f32 s8, s8, s4
.Lgk161_119:
	ldr r12, =gk_static_125
	vldr s4, [r12]
.Lgk161_120:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_124
.Lgk161_121:
.Lgk161_122:
	vdiv.f32 s8, s8, s12
.Lgk161_123:
	b .Lgk161_133
.Lgk161_124:
	ldr r3, =0x7f7fffff
.Lgk161_125:
	ldr r2, =0x80000000
.Lgk161_126:
	vmov r1, s8
.Lgk161_127:
	and r1, r1, r2
.Lgk161_128:
	eor r3, r3, r1
.Lgk161_129:
	vmov r1, s12
.Lgk161_130:
	and r1, r1, r2
.Lgk161_131:
	eor r3, r3, r1
.Lgk161_132:
	vmov s8, r3
.Lgk161_133:
	add r12, r10, r4
	add r12, r12, #20
	vstr s8, [r12]
.Lgk161_134:
	add r12, r10, r5
	add r12, r12, #32
	vldr s8, [r12]
.Lgk161_135:
.Lgk161_136:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk161_137:
	vmul.f32 s8, s8, s4
.Lgk161_138:
.Lgk161_139:
	add r12, r10, r5
	add r12, r12, #36
	vldr s4, [r12]
.Lgk161_140:
.Lgk161_141:
	add r12, r10, r5
	vldr s0, [r12]
.Lgk161_142:
	vmul.f32 s4, s4, s0
.Lgk161_143:
	vsub.f32 s8, s8, s4
.Lgk161_144:
	ldr r12, =gk_static_126
	vldr s4, [r12]
.Lgk161_145:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_149
.Lgk161_146:
.Lgk161_147:
	vdiv.f32 s8, s8, s12
.Lgk161_148:
	b .Lgk161_158
.Lgk161_149:
	ldr r3, =0x7f7fffff
.Lgk161_150:
	ldr r2, =0x80000000
.Lgk161_151:
	vmov r1, s8
.Lgk161_152:
	and r1, r1, r2
.Lgk161_153:
	eor r3, r3, r1
.Lgk161_154:
	vmov r1, s12
.Lgk161_155:
	and r1, r1, r2
.Lgk161_156:
	eor r3, r3, r1
.Lgk161_157:
	vmov s8, r3
.Lgk161_158:
	add r12, r10, r4
	add r12, r12, #24
	vstr s8, [r12]
.Lgk161_159:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk161_160:
.Lgk161_161:
	add r12, r10, r5
	add r12, r12, #24
	vldr s4, [r12]
.Lgk161_162:
	vmul.f32 s8, s8, s4
.Lgk161_163:
.Lgk161_164:
	add r12, r10, r5
	add r12, r12, #8
	vldr s4, [r12]
.Lgk161_165:
.Lgk161_166:
	add r12, r10, r5
	add r12, r12, #20
	vldr s0, [r12]
.Lgk161_167:
	vmul.f32 s4, s4, s0
.Lgk161_168:
	vsub.f32 s8, s8, s4
.Lgk161_169:
	ldr r12, =gk_static_127
	vldr s4, [r12]
.Lgk161_170:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_174
.Lgk161_171:
.Lgk161_172:
	vdiv.f32 s8, s8, s12
.Lgk161_173:
	b .Lgk161_183
.Lgk161_174:
	ldr r3, =0x7f7fffff
.Lgk161_175:
	ldr r2, =0x80000000
.Lgk161_176:
	vmov r1, s8
.Lgk161_177:
	and r1, r1, r2
.Lgk161_178:
	eor r3, r3, r1
.Lgk161_179:
	vmov r1, s12
.Lgk161_180:
	and r1, r1, r2
.Lgk161_181:
	eor r3, r3, r1
.Lgk161_182:
	vmov s8, r3
.Lgk161_183:
	add r12, r10, r4
	add r12, r12, #32
	vstr s8, [r12]
.Lgk161_184:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk161_185:
.Lgk161_186:
	add r12, r10, r5
	add r12, r12, #16
	vldr s4, [r12]
.Lgk161_187:
	vmul.f32 s8, s8, s4
.Lgk161_188:
.Lgk161_189:
	add r12, r10, r5
	vldr s4, [r12]
.Lgk161_190:
.Lgk161_191:
	add r12, r10, r5
	add r12, r12, #24
	vldr s0, [r12]
.Lgk161_192:
	vmul.f32 s4, s4, s0
.Lgk161_193:
	vsub.f32 s8, s8, s4
.Lgk161_194:
	ldr r12, =gk_static_128
	vldr s4, [r12]
.Lgk161_195:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_199
.Lgk161_196:
.Lgk161_197:
	vdiv.f32 s8, s8, s12
.Lgk161_198:
	b .Lgk161_208
.Lgk161_199:
	ldr r3, =0x7f7fffff
.Lgk161_200:
	ldr r2, =0x80000000
.Lgk161_201:
	vmov r1, s8
.Lgk161_202:
	and r1, r1, r2
.Lgk161_203:
	eor r3, r3, r1
.Lgk161_204:
	vmov r1, s12
.Lgk161_205:
	and r1, r1, r2
.Lgk161_206:
	eor r3, r3, r1
.Lgk161_207:
	vmov s8, r3
.Lgk161_208:
	add r12, r10, r4
	add r12, r12, #36
	vstr s8, [r12]
.Lgk161_209:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk161_210:
.Lgk161_211:
	add r12, r10, r5
	add r12, r12, #20
	vldr s4, [r12]
.Lgk161_212:
	vmul.f32 s8, s8, s4
.Lgk161_213:
.Lgk161_214:
	add r12, r10, r5
	add r12, r12, #4
	vldr s4, [r12]
.Lgk161_215:
.Lgk161_216:
	add r12, r10, r5
	add r12, r12, #16
	vldr s0, [r12]
.Lgk161_217:
	vmul.f32 s4, s4, s0
.Lgk161_218:
	vsub.f32 s8, s8, s4
.Lgk161_219:
	ldr r12, =gk_static_129
	vldr s4, [r12]
.Lgk161_220:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk161_224
.Lgk161_221:
.Lgk161_222:
	vdiv.f32 s8, s8, s12
.Lgk161_223:
	b .Lgk161_233
.Lgk161_224:
	ldr r3, =0x7f7fffff
.Lgk161_225:
	ldr r2, =0x80000000
.Lgk161_226:
	vmov r1, s8
.Lgk161_227:
	and r1, r1, r2
.Lgk161_228:
	eor r3, r3, r1
.Lgk161_229:
	vmov r1, s12
.Lgk161_230:
	and r1, r1, r2
.Lgk161_231:
	eor r3, r3, r1
.Lgk161_232:
	vmov s8, r3
.Lgk161_233:
	add r12, r10, r4
	add r12, r12, #40
	vstr s8, [r12]
.Lgk161_234:
.Lgk161_235:
	mov r0, r4
.Lgk161_236:
.Lgk161_237:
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
.Lgk162_0:
.Lgk162_1:
.Lgk162_2:
.Lgk162_3:
	ldr r12, =0xc550
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk162_4:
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
.Lgk162_5:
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
.Lgk162_6:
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
.Lgk162_7:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk162_8:
	add r12, r10, r1
	add r12, r12, #16
	vldmia r12, {s16-s19}
.Lgk162_9:
	add r12, r10, r1
	add r12, r12, #32
	vldmia r12, {s20-s23}
.Lgk162_10:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk162_11:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk162_12:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk162_13:
.Lgk162_14:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #4]
	vldr s25, [sp, #8]
	vldr s26, [sp, #0]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk162_15:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s28, [sp, #8]
	vldr s29, [sp, #0]
	vldr s30, [sp, #4]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk162_16:
	vmul.f32 s24, s24, s28
	vmul.f32 s25, s25, s29
	vmul.f32 s26, s26, s30
	vmul.f32 s27, s27, s31
.Lgk162_17:
	vsub.f32 s24, s12, s24
	vsub.f32 s25, s13, s25
	vsub.f32 s26, s14, s26
	vsub.f32 s27, s15, s27
.Lgk162_18:
.Lgk162_19:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk162_20:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s28, [sp, #8]
	vldr s29, [sp, #0]
	vldr s30, [sp, #4]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk162_21:
	vmul.f32 s12, s12, s28
	vmul.f32 s13, s13, s29
	vmul.f32 s14, s14, s30
	vmul.f32 s15, s15, s31
.Lgk162_22:
.Lgk162_23:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s28, [sp, #4]
	vldr s29, [sp, #8]
	vldr s30, [sp, #0]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk162_24:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s20, [sp, #8]
	vldr s21, [sp, #0]
	vldr s22, [sp, #4]
	vldr s23, [sp, #0]
	add sp, sp, #16
.Lgk162_25:
	vmul.f32 s28, s28, s20
	vmul.f32 s29, s29, s21
	vmul.f32 s30, s30, s22
	vmul.f32 s31, s31, s23
.Lgk162_26:
	vsub.f32 s28, s12, s28
	vsub.f32 s29, s13, s29
	vsub.f32 s30, s14, s30
	vsub.f32 s31, s15, s31
.Lgk162_27:
	vmov.f32 s20, s28
	vmov.f32 s21, s29
	vmov.f32 s22, s30
	vmov.f32 s23, s31
.Lgk162_28:
	vmul.f32 s12, s0, s24
	vmul.f32 s13, s1, s25
	vmul.f32 s14, s2, s26
	vmul.f32 s15, s3, s27
.Lgk162_29:
	vmov.f32 s4, s12
	vmov.f32 s5, s13
	vmov.f32 s6, s14
.Lgk162_30:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk162_31:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s28, [sp, #8]
	vldr s29, [sp, #0]
	vldr s30, [sp, #4]
	vldr s31, [sp, #0]
	add sp, sp, #16
.Lgk162_32:
	vmul.f32 s12, s12, s28
	vmul.f32 s13, s13, s29
	vmul.f32 s14, s14, s30
	vmul.f32 s15, s15, s31
.Lgk162_33:
.Lgk162_34:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s16, [sp, #4]
	vldr s17, [sp, #8]
	vldr s18, [sp, #0]
	vldr s19, [sp, #0]
	add sp, sp, #16
.Lgk162_35:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s0, [sp, #8]
	vldr s1, [sp, #0]
	vldr s2, [sp, #4]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk162_36:
	vmul.f32 s16, s16, s0
	vmul.f32 s17, s17, s1
	vmul.f32 s18, s18, s2
	vmul.f32 s19, s19, s3
.Lgk162_37:
	vsub.f32 s16, s12, s16
	vsub.f32 s17, s13, s17
	vsub.f32 s18, s14, s18
	vsub.f32 s19, s15, s19
.Lgk162_38:
	vmov.f32 s0, s16
	vmov.f32 s1, s17
	vmov.f32 s2, s18
	vmov.f32 s3, s19
.Lgk162_39:
	nop
.Lgk162_40:
	vmov.f32 s12, s5
	vmov.f32 s13, s5
	vmov.f32 s14, s5
	vmov.f32 s15, s5
.Lgk162_41:
	vadd.f32 s12, s4, s12
	vadd.f32 s13, s5, s13
	vadd.f32 s14, s6, s14
	vadd.f32 s15, s7, s15
.Lgk162_42:
	vmov.f32 s4, s12
.Lgk162_43:
	nop
.Lgk162_44:
	nop
.Lgk162_45:
	nop
.Lgk162_46:
	vmov.f32 s12, s6
	vmov.f32 s13, s6
	vmov.f32 s14, s6
	vmov.f32 s15, s6
.Lgk162_47:
	vadd.f32 s12, s4, s12
	vadd.f32 s13, s5, s13
	vadd.f32 s14, s6, s14
	vadd.f32 s15, s7, s15
.Lgk162_48:
	vmov.f32 s4, s12
.Lgk162_49:
	nop
.Lgk162_50:
	nop
.Lgk162_51:
	nop
.Lgk162_52:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk162_53:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk162_54:
	vdiv.f32 s12, s12, s8
	vdiv.f32 s13, s13, s9
	vdiv.f32 s14, s14, s10
	vdiv.f32 s15, s15, s11
.Lgk162_55:
.Lgk162_56:
	vmul.f32 s24, s24, s12
	vmul.f32 s25, s25, s13
	vmul.f32 s26, s26, s14
	vmul.f32 s27, s27, s15
.Lgk162_57:
	vmul.f32 s20, s20, s12
	vmul.f32 s21, s21, s13
	vmul.f32 s22, s22, s14
	vmul.f32 s23, s23, s15
.Lgk162_58:
	vmul.f32 s0, s0, s12
	vmul.f32 s1, s1, s13
	vmul.f32 s2, s2, s14
	vmul.f32 s3, s3, s15
.Lgk162_59:
	nop
.Lgk162_60:
	nop
.Lgk162_61:
	add r12, r10, r0
	vstmia r12, {s24-s27}
.Lgk162_62:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s20-s23}
.Lgk162_63:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s0-s3}
.Lgk162_64:
.Lgk162_65:
.Lgk162_66:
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
.Lgk163_0:
.Lgk163_1:
	str r0, [sp, #8]
.Lgk163_2:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #16]
.Lgk163_3:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #88]
.Lgk163_4:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk163_5:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #12
	vldr s0, [r12]
.Lgk163_6:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #16
	vldr s16, [r12]
.Lgk163_7:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vldr s20, [r12]
.Lgk163_8:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #24
	vldr s24, [r12]
.Lgk163_9:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #28
	vldr s28, [r12]
.Lgk163_10:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #32
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk163_11:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vldr s12, [r12]
	vstr s12, [sp, #24]
.Lgk163_12:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
	vstr s12, [sp, #32]
.Lgk163_13:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #40]
.Lgk163_14:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #48
	vldr s12, [r12]
	vstr s12, [sp, #48]
.Lgk163_15:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #52
	vldr s12, [r12]
	vstr s12, [sp, #56]
.Lgk163_16:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #64]
.Lgk163_17:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #72]
.Lgk163_18:
	vldr s12, [sp, #16]
	vmov.f32 s8, s12
	vstr s8, [sp, #80]
.Lgk163_19:
	vldr s12, [sp, #88]
	vmov.f32 s8, s12
	vstr s8, [sp, #104]
.Lgk163_20:
	vstr s4, [sp, #120]
.Lgk163_21:
	vstr s0, [sp, #136]
.Lgk163_22:
	vstr s16, [sp, #152]
.Lgk163_23:
	vstr s20, [sp, #168]
.Lgk163_24:
	vstr s24, [sp, #184]
.Lgk163_25:
	vstr s28, [sp, #200]
.Lgk163_26:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #96]
.Lgk163_27:
	vldr s12, [sp, #24]
	vmov.f32 s8, s12
.Lgk163_28:
	vldr s12, [sp, #32]
	vmov.f32 s4, s12
	vstr s4, [sp, #112]
.Lgk163_29:
	vldr s12, [sp, #40]
	vmov.f32 s4, s12
.Lgk163_30:
	vldr s12, [sp, #48]
	vmov.f32 s0, s12
	vstr s0, [sp, #128]
.Lgk163_31:
	vldr s12, [sp, #56]
	vmov.f32 s0, s12
.Lgk163_32:
	vldr s12, [sp, #64]
	vmov.f32 s16, s12
	vstr s16, [sp, #144]
.Lgk163_33:
	vldr s12, [sp, #72]
	vmov.f32 s16, s12
.Lgk163_34:
	vldr s12, [sp, #80]
	vmov.f32 s20, s12
	vstr s20, [sp, #160]
.Lgk163_35:
	vldr s12, [sp, #168]
	vldr s20, [sp, #160]
	vmul.f32 s20, s20, s12
	vstr s20, [sp, #160]
.Lgk163_36:
	vldr s12, [sp, #112]
	vldr s20, [sp, #160]
	vmul.f32 s20, s20, s12
	vstr s20, [sp, #160]
.Lgk163_37:
	vldr s12, [sp, #160]
	vmul.f32 s12, s12, s16
	vstr s12, [sp, #160]
.Lgk163_38:
	vldr s12, [sp, #160]
	vmov.f32 s20, s12
.Lgk163_39:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
	vstr s24, [sp, #176]
.Lgk163_40:
	vldr s12, [sp, #184]
	vldr s24, [sp, #176]
	vmul.f32 s24, s24, s12
	vstr s24, [sp, #176]
.Lgk163_41:
	vldr s12, [sp, #176]
	vmul.f32 s12, s12, s4
	vstr s12, [sp, #176]
.Lgk163_42:
	vldr s12, [sp, #176]
	vmul.f32 s12, s12, s0
	vstr s12, [sp, #176]
.Lgk163_43:
	vldr s12, [sp, #176]
	vadd.f32 s20, s20, s12
.Lgk163_44:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
.Lgk163_45:
	vldr s12, [sp, #200]
	vmul.f32 s24, s24, s12
.Lgk163_46:
	vmul.f32 s24, s24, s8
.Lgk163_47:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk163_48:
	vadd.f32 s20, s20, s24
.Lgk163_49:
	vldr s12, [sp, #104]
	vmov.f32 s24, s12
.Lgk163_50:
	vldr s12, [sp, #152]
	vmul.f32 s24, s24, s12
.Lgk163_51:
	vmul.f32 s24, s24, s4
.Lgk163_52:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk163_53:
	vadd.f32 s20, s20, s24
.Lgk163_54:
	vldr s12, [sp, #104]
	vmov.f32 s24, s12
.Lgk163_55:
	vldr s12, [sp, #184]
	vmul.f32 s24, s24, s12
.Lgk163_56:
	vldr s12, [sp, #96]
	vmul.f32 s24, s24, s12
.Lgk163_57:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk163_58:
	vadd.f32 s20, s20, s24
.Lgk163_59:
	vldr s12, [sp, #104]
	vmov.f32 s24, s12
.Lgk163_60:
	vldr s12, [sp, #200]
	vmul.f32 s24, s24, s12
.Lgk163_61:
	vldr s12, [sp, #112]
	vmul.f32 s24, s24, s12
.Lgk163_62:
	vldr s12, [sp, #128]
	vmul.f32 s24, s24, s12
.Lgk163_63:
	vadd.f32 s20, s20, s24
.Lgk163_64:
	vldr s12, [sp, #120]
	vmov.f32 s24, s12
.Lgk163_65:
	vldr s12, [sp, #152]
	vmul.f32 s24, s24, s12
.Lgk163_66:
	vmul.f32 s24, s24, s8
.Lgk163_67:
	vmul.f32 s24, s24, s16
.Lgk163_68:
	vadd.f32 s20, s20, s24
.Lgk163_69:
	vldr s12, [sp, #120]
	vmov.f32 s24, s12
.Lgk163_70:
	vldr s12, [sp, #168]
	vmul.f32 s24, s24, s12
.Lgk163_71:
	vmul.f32 s24, s24, s4
.Lgk163_72:
	vldr s12, [sp, #128]
	vmul.f32 s24, s24, s12
.Lgk163_73:
	vadd.f32 s20, s20, s24
.Lgk163_74:
	vldr s12, [sp, #120]
	vmov.f32 s24, s12
.Lgk163_75:
	vldr s12, [sp, #200]
	vmul.f32 s24, s24, s12
.Lgk163_76:
	vldr s12, [sp, #96]
	vmul.f32 s24, s24, s12
.Lgk163_77:
	vmul.f32 s24, s24, s0
.Lgk163_78:
	vadd.f32 s20, s20, s24
.Lgk163_79:
	vldr s12, [sp, #136]
	vmov.f32 s24, s12
.Lgk163_80:
	vldr s12, [sp, #152]
	vmul.f32 s24, s24, s12
.Lgk163_81:
	vmul.f32 s24, s24, s8
.Lgk163_82:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk163_83:
	vadd.f32 s20, s20, s24
.Lgk163_84:
	vldr s12, [sp, #136]
	vmov.f32 s24, s12
.Lgk163_85:
	vldr s12, [sp, #168]
	vmul.f32 s24, s24, s12
.Lgk163_86:
	vldr s12, [sp, #112]
	vmul.f32 s24, s24, s12
.Lgk163_87:
	vldr s12, [sp, #128]
	vmul.f32 s24, s24, s12
.Lgk163_88:
	vadd.f32 s20, s20, s24
.Lgk163_89:
	vldr s12, [sp, #136]
	vmov.f32 s24, s12
.Lgk163_90:
	vldr s12, [sp, #184]
	vmul.f32 s24, s24, s12
.Lgk163_91:
	vldr s12, [sp, #96]
	vmul.f32 s24, s24, s12
.Lgk163_92:
	vmul.f32 s24, s24, s0
.Lgk163_93:
	vadd.f32 s20, s20, s24
.Lgk163_94:
.Lgk163_95:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
.Lgk163_96:
	vldr s12, [sp, #168]
	vmul.f32 s24, s24, s12
.Lgk163_97:
	vmul.f32 s24, s24, s4
.Lgk163_98:
	vldr s12, [sp, #144]
	vmul.f32 s24, s24, s12
.Lgk163_99:
.Lgk163_100:
	vldr s12, [sp, #80]
	vmov.f32 s28, s12
	vstr s28, [sp, #192]
.Lgk163_101:
	vldr s12, [sp, #184]
	vldr s28, [sp, #192]
	vmul.f32 s28, s28, s12
	vstr s28, [sp, #192]
.Lgk163_102:
	vldr s12, [sp, #192]
	vmul.f32 s12, s12, s8
	vstr s12, [sp, #192]
.Lgk163_103:
	vldr s12, [sp, #192]
	vmul.f32 s12, s12, s16
	vstr s12, [sp, #192]
.Lgk163_104:
	vldr s12, [sp, #192]
	vadd.f32 s24, s24, s12
.Lgk163_105:
	vldr s12, [sp, #80]
	vmov.f32 s28, s12
.Lgk163_106:
	vldr s12, [sp, #200]
	vmul.f32 s28, s28, s12
.Lgk163_107:
	vldr s12, [sp, #112]
	vmul.f32 s28, s28, s12
.Lgk163_108:
	vmul.f32 s28, s28, s0
.Lgk163_109:
	vadd.f32 s24, s24, s28
.Lgk163_110:
	vldr s12, [sp, #104]
	vmov.f32 s28, s12
.Lgk163_111:
	vldr s12, [sp, #152]
	vmul.f32 s28, s28, s12
.Lgk163_112:
	vldr s12, [sp, #112]
	vmul.f32 s28, s28, s12
.Lgk163_113:
	vmul.f32 s28, s28, s16
.Lgk163_114:
	vadd.f32 s24, s24, s28
.Lgk163_115:
	vldr s12, [sp, #104]
	vmov.f32 s28, s12
.Lgk163_116:
	vldr s12, [sp, #184]
	vmul.f32 s28, s28, s12
.Lgk163_117:
	vmul.f32 s28, s28, s4
.Lgk163_118:
	vldr s12, [sp, #128]
	vmul.f32 s28, s28, s12
.Lgk163_119:
	vadd.f32 s24, s24, s28
.Lgk163_120:
	vldr s12, [sp, #104]
	vmov.f32 s28, s12
.Lgk163_121:
	vldr s12, [sp, #200]
	vmul.f32 s28, s28, s12
.Lgk163_122:
	vldr s12, [sp, #96]
	vmul.f32 s28, s28, s12
.Lgk163_123:
	vldr s12, [sp, #144]
	vmul.f32 s28, s28, s12
.Lgk163_124:
	vadd.f32 s24, s24, s28
.Lgk163_125:
	vldr s12, [sp, #120]
	vmov.f32 s28, s12
.Lgk163_126:
	vldr s12, [sp, #152]
	vmul.f32 s28, s28, s12
.Lgk163_127:
	vmul.f32 s28, s28, s4
.Lgk163_128:
	vmul.f32 s28, s28, s0
.Lgk163_129:
	vadd.f32 s24, s24, s28
.Lgk163_130:
	vldr s12, [sp, #120]
	vmov.f32 s4, s12
.Lgk163_131:
	vldr s12, [sp, #168]
	vmul.f32 s4, s4, s12
.Lgk163_132:
	vldr s12, [sp, #96]
	vmul.f32 s4, s4, s12
.Lgk163_133:
	vmul.f32 s4, s4, s16
.Lgk163_134:
	vadd.f32 s24, s24, s4
.Lgk163_135:
	vldr s12, [sp, #120]
	vmov.f32 s4, s12
.Lgk163_136:
	vldr s12, [sp, #200]
	vmul.f32 s4, s4, s12
.Lgk163_137:
	vmul.f32 s4, s4, s8
.Lgk163_138:
	vldr s12, [sp, #128]
	vmul.f32 s4, s4, s12
.Lgk163_139:
	vadd.f32 s24, s24, s4
.Lgk163_140:
	vldr s12, [sp, #136]
	vmov.f32 s4, s12
.Lgk163_141:
	vldr s12, [sp, #152]
	vmul.f32 s4, s4, s12
.Lgk163_142:
	vldr s12, [sp, #112]
	vmul.f32 s4, s4, s12
.Lgk163_143:
	vmul.f32 s4, s4, s0
.Lgk163_144:
	vadd.f32 s24, s24, s4
.Lgk163_145:
	vldr s12, [sp, #136]
	vmov.f32 s4, s12
.Lgk163_146:
	vldr s12, [sp, #168]
	vmul.f32 s4, s4, s12
.Lgk163_147:
	vldr s12, [sp, #96]
	vmul.f32 s4, s4, s12
.Lgk163_148:
	vldr s12, [sp, #144]
	vmul.f32 s4, s4, s12
.Lgk163_149:
	vadd.f32 s24, s24, s4
.Lgk163_150:
	vldr s12, [sp, #136]
	vmov.f32 s4, s12
.Lgk163_151:
	vldr s12, [sp, #184]
	vmul.f32 s4, s4, s12
.Lgk163_152:
	vmul.f32 s4, s4, s8
.Lgk163_153:
	vldr s12, [sp, #128]
	vmul.f32 s4, s4, s12
.Lgk163_154:
	vadd.f32 s24, s24, s4
.Lgk163_155:
	vsub.f32 s20, s20, s24
.Lgk163_156:
.Lgk163_157:
	vmov r0, s20
.Lgk163_158:
.Lgk163_159:
.Lgk163_160:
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
.Lgk164_0:
.Lgk164_1:
	str r0, [sp, #8]
.Lgk164_2:
	str r1, [sp, #16]
.Lgk164_3:
	ldr r12, =__gk_symoff_matrix_4x4_determinant
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk164_4:
	ldr r2, [sp, #16]
	mov r0, r2
.Lgk164_5:
.Lgk164_6:
	add r12, r10, r3
	blx r12
.Lgk164_7:
.Lgk164_8:
	vmov s12, r0
	vstr s12, [sp, #24]
.Lgk164_9:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s8, [r12]
.Lgk164_10:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s4, [r12]
.Lgk164_11:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s0, [r12]
.Lgk164_12:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk164_13:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s20, [r12]
.Lgk164_14:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s24, [r12]
.Lgk164_15:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_16:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #0]
.Lgk164_17:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #32]
.Lgk164_18:
	vstr s8, [sp, #48]
.Lgk164_19:
	vstr s4, [sp, #64]
.Lgk164_20:
	vstr s0, [sp, #80]
.Lgk164_21:
.Lgk164_22:
.Lgk164_23:
.Lgk164_24:
.Lgk164_25:
	vldr s12, [sp, #0]
	vmov.f32 s8, s12
	vstr s8, [sp, #40]
.Lgk164_26:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
.Lgk164_27:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
	vstr s4, [sp, #56]
.Lgk164_28:
	vldr s12, [sp, #56]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #56]
.Lgk164_29:
	vldr s12, [sp, #56]
	vmul.f32 s12, s12, s8
	vstr s12, [sp, #56]
.Lgk164_30:
	vldr s12, [sp, #56]
	vmov.f32 s4, s12
.Lgk164_31:
	vldr s12, [sp, #64]
	vmov.f32 s0, s12
	vstr s0, [sp, #72]
.Lgk164_32:
	vldr s12, [sp, #72]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #72]
.Lgk164_33:
	vldr s12, [sp, #72]
	vmul.f32 s12, s12, s28
	vstr s12, [sp, #72]
.Lgk164_34:
	vldr s12, [sp, #72]
	vadd.f32 s4, s4, s12
.Lgk164_35:
	vldr s12, [sp, #80]
	vmov.f32 s0, s12
.Lgk164_36:
	vmul.f32 s0, s0, s16
.Lgk164_37:
	vldr s12, [sp, #40]
	vmul.f32 s0, s0, s12
.Lgk164_38:
	vadd.f32 s4, s4, s0
.Lgk164_39:
.Lgk164_40:
	vldr s12, [sp, #48]
	vmov.f32 s0, s12
.Lgk164_41:
	vmul.f32 s0, s0, s24
.Lgk164_42:
	vldr s12, [sp, #40]
	vmul.f32 s0, s0, s12
.Lgk164_43:
.Lgk164_44:
	vldr s12, [sp, #80]
	vmov.f32 s24, s12
.Lgk164_45:
	vmul.f32 s24, s24, s20
.Lgk164_46:
	vmul.f32 s24, s24, s28
.Lgk164_47:
	vadd.f32 s0, s0, s24
.Lgk164_48:
	vldr s12, [sp, #64]
	vmov.f32 s20, s12
.Lgk164_49:
	vmul.f32 s20, s20, s16
.Lgk164_50:
	vmul.f32 s20, s20, s8
.Lgk164_51:
	vadd.f32 s0, s0, s20
.Lgk164_52:
	vsub.f32 s4, s4, s0
.Lgk164_53:
	ldr r12, =gk_static_130
	vldr s8, [r12]
.Lgk164_54:
	vldr s12, [sp, #24]
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_58
.Lgk164_55:
.Lgk164_56:
	vldr s12, [sp, #24]
	vdiv.f32 s4, s4, s12
.Lgk164_57:
	b .Lgk164_67
.Lgk164_58:
	ldr r3, =0x7f7fffff
.Lgk164_59:
	ldr r2, =0x80000000
.Lgk164_60:
	vmov r1, s4
.Lgk164_61:
	and r1, r1, r2
.Lgk164_62:
	eor r3, r3, r1
.Lgk164_63:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_64:
	and r1, r1, r2
.Lgk164_65:
	eor r3, r3, r1
.Lgk164_66:
	vmov s4, r3
.Lgk164_67:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s4, [r12]
.Lgk164_68:
.Lgk164_69:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
	vstr s12, [sp, #96]
.Lgk164_70:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s12, [r12]
	vstr s12, [sp, #112]
.Lgk164_71:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s4, [r12]
.Lgk164_72:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk164_73:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk164_74:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk164_75:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_76:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk164_77:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #88]
.Lgk164_78:
	vldr s12, [sp, #96]
	vmov.f32 s8, s12
	vstr s8, [sp, #104]
.Lgk164_79:
	vldr s12, [sp, #112]
	vmov.f32 s8, s12
	vstr s8, [sp, #128]
.Lgk164_80:
	vstr s4, [sp, #144]
.Lgk164_81:
.Lgk164_82:
.Lgk164_83:
.Lgk164_84:
.Lgk164_85:
.Lgk164_86:
	vldr s12, [sp, #88]
	vmov.f32 s8, s12
	vstr s8, [sp, #120]
.Lgk164_87:
	vldr s12, [sp, #104]
	vmov.f32 s8, s12
.Lgk164_88:
	vmul.f32 s8, s8, s16
.Lgk164_89:
	vldr s12, [sp, #120]
	vmul.f32 s8, s8, s12
.Lgk164_90:
.Lgk164_91:
	vldr s12, [sp, #128]
	vmov.f32 s4, s12
	vstr s4, [sp, #136]
.Lgk164_92:
	vldr s12, [sp, #136]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #136]
.Lgk164_93:
	vldr s12, [sp, #136]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #136]
.Lgk164_94:
	vldr s12, [sp, #136]
	vadd.f32 s8, s8, s12
.Lgk164_95:
	vldr s12, [sp, #144]
	vmov.f32 s4, s12
.Lgk164_96:
	vmul.f32 s4, s4, s0
.Lgk164_97:
	vmul.f32 s4, s4, s28
.Lgk164_98:
	vadd.f32 s8, s8, s4
.Lgk164_99:
.Lgk164_100:
	vldr s12, [sp, #104]
	vmov.f32 s4, s12
.Lgk164_101:
	vmul.f32 s4, s4, s20
.Lgk164_102:
	vmul.f32 s4, s4, s28
.Lgk164_103:
.Lgk164_104:
	vldr s12, [sp, #144]
	vmov.f32 s20, s12
.Lgk164_105:
	vmul.f32 s20, s20, s16
.Lgk164_106:
	vmul.f32 s20, s20, s24
.Lgk164_107:
	vadd.f32 s4, s4, s20
.Lgk164_108:
	vldr s12, [sp, #128]
	vmov.f32 s16, s12
.Lgk164_109:
	vmul.f32 s16, s16, s0
.Lgk164_110:
	vldr s12, [sp, #120]
	vmul.f32 s16, s16, s12
.Lgk164_111:
	vadd.f32 s4, s4, s16
.Lgk164_112:
	vsub.f32 s8, s8, s4
.Lgk164_113:
	ldr r12, =gk_static_131
	vldr s4, [r12]
.Lgk164_114:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_118
.Lgk164_115:
.Lgk164_116:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_117:
	b .Lgk164_127
.Lgk164_118:
	ldr r3, =0x7f7fffff
.Lgk164_119:
	ldr r2, =0x80000000
.Lgk164_120:
	vmov r1, s8
.Lgk164_121:
	and r1, r1, r2
.Lgk164_122:
	eor r3, r3, r1
.Lgk164_123:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_124:
	and r1, r1, r2
.Lgk164_125:
	eor r3, r3, r1
.Lgk164_126:
	vmov s8, r3
.Lgk164_127:
	ldr r12, =gk_static_132
	vldr s12, [r12]
.Lgk164_128:
	vsub.f32 s12, s12, s8
.Lgk164_129:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk164_130:
.Lgk164_131:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
	vstr s12, [sp, #160]
.Lgk164_132:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s12, [r12]
	vstr s12, [sp, #176]
.Lgk164_133:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s4, [r12]
.Lgk164_134:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk164_135:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk164_136:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk164_137:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_138:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_139:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #152]
.Lgk164_140:
	vldr s12, [sp, #160]
	vmov.f32 s8, s12
	vstr s8, [sp, #168]
.Lgk164_141:
	vldr s12, [sp, #176]
	vmov.f32 s8, s12
	vstr s8, [sp, #192]
.Lgk164_142:
	vstr s4, [sp, #208]
.Lgk164_143:
.Lgk164_144:
.Lgk164_145:
.Lgk164_146:
.Lgk164_147:
.Lgk164_148:
	vldr s12, [sp, #152]
	vmov.f32 s8, s12
	vstr s8, [sp, #184]
.Lgk164_149:
	vldr s12, [sp, #168]
	vmov.f32 s8, s12
.Lgk164_150:
	vmul.f32 s8, s8, s16
.Lgk164_151:
	vldr s12, [sp, #184]
	vmul.f32 s8, s8, s12
.Lgk164_152:
.Lgk164_153:
	vldr s12, [sp, #192]
	vmov.f32 s4, s12
	vstr s4, [sp, #200]
.Lgk164_154:
	vldr s12, [sp, #200]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #200]
.Lgk164_155:
	vldr s12, [sp, #200]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #200]
.Lgk164_156:
	vldr s12, [sp, #200]
	vadd.f32 s8, s8, s12
.Lgk164_157:
	vldr s12, [sp, #208]
	vmov.f32 s4, s12
.Lgk164_158:
	vmul.f32 s4, s4, s0
.Lgk164_159:
	vmul.f32 s4, s4, s28
.Lgk164_160:
	vadd.f32 s8, s8, s4
.Lgk164_161:
.Lgk164_162:
	vldr s12, [sp, #168]
	vmov.f32 s4, s12
.Lgk164_163:
	vmul.f32 s4, s4, s20
.Lgk164_164:
	vmul.f32 s4, s4, s28
.Lgk164_165:
.Lgk164_166:
	vldr s12, [sp, #208]
	vmov.f32 s20, s12
.Lgk164_167:
	vmul.f32 s20, s20, s16
.Lgk164_168:
	vmul.f32 s20, s20, s24
.Lgk164_169:
	vadd.f32 s4, s4, s20
.Lgk164_170:
	vldr s12, [sp, #192]
	vmov.f32 s16, s12
.Lgk164_171:
	vmul.f32 s16, s16, s0
.Lgk164_172:
	vldr s12, [sp, #184]
	vmul.f32 s16, s16, s12
.Lgk164_173:
	vadd.f32 s4, s4, s16
.Lgk164_174:
	vsub.f32 s8, s8, s4
.Lgk164_175:
	ldr r12, =gk_static_133
	vldr s4, [r12]
.Lgk164_176:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_180
.Lgk164_177:
.Lgk164_178:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_179:
	b .Lgk164_189
.Lgk164_180:
	ldr r3, =0x7f7fffff
.Lgk164_181:
	ldr r2, =0x80000000
.Lgk164_182:
	vmov r1, s8
.Lgk164_183:
	and r1, r1, r2
.Lgk164_184:
	eor r3, r3, r1
.Lgk164_185:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_186:
	and r1, r1, r2
.Lgk164_187:
	eor r3, r3, r1
.Lgk164_188:
	vmov s8, r3
.Lgk164_189:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #8
	vstr s8, [r12]
.Lgk164_190:
.Lgk164_191:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s12, [r12]
	vstr s12, [sp, #224]
.Lgk164_192:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s12, [r12]
	vstr s12, [sp, #240]
.Lgk164_193:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s4, [r12]
.Lgk164_194:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk164_195:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk164_196:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s20, [r12]
.Lgk164_197:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_198:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_199:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #216]
.Lgk164_200:
	vldr s12, [sp, #224]
	vmov.f32 s8, s12
	vstr s8, [sp, #232]
.Lgk164_201:
	vldr s12, [sp, #240]
	vmov.f32 s8, s12
	vstr s8, [sp, #256]
.Lgk164_202:
	vstr s4, [sp, #272]
.Lgk164_203:
.Lgk164_204:
.Lgk164_205:
.Lgk164_206:
.Lgk164_207:
.Lgk164_208:
	vldr s12, [sp, #216]
	vmov.f32 s8, s12
	vstr s8, [sp, #248]
.Lgk164_209:
	vldr s12, [sp, #232]
	vmov.f32 s8, s12
.Lgk164_210:
	vmul.f32 s8, s8, s16
.Lgk164_211:
	vldr s12, [sp, #248]
	vmul.f32 s8, s8, s12
.Lgk164_212:
.Lgk164_213:
	vldr s12, [sp, #256]
	vmov.f32 s4, s12
	vstr s4, [sp, #264]
.Lgk164_214:
	vldr s12, [sp, #264]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #264]
.Lgk164_215:
	vldr s12, [sp, #264]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #264]
.Lgk164_216:
	vldr s12, [sp, #264]
	vadd.f32 s8, s8, s12
.Lgk164_217:
	vldr s12, [sp, #272]
	vmov.f32 s4, s12
.Lgk164_218:
	vmul.f32 s4, s4, s0
.Lgk164_219:
	vmul.f32 s4, s4, s28
.Lgk164_220:
	vadd.f32 s8, s8, s4
.Lgk164_221:
.Lgk164_222:
	vldr s12, [sp, #232]
	vmov.f32 s4, s12
.Lgk164_223:
	vmul.f32 s4, s4, s20
.Lgk164_224:
	vmul.f32 s4, s4, s28
.Lgk164_225:
.Lgk164_226:
	vldr s12, [sp, #272]
	vmov.f32 s20, s12
.Lgk164_227:
	vmul.f32 s20, s20, s16
.Lgk164_228:
	vmul.f32 s20, s20, s24
.Lgk164_229:
	vadd.f32 s4, s4, s20
.Lgk164_230:
	vldr s12, [sp, #256]
	vmov.f32 s16, s12
.Lgk164_231:
	vmul.f32 s16, s16, s0
.Lgk164_232:
	vldr s12, [sp, #248]
	vmul.f32 s16, s16, s12
.Lgk164_233:
	vadd.f32 s4, s4, s16
.Lgk164_234:
	vsub.f32 s8, s8, s4
.Lgk164_235:
	ldr r12, =gk_static_134
	vldr s4, [r12]
.Lgk164_236:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_240
.Lgk164_237:
.Lgk164_238:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_239:
	b .Lgk164_249
.Lgk164_240:
	ldr r3, =0x7f7fffff
.Lgk164_241:
	ldr r2, =0x80000000
.Lgk164_242:
	vmov r1, s8
.Lgk164_243:
	and r1, r1, r2
.Lgk164_244:
	eor r3, r3, r1
.Lgk164_245:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_246:
	and r1, r1, r2
.Lgk164_247:
	eor r3, r3, r1
.Lgk164_248:
	vmov s8, r3
.Lgk164_249:
	ldr r12, =gk_static_135
	vldr s12, [r12]
.Lgk164_250:
	vsub.f32 s12, s12, s8
.Lgk164_251:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk164_252:
.Lgk164_253:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #288]
.Lgk164_254:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #304]
.Lgk164_255:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_256:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s0, [r12]
.Lgk164_257:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk164_258:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk164_259:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s24, [r12]
.Lgk164_260:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk164_261:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #280]
.Lgk164_262:
	vldr s12, [sp, #288]
	vmov.f32 s8, s12
	vstr s8, [sp, #296]
.Lgk164_263:
	vldr s12, [sp, #304]
	vmov.f32 s8, s12
	vstr s8, [sp, #320]
.Lgk164_264:
	vstr s4, [sp, #336]
.Lgk164_265:
.Lgk164_266:
.Lgk164_267:
.Lgk164_268:
.Lgk164_269:
.Lgk164_270:
	vldr s12, [sp, #280]
	vmov.f32 s8, s12
	vstr s8, [sp, #312]
.Lgk164_271:
	vldr s12, [sp, #296]
	vmov.f32 s8, s12
.Lgk164_272:
	vmul.f32 s8, s8, s16
.Lgk164_273:
	vldr s12, [sp, #312]
	vmul.f32 s8, s8, s12
.Lgk164_274:
.Lgk164_275:
	vldr s12, [sp, #320]
	vmov.f32 s4, s12
	vstr s4, [sp, #328]
.Lgk164_276:
	vldr s12, [sp, #328]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #328]
.Lgk164_277:
	vldr s12, [sp, #328]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #328]
.Lgk164_278:
	vldr s12, [sp, #328]
	vadd.f32 s8, s8, s12
.Lgk164_279:
	vldr s12, [sp, #336]
	vmov.f32 s4, s12
.Lgk164_280:
	vmul.f32 s4, s4, s0
.Lgk164_281:
	vmul.f32 s4, s4, s28
.Lgk164_282:
	vadd.f32 s8, s8, s4
.Lgk164_283:
.Lgk164_284:
	vldr s12, [sp, #296]
	vmov.f32 s4, s12
.Lgk164_285:
	vmul.f32 s4, s4, s20
.Lgk164_286:
	vmul.f32 s4, s4, s28
.Lgk164_287:
.Lgk164_288:
	vldr s12, [sp, #336]
	vmov.f32 s20, s12
.Lgk164_289:
	vmul.f32 s20, s20, s16
.Lgk164_290:
	vmul.f32 s20, s20, s24
.Lgk164_291:
	vadd.f32 s4, s4, s20
.Lgk164_292:
	vldr s12, [sp, #320]
	vmov.f32 s16, s12
.Lgk164_293:
	vmul.f32 s16, s16, s0
.Lgk164_294:
	vldr s12, [sp, #312]
	vmul.f32 s16, s16, s12
.Lgk164_295:
	vadd.f32 s4, s4, s16
.Lgk164_296:
	vsub.f32 s8, s8, s4
.Lgk164_297:
	ldr r12, =gk_static_136
	vldr s4, [r12]
.Lgk164_298:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_302
.Lgk164_299:
.Lgk164_300:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_301:
	b .Lgk164_311
.Lgk164_302:
	ldr r3, =0x7f7fffff
.Lgk164_303:
	ldr r2, =0x80000000
.Lgk164_304:
	vmov r1, s8
.Lgk164_305:
	and r1, r1, r2
.Lgk164_306:
	eor r3, r3, r1
.Lgk164_307:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_308:
	and r1, r1, r2
.Lgk164_309:
	eor r3, r3, r1
.Lgk164_310:
	vmov s8, r3
.Lgk164_311:
	ldr r12, =gk_static_137
	vldr s12, [r12]
.Lgk164_312:
	vsub.f32 s12, s12, s8
.Lgk164_313:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #16
	vstr s12, [r12]
.Lgk164_314:
.Lgk164_315:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #352]
.Lgk164_316:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #368]
.Lgk164_317:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_318:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk164_319:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s16, [r12]
.Lgk164_320:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk164_321:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
	b .Lgkpool_4
	.ltorg
.Lgkpool_4:
.Lgk164_322:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk164_323:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #344]
.Lgk164_324:
	vldr s12, [sp, #352]
	vmov.f32 s8, s12
	vstr s8, [sp, #360]
.Lgk164_325:
	vldr s12, [sp, #368]
	vmov.f32 s8, s12
	vstr s8, [sp, #384]
.Lgk164_326:
	vstr s4, [sp, #400]
.Lgk164_327:
.Lgk164_328:
.Lgk164_329:
.Lgk164_330:
.Lgk164_331:
.Lgk164_332:
	vldr s12, [sp, #344]
	vmov.f32 s8, s12
	vstr s8, [sp, #376]
.Lgk164_333:
	vldr s12, [sp, #360]
	vmov.f32 s8, s12
.Lgk164_334:
	vmul.f32 s8, s8, s16
.Lgk164_335:
	vldr s12, [sp, #376]
	vmul.f32 s8, s8, s12
.Lgk164_336:
.Lgk164_337:
	vldr s12, [sp, #384]
	vmov.f32 s4, s12
	vstr s4, [sp, #392]
.Lgk164_338:
	vldr s12, [sp, #392]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #392]
.Lgk164_339:
	vldr s12, [sp, #392]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #392]
.Lgk164_340:
	vldr s12, [sp, #392]
	vadd.f32 s8, s8, s12
.Lgk164_341:
	vldr s12, [sp, #400]
	vmov.f32 s4, s12
.Lgk164_342:
	vmul.f32 s4, s4, s0
.Lgk164_343:
	vmul.f32 s4, s4, s28
.Lgk164_344:
	vadd.f32 s8, s8, s4
.Lgk164_345:
.Lgk164_346:
	vldr s12, [sp, #360]
	vmov.f32 s4, s12
.Lgk164_347:
	vmul.f32 s4, s4, s20
.Lgk164_348:
	vmul.f32 s4, s4, s28
.Lgk164_349:
.Lgk164_350:
	vldr s12, [sp, #400]
	vmov.f32 s20, s12
.Lgk164_351:
	vmul.f32 s20, s20, s16
.Lgk164_352:
	vmul.f32 s20, s20, s24
.Lgk164_353:
	vadd.f32 s4, s4, s20
.Lgk164_354:
	vldr s12, [sp, #384]
	vmov.f32 s16, s12
.Lgk164_355:
	vmul.f32 s16, s16, s0
.Lgk164_356:
	vldr s12, [sp, #376]
	vmul.f32 s16, s16, s12
.Lgk164_357:
	vadd.f32 s4, s4, s16
.Lgk164_358:
	vsub.f32 s8, s8, s4
.Lgk164_359:
	ldr r12, =gk_static_138
	vldr s4, [r12]
.Lgk164_360:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_364
.Lgk164_361:
.Lgk164_362:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_363:
	b .Lgk164_373
.Lgk164_364:
	ldr r3, =0x7f7fffff
.Lgk164_365:
	ldr r2, =0x80000000
.Lgk164_366:
	vmov r1, s8
.Lgk164_367:
	and r1, r1, r2
.Lgk164_368:
	eor r3, r3, r1
.Lgk164_369:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_370:
	and r1, r1, r2
.Lgk164_371:
	eor r3, r3, r1
.Lgk164_372:
	vmov s8, r3
.Lgk164_373:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #20
	vstr s8, [r12]
.Lgk164_374:
.Lgk164_375:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #416]
.Lgk164_376:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #432]
.Lgk164_377:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_378:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk164_379:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk164_380:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s20, [r12]
.Lgk164_381:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_382:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_383:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #408]
.Lgk164_384:
	vldr s12, [sp, #416]
	vmov.f32 s8, s12
	vstr s8, [sp, #424]
.Lgk164_385:
	vldr s12, [sp, #432]
	vmov.f32 s8, s12
	vstr s8, [sp, #448]
.Lgk164_386:
	vstr s4, [sp, #464]
.Lgk164_387:
.Lgk164_388:
.Lgk164_389:
.Lgk164_390:
.Lgk164_391:
.Lgk164_392:
	vldr s12, [sp, #408]
	vmov.f32 s8, s12
	vstr s8, [sp, #440]
.Lgk164_393:
	vldr s12, [sp, #424]
	vmov.f32 s8, s12
.Lgk164_394:
	vmul.f32 s8, s8, s16
.Lgk164_395:
	vldr s12, [sp, #440]
	vmul.f32 s8, s8, s12
.Lgk164_396:
.Lgk164_397:
	vldr s12, [sp, #448]
	vmov.f32 s4, s12
	vstr s4, [sp, #456]
.Lgk164_398:
	vldr s12, [sp, #456]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #456]
.Lgk164_399:
	vldr s12, [sp, #456]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #456]
.Lgk164_400:
	vldr s12, [sp, #456]
	vadd.f32 s8, s8, s12
.Lgk164_401:
	vldr s12, [sp, #464]
	vmov.f32 s4, s12
.Lgk164_402:
	vmul.f32 s4, s4, s0
.Lgk164_403:
	vmul.f32 s4, s4, s28
.Lgk164_404:
	vadd.f32 s8, s8, s4
.Lgk164_405:
.Lgk164_406:
	vldr s12, [sp, #424]
	vmov.f32 s4, s12
.Lgk164_407:
	vmul.f32 s4, s4, s20
.Lgk164_408:
	vmul.f32 s4, s4, s28
.Lgk164_409:
.Lgk164_410:
	vldr s12, [sp, #464]
	vmov.f32 s20, s12
.Lgk164_411:
	vmul.f32 s20, s20, s16
.Lgk164_412:
	vmul.f32 s20, s20, s24
.Lgk164_413:
	vadd.f32 s4, s4, s20
.Lgk164_414:
	vldr s12, [sp, #448]
	vmov.f32 s16, s12
.Lgk164_415:
	vmul.f32 s16, s16, s0
.Lgk164_416:
	vldr s12, [sp, #440]
	vmul.f32 s16, s16, s12
.Lgk164_417:
	vadd.f32 s4, s4, s16
.Lgk164_418:
	vsub.f32 s8, s8, s4
.Lgk164_419:
	ldr r12, =gk_static_139
	vldr s4, [r12]
.Lgk164_420:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_424
.Lgk164_421:
.Lgk164_422:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_423:
	b .Lgk164_433
.Lgk164_424:
	ldr r3, =0x7f7fffff
.Lgk164_425:
	ldr r2, =0x80000000
.Lgk164_426:
	vmov r1, s8
.Lgk164_427:
	and r1, r1, r2
.Lgk164_428:
	eor r3, r3, r1
.Lgk164_429:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_430:
	and r1, r1, r2
.Lgk164_431:
	eor r3, r3, r1
.Lgk164_432:
	vmov s8, r3
.Lgk164_433:
	ldr r12, =gk_static_140
	vldr s12, [r12]
.Lgk164_434:
	vsub.f32 s12, s12, s8
.Lgk164_435:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #24
	vstr s12, [r12]
.Lgk164_436:
.Lgk164_437:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #480]
.Lgk164_438:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #496]
.Lgk164_439:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk164_440:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s0, [r12]
.Lgk164_441:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s16, [r12]
.Lgk164_442:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s20, [r12]
.Lgk164_443:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_444:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_445:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #472]
.Lgk164_446:
	vldr s12, [sp, #480]
	vmov.f32 s8, s12
	vstr s8, [sp, #488]
.Lgk164_447:
	vldr s12, [sp, #496]
	vmov.f32 s8, s12
	vstr s8, [sp, #512]
.Lgk164_448:
	vstr s4, [sp, #528]
.Lgk164_449:
.Lgk164_450:
.Lgk164_451:
.Lgk164_452:
.Lgk164_453:
.Lgk164_454:
	vldr s12, [sp, #472]
	vmov.f32 s8, s12
	vstr s8, [sp, #504]
.Lgk164_455:
	vldr s12, [sp, #488]
	vmov.f32 s8, s12
.Lgk164_456:
	vmul.f32 s8, s8, s16
.Lgk164_457:
	vldr s12, [sp, #504]
	vmul.f32 s8, s8, s12
.Lgk164_458:
.Lgk164_459:
	vldr s12, [sp, #512]
	vmov.f32 s4, s12
	vstr s4, [sp, #520]
.Lgk164_460:
	vldr s12, [sp, #520]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #520]
.Lgk164_461:
	vldr s12, [sp, #520]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #520]
.Lgk164_462:
	vldr s12, [sp, #520]
	vadd.f32 s8, s8, s12
.Lgk164_463:
	vldr s12, [sp, #528]
	vmov.f32 s4, s12
.Lgk164_464:
	vmul.f32 s4, s4, s0
.Lgk164_465:
	vmul.f32 s4, s4, s28
.Lgk164_466:
	vadd.f32 s8, s8, s4
.Lgk164_467:
.Lgk164_468:
	vldr s12, [sp, #488]
	vmov.f32 s4, s12
.Lgk164_469:
	vmul.f32 s4, s4, s20
.Lgk164_470:
	vmul.f32 s4, s4, s28
.Lgk164_471:
.Lgk164_472:
	vldr s12, [sp, #528]
	vmov.f32 s20, s12
.Lgk164_473:
	vmul.f32 s20, s20, s16
.Lgk164_474:
	vmul.f32 s20, s20, s24
.Lgk164_475:
	vadd.f32 s4, s4, s20
.Lgk164_476:
	vldr s12, [sp, #512]
	vmov.f32 s16, s12
.Lgk164_477:
	vmul.f32 s16, s16, s0
.Lgk164_478:
	vldr s12, [sp, #504]
	vmul.f32 s16, s16, s12
.Lgk164_479:
	vadd.f32 s4, s4, s16
.Lgk164_480:
	vsub.f32 s8, s8, s4
.Lgk164_481:
	ldr r12, =gk_static_141
	vldr s4, [r12]
.Lgk164_482:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_486
.Lgk164_483:
.Lgk164_484:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_485:
	b .Lgk164_495
.Lgk164_486:
	ldr r3, =0x7f7fffff
.Lgk164_487:
	ldr r2, =0x80000000
.Lgk164_488:
	vmov r1, s8
.Lgk164_489:
	and r1, r1, r2
.Lgk164_490:
	eor r3, r3, r1
.Lgk164_491:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_492:
	and r1, r1, r2
.Lgk164_493:
	eor r3, r3, r1
.Lgk164_494:
	vmov s8, r3
.Lgk164_495:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #28
	vstr s8, [r12]
.Lgk164_496:
.Lgk164_497:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #544]
.Lgk164_498:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #560]
.Lgk164_499:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_500:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s0, [r12]
.Lgk164_501:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk164_502:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk164_503:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s24, [r12]
.Lgk164_504:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk164_505:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #536]
.Lgk164_506:
	vldr s12, [sp, #544]
	vmov.f32 s8, s12
	vstr s8, [sp, #552]
.Lgk164_507:
	vldr s12, [sp, #560]
	vmov.f32 s8, s12
	vstr s8, [sp, #576]
.Lgk164_508:
	vstr s4, [sp, #592]
.Lgk164_509:
.Lgk164_510:
.Lgk164_511:
.Lgk164_512:
.Lgk164_513:
.Lgk164_514:
	vldr s12, [sp, #536]
	vmov.f32 s8, s12
	vstr s8, [sp, #568]
.Lgk164_515:
	vldr s12, [sp, #552]
	vmov.f32 s8, s12
.Lgk164_516:
	vmul.f32 s8, s8, s16
.Lgk164_517:
	vldr s12, [sp, #568]
	vmul.f32 s8, s8, s12
.Lgk164_518:
.Lgk164_519:
	vldr s12, [sp, #576]
	vmov.f32 s4, s12
	vstr s4, [sp, #584]
.Lgk164_520:
	vldr s12, [sp, #584]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #584]
.Lgk164_521:
	vldr s12, [sp, #584]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #584]
.Lgk164_522:
	vldr s12, [sp, #584]
	vadd.f32 s8, s8, s12
.Lgk164_523:
	vldr s12, [sp, #592]
	vmov.f32 s4, s12
.Lgk164_524:
	vmul.f32 s4, s4, s0
.Lgk164_525:
	vmul.f32 s4, s4, s28
.Lgk164_526:
	vadd.f32 s8, s8, s4
.Lgk164_527:
.Lgk164_528:
	vldr s12, [sp, #552]
	vmov.f32 s4, s12
.Lgk164_529:
	vmul.f32 s4, s4, s20
.Lgk164_530:
	vmul.f32 s4, s4, s28
.Lgk164_531:
.Lgk164_532:
	vldr s12, [sp, #592]
	vmov.f32 s20, s12
.Lgk164_533:
	vmul.f32 s20, s20, s16
.Lgk164_534:
	vmul.f32 s20, s20, s24
.Lgk164_535:
	vadd.f32 s4, s4, s20
.Lgk164_536:
	vldr s12, [sp, #576]
	vmov.f32 s16, s12
.Lgk164_537:
	vmul.f32 s16, s16, s0
.Lgk164_538:
	vldr s12, [sp, #568]
	vmul.f32 s16, s16, s12
.Lgk164_539:
	vadd.f32 s4, s4, s16
.Lgk164_540:
	vsub.f32 s8, s8, s4
.Lgk164_541:
	ldr r12, =gk_static_142
	vldr s4, [r12]
.Lgk164_542:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_546
.Lgk164_543:
.Lgk164_544:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_545:
	b .Lgk164_555
.Lgk164_546:
	ldr r3, =0x7f7fffff
.Lgk164_547:
	ldr r2, =0x80000000
.Lgk164_548:
	vmov r1, s8
.Lgk164_549:
	and r1, r1, r2
.Lgk164_550:
	eor r3, r3, r1
.Lgk164_551:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_552:
	and r1, r1, r2
.Lgk164_553:
	eor r3, r3, r1
.Lgk164_554:
	vmov s8, r3
.Lgk164_555:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #32
	vstr s8, [r12]
.Lgk164_556:
.Lgk164_557:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #608]
.Lgk164_558:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #624]
.Lgk164_559:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_560:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk164_561:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk164_562:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk164_563:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_564:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s28, [r12]
.Lgk164_565:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #600]
.Lgk164_566:
	vldr s12, [sp, #608]
	vmov.f32 s8, s12
	vstr s8, [sp, #616]
.Lgk164_567:
	vldr s12, [sp, #624]
	vmov.f32 s8, s12
	vstr s8, [sp, #640]
.Lgk164_568:
	vstr s4, [sp, #656]
.Lgk164_569:
.Lgk164_570:
.Lgk164_571:
.Lgk164_572:
.Lgk164_573:
.Lgk164_574:
	vldr s12, [sp, #600]
	vmov.f32 s8, s12
	vstr s8, [sp, #632]
.Lgk164_575:
	vldr s12, [sp, #616]
	vmov.f32 s8, s12
.Lgk164_576:
	vmul.f32 s8, s8, s16
.Lgk164_577:
	vldr s12, [sp, #632]
	vmul.f32 s8, s8, s12
.Lgk164_578:
.Lgk164_579:
	vldr s12, [sp, #640]
	vmov.f32 s4, s12
	vstr s4, [sp, #648]
.Lgk164_580:
	vldr s12, [sp, #648]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #648]
.Lgk164_581:
	vldr s12, [sp, #648]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #648]
.Lgk164_582:
	vldr s12, [sp, #648]
	vadd.f32 s8, s8, s12
.Lgk164_583:
	vldr s12, [sp, #656]
	vmov.f32 s4, s12
.Lgk164_584:
	vmul.f32 s4, s4, s0
.Lgk164_585:
	vmul.f32 s4, s4, s28
.Lgk164_586:
	vadd.f32 s8, s8, s4
.Lgk164_587:
.Lgk164_588:
	vldr s12, [sp, #616]
	vmov.f32 s4, s12
.Lgk164_589:
	vmul.f32 s4, s4, s20
.Lgk164_590:
	vmul.f32 s4, s4, s28
.Lgk164_591:
.Lgk164_592:
	vldr s12, [sp, #656]
	vmov.f32 s20, s12
.Lgk164_593:
	vmul.f32 s20, s20, s16
.Lgk164_594:
	vmul.f32 s20, s20, s24
.Lgk164_595:
	vadd.f32 s4, s4, s20
.Lgk164_596:
	vldr s12, [sp, #640]
	vmov.f32 s16, s12
.Lgk164_597:
	vmul.f32 s16, s16, s0
.Lgk164_598:
	vldr s12, [sp, #632]
	vmul.f32 s16, s16, s12
.Lgk164_599:
	vadd.f32 s4, s4, s16
.Lgk164_600:
	vsub.f32 s8, s8, s4
.Lgk164_601:
	ldr r12, =gk_static_143
	vldr s4, [r12]
.Lgk164_602:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_606
.Lgk164_603:
.Lgk164_604:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_605:
	b .Lgk164_615
.Lgk164_606:
	ldr r3, =0x7f7fffff
.Lgk164_607:
	ldr r2, =0x80000000
.Lgk164_608:
	vmov r1, s8
.Lgk164_609:
	and r1, r1, r2
.Lgk164_610:
	eor r3, r3, r1
.Lgk164_611:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_612:
	and r1, r1, r2
.Lgk164_613:
	eor r3, r3, r1
.Lgk164_614:
	vmov s8, r3
.Lgk164_615:
	ldr r12, =gk_static_144
	vldr s12, [r12]
.Lgk164_616:
	vsub.f32 s12, s12, s8
.Lgk164_617:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #36
	vstr s12, [r12]
.Lgk164_618:
.Lgk164_619:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #672]
.Lgk164_620:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #688]
.Lgk164_621:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_622:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk164_623:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk164_624:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk164_625:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_626:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_627:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #60
	vldr s12, [r12]
	vstr s12, [sp, #664]
.Lgk164_628:
	vldr s12, [sp, #672]
	vmov.f32 s8, s12
	vstr s8, [sp, #680]
.Lgk164_629:
	vldr s12, [sp, #688]
	vmov.f32 s8, s12
	vstr s8, [sp, #704]
.Lgk164_630:
	vstr s4, [sp, #720]
.Lgk164_631:
.Lgk164_632:
.Lgk164_633:
.Lgk164_634:
.Lgk164_635:
.Lgk164_636:
	vldr s12, [sp, #664]
	vmov.f32 s8, s12
	vstr s8, [sp, #696]
.Lgk164_637:
	vldr s12, [sp, #680]
	vmov.f32 s8, s12
.Lgk164_638:
	vmul.f32 s8, s8, s16
.Lgk164_639:
	vldr s12, [sp, #696]
	vmul.f32 s8, s8, s12
.Lgk164_640:
.Lgk164_641:
	vldr s12, [sp, #704]
	vmov.f32 s4, s12
	vstr s4, [sp, #712]
.Lgk164_642:
	vldr s12, [sp, #712]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #712]
.Lgk164_643:
	vldr s12, [sp, #712]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #712]
.Lgk164_644:
	vldr s12, [sp, #712]
	vadd.f32 s8, s8, s12
.Lgk164_645:
	vldr s12, [sp, #720]
	vmov.f32 s4, s12
.Lgk164_646:
	vmul.f32 s4, s4, s0
.Lgk164_647:
	vmul.f32 s4, s4, s28
.Lgk164_648:
	vadd.f32 s8, s8, s4
.Lgk164_649:
.Lgk164_650:
	vldr s12, [sp, #680]
	vmov.f32 s4, s12
.Lgk164_651:
	vmul.f32 s4, s4, s20
.Lgk164_652:
	vmul.f32 s4, s4, s28
.Lgk164_653:
.Lgk164_654:
	vldr s12, [sp, #720]
	vmov.f32 s20, s12
.Lgk164_655:
	vmul.f32 s20, s20, s16
.Lgk164_656:
	vmul.f32 s20, s20, s24
.Lgk164_657:
	vadd.f32 s4, s4, s20
.Lgk164_658:
	vldr s12, [sp, #704]
	vmov.f32 s16, s12
.Lgk164_659:
	vmul.f32 s16, s16, s0
.Lgk164_660:
	vldr s12, [sp, #696]
	vmul.f32 s16, s16, s12
	b .Lgkpool_5
	.ltorg
.Lgkpool_5:
.Lgk164_661:
	vadd.f32 s4, s4, s16
.Lgk164_662:
	vsub.f32 s8, s8, s4
.Lgk164_663:
	ldr r12, =gk_static_145
	vldr s4, [r12]
.Lgk164_664:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_668
.Lgk164_665:
.Lgk164_666:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_667:
	b .Lgk164_677
.Lgk164_668:
	ldr r3, =0x7f7fffff
.Lgk164_669:
	ldr r2, =0x80000000
.Lgk164_670:
	vmov r1, s8
.Lgk164_671:
	and r1, r1, r2
.Lgk164_672:
	eor r3, r3, r1
.Lgk164_673:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_674:
	and r1, r1, r2
.Lgk164_675:
	eor r3, r3, r1
.Lgk164_676:
	vmov s8, r3
.Lgk164_677:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #40
	vstr s8, [r12]
.Lgk164_678:
.Lgk164_679:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #736]
.Lgk164_680:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #752]
.Lgk164_681:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk164_682:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk164_683:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk164_684:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk164_685:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #48
	vldr s24, [r12]
.Lgk164_686:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #52
	vldr s28, [r12]
.Lgk164_687:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #56
	vldr s12, [r12]
	vstr s12, [sp, #728]
.Lgk164_688:
	vldr s12, [sp, #736]
	vmov.f32 s8, s12
	vstr s8, [sp, #744]
.Lgk164_689:
	vldr s12, [sp, #752]
	vmov.f32 s8, s12
	vstr s8, [sp, #768]
.Lgk164_690:
	vstr s4, [sp, #784]
.Lgk164_691:
.Lgk164_692:
.Lgk164_693:
.Lgk164_694:
.Lgk164_695:
.Lgk164_696:
	vldr s12, [sp, #728]
	vmov.f32 s8, s12
	vstr s8, [sp, #760]
.Lgk164_697:
	vldr s12, [sp, #744]
	vmov.f32 s8, s12
.Lgk164_698:
	vmul.f32 s8, s8, s16
.Lgk164_699:
	vldr s12, [sp, #760]
	vmul.f32 s8, s8, s12
.Lgk164_700:
.Lgk164_701:
	vldr s12, [sp, #768]
	vmov.f32 s4, s12
	vstr s4, [sp, #776]
.Lgk164_702:
	vldr s12, [sp, #776]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #776]
.Lgk164_703:
	vldr s12, [sp, #776]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #776]
.Lgk164_704:
	vldr s12, [sp, #776]
	vadd.f32 s8, s8, s12
.Lgk164_705:
	vldr s12, [sp, #784]
	vmov.f32 s4, s12
.Lgk164_706:
	vmul.f32 s4, s4, s0
.Lgk164_707:
	vmul.f32 s4, s4, s28
.Lgk164_708:
	vadd.f32 s8, s8, s4
.Lgk164_709:
.Lgk164_710:
	vldr s12, [sp, #744]
	vmov.f32 s4, s12
.Lgk164_711:
	vmul.f32 s4, s4, s20
.Lgk164_712:
	vmul.f32 s4, s4, s28
.Lgk164_713:
.Lgk164_714:
	vldr s12, [sp, #784]
	vmov.f32 s20, s12
.Lgk164_715:
	vmul.f32 s20, s20, s16
.Lgk164_716:
	vmul.f32 s20, s20, s24
.Lgk164_717:
	vadd.f32 s4, s4, s20
.Lgk164_718:
	vldr s12, [sp, #768]
	vmov.f32 s16, s12
.Lgk164_719:
	vmul.f32 s16, s16, s0
.Lgk164_720:
	vldr s12, [sp, #760]
	vmul.f32 s16, s16, s12
.Lgk164_721:
	vadd.f32 s4, s4, s16
.Lgk164_722:
	vsub.f32 s8, s8, s4
.Lgk164_723:
	ldr r12, =gk_static_146
	vldr s4, [r12]
.Lgk164_724:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_728
.Lgk164_725:
.Lgk164_726:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_727:
	b .Lgk164_737
.Lgk164_728:
	ldr r3, =0x7f7fffff
.Lgk164_729:
	ldr r2, =0x80000000
.Lgk164_730:
	vmov r1, s8
.Lgk164_731:
	and r1, r1, r2
.Lgk164_732:
	eor r3, r3, r1
.Lgk164_733:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_734:
	and r1, r1, r2
.Lgk164_735:
	eor r3, r3, r1
.Lgk164_736:
	vmov s8, r3
.Lgk164_737:
	ldr r12, =gk_static_147
	vldr s12, [r12]
.Lgk164_738:
	vsub.f32 s12, s12, s8
.Lgk164_739:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #44
	vstr s12, [r12]
.Lgk164_740:
.Lgk164_741:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #800]
.Lgk164_742:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #816]
.Lgk164_743:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_744:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s0, [r12]
.Lgk164_745:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk164_746:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk164_747:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s24, [r12]
.Lgk164_748:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk164_749:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #792]
.Lgk164_750:
	vldr s12, [sp, #800]
	vmov.f32 s8, s12
	vstr s8, [sp, #808]
.Lgk164_751:
	vldr s12, [sp, #816]
	vmov.f32 s8, s12
	vstr s8, [sp, #832]
.Lgk164_752:
	vstr s4, [sp, #848]
.Lgk164_753:
.Lgk164_754:
.Lgk164_755:
.Lgk164_756:
.Lgk164_757:
.Lgk164_758:
	vldr s12, [sp, #792]
	vmov.f32 s8, s12
	vstr s8, [sp, #824]
.Lgk164_759:
	vldr s12, [sp, #808]
	vmov.f32 s8, s12
.Lgk164_760:
	vmul.f32 s8, s8, s16
.Lgk164_761:
	vldr s12, [sp, #824]
	vmul.f32 s8, s8, s12
.Lgk164_762:
.Lgk164_763:
	vldr s12, [sp, #832]
	vmov.f32 s4, s12
	vstr s4, [sp, #840]
.Lgk164_764:
	vldr s12, [sp, #840]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #840]
.Lgk164_765:
	vldr s12, [sp, #840]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #840]
.Lgk164_766:
	vldr s12, [sp, #840]
	vadd.f32 s8, s8, s12
.Lgk164_767:
	vldr s12, [sp, #848]
	vmov.f32 s4, s12
.Lgk164_768:
	vmul.f32 s4, s4, s0
.Lgk164_769:
	vmul.f32 s4, s4, s28
.Lgk164_770:
	vadd.f32 s8, s8, s4
.Lgk164_771:
.Lgk164_772:
	vldr s12, [sp, #808]
	vmov.f32 s4, s12
.Lgk164_773:
	vmul.f32 s4, s4, s20
.Lgk164_774:
	vmul.f32 s4, s4, s28
.Lgk164_775:
.Lgk164_776:
	vldr s12, [sp, #848]
	vmov.f32 s20, s12
.Lgk164_777:
	vmul.f32 s20, s20, s16
.Lgk164_778:
	vmul.f32 s20, s20, s24
.Lgk164_779:
	vadd.f32 s4, s4, s20
.Lgk164_780:
	vldr s12, [sp, #832]
	vmov.f32 s16, s12
.Lgk164_781:
	vmul.f32 s16, s16, s0
.Lgk164_782:
	vldr s12, [sp, #824]
	vmul.f32 s16, s16, s12
.Lgk164_783:
	vadd.f32 s4, s4, s16
.Lgk164_784:
	vsub.f32 s8, s8, s4
.Lgk164_785:
	ldr r12, =gk_static_148
	vldr s4, [r12]
.Lgk164_786:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_790
.Lgk164_787:
.Lgk164_788:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_789:
	b .Lgk164_799
.Lgk164_790:
	ldr r3, =0x7f7fffff
.Lgk164_791:
	ldr r2, =0x80000000
.Lgk164_792:
	vmov r1, s8
.Lgk164_793:
	and r1, r1, r2
.Lgk164_794:
	eor r3, r3, r1
.Lgk164_795:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_796:
	and r1, r1, r2
.Lgk164_797:
	eor r3, r3, r1
.Lgk164_798:
	vmov s8, r3
.Lgk164_799:
	ldr r12, =gk_static_149
	vldr s12, [r12]
.Lgk164_800:
	vsub.f32 s12, s12, s8
.Lgk164_801:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #48
	vstr s12, [r12]
.Lgk164_802:
.Lgk164_803:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #864]
.Lgk164_804:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s12, [r12]
	vstr s12, [sp, #880]
.Lgk164_805:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_806:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk164_807:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s16, [r12]
.Lgk164_808:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk164_809:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk164_810:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s28, [r12]
.Lgk164_811:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #856]
.Lgk164_812:
	vldr s12, [sp, #864]
	vmov.f32 s8, s12
	vstr s8, [sp, #872]
.Lgk164_813:
	vldr s12, [sp, #880]
	vmov.f32 s8, s12
	vstr s8, [sp, #896]
.Lgk164_814:
	vstr s4, [sp, #912]
.Lgk164_815:
.Lgk164_816:
.Lgk164_817:
.Lgk164_818:
.Lgk164_819:
.Lgk164_820:
	vldr s12, [sp, #856]
	vmov.f32 s8, s12
	vstr s8, [sp, #888]
.Lgk164_821:
	vldr s12, [sp, #872]
	vmov.f32 s8, s12
.Lgk164_822:
	vmul.f32 s8, s8, s16
.Lgk164_823:
	vldr s12, [sp, #888]
	vmul.f32 s8, s8, s12
.Lgk164_824:
.Lgk164_825:
	vldr s12, [sp, #896]
	vmov.f32 s4, s12
	vstr s4, [sp, #904]
.Lgk164_826:
	vldr s12, [sp, #904]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #904]
.Lgk164_827:
	vldr s12, [sp, #904]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #904]
.Lgk164_828:
	vldr s12, [sp, #904]
	vadd.f32 s8, s8, s12
.Lgk164_829:
	vldr s12, [sp, #912]
	vmov.f32 s4, s12
.Lgk164_830:
	vmul.f32 s4, s4, s0
.Lgk164_831:
	vmul.f32 s4, s4, s28
.Lgk164_832:
	vadd.f32 s8, s8, s4
.Lgk164_833:
.Lgk164_834:
	vldr s12, [sp, #872]
	vmov.f32 s4, s12
.Lgk164_835:
	vmul.f32 s4, s4, s20
.Lgk164_836:
	vmul.f32 s4, s4, s28
.Lgk164_837:
.Lgk164_838:
	vldr s12, [sp, #912]
	vmov.f32 s20, s12
.Lgk164_839:
	vmul.f32 s20, s20, s16
.Lgk164_840:
	vmul.f32 s20, s20, s24
.Lgk164_841:
	vadd.f32 s4, s4, s20
.Lgk164_842:
	vldr s12, [sp, #896]
	vmov.f32 s16, s12
.Lgk164_843:
	vmul.f32 s16, s16, s0
.Lgk164_844:
	vldr s12, [sp, #888]
	vmul.f32 s16, s16, s12
.Lgk164_845:
	vadd.f32 s4, s4, s16
.Lgk164_846:
	vsub.f32 s8, s8, s4
.Lgk164_847:
	ldr r12, =gk_static_150
	vldr s4, [r12]
.Lgk164_848:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_852
.Lgk164_849:
.Lgk164_850:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_851:
	b .Lgk164_861
.Lgk164_852:
	ldr r3, =0x7f7fffff
.Lgk164_853:
	ldr r2, =0x80000000
.Lgk164_854:
	vmov r1, s8
.Lgk164_855:
	and r1, r1, r2
.Lgk164_856:
	eor r3, r3, r1
.Lgk164_857:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_858:
	and r1, r1, r2
.Lgk164_859:
	eor r3, r3, r1
.Lgk164_860:
	vmov s8, r3
.Lgk164_861:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #52
	vstr s8, [r12]
.Lgk164_862:
.Lgk164_863:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #928]
.Lgk164_864:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #944]
.Lgk164_865:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #12
	vldr s4, [r12]
.Lgk164_866:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk164_867:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk164_868:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #28
	vldr s20, [r12]
.Lgk164_869:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk164_870:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk164_871:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #44
	vldr s12, [r12]
	vstr s12, [sp, #920]
.Lgk164_872:
	vldr s12, [sp, #928]
	vmov.f32 s8, s12
	vstr s8, [sp, #936]
.Lgk164_873:
	vldr s12, [sp, #944]
	vmov.f32 s8, s12
	vstr s8, [sp, #960]
.Lgk164_874:
	vstr s4, [sp, #976]
.Lgk164_875:
.Lgk164_876:
.Lgk164_877:
.Lgk164_878:
.Lgk164_879:
.Lgk164_880:
	vldr s12, [sp, #920]
	vmov.f32 s8, s12
	vstr s8, [sp, #952]
.Lgk164_881:
	vldr s12, [sp, #936]
	vmov.f32 s8, s12
.Lgk164_882:
	vmul.f32 s8, s8, s16
.Lgk164_883:
	vldr s12, [sp, #952]
	vmul.f32 s8, s8, s12
.Lgk164_884:
.Lgk164_885:
	vldr s12, [sp, #960]
	vmov.f32 s4, s12
	vstr s4, [sp, #968]
.Lgk164_886:
	vldr s12, [sp, #968]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #968]
.Lgk164_887:
	vldr s12, [sp, #968]
	vmul.f32 s12, s12, s24
	vstr s12, [sp, #968]
.Lgk164_888:
	vldr s12, [sp, #968]
	vadd.f32 s8, s8, s12
.Lgk164_889:
	vldr s12, [sp, #976]
	vmov.f32 s4, s12
.Lgk164_890:
	vmul.f32 s4, s4, s0
.Lgk164_891:
	vmul.f32 s4, s4, s28
.Lgk164_892:
	vadd.f32 s8, s8, s4
.Lgk164_893:
.Lgk164_894:
	vldr s12, [sp, #936]
	vmov.f32 s4, s12
.Lgk164_895:
	vmul.f32 s4, s4, s20
.Lgk164_896:
	vmul.f32 s4, s4, s28
.Lgk164_897:
.Lgk164_898:
	vldr s12, [sp, #976]
	vmov.f32 s20, s12
.Lgk164_899:
	vmul.f32 s20, s20, s16
.Lgk164_900:
	vmul.f32 s20, s20, s24
.Lgk164_901:
	vadd.f32 s4, s4, s20
.Lgk164_902:
	vldr s12, [sp, #960]
	vmov.f32 s16, s12
.Lgk164_903:
	vmul.f32 s16, s16, s0
.Lgk164_904:
	vldr s12, [sp, #952]
	vmul.f32 s16, s16, s12
.Lgk164_905:
	vadd.f32 s4, s4, s16
.Lgk164_906:
	vsub.f32 s8, s8, s4
.Lgk164_907:
	ldr r12, =gk_static_151
	vldr s4, [r12]
.Lgk164_908:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_912
.Lgk164_909:
.Lgk164_910:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_911:
	b .Lgk164_921
.Lgk164_912:
	ldr r3, =0x7f7fffff
.Lgk164_913:
	ldr r2, =0x80000000
.Lgk164_914:
	vmov r1, s8
.Lgk164_915:
	and r1, r1, r2
.Lgk164_916:
	eor r3, r3, r1
.Lgk164_917:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_918:
	and r1, r1, r2
.Lgk164_919:
	eor r3, r3, r1
.Lgk164_920:
	vmov s8, r3
.Lgk164_921:
	ldr r12, =gk_static_152
	vldr s12, [r12]
.Lgk164_922:
	vsub.f32 s12, s12, s8
.Lgk164_923:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #56
	vstr s12, [r12]
.Lgk164_924:
.Lgk164_925:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vldr s12, [r12]
	vstr s12, [sp, #992]
.Lgk164_926:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #4
	vldr s12, [r12]
	vstr s12, [sp, #1008]
.Lgk164_927:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #8
	vldr s4, [r12]
.Lgk164_928:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #16
	vldr s0, [r12]
.Lgk164_929:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #20
	vldr s16, [r12]
.Lgk164_930:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #24
	vldr s20, [r12]
.Lgk164_931:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #32
	vldr s24, [r12]
.Lgk164_932:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #36
	vldr s28, [r12]
.Lgk164_933:
	ldr r3, [sp, #16]
	add r12, r10, r3
	add r12, r12, #40
	vldr s12, [r12]
	vstr s12, [sp, #984]
.Lgk164_934:
	vldr s12, [sp, #992]
	vmov.f32 s8, s12
	vstr s8, [sp, #1000]
.Lgk164_935:
	vldr s12, [sp, #1008]
	vmov.f32 s8, s12
	add r12, sp, #1024
	vstr s8, [r12]
.Lgk164_936:
	add r12, sp, #1040
	vstr s4, [r12]
.Lgk164_937:
.Lgk164_938:
.Lgk164_939:
.Lgk164_940:
.Lgk164_941:
.Lgk164_942:
	vldr s12, [sp, #984]
	vmov.f32 s8, s12
	vstr s8, [sp, #1016]
.Lgk164_943:
	vldr s12, [sp, #1000]
	vmov.f32 s8, s12
.Lgk164_944:
	vmul.f32 s8, s8, s16
.Lgk164_945:
	vldr s12, [sp, #1016]
	vmul.f32 s8, s8, s12
.Lgk164_946:
.Lgk164_947:
	add r12, sp, #1024
	vldr s12, [r12]
	vmov.f32 s4, s12
	ldr r12, =1032
	add r12, sp, r12
	vstr s4, [r12]
.Lgk164_948:
	ldr r12, =1032
	add r12, sp, r12
	vldr s12, [r12]
	vmul.f32 s12, s12, s20
	ldr r12, =1032
	add r12, sp, r12
	vstr s12, [r12]
.Lgk164_949:
	ldr r12, =1032
	add r12, sp, r12
	vldr s12, [r12]
	vmul.f32 s12, s12, s24
	ldr r12, =1032
	add r12, sp, r12
	vstr s12, [r12]
.Lgk164_950:
	ldr r12, =1032
	add r12, sp, r12
	vldr s12, [r12]
	vadd.f32 s8, s8, s12
.Lgk164_951:
	add r12, sp, #1040
	vldr s12, [r12]
	vmov.f32 s4, s12
.Lgk164_952:
	vmul.f32 s4, s4, s0
.Lgk164_953:
	vmul.f32 s4, s4, s28
.Lgk164_954:
	vadd.f32 s8, s8, s4
.Lgk164_955:
.Lgk164_956:
	vldr s12, [sp, #1000]
	vmov.f32 s4, s12
.Lgk164_957:
	vmul.f32 s4, s4, s20
.Lgk164_958:
	vmul.f32 s4, s4, s28
.Lgk164_959:
.Lgk164_960:
	add r12, sp, #1040
	vldr s12, [r12]
	vmov.f32 s20, s12
.Lgk164_961:
	vmul.f32 s20, s20, s16
.Lgk164_962:
	vmul.f32 s20, s20, s24
.Lgk164_963:
	vadd.f32 s4, s4, s20
.Lgk164_964:
	add r12, sp, #1024
	vldr s12, [r12]
	vmov.f32 s16, s12
.Lgk164_965:
	vmul.f32 s16, s16, s0
.Lgk164_966:
	vldr s12, [sp, #1016]
	vmul.f32 s16, s16, s12
.Lgk164_967:
	vadd.f32 s4, s4, s16
.Lgk164_968:
	vsub.f32 s8, s8, s4
.Lgk164_969:
	ldr r12, =gk_static_153
	vldr s4, [r12]
.Lgk164_970:
	vldr s12, [sp, #24]
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk164_974
.Lgk164_971:
.Lgk164_972:
	vldr s12, [sp, #24]
	vdiv.f32 s8, s8, s12
.Lgk164_973:
	b .Lgk164_983
.Lgk164_974:
	ldr r3, =0x7f7fffff
.Lgk164_975:
	ldr r2, =0x80000000
.Lgk164_976:
	vmov r1, s8
.Lgk164_977:
	and r1, r1, r2
.Lgk164_978:
	eor r3, r3, r1
.Lgk164_979:
	vldr s12, [sp, #24]
	vmov r1, s12
.Lgk164_980:
	and r1, r1, r2
.Lgk164_981:
	eor r3, r3, r1
.Lgk164_982:
	vmov s8, r3
.Lgk164_983:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #60
	vstr s8, [r12]
.Lgk164_984:
.Lgk164_985:
.Lgk164_986:
	ldr r0, [sp, #8]
.Lgk164_987:
.Lgk164_988:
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
.Lgk165_0:
.Lgk165_1:
.Lgk165_2:
	ldr r3, =0x20
.Lgk165_3:
	add r3, r3, r0
.Lgk165_4:
.Lgk165_5:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk165_6:
	add r12, r10, r3
	vldr s12, [r12]
.Lgk165_7:
	add r12, r10, r3
	add r12, r12, #8
	vldr s8, [r12]
.Lgk165_8:
	vmov r0, s12
.Lgk165_9:
	vmov r1, s8
.Lgk165_10:
.Lgk165_11:
	add r12, r10, r2
	blx r12
.Lgk165_12:
.Lgk165_13:
.Lgk165_14:
.Lgk165_15:
.Lgk165_16:
	pop {pc}
	.size gkfn_matrix_y_angle, .-gkfn_matrix_y_angle
	.ltorg

	.global gkfn__x28method_x20transform_vectors_bang_x20matrix_x29
	.type gkfn__x28method_x20transform_vectors_bang_x20matrix_x29, %function
gkfn__x28method_x20transform_vectors_bang_x20matrix_x29:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
	vpush {d12, d13}
	vpush {d14, d15}
	sub sp, sp, #96
.Lgk166_0:
.Lgk166_1:
.Lgk166_2:
	str r1, [sp, #16]
.Lgk166_3:
	str r2, [sp, #24]
.Lgk166_4:
	str r3, [sp, #32]
.Lgk166_5:
	ldr r12, =0xc560
	add r12, r12, r10
	vldmia r12, {s12-s15}
	add r12, sp, #48
	vstmia r12, {s12-s15}
.Lgk166_6:
	ldr r2, =0x0
.Lgk166_7:
	ldr r3, [sp, #32]
	cmp r3, r2
	ble .Lgk166_106
.Lgk166_8:
	add r12, r10, r0
	vldmia r12, {s12-s15}
	add r12, sp, #80
	vstmia r12, {s12-s15}
.Lgk166_9:
	add r12, r10, r0
	add r12, r12, #16
	vldmia r12, {s4-s7}
.Lgk166_10:
	add r12, r10, r0
	add r12, r12, #32
	vldmia r12, {s0-s3}
.Lgk166_11:
	add r12, r10, r0
	add r12, r12, #48
	vldmia r12, {s16-s19}
.Lgk166_12:
	ldr r2, [sp, #24]
	add r12, r10, r2
	vldmia r12, {s20-s23}
.Lgk166_13:
	ldr r2, [sp, #24]
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s24-s27}
.Lgk166_14:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s28, s15
	vmov.f32 s29, s15
	vmov.f32 s30, s15
	vmov.f32 s31, s15
.Lgk166_15:
	vmul.f32 s12, s16, s28
	vmul.f32 s13, s17, s29
	vmul.f32 s14, s18, s30
	vmul.f32 s15, s19, s31
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_16:
	ldr r2, [sp, #24]
	add r12, r10, r2
	add r12, r12, #32
	vldmia r12, {s28-s31}
.Lgk166_17:
	vmov.f32 s12, s20
	vmov.f32 s13, s20
	vmov.f32 s14, s20
	vmov.f32 s15, s20
	vstmia sp, {s12-s15}
.Lgk166_18:
	add r12, sp, #80
	vldmia r12, {s8-s11}
	vldmia sp, {s12-s15}
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
	vstmia sp, {s12-s15}
.Lgk166_19:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vldmia sp, {s8-s11}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_20:
	ldr r2, [sp, #24]
	add r12, r10, r2
	add r12, r12, #48
	vldmia r12, {s12-s15}
	vstmia sp, {s12-s15}
.Lgk166_21:
	vmov.f32 s8, s21
	vmov.f32 s9, s21
	vmov.f32 s10, s21
	vmov.f32 s11, s21
.Lgk166_22:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk166_23:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_24:
	ldr r3, =0x40
.Lgk166_25:
.Lgk166_26:
	ldr r2, [sp, #24]
.Lgk166_27:
	add r3, r3, r2
.Lgk166_28:
	mov r2, r3
.Lgk166_29:
	str r2, [sp, #24]
.Lgk166_30:
	vmov.f32 s8, s22
	vmov.f32 s9, s22
	vmov.f32 s10, s22
	vmov.f32 s11, s22
.Lgk166_31:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk166_32:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk166_33:
	vmov.f32 s20, s8
	vmov.f32 s21, s9
	vmov.f32 s22, s10
.Lgk166_34:
	ldr r3, [sp, #32]
.Lgk166_35:
	ldr r2, =0x1
.Lgk166_36:
	sub r3, r3, r2
.Lgk166_37:
.Lgk166_38:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk166_39:
	vmul.f32 s12, s16, s8
	vmul.f32 s13, s17, s9
	vmul.f32 s14, s18, s10
	vmul.f32 s15, s19, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_40:
	vmov.f32 s8, s24
	vmov.f32 s9, s24
	vmov.f32 s10, s24
	vmov.f32 s11, s24
.Lgk166_41:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk166_42:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_43:
	vmov.f32 s8, s25
	vmov.f32 s9, s25
	vmov.f32 s10, s25
	vmov.f32 s11, s25
.Lgk166_44:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk166_45:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_46:
	vmov.f32 s8, s26
	vmov.f32 s9, s26
	vmov.f32 s10, s26
	vmov.f32 s11, s26
.Lgk166_47:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk166_48:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk166_49:
	vmov.f32 s24, s8
	vmov.f32 s25, s9
	vmov.f32 s26, s10
.Lgk166_50:
	ldr r1, [sp, #16]
	add r12, r10, r1
	vstmia r12, {s20-s23}
.Lgk166_51:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk166_52:
	vmul.f32 s12, s16, s8
	vmul.f32 s13, s17, s9
	vmul.f32 s14, s18, s10
	vmul.f32 s15, s19, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_53:
	ldr r2, =0x0
.Lgk166_54:
	cmp r3, r2
	beq .Lgk166_106
.Lgk166_55:
	vmov.f32 s8, s28
	vmov.f32 s9, s28
	vmov.f32 s10, s28
	vmov.f32 s11, s28
.Lgk166_56:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk166_57:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_58:
.Lgk166_59:
	ldr r2, =0xffffffff
.Lgk166_60:
	add r3, r3, r2
.Lgk166_61:
.Lgk166_62:
	vmov.f32 s8, s29
	vmov.f32 s9, s29
	vmov.f32 s10, s29
	vmov.f32 s11, s29
.Lgk166_63:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk166_64:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_65:
	ldr r2, [sp, #24]
	add r12, r10, r2
	vldmia r12, {s20-s23}
.Lgk166_66:
	vmov.f32 s8, s30
	vmov.f32 s9, s30
	vmov.f32 s10, s30
	vmov.f32 s11, s30
.Lgk166_67:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk166_68:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk166_69:
	vmov.f32 s28, s8
	vmov.f32 s29, s9
	vmov.f32 s30, s10
.Lgk166_70:
	ldr r1, [sp, #16]
	add r12, r10, r1
	add r12, r12, #16
	vstmia r12, {s24-s27}
.Lgk166_71:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk166_72:
	vmul.f32 s12, s16, s8
	vmul.f32 s13, s17, s9
	vmul.f32 s14, s18, s10
	vmul.f32 s15, s19, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_73:
	ldr r2, =0x0
.Lgk166_74:
	cmp r3, r2
	beq .Lgk166_106
.Lgk166_75:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s12
	vmov.f32 s9, s12
	vmov.f32 s10, s12
	vmov.f32 s11, s12
.Lgk166_76:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk166_77:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_78:
.Lgk166_79:
	ldr r2, =0xffffffff
.Lgk166_80:
	add r3, r3, r2
.Lgk166_81:
.Lgk166_82:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk166_83:
	vmul.f32 s8, s4, s8
	vmul.f32 s9, s5, s9
	vmul.f32 s10, s6, s10
	vmul.f32 s11, s7, s11
.Lgk166_84:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk166_85:
	ldr r2, [sp, #24]
	add r12, r10, r2
	add r12, r12, #16
	vldmia r12, {s24-s27}
.Lgk166_86:
	vldmia sp, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk166_87:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk166_88:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk166_89:
	vldmia sp, {s12-s15}
	vmov.f32 s12, s8
	vmov.f32 s13, s9
	vmov.f32 s14, s10
	vstmia sp, {s12-s15}
.Lgk166_90:
	ldr r1, [sp, #16]
	add r12, r10, r1
	add r12, r12, #32
	vstmia r12, {s28-s31}
.Lgk166_91:
	ldr r2, =0x40
.Lgk166_92:
.Lgk166_93:
	ldr r1, [sp, #16]
.Lgk166_94:
	add r2, r2, r1
.Lgk166_95:
	mov r1, r2
.Lgk166_96:
	str r1, [sp, #16]
.Lgk166_97:
	ldr r2, =0x0
.Lgk166_98:
	cmp r3, r2
	beq .Lgk166_106
.Lgk166_99:
.Lgk166_100:
	ldr r2, =0x1
.Lgk166_101:
	sub r3, r3, r2
.Lgk166_102:
	str r3, [sp, #32]
.Lgk166_103:
	ldr r1, [sp, #16]
	vldmia sp, {s12-s15}
	add r12, r10, r1
	add r12, r12, #-16
	vstmia r12, {s12-s15}
.Lgk166_104:
	ldr r2, =0x0
.Lgk166_105:
	ldr r3, [sp, #32]
	cmp r3, r2
	bne .Lgk166_14
.Lgk166_106:
.Lgk166_107:
	add sp, sp, #96
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn__x28method_x20transform_vectors_bang_x20matrix_x29, .-gkfn__x28method_x20transform_vectors_bang_x20matrix_x29
	.ltorg

	.global gkfn__x28method_x20inspect_x20quaternion_x29
	.type gkfn__x28method_x20inspect_x20quaternion_x29, %function
gkfn__x28method_x20inspect_x20quaternion_x29:
	push {r4, r5, r6, r8, lr}
	vpush {d8, d9}
.Lgk167_0:
.Lgk167_1:
	mov r6, r0
.Lgk167_2:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk167_3:
	add r0, r11, #8
.Lgk167_4:
	ldr r1, =0xc570
.Lgk167_5:
.Lgk167_6:
.Lgk167_7:
	mov r2, r6
.Lgk167_8:
.Lgk167_9:
	add r12, r10, r3
	blx r12
.Lgk167_10:
.Lgk167_11:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk167_12:
	add r0, r11, #8
.Lgk167_13:
	ldr r1, =0xc590
.Lgk167_14:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk167_15:
	add r12, r10, r6
	add r12, r12, #4
	vldr s8, [r12]
.Lgk167_16:
	add r12, r10, r6
	add r12, r12, #8
	vldr s4, [r12]
.Lgk167_17:
	add r12, r10, r6
	add r12, r12, #12
	vldr s0, [r12]
.Lgk167_18:
.Lgk167_19:
.Lgk167_20:
	vmov r2, s12
.Lgk167_21:
	vmov r3, s8
.Lgk167_22:
	vmov r4, s4
.Lgk167_23:
	vmov r5, s0
.Lgk167_24:
.Lgk167_25:
	add r12, r10, r8
	blx r12
.Lgk167_26:
.Lgk167_27:
	ldr r12, =gk_static_154
	vldr s12, [r12]
.Lgk167_28:
	add r12, r10, r6
	vldr s8, [r12]
.Lgk167_29:
.Lgk167_30:
	add r12, r10, r6
	vldr s4, [r12]
.Lgk167_31:
	vmul.f32 s8, s8, s4
.Lgk167_32:
.Lgk167_33:
	add r12, r10, r6
	add r12, r12, #4
	vldr s4, [r12]
.Lgk167_34:
.Lgk167_35:
	add r12, r10, r6
	add r12, r12, #4
	vldr s0, [r12]
.Lgk167_36:
	vmul.f32 s4, s4, s0
.Lgk167_37:
	vadd.f32 s8, s8, s4
.Lgk167_38:
	add r12, r10, r6
	add r12, r12, #8
	vldr s4, [r12]
.Lgk167_39:
.Lgk167_40:
	add r12, r10, r6
	add r12, r12, #8
	vldr s0, [r12]
.Lgk167_41:
	vmul.f32 s4, s4, s0
.Lgk167_42:
	vadd.f32 s8, s8, s4
.Lgk167_43:
	ldr r3, =0x0
.Lgk167_44:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk167_45:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk167_65
.Lgk167_46:
	add r12, r10, r6
	vldr s8, [r12]
.Lgk167_47:
.Lgk167_48:
	add r12, r10, r6
	vldr s4, [r12]
.Lgk167_49:
	vmul.f32 s8, s8, s4
.Lgk167_50:
.Lgk167_51:
	add r12, r10, r6
	add r12, r12, #4
	vldr s4, [r12]
.Lgk167_52:
.Lgk167_53:
	add r12, r10, r6
	add r12, r12, #4
	vldr s0, [r12]
.Lgk167_54:
	vmul.f32 s4, s4, s0
.Lgk167_55:
	vadd.f32 s8, s8, s4
.Lgk167_56:
	add r12, r10, r6
	add r12, r12, #8
	vldr s4, [r12]
.Lgk167_57:
.Lgk167_58:
	add r12, r10, r6
	add r12, r12, #8
	vldr s0, [r12]
.Lgk167_59:
	vmul.f32 s4, s4, s0
.Lgk167_60:
	vadd.f32 s8, s8, s4
.Lgk167_61:
	ldr r12, =gk_static_155
	vldr s4, [r12]
.Lgk167_62:
	vsub.f32 s4, s4, s8
.Lgk167_63:
	vmov r3, s4
.Lgk167_64:
	b .Lgk167_81
.Lgk167_65:
	add r12, r10, r6
	vldr s8, [r12]
.Lgk167_66:
.Lgk167_67:
	add r12, r10, r6
	vldr s4, [r12]
.Lgk167_68:
	vmul.f32 s8, s8, s4
.Lgk167_69:
.Lgk167_70:
	add r12, r10, r6
	add r12, r12, #4
	vldr s4, [r12]
.Lgk167_71:
.Lgk167_72:
	add r12, r10, r6
	add r12, r12, #4
	vldr s0, [r12]
.Lgk167_73:
	vmul.f32 s4, s4, s0
.Lgk167_74:
	vadd.f32 s8, s8, s4
.Lgk167_75:
	add r12, r10, r6
	add r12, r12, #8
	vldr s4, [r12]
.Lgk167_76:
.Lgk167_77:
	add r12, r10, r6
	add r12, r12, #8
	vldr s0, [r12]
.Lgk167_78:
	vmul.f32 s4, s4, s0
.Lgk167_79:
	vadd.f32 s8, s8, s4
.Lgk167_80:
	vmov r3, s8
.Lgk167_81:
	vmov s8, r3
.Lgk167_82:
	vsqrt.f32 s8, s8
.Lgk167_83:
	ldr r12, =gk_static_156
	vldr s4, [r12]
.Lgk167_84:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk167_88
.Lgk167_85:
.Lgk167_86:
	vdiv.f32 s12, s12, s8
.Lgk167_87:
	b .Lgk167_97
.Lgk167_88:
	ldr r3, =0x7f7fffff
.Lgk167_89:
	ldr r2, =0x80000000
.Lgk167_90:
	vmov r1, s12
.Lgk167_91:
	and r1, r1, r2
.Lgk167_92:
	eor r3, r3, r1
.Lgk167_93:
	vmov r1, s8
.Lgk167_94:
	and r1, r1, r2
.Lgk167_95:
	eor r3, r3, r1
.Lgk167_96:
	vmov s12, r3
.Lgk167_97:
.Lgk167_98:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk167_99:
	add r0, r11, #8
.Lgk167_100:
	ldr r1, =0xc5b0
.Lgk167_101:
	vmov.f32 s8, s12
.Lgk167_102:
	add r12, r10, r6
	vldr s4, [r12]
.Lgk167_103:
	vmul.f32 s8, s8, s4
.Lgk167_104:
	vmov.f32 s4, s12
.Lgk167_105:
	add r12, r10, r6
	add r12, r12, #4
	vldr s0, [r12]
.Lgk167_106:
	vmul.f32 s4, s4, s0
.Lgk167_107:
.Lgk167_108:
	add r12, r10, r6
	add r12, r12, #8
	vldr s0, [r12]
.Lgk167_109:
	vmul.f32 s12, s12, s0
.Lgk167_110:
.Lgk167_111:
.Lgk167_112:
	vmov r2, s8
.Lgk167_113:
	vmov r3, s4
.Lgk167_114:
	vmov r4, s12
.Lgk167_115:
.Lgk167_116:
	add r12, r10, r8
	blx r12
.Lgk167_117:
.Lgk167_118:
.Lgk167_119:
	ldr r12, =gk_static_157
	vldr s16, [r12]
.Lgk167_120:
.Lgk167_121:
	ldr r12, =__gk_symoff_acos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk167_122:
	add r12, r10, r6
	add r12, r12, #12
	vldr s12, [r12]
.Lgk167_123:
	vmov r0, s12
.Lgk167_124:
.Lgk167_125:
	add r12, r10, r3
	blx r12
.Lgk167_126:
.Lgk167_127:
	vmov s12, r0
.Lgk167_128:
	vmul.f32 s16, s16, s12
.Lgk167_129:
.Lgk167_130:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk167_131:
	add r0, r11, #8
.Lgk167_132:
	ldr r1, =0xc5d0
.Lgk167_133:
.Lgk167_134:
.Lgk167_135:
	vmov r2, s16
.Lgk167_136:
.Lgk167_137:
	add r12, r10, r3
	blx r12
.Lgk167_138:
.Lgk167_139:
.Lgk167_140:
	mov r0, r6
.Lgk167_141:
.Lgk167_142:
	vpop {d8, d9}
	pop {r4, r5, r6, r8, pc}
	.size gkfn__x28method_x20inspect_x20quaternion_x29, .-gkfn__x28method_x20inspect_x20quaternion_x29
	.ltorg

	.global gkfn_quaternion_axis_angle_bang
	.type gkfn_quaternion_axis_angle_bang, %function
gkfn_quaternion_axis_angle_bang:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk168_0:
.Lgk168_1:
	mov r5, r0
.Lgk168_2:
	mov r8, r1
.Lgk168_3:
	mov r7, r2
.Lgk168_4:
	mov r6, r3
.Lgk168_5:
.Lgk168_6:
	ldr r12, =gk_static_158
	vldr s20, [r12]
.Lgk168_7:
.Lgk168_8:
	vmov s12, r4
.Lgk168_9:
	vmul.f32 s20, s20, s12
.Lgk168_10:
.Lgk168_11:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk168_12:
	vmov r0, s20
.Lgk168_13:
.Lgk168_14:
	add r12, r10, r3
	blx r12
.Lgk168_15:
.Lgk168_16:
	vmov s16, r0
.Lgk168_17:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk168_18:
	vmov r0, s20
.Lgk168_19:
.Lgk168_20:
	add r12, r10, r3
	blx r12
.Lgk168_21:
.Lgk168_22:
	vmov s12, r0
.Lgk168_23:
	vmov s8, r8
.Lgk168_24:
.Lgk168_25:
	vmul.f32 s8, s8, s16
.Lgk168_26:
	add r12, r10, r5
	vstr s8, [r12]
.Lgk168_27:
	vmov s8, r7
.Lgk168_28:
.Lgk168_29:
	vmul.f32 s8, s8, s16
.Lgk168_30:
	add r12, r10, r5
	add r12, r12, #4
	vstr s8, [r12]
.Lgk168_31:
	vmov s8, r6
.Lgk168_32:
.Lgk168_33:
	vmul.f32 s8, s8, s16
.Lgk168_34:
	add r12, r10, r5
	add r12, r12, #8
	vstr s8, [r12]
.Lgk168_35:
	add r12, r10, r5
	add r12, r12, #12
	vstr s12, [r12]
.Lgk168_36:
.Lgk168_37:
.Lgk168_38:
.Lgk168_39:
	mov r0, r5
.Lgk168_40:
.Lgk168_41:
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
.Lgk169_0:
.Lgk169_1:
	mov r4, r0
.Lgk169_2:
	mov r5, r1
.Lgk169_3:
.Lgk169_4:
	ldr r12, =gk_static_159
	vldr s20, [r12]
.Lgk169_5:
.Lgk169_6:
	vmov s12, r2
.Lgk169_7:
	vmul.f32 s20, s20, s12
.Lgk169_8:
.Lgk169_9:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk169_10:
	vmov r0, s20
.Lgk169_11:
.Lgk169_12:
	add r12, r10, r3
	blx r12
.Lgk169_13:
.Lgk169_14:
	vmov s16, r0
.Lgk169_15:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk169_16:
	vmov r0, s20
.Lgk169_17:
.Lgk169_18:
	add r12, r10, r3
	blx r12
.Lgk169_19:
.Lgk169_20:
	vmov s12, r0
.Lgk169_21:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk169_22:
.Lgk169_23:
	vmul.f32 s8, s8, s16
.Lgk169_24:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk169_25:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk169_26:
.Lgk169_27:
	vmul.f32 s8, s8, s16
.Lgk169_28:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk169_29:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk169_30:
.Lgk169_31:
	vmul.f32 s8, s8, s16
.Lgk169_32:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk169_33:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk169_34:
.Lgk169_35:
.Lgk169_36:
.Lgk169_37:
	mov r0, r4
.Lgk169_38:
.Lgk169_39:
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
.Lgk170_0:
.Lgk170_1:
	mov r4, r0
.Lgk170_2:
	mov r5, r1
.Lgk170_3:
	ldr r12, =gk_static_160
	vldr s12, [r12]
.Lgk170_4:
.Lgk170_5:
	ldr r12, =gk_static_161
	vldr s8, [r12]
.Lgk170_6:
.Lgk170_7:
	add r12, r10, r5
	add r12, r12, #12
	vldr s4, [r12]
.Lgk170_8:
.Lgk170_9:
	vmov.f32 s0, s8
.Lgk170_10:
	vmov.f32 s16, s4
.Lgk170_11:
	vmul.f32 s16, s16, s4
.Lgk170_12:
	vsub.f32 s0, s0, s16
.Lgk170_13:
	ldr r3, =0x0
.Lgk170_14:
	vmov s16, r3
	vcvt.f32.s32 s16, s16
.Lgk170_15:
	vcmp.f32 s0, s16
	vmrs apsr_nzcv, fpscr
	bge .Lgk170_24
.Lgk170_16:
.Lgk170_17:
	vmov.f32 s0, s4
.Lgk170_18:
	vmul.f32 s0, s0, s4
.Lgk170_19:
	vsub.f32 s8, s8, s0
.Lgk170_20:
	ldr r12, =gk_static_162
	vldr s4, [r12]
.Lgk170_21:
	vsub.f32 s4, s4, s8
.Lgk170_22:
	vmov r3, s4
.Lgk170_23:
	b .Lgk170_29
.Lgk170_24:
.Lgk170_25:
	vmov.f32 s0, s4
.Lgk170_26:
	vmul.f32 s0, s0, s4
.Lgk170_27:
	vsub.f32 s8, s8, s0
.Lgk170_28:
	vmov r3, s8
.Lgk170_29:
	vmov s8, r3
.Lgk170_30:
	vsqrt.f32 s8, s8
.Lgk170_31:
	ldr r12, =gk_static_163
	vldr s4, [r12]
.Lgk170_32:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk170_36
.Lgk170_33:
	vmov.f32 s16, s12
.Lgk170_34:
	vdiv.f32 s16, s16, s8
.Lgk170_35:
	b .Lgk170_45
.Lgk170_36:
	ldr r3, =0x7f7fffff
.Lgk170_37:
	ldr r2, =0x80000000
.Lgk170_38:
	vmov r1, s12
.Lgk170_39:
	and r1, r1, r2
.Lgk170_40:
	eor r3, r3, r1
.Lgk170_41:
	vmov r1, s8
.Lgk170_42:
	and r1, r1, r2
.Lgk170_43:
	eor r3, r3, r1
.Lgk170_44:
	vmov s16, r3
.Lgk170_45:
.Lgk170_46:
	ldr r12, =gk_static_164
	vldr s20, [r12]
.Lgk170_47:
.Lgk170_48:
	ldr r12, =__gk_symoff_acos_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk170_49:
	add r12, r10, r5
	add r12, r12, #12
	vldr s12, [r12]
.Lgk170_50:
	vmov r0, s12
.Lgk170_51:
.Lgk170_52:
	add r12, r10, r3
	blx r12
.Lgk170_53:
.Lgk170_54:
	vmov s12, r0
.Lgk170_55:
	vmul.f32 s20, s20, s12
.Lgk170_56:
.Lgk170_57:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk170_58:
.Lgk170_59:
	vmul.f32 s12, s12, s16
.Lgk170_60:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk170_61:
	add r12, r10, r5
	add r12, r12, #4
	vldr s12, [r12]
.Lgk170_62:
.Lgk170_63:
	vmul.f32 s12, s12, s16
.Lgk170_64:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk170_65:
	add r12, r10, r5
	add r12, r12, #8
	vldr s12, [r12]
.Lgk170_66:
.Lgk170_67:
	vmul.f32 s12, s12, s16
.Lgk170_68:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk170_69:
	add r12, r10, r4
	add r12, r12, #12
	vstr s20, [r12]
.Lgk170_70:
.Lgk170_71:
.Lgk170_72:
.Lgk170_73:
.Lgk170_74:
.Lgk170_75:
	mov r0, r4
.Lgk170_76:
.Lgk170_77:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, pc}
	.size gkfn_vector_angle_lt_quaternion_bang, .-gkfn_vector_angle_lt_quaternion_bang
	.ltorg

	.global gkfn_quaternion_zero_bang
	.type gkfn_quaternion_zero_bang, %function
gkfn_quaternion_zero_bang:
	push {lr}
.Lgk171_0:
.Lgk171_1:
.Lgk171_2:
	ldr r3, =0x0
.Lgk171_3:
.Lgk171_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk171_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk171_6:
.Lgk171_7:
.Lgk171_8:
	pop {pc}
	.size gkfn_quaternion_zero_bang, .-gkfn_quaternion_zero_bang
	.ltorg

	.global gkfn_quaternion_identity_bang
	.type gkfn_quaternion_identity_bang, %function
gkfn_quaternion_identity_bang:
	push {lr}
.Lgk172_0:
.Lgk172_1:
.Lgk172_2:
	ldr r3, =0x0
.Lgk172_3:
.Lgk172_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk172_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk172_6:
	ldr r12, =gk_static_165
	vldr s12, [r12]
.Lgk172_7:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk172_8:
.Lgk172_9:
.Lgk172_10:
	pop {pc}
	.size gkfn_quaternion_identity_bang, .-gkfn_quaternion_identity_bang
	.ltorg

	.global gkfn_quaternion_i_bang
	.type gkfn_quaternion_i_bang, %function
gkfn_quaternion_i_bang:
	push {lr}
.Lgk173_0:
.Lgk173_1:
.Lgk173_2:
	ldr r3, =0x0
.Lgk173_3:
.Lgk173_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk173_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk173_6:
	ldr r12, =gk_static_166
	vldr s12, [r12]
.Lgk173_7:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk173_8:
.Lgk173_9:
.Lgk173_10:
	pop {pc}
	.size gkfn_quaternion_i_bang, .-gkfn_quaternion_i_bang
	.ltorg

	.global gkfn_quaternion_j_bang
	.type gkfn_quaternion_j_bang, %function
gkfn_quaternion_j_bang:
	push {lr}
.Lgk174_0:
.Lgk174_1:
.Lgk174_2:
	ldr r3, =0x0
.Lgk174_3:
.Lgk174_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk174_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk174_6:
	ldr r12, =gk_static_167
	vldr s12, [r12]
.Lgk174_7:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk174_8:
.Lgk174_9:
.Lgk174_10:
	pop {pc}
	.size gkfn_quaternion_j_bang, .-gkfn_quaternion_j_bang
	.ltorg

	.global gkfn_quaternion_k_bang
	.type gkfn_quaternion_k_bang, %function
gkfn_quaternion_k_bang:
	push {lr}
.Lgk175_0:
.Lgk175_1:
.Lgk175_2:
	ldr r3, =0x0
.Lgk175_3:
.Lgk175_4:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk175_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk175_6:
	ldr r12, =gk_static_168
	vldr s12, [r12]
.Lgk175_7:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk175_8:
.Lgk175_9:
.Lgk175_10:
	pop {pc}
	.size gkfn_quaternion_k_bang, .-gkfn_quaternion_k_bang
	.ltorg

	.global gkfn_quaternion_copy_bang
	.type gkfn_quaternion_copy_bang, %function
gkfn_quaternion_copy_bang:
	push {lr}
.Lgk176_0:
.Lgk176_1:
.Lgk176_2:
.Lgk176_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk176_4:
.Lgk176_5:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk176_6:
.Lgk176_7:
.Lgk176_8:
	pop {pc}
	.size gkfn_quaternion_copy_bang, .-gkfn_quaternion_copy_bang
	.ltorg

	.global gkfn_quaternion_set_bang
	.type gkfn_quaternion_set_bang, %function
gkfn_quaternion_set_bang:
	push {r4, lr}
.Lgk177_0:
.Lgk177_1:
.Lgk177_2:
.Lgk177_3:
.Lgk177_4:
.Lgk177_5:
.Lgk177_6:
	str r1, [r10, r0]
.Lgk177_7:
	add r12, r10, r0
	str r2, [r12, #4]
.Lgk177_8:
	add r12, r10, r0
	str r3, [r12, #8]
.Lgk177_9:
	add r12, r10, r0
	str r4, [r12, #12]
.Lgk177_10:
.Lgk177_11:
.Lgk177_12:
	pop {r4, pc}
	.size gkfn_quaternion_set_bang, .-gkfn_quaternion_set_bang
	.ltorg

	.global gkfn_quaternion_plus_bang
	.type gkfn_quaternion_plus_bang, %function
gkfn_quaternion_plus_bang:
	push {lr}
.Lgk178_0:
.Lgk178_1:
.Lgk178_2:
.Lgk178_3:
.Lgk178_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk178_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk178_6:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk178_7:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk178_8:
.Lgk178_9:
.Lgk178_10:
	pop {pc}
	.size gkfn_quaternion_plus_bang, .-gkfn_quaternion_plus_bang
	.ltorg

	.global gkfn_quaternion__bang
	.type gkfn_quaternion__bang, %function
gkfn_quaternion__bang:
	push {lr}
.Lgk179_0:
.Lgk179_1:
.Lgk179_2:
.Lgk179_3:
.Lgk179_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk179_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk179_6:
	vsub.f32 s12, s12, s8
	vsub.f32 s13, s13, s9
	vsub.f32 s14, s14, s10
	vsub.f32 s15, s15, s11
.Lgk179_7:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk179_8:
.Lgk179_9:
.Lgk179_10:
	pop {pc}
	.size gkfn_quaternion__bang, .-gkfn_quaternion__bang
	.ltorg

	.global gkfn_quaternion_negate_bang
	.type gkfn_quaternion_negate_bang, %function
gkfn_quaternion_negate_bang:
	push {lr}
.Lgk180_0:
.Lgk180_1:
.Lgk180_2:
.Lgk180_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk180_4:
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
.Lgk180_5:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk180_6:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk180_7:
.Lgk180_8:
.Lgk180_9:
	pop {pc}
	.size gkfn_quaternion_negate_bang, .-gkfn_quaternion_negate_bang
	.ltorg

	.global gkfn_quaternion_conjugate_bang
	.type gkfn_quaternion_conjugate_bang, %function
gkfn_quaternion_conjugate_bang:
	push {lr}
.Lgk181_0:
.Lgk181_1:
.Lgk181_2:
.Lgk181_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk181_4:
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
.Lgk181_5:
	vsub.f32 s4, s8, s12
	vsub.f32 s5, s9, s13
	vsub.f32 s6, s10, s14
	vsub.f32 s7, s11, s15
.Lgk181_6:
	vmov.f32 s8, s4
	vmov.f32 s9, s5
	vmov.f32 s10, s6
.Lgk181_7:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk181_8:
	vmov.f32 s11, s15
.Lgk181_9:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk181_10:
.Lgk181_11:
.Lgk181_12:
	pop {pc}
	.size gkfn_quaternion_conjugate_bang, .-gkfn_quaternion_conjugate_bang
	.ltorg

	.global gkfn_quaternion_float_star_bang
	.type gkfn_quaternion_float_star_bang, %function
gkfn_quaternion_float_star_bang:
	push {lr}
.Lgk182_0:
.Lgk182_1:
.Lgk182_2:
.Lgk182_3:
.Lgk182_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk182_5:
	vmov s8, r2
	mov r12, #0
	vmov s9, r12
	vmov s10, r12
	vmov s11, r12
.Lgk182_6:
	vmov.f32 s8, s8
	vmov.f32 s9, s8
	vmov.f32 s10, s8
	vmov.f32 s11, s8
.Lgk182_7:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk182_8:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk182_9:
.Lgk182_10:
.Lgk182_11:
	pop {pc}
	.size gkfn_quaternion_float_star_bang, .-gkfn_quaternion_float_star_bang
	.ltorg

	.global gkfn_quaternion_float_sl_bang
	.type gkfn_quaternion_float_sl_bang, %function
gkfn_quaternion_float_sl_bang:
	push {r4, lr}
.Lgk183_0:
.Lgk183_1:
	mov r4, r0
.Lgk183_2:
.Lgk183_3:
.Lgk183_4:
	ldr r12, =gk_static_169
	vldr s12, [r12]
.Lgk183_5:
	vmov s8, r2
.Lgk183_6:
	ldr r12, =gk_static_170
	vldr s4, [r12]
.Lgk183_7:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk183_11
.Lgk183_8:
.Lgk183_9:
	vdiv.f32 s12, s12, s8
.Lgk183_10:
	b .Lgk183_20
.Lgk183_11:
	ldr r3, =0x7f7fffff
.Lgk183_12:
	ldr r2, =0x80000000
.Lgk183_13:
	vmov r0, s12
.Lgk183_14:
	and r0, r0, r2
.Lgk183_15:
	eor r3, r3, r0
.Lgk183_16:
	vmov r0, s8
.Lgk183_17:
	and r0, r0, r2
.Lgk183_18:
	eor r3, r3, r0
.Lgk183_19:
	vmov s12, r3
.Lgk183_20:
.Lgk183_21:
	ldr r12, =__gk_symoff_quaternion_float_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk183_22:
	mov r0, r4
.Lgk183_23:
.Lgk183_24:
	vmov r2, s12
.Lgk183_25:
.Lgk183_26:
	add r12, r10, r3
	blx r12
.Lgk183_27:
.Lgk183_28:
.Lgk183_29:
	mov r0, r4
.Lgk183_30:
.Lgk183_31:
	pop {r4, pc}
	.size gkfn_quaternion_float_sl_bang, .-gkfn_quaternion_float_sl_bang
	.ltorg

	.global gkfn_quaternion_norm2
	.type gkfn_quaternion_norm2, %function
gkfn_quaternion_norm2:
	push {lr}
.Lgk184_0:
.Lgk184_1:
.Lgk184_2:
	ldr r12, =0xc5f0
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk184_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk184_4:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk184_5:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk184_6:
	vadd.f32 s0, s4, s0
	vadd.f32 s1, s5, s1
	vadd.f32 s2, s6, s2
	vadd.f32 s3, s7, s3
.Lgk184_7:
	vmov.f32 s15, s3
.Lgk184_8:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk184_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk184_10:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk184_11:
	vmov.f32 s15, s3
.Lgk184_12:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk184_13:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk184_14:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk184_15:
	vmov.f32 s7, s3
.Lgk184_16:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk184_17:
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk184_18:
	vmov.f32 s12, s4
.Lgk184_19:
	vmov r0, s12
.Lgk184_20:
.Lgk184_21:
.Lgk184_22:
	pop {pc}
	.size gkfn_quaternion_norm2, .-gkfn_quaternion_norm2
	.ltorg

	.global gkfn_quaternion_norm
	.type gkfn_quaternion_norm, %function
gkfn_quaternion_norm:
	push {lr}
.Lgk185_0:
.Lgk185_1:
.Lgk185_2:
	ldr r12, =0xc600
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk185_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk185_4:
	vmul.f32 s4, s4, s4
	vmul.f32 s5, s5, s5
	vmul.f32 s6, s6, s6
	vmul.f32 s7, s7, s7
.Lgk185_5:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk185_6:
	vadd.f32 s0, s4, s0
	vadd.f32 s1, s5, s1
	vadd.f32 s2, s6, s2
	vadd.f32 s3, s7, s3
.Lgk185_7:
	vmov.f32 s15, s3
.Lgk185_8:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk185_9:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk185_10:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk185_11:
	vmov.f32 s15, s3
.Lgk185_12:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk185_13:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk185_14:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk185_15:
	vmov.f32 s7, s3
.Lgk185_16:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk185_17:
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk185_18:
	vmov.f32 s12, s4
.Lgk185_19:
	ldr r3, =0x0
.Lgk185_20:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk185_21:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk185_26
.Lgk185_22:
	ldr r12, =gk_static_171
	vldr s8, [r12]
.Lgk185_23:
	vsub.f32 s8, s8, s12
.Lgk185_24:
	vmov r3, s8
.Lgk185_25:
	b .Lgk185_27
.Lgk185_26:
	vmov r3, s12
.Lgk185_27:
	vmov s12, r3
.Lgk185_28:
	vsqrt.f32 s12, s12
.Lgk185_29:
	vmov r0, s12
.Lgk185_30:
.Lgk185_31:
.Lgk185_32:
	pop {pc}
	.size gkfn_quaternion_norm, .-gkfn_quaternion_norm
	.ltorg

	.global gkfn_quaternion_normalize_bang
	.type gkfn_quaternion_normalize_bang, %function
gkfn_quaternion_normalize_bang:
	push {lr}
	vpush {d8, d9}
.Lgk186_0:
.Lgk186_1:
.Lgk186_2:
	ldr r12, =0xc610
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk186_3:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk186_4:
	vmul.f32 s0, s4, s4
	vmul.f32 s1, s5, s5
	vmul.f32 s2, s6, s6
	vmul.f32 s3, s7, s7
.Lgk186_5:
	vmov.f32 s16, s2
	vmov.f32 s17, s2
	vmov.f32 s18, s2
	vmov.f32 s19, s2
.Lgk186_6:
	vadd.f32 s16, s0, s16
	vadd.f32 s17, s1, s17
	vadd.f32 s18, s2, s18
	vadd.f32 s19, s3, s19
.Lgk186_7:
	vmov.f32 s15, s19
.Lgk186_8:
	vmov.f32 s16, s1
	vmov.f32 s17, s1
	vmov.f32 s18, s1
	vmov.f32 s19, s1
.Lgk186_9:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk186_10:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk186_11:
	vmov.f32 s15, s19
.Lgk186_12:
	vmov.f32 s16, s0
	vmov.f32 s17, s0
	vmov.f32 s18, s0
	vmov.f32 s19, s0
.Lgk186_13:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk186_14:
	vadd.f32 s16, s12, s16
	vadd.f32 s17, s13, s17
	vadd.f32 s18, s14, s18
	vadd.f32 s19, s15, s19
.Lgk186_15:
	vmov.f32 s3, s19
.Lgk186_16:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk186_17:
	vmov.f32 s8, s3
	vmov.f32 s9, s3
	vmov.f32 s10, s3
	vmov.f32 s11, s3
.Lgk186_18:
	vsqrt.f32 s8, s8
	vsqrt.f32 s9, s9
	vsqrt.f32 s10, s10
	vsqrt.f32 s11, s11
.Lgk186_19:
	vdiv.f32 s12, s12, s8
	vdiv.f32 s13, s13, s9
	vdiv.f32 s14, s14, s10
	vdiv.f32 s15, s15, s11
.Lgk186_20:
	vmul.f32 s0, s4, s12
	vmul.f32 s1, s5, s13
	vmul.f32 s2, s6, s14
	vmul.f32 s3, s7, s15
.Lgk186_21:
	add r12, r10, r0
	vstmia r12, {s0-s3}
.Lgk186_22:
.Lgk186_23:
.Lgk186_24:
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
.Lgk187_0:
.Lgk187_1:
.Lgk187_2:
.Lgk187_3:
	ldr r12, =0xc620
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk187_4:
	add r12, r10, r1
	vldmia r12, {s4-s7}
.Lgk187_5:
	vmul.f32 s0, s4, s4
	vmul.f32 s1, s5, s5
	vmul.f32 s2, s6, s6
	vmul.f32 s3, s7, s7
.Lgk187_6:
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
.Lgk187_7:
	vmov.f32 s20, s2
	vmov.f32 s21, s2
	vmov.f32 s22, s2
	vmov.f32 s23, s2
.Lgk187_8:
	vadd.f32 s20, s0, s20
	vadd.f32 s21, s1, s21
	vadd.f32 s22, s2, s22
	vadd.f32 s23, s3, s23
.Lgk187_9:
	vmov.f32 s15, s23
.Lgk187_10:
	vmov.f32 s20, s1
	vmov.f32 s21, s1
	vmov.f32 s22, s1
	vmov.f32 s23, s1
.Lgk187_11:
	vmul.f32 s20, s8, s20
	vmul.f32 s21, s9, s21
	vmul.f32 s22, s10, s22
	vmul.f32 s23, s11, s23
.Lgk187_12:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk187_13:
	vmov.f32 s15, s23
.Lgk187_14:
	vmov.f32 s20, s0
	vmov.f32 s21, s0
	vmov.f32 s22, s0
	vmov.f32 s23, s0
.Lgk187_15:
	vmul.f32 s20, s8, s20
	vmul.f32 s21, s9, s21
	vmul.f32 s22, s10, s22
	vmul.f32 s23, s11, s23
.Lgk187_16:
	vadd.f32 s20, s12, s20
	vadd.f32 s21, s13, s21
	vadd.f32 s22, s14, s22
	vadd.f32 s23, s15, s23
.Lgk187_17:
	vmov.f32 s3, s23
.Lgk187_18:
	vsub.f32 s12, s16, s4
	vsub.f32 s13, s17, s5
	vsub.f32 s14, s18, s6
	vsub.f32 s15, s19, s7
.Lgk187_19:
	vmov.f32 s16, s12
	vmov.f32 s17, s13
	vmov.f32 s18, s14
.Lgk187_20:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk187_21:
	vmov.f32 s8, s3
	vmov.f32 s9, s3
	vmov.f32 s10, s3
	vmov.f32 s11, s3
.Lgk187_22:
	vdiv.f32 s12, s12, s8
	vdiv.f32 s13, s13, s9
	vdiv.f32 s14, s14, s10
	vdiv.f32 s15, s15, s11
.Lgk187_23:
	vadd.f32 s8, s16, s4
	vadd.f32 s9, s17, s5
	vadd.f32 s10, s18, s6
	vadd.f32 s11, s19, s7
.Lgk187_24:
	vmov.f32 s19, s11
.Lgk187_25:
.Lgk187_26:
	vmul.f32 s16, s16, s12
	vmul.f32 s17, s17, s13
	vmul.f32 s18, s18, s14
	vmul.f32 s19, s19, s15
.Lgk187_27:
	nop
.Lgk187_28:
	nop
.Lgk187_29:
	add r12, r10, r0
	vstmia r12, {s16-s19}
.Lgk187_30:
.Lgk187_31:
.Lgk187_32:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_inverse_bang, .-gkfn_quaternion_inverse_bang
	.ltorg

	.global gkfn_quaternion_dot
	.type gkfn_quaternion_dot, %function
gkfn_quaternion_dot:
	push {lr}
.Lgk188_0:
.Lgk188_1:
.Lgk188_2:
.Lgk188_3:
	ldr r12, =0xc630
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk188_4:
	add r12, r10, r0
	vldmia r12, {s4-s7}
.Lgk188_5:
	add r12, r10, r1
	vldmia r12, {s0-s3}
.Lgk188_6:
	vmul.f32 s4, s4, s0
	vmul.f32 s5, s5, s1
	vmul.f32 s6, s6, s2
	vmul.f32 s7, s7, s3
.Lgk188_7:
	vmov.f32 s0, s6
	vmov.f32 s1, s6
	vmov.f32 s2, s6
	vmov.f32 s3, s6
.Lgk188_8:
	vadd.f32 s0, s4, s0
	vadd.f32 s1, s5, s1
	vadd.f32 s2, s6, s2
	vadd.f32 s3, s7, s3
.Lgk188_9:
	vmov.f32 s15, s3
.Lgk188_10:
	vmov.f32 s0, s5
	vmov.f32 s1, s5
	vmov.f32 s2, s5
	vmov.f32 s3, s5
.Lgk188_11:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk188_12:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk188_13:
	vmov.f32 s15, s3
.Lgk188_14:
	vmov.f32 s0, s4
	vmov.f32 s1, s4
	vmov.f32 s2, s4
	vmov.f32 s3, s4
.Lgk188_15:
	vmul.f32 s0, s8, s0
	vmul.f32 s1, s9, s1
	vmul.f32 s2, s10, s2
	vmul.f32 s3, s11, s3
.Lgk188_16:
	vadd.f32 s0, s12, s0
	vadd.f32 s1, s13, s1
	vadd.f32 s2, s14, s2
	vadd.f32 s3, s15, s3
.Lgk188_17:
	vmov.f32 s7, s3
.Lgk188_18:
	vmov.f32 s12, s7
	vmov.f32 s13, s7
	vmov.f32 s14, s7
	vmov.f32 s15, s7
.Lgk188_19:
	vadd.f32 s4, s8, s12
	vadd.f32 s5, s9, s13
	vadd.f32 s6, s10, s14
	vadd.f32 s7, s11, s15
.Lgk188_20:
	vmov.f32 s12, s4
.Lgk188_21:
	vmov r0, s12
.Lgk188_22:
.Lgk188_23:
.Lgk188_24:
	pop {pc}
	.size gkfn_quaternion_dot, .-gkfn_quaternion_dot
	.ltorg

	.global gkfn_quaternion_right_mult_matrix_bang
	.type gkfn_quaternion_right_mult_matrix_bang, %function
gkfn_quaternion_right_mult_matrix_bang:
	push {lr}
	vpush {d8, d9}
.Lgk189_0:
.Lgk189_1:
.Lgk189_2:
.Lgk189_3:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk189_4:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk189_5:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk189_6:
	add r12, r10, r1
	add r12, r12, #12
	vldr s0, [r12]
.Lgk189_7:
.Lgk189_8:
.Lgk189_9:
.Lgk189_10:
.Lgk189_11:
	add r12, r10, r0
	vstr s0, [r12]
.Lgk189_12:
	add r12, r10, r0
	add r12, r12, #4
	vstr s4, [r12]
.Lgk189_13:
	ldr r12, =gk_static_172
	vldr s16, [r12]
.Lgk189_14:
	vsub.f32 s16, s16, s8
.Lgk189_15:
	add r12, r10, r0
	add r12, r12, #8
	vstr s16, [r12]
.Lgk189_16:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk189_17:
	ldr r12, =gk_static_173
	vldr s16, [r12]
.Lgk189_18:
	vsub.f32 s16, s16, s4
.Lgk189_19:
	add r12, r10, r0
	add r12, r12, #16
	vstr s16, [r12]
.Lgk189_20:
	add r12, r10, r0
	add r12, r12, #20
	vstr s0, [r12]
.Lgk189_21:
	add r12, r10, r0
	add r12, r12, #24
	vstr s12, [r12]
.Lgk189_22:
	add r12, r10, r0
	add r12, r12, #28
	vstr s8, [r12]
.Lgk189_23:
	add r12, r10, r0
	add r12, r12, #32
	vstr s8, [r12]
.Lgk189_24:
	ldr r12, =gk_static_174
	vldr s16, [r12]
.Lgk189_25:
	vsub.f32 s16, s16, s12
.Lgk189_26:
	add r12, r10, r0
	add r12, r12, #36
	vstr s16, [r12]
.Lgk189_27:
	add r12, r10, r0
	add r12, r12, #40
	vstr s0, [r12]
.Lgk189_28:
	add r12, r10, r0
	add r12, r12, #44
	vstr s4, [r12]
.Lgk189_29:
	ldr r12, =gk_static_175
	vldr s16, [r12]
.Lgk189_30:
	vsub.f32 s16, s16, s12
.Lgk189_31:
	add r12, r10, r0
	add r12, r12, #48
	vstr s16, [r12]
.Lgk189_32:
	ldr r12, =gk_static_176
	vldr s12, [r12]
.Lgk189_33:
	vsub.f32 s12, s12, s8
.Lgk189_34:
	add r12, r10, r0
	add r12, r12, #52
	vstr s12, [r12]
.Lgk189_35:
	ldr r12, =gk_static_177
	vldr s12, [r12]
.Lgk189_36:
	vsub.f32 s12, s12, s4
.Lgk189_37:
	add r12, r10, r0
	add r12, r12, #56
	vstr s12, [r12]
.Lgk189_38:
	add r12, r10, r0
	add r12, r12, #60
	vstr s0, [r12]
.Lgk189_39:
.Lgk189_40:
.Lgk189_41:
.Lgk189_42:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_quaternion_right_mult_matrix_bang, .-gkfn_quaternion_right_mult_matrix_bang
	.ltorg

	.global gkfn_quaternion_left_mult_matrix_bang
	.type gkfn_quaternion_left_mult_matrix_bang, %function
gkfn_quaternion_left_mult_matrix_bang:
	push {lr}
	vpush {d8, d9}
.Lgk190_0:
.Lgk190_1:
.Lgk190_2:
.Lgk190_3:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk190_4:
	add r12, r10, r1
	add r12, r12, #4
	vldr s8, [r12]
.Lgk190_5:
	add r12, r10, r1
	add r12, r12, #8
	vldr s4, [r12]
.Lgk190_6:
.Lgk190_7:
.Lgk190_8:
.Lgk190_9:
	add r12, r10, r1
	add r12, r12, #12
	vldr s0, [r12]
.Lgk190_10:
.Lgk190_11:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk190_12:
	add r12, r10, r0
	add r12, r12, #4
	vstr s0, [r12]
.Lgk190_13:
	ldr r12, =gk_static_178
	vldr s16, [r12]
.Lgk190_14:
	vsub.f32 s16, s16, s4
.Lgk190_15:
	add r12, r10, r0
	add r12, r12, #8
	vstr s16, [r12]
.Lgk190_16:
	add r12, r10, r0
	add r12, r12, #12
	vstr s8, [r12]
.Lgk190_17:
	add r12, r10, r0
	add r12, r12, #16
	vstr s8, [r12]
.Lgk190_18:
	add r12, r10, r0
	add r12, r12, #20
	vstr s4, [r12]
.Lgk190_19:
	add r12, r10, r0
	add r12, r12, #24
	vstr s0, [r12]
.Lgk190_20:
	ldr r12, =gk_static_179
	vldr s16, [r12]
.Lgk190_21:
	vsub.f32 s16, s16, s0
.Lgk190_22:
	add r12, r10, r0
	add r12, r12, #28
	vstr s16, [r12]
.Lgk190_23:
	add r12, r10, r0
	add r12, r12, #32
	vstr s4, [r12]
.Lgk190_24:
	ldr r12, =gk_static_180
	vldr s16, [r12]
.Lgk190_25:
	vsub.f32 s16, s16, s8
.Lgk190_26:
	add r12, r10, r0
	add r12, r12, #36
	vstr s16, [r12]
.Lgk190_27:
	add r12, r10, r0
	add r12, r12, #40
	vstr s12, [r12]
.Lgk190_28:
	add r12, r10, r0
	add r12, r12, #44
	vstr s0, [r12]
.Lgk190_29:
	add r12, r10, r0
	add r12, r12, #48
	vstr s0, [r12]
.Lgk190_30:
.Lgk190_31:
	ldr r12, =gk_static_181
	vldr s0, [r12]
.Lgk190_32:
	vsub.f32 s0, s0, s12
.Lgk190_33:
	add r12, r10, r0
	add r12, r12, #52
	vstr s0, [r12]
.Lgk190_34:
	ldr r12, =gk_static_182
	vldr s12, [r12]
.Lgk190_35:
	vsub.f32 s12, s12, s8
.Lgk190_36:
	add r12, r10, r0
	add r12, r12, #56
	vstr s12, [r12]
.Lgk190_37:
	ldr r12, =gk_static_183
	vldr s12, [r12]
.Lgk190_38:
	vsub.f32 s12, s12, s4
.Lgk190_39:
	add r12, r10, r0
	add r12, r12, #60
	vstr s12, [r12]
.Lgk190_40:
.Lgk190_41:
.Lgk190_42:
.Lgk190_43:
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
.Lgk191_0:
.Lgk191_1:
.Lgk191_2:
.Lgk191_3:
	ldr r12, =0xc640
	add r12, r12, r10
	vldmia r12, {s8-s11}
.Lgk191_4:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk191_5:
	vadd.f32 s20, s12, s12
	vadd.f32 s21, s13, s13
	vadd.f32 s22, s14, s14
	vadd.f32 s23, s15, s15
.Lgk191_6:
	vmov.f32 s24, s15
	vmov.f32 s25, s15
	vmov.f32 s26, s15
	vmov.f32 s27, s15
.Lgk191_7:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk191_8:
	vmov.f32 s4, s24
.Lgk191_9:
	vmov.f32 s24, s14
	vmov.f32 s25, s14
	vmov.f32 s26, s14
	vmov.f32 s27, s14
.Lgk191_10:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk191_11:
	vmov.f32 s5, s25
.Lgk191_12:
	vmov.f32 s24, s13
	vmov.f32 s25, s13
	vmov.f32 s26, s13
	vmov.f32 s27, s13
.Lgk191_13:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk191_14:
	vmov.f32 s6, s26
.Lgk191_15:
	vmov.f32 s24, s11
	vmov.f32 s25, s11
	vmov.f32 s26, s11
	vmov.f32 s27, s11
.Lgk191_16:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk191_17:
	vmov.f32 s7, s27
.Lgk191_18:
	vmov.f32 s24, s14
	vmov.f32 s25, s14
	vmov.f32 s26, s14
	vmov.f32 s27, s14
.Lgk191_19:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk191_20:
	vmov.f32 s0, s24
.Lgk191_21:
	vmov.f32 s24, s15
	vmov.f32 s25, s15
	vmov.f32 s26, s15
	vmov.f32 s27, s15
.Lgk191_22:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk191_23:
	vmov.f32 s1, s25
.Lgk191_24:
	vmov.f32 s24, s12
	vmov.f32 s25, s12
	vmov.f32 s26, s12
	vmov.f32 s27, s12
.Lgk191_25:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk191_26:
	vmov.f32 s2, s26
.Lgk191_27:
	vmov.f32 s24, s11
	vmov.f32 s25, s11
	vmov.f32 s26, s11
	vmov.f32 s27, s11
.Lgk191_28:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk191_29:
	vmov.f32 s3, s27
.Lgk191_30:
	vmov.f32 s24, s13
	vmov.f32 s25, s13
	vmov.f32 s26, s13
	vmov.f32 s27, s13
.Lgk191_31:
	vadd.f32 s24, s8, s24
	vadd.f32 s25, s9, s25
	vadd.f32 s26, s10, s26
	vadd.f32 s27, s11, s27
.Lgk191_32:
	vmov.f32 s16, s24
.Lgk191_33:
	vmov.f32 s24, s12
	vmov.f32 s25, s12
	vmov.f32 s26, s12
	vmov.f32 s27, s12
.Lgk191_34:
	vsub.f32 s24, s8, s24
	vsub.f32 s25, s9, s25
	vsub.f32 s26, s10, s26
	vsub.f32 s27, s11, s27
.Lgk191_35:
	vmov.f32 s17, s25
.Lgk191_36:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk191_37:
	vadd.f32 s12, s8, s12
	vadd.f32 s13, s9, s13
	vadd.f32 s14, s10, s14
	vadd.f32 s15, s11, s15
.Lgk191_38:
	vmov.f32 s18, s14
.Lgk191_39:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk191_40:
	vsub.f32 s12, s8, s12
	vsub.f32 s13, s9, s13
	vsub.f32 s14, s10, s14
	vsub.f32 s15, s11, s15
.Lgk191_41:
	vmov.f32 s19, s15
.Lgk191_42:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk191_43:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk191_44:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk191_45:
.Lgk191_46:
	sub sp, sp, #16
	vstmia sp, {s4-s7}
	vldr s4, [sp, #4]
	vldr s5, [sp, #8]
	vldr s6, [sp, #0]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk191_47:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk191_48:
	vmul.f32 s4, s4, s24
	vmul.f32 s5, s5, s25
	vmul.f32 s6, s6, s26
	vmul.f32 s7, s7, s27
.Lgk191_49:
	vsub.f32 s4, s12, s4
	vsub.f32 s5, s13, s5
	vsub.f32 s6, s14, s6
	vsub.f32 s7, s15, s7
.Lgk191_50:
.Lgk191_51:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk191_52:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk191_53:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk191_54:
.Lgk191_55:
	sub sp, sp, #16
	vstmia sp, {s0-s3}
	vldr s0, [sp, #4]
	vldr s1, [sp, #8]
	vldr s2, [sp, #0]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk191_56:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk191_57:
	vmul.f32 s0, s0, s24
	vmul.f32 s1, s1, s25
	vmul.f32 s2, s2, s26
	vmul.f32 s3, s3, s27
.Lgk191_58:
	vsub.f32 s0, s12, s0
	vsub.f32 s1, s13, s1
	vsub.f32 s2, s14, s2
	vsub.f32 s3, s15, s3
.Lgk191_59:
.Lgk191_60:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk191_61:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s24, [sp, #8]
	vldr s25, [sp, #0]
	vldr s26, [sp, #4]
	vldr s27, [sp, #0]
	add sp, sp, #16
.Lgk191_62:
	vmul.f32 s12, s12, s24
	vmul.f32 s13, s13, s25
	vmul.f32 s14, s14, s26
	vmul.f32 s15, s15, s27
.Lgk191_63:
.Lgk191_64:
	sub sp, sp, #16
	vstmia sp, {s16-s19}
	vldr s16, [sp, #4]
	vldr s17, [sp, #8]
	vldr s18, [sp, #0]
	vldr s19, [sp, #0]
	add sp, sp, #16
.Lgk191_65:
	sub sp, sp, #16
	vstmia sp, {s20-s23}
	vldr s20, [sp, #8]
	vldr s21, [sp, #0]
	vldr s22, [sp, #4]
	vldr s23, [sp, #0]
	add sp, sp, #16
.Lgk191_66:
	vmul.f32 s16, s16, s20
	vmul.f32 s17, s17, s21
	vmul.f32 s18, s18, s22
	vmul.f32 s19, s19, s23
.Lgk191_67:
	vsub.f32 s16, s12, s16
	vsub.f32 s17, s13, s17
	vsub.f32 s18, s14, s18
	vsub.f32 s19, s15, s19
.Lgk191_68:
.Lgk191_69:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk191_70:
	vadd.f32 s12, s4, s12
	vadd.f32 s13, s5, s13
	vadd.f32 s14, s6, s14
	vadd.f32 s15, s7, s15
.Lgk191_71:
	vmov.f32 s4, s12
.Lgk191_72:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk191_73:
	vadd.f32 s12, s0, s12
	vadd.f32 s13, s1, s13
	vadd.f32 s14, s2, s14
	vadd.f32 s15, s3, s15
.Lgk191_74:
	vmov.f32 s1, s13
.Lgk191_75:
	vmov.f32 s12, s11
	vmov.f32 s13, s11
	vmov.f32 s14, s11
	vmov.f32 s15, s11
.Lgk191_76:
	vadd.f32 s12, s16, s12
	vadd.f32 s13, s17, s13
	vadd.f32 s14, s18, s14
	vadd.f32 s15, s19, s15
.Lgk191_77:
	vmov.f32 s18, s14
.Lgk191_78:
	add r12, r10, r0
	add r12, r12, #48
	vstmia r12, {s8-s11}
.Lgk191_79:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk191_80:
	add r12, r10, r0
	add r12, r12, #16
	vstmia r12, {s0-s3}
.Lgk191_81:
	add r12, r10, r0
	add r12, r12, #32
	vstmia r12, {s16-s19}
.Lgk191_82:
.Lgk191_83:
.Lgk191_84:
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
.Lgk192_0:
.Lgk192_1:
.Lgk192_2:
.Lgk192_3:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk192_4:
.Lgk192_5:
	add r12, r10, r1
	add r12, r12, #20
	vldr s8, [r12]
.Lgk192_6:
	vadd.f32 s12, s12, s8
.Lgk192_7:
	add r12, r10, r1
	add r12, r12, #40
	vldr s8, [r12]
.Lgk192_8:
	vadd.f32 s12, s12, s8
.Lgk192_9:
.Lgk192_10:
	ldr r12, =gk_static_184
	vldr s8, [r12]
.Lgk192_11:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk192_77
.Lgk192_12:
	ldr r12, =gk_static_185
	vldr s8, [r12]
.Lgk192_13:
.Lgk192_14:
	vadd.f32 s8, s8, s12
.Lgk192_15:
	ldr r3, =0x0
.Lgk192_16:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk192_17:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk192_25
.Lgk192_18:
	ldr r12, =gk_static_186
	vldr s8, [r12]
.Lgk192_19:
.Lgk192_20:
	vadd.f32 s8, s8, s12
.Lgk192_21:
	ldr r12, =gk_static_187
	vldr s12, [r12]
.Lgk192_22:
	vsub.f32 s12, s12, s8
.Lgk192_23:
	vmov r3, s12
.Lgk192_24:
	b .Lgk192_29
.Lgk192_25:
	ldr r12, =gk_static_188
	vldr s8, [r12]
.Lgk192_26:
.Lgk192_27:
	vadd.f32 s8, s8, s12
.Lgk192_28:
	vmov r3, s8
.Lgk192_29:
	vmov s12, r3
.Lgk192_30:
	vsqrt.f32 s12, s12
.Lgk192_31:
.Lgk192_32:
	ldr r12, =gk_static_189
	vldr s8, [r12]
.Lgk192_33:
.Lgk192_34:
	vmul.f32 s8, s8, s12
.Lgk192_35:
	add r12, r10, r0
	add r12, r12, #12
	vstr s8, [r12]
.Lgk192_36:
	ldr r12, =gk_static_190
	vldr s8, [r12]
.Lgk192_37:
	ldr r12, =gk_static_191
	vldr s4, [r12]
.Lgk192_38:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk192_42
.Lgk192_39:
.Lgk192_40:
	vdiv.f32 s8, s8, s12
.Lgk192_41:
	b .Lgk192_51
.Lgk192_42:
	ldr r3, =0x7f7fffff
.Lgk192_43:
	ldr r2, =0x80000000
.Lgk192_44:
	vmov r8, s8
.Lgk192_45:
	and r8, r8, r2
.Lgk192_46:
	eor r3, r3, r8
.Lgk192_47:
	vmov r8, s12
.Lgk192_48:
	and r8, r8, r2
.Lgk192_49:
	eor r3, r3, r8
.Lgk192_50:
	vmov s8, r3
.Lgk192_51:
.Lgk192_52:
	vmov.f32 s12, s8
.Lgk192_53:
	add r12, r10, r1
	add r12, r12, #24
	vldr s4, [r12]
.Lgk192_54:
.Lgk192_55:
	add r12, r10, r1
	add r12, r12, #36
	vldr s0, [r12]
.Lgk192_56:
	vsub.f32 s4, s4, s0
.Lgk192_57:
	vmul.f32 s12, s12, s4
.Lgk192_58:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk192_59:
	vmov.f32 s12, s8
.Lgk192_60:
	add r12, r10, r1
	add r12, r12, #32
	vldr s4, [r12]
.Lgk192_61:
.Lgk192_62:
	add r12, r10, r1
	add r12, r12, #8
	vldr s0, [r12]
.Lgk192_63:
	vsub.f32 s4, s4, s0
.Lgk192_64:
	vmul.f32 s12, s12, s4
.Lgk192_65:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk192_66:
.Lgk192_67:
	add r12, r10, r1
	add r12, r12, #4
	vldr s12, [r12]
.Lgk192_68:
.Lgk192_69:
	add r12, r10, r1
	add r12, r12, #16
	vldr s4, [r12]
.Lgk192_70:
	vsub.f32 s12, s12, s4
.Lgk192_71:
	vmul.f32 s8, s8, s12
.Lgk192_72:
	add r12, r10, r0
	add r12, r12, #8
	vstr s8, [r12]
.Lgk192_73:
.Lgk192_74:
.Lgk192_75:
	vmov r3, s8
.Lgk192_76:
	b .Lgk192_372
.Lgk192_77:
	ldr r3, =0x0
.Lgk192_78:
	ldr r2, =0x1
.Lgk192_79:
	ldr r8, =0x2
.Lgk192_80:
.Lgk192_81:
.Lgk192_82:
.Lgk192_83:
	add r12, r10, r1
	vldr s12, [r12]
.Lgk192_84:
	add r12, r10, r1
	add r12, r12, #20
	vldr s8, [r12]
.Lgk192_85:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk192_94
.Lgk192_86:
	ldr r3, =0x1
.Lgk192_87:
.Lgk192_88:
	ldr r2, =0x2
.Lgk192_89:
.Lgk192_90:
	ldr r4, =0x0
.Lgk192_91:
	mov r8, r4
.Lgk192_92:
.Lgk192_93:
	b .Lgk192_95
.Lgk192_94:
	mov r4, r11
.Lgk192_95:
	mov r4, r3
.Lgk192_96:
	lsl r4, r4, #2
.Lgk192_97:
.Lgk192_98:
	mov r5, r3
.Lgk192_99:
	lsl r5, r5, #4
.Lgk192_100:
	add r4, r4, r5
.Lgk192_101:
.Lgk192_102:
	mov r5, r1
.Lgk192_103:
	add r4, r4, r5
.Lgk192_104:
.Lgk192_105:
	add r12, r10, r4
	vldr s12, [r12]
.Lgk192_106:
	add r12, r10, r1
	add r12, r12, #40
	vldr s8, [r12]
.Lgk192_107:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk192_116
.Lgk192_108:
	ldr r3, =0x2
.Lgk192_109:
.Lgk192_110:
	ldr r2, =0x0
.Lgk192_111:
.Lgk192_112:
	ldr r4, =0x1
.Lgk192_113:
	mov r8, r4
.Lgk192_114:
.Lgk192_115:
	b .Lgk192_117
.Lgk192_116:
	mov r4, r11
.Lgk192_117:
	ldr r12, =gk_static_192
	vldr s12, [r12]
.Lgk192_118:
.Lgk192_119:
	mov r4, r2
.Lgk192_120:
	lsl r4, r4, #2
.Lgk192_121:
.Lgk192_122:
	mov r5, r2
.Lgk192_123:
	lsl r5, r5, #4
.Lgk192_124:
	add r4, r4, r5
.Lgk192_125:
.Lgk192_126:
	mov r5, r1
.Lgk192_127:
	add r4, r4, r5
.Lgk192_128:
.Lgk192_129:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_130:
.Lgk192_131:
	mov r4, r8
.Lgk192_132:
	lsl r4, r4, #2
.Lgk192_133:
.Lgk192_134:
	mov r5, r8
.Lgk192_135:
	lsl r5, r5, #4
.Lgk192_136:
	add r4, r4, r5
.Lgk192_137:
.Lgk192_138:
	mov r5, r1
.Lgk192_139:
	add r4, r4, r5
.Lgk192_140:
.Lgk192_141:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk192_142:
	vadd.f32 s8, s8, s4
.Lgk192_143:
	vsub.f32 s12, s12, s8
.Lgk192_144:
.Lgk192_145:
	mov r4, r3
.Lgk192_146:
	lsl r4, r4, #2
.Lgk192_147:
.Lgk192_148:
	mov r5, r3
.Lgk192_149:
	lsl r5, r5, #4
.Lgk192_150:
	add r4, r4, r5
.Lgk192_151:
.Lgk192_152:
	mov r5, r1
.Lgk192_153:
	add r4, r4, r5
.Lgk192_154:
.Lgk192_155:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_156:
	vadd.f32 s12, s12, s8
.Lgk192_157:
	ldr r4, =0x0
.Lgk192_158:
	vmov s8, r4
	vcvt.f32.s32 s8, s8
.Lgk192_159:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk192_204
.Lgk192_160:
	ldr r12, =gk_static_193
	vldr s12, [r12]
.Lgk192_161:
.Lgk192_162:
	mov r4, r2
.Lgk192_163:
	lsl r4, r4, #2
.Lgk192_164:
.Lgk192_165:
	mov r5, r2
.Lgk192_166:
	lsl r5, r5, #4
.Lgk192_167:
	add r4, r4, r5
.Lgk192_168:
.Lgk192_169:
	mov r5, r1
.Lgk192_170:
	add r4, r4, r5
.Lgk192_171:
.Lgk192_172:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_173:
.Lgk192_174:
	mov r4, r8
.Lgk192_175:
	lsl r4, r4, #2
.Lgk192_176:
.Lgk192_177:
	mov r5, r8
.Lgk192_178:
	lsl r5, r5, #4
.Lgk192_179:
	add r4, r4, r5
.Lgk192_180:
.Lgk192_181:
	mov r5, r1
.Lgk192_182:
	add r4, r4, r5
.Lgk192_183:
.Lgk192_184:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk192_185:
	vadd.f32 s8, s8, s4
.Lgk192_186:
	vsub.f32 s12, s12, s8
.Lgk192_187:
.Lgk192_188:
	mov r4, r3
.Lgk192_189:
	lsl r4, r4, #2
.Lgk192_190:
.Lgk192_191:
	mov r5, r3
.Lgk192_192:
	lsl r5, r5, #4
.Lgk192_193:
	add r4, r4, r5
.Lgk192_194:
.Lgk192_195:
	mov r5, r1
.Lgk192_196:
	add r4, r4, r5
.Lgk192_197:
.Lgk192_198:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_199:
	vadd.f32 s12, s12, s8
.Lgk192_200:
	ldr r12, =gk_static_194
	vldr s8, [r12]
.Lgk192_201:
	vsub.f32 s8, s8, s12
.Lgk192_202:
	vmov r4, s8
.Lgk192_203:
	b .Lgk192_245
.Lgk192_204:
	ldr r12, =gk_static_195
	vldr s12, [r12]
.Lgk192_205:
.Lgk192_206:
	mov r4, r2
.Lgk192_207:
	lsl r4, r4, #2
.Lgk192_208:
.Lgk192_209:
	mov r5, r2
.Lgk192_210:
	lsl r5, r5, #4
.Lgk192_211:
	add r4, r4, r5
.Lgk192_212:
.Lgk192_213:
	mov r5, r1
.Lgk192_214:
	add r4, r4, r5
.Lgk192_215:
.Lgk192_216:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_217:
.Lgk192_218:
	mov r4, r8
.Lgk192_219:
	lsl r4, r4, #2
.Lgk192_220:
.Lgk192_221:
	mov r5, r8
.Lgk192_222:
	lsl r5, r5, #4
.Lgk192_223:
	add r4, r4, r5
.Lgk192_224:
.Lgk192_225:
	mov r5, r1
.Lgk192_226:
	add r4, r4, r5
.Lgk192_227:
.Lgk192_228:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk192_229:
	vadd.f32 s8, s8, s4
.Lgk192_230:
	vsub.f32 s12, s12, s8
.Lgk192_231:
.Lgk192_232:
	mov r4, r3
.Lgk192_233:
	lsl r4, r4, #2
.Lgk192_234:
.Lgk192_235:
	mov r5, r3
.Lgk192_236:
	lsl r5, r5, #4
.Lgk192_237:
	add r4, r4, r5
.Lgk192_238:
.Lgk192_239:
	mov r5, r1
.Lgk192_240:
	add r4, r4, r5
.Lgk192_241:
.Lgk192_242:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_243:
	vadd.f32 s12, s12, s8
.Lgk192_244:
	vmov r4, s12
.Lgk192_245:
	vmov s12, r4
.Lgk192_246:
	vsqrt.f32 s12, s12
.Lgk192_247:
.Lgk192_248:
	ldr r12, =gk_static_196
	vldr s8, [r12]
.Lgk192_249:
.Lgk192_250:
	vmul.f32 s8, s8, s12
.Lgk192_251:
	mov r4, r3
.Lgk192_252:
	lsl r4, r4, #2
.Lgk192_253:
.Lgk192_254:
	mov r5, r0
.Lgk192_255:
	add r4, r4, r5
.Lgk192_256:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk192_257:
	ldr r12, =gk_static_197
	vldr s8, [r12]
.Lgk192_258:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk192_277
.Lgk192_259:
	ldr r12, =gk_static_198
	vldr s8, [r12]
.Lgk192_260:
	ldr r12, =gk_static_199
	vldr s4, [r12]
.Lgk192_261:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk192_265
.Lgk192_262:
.Lgk192_263:
	vdiv.f32 s8, s8, s12
.Lgk192_264:
	b .Lgk192_274
.Lgk192_265:
	ldr r4, =0x7f7fffff
.Lgk192_266:
	ldr r5, =0x80000000
.Lgk192_267:
	vmov r6, s8
.Lgk192_268:
	and r6, r6, r5
.Lgk192_269:
	eor r4, r4, r6
.Lgk192_270:
	vmov r6, s12
.Lgk192_271:
	and r6, r6, r5
.Lgk192_272:
	eor r4, r4, r6
.Lgk192_273:
	vmov s8, r4
.Lgk192_274:
	vmov.f32 s12, s8
.Lgk192_275:
	vmov r4, s8
.Lgk192_276:
	b .Lgk192_278
.Lgk192_277:
	mov r4, r11
.Lgk192_278:
	mov r4, r8
.Lgk192_279:
	lsl r4, r4, #2
.Lgk192_280:
.Lgk192_281:
	mov r5, r2
.Lgk192_282:
	lsl r5, r5, #4
.Lgk192_283:
	add r4, r4, r5
.Lgk192_284:
.Lgk192_285:
	mov r5, r1
.Lgk192_286:
	add r4, r4, r5
.Lgk192_287:
.Lgk192_288:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_289:
.Lgk192_290:
	mov r4, r2
.Lgk192_291:
	lsl r4, r4, #2
.Lgk192_292:
.Lgk192_293:
	mov r5, r8
.Lgk192_294:
	lsl r5, r5, #4
.Lgk192_295:
	add r4, r4, r5
.Lgk192_296:
.Lgk192_297:
	mov r5, r1
.Lgk192_298:
	add r4, r4, r5
.Lgk192_299:
.Lgk192_300:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk192_301:
	vsub.f32 s8, s8, s4
.Lgk192_302:
.Lgk192_303:
	vmul.f32 s8, s8, s12
.Lgk192_304:
	add r12, r10, r0
	add r12, r12, #12
	vstr s8, [r12]
.Lgk192_305:
	mov r4, r2
.Lgk192_306:
	lsl r4, r4, #2
.Lgk192_307:
.Lgk192_308:
	mov r5, r3
.Lgk192_309:
	lsl r5, r5, #4
.Lgk192_310:
	add r4, r4, r5
.Lgk192_311:
.Lgk192_312:
	mov r5, r1
.Lgk192_313:
	add r4, r4, r5
.Lgk192_314:
.Lgk192_315:
	add r12, r10, r4
	vldr s8, [r12]
.Lgk192_316:
.Lgk192_317:
	mov r4, r3
.Lgk192_318:
	lsl r4, r4, #2
.Lgk192_319:
.Lgk192_320:
	mov r5, r2
.Lgk192_321:
	lsl r5, r5, #4
.Lgk192_322:
	add r4, r4, r5
.Lgk192_323:
.Lgk192_324:
	mov r5, r1
.Lgk192_325:
	add r4, r4, r5
.Lgk192_326:
.Lgk192_327:
	add r12, r10, r4
	vldr s4, [r12]
.Lgk192_328:
	vadd.f32 s8, s8, s4
.Lgk192_329:
.Lgk192_330:
	vmul.f32 s8, s8, s12
.Lgk192_331:
.Lgk192_332:
	lsl r2, r2, #2
.Lgk192_333:
.Lgk192_334:
	mov r4, r0
.Lgk192_335:
	add r2, r2, r4
.Lgk192_336:
	add r12, r10, r2
	vstr s8, [r12]
.Lgk192_337:
	mov r2, r8
.Lgk192_338:
	lsl r2, r2, #2
.Lgk192_339:
.Lgk192_340:
	mov r4, r3
.Lgk192_341:
	lsl r4, r4, #4
.Lgk192_342:
	add r2, r2, r4
.Lgk192_343:
.Lgk192_344:
	mov r4, r1
.Lgk192_345:
	add r2, r2, r4
.Lgk192_346:
.Lgk192_347:
	add r12, r10, r2
	vldr s8, [r12]
.Lgk192_348:
.Lgk192_349:
.Lgk192_350:
	lsl r3, r3, #2
.Lgk192_351:
.Lgk192_352:
	mov r2, r8
.Lgk192_353:
	lsl r2, r2, #4
.Lgk192_354:
	add r3, r3, r2
.Lgk192_355:
.Lgk192_356:
.Lgk192_357:
	add r3, r3, r1
.Lgk192_358:
.Lgk192_359:
	add r12, r10, r3
	vldr s4, [r12]
.Lgk192_360:
	vadd.f32 s8, s8, s4
.Lgk192_361:
.Lgk192_362:
	vmul.f32 s8, s8, s12
.Lgk192_363:
.Lgk192_364:
	lsl r8, r8, #2
.Lgk192_365:
.Lgk192_366:
	mov r3, r0
.Lgk192_367:
	add r8, r8, r3
.Lgk192_368:
	add r12, r10, r8
	vstr s8, [r12]
.Lgk192_369:
.Lgk192_370:
.Lgk192_371:
	vmov r3, s8
.Lgk192_372:
.Lgk192_373:
.Lgk192_374:
.Lgk192_375:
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
.Lgk193_0:
.Lgk193_1:
	mov r4, r0
.Lgk193_2:
	mov r6, r1
.Lgk193_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk193_4:
.Lgk193_5:
	ldr r3, =0x0
.Lgk193_6:
.Lgk193_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk193_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk193_9:
	ldr r3, =0x0
.Lgk193_10:
.Lgk193_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk193_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk193_13:
	ldr r3, =0x0
.Lgk193_14:
.Lgk193_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk193_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk193_17:
	ldr r3, =0x0
.Lgk193_18:
.Lgk193_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk193_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk193_21:
.Lgk193_22:
.Lgk193_23:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk193_24:
	mov r0, r6
.Lgk193_25:
	mov r1, r6
.Lgk193_26:
.Lgk193_27:
.Lgk193_28:
.Lgk193_29:
	add r12, r10, r3
	blx r12
.Lgk193_30:
.Lgk193_31:
	vmov s20, r0
.Lgk193_32:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk193_33:
	ldr r0, =0x10
.Lgk193_34:
	add r0, r0, r6
.Lgk193_35:
	ldr r1, =0x10
.Lgk193_36:
	add r1, r1, r6
.Lgk193_37:
.Lgk193_38:
.Lgk193_39:
.Lgk193_40:
	add r12, r10, r3
	blx r12
.Lgk193_41:
.Lgk193_42:
	vmov s16, r0
.Lgk193_43:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk193_44:
	ldr r0, =0x20
.Lgk193_45:
	add r0, r0, r6
.Lgk193_46:
	ldr r1, =0x20
.Lgk193_47:
	add r1, r1, r6
.Lgk193_48:
.Lgk193_49:
.Lgk193_50:
.Lgk193_51:
	add r12, r10, r3
	blx r12
.Lgk193_52:
.Lgk193_53:
	vmov s12, r0
.Lgk193_54:
	ldr r12, =gk_static_200
	vldr s8, [r12]
.Lgk193_55:
	ldr r3, =0x0
.Lgk193_56:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk193_57:
	vcmp.f32 s20, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk193_62
.Lgk193_58:
	ldr r12, =gk_static_201
	vldr s4, [r12]
.Lgk193_59:
	vsub.f32 s4, s4, s20
.Lgk193_60:
	vmov r3, s4
.Lgk193_61:
	b .Lgk193_63
.Lgk193_62:
	vmov r3, s20
.Lgk193_63:
	vmov s4, r3
.Lgk193_64:
	vsqrt.f32 s4, s4
.Lgk193_65:
	ldr r12, =gk_static_202
	vldr s0, [r12]
.Lgk193_66:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk193_70
.Lgk193_67:
.Lgk193_68:
	vdiv.f32 s8, s8, s4
.Lgk193_69:
	b .Lgk193_79
.Lgk193_70:
	ldr r3, =0x7f7fffff
.Lgk193_71:
	ldr r2, =0x80000000
.Lgk193_72:
	vmov r1, s8
.Lgk193_73:
	and r1, r1, r2
.Lgk193_74:
	eor r3, r3, r1
.Lgk193_75:
	vmov r1, s4
.Lgk193_76:
	and r1, r1, r2
.Lgk193_77:
	eor r3, r3, r1
.Lgk193_78:
	vmov s8, r3
.Lgk193_79:
	vmov.f32 s20, s8
.Lgk193_80:
	ldr r12, =gk_static_203
	vldr s8, [r12]
.Lgk193_81:
	ldr r3, =0x0
.Lgk193_82:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk193_83:
	vcmp.f32 s16, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk193_88
.Lgk193_84:
	ldr r12, =gk_static_204
	vldr s4, [r12]
.Lgk193_85:
	vsub.f32 s4, s4, s16
.Lgk193_86:
	vmov r3, s4
.Lgk193_87:
	b .Lgk193_89
.Lgk193_88:
	vmov r3, s16
.Lgk193_89:
	vmov s4, r3
.Lgk193_90:
	vsqrt.f32 s4, s4
.Lgk193_91:
	ldr r12, =gk_static_205
	vldr s0, [r12]
.Lgk193_92:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk193_96
.Lgk193_93:
.Lgk193_94:
	vdiv.f32 s8, s8, s4
.Lgk193_95:
	b .Lgk193_105
.Lgk193_96:
	ldr r3, =0x7f7fffff
.Lgk193_97:
	ldr r2, =0x80000000
.Lgk193_98:
	vmov r1, s8
.Lgk193_99:
	and r1, r1, r2
.Lgk193_100:
	eor r3, r3, r1
.Lgk193_101:
	vmov r1, s4
.Lgk193_102:
	and r1, r1, r2
.Lgk193_103:
	eor r3, r3, r1
.Lgk193_104:
	vmov s8, r3
.Lgk193_105:
	vmov.f32 s24, s8
.Lgk193_106:
	ldr r12, =gk_static_206
	vldr s8, [r12]
.Lgk193_107:
	ldr r3, =0x0
.Lgk193_108:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk193_109:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk193_114
.Lgk193_110:
	ldr r12, =gk_static_207
	vldr s4, [r12]
.Lgk193_111:
	vsub.f32 s4, s4, s12
.Lgk193_112:
	vmov r3, s4
.Lgk193_113:
	b .Lgk193_115
.Lgk193_114:
	vmov r3, s12
.Lgk193_115:
	vmov s12, r3
.Lgk193_116:
	vsqrt.f32 s12, s12
.Lgk193_117:
	ldr r12, =gk_static_208
	vldr s4, [r12]
.Lgk193_118:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk193_122
.Lgk193_119:
.Lgk193_120:
	vdiv.f32 s8, s8, s12
.Lgk193_121:
	b .Lgk193_131
.Lgk193_122:
	ldr r3, =0x7f7fffff
.Lgk193_123:
	ldr r2, =0x80000000
.Lgk193_124:
	vmov r1, s8
.Lgk193_125:
	and r1, r1, r2
.Lgk193_126:
	eor r3, r3, r1
.Lgk193_127:
	vmov r1, s12
.Lgk193_128:
	and r1, r1, r2
.Lgk193_129:
	eor r3, r3, r1
.Lgk193_130:
	vmov s8, r3
.Lgk193_131:
	vmov.f32 s28, s8
.Lgk193_132:
	add r12, r10, r6
	vldmia r12, {s12-s15}
.Lgk193_133:
	add r12, r10, r6
	add r12, r12, #16
	vldmia r12, {s8-s11}
.Lgk193_134:
	add r12, r10, r6
	add r12, r12, #32
	vldmia r12, {s4-s7}
.Lgk193_135:
	add r12, r10, r6
	add r12, r12, #48
	vldmia r12, {s0-s3}
.Lgk193_136:
.Lgk193_137:
	vmov.f32 s16, s20
.Lgk193_138:
.Lgk193_139:
.Lgk193_140:
	vmov.f32 s20, s24
.Lgk193_141:
.Lgk193_142:
.Lgk193_143:
	vmov.f32 s24, s28
.Lgk193_144:
.Lgk193_145:
.Lgk193_146:
.Lgk193_147:
.Lgk193_148:
.Lgk193_149:
.Lgk193_150:
.Lgk193_151:
	vmov.f32 s16, s16
	vmov.f32 s17, s16
	vmov.f32 s18, s16
	vmov.f32 s19, s16
.Lgk193_152:
	vmul.f32 s12, s12, s16
	vmul.f32 s13, s13, s17
	vmul.f32 s14, s14, s18
	vmul.f32 s15, s15, s19
.Lgk193_153:
	vmov.f32 s16, s20
	vmov.f32 s17, s20
	vmov.f32 s18, s20
	vmov.f32 s19, s20
.Lgk193_154:
	vmul.f32 s8, s8, s16
	vmul.f32 s9, s9, s17
	vmul.f32 s10, s10, s18
	vmul.f32 s11, s11, s19
.Lgk193_155:
	vmov.f32 s16, s24
	vmov.f32 s17, s24
	vmov.f32 s18, s24
	vmov.f32 s19, s24
.Lgk193_156:
	vmul.f32 s4, s4, s16
	vmul.f32 s5, s5, s17
	vmul.f32 s6, s6, s18
	vmul.f32 s7, s7, s19
.Lgk193_157:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk193_158:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s8-s11}
.Lgk193_159:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s4-s7}
.Lgk193_160:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s0-s3}
.Lgk193_161:
	ldr r12, =__gk_symoff_matrix__gtquaternion
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk193_162:
	mov r0, r4
.Lgk193_163:
	mov r1, r5
.Lgk193_164:
.Lgk193_165:
	add r12, r10, r3
	blx r12
.Lgk193_166:
.Lgk193_167:
.Lgk193_168:
.Lgk193_169:
.Lgk193_170:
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
.Lgk194_0:
.Lgk194_1:
.Lgk194_2:
	ldr r12, =gk_static_209
	vldr s12, [r12]
.Lgk194_3:
	add r12, r10, r0
	add r12, r12, #12
	vldr s8, [r12]
.Lgk194_4:
.Lgk194_5:
.Lgk194_6:
	vmov.f32 s4, s12
.Lgk194_7:
	vmov.f32 s0, s8
.Lgk194_8:
	vmul.f32 s0, s0, s8
.Lgk194_9:
	vsub.f32 s4, s4, s0
.Lgk194_10:
	ldr r3, =0x0
.Lgk194_11:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk194_12:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk194_21
.Lgk194_13:
.Lgk194_14:
	vmov.f32 s4, s8
.Lgk194_15:
	vmul.f32 s4, s4, s8
.Lgk194_16:
	vsub.f32 s12, s12, s4
.Lgk194_17:
	ldr r12, =gk_static_210
	vldr s8, [r12]
.Lgk194_18:
	vsub.f32 s8, s8, s12
.Lgk194_19:
	vmov r3, s8
.Lgk194_20:
	b .Lgk194_26
.Lgk194_21:
.Lgk194_22:
	vmov.f32 s4, s8
.Lgk194_23:
	vmul.f32 s4, s4, s8
.Lgk194_24:
	vsub.f32 s12, s12, s4
.Lgk194_25:
	vmov r3, s12
.Lgk194_26:
	vmov s12, r3
.Lgk194_27:
	vsqrt.f32 s12, s12
.Lgk194_28:
.Lgk194_29:
	vmov r0, s12
.Lgk194_30:
.Lgk194_31:
.Lgk194_32:
	pop {pc}
	.size gkfn_quaternion_vector_len, .-gkfn_quaternion_vector_len
	.ltorg

	.global gkfn_quaternion_log_bang
	.type gkfn_quaternion_log_bang, %function
gkfn_quaternion_log_bang:
	push {r4, r5, lr}
	vpush {d8, d9}
.Lgk195_0:
.Lgk195_1:
	mov r4, r0
.Lgk195_2:
	mov r5, r1
.Lgk195_3:
	add r12, r10, r5
	add r12, r12, #12
	vldr s12, [r12]
.Lgk195_4:
	ldr r12, =gk_static_211
	vldr s8, [r12]
.Lgk195_5:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk195_23
.Lgk195_6:
	ldr r12, =gk_static_212
	vldr s12, [r12]
.Lgk195_7:
.Lgk195_8:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk195_9:
	vmul.f32 s12, s12, s8
.Lgk195_10:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk195_11:
	ldr r12, =gk_static_213
	vldr s12, [r12]
.Lgk195_12:
.Lgk195_13:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk195_14:
	vmul.f32 s12, s12, s8
.Lgk195_15:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk195_16:
	ldr r12, =gk_static_214
	vldr s12, [r12]
.Lgk195_17:
.Lgk195_18:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk195_19:
	vmul.f32 s12, s12, s8
.Lgk195_20:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk195_21:
	vmov r3, s12
.Lgk195_22:
	b .Lgk195_67
.Lgk195_23:
	ldr r12, =__gk_symoff_quaternion_vector_len
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk195_24:
	mov r0, r5
.Lgk195_25:
.Lgk195_26:
	add r12, r10, r3
	blx r12
.Lgk195_27:
.Lgk195_28:
	vmov s16, r0
.Lgk195_29:
	ldr r12, =__gk_symoff_atan2_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk195_30:
	add r12, r10, r5
	add r12, r12, #12
	vldr s12, [r12]
.Lgk195_31:
	vmov r0, s12
.Lgk195_32:
	vmov r1, s16
.Lgk195_33:
.Lgk195_34:
	add r12, r10, r3
	blx r12
.Lgk195_35:
.Lgk195_36:
	vmov s12, r0
.Lgk195_37:
	ldr r12, =gk_static_215
	vldr s8, [r12]
.Lgk195_38:
	vcmp.f32 s8, s16
	vmrs apsr_nzcv, fpscr
	beq .Lgk195_42
.Lgk195_39:
.Lgk195_40:
	vdiv.f32 s12, s12, s16
.Lgk195_41:
	b .Lgk195_51
.Lgk195_42:
	ldr r3, =0x7f7fffff
.Lgk195_43:
	ldr r2, =0x80000000
.Lgk195_44:
	vmov r1, s12
.Lgk195_45:
	and r1, r1, r2
.Lgk195_46:
	eor r3, r3, r1
.Lgk195_47:
	vmov r1, s16
.Lgk195_48:
	and r1, r1, r2
.Lgk195_49:
	eor r3, r3, r1
.Lgk195_50:
	vmov s12, r3
.Lgk195_51:
.Lgk195_52:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk195_53:
.Lgk195_54:
	vmul.f32 s8, s8, s12
.Lgk195_55:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk195_56:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk195_57:
.Lgk195_58:
	vmul.f32 s8, s8, s12
.Lgk195_59:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk195_60:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk195_61:
.Lgk195_62:
	vmul.f32 s8, s8, s12
.Lgk195_63:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk195_64:
.Lgk195_65:
.Lgk195_66:
	vmov r3, s8
.Lgk195_67:
	mov r0, r4
.Lgk195_68:
.Lgk195_69:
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
.Lgk196_0:
.Lgk196_1:
	mov r4, r0
.Lgk196_2:
	mov r5, r1
.Lgk196_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk196_4:
	mov r0, r5
.Lgk196_5:
.Lgk196_6:
.Lgk196_7:
	add r12, r10, r3
	blx r12
.Lgk196_8:
.Lgk196_9:
	vmov s16, r0
.Lgk196_10:
	ldr r12, =gk_static_216
	vldr s12, [r12]
.Lgk196_11:
	vcmp.f32 s16, s12
	vmrs apsr_nzcv, fpscr
	bne .Lgk196_22
.Lgk196_12:
	ldr r12, =gk_static_217
	vldr s12, [r12]
.Lgk196_13:
	add r12, r10, r4
	vstr s12, [r12]
.Lgk196_14:
	ldr r12, =gk_static_218
	vldr s12, [r12]
.Lgk196_15:
	add r12, r10, r4
	add r12, r12, #4
	vstr s12, [r12]
.Lgk196_16:
	ldr r12, =gk_static_219
	vldr s12, [r12]
.Lgk196_17:
	add r12, r10, r4
	add r12, r12, #8
	vstr s12, [r12]
.Lgk196_18:
	ldr r12, =gk_static_220
	vldr s12, [r12]
.Lgk196_19:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk196_20:
	vmov r3, s12
.Lgk196_21:
	b .Lgk196_64
.Lgk196_22:
	mov r6, sp
	sub r6, r6, r10
.Lgk196_23:
.Lgk196_24:
	ldr r12, =__gk_symoff_sincos_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk196_25:
	mov r0, r6
.Lgk196_26:
.Lgk196_27:
	vmov r1, s16
.Lgk196_28:
.Lgk196_29:
	add r12, r10, r3
	blx r12
.Lgk196_30:
.Lgk196_31:
	add r12, r10, r6
	vldr s12, [r12]
.Lgk196_32:
	ldr r12, =gk_static_221
	vldr s8, [r12]
.Lgk196_33:
	vcmp.f32 s8, s16
	vmrs apsr_nzcv, fpscr
	beq .Lgk196_37
.Lgk196_34:
.Lgk196_35:
	vdiv.f32 s12, s12, s16
.Lgk196_36:
	b .Lgk196_46
.Lgk196_37:
	ldr r3, =0x7f7fffff
.Lgk196_38:
	ldr r2, =0x80000000
.Lgk196_39:
	vmov r1, s12
.Lgk196_40:
	and r1, r1, r2
.Lgk196_41:
	eor r3, r3, r1
.Lgk196_42:
	vmov r1, s16
.Lgk196_43:
	and r1, r1, r2
.Lgk196_44:
	eor r3, r3, r1
.Lgk196_45:
	vmov s12, r3
.Lgk196_46:
.Lgk196_47:
	add r12, r10, r5
	vldr s8, [r12]
.Lgk196_48:
.Lgk196_49:
	vmul.f32 s8, s8, s12
.Lgk196_50:
	add r12, r10, r4
	vstr s8, [r12]
.Lgk196_51:
	add r12, r10, r5
	add r12, r12, #4
	vldr s8, [r12]
.Lgk196_52:
.Lgk196_53:
	vmul.f32 s8, s8, s12
.Lgk196_54:
	add r12, r10, r4
	add r12, r12, #4
	vstr s8, [r12]
.Lgk196_55:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk196_56:
.Lgk196_57:
	vmul.f32 s8, s8, s12
.Lgk196_58:
	add r12, r10, r4
	add r12, r12, #8
	vstr s8, [r12]
.Lgk196_59:
.Lgk196_60:
	add r12, r10, r6
	add r12, r12, #4
	vldr s12, [r12]
.Lgk196_61:
	add r12, r10, r4
	add r12, r12, #12
	vstr s12, [r12]
.Lgk196_62:
.Lgk196_63:
	vmov r3, s12
.Lgk196_64:
.Lgk196_65:
	mov r0, r4
.Lgk196_66:
.Lgk196_67:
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
.Lgk197_0:
.Lgk197_1:
	mov r4, r0
.Lgk197_2:
	mov r5, r1
.Lgk197_3:
	mov r6, r2
.Lgk197_4:
	mov r7, r3
.Lgk197_5:
	ldr r12, =__gk_symoff_quaternion_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk197_6:
	mov r0, r5
.Lgk197_7:
	mov r1, r6
.Lgk197_8:
.Lgk197_9:
	add r12, r10, r3
	blx r12
.Lgk197_10:
.Lgk197_11:
	ldr r12, =gk_static_222
	vldr s16, [r12]
.Lgk197_12:
	vmov s12, r0
.Lgk197_13:
.Lgk197_14:
	ldr r12, =gk_static_223
	vldr s8, [r12]
.Lgk197_15:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk197_23
.Lgk197_16:
	ldr r12, =gk_static_224
	vldr s8, [r12]
.Lgk197_17:
	vsub.f32 s8, s8, s12
.Lgk197_18:
	vmov.f32 s12, s8
.Lgk197_19:
	ldr r12, =gk_static_225
	vldr s8, [r12]
.Lgk197_20:
	vmov.f32 s16, s8
.Lgk197_21:
	vmov r3, s8
.Lgk197_22:
	b .Lgk197_24
.Lgk197_23:
	mov r3, r11
.Lgk197_24:
	ldr r12, =gk_static_226
	vldr s8, [r12]
.Lgk197_25:
.Lgk197_26:
	vsub.f32 s8, s8, s12
.Lgk197_27:
	ldr r12, =gk_static_227
	vldr s4, [r12]
.Lgk197_28:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk197_57
.Lgk197_29:
	ldr r12, =gk_static_228
	vldr s12, [r12]
.Lgk197_30:
.Lgk197_31:
	vmov s8, r7
.Lgk197_32:
	vsub.f32 s12, s12, s8
.Lgk197_33:
.Lgk197_34:
	vmov.f32 s8, s12
.Lgk197_35:
.Lgk197_36:
	vmov s12, r7
.Lgk197_37:
.Lgk197_38:
	vmul.f32 s12, s12, s16
.Lgk197_39:
.Lgk197_40:
	vmov.f32 s4, s12
.Lgk197_41:
.Lgk197_42:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk197_43:
	add r12, r10, r6
	vldmia r12, {s0-s3}
.Lgk197_44:
	vmov.f32 s8, s8
	vmov.f32 s9, s8
	vmov.f32 s10, s8
	vmov.f32 s11, s8
.Lgk197_45:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk197_46:
	vmov.f32 s8, s4
	vmov.f32 s9, s4
	vmov.f32 s10, s4
	vmov.f32 s11, s4
.Lgk197_47:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk197_48:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk197_49:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk197_50:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk197_51:
	mov r0, r4
.Lgk197_52:
.Lgk197_53:
	add r12, r10, r3
	blx r12
.Lgk197_54:
.Lgk197_55:
.Lgk197_56:
	b .Lgk197_165
.Lgk197_57:
	ldr r12, =gk_static_229
	vldr s8, [r12]
.Lgk197_58:
.Lgk197_59:
	vmov.f32 s4, s12
.Lgk197_60:
	vmov.f32 s0, s8
.Lgk197_61:
	vmov.f32 s20, s4
.Lgk197_62:
	vmul.f32 s20, s20, s4
.Lgk197_63:
	vsub.f32 s0, s0, s20
.Lgk197_64:
	ldr r3, =0x0
.Lgk197_65:
	vmov s20, r3
	vcvt.f32.s32 s20, s20
.Lgk197_66:
	vcmp.f32 s0, s20
	vmrs apsr_nzcv, fpscr
	bge .Lgk197_75
.Lgk197_67:
.Lgk197_68:
	vmov.f32 s0, s4
.Lgk197_69:
	vmul.f32 s0, s0, s4
.Lgk197_70:
	vsub.f32 s8, s8, s0
.Lgk197_71:
	ldr r12, =gk_static_230
	vldr s4, [r12]
.Lgk197_72:
	vsub.f32 s4, s4, s8
.Lgk197_73:
	vmov r3, s4
.Lgk197_74:
	b .Lgk197_80
.Lgk197_75:
.Lgk197_76:
	vmov.f32 s0, s4
.Lgk197_77:
	vmul.f32 s0, s0, s4
.Lgk197_78:
	vsub.f32 s8, s8, s0
.Lgk197_79:
	vmov r3, s8
.Lgk197_80:
	vmov s8, r3
.Lgk197_81:
	vsqrt.f32 s8, s8
.Lgk197_82:
.Lgk197_83:
	vmov.f32 s4, s8
.Lgk197_84:
	vsub.f32 s4, s4, s12
.Lgk197_85:
	vmov.f32 s0, s8
.Lgk197_86:
	vadd.f32 s0, s0, s12
.Lgk197_87:
	ldr r12, =gk_static_231
	vldr s12, [r12]
.Lgk197_88:
	vcmp.f32 s12, s0
	vmrs apsr_nzcv, fpscr
	beq .Lgk197_92
.Lgk197_89:
.Lgk197_90:
	vdiv.f32 s4, s4, s0
.Lgk197_91:
	b .Lgk197_101
.Lgk197_92:
	ldr r3, =0x7f7fffff
.Lgk197_93:
	ldr r2, =0x80000000
.Lgk197_94:
	vmov r1, s4
.Lgk197_95:
	and r1, r1, r2
.Lgk197_96:
	eor r3, r3, r1
.Lgk197_97:
	vmov r1, s0
.Lgk197_98:
	and r1, r1, r2
.Lgk197_99:
	eor r3, r3, r1
.Lgk197_100:
	vmov s4, r3
.Lgk197_101:
.Lgk197_102:
	ldr r12, =gk_static_232
	vldr s12, [r12]
.Lgk197_103:
	ldr r12, =gk_static_233
	vldr s0, [r12]
.Lgk197_104:
	vcmp.f32 s0, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk197_108
.Lgk197_105:
	vmov.f32 s20, s12
.Lgk197_106:
	vdiv.f32 s20, s20, s8
.Lgk197_107:
	b .Lgk197_117
.Lgk197_108:
	ldr r3, =0x7f7fffff
.Lgk197_109:
	ldr r2, =0x80000000
.Lgk197_110:
	vmov r1, s12
.Lgk197_111:
	and r1, r1, r2
.Lgk197_112:
	eor r3, r3, r1
.Lgk197_113:
	vmov r1, s8
.Lgk197_114:
	and r1, r1, r2
.Lgk197_115:
	eor r3, r3, r1
.Lgk197_116:
	vmov s20, r3
.Lgk197_117:
.Lgk197_118:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk197_119:
	vmov r0, s4
.Lgk197_120:
.Lgk197_121:
	add r12, r10, r3
	blx r12
.Lgk197_122:
.Lgk197_123:
	mov r8, sp
	sub r8, r8, r10
.Lgk197_124:
	vmov s12, r0
.Lgk197_125:
.Lgk197_126:
	ldr r12, =gk_static_234
	vldr s8, [r12]
.Lgk197_127:
.Lgk197_128:
	vmov s4, r7
.Lgk197_129:
	vsub.f32 s8, s8, s4
.Lgk197_130:
.Lgk197_131:
	vmul.f32 s8, s8, s12
.Lgk197_132:
	add r12, r10, r8
	vstr s8, [r12]
.Lgk197_133:
	vmov s8, r7
.Lgk197_134:
.Lgk197_135:
	vmul.f32 s8, s8, s12
.Lgk197_136:
	vmul.f32 s8, s8, s16
.Lgk197_137:
	add r12, r10, r8
	add r12, r12, #4
	vstr s8, [r12]
.Lgk197_138:
	ldr r12, =__gk_symoff_vector_sin_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk197_139:
	mov r0, r8
.Lgk197_140:
	mov r1, r8
.Lgk197_141:
.Lgk197_142:
	add r12, r10, r3
	blx r12
.Lgk197_143:
.Lgk197_144:
	add r12, r10, r8
	vldmia r12, {s8-s11}
.Lgk197_145:
.Lgk197_146:
.Lgk197_147:
	vmov.f32 s4, s20
.Lgk197_148:
.Lgk197_149:
.Lgk197_150:
.Lgk197_151:
.Lgk197_152:
.Lgk197_153:
.Lgk197_154:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk197_155:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk197_156:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk197_157:
	add r12, r10, r6
	vldmia r12, {s0-s3}
.Lgk197_158:
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk197_159:
	vmul.f32 s12, s12, s4
	vmul.f32 s13, s13, s5
	vmul.f32 s14, s14, s6
	vmul.f32 s15, s15, s7
.Lgk197_160:
	vmov.f32 s8, s9
	vmov.f32 s9, s9
	vmov.f32 s10, s9
	vmov.f32 s11, s9
.Lgk197_161:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk197_162:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk197_163:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk197_164:
	vmov.f32 s12, s12
.Lgk197_165:
.Lgk197_166:
	mov r0, r4
.Lgk197_167:
.Lgk197_168:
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
.Lgk198_0:
.Lgk198_1:
	mov r4, r0
.Lgk198_2:
	mov r5, r1
.Lgk198_3:
	mov r6, r2
.Lgk198_4:
	mov r7, r3
.Lgk198_5:
	ldr r12, =__gk_symoff_quaternion_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk198_6:
	mov r0, r5
.Lgk198_7:
	mov r1, r6
.Lgk198_8:
.Lgk198_9:
	add r12, r10, r3
	blx r12
.Lgk198_10:
.Lgk198_11:
	ldr r12, =gk_static_235
	vldr s12, [r12]
.Lgk198_12:
	vmov s8, r0
.Lgk198_13:
	vmov.f32 s4, s12
.Lgk198_14:
	ldr r12, =gk_static_236
	vldr s12, [r12]
.Lgk198_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk198_22
.Lgk198_16:
	ldr r12, =gk_static_237
	vldr s12, [r12]
.Lgk198_17:
	vsub.f32 s12, s12, s8
.Lgk198_18:
	ldr r12, =gk_static_238
	vldr s12, [r12]
.Lgk198_19:
	vmov.f32 s4, s12
.Lgk198_20:
	vmov r3, s12
.Lgk198_21:
	b .Lgk198_23
.Lgk198_22:
	mov r3, r11
.Lgk198_23:
	ldr r12, =gk_static_239
	vldr s12, [r12]
.Lgk198_24:
.Lgk198_25:
	vmov s8, r7
.Lgk198_26:
	vsub.f32 s12, s12, s8
.Lgk198_27:
.Lgk198_28:
	vmov.f32 s12, s12
.Lgk198_29:
.Lgk198_30:
	vmov s8, r7
.Lgk198_31:
.Lgk198_32:
	vmul.f32 s8, s8, s4
.Lgk198_33:
.Lgk198_34:
	vmov.f32 s8, s8
.Lgk198_35:
.Lgk198_36:
.Lgk198_37:
	add r12, r10, r5
	vldmia r12, {s4-s7}
.Lgk198_38:
	add r12, r10, r6
	vldmia r12, {s0-s3}
.Lgk198_39:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk198_40:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk198_41:
	vmov.f32 s8, s8
	vmov.f32 s9, s8
	vmov.f32 s10, s8
	vmov.f32 s11, s8
.Lgk198_42:
	vmul.f32 s8, s0, s8
	vmul.f32 s9, s1, s9
	vmul.f32 s10, s2, s10
	vmul.f32 s11, s3, s11
.Lgk198_43:
	vadd.f32 s4, s12, s8
	vadd.f32 s5, s13, s9
	vadd.f32 s6, s14, s10
	vadd.f32 s7, s15, s11
.Lgk198_44:
	add r12, r10, r4
	vstmia r12, {s4-s7}
.Lgk198_45:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk198_46:
	mov r0, r4
.Lgk198_47:
.Lgk198_48:
	add r12, r10, r3
	blx r12
.Lgk198_49:
.Lgk198_50:
	mov r0, r4
.Lgk198_51:
.Lgk198_52:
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
.Lgk199_0:
.Lgk199_1:
	mov r4, r0
.Lgk199_2:
.Lgk199_3:
	ldr r12, =0xc650
	add r12, r12, r10
	vldmia r12, {s24-s27}
.Lgk199_4:
	mov r7, sp
	sub r7, r7, r10
.Lgk199_5:
	add r5, sp, #16
	sub r5, r5, r10
.Lgk199_6:
	add r6, sp, #32
	sub r6, r6, r10
.Lgk199_7:
.Lgk199_8:
.Lgk199_9:
.Lgk199_10:
	ldr r12, =__gk_symoff_vector_rad_lt_vector_deg_sl2_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk199_11:
	mov r0, r7
.Lgk199_12:
.Lgk199_13:
.Lgk199_14:
	add r12, r10, r3
	blx r12
.Lgk199_15:
.Lgk199_16:
	ldr r12, =__gk_symoff_vector_sincos_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk199_17:
	mov r0, r5
.Lgk199_18:
	mov r1, r6
.Lgk199_19:
	mov r2, r7
.Lgk199_20:
.Lgk199_21:
	add r12, r10, r3
	blx r12
.Lgk199_22:
.Lgk199_23:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk199_24:
	add r12, r10, r6
	vldmia r12, {s8-s11}
.Lgk199_25:
.Lgk199_26:
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk199_27:
	vmul.f32 s4, s24, s4
	vmul.f32 s5, s25, s5
	vmul.f32 s6, s26, s6
	vmul.f32 s7, s27, s7
.Lgk199_28:
	vmov.f32 s23, s7
.Lgk199_29:
	vadd.f32 s4, s24, s8
	vadd.f32 s5, s25, s9
	vadd.f32 s6, s26, s10
	vadd.f32 s7, s27, s11
.Lgk199_30:
	vmov.f32 s20, s4
	vmov.f32 s21, s5
	vmov.f32 s22, s6
.Lgk199_31:
	vsub.f32 s4, s24, s20
	vsub.f32 s5, s25, s21
	vsub.f32 s6, s26, s22
	vsub.f32 s7, s27, s23
.Lgk199_32:
	vmov.f32 s21, s5
	vmov.f32 s22, s6
.Lgk199_33:
	vadd.f32 s4, s24, s12
	vadd.f32 s5, s25, s13
	vadd.f32 s6, s26, s14
	vadd.f32 s7, s27, s15
.Lgk199_34:
	vmov.f32 s16, s4
	vmov.f32 s17, s5
	vmov.f32 s18, s6
.Lgk199_35:
	vmov.f32 s4, s8
	vmov.f32 s5, s8
	vmov.f32 s6, s8
	vmov.f32 s7, s8
.Lgk199_36:
	vmul.f32 s4, s24, s4
	vmul.f32 s5, s25, s5
	vmul.f32 s6, s26, s6
	vmul.f32 s7, s27, s7
.Lgk199_37:
	vmov.f32 s19, s7
.Lgk199_38:
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	vldr s4, [sp, #4]
	vldr s5, [sp, #8]
	vldr s6, [sp, #0]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk199_39:
	sub sp, sp, #16
	vstmia sp, {s12-s15}
	vldr s12, [sp, #8]
	vldr s13, [sp, #0]
	vldr s14, [sp, #4]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk199_40:
	vmul.f32 s4, s4, s12
	vmul.f32 s5, s5, s13
	vmul.f32 s6, s6, s14
	vmul.f32 s7, s7, s15
.Lgk199_41:
	vmov.f32 s12, s4
	vmov.f32 s13, s5
	vmov.f32 s14, s6
	vmov.f32 s15, s7
.Lgk199_42:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s4, [sp, #4]
	vldr s5, [sp, #8]
	vldr s6, [sp, #0]
	vldr s7, [sp, #0]
	add sp, sp, #16
.Lgk199_43:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s0, [sp, #8]
	vldr s1, [sp, #0]
	vldr s2, [sp, #4]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk199_44:
	vmul.f32 s4, s4, s0
	vmul.f32 s5, s5, s1
	vmul.f32 s6, s6, s2
	vmul.f32 s7, s7, s3
.Lgk199_45:
	vsub.f32 s4, s12, s4
	vsub.f32 s5, s13, s5
	vsub.f32 s6, s14, s6
	vsub.f32 s7, s15, s7
.Lgk199_46:
.Lgk199_47:
	sub sp, sp, #16
	vstmia sp, {s8-s11}
	vldr s12, [sp, #4]
	vldr s13, [sp, #8]
	vldr s14, [sp, #0]
	vldr s15, [sp, #0]
	add sp, sp, #16
.Lgk199_48:
	sub sp, sp, #16
	vstmia sp, {s8-s11}
	vldr s8, [sp, #8]
	vldr s9, [sp, #0]
	vldr s10, [sp, #4]
	vldr s11, [sp, #0]
	add sp, sp, #16
.Lgk199_49:
	vmul.f32 s12, s12, s8
	vmul.f32 s13, s13, s9
	vmul.f32 s14, s14, s10
	vmul.f32 s15, s15, s11
.Lgk199_50:
.Lgk199_51:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s8, [sp, #4]
	vldr s9, [sp, #8]
	vldr s10, [sp, #0]
	vldr s11, [sp, #0]
	add sp, sp, #16
.Lgk199_52:
	sub sp, sp, #16
	vstmia sp, {s24-s27}
	vldr s0, [sp, #8]
	vldr s1, [sp, #0]
	vldr s2, [sp, #4]
	vldr s3, [sp, #0]
	add sp, sp, #16
.Lgk199_53:
	vmul.f32 s8, s8, s0
	vmul.f32 s9, s9, s1
	vmul.f32 s10, s10, s2
	vmul.f32 s11, s11, s3
.Lgk199_54:
	vsub.f32 s8, s12, s8
	vsub.f32 s9, s13, s9
	vsub.f32 s10, s14, s10
	vsub.f32 s11, s15, s11
.Lgk199_55:
.Lgk199_56:
	vmov.f32 s12, s4
	vmov.f32 s13, s4
	vmov.f32 s14, s4
	vmov.f32 s15, s4
.Lgk199_57:
	vmul.f32 s12, s24, s12
	vmul.f32 s13, s25, s13
	vmul.f32 s14, s26, s14
	vmul.f32 s15, s27, s15
.Lgk199_58:
	vmov.f32 s7, s15
.Lgk199_59:
	vmov.f32 s12, s8
	vmov.f32 s13, s8
	vmov.f32 s14, s8
	vmov.f32 s15, s8
.Lgk199_60:
	vmul.f32 s12, s24, s12
	vmul.f32 s13, s25, s13
	vmul.f32 s14, s26, s14
	vmul.f32 s15, s27, s15
.Lgk199_61:
	vmov.f32 s11, s15
.Lgk199_62:
	vmul.f32 s12, s4, s20
	vmul.f32 s13, s5, s21
	vmul.f32 s14, s6, s22
	vmul.f32 s15, s7, s23
.Lgk199_63:
	vmul.f32 s8, s8, s16
	vmul.f32 s9, s9, s17
	vmul.f32 s10, s10, s18
	vmul.f32 s11, s11, s19
.Lgk199_64:
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
.Lgk199_65:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk199_66:
	mov r0, r4
.Lgk199_67:
.Lgk199_68:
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
.Lgk200_0:
.Lgk200_1:
	mov r4, r0
.Lgk200_2:
.Lgk200_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk200_4:
.Lgk200_5:
	ldr r3, =0x0
.Lgk200_6:
.Lgk200_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk200_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk200_9:
	ldr r3, =0x0
.Lgk200_10:
.Lgk200_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk200_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk200_13:
	ldr r3, =0x0
.Lgk200_14:
.Lgk200_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk200_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk200_17:
	ldr r3, =0x0
.Lgk200_18:
.Lgk200_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk200_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk200_21:
.Lgk200_22:
.Lgk200_23:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk200_24:
	mov r0, r5
.Lgk200_25:
.Lgk200_26:
.Lgk200_27:
	add r12, r10, r3
	blx r12
.Lgk200_28:
.Lgk200_29:
.Lgk200_30:
.Lgk200_31:
	add r12, r10, r5
	vldmia r12, {s12-s15}
.Lgk200_32:
.Lgk200_33:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk200_34:
.Lgk200_35:
	mov r0, r4
.Lgk200_36:
.Lgk200_37:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_vector_x_quaternion_bang, .-gkfn_vector_x_quaternion_bang
	.ltorg

	.global gkfn_vector_y_quaternion_bang
	.type gkfn_vector_y_quaternion_bang, %function
gkfn_vector_y_quaternion_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk201_0:
.Lgk201_1:
	mov r4, r0
.Lgk201_2:
.Lgk201_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk201_4:
.Lgk201_5:
	ldr r3, =0x0
.Lgk201_6:
.Lgk201_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk201_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk201_9:
	ldr r3, =0x0
.Lgk201_10:
.Lgk201_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk201_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk201_13:
	ldr r3, =0x0
.Lgk201_14:
.Lgk201_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk201_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk201_17:
	ldr r3, =0x0
.Lgk201_18:
.Lgk201_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk201_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk201_21:
.Lgk201_22:
.Lgk201_23:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk201_24:
	mov r0, r5
.Lgk201_25:
.Lgk201_26:
.Lgk201_27:
	add r12, r10, r3
	blx r12
.Lgk201_28:
.Lgk201_29:
	ldr r3, =0x10
.Lgk201_30:
	add r3, r3, r5
.Lgk201_31:
.Lgk201_32:
	add r12, r10, r3
	vldmia r12, {s12-s15}
.Lgk201_33:
.Lgk201_34:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk201_35:
.Lgk201_36:
	mov r0, r4
.Lgk201_37:
.Lgk201_38:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_vector_y_quaternion_bang, .-gkfn_vector_y_quaternion_bang
	.ltorg

	.global gkfn_vector_z_quaternion_bang
	.type gkfn_vector_z_quaternion_bang, %function
gkfn_vector_z_quaternion_bang:
	push {r4, r5, lr}
	sub sp, sp, #64
.Lgk202_0:
.Lgk202_1:
	mov r4, r0
.Lgk202_2:
.Lgk202_3:
	mov r5, sp
	sub r5, r5, r10
.Lgk202_4:
.Lgk202_5:
	ldr r3, =0x0
.Lgk202_6:
.Lgk202_7:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk202_8:
	add r12, r10, r5
	vstmia r12, {s12-s15}
.Lgk202_9:
	ldr r3, =0x0
.Lgk202_10:
.Lgk202_11:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk202_12:
	add r12, r10, r5
	add r12, r12, #16
	vstmia r12, {s12-s15}
.Lgk202_13:
	ldr r3, =0x0
.Lgk202_14:
.Lgk202_15:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk202_16:
	add r12, r10, r5
	add r12, r12, #32
	vstmia r12, {s12-s15}
.Lgk202_17:
	ldr r3, =0x0
.Lgk202_18:
.Lgk202_19:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk202_20:
	add r12, r10, r5
	add r12, r12, #48
	vstmia r12, {s12-s15}
.Lgk202_21:
.Lgk202_22:
.Lgk202_23:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk202_24:
	mov r0, r5
.Lgk202_25:
.Lgk202_26:
.Lgk202_27:
	add r12, r10, r3
	blx r12
.Lgk202_28:
.Lgk202_29:
	ldr r3, =0x20
.Lgk202_30:
	add r3, r3, r5
.Lgk202_31:
.Lgk202_32:
	add r12, r10, r3
	vldmia r12, {s12-s15}
.Lgk202_33:
.Lgk202_34:
	add r12, r10, r4
	vstmia r12, {s12-s15}
.Lgk202_35:
.Lgk202_36:
	mov r0, r4
.Lgk202_37:
.Lgk202_38:
	add sp, sp, #64
	pop {r4, r5, pc}
	.size gkfn_vector_z_quaternion_bang, .-gkfn_vector_z_quaternion_bang
	.ltorg

	.global gkfn_quaternion_y_angle
	.type gkfn_quaternion_y_angle, %function
gkfn_quaternion_y_angle:
	push {lr}
	sub sp, sp, #16
.Lgk203_0:
.Lgk203_1:
	mov r1, r0
.Lgk203_2:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk203_3:
	mov r0, sp
	sub r0, r0, r10
.Lgk203_4:
.Lgk203_5:
.Lgk203_6:
.Lgk203_7:
	add r12, r10, r3
	blx r12
.Lgk203_8:
.Lgk203_9:
.Lgk203_10:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk203_11:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk203_12:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk203_13:
	vmov r0, s12
.Lgk203_14:
	vmov r1, s8
.Lgk203_15:
.Lgk203_16:
	add r12, r10, r3
	blx r12
.Lgk203_17:
.Lgk203_18:
.Lgk203_19:
.Lgk203_20:
.Lgk203_21:
	add sp, sp, #16
	pop {pc}
	.size gkfn_quaternion_y_angle, .-gkfn_quaternion_y_angle
	.ltorg

	.global gkfn_quaternion_vector_y_angle
	.type gkfn_quaternion_vector_y_angle, %function
gkfn_quaternion_vector_y_angle:
	push {r4, r5, lr}
.Lgk204_0:
.Lgk204_1:
.Lgk204_2:
	mov r5, r1
.Lgk204_3:
	ldr r12, =__gk_symoff_quaternion_y_angle
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk204_4:
.Lgk204_5:
.Lgk204_6:
	add r12, r10, r3
	blx r12
.Lgk204_7:
	mov r4, r0
.Lgk204_8:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk204_9:
	add r12, r10, r5
	vldr s12, [r12]
.Lgk204_10:
	add r12, r10, r5
	add r12, r12, #8
	vldr s8, [r12]
.Lgk204_11:
	vmov r0, s12
.Lgk204_12:
	vmov r1, s8
.Lgk204_13:
.Lgk204_14:
	add r12, r10, r3
	blx r12
.Lgk204_15:
.Lgk204_16:
	vmov s12, r4
.Lgk204_17:
	vmov s8, r0
.Lgk204_18:
	ldr r12, =__gk_symoff_deg_diff
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk204_19:
	vmov r0, s12
.Lgk204_20:
	vmov r1, s8
.Lgk204_21:
.Lgk204_22:
	add r12, r10, r3
	blx r12
.Lgk204_23:
.Lgk204_24:
.Lgk204_25:
.Lgk204_26:
.Lgk204_27:
	pop {r4, r5, pc}
	.size gkfn_quaternion_vector_y_angle, .-gkfn_quaternion_vector_y_angle
	.ltorg

	.global gkfn_quaternion_rotate_local_x_bang
	.type gkfn_quaternion_rotate_local_x_bang, %function
gkfn_quaternion_rotate_local_x_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk205_0:
.Lgk205_1:
	mov r4, r0
.Lgk205_2:
	mov r5, r1
.Lgk205_3:
.Lgk205_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk205_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk205_6:
.Lgk205_7:
	ldr r1, =0x0
.Lgk205_8:
.Lgk205_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk205_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk205_11:
.Lgk205_12:
	ldr r1, =0xc660
.Lgk205_13:
.Lgk205_14:
.Lgk205_15:
.Lgk205_16:
.Lgk205_17:
	add r12, r10, r3
	blx r12
.Lgk205_18:
.Lgk205_19:
	mov r2, r0
.Lgk205_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk205_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk205_22:
	mov r0, r4
.Lgk205_23:
	mov r1, r5
.Lgk205_24:
.Lgk205_25:
.Lgk205_26:
	add r12, r10, r3
	blx r12
.Lgk205_27:
.Lgk205_28:
.Lgk205_29:
.Lgk205_30:
	add r12, r10, r6
	blx r12
.Lgk205_31:
.Lgk205_32:
.Lgk205_33:
.Lgk205_34:
.Lgk205_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_local_x_bang, .-gkfn_quaternion_rotate_local_x_bang
	.ltorg

	.global gkfn_quaternion_rotate_local_y_bang
	.type gkfn_quaternion_rotate_local_y_bang, %function
gkfn_quaternion_rotate_local_y_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk206_0:
.Lgk206_1:
	mov r4, r0
.Lgk206_2:
	mov r5, r1
.Lgk206_3:
.Lgk206_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk206_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk206_6:
.Lgk206_7:
	ldr r1, =0x0
.Lgk206_8:
.Lgk206_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk206_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk206_11:
.Lgk206_12:
	ldr r1, =0xc670
.Lgk206_13:
.Lgk206_14:
.Lgk206_15:
.Lgk206_16:
.Lgk206_17:
	add r12, r10, r3
	blx r12
.Lgk206_18:
.Lgk206_19:
	mov r2, r0
.Lgk206_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk206_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk206_22:
	mov r0, r4
.Lgk206_23:
	mov r1, r5
.Lgk206_24:
.Lgk206_25:
.Lgk206_26:
	add r12, r10, r3
	blx r12
.Lgk206_27:
.Lgk206_28:
.Lgk206_29:
.Lgk206_30:
	add r12, r10, r6
	blx r12
.Lgk206_31:
.Lgk206_32:
.Lgk206_33:
.Lgk206_34:
.Lgk206_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_local_y_bang, .-gkfn_quaternion_rotate_local_y_bang
	.ltorg

	.global gkfn_quaternion_rotate_local_z_bang
	.type gkfn_quaternion_rotate_local_z_bang, %function
gkfn_quaternion_rotate_local_z_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk207_0:
.Lgk207_1:
	mov r4, r0
.Lgk207_2:
	mov r5, r1
.Lgk207_3:
.Lgk207_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk207_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk207_6:
.Lgk207_7:
	ldr r1, =0x0
.Lgk207_8:
.Lgk207_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk207_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk207_11:
.Lgk207_12:
	ldr r1, =0xc680
.Lgk207_13:
.Lgk207_14:
.Lgk207_15:
.Lgk207_16:
.Lgk207_17:
	add r12, r10, r3
	blx r12
.Lgk207_18:
.Lgk207_19:
	mov r2, r0
.Lgk207_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk207_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk207_22:
	mov r0, r4
.Lgk207_23:
	mov r1, r5
.Lgk207_24:
.Lgk207_25:
.Lgk207_26:
	add r12, r10, r3
	blx r12
.Lgk207_27:
.Lgk207_28:
.Lgk207_29:
.Lgk207_30:
	add r12, r10, r6
	blx r12
.Lgk207_31:
.Lgk207_32:
.Lgk207_33:
.Lgk207_34:
.Lgk207_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_local_z_bang, .-gkfn_quaternion_rotate_local_z_bang
	.ltorg

	.global gkfn_quaternion_rotate_y_bang
	.type gkfn_quaternion_rotate_y_bang, %function
gkfn_quaternion_rotate_y_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #16
.Lgk208_0:
.Lgk208_1:
	mov r5, r0
.Lgk208_2:
	mov r4, r1
.Lgk208_3:
.Lgk208_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk208_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk208_6:
.Lgk208_7:
	ldr r1, =0x0
.Lgk208_8:
.Lgk208_9:
	vmov s12, r1
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk208_10:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk208_11:
.Lgk208_12:
	ldr r1, =0xc690
.Lgk208_13:
.Lgk208_14:
.Lgk208_15:
.Lgk208_16:
.Lgk208_17:
	add r12, r10, r3
	blx r12
.Lgk208_18:
.Lgk208_19:
	mov r1, r0
.Lgk208_20:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk208_21:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk208_22:
	mov r0, r5
.Lgk208_23:
.Lgk208_24:
	mov r2, r4
.Lgk208_25:
.Lgk208_26:
	add r12, r10, r3
	blx r12
.Lgk208_27:
.Lgk208_28:
.Lgk208_29:
.Lgk208_30:
	add r12, r10, r6
	blx r12
.Lgk208_31:
.Lgk208_32:
.Lgk208_33:
.Lgk208_34:
.Lgk208_35:
	add sp, sp, #16
	pop {r4, r5, r6, pc}
	.size gkfn_quaternion_rotate_y_bang, .-gkfn_quaternion_rotate_y_bang
	.ltorg

	.global gkfn_quaternion_rotate_x_bang
	.type gkfn_quaternion_rotate_x_bang, %function
gkfn_quaternion_rotate_x_bang:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #32
.Lgk209_0:
.Lgk209_1:
	mov r5, r0
.Lgk209_2:
	mov r4, r1
.Lgk209_3:
	mov r6, r2
.Lgk209_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r7, [r10, r12]
.Lgk209_5:
	mov r8, sp
	sub r8, r8, r10
.Lgk209_6:
.Lgk209_7:
	ldr r3, =0x0
.Lgk209_8:
.Lgk209_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk209_10:
	add r12, r10, r8
	vstmia r12, {s12-s15}
.Lgk209_11:
.Lgk209_12:
	ldr r12, =__gk_symoff_vector_x_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk209_13:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk209_14:
.Lgk209_15:
	ldr r2, =0x0
.Lgk209_16:
.Lgk209_17:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk209_18:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk209_19:
.Lgk209_20:
.Lgk209_21:
	mov r1, r4
.Lgk209_22:
.Lgk209_23:
	add r12, r10, r3
	blx r12
.Lgk209_24:
	mov r1, r0
.Lgk209_25:
	mov r0, r8
.Lgk209_26:
.Lgk209_27:
	mov r2, r6
.Lgk209_28:
.Lgk209_29:
	add r12, r10, r7
	blx r12
.Lgk209_30:
.Lgk209_31:
	mov r1, r0
.Lgk209_32:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk209_33:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk209_34:
	mov r0, r5
.Lgk209_35:
.Lgk209_36:
	mov r2, r4
.Lgk209_37:
.Lgk209_38:
	add r12, r10, r3
	blx r12
.Lgk209_39:
.Lgk209_40:
.Lgk209_41:
.Lgk209_42:
	add r12, r10, r6
	blx r12
.Lgk209_43:
.Lgk209_44:
.Lgk209_45:
.Lgk209_46:
.Lgk209_47:
	add sp, sp, #32
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_rotate_x_bang, .-gkfn_quaternion_rotate_x_bang
	.ltorg

	.global gkfn_quaternion_rotate_z_bang
	.type gkfn_quaternion_rotate_z_bang, %function
gkfn_quaternion_rotate_z_bang:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #32
.Lgk210_0:
.Lgk210_1:
	mov r5, r0
.Lgk210_2:
	mov r4, r1
.Lgk210_3:
	mov r6, r2
.Lgk210_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r7, [r10, r12]
.Lgk210_5:
	mov r8, sp
	sub r8, r8, r10
.Lgk210_6:
.Lgk210_7:
	ldr r3, =0x0
.Lgk210_8:
.Lgk210_9:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk210_10:
	add r12, r10, r8
	vstmia r12, {s12-s15}
.Lgk210_11:
.Lgk210_12:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk210_13:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk210_14:
.Lgk210_15:
	ldr r2, =0x0
.Lgk210_16:
.Lgk210_17:
	vmov s12, r2
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk210_18:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk210_19:
.Lgk210_20:
.Lgk210_21:
	mov r1, r4
.Lgk210_22:
.Lgk210_23:
	add r12, r10, r3
	blx r12
.Lgk210_24:
	mov r1, r0
.Lgk210_25:
	mov r0, r8
.Lgk210_26:
.Lgk210_27:
	mov r2, r6
.Lgk210_28:
.Lgk210_29:
	add r12, r10, r7
	blx r12
.Lgk210_30:
.Lgk210_31:
	mov r1, r0
.Lgk210_32:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk210_33:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk210_34:
	mov r0, r5
.Lgk210_35:
.Lgk210_36:
	mov r2, r4
.Lgk210_37:
.Lgk210_38:
	add r12, r10, r3
	blx r12
.Lgk210_39:
.Lgk210_40:
.Lgk210_41:
.Lgk210_42:
	add r12, r10, r6
	blx r12
.Lgk210_43:
.Lgk210_44:
.Lgk210_45:
.Lgk210_46:
.Lgk210_47:
	add sp, sp, #32
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_rotate_z_bang, .-gkfn_quaternion_rotate_z_bang
	.ltorg

	.global gkfn_quaternion_delta_y
	.type gkfn_quaternion_delta_y, %function
gkfn_quaternion_delta_y:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #32
.Lgk211_0:
.Lgk211_1:
	mov r3, r0
.Lgk211_2:
	mov r6, r1
.Lgk211_3:
	ldr r12, =__gk_symoff_acos
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk211_4:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r5, [r10, r12]
.Lgk211_5:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk211_6:
	mov r0, sp
	sub r0, r0, r10
.Lgk211_7:
.Lgk211_8:
	mov r1, r3
.Lgk211_9:
.Lgk211_10:
	add r12, r10, r2
	blx r12
.Lgk211_11:
	mov r7, r0
.Lgk211_12:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk211_13:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk211_14:
.Lgk211_15:
	mov r1, r6
.Lgk211_16:
.Lgk211_17:
	add r12, r10, r3
	blx r12
.Lgk211_18:
	mov r1, r0
.Lgk211_19:
	mov r0, r7
.Lgk211_20:
.Lgk211_21:
.Lgk211_22:
	add r12, r10, r5
	blx r12
.Lgk211_23:
.Lgk211_24:
.Lgk211_25:
.Lgk211_26:
	add r12, r10, r4
	blx r12
.Lgk211_27:
.Lgk211_28:
.Lgk211_29:
.Lgk211_30:
	add sp, sp, #32
	pop {r4, r5, r6, r7, pc}
	.size gkfn_quaternion_delta_y, .-gkfn_quaternion_delta_y
	.ltorg

	.global gkfn_quaternion_rotate_y_to_vector_bang
	.type gkfn_quaternion_rotate_y_to_vector_bang, %function
gkfn_quaternion_rotate_y_to_vector_bang:
	push {r4, r5, r6, r7, r8, lr}
	sub sp, sp, #56
.Lgk212_0:
.Lgk212_1:
	mov r5, r0
.Lgk212_2:
	mov r4, r1
.Lgk212_3:
.Lgk212_4:
	mov r7, r3
.Lgk212_5:
	mov r6, sp
	sub r6, r6, r10
.Lgk212_6:
.Lgk212_7:
	ldr r12, =__gk_symoff_vector_xz_normalize_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk212_8:
	add r0, sp, #16
	sub r0, r0, r10
.Lgk212_9:
.Lgk212_10:
.Lgk212_11:
	add r12, r10, r2
	vldr s12, [r12]
.Lgk212_12:
	add r12, r10, r0
	vstr s12, [r12]
.Lgk212_13:
	ldr r12, =gk_static_240
	vldr s12, [r12]
.Lgk212_14:
	add r12, r10, r0
	add r12, r12, #4
	vstr s12, [r12]
.Lgk212_15:
	add r12, r10, r2
	add r12, r12, #8
	vldr s12, [r12]
.Lgk212_16:
	add r12, r10, r0
	add r12, r12, #8
	vstr s12, [r12]
.Lgk212_17:
	ldr r12, =gk_static_241
	vldr s12, [r12]
.Lgk212_18:
	add r12, r10, r0
	add r12, r12, #12
	vstr s12, [r12]
.Lgk212_19:
	ldr r12, =gk_static_242
	vldr s12, [r12]
.Lgk212_20:
.Lgk212_21:
	vmov r1, s12
.Lgk212_22:
.Lgk212_23:
	add r12, r10, r3
	blx r12
.Lgk212_24:
.Lgk212_25:
	mov r3, r0
	str r3, [sp, #48]
.Lgk212_26:
	ldr r12, =__gk_symoff_quaternion_from_two_vectors_max_angle_bang
	add r12, r12, r11
	ldr r8, [r10, r12]
.Lgk212_27:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk212_28:
	add r0, sp, #32
	sub r0, r0, r10
.Lgk212_29:
.Lgk212_30:
.Lgk212_31:
	mov r1, r4
.Lgk212_32:
.Lgk212_33:
	add r12, r10, r3
	blx r12
.Lgk212_34:
	mov r1, r0
.Lgk212_35:
	mov r0, r6
.Lgk212_36:
.Lgk212_37:
	ldr r2, [sp, #48]
.Lgk212_38:
	mov r3, r7
.Lgk212_39:
.Lgk212_40:
	add r12, r10, r8
	blx r12
.Lgk212_41:
.Lgk212_42:
.Lgk212_43:
.Lgk212_44:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	ldr r7, [r10, r12]
.Lgk212_45:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk212_46:
	mov r0, r5
.Lgk212_47:
	mov r1, r6
.Lgk212_48:
	mov r2, r4
.Lgk212_49:
.Lgk212_50:
	add r12, r10, r3
	blx r12
.Lgk212_51:
.Lgk212_52:
.Lgk212_53:
.Lgk212_54:
	add r12, r10, r7
	blx r12
.Lgk212_55:
.Lgk212_56:
.Lgk212_57:
.Lgk212_58:
.Lgk212_59:
	add sp, sp, #56
	pop {r4, r5, r6, r7, r8, pc}
	.size gkfn_quaternion_rotate_y_to_vector_bang, .-gkfn_quaternion_rotate_y_to_vector_bang
	.ltorg

	.global gkfn_vector_rotate_y_bang
	.type gkfn_vector_rotate_y_bang, %function
gkfn_vector_rotate_y_bang:
	push {r4, r5, r6, lr}
	sub sp, sp, #80
.Lgk213_0:
.Lgk213_1:
	mov r4, r0
.Lgk213_2:
	mov r5, r1
.Lgk213_3:
.Lgk213_4:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk213_5:
	mov r0, sp
	sub r0, r0, r10
.Lgk213_6:
	ldr r1, =0xc6a0
.Lgk213_7:
.Lgk213_8:
.Lgk213_9:
.Lgk213_10:
.Lgk213_11:
	add r12, r10, r3
	blx r12
.Lgk213_12:
.Lgk213_13:
	add r6, sp, #16
	sub r6, r6, r10
.Lgk213_14:
	mov r1, r0
.Lgk213_15:
.Lgk213_16:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk213_17:
	mov r0, r6
.Lgk213_18:
.Lgk213_19:
.Lgk213_20:
	add r12, r10, r3
	blx r12
.Lgk213_21:
.Lgk213_22:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk213_23:
	mov r0, r4
.Lgk213_24:
	mov r1, r5
.Lgk213_25:
	mov r2, r6
.Lgk213_26:
.Lgk213_27:
	add r12, r10, r3
	blx r12
.Lgk213_28:
.Lgk213_29:
.Lgk213_30:
.Lgk213_31:
.Lgk213_32:
	add sp, sp, #80
	pop {r4, r5, r6, pc}
	.size gkfn_vector_rotate_y_bang, .-gkfn_vector_rotate_y_bang
	.ltorg

	.global gkfn_vector_y_angle
	.type gkfn_vector_y_angle, %function
gkfn_vector_y_angle:
	push {lr}
.Lgk214_0:
.Lgk214_1:
.Lgk214_2:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk214_3:
	add r12, r10, r0
	vldr s12, [r12]
.Lgk214_4:
	add r12, r10, r0
	add r12, r12, #8
	vldr s8, [r12]
.Lgk214_5:
	vmov r0, s12
.Lgk214_6:
	vmov r1, s8
.Lgk214_7:
.Lgk214_8:
	add r12, r10, r3
	blx r12
.Lgk214_9:
.Lgk214_10:
.Lgk214_11:
.Lgk214_12:
	pop {pc}
	.size gkfn_vector_y_angle, .-gkfn_vector_y_angle
	.ltorg

	.global gkfn_vector_x_angle
	.type gkfn_vector_x_angle, %function
gkfn_vector_x_angle:
	push {r4, lr}
	vpush {d8, d9}
.Lgk215_0:
.Lgk215_1:
.Lgk215_2:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk215_3:
	add r12, r10, r0
	add r12, r12, #4
	vldr s16, [r12]
.Lgk215_4:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk215_5:
.Lgk215_6:
.Lgk215_7:
	add r12, r10, r3
	blx r12
.Lgk215_8:
	mov r1, r0
.Lgk215_9:
	vmov r0, s16
.Lgk215_10:
.Lgk215_11:
.Lgk215_12:
	add r12, r10, r4
	blx r12
.Lgk215_13:
.Lgk215_14:
.Lgk215_15:
.Lgk215_16:
	vpop {d8, d9}
	pop {r4, pc}
	.size gkfn_vector_x_angle, .-gkfn_vector_x_angle
	.ltorg

	.global gkfn_quaterion_lt_rotate_y_vector
	.type gkfn_quaterion_lt_rotate_y_vector, %function
gkfn_quaterion_lt_rotate_y_vector:
	push {r4, r5, r6, lr}
.Lgk216_0:
.Lgk216_1:
	mov r5, r0
.Lgk216_2:
.Lgk216_3:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	ldr r4, [r10, r12]
.Lgk216_4:
	ldr r6, =0xc6b0
.Lgk216_5:
	ldr r12, =__gk_symoff_vector_y_angle
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk216_6:
	mov r0, r1
.Lgk216_7:
.Lgk216_8:
	add r12, r10, r3
	blx r12
.Lgk216_9:
	mov r2, r0
.Lgk216_10:
	mov r0, r5
.Lgk216_11:
	mov r1, r6
.Lgk216_12:
.Lgk216_13:
.Lgk216_14:
	add r12, r10, r4
	blx r12
.Lgk216_15:
.Lgk216_16:
.Lgk216_17:
.Lgk216_18:
	pop {r4, r5, r6, pc}
	.size gkfn_quaterion_lt_rotate_y_vector, .-gkfn_quaterion_lt_rotate_y_vector
	.ltorg

	.global gkfn_quaternion_validate
	.type gkfn_quaternion_validate, %function
gkfn_quaternion_validate:
	push {lr}
.Lgk217_0:
.Lgk217_1:
.Lgk217_2:
.Lgk217_3:
	ldr r12, =__gk_symoff_quaternion_norm
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_4:
.Lgk217_5:
.Lgk217_6:
	add r12, r10, r3
	blx r12
.Lgk217_7:
.Lgk217_8:
	vmov s12, r0
.Lgk217_9:
	ldr r12, =gk_static_243
	vldr s8, [r12]
.Lgk217_10:
	mov r3, r11
.Lgk217_11:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk217_14
.Lgk217_12:
	add r3, r11, #8
.Lgk217_13:
.Lgk217_14:
.Lgk217_15:
	mov r2, r11
.Lgk217_16:
	cmp r3, r2
	bne .Lgk217_23
.Lgk217_17:
	ldr r12, =gk_static_244
	vldr s8, [r12]
.Lgk217_18:
	mov r3, r11
.Lgk217_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk217_22
.Lgk217_20:
	add r3, r11, #8
.Lgk217_21:
.Lgk217_22:
.Lgk217_23:
	mov r2, r11
.Lgk217_24:
	cmp r3, r2
	beq .Lgk217_71
.Lgk217_25:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_26:
	add r0, r11, #8
.Lgk217_27:
	ldr r1, =0xc6c0
.Lgk217_28:
.Lgk217_29:
.Lgk217_30:
	vmov r2, s12
.Lgk217_31:
.Lgk217_32:
	add r12, r10, r3
	blx r12
.Lgk217_33:
.Lgk217_34:
	mov r3, r9
.Lgk217_35:
	mov r2, r11
.Lgk217_36:
	cmp r3, r2
	beq .Lgk217_46
.Lgk217_37:
	ldr r12, =__gk_symoff_type_type_q
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_38:
	ldr r0, [r10, r9]
.Lgk217_39:
	ldr r12, =__gk_symoff_process_tree
	add r12, r12, r11
	ldr r1, [r10, r12]
.Lgk217_40:
.Lgk217_41:
.Lgk217_42:
.Lgk217_43:
	add r12, r10, r3
	blx r12
.Lgk217_44:
.Lgk217_45:
	mov r3, r0
.Lgk217_46:
	mov r2, r11
.Lgk217_47:
	cmp r3, r2
	beq .Lgk217_60
.Lgk217_48:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_49:
	add r0, r11, #8
.Lgk217_50:
	ldr r1, =0xc700
.Lgk217_51:
	add r12, r10, r9
	ldr r2, [r12, #4]
.Lgk217_52:
.Lgk217_53:
.Lgk217_54:
.Lgk217_55:
.Lgk217_56:
	add r12, r10, r3
	blx r12
.Lgk217_57:
.Lgk217_58:
.Lgk217_59:
	b .Lgk217_69
.Lgk217_60:
	ldr r12, =__gk_symoff_format
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk217_61:
	add r0, r11, #8
.Lgk217_62:
	ldr r1, =0xc710
.Lgk217_63:
.Lgk217_64:
.Lgk217_65:
.Lgk217_66:
	add r12, r10, r3
	blx r12
.Lgk217_67:
.Lgk217_68:
.Lgk217_69:
.Lgk217_70:
	b .Lgk217_72
.Lgk217_71:
	mov r0, r11
.Lgk217_72:
.Lgk217_73:
	ldr r3, =0x0
.Lgk217_74:
.Lgk217_75:
	pop {pc}
	.size gkfn_quaternion_validate, .-gkfn_quaternion_validate
	.ltorg

	.global gkfn_quaternion_xz_angle
	.type gkfn_quaternion_xz_angle, %function
gkfn_quaternion_xz_angle:
	push {r4, r5, lr}
	sub sp, sp, #80
.Lgk218_0:
.Lgk218_1:
	mov r1, r0
.Lgk218_2:
	mov r5, sp
	sub r5, r5, r10
.Lgk218_3:
	add r4, sp, #64
	sub r4, r4, r10
.Lgk218_4:
.Lgk218_5:
.Lgk218_6:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk218_7:
	mov r0, r5
.Lgk218_8:
.Lgk218_9:
.Lgk218_10:
	add r12, r10, r3
	blx r12
.Lgk218_11:
.Lgk218_12:
	mov r3, r4
.Lgk218_13:
	ldr r12, =gk_static_245
	vldr s12, [r12]
.Lgk218_14:
	add r12, r10, r3
	vstr s12, [r12]
.Lgk218_15:
	ldr r12, =gk_static_246
	vldr s12, [r12]
.Lgk218_16:
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk218_17:
	ldr r12, =gk_static_247
	vldr s12, [r12]
.Lgk218_18:
	add r12, r10, r3
	add r12, r12, #8
	vstr s12, [r12]
.Lgk218_19:
	ldr r12, =gk_static_248
	vldr s12, [r12]
.Lgk218_20:
	add r12, r10, r3
	add r12, r12, #12
	vstr s12, [r12]
.Lgk218_21:
.Lgk218_22:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk218_23:
	mov r0, r4
.Lgk218_24:
	mov r1, r4
.Lgk218_25:
	mov r2, r5
.Lgk218_26:
.Lgk218_27:
	add r12, r10, r3
	blx r12
.Lgk218_28:
.Lgk218_29:
	ldr r12, =__gk_symoff_vector_y_angle
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk218_30:
	mov r0, r4
.Lgk218_31:
.Lgk218_32:
	add r12, r10, r3
	blx r12
.Lgk218_33:
.Lgk218_34:
.Lgk218_35:
.Lgk218_36:
.Lgk218_37:
	add sp, sp, #80
	pop {r4, r5, pc}
	.size gkfn_quaternion_xz_angle, .-gkfn_quaternion_xz_angle
	.ltorg

	.global gkfn_radmod
	.type gkfn_radmod, %function
gkfn_radmod:
	push {lr}
.Lgk219_0:
.Lgk219_1:
.Lgk219_2:
	ldr r3, =0x40490fda
.Lgk219_3:
.Lgk219_4:
	vmov s12, r3
.Lgk219_5:
.Lgk219_6:
	vmov s8, r0
.Lgk219_7:
	vadd.f32 s12, s12, s8
.Lgk219_8:
.Lgk219_9:
	ldr r12, =gk_static_249
	vldr s8, [r12]
.Lgk219_10:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk219_28
.Lgk219_11:
	ldr r3, =0xc0490fda
.Lgk219_12:
.Lgk219_13:
	vmov s8, r3
.Lgk219_14:
.Lgk219_15:
	vmov.f32 s4, s12
.Lgk219_16:
	ldr r12, =gk_static_250
	vldr s0, [r12]
.Lgk219_17:
.Lgk219_18:
	vdiv.f32 s12, s12, s0
.Lgk219_19:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk219_20:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk219_21:
.Lgk219_22:
	ldr r12, =gk_static_251
	vldr s0, [r12]
.Lgk219_23:
	vmul.f32 s12, s12, s0
.Lgk219_24:
	vsub.f32 s4, s4, s12
.Lgk219_25:
	vadd.f32 s8, s8, s4
.Lgk219_26:
	vmov r0, s8
.Lgk219_27:
	b .Lgk219_44
.Lgk219_28:
	ldr r3, =0x40490fda
.Lgk219_29:
.Lgk219_30:
	vmov s8, r3
.Lgk219_31:
.Lgk219_32:
	vmov.f32 s4, s12
.Lgk219_33:
	ldr r12, =gk_static_252
	vldr s0, [r12]
.Lgk219_34:
.Lgk219_35:
	vdiv.f32 s12, s12, s0
.Lgk219_36:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk219_37:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk219_38:
.Lgk219_39:
	ldr r12, =gk_static_253
	vldr s0, [r12]
.Lgk219_40:
	vmul.f32 s12, s12, s0
.Lgk219_41:
	vsub.f32 s4, s4, s12
.Lgk219_42:
	vadd.f32 s8, s8, s4
.Lgk219_43:
	vmov r0, s8
.Lgk219_44:
.Lgk219_45:
.Lgk219_46:
.Lgk219_47:
	pop {pc}
	.size gkfn_radmod, .-gkfn_radmod
	.ltorg

	.global gkfn_deg_
	.type gkfn_deg_, %function
gkfn_deg_:
	push {lr}
.Lgk220_0:
.Lgk220_1:
.Lgk220_2:
.Lgk220_3:
	vmov s12, r0
.Lgk220_4:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk220_5:
.Lgk220_6:
	lsl r3, r3, #16
.Lgk220_7:
.Lgk220_8:
	vmov s12, r1
.Lgk220_9:
	vcvt.s32.f32 s12, s12
	vmov r2, s12
.Lgk220_10:
.Lgk220_11:
	lsl r2, r2, #16
.Lgk220_12:
	sub r3, r3, r2
.Lgk220_13:
.Lgk220_14:
	asr r3, r3, #16
.Lgk220_15:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk220_16:
	vmov r0, s12
.Lgk220_17:
.Lgk220_18:
.Lgk220_19:
	pop {pc}
	.size gkfn_deg_, .-gkfn_deg_
	.ltorg

	.global gkfn_deg_diff
	.type gkfn_deg_diff, %function
gkfn_deg_diff:
	push {lr}
.Lgk221_0:
.Lgk221_1:
.Lgk221_2:
.Lgk221_3:
	vmov s12, r1
.Lgk221_4:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk221_5:
.Lgk221_6:
	lsl r3, r3, #16
.Lgk221_7:
.Lgk221_8:
	vmov s12, r0
.Lgk221_9:
	vcvt.s32.f32 s12, s12
	vmov r2, s12
.Lgk221_10:
.Lgk221_11:
	lsl r2, r2, #16
.Lgk221_12:
	sub r3, r3, r2
.Lgk221_13:
.Lgk221_14:
	asr r3, r3, #16
.Lgk221_15:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk221_16:
	vmov r0, s12
.Lgk221_17:
.Lgk221_18:
.Lgk221_19:
	pop {pc}
	.size gkfn_deg_diff, .-gkfn_deg_diff
	.ltorg

	.global gkfn_deg_seek
	.type gkfn_deg_seek, %function
gkfn_deg_seek:
	push {r4, r5, r6, r7, lr}
.Lgk222_0:
.Lgk222_1:
.Lgk222_2:
.Lgk222_3:
.Lgk222_4:
	vmov s12, r0
.Lgk222_5:
	vcvt.s32.f32 s12, s12
	vmov r5, s12
.Lgk222_6:
.Lgk222_7:
	lsl r5, r5, #16
.Lgk222_8:
	vmov s12, r1
.Lgk222_9:
	vcvt.s32.f32 s12, s12
	vmov r4, s12
.Lgk222_10:
.Lgk222_11:
	lsl r4, r4, #16
.Lgk222_12:
.Lgk222_13:
.Lgk222_14:
	vmov s12, r2
.Lgk222_15:
	vcvt.s32.f32 s12, s12
	vmov r6, s12
.Lgk222_16:
.Lgk222_17:
	lsl r6, r6, #16
.Lgk222_18:
.Lgk222_19:
	mov r7, r4
.Lgk222_20:
	sub r7, r7, r5
.Lgk222_21:
.Lgk222_22:
	ldr r12, =__gk_symoff_abs
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk222_23:
	mov r0, r7
.Lgk222_24:
.Lgk222_25:
	add r12, r10, r3
	blx r12
.Lgk222_26:
.Lgk222_27:
.Lgk222_28:
	ldr r3, =0x0
.Lgk222_29:
	cmp r0, r3
	bge .Lgk222_34
.Lgk222_30:
.Lgk222_31:
	add r5, r5, r6
.Lgk222_32:
	mov r4, r5
.Lgk222_33:
	b .Lgk222_46
.Lgk222_34:
	cmp r6, r0
	blt .Lgk222_37
.Lgk222_35:
.Lgk222_36:
	b .Lgk222_46
.Lgk222_37:
	ldr r3, =0x0
.Lgk222_38:
	cmp r7, r3
	blt .Lgk222_43
.Lgk222_39:
.Lgk222_40:
	add r5, r5, r6
.Lgk222_41:
	mov r4, r5
.Lgk222_42:
	b .Lgk222_46
.Lgk222_43:
.Lgk222_44:
	sub r5, r5, r6
.Lgk222_45:
	mov r4, r5
.Lgk222_46:
.Lgk222_47:
.Lgk222_48:
.Lgk222_49:
.Lgk222_50:
.Lgk222_51:
	asr r4, r4, #16
.Lgk222_52:
	vmov s12, r4
	vcvt.f32.s32 s12, s12
.Lgk222_53:
.Lgk222_54:
	vmov r0, s12
.Lgk222_55:
.Lgk222_56:
.Lgk222_57:
	pop {r4, r5, r6, r7, pc}
	.size gkfn_deg_seek, .-gkfn_deg_seek
	.ltorg

	.global gkfn_deg_seek_smooth
	.type gkfn_deg_seek_smooth, %function
gkfn_deg_seek_smooth:
	push {r4, r5, r6, lr}
.Lgk223_0:
.Lgk223_1:
	mov r4, r0
.Lgk223_2:
.Lgk223_3:
	mov r5, r2
.Lgk223_4:
	mov r6, r3
.Lgk223_5:
	ldr r12, =__gk_symoff_deg_
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk223_6:
	mov r0, r1
.Lgk223_7:
	mov r1, r4
.Lgk223_8:
.Lgk223_9:
	add r12, r10, r3
	blx r12
.Lgk223_10:
.Lgk223_11:
	vmov s12, r0
.Lgk223_12:
.Lgk223_13:
	vmov s8, r6
.Lgk223_14:
	vmul.f32 s12, s12, s8
.Lgk223_15:
.Lgk223_16:
	ldr r3, =0x0
.Lgk223_17:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk223_18:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk223_23
.Lgk223_19:
	ldr r12, =gk_static_254
	vldr s8, [r12]
.Lgk223_20:
	vsub.f32 s8, s8, s12
.Lgk223_21:
	vmov r3, s8
.Lgk223_22:
	b .Lgk223_24
.Lgk223_23:
	vmov r3, s12
.Lgk223_24:
	vmov s8, r5
.Lgk223_25:
	vmov s4, r3
.Lgk223_26:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	bge .Lgk223_38
.Lgk223_27:
	ldr r12, =gk_static_255
	vldr s8, [r12]
.Lgk223_28:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk223_31
.Lgk223_29:
.Lgk223_30:
	b .Lgk223_35
.Lgk223_31:
	ldr r12, =gk_static_256
	vldr s12, [r12]
.Lgk223_32:
	vmov s8, r5
.Lgk223_33:
	vsub.f32 s12, s12, s8
.Lgk223_34:
	vmov r5, s12
.Lgk223_35:
	vmov s12, r5
.Lgk223_36:
.Lgk223_37:
	b .Lgk223_39
.Lgk223_38:
	mov r5, r11
.Lgk223_39:
	vmov s8, r4
.Lgk223_40:
.Lgk223_41:
	vadd.f32 s8, s8, s12
.Lgk223_42:
.Lgk223_43:
	vmov r0, s8
.Lgk223_44:
.Lgk223_45:
.Lgk223_46:
	pop {r4, r5, r6, pc}
	.size gkfn_deg_seek_smooth, .-gkfn_deg_seek_smooth
	.ltorg

	.global gkfn_deg_lerp_clamp
	.type gkfn_deg_lerp_clamp, %function
gkfn_deg_lerp_clamp:
	push {lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk224_0:
.Lgk224_1:
.Lgk224_2:
.Lgk224_3:
.Lgk224_4:
	ldr r12, =gk_static_257
	vldr s12, [r12]
.Lgk224_5:
	vmov s8, r2
.Lgk224_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk224_9
.Lgk224_7:
.Lgk224_8:
	b .Lgk224_34
.Lgk224_9:
	vmov s12, r2
.Lgk224_10:
	ldr r12, =gk_static_258
	vldr s8, [r12]
.Lgk224_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk224_14
.Lgk224_12:
	mov r0, r1
.Lgk224_13:
	b .Lgk224_34
.Lgk224_14:
	vmov s16, r0
.Lgk224_15:
.Lgk224_16:
	vmov s20, r2
.Lgk224_17:
.Lgk224_18:
	ldr r12, =__gk_symoff_deg_diff
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk224_19:
.Lgk224_20:
.Lgk224_21:
.Lgk224_22:
	add r12, r10, r3
	blx r12
.Lgk224_23:
.Lgk224_24:
	vmov s12, r0
.Lgk224_25:
	vmul.f32 s20, s20, s12
.Lgk224_26:
	vadd.f32 s16, s16, s20
.Lgk224_27:
	vcvt.s32.f32 s16, s16
	vmov r3, s16
.Lgk224_28:
.Lgk224_29:
	lsl r3, r3, #16
.Lgk224_30:
.Lgk224_31:
	asr r3, r3, #16
.Lgk224_32:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk224_33:
	vmov r0, s12
.Lgk224_34:
.Lgk224_35:
.Lgk224_36:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_deg_lerp_clamp, .-gkfn_deg_lerp_clamp
	.ltorg

	.global gkfn_sin
	.type gkfn_sin, %function
gkfn_sin:
	push {lr}
.Lgk225_0:
.Lgk225_1:
.Lgk225_2:
	ldr r12, =gk_static_259
	vldr s12, [r12]
.Lgk225_3:
.Lgk225_4:
	vmov s8, r0
.Lgk225_5:
	vcvt.s32.f32 s8, s8
	vmov r3, s8
.Lgk225_6:
.Lgk225_7:
	lsl r3, r3, #16
.Lgk225_8:
.Lgk225_9:
	asr r3, r3, #16
.Lgk225_10:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk225_11:
	vmul.f32 s12, s12, s8
.Lgk225_12:
.Lgk225_13:
	vmov.f32 s8, s12
.Lgk225_14:
.Lgk225_15:
	ldr r12, =gk_static_260
	vldr s8, [r12]
.Lgk225_16:
.Lgk225_17:
	vmul.f32 s8, s8, s12
.Lgk225_18:
.Lgk225_19:
	vmov.f32 s4, s12
.Lgk225_20:
	vmul.f32 s4, s4, s12
.Lgk225_21:
.Lgk225_22:
.Lgk225_23:
	vmul.f32 s12, s12, s4
.Lgk225_24:
.Lgk225_25:
.Lgk225_26:
	ldr r12, =gk_static_261
	vldr s0, [r12]
.Lgk225_27:
.Lgk225_28:
	vmul.f32 s0, s0, s12
.Lgk225_29:
	vadd.f32 s8, s8, s0
.Lgk225_30:
.Lgk225_31:
.Lgk225_32:
	vmul.f32 s12, s12, s4
.Lgk225_33:
.Lgk225_34:
.Lgk225_35:
	ldr r12, =gk_static_262
	vldr s0, [r12]
.Lgk225_36:
.Lgk225_37:
	vmul.f32 s0, s0, s12
.Lgk225_38:
	vadd.f32 s8, s8, s0
.Lgk225_39:
.Lgk225_40:
.Lgk225_41:
	vmul.f32 s12, s12, s4
.Lgk225_42:
.Lgk225_43:
.Lgk225_44:
	ldr r12, =gk_static_263
	vldr s0, [r12]
.Lgk225_45:
.Lgk225_46:
	vmul.f32 s0, s0, s12
.Lgk225_47:
	vadd.f32 s8, s8, s0
.Lgk225_48:
.Lgk225_49:
.Lgk225_50:
	vmul.f32 s12, s12, s4
.Lgk225_51:
.Lgk225_52:
.Lgk225_53:
	ldr r12, =gk_static_264
	vldr s4, [r12]
.Lgk225_54:
.Lgk225_55:
	vmul.f32 s4, s4, s12
.Lgk225_56:
	vadd.f32 s8, s8, s4
.Lgk225_57:
.Lgk225_58:
.Lgk225_59:
.Lgk225_60:
.Lgk225_61:
.Lgk225_62:
.Lgk225_63:
.Lgk225_64:
.Lgk225_65:
.Lgk225_66:
.Lgk225_67:
	vmov r0, s8
.Lgk225_68:
.Lgk225_69:
.Lgk225_70:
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
.Lgk226_0:
.Lgk226_1:
	str r0, [sp, #8]
.Lgk226_2:
	ldr r3, [sp, #8]
	vmov s12, r3
.Lgk226_3:
.Lgk226_4:
	ldr r3, [sp, #8]
	vmov s8, r3
.Lgk226_5:
	vmul.f32 s12, s12, s8
.Lgk226_6:
.Lgk226_7:
	ldr r3, =0x3f7fffde
.Lgk226_8:
.Lgk226_9:
	vmov s16, r3
.Lgk226_10:
	ldr r3, =0xbe2aa8f5
.Lgk226_11:
.Lgk226_12:
	vmov s20, r3
.Lgk226_13:
	ldr r3, [sp, #8]
	vmov s4, r3
.Lgk226_14:
.Lgk226_15:
	vmul.f32 s4, s4, s12
.Lgk226_16:
	vmov.f32 s8, s4
	vstr s8, [sp, #16]
.Lgk226_17:
	vmov.f32 s4, s12
.Lgk226_18:
	vmul.f32 s4, s4, s12
.Lgk226_19:
.Lgk226_20:
	ldr r3, =0x3c086bf6
.Lgk226_21:
.Lgk226_22:
	vmov s24, r3
.Lgk226_23:
	vldr s8, [sp, #16]
	vmov.f32 s0, s8
.Lgk226_24:
	vmul.f32 s0, s0, s12
.Lgk226_25:
	vstr s0, [sp, #32]
.Lgk226_26:
	vmov.f32 s0, s4
.Lgk226_27:
	vldr s8, [sp, #16]
	vmul.f32 s0, s0, s8
.Lgk226_28:
.Lgk226_29:
	ldr r3, =0xb94d2072
.Lgk226_30:
.Lgk226_31:
	vmov s28, r3
.Lgk226_32:
	vldr s12, [sp, #32]
	vmov.f32 s8, s12
.Lgk226_33:
	vmul.f32 s8, s8, s4
.Lgk226_34:
	vmov.f32 s4, s8
.Lgk226_35:
	ldr r3, =0x361aa27f
.Lgk226_36:
.Lgk226_37:
	vmov s8, r3
	vstr s8, [sp, #0]
.Lgk226_38:
	ldr r3, [sp, #8]
	vmov s8, r3
.Lgk226_39:
.Lgk226_40:
	vmul.f32 s8, s8, s16
.Lgk226_41:
.Lgk226_42:
	vmov.f32 s16, s8
.Lgk226_43:
	vldr s8, [sp, #16]
	vmov.f32 s12, s8
	vstr s12, [sp, #24]
.Lgk226_44:
	vldr s12, [sp, #24]
	vmul.f32 s12, s12, s20
	vstr s12, [sp, #24]
.Lgk226_45:
	vldr s12, [sp, #24]
	vadd.f32 s16, s16, s12
.Lgk226_46:
	vmov.f32 s8, s16
.Lgk226_47:
.Lgk226_48:
	vldr s12, [sp, #32]
	vmov.f32 s16, s12
.Lgk226_49:
	vmul.f32 s16, s16, s24
.Lgk226_50:
	vadd.f32 s8, s8, s16
.Lgk226_51:
.Lgk226_52:
.Lgk226_53:
.Lgk226_54:
	vmul.f32 s0, s0, s28
.Lgk226_55:
	vadd.f32 s8, s8, s0
.Lgk226_56:
.Lgk226_57:
.Lgk226_58:
.Lgk226_59:
	vldr s12, [sp, #0]
	vmul.f32 s4, s4, s12
.Lgk226_60:
	vadd.f32 s8, s8, s4
.Lgk226_61:
	vmov r0, s8
.Lgk226_62:
.Lgk226_63:
.Lgk226_64:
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
.Lgk227_0:
.Lgk227_1:
.Lgk227_2:
.Lgk227_3:
	add r12, r10, r1
	vldmia r12, {s12-s15}
.Lgk227_4:
	vmul.f32 s8, s12, s12
	vmul.f32 s9, s13, s13
	vmul.f32 s10, s14, s14
	vmul.f32 s11, s15, s15
.Lgk227_5:
	ldr r12, =__gk_symoff__starsin_poly_vec2_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk227_6:
	add r12, r10, r3
	vldmia r12, {s20-s23}
.Lgk227_7:
	ldr r12, =__gk_symoff__starsin_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk227_8:
	add r12, r10, r3
	vldmia r12, {s16-s19}
.Lgk227_9:
	vmul.f32 s4, s8, s12
	vmul.f32 s5, s9, s13
	vmul.f32 s6, s10, s14
	vmul.f32 s7, s11, s15
.Lgk227_10:
	vmul.f32 s0, s8, s8
	vmul.f32 s1, s9, s9
	vmul.f32 s2, s10, s10
	vmul.f32 s3, s11, s11
.Lgk227_11:
	vmov.f32 s20, s20
	vmov.f32 s21, s20
	vmov.f32 s22, s20
	vmov.f32 s23, s20
.Lgk227_12:
	vmul.f32 s20, s12, s20
	vmul.f32 s21, s13, s21
	vmul.f32 s22, s14, s22
	vmul.f32 s23, s15, s23
.Lgk227_13:
	vmul.f32 s12, s4, s8
	vmul.f32 s13, s5, s9
	vmul.f32 s14, s6, s10
	vmul.f32 s15, s7, s11
.Lgk227_14:
	vmul.f32 s8, s0, s4
	vmul.f32 s9, s1, s5
	vmul.f32 s10, s2, s6
	vmul.f32 s11, s3, s7
.Lgk227_15:
	vmov.f32 s24, s16
	vmov.f32 s25, s16
	vmov.f32 s26, s16
	vmov.f32 s27, s16
.Lgk227_16:
	vmul.f32 s24, s4, s24
	vmul.f32 s25, s5, s25
	vmul.f32 s26, s6, s26
	vmul.f32 s27, s7, s27
.Lgk227_17:
	vadd.f32 s20, s20, s24
	vadd.f32 s21, s21, s25
	vadd.f32 s22, s22, s26
	vadd.f32 s23, s23, s27
.Lgk227_18:
	vmul.f32 s4, s12, s0
	vmul.f32 s5, s13, s1
	vmul.f32 s6, s14, s2
	vmul.f32 s7, s15, s3
.Lgk227_19:
	vmov.f32 s0, s17
	vmov.f32 s1, s17
	vmov.f32 s2, s17
	vmov.f32 s3, s17
.Lgk227_20:
	vmul.f32 s0, s12, s0
	vmul.f32 s1, s13, s1
	vmul.f32 s2, s14, s2
	vmul.f32 s3, s15, s3
.Lgk227_21:
	vadd.f32 s20, s20, s0
	vadd.f32 s21, s21, s1
	vadd.f32 s22, s22, s2
	vadd.f32 s23, s23, s3
.Lgk227_22:
	vmov.f32 s12, s18
	vmov.f32 s13, s18
	vmov.f32 s14, s18
	vmov.f32 s15, s18
.Lgk227_23:
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
.Lgk227_24:
	vadd.f32 s20, s20, s12
	vadd.f32 s21, s21, s13
	vadd.f32 s22, s22, s14
	vadd.f32 s23, s23, s15
.Lgk227_25:
	vmov.f32 s12, s19
	vmov.f32 s13, s19
	vmov.f32 s14, s19
	vmov.f32 s15, s19
.Lgk227_26:
	vmul.f32 s12, s4, s12
	vmul.f32 s13, s5, s13
	vmul.f32 s14, s6, s14
	vmul.f32 s15, s7, s15
.Lgk227_27:
	vadd.f32 s12, s20, s12
	vadd.f32 s13, s21, s13
	vadd.f32 s14, s22, s14
	vadd.f32 s15, s23, s15
.Lgk227_28:
	add r12, r10, r0
	vstmia r12, {s12-s15}
.Lgk227_29:
.Lgk227_30:
.Lgk227_31:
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
.Lgk228_0:
.Lgk228_1:
.Lgk228_2:
	vmov s8, r0
.Lgk228_3:
.Lgk228_4:
	vmov s12, r0
.Lgk228_5:
	vmul.f32 s8, s8, s12
.Lgk228_6:
	vmov.f32 s12, s8
	vstr s12, [sp, #8]
.Lgk228_7:
	ldr r12, =gk_static_265
	vldr s16, [r12]
.Lgk228_8:
.Lgk228_9:
	ldr r3, =0xbefffd62
.Lgk228_10:
.Lgk228_11:
	vmov s20, r3
.Lgk228_12:
	vldr s12, [sp, #8]
	vmov.f32 s8, s12
.Lgk228_13:
	vldr s12, [sp, #8]
	vmul.f32 s8, s8, s12
.Lgk228_14:
.Lgk228_15:
	ldr r3, =0x3d2a7a28
.Lgk228_16:
.Lgk228_17:
	vmov s24, r3
.Lgk228_18:
	ldr r3, =0xbab2bc31
.Lgk228_19:
.Lgk228_20:
	vmov s28, r3
.Lgk228_21:
	vmov.f32 s4, s8
.Lgk228_22:
	vldr s12, [sp, #8]
	vmul.f32 s4, s4, s12
.Lgk228_23:
.Lgk228_24:
	vmov.f32 s0, s8
.Lgk228_25:
	vmul.f32 s0, s0, s8
.Lgk228_26:
.Lgk228_27:
	ldr r3, =0x37a933eb
.Lgk228_28:
.Lgk228_29:
	vmov s12, r3
	vstr s12, [sp, #0]
.Lgk228_30:
	vmov.f32 s12, s16
.Lgk228_31:
	vmul.f32 s12, s12, s16
.Lgk228_32:
.Lgk228_33:
	vmov.f32 s16, s12
.Lgk228_34:
.Lgk228_35:
	vldr s12, [sp, #8]
	vmul.f32 s20, s20, s12
.Lgk228_36:
	vadd.f32 s16, s16, s20
.Lgk228_37:
	vmov.f32 s12, s16
.Lgk228_38:
.Lgk228_39:
.Lgk228_40:
	vmul.f32 s24, s24, s8
.Lgk228_41:
	vadd.f32 s12, s12, s24
.Lgk228_42:
.Lgk228_43:
.Lgk228_44:
.Lgk228_45:
	vmul.f32 s28, s28, s4
.Lgk228_46:
	vadd.f32 s12, s12, s28
.Lgk228_47:
.Lgk228_48:
	vmov.f32 s8, s12
.Lgk228_49:
	vldr s12, [sp, #0]
	vmov.f32 s4, s12
.Lgk228_50:
	vmul.f32 s4, s4, s0
.Lgk228_51:
	vadd.f32 s8, s8, s4
.Lgk228_52:
	vmov r0, s8
.Lgk228_53:
.Lgk228_54:
.Lgk228_55:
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
.Lgk229_0:
.Lgk229_1:
.Lgk229_2:
.Lgk229_3:
	ldr r12, =0xc870
	add r12, r12, r10
	vldmia r12, {s12-s15}
.Lgk229_4:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk229_5:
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
.Lgk229_6:
	ldr r12, =__gk_symoff__starcos_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk229_7:
	add r12, r10, r3
	vldmia r12, {s0-s3}
.Lgk229_8:
	vmul.f32 s8, s8, s8
	vmul.f32 s9, s9, s9
	vmul.f32 s10, s10, s10
	vmul.f32 s11, s11, s11
.Lgk229_9:
	vmov.f32 s12, s15
	vmov.f32 s13, s15
	vmov.f32 s14, s15
	vmov.f32 s15, s15
.Lgk229_10:
	vadd.f32 s4, s4, s12
	vadd.f32 s5, s5, s13
	vadd.f32 s6, s6, s14
	vadd.f32 s7, s7, s15
.Lgk229_11:
	vmul.f32 s12, s8, s8
	vmul.f32 s13, s9, s9
	vmul.f32 s14, s10, s10
	vmul.f32 s15, s11, s11
.Lgk229_12:
	vmov.f32 s16, s0
	vmov.f32 s17, s0
	vmov.f32 s18, s0
	vmov.f32 s19, s0
.Lgk229_13:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk229_14:
	vadd.f32 s4, s4, s16
	vadd.f32 s5, s5, s17
	vadd.f32 s6, s6, s18
	vadd.f32 s7, s7, s19
.Lgk229_15:
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk229_16:
	vmov.f32 s16, s1
	vmov.f32 s17, s1
	vmov.f32 s18, s1
	vmov.f32 s19, s1
.Lgk229_17:
	vmul.f32 s16, s12, s16
	vmul.f32 s17, s13, s17
	vmul.f32 s18, s14, s18
	vmul.f32 s19, s15, s19
.Lgk229_18:
	vadd.f32 s4, s4, s16
	vadd.f32 s5, s5, s17
	vadd.f32 s6, s6, s18
	vadd.f32 s7, s7, s19
.Lgk229_19:
	vmul.f32 s12, s12, s12
	vmul.f32 s13, s13, s13
	vmul.f32 s14, s14, s14
	vmul.f32 s15, s15, s15
.Lgk229_20:
	vmov.f32 s16, s2
	vmov.f32 s17, s2
	vmov.f32 s18, s2
	vmov.f32 s19, s2
.Lgk229_21:
	vmul.f32 s16, s8, s16
	vmul.f32 s17, s9, s17
	vmul.f32 s18, s10, s18
	vmul.f32 s19, s11, s19
.Lgk229_22:
	vadd.f32 s4, s4, s16
	vadd.f32 s5, s5, s17
	vadd.f32 s6, s6, s18
	vadd.f32 s7, s7, s19
.Lgk229_23:
	vmov.f32 s8, s3
	vmov.f32 s9, s3
	vmov.f32 s10, s3
	vmov.f32 s11, s3
.Lgk229_24:
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk229_25:
	vadd.f32 s4, s4, s8
	vadd.f32 s5, s5, s9
	vadd.f32 s6, s6, s10
	vadd.f32 s7, s7, s11
.Lgk229_26:
	add r12, r10, r0
	vstmia r12, {s4-s7}
.Lgk229_27:
.Lgk229_28:
.Lgk229_29:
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
.Lgk230_0:
.Lgk230_1:
	str r0, [sp, #16]
.Lgk230_2:
	str r1, [sp, #24]
.Lgk230_3:
.Lgk230_4:
	ldr r12, =0xc880
	add r12, r12, r10
	vldmia r12, {s12-s15}
	add r12, sp, #32
	vstmia r12, {s12-s15}
.Lgk230_5:
	add r12, r10, r2
	vldmia r12, {s8-s11}
.Lgk230_6:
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
.Lgk230_7:
	ldr r12, =__gk_symoff__starsin_poly_vec2_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk230_8:
	add r12, r10, r3
	vldmia r12, {s0-s3}
.Lgk230_9:
	vmul.f32 s12, s8, s8
	vmul.f32 s13, s9, s9
	vmul.f32 s14, s10, s10
	vmul.f32 s15, s11, s11
	add r12, sp, #128
	vstmia r12, {s12-s15}
.Lgk230_10:
	ldr r12, =__gk_symoff__starsin_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk230_11:
	add r12, r10, r3
	vldmia r12, {s12-s15}
	add r12, sp, #48
	vstmia r12, {s12-s15}
.Lgk230_12:
	ldr r12, =__gk_symoff__starcos_poly_vec_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk230_13:
	add r12, r10, r3
	vldmia r12, {s12-s15}
	add r12, sp, #64
	vstmia r12, {s12-s15}
.Lgk230_14:
	vmov.f32 s0, s0
	vmov.f32 s1, s0
	vmov.f32 s2, s0
	vmov.f32 s3, s0
.Lgk230_15:
	vmul.f32 s12, s8, s0
	vmul.f32 s13, s9, s1
	vmul.f32 s14, s10, s2
	vmul.f32 s15, s11, s3
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk230_16:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk230_17:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s0, s12, s12
	vmul.f32 s1, s13, s13
	vmul.f32 s2, s14, s14
	vmul.f32 s3, s15, s15
.Lgk230_18:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s16, s8, s12
	vmul.f32 s17, s9, s13
	vmul.f32 s18, s10, s14
	vmul.f32 s19, s11, s15
.Lgk230_19:
	vmul.f32 s20, s8, s8
	vmul.f32 s21, s9, s9
	vmul.f32 s22, s10, s10
	vmul.f32 s23, s11, s11
.Lgk230_20:
	vmul.f32 s24, s0, s8
	vmul.f32 s25, s1, s9
	vmul.f32 s26, s2, s10
	vmul.f32 s27, s3, s11
.Lgk230_21:
	vmul.f32 s28, s0, s0
	vmul.f32 s29, s1, s1
	vmul.f32 s30, s2, s2
	vmul.f32 s31, s3, s3
.Lgk230_22:
	vmul.f32 s12, s16, s0
	vmul.f32 s13, s17, s1
	vmul.f32 s14, s18, s2
	vmul.f32 s15, s19, s3
	vstmia sp, {s12-s15}
.Lgk230_23:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
	add r12, sp, #112
	vstmia r12, {s4-s7}
.Lgk230_24:
	add r12, sp, #112
	vldmia r12, {s12-s15}
	vmul.f32 s12, s8, s12
	vmul.f32 s13, s9, s13
	vmul.f32 s14, s10, s14
	vmul.f32 s15, s11, s15
	add r12, sp, #112
	vstmia r12, {s12-s15}
.Lgk230_25:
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
.Lgk230_26:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s13
	vmov.f32 s9, s13
	vmov.f32 s10, s13
	vmov.f32 s11, s13
.Lgk230_27:
	vmul.f32 s8, s16, s8
	vmul.f32 s9, s17, s9
	vmul.f32 s10, s18, s10
	vmul.f32 s11, s19, s11
.Lgk230_28:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk230_29:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s14
	vmov.f32 s9, s14
	vmov.f32 s10, s14
	vmov.f32 s11, s14
.Lgk230_30:
	vmul.f32 s8, s24, s8
	vmul.f32 s9, s25, s9
	vmul.f32 s10, s26, s10
	vmul.f32 s11, s27, s11
.Lgk230_31:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s8
	vadd.f32 s13, s13, s9
	vadd.f32 s14, s14, s10
	vadd.f32 s15, s15, s11
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk230_32:
	add r12, sp, #48
	vldmia r12, {s12-s15}
	vmov.f32 s8, s15
	vmov.f32 s9, s15
	vmov.f32 s10, s15
	vmov.f32 s11, s15
.Lgk230_33:
	vldmia sp, {s12-s15}
	vmul.f32 s8, s12, s8
	vmul.f32 s9, s13, s9
	vmul.f32 s10, s14, s10
	vmul.f32 s11, s15, s11
.Lgk230_34:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s8, s12, s8
	vadd.f32 s9, s13, s9
	vadd.f32 s10, s14, s10
	vadd.f32 s11, s15, s11
.Lgk230_35:
	add r12, sp, #32
	vldmia r12, {s12-s15}
	vmov.f32 s4, s15
	vmov.f32 s5, s15
	vmov.f32 s6, s15
	vmov.f32 s7, s15
.Lgk230_36:
	add r12, sp, #80
	vldmia r12, {s12-s15}
	vadd.f32 s16, s12, s4
	vadd.f32 s17, s13, s5
	vadd.f32 s18, s14, s6
	vadd.f32 s19, s15, s7
	add r12, sp, #96
	vstmia r12, {s16-s19}
.Lgk230_37:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s4, s12
	vmov.f32 s5, s12
	vmov.f32 s6, s12
	vmov.f32 s7, s12
.Lgk230_38:
	add r12, sp, #128
	vldmia r12, {s12-s15}
	vmul.f32 s4, s12, s4
	vmul.f32 s5, s13, s5
	vmul.f32 s6, s14, s6
	vmul.f32 s7, s15, s7
.Lgk230_39:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk230_40:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s4, s13
	vmov.f32 s5, s13
	vmov.f32 s6, s13
	vmov.f32 s7, s13
.Lgk230_41:
	vmul.f32 s4, s0, s4
	vmul.f32 s5, s1, s5
	vmul.f32 s6, s2, s6
	vmul.f32 s7, s3, s7
.Lgk230_42:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk230_43:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s4, s14
	vmov.f32 s5, s14
	vmov.f32 s6, s14
	vmov.f32 s7, s14
.Lgk230_44:
	vmul.f32 s4, s20, s4
	vmul.f32 s5, s21, s5
	vmul.f32 s6, s22, s6
	vmul.f32 s7, s23, s7
.Lgk230_45:
	add r12, sp, #96
	vldmia r12, {s12-s15}
	vadd.f32 s12, s12, s4
	vadd.f32 s13, s13, s5
	vadd.f32 s14, s14, s6
	vadd.f32 s15, s15, s7
	add r12, sp, #96
	vstmia r12, {s12-s15}
.Lgk230_46:
	add r12, sp, #64
	vldmia r12, {s12-s15}
	vmov.f32 s0, s15
	vmov.f32 s1, s15
	vmov.f32 s2, s15
	vmov.f32 s3, s15
.Lgk230_47:
	vmul.f32 s0, s28, s0
	vmul.f32 s1, s29, s1
	vmul.f32 s2, s30, s2
	vmul.f32 s3, s31, s3
.Lgk230_48:
	add r12, sp, #96
	vldmia r12, {s4-s7}
	vadd.f32 s12, s4, s0
	vadd.f32 s13, s5, s1
	vadd.f32 s14, s6, s2
	vadd.f32 s15, s7, s3
	add r12, sp, #80
	vstmia r12, {s12-s15}
.Lgk230_49:
	ldr r3, [sp, #16]
	add r12, r10, r3
	vstmia r12, {s8-s11}
.Lgk230_50:
	ldr r3, [sp, #24]
	add r12, sp, #80
	vldmia r12, {s12-s15}
	add r12, r10, r3
	vstmia r12, {s12-s15}
.Lgk230_51:
	ldr r0, =0x0
.Lgk230_52:
.Lgk230_53:
.Lgk230_54:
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
.Lgk231_0:
.Lgk231_1:
	str r0, [sp, #8]
.Lgk231_2:
.Lgk231_3:
	vmov s16, r1
.Lgk231_4:
	ldr r3, =0x0
.Lgk231_5:
.Lgk231_6:
	vmov s12, r3
.Lgk231_7:
	ldr r3, =0x3f7fffde
.Lgk231_8:
.Lgk231_9:
	vmov s12, r3
.Lgk231_10:
	ldr r3, =0xbe2aa8f5
.Lgk231_11:
.Lgk231_12:
	vmov s8, r3
	vstr s8, [sp, #16]
.Lgk231_13:
	vmov.f32 s20, s16
.Lgk231_14:
	vmul.f32 s20, s20, s16
.Lgk231_15:
.Lgk231_16:
	ldr r3, =0x3c086bf6
.Lgk231_17:
.Lgk231_18:
	vmov s8, r3
	vstr s8, [sp, #80]
.Lgk231_19:
	ldr r3, =0xb94d2072
.Lgk231_20:
.Lgk231_21:
	vmov s0, r3
.Lgk231_22:
	vmov.f32 s8, s16
.Lgk231_23:
	vmul.f32 s8, s8, s12
.Lgk231_24:
	vmov.f32 s12, s8
	vstr s12, [sp, #48]
.Lgk231_25:
	vmov.f32 s12, s20
.Lgk231_26:
	vmul.f32 s12, s12, s16
.Lgk231_27:
	vmov.f32 s16, s12
.Lgk231_28:
	vmov.f32 s24, s20
.Lgk231_29:
	vmul.f32 s24, s24, s20
.Lgk231_30:
.Lgk231_31:
	ldr r3, =0x361aa27f
.Lgk231_32:
.Lgk231_33:
	vmov s12, r3
.Lgk231_34:
	ldr r3, =0x3f800000
.Lgk231_35:
.Lgk231_36:
	vmov s8, r3
	vstr s8, [sp, #56]
.Lgk231_37:
	ldr r3, =0xbeff0000
.Lgk231_38:
.Lgk231_39:
	vmov s8, r3
	vstr s8, [sp, #64]
.Lgk231_40:
	vmov.f32 s28, s16
.Lgk231_41:
	vmul.f32 s28, s28, s20
.Lgk231_42:
.Lgk231_43:
	vmov.f32 s8, s16
	vstr s8, [sp, #72]
.Lgk231_44:
	vldr s8, [sp, #72]
	vmul.f32 s8, s8, s16
	vstr s8, [sp, #72]
.Lgk231_45:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
	vstr s8, [sp, #0]
.Lgk231_46:
	vmov.f32 s4, s24
.Lgk231_47:
	vmul.f32 s4, s4, s16
.Lgk231_48:
	vmov.f32 s8, s4
	vstr s8, [sp, #24]
.Lgk231_49:
	vmov.f32 s4, s24
.Lgk231_50:
	vmul.f32 s4, s4, s24
.Lgk231_51:
	vmov.f32 s8, s4
	vstr s8, [sp, #32]
.Lgk231_52:
	vmov.f32 s4, s28
.Lgk231_53:
	vmul.f32 s4, s4, s24
.Lgk231_54:
	vmov.f32 s8, s4
	vstr s8, [sp, #40]
.Lgk231_55:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk231_56:
.Lgk231_57:
	vldr s8, [sp, #16]
	vmul.f32 s16, s16, s8
.Lgk231_58:
	vadd.f32 s4, s4, s16
.Lgk231_59:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk231_60:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk231_61:
.Lgk231_62:
	vldr s8, [sp, #80]
	vmul.f32 s28, s28, s8
.Lgk231_63:
	vadd.f32 s4, s4, s28
.Lgk231_64:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk231_65:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk231_66:
	vldr s8, [sp, #24]
	vmov.f32 s16, s8
.Lgk231_67:
	vmul.f32 s16, s16, s0
.Lgk231_68:
	vadd.f32 s4, s4, s16
.Lgk231_69:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk231_70:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk231_71:
	vldr s8, [sp, #40]
	vmov.f32 s0, s8
.Lgk231_72:
	vmul.f32 s0, s0, s12
.Lgk231_73:
	vadd.f32 s4, s4, s0
.Lgk231_74:
	vmov.f32 s8, s4
.Lgk231_75:
	ldr r3, =0x3d2a7a28
.Lgk231_76:
.Lgk231_77:
	vmov s4, r3
.Lgk231_78:
	ldr r3, =0xbab2bc31
.Lgk231_79:
.Lgk231_80:
	vmov s0, r3
.Lgk231_81:
	ldr r3, =0x37a933eb
.Lgk231_82:
.Lgk231_83:
	vmov s16, r3
.Lgk231_84:
	vldr s12, [sp, #56]
	vmov.f32 s28, s12
.Lgk231_85:
	vldr s12, [sp, #56]
	vmul.f32 s28, s28, s12
.Lgk231_86:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk231_87:
	vldr s12, [sp, #48]
	vmov.f32 s28, s12
.Lgk231_88:
.Lgk231_89:
	vldr s12, [sp, #64]
	vmul.f32 s20, s20, s12
.Lgk231_90:
	vadd.f32 s28, s28, s20
.Lgk231_91:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk231_92:
	vldr s12, [sp, #48]
	vmov.f32 s20, s12
.Lgk231_93:
.Lgk231_94:
	vmul.f32 s24, s24, s4
.Lgk231_95:
	vadd.f32 s20, s20, s24
.Lgk231_96:
	vmov.f32 s12, s20
	vstr s12, [sp, #48]
.Lgk231_97:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk231_98:
	vldr s12, [sp, #0]
	vmov.f32 s20, s12
.Lgk231_99:
	vmul.f32 s20, s20, s0
.Lgk231_100:
	vadd.f32 s4, s4, s20
.Lgk231_101:
	vmov.f32 s12, s4
	vstr s12, [sp, #48]
.Lgk231_102:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk231_103:
	vldr s12, [sp, #32]
	vmov.f32 s0, s12
.Lgk231_104:
	vmul.f32 s0, s0, s16
.Lgk231_105:
	vadd.f32 s4, s4, s0
.Lgk231_106:
	vmov.f32 s12, s4
.Lgk231_107:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s8, [r12]
.Lgk231_108:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk231_109:
	ldr r0, =0x0
.Lgk231_110:
.Lgk231_111:
.Lgk231_112:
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
.Lgk232_0:
.Lgk232_1:
	str r0, [sp, #8]
.Lgk232_2:
.Lgk232_3:
	ldr r3, =0x38c90fda
.Lgk232_4:
.Lgk232_5:
	vmov s16, r3
.Lgk232_6:
.Lgk232_7:
	vmov s12, r1
.Lgk232_8:
	vcvt.s32.f32 s12, s12
	vmov r3, s12
.Lgk232_9:
.Lgk232_10:
	lsl r3, r3, #16
.Lgk232_11:
.Lgk232_12:
	asr r3, r3, #16
.Lgk232_13:
	vmov s12, r3
	vcvt.f32.s32 s12, s12
.Lgk232_14:
	vmul.f32 s16, s16, s12
.Lgk232_15:
.Lgk232_16:
	ldr r3, =0x0
.Lgk232_17:
.Lgk232_18:
	vmov s12, r3
.Lgk232_19:
	ldr r3, =0x3f7fffde
.Lgk232_20:
.Lgk232_21:
	vmov s12, r3
.Lgk232_22:
	ldr r3, =0xbe2aa8f5
.Lgk232_23:
.Lgk232_24:
	vmov s8, r3
	vstr s8, [sp, #16]
.Lgk232_25:
	vmov.f32 s20, s16
.Lgk232_26:
	vmul.f32 s20, s20, s16
.Lgk232_27:
.Lgk232_28:
	ldr r3, =0x3c086bf6
.Lgk232_29:
.Lgk232_30:
	vmov s8, r3
	vstr s8, [sp, #80]
.Lgk232_31:
	ldr r3, =0xb94d2072
.Lgk232_32:
.Lgk232_33:
	vmov s0, r3
.Lgk232_34:
	vmov.f32 s8, s16
.Lgk232_35:
	vmul.f32 s8, s8, s12
.Lgk232_36:
	vmov.f32 s12, s8
	vstr s12, [sp, #48]
.Lgk232_37:
	vmov.f32 s12, s20
.Lgk232_38:
	vmul.f32 s12, s12, s16
.Lgk232_39:
	vmov.f32 s16, s12
.Lgk232_40:
	vmov.f32 s24, s20
.Lgk232_41:
	vmul.f32 s24, s24, s20
.Lgk232_42:
.Lgk232_43:
	ldr r3, =0x361aa27f
.Lgk232_44:
.Lgk232_45:
	vmov s12, r3
.Lgk232_46:
	ldr r3, =0x3f800000
.Lgk232_47:
.Lgk232_48:
	vmov s8, r3
	vstr s8, [sp, #56]
.Lgk232_49:
	ldr r3, =0xbeff0000
.Lgk232_50:
.Lgk232_51:
	vmov s8, r3
	vstr s8, [sp, #64]
.Lgk232_52:
	vmov.f32 s28, s16
.Lgk232_53:
	vmul.f32 s28, s28, s20
.Lgk232_54:
.Lgk232_55:
	vmov.f32 s8, s16
	vstr s8, [sp, #72]
.Lgk232_56:
	vldr s8, [sp, #72]
	vmul.f32 s8, s8, s16
	vstr s8, [sp, #72]
.Lgk232_57:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
	vstr s8, [sp, #0]
.Lgk232_58:
	vmov.f32 s4, s24
.Lgk232_59:
	vmul.f32 s4, s4, s16
.Lgk232_60:
	vmov.f32 s8, s4
	vstr s8, [sp, #24]
.Lgk232_61:
	vmov.f32 s4, s24
.Lgk232_62:
	vmul.f32 s4, s4, s24
.Lgk232_63:
	vmov.f32 s8, s4
	vstr s8, [sp, #32]
.Lgk232_64:
	vmov.f32 s4, s28
.Lgk232_65:
	vmul.f32 s4, s4, s24
.Lgk232_66:
	vmov.f32 s8, s4
	vstr s8, [sp, #40]
.Lgk232_67:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk232_68:
.Lgk232_69:
	vldr s8, [sp, #16]
	vmul.f32 s16, s16, s8
.Lgk232_70:
	vadd.f32 s4, s4, s16
.Lgk232_71:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk232_72:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk232_73:
.Lgk232_74:
	vldr s8, [sp, #80]
	vmul.f32 s28, s28, s8
.Lgk232_75:
	vadd.f32 s4, s4, s28
.Lgk232_76:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk232_77:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk232_78:
	vldr s8, [sp, #24]
	vmov.f32 s16, s8
.Lgk232_79:
	vmul.f32 s16, s16, s0
.Lgk232_80:
	vadd.f32 s4, s4, s16
.Lgk232_81:
	vmov.f32 s8, s4
	vstr s8, [sp, #48]
.Lgk232_82:
	vldr s8, [sp, #48]
	vmov.f32 s4, s8
.Lgk232_83:
	vldr s8, [sp, #40]
	vmov.f32 s0, s8
.Lgk232_84:
	vmul.f32 s0, s0, s12
.Lgk232_85:
	vadd.f32 s4, s4, s0
.Lgk232_86:
	vmov.f32 s8, s4
.Lgk232_87:
	ldr r3, =0x3d2a7a28
.Lgk232_88:
.Lgk232_89:
	vmov s4, r3
.Lgk232_90:
	ldr r3, =0xbab2bc31
.Lgk232_91:
.Lgk232_92:
	vmov s0, r3
.Lgk232_93:
	ldr r3, =0x37a933eb
.Lgk232_94:
.Lgk232_95:
	vmov s16, r3
.Lgk232_96:
	vldr s12, [sp, #56]
	vmov.f32 s28, s12
.Lgk232_97:
	vldr s12, [sp, #56]
	vmul.f32 s28, s28, s12
.Lgk232_98:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk232_99:
	vldr s12, [sp, #48]
	vmov.f32 s28, s12
.Lgk232_100:
.Lgk232_101:
	vldr s12, [sp, #64]
	vmul.f32 s20, s20, s12
.Lgk232_102:
	vadd.f32 s28, s28, s20
.Lgk232_103:
	vmov.f32 s12, s28
	vstr s12, [sp, #48]
.Lgk232_104:
	vldr s12, [sp, #48]
	vmov.f32 s20, s12
.Lgk232_105:
.Lgk232_106:
	vmul.f32 s24, s24, s4
.Lgk232_107:
	vadd.f32 s20, s20, s24
.Lgk232_108:
	vmov.f32 s12, s20
	vstr s12, [sp, #48]
.Lgk232_109:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk232_110:
	vldr s12, [sp, #0]
	vmov.f32 s20, s12
.Lgk232_111:
	vmul.f32 s20, s20, s0
.Lgk232_112:
	vadd.f32 s4, s4, s20
.Lgk232_113:
	vmov.f32 s12, s4
	vstr s12, [sp, #48]
.Lgk232_114:
	vldr s12, [sp, #48]
	vmov.f32 s4, s12
.Lgk232_115:
	vldr s12, [sp, #32]
	vmov.f32 s0, s12
.Lgk232_116:
	vmul.f32 s0, s0, s16
.Lgk232_117:
	vadd.f32 s4, s4, s0
.Lgk232_118:
	vmov.f32 s12, s4
.Lgk232_119:
	ldr r3, [sp, #8]
	add r12, r10, r3
	vstr s8, [r12]
.Lgk232_120:
	ldr r3, [sp, #8]
	add r12, r10, r3
	add r12, r12, #4
	vstr s12, [r12]
.Lgk232_121:
	ldr r0, =0x0
.Lgk232_122:
.Lgk232_123:
.Lgk232_124:
	add sp, sp, #88
	vpop {d14, d15}
	vpop {d12, d13}
	vpop {d10, d11}
	vpop {d8, d9}
	pop {pc}
	.size gkfn_sincos_bang, .-gkfn_sincos_bang
	.ltorg

	.global gkfn_vector_rad_lt_vector_deg_bang
	.type gkfn_vector_rad_lt_vector_deg_bang, %function
gkfn_vector_rad_lt_vector_deg_bang:
	push {lr}
.Lgk233_0:
.Lgk233_1:
.Lgk233_2:
.Lgk233_3:
	ldr r3, =0x38c90fda
.Lgk233_4:
.Lgk233_5:
.Lgk233_6:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk233_7:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk233_8:
	vcvt.s32.f32 s8, s8
	vcvt.s32.f32 s9, s9
	vcvt.s32.f32 s10, s10
	vcvt.s32.f32 s11, s11
.Lgk233_9:
	push {r0}
	vmov r0, s8
	lsl r0, r0, #16
	vmov s8, r0
	vmov r0, s9
	lsl r0, r0, #16
	vmov s9, r0
	vmov r0, s10
	lsl r0, r0, #16
	vmov s10, r0
	vmov r0, s11
	lsl r0, r0, #16
	vmov s11, r0
	pop {r0}
.Lgk233_10:
	push {r0}
	vmov r0, s8
	asr r0, r0, #16
	vmov s8, r0
	vmov r0, s9
	asr r0, r0, #16
	vmov s9, r0
	vmov r0, s10
	asr r0, r0, #16
	vmov s10, r0
	vmov r0, s11
	asr r0, r0, #16
	vmov s11, r0
	pop {r0}
.Lgk233_11:
	vcvt.f32.s32 s8, s8
	vcvt.f32.s32 s9, s9
	vcvt.f32.s32 s10, s10
	vcvt.f32.s32 s11, s11
.Lgk233_12:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk233_13:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk233_14:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk233_15:
.Lgk233_16:
	pop {pc}
	.size gkfn_vector_rad_lt_vector_deg_bang, .-gkfn_vector_rad_lt_vector_deg_bang
	.ltorg

	.global gkfn_vector_rad_lt_vector_deg_sl2_bang
	.type gkfn_vector_rad_lt_vector_deg_sl2_bang, %function
gkfn_vector_rad_lt_vector_deg_sl2_bang:
	push {lr}
.Lgk234_0:
.Lgk234_1:
.Lgk234_2:
.Lgk234_3:
	add r12, r10, r1
	vldmia r12, {s8-s11}
.Lgk234_4:
	ldr r3, =0x3f000000
.Lgk234_5:
.Lgk234_6:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk234_7:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk234_8:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk234_9:
	vcvt.s32.f32 s8, s8
	vcvt.s32.f32 s9, s9
	vcvt.s32.f32 s10, s10
	vcvt.s32.f32 s11, s11
.Lgk234_10:
	push {r0}
	vmov r0, s8
	lsl r0, r0, #16
	vmov s8, r0
	vmov r0, s9
	lsl r0, r0, #16
	vmov s9, r0
	vmov r0, s10
	lsl r0, r0, #16
	vmov s10, r0
	vmov r0, s11
	lsl r0, r0, #16
	vmov s11, r0
	pop {r0}
.Lgk234_11:
	push {r0}
	vmov r0, s8
	asr r0, r0, #16
	vmov s8, r0
	vmov r0, s9
	asr r0, r0, #16
	vmov s9, r0
	vmov r0, s10
	asr r0, r0, #16
	vmov s10, r0
	vmov r0, s11
	asr r0, r0, #16
	vmov s11, r0
	pop {r0}
.Lgk234_12:
	vcvt.f32.s32 s8, s8
	vcvt.f32.s32 s9, s9
	vcvt.f32.s32 s10, s10
	vcvt.f32.s32 s11, s11
.Lgk234_13:
	ldr r3, =0x38c90fda
.Lgk234_14:
.Lgk234_15:
.Lgk234_16:
	vmov s12, r3
	mov r12, #0
	vmov s13, r12
	vmov s14, r12
	vmov s15, r12
.Lgk234_17:
	vmov.f32 s12, s12
	vmov.f32 s13, s12
	vmov.f32 s14, s12
	vmov.f32 s15, s12
.Lgk234_18:
	vmul.f32 s8, s8, s12
	vmul.f32 s9, s9, s13
	vmul.f32 s10, s10, s14
	vmul.f32 s11, s11, s15
.Lgk234_19:
	add r12, r10, r0
	vstmia r12, {s8-s11}
.Lgk234_20:
	ldr r0, =0x0
.Lgk234_21:
.Lgk234_22:
.Lgk234_23:
	pop {pc}
	.size gkfn_vector_rad_lt_vector_deg_sl2_bang, .-gkfn_vector_rad_lt_vector_deg_sl2_bang
	.ltorg

	.global gkfn_vector_sincos_bang
	.type gkfn_vector_sincos_bang, %function
gkfn_vector_sincos_bang:
	push {r4, r5, r6, r7, lr}
	sub sp, sp, #16
.Lgk235_0:
.Lgk235_1:
	mov r4, r0
.Lgk235_2:
	mov r5, r1
.Lgk235_3:
.Lgk235_4:
	mov r6, sp
	sub r6, r6, r10
.Lgk235_5:
.Lgk235_6:
	ldr r12, =__gk_symoff_vector_rad_lt_vector_deg_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk235_7:
	mov r0, r6
.Lgk235_8:
	mov r1, r2
.Lgk235_9:
.Lgk235_10:
	add r12, r10, r3
	blx r12
.Lgk235_11:
.Lgk235_12:
	ldr r12, =__gk_symoff_vector_sincos_rad_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk235_13:
	mov r0, r4
.Lgk235_14:
	mov r1, r5
.Lgk235_15:
	mov r2, r6
.Lgk235_16:
.Lgk235_17:
	add r12, r10, r3
	blx r12
.Lgk235_18:
.Lgk235_19:
.Lgk235_20:
.Lgk235_21:
.Lgk235_22:
	add sp, sp, #16
	pop {r4, r5, r6, r7, pc}
	.size gkfn_vector_sincos_bang, .-gkfn_vector_sincos_bang
	.ltorg

	.global gkfn_tan_rad
	.type gkfn_tan_rad, %function
gkfn_tan_rad:
	push {r4, lr}
	vpush {d8, d9}
.Lgk236_0:
.Lgk236_1:
	mov r4, r0
.Lgk236_2:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk236_3:
	mov r0, r4
.Lgk236_4:
.Lgk236_5:
	add r12, r10, r3
	blx r12
.Lgk236_6:
.Lgk236_7:
	vmov s16, r0
.Lgk236_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk236_9:
	mov r0, r4
.Lgk236_10:
.Lgk236_11:
	add r12, r10, r3
	blx r12
.Lgk236_12:
.Lgk236_13:
	vmov s12, r0
.Lgk236_14:
	ldr r12, =gk_static_266
	vldr s8, [r12]
.Lgk236_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk236_19
.Lgk236_16:
.Lgk236_17:
	vdiv.f32 s16, s16, s12
.Lgk236_18:
	b .Lgk236_28
.Lgk236_19:
	ldr r3, =0x7f7fffff
.Lgk236_20:
	ldr r2, =0x80000000
.Lgk236_21:
	vmov r1, s16
.Lgk236_22:
	and r1, r1, r2
.Lgk236_23:
	eor r3, r3, r1
.Lgk236_24:
	vmov r1, s12
.Lgk236_25:
	and r1, r1, r2
.Lgk236_26:
	eor r3, r3, r1
.Lgk236_27:
	vmov s16, r3
.Lgk236_28:
	vmov r0, s16
.Lgk236_29:
.Lgk236_30:
.Lgk236_31:
	vpop {d8, d9}
	pop {r4, pc}
	.size gkfn_tan_rad, .-gkfn_tan_rad
	.ltorg

	.global gkfn_cos
	.type gkfn_cos, %function
gkfn_cos:
	push {lr}
.Lgk237_0:
.Lgk237_1:
.Lgk237_2:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk237_3:
	ldr r12, =gk_static_267
	vldr s12, [r12]
.Lgk237_4:
.Lgk237_5:
	vmov s8, r0
.Lgk237_6:
	vadd.f32 s12, s12, s8
.Lgk237_7:
	vmov r0, s12
.Lgk237_8:
.Lgk237_9:
	add r12, r10, r3
	blx r12
.Lgk237_10:
.Lgk237_11:
.Lgk237_12:
.Lgk237_13:
	pop {pc}
	.size gkfn_cos, .-gkfn_cos
	.ltorg

	.global gkfn_tan
	.type gkfn_tan, %function
gkfn_tan:
	push {r4, lr}
	vpush {d8, d9}
.Lgk238_0:
.Lgk238_1:
	mov r4, r0
.Lgk238_2:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk238_3:
	mov r0, r4
.Lgk238_4:
.Lgk238_5:
	add r12, r10, r3
	blx r12
.Lgk238_6:
.Lgk238_7:
	vmov s16, r0
.Lgk238_8:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk238_9:
	mov r0, r4
.Lgk238_10:
.Lgk238_11:
	add r12, r10, r3
	blx r12
.Lgk238_12:
.Lgk238_13:
	vmov s12, r0
.Lgk238_14:
	ldr r12, =gk_static_268
	vldr s8, [r12]
.Lgk238_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk238_19
.Lgk238_16:
.Lgk238_17:
	vdiv.f32 s16, s16, s12
.Lgk238_18:
	b .Lgk238_28
.Lgk238_19:
	ldr r3, =0x7f7fffff
.Lgk238_20:
	ldr r2, =0x80000000
.Lgk238_21:
	vmov r1, s16
.Lgk238_22:
	and r1, r1, r2
.Lgk238_23:
	eor r3, r3, r1
.Lgk238_24:
	vmov r1, s12
.Lgk238_25:
	and r1, r1, r2
.Lgk238_26:
	eor r3, r3, r1
.Lgk238_27:
	vmov s16, r3
.Lgk238_28:
	vmov r0, s16
.Lgk238_29:
.Lgk238_30:
.Lgk238_31:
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
.Lgk239_0:
.Lgk239_1:
.Lgk239_2:
.Lgk239_3:
	vmov s12, r1
.Lgk239_4:
	vmov s8, r0
.Lgk239_5:
	vmov.f32 s4, s8
.Lgk239_6:
	vsub.f32 s4, s4, s12
.Lgk239_7:
	vstr s4, [sp, #72]
.Lgk239_8:
.Lgk239_9:
	vadd.f32 s8, s8, s12
.Lgk239_10:
	vmov.f32 s12, s8
.Lgk239_11:
	ldr r12, =gk_static_269
	vldr s8, [r12]
.Lgk239_12:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk239_16
.Lgk239_13:
	vldr s4, [sp, #72]
.Lgk239_14:
	vdiv.f32 s4, s4, s12
.Lgk239_15:
	b .Lgk239_25
.Lgk239_16:
	ldr r3, =0x7f7fffff
.Lgk239_17:
	ldr r2, =0x80000000
.Lgk239_18:
	vldr s8, [sp, #72]
	vmov r1, s8
.Lgk239_19:
	and r1, r1, r2
.Lgk239_20:
	eor r3, r3, r1
.Lgk239_21:
	vmov r1, s12
.Lgk239_22:
	and r1, r1, r2
.Lgk239_23:
	eor r3, r3, r1
.Lgk239_24:
	vmov s4, r3
.Lgk239_25:
	vstr s4, [sp, #72]
.Lgk239_26:
	ldr r3, =0x46000000
.Lgk239_27:
.Lgk239_28:
	vmov s12, r3
	vstr s12, [sp, #0]
.Lgk239_29:
	ldr r3, =0x4622f97c
.Lgk239_30:
.Lgk239_31:
	vmov s0, r3
.Lgk239_32:
	ldr r3, =0xc55946e1
.Lgk239_33:
.Lgk239_34:
	vmov s12, r3
	vstr s12, [sp, #8]
.Lgk239_35:
	ldr r3, =0x450207fd
.Lgk239_36:
.Lgk239_37:
	vmov s12, r3
	vstr s12, [sp, #16]
.Lgk239_38:
	ldr r3, =0xc4b556ce
.Lgk239_39:
.Lgk239_40:
	vmov s12, r3
	vstr s12, [sp, #24]
.Lgk239_41:
	ldr r3, =0x447b6ca4
.Lgk239_42:
.Lgk239_43:
	vmov s12, r3
	vstr s12, [sp, #32]
.Lgk239_44:
	vldr s8, [sp, #72]
	vmov.f32 s12, s8
.Lgk239_45:
	vldr s8, [sp, #72]
	vmul.f32 s12, s12, s8
.Lgk239_46:
.Lgk239_47:
	ldr r3, =0xc411ca52
.Lgk239_48:
.Lgk239_49:
	vmov s8, r3
	vstr s8, [sp, #40]
.Lgk239_50:
	ldr r3, =0x43640558
.Lgk239_51:
.Lgk239_52:
	vmov s8, r3
	vstr s8, [sp, #48]
.Lgk239_53:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
.Lgk239_54:
	vmul.f32 s8, s8, s12
.Lgk239_55:
	vstr s8, [sp, #88]
.Lgk239_56:
	vldr s4, [sp, #72]
.Lgk239_57:
	vmul.f32 s4, s4, s0
.Lgk239_58:
	vstr s4, [sp, #72]
.Lgk239_59:
	vmov.f32 s0, s12
.Lgk239_60:
	vmul.f32 s0, s0, s12
.Lgk239_61:
.Lgk239_62:
	ldr r3, =0xc2292434
.Lgk239_63:
.Lgk239_64:
	vmov s16, r3
	vstr s16, [sp, #56]
.Lgk239_65:
	vldr s8, [sp, #88]
	vmov.f32 s16, s8
.Lgk239_66:
	vmul.f32 s16, s16, s12
.Lgk239_67:
	vstr s16, [sp, #104]
.Lgk239_68:
	vmov.f32 s16, s0
.Lgk239_69:
	vldr s8, [sp, #88]
	vmul.f32 s16, s16, s8
.Lgk239_70:
.Lgk239_71:
	vldr s12, [sp, #104]
	vmov.f32 s20, s12
.Lgk239_72:
	vmul.f32 s20, s20, s0
.Lgk239_73:
.Lgk239_74:
	vmov.f32 s24, s16
.Lgk239_75:
	vmul.f32 s24, s24, s0
.Lgk239_76:
.Lgk239_77:
	vmov.f32 s28, s20
.Lgk239_78:
	vmul.f32 s28, s28, s0
.Lgk239_79:
.Lgk239_80:
	vmov.f32 s4, s24
	vstr s4, [sp, #64]
.Lgk239_81:
	vldr s4, [sp, #64]
	vmul.f32 s4, s4, s0
	vstr s4, [sp, #64]
.Lgk239_82:
	vldr s0, [sp, #64]
.Lgk239_83:
	vldr s4, [sp, #72]
	vmov.f32 s8, s4
	vstr s8, [sp, #80]
.Lgk239_84:
	vldr s4, [sp, #0]
	vldr s8, [sp, #80]
	vadd.f32 s8, s8, s4
	vstr s8, [sp, #80]
.Lgk239_85:
	vldr s4, [sp, #80]
.Lgk239_86:
.Lgk239_87:
	vldr s8, [sp, #88]
	vmov.f32 s12, s8
	vstr s12, [sp, #96]
.Lgk239_88:
	vldr s8, [sp, #8]
	vldr s12, [sp, #96]
	vmul.f32 s12, s12, s8
	vstr s12, [sp, #96]
.Lgk239_89:
	vldr s12, [sp, #96]
	vadd.f32 s4, s4, s12
.Lgk239_90:
.Lgk239_91:
.Lgk239_92:
	vldr s12, [sp, #104]
	vmov.f32 s8, s12
.Lgk239_93:
	vldr s12, [sp, #16]
	vmul.f32 s8, s8, s12
.Lgk239_94:
	vadd.f32 s4, s4, s8
.Lgk239_95:
.Lgk239_96:
.Lgk239_97:
.Lgk239_98:
	vldr s12, [sp, #24]
	vmul.f32 s16, s16, s12
.Lgk239_99:
	vadd.f32 s4, s4, s16
.Lgk239_100:
.Lgk239_101:
.Lgk239_102:
.Lgk239_103:
	vldr s12, [sp, #32]
	vmul.f32 s20, s20, s12
.Lgk239_104:
	vadd.f32 s4, s4, s20
.Lgk239_105:
.Lgk239_106:
.Lgk239_107:
.Lgk239_108:
	vldr s12, [sp, #40]
	vmul.f32 s24, s24, s12
.Lgk239_109:
	vadd.f32 s4, s4, s24
.Lgk239_110:
.Lgk239_111:
.Lgk239_112:
.Lgk239_113:
	vldr s12, [sp, #48]
	vmul.f32 s28, s28, s12
.Lgk239_114:
	vadd.f32 s4, s4, s28
.Lgk239_115:
.Lgk239_116:
.Lgk239_117:
.Lgk239_118:
	vldr s12, [sp, #56]
	vmul.f32 s0, s0, s12
.Lgk239_119:
	vadd.f32 s4, s4, s0
.Lgk239_120:
	vmov r0, s4
.Lgk239_121:
.Lgk239_122:
.Lgk239_123:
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
.Lgk240_0:
.Lgk240_1:
.Lgk240_2:
	vmov s12, r0
.Lgk240_3:
.Lgk240_4:
	vmov s8, r0
.Lgk240_5:
	vmul.f32 s12, s12, s8
.Lgk240_6:
.Lgk240_7:
	ldr r3, =0x3f7ffff5
.Lgk240_8:
.Lgk240_9:
	vmov s8, r3
	vstr s8, [sp, #0]
.Lgk240_10:
	ldr r3, =0xbeaaa61c
.Lgk240_11:
.Lgk240_12:
	vmov s8, r3
	vstr s8, [sp, #8]
.Lgk240_13:
	vmov s8, r0
.Lgk240_14:
.Lgk240_15:
	vmul.f32 s8, s8, s12
.Lgk240_16:
	vstr s8, [sp, #88]
.Lgk240_17:
	vmov.f32 s4, s12
.Lgk240_18:
	vmul.f32 s4, s4, s12
.Lgk240_19:
.Lgk240_20:
	ldr r3, =0x3e4c40a6
.Lgk240_21:
.Lgk240_22:
	vmov s0, r3
	vstr s0, [sp, #16]
.Lgk240_23:
	vldr s8, [sp, #88]
	vmov.f32 s0, s8
.Lgk240_24:
	vmul.f32 s0, s0, s12
.Lgk240_25:
	vstr s0, [sp, #104]
.Lgk240_26:
	vmov.f32 s16, s4
.Lgk240_27:
	vldr s12, [sp, #88]
	vmul.f32 s16, s16, s12
.Lgk240_28:
.Lgk240_29:
	ldr r3, =0xbe0e6c63
.Lgk240_30:
.Lgk240_31:
	vmov s12, r3
	vstr s12, [sp, #24]
.Lgk240_32:
	vldr s12, [sp, #104]
	vmov.f32 s20, s12
.Lgk240_33:
	vmul.f32 s20, s20, s4
.Lgk240_34:
.Lgk240_35:
	vmov.f32 s24, s16
.Lgk240_36:
	vmul.f32 s24, s24, s4
.Lgk240_37:
.Lgk240_38:
	ldr r3, =0x3dc577df
.Lgk240_39:
.Lgk240_40:
	vmov s12, r3
	vstr s12, [sp, #32]
.Lgk240_41:
	vmov.f32 s28, s20
.Lgk240_42:
	vmul.f32 s28, s28, s4
.Lgk240_43:
.Lgk240_44:
	vmov.f32 s12, s24
.Lgk240_45:
	vmul.f32 s12, s12, s4
.Lgk240_46:
	vmov.f32 s4, s12
.Lgk240_47:
	ldr r3, =0xbd6501c4
.Lgk240_48:
.Lgk240_49:
	vmov s12, r3
	vstr s12, [sp, #40]
.Lgk240_50:
	ldr r3, =0x3f490fdb
.Lgk240_51:
.Lgk240_52:
	vmov s12, r3
	vstr s12, [sp, #72]
.Lgk240_53:
	vmov s8, r0
.Lgk240_54:
	vmov.f32 s12, s8
	vstr s12, [sp, #80]
.Lgk240_55:
	vldr s12, [sp, #0]
	vldr s8, [sp, #80]
	vmul.f32 s8, s8, s12
	vstr s8, [sp, #80]
.Lgk240_56:
	vldr s8, [sp, #80]
	vmov.f32 s12, s8
	vstr s12, [sp, #56]
.Lgk240_57:
	ldr r3, =0x3cb31652
.Lgk240_58:
.Lgk240_59:
	vmov s12, r3
	vstr s12, [sp, #48]
.Lgk240_60:
	ldr r3, =0xbb84d7e7
.Lgk240_61:
.Lgk240_62:
	vmov s12, r3
	vstr s12, [sp, #64]
.Lgk240_63:
	vldr s12, [sp, #56]
	vmov.f32 s8, s12
.Lgk240_64:
	vldr s12, [sp, #72]
	vadd.f32 s8, s8, s12
.Lgk240_65:
	vmov.f32 s12, s8
.Lgk240_66:
	vmov.f32 s8, s12
.Lgk240_67:
	vldr s12, [sp, #88]
	vmov.f32 s0, s12
	vstr s0, [sp, #96]
.Lgk240_68:
	vldr s12, [sp, #8]
	vldr s0, [sp, #96]
	vmul.f32 s0, s0, s12
	vstr s0, [sp, #96]
.Lgk240_69:
	vldr s12, [sp, #96]
	vadd.f32 s8, s8, s12
.Lgk240_70:
	vmov.f32 s12, s8
.Lgk240_71:
	vmov.f32 s8, s12
.Lgk240_72:
	vldr s12, [sp, #104]
	vmov.f32 s0, s12
.Lgk240_73:
	vldr s12, [sp, #16]
	vmul.f32 s0, s0, s12
.Lgk240_74:
	vadd.f32 s8, s8, s0
.Lgk240_75:
	vmov.f32 s12, s8
.Lgk240_76:
	vmov.f32 s8, s12
.Lgk240_77:
.Lgk240_78:
	vldr s12, [sp, #24]
	vmul.f32 s16, s16, s12
.Lgk240_79:
	vadd.f32 s8, s8, s16
.Lgk240_80:
	vmov.f32 s12, s8
.Lgk240_81:
	vmov.f32 s8, s12
.Lgk240_82:
.Lgk240_83:
	vldr s12, [sp, #32]
	vmul.f32 s20, s20, s12
.Lgk240_84:
	vadd.f32 s8, s8, s20
.Lgk240_85:
	vmov.f32 s12, s8
.Lgk240_86:
	vmov.f32 s8, s12
.Lgk240_87:
.Lgk240_88:
	vldr s12, [sp, #40]
	vmul.f32 s24, s24, s12
.Lgk240_89:
	vadd.f32 s8, s8, s24
.Lgk240_90:
	vmov.f32 s12, s8
.Lgk240_91:
	vmov.f32 s8, s12
.Lgk240_92:
.Lgk240_93:
	vldr s12, [sp, #48]
	vmul.f32 s28, s28, s12
.Lgk240_94:
	vadd.f32 s8, s8, s28
.Lgk240_95:
	vmov.f32 s12, s8
.Lgk240_96:
	vmov.f32 s8, s12
.Lgk240_97:
.Lgk240_98:
	vldr s12, [sp, #64]
	vmul.f32 s4, s4, s12
.Lgk240_99:
	vadd.f32 s8, s8, s4
.Lgk240_100:
	vmov.f32 s12, s8
.Lgk240_101:
	vmov r0, s12
.Lgk240_102:
.Lgk240_103:
.Lgk240_104:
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
.Lgk241_0:
.Lgk241_1:
.Lgk241_2:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk241_3:
	ldr r12, =gk_static_270
	vldr s12, [r12]
.Lgk241_4:
.Lgk241_5:
	vmov s8, r0
.Lgk241_6:
	vadd.f32 s12, s12, s8
.Lgk241_7:
	ldr r12, =gk_static_271
	vldr s8, [r12]
.Lgk241_8:
.Lgk241_9:
	vmov s4, r0
.Lgk241_10:
	vadd.f32 s8, s8, s4
.Lgk241_11:
	ldr r12, =gk_static_272
	vldr s4, [r12]
.Lgk241_12:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk241_16
.Lgk241_13:
.Lgk241_14:
	vdiv.f32 s12, s12, s8
.Lgk241_15:
	b .Lgk241_25
.Lgk241_16:
	ldr r2, =0x7f7fffff
.Lgk241_17:
	ldr r1, =0x80000000
.Lgk241_18:
	vmov r0, s12
.Lgk241_19:
	and r0, r0, r1
.Lgk241_20:
	eor r2, r2, r0
.Lgk241_21:
	vmov r0, s8
.Lgk241_22:
	and r0, r0, r1
.Lgk241_23:
	eor r2, r2, r0
.Lgk241_24:
	vmov s12, r2
.Lgk241_25:
	vmov r0, s12
.Lgk241_26:
.Lgk241_27:
	add r12, r10, r3
	blx r12
.Lgk241_28:
.Lgk241_29:
.Lgk241_30:
.Lgk241_31:
	pop {pc}
	.size gkfn_atan_rad, .-gkfn_atan_rad
	.ltorg

	.global gkfn_sign
	.type gkfn_sign, %function
gkfn_sign:
	push {lr}
.Lgk242_0:
.Lgk242_1:
.Lgk242_2:
	ldr r12, =gk_static_273
	vldr s12, [r12]
.Lgk242_3:
	vmov s8, r0
.Lgk242_4:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk242_8
.Lgk242_5:
	ldr r12, =gk_static_274
	vldr s12, [r12]
.Lgk242_6:
	vmov r0, s12
.Lgk242_7:
	b .Lgk242_16
.Lgk242_8:
	vmov s12, r0
.Lgk242_9:
	ldr r12, =gk_static_275
	vldr s8, [r12]
.Lgk242_10:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk242_14
.Lgk242_11:
	ldr r12, =gk_static_276
	vldr s12, [r12]
.Lgk242_12:
	vmov r0, s12
.Lgk242_13:
	b .Lgk242_16
.Lgk242_14:
	ldr r12, =gk_static_277
	vldr s12, [r12]
.Lgk242_15:
	vmov r0, s12
.Lgk242_16:
.Lgk242_17:
.Lgk242_18:
	pop {pc}
	.size gkfn_sign, .-gkfn_sign
	.ltorg

	.global gkfn_atan2_rad
	.type gkfn_atan2_rad, %function
gkfn_atan2_rad:
	push {lr}
	vpush {d8, d9}
.Lgk243_0:
.Lgk243_1:
.Lgk243_2:
.Lgk243_3:
	vmov s12, r1
.Lgk243_4:
	ldr r12, =gk_static_278
	vldr s8, [r12]
.Lgk243_5:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk243_17
.Lgk243_6:
	ldr r12, =gk_static_279
	vldr s16, [r12]
.Lgk243_7:
.Lgk243_8:
	ldr r12, =__gk_symoff_sign
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk243_9:
.Lgk243_10:
.Lgk243_11:
	add r12, r10, r3
	blx r12
.Lgk243_12:
.Lgk243_13:
	vmov s12, r0
.Lgk243_14:
	vmul.f32 s16, s16, s12
.Lgk243_15:
	vmov r0, s16
.Lgk243_16:
	b .Lgk243_240
.Lgk243_17:
	vmov s12, r0
.Lgk243_18:
	ldr r12, =gk_static_280
	vldr s8, [r12]
.Lgk243_19:
	mov r3, r11
.Lgk243_20:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk243_23
.Lgk243_21:
	add r3, r11, #8
.Lgk243_22:
.Lgk243_23:
.Lgk243_24:
	mov r2, r11
.Lgk243_25:
	cmp r3, r2
	beq .Lgk243_33
.Lgk243_26:
	vmov s12, r1
.Lgk243_27:
	ldr r12, =gk_static_281
	vldr s8, [r12]
.Lgk243_28:
	mov r3, r11
.Lgk243_29:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk243_32
.Lgk243_30:
	add r3, r11, #8
.Lgk243_31:
.Lgk243_32:
.Lgk243_33:
	mov r2, r11
.Lgk243_34:
	cmp r3, r2
	beq .Lgk243_86
.Lgk243_35:
	ldr r3, =0xc0490fda
.Lgk243_36:
.Lgk243_37:
	vmov s12, r0
.Lgk243_38:
	vmov s8, r1
.Lgk243_39:
	ldr r12, =gk_static_282
	vldr s4, [r12]
.Lgk243_40:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_44
.Lgk243_41:
.Lgk243_42:
	vdiv.f32 s12, s12, s8
.Lgk243_43:
	b .Lgk243_53
.Lgk243_44:
	ldr r2, =0x7f7fffff
.Lgk243_45:
	ldr r1, =0x80000000
.Lgk243_46:
	vmov r0, s12
.Lgk243_47:
	and r0, r0, r1
.Lgk243_48:
	eor r2, r2, r0
.Lgk243_49:
	vmov r0, s8
.Lgk243_50:
	and r0, r0, r1
.Lgk243_51:
	eor r2, r2, r0
.Lgk243_52:
	vmov s12, r2
.Lgk243_53:
	vmov s16, r3
.Lgk243_54:
.Lgk243_55:
.Lgk243_56:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk243_57:
	ldr r12, =gk_static_283
	vldr s8, [r12]
.Lgk243_58:
.Lgk243_59:
	vadd.f32 s8, s8, s12
.Lgk243_60:
	ldr r12, =gk_static_284
	vldr s4, [r12]
.Lgk243_61:
.Lgk243_62:
	vadd.f32 s4, s4, s12
.Lgk243_63:
	ldr r12, =gk_static_285
	vldr s12, [r12]
.Lgk243_64:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_68
.Lgk243_65:
.Lgk243_66:
	vdiv.f32 s8, s8, s4
.Lgk243_67:
	b .Lgk243_77
.Lgk243_68:
	ldr r2, =0x7f7fffff
.Lgk243_69:
	ldr r1, =0x80000000
.Lgk243_70:
	vmov r0, s8
.Lgk243_71:
	and r0, r0, r1
.Lgk243_72:
	eor r2, r2, r0
.Lgk243_73:
	vmov r0, s4
.Lgk243_74:
	and r0, r0, r1
.Lgk243_75:
	eor r2, r2, r0
.Lgk243_76:
	vmov s8, r2
.Lgk243_77:
	vmov r0, s8
.Lgk243_78:
.Lgk243_79:
	add r12, r10, r3
	blx r12
.Lgk243_80:
.Lgk243_81:
	vmov s12, r0
.Lgk243_82:
	vadd.f32 s16, s16, s12
.Lgk243_83:
.Lgk243_84:
	vmov r0, s16
.Lgk243_85:
	b .Lgk243_239
.Lgk243_86:
	vmov s12, r0
.Lgk243_87:
	ldr r12, =gk_static_286
	vldr s8, [r12]
.Lgk243_88:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk243_139
.Lgk243_89:
	vmov s12, r0
.Lgk243_90:
	vmov s8, r1
.Lgk243_91:
	ldr r12, =gk_static_287
	vldr s4, [r12]
.Lgk243_92:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_96
.Lgk243_93:
.Lgk243_94:
	vdiv.f32 s12, s12, s8
.Lgk243_95:
	b .Lgk243_105
.Lgk243_96:
	ldr r3, =0x7f7fffff
.Lgk243_97:
	ldr r2, =0x80000000
.Lgk243_98:
	vmov r1, s12
.Lgk243_99:
	and r1, r1, r2
.Lgk243_100:
	eor r3, r3, r1
.Lgk243_101:
	vmov r1, s8
.Lgk243_102:
	and r1, r1, r2
.Lgk243_103:
	eor r3, r3, r1
.Lgk243_104:
	vmov s12, r3
.Lgk243_105:
	ldr r12, =gk_static_288
	vldr s8, [r12]
.Lgk243_106:
	vsub.f32 s8, s8, s12
.Lgk243_107:
.Lgk243_108:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk243_109:
	ldr r12, =gk_static_289
	vldr s12, [r12]
.Lgk243_110:
.Lgk243_111:
	vadd.f32 s12, s12, s8
.Lgk243_112:
	ldr r12, =gk_static_290
	vldr s4, [r12]
.Lgk243_113:
.Lgk243_114:
	vadd.f32 s4, s4, s8
.Lgk243_115:
	ldr r12, =gk_static_291
	vldr s8, [r12]
.Lgk243_116:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_120
.Lgk243_117:
.Lgk243_118:
	vdiv.f32 s12, s12, s4
.Lgk243_119:
	b .Lgk243_129
.Lgk243_120:
	ldr r2, =0x7f7fffff
.Lgk243_121:
	ldr r1, =0x80000000
.Lgk243_122:
	vmov r0, s12
.Lgk243_123:
	and r0, r0, r1
.Lgk243_124:
	eor r2, r2, r0
.Lgk243_125:
	vmov r0, s4
.Lgk243_126:
	and r0, r0, r1
.Lgk243_127:
	eor r2, r2, r0
.Lgk243_128:
	vmov s12, r2
.Lgk243_129:
	vmov r0, s12
.Lgk243_130:
.Lgk243_131:
	add r12, r10, r3
	blx r12
.Lgk243_132:
.Lgk243_133:
	ldr r12, =gk_static_292
	vldr s12, [r12]
.Lgk243_134:
	vmov s8, r0
.Lgk243_135:
	vsub.f32 s12, s12, s8
.Lgk243_136:
.Lgk243_137:
	vmov r0, s12
.Lgk243_138:
	b .Lgk243_239
.Lgk243_139:
	vmov s12, r1
.Lgk243_140:
	ldr r12, =gk_static_293
	vldr s8, [r12]
.Lgk243_141:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk243_195
.Lgk243_142:
	ldr r3, =0x40490fda
.Lgk243_143:
.Lgk243_144:
	vmov s12, r0
.Lgk243_145:
	vmov s8, r1
.Lgk243_146:
	ldr r12, =gk_static_294
	vldr s4, [r12]
.Lgk243_147:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_151
.Lgk243_148:
.Lgk243_149:
	vdiv.f32 s12, s12, s8
.Lgk243_150:
	b .Lgk243_160
.Lgk243_151:
	ldr r2, =0x7f7fffff
.Lgk243_152:
	ldr r1, =0x80000000
.Lgk243_153:
	vmov r0, s12
.Lgk243_154:
	and r0, r0, r1
.Lgk243_155:
	eor r2, r2, r0
.Lgk243_156:
	vmov r0, s8
.Lgk243_157:
	and r0, r0, r1
.Lgk243_158:
	eor r2, r2, r0
.Lgk243_159:
	vmov s12, r2
.Lgk243_160:
	ldr r12, =gk_static_295
	vldr s8, [r12]
.Lgk243_161:
	vsub.f32 s8, s8, s12
.Lgk243_162:
	vmov s16, r3
.Lgk243_163:
.Lgk243_164:
.Lgk243_165:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk243_166:
	ldr r12, =gk_static_296
	vldr s12, [r12]
.Lgk243_167:
.Lgk243_168:
	vadd.f32 s12, s12, s8
.Lgk243_169:
	ldr r12, =gk_static_297
	vldr s4, [r12]
.Lgk243_170:
.Lgk243_171:
	vadd.f32 s4, s4, s8
.Lgk243_172:
	ldr r12, =gk_static_298
	vldr s8, [r12]
.Lgk243_173:
	vcmp.f32 s8, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_177
.Lgk243_174:
.Lgk243_175:
	vdiv.f32 s12, s12, s4
.Lgk243_176:
	b .Lgk243_186
.Lgk243_177:
	ldr r2, =0x7f7fffff
.Lgk243_178:
	ldr r1, =0x80000000
.Lgk243_179:
	vmov r0, s12
.Lgk243_180:
	and r0, r0, r1
.Lgk243_181:
	eor r2, r2, r0
.Lgk243_182:
	vmov r0, s4
.Lgk243_183:
	and r0, r0, r1
.Lgk243_184:
	eor r2, r2, r0
.Lgk243_185:
	vmov s12, r2
.Lgk243_186:
	vmov r0, s12
.Lgk243_187:
.Lgk243_188:
	add r12, r10, r3
	blx r12
.Lgk243_189:
.Lgk243_190:
	vmov s12, r0
.Lgk243_191:
	vsub.f32 s16, s16, s12
.Lgk243_192:
.Lgk243_193:
	vmov r0, s16
.Lgk243_194:
	b .Lgk243_239
.Lgk243_195:
	vmov s12, r0
.Lgk243_196:
	vmov s8, r1
.Lgk243_197:
	ldr r12, =gk_static_299
	vldr s4, [r12]
.Lgk243_198:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_202
.Lgk243_199:
.Lgk243_200:
	vdiv.f32 s12, s12, s8
.Lgk243_201:
	b .Lgk243_211
.Lgk243_202:
	ldr r3, =0x7f7fffff
.Lgk243_203:
	ldr r2, =0x80000000
.Lgk243_204:
	vmov r1, s12
.Lgk243_205:
	and r1, r1, r2
.Lgk243_206:
	eor r3, r3, r1
.Lgk243_207:
	vmov r1, s8
.Lgk243_208:
	and r1, r1, r2
.Lgk243_209:
	eor r3, r3, r1
.Lgk243_210:
	vmov s12, r3
.Lgk243_211:
.Lgk243_212:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk243_213:
	ldr r12, =gk_static_300
	vldr s8, [r12]
.Lgk243_214:
.Lgk243_215:
	vadd.f32 s8, s8, s12
.Lgk243_216:
	ldr r12, =gk_static_301
	vldr s4, [r12]
.Lgk243_217:
.Lgk243_218:
	vadd.f32 s4, s4, s12
.Lgk243_219:
	ldr r12, =gk_static_302
	vldr s12, [r12]
.Lgk243_220:
	vcmp.f32 s12, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk243_224
.Lgk243_221:
.Lgk243_222:
	vdiv.f32 s8, s8, s4
.Lgk243_223:
	b .Lgk243_233
.Lgk243_224:
	ldr r2, =0x7f7fffff
.Lgk243_225:
	ldr r1, =0x80000000
.Lgk243_226:
	vmov r0, s8
.Lgk243_227:
	and r0, r0, r1
.Lgk243_228:
	eor r2, r2, r0
.Lgk243_229:
	vmov r0, s4
.Lgk243_230:
	and r0, r0, r1
.Lgk243_231:
	eor r2, r2, r0
.Lgk243_232:
	vmov s8, r2
.Lgk243_233:
	vmov r0, s8
.Lgk243_234:
.Lgk243_235:
	add r12, r10, r3
	blx r12
.Lgk243_236:
.Lgk243_237:
.Lgk243_238:
.Lgk243_239:
.Lgk243_240:
.Lgk243_241:
.Lgk243_242:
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
.Lgk244_0:
.Lgk244_1:
	mov r5, r0
.Lgk244_2:
	vmov s12, r5
.Lgk244_3:
	ldr r3, =0x0
.Lgk244_4:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk244_5:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk244_10
.Lgk244_6:
	ldr r12, =gk_static_303
	vldr s8, [r12]
.Lgk244_7:
	vsub.f32 s8, s8, s12
.Lgk244_8:
	vmov r3, s8
.Lgk244_9:
	b .Lgk244_11
.Lgk244_10:
	vmov r3, s12
.Lgk244_11:
	vmov s12, r3
.Lgk244_12:
	ldr r3, =0x435c6bba
.Lgk244_13:
.Lgk244_14:
	vmov s8, r3
.Lgk244_15:
	vcmp.f32 s8, s12
	vmrs apsr_nzcv, fpscr
	bge .Lgk244_28
.Lgk244_16:
	ldr r12, =gk_static_304
	vldr s12, [r12]
.Lgk244_17:
.Lgk244_18:
	vmov s8, r5
.Lgk244_19:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk244_24
.Lgk244_20:
	ldr r3, =0x7f7fffff
.Lgk244_21:
.Lgk244_22:
	vmov s12, r3
.Lgk244_23:
	b .Lgk244_27
.Lgk244_24:
	ldr r3, =0x0
.Lgk244_25:
.Lgk244_26:
	vmov s12, r3
.Lgk244_27:
	b .Lgk244_177
.Lgk244_28:
	ldr r3, =0x33000000
.Lgk244_29:
.Lgk244_30:
	vmov s8, r3
.Lgk244_31:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk244_41
.Lgk244_32:
	ldr r3, =0x3f800000
.Lgk244_33:
.Lgk244_34:
	vmov s12, r3
.Lgk244_35:
	vmov s8, r5
.Lgk244_36:
.Lgk244_37:
	vadd.f32 s12, s12, s8
.Lgk244_38:
.Lgk244_39:
.Lgk244_40:
	b .Lgk244_177
.Lgk244_41:
	ldr r3, =0x4238aa3b
.Lgk244_42:
.Lgk244_43:
	vmov s8, r3
.Lgk244_44:
	ldr r3, =0x3cb17200
.Lgk244_45:
.Lgk244_46:
	vmov s28, r3
.Lgk244_47:
	ldr r3, =0x333fbe8e
.Lgk244_48:
.Lgk244_49:
	vmov s24, r3
.Lgk244_50:
	ldr r3, =0x3f000044
.Lgk244_51:
.Lgk244_52:
	vmov s16, r3
.Lgk244_53:
	ldr r3, =0x3e2aaaec
.Lgk244_54:
.Lgk244_55:
	vmov s20, r3
.Lgk244_56:
	vmov s12, r5
.Lgk244_57:
.Lgk244_58:
	vmul.f32 s12, s12, s8
.Lgk244_59:
.Lgk244_60:
	vcvt.s32.f32 s12, s12
	vmov r6, s12
.Lgk244_61:
.Lgk244_62:
	ldr r3, =0x1f
.Lgk244_63:
	mov r4, r6
.Lgk244_64:
	and r4, r4, r3
.Lgk244_65:
.Lgk244_66:
	mov r7, r6
.Lgk244_67:
	sub r7, r7, r4
.Lgk244_68:
.Lgk244_69:
	ldr r8, =0x200
.Lgk244_70:
.Lgk244_71:
	mov r3, r6
.Lgk244_72:
	ldr r12, =__gk_symoff_abs
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk244_73:
	mov r0, r3
.Lgk244_74:
.Lgk244_75:
	add r12, r10, r2
	blx r12
.Lgk244_76:
.Lgk244_77:
	mov r3, r0
.Lgk244_78:
	cmp r8, r3
	bge .Lgk244_97
.Lgk244_79:
	vmov s8, r7
	vcvt.f32.s32 s8, s8
.Lgk244_80:
.Lgk244_81:
	vmov s4, r4
	vcvt.f32.s32 s4, s4
.Lgk244_82:
.Lgk244_83:
.Lgk244_84:
	vmul.f32 s8, s8, s28
.Lgk244_85:
.Lgk244_86:
.Lgk244_87:
	vmul.f32 s4, s4, s28
.Lgk244_88:
.Lgk244_89:
	vmov s12, r5
.Lgk244_90:
.Lgk244_91:
	vsub.f32 s12, s12, s8
.Lgk244_92:
	vmov.f32 s8, s12
.Lgk244_93:
.Lgk244_94:
	vsub.f32 s8, s8, s4
.Lgk244_95:
	vmov.f32 s12, s8
.Lgk244_96:
	b .Lgk244_106
.Lgk244_97:
	vmov s8, r6
	vcvt.f32.s32 s8, s8
.Lgk244_98:
.Lgk244_99:
.Lgk244_100:
	vmul.f32 s8, s8, s28
.Lgk244_101:
.Lgk244_102:
	vmov s12, r5
.Lgk244_103:
.Lgk244_104:
	vsub.f32 s12, s12, s8
.Lgk244_105:
.Lgk244_106:
	ldr r3, =0x0
.Lgk244_107:
	sub r3, r3, r6
.Lgk244_108:
.Lgk244_109:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk244_110:
.Lgk244_111:
.Lgk244_112:
	vmul.f32 s8, s8, s24
.Lgk244_113:
.Lgk244_114:
.Lgk244_115:
	asr r7, r7, #5
.Lgk244_116:
	mov r3, r7
.Lgk244_117:
	vmov.f32 s4, s12
.Lgk244_118:
	vadd.f32 s4, s4, s8
.Lgk244_119:
.Lgk244_120:
	vmov.f32 s0, s4
.Lgk244_121:
	vmul.f32 s0, s0, s20
.Lgk244_122:
.Lgk244_123:
.Lgk244_124:
	vadd.f32 s16, s16, s0
.Lgk244_125:
	vmov.f32 s0, s16
.Lgk244_126:
	vmov.f32 s16, s4
.Lgk244_127:
	vmul.f32 s16, s16, s0
.Lgk244_128:
	vmov.f32 s0, s16
.Lgk244_129:
.Lgk244_130:
	vmul.f32 s4, s4, s0
.Lgk244_131:
	vmov.f32 s0, s4
.Lgk244_132:
.Lgk244_133:
	vadd.f32 s8, s8, s0
.Lgk244_134:
.Lgk244_135:
.Lgk244_136:
	vadd.f32 s12, s12, s8
.Lgk244_137:
	vmov.f32 s8, s12
.Lgk244_138:
	mov r2, r4
.Lgk244_139:
	lsl r2, r2, #2
.Lgk244_140:
.Lgk244_141:
	ldr r12, =__gk_symoff_exp_slead
	add r12, r12, r11
	ldr r1, [r10, r12]
.Lgk244_142:
	add r2, r2, r1
.Lgk244_143:
	add r12, r10, r2
	vldr s4, [r12]
.Lgk244_144:
.Lgk244_145:
.Lgk244_146:
	lsl r4, r4, #2
.Lgk244_147:
.Lgk244_148:
	ldr r12, =__gk_symoff_exp_strail
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk244_149:
	add r4, r4, r2
.Lgk244_150:
	add r12, r10, r4
	vldr s0, [r12]
.Lgk244_151:
.Lgk244_152:
	vmov.f32 s12, s4
.Lgk244_153:
	vadd.f32 s12, s12, s0
.Lgk244_154:
.Lgk244_155:
.Lgk244_156:
	vmul.f32 s12, s12, s8
.Lgk244_157:
.Lgk244_158:
.Lgk244_159:
	vadd.f32 s0, s0, s12
.Lgk244_160:
	vmov.f32 s12, s0
.Lgk244_161:
.Lgk244_162:
	vadd.f32 s12, s12, s4
.Lgk244_163:
.Lgk244_164:
.Lgk244_165:
	vmov r4, s12
.Lgk244_166:
	ldr r2, =0x1ff
.Lgk244_167:
.Lgk244_168:
	and r3, r3, r2
.Lgk244_169:
.Lgk244_170:
.Lgk244_171:
	lsl r3, r3, #23
.Lgk244_172:
.Lgk244_173:
.Lgk244_174:
	add r4, r4, r3
.Lgk244_175:
.Lgk244_176:
	vmov s12, r4
.Lgk244_177:
	vmov r0, s12
.Lgk244_178:
.Lgk244_179:
.Lgk244_180:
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
.Lgk245_0:
.Lgk245_1:
.Lgk245_2:
.Lgk245_3:
	vmov s12, r1
.Lgk245_4:
	ldr r12, =gk_static_305
	vldr s8, [r12]
.Lgk245_5:
	mov r3, r11
.Lgk245_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk245_9
.Lgk245_7:
	add r3, r11, #8
.Lgk245_8:
.Lgk245_9:
.Lgk245_10:
	mov r2, r11
.Lgk245_11:
	cmp r3, r2
	beq .Lgk245_19
.Lgk245_12:
	vmov s12, r0
.Lgk245_13:
	ldr r12, =gk_static_306
	vldr s8, [r12]
.Lgk245_14:
	mov r3, r11
.Lgk245_15:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bne .Lgk245_18
.Lgk245_16:
	add r3, r11, #8
.Lgk245_17:
.Lgk245_18:
.Lgk245_19:
	mov r2, r11
.Lgk245_20:
	cmp r3, r2
	beq .Lgk245_24
.Lgk245_21:
	ldr r12, =gk_static_307
	vldr s12, [r12]
.Lgk245_22:
	vmov r0, s12
.Lgk245_23:
	b .Lgk245_103
.Lgk245_24:
	vmov s12, r1
.Lgk245_25:
	ldr r12, =gk_static_308
	vldr s8, [r12]
.Lgk245_26:
	mov r3, r11
.Lgk245_27:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk245_30
.Lgk245_28:
	add r3, r11, #8
.Lgk245_29:
.Lgk245_30:
.Lgk245_31:
	mov r2, r11
.Lgk245_32:
	cmp r3, r2
	beq .Lgk245_40
.Lgk245_33:
	vmov s12, r0
.Lgk245_34:
	ldr r12, =gk_static_309
	vldr s8, [r12]
.Lgk245_35:
	mov r3, r11
.Lgk245_36:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk245_39
.Lgk245_37:
	add r3, r11, #8
.Lgk245_38:
.Lgk245_39:
.Lgk245_40:
	mov r2, r11
.Lgk245_41:
	cmp r3, r2
	beq .Lgk245_60
.Lgk245_42:
	ldr r12, =gk_static_310
	vldr s16, [r12]
.Lgk245_43:
.Lgk245_44:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk245_45:
	ldr r12, =gk_static_311
	vldr s12, [r12]
.Lgk245_46:
	vmov s8, r0
.Lgk245_47:
	vsub.f32 s12, s12, s8
.Lgk245_48:
	ldr r12, =gk_static_312
	vldr s8, [r12]
.Lgk245_49:
	vmov s4, r1
.Lgk245_50:
	vsub.f32 s8, s8, s4
.Lgk245_51:
	vmov r0, s12
.Lgk245_52:
	vmov r1, s8
.Lgk245_53:
.Lgk245_54:
	add r12, r10, r3
	blx r12
.Lgk245_55:
.Lgk245_56:
	vmov s12, r0
.Lgk245_57:
	vadd.f32 s16, s16, s12
.Lgk245_58:
	vmov r0, s16
.Lgk245_59:
	b .Lgk245_102
.Lgk245_60:
	vmov s12, r0
.Lgk245_61:
	ldr r12, =gk_static_313
	vldr s8, [r12]
.Lgk245_62:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk245_77
.Lgk245_63:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk245_64:
	ldr r12, =gk_static_314
	vldr s12, [r12]
.Lgk245_65:
	vmov s8, r0
.Lgk245_66:
	vsub.f32 s12, s12, s8
.Lgk245_67:
	vmov r0, s12
.Lgk245_68:
.Lgk245_69:
.Lgk245_70:
	add r12, r10, r3
	blx r12
.Lgk245_71:
.Lgk245_72:
	ldr r12, =gk_static_315
	vldr s12, [r12]
.Lgk245_73:
	vmov s8, r0
.Lgk245_74:
	vsub.f32 s12, s12, s8
.Lgk245_75:
	vmov r0, s12
.Lgk245_76:
	b .Lgk245_102
.Lgk245_77:
	vmov s12, r1
.Lgk245_78:
	ldr r12, =gk_static_316
	vldr s8, [r12]
.Lgk245_79:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk245_95
.Lgk245_80:
	ldr r12, =gk_static_317
	vldr s16, [r12]
.Lgk245_81:
.Lgk245_82:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk245_83:
	ldr r12, =gk_static_318
	vldr s12, [r12]
.Lgk245_84:
	vmov s8, r1
.Lgk245_85:
	vsub.f32 s12, s12, s8
.Lgk245_86:
.Lgk245_87:
	vmov r1, s12
.Lgk245_88:
.Lgk245_89:
	add r12, r10, r3
	blx r12
.Lgk245_90:
.Lgk245_91:
	vmov s12, r0
.Lgk245_92:
	vsub.f32 s16, s16, s12
.Lgk245_93:
	vmov r0, s16
.Lgk245_94:
	b .Lgk245_102
.Lgk245_95:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk245_96:
.Lgk245_97:
.Lgk245_98:
.Lgk245_99:
	add r12, r10, r3
	blx r12
.Lgk245_100:
.Lgk245_101:
.Lgk245_102:
.Lgk245_103:
.Lgk245_104:
.Lgk245_105:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_atan, .-gkfn_atan
	.ltorg

	.global gkfn_asin
	.type gkfn_asin, %function
gkfn_asin:
	push {r4, lr}
.Lgk246_0:
.Lgk246_1:
.Lgk246_2:
	mov r4, r11
.Lgk246_3:
.Lgk246_4:
	ldr r12, =gk_static_319
	vldr s12, [r12]
.Lgk246_5:
.Lgk246_6:
.Lgk246_7:
	vmov s12, r0
.Lgk246_8:
	ldr r12, =gk_static_320
	vldr s8, [r12]
.Lgk246_9:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk246_18
.Lgk246_10:
	ldr r12, =gk_static_321
	vldr s12, [r12]
.Lgk246_11:
	vmov s8, r0
.Lgk246_12:
	vsub.f32 s12, s12, s8
.Lgk246_13:
	vmov r0, s12
.Lgk246_14:
	add r3, r11, #8
.Lgk246_15:
	mov r4, r3
.Lgk246_16:
.Lgk246_17:
	b .Lgk246_19
.Lgk246_18:
	mov r3, r11
.Lgk246_19:
	ldr r12, =gk_static_322
	vldr s12, [r12]
.Lgk246_20:
	vmov s8, r0
.Lgk246_21:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	bge .Lgk246_25
.Lgk246_22:
	ldr r12, =gk_static_323
	vldr s12, [r12]
.Lgk246_23:
	vmov r3, s12
.Lgk246_24:
	b .Lgk246_61
.Lgk246_25:
	ldr r12, =gk_static_324
	vldr s12, [r12]
.Lgk246_26:
.Lgk246_27:
	vmov s8, r0
.Lgk246_28:
	vmov.f32 s4, s12
.Lgk246_29:
	vmov.f32 s0, s8
.Lgk246_30:
	vmul.f32 s0, s0, s8
.Lgk246_31:
	vsub.f32 s4, s4, s0
.Lgk246_32:
	ldr r3, =0x0
.Lgk246_33:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk246_34:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk246_43
.Lgk246_35:
.Lgk246_36:
	vmov.f32 s4, s8
.Lgk246_37:
	vmul.f32 s4, s4, s8
.Lgk246_38:
	vsub.f32 s12, s12, s4
.Lgk246_39:
	ldr r12, =gk_static_325
	vldr s8, [r12]
.Lgk246_40:
	vsub.f32 s8, s8, s12
.Lgk246_41:
	vmov r3, s8
.Lgk246_42:
	b .Lgk246_48
.Lgk246_43:
.Lgk246_44:
	vmov.f32 s4, s8
.Lgk246_45:
	vmul.f32 s4, s4, s8
.Lgk246_46:
	vsub.f32 s12, s12, s4
.Lgk246_47:
	vmov r3, s12
.Lgk246_48:
	vmov s12, r3
.Lgk246_49:
	vsqrt.f32 s12, s12
.Lgk246_50:
.Lgk246_51:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk246_52:
.Lgk246_53:
	vmov r1, s12
.Lgk246_54:
.Lgk246_55:
	add r12, r10, r3
	blx r12
.Lgk246_56:
.Lgk246_57:
.Lgk246_58:
.Lgk246_59:
.Lgk246_60:
	mov r3, r0
.Lgk246_61:
	vmov s12, r3
.Lgk246_62:
	mov r3, r11
.Lgk246_63:
	cmp r4, r3
	beq .Lgk246_68
.Lgk246_64:
	ldr r12, =gk_static_326
	vldr s8, [r12]
.Lgk246_65:
	vsub.f32 s8, s8, s12
.Lgk246_66:
	vmov r0, s8
.Lgk246_67:
	b .Lgk246_69
.Lgk246_68:
	vmov r0, s12
.Lgk246_69:
.Lgk246_70:
.Lgk246_71:
.Lgk246_72:
.Lgk246_73:
	pop {r4, pc}
	.size gkfn_asin, .-gkfn_asin
	.ltorg

	.global gkfn_acos
	.type gkfn_acos, %function
gkfn_acos:
	push {lr}
	vpush {d8, d9}
.Lgk247_0:
.Lgk247_1:
.Lgk247_2:
	ldr r12, =gk_static_327
	vldr s16, [r12]
.Lgk247_3:
.Lgk247_4:
	ldr r12, =__gk_symoff_asin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk247_5:
.Lgk247_6:
.Lgk247_7:
	add r12, r10, r3
	blx r12
.Lgk247_8:
.Lgk247_9:
	vmov s12, r0
.Lgk247_10:
	vsub.f32 s16, s16, s12
.Lgk247_11:
.Lgk247_12:
	ldr r12, =gk_static_328
	vldr s12, [r12]
.Lgk247_13:
	vcmp.f32 s16, s12
	vmrs apsr_nzcv, fpscr
	bne .Lgk247_18
.Lgk247_14:
	ldr r12, =gk_static_329
	vldr s12, [r12]
.Lgk247_15:
	vmov.f32 s16, s12
.Lgk247_16:
	vmov r3, s12
.Lgk247_17:
	b .Lgk247_19
.Lgk247_18:
	mov r3, r11
.Lgk247_19:
.Lgk247_20:
	vmov r0, s16
.Lgk247_21:
.Lgk247_22:
.Lgk247_23:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_acos, .-gkfn_acos
	.ltorg

	.global gkfn_acos_rad
	.type gkfn_acos_rad, %function
gkfn_acos_rad:
	push {lr}
	vpush {d8, d9}
.Lgk248_0:
.Lgk248_1:
.Lgk248_2:
	vmov s12, r0
.Lgk248_3:
	ldr r12, =gk_static_330
	vldr s8, [r12]
.Lgk248_4:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk248_63
.Lgk248_5:
	ldr r12, =gk_static_331
	vldr s12, [r12]
.Lgk248_6:
.Lgk248_7:
	vmov s8, r0
.Lgk248_8:
	vmov.f32 s4, s12
.Lgk248_9:
	vmov.f32 s0, s8
.Lgk248_10:
	vmul.f32 s0, s0, s8
.Lgk248_11:
	vsub.f32 s4, s4, s0
.Lgk248_12:
	ldr r3, =0x0
.Lgk248_13:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk248_14:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk248_23
.Lgk248_15:
.Lgk248_16:
	vmov.f32 s4, s8
.Lgk248_17:
	vmul.f32 s4, s4, s8
.Lgk248_18:
	vsub.f32 s12, s12, s4
.Lgk248_19:
	ldr r12, =gk_static_332
	vldr s8, [r12]
.Lgk248_20:
	vsub.f32 s8, s8, s12
.Lgk248_21:
	vmov r3, s8
.Lgk248_22:
	b .Lgk248_28
.Lgk248_23:
.Lgk248_24:
	vmov.f32 s4, s8
.Lgk248_25:
	vmul.f32 s4, s4, s8
.Lgk248_26:
	vsub.f32 s12, s12, s4
.Lgk248_27:
	vmov r3, s12
.Lgk248_28:
	vmov s12, r3
.Lgk248_29:
	vsqrt.f32 s12, s12
.Lgk248_30:
.Lgk248_31:
	vmov.f32 s8, s12
.Lgk248_32:
	vmov s4, r0
.Lgk248_33:
	vsub.f32 s8, s8, s4
.Lgk248_34:
.Lgk248_35:
	vmov s4, r0
.Lgk248_36:
	vadd.f32 s12, s12, s4
.Lgk248_37:
	ldr r12, =gk_static_333
	vldr s4, [r12]
.Lgk248_38:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk248_42
.Lgk248_39:
.Lgk248_40:
	vdiv.f32 s8, s8, s12
.Lgk248_41:
	b .Lgk248_51
.Lgk248_42:
	ldr r3, =0x7f7fffff
.Lgk248_43:
	ldr r2, =0x80000000
.Lgk248_44:
	vmov r1, s8
.Lgk248_45:
	and r1, r1, r2
.Lgk248_46:
	eor r3, r3, r1
.Lgk248_47:
	vmov r1, s12
.Lgk248_48:
	and r1, r1, r2
.Lgk248_49:
	eor r3, r3, r1
.Lgk248_50:
	vmov s8, r3
.Lgk248_51:
.Lgk248_52:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk248_53:
	vmov r0, s8
.Lgk248_54:
.Lgk248_55:
	add r12, r10, r3
	blx r12
.Lgk248_56:
.Lgk248_57:
.Lgk248_58:
.Lgk248_59:
.Lgk248_60:
.Lgk248_61:
.Lgk248_62:
	b .Lgk248_126
.Lgk248_63:
	ldr r12, =gk_static_334
	vldr s12, [r12]
.Lgk248_64:
.Lgk248_65:
	vmov s8, r0
.Lgk248_66:
	vmov.f32 s4, s12
.Lgk248_67:
	vmov.f32 s0, s8
.Lgk248_68:
	vmul.f32 s0, s0, s8
.Lgk248_69:
	vsub.f32 s4, s4, s0
.Lgk248_70:
	ldr r3, =0x0
.Lgk248_71:
	vmov s0, r3
	vcvt.f32.s32 s0, s0
.Lgk248_72:
	vcmp.f32 s4, s0
	vmrs apsr_nzcv, fpscr
	bge .Lgk248_81
.Lgk248_73:
.Lgk248_74:
	vmov.f32 s4, s8
.Lgk248_75:
	vmul.f32 s4, s4, s8
.Lgk248_76:
	vsub.f32 s12, s12, s4
.Lgk248_77:
	ldr r12, =gk_static_335
	vldr s8, [r12]
.Lgk248_78:
	vsub.f32 s8, s8, s12
.Lgk248_79:
	vmov r3, s8
.Lgk248_80:
	b .Lgk248_86
.Lgk248_81:
.Lgk248_82:
	vmov.f32 s4, s8
.Lgk248_83:
	vmul.f32 s4, s4, s8
.Lgk248_84:
	vsub.f32 s12, s12, s4
.Lgk248_85:
	vmov r3, s12
.Lgk248_86:
	vmov s12, r3
.Lgk248_87:
	vsqrt.f32 s12, s12
.Lgk248_88:
.Lgk248_89:
	vmov.f32 s8, s12
.Lgk248_90:
	vmov s4, r0
.Lgk248_91:
	vadd.f32 s8, s8, s4
.Lgk248_92:
.Lgk248_93:
	vmov s4, r0
.Lgk248_94:
	vsub.f32 s12, s12, s4
.Lgk248_95:
	ldr r12, =gk_static_336
	vldr s4, [r12]
.Lgk248_96:
	vcmp.f32 s4, s12
	vmrs apsr_nzcv, fpscr
	beq .Lgk248_100
.Lgk248_97:
.Lgk248_98:
	vdiv.f32 s8, s8, s12
.Lgk248_99:
	b .Lgk248_109
.Lgk248_100:
	ldr r3, =0x7f7fffff
.Lgk248_101:
	ldr r2, =0x80000000
.Lgk248_102:
	vmov r1, s8
.Lgk248_103:
	and r1, r1, r2
.Lgk248_104:
	eor r3, r3, r1
.Lgk248_105:
	vmov r1, s12
.Lgk248_106:
	and r1, r1, r2
.Lgk248_107:
	eor r3, r3, r1
.Lgk248_108:
	vmov s8, r3
.Lgk248_109:
.Lgk248_110:
	ldr r3, =0x40490fda
.Lgk248_111:
.Lgk248_112:
	vmov s16, r3
.Lgk248_113:
.Lgk248_114:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk248_115:
	vmov r0, s8
.Lgk248_116:
.Lgk248_117:
	add r12, r10, r3
	blx r12
.Lgk248_118:
.Lgk248_119:
	vmov s12, r0
.Lgk248_120:
	vsub.f32 s16, s16, s12
.Lgk248_121:
.Lgk248_122:
.Lgk248_123:
.Lgk248_124:
.Lgk248_125:
	vmov r0, s16
.Lgk248_126:
.Lgk248_127:
.Lgk248_128:
	vpop {d8, d9}
	pop {pc}
	.size gkfn_acos_rad, .-gkfn_acos_rad
	.ltorg

	.global gkfn_sinerp
	.type gkfn_sinerp, %function
gkfn_sinerp:
	push {r4, r5, r6, lr}
.Lgk249_0:
.Lgk249_1:
	mov r4, r0
.Lgk249_2:
	mov r5, r1
.Lgk249_3:
.Lgk249_4:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk249_5:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk249_6:
	ldr r12, =gk_static_337
	vldr s12, [r12]
.Lgk249_7:
.Lgk249_8:
	vmov s8, r2
.Lgk249_9:
	vmul.f32 s12, s12, s8
.Lgk249_10:
	vmov r0, s12
.Lgk249_11:
.Lgk249_12:
	add r12, r10, r3
	blx r12
.Lgk249_13:
	mov r2, r0
.Lgk249_14:
	mov r0, r4
.Lgk249_15:
	mov r1, r5
.Lgk249_16:
.Lgk249_17:
.Lgk249_18:
	add r12, r10, r6
	blx r12
.Lgk249_19:
.Lgk249_20:
.Lgk249_21:
.Lgk249_22:
	pop {r4, r5, r6, pc}
	.size gkfn_sinerp, .-gkfn_sinerp
	.ltorg

	.global gkfn_sinerp_clamp
	.type gkfn_sinerp_clamp, %function
gkfn_sinerp_clamp:
	push {lr}
.Lgk250_0:
.Lgk250_1:
.Lgk250_2:
.Lgk250_3:
.Lgk250_4:
	ldr r12, =gk_static_338
	vldr s12, [r12]
.Lgk250_5:
	vmov s8, r2
.Lgk250_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk250_9
.Lgk250_7:
.Lgk250_8:
	b .Lgk250_22
.Lgk250_9:
	vmov s12, r2
.Lgk250_10:
	ldr r12, =gk_static_339
	vldr s8, [r12]
.Lgk250_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk250_14
.Lgk250_12:
	mov r0, r1
.Lgk250_13:
	b .Lgk250_22
.Lgk250_14:
	ldr r12, =__gk_symoff_sinerp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk250_15:
.Lgk250_16:
.Lgk250_17:
.Lgk250_18:
.Lgk250_19:
	add r12, r10, r3
	blx r12
.Lgk250_20:
.Lgk250_21:
.Lgk250_22:
.Lgk250_23:
.Lgk250_24:
	pop {pc}
	.size gkfn_sinerp_clamp, .-gkfn_sinerp_clamp
	.ltorg

	.global gkfn_coserp
	.type gkfn_coserp, %function
gkfn_coserp:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
.Lgk251_0:
.Lgk251_1:
	mov r4, r0
.Lgk251_2:
	mov r5, r1
.Lgk251_3:
.Lgk251_4:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk251_5:
	ldr r12, =gk_static_340
	vldr s16, [r12]
.Lgk251_6:
.Lgk251_7:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk251_8:
	ldr r12, =gk_static_341
	vldr s12, [r12]
.Lgk251_9:
.Lgk251_10:
	vmov s8, r2
.Lgk251_11:
	vmul.f32 s12, s12, s8
.Lgk251_12:
	vmov r0, s12
.Lgk251_13:
.Lgk251_14:
	add r12, r10, r3
	blx r12
.Lgk251_15:
.Lgk251_16:
	vmov s12, r0
.Lgk251_17:
	vsub.f32 s16, s16, s12
.Lgk251_18:
	mov r0, r4
.Lgk251_19:
	mov r1, r5
.Lgk251_20:
	vmov r2, s16
.Lgk251_21:
.Lgk251_22:
	add r12, r10, r6
	blx r12
.Lgk251_23:
.Lgk251_24:
.Lgk251_25:
.Lgk251_26:
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_coserp, .-gkfn_coserp
	.ltorg

	.global gkfn_coserp_clamp
	.type gkfn_coserp_clamp, %function
gkfn_coserp_clamp:
	push {lr}
.Lgk252_0:
.Lgk252_1:
.Lgk252_2:
.Lgk252_3:
.Lgk252_4:
	ldr r12, =gk_static_342
	vldr s12, [r12]
.Lgk252_5:
	vmov s8, r2
.Lgk252_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk252_9
.Lgk252_7:
.Lgk252_8:
	b .Lgk252_22
.Lgk252_9:
	vmov s12, r2
.Lgk252_10:
	ldr r12, =gk_static_343
	vldr s8, [r12]
.Lgk252_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk252_14
.Lgk252_12:
	mov r0, r1
.Lgk252_13:
	b .Lgk252_22
.Lgk252_14:
	ldr r12, =__gk_symoff_coserp
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk252_15:
.Lgk252_16:
.Lgk252_17:
.Lgk252_18:
.Lgk252_19:
	add r12, r10, r3
	blx r12
.Lgk252_20:
.Lgk252_21:
.Lgk252_22:
.Lgk252_23:
.Lgk252_24:
	pop {pc}
	.size gkfn_coserp_clamp, .-gkfn_coserp_clamp
	.ltorg

	.global gkfn_coserp180
	.type gkfn_coserp180, %function
gkfn_coserp180:
	push {r4, r5, r6, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk253_0:
.Lgk253_1:
	mov r4, r0
.Lgk253_2:
	mov r5, r1
.Lgk253_3:
.Lgk253_4:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	ldr r6, [r10, r12]
.Lgk253_5:
	ldr r12, =gk_static_344
	vldr s16, [r12]
.Lgk253_6:
.Lgk253_7:
	ldr r12, =gk_static_345
	vldr s20, [r12]
.Lgk253_8:
.Lgk253_9:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk253_10:
	ldr r12, =gk_static_346
	vldr s12, [r12]
.Lgk253_11:
.Lgk253_12:
	vmov s8, r2
.Lgk253_13:
	vmul.f32 s12, s12, s8
.Lgk253_14:
	vmov r0, s12
.Lgk253_15:
.Lgk253_16:
	add r12, r10, r3
	blx r12
.Lgk253_17:
.Lgk253_18:
	vmov s12, r0
.Lgk253_19:
	vsub.f32 s20, s20, s12
.Lgk253_20:
	vmul.f32 s16, s16, s20
.Lgk253_21:
	mov r0, r4
.Lgk253_22:
	mov r1, r5
.Lgk253_23:
	vmov r2, s16
.Lgk253_24:
.Lgk253_25:
	add r12, r10, r6
	blx r12
.Lgk253_26:
.Lgk253_27:
.Lgk253_28:
.Lgk253_29:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r4, r5, r6, pc}
	.size gkfn_coserp180, .-gkfn_coserp180
	.ltorg

	.global gkfn_coserp180_clamp
	.type gkfn_coserp180_clamp, %function
gkfn_coserp180_clamp:
	push {lr}
.Lgk254_0:
.Lgk254_1:
.Lgk254_2:
.Lgk254_3:
.Lgk254_4:
	ldr r12, =gk_static_347
	vldr s12, [r12]
.Lgk254_5:
	vmov s8, r2
.Lgk254_6:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk254_9
.Lgk254_7:
.Lgk254_8:
	b .Lgk254_22
.Lgk254_9:
	vmov s12, r2
.Lgk254_10:
	ldr r12, =gk_static_348
	vldr s8, [r12]
.Lgk254_11:
	vcmp.f32 s12, s8
	vmrs apsr_nzcv, fpscr
	blt .Lgk254_14
.Lgk254_12:
	mov r0, r1
.Lgk254_13:
	b .Lgk254_22
.Lgk254_14:
	ldr r12, =__gk_symoff_coserp180
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk254_15:
.Lgk254_16:
.Lgk254_17:
.Lgk254_18:
.Lgk254_19:
	add r12, r10, r3
	blx r12
.Lgk254_20:
.Lgk254_21:
.Lgk254_22:
.Lgk254_23:
.Lgk254_24:
	pop {pc}
	.size gkfn_coserp180_clamp, .-gkfn_coserp180_clamp
	.ltorg

	.global gkfn_ease_in_out
	.type gkfn_ease_in_out, %function
gkfn_ease_in_out:
	push {r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
.Lgk255_0:
.Lgk255_1:
.Lgk255_2:
.Lgk255_3:
	cmp r1, r0
	blt .Lgk255_7
.Lgk255_4:
	ldr r12, =gk_static_349
	vldr s12, [r12]
.Lgk255_5:
	vmov r0, s12
.Lgk255_6:
	b .Lgk255_92
.Lgk255_7:
	ldr r3, =0x0
.Lgk255_8:
	cmp r1, r3
	bgt .Lgk255_12
.Lgk255_9:
	ldr r12, =gk_static_350
	vldr s12, [r12]
.Lgk255_10:
	vmov r0, s12
.Lgk255_11:
	b .Lgk255_92
.Lgk255_12:
	mov r3, r0
.Lgk255_13:
	asr r3, r3, #1
.Lgk255_14:
.Lgk255_15:
	mov r2, r11
.Lgk255_16:
	cmp r3, r1
	bge .Lgk255_19
.Lgk255_17:
	add r2, r11, #8
.Lgk255_18:
.Lgk255_19:
	mov r8, r11
.Lgk255_20:
	cmp r2, r8
	beq .Lgk255_60
.Lgk255_21:
.Lgk255_22:
	sub r1, r1, r0
.Lgk255_23:
.Lgk255_24:
	ldr r12, =gk_static_351
	vldr s16, [r12]
.Lgk255_25:
.Lgk255_26:
	ldr r12, =gk_static_352
	vldr s20, [r12]
.Lgk255_27:
.Lgk255_28:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk255_29:
	ldr r12, =gk_static_353
	vldr s12, [r12]
.Lgk255_30:
.Lgk255_31:
	ldr r12, =gk_static_354
	vldr s8, [r12]
.Lgk255_32:
.Lgk255_33:
	vmov s4, r1
	vcvt.f32.s32 s4, s4
.Lgk255_34:
	vmul.f32 s8, s8, s4
.Lgk255_35:
	vmov s4, r3
	vcvt.f32.s32 s4, s4
.Lgk255_36:
	ldr r12, =gk_static_355
	vldr s0, [r12]
.Lgk255_37:
	vcmp.f32 s0, s4
	vmrs apsr_nzcv, fpscr
	beq .Lgk255_41
.Lgk255_38:
.Lgk255_39:
	vdiv.f32 s8, s8, s4
.Lgk255_40:
	b .Lgk255_50
.Lgk255_41:
	ldr r3, =0x7f7fffff
.Lgk255_42:
	ldr r1, =0x80000000
.Lgk255_43:
	vmov r0, s8
.Lgk255_44:
	and r0, r0, r1
.Lgk255_45:
	eor r3, r3, r0
.Lgk255_46:
	vmov r0, s4
.Lgk255_47:
	and r0, r0, r1
.Lgk255_48:
	eor r3, r3, r0
.Lgk255_49:
	vmov s8, r3
.Lgk255_50:
	vsub.f32 s12, s12, s8
.Lgk255_51:
	vmov r0, s12
.Lgk255_52:
.Lgk255_53:
	add r12, r10, r2
	blx r12
.Lgk255_54:
.Lgk255_55:
	vmov s12, r0
.Lgk255_56:
	vmul.f32 s20, s20, s12
.Lgk255_57:
	vadd.f32 s16, s16, s20
.Lgk255_58:
	vmov r0, s16
.Lgk255_59:
	b .Lgk255_92
.Lgk255_60:
	ldr r12, =gk_static_356
	vldr s16, [r12]
.Lgk255_61:
.Lgk255_62:
	ldr r12, =gk_static_357
	vldr s20, [r12]
.Lgk255_63:
.Lgk255_64:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk255_65:
	ldr r12, =gk_static_358
	vldr s12, [r12]
.Lgk255_66:
.Lgk255_67:
	vmov s8, r1
	vcvt.f32.s32 s8, s8
.Lgk255_68:
	vmul.f32 s12, s12, s8
.Lgk255_69:
	vmov s8, r3
	vcvt.f32.s32 s8, s8
.Lgk255_70:
	ldr r12, =gk_static_359
	vldr s4, [r12]
.Lgk255_71:
	vcmp.f32 s4, s8
	vmrs apsr_nzcv, fpscr
	beq .Lgk255_75
.Lgk255_72:
.Lgk255_73:
	vdiv.f32 s12, s12, s8
.Lgk255_74:
	b .Lgk255_84
.Lgk255_75:
	ldr r3, =0x7f7fffff
.Lgk255_76:
	ldr r1, =0x80000000
.Lgk255_77:
	vmov r0, s12
.Lgk255_78:
	and r0, r0, r1
.Lgk255_79:
	eor r3, r3, r0
.Lgk255_80:
	vmov r0, s8
.Lgk255_81:
	and r0, r0, r1
.Lgk255_82:
	eor r3, r3, r0
.Lgk255_83:
	vmov s12, r3
.Lgk255_84:
	vmov r0, s12
.Lgk255_85:
.Lgk255_86:
	add r12, r10, r2
	blx r12
.Lgk255_87:
.Lgk255_88:
	vmov s12, r0
.Lgk255_89:
	vmul.f32 s20, s20, s12
.Lgk255_90:
	vsub.f32 s16, s16, s20
.Lgk255_91:
	vmov r0, s16
.Lgk255_92:
.Lgk255_93:
.Lgk255_94:
	vpop {d10, d11}
	vpop {d8, d9}
	pop {r8, pc}
	.size gkfn_ease_in_out, .-gkfn_ease_in_out
	.ltorg

	.global gkfn_top_level
	.type gkfn_top_level, %function
gkfn_top_level:
	push {r4, lr}
.Lgk256_0:
	ldr r3, =gkfn_vector_dot
	sub r3, r3, r10
.Lgk256_1:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_2:
	ldr r3, =gkfn_vector_length
	sub r3, r3, r10
.Lgk256_3:
	ldr r12, =__gk_symoff_vector_length
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_4:
	ldr r3, =gkfn_vector_plus_bang
	sub r3, r3, r10
.Lgk256_5:
	ldr r12, =__gk_symoff_vector_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_6:
	ldr r3, =gkfn_vector_plus_star_bang
	sub r3, r3, r10
.Lgk256_7:
	ldr r12, =__gk_symoff_vector_plus_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_8:
	ldr r3, =gkfn_vector_cross_bang
	sub r3, r3, r10
.Lgk256_9:
	ldr r12, =__gk_symoff_vector_cross_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_10:
	ldr r3, =gkfn_vector_normalize_bang
	sub r3, r3, r10
.Lgk256_11:
	ldr r12, =__gk_symoff_vector_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_12:
	ldr r3, =gkfn_vector_matrix_star_bang
	sub r3, r3, r10
.Lgk256_13:
	ldr r12, =__gk_symoff_vector_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_14:
	ldr r3, =gkfn_quaternion_star_bang
	sub r3, r3, r10
.Lgk256_15:
	ldr r12, =__gk_symoff_quaternion_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_16:
	ldr r3, =gkfn_matrix_star_bang
	sub r3, r3, r10
.Lgk256_17:
	ldr r12, =__gk_symoff_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_18:
	ldr r3, =gkfn_gk_proc_suspend_test
	sub r3, r3, r10
.Lgk256_19:
	ldr r12, =__gk_symoff_gk_proc_suspend_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_20:
	ldr r3, =gkfn_gk_proc_throw_test
	sub r3, r3, r10
.Lgk256_21:
	ldr r12, =__gk_symoff_gk_proc_throw_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_22:
	ldr r3, =gkfn_gk_proc_pool_test
	sub r3, r3, r10
.Lgk256_23:
	ldr r12, =__gk_symoff_gk_proc_pool_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_24:
	ldr r3, =0xc000
.Lgk256_25:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_26:
	ldr r12, =__gk_symoff_vector_dot
	add r3, r12, r11
.Lgk256_27:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_28:
	add r12, r10, r2
	str r3, [r12, #4]
.Lgk256_29:
	ldr r12, =__gk_symoff_vector_dot
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_30:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_31:
	add r12, r10, r2
	str r3, [r12, #8]
.Lgk256_32:
	ldr r12, =__gk_symoff_proper_pair
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_33:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_34:
	add r12, r10, r2
	str r3, [r12, #12]
.Lgk256_35:
	ldr r3, =0x4d2
.Lgk256_36:
	ldr r12, =__gk_symoff__starproper_rec_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_37:
	add r12, r10, r2
	str r3, [r12, #16]
.Lgk256_38:
	ldr r3, =0xc020
.Lgk256_39:
	ldr r12, =__gk_symoff__starproper_fmt_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_40:
	ldr r3, =0xc050
.Lgk256_41:
	ldr r12, =__gk_symoff__starproper_str_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_42:
	ldr r3, =gkfn_gk_make_pair
	sub r3, r3, r10
.Lgk256_43:
	ldr r12, =__gk_symoff_gk_make_pair
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_44:
	ldr r3, =gkfn_gk_rec_num
	sub r3, r3, r10
.Lgk256_45:
	ldr r12, =__gk_symoff_gk_rec_num
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_46:
	ldr r3, =gkfn_gk_fmt_test
	sub r3, r3, r10
.Lgk256_47:
	ldr r12, =__gk_symoff_gk_fmt_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_48:
	ldr r3, =gkfn_gk_proc_catch_test
	sub r3, r3, r10
.Lgk256_49:
	ldr r12, =__gk_symoff_gk_proc_catch_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_50:
	ldr r3, =gkfn_gk_proc_catch_nested_test
	sub r3, r3, r10
.Lgk256_51:
	ldr r12, =__gk_symoff_gk_proc_catch_nested_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_52:
	ldr r3, =gkfn_gk_proc_catch_miss_test
	sub r3, r3, r10
.Lgk256_53:
	ldr r12, =__gk_symoff_gk_proc_catch_miss_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_54:
	ldr r3, =gkfn_gk_proc_pool_fl_test
	sub r3, r3, r10
.Lgk256_55:
	ldr r12, =__gk_symoff_gk_proc_pool_fl_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_56:
	ldr r3, =0xc060
.Lgk256_57:
	ldr r12, =__gk_symoff__starproper_rec2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_58:
	ldr r3, =gkfn_gk_rec2_num
	sub r3, r3, r10
.Lgk256_59:
	ldr r12, =__gk_symoff_gk_rec2_num
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_60:
	ldr r3, =0xc080
.Lgk256_61:
	ldr r12, =__gk_symoff__starproper_str2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_62:
	ldr r3, =gkfn_gk_fmt2_test
	sub r3, r3, r10
.Lgk256_63:
	ldr r12, =__gk_symoff_gk_fmt2_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_64:
	ldr r3, =gkfn_gk_fmt2_dest
	sub r3, r3, r10
.Lgk256_65:
	ldr r12, =__gk_symoff_gk_fmt2_dest
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_66:
	ldr r3, =gkfn_gk_catch_form_thrower
	sub r3, r3, r10
.Lgk256_67:
	ldr r12, =__gk_symoff_gk_catch_form_thrower
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_68:
	ldr r3, =gkfn_gk_proc_catch_form_test
	sub r3, r3, r10
.Lgk256_69:
	ldr r12, =__gk_symoff_gk_proc_catch_form_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_70:
	ldr r3, =gkfn_gk_proc_catch_form_disarm_test
	sub r3, r3, r10
.Lgk256_71:
	ldr r12, =__gk_symoff_gk_proc_catch_form_disarm_test
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_72:
	ldr r3, =gkfn_gk_soak_step
	sub r3, r3, r10
.Lgk256_73:
	ldr r12, =__gk_symoff_gk_soak_step
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_74:
	ldr r3, =gkfn_gk_soak_worker
	sub r3, r3, r10
.Lgk256_75:
	ldr r12, =__gk_symoff_gk_soak_worker
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_76:
	ldr r3, =gkfn_truncate
	sub r3, r3, r10
.Lgk256_77:
	ldr r12, =__gk_symoff_truncate
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_78:
	ldr r3, =gkfn_integral_q
	sub r3, r3, r10
.Lgk256_79:
	ldr r12, =__gk_symoff_integral_q
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_80:
	ldr r3, =gkfn_fractional_part
	sub r3, r3, r10
.Lgk256_81:
	ldr r12, =__gk_symoff_fractional_part
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_82:
	ldr r3, =gkfn_log2
	sub r3, r3, r10
.Lgk256_83:
	ldr r12, =__gk_symoff_log2
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_84:
	ldr r3, =gkfn_seek
	sub r3, r3, r10
.Lgk256_85:
	ldr r12, =__gk_symoff_seek
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_86:
	ldr r3, =gkfn_lerp
	sub r3, r3, r10
.Lgk256_87:
	ldr r12, =__gk_symoff_lerp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_88:
	ldr r3, =gkfn_lerp_scale
	sub r3, r3, r10
.Lgk256_89:
	ldr r12, =__gk_symoff_lerp_scale
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_90:
	ldr r3, =gkfn_lerp_clamp
	sub r3, r3, r10
.Lgk256_91:
	ldr r12, =__gk_symoff_lerp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_92:
	ldr r3, =gkfn_seekl
	sub r3, r3, r10
.Lgk256_93:
	ldr r12, =__gk_symoff_seekl
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_94:
	ldr r3, =0x0
.Lgk256_95:
	ldr r12, =__gk_symoff__star_x5fvu_reg_R_x5f_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_96:
	ldr r3, =gkfn_rand_vu_init
	sub r3, r3, r10
.Lgk256_97:
	ldr r12, =__gk_symoff_rand_vu_init
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_98:
	ldr r12, =__gk_symoff_rand_vu_init
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_99:
	ldr r12, =gk_static_11
	vldr s12, [r12]
.Lgk256_100:
	vmov r0, s12
.Lgk256_101:
.Lgk256_102:
	add r12, r10, r3
	blx r12
.Lgk256_103:
.Lgk256_104:
	ldr r3, =gkfn_rand_vu
	sub r3, r3, r10
.Lgk256_105:
	ldr r12, =__gk_symoff_rand_vu
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_106:
	ldr r3, =gkfn_rand_vu_nostep
	sub r3, r3, r10
.Lgk256_107:
	ldr r12, =__gk_symoff_rand_vu_nostep
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_108:
	ldr r3, =gkfn_rand_vu_float_range
	sub r3, r3, r10
.Lgk256_109:
	ldr r12, =__gk_symoff_rand_vu_float_range
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_110:
	ldr r3, =gkfn_rand_vu_percent_q
	sub r3, r3, r10
.Lgk256_111:
	ldr r12, =__gk_symoff_rand_vu_percent_q
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_112:
	ldr r3, =gkfn_rand_vu_int_range
	sub r3, r3, r10
.Lgk256_113:
	ldr r12, =__gk_symoff_rand_vu_int_range
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_114:
	ldr r3, =gkfn_rand_vu_int_count
	sub r3, r3, r10
.Lgk256_115:
	ldr r12, =__gk_symoff_rand_vu_int_count
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_116:
	ldr r12, =__gk_symoff_global
	add r0, r12, r11
.Lgk256_117:
	ldr r12, =__gk_symoff_random_generator
	add r12, r12, r11
	ldr r1, [r10, r12]
.Lgk256_118:
	ldr r12, =__gk_symoff_random_generator
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_119:
	add r12, r10, r3
	ldr r3, [r12, #16]
.Lgk256_120:
.Lgk256_121:
.Lgk256_122:
.Lgk256_123:
	add r12, r10, r3
	blx r12
.Lgk256_124:
.Lgk256_125:
	ldr r12, =__gk_symoff__starrandom_generator_star
	add r12, r12, r11
	str r0, [r10, r12]
.Lgk256_126:
	ldr r3, =0x666edd1e
.Lgk256_127:
	ldr r12, =__gk_symoff__starrandom_generator_star
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_128:
	add r12, r10, r2
	str r3, [r12, #4]
.Lgk256_129:
	ldr r3, =gkfn_rand_uint31_gen
	sub r3, r3, r10
.Lgk256_130:
	ldr r12, =__gk_symoff_rand_uint31_gen
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_131:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_132:
	ldr r1, =0x0
.Lgk256_133:
	ldr r2, =gkfn__x28method_x20new_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_134:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_135:
.Lgk256_136:
.Lgk256_137:
.Lgk256_138:
.Lgk256_139:
	add r12, r10, r3
	blx r12
.Lgk256_140:
.Lgk256_141:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_142:
	ldr r1, =0x4
.Lgk256_143:
	ldr r2, =gkfn__x28method_x20length_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_144:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_145:
.Lgk256_146:
.Lgk256_147:
.Lgk256_148:
.Lgk256_149:
	add r12, r10, r3
	blx r12
.Lgk256_150:
.Lgk256_151:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_152:
	ldr r1, =0x5
.Lgk256_153:
	ldr r2, =gkfn__x28method_x20asize_of_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_154:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_155:
.Lgk256_156:
.Lgk256_157:
.Lgk256_158:
.Lgk256_159:
	add r12, r10, r3
	blx r12
.Lgk256_160:
.Lgk256_161:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_162:
	ldr r1, =0x9
.Lgk256_163:
	ldr r2, =gkfn__x28method_x20get_bit_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_164:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_165:
.Lgk256_166:
.Lgk256_167:
.Lgk256_168:
.Lgk256_169:
	add r12, r10, r3
	blx r12
.Lgk256_170:
.Lgk256_171:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_172:
	ldr r1, =0xa
.Lgk256_173:
	ldr r2, =gkfn__x28method_x20clear_bit_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_174:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_175:
.Lgk256_176:
.Lgk256_177:
.Lgk256_178:
.Lgk256_179:
	add r12, r10, r3
	blx r12
.Lgk256_180:
.Lgk256_181:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_182:
	ldr r1, =0xb
.Lgk256_183:
	ldr r2, =gkfn__x28method_x20set_bit_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_184:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_185:
.Lgk256_186:
.Lgk256_187:
.Lgk256_188:
.Lgk256_189:
	add r12, r10, r3
	blx r12
.Lgk256_190:
.Lgk256_191:
	ldr r12, =__gk_symoff_bit_array
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_192:
	ldr r1, =0xc
.Lgk256_193:
	ldr r2, =gkfn__x28method_x20clear_all_bang_x20bit_array_x29
	sub r2, r2, r10
.Lgk256_194:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_195:
.Lgk256_196:
.Lgk256_197:
.Lgk256_198:
.Lgk256_199:
	add r12, r10, r3
	blx r12
.Lgk256_200:
.Lgk256_201:
	ldr r12, =__gk_symoff_vector4w
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_202:
	ldr r1, =0x2
.Lgk256_203:
	ldr r2, =gkfn__x28method_x20print_x20vector4w_x29
	sub r2, r2, r10
.Lgk256_204:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_205:
.Lgk256_206:
.Lgk256_207:
.Lgk256_208:
.Lgk256_209:
	add r12, r10, r3
	blx r12
.Lgk256_210:
.Lgk256_211:
	ldr r12, =__gk_symoff_vector
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_212:
	ldr r1, =0x3
.Lgk256_213:
	ldr r2, =gkfn__x28method_x20inspect_x20vector_x29
	sub r2, r2, r10
.Lgk256_214:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_215:
.Lgk256_216:
.Lgk256_217:
.Lgk256_218:
.Lgk256_219:
	add r12, r10, r3
	blx r12
.Lgk256_220:
.Lgk256_221:
	ldr r12, =__gk_symoff_vector
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_222:
	ldr r1, =0x2
.Lgk256_223:
	ldr r2, =gkfn__x28method_x20print_x20vector_x29
	sub r2, r2, r10
.Lgk256_224:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_225:
.Lgk256_226:
.Lgk256_227:
.Lgk256_228:
.Lgk256_229:
	add r12, r10, r3
	blx r12
.Lgk256_230:
.Lgk256_231:
	ldr r3, =0xc180
.Lgk256_232:
	ldr r12, =__gk_symoff__starnull_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_233:
	ldr r3, =0xc190
.Lgk256_234:
	ldr r12, =__gk_symoff__staridentity_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_235:
	ldr r3, =0xc1a0
.Lgk256_236:
	ldr r12, =__gk_symoff__starx_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_237:
	ldr r3, =0xc1b0
.Lgk256_238:
	ldr r12, =__gk_symoff__stary_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_239:
	ldr r3, =0xc1c0
.Lgk256_240:
	ldr r12, =__gk_symoff__starz_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_241:
	ldr r3, =0xc1d0
.Lgk256_242:
	ldr r12, =__gk_symoff__starup_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_243:
	ldr r3, =0x10
.Lgk256_244:
	ldr r12, =__gk_symoff_vector_array
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_245:
	add r12, r10, r2
	strh r3, [r12, #16]
.Lgk256_246:
	ldr r3, =0x20
.Lgk256_247:
	ldr r12, =__gk_symoff_box8s_array
	add r12, r12, r11
	ldr r2, [r10, r12]
.Lgk256_248:
	add r12, r10, r2
	strh r3, [r12, #16]
.Lgk256_249:
	ldr r3, =gkfn_vector_dot_vu
	sub r3, r3, r10
.Lgk256_250:
	ldr r12, =__gk_symoff_vector_dot_vu
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_251:
	ldr r3, =gkfn_vector4_dot
	sub r3, r3, r10
.Lgk256_252:
	ldr r12, =__gk_symoff_vector4_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_253:
	ldr r3, =gkfn_vector4_dot_vu
	sub r3, r3, r10
.Lgk256_254:
	ldr r12, =__gk_symoff_vector4_dot_vu
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_255:
	ldr r3, =gkfn_vector__bang
	sub r3, r3, r10
.Lgk256_256:
	ldr r12, =__gk_symoff_vector__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_257:
	ldr r3, =gkfn_vector_zero_bang
	sub r3, r3, r10
.Lgk256_258:
	ldr r12, =__gk_symoff_vector_zero_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_259:
	ldr r3, =gkfn_vector_reset_bang
	sub r3, r3, r10
.Lgk256_260:
	ldr r12, =__gk_symoff_vector_reset_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_261:
	ldr r3, =gkfn_vector_copy_bang
	sub r3, r3, r10
.Lgk256_262:
	ldr r12, =__gk_symoff_vector_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_263:
	ldr r3, =0xc200
.Lgk256_264:
	ldr r12, =__gk_symoff__starzero_vector_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_265:
	ldr r3, =gkfn_matrix_copy_bang
	sub r3, r3, r10
.Lgk256_266:
	ldr r12, =__gk_symoff_matrix_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_267:
	ldr r3, =0xc210
.Lgk256_268:
	ldr r12, =__gk_symoff__starunity_quaternion_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_269:
	ldr r3, =gkfn_vector_plusfloat_bang
	sub r3, r3, r10
.Lgk256_270:
	ldr r12, =__gk_symoff_vector_plusfloat_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_271:
	ldr r3, =gkfn_vector_star_bang
	sub r3, r3, r10
.Lgk256_272:
	ldr r12, =__gk_symoff_vector_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_273:
	ldr r3, =gkfn_vector__star_bang
	sub r3, r3, r10
.Lgk256_274:
	ldr r12, =__gk_symoff_vector__star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_275:
	ldr r3, =gkfn_vector_sl_bang
	sub r3, r3, r10
.Lgk256_276:
	ldr r12, =__gk_symoff_vector_sl_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_277:
	ldr r3, =gkfn_vector_float_star_bang
	sub r3, r3, r10
.Lgk256_278:
	ldr r12, =__gk_symoff_vector_float_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_279:
	ldr r3, =gkfn_vector_average_bang
	sub r3, r3, r10
.Lgk256_280:
	ldr r12, =__gk_symoff_vector_average_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_281:
	ldr r3, =gkfn_vector_plusfloat_star_bang
	sub r3, r3, r10
.Lgk256_282:
	ldr r12, =__gk_symoff_vector_plusfloat_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_283:
	ldr r3, =gkfn_vector__float_star_bang
	sub r3, r3, r10
.Lgk256_284:
	ldr r12, =__gk_symoff_vector__float_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_285:
	ldr r3, =gkfn_vector_float_sl_bang
	sub r3, r3, r10
.Lgk256_286:
	ldr r12, =__gk_symoff_vector_float_sl_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_287:
	ldr r3, =gkfn_vector_negate_bang
	sub r3, r3, r10
.Lgk256_288:
	ldr r12, =__gk_symoff_vector_negate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_289:
	ldr r3, =gkfn_vector_negate_in_place_bang
	sub r3, r3, r10
.Lgk256_290:
	ldr r12, =__gk_symoff_vector_negate_in_place_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_291:
	ldr r3, =gkfn_vector_eq
	sub r3, r3, r10
.Lgk256_292:
	ldr r12, =__gk_symoff_vector_eq
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_293:
	ldr r3, =gkfn_vector_delta
	sub r3, r3, r10
.Lgk256_294:
	ldr r12, =__gk_symoff_vector_delta
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_295:
	ldr r3, =gkfn_vector_seek_bang
	sub r3, r3, r10
.Lgk256_296:
	ldr r12, =__gk_symoff_vector_seek_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_297:
	ldr r3, =gkfn_vector_seek_2d_xz_smooth_bang
	sub r3, r3, r10
.Lgk256_298:
	ldr r12, =__gk_symoff_vector_seek_2d_xz_smooth_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_299:
	ldr r3, =gkfn_vector_seek_2d_yz_smooth_bang
	sub r3, r3, r10
.Lgk256_300:
	ldr r12, =__gk_symoff_vector_seek_2d_yz_smooth_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_301:
	ldr r3, =gkfn_vector_seek_3d_smooth_bang
	sub r3, r3, r10
.Lgk256_302:
	ldr r12, =__gk_symoff_vector_seek_3d_smooth_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_303:
	ldr r3, =gkfn_seek_with_smooth
	sub r3, r3, r10
.Lgk256_304:
	ldr r12, =__gk_symoff_seek_with_smooth
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_305:
	ldr r3, =gkfn_vector_identity_bang
	sub r3, r3, r10
.Lgk256_306:
	ldr r12, =__gk_symoff_vector_identity_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_307:
	ldr r3, =gkfn_vector_seconds
	sub r3, r3, r10
.Lgk256_308:
	ldr r12, =__gk_symoff_vector_seconds
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_309:
	ldr r3, =gkfn_vector_seconds_bang
	sub r3, r3, r10
.Lgk256_310:
	ldr r12, =__gk_symoff_vector_seconds_bang
	add r12, r12, r11
	str r3, [r10, r12]
	b .Lgkpool_6
	.ltorg
.Lgkpool_6:
.Lgk256_311:
	ldr r3, =gkfn_vector_v_bang
	sub r3, r3, r10
.Lgk256_312:
	ldr r12, =__gk_symoff_vector_v_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_313:
	ldr r3, =gkfn_vector_v_plus_bang
	sub r3, r3, r10
.Lgk256_314:
	ldr r12, =__gk_symoff_vector_v_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_315:
	ldr r3, =gkfn_vector_v_starfloat_plus_bang
	sub r3, r3, r10
.Lgk256_316:
	ldr r12, =__gk_symoff_vector_v_starfloat_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_317:
	ldr r3, =gkfn_vector_v_plus_plus_bang
	sub r3, r3, r10
.Lgk256_318:
	ldr r12, =__gk_symoff_vector_v_plus_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_319:
	ldr r3, =gkfn_vector_v_starfloat_bang
	sub r3, r3, r10
.Lgk256_320:
	ldr r12, =__gk_symoff_vector_v_starfloat_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_321:
	ldr r3, =gkfn_vector_v_starfloat_plus_plus_bang
	sub r3, r3, r10
.Lgk256_322:
	ldr r12, =__gk_symoff_vector_v_starfloat_plus_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_323:
	ldr r3, =gkfn_vector_to_ups_bang
	sub r3, r3, r10
.Lgk256_324:
	ldr r12, =__gk_symoff_vector_to_ups_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_325:
	ldr r3, =gkfn_vector_from_ups_bang
	sub r3, r3, r10
.Lgk256_326:
	ldr r12, =__gk_symoff_vector_from_ups_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_327:
	ldr r3, =gkfn_vector_length_squared
	sub r3, r3, r10
.Lgk256_328:
	ldr r12, =__gk_symoff_vector_length_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_329:
	ldr r3, =gkfn_vector_xz_length_squared
	sub r3, r3, r10
.Lgk256_330:
	ldr r12, =__gk_symoff_vector_xz_length_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_331:
	ldr r3, =gkfn_vector_xz_length
	sub r3, r3, r10
.Lgk256_332:
	ldr r12, =__gk_symoff_vector_xz_length
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_333:
	ldr r3, =gkfn_vector_vector_distance
	sub r3, r3, r10
.Lgk256_334:
	ldr r12, =__gk_symoff_vector_vector_distance
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_335:
	ldr r3, =gkfn_vector_vector_distance_squared
	sub r3, r3, r10
.Lgk256_336:
	ldr r12, =__gk_symoff_vector_vector_distance_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_337:
	ldr r3, =gkfn_vector_vector_xz_distance
	sub r3, r3, r10
.Lgk256_338:
	ldr r12, =__gk_symoff_vector_vector_xz_distance
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_339:
	ldr r3, =gkfn_vector_vector_xz_distance_squared
	sub r3, r3, r10
.Lgk256_340:
	ldr r12, =__gk_symoff_vector_vector_xz_distance_squared
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_341:
	ldr r3, =gkfn_vector_normalize_ret_len_bang
	sub r3, r3, r10
.Lgk256_342:
	ldr r12, =__gk_symoff_vector_normalize_ret_len_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_343:
	ldr r3, =gkfn_vector_normalize_copy_bang
	sub r3, r3, r10
.Lgk256_344:
	ldr r12, =__gk_symoff_vector_normalize_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_345:
	ldr r3, =gkfn_vector_xz_normalize_bang
	sub r3, r3, r10
.Lgk256_346:
	ldr r12, =__gk_symoff_vector_xz_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_347:
	ldr r3, =gkfn_vector_length_max_bang
	sub r3, r3, r10
.Lgk256_348:
	ldr r12, =__gk_symoff_vector_length_max_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_349:
	ldr r3, =gkfn_vector_xz_length_max_bang
	sub r3, r3, r10
.Lgk256_350:
	ldr r12, =__gk_symoff_vector_xz_length_max_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_351:
	ldr r3, =gkfn_vector_rotate_around_y_bang
	sub r3, r3, r10
.Lgk256_352:
	ldr r12, =__gk_symoff_vector_rotate_around_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_353:
	ldr r3, =gkfn_rotate_y_lt_vector_plusvector
	sub r3, r3, r10
.Lgk256_354:
	ldr r12, =__gk_symoff_rotate_y_lt_vector_plusvector
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_355:
	ldr r3, =gkfn_vector_cvt_x2ew_x2es_bang
	sub r3, r3, r10
.Lgk256_356:
	ldr r12, =__gk_symoff_vector_cvt_x2ew_x2es_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_357:
	ldr r3, =gkfn_vector_cvt_x2es_x2ew_bang
	sub r3, r3, r10
.Lgk256_358:
	ldr r12, =__gk_symoff_vector_cvt_x2es_x2ew_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_359:
	ldr r3, =gkfn_rot_zxy_from_vector_bang
	sub r3, r3, r10
.Lgk256_360:
	ldr r12, =__gk_symoff_rot_zxy_from_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_361:
	ldr r3, =gkfn_rot_zyx_from_vector_bang
	sub r3, r3, r10
.Lgk256_362:
	ldr r12, =__gk_symoff_rot_zyx_from_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_363:
	ldr r3, =gkfn_vector_lerp_bang
	sub r3, r3, r10
.Lgk256_364:
	ldr r12, =__gk_symoff_vector_lerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_365:
	ldr r3, =gkfn_vector_lerp_clamp_bang
	sub r3, r3, r10
.Lgk256_366:
	ldr r12, =__gk_symoff_vector_lerp_clamp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_367:
	ldr r3, =gkfn_vector4_lerp_bang
	sub r3, r3, r10
.Lgk256_368:
	ldr r12, =__gk_symoff_vector4_lerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_369:
	ldr r3, =gkfn_vector4_lerp_clamp_bang
	sub r3, r3, r10
.Lgk256_370:
	ldr r12, =__gk_symoff_vector4_lerp_clamp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_371:
	ldr r3, =gkfn_vector_degi
	sub r3, r3, r10
.Lgk256_372:
	ldr r12, =__gk_symoff_vector_degi
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_373:
	ldr r3, =gkfn_vector_degf
	sub r3, r3, r10
.Lgk256_374:
	ldr r12, =__gk_symoff_vector_degf
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_375:
	ldr r3, =gkfn_vector_degmod
	sub r3, r3, r10
.Lgk256_376:
	ldr r12, =__gk_symoff_vector_degmod
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_377:
	ldr r3, =gkfn_vector_deg_diff
	sub r3, r3, r10
.Lgk256_378:
	ldr r12, =__gk_symoff_vector_deg_diff
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_379:
	ldr r3, =gkfn_vector_deg_lerp_clamp_bang
	sub r3, r3, r10
.Lgk256_380:
	ldr r12, =__gk_symoff_vector_deg_lerp_clamp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_381:
	ldr r3, =gkfn_vector3s_copy_bang
	sub r3, r3, r10
.Lgk256_382:
	ldr r12, =__gk_symoff_vector3s_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_383:
	ldr r3, =gkfn_vector3s_plus_bang
	sub r3, r3, r10
.Lgk256_384:
	ldr r12, =__gk_symoff_vector3s_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_385:
	ldr r3, =gkfn_vector3s_starfloat_bang
	sub r3, r3, r10
.Lgk256_386:
	ldr r12, =__gk_symoff_vector3s_starfloat_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_387:
	ldr r3, =gkfn_vector3s__bang
	sub r3, r3, r10
.Lgk256_388:
	ldr r12, =__gk_symoff_vector3s__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_389:
	ldr r3, =gkfn_spheres_overlap_q
	sub r3, r3, r10
.Lgk256_390:
	ldr r12, =__gk_symoff_spheres_overlap_q
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_391:
	ldr r3, =gkfn_sphere_lt_vector_bang
	sub r3, r3, r10
.Lgk256_392:
	ldr r12, =__gk_symoff_sphere_lt_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_393:
	ldr r3, =gkfn_sphere_lt_vector_plusr_bang
	sub r3, r3, r10
.Lgk256_394:
	ldr r12, =__gk_symoff_sphere_lt_vector_plusr_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_395:
	ldr r3, =gkfn_rand_vu_sphere_point_bang
	sub r3, r3, r10
.Lgk256_396:
	ldr r12, =__gk_symoff_rand_vu_sphere_point_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_397:
	ldr r12, =__gk_symoff_matrix
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_398:
	ldr r1, =0x3
.Lgk256_399:
	ldr r2, =gkfn__x28method_x20inspect_x20matrix_x29
	sub r2, r2, r10
.Lgk256_400:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_401:
.Lgk256_402:
.Lgk256_403:
.Lgk256_404:
.Lgk256_405:
	add r12, r10, r3
	blx r12
.Lgk256_406:
.Lgk256_407:
	ldr r12, =__gk_symoff_matrix3
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_408:
	ldr r1, =0x3
.Lgk256_409:
	ldr r2, =gkfn__x28method_x20inspect_x20matrix3_x29
	sub r2, r2, r10
.Lgk256_410:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_411:
.Lgk256_412:
.Lgk256_413:
.Lgk256_414:
.Lgk256_415:
	add r12, r10, r3
	blx r12
.Lgk256_416:
.Lgk256_417:
	ldr r3, =gkfn_matrix_identity_bang
	sub r3, r3, r10
.Lgk256_418:
	ldr r12, =__gk_symoff_matrix_identity_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_419:
	ldr r12, =__gk_symoff_global
	add r0, r12, r11
.Lgk256_420:
	ldr r12, =__gk_symoff_matrix
	add r12, r12, r11
	ldr r1, [r10, r12]
.Lgk256_421:
	ldr r12, =__gk_symoff_matrix
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_422:
	add r12, r10, r3
	ldr r3, [r12, #16]
.Lgk256_423:
.Lgk256_424:
.Lgk256_425:
.Lgk256_426:
	add r12, r10, r3
	blx r12
.Lgk256_427:
.Lgk256_428:
.Lgk256_429:
	ldr r12, =__gk_symoff__staridentity_matrix_star
	add r12, r12, r11
	str r0, [r10, r12]
.Lgk256_430:
	ldr r12, =__gk_symoff_matrix_identity_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_431:
	ldr r12, =__gk_symoff__staridentity_matrix_star
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_432:
.Lgk256_433:
.Lgk256_434:
	add r12, r10, r3
	blx r12
.Lgk256_435:
.Lgk256_436:
	ldr r3, =gkfn_matrix_plus_bang
	sub r3, r3, r10
.Lgk256_437:
	ldr r12, =__gk_symoff_matrix_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_438:
	ldr r3, =gkfn_matrix__bang
	sub r3, r3, r10
.Lgk256_439:
	ldr r12, =__gk_symoff_matrix__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_440:
	ldr r3, =gkfn_matrixp_star_bang
	sub r3, r3, r10
.Lgk256_441:
	ldr r12, =__gk_symoff_matrixp_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_442:
	ldr r3, =gkfn_vector_rotate_star_bang
	sub r3, r3, r10
.Lgk256_443:
	ldr r12, =__gk_symoff_vector_rotate_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_444:
	ldr r3, =gkfn_vector3s_matrix_star_bang
	sub r3, r3, r10
.Lgk256_445:
	ldr r12, =__gk_symoff_vector3s_matrix_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_446:
	ldr r3, =gkfn_vector3s_rotate_star_bang
	sub r3, r3, r10
.Lgk256_447:
	ldr r12, =__gk_symoff_vector3s_rotate_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_448:
	ldr r3, =gkfn_matrix_transpose_bang
	sub r3, r3, r10
.Lgk256_449:
	ldr r12, =__gk_symoff_matrix_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_450:
	ldr r3, =gkfn_matrix_inverse_of_rot_trans_bang
	sub r3, r3, r10
.Lgk256_451:
	ldr r12, =__gk_symoff_matrix_inverse_of_rot_trans_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_452:
	ldr r3, =gkfn_matrix_4x4_inverse_bang
	sub r3, r3, r10
.Lgk256_453:
	ldr r12, =__gk_symoff_matrix_4x4_inverse_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_454:
	ldr r3, =gkfn_matrix_translate_bang
	sub r3, r3, r10
.Lgk256_455:
	ldr r12, =__gk_symoff_matrix_translate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_456:
	ldr r3, =gkfn_matrix_translate_plus_bang
	sub r3, r3, r10
.Lgk256_457:
	ldr r12, =__gk_symoff_matrix_translate_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_458:
	ldr r3, =gkfn_matrix_scale_bang
	sub r3, r3, r10
.Lgk256_459:
	ldr r12, =__gk_symoff_matrix_scale_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_460:
	ldr r3, =gkfn_scale_matrix_bang
	sub r3, r3, r10
.Lgk256_461:
	ldr r12, =__gk_symoff_scale_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_462:
	ldr r3, =gkfn_matrix_inv_scale_bang
	sub r3, r3, r10
.Lgk256_463:
	ldr r12, =__gk_symoff_matrix_inv_scale_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_464:
	ldr r3, =gkfn_column_scale_matrix_bang
	sub r3, r3, r10
.Lgk256_465:
	ldr r12, =__gk_symoff_column_scale_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_466:
	ldr r3, =gkfn_matrix_rotate_x_bang
	sub r3, r3, r10
.Lgk256_467:
	ldr r12, =__gk_symoff_matrix_rotate_x_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_468:
	ldr r3, =gkfn_matrix_rotate_y_bang
	sub r3, r3, r10
.Lgk256_469:
	ldr r12, =__gk_symoff_matrix_rotate_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_470:
	ldr r3, =gkfn_matrix_rotate_z_bang
	sub r3, r3, r10
.Lgk256_471:
	ldr r12, =__gk_symoff_matrix_rotate_z_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_472:
	ldr r3, =gkfn_matrix_rotate_zyx_bang
	sub r3, r3, r10
.Lgk256_473:
	ldr r12, =__gk_symoff_matrix_rotate_zyx_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_474:
	ldr r3, =gkfn_matrix_rotate_xyz_bang
	sub r3, r3, r10
.Lgk256_475:
	ldr r12, =__gk_symoff_matrix_rotate_xyz_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_476:
	ldr r3, =gkfn_matrix_rotate_zxy_bang
	sub r3, r3, r10
.Lgk256_477:
	ldr r12, =__gk_symoff_matrix_rotate_zxy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_478:
	ldr r3, =gkfn_matrix_rotate_yxz_bang
	sub r3, r3, r10
.Lgk256_479:
	ldr r12, =__gk_symoff_matrix_rotate_yxz_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_480:
	ldr r3, =gkfn_matrix_rotate_yzx_bang
	sub r3, r3, r10
.Lgk256_481:
	ldr r12, =__gk_symoff_matrix_rotate_yzx_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_482:
	ldr r3, =gkfn_matrix_rotate_yxy_bang
	sub r3, r3, r10
.Lgk256_483:
	ldr r12, =__gk_symoff_matrix_rotate_yxy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_484:
	ldr r3, =gkfn_matrix_rotate_yx_bang
	sub r3, r3, r10
.Lgk256_485:
	ldr r12, =__gk_symoff_matrix_rotate_yx_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_486:
	ldr r3, =gkfn_matrix_axis_sin_cos_vu_bang
	sub r3, r3, r10
.Lgk256_487:
	ldr r12, =__gk_symoff_matrix_axis_sin_cos_vu_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_488:
	ldr r3, =gkfn_matrix_axis_sin_cos_bang
	sub r3, r3, r10
.Lgk256_489:
	ldr r12, =__gk_symoff_matrix_axis_sin_cos_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_490:
	ldr r3, =gkfn_matrix_axis_angle_bang
	sub r3, r3, r10
.Lgk256_491:
	ldr r12, =__gk_symoff_matrix_axis_angle_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_492:
	ldr r3, =gkfn_matrix_lerp_bang
	sub r3, r3, r10
.Lgk256_493:
	ldr r12, =__gk_symoff_matrix_lerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_494:
	ldr r3, =gkfn_matrix_3x3_determinant
	sub r3, r3, r10
.Lgk256_495:
	ldr r12, =__gk_symoff_matrix_3x3_determinant
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_496:
	ldr r3, =gkfn_matrix3_determinant
	sub r3, r3, r10
.Lgk256_497:
	ldr r12, =__gk_symoff_matrix3_determinant
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_498:
	ldr r3, =gkfn_matrix_3x3_inverse_bang
	sub r3, r3, r10
.Lgk256_499:
	ldr r12, =__gk_symoff_matrix_3x3_inverse_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_500:
	ldr r3, =gkfn_matrix_3x3_inverse_transpose_bang
	sub r3, r3, r10
.Lgk256_501:
	ldr r12, =__gk_symoff_matrix_3x3_inverse_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_502:
	ldr r3, =gkfn_matrix3_inverse_transpose_bang
	sub r3, r3, r10
.Lgk256_503:
	ldr r12, =__gk_symoff_matrix3_inverse_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_504:
	ldr r3, =gkfn_matrix_4x4_determinant
	sub r3, r3, r10
.Lgk256_505:
	ldr r12, =__gk_symoff_matrix_4x4_determinant
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_506:
	ldr r3, =gkfn_matrix_4x4_inverse_transpose_bang
	sub r3, r3, r10
.Lgk256_507:
	ldr r12, =__gk_symoff_matrix_4x4_inverse_transpose_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_508:
	ldr r3, =gkfn_matrix_y_angle
	sub r3, r3, r10
.Lgk256_509:
	ldr r12, =__gk_symoff_matrix_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_510:
	ldr r12, =__gk_symoff_matrix
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_511:
	ldr r1, =0x9
.Lgk256_512:
	ldr r2, =gkfn__x28method_x20transform_vectors_bang_x20matrix_x29
	sub r2, r2, r10
.Lgk256_513:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_514:
.Lgk256_515:
.Lgk256_516:
.Lgk256_517:
.Lgk256_518:
	add r12, r10, r3
	blx r12
.Lgk256_519:
.Lgk256_520:
	ldr r12, =__gk_symoff_quaternion
	add r12, r12, r11
	ldr r0, [r10, r12]
.Lgk256_521:
	ldr r1, =0x3
.Lgk256_522:
	ldr r2, =gkfn__x28method_x20inspect_x20quaternion_x29
	sub r2, r2, r10
.Lgk256_523:
	ldr r12, =__gk_symoff_method_set_bang
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_524:
.Lgk256_525:
.Lgk256_526:
.Lgk256_527:
.Lgk256_528:
	add r12, r10, r3
	blx r12
.Lgk256_529:
.Lgk256_530:
	ldr r3, =gkfn_quaternion_axis_angle_bang
	sub r3, r3, r10
.Lgk256_531:
	ldr r12, =__gk_symoff_quaternion_axis_angle_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_532:
	ldr r3, =gkfn_quaternion_vector_angle_bang
	sub r3, r3, r10
.Lgk256_533:
	ldr r12, =__gk_symoff_quaternion_vector_angle_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_534:
	ldr r3, =gkfn_vector_angle_lt_quaternion_bang
	sub r3, r3, r10
.Lgk256_535:
	ldr r12, =__gk_symoff_vector_angle_lt_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_536:
	ldr r3, =gkfn_quaternion_zero_bang
	sub r3, r3, r10
.Lgk256_537:
	ldr r12, =__gk_symoff_quaternion_zero_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_538:
	ldr r3, =gkfn_quaternion_identity_bang
	sub r3, r3, r10
.Lgk256_539:
	ldr r12, =__gk_symoff_quaternion_identity_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_540:
	ldr r3, =gkfn_quaternion_i_bang
	sub r3, r3, r10
.Lgk256_541:
	ldr r12, =__gk_symoff_quaternion_i_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_542:
	ldr r3, =gkfn_quaternion_j_bang
	sub r3, r3, r10
.Lgk256_543:
	ldr r12, =__gk_symoff_quaternion_j_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_544:
	ldr r3, =gkfn_quaternion_k_bang
	sub r3, r3, r10
.Lgk256_545:
	ldr r12, =__gk_symoff_quaternion_k_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_546:
	ldr r3, =gkfn_quaternion_copy_bang
	sub r3, r3, r10
.Lgk256_547:
	ldr r12, =__gk_symoff_quaternion_copy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_548:
	ldr r3, =gkfn_quaternion_set_bang
	sub r3, r3, r10
.Lgk256_549:
	ldr r12, =__gk_symoff_quaternion_set_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_550:
	ldr r3, =gkfn_quaternion_plus_bang
	sub r3, r3, r10
.Lgk256_551:
	ldr r12, =__gk_symoff_quaternion_plus_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_552:
	ldr r3, =gkfn_quaternion__bang
	sub r3, r3, r10
.Lgk256_553:
	ldr r12, =__gk_symoff_quaternion__bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_554:
	ldr r3, =gkfn_quaternion_negate_bang
	sub r3, r3, r10
.Lgk256_555:
	ldr r12, =__gk_symoff_quaternion_negate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_556:
	ldr r3, =gkfn_quaternion_conjugate_bang
	sub r3, r3, r10
.Lgk256_557:
	ldr r12, =__gk_symoff_quaternion_conjugate_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_558:
	ldr r3, =gkfn_quaternion_float_star_bang
	sub r3, r3, r10
.Lgk256_559:
	ldr r12, =__gk_symoff_quaternion_float_star_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_560:
	ldr r3, =gkfn_quaternion_float_sl_bang
	sub r3, r3, r10
.Lgk256_561:
	ldr r12, =__gk_symoff_quaternion_float_sl_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_562:
	ldr r3, =gkfn_quaternion_norm2
	sub r3, r3, r10
.Lgk256_563:
	ldr r12, =__gk_symoff_quaternion_norm2
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_564:
	ldr r3, =gkfn_quaternion_norm
	sub r3, r3, r10
.Lgk256_565:
	ldr r12, =__gk_symoff_quaternion_norm
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_566:
	ldr r3, =gkfn_quaternion_normalize_bang
	sub r3, r3, r10
.Lgk256_567:
	ldr r12, =__gk_symoff_quaternion_normalize_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_568:
	ldr r3, =gkfn_quaternion_inverse_bang
	sub r3, r3, r10
.Lgk256_569:
	ldr r12, =__gk_symoff_quaternion_inverse_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_570:
	ldr r3, =gkfn_quaternion_dot
	sub r3, r3, r10
.Lgk256_571:
	ldr r12, =__gk_symoff_quaternion_dot
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_572:
	ldr r3, =gkfn_quaternion_right_mult_matrix_bang
	sub r3, r3, r10
.Lgk256_573:
	ldr r12, =__gk_symoff_quaternion_right_mult_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_574:
	ldr r3, =gkfn_quaternion_left_mult_matrix_bang
	sub r3, r3, r10
.Lgk256_575:
	ldr r12, =__gk_symoff_quaternion_left_mult_matrix_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_576:
	ldr r3, =gkfn_quaternion__gtmatrix
	sub r3, r3, r10
.Lgk256_577:
	ldr r12, =__gk_symoff_quaternion__gtmatrix
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_578:
	ldr r3, =gkfn_matrix__gtquaternion
	sub r3, r3, r10
.Lgk256_579:
	ldr r12, =__gk_symoff_matrix__gtquaternion
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_580:
	ldr r3, =gkfn_matrix_with_scale__gtquaternion
	sub r3, r3, r10
.Lgk256_581:
	ldr r12, =__gk_symoff_matrix_with_scale__gtquaternion
	add r12, r12, r11
	str r3, [r10, r12]
	b .Lgkpool_7
	.ltorg
.Lgkpool_7:
.Lgk256_582:
	ldr r3, =gkfn_quaternion_vector_len
	sub r3, r3, r10
.Lgk256_583:
	ldr r12, =__gk_symoff_quaternion_vector_len
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_584:
	ldr r3, =gkfn_quaternion_log_bang
	sub r3, r3, r10
.Lgk256_585:
	ldr r12, =__gk_symoff_quaternion_log_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_586:
	ldr r3, =gkfn_quaternion_exp_bang
	sub r3, r3, r10
.Lgk256_587:
	ldr r12, =__gk_symoff_quaternion_exp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_588:
	ldr r3, =gkfn_quaternion_slerp_bang
	sub r3, r3, r10
.Lgk256_589:
	ldr r12, =__gk_symoff_quaternion_slerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_590:
	ldr r3, =gkfn_quaternion_pseudo_slerp_bang
	sub r3, r3, r10
.Lgk256_591:
	ldr r12, =__gk_symoff_quaternion_pseudo_slerp_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_592:
	ldr r3, =gkfn_quaternion_zxy_bang
	sub r3, r3, r10
.Lgk256_593:
	ldr r12, =__gk_symoff_quaternion_zxy_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_594:
	ldr r3, =gkfn_vector_x_quaternion_bang
	sub r3, r3, r10
.Lgk256_595:
	ldr r12, =__gk_symoff_vector_x_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_596:
	ldr r3, =gkfn_vector_y_quaternion_bang
	sub r3, r3, r10
.Lgk256_597:
	ldr r12, =__gk_symoff_vector_y_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_598:
	ldr r3, =gkfn_vector_z_quaternion_bang
	sub r3, r3, r10
.Lgk256_599:
	ldr r12, =__gk_symoff_vector_z_quaternion_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_600:
	ldr r3, =gkfn_quaternion_y_angle
	sub r3, r3, r10
.Lgk256_601:
	ldr r12, =__gk_symoff_quaternion_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_602:
	ldr r3, =gkfn_quaternion_vector_y_angle
	sub r3, r3, r10
.Lgk256_603:
	ldr r12, =__gk_symoff_quaternion_vector_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_604:
	ldr r3, =gkfn_quaternion_rotate_local_x_bang
	sub r3, r3, r10
.Lgk256_605:
	ldr r12, =__gk_symoff_quaternion_rotate_local_x_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_606:
	ldr r3, =gkfn_quaternion_rotate_local_y_bang
	sub r3, r3, r10
.Lgk256_607:
	ldr r12, =__gk_symoff_quaternion_rotate_local_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_608:
	ldr r3, =gkfn_quaternion_rotate_local_z_bang
	sub r3, r3, r10
.Lgk256_609:
	ldr r12, =__gk_symoff_quaternion_rotate_local_z_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_610:
	ldr r3, =gkfn_quaternion_rotate_y_bang
	sub r3, r3, r10
.Lgk256_611:
	ldr r12, =__gk_symoff_quaternion_rotate_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_612:
	ldr r3, =gkfn_quaternion_rotate_x_bang
	sub r3, r3, r10
.Lgk256_613:
	ldr r12, =__gk_symoff_quaternion_rotate_x_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_614:
	ldr r3, =gkfn_quaternion_rotate_z_bang
	sub r3, r3, r10
.Lgk256_615:
	ldr r12, =__gk_symoff_quaternion_rotate_z_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_616:
	ldr r3, =gkfn_quaternion_delta_y
	sub r3, r3, r10
.Lgk256_617:
	ldr r12, =__gk_symoff_quaternion_delta_y
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_618:
	ldr r3, =gkfn_quaternion_rotate_y_to_vector_bang
	sub r3, r3, r10
.Lgk256_619:
	ldr r12, =__gk_symoff_quaternion_rotate_y_to_vector_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_620:
	ldr r3, =gkfn_vector_rotate_y_bang
	sub r3, r3, r10
.Lgk256_621:
	ldr r12, =__gk_symoff_vector_rotate_y_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_622:
	ldr r3, =gkfn_vector_y_angle
	sub r3, r3, r10
.Lgk256_623:
	ldr r12, =__gk_symoff_vector_y_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_624:
	ldr r3, =gkfn_vector_x_angle
	sub r3, r3, r10
.Lgk256_625:
	ldr r12, =__gk_symoff_vector_x_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_626:
	ldr r3, =gkfn_quaterion_lt_rotate_y_vector
	sub r3, r3, r10
.Lgk256_627:
	ldr r12, =__gk_symoff_quaterion_lt_rotate_y_vector
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_628:
	ldr r12, =__gk_symoff__stardebug_segment_star
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_629:
	mov r2, r11
.Lgk256_630:
	cmp r3, r2
	beq .Lgk256_635
.Lgk256_631:
	ldr r3, =gkfn_quaternion_validate
	sub r3, r3, r10
.Lgk256_632:
	ldr r12, =__gk_symoff_quaternion_validate
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_633:
.Lgk256_634:
	b .Lgk256_638
.Lgk256_635:
	ldr r12, =__gk_symoff_nothing
	add r12, r12, r11
	ldr r3, [r10, r12]
.Lgk256_636:
	ldr r12, =__gk_symoff_quaternion_validate
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_637:
.Lgk256_638:
	ldr r3, =gkfn_quaternion_xz_angle
	sub r3, r3, r10
.Lgk256_639:
	ldr r12, =__gk_symoff_quaternion_xz_angle
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_640:
	ldr r3, =gkfn_radmod
	sub r3, r3, r10
.Lgk256_641:
	ldr r12, =__gk_symoff_radmod
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_642:
	ldr r3, =gkfn_deg_
	sub r3, r3, r10
.Lgk256_643:
	ldr r12, =__gk_symoff_deg_
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_644:
	ldr r3, =gkfn_deg_diff
	sub r3, r3, r10
.Lgk256_645:
	ldr r12, =__gk_symoff_deg_diff
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_646:
	ldr r3, =gkfn_deg_seek
	sub r3, r3, r10
.Lgk256_647:
	ldr r12, =__gk_symoff_deg_seek
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_648:
	ldr r3, =gkfn_deg_seek_smooth
	sub r3, r3, r10
.Lgk256_649:
	ldr r12, =__gk_symoff_deg_seek_smooth
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_650:
	ldr r3, =gkfn_deg_lerp_clamp
	sub r3, r3, r10
.Lgk256_651:
	ldr r12, =__gk_symoff_deg_lerp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_652:
	ldr r3, =0xc720
.Lgk256_653:
	ldr r12, =__gk_symoff_binary_table
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_654:
	ldr r3, =0xc7b0
.Lgk256_655:
	ldr r12, =__gk_symoff_sincos_table
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_656:
	ldr r3, =gkfn_sin
	sub r3, r3, r10
.Lgk256_657:
	ldr r12, =__gk_symoff_sin
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_658:
	ldr r3, =gkfn_sin_rad
	sub r3, r3, r10
.Lgk256_659:
	ldr r12, =__gk_symoff_sin_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_660:
	ldr r3, =0xc840
.Lgk256_661:
	ldr r12, =__gk_symoff__starsin_poly_vec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_662:
	ldr r3, =0xc850
.Lgk256_663:
	ldr r12, =__gk_symoff__starsin_poly_vec2_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_664:
	ldr r3, =gkfn_vector_sin_rad_bang
	sub r3, r3, r10
.Lgk256_665:
	ldr r12, =__gk_symoff_vector_sin_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_666:
	ldr r3, =gkfn_cos_rad
	sub r3, r3, r10
.Lgk256_667:
	ldr r12, =__gk_symoff_cos_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_668:
	ldr r3, =0xc860
.Lgk256_669:
	ldr r12, =__gk_symoff__starcos_poly_vec_star
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_670:
	ldr r3, =gkfn_vector_cos_rad_bang
	sub r3, r3, r10
.Lgk256_671:
	ldr r12, =__gk_symoff_vector_cos_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_672:
	ldr r3, =gkfn_vector_sincos_rad_bang
	sub r3, r3, r10
.Lgk256_673:
	ldr r12, =__gk_symoff_vector_sincos_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_674:
	ldr r3, =gkfn_sincos_rad_bang
	sub r3, r3, r10
.Lgk256_675:
	ldr r12, =__gk_symoff_sincos_rad_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_676:
	ldr r3, =gkfn_sincos_bang
	sub r3, r3, r10
.Lgk256_677:
	ldr r12, =__gk_symoff_sincos_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_678:
	ldr r3, =gkfn_vector_rad_lt_vector_deg_bang
	sub r3, r3, r10
.Lgk256_679:
	ldr r12, =__gk_symoff_vector_rad_lt_vector_deg_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_680:
	ldr r3, =gkfn_vector_rad_lt_vector_deg_sl2_bang
	sub r3, r3, r10
.Lgk256_681:
	ldr r12, =__gk_symoff_vector_rad_lt_vector_deg_sl2_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_682:
	ldr r3, =gkfn_vector_sincos_bang
	sub r3, r3, r10
.Lgk256_683:
	ldr r12, =__gk_symoff_vector_sincos_bang
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_684:
	ldr r3, =gkfn_tan_rad
	sub r3, r3, r10
.Lgk256_685:
	ldr r12, =__gk_symoff_tan_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_686:
	ldr r3, =gkfn_cos
	sub r3, r3, r10
.Lgk256_687:
	ldr r12, =__gk_symoff_cos
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_688:
	ldr r3, =gkfn_tan
	sub r3, r3, r10
.Lgk256_689:
	ldr r12, =__gk_symoff_tan
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_690:
	ldr r3, =gkfn_atan0
	sub r3, r3, r10
.Lgk256_691:
	ldr r12, =__gk_symoff_atan0
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_692:
	ldr r3, =gkfn_atan_series_rad
	sub r3, r3, r10
.Lgk256_693:
	ldr r12, =__gk_symoff_atan_series_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_694:
	ldr r3, =gkfn_atan_rad
	sub r3, r3, r10
.Lgk256_695:
	ldr r12, =__gk_symoff_atan_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_696:
	ldr r3, =gkfn_sign
	sub r3, r3, r10
.Lgk256_697:
	ldr r12, =__gk_symoff_sign
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_698:
	ldr r3, =gkfn_atan2_rad
	sub r3, r3, r10
.Lgk256_699:
	ldr r12, =__gk_symoff_atan2_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_700:
	ldr r3, =0xc890
.Lgk256_701:
	ldr r12, =__gk_symoff_exp_slead
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_702:
	ldr r3, =0xc910
.Lgk256_703:
	ldr r12, =__gk_symoff_exp_strail
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_704:
	ldr r3, =gkfn_exp
	sub r3, r3, r10
.Lgk256_705:
	ldr r12, =__gk_symoff_exp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_706:
	ldr r3, =gkfn_atan
	sub r3, r3, r10
.Lgk256_707:
	ldr r12, =__gk_symoff_atan
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_708:
	ldr r3, =gkfn_asin
	sub r3, r3, r10
.Lgk256_709:
	ldr r12, =__gk_symoff_asin
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_710:
	ldr r3, =gkfn_acos
	sub r3, r3, r10
.Lgk256_711:
	ldr r12, =__gk_symoff_acos
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_712:
	ldr r3, =gkfn_acos_rad
	sub r3, r3, r10
.Lgk256_713:
	ldr r12, =__gk_symoff_acos_rad
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_714:
	ldr r3, =gkfn_sinerp
	sub r3, r3, r10
.Lgk256_715:
	ldr r12, =__gk_symoff_sinerp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_716:
	ldr r3, =gkfn_sinerp_clamp
	sub r3, r3, r10
.Lgk256_717:
	ldr r12, =__gk_symoff_sinerp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_718:
	ldr r3, =gkfn_coserp
	sub r3, r3, r10
.Lgk256_719:
	ldr r12, =__gk_symoff_coserp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_720:
	ldr r3, =gkfn_coserp_clamp
	sub r3, r3, r10
.Lgk256_721:
	ldr r12, =__gk_symoff_coserp_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_722:
	ldr r3, =gkfn_coserp180
	sub r3, r3, r10
.Lgk256_723:
	ldr r12, =__gk_symoff_coserp180
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_724:
	ldr r3, =gkfn_coserp180_clamp
	sub r3, r3, r10
.Lgk256_725:
	ldr r12, =__gk_symoff_coserp180_clamp
	add r12, r12, r11
	str r3, [r10, r12]
.Lgk256_726:
	ldr r0, =gkfn_ease_in_out
	sub r0, r0, r10
.Lgk256_727:
	ldr r12, =__gk_symoff_ease_in_out
	add r12, r12, r11
	str r0, [r10, r12]
.Lgk256_728:
.Lgk256_729:
.Lgk256_730:
	pop {r4, pc}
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
	.word 0x3f800000
	.balign 16
	.global gk_static_155
gk_static_155:
	.word 0x0
	.balign 16
	.global gk_static_156
gk_static_156:
	.word 0x0
	.balign 16
	.global gk_static_157
gk_static_157:
	.word 0x40000000
	.balign 16
	.global gk_static_158
gk_static_158:
	.word 0x3f000000
	.balign 16
	.global gk_static_159
gk_static_159:
	.word 0x3f000000
	.balign 16
	.global gk_static_160
gk_static_160:
	.word 0x3f800000
	.balign 16
	.global gk_static_161
gk_static_161:
	.word 0x3f800000
	.balign 16
	.global gk_static_162
gk_static_162:
	.word 0x0
	.balign 16
	.global gk_static_163
gk_static_163:
	.word 0x0
	.balign 16
	.global gk_static_164
gk_static_164:
	.word 0x40000000
	.balign 16
	.global gk_static_165
gk_static_165:
	.word 0x3f800000
	.balign 16
	.global gk_static_166
gk_static_166:
	.word 0x3f800000
	.balign 16
	.global gk_static_167
gk_static_167:
	.word 0x3f800000
	.balign 16
	.global gk_static_168
gk_static_168:
	.word 0x3f800000
	.balign 16
	.global gk_static_169
gk_static_169:
	.word 0x3f800000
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
	.word 0x0
	.balign 16
	.global gk_static_182
gk_static_182:
	.word 0x0
	.balign 16
	.global gk_static_183
gk_static_183:
	.word 0x0
	.balign 16
	.global gk_static_184
gk_static_184:
	.word 0x0
	.balign 16
	.global gk_static_185
gk_static_185:
	.word 0x3f800000
	.balign 16
	.global gk_static_186
gk_static_186:
	.word 0x3f800000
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
	.word 0x3f000000
	.balign 16
	.global gk_static_190
gk_static_190:
	.word 0x3f000000
	.balign 16
	.global gk_static_191
gk_static_191:
	.word 0x0
	.balign 16
	.global gk_static_192
gk_static_192:
	.word 0x3f800000
	.balign 16
	.global gk_static_193
gk_static_193:
	.word 0x3f800000
	.balign 16
	.global gk_static_194
gk_static_194:
	.word 0x0
	.balign 16
	.global gk_static_195
gk_static_195:
	.word 0x3f800000
	.balign 16
	.global gk_static_196
gk_static_196:
	.word 0x3f000000
	.balign 16
	.global gk_static_197
gk_static_197:
	.word 0x0
	.balign 16
	.global gk_static_198
gk_static_198:
	.word 0x3f000000
	.balign 16
	.global gk_static_199
gk_static_199:
	.word 0x0
	.balign 16
	.global gk_static_200
gk_static_200:
	.word 0x3f800000
	.balign 16
	.global gk_static_201
gk_static_201:
	.word 0x0
	.balign 16
	.global gk_static_202
gk_static_202:
	.word 0x0
	.balign 16
	.global gk_static_203
gk_static_203:
	.word 0x3f800000
	.balign 16
	.global gk_static_204
gk_static_204:
	.word 0x0
	.balign 16
	.global gk_static_205
gk_static_205:
	.word 0x0
	.balign 16
	.global gk_static_206
gk_static_206:
	.word 0x3f800000
	.balign 16
	.global gk_static_207
gk_static_207:
	.word 0x0
	.balign 16
	.global gk_static_208
gk_static_208:
	.word 0x0
	.balign 16
	.global gk_static_209
gk_static_209:
	.word 0x3f800000
	.balign 16
	.global gk_static_210
gk_static_210:
	.word 0x0
	.balign 16
	.global gk_static_211
gk_static_211:
	.word 0x0
	.balign 16
	.global gk_static_212
gk_static_212:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_213
gk_static_213:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_214
gk_static_214:
	.word 0x3fc90fda
	.balign 16
	.global gk_static_215
gk_static_215:
	.word 0x0
	.balign 16
	.global gk_static_216
gk_static_216:
	.word 0x0
	.balign 16
	.global gk_static_217
gk_static_217:
	.word 0x0
	.balign 16
	.global gk_static_218
gk_static_218:
	.word 0x0
	.balign 16
	.global gk_static_219
gk_static_219:
	.word 0x0
	.balign 16
	.global gk_static_220
gk_static_220:
	.word 0x3f800000
	.balign 16
	.global gk_static_221
gk_static_221:
	.word 0x0
	.balign 16
	.global gk_static_222
gk_static_222:
	.word 0x3f800000
	.balign 16
	.global gk_static_223
gk_static_223:
	.word 0x0
	.balign 16
	.global gk_static_224
gk_static_224:
	.word 0x0
	.balign 16
	.global gk_static_225
gk_static_225:
	.word 0xbf800000
	.balign 16
	.global gk_static_226
gk_static_226:
	.word 0x3f800000
	.balign 16
	.global gk_static_227
gk_static_227:
	.word 0x38d1b717
	.balign 16
	.global gk_static_228
gk_static_228:
	.word 0x3f800000
	.balign 16
	.global gk_static_229
gk_static_229:
	.word 0x3f800000
	.balign 16
	.global gk_static_230
gk_static_230:
	.word 0x0
	.balign 16
	.global gk_static_231
gk_static_231:
	.word 0x0
	.balign 16
	.global gk_static_232
gk_static_232:
	.word 0x3f800000
	.balign 16
	.global gk_static_233
gk_static_233:
	.word 0x0
	.balign 16
	.global gk_static_234
gk_static_234:
	.word 0x3f800000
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
	.word 0x0
	.balign 16
	.global gk_static_238
gk_static_238:
	.word 0xbf800000
	.balign 16
	.global gk_static_239
gk_static_239:
	.word 0x3f800000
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
	.word 0x3f8147ae
	.balign 16
	.global gk_static_244
gk_static_244:
	.word 0x3f7d70a4
	.balign 16
	.global gk_static_245
gk_static_245:
	.word 0x0
	.balign 16
	.global gk_static_246
gk_static_246:
	.word 0x0
	.balign 16
	.global gk_static_247
gk_static_247:
	.word 0x3f800000
	.balign 16
	.global gk_static_248
gk_static_248:
	.word 0x3f800000
	.balign 16
	.global gk_static_249
gk_static_249:
	.word 0x0
	.balign 16
	.global gk_static_250
gk_static_250:
	.word 0x40c90fda
	.balign 16
	.global gk_static_251
gk_static_251:
	.word 0x40c90fda
	.balign 16
	.global gk_static_252
gk_static_252:
	.word 0x40c90fda
	.balign 16
	.global gk_static_253
gk_static_253:
	.word 0x40c90fda
	.balign 16
	.global gk_static_254
gk_static_254:
	.word 0x0
	.balign 16
	.global gk_static_255
gk_static_255:
	.word 0x0
	.balign 16
	.global gk_static_256
gk_static_256:
	.word 0x0
	.balign 16
	.global gk_static_257
gk_static_257:
	.word 0x0
	.balign 16
	.global gk_static_258
gk_static_258:
	.word 0x3f800000
	.balign 16
	.global gk_static_259
gk_static_259:
	.word 0x38c90fda
	.balign 16
	.global gk_static_260
gk_static_260:
	.word 0x3f7fffde
	.balign 16
	.global gk_static_261
gk_static_261:
	.word 0xbe2aa8f5
	.balign 16
	.global gk_static_262
gk_static_262:
	.word 0x3c086bf6
	.balign 16
	.global gk_static_263
gk_static_263:
	.word 0xb94d2072
	.balign 16
	.global gk_static_264
gk_static_264:
	.word 0x361aa27f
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
	.word 0x46800000
	.balign 16
	.global gk_static_268
gk_static_268:
	.word 0x0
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
	.word 0x3f800000
	.balign 16
	.global gk_static_272
gk_static_272:
	.word 0x0
	.balign 16
	.global gk_static_273
gk_static_273:
	.word 0x0
	.balign 16
	.global gk_static_274
gk_static_274:
	.word 0x3f800000
	.balign 16
	.global gk_static_275
gk_static_275:
	.word 0x0
	.balign 16
	.global gk_static_276
gk_static_276:
	.word 0xbf800000
	.balign 16
	.global gk_static_277
gk_static_277:
	.word 0x0
	.balign 16
	.global gk_static_278
gk_static_278:
	.word 0x0
	.balign 16
	.global gk_static_279
gk_static_279:
	.word 0x3fc90fda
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
	.word 0xbf800000
	.balign 16
	.global gk_static_290
gk_static_290:
	.word 0x3f800000
	.balign 16
	.global gk_static_291
gk_static_291:
	.word 0x0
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
	.word 0x0
	.balign 16
	.global gk_static_295
gk_static_295:
	.word 0x0
	.balign 16
	.global gk_static_296
gk_static_296:
	.word 0xbf800000
	.balign 16
	.global gk_static_297
gk_static_297:
	.word 0x3f800000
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
	.word 0xbf800000
	.balign 16
	.global gk_static_301
gk_static_301:
	.word 0x3f800000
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
	.word 0x0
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
	.word 0xc7000000
	.balign 16
	.global gk_static_311
gk_static_311:
	.word 0x0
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
	.word 0x0
	.balign 16
	.global gk_static_317
gk_static_317:
	.word 0x47000000
	.balign 16
	.global gk_static_318
gk_static_318:
	.word 0x0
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
	.word 0x0
	.balign 16
	.global gk_static_322
gk_static_322:
	.word 0x3f800000
	.balign 16
	.global gk_static_323
gk_static_323:
	.word 0x467ffffc
	.balign 16
	.global gk_static_324
gk_static_324:
	.word 0x3f800000
	.balign 16
	.global gk_static_325
gk_static_325:
	.word 0x0
	.balign 16
	.global gk_static_326
gk_static_326:
	.word 0x0
	.balign 16
	.global gk_static_327
gk_static_327:
	.word 0x46800000
	.balign 16
	.global gk_static_328
gk_static_328:
	.word 0x0
	.balign 16
	.global gk_static_329
gk_static_329:
	.word 0x2d2febff
	.balign 16
	.global gk_static_330
gk_static_330:
	.word 0x0
	.balign 16
	.global gk_static_331
gk_static_331:
	.word 0x3f800000
	.balign 16
	.global gk_static_332
gk_static_332:
	.word 0x0
	.balign 16
	.global gk_static_333
gk_static_333:
	.word 0x0
	.balign 16
	.global gk_static_334
gk_static_334:
	.word 0x3f800000
	.balign 16
	.global gk_static_335
gk_static_335:
	.word 0x0
	.balign 16
	.global gk_static_336
gk_static_336:
	.word 0x0
	.balign 16
	.global gk_static_337
gk_static_337:
	.word 0x46800000
	.balign 16
	.global gk_static_338
gk_static_338:
	.word 0x0
	.balign 16
	.global gk_static_339
gk_static_339:
	.word 0x3f800000
	.balign 16
	.global gk_static_340
gk_static_340:
	.word 0x3f800000
	.balign 16
	.global gk_static_341
gk_static_341:
	.word 0x46800000
	.balign 16
	.global gk_static_342
gk_static_342:
	.word 0x0
	.balign 16
	.global gk_static_343
gk_static_343:
	.word 0x3f800000
	.balign 16
	.global gk_static_344
gk_static_344:
	.word 0x3f000000
	.balign 16
	.global gk_static_345
gk_static_345:
	.word 0x3f800000
	.balign 16
	.global gk_static_346
gk_static_346:
	.word 0x47000000
	.balign 16
	.global gk_static_347
gk_static_347:
	.word 0x0
	.balign 16
	.global gk_static_348
gk_static_348:
	.word 0x3f800000
	.balign 16
	.global gk_static_349
gk_static_349:
	.word 0x3f800000
	.balign 16
	.global gk_static_350
gk_static_350:
	.word 0x0
	.balign 16
	.global gk_static_351
gk_static_351:
	.word 0x3f000000
	.balign 16
	.global gk_static_352
gk_static_352:
	.word 0x3f000000
	.balign 16
	.global gk_static_353
gk_static_353:
	.word 0x46800000
	.balign 16
	.global gk_static_354
gk_static_354:
	.word 0x46800000
	.balign 16
	.global gk_static_355
gk_static_355:
	.word 0x0
	.balign 16
	.global gk_static_356
gk_static_356:
	.word 0x3f000000
	.balign 16
	.global gk_static_357
gk_static_357:
	.word 0x3f000000
	.balign 16
	.global gk_static_358
gk_static_358:
	.word 0x46800000
	.balign 16
	.global gk_static_359
gk_static_359:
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
	.word 0x1e
	.word 0x65763c23
	.word 0x726f7463
	.word 0x7e207734
	.word 0x447e2044
	.word 0x20447e20
	.word 0x4020447e
	.word 0x7e782320
	.word 0x3e58
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0xe
	.word 0x78387e5b
	.word 0x6576205d
	.word 0x726f7463
	.word 0x257e
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x17
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x467e5b20
	.word 0x257e5d
	.word 0x0
	.word 0x1c
	.word 0x65763c23
	.word 0x726f7463
	.word 0x20467e20
	.word 0x7e20467e
	.word 0x467e2046
	.word 0x23204020
	.word 0x3e587e78
	.word 0x0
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
	.word 0xe
	.word 0x78387e5b
	.word 0x616d205d
	.word 0x78697274
	.word 0x257e
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x17
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x467e5b20
	.word 0x257e5d
	.word 0x0
	.word 0x17
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x467e5b20
	.word 0x257e5d
	.word 0x0
	.word 0x17
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x467e5b20
	.word 0x257e5d
	.word 0x0
	.word 0x17
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x467e5b20
	.word 0x257e5d
	.word 0x0
	.word 0xf
	.word 0x78387e5b
	.word 0x616d205d
	.word 0x78697274
	.word 0x257e33
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x12
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x257e
	.word 0x0
	.word 0x0
	.word 0x12
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x257e
	.word 0x0
	.word 0x0
	.word 0x12
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x257e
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
	.word 0x12
	.word 0x78387e5b
	.word 0x7571205d
	.word 0x72657461
	.word 0x6e6f696e
	.word 0x257e
	.word 0x0
	.word 0x0
	.word 0x17
	.word 0x7e5b547e
	.word 0x5b205d46
	.word 0x205d467e
	.word 0x5d467e5b
	.word 0x467e5b20
	.word 0x257e5d
	.word 0x0
	.word 0x10
	.word 0x7861547e
	.word 0x203a7369
	.word 0x7e20467e
	.word 0x467e2046
	.word 0x0
	.word 0x0
	.word 0x0
	.word 0x15
	.word 0x547e547e
	.word 0x6c676e61
	.word 0x28203a65
	.word 0x20676564
	.word 0x7e29527e
	.word 0x25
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
	.word 0x32
	.word 0x4e524157
	.word 0x3a474e49
	.word 0x64616220
	.word 0x61757120
	.word 0x6e726574
	.word 0x206e6f69
	.word 0x67616d28
	.word 0x7574696e
	.word 0x7e206564
	.word 0x70202946
	.word 0x65636f72
	.word 0x69207373
	.word 0x2073
	.word 0x0
	.word 0x0
	.word 0x4
	.word 0x257e417e
	.word 0x0
	.word 0x0
	.word 0x4
	.word 0x257e6623
	.word 0x0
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
	.word gkfn_rand_uint31_gen
	.word gkfn__x28method_x20new_x20bit_array_x29
	.word gkfn__x28method_x20length_x20bit_array_x29
	.word gkfn__x28method_x20asize_of_x20bit_array_x29
	.word gkfn__x28method_x20get_bit_x20bit_array_x29
	.word gkfn__x28method_x20clear_bit_x20bit_array_x29
	.word gkfn__x28method_x20set_bit_x20bit_array_x29
	.word gkfn__x28method_x20clear_all_bang_x20bit_array_x29
	.word gkfn__x28method_x20print_x20vector4w_x29
	.word gkfn__x28method_x20inspect_x20vector_x29
	.word gkfn__x28method_x20print_x20vector_x29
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
	.word gkfn_vector_eq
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
	.word gkfn_vector_degi
	.word gkfn_vector_degf
	.word gkfn_vector_degmod
	.word gkfn_vector_deg_diff
	.word gkfn_vector_deg_lerp_clamp_bang
	.word gkfn_vector3s_copy_bang
	.word gkfn_vector3s_plus_bang
	.word gkfn_vector3s_starfloat_bang
	.word gkfn_vector3s__bang
	.word gkfn_spheres_overlap_q
	.word gkfn_sphere_lt_vector_bang
	.word gkfn_sphere_lt_vector_plusr_bang
	.word gkfn_rand_vu_sphere_point_bang
	.word gkfn__x28method_x20inspect_x20matrix_x29
	.word gkfn__x28method_x20inspect_x20matrix3_x29
	.word gkfn_matrix_identity_bang
	.word gkfn_matrix_plus_bang
	.word gkfn_matrix__bang
	.word gkfn_matrixp_star_bang
	.word gkfn_vector_rotate_star_bang
	.word gkfn_vector3s_matrix_star_bang
	.word gkfn_vector3s_rotate_star_bang
	.word gkfn_matrix_transpose_bang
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
	.word gkfn_matrix_axis_sin_cos_bang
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
	.word gkfn__x28method_x20transform_vectors_bang_x20matrix_x29
	.word gkfn__x28method_x20inspect_x20quaternion_x29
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
	.word gkfn_quaternion_validate
	.word gkfn_quaternion_xz_angle
	.word gkfn_radmod
	.word gkfn_deg_
	.word gkfn_deg_diff
	.word gkfn_deg_seek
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
	.word gkfn_vector_rad_lt_vector_deg_bang
	.word gkfn_vector_rad_lt_vector_deg_sl2_bang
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
