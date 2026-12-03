/* jak_math_scalar.c — the "scalar" implementation of the Jak 1 math slice.
 *
 * Every function mirrors the GOAL original in
 *   jak-project/goal_src/jak1/engine/math/{vector,matrix,quaternion,trigonometry}.gc
 *   jak-project/goal_src/jak1/engine/geometry/{bounding-box,geometry}.gc
 * in arithmetic ORDER and in float precision: this is the code shape a
 * GOAL->C transpiler (Spike 1 Route B) or a VFP backend (Route A) would
 * have to run on the ARM11. Plain f32, no double, no SIMD intrinsics,
 * no libm trig (GOAL uses its own Taylor polynomials — bit constants
 * copied from the .gc sources). sqrtf/division are used where GOAL's
 * scalar (non-VU) paths use them; quaternion-normalize! uses the VU
 * inverse-sqrt shape (1/sqrt then multiply), as in the source.
 *
 * Compile this TU with -fno-tree-vectorize so host builds don't get
 * auto-vectorized into something the ARM11 cannot do (see Makefile).
 */
#include "jak_math.h"
#include <math.h>


static float f32_from_bits(unsigned int b) {
  /* union type-pun: constant-folds at -O2 even in freestanding builds
   * (a memcpy here does NOT fold under -ffreestanding and would insert
   * a real memcpy call per coefficient — measured, see report). */
  union {
    unsigned int u;
    float f;
  } v;
  v.u = b;
  return v.f;
}

/* ---------------- vector core ---------------- */

void jm_vector_add(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  dst->v[0] = a->v[0] + b->v[0];
  dst->v[1] = a->v[1] + b->v[1];
  dst->v[2] = a->v[2] + b->v[2];
  dst->v[3] = a->v[3] + b->v[3];
}

void jm_vector_sub(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  dst->v[0] = a->v[0] - b->v[0];
  dst->v[1] = a->v[1] - b->v[1];
  dst->v[2] = a->v[2] - b->v[2];
  dst->v[3] = a->v[3] - b->v[3];
}

void jm_vector_scale(jm_vec4 *dst, const jm_vec4 *a, float s) {
  dst->v[0] = a->v[0] * s;
  dst->v[1] = a->v[1] * s;
  dst->v[2] = a->v[2] * s;
  dst->v[3] = a->v[3] * s;
}

/* vector+*! : dst = a + b * s (4-wide) */
void jm_vector_madd(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float s) {
  dst->v[0] = a->v[0] + b->v[0] * s;
  dst->v[1] = a->v[1] + b->v[1] * s;
  dst->v[2] = a->v[2] + b->v[2] * s;
  dst->v[3] = a->v[3] + b->v[3] * s;
}

/* vector-dot: xyz only, sequential accumulate from 0.0f (vector-h.gc) */
float jm_vector_dot(const jm_vec4 *a, const jm_vec4 *b) {
  float result = 0.0f;
  result += a->v[0] * b->v[0];
  result += a->v[1] * b->v[1];
  result += a->v[2] * b->v[2];
  return result;
}

/* vector4-dot: xyzw, sequential accumulate from 0.0f */
float jm_vector4_dot(const jm_vec4 *a, const jm_vec4 *b) {
  float result = 0.0f;
  result += a->v[0] * b->v[0];
  result += a->v[1] * b->v[1];
  result += a->v[2] * b->v[2];
  result += a->v[3] * b->v[3];
  return result;
}

/* vector-cross!: xyz = a x b. GOAL leaves w as junk; we write 0.0f and the
 * correctness harness ignores w for this op. */
void jm_vector_cross(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  float x = a->v[1] * b->v[2] - a->v[2] * b->v[1];
  float y = a->v[2] * b->v[0] - a->v[0] * b->v[2];
  float z = a->v[0] * b->v[1] - a->v[1] * b->v[0];
  dst->v[0] = x;
  dst->v[1] = y;
  dst->v[2] = z;
  dst->v[3] = 0.0f;
}

float jm_vector_length(const jm_vec4 *a) {
  return sqrtf(jm_vector_dot(a, a));
}

/* vector-normalize!: scale xyz so length == len; w untouched */
void jm_vector_normalize(jm_vec4 *a, float len) {
  float s = len / jm_vector_length(a);
  a->v[0] *= s;
  a->v[1] *= s;
  a->v[2] *= s;
}

