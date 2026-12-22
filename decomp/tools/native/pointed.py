"""What a function's address arguments point to, from its symbol: set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>... takes
two rectangles of ints. (The vectors' functions, C ones, are listed.)"""
import functools
import re

VU0 = {'ApplyMatrix': 'VMV', 'MulMatrix': 'MMM', 'OuterProduct': 'VVV', 'InnerProduct': 'VV', 'Normalize': 'VV', 'TransposeMatrix': 'MM',
       'InversMatrix': 'MM', 'AddVector': 'VVV', 'SubVector': 'VVV', 'ScaleVector': 'VV', 'CopyVector': 'VV', 'CopyMatrix': 'MM', 'UnitMatrix': 'M',
       'RotMatrixX': 'MM', 'RotMatrixY': 'MM', 'RotMatrixZ': 'MM', 'RotMatrix': 'MMV', 'CameraMatrix': 'MVVV', 'NormalLightMatrix': 'MVVV',
       'DropShadowMatrix': 'MV', 'CopyVectorXYZ': 'VV', 'InterVectorXYZ': 'VVV', 'ScaleVectorXYZ': 'VV', 'TransMatrix': 'MMV'}
SHAPE = {'V': 'FVector', 'M': 'FMatrix'}


NAMED = {'CRect<i>': 'IntRect', 'CPoint<i>': 'IntPoint', 'spRGBA': 'SpriteRgba', 'RECT': 'ScreenRect', 'sceGsTex0': 'GsTex0Reg',
         'CFrameAttr': 'FrameAttributes', 'WEAPON_HAVE': 'WeaponHave'}
WORD = {'c': 'i8', 's': 'i16', 'i': 'i32', 'f': 'f32'}  # 'i*': one int, or several


def param_names(s):
    """The parameters' names by the comment above the routine."""
    pn = s.get('pn')
    if not any(pn or ()) and '__FP12RS_STACKDATAi' in s['sym'] and len(s['params']) == 2:
        return ['args', 'argCount']
    if pn is not None and s['method'] and len(pn) == len(s['params']) - 1:
        pn = ['self'] + pn
    return pn if pn is not None and len(pn) == len(s['params']) else None


@functools.lru_cache(None)
def pointed(sym):
    """One a parameter, without the object itself: a struct's name, 'f*' for floats, or None."""
    if sym.startswith('sceVu0') and sym[6:] in VU0:
        return tuple(SHAPE[c] for c in VU0[sym[6:]])
    m = re.match(r'(__\w\w\w?(?=__)|\w+?)__(C?)(\d+|(?=F))', sym)
    if not m:
        return ()
    i = m.end()
    if m[3]:
        i += int(m[3])
        if sym[i:i + 1] == 'C':
            i += 1
    if sym[i:i + 1] != 'F':
        return ()
    s, i, out = sym, i + 1, []
    while i < len(s) and s[i] != '_':
        p = re.compile(r'[CUSV]*((?:[PR][CUSV]*)*)((?:A\d+_)*)').match(s, i)
        i = p.end()
        many = re.findall(r'\d+', p[2])
        depth = len(re.findall('[PR]', p[1]))
        c = s[i:i + 1]
        if c.isdigit():
            d = re.compile(r'\d+').match(s, i)[0]
            n = s[i + len(d):i + len(d) + int(d)]
            if d == '1' or len(n) < int(d):
                return tuple(out)
            i += len(d) + int(d)
            c = NAMED.get(n, n)
        elif c in ('F', 'Q', 'M', ''):
            return tuple(out)  # (what follows is not worth reading)
        else:
            i += 1
            c = 'args' if c == 'v' and depth == 2 else 'FMatrix' if c == 'f' and many == ['4'] else c + '*' if c in WORD and not many else None
        out.append(c if depth == 1 or c == 'args' or not depth and c and c[-1] != '*' and c not in ('FMatrix', 'RS_STACKDATA') else None)  # (an object by value goes by its address too)
    return tuple(out)
