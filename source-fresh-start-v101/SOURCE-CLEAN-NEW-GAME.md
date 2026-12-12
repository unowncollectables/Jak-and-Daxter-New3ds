# Fresh New Game: original collision cache repair

The generated ARM routines temporarily reserve 32 bytes for a packed
vector transform. They write the transformed result at offsets 16–31,
but the generated reload reads the input at offset 0 and then advances
the stack by only 16. That misaligns the saved core registers and return
address. Move the stack to the initialized output before the post-increment
reload; the return then has the expected stack and the transformed value.

Apply this script to the private, original generated `gkslice.s` as a
build step alongside the earlier source changes. It checks four named
methods and all 26 precise instruction sequences, refuses unknown/already
patched layouts, and leaves all other methods untouched. Neither the
generated game assembly nor game assets are distributed here.

Exact Azahar run: title → original New Game UI → Continue Without Saving,
no existing save, no warped position. It reached the native opening state
and ran through five 450-frame observations (through frame 9205), with
no CPU exception. The original entire voiced cutscene, handoff to playable
Training, and hardware behavior are not proven by this run.
