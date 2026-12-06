@ gk_asm.s -- PROPER-0 (Build 33): gk-lite cooperative context switch.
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
