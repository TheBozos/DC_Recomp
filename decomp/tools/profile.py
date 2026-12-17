"""Sum a DC_PROFILE file by function: decomp/tools/profile.py <exe> <samples> [top (40)].

Each line of the samples is one sample's stack, leaf first, as addresses at the image base the linker chose. The
exe's symbols (`nm`) name them; "self" counts the samples whose leaf is in a function, "total" those with the
function anywhere on the stack (once a sample)."""
import bisect, collections, subprocess, sys

exe, path = sys.argv[1], sys.argv[2]
top = int(sys.argv[3]) if len(sys.argv) > 3 else 40
syms = []
for line in subprocess.run(['nm', '-C', '--defined-only', exe], capture_output=True, text=True).stdout.splitlines():
    parts = line.split(' ', 2)
    if len(parts) == 3 and parts[1] in 'TtWw':
        syms.append((int(parts[0], 16), parts[2]))
syms.sort()
starts = [a for a, _ in syms]

def name(address):
    i = bisect.bisect_right(starts, address) - 1
    return syms[i][1] if i >= 0 else '?'

self_, total = collections.Counter(), collections.Counter()
n = 0
for line in open(path):
    stack = [name(int(x, 16)) for x in line.split()]
    if not stack:
        continue
    n += 1
    self_[stack[0]] += 1
    for f in set(stack):
        total[f] += 1
print(f'{n} samples')
for title, c in (('self', self_), ('total', total)):
    print(f'-- {title}')
    for f, k in c.most_common(top):
        print(f'{100 * k / n:6.2f}%  {f[:150]}')
