.syntax unified
.arch armv6k
.arm
.section .text
.global play_pack_path
/* r0 remains the checked terrain context; supply only the loader's path.
   Gameplay Beach is intentionally not the earlier flyby's asset path. */
play_pack_path:
    ldr r1,=0xae2ed0
    ldr r1,[r1]
    cmp r1,#2
    adreq r1,beach
    ldrne r1,=0x597cb8
    bx lr
.ltorg
beach: .asciz "sdmc:/jak3ds/sentinel-beach-live.j3dl"
.balign 4
