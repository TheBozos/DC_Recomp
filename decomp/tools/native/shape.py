"""The flow graph as statements: if, loops, switch, and a goto only where the original's flow has no such shape.

The dominator tree gives the order (Ramsey, Beyond Relooper): a block several others jump to comes after its immediate
dominator's, a loop's exits after the loop. Statements: ('s', stmt) ('if', c, a, b) ('loop', head, body) ('switch', e,
[([values] or None, body)]) ('goto', n) ('label', n) ('break',) ('continue',) ('ret', e) ('do', body, c) ('while', c, body)
('for', init, c, step, body).
"""
from cparse import Unsupported
from flow import subs
from lower import conv, negate


def shape(g):
    order = g.order()
    num = {n: i for i, n in enumerate(order)}
    preds = g.preds()
    idom = {g.root: g.root}
    change = True
    while change:
        change = False
        for n in order[1:]:
            new = None
            for p in preds[n]:
                if p in idom:
                    if new is None:
                        new = p
                    else:
                        a, b = p, new
                        while a != b:
                            while num[a] > num[b]:
                                a = idom[a]
                            while num[b] > num[a]:
                                b = idom[b]
                        new = a
            if idom.get(n) != new:
                idom[n] = new
                change = True

    def dom(a, b):
        while num[b] > num[a]:
            b = idom[b]
        return a == b
    loops, forward = {}, {n: 0 for n in order}
    for n in order:
        for m in g.b[n].succ():
            if num[m] <= num[n]:
                if not dom(m, n):
                    raise Unsupported('irreducible flow')
                body = loops.setdefault(m, {m})
                todo = [n]
                while todo:
                    x = todo.pop()
                    if x not in body:
                        body.add(x)
                        todo += preds[x]
            else:
                forward[m] += 1
    inside = {n: [h for h in loops if n in loops[h]] for n in order}
    placed = {n: [] for n in order}  # after the block (or after its loop, ('after', h))
    after = {h: [] for h in loops}
    inline = set()
    for n in order[1:]:
        d = idom[n]
        out = [h for h in inside[d] if n not in loops[h]]
        if out:
            h = min(out, key=lambda h: num[h])
            b = g.b[n]
            if forward[n] == 1 and b.t[0] == 'ret' and len(b.s) <= 3:
                inline.add(n)
            else:
                after[h].append(n)
        elif forward[n] > 1:
            placed[d].append(n)
        else:
            inline.add(n)

    def tree(n):
        """The block, what it dominates after it."""
        if n in loops:
            out = [('loop', n, body(n))]
            for m in sorted(after[n], key=num.get):
                out += [('label', m)] + tree(m)
            return out
        return body(n)

    def jump(m, n):
        if num[m] <= num[n]:
            return [('goto', m, 'back')]
        return tree(m) if m in inline else [('goto', m)]

    def body(n):
        b = g.b[n]
        out = [('s', s) for s in b.s]
        t = b.t
        if t[0] == 'goto':
            out += jump(t[1], n)
        elif t[0] == 'if':
            out.append(('if', t[1], jump(t[2], n), jump(t[3], n)))
        elif t[0] == 'switch':
            by = {}
            for v, m in t[2]:
                if m != t[3]:
                    by.setdefault(m, []).append(v)
            cases = [(vs, jump(m, n)) for m, vs in by.items()]
            out.append(('switch', t[1], cases + [(None, jump(t[3], n))]))
        else:
            out.append(('ret', t[1] if len(t) > 1 else None))
        for m in sorted(placed[n], key=num.get):
            out += [('label', m)] + tree(m)
        return out
    import sys
    sys.setrecursionlimit(20000)
    ss = tidy(tree(g.root))
    for _ in range(200):
        new = tidy(written(ss))
        if new == ss:
            new = tidy(sink(ss, frozenset()))
        if new == ss:
            break
        ss = new
    return over(answers(ss))


