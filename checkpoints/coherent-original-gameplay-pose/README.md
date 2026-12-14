# Render gameplay from the original blended hero packets

Apply after the original Training action track checkpoint. Copy the
two native draw-pose includes into source/, then apply the patch with
patch -p1. The two test files can be built on the host with the existing
source/native-joint-matrix.c and its header on the include path.

The stock game evaluates different channels and scale-compensation
flags within one pose. The old native publisher left some specialty
weighted matrices empty, and the older converted fallback did not carry
the fourth scale component. In particular, the converted Daxter
ground-pound clip could compound shoulder and elbow stretch to almost
20 metres on the legacy CPU path.

Jak's draw copies the current original blended frame, checks current
actor/scene/animator identity, and rebuilds a coherent parent hierarchy
without touching gameplay or collision memory. Daxter's candidate uses
the original remapped sidekick channels and compensation flags, and
leaves the existing rider placement in charge of the sole world
attachment. Neither candidate introduces new authored poses or
animation timing; unsupported data falls back to the earlier paths.

ARM and sanitizer tests passed, including rejection of stale channels
and a compensated child inheriting translation but not cumulative arm
stretch. Jak's coherent body packet was observed in live Azahar during
a normal Geyser Rock action run. Validate Daxter's rendered poses,
first-area progression, and performance on physical New 3DS before
including the entire candidate in an installable package.

No game binaries, art assets, rendered frames, or saves included.
