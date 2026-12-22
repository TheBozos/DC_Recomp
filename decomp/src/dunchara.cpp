// The dungeon overlay's main character load (LoadChara2): the character's model, textures and texture animations
// read from its pack into the character (0x1EA1D20), Xiao's and Ruby's second model (0x1EA2ED0), its place and
// facing kept when it changes, Osmond's two and Ruby's one effect files copied into the effects' allocator
// (Osmond's texture block 0x46 loaded), then its weapon (LoadWeapon2). MainChara_Effect sets its shot effects up
// (0x1E8DA60, and 0x1E97BC0 with that effect file). The effect file's address left guest RAM for the native world
// (world.h: dunCharaShotData).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

        constexpr uint32_t kTextureManager = 0x1c75870, kDeleteBlock = 0x133700, kCleanBuffer = 0x1337f0,
                           kCleanList = 0x133a60, kAttrCtor = 0x127d40, kSetAttr = 0x128b50,
                           kCharaInit = 0x1399d0, kGetPackFile = 0x13f720, kMemcpy = 0x1033b0, kAlloc = 0x1278a0;
        constexpr uint32_t kChara = 0x1ea1d20, kChara2 = 0x1ea2ed0, kEffects = 0x1f06660, kShotA = 0x1e8da60,
                           kShotB = 0x1e97bc0, kShotAlloc = 0x1f06680;
    }

    // void MainChara_Effect(BT_SHOT_EFFECT *effect, uint *pack, int reload): both shot effects initialised; with an
    // effect, the textures (block 0x10) thrown out first when reloading, the first effect's entry (its pack, 16
    // textures, 6) and its result printed; Osmond's (5) and Ruby's (3) second effect from their tables (0x1DC2214,
    // 0x1DC21FC) with the effect file; the current effect (dunShotEffect) the first.
    DC_OVERLAY_FUNCTION(dun, 0x1dba230, "MainChara_Effect__FP14BT_SHOT_EFFECTPUii", void, MainChara_Effect, (int effect, int pack, int reload))
    {
        World &w = world();
        CSHOT_EFFECT_Initialize(kShotA);
        CSHOT_EFFECT_Initialize(kShotB);
        if (!effect)
            return;
        if (reload)
        {
            CTextureManager_DeleteTextureBlock(kTextureManager, 16);
            CTextureManager_CleanUpBuffer(kTextureManager);
            CTextureManager_CleanUpTextureList(kTextureManager);
            wEffectModelBuffer().used = 0;
        }
        if (!CSHOT_EFFECT_Entry2(kShotA, effect, pack, 16, kShotAlloc, 6))
            at_104698(0x1dc3130);
        else
            at_104698(0x1dc3150);
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
            CSHOT_EFFECT_Entry2(kShotB, *Pointer<uint32_t>(0x1dc2214), w.dunCharaShotData, 16, kShotAlloc, 6);
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
            CSHOT_EFFECT_Entry2(kShotB, *Pointer<uint32_t>(0x1dc21fc), w.dunCharaShotData, 16, kShotAlloc, 6);
        w.dunShotEffect = kShotA;
    }

    // void LoadChara2(int chara, int keep, uint *pack, uint *weapon, uint *a4, uint *a5): s5 the character, s4 keep
    // (0: its place and facing kept from the old frame), s3 its pack. The textures (blocks 0x11, 0x1D, 0x10) thrown
    // out, the allocator's use cleared; the character and its 64 texture animations initialised; its model read
    // from the pack (LoadPackData2); Xiao's (1) and Ruby's (3) second model with attribute 1; the frame's attribute
    // 4; its place and facing set back; the frame kept (gp - 0x62F0). Osmond (5): his texture file (block 0x46) and
    // effect file copied into the allocator; Ruby (3): her effect file; each size rounded up to 64 bytes and
    // allocated in 16-byte units. The allocator's free part noted (0x1F06670.. to 0x33450 units), then the weapon
    // (LoadWeapon2) and the memory map printed.
    DC_OVERLAY_FUNCTION(dun, 0x1dba3c0, "LoadChara2__FiiPUiPUiPUiPUi", void, LoadChara2, (int chara, int keep, int pack, int weapon, int a4, int a5))
    {
        Frame<0x1e0> frame;
        World &w = world();
        CFrameAttr_construct(frame + 0x80);
        Member(FrameAttributes, renderByte, frame + 0x8c) = 1;
        Member(FrameAttributes, scissor, frame + 0x88) = 0;
        Member(FrameAttributes, renderBit, frame + 0x8b) = 0;
        if (!keep)
        {
            sceVu0CopyVector(frame + 0xe0, w.dunMainChara + 544);
            CFrame_GetRotation(w.dunMainChara, frame + 0xf0);
        }
        CTextureManager_DeleteTextureBlock(kTextureManager, 17);
        CTextureManager_DeleteTextureBlock(kTextureManager, 29);
        CTextureManager_DeleteTextureBlock(kTextureManager, 16);
        CTextureManager_CleanUpBuffer(kTextureManager);
        CTextureManager_CleanUpTextureList(kTextureManager);
        charaModelBuffer().used = 0;
        CCharacter_Initialize(kChara);
        for (int i = 0; turn(i < 64); i++)
            CTexAnimeData_Initialize((((((i << 2) + i) << 1) + i) << 3) + 0x1f05040);
        CCharacter_InitializeTexAnime(kChara, 0x1f05040, 64);
        CCharacter_LoadPackData23(kChara, pack, 0x1dc3168, kEffects, 17, kEffects, 0);
        w.dunPlayerChara = 0;
        CCharacter_Initialize(kChara2);
        if (chara == 1)
        {
            CFrameAttr_construct(frame + 0x100);
            *Pointer<uint8_t>(frame + 0x108) = 1;
            *Pointer<uint8_t>(frame + 0x109) = 0;
            CCharacter_LoadPackData2(kChara2, pack, 0x1dc3178, kEffects, kEffects, 0);
            CFrame_SetAttr(charaHand().rootFrame, frame + 0x100, 1, 0);
        }
        if (chara == 3)
        {
            CFrameAttr_construct(frame + 0x160);
            *Pointer<uint8_t>(frame + 0x168) = 1;
            *Pointer<uint8_t>(frame + 0x169) = 0;
            CCharacter_LoadPackData2(kChara2, pack, 0x1dc3178, kEffects, kEffects, 0);
            CFrame_SetAttr(charaHand().rootFrame, frame + 0x160, 1, 0);
        }
        CFrame_SetAttr(charaMain().rootFrame, frame + 0x80, 1, 4);
        if (!keep)
        {
            CFrame_SetPosition(charaMain().rootFrame, frame + 0xe0);
            int n = frame + 0xf4;
            int n2 = frame + 0xf8;
            CFrame_SetRotation(charaMain().rootFrame, asFloat(*Pointer<uint32_t>(frame + 0xf0)), asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)));
            CCharacter_SetPosition(kChara, frame + 0xe0);
            CCharacter_SetRotation3(kChara, asFloat(*Pointer<uint32_t>(frame + 0xf0)), asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)));
        }
        w.dunMainChara = charaMain().rootFrame;
        if (chara == 5)
        {
            int n3 = frame + 0x1c0;
            uint64_t n4 = *Pointer<uint64_t>(0x1dc2830);
            *Pointer<Quad>(n3) = *Pointer<Quad>(0x1dc2820);
            *Pointer<uint64_t>(n3 + 16) = n4;
            int packFile2 = GetPackFile2(pack, 0x1dc3188, frame + 0x1d8);
            int n5 = charaModelBuffer().base + (charaModelBuffer().used << 4);
            at_1033b0(n5, packFile2, *Pointer<uint32_t>(frame + 0x1d8));
            *Pointer<uint32_t>(frame + 0x1d8) = (((int(*Pointer<uint32_t>(frame + 0x1d8)) >> 6) + 1) << 6) >> 4;
            CDataAlloc2_1_Alloc(kEffects, *Pointer<uint32_t>(frame + 0x1d8));
            *Pointer<uint32_t>(frame + 0x1c0) = n5;
            CTextureManager_DeleteTextureBlock(kTextureManager, 70);
            CTextureManager_LoadTextureBlockEX(kTextureManager, 70, frame + 0x1c0);
            int packFile22 = GetPackFile2(pack, 0x1dc3198, frame + 0x1d8);
            w.dunCharaShotData = charaModelBuffer().base + (charaModelBuffer().used << 4);
            at_1033b0(w.dunCharaShotData, packFile22, *Pointer<uint32_t>(frame + 0x1d8));
            *Pointer<uint32_t>(frame + 0x1d8) = (((int(*Pointer<uint32_t>(frame + 0x1d8)) >> 6) + 1) << 6) >> 4;
            CDataAlloc2_1_Alloc(kEffects, *Pointer<uint32_t>(frame + 0x1d8));
        }
        if (chara == 3)
        {
            int packFile23 = GetPackFile2(pack, 0x1dc31a8, frame + 0x1dc);
            w.dunCharaShotData = charaModelBuffer().base + (charaModelBuffer().used << 4);
            at_1033b0(w.dunCharaShotData, packFile23, *Pointer<uint32_t>(frame + 0x1dc));
            *Pointer<uint32_t>(frame + 0x1dc) = (((int(*Pointer<uint32_t>(frame + 0x1dc)) >> 6) + 1) << 6) >> 4;
            CDataAlloc2_1_Alloc(kEffects, *Pointer<uint32_t>(frame + 0x1dc));
        }
        int used = charaModelBuffer().used;
        weaponModelBuffer().base = charaModelBuffer().base + (used << 4);
        weaponModelBuffer().size = 210000 - used;
        weaponModelBuffer().used = 0;
        LoadWeapon2(weapon, a4, a5, chara, 0);
        MemoryMapDump();
    }

    // void *Get_Main_EffectPtr(int, int): a character's effect by its kind.
    DC_OVERLAY_FUNCTION(dun, 0x1dba060, "Get_Main_EffectPtr__Fii", int, Get_Main_EffectPtr, (int a0, int a1))
    {
        if (uint32_t(a0) >= 6)
            return 0;
        jumpTable();
        switch (a0)
        {
        case 0:
            return myEffectEntryTbl().effects[0];
        case 1:
            return myEffectEntryTbl().effects[1];
        case 2:
            return myEffectEntryTbl().effects[2];
        case 3:
            if (a1 < 0 || a1 >= 5)
                a1 = 0;
            return Element(MyEffectEntryTbl, effects, uint32_t((a1 << 2) + 0x1dc21fc));
        case 4:
            return myEffectEntryTbl().effects[8];
        default:
        {
            int dunStatus = world().dunStatus;
            int weaponSlots = int8_t(Pointer<CDngStatusData>(a0 + dunStatus)->weaponSlots[0]);
            int weaponId = int16_t(Pointer<WeaponHave>((((weaponSlots << 5) - weaponSlots) << 3) + (a0 * 2728 + dunStatus) + 17676)->weaponId);
            int n = 0;
            btActStatus().weaponEffectKind = 0;
            if (weaponId == 365)
            {
                n = 3;
                btActStatus().weaponEffectKind = 0;
            }
            if (weaponId == 368)
            {
                n = 0;
                btActStatus().weaponEffectKind = 2;
            }
            if (weaponId == 369)
            {
                n = 0;
                btActStatus().weaponEffectKind = 2;
            }
            if (weaponId == 370)
            {
                n = 4;
                btActStatus().weaponEffectKind = 0;
            }
            if (weaponId == 371)
            {
                n = 1;
                btActStatus().weaponEffectKind = 1;
            }
            if (weaponId == 372)
            {
                n = 5;
                btActStatus().weaponEffectKind = 0;
            }
            if (weaponId == 373)
            {
                n = 2;
                btActStatus().weaponEffectKind = 1;
            }
            if (weaponId == 374)
            {
                n = 2;
                btActStatus().weaponEffectKind = 1;
            }
            return Element(MyEffectEntryTbl, effects, uint32_t((n << 2) + 0x1dc2214));
        }
        }
    }

    // void SetWeaponColor(): the equipped weapon's colour set (its attribute).
    DC_OVERLAY_FUNCTION(dun, 0x1db9e00, "SetWeaponColor__Fv", void, SetWeaponColor, ())
    {
        int element = int8_t(Pointer<WeaponHave>(world().nowWeaponHave)->element);
        if (element == 5)
        {
            weaponFx().colorR2 = 64;
            weaponFx().colorR = 64;
            weaponFx().colorG2 = 64;
            weaponFx().colorG = 64;
            weaponFx().colorB2 = 64;
            weaponFx().colorB = 64;
            weaponFx().glowR2 = 6;
            weaponFx().glowR = 6;
            weaponFx().glowG2 = 6;
            weaponFx().glowG = 6;
            weaponFx().glowB2 = 6;
            weaponFx().glowB = 6;
            return;
        }
        if (element < 0)
            return;
        if (element >= 6)
            return;
        int n = (element << 1) + element;
        int n2 = Member(ElementColor, blue, uint32_t(n + 0x1dc2812)) >> 2;
        int n3 = n2 & 255;
        int n4 = Member(ElementColor, green, uint32_t(n + 0x1dc2811)) >> 2;
        int n5 = n4 & 255;
        int n6 = Pointer<ElementColor>(n + 0x1dc2810)->red >> 2;
        int n7 = n6 & 255;
        weaponFx().colorR2 = n6;
        weaponFx().colorR = n6;
        weaponFx().colorG2 = n4;
        weaponFx().colorG = n4;
        weaponFx().colorB2 = n2;
        weaponFx().colorB = n2;
        Float f;
        if (n7 >= 0)
            f = Float(n7);
        else
        {
            Float f2 = Float(int((uint32_t(n7) >> 1) | (n7 & 1)));
            f = f2 + f2;
        }
        int fptoui2 = fptoui(f / 10.0f);
        weaponFx().glowR2 = fptoui2;
        weaponFx().glowR = fptoui2;
        Float f3;
        if (n5 >= 0)
            f3 = Float(n5);
        else
        {
            Float f4 = Float(int((uint32_t(n5) >> 1) | (n5 & 1)));
            f3 = f4 + f4;
        }
        int fptoui3 = fptoui(f3 / 10.0f);
        weaponFx().glowG2 = fptoui3;
        weaponFx().glowG = fptoui3;
        Float f5;
        if (n3 >= 0)
            f5 = Float(n3);
        else
        {
            Float f6 = Float(int((uint32_t(n3) >> 1) | (n3 & 1)));
            f5 = f6 + f6;
        }
        int fptoui4 = fptoui(f5 / 10.0f);
        weaponFx().glowB2 = fptoui4;
        weaponFx().glowB = fptoui4;
    }
}
