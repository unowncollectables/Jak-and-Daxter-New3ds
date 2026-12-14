/* Read-only sample of actual score backlog just before stock underrun handling. */
.syntax unified
.arch armv6k
.arm
.section .text
.global ring_witness
ring_witness:
    push {r0-r3,r12,lr}
    adr r0,format
    ldr r1,[sl,#56]       /* low word of the block already produced */
    ldr r2,[sp,#40]       /* original score tick local [old sp + 16] */
    ldr r3,[sl,#80]       /* original count before this new underrun */
    ldr ip,=0x48de18
    blx ip
    pop {r0-r3,r12,lr}
    ldr r3,[sl,#80]
    ldr pc,=0x46d8b4
format:
    .asciz "QA SCORE GAP written=%u expected=%u previous_underruns=%u"
.balign 4
.ltorg
