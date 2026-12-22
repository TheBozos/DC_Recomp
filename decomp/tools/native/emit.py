"""The converted routine as C++ text (game.h's forms)."""
import re
import struct

from cparse import Unsupported
from flow import Webs, exprs, has_mem, locs, lsubs, lwalk, subs, texprs, tuple_sig, walk
from layout import SIZE
from lower import SIGNED, arith, conv, k, wrap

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


class Emit:
    def __init__(self, W, sig, names, callees, text_names, strings, floats):
        self.strings, self.floats = strings, floats
        self.W, self.T, self.sig, self.callees = W, W.L.T, sig, callees
        self.taken = set(KEYWORDS) | text_names
        self.name, self.typ = {}, {}
        self.pnames = names
        self.used_world = 0

    def is_float(self, w):
        l = self.W.info[w]
        return l[0] in ('f', 'acc')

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
        for w in W.info:
            t = W.vt[w]
            if self.is_float(w):
                self.typ[w] = 'F'
            elif t == 'i32' and w in bases:
                self.typ[w] = '*' + max(bases[w], key=bases[w].get)
            else:
                self.typ[w] = t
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
        for w in self.order:
            if w not in self.name:
                self.name[w] = self.free(self.hint(w))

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
            if c and c % n == 0 and abs(c) < n * 4096:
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
            return f'frame + {e[2]:#x}' if e[2] else 'frame + 0', 12
        if op == 'cv':
            i = e[2]
            if i[1] == 'b' and t != 'q':
                x, q = self.number(i)
                return (x, q) if t in ('i32', 'u32') else (f'{CT[t]}({x})', 20)
            if t in ('i32', 'u32') and SIZE.get(i[1], 16) < 4 and (t == 'i32' or i[0] != 'k'):
                if t == 'i32' or i[1] not in SIGNED:
                    return (self.e(i) if t == 'i32' else (f'uint32_t({self.ex(i)})', 20))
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
            return self.lv(e[2]), 20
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
        if x[0] == 'k':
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
            s = f'Float({self.lv(e[2])})' if e[2][1] == 'f32' else f'asFloat({self.lv(e[2])})'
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
        if l[2][0] in ('mb', 'el'):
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
            c = CT.get(T, T) if T != 'f32' else 'float'
            c = {'i32': 'int', 'u32': 'uint32_t'}.get(T, c)
            idx = None
            base = a
            if T not in SIZE and a[0] == '+':
                for x, i in ((a[2], a[3]), (a[3], a[2])):
                    s2 = self.scaled(i, T)
                    if s2 and (x[0] == 'loc' or x[0] == 'mem'):
                        base, idx = x, s2
                        break
            if base[0] == 'loc' and self.typ[base[2]] == '*' + T:
                n = self.name[base[2]]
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
        a = []
        for t, x in zip(sig['params'], args):
            if t == 'f':
                a.append(self.fl(x))
            elif t == 'p':
                a.append(self.arg(x))
            else:
                a.append(self.ex(self.unsigned_too(self.strip(x, 'i32')) if t == 'i' else x))
        if 'port' in sig:
            taken = ', '.join(f'{{{x if type(x) is int else x[1]}, {self.unsign(y)}}}' for x, y in zip(sig['regs'], a))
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
        return f'Float({text})' if t == 'f' else f'int64_t({text})' if t == 'l' else f'Address({text})' if t == 'p' else f'int({text})' if not re.match(r'\w+$', text) or text[0].isdigit() and text.startswith('0x') else text

    def arg(self, x):
        while x[0] == 'cv' and SIZE.get(x[2][1], 16) in (4, 1, 2) and SIZE[x[1]] == 4 and not (x[2][1] == 'b'):
            x = x[2]
        if x[0] == 'loc' and self.typ[x[2]][0] == '*':
            return self.name[x[2]]
        return self.ex(x)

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
        x = self.lv(l)
        if t == 'f32':
            return f'{x} = float({self.fl(e)});'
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
        self.prepare(body)
        from shape import gotos
        jumps = bool(gotos(body, {}))
        self.labels = {}
        self.declared = {w for _, w, _ in self.plist if w}
        lines = []
        if jumps:
            by = {}
            for w in self.order:
                if w not in self.declared:
                    by.setdefault(self.typ[w], []).append(self.name[w] + (' = 0' if w in self.W.maybe and self.typ[w][0] != '*' and self.typ[w] != 'q' else ''))
                    self.declared.add(w)
            for t, ns in by.items():
                c = f'Pointer<{t[1:]}>' if t[0] == '*' else CT[t]
                for i in range(0, len(ns), 10):
                    lines.append(f'{c} {", ".join(ns[i:i + 10])};')
            lines = ['    ' * indent + x for x in lines]
        self.tables, self.vu = {}, set()
        lines += self.block(body, indent)
        import textwrap
        heads = []
        if self.vu:  # (the vector unit's registers are the machine's still)
            heads.append(' ' * 4 * indent + 'R5900Context *ctx = g_machine.ctx;')
            heads += [' ' * 4 * indent + f'auto &{n} = ctx->vu0_{n};' for n in ('vf', 'acc') if n in self.vu]
        for n, (t, vs) in sorted(self.tables.items()):
            heads += [' ' * 4 * indent + x if not i else ' ' * 4 * (indent + 1) + x for i, x in
                      enumerate(textwrap.wrap(f'static constexpr {CT[t]} {n}[] = {{{vs}}};', 116 - 4 * indent))]
        return heads + lines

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
            for w in new:
                # declared inside the statement when nothing after it here uses it
                if w == here or w == loopvar:
                    self.declared.add(w)
                    continue
                if last[w] == [i] and s[0] in ('if', 'switch', 'do', 'while', 'for') and not self.at_top(s, w):
                    continue
                t = self.typ[w]
                out.append(pad + (f'Pointer<{t[1:]}>' if t[0] == '*' else CT[t]) + f' {self.name[w]}' + (' = 0' if w in self.W.maybe and t[0] != '*' and t != 'q' else '') + ';')
                self.declared.add(w)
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