def ends(ss):
    """Whether the statements never go on past their end."""
    if not ss:
        return False
    s = ss[-1]
    if s[0] in ('goto', 'ret', 'break', 'continue', 'fall'):
        return True
    if s[0] == 'if':
        return ends(s[2]) and ends(s[3])
    if s[0] == 'loop':
        return not breaks(s[2])
    if s[0] == 'switch':
        return any(v is None for v, _ in s[2]) and all(ends(b) and not breaks(b) for _, b in s[2])
    return False


def breaks(ss):
    for s in ss:
        if s[0] == 'break':
            return True
        if s[0] == 'if' and (breaks(s[2]) or breaks(s[3])):
            return True
    return False


def gotos(ss, out):
    for s in ss:
        if s[0] == 'goto':
            out[s[1]] = out.get(s[1], 0) + 1
        elif s[0] == 'if':
            gotos(s[2], out)
            gotos(s[3], out)
        elif s[0] == 'loop':
            gotos(s[2], out)
        elif s[0] == 'switch':
            for _, b in s[2]:
                gotos(b, out)
        elif s[0] in ('do', 'while', 'for'):
            gotos(s[1] if s[0] == 'do' else s[-1], out)
    return out


def tidy(ss):
    for _ in range(60):
        n = gotos(ss, {})
        new = seq(ss, frozenset(), None, None, None, n)
        if new == ss:
            break
        ss = new
    return ss


def seq(ss, follow, brk, cont, inswitch, n):
    """One pass. follow: the labels the statements' end falls to; brk: those a break goes to; cont: the loop's head."""
    out = []
    i = 0
    ss = list(ss)
    while i < len(ss):
        s = ss[i]
        # the labels right after this statement
        f, j = set(), i + 1
        while j < len(ss) and ss[j][0] == 'label':
            f.add(ss[j][1])
            j += 1
        if j < len(ss) and ss[j][0] == 'goto' and len(ss[j]) == 2 and (f or j == i + 1) and False:
            f.add(ss[j][1])
        nxt = frozenset(f) if j < len(ss) else frozenset(f) | follow
        if s[0] == 'label':
            if n.get(s[1]):
                k = same_tail(out, ss, i, follow)
                if k:
                    del out[-k:]
                out.append(s)
            i += 1
            continue
        if s[0] == 'goto':
            back = len(s) > 2
            if s[1] in nxt and not back or back and s[1] in nxt:
                i += 1
                continue
            if s[1] == cont:
                out.append(('continue',))
            elif brk and s[1] in brk:
                out.append(('break',))
            else:
                out.append(s)
            # what follows a jump up to the next label is dead
            i = j if f else i + 1
            while i < len(ss) and ss[i][0] != 'label' and not f:
                i += 1
            i = i if not f else i
            if f:
                i = i - len(f)
            continue
        if s[0] in ('ret', 'break', 'continue'):
            if s[0] == 'continue' and cont is not None and ('c', cont) in nxt:
                i += 1
                continue
            if s[0] == 'break' and 'b' in nxt:
                i += 1
                continue
            out.append(s)
            i += 1
            while i < len(ss) and ss[i][0] != 'label':
                i += 1
            continue
        if s[0] == 'if':
            c, a, b = s[1], seq(s[2], nxt, brk, cont, inswitch, n), seq(s[3], nxt, brk, cont, inswitch, n)
            rest = i + 1 < len(ss)
            if a == b:
                out += [('s', ('eval', c))] if 'callx' in str(c) else []
                out += a
                i += 1
                continue
            if not a:
                c, a, b = negate(c), b, a
            if a and b:
                if ends(a) and not ends(b) or ends(a) and weight(a) <= weight(b):
                    out.append(('if', c, a, []))
                    out += b
                    i += 1
                    if ends(b):
                        while i < len(ss) and ss[i][0] != 'label':
                            i += 1
                    continue
                if ends(b):
                    out.append(('if', negate(c), b, []))
                    out += a
                    i += 1
                    if ends(a):
                        while i < len(ss) and ss[i][0] != 'label':
                            i += 1
                    continue
            # if (c) goto L; S; L:  ->  if (!c) { S }
            if not b and len(a) == 1 and a[0][0] == 'goto' and len(a[0]) == 2 and rest:
                L = a[0][1]
                for m in range(i + 1, len(ss)):
                    if ss[m] == ('label', L):
                        mid = ss[i + 1:m]
                        out.append(('if', negate(c), seq(mid, frozenset([L]), brk, cont, inswitch, n), []))
                        i = m
                        break
                    if ss[m][0] == 'label' and outer(ss, i + 1, m, ss[m][1], n):
                        break
                else:
                    m = None
                if i == m:
                    continue
            # if (c) { A; goto L; } S; L:  ->  if (c) { A } else { S }
            if not b and rest and ends(a):
                r = skipped(ss, i, a, follow, n)
                if r:
                    m, to = r
                    out.append(('if', c, seq(a, to, brk, cont, inswitch, n), seq(ss[i + 1:m], to, brk, cont, inswitch, n)))
                    i = m
                    continue
            # if (c) A else { if (d) goto L; B } S; L:  ->  S, being short, at the end of A and of B
            if rest:
                m = i + 1
                while m < len(ss) and ss[m][0] != 'label':
                    m += 1
                to = frozenset(x[1] for x in ss[m:] if x[0] == 'label' and all(y[0] == 'label' for y in ss[m:ss.index(x)]))
                if all(x[0] == 'label' for x in ss[m:]):
                    to |= follow
                r = pushed(('if', c, a, b), ss[i + 1:m], to)
                if r:
                    out.append(r)
                    i = m
                    continue
            # if (c) { if (d) S }  ->  if (c && d) S
            if not b and len(a) == 1 and a[0][0] == 'if' and not a[0][3]:
                c, a = ('&&', 'b', c, a[0][1]), a[0][2]
            out.append(('if', c, a, b))
            i += 1
            continue
        if s[0] == 'loop':
            b = seq(s[2], frozenset([s[1], ('c', s[1])]), nxt, s[1], None, n)
            # a loop that never comes round
            out.append(('loop', s[1], b))
            i += 1
            continue
        if s[0] == 'switch':
            cs = []
            for q, (v, b) in enumerate(s[2]):
                b = seq(b, nxt | {'b'}, nxt, cont, True, n)
                cs.append((v, b))
            r = swapped(ss, i, cs, follow)
            if r:
                cs, i = r
                out.append(('switch', s[1], cs))
                continue
            out.append(('switch', s[1], cs))
            i += 1
            continue
        out.append(s)
        i += 1
    return out


