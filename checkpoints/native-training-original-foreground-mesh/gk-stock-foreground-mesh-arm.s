.syntax unified
.arm
.text
.align 2
.global gk_add_stock_foreground_mesh_arm
.type gk_add_stock_foreground_mesh_arm,%function
gk_add_stock_foreground_mesh_arm:
    push {r4,lr}
    mov r2,#0
    bl gk_native_add_stock_foreground_mesh
    pop {r4,pc}
.size gk_add_stock_foreground_mesh_arm,.-gk_add_stock_foreground_mesh_arm
.global gk_add_stock_local_foreground_mesh_arm
.type gk_add_stock_local_foreground_mesh_arm,%function
gk_add_stock_local_foreground_mesh_arm:
    push {r4,lr}
    mov r2,#1
    bl gk_native_add_stock_foreground_mesh
    pop {r4,pc}
.size gk_add_stock_local_foreground_mesh_arm,.-gk_add_stock_local_foreground_mesh_arm
.section .note.GNU-stack,"",%progbits
