 .arch armv6k
 .fpu vfpv2
 .syntax unified
 .arm
 .global callit
@ callit(fn,args[5],ee): the port's GOAL call, r0-r4 and the fixed registers
callit: push {r4-r11,lr}
 vpush {d8-d15}
 sub sp,sp,#4
 mov r12,r0
 mov r10,r2
 ldm r1,{r0-r4}
 ldr r11,=0x8000
 mov r9,#0
 blx r12
 add sp,sp,#4
 vpop {d8-d15}
 pop {r4-r11,pc}