def pushed(s, tail, to):
    if weight(tail) > 2 or not tail or any(x[0] not in ('s', 'ret') for x in tail):
        return None
    n = [0]

    def jumps(b):
        return any(x[0] == 'goto' and len(x) == 2 and x[1] in to or x[0] == 'if' and (jumps(x[2]) or jumps(x[3])) for x in b)

    def push(b):
        if b and b[-1][0] == 'if' and (jumps(b[-1][2]) or jumps(b[-1][3])):
            return b[:-1] + [('if', b[-1][1], push(b[-1][2]), push(b[-1][3]))]
        if ends(b):
            return b
        n[0] += 1
        return b + tail
    if not jumps([s]):
        return None
    r = push([s])
    return r[0] if n[0] <= 3 and len(r) == 1 else None


def same_tail(out, ss, i, follow):
    """A; continue; L: A  ->  L: A: how many of the statements before the label at i do what comes after it."""
    m = i + 1
    while m < len(ss) and ss[m][0] != 'label':
        m += 1
    u, to = ss[i + 1:m], frozenset(x[1] for x in ss[m:m + 1])
    if m == len(ss):
        to |= follow
    if not u or len(u) + 1 > len(out) + ends(u):
        return 0
    if ends(u):
        return len(u) if out[-len(u):] == u else 0
    x = out[-1]
    goes = x[0] == 'goto' and len(x) == 2 and x[1] in to or x == ('break',) and 'b' in to or \
        x == ('continue',) and any(type(y) is tuple for y in to)
    return len(u) + 1 if goes and out[-len(u) - 1:-1] == u else 0


