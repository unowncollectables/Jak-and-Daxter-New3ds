/* IGenARMv6.h — ARMv6 (ARM11/VFPv2) emitter skeleton for goalc, modelled
 * on goalc/emitter/IGenARM64.h. Where the ARM64 backend emits binary
 * InstructionARM64 encodings for goalc's object writer, this skeleton
 * emits GNU assembly TEXT, because goalc's object-file writer only
 * knows x86/ARM64 link kinds (common/link_types.h has no ARMv6 kinds).
 * The .s output is assembled with devkitARM's arm-none-eabi-as — see
 * COVERAGE.md. When/if ARMv6 link kinds are added upstream-style, these
 * lowerings port 1:1 to encodings; the instruction SELECTION is the
 * backend, the text is just its current serialisation.
 *
 * Operand model (deliberately tiny, mirrors the IR's needs):
 *   Gpr  — a physical ARM GPR from armv6_regfile.h (holds GOAL 32-bit
 *          values, GOAL offsets, and float BIT PATTERNS; GOAL returns
 *          floats in GPRs, exactly as x86/ARM64 goalc do).
 *   SReg — a VFP single register (scalar float class).
 *   VfQ  — a GOAL vf register: 4 consecutive SRegs (scalarised).
 * GOAL pointers in GPRs are 32-bit OFFSETS into EE memory; the host
 * address is [r10 + offset] for GPR loads, and (VFP loads have no
 * register-offset form on ARMv6 — Round 2 task1-2 T5) r10 must be
 * pre-added into a scratch GPR for VFP loads/stores.
 */
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "armv6_regfile.h"

namespace emitter {
namespace ARMv6 {

struct AsmBuilder {
  std::vector<std::string> lines;
  int label_counter = 0;
  void raw(const std::string& s) { lines.push_back(s); }
  void ins(const std::string& s) { lines.push_back("\t" + s); }
  std::string fresh_label(const char* base) {
    return std::string(".L") + base + std::to_string(label_counter++);
  }
  std::string text() const {
    std::string out;
    for (auto& l : lines) out += l + "\n";
    return out;
  }
};

std::string gpr_name(int r);   // "r0".."r12","sp","lr","pc"
std::string sreg_name(int s);  // "s0".."s31"

/* ---- IR-op lowerings. One function per IR class in goalc/compiler/IR.h.
 * Each appends assembly to `b`. Return value: false = stubbed/blocked
 * (nothing emitted); the coverage table in COVERAGE.md is generated from
 * exactly these return values at the call sites in the test driver. */
bool emit_Return(AsmBuilder& b);
bool emit_LoadConstant64(AsmBuilder& b, int dst, uint64_t val);
bool emit_LoadSymbolPointer(AsmBuilder& b, int dst, int sym_offset);
bool emit_SetSymbolValue(AsmBuilder& b, int sym_offset, int src);
bool emit_GetSymbolValue(AsmBuilder& b, int dst, int sym_offset);
bool emit_RegSet(AsmBuilder& b, int dst, int src);
bool emit_FunctionCall(AsmBuilder& b, int func_reg);  // GOAL convention call via reg
bool emit_RegValAddr(AsmBuilder& b, int dst, int src);
bool emit_StaticVarAddr(AsmBuilder& b, int dst, int static_offset);
bool emit_StaticVarLoad(AsmBuilder& b, int dst, int static_offset);
bool emit_FunctionAddr(AsmBuilder& b, int dst, int func_offset);
enum class IntOp { ADD, SUB, MUL, DIV, MOD, AND, OR, XOR, SHL, SHR, SAR };
bool emit_IntegerMath(AsmBuilder& b, IntOp op, int dst, int a, int c);
enum class FloatOp { ADD, SUB, MUL, DIV };
bool emit_FloatMath(AsmBuilder& b, FloatOp op, int dst_s, int a_s, int c_s);
bool emit_GotoLabel(AsmBuilder& b, const std::string& label);
enum class Cond { EQ, NE, LT, LE, GT, GE };  // signed, GOAL integer compares
bool emit_ConditionalBranch(AsmBuilder& b, Cond c, int a, int c2, const std::string& label);
bool emit_Null(AsmBuilder& b, int dst);
bool emit_ValueReset(AsmBuilder& b, int dst);
bool emit_FloatToInt(AsmBuilder& b, int dst_gpr, int src_s);
bool emit_IntToFloat(AsmBuilder& b, int dst_s, int src_gpr);
bool emit_GetStackAddr(AsmBuilder& b, int dst, int stack_offset);
bool emit_Nop(AsmBuilder& b);
bool emit_LoadConstOffset(AsmBuilder& b, int dst, int base_off_reg, int imm_offset);
bool emit_StoreConstOffset(AsmBuilder& b, int src, int base_off_reg, int imm_offset);
bool emit_AsmRet(AsmBuilder& b);
bool emit_AsmPush(AsmBuilder& b, int reg);
bool emit_AsmPop(AsmBuilder& b, int reg);
bool emit_AsmSub(AsmBuilder& b, int dst, int a, int c);
bool emit_AsmAdd(AsmBuilder& b, int dst, int a, int c);
bool emit_AsmBreak(AsmBuilder& b);
bool emit_AsmFNop(AsmBuilder& b);
bool emit_AsmFWait(AsmBuilder& b);
bool emit_GetSymbolValueAsm(AsmBuilder& b, int dst, int sym_offset);
bool emit_JumpReg(AsmBuilder& b, int reg);
bool emit_RegSetAsm(AsmBuilder& b, int dst, int src);
/* VF class: dst/a/c are vf quads (0..7). Scalarised: 4 VFP ops each. */
enum class VFOp3 { ADD, SUB, MUL };  // .add.vf/.sub.vf/.mul.vf shapes
bool emit_VFMath3Asm(AsmBuilder& b, VFOp3 op, int dst_q, int a_q, int c_q);
enum class VFOp2 { MOV, ABS, NEG };
bool emit_VFMath2Asm(AsmBuilder& b, VFOp2 op, int dst_q, int a_q);
bool emit_BlendVF(AsmBuilder& b, int dst_q, int a_q, int c_q, int mask_gpr);
bool emit_SplatVF(AsmBuilder& b, int dst_q, int src_s);
bool emit_SwizzleVF(AsmBuilder& b, int dst_q, int a_q, const int lane[4]);
bool emit_SqrtVF(AsmBuilder& b, int dst_q, int a_q);
/* 128-bit int math: GOAL's .paddw/.psubw-style ops over GPR pairs.
 * STUBBED in this pass — see COVERAGE.md (not used by the math slice). */
bool emit_Int128Math3Asm(AsmBuilder& b, int dst_pair, int a_pair, int c_pair);
bool emit_Int128Math2Asm(AsmBuilder& b, int dst_pair, int a_pair);

/* GOAL memory helpers used by the math-slice functions (not IR ops):
 * materialise host pointer for a GOAL offset in a GPR into scratch,
 * then VFP load/store a whole vf quad. */
void emit_vf_load(AsmBuilder& b, int quad, int off_gpr, int scratch_gpr);
void emit_vf_store(AsmBuilder& b, int quad, int off_gpr, int scratch_gpr);

}  // namespace ARMv6
}  // namespace emitter
