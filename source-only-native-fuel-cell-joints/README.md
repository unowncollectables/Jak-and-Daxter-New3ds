# Original Power Cell joint publication
This additive source candidate belongs on top of the same combined New 3DS checkout, not in a separate game build.

The live Geyser Rock Cell (original AID 18827) had a finite root and authored bobbing motion but its 1.2 m collision sphere had NaN world XYZ. Its stock sphere uses joint 3, and the port's existing native world-joint dispatcher did not admit the `fuel-cell` type. This change admits that exact type through the existing method and animation guards. The original skeleton and frame decoder determine the collider; the game still controls spawn, contact, pickup, celebration and save. No global shape fallback is added.

The source-only patch is relative to the integrated checkpoint at `2bd24e811de0b7ac67bd1610ac03cc0f041cdfcc`. The included host admission test reproduces the old omission and checks that the new admission preserves the previous four admitted types, leaves unrelated objects untouched, and does not overwrite a valid different owner or accept a malformed type. Native walkthrough and save verification are separate. No game files or runtime artifacts are part of this packet.

Azahar cold comparison on the combined candidate loaded the genuine Geyser Rock bank with all 13 earned Orbs. The original live sphere measured center `(-1207.7850, 17.7185, 992.9764)` with radius `1.2000` m, matching the game's original starting position and radius. The preceding integrated build measured NaN for all three world coordinates. This verifies the collision repair, not the full pickup, autosave, or physical-console playthrough.