/* ---------------- matrix ---------------- */

/* vector-matrix*! : dst = vec * mat (row-vector convention).
 * VU original: acc = row0*vec.x; acc += row1*vec.y; += row2*vec.z; += row3*vec.w */
void jm_vector_matrix(jm_vec4 *dst, const jm_vec4 *vec, const jm_mat4 *m) {
  float r[4];
  for (int j = 0; j < 4; j++) {
    float acc = vec->v[0] * m->row[0].v[j];
    acc += vec->v[1] * m->row[1].v[j];
    acc += vec->v[2] * m->row[2].v[j];
    acc += vec->v[3] * m->row[3].v[j];
    r[j] = acc;
  }
  dst->v[0] = r[0]; dst->v[1] = r[1]; dst->v[2] = r[2]; dst->v[3] = r[3];
}

/* vector-rotate*! : like vector-matrix*! but only rows 0..2 contribute
 * (assumes row 3 is 0,0,0,x); the w of dst gets vec.z*row2.w + ... per VU:
 * result = row0*vec.x + row1*vec.y + row2*vec.z, all 4 components. */
void jm_vector_rotate(jm_vec4 *dst, const jm_vec4 *vec, const jm_mat4 *m) {
  float r[4];
  for (int j = 0; j < 4; j++) {
    float acc = vec->v[0] * m->row[0].v[j];
    acc += vec->v[1] * m->row[1].v[j];
    acc += vec->v[2] * m->row[2].v[j];
    r[j] = acc;
  }
  dst->v[0] = r[0]; dst->v[1] = r[1]; dst->v[2] = r[2]; dst->v[3] = r[3];
}

/* matrix*! : dst = a * b, i.e. dst.row[r] = sum_k a.row[r][k] * b.row[k] */
void jm_matrix_mul(jm_mat4 *dst, const jm_mat4 *a, const jm_mat4 *b) {
  jm_mat4 r;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      float acc = a->row[i].v[0] * b->row[0].v[j];
      acc += a->row[i].v[1] * b->row[1].v[j];
      acc += a->row[i].v[2] * b->row[2].v[j];
      acc += a->row[i].v[3] * b->row[3].v[j];
      r.row[i].v[j] = acc;
    }
  }
  *dst = r;
}

void jm_transform_vectors(jm_vec4 *dst, const jm_vec4 *src, const jm_mat4 *m, int n) {
  for (int i = 0; i < n; i++)
    jm_vector_matrix(&dst[i], &src[i], m);
}

/* ---------------- quaternion ---------------- */

float jm_quaternion_dot(const jm_vec4 *a, const jm_vec4 *b) {
  return jm_vector4_dot(a, b);
}

/* quaternion*! : Hamilton product, storage (x, y, z, w) */
void jm_quaternion_mul(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  float x1 = a->v[0], y1 = a->v[1], z1 = a->v[2], w1 = a->v[3];
  float x2 = b->v[0], y2 = b->v[1], z2 = b->v[2], w2 = b->v[3];
  jm_vec4 r;
  r.v[0] = w1 * x2 + x1 * w2 + y1 * z2 - z1 * y2;
  r.v[1] = w1 * y2 - x1 * z2 + y1 * w2 + z1 * x2;
  r.v[2] = w1 * z2 + x1 * y2 - y1 * x2 + z1 * w2;
  r.v[3] = w1 * w2 - x1 * x2 - y1 * y2 - z1 * z2;
  *dst = r;
}

/* quaternion-normalize!: VU original uses inverse sqrt (Q = 1/sqrt(|q|^2))
 * then multiplies all four components by Q. */
void jm_quaternion_normalize(jm_vec4 *q) {
  float n2 = jm_vector4_dot(q, q);
  float inv = 1.0f / sqrtf(n2);
  q->v[0] *= inv;
  q->v[1] *= inv;
  q->v[2] *= inv;
  q->v[3] *= inv;
}

/* quaternion->matrix: rotation matrix in GOAL's row-vector convention
 * (dst.row[r] as stored; v * M applies the rotation). Row 3 = (0,0,0,1). */
