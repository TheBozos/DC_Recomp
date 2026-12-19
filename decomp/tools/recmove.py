"""recmove.py spec.json [--write] [--game DIR]: moves a .bss record's fields into a typed struct of the native world
(decomp/README.md, "Typed records").
spec: {"record": "NameSelect", "member": "nameSelect", "type": "NameEntry", "base": "0x1dabc40", "size": 44,
       "fields": [[offset, name, ctype, size, comment], ...]}
Every access in decomp/src of the form word/half/byte(call, 0xADDR) at a field's start becomes world().member.name
(a narrower read of a wider field is cast; a narrower write is an error). Any other mention of an address inside the
record (a pointer to it, an access inside a field, a width that does not fit, a 16-bit constant that one of the file's
upper halves turns into an address of it) is an error, in decomp/src and runtime; with --game (the directory of
SCUS_971.11, TITLE.BIN and DUN.BIN) so is an aligned word of the ELF's loaded segments or the overlays' images pointing
into it. Then nothing is written. It prints the struct and the kHomes lines to add (world.h, core/world.cpp)."""
import glob,json,os,re,struct,sys
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','')
spec=json.load(open(sys.argv[1])); write='--write' in sys.argv
base=int(spec['base'],16); size=spec['size']; mem=spec['member']
W={'byte':1,'half':2,'word':4,'dword':8}
fields={base+f[0]:f for f in spec['fields']}
errors=[]; changed={}
acc=re.compile(r'\b(byte|half|word|dword)\(call, 0x([0-9a-f]+)\)')
anyaddr=re.compile(r'0x0*([0-9a-fA-F]{5,8})u?\b')
for fn in sorted(glob.glob(P+'decomp/src/*.cpp')+glob.glob(P+'runtime/*.cpp')+glob.glob(P+'runtime/*.h')):
    text=open(fn,encoding='utf-8').read(); lines=text.split('\n'); out=[]; n=0
    uppers={int(u,16) for u in re.findall(r'0x([0-9a-fA-F]{1,4}0000)\b','\n'.join(x.split('//')[0] for x in text.split('\n')))}
    for i,l in enumerate(lines,1):
        code,sep,comment=l.partition('//')
        def rep(m):
            global n
            a=int(m.group(2),16)
            if not (base<=a<base+size): return m.group(0)
            f=fields.get(a); w=W[m.group(1)]
            if f is None: errors.append(f'{fn}:{i}: inside a field or unmoved: {l.strip()}'); return m.group(0)
            ref=f'world().{mem}.{f[1]}'
            if w==f[3]: n_=1; return ref
            if w<f[3]:
                after=code[m.end():].lstrip()
                if after.startswith('=') and not after.startswith('=='):
                    errors.append(f'{fn}:{i}: narrower write: {l.strip()}'); return m.group(0)
                return f'static_cast<uint{8*w}_t>({ref})'
            errors.append(f'{fn}:{i}: wider than the field: {l.strip()}'); return m.group(0)
        new=acc.sub(rep,code)
        for m in anyaddr.finditer(new):
            v=int(m.group(1),16)
            if base<=v<base+size: errors.append(f'{fn}:{i}: address mentioned: {l.strip()}')
        # a lui base's low half (0x8AD4 with 0x1DB0000 in the file, or 0xFFFF8AD4): the address built in two parts
        for m in re.finditer(r'\b0x([0-9a-fA-F]{4}|[fF]{4}[0-9a-fA-F]{4})\b',new):
            v=int(m.group(1),16)&0xffff; s=v-0x10000 if v>=0x8000 else v
            if v<0x1000: continue
            for u in uppers:
                if base<=((u+s)&0xffffffff)<base+size: errors.append(f'{fn}:{i}: a low half of it: {l.strip()}')
        if new!=code:
            if not fn.replace('\\','/').split('/')[-1].endswith('.cpp') or '/runtime/' in fn.replace('\\','/'):
                errors.append(f'{fn}:{i}: the port reaches it: {l.strip()}')
            n+=1
        out.append(new+sep+comment)
    if n: changed[fn]=('\n'.join(out),n)
if '--game' in sys.argv:
    G=sys.argv[sys.argv.index('--game')+1]
    e=open(os.path.join(G,'SCUS_971.11'),'rb').read()
    phoff,=struct.unpack_from('<I',e,0x1c); phnum,=struct.unpack_from('<H',e,0x2c)
    blobs=[]
    for k in range(phnum):
        t,off,va,pa,fsz,msz=struct.unpack_from('<6I',e,phoff+k*32)
        if t==1: blobs.append(('SCUS_971.11',va,e[off:off+fsz]))
    for name in ('TITLE.BIN','DUN.BIN'): blobs.append((name,0,open(os.path.join(G,name),'rb').read()))
    for name,va,b in blobs:
        for o in range(0,len(b)-3,4):
            v,=struct.unpack_from('<I',b,o)
            if base<=v<base+size: errors.append(f'{name} +0x{va+o:x}: a pointer into it (0x{v:x})')
for e in errors: print('ERROR',e)
for fn,(t,n) in changed.items(): print(f'{fn.replace(chr(92),"/").split("/")[-1]}: {n} lines')
# the struct and the homes
print()
print(f'    struct {spec["type"]}')
print('    {')
for f in spec['fields']:
    print(f'        {f[2]} {f[1]} = 0; // +0x{f[0]:X} (0x{base+f[0]:X}): {f[4]}')
print('    };')
for f in spec['fields']:
    print(f'        {{0x{base+f[0]:x}, {f[3]}, offsetof(World, {mem}.{f[1]})}},')
if errors: sys.exit(1)
if write:
    for fn,(t,n) in changed.items(): open(fn,'w',encoding='utf-8',newline='').write(t)
