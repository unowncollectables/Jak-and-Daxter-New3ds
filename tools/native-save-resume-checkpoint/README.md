# Native return to gameplay after saving

The original save did complete, but its native progress menu entered an
invalid screen instead of popping the native stack. Read-only Azahar
observations showed the transition's next screen was the game's invalid
sentinel encoded with a low word of all ones and a zero high word. The
compiled signed comparison treated that pair as positive; the stack remained
two deep, and the game was still paused. The same problem existed without the
new menu overlay.

The exact-image adapter normalizes the sentinel in the compare register only
and preserves the stock enter/pop paths and all save, transition, control and
rendering behavior. It checks three original words, the exact input digest and
surrounding native calls, and proves that no other program bytes changed.
Valid native screen identifiers retain their original signed compare. The
135-case ARM fixture covers the bad representation, the correctly signed
sentinel and controls for valid values and unrelated bit patterns.

An ordinary Azahar run entered the native Save screen, selected an empty
Slot 2, wrote a valid bank, returned to Options, used the real Back option to
reach pause, and resumed with START. Jak walked more than one meter in the
rendered world without restarting. The two original disposable slot banks
and newly written Slot 2 stayed byte-identical through the exit and movement.
No physical New 3DS test is implied.

This folder holds authored source only. Its probe expects the isolated QA
frontend's read-only progress snapshot command and private inputs; no game
files, images, logs, emulation system files or save data are included.
