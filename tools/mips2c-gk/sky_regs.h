// The sky functions share the PS2's vector registers: init-sky-regs sets most
// of them, set-sky-vf27 one more, set-tex-offset only vf24, and each leaves
// the others as they were. OpenGOAL keeps them in sky_regs_vfs, but its
// init-sky-regs and set-tex-offset save every register of their own context
// there, and the port's contexts start cleared. So the camera's matrix was
// zero by the time the clouds were drawn. These two start from the saved
// registers, as on the PS2.
#pragma once
namespace Mips2C::jak1 {
extern ExecutionContext sky_regs_vfs;
namespace init_sky_regs { u64 execute(void* ctxt); }
namespace set_tex_offset { u64 execute(void* ctxt); }
}  // namespace Mips2C::jak1
static inline void gk_sky_regs_enter(u64 (*exec)(void*), Mips2C::ExecutionContext* c) {
  if (exec == Mips2C::jak1::init_sky_regs::execute || exec == Mips2C::jak1::set_tex_offset::execute)
    c->copy_vfs_from_other(&Mips2C::jak1::sky_regs_vfs);
}