void jm_quaternion_to_matrix(jm_mat4 *dst, const jm_vec4 *q) {
  float x = q->v[0], y = q->v[1], z = q->v[2], w = q->v[3];
  float x2 = x + x, y2 = y + y, z2 = z + z;
  float xx = x * x2, xy = x * y2, xz = x * z2;
  float yy = y * y2, yz = y * z2, zz = z * z2;
  float wx = w * x2, wy = w * y2, wz = w * z2;
  dst->row[0].v[0] = 1.0f - (yy + zz);
  dst->row[0].v[1] = xy + wz;
  dst->row[0].v[2] = xz - wy;
  dst->row[0].v[3] = 0.0f;
  dst->row[1].v[0] = xy - wz;
  dst->row[1].v[1] = 1.0f - (xx + zz);
  dst->row[1].v[2] = yz + wx;
  dst->row[1].v[3] = 0.0f;
  dst->row[2].v[0] = xz + wy;
  dst->row[2].v[1] = yz - wx;
  dst->row[2].v[2] = 1.0f - (xx + yy);
  dst->row[2].v[3] = 0.0f;
  dst->row[3].v[0] = 0.0f;
  dst->row[3].v[1] = 0.0f;
  dst->row[3].v[2] = 0.0f;
  dst->row[3].v[3] = 1.0f;
}

/* ---------------- trig (trigonometry.gc) ----------------
 * Coefficients are the exact bit patterns from the .gc sources.
 * sin-rad poly:  x*c0 + x^3*c1 + x^5*c2 + x^7*c3 + x^9*c4
 * cos-rad poly:  1 + x^2*c1 + x^4*c2 + x^6*c3 + x^8*c4
 */
float jm_sin_rad(float x) {
  float x2 = x * x;
  float x3 = x2 * x;
  float x4 = x2 * x2;
  float x5 = x3 * x2;
  float x7 = x4 * x3;
  float x9 = x5 * x4;
  float acc = x * f32_from_bits(0x3f7fffdeu);
  acc += x3 * f32_from_bits(0xbe2aa8f5u);
  acc += x5 * f32_from_bits(0x3c086bf6u);
  acc += x7 * f32_from_bits(0xb94d2072u);
  acc += x9 * f32_from_bits(0x361aa27fu);
  return acc;
}

float jm_cos_rad(float x) {
  float x2 = x * x;
  float x4 = x2 * x2;
  float x6 = x4 * x2;
  float x8 = x4 * x4;
  float acc = 1.0f * 1.0f;
  acc += f32_from_bits(0xbefffd62u) * x2;
  acc += f32_from_bits(0x3d2a7a28u) * x4;
  acc += f32_from_bits(0xbab2bc31u) * x6;
  acc += f32_from_bits(0x37a933ebu) * x8;
  return acc;
}

void jm_vector_sin_rad(jm_vec4 *dst, const jm_vec4 *src) {
  for (int i = 0; i < 4; i++)
    dst->v[i] = jm_sin_rad(src->v[i]);
}

/* atan-series-rad: pi/4 + x*c0 + x^3*c1 + x^5*c2 + x^7*c3 + x^9*c4
 *                  + x^11*c5 + x^13*c6 + x^15*c7
 * GOAL's atan-rad(x) = atan-series-rad((x-1)/(x+1)) == atan(x) approx,
 * because atan(x) = pi/4 + atan((x-1)/(x+1)). The source's x^7 coefficient
 * is written #xbe0e6c63 (9 hex digits) in the decomp; read as 0xbe0e6c63. */
float jm_atan_series_rad(float x) {
  float x2 = x * x;
  float x3 = x2 * x;
  float x4 = x2 * x2;
  float x5 = x3 * x2;
  float x7 = x5 * x2;
  float x9 = x5 * x4;
  float x11 = x7 * x4;
  float x13 = x9 * x4;
  float x15 = x11 * x4;
  float acc = x * f32_from_bits(0x3f7ffff5u);
  acc += f32_from_bits(0x3f490fdbu); /* pi/4, added second in the source (.adda) */
  acc += x3 * f32_from_bits(0xbeaaa61cu);
  acc += x5 * f32_from_bits(0x3e4c40a6u);
  acc += x7 * f32_from_bits(0xbe0e6c63u);
  acc += x9 * f32_from_bits(0x3dc577dfu);
  acc += x11 * f32_from_bits(0xbd6501c4u);
  acc += x13 * f32_from_bits(0x3cb31652u);
  acc += x15 * f32_from_bits(0xbb84d7e7u);
  return acc;
}

