"""The converted routine as C++ text (game.h's forms)."""
import os
import re
import struct

from cparse import Unsupported
from flow import Webs, exprs, has_mem, locs, lsubs, lwalk, subs, texprs, tuple_sig, walk
from layout import SIZE
from lower import SIGNED, arith, conv, k, wrap
from pointed import WORD, param_names, pointed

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


RAW = os.environ.get('NATIVE_RAW')  # a file to list the addresses with no member to name them in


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
        w = w or self.held(l)
        if w:
            T = w[3]
            return (T if T[0] == '*' else {'f32': 'F', 'i32': 'S', 'i16': 'S', 'i8': 'S'}.get(T, '')) if self.wide(T) == SIZE[l[1]] else ''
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
        if x[0] == 'callx':
            return self.answers(x[2], x[4])
        t = self.typ.get(x[2], '') if x[0] == 'loc' else self.kind(x[2]) if x[0] == 'mem' and SIZE.get(x[1]) == 4 else ''
        return t[1:] if t[:1] == '*' else None

    def answers(self, target, ts):
        """The type a call's result points to, or None."""
        if target[0] != 'k' or 'port' in (Webs.sigs.get(ts) or {}):
            return None
        s = self.callee(target, ts)[1]
        return s and s.get('answers')

    @staticmethod
    def wide(T):
        """The size of a word, or of a pointer to one."""
        return 4 if T[0] == '*' else SIZE.get(T)

    def ptype(self, T):
        """What a pointer to T is declared to point to."""
        return f'Pointer<{self.ptype(T[1:])}>' if T[0] == '*' else self.ELEMENT.get(T, T)

    def held(self, l):
        """A word reached by a pointer to words: (the pointer, index, the index's variable part or None, the element)."""
        if l[2][0] != 'at' or l[3] or l[2][1] not in SIZE:
            return None
        a = []
        off = self.terms(l[2][2], a)
        for b in a:
            T = self.points(b)
            z = T and self.wide(T)
            if z:
                x = self.counted([y for y in a if y is not b], z)
                return None if off % z or x is False else (b, off // z, x, T)
        return None

    def counted(self, a, z):
        """The sum of an address's other terms, counted in words of z bytes: None when there are none, False when it is not whole."""
        i = None
        for y in a:
            c, x = self.multiple(y)
            if c <= 0 or c % z:
                return False
            y = conv(x, 'i32') if c == z else arith('*', conv(x, 'i32'), k('i32', c // z))
            i = y if i is None else arith('+', i, y)
        return i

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
        ms = [self.multiple(x)[0] for x in a]
        if ms and min(ms) >= 4 and not (t0 := self.T.size(g[2]) or 1) == min(ms):  # table[i - 1]: counted from before the table
            for d in range(1, 3):
                h = self.names.after(c, d * max(ms))
                z = h and self.T.size(h[2])
                if h and z and (z >= 8 or z == 4 and t0 == 1) and all(m % z == 0 for m in ms) and (any(m % t0 for m in ms) or c - g[0] >= t0):
                    g = h
                    break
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
            i = k('i32', q) if i is None else arith('+', i, k('i32', q)) if q > 0 else arith('-', i, k('i32', -q))
        self.names.used.add(name)
        return g, i, r, rest

    def table_word(self, e, t, c):
        """A word of one of the game's own tables, by its index: GL_INT[i]."""
        r = self.spot(e)
        if not r or r[1] is None or r[2] or r[3] or r[0][2] not in SIZE or SIZE[r[0][2]] != SIZE[t] or c[:1] == '*' or (r[0][2] == 'f32') != (t == 'f32' or c == 'F'):
            return None
        return f'{r[0][1]}[{self.ex(r[1])}]'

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
                    return f"AddressOf({base}, {self.path(p[0])})" + ('' if want == self.actual(t, p[0], p[1]) else f'.as<{self.ptype(want)}>()')
            return (base if i is None or want in (None, t) else f'({base})') + ('' if want in (None, t) else f'.as<{self.ptype(want)}>()')
        if t in SIZE:
            return None
        p = self.inside(t, r, rest, want)
        if not p:
            return None
        return f'AddressOf({base}, {self.path(p[0])})' + ('' if want in (None, self.actual(t, p[0], p[1])) else f'.as<{self.ptype(want)}>()')

    def actual(self, T, p, t):
        """The type a member's address points to, as the member is declared (kinds.py)."""
        if t not in SIZE:
            return t
        c = self.kind(('lv', t, ('at', T, k('u32', 0)), tuple(p)))
        return {'F': 'f32', 'S': {'u32': 'i32', 'u16': 'i16', 'u8': 'i8'}.get(t, t)}.get(c, c or ('float' if t == 'f32' else t))

    def path(self, p):
        return ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in p)[1:]

    def pointer(self, x):
        """Its text."""
        while x[0] == 'cv':
            x = x[2]
        return self.name[x[2]] if x[0] == 'loc' else self.callt(x[2], x[3], x[4]) if x[0] == 'callx' else self.lv(x[2])

    def word(self, l):
        """A member's text where its plain word is wanted."""
        s, c = self.lv(l), self.kind(l)
        if c == 'F':
            return self.bits_of(s)
        if c[:1] == '*':
            return self.dot(s, 'address')
        if c == 'S' and SIZE[l[1]] < 4:
            return f'{CT[l[1]]}({s})'
        return s

    def bits_of(self, s):
        return self.dot(s, 'bits')

    @staticmethod
    def dot(s, member):
        return f'{s[1:]}->{member}' if re.fullmatch(r'\*[\w.]+', s) else f'({s}).{member}' if s[0] == '*' else f'{s}.{member}'

    def cast(self, c, e):
        """An address as a pointer to c."""
        x = e
        while x[0] == 'cv' and SIZE.get(x[2][1], 16) == 4 and SIZE.get(x[1]) == 4:
            x = x[2]
        s = self.ex(x)
        m = re.fullmatch(r'(?:int\()?((?:AddressOf\((?:[^()]|\([^()]*\))*\)|\([^()]*\)|[\w\]\[>.-]+))\.address\)?', s)
        if m and (m[1][0] == '(' or not re.search(r' - |--', m[1])) and s.count('(') == s.count(')'):
            return f'{m[1]}.as<{c}>()'
        if RAW:
            a = []
            off = self.terms(e, a)
            bs = [self.points(x) for x in a if self.points(x)]
            ms = sorted((self.multiple(x)[0] for x in a if not self.points(x)), reverse=True)
            m = None
            for q in (self.T.laid(bs[0]) or ()) if bs else ():
                if q[0] <= off:
                    m = q
            open(RAW, 'a').write(f'RAW {bs[0] if bs else "frame" if any(x[0] == "sp" for x in a) else "?"} {off:#x} {ms} {c} in {m[1:4] if m else None}{"+" + str(off - m[0]) if m else ""} size {self.T.size(bs[0]) if bs else None} | {s}\n')
        return f'Pointer<{c}>({self.ex(e)})'

    # -- names and types
    def shared(self, x):
        """The body with the members of a class the source writes out for itself as those of the record every source has."""
        if type(x) is list:
            return [self.shared(y) for y in x]
        if type(x) is not tuple:
            return x
        x = tuple(self.shared(y) if type(y) in (list, tuple) else y for y in x)
        if len(x) == 4 and x[0] == 'lv' and type(x[2]) is tuple and x[2] and x[2][0] in ('at', 'mb', 'el') and ('decomp::' + x[2][1] in self.T.structs or x[2][1] in self.SAME and x[2][1] in self.T.structs) and x[3 if x[2][0] == 'at' else 2]:
            b, S, y0 = x[2], 'decomp::' + x[2][1] if 'decomp::' + x[2][1] in self.T.structs else self.SAME[x[2][1]], x
            path = x[3] if b[0] == 'at' else b[2] + ((('[', k('i32', 0)),) if b[0] == 'el' else ())
            off, ts, T, dims, n = 0, [], b[1], [], 0
            for p in path:
                if p[0] == '.':
                    m = next((m for m in self.T.laid(T) or () if m[1] == p[1]), None)
                    if not m:
                        return x
                    off, T, dims, n = off + m[0], m[2], list(m[3]), m[4]
                elif not dims:
                    return x
                else:
                    dims.pop(0)
                    st = n
                    for d in dims:
                        st *= d
                    if p[1][0] == 'k':
                        off += st * wrap(p[1][2], 'i32')
                    else:
                        ts.append((st, p[1]))
            t = 'u32' if x[1] == 'f32' else x[1]  # (a float there is a word with a float's kind)
            self.loose = True
            r = t in SIZE and self.descend(S, off, ts, None, t)
            self.loose = False
            x = (x[0], t) + x[2:] if r else x
            if r and b[0] == 'at':
                return ('lv', x[1], ('at', S, b[2]), tuple(r))
            if r and not x[3] and not ts:
                return ('lv', x[1], ('at', S, arith('-', conv(b[3], 'u32'), k('u32', off)) if off else b[3]), tuple(r))
            return (x[0], l1) + x[2:] if (l1 := y0[1]) != x[1] else x
        if len(x) == 3 and x[0] == 'store' and x[1][1] == 'u32' and x[2][1] == 'f32':
            return ('store', x[1], x[2][2] if x[2][0] == 'asf' else ('bits', 'u32', x[2]))
        return x

    def prepare(self, body):
        W = self.W
        body = self.shared(body)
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
        self.types(bases, body)
        self.frame_of(body)
        body = self.settle(body)
        self.defs, bases = {}, {}
        self.each(body, visit, lambda e: walk(e, see))
        self.types(bases, body)
        self.names_of(body)
        return body

    def types(self, bases, body):
        W = self.W
        for w in W.info:
            t = W.vt[w]
            if self.is_float(w):
                self.typ[w] = 'F'
            elif t == 'i32' and w in bases:
                self.typ[w] = '*' + max(bases[w], key=bases[w].get)
            else:
                self.typ[w] = t
        given = set()
        sym = self.sig.get('sym') or ''
        ps = list(pointed(sym))
        if self.sig.get('method'):  # the object: of the class the symbol names
            c = re.match(r'(?:__\w\w\w?(?=__)|\w+?)__(\d+)(\w+)', sym)
            ps = [c and c[2][:int(c[1])]] + ps
        i = f = 0
        self.said = {}  # the parameters' types as the symbol has them
        for n, t in enumerate(self.sig['params']):
            w = None if t == 'f' else W.params.get(('r', 4 + i) if i < 8 else ('sa', i))
            f, i = (f + 1, i) if t == 'f' else (f, i + 1)
            if t == 'f' or n >= len(ps) or not ps[n]:
                continue
            T = self.record(ps[n])
            if T or ps[n] == 'args' or ps[n][-1] == '*':
                self.said[n] = '*' + (T or ('*i32' if ps[n] == 'args' else WORD[ps[n][0]]))
            if w is None or W.vt.get(w) != 'i32':
                continue
            if ps[n] == 'args':  # a script's or an info file's command: where each of its values is
                self.typ[w] = '**i32'
                given.add(w)
                continue
            if T:
                own = T.replace('decomp::', '')  # (the source's own of that name, where it is what the text means)
                self.typ[w] = '*' + (own if own in bases.get(w, ()) and own in self.T.structs else T)
            elif ps[n][-1] == '*' and w not in bases and not self.other(body, w, SIZE[WORD[ps[n][0]]]):
                self.typ[w] = '*' + WORD[ps[n][0]]
                given.add(w)
        for w in W.info:  # what a member points to, where the text only had a part of it in mind
            if W.vt[w] == 'i32' and w in bases and w not in given:
                have = {self.points(e) for e in self.defs.get(w, ())}
                S = have.pop() if len(have) == 1 else None
                if S and S in self.T.structs and self.T.laid(S) and (self.T.size(S) or 0) > (self.T.size(self.typ[w][1:]) or 0):
                    self.typ[w] = '*' + S
        for w in W.info:  # a call's result: what the routine answers
            es = [e for e in self.defs.get(w, ()) if e[0] != 'k' or e[2]]
            have = {self.points(e) if e[0] == 'callx' else None for e in es}
            if W.vt[w] == 'i32' and w not in bases and w not in given and self.typ[w] == 'i32' and len(have) == 1 and None not in have:
                self.typ[w] = '*' + have.pop()
        for w, T in self.objects_held(body, bases).items():
            if W.vt[w] == 'i32' and w not in bases and w not in given and self.typ[w] == 'i32':
                self.typ[w] = '*' + T
        for w, T in self.words(body).items():
            if W.vt[w] == 'i32' and w not in bases and w not in given and self.typ[w] == 'i32':
                self.typ[w] = '*' + T
        for w in W.info:  # a copy: as what it is a copy of
            for e in self.defs.get(w, ()) if self.wide(self.typ[w][1:] or 'q') and self.typ[w][0] == '*' and w not in given else ():
                while e[0] == 'cv':
                    e = e[2]
                t = self.typ.get(e[2], '') if e[0] == 'loc' else ''
                if t[:1] == '*' and t[1:2] != '*' and self.wide(t[1:]) and self.wide(t[1:]) == self.wide(self.typ[w][1:]):
                    self.typ[w] = t

    SAME = {'RS_STACKDATA': 'ScriptStackData', 'CDungeonMap': 'DngMap', 'CUserStatus': 'CDngStatusData'}

    def record(self, c):
        """The struct a class of the game's is written as here, or None."""
        if c[-1] == '*' or c == 'args':
            return None
        S = self.T.structs
        c = self.SAME.get(c, c)
        for T in ('decomp::' + c, c):
            if T in S and self.T.size(T):
                return T
        plain = lambda n: re.sub(r'^C(?=[A-Z])|_', '', n.split('::')[-1]).lower()  # CSHOT_EFFECT, CShotEffect
        if not hasattr(self.T, 'plain'):
            self.T.plain = {plain(T): T for T in sorted(S) if self.T.size(T)}
        return self.T.plain.get(plain(c))

    def objects_held(self, body, bases):
        """The variables that hold an object's address, by where it is from and by whose methods are called with it."""
        got, numbers, _, _ = self.reached(body)
        votes = {}

        def bare(e):
            while e[0] == 'cv' and SIZE.get(e[2][1], 16) == 4 and SIZE.get(e[1]) == 4:
                e = e[2]
            return e

        def vote(w, T, n):
            T = T if T in self.T.structs and n > 1 else self.record(T)
            if T and self.T.size(T) and self.T.laid(T):
                c = votes.setdefault(w, {})
                c[T] = c.get(T, 0) + n

        def passed(target, args, ts):
            s = self.callee(target, ts)[1]
            if not s or s.get('varargs') or s['sym'].startswith('sceVu0'):
                return
            ps = list(pointed(s['sym']))
            if s.get('method'):
                c = re.match(r'(?:__\w\w\w?(?=__)|\w+?)__(\d+)(\w+)', s['sym'])
                ps = [c and c[2][:int(c[1])]] + ps
            for T, x in zip(ps, args):
                x = bare(x)
                if T and T[-1] != '*' and T != 'args' and x[0] == 'loc':
                    vote(x[2], T, 1)

        def look(e):
            if e[0] == 'callx':
                passed(e[2], e[3], e[4])

        def seen(s):
            for e in exprs(s):
                walk(e, look)
            if s[0] == 'call':
                passed(s[1], s[2], tuple_sig(s[3]))
            if s[0] == 'set':
                x = bare(s[2])
                T = self.points(x)
                if T and not self.wide(T):
                    vote(s[1], T, 100)
                elif x[0] in ('+', '-'):
                    a = []
                    off = self.terms(x, a)
                    for b in a:
                        T = self.points(b)
                        z = T and not self.wide(T) and self.T.size(T)
                        if z and off % z == 0 and self.counted([y for y in a if y is not b], z) is not False:
                            vote(s[1], T, 100)  # another of a row of them
                        elif T and not self.wide(T):
                            r = self.inside(T, off, [self.multiple(y) for y in a if y is not b], None)
                            if r and r[1] not in SIZE:
                                vote(s[1], r[1], 100)
        self.each(body, seen, lambda e: walk(e, look))
        out = {}
        for w, c in votes.items():
            if w in numbers or w not in self.W.info:
                continue
            T = max(c, key=lambda T: (c[T] >= 100, self.T.size(T), c[T]))
            n = self.T.size(T)
            if all(not any(x[0] == 'loc' and x[2] == w for x in a) or off < n and t in SIZE for a, off, t, _ in got):
                out[w] = T
        return out

    def reached(self, body):
        """Each word reached by its address: (the address's terms, constant, type, lvalue), and the variables plainly used as numbers."""
        got, numbers, floats, plainly = [], set(), set(), set()

        def bare(e):
            while e[0] == 'cv' and SIZE.get(e[2][1], 16) == 4 and SIZE.get(e[1]) == 4:
                e = e[2]
            return e

        def number(e):
            e = bare(e)
            if e[0] == 'loc':
                numbers.add(e[2])

        def place(l):
            b = l[2]
            for p in (b[2] if b[0] in ('mb', 'el') else ()) + l[3]:
                if p[0] == '[':
                    number(p[1])
                    go(p[1])
            if b[0] == 'at' and b[1] in SIZE and not l[3]:
                a = []
                c = self.terms(b[2], a)
                got.append((a, c, l[1], l))
                for x in a:
                    m = self.multiple(x)
                    if m[0] != 1:
                        number(m[1])
                    if x[0] != 'loc':
                        go(x)
            else:
                e = b[2] if b[0] == 'at' else b[3] if b[0] in ('mb', 'el') else None
                if e is not None:
                    go(e)
                elif b[0] == 'view':
                    for x in b[2]:
                        go(x)

        def go(e):
            op = e[0]
            if op == 'mem':
                place(e[2])
                return
            if op in ('*', '/', '%', '<<', '>>', '&', '|', '^', 'i2f', 'sx', 'zx', '~') or op == 'cmp' and e[2] in ('<', '>', '<=', '>=') and e[4][0] == 'k':
                for x in e[2:]:
                    if type(x) is tuple:
                        number(x)
            if op == 'cmp' and e[4][0] == 'k' and 0 < abs(wrap(e[4][2], 'i32')) < 0x10000:
                number(e[3])
            if op in ('f+', 'f-', 'f*', 'f/', 'fcmp', 'f2i', 'fneg', 'fsqrt'):
                floats.update(id(bare(x)[2]) for x in e[2:] if type(x) is tuple and bare(x)[0] == 'mem')
            if op == 'callx':
                floats.update(id(bare(x)[2]) for t, x in zip(e[4][1], e[3]) if t == 'f' and bare(x)[0] == 'mem')
                go(e[2])
                for x in e[3]:
                    go(x)
                return
            if op == 'loc' or op == 'k':
                return
            subs(e, lambda x: (go(x), x)[1])

        def seen(s):
            if s[0] == 'store':
                place(s[1])
                v = bare(s[2])
                if self.floaty(v) or v[0] == 'k' and s[1][1] == 'u32' and 0x38000000 <= v[2] & 0x7fffffff < 0x49000000 and v[2] & 0x7ff == 0:
                    floats.add(id(s[1]))
                elif v[0] == 'mem':
                    plainly.add(id(v[2]))
                    plainly.add(id(s[1]))
                go(s[2])
                return
            if s[0] == 'set' and bare(s[2])[0] == 'k' and 0 < abs(wrap(bare(s[2])[2], 'i32')) < 0x100000:
                numbers.add(s[1])
            if s[0] == 'set' and self.typ.get(s[1]) == 'F' and bare(s[2])[0] == 'mem':
                floats.add(id(bare(s[2])[2]))
            if s[0] == 'set' and bare(s[2])[0] == 'mem' and self.typ.get(s[1]) != 'F':
                sets.setdefault(s[1], []).append(bare(s[2])[2])
            if s[0] == 'call':
                floats.update(id(bare(x)[2]) for t, x in zip(s[3]['params'], s[2]) if t == 'f' and bare(x)[0] == 'mem')
            for e in exprs(s):
                go(e)
        sets = {}
        self.each(body, seen, go)
        return got, numbers, floats, plainly

    def other(self, body, w, n):
        """Whether a pointer to words of n bytes is used as something else."""
        got, numbers, _, _ = self.reached(body)
        return w in numbers or any(SIZE.get(t, 16) != n and t != 'q' and any(x[0] == 'loc' and x[2] == w for x in a) for a, _, t, _ in got)

    def words(self, body):
        """The variables that only ever hold the address of words of one size: {variable: 'f32', 'i32', 'u16' or '*i32', a pointer's}."""
        got, numbers, floats, plainly = self.reached(body)
        by, bad = {}, set(numbers)

        def owner(a, c, t):
            """The one term that is the object's address."""
            if t not in SIZE or t == 'q' or c >= 0x240000 or any(x[0] in ('sp', 'k') or self.points(x) for x in a):
                return None
            z = SIZE[t]
            ones = [x for x in a if self.multiple(x)[0] == 1]
            if len(ones) != 1 or c % z or any(self.multiple(x)[0] % z for x in a if x is not ones[0]):
                return None
            return ones[0]
        inner = {}
        for a, c, t, l in got:
            for x in a:
                if x[0] == 'loc' and self.typ.get(x[2], '')[:1] != '*' and c % SIZE.get(t, 16):
                    bad.add(x[2])  # (not one of its words)
            x = owner(a, c, t)
            if x is None:
                continue
            if x[0] == 'loc':
                by.setdefault(x[2], []).append((t, l))
            elif x[0] == 'mem':
                inner.setdefault(id(x[2]), []).append((t, l))

        def element(us):
            ts = {SIZE[t] for t, _ in us}
            if len(ts) != 1:
                return None
            f = sum(id(l) in floats or t == 'f32' for t, l in us)
            n = sum(id(l) not in floats and id(l) not in plainly and t != 'f32' for t, l in us)
            t = max((t for t, _ in us), key=[t for t, _ in us].count)
            return t if ts != {4} else 'f32' if f and f >= n else 'i32'
        out = {}
        for w, us in by.items():
            if w in bad or w not in self.W.info:
                continue
            T = element(us)
            deep = [inner[id(l)] for t, l in us if id(l) in inner]
            if T and SIZE[T] == 4 and len(deep) == len(us):
                E = element([u for d in deep for u in d])
                T = '*' + E if E else T
            if T:
                out[w] = T
        return out

    def names_of(self, body):
        W = self.W
        i = f = 0
        self.plist = []
        self.used_as = self.uses(body)
        self.filled = self.written_through(body)
        for n, t in enumerate(self.sig['params']):
            l = ('f', 12 + f) if t == 'f' else ('r', 4 + i) if i < 8 else ('sa', i)
            f, i = (f + 1, i) if t == 'f' else (f, i + 1)
            w = W.params.get(l)
            want = self.pnames[n] if self.pnames and n < len(self.pnames) else None
            if not want:
                want = 'self' if n == 0 and self.sig.get('method') else 'args' if w is not None and self.typ.get(w) == '**i32' else f'a{n}'
            if re.fullmatch(r'a\d+', want) and w is not None and self.purpose(w):
                want = self.purpose(w)
            elif re.fullmatch(r'a\d+', want) and self.typ.get(w, '')[:1] == '*' and not self.wide(self.typ[w][1:]):
                want = re.sub(r'^[CF](?=[A-Z])', '', self.typ[w][1:].split('::')[-1])
                want = want[0].lower() + want[1:]
            elif re.fullmatch(r'a\d+', want) and (self.sig.get('passed') or {}).get(str(n)):
                want = self.sig['passed'][str(n)]
            elif re.fullmatch(r'a\d+', want) and w in self.filled:
                want = 'out'
            if w is None or w not in self.W.info or w not in self.used:
                self.plist.append((('F' if t == 'f' else self.said.get(n, 'i32') if t in 'ip' else 'u64'), None, self.free(want)))
                continue
            if t == 'f':
                self.typ[w] = 'F'
            self.name[w] = self.free(want)
            self.plist.append((self.typ[w], w, self.name[w]))
        self.names_used = set()
        self.hints = {w: {'scriptStackData': 'arg'}.get(h, h) for w in self.order if w not in self.name for h in [self.hint(w)]}
        self.scopes = [set()]
        # the frame's own objects
        self.frame_of(body)
        self.framed = {}
        for o, T in sorted(self.frames.items()):
            n = re.sub(r'^[CF](?=[A-Z])', '', T.split('::')[-1])
            self.framed[o] = (T, self.free(f'framed_{o}'))  # (named in numbered(): no member has this name)
        self.buffers_of(body)
        for o, (T, many) in sorted(self.buffers.items()):
            self.framed[~o] = (self.ELEMENT[T], self.free(f'buffer_{o}'))  # (~: an object with a gap there may have the offset itself)

    def frame_of(self, body):
        """The objects in the frame: by the members reached there, and by what the functions given their address take."""
        at, given = {}, {}

        def frame(l):
            l = (self.rebase(l) if l[2][0] in ('mb', 'el', 'at') else None) or l
            b = l[2]
            if b[0] == 'at' and b[1] not in SIZE and b[1] not in TAIL:
                a = b[2]
                r = self.row(a, b[1])
                if r:
                    c = at.setdefault(r[0], {})
                    c[b[1]] = c.get(b[1], 0) + 1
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

    def row(self, e, T):
        """One of a table of records in the frame: (where the table is, the index), or None."""
        z = self.T.size(T)
        if not z or z < 4 or T in SIZE:
            return None
        a = []
        off = self.terms(e, a)
        sp = [x for x in a if x[0] == 'sp']
        if len(sp) != 1 or len(a) < 2 or off + sp[0][2] < 0:
            return None
        i = self.counted([x for x in a if x is not sp[0]], z)
        return (off + sp[0][2], i) if i not in (None, False) else None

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

    PLAIN = re.compile(r'(?:word|gap|pad|unk|field|short|byte)_?[0-9A-F]*|bits|value|values|a\d+|args|n\d*|f\d*|i\d*|self|raw|data|p|v|address|low|high|vector\d*|words\d*')
    GENERIC = {'fptosi', 'abs', 'GetStackInt', 'GetStackFloat', 'GetStackString', 'GetStackVector', 'rand', 'atoi', 'sqrtf', 'fabsf', 'min', 'max'}
    # what an address is for, by the routine it is handed to
    FILLED = {'sceVu0SubVector': 'delta', 'sceVu0Normalize': 'direction', 'sceVu0OuterProduct': 'normal', 'sceVu0RotMatrix': 'rotated'}

    def uses(self, body):
        """What the variables and the frame's objects are for, by where they go: {variable or offset: {name: weight}}."""
        out = {}

        def bare(e):
            while e[0] in ('cv', 'sx', 'zx') or e[0] == 'callx' and self.callee(e[2], e[4])[0] in ('fptosi',):
                e = e[2] if e[0] != 'callx' else e[3][0]
            return e

        def vote(e, name, n):
            e = bare(e)
            key = e[2] if e[0] == 'loc' else ~e[2] if e[0] == 'sp' else None
            if key is None or not name or self.PLAIN.fullmatch(name):
                return
            c = out.setdefault(key, {})
            c[name] = c.get(name, 0) + n

        def last(l):
            l = self.named(l)
            p = [x[1] for x in l[3] if x[0] == '.'] or [x[1] for x in (l[2][2] if l[2][0] in ('mb', 'el') else ()) if x[0] == '.']
            return re.sub(r'(?<=[a-z])Ptr$', '', p[-1]) if p else None

        def place(l):
            l = self.named(l)
            path = (l[2][2] if l[2][0] in ('mb', 'el') else ()) + l[3]
            for a, b in zip(path, path[1:]):
                if a[0] == '.' and b[0] == '[' and re.search(r'[a-z]{3}s$', a[1]):
                    x = b[1]
                    vote(x, a[1][:-3] + 'y' if a[1].endswith('ies') else a[1][:-1], 1)
            for p in path:
                if p[0] == '[':
                    go(p[1])
            lsubs(l, lambda x: (go(x), x)[1])

        def call(target, args, ts):
            n, s = self.callee(target, ts)
            if not s or s.get('varargs'):
                return
            ps = param_names(s) or s.get('named') or []
            for p, x in zip(ps, args):
                if p and not self.PLAIN.fullmatch(p):
                    vote(x, re.sub(r'(?<=[a-z])\d+$', '', p), 2)
            m = re.search(r'(?:^|_)(?:Get|Set|Calc|Search|Make)([A-Z][A-Za-z]*?)\d*$', n or '')
            if m and len(args) in (1, 2, 3):
                for x in args[1 if s.get('method') else 0:]:
                    if bare(x)[0] == 'sp':
                        vote(x, m[1][0].lower() + m[1][1:], 2)
            if s['sym'] in self.FILLED and args:
                vote(args[0], self.FILLED[s['sym']], 1)

        def go(e):
            if e[0] == 'mem':
                place(e[2])
                return
            if e[0] == 'callx':
                call(e[2], e[3], e[4])
            if e[0] == 'cmp' and bare(e[4])[0] == 'mem' and bare(e[3])[0] == 'loc':
                vote(e[3], last(bare(e[4])[2]), 1)
            if e[0] == 'cmp' and bare(e[3])[0] == 'mem' and bare(e[4])[0] == 'loc':
                vote(e[4], last(bare(e[3])[2]), 1)
            subs(e, lambda x: (go(x), x)[1])

        def seen(s):
            if s[0] == 'store':
                vote(s[2], last(s[1]), 3)
                place(s[1])
                go(s[2])
                return
            if s[0] == 'call':
                call(s[1], s[2], tuple_sig(s[3]))
            for e in exprs(s):
                go(e)
        self.each(body, seen, go)
        return out

    def written_through(self, body):
        """The pointers to words the routine only answers by: stored through, never read through."""
        put, got = set(), set()

        def base(l):
            if l[2][0] == 'at' and not l[3]:
                a = []
                self.terms(l[2][2], a)
                return {x[2] for x in a if x[0] == 'loc' and self.typ[x[2]][:1] == '*'}
            return set()
        look = lambda e: got.update(base(e[2])) if e[0] == 'mem' else None

        def seen(s):
            if s[0] == 'store':
                put.update(base(s[1]))
                walk(s[2], look)
            for e in exprs(s) if s[0] != 'store' else ():
                walk(e, look)
        self.each(body, seen, lambda e: walk(e, look))
        return put - got

    def told(self, x):
        """What a caller calls what it passes: the member it is, or what it is made from; None when it says nothing."""
        while x[0] in ('cv', 'sx', 'zx'):
            x = x[2]
        if x[0] == 'loc':
            n = self.name.get(x[2]) if any(w == x[2] for _, w, _ in self.plist) else self.hints.get(x[2])
        elif x[0] == 'mem':
            p = [y[1] for y in x[2][3] if y[0] == '.'] or [y[1] for y in (x[2][2][2] if x[2][2][0] in ('mb', 'el') else ()) if y[0] == '.']
            n = p[-1] if p else None
        else:
            return None
        n = re.sub(r'(?<=[a-z])(?:Ptr|\d+)$', '', n or '')
        return n if n and not self.PLAIN.fullmatch(n) and n not in self.NOTHING else None

    NOTHING = {'a', 'b', 'e', 'k', 'm', 'o', 'q', 's', 't', 'arg', 'out', 'text', 'bytes', 'flag', 'c', 'quad', 'texture', 'frame', 'vector', 'matrix'}

    def passes(self, body):
        """{callee: {parameter: {name: count}}}: what this routine's calls call their arguments, and what its result is ('=')."""
        out = {}

        def bare(x):
            while x[0] == 'cv' and SIZE.get(x[2][1]) == 4 and SIZE.get(x[1]) == 4:
                x = x[2]
            return x

        def is_a(name, T):
            c = out.setdefault(name, {}).setdefault('=', {})
            c[T] = c.get(T, 0) + 1

        def kept(w, x):
            x = bare(x)
            if x[0] == 'callx' and self.callee(x[2], x[4])[0]:
                t = self.typ.get(w, '')
                is_a(self.callee(x[2], x[4])[0], t if t[:1] == '*' else '-')

        def back(ss):
            for s in ss:
                if s[0] == 'ret' and s[1]:
                    x = bare(s[1])
                    T = self.points(x)
                    g = self.spot(x) if not T and self.names and x[0] in ('k', '+') else None
                    if g and g[2] == 0 and not g[3]:
                        T = g[0][2]
                    if T or x[0] == 'k' and x[2]:
                        for _ in range(3):
                            is_a(self.sig['name'], '*' + T if T else '-')
                elif s[0] != 's':
                    for y in s[1:]:
                        if type(y) is list and y and type(y[0]) is tuple:
                            back(y) if type(y[0][0]) is str else [back(b) for _, b in y]
        back(body)

        def call(target, args, ts):
            n, s = self.callee(target, ts)
            if s and not s.get('varargs') and not s.get('virtual') and n:
                for i, x in enumerate(args):
                    got = self.told(x)
                    if got:
                        c = out.setdefault(n, {}).setdefault(str(i), {})
                        c[got] = c.get(got, 0) + 1

        def look(e):
            if e[0] == 'callx':
                call(e[2], e[3], e[4])

        def seen(s):
            for e in exprs(s):
                walk(e, look)
            if s[0] == 'call':
                call(s[1], s[2], tuple_sig(s[3]))
                if s[4]:
                    kept(s[4], ('callx', 'i32', s[1], s[2], tuple_sig(s[3])))
            if s[0] == 'set':
                kept(s[1], s[2])
        self.each(body, seen, lambda e: walk(e, look))
        return out

    def purpose(self, key):
        c = self.used_as.get(key)
        return max(sorted(c), key=c.get) if c else None

    def hint(self, w):
        es = self.defs.get(w, [])
        t = self.typ[w]
        for e in es:  # made from a member, a call's result, or for one
            while e[0] in ('cv', 'sx', 'zx'):
                e = e[2]
            while e[0] in ('f*', 'f+', 'f-', 'f/', 'i2f', 'f2i', '+', '-', '*') or e[0] == 'callx' and self.callee(e[2], e[4])[0] in self.GENERIC:
                got = self.purpose(w)
                if got:
                    return got
                x = e[3][0] if e[0] == 'callx' and e[3] else e[2] if e[0] != 'callx' else None
                y = e[3] if e[0] in ('+', '-', '*', 'f+', 'f-', 'f*', 'f/') else ('k',)
                if x is None or y[0] != 'k':
                    break
                e = x
                while e[0] in ('cv', 'sx', 'zx'):
                    e = e[2]
                if e[0] == 'mem' and len(es) == 1 and [x for x in e[2][3] if x[0] == '.']:
                    n = [x[1] for x in e[2][3] if x[0] == '.'][-1]
                    if not self.PLAIN.fullmatch(n):
                        return n
        for e in es:
            while e[0] in ('cv', 'sx', 'zx'):
                e = e[2]
            if len(es) > 1 and any(('loc' == x[0] and x[2] == w) for x in (e[2:4] if e[0] in '+-' else ())) and t == 'i32':
                return 'i'
            if e[0] == 'mem':
                p = [x[1] for x in e[2][3] if x[0] == '.'] or [x[1] for x in (e[2][2][2] if e[2][2][0] in ('mb', 'el') else ()) if x[0] == '.']
                if p:
                    n = p[-1]
                    if e[2][3] and e[2][3][-1][0] == '[' and re.search(r'[a-z]{2}[a-rt-z]s$', n):
                        n = n[:-3] + 'y' if n.endswith('ies') else n[:-1]
                    return n[:-3] if n.endswith('Ptr') and len(n) > 4 else n
            if e[0] == 'callx' and self.callee(e[2], e[4])[0] in self.GENERIC:
                continue
            if e[0] == 'callx':
                n = self.callee(e[2], e[4])[0] or ''
                n = re.sub(r'(?<=[a-z])\d+$', '', re.sub(r'^(?:\w+::)?(?:[A-Z]\w*?_)?(?:Get|get|Search|Check)?', '', n))
                n = {'rand': 'random'}.get(n, n)
                if n:
                    return n[0].lower() + n[1:]
        if self.purpose(w):
            return self.purpose(w)
        if t[0] == '*' and self.wide(t[1:]):
            return self.HINT.get(t[1:], 'words')
        if t[0] == '*':
            n = re.sub(r'^[CF](?=[A-Z])', '', t[1:].split('::')[-1])
            return 'arg' if n == 'ScriptStackData' else n[0].lower() + n[1:]
        if t == 'i32' and len(es) > 1 and all(e[0] == 'k' and e[2] in (0, 1) for e in es):
            return 'flag'
        if t in ('i32', 'u32', 'F', 'b') or t in SIZE:  # worked out from one thing: by its name
            of = set()

            def look(e):
                if e[0] == 'mem':
                    of.add(self.told(e))
                elif e[0] == 'callx' and self.callee(e[2], e[4])[0] not in self.GENERIC:
                    n = re.sub(r'(?<=[a-z])\d+$', '', re.sub(r'^(?:\w+::)?(?:[A-Z]\w*?_)?(?:Get|get|Search|Check)?', '', self.callee(e[2], e[4])[0] or ''))
                    n = {'rand': 'random'}.get(n, n)
                    of.add(n[0].lower() + n[1:] if n else None)
            for e in es:
                walk(e, look)
            of.discard(None)
            if len(of) == 1:
                return of.pop()
        return {'F': 'f', 'b': 'c', 'q': 'quad'}.get(t, 'n')

    HINT = {'f32': 'values', 'i8': 'text', 'u8': 'bytes'}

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
        if e[0] == '*' and e[2][0] == 'k':
            m = self.multiple(e[3])
            return (m[0] * e[2][2], m[1]) if m else None
        if e[0] in ('+', '-'):
            a, b = self.multiple(e[2]), self.multiple(e[3])
            if a and b and a[1] == b[1]:
                return (a[0] + b[0] if e[0] == '+' else a[0] - b[0], a[1])
        return (1, e)

    def sum_of(self, e, out, c=1):
        """An address as a sum: out[term] = its factor, the constant under None."""
        while e[0] == 'cv' and SIZE.get(e[2][1], 16) == 4 and SIZE.get(e[1]) == 4:
            e = e[2]
        if e[0] in ('+', '-'):
            self.sum_of(e[2], out, c)
            self.sum_of(e[3], out, c if e[0] == '+' else -c)
        elif e[0] == 'k':
            out[None] = out.get(None, 0) + c * e[2]
        elif e[0] == 'sp':
            out['sp'] = out.get('sp', 0) + c
            out[None] = out.get(None, 0) + c * e[2]
        elif e[0] == '*' and e[3][0] == 'k':
            self.sum_of(e[2], out, c * e[3][2])
        elif e[0] == '*' and e[2][0] == 'k':
            self.sum_of(e[3], out, c * e[2][2])
        elif e[0] == '<<' and e[3][0] == 'k':
            self.sum_of(e[2], out, c << (e[3][2] & 31))
        else:
            out[repr(e)] = out.get(repr(e), 0) + c

    def place_of(self, l):
        """Where an lvalue is, as sum_of() says it; None when its records are not laid out."""
        b, out = l[2], {}
        self.sum_of(b[2] if b[0] == 'at' else b[3], out)
        T, dims, n, own = b[1], [], self.T.size(b[1]) or 0, True
        path = [(p, True) for p in l[3]] if b[0] == 'at' else [(p, False) for p in b[2]] + [(('[', k('i32', 0)), False)] * (b[0] == 'el') + [(p, True) for p in l[3]]
        for p, counts in path:
            if p[0] == '.':
                m = next((x for x in self.T.laid(T) or () if x[1] == p[1]), None)
                if m is None:
                    return None
                if counts:
                    out[None] = out.get(None, 0) + m[0]
                T, dims, n = m[2], list(m[3]), m[4]
            else:
                if not dims:
                    return None
                dims.pop(0)
                st = n
                for d in dims:
                    st *= d
                if counts:
                    self.sum_of(p[1], out, st)
        out[None] = out.get(None, 0)
        return {x: c & 0xffffffff for x, c in out.items() if x is None or c & 0xffffffff}

    def same_place(self, l, r, by):
        """No way of naming a word may move it."""
        if r:
            a, b = self.place_of(l), self.place_of(r)
            if a is not None and b is not None and a != b:
                raise AssertionError(f'{by}: {l} is not {r}: {a} {b}')
        return r

    def rebase(self, l):
        return self.same_place(l, self.rebased(l), 'rebase')

    def rebased(self, l):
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
            if type(l) is tuple and len(l) == 4 and l[0] == 'lv' and l[2][0] in ('mb', 'el') and not l[3] and l[1] in SIZE:
                a = []
                self.terms(l[2][3], a)
                if any(y[0] == 'loc' and self.typ[y[2]][:1] == '*' and self.wide(self.typ[y[2]][1:]) for y in a):
                    return (x[0], x[1], ('lv', l[1], ('at', l[1], l[2][3]), ())) if x[0] == 'mem' else (x[0], ('lv', l[1], ('at', l[1], l[2][3]), ()), x[2])
            if type(l) is tuple and len(l) == 4 and l[0] == 'lv' and l[2][0] == 'at' and l[2][1] not in SIZE and l[3] and l[1] in SIZE:
                r = self.same_place(l, self.flat(l), 'flat')  # (a record made up for what is a row of words)
                if r:
                    return x[:1] + (x[1], r) if x[0] == 'mem' else (x[0], r, x[2])
            if type(l) is tuple and len(l) == 4 and l[0] == 'lv' and l[2][0] == 'at' and l[2][1] in SIZE and not l[3] and l[1] == l[2][1] and l[1] != 'q':
                self.loose = True
                r = self.same_place(l, self.whole(l) or self.in_frame(l), 'settle')
                self.loose = False
                t = r and self.kind_of(r)
                if t and x[0] == 'mem':
                    m = ('mem', t, ('lv', t) + r[2:])
                    return m if t == x[1] else ('cv', x[1], m)
                if t:
                    return ('store', ('lv', t) + r[2:], x[2] if t == l[1] else conv(x[2], t))
        return x

    def flat(self, l):
        """A member of what a pointer to pointers reaches, by its address."""
        x = l[2][2]
        while x[0] == 'cv':
            x = x[2]
        if x[0] != 'loc' or self.typ[x[2]][:2] != '**':
            return None
        T, off, dims, n = l[2][1], 0, [], 0
        a = conv(x, 'u32')
        for p in l[3]:
            if p[0] == '.':
                m = next((y for y in self.T.laid(T) or () if y[1] == p[1]), None)
                if m is None and list(self.T.structs[T]) == [p[1]]:  # (a row with no end)
                    m = (0, p[1], *self.T.structs[T][p[1]], self.T.size(self.T.structs[T][p[1]][0]))
                if m is None:
                    return None
                off += m[0]
                T, dims, n = m[2], list(m[3]), m[4]
            else:
                if len(dims) != 1:
                    return None
                dims = []
                if p[1][0] == 'k':
                    off += n * p[1][2]
                else:
                    a = arith('+', a, conv(arith('*', conv(p[1], 'i32'), k('i32', n)), 'u32'))
        return ('lv', l[1], ('at', l[1], arith('+', a, k('u32', off)) if off else a), ())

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
            if b[0] == 'at' or l[3]:  # (the path's own offset counts too)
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
            rest = list(ts)
            for y in a:
                if y is not x:
                    m = self.multiple(y)
                    rest.append((m[0], m[1]))
            m = next((m for m in self.T.laid(T0) or () if b[0] == 'el' and leaf == (T0, m[1]) and len(m[3]) == 1 and m[2] in SIZE and m[4] == SIZE[t]), None)
            if m and rest and all(c > 0 and c % m[4] == 0 and (c > 1 or m[4] == 1) for c, _ in rest) and (off - m[0]) % m[4] == 0 and not any(self.points(y) for _, y in rest):
                i, q = None, (off - m[0]) // m[4]  # an index counted from before the array: slotCounts[slot - 1]
                if -8 <= q < m[3][0]:
                    for c, y in rest:
                        y = conv(y, 'i32') if c == m[4] else arith('*', conv(y, 'i32'), k('i32', c // m[4]))
                        i = y if i is None else arith('+', i, y)
                    i = arith('+', i, k('i32', q)) if q > 0 else arith('-', i, k('i32', -q)) if q else i
                    return ('lv', l[1], ('at', T0, x), (('.', m[1]), ('[', i)))
            if T0 == T and b[0] != 'at' and off < (self.T.size(T) or 0):
                continue
            r = self.descend(T0, off, rest, leaf, t)
            if r:
                return ('lv', l[1], ('at', T0, x), tuple(r))
            n = self.T.size(T0) or 0
            row = [m for m in rest if m[0] > 0 and n and m[0] % n == 0]
            if row and T0 not in SIZE and not self.wide(T0):  # shopList + i * 252 + 4 -> shopList[i].count
                q, r0 = divmod(off, n)
                r = self.descend(T0, r0, [m for m in rest if m not in row], leaf, t)
                if r:
                    i = None
                    for c, y in row:
                        y = conv(y, 'i32') if c == n else arith('*', conv(y, 'i32'), k('i32', c // n))
                        i = y if i is None else arith('+', i, y)
                    if q:
                        i = arith('+', i, k('i32', q)) if q > 0 else arith('-', i, k('i32', -q))
                    e = conv(x, 'u32')
                    return ('lv', l[1], ('at', T0, ('+', 'u32', e, conv(('*', 'i32', i, k('i32', n)), 'u32'))), tuple(r))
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
            r = self.row(e, want or next((self.framed[y][0] for y in [off + sp[0][2]] if y in self.framed), 'u8'))
            if r and self.framed.get(r[0], ('',))[0] not in ('', *SIZE) and want in (None, self.framed[r[0]][0]):
                return f'({self.framed[r[0]][1]} + {self.ex(r[1], 13)})'
            off += sp[0][2]
            o = max((x for x in self.frames if x <= off and self.covers(x, off)), default=None)
            r = o is not None and o in self.framed and self.inside(self.frames[o], off - o, [self.multiple(y) for y in a if y is not sp[0]], want)
            if r and not any(p[0] == '.' and p[1].startswith('gap') for p in r[0]):
                s = f'AddressOf({self.framed[o][1]}, {self.path(r[0])})'
                return s if want is None or self.actual(self.frames[o], *r) == want else f'{s}.as<{self.ptype(want)}>()'
            return None
        for x in a:
            T = self.points(x)
            if not T:
                continue
            z = self.wide(T)
            if z:
                i = self.counted([y for y in a if y is not x], z)
                if off % z or i is False or i is None and not off:
                    return None
                q = off // z
                s = f'({self.pointer(x)}{f" + {self.ex(i, 13)}" if i else ""}{f" + {q}" if q > 0 else f" - {-q}" if q else ""})'
                return s if want in (None, T) else f'{s}.as<{self.ptype(want)}>()'
            z = self.T.size(T)
            if z and z >= 4 and off % z == 0 and want in (T, None):  # another of a row of them
                i = self.counted([y for y in a if y is not x], z)
                q = off // z
                if i is not False and (i is not None or q):
                    return f'({self.pointer(x)}{f" + {self.ex(i, 13)}" if i else ""}{f" + {q}" if q > 0 else f" - {-q}" if q else ""})'
            ts = [self.multiple(y) for y in a if y is not x]
            if any(m[0] == 1 for m in ts):
                continue
            r = self.inside(T, off, ts, want)
            row = [y for y in a if y is not x and z and z >= 4 and self.multiple(y)[0] > 0 and self.multiple(y)[0] % z == 0]
            if not r and row and T not in SIZE:
                i, q = self.counted(row, z), off // z
                r = self.inside(T, off % z, [self.multiple(y) for y in a if y is not x and not any(y is v for v in row)], want)
                if r and i not in (None, False) and not any(p[0] == '.' and p[1].startswith('gap') for p in r[0]):
                    s = f'AddressOf({self.pointer(x)} + {self.ex(i, 13)}{f" + {q}" if q > 0 else f" - {-q}" if q else ""}, {self.path(r[0])})'
                    return s if want is None or self.actual(T, *r) == want else f'{s}.as<{self.ptype(want)}>()'
                r = None
            if r:
                path, kind = r
                last = [d for p, d in zip(path, path[1:]) if d[0] == '[' and p[0] == '.']
                if kind in SIZE and last and path[-1][1][0] != 'k' and path[-1][1][0] == '*' and want is None:
                    return None
                f = ''.join('.' + p[1] if p[0] == '.' else f'[{self.ex(p[1])}]' for p in path)[1:]
                s = f'AddressOf({self.pointer(x)}, {f})'
                return s if want is None or self.actual(T, path, kind) == want else f'{s}.as<{self.ptype(want)}>()'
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
            return self.callt(e[2], e[3], e[4], t) + ('.address' if self.answers(e[2], e[4]) else ''), 20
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
        if op == 'k' and self.known(e) or op == 'callx' and self.answers(e[2], e[4]):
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
        elif op in ('f+', 'f-') and all(x[0] == 'k' for x in e[2:4]) and not e[2][2] & 0x7fffffff and 0 < e[3][2] >> 23 & 255 < 255:
            return self.fl(('k', 'u32', e[3][2] & 0xffffffff ^ (0x80000000 if op == 'f-' else 0)), p)  # 0 + x, 0 - x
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
        elif b[0] in ('mb', 'el') and not path and self.table_word(b[3], t, self.kind(l)):
            return self.table_word(b[3], t, self.kind(l))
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
            w = None if path else self.held(l)
            if w and self.wide(w[3]) == SIZE[t] and (t != 'f32' or w[3] == 'f32'):
                b, i, x, _ = w
                n = self.pointer(b)
                if x is None:
                    return f'{n}[{i}]' if i else f'*{n}'
                return f'{n}[{self.ex(x)}{f" + {i}" if i > 0 else f" - {-i}" if i else ""}]'
            c = CT.get(T, T) if T != 'f32' else 'float'
            c = {'i32': 'int', 'u32': 'uint32_t'}.get(T, c)
            idx = None
            base = a
            r = self.row(a, T)
            if r and self.framed.get(r[0], ('',))[0] == T:
                return f'{self.framed[r[0]][1]}[{self.ex(r[1])}]' + ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in path)
            g = self.spot(a) if self.names else None
            if g and g[2] == 0 and not g[3] and g[0][2] == T:
                name, i = g[0][1], g[1]
                rest = ''.join('.' + x[1] if x[0] == '.' else f'[{self.ex(x[1])}]' for x in path)
                if i is not None:
                    return f'{name}[{self.ex(i)}]{rest}'
                return f'{name}->{rest[1:]}' if rest[:1] == '.' else f'(*{name}){rest}' if rest else f'*{name}'
            if T not in SIZE and a[0] == '+':
                for x, i in ((a[2], a[3]), (a[3], a[2])):
                    while x[0] == 'cv' and SIZE.get(x[2][1], 16) == 4 and SIZE.get(x[1]) == 4:
                        x = x[2]
                    s2 = self.scaled(i, T)
                    if s2 and (x[0] == 'loc' or x[0] == 'mem'):
                        base, idx = x, s2
                        break
            if base[0] == 'loc' and self.typ[base[2]] == '*' + T:
                n = self.name[base[2]]
            elif base[0] in ('mem', 'callx') and self.points(base) == T:
                n = self.pointer(base)
            elif base[0] == 'loc' and idx is None and self.wide(self.typ[base[2]][1:] or 'q') and self.typ[base[2]][0] == '*':
                n = f'{self.name[base[2]]}.as<{c}>()'
            elif base[0] in ('mem', 'callx') and self.points(base) and idx is None:
                n = self.dot(self.pointer(base), f'as<{c}>()')
            elif base[0] == 'sp' and self.framed.get(base[2], ('',))[0] == T:
                n = self.framed[base[2]][1]
            elif base[0] == 'sp' and base[2] in self.framed and idx is None:
                n = f'{self.framed[base[2]][1]}.as<{c}>()'
            elif g and g[2] == 0 and not g[3]:
                n, idx = (g[0][1] if g[1] is None else f'({g[0][1]} + {self.ex(g[1], 13)})') + f'.as<{c}>()', None
            else:
                n, idx = self.cast(c, a), None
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
        if ts and len(ts) > 4:
            return re.sub('Ptr$|Xyz$|Vec$', '', ts[4].split('.')[1]), Webs.sigs[ts]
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
        if sig.get('virtual'):
            x = target
            while x[0] == 'cv':
                x = x[2]
            return f'{self.lv(x[2])}({", ".join(a)})'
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
        return x[0] == 'loc' and self.typ[x[2]][0] == '*' or x[0] == 'sp' and bool(self.named_at(x[2])) or x[0] in ('mem', 'callx') and self.points(x) or \
            x[0] in ('k', '+', '-') and bool(self.names and (x[0] != 'k' or x[2] >= 0x240000) and self.data(x) or self.address_of(x))

    def arg(self, x):
        while x[0] == 'cv' and SIZE.get(x[2][1], 16) in (4, 1, 2) and SIZE[x[1]] == 4 and not (x[2][1] == 'b'):
            x = x[2]
        if x[0] == 'loc' and self.typ[x[2]][0] == '*':
            return self.name[x[2]]
        if x[0] == 'sp' and (~x[2] in self.framed or x[2] in self.framed and not self.frames[x[2]].endswith('Frame')):
            return self.named_at(x[2])
        if x[0] in ('mem', 'callx') and self.points(x):
            return self.pointer(x)
        if x[0] in ('k', '+', '-') and self.names and (x[0] != 'k' or x[2] >= 0x240000):
            s = self.data(x)
            if s:
                return s
        return self.open(self.address_of(x)) or self.ex(x)

    @staticmethod
    def open(s):
        """(a + 1) -> a + 1"""
        if not s or s[0] != '(' or s[-1] != ')':
            return s
        d = 0
        for i, ch in enumerate(s):
            d += {'(': 1, ')': -1}.get(ch, 0)
            if d == 0:
                return s[1:-1] if i + 1 == len(s) else s
        return s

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
            elif x[0] in ('mem', 'callx') and self.points(x):
                v = self.pointer(x) if self.points(x) == t[1:] else self.dot(self.pointer(x), f'as<{self.ptype(t[1:])}>()')
            elif x[0] == 'loc' and self.points(x):
                v = f'{self.name[x[2]]}.as<{self.ptype(t[1:])}>()'
            elif not decl and x[0] in ('+', '-') and x[2] == ('loc', x[1], w) and x[3][0] == 'k' and (self.wide(t[1:]) or self.T.size(t[1:])) and \
                    wrap(x[3][2], 'i32') % (self.wide(t[1:]) or self.T.size(t[1:])) == 0:
                q = wrap(x[3][2], 'i32') // (self.wide(t[1:]) or self.T.size(t[1:])) * (1 if x[0] == '+' else -1)
                return f'{n}{"++" if q > 0 else "--"};' if abs(q) == 1 else f'{n} {"+-"[q < 0]}= {abs(q)};'
            elif self.names and (x[0] != 'k' or x[2] >= 0x240000) and self.data(x, t[1:]):
                v = self.data(x, t[1:])
            elif self.address_of(x, t[1:]):
                v = self.open(self.address_of(x, t[1:]))
            else:
                v = self.cast(self.ptype(t[1:]), x)
                if decl and v[:8] == 'Pointer<':
                    return f'Pointer<{self.ptype(t[1:])}> {n}({"nullptr" if x[0] == "k" and x[2] == 0 else self.ex(x)});'
                if x[0] == 'k' and x[2] == 0:
                    v = 'nullptr'
        else:
            v = self.ex(self.unsigned_too(self.strip(e, t)) if t in ('i32', 'u32') else self.strip(e, t))
        if decl:
            c = f'Pointer<{self.ptype(t[1:])}>' if t[0] == '*' else CT.get(t, t)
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
                return f'{x} = {self.pointer(y) if self.points(y) == c[1:] else self.dot(self.pointer(y), f"as<{self.ptype(c[1:])}>()")};'
            a = (self.data(y, c[1:]) if self.names else None) or self.open(self.address_of(y, c[1:]))
            if a:
                return f'{x} = {a};'
            return f'{x} = Pointer<{self.ptype(c[1:])}>({self.ex(self.unsigned_too(e))});'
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
                c = f'Pointer<{self.ptype(t[1:])}>' if t[0] == '*' else CT[t]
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
            if o < 0 or T in ('FVector', 'IntRect', 'FMatrix', 'IntPoint', 'FVector3', 'FVector4', 'IntVector', 'IntVector4'):
                b = self.purpose(o if o < 0 else ~o) or b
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

    def stepped(self, ss, i):
        """t = p; p = t + 1; f(t);  ->  f(p++);"""
        a, b, c = ss[i:i + 3]
        if a[0] != 's' or b[0] != 's' or a[1][0] != 'set' or b[1][0] != 'set' or c[0] not in ('s', 'if', 'ret'):
            return None
        t, x = a[1][1:3]
        while x[0] == 'cv' and SIZE.get(x[1]) == 4 and SIZE.get(x[2][1]) == 4:
            x = x[2]
        T = self.typ.get(t, '')
        if x[0] != 'loc' or b[1][1] != x[2] or T[:1] != '*' or self.typ[x[2]] != T:
            return None
        w, q = x[2], []
        off = self.terms(b[1][2], q)
        z = self.wide(T[1:]) or self.T.size(T[1:])
        if not z or off != z or len(q) != 1 or q[0][0] != 'loc' or q[0][2] != t:
            return None
        if not hasattr(self, 'counts') or self.counts[0] is not self.body:
            from copies import count
            self.counts = (self.body, count(self.body, {}))
        e = [c[1]] if c[0] == 'if' or c[0] == 'ret' and c[1] else exprs(c[1]) if c[0] == 's' else []
        ls = [l for y in e for l in locs(y)]
        if self.counts[1].get(t) != 3 or ls.count(t) != 1 or w in ls or c[0] == 's' and c[1][0] in ('set', 'call') and w in (c[1][1], c[1][4] if c[1][0] == 'call' else None) \
                or c[0] in ('if', 'ret') and re.search(r"'(?:&&|\|\||\?|and|or|sel|cond)'", str(c[1])):
            return None
        return t, w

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
        gone = {}
        for i, s in enumerate(ss):
            if i in gone:
                if gone[i]:
                    self.name[gone[i][0]] = self.name[gone[i][1]] + '++'
                continue
            r = self.stepped(ss, i) if i + 2 < len(ss) else None
            if r and r[1] in self.declared:
                self.name[r[0]] = self.name[r[1]] + '++'
                self.declared.add(r[0])
                gone[i + 1] = None
                continue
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
                out.append(pad + (f'Pointer<{self.ptype(t[1:])}>' if t[0] == '*' else CT[t]) + f' {self.name[w]}' + (' = 0' if w in self.W.maybe and t[0] != '*' and t != 'q' else '') + ';')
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
            elif s[0] == 'fall':
                out.append(pad + '[[fallthrough]];')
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
        T = self.sig.get('answers')
        if T:
            while x[0] == 'cv' and SIZE.get(x[2][1]) == 4:
                x = x[2]
            if x[0] == 'k' and x[2] == 0:
                return 'nullptr'
            if self.points(x):
                return self.pointer(x) if self.points(x) == T else self.dot(self.pointer(x), f'as<{self.ptype(T)}>()')
            s = (self.data(x, T) if self.names else None) or self.open(self.address_of(x, T))
            return s if s else self.cast(self.ptype(T), x)
        if x[0] == 'loc' and self.typ[x[2]][0] == '*':
            return self.name[x[2]] + '.address'
        return self.ex(x)

    def lab(self, n):
        return self.labels.setdefault(n, f'L{len(self.labels) + 1}')


def has_mem_index(l):
    r = []
    lsubs(l, lambda x: (r.append(1) if 'callx' in str(x) else None, x)[1])
    return bool(r)
