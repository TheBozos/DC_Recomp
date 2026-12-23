"""The flow graph's registers made variables: webs of definitions and uses, their types, values folded where they go."""
from cparse import Unsupported
from layout import SIZE
from lower import SIGNED, arith, compare, conv, k, negate, wrap

CLOBBER = [('r', n) for n in list(range(1, 16)) + [24, 25]] + [('f', n) for n in range(20)] + [('hi',), ('lo',), ('hi1',), ('lo1',), ('acc',)]
INT_ARGS = [('r', n) for n in range(4, 12)]
FLT_ARGS = [('f', n) for n in range(12, 20)]
PURE = 0


def subs(e, f):
    """e with f applied to its direct subexpressions."""
    op = e[0]
    if op in ('k', 'loc', 'sp', 'str'):
        return e
    if op == 'mem':
        return ('mem', e[1], lsubs(e[2], f))
    if op in ('cmp', 'fcmp'):
        return (op, 'b', e[2], f(e[3]), f(e[4]))
    if op == 'callx':
        return ('callx', e[1], f(e[2]), tuple(f(x) for x in e[3]), e[4])
    return e[:2] + tuple(f(x) if isinstance(x, tuple) else x for x in e[2:])


def lsubs(l, f):
    _, t, b, p = l
    if b[0] == 'view':
        b = ('view', b[1], tuple(f(x) for x in b[2]))
    elif b[0] == 'at':
        b = ('at', b[1], f(b[2]))
    elif b[0] in ('mb', 'el'):
        b = (b[0], b[1], tuple(x if x[0] == '.' else ('[', f(x[1])) for x in b[2]), f(b[3]))
    return ('lv', t, b, tuple(x if x[0] == '.' else ('[', f(x[1])) for x in p))


def walk(e, f):
    f(e)
    subs(e, lambda x: (walk(x, f), x)[1])


def lwalk(l, f):
    lsubs(l, lambda x: (walk(x, f), x)[1])


def exprs(s):
    """The expressions a statement reads (a store's lvalue by its parts)."""
    if s[0] == 'set':
        return [s[2]]
    if s[0] == 'store':
        out = [s[2]]
        lsubs(s[1], lambda x: (out.append(x), x)[1])
        return out
    if s[0] == 'call':
        return [s[1]] + list(s[2])
    if s[0] == 'do':
        return list(s[2])
    return []


def size_of(e):
    return 1 + sum(size_of(x) for x in e if type(x) is tuple) if type(e) is tuple else 0


def texprs(t):
    return [t[1]] if t[0] in ('if', 'switch') else [t[1]] if t[0] == 'ret' and len(t) > 1 and t[1] else []


def remap(s, f):
    if s[0] == 'set':
        return ('set', s[1], f(s[2]))
    if s[0] == 'store':
        return ('store', lsubs(s[1], f), f(s[2]))
    if s[0] == 'call':
        return ('call', f(s[1]), tuple(f(x) for x in s[2])) + s[3:]
    if s[0] == 'do':
        return ('do', s[1], tuple(f(x) for x in s[2]))
    return s


def tremap(t, f):
    if t[0] in ('if', 'switch'):
        return (t[0], f(t[1])) + t[2:]
    if t[0] == 'ret' and len(t) > 1 and t[1]:
        return ('ret', f(t[1]))
    return t


def locs(e):
    out = []
    walk(e, lambda x: out.append(x[2]) if x[0] == 'loc' else None)
    return out


def has_mem(e):
    r = []
    walk(e, lambda x: r.append(1) if x[0] in ('mem', 'callx') else None)
    return bool(r)


def mems(e):
    r = []
    walk(e, lambda x: r.append(x[2]) if x[0] == 'mem' else None)
    return r


def size(e):
    n = [0]
    walk(e, lambda x: n.__setitem__(0, n[0] + 1))
    return n[0]


class Graph:
    def __init__(self, blocks):
        self.b = {b.n: b for b in blocks}
        for b in blocks:
            if b.t is None:
                b.t = ('ret',)
        self.root = blocks[0].n
        self.clean()

    def clean(self):
        """Unreachable blocks and blocks that only jump go."""
        def final(n, seen=()):
            b = self.b[n]
            real = [s for s in b.s if s[0] != 'note']
            return final(b.t[1], seen + (n,)) if not real and b.t[0] == 'goto' and n not in seen and b.t[1] != n else n
        while True:
            for b in self.b.values():
                t = b.t
                if t[0] == 'goto':
                    b.t = ('goto', final(t[1]))
                elif t[0] == 'if':
                    y, n = final(t[2]), final(t[3])
                    b.t = ('goto', y) if y == n else ('goto', y if t[1][2] else n) if t[1][0] == 'k' else ('if', t[1], y, n)
                elif t[0] == 'switch':
                    b.t = ('switch', t[1], [(v, final(x)) for v, x in t[2]], final(t[3]))
            self.root = final(self.root)
            seen, todo = set(), [self.root]
            while todo:
                n = todo.pop()
                if n not in seen:
                    seen.add(n)
                    todo += self.b[n].succ()
            self.b = {n: b for n, b in self.b.items() if n in seen}
            preds = self.preds()
            done = True
            for n, b in list(self.b.items()):
                while n in self.b and b.t[0] == 'goto' and b.t[1] != n and preds[b.t[1]] == [n] and b.t[1] != self.root:
                    m = b.t[1]
                    c = self.b.pop(m)
                    b.s += c.s
                    b.t = c.t
                    for x in c.succ():
                        preds[x] = [n if y == m else y for y in preds[x]]
                    done = False
            if done:
                return

    def preds(self):
        p = {n: [] for n in self.b}
        for n, b in self.b.items():
            for m in b.succ():
                p[m].append(n)
        return p

    def split_exits(self):
        """A short exit block (the result set, then return) goes into each block that jumps there."""
        for _ in range(3):
            preds, done = self.preds(), True
            for n, b in list(self.b.items()):
                real = [s for s in b.s if s[0] != 'note']
                if b.t[0] == 'ret' and len(preds[n]) > 1 and len(real) <= 2 and all(s[0] == 'set' for s in real):
                    for i, p in enumerate(preds[n][1:]):
                        c = type(b)(max(self.b) + 1)
                        c.s, c.t = list(real), b.t
                        self.b[c.n] = c
                        q = self.b[p]
                        sw = lambda x: c.n if x == n else x
                        q.t = ('goto', c.n) if q.t[0] == 'goto' else ('if', q.t[1], sw(q.t[2]), sw(q.t[3])) if q.t[0] == 'if' else \
                            ('switch', q.t[1], [(v, sw(x)) for v, x in q.t[2]], sw(q.t[3]))
                        done = False
            if done:
                break
        self.clean()

    def order(self):
        seen, out = set(), []
        stack = [(self.root, iter(self.b[self.root].succ()))]
        seen.add(self.root)
        while stack:
            n, it = stack[-1]
            for m in it:
                if m not in seen:
                    seen.add(m)
                    stack.append((m, iter(self.b[m].succ())))
                    break
            else:
                out.append(n)
                stack.pop()
        return out[::-1]