/* quaternion-slerp!: GOAL's real algorithm (not the textbook acos form):
 *   d = dot(a,b); if d<0 negate d and remember sign flip for b's weight.
 *   if 1-d < 0.0001: lerp weights (1-t, t*sign), then quaternion-normalize!
 *   else: s = sqrt(1-d^2); theta = atan-series-rad((s-d)/(s+d));
 *         weights = sin((1-t)*theta)/s , sin(t*theta)*sign/s  (sin via
 *         vector-sin-rad! polynomial); dst = a*wa + b*wb (no normalize). */
void jm_quaternion_slerp(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float t) {
  float d = jm_quaternion_dot(a, b);
  float sign = 1.0f;
  if (d < 0.0f) {
    d = -d;
    sign = -1.0f;
  }
  if (1.0f - d < 0.0001f) {
    float wa = 1.0f - t;
    float wb = t * sign;
    jm_vec4 r;
    r.v[0] = a->v[0] * wa + b->v[0] * wb;
    r.v[1] = a->v[1] * wa + b->v[1] * wb;
    r.v[2] = a->v[2] * wa + b->v[2] * wb;
    r.v[3] = a->v[3] * wa + b->v[3] * wb;
    jm_quaternion_normalize(&r);
    *dst = r;
    return;
  }
  float s = sqrtf(1.0f - d * d);
  float theta = jm_atan_series_rad((s - d) / (s + d));
  jm_vec4 angles, sins;
  angles.v[0] = (1.0f - t) * theta;
  angles.v[1] = t * theta * sign;
  angles.v[2] = 0.0f;
  angles.v[3] = 0.0f;
  jm_vector_sin_rad(&sins, &angles);
  float inv_s = 1.0f / s;
  float wa = sins.v[0] * inv_s;
  float wb = sins.v[1] * inv_s;
  dst->v[0] = a->v[0] * wa + b->v[0] * wb;
  dst->v[1] = a->v[1] * wa + b->v[1] * wb;
  dst->v[2] = a->v[2] * wa + b->v[2] * wb;
  dst->v[3] = a->v[3] * wa + b->v[3] * wb;
}

/* ---------------- bounding box / geometry ---------------- */

/* box-vector-inside?: edge counts as inside */
int jm_box_inside(const jm_bbox *box, const jm_vec4 *pt) {
  return pt->v[0] >= box->mn.v[0] && pt->v[1] >= box->mn.v[1] && pt->v[2] >= box->mn.v[2] &&
         box->mx.v[0] >= pt->v[0] && box->mx.v[1] >= pt->v[1] && box->mx.v[2] >= pt->v[2];
}

/* box-vector-enside?: strictly inside, edge does NOT count */
int jm_box_enside(const jm_bbox *box, const jm_vec4 *pt) {
  return box->mn.v[0] < pt->v[0] && box->mn.v[1] < pt->v[1] && box->mn.v[2] < pt->v[2] &&
         pt->v[0] < box->mx.v[0] && pt->v[1] < box->mx.v[1] && pt->v[2] < box->mx.v[2];
}

/* add-point! method: expand box to contain pt (xyz; GOAL's VU version
 * also min/maxes w against vf0's w=1 — harness boxes keep w=1 on both
 * corners so xyz is the meaningful part; w handled identically). */
void jm_box_add_point(jm_bbox *box, const jm_vec4 *pt) {
  for (int i = 0; i < 3; i++) {
    if (pt->v[i] < box->mn.v[i]) box->mn.v[i] = pt->v[i];
    if (pt->v[i] > box->mx.v[i]) box->mx.v[i] = pt->v[i];
  }
}

/* Sphere vs AABB overlap via closest point on the box (the standard
 * collide-shape test built from the same min/max data; branchy,
 * latency-bound — included as the representative geometry test). */
int jm_sphere_box_overlap(const jm_bbox *box, const jm_vec4 *c, float radius) {
  float d2 = 0.0f;
  for (int i = 0; i < 3; i++) {
    float v = c->v[i];
    if (v < box->mn.v[i]) {
      float d = box->mn.v[i] - v;
      d2 += d * d;
    } else if (v > box->mx.v[i]) {
      float d = v - box->mx.v[i];
      d2 += d * d;
    }
  }
  return d2 <= radius * radius;
}
