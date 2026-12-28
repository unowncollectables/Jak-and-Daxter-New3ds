.syntax unified
.arm
.text
.align 2
.global gk_world_joint_dispatch_arm
.type gk_world_joint_dispatch_arm,%function
gk_world_joint_dispatch_arm:
    push {r4,lr}
    bl gk_world_original_joints
    pop {r4,pc}
.size gk_world_joint_dispatch_arm,.-gk_world_joint_dispatch_arm
@ JAK_JOINT_MATH: what a GOAL call lands on for do-joint-math! (r0 the
@ process-drawable, r9 the running process) and for
@ cspace<-parented-transformq-joint! (r0, r1). GOAL keeps sp on 4 bytes only;
@ the C side needs 8 (AAPCS). The C side keeps r4-r11 and d8-d15.
.weak gk_do_joint_math
.weak gk_cspace_parented_transformq
.global gk_do_joint_math_arm
.type gk_do_joint_math_arm,%function
gk_do_joint_math_arm:
    push {r4,lr}
    mov r4,sp
    bic sp,sp,#7
    mov r1,r9
    bl gk_do_joint_math
    mov sp,r4
    pop {r4,pc}
.size gk_do_joint_math_arm,.-gk_do_joint_math_arm
.global gk_cspace_parented_transformq_arm
.type gk_cspace_parented_transformq_arm,%function
gk_cspace_parented_transformq_arm:
    push {r4,lr}
    mov r4,sp
    bic sp,sp,#7
    bl gk_cspace_parented_transformq
    mov sp,r4
    pop {r4,pc}
.size gk_cspace_parented_transformq_arm,.-gk_cspace_parented_transformq_arm
.section .note.GNU-stack,"",%progbits
