#ifndef GK_NATIVE_GAMEPLAY_AUDIO_H
#define GK_NATIVE_GAMEPLAY_AUDIO_H
#include <stddef.h>
#include <stdint.h>
void gk_training_hint_event(const char *name,uint32_t id,unsigned action,unsigned group);
void gk_training_hint_publish(uint32_t info,uint32_t last_movie);
void gk_native_sfx_player(const void *bytes,size_t len);
void gk_native_sfx_loader(const void *bytes,size_t len);
void gk_native_sfx_pump(void);
void gk_native_sfx_exit(void);
#endif
