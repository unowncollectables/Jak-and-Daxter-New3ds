#!/usr/bin/env python3
"""Rung-3 gap inventory (AI-assisted): compile every top-level form of
the named engine/math files through the ARMv6 slice driver, one
defun/defmethod at a time on top of a prelude (the -h files + every
non-function form seen so far), and classify the first error."""
import subprocess, json, re, sys, os
import os
JP=os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
O=os.environ.get('RUNG3_OUT', os.path.expanduser('~/jak-toolchain/out/rung3'))
os.makedirs(O, exist_ok=True)
def forms(text):
    out=[];d=0;i=0;start=None;L=text;n=len(L)
    while i<n:
        c=L[i]
        if c==';':
            while i<n and L[i]!='\n': i+=1
            continue
        if c=='#' and i+1<n and L[i+1]=='|':
            j=L.index('|#',i); i=j+2; continue
        if c=='#' and i+1<n and L[i+1]=='\\':
            i+=3; continue
        if c=='"':
            i+=1
            while L[i]!='"':
                if L[i]=='\\': i+=1
                i+=1
        elif c=='(':
            if d==0: start=i
            d+=1
        elif c==')':
            d-=1
            if d==0: out.append(L[start:i+1])
        i+=1
    return out
def rd(f): return open(f'{JP}/goal_src/jak1/engine/math/{f}.gc').read()
def game_prelude():
    """the few kernel/util forms engine/math leans on, taken verbatim
    from the OpenGOAL tree: PC_PORT (kernel/gcommon.gc, #t as on PC),
    TICKS_PER_SECOND / seconds / fsec (engine/util/types-h.gc), and
    with-pp (kernel/gkernel-h.gc -- quaternion-validate's pp binding;
    on the ARMv6 target the rlet lands pp in the process register r9,
    which gk-lite plants)."""
    want={('defglobalconstant','PC_PORT'),('defglobalconstant','TICKS_PER_SECOND'),('defmacro','seconds'),('defmacro','fsec'),('defmacro','with-pp')}
    out=[]
    for f in ['kernel/gcommon','engine/util/types-h','kernel/gkernel-h']:
        for fm in forms(open(f'{JP}/goal_src/jak1/{f}.gc').read()):
            t=fm.split()
            if len(t)>1 and (t[0][1:],t[1]) in want: out.append(fm+'\n')
    assert len(out)==5, out
    return ''.join(out)
def compile_text(t, tag):
    p=f'{O}/pf_{tag}.gc'; open(p,'w').write(t)
    r=subprocess.run(f'./armv6-bin/goalc-armv6-slice --corpus {p} --out-slice {O}/pf_{tag}.s --out-manifest {O}/pf_{tag}.h',shell=True,cwd=JP,capture_output=True,text=True)
    log=re.sub(r'\x1b\[[0-9;]*m','',r.stdout+r.stderr)
    if r.returncode==0: return None
    m=re.search(r'-- Compilation Error! --\n(.*?)\n',log)
    if m: return m.group(1).strip()
    m=re.search(r'error: (.*)',log)
    return (m.group(1) if m else log[-300:]).strip()
def main():
    pre_files=sys.argv[1].split(',')
    targets=sys.argv[2].split(',')
    prelude=game_prelude()
    results=[]
    ctx=''
    for f in pre_files+targets:
        for fm in forms(rd(f)):
            head=fm.split()[0][1:]
            name=fm.split()[1] if len(fm.split())>1 else ''
            if head in ('defun','defmethod','defun-debug','defbehavior'):
                err=compile_text(prelude+ctx+fm,'one')
                results.append({'file':f,'kind':head,'name':name if head!='defmethod' else ' '.join(fm.split()[1:3]),'err':err})
                print(f, head, results[-1]['name'], '->', err or 'OK', flush=True)
                if err is None: ctx+=fm+'\n'
            else:
                err=compile_text(prelude+ctx+fm,'one')
                if err is None: ctx+=fm+'\n'
                else: results.append({'file':f,'kind':head,'name':name,'err':err}); print(f,head,name,'->',err,flush=True)
    json.dump(results,open(f'{O}/inventory.json','w'),indent=1)
if __name__=="__main__": main()
