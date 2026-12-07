#pragma once
/* Build 45 — bottom-screen UI per programme-support/bottom-ui-spec.md.
   Replaces consoleInit for the harness: boot / select / load / in-game. */

#include <3ds.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	BUI_BOOT = 0,
	BUI_SELECT,
	BUI_LOADING,
	BUI_INGAME,
	BUI_PAUSED
} BottomUiState;

void bottomUiInit(int build_num);
void bottomUiSetState(BottomUiState st);
void bottomUiSetHeadline(const char* kicker, const char* headline, const char* subline);
void bottomUiSetStatus(const char* status);
void bottomUiSetLoad(float frac01, const char* c0_label, const char* c0_val,
	const char* c1_label, const char* c1_val,
	const char* c2_label, const char* c2_val);
/* Select list: up to BUI_MAX_ITEMS lines; sel is highlighted. */
#define BUI_MAX_ITEMS 10
void bottomUiSetSelect(const char* const* items, int n, int sel);
void bottomUiPresent(void);
/* Build 51: draw the menu on a C3D bottom target inside the same
   frame as the top screen. No gfxFlush / bottom swap (that is what
   rainbowed walk textures after Build 44). */
void bottomUiGpuInit(void* bottom_target);
void bottomUiGpuDraw(void);

#ifdef __cplusplus
}
#endif
