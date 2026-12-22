"""The build's ELF images (dc.elf and the overlays'; local, never in the repo): the jump tables' words."""
import struct


class Image:
    gp = 0x2A97F0

    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        self.stacked = {}
        off, = struct.unpack_from('<I', d, 28)
        size, n = struct.unpack_from('<HH', d, 42)
        self.seg = [struct.unpack_from('<8I', d, off + i * size) for i in range(n)]

    def word(self, a):
        for s in self.seg:
            if s[2] <= a < s[2] + s[4]:
                return struct.unpack_from('<I', self.d, s[1] + a - s[2])[0]
        return None

    def changes(self, a):
        """(the registers the function at a changes, the functions it calls; None in them: one it computes) from its code."""
        regs, calls = set(), set()
        pc, far, last = a, a, False
        hilo = [('hi',), ('lo',), ('hi1',), ('lo1',)]
        while pc < a + 0x20000:
            w = self.word(pc)
            if w is None:
                calls.add(None)
                break
            op, rs, rt, rd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w & 63
            to = pc + 4 + (((w & 0xffff) ^ 0x8000) - 0x8000) * 4
            done = False
            if op == 0:
                if fn == 8:
                    if rs != 31:
                        calls.add(None)
                    done = pc >= far
                elif fn in (9, 12):
                    calls.add(None)
                elif fn in (0x11, 0x13):
                    regs.update(hilo)
                elif fn not in (13, 15):
                    if 0x18 <= fn <= 0x1b:
                        regs.update(hilo)
                    regs.add(('r', rd))
            elif op == 1 and rt < 0x14 or 4 <= op <= 7 or 0x14 <= op <= 0x17 or op in (0x11, 0x12) and rs == 8:
                if op == 1 and rt >= 0x10:
                    calls.add(to)
                elif to < a:
                    calls.add(to)
                else:
                    far = max(far, to)
                    if op == 4 and rs == rt == 0 and pc >= far:
                        done = True
            elif op == 3:
                calls.add(pc & 0xf0000000 | (w & 0x3ffffff) << 2)
            elif op == 2:
                t = pc & 0xf0000000 | (w & 0x3ffffff) << 2
                if a <= t < pc + 0x4000:
                    far = max(far, t)
                else:
                    calls.add(t)
                done = pc >= far
            elif 8 <= op <= 15 or 0x18 <= op <= 0x1b or op == 0x1e or 0x20 <= op <= 0x27 or op == 0x37:
                regs.add(('r', rt))
            elif op == 0x1c:
                regs.add(('r', rd))
                regs.update(hilo)
            elif op == 0x31:
                regs.add(('f', rt))
            elif op == 0x11:
                if rs in (0, 2):
                    regs.add(('r', rt))
                elif rs == 4:
                    regs.add(('f', rd))
                elif rs in (0x10, 0x14) and fn < 0x30:
                    regs.add(('acc',) if fn in (0x18, 0x19, 0x1a, 0x1e, 0x1f) else ('f', w >> 6 & 31))
            elif op == 0x12 and rs in (1, 2) or op == 0x10 and rs == 0:
                regs.add(('r', rt))
            if last:
                break
            last = done  # and the delay slot
            pc += 4
        else:
            calls.add(None)
        return regs, calls

    def variadic(self, a):
        """Whether the function at a takes any arguments after its own: it begins by keeping all the argument registers."""
        kept, last = set(), None
        for pc in range(a, a + 0x80, 4):
            w = self.word(pc)
            if w is None:
                break
            if w >> 26 in (2, 3):
                last = pc + 4 # its delay slot still counts
            if w >> 26 in (0x1f, 0x2b, 0x3f) and w >> 21 & 31 in (29, 30):
                kept.add(w >> 16 & 31)
            if pc == last:
                break
        return {8, 9, 10, 11} <= kept



    def on_stack(self, a, code):
        """How many of its arguments the function reads in its caller's frame (the ninth on, 8 bytes each)."""
        imm = lambda w: ((w & 0xffff) ^ 0x8000) - 0x8000
        frame = next((-imm(w) for w in (self.word(pc) for pc in sorted(code)[:12]) if w and w >> 16 == 0x27bd and imm(w) < 0), 0)
        n = 0
        for pc in code:
            w = self.word(pc)
            if w >> 26 in (30, 32, 33, 35, 36, 37, 39, 49, 55) and w >> 21 & 31 == 29 and frame <= imm(w) < frame + 0x80:
                n = max(n, (imm(w) - frame) // 8 + 1)
        return n

    def arguments(self, a, known):
        """The argument registers the function at a may read before it sets them, from its code; known(address, tail) ->
        (those a call reads, those it changes), None for one computed. Its jumps through a register end the search."""
        ARGS = frozenset([('r', n) for n in range(4, 12)] + [('f', n) for n in range(12, 20)])
        code, todo = {}, [a]
        inside = lambda t: a <= t < a + 0x20000
        while todo:
            pc = todo.pop()
            if pc in code:
                continue
            w = self.word(pc)
            if w is None:
                continue
            rd, wr, kind, to = decode(w, pc)
            code[pc] = (rd & ARGS, wr & ARGS, kind, to)
            if kind in ('', 'call', 'callr'):
                todo.append(pc + (4 if kind == '' else 8))
            elif kind in ('b', 'bl'):
                todo += [pc + 8] + ([to] if inside(to) else [])
            elif kind == 'j':
                if inside(to) and to < pc + 0x4000:
                    todo.append(to)
            if kind:  # the delay slot
                w = self.word(pc + 4)
                if w is not None and pc + 4 not in code:
                    x = decode(w, pc + 4)
                    code[pc + 4] = (x[0] & ARGS, x[1] & ARGS, '', None)
                    todo.append(pc + 8) if kind in ('b', 'bl', 'call', 'callr') else None
        self.stacked[a] = self.on_stack(a, code)
        live, none = {}, frozenset()
        order = sorted(code, reverse=True)
        change = True
        while change:
            change = False
            for pc in order:
                rd, wr, kind, to = code[pc]
                if kind == '':
                    out = live.get(pc + 4, none)
                else:
                    dr, dw = code[pc + 4][:2] if pc + 4 in code else (none, none)
                    after = live.get(pc + 8, none)
                    slot = lambda l: dr | (l - dw)
                    if kind in ('call', 'callr'):
                        x = known(to, False) if kind == 'call' else None
                        reads, changed = x if x else (none, ARGS)
                        out = slot(reads | (after - changed))
                    elif kind in ('b', 'bl'):
                        out = slot(live.get(to, none) if to in code else (known(to, True) or (none, ARGS))[0])
                        out |= after if kind == 'bl' else slot(after)
                    elif kind == 'j':
                        out = slot(live.get(to, none) if to in code else (known(to, True) or (none, ARGS))[0])
                    else:
                        out = slot(none)
                l = rd | (out - wr)
                if l != live.get(pc, none):
                    live[pc] = l
                    change = True
        return live.get(a, none)


def decode(w, pc):
    """(registers read, registers written, how it goes on, where to) of an instruction."""
    op, rs, rt, rd, sa, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    to = pc + 4 + (((w & 0xffff) ^ 0x8000) - 0x8000) * 4
    r = lambda *n: frozenset(('r', x) for x in n)
    f = lambda *n: frozenset(('f', x) for x in n)
    no = frozenset()
    if op == 0:
        if fn == 8:
            return r(rs), no, 'ret' if rs == 31 else 'jr', None
        if fn == 9:
            return r(rs), no, 'callr', None
        return r(rs, rt), r(rd), '', None
    if op == 1:
        return r(rs), no, ('call' if rt >= 0x10 else 'bl' if rt & 2 else 'b') if rt < 0x14 else '', to
    if op in (2, 3):
        return no, no, 'j' if op == 2 else 'call', pc & 0xf0000000 | (w & 0x3ffffff) << 2
    if 4 <= op <= 7 or 0x14 <= op <= 0x17:
        if op == 4 and rs == rt == 0:
            return no, no, 'j', to
        return r(rs, rt), no, 'bl' if op >= 0x14 else 'b', to
    if op == 0x1c:
        return r(rs, rt), r(rd), '', None
    if 8 <= op <= 15 or op in (0x18, 0x19, 0x1e, 0x37) or 0x20 <= op <= 0x27 and op not in (0x22, 0x26):
        return r(rs), r(rt), '', None
    if op in (0x1a, 0x1b, 0x22, 0x26):  # half a word or a doubleword, over what was there
        return r(rs), r(rt), '', None
    if op in (0x1f, 0x3f) or 0x28 <= op <= 0x2e:
        return r(rs, rt), no, '', None
    if op == 0x31:
        return r(rs), f(rt), '', None
    if op == 0x39:
        return r(rs) | f(rt), no, '', None
    if op in (0x36, 0x3e):
        return r(rs), no, '', None
    if op == 0x11:
        if rs == 8:
            return no, no, 'bl' if rt & 2 else 'b', to
        if rs in (0, 2):
            return f(rd) if rs == 0 else no, r(rt), '', None
        if rs in (4, 6):
            return r(rt), f(rd) if rs == 4 else no, '', None
        if rs == 0x14:
            return f(rd), f(sa), '', None
        one = fn in (4, 5, 6, 7, 0x24)
        two = f(rd) if one and fn != 4 else f(rt) if fn == 4 else f(rd, rt)
        return two, f(sa) if fn < 0x30 and fn not in (0x18, 0x19, 0x1a, 0x1e, 0x1f) else no, '', None
    if op == 0x12:
        if rs in (1, 2):
            return no, r(rt), '', None
        if rs in (5, 6):
            return r(rt), no, '', None
    if op == 0x10 and rs in (0, 4):
        return (no, r(rt), '', None) if rs == 0 else (r(rt), no, '', None)
    return no, no, '', None
