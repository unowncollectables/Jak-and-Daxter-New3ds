#ifndef JAK_NATIVE_JOINT_MATRIX_H
#define JAK_NATIVE_JOINT_MATRIX_H
#include <stdbool.h>
bool jak_compose_original_joint(float out[4][4],const float parent[4][4],
                                const float parent_scale[4],const float transformq[3][4]);
#endif
