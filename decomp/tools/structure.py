"""Give the decompiled routines' forward jumps the shape of blocks.

  python decomp/tools/structure.py [--write] [--loops] [--out <dir>] [files...]

A routine written from the generated code keeps its branches as jumps: `if (c) goto L;`, the code that runs when c is
false, then `L:`. That is the same as `if (!c) { ... } L:`: a block does nothing at run time, so the jumps into it
(the resume dispatch's, to the label after a call) and out of it, its returns and its nested blocks run as before; only
a `case` of a switch around it stays out, and braces must pair inside it. Each such jump becomes a block
(the condition turned round: `!=` for `==`, `>=` for `<`...; `!(...)` where it can't be), from the innermost out, and
a label nothing jumps to any more goes. Then a block that ends in a jump past the code after it (`if (c) { ...; goto
E; } B E:`) takes that code as its `else` (`if (c) { ... } else { B } E:`), the same conditions holding for B. A jump
to the line right after it goes, and a label nothing jumps to any more (the resume dispatch's `case`s jump to theirs).
The three repeat until none applies.

The rewrite changes no statement's order or effect: the build's hashes are the proof (tools/verify.sh), as for any
change to the sources.
"""
import glob
import os
import re
import sys

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src')
LABEL = re.compile(r'^\s*([A-Za-z_]\w*):\s*(//.*)?$')
GOTO = re.compile(r'^\s*goto (\w+);\s*(//.*)?$')
IF = re.compile(r'^(\s*)if \((.*)\)\s*(//.*)?$')
NOT_LABELS = {'default', 'public', 'private', 'protected'}
FLIP = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


def top_level(c):
    """The operators at c's top level (outside brackets) and their positions."""
    depth, out, i = 0, [], 0
    while i < len(c):
        ch = c[i]
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        elif depth == 0:
            two = c[i:i + 2]
            if two == '->':
                i += 2
                continue
            if two in ('&&', '||', '==', '!=', '<=', '>=', '<<', '>>'):
                out.append((i, two))
                i += 2
                continue
            if ch in '<>?':
                out.append((i, ch))
        i += 1
    return out


def negate(c):
    c = c.strip()
    ops = top_level(c)
    kinds = [o for _, o in ops]
    if len(ops) == 1 and kinds[0] in FLIP:
        i, o = ops[0]
        return f'{c[:i].rstrip()} {FLIP[o]} {c[i + len(o):].lstrip()}'
    if not ops and c.startswith('!') and not c.startswith('!='):
        inner = c[1:]
        if inner.startswith('(') and inner.endswith(')') and balanced(inner[1:-1]):
            return inner[1:-1]
        return inner
    if not ops and re.fullmatch(r'[\w.\[\]()>-]+', c):
        return f'!{c}' if not c.startswith('(') else f'!{c}'
    return f'!({c})'


def balanced(s):
    d = 0
    for ch in s:
        d += ch in '(['
        d -= ch in ')]'
        if d < 0:
            return False
    return d == 0


def refs(lines):
    out = {}
    for l in lines:
        for m in re.findall(r'\bgoto (\w+);', l.split('//')[0]):
            out[m] = out.get(m, 0) + 1
    return out


def plain(region):
    """Whether these lines can be a block: balanced braces that never close what's outside, no `case` of a switch
    around them. Labels may be inside: a block does nothing at run time, so a jump into it (the resume dispatch's, to
    the label after a call) runs on exactly as before."""
    depth = 0
    for r in region:
        c = r.split('//')[0]
        s = c.strip()
        if depth == 0 and s.startswith(('case ', 'default:')):
            return False
        for ch in c:
            if ch == '{':
                depth += 1
            elif ch == '}':
                depth -= 1
                if depth < 0:
                    return False
    return depth == 0


def alone(lines, i):
    """Whether line i starts a statement of its own (not the body of an `if`, `else` or loop without braces)."""
    for k in range(i - 1, -1, -1):
        s = lines[k].split('//')[0].strip()
        if not s:
            continue
        return s.endswith((';', '{', '}', ':'))
    return True


def indent(region, by='    '):
    return [by + r if r.strip() else r for r in region]