class Webs:
    """Reaching definitions, then a variable for each web of definitions and uses."""

    def __init__(self, g, sig_of, own, L):
        self.g, self.sig_of, self.own, self.L = g, sig_of, own, L
        self.handed = None  # what of the frame goes to others, once known (native.py)

    def slots(self):
        """The frame's words no address of which leaves the routine become variables; an escape keeps the rest."""
        g, esc, acc = self.g, [], {}
        # A call's ninth argument on, as this routine stores it: a slot of eight bytes, or its low word alone.
        words = {}
        for b in g.b.values():
            for s in b.s:
                if s[0] == 'store' and self.direct(s[1]) is not None:
                    words.setdefault(self.direct(s[1]), set()).add(SIZE[s[1][1]])
        low32 = lambda e: ('mem', 'u32', ('lv', 'u32', ('at', 'u32', e[2][2][2]), ())) if words.get(self.direct(e[2])) == {4} else e
        for b in g.b.values():
            b.s = [('call', s[1], tuple(low32(e) for e in s[2]), s[3]) if s[0] == 'call' and s[2] else s for s in b.s]

        def scan(e, top=False):
            if e[0] == 'sp':
                esc.append(e[2])
                return e
            if e[0] == 'mem':
                self.slot(e[2], acc, scan)
                return e
            return subs(e, scan)
        for b in g.b.values():
            for s in b.s:
                if s[0] == 'store':
                    self.slot(s[1], acc, scan)
                    scan(s[2])
                else:
                    for e in exprs(s):
                        scan(e)
            for e in texprs(b.t):
                scan(e)
        self.escapes = esc
        low = min(esc) if esc else 1 << 30
        good = {}
        apart = lambda o, n: o < low or self.handed is not None and not any(o + n > a and (z is None or o < a + z) for a, z in self.handed)
        for o, ts in acc.items():
            sz = {SIZE[t] for t in ts}
            if len(sz) == 1 and 0 <= o < self.L.frame and apart(o, max(sz)):
                n = sz.pop()
                if not any(o != p and o < p + max(SIZE[t] for t in us) and p < o + n for p, us in acc.items()):
                    good[o] = n
        reads, sets = set(), {}

        def seen(e):
            if e[0] == 'mem' and self.direct(e[2]) is not None:
                reads.add(self.direct(e[2]))
            return subs(e, seen)
        for b in g.b.values():
            for s in b.s:
                if s[0] == 'store':
                    o = self.direct(s[1])
                    if o is not None:
                        sets.setdefault(o, []).append(s[2])
                    seen(s[2])
                    lsubs(s[1], seen)
                else:
                    for e in exprs(s):
                        seen(e)
            for e in texprs(b.t):
                seen(e)
        saved = lambda e: e[0] == 'loc' and (e[2][0] == 'f' and e[2][1] >= 20 or e[2][0] == 'r' and (16 <= e[2][1] < 24 or e[2][1] >= 28)) or \
            e[0] == 'cv' and saved(e[2])
        for o in good:
            if o not in reads and o < 0x40 and not all(saved(e) for e in sets.get(o, [])):
                raise Unsupported(f'a slot written, never read {o:#x}')
        def passed(e):
            if e[0] == 'mem':
                o = self.direct(e[2])
                if o is not None and o >= self.L.frame:
                    l = ('sa', 8 + (o - self.L.frame >> 3))
                    if o - self.L.frame & 7 or l not in self.own or SIZE[e[1]] > (8 if self.own[l] == 'l' else 4):
                        raise Unsupported(f'stack argument {l} read as {e[1]}, {self.own.get(l)}')
                    return conv(('loc', 'u64' if self.own[l] == 'l' else 'i32', l), e[1])
            return subs(e, passed)
        def changed(s):  # a parameter given another value
            o = self.direct(s[1]) if s[0] == 'store' else None
            if o is None or o < self.L.frame:
                return remap(s, passed)
            l = ('sa', 8 + (o - self.L.frame >> 3))
            t = 'u64' if self.own.get(l) == 'l' else 'i32'
            if o - self.L.frame & 7 or l not in self.own or SIZE[s[1][1]] != SIZE[t]:
                raise Unsupported(f'stack argument {l} set as {s[1][1]}, {self.own.get(l)}')
            return 'set', l, conv(subs(('cv', t, s[2]), passed)[2], t)
        if any(o >= self.L.frame for o in list(reads) + list(sets)) and not any(o >= self.L.frame for o in esc):
            for b in g.b.values():
                b.s, b.t = [changed(s) for s in b.s], tremap(b.t, passed)
            acc = {o: t for o, t in acc.items() if o < self.L.frame}
        if any(o >= self.L.frame for o in acc) or any(o >= self.L.frame for o in esc):
            raise Unsupported('stack arguments ' + ' '.join(f'{o - self.L.frame:#x}' for o in list(acc) + esc if o >= self.L.frame))

        def fix(e):
            if e[0] == 'mem':
                o = self.direct(e[2])
                if o in good:
                    return self.sread(o, good[o], e[1])
            return subs(e, fix)
        if good:
            for b in g.b.values():
                out = []
                for s in b.s:
                    if s[0] == 'store':
                        o = self.direct(s[1])
                        if o in good:
                            t = {1: 'u8', 2: 'u16', 4: 'u32', 8: 'u64', 16: 'q'}[good[o]]
                            v = fix(s[2])
                            out.append(('set', ('s', o, t), v if v[1] == t else conv(v, t)))
                            continue
                    out.append(remap(s, fix))
                b.s, b.t = out, tremap(b.t, fix)
        self.late = {('s', o, t) for o in good if o >= low for t in ('u8', 'u16', 'u32', 'u64', 'q')}
        self.memframe = bool(esc) or len(good) < len(acc)

    def sread(self, o, n, t):
        l = {1: 'u8', 2: 'u16', 4: 'u32', 8: 'u64', 16: 'q'}[n]
        e = ('loc', l, ('s', o, l))
        return e if t in (l, 'f32') else conv(e, t)

    def offset(self, l):
        b, off = l[2], 0
        if b[0] == 'at' and b[2][0] == 'sp':
            off, T = b[2][2], b[1]
            for p in l[3]:
                if p[0] != '.' or (T, p[1]) not in self.L.T.offsets:
                    return None
                off += self.L.T.offsets[T, p[1]]
                T = self.L.T.member(T, p[1])[0]
            return off
        if b[0] in ('mb', 'el') and b[3][0] == 'sp' and not l[3]:
            return b[3][2]
        return None

    def direct(self, l):
        return self.offset(l) if l[1] in SIZE else None

    def slot(self, l, acc, scan):
        o = self.direct(l)
        if o is None:
            lsubs(l, scan)
        else:
            acc.setdefault(o, set()).add('u32' if l[1] == 'f32' else l[1])

    def args(self):
        """Each call's arguments by its callee's signature; the result's location."""
        for b in self.g.b.values():
            out = []
            for s in b.s:
                if s[0] == 'call':
                    sig = self.sig_of(s[1])
                    a, i, f = [], 0, 0
                    for t in sig['params']:
                        if t == 'f':
                            a.append(('loc', 'u32', FLT_ARGS[f]))
                            f += 1
                        else:
                            if i >= 8:
                                raise Unsupported('nine arguments')
                            a.append(conv(('loc', 'u64', INT_ARGS[i]), 'i32' if t in ('i', 'p') else 'u64'))
                            i += 1
                    s = ('call', s[1], tuple(a), sig)
                out.append(s)
            b.s = out

    def reach(self):
        g = self.g
        defs, at = [], {}  # definition number -> (location, block, index)
        bylock = {}

        def new(l, n, i):
            defs.append((l, n, i))
            bylock.setdefault(l, []).append(len(defs) - 1)
            return len(defs) - 1
        used = set()
        for b in g.b.values():
            for s in b.s:
                if s[0] == 'set':
                    used.add(s[1])
                for e in exprs(s):
                    used.update(locs(e))
            for e in texprs(b.t):
                used.update(locs(e))
        used |= {('r', 2), ('f', 0)} | set(INT_ARGS) | set(FLT_ARGS)
        used = sorted(used, key=str)
        entry = {l: new(l, None, 'entry') for l in used}
        clob = [l for l in used if l in set(CLOBBER)]
        result = {'f': ('f', 0), 'v': None, None: None}
        for b in g.b.values():
            for i, s in enumerate(b.s):
                if s[0] == 'set':
                    at[b.n, i, s[1]] = new(s[1], b.n, i)
                elif s[0] == 'call':
                    c = self.clob(s[1])
                    own = result.get(s[3]['ret'], ('r', 2)) if s[3] and 'ret' in s[3] else None
                    if s[3] and 'port' in s[3]:  # (the port's site: it changes the register it answers in, no other)
                        own = s[3]['out'] and ('r', s[3]['out'])
                        if own in used:
                            at[b.n, i, own] = new(own, b.n, i)
                        continue
                    for l in clob:
                        if c is None or l in c or l == own:
                            at[b.n, i, l] = new(l, b.n, i)
        mask = {l: sum(1 << d for d in ds) for l, ds in bylock.items()}

        def through(b, live, visit=None):
            for i, s in enumerate(b.s):
                if visit:
                    visit(b.n, i, s, live)
                if s[0] == 'set':
                    live = live & ~mask[s[1]] | 1 << at[b.n, i, s[1]]
                elif s[0] == 'call':
                    for l in clob if not (s[3] and 'port' in s[3]) else [('r', s[3]['out'])]:
                        if (b.n, i, l) in at:
                            live = live & ~mask[l] | 1 << at[b.n, i, l]
            return live
        order, preds = g.order(), g.preds()
        start = sum(1 << d for d in entry.values())
        ins = {n: 0 for n in order}
        ins[g.root] = start
        outs = {n: 0 for n in order}
        change = True
        while change:
            change = False
            for n in order:
                v = start if n == g.root else 0
                for p in preds[n]:
                    v |= outs[p]
                ins[n] = v
                o = through(g.b[n], v)
                if o != outs[n]:
                    outs[n] = o
                    change = True
        self.defs, self.at, self.mask, self.ins, self.through, self.entry = defs, at, mask, ins, through, entry

    def of(self, live, l):
        v = live & self.mask.get(l, 0)
        out = []
        while v:
            low = v & -v
            out.append(low.bit_length() - 1)
            v ^= low
        return out

    def valid(self, live, l, params):
        """Whether a location holds a value here (an argument's register: not a call's leavings, not the caller's)."""
        ds = list(self.of(live, l))
        if not ds:
            return False
        for d in ds:
            _, n, i = self.defs[d]
            if i == 'entry':
                if l not in params:
                    return False
            elif self.g.b[n].s[i][0] == 'call':
                return False
        return True

    def saves(self):
        """The callee-saved registers' values put away in the frame: the C++ compiler's work now."""
        d, _ = self.count()

        def saved(e):
            while e[0] == 'cv':
                e = e[2]
            return e[0] == 'loc' and e[2] in self.junk and keeps(self.info.get(e[2], ('', 0))) and all(x is None for x in d.get(e[2], []))

        def frame(l):
            b = l[2]
            while isinstance(b, tuple) and b[0] in ('at', 'mb', 'el', 'cv'):
                b = b[3] if b[0] in ('mb', 'el') else b[2]
            return b[0] == 'sp'
        for b in self.g.b.values():
            b.s = [s for s in b.s if not (s[0] == 'store' and saved(s[2]) and frame(s[1]))]

    def constants(self):
        """A use every definition of which sets one constant reads the constant."""
        g = self.g
        for _ in range(12):
            change = [False]

            def at(live):
                def f(e):
                    if e[0] == 'loc':
                        v = None
                        for d in self.of(live, e[2]):
                            _, n, i = self.defs[d]
                            s = None if i == 'entry' else g.b[n].s[i]
                            if not s or s[0] != 'set' or s[2][0] != 'k' or v and v[2] != s[2][2]:
                                return e
                            v = s[2]
                        if v is None:
                            return e
                        change[0] = True
                        return conv(v, e[1])
                    return plain(subs(e, f))
                return f
            new = {}

            def visit(n, i, s, live):
                new[n, i] = remap(s, at(live))
            for n, b in g.b.items():
                live = self.through(b, self.ins[n], visit)
                b.t = tremap(b.t, at(live))
            for (n, i), s in new.items():
                g.b[n].s[i] = s
            if not change[0]:
                break

    def build(self):
        """Every location replaced by its web's variable ('w', n)."""
        g = self.g
        up = list(range(len(self.defs)))

        def find(x):
            while up[x] != x:
                up[x] = up[up[x]]
                x = up[x]
            return x
        uses = []

        def visit(n, i, s, live):
            for e in exprs(s):
                for l in locs(e):
                    ds = self.of(live, l)
                    for d in ds[1:]:
                        up[find(d)] = find(ds[0])
        ends = {}
        for n in g.b:
            live = self.through(g.b[n], self.ins[n], visit)
            ends[n] = live
            for e in texprs(g.b[n].t):
                for l in locs(e):
                    ds = self.of(live, l)
                    for d in ds[1:]:
                        up[find(d)] = find(ds[0])
        self.info = {}

        def name(live, l):
            w = ('w', find(self.of(live, l)[0]))
            self.info.setdefault(w, l)
            return w
        new = {}

        def visit2(n, i, s, live):
            f = lambda e: ('loc', e[1], name(live, e[2])) if e[0] == 'loc' else subs(e, f)
            s2 = remap(s, f)
            if s[0] == 'set':
                w = ('w', find(self.at[n, i, s[1]]))
                self.info.setdefault(w, s[1])
                s2 = ('set', w, s2[2])
            elif s[0] == 'call':
                w = None
                r = s[3]['ret']
                if r != 'v':
                    l = answers(s[3])
                    w = ('w', find(self.at[n, i, l]))
                    self.info.setdefault(w, l)
                s2 = s2 + (w,)
            new.setdefault(n, []).append(s2)
        for n in g.b:
            self.through(g.b[n], self.ins[n], visit2)
        self.undefined = set()
        for n in g.b:
            f = lambda e: ('loc', e[1], name(ends[n], e[2])) if e[0] == 'loc' else subs(e, f)
            g.b[n].t = tremap(g.b[n].t, f)
            g.b[n].s = new.get(n, [])
        self.params = {l: ('w', find(d)) for l, d in self.entry.items()}
        self.junk = {('w', find(d)) for d, (l, n, i) in enumerate(self.defs) if i == 'entry' and l not in self.own or
                     n is not None and g.b[n].s[i][0] == 'call' and g.b[n].s[i][4] != ('w', find(d))}
        self.left = {}
        for d, (l, n, i) in enumerate(self.defs):
            w = ('w', find(d))
            if w in self.junk:
                if i == 'entry':
                    if l not in self.own:
                        self.left.setdefault(w, set()).add('entry')
                elif n is not None and g.b[n].s[i][0] == 'call' and g.b[n].s[i][4] != w:
                    self.left.setdefault(w, set()).add(str(g.b[n].s[i][3].get('sym', '?')) if isinstance(g.b[n].s[i][3], dict) else '?')

    # -- the variables' types
    def types(self):
        g = self.g
        defs, copies, quad = {}, {}, set()
        full = set()

        def use(e, low, into):
            """Marks how each variable is read: low (its low 32 bits only), into a copy, or whole."""
            if e[0] == 'loc':
                if e[1] == 'q' and into is None:
                    quad.add(e[2])
                if into is not None:
                    copies.setdefault(e[2], set()).add(into)
                elif not low and e[1] in ('u64', 'i64', 'q'):
                    full.add(e[2])
                return e
            if e[0] == 'cv' and e[1] in SIZE and SIZE[e[1]] <= 4 and e[1] != 'b':
                use(e[2], True, None)
                return e
            if e[0] in ('cv',) and e[1] in ('u64', 'i64', 'q') and e[2][0] == 'loc':
                use(e[2], low, into)
                return e
            return subs(e, lambda x: use(x, False, None))
        for b in g.b.values():
            for s in b.s:
                if s[0] == 'set':
                    defs.setdefault(s[1], []).append(s[2])
                    e = s[2]
                    while e[0] == 'cv' and e[1] in ('u64', 'i64', 'q') and e[2][1] != 'b' and SIZE[e[2][1]] >= 8:
                        e = e[2]
                    use(e, False, s[1] if e[0] == 'loc' else None)
                else:
                    for e in exprs(s):
                        use(e, False, None)
                    if s[0] == 'call' and s[4]:
                        defs.setdefault(s[4], []).append(('ret', {'i': 'i32', 'l': 'u64', 'f': 'u32'}[s[3]['ret']]))
            for e in texprs(b.t):
                use(e, False, None)
        change = True
        while change:
            change = False
            for w, ts in copies.items():
                if w not in full and ts & full:
                    full.add(w)
                    change = True
                if w not in quad and ts & quad:
                    quad.add(w)
                    change = True
        self.vt = {}
        for w, l in self.info.items():
            if l[0] in ('f', 'acc'):
                self.vt[w] = 'u32'
            elif l[0] == 'v':
                self.vt[w] = self.L.vtype[l[1]]
            elif l[0] == 's' and l[2] not in ('u64',):
                self.vt[w] = l[2]
            else:
                self.vt[w] = 'i32'
        for w in list(self.vt):
            l = self.info[w]
            if w in quad and (l[0] == 'r'):
                self.vt[w] = 'q'
            if self.params.get(l) == w and self.own.get(l) == 'l':
                self.vt[w] = 'u64'
        # a 128-bit variable's values are all 128-bit ones; else its high half was never real
        change = True
        while change:
            change = False
            for w, t in self.vt.items():
                if t == 'q' and self.info[w][0] == 'r':
                    for e in defs.get(w, []):
                        while e[0] == 'cv' and e[1] == 'q':
                            e = e[2]
                        if not (e[0] == 'mem' and e[1] == 'q' or e[0] == 'k' or e[0] == 'loc' and self.vt[e[2]] == 'q'):
                            self.vt[w] = 'i32'
                            change = True
                            break
        change = True
        while change:
            change = False
            for w, t in self.vt.items():
                if t == 'i32' and self.info[w][0] in ('r', 'hi', 'lo', 'hi1', 'lo1', 's') and w in full:
                    if any(e[0] == 'ret' and e[1] == 'u64' or e[0] != 'ret' and self.as32(self.retype(e)) is None for e in defs.get(w, [])):
                        self.vt[w] = 'u64'
                        change = True
        for b in g.b.values():
            out = []
            for s in b.s:
                if s[0] == 'set':
                    t = self.vt[s[1]]
                    e = self.retype(s[2])
                    s = ('set', s[1], e if e[1] == t else conv(e, t))
                elif s[0] == 'store':
                    e = self.retype(s[2])
                    if s[1][1] == 'q' and e[1] != 'q' and e[0] != 'k':
                        raise Unsupported('half a quad stored')
                    s = ('store', lsubs(s[1], self.retype), e if s[1][1] in ('f32',) else conv(e, s[1][1]))
                elif s[0] in ('call', 'do'):
                    s = remap(s, self.retype)
                out.append(s)
            b.s, b.t = out, tremap(b.t, self.retype)

    def as32(self, e):
        """A 64-bit value that is a 32-bit one sign-extended: the 32-bit one; else None."""
        op = e[0]
        if op == 'k' and e[1] == 'q':
            e = ('k', 'u64', e[2])
        if e[1] not in ('u64', 'i64'):
            return conv(e, 'i32') if e[1] in SIZE and SIZE[e[1]] <= 4 and e[1] != 'u32' else None
        if op == 'k':
            v = wrap(e[2], 'i64')
            return ('k', 'i32', v) + e[3:] if -(1 << 31) <= v < 1 << 31 else None
        if op == 'sx':
            return conv(e[2], 'i32')
        if op == 'zx':
            if SIZE[e[2][1]] < 4:
                return conv(e[2], 'i32')
            if e[2][0] == '>>' and e[2][3][0] == 'k' and e[2][3][2] > 0:
                return conv(e[2], 'i32')
            return None
        if op == 'cv':
            return conv(e[2], 'i32') if e[2][1] == 'b' else self.as32(e[2]) if e[2][1] in ('u64', 'i64') else None
        if op == '&':
            for x, y in ((e[2], e[3]), (e[3], e[2])):
                if x[0] == 'k' and 0 <= wrap(x[2], 'i64') < 1 << 31:
                    return arith('&', conv(y, 'i32'), k('i32', x[2]))
        if op in ('&', '|', '^'):
            a, b = self.as32(e[2]), self.as32(e[3])
            return arith(op, a, b) if a and b else None
        if op == '?':
            a, b = self.as32(e[3]), self.as32(e[4])
            return ('?', 'i32', e[2], a, b) if a and b else None
        return None

    def retype(self, e):
        op = e[0]
        if op == 'loc':
            t = self.vt[e[2]]
            x = ('loc', t, e[2])
            if t == e[1]:
                return x
            if t == 'i32' and e[1] in ('u64', 'i64', 'q'):
                return ('sx', 'u64' if e[1] == 'q' else e[1], x)
            if t == 'u64' and e[1] == 'q':
                return x
            return conv(x, e[1])
        e = subs(e, self.retype)
        return simp(e, self)

    # -- folding
    def count(self):
        d, u = {}, {}
        for b in self.g.b.values():
            for s in b.s:
                if s[0] == 'set':
                    d.setdefault(s[1], []).append(s[2])
                elif s[0] == 'call' and s[4]:
                    d.setdefault(s[4], []).append(None)
                for e in exprs(s):
                    for l in locs(e):
                        u[l] = u.get(l, 0) + 1
            for e in texprs(b.t):
                for l in locs(e):
                    u[l] = u.get(l, 0) + 1
        for l in self.own:
            if l in self.params:
                d.setdefault(self.params[l], []).append(None)
        for w in self.junk:
            d.setdefault(w, []).append(None)
        return d, u

    def unset(self):
        """Refuses a routine that would read what nothing has set: its signature, or a call's, was read wrong."""
        d, u = self.count()
        self.maybe = set()
        for w in self.junk:
            if u.get(w):
                l = self.info.get(w)
                own = any(e is not None for e in d.get(w, []))
                if l in self.late:
                    raise Unsupported('a word of the frame read before it is set')
                if own and l and (l[0] == 's' or keeps(l) or self.left.get(w) == {'entry'} and not argument(l)):  # (a frame starts from 0)
                    self.maybe.add(w)  # set on some of the ways here only, in the original too
                    continue
                if l in (('r', 2), ('f', 0)) and self.left.get(w) == {'entry'} and not self.elsewhere(w):
                    self.maybe.add(w)  # the caller's leavings, handed back on some of the ways out: a result never set
                    if not own:
                        f = lambda e: k(e[1], 0) if e[0] == 'loc' and e[2] == w else subs(e, f)
                        for b in self.g.b.values():
                            b.t = tremap(b.t, f)
                    continue
                raise Unsupported(('maybe unset ' if own else 'unset ') + (l[0] + str(l[1]) if l else '?') + ' left by ' + ', '.join(sorted(self.left.get(w, ()))))

    def elsewhere(self, w):
        """Whether a variable is read by more than the way out."""
        return any(w in locs(e) for b in self.g.b.values() for s in b.s for e in exprs(s)) or \
            any(w in locs(e) for b in self.g.b.values() if b.t[0] != 'ret' for e in texprs(b.t))

    def fold(self):
        for _ in range(40):
            d, u = self.count()
            repl = {}
            change = False
            for w, es in d.items():
                if None in es or not es:
                    continue
                es = [e[2] if e[0] == 'cv' and e[2][0] == 'sp' and self.vt[w] in ('i32', 'u32') else e for e in es]
                if u.get(w) and all(e[0] in ('k', 'sp') and e[:3] == es[0][:3] for e in es):
                    repl[w] = es[0]
                elif len(es) == 1 and es[0][0] == 'loc' and es[0][2] != w and len(d.get(es[0][2], [])) == 1 and self.vt[w] == self.vt[es[0][2]]:
                    repl[w] = es[0]
            for w in list(repl):  # chains
                e, n = repl[w], 0
                while e[0] == 'loc' and e[2] in repl and n < 50:
                    e, n = repl[e[2]], n + 1
                repl[w] = e
            f = lambda e: self.fit(repl[e[2]], e[1]) if e[0] == 'loc' and e[2] in repl else simp(subs(e, f), self)
            for b in self.g.b.values():
                out = []
                for s in b.s:
                    if s[0] == 'set' and (s[1] in repl or not u.get(s[1])):
                        change = True
                        continue
                    if s[0] == 'call' and s[4] and not u.get(s[4]):
                        s = s[:4] + (None,)
                    out.append(remap(s, f) if repl else s)
                b.s = out
                if repl:
                    b.t = tremap(b.t, f)
            d, u = self.count()
            for b in self.g.b.values():
                if self.forward(b, d, u):
                    change = True
            if not change:
                break
            self.g.clean()
        self.g.clean()

    pool = None

    def constant_pool(self):
        """The compiler's own constants, read from where it kept them: their values."""
        def f(e):
            e = subs(e, f)
            if e[0] == 'mem' and e[1] in ('u32', 'u64', 'i32') and e[2][2][0] == 'at' and e[2][2][1] in SIZE and not e[2][3] and e[2][2][2][0] == 'k':
                v = self.pool.literal(e[2][2][2][2] & 0xffffffff, SIZE[e[1]])
                if v is not None:
                    return ('k', e[1], v)
            return e
        for b in self.g.b.values():
            b.s = [remap(s, f) for s in b.s]
            b.t = tremap(b.t, f)

    def methods(self, table):
        """A call through an object's table of virtual methods: with what the method takes, not all the caller's registers held."""
        def bare(e):
            while e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1]) == 4:
                e = e[2]
            return e

        from kinds import field

        def told(target, args, params, ret):
            x = bare(target)
            l = x[2] if x[0] == 'mem' else None
            if not l:
                return None
            f = field(l, self.L.T)
            m = table.get(f"{f[0].split('::')[-1]}.{f[1]}") if f else None
            if not m or m['ret'] != ret and ret != 'v' or any(p in 'lq' for p in m['params']):
                return None
            ints, flts = [a for a, p in zip(args, params) if p != 'f'], [a for a, p in zip(args, params) if p == 'f']
            if len(ints) < sum(p != 'f' for p in m['params']) or len(flts) < m['params'].count('f'):
                return None
            s = dict(m, addr=None, virtual=f"{f[0].split('::')[-1]}.{f[1]}")
            if ret == 'v':
                s['ret'] = 'v' if m['ret'] == 'v' else m['ret']
            return tuple(flts.pop(0) if p == 'f' else ints.pop(0) for p in m['params']), s

        def f(e):
            e = subs(e, f)
            if e[0] == 'callx' and e[4][0] is None:
                r = told(e[2], e[3], e[4][1], e[4][2])
                if r:
                    self.sigs[tuple_sig(r[1])] = r[1]
                    return e[:3] + (r[0], tuple_sig(r[1]))
            return e
        for b in self.g.b.values():
            out = []
            for s in b.s:
                s = remap(s, f)
                if s[0] == 'call' and s[3].get('addr') is None and s[3].get('varargs'):
                    r = told(s[1], s[2], s[3]['params'], s[3]['ret'])
                    if r:
                        self.sigs[tuple_sig(r[1])] = r[1]
                        s = (s[0], s[1], r[0], r[1]) + s[4:]
                out.append(s)
            b.s = out
            b.t = tremap(b.t, f)

    rows = ()  # the arguments of a script's function

    def apart(self):
        """An address or offset kept in a variable, made from something that can't be worked out again (a member, a call's
        result) times a size: that value gets a variable of its own, so that addresses() can put the rest where it is used."""
        d, u = self.count()
        reach, made = set(), {}

        def see(e, deep):
            if e[0] == 'loc':
                if deep:
                    reach.add(e[2])
            elif e[0] == 'mem':
                lsubs(e[2], lambda x: (see(x, True), x)[1])
            else:
                subs(e, lambda x: (see(x, deep), x)[1])
        for b in self.g.b.values():
            for s in b.s:
                if s[0] == 'store':
                    lsubs(s[1], lambda x: (see(x, True), x)[1])
                    see(s[2], False)
                    continue
                if s[0] == 'set':
                    made.setdefault(s[1], set()).update(locs(s[2]))
                for e in exprs(s):
                    see(e, False)
            for e in texprs(b.t):
                see(e, False)
        todo = list(reach)
        while todo:
            for l in made.get(todo.pop(), ()):
                if l not in reach:
                    reach.add(l)
                    todo.append(l)
        n = 0
        for b in self.g.b.values():
            out = []
            for s in b.s:
                if s[0] == 'set' and len(d[s[1]]) == 1 and self.vt[s[1]] in ('i32', 'u32') and s[1] in reach and u.get(s[1], 0) > 1:
                    new = []

                    def part(e, top):
                        if e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1]) == 4 and e[2][1] != 'f32':
                            return conv(part(e[2], top), e[1])
                        if e[0] in ('+', '-') and SIZE.get(e[1]) == 4:
                            return e[:2] + (part(e[2], False), part(e[3], False))
                        if e[0] in ('*', '<<') and SIZE.get(e[1]) == 4 and e[3][0] == 'k':
                            return e[:2] + (part(e[2], False), e[3])
                        if top or e[0] in ('k', 'loc', 'sp') or SIZE.get(e[1], 16) > 4 or e[1] == 'f32':
                            return e
                        w = ('w', f'part{len(self.vt)}')
                        self.vt[w], self.info[w] = 'i32', ('part', 0)
                        new.append(('set', w, conv(e, 'i32')))
                        return conv(('loc', 'i32', w), e[1])
                    e = part(s[2], True)
                    if new and (len(new) == 1 or 'callx' not in str(new)) and offset(times(e)):
                        out += new
                        s = ('set', s[1], e)
                        n += 1
                out.append(s)
            b.s = out
        return n

    def addresses(self):
        """An address the original worked out once and kept (i * 5, * 80, + the object) worked out where it is used, from
        the index: only so can the member be named. Only where nothing it is made of has changed since."""
        done, refused, rows = False, set(), set()
        for _ in range(60):
            d, u = self.count()
            cand = {}
            for b in self.g.b.values():
                for s in b.s:
                    if s[0] == 'set' and len(d[s[1]]) == 1 and self.vt[s[1]] in ('i32', 'u32') and u.get(s[1]) and s[1] not in refused and \
                            s[2][0] in ('+', '-', '*', '<<', 'cv') and offset(times(s[2])) and s[1] not in locs(s[2]) and locs(s[2]):
                        cand[s[1]] = times(s[2])
            if not cand:
                break
            # those an address is made with, itself or by another
            inside, plainly = set(), {}

            def see(e, deep):
                if e[0] == 'loc':
                    if deep:
                        inside.add(e[2])
                    else:
                        plainly[e[2]] = plainly.get(e[2], 0) + 1
                elif e[0] == 'mem':
                    lsubs(e[2], lambda x: (see(x, True), x)[1])
                else:
                    subs(e, lambda x: (see(x, deep), x)[1])
            made = []
            for b in self.g.b.values():
                for s in b.s:
                    if s[0] == 'set' and s[1] in cand:
                        made.append((s[1], locs(s[2])))
                        continue
                    if s[0] == 'store':
                        lsubs(s[1], lambda x: (see(x, True), x)[1])
                        see(s[2], False)
                    else:
                        for e in exprs(s):
                            see(e, False)
                for e in texprs(b.t):
                    see(e, False)
            again = True
            while again:
                again = False
                for w, ls in made:
                    if w in inside and not inside >= set(ls):
                        inside.update(ls)
                        again = True
            for w, e in cand.items():  # a script's arguments, one after the other: args + 1, args + 2
                ls, x = locs(e), e[2] if e[0] == 'cv' else e
                if len(ls) == 1 and x[0] == '+' and x[3][0] == 'k' and (ls[0] in rows or ls[0] in self.rows):
                    rows.add(w)
            cand = {w: e for w, e in cand.items() if w in rows or w in inside and (plainly.get(w, 0) < 2 or large(e))}
            cand = {w: e for w, e in cand.items() if not any(l in cand for l in locs(e))}  # the innermost first
            if not cand:
                break
            bit = {w: 1 << i for i, w in enumerate(cand)}
            every = (1 << len(cand)) - 1
            kills = {}
            for w, e in cand.items():
                for l in locs(e):
                    kills[l] = kills.get(l, 0) | bit[w]

            def through(b, now, use=None):
                for s in b.s:
                    if use:
                        for e in exprs(s):
                            use(e, now)
                    w = s[1] if s[0] == 'set' else s[4] if s[0] == 'call' else None
                    if w is not None:
                        now &= ~kills.get(w, 0)
                        now |= bit.get(w, 0)
                if use:
                    for e in texprs(b.t):
                        use(e, now)
                return now
            order, preds = self.g.order(), self.g.preds()
            out = {n: every for n in order}

            def into(n):
                now = every if n != self.g.root else 0
                for p in preds[n]:
                    if p in out:
                        now &= out[p]
                return now
            change = True
            while change:
                change = False
                for n in order:
                    x = through(self.g.b[n], into(n))
                    if x != out[n]:
                        out[n], change = x, True
            bad = [0]

            def use(e, now):
                for l in locs(e):
                    if bit.get(l, 0) & ~now:
                        bad[0] |= bit[l]
            for n in order:
                through(self.g.b[n], into(n), use)
            good = {w: e for w, e in cand.items() if not bit[w] & bad[0]}
            refused |= {w for w in cand if bit[w] & bad[0]}
            if not good:
                continue
            f = lambda e: self.fit(good[e[2]], e[1]) if e[0] == 'loc' and e[2] in good else simp(subs(e, f), self)
            for b in self.g.b.values():
                b.s = [remap(s, f) for s in b.s if not (s[0] == 'set' and s[1] in good)]
                b.t = tremap(b.t, f)
            done = True
        # and in the addresses themselves
        f = lambda e: ('mem', e[1], lsubs(e[2], lambda x: times(f(x)))) if e[0] == 'mem' else subs(e, f)
        for b in self.g.b.values():
            b.s = [('store', lsubs(s[1], lambda x: times(f(x))), f(s[2])) if s[0] == 'store' else remap(s, f) for s in b.s]
            b.t = tremap(b.t, f)
        return True

    def fit(self, e, t):
        return e if e[1] == t else conv(e, t)

    def forward(self, b, d, u):
        i, change = 0, False
        while i < len(b.s):
            s = b.s[i]
            w = s[1] if s[0] == 'set' else s[4] if s[0] == 'call' else None
            if not w or len(d.get(w, [])) != 1 or u.get(w) != 1:
                i += 1
                continue
            e = s[2] if s[0] == 'set' else None
            j = self.usage(b, i, w, e, s)
            if j is None:
                i += 1
                continue
            if e is None:
                rt = {'i': 'i32', 'l': 'u64', 'f': 'u32'}[s[3]['ret']]
                e = ('callx', rt, s[1], s[2], tuple_sig(s[3]))
                self.sigs[tuple_sig(s[3])] = s[3]
            f = lambda x: self.fit(e, x[1]) if x[0] == 'loc' and x[2] == w else simp(subs(x, f), self)
            if j == len(b.s):
                b.t = tremap(b.t, f)
            else:
                b.s[j] = remap(b.s[j], f)
            del b.s[i]
            change = True
            i = max(0, i - 3)
        return change

    sigs = {}

    def usage(self, b, i, w, e, s):
        """The index of w's one use, when its value may be computed there instead."""
        call = e is None
        ls = set(locs(e)) if not call else set()
        ms = mems(e) if not call else []
        cx = not call and 'callx' in str(e)
        big = not call and size(e) > 40
        for j in range(i + 1, len(b.s) + 1):
            es = exprs(b.s[j]) if j < len(b.s) else texprs(b.t)
            if any(w in locs(x) for x in es):
                if big and not (j < len(b.s) and b.s[j][0] == 'store'):
                    return None
                if call or cx:
                    # the call must come first: nothing else read from memory there, no condition before it
                    if any(has_mem(x) for x in es) or not all(self.plain(x, w) for x in es):
                        return None
                    if j < len(b.s) and b.s[j][0] == 'store' and has_index(b.s[j][1]):
                        return None
                return j
            if j == len(b.s):
                return None
            q = b.s[j]
            if q[0] == 'note':
                continue
            if call or cx:
                return None
            if q[0] in ('set', 'call') and (q[1] if q[0] == 'set' else q[4]) in ls:
                return None
            if q[0] in ('call', 'do') and "('vu', 'u32'" in str(e) or q[0] == 'do' and ms:
                return None
            if q[0] in ('call', 'turn', 'jt') and (ms or q[0] == 'call' and False):
                return None
            if q[0] in ('set', 'store') and ms and 'callx' in str(q[2]):
                return None
            if q[0] == 'store' and ms and any(self.alias(q[1], m) for m in ms):
                return None
        return None

    def plain(self, e, w):
        """w is read whatever the expression's conditions are."""
        if e[0] in ('&&', '||', '?'):
            return not any(w in locs(x) for x in e[3:])
        r = [True]
        subs(e, lambda x: (r.__setitem__(0, r[0] and self.plain(x, w)), x)[1])
        return r[0]

    def alias(self, a, b):
        """Whether two lvalues may be the same memory: not two different fields of the world, or of one type."""
        if a[2][0] == 'world' or b[2][0] == 'world':
            return a[2][0] == b[2][0] and a[3][0] == b[3][0]
        def field(l):
            if l[2][0] == 'at' and l[3]:
                return l[2][1], l[3][0][1]
            if l[2][0] in ('mb', 'el'):
                return l[2][1], l[2][2][0][1]
            if l[2][0] == 'view' and l[3]:
                return self.L.T.views[l[2][1]][0], l[3][0][1]
            return None
        x, y = field(a), field(b)
        if x and y and x[0] == y[0] and x[1] != y[1]:
            return False
        if a[2][0] == b[2][0] == 'view' and a[2][1] != b[2][1]:
            return False
        if a[2][0] == b[2][0] == 'at' and a[2][2][0] == b[2][2][0] == 'sp' and not a[3] and not b[3]:
            p, q = a[2][2][2], b[2][2][2]
            return p < q + SIZE.get(b[1], 64) and q < p + SIZE.get(a[1], 64)
        return True

    def booleans(self):
        """The original's ways to write a comparison: (x < y) ^ 1, (x ^ 5) < 1 unsigned, 0 < x unsigned."""
        def bare(e):
            while e[0] == 'cv' and SIZE.get(e[1], 16) <= 4 and (e[2][1] == 'b' or SIZE.get(e[1]) == SIZE.get(e[2][1])):
                e = e[2]
            return e

        def f(e):
            e = subs(e, f)
            if e[0] in ('^', '&') and e[3][0] == 'k' and len(e[3]) == 3:
                x = bare(e[2])
                if x[1] == 'b' and e[0] == '&' and e[3][2] & 1:
                    return conv(x, e[1])
                if x[1] == 'b' and x[0] == 'cmp' and e[0] == '^' and e[3][2] == 1:
                    return conv(negate(x), e[1])
            if e[0] == 'cmp' and e[2] in ('<', '>=') and e[4][0] == 'k' and e[4][2] == 1 and e[4][1] == 'u32' and len(e[4]) == 3:
                x, op = bare(e[3]), '==' if e[2] == '<' else '!='
                if x[0] == '^':
                    a, b = x[2], x[3]
                    if b[0] == 'k' and SIZE.get(a[1]) == 4 and b[1] != a[1]:
                        b = ('k', a[1], wrap(b[2], a[1])) + b[3:]
                    if a[1] == b[1]:
                        return ('cmp', 'b', op, a, b)
                if x[1] in ('i32', 'u32'):
                    return ('cmp', 'b', op, x, ('k', x[1], 0))
            return e
        for b in self.g.b.values():
            b.s = [remap(s, f) for s in b.s]
            b.t = tremap(b.t, f)

    def thread(self):
        """c = 0; goto J; J: if (c) ...  ->  the branch it takes: a comparison the original keeps in a register first."""
        def known(e, w, v):
            while e[0] == 'cv' and e[1] != 'f32' and e[2][1] != 'f32':
                e = e[2]
            if e[0] == 'loc' and e[2] == w:
                return bool(v)
            if e[0] == 'cmp' and e[2] in ('==', '!=') and e[4][0] == 'k' and len(e[4]) == 3 and e[4][2] == 0:
                x = known(e[3], w, v)
                return None if x is None else x == (e[2] == '!=')
            return None
        for _ in range(20):
            num = {n: i for i, n in enumerate(self.g.order())}
            preds, change = self.g.preds(), False
            for n, b in list(self.g.b.items()):
                j = self.g.b.get(b.t[1]) if b.t[0] == 'goto' and n in num else None
                if j is None or j.t[0] != 'if' or [s for s in j.s if s[0] != 'note'] or any(num.get(p, -1) >= num[b.t[1]] for p in preds[b.t[1]]):
                    continue
                s = next((s for s in reversed(b.s) if s[0] != 'note'), None)
                if not s or s[0] != 'set' or s[2][0] != 'k' or s[2][1] == 'f32' or type(s[2][2]) is not int:
                    continue
                r = known(j.t[1], s[1], s[2][2])
                to = j.t[2] if r else j.t[3]
                if r is not None and len(preds[b.t[1]]) <= 3 and not self.read_from(to, s[1]):
                    del b.s[max(i for i, x in enumerate(b.s) if x is s)]
                    b.t = ('goto', to)
                    preds[b.t[1]] = [*preds[b.t[1]], n]
                    change = True
                    break
            if not change:
                break
        self.g.clean()

    def read_from(self, n, w):
        """Whether w's value is read on some way from the block n on."""
        seen, todo = set(), [n]
        while todo:
            n = todo.pop()
            if n in seen:
                continue
            seen.add(n)
            b, over = self.g.b[n], False
            for s in b.s:
                if any(w in locs(e) for e in exprs(s)):
                    return True
                if s[0] == 'set' and s[1] == w or s[0] == 'call' and s[4] == w:
                    over = True
                    break
            if not over:
                if any(w in locs(e) for e in texprs(b.t)):
                    return True
                todo += b.succ()
        return False

    def in_test(self, c, other):
        """x = p->a; if (x < 3) ...  ->  the test with what it reads in it, when nothing after it reads x."""
        if other not in c.t[2:]:
            return None
        sets, t = [s for s in c.s if s[0] != 'note'], c.t[1]
        if len(sets) > 3 or any(s[0] != 'set' or 'callx' in str(s[2]) or s[2][1] in ('q', 'v') for s in sets):
            return None
        for s in reversed(sets):
            w, e = s[1], s[2]
            uses = locs(t).count(w)
            if uses > 2 or uses == 2 and size_of(e) > 6 or uses and size_of(e) > 14 or w in locs(e) or any(self.read_from(m, w) for m in c.t[2:4]):
                return None
            f = lambda x: (conv(e, x[1]) if x[1] != e[1] else e) if x[0] == 'loc' and x[2] == w else subs(x, f)
            t = f(t)
        return t

    def conditions(self):
        """Branches that only choose between the same two places become one: a || b, a && b."""
        change = True
        while change:
            change = False
            preds = self.g.preds()
            for n, b in list(self.g.b.items()):
                if n not in self.g.b or b.t[0] != 'if':
                    continue
                for yes in (True, False):
                    m = b.t[2] if yes else b.t[3]
                    c = self.g.b.get(m)
                    if m == n or c is None or c.t[0] != 'if' or preds[m] != [n] or m == self.g.root:
                        continue
                    if [s for s in c.s if s[0] != 'note']:
                        t = self.in_test(c, (b.t[3] if yes else b.t[2]))
                        if t is None:
                            continue
                        c.s, c.t = [s for s in c.s if s[0] == 'note'], ('if', t) + c.t[2:]
                    other = b.t[3] if yes else b.t[2]
                    x = b.t[1] if yes else negate(b.t[1])  # x: goes on to the second test
                    if c.t[3] == other:
                        b.t = ('if', ('&&', 'b', x, c.t[1]), c.t[2], other)
                    elif c.t[2] == other:
                        b.t = ('if', ('&&', 'b', x, negate(c.t[1])), c.t[3], other)
                    else:
                        continue
                    if b.t[1][2][0] == 'cmp' and b.t[1][2][2] == '!=' and False:
                        pass
                    del self.g.b[m]
                    preds = self.g.preds()
                    change = True
                    break
        self.g.clean()


