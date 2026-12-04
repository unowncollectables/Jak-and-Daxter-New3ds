/* bench.c — Jak 1 math-slice micro-benchmark harness (Spike 1, work item 1.2.9
 * companion / Task 3 of the Jak deep-dive Round 2).
 *
 * What it does, in order:
 *   1. CORRECTNESS: runs the scalar implementation (jak_math_scalar.c,
 *      GOAL semantics) and the reference implementation (jak_math_ref.c,
 *      double-precision/libm oracle) over a deterministic corpus plus
 *      edge cases, and prints max abs/rel error + exact-match counts.
 *   2. TIMING (stream): each op over independent array elements — the
 *      latency-hidden, "interleaved" shape engine loops actually have.
 *   3. TIMING (chain): selected ops with each result feeding the next
 *      input — the latency-exposed shape (dots, normalize, slerp).
 *   4. SOAK: the illustrative busy-frame mix from stream2 §5.4
 *      (20k vector-matrix, 4k matrix*, 8k quaternion*, 2k slerp,
 *      30k assorted dot/cross/normalize per "frame"), timed per frame.
 *
 * Output is line-oriented KEY value text so the on-device log and the
 * host log diff cleanly. First line is a banner; the on-device runner
 * prepends the build number as line 1 (house style).
 *
 * Usage: ./bench [scale]   scale (default 1) divides all timing
 *        iteration counts — use e.g. 8 under qemu to keep runs short.
 * Correctness corpus size is NOT scaled.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bench_platform.h"
#include "jak_math.h"

#define CORPUS 2048
#define ARRAYN 1024

static jm_vec4 g_a[CORPUS], g_b[CORPUS], g_out[CORPUS], g_ref[CORPUS];
static jm_mat4 g_ma[CORPUS], g_mb[CORPUS], g_mout[CORPUS], g_mref[CORPUS];
static jm_vec4 g_qa[CORPUS], g_qb[CORPUS]; /* normalized quaternions */
static float g_ang[CORPUS];                /* angles in [-pi, pi] */
static float g_t[CORPUS];                  /* slerp t in [0,1] */
static jm_bbox g_box[CORPUS];
static volatile double g_sink;

/* deterministic LCG — same corpus on every platform, no rand() */
static uint32_t g_rng = 0x12345678u;
static float frand(float lo, float hi) {
  g_rng = g_rng * 1664525u + 1013904223u;
  float u = (float)(g_rng >> 8) * (1.0f / 16777216.0f);
  return lo + (hi - lo) * u;
}

static void fill_corpus(void) {
  g_rng = 0x12345678u;
  for (int i = 0; i < CORPUS; i++) {
    for (int j = 0; j < 4; j++) {
      g_a[i].v[j] = frand(-2.0f, 2.0f);
      g_b[i].v[j] = frand(-2.0f, 2.0f);
    }
    for (int r = 0; r < 4; r++)
      for (int j = 0; j < 4; j++)
        g_ma[i].row[r].v[j] = frand(-1.0f, 1.0f);
    for (int r = 0; r < 3; r++)
      for (int j = 0; j < 4; j++)
        g_mb[i].row[r].v[j] = frand(-1.0f, 1.0f);
    g_mb[i].row[3].v[0] = 0.0f;
    g_mb[i].row[3].v[1] = 0.0f;
    g_mb[i].row[3].v[2] = 0.0f;
    g_mb[i].row[3].v[3] = 1.0f;
    /* random unit quaternions */
    jm_vec4 q;
    float n2;
    do {
      for (int j = 0; j < 4; j++)
        q.v[j] = frand(-1.0f, 1.0f);
      n2 = q.v[0] * q.v[0] + q.v[1] * q.v[1] + q.v[2] * q.v[2] + q.v[3] * q.v[3];
    } while (n2 < 0.05f);
    float inv = 1.0f / sqrtf(n2);
    for (int j = 0; j < 4; j++)
      g_qa[i].v[j] = q.v[j] * inv;
    do {
      for (int j = 0; j < 4; j++)
        q.v[j] = frand(-1.0f, 1.0f);
      n2 = q.v[0] * q.v[0] + q.v[1] * q.v[1] + q.v[2] * q.v[2] + q.v[3] * q.v[3];
    } while (n2 < 0.05f);
    inv = 1.0f / sqrtf(n2);
    for (int j = 0; j < 4; j++)
      g_qb[i].v[j] = q.v[j] * inv;
    g_ang[i] = frand(-3.14159265f, 3.14159265f);
    g_t[i] = frand(0.0f, 1.0f);
    for (int j = 0; j < 3; j++) {
      float c = frand(-5.0f, 5.0f);
      float e = frand(0.1f, 3.0f);
      g_box[i].mn.v[j] = c - e;
      g_box[i].mx.v[j] = c + e;
    }
    g_box[i].mn.v[3] = 1.0f;
    g_box[i].mx.v[3] = 1.0f;
  }
}

