# Restore the native progress-screen close transition

Geyser Rock's original first autosave writes the save and accepts A on the New 3DS notice. The previous candidate still held the engine in progress mode afterward: the authored close sentinel is signed -1, but the generated ARM puts its 32-bit low word into a 64-bit field with a zero high word. The transition treated 0x00000000ffffffff as a positive screen number and entered that nonexistent screen instead of returning.

At the specific progress-normal enter-or-pop decision, derive the sign word from the enum's low word. Its authored domain is -1 or a small nonnegative screen index. This restores the stock pop method's decision; there are no synthetic inputs, save writes, lifecycle shortcuts, or changes to movement settings. Apply on top of the accumulated first-autosave wording and original Scout/Pontoon presentation code:

    python3 fix-progress-screen-sentinel.py previous-generated.s patched-generated.s

The patcher fails closed if the pinned generated function, comparison, or stock pop slot changes. The patched assembly recompiles and the expected ARM instruction was verified independently. An exact four-byte A/B candidate built from the previous consolidated binary is in the natural-input Geyser Rock replay. Full movement and handheld behavior are not certified by this checkpoint.
