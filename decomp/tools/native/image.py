"""The build's ELF images (dc.elf and the overlays'; local, never in the repo): the jump tables' words."""
import struct


class Image:
    gp = 0x2A97F0

    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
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
