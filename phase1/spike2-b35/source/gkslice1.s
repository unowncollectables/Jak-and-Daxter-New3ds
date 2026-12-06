@ gkslice1.s -- PROPER-1 (Build 35): the rung-1 GOAL slice.
@ HAND-EMITTED in goalc-armv6-slice's output style (the goalc
@ clone that produced gkslice.s did not survive; see
@ build35-worklog.md). The GOAL source of truth for everything
@ below is gklite/corpus.gc; a regeneration must reproduce
@ these functions and this statics image.
@
@ Calling conventions (from goalc's compilation/Function.cpp,
@ as in Build 33): args/results are bit patterns in GPRs;
@ environment regs are r9 = process, r10 = EE base, r11 =
@ symbol table OFFSET. A symbol's value cell lives at EE
@ offset r11 + symoff, loaded as [r10, r12]; function values
@ are EE offsets (host address = value + r10). External calls
@ use the r12 form throughout (the <=2-arg r3-temp form in
@ gkslice.s cannot be used when r3 itself carries an
@ argument). Process test functions take their result cell as
@ arg0, exactly like Build 33's corpus tests.
	.arm
	.syntax unified

	.set __gk_symoff_gk_pool_alloc, 40
	.set __gk_symoff_gk_catch_begin, 144
	.set __gk_symoff_gk_catch_end, 152
	.set __gk_symoff_gk_catch_depth, 160
	.set __gk_symoff_gk_throw2, 168
	.set __gk_symoff_gk_format, 176
	.set __gk_symoff_gk_pool_free, 200
	.set __gk_symoff_gk_new, 208
	.set __gk_symoff_s_proper_rec, 216
	.set __gk_symoff_proper_pair, 224
	.set __gk_symoff_s_proper_fmt, 296
	.set __gk_symoff_s_proper_str, 304

@ =====================================================================
@ (defun gk-proc-catch-test ((cell (pointer int)))
@   (set! (-> cell 0) 0)
@   (let ((rc (gk-catch-begin 55)))
@     (if (!= rc 0)
@         (begin (set! (-> cell 0) rc) rc)
@         (begin (gk-throw2 55 777) -1))))
@ A throw to the process' own frame unwinds in-process: the
@ function RETURNS with the thrown code, state RETURNED.
	.text
.Lgk13_catch_test:
	push {r4, lr}
	add r4, r10, r0		@ cell (host ptr), from arg0
	mov r0, #0
	str r0, [r4]
	ldr r0, =55
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	cmp r0, #0
	bne .Lgk13_caught
	ldr r0, =55
	ldr r1, =777
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	mvn r0, #0		@ tripwire: throw2 never returns
	str r0, [r4]
	pop {r4, pc}
.Lgk13_caught:
	str r0, [r4]		@ cell[0] = the thrown code
	pop {r4, pc}

@ =====================================================================
@ (defun gk-proc-catch-nested-test ((cell (pointer int)))
@   (set! (-> cell 0) 0)
@   (set! (-> cell 1) 0)
@   (let ((rc (gk-catch-begin 11)))
@     (if (!= rc 0)
@         (begin (set! (-> cell 1) rc) 999)
@         (let ((rc2 (gk-catch-begin 22)))
@           (if (!= rc2 0)
@               (begin (set! (-> cell 0) rc2)
@                      (gk-throw2 11 666) -2)
@               (begin (gk-throw2 22 555) -1))))))
@ Two frames deep: the inner throw is caught by the inner
@ frame, the re-throw by the outer. Returns 999.
	.text
