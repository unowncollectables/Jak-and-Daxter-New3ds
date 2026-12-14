.syntax unified
.arch armv6k
.arm
.global beach_wave_cue
.section .text,"ax"
beach_wave_cue:
    ldr ip,=0x991f50
    cmp r0,ip
    ldreq ip,[r0,#12]
    cmpeq ip,#0x48000
    bne draw_scene
    push {r1}
    ldr ip,[r9,#-3076]
    sub ip,ip,#936
    sub ip,ip,#2
    cmp ip,#224
    movlo r1,#82
    movhs r1,#72
    str r1,[r0,#20]
    sub ip,ip,#222
    usat ip,#8,ip
    bic ip,ip,#3
    ldr r1,[r0,#28]
    mov ip,ip,lsl #9
    add ip,ip,#0x24000
    str ip,[r1,#32]
    pop {r1}
    b draw_scene
.ltorg