def last(ss):
    """The labels the statements' ends jump to."""
    if not ss:
        return set()
    s = ss[-1]
    if s[0] == 'goto' and len(s) == 2:
        return {s[1]}
    return last(s[2]) | last(s[3]) if s[0] == 'if' else set()


def skipped(ss, i, a, follow, n):
    """(where the label is, the labels there) when an if's code, ss[i], ends in a jump over what follows it here."""
    to = last(a)
    if not to:
        return None
    for m in range(i + 1, len(ss)):
        if ss[m][0] == 'label':
            f, j = {ss[m][1]}, m + 1
            while j < len(ss) and ss[j][0] == 'label':
                f.add(ss[j][1])
                j += 1
            if f & to:
                return (m, frozenset(f) | (follow if j == len(ss) else frozenset())) if m > i + 1 else None
            if outer(ss, i + 1, m, ss[m][1], n):
                return None
    return (len(ss), follow) if follow & to else None


def swapped(ss, i, cs, follow):
    """switch (x) { case 1: A; break; case 2: B; goto L; } T; return; L:  ->  the short way out where its break was."""
    m = i + 1
    while m < len(ss) and ss[m][0] != 'label':
        m += 1
    t, to = ss[i + 1:m], set()
    while m < len(ss) and ss[m][0] == 'label':
        to.add(ss[m][1])
        m += 1
    if m == len(ss):
        to |= follow
    if not t or not to or loose(t) and t != [('break',)]:
        return None
    if not any(v is None for v, _ in cs):
        cs = cs + [(None, [])]
    default = next(b for v, b in cs if v is None)
    if not any(b and b[-1] == ('fall',) for _, b in cs):
        cs = [(v, b) for v, b in cs if v is None or b != default]
    n = [0, 0]  # the ways out, the jumps

    def inner(b):  # a switch at the statements' end: its breaks go where theirs do
        return bool(b) and (b[-1][0] == 'switch' or b[-1][0] == 'if' and (inner(b[-1][2]) or inner(b[-1][3])))

    def out():
        n[0] += 1
        return t + ([] if ends(t) else [('break',)])

    def put(b):
        r = []
        for x in b:
            if x[0] == 'break':
                r += out()
            elif x[0] == 'goto' and x[1] in to and len(x) == 2:
                n[1] += 1
                r.append(('break',))
            else:
                r.append(('if', x[1], put(x[2]), put(x[3])) if x[0] == 'if' else x)
        return r

    def fill(b):
        if inner(b):
            x = b[-1]
            if x[0] == 'if':
                return put(b[:-1]) + [('if', x[1], fill(x[2]), fill(x[3]))]
            vs = x[2] if any(v is None for v, _ in x[2]) else x[2] + [(None, [])]
            return put(b[:-1]) + [('switch', x[1], [(v, fill(c)) for v, c in vs])]
        return put(b) + ([] if ends(b) else out())
    new = [(v, fill(b)) for v, b in cs]
    if n[0] == 2 and n[1] and weight(t) > 1:  # case 3: A; break; case 2: break; } T; L:  ->  case 3: A (falls through) case 2: T
        bare = [i for i, (v, b) in enumerate(cs) if b in ([], [('break',)])]
        more = [i for i, (v, b) in enumerate(cs) if i not in bare and not ends(b) and not inner(b) and not breaks(b)]
        if len(bare) == 1 and len(more) == 1 and cs[more[0]][0] is not None:
            x, y = more[0], bare[0]
            return [new[i] for i in range(len(cs)) if i not in (x, y)] + [(cs[x][0], put(cs[x][1]) + [('fall',)]), new[y]], i + 1 + len(t)
    if not n[1] or not (n[0] == 1 or len(t) == 1 and n[0] <= max(2 * n[1], 3) or weight(t) <= 3 and n[0] <= min(3, n[1])):
        return None
    return new, i + 1 + len(t)


def level(ss, kind):
    """The statements of a kind in a loop's body, at its own level."""
    out = []
    for s in ss:
        if s[0] == kind:
            out.append(s)
        elif s[0] == 'if':
            out += level(s[2], kind) + level(s[3], kind)
    return out


