/* Emulator-only recovery for exact retained B250.
   Invoke the existing time-bounded score refill once after native dispatch.
   For paired QA, assemble with --defsym QA_WITNESS=1; baseline uses
   --defsym ADD_REFILL=0 with the same witness. No music/assets in this file. */
.syntax unified
.arch armv6k
.arm
.section .text
.ifndef ADD_REFILL
.set ADD_REFILL,1
.endif
.ifndef QA_WITNESS
.set QA_WITNESS,0
.endif
.global score_after_dispatch
score_after_dispatch:
    push {r0-r3,r12,lr}
.if ADD_REFILL
    ldr ip, =0x46d654
    blx ip
.endif
.if QA_WITNESS
    /* Dispatch counter lives in callee-saved r6 here. Sample sparsely;
       both compared images incur the same logging cost. */
    tst r6,#255
    bne 1f
    ldr ip,=0x6ca270
    ldr r2,[ip,#76]
    ldr r3,[ip,#88]
    mov r1,r6
    adr r0,qa_score_fmt
    ldr ip,=0x48de18
    blx ip
1:
.endif
    pop {r0-r3,r12,lr}
    ldr ip,=0x4942e0
    bx ip
.if QA_WITNESS
qa_score_fmt:
    .asciz "QA SCORE frame=%u blocks=%u underruns=%u"
    .balign 4
.endif
.ltorg