def labels(lines):
    at = {}
    for i, l in enumerate(lines):
        m = LABEL.match(l)
        if m and m.group(1) not in NOT_LABELS:
            at.setdefault(m.group(1), []).append(i)
    return at


def blocks(lines):
    """One pass of `if (c) goto L; A L:` -> `if (!c) { A } L:`, innermost (shortest) first. Returns the count."""
    n = 0
    while True:
        at, rf = labels(lines), refs(lines)
        best = None
        for i in range(len(lines) - 1):
            m = IF.match(lines[i])
            g = GOTO.match(lines[i + 1]) if m and '//' not in lines[i] else None
            if not g or g.group(2) or not lines[i + 1].startswith(m.group(1) + '    ') or \
                    lines[i + 1][len(m.group(1)) + 4] == ' ' or not alone(lines, i):
                continue
            L = g.group(1)
            after = [j for j in at.get(L, []) if j > i + 1]
            if len(at.get(L, [])) != 1 or not after:
                continue
            j = after[0]
            region = lines[i + 2:j]
            if not region or not plain(region):
                continue
            if best is None or j - i < best[1] - best[0]:
                best = (i, j, m, L)
        if best is None:
            return n
        i, j, m, L = best
        ind = m.group(1)
        new = [f'{ind}if ({negate(m.group(2))})', f'{ind}{{'] + indent(lines[i + 2:j]) + [f'{ind}}}']
        lines[i:j] = new
        n += 1
        if rf[L] == 1:
            # nothing else jumps there: the label goes (its line, or a comment on it kept)
            k = i + len(new)
            lm = LABEL.match(lines[k])
            if lm.group(2):
                lines[k] = lines[k][:len(lines[k]) - len(lines[k].lstrip())] + lm.group(2)
            else:
                del lines[k]


def elses(lines):
    """`if (c) { ...; goto E; } B E:` -> `if (c) { ... } else { B } E:`. Returns the count."""
    n = 0
    while True:
        at, rf = labels(lines), refs(lines)
        done = False
        for i in range(len(lines) - 3):
            m = IF.match(lines[i])
            if not m or '//' in lines[i] or lines[i + 1] != m.group(1) + '{' or not alone(lines, i):
                continue
            ind = m.group(1)
            # its closing brace, at its own indentation
            k = next((x for x in range(i + 2, len(lines)) if lines[x] == f'{ind}}}'), None)
            if k is None:
                continue
            g = GOTO.match(lines[k - 1])
            if not g or not plain(lines[i + 2:k]) or lines[k - 1][:len(ind) + 4] != ind + '    ' or \
                    lines[k - 1][len(ind) + 4] == ' ':
                continue
            E = g.group(1)
            after = [x for x in at.get(E, []) if x > k]
            if len(at.get(E, [])) != 1 or not after:
                continue
            e = after[0]
            region = lines[k + 1:e]
            if not region or not plain(region) or \
                    any(r.strip() and not r.startswith(ind) and not LABEL.match(r) for r in region):
                continue
            if lines[k + 1].strip().startswith('else'):
                continue
            lines[k - 1:e] = [f'{ind}}}', f'{ind}else', f'{ind}{{'] + indent(region) + [f'{ind}}}']
            # the old closing brace was replaced above: lines[k-1] was the goto, lines[k] the brace
            n += 1
            if rf[E] == 1:
                x = k - 1 + 3 + len(region) + 1
                lm = LABEL.match(lines[x])
                if lm.group(2):
                    lines[x] = lines[x][:len(lines[x]) - len(lines[x].lstrip())] + lm.group(2)
                else:
                    del lines[x]
            done = True
            break
        if not done:
            return n


def dead(lines):
    """A jump to the line right after it goes, and then a label nothing jumps to (its comment kept). Returns the
    count of jumps."""
    n = 0
    i = 0
    while i < len(lines):
        g = GOTO.match(lines[i])
        if g and not g.group(2) and alone(lines, i):
            j = i + 1
            while j < len(lines) and not lines[j].strip():
                j += 1
            m = LABEL.match(lines[j]) if j < len(lines) else None
            if m and m.group(1) == g.group(1):
                del lines[i]
                n += 1
                continue
        i += 1
    rf = refs(lines)
    i = 0
    while i < len(lines):
        m = LABEL.match(lines[i])
        if m and m.group(1) not in NOT_LABELS and not rf.get(m.group(1)):
            if m.group(2):
                lines[i] = lines[i][:len(lines[i]) - len(lines[i].lstrip())] + m.group(2)
            else:
                del lines[i]
                continue
        i += 1
    return n


