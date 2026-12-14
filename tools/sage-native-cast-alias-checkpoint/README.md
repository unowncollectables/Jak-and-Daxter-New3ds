# Exact body-pose aliases for the Scene E test candidate

Use the native V3 trio and original Beach route. Sage continues to load and
play all thirteen of his original clips. Jak's populated bone transforms and
both authored frame matrices are bit-identical at every frame from chunks
2 through 12. Daxter's are likewise identical in chunks 6 through 12. The
adapter keeps their representative static skeletal clips in their independent
render slots rather than reloading the same pose 16 times. The stock animation
clock can safely wrap only these all-identical clips. Ordinary gameplay, Sage
animation, the original camera, all streamed scene chunks, and HUD are unchanged.

This is a scoped bone-only optimization. It does **not** alias facial or eye
animations, or assert that they are implemented. Do not reuse these cutoffs
for any other animation, actor, revision, or face/eye renderer.

`verify_pose_aliases.py` compares every original TQ and every element of both
matrix channels, including float bit patterns, from the authorized private
J3DA files. Run with the project's `phase1/artgroup/validate_hero_anim.py` on
PYTHONPATH and the authored private clip folder as argument. Native ARM
selection and fallback are tested by `test_trio_beach_arm.py`.

One full Azahar comparison on the same earned portal route loaded 39 versus
23 actor pieces, preserved the native trio/Beach visuals and return-to-play,
and logged 14 versus 10 recoverable cutscene audio underruns. Guest frame
counts can vary between cold runtime launches. This is not zero stutter,
physical New 3DS proof, a full performance regression suite, or an installer.
The original sky/water look and face-animation passes remain pending.
