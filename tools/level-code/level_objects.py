#!/usr/bin/env python3
"""The game's level source files, in DGO order: "<object> <path>" lines.

  level_objects.py <jak-project>

Every object the level DGO lists name that the engine's own (KERNEL.CGO and
GAME.CGO, already in the port's slice) do not, each once, in the order a
player meets the levels.
"""
import os, re, sys
SRC=sys.argv[1]+'/goal_src/jak1'
paths={}
for dp,_,fs in os.walk(SRC):
    for f in fs:
        if f.endswith('.gc'): paths[f[:-3]]=os.path.join(dp,f)
def objs(gd): return re.findall(r'"([^"]+)\.o"',re.sub(r';.*','',open(gd).read()))
engine=set()
for g in('kernel','game'): engine|=set(objs(f'{SRC}/dgos/{g}.gd'))
order=['tit','int','tra','vi1','bea','jun','jub','mis','fic','vi2','sun','sub','swa','rol','ogr','vi3','sno','mai','dar','rob','lav','cit','fin','dem']
seen=[]
for o in order:
    for x in objs(f'{SRC}/dgos/{o}.gd'):
        if x not in engine and x not in seen: seen.append(x); print(x,paths[x])