def escapes(body):
    """Whether these lines hold a `break` or `continue` of their own (not inside a loop or switch they hold)."""
    stack, prev = [], ''
    for r in body:
        c = r.split('//')[0].strip()
        if not c:
            continue
        if c == '{':
            stack.append(bool(re.match(r'^(for|while|do|switch)\b', prev)))
        elif c.startswith('}'):
            if stack:
                stack.pop()
        elif re.search(r'\b(break|continue);', c) and not any(stack):
            return True
        prev = c
    return False


def loops(lines):
    """A loop the original closes with a back edge after its checkpoint,
        L: body; if (c) { if (call.checkpoint(32, X)) return; goto L; }
    becomes `for (;;) { L: body; if (!c) break; if (call.checkpoint(32, X)) return; }`: the same statements in the same
    order. The body pairs its braces and has no `break`, `continue` or `case` of its own (those of a loop or switch
inside it are theirs); a label something else jumps
    to stays (a jump into the loop runs on in it as before). Returns the count."""
    n = 0
    while True:
        at, rf = labels(lines), refs(lines)
        done = False
        for i in range(len(lines) - 5):
            m = IF.match(lines[i])
            if not m or '//' in lines[i] or not alone(lines, i):
                continue
            ind = m.group(1)
            shape = [ind + '{', ind + '    if (call.checkpoint(32, ', ind + '        return;', ind + '    goto ', ind + '}']
            if not (lines[i + 1] == shape[0] and lines[i + 2].startswith(shape[1]) and lines[i + 2].endswith('))')
                    and lines[i + 3] == shape[2] and lines[i + 4].startswith(shape[3]) and lines[i + 5] == shape[4]):
                continue
            g = GOTO.match(lines[i + 4])
            if not g or g.group(2):
                continue
            L = g.group(1)
            back = [t for t in at.get(L, []) if t < i]
            if len(at.get(L, [])) != 1 or not back:
                continue
            t = back[0]
            if not lines[t].startswith(ind[:-4] if len(ind) >= 4 else '') or LABEL.match(lines[t]).group(2):
                continue
            body = lines[t + 1:i]
            if not plain(body) or escapes(body) or \
                    any(r.strip() and not r.startswith(ind) and not LABEL.match(r) for r in body):
                continue
            keep = rf[L] > 1
            new = [f'{ind}for (;;)', f'{ind}{{'] + ([f'{ind}{L}:'] if keep else []) + indent(body) + \
                [f'{ind}    if ({negate(m.group(2))})', f'{ind}        break;', lines[i + 2], lines[i + 3],
                 f'{ind}}}']
            lines[t:i + 6] = new
            n += 1
            done = True
            break
        if not done:
            return n


def main(args):
    write = '--write' in args
    out = args[args.index('--out') + 1] if '--out' in args else None
    files = [a for i, a in enumerate(args) if not a.startswith('--') and (i == 0 or args[i - 1] != '--out')] or \
        sorted(glob.glob(os.path.join(SRC, '*.cpp')))
    total = [0, 0, 0, 0]
    for fn in files:
        src = open(fn, encoding='utf-8').read()
        lines = src.split('\n')
        while True:
            d = dead(lines)
            b = blocks(lines)
            e = elses(lines)
            lp = loops(lines) if '--loops' in args else 0
            total[3] += lp
            total[0] += b
            total[1] += e
            total[2] += d
            if not (d or b or e or lp):
                break
        new = '\n'.join(lines)
        if write and new != src:
            open(fn, 'w', encoding='utf-8', newline='\n').write(new)
        if out and new != src:
            open(os.path.join(out, os.path.basename(fn)), 'w', encoding='utf-8', newline='\n').write(new)
    print(f'{total[0]} jumps made blocks, {total[1]} of them with an else; {total[2]} jumps to the next line gone; '
          f'{total[3]} loops')


if __name__ == '__main__':
    main(sys.argv[1:])
