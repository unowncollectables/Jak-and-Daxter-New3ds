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
.section .note.GNU-stack,"",%progbits
