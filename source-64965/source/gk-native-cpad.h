#ifndef JAK_NATIVE_CPAD_H
#define JAK_NATIVE_CPAD_H
#include <stdbool.h>
bool gk_install_native_cpad(void);
void gk_native_camera_input_init(void);
void gk_native_camera_input_scan(void);
void gk_native_camera_input_exit(void);
void gk_native_camera_input(float *x,float *y);
#endif
