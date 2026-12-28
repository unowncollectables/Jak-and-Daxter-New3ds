#ifndef GK_NATIVE_SFX_CORE_H
#define GK_NATIVE_SFX_CORE_H
/* The game's sound effects as the PS2 plays them, in two layers:
 *
 * - the sound library's block sounds (the disc's *.SBK banks): each sound is
 *   a small program of "grains" run at 240 Hz (play a tone, wait, loop, pick
 *   one at random, start a child sound, sweep the volume, pan or pitch with
 *   an LFO, ...), with the bank's own instance limits, on SPU2-style voices;
 * - the overlord's sound list above it: 64 sounds named by the game's ids,
 *   distance falloff curves, panning around the camera, volume ramps, groups
 *   and master volumes, and the one dialogue stream.
 *
 * Written for this port from the file layout and the behaviour OpenGOAL
 * documents (game/sound/989snd, game/overlord; a reference model only,
 * nothing copied). The voice itself is the music player's
 * (gk-native-music-core.c). No libctru here: the host tests build it. */
#include "gk-native-music-core.h"
#include "gk-native-sbk-meta.h"

enum {
    GK_SFX_BANKS = 3,       /* common and two levels', as the overlord keeps */
    GK_SFX_SOUNDS = 64,     /* the overlord's list */
    GK_SFX_HANDLERS = 96,   /* those, sounds still dying away, and child sounds */
    GK_SFX_VOICES = 32,     /* the overlord gives the effects SPU voices 0x10..0x2f */
    GK_SFX_GROUPS = 16,
    GK_SFX_COMMAND = 80,    /* bytes of one sound command */
};
enum { GK_SFX_PAN_RESET = -1, GK_SFX_PAN_KEEP = -2 };
#define GK_SFX_VOL_KEEP 0x7fffffff

typedef struct {
    uint8_t *file;          /* the whole .SBK, writable: the library keeps the
                               "last one picked" of a random grain in it */
    size_t size;
    GkSbk sbk;
    char name[17];
    bool live;
} GkSfxBank;

typedef struct {
    uint8_t type, target, setup_flags;
    int16_t depth;
    int32_t next_step, hold1, hold2, range;
    uint32_t step_size, tick;
} GkSfxLfo;

typedef struct {
    bool used, done, paused, skip;
    uint32_t handle;
    uint8_t bank, group;
    uint16_t sfx, orig_sfx;         /* a branch changes the first */
    const uint8_t *cue;             /* its 12-byte record */
    uint8_t *grains;                /* 40 bytes each */
    int grain_count;
    int16_t child, sibling;         /* handler slots, -1 for none */
    int32_t orig_volume, orig_pan, cur_volume, cur_pan, cur_pm, cur_pb;
    int32_t app_volume, app_pan, app_pm, app_pb;
    int32_t lfo_volume, lfo_pan, lfo_pm, lfo_pb;
    int8_t reg[4];
    GkSfxLfo lfo[4];
    int32_t countdown, next, to_play, to_skip;
    uint32_t start_tick;
} GkSfxHandler;

typedef struct {
    GkMusVoice v;
    int16_t owner;                  /* handler slot, -1 for none */
    bool just_ended;                /* on the last sample before this tick: the library has yet to see it */
    int32_t g_vol, g_pan;           /* the tone's own volume and pan */
} GkSfxVoice;

/* What the game asks of a sound (its sound-play-parms). */
typedef struct {
    uint16_t mask;
    int16_t pitch, bend, fo_min, fo_max;
    int8_t curve, priority;
    int32_t volume, trans[3];
    uint8_t group;
} GkSfxParams;

typedef struct {
    int32_t id;                     /* the game's sound id, 0 = free */
    uint32_t handle;
    uint8_t bank;
    uint16_t index;
    int32_t new_volume, auto_time;
    GkSfxParams p;
} GkSfxSound;

/* The dialogue stream: one VAG file at a time, read by the caller into the
 * ring; hints and voices the game starts with "spool-..." names. */
typedef struct {
    bool active, paused, ready;
    bool held;                      /* PAUSE for the dialogue group in force */
    bool resume;                    /* what CONTINUE is to set going again */
    int32_t id;                     /* 1 when nothing plays, as the overlord reports */
    int32_t volume, trans[3];
    bool positioned;
    uint8_t *ring;                  /* ring_blocks * 16 bytes */
    uint32_t ring_blocks, written, read, total;
    uint32_t rate;
    int32_t h1, h2;
    int16_t pcm[28], tap[4];
    unsigned at;                    /* next sample in pcm, 28 = none left */
    uint32_t frac;
    int32_t vol_l, vol_r;
    uint32_t starved, errors;       /* samples waited for data */
} GkSfxStream;

