#ifndef GK_CINEMA_VOICE_H
#define GK_CINEMA_VOICE_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
/* Takes ownership of the VAG file, if present. */
void gk_cinema_voice_start(FILE *file,const char *stem);
void gk_cinema_voice_stop(void);
void gk_cinema_voice_pump(void);
void gk_cinema_voice_exit(void);
/* Actual speech clock, extended at the same rate through a silent authored tail. */
bool gk_cinema_voice_clock(uint32_t *position);
#endif
