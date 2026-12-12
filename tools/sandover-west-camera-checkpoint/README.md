# Sandover west walkway render-camera clearance

The original railing hid Jak on the descending west walkway from the
existing 18 m camera recovery. An original collision segment trace
identified two panels on the obstructed view at the settled endpoint.
The fix shortens the eye-to-focus arm toward 6 m within that specific
outside corridor, feathering at its boundaries. It keeps the stock
focus and the stock view direction. This does not change the gameplay
camera data, input mapping, floor collision, rails, saves, or cutscene.

The camera calculation is normally compiled ARMv6K C with an isolated
renderer adapter. The exact test adapter is only for the private
combined Azahar preview, still not a handheld packaging method. This
checkpoint does not include game inputs, assets, binaries or saves.

Use the local devkitARM GCC to compile village_west_clearance.c with
-march=armv6k -marm -mfpu=vfp -mfloat-abi=hard -Os -ffp-contract=off,
assemble lens_adjust.S, link with west_camera.ld and extract its .text.
The byte-exact candidate patch requires the verified private lens image
ed73b4ff66bc89ec30fa0dc995d727904c4aa0db2e64333e3b3f94a8cc7f0337.
The candidate used for the native test was
3aa38429a19daa87c6c786518a4bed30b1a197fb4a4b5d1c29843aa9b7f893c8.

Eight ARM fixtures check full and feathered adjustment, non-Village
behavior, unchanged focus/VFP/arguments, and invalid camera vectors.
With the original finished Sage sequence and ordinary west walkway
controls, native Azahar closed 0/0. The final position was within
0.0133 m of the original comparison. The relevant ray had two original
collision intersections before the correction and none after it;
Jak is visible in the exact adjusted native frame. The original floor
and rails still render, the paired Journal is pixel identical, the
disposable saves are byte identical, and the original Sage dialogue
finished without a logged recovery/restart. The feather entry still
has two intersections at one sampled pose. This is a scoped walkway
change, not a claim that every camera pose or hardware is qualified.
