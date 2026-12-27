"""An object copied word by word (or by quads) in a loop: one copyBlock(to, from, bytes, bytes a turn) (game.h)."""
from flow import exprs, has_mem, locs
from layout import SIZE


def count(ss, n):
    """How often each variable is named, set or read."""
    def e(x):
        for l in locs_all(x):
            n[l] = n.get(l, 0) + 1
    for s in ss:
        if s[0] == 's':
            if s[1][0] == 'set':
                n[s[1][1]] = n.get(s[1][1], 0) + 1
            if s[1][0] == 'call' and s[1][4]:
                n[s[1][4]] = n.get(s[1][4], 0) + 1
            for x in exprs(s[1]) if s[1][0] != 'eval' else [s[1][1]]:
                e(x)
        else:
            for x in s[1:]:
                parts(x, n, e)
    return n


def parts(x, n, e):
    if type(x) is list:
        if x and type(x[0]) is tuple and x[0] and x[0][0] in ('s', 'if', 'do', 'while', 'for', 'switch', 'ret', 'goto', 'label', 'break', 'continue', 'loop'):
            count(x, n)
        else:
            for y in x:
                parts(y, n, e)
    elif type(x) is tuple and x:
        if x[0] == 's':
            count([x], n)
        elif type(x[0]) is str and len(x) > 1:
            e(x)
        else:
            for y in x:
                parts(y, n, e)


def locs_all(x):
    out = []

    def go(y):
        if type(y) is tuple:
            if len(y) == 3 and y[0] == 'loc':
                out.append(y[2])
            else:
                for z in y:
                    go(z)
    go(x)
    return out


def plain(e):
    while e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1]) == 4:
        e = e[2]
    return e


def place(l):
    """(variable, offset) of a word at a variable's address."""
    if l[2][0] != 'at' or l[3] or l[2][1] not in SIZE:
        return None
    a, off = l[2][2], 0
    while a[0] != 'loc':
        if a[0] == 'cv' and SIZE.get(a[2][1]) == 4:
            a = a[2]
        elif a[0] in ('+', '-') and a[3][0] == 'k':
            off += a[3][2] if a[0] == '+' else -a[3][2]
            a = a[2]
        else:
            return None
    return a[2], off


def step(s):
    """(variable, by how much) of i += 4."""
    if s[0] != 'set':
        return None
    e = s[2]
    while e[0] == 'cv' and SIZE.get(e[1]) == 4 and SIZE.get(e[2][1]) == 4:
        e = e[2]
    if e[0] in ('+', '-') and e[3][0] == 'k':
        x = e[2]
        while x[0] == 'cv' and SIZE.get(x[1]) == 4 and SIZE.get(x[2][1]) == 4:
            x = x[2]
        if x[0] == 'loc' and x[2] == s[1]:
            return s[1], (e[3][2] if e[0] == '+' else -e[3][2])
    return None


def loop(body, c):
    """(to, from, counter, bytes a turn, the values moved) of a loop that only copies."""
    if c[0] != 'turn':
        return None
    t = c[2]
    while t[0] == 'cv':
        t = t[2]
    if t[0] != 'cmp' or t[2] not in ('>', '!=') or t[4][0] != 'k' or t[4][2] != 0:
        return None
    n = t[3]
    while n[0] == 'cv':
        n = n[2]
    if n[0] != 'loc' or len(body) < 4 or any(s[0] != 's' for s in body):
        return None
    moved, reads, writes, held = {}, {}, {}, {}
    for _, s in body:
        d = step(s)
        if d:
            moved[d[0]] = moved.get(d[0], 0) + d[1]
        elif s[0] == 'set' and plain(s[2])[0] == 'mem':
            p = place(plain(s[2])[2])
            if not p or s[1] in held or writes:
                return None
            held[s[1]] = (p[0], p[1] + moved.get(p[0], 0), plain(s[2])[1])
        elif s[0] == 'store' and plain(s[2])[0] == 'loc' and plain(s[2])[2] in held:
            p = place(s[1])
            v = held[plain(s[2])[2]]
            if not p or SIZE[s[1][1]] != SIZE[v[2]] or p[1] + moved.get(p[0], 0) != v[1] or v[1] in writes:
                return None
            writes[v[1]] = (p[0], v[0], SIZE[v[2]])
        else:
            return None
    to, of = {w[0] for w in writes.values()}, {w[1] for w in writes.values()}
    if len(to) != 1 or len(of) != 1 or len(writes) != len(held):
        return None
    to, of, z = to.pop(), of.pop(), {w[2] for w in writes.values()}
    n, z = n[2], z.pop() if len(z) == 1 else 0
    b = z * len(writes)
    if z not in (4, 16) or b > 64 or set(moved) != {to, of, n} or len({to, of, n}) != 3 or moved[n] != -1 or moved[to] != b or moved[of] != b or \
            set(writes) != set(range(0, b, z)):
        return None
    return to, of, n, b, set(held)


