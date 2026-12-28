/* gmath.h -- Build 40 / PROPER-3 game-math checks (AI-assisted) */
#pragma once
#include <stddef.h>
#ifndef PROPER3_GMATH_CHECKS
#define PROPER3_GMATH_CHECKS 28 /* == entries in gmath_cases.h (checked at runtime by gmath_count) */
#endif
int gmath_check(int idx, char* line, size_t n); /* 1 = PASS; line ends in verdict=... */
