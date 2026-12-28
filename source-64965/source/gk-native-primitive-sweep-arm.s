.syntax unified
.arm
.text
.align 2
.global gk_primitive_sweep_arm
.type gk_primitive_sweep_arm,%function
gk_primitive_sweep_arm:
    push {r4,lr}
    sub sp,sp,#8
    str r4,[sp]
    str r5,[sp,#4]
    bl gk_native_primitive_sweep
    add sp,sp,#8
    pop {r4,pc}
.size gk_primitive_sweep_arm,.-gk_primitive_sweep_arm
.global gk_primitive_sweep_sphere_arm
.type gk_primitive_sweep_sphere_arm,%function
gk_primitive_sweep_sphere_arm:
    push {r4,lr}
    sub sp,sp,#8
    str r4,[sp]
    str r5,[sp,#4]
    bl gk_native_sphere_primitive
    add sp,sp,#8
    pop {r4,pc}
.size gk_primitive_sweep_sphere_arm,.-gk_primitive_sweep_sphere_arm
.section .note.GNU-stack,"",%progbits
