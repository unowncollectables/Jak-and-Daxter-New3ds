#!/usr/bin/env python3
"""Extract only the original Training pond GOAL forms from matching local source."""
from argparse import ArgumentParser
import hashlib
from pathlib import Path
import re

AUTHOR_SHA = '91df7194a59794d1e73d11333ea752f7a02265c3f06ba9d722a16ec154b6130d'
TYPE = '(deftype training-water (water-anim) ())'
NEXT = '(defskelgroup *training-cam-sg*'


def extract(local):
    raw = local.read_bytes()
    if hashlib.sha256(raw).hexdigest() != AUTHOR_SHA:
        raise ValueError('Use the pinned original local training-obs.gc')
    source = raw.decode('utf-8')
    first = source.index(TYPE)
    part = source[first:source.index(NEXT, first)].strip()
    if re.findall(r'^\((\S+)', part, re.M) != ['deftype', 'define', 'defmethod']:
        raise ValueError('Unexpected original Training water form list')
    return '(in-package goal)\n\n' + part + '\n'


if __name__ == '__main__':
    p = ArgumentParser(description=__doc__)
    p.add_argument('training_obs', type=Path)
    p.add_argument('output', type=Path)
    a = p.parse_args()
    forms = extract(a.training_obs)
    with a.output.open('x') as f:
        f.write(forms)
