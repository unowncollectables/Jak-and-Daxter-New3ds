// The port's stand-in for OpenGOAL's OceanTexture class, written for the
// port: what OpenGOAL's own OceanTexture_PC.cpp (the ocean texture VU1
// program, translated; copied from the pinned checkout into the build
// folder at build time, never into the repo) needs to compile and run.
//
// check.sh copies OceanTexture_PC.cpp next to this header, so that its
// #include "OceanTexture.h" finds this one. The members the translation
// uses have the same names and types as OpenGOAL's. The OpenGL parts of
// that file (init_pc's buffers, flush) compile against the no-op stand-ins
// below and draw nothing: the port never calls flush. ocean_tex_gk.cpp
// drives the program from the port's VU1 model and takes its vertices.
#pragma once

#include <utility>
#include <vector>

#include "common/common_types.h"
#include "common/dma/gs.h"
#include "common/math/Vector.h"
#include "common/util/Assert.h"
#include "game/common/vu.h"

namespace gk_ocean_gl {
// OpenGL as the translation's file names it, doing nothing.
using GLuint = unsigned;
using GLint = int;
enum : unsigned {
  GL_ARRAY_BUFFER = 1, GL_ELEMENT_ARRAY_BUFFER, GL_DYNAMIC_DRAW, GL_STATIC_DRAW, GL_FLOAT,
  GL_UNSIGNED_BYTE, GL_UNSIGNED_INT, GL_TEXTURE0, GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
  GL_TEXTURE_MAG_FILTER, GL_LINEAR, GL_LINEAR_MIPMAP_LINEAR, GL_DEPTH_TEST, GL_BLEND,
  GL_PRIMITIVE_RESTART, GL_TRIANGLE_STRIP
};
enum : unsigned char { GL_FALSE = 0, GL_TRUE = 1 };
inline void glGenVertexArrays(int, GLuint* p) { *p = 0; }
inline void glBindVertexArray(GLuint) {}
inline void glGenBuffers(int, GLuint* p) { *p = 0; }
inline void glBindBuffer(unsigned, GLuint) {}
inline void glBufferData(unsigned, unsigned long, const void*, unsigned) {}
inline void glEnableVertexAttribArray(unsigned) {}
inline void glVertexAttribPointer(unsigned, int, unsigned, unsigned char, int, const void*) {}
inline void glActiveTexture(unsigned) {}
inline void glBindTexture(unsigned, GLuint) {}
inline void glTexParameteri(unsigned, unsigned, unsigned) {}
inline void glUniform1i(GLint, int) {}
inline GLint glGetUniformLocation(GLuint, const char*) { return 0; }
inline void glDisable(unsigned) {}
inline void glEnable(unsigned) {}
inline void glPrimitiveRestartIndex(unsigned) {}
inline void glDrawElements(unsigned, unsigned long, unsigned, const void*) {}

// The renderer state flush takes; never constructed.
struct Shader {
  void activate() {}
  GLuint id() const { return 0; }
};
enum class ShaderId { OCEAN_TEXTURE };
struct ShaderTable {
  Shader s;
  Shader& operator[](ShaderId) { return s; }
};
struct TexturePool {
  const GLuint* lookup(u32) { return nullptr; }
  const GLuint* get_placeholder_texture() { return nullptr; }
};
struct SharedRenderState {
  ShaderTable shaders;
  TexturePool* texture_pool = nullptr;
};
struct ScopedProfilerNode {
  void add_draw_call() {}
  void add_tri(int) {}
};
}  // namespace gk_ocean_gl
using namespace gk_ocean_gl;

class OceanTexture {
 public:
  OceanTexture() {
    m_dbuf_x = m_dbuf_a;
    m_dbuf_y = m_dbuf_b;
    m_tbuf_x = m_tbuf_a;
    m_tbuf_y = m_tbuf_b;
    init_pc();
  }

 private:
  friend struct OceanTextureDriver;  // tools/mips2c-gk/ocean_tex_gk.cpp
  void run_L1_PC();
  void run_L2_PC();
  void run_L3_PC();
  void run_L5_PC();
  void xgkick_PC(Vf* src);

  void run_L1_PC_jak2();
  void run_L2_PC_jak2();
  void run_L3_PC_jak2();

  void setup_renderer();
  void flush(SharedRenderState* render_state, ScopedProfilerNode& prof);

  void init_pc();
  void destroy_pc();

  struct OceanTextureConstants {
    u8 giftag[16];                   // 985
    math::Vector<u32, 4> buffers;    // 986
    math::Vector<u32, 4> dests;      // 987
    math::Vector4f start;            // 988
    math::Vector4f offsets;          // 989
    math::Vector4f constants;        // 990
    math::Vector4f cam_nrm;          // 991
  } m_texture_constants;
  static_assert(sizeof(OceanTextureConstants) == 112);

  AdGifData m_envmap_adgif;

  Vf m_texture_vertices_a[192];
  Vf m_texture_vertices_b[192];

  static constexpr int DBUF_SIZE = 99;
  Vf m_dbuf_a[DBUF_SIZE];
  Vf m_dbuf_b[DBUF_SIZE];
  Vf* m_dbuf_x;
  Vf* m_dbuf_y;

  static constexpr int TBUF_SIZE = 199;
  Vf m_tbuf_a[TBUF_SIZE];
  Vf m_tbuf_b[TBUF_SIZE];
  Vf* m_tbuf_x;
  Vf* m_tbuf_y;

  Vf* m_texture_vertices_loading = nullptr;
  Vf* m_texture_vertices_drawing = nullptr;

  Vf* swap_vu_upload_buffers() {
    std::swap(m_texture_vertices_drawing, m_texture_vertices_loading);
    return m_texture_vertices_drawing;
  }
  void swap_dbuf() { std::swap(m_dbuf_x, m_dbuf_y); }
  void swap_tbuf() { std::swap(m_tbuf_x, m_tbuf_y); }
  Vf* get_dbuf() { return m_dbuf_x; }
  Vf* get_dbuf_other() { return m_dbuf_y; }
  Vf* get_tbuf() { return m_tbuf_x; }

  struct {
    Vf startx;
    Vf* dbuf_read_a;
    Vf* dbuf_read_b;
    Vf* in_ptr;
    Vf* dbuf_write;
    Vf* dbuf_write_base;
    Vf* tptr;
    Vf* tbase;
  } vu;

  static constexpr u32 NUM_STRIPS = 32;
  static constexpr u32 NUM_VERTS_PER_STRIP = 66;
  static constexpr u32 NUM_VERTS = NUM_STRIPS * NUM_VERTS_PER_STRIP;

  struct Vertex {
    float s, t;
    math::Vector<u8, 4> rgba;
    u32 pad;
  };
  static_assert(sizeof(Vertex) == 16);
  struct {
    std::vector<math::Vector2f> vertex_positions;
    std::vector<Vertex> vertex_dynamic;
    std::vector<u32> index_buffer;
    u32 vtx_idx = 0;
    GLuint vao, static_vertex_buffer, dynamic_vertex_buffer, gl_index_buffer;
  } m_pc;

  enum TexVu1Data { BUF0 = 384, BUF1 = 583, DEST0 = 782, DEST1 = 881, CONSTANTS = 985 };
  enum TexVu1Prog { START = 0, REST = 2, DONE = 4 };
};
