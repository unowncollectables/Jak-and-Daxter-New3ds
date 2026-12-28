// For joint_test.c: OpenGOAL's own cspace<-parented-transformq-joint!
// (joint.cpp, built from the checkout) run on the test's memory block.
#include "game/mips2c/mips2c_private.h"
u8* g_ee_main_mem;
u8* g_ee_main_mem_exec;
namespace Mips2C {
LinkedFunctionTable gLinkedFunctionTable;
void LinkedFunctionTable::reg(const std::string&, u64 (*)(void*), u32) {}
u32 LinkedFunctionTable::get(const std::string&) { return 0; }
}  // namespace Mips2C
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const char*) { __builtin_trap(); }
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const std::string_view&) {
  __builtin_trap();
}
namespace Mips2C::jak1::cspace_parented_transformq_joint {
u64 execute(void* ctxt);
}
extern "C" void joint_ref_cspace(uint8_t* ee, uint32_t cs, uint32_t tq) {
  g_ee_main_mem = ee;
  alignas(16) static Mips2C::ExecutionContext c;
  memset(&c, 0, sizeof c);
  c.gprs[4].du64[0] = cs;  // a0
  c.gprs[5].du64[0] = tq;  // a1
  Mips2C::jak1::cspace_parented_transformq_joint::execute(&c);
}
