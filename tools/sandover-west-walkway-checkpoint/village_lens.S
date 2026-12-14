.syntax unified
.arch armv6k
.arm
.global log_village_lens
log_village_lens:
    push {r0-r3,ip,lr}
    ldr ip,=0x93a400
    cmp r0,ip
    bne .Ldraw
    ldr r0,=0xada000+0x88c0
    add r3,r3,#4
    ldm r3,{r1-r3}
    stmia r0!,{r1-r3}
    ldr r3,[sp,#24]
    add r3,r3,#4
    ldm r3,{r1-r3}
    stm r0,{r1-r3}
.Ldraw:
    pop {r0-r3,ip,lr}
    b stock_village_draw
.ltorg