/* ---------- correctness helpers ---------- */

typedef struct {
  double max_abs, max_rel;
  long exact, total;
} errstat;

static void err_add(errstat *e, float got, float want) {
  double d = fabs((double)got - (double)want);
  double r = d / fmax(1.0, fabs((double)want));
  if (d > e->max_abs) e->max_abs = d;
  if (r > e->max_rel) e->max_rel = r;
  if (memcmp(&got, &want, 4) == 0) e->exact++;
  e->total++;
}

static void err_vec(errstat *e, const jm_vec4 *got, const jm_vec4 *want, int ncomp) {
  for (int j = 0; j < ncomp; j++)
    err_add(e, got->v[j], want->v[j]);
}

static void report(const char *op, errstat *e, double tol_abs) {
  printf("CORRECT op=%-22s max_abs_err=%.3e max_rel_err=%.3e exact=%ld/%ld verdict=%s\n", op,
         e->max_abs, e->max_rel, e->exact, e->total,
         (e->max_abs <= tol_abs) ? "PASS" : "CHECK");
}

static void correctness(void) {
  errstat e;
  printf("SECTION correctness corpus=%d\n", CORPUS);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_vector_add(&g_out[i], &g_a[i], &g_b[i]);
    jmr_vector_add(&g_ref[i], &g_a[i], &g_b[i]);
    err_vec(&e, &g_out[i], &g_ref[i], 4);
  }
  report("vector+!", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_vector_madd(&g_out[i], &g_a[i], &g_b[i], g_t[i]);
    jmr_vector_madd(&g_ref[i], &g_a[i], &g_b[i], g_t[i]);
    err_vec(&e, &g_out[i], &g_ref[i], 4);
  }
  report("vector+*!", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++)
    err_add(&e, jm_vector_dot(&g_a[i], &g_b[i]), jmr_vector_dot(&g_a[i], &g_b[i]));
  report("vector-dot", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++)
    err_add(&e, jm_vector4_dot(&g_a[i], &g_b[i]), jmr_vector4_dot(&g_a[i], &g_b[i]));
  report("vector4-dot", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_vector_cross(&g_out[i], &g_a[i], &g_b[i]);
    jmr_vector_cross(&g_ref[i], &g_a[i], &g_b[i]);
    err_vec(&e, &g_out[i], &g_ref[i], 3); /* w is junk in GOAL */
  }
  report("vector-cross!", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++)
    err_add(&e, jm_vector_length(&g_a[i]), jmr_vector_length(&g_a[i]));
  report("vector-length", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_vec4 x = g_a[i], y = g_a[i];
    jm_vector_normalize(&x, 1.0f);
    jmr_vector_normalize(&y, 1.0f);
    err_vec(&e, &x, &y, 3);
  }
  report("vector-normalize!", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_vector_matrix(&g_out[i], &g_a[i], &g_ma[i]);
    jmr_vector_matrix(&g_ref[i], &g_a[i], &g_ma[i]);
    err_vec(&e, &g_out[i], &g_ref[i], 4);
  }
  report("vector-matrix*!", &e, 1e-4);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_matrix_mul(&g_mout[i], &g_ma[i], &g_mb[i]);
    jmr_matrix_mul(&g_mref[i], &g_ma[i], &g_mb[i]);
    for (int r = 0; r < 4; r++)
      err_vec(&e, &g_mout[i].row[r], &g_mref[i].row[r], 4);
  }
  report("matrix*!", &e, 1e-4);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_quaternion_mul(&g_out[i], &g_qa[i], &g_qb[i]);
    jmr_quaternion_mul(&g_ref[i], &g_qa[i], &g_qb[i]);
    err_vec(&e, &g_out[i], &g_ref[i], 4);
  }
  report("quaternion*!", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_quaternion_to_matrix(&g_mout[i], &g_qa[i]);
    jmr_quaternion_to_matrix(&g_mref[i], &g_qa[i]);
    for (int r = 0; r < 4; r++)
      err_vec(&e, &g_mout[i].row[r], &g_mref[i].row[r], 4);
  }
  report("quaternion->matrix", &e, 1e-5);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_quaternion_slerp(&g_out[i], &g_qa[i], &g_qb[i], g_t[i]);
    jmr_quaternion_slerp(&g_ref[i], &g_qa[i], &g_qb[i], g_t[i]);
    err_vec(&e, &g_out[i], &g_ref[i], 4);
  }
  report("quaternion-slerp!", &e, 2e-3); /* GOAL poly path vs libm textbook */

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++)
    err_add(&e, jm_sin_rad(g_ang[i]), jmr_sin_rad(g_ang[i]));
  report("sin-rad (GOAL poly)", &e, 2e-3);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++)
    err_add(&e, jm_cos_rad(g_ang[i]), jmr_cos_rad(g_ang[i]));
  report("cos-rad (GOAL poly)", &e, 2e-3);

  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    jm_vector_sin_rad(&g_out[i], &g_a[i]); /* note: inputs outside [-pi,pi] show up as error growth */
    for (int j = 0; j < 4; j++)
      err_add(&e, g_out[i].v[j], jmr_sin_rad(g_a[i].v[j]));
  }
  report("vector-sin-rad! (raw)", &e, 1e9); /* informational: corpus range exceeds poly domain */

  /* atan-series-rad composed the way atan-rad uses it must recover atan(x).
   * Domain note: the series only converges for |(x-1)/(x+1)| <= ~1, i.e.
   * x >= 0 — GOAL's atan-rad is only ever fed through atan2-style wrappers
   * that keep it in range. Feeding x = -1 makes (x-1)/(x+1) explode and
   * x^15 overflow to inf in the scalar version (observed in testing);
   * that is faithful GOAL behaviour, so the corpus uses x in [0.05, 2.05]. */
  memset(&e, 0, sizeof e);
  for (int i = 0; i < CORPUS; i++) {
    float x = fabsf(g_a[i].v[0]) + 0.05f;
    float got = jm_atan_series_rad((x - 1.0f) / (x + 1.0f));
    err_add(&e, got, jmr_atan(x));
  }
  report("atan-rad via series", &e, 2e-3);

  /* integer-exact ops: must match the reference bit for bit, always */
  {
    long bad = 0;
    for (int i = 0; i < CORPUS; i++) {
      jm_vec4 pt = g_b[i];
      /* reference box test in double-free integer-free form: recompute in float */
      int want = (pt.v[0] >= g_box[i].mn.v[0] && pt.v[1] >= g_box[i].mn.v[1] &&
                  pt.v[2] >= g_box[i].mn.v[2] && g_box[i].mx.v[0] >= pt.v[0] &&
                  g_box[i].mx.v[1] >= pt.v[1] && g_box[i].mx.v[2] >= pt.v[2]);
      if (jm_box_inside(&g_box[i], &pt) != want) bad++;
      int want_e = (g_box[i].mn.v[0] < pt.v[0] && g_box[i].mn.v[1] < pt.v[1] &&
                    g_box[i].mn.v[2] < pt.v[2] && pt.v[0] < g_box[i].mx.v[0] &&
                    pt.v[1] < g_box[i].mx.v[1] && pt.v[2] < g_box[i].mx.v[2]);
      if (jm_box_enside(&g_box[i], &pt) != want_e) bad++;
    }
    printf("CORRECT op=%-22s mismatches=%ld verdict=%s\n", "box inside/enside", bad,
           bad == 0 ? "PASS" : "FAIL");
  }

  /* edge cases */
  {
    jm_vec4 zero = {{0, 0, 0, 0}}, idq = {{0, 0, 0, 1}}, out;
    jm_mat4 m;
    jm_quaternion_to_matrix(&m, &idq);
    printf("EDGE identity-quat->matrix row0=(%g %g %g %g) row3=(%g %g %g %g)\n", m.row[0].v[0],
           m.row[0].v[1], m.row[0].v[2], m.row[0].v[3], m.row[3].v[0], m.row[3].v[1],
           m.row[3].v[2], m.row[3].v[3]);
    jm_vec4 z = zero;
    jm_vector_normalize(&z, 1.0f);
    printf("EDGE normalize(zero-vector) -> (%g %g %g) [GOAL divides by length too: "
           "inf/NaN behaviour must MATCH the C baseline on device, not be 'fixed']\n",
           z.v[0], z.v[1], z.v[2]);
    jm_quaternion_slerp(&out, &g_qa[0], &g_qb[0], 0.0f);
    printf("EDGE slerp(t=0) err vs a: %.3e\n",
           fabs((double)out.v[0] - g_qa[0].v[0]) + fabs((double)out.v[3] - g_qa[0].v[3]));
    jm_quaternion_slerp(&out, &g_qa[0], &g_qa[0], 0.37f);
    printf("EDGE slerp(q,q) out=(%.6f %.6f %.6f %.6f) [near-parallel branch]\n", out.v[0],
           out.v[1], out.v[2], out.v[3]);
    printf("EDGE sin-rad(0)=%g cos-rad(0)=%g atan-series(0)=%g (pi/4=%g)\n", jm_sin_rad(0.0f),
           jm_cos_rad(0.0f), jm_atan_series_rad(0.0f), 0.7853981633974483);
    /* denormal input: dot of tiny vectors — RunFast/FTZ divergence shows here */
    jm_vec4 tiny = {{1e-42f, 1e-42f, 1e-42f, 0.0f}};
    printf("EDGE vector-dot(denormal inputs)=%.3e ref=%.3e [FTZ-sensitive]\n",
           jm_vector_dot(&tiny, &tiny), jmr_vector_dot(&tiny, &tiny));
  }
}

