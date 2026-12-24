"""Print named top-level forms of the pinned jak-project's Jak 1 sources, for
the host tests that compile the game's own code (nothing of it is kept).
usage: goal_forms.py GOAL_SRC_JAK1 FILE:NAME..."""
import re, sys

def forms(t):
    i = 0; depth = 0; start = 0
    while i < len(t):
        c = t[i]
        if c == ';':
            i = t.find('\n', i)
            if i < 0: return
        elif t.startswith('#|', i): i = t.index('|#', i) + 1
        elif t.startswith('#\\', i): i += 2
        elif c == '"':
            i += 1
            while t[i] != '"': i += 2 if t[i] == '\\' else 1
        elif c == '(':
            if depth == 0: start = i
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0: yield t[start:i + 1]
        i += 1

root = sys.argv[1]
for want in sys.argv[2:]:
    f, name = want.split(':', 1)
    n = re.escape(name)
    head = re.compile(r'\((?:def\w*|define|defun-inline) ' + n + r'[\s()]')
    inner = re.compile(r'\((?:define|set!) ' + n + r'[\s)]')
    every = list(forms(open(f'{root}/{f}').read()))
    hit = [x for x in every if head.match(x)] or [x for x in every if inner.search(x)]
    if not hit: sys.exit(f'{want}: no such form')
    print(hit[0] + '\n')
