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

	@ Keep the live GOAL process register before entering AAPCS C.
	.global bridge_new_method
	.type bridge_new_method, %function
bridge_new_method:
	mov r2, r9
	b gk_new_method_owned
	.size bridge_new_method, .-bridge_new_method
	.global bridge_object_new
	.type bridge_object_new, %function
bridge_object_new:
	mov r3, r9
	b gk_object_new_owned
	.size bridge_object_new, .-bridge_object_new
	.global bridge_basic_copy
	.type bridge_basic_copy, %function
bridge_basic_copy:
	mov r2, r9
	b gk_basic_copy_owned
	.size bridge_basic_copy, .-bridge_basic_copy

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

@ gk_catch_new_wrap -- Build 84 attempt 11. GOAL-visible form of
@ catch-frame's 'new method (bridge_catch_new). The C bridge needs
@ pp -- the current GOAL process, which lives in r9 under GOAL's
@ convention -- but r9 is an ordinary callee-saved register to the
@ C compiler (AAPCS v6), so a C function that calls gk_read_pp()
@ after the compiler has parked a local or argument in r9 reads
@ garbage. The device build (-O2) does exactly that in
@ bridge_catch_new's prologue (an incoming argument is moved into
@ r9 before the gk_read_pp call), so on device every
@ run-function-in-process ran its init with pp = that argument:
@ the first top-level spawn, (start-time-of-day), ran
@ init-time-of-day with self = a type object and its first method
@ dispatch branched into the EE block (EE+0x87C). The hostgate
@ (-O1) allocation happens to read r9 first, which is why the
@ gate never saw it. Capture pp HERE, at the boundary, and pass
@ it as the C bridge's first argument -- the same treatment the
@ other wraps in this file give GOAL-only registers/arguments.
@ GOAL arguments: alloc=r0, type=r1, name=r2, func=r3, params=r4.
@ C arguments:    pp=r0, alloc=r1, type=r2, name=r3,
@                 func=[sp], params=[sp+4].
	.global gk_catch_new_wrap
	.type gk_catch_new_wrap, %function
gk_catch_new_wrap:
	push {r4, r5, lr}	@ 12 bytes; GOAL r4/r5 preserved
	sub sp, sp, #12		@ 12 more (24 total: sp stays 8-aligned)
	str r3, [sp]		@ C stack arg: func
	str r4, [sp, #4]	@ C stack arg: params
	mov r3, r2		@ name
	mov r2, r1		@ type
	mov r1, r0		@ alloc
	mov r0, r9		@ pp, captured before any C code runs
	bl bridge_catch_new
	add sp, sp, #12
	pop {r4, r5, pc}
	.size gk_catch_new_wrap, .-gk_catch_new_wrap

@ State handlers that run the game's own handler, then give the handle it
@ keeps its process id back (gk_source_keep_target in gklite.c). GOAL calls
@ them with the process in r9 and the handle's lower word in r0; sp may be
@ 4-aligned there, C wants 8.
	.global gk_notice_blue_enter
	.type gk_notice_blue_enter, %function
gk_notice_blue_enter:
	push {r4, r5, r6, lr}
	mov r4, r0
	mov r6, sp
	bic sp, sp, #7
	mov r0, r9
	bl gk_source_target_stock_handler	@ EE offset of the game's handler
	add r5, r10, r0
	mov r0, r4
	blx r5
	mov r5, r0
	mov r0, r9
	bl gk_source_keep_target
	mov r0, r5
	mov sp, r6
	pop {r4, r5, r6, pc}
	.size gk_notice_blue_enter, .-gk_notice_blue_enter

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

@ gk_blerc_one_wrap -- Build 84 attempt 3. GOAL-visible form of
@ setup-blerc-chains-for-one-fragment (merc-blend-shape.gc's
@ def-mips2c): six scalar arguments in r0..r5 under GOAL's
@ convention; AAPCS C takes only r0..r3 in registers, so the 5th
@ and 6th GOAL arguments (r4 = blend-ctrl, r5 = fragment lump
@ address) are spilled as the C bridge's stack arguments, exactly
@ the gk_format_real_wrap pattern above.
	.global gk_blerc_one_wrap
	.type gk_blerc_one_wrap, %function
gk_blerc_one_wrap:
	push {r4, lr}		@ 8 bytes: keeps sp 8-aligned at the call
	sub sp, sp, #8
	str r4, [sp]
	str r5, [sp, #4]
	bl bridge_blerc_one_fragment
	add sp, sp, #8
	pop {r4, pc}
	.size gk_blerc_one_wrap, .-gk_blerc_one_wrap

@ gk_rpc_call_wrap -- Build 84 attempt 8. GOAL-visible form of
@ rpc-call (engine/ps2/rpc-h.gc): seven arguments in r0..r6
@ under GOAL's convention (port, fno, async, send, send-size,
@ recv, recv-size); AAPCS C takes only r0..r3 in registers, so
@ GOAL arguments 5..7 (r4..r6) are spilled as the C bridge's
@ stack arguments, exactly the gk_format_real_wrap pattern.
@ Without this wrap bridge_rpc_call read send-size/recv/
@ recv-size from the stack (stale spill) -- the DGO server's
@ "recv pointer never arrives" defect of Attempt 1, and the
@ reason the RAMDISK LOAD destination (carried only in recv)
@ could not be served at all.
	.global gk_rpc_call_wrap
	.type gk_rpc_call_wrap, %function
gk_rpc_call_wrap:
	push {r4, lr}		@ 8 bytes: keeps sp 8-aligned at the call
	sub sp, sp, #24
	str r4, [sp]
	str r5, [sp, #4]
	str r6, [sp, #8]
	bl bridge_rpc_call
	add sp, sp, #24
	pop {r4, pc}
	.size gk_rpc_call_wrap, .-gk_rpc_call_wrap
