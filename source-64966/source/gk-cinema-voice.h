#ifndef GK_CINEMA_VOICE_H
#define GK_CINEMA_VOICE_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
/* Takes ownership of the VAG file, if present. */
void gk_cinema_voice_start(FILE *file,const char *stem);
void gk_cinema_voice_prepare(FILE *file,const char *stem);
bool gk_cinema_voice_play_prepared(void);
void gk_cinema_voice_stop(void);
void gk_cinema_voice_pump(void);
void gk_cinema_voice_loading_yield(void);
bool gk_guide_voice_available(void);
bool gk_guide_voice_start(FILE *file,const char *stem,float gain);
bool gk_guide_voice_clock(uint32_t *ticks);
void gk_guide_voice_stop(void);
void gk_cinema_voice_exit(void);
/* The dialogue volume, 0..1, for the cinematic now speaking and the next
 * ones (JAK_SFX; 0.78 until it is set, as before). */
void gk_cinema_voice_volume(float gain);
/* Actual speech clock, extended at the same rate through a silent authored tail. */
bool gk_cinema_voice_clock(uint32_t *position);
enum { GK_CINE_AUDIO_NONE,GK_CINE_AUDIO_NDSP,GK_CINE_AUDIO_CSND };
/* Borrow service ownership, not the exclusive cinematic channel. */
int gk_cinema_voice_share_device(unsigned *exclusive_csnd);
#endif
