/* A narrow GOAL ABI adapter. All other calls tail-call original validation
   with the original registers intact. */
.syntax unified
.arch armv6k
.arm
.text
.global gk_authored_bridge_valid
.type gk_authored_bridge_valid,%function
gk_authored_bridge_valid:
    push {r2,r3}
    ldr ip,=gk_bridge_valid_object
    ldr r2,[ip]
    cmp r0,r2
    bne 1f
    ldr ip,=gk_bridge_valid_type
    ldr r3,[ip]
    cmp r1,r3
    beq 2f
1:
    ldr ip,=gk_bridge_valid_initializer
    ldr r2,[ip]
    cmp r0,r2
    bne 3f
    ldr ip,=gk_bridge_valid_function
    ldr r3,[ip]
    cmp r1,r3
    bne 3f
2:
    pop {r2,r3}
    add r0,r11,#8
    bx lr
3:
    pop {r2,r3}
    ldr ip,=gk_bridge_valid_original
    ldr ip,[ip]
    add ip,r10,ip
    bx ip
.size gk_authored_bridge_valid,.-gk_authored_bridge_valid
.ltorg

/* Bind the original authored group without starting a second GOAL call.
   Keep the stock process register r9 and all argument registers intact. */
.global gk_bridge_initialize_skeleton
.type gk_bridge_initialize_skeleton,%function
gk_bridge_initialize_skeleton:
    push {r2,r3}
    add ip,r10,r0
    ldr r2,[ip,#-4]
    ldr ip,=gk_bridge_valid_object
    ldr r3,[ip]
    cmp r2,r3
    bne 4f
    cmp r1,#0x10000
    blo 4f
    ldr ip,=0x3ffffec
    cmp r1,ip
    bhi 4f
    tst r1,#3
    bne 4f
    add r2,r10,r1
    ldr r3,[r2]
    cmp r3,#13
    bne 4f
    ldr r3,[r2,#4]
    ldr ip,=0x65706f72
    cmp r3,ip
    bne 4f
    ldr r3,[r2,#8]
    ldr ip,=0x64697262
    cmp r3,ip
    bne 4f
    ldr r3,[r2,#12]
    ldr ip,=0x332d6567
    cmp r3,ip
    bne 4f
    ldrh r3,[r2,#16]
    cmp r3,#0x32
    bne 4f
    ldr ip,=gk_bridge_skeleton_group
    ldr r1,[ip]
    ldr ip,=gk_bridge_skeleton_init
    b 5f
4:
    ldr ip,=gk_bridge_skeleton_original
5:
    pop {r2,r3}
    ldr ip,[ip]
    add ip,r10,ip
    bx ip
.size gk_bridge_initialize_skeleton,.-gk_bridge_initialize_skeleton
.ltorg
.section .note.GNU-stack,"",%progbits
