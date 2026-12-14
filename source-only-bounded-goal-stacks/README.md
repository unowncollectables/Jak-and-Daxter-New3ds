# Keep native GOAL physics dispatch alive under CPU heap pressure

An exact played Geyser Rock run froze the player after the upper spikes.
Read-only examination found ongoing world ticks, intact controls and finite
unchanged velocity but no native player post record. The original guest log
repeated "GK thread STACK-OOM" while 157 host stacks were live and no stack
was reusable. The previous collision-normal correction is useful separately
but not sufficient to fix this allocation failure.

Prefer an already allocated idle/retired thread stack before a new one.
If the application heap cannot allocate the original 64 KiB stack, fall
back to allocating the same size and alignment from linear memory, with
a cumulative 4 MiB spill limit and no allocation below an 8 MiB linear
free-space threshold. Existing stack sizes and heap split are unchanged.

The isolated C test checks normal allocation, pressure fallback, the GPU
reserve, the cumulative cap and failure accounting. The New 3DS artifact
compiles; the subsequent cold and normal Azahar tests need verification.
This is source only, not a retail asset, user save or installer.
