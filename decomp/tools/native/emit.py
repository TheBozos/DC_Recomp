"""The converted routine as C++ text (game.h's forms)."""
import re
import struct

from cparse import Unsupported
from flow import Webs, exprs, has_mem, locs, lsubs, lwalk, subs, texprs, tuple_sig, walk
from layout import SIZE
from lower import SIGNED, arith, conv, k, wrap
from pointed import WORD, pointed

PREC = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '<': 9, '>': 9, '<=': 9, '>=': 9, '==': 8, '!=': 8, '&': 7,
        '^': 6, '|': 5, '&&': 4, '||': 3, '?': 2}
CT = {'i8': 'int8_t', 'u8': 'uint8_t', 'i16': 'int16_t', 'u16': 'uint16_t', 'i32': 'int', 'u32': 'uint32_t', 'i64': 'int64_t',
      'u64': 'uint64_t', 'b': 'bool', 'q': 'Quad', 'F': 'Float'}
KEYWORDS = set('''auto bool break case catch char class const continue default delete do double else enum explicit extern false
float for friend goto if inline int long namespace new operator private protected public register return short signed sizeof
static struct switch template this throw true try typedef union unsigned using virtual void volatile while xor or and not
near far min max abs at turn world word'''.split())


# Members reached alone: the save record's end is on a host page the sound driver's buffers share, which stays in guest
# RAM (record.cpp), so a pointer to the whole of it does not reach them.
TAIL = {'CSaveData': {'mapInitFlags', 'mapVisits', 'dungeonQuests', 'mardanCatches', 'demonShaftQuest', 'gap12F9C'}}


def alike(a, b):
    """Whether a word of either type is the same bytes in a register, but for how it is widened."""
    return a in SIZE and b in SIZE and SIZE[a] == SIZE[b] <= 4 and 'f32' not in (a, b)


PURE = {'Float', 'int', 'uint32_t', 'int16_t', 'int8_t', 'uint8_t', 'uint16_t', 'fptosi', 'asFloat', 'uint64_t'}  # (what touches no memory)
TEXT = {'strcpy', 'strcat', 'strcmp', 'strlen', 'strncpy', 'strncmp', 'strchr', 'strtok', 'atoi', 'sprintf', 'printf'}


