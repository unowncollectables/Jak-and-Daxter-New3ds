# Build 45 worklog — bottom UI + game-first menu

Dec 6, 2026. Tree `phase1/spike2-b45` (copy of spike2-b44). AI-assisted.

## Why
B44 canary proved the TEXPROBE overlay never presents (backdrop-gap
stayed clear colour). Nate wants menus / real-game feel instead of
another probe discriminator. The shared bottom-screen UI spec
(`programme-support/bottom-ui-spec.md`) already named Jak's next
UI-facing build.

## Changes
1. `source/bottomui.c/.h` — soft-drawn BGR8 bottom UI: Jak teal
   gradient, wordmark, status strip, reserved KEYS pill, loading bar
   + counters, select list. Replaces `consoleInit`.
2. Selector — Walk first, flights next, PROPER last as debug.
   Driven through `bottomUiSetSelect`.
3. Load progress — `bottomUiSetLoad` instead of console printf.
4. TEXPROBE parked — `#define TEXPROBE_ENABLE 0`.

## Ship
Version 45.0.0, TID `0004000004A4D000`. Gate ALL-PASS. SD unchanged.
Card: `builds/TEST-CARD-BUILD45.md`. SHA1 in `builds/JakP0-Build45.cia.sha1`.
