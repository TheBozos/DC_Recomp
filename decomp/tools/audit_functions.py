"""Static checks of the routines written as functions (DC_FUNCTION, DC_OVERLAY_FUNCTION) against the recompiled
originals (decomp/README.md, "Verifying"): what the check cannot see in a routine no scenario reaches.

  python decomp/tools/audit_functions.py <decomp/src> <the build's dc_gen directory> [--where]

- calls: a function of the game (functions.h) the routine calls and its original does not, or the other way round.
- world: a member of the native world (world.h) the routine names whose old home the original never forms.
- data: one of the game's own data (globals.h) the routine names and the original forms no address in it.
- called less: fewer calls of a function than the original has (code written twice makes for more, never for fewer).

One line a finding, then the count of routines read; --where: the source's line first.
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from audit import formed, generated


def routines(text):
    for d in re.finditer(r'^    DC_(OVERLAY_)?FUNCTION\(', text, re.M):
        i, depth = d.end(), 1
        while depth:
            depth += {'(': 1, ')': -1}.get(text[i], 0)
            i += 1
        end = text.index('\n    }\n', i)
        yield text.count('\n', 0, d.start()) + 1, d[1], ' '.join(text[d.end():i - 1].split()), text[i:end]


def main(src, gen, where):
    inc = os.path.join(src, '..', 'include', 'dc', 'decomp')
    read = lambda p: open(p, encoding='utf-8', errors='surrogateescape').read()
    functions, data, module = {}, {}, {}
    for m in re.finditer(r'(?:Function|Variadic)<0x([0-9a-f]+), .*> (\w+)\{\};', read(os.path.join(inc, 'functions.h'))):
        functions[m[2]] = int(m[1], 16)
    for m in re.finditer(r' (\w+)\{0x([0-9a-f]+)\};', read(os.path.join(inc, 'globals.h'))):
        data[m[1]] = int(m[2], 16)
    world = {m[1]: int(m[2], 16) for m in re.finditer(r'(\w+)(?:\[\w+\])*(?: = [^;]*|\{[^;]*\})?;\s*// was 0x([0-9A-F]+)', read(os.path.join(inc, 'world.h')))}
    starts = sorted(set(data.values()))
    bodies = generated(gen)
    n, found = 0, []
    for name in sorted(os.listdir(src)):
        if not name.endswith('.cpp'):
            continue
        for line, over, args, code in routines(read(os.path.join(src, name))):
            a = re.match(r'(?:(\w+), )?0x([0-9a-fA-F]+), "([^"]+)"', args)
            overlay = {'dungeon': 'dun'}.get(a[1], a[1]) if over else 'dc'
            body = bodies.get((overlay, int(a[2], 16)))
            at = f'{name}:{line} ' if where else ''
            if body is None:
                found.append(f'{at}nobody {a[3]}')
                continue
            n += 1
            code = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:[^"\\]|\\.)*"', '', code)
            theirs = collections.Counter(int(x, 16) for x in re.findall(r'bozo_call_indirect\(rdram, ctx, rt, 0x([0-9a-f]+)u\)', body))
            theirs.update(int(x, 16) for x in re.findall(r'ctx->pc = 0x([0-9a-f]+)u;[^\n]*bozo_(?:jump|tail)', body))
            words = collections.Counter(re.findall(r'(?<![.>\w])([A-Za-z_]\w*)', code))
            ours = collections.Counter()
            for w, c in words.items():
                if w in functions:
                    ours[functions[w]] += c
            back = collections.defaultdict(list)
            for w, x in functions.items():
                back[x].append(w)
            say = lambda x: back[x][0] if back.get(x) else f'{x:#x}'
            known = formed(body)
            for x in ours:
                if x not in theirs and x not in known:
                    found.append(f'{at}calls {a[3]}: {say(x)}, its original does not')
            for x, c in theirs.items():
                if x not in ours:
                    if x not in back and int(a[2], 16) < x < int(a[2], 16) + 0x10000:
                        continue  # (a jump inside it)
                    found.append(f'{at}calls {a[3]}: not {say(x)} ({x:#x})')
                elif ours[x] < c:
                    found.append(f'{at}less {a[3]}: {say(x)} {ours[x]} times for {c}')
            for w in set(re.findall(r'(?:\bw\.|\bworld\(\)\.)(\w+)', code)):
                if w in world and not any(world[w] <= x < world[w] + 0x400 for x in known):
                    found.append(f'{at}world {a[3]}: {w} {world[w]:#x}')
            own = set(re.findall(r'(?:[\w>&\]] |>[&*])(\w+)(?=[,)(;\[{]| = )', args + ')\n' + code))
            for w in words:
                if w in data and w not in own:
                    lo = data[w]
                    hi = next((s for s in starts if s > lo), lo + 0x1000)
                    if not any(lo <= x < max(hi, lo + 0x100) or lo - 0x100 <= x < lo for x in known):
                        found.append(f'{at}data {a[3]}: {w} {lo:#x}')
    print('\n'.join(found))
    print(n, 'functions read,', len(found), 'findings')


if __name__ == '__main__':
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2], '--where' in sys.argv)
