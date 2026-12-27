"""One value tested against constant after constant: a switch.

The compiler tests a switch's values one by one or by halves (x < 5, then x == 3), and the flow comes back as a ladder of
ifs. Every way through the ladder to no case must lead to the same code: the default."""
from copies import count
from layout import SIZE
from shape import breaks, ends

LOW, HIGH = -1 << 31, (1 << 31) - 1


def bare(e):
    while e[0] == 'cv' and e[1] in ('i32', 'u32') and e[2][1] in ('i32', 'u32'):
        e = e[2]
    return e


def signed(v):
    return ((v & 0xffffffff) ^ 0x80000000) - 0x80000000


def test(c):
    """(value, op, constant) of a comparison with a constant."""
    if c[0] == 'cmp' and c[4][0] == 'k' and len(c[4]) == 3 and c[3][1] in ('i32', 'u32') and type(c[4][2]) is int:
        x = bare(c[3])
        if x[0] == 'loc' and (c[2] in ('==', '!=') or c[3][1] == 'i32'):
            return x[2], c[2], signed(c[4][2])
    return None


def values(c, op):
    """(value, [constants]) of v == a || v == b (or v != a && v != b)."""
    if c[0] == ('||' if op == '==' else '&&'):
        a, b = values(c[2], op), values(c[3], op)
        return (a[0], a[1] + b[1]) if a and b and a[0] == b[0] else None
    t = test(c)
    return (t[0], [t[2]]) if t and t[1] == op else None


def tested(c):
    t = test(c) or values(c, '==') or values(c, '!=')
    return t[0] if t else None


def gather(ss, v, lo, hi, cases, other):
    """The ladder's cases [(values, body)] and what each way past them does."""
    if lo == hi:
        cases.append(([lo], ss))
        return
    if len(ss) > 1 and ss[0][0] == 'if' and not ss[0][3] and ends(ss[0][2]) and tested(ss[0][1]) == v and all(x[0] != 'label' for x in ss):
        ss = [ss[0][:3] + (ss[1:],)]
    if len(ss) == 1 and ss[0][0] == 'if':
        _, c, a, b = ss[0]
        for op, yes, no in (('==', a, b), ('!=', b, a)):
            t = values(c, op)
            if t and t[0] == v:
                new = [x for x in dict.fromkeys(t[1]) if lo <= x <= hi and not any(x in y for y, _ in cases)]
                if new:
                    cases.append((new, yes))
                gather(no, v, lo, hi, cases, other)
                return
        t = test(c)
        if t and t[0] == v:
            op, k = t[1:]
            if op in ('>', '<='):
                k += 1
            if op in ('>', '>='):
                a, b = b, a
            if lo < k <= hi:  # a: below k
                gather(a, v, lo, k - 1, cases, other)
                gather(b, v, k, hi, cases, other)
            else:
                gather(a if k > hi else b, v, lo, hi, cases, other)
            return
    other.append(ss)


def ladder(s):
    """An if as a switch, or None."""
    v = tested(s[1])
    if v is None:
        return None
    cases, other = [], []
    gather([s], v, LOW, HIGH, cases, other)
    if len(cases) < 3 or any(x != other[0] for x in other[1:]):
        return None
    default = other[0] if other else []
    return made(v, s, cases, default)


def made(v, s, cases, default):
    same = {}
    for vs, b in cases:  # values that do the same thing
        if b == default:
            continue
        for k in same.values():
            if k[1] == b:
                k[0].extend(vs)
                break
        else:
            same[vs[0]] = (list(vs), b)
    cases = sorted(((sorted(vs), b) for vs, b in same.values()), key=lambda x: x[0][0])
    if len(cases) < 3 or any(breaks(b) for _, b in cases) or breaks(default):
        return None
    return ('switch', ('loc', 'i32', v), cases + ([(None, default)] if default else []))


