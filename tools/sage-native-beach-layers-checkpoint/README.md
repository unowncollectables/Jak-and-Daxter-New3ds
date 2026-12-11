# Original static sky and sea in the Sequence E Beach cutaway

The bounded cutaway context uses the owner's authentic Beach roof texture,
the original still mid-ocean mesh (at original world coordinates) and
unchanged original terrain. The screen no longer clears to black behind the
terrain for the sampled shore/lighthouse view. The dome is a bounded static
translation/size adapter for this cutaway camera path, not the original
weather/time model. The underlying ocean is still a flat original mid-mesh;
there is no wave animation, original reflection shader, or claim of hardware
completion. Some terrain/culling gaps remain in other camera angles.

Use the exact qualified native trio/Beach alias CXI and the game's own local
resources. With Python/Numpy, use `merge_scene_e_beach_layers.py` against
`beach-original-cut.j3dl`, `beach-original-sky-roof.j3dl` and
`beach-original-ocean-mid.j3dl`, in that order; stage its output as the
private Scene E test copy of `beach-original-cut.j3dl`.
The merge checks that the original Beach terrain's vertices, textures and index/draw ordering
survive unchanged apart from the required rebasing. Only assets already
provided by the owner are ever used.

The exact private Azahar route showed the recovered sky and static sea,
the original animated actors, normal voiced cutscene return and working
controls. The V3 Field Journal is unchanged. No original user saves,
3DS hardware, release, or main were touched. Don't commit the output,
original input files, game data, derived archives, test logs, or screenshots.
