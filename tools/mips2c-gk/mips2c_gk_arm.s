@ The port's ARM side of the mips2c bridge (see mips2c_gk.cpp).
@
@ gk_m2c_entry_N: what a GOAL call lands on for mips2c function N. GOAL
@ passes r0..r7, r9 = process, r10 = memory base, r11 = symbol table; the
@ result goes back in r0. r4..r8 are callee-saved for GOAL, and so are
@ r9..r11 here because the C++ side does not keep them.
@
@ gk_m2c_call_goal8(fn, args, pp, st): a call from a mips2c function back
@ into GOAL code at memory offset fn, with args[0..7] (u64, low words used)
@ in r0..r7.
	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text

	.macro M2C_ENTRY n
	.global gk_m2c_entry_\n
	.type gk_m2c_entry_\n, %function
gk_m2c_entry_\n:
	mov r12, #\n
	b gk_m2c_entry_common
	.size gk_m2c_entry_\n, .-gk_m2c_entry_\n
	.endm

	M2C_ENTRY 0
	M2C_ENTRY 1
	M2C_ENTRY 2
	M2C_ENTRY 3
	M2C_ENTRY 4
	M2C_ENTRY 5
	M2C_ENTRY 6
	M2C_ENTRY 7
	M2C_ENTRY 8
	M2C_ENTRY 9
	M2C_ENTRY 10
	M2C_ENTRY 11
	M2C_ENTRY 12
	M2C_ENTRY 13
	M2C_ENTRY 14
	M2C_ENTRY 15
	M2C_ENTRY 16
	M2C_ENTRY 17
	M2C_ENTRY 18
	M2C_ENTRY 19
	M2C_ENTRY 20
	M2C_ENTRY 21
	M2C_ENTRY 22
	M2C_ENTRY 23
	M2C_ENTRY 24
	M2C_ENTRY 25
	M2C_ENTRY 26
	M2C_ENTRY 27
	M2C_ENTRY 28
	M2C_ENTRY 29
	M2C_ENTRY 30
	M2C_ENTRY 31
	M2C_ENTRY 32
	M2C_ENTRY 33
	M2C_ENTRY 34
	M2C_ENTRY 35
	M2C_ENTRY 36
	M2C_ENTRY 37
	M2C_ENTRY 38
	M2C_ENTRY 39
	M2C_ENTRY 40
	M2C_ENTRY 41
	M2C_ENTRY 42
	M2C_ENTRY 43
	M2C_ENTRY 44
	M2C_ENTRY 45
	M2C_ENTRY 46
	M2C_ENTRY 47
	M2C_ENTRY 48
	M2C_ENTRY 49
	M2C_ENTRY 50
	M2C_ENTRY 51
	M2C_ENTRY 52
	M2C_ENTRY 53
	M2C_ENTRY 54
	M2C_ENTRY 55
	M2C_ENTRY 56
	M2C_ENTRY 57
	M2C_ENTRY 58
	M2C_ENTRY 59
	M2C_ENTRY 60
	M2C_ENTRY 61
	M2C_ENTRY 62
	M2C_ENTRY 63

gk_m2c_entry_common:
	push {r4-r11, lr}
	vpush {d8-d15}
	@ 36 + 64 + 32 bytes would leave sp 4 off the 8 bytes the C++ side
	@ needs (AAPCS), and its 16-byte vector temporaries then overwrite the
	@ caller's saved registers (run 3: shadow-execute's context pointer
	@ zeroed in vmadda_bc, the fault in shadow-init-vars): keep the entry sp
	@ in r8 (saved above) and round down.
	mov r8, sp
	sub sp, sp, #32          @ args[8]
	bic sp, sp, #7
	stmia sp, {r0-r7}
	mov r0, r12              @ index
	mov r1, sp               @ args
	mov r2, r9               @ process
	mov r3, r11              @ symbol table
	bl gk_m2c_dispatch
	mov sp, r8
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_m2c_entry_common, .-gk_m2c_entry_common

	.global gk_m2c_call_goal8
	.type gk_m2c_call_goal8, %function
gk_m2c_call_goal8:
	push {r4-r11, lr}
	vpush {d8-d15}
	sub sp, sp, #4
	ldr r12, =gk_ee_base
	ldr r10, [r12]           @ memory base
	add r12, r10, r0         @ code address
	mov r9, r2               @ process
	mov r11, r3              @ symbol table
	mov lr, r1               @ args (u64 each: low word at 8*i)
	ldr r0, [lr, #0]
	ldr r1, [lr, #8]
	ldr r2, [lr, #16]
	ldr r3, [lr, #24]
	ldr r4, [lr, #32]
	ldr r5, [lr, #40]
	ldr r6, [lr, #48]
	ldr r7, [lr, #56]
	blx r12
	mov r1, #0               @ u64 result: high word 0
	add sp, sp, #4
	vpop {d8-d15}
	pop {r4-r11, lr}
	bx lr
	.size gk_m2c_call_goal8, .-gk_m2c_call_goal8
	.ltorg
	.section .note.GNU-stack,"",%progbits
