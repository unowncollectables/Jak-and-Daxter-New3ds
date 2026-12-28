#ifndef JAK_SPHERE_PRIMITIVE_RESPONSE_H
#define JAK_SPHERE_PRIMITIVE_RESPONSE_H
#include <stdint.h>
/* Original collide-tri-result layout: three points, intersection, normal, PAT. */
typedef struct { float vertex[3][4], point[4], normal[4]; uint32_t pat; } JakSphereHit;
_Static_assert(sizeof(JakSphereHit)==84, "collide-tri-result size");
/* Negative on miss. Does not touch the output on miss. */
float jak_solve_sphere_primitive(const float moving[4],const float direction[4],
                                 const float fixed[4],float best,uint32_t action,
                                 uint32_t pat,JakSphereHit *output);
#endif
