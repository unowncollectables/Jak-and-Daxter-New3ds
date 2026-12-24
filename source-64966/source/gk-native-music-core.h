#ifndef GK_NATIVE_MUSIC_CORE_H
#define GK_NATIVE_MUSIC_CORE_H
/* The port's own player for the game's music files (the disc's *.MUS):
 * an SBv2 sound bank (programs, tones, PS2 ADPCM samples) with one MIDI
 * sequence ("MID ") or a set of segments driven by the adaptive-music
 * commands embedded in them ("MMID"), as the PS2 game's sound library
 * plays them on the IOP. Written for this port from the file layout and
 * the behaviour OpenGOAL documents (game/sound/989snd, used as a reference
 * model only; nothing is copied). No libctru here: the host tests build it.
 *
 * Output is 48000 Hz stereo, the SPU2's rate; the sequencer runs at 240 Hz
 * (every 200 samples), as the library does. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { GK_MUS_VOICES = 48, GK_MUS_TRACKS = 16, GK_MUS_RATE = 48000, GK_MUS_TICK_SAMPLES = 200 };
enum { GK_MUS_PAN_RESET = -1, GK_MUS_PAN_KEEP = -2 };
#define GK_MUS_VOL_KEEP 0x7fffffff

typedef struct {
    const uint8_t *file;   /* the whole .MUS, kept by the caller */
    size_t size;
    const uint8_t *bank;   /* SBv2 chunk */
    size_t bank_size;
    const uint8_t *samples;
    size_t samples_size;
    const uint8_t *midi;   /* the "MID " or "MMID" block */
    size_t midi_size;
    bool multi;            /* MMID */
    unsigned sounds, progs, segments;
    uint32_t first_sound, first_prog, midi_id;
} GkMusBank;

typedef struct {
    const uint8_t *tone;   /* 24-byte tone record */
    const uint8_t *sample; /* its ADPCM blocks */
    const uint8_t *sample_end;
    int8_t prog_vol, tone_vol, center_note, center_fine, pb_low, pb_high, priority;
    int16_t prog_pan, tone_pan;
    uint16_t adsr1, adsr2;
} GkMusTone;

typedef struct GkMusTrack {
    bool live, complete, paused;
    unsigned segment;
    const uint8_t *start, *ptr, *end;
    uint8_t status;
    uint32_t tempo, ppq;
    uint32_t countdown; /* 240 Hz ticks to the next event */
    int32_t tick_error; /* carried rounding, in hundredths of a MIDI tick */
    int8_t repeats;
    uint8_t program[16];
    int8_t chanvol[16];
    int16_t chanpan[16];
    int16_t bend[16];
    bool mute[16];
} GkMusTrack;

typedef struct {
    int phase;          /* 0 off, 1 attack, 2 decay, 3 sustain, 4 release */
    int32_t level, target;
    uint32_t counter;
    int shift, step;
    bool exp, decrease;
} GkMusEnv;

typedef struct {
    bool on, keyed_off, paused;
    uint32_t serial;
    int track;          /* index of the track that keyed it on */
    uint8_t channel, note, velocity, group;
    GkMusTone tone;
    const uint8_t *block, *loop;   /* current block, loop start block */
    uint8_t header, flags;
    unsigned nib;       /* next nibble in the block, 0..27 */
    int32_t h1, h2;
    int ahead;          /* samples the SPU has read past this one */
    int16_t ring[4];    /* last four decoded samples, newest last */
    uint32_t frac;      /* 12-bit position fraction */
    uint16_t pitch;
    int32_t bend, pmod;
    int32_t base_l, base_r;  /* before the group volume */
    int32_t vol_l, vol_r;    /* applied */
    GkMusEnv env;
} GkMusVoice;

typedef struct {
    uint8_t basis, count;
    uint8_t channel[16], lo[16], hi[16];
} GkMusGroup;

typedef struct {
    uint32_t notes, reverb_only, voices_peak, steals, bad_events, controllers_other, ame_ops, segments_started,
        loops, decode_errors, ticks, cut;
} GkMusStats;

typedef struct {
    const GkMusBank *bank;
    bool playing, paused, ame;
    int sound_vol, sound_pan, vol, pan;
    int8_t sound_repeats;
    uint8_t group;
    uint8_t excite;
    uint8_t reg[16];
    GkMusGroup groups[16];
    const uint8_t *macro[16];
    GkMusTrack tracks[GK_MUS_TRACKS];
    GkMusVoice voices[GK_MUS_VOICES];
    int32_t master[16];     /* group master volume, 0..0x400 */
    unsigned sample_phase;  /* samples since the last sequencer tick */
    uint32_t serial;
    GkMusStats stats;
} GkMusPlayer;

/* Checks and indexes a .MUS image; false if it is not one this can play. */
bool gk_mus_open(GkMusBank *bank, const void *bytes, size_t size);
void gk_mus_init(GkMusPlayer *p);
/* snd_PlaySoundVolPanPMPB(bank, sound, vol, pan, 0, 0). False if the
 * sound is not a MIDI or adaptive-music sound of this bank. */
bool gk_mus_play(GkMusPlayer *p, const GkMusBank *bank, unsigned sound, int vol, int pan);
void gk_mus_stop(GkMusPlayer *p);   /* end every track and its voices */
void gk_mus_kill(GkMusPlayer *p);   /* silence at once (bank going away) */
void gk_mus_set_volpan(GkMusPlayer *p, int vol, int pan);
void gk_mus_set_register(GkMusPlayer *p, unsigned reg, uint8_t value);
void gk_mus_set_master(GkMusPlayer *p, unsigned group, int volume);
void gk_mus_pause(GkMusPlayer *p, bool paused);
/* True while a track still runs or a voice still sounds. */
bool gk_mus_active(const GkMusPlayer *p);
/* Mixes `frames` stereo frames (interleaved L, R) into out, replacing it. */
void gk_mus_render(GkMusPlayer *p, int16_t *out, unsigned frames);

/* The same, added to acc unclipped; gk_mus_clip writes the 16-bit output. */
void gk_mus_mix(GkMusPlayer *p, int32_t *acc, unsigned frames);
void gk_mus_clip(int16_t *out, const int32_t *acc, unsigned frames);

/* One voice, shared with the effects player (gk-native-sfx-core.c). */
bool gk_mus_tone_read(const uint8_t *record, const uint8_t *samples, size_t samples_size, GkMusTone *t);
uint16_t gk_mus_voice_pitch(const GkMusVoice *v);
void gk_mus_voice_key_on(GkMusVoice *v);
void gk_mus_voice_key_off(GkMusVoice *v);
void gk_mus_voice_off(GkMusVoice *v);
unsigned gk_mus_voice_mix(GkMusVoice *v, int32_t *acc, unsigned n, uint32_t *errors);

/* Exposed for the host tests. */
uint16_t gk_mus_note_pitch(int center_note, int center_fine, int note, int fine);
void gk_mus_make_volume(int sound_vol, int vel_vol, int pan, int prog_vol, int prog_pan, int tone_vol,
                        int tone_pan, int32_t *l, int32_t *r);
int32_t gk_mus_group_volume(int32_t v, int32_t master);
#endif
