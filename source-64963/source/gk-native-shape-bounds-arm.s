.syntax unified
.arm
.text
.align 2
.global gk_native_group_shape_bounds_arm
.type gk_native_group_shape_bounds_arm,%function
gk_native_group_shape_bounds_arm:
    /* Save the original GOAL arguments for the unhandled fallback. */
    bic ip,sp,#7
    sub ip,ip,#16
    stmia ip,{r0,r1,sp,lr}
    mov sp,ip
    mov r2,r11
    bl gk_native_group_shape_bounds
    ldmia sp,{r1,r2,r3,lr}
    mov sp,r3
    cmp r0,#0
    bxne lr
    mov r0,r1
    mov r1,r2
    b gk_arm_original_group_shape_bounds
.size gk_native_group_shape_bounds_arm,.-gk_native_group_shape_bounds_arm
.section .note.GNU-stack,"",%progbits
