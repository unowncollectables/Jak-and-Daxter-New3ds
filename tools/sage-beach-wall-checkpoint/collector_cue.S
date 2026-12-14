.syntax unified
.arch armv6k
.arm
.global beach_collector_cue
.section .text,"ax"
beach_collector_cue:
    ldr ip,=0x991f50
    cmp r0,ip
    bne draw_scene
    /* The dedicated Beach-only context has one spare word following
       its load flag. Only extend a draw table known to have the ten
       new material runs; old or missing stage files stay untouched. */
    ldr ip,[r0,#36]
    cmp ip,#0
    ldreq ip,[r0,#20]
    streq ip,[r0,#36]
    cmp ip,#74
    cmpne ip,#68
    bne draw_scene
    ldr ip,[r9,#-3076]
    sub ip,ip,#936
    sub ip,ip,#2
    cmp ip,#224
    ldrlo ip,[r0,#36]
    ldrhs ip,[r0,#36]
    subhs ip,ip,#10
    str ip,[r0,#20]
    b draw_scene
.ltorg