.Lgk14_catch_nested_test:
	push {r4, lr}
	add r4, r10, r0		@ cell (host ptr), from arg0
	mov r0, #0
	str r0, [r4]
	str r0, [r4, #4]
	ldr r0, =11
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	cmp r0, #0
	bne .Lgk14_outer
	ldr r0, =22
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	cmp r0, #0
	bne .Lgk14_inner
	ldr r0, =22
	ldr r1, =555
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	mvn r0, #0
	str r0, [r4]
	pop {r4, pc}
.Lgk14_inner:
	str r0, [r4]		@ cell[0] = 555
	ldr r0, =11
	ldr r1, =666
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	mvn r0, #0
	str r0, [r4, #4]
	pop {r4, pc}
.Lgk14_outer:
	str r0, [r4, #4]	@ cell[1] = 666
	ldr r0, =999
	pop {r4, pc}

@ =====================================================================
@ (defun gk-proc-catch-miss-test ((cell (pointer int)))
@   (set! (-> cell 0) 0)
@   (gk-catch-begin 33)
@   (gk-throw2 44 888)
@   -1)
@ The tag matches no frame: PROPER-0 semantics, the process
@ dies THREW with code 888 and the cell stays 0.
	.text
.Lgk15_catch_miss_test:
	push {r4, lr}
	add r4, r10, r0		@ cell (host ptr), from arg0
	mov r0, #0
	str r0, [r4]
	ldr r0, =33
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	cmp r0, #0
	bne .Lgk15_caught33
	ldr r0, =44
	ldr r1, =888
	ldr r12, =__gk_symoff_gk_throw2
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	mvn r0, #0
	str r0, [r4]
	pop {r4, pc}
.Lgk15_caught33:
	str r0, [r4]		@ only a throw to 33 lands here
	pop {r4, pc}

@ =====================================================================
@ (defun gk-fmt-test ()
@   (gk-format *proper-fmt* 4242 2748 *proper-str*))
@ *proper-fmt* is the EE offset of the format string (a static);
@ the call renders "PROPER-FMT val=4242 hex=abc str=jak-one
@ end" through the log sink and returns its length (43).
	.text
.Lgk16_fmt_test:
	push {r4, lr}
	ldr r0, =__gk_symoff_s_proper_fmt
	add r0, r0, r11
	ldr r0, [r10, r0]	@ fmt string EE offset
	ldr r1, =4242
	ldr r2, =2748
	ldr r3, =__gk_symoff_s_proper_str
	add r3, r3, r11
	ldr r3, [r10, r3]	@ str EE offset
	ldr r12, =__gk_symoff_gk_format
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	pop {r4, pc}

@ =====================================================================
@ (defun gk-make-pair ((a int) (b int))
@   (let ((obj (gk-new (the int (symbol-cell proper-pair)) 0)))
@     (when (!= obj 0)
@       (set! (-> (the proper-pair obj) first) a)
@       (set! (-> (the proper-pair obj) second) b))
@     obj))
@ gk-new's first argument is the EE offset of the type symbol's
@ value cell; heap 0 = the common (global) heap.
	.text
.Lgk17_make_pair:
	push {r4, r5, r6, lr}
	mov r4, r0		@ a
	mov r5, r1		@ b
	ldr r0, =__gk_symoff_proper_pair
	add r0, r0, r11		@ the cell's EE offset
	mov r1, #0
	ldr r12, =__gk_symoff_gk_new
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	cmp r0, #0
	beq .Lgk17_ret
	mov r6, r0
	add r0, r0, r10
	str r4, [r0, #4]
	str r5, [r0, #8]
	mov r0, r6
.Lgk17_ret:
	pop {r4, r5, r6, pc}

@ =====================================================================
@ (defun gk-rec-num ()
@   (-> *proper-rec* num))
@ *proper-rec* is a static proper-rec whose fields were fixed
@ up at kernel init; num is the immediate field (1234).
	.text
.Lgk18_rec_num:
	push {r4, lr}
	ldr r0, =__gk_symoff_s_proper_rec
	add r0, r0, r11
	ldr r0, [r10, r0]	@ the static's EE offset
	add r0, r0, r10
	ldr r0, [r0, #16]	@ word 4: num
	pop {r4, pc}

@ =====================================================================
@ (defun gk-proc-pool-fl-test ((cell (pointer int)))
@   (let ((x (gk-pool-alloc 64))
@         (y (gk-pool-alloc 32)))
@     (gk-pool-free x)
@     (let ((z (gk-pool-alloc 48)))
@       (set! (-> cell 0) x)
@       (set! (-> cell 1) y)
@       (set! (-> cell 2) z)
@       (let ((rc (gk-catch-begin 99)))
@         (if (!= rc 0)
@             (begin (set! (-> cell 3) rc) rc)
@             (begin
@               (set! (-> cell 3) (gk-catch-depth))
@               (set! (-> cell 4) (gk-catch-end 99))
@               4242))))))
@ The pool free list, exercised from GOAL: z reuses x's freed
@ block (first fit), and the catch depth goes 1 then 0.
	.text
.Lgk19_pool_fl_test:
	push {r4, r6, r7, lr}
	add r4, r10, r0		@ cell (host ptr), from arg0
	ldr r0, =64
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	mov r6, r0		@ x
	ldr r0, =32
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	mov r7, r0		@ y
	str r6, [r4]
	str r7, [r4, #4]
	mov r0, r6
	ldr r12, =__gk_symoff_gk_pool_free
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12			@ gk-pool-free(x)
	ldr r0, =48
	ldr r12, =__gk_symoff_gk_pool_alloc
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	str r0, [r4, #8]	@ cell[2] = z
	ldr r0, =99
	ldr r12, =__gk_symoff_gk_catch_begin
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	cmp r0, #0
	bne .Lgk19_caught
	ldr r12, =__gk_symoff_gk_catch_depth
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	str r0, [r4, #12]	@ cell[3] = depth after begin (1)
	ldr r0, =99
	ldr r12, =__gk_symoff_gk_catch_end
	add r12, r12, r11
	ldr r12, [r10, r12]
	add r12, r12, r10
	blx r12
	str r0, [r4, #16]	@ cell[4] = depth after end (0)
	ldr r0, =4242
	pop {r4, r6, r7, pc}
.Lgk19_caught:
	str r0, [r4, #12]	@ a throw to 99 would land here
	pop {r4, r6, r7, pc}

@ =====================================================================
@ The statics image, in the form the compiler's statics take:
@ a basic object whose record fields are zero here and fixed
@ up by the kernel at init (gkmanifest.h's fixup table), plus
@ the string statics the format check renders.
	.section .data
	.global gk_static_image
gk_static_image:
	.word 0			@ *proper-rec* +0: header (fixup TYPE proper-rec)
	.word 0			@ +4: fn-sym (fixup SYM vector-dot)
	.word 0			@ +8: fn (fixup FN vector-dot)
	.word 0			@ +12: ty (fixup TYPE proper-pair)
	.word 1234		@ +16: num (immediate)
	.space 12		@ pad to +32
	.ascii "PROPER-FMT val=%d hex=%x str=%s end"
	.byte 0
	.space 28		@ pad to +96
	.ascii "jak-one"
	.byte 0
	.global gk_static_image_end
gk_static_image_end:

	.section .data
	.global gk_func_table1
gk_func_table1:
	.word .Lgk13_catch_test
	.word .Lgk14_catch_nested_test
	.word .Lgk15_catch_miss_test
	.word .Lgk16_fmt_test
	.word .Lgk17_make_pair
	.word .Lgk18_rec_num
	.word .Lgk19_pool_fl_test
