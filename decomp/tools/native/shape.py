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
    if s[0] in ('goto', 'ret', 'break', 'continue'):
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
            out.append(('switch', s[1], cs))
            i += 1
            continue
        out.append(s)
        i += 1
    return out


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