def loose(ss):
    """Whether a break or a continue here belongs to something around the statements."""
    return any(s[0] in ('break', 'continue') or s[0] == 'if' and (loose(s[2]) or loose(s[3])) or
               s[0] == 'switch' and any(has(b, 'continue') for _, b in s[2]) for s in ss)


def sink(ss, follow):
    """A search: what follows a loop's one break, up to where the loop's other way out goes, moved before the break.

    for (;;) { if (a) goto L; if (b) break; } S; L:  ->  for (;;) { if (a) break; if (b) { S; break; } } L:"""
    ss, i, out = list(ss), 0, []
    while i < len(ss):
        s = ss[i]
        m = i + 1
        while m < len(ss) and ss[m][0] == 'label':
            m += 1
        after = frozenset(x[1] for x in ss[i + 1:m]) | (follow if m == len(ss) else frozenset())
        if s[0] == 'if':
            s = ('if', s[1], sink(s[2], after), sink(s[3], after))
        elif s[0] == 'switch':
            s = ('switch', s[1], [(v, sink(b, after)) for v, b in s[2]])
        elif s[0] == 'loop':
            s = ('loop', s[1], sink(s[2], frozenset()))
            m = i + 1
            while m < len(ss) and ss[m][0] != 'label':
                m += 1
            rest, to = ss[i + 1:m], set()
            while m < len(ss) and ss[m][0] == 'label':
                to.add(ss[m][1])
                m += 1
            to |= follow if m == len(ss) else set()
            bs, gs = level(s[2], 'break'), [x for x in level(s[2], 'goto') if x[1] in to and len(x) == 2]
            w = weight(rest)
            if rest and gs and not loose(rest) and (len(bs) == 1 and w <= 16 or len(bs) == 2 and w <= 2):
                last = [] if ends(rest) else [('goto', gs[0][1])]

                def put(b):
                    r = []
                    for x in b:
                        if x[0] == 'break':
                            r += rest + last
                        else:
                            r.append(('if', x[1], put(x[2]), put(x[3])) if x[0] == 'if' else x)
                    return r
                s = ('loop', s[1], put(s[2]))
                i += len(rest)
        out.append(s)
        i += 1
    return out


def written(ss):
    """A jump's code written in its place: a short way out (a few values, a return), or code nothing else comes to."""
    n, what, gone = gotos(ss, {}), {}, set()

    def find(ss):
        for i, s in enumerate(ss):
            if s[0] == 'label' and n.get(s[1]):
                t = [x for x in ss[i + 1:] if x[0] != 'label']
                k = next((j for j, x in enumerate(t) if x[0] == 'ret'), None)
                if k is not None and k <= 2 and all(x[0] == 's' for x in t[:k]):
                    what[s[1]] = t[:k + 1]
                elif n[s[1]] == 1 and i and ends(ss[:i]):
                    m = i + 1
                    while m < len(ss) and ss[m][0] != 'label':
                        m += 1
                    t = ss[i + 1:m]
                    if t and ends(t) and not loose(t) and weight(t) <= 24 and not gotos(t, {}).get(s[1]):
                        what[s[1]] = t
                if s[1] in what and i and ends(ss[:i]):
                    gone.add(s[1])
            elif s[0] == 'if':
                find(s[2])
                find(s[3])
            elif s[0] == 'loop':
                find(s[2])
            elif s[0] == 'switch':
                for _, b in s[2]:
                    find(b)
    find(ss)
    if not what:
        return ss
    L = next((x for x in what if len(what[x]) <= 3 and all(y[0] in ('s', 'ret') for y in what[x])), None) or next(iter(what))
    t = what[L]  # one at a time: one's code may hold another's jump

    def put(ss):
        out, i = [], 0
        while i < len(ss):
            s = ss[i]
            if s[0] == 'goto' and s[1] == L:
                out += t
            elif s[0] == 'label' and s[1] == L:
                if L in gone:
                    while i + 1 < len(ss) and ss[i + 1][0] != 'label':
                        i += 1
            elif s[0] == 'if':
                out.append(('if', s[1], put(s[2]), put(s[3])))
            elif s[0] == 'loop':
                out.append(('loop', s[1], put(s[2])))
            elif s[0] == 'switch':
                out.append(('switch', s[1], [(v, put(b)) for v, b in s[2]]))
            else:
                out.append(s)
            i += 1
        return out
    return put(ss)


