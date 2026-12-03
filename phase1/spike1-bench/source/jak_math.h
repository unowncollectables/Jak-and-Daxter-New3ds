/* jak_math.h — shared types for the Jak 1 math-slice micro-benchmark.
 *
 * Types mirror jak-project's GOAL math library layout:
 *   vector     = 4 x f32 (x, y, z, w), one 128-bit quad in GOAL
 *   quaternion = 4 x f32 stored (x, y, z, w)  [scalar LAST, as in GOAL]
 *   matrix     = 4 rows, each a vector;  vector-matrix*! is dst = vec * mat
 *                (row-vector convention: dst[j] = sum_i vec[i] * mat.row[i][j])
 *
 * Two implementations of every op live behind this header:
 *   jm_*   — "scalar" version: plain f32 C in GOAL's arithmetic order,
 *            written the way a GOAL->C transpiler / VFP backend would emit it.
 *            No double, no SIMD intrinsics, no libm trig in the hot ops
 *            (GOAL uses its own Taylor polynomials — reproduced exactly).
 *   jmr_*  — reference version: independent, straightforward implementation
 *            using double accumulation and libm, used only as the
 *            correctness oracle. Never timed as "the scalar result".
 */
#ifndef JAK_MATH_H
#define JAK_MATH_H

typedef struct { float v[4]; } jm_vec4;          /* GOAL `vector` / `quaternion` */
typedef struct { jm_vec4 row[4]; } jm_mat4;      /* GOAL `matrix` */
typedef struct { jm_vec4 mn, mx; } jm_bbox;      /* GOAL `bounding-box` (min/max) */

/* ---- vector core (vector.gc / vector-h.gc) ---- */
void  jm_vector_add(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);        /* vector+! (4-wide) */
void  jm_vector_sub(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);        /* vector-! (4-wide) */
void  jm_vector_scale(jm_vec4 *dst, const jm_vec4 *a, float s);               /* vector-float*! */
void  jm_vector_madd(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float s); /* vector+*! : a + b*s */
float jm_vector_dot(const jm_vec4 *a, const jm_vec4 *b);                      /* vector-dot (xyz only) */
float jm_vector4_dot(const jm_vec4 *a, const jm_vec4 *b);                     /* vector4-dot (xyzw) */
void  jm_vector_cross(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);      /* vector-cross! (w = junk in GOAL; we write 0) */
float jm_vector_length(const jm_vec4 *a);                                     /* vector-length (xyz) */
void  jm_vector_normalize(jm_vec4 *a, float len);                             /* vector-normalize! in place, xyz scaled to len */

/* ---- matrix (matrix.gc) ---- */
void  jm_vector_matrix(jm_vec4 *dst, const jm_vec4 *vec, const jm_mat4 *m);   /* vector-matrix*! */
void  jm_vector_rotate(jm_vec4 *dst, const jm_vec4 *vec, const jm_mat4 *m);   /* vector-rotate*! (upper 3 rows only) */
void  jm_matrix_mul(jm_mat4 *dst, const jm_mat4 *a, const jm_mat4 *b);        /* matrix*! */
/* bulk form of the matrix method transform-vectors!: dst[i] = src[i] * m */
void  jm_transform_vectors(jm_vec4 *dst, const jm_vec4 *src, const jm_mat4 *m, int n);

/* ---- quaternion (quaternion.gc) ---- */
float jm_quaternion_dot(const jm_vec4 *a, const jm_vec4 *b);                  /* quaternion-dot (4-wide) */
void  jm_quaternion_mul(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);    /* quaternion*! (Hamilton) */
void  jm_quaternion_normalize(jm_vec4 *q);                                    /* quaternion-normalize! */
void  jm_quaternion_to_matrix(jm_mat4 *dst, const jm_vec4 *q);                /* quaternion->matrix */
void  jm_quaternion_slerp(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float t); /* quaternion-slerp! (GOAL algorithm) */

/* ---- trig (trigonometry.gc) ---- */
float jm_sin_rad(float x);        /* sin-rad: GOAL Taylor poly, input in [-pi, pi] */
float jm_cos_rad(float x);        /* cos-rad: GOAL Taylor poly, input in [-pi, pi] */
void  jm_vector_sin_rad(jm_vec4 *dst, const jm_vec4 *src); /* vector-sin-rad! (4-wide poly) */
float jm_atan_series_rad(float x);/* atan-series-rad: returns pi/4 + series(x) (see .c note) */

/* ---- bounding box / geometry (bounding-box.gc, geometry.gc) ---- */
int   jm_box_inside(const jm_bbox *box, const jm_vec4 *pt);   /* box-vector-inside? (edge counts) */
int   jm_box_enside(const jm_bbox *box, const jm_vec4 *pt);   /* box-vector-enside? (edge does NOT count) */
void  jm_box_add_point(jm_bbox *box, const jm_vec4 *pt);      /* add-point! */
int   jm_sphere_box_overlap(const jm_bbox *box, const jm_vec4 *center, float radius); /* closest-point sphere/AABB test */

/* ---- reference implementations (oracle; double precision / libm) ---- */
void  jmr_vector_add(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);
void  jmr_vector_madd(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float s);
float jmr_vector_dot(const jm_vec4 *a, const jm_vec4 *b);
float jmr_vector4_dot(const jm_vec4 *a, const jm_vec4 *b);
void  jmr_vector_cross(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);
float jmr_vector_length(const jm_vec4 *a);
void  jmr_vector_normalize(jm_vec4 *a, float len);
void  jmr_vector_matrix(jm_vec4 *dst, const jm_vec4 *vec, const jm_mat4 *m);
void  jmr_matrix_mul(jm_mat4 *dst, const jm_mat4 *a, const jm_mat4 *b);
void  jmr_quaternion_mul(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b);
void  jmr_quaternion_to_matrix(jm_mat4 *dst, const jm_vec4 *q);
void  jmr_quaternion_slerp(jm_vec4 *dst, const jm_vec4 *a, const jm_vec4 *b, float t);
float jmr_sin_rad(float x);
float jmr_cos_rad(float x);
float jmr_atan(float x); /* true atan(x), for checking atan-series-rad((x-1)/(x+1)) + ... see bench */

#endif
