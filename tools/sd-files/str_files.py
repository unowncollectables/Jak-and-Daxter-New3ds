#!/usr/bin/env python3
"""Puts the disc's streamed scenes on the SD card's folder.

  str_files.py DISC SD            copies what is missing
  str_files.py --check DISC SD    only says what is missing

DISC is the extractor's copy of the owner's disc (iso_data/jak1, which
tools/bg3/make-bg3.sh leaves behind; its STR folder may be given as well), SD
the folder that goes to sdmc:/jak3ds. The game asks for a talk or cutscene by
<NAME>.STR and the port reads it from sdmc:/jak3ds/<NAME>.STR (STRRPC in the
log). The SD set grew scene by scene, so every scene nobody had needed yet
was missing: in run 7 the first words of the mayor, the sculptor, the farmer,
the explorer, the fisherman and the bird lady, the boat to Misty, the oracle
and the Beach's cannon. This copies all of the disc's (197 on the NTSC one).

Files already there are compared and left alone; one that differs is named.
SAISB.STR, which the opening also asks for, is on no disc: the original game
asks the Sage for a scene that is the human Daxter's (SIHISB), gets nothing
and goes on, so its STRRPC ERROR is right. These files are the game's: never
commit them."""
import filecmp
import os
import shutil
import sys


def main(argv):
    check = argv[1:2] == ['--check']
    if len(argv) != 3 + check:
        raise SystemExit(__doc__)
    disc, sd = argv[-2:]
    if os.path.isdir(os.path.join(disc, 'STR')):
        disc = os.path.join(disc, 'STR')
    names = sorted(n for n in os.listdir(disc) if n.upper().endswith('.STR'))
    if not names or not os.path.isdir(sd):
        raise SystemExit(f'no .STR files in {disc}' if not names else f'no folder {sd}')
    have = {n.upper(): n for n in os.listdir(sd)}
    missing, differ, size = [], [], 0
    for n in names:
        src = os.path.join(disc, n)
        if n.upper() not in have:
            missing.append(n)
            size += os.path.getsize(src)
            if not check:
                part = os.path.join(sd, n.upper() + '.part')
                shutil.copyfile(src, part)
                if not filecmp.cmp(src, part, shallow=False):
                    raise SystemExit(f'{n}: the copy differs')
                os.replace(part, os.path.join(sd, n.upper()))
        elif not filecmp.cmp(src, os.path.join(sd, have[n.upper()]), shallow=False):
            differ.append(n)
    print(f'{len(names)} scenes on the disc, {len(names) - len(missing)} were on the card, '
          f'{len(missing)} {"missing" if check else "copied"} ({size / 1048576:.1f} MiB), {len(differ)} differ')
    for n in missing:
        print(f'  {n[:-4]}')
    for n in differ:
        print(f'  DIFFERS {n[:-4]}')
    return 1 if differ or (check and missing) else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
