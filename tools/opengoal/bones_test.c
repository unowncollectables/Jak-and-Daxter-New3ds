/* For bones_test.sh: random skeletons through the game's
 * new-bones-mtx-calc-asm: camera-rot * bone * bind pose, and for the normals
 * camera-rot * the inverse transpose of bone * bind pose, against doubles. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned char ee[1 << 18] __attribute__((aligned(64)));
void callit(unsigned out, unsigned joints, unsigned bones, unsigned cam, unsigned n, void* base);
static float rnd(float r) { return ((float)rand() / (float)RAND_MAX * 2.f - 1.f) * r; }
static void rot(float m[16], float s, float t) { /* column vectors, row = quad */
  float q[4], n = 0;
  for (int i = 0; i < 4; i++) {
    q[i] = rnd(1);
    n += q[i] * q[i];
  }
  n = sqrtf(n);
  for (int i = 0; i < 4; i++) q[i] /= n;
  float x = q[0], y = q[1], z = q[2], w = q[3];
  float r[9] = {1 - 2 * (y * y + z * z), 2 * (x * y + z * w),     2 * (x * z - y * w),
                2 * (x * y - z * w),     1 - 2 * (x * x + z * z), 2 * (y * z + x * w),
                2 * (x * z + y * w),     2 * (y * z - x * w),     1 - 2 * (x * x + y * y)};
  float sc = 1.f + rnd(s);
  for (int i = 0; i < 3; i++) {
    for (int k = 0; k < 3; k++) m[4 * i + k] = r[3 * i + k] * sc;
    m[4 * i + 3] = 0;
  }
  for (int k = 0; k < 3; k++) m[12 + k] = rnd(t);
  m[15] = 1;
}
static void mul(double o[16], const double a[16], const double b[16]) {
  for (int c = 0; c < 4; c++)
    for (int r = 0; r < 4; r++) {
      double v = 0;
      for (int k = 0; k < 4; k++) v += a[4 * k + r] * b[4 * c + k];
      o[4 * c + r] = v;
    }
}
int main() {
  srand(3);
  /* the one static the slice has: vf0 */
  {
    float v0[4] = {0, 0, 0, 1};
    memcpy(ee + 0xc000, v0, 16);
  }
  enum { OUT = 0x10000, J = 0x20004 - 4, B = 0x28000, C = 0x30000, N = 73 };
  double wt = 0, wn = 0;
  for (int pass = 0; pass < 50; pass++) {
    float cam[16];
    rot(cam, 0, 400000);
    memcpy(ee + C, cam, 64);
    memset(ee + OUT, 0, 128 * N);
    for (int i = 0; i < N; i++) {
      float m[16];
      rot(m, .2, 3000);
      memcpy(ee + J + 12 + 80 * i, m, 64);
      rot(m, .3, 900000);
      memcpy(ee + B + 96 * i, m, 64);
    }
    callit(OUT, J, B, C, N, ee);
    for (int i = 0; i < N - 1; i++) {
      double b[16], j[16], c[16], t[16], o[16];
      float f[28];
      float x[16];
      memcpy(x, ee + B + 96 * (i + 1), 64);
      for (int k = 0; k < 16; k++) b[k] = x[k];
      memcpy(x, ee + J + 12 + 80 * i, 64);
      for (int k = 0; k < 16; k++) {
        j[k] = x[k];
        c[k] = cam[k];
      }
      mul(t, b, j);
      mul(o, c, t);
      memcpy(f, ee + OUT + 128 * (i + 1), 112);
      for (int k = 0; k < 16; k++) {
        double e = fabs(f[k] - o[k]) / (k >= 12 ? 1e6 : 1.);
        if (!(e < wt)) wt = e;
      }
      /* n = cam3 * inverse-transpose(t3) */
      double d[9], n[9];
      const double* a = t;
#define X(r, p, q)                                                      \
  d[3 * r] = a[4 * p + 1] * a[4 * q + 2] - a[4 * p + 2] * a[4 * q + 1]; \
  d[3 * r + 1] = a[4 * p + 2] * a[4 * q] - a[4 * p] * a[4 * q + 2];     \
  d[3 * r + 2] = a[4 * p] * a[4 * q + 1] - a[4 * p + 1] * a[4 * q];
      X(0, 1, 2) X(1, 2, 0) X(2, 0, 1) double det = d[0] * a[0] + d[1] * a[1] + d[2] * a[2];
      for (int cc = 0; cc < 3; cc++)
        for (int r = 0; r < 3; r++) {
          n[3 * cc + r] = 0;
          for (int k = 0; k < 3; k++) n[3 * cc + r] += c[4 * k + r] * d[3 * cc + k] / det;
          double e = fabs(f[16 + 4 * cc + r] - n[3 * cc + r]);
          if (!(e < wn)) wn = e;
        }
    }
  }
  printf("bone matrices: worst t %.3g, worst n %.3g\n", wt, wn);
  return !(wt < 1e-4 && wn < 1e-4);
}