/* ---------- timing ---------- */

static double time_stream(const char *name, long total_ops, void (*fn)(long)) {
  /* fn(n) performs n ops over the static arrays, wrapping */
  uint64_t t0 = bench_now_ticks();
  fn(total_ops);
  uint64_t t1 = bench_now_ticks();
  double ns = bench_ticks_to_ns(t1 - t0) / (double)total_ops;
  printf("TIME stream op=%-22s ns_per_op=%.2f ops_per_sec=%.3e\n", name, ns, 1e9 / ns);
  return ns;
}

/* The stream kernels. Each loops over ARRAYN-sized slices of the corpus. */
static jm_vec4 s_a[ARRAYN], s_b[ARRAYN], s_o[ARRAYN];
static jm_mat4 s_m[ARRAYN];
static float s_f[ARRAYN];

static void k_vec_add(long n) {
  for (long i = 0; i < n; i++) jm_vector_add(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_b[i % ARRAYN]);
}
static void k_vec_madd(long n) {
  for (long i = 0; i < n; i++)
    jm_vector_madd(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_b[i % ARRAYN], s_f[i % ARRAYN]);
}
static void k_dot(long n) {
  float acc = 0.0f;
  for (long i = 0; i < n; i++) acc += jm_vector_dot(&s_a[i % ARRAYN], &s_b[i % ARRAYN]);
  g_sink += acc;
}
static void k_dot4(long n) {
  float acc = 0.0f;
  for (long i = 0; i < n; i++) acc += jm_vector4_dot(&s_a[i % ARRAYN], &s_b[i % ARRAYN]);
  g_sink += acc;
}
static void k_cross(long n) {
  for (long i = 0; i < n; i++) jm_vector_cross(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_b[i % ARRAYN]);
}
static void k_length(long n) {
  float acc = 0.0f;
  for (long i = 0; i < n; i++) acc += jm_vector_length(&s_a[i % ARRAYN]);
  g_sink += acc;
}
static void k_normalize(long n) {
  for (long i = 0; i < n; i++) {
    s_o[i % ARRAYN] = s_a[i % ARRAYN];
    jm_vector_normalize(&s_o[i % ARRAYN], 1.0f);
  }
}
static void k_vec_matrix(long n) {
  for (long i = 0; i < n; i++)
    jm_vector_matrix(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_m[i % ARRAYN]);
}
static void k_vec_rotate(long n) {
  for (long i = 0; i < n; i++)
    jm_vector_rotate(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_m[i % ARRAYN]);
}
static void k_mat_mul(long n) {
  for (long i = 0; i < n; i++) {
    jm_mat4 t;
    jm_matrix_mul(&t, &s_m[i % ARRAYN], &s_m[(i + 1) % ARRAYN]);
    s_o[i % ARRAYN] = t.row[0];
  }
}
static void k_quat_mul(long n) {
  for (long i = 0; i < n; i++)
    jm_quaternion_mul(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_b[i % ARRAYN]);
}
static void k_quat_norm(long n) {
  for (long i = 0; i < n; i++) {
    s_o[i % ARRAYN] = s_a[i % ARRAYN];
    jm_quaternion_normalize(&s_o[i % ARRAYN]);
  }
}
static void k_quat2mat(long n) {
  for (long i = 0; i < n; i++) {
    jm_mat4 t;
    jm_quaternion_to_matrix(&t, &s_a[i % ARRAYN]);
    s_o[i % ARRAYN] = t.row[1];
  }
}
static void k_slerp(long n) {
  for (long i = 0; i < n; i++)
    jm_quaternion_slerp(&s_o[i % ARRAYN], &s_a[i % ARRAYN], &s_b[i % ARRAYN], s_f[i % ARRAYN]);
}
static void k_sin(long n) {
  float acc = 0.0f;
  for (long i = 0; i < n; i++) acc += jm_sin_rad(s_f[i % ARRAYN]);
  g_sink += acc;
}
static void k_vec_sin(long n) {
  for (long i = 0; i < n; i++) jm_vector_sin_rad(&s_o[i % ARRAYN], &s_a[i % ARRAYN]);
}
static void k_box(long n) {
  long hits = 0;
  for (long i = 0; i < n; i++) {
    jm_bbox bx;
    bx.mn = s_a[i % ARRAYN];
    bx.mx = s_b[i % ARRAYN];
    hits += jm_box_inside(&bx, &s_o[i % ARRAYN]);
  }
  g_sink += (double)hits;
}
static void k_sphere_box(long n) {
  long hits = 0;
  for (long i = 0; i < n; i++) {
    jm_bbox bx;
    bx.mn = s_a[i % ARRAYN];
    bx.mx = s_b[i % ARRAYN];
    hits += jm_sphere_box_overlap(&bx, &s_o[i % ARRAYN], 1.5f);
  }
  g_sink += (double)hits;
}
static void k_transform(long n) {
  /* bulk transform-vectors!: n counts VECTORS, processed in blocks of 256 */
  long done = 0;
  while (done < n) {
    int blk = (n - done > 256) ? 256 : (int)(n - done);
    jm_transform_vectors(s_o, s_a, &s_m[0], blk);
    done += blk;
  }
}

