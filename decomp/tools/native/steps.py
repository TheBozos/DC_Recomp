"""A pointer the text walks by copies: q = p; p = q + 8; f(q);  and a copy nothing tells from what it copies.

The original keeps the old value in a register while it works out the next: f(p++) in its source. The steps come out one
after the other (q = p; r = q + 8; f(q); p = r + 8; f(r);), each with a variable of its own; here they are p's again, for
emit.py to write as p++."""
from copies import count, plain
from flow import exprs, locs, remap, subs


def written(ss, out):
    """The variables the statements set."""
    for s in ss:
        if s[0] == 's':
            if s[1][0] == 'set':
                out.append(s[1][1])
            elif s[1][0] == 'call' and s[1][4]:
                out.append(s[1][4])
        elif s[0] == 'for':
            written([('s', s[1]), ('s', s[3])] + s[4], out)
        else:
            for x in s[1:]:
                if type(x) is list:
                    if x and type(x[0]) is tuple and x[0] and type(x[0][0]) is str:
                        written(x, out)
                    else:
                        for y in x:  # a switch's cases
                            written(y[1], out)
    return out


def named(s, w, e):
    """A statement with the variable w replaced by e, wherever it is read."""
    f = lambda x: e if x[0] == 'loc' and x[2] == w else subs(x, f)
    if s[0] == 's':
        return ('s', ('eval', f(s[1][1])) if s[1][0] == 'eval' else remap(s[1], f))
    if s[0] == 'for':
        return ('for', remap(s[1], f), f(s[2]), remap(s[3], f), [named(x, w, e) for x in s[4]])
    out = [s[0]]
    for x in s[1:]:
        if type(x) is list:
            out.append([named(y, w, e) for y in x] if not x or type(x[0][0]) is str else [(v, [named(y, w, e) for y in b]) for v, b in x])
        elif type(x) is tuple and x and type(x[0]) is str and s[0] not in ('goto', 'label'):
            out.append(f(x))
        else:
            out.append(x)
    return tuple(out)


def locs_of(l):
    from copies import locs_all
    return locs_all(l)


def masked(s):
    """(a || b) & 255 is a || b."""
    def f(e):
        e = subs(e, f)
        if e[0] == '&' and e[3][0] == 'k' and e[3][2] & 1:
            x = e[2]
            while x[0] == 'cv':
                x = x[2]
            if x[1] == 'b':
                return ('cv', e[1], x)
        return e
    return ('s', remap(s[1], f))


def steps(body, vt, params):
    n, sets = count(body, {}), {}
    for w in written(body, []):
        sets[w] = sets.get(w, 0) + 1

    def copy(s):
        """(t, w) of t = w."""
        if s[0] == 's' and s[1][0] == 'set':
            x = plain(s[1][2])
            if x[0] == 'loc' and vt.get(s[1][1]) == vt.get(x[2]) == 'i32' and sets.get(s[1][1]) == 1 and s[1][1] not in params and s[1][1] != x[2]:
                return s[1][1], x[2]
        return None

    def step(s):
        """(r, t, by) of r = t + by."""
        if s[0] == 's' and s[1][0] == 'set':
            x = plain(s[1][2])
            if x[0] == '+' and x[3][0] == 'k' and plain(x[2])[0] == 'loc' and x[3][2] > 0:
                return s[1][1], plain(x[2])[2], x[3][2]
        return None

    def chain(ss, i, t, w):
        """The steps from t = w up to w = the last of them, as w's own."""
        out, j, by = [], i, None
        while j + 2 < len(ss) + 0:
            r, use = step(ss[j + 1]), ss[j + 2]
            if not r or r[1] != t or by not in (None, r[2]) or n.get(t) != 3 or use[0] != 's' or use[1][0] == 'note':
                return None
            ls = [l for e in (exprs(use[1]) if use[1][0] != 'eval' else [use[1][1]]) for l in locs(e)]
            if ls.count(t) != 1 or w in ls or r[0] in ls or {w, r[0]} & set(written([use], [])):
                return None
            by = r[2]
            loc = ('loc', 'i32', w)
            out += [('s', ('set', t, loc)), ('s', ('set', w, ss[j + 1][1][2])), use]
            if r[0] == w:
                return out, j + 3
            if sets.get(r[0]) != 1 or r[0] in params or vt.get(r[0]) != 'i32':
                return None
            t, j = r[0], j + 2
        return None

    def either(ss, i):
        """v = a; if (!v) v = b;  ->  v = a || b;"""
        s, t = ss[i], ss[i + 1] if i + 1 < len(ss) else ('',)
        if s[0] != 's' or s[1][0] != 'set' or t[0] != 'if' or t[3] or len(t[2]) != 1 or t[2][0][0] != 's' or t[2][0][1][0] != 'set':
            return None
        v, a, b = s[1][1], truth(s[1][2]), truth(t[2][0][1][2])
        c, no = t[1], False
        while True:
            if c[0] == '!':
                c, no = c[2], not no
            elif c[0] == 'cmp' and c[2] in ('==', '!=') and c[4][0] == 'k' and c[4][2] == 0:
                c, no = c[3], no != (c[2] == '==')
            elif c[0] == 'cv':
                c = c[2]
            else:
                break
        if t[2][0][1][1] != v or a is None or b is None or c[0] != 'loc' or c[2] != v or v in locs(b):
            return None
        return ('s', ('set', v, ('cv', s[1][2][1], ('||' if no else '&&', 'b', a, b))))

    def truth(e):
        while e[0] == 'cv' and e[1] in ('i32', 'u32') and e[2][1] in ('i32', 'u32', 'b'):
            e = e[2]
        return e if e[1] == 'b' else None

    def each(ss):
        ss, out, i = list(ss), [], 0
        while i < len(ss):
            s = ss[i]
            r = either(ss, i)
            if r:
                v = r[1][1]
                sets[v] = sets.get(v, 0) - 1
                ss[i:i + 2] = [r]
                rest = ss[i + 1:]
                if rest and rest[0][0] == 's' and rest[0][1][0] in ('store', 'set') and sets[v] == 1 and v not in params and \
                        [w for e in exprs(rest[0][1]) for w in locs(e)].count(v) == 1 and count(rest[1:], {}).get(v, 0) == 0 and \
                        "'callx'" not in str(rest[0]) and not (rest[0][1][0] == 'store' and v in locs_of(rest[0][1][1])):
                    ss[i:i + 2] = [masked(named(rest[0], v, r[1][2]))]
                continue
            c = copy(s)
            if c:
                t, w = c
                r = chain(ss, i, t, w)
                if r:
                    out += r[0]
                    i = r[1]
                    continue
                rest = ss[i + 1:]
                if count(rest, {}).get(t, 0) == n.get(t, 0) - 1 and w not in written(rest, []):
                    ss[i + 1:] = [named(x, t, ('loc', 'i32', w)) for x in rest]
                    i += 1
                    continue
            if s[0] == 'if':
                s = ('if', s[1], each(s[2]), each(s[3]))
            elif s[0] == 'switch':
                s = ('switch', s[1], [(v, each(b)) for v, b in s[2]])
            elif s[0] == 'do':
                s = ('do', each(s[1]), s[2])
            elif s[0] in ('while', 'for'):
                s = s[:-1] + (each(s[-1]),)
            out.append(s)
            i += 1
        return out
    return each(body)
