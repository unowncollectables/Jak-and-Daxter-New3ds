# Original coastal activation and native vertical collision

The original Beach-area definitions contain both a player display boundary and
a later camera visibility boundary. Keep those separate rather than changing
the saved continue point to make the level appear. The private typed generator
now selects the original Beach load/display rows and the neighboring bea/vi1
visibility rows in source order, including their original player/camera flags.
Use its canonical DGO symbol table when the original VIS nickname "bea" is not
in the static ARM symbol list. No stage/continue values are rewritten.

In an owner-approved warp-assisted diagnostic, normal source loaded Sandover,
then the original player boundary at the north coast changed the native Beach
want flag from off to display. The originally loaded Beach level went from
loading to active, while the actor still selected Village by its current original
continue point. This proves stock display activation on the proper side, not an
unassisted playthrough or entry/ownership switch. The camera/VIS handoff and
ordinary route still need to be verified.

The separate native vertical probe reproduces a one-sided triangle height query
on the original cache. It preserves the closest hit, normal and surface bits
through the original result structure (including caller stack offsets). Host
tests cover triangle winding, bounds, nearest hit and PAT ignore bits. Azahar
observed real cache contacts and the earlier real jump and landing still work.
No hand-made floor, save changes, debug teleport code, game content, or binary is
included in this source-only checkpoint.
