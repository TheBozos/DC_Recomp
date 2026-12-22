// The menu's character model (the status screen's turning figure): StartLoadCharaMDS starts reading the character's
// pack in the background (or into a slot the caller names), MenuCharaMDSBuild2 makes the CCharacter at 0x1D90480
// from it. The slot left guest RAM for the native world (world.h: menuCharaSlot); these two are its only reader and
// writer. And the battle's character change (CharaChangeInitToGL reads the character and its three weapons,
// BtMenuLoadChara builds them, CharaChangeInitToGL2 reads the rest), with its buffers and character, and the weapon
// model's read (StartReadWepMDS, its buffer), and the weapon effect's (DngWepEffectReadStart, MenuWeaponEffectSet,
// its pointer and buffer).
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
        constexpr uint32_t kPrintf = 0x104698, kSprintf = 0x105058, kStrcpy = 0x105568, kStrcat = 0x1052f0;
        constexpr uint32_t kTextures = 0x1c75870, kChara = 0x1d90480;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        void load(const Call &call, uint32_t a, int reg) { lq(call.ram, a, &call.ctx->r[reg]); }
        void store(const Call &call, uint32_t a, int reg)
        {
            sq(call.ram, a, &call.ctx->r[reg]);
        }
    }

    // int StartLoadCharaMDS(P1 *buffer, int chara, int slot): "<menu texture dir><0x29E050><chara + 1 as 0x29E060>"
    // read into the buffer (aligned as the menu aligns it) by LoadFileBG, after a StartReadBG when no slot is given;
    // the slot kept. 1 when the read started, else 0.
    DC_FUNCTION(0x20e1a0, "StartLoadCharaMDS__FP1ii", int, StartLoadCharaMDS, (int buffer, int chara, int slot))
    {
        Frame<0xb0> frame;
        strcpy(frame + 0x40, GetMenuTextureDir());
        strcat(frame + 0x40, 0x29e050);
        sprintf(int(frame + 0x80), int(0x29e060), int(chara + 1));
        strcat(frame + 0x40, frame + 0x80);
        int menuCalcBufAlignment = MenuCalcBufAlignment(buffer);
        world().menuCharaSlot = slot;
        if (!slot)
            StartReadBG();
        if (LoadFileBG(frame + 0x40, menuCalcBufAlignment, frame + 0xac))
            return 0;
        return 1;
    }

    // void MenuCharaMDSBuild2(int chara, int motion): the pack read for the slot found, its textures loaded (the
    // block `motion` emptied first), the character made from it (texture base 0xDC00), lit, placed and scaled from
    // the tables at 0x293AE0 and 0x293B40, its motion set, a step taken; the first character's cloth settled twice.
    DC_FUNCTION(0x20e280, "MenuCharaMDSBuild2__Fii", void, MenuCharaMDSBuild2, (int chara, int motion))
    {
        Frame<0x1a0> frame;
        World &w = world();
        sprintf(int(frame + 0x40), int(0x29e090), int(chara + 1));
        int i = 2702000;
        int i2 = frame + 0x60;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        Member(TextureFileEntry, slot, frame + 0x64) = motion;
        Member(TextureFileEntry, slot, frame + 0x70) = motion;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(w.menuCharaSlot));
        Pointer<TextureFileEntry>(frame + 0x6c)->name = GetPackFile2(readBGFile->data, frame + 0x40, frame + 0x19c);
        CTextureManager_DeleteTextureBlock(kTextures, motion);
        CTextureManager_CleanUpTextureList(kTextures);
        CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x60);
        // The character's data follows the pack's (its size rounded down to 16, then 16 more).
        int data = readBGFile->data;
        int n = data + ((int(readBGFile->size) >> 4) << 4) + 16;
        sprintf(int(frame + 0x40), int(0x29e0a0), int(chara + 1));
        CCharacter_Initialize(kChara);
        // The character's allocator (0x1D90410): from the data's end, 0xDC00 bytes, nothing used.
        menuExCashBuffer().base = n;
        menuExCashBuffer().size = 56320;
        menuExCashBuffer().used = 0;
        CCharacter_LoadPackData2(kChara, data, frame + 0x40, 0x1d90410, 0x1d90410, 0);
        CFrameAttr_construct(frame + 0x90);
        *Pointer<uint8_t>(frame + 0x9c) = 1;
        *Pointer<uint8_t>(frame + 0x98) = 0;
        *Pointer<uint8_t>(frame + 0x9b) = 0;
        int rootFrame = menuCharaFrame().rootFrame;
        if (rootFrame)
            CFrame_SetAttr(rootFrame, frame + 0x90, 1, 4);
        int i4 = 0x293ae0;
        int i5 = frame + 0xf0;
        int i6 = 3;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            Quad quad3 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            *Pointer<Quad>(i5 + 16) = quad3;
            i5 += 32;
        } while (turn(i6 > 0));
        int i7 = 0x293b40;
        int i8 = frame + 0x150;
        int i9 = 4;
        do
        {
            Quad quad4 = *Pointer<Quad>(i7);
            i7 += 16;
            i9--;
            *Pointer<Quad>(i8) = quad4;
            i8 += 16;
        } while (turn(i9 > 0));
        *Pointer<uint64_t>(i8) = *Pointer<uint64_t>(i7);
        CCharacter_SetPosition(kChara, (chara << 4) + (frame + 0) + 240);
        SetNowCharaMotionNo(chara);
        CCharacter_SetScale(kChara, chara * 12 + (frame + 0) + 336);
        CCharacter_Step(kChara);
        if (chara)
            return;
        CCharacter_ClothStep(kChara, -1);
        CCharacter_ClothStep(kChara, 0);
    }
    // void CharaChangeInitToGL2(int load): the battle's character change (to the second slot). Its buffer starts at
    // CharaChangeInitToGL's; with load, "weapon" (0x29E138) is read into it first (LoadFileBGMenuData, aligned as the
    // menu aligns), the buffer moving past it (its size rounded down to 16 bytes, plus 16). The voice buffer comes next
    // (aligned), the character's voice (CharaChangeInitToGL's character) read there in the background (SndVoiceLoadBG);
    // its failure printed (0x29E150). The two buffers left guest RAM for the native world (world.h: charaChange...);
    // the size read at sp + 0x1C.
    DC_FUNCTION(0x20e8b0, "CharaChangeInitToGL2__Fi", void, CharaChangeInitToGL2, (int load))
    {
        Frame<0x20> frame;
        World &w = world();
        w.charaChangeBuffer = w.charaChangeStart;
        if (load)
        {
            w.charaChangeBuffer = MenuCalcBufAlignment(w.charaChangeBuffer);
            Member(CharaChangeInitToGL2Frame, fileSize, frame + 0x1c) = LoadFileBGMenuData(0x29e138, w.charaChangeBuffer);
            w.charaChangeBuffer = w.charaChangeBuffer + ((int(Member(CharaChangeInitToGL2Frame, fileSize, frame + 0x1c)) >> 4) << 4) + 16;
        }
        w.charaChangeVoice = w.charaChangeBuffer;
        w.charaChangeVoice = MenuCalcBufAlignment(w.charaChangeVoice);
        if (SndVoiceLoadBG(w.charaChangeChara, w.charaChangeVoice, frame + 0x1c))
            return;
        printf(int(0x29e150));
    }
    // int StartReadWepMDS(P1 *buffer, int chara): any background read finished (or broken off when one runs); the
    // character's weapon model "commenu/c<0x2939D0's name>wtes.chr" read into the buffer (aligned as the menu
    // aligns; kept), then past it "<the language's path><0x2939F0's name>2.img", and, unless menuMode is set,
    // the weapon effect's buffer past that and its read started. 0 when a file is missing, else 1. The name lists
    // copied to sp + 0x70 (6 words) and sp + 0xD0; the paths built at sp + 0x30 (from the 64 bytes at 0x293990) and
    // sp + 0x90; the size at sp + 0xEC. s1 the buffer, s0 the character (times 4).
    DC_FUNCTION(0x20d1d0, "StartReadWepMDS__FP1i", int, StartReadWepMDS, (int buffer, int chara))
    {
        Frame<0xf0> frame;
        World &w = world();
        if (ReadBGSync() == 1)
            BreakReadBG();
        int i = 0x293990;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int n = frame + 0x70;
        uint64_t n2 = *Pointer<uint64_t>(0x2939e0);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2939d0);
        *Pointer<uint64_t>(n + 16) = n2;
        int n3 = chara << 2;
        strcat(frame + 0x30, Pointer<StartReadWepMdsFrame>(n3 + (frame + 0))->modelNames[0]);
        strcat(frame + 0x30, 0x29de30);
        w.wepMdsBuffer = MenuCalcBufAlignment(buffer);
        StartReadBG();
        if (!LoadFileBG(frame + 0x30, buffer, frame + 0xec))
            return 0;
        int menuCalcBufAlignment = MenuCalcBufAlignment(buffer + (((int(Pointer<FileSize>(frame + 0xec)->size) >> 4) + 1) << 4));
        GetPathReadDifferntLang(frame + 0x90);
        int n4 = frame + 0xd0;
        uint64_t n5 = *Pointer<uint64_t>(0x293a00);
        *Pointer<Quad>(n4) = *Pointer<Quad>(0x2939f0);
        *Pointer<uint64_t>(n4 + 16) = n5;
        strcat(frame + 0x90, Pointer<StartReadWepMdsFrame>(n3 + (frame + 0))->textureNames[0]);
        strcat(frame + 0x90, 0x29de40);
        if (!LoadFileBG(frame + 0x90, menuCalcBufAlignment, frame + 0xec))
            return 0;
        if (!w.menuMode)
        {
            SetWepEffectMenuReadBuf(menuCalcBufAlignment + (((int(Pointer<FileSize>(frame + 0xec)->size) >> 4) + 1) << 4));
            DngWepEffectReadStart();
        }
        return 1;
    }
    // int CharaChangeInitToGL(P1 *buffer, int chara): the battle's character change. The buffer and character kept;
    // the character's file (GetCharaChangeReadCharaFilePath, at 0x1D9EEE0) read (after a StartReadBG) at the buffer
    // as the menu aligns it, then its three weapons' models ("<0x29E0B0><BtGetWeaponNamePath2's name>": weapons 0, 1
    // and the one it holds, its + 0x450C less 0x293960's first for it, at least 0) each past the last (its size
    // rounded down to 16 bytes, plus 16, aligned); the weapon effect's buffer past the third. Without
    // save data (dunStatus) its message (0x29E120) printed: -1. Else its weapon's effect (Get_Main_EffectPtr, on
    // the held weapon's + 0x16) read there by name (0x29DDB0): 1. The paths at sp + 0x20, sp + 0x60,
    // sp + 0xA0 and sp + 0xB0; the size at sp + 0xDC.
    DC_FUNCTION(0x20e5b0, "CharaChangeInitToGL__FP1i", int, CharaChangeInitToGL, (Address buffer, int chara))
    {
        // The path, the texture path, the file's name (each the original's size), the last file's size.
        Frame<0xe0> frame;
        World &w = world();
        const uint32_t path = frame + 0x20, name = frame + 0x60, texture = frame + 0xa0, effect = frame + 0xb0, size = frame + 0xdc;
        constexpr uint32_t kChara = 0x1d9eee0;
        // The buffer past a file read at `start`: aligned after its size.
        const auto past = [&](uint32_t start) { return start + ((int(*Pointer<uint32_t>(size)) >> 4) << 4) + 16; };
        w.charaChangeStart = buffer.address;
        w.charaChangeChara = uint16_t(chara);
        GetCharaChangeReadCharaFilePath(kChara, chara);
        w.charaChangeStart = MenuCalcBufAlignment(w.charaChangeStart);
        w.charaChangeFile = w.charaChangeStart;
        StartReadBG();
        LoadFileBG(kChara, w.charaChangeFile, size);
        w.charaChangeWeapon0 = past(w.charaChangeFile);
        w.charaChangeWeapon0 = MenuCalcBufAlignment(w.charaChangeWeapon0);
        // Its three weapon models, each after the last; the third is the one it holds.
        const auto held = [&](int c) {
            const int slot = Pointer<CDngStatusData>(w.dunStatus)->weaponSlots[c];
            return Pointer<WeaponHave>(w.dunStatus + c * 0xaa8 + int8_t(slot) * 0xf8 + 0x450c);
        };
        const auto load = [&](int weapon, uint32_t from, uint32_t &next) {
            BtGetWeaponNamePath2(name, texture, chara, weapon);
            strcpy(path, 0x29e0b0);
            strcat(path, name);
            LoadFileBG(path, from, size);
            next = past(from);
            next = MenuCalcBufAlignment(next);
        };
        load(0, w.charaChangeWeapon0, w.charaChangeWeapon1);
        load(1, w.charaChangeWeapon1, w.charaChangeWeapon2);
        const int first = *Pointer<uint32_t>(0x293960 + 4 * chara), weapon = int16_t(held(chara)->weaponId) - first;
        load(weapon < 0 ? 0 : weapon, w.charaChangeWeapon2, w.wepEffectBuffer);
        if (!w.dunStatus)
        {
            printf(0x29e120);
            return -1;
        }
        // The held weapon's effect.
        w.wepEffectPointer = Get_Main_EffectPtr(w.charaChangeChara, int8_t(held(w.charaChangeChara)->element));
        sprintf(int(effect), 0x29ddb0, int(w.wepEffectPointer));
        LoadFileBG(effect, w.wepEffectBuffer, size);
        return 1;
    }

    // void BtMenuLoadChara(): the change's character into the save data's + 4 (its low byte); LoadChara2 (the dun
    // overlay) builds it from CharaChangeInitToGL's file and three weapons; its weapon attached (nowWeaponHave), the
    // weapon effect set on its frame (dunPlayerChara's + 0xBC; 0x1E58F40, names 0x29E168, 0x29E170), the weapon's
    // colour set and its effect loaded from the effect buffer.
    DC_FUNCTION(0x20e960, "BtMenuLoadChara__Fv", void, BtMenuLoadChara, ())
    {
        World &w = world();
        Pointer<CDngStatusData>(w.dunStatus)->chara = w.charaChangeChara;
        LoadChara2(w.charaChangeChara, 0, w.charaChangeFile, w.charaChangeWeapon0, w.charaChangeWeapon1, w.charaChangeWeapon2);
        SetWeaponAttachStatus(w.nowWeaponHave);
        CWeaponEffect_InitSet(0x1e58f40, Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x29e168, 0x29e170);
        SetWeaponColor();
        MainChara_Effect(w.wepEffectPointer, w.wepEffectBuffer, 0);
    }
    // The weapon effect's pointer (Get_Main_EffectPtr's) and its file's buffer.
    DC_FUNCTION(0x20d070, "GetDngWepEffectPointer__Fv", void, GetDngWepEffectPointer, ())
    {

    }
    DC_FUNCTION(0x20d080, "GetWepEffectMenuReadBuf__Fv", int, GetWepEffectMenuReadBuf, ())
    {
        return world().wepEffectBuffer;
    }
    DC_FUNCTION(0x20d0a0, "SetWepEffectMenuReadBuf__FP1", void, SetWepEffectMenuReadBuf, (int a0))
    {
        world().wepEffectBuffer = a0;
    }

    // int DngWepEffectReadStart(): the held weapon's effect (Get_Main_EffectPtr on the save data's character, gp -
    // 0x6B2C's + 4) kept; its file (by 0x29DDB0, at sp + 0x10) read in the background into the buffer, aligned as
    // the menu aligns; the menu's effect read flag set. The pointer.
    DC_FUNCTION(0x20d0b0, "DngWepEffectReadStart__Fv", void, DngWepEffectReadStart, ())
    {
        Frame<0x60> frame;
        World &w = world();
        Pointer<CDngStatusData> menuUserStatus(w.menuUserStatus);
        int chara = int8_t(menuUserStatus->chara);
        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + menuUserStatus.address)->weaponSlots[0]);
        w.wepEffectPointer = Get_Main_EffectPtr(chara, int8_t(Pointer<WeaponHave>(menuUserStatus.address + chara * 2728 + 17676 + weaponSlots * 248)->element));
        sprintf(int(frame + 0x10), int(0x29ddb0), int(w.wepEffectPointer));
        w.wepEffectBuffer = GetWepEffectMenuReadBuf();
        w.wepEffectBuffer = MenuCalcBufAlignment(w.wepEffectBuffer);
        LoadFileBG(frame + 0x10, w.wepEffectBuffer, frame + 0x5c);
        SetMenuCharaEffectReadFlag(1);
        GetDngWepEffectPointer();
    }

    // void MenuWeaponEffectSet(int arg): the menu's effect read flag cleared; MainChara_Effect (the dun overlay)
    // loads the weapon's effect from its buffer with the argument.
    DC_FUNCTION(0x20d170, "MenuWeaponEffectSet__Fi", void, MenuWeaponEffectSet, (int arg))
    {
        World &w = world();
        SetMenuCharaEffectReadFlag(0);
        MainChara_Effect(w.wepEffectPointer, w.wepEffectBuffer, arg);
    }

    // SetItemMenuOldAmbient(): it calls MGSetAmbient.
    DC_FUNCTION(0x20e170, "SetItemMenuOldAmbient__Fv", void, SetItemMenuOldAmbient, ())
    {
        MGSetAmbient(0x1d9eed0);
    }

    // GetCharaChangeReadCharaFilePath(char *, int): it calls strcpy, strcat.
    DC_FUNCTION(0x20e530, "GetCharaChangeReadCharaFilePath__FPci", void, GetCharaChangeReadCharaFilePath, (int a0, int a1))
    {
        strcpy(a0, 0x293b90);
        strcat(a0, *Pointer<uint32_t>((a1 << 2) + 0x293bd0));
        strcat(a0, 0x29df18);
    }
}
