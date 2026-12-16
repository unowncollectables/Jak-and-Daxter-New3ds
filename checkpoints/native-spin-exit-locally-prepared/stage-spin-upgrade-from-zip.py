#!/usr/bin/env python3
"""Prepare two upgrade packs from the owner's existing private Jak ZIP."""
from argparse import ArgumentParser
from collections import Counter
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import runpy
from zipfile import ZipFile, BadZipFile

INPUTS = {
    'GAME.CGO': (6625072, 'cb5a2da8af2afd9f83d38c6a431e82a572d47d943f54f7dc744a4bd01805e727'),
    'eichar-training.j3da': (1676703, '63ee09885f568fadf15dbfc5b962d8e17064b660f4157c34cf6742b0f26e94a1'),
    'sidekick-training.j3da': (963753, 'd13b684d0b1873b939dff59b014e987ce25ef5e3f1336f523fc4c189a5e536dd'),
}

def run(archive, output):
    archive = archive.resolve(strict=True)
    if not archive.is_file() or archive.suffix.lower() != '.zip':
        raise ValueError('Choose your existing private Jak ZIP.')
    if output is not None:
        output = output.absolute()
        if output.exists() or output.is_symlink():
            raise ValueError('Use a new empty staging location; nothing is overwritten.')
        if not output.parent.resolve(strict=True).is_dir():
            raise ValueError('The staging folder parent must already exist.')
    here = Path(__file__).resolve().parent
    helper = runpy.run_path(str(here/'upgrade-local-spin-exits.py'))
    with TemporaryDirectory(prefix='jak-spin-inputs-') as name:
        temp = Path(name)
        with ZipFile(archive) as z:
            counts = Counter(z.namelist())
            for dest,(size,h) in INPUTS.items():
                entry='jak3ds/'+dest
                if counts[entry]!=1 or z.getinfo(entry).file_size!=size:
                    raise ValueError(f'Missing, repeated or unrecognized member: {entry}')
                with z.open(entry) as f:
                    data=f.read(size+1)
                if len(data)!=size or sha256(data).hexdigest()!=h:
                    raise ValueError(f'Bytes did not match the verified local input: {entry}')
                with (temp/dest).open('xb') as f:
                    f.write(data)
        helper['make'](temp/'GAME.CGO',temp,output)

if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    a.add_argument('private_zip',type=Path)
    a.add_argument('stage',nargs='?',help='New temporary folder, or --check-only.')
    a.add_argument('--check-only',action='store_true')
    # Make --check-only usable in place of a destination.
    args=a.parse_args()
    if bool(args.stage)==args.check_only:
        a.error('Provide either a new staging folder or --check-only.')
    try:
        run(args.private_zip,None if args.check_only else Path(args.stage))
    except (OSError, ValueError, BadZipFile, KeyError) as exc:
        a.error(str(exc))
