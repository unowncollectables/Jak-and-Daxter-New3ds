.syntax unified
.arm
.text
.align 2
.global gk_moving_sphere_arm
.type gk_moving_sphere_arm,%function
gk_moving_sphere_arm:
    push {r4,lr}
    sub sp,sp,#8
    str r4,[sp]
    str r5,[sp,#4]
    bl gk_native_moving_sphere
    add sp,sp,#8
    pop {r4,pc}
.size gk_moving_sphere_arm,.-gk_moving_sphere_arm
.section .note.GNU-stack,"",%progbits
