#!/usr/bin/env python3
"""Find the states whose handlers come from a state defined later.

The game's files define their states in load order, and a state that takes
handlers from another one (a virtual state from its parent type's, or
`:exit (-> target-pole-cycle exit)`) reads them while the file loads. The
compiled slice isn't in load order: the forms that first failed to compile
were added at its end. A state that ran before the one it takes its handlers
from has read nothing, and stays without them.

This reads the slice's own order out of gkmanifest.h (the static state objects
stand there in the order they were compiled) and the relations out of the
pinned OpenGOAL checkout, and lists every handler that has to be linked again
after the slice's top level has run. gklite.c does that from
link-late-parent-states.inc, which this writes.

  JAK_PROJECT=~/jak-project python3 tools/state-order/check.py          compare
  JAK_PROJECT=~/jak-project python3 tools/state-order/check.py --write  rewrite

Run it again whenever gkslice.s and gkmanifest.h are made again.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.environ.get('SOURCE', os.path.join(HERE, '..', '..', 'source-64966', 'source'))
JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
GOAL = os.path.join(JP, 'goal_src', 'jak1')
INC = os.path.join(SRC, 'link-late-parent-states.inc')
# the fields of a GOAL state, in memory order from +8
HANDLERS = ['exit', 'code', 'trans', 'post', 'enter', 'event']


def balanced(text, start):
    """The form that opens at text[start]."""
    depth, i, quoted = 0, start, False
    while i < len(text):
        c = text[i]
        if quoted:
            if c == '\\':
                i += 1
            elif c == '"':
                quoted = False
        elif c == '"':
            quoted = True
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return text[start:i + 1]
        i += 1
    raise ValueError('unbalanced form')


def value_at(text, i):
    while text[i].isspace():
        i += 1
    if text[i] == '(':
        return balanced(text, i)
    return re.match(r"[^\s()]+", text[i:])[0]


def read_states():
    """file -> [(state, type, virtual, {handler: source text})], and type parents"""
    files, parents = {}, {}
    for path in sorted(glob.glob(os.path.join(GOAL, '**', '*.gc'), recursive=True)):
        text = re.sub(r'#\|.*?\|#', '', open(path, encoding='utf-8').read(), flags=re.S)
        text = re.sub(r'(?m)^((?:[^";\n]|"(?:[^"\\\n]|\\.)*")*);.*$', r'\1', text)
        for m in re.finditer(r'\(deftype\s+(\S+)\s+\((\S+?)\)', text):
            parents.setdefault(m[1], m[2])
        for m in re.finditer(r"\(defstate\s+(\S+)\s+\(([^\s()]+)[^)]*\)", text):
            form = balanced(text, m.start())
            body, given, virtual, i = form[m.end() - m.start():], {}, False, 0
            while i < len(body):
                k = re.compile(r'\s*:(\S+)\s+').match(body, i)
                if not k:
                    w = re.compile(r'\s*("(?:[^"\\]|\\.)*")').match(body, i)
                    if not w:
                        break
                    i = w.end()
                    continue
                v = value_at(body, k.end())
                i = body.index(v, k.end()) + len(v)
                if k[1] == 'virtual':
                    virtual = v != '#f'
                else:
                    given[k[1]] = ' '.join(v.split())
            files.setdefault(os.path.relpath(path, GOAL), []).append((m[1], m[2], virtual, given))
    return files, parents


def read_order():
    text = open(os.path.join(SRC, 'gkmanifest.h'), encoding='utf-8').read()
    fix = re.findall(r'\{ (\d+), (\d+), "((?:[^"\\]|\\.)*)" \}', text)
    symbols = {int(a): n for a, k, n in fix if k == '1'}
    order = [(int(a), symbols[int(a) + 1]) for a, k, n in fix if k == '3' and n == 'state']
    funcs = re.search(r'gk_func_names\[[^\]]*\] = \{(.*?)\n\};', text, re.S)[1]
    m = re.search(r'gk_type_names\[[^\]]*\] = \{(.*?)\n\};', text, re.S)
    # types that have code of their own; others are only declared there
    return order, {t for t in re.findall(r'"((?:[^"\\]|\\.)*)"', m[1])
                   if f' {t})"' in funcs or f'"{t}-' in funcs}


def assign(order, files, types):
    """Say which defstate each static state is. Names repeat across types, so
    take the reading that follows the files best: a run of states of one file
    in that file's order."""
    by_name = {}
    for f, states in files.items():
        for i, s in enumerate(states):
            by_name.setdefault(s[0], []).append((f, i))
    for name, choices in by_name.items():
        by_name[name] = [c for c in choices if files[c[0]][c[1]][1] in types] or choices
    banned = set()
    while True:
        path = read_path(order, by_name, banned)
        twice = [c for c in path if path.count(c) > 1]
        if not twice:
            return [(off, *files[f][i]) for (off, _), (f, i) in zip(order, path)]
        # No state is there twice: the one inside a run of its file's states
        # is right, and the one on its own has to be another.
        spots = [i for i, p in enumerate(path) if p == twice[0]]
        run = max(spots, key=lambda i: sum(
            path[j][0] == path[i][0] for j in (i - 1, i + 1) if 0 <= j < len(path)))
        banned.update((i, twice[0]) for i in spots if i != run)


