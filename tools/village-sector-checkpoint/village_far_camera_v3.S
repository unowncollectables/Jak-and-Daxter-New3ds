/* Native gameplay camera only: repair the far-eye rejection for the original
 * Village context by keeping the same view direction at a useful distance.
 * No override for Training, invalid vectors or genuinely broken distances. */
.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .text
.global village_far_camera
village_far_camera:
    bvs reject
    push {ip}
    ldr ip,=0x93a400
    cmp r8,ip
    pop {ip}
    bne reject
    vldr s12,max_candidate_distance_squared
    vcmpe.f32 s14,s12
    vmrs APSR_nzcv,fpscr
    bhi reject
    /* The overwritten stock s13 is delta-Z squared, not delta-Y. */
    vsub.f32 s13,s20,s1
    vsqrt.f32 s14,s14
    vldr s12,fallback_distance
    vdiv.f32 s14,s12,s14
    vmul.f32 s23,s23,s14
    vmul.f32 s13,s13,s14
    vmul.f32 s24,s24,s14
    /* In this exact stock frame, s18/s1/s17 are *math-camera* eye
       slots. s19/s20/s21 already track Jak's actual native root (+1.25m
       on Y). Preserve the real root and shorten the eye-to-root arm. */
    vsub.f32 s18,s19,s23
    vsub.f32 s1,s20,s13
    vsub.f32 s17,s21,s24
    vmul.f32 s15,s23,s23
    vmul.f32 s13,s24,s24
    ldr pc,=0x4b2af0
reject:
    ldr pc,=0x4b2734
.balign 4
max_candidate_distance_squared: .float 1048576.0
fallback_distance: .float 18.0
.ltorg
