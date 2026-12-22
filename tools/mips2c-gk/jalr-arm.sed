# Adds the port's 32-bit ARM case to mips2c's ExecutionContext::jalr in a
# build copy of mips2c_private.h (the checkout itself is not changed): a
# declaration after the include guard, and the call right after jalr's
# aarch64 case.
/^#pragma once$/a\
extern "C" unsigned long long gk_m2c_call_goal8(unsigned fn, const unsigned long long* args, unsigned pp, unsigned st);
/gprs\[s7\]\.du64\[0\], g_ee_main_mem, g_ee_main_mem_exec);$/a\
#elif defined(__arm__) && defined(GK_MIPS2C)\
    gprs[v0].du64[0] = gk_m2c_call_goal8(addr, args, gprs[s6].du32[0], gprs[s7].du32[0]);
