# Native Sandover terrain selection experiment

This work-in-progress checkpoint opens original Sandover scenery in a
separate rendering context only when the existing native player enters
Village1 after the original Training portal event. It uses the native gameplay camera path, not
the opening cutscene camera. Training assets and the game simulation
stay separate. The graphics resource is separately staged from the
owner's own game data and isn't distributed here.

The ROM-free ARM check covers exact level gating, untouched title and
Training flow, one-time loaded or missing scenery, and use of the
existing gameplay renderer. Azahar displayed original Sandover scenery
after the portal using a prefilled disposable test bank, and ordinary
controller movement changed the view. This is only the arrival area; it
does not verify the full village, player model there, or console hardware.

Assemble with ARM GNU tools and extract the `.text` shim. Pass the
hexadecimal offsets of `village_level_gate` and `village_warp_witness` (from `arm-none-eabi-nm`)
and that shim to `test_village.py`, using Python Unicorn. The private
image maker verifies its exact local parent and takes both the
`village_frame_gate`, `village_level_gate`, and `village_warp_witness` offsets.

The next optional check is Daxter's original shoulder rendering in the
Village. It reuses only the already-initialized original rig/bundle;
the stock renderer still checks the actual live actor. The ROM-free ARM
fixture passes when the resources are present and when unavailable.
Native Daxter appearance in the Sandover arrival area passed in Azahar.
