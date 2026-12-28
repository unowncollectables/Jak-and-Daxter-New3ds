/* What OpenGOAL's jak1 mips2c functions take from the PC kernel's
 * kscheme.h, for the 3DS port: symbol lookup by name. The port's own
 * kernel (gk-lite) answers it; see mips2c_gk.cpp. Placed ahead of the
 * jak-project checkout on the include path so the PC kernel (threads,
 * listener, boot) is never pulled in. */
#pragma once
#include "common/common_types.h"
namespace jak1 {
struct GkSymRef {
  void* host;          /* the symbol's value cell in the port's game memory */
  void* c() const { return host; }
  template <typename T>
  struct As {
    T* host;
    T* c() const { return host; }
  };
  template <typename T>
  As<T> cast() const { return {(T*)host}; }
};
GkSymRef intern_from_c(const char* name);
}  // namespace jak1
