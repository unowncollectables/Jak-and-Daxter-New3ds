/* jak_math_ref.c — reference (oracle) implementations.
 *
 * Deliberately independent of jak_math_scalar.c: double-precision
 * accumulation for the algebraic ops and libm for trig/slerp, so a bug
 * or a rounding-order choice in the scalar version shows up as a
 * measurable difference instead of being reproduced identically.
 * This file is the correctness oracle ONLY. Its timings are reported
 * separately and are never the "scalar" number.
 */
#include "jak_math.h"
#include <math.h>

void jmr_vector_add(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  for (int i = 0; i < 4; i++)
    dst->v[i] = (float)((double)a->v[i] + (double)b->v[i]);
}

void jmr_vector_madd(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float s) {
  for (int i = 0; i < 4; i++)
    dst->v[i] = (float)((double)a->v[i] + (double)b->v[i] * (double)s);
}

float jmr_vector_dot(const jm_vec4 *a, const jm_vec4 *b) {
  double r = 0.0;
  for (int i = 0; i < 3; i++)
    r += (double)a->v[i] * (double)b->v[i];
  return (float)r;
}

float jmr_vector4_dot(const jm_vec4 *a, const jm_vec4 *b) {
  double r = 0.0;
  for (int i = 0; i < 4; i++)
    r += (double)a->v[i] * (double)b->v[i];
  return (float)r;
}

void jmr_vector_cross(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  dst->v[0] = (float)((double)a->v[1] * b->v[2] - (double)a->v[2] * b->v[1]);
  dst->v[1] = (float)((double)a->v[2] * b->v[0] - (double)a->v[0] * b->v[2]);
  dst->v[2] = (float)((double)a->v[0] * b->v[1] - (double)a->v[1] * b->v[0]);
  dst->v[3] = 0.0f;
}

float jmr_vector_length(const jm_vec4 *a) {
  return (float)sqrt((double)jmr_vector_dot(a, a));
}

void jmr_vector_normalize(jm_vec4 *a, float len) {
  double s = (double)len / sqrt((double)jmr_vector_dot(a, a));
  for (int i = 0; i < 3; i++)
    a->v[i] = (float)((double)a->v[i] * s);
}

void jmr_vector_matrix(jm_vec4 *dst, const jm_vec4 *vec, const jm_mat4 *m) {
  for (int j = 0; j < 4; j++) {
    double acc = 0.0;
    for (int i = 0; i < 4; i++)
      acc += (double)vec->v[i] * (double)m->row[i].v[j];
    dst->v[j] = (float)acc;
  }
}

void jmr_matrix_mul(jm_mat4 *dst, const jm_mat4 *a, const jm_mat4 *b) {
  jm_mat4 r;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      double acc = 0.0;
      for (int k = 0; k < 4; k++)
        acc += (double)a->row[i].v[k] * (double)b->row[k].v[j];
      r.row[i].v[j] = (float)acc;
    }
  *dst = r;
}

void jmr_quaternion_mul(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b) {
  double x1 = a->v[0], y1 = a->v[1], z1 = a->v[2], w1 = a->v[3];
  double x2 = b->v[0], y2 = b->v[1], z2 = b->v[2], w2 = b->v[3];
  dst->v[0] = (float)(w1 * x2 + x1 * w2 + y1 * z2 - z1 * y2);
  dst->v[1] = (float)(w1 * y2 - x1 * z2 + y1 * w2 + z1 * x2);
  dst->v[2] = (float)(w1 * z2 + x1 * y2 - y1 * x2 + z1 * w2);
  dst->v[3] = (float)(w1 * w2 - x1 * x2 - y1 * y2 - z1 * z2);
}

void jmr_quaternion_to_matrix(jm_mat4 *dst, const jm_vec4 *q) {
  double x = q->v[0], y = q->v[1], z = q->v[2], w = q->v[3];
  double xx = x * x, yy = y * y, zz = z * z;
  double xy = x * y, xz = x * z, yz = y * z;
  double wx = w * x, wy = w * y, wz = w * z;
  dst->row[0].v[0] = (float)(1.0 - 2.0 * (yy + zz));
  dst->row[0].v[1] = (float)(2.0 * (xy + wz));
  dst->row[0].v[2] = (float)(2.0 * (xz - wy));
  dst->row[0].v[3] = 0.0f;
  dst->row[1].v[0] = (float)(2.0 * (xy - wz));
  dst->row[1].v[1] = (float)(1.0 - 2.0 * (xx + zz));
  dst->row[1].v[2] = (float)(2.0 * (yz + wx));
  dst->row[1].v[3] = 0.0f;
  dst->row[2].v[0] = (float)(2.0 * (xz + wy));
  dst->row[2].v[1] = (float)(2.0 * (yz - wx));
  dst->row[2].v[2] = (float)(1.0 - 2.0 * (xx + yy));
  dst->row[2].v[3] = 0.0f;
  dst->row[3].v[0] = 0.0f;
  dst->row[3].v[1] = 0.0f;
  dst->row[3].v[2] = 0.0f;
  dst->row[3].v[3] = 1.0f;
}

/* Textbook slerp via libm — the oracle GOAL's polynomial version is
 * measured against. Handles the sign flip the same way. */
void jmr_quaternion_slerp(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float t) {
  double d = 0.0;
  for (int i = 0; i < 4; i++)
    d += (double)a->v[i] * (double)b->v[i];
  double sign = 1.0;
  if (d < 0.0) {
    d = -d;
    sign = -1.0;
  }
  if (d > 1.0)
    d = 1.0;
  double theta = acos(d);
  double s = sin(theta);
  double wa, wb;
  if (s < 1e-9) {
    wa = 1.0 - (double)t;
    wb = (double)t * sign;
  } else {
    wa = sin((1.0 - (double)t) * theta) / s;
    wb = sin((double)t * theta) * sign / s;
  }
  for (int i = 0; i < 4; i++)
    dst->v[i] = (float)((double)a->v[i] * wa + (double)b->v[i] * wb);
}

float jmr_sin_rad(float x) { return (float)sin((double)x); }
float jmr_cos_rad(float x) { return (float)cos((double)x); }
float jmr_atan(float x) { return (float)atan((double)x); }
