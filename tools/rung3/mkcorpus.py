#!/usr/bin/env python3
"""Build 40 corpus (AI-assisted): PROPER corpus.gc, then the real
OpenGOAL engine/math sources (goal_src/jak1/engine/math, ISC-licensed
compiler-tree source, not ISO data) in dependency order. Forms that the
ARMv6 target cannot compile yet (see inventory.json) and forms whose
names the PROPER corpus already defines are left out, each with a note."""
import json,sys
import os
HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,HERE)
from perform import forms, rd, game_prelude  # noqa
TREE=os.path.join(HERE,'..','..','phase1','spike2-b41')
C=os.path.join(TREE,'gklite','corpus.gc')
inv=json.load(open(os.path.join(HERE,'inventory.json')))
bad={(r['file'],r['name']) for r in inv if r['err']}
corpus=open(C).read()
cnames=set()
for fm in forms(corpus):
    t=fm.split()
    if t[0] in('(defun','(define','(deftype','(defmacro') : cnames.add(t[1])
out=[corpus,'\n;; ==== Build 40 / PROPER-3: real engine/math sources follow ====\n',';; ---- prelude: kernel/gcommon.gc + engine/util/types-h.gc forms ----\n',game_prelude()]
skipped=[]
# top-level forms that need engine type objects at run time (method-0
# `new` on the global heap, writes into a type's fields). The ARMv6
# slice emits no type objects for engine deftypes yet (rung-3 gap G5),
# so these would jump to / write through a null value.
# Build 41 (G4/G5): method-set! is bound by gk-lite, the engine
# deftypes ride in the corpus (type objects in the manifest), and
# gk-new handles 'global' allocation for any manifest type -- so the
# G4 defmethods and the G5 top-level forms no longer need skipping.
TOPLEVEL_SKIP=[]
for f in ['math','vector-h','matrix-h','quaternion-h','trigonometry-h','vector','matrix','quaternion','trigonometry']:
    out.append(f'\n;; ---- goal_src/jak1/engine/math/{f}.gc ----\n')
    for fm in forms(rd(f)):
        t=fm.split(); head=t[0][1:]; name=t[1] if len(t)>1 else ''
        key=(f,name if head!='defmethod' else ' '.join(t[1:3]))
        if head in('in-package',): continue
        # Build 41 (G4): defmethods link via the kernel's method-set!
        # (their type objects come from the corpus's deftype forms).
        if any(fm.startswith(t) for t in TOPLEVEL_SKIP):
            out.append(';; SKIP (rung-3 gap G5, needs engine type objects): '+fm.split(chr(10))[0][:80]+chr(10)); skipped.append((f,fm[:40])); continue
        if key in bad: out.append(f';; SKIP (rung-3 gap, see inventory): {head} {key[1]}\n'); skipped.append(key); continue
        if head in('defun','defun-debug','define-extern','defun-extern') and name in cnames:
            out.append(f';; SKIP (PROPER corpus defines it): {head} {name}\n'); skipped.append(key); continue
        out.append(fm+'\n')
open(os.path.join(TREE,'gklite','corpus-b40.gc'),'w').write(''.join(out))
print('skipped',len(skipped))