def copies(body):
    uses = count(body, {})
    done, last = [0], {}

    def walk(ss):
        out = []
        for s in ss:
            if s[0] == 'do':
                got = loop(s[1], s[2])
                if got:
                    r = made(out, s, got)
                    if r:
                        out = r
                        done[0] += 1
                        continue
            out.append(tuple(into(x) for x in s))
        return together(out)

    def into(x):
        if type(x) is list:
            if x and type(x[0]) is tuple and x[0] and type(x[0][0]) is str:
                return walk(x)
            return [into(y) for y in x]
        if type(x) is tuple and x and type(x[0]) in (list, tuple) and any(type(y) is list for y in x):
            return tuple(into(y) for y in x)
        return x

    def made(out, s, got):
        to, of, n, b, held = got
        inside = count([s], {})
        find, run, i = {}, [], len(out)
        while i and len(find) < 3:
            q = out[i - 1]
            if q[0] != 's' or q[1][0] != 'set':
                break
            v, e = q[1][1], q[1][2]
            if v in (to, of, n) and v not in find:
                if set(locs(e)) & {x[1][1] for x in out[i:]}:
                    return None
                find[v] = e
            elif has_mem(e) and any(x[0] == 'callx' for x in flat(e)):
                break
            i -= 1
        if len(find) < 3 or find[n][0] != 'k' or find[n][2] < 1:
            return None
        if uses.get(n, 0) != inside.get(n, 0) + 1 or any(uses[v] != inside[v] for v in held):
            return None
        for v in (to, of):
            if uses.get(v, 0) != inside.get(v, 0) + 1:  # read after the loop too: where it ends then
                x = plain(find[v])
                if x[0] not in ('k', 'sp') or setters(body, v) != 2:
                    return None
                last[v] = (x[0], 'u32', x[2] + find[n][2] * b)
        keep = out[:i] + [x for x in out[i:] if x[1][1] not in find]
        return keep + [('s', ('do', f'copy:{b}', (find[to], find[of], ('k', 'i32', find[n][2] * b))))]

    def together(out):
        """Constants moved to the frame, by whatever registers: one copyBytes()."""
        res, i = [], 0
        while i < len(out):
            j, held, moves = i, {}, []
            while j < len(out) and out[j][0] == 's':
                s = out[j][1]
                if s[0] == 'set' and plain(s[2])[0] == 'mem' and uses.get(s[1]) == 2 and constant(plain(s[2])[2]) is not None:
                    held[s[1]] = (constant(plain(s[2])[2]), SIZE[plain(s[2])[1]], j)
                elif s[0] == 'store' and stack(s[1]) is not None:
                    v, z = plain(s[2]), SIZE[s[1][1]]
                    if v[0] == 'mem' and constant(v[2]) is not None and SIZE[v[1]] == z:
                        moves.append((stack(s[1]), constant(v[2]), z, j, None))
                    elif v[0] == 'loc' and v[2] in held and held[v[2]][1] == z:
                        moves.append((stack(s[1]), held[v[2]][0], z, j, held.pop(v[2])[2]))
                    else:
                        break
                else:
                    break
                j += 1
            runs = []
            for m in sorted(moves):
                if runs and runs[-1][0] + runs[-1][2] == m[0] and runs[-1][1] + runs[-1][2] == m[1]:
                    runs[-1][2] += m[2]
                    runs[-1][3] += [m[3], m[4]]
                else:
                    runs.append([m[0], m[1], m[2], [m[3], m[4]]])
            apart = all(a[0] + a[2] <= b[0] for a, b in zip(runs, runs[1:]))
            def tail(r):
                p = res[-1] if res else None
                if p and p[0] == 's' and p[1][0] == 'do' and p[1][1].startswith('copy:'):
                    a, b, c = p[1][2]
                    return plain(a)[0] == 'sp' and plain(b)[0] == 'k' and plain(a)[2] + c[2] == r[0] and plain(b)[2] + c[2] == r[1]
            runs = [r for r in runs if apart and (r[2] >= 8 or tail(r))]
            gone = {x for r in runs for x in r[3]}
            res += [out[x] for x in range(i, j) if x not in gone]
            for to, of, n, _ in runs:
                p = res[-1] if res else None
                if p and p[0] == 's' and p[1][0] == 'do' and p[1][1].startswith('copy:') and n < int(p[1][1][5:]):  # what the loop left
                    a, b, c = p[1][2]
                    a, b = plain(a), plain(b)
                    if a[0] == 'sp' and b[0] == 'k' and a[2] + c[2] == to and b[2] + c[2] == of:
                        res[-1] = ('s', ('do', p[1][1], (a, b, ('k', 'i32', c[2] + n))))
                        continue
                res.append(('s', ('do', f'bytes:{n}', (('sp', 'u32', to), ('k', 'u32', of)))))
            if j == i:
                res.append(out[i])
                j = i + 1
            i = j
        return res
    body = walk(body)
    if last:
        body = put(body, last)
        uses = count(body, {})
        body = walk(body)
    return body, done[0]


def put(x, last):
    if type(x) is tuple:
        if len(x) == 3 and x[0] == 'loc' and x[2] in last:
            e = last[x[2]]
            return e if x[1] == e[1] else ('cv', x[1], e)
        return tuple(put(y, last) for y in x)
    return [put(y, last) for y in x] if type(x) is list else x


def setters(x, v):
    if type(x) in (tuple, list):
        if type(x) is tuple and len(x) == 2 and x[0] == 's':
            return int(x[1][0] == 'set' and x[1][1] == v or x[1][0] == 'call' and x[1][4] == v)
        return sum(setters(y, v) for y in x)
    return 0


def where(l):
    """An address of a base and a constant: (base, offset)."""
    if l[2][0] != 'at' or l[3] or l[2][1] not in SIZE:
        return None
    a, off = plain(l[2][2]), 0
    while a[0] in ('+', '-') and a[3][0] == 'k':
        off += a[3][2] if a[0] == '+' else -a[3][2]
        a = plain(a[2])
    return a, off


def constant(l):
    w = where(l)
    return w[0][2] + w[1] if w and w[0][0] == 'k' and 0x240000 <= w[0][2] + w[1] < 0x2b0000 else None


def stack(l):
    w = where(l)
    return w[0][2] + w[1] if w and w[0][0] == 'sp' else None


def flat(e):
    out = []

    def go(y):
        if type(y) is tuple:
            if y and type(y[0]) is str:
                out.append(y)
            for z in y:
                go(z)
    go(e)
    return out
