# Original Sandover whole-draw culling: native framebuffer A/B

This opt-in test uses the existing port's actual Citro3D stage loader and scene renderer. The privately rebuilt Sandover packet matches Build 64864 exactly (SHA-256 4aec28bdba5d7c9c21eb15b789333b33fb31e1fd99d9482f92f3c7747ef5bfbf). The owner-local D1/D2 camera files also match that build's manifest. No assets, game saves, title executable, or captures are included here.

For this test only, add the '.inc' before the 'int main' definition in a disposable copy of the cumulative runtime and invoke 'cull_private_picture_qa(); return 0;' immediately before 'JakWitnessInit' and only after the existing log was opened. Never put this harness into the packaged build. It loads the scene alone, disables animated cast and leaves live game state untouched. It renders one real frame per toggle and awaits vblank between test changes; its single-frame tick samples are not a benchmark.

Capture top-screen RGB from Azahar with software graphics, 400 x 480 stacked native output. Boot for 230 frontend steps and capture frame 229. Each test command drives A or Right for six steps, then idles for eight, then captures a frame. The ordered controls are A, A, Right, A, A, Right, A, A, Right, A. A toggles the new culling path; Right chooses the next original camera while retaining the cull setting. Read the normal game log and run 'verify-cull-framebuffer.py SHOTS GAME_LOG'.

Four frames match at all 96,000 pixels with culling on or off. This establishes the native implementation preserved these actual static pictures while sending less geometry. It does not establish unrestricted camera safety on all levels, explain animations or stutter, measure handheld FPS, or replace a normal route replay and a physical New 3DS test.