typedef struct {
    uint32_t plays, refused_limit, refused_full, no_sound, tones, steals, dropped, voices_peak, handlers_peak, sounds_peak,
        noise, reverb_only, plugins, indirect, unknown_grains, runaway, bad_grains, auto_pitch, decode_errors,
        group_music, ticks;
} GkSfxStats;

typedef struct {
    GkSfxBank banks[GK_SFX_BANKS];
    GkSfxHandler handlers[GK_SFX_HANDLERS];
    int16_t order[GK_SFX_HANDLERS]; /* top-level handlers, oldest first */
    unsigned order_count;
    GkSfxVoice voices[GK_SFX_VOICES];
    int32_t master[GK_SFX_GROUPS];  /* 0..0x400 */
    int8_t block_reg[32];           /* registers all the banks share */
    uint32_t tick, next_handle, serial, rand_state;
    unsigned sample_phase;
    /* the overlord */
    GkSfxSound sounds[GK_SFX_SOUNDS];
    int32_t curve[16][4];
    int32_t ear[3], cam[3], cam_angle;
    uint32_t last_ear_tick;
    int32_t dialog_volume;
    GkSfxStream stream;
    GkSfxStats stats;
} GkSfx;

void gk_sfx_init(GkSfx *s);
/* Takes a .SBK image (kept by the caller, writable); false if this player
 * can't read it. */
bool gk_sfx_bank_open(GkSfxBank *b, const char *name, uint8_t *bytes, size_t size);
bool gk_sfx_bank_known(const GkSfx *s, const char *name);
/* Into the first free bank; false when all three are taken. */
bool gk_sfx_bank_add(GkSfx *s, const GkSfxBank *b);
/* Ends its sounds at once and gives the image back to be freed. */
uint8_t *gk_sfx_bank_remove(GkSfx *s, const char *name);

/* One command of the game's sound player (80 bytes), as the overlord's
 * RPC_Player acts on it. A PLAY of a "spool-" name and the music's own
 * commands are left to the caller. */
void gk_sfx_command(GkSfx *s, const uint8_t *c);
/* Group volume from outside the commands (the music's, groups 1 and 2). */
void gk_sfx_set_master(GkSfx *s, unsigned group, int32_t volume);
/* Runs the library's 240 Hz clock and adds the effects and the dialogue
 * stream to acc (interleaved stereo at 48 kHz, unclipped). */
void gk_sfx_mix(GkSfx *s, int32_t *acc, unsigned frames);
void gk_sfx_kill_all(GkSfx *s);

/* The library's calls, used by the above and by the tests. */
uint32_t gk_sfx_play(GkSfx *s, unsigned bank, unsigned index, int32_t vol, int32_t pan, int32_t pitch, int32_t bend);
bool gk_sfx_playing(const GkSfx *s, uint32_t handle);
void gk_sfx_stop(GkSfx *s, uint32_t handle);
void gk_sfx_set_volpan(GkSfx *s, uint32_t handle, int32_t vol, int32_t pan);

/* The dialogue stream. Start: the caller has the file and fills
 * ring[written % ring_blocks] on, raising `written`; `total` blocks in all.
 * Refused (false) while one the game rates higher plays. */
void gk_sfx_stream_start(GkSfx *s, int32_t id, const GkSfxParams *p, uint32_t rate, uint32_t total);
void gk_sfx_stream_stop(GkSfx *s);
/* What the game reads back: 1/1024 s played, or -1 when nothing plays. */
int32_t gk_sfx_stream_clock(const GkSfx *s);
void gk_sfx_params(GkSfxParams *p, const uint8_t *q);

/* Exposed for the tests. */
int32_t gk_sfx_falloff(const GkSfx *s, const int32_t pos[3], int32_t volume, int curve, int32_t fo_min, int32_t fo_max);
int32_t gk_sfx_angle(const GkSfx *s, const int32_t pos[3]);
void gk_sfx_stream_volume(const GkSfx *s, int32_t *l, int32_t *r);
#ifndef GK_SFX_RAND
int32_t gk_sfx_rand(GkSfx *s); /* 0..0x7fffffff */
#define GK_SFX_RAND(s) gk_sfx_rand(s)
#endif
#endif