/* chain kernels: result feeds the next iteration (latency-exposed) */
static double time_chain(const char *name, long n, void (*fn)(long)) {
  uint64_t t0 = bench_now_ticks();
  fn(n);
  uint64_t t1 = bench_now_ticks();
  double ns = bench_ticks_to_ns(t1 - t0) / (double)n;
  printf("TIME chain  op=%-22s ns_per_op=%.2f ops_per_sec=%.3e\n", name, ns, 1e9 / ns);
  return ns;
}
static jm_vec4 c_v, c_w;
static jm_mat4 c_m;
static void c_dot(long n) {
  float acc = 0.001f;
  for (long i = 0; i < n; i++) {
    acc = jm_vector_dot(&c_v, &c_w) * 1e-6f + acc * 0.999f;
    c_v.v[0] = acc;
  }
  g_sink += acc;
}
static void c_normalize(long n) {
  for (long i = 0; i < n; i++) {
    jm_vector_normalize(&c_v, 1.0f);
    c_v.v[0] += 0.001f; /* keep it from being a fixed point */
  }
  g_sink += c_v.v[0];
}
static void c_quat_mul(long n) {
  for (long i = 0; i < n; i++) {
    jm_quaternion_mul(&c_v, &c_v, &c_w);
    jm_quaternion_normalize(&c_v);
  }
  g_sink += c_v.v[3];
}
static void c_vec_matrix(long n) {
  for (long i = 0; i < n; i++)
    jm_vector_matrix(&c_v, &c_v, &c_m);
  g_sink += c_v.v[0];
}
static void c_slerp(long n) {
  for (long i = 0; i < n; i++) {
    jm_quaternion_slerp(&c_v, &c_v, &c_w, 0.01f);
  }
  g_sink += c_v.v[3];
}

