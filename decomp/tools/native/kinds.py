"""What each word of the game's records holds, from how the converted routines use it: a float, a pointer to an object, a signed
number. The records' members are declared so (records.h, world.h): `self->move`, not `asFloat(self->move)`."""
import re
import struct

from flow import exprs, locs, lsubs, texprs, walk
from layout import SIZE

FLOAT = ('f+', 'f-', 'f*', 'f/', 'fcmp', 'f2i', 'fneg', 'fsqrt')


def field(l, T):
    """(type, field) an lvalue names."""
    path = l[2][2] + l[3] if l[2][0] in ('mb', 'el') else l[3]
    t = l[2][1] if l[2][0] in ('at', 'mb', 'el') else 'World' if l[2][0] == 'world' else T.views[l[2][1]][0]
    out = None
    for p in path:
        if p[0] == '.':
            m = T.member(t, p[1])
            if not m:
                return None
            theirs = t.startswith('decomp::') or t in T.records and 'decomp::' + t not in T.structs
            out, t = (t, p[1]), 'decomp::' + m[0] if theirs and 'decomp::' + m[0] in T.structs else m[0]
    return out


def bare(e):
    while e[0] == 'cv' and e[1] in ('i32', 'u32') and e[2][1] in ('i32', 'u32'):
        e = e[2]
    return e


