#pragma once
/* gklite.h as far as gk-native-sfx.c uses it, for glue_test.c. */
extern unsigned char *gk_ee_base;
#define GK_EE_SIZE 0x20000u
void gk_logf(const char *fmt, ...);