static void timing(long scale) {
  memcpy(s_a, g_a, sizeof s_a);
  memcpy(s_b, g_b, sizeof s_b);
  memcpy(s_m, g_ma, sizeof s_m);
  for (int i = 0; i < ARRAYN; i++) s_f[i] = g_ang[i] * 0.31830988f + 0.5f; /* 0..1-ish */
  for (int i = 0; i < ARRAYN; i++)
    if (s_f[i] > 1.0f) s_f[i] = 0.5f;
  /* use unit quaternions for the quat stream inputs */
  memcpy(s_a, g_qa, sizeof s_a);
  memcpy(s_b, g_qb, sizeof s_b);

  long V = 1048576L / scale;  /* vector-class ops */
  long M = 131072L / scale;   /* matrix mul */
  long S = 65536L / scale;    /* slerp */
  long C = 262144L / scale;   /* chain ops */

  printf("SECTION timing-stream (independent elements, latency hidden)\n");
  time_stream("vector+!", V, k_vec_add);
  time_stream("vector+*!", V, k_vec_madd);
  time_stream("vector-dot", V, k_dot);
  time_stream("vector4-dot", V, k_dot4);
  time_stream("vector-cross!", V, k_cross);
  time_stream("vector-length", V, k_length);
  time_stream("vector-normalize!", V, k_normalize);
  time_stream("vector-matrix*!", V, k_vec_matrix);
  time_stream("vector-rotate*!", V, k_vec_rotate);
  time_stream("matrix*!", M, k_mat_mul);
  time_stream("quaternion*!", V, k_quat_mul);
  time_stream("quaternion-normalize!", V, k_quat_norm);
  time_stream("quaternion->matrix", V / 2, k_quat2mat);
  time_stream("quaternion-slerp!", S, k_slerp);
  time_stream("sin-rad", V, k_sin);
  time_stream("vector-sin-rad!", V, k_vec_sin);
  time_stream("box-inside?", V, k_box);
  time_stream("sphere-box-overlap", V, k_sphere_box);
  time_stream("transform-vectors!(bulk)", V, k_transform);

  printf("SECTION timing-chain (dependent iterations, latency exposed)\n");
  c_v = g_qa[0];
  c_w = g_qb[0];
  c_m = g_ma[0];
  time_chain("vector-dot", C, c_dot);
  time_chain("vector-normalize!", C / 2, c_normalize);
  time_chain("quaternion*!+normalize", C / 2, c_quat_mul);
  time_chain("vector-matrix*!", C, c_vec_matrix);
  time_chain("quaternion-slerp!", C / 8, c_slerp);
}

