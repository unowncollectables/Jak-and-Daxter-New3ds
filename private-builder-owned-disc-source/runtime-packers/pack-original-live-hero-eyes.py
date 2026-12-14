#!/usr/bin/env python3
"""Pack original PS2 eye maps locally; never bundle the generated file."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
from PIL import Image

# Hash decoded original pixels, so PNG metadata/encoders do not matter.
MAPS = (
    ('eichar/bam-iris-16x16', 'ea16a542bcd98f815b98dde71a0a0888bc43349349a509636df6a6a0f7b2fd50'),
    ('common/autoeye-pupil', '6f72c449af9e2ae9d0f83c238fe6a0bd9f9f683dbc1004d79d5a47e4fdf2b2fa'),
    ('common/autoeye-lid', '532f82fb274c6d752ae591f0041ed1cc649c988ee8a410212788c1605b830158'),
    ('sidekick-lod0/sk-eye-lid', 'e3de3094a8625720e0609f22d7e1fd0eead867dbe29ad593df775b93735bb975'),
)
def packed(root):
    assets = []
    for name, expected in MAPS:
        with Image.open(root / (name + '.png')) as image:
            if image.size != (16,16):
                raise ValueError(f'{name}: original eye texture must be 16 x 16')
            pixels = image.convert('RGBA').tobytes()
        if sha256(pixels).hexdigest() != expected:
            raise ValueError(f'{name}: does not match the exact original pixel input')
        assets.append(pixels)
    return pack('<4s3I', b'J3LE', 1, len(assets), 1024) + b''.join(assets)

if __name__ == '__main__':
    cli = ArgumentParser(description=__doc__)
    cli.add_argument('original_texture_directory', type=Path)
    cli.add_argument('private_output', type=Path)
    args = cli.parse_args()
    payload = packed(args.original_texture_directory)
    with args.private_output.open('xb') as out:
        out.write(payload)
    print(f'{len(payload)} B, SHA-256 {sha256(payload).hexdigest()}')
