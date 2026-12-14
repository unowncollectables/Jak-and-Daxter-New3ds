# Preserve the source actor handle for Precursor Orb counts

Apply these patches in order after the native Field Journal save prompt:
`gklite.c.diff`, then `gkslice.s.diff`. The original pickup event carries
a process slot and a PID. Preserve both on ARM when the native fact owner
calls the stock money method. Compare the original PID against the current
slot, its back-pointer, and the process ancestry. A missing or expired handle
still cannot receive lifetime or area credit. Wallet updates, the retail
level remap, actor lifecycle, and save encoding are unmodified.

The exact integrated native executable
`5b72c5ad02415ba39f2209e9e0febcba3d1fafa1bd621d237292f1f63d939344`
cold-loaded the previously played File 3 in Azahar. Using ordinary controls,
the run walked the original Sentinel Beach ground to Orb AID 2230. No warp,
prefilled amount, or injected pickup was used. All three native counts went
from 0 to exactly 1 at the same contact, and the original Orb's collected
flag was set. Baseline comparison: the wallet counted 1 while the lifetime
and Beach totals remained 0. No physical hardware test or game assets are
included here.