def multiple(e):
    """(c, x) when a word is c * x written with shifts and sums of one x."""
    if e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1]) == 4:
        return multiple(e[2])
    if e[0] in ('<<', '*') and e[3][0] == 'k':
        c, x = multiple(e[2])
        return (c << (e[3][2] & 31) if e[0] == '<<' else c * e[3][2]), x
    if e[0] in ('+', '-'):
        (a, x), (b, y) = multiple(e[2]), multiple(e[3])
        if x == y and x[0] != 'k':
            return a + b if e[0] == '+' else a - b, x
    return 1, e


def times(e):
    """(i + (i << 2)) << 4 -> i * 80, and so in the sums it is part of."""
    if e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1]) == 4:
        return e[:2] + (times(e[2]),)
    if e[0] not in ('+', '-', '<<', '*') or SIZE.get(e[1]) != 4:
        return e
    c, x = multiple(e)
    if x is not e and x[0] == 'loc' and 1 < c < 1 << 30 and not (e[0] == '*' and e[2][0] == 'loc'):
        return ('*', e[1], conv(x, e[1]), ('k', e[1], c))
    return e[:2] + (times(e[2]), times(e[3])) if e[0] in ('+', '-') else e


def offset(e, n=40):
    """Whether an expression is only sums and constant multiples of variables and constants, and short."""
    todo, at = [e], 0
    while todo:
        x = todo.pop()
        at += 1
        if at > n:
            return False
        if x[0] in ('k', 'loc', 'sp'):
            if x[0] == 'loc' and SIZE.get(x[1]) != 4:
                return False
            continue
        if x[0] == 'cv' and SIZE.get(x[1]) == 4 and SIZE.get(x[2][1]) == 4:
            at -= 1
            todo.append(x[2])
        elif x[0] in ('+', '-') or x[0] in ('*', '<<') and x[3][0] == 'k':
            todo += [x[2], x[3]]
        else:
            return False
    return True


