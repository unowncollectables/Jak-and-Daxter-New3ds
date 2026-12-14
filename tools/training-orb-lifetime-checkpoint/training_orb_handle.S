/* The old ARM lowerer drops the high PID word of the GOAL source handle.
 * Keep normal validation first. Recover attribution for only the audited
 * first original Training Orb, with a still-live owner and handle cell.
 * Original game-info code performs all money, lifetime and area updates.
 */
.syntax unified
.arch armv6k
.arm
.section .text,"ax"
.global training_orb_handle
training_orb_handle:
    cmp r7,fp
    beq reject
    sub ip,r7,#0x1000
    cmp ip,#0x03e00000
    bhs reject
    tst r7,#3
    bne reject
    ldr r3,[sl,r7]
    sub ip,r3,#0x1000
    cmp ip,#0x03e00000
    bhs reject
    tst r3,#3
    bne reject
    add ip,sl,r3
    ldr r2,[ip,#36]
    cmp r2,r7,asr #31
    beq stock_continue
    ldr r2,[ip,#20]
    cmp r2,r7
    bne reject
    ldr r2,[ip,#-4]
    ldr lr,=0x12f4f0
    cmp r2,lr
    bne reject
    ldr r2,[ip,#48]
    sub ip,r2,#0x1000
    cmp ip,#0x03e00000
    bhs reject
    add ip,sl,r2
    ldr r2,[ip,#44]
    ldr lr,=17601
    cmp r2,lr
    beq stock_continue
reject:
    mov r3,fp
    b stock_continue
.ltorg