def over(ss):
    """for (;;) { if (a) return e; ... } with no other way on past it  ->  for (;;) { if (a) break; ... } return e;"""
    out = []
    for i, s in enumerate(ss):
        if s[0] == 'if':
            s = ('if', s[1], over(s[2]), over(s[3]))
        elif s[0] == 'switch':
            s = ('switch', s[1], [(v, over(b)) for v, b in s[2]])
        elif s[0] == 'loop':
            b = over(s[2])
            if b and b[0][0] == 'if' and not b[0][3] and len(b[0][2]) == 1 and b[0][2][0][0] == 'ret' and not breaks(b) and \
                    (i + 1 == len(ss) or ss[i + 1][0] == 'label') and TURN in b:
                out += [('loop', s[1], [('if', b[0][1], [('break',)], [])] + b[1:]), b[0][2][0]]
                continue
            s = ('loop', s[1], b)
        out.append(s)
    return out


def answers(ss):
    """x = e; return x;  ->  return e;"""
    out = []
    for s in ss:
        if s[0] == 'if':
            s = ('if', s[1], answers(s[2]), answers(s[3]))
        elif s[0] == 'loop':
            s = ('loop', s[1], answers(s[2]))
        elif s[0] == 'switch':
            s = ('switch', s[1], [(v, answers(b)) for v, b in s[2]])
        elif s[0] == 'ret' and s[1] is not None and out and out[-1][0] == 's' and out[-1][1][0] == 'set' and str_locs(s[1]) == [out[-1][1][1]]:
            w, e = out.pop()[1][1:3]
            f = lambda x: conv(e, x[1]) if x[0] == 'loc' and x[2] == w else subs(x, f)
            s = ('ret', f(s[1]))
        out.append(s)
    return out


def outer(ss, i, m, L, n):
    """Whether the label L (at m) is jumped to from outside the statements i..m."""
    return n.get(L, 0) > gotos(ss[i:m], {}).get(L, 0)


def weight(ss):
    w = 0
    for s in ss:
        w += 1
        if s[0] == 'if':
            w += weight(s[2]) + weight(s[3])
        elif s[0] == 'loop':
            w += weight(s[2])
        elif s[0] == 'switch':
            w += sum(weight(b) for _, b in s[2])
    return w


def has(ss, kind):
    for s in ss:
        if s[0] == kind:
            return True
        if s[0] == 'if' and (has(s[2], kind) or has(s[3], kind)):
            return True
        if s[0] == 'switch' and any(has(b, kind) for _, b in s[2]):
            return True
        if s[0] == 'break' and kind == 'break':
            return True
    return False


TURN = ('s', ('turn',))


def asked_again(ss):
    """for (;;) { if (c) goto L; ... break; ... }  ->  for (;;) { if (c) break; ... } if (c) goto L;  where c is as it was at each break."""
    from flow import locs

    def still(c, b):
        t = str(c)
        if "'mem'" in t or "'callx'" in t:
            return False
        ws, m = set(locs(c)), len(b)
        while m and b[m - 1][0] == 's':
            m -= 1
        return not ws & set(sets(b[:m]))

    def sets(b):
        for s in b:
            if s[0] == 's' and s[1][0] == 'set':
                yield s[1][1]
            elif s[0] == 's' and s[1][0] == 'call' and s[1][4]:
                yield s[1][4]
            for x in s[1:] if s[0] != 's' else ():
                if type(x) is list:
                    yield from sets(x) if not x or type(x[0][0]) is str else (w for _, y in x for w in sets(y))
    out = []
    for s in ss:
        if s[0] == 'if':
            s = ('if', s[1], asked_again(s[2]), asked_again(s[3]))
        elif s[0] == 'switch':
            s = ('switch', s[1], [(v, asked_again(b)) for v, b in s[2]])
        elif s[0] == 'loop':
            b = asked_again(s[2])
            a = b[0] if b else None
            if a and a[0] == 'if' and not a[3] and len(a[2]) == 1 and a[2][0][0] == 'goto' and len(a[2][0]) == 2 and breaks(b) and still(a[1], b):
                out.append(('loop', s[1], [('if', a[1], [('break',)], [])] + b[1:]))
                s = ('if', a[1], a[2], [])
            else:
                s = ('loop', s[1], b)
        out.append(s)
    return out


