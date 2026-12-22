// The dungeon overlay's main character load (LoadChara2): the character's model, textures and texture animations
// read from its pack into the character (0x1EA1D20), Xiao's and Ruby's second model (0x1EA2ED0), its place and
// facing kept when it changes, Osmond's two and Ruby's one effect files copied into the effects' allocator
// (Osmond's texture block 0x46 loaded), then its weapon (LoadWeapon2). MainChara_Effect sets its shot effects up
// (0x1E8DA60, and 0x1E97BC0 with that effect file). The effect file's address left guest RAM for the native world
// (world.h: dunCharaShotData).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        CSHOT_EFFECT_Initialize(CharaMainEffect);
        CSHOT_EFFECT_Initialize(CharaMainEffectCrash);
        if (!effect)
            return;
        if (reload)
        {
            CTextureManager_DeleteTextureBlock(TexManager, 16);
            CTextureManager_CleanUpBuffer(TexManager);
            CTextureManager_CleanUpTextureList(TexManager);
            wEffectModelBuffer().used = 0;
        }
        if (!CSHOT_EFFECT_Entry2(CharaMainEffect, effect, pack, 16, WEffectModelBuffer, 6))
            printf(int(0x1dc3130 /* "effect entry err!!\n" */));
        else
            printf(int(0x1dc3150 /* "set eff sucsess !\n" */));
        if (w.dunStatus->chara == 5)
            CSHOT_EFFECT_Entry2(CharaMainEffectCrash, MyEffectEntry_Tbl->effects[9], w.dunCharaShotData, 16, WEffectModelBuffer, 6);
        if (w.dunStatus->chara == 3)
            CSHOT_EFFECT_Entry2(CharaMainEffectCrash, MyEffectEntry_Tbl->effects[3], w.dunCharaShotData, 16, WEffectModelBuffer, 6);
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
    DC_OVERLAY_FUNCTION(dun, 0x1dba3c0, "LoadChara2__FiiPUiPUiPUiPUi", void, LoadChara2, (int chara2, int keep, int pack, int weapon, int a4, int a5))
    {
        Frame<0x1e0> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x80);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        frameAttributes->scissor = 0;
        frameAttributes->renderBit = 0;
        if (!keep)
        {
            sceVu0CopyVector(frame + 0xe0, w.dunMainChara + 544);
            CFrame_GetRotation(w.dunMainChara, frame + 0xf0);
        }
        CTextureManager_DeleteTextureBlock(TexManager, 17);
        CTextureManager_DeleteTextureBlock(TexManager, 29);
        CTextureManager_DeleteTextureBlock(TexManager, 16);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_CleanUpTextureList(TexManager);
        charaModelBuffer().used = 0;
        CCharacter_Initialize(CharaMain);
        for (int i = 0; turn(i < 64); i++)
            CTexAnimeData_Initialize(CharaMainTexAnim + i * 88);
        CCharacter_InitializeTexAnime(CharaMain, CharaMainTexAnim, 64);
        CCharacter_LoadPackData23(CharaMain, pack, 0x1dc3168 /* "base.cfg" */, CharaModelBuffer, 17, CharaModelBuffer, 0);
        w.dunPlayerChara = nullptr;
        CCharacter_Initialize(CharaHand);
        if (chara2 == 1)
        {
            CFrameAttr_construct(frame + 0x100);
            *Pointer<uint8_t>(frame + 0x108) = 1;
            *Pointer<uint8_t>(frame + 0x109) = 0;
            CCharacter_LoadPackData2(CharaHand, pack, 0x1dc3178 /* "hand_up.cfg" */, CharaModelBuffer, CharaModelBuffer, 0);
            CFrame_SetAttr(charaHand().rootFrame, frame + 0x100, 1, 0);
        }
        if (chara2 == 3)
        {
            CFrameAttr_construct(frame + 0x160);
            *Pointer<uint8_t>(frame + 0x168) = 1;
            *Pointer<uint8_t>(frame + 0x169) = 0;
            CCharacter_LoadPackData2(CharaHand, pack, 0x1dc3178 /* "hand_up.cfg" */, CharaModelBuffer, CharaModelBuffer, 0);
            CFrame_SetAttr(charaHand().rootFrame, frame + 0x160, 1, 0);
        }
        CFrame_SetAttr(charaMain().rootFrame, frameAttributes, 1, 4);
        if (!keep)
        {
            CFrame_SetPosition(charaMain().rootFrame, frame + 0xe0);
            CFrame_SetRotation(charaMain().rootFrame, asFloat(*Pointer<uint32_t>(frame + 0xf0)), asFloat(*Pointer<uint32_t>(frame + 0xf4)), asFloat(*Pointer<uint32_t>(frame + 0xf8)));
            CCharacter_SetPosition(CharaMain, frame + 0xe0);
            CCharacter_SetRotation3(CharaMain, asFloat(*Pointer<uint32_t>(frame + 0xf0)), asFloat(*Pointer<uint32_t>(frame + 0xf4)), asFloat(*Pointer<uint32_t>(frame + 0xf8)));
        }
        w.dunMainChara = charaMain().rootFrame.address;
        if (chara2 == 5)
        {
            uint64_t n = *Pointer<uint64_t>(0x1dc2830 /* "F" */);
            *Pointer<Quad>(frame + 0x1c0) = *Pointer<Quad>(0x1dc2820);
            *Pointer<uint64_t>(frame + 0x1c0 + 16) = n;
            int packFile2 = GetPackFile2(pack, 0x1dc3188 /* "c05w_h.img" */, frame + 0x1d8);
            int n2 = charaModelBuffer().base + (charaModelBuffer().used << 4);
            memcpy(n2, packFile2, *Pointer<uint32_t>(frame + 0x1d8));
            *Pointer<uint32_t>(frame + 0x1d8) = (((int(*Pointer<uint32_t>(frame + 0x1d8)) >> 6) + 1) << 6) >> 4;
            CDataAlloc2_1_Alloc(CharaModelBuffer, *Pointer<uint32_t>(frame + 0x1d8));
            *Pointer<uint32_t>(frame + 0x1c0) = n2;
            CTextureManager_DeleteTextureBlock(TexManager, 70);
            CTextureManager_LoadTextureBlockEX(TexManager, 70, frame + 0x1c0);
            int packFile22 = GetPackFile2(pack, 0x1dc3198 /* "mgan01.chr" */, frame + 0x1d8);
            w.dunCharaShotData = charaModelBuffer().base + (charaModelBuffer().used << 4);
            memcpy(w.dunCharaShotData, packFile22, *Pointer<uint32_t>(frame + 0x1d8));
            *Pointer<uint32_t>(frame + 0x1d8) = (((int(*Pointer<uint32_t>(frame + 0x1d8)) >> 6) + 1) << 6) >> 4;
            CDataAlloc2_1_Alloc(CharaModelBuffer, *Pointer<uint32_t>(frame + 0x1d8));
        }
        if (chara2 == 3)
        {
            int packFile2 = GetPackFile2(pack, 0x1dc31a8 /* "c05_f03.chr" */, frame + 0x1dc);
            w.dunCharaShotData = charaModelBuffer().base + (charaModelBuffer().used << 4);
            memcpy(w.dunCharaShotData, packFile2, *Pointer<uint32_t>(frame + 0x1dc));
            *Pointer<uint32_t>(frame + 0x1dc) = (((int(*Pointer<uint32_t>(frame + 0x1dc)) >> 6) + 1) << 6) >> 4;
            CDataAlloc2_1_Alloc(CharaModelBuffer, *Pointer<uint32_t>(frame + 0x1dc));
        }
        int used = charaModelBuffer().used;
        weaponModelBuffer().base = charaModelBuffer().base + (used << 4);
        weaponModelBuffer().size = 210000 - used;
        weaponModelBuffer().used = 0;
        LoadWeapon2(weapon, a4, a5, chara2, 0);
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
            return MyEffectEntry_Tbl->effects[a1 + 3];
        case 4:
            return myEffectEntryTbl().effects[8];
        default:
        {
            int dunStatus = world().dunStatus.address;
            int weaponId = Pointer<WeaponHave>(Pointer<CDngStatusData>(a0 + dunStatus)->weaponSlots[0] * 248 + (a0 * 2728 + dunStatus) + 17676)->weaponId;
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
            return MyEffectEntry_Tbl->effects[n + 9];
        }
        }
    }

    // void SetWeaponColor(): the equipped weapon's colour set (its attribute).
    DC_OVERLAY_FUNCTION(dun, 0x1db9e00, "SetWeaponColor__Fv", void, SetWeaponColor, ())
    {
        int element = world().nowWeaponHave->element;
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
        int n = wep_rgb[element].blue >> 2;
        int n2 = n & 255;
        int n3 = wep_rgb[element].green >> 2;
        int n4 = n3 & 255;
        int n5 = wep_rgb[element].red >> 2;
        int n6 = n5 & 255;
        weaponFx().colorR2 = n5;
        weaponFx().colorR = n5;
        weaponFx().colorG2 = n3;
        weaponFx().colorG = n3;
        weaponFx().colorB2 = n;
        weaponFx().colorB = n;
        Float f2;
        if (n6 >= 0)
            f2 = Float(n6);
        else
        {
            Float f3 = Float(int((uint32_t(n6) >> 1) | (n6 & 1)));
            f2 = f3 + f3;
        }
        int fptoui2 = fptoui(f2 / 10.0f);
        weaponFx().glowR2 = fptoui2;
        weaponFx().glowR = fptoui2;
        Float f3;
        if (n4 >= 0)
            f3 = Float(n4);
        else
        {
            Float f4 = Float(int((uint32_t(n4) >> 1) | (n4 & 1)));
            f3 = f4 + f4;
        }
        int fptoui3 = fptoui(f3 / 10.0f);
        weaponFx().glowG2 = fptoui3;
        weaponFx().glowG = fptoui3;
        Float f4;
        if (n2 >= 0)
            f4 = Float(n2);
        else
        {
            Float f5 = Float(int((uint32_t(n2) >> 1) | (n2 & 1)));
            f4 = f5 + f5;
        }
        int fptoui4 = fptoui(f4 / 10.0f);
        weaponFx().glowB2 = fptoui4;
        weaponFx().glowB = fptoui4;
    }
}
