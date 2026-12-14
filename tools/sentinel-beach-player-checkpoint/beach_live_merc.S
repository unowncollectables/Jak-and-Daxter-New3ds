.syntax unified
.arch armv6k
.arm
.global init_beach_actors
.section .text
/* Preserve the training entry and original render contexts. Cold Beach has
   a loaded terrain context but an empty live actor context. Invoke the
   existing MERC binder once on the standalone Beach renderer only. */
init_beach_actors:
    beq old_stage_init
    ldr ip,=0x93a400
    cmp r8,ip
    bne old_stage_draw
    ldr ip,=0x6cac44
    ldr r2,[ip]
    ldr ip,=0x0816c000
    cmp r2,ip
    bne old_stage_draw
    ldr r2,[r2,r5]
    ldr ip,=0x2dc0
    cmp r2,ip
    bne old_stage_draw
    ldr ip,=0xae2ea0
    ldrb r2,[ip]
    cmp r2,#0
    bne old_stage_draw
    mov r2,#1
    strb r2,[ip]
    b native_merc_init
.ltorg
