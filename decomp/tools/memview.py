"""Name the members a class's methods reach through `this` (decomp/README.md, "Typed views").

  python decomp/tools/memview.py <Class>=<Type> [...] [--write]
  python decomp/tools/memview.py --draft <dir> [ptr:<field> ...] [--args]
  python decomp/tools/memview.py ptr:<field>=<Type> [...] [--write]

--draft writes <dir>/<Class>.json for every class with methods: the offsets its methods reach through `this`, each
with its widest access's size and the methods that reach it (a view spec's fields, to be named; recview.py writes the
struct of a spec without instances too).

<Class> is the class as the routines' mangled names give it (`CDungeonMap` in "DrawDummyModel__11CDungeonMapFP7CCamera"),
<Type> its view's struct in include/dc/decomp/records.h (`DngMap`). In each of the class's methods, `this` is r4 on
entry, until r4 is written, a call or a label; a register the method copies it into (`r[16] = r[4];`, while r4 is
still `this`, before any branch or label) is `this` after the copy when nothing else in the method writes that
register: a saved register (s0-s8) to the method's end, any other until a call or a label. With --args, a pointer or
reference argument to a class with a type (from the routine's mangled name: `SetParent__6CFrameFP6CFrame` takes a
CFrame in r5) is followed the same way from its register. An access
through it at a field's offset becomes `DC_FIELD(Type, field, call.ram, r[16].uw[0])`: the field's own bytes through
Ptr, as the access was (the object may lie anywhere: the heap, a stack, across a native block's end). The rules for
width are recview's: as wide as the field, the field; narrower and a read, cast; a narrower write, an access between
fields or past the struct, left as it was. With --write the sources are rewritten; else the counts only.

ptr:<field>=<Type>: a pointer the native world holds (`world().dunStatus`, the original's UserStatus): in every routine,
a register loaded from it (`r[16].ud[0] = sx(world().dunStatus);`) points to a <Type> from the load on, until the
register is written, a label, or (one calls don't keep) a call; its accesses are named the same way.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'src')
RECORDS = os.path.join(HERE, '..', 'include', 'dc', 'decomp', 'records.h')
W = {'byte': 1, 'half': 2, 'word': 4, 'dword': 8}


def layouts():
    """Type -> (size or None, {offset: (field, size)}) from records.h's structs (their offsetof asserts and the field
    lines' uintN_t)."""
    text = open(RECORDS, encoding='utf-8').read()
    out = {}
    for m in re.finditer(r'\n    struct (\w+)\n    \{\n(.*?)\n    \};', text, re.S):
        fields = {}
        for f in re.finditer(r'uint(8|16|32|64)_t (\w+); // \+ 0x([0-9A-Fa-f]+)', m.group(2)):
            fields[int(f.group(3), 16)] = (f.group(2), int(f.group(1)) // 8)
        # an array of words (`uint32_t counts[8]; // + 0x40`): its elements, `counts[3]`
        for f in re.finditer(r'uint(8|16|32|64)_t (\w+)\[(0x[0-9A-Fa-f]+|\d+)\]; // \+ 0x([0-9A-Fa-f]+)', m.group(2)):
            w = int(f.group(1)) // 8
            for k in range(int(f.group(3), 0)):
                fields[int(f.group(4), 16) + k * w] = (f'{f.group(2)}[{k}]', w)
        size = re.search(r'static_assert\(sizeof\(' + m.group(1) + r'\) == 0x([0-9A-Fa-f]+)\)', text)
        out[m.group(1)] = (int(size.group(1), 16) if size else None, fields)
    # a view's member that is another view's object (`CCharacter chara; // + 0x10`, `CCharacter charas[8]; // + 0x11C0`):
    # that view's members, at their offsets inside it, named through it (`chara.vtable`, `charas[2].posX`)
    for m in re.finditer(r'\n    struct (\w+)\n    \{\n(.*?)\n    \};', text, re.S):
        for f in re.finditer(r'^\s+(\w+) (\w+)(?:\[(0x[0-9A-Fa-f]+|\d+)\])?; // \+ 0x([0-9A-Fa-f]+)', m.group(2), re.M):
            sub = out.get(f.group(1))
            if not sub or not sub[0] or f.group(1).startswith('uint'):
                continue
            at, n = int(f.group(4), 16), int(f.group(3) or '1', 0)
            for k in range(n):
                name = f'{f.group(2)}[{k}]' if f.group(3) else f.group(2)
                for so, (sf, w) in sub[1].items():
                    out[m.group(1)][1][at + k * sub[0] + so] = (f'{name}.{sf}', w)
    return out


def arrays(types):
    """Type -> [(start, element size, count, element Type, member)]: a view's members that are arrays of another view's
    objects (`MonsterModel units[16]; // + 0x1FCD0`)."""
    text = open(RECORDS, encoding='utf-8').read()
    out = {}
    for m in re.finditer(r'\n    struct (\w+)\n    \{\n(.*?)\n    \};', text, re.S):
        for f in re.finditer(r'^\s+(\w+) (\w+)\[(0x[0-9A-Fa-f]+|\d+)\]; // \+ 0x([0-9A-Fa-f]+)', m.group(2), re.M):
            sub = types.get(f.group(1))
            w = re.match(r'^uint(8|16|32|64)_t$', f.group(1))
            if w:  # an array of words: its element type is the word
                out.setdefault(m.group(1), []).append((int(f.group(4), 16), int(w.group(1)) // 8, int(f.group(3), 0),
                                                       f.group(1), f.group(2)))
            elif sub and sub[0]:
                out.setdefault(m.group(1), []).append((int(f.group(4), 16), sub[0], int(f.group(3), 0), f.group(1),
                                                       f.group(2)))
    return out


ROUTINE = re.compile(r'^\s*DC_(?:OVERLAY_)?ROUTINE\(')
NAME = re.compile(r'"([^"]+)"')
METHOD = re.compile(r'(\w+?)__(\d+)(.+)')


def routines(lines):
    """Every routine's first line and its name's match (the name may be on the next line): each one's block runs to the
    next one's; a method's name gives its class (`__` and the class's length)."""
    out = []
    for k, line in enumerate(lines):
        if ROUTINE.match(line):
            m = NAME.search(line) or NAME.search(lines[k + 1])
            assert m, line
            out.append((k, METHOD.match(m.group(1)) or re.match(r'(.+)()()', m.group(1))))
    return out


# (a hand-written routine's offset may be decimal: `+ 8`)
BASE = r'(?:r\[(?P<r{0}>\d+)\]\.uw\[0\]|call\.arg\((?P<a{0}>\d)\))(?: (?P<s{0}>[-+]) (?:0x(?P<o{0}>[0-9a-f]+)|(?P<d{0}>\d+)))?'
ACC = re.compile(r'\b(?P<acc>byte|half|word|dword)\(call, ' + BASE.format(1) + r'\)'
                 r'|\*Ptr<(?P<u>u?)int(?P<bits>8|16|32|64)_t>\{call\.ram, ' + BASE.format(2) + r'\}'
                 r'|\b(?P<sx>sbyte|shalf)\(call, ' + BASE.format(3) + r'\)')  # a file's sign-extending reads
WRITE = re.compile(r'\br\[(\d+)\](?:\.u[dw]\[0\])? = ')
LABEL = re.compile(r'^\s*\w+:\s*$')
CALLEE_SAVED = set(range(16, 24)) | {30}  # s0-s7, s8: kept across calls


def rewrite(lines, start, end, T, fields, size, counts, seen=None, method=None, ptr=None, entry=4):
    """The method's lines [start, end): `this` tracked as the module's text says, its accesses named. With ptr (a
    native world's field holding a pointer), any routine's lines: a register loaded from that field points to a T from
    the load until it is written, a label, or (a register calls don't keep) a call. entry: the argument register that
    holds the object on entry (4: `this`; a pointer argument's, 5 and on)."""
    body = lines[start:end]
    load = re.compile(r'\s*r\[(\d+)\]\.ud\[0\] = (?:sx\()?(?:world\(\)|w)\.%s\)?;' % re.escape(ptr)) if ptr else None
    loaded = {}  # register -> the load's line
    copies = {}
    for k, line in enumerate(body):
        c = re.match(r'\s*r\[(\d+)\] = r\[%d\];' % entry, line.split('//')[0])
        if c:
            copies.setdefault(int(c.group(1)), []).append(k)
    writes = {}
    for k, line in enumerate(body):
        for w in WRITE.finditer(line.split('//')[0]):
            writes.setdefault(int(w.group(1)), []).append(k)
    # A copy counts when every path to the code after it goes through it: no branch or label before it in the method
    # (the resume dispatch aside: a resumed method's saved registers are as they were).
    straight = set()
    dispatch = None
    for k, line in enumerate(body):
        code = line.split('//')[0]
        ind = len(code) - len(code.lstrip())
        if dispatch is not None:
            if code.strip() == '}' and ind == dispatch:
                dispatch = None
            continue
        if code.strip().startswith('switch (call.from)'):
            dispatch = ind
            continue
        if 'goto ' in code or LABEL.match(code) or 'return' in code and 'call.' not in code:
            break
        straight.add(k)
    this4 = ptr is None
    saved = {}  # register -> line from which it is `this`
    for k, line in enumerate(body):
        code, sep, comment = line.partition('//')
        if LABEL.match(code) or 'callGuest' in code or 'checkpoint' in code:
            this4 = False
            for r in [r for r in saved if r not in CALLEE_SAVED]:  # a call or a jump here may have changed it
                del saved[r]
            for r in [r for r in loaded if LABEL.match(code) or r not in CALLEE_SAVED]:
                del loaded[r]

        def rep(m):
            g = next(n for n in '123' if m.group('r' + n) or m.group('a' + n))
            r = 4 + int(m.group('a' + g)) if m.group('a' + g) else int(m.group('r' + g))
            if not ((r == entry and this4) or (r in saved and k > saved[r]) or (r in loaded and k > loaded[r])):
                return m.group(0)
            o = (int(m.group('o' + g), 16) if m.group('o' + g) else int(m.group('d' + g) or '0')) * \
                (-1 if m.group('s' + g) == '-' else 1)
            hit = fields.get(o)
            if m.group('acc'):
                w, signed = W[m.group('acc')], False
            elif m.group('bits'):
                w, signed = int(m.group('bits')) // 8, m.group('u') != 'u'
            else:
                w, signed = {'sbyte': 1, 'shalf': 2}[m.group('sx')], 'widen'
            base = f'call.arg({m.group("a" + g)})' if m.group('a' + g) else f'r[{r}].uw[0]'
            if seen is not None:
                seen.setdefault(o, [0, set()])
                seen[o][0] = max(seen[o][0], w)
                seen[o][1].add(method)
                return m.group(0)
            if hit is None or (size and o >= size):
                counts['raw'] += 1
                return m.group(0)
            f, fw = hit
            ref = f'DC_FIELD({T}, {f}, call.ram, {base})'
            after = code[m.end():].lstrip()
            write = (after.startswith('=') and not after.startswith('==')) or re.match(r'[-+*/&|^]=|\+\+|--', after)
            plain = after.startswith('=') and not after.startswith('==')
            if signed == 'widen':  # a read: the member's low bytes, sign-extended to 64 bits as the helper does
                if w > fw:
                    counts['raw'] += 1
                    return m.group(0)
                counts['cast'] += 1
                return f'static_cast<uint64_t>(static_cast<int64_t>(static_cast<int{8 * w}_t>({ref})))'
            if w == fw and (not signed or plain):  # the member itself (a signed plain store writes the same bits)
                counts['field'] += 1
                return ref
            if w == fw and not write:
                counts['cast'] += 1
                return f'static_cast<int{8 * w}_t>({ref})'
            if w < fw and not write:
                counts['cast'] += 1
                return f'static_cast<{"" if signed else "u"}int{8 * w}_t>({ref})'
            counts['raw'] += 1
            return m.group(0)

        new = ACC.sub(rep, code)
        body[k] = new + sep + comment
        # r4 stops being `this` once written; a copy of it while it is, written nowhere else, is `this` from here on
        for w in WRITE.finditer(code):
            r = int(w.group(1))
            if r in loaded:
                del loaded[r]
            if load and load.match(code) and int(load.match(code).group(1)) == r:
                loaded[r] = k
            elif ptr:
                continue
            elif r == entry:
                this4 = False
            elif r in copies and k in copies[r] and this4 and writes.get(r) == [k] and k in straight:
                saved[r] = k
            elif r in saved:
                del saved[r]
    lines[start:end] = body


# The original's name (in the mangled names) for a type records.h names otherwise.
ALIAS = {'CRect<i>': 'IntRect', 'CVector3<i>': 'IntVector', 'SAVEDATA_INFO': 'McFileInfo', 'MAPPARTS': 'DngCell', 'LOADTEXTURE_INFO': 'TextureFileEntry', 'LOADTEXTURE_INFO2': 'TextureFileEntry', 'tagFRAME_INF': 'FrameInf', 'Mot_List': 'MotionKeyList', 'CDataAlloc<1,6000>': 'CDataAlloc6000', 'OBJ_ANIME_SEQ': 'ObjAnimeSeq', 'SV_CONFIG_SYS': 'SvConfigSys', 'BUILD_MAP_INFO': 'BuildMapCell', 'CBox3<f>': 'Box3', 'MENU_ITEMDATA': 'WeaponHave', 'ED_EVENT_POINT': 'EdEventPoint', 'EDIT_OBJECT_TIMER': 'EditObjectTimer', 'CDataAlloc2<1>': 'CDataAlloc2', 'CVector3<f>': 'FVector3', 'ATTACH_LIST': 'AttachList', 'BT_SHOT_EFFECT': 'BtShotEffect', 'CBoxVu0': 'BoxCorners', 'CCPoly': 'CollisionPoly', 'CEditPartsInfo': 'EditPartsInfo', 'EDITPARTS_INFO': 'EditPartRecord', 'CUserStatus': 'CDngStatusData', 'CDungeonMap': 'DngMap',
         'CFrameAttr': 'FrameAttributes', 'CSCRIPT_COMMAND': 'ScriptCommand', 'CSHOT_EFFECT': 'CShotEffect', 'CSHOT_MACHINGUN': 'CShotMachinegun', 'CSHOT': 'CShot', 'ITEM_INFO': 'ItemInfo',
         'DATA_HEADER': 'DataFileHeader', 'DATA_HEADER_READ': 'DataFileRecord', 'EDITPARTS_INFO': 'EditPartRecord',
         'EDIT_CHIP_ATTACH_DATA': 'EditChipAttachment', 'EDIT_EFFECT_INFO': 'EditEffectInfo',
         'EDIT_MAP_INFO': 'EditMapInfo', 'ED_EVENT_INFO': 'EdEventInfo', 'ED_EVENT_PARAM': 'EdEventParam',
         'ED_SPRITE': 'EdSprite', 'EPARTS_FUNC_DATA': 'EditPartFunction',
         'EPARTS_INFO_HEADER': 'EditPartsInfoHeader', 'IHAVEITEM': 'HaveItem', 'INIT_PARTSINFO': 'InitPartsInfo',
         'ITEM_PACK': 'ItemPack', 'MAP_PARTS_INFO': 'MapPartsInfo', 'MAP_TRAP_CIRCLE': 'TrapCircle',
         'MC_CARD_INFO': 'MemoryCardInfo', 'MDT_HEADER': 'MdtHeader', 'MOTION_FILE_INFO': 'MotionFileInfo',
         'MOTION_INFO': 'MotionInfo', 'MOTION_STATE': 'MotionState', 'Mot_List': 'MotionKeyList',
         'NAME_TREE': 'NameTree', 'OBJ_HANDLE': 'ObjectHandle', 'PAD_STATUS': 'PadStatus',
         'PERSONAL_BOARD': 'PersonalBoard', 'RECT': 'ScreenRect', 'RS_PROG_HEADER': 'ScriptProgramHeader',
         'RS_STACKDATA': 'ScriptStackData', 'MG_SPRITE': 'MgSprite', 'MENU_ICON_INFO': 'MenuIconInfo', 'SPRITE_TABLE': 'SpriteTableEntry', 'RenderInfo': 'MgRenderInfo', 'SHOP_ITEMLIST': 'ShopListItem',
         'SND_SE_SEQ': 'SeSequence', 'TM2_head': 'Tim2Header', 'VILLAGER_INFO': 'VillagerInfo',
         'WEAPON_HAVE': 'WeaponHave', 'WEP_BUILDUP_INFO': 'WeaponBuildUpList', 'funcdata': 'ScriptFunction', 'ACT_SEQ': 'ActSeq', 'CDranMapField': 'DranMapField', 'vmcode_t': 'ScriptInstruction',
         'input_str': 'InputText', 'sceGsAlpha': 'GsAlphaReg', 'sceGsTest': 'GsTestReg', 'sceGsTex0': 'GsTex0Reg',
         'sceGsTexa': 'GsTexaReg', 'sceGsZbuf': 'GsZbufReg', 'sceVif1Packet': 'Vif1Packet', 'spRGBA': 'SpriteRgba',
         'tagMOTION_TYPE': 'MotionType'}
BUILTIN = {'v': 0, 'i': 1, 's': 1, 'c': 1, 'l': 1, 'x': 1, 'b': 1, 'w': 1, 'f': 'fp', 'd': None, 'r': None, 'e': None}


_SIZES = {}


def _sizes():
    """Each view's size (records.h's layouts, read once)."""
    if not _SIZES:
        _SIZES.update({t: v[0] for t, v in layouts().items()})
    return _SIZES


# Arguments the mangled name types only as `unsigned int *` (a file's bytes) that are known records: {mangled: [(register,
# class)]}, in place of what the name gives.
PARAMS = {
    'ArrangeShadowMDT__FPUi': [(4, 'MdtHeader')],  # the shadow model's MDT file (its + 0x10 vertices, + 0x28 polygons)
}


def params(mangled):
    """[(register, class)] of a routine's pointer and reference arguments to classes, from its mangled name (gcc 2's:
    `SetParent__6CFrameFP6CFrame`); a method's `this` is r4, the arguments follow in r5.. (a float goes to an FP
    register and takes none; a pointer to an array, `PA4_f`, one; a struct by value one, its address when over 8
    bytes). At what this doesn't read (a repeat, a function pointer, a double) the registers
    after it are unknown: the arguments before it are kept.
    None when the name isn't a routine's with its arguments (no `F`)."""
    if mangled in PARAMS:
        return list(PARAMS[mangled])
    m = re.match(r'(\w+?)__(C?)(\d*)', mangled)
    if not m:
        return None
    i = m.end() + int(m.group(3) or 0)  # past the class's name (a method), its length first
    if mangled[i:i + 1] != 'F':
        return None
    s, out, reg = mangled[i + 1:], [], 5 if m.group(3) else 4
    i = 0
    while i < len(s):
        ptr = False
        depth = 0  # a pointer to a pointer (`PP9CMapParts`) points at no object of the class
        while i < len(s) and s[i] in 'CUSV':
            i += 1
        while i < len(s) and s[i] in 'PR':
            ptr = True
            depth += 1
            i += 1
            while i < len(s) and s[i] in 'CUSV':
                i += 1
        if i >= len(s):
            break
        am = re.match(r'A\d+_', s[i:])
        if am:
            if not ptr:
                break
            i += am.end()  # a pointer to an array: one register, whatever the element
            reg += 1
            if i < len(s) and s[i].isdigit():
                n = re.match(r'\d+', s[i:]).group(0)
                i += len(n) + int(n)
            elif i < len(s) and s[i] in BUILTIN:
                i += 1
            else:
                break
            continue
        if s[i].isdigit():
            n = re.match(r'\d+', s[i:]).group(0)
            name = s[i + len(n):i + len(n) + int(n)]
            i += len(n) + int(n)
            if not ptr:
                # a struct by value: the EE passes one over 8 bytes by reference (its copy's address), one of 8 or
                # less in the register itself (DrawMenuNumber's RECT through r8; MGBeginDrawShadow's sceGsTex0 in r4)
                # (an enum, or a struct of no known size, is still one register: its address or its value)
                size = _sizes().get(ALIAS.get(name, name))
                if size is not None and size > 8:
                    out.append((reg, name))
                reg += 1
                continue
            if (name.isidentifier() or name in ALIAS) and depth < 2:  # (a template's instance by its alias: `CRect<i>`)
                out.append((reg, name))
            reg += 1
        elif s[i] in BUILTIN:
            kind = BUILTIN[s[i]]
            i += 1
            if kind is None and not ptr:
                break
            if ptr or kind == 1:
                reg += 1
            elif kind == 0 and (out or reg > 5 or i < len(s)):
                break
        else:
            break
    return [(r, c) for r, c in out if r < 12]


def draft(out, ptrs=(), args=False):
    import json
    classes = {}
    for fn in sorted(glob.glob(os.path.join(SRC, '*.cpp'))):
        lines = open(fn, encoding='utf-8').read().split('\n')
        starts = routines(lines)
        for i, (k, m) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(lines)
            for p in ptrs:
                rewrite(lines, k, end, p, {}, None, {'field': 0, 'cast': 0, 'raw': 0}, classes.setdefault(p, {}),
                        m.group(1), ptr=p)
            if args:
                for reg, cls in params(m.group(0)) or []:
                    if reg != 4 or not m.group(2):
                        rewrite(lines, k, end, cls, {}, None, {'field': 0, 'cast': 0, 'raw': 0},
                                classes.setdefault(ALIAS.get(cls, cls), {}), m.group(1), entry=reg)
            if ptrs or not m.group(2) or not m.group(3)[:int(m.group(2))].isidentifier():
                continue
            cls = m.group(3)[:int(m.group(2))]
            seen = classes.setdefault(cls, {})
            rewrite(lines, k, end, cls, {}, None, {'field': 0, 'cast': 0, 'raw': 0}, seen, m.group(1))
    os.makedirs(out, exist_ok=True)
    for cls, seen in sorted(classes.items()):
        fields, end = [], 0
        for o in sorted(seen):
            w, who = seen[o]
            if o < end or o % w:
                continue
            fields.append([o, {1: 'byte', 2: 'half', 4: 'word', 8: 'dword'}[w] + '%02X' % o, w,
                           'used by ' + ', '.join(sorted(who))])
            end = o + w
        if fields:
            json.dump({'record': cls, 'type': cls, 'size': end, 'comment': f'{cls}: a typed view.', 'fields': fields,
                       'instances': []}, open(os.path.join(out, cls + '.json'), 'w'), indent=1)
            print(cls, len(fields), 'members', sum(len(v[1]) for v in seen.values()))


def main(args):
    if args[0] == '--draft':
        return draft(args[1], [a[4:] for a in args[2:] if a.startswith('ptr:')], '--args' in args)
    pairs = dict(a.split('=') for a in args if '=' in a and not a.startswith('ptr:'))
    ptrs = dict(a[4:].split('=') for a in args if a.startswith('ptr:'))
    types = layouts()
    for T in list(pairs.values()) + list(ptrs.values()):
        assert T in types, f'{T}: no such struct in records.h'
    counts = {'field': 0, 'cast': 0, 'raw': 0}
    changed = {}
    for fn in sorted(glob.glob(os.path.join(SRC, '*.cpp'))):
        text = open(fn, encoding='utf-8').read()
        lines = text.split('\n')
        starts = routines(lines)
        for i, (k, m) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(lines)
            for p, T in ptrs.items():
                rewrite(lines, k, end, T, types[T][1], types[T][0], counts, ptr=p)
            if '--args' in args:
                for reg, cls in params(m.group(0)) or []:
                    T = ALIAS.get(cls, cls)
                    if reg != 4 or not m.group(2):  # a method's this has its own pass
                        if T in types:
                            rewrite(lines, k, end, T, types[T][1], types[T][0], counts, entry=reg)
            if not m.group(2) or not m.group(3)[:int(m.group(2))].isidentifier():
                continue
            cls = m.group(3)[:int(m.group(2))]
            if cls not in pairs:
                continue
            T = pairs[cls]
            rewrite(lines, k, end, T, types[T][1], types[T][0], counts)
        new = '\n'.join(lines)
        if new != text:
            if '"dc/decomp/records.h"' not in new:
                new, n = re.subn(r'(#include "dc/decomp/routine\.h"\n)', r'\1#include "dc/decomp/records.h"\n', new, count=1)
                assert n == 1, fn
            changed[fn] = new
    for fn, new in changed.items():
        print(os.path.basename(fn))
        if '--write' in args:
            open(fn, 'w', encoding='utf-8', newline='\n').write(new)
    print(f'{counts["field"]} accesses name a member, {counts["cast"]} cast, {counts["raw"]} left as they were')


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    main(sys.argv[1:])
