@ gk_asm.s -- PROPER-0 (Build 33) + PROPER-1 (Build 35): gk-lite
@ cooperative context switch + catch continuation capture.
@ (AI-assisted)
@
@ gk_switch(save=r0, load=r1): save the caller's callee-saved
@ context (r4-r11, sp, lr, d8-d15, plus r0-r3 for uniformity) into
@ *save (if non-null), then load *load wholesale and jump to its
@ saved pc. On a suspend-save, pc := lr, so a later load resumes
@ exactly after the switch call inside the bridge. On a spawn-load,
@ gk-lite fabricates pc = function entry and lr = gk_proc_finish.
@
@ gk_ctx offsets (gklite.h): r0..r3 0..12, r4..r11 16..44,
@ sp 48, lr 52, pc 56, d8_15 60.

	.arch armv6k
	.fpu vfpv2
	.syntax unified
	.arm
	.text

	.global gk_switch
	.type gk_switch, %function
gk_switch:
	cmp r0, #0
	beq .Lload
	stm r0, {r0-r11}
	str sp, [r0, #48]
	str lr, [r0, #52]
	str lr, [r0, #56]
	add r12, r0, #60
	vstm r12, {d8-d15}
.Lload:
	mov r12, r1
	add r1, r12, #60
	vldm r1, {d8-d15}
	ldr sp, [r12, #48]
	ldr lr, [r12, #52]
	ldr r1, [r12, #56]
	str r1, [sp, #-4]!
	ldm r12, {r0-r11}
	pop {r12}
	bx r12
	.size gk_switch, .-gk_switch

@ gk_catch_begin_wrap(tag=r0) -- Build 35. The GOAL-visible
@ gk-catch-begin. The continuation must be captured HERE, at
@ the call boundary, not inside a C bridge: the values that
@ matter are the CALLER's (the GOAL function's r4-r11, its sp
@ at the call, its return address), and the caller's frame is
@ still live when a throw unwinds to it. (Capturing inside
@ the bridge instead would record the bridge's own registers
@ and resume into a frame the thrower has already reused --
@ the first PROPER-1 host-gate run segfaulted on exactly
@ that.) bridge_catch_alloc (C) registers the frame and
@ returns its EE offset; this wrapper then stores the
@ caller's continuation into the frame's ctx (gk_ctx layout)
@ and returns 0. A later throw resumes the caller at the
@ stored pc with ctx.r0 = the thrown code as the "return
@ value" of this call.
	.global gk_catch_begin_wrap
	.type gk_catch_begin_wrap, %function
gk_catch_begin_wrap:
	push {r4, lr}		@ GOAL r4 at [sp], GOAL lr at [sp+4]
	mov r4, r0		@ tag (r0 already holds it for the call)
	bl bridge_catch_alloc	@ -> r0 = frame EE offset, 0 = failure
	cmp r0, #0
	beq .Lgkcb_fail
	ldr r1, =gk_ee_base
	ldr r1, [r1]		@ Build 40: gk_ee_base is a pointer now
	add r1, r1, r0		@ frame host ptr
	add r1, r1, #16		@ ctx host ptr
	ldr r2, [sp]		@ GOAL's r4
	str r2, [r1, #16]
	add r12, r1, #20
	stmia r12, {r5, r6, r7, r8, r9, r10, r11}
	add r2, sp, #8		@ GOAL's sp at the call
	str r2, [r1, #48]
	ldr r2, [sp, #4]	@ GOAL's return address
	str r2, [r1, #52]	@ lr
	str r2, [r1, #56]	@ pc = return address
	add r2, r1, #60
	vstmia r2, {d8-d15}
	mov r0, #0
	pop {r4, lr}
	bx lr
.Lgkcb_fail:
	mvn r0, #0		@ no frame; the alloc logged the reason
	pop {r4, lr}
	bx lr
	.size gk_catch_begin_wrap, .-gk_catch_begin_wrap

@ gk_catch_arm_wrap(frame_off=r0) -- PROPER-2 (Build 37). The
@ GOAL-visible gk-catch-arm: same capture discipline as
@ gk_catch_begin_wrap, but the frame object was allocated by
@ GOAL itself (gk-new from the process pool, type
@ gk-catch-frame) and bridge_catch_arm_pre (C) links it into
@ the current process' catch list. This wrapper stores the
@ caller's continuation into the frame's ctx (+16) and
@ returns 0; a throw to the frame's tag resumes the caller
@ here with ctx.r0 = the thrown code.
	.global gk_catch_arm_wrap
	.type gk_catch_arm_wrap, %function
gk_catch_arm_wrap:
	push {r4, lr}
	mov r4, r0		@ frame EE offset (r0 already holds it)
	bl bridge_catch_arm_pre	@ -> r0 = frame EE offset, 0 = failure
	cmp r0, #0
	beq .Lgkca_fail
	ldr r1, =gk_ee_base
	ldr r1, [r1]		@ Build 40: gk_ee_base is a pointer now
	add r1, r1, r0		@ frame host ptr
	add r1, r1, #16		@ ctx host ptr
	ldr r2, [sp]		@ GOAL's r4
	str r2, [r1, #16]
	add r12, r1, #20
	stmia r12, {r5, r6, r7, r8, r9, r10, r11}
	add r2, sp, #8		@ GOAL's sp at the call
	str r2, [r1, #48]
	ldr r2, [sp, #4]	@ GOAL's return address
	str r2, [r1, #52]	@ lr
	str r2, [r1, #56]	@ pc = return address
	add r2, r1, #60
	vstmia r2, {d8-d15}
	mov r0, #0
	pop {r4, lr}
	bx lr
.Lgkca_fail:
	mvn r0, #0
	pop {r4, lr}
	bx lr
	.size gk_catch_arm_wrap, .-gk_catch_arm_wrap

@ gk_format_real_wrap -- PROPER-2 (Build 39). GOAL's calling
@ convention passes up to 8 arguments in r0..r7; AAPCS C takes
@ only r0..r3 in registers and the rest on the stack. format is
@ (function _varargs_ object): destination, format string, and up
@ to six directive arguments, so the 5th..8th GOAL arguments
@ (r4..r7) are spilled as the C bridge's stack arguments.
	.global gk_format_real_wrap
	.type gk_format_real_wrap, %function
gk_format_real_wrap:
	push {r4, lr}		@ 8 bytes: keeps sp 8-aligned at the call
	sub sp, sp, #16
	str r4, [sp]
	str r5, [sp, #4]
	str r6, [sp, #8]
	str r7, [sp, #12]
	bl bridge_format_real
	add sp, sp, #16
	pop {r4, pc}
	.size gk_format_real_wrap, .-gk_format_real_wrap
