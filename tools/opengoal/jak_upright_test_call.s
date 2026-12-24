 .arch armv6k
 .fpu vfpv2
 .syntax unified
 .arm
 .global callit
@ callit(fn,a,b,c,d,ee)
callit: push {r4-r11,lr}
 vpush {d8-d15}
 sub sp,sp,#4
 mov r12,r0
 mov r0,r1
 mov r1,r2
 mov r2,r3
 ldr r3,[sp,#104]
 ldr r10,[sp,#108]
 ldr r11,=0x8000
 mov r9,#0
 blx r12
 add sp,sp,#4
 vpop {d8-d15}
 pop {r4-r11,pc}