class Emit:
    def __init__(self, W, sig, names, callees, text_names, strings, floats):
        self.strings, self.floats = strings, floats
        self.W, self.T, self.sig, self.callees = W, W.L.T, sig, callees
        self.taken = set(KEYWORDS) | text_names
        self.name, self.typ = {}, {}
        self.pnames = names
        self.used_world = 0
        self.kinds = {}  # what the fields are declared as (kinds.py)

    def is_float(self, w):
        l = self.W.info[w]
        return l[0] in ('f', 'acc')

    # -- the fields' kinds
    def named(self, l):
        """The lvalue by the object it is in."""
        return (self.rebase(l) if l[2][0] in ('mb', 'el', 'at') else None) or l

    def kind(self, l):
        """'F', '*CFrame', 'S' or '': what the member an lvalue names is declared as."""
        if not self.kinds or l[1] not in SIZE:
            return ''
        w = self.buffer(l)
        if w:
            return {'f32': 'F', 'i32': 'S', 'i16': 'S', 'i8': 'S'}.get(w[3], '') if SIZE[w[3]] == SIZE[l[1]] else ''
        from kinds import field
        f = field(self.named(l), self.T)
        c = self.kinds.get(self.of_field(f), '') if f else ''
        return '*decomp::' + c[1:] if c[:1] == '*' and 'decomp::' + c[1:] in self.T.structs else c

    def of_field(self, f):
        """A field's name for its kind: '%' before one of a struct the source has its own of."""
        if f[0].startswith('decomp::'):
            return f'{f[0][8:]}.{f[1]}'
        return ('%' if 'decomp::' + f[0] in self.T.structs else '') + f'{f[0]}.{f[1]}'

    def points(self, x):
        """The type a variable or a member points to, or None."""
        while x[0] == 'cv' and SIZE.get(x[2][1], 16) == 4 and SIZE.get(x[1]) == 4:
            x = x[2]
        t = self.typ.get(x[2], '') if x[0] == 'loc' else self.kind(x[2]) if x[0] == 'mem' and SIZE.get(x[1]) == 4 else ''
        return t[1:] if t[:1] == '*' else None

    names = None  # the data's own names (globals.py)

    def spot(self, e):
        """An address counted from one of the game's own data: (the symbol, index into it or None, bytes left, terms left), or None."""
        if not self.names:
            return None
        a = []
        c = self.terms(e, a) & 0xffffffff
        g = self.names.find(c)
        if not g or any(self.points(x) or x[0] == 'sp' for x in a):
            return None
        s, name, t, size = g
        n = self.T.size(t) or 1
        q, r = divmod(c - s, n)
        i, rest = None, []
        for x in a:
            m = self.multiple(x)
            if m[0] > 0 and m[0] % n == 0 and (n > 1 or t in SIZE):
                y = conv(m[1], 'i32') if m[0] == n else arith('*', conv(m[1], 'i32'), k('i32', m[0] // n))
                i = y if i is None else arith('+', i, y)
            else:
                rest.append(m)
        if q:
            i = k('i32', q) if i is None else arith('+', i, k('i32', q))
        self.names.used.add(name)
        return g, i, r, rest

    def known(self, x):
        """The symbol a constant is the address of."""
        while x[0] == 'cv' and SIZE.get(x[1]) == 4 and SIZE.get(x[2][1]) == 4:
            x = x[2]
        if x[0] == 'k' and self.names and len(x) == 3 and x[2] >= 0x240000:
            g = self.names.exact(x[2] & 0xffffffff)
            if g:
                self.names.used.add(g[1])
                return g
        return None

    def data(self, e, want=None):
        """The text of an address in the game's data: GamePad, mainCharas + i, AddressOf(mainCharas + i, position)."""
        r = self.spot(e)
        if not r:
            return None
        (s, name, t, size), i, r, rest = r
        base = name if i is None else f'{name} + {self.ex(i, 13)}'
        if r == 0 and not rest:
            if want and want != t and t not in SIZE:
                p = self.inside(t, 0, [], want)
                if p and p[1] == want:
                    return f"AddressOf({base}, {self.path(p[0])})"
            return (base if i is None or want in (None, t) else f'({base})') + ('' if want in (None, t) else f'.as<{want}>()')
        if t in SIZE:
            return None
        p = self.inside(t, r, rest, want)
        if not p:
            return None
        return f'AddressOf({base}, {self.path(p[0])})' + ('' if want in (None, p[1]) else f'.as<{want}>()')

    def path(self, p):
        return ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in p)[1:]

    def pointer(self, x):
        """Its text."""
        while x[0] == 'cv':
            x = x[2]
        return self.name[x[2]] if x[0] == 'loc' else self.lv(x[2])

    def word(self, l):
        """A member's text where its plain word is wanted."""
        s, c = self.lv(l), self.kind(l)
        if c == 'F':
            return self.bits_of(s)
        if c[:1] == '*':
            return s + '.address'
        if c == 'S' and SIZE[l[1]] < 4:
            return f'{CT[l[1]]}({s})'
        return s

    def bits_of(self, s):
        return s[1:] + '->bits' if re.fullmatch(r'\*\w+', s) else s + '.bits'

    # -- names and types
    def prepare(self, body):
        W = self.W
        bases, raw = {}, {}

        def see(e):
            if e[0] == 'mem':
                lsee(e[2])

        def lsee(l):
            b = l[2]
            if b[0] in ('at', 'mb', 'el'):
                a = b[2] if b[0] == 'at' else self.rebase(l)[2][2] if self.rebase(l) else None
                T = b[1]
                while a and a[0] in ('cv',):
                    a = a[2]
                if a and T not in SIZE:
                    x = a if a[0] == 'loc' else a[2] if a[0] == '+' and a[2][0] == 'loc' and self.scaled(a[3], T) else None
                    if x:
                        bases.setdefault(x[2], {}).setdefault(T, 0)
                        bases[x[2]][T] += 1
        self.defs = {}

        def visit(s):
            for e in exprs(s):
                walk(e, see)
            if s[0] == 'store':
                lsee(s[1])
            if s[0] == 'set':
                self.defs.setdefault(s[1], []).append(s[2])
            if s[0] == 'call' and s[4]:
                self.defs.setdefault(s[4], []).append(('callx', None, s[1], s[2], tuple_sig(s[3])))
        self.each(body, visit, lambda e: walk(e, see))
        self.types(bases)
        self.frame_of(body)
        body = self.settle(body)
        self.defs, bases = {}, {}
        self.each(body, visit, lambda e: walk(e, see))
        self.types(bases)
        self.names_of(body)
        return body

    def types(self, bases):
        W = self.W
        for w in W.info:
            t = W.vt[w]
            if self.is_float(w):
                self.typ[w] = 'F'
            elif t == 'i32' and w in bases:
                self.typ[w] = '*' + max(bases[w], key=bases[w].get)
            else:
                self.typ[w] = t

    def names_of(self, body):
        W = self.W
        i = f = 0
        self.plist = []
        for n, t in enumerate(self.sig['params']):
            l = ('f', 12 + f) if t == 'f' else ('r', 4 + i) if i < 8 else ('sa', i)
            f, i = (f + 1, i) if t == 'f' else (f, i + 1)
            w = W.params.get(l)
            want = self.pnames[n] if self.pnames and n < len(self.pnames) else None
            if not want:
                want = 'self' if n == 0 and self.sig.get('method') else f'a{n}'
            if w is None or w not in self.W.info or w not in self.used:
                self.plist.append((('F' if t == 'f' else 'i32' if t in 'ip' else 'u64'), None, want))
                self.taken.add(want)
                continue
            if t == 'f':
                self.typ[w] = 'F'
            self.name[w] = self.free(want)
            self.plist.append((self.typ[w], w, self.name[w]))
        self.names_used = set()
        self.hints = {w: self.hint(w) for w in self.order if w not in self.name}
        self.scopes = [set()]
        # the frame's own objects
        self.frame_of(body)
        self.framed = {}
        for o, T in sorted(self.frames.items()):
            n = re.sub(r'^[CF](?=[A-Z])', '', T.split('::')[-1])
            self.framed[o] = (T, self.free(n[0].lower() + n[1:]))
        self.buffers_of(body)
        for o, (T, many) in sorted(self.buffers.items()):
            self.framed[~o] = (self.ELEMENT[T], self.free(self.buffer_name(T, many)))  # (~: an object with a gap there may have the offset itself)

    def frame_of(self, body):
        """The objects in the frame: by the members reached there, and by what the functions given their address take."""
        at, given = {}, {}

        def frame(l):
            l = (self.rebase(l) if l[2][0] in ('mb', 'el', 'at') else None) or l
            b = l[2]
            if b[0] == 'at' and b[1] not in SIZE and b[1] not in TAIL:
                a = b[2]
                while a[0] == 'cv':
                    a = a[2]
                if a[0] == 'sp':
                    c = at.setdefault(a[2], {})
                    c[b[1]] = c.get(b[1], 0) + 1

        def look(e):
            if e[0] == 'mem':
                frame(e[2])
            elif e[0] == 'callx':
                passed(e[2], e[3], e[4])

        def passed(target, args, ts):
            s = self.callee(target, ts)[1]
            if not s or s.get('varargs'):
                return
            ps = list(pointed(s['sym']))
            if s.get('method'):
                ps = [None] + ps
            if s['sym'].startswith('sceVu0'):
                args = [x for t, x in zip(s['params'], args) if t != 'f']
            for T, x in zip(ps, args):
                while x[0] == 'cv':
                    x = x[2]
                if T and x[0] == 'sp':
                    c = given.setdefault(x[2], {})
                    c[T] = c.get(T, 0) + 1

        def seen(s):
            for e in exprs(s):
                walk(e, look)
            if s[0] == 'store':
                frame(s[1])
            if s[0] == 'call':
                passed(s[1], s[2], tuple_sig(s[3]))
        self.each(body, seen, lambda e: walk(e, look))
        self.frames = {o: max(c, key=c.get) for o, c in at.items() if not re.fullmatch(r'u?int\d+_t|float|int|char', max(c, key=c.get))}
        for o, c in given.items():
            c = {T: n for T, n in c.items() if T in self.T.structs and self.T.size(T)}
            if o not in self.frames and c:
                self.frames[o] = max(c, key=c.get)
        for o, c in given.items():  # floats by their address: a vector where there is room for one
            if o not in self.frames and 'f*' in c and o % 16 == 0 and not any(o < x < o + 16 for x in [*self.frames, *given]):
                self.frames[o] = 'FVector'
        for o in list(self.frames):  # (nothing goes past the frame's end)
            if self.W.L.frame and o + (self.T.size(self.frames[o]) or 0) > self.W.L.frame and o not in at:
                del self.frames[o]

    buffers = {}

    def named_at(self, o):
        """The name of the frame's object or buffer at an offset, or None."""
        return (self.framed.get(~o) or self.framed.get(o) or (None, None))[1]

    ELEMENT = {'i8': 'char', 'u8': 'uint8_t', 'i16': 'int16_t', 'u16': 'uint16_t', 'i32': 'int', 'u32': 'uint32_t', 'f32': 'Float', 'u64': 'uint64_t', 'q': 'Quad'}

    def buffers_of(self, body):
        """The rest of the frame: texts, tables and words handed out by address, {offset: (element, whether several)}."""
        starts, words, given, tables, floats, ints = set(), [], {}, set(), [], []

        def at(l):  # the offset of a word
            a = []
            off = self.terms(l[2][2], a) if l[2][0] == 'at' and not l[3] else 0
            return next((x[2] + off for x in a if x[0] == 'sp'), None)

        def call(target, args, ts):
            s = self.callee(target, ts)[1]
            if s and not s.get('varargs') or s and s['sym'] in ('sprintf', 'printf'):
                ps = ([None] if s.get('method') else []) + list(pointed(s['sym']))
                for T, x in zip(['c*'] if s['sym'] == 'sprintf' else ps, args):
                    while x[0] == 'cv':
                        x = x[2]
                    if x[0] == 'sp' and T and T[-1] == '*':
                        given.setdefault(x[2], T[0])
                    if x[0] == 'sp' and s['sym'] in TEXT:
                        given.setdefault(x[2], 'c')

        def place(l, e=None):
            if l[2][0] == 'at' and not l[3] and l[2][1] in SIZE:
                a = []
                off = self.terms(l[2][2], a)
                sp = [x for x in a if x[0] == 'sp']
                if len(sp) == 1:
                    if len(a) == 1:
                        words.append((sp[0][2] + off, l[1], False))
                    else:
                        starts.add(sp[0][2] + off)
                        words.append((sp[0][2] + off, l[1], True))
                    for x in a:
                        if x is not sp[0]:
                            go(x)
                    return
            lsubs(l, lambda x: (go(x), x)[1])

        def go(e):
            if e[0] == 'sp':
                starts.add(e[2])
            elif e[0] == 'mem':
                place(e[2])
            else:
                if e[0] == 'callx':
                    call(e[2], e[3], e[4])
                if e[0] == 'asf' and e[2][0] == 'mem':
                    floats.append(at(e[2][2]))
                subs(e, lambda x: (go(x), x)[1])

        def seen(s):
            if s[0] == 'store':
                place(s[1])
                go(s[2])
                v = s[2]
                if SIZE.get(s[1][1]) == 4 and (v[0] == 'bits' or v[0] == 'k' and 0x38000000 <= v[2] & 0x7fffffff < 0x49000000):
                    floats.append(at(s[1]))
                elif SIZE.get(s[1][1]) == 4 and not (v[0] == 'k' and v[2] == 0):
                    ints.append(at(s[1]))
                return
            if s[0] == 'call':
                call(s[1], s[2], tuple_sig(s[3]))
            if s[0] == 'do' and s[1][:5] in ('bytes', 'copy:') and s[2][0][0] == 'sp':
                tables.add(s[2][0][2])
            for e in exprs(s):
                go(e)
        self.each(body, seen, go)
        inside = lambda o: any(self.covers(f, o) for f in self.frames)
        starts = sorted(o for o in starts if o >= 0 and not inside(o))  # (below 0: an index counted from further on)
        words = [w for w in words if w[0] >= 0]
        for o, _, _ in sorted(words):  # a word before any of them
            if not inside(o) and not any(x <= o and not any(inside(y) for y in range(x, o)) for x in starts):
                starts = sorted(starts + [o])
        self.buffers = {}
        for i, o in enumerate(starts):
            end = min((x for x in [*starts, self.W.L.frame or 1 << 30] if x > o), default=o + 4096)
            end = next((x for x in range(o + 1, min(end, o + 4096)) if inside(x)), end)
            mine = [(w - o, t, d) for w, t, d in words if o <= w < end]
            if o in given:
                T = WORD[given[o]]
            else:
                c = {}
                for _, t, _ in mine:
                    c[t] = c.get(t, 0) + 1
                c = {t: n for t, n in c.items() if t not in ('q', 'u64')} or c
                T = max(c, key=lambda t: (c[t], SIZE[t])) if c else 'u32' if o in tables else 'u8'
                n = [sum(x is not None and o <= x < end for x in xs) for xs in (floats, ints)]
                if T in ('u32', 'i32') and n[0] > n[1]:
                    T = 'f32'
            self.buffers[o] = (T, T == 'i8' or o in tables or any(w or d for w, _, d in mine) or not mine and T == 'u8')

    def buffer(self, l):
        """A word of one of them: (its offset, index, the index's variable part or None, the element)."""
        if not self.buffers or l[2][0] != 'at' or l[3] or l[2][1] not in SIZE:
            return None
        a = []
        off = self.terms(l[2][2], a)
        sp = [x for x in a if x[0] == 'sp']
        if len(sp) != 1 or len(a) > 2:
            return None
        off += sp[0][2]
        o = max((x for x in self.buffers if x <= off), default=None)
        if o is None or len(a) == 1 and any(self.covers(f, x) for f in self.frames for x in range(o, off + 1)):
            return None
        T = self.buffers[o][0]
        z, x = SIZE[T], None
        if len(a) == 2:
            c, x = self.multiple(a[0] if a[1] is sp[0] else a[1])
            if c != z:
                return None
        return None if (off - o) % z else (o, (off - o) // z, x, T)

    def handed(self, body):
        """What of the frame others may reach: [(offset, size or None where it is not known)] of the objects whose address goes anywhere."""
        out = set()

        def call(target, args, ts):
            s = self.callee(target, ts)[1]
            ps = []
            if s and not s.get('varargs'):
                ps = ([None] if s.get('method') else []) + list(pointed(s['sym']))
                if s['sym'].startswith('sceVu0'):
                    ps, it = [], iter(ps)
                    ps = [None if t == 'f' else next(it, None) for t in s['params']]
            for i, x in enumerate(args):
                y = x
                while y[0] == 'cv':
                    y = y[2]
                T = ps[i] if i < len(ps) else None
                if y[0] == 'sp':
                    n = self.T.size(T) if T and T != 'f*' and T in self.T.structs else 16 if T == 'f*' and self.frames.get(y[2]) == 'FVector' and s['sym'].startswith('sceVu0') else None
                    out.add((y[2], n))
                else:
                    go(x)

        def place(l):
            b = l[2]
            path = (b[2] if b[0] in ('mb', 'el') else ()) + l[3]
            for x in path:
                if x[0] == '[':
                    go(x[1])
            a = b[2] if b[0] == 'at' else b[3] if b[0] in ('mb', 'el') else None
            if a is None:
                lsubs(l, lambda x: (go(x), x)[1])
                return
            while a[0] == 'cv':
                a = a[2]
            if a[0] != 'sp':
                go(a)
            elif any(x[0] == '[' for x in path) or l[1] not in SIZE:
                out.add((a[2], b[0] == 'at' and self.T.size(b[1]) or None))

        def go(e):
            if e[0] == 'sp':
                out.add((e[2], None))
            elif e[0] == 'callx':
                go(e[2])
                call(e[2], e[3], e[4])
            elif e[0] == 'mem':
                place(e[2])
            else:
                subs(e, lambda x: (go(x), x)[1])

        def seen(s):
            if s[0] == 'store':
                place(s[1])
                go(s[2])
            elif s[0] == 'call':
                go(s[1])
                call(s[1], s[2], tuple_sig(s[3]))
            else:
                for e in exprs(s):
                    go(e)
        self.each(body, seen, go)
        return out

    def free(self, n):
        n = re.sub(r'\W', '_', n) or 'n'
        if n[0].isdigit():
            n = 'n' + n
        m, i = n, 2
        while m in self.taken:
            m = f'{n}{i}'
            i += 1
        self.taken.add(m)
        return m

    def call_it(self, w, out=None):
        """A variable's name where it is declared: its own there, though another place may use the same one."""
        n = re.sub(r'\W', '_', self.hints[w]) or 'n'
        if n[0].isdigit():
            n = 'n' + n
        m, i = n, 2
        while m in self.taken or any(m in x for x in self.scopes):
            m = f'{n}{i}'
            i += 1
        self.scopes[-1].add(m)
        self.names_used.add(m)
        self.name[w] = m

    def hint(self, w):
        es = self.defs.get(w, [])
        t = self.typ[w]
        for e in es:
            while e[0] in ('cv', 'sx', 'zx'):
                e = e[2]
            if len(es) > 1 and any(('loc' == x[0] and x[2] == w) for x in (e[2:4] if e[0] in '+-' else ())) and t == 'i32':
                return 'i'
            if e[0] == 'mem':
                p = [x[1] for x in e[2][3] if x[0] == '.'] or [x[1] for x in (e[2][2][2] if e[2][2][0] in ('mb', 'el') else ()) if x[0] == '.']
                if p:
                    n = p[-1]
                    return n[:-3] if n.endswith('Ptr') and len(n) > 4 else n
            if e[0] == 'callx':
                n = self.callee(e[2], e[4])[0] or ''
                n = re.sub(r'^(?:\w+::)?(?:[A-Z]\w*?_)?(?:Get|get|Search|Check)?', '', n)
                if n:
                    return n[0].lower() + n[1:]
        if t[0] == '*':
            n = re.sub(r'^C(?=[A-Z])', '', t[1:].split('::')[-1])
            return n[0].lower() + n[1:]
        return {'F': 'f', 'b': 'c', 'q': 'quad'}.get(t, 'n')

    def each(self, ss, visit, cond):
        for s in ss:
            if s[0] == 's':
                visit(s[1])
                if s[1][0] == 'eval':
                    cond(s[1][1])
            elif s[0] == 'if':
                cond(s[1])
                self.each(s[2], visit, cond)
                self.each(s[3], visit, cond)
            elif s[0] == 'switch':
                cond(s[1])
                for _, b in s[2]:
                    self.each(b, visit, cond)
            elif s[0] in ('do', 'while'):
                b, c = (s[1], s[2]) if s[0] == 'do' else (s[2], s[1])
                cond(c)
                self.each(b, visit, cond)
            elif s[0] == 'for':
                visit(s[1])
                cond(s[2])
                visit(s[3])
                self.each(s[4], visit, cond)
            elif s[0] == 'ret' and s[1]:
                cond(s[1])

    # -- addresses
    def scaled(self, e, T):
        """e as an index times the size of T."""
        n = self.T.size(T)
        if not n:
            return None
        while e[0] == 'cv' and SIZE.get(e[2][1], 16) == 4:
            e = e[2]
        if e[0] == '<<' and e[3][0] == 'k':
            c, x = 1 << e[3][2], e[2]
        elif e[0] == '*' and e[3][0] == 'k':
            c, x = e[3][2], e[2]
        elif e[0] == '*' and e[2][0] == 'k':
            c, x = e[2][2], e[3]
        else:
            m = self.multiple(e)
            if not m or m[0] == 1:
                return None
            c, x = m
        if x[0] == 'k' or c <= 0 or c % n:
            m = self.multiple(e)
            if not m or m[0] % n or m[0] <= 0:
                return None
            c, x = m
        else:
            m = self.multiple(x)
            if m and m[0] != 1:
                c, x = c * m[0], m[1]
        return arith('*', x, k('i32', c // n)) if c != n else x

    def multiple(self, e):
        """(c, x) when e is c * x written with shifts and sums of one x."""
        while e[0] == 'cv' and SIZE.get(e[2][1], 16) == 4 and SIZE[e[1]] == 4:
            e = e[2]
        if e[0] == '<<' and e[3][0] == 'k':
            m = self.multiple(e[2])
            return (m[0] << (e[3][2] & 31), m[1]) if m else None
        if e[0] == '*' and e[3][0] == 'k':
            m = self.multiple(e[2])
            return (m[0] * e[3][2], m[1]) if m else None
        if e[0] in ('+', '-'):
            a, b = self.multiple(e[2]), self.multiple(e[3])
            if a and b and a[1] == b[1]:
                return (a[0] + b[0] if e[0] == '+' else a[0] - b[0], a[1])
        return (1, e)

    def rebase(self, l):
        """A member reached at its own address as the object's: DC_MEMBER(T, f, p + off) -> p->f."""
        b = l[2]
        r = self.whole(l)
        if r:
            return r
        if b[0] == 'at':
            return None
        T, path, a = b[1], b[2], b[3]
        r = self.member_at(l)
        if r:
            return r
        if len(path) != 1 or (T, path[0][1]) not in self.T.offsets:
            return None
        off = self.T.offsets[T, path[0][1]]
        m = self.T.member(T, path[0][1])
        while a[0] == 'cv' and SIZE.get(a[2][1], 16) == 4:
            a = a[2]
        if b[0] == 'mb':
            if a[0] in ('+', '-') and a[3][0] == 'k' and (a[3][2] if a[0] == '+' else -a[3][2]) == off:
                return ('lv', l[1], ('at', T, a[2]), (path[0],) + l[3])
            if off == 0:
                return ('lv', l[1], ('at', T, a), (path[0],) + l[3])
            return None
        n = self.T.size(m[0])
        if not n or len(m[1]) != 1:
            return None
        if a[0] in ('+', '-') and a[3][0] == 'k':
            c, x = a[3][2] if a[0] == '+' else -a[3][2], a[2]
        else:
            c, x = 0, a
        if 0 <= c - off < n * (m[1][0] or 1 << 20) and (c - off) % n == 0:
            q = (c - off) // n
            if x[0] == '+':
                for p, i in ((x[2], x[3]), (x[3], x[2])):
                    s = self.scaled(i, m[0]) if n > 1 else i
                    if s:
                        return ('lv', l[1], ('at', T, p), (path[0], ('[', arith('+', conv(s, 'i32'), k('i32', q)))) + l[3])
        return None

    loose = False

    def settle(self, x):
        """The body with each word reached by its address alone (a pointer the text adds up) as the member it is."""
        if type(x) is list:
            return [self.settle(y) for y in x]
        if type(x) is not tuple:
            return x
        x = tuple(self.settle(y) if type(y) in (list, tuple) else y for y in x)
        if x and x[0] in ('mem', 'store') and len(x) == 3:
            l = x[2] if x[0] == 'mem' else x[1]
            if type(l) is tuple and len(l) == 4 and l[0] == 'lv' and l[2][0] == 'at' and l[2][1] in SIZE and not l[3] and l[1] == l[2][1] and l[1] != 'q':
                self.loose = True
                r = self.whole(l) or self.in_frame(l)
                self.loose = False
                t = r and self.kind_of(r)
                if t and x[0] == 'mem':
                    m = ('mem', t, ('lv', t) + r[2:])
                    return m if t == x[1] else ('cv', x[1], m)
                if t:
                    return ('store', ('lv', t) + r[2:], x[2] if t == l[1] else conv(x[2], t))
        return x

    def covers(self, f, o):
        """Whether the frame's object at f has a member at o (not a gap no one has named)."""
        ms = self.T.laid(self.frames[f])
        if ms is None:
            return f <= o < f + (self.T.size(self.frames[f]) or 1)
        for at, n, kind, dims, z in ms:
            for d in dims:
                z *= d
            if at <= o - f < at + z:
                return not n.startswith('gap')
        return False

    def in_frame(self, l):
        """A word of one of the frame's objects."""
        a = []
        off = self.terms(l[2][2], a)
        sp = [x for x in a if x[0] == 'sp']
        if len(sp) != 1:
            return None
        off += sp[0][2]
        o = max((x for x in self.frames if self.covers(x, off)), default=None)
        if o is None:
            return None
        p = self.descend(self.frames[o], off - o, [self.multiple(x) for x in a if x is not sp[0]], None, l[1])
        return ('lv', l[1], ('at', self.frames[o], ('sp', 'u32', o)), tuple(p)) if p else None

    def kind_of(self, l):
        """The type of the member an lvalue ends in."""
        T = l[2][1]
        for p in l[3]:
            if p[0] == '.':
                m = next((x for x in self.T.laid(T) or () if x[1] == p[1]), None)
                if m is None:
                    return None
                T = m[2]
        return T if T in SIZE else None

    def whole(self, l):
        """A member by the object it is in: DC_MEMBER(MonsterSlot, state, self + 0x1e3d0 + i * 400) -> self->slots[i].state."""
        _, t, b, path = l
        T = b[1]
        if t not in SIZE or b[0] == 'at' and T in SIZE and path:
            return None
        ts, off, leaf, kind = [], 0, None, T
        path = (tuple(b[2]) + ((('[', k('i32', 0)),) if b[0] == 'el' else ()) if b[0] != 'at' else ()) + tuple(path)
        dims = []
        for i, p in enumerate(path):
            if b[0] != 'at' and i == len(b[2]) + (b[0] == 'el'):  # (the address is the named member's own)
                ts, off = [], 0
            if p[0] == '.':
                m = next((x for x in self.T.laid(kind) or () if x[1] == p[1]), None)
                if m is None:
                    return None
                off += m[0]
                leaf, kind, dims, n = (kind, p[1]), m[2], list(m[3]), m[4]
            else:
                if not dims:
                    return None
                dims.pop(0)
                st = n
                for d in dims:
                    st *= d
                if p[1][0] == 'k':
                    off += st * wrap(p[1][2], 'i32')
                else:
                    ts.append((st, p[1]))
        a = []
        own = off  # (where the member named is in its object)
        if b[0] != 'at' and not l[3]:
            ts, off = [], 0
        off += self.terms(b[2] if b[0] == 'at' else b[3], a)
        if b[0] != 'at' and not l[3] and len(a) == 1 and a[0][0] == 'sp' and not any(p[0] == '[' and p[1][0] != 'k' for p in path):
            return ('lv', l[1], ('at', T, ('sp', 'u32', a[0][2] + off - own)), path) if a[0][2] + off >= own else None
        bases = [x for x in a if self.points(x)]
        if not bases and self.names:
            e = b[2] if b[0] == 'at' else b[3]
            if b[0] != 'at' and l[3]:
                e = arith('+', conv(e, 'i32'), k('i32', off - self.terms(e, [])))
            r = self.spot(e)
            if r and r[0][2] not in SIZE:
                (s, name, T0, size), i, q, rest = r
                p = self.descend(T0, q, ts + [(m[0], m[1]) for m in rest], leaf, t)
                if p:
                    e = ('k', 'u32', s)
                    if i is not None:
                        e = ('+', 'u32', e, conv(arith('*', i, k('i32', self.T.size(T0))), 'u32')) if i[0] != 'k' else ('k', 'u32', s + i[2] * self.T.size(T0))
                    return ('lv', l[1], ('at', T0, e), tuple(p))
        for x in bases:
            T0 = self.points(x)
            if T0 == T and b[0] != 'at' and off < (self.T.size(T) or 0):
                continue
            rest = list(ts)
            for y in a:
                if y is not x:
                    m = self.multiple(y)
                    rest.append((m[0], m[1]))
            r = self.descend(T0, off, rest, leaf, t)
            if r:
                return ('lv', l[1], ('at', T0, x), tuple(r))
        return None

    def descend(self, T, off, ts, leaf, t):
        """The members and indices that lead from a T to what is at off + the terms' (size, index)."""
        for at, f, kind, dims, n in self.T.laid(T) or ():
            many = 1
            for d in dims:
                many *= d
            if not at <= off < at + n * many:
                continue
            r, path, rest = off - at, [('.', f)], list(ts)
            left = list(dims)
            while left:
                left.pop(0)
                st = n
                for d in left:
                    st *= d
                i, keep = None, []
                for c, x in rest:
                    if c and c % st == 0 and (c != 1 or self.typ.get(x[2], 'i32') == 'i32' if x[0] == 'loc' else c != 1):
                        y = conv(x, 'i32') if c == st else arith('*', conv(x, 'i32'), k('i32', c // st))
                        i = y if i is None else arith('+', i, y)
                    else:
                        keep.append((c, x))
                q, r, rest = r // st, r % st, keep
                path.append(('[', k('i32', q) if i is None else arith('+', i, k('i32', q)) if q else i))
            if kind in SIZE:
                if r == 0 and not rest and (leaf == (T, f) or leaf is None and (kind == t or self.loose and alike(kind, t))):
                    return path
            else:
                more = self.descend(kind, r, rest, leaf, t)
                if more:
                    return path + more
        return None

    def address_of(self, e, want=None):
        """An address inside an object the routine holds: self.address + 0x1fcd0 + i * 13584 -> AddressOf(self, units[i])."""
        while e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1], 16) == 4:
            e = e[2]
        if e[0] not in ('+', '-', 'sp') or SIZE.get(e[1]) != 4:
            return None
        a = []
        off = self.terms(e, a)
        sp = [x for x in a if x[0] == 'sp']
        if len(sp) == 1:
            off += sp[0][2]
            o = max((x for x in self.frames if x <= off and self.covers(x, off)), default=None)
            r = o is not None and o in self.framed and self.inside(self.frames[o], off - o, [self.multiple(y) for y in a if y is not sp[0]], want)
            if r and not any(p[0] == '.' and p[1].startswith('gap') for p in r[0]):
                s = f'AddressOf({self.framed[o][1]}, {self.path(r[0])})'
                return s if want is None or r[1] == want else f'{s}.as<{want}>()'
            return None
        for x in a:
            T = self.points(x)
            if not T:
                continue
            ts = [self.multiple(y) for y in a if y is not x]
            if any(m[0] == 1 for m in ts):
                continue
            r = self.inside(T, off, ts, want)
            if r:
                path, kind = r
                last = [d for p, d in zip(path, path[1:]) if d[0] == '[' and p[0] == '.']
                if kind in SIZE and last and path[-1][1][0] != 'k' and path[-1][1][0] == '*' and want is None:
                    return None
                f = ''.join('.' + p[1] if p[0] == '.' else f'[{self.ex(p[1])}]' for p in path)[1:]
                s = f'AddressOf({self.pointer(x)}, {f})'
                return s if want is None or kind == want else f'{s}.as<{want}>()'
        return None

    def inside(self, T, off, ts, want):
        """As descend(), to whatever starts there: the outermost, or the one of the type wanted."""
        for at, f, kind, dims, n in self.T.laid(T) or ():
            many = 1
            for d in dims:
                many *= d
            if not at <= off < at + n * many:
                continue
            r, path, rest = off - at, [('.', f)], list(ts)
            left = list(dims)
            while left:
                left.pop(0)
                st = n
                for d in left:
                    st *= d
                i, keep = None, []
                for c, x in rest:
                    if c and c % st == 0 and c != 1:
                        y = conv(x, 'i32') if c == st else arith('*', conv(x, 'i32'), k('i32', c // st))
                        i = y if i is None else arith('+', i, y)
                    else:
                        keep.append((c, x))
                q, r, rest = r // st, r % st, keep
                path.append(('[', k('i32', q) if i is None else arith('+', i, k('i32', q)) if q else i))
            here = (path, kind) if r == 0 and not rest else None
            if here and (want is None or kind == want or kind in SIZE):
                return here
            more = self.inside(kind, r, rest, want) if kind not in SIZE else None
            if more and (not here or more[1] == want):
                return (path + more[0], more[1])
            return here
        return None

    def terms(self, e, out, sign=1):
        while e[0] == 'cv' and SIZE.get(e[2][1], 16) == 4:
            e = e[2]
        if e[0] == '+':
            return self.terms(e[2], out, sign) + self.terms(e[3], out, sign)
        if e[0] == '-' and e[3][0] == 'k':
            return self.terms(e[2], out, sign) - sign * wrap(e[3][2], 'i32')
        if e[0] == 'k':
            return sign * wrap(e[2], 'i32')
        out.append(e)
        return 0

    def member_at(self, l):
        """DC_MEMBER(T, a[0].f, p + offset + i * size) -> p->a[i].f (the constant index the text has included)."""
        b = l[2]
        T, path = b[1], b[2] + ((('[', k('i32', 0)),) if b[0] == 'el' else ())
        off, t, arrays = 0, T, []
        m = None
        for i, p in enumerate(path):
            if p[0] == '.':
                if (t, p[1]) not in self.T.offsets:
                    return None
                off += self.T.offsets[t, p[1]]
                m = self.T.member(t, p[1])
                t, dims = m[0], list(m[1])
            else:
                n = self.T.size(t)
                if not n or p[1][0] != 'k' or not dims:
                    return None
                dims.pop(0)
                for d in dims:
                    n *= d or 1
                off += n * p[1][2]
                arrays.append((i, n))
        ts = []
        c = self.terms(b[3], ts) - off
        if not ts:
            return None
        path = list(path)
        rest = []
        for x in ts:
            for q, (i, n) in enumerate(arrays):
                mm = self.multiple(x)
                if n > 1 and mm and mm[0] > 0 and mm[0] % n == 0 and mm[1][0] != 'k' and (mm[0] != 1):
                    s = mm[1] if mm[0] == n else arith('*', conv(mm[1], 'i32'), k('i32', mm[0] // n))
                    old = path[i][1]
                    path[i] = ('[', arith('+', conv(s, 'i32'), old) if old[0] == 'k' and old[2] or old[0] != 'k' else conv(s, 'i32'))
                    break
            else:
                rest.append(x)
        for i, n in arrays:
            if c > 0 and c % n == 0 and c < n * 4096:
                path[i] = ('[', arith('+', path[i][1], k('i32', c // n)) if path[i][1][0] != 'k' else k('i32', path[i][1][2] + c // n))
                c = 0
        if c or not rest:
            return None
        base = rest[0]
        for x in rest[1:]:
            base = arith('+', conv(base, 'i32'), conv(x, 'i32'))
        if any(p[0] == '[' and p[1][0] == 'k' and p[1][2] < 0 for p in path):
            return None
        return ('lv', l[1], ('at', T, base), tuple(path) + l[3])

    within = False  # in a sum that is no member's address: nor are its parts

    def parts(self, e):
        out = []
        self.terms(e, out)
        return out

    # -- expressions: text and its precedence
    def ex(self, e, p=0):
        t, q = self.e(e)
        return f'({t})' if q < p else t

    def num(self, t, v):
        if t == 'b':
            return 'true' if v else 'false'
        if t in ('u64', 'i64'):
            return (f'{v:#x}' if abs(v) > 0xffff else str(v)) + ('ull' if t == 'u64' and v >> 63 else '')
        v = wrap(v, 'i32')
        if abs(v) < 0x10000 or v % 1000 == 0 and abs(v) < 10**7:
            return str(v)
        return f'{v & 0xffffffff:#x}'

    def e(self, e):
        if e[0] == 'vu':
            return self.vector(e[2], e[3:]), 20
        op, t = e[0], e[1]
        if op in ('+', '-') and t in ('i32', 'u32'):
            a = self.address_of(e) if not self.within else None
            if not a and not self.within and any(self.points(x) for x in self.parts(e)):
                self.within = True
                try:
                    return self.e(e)
                finally:
                    self.within = False
            if a:
                return (f'{a}.address', 20) if t == 'u32' else (f'int({a}.address)', 20)
        if op == 'k' and t in ('i32', 'u32'):
            g = self.known(e)
            if g:
                return g[1] + '.address', 20
            if e[2] >= 0x240000 and self.names and len(e) == 3 and e[2] not in self.strings:
                s = self.names.string(e[2])
                if s and re.search(r'[A-Za-z0-9%]', s) and '*/' not in s:
                    return f'{e[2]:#x} /* "{s}" */', 20
                s = self.data(e)
                if s:
                    return (f'{s}.address' if re.match(r'\w+$|AddressOf', s) else f'({s}).address'), 20
        if op in ('+', '-') and t in ('i32', 'u32') and self.names and not self.within:
            s = self.data(e)
            if s:
                return (f'{s}.address' if re.match(r'\w+$|AddressOf', s) else f'({s}).address'), 20
        if op == 'k':
            if e[2] in self.strings and t in ('i32', 'u32', 'u64'):
                return f'{e[2]:#x} /* {self.strings[e[2]]} */', 20
            if len(e) > 3 and e[3]:
                return e[3], 20
            if t == 'q':
                return 'Quad{}', 20
            s = self.num(t, e[2])
            return s, 14 if s[0] == '-' else 20
        if op == 'loc':
            w = e[2]
            n = self.name[w]
            ty = self.typ[w]
            if ty == 'F':
                return n + '.bits', 20
            if ty[0] == '*':
                return f'{n}.address', 20
            return n, 20
        if op == 'tab':
            n, ty, vs = e[2].split('|')
            self.tables[n] = (ty, vs)
            return f'{n}[{self.ex(e[3])}]', 20
        if op == 'sp':
            if self.named_at(e[2]):
                return self.named_at(e[2]) + '.address', 20
            return f'frame + {e[2]:#x}' if e[2] else 'frame + 0', 12
        if op == 'cv':
            i = e[2]
            if i[0] == 'mem' and t in ('i16', 'i8') and SIZE[t] == SIZE.get(i[1]) and self.kind(i[2]) == 'S':
                return self.lv(i[2]), 20
            if i[1] == 'b' and t != 'q':
                x, q = self.number(i)
                return (x, q) if t in ('i32', 'u32') else (f'{CT[t]}({x})', 20)
            if t in ('i32', 'u32') and SIZE.get(i[1], 16) < 4 and (t == 'i32' or i[0] != 'k'):
                if t == 'i32' or i[1] not in SIGNED:
                    return (self.e(i) if t == 'i32' else (f'uint32_t({self.ex(i)})', 20))
            if t in ('i32', 'u32') and i[1] in ('i32', 'u32') and self.ctype(self.unsigned_too(i)) == t:
                return self.e(self.unsigned_too(i))
            if t == 'q':
                raise Unsupported('a quad made of a register')
            if i[1] == 'q':
                return self.quad(i) + 'low', 20
            return f'{CT[t]}({self.ex(i)})', 20
        if op in ('sx', 'zx'):
            return f'{CT[t]}({self.signed(conv(e[2], "i32" if op == "sx" else e[2][1]), 0)})', 20
        if op in ('+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>'):
            p = PREC[op]
            a, b = e[2], e[3]
            if t in ('i32', 'u32') and op in ('+', '-', '<<'):
                m = self.multiple(e)
                if m[0] > 2 and m[1] is not e and (op != '<<' or self.multiple(a)[0] != 1):
                    return f'{self.ex(self.unsigned_too(m[1]), 13)} * {m[0]}', 13
            if t in ('i32', 'u32') and op in ('+', '-', '*', '&', '|', '^', '<<'):
                a = self.unsigned_too(a)
                b = self.unsigned_too(b)
                x, y = self.ex(a, p), self.ex(b, p + 1)
            else:
                x = self.signed(a, p)
                y = self.signed(b, p + 1) if op in '/%' else self.ex(self.unsigned_too(b), p + 1)
            mix = lambda z: z[0] in ('+', '-', '<<', '>>', '&', '|', '^') and z[0] != op or z[0] in ('*', '/', '%') and op in ('<<', '>>', '&', '|', '^')
            if op in ('<<', '>>', '&', '|', '^'):
                x = f'({x})' if mix(a) and x[0] + x[-1] != '()' else x
                y = f'({y})' if mix(b) and y[0] + y[-1] != '()' else y
            return f'{x} {op} {y}', p
        if op == 'cmp':
            p = PREC[e[2]]
            a, b = e[3], e[4]
            if b[0] == 'k' and b[2] == 0 and e[2] in ('!=', '==') and len(b) == 3:
                if e[2] == '!=':
                    return self.truth(a)
                s, q = self.truth(a)
                return '!' + (s if q >= 15 else f'({s})'), 15
            x = a
            while x[0] == 'cv' and SIZE.get(x[2][1], 16) <= SIZE.get(x[1], 0):
                x = x[2]
            if e[2] in ('==', '!=') and b[0] == 'k' and len(b) == 3 and x[0] == 'mem' and SIZE.get(x[1], 4) < 4 and x[1] in ('u8', 'u16') and self.kind(x[2]) == 'S' \
                    and all(y in ('i32', 'u32', 'u16', 'u8') for y in (a[1],)):
                n = 8 * SIZE[x[1]]
                if 0 <= b[2] < 1 << n:
                    return f'{self.lv(x[2])} {e[2]} {b[2] - (1 << n) if b[2] >> n - 1 else b[2]}', p
            if e[2] in ('==', '!=') and a[1] in ('i32', 'u32'):
                a, b = self.unsigned_too(a), self.unsigned_too(b)
                if b[0] == 'k' and len(b) == 3:
                    v = wrap(b[2], 'i32')
                    if v < 0 and self.ctype(a) == 'u32':
                        return f'{self.ex(a, p + 1)} {e[2]} {v & 0xffffffff:#x}', p
                    return f'{self.ex(a, p + 1)} {e[2]} {self.num("i32", v)}', p
                return f'{self.ex(a, p + 1)} {e[2]} {self.ex(b, p + 1)}', p
            x = self.signed(a, p + 1)
            if a[1] == 'u32' and b[0] == 'k':
                return f'{x} {e[2]} {b[2] if b[2] < 0x10000 else hex(b[2])}', p
            return f'{x} {e[2]} {self.signed(b, p + 1)}', p
        if op == '!':
            return '!' + self.ex(e[2], 15), 15
        if op == '~':
            return '~' + self.ex(e[2], 15), 15
        if op in ('&&', '||'):
            p = PREC[op]
            side = lambda x: f'({self.ex(x)})' if x[0] in ('&&', '||') and x[0] != op else self.ex(x, p)
            return f'{side(e[2])} {op} {side(e[3])}', p
        if op == '?':
            return f'{self.ex(e[2], 3)} ? {self.ex(e[3], 3)} : {self.ex(e[4], 2)}', 2
        if op == 'mem':
            w = SIZE[t] < 4 and self.buffer(('lv', t, ('at', t, e[2][2][2]), ())) if e[2][2][0] == 'at' and not e[2][3] else None
            if w and SIZE[w[3]] == 4 and w[3] != 'f32':  # a word's low bytes
                return f'{CT[t]}({self.lv(("lv", w[3], ("at", w[3], e[2][2][2]), ()))})', 20
            return self.word(e[2]), 20
        if op == 'callx':
            return self.callt(e[2], e[3], e[4], t), 20
        if op == 'fcmp':
            p = PREC[e[2]]
            a, b = self.fpair(e[3], e[4], p + 1, p + 1)
            return f'{a} {e[2]} {b}', p
        if op == 'f2i':
            return f'int({self.fl(e[2])})', 20
        if op == 'mulh':
            return f'highProduct({self.ex(e[2])}, {self.ex(e[3])})', 20
        if op == 'turn':
            return f'turn({self.ex(e[2])})', 20
        if op in ('f+', 'f-', 'f*', 'f/', 'i2f', 'fneg', 'fsqrt', 'bits'):
            return f'{self.fl(e, 19)}.bits', 20
        raise Unsupported('text of ' + op)

    def quad(self, i):
        """A quadword's text, ready for its member."""
        s = self.ex(i, 19)
        return s[1:] + '->' if s.startswith('*Pointer<') else s + '.'

    def unsigned_too(self, e):
        """An operand whose sign says nothing where it goes."""
        while e[0] == 'cv' and e[1] in ('i32', 'u32') and e[2][1] in ('i32', 'u32'):
            e = e[2]
        return e

    def ctype(self, e):
        """The C++ type of e's text (a narrower one promoted)."""
        op, t = e[0], e[1]
        if op == 'k' and self.known(e):
            return 'u32'
        if op == 'k':
            return 'u32' if t in ('i32', 'u32') and not -0x10000 < wrap(e[2], 'i32') < 0x80000000 else 'i32' if t != 'u64' else t
        if op == 'loc':
            ty = self.typ[e[2]]
            return 'u32' if ty[0] in '*F' else 'i32' if SIZE.get(ty, 8) < 4 else ty
        if op in ('+', '-', '*', '&', '|', '^') and t in ('i32', 'u32'):
            a, b = self.ctype(self.unsigned_too(e[2])), self.ctype(self.unsigned_too(e[3]))
            return 'u32' if 'u32' in (a, b) else 'i32'
        if op == '<<' and t in ('i32', 'u32'):
            return self.ctype(self.unsigned_too(e[2]))
        if op == 'mem' and t == 'u32' and self.kind(e[2]) == 'S':
            return 'i32'
        if op == 'mem' and t == 'i32' and self.kind(e[2])[:1] == '*':
            return 'u32'
        if op == 'sp' or t in ('u32',) and op == 'mem':
            return 'u32'
        if op == 'callx':
            return {'i': 'i32', 'l': 'u64', 'f': 'u32'}.get(e[4][2], 'i32')
        if op == '?' and t in ('i32', 'u32'):
            a, b = self.ctype(e[3]), self.ctype(e[4])
            return 'u32' if 'u32' in (a, b) else 'i32'
        if op == 'cv' and t in ('i32', 'u32') and SIZE.get(e[2][1], 16) < 4 and t == 'i32':
            return 'i32'
        return 'i32' if SIZE.get(t, 8) < 4 else t

    def signed(self, e, p):
        """e where its sign matters: a cast only when the text's own type is the other."""
        t = e[1]
        if t not in ('i32', 'u32'):
            return self.ex(e, p)
        x = self.unsigned_too(e)
        if self.ctype(x) == t:
            return self.ex(x, p)
        if x[0] == 'k' and not self.known(x):
            return self.ex(k(t, x[2]), p) + ('u' if t == 'u32' else '')
        return f'{CT[t]}({self.ex(x)})'

    def number(self, i):
        """A condition's text where its value 0 or 1 is used: `x & 2` alone would be 2."""
        if i[0] == 'cmp' and i[2] == '!=' and i[4][0] == 'k' and i[4][2] == 0:
            a = i[3]
            while a[0] == 'cv' and SIZE.get(a[2][1], 0) in (1, 2, 4) and SIZE[a[1]] >= SIZE[a[2][1]]:
                a = a[2]
            if a[0] == '&' and a[3][0] == 'k' and a[3][2] == 1 or a[1] == 'b':
                return self.e(a)
            return f'{self.ex(a, 9)} != 0', 8
        return self.e(i)

    def truth(self, a):
        """a != 0 as a condition."""
        if a[0] == 'loc' and self.typ[a[2]][0] == '*':
            return self.name[a[2]], 20
        while a[0] == 'cv' and SIZE.get(a[2][1], 0) in (1, 2, 4) and SIZE[a[1]] >= SIZE[a[2][1]] and a[2][0] != 'k':
            a = a[2]
        if a[0] == 'loc' and self.typ[a[2]][0] == '*':
            return self.name[a[2]], 20
        if a[0] == 'mem' and self.kind(a[2])[:1] in ('*', 'S'):
            return self.lv(a[2]), 20
        return self.e(a)

    def fpair(self, a, b, p, q):
        """Two floats for one operator: one of them typed Float when both are literals."""
        x, y = self.fl(a, p), self.fl(b, q)
        if a[0] == 'k' and b[0] == 'k':
            x = f'Float({x})'
        return x, y

    def fl(self, e, p=0):
        """e (float bits) as a Float."""
        op = e[0]
        while op == 'cv' and e[2][1] in ('i32', 'u32'):
            e = e[2]
            op = e[0]
        s, q = None, 20
        if op == 'k':
            b = e[2] & 0xffffffff
            f = struct.unpack('<f', struct.pack('<I', b))[0]
            if b >> 23 & 255 == 255 or b >> 23 & 255 == 0 and b & 0x7fffff:
                return f'Float::raw({b:#x})'
            for n in range(1, 10):
                s = f'{f:.{n}g}'
                if struct.pack('<f', float(s)) == struct.pack('<I', b):
                    break
            if 'e' in s and 1e-5 <= abs(f) < 1e9:
                s = f'{float(s):.10f}'.rstrip('0') if abs(f) < 1 else str(int(float(s)))
                if struct.pack('<f', float(s)) != struct.pack('<I', b):
                    s = f'{f:.9g}'
            if '.' not in s and 'e' not in s:
                s += '.0'
            if s.endswith('.'):
                s += '0'
            q = 14 if s[0] == '-' else 20
            s += 'f'
        elif op == 'loc' and self.typ[e[2]] == 'F':
            s = self.name[e[2]]
        elif op in ('f+', 'f-', 'f*', 'f/'):
            o = op[1]
            q = PREC[o]
            a, b = self.fpair(e[2], e[3], q, q + 1)
            s = f'{a} {o} {b}'
        elif op == 'i2f':
            s = f'Float({wrap(e[2][2], "i32") if e[2][0] == "k" else self.signed(e[2], 0)})'
        elif op == 'fneg':
            s, q = '-' + self.fl(e[2], 15), 15
        elif op == '^' and e[3][0] == 'k' and e[3][2] & 0xffffffff == 0x80000000:
            s, q = '-' + self.fl(e[2], 15), 15
            if e[2][0] == 'k':
                s = f'-Float({self.fl(e[2])})'
        elif op == '&' and e[3][0] == 'k' and e[3][2] == 0x7fffffff:
            s = f'magnitude({self.fl(e[2])})'
        elif op == 'fsqrt':
            s = f'root({self.fl(e[2])})'
        elif op == 'bits':
            s = f'Float({self.host(e[2])})'
        elif op == '?':
            s, q = f'{self.ex(e[2], 3)} ? {self.fw(e[3])} : {self.fw(e[4])}', 2
        elif op == 'callx' and e[4][2] == 'f':
            s = self.callt(e[2], e[3], e[4], 'F')
        elif op == 'mem':
            s = f'Float({self.lv(e[2])})' if e[2][1] == 'f32' else self.lv(e[2]) if self.kind(e[2]) == 'F' else f'asFloat({self.word(e[2])})'
        else:
            return f'Float::raw({self.ex(e)})'
        return f'({s})' if q < p else s

    def fw(self, e):
        s = self.fl(e, 3)
        return f'Float({s})' if e[0] == 'k' else s

    def host(self, e):
        raise Unsupported('host float')

    # -- memory
    def lv(self, l):
        l0 = l
        if l[2][0] in ('mb', 'el', 'at'):
            r = self.rebase(l)
            if r:
                l = r
        _, t, b, path = l
        if b[0] == 'world':
            self.used_world += 1
            s = '@W'
        elif b[0] == 'view':
            s = f'{b[1]}({", ".join(["g_machine.ram"] * bool(b[2]) + [self.ex(x) for x in b[2]])})'
        elif b[0] in ('mb', 'el'):
            f = ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in b[2])[1:]
            s = f'{"Member" if b[0] == "mb" else "Element"}({b[1].split("::")[-1]}, {f}, {self.ex(b[3])})'
        else:
            T, a = b[1], b[2]
            while a[0] == 'cv' and SIZE.get(a[2][1], 16) == 4:
                a = a[2]
            w = None if path else self.buffer(l)
            if w and SIZE[w[3]] == SIZE[t] and (t != 'f32' or w[3] == 'f32'):
                o, i, x, _ = w
                n = self.framed[~o][1]
                if x is None:
                    return f'{n}[{i}]' if i or self.buffers[o][1] else f'*{n}'
                return f'{n}[{self.ex(x)}{f" + {i}" if i > 0 else f" - {-i}" if i else ""}]'
            c = CT.get(T, T) if T != 'f32' else 'float'
            c = {'i32': 'int', 'u32': 'uint32_t'}.get(T, c)
            idx = None
            base = a
            g = self.spot(a) if self.names else None
            if g and g[2] == 0 and not g[3] and g[0][2] == T:
                name, i = g[0][1], g[1]
                rest = ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in path)
                if i is not None:
                    return f'{name}[{self.ex(i)}]{rest}'
                return f'{name}->{rest[1:]}' if rest[:1] == '.' else f'(*{name}){rest}' if rest else f'*{name}'
            if T not in SIZE and a[0] == '+':
                for x, i in ((a[2], a[3]), (a[3], a[2])):
                    s2 = self.scaled(i, T)
                    if s2 and (x[0] == 'loc' or x[0] == 'mem'):
                        base, idx = x, s2
                        break
            if base[0] == 'loc' and self.typ[base[2]] == '*' + T:
                n = self.name[base[2]]
            elif base[0] == 'mem' and self.points(base) == T:
                n = self.pointer(base)
            elif base[0] == 'mem' and self.points(base) and idx is None:
                n = f'{self.pointer(base)}.as<{c}>()'
            elif base[0] == 'sp' and self.framed.get(base[2], ('',))[0] == T:
                n = self.framed[base[2]][1]
            elif base[0] == 'sp' and base[2] in self.framed and idx is None:
                n = f'{self.framed[base[2]][1]}.as<{c}>()'
            elif g and g[2] == 0 and not g[3]:
                n, idx = (g[0][1] if g[1] is None else f'({g[0][1]} + {self.ex(g[1], 13)})') + f'.as<{c}>()', None
            else:
                n, idx = f'Pointer<{c}>({self.ex(a)})', None
            if idx is not None:
                s = f'{n}[{self.ex(idx)}]'
            elif path and path[0][0] == '.' and path[0][1] in TAIL.get(T, ()):
                rest = ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in path)
                return f'Field({T}, {rest[1:]}, {self.ex(a)})'
            elif path and path[0][0] == '.':
                rest = ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in path)
                return f'{n}->{rest[1:]}'
            else:
                s = f'*{n}'
                if path:
                    s = f'({s})'
        return s + ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in path)

    # -- calls
    def callee(self, target, ts):
        if target[0] == 'k':
            return self.callees(target[2])
        return None, None

    def callt(self, target, args, ts, want=None):
        sig = Webs.sigs.get(ts) or {'params': ts[1], 'ret': ts[2]}
        n, s = self.callee(target, ts)
        loose = not n or s.get('varargs')  # (its arguments go as they are)
        a = []
        for t, x in zip(sig['params'], args):
            if t == 'f':
                a.append(self.fl(x))
            elif t == 'p':
                a.append(self.arg(x))
            else:
                a.append(self.arg(x) if loose and t == 'i' and self.pointing(x) else self.ex(self.unsigned_too(self.strip(x, 'i32')) if t == 'i' else x))
        if 'port' in sig:
            taken = ', '.join(f'{{{x if type(x) is int else x[1]}, {y}}}' for x, y in zip(sig['regs'], a))
            return f"portSite{'64' if sig['ret'] == 'l' else ''}({sig['port']:#x}{', {' + taken + '}' if taken else ', {}' if sig['out'] else ''}{', ' + str(sig['out']) if sig['out'] else ''})"
        n, s = self.callee(target, ts)
        if n and s.get('varargs'):
            return f'{n}({", ".join(self.typed(t, x) for t, x in zip(a, sig["params"]))})'
        if n and sig.get('from'):
            told = len(sig['told'])
            return f'{n}.from({", ".join([hex(sig["from"])] + a[len(a) - told:])})({", ".join(a[:len(a) - told])})'
        if n:
            return f'{n}({", ".join(a)})'
        r = {'v': 'void', 'i': 'int', 'l': 'uint64_t', 'f': 'Float'}[sig['ret']]
        return f'callAt<{r}>({self.ex(target)}{"".join(", " + self.typed(t, x) for t, x in zip(a, sig["params"]))})'

    def unsign(self, text):
        return text if re.match(r'\d+$', text) else f'uint32_t({text})'

    def typed(self, text, t):
        return f'Float({text})' if t == 'f' else f'int64_t({text})' if t == 'l' else text

    def whole_int(self, text):
        """Whether the text is int(...) already."""
        if not text.startswith('int('):
            return False
        d = 0
        for i, ch in enumerate(text):
            d += {'(': 1, ')': -1}.get(ch, 0)
            if d == 0 and i > 3:
                return i + 1 == len(text)
        return False

    def pointing(self, x):
        """Whether arg() has better than a number's text for it."""
        while x[0] == 'cv' and SIZE.get(x[2][1], 16) == 4 and SIZE[x[1]] == 4:
            x = x[2]
        return x[0] == 'loc' and self.typ[x[2]][0] == '*' or x[0] == 'sp' and bool(self.named_at(x[2])) or x[0] == 'mem' and self.points(x) or \
            x[0] in ('k', '+', '-') and bool(self.names and (x[0] != 'k' or x[2] >= 0x240000) and self.data(x) or self.address_of(x))

    def arg(self, x):
        while x[0] == 'cv' and SIZE.get(x[2][1], 16) in (4, 1, 2) and SIZE[x[1]] == 4 and not (x[2][1] == 'b'):
            x = x[2]
        if x[0] == 'loc' and self.typ[x[2]][0] == '*':
            return self.name[x[2]]
        if x[0] == 'sp' and (~x[2] in self.framed or x[2] in self.framed and not self.frames[x[2]].endswith('Frame')):
            return self.named_at(x[2])
        if x[0] == 'mem' and self.points(x):
            return self.pointer(x)
        if x[0] in ('k', '+', '-') and self.names and (x[0] != 'k' or x[2] >= 0x240000):
            s = self.data(x)
            if s:
                return s
        return self.address_of(x) or self.ex(x)

    # -- statements
    def assign(self, w, e, decl):
        t = self.typ[w]
        n = self.name[w]
        if t == 'F':
            v = self.fl(e)
        elif t[0] == '*':
            x = e
            while x[0] == 'cv' and SIZE.get(x[2][1], 16) == 4:
                x = x[2]
            if x[0] == 'loc' and self.typ[x[2]] == t:
                v = self.name[x[2]]
            elif x[0] == 'mem' and self.points(x):
                v = self.pointer(x) + ('' if self.points(x) == t[1:] else f'.as<{t[1:]}>()')
            elif self.names and (x[0] != 'k' or x[2] >= 0x240000) and self.data(x, t[1:]):
                v = self.data(x, t[1:])
            elif self.address_of(x, t[1:]):
                v = self.address_of(x, t[1:])
            else:
                v = f'Pointer<{t[1:]}>({self.ex(x)})'
                if decl:
                    return f'Pointer<{t[1:]}> {n}({"nullptr" if x[0] == "k" and x[2] == 0 else self.ex(x)});'
                if x[0] == 'k' and x[2] == 0:
                    v = 'nullptr'
        else:
            v = self.ex(self.unsigned_too(self.strip(e, t)) if t in ('i32', 'u32') else self.strip(e, t))
        if decl:
            c = f'Pointer<{t[1:]}>' if t[0] == '*' else CT.get(t, t)
            return f'{c} {n} = {v};'
        if e[0] in ('+', '-') and e[2] == ('loc', e[1], w) and t in ('i32', 'u32', 'u64'):
            if e[3][0] == 'k' and e[3][2] == 1:
                return f'{n}{e[0] * 2};'
            return f'{n} {e[0]}= {self.ex(e[3])};'
        if t == 'F' and e[0] in ('f+', 'f-', 'f*', 'f/') and e[2] == ('loc', 'u32', w):
            return f'{n} {e[0][1]}= {self.fl(e[3])};'
        return f'{n} = {v};'

    def strip(self, e, t):
        """Conversions an assignment to t makes by itself."""
        while e[0] == 'cv' and t in SIZE and e[2][1] in SIZE and e[2][1] not in ('q', 'b') and SIZE[t] <= 4 and SIZE[e[1]] >= SIZE[t] and \
                (SIZE[e[2][1]] >= SIZE[t] or SIZE[e[1]] >= SIZE[e[2][1]]) and e[2][1] != 'f32':
            e = e[2]
        return e

    def store(self, s):
        l, e = s[1], s[2]
        t = l[1]
        o = l[2][2][2] if l[2][0] == 'at' and l[2][2][0] == 'sp' and not l[3] else None
        if o in self.frames and e[0] == 'mem' and self.T.size(self.frames[o]) == SIZE[t]:  # a small struct as it is
            y = self.lv(('lv', self.frames[o], ('at', self.frames[o], e[2][2][2]), ())) if e[2][2][0] == 'at' and not e[2][3] and l[2][1] in SIZE else None
            if y:
                return f'*{self.framed[o][1]} = {y};'
        x = self.lv(l)
        if t == 'f32':
            return f'{x} = float({self.fl(e)});'
        c = self.kind(l)
        if c == 'F':
            y = e
            while y[0] == 'cv' and SIZE.get(y[2][1]) == 4:
                y = y[2]
            if y[0] == 'mem' and self.kind(y[2]) != 'F' or y[0] in ('loc', 'callx', '&', '|', '+', '-', '*') and not self.floaty(y):
                return f'{self.bits_of(x)} = {self.ex(self.unsigned_too(e))};'
            if y[0] in ('f+', 'f-', 'f*', 'f/') and y[2] == ('mem', t, l) and not has_mem_index(l):
                return f'{x} {y[0][1]}= {self.fl(y[3])};'
            return f'{x} = {self.fl(y)};'
        if c[:1] == '*':
            y = e
            while y[0] == 'cv' and SIZE.get(y[2][1]) == 4:
                y = y[2]
            if y[0] == 'k' and y[2] == 0:
                return f'{x} = nullptr;'
            if self.points(y):
                return f'{x} = {self.pointer(y)}{"" if self.points(y) == c[1:] else f".as<{c[1:]}>()"};'
            a = (self.data(y, c[1:]) if self.names else None) or self.address_of(y, c[1:])
            if a:
                return f'{x} = {a};'
            return f'{x} = Pointer<{c[1:]}>({self.ex(self.unsigned_too(e))});'
        if c == 'S' and self.strip(e, t)[0] == 'k':
            n = 8 * SIZE[t]
            v = self.strip(e, t)[2] & (1 << n) - 1
            return f'{x} = {self.num("i32", v - (1 << n) if v >> n - 1 else v)};'
        if t == 'u32' and self.floaty(e):
            return f'{x} = {self.fl(e, 19)}.bits;'
        if t == 'u32' and e[0] == 'k' and self.float_member(l):
            return f'{x} = {self.fw(e)}.bits;' if e[2] else f'{x} = 0;'
        e = self.strip(e, t)
        if SIZE[t] == 4:
            e = self.unsigned_too(e)
        if e[0] in ('+', '-', '|', '&') and SIZE[t] <= 4:
            a = e[2]
            while a[0] == 'cv':
                a = a[2]
            if a == ('mem', t, l) and not has_mem_index(l):
                if e[0] in '+-' and e[3][0] == 'k' and e[3][2] == 1:
                    return f'{e[0] * 2}{x};' if x[0] == '*' else f'{x}{e[0] * 2};'
                return f'{x} {e[0]}= {self.ex(e[3])};'
        return f'{x} = {self.ex(e)};'

    def floaty(self, e):
        while e[0] == 'cv' and SIZE.get(e[2][1]) == 4:
            e = e[2]
        return e[0] in ('f+', 'f-', 'f*', 'f/', 'i2f', 'fneg', 'fsqrt') or e[0] == 'loc' and self.typ[e[2]] == 'F' or e[0] == 'callx' and e[4][2] == 'f' \
            or e[0] in '^&' and e[3][0] == 'k' and e[3][2] & 0xffffffff == {'^': 0x80000000, '&': 0x7fffffff}[e[0]] and self.floaty(e[2]) \
            or e[0] == '?' and (self.floaty(e[3]) or self.floaty(e[4]))

    def vector(self, text, es):
        """An operation of the vector unit's: its names are declared at the routine's top."""
        if text.startswith('bytes:'):
            return f'copyBytes({self.arg(es[0])}, {self.arg(es[1])}, {text[6:]});'
        if text.startswith('copy:'):
            return f'copyBlock({self.arg(es[0])}, {self.arg(es[1])}, {self.ex(es[2])}, {text[5:]});'
        self.vu |= {n for n in ('ctx', 'vf', 'acc') if re.search(rf'\b{n}\b', text)}
        return text.format(*(self.ex(e) for e in es))

    def float_member(self, l):
        from native import field
        return field(l, self.T) in self.floats

    def stmt(self, s, decl):
        if s[0] == 'set':
            return self.assign(s[1], s[2], decl)
        if s[0] == 'store':
            return self.store(s)
        if s[0] == 'call':
            c = ('callx', {'i': 'i32', 'l': 'u64', 'f': 'u32', 'v': 'i32'}[s[3]['ret']], s[1], s[2], tuple_sig(s[3]))
            Webs.sigs[tuple_sig(s[3])] = s[3]
            if s[4]:
                return self.assign(s[4], c, decl)
            return self.callt(s[1], s[2], tuple_sig(s[3])) + ';'
        if s[0] == 'turn':
            return 'loopTurned();'
        if s[0] == 'jt':
            return 'jumpTable();'
        if s[0] == 'eval':
            return self.ex(s[1]) + ';'
        if s[0] == 'do':
            return self.vector(s[1], s[2])
        raise Unsupported('statement ' + s[0])

    def run(self, body, indent):
        """The body's lines."""
        self.order, self.used = [], set()

        def note(l):
            if l not in self.used:
                self.used.add(l)
                self.order.append(l)

        def visit(s):
            for e in exprs(s):
                for l in locs(e):
                    note(l)
            if s[0] == 'set':
                note(s[1])
            if s[0] == 'call' and s[4]:
                note(s[4])
        self.each(body, visit, lambda e: [note(l) for l in locs(e)])
        self.body = body = self.prepare(body)
        from shape import gotos
        jumps = bool(gotos(body, {}))
        self.labels = {}
        self.declared = {w for _, w, _ in self.plist if w}
        lines, args = [], set(self.declared)
        self.places = []
        if jumps:
            top = self.jumped(body, indent)
            by = {}
            self.labels, self.declared, self.scopes = {}, args, [set()]
            for w in self.order:
                if w not in self.declared and w in top:
                    self.call_it(w)
                    by.setdefault(self.typ[w], []).append(self.name[w] + (' = 0' if w in self.W.maybe and self.typ[w][0] != '*' and self.typ[w] != 'q' else ''))
                    self.declared.add(w)
            for t, ns in by.items():
                c = f'Pointer<{t[1:]}>' if t[0] == '*' else CT[t]
                for i in range(0, len(ns), 10):
                    lines.append(f'{c} {", ".join(ns[i:i + 10])};')
            lines = ['    ' * indent + x for x in lines]
        self.tables, self.vu = {}, set()
        lines = self.numbered(self.passing(lines + self.objects(self.block(body, indent))))
        import textwrap
        heads = []
        if self.vu:  # (the vector unit's registers are the machine's still)
            heads.append(' ' * 4 * indent + 'R5900Context *ctx = g_machine.ctx;')
            heads += [' ' * 4 * indent + f'auto &{n} = ctx->vu0_{n};' for n in ('vf', 'acc') if n in self.vu]
        for n, (t, vs) in sorted(self.tables.items()):
            heads += [' ' * 4 * indent + x if not i else ' ' * 4 * (indent + 1) + x for i, x in
                      enumerate(textwrap.wrap(f'static constexpr {CT[t]} {n}[] = {{{vs}}};', 116 - 4 * indent))]
        return heads + lines

    def objects(self, lines):
        """A frame's object given all its members, one after the other: *rect = {x, y, 256, 120};"""
        fields = {n: list(self.T.structs.get(T, ())) for T, n in self.framed.values()}
        out, i = [], 0
        while i < len(lines):
            m = re.match(r'(\s*)(\w+)->(\w+) = (.*);$', lines[i])
            f = m and fields.get(m[2])
            if f and 1 < len(f) <= 4 and m[3] == f[0] and i + len(f) <= len(lines):
                vs = []
                for j, x in enumerate(f):
                    q = re.match(rf'{m[1]}{m[2]}->{x} = (.*);$', lines[i + j])
                    if not q or re.search(rf'\b{m[2]}\b|\+\+|--| = |frame \+', q[1]) or \
                            any(c not in PURE for c in re.findall(r'([\w>]+)\(', q[1])):
                        break
                    vs.append(q[1])
                if len(vs) == len(f):
                    out.append(f'{m[1]}*{m[2]} = {{{", ".join(vs)}}};')
                    i += len(f)
                    continue
            out.append(lines[i])
            i += 1
        return out

    TEMPORARY = {'IntRect': 'Rect', 'FVector': 'Vector'}  # (globals.h)

    def passing(self, lines):
        """An object made only to be handed to the next call is made there: set2DSprite(packet, texture, Rect(0, 0, 62, 35))."""
        given = re.compile(r'(\s*)\*(\w+) = \{(.*)\};$')
        for T, n in list(self.framed.values()):
            new = self.TEMPORARY.get(T)
            at = [i for i, x in enumerate(lines) if re.search(rf'\b{n}\b', x)] if new else []
            pairs, i = [], 0
            while i < len(at):
                m = given.match(lines[at[i]])
                if not m or m[2] != n or i + 1 == len(at):
                    break
                j = at[i + 1]
                x = lines[j]
                if any(not (q := given.match(y)) or q[1] != m[1] for y in lines[at[i]:j]) or not re.match(rf'{m[1]}(?:[^\s{{}}]|if \()', x) or \
                        re.match(r'\s*(?:for|while|do|else|switch|case|default|\w+:)\b', x) or 'callAt<' in x or \
                        len(re.findall(rf'\b{n}\b', x)) != 1 or not re.search(rf'[(,] ?{n}[,)]', x) or not x.endswith((';', ')')):
                    break
                calls = [c for c in re.findall(r'([\w>\])]+)\(', x) if c not in PURE | {'if', 'Rect', 'Vector', 'AddressOf'}]
                if len(calls) != 1 and re.search(r'->|\*\w|\w\.\w*[a-z]|\[', m[3]) or re.search(r'&&|\|\|| \? ', x):
                    break
                pairs.append((at[i], j, m[3]))
                i += 2
            else:
                if pairs:
                    for a, j, v in pairs:
                        lines[j] = re.sub(rf'([(,] ?){n}(?=[,)])', lambda q: f'{q[1]}{new}({v})', lines[j])
                        lines[a] = None
                    lines = [x for x in lines if x is not None]
        return lines

    def buffer_name(self, T, many):
        return 'text' if T == 'i8' else 'bytes' if T == 'u8' and many else 'values' if many else 'value'

    def numbered(self, lines):
        """The frame's objects still named, numbered again without holes."""
        text = '\n'.join(lines)
        used = {o: v for o, v in self.framed.items() if re.search(rf'\b{v[1]}\b', text)}
        mine, new, by = {n for _, n in self.framed.values()}, {}, {}
        for o, (T, n) in sorted(used.items(), key=lambda x: max(x[0], ~x[0])):
            b = re.sub(r'^[CF](?=[A-Z])', '', T.split('::')[-1])
            b = self.buffer_name(*self.buffers[~o]) if o < 0 else b[0].lower() + b[1:]
            k = by.get(b, 0) + 1
            while (m := b + (str(k) if k > 1 else '')) in self.taken and m not in mine or m in self.names_used or m in new.values():
                k += 1
            by[b] = k
            new[n] = m
        self.framed = {o: (T, new[n]) for o, (T, n) in used.items()}
        if any(a != b for a, b in new.items()):
            text = re.sub(r'\b\w+\b', lambda m: new.get(m[0], m[0]), text)
        return text.split('\n')

    def jumped(self, body, indent):
        """The variables a jump keeps out of their place: declared at the top."""
        top, args = set(), set(self.declared)

        def inside(ss):
            ls, gs = set(), {}

            def go(s):
                at[id(s)] = len(at)
                if s[0] == 'label':
                    ls.add(s[1])
                elif s[0] == 'goto':
                    gs[s[1]] = gs.get(s[1], 0) + 1
                for x in s[1:]:
                    down(x)

            def down(x):
                if type(x) is list:
                    for y in x:
                        go(y) if type(y) is tuple and y and type(y[0]) is str else down(y)
                elif type(x) is tuple and any(type(y) in (list, tuple) for y in x):
                    for y in x:
                        if type(y) is list:
                            down(y)
            down(ss)
            return ls, gs
        at = {}
        whole = inside(body)[1]
        order = dict(at)
        where = {}

        def labels(s):
            if type(s) in (list, tuple):
                if type(s) is tuple and len(s) > 1 and s[0] == 'label':
                    where[s[1]] = order.get(id(s), 0)
                for x in s:
                    labels(x)
        labels(body)
        while True:
            self.tables, self.vu, self.places, self.labels = {}, set(), [], {}
            self.declared, self.scopes = args | top, [set()]
            for w in top:
                self.call_it(w)
            self.block(body, indent)
            more = set()
            for w, ss, sets in self.places:
                ls, gs = inside(ss)
                if any(whole.get(l, 0) > gs.get(l, 0) for l in ls) or not sets and any(l not in ls and where.get(l, 0) < order[id(ss[0])] for l in gs):
                    more.add(w)
            if not more:
                return top
            top |= more

    def refs(self, s):
        """The variables a structured statement mentions."""
        out = set()

        def visit(q):
            for e in exprs(q):
                out.update(locs(e))
            if q[0] == 'set':
                out.add(q[1])
            if q[0] == 'call' and q[4]:
                out.add(q[4])
        self.each([s], visit, lambda e: out.update(locs(e)))
        return out

    def block(self, ss, n):
        self.scopes.append(set())
        out = self.lines(ss, n)
        self.scopes.pop()
        return out

    def lines(self, ss, n):
        pad = '    ' * n
        out = []
        refs = [self.refs(s) for s in ss]
        last = {}
        for i, r in enumerate(refs):
            for w in r:
                last.setdefault(w, []).append(i)

        def par(b, more=''):
            x = self.block(b, n + 1)
            return [pad + '{'] + x + [pad + '}' + more]

        def one(b):
            """A body: its one statement without braces when it is one line."""
            x = self.block(b, n + 1)
            return x if len(x) == 1 and not x[0].strip().startswith(('//', 'if', 'for', 'while', 'do')) and ':' not in x[0].split('"')[0].replace('::', '') .split('?')[0] \
                and not re.match(r'\s*(?:[A-Za-z_][\w:<>]*) \w+(?: = |\(|;)', x[0]) or len(x) == 1 and re.match(r'\s*(return|goto)\b', x[0]) else [pad + '{'] + x + [pad + '}']
        for i, s in enumerate(ss):
            new = [w for w in sorted(refs[i], key=lambda w: self.order.index(w)) if w not in self.declared]
            here = None
            if s[0] == 's' and s[1][0] in ('set', 'call'):
                w = s[1][1] if s[1][0] == 'set' else s[1][4]
                if w in new and w not in [l for e in exprs(s[1]) for l in locs(e)]:
                    here = w
            loopvar = None
            if s[0] == 'for' and s[1][1] in new and last[s[1][1]] == [i] and s[1][1] not in locs(s[1][2]):
                loopvar = s[1][1]
            for w in sorted(new, key=lambda w: w == loopvar):
                # declared inside the statement when nothing after it here uses it
                if w == here or w == loopvar:
                    if w == loopvar:
                        self.scopes.append(set())
                    self.call_it(w)
                    self.declared.add(w)
                    self.places.append((w, ss[i:] if w == here else ss[i:i + 1], True))
                    continue
                if last[w] == [i] and s[0] in ('if', 'switch', 'do', 'while', 'for') and not self.at_top(s, w):
                    continue
                t = self.typ[w]
                self.call_it(w)
                out.append(pad + (f'Pointer<{t[1:]}>' if t[0] == '*' else CT[t]) + f' {self.name[w]}' + (' = 0' if w in self.W.maybe and t[0] != '*' and t != 'q' else '') + ';')
                self.declared.add(w)
                self.places.append((w, ss[i:], False))
            if s[0] == 's':
                if s[1][0] == 'note':
                    out += [pad + '// ' + x for x in s[1][1] if x]
                else:
                    out.append(pad + self.stmt(s[1], here is not None))
            elif s[0] == 'if':
                out.append(f'{pad}if ({self.ex(s[1])})')
                out += one(s[2])
                b = s[3]
                if b:
                    if len(b) == 1 and b[0][0] == 'if':
                        x = self.block(b, n)
                        out.append(pad + 'else ' + x[0].strip())
                        out += x[1:]
                    else:
                        out.append(pad + 'else')
                        out += one(b)
            elif s[0] == 'while':
                out.append(f'{pad}while ({self.ex(s[1])})' if s[1] != ('k', 'b', 1) else f'{pad}for (;;)')
                out += one(s[2]) if s[2] else [pad + '{', pad + '}']
            elif s[0] == 'do':
                out.append(pad + 'do')
                x = self.block(s[1], n + 1)
                out += [pad + '{'] + x + [f'{pad}}} while ({self.ex(s[2])});']
            elif s[0] == 'for':
                a = self.stmt(s[1], loopvar is not None).rstrip(';')
                c = self.ex(s[2])
                out.append(f'{pad}for ({a}; {c}; {self.stmt(s[3], False).rstrip(";")})')
                out += one(s[4]) if s[4] else [pad + '{', pad + '}']
                if loopvar:
                    self.scopes.pop()
            elif s[0] == 'switch':
                out.append(f'{pad}switch ({self.ex(s[1])})')
                out.append(pad + '{')
                from shape import ends
                for v, b in s[2]:
                    if v is None and not b:
                        continue
                    for x in ([None] if v is None else v):
                        out.append(pad + ('default:' if x is None else f'case {self.num("i32", x)}:'))
                    x = self.block(b, n + 1)
                    if any(re.match(r'(?:const )?(?:[A-Z][\w:]*(?:<.*?>)?|int|bool|u?int\d+_t) \w+(?: = |\(|;)', y[4 * (n + 1):]) for y in x):
                        out += [pad + '{'] + x + ([] if ends(b) else [pad + '    break;']) + [pad + '}']
                    else:
                        out += x + ([] if ends(b) else [pad + '    break;'])
                out.append(pad + '}')
            elif s[0] == 'goto':
                out.append(f'{pad}goto {self.lab(s[1])};')
            elif s[0] == 'label':
                out.append('    ' * (n - 1) + self.lab(s[1]) + ':')
                if i + 1 == len(ss):
                    out.append(pad + ';')
            elif s[0] == 'ret':
                if s[1] is None:
                    if not (n == 2 and i + 1 == len(ss)):
                        out.append(pad + 'return;')
                else:
                    out.append(f'{pad}return {self.retval(s[1])};')
            else:
                out.append(pad + s[0] + ';')
        return out

    def at_top(self, s, w):
        """Whether w is read by the statement's own condition (so it lives outside the body)."""
        es = {'if': lambda: [s[1]], 'switch': lambda: [s[1]], 'do': lambda: [s[2]], 'while': lambda: [s[1]],
              'for': lambda: [s[2], s[1][2], s[3][2]]}[s[0]]()
        if any(w in locs(e) for e in es) or s[0] == 'for' and w in (s[1][1], s[3][1]):
            return True
        if s[0] in ('do', 'while', 'for'):  # a value that lives from one turn to the next
            b = s[1] if s[0] == 'do' else s[2] if s[0] == 'while' else s[4]
            return not self.first_set(b, w)
        if s[0] in ('if', 'switch'):
            bs = [s[2], s[3]] if s[0] == 'if' else [b for _, b in s[2]]
            return sum(any(w in self.refs(x) for x in b) for b in bs) > 1
        return False

    def first_set(self, b, w):
        """Whether the body always sets w before it reads it."""
        for s in b:
            if w in self.refs(s):
                if s[0] == 's' and s[1][0] in ('set', 'call'):
                    return w not in [l for e in exprs(s[1]) for l in locs(e)] and w == (s[1][1] if s[1][0] == 'set' else s[1][4])
                if s[0] == 'if' and w not in locs(s[1]):
                    return all(self.first_set(x, w) or not any(w in self.refs(q) for q in x) for x in (s[2], s[3])) and \
                        sum(1 for x in b if w in self.refs(x)) == 1
                if s[0] in ('do',):
                    return self.first_set(s[1], w)
                if s[0] == 'for' and s[1][1] == w and w not in locs(s[1][2]):
                    return True
                if sum(1 for x in b if w in self.refs(x)) == 1:  # nowhere but in this one's bodies
                    if s[0] == 'for' and w not in locs(s[2]) and w != s[3][1] and not any(w in locs(e) for e in (s[1][2], s[3][2])):
                        return self.first_set(s[4], w)
                    if s[0] == 'while' and w not in locs(s[1]):
                        return self.first_set(s[2], w)
                    if s[0] == 'switch' and w not in locs(s[1]):
                        return all(self.first_set(x, w) for _, x in s[2])
                return False
        return True

    def retval(self, e):
        r = self.sig['ret']
        if r == 'f':
            return self.fw(e) if e[0] == 'k' else self.fl(e)
        x = self.strip(e, 'i32') if r == 'i' else e
        if x[0] == 'loc' and self.typ[x[2]][0] == '*':
            return self.name[x[2]] + '.address'
        return self.ex(x)

    def lab(self, n):
        return self.labels.setdefault(n, f'L{len(self.labels) + 1}')


def has_mem_index(l):
    r = []
    lsubs(l, lambda x: (r.append(1) if 'callx' in str(x) else None, x)[1])
    return bool(r)