/* soak: stream2 §5.4 illustrative busy-frame mix */
static void soak(long scale) {
  const long n_vm = 20000, n_mm = 4000, n_qm = 8000, n_sl = 2000;
  const long n_dot = 10000, n_cross = 10000, n_norm = 10000;
  long frames = 200 / scale;
  if (frames < 5) frames = 5;
  uint64_t t0 = bench_now_ticks();
  for (long f = 0; f < frames; f++) {
    k_vec_matrix(n_vm);
    k_mat_mul(n_mm);
    k_quat_mul(n_qm);
    k_slerp(n_sl);
    k_dot(n_dot);
    k_cross(n_cross);
    k_normalize(n_norm);
  }
  uint64_t t1 = bench_now_ticks();
  double ms = bench_ticks_to_ns(t1 - t0) / 1e6 / (double)frames;
  printf("SOAK mix=20k vec-matrix + 4k matrix* + 8k quat* + 2k slerp + 10k dot + "
         "10k cross + 10k normalize per frame\n");
  printf("SOAK ms_per_frame=%.3f frames_measured=%ld budget_ms=4.0 verdict_vs_budget=%s "
         "(platform timing only — see report for what this can/cannot claim)\n",
         ms, frames, ms <= 4.0 ? "INSIDE" : "OVER");
}

