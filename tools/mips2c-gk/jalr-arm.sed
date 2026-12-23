# Adds the port's 32-bit ARM case to mips2c's ExecutionContext::jalr in a
# build copy of mips2c_private.h (the checkout itself is not changed): a
# declaration after the include guard, and the call right after jalr's
# aarch64 case.
/^#pragma once$/a\
extern "C" unsigned long long gk_m2c_call_goal8(unsigned fn, const unsigned long long* args, unsigned pp, unsigned st);\
extern "C" void gk_m2c_misaligned(unsigned addr, void* from);
/gprs\[s7\]\.du64\[0\], g_ee_main_mem, g_ee_main_mem_exec);$/a\
#elif defined(__arm__) && defined(GK_MIPS2C)\
    gprs[v0].du64[0] = gk_m2c_call_goal8(addr, args, gprs[s6].du32[0], gprs[s7].du32[0]);
# lqc2/sqc2 to an address off a quadword: logged with the caller (the
# kernel and the stack keep game structures 16-byte aligned, as the PS2
# does, so any left is a port bug to find), then done at that address as
# OpenGOAL's own lqc2/sqc2 do once past their check.
s|^\( *\)ASSERT(((gpr_src(gpr).du32\[0\] + offset) \& 0xf) == 0);$|\1if ((gpr_src(gpr).du32[0] + offset) \& 0xf) gk_m2c_misaligned(gpr_src(gpr).du32[0] + offset, __builtin_return_address(0));|
s|^\( *\)ASSERT(((gpr_addr(addr) + offset) \& 0xf) == 0);$|\1if ((gpr_addr(addr) + offset) \& 0xf) gk_m2c_misaligned(gpr_addr(addr) + offset, __builtin_return_address(0));|
