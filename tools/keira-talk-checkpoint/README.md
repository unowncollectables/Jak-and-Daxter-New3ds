# Workshop: native Talk and cutscene request checkpoint

In the same-image isolated Azahar workshop test, the original Assistant
process was alive but the world sphere used by stock Talk contained NaN
positions. The authored local collision primitive and Keira's world root
were intact. Temporarily select the engine's native root-relative transform
mode (-2) only for that exact Assistant primitive. The stock collision
update produces the real 1 m sphere at the authored workshop location.

Pressing normal New 3DS B (original GOAL Circle) then advances the actual
Assistant into her talking state and requests chunk 0 of `ASIBESWI.STR`.
That stream and matching original English voice audio are not part of the
provided test files; neither playback nor physical console behavior has
been verified. No quest, save, or input was synthesized. The host diagnostic
mirrors the port's existing stream-name log, not the stream contents.

`build_workshop.sh` builds the exact-preview warm instrumentation and a
separate development candidate. The candidate proposes an automatic
Assistant-only activation and stock relative collider fallback below 6 m;
this checked-in checkpoint does not certify the whole cold route. The cold
run confirmed Training portal and Samos's original voiced scene; a balcony
route retry is independent of the workshop checkpoint. The candidate is
not a general cast loader, release, installer, or change to main.
No proprietary inputs are supplied. See the adjacent workshop diagnostic
for exact preview and mounting requirements; never use someone’s active save.
