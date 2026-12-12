.syntax unified
.arch armv6k
.fpu vfp
.arm
.global beach_eye_lens
.section .text
/* Explicit temporary view for native Beach game frames only.
   Leaves original camera and collision untouched. Top-screen draw accepts
   four-float vectors ordered W,Z,Y,X. Keep all native entry arguments. */
beach_eye_lens:
    push {r0-r7,ip,lr}
    ldr ip,=0x93a400
    cmp r0,ip
    bne fallback
    ldr r4,=0x6cac44
    ldr r4,[r4]
    ldr ip,=0x0816c000
    cmp r4,ip
    bne fallback
    add r5,r4,#0x2100
    ldr r5,[r5,#16]
    cmp r5,#0x10000
    blo fallback
    cmp r5,#0x3f00000
    bhs fallback
    add r5,r5,r4
    ldr r6,[r5,#472]
    ldr ip,=0x65404
    cmp r6,ip
    bne fallback
    ldr r6,[r4,r6]
    ldr ip,=0x2dc0
    cmp r6,ip
    bne fallback
    ldr r5,[r5,#108]
    cmp r5,#0x10000
    blo fallback
    cmp r5,#0x3f00000
    bhs fallback
    add r5,r5,r4
    vpush {d0-d3}
    vldr s7,meters
    vldr s0,[r5,#12]
    vldr s1,[r5,#16]
    vldr s2,[r5,#20]
    vmul.f32 s0,s0,s7
    vmul.f32 s1,s1,s7
    vmul.f32 s2,s2,s7
    ldr r6,[sp,#72]
    vstr s0,[r6,#12]
    vldr s3,at_height
    vadd.f32 s3,s1,s3
    vstr s3,[r6,#8]
    vstr s2,[r6,#4]
    vldr s3,eye_x
    vadd.f32 s3,s0,s3
    vstr s3,[r3,#12]
    vldr s3,eye_height
    vadd.f32 s3,s1,s3
    vstr s3,[r3,#8]
    vldr s3,eye_z
    vadd.f32 s3,s2,s3
    vstr s3,[r3,#4]
    vpop {d0-d3}
fallback:
    pop {r0-r7,ip,lr}
    b old_village_lens
.ltorg
meters: .float 0.000244140625
at_height: .float 1.4
eye_x: .float 3.38
eye_height: .float 4.0
eye_z: .float 8.75
