#ifndef GK_NATIVE_SBK_H
#define GK_NATIVE_SBK_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { GK_SBK_MAX_TONES=16 };
typedef struct {
    const uint8_t *data;
    size_t length, sample_base, sample_size, tone_table, cue_table;
    unsigned tone_count,cue_count;
} GkSbk;
typedef struct {
    const uint8_t *adpcm;
    uint32_t blocks, delay_ticks, sample_offset;
    uint8_t center_note,center_fine,tone_gain,cue_gain;
    bool repeat;
    int8_t pitch_bend_low,pitch_bend_high;
    int16_t tone_pan,cue_pan;
    uint32_t falloff,loop_block; /* UINT32_MAX if no authentic reusable loop. */
} GkSbkTone;
/* The caller retains the immutable SBK bytes for the lifetime of this view. */
bool gk_sbk_open(GkSbk *out,const void *bytes,size_t size);
/* All accepted tones are genuine bounded type-one grains. Unsupported
 * scripting or a missing name yields zero, never a fabricated sample. */
unsigned gk_sbk_find(const GkSbk *bank,const char *name,GkSbkTone *out);
#endif
