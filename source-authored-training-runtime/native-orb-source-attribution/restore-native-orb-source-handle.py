#!/usr/bin/env python3
"""Preserve the original 64-bit money source handle at both ARM dispatch edges.

The generic translator drops the high PID and ORs it into the guest ppointer.
Keep the normal dispatch ABI for other virtual methods and pickup kinds.
The original game-info code still owns all spendable, lifetime and level totals.
"""
import argparse
from pathlib import Path


def restore(source):
    def once(before, after):
        nonlocal source
        if source.count(before) != 1:
            raise ValueError("expected exact ARM source window: " + before.splitlines()[0])
        source = source.replace(before, after, 1)

    # The normal legacy dispatch remains available. Only the live, reciprocal
    # source from the original positive-contact money handler reaches these entries.
    once(""".Lgk3845_64:
	add r12, r10, r8
	blx r12
.Lgk3845_65:""", """.Lgk3845_64:
	add r12, r10, r8
	cmp r6, #5
	bne .Lmoney_dispatch_original
	ldr lr, =gkfn__x28method_x20pickup_collectable_bang_x20fact_info_target_x29
	cmp r12, lr
	bne .Lmoney_dispatch_original
	cmp r5, r11
	beq .Lmoney_dispatch_original
	cmp r5, #0
	beq .Lmoney_dispatch_original
	@ Use the original process->handle low ppointer and high current PID.
	add lr, r10, r5
	ldr r3, [lr, #20]
	cmp r3, r11
	beq .Lmoney_source_absent
	tst r3, #3
	bne .Lmoney_source_absent
	ldr r3, [r10, r3]
	cmp r3, r5
	bne .Lmoney_source_absent
	ldr r5, [lr, #36]
	cmp r5, #0
	beq .Lmoney_source_absent
	ldr r3, [lr, #20]
	bl .Lmoney_pickup_fact_pair
	b .Lgk3845_65
.Lmoney_source_absent:
	mov r3, r11
.Lmoney_dispatch_original:
	blx r12
.Lgk3845_65:""")
    once("""gkfn__x28method_x20pickup_collectable_bang_x20fact_info_target_x29:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	sub sp, sp, #448
.Lgk4317_0:""", """gkfn__x28method_x20pickup_collectable_bang_x20fact_info_target_x29:
	mov r12, #0
	b .Lmoney_pickup_fact_common
.Lmoney_pickup_fact_pair:
	mov r12, r5
.Lmoney_pickup_fact_common:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	vpush {d10, d11}
	sub sp, sp, #448
	str r12, [sp, #444]
.Lgk4317_0:""")
    once(""".Lgk4317_488:
	add r12, r10, r4
	blx r12
.Lgk4317_489:""", """.Lgk4317_488:
	add r12, r10, r4
	ldr lr, [sp, #444]
	cmp lr, #0
	beq .Lmoney_adjust_original
	ldr r4, =gkfn__x28method_x20adjust_x20game_info_x29
	cmp r12, r4
	bne .Lmoney_adjust_original
	mov r4, lr
	bl .Lmoney_adjust_pair
	b .Lgk4317_489
.Lmoney_adjust_original:
	blx r12
.Lgk4317_489:""")
    once("""gkfn__x28method_x20adjust_x20game_info_x29:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	sub sp, sp, #96
.Lgk4313_0:""", """gkfn__x28method_x20adjust_x20game_info_x29:
	mov r12, #0
	b .Lmoney_adjust_common
.Lmoney_adjust_pair:
	mov r12, r4
.Lmoney_adjust_common:
	push {r4, r5, r6, r7, r8, lr}
	vpush {d8, d9}
	sub sp, sp, #96
	str r12, [sp, #92]
.Lgk4313_0:""")
    once(""".Lgk4313_98:
	asr r12, r7, #31
	mov r7, r12
.Lgk4313_99:""", """.Lgk4313_98:
	ldr r12, [sp, #92]
	cmp r12, #0
	asreq r12, r7, #31
	mov r7, r12
.Lgk4313_99:""")
    return source


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("source", type=Path)
    ap.add_argument("output", type=Path)
    args = ap.parse_args()
    with args.output.open("x") as out:
        out.write(restore(args.source.read_text()))


if __name__ == "__main__":
    main()
