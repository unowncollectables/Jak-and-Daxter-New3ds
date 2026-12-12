.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .keira_clock,"ax"
.global new_story_mode
new_story_mode:
    ldr ip,=0x6e9840
    ldr r0,[ip,#0x280]
    cmp r0,#0
    bxne lr
    ldr r2,[ip,#0x318]
    cmp r2,#1
    bxne lr
    ldr r2,[ip,#0x31c]
    ldr r3,=0x101d6
    cmp r2,r3
    moveq r0,#7
    ldreq ip,=0xae2974
    streq r9,[ip]
    bx lr
.global new_camera_open
new_camera_open:
    cmp r7,#7
    ldreq r1,=keira_camera_path
    b native_camera_open
.global no_unrelated_qa_fixture
no_unrelated_qa_fixture:
    cmp r7,#7
    moveq r0,#0
    bxeq lr
    b native_open
.global new_stage_dispatch
new_stage_dispatch:
    sub r3,r7,#6
    cmp r3,#1
    bhi unrecognized_scene
    b known_village_cinematic
.global retain_exact_authored_camera
retain_exact_authored_camera:
    cmp r7,#7
    ldreq r3,=0xae296c
    ldreq r3,[r3]
    cmpeq r3,#1
    bne 9f
    mov r4,r0
    b known_authored_camera_record
9:  ldr r3,[r9,#4084]
    bx lr
.ltorg
.section .keira_pose,"ax"
.global new_workshop_clock
new_workshop_clock:
    cmp r7,#7
    bne original_clock
    push {r1-r3,ip}
    ldr r3,=0xae296c
    mov r1,#0
    str r1,[r3]
    str r1,[r3,#4]
    ldr r1,=0x6cac44
    ldr r1,[r1]
    ldr r2,=0x0816c000
    cmp r1,r2
    bne .Lzero
    ldr r2,=0x2a3956c
    ldr r2,[r1,r2]
    cmp r2,#0x10000
    blo .Lzero
    cmp r2,#0x3f00000
    bhs .Lzero
    add r2,r1,r2
    ldr r0,[r2,#-4]
    ldr ip,=0x10a710
    cmp r0,ip
    bne .Lzero
    ldr r0,[r2,#48]
    ldr ip,=0x28f2094
    cmp r0,ip
    bne .Lzero
    ldr r2,[r2,#0x78]
    cmp r2,#0x10000
    blo .Lzero
    cmp r2,#0x3f00000
    bhs .Lzero
    add r2,r1,r2
    ldr r0,[r2,#56]
    cmp r0,#0x10000
    blo .Lzero
    ldr ip,=0x03ffe000
    cmp r0,ip
    bhs .Lzero
    add r0,r1,r0
    ldr ip,[r0,#24]
    cmp ip,#0x3f800000
    bne .Lzero
    // Exact renderer mode (live spool/hash) and matching actor art track.
    ldr ip,[r0,#4]
    cmp ip,#0x10000
    blo .Lzero
    ldr r1,=0x03ffe000
    cmp ip,r1
    bhs .Lzero
    ldr r1,=0x0816c000
    add ip,r1,ip
    ldr r1,[ip]
    cmp r1,#48
    bne .Lzero
    ldr r1,[ip,#4]
    ldr ip,=0x69737361
    cmp r1,ip
    bne .Lzero
    vldr s0,[r0,#20]
    vldr s1,[r2,#60]
    vadd.f32 s0,s0,s1
    vcmp.f32 s0,#0
    vmrs APSR_nzcv,fpscr
    blo .Lzero
    vldr s1,.Lframes
    vcmpe.f32 s0,s1
    vmrs APSR_nzcv,fpscr
    bhs .Lzero
    vcvt.u32.f32 s0,s0
    vmov r0,s0
    str r0,[r3,#4]
    mov r1,#1
    str r1,[r3]
    // Convert integer artist frame to the first stock 1024-Hz tick
    // at or after that frame: ceil(artist * 1024 / 30).
    lsl r0,r0,#10
    add r0,r0,#29
    ldr r2,=0x88888889
    umull r1,r2,r0,r2
    lsr r0,r2,#4
    pop {r1-r3,ip}
    bx lr
.Lzero:
    mov r0,#0
    pop {r1-r3,ip}
    bx lr
.align 2
.Lframes: .float 1293.0
.ltorg
.section .keira_clock,"ax"
keira_camera_path: .asciz "sdmc:/jak3ds/asibeswi-camera.j3ca"
