"""Add front-end context and explicit static base to a private compiler copy."""
from argparse import ArgumentParser
from pathlib import Path

SEED = "g_armv6_symbol_seed"
BASE = "g_armv6_image_base"
CONTEXT = """    // The context is type/symbol information only: its machine code or
    // statics must not be emitted into the already installed slice.
    if (const char* context_path = std::getenv("GOALC_ARMV6_FRONTEND_CONTEXT")) {
      goos::Object code = goos.reader.read_from_string(read_file_text(context_path), true);
      compiler.compile_object_file("appendix-context", code, true);
    }

"""
OPTIONS = """    if (const char* p = std::getenv("GOALC_ARMV6_APPENDIX_BASE")) {
      size_t count = 0;
      unsigned long n = std::stoul(p, &count, 0);
      if (!std::getenv("GOALC_ARMV6_FRONTEND_CONTEXT") || p[count] ||
          n < 0xc000ul || n >= 0x100000ul || (n & 15ul)) {
        throw std::runtime_error("invalid 16-byte aligned ARMv6 appendix static base");
      }
      emitter::g_armv6_image_base = static_cast<int>(n);
    }
"""
BOUNDS = """    if (std::getenv("GOALC_ARMV6_APPENDIX_BASE") &&
        out.statics.image.size() > size_t(0x100000 - emitter::g_armv6_image_base)) {
      throw std::runtime_error("appendix statics overlap the existing EE type region");
    }
"""

def patch(root):
    edits={
        "goalc/emitter/IGenARMv6Text.h":[(f"extern std::vector<std::string> {SEED};",
            f"extern std::vector<std::string> {SEED};\nextern int {BASE};",1)],
        "goalc/emitter/IGenARMv6Text.cpp":[(f"std::vector<std::string> {SEED};",
            f"std::vector<std::string> {SEED};\nint {BASE} = 0xc000;",1)],
        "goalc/compiler/CodeGenerator_armv6.cpp":[("constexpr int kStaticOff = 0xC000;\n","",1),
            ("u32(kStaticOff + dest_place->image_offset","u32("+BASE+" + dest_place->image_offset",1)],
        "goalc/compiler/IR_armv6.cpp":[("0xC000 + place->image_offset","emitter::"+BASE+" + place->image_offset",3)],
        "goalc/armv6_slice_main.cpp":[('    if (!seed_path.empty()) {',OPTIONS+'    if (!seed_path.empty()) {',1),
            ('    // the corpus: front-end, register allocation, ARMv6 codegen',CONTEXT+'    // the corpus: front-end, register allocation, ARMv6 codegen',1),
            ('    // ---- slice file ----',BOUNDS+'\n    // ---- slice file ----',1)],
    }
    changed={}
    for loc,points in edits.items():
        p=root/loc
        if p.is_symlink() or any(a.is_symlink() for a in p.parents):
            raise ValueError(f"refusing symbolic source file {loc}")
        s=p.read_text()
        for before,after,want in points:
            if s.count(before)!=want:
                raise ValueError(f"unexpected upstream source anchor in {loc}: {before!r}")
            s=s.replace(before,after)
        changed[p]=s
    for p,s in changed.items():
        p.write_text(s)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("private_compiler_copy",type=Path)
    patch(p.parse_args().private_compiler_copy)
