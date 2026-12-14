.syntax unified
.arch armv6k
.fpu vfp
.arm
.section .hud_old_init,"ax"
.global hud_init_entry
hud_init_entry:
    b hud_init
.section .hud_old_status,"ax"
.global hud_status_entry
hud_status_entry:
    /* The retired strip no longer owns player-facing status. */
    bx lr
.section .hud_old_load,"ax"
.global hud_load_entry
hud_load_entry:
    b hud_load
.section .hud_old_select,"ax"
.global hud_select_entry
hud_select_entry:
    b hud_select

.section .hud_init_impl,"ax"
.global hud_init
hud_init:
    ldr r0,=0x6ca318
    mov r1,#0
    strb r1,[r0]
    b hud_force
.ltorg
.section .hud_misc,"ax"
.global hud_load
hud_load:
    /* Keep the game's actual original state changes, not the diagnostic rows. */
    ldr r0,=0x6ca318
    mov r1,#2
    strb r1,[r0]
    ldr r0,=0x5a7808
    vstr s0,[r0]
    b hud_force
.global hud_select
hud_select:
    ldr r0,=0x6ca318
    mov r1,#1
    strb r1,[r0]
hud_force:
    ldr r0,=0x5a7808
    mov r1,#1
    strb r1,[r0,#4]
    bx lr
.ltorg
