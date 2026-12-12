.syntax unified
.arch armv6k
.arm
.global beach_collector_cue
.section .text,"ax"
.if SHORE_TOTAL <= 74 || SHORE_TOTAL > 128
  .error "new private total must be distinct and within native limit"
.endif
beach_collector_cue:
    ldr ip,=0x991f50
    cmp r0,ip
    bne draw_scene
    ldr ip,[r0,#36]
    cmp ip,#0
    ldreq ip,[r0,#20]
    streq ip,[r0,#36]
    cmp ip,#74
    cmpne ip,#68
    cmpne ip,#SHORE_TOTAL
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
