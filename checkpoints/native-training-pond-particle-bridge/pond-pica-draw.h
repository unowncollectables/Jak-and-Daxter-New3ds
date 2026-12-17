#ifndef GK_POND_PICA_DRAW_H
#define GK_POND_PICA_DRAW_H
#include <citro3d.h>
#include "pond-sprite-packet.h"

typedef struct {
  float xyz[3],uv[2],rgba[4];
} GkPondGpuVertex;

typedef struct {
  DVLB_s *shader;
  shaderProgram_s program;
  int projection_location,modelview_location;
  C3D_AttrInfo attrs;
  C3D_BufInfo buffers;
  GkPondGpuVertex *vertices;
  uint32_t capacity;
} GkPondPica;

bool pond_pica_init(GkPondPica *,const uint32_t *shader_binary,uint32_t shader_bytes,
                   uint32_t max_packets);
void pond_pica_release(GkPondPica *);
bool pond_pica_tail_draw(GkPondPica *,const C3D_Mtx *projection,const C3D_Mtx *modelview,
                          const GkPondSpritePacket *, uint32_t count,
                          C3D_Tex *const original_three[3],shaderProgram_s *restore_program);
#endif
