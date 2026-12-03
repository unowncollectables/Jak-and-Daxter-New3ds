/* armv6_regfile.h — physical register file for the GOAL -> ARMv6 (ARM11)
 * backend, written in goalc's own style (cf. goalc/emitter/Register.h:
 * X86_REG / ARM64_REG enums, and goalc/regalloc/Allocator_v2.cpp's
 * per-target AssignmentOrder tables).
 *
 * This is work item 1.2.4 of jak-phase0-scope.md sec.1: the register-file
 * definition the allocator colours against. It is NOT yet wired into
 * goalc's build (see ../COVERAGE.md for the integration step that
 * remains); it is the definition the emitter in IGenARMv6.h consumes,
 * and the assignment orders below are drop-in shaped for
 * Allocator_v2.cpp's arm64 branches.
 *
 * ARM11MPcore usable GPRs: r0-r12 (r13=sp, r14=lr, r15=pc are not
 * allocatable). GOAL's memory model wants three dedicated registers
 * (x86: r13=process, r14=symbol table, r15=offset; ARM64: x20/x21/x22).
 * ARMv6 mapping (matches the Round 2 hand translations, task1-2 sec.2.3):
 *
 *   r9  = process pointer   (pp,     x86 r13 / arm64 x20 analogue)
 *   r11 = symbol table      (st,     x86 r14 / arm64 x21 analogue)
 *   r10 = EE offset base    (offset, x86 r15 / arm64 x22 analogue)
 *
 * Allocatable GPRs: r0-r8 (9). GOAL's 8-argument convention occupies
 * r0-r7 at call boundaries, r0 is the return register, r12 (ip) is the
 * linker/literal scratch and is NEVER allocated, so the allocator's
 * effective working set in argument-dense functions is the scope's
 * "~7 allocatable GPRs". 64-bit GOAL integers occupy even/odd pairs
 * (r0:r1, r2:r3, ...) — the pair constraint is the U2 tax, recorded in
 * the allocator notes in COVERAGE.md.
 *
 * VFP bank: VFPv2 gives s0-s31 (== d0-d15). GOAL's vf (vector float)
 * class is 4 x f32: one vf virtual register colours to a quad of
 * consecutive s-regs (s4n..s4n+3), giving 8 allocatable vf quads.
 * Scalar float virtual registers colour to single s-regs. There is no
 * NEON on ARM11: every vf op scalarises to 4 VFP ops (scope sec.1.3.2).
 */
#pragma once

namespace emitter {
namespace ARMv6 {

enum GPR : int {
  R0 = 0,  // arg 0 / return, caller-saved
  R1,      // arg 1, caller-saved
  R2,      // arg 2, caller-saved
  R3,      // arg 3, caller-saved
  R4,      // arg 4, caller-saved (GOAL convention keeps args in regs)
  R5,      // arg 5, caller-saved
  R6,      // arg 6, caller-saved
  R7,      // arg 7, caller-saved
  R8,      // callee-saved extra / spill assist
  R9,      // pp — DEDICATED process pointer (never allocated)
  R10,     // offset — DEDICATED EE-memory base (never allocated)
  R11,     // st — DEDICATED symbol table base (never allocated)
  R12,     // ip — scratch/literal pool assist (never allocated)
  SP = 13,
  LR = 14,
  PC = 15,
};

/* VFP single-precision bank. A GOAL vf register = QUAD(n) = s(4n)..s(4n+3). */
constexpr int VFP_S_COUNT = 32;
constexpr int VFP_QUAD_COUNT = 8;  // s0..s31 as 8 quads

/* Allocator assignment orders (Allocator_v2.cpp shape: saved-first for
 * values live across calls, temp-first otherwise). Dedicated and
 * scratch registers are excluded by construction. */
inline const int* gpr_temp_first_order() {
  static const int order[] = {R0, R1, R2, R3, R4, R5, R6, R7, R8, -1};
  return order;
}
inline const int* gpr_saved_first_order() {
  static const int order[] = {R8, R7, R6, R5, R4, R3, R2, R1, R0, -1};
  return order;
}
/* vf quads: all caller-saved in our convention (GOAL preserves no vf
 * across calls beyond what the allocator spills), s16-s31 quads first
 * so scalar float code in s0-s15 collides least. */
inline const int* vf_quad_order() {
  static const int order[] = {4, 5, 6, 7, 0, 1, 2, 3, -1};
  return order;
}

}  // namespace ARMv6
}  // namespace emitter
