/*!
 * @file armv6_level_main.cpp
 * goalc-armv6-level: compiles each level source file of the game into one
 * relocatable ARMv6 object, as the PS2 build made one code object per file.
 *
 *   goalc-armv6-level --context <corpus.gc> --list <objects.txt> --out <dir>
 *                     [--all-types <all-types.gc>]
 *
 * The context (the engine, as the port's slice was built from) is compiled by
 * the front end only: types, macros, constants and externs, no code. Each line
 * of the list is "<object name> <path of the .gc file>", in dependency order.
 * For each it writes <name>.s (symbol offsets undefined, statics addressed
 * from gk_module_image) and <name>.meta:
 *   sym <mangled> <name>             every symbol the code or statics name
 *   type <name> <parent> <size> <heap-base> <methods>    in definition order
 *   use <same fields>                engine types the file names
 *   fix <word> <kind> <target>       words of the static image to fill
 *   top <label>                      the file's top level
 *   wide                             compiled with GOALC_WIDE_ARGS set
 * tools/level-code/pack.py turns the assembled objects into modules.
 */
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

#include "common/type_system/TypeSystem.h"
#include "common/util/FileUtil.h"

#include "goalc/compiler/Compiler.h"

#include "fmt/format.h"

static std::string slurp(const std::string& path) {
  std::ifstream f(path, std::ios::binary);
  if (!f) throw std::runtime_error("cannot open file: " + path);
  std::stringstream ss;
  ss << f.rdbuf();
  return ss.str();
}

// kernel primitives the context names but does not declare (armv6_slice_main.cpp)
static const char* kPrelude = R"GOAL(
(in-package goal)
(define-extern gk-catch-begin (function int int))
(define-extern gk-catch-end (function int int))
(define-extern gk-catch-depth (function int))
(define-extern gk-throw2 (function int int int))
(define-extern gk-format (function object object object object uint))
(define-extern gk-kmalloc (function int uint))
(define-extern gk-kfree (function uint uint))
(define-extern gk-pool-free (function uint uint))
(define-extern gk-new (function int int uint))
(defmacro symbol-cell (sym) `',sym)
)GOAL";

int main(int argc, char** argv) {
  std::string context, list, out_dir, all_types = "decompiler/config/jak1/all-types.gc";
  for (int i = 1; i + 1 < argc; i += 2) {
    std::string a = argv[i];
    if (a == "--context") context = argv[i + 1];
    else if (a == "--list") list = argv[i + 1];
    else if (a == "--out") out_dir = argv[i + 1];
    else if (a == "--all-types") all_types = argv[i + 1];
    else { std::cerr << "unknown argument " << a << "\n"; return 2; }
  }
  if (context.empty() || list.empty() || out_dir.empty()) {
    std::cerr << "usage: goalc-armv6-level --context C --list L --out DIR\n";
    return 2;
  }
  if (!file_util::setup_project_path(std::nullopt, true)) return 1;
  int bad = 0, good = 0;
  try {
    Compiler compiler(GameVersion::Jak1, emitter::InstructionSet::ARMV6);
    auto& reader = compiler.get_goos().reader;
    compiler.compile_object_file("all-types", reader.read_from_string(slurp(all_types), true), true);
    compiler.compile_object_file("gk-prelude", reader.read_from_string(kPrelude, true), true);
    compiler.compile_object_file("context", reader.read_from_string(slurp(context), true), true);
    emitter::g_armv6_module_mode = true;
    std::istringstream ls(slurp(list));
    std::string name, path;
    while (ls >> name >> path) {
      try {
        compiler.armv6_deftypes.clear();
        auto* env = compiler.compile_object_file(name, reader.read_from_string(slurp(path), true), true);
        compiler.color_and_codegen_object_file(env);
        const auto& o = compiler.last_armv6_output();
        std::string meta;
        if (getenv("GOALC_WIDE_ARGS")) meta += "wide\n";
        for (auto& s : o.symbols)
          meta += fmt::format("sym {} {}\n", emitter::IGenARMv6Text::sym_equate_name(s), s);
        auto& ts = compiler.type_system();
        std::set<std::string> seen;
        for (auto& t : compiler.armv6_deftypes) {
          if (!seen.insert(t).second) continue;
          Type* ty = ts.lookup_type(t);
          meta += fmt::format("type {} {} {} {} {}\n", t, ty->get_parent(), ty->get_size_in_memory(),
                              ty->heap_base(), ts.get_next_method_id(ty));
        }
        // engine types the file only uses: a few have no row in the port's own
        // type table because nothing in the engine names them
        std::set<std::string> used;
        for (auto& f : o.statics.fixups)
          if (f.kind == 3) used.insert(f.target);
        used.insert(o.symbols.begin(), o.symbols.end());
        for (auto& t : used) {
          Type* ty = seen.count(t) ? nullptr : ts.lookup_type_no_throw(t);
          if (!ty || dynamic_cast<NullType*>(ty) || ty->get_parent().empty()) continue;
          int size = 0;
          try { size = ty->get_size_in_memory(); } catch (std::exception&) {}
          meta += fmt::format("use {} {} {} {} {}\n", t, ty->get_parent(), size, ty->heap_base(),
                              ts.get_next_method_id(ty));
        }
        for (auto& f : o.statics.fixups) {
          std::string target = f.kind == 2 ? emitter::IGenARMv6Text::func_label(f.target) : f.target;
          meta += fmt::format("fix {} {} {}\n", f.word, f.kind, target);
        }
        meta += fmt::format("top {}\n", emitter::IGenARMv6Text::func_label("top-level"));
        std::ofstream(out_dir + "/" + name + ".s", std::ios::binary) << o.asm_text;
        std::ofstream(out_dir + "/" + name + ".meta", std::ios::binary) << meta;
        good++;
      } catch (std::exception& e) {
        bad++;
        std::cout << "LEVEL-OBJECT FAILED " << name << ": " << e.what() << std::endl;
      }
    }
  } catch (std::exception& e) {
    std::cerr << "goalc-armv6-level: error: " << e.what() << "\n";
    return 1;
  }
  std::cout << "goalc-armv6-level: " << good << " objects, " << bad << " failed\n";
  return bad ? 1 : 0;
}
