.syntax unified
.arch armv6k
.fpu vfp
.arm
.text
.global qa_refresh_authored_rest
/* QA: update the authored board transforms after rest pose exists.
   Both calls are original compiled game methods. Changes no player state. */
qa_refresh_authored_rest:
    push {r4,lr}
    mov r4,r0
    blx ip
    push {r0-r3,ip,lr}
    vpush {d0-d7}
    add r3,r10,r4
    ldr r0,[r3,#0x70]
    cmp r0,#0
    beq done
    cmp r0,fp
    beq done
    ldr r0,[r3,#0x74]
    cmp r0,#0
    beq done
    mov r0,r4
    ldr ip,=0x2d0af8
    blx ip
    add r3,r10,r4
    ldr r0,[r3,#0x6c]
    ldr ip,=0x1b725c
    blx ip
done:
    vpop {d0-d7}
    pop {r0-r3,ip,lr}
    pop {r4,pc}
.ltorg
