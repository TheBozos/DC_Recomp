"""Static checks of the routines written as functions (DC_FUNCTION, DC_OVERLAY_FUNCTION) against the recompiled
originals (decomp/README.md, "Verifying"): what the check cannot see in a routine no scenario reaches.

  python decomp/tools/audit.py <decomp/src> <the build's dc_gen directory> [--where]

- calls: a function of the game (functions.h) the routine calls and its original does not, or the other way round.
- world: a member of the native world (world.h) the routine names whose old home the original never forms.
- data: one of the game's own data (globals.h) the routine names and the original forms no address in it.
- called less: fewer calls of a function than the original has (code written twice makes for more, never for fewer; two
  cases of a switch joined into one make for fewer too).
- text: a text the routine names whose address (texts.h) the original never forms; a row of texts.h that is not what the
  game keeps there (the build's dc.elf and the overlays').

One line a finding, then the count of routines read; --where: the source's line first.
"""
import collections
import os
import re
import struct
import sys


# The compiler's arithmetic on doubles and 64-bit integers: the Double type's operators here, not calls by name.
ARITHMETIC = re.compile(r'(fptodp|dptofp|litodp|dptoli|dptoul|dp(add|sub|mul|div)|game_dpf\w+|game_fix\w+|game_float\w+)$')
GP = 0x2A97F0  # the game's gp (main's mode, gp - 0x72BC, is 0x2A2534)


def generated(gen_dir):
    """(overlay, address) -> the generated body's text, for dc_NNN.cpp (the main program: "dc") and the overlays."""
    bodies = {}
    for name in sorted(os.listdir(gen_dir)):
        m = re.match(r'([a-z]+)_(\d+)\.cpp$', name)
        if not m:
            continue
        text = open(os.path.join(gen_dir, name), encoding='utf-8', errors='replace').read()
        for b in re.finditer(r'^static void body_0x([0-9a-f]+)\(.*?\n\{\n(.*?)\n\}\n', text, re.S | re.M):
            bodies[(m.group(1), int(b.group(1), 16))] = b.group(2)
    return bodies


def formed(body):
    """The addresses a generated body forms (a literal, a callee, a lui's value plus or ori an immediate, gp plus one, such an address plus one more offset)."""
    literals = {int(x, 16) for x in re.findall(r'0x([0-9a-f]+)u', body)}
    literals.update(int(x, 16) for x in re.findall(r'\b[a-z]+_\w*_0x([0-9a-f]+)\(', body))  # direct and tail calls
    his = [v for v in literals if (v & 0xFFFF) == 0 and v < 0x20000000]
    offsets = set()
    for x in re.findall(r'\+ 0x([0-9a-f]+)u\)', body):
        v = int(x, 16)
        if v < 0x10000:
            offsets.add(v)
        elif v >= 0xFFFF0000:
            offsets.add(v - 0x100000000)
    ors = {int(x, 16) for x in re.findall(r'\| 0x([0-9a-f]+)u', body)}
    out = set(literals)
    for h in his:
        out.update(h + o for o in offsets)
        out.update(h | o for o in ors if o < 0x10000)
    for x in re.findall(r'BZ_W\(28\) \+ 0x([0-9a-f]+)u', body):
        v = int(x, 16)
        out.add(GP + (v - 0x100000000 if v >= 0x80000000 else v))
    for t in [t for t in out if 0x100000 <= t < 0x20000000]:
        out.update(t + o for o in offsets if 0 <= o < 0x1000)
    return out


TEXT = r'"((?:[^"\\]|\\.)*)"'


def unescape(text):
    """The bytes of a C text."""
    named = {'n': 10, 't': 9, 'r': 13}
    return re.sub(r'\\([0-7]{1,3}|.)', lambda m: chr(int(m[1], 8) if m[1][0] in '01234567' else named.get(m[1], ord(m[1]))), text).encode('latin-1')


def images(gen):
    """The program's and the overlays' bytes: [(name, address, bytes)]."""
    out = []
    for name in ('dc', 'title', 'dun'):
        d = open(os.path.join(gen, name + '.elf'), 'rb').read()
        start, = struct.unpack_from('<I', d, 28)
        size, count = struct.unpack_from('<HH', d, 42)
        for i in range(count):
            kind, offset, address, _, length = struct.unpack_from('<5I', d, start + i * size)
            if kind == 1:
                out.append((name, address, d[offset:offset + length]))
    return out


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
    texts = {(m[1], m[2]): int(m[3], 16) for m in re.finditer(r'\{' + TEXT + r', "(\w*)", 0x([0-9a-f]+)\}', read(os.path.join(inc, 'texts.h')))}
    starts = sorted(set(data.values()))
    bodies = generated(gen)
    n, found = 0, []
    kept = images(gen)
    for (text, file), x in texts.items():
        if not any(b[x - a:].startswith(unescape(text) + b'\0') for _, a, b in kept if a <= x < a + len(b)):
            found.append(f'text texts.h: "{text}" is not at {x:#x}')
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
            literal = [m[1] for m in re.finditer(r'//[^\n]*|/\*.*?\*/|' + TEXT, code) if m[1] is not None]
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
            for t in sorted(set(literal)):
                x = texts.get((t, name[:-4]), texts.get((t, '')))
                if x is None or x not in known:
                    found.append(f'{at}text {a[3]}: "{t}"')
            for x in ours:
                if x not in theirs and x not in known:
                    found.append(f'{at}calls {a[3]}: {say(x)}, its original does not')
            for x, c in theirs.items():
                if x not in ours:
                    if ARITHMETIC.match(say(x)):
                        continue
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
