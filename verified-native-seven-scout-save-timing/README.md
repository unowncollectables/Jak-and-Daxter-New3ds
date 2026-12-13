# Scout Fly autosave ordering

The original autosave notice is first-use only. In the original game
save implementation, the normal auto-save completion path presents the
blocking notice only when the autosave count is one. A later successful
autosave should not wait for that popup.

The final Scout Fly completes its shared task and triggers the original
Power Cell autosave. At that moment, the parent crate can still be recorded
as broken rather than fully finalized: in this test, its original
entity-perm record held user byte 0 = 1 and flags 0x30, while the task mask
was already 0x7f and the Cell complete. Original crate initialization
interprets user byte 0 >= 1 as already broken. This differs from an intact
crate at zero. It does not, by itself, prove what draws or collides after
walking all the way back to the site.

The following checks are intentionally separate: first-use autosave notice,
native restart counts and control, final crate revisit, and playback of
the seventh-Fly Cell reward animation and audio. No core gameplay, save
format, or actor flags were changed. Only authored source is included.

## Verified cold launch

A fresh launch of the same integrated Azahar candidate selected original
File 3. The game restored 2 Cells, 13 Orbs and 7 Flies, and normal input
moved Jak about 1.9 m afterward. The native save used for this restart was
a separate unchanged copy. Its inline native autosave count is 2, so the
first-save popup was not expected on this reward. The final crate's broken
record survived; the restart did not visit its distant location or confirm
there was no active collectible at the old site. This checkpoint does not
assert physical New 3DS operation or matching reward footage.