def large(e):
    """Whether it is plainly an address or an offset: a multiple, or far from what it is counted from."""
    if e[0] == 'cv':
        return large(e[2])
    if e[0] in ('*', '<<'):
        return True
    return e[0] in ('+', '-') and (e[3][0] == 'k' and abs(wrap(e[3][2], 'i32')) >= 0x80 or large(e[2]) or large(e[3]))


def plain(e):
    """A folded step on constants, before the variables have types."""
    if e[0] in ('cv', 'sx', 'zx'):
        return conv(e[2], e[1]) if e[2][0] == 'k' else e
    if e[0] in ('+', '-', '*', '&', '|', '^', '<<', '>>') and e[2][0] == e[3][0] == 'k':
        return conv(arith(e[0], e[2], e[3]), e[1])
    if e[0] == 'cmp' and e[3][0] == e[4][0] == 'k':
        return compare(e[2], e[3], e[4])
    return e


def argument(l):
    return l[0] == 'r' and 4 <= l[1] <= 11 or l[0] == 'f' and 12 <= l[1] <= 19 or l[0] == 's'


def keeps(l):
    """A register a call leaves alone."""
    return l[0] == 'r' and (16 <= l[1] < 24 or l[1] >= 28) or l[0] == 'f' and l[1] >= 20


