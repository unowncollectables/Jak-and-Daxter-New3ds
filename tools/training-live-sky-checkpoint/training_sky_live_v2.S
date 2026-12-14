.syntax unified
.arch armv6k
.arm
.text
.global prepare_training_sky
prepare_training_sky:
    push {r0-r4,lr}
    ldr r1,[r0,#8]
    ldr r2,=24278
    cmp r1,r2
    bne .Ldraw
    ldr r1,[r0,#12]
    ldr r2,=57636
    cmp r1,r2
    bne .Ldraw
    ldr r1,[r0,#20]
    cmp r1,#8
    bne .Ldraw
    ldr r1,[r0,#28]
    cmp r1,#0
    beq .Ldraw
    ldr r2,[r1,#4]
    cmp r2,#12
    bne .Ldraw
    ldr r2,[r1,#8]
    cmp r2,#3
    bne .Ldraw
    ldr r1,[r0,#24]
    cmp r1,#0
    beq .Ldraw
    add r1,r1,#72
    ldr r2,[r1,#0]
    cmp r2,#0
    beq .Ldraw
    ldr r2,[r1,#8]
    ldr r3,=0x00200020
    cmp r2,r3
    bne .Ldraw
    ldr r2,[r1,#4]
    cmp r2,#0x10000
    bne .Ldraw
    ldr r0,=0xada000
    ldr r2,[r0,#292]
    cmp r1,r2
    strne r1,[r0,#292]
    mvnne r3,#0
    strne r3,[r0,#448]
    bl stock_update_original_sky
.Ldraw:
    pop {r0-r4,lr}
    b stock_draw_layer
.ltorg
