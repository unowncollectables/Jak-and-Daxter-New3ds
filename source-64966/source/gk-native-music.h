#ifndef GK_NATIVE_MUSIC_H
#define GK_NATIVE_MUSIC_H
#include <stdbool.h>
#include <stddef.h>
/* JAK_MUSIC: the game's music, as its overlord plays it: the loader's
 * LOAD_MUSIC / UNLOAD_MUSIC, the player's SET_FLAVA, SET_MASTER_VOLUME and
 * PAUSE/CONTINUE/STOP_GROUP, sound 0 of the music bank started (and
 * restarted when it ends) with a fade-in, the flava written to adaptive-
 * music register 0 on every player call, and the fades the overlord runs
 * on vblank (in by 1/64, out by 1/128 a 60 Hz tick). Played by the port's
 * own player (gk-native-music-core.c) into one NDSP channel from a mixer
 * thread. The disc's <NAME>.MUS files and TWEAKVAL.MUS are read from
 * sdmc:/jak3ds/ (or its MUS/ folder). */
void gk_native_music_rpc(unsigned port, const void *bytes, size_t len);
void gk_native_music_pump(void);
void gk_native_music_exit(void);
/* Opens the output and starts the mixer if that has not been done (JAK_SFX
 * mixes its sounds there too); false if there is no sound device. */
bool gk_native_music_output(void);
/* A core other than the game's own that this process was granted (-1:
 * none): the mixer runs there, so the music costs the game's core nothing. */
void gk_native_music_set_core(int core);
#endif