/* soak-real: the re-derived village1 per-frame math load
 * (phase1/soak-rederived.md secs.1-3; that doc's sec.4 mix table was lost
 * to a truncated write, so these counts are reconstructed from its
 * secs.1-3 derivations — see phase1/lane-a-worklog.md, Build 6 entry).
 * Typical case, ~370 animated joints across ~12 skeletons:
 *   matrix*! 825   = 740 joint compose+skinning (2/joint) + 85 Tier B roots
 *   quat-norm 382  = 370 joints + 12 skeleton roots
 *   quat->matrix 467 = 370 joints + 12 roots + 85 Tier B roots
 *   vector+*! 1100 = animation decompression blending (~3/joint)
 *   quaternion*! 72, vector+! 545 = root composes + Tier B handfuls
 *   sphere-box 110, box 100 = collide prim/volume tests (sec.3 midpoints)
 *   dot 300, cross 100, vec-normalize 100, length 100 = gameplay misc
 *   slerp 1        = the camera (the invented mix's 2000 was fiction)
 *   vector-matrix*! and transform-vectors! carried at 0 ON PURPOSE:
 *   renderer/GPU work, not CPU math (soak-rederived sec.1.3).
 * Linear pricing from Build 3's stream rates predicts ~1.1-1.8 ms; the
 * doc's range for the real load is 0.9 low / 1.8 typical / 3.3 high
 * against the 4.0 ms allowance (a worst-case cap, not a typical budget).
 */
static void soak_real(void) {
  const long frames = 1000;
  uint64_t t0 = bench_now_ticks();
  for (long f = 0; f < frames; f++) {
    k_mat_mul(825);
    k_quat_norm(382);
    k_quat2mat(467);
    k_vec_madd(1100);
    k_quat_mul(72);
    k_vec_add(545);
    k_sphere_box(110);
    k_box(100);
    k_dot(300);
    k_cross(100);
    k_normalize(100);
    k_length(100);
    k_slerp(1);
  }
  uint64_t t1 = bench_now_ticks();
  double ms = bench_ticks_to_ns(t1 - t0) / 1e6 / (double)frames;
  printf("SOAK-REAL mix=825 matrix* + 382 quat-norm + 467 quat->matrix + 1100 vec-madd + "
         "72 quat* + 545 vec-add + 110 sphere-box + 100 box + 300 dot + 100 cross + "
         "100 vec-normalize + 100 length + 1 slerp per frame (village1 typical, "
         "soak-rederived secs.1-3; vec-matrix/transform = 0, renderer work)\n");
  printf("SOAK-REAL ms_per_frame=%.3f frames_measured=%ld budget_ms=4.0 verdict_vs_budget=%s "
         "(C baseline; candidate scoring per soak-rederived sec.6: PASS <= ~2x this "
         "typical mix AND candidate high-mix <= 4.0 ms; STOP-AND-DECIDE 3-6x)\n",
         ms, frames, ms <= 4.0 ? "INSIDE" : "OVER");
}

#if defined(JAK_ON_3DS)
int bench_main(int argc, char **argv) { /* device_main.c provides main() */
#else
int main(int argc, char **argv) {
#endif
  long scale = 1;
  if (argc > 1) scale = atol(argv[1]);
  if (scale < 1) scale = 1;
  printf("JAKVFPBENCH platform=%s ticks_per_sec=%llu scale=%ld\n", BENCH_PLATFORM_NAME,
         (unsigned long long)BENCH_TICKS_PER_SEC, scale);
  printf("ROLE hand-written-C baseline (scope 1.2.9) — the denominator for the "
         "<=3x / 3-6x / >6x verdict bands when a GOAL-compiled candidate runs "
         "this same harness\n");
  printf("NAN_POLICY canonicalize-on-compare: NaNs compare equal regardless of "
         "sign bit or payload. Rationale: normalize(0-vector) yields -nan on "
         "x86-64 and +nan (ARM default NaN, sign 0) on ARM for identical GOAL "
         "source (Round 2 task3 sec.2.3) — the NaN's existence is faithful "
         "GOAL behaviour (division by zero length), its sign bit is "
         "platform-defined. All non-NaN results must still match bit-exact. "
         "This build does NOT canonicalize the values it computes, only the "
         "comparison policy for scoring them.\n");
  fill_corpus();
  correctness();
  timing(scale);
  soak(scale);
  soak_real();
  printf("BANDS scope-1.5: this run IS the C baseline, so per-family ratios "
         "are 1.00x by construction. A candidate (Route A/B GOAL-compiled) "
         "run of this harness scores: PASS median ratio <=3x and no family "
         ">6x and SOAK INSIDE 4.0 ms; STOP-AND-DECIDE median 3-6x or hot "
         "transform family 6-10x; FAIL median >6x or a family incorrect.\n");
  printf("SINK %.9f (checksum; ignore)\n", (double)g_sink);
  printf("END\n");
  return 0;
}