def has_index(l):
    r = []
    lsubs(l, lambda x: (r.append(1) if has_mem(x) else None, x)[1])
    return bool(r)


def answers(sig):
    """The register a call answers in."""
    return ('r', sig['out']) if sig.get('out') else ('f', 0) if sig.get('ret') == 'f' else ('r', 2)


def tuple_sig(s):
    return (s.get('addr'), tuple(s['params']), s['ret'], s.get('from')) + ((s['virtual'],) if s.get('virtual') else ())


def simp(e, W):
    """One step of simplification, the operands done."""
    op = e[0]
    if op == 'cv' or op in ('sx', 'zx'):
        return conv(e[2], e[1]) if op == 'cv' and e[2][1] != 'q' and e[1] != 'q' else conv(e[2], e[1]) if op != 'cv' else e
    if op == 'cmp':
        a, b = e[3], e[4]
        if a[1] in ('u64', 'i64') and b[1] in ('u64', 'i64'):
            x, y = W.as32(a), W.as32(b)
            if x and y:
                t = 'i32' if a[1] == 'i64' or e[2] in ('==', '!=') else 'u32'
                return simp(compare(e[2], conv(x, t), conv(y, t)), W)
        if b[0] == 'k' and b[2] == 0 and a[1] in ('u64', 'u32'):
            if e[2] == '>':
                return simp(compare('!=', a, b), W)
        if e[2] in ('==', '!=') and a[1] == 'u32' and a[0] == 'cv' and a[2][1] == 'i32':
            return compare(e[2], a[2], conv(b, 'i32'))
        return compare(e[2], a, b)
    if op in ('+', '-', '*', '&', '|', '^', '<<', '>>', '/', '%'):
        a, b = e[2], e[3]
        if e[1] in ('u64', 'i64') and op == '>>' and b[0] == 'k' and a[0] in ('<<', 'cv'):
            x = a[2] if a[0] == 'cv' else a
            if x[0] == '<<' and x[3][0] == 'k':
                n, m = x[3][2], b[2]
                if n == 32 and m >= 32:
                    t = 'i32' if e[1] == 'i64' else 'u32'
                    return conv(arith('>>', conv(x[2], t), k('i32', m - 32)), e[1])
                if n == m and n in (48, 56):
                    return conv(conv(x[2], ('i' if e[1] == 'i64' else 'u') + str(64 - n)), e[1])
        if e[1] in ('u64', 'i64') and op in ('&', '|', '^'):
            x = W.as32((op, e[1], a, b))
            if x:
                return conv(x, e[1])
        if e[1] in ('i32', 'u32') and op in ('+', '-', '*', '&', '|', '^', '<<'):
            # the sign says nothing here: int, unless unsigned is what the operands are
            strip = lambda x: x[2] if x[0] == 'cv' and SIZE.get(x[2][1], 16) == 4 and x[2][1] in ('i32', 'u32') else x
            a2, b2 = strip(a), strip(b) if op != '<<' else b
            if op == '<<' or a2[1] != b2[1]:
                a2, b2 = conv(a2, 'i32'), conv(b2, 'i32')
            if a2[1] != 'f32':
                return conv(arith(op, a2, b2), e[1])
        r = arith(op, a, b)
        return r if r[1] == e[1] else conv(r, e[1])
    if op == '?':
        c, a, b = e[2], e[3], e[4]
        if c[0] == 'k':
            return a if c[2] else b
        if a[0] == 'k' and b[0] == 'k' and (a[2], b[2]) == (1, 0):
            return conv(c, e[1])
        if a[0] == 'k' and b[0] == 'k' and (a[2], b[2]) == (0, 1):
            return conv(negate(c), e[1])
        return e
    if op == '!':
        return negate(e[2])
    if op in ('&&', '||'):
        a, b = e[2], e[3]
        if a[0] == 'k':
            return b if bool(a[2]) == (op == '&&') else a
        return e
    return e