class Votes:
    """One routine's (after its folding, before its text): out[field][kind] counts."""

    def __init__(self, E, out):
        self.E, self.out = E, out

    def vote(self, e, kind):
        e = bare(e) if kind[0] in 'FP*' else e
        if e[0] == 'mem':
            f = field(self.E.named(e[2]), self.E.T)
            if f:
                k = self.E.of_field(f)
                kind = kind.replace('*decomp::', '*')
                self.out.setdefault(k, {}).setdefault(kind, 0)
                self.out[k][kind] += 1

    def data(self, a, t, n=1):
        """A constant address is a t's."""
        a = bare(a)
        if a[0] == 'k' and a[2] >= 0x240000:
            for m in (self.module, '') if a[2] < 0x1dabd00 or self.module else ('', 'dun', 'title'):
                k = f'&{m}:{a[2] & 0xffffffff:#x}'
                self.out.setdefault(k, {}).setdefault(t, 0)
                self.out[k][t] += n

    module = ''

    def look(self, e):
        op = e[0]
        if op in FLOAT:
            for x in e[2:]:
                if type(x) is tuple:
                    self.vote(x, 'F')
        elif op == 'cmp':
            a, b = e[3], e[4]
            if e[2] in ('<', '<=', '>', '>='):
                for x in (a, b):
                    self.sign(x, True)
        elif op in ('sx', '/', '%', 'i2f') or op == '>>' and e[1] == 'i32':
            for x in e[2:3]:
                self.sign(x, True)
        elif op in ('+', '-', '*'):
            for x in e[2:4]:
                self.sign(x, False)
        elif op in ('&', '|', '^', '<<', '~', 'zx') or op == '>>':
            for x in e[2:]:
                if type(x) is tuple:
                    self.vote(x, 'bits')
                    self.vote(bare(x), 'bits')
        elif op == 'callx':
            for t, x in zip(e[4][1], e[3]):
                if t == 'f':
                    self.vote(x, 'F')
        elif op == 'mem':
            self.place(e[2])
        elif op == 'cv' and e[1] in ('i16', 'i8') and e[2][0] == 'mem' and e[2][1] in ('u16', 'u8') and SIZE[e[1]] == SIZE[e[2][1]]:
            self.vote(e[2], 'S')

    def sign(self, x, strong):
        """x is read as a signed number, or as one that is not."""
        s = 'S' if strong else 's'
        if x[0] == 'cv' and x[1] == 'i32' and x[2][0] == 'mem' and x[2][1] == 'u32':
            self.vote(x[2], s)
        elif x[0] == 'mem' and x[1] == 'u32' and strong:
            self.vote(x, 'U')
        elif x[0] == 'mem' and x[1] in ('i32', 'i16', 'i8'):
            self.vote(x, s)
        elif x[0] == 'cv' and x[2][0] == 'cv' and x[2][1] in ('i16', 'i8') and x[2][2][0] == 'mem':
            self.vote(x[2][2], 'S')
        elif x[0] == 'cv' and x[2][0] == 'mem' and x[2][1] in ('u16', 'u8'):
            self.vote(x[2], 'U')

    def place(self, l):
        """The words an address is made of: a pointer to its object, or an index."""
        l = self.E.named(l)
        b = l[2]
        if b[0] == 'at':
            self.data(('k', 'u32', self.E.terms(b[2], [])), b[1])
        elif b[0] in ('mb', 'el') and not l[3]:
            o = self.E.T.laid(b[1])
            f = b[2][0][1] if len(b[2]) == 1 else None
            at = next((x[0] for x in o or () if x[1] == f), None)
            if at is not None:
                self.data(('k', 'u32', self.E.terms(b[3], []) - at), b[1])
                if b[0] == 'el' and l[1] in SIZE:  # a table with a name of its own in the middle of a record
                    self.data(('k', 'u32', self.E.terms(b[3], [])), l[1])
        if b[0] == 'at' and b[1] in SIZE and not l[3] and b[1] not in ('q', 'u64'):  # words by a pointer to them
            a = []
            c = self.E.terms(b[2], a)
            z = SIZE[b[1]]
            ones = [x for x in a if self.E.multiple(x)[0] == 1]
            if len(ones) == 1 and ones[0][0] == 'mem' and c % z == 0 and abs(c) < 0x10000 and all(self.E.multiple(x)[0] % z == 0 for x in a if x is not ones[0]):
                self.vote(ones[0], '*' + {4: 'i32', 2: b[1], 1: b[1]}[z])
        if b[0] == 'at' and b[1] not in SIZE:
            a = b[2]
            self.vote(a, '*' + b[1])
            x = bare(a)
            if x[0] == '+':
                for y in x[2:4]:
                    if bare(y)[0] == 'mem' and self.E.scaled(x[3] if y is x[2] else x[2], b[1]):
                        self.vote(y, '*' + b[1])
        for p in l[3]:
            if p[0] == '[':
                self.sign(p[1], False)

    def stmt(self, s):
        for e in exprs(s):
            walk(e, self.look)
        if s[0] == 'store':
            self.place(s[1])
            v = bare(s[2])
            if self.E.floaty(v):
                self.vote(('mem', s[1][1], s[1]), 'f' if v[0] == 'loc' else 'F')
            elif v[0] == 'loc' and self.E.typ[v[2]][0] == '*':
                self.vote(('mem', s[1][1], s[1]), self.E.typ[v[2]])
            elif v[0] == 'k' and s[1][1] == 'u32' and v[2] and self.round(v[2]):
                self.vote(('mem', s[1][1], s[1]), 'f')
            elif v[0] == 'k' and s[1][1] in ('u32', 'u16', 'u8') and v[2] >> (8 * SIZE[s[1][1]] - 1) & 1 and v[2] >> (8 * SIZE[s[1][1]] - 8) & 255 == 255:
                self.vote(('mem', s[1][1], s[1]), 's')  # -1
            elif v[0] == 'mem' and v[1] == s[1][1]:
                a, b = field(self.E.named(v[2]), self.E.T), field(self.E.named(s[1]), self.E.T)
                if a and b and a != b:
                    a, b = self.E.of_field(a), self.E.of_field(b)
                    self.out.setdefault(a, {})['=' + b] = 1
                    self.out.setdefault(b, {})['=' + a] = 1
        elif s[0] == 'set':
            t = self.E.typ[s[1]]
            if t == 'F':
                self.vote(s[2], 'f')
            elif t[0] == '*':
                self.vote(s[2], t)
        elif s[0] == 'call':
            c = re.match(r'[A-Za-z]\w*?__(\d+)(\w+)', s[3].get('sym') or '')
            if c and s[3].get('method') and s[2] and c[2][:int(c[1])] in self.E.T.structs:
                self.data(s[2][0], c[2][:int(c[1])], 5)
            for t, x in zip(s[3]['params'], s[2]):
                if t == 'f':
                    self.vote(x, 'F')

    @staticmethod
    def round(v):
        """Whether a word is plainly a float: 1.0, 0.5, 100.0."""
        e = v >> 23 & 255
        return 100 <= e <= 150 and v & 0x7ff == 0

    def body(self, body):
        self.E.each(body, self.stmt, lambda e: walk(e, self.look))


