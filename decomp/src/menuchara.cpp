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
    DC_ROUTINE(0x20e5b0, "CharaChangeInitToGL__FP1i", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kPath = 0x1d9eee0, kAlign = 0x22bc00, kLoad = 0x13eab0, kWeaponPath = 0x1b7250;
        // The three weapons: where each read goes and where the next starts, and its return sites (the name, the
        // strcpy, the strcat, the read, the alignment).
        uint32_t World::*const into[3] = {&World::charaChangeWeapon0, &World::charaChangeWeapon1,
                                          &World::charaChangeWeapon2};
        static constexpr uint32_t kSites[3][5] = {{0x20e654, 0x20e668, 0x20e678, 0x20e68c, 0x20e6b4},
                                                  {0x20e6d0, 0x20e6e4, 0x20e6f4, 0x20e708, 0x20e730},
                                                  {0x20e798, 0x20e7ac, 0x20e7bc, 0x20e7d0, 0x20e7f8}};
        uint32_t weapon = 0;
        // The buffer past the last read: its start plus the size rounded down to 16 bytes, plus 16.
        const auto past = [&](uint32_t start) {
            r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.sp() + 0xdc});
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) << 4);
            r[2].ud[0] = sx(start);
            r[2].ud[0] = sx((r[2].uw[0] + r[3].uw[0]) + 0x10);
            return r[2].uw[0];
        };
        switch (call.from)
        {
        case 0x20e5d8: goto pathed;
        case 0x20e5e4: goto aligned;
        case 0x20e5f8: goto started;
        case 0x20e610: goto charaRead;
        case 0x20e638: goto weaponAligned;
        case 0x20e654: weapon = 0; goto named;
        case 0x20e668: weapon = 0; goto copied;
        case 0x20e678: weapon = 0; goto joined;
        case 0x20e68c: weapon = 0; goto weaponRead;
        case 0x20e6b4: weapon = 0; goto nextAligned;
        case 0x20e6d0: weapon = 1; goto named;
        case 0x20e6e4: weapon = 1; goto copied;
        case 0x20e6f4: weapon = 1; goto joined;
        case 0x20e708: weapon = 1; goto weaponRead;
        case 0x20e730: weapon = 1; goto nextAligned;
        case 0x20e798: weapon = 2; goto named;
        case 0x20e7ac: weapon = 2; goto copied;
        case 0x20e7bc: weapon = 2; goto joined;
        case 0x20e7d0: weapon = 2; goto weaponRead;
        case 0x20e7f8: weapon = 2; goto nextAligned;
        case 0x20e818: goto noSave;
        case 0x20e85c: goto effect;
        case 0x20e878: goto effectNamed;
        case 0x20e88c: goto effectRead;
        default: break;
        }
        call.open(0xe0, saves);
        r[16] = r[5];
        w.charaChangeStart = r[4].uw[0];
        w.charaChangeChara = static_cast<uint16_t>(r[5].uw[0]);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kPath);
        if (call.callGuest(8, 0x20e530, 0x20e5d8)) // GetCharaChangeReadCharaFilePath
            return;
    pathed:
        r[4].ud[0] = sx(w.charaChangeStart);
        if (call.callGuest(8, kAlign, 0x20e5e4)) // MenuCalcBufAlignment
            return;
    aligned:
        w.charaChangeStart = r[2].uw[0];
        r[2].ud[0] = sx(w.charaChangeStart);
        w.charaChangeFile = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x20e5f8)) // StartReadBG
            return;
    started:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kPath);
        r[5].ud[0] = sx(w.charaChangeFile);
        r[6].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, kLoad, 0x20e610)) // LoadFileBG
            return;
    charaRead:
        w.charaChangeWeapon0 = past(w.charaChangeFile);
        r[4].ud[0] = sx(w.charaChangeWeapon0);
        if (call.callGuest(8, kAlign, 0x20e638))
            return;
    weaponAligned:
        w.charaChangeWeapon0 = r[2].uw[0];
    weaponName:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6] = r[16];
        if (weapon < 2)
            r[7].ud[0] = weapon;
        else
        {
            r[4].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340))));
            r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + r[3].uw[0]);
            r[2].ud[0] = sx(0x293960 + (r[16].uw[0] << 2));
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[4].uw[0] + 0x450c))));
            r[7].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            if (static_cast<int64_t>(r[7].ud[0]) < 0)
                r[7] = {};
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            r[6] = r[16];
        }
        if (call.callGuest(8, kWeaponPath, kSites[weapon][0])) // BtGetWeaponNamePath2
            return;
    named:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e0b0);
        if (call.callGuest(8, kStrcpy, kSites[weapon][1]))
            return;
    copied:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kStrcat, kSites[weapon][2]))
            return;
    joined:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(w.*into[weapon]);
        r[6].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, kLoad, kSites[weapon][3]))
            return;
    weaponRead:
        {
            uint32_t &next = weapon < 2 ? w.*into[weapon + 1] : w.wepEffectBuffer;
            next = past(w.*into[weapon]);
            r[4].ud[0] = sx(next);
        }
        if (call.callGuest(8, kAlign, kSites[weapon][4]))
            return;
    nextAligned:
        if (weapon < 2)
        {
            w.*into[weapon + 1] = r[2].uw[0];
            ++weapon;
            goto weaponName;
        }
        w.wepEffectBuffer = r[2].uw[0];
        r[5].ud[0] = sx(world().dunStatus);
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29e120);
            if (call.callGuest(8, kPrintf, 0x20e818))
                return;
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.charaChangeChara));
            r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340))));
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[5].ud[0] = sx((r[5].uw[0] + r[2].uw[0]) + 0x450c);
            r[2].ud[0] = sx(r[5].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_MEMBER(WeaponHave, element, call.ram, r[2].uw[0] + 0x16))));
            if (call.callGuest(8, 0x1dba060, 0x20e85c)) // Get_Main_EffectPtr (the dun overlay)
                return;
        effect:
            w.wepEffectPointer = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29ddb0);
            r[6].ud[0] = sx(w.wepEffectPointer);
            if (call.callGuest(8, kSprintf, 0x20e878))
                return;
        effectNamed:
            r[5].ud[0] = sx(w.wepEffectBuffer);
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xdc);
            if (call.callGuest(8, kLoad, 0x20e88c))
                return;
        effectRead:
            r[2].ud[0] = 1;
            goto out;
        }
    noSave:
        r[2].ud[0] = sx(0xffffffffu);
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x20e5b0, 0x20e5d8, 0x20e5e4, 0x20e5f8, 0x20e610, 0x20e638, 0x20e654, 0x20e668, 0x20e678, 0x20e68c,
               0x20e6b4, 0x20e6d0, 0x20e6e4, 0x20e6f4, 0x20e708, 0x20e730, 0x20e798, 0x20e7ac, 0x20e7bc, 0x20e7d0,
               0x20e7f8, 0x20e818, 0x20e85c, 0x20e878, 0x20e88c);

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
