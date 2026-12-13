# Repair the canonical vector-length binding at the Blue Eco approach

On the exact recovered cumulative foreground build, a sequence of
ordinary inputs reached an active, authored Geyser Rock Blue Eco
actor. The late QA continuation used a previously played emulator
state, not manually assigned coordinates. Its next original route
input faulted at an indirect call inside vector-normalize-copy!: the
first function value cell contained a native actor-like address rather
than the compiled vector-length entry. An exact Blue charge and normal
handoff remain unproven. No ownership or disk-save data was changed.

The new source-only applicator binds only the canonical, immutable
vector-length *function value loads* to the already generated ARM
intrinsic in the same GOAL calling convention. It retains the original
startup assignment and the exact compiled vector arithmetic. It does
not add a fake charge, admit an actor, write a position, or add runtime
test hooks. The original GOAL source has no dynamic replacement of this
math function. The producer of the overwritten low cell is not proven;
this avoids a concrete invalid indirect branch, not all possible
symbol corruption.

Apply after v180 / v181 to the matching private generated gkslice.s:
    python3 bind-authored-vector-length.py OLD_GKSLICE NEW_GKSLICE
Keep both private. Exactly 164 load sites are adjusted and one boot
store remains untouched. Native ARM linking succeeded on the cumulative
original-ambience build, with same source and art options. This checkout
does not ship the generated assembly or a build. A normal-controls
emulator replay is queued behind original opening verification.
