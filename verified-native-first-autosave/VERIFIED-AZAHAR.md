# First Power Cell autosave verified in the combined build

The source-rebuilt cumulative New 3DS candidate and the played candidate were identical (SHA-256 ba1a62c946975db75114d17aa849c71aca4db6cb7b39cb6730cb1cc8ccacc72e). The same build includes the original Scout/Pontoon presentation work and the stock autosave transition fix.

- Start from a disposable save with one originally earned Geyser Rock orb, zero Power Cells and no Scout Flies. Load from the original title menus. Play the route with ordinary controls: no warps, forced targets, or seeded rewards.
- Earn the first original Power Cell (actor 18827) and reach five Orbs. The original reward audio finished all 345,912 decoded samples. The game displayed the “Saving to your New 3DS” state, wrote generation 2, then displayed “Saved to your New 3DS.”
- Press ordinary A. The real progress process went away, its Journal prompt disappeared, original game mode returned and the Circle Pad moved Jak 0.448 m in the first test pulse. The running route then advanced more than 8 m toward the next original collectible.
- Cold-start the **same** cumulative executable against a copy of that earned bank. Select the slot normally; it restores one Cell and five Orbs, and the old Cell stays collected. The saved bank passed the integrity check and remained unchanged by load.

This is Azahar evidence only. The initial Scout Fly run reached the next path but exposed a QA steering guard with an unusually steep game camera. The collection, later progression and physical New 3DS behavior are not certified by this checkpoint. No executable, save, footage, retail assets, or raw run logs are bundled.