def outer_turns(ss):
    """A jump to an outer loop's next turn: to a label at the end of that loop's body."""
    left = set()

    def see(b):
        for s in b:
            if s[0] == 'goto' and len(s) > 2:
                left.add(s[1])
            elif s[0] == 'if':
                see(s[2])
                see(s[3])
            elif s[0] == 'loop':
                see(s[2])
            elif s[0] == 'switch':
                for _, x in s[2]:
                    see(x)

    def put(b):
        out = []
        for s in b:
            if s[0] == 'if':
                s = ('if', s[1], put(s[2]), put(s[3]))
            elif s[0] == 'loop':
                s = ('loop', s[1], put(s[2]) + ([('label', s[1])] if s[1] in left else []))
            elif s[0] == 'switch':
                s = ('switch', s[1], [(v, put(x)) for v, x in s[2]])
            out.append(s)
        return out
    see(ss)
    return put(ss)


def loops(ss):
    """The loops in their usual forms: do while, while, for."""
    out = []
    for s in ss:
        if s[0] == 'if':
            s = ('if', s[1], loops(s[2]), loops(s[3]))
        elif s[0] == 'switch':
            s = ('switch', s[1], [(v, loops(b)) for v, b in s[2]])
        elif s[0] == 'loop':
            b = [x for x in loops(s[2])]
            notes = lambda l: [x for x in l if x[0] == 's' and x[1][0] == 'note']
            if b and b[-1][0] == 'if' and not b[-1][3] and ends(b[-1][2]) and b[-1][2] != [('break',)] and False:
                pass
            if len(b) >= 2 and b[-1] == TURN and b[-2][0] == 'if' and b[-2][2] == [('break',)] and not b[-2][3] and not has(b[:-2], 'continue'):
                s = ('do', b[:-2], ('turn', 'b', negate(b[-2][1])))
            elif b and b[-1][0] == 'if' and b[-1][2] == [('break',)] and not b[-1][3] and not has(b[:-1], 'continue'):
                s = ('do', b[:-1], negate(b[-1][1]))
            elif len(b) >= 2 and b[0][0] == 'if' and b[0][2] == [('break',)] and not b[0][3] and b[1] == TURN:
                s = ('while', ('turn', 'b', negate(b[0][1])), b[2:])
            elif b and b[0][0] == 'if' and b[0][2] == [('break',)] and not b[0][3]:
                s = ('while', negate(b[0][1]), b[1:])
            elif b and b[-1] == TURN and not has(b[:-1], 'continue'):
                s = ('do', b[:-1], ('turn', 'b', ('k', 'b', 1)))
            else:
                s = ('while', ('k', 'b', 1), b)
            if s[0] == 'while' and s[2] and out:  # i = a; while (i < n) { ...; i++; }
                init = next((x for x in reversed(out) if not (x[0] == 's' and x[1][0] == 'note')), None)
                step = s[2][-1]
                if init and init is out[-1] and init[0] == 's' and init[1][0] == 'set' and step[0] == 's' and step[1][0] == 'set' and \
                        step[1][1] == init[1][1] and not has(s[2], 'continue') and step[1][1] in str_locs(step[1][2]) and step[1][1] in str_locs(s[1]):
                    out.pop()
                    s = ('for', init[1], s[1], step[1], s[2][:-1])
        out.append(s)
    return out


def str_locs(e):
    from flow import locs
    return locs(e)
