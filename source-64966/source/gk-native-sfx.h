#ifndef GK_NATIVE_SFX_H
#define GK_NATIVE_SFX_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
/* JAK_SFX (needs JAK_MUSIC): the game's sound effects and spoken hints as
 * its overlord plays them, by the port's own player (gk-native-sfx-core.c),
 * mixed with the music into the one output gk-native-music.c opens. The
 * game's calls come in through gk-native-gameplay-audio.h, as before. The
 * disc's *.SBK banks are read from sdmc:/jak3ds/ or its SBK/ folder; a
 * spoken hint from sdmc:/jak3ds/VAG/<NAME>.VAG or, failing that, from the
 * disc's own VAGWAD.<language> and VAGDIR.AYB in the same folder. */

/* For gk-native-music.c. Adds stereo frames to acc (mixer thread). */
void gk_native_sfx_mix(int32_t *acc, unsigned frames);
/* Files: bank loads and the voice stream (loader thread). True if more is
 * to be done at once. */
bool gk_native_sfx_files(void);
/* The music's volume, which the library also gives effects of its groups. */
void gk_native_sfx_music_volume(int32_t volume);

/* For the game's side. */
/* A cinematic's own voice is running: it ends a hint and keeps new ones out,
 * as its higher priority does on the PS2. */
void gk_native_sfx_movie(bool running);
bool gk_native_sfx_speaking(void);
/* Writes the running hint's clock and id to *sound-iop-info* at `info`, and
 * once more when it has ended. True if it wrote. */
bool gk_native_sfx_publish(uint32_t info);
/* A cutscene's voice in the disc's own VAGWAD, standing at its VAG header:
 * the file of the language picked on the menu, if the card has it, or (with
 * `english`) VAGWAD.ENG, for a voice that has no single .VAG file. */
FILE *gk_native_sfx_movie_file(const char *stem, bool english);
/* Tells the Training guide the game itself says one of its lines. */
void gk_training_hint_spoken(const char *name);
#endif
