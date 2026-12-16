# Geyser Rock water-effect inputs

The physical water volume and Jak’s swim/jump are separate from sprite effects.
Stock water-control creates splash trackers through groups 40 and 41, and
launches water-ring, wake, and drop particles separately. The four source
textures for that path are lakedrop, water-wave, water-splash, and water-ring;
the earlier nine-texture static Training effects manifest only has water-ring.

Run `python -B pack-original-water-effect-textures.py textures/effects water-effects.j3fx`
with a private OpenGOAL v0.3.6 North American Rev 1 GAME.CGO texture extraction.
Keep the generated pack local. Two existing owner-local export lanes produced
identical 53,320-byte packs; eleven malformed packs were rejected and an
existing output was left untouched. This is not shipped in QA 64904.

The diagnostic pond replay confirmed the live original volume’s particle
enable bits were set at wet contact, so flipping the flags would not restore
the visuals. Replay startup reports that the generic particle launcher is a
stub; those capped logs do not prove whether individual pond calls reach it.
Next native checkpoint: trace splash tracker birth, its selected stock group
and callback, and launcher slot emission before enabling textured draws.
Do not treat prepared textures or mesh ripples as rendered stock splashes.
