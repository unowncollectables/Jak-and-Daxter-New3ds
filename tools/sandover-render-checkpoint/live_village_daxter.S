/* Exact preview experiment: select original Village geometry only for the
   native player after Training. Use the existing gameplay camera renderer,
   not cinematic camera tracks or a pasted screenshot. */
.syntax unified
.arch armv6k
.arm
.section .text
.set VIL_CONTEXT,0x93a400
.set LIVE_WARP_SEEN,0x93a1b0
.global village_frame_gate
village_frame_gate:
    /* The stock Training overlay condition can stay true briefly after
       the warp. Test the actual native level first on either branch. */
    push {r0-r5,r12,lr}
    ldrne r4,=0x4b4788
    ldreq r4,=0x4b4770
    bl current_level
    ldr r1,=0x65e34
    cmp r0,r1
    bne renderer_skip
    ldr r1,=LIVE_WARP_SEEN
    ldr r1,[r1]
    cmp r1,#1
    bne renderer_skip
    ldr r5,=VIL_CONTEXT
    ldrb r2,[r5,#1729]
    cmp r2,#0
    bne loaded
    mov r2,#1
    strb r2,[r5,#1729]    /* no repeated file reads on absent asset */
    strb r2,[r5,#460]     /* dedicated context: skip Training-only setup */
    mov r0,r5
    ldr r1,=0x597cb8     /* existing checked original Village scenery path */
    ldr ip,=0x4c3bf4
    blx ip
    cmp r0,#0
    beq renderer_skip
    mov r2,#1
    strb r2,[r5,#465]
    adr r0,route_msg
    ldr ip,=0x48de18
    blx ip
loaded:
    ldr r2,[r5]
    cmp r2,#0
    beq renderer_skip
    /* Borrow the already initialized original Jak geometry and animation
       resources from the Training renderer. Do not reload or free it here.
       The two gameplay views are mutually exclusive. No Training terrain,
       props, or simulation data go into the Village context. */
    add r0,r5,#476
    ldr r2,[r0]
    cmp r2,#0
    bne ready_draw
    add r1,sp,#0x640
    add r1,r1,#4       /* caller sp + 0x448 (Training context) + 476 */
    ldr r2,[r1]
    cmp r2,#0
    beq ready_draw
    ldrb r2,[r1,#33]   /* the existing animated-mesh path requires its rig */
    cmp r2,#0
    ldrne r3,[r1,#36]
    cmpne r3,#0
    beq check_static
    b borrow
check_static:
    cmp r2,#0
    bne ready_draw
borrow:
    mov r2,#10
copy_jak_resource:
    ldr r3,[r1],#4
    str r3,[r0],#4
    subs r2,r2,#1
    bne copy_jak_resource
    mov r2,#0
    strb r2,[r5,#508]  /* native visible-player witness may fire in Village */
ready_draw:
    /* Borrow only the existing, native Daxter rig and bundle; the stock
       scene helper still checks the real Daxter target and shoulder bone. */
    add r0,r5,#0x600
    add r0,r0,#0x9c
    ldr r3,[r0]
    cmp r3,#0
    bne ready_both
    add r1,sp,#0xb00
    add r1,r1,#4
    ldr r3,[r1]
    cmp r3,#0
    beq ready_both
    mov r2,#9
copy_daxter_resource:
    ldr r3,[r1],#4
    str r3,[r0],#4
    subs r2,r2,#1
    bne copy_daxter_resource
ready_both:
    pop {r0-r5,r12,lr}
    ldr r0,=VIL_CONTEXT
    mov r1,r6
    ldr ip,=0x4b26c0
    blx ip
    ldr pc,=0x4b4780
renderer_skip:
    ldr r1,=0x4b4770
    cmp r1,r4
    pop {r0-r5,r12,lr}
    ldreq pc,=0x4b4770
    ldr pc,=0x4b4788

/* Return the actual GOAL target level; no writes to guest gameplay. */
current_level:
    ldr r1,=0x6cac44
    ldr r1,[r1]
    cmp r1,#0
    beq bad
    ldr r2,=0x2110
    ldr r2,[r1,r2]
    cmp r2,#0x1000
    blo bad
    ldr r3,=0x3fffe00
    cmp r2,r3
    bhi bad
    tst r2,#3
    bne bad
    add r1,r1,r2
    ldr r0,[r1,#472]
    bx lr
bad:
    mov r0,#0
    bx lr

.global village_level_gate
village_level_gate:
    /* This alternative context is reachable only through village_frame_gate.
       All existing simulation, stock Training, and cutscene paths stay intact. */
    push {ip}
    ldr ip,=VIL_CONTEXT
    cmp r8,ip
    pop {ip}
    ldreq pc,=0x4b28e8
    cmp r1,#3
    ldr pc,=0x4b28a8
/* This hook replaces our private Training portal shim's guarded BLX
   of the original warp-out state event, preserving its stock arguments,
   its address in ip, and the real original return location in lr.
   A mere Training title/attract camera will never arm Village visuals. */
.global village_warp_witness
village_warp_witness:
    push {r0,r1}
    ldr r0,=LIVE_WARP_SEEN
    mov r1,#1
    str r1,[r0]
    pop {r0,r1}
    bx ip

route_msg:
    .asciz "VI1 LIVE loaded original geometry for native post-Training view."
.balign 4
.ltorg
