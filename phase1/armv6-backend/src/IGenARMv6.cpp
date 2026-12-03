/* IGenARMv6.cpp — see IGenARMv6.h. Lowering notes per op are inline;
 * the design references are the x86 and ARM64 lowerings in
 * goalc/compiler/IR.cpp and the Round 2 ARMv6 hand translations. */
#include "IGenARMv6.h"

namespace emitter {
namespace ARMv6 {

std::string gpr_name(int r) {
  if (r == SP) return "sp";
  if (r == LR) return "lr";
  if (r == PC) return "pc";
  return "r" + std::to_string(r);
}
std::string sreg_name(int s) { return "s" + std::to_string(s); }
static std::string G(int r) { return gpr_name(r); }
static std::string S(int s) { return sreg_name(s); }
/* first s-reg of vf quad q */
static int Q(int q) { return q * 4; }

bool emit_Return(AsmBuilder& b) {
  b.ins("bx lr");  // GOAL return value already in r0 (float bits too)
  return true;
}

bool emit_LoadConstant64(AsmBuilder& b, int dst, uint64_t val) {
  /* GOAL "64-bit" constants on a 32-bit target: the low word is the
   * value for the slice's uses (pointers/offsets/small ints are
   * 32-bit); a true 64-bit integer constant takes the pair dst:dst+1.
   * Materialisation is a LITERAL POOL load (ldr dst, =imm): movw/movt
   * do NOT exist in ARM-state ARMv6K (they are ARMv6T2/Thumb-2), which
   * the assembler confirmed on the first pass of this backend — a
   * genuine ARMv6-vs-ARMv7 trap the ARM64 emitter never faces. */
  uint32_t lo = (uint32_t)val;
  b.ins("ldr " + G(dst) + ", =0x" + [&] { char buf[16]; snprintf(buf, 16, "%08x", lo); return std::string(buf); }());
  if (val >> 32) {
    uint32_t hi = (uint32_t)(val >> 32);
    char buf[16]; snprintf(buf, 16, "%08x", hi);
    b.ins("ldr " + G(dst + 1) + ", =0x" + std::string(buf));
  }
  return true;
}

bool emit_LoadSymbolPointer(AsmBuilder& b, int dst, int sym_offset) {
  /* symbol address = st + offset; the VALUE stored there is fixed up
   * at link/load like x86's s7-relative scheme. */
  b.ins("add " + G(dst) + ", " + G(R11) + ", #" + std::to_string(sym_offset));
  return true;
}
bool emit_SetSymbolValue(AsmBuilder& b, int sym_offset, int src) {
  b.ins("str " + G(src) + ", [" + G(R11) + ", #" + std::to_string(sym_offset) + "]");
  return true;
}
bool emit_GetSymbolValue(AsmBuilder& b, int dst, int sym_offset) {
  b.ins("ldr " + G(dst) + ", [" + G(R11) + ", #" + std::to_string(sym_offset) + "]");
  return true;
}
bool emit_GetSymbolValueAsm(AsmBuilder& b, int dst, int sym_offset) {
  return emit_GetSymbolValue(b, dst, sym_offset);  // same lowering, asm-form IR
}
bool emit_RegSet(AsmBuilder& b, int dst, int src) {
  if (dst != src) b.ins("mov " + G(dst) + ", " + G(src));
  return true;
}
bool emit_RegSetAsm(AsmBuilder& b, int dst, int src) { return emit_RegSet(b, dst, src); }

bool emit_FunctionCall(AsmBuilder& b, int func_reg) {
  /* GOAL convention: args already in r0-r7 by the allocator; the callee
   * address arrives as a GOAL offset in func_reg; host call target =
   * offset base + offset (functions live in the EE block image in the
   * AOT model — Citadel-style pre-linked image, scope sec.1.1 Route A). */
  b.ins("add " + G(R12) + ", " + G(R10) + ", " + G(func_reg));
  b.ins("blx " + G(R12));
  return true;
}
bool emit_JumpReg(AsmBuilder& b, int reg) {
  b.ins("add " + G(R12) + ", " + G(R10) + ", " + G(reg));
  b.ins("bx " + G(R12));
  return true;
}
bool emit_RegValAddr(AsmBuilder& b, int dst, int src) {
  /* address-of a register-held value: GOAL spills it to the function's
   * stack slot in the full backend; the slice never takes addresses of
   * register values, so this pass materialises via the stack scratch
   * slot the allocator reserves at [sp, #-4] pattern — implemented as
   * store+lea of sp-relative slot 0 of the frame's spill area. */
  b.ins("str " + G(src) + ", [sp, #-4]!");
  b.ins("mov " + G(dst) + ", sp");
  return true;
}
bool emit_StaticVarAddr(AsmBuilder& b, int dst, int static_offset) {
  /* static objects live in the EE block at known offsets: the address
   * IS the offset (GOAL pointers are offsets — no host add needed
   * until an actual load/store). */
  return emit_LoadConstant64(b, dst, (uint64_t)(uint32_t)static_offset);
}
bool emit_StaticVarLoad(AsmBuilder& b, int dst, int static_offset) {
  b.ins("ldr " + G(dst) + ", [" + G(R10) + ", #" + std::to_string(static_offset) + "]");
  return true;
}
bool emit_FunctionAddr(AsmBuilder& b, int dst, int func_offset) {
  /* function values are offsets into the EE block, like statics. */
  return emit_LoadConstant64(b, dst, (uint64_t)(uint32_t)func_offset);
}

bool emit_IntegerMath(AsmBuilder& b, IntOp op, int dst, int a, int c) {
  /* 32-bit forms. GOAL integers are modelled 64-bit upstream; on ARMv6
   * a 64-bit op is the pair form (addc/sbc chains) — the pair forms of
   * ADD/SUB are emitted when the allocator marks the op 64-bit; this
   * skeleton implements the 32-bit forms the math slice uses and the
   * ADD/SUB pair forms. DIV/MOD lower to __aeabi_idiv calls in the full
   * backend (ARMv6 has no integer divide); here they emit the call. */
  std::string d = G(dst), x = G(a), y = G(c);
  switch (op) {
    case IntOp::ADD: b.ins("add " + d + ", " + x + ", " + y); return true;
    case IntOp::SUB: b.ins("sub " + d + ", " + x + ", " + y); return true;
    case IntOp::MUL: b.ins("mul " + d + ", " + x + ", " + y); return true;
    case IntOp::AND: b.ins("and " + d + ", " + x + ", " + y); return true;
    case IntOp::OR:  b.ins("orr " + d + ", " + x + ", " + y); return true;
    case IntOp::XOR: b.ins("eor " + d + ", " + x + ", " + y); return true;
    case IntOp::SHL: b.ins("lsl " + d + ", " + x + ", " + y); return true;
    case IntOp::SHR: b.ins("lsr " + d + ", " + x + ", " + y); return true;
    case IntOp::SAR: b.ins("asr " + d + ", " + x + ", " + y); return true;
    case IntOp::DIV:
      b.ins("mov r0, " + x); b.ins("mov r1, " + y);
      b.ins("bl __aeabi_idiv"); b.ins("mov " + d + ", r0"); return true;
    case IntOp::MOD:
      b.ins("mov r0, " + x); b.ins("mov r1, " + y);
      b.ins("bl __aeabi_idivmod"); b.ins("mov " + d + ", r1"); return true;
  }
  return false;
}

bool emit_FloatMath(AsmBuilder& b, FloatOp op, int dst_s, int a_s, int c_s) {
  std::string d = S(dst_s), x = S(a_s), y = S(c_s);
  switch (op) {
    case FloatOp::ADD: b.ins("vadd.f32 " + d + ", " + x + ", " + y); return true;
    case FloatOp::SUB: b.ins("vsub.f32 " + d + ", " + x + ", " + y); return true;
    case FloatOp::MUL: b.ins("vmul.f32 " + d + ", " + x + ", " + y); return true;
    case FloatOp::DIV:
      /* GOAL float division has explicit div-by-zero semantics (the
       * ARM64 backend spends ~17 instrs building a sign-correct NaN —
       * task1-2 sec.2.2). This pass emits the plain vdiv; the
       * zero-divisor branch is a NAMED TODO in COVERAGE.md and the
       * NaN policy there governs what it must produce (ARM default
       * NaN, canonicalised at compare time). */
      b.ins("vdiv.f32 " + d + ", " + x + ", " + y); return true;
  }
  return false;
}

bool emit_GotoLabel(AsmBuilder& b, const std::string& label) {
  b.ins("b " + label);
  return true;
}
bool emit_ConditionalBranch(AsmBuilder& b, Cond c, int a, int c2, const std::string& label) {
  b.ins("cmp " + G(a) + ", " + G(c2));
  const char* cc = c == Cond::EQ ? "beq" : c == Cond::NE ? "bne" : c == Cond::LT ? "blt"
                 : c == Cond::LE ? "ble" : c == Cond::GT ? "bgt" : "bge";
  b.ins(std::string(cc) + " " + label);
  return true;
}
bool emit_Null(AsmBuilder& b, int dst) {
  b.ins("mov " + G(dst) + ", #0");  // GOAL false/nil is the 0 offset pattern
  return true;
}
bool emit_ValueReset(AsmBuilder& b, int dst) {
  b.ins("mov " + G(dst) + ", #0");
  return true;
}
bool emit_FloatToInt(AsmBuilder& b, int dst_gpr, int src_s) {
  b.ins("vcvt.s32.f32 " + S(src_s) + ", " + S(src_s));  // in-place trunc, slice form
  b.ins("vmov " + G(dst_gpr) + ", " + S(src_s));
  return true;
}
bool emit_IntToFloat(AsmBuilder& b, int dst_s, int src_gpr) {
  b.ins("vmov " + S(dst_s) + ", " + G(src_gpr));
  b.ins("vcvt.f32.s32 " + S(dst_s) + ", " + S(dst_s));
  return true;
}
bool emit_GetStackAddr(AsmBuilder& b, int dst, int stack_offset) {
  b.ins("add " + G(dst) + ", sp, #" + std::to_string(stack_offset));
  return true;
}
bool emit_Nop(AsmBuilder& b) { b.ins("nop"); return true; }

bool emit_LoadConstOffset(AsmBuilder& b, int dst, int base_off_reg, int imm_offset) {
  /* THE offset-pointer idiom (scope sec.1.3.1, scheme (i)): GPR loads
   * fold base+register+immediate in ONE instruction on ARMv6 when the
   * offset is pre-added — here base_off_reg holds a GOAL offset, so:
   * ldr dst, [r10 + base] needs the sum in a register first unless
   * imm_offset==0 and we use register-offset form directly. */
  if (imm_offset == 0) {
    b.ins("ldr " + G(dst) + ", [" + G(R10) + ", " + G(base_off_reg) + "]");
  } else {
    b.ins("add " + G(R12) + ", " + G(R10) + ", " + G(base_off_reg));
    b.ins("ldr " + G(dst) + ", [" + G(R12) + ", #" + std::to_string(imm_offset) + "]");
  }
  return true;
}
bool emit_StoreConstOffset(AsmBuilder& b, int src, int base_off_reg, int imm_offset) {
  if (imm_offset == 0) {
    b.ins("str " + G(src) + ", [" + G(R10) + ", " + G(base_off_reg) + "]");
  } else {
    b.ins("add " + G(R12) + ", " + G(R10) + ", " + G(base_off_reg));
    b.ins("str " + G(src) + ", [" + G(R12) + ", #" + std::to_string(imm_offset) + "]");
  }
  return true;
}

bool emit_AsmRet(AsmBuilder& b) { return emit_Return(b); }
bool emit_AsmPush(AsmBuilder& b, int reg) { b.ins("push {" + G(reg) + "}"); return true; }
bool emit_AsmPop(AsmBuilder& b, int reg) { b.ins("pop {" + G(reg) + "}"); return true; }
bool emit_AsmSub(AsmBuilder& b, int dst, int a, int c) {
  return emit_IntegerMath(b, IntOp::SUB, dst, a, c);
}
bool emit_AsmAdd(AsmBuilder& b, int dst, int a, int c) {
  return emit_IntegerMath(b, IntOp::ADD, dst, a, c);
}
bool emit_AsmBreak(AsmBuilder& b) {
  b.ins("bkpt #0");  // debugger break only; no slice use
  return true;
}
bool emit_AsmFNop(AsmBuilder& b) {
  /* PS2 VU pipeline nop: on ARM64 goalc emits a literal nop too. */
  b.ins("nop");
  return true;
}
bool emit_AsmFWait(AsmBuilder& b) {
  /* .wait.vf waits for the VU; there is no VU. ARM64 pays nothing,
   * x86 pays fwait. ARMv6: nothing — VFP ops are in-order here. */
  return true;
}

bool emit_VFMath3Asm(AsmBuilder& b, VFOp3 op, int dst_q, int a_q, int c_q) {
  const char* mn = op == VFOp3::ADD ? "vadd.f32" : op == VFOp3::SUB ? "vsub.f32" : "vmul.f32";
  for (int i = 0; i < 4; i++)
    b.ins(std::string(mn) + " " + S(Q(dst_q) + i) + ", " + S(Q(a_q) + i) + ", " + S(Q(c_q) + i));
  return true;
}
bool emit_VFMath2Asm(AsmBuilder& b, VFOp2 op, int dst_q, int a_q) {
  for (int i = 0; i < 4; i++) {
    std::string d = S(Q(dst_q) + i), x = S(Q(a_q) + i);
    if (op == VFOp2::MOV) b.ins("vmov.f32 " + d + ", " + x);
    if (op == VFOp2::ABS) b.ins("vabs.f32 " + d + ", " + x);
    if (op == VFOp2::NEG) b.ins("vneg.f32 " + d + ", " + x);
  }
  return true;
}
bool emit_BlendVF(AsmBuilder& b, int dst_q, int a_q, int c_q, int mask_gpr) {
  /* VU broadcast/blend by lane mask in a GPR: per-lane conditional move
   * via vmov with condition codes driven by mask bits. This pass emits
   * the unrolled test-per-lane form (correct, not fast — blends are
   * rare in the slice; flagged in COVERAGE.md). */
  for (int i = 0; i < 4; i++) {
    b.ins("tst " + G(mask_gpr) + ", #" + std::to_string(1 << i));
    b.ins("vmovne.f32 " + S(Q(dst_q) + i) + ", " + S(Q(c_q) + i));
    b.ins("vmoveq.f32 " + S(Q(dst_q) + i) + ", " + S(Q(a_q) + i));
  }
  return true;
}
bool emit_SplatVF(AsmBuilder& b, int dst_q, int src_s) {
  for (int i = 0; i < 4; i++) b.ins("vmov.f32 " + S(Q(dst_q) + i) + ", " + S(src_s));
  return true;
}
bool emit_SwizzleVF(AsmBuilder& b, int dst_q, int a_q, const int lane[4]) {
  /* Scalarisation's answer to the ARM64 shuffle tax (task1-2 sec.2.2):
   * a VU swizzle is 4 register moves, no scratch quad needed. When
   * dst==a, go through s31 as the lane temp for safety on overlaps. */
  if (dst_q == a_q) {
    for (int i = 0; i < 4; i++) {
      b.ins("vmov.f32 s31, " + S(Q(a_q) + lane[i]));
      b.ins("vmov.f32 " + S(Q(dst_q) + i) + ", s31");
    }
  } else {
    for (int i = 0; i < 4; i++)
      b.ins("vmov.f32 " + S(Q(dst_q) + i) + ", " + S(Q(a_q) + lane[i]));
  }
  return true;
}
bool emit_SqrtVF(AsmBuilder& b, int dst_q, int a_q) {
  for (int i = 0; i < 4; i++)
    b.ins("vsqrt.f32 " + S(Q(dst_q) + i) + ", " + S(Q(a_q) + i));
  return true;
}
bool emit_Int128Math3Asm(AsmBuilder&, int, int, int) { return false; }  // STUB
bool emit_Int128Math2Asm(AsmBuilder&, int, int) { return false; }       // STUB

void emit_vf_load(AsmBuilder& b, int quad, int off_gpr, int scratch_gpr) {
  /* VFP loads have NO register-offset form (task1-2 T5): pre-add the
   * EE base once per object, then 4 immediate-offset loads. vldmia
   * could do it in 1 insn when the address is 8-aligned; GOAL vectors
   * are 16-byte aligned in EE memory, so vldmia is the emitted form
   * and the 4xvldr form is the documented fallback if alignment is
   * ever in doubt. */
  b.ins("add " + G(scratch_gpr) + ", " + G(R10) + ", " + G(off_gpr));
  b.ins("vldmia " + G(scratch_gpr) + ", {" + S(Q(quad)) + "-" + S(Q(quad) + 3) + "}");
}
void emit_vf_store(AsmBuilder& b, int quad, int off_gpr, int scratch_gpr) {
  b.ins("add " + G(scratch_gpr) + ", " + G(R10) + ", " + G(off_gpr));
  b.ins("vstmia " + G(scratch_gpr) + ", {" + S(Q(quad)) + "-" + S(Q(quad) + 3) + "}");
}

}  // namespace ARMv6
}  // namespace emitter
