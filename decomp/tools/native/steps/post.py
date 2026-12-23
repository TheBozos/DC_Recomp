# the helpers written by hand, which take the members' kinds: applied to the converted sources
import sys
sys.path.insert(0,'build/pending/read')
from patch import save
def one(f,*rs):
    p='decomp/src/'+f+'.cpp'
    s=open(p,encoding='utf-8',errors='surrogateescape').read()
    for a,b in rs:
        if a not in s: continue
        s=s.replace(a,b)
    save(p, s)
one('cloth',('get(world().clothCloth)','get(world().clothCloth.address)'))
one('csound',)
one('editmap',('(static_cast<uint32_t>(w.editMapLight) << 4) + w.editMapInfo;','(static_cast<uint32_t>(w.editMapLight) << 4) + w.editMapInfo.address;'),
 ('sx(w.editMapInfo + r[16].uw[0] + off)','sx(w.editMapInfo.address + r[16].uw[0] + off)'),('get(w.editMapInfo)','get(w.editMapInfo.address)'),
 ('w.editMapPart = r[16].uw[0];','w.editMapPart = Pointer<MapPartsInfo>(r[16].uw[0]);'),('get(world().editMapTalker)','get(world().editMapTalker.address)'))
one('editmenu',('f[1] = w.editMenuShownTime;','f[1] = w.editMenuShownTime.bits;'),('w.editMenuShownTime = f[0];','w.editMenuShownTime.bits = f[0];'))
one('edscreen',('fadeColour(call.ram).alpha = from;','fadeColour(call.ram).alpha.bits = from;'),('asFloat(w.edFadeStep)','w.edFadeStep'))
one('fishing',('sx(world().fishingFish)','sx(world().fishingFish.address)'))
one('gamemain',('w.saveDataPtr = kMainSave;','w.saveDataPtr = Pointer<CSaveData>(kMainSave);'))
one('itemmenu',('sx(world().menuUserStatus)','sx(world().menuUserStatus.address)'))
one('menuchara',('Pointer<WeaponHave>(w.dunStatus + c','Pointer<WeaponHave>(w.dunStatus.address + c'))
one('menumanual',('sx(world().manualMes)','sx(world().manualMes.address)'))
one('runscript',('call.leave(5, script.top);','call.leave(5, script.top.address);'),('uint32_t slot = script.top;','uint32_t slot = script.top.address;'),
 ('script.top = slot + sizeof(RS_STACKDATA);','script.top = Pointer<RS_STACKDATA>(slot + sizeof(RS_STACKDATA));'))

import re,struct
p='decomp/src/setsumei.cpp'; s=open(p,encoding='utf-8',errors='surrogateescape').read()
a=s.index('struct Homing'); b=s.index('DC_OVERLAY_FUNCTION',a)
fl=lambda m: repr(struct.unpack('>f',bytes.fromhex(m[1]))[0])+'f'
t=s[a:b].replace('uint32_t World::*','Float World::*').replace('uint32_t target, start;','Float target, start;').replace('uint32_t toX, toY;','Float toX, toY;')
s=s[:a]+re.sub(r'\b0x(4[0-9a-f]{7}|c[0-9a-f]{7})\b',fl,t)+s[b:]
save(p, s)
