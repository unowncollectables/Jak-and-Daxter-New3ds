.syntax unified
.arm
.text
/* Leave incoming GOAL arguments intact when other objects use this slot. */
.global gk_training_rider_support_arm
.type gk_training_rider_support_arm,%function
gk_training_rider_support_arm:
    push {r0-r4,lr}
    mov r4,sp
    bic sp,sp,#7
    bl gk_training_lift_sphere_support
    mov sp,r4
    cmp r0,#0
    bne 1f
    ldr ip,=gk_training_rider_original_handler
    ldr ip,[ip]
    pop {r0-r4,lr}
    bx ip
1:
    pop {r0-r4,lr}
    mov r0,r11
    bx lr
.size gk_training_rider_support_arm,.-gk_training_rider_support_arm
.ltorg
/* A generated GOAL caller may enter with a four-byte-aligned stack.
 * Realign for the standard ARM C ABI and preserve the original frame. */
.global gk_training_rider_detect_arm
.type gk_training_rider_detect_arm,%function
gk_training_rider_detect_arm:
    push {r0-r5,r8,lr}
    mov r5,sp
    bic sp,sp,#7
    mov r1,r9
    bl gk_training_lift_detect_riders
    mov sp,r5
    cmp r0,#0
    bne 2f
    ldr ip,=gk_training_rider_original_detect
    ldr ip,[ip]
    pop {r0-r5,r8,lr}
    bx ip
2:
    pop {r0-r5,r8,lr}
    mov r0,r11
    bx lr
.size gk_training_rider_detect_arm,.-gk_training_rider_detect_arm
.ltorg
/* curve-control eval uses GOAL soft-float bits in r2 and returns
 * the original output vector pointer. Other curves stay original. */
.global gk_training_lift_curve_arm
.type gk_training_lift_curve_arm,%function
gk_training_lift_curve_arm:
    push {r0-r5,r8,lr}
    mov r5,sp
    bic sp,sp,#7
    bl gk_training_lift_curve_eval
    mov sp,r5
    cmp r0,#0
    bne 3f
    ldr ip,=gk_training_lift_original_curve_eval
    ldr ip,[ip]
    pop {r0-r5,r8,lr}
    bx ip
3:
    pop {r0-r5,r8,lr}
    mov r0,r1
    bx lr
.size gk_training_lift_curve_arm,.-gk_training_lift_curve_arm
.ltorg
.section .note.GNU-stack,"",%progbits
