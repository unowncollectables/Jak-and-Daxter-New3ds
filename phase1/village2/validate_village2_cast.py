#!/usr/bin/env python3
"""Village2 (Rock Village) cast validator — Build 16 prep.

Generalizes phase1/population/validate_cast_anim.py (the village1
Lane B validator) to the village2 cast: same J3DA parsing, M0/M1
provenance, bind-scale comparison, treatment A/B skinning at 5
phases against phase1/village2/village2-merc.j3dm, both
uncompensated and with the harness fold inv(main frame-0 local).

Subjects = the placed characters of placements.csv whose art groups
live in VI2.DGO (extracted into phase1/village2/artgroup/), clip =
the defskelgroup janim of each character's GOAL source.

Usage: validate_village2_cast.py [subject ...]  (default: all)
Output is plain text; the run used for cast-integration.md is saved
alongside as validate_village2_cast_output.txt.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
POP = os.path.join(HERE, "..", "population")
sys.path.insert(0, os.path.abspath(POP))

import validate_cast_anim as vc  # noqa: E402

vc.ART = os.path.join(HERE, "artgroup")
vc.J3DM = os.path.join(HERE, "village2-merc.j3dm")

SUBJECTS = {
    "sage-bluehut": ("sage-bluehut-lod0.j3da", "sage-bluehut-idle"),
    "assistant-village2": ("assistant-village2-lod0.j3da",
                           "assistant-village2-idle-a"),
    "warrior": ("warrior-lod0.j3da", "warrior-idle"),
    "gambler": ("gambler-lod0.j3da", "gambler-idle-tiptoe"),
    "geologist": ("geologist-lod0.j3da", "geologist-idle"),
    "flutflut-bluehut": ("flutflut-bluehut-lod0.j3da",
                         "flutflut-bluehut-idle-breathe"),
    "ogreboss-village2": ("ogreboss-village2-lod0.j3da",
                          "ogreboss-village2-idle"),
    "oracle": ("oracle-lod0.j3da", "oracle-idle"),
    "sharkey": ("sharkey-lod0.j3da", "sharkey-idle"),
}


def main():
    names = sys.argv[1:] or list(SUBJECTS)
    for n in names:
        j3da, clip = SUBJECTS[n]
        vc.analyse(n, j3da, clip)
    print("\nDONE")


if __name__ == "__main__":
    main()
