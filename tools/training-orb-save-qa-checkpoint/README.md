# Geyser Rock Orb save/load QA

The exact private build from the previous Orb lifetime checkpoint was
tested with normal controls and genuine disposable generation-5 inputs.
After obtaining the Orb normally, the original menu flow saved to
previously empty slot 2. The save call returned success for generation 1.
The native bank's checksum and stock wallet, lifetime, and Geyser Rock
records each verified one. No existing seed bank changed.

A separate cold launch loaded a copy of the actual new bank with the
original title flow. The three native counters and Journal stayed at
one. Walking and jumping through the original spot again did not award
another Orb, play another Orb cue or recreate the collected actor.

The original pause and save menus currently render mostly black in this
port. The native menu controls and bank operations worked in Azahar,
but this is not a usable menu rendering or a hardware qualification.
Only run the bank reader on a copy. No binary, artwork or save is
included here.