def read_path(order, by_name, banned):
    best = []
    for at, (_, name) in enumerate(order):
        choices = [c for c in by_name.get(name, []) if (at, c) not in banned]
        if not choices:
            sys.exit(f'state {name} is in the slice but not in OpenGOAL')
        row = {}
        for c in choices:
            if not best:
                row[c] = (0, None)
                continue

            def cost(p):
                if p[0] != c[0]:
                    return 5
                return 0 if c[1] == p[1] + 1 else 1 if c[1] > p[1] else 7
            row[c] = min(((v[0] + cost(p), p) for p, v in best[-1].items()), key=lambda x: x[0])
        best.append(row)
    at = min(best[-1], key=lambda c: best[-1][c][0])
    path = []
    for row in reversed(best):
        path.append(at)
        at = row[at][1]
    return path[::-1]


def late_links(states, parents):
    # keys: (state, type) for virtual ones, (state, None) for the others
    where, given, kind = {}, {}, {}
    for a, n, t, v, g in states:
        key = (n, t if v else None)
        if key in where:
            sys.exit(f'two static states read as {key}')
        where[key], given[key], kind[key] = a, g, t

    def parent_state(key):
        t = parents.get(key[1])
        while t:
            if (key[0], t) in where:
                return (key[0], t)
            t = parents.get(t)
        return None

    def source(key, h):
        """(state, handler) this handler is read from, or None if its own"""
        text = given[key].get(h)
        if text is None:
            p = parent_state(key) if key[1] else None
            return (p, h) if p else None
        m = re.match(r'\(-> \(method-of-type (\S+) (\S+)\) (\w+)\)$', text)
        if m:
            k = (m[2], m[1])
            while k not in where and k[1]:
                k = (m[2], parents.get(k[1]))
            return (k, m[3]) if k in where else None
        m = re.match(r'\(-> (\S+) (\w+)\)$', text)
        if m and (m[1], None) in where:
            return ((m[1], None), m[2])
        return None

    memo = {}

    def stale(key, h):
        if (key, h) not in memo:
            s = source(key, h)
            memo[key, h] = bool(s) and (where[s[0]] > where[key] or stale(*s))
        return memo[key, h]

    rows, done = [], set()

    def emit(key, h):
        if (key, h) in done or not stale(key, h):
            return
        s = source(key, h)
        emit(*s)
        done.add((key, h))
        rows.append((key, h, s[0], s[1]))
    for key in sorted(where, key=where.get):
        for h in HANDLERS:
            emit(key, h)
    return rows, kind


def c_row(row):
    (n, t), h, (pn, pt), ph = row
    q = lambda s: '"%s"' % s if s else '0'
    return '\t{ %s, %s, %d, %s, %s, %d }, /* %s <- %s */' % (
        q(t), q(n), HANDLERS.index(h), q(pt), q(pn), HANDLERS.index(ph), h, ph)


def main():
    files, parents = read_states()
    order, types = read_order()
    states = assign(order, files, types)
    rows, _ = late_links(states, parents)
    lines = [c_row(r) for r in rows]
    if '--list' in sys.argv:
        for a, n, t, v, g in states:
            print(a, n, t, 'virtual' if v else '')
        return
    text = ('/* Written by tools/state-order/check.py --write from gkmanifest.h and the\n'
            ' * pinned OpenGOAL checkout: the state handlers that the compiled slice reads\n'
            ' * before the state they come from exists. { type, state, handler, from type,\n'
            ' * from state, handler }; type 0 is a state that is a global, not a method.\n'
            ' * Handlers count from the exit field: exit code trans post enter event. */\n'
            'static const struct source_late_link source_late_links[] =\n{\n'
            + '\n'.join(lines) + '\n};\n')
    if '--write' in sys.argv:
        open(INC, 'w', encoding='utf-8', newline='\n').write(text)
        print(f'wrote {len(rows)} links')
        return
    have = open(INC, encoding='utf-8').read() if os.path.exists(INC) else ''
    for l in lines:
        print(l.strip())
    if have != text:
        sys.exit('state-order: link-late-parent-states.inc is out of date; run with --write')
    print(f'state-order: OK ({len(states)} states, {len(rows)} late handlers)')


if __name__ == '__main__':
    main()