def decide(votes, T, known=None):
    """Each field's kind: 'F', '*CFrame', 'S' (signed), or nothing (as it is declared)."""
    kind = {}

    def scalar(k):
        t, f = k.lstrip('%').split('.')
        m = T.member(t, f)
        return m and m[0]
    for k, v in votes.items():
        if k[0] == '&' or k in NOT:
            continue
        t = scalar(k)
        if t not in SIZE:
            continue
        ptr = {x: n for x, n in v.items() if x[0] == '*' and (known is None or x[1:] in known)}
        words = {x: n for x, n in v.items() if x[0] == '*' and x[1:] in ELEMENT}
        if not ptr and len(words) == 1:
            ptr = words
        n = lambda *x: sum(v.get(y, 0) for y in x)
        if t in ('u32', 'i32') and ptr and max(ptr.values()) > n('F', 'S', 'U') and max(ptr.values()) * 2 > sum(ptr.values()):
            kind[k] = max(ptr, key=ptr.get)
        elif t == 'u32' and n('F', 'f') and n('F') + n('f') > n('S', 'U', 's', 'bits') and not ptr:
            kind[k] = 'F' if n('F') else 'f'
        elif t in ('u32', 'u16', 'u8') and n('S', 's') and n('S') >= n('U') and n('S', 's') > n('U', 'bits'):
            kind[k] = 'S'
    # a word only copied to or from a float is one
    again = True
    while again:
        again = False
        for k, v in votes.items():
            if k in kind or k[0] == '&' or scalar(k) != 'u32' or any(x[0] in '*' or x in ('S', 'U', 'bits', 's') for x in v):
                continue
            ks = {kind.get(x[1:]) for x in v if x[0] == '='}
            if ks and len(ks - {None}) == 1 and (ks - {None}) <= {'F'}:
                kind[k] = 'f'
                again = True
    for k, v in votes.items():  # a vector's w, as its x, y and z
        if kind.get(k) == 'f' and k[-1] in 'wW':
            if all(kind.get(k[:-1] + c) == 'F' for c in ('xyz' if k[-1] == 'w' else 'XYZ')):
                kind[k] = 'F'
    return kind


ELEMENT = {'i8': 'char', 'u8': 'uint8_t', 'i16': 'int16_t', 'u16': 'uint16_t', 'i32': 'int', 'f32': 'Float'}
NAMES = {'F': 'Float', 'u32': 'int32_t', 'u16': 'int16_t', 'u8': 'int8_t'}


def literal(b):
    """A float's word as C++ text."""
    f = struct.unpack('<f', struct.pack('<I', b))[0]
    for n in range(1, 10):
        s = f'{f:.{n}g}'
        if 'inf' not in s and 'nan' not in s and struct.pack('<f', float(s)) == struct.pack('<I', b):
            return (str(float(s)) if 'e' not in str(float(s)) else s) + 'f'
    return f'Float::raw({b:#x})'


NOT = {'BtActStatus.motion', 'World.shopItemFlags',  # (a number; one of a table of members)
       'World.bgmBgTo', 'World.sndSetBgTo', 'World.sndVoiceBgTo', 'World.sndSPSeBgTo', 'World.atoraVilTag', 'World.opMessages'}


FLOATS = {f'World.setsumei{x}{i}' for x in ('X', 'Y', 'Angle') for i in range(1, 6)}  # (reached through a table of members)


def virtuals(text, methods):
    """The tables' members as the methods they are: Method<void(Address, int)> step; -- called as one."""
    c = {'i': 'int', 'p': 'Address', 'f': 'Float', 'l': 'uint64_t', 'q': 'Quad', 'v': 'void'}
    out, cur = [], None
    for line in text.split('\n'):
        m = re.match(r'\s*struct (\w+)\s*$', line)
        cur = m[1] if m else cur
        q = re.match(r'(\s*)u?int32_t (\w+);', line)
        s = q and methods.get(f'{cur}.{q[2]}')
        if s:
            line = f"{q[1]}Method<{c[s['ret']]}({', '.join(c[p] for p in s['params'])})> {q[2]};" + line[q.end():]
        out.append(line)
    return '\n'.join(out)


