# Proposal: B73 bridge pointer convention (patch against spike2-b71 gklite.c)

Implements the B72-convicted fix: `bridge_new` / `bridge_new_method` allocate
size+4 for `basic` types, stamp the type at base, return base+4 (structures
unchanged). Untested: no ARM toolchain, ISO or qemu gate in the cloud session
(only a host `gcc -fsyntax-only` pass). Not a build; the B73 lane stays Ghost's.

Still to do per the B72 worklog: audit other basic-returning paths
(bridge_pool_alloc / bridge_kmalloc / kmalloc4 return raw payloads and are
callers' to tag), un-deny the five DEFER_DENY globals as a boot retest, raise
GK_STATIC_REGION (1,412 B headroom), and fix the do-joint-math! BADTYPE.
Gates: qemu hostgate ALL-PASS + Azahar visual gate before hardware.
