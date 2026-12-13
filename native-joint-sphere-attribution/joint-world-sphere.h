#ifndef JAK_JOINT_WORLD_SPHERE_H
#define JAK_JOINT_WORLD_SPHERE_H
#include <stdbool.h>
/* Inputs are original column-major GOAL matrices and local sphere. On
 * rejection no output bytes change. Radius is in GOAL units and is not
 * transformed by the position matrix. */
bool jak_joint_world_sphere(const float m[4][4],const float local[4],float world[4]);
#endif