def falling(ss, i):
    """if (v != 4) { if (v != 2) { R; goto L; } A } B; L:  ->  switch (v) { ... case 2: A (falls through) case 4: B }"""
    t = values(ss[i][1], '!=')
    m = i + 1
    while m < len(ss) and ss[m][0] != 'label':
        m += 1
    if not t or ss[i][3] or ends(ss[i][2]) or m == i + 1:
        return None
    v, rows, x = t[0], [(t[1], ss[i + 1:m])], ss[i][2]
    while True:
        if not x or x[0][0] != 'if' or x[0][3] or any(y[0] == 'label' for y in x):
            return None
        t = values(x[0][1], '!=')
        if not t or t[0] != v or len(x) < 2:
            return None
        rows.insert(0, (t[1], x[1:]))
        x = x[0][2]
        if ends(x):
            break
    seen = [k for ks, _ in rows for k in ks]
    if len(set(seen)) != len(seen):
        return None
    cases, other = [], []
    gather(x, v, LOW, HIGH, cases, other)
    if any(y != other[0] for y in other[1:]):
        return None
    default = other[0] if other else []
    cases = sorted(((sorted(set(ks) - set(seen)), b) for ks, b in cases if b != default and set(ks) - set(seen)), key=lambda c: c[0][0])
    if any(breaks(b) for _, b in cases + rows) or breaks(default):
        return None
    rows = [(ks, b + [('fall',)] if n + 1 < len(rows) else b) for n, (ks, b) in enumerate(rows)]
    return ('switch', ('loc', 'i32', v), cases + rows + ([(None, default)] if default else [])), m - i


def cases(body):
    def each(ss):
        out, i = [], 0
        while i < len(ss):
            s = ss[i]
            if s[0] == 'if':
                r = ladder(s)
                n = 1
                if r is None:
                    r, n = falling(ss, i) or (None, 1)
                if r is None:  # if (v == 1) { ... return; } if (v == 2) { ... return; } ...
                    r, n = row(ss, i)
                if r:
                    s = r
                    i += n - 1
            if s[0] == 'if':
                s = ('if', s[1], each(s[2]), each(s[3]))
            elif s[0] == 'switch':
                s = ('switch', s[1], [(v, each(b)) for v, b in s[2]])
            elif s[0] == 'loop':
                s = ('loop', s[1], each(s[2]))
            elif s[0] == 'do':
                s = ('do', each(s[1]), s[2])
            elif s[0] in ('while', 'for'):
                s = s[:-1] + (each(s[-1]),)
            out.append(s)
            i += 1
        return out

    def row(ss, i):
        v, got, j = tested(ss[i][1]), [], i
        if v is None:
            return None, 1
        while j < len(ss) and ss[j][0] == 'if' and not ss[j][3]:
            t = values(ss[j][1], '==')
            if not t or t[0] != v:
                break
            new = [x for x in dict.fromkeys(t[1]) if not any(x in y for y, _ in got)]
            if len(new) != len(t[1]):
                return None, 1
            got.append((new, ss[j][2]))
            j += 1
            if not ends(ss[j - 1][2]):
                break
        if len(got) < 3:
            return None, 1
        return made(v, ss[i], got, []), j - i

    body = each(body)
    n = count(body, {})

    def inline(ss):
        """x = e; switch (x)  ->  switch (e), when nothing else reads x."""
        out = []
        for s in ss:
            if s[0] == 'if':
                s = ('if', s[1], inline(s[2]), inline(s[3]))
            elif s[0] == 'switch':
                s = ('switch', s[1], [(v, inline(b)) for v, b in s[2]])
                w = s[1]
                if w[0] == 'loc' and n.get(w[2]) == 2 and out and out[-1][0] == 's' and out[-1][1][0] == 'set' and out[-1][1][1] == w[2] and \
                        SIZE.get(out[-1][1][2][1]) == 4 and out[-1][1][2][1] != 'f32':
                    e = out.pop()[1][2]
                    s = ('switch', e[2] if e[0] == 'cv' and e[2][1] in ('i8', 'u8', 'i16', 'u16', 'i32') else e, s[2])
            elif s[0] == 'loop':
                s = ('loop', s[1], inline(s[2]))
            elif s[0] == 'do':
                s = ('do', inline(s[1]), s[2])
            elif s[0] in ('while', 'for'):
                s = s[:-1] + (inline(s[-1]),)
            out.append(s)
        return out
    return inline(body)