def declare(text, kind, T, own=''):
    """The headers' text with the members so declared; the structs a Pointer names are declared ahead."""
    done = {}
    out, cur, view = [], None, None
    for line in text.split('\n'):
        m = re.match(r'\s*(?:struct|class|union)\s+(?:alignas\(\d+\)\s+)?(\w+)\s*(?:final\s*)?$', line)
        if m:
            cur = m[1][:-6] if m[1].endswith('Fields') and m[1][:-6] in T.structs else m[1]
        v = re.match(r'\s*inline (\w+)Fields \w+\(', line)
        if v:
            view = v[1]
        if re.match(r'\s*return \{\*', line) and view:
            i = [-1]
            names = list(T.structs.get(view + 'Fields', {}))

            def piece(q):
                i[0] += 1
                d = done.get(f'{own}{view}.{names[i[0]]}') if i[0] < len(names) else None
                t = T.member(view, names[i[0]]) if d else None
                return q[0] if not d or not t else q[0].replace(q[1], f'Pointer<{ELEMENT.get(d[1:], d[1:])}>' if d[0] == '*' else NAMES[d if d == 'F' else t[0]])
            line = re.sub(r'(?<=[{ ])\*(?:reinterpret_cast|Ptr)<(\w+)', piece, line)
        m = re.match(r'(\s*)(?:uint32_t|int32_t|uint16_t|uint8_t) (&?)(\w+)((?:\[[^\]]*\])*)( = [^;]*)?;', line)
        k = m and kind.get(f'{own}{cur}.{m[3]}')
        note = line.split('//', 1)[1] if '//' in line else ''
        if m and cur in done.get('', ()) and line.rstrip().endswith(';') and m[2]:  # (its pieces: as the whole is)
            k = done.get(f'{own}{cur}.{m[3]}')
        elif k == 'f':  # only ever moved through a float register: one if its comment says so
            k = 'F' if re.search(r'\bfloats?\b', note) else None
        if k and k[0] == '*' and re.search(r'\bnumber\b', note) and not re.search(r'pointer|\*', note):
            k = None
        if m and (not k or k == 'S') and re.match(r'\s*u?int32_t', line):  # nothing says so but its comment
            p = re.search(r'\((\w+) \*(?:[):,;]| of)', note)
            if p and p[1] in T.structs and f'{cur}.{m[3]}' in ({f'{cur}.{x}' for x in T.structs.get(cur, ())}):
                k = '*' + p[1]
        if m and not k and re.match(r'\s*uint32_t [^&]', line) and f'{cur}.{m[3]}' not in NOT:
            if re.search(r'\bfloat bits\b|\(a float\)', note) and "the caller's" not in note or cur == 'FMatrix' or f'{cur}.{m[3]}' in FLOATS:
                k = 'F'
            elif re.search(r'\(int\b', note):
                k = 'S'
        if k and T.member(cur, m[3]):
            t0 = T.member(cur, m[3])[0]
            t = f'Pointer<{ELEMENT.get(k[1:], k[1:])}>' if k[0] == '*' else NAMES[k if k == 'F' else t0]
            done[f'{own}{cur}.{m[3]}'] = k
            done.setdefault('', set()).add(cur)
            if k == 'F':
                line = re.sub(r' \((?:as )?float bits\)|, (?:as )?float bits(?=\))|(?<=\()float bits[;:,] ', '', line)
            init = m[5] or ''
            if init[3:].strip() == '{}':
                pass
            elif init and k == 'F':
                v = T.const(init[3:])
                init = f' = {literal(v & 0xffffffff)}' if v is not None else init
            elif init and k[0] == '*':
                v = T.const(init[3:])
                init = '' if v == 0 else f' = Pointer<{ELEMENT.get(k[1:], k[1:])}>({init[3:]})'
            elif init and T.const(init[3:]) is not None:
                n = 8 * SIZE[t0]
                v = T.const(init[3:]) & (1 << n) - 1
                if v >> n - 1:
                    init = f' = {v - (1 << n)}'
            line = f'{m[1]}{t} {m[2]}{m[3]}{m[4]}{init};' + line[m.end():]
        out.append(line)
    done.pop('', None)
    return '\n'.join(out), done
