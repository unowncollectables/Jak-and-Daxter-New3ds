# Sentinel Beach ground visible in the same source build

The original terrain was already in the image data and supported the native
player. At the test checkpoint the closest original textured surface was
2.3088 m while the live root was 2.3138 m high. Rendering without any ocean
or sky still showed a missing floor. The source inherited a PICA face-cull
mode that discarded terrain with the opposite winding. Setting two-sided
rendering for the active source gameplay viewport restores the original floor
without adding or altering any triangles, texture, or collision.

Exact Azahar A/B at the same named checkpoint, view and frame: the original
ground becomes visible under Jak and Daxter. The Field Journal and the original
wave phase path still run, both heroes are still native-owned, and the title/save
route is unchanged. No new bundle, forced warp, separate game, or release
installer is involved. Actual native hardware cost and original PS2 camera/effect
parity have not been measured. This isolated checkpoint is not a normal
Sandover-to-Beach crossing test.
