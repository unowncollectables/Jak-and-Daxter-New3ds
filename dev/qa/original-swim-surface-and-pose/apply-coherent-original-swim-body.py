#!/usr/bin/env python3
"""Use one native decoded packet and its original draw-root for the whole torso."""
from pathlib import Path
from sys import argv
old,new=map(Path,argv[1:])
name='native-original-swim-view.inc'
p=old/name
s=p.read_text()
a=s.index('    if(!jak_compose_original_joint(out[0],')
b=s.index('            for(unsigned col=',a)
end=s.index('        else continue; /* childless alignment bone',b)
s=s[:a]+'''    const uint32_t placement=rd(first+16u);
    if(mat(placement))
        memcpy(out[0],gk_ee_base+placement,64);
    else if(!jak_compose_original_joint(out[0],identity,unit,root_tq))return 0;
    memcpy(scales[0],root_tq[2],16);
    valid[0]=1;
    unsigned total=1;
    for(unsigned i=1;i<count;++i){
        const uint32_t node=first+32u*i;
        /* The game skeleton may still contain finite matrices left by
         * another pose on specialty chains. Do not mix those bones with
         * the current stroke. Rebuild all draw joints from the single
         * original frame packet after applying its original root. */
        if(i==2){
'''+s[b:end]+s[end:]
# Align is childless and the original palette carries no vertices at it.
# Offer a valid identity for a requesting skeleton without feeding
# animated root displacement back into any skinning hierarchy.
s=s.replace('else continue; /* childless alignment bone is not a draw joint */',
            'else {memcpy(out[i],identity,64);memcpy(scales[i],unit,16);}')
f=new/name;f.unlink(missing_ok=True);f.write_text(s)
