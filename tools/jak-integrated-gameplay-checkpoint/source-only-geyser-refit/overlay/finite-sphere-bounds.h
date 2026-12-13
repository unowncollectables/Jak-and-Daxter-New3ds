#ifndef JAK_FINITE_SPHERE_BOUNDS_H
#define JAK_FINITE_SPHERE_BOUNDS_H
#include <stdbool.h>
typedef struct { float lo[4],hi[4]; unsigned valid,invalid; } JakSphereBounds;
bool jak_add_finite_sphere(JakSphereBounds *box,const float sphere[4],float margin);
#endif
