import sys
sys.path.insert(0,'build/pending/read')
from patch import save
import sys,glob,os,re
sys.path.insert(0,'decomp/tools/native')
from prune import prune
HH=[p for p in glob.glob('decomp/src/*.h')]  # the register form's shared helpers: nothing includes them any more
T={p:re.sub(r'#include "(?:camera|chain|object|strings|vector)\.h"\n\n?','',open(p,encoding='utf-8',errors='surrogateescape').read()) for p in glob.glob('decomp/src/*.cpp')}
for p,f in (('vector.cpp','void inverseMatrix('),('strings.cpp','strCmp(')):  # (theirs, for others)
    for q in T:
        if os.path.basename(q)==p and (m:=re.search(r'^    [\w ]*'+re.escape(f)+r'.*?^    }\n\n?',T[q],re.M|re.S)): T[q]=T[q][:m.start()]+T[q][m.end():]
for q in T: T[q]=re.sub(r'\bdecomp::(C[A-Z]\w+)',r'decomp__\1',T[q])  # (the record's, not the source's own of that name)
from collections import Counter
c=Counter()
from prune import plain
W={p:set(re.findall(r'\b[A-Za-z_]\w*\b',plain(t))) for p,t in T.items()}
for w in W.values(): c.update(w)
tot=n=0
for p,t in sorted(T.items()):
    if not p.endswith('.cpp'): continue
    e={x for x in W[p] if c[x]>1 and any(x in W[q] for q in T if q.endswith('.h'))}
    try: r,k=prune(t,e)
    except Exception as x: print('FAIL',p,repr(x)); continue
    n+=k; tot+=t.count('\n')-r.count('\n')
    if '-w' in sys.argv: save(p, r.replace('decomp__','decomp::'))
    if os.path.basename(p) in sys.argv: open('build/pending/read/pr.out','w',encoding='utf-8',errors='replace').write(r)
if '-w' in sys.argv:
    for p in HH: os.remove(p)
    for p in [*T,'decomp/include/dc/decomp/functions.h']:
        t=open(p,encoding='utf-8',errors='surrogateescape').read()
        own=set(re.findall(r'^    (?:    )?struct (\w+)$',t,re.M)) if p.endswith('.cpp') else set()
        r=re.sub(r'\bdecomp::(C[A-Z]\w+)',lambda m: m[0] if m[1] in own else m[1],t)
        if own&set(re.findall(r'\bdecomp::(C[A-Z]\w+)',t)): print('still its own:',p,own&set(re.findall(r'\bdecomp::(C[A-Z]\w+)',t)))
        if r!=t: save(p,r)
print(n,'dropped',tot,'lines')
