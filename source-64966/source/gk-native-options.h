#pragma once
#include <stdint.h>
/* What the game's option menu and save files ask the console for. */
void gk_native_options_register(void); /* with the other kernel calls */
/* Before each frame of the game: JAK_PS2_MENU's part (see the .c file). */
void gk_native_options_frame(void);
/* The PS2 picture's place on the 400x240 top screen for what the game draws
 * in its own pixels (HUD, menus, text): 4:3 in the middle, or the whole
 * screen when the player picked 16:9. */
void gk_hud_window(float *left, float *width);
/* "Center screen", in top-screen pixels: right and down. */
void gk_screen_shift(int *x, int *y);
