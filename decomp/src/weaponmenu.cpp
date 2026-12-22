// The weapon menu's attach mode: the keys that move between its three columns and hand the rest to the screen in front.
// A word it clears each frame left guest RAM for the native world (world.h: weaponMenuAttachClear); this routine is its
// only reader and writer. The menu's own state stays in guest RAM (0x1D9EA72: the screen, 0x1D9EBE8: the column,
// 0x1D9EBE9: the row). The menu's weapon models (EnterWeaponModel, WeaponModelBuildFunc): their build buffer is native
// (world.h: weaponModelBuildBuffer); the effect read buffer after them is too (weaponEffectReadBuf); the menu's texture
// block is native too (menuTexBlock); the icons' texture is native (world.h: weaponIconTexture).
#include "dc/decomp/ps2float.h"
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
        constexpr uint32_t kPad = 0x1cbc540, kDown = 0x12b870, kSe = 0x22cef0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        bool attachScreen(uint64_t s) { return s == 8 || s == 0xa || s == 9 || s == 0xb; }
    }

    // void WeaponMenuAttachModeKey(): on the attach screens (8 to 11), the column moved right (button 10) or left
    // (5), wrapping over three; on a move, the row kept within the new column's rows (the table at 0x293308) and the
    // menu's cursor sound. Then the screen's own keys (8: the active weapon, 9: the weapon to attach, 10: the
    // attachment, 11: the tags), and when neither the row nor the screen changed, the cursor sound unless button
    // 0x20 is down.
    DC_FUNCTION(0x1ff850, "WeaponMenuAttachModeKey__Fv", void, WeaponMenuAttachModeKey, ())
    {
        Frame<0x40> frame;
        int screen = int16_t(wepMenu().screen);
        if (screen == 8 || screen == 10 || screen == 9 || screen == 11)
        {
            int column = int8_t(wepMenu().column);
            if (CGamePad_Down(kPad, 10))
            {
                wepMenu().column++;
                if (int8_t(wepMenu().column) >= 3)
                    wepMenu().column = 0;
            }
            if (CGamePad_Down(kPad, 5))
            {
                wepMenu().column--;
                if (int8_t(wepMenu().column) < 0)
                    wepMenu().column = 2;
            }
            int column2 = int8_t(wepMenu().column);
            if (column != column2)
            {
                int n = frame + 0x30;
                Float f = asFloat(*Pointer<uint32_t>(0x293310));
                *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293308);
                *Pointer<uint32_t>(n + 8) = f.bits;
                int n2 = (column2 << 2) + (frame + 0) + 48;
                if (int(*Pointer<uint32_t>(n2)) < int8_t(wepMenu().row))
                    wepMenu().row = *Pointer<uint8_t>(n2);
                ComMenuSePlay(0);
            }
        }
        int row = int8_t(wepMenu().row);
        int screen2 = int16_t(wepMenu().screen);
        world().weaponMenuAttachClear = 0;
        if (screen2 == 10)
            WeaponMenuAttachKey();
        else if (screen2 == 9)
            WeaponMenuAttachWepKey();
        else if (screen2 == 11)
            WeaponMenuTagKey();
        else if (screen2 == 8)
            WeaponMenuActWepKey();
        if (row == int8_t(wepMenu().row) && screen2 == int16_t(wepMenu().screen))
            return;
        if (CGamePad_Down(kPad, 32))
            return;
        ComMenuSePlay(0);
    }

    // int EnterWeaponModel(int chara, int part, int): the weapon menu's models for a character, only when the test
    // number (GetNowTestNo) is 1: the three background reads (GetReadBGFile 0, 1, 2); the menu's icons ("wepicon" from
    // the first read's 0x293A50 entries, kept native: world.h: weaponIconTexture); per model of the character (the
    // count at 0x292BA8 + 2 * chara, at most), its numbered file names ("w0%d" below 10, "w%d" from 10, "w01" / "w01d"
    // for none: prefixes from 0x293A30's table, .chr, .img, .mds) and its .chr in the menu's model data
    // (GetMenuWeaponModelData) when the first read holds it; the model build buffer (world.h: weaponModelBuildBuffer):
    // past the effect buffer (SetWepEffectMenuReadBuf, the third read) or past the second read; then
    // WeaponModelBuildFunc. 1.
    DC_ROUTINE(0x20d4c0, "EnterWeaponModel__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                     {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                     {17, 0x10}, {16, 0}};
        constexpr uint32_t kReadBG = 0x13ec60, kStrcpy = 0x105568, kStrcat = 0x1052f0, kSprintf = 0x105058;
        // The name steps: strcat(sp + buf, text), or sprintf(sp + buf, sp + buf, the number) when text is 0; next
        // is the step after (-1: the names are made).
        struct Step
        {
            uint32_t buf, text, ret;
            int next;
        };
        static constexpr Step kSteps[] = {
            {0x150, 0x29def8, 0x20d6e4, 1},  {0x150, 0, 0x20d6f8, 2},        {0x110, 0x29def8, 0x20d70c, 3},
            {0x110, 0, 0x20d720, 4},         {0x130, 0x29def8, 0x20d734, 5}, {0x130, 0, 0x20d748, 15},
            {0x150, 0x29df00, 0x20d770, 7},  {0x150, 0, 0x20d784, 8},        {0x110, 0x29df00, 0x20d798, 9},
            {0x110, 0, 0x20d7ac, 10},        {0x130, 0x29df00, 0x20d7c0, 11}, {0x130, 0, 0x20d7d4, 15},
            {0x150, 0x29df08, 0x20d7f0, 13}, {0x110, 0x29df08, 0x20d804, 14}, {0x130, 0x29df10, 0x20d818, 15},
            {0x150, 0x29df18, 0x20d82c, 16}, {0x110, 0x29df20, 0x20d840, 17}, {0x130, 0x29df28, 0x20d854, -1}};
        int s = 0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // 24 bytes from a table to sp + to.
        const auto copy24 = [&](uint32_t from, uint32_t to) {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(from);
            r[4].ud[0] = sx(call.sp() + to);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
            sq(call.ram, r[4].uw[0], &r[3]);
            *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        };
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
        };
        for (const Step &st : kSteps)
        {
            if (st.ret == call.from)
                goto stepDone;
            ++s;
        }
        switch (call.from)
        {
        case 0x20d500: goto read0;
        case 0x20d510: goto read1;
        case 0x20d520: goto read2;
        case 0x20d57c: goto tested;
        case 0x20d5a8: goto iconCopy;
        case 0x20d5f0: goto deleted;
        case 0x20d600: goto cleaned;
        case 0x20d618: goto iconsLoaded;
        case 0x20d634: goto icons;
        case 0x20d644: goto order;
        case 0x20d66c: goto dataReady;
        case 0x20d678: goto model;
        case 0x20d690: goto copied1;
        case 0x20d6a0: goto copied2;
        case 0x20d6b0: goto copied3;
        case 0x20d868: goto packed;
        case 0x20d880: goto stored;
        case 0x20d8a8: goto effect;
        case 0x20d8ec: goto built;
        default: break;
        }
        call.open(0x1a0, saves);
        r[17] = r[4];
        r[22] = r[5];
        r[4] = {};
        if (call.callGuest(8, kReadBG, 0x20d500)) // GetReadBGFile
            return;
    read0:
        r[30] = r[2];
        r[4].ud[0] = 1;
        if (call.callGuest(8, kReadBG, 0x20d510))
            return;
    read1:
        r[18] = r[2];
        r[4].ud[0] = 2;
        if (call.callGuest(8, kReadBG, 0x20d520))
            return;
    read2:
        r[19] = r[2];
        copy24(0x293a10, 0xa0);
        r[23].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292ba8u + r[3].uw[0]);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0]}));
        copy24(0x293a30, 0xc0);
        if (call.callGuest(8, 0x20d1c0, 0x20d57c)) // GetNowTestNo
            return;
    tested:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = sx(0x293a50);
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[3].ud[0] = 2;
            for (;;)
            {
            iconCopy:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x20d5a8))
                    return;
            }
            call.ctx->fu[2] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0]) = call.ctx->fu[2];
            r[5].ud[0] = sx(world().menuTexBlock);
            local(0x174) = r[5].uw[0];
            local(0x180) = r[5].uw[0];
            r[2].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[18].uw[0]));
            local(0x17c) = r[2].uw[0];
            textures();
            if (call.callGuest(8, 0x133700, 0x20d5f0)) // CTextureManager::DeleteTextureBlock
                return;
        deleted:
            textures();
            if (call.callGuest(8, 0x133a60, 0x20d600)) // CTextureManager::CleanUpTextureList
                return;
        cleaned:
            textures();
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0x170);
            if (call.callGuest(8, 0x1340c0, 0x20d618)) // CTextureManager::LoadTextureBlockEX
                return;
        iconsLoaded:
            textures();
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29def0); // "wepicon"
            r[6].ud[0] = sx(world().menuTexBlock);
            if (call.callGuest(8, 0x1312d0, 0x20d634)) // CTextureManager::GetTexture
                return;
        icons:
            world().weaponIconTexture = r[2].uw[0];
            r[3] = {};
            goto orderTest;
            for (;;)
            {
            order:
                r[2].ud[0] = sx(r[3].uw[0] + call.sp());
                *Ptr<uint8_t>{call.ram, r[2].uw[0] + 0xe0} = static_cast<uint8_t>(r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + 1);
            orderTest:
                r[16].ud[0] = static_cast<uint64_t>(sd(r[20].ud[0] << 48) >> 48);
                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20d644))
                    return;
            }
            if (call.callGuest(8, 0x20d3d0, 0x20d66c)) // InitMenuWeaponModelData
                return;
        dataReady:
            r[20] = {};
            goto modelTest;
            for (;;)
            {
            model:
                r[2].ud[0] = sx(r[23].uw[0] + call.sp());
                r[21].ud[0] = sx(word(call, r[2].uw[0] + 0xc0));
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[5] = r[21];
                if (call.callGuest(8, kStrcpy, 0x20d690))
                    return;
            copied1:
                r[4].ud[0] = sx(call.sp() + 0x130);
                r[5] = r[21];
                if (call.callGuest(8, kStrcpy, 0x20d6a0))
                    return;
            copied2:
                r[4].ud[0] = sx(call.sp() + 0x150);
                r[5] = r[21];
                if (call.callGuest(8, kStrcpy, 0x20d6b0))
                    return;
            copied3:
                r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                r[21].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0xe0}));
                r[1].ud[0] = sd(r[21].ud[0]) < 0 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[21].ud[0]) < 10 ? 1 : 0;
                    s = 0; // "w0%d"
                    if (r[1].ud[0] != 0)
                        goto stepRun;
                }
                r[2].ud[0] = sd(r[21].ud[0]) < 10 ? 1 : 0;
                s = r[2].ud[0] != 0 ? 12 : 6; // "w01" / "w01d" for none, else "w%d"
            stepRun:
                r[4].ud[0] = sx(call.sp() + kSteps[s].buf);
                if (kSteps[s].text != 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = sx(kSteps[s].text);
                    if (call.callGuest(8, kStrcat, kSteps[s].ret))
                        return;
                }
                else
                {
                    r[5] = r[4];
                    r[6] = r[21];
                    if (call.callGuest(8, kSprintf, kSteps[s].ret))
                        return;
                }
            stepDone:
                s = kSteps[s].next;
                if (s >= 0)
                    goto stepRun;
                r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[30].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x150);
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x20d868)) // GetPackFile
                    return;
            packed:
                r[5] = r[2];
                if (r[5].ud[0] != 0)
                {
                    r[4] = r[20];
                    if (call.callGuest(8, 0x20d3b0, 0x20d880)) // GetMenuWeaponModelData
                        return;
                stored:
                    DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[2].uw[0]) = r[5].uw[0];
                }
                r[20].ud[0] = sx(r[20].uw[0] + 1);
            modelTest:
                r[2].ud[0] = sd(r[20].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20d678))
                    return;
            }
            if (r[19].ud[0] == 0)
            {
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ReadBGRequest, size, call.ram, r[18].uw[0])) >> 4) << 4);
                r[2].ud[0] = sx((DC_FIELD(ReadBGRequest, data, call.ram, r[18].uw[0]) + r[3].uw[0]) + 0x10);
            }
            else
            {
                r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[19].uw[0]));
                if (call.callGuest(8, 0x20d0a0, 0x20d8a8)) // SetWepEffectMenuReadBuf
                    return;
            effect:
                r[1].ud[0] = 0x2d010;
                r[2].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[19].uw[0]) + r[1].uw[0]);
            }
            w.weaponModelBuildBuffer = r[2].uw[0];
            r[4] = r[17];
            r[5] = r[22];
            if (call.callGuest(8, 0x20d930, 0x20d8ec)) // WeaponModelBuildFunc
                return;
        }
    built:
        r[2].ud[0] = 1;
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x20d4c0, 0x20d500, 0x20d510, 0x20d520, 0x20d57c, 0x20d5a8, 0x20d5f0, 0x20d600, 0x20d618, 0x20d634,
               0x20d644, 0x20d66c, 0x20d678, 0x20d690, 0x20d6a0, 0x20d6b0, 0x20d6e4, 0x20d6f8, 0x20d70c, 0x20d720,
               0x20d734, 0x20d748, 0x20d770, 0x20d784, 0x20d798, 0x20d7ac, 0x20d7c0, 0x20d7d4, 0x20d7f0, 0x20d804,
               0x20d818, 0x20d82c, 0x20d840, 0x20d854, 0x20d868, 0x20d880, 0x20d8a8, 0x20d8ec);

    // void WeaponModelBuildFunc(int chara, int block): the weapon menu's models built (its log lines printed):
    // the model references reset; the icons' texture block (0x293A80's entry, this block) reloaded; the weapon
    // buffer (0x1D90410: from the model build buffer, world.h: weaponModelBuildBuffer, 0xEC00 bytes) holds the
    // character's two default models (GetMenuWeaponModelData 0 and 1, BtGetWeaponNamePath2, LoadPackData3 at
    // 0x1D91630 and 0x1D927E0) then, for each of the character's ten weapon slots (menuUserStatus's + 0xAA8 * chara +
    // 0x450C, 248 apart), its model: none (-2, -1) for an empty slot or a kind past 256; the default's kinds (the
    // kind less the default weapon, 0 or 1) shared; an already loaded kind's model (GetMenuWeaponModelInfo, ten)
    // shared; else the kind's pack loaded at the next 0x11B0 step (a missing pack logged and skipped). The effect
    // read buffer after it (weaponEffectReadBuf: the build buffer + 0xEC010, MenuCalcBufAlignment).
    DC_FUNCTION(0x20d930, "WeaponModelBuildFunc__Fii", void, WeaponModelBuildFunc, (int chara, int block))
    {
        Frame<0xf0> frame;
        World &w = world();
        int n, n3, defaultWeaponNo, i, menuWeaponModelData, menuWeaponModelData2, i2, weaponId, n4, n5;
        int i3, kind, menuWeaponModelData3;
        uint64_t n2;
        Pointer<WeaponHave> weaponHave;
        Pointer<MenuWeaponModelRef> menuWeaponModelInfo;
        at_104698(0x29df50);
        InitMenuWeaponModelReference();
        n = frame + 0x90;
        n2 = *Pointer<uint64_t>(0x293a90);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293a80);
        *Pointer<uint64_t>(n + 16) = n2;
        Member(TextureFileEntry, slot, frame + 0x94) = block;
        CTextureManager_DeleteTextureBlock(0x1c75870, block);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x90);
        at_104698(0x29df70);
        menuExCashBuffer().base = w.weaponModelBuildBuffer;
        menuExCashBuffer().size = 60416;
        menuExCashBuffer().used = 0;
        n3 = w.menuUserStatus + chara * 2728 + 17676;
        defaultWeaponNo = GetDefaultWeaponNo(chara);
        i = 2;
        menuWeaponModelData = GetMenuWeaponModelData(0);
        BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara, 0);
        CCharacter_LoadPackData3(0x1d91630, *Pointer<uint32_t>(menuWeaponModelData), frame + 0xd0, 0x1d90410, block, 0x1d90410, 1, 0);
        menuWeaponModelData2 = GetMenuWeaponModelData(1);
        BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara, 1);
        CCharacter_LoadPackData3(0x1d927e0, *Pointer<uint32_t>(menuWeaponModelData2), frame + 0xd0, 0x1d90410, block, 0x1d90410, 1, 0);
        for (i2 = 0; turn(i2 < 10); i2++)
        {
            weaponHave = Pointer<WeaponHave>(n3 + (((i2 << 5) - i2) << 3));
            if (!weaponHave)
                SetMenuWeaponModelReference(i2, -2, -1);
            else
            {
                weaponId = int16_t(weaponHave->weaponId);
                if (weaponId < 257)
                    SetMenuWeaponModelReference(i2, -2, -1);
                else
                {
                    n4 = weaponId - defaultWeaponNo;
                    if (uint32_t(n4) < 2)
                        SetMenuWeaponModelReference(i2, n4, n4);
                    else
                    {
                        n5 = 0;
                        i3 = 0;
                        for (;;)
                        {
                            if (i3 >= 10)
                                goto L1;
                            loopTurned();
                            menuWeaponModelInfo = Pointer<MenuWeaponModelRef>(GetMenuWeaponModelInfo(i3));
                            kind = menuWeaponModelInfo->kind;
                            if (kind == n4)
                                break;
                            i3++;
                        }
                        n5 = 1;
                        SetMenuWeaponModelReference(i2, menuWeaponModelInfo->model, kind);
                    L1:
                        if (!n5)
                        {
                            menuWeaponModelData3 = GetMenuWeaponModelData(n4);
                            if (!*Pointer<uint32_t>(menuWeaponModelData3))
                                at_104698(0x29df90);
                            else
                            {
                                BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara, n4);
                                CCharacter_LoadPackData3(i * 4528 + 0x1d91630, *Pointer<uint32_t>(menuWeaponModelData3), frame + 0xd0, 0x1d90410, block, 0x1d90410, 1, 0);
                                SetMenuWeaponModelReference(i2, i, n4);
                                i++;
                            }
                        }
                    }
                }
            }
        }
        w.weaponEffectReadBuf = w.weaponModelBuildBuffer + 0xec010;
        w.weaponEffectReadBuf = MenuCalcBufAlignment(w.weaponEffectReadBuf);
        at_104698(0x29dfb0);
        at_104698(0x29dfd0);
        at_104698(0x29dff0);
        at_104698(0x29e010);
        at_104698(0x29e030);
    }

    // int WeaponSelectKey(): the weapon menu's keys: the weapon chosen, equipped, repaired, levelled up, its effects
    // read (weaponEffectReadBuf).
    DC_ROUTINE(0x1fdf20, "WeaponSelectKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fdf7c: goto L1fdf7c;
        case 0x1fe1d8: goto L1fe1d8;
        case 0x1feb84: goto L1feb84;
        case 0x1fed30: goto L1fed30;
        case 0x1feecc: goto L1feecc;
        case 0x1ff044: goto L1ff044;
        case 0x1ff244: goto L1ff244;
        case 0x1ff3a8: goto L1ff3a8;
        case 0x1fdf94: goto L1fdf94;
        case 0x1fdfd0: goto L1fdfd0;
        case 0x1fe00c: goto L1fe00c;
        case 0x1fe020: goto L1fe020;
        case 0x1fe05c: goto L1fe05c;
        case 0x1fe064: goto L1fe064;
        case 0x1fe0a0: goto L1fe0a0;
        case 0x1fe0d0: goto L1fe0d0;
        case 0x1fe108: goto L1fe108;
        case 0x1fe12c: goto L1fe12c;
        case 0x1fe14c: goto L1fe14c;
        case 0x1fe198: goto L1fe198;
        case 0x1fe1e0: goto L1fe1e0;
        case 0x1fe1f0: goto L1fe1f0;
        case 0x1fe208: goto L1fe208;
        case 0x1fe250: goto L1fe250;
        case 0x1fe26c: goto L1fe26c;
        case 0x1fe298: goto L1fe298;
        case 0x1fe2c8: goto L1fe2c8;
        case 0x1fe304: goto L1fe304;
        case 0x1fe320: goto L1fe320;
        case 0x1fe33c: goto L1fe33c;
        case 0x1fe36c: goto L1fe36c;
        case 0x1fe4bc: goto L1fe4bc;
        case 0x1fe830: goto L1fe830;
        case 0x1fe88c: goto L1fe88c;
        case 0x1fe988: goto L1fe988;
        case 0x1fea7c: goto L1fea7c;
        case 0x1feb24: goto L1feb24;
        case 0x1fe39c: goto L1fe39c;
        case 0x1fe3f8: goto L1fe3f8;
        case 0x1fe430: goto L1fe430;
        case 0x1fe4a0: goto L1fe4a0;
        case 0x1fe4a8: goto L1fe4a8;
        case 0x1fe4b4: goto L1fe4b4;
        case 0x1fe4e4: goto L1fe4e4;
        case 0x1fe4f0: goto L1fe4f0;
        case 0x1fe500: goto L1fe500;
        case 0x1fe510: goto L1fe510;
        case 0x1fe630: goto L1fe630;
        case 0x1fe660: goto L1fe660;
        case 0x1fe704: goto L1fe704;
        case 0x1fe734: goto L1fe734;
        case 0x1fe828: goto L1fe828;
        case 0x1fe884: goto L1fe884;
        case 0x1fe89c: goto L1fe89c;
        case 0x1fe8b0: goto L1fe8b0;
        case 0x1fe8d8: goto L1fe8d8;
        case 0x1fe8f4: goto L1fe8f4;
        case 0x1fe900: goto L1fe900;
        case 0x1fe90c: goto L1fe90c;
        case 0x1fe92c: goto L1fe92c;
        case 0x1fe964: goto L1fe964;
        case 0x1fe980: goto L1fe980;
        case 0x1fe99c: goto L1fe99c;
        case 0x1fe9c8: goto L1fe9c8;
        case 0x1fe9e4: goto L1fe9e4;
        case 0x1fea10: goto L1fea10;
        case 0x1fea4c: goto L1fea4c;
        case 0x1fea74: goto L1fea74;
        case 0x1fea98: goto L1fea98;
        case 0x1feaf4: goto L1feaf4;
        case 0x1feb1c: goto L1feb1c;
        case 0x1feb44: goto L1feb44;
        case 0x1feb60: goto L1feb60;
        case 0x1feb7c: goto L1feb7c;
        case 0x1feba4: goto L1feba4;
        case 0x1febb8: goto L1febb8;
        case 0x1febcc: goto L1febcc;
        case 0x1fec08: goto L1fec08;
        case 0x1fec44: goto L1fec44;
        case 0x1fec54: goto L1fec54;
        case 0x1fec6c: goto L1fec6c;
        case 0x1fec84: goto L1fec84;
        case 0x1fec98: goto L1fec98;
        case 0x1fecac: goto L1fecac;
        case 0x1fecc8: goto L1fecc8;
        case 0x1fed14: goto L1fed14;
        case 0x1fed1c: goto L1fed1c;
        case 0x1fed28: goto L1fed28;
        case 0x1fed44: goto L1fed44;
        case 0x1fed9c: goto L1fed9c;
        case 0x1fedc8: goto L1fedc8;
        case 0x1fedf0: goto L1fedf0;
        case 0x1fee24: goto L1fee24;
        case 0x1fee4c: goto L1fee4c;
        case 0x1fee7c: goto L1fee7c;
        case 0x1fee98: goto L1fee98;
        case 0x1feec4: goto L1feec4;
        case 0x1feee0: goto L1feee0;
        case 0x1fef3c: goto L1fef3c;
        case 0x1fef58: goto L1fef58;
        case 0x1fef84: goto L1fef84;
        case 0x1fefb0: goto L1fefb0;
        case 0x1ff014: goto L1ff014;
        case 0x1ff03c: goto L1ff03c;
        case 0x1ff04c: goto L1ff04c;
        case 0x1ff060: goto L1ff060;
        case 0x1ff070: goto L1ff070;
        case 0x1ff088: goto L1ff088;
        case 0x1ff0b8: goto L1ff0b8;
        case 0x1ff124: goto L1ff124;
        case 0x1ff160: goto L1ff160;
        case 0x1ff1a4: goto L1ff1a4;
        case 0x1ff178: goto L1ff178;
        case 0x1ff258: goto L1ff258;
        case 0x1ff2b4: goto L1ff2b4;
        case 0x1ff2d0: goto L1ff2d0;
        case 0x1ff2fc: goto L1ff2fc;
        case 0x1ff328: goto L1ff328;
        case 0x1ff378: goto L1ff378;
        case 0x1ff3a0: goto L1ff3a0;
        case 0x1ff3bc: goto L1ff3bc;
        case 0x1ff400: goto L1ff400;
        case 0x1ff414: goto L1ff414;
        case 0x1ff458: goto L1ff458;
        case 0x1ff46c: goto L1ff46c;
        case 0x1ff48c: goto L1ff48c;
        case 0x1ff4c8: goto L1ff4c8;
        case 0x1ff4f4: goto L1ff4f4;
        case 0x1ff528: goto L1ff528;
        case 0x1ff540: goto L1ff540;
        case 0x1ff684: goto L1ff684;
        default: break;
        }
        call.open(0x180, saves);
        r[16] = {};
        r[17].ud[0] = 6;
        r[1].ud[0] = 0x1da0000;
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29d9c0;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1fdf7c: goto L1fdf7c;
                case 0x1fe1d8: goto L1fe1d8;
                case 0x1feb84: goto L1feb84;
                case 0x1fed30: goto L1fed30;
                case 0x1feecc: goto L1feecc;
                case 0x1ff044: goto L1ff044;
                case 0x1ff244: goto L1ff244;
                case 0x1ff3a8: goto L1ff3a8;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1fdf7c:
            r[19] = {};
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x8000;
            if (call.callGuest(8, 0x12b870, 0x1fdf94)) // CGamePad::Down
                return;
        L1fdf94:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(r[2].uw[0]);
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x2000;
            if (call.callGuest(8, 0x12b870, 0x1fdfd0)) // CGamePad::Down
                return;
        L1fdfd0:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(r[2].uw[0]);
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x1fe00c)) // CGamePad::Down
                return;
        L1fe00c:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x1fe020)) // ComMenuSePlay
                    return;
            L1fe020:
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).openMode));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L1fe080;
                }
                else
                {
                    r[2].ud[0] = sx(world().menuMode);
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().menuTexBlock);
                        if (call.callGuest(8, 0x22d0e0, 0x1fe05c)) // MenuTextureReload
                            return;
                    L1fe05c:
                        if (call.callGuest(8, 0x22a6b0, 0x1fe064)) // DngActiveWeaponTextureCopy
                            return;
                    }
                L1fe064:
                    world().battleMenuFlag = 0x12;
                    r[2].ud[0] = 2;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).stepFrames = 0;
                }
            L1fe080:
                r[19].ud[0] = 1;
            }
            else
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x1fe0a0)) // CGamePad::Down
                    return;
            L1fe0a0:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).openMode));
                    if (r[2].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[1].ud[0] = 0x1da0000;
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                        if (call.callGuest(8, 0x1f3da0, 0x1fe0d0)) // GetDefaultWeaponNo
                            return;
                    L1fe0d0:
                        r[1].ud[0] = 0x1da0000;
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                        r[4].ud[0] = sx(((r[4].uw[0] << 5) - r[4].uw[0]) << 3);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CharaWeapons, weapons[0].weaponId, call.ram, world().menuWeapon + r[4].uw[0])));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22cef0, 0x1fe108)) // ComMenuSePlay
                                return;
                        L1fe108:
                            goto L1fe12c;
                        }
                        r[4].ud[0] = 1;
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).screen = static_cast<uint16_t>(r[4].uw[0]);
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).boardCursor = 0;
                        if (call.callGuest(8, 0x22cef0, 0x1fe12c)) // ComMenuSePlay
                            return;
                    }
                L1fe12c:
                    r[19].ud[0] = 1;
                }
            }
            if (r[19].ud[0] == 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0xa;
                if (call.callGuest(8, 0x12b870, 0x1fe14c)) // CGamePad::Down
                    return;
            L1fe14c:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).character = static_cast<uint8_t>(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character))) < 6 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).character = static_cast<uint8_t>(0);
                    }
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 5;
                if (call.callGuest(8, 0x12b870, 0x1fe198)) // CGamePad::Down
                    return;
            L1fe198:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).character = static_cast<uint8_t>(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[2].ud[0] = sx(r[17].uw[0] - 0x1);
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).character = static_cast<uint8_t>(r[2].uw[0]);
                        goto L1ff48c;
                    L1fe1d8:
                        if (call.callGuest(8, 0x1f3f00, 0x1fe1e0)) // GetNowSelectWeapon
                            return;
                    L1fe1e0:
                        r[17] = r[2];
                        r[4] = r[17];
                        if (call.callGuest(8, 0x1fbeb0, 0x1fe1f0)) // NowWeaponStatusValue
                            return;
                    L1fe1f0:
                        r[19] = r[2];
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x1000;
                        if (call.callGuest(8, 0x12b870, 0x1fe208)) // CGamePad::Down
                            return;
                    L1fe208:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[4].ud[0] = sx(wepMenu(call.ram).boardCursor);
                            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[1].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[4].uw[0] - 0x1);
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).boardCursor = r[2].uw[0];
                                    goto L1fe258;
                                }
                            }
                            r[5] = r[19];
                            if (call.callGuest(8, 0x1fde70, 0x1fe250)) // WeaponMenuKastumSelectUp
                                return;
                        L1fe250:
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardCursor = r[2].uw[0];
                        }
                    L1fe258:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x4000;
                        if (call.callGuest(8, 0x12b870, 0x1fe26c)) // CGamePad::Down
                            return;
                    L1fe26c:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                            r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(r[3].uw[0] + 0x1);
                                r[5] = r[19];
                                if (call.callGuest(8, 0x1fded0, 0x1fe298)) // WeaponMenuKastumSelectDown
                                    return;
                            L1fe298:
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).boardCursor = r[2].uw[0];
                                goto L1fe2b4;
                            }
                            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardCursor = r[2].uw[0];
                        }
                    L1fe2b4:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x2000;
                        if (call.callGuest(8, 0x12b870, 0x1fe2c8)) // CGamePad::Down
                            return;
                    L1fe2c8:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(0xc);
                                r[2].ud[0] = 1;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).yesNoChoice = static_cast<uint8_t>(r[2].uw[0]);
                                r[4] = {};
                                if (call.callGuest(8, 0x22cef0, 0x1fe304)) // ComMenuSePlay
                                    return;
                            L1fe304:
                                goto L1ff48c;
                            }
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x40;
                        if (call.callGuest(8, 0x12b870, 0x1fe320)) // CGamePad::Down
                            return;
                    L1fe320:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                            r[4] = r[17];
                            if (call.callGuest(8, 0x1fbeb0, 0x1fe33c)) // NowWeaponStatusValue
                                return;
                        L1fe33c:
                            r[1].ud[0] = 0x1da0000;
                            r[4].ud[0] = sx(wepMenu(call.ram).boardCursor);
                            r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                                goto L1ff48c;
                            r[2].ud[0] = 0x2a0000;
                            r[3].ud[0] = 0x29d9a0;
                            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
                            {
                                const uint32_t target = r[2].uw[0];
                                if (call.checkpoint(8, target))
                                    return;
                                if (call.jump(target))
                                    return;
                                switch (target)
                                {
                                case 0x1fe36c: goto L1fe36c;
                                case 0x1fe4bc: goto L1fe4bc;
                                case 0x1fe830: goto L1fe830;
                                case 0x1fe88c: goto L1fe88c;
                                case 0x1fe988: goto L1fe988;
                                case 0x1fea7c: goto L1fea7c;
                                case 0x1feb24: goto L1feb24;
                                default: break;
                                }
                                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                return;
                            }
                        L1fe36c:
                            r[5].ud[0] = sx(world().menuUserStatus);
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                            r[2].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[3].uw[0] << 2) + r[5].uw[0]) + 0x42c8)) & 0x20;
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1fe39c)) // ComMenuSePlay
                                    return;
                            L1fe39c:
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                r[2].ud[0] = 3;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                goto L1ff48c;
                            }
                            r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                            r[4].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
                            r[2].ud[0] = 0xa;
                            if (r[4].ud[0] == r[2].ud[0])
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                r[2].ud[0] = 4;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1fe3f8)) // ComMenuSePlay
                                    return;
                            L1fe3f8:
                                goto L1ff48c;
                            }
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[5].uw[0])));
                            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[2].ud[0] = 0xb;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                r[4].ud[0] = 2;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[4].uw[0]);
                                if (call.callGuest(8, 0x22cef0, 0x1fe430)) // ComMenuSePlay
                                    return;
                            L1fe430:
                                goto L1ff48c;
                            }
                            byte(call, (r[3].uw[0] + r[5].uw[0]) + 0x4340) = static_cast<uint8_t>(r[19].uw[0]);
                            world().weaponSelectWave = 0;
                            r[3].ud[0] = 5;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).step = static_cast<uint16_t>(r[3].uw[0]);
                            r[2].ud[0] = sx(world().menuUserStatus);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                            r[2].ud[0] = sx(world().menuMode);
                            if (r[2].ud[0] == 0)
                            {
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x1da0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                    if (r[2].ud[0] == r[3].ud[0])
                                        goto L1fe498;
                                }
                                r[3].ud[0] = 3;
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x1da0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                    L1fe498:
                                        if (call.callGuest(8, 0x13ecc0, 0x1fe4a0)) // StartReadBG
                                            return;
                                    L1fe4a0:
                                        if (call.callGuest(8, 0x20d0b0, 0x1fe4a8)) // DngWepEffectReadStart
                                            return;
                                    }
                                }
                            }
                        L1fe4a8:
                            r[4].ud[0] = 0x17;
                            if (call.callGuest(8, 0x22cef0, 0x1fe4b4)) // ComMenuSePlay
                                return;
                        L1fe4b4:
                            goto L1ff48c;
                        L1fe4bc:
                            r[2].ud[0] = 0xa;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardCursor = 0;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).column = static_cast<uint8_t>(0);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[17].uw[0])));
                            if (call.callGuest(8, 0x20d090, 0x1fe4e4)) // SetOldEffectKind
                                return;
                        L1fe4e4:
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                            if (call.callGuest(8, 0x231f10, 0x1fe4f0)) // GetWeaponHoleNum
                                return;
                        L1fe4f0:
                            r[17] = r[2];
                            r[4].ud[0] = sx(world().saveDataPtr);
                            if (call.callGuest(8, 0x157b40, 0x1fe500)) // CSaveData::GetMenuCursor
                                return;
                        L1fe500:
                            r[19] = r[2];
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22f760, 0x1fe510)) // PersonalRetMax
                                return;
                        L1fe510:
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuCursor, reset, call.ram, r[19].uw[0])));
                            if (r[3].ud[0] == 0)
                            {
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuCursor, screen[2], call.ram, r[19].uw[0])));
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                                r[1].ud[0] = 0x1da0000;
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                                r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                                if (r[3].ud[0] == 0)
                                {
                                    r[1].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                        goto L1fe554;
                                }
                                r[3].ud[0] = 0xa;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                            L1fe554:
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuCursor, cursor[2], call.ram, r[19].uw[0])));
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).boardCursor = r[3].uw[0];
                                r[1].ud[0] = 0x1da0000;
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                                r[3].ud[0] = 0xb;
                                if (r[4].ud[0] == r[3].ud[0])
                                    goto L1fe758;
                                r[3].ud[0] = 8;
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    r[3].ud[0] = 0xa;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 9;
                                        if (r[4].ud[0] != r[3].ud[0])
                                        {
                                            goto L1fe758;
                                        }
                                        r[4].ud[0] = sx(r[17].uw[0] - 0x1);
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                        if (r[1].ud[0] == 0)
                                            goto L1fe758;
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[4].uw[0];
                                        goto L1fe758;
                                    }
                                    r[1].ud[0] = 0x1da0000;
                                    r[4].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                    r[3].ud[0] = 5;
                                    bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                                    if (r[3].ud[0] == 0)
                                    {
                                        call.ctx->pc = 0x1fe5e0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                    }
                                    r[3].ud[0] = call.ctx->lo;
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).boardScroll = r[3].uw[0];
                                    r[3].ud[0] = 5;
                                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                    if (r[3].ud[0] == 0)
                                    {
                                        call.ctx->pc = 0x1fe600; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                    }
                                    r[3].ud[0] = call.ctx->lo;
                                    r[4].ud[0] = sx(r[3].uw[0] - 0x4);
                                    r[1].ud[0] = 0x1da0000;
                                    r[3].ud[0] = sx(wepMenu(call.ram).boardScroll);
                                    r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                    if (r[1].ud[0] == 0)
                                        goto L1fe758;
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).boardScroll = r[4].uw[0];
                                    goto L1fe644;
                                    for (;;)
                                    {
                                    L1fe630:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor - 0x5);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[3].uw[0];
                                    L1fe644:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sd(r[2].ud[0]) < sd(sx(wepMenu(call.ram).boardCursor)) ? 1 : 0;
                                        if (r[3].ud[0] == 0)
                                            break;
                                        if (call.checkpoint(32, 0x1fe630))
                                            return;
                                    }
                                    goto L1fe674;
                                    for (;;)
                                    {
                                    L1fe660:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor + 0x5);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[3].uw[0];
                                    L1fe674:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                        if (sd(r[3].ud[0]) >= 0)
                                            break;
                                        if (call.checkpoint(32, 0x1fe660))
                                            return;
                                    }
                                    goto L1fe758;
                                }
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).boardCursor = 0;
                            }
                            else
                            {
                                r[1].ud[0] = 0x1da0000;
                                r[4].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                r[3].ud[0] = 5;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                                if (r[3].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x1fe6b4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[3].ud[0] = call.ctx->lo;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).boardScroll = r[3].uw[0];
                                r[3].ud[0] = 5;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                if (r[3].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x1fe6d4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[3].ud[0] = call.ctx->lo;
                                r[4].ud[0] = sx(r[3].uw[0] - 0x4);
                                r[1].ud[0] = 0x1da0000;
                                r[3].ud[0] = sx(wepMenu(call.ram).boardScroll);
                                r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).boardScroll = r[4].uw[0];
                                    goto L1fe718;
                                    for (;;)
                                    {
                                    L1fe704:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor - 0x5);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[3].uw[0];
                                    L1fe718:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sd(r[2].ud[0]) < sd(sx(wepMenu(call.ram).boardCursor)) ? 1 : 0;
                                        if (r[3].ud[0] == 0)
                                            break;
                                        if (call.checkpoint(32, 0x1fe704))
                                            return;
                                    }
                                    goto L1fe748;
                                    for (;;)
                                    {
                                    L1fe734:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor + 0x5);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[3].uw[0];
                                    L1fe748:
                                        r[1].ud[0] = 0x1da0000;
                                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                        if (sd(r[3].ud[0]) >= 0)
                                            break;
                                        if (call.checkpoint(32, 0x1fe734))
                                            return;
                                    }
                                }
                            }
                        L1fe758:
                            if (sd(r[17].ud[0]) <= 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).attachPicked = static_cast<uint8_t>(0);
                            }
                            else
                            {
                                r[3].ud[0] = 1;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).attachPicked = static_cast<uint8_t>(r[3].uw[0]);
                            }
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                            if (sd(r[3].ud[0]) < 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).boardCursor = 0;
                            }
                            r[3].ud[0] = 5;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                            if (r[3].ud[0] == 0)
                            {
                                call.ctx->pc = 0x1fe7a4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                            }
                            r[5].ud[0] = call.ctx->lo;
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(wepMenu(call.ram).boardScroll);
                            r[2].ud[0] = sx(0x7fu - (((r[3].uw[0] << 2) + r[3].uw[0]) << 3));
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardListY = bozo::ps2f::fromInt(r[2].uw[0]);
                            r[1].ud[0] = 0x1da0000;
                            f[1] = bozo::fmul(call.ctx, 0x42e40000u, bozo::ps2f::fromInt(wepMenu(call.ram).boardScroll));
                            f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[5].uw[0]));
                            r[2].ud[0] = 0x430c0000;
                            f[0] = bozo::fadd(call.ctx, r[2].uw[0], f[1]);
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardThumbY = f[0];
                            r[4].ud[0] = 1;
                            if (call.callGuest(8, 0x22cef0, 0x1fe828)) // ComMenuSePlay
                                return;
                        L1fe828:
                            goto L1ff48c;
                        L1fe830:
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).screen = static_cast<uint16_t>(2);
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).column = static_cast<uint8_t>(1);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[17].uw[0])));
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).elemChoice = static_cast<uint8_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1da0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
                            if (sd(r[2].ud[0]) >= 0)
                            {
                                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                    goto L1fe878;
                            }
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).elemChoice = static_cast<uint8_t>(0);
                        L1fe878:
                            r[4].ud[0] = 1;
                            if (call.callGuest(8, 0x22cef0, 0x1fe884)) // ComMenuSePlay
                                return;
                        L1fe884:
                            goto L1ff48c;
                        L1fe88c:
                            r[4].ud[0] = 0xb1;
                            r[5].ud[0] = sx(world().menuItems);
                            if (call.callGuest(8, 0x232130, 0x1fe89c)) // GetNowItemNum
                                return;
                        L1fe89c:
                            if (sd(r[2].ud[0]) <= 0)
                            {
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1fe8b0)) // ComMenuSePlay
                                    return;
                            L1fe8b0:
                                goto L1ff48c;
                            }
                            r[1].ud[0] = 0x1da0000;
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                            r[4].ud[0] = sx(world().menuUserStatus);
                            r[5].ud[0] = 0xb1;
                            r[7].ud[0] = 4;
                            r[8] = r[17];
                            if (call.callGuest(8, 0x20c3e0, 0x1fe8d8)) // ItemUseFunc
                                return;
                        L1fe8d8:
                            r[4].ud[0] = 2;
                            if (r[2].ud[0] == r[4].ud[0])
                            {
                                r[4].ud[0] = 0xb1;
                                r[5].ud[0] = sx(world().menuItems);
                                if (call.callGuest(8, 0x2321c0, 0x1fe8f4)) // DeleteItemAfterUseItem
                                    return;
                            L1fe8f4:
                                r[4].ud[0] = 0x18;
                                if (call.callGuest(8, 0x22cef0, 0x1fe900)) // ComMenuSePlay
                                    return;
                            L1fe900:
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                                if (call.callGuest(8, 0x1f3dc0, 0x1fe90c)) // IsDefaultWeapon
                                    return;
                            L1fe90c:
                                if (sd(r[2].ud[0]) >= 0)
                                {
                                    r[4].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 56) >> 56);
                                    r[5].ud[0] = 1;
                                    r[6] = r[5];
                                    if (call.callGuest(8, 0x20d470, 0x1fe92c)) // SetMenuWeaponModelReference
                                        return;
                                }
                            L1fe92c:
                                r[3].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 56) >> 56);
                                r[2].ud[0] = 0x11b0;
                                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                r[2].ud[0] = 0x1d90000;
                                r[6].ud[0] = sx(0x1d91630u + r[3].uw[0]);
                                r[2].ud[0] = 0x1db0000;
                                r[4].ud[0] = 0x1daa8e0;
                                r[5] = r[17];
                                r[7].ud[0] = sx(w.weaponEffectReadBuf);
                                r[8].ud[0] = sx(w.itemMenuTexBlock);
                                if (call.callGuest(8, 0x236d00, 0x1fe964)) // CWeaponLevelUp::WepRecover
                                    return;
                            L1fe964:
                                r[2].ud[0] = 0xa;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                goto L1ff48c;
                            }
                            if (call.callGuest(8, 0x22cef0, 0x1fe980)) // ComMenuSePlay
                                return;
                        L1fe980:
                            goto L1ff48c;
                        L1fe988:
                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                            r[1].ud[0] = 0x1da0000;
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                            if (call.callGuest(8, 0x1f3da0, 0x1fe99c)) // GetDefaultWeaponNo
                                return;
                        L1fe99c:
                            if (r[19].ud[0] == r[2].ud[0])
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                r[2].ud[0] = 7;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1fe9c8)) // ComMenuSePlay
                                    return;
                            L1fe9c8:
                                goto L1ff48c;
                            }
                            r[2].ud[0] = 0x10c;
                            if (r[19].ud[0] == r[2].ud[0])
                            {
                                if (call.callGuest(8, 0x20bf80, 0x1fe9e4)) // GetMenuHebikiriFlag
                                    return;
                            L1fe9e4:
                                if (r[2].ud[0] == 0)
                                {
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                    r[2].ud[0] = 5;
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                    r[4].ud[0] = 2;
                                    if (call.callGuest(8, 0x22cef0, 0x1fea10)) // ComMenuSePlay
                                        return;
                                L1fea10:
                                    goto L1ff48c;
                                }
                            }
                            r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[17].uw[0])))) < 99 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                r[2].ud[0] = 8;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1fea4c)) // ComMenuSePlay
                                    return;
                            L1fea4c:
                                goto L1ff48c;
                            }
                            r[2].ud[0] = 3;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                            r[4].ud[0] = 1;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardCursor = r[4].uw[0];
                            if (call.callGuest(8, 0x22cef0, 0x1fea74)) // ComMenuSePlay
                                return;
                        L1fea74:
                            goto L1ff48c;
                        L1fea7c:
                            r[2].ud[0] = sx(world().menuUserStatus);
                            r[5].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                            r[3] = {};
                            r[4] = {};
                            goto L1feab8;
                            for (;;)
                            {
                            L1fea98:
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[5].uw[0] + (r[4].uw[0] << 5))));
                                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                                }
                                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                            L1feab8:
                                r[2].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1fea98))
                                    return;
                            }
                            r[2].ud[0] = sd(r[3].ud[0]) < 40 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                r[2].ud[0] = 1;
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1feaf4)) // ComMenuSePlay
                                    return;
                            L1feaf4:
                                goto L1ff48c;
                            }
                            r[2].ud[0] = 4;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                            r[4].ud[0] = 1;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardCursor = r[4].uw[0];
                            if (call.callGuest(8, 0x22cef0, 0x1feb1c)) // ComMenuSePlay
                                return;
                        L1feb1c:
                            goto L1ff48c;
                        L1feb24:
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).boardCursor = 0;
                            r[4].ud[0] = 1;
                            if (call.callGuest(8, 0x22cef0, 0x1feb44)) // ComMenuSePlay
                                return;
                        L1feb44:
                            goto L1ff48c;
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x20;
                        if (call.callGuest(8, 0x12b870, 0x1feb60)) // CGamePad::Down
                            return;
                    L1feb60:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).screen = static_cast<uint16_t>(0);
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22cef0, 0x1feb7c)) // ComMenuSePlay
                                return;
                        L1feb7c:
                            goto L1ff48c;
                        L1feb84:
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).column = static_cast<uint8_t>(1);
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0xf;
                            if (call.callGuest(8, 0x12b870, 0x1feba4)) // CGamePad::Down
                                return;
                        L1feba4:
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1febb8)) // ComMenuSePlay
                                    return;
                            }
                        L1febb8:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x1000;
                            if (call.callGuest(8, 0x12b870, 0x1febcc)) // CGamePad::Down
                                return;
                        L1febcc:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
                                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).elemChoice = static_cast<uint8_t>(r[2].uw[0]);
                                }
                            }
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x4000;
                            if (call.callGuest(8, 0x12b870, 0x1fec08)) // CGamePad::Down
                                return;
                        L1fec08:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
                                r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).elemChoice = static_cast<uint8_t>(r[2].uw[0]);
                                }
                            }
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x40;
                            if (call.callGuest(8, 0x12b870, 0x1fec44)) // CGamePad::Down
                                return;
                        L1fec44:
                            if (r[2].ud[0] != 0)
                            {
                                if (call.callGuest(8, 0x1f3f00, 0x1fec54)) // GetNowSelectWeapon
                                    return;
                            L1fec54:
                                r[17] = r[2];
                                r[4] = r[17];
                                r[5].ud[0] = sx(call.sp() + 0x60);
                                r[6] = {};
                                if (call.callGuest(8, 0x225b60, 0x1fec6c)) // WeaponAllValueSet
                                    return;
                            L1fec6c:
                                r[1].ud[0] = 0x1da0000;
                                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
                                r[4] = r[17];
                                r[5].ud[0] = sx(call.sp() + 0x60);
                                if (call.callGuest(8, 0x1fc110, 0x1fec84)) // WeaponMenuCheckEnableSetElem
                                    return;
                            L1fec84:
                                if (r[2].ud[0] != 0)
                                {
                                    r[4].ud[0] = 2;
                                    if (call.callGuest(8, 0x22cef0, 0x1fec98)) // ComMenuSePlay
                                        return;
                                L1fec98:
                                    goto L1ff48c;
                                }
                                r[4].ud[0] = 1;
                                if (call.callGuest(8, 0x22cef0, 0x1fecac)) // ComMenuSePlay
                                    return;
                            L1fecac:
                                goto L1ff48c;
                            }
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x20;
                            if (call.callGuest(8, 0x12b870, 0x1fecc8)) // CGamePad::Down
                                return;
                        L1fecc8:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                wepMenu(call.ram).screen = static_cast<uint16_t>(1);
                                r[2].ud[0] = sx(world().menuMode);
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sx(world().menuUserStatus);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                    r[3].ud[0] = 3;
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                        if (r[2].ud[0] == r[3].ud[0])
                                        {
                                            if (call.callGuest(8, 0x13ecc0, 0x1fed14)) // StartReadBG
                                                return;
                                        L1fed14:
                                            if (call.callGuest(8, 0x20d0b0, 0x1fed1c)) // DngWepEffectReadStart
                                                return;
                                        }
                                    }
                                }
                            L1fed1c:
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1fed28)) // ComMenuSePlay
                                    return;
                            L1fed28:
                                goto L1ff48c;
                            L1fed30:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x5000;
                                if (call.callGuest(8, 0x12b870, 0x1fed44)) // CGamePad::Down
                                    return;
                            L1fed44:
                                if (r[2].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1da0000;
                                    r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = 0;
                                        goto L1fed78;
                                    }
                                    r[2].ud[0] = 1;
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).boardCursor = r[2].uw[0];
                                }
                            L1fed78:
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x40;
                                    if (call.callGuest(8, 0x12b870, 0x1fed9c)) // CGamePad::Down
                                        return;
                                L1fed9c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        r[19].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                        r[17].ud[0] = sx(((r[19].uw[0] << 5) - r[19].uw[0]) << 3);
                                        r[2].ud[0] = sx(world().menuWeapon);
                                        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                        if (call.callGuest(8, 0x232080, 0x1fedc8)) // GetWeaponMaxExp
                                            return;
                                    L1fedc8:
                                        r[3].ud[0] = sx(r[17].uw[0] + world().menuWeapon);
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[3].uw[0])));
                                        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[4].ud[0] = 0xb2;
                                            r[5].ud[0] = sx(world().menuItems);
                                            if (call.callGuest(8, 0x2321c0, 0x1fedf0)) // DeleteItemAfterUseItem
                                                return;
                                        }
                                    L1fedf0:
                                        r[5].ud[0] = sx(world().menuWeapon + r[17].uw[0]);
                                        r[2].ud[0] = 0x11b0;
                                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                                        r[2].ud[0] = 0x1d90000;
                                        r[6].ud[0] = sx(0x1d91630u + r[3].uw[0]);
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1daa8e0;
                                        r[7].ud[0] = sx(w.weaponEffectReadBuf);
                                        r[8].ud[0] = sx(w.itemMenuTexBlock);
                                        if (call.callGuest(8, 0x236280, 0x1fee24)) // CWeaponLevelUp::SetLevelUpValue
                                            return;
                                    L1fee24:
                                        r[2].ud[0] = 7;
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).screen = static_cast<uint16_t>(0);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = 0;
                                        r[4].ud[0] = 1;
                                        if (call.callGuest(8, 0x22cef0, 0x1fee4c)) // ComMenuSePlay
                                            return;
                                    L1fee4c:
                                        goto L1ff48c;
                                    }
                                }
                                r[1].ud[0] = 0x1da0000;
                                r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                r[2].ud[0] = 1;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x40;
                                    if (call.callGuest(8, 0x12b870, 0x1fee7c)) // CGamePad::Down
                                        return;
                                L1fee7c:
                                    if (r[2].ud[0] != 0)
                                        goto L1feea0;
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x20;
                                if (call.callGuest(8, 0x12b870, 0x1fee98)) // CGamePad::Down
                                    return;
                            L1fee98:
                                if (r[2].ud[0] != 0)
                                {
                                L1feea0:
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).screen = static_cast<uint16_t>(1);
                                    r[2].ud[0] = 4;
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).boardCursor = r[2].uw[0];
                                    r[4].ud[0] = 2;
                                    if (call.callGuest(8, 0x22cef0, 0x1feec4)) // ComMenuSePlay
                                        return;
                                L1feec4:
                                    goto L1ff48c;
                                L1feecc:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x5000;
                                    if (call.callGuest(8, 0x12b870, 0x1feee0)) // CGamePad::Down
                                        return;
                                L1feee0:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[1].ud[0] = 0x1da0000;
                                            wepMenu(call.ram).boardCursor = 0;
                                            goto L1fef14;
                                        }
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[2].uw[0];
                                    }
                                L1fef14:
                                    r[1].ud[0] = 0x1da0000;
                                    r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0x40;
                                        if (call.callGuest(8, 0x12b870, 0x1fef3c)) // CGamePad::Down
                                            return;
                                    L1fef3c:
                                        if (r[2].ud[0] != 0)
                                            goto L1fef60;
                                    }
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x20;
                                    if (call.callGuest(8, 0x12b870, 0x1fef58)) // CGamePad::Down
                                        return;
                                L1fef58:
                                    if (r[2].ud[0] != 0)
                                    {
                                    L1fef60:
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).screen = static_cast<uint16_t>(1);
                                        r[2].ud[0] = 5;
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).boardCursor = r[2].uw[0];
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x1fef84)) // ComMenuSePlay
                                            return;
                                    L1fef84:
                                        goto L1ff48c;
                                    }
                                    r[1].ud[0] = 0x1da0000;
                                    r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0x40;
                                        if (call.callGuest(8, 0x12b870, 0x1fefb0)) // CGamePad::Down
                                            return;
                                    L1fefb0:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[1].ud[0] = 0x1da0000;
                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                            r[1].ud[0] = 0x1d90000;
                                            r[1].ud[0] = 0x1d90000;
                                            r[7].ud[0] = sx(menuExCashBuffer(call.ram).base + (menuExCashBuffer(call.ram).used << 4));
                                            r[3].ud[0] = sx(((r[4].uw[0] << 5) - r[4].uw[0]) << 3);
                                            r[5].ud[0] = sx(world().menuWeapon + r[3].uw[0]);
                                            r[2].ud[0] = 0x11b0;
                                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                            r[2].ud[0] = 0x1d90000;
                                            r[6].ud[0] = sx(0x1d91630u + r[3].uw[0]);
                                            r[2].ud[0] = 0x1db0000;
                                            r[4].ud[0] = 0x1daa8e0;
                                            r[8].ud[0] = sx(w.itemMenuTexBlock);
                                            if (call.callGuest(8, 0x2368d0, 0x1ff014)) // CWeaponLevelUp::SetStatusBreak
                                                return;
                                        L1ff014:
                                            r[2].ud[0] = 8;
                                            r[1].ud[0] = 0x1da0000;
                                            wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1da0000;
                                            wepMenu(call.ram).screen = static_cast<uint16_t>(0);
                                            r[1].ud[0] = 0x1da0000;
                                            wepMenu(call.ram).boardCursor = 0;
                                            r[4].ud[0] = 1;
                                            if (call.callGuest(8, 0x22cef0, 0x1ff03c)) // ComMenuSePlay
                                                return;
                                        L1ff03c:
                                            goto L1ff48c;
                                        L1ff044:
                                            if (call.callGuest(8, 0x1f3f00, 0x1ff04c)) // GetNowSelectWeapon
                                                return;
                                        L1ff04c:
                                            r[17] = r[2];
                                            r[4].ud[0] = sx(call.sp() + 0x160);
                                            r[5] = r[17];
                                            if (call.callGuest(8, 0x235480, 0x1ff060)) // EnableBuildUpModel
                                                return;
                                        L1ff060:
                                            r[4] = r[17];
                                            r[5].ud[0] = sx(call.sp() + 0x17c);
                                            if (call.callGuest(8, 0x20ce70, 0x1ff070)) // WeaponStatusBuildUp
                                                return;
                                        L1ff070:
                                            r[19] = r[2];
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x1000;
                                            if (call.callGuest(8, 0x12b870, 0x1ff088)) // CGamePad::Down
                                                return;
                                        L1ff088:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = sx(wepMenu(call.ram).boardCursor - 0x1);
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).boardCursor = r[2].uw[0];
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x4000;
                                            if (call.callGuest(8, 0x12b870, 0x1ff0b8)) // CGamePad::Down
                                                return;
                                        L1ff0b8:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = sx(wepMenu(call.ram).boardCursor + 0x1);
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).boardCursor = r[2].uw[0];
                                            }
                                            r[1].ud[0] = 0x1da0000;
                                            r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                            if (sd(r[2].ud[0]) < 0)
                                            {
                                                r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).boardCursor = r[2].uw[0];
                                            }
                                            r[3].ud[0] = sx(r[19].uw[0] - 0x1);
                                            r[1].ud[0] = 0x1da0000;
                                            r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).boardCursor = 0;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x20;
                                            if (call.callGuest(8, 0x12b870, 0x1ff124)) // CGamePad::Down
                                                return;
                                        L1ff124:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).boardCursor = 6;
                                                r[2].ud[0] = 1;
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                                                goto L1ff48c;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x40;
                                            if (call.callGuest(8, 0x12b870, 0x1ff160)) // CGamePad::Down
                                                return;
                                        L1ff160:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[19] = {};
                                                r[20] = {};
                                                goto L1ff198;
                                                for (;;)
                                                {
                                                L1ff178:
                                                    r[2].ud[0] = sx((r[20].uw[0] << 5) + r[17].uw[0]);
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[2].uw[0] + 0x28)));
                                                    r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                                    }
                                                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                                                L1ff198:
                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                                                    if (call.callGuest(8, 0x231f10, 0x1ff1a4)) // GetWeaponHoleNum
                                                        return;
                                                L1ff1a4:
                                                    r[2].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                    if (r[2].ud[0] == 0)
                                                        break;
                                                    if (call.checkpoint(32, 0x1ff178))
                                                        return;
                                                }
                                                r[1].ud[0] = 0x1da0000;
                                                r[3].ud[0] = sx((wepMenu(call.ram).boardCursor << 2) + call.sp());
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x160)));
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x162)));
                                                r[3].ud[0] = 1;
                                                if (r[4].ud[0] == r[3].ud[0])
                                                {
                                                    if (r[19].ud[0] == 0)
                                                    {
                                                        r[1].ud[0] = 0x1db0000;
                                                        menuWepLevelUp(call.ram).boardEntry = static_cast<uint16_t>(r[2].uw[0]);
                                                        r[2].ud[0] = 6;
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).boardCursor = r[3].uw[0];
                                                        goto L1ff48c;
                                                    }
                                                }
                                                if (r[4].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 7;
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).column = static_cast<uint8_t>(0);
                                                    goto L1ff48c;
                                                }
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).step = static_cast<uint16_t>(0xb);
                                                r[2].ud[0] = 6;
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                                                goto L1ff48c;
                                            L1ff244:
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x5000;
                                                if (call.callGuest(8, 0x12b870, 0x1ff258)) // CGamePad::Down
                                                    return;
                                            L1ff258:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).boardCursor = 0;
                                                        goto L1ff28c;
                                                    }
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).boardCursor = r[2].uw[0];
                                                }
                                            L1ff28c:
                                                r[1].ud[0] = 0x1da0000;
                                                r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                                r[2].ud[0] = 1;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x40;
                                                    if (call.callGuest(8, 0x12b870, 0x1ff2b4)) // CGamePad::Down
                                                        return;
                                                L1ff2b4:
                                                    if (r[2].ud[0] != 0)
                                                        goto L1ff2d8;
                                                }
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x20;
                                                if (call.callGuest(8, 0x12b870, 0x1ff2d0)) // CGamePad::Down
                                                    return;
                                            L1ff2d0:
                                                if (r[2].ud[0] != 0)
                                                {
                                                L1ff2d8:
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).screen = static_cast<uint16_t>(1);
                                                    r[2].ud[0] = 6;
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).boardCursor = r[2].uw[0];
                                                    r[4].ud[0] = 2;
                                                    if (call.callGuest(8, 0x22cef0, 0x1ff2fc)) // ComMenuSePlay
                                                        return;
                                                L1ff2fc:
                                                    goto L1ff48c;
                                                }
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x40;
                                                    if (call.callGuest(8, 0x12b870, 0x1ff328)) // CGamePad::Down
                                                        return;
                                                L1ff328:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                                        r[3].ud[0] = sx(((r[4].uw[0] << 5) - r[4].uw[0]) << 3);
                                                        r[5].ud[0] = sx(world().menuWeapon + r[3].uw[0]);
                                                        r[2].ud[0] = 0x11b0;
                                                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                        r[2].ud[0] = 0x1d90000;
                                                        r[6].ud[0] = sx(0x1d91630u + r[3].uw[0]);
                                                        r[2].ud[0] = 0x1db0000;
                                                        r[4].ud[0] = 0x1daa8e0;
                                                        r[7].ud[0] = sx(w.weaponEffectReadBuf);
                                                        r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                        if (call.callGuest(8, 0x236c30, 0x1ff378)) // CWeaponLevelUp::SetBuildUp
                                                            return;
                                                    L1ff378:
                                                        r[2].ud[0] = 9;
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).screen = static_cast<uint16_t>(0);
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).boardCursor = 0;
                                                        r[4].ud[0] = 1;
                                                        if (call.callGuest(8, 0x22cef0, 0x1ff3a0)) // ComMenuSePlay
                                                            return;
                                                    L1ff3a0:
                                                        goto L1ff48c;
                                                    L1ff3a8:
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 5;
                                                        if (call.callGuest(8, 0x12b870, 0x1ff3bc)) // CGamePad::Down
                                                            return;
                                                    L1ff3bc:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                                                            r[1].ud[0] = 0x1da0000;
                                                            wepMenu(call.ram).column = static_cast<uint8_t>(r[2].uw[0] - 0x1);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                                                            if (sd(r[2].ud[0]) < 0)
                                                            {
                                                                r[2].ud[0] = 2;
                                                                r[1].ud[0] = 0x1da0000;
                                                                wepMenu(call.ram).column = static_cast<uint8_t>(r[2].uw[0]);
                                                            }
                                                            r[4] = {};
                                                            if (call.callGuest(8, 0x22cef0, 0x1ff400)) // ComMenuSePlay
                                                                return;
                                                        }
                                                    L1ff400:
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0xa;
                                                        if (call.callGuest(8, 0x12b870, 0x1ff414)) // CGamePad::Down
                                                            return;
                                                    L1ff414:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                                                            r[1].ud[0] = 0x1da0000;
                                                            wepMenu(call.ram).column = static_cast<uint8_t>(r[2].uw[0] + 0x1);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                wepMenu(call.ram).column = static_cast<uint8_t>(0);
                                                            }
                                                            r[4] = {};
                                                            if (call.callGuest(8, 0x22cef0, 0x1ff458)) // ComMenuSePlay
                                                                return;
                                                        }
                                                    L1ff458:
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x20;
                                                        if (call.callGuest(8, 0x12b870, 0x1ff46c)) // CGamePad::Down
                                                            return;
                                                    L1ff46c:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[2].ud[0] = 5;
                                                            r[1].ud[0] = 0x1da0000;
                                                            wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x1ff48c)) // ComMenuSePlay
                                                                return;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L1ff48c:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
        if (r[18].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().menuUserStatus)));
            r[2].ud[0] = sx(world().menuMode);
            if (r[2].ud[0] == 0)
            {
                if (r[4].ud[0] == r[18].ud[0])
                {
                    r[5].ud[0] = sx(world().menuWeaponModel);
                    r[6].ud[0] = sx(world().menuModelBuffer);
                    if (call.callGuest(8, 0x20dd60, 0x1ff4c8)) // DngWeaponEquipModelBuild
                        return;
                }
            }
        L1ff4c8:
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
            r[3].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) + 0x450c);
            world().menuWeapon = r[2].uw[0];
            r[4].ud[0] = sx(world().menuModelBuffer);
            if (call.callGuest(8, 0x20d1d0, 0x1ff4f4)) // StartReadWepMDS
                return;
        L1ff4f4:
            if (r[2].ud[0] != 0)
            {
                world().menuWeaponModelRead = 0;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).step = static_cast<uint16_t>(4);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).stepFrames = 0;
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                r[4].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
                if (call.callGuest(8, 0x1001c8, 0x1ff528)) // abs
                    return;
            L1ff528:
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4] = {};
                    goto L1ff5a0;
                    for (;;)
                    {
                    L1ff540:
                        r[5].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 2);
                        r[2].ud[0] = 0x290000;
                        r[2].ud[0] = sx(0x292b50u + r[5].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SysCharaSlot, chara, call.ram, r[2].uw[0])));
                        r[1].ud[0] = 0x1da0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                        f[0] = bozo::ps2f::fromInt((((((r[3].uw[0] << 3) - r[3].uw[0]) << 3) - r[3].uw[0]) << 1) + 0x10e);
                        r[2].ud[0] = 0x290000;
                        r[2].ud[0] = sx(0x292b54u + r[5].uw[0]);
                        DC_MEMBER(SysCharaSlot, x, call.ram, r[2].uw[0]) = f[0];
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1ff5a0:
                        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1ff540))
                            return;
                    }
                }
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                r[4].ud[0] = sx(world().menuUserStatus);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                world().menuWeapon = (r[4].uw[0] + r[2].uw[0]) + 0x450c;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[3].uw[0] + r[4].uw[0]) + 0x4340)));
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[2].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L1ff600;
                }
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(0);
            L1ff600:
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                r[2].ud[0] = 0xd6;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(0xe8u - r[3].uw[0]);
                world().weaponSelectScroll = bozo::ps2f::fromInt(r[2].uw[0]);
                f[1] = bozo::fmul(call.ctx, 0x41800000u, bozo::ps2f::fromInt(0 - r[4].uw[0]));
                r[2].ud[0] = 0x40000000;
                f[0] = bozo::fadd(call.ctx, r[2].uw[0], f[1]);
                world().weaponSelectSpeed = f[0];
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).step = static_cast<uint16_t>(0);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).stepFrames = 0;
                r[16] = {};
                goto L1ff684;
            }
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x22cef0, 0x1ff684)) // ComMenuSePlay
                return;
        }
    L1ff684:
        r[2] = r[16];
        call.close(0x180, saves);
    }
    DC_RESUMES(0x1fdf20, 0x1fdf7c, 0x1fe1d8, 0x1feb84, 0x1fed30, 0x1feecc, 0x1ff044, 0x1ff244, 0x1ff3a8, 0x1fdf94,
               0x1fdfd0, 0x1fe00c, 0x1fe020, 0x1fe05c, 0x1fe064, 0x1fe0a0, 0x1fe0d0, 0x1fe108, 0x1fe12c, 0x1fe14c,
               0x1fe198, 0x1fe1e0, 0x1fe1f0, 0x1fe208, 0x1fe250, 0x1fe26c, 0x1fe298, 0x1fe2c8, 0x1fe304, 0x1fe320,
               0x1fe33c, 0x1fe36c, 0x1fe4bc, 0x1fe830, 0x1fe88c, 0x1fe988, 0x1fea7c, 0x1feb24, 0x1fe39c, 0x1fe3f8,
               0x1fe430, 0x1fe4a0, 0x1fe4a8, 0x1fe4b4, 0x1fe4e4, 0x1fe4f0, 0x1fe500, 0x1fe510, 0x1fe630, 0x1fe660,
               0x1fe704, 0x1fe734, 0x1fe828, 0x1fe884, 0x1fe89c, 0x1fe8b0, 0x1fe8d8, 0x1fe8f4, 0x1fe900, 0x1fe90c,
               0x1fe92c, 0x1fe964, 0x1fe980, 0x1fe99c, 0x1fe9c8, 0x1fe9e4, 0x1fea10, 0x1fea4c, 0x1fea74, 0x1fea98,
               0x1feaf4, 0x1feb1c, 0x1feb44, 0x1feb60, 0x1feb7c, 0x1feba4, 0x1febb8, 0x1febcc, 0x1fec08, 0x1fec44,
               0x1fec54, 0x1fec6c, 0x1fec84, 0x1fec98, 0x1fecac, 0x1fecc8, 0x1fed14, 0x1fed1c, 0x1fed28, 0x1fed44,
               0x1fed9c, 0x1fedc8, 0x1fedf0, 0x1fee24, 0x1fee4c, 0x1fee7c, 0x1fee98, 0x1feec4, 0x1feee0, 0x1fef3c,
               0x1fef58, 0x1fef84, 0x1fefb0, 0x1ff014, 0x1ff03c, 0x1ff04c, 0x1ff060, 0x1ff070, 0x1ff088, 0x1ff0b8,
               0x1ff124, 0x1ff160, 0x1ff1a4, 0x1ff178, 0x1ff258, 0x1ff2b4, 0x1ff2d0, 0x1ff2fc, 0x1ff328, 0x1ff378,
               0x1ff3a0, 0x1ff3bc, 0x1ff400, 0x1ff414, 0x1ff458, 0x1ff46c, 0x1ff48c, 0x1ff4c8, 0x1ff4f4, 0x1ff528,
               0x1ff540, 0x1ff684);

    // void WeaponMenuDraw(): the weapon menu drawn: the list, the weapon's model and status, the blinking marks
    // (weaponMenuBlink).
    DC_ROUTINE(0x200c80, "WeaponMenuDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x200cb4: goto L200cb4;
        case 0x200d60: goto L200d60;
        case 0x200d5c: goto L200d5c;
        case 0x200e64: goto L200e64;
        case 0x200e70: goto L200e70;
        case 0x200eac: goto L200eac;
        case 0x200d6c: goto L200d6c;
        case 0x200ee0: goto L200ee0;
        case 0x201000: goto L201000;
        case 0x201048: goto L201048;
        case 0x201078: goto L201078;
        case 0x2010c8: goto L2010c8;
        case 0x2010fc: goto L2010fc;
        case 0x201214: goto L201214;
        case 0x201234: goto L201234;
        case 0x201250: goto L201250;
        case 0x201260: goto L201260;
        case 0x20144c: goto L20144c;
        case 0x20141c: goto L20141c;
        case 0x2013f4: goto L2013f4;
        case 0x201290: goto L201290;
        case 0x201308: goto L201308;
        case 0x2013d4: goto L2013d4;
        case 0x201360: goto L201360;
        case 0x201480: goto L201480;
        case 0x2012a4: goto L2012a4;
        case 0x2012c4: goto L2012c4;
        case 0x2012e8: goto L2012e8;
        case 0x201300: goto L201300;
        case 0x20131c: goto L20131c;
        case 0x201358: goto L201358;
        case 0x20136c: goto L20136c;
        case 0x201384: goto L201384;
        case 0x20138c: goto L20138c;
        case 0x20139c: goto L20139c;
        case 0x2013a4: goto L2013a4;
        case 0x2013ec: goto L2013ec;
        case 0x2013fc: goto L2013fc;
        case 0x201428: goto L201428;
        case 0x201444: goto L201444;
        case 0x201478: goto L201478;
        case 0x20148c: goto L20148c;
        case 0x2014ac: goto L2014ac;
        case 0x2014c0: goto L2014c0;
        case 0x2014e0: goto L2014e0;
        case 0x2014f0: goto L2014f0;
        case 0x201504: goto L201504;
        case 0x201520: goto L201520;
        case 0x201570: goto L201570;
        case 0x201580: goto L201580;
        case 0x2016c4: goto L2016c4;
        case 0x201790: goto L201790;
        case 0x20188c: goto L20188c;
        case 0x201898: goto L201898;
        case 0x201c94: goto L201c94;
        case 0x201ca4: goto L201ca4;
        case 0x201cb4: goto L201cb4;
        case 0x201cec: goto L201cec;
        case 0x201d58: goto L201d58;
        case 0x201d68: goto L201d68;
        case 0x201d78: goto L201d78;
        case 0x201da4: goto L201da4;
        case 0x201dc8: goto L201dc8;
        case 0x201ddc: goto L201ddc;
        case 0x201df4: goto L201df4;
        default: break;
        }
        call.open(0x200, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        if (call.callGuest(8, 0x1f58a0, 0x200cb4)) // BtlMenuTexBlockEnter
            return;
    L200cb4:
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L200d08;
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(wepMenu(call.ram).stepFrames);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[16].ud[0] = 0x80;
                goto L200d28;
            L200d08:
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(wepMenu(call.ram).stepFrames);
                r[2].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
                if (sd(r[16].ud[0]) < 0)
                {
                    r[16] = {};
                }
            }
        }
    L200d28:
        r[17] = {};
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[1].ud[0] = r[6].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29da40;
            r[2].ud[0] = sx(word(call, (r[6].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x200d60: goto L200d60;
                case 0x200d5c: goto L200d5c;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L200d5c:
            r[17].ud[0] = 1;
        L200d60:
            r[19] = {};
            goto L200eb0;
            for (;;)
            {
            L200d6c:
                r[7].ud[0] = sx(((r[19].uw[0] << 1) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x290000;
                r[8].ud[0] = sx(0x292b50u + r[7].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SysCharaSlot, chara, call.ram, r[8].uw[0])));
                r[1].ud[0] = 0x1da0000;
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                r[3].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
                r[3].ud[0] = sx((((((r[3].uw[0] << 3) - r[3].uw[0]) << 3) - r[3].uw[0]) << 1) + 0x10e);
                r[2].ud[0] = 0x290000;
                r[7].ud[0] = sx(0x292b54u + r[7].uw[0]);
                f[2] = DC_MEMBER(SysCharaSlot, x, call.ram, r[7].uw[0]);
                f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[3].uw[0]), f[2]);
                r[2].ud[0] = 0x40800000;
                f[0] = bozo::fadd(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], r[2].uw[0]));
                DC_MEMBER(SysCharaSlot, x, call.ram, r[7].uw[0]) = f[0];
                if (r[17].ud[0] != 0)
                {
                    if (r[19].ud[0] != r[6].ud[0])
                        goto L200eac;
                }
                r[21].ud[0] = sx(w.charaFaceTexture);
                r[18] = {};
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SysCharaSlot, chara, call.ram, r[8].uw[0])));
                r[3].ud[0] = 0x6a;
                r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[18] = r[3];
                    r[2].ud[0] = sx(r[2].uw[0] - 0x3);
                    r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                }
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, world().menuUserStatus)));
                r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[21].ud[0] = sx(w.btStatus2Texture);
                    r[18].ud[0] = 0x8c;
                    r[6] = r[18];
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[18].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = r[6].uw[0];
                r[2].ud[0] = 0x6a;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = r[2].uw[0];
                f[21] = DC_MEMBER(SysCharaSlot, x, call.ram, r[7].uw[0]);
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x200e64)) // fptosi
                    return;
            L200e64:
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x200e70)) // fptosi
                    return;
            L200e70:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[2].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = 0xe;
                r[2].ud[0] = 0x64;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = r[2].uw[0];
                r[7].ud[0] = r[16].ud[0] & 0xff;
                r[8] = r[7];
                r[9] = r[7];
                r[4] = r[21];
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                r[6].ud[0] = sx(call.sp() + 0x1c0);
                r[10] = r[16];
                if (call.callGuest(8, 0x22cf90, 0x200eac)) // DrawMenu2DSprite
                    return;
            L200eac:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L200eb0:
                r[2].ud[0] = sd(r[19].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x200d6c))
                    return;
            }
            r[4].ud[0] = 0xdc;
            r[5].ud[0] = 0x32;
            r[6].ud[0] = 0x172;
            r[7] = r[5];
            r[2].ud[0] = 0x2a0000;
            r[8].ud[0] = 0x29d4e8;
            r[9] = {};
            if (call.callGuest(8, 0x22d9f0, 0x200ee0)) // FadeTexX
                return;
        L200ee0:
            if (r[17].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.weaponMenuBlinkSet));
                if (r[2].ud[0] == 0)
                {
                    w.weaponMenuBlink = 0;
                    r[2].ud[0] = 1;
                    w.weaponMenuBlinkSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[18] = r[16];
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                if (r[2].ud[0] != 0)
                    goto L200f44;
                r[2].ud[0] = sx(w.weaponMenuBlink);
                w.weaponMenuBlink = r[2].uw[0] + 0x1;
                r[2].ud[0] = sx(w.weaponMenuBlink);
                r[1].ud[0] = 0xf0000;
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0] | 0x4241) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    w.weaponMenuBlink = 0;
                    goto L200f48;
                L200f44:
                    r[18] = {};
                }
            L200f48:
                r[3].ud[0] = sx(w.weaponMenuBlink);
                r[2].ud[0] = 0x32;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                r[1].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1e;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x200f90; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[2].ud[0] = call.ctx->lo;
                    r[19].ud[0] = sx(r[2].uw[0] << 1);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0x60;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0x68;
                    r[21].ud[0] = sx(call.sp() + 0x98);
                    DC_MEMBER(IntRect, w, call.ram, r[21].uw[0]) = 0xa;
                    r[22].ud[0] = sx(call.sp() + 0x9c);
                    DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]) = 0x18;
                    r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
                    r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(0x102u - r[19].uw[0]);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = r[2].uw[0];
                    r[2].ud[0] = 0x48;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = r[4].uw[0];
                    r[4].ud[0] = sx(w.btStatus2Texture);
                    r[5].ud[0] = sx(call.sp() + 0x1d0);
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x201000)) // DrawMenu2DSprite
                        return;
                L201000:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) + DC_MEMBER(IntRect, w, call.ram, r[21].uw[0]);
                    r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
                    r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[21].uw[0]));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1e0) = r[19].uw[0] + 0x174;
                    r[2].ud[0] = 0x48;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1e4) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1e8) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ec) = r[4].uw[0];
                    r[4].ud[0] = sx(w.btStatus2Texture);
                    r[5].ud[0] = sx(call.sp() + 0x1e0);
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x201048)) // DrawMenu2DSprite
                        return;
                }
            }
        }
    L201048:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[1].ud[0] = r[6].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29da10;
            r[2].ud[0] = sx(word(call, (r[6].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x201078: goto L201078;
                case 0x2010c8: goto L2010c8;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L201078:
            r[1].ud[0] = 0x1da0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
            r[2].ud[0] = 0xd6;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
            r[20].ud[0] = sx(0xe8u - r[3].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x41800000u, bozo::ps2f::fromInt(0 - r[6].uw[0]));
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[0], f[1]);
            goto L201140;
        L2010c8:
            r[1].ud[0] = 0x1da0000;
            r[18].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
            r[2].ud[0] = 0xd6;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x42a00000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x2010fc)) // fptosi
                return;
        L2010fc:
            r[20] = r[2];
            r[2].ud[0] = 0xffffffffc1300000ull;
            f[1] = bozo::fadd(call.ctx, r[2].uw[0], bozo::fmul(call.ctx, 0x41800000u, bozo::ps2f::fromInt(0 - r[18].uw[0])));
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[0], f[1]);
        }
    L201140:
        f[1] = world().weaponSelectScroll;
        f[2] = 0x40800000;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[20].uw[0]), f[1]), f[2]));
        world().weaponSelectScroll = f[0];
        f[1] = world().weaponSelectSpeed;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[20], f[1]), f[2]));
        world().weaponSelectSpeed = f[0];
        r[18] = r[16];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 4;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L2011ec;
                    }
                    r[18].ud[0] = sx(r[16].uw[0] - 0x9);
                    goto L2011ec;
                }
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(wepMenu(call.ram).stepFrames);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                goto L2011ec;
            }
        }
        r[18] = r[16];
    L2011ec:
        if (sd(r[18].ud[0]) < 0)
        {
            r[18] = {};
        }
        r[1].ud[0] = sd(r[18].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[18].ud[0] = 0x80;
        }
        f[12] = world().weaponSelectScroll;
        if (call.callGuest(8, 0x1110b0, 0x201214)) // fptosi
            return;
    L201214:
        r[20] = r[2];
        f[12] = world().weaponSelectSpeed;
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
        r[4] = r[20];
        r[6] = r[18];
        if (call.callGuest(8, 0x1fb760, 0x201234)) // BtlWeaponDraw
            return;
    L201234:
        if (r[17].ud[0] == 0)
        {
            r[4].ud[0] = 0x4e;
            r[5].ud[0] = 0x144;
            r[6] = r[16];
            if (call.callGuest(8, 0x2007b0, 0x201250)) // RepairAndLevelUpDraw
                return;
        }
    L201250:
        r[17].ud[0] = 0x70;
        r[4].ud[0] = sx(world().battleMenuReadBlock);
        if (call.callGuest(8, 0x22d0e0, 0x201260)) // MenuTextureReload
            return;
    L201260:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[1].ud[0] = r[4].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29d9e0;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x20144c: goto L20144c;
                case 0x20141c: goto L20141c;
                case 0x2013f4: goto L2013f4;
                case 0x201290: goto L201290;
                case 0x201308: goto L201308;
                case 0x2013d4: goto L2013d4;
                case 0x201360: goto L201360;
                case 0x201480: goto L201480;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L201290:
            r[4].ud[0] = 0x88;
            r[5].ud[0] = 0xdd;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1f3fe0, 0x2012a4)) // DrawDngYesNoDialog
                return;
        L2012a4:
            r[2].ud[0] = 0x41200000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = 0x46;
            r[5].ud[0] = 0x8c;
            f[13] = gpWord(call, -0x7cfc);
            r[6].ud[0] = 0x64;
            if (call.callGuest(8, 0x217a60, 0x2012c4)) // MenuHelpWinDraw
                return;
        L2012c4:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 0;
            r[2].ud[0] = 0x80;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).alpha = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x2012e8)) // MenuTextureReload
                return;
        L2012e8:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            r[5].ud[0] = 0x58;
            r[6].ud[0] = 0x92;
            if (call.callGuest(8, 0x22cea0, 0x201300)) // DrawMenuClsMes
                return;
        L201300:
            goto L201520;
        L201308:
            r[4].ud[0] = 0x88;
            r[5].ud[0] = 0xf3;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1f3fe0, 0x20131c)) // DrawDngYesNoDialog
                return;
        L20131c:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).anchorMode = 0xffffffff;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).alpha = 0x80;
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            r[5].ud[0] = 0x50;
            r[6].ud[0] = 0x98;
            if (call.callGuest(8, 0x22cea0, 0x201358)) // DrawMenuClsMes
                return;
        L201358:
            goto L201520;
        L201360:
            r[4].ud[0] = 0x40;
            if (call.callGuest(8, 0x22d280, 0x20136c)) // AllFadeForMenu
                return;
        L20136c:
            r[4].ud[0] = 0x158;
            r[5].ud[0] = 0x6e;
            r[6].ud[0] = 0xd4;
            r[7] = r[16];
            if (call.callGuest(8, 0x1f9f10, 0x201384)) // DrawBtlMenuLRCursor
                return;
        L201384:
            if (call.callGuest(8, 0x1f3f00, 0x20138c)) // GetNowSelectWeapon
                return;
        L20138c:
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = r[2];
            if (call.callGuest(8, 0x235480, 0x20139c)) // EnableBuildUpModel
                return;
        L20139c:
            if (call.callGuest(8, 0x1f3f00, 0x2013a4)) // GetNowSelectWeapon
                return;
        L2013a4:
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx((wepMenu(call.ram).boardCursor << 2) + call.sp());
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuDrawFrame, buildUps, call.ram, r[3].uw[0] + 0xa0)));
            r[4].ud[0] = 0x16c;
            r[5].ud[0] = 0x78;
            r[6] = r[2];
            r[7].ud[0] = 1;
            r[9].ud[0] = 0x80;
            if (call.callGuest(8, 0x1faff0, 0x2013d4)) // DrawWeaponTagBoard
                return;
        L2013d4:
            r[4].ud[0] = 0x58;
            r[5].ud[0] = 0x9c;
            r[1].ud[0] = 0x1da0000;
            r[6].ud[0] = sx(wepMenu(call.ram).boardCursor);
            if (call.callGuest(8, 0x200a40, 0x2013ec)) // DrawBuildUpWeaponSelect
                return;
        L2013ec:
            goto L201520;
        L2013f4:
            if (call.callGuest(8, 0x1f3f00, 0x2013fc)) // GetNowSelectWeapon
                return;
        L2013fc:
            r[4].ud[0] = 0x18a;
            r[5].ud[0] = 0x64;
            r[6] = r[2];
            r[7] = {};
            r[8] = {};
            r[9].ud[0] = 0x80;
            if (call.callGuest(8, 0x1faff0, 0x20141c)) // DrawWeaponTagBoard
                return;
        L20141c:
            r[17].ud[0] = 0x70;
            if (call.callGuest(8, 0x1f3f00, 0x201428)) // GetNowSelectWeapon
                return;
        L201428:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[17];
                r[5] = r[4];
                r[6] = r[18];
                if (call.callGuest(8, 0x1fc220, 0x201444)) // DrawWeaponSelectDialog
                    return;
            L201444:
                goto L201520;
            L20144c:
                r[2].ud[0] = sx(world().menuUserStatus);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4].ud[0] = 0xe6;
                    r[5].ud[0] = 0x12;
                    r[6].ud[0] = 0x96;
                    r[7] = r[16];
                    if (call.callGuest(8, 0x1f9f10, 0x201478)) // DrawBtlMenuLRCursor
                        return;
                L201478:
                    goto L201520;
                L201480:
                    r[4].ud[0] = sx(world().battleMenuReadBlock);
                    if (call.callGuest(8, 0x22d0e0, 0x20148c)) // MenuTextureReload
                        return;
                L20148c:
                    r[4].ud[0] = 0x154;
                    r[5].ud[0] = 0x78;
                    r[1].ud[0] = 0x1da0000;
                    r[6].ud[0] = sx(wepMenu(call.ram).boardKind);
                    r[7] = r[16];
                    r[8] = {};
                    if (call.callGuest(8, 0x22f7d0, 0x2014ac)) // DrawPersonalBoard
                        return;
                L2014ac:
                    r[4].ud[0] = 0x232;
                    r[5].ud[0] = 0x10c;
                    r[6] = r[16];
                    if (call.callGuest(8, 0x231060, 0x2014c0)) // CommonTrushDraw
                        return;
                L2014c0:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().menuHaveData)));
                    r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().menuTexBlock);
                        if (call.callGuest(8, 0x22d0e0, 0x2014e0)) // MenuTextureReload
                            return;
                    L2014e0:
                        r[1].ud[0] = 0x1d90000;
                        f[12] = world().sysCur.x;
                        if (call.callGuest(8, 0x1110b0, 0x2014f0)) // fptosi
                            return;
                    L2014f0:
                        r[16] = r[2];
                        r[1].ud[0] = 0x1d90000;
                        f[12] = world().sysCur.y;
                        if (call.callGuest(8, 0x1110b0, 0x201504)) // fptosi
                            return;
                    L201504:
                        r[4] = r[16];
                        r[5] = r[2];
                        r[6].ud[0] = 2;
                        r[7].ud[0] = sx(0xfffffff4);
                        r[8].ud[0] = 0x80;
                        if (call.callGuest(8, 0x22e180, 0x201520)) // DrawMenuVibeItem
                            return;
                    }
                }
            }
        }
    L201520:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        if (sd(r[3].ud[0]) < 0)
        {
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(0);
        }
        r[1].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 9;
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[16].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
        r[2].ud[0] = sx(world().menuWeapon + r[16].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x201570)) // GetWeaponHoleNum
            return;
    L201570:
        r[3].ud[0] = 0x290000;
        r[6].ud[0] = 0x293370;
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[4].ud[0] = 3;
        for (;;)
        {
        L201580:
            lq(call.ram, r[6].uw[0], &r[3]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x201580))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(wepMenu(call.ram).boardCursor)));
        r[6].ud[0] = static_cast<uint64_t>(sd(sx(((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + r[3].uw[0]) << 1) << 48) >> 48);
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[3], call.ram, call.sp() + 0xc6) = static_cast<uint16_t>(r[17].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[5], call.ram, call.sp() + 0xca) = static_cast<uint16_t>((((r[5].uw[0] << 1) + r[5].uw[0]) << 3) + 0x86);
        r[7].ud[0] = sx(r[6].uw[0] + 0xdc);
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[7], call.ram, call.sp() + 0xce) = static_cast<uint16_t>(r[7].uw[0]);
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[9], call.ram, call.sp() + 0xd2) = static_cast<uint16_t>(r[6].uw[0] + 0xf2);
        r[6].ud[0] = sx(r[3].uw[0] << 3);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(commonMenuMes1(call.ram).cellH)));
        r[4].ud[0] = sx(r[4].uw[0] + (((((r[6].uw[0] + r[3].uw[0]) << 1) + r[3].uw[0]) << 1) + 0xba));
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[11], call.ram, call.sp() + 0xd6) = static_cast<uint16_t>(r[4].uw[0]);
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[13], call.ram, call.sp() + 0xda) = static_cast<uint16_t>(r[7].uw[0]);
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[15], call.ram, call.sp() + 0xde) = static_cast<uint16_t>(r[4].uw[0]);
        r[4].ud[0] = sx(0x90u - (((r[2].uw[0] << 3) + r[2].uw[0]) << 1));
        r[3].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
        DC_MEMBER(WeaponMenuDrawFrame, screenXY[18], call.ram, call.sp() + 0xe4) = static_cast<uint16_t>(r[4].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 1));
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[3].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuDrawFrame, screenXY, call.ram, r[3].uw[0] + 0xc0)));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuDrawFrame, screenXY, call.ram, r[3].uw[0] + 0xc2)));
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[3].ud[0] = 0xc;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[19].ud[0] = 0xb4;
            r[5].ud[0] = sx(r[17].uw[0] + 0x2e);
        }
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[19].ud[0] = 0x171;
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).yesNoChoice));
            r[3].ud[0] = sx(((((r[4].uw[0] << 1) + r[4].uw[0]) << 2) + r[4].uw[0]) << 1);
            r[5].ud[0] = sx(r[3].uw[0] + 0xbe);
        }
        r[3].ud[0] = 0x290000;
        r[8].ud[0] = 0x2933a0;
        r[7].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = 6;
        for (;;)
        {
        L2016c4:
            lq(call.ram, r[8].uw[0], &r[4]);
            lq(call.ram, (r[8].uw[0] + 0x10), &r[3]);
            r[8].ud[0] = sx(r[8].uw[0] + 0x20);
            r[6].ud[0] = sx(r[6].uw[0] - 0x1);
            sq(call.ram, r[7].uw[0], &r[4]);
            sq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x20);
            if (sd(r[6].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x2016c4))
                return;
        }
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[1].x, call.ram, call.sp() + 0x100) = r[19].uw[0] + 0x19;
        r[6].ud[0] = sx(r[5].uw[0] - 0x6);
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[1].y, call.ram, call.sp() + 0x104) = r[6].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[2].x, call.ram, call.sp() + 0x110) = r[19].uw[0] + 0x1a;
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[2].y, call.ram, call.sp() + 0x114) = r[6].uw[0];
        r[3].ud[0] = sx(r[19].uw[0] + 0x18);
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[3].x, call.ram, call.sp() + 0x120) = r[3].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[3].y, call.ram, call.sp() + 0x124) = r[6].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[4].x, call.ram, call.sp() + 0x130) = r[3].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[4].y, call.ram, call.sp() + 0x134) = r[6].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[5].x, call.ram, call.sp() + 0x140) = r[3].uw[0];
        r[4].ud[0] = sx(r[5].uw[0] - 0x8);
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[5].y, call.ram, call.sp() + 0x144) = r[4].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[6].x, call.ram, call.sp() + 0x150) = r[3].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[6].y, call.ram, call.sp() + 0x154) = r[6].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[7].x, call.ram, call.sp() + 0x160) = r[3].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[7].y, call.ram, call.sp() + 0x164) = r[4].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[8].x, call.ram, call.sp() + 0x170) = r[19].uw[0] + 0x12;
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[8].y, call.ram, call.sp() + 0x174) = r[5].uw[0] - 0x18;
        r[3].ud[0] = sx(r[19].uw[0] + 0xc);
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[9].x, call.ram, call.sp() + 0x180) = r[3].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[9].y, call.ram, call.sp() + 0x184) = r[4].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[10].x, call.ram, call.sp() + 0x190) = r[3].uw[0];
        DC_MEMBER(WeaponMenuDrawFrame, cursorRects[10].y, call.ram, call.sp() + 0x194) = r[4].uw[0];
        r[3].ud[0] = sx(((r[2].uw[0] << 4) + call.sp()) + 0xf0);
        r[2].ud[0] = sx(call.sp() + 0xb0);
        f[3] = DC_FIELD(IntRect, x, call.ram, r[3].uw[0]);
        f[2] = DC_FIELD(IntRect, y, call.ram, r[3].uw[0]);
        f[1] = DC_FIELD(IntRect, w, call.ram, r[3].uw[0]);
        f[0] = DC_FIELD(IntRect, h, call.ram, r[3].uw[0]);
        DC_MEMBER(WeaponMenuDrawFrame, cursor.x, call.ram, r[2].uw[0]) = f[3];
        DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, r[2].uw[0] + 0x4) = f[2];
        DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, r[2].uw[0] + 0x8) = f[1];
        DC_MEMBER(WeaponMenuDrawFrame, cursor.h, call.ram, r[2].uw[0] + 0xc) = f[0];
        if (call.callGuest(8, 0x1f3f00, 0x201790)) // GetNowSelectWeapon
            return;
    L201790:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
            r[1].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x1a0);
                r[3].ud[0] = sx(call.sp() + 0xb0);
                f[3] = DC_MEMBER(WeaponMenuDrawFrame, cursorRects[11].x, call.ram, r[4].uw[0]);
                f[2] = DC_MEMBER(WeaponMenuDrawFrame, cursorRects[11].y, call.ram, r[4].uw[0] + 0x4);
                f[1] = DC_MEMBER(WeaponMenuDrawFrame, cursorRects[11].w, call.ram, r[4].uw[0] + 0x8);
                f[0] = DC_MEMBER(WeaponMenuDrawFrame, cursorRects[11].h, call.ram, r[4].uw[0] + 0xc);
                DC_MEMBER(WeaponMenuDrawFrame, cursor.x, call.ram, r[3].uw[0]) = f[3];
                DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, r[3].uw[0] + 0x4) = f[2];
                DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, r[3].uw[0] + 0x8) = f[1];
                DC_MEMBER(WeaponMenuDrawFrame, cursor.h, call.ram, r[3].uw[0] + 0xc) = f[0];
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[3].ud[0] = 0xc;
        if (r[4].ud[0] == r[3].ud[0])
        {
            DC_MEMBER(WeaponMenuDrawFrame, cursor.x, call.ram, call.sp() + 0xb0) = r[19].uw[0] + 0x19;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, call.sp() + 0xb4) = r[5].uw[0] - 0x4;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8) = 0x60;
            r[3].ud[0] = 0x18;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.h, call.ram, call.sp() + 0xbc) = r[3].uw[0];
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0xa;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 9;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L201ac4;
                r[3].ud[0] = 5;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L201ac4;
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    goto L201ac4;
                }
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sd(sx(wepMenu(call.ram).boardCursor)) < 4 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L201ac4;
                r[18] = {};
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                r[2].ud[0] = sx(world().menuWeapon);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1fbeb0, 0x20188c)) // NowWeaponStatusValue
                    return;
            L20188c:
                r[5].ud[0] = 4;
                goto L2018b8;
                for (;;)
                {
                L201898:
                    r[4].ud[0] = sx(r[5].uw[0] - 0x3);
                    r[3].ud[0] = r[2].ud[0] & sx(1u << (r[4].uw[0] & 31));
                    if (r[3].ud[0] != 0)
                    {
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
                    }
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L2018b8:
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        break;
                    if (call.checkpoint(32, 0x201898))
                        return;
                }
                r[5].ud[0] = sx((r[17].uw[0] + 0x4e) + r[18].uw[0]);
                r[3].ud[0] = sx(r[5].uw[0] - 0x6);
                DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, call.sp() + 0xb4) = r[3].uw[0];
                goto L201ac4;
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(wepMenu(call.ram).boardPage);
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    goto L201980;
                }
                r[1].ud[0] = 0x1da0000;
                r[6].ud[0] = sx(wepMenu(call.ram).boardCursor);
                r[5].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
                r[4].ud[0] = call.ctx->hi;
                r[19].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) + 0x154);
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(wepMenu(call.ram).boardScroll);
                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
                if (r[5].ud[0] == 0)
                {
                    call.ctx->pc = 0x201958; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(((r[4].uw[0] << 2) + r[4].uw[0]) << 3);
                r[5].ud[0] = sx(r[3].uw[0] + 0x7e);
            }
            else
            {
                r[19].ud[0] = 0x220;
                r[5].ud[0] = 0x110;
            }
        L201980:
            DC_MEMBER(WeaponMenuDrawFrame, cursor.x, call.ram, call.sp() + 0xb0) = r[19].uw[0] + 0xc;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, call.sp() + 0xb4) = r[5].uw[0] - 0x8;
            r[3].ud[0] = 0x26;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.h, call.ram, call.sp() + 0xbc) = r[3].uw[0];
            DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        goto L201aac;
                    }
                    r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[19].ud[0] = 0x24;
                        r[5].ud[0] = sx((((r[6].uw[0] << 2) + r[6].uw[0]) << 2) + 0x114);
                        r[3].ud[0] = 0xca;
                        DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
                        goto L201aac;
                    }
                    r[19].ud[0] = 0x2a;
                    r[5].ud[0] = sx(((r[6].uw[0] - 0x2) << 4) + 0x148);
                    r[3].ud[0] = 0xc4;
                    DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
                    goto L201aac;
                }
                r[19].ud[0] = 0x2a;
                r[5].ud[0] = sx((((r[6].uw[0] << 1) + r[6].uw[0]) << 3) + 0x112);
                r[3].ud[0] = 0xc4;
                DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
            }
            else
            {
                r[3].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                if (r[3].ud[0] == 0)
                {
                    call.ctx->pc = 0x201a60; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[19].ud[0] = sx((((((r[4].uw[0] << 1) + r[4].uw[0]) << 2) + r[4].uw[0]) << 3) + 0x28);
                r[3].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                r[4].ud[0] = call.ctx->hi;
                r[5].ud[0] = sx((((r[4].uw[0] << 1) + r[4].uw[0]) << 3) + 0x112);
                r[3].ud[0] = 0x66;
                DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
            }
        L201aac:
            DC_MEMBER(WeaponMenuDrawFrame, cursor.x, call.ram, call.sp() + 0xb0) = r[19].uw[0] + 0x1c;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, call.sp() + 0xb4) = r[5].uw[0] - 0x6;
            r[3].ud[0] = 0x18;
            DC_MEMBER(WeaponMenuDrawFrame, cursor.h, call.ram, call.sp() + 0xbc) = r[3].uw[0];
        }
    L201ac4:
        r[7].ud[0] = sx((world().menuUserStatus + 0x504) + 0x7ff8);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[18].ud[0] = 0x40;
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().menuHaveData)));
            r[4].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
            if (r[4].ud[0] == 0)
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x12);
                r[5].ud[0] = sx(r[5].uw[0] + 0xe);
                r[18].ud[0] = 0x80;
                goto L201b8c;
            }
            r[4].ud[0] = 9;
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[6].ud[0] = sx(r[16].uw[0] + world().menuWeapon);
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx((wepMenu(call.ram).boardCursor << 5) + r[6].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x28)));
                r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L201b74;
            }
            r[4].ud[0] = 0xa;
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[7].uw[0] + (wepMenu(call.ram).boardCursor << 5))));
                r[4].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                L201b74:
                    r[19].ud[0] = sx(r[19].uw[0] + 0xa);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x18);
                    r[18].ud[0] = 0x60;
                    goto L201b8c;
                }
            }
            r[18].ud[0] = 0x40;
        }
    L201b8c:
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.x;
        f[2] = 0x40800000;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[19].uw[0]), f[1]), f[2]));
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = f[0];
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.y;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[5].uw[0]), f[1]), f[2]));
        r[1].ud[0] = 0x1d90000;
        world().sysCur.y = f[0];
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[4].ud[0] = 0xe;
        if (r[5].ud[0] != r[4].ud[0])
        {
            r[4].ud[0] = 0xb;
            if (r[5].ud[0] != r[4].ud[0])
            {
                r[4].ud[0] = 0xa;
                if (r[5].ud[0] != r[4].ud[0])
                {
                    r[4].ud[0] = 9;
                    if (r[5].ud[0] != r[4].ud[0])
                    {
                        r[4].ud[0] = 8;
                        if (r[5].ud[0] != r[4].ud[0])
                        {
                            r[4].ud[0] = 7;
                            if (r[5].ud[0] != r[4].ud[0])
                            {
                                r[4].ud[0] = 4;
                                if (r[5].ud[0] != r[4].ud[0])
                                {
                                    r[4].ud[0] = 2;
                                    if (r[5].ud[0] != r[4].ud[0])
                                    {
                                        r[4].ud[0] = 1;
                                        if (r[5].ud[0] != r[4].ud[0])
                                        {
                                            goto L201cbc;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                r[3].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).anchorMode = r[3].uw[0];
                goto L201df4;
            }
        }
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).anchorMode = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x201c94)) // MenuTextureReload
            return;
    L201c94:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x14dd90, 0x201ca4)) // ClsMes::Step
            return;
    L201ca4:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x153310, 0x201cb4)) // ClsMes::DrawMesWin
            return;
    L201cb4:
        goto L201df4;
    L201cbc:
        r[16] = {};
        if (r[3].ud[0] == 0)
        {
            r[16] = r[4];
        }
        r[2].ud[0] = 0xd;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = 0x190;
            r[5].ud[0] = 0xbe;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1f3fe0, 0x201cec)) // DrawDngYesNoDialog
                return;
        L201cec:
            r[2].ud[0] = 0x290000;
            r[4].ud[0] = sx(call.sp() + 0x1f0);
            f[0] = weaponMenuMesOffsets(call.ram).lang4And5;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(weaponMenuMesOffsets(call.ram).lang6));
            dword(call, r[4].uw[0]) = dword(call, 0x293460u);
            word(call, r[4].uw[0] + 0x8) = f[0];
            half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).anchorMode = 0xffffffff;
            r[2].ud[0] = sx(world().menuLanguage);
            r[3].ud[0] = sx((r[2].uw[0] << 1) + call.sp());
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponMenuDrawFrame, mesOffsets, call.ram, r[3].uw[0] + 0x1f0)));
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).x = r[2].uw[0] + 0x190;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponMenuDrawFrame, mesOffsets, call.ram, r[3].uw[0] + 0x1f1)));
            r[2].ud[0] = sx(r[2].uw[0] + 0xbe);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).y = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x201d58)) // MenuTextureReload
                return;
        L201d58:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x14dd90, 0x201d68)) // ClsMes::Step
                return;
        L201d68:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x153310, 0x201d78)) // ClsMes::DrawMesWin
                return;
        }
    L201d78:
        f[12] = bozo::ps2f::fromInt(DC_MEMBER(WeaponMenuDrawFrame, cursor.x, call.ram, call.sp() + 0xb0));
        f[0] = DC_MEMBER(WeaponMenuDrawFrame, cursor.y, call.ram, call.sp() + 0xb4);
        f[13] = bozo::ps2f::fromInt(f[0]);
        r[4].ud[0] = sx(DC_MEMBER(WeaponMenuDrawFrame, cursor.w, call.ram, call.sp() + 0xb8));
        r[5].ud[0] = sx(DC_MEMBER(WeaponMenuDrawFrame, cursor.h, call.ram, call.sp() + 0xbc));
        r[6] = r[16];
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x217b00, 0x201da4)) // DrawMenuWaku
            return;
    L201da4:
        r[17].ud[0] = 1;
        r[2].ud[0] = sd(r[18].ud[0]) < 128 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[17] = {};
        }
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.x;
        if (call.callGuest(8, 0x1110b0, 0x201dc8)) // fptosi
            return;
    L201dc8:
        r[16] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.y;
        if (call.callGuest(8, 0x1110b0, 0x201ddc)) // fptosi
            return;
    L201ddc:
        r[4] = r[16];
        r[5] = r[2];
        r[6] = r[17];
        r[7] = r[18];
        if (call.callGuest(8, 0x216f40, 0x201df4)) // DrawMenuObjectVibe
            return;
    L201df4:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x200, saves);
    }
    DC_RESUMES(0x200c80, 0x200cb4, 0x200d60, 0x200d5c, 0x200e64, 0x200e70, 0x200eac, 0x200d6c, 0x200ee0, 0x201000,
               0x201048, 0x201078, 0x2010c8, 0x2010fc, 0x201214, 0x201234, 0x201250, 0x201260, 0x20144c, 0x20141c,
               0x2013f4, 0x201290, 0x201308, 0x2013d4, 0x201360, 0x201480, 0x2012a4, 0x2012c4, 0x2012e8, 0x201300,
               0x20131c, 0x201358, 0x20136c, 0x201384, 0x20138c, 0x20139c, 0x2013a4, 0x2013ec, 0x2013fc, 0x201428,
               0x201444, 0x201478, 0x20148c, 0x2014ac, 0x2014c0, 0x2014e0, 0x2014f0, 0x201504, 0x201520, 0x201570,
               0x201580, 0x2016c4, 0x201790, 0x20188c, 0x201898, 0x201c94, 0x201ca4, 0x201cb4, 0x201cec, 0x201d58,
               0x201d68, 0x201d78, 0x201da4, 0x201dc8, 0x201ddc, 0x201df4);

    // void DrawWepVolumeDisplay(int, int, WEAPON_HAVE *, int): a weapon's values' bars drawn.
    DC_FUNCTION(0x1f92d0, "DrawWepVolumeDisplay__FiiP11WEAPON_HAVEi", void, DrawWepVolumeDisplay, (int a0, int a1, Pointer<WeaponHave> a2, int a3))
    {
        Frame<0x220> frame;
        World &w = world();
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a2->weaponId)));
        if (!weaponData)
            return;
        WeaponAllValueSet(a2, frame + 0xb0, 0);
        Pointer<IntRect>(frame + 0x1b0)->x = 272;
        int n = frame + 0x1b4;
        Member(IntRect, y, uint32_t(n)) = 204;
        int n2 = frame + 0x1b8;
        Member(IntRect, w, uint32_t(n2)) = 16;
        int n3 = frame + 0x1bc;
        Member(IntRect, h, uint32_t(n3)) = 16;
        Pointer<IntRect>(frame + 0x1c0)->x = a0;
        int n4 = frame + 0x1c4;
        Member(IntRect, y, uint32_t(n4)) = a1;
        Member(IntRect, w, frame + 0x1c8) = Member(IntRect, w, uint32_t(n2));
        Member(IntRect, h, frame + 0x1cc) = Member(IntRect, h, uint32_t(n3));
        *Pointer<Quad>(frame + 0x1d0) = *Pointer<Quad>(0x293040);
        int element = int8_t(a2->element);
        if (element < 5)
        {
            Pointer<IntRect>(frame + 0x210)->x = 224;
            Member(IntRect, y, frame + 0x214) = element << 4;
            Member(IntRect, w, frame + 0x218) = 32;
            Member(IntRect, h, frame + 0x21c) = 16;
            Pointer<IntRect>(frame + 0x200)->x = a0;
            Member(IntRect, y, frame + 0x204) = a1 - 16;
            Member(IntRect, w, frame + 0x208) = 32;
            Member(IntRect, h, frame + 0x20c) = 16;
            DrawMenu2DSprite(w.charaFaceTexture, frame + 0x200, frame + 0x210, a3);
        }
        *Pointer<Quad>(frame + 0x1e0) = *Pointer<Quad>(0x293050);
        Member(DrawWepVolumeDisplayFrame, values[0], frame + 0x1e0) = int16_t(Member(WeaponHave, attack, frame + 0xb4));
        Member(DrawWepVolumeDisplayFrame, values[1], frame + 0x1e4) = int16_t(Member(WeaponHave, endurance, frame + 0xb6));
        Member(DrawWepVolumeDisplayFrame, values[2], frame + 0x1e8) = int16_t(Member(WeaponHave, speed, frame + 0xb8));
        Member(DrawWepVolumeDisplayFrame, values[3], frame + 0x1ec) = int16_t(Member(WeaponHave, magic, frame + 0xba));
        Float nowWeaponRate = GetNowWeaponRate(frame + 0xb0);
        *Pointer<Quad>(frame + 0x1f0) = *Pointer<Quad>(0x293060);
        Member(DrawWepVolumeDisplayFrame, maxima[0], frame + 0x1f0) = int16_t(weaponData->attackMax);
        Member(DrawWepVolumeDisplayFrame, maxima[3], frame + 0x1fc) = int16_t(weaponData->magicMax);
        Member(DrawWepVolumeDisplayFrame, maxima[0], frame + 0x1f0) = fptosi(Float(int(Member(DrawWepVolumeDisplayFrame, maxima[0], frame + 0x1f0))) * nowWeaponRate);
        int n5 = frame + 0x1fc;
        Member(DrawWepVolumeDisplayFrame, maxima[3], uint32_t(n5)) = fptosi(Float(int(Member(DrawWepVolumeDisplayFrame, maxima[3], uint32_t(n5)))) * nowWeaponRate);
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            Pointer<DrawWepVolumeDisplayFrame> drawWepVolumeDisplayFrame((i << 2) + (frame + 0));
            int maxima = drawWepVolumeDisplayFrame->maxima[0];
            int n6 = drawWepVolumeDisplayFrame.address + 480;
            if (maxima < int(Element(DrawWepVolumeDisplayFrame, values, uint32_t(n6))))
                Element(DrawWepVolumeDisplayFrame, values, uint32_t(n6)) = maxima;
            DrawMenu2DSprite(w.wepStatusTexture, frame + 0x1c0, frame + 0x1b0, a3);
            int width = Member(ScreenRect, width, frame + 0x1d8);
            DrawMenuNumber(Element(DrawWepVolumeDisplayFrame, values, uint32_t(n6)), Pointer<IntRect>(frame + 0x1c0)->x + Member(IntRect, w, uint32_t(n2)) + ((width << 1) + width) - 2, Member(IntRect, y, uint32_t(n4)) + 2, w.wepStatusTexture, frame + 0x1d0, 1, a3);
            i++;
            int h = Member(IntRect, h, uint32_t(n3));
            Member(IntRect, y, uint32_t(n4)) += h;
            Member(IntRect, y, uint32_t(n)) += h;
        }
    }

    // void RepairAndLevelUpDraw(int, int, int): the repair and level-up board drawn.
    DC_ROUTINE(0x2007b0, "RepairAndLevelUpDraw__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2007f4: goto L2007f4;
        case 0x200804: goto L200804;
        case 0x20083c: goto L20083c;
        case 0x200858: goto L200858;
        case 0x2008a0: goto L2008a0;
        case 0x2008ec: goto L2008ec;
        case 0x200944: goto L200944;
        case 0x20081c: goto L20081c;
        case 0x200968: goto L200968;
        case 0x2009ec: goto L2009ec;
        case 0x200a04: goto L200a04;
        case 0x200a14: goto L200a14;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[4].ud[0] = sx(r[21].uw[0] - 0xa);
        f[12] = gpWord(call, -0x7d00);
        f[13] = gpWord(call, -0x7d24);
        if (call.callGuest(8, 0x217a60, 0x2007f4)) // MenuHelpWinDraw
            return;
    L2007f4:
        r[16].ud[0] = sx(r[20].uw[0] + 0xe);
        r[4].ud[0] = sx(world().battleMenuReadBlock);
        if (call.callGuest(8, 0x22d0e0, 0x200804)) // MenuTextureReload
            return;
    L200804:
        r[3].ud[0] = sx(call.sp() + 0xc0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7770));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[17] = {};
        goto L20094c;
        for (;;)
        {
        L20081c:
            r[2].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
            r[18].ud[0] = sx(word(call, r[2].uw[0] + 0xc0));
            r[4].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0] << 48) >> 48);
            r[5].ud[0] = sx(world().menuItems);
            if (call.callGuest(8, 0x232130, 0x20083c)) // GetNowItemNum
                return;
        L20083c:
            r[22] = r[2];
            r[4].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0] << 48) >> 48);
            r[5].ud[0] = sx(call.sp() + 0xc8);
            r[6].ud[0] = sx(call.sp() + 0xcc);
            if (call.callGuest(8, 0x22dd90, 0x200858)) // RetCTex
                return;
        L200858:
            r[4].ud[0] = sx(word(call, call.sp() + 0xcc));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = word(call, call.sp() + 0xc8);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[4].uw[0];
            r[4].ud[0] = 0x20;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[4].uw[0];
            r[3].ud[0] = sx(r[21].uw[0] + 0x10);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[3].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[4].uw[0];
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2008a0)) // DrawMenu2DSprite
                return;
        L2008a0:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0x60;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = 0x58;
            r[3].ud[0] = 0x10;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[21].uw[0] + 0x9a;
            r[2].ud[0] = sx(r[16].uw[0] + 0x8);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
            r[4].ud[0] = sx(w.btStatus2Texture);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2008ec)) // DrawMenu2DSprite
                return;
        L2008ec:
            r[5].ud[0] = sx(r[21].uw[0] + 0xc0);
            r[2].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x200900; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            if (sd(r[2].ud[0]) > 0)
            {
                r[1].ud[0] = 0x290000;
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(numberSprite(call.ram).digitW) >> 1));
                r[5].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            }
            r[6].ud[0] = sx(r[16].uw[0] + 0x8);
            r[4] = r[22];
            r[7].ud[0] = sx(world().stayTexture);
            r[2].ud[0] = 0x290000;
            r[8].ud[0] = 0x292b20;
            r[9].ud[0] = 2;
            r[10] = r[19];
            if (call.callGuest(8, 0x217dc0, 0x200944)) // DrawMenuNumber
                return;
        L200944:
            r[16].ud[0] = sx(r[16].uw[0] + 0x22);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L20094c:
            r[2].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20081c))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes3(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x200968)) // MenuTextureReload
            return;
    L200968:
        r[4].ud[0] = sx(r[21].uw[0] + 0x36);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[0].x = r[4].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[0].y = r[20].uw[0] + 0xc;
        r[3].ud[0] = sx(r[21].uw[0] + 0x4a);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[1].x = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[1].y = r[20].uw[0] + 0x1c;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[2].x = r[4].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[2].y = r[20].uw[0] + 0x2e;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[3].x = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lines[3].y = r[20].uw[0] + 0x3e;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
        r[5].ud[0] = 0x1a7;
        if (r[2].ud[0] != r[5].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x150550, 0x2009ec)) // ClsMes::MakeMesWin
                return;
        }
    L2009ec:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).alpha = r[19].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x14dd90, 0x200a04)) // ClsMes::Step
            return;
    L200a04:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x153310, 0x200a14)) // ClsMes::DrawMesWin
            return;
    L200a14:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x2007b0, 0x2007f4, 0x200804, 0x20083c, 0x200858, 0x2008a0, 0x2008ec, 0x200944, 0x20081c, 0x200968,
               0x2009ec, 0x200a04, 0x200a14);

    // void DrawDngYesNoDialog(int, int, int): the yes / no dialog drawn.
    DC_FUNCTION(0x1f3fe0, "DrawDngYesNoDialog__Fiii", void, DrawDngYesNoDialog, (int a0, int a1, int a2))
    {
        Frame<0x70> frame;
        Pointer<IntRect>(frame + 0x50)->x = a0;
        int n = frame + 0x54;
        Member(IntRect, y, uint32_t(n)) = a1;
        Member(IntRect, w, frame + 0x58) = 96;
        Member(IntRect, h, frame + 0x5c) = 32;
        Pointer<IntRect>(frame + 0x60)->x = 0;
        int n2 = frame + 0x64;
        Member(IntRect, y, uint32_t(n2)) = 0;
        Member(IntRect, w, frame + 0x68) = 96;
        Member(IntRect, h, frame + 0x6c) = 32;
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return;
            loopTurned();
            DrawMenu2DSprite(world().btStatus2Texture, frame + 0x50, frame + 0x60, a2);
            Member(IntRect, y, uint32_t(n)) += 28;
            Member(IntRect, y, uint32_t(n2)) += 32;
            i++;
        }
    }

    // void InitWeaponSelect(int, int): the weapon select set up: the character's weapons, the scroll
    // (weaponSelectScroll, weaponSelectSpeed), the models.
    DC_FUNCTION(0x1fc750, "InitWeaponSelect__Fii", void, InitWeaponSelect, (int a0, int a1))
    {
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, 0x1d9ea84, 1, 2);
        wepMenu().openMode = a0;
        wepMenu().screen = 0;
        wepMenu().character = a1;
        if (a0 != 2)
        {
            if (a0 != 1)
            {
                if (!a0)
                {
                    wepMenu().step = 1;
                    w.menuHaveData = 0x1d9eab4;
                }
            }
            else
                wepMenu().step = 0;
        }
        wepMenu().stepFrames = 0;
        StartReadWepMDS(w.menuModelBuffer, a1);
        w.menuWeaponModelRead = 0;
        w.menuWeapon = w.menuUserStatus + a1 * 2728 + 17676;
        for (int i = 0; turn(i < 10); i++)
        {
            int n = ((i << 5) - i) << 3;
            Pointer<WeaponHave> weaponHave(w.menuWeapon + n);
            if (int16_t(weaponHave->weaponId) < 257)
            {
                at_103568(weaponHave.address, 0, 248);
                Pointer<WeaponHave>(w.menuWeapon + n)->weaponId = 65535;
            }
        }
        wepMenu().weaponSlot = Pointer<CDngStatusData>(a1 + w.menuUserStatus)->weaponSlots[0];
        int weaponSlot = int8_t(wepMenu().weaponSlot);
        if (weaponSlot < 0 || weaponSlot >= 10)
            wepMenu().weaponSlot = 0;
        w.sysCur.x = Float(235.0f).bits;
        w.sysCur.y = Float(165.0f).bits;
        wepMenu().character = a1;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            int n2 = ((i2 << 1) + i2) << 2;
            int n3 = int8_t(Pointer<SysCharaSlot>(n2 + 0x292b50)->chara) - int8_t(wepMenu().character);
            Member(SysCharaSlot, x, uint32_t(n2 + 0x292b54)) = Float((((((n3 << 3) - n3) << 3) - n3) << 1) + 270).bits;
            Member(SysCharaSlot, y, uint32_t(n2 + 0x292b58)) = Float(14.0f).bits;
        }
        int weaponSlot2 = int8_t(wepMenu().weaponSlot);
        w.weaponSelectScroll = Float(232 - weaponSlot2 * 214).bits;
        w.weaponSelectSpeed = (2.0f + 16.0f * Float(0 - weaponSlot2)).bits;
        w.weaponSelectWave = *Pointer<uint32_t>(0x2a18a0);
        wepMenu().stepMessage = 255;
        menuWepLevelUp().buildModelFlag = 0;
        ClsMes_Preset(0x1da3b10, 1);
        commonMenuMes3().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes3().frameStyle = 0;
        atoraNameMes().numberZero = 0;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        atoraNameMes().frameStyle = 0;
        atoraNameMes().shiftPunct = 1;
        at_103568(atoraNameMes().glyphBuf, 0, 256);
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n4 = i3 << 2;
            Element(ClsMes, textVars, uint32_t(n4 + 0x1da69b0)) = -1;
            Element(ClsMes, numbers, uint32_t(n4 + 0x1da69d8)) = 0;
        }
        atoraNameMes().maxCols = 16;
        ClsMes_Preset(0x1da52d0, 4);
        atoraNameMes().mesId = -1;
        MenuClsMes_InitData(0x1d903f0);
        *Pointer<uint32_t>(menuMes().windowPtr + 44) = 16;
        *Pointer<uint32_t>(menuMes().windowPtr + 48) = 16;
    }

    // void ExitWeaponMenuSelect(): the weapon select left: its models freed, the menu's weapon kept.
    DC_FUNCTION(0x1fcb20, "ExitWeaponMenuSelect__Fv", void, ExitWeaponMenuSelect, ())
    {
        World &w = world();
        int chara = int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara);
        if (!w.menuMode && chara == int8_t(wepMenu().character))
            DngWeaponEquipModelBuild(chara, w.menuWeaponModel, w.menuModelBuffer);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.menuWeaponModel);
        CTextureManager_CleanUpTextureList(0x1c75870);
        BtlMenuTexBlockEnter();
        w.battleMenuFlag = 18;
        commonMenuMes3().cols = 70;
        commonMenuMes3().rows = 10;
        commonMenuMes3().lineCount = 0;
        commonMenuMes3().textWidthPx = 0;
        commonMenuMes3().textHeightPx = 0;
        commonMenuMes3().fade = 0;
        commonMenuMes3().fadeIn = 1;
        commonMenuMes3().textSpeed = commonMenuMes3().textSpeedNormal;
        commonMenuMes3().pageEnd = 0;
        commonMenuMes3().shownChars = 0;
        commonMenuMes3().entriesDone = 0;
        commonMenuMes3().pageStart = 0;
        commonMenuMes3().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da3b10);
        commonMenuMes3().clutDefault = commonMenuMes3().clutNow;
        commonMenuMes3().waitFrames = 0;
        commonMenuMes3().pageFrames = 0;
        commonMenuMes3().pageAutoFrames = 0;
        commonMenuMes3().mesId = -1;
        commonMenuMes3().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da51f0)) = -1;
        for (int i2 = 0; turn(i2 < 8); i2++)
            Element(ClsMes, numbers, uint32_t((i2 << 2) + 0x1da5218)) = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n = i3 << 3;
            Pointer<MesLinePos>(n + 0x1da5260)->x = -1;
            Member(MesLinePos, y, uint32_t(n + 0x1da5264)) = -1;
        }
        ClsMes_Preset(0x1da3b10, 1);
        commonMenuMes3().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes3().cellH = 22;
        commonMenuMes3().numberNarrow = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().shiftPunct = 0;
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes1().numberNarrow = 0;
        ForBackMenu();
        w.battleMenuFlag = 0;
    }

    // void WeaponMenuSelect(): the weapon select's frame: its keys, the scroll, the weapon equipped.
    DC_FUNCTION(0x1fcdf0, "WeaponMenuSelect__Fv", void, WeaponMenuSelect, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        int n, step, toFromSelect, menuWeaponModelRead, step2, menuKind, step3, i, character, weaponSlots;
        int character2, weaponSlot, boardCursor, screen, character3, elemChoice, buildMes, buildUps, weaponMsgNo2, level;
        int n2, weaponSlot2, n3, elemChoice2, n4, column, n5, row, screen2, screenMes;
        int n6, half08, weaponId, step4, i2, n7, n8, buildUps2, buildUps3, itemId;
        int weaponData, boardPage, itemId2, itemId3, n9, step5, n10, mesId, number, n11;
        int screen3, i3, n12, i4, n13, n14, n15, shownWeapons, buildUps4, n16;
        int buildUps5, mesId2, step6;
        Pointer<WeaponHave> weapon, nowSelectWeapon, nowSelectWeapon2, weaponHave, weaponHave2;
        uint64_t screens8To11;
        Pointer<WeaponMenuSelectFrame> weaponMenuSelectFrame, weaponMenuSelectFrame2;
        Pointer<ItemInfo> commonItemInfo;
        Pointer<AttachList> attachList;
        Float steps8And9;
        n = -1;
        step = int16_t(wepMenu().step);
        if (step != 2)
        {
            if (step == 1)
                n = 0;
        }
        else
            n = 1;
        toFromSelect = ToFromSelect(n);
        menuWeaponModelRead = w.menuWeaponModelRead;
        if (menuWeaponModelRead == 1)
        {
            w.menuChara++;
            if (int(w.menuChara) >= 4)
                w.menuWeaponModelRead = 2;
        }
        else if (!menuWeaponModelRead)
        {
            if (!menuWepLevelUp().buildModelFlag)
            {
                if (ReadBGSync())
                    return;
                if (w.menuWeaponModelRead)
                    goto L1;
                w.menuWeaponModelRead = EnterWeaponModel(int8_t(wepMenu().character), w.menuWeaponModel, int8_t(wepMenu().weaponSlot));
                BtlMenuTexBlockEnter();
                w.menuChara = 0;
                wepMenu().stepFrames = 0;
            }
            if (int8_t(menuWepLevelUp().buildModelFlag) == 1)
            {
                WeaponModelBuildFunc(int8_t(wepMenu().character), w.menuWeaponModel);
                w.menuChara = 0;
                menuWepLevelUp().buildModelFlag = 0;
                w.menuWeaponModelRead++;
            }
        }
    L1:
        if (wepMenu().step)
            wepMenu().stepFrames++;
        else
            wepMenu().stepFrames = 0;
        step2 = int16_t(wepMenu().step);
        if (uint32_t(step2) < 15)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
                goto L2;
            case 1:
                if (Float(int(wepMenu().stepFrames)) <= 18.0f || !toFromSelect || !w.menuWeaponModelRead)
                    goto L3;
                w.battleMenuFlag = 2;
                wepMenu().step = 0;
                wepMenu().stepFrames = 0;
                goto L3;
            case 2:
                if (int(wepMenu().stepFrames) < 21 || !toFromSelect)
                    goto L3;
                ExitWeaponMenuSelect();
                goto L3;
            case 3:
            case 6:
                goto L3;
            case 4:
                break;
            case 5:
                if (asFloat(w.weaponSelectWave) >= asFloat(*Pointer<uint32_t>(0x2a18a0)))
                    wepMenu().step = 0;
                break;
            case 7:
            case 8:
            case 9:
            case 10:
                if (menuWepLevelUp().lockFlag || !CGamePad_Down(0x1cbc540, 96))
                    goto L3;
                menuKind = int16_t(menuWepLevelUp().menuKind);
                if (menuKind != 6 && menuKind != 3 && menuKind != 9 && menuKind != 11)
                    goto L3;
                weapon = Pointer<WeaponHave>(menuWepLevelUp().weaponPtr);
                step3 = int16_t(wepMenu().step);
                if (step3 != 10 && step3 != 9)
                {
                    if (step3 != 8)
                    {
                        if (step3 == 7)
                        {
                            CWeaponLevelUp_SetLevelUpWeaponData(0x1daa8e0);
                            weapon->level++;
                            weapon->starTotal += int16_t(menuWepLevelUp().expGain);
                            for (i = 0; turn(i < 6); i++)
                                at_103568(weapon.address + (i << 5) + 40, 0, 32);
                        }
                    }
                    else
                    {
                        character = int8_t(wepMenu().character);
                        weaponSlots = int8_t(Pointer<CDngStatusData>(character + w.menuUserStatus)->weaponSlots[0]);
                        if (int8_t(wepMenu().weaponSlot) == weaponSlots || int16_t(Pointer<CharaWeapons>(w.menuWeapon)->weapons[weaponSlots].weaponId) < 257)
                            EquipDefaultWeapon(character);
                        menuWepLevelUp().hideMessage = 0;
                    }
                }
                if (int16_t(wepMenu().step) != 10)
                    CWeaponLevelUp_SetSnd(0x1daa8e0, int16_t(menuWepLevelUp().soundA), int16_t(menuWepLevelUp().soundB), 7);
                CWeaponLevelUp_Initialize(0x1daa8e0);
                wepMenu().step = 0;
                goto L3;
            case 11:
                if (!CGamePad_Down(0x1cbc540, 96))
                    goto L3;
                wepMenu().step = 0;
                wepMenu().stepMessage = 255;
                goto L3;
            case 12:
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    nowSelectWeapon = Pointer<WeaponHave>(GetNowSelectWeapon());
                    if (IsDefaultWeapon(int16_t(nowSelectWeapon->weaponId)) >= 0)
                    {
                        ComMenuSePlay(2);
                        wepMenu().step = 14;
                    }
                    else if (int16_t(nowSelectWeapon->weaponId) == 268 && !GetMenuHebikiriFlag())
                    {
                        wepMenu().step = 14;
                        ComMenuSePlay(2);
                    }
                    else
                    {
                        wepMenu().step = 13;
                        ComMenuSePlay(1);
                    }
                }
                else if (CGamePad_Down(0x1cbc540, 32800))
                {
                    wepMenu().step = 0;
                    ComMenuSePlay(0);
                }
                if (wepMenu().step)
                    goto L3;
                wepMenu().boardCursor = 0;
                goto L3;
            case 13:
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (wepMenu().yesNoChoice)
                        wepMenu().yesNoChoice = 0;
                    else
                        wepMenu().yesNoChoice = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    if (!wepMenu().yesNoChoice)
                    {
                        nowSelectWeapon2 = Pointer<WeaponHave>(GetNowSelectWeapon());
                        if (IsDefaultWeapon(int16_t(nowSelectWeapon2->weaponId)) >= 0)
                            ComMenuSePlay(2);
                        else
                        {
                            InitHaveWep(nowSelectWeapon2);
                            ComMenuSePlay(1);
                            wepMenu().step = 0;
                            character2 = int8_t(wepMenu().character);
                            if (int8_t(wepMenu().weaponSlot) == int8_t(Pointer<CDngStatusData>(character2 + w.menuUserStatus)->weaponSlots[0]))
                                EquipDefaultWeapon(character2);
                            ComMenuSePlay(1);
                        }
                    }
                    else
                    {
                        wepMenu().step = 0;
                        ComMenuSePlay(2);
                    }
                }
                else if (CGamePad_Down(0x1cbc540, 32800))
                {
                    wepMenu().step = 0;
                    ComMenuSePlay(0);
                }
                if (wepMenu().step)
                    goto L3;
                wepMenu().boardCursor = 0;
                wepMenu().screen = 0;
                goto L3;
            default:
                if (!CGamePad_Down(0x1cbc540, 96))
                    goto L3;
                wepMenu().step = 0;
                goto L3;
            }
            if (int(wepMenu().stepFrames) >= 26)
                wepMenu().step = 0;
        L2:
            weaponSlot = int8_t(wepMenu().weaponSlot);
            boardCursor = wepMenu().boardCursor;
            screen = int16_t(wepMenu().screen);
            character3 = int8_t(wepMenu().character);
            elemChoice = int8_t(wepMenu().elemChoice);
            if (uint32_t(screen) < 12)
            {
                jumpTable();
                switch (screen)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    if (GetMenuCharaEffectReadFlag())
                    {
                        if (!ReadBGSync())
                            SetMenuCharaEffectReadFlag(0);
                    }
                    else
                        WeaponSelectKey();
                    break;
                default:
                    WeaponMenuAttachModeKey();
                    break;
                }
            }
            if (weaponSlot != int8_t(wepMenu().weaponSlot) || (screen == int16_t(wepMenu().screen) && boardCursor != wepMenu().boardCursor) || character3 != int8_t(wepMenu().character) || elemChoice != int8_t(wepMenu().elemChoice))
                ComMenuSePlay(0);
        }
    L3:
        buildMes = 0;
        buildUps = -1;
        weaponMsgNo2 = -499;
        level = 0;
        n2 = w.menuUserStatus + 34044;
        weaponSlot2 = int8_t(wepMenu().weaponSlot);
        weaponHave = Pointer<WeaponHave>(w.menuWeapon + (((weaponSlot2 << 5) - weaponSlot2) << 3));
        if (weaponHave)
            weaponMsgNo2 = GetWeaponMsgNo2(int16_t(weaponHave->weaponId));
        n3 = frame + 0xa0;
        screens8To11 = weaponMenuScreenMes().screens8To11;
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x2932c0);
        *Pointer<uint64_t>(n3 + 16) = screens8To11;
        Member(WeaponMenuSelectFrame, screenMes[1], frame + 0xa2) = int16_t(uint16_t(wepMenu().boardCursor)) + 104;
        elemChoice2 = int8_t(wepMenu().elemChoice);
        Member(WeaponMenuSelectFrame, screenMes[2], frame + 0xa4) = elemChoice2 + 130;
        n4 = weaponMsgNo2 + 500;
        Member(WeaponMenuSelectFrame, screenMes[3], frame + 0xa6) = n4;
        Member(WeaponMenuSelectFrame, screenMes[4], frame + 0xa8) = n4;
        Member(WeaponMenuSelectFrame, screenMes[5], frame + 0xaa) = n4;
        Member(WeaponMenuSelectFrame, screenMes[6], frame + 0xac) = n4;
        column = int8_t(wepMenu().column);
        n5 = column + 2;
        row = int8_t(wepMenu().row);
        Member(WeaponMenuSelectFrame, screenMes[11], frame + 0xb6) = row + ((((n5 << 2) + n5) << 1) + 100);
        screen2 = int16_t(wepMenu().screen);
        weaponMenuSelectFrame = Pointer<WeaponMenuSelectFrame>((screen2 << 1) + (frame + 0));
        screenMes = int16_t(weaponMenuSelectFrame->screenMes[0]);
        if (screen2 >= 3 && screen2 < 8)
        {
            n6 = frame + 0xd8;
            half08 = int16_t(weaponMenuSelectTable().half08);
            *Pointer<uint64_t>(n6) = *Pointer<uint64_t>(0x2932d8);
            Member(WeaponMenuSelectFrame, buildMes[4], uint32_t(n6 + 8)) = half08;
            buildMes = int16_t(Element(WeaponMenuSelectFrame, buildMes, uint32_t(weaponMenuSelectFrame.address + 210)));
            if (int16_t(menuWepLevelUp().mode) != -1)
                buildMes = commonMenuMes1().mesId;
        }
        if (uint32_t(screen2) < 12)
        {
            jumpTable();
            switch (screen2)
            {
            case 0:
                weaponId = int16_t(weaponHave->weaponId);
                if (weaponId >= 257)
                {
                    screenMes = GetWeaponMsgNo2(weaponId) + 500;
                    level = int16_t(weaponHave->level);
                }
                break;
            case 1:
                step4 = int16_t(wepMenu().step);
                if (step4 == 14 || step4 == 13 || step4 == 12)
                    screenMes = 164;
                break;
            case 2:
                if (int8_t(weaponHave->element) == int8_t(elemChoice2))
                    screenMes += 21;
                break;
            case 3:
            case 4:
            case 6:
            case 8:
                break;
            case 5:
            case 7:
                EnableBuildUpModel(frame + 0x90, weaponHave);
                i2 = 0;
                do
                {
                    n7 = i2 << 2;
                    n8 = n7 + (frame + 0) + 144;
                    buildUps2 = int16_t(Element(WeaponMenuSelectFrame, buildUps, uint32_t(n8)));
                    if (buildUps2 == -1)
                        break;
                    loopTurned();
                    commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(buildUps2));
                    if (commonItemInfo)
                    {
                        Element(WeaponMenuSelectFrame, buildUps, uint32_t(n8)) = commonItemInfo->message;
                        if (!Pointer<WeaponMenuSelectFrame>(n7 + (frame + 0))->buildUps[1])
                            Element(WeaponMenuSelectFrame, buildUps, uint32_t(n8)) = 2;
                    }
                    i2++;
                } while (i2 < 5);
                if (int16_t(wepMenu().screen) == 5)
                {
                    weaponMenuSelectFrame2 = Pointer<WeaponMenuSelectFrame>((wepMenu().boardCursor << 2) + (frame + 0));
                    buildUps3 = int16_t(weaponMenuSelectFrame2->buildUps[1]);
                    if (buildUps3)
                    {
                        screenMes = 174;
                        buildUps = int16_t(weaponMenuSelectFrame2->buildUps[0]);
                    }
                    if (!int16_t(buildUps3))
                        screenMes = 173;
                }
                break;
            case 9:
                weaponHave2 = Pointer<WeaponHave>((wepMenu().boardCursor << 5) + weaponHave.address);
                itemId = int16_t(weaponHave2->attach[0].itemId);
                if (itemId >= 81)
                {
                    screenMes = itemId + 500;
                    level = GetAttachVolumeForMsg(weaponHave2.address + 40);
                    if (itemId == 90)
                        buildUps = GetWeaponMsgNo2(int16_t(weaponHave->attach[int(wepMenu().boardCursor)].weaponId));
                }
                else
                {
                    weaponData = GetWeaponData(int16_t(weaponHave->weaponId));
                    if (int8_t(*Pointer<uint8_t>(wepMenu().boardCursor + weaponData + 11)) == 2)
                        screenMes = 112;
                    else
                        screenMes = 113;
                }
                break;
            case 10:
                boardPage = wepMenu().boardPage;
                if (boardPage == 2)
                    screenMes = 190;
                else if (boardPage == 1)
                {
                    itemId2 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                    if (itemId2 >= 81)
                    {
                        screenMes = itemId2 + 500;
                        level = GetAttachVolumeForMsg(0x1d9ebc0);
                        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 90)
                            buildUps = GetWeaponMsgNo2(int16_t(wepMenu().attachMsgItem));
                    }
                    else
                    {
                        attachList = Pointer<AttachList>(n2 + (wepMenu().boardCursor << 5));
                        itemId3 = int16_t(attachList->itemId);
                        if (itemId3 >= 81)
                        {
                            screenMes = itemId3 + 500;
                            level = GetAttachVolumeForMsg(attachList);
                            n9 = n2 + (wepMenu().boardCursor << 5);
                            if (int16_t(*Pointer<uint16_t>(n9)) == 90)
                                buildUps = GetWeaponMsgNo2(int16_t(*Pointer<uint16_t>(n9 + 2)));
                        }
                    }
                }
                break;
            default:
                if (int8_t(column) == 1 && int8_t(weaponHave->element) == int8_t(row))
                    screenMes += 21;
                break;
            }
        }
        step5 = int16_t(wepMenu().step);
        if (step5 == 11)
        {
            n10 = frame + 0xc0;
            steps8And9 = asFloat(weaponMenuStepMes().steps8And9);
            *Pointer<Quad>(n10) = *Pointer<Quad>(0x2932f0);
            *Pointer<uint32_t>(n10 + 16) = steps8And9.bits;
            buildMes = int16_t(Pointer<WeaponMenuSelectFrame>(frame + 0)->stepMes[int8_t(wepMenu().stepMessage)]);
        }
        if (step5 == 13)
            buildMes = 165;
        if (step5 == 14)
        {
            buildMes = 166;
            if (int16_t(weaponHave->weaponId) == 268 && !GetMenuHebikiriFlag())
                buildMes = 167;
        }
        mesId = commonMenuMes2().mesId;
        if (mesId == screenMes)
        {
            number = commonMenuMes2().number;
            if (number == level && (mesId != 590 || (commonMenuMes2().textVars[0] == buildUps + 100 && number == level)))
                goto L4;
        }
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().numberZero = 0;
        if (buildUps > 0)
            commonMenuMes2().textVars[0] = buildUps + 100;
        commonMenuMes2().number = level;
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(0x1da2350, screenMes);
    L4:
        n11 = 0;
        screen3 = int16_t(wepMenu().screen);
        if (screen3 != 5 && screen3 != 7)
        {
            if (int16_t(menuWepLevelUp().mode) == -1)
            {
                for (i3 = 0; turn(i3 < 4); i3++)
                {
                    Element(ClsMes, textVars, uint32_t((i3 << 2) + 0x1da2270)) = -1;
                    if (i3 >= 0 && i3 < 10)
                    {
                        n12 = i3 << 3;
                        Pointer<MesLinePos>(n12 + 0x1da22e0)->x = -1;
                        Member(MesLinePos, y, uint32_t(n12 + 0x1da22e4)) = -1;
                    }
                }
            }
        }
        else
        {
            for (i4 = 0; turn(i4 < 3); i4++)
            {
                n13 = i4 << 2;
                n14 = n13 + 0x1da2270;
                n15 = (i4 << 1) + (frame + 0) + 232;
                Element(WeaponMenuSelectFrame, shownWeapons, uint32_t(n15)) = Element(ClsMes, textVars, uint32_t(n14));
                shownWeapons = int16_t(Element(WeaponMenuSelectFrame, shownWeapons, uint32_t(n15)));
                buildUps4 = int16_t(Pointer<WeaponMenuSelectFrame>(n13 + (frame + 0))->buildUps[0]);
                n16 = buildUps4 + 100;
                if (shownWeapons != n16 && shownWeapons >= 101)
                    n11 = 1;
                buildUps5 = int16_t(Pointer<WeaponMenuSelectFrame>(n13 + (frame + 0))->buildUps[1]);
                if (buildUps5 == 1)
                    Element(ClsMes, textVars, uint32_t(n14)) = n16;
                else if (!buildUps5)
                    Element(ClsMes, textVars, uint32_t(n14)) = 2;
                if (buildUps4 <= 0)
                    Element(ClsMes, textVars, uint32_t(n14)) = -1;
            }
        }
        mesId2 = commonMenuMes1().mesId;
        if ((mesId2 == buildMes || int16_t(menuWepLevelUp().mode) != -1) && ((screen3 != 5 && screen3 != 7) || !n11) && (mesId2 == buildMes || int16_t(wepMenu().step) != 11) && (mesId2 == buildMes || int16_t(wepMenu().step) != 13))
        {
            if (mesId2 == buildMes)
                return;
            if (int16_t(wepMenu().step) != 14)
                return;
        }
        step6 = int16_t(wepMenu().step);
        if (step6 == 14 || step6 == 13 || step6 == 11)
            commonMenuMes1().fitToText = 1;
        commonMenuMes1().mesId = -1;
        ClsMes_MakeMesWin(0x1da0b90, buildMes);
    }

    // int NowWeaponStatusValue(WEAPON_HAVE *): a weapon's status value now.
    DC_FUNCTION(0x1fbeb0, "NowWeaponStatusValue__FP11WEAPON_HAVE", int, NowWeaponStatusValue, (Pointer<WeaponHave> a0))
    {
        Frame<0x50> frame;
        if (!a0)
            return 0;
        int n = 0;
        if (int16_t(a0->abs) >= GetWeaponMaxExp(a0) || GetNowItemNum(178, world().menuItems) > 0)
            n = 2;
        if (WeaponStatusBreakEnable(a0))
            n = n | 4;
        int n2 = n | 8;
        Member(NowWeaponStatusValueFrame, buildUpCount, frame + 0x4c) = 0;
        if (WeaponStatusBuildUp(a0, frame + 0x4c) > 0 && !GetNowWeaponAttachNum(a0) && int(Member(NowWeaponStatusValueFrame, buildUpCount, frame + 0x4c)) > 0)
            n2 = n2 | 16;
        if (IsNotBuildUpWeapon(int16_t(a0->weaponId)))
        {
            if (n2 & 8)
                n2 = n2 & -9;
            if (n2 & 16)
                n2 = n2 & -17;
        }
        return n2;
    }

    // void WepAttachHaveCancel(): the attachment held given back.
    DC_FUNCTION(0x1ff6b0, "WepAttachHaveCancel__Fv", void, WepAttachHaveCancel, ())
    {
        World &w = world();
        Pointer<HaveItem> menuHaveData(w.menuHaveData);
        int itemId = int16_t(menuHaveData->itemId);
        if (itemId < 81)
        {
            Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
            if (!menuCursor->reset)
            {
                menuCursor->screen[2] = wepMenu().screen;
                menuCursor->cursor[2] = wepMenu().boardCursor;
            }
            wepMenu().screen = 1;
            wepMenu().boardCursor = 1;
            wepMenu().attachPicked = 0;
            GetNowSelectWeapon();
            if (w.menuMode)
                return;
            if (int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara) != 3)
                return;
            if (int8_t(wepMenu().character) != 3)
                return;
            StartReadBG();
            DngWepEffectReadStart();
            return;
        }
        int kind = menuHaveData->kind;
        int n = 0;
        if (kind != 9)
        {
            if (kind == 10)
                n = w.menuUserStatus + 34044 + (menuHaveData->fromSlot << 5);
        }
        else
        {
            int weaponSlot = int8_t(wepMenu().weaponSlot);
            n = w.menuWeapon + (((weaponSlot << 5) - weaponSlot) << 3) + (menuHaveData->fromSlot << 5) + 40;
        }
        if (n)
        {
            int n2 = int16_t(*Pointer<uint16_t>(n));
            MenuDataSwap5(n, 0x1d9ebc0);
            Pointer<HaveItem>(w.menuHaveData)->itemId = n2;
            *Pointer<uint16_t>(n) = itemId;
        }
        Pointer<HaveItem> menuHaveData2(w.menuHaveData);
        if (int16_t(menuHaveData2->itemId) >= 81)
            return;
        InitHaveData(menuHaveData2);
    }

    // void WeaponNameDraw(int, int, int): the weapon's name drawn.
    DC_ROUTINE(0x1f96d0, "WeaponNameDraw__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f9718: goto L1f9718;
        case 0x1f9730: goto L1f9730;
        case 0x1f97a0: goto L1f97a0;
        case 0x1f98c0: goto L1f98c0;
        case 0x1f98f8: goto L1f98f8;
        case 0x1f991c: goto L1f991c;
        case 0x1f9950: goto L1f9950;
        case 0x1f97bc: goto L1f97bc;
        case 0x1f99dc: goto L1f99dc;
        case 0x1f9a9c: goto L1f9a9c;
        case 0x1f9a34: goto L1f9a34;
        case 0x1f9acc: goto L1f9acc;
        case 0x1f9adc: goto L1f9adc;
        case 0x1f9b18: goto L1f9b18;
        case 0x1f9b2c: goto L1f9b2c;
        case 0x1f9b44: goto L1f9b44;
        case 0x1f9b94: goto L1f9b94;
        case 0x1f9bb8: goto L1f9bb8;
        case 0x1f9be0: goto L1f9be0;
        case 0x1f9bec: goto L1f9bec;
        default: break;
        }
        call.open(0xe0, saves);
        r[21] = r[4];
        r[30] = r[5];
        r[22] = r[6];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(atoraNameMes(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x1f9718)) // MenuTextureReload
            return;
    L1f9718:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[6] = {};
        goto L1f9764;
        for (;;)
        {
        L1f9730:
            r[7].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69b0u + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] + call.sp());
            DC_ELEMENT(WeaponNameDrawFrame, textVars, call.ram, r[3].uw[0] + 0xa0) = DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69d8u + r[7].uw[0]);
            r[2].ud[0] = sx(DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]));
            DC_ELEMENT(WeaponNameDrawFrame, numbers, call.ram, r[3].uw[0] + 0xb0) = r[2].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1f9764:
            r[2].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f9730))
                return;
        }
        f[0] = w.weaponSelectScroll;
        f[1] = bozo::fadd(call.ctx, 0x41b00000u, f[0]);
        r[2].ud[0] = 0xd6;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f97a0)) // fptosi
            return;
    L1f97a0:
        r[17] = r[2];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberSigned = r[2].uw[0];
        r[18] = {};
        goto L1f99c4;
        for (;;)
        {
        L1f97bc:
            r[20] = {};
            r[2].ud[0] = sd(r[17].ud[0]) < -140 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1f9898;
            r[1].ud[0] = sd(r[17].ud[0]) < 631 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L1f9898;
            r[2].ud[0] = 1;
            if (r[30].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                if (r[16].ud[0] != r[2].ud[0])
                    goto L1f9898;
            }
            if (sd(r[16].ud[0]) < 0)
                goto L1f9898;
            r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L1f9898;
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
            r[2].ud[0] = 8;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 9;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1f9838;
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
            if (r[16].ud[0] == r[2].ud[0])
                goto L1f9898;
        L1f9838:
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
            if (sd(r[2].ud[0]) > 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                if (r[16].ud[0] != r[2].ud[0])
                    goto L1f9898;
            }
            r[2].ud[0] = 0xa;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sd(r[3].ud[0]) < 11 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L1f9898;
                }
            }
            r[2].ud[0] = 7;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                if (r[16].ud[0] != r[2].ud[0])
                {
                L1f9898:
                    r[19].ud[0] = 0x3e7;
                    goto L1f9908;
                }
            }
            r[23].ud[0] = sx(((r[16].uw[0] << 5) - r[16].uw[0]) << 3);
            r[2].ud[0] = sx(w.menuWeapon);
            r[4].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
            if (call.callGuest(8, 0x22a7e0, 0x1f98c0)) // GetWeaponMsgNo
                return;
        L1f98c0:
            r[19] = r[2];
            if (sd(r[19].ud[0]) >= 0)
            {
                if (sd(r[16].ud[0]) >= 0)
                    goto L1f98d8;
            }
            r[19].ud[0] = 0x3e7;
        L1f98d8:
            r[1].ud[0] = sd(r[19].ud[0]) < 101 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                r[5] = r[19];
                if (call.callGuest(8, 0x14f320, 0x1f98f8)) // ClsMes::GetMesWidth_system
                    return;
            L1f98f8:
                r[2].ud[0] = sx(r[23].uw[0] + w.menuWeapon);
                r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[2].uw[0])));
            }
        L1f9908:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5] = r[19];
            if (call.callGuest(8, 0x14f320, 0x1f991c)) // ClsMes::GetMesWidth_system
                return;
        L1f991c:
            r[4].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(0x1da69b0u + r[4].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[3].uw[0]) = r[19].uw[0];
            r[3].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(0x1da69d8u + r[4].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[3].uw[0]) = r[20].uw[0];
            r[4].ud[0] = sx(r[17].uw[0] + 0x42);
            r[5] = r[2];
            if (call.callGuest(8, 0x1f96c0, 0x1f9950)) // GetWeaponNamePutX
                return;
        L1f9950:
            if (sd(r[20].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                r[3].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[3].uw[0]);
                if (r[3].ud[0] == 0)
                {
                    call.ctx->pc = 0x1f996c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                if (sd(r[3].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                }
            }
            if (sd(r[18].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[18].uw[0] << 3);
                    r[3].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(0x1da6a20u + r[4].uw[0]);
                    DC_MEMBER(MesLinePos, x, call.ram, r[3].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(0x1da6a24u + r[4].uw[0]);
                    DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[21].uw[0];
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0xd6);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1f99c4:
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f97bc))
                return;
        }
        r[5] = {};
        goto L1f9a1c;
        for (;;)
        {
        L1f99dc:
            r[2].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(0x1da6a24u + (r[5].uw[0] << 3));
            r[2].ud[0] = sx(DC_MEMBER(MesLinePos, y, call.ram, r[3].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 181 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_MEMBER(MesLinePos, y, call.ram, r[3].uw[0]) = r[21].uw[0];
                r[4].ud[0] = 0x3e7;
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(0x1da69b0u + r[3].uw[0]);
                DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1f9a1c:
            r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f99dc))
                return;
        }
        r[5] = {};
        goto L1f9aa8;
        for (;;)
        {
        L1f9a34:
            r[6].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69b0u + r[6].uw[0]);
            r[4].ud[0] = sx(r[6].uw[0] + call.sp());
            r[3].ud[0] = sx(DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0 < (r[3].ud[0] ^ sx(DC_ELEMENT(WeaponNameDrawFrame, textVars, call.ram, r[4].uw[0] + 0xa0))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(0x1da69d8u + r[6].uw[0]);
                r[3].ud[0] = sx(DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]));
                r[2].ud[0] = sx(DC_ELEMENT(WeaponNameDrawFrame, numbers, call.ram, r[4].uw[0] + 0xb0));
                if (r[3].ud[0] == r[2].ud[0])
                    goto L1f9aa4;
            }
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).mesId = 0xffffffff;
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 0x96;
            if (call.callGuest(8, 0x150550, 0x1f9a9c)) // ClsMes::MakeMesWin
                return;
        L1f9a9c:
            goto L1f9ab4;
        L1f9aa4:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1f9aa8:
            r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f9a34))
                return;
        }
    L1f9ab4:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).alpha = r[22].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14dd90, 0x1f9acc)) // ClsMes::Step
            return;
    L1f9acc:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x153310, 0x1f9adc)) // ClsMes::DrawMesWin
            return;
    L1f9adc:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29d4e8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1f9b18)) // CTextureManager::GetTexture
                    return;
            L1f9b18:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x12e280, 0x1f9b2c)) // GetVif1Packet
                        return;
                L1f9b2c:
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[16].uw[0])));
                    r[3].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5] = r[2];
                    if (call.callGuest(8, 0x133070, 0x1f9b44)) // CTextureManager::ReloadTexture
                        return;
                L1f9b44:
                    r[4].ud[0] = byte(call, r[16].uw[0] + 0x2c);
                    r[2].ud[0] = 0 & 0x1;
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffb)) | r[3].ud[0];
                    byte(call, r[16].uw[0] + 0x2c) = static_cast<uint8_t>(r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xd8);
                    DC_FIELD(GsTexaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7400));
                    r[5].ud[0] = byte(call, call.sp() + 0xd9);
                    r[3].ud[0] = 0 + 0x80;
                    r[2].ud[0] = (r[5].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
                    byte(call, call.sp() + 0xd9) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = 0x80;
                    byte(call, call.sp() + 0xd8) = static_cast<uint8_t>(r[2].uw[0]);
                    if (call.callGuest(8, 0x12f060, 0x1f9b94)) // MGSetGsTEXA
                        return;
                L1f9b94:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0x14a;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = 0x104;
                    r[2].ud[0] = 0x76;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                    if (call.callGuest(8, 0x12e280, 0x1f9bb8)) // GetVif1Packet
                        return;
                L1f9bb8:
                    r[11].ud[0] = r[22].ud[0] & 0xff;
                    r[4] = r[2];
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xc0);
                    r[7] = r[6];
                    r[8].ud[0] = 0x40;
                    r[9] = r[8];
                    r[10] = r[8];
                    if (call.callGuest(8, 0x15c630, 0x1f9be0)) // set2DSprite
                        return;
                L1f9be0:
                    r[4] = {};
                    if (call.callGuest(8, 0x12f060, 0x1f9bec)) // MGSetGsTEXA
                        return;
                }
            }
        }
    L1f9bec:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1f96d0, 0x1f9718, 0x1f9730, 0x1f97a0, 0x1f98c0, 0x1f98f8, 0x1f991c, 0x1f9950, 0x1f97bc, 0x1f99dc,
               0x1f9a9c, 0x1f9a34, 0x1f9acc, 0x1f9adc, 0x1f9b18, 0x1f9b2c, 0x1f9b44, 0x1f9b94, 0x1f9bb8, 0x1f9be0,
               0x1f9bec);

    // void DrawAallWeapon(int, int, float, CCharacter *, WEAPON_HAVE *, int, int, int): the character's weapons drawn
    // in a ring (weaponSelectWave).
    DC_FUNCTION(0x1fb200, "DrawAallWeapon__FiifP10CCharacterP11WEAPON_HAVEiii", void, DrawAallWeapon, (int a0, int a1, Float a2, Pointer<CCharacter> a3, Pointer<WeaponHave> a4, int a5, int a6, int a7))
    {
        Frame<0xe0> frame;
        World &w = world();
        if (a4)
        {
            MenuTextureReload(w.menuWeaponModel);
            Float dptofp2 = 0.0f;
            *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2931e0);
            Pointer<FVector>(frame + 0xa0)->x = a2.bits;
            if (a3)
            {
                if (a5)
                {
                    Float sinf2 = sinf(asFloat(w.weaponSelectWave));
                    Member(FVector, y, frame + 0xa4) = (asFloat(*Pointer<uint32_t>(0x2a1ae0)) + sinf2).bits;
                    w.weaponSelectWave = (asFloat(w.weaponSelectWave) + asFloat(*Pointer<uint32_t>(0x2a1ae4))).bits;
                    Float f = asFloat(*Pointer<uint32_t>(0x2a18a0));
                    if (f <= asFloat(w.weaponSelectWave))
                        w.weaponSelectWave = f.bits;
                    if (asFloat(*Pointer<uint32_t>(0x2a18a0)) != asFloat(w.weaponSelectWave))
                        dptofp2 = 0.0f;
                }
                int character = int8_t(wepMenu().character);
                int n = (((character << 2) + character) << 3) + 0x292bc0;
                Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) + asFloat(*Pointer<uint32_t>(n))).bits;
                Member(FVector, y, frame + 0xa4) = (asFloat(Member(FVector, y, frame + 0xa4)) + asFloat(*Pointer<uint32_t>(n + 4))).bits;
                callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->setPositionPtr, int(a3.address), int(frame + 0xa0));
                Float f2 = asFloat(*Pointer<uint32_t>(n + 12));
                callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->setScaleXyz, int(a3.address), Float(f2), Float(f2), Float(f2));
                if (a6)
                {
                    uint64_t litodp2 = litodp(int(w.cursorVibeCnt) % 219 - 110);
                    uint64_t dpmul2 = dpmul(*Pointer<uint64_t>(0x2a1808), litodp2);
                    dptofp2 = dptofp(dpdiv(dpmul2, litodp(110)));
                }
                int mode = int16_t(menuWepLevelUp().mode);
                if (mode == -1 || mode == 3 || mode == 2)
                {
                    Float f3 = asFloat(*Pointer<uint32_t>(0x2a1ae8));
                    uint64_t fptodp2 = fptodp(f3);
                    if (game_dpfgt(fptodp2, *Pointer<uint64_t>(0x2a1808)))
                        f3 -= asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f4 = 0.0f + dptofp2;
                    uint64_t fptodp3 = fptodp(f4);
                    if (game_dpfgt(fptodp3, *Pointer<uint64_t>(0x2a1808)))
                        f4 -= asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f5 = asFloat(*Pointer<uint32_t>(0x2a1aec));
                    uint64_t fptodp4 = fptodp(f5);
                    if (game_dpfgt(fptodp4, *Pointer<uint64_t>(0x2a1808)))
                        f5 -= asFloat(*Pointer<uint32_t>(0x2a18a0));
                    callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->setRotationXyz, int(a3.address), Float(f3), Float(f4), Float(f5));
                }
                callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->draw, int(a3.address));
            }
            MenuTextureReload(w.battleMenuReadBlock);
            int screen = int16_t(wepMenu().screen);
            if (uint32_t(screen) < 12)
            {
                jumpTable();
                switch (screen)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    DrawWepStatus(a0 + 2, a1 + 102, a4, a5, a7);
                    DrawWepVolumeDisplay(a0, a1 + 20, a4, a7);
                    break;
                }
            }
            DrawWeaponNameBoard(a0 - 17, a1 - 50, a5, a7, 128);
            if (a5)
            {
                Pointer<IntRect>(frame + 0xc0)->x = 212;
                Member(IntRect, y, frame + 0xc4) = 321;
                Member(IntRect, w, frame + 0xc8) = 64;
                Member(IntRect, h, frame + 0xcc) = 23;
                Pointer<IntRect>(frame + 0xb0)->x = a0 + 10;
                Member(IntRect, y, frame + 0xb4) = a1 - 21;
                Member(IntRect, w, frame + 0xb8) = 64;
                Member(IntRect, h, frame + 0xbc) = 23;
                DrawMenu2DSprite(w.wepStatusTexture, frame + 0xb0, frame + 0xc0, a7);
            }
            WeaponStarDraw(a0 + 4, a1 + 60, a4, a7);
            if (a6)
            {
                menuMes().x = a0 + 190;
                menuMes().y = a1 + 14;
            }
            else
            {
                menuMes().x = 640;
                menuMes().y = 0;
                WeaponOptionStatusDraw(a4, a0 + 80, a1 - 18, a7);
            }
            if (a6)
            {
                menuMes().x = a0 + 160;
                menuMes().y = a1 + 14;
            }
            else
                WeaponOptionStatusDraw(a4, a0 + 80, a1 - 18, a7);
            *Pointer<uint64_t>(frame + 0xd8) = *Pointer<uint64_t>(0x2a2070);
            int weaponHoleNum = GetWeaponHoleNum(int16_t(a4->weaponId));
            int fptosi2 = fptosi(Float(a0 + 82) - Float((((weaponHoleNum << 3) + weaponHoleNum) << 1) + 10) * asFloat(Pointer<DrawAallWeaponFrame>(frame + 0)->holeScales[a6]));
            if (int16_t(wepMenu().screen) >= 8)
            {
                DrawWepHole(fptosi2, 184, a4, a6, a7);
                MenuTextureReload(w.menuTexBlock);
                DrawWepAttach(fptosi2 + 14, 190, a4, a6, a7);
            }
        }
    }

    // void BtlWeaponDraw(int, float, int, int): the weapon select drawn.
    DC_ROUTINE(0x1fb760, "BtlWeaponDraw__Fifii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1fb7ec: goto L1fb7ec;
        case 0x1fb800: goto L1fb800;
        case 0x1fb810: goto L1fb810;
        case 0x1fb81c: goto L1fb81c;
        case 0x1fb84c: goto L1fb84c;
        case 0x1fb85c: goto L1fb85c;
        case 0x1fb888: goto L1fb888;
        case 0x1fb8cc: goto L1fb8cc;
        case 0x1fb9bc: goto L1fb9bc;
        case 0x1fba00: goto L1fba00;
        case 0x1fba84: goto L1fba84;
        case 0x1fbab0: goto L1fbab0;
        case 0x1fbad8: goto L1fbad8;
        case 0x1fbb4c: goto L1fbb4c;
        case 0x1fbb80: goto L1fbb80;
        case 0x1fbb8c: goto L1fbb8c;
        case 0x1fbb98: goto L1fbb98;
        case 0x1fbbc4: goto L1fbbc4;
        case 0x1fbbf4: goto L1fbbf4;
        case 0x1fbc08: goto L1fbc08;
        case 0x1fbc4c: goto L1fbc4c;
        case 0x1fbca8: goto L1fbca8;
        case 0x1fbcc0: goto L1fbcc0;
        case 0x1fbce0: goto L1fbce0;
        case 0x1fbcf8: goto L1fbcf8;
        case 0x1fb8d8: goto L1fb8d8;
        case 0x1fbd40: goto L1fbd40;
        case 0x1fbd4c: goto L1fbd4c;
        case 0x1fbdb4: goto L1fbdb4;
        case 0x1fbe24: goto L1fbe24;
        case 0x1fbe48: goto L1fbe48;
        case 0x1fbe70: goto L1fbe70;
        default: break;
        }
        call.open(0x260, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        f[20] = f[12];
        r[23] = r[6];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[5].uw[0] + world().menuUserStatus) + 0x4340)));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[30].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2931f0;
        r[5].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293200;
        r[3].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x124310, 0x1fb7ec)) // CCamera::SetRef
            return;
    L1fb7ec:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        r[5].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x124290, 0x1fb800)) // CCamera::SetPos
            return;
    L1fb800:
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x12dcb0, 0x1fb810)) // MGGetPLight
            return;
    L1fb810:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x12dd30, 0x1fb81c)) // MGGetAmbient
            return;
    L1fb81c:
        r[2].ud[0] = 0x42a00000;
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = r[2].uw[0];
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = r[2].uw[0];
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = r[2].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293210;
        r[5].ud[0] = sx(call.sp() + 0x180);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x190);
        if (call.callGuest(8, 0x121648, 0x1fb84c)) // sceVu0Normalize
            return;
    L1fb84c:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293220;
        r[4].ud[0] = sx(call.sp() + 0x1a0);
        r[3].ud[0] = 4;
        for (;;)
        {
        L1fb85c:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1fb85c))
                return;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293260;
        r[4].ud[0] = sx(call.sp() + 0x1e0);
        r[3].ud[0] = 4;
        for (;;)
        {
        L1fb888:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1fb888))
                return;
        }
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x1a0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x190);
        DC_MEMBER(FMatrix, m10, call.ram, call.sp() + 0x1b0) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x194);
        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x198);
        DC_MEMBER(FMatrix, m20, call.ram, call.sp() + 0x1c0) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x1a0);
        r[5].ud[0] = sx(call.sp() + 0x1e0);
        if (call.callGuest(8, 0x12dc20, 0x1fb8cc)) // MGSetPLight
            return;
    L1fb8cc:
        r[16] = {};
        goto L1fbd24;
        for (;;)
        {
        L1fb8d8:
            r[17] = r[23];
            r[2].ud[0] = sd(r[21].ud[0]) < -96 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                r[2].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    if (r[16].ud[0] != r[30].ud[0])
                        goto L1fbd0c;
                }
                r[1].ud[0] = sd(r[21].ud[0]) < 631 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L1fbd30;
                r[3].ud[0] = sx(((r[16].uw[0] << 5) - r[16].uw[0]) << 3);
                r[2].ud[0] = sx(w.menuWeapon);
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[22] = {};
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[22].ud[0] = 1;
                }
                r[19] = {};
                if (r[16].ud[0] == r[30].ud[0])
                {
                    r[19].ud[0] = 1;
                }
                if (r[19].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                    r[2].ud[0] = 8;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                    }
                    else
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).menuKind));
                        r[2].ud[0] = 6;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1fba14;
                            }
                            f[2] = 0x43000000;
                            r[2].ud[0] = 0x40800000;
                            f[1] = r[2].uw[0];
                            r[1].ud[0] = 0x1db0000;
                            f[0] = menuWepLevelUp(call.ram).fade;
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[12] = bozo::fsub(call.ctx, f[2], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1fb9bc)) // fptosi
                                return;
                        L1fb9bc:
                            r[17] = r[2];
                            if (sd(r[17].ud[0]) >= 0)
                                goto L1fba14;
                            r[17] = {};
                            goto L1fba14;
                        }
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(menuWepLevelUp(call.ram).hideMessage));
                        if (r[2].ud[0] != 0)
                        {
                            r[17] = {};
                        }
                        else
                        {
                            r[1].ud[0] = 0x1db0000;
                            f[12] = menuWepLevelUp(call.ram).fade;
                            if (call.callGuest(8, 0x1110b0, 0x1fba00)) // fptosi
                                return;
                        L1fba00:
                            r[17] = r[2];
                        }
                        r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[17].ud[0] = 0x80;
                        }
                    }
                L1fba14:
                    r[1].ud[0] = 0x1d90000;
                    menuMes(call.ram).alpha = static_cast<uint16_t>(r[17].uw[0]);
                }
                else
                {
                    if (sd(r[6].ud[0]) > 0)
                    {
                        goto L1fbd0c;
                    }
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                    r[2].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        goto L1fbd0c;
                    }
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < 15 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[17] = {};
                        }
                    }
                }
                f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0xfc) = f[0];
                r[4].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x12dd00, 0x1fba84)) // MGSetAmbient
                    return;
            L1fba84:
                r[3].ud[0] = sx(w.menuWeaponModelRead);
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[18].uw[0])))) < 257 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L1fbbfc;
                    r[20] = {};
                    if (call.callGuest(8, 0x20d1c0, 0x1fbab0)) // GetNowTestNo
                        return;
                L1fbab0:
                    r[3].ud[0] = 1;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                    }
                    else
                    {
                        if (r[22].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(w.menuTexBlock);
                            if (call.callGuest(8, 0x22d0e0, 0x1fbad8)) // MenuTextureReload
                                return;
                        L1fbad8:
                            r[2].ud[0] = 0x290000;
                            r[2].ud[0] = 0x2932a0;
                            r[4].ud[0] = sx(call.sp() + 0x220);
                            lq(call.ram, r[2].uw[0], &r[3]);
                            r[2].ud[0] = btlWeaponCharaTex(call.ram).chara4And5;
                            sq(call.ram, r[4].uw[0], &r[3]);
                            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x250) = 0;
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x254) = 0;
                            r[3].ud[0] = 0x64;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x258) = r[3].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x25c) = r[3].uw[0];
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x240) = r[21].uw[0] + 0x24;
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x244) = 0x96;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x248) = r[3].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x24c) = 0x63;
                            r[1].ud[0] = 0x1da0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                            r[3].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x220));
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x1fbb4c)) // CTextureManager::GetTexture
                                return;
                        L1fbb4c:
                            r[4].ud[0] = sx((r[17].uw[0] << 3) + r[17].uw[0]);
                            r[3].ud[0] = 0x28;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                            if (r[3].ud[0] == 0)
                            {
                                call.ctx->pc = 0x1fbb64; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                            }
                            r[7].ud[0] = call.ctx->lo;
                            r[4] = r[2];
                            r[5].ud[0] = sx(call.sp() + 0x240);
                            r[6].ud[0] = sx(call.sp() + 0x250);
                            if (call.callGuest(8, 0x22cf20, 0x1fbb80)) // DrawMenu2DSprite
                                return;
                        L1fbb80:
                            r[4].ud[0] = sx(w.menuWeaponModel);
                            if (call.callGuest(8, 0x22d0e0, 0x1fbb8c)) // MenuTextureReload
                                return;
                        }
                    L1fbb8c:
                        r[4] = r[16];
                        if (call.callGuest(8, 0x20d4a0, 0x1fbb98)) // GetMenuWeaponModelFrameNo
                            return;
                    L1fbb98:
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[3].ud[0] = 0x11b0;
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                            r[2].ud[0] = 0x1d90000;
                            r[2].ud[0] = 0x1d91630;
                            r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4] = r[20];
                            r[5] = r[18];
                            if (call.callGuest(8, 0x20cf30, 0x1fbbc4)) // MenuWeaponSpSet
                                return;
                        }
                    }
                L1fbbc4:
                    if (r[20].ud[0] != 0)
                    {
                        r[4] = r[21];
                        r[5].ud[0] = 0xa0;
                        f[12] = f[20];
                        r[6] = r[20];
                        r[7] = r[18];
                        r[8] = r[22];
                        r[9] = r[19];
                        r[10] = r[17];
                        if (call.callGuest(8, 0x1fb200, 0x1fbbf4)) // DrawAallWeapon
                            return;
                    L1fbbf4:
                        goto L1fbc4c;
                    L1fbbfc:
                        r[4].ud[0] = sx(world().battleMenuReadBlock);
                        if (call.callGuest(8, 0x22d0e0, 0x1fbc08)) // MenuTextureReload
                            return;
                    L1fbc08:
                        if (r[19].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                            r[2].ud[0] = 8;
                            if (r[3].ud[0] == r[2].ud[0])
                                goto L1fbc4c;
                        }
                        r[4].ud[0] = sx(r[21].uw[0] - 0x4);
                        r[5].ud[0] = 0x82;
                        r[6].ud[0] = 0xb4;
                        r[7].ud[0] = 0x96;
                        r[2].ud[0] = 0x2a0000;
                        r[8].ud[0] = 0x29d538;
                        r[9] = {};
                        r[10] = r[17];
                        if (call.callGuest(8, 0x20c070, 0x1fbc4c)) // DrawMenuNothing
                            return;
                    }
                L1fbc4c:
                    r[1].ud[0] = 0x1d90000;
                    menuMes(call.ram).drawFlag = static_cast<uint8_t>(0);
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = 8;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0xa;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 9;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0xb;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        goto L1fbd00;
                                    }
                                }
                            }
                        }
                        r[4].ud[0] = sx(world().battleMenuReadBlock);
                        if (call.callGuest(8, 0x22d0e0, 0x1fbca8)) // MenuTextureReload
                            return;
                    L1fbca8:
                        r[4].ud[0] = sx(r[21].uw[0] - 0x1c);
                        r[5].ud[0] = 0xe6;
                        r[6].ud[0] = 0xd4;
                        r[7] = r[17];
                        if (call.callGuest(8, 0x1f9f10, 0x1fbcc0)) // DrawBtlMenuLRCursor
                            return;
                    L1fbcc0:
                        r[4].ud[0] = sx(r[21].uw[0] - 0xc);
                        r[5].ud[0] = 0xf0;
                        r[6] = r[18];
                        r[7] = {};
                        r[8] = {};
                        r[9] = r[17];
                        if (call.callGuest(8, 0x1faff0, 0x1fbce0)) // DrawWeaponTagBoard
                            return;
                    }
                L1fbce0:
                    r[5].ud[0] = sx(r[21].uw[0] + 0x50);
                    r[4] = r[18];
                    r[6].ud[0] = 0x8e;
                    r[7] = r[17];
                    if (call.callGuest(8, 0x20f7f0, 0x1fbcf8)) // WeaponOptionStatusDraw
                        return;
                L1fbcf8:
                    goto L1fbd0c;
                L1fbd00:
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1d90000;
                    menuMes(call.ram).drawFlag = static_cast<uint8_t>(r[2].uw[0]);
                }
            }
        L1fbd0c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[21].ud[0] = sx(r[21].uw[0] + 0xd6);
            r[2].ud[0] = 0x41800000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        L1fbd24:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fb8d8))
                return;
        }
    L1fbd30:
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x12dc20, 0x1fbd40)) // MGSetPLight
            return;
    L1fbd40:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x12dd00, 0x1fbd4c)) // MGSetAmbient
            return;
    L1fbd4c:
        r[4].ud[0] = sx(w.menuWeaponModelRead);
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5] = {};
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
            r[2].ud[0] = 0xa;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 9;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 8;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0xb;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            goto L1fbda4;
                        }
                    }
                }
            }
            r[5].ud[0] = 1;
        L1fbda4:
            r[4].ud[0] = 0x72;
            r[6] = r[23];
            if (call.callGuest(8, 0x1f96d0, 0x1fbdb4)) // WeaponNameDraw
                return;
        }
    L1fbdb4:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[3].ud[0] = 8;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0xa;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 9;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0xb;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[9] = {};
                        if (r[4].ud[0] != 0)
                        {
                            r[9].ud[0] = 1;
                        }
                        r[4] = {};
                        r[5].ud[0] = 0xcc;
                        r[6].ud[0] = 0x1ae;
                        r[7].ud[0] = 0xd2;
                        r[2].ud[0] = 0x2a0000;
                        r[8].ud[0] = 0x29d4e8;
                        if (call.callGuest(8, 0x22d9f0, 0x1fbe24)) // FadeTexX
                            return;
                    }
                }
            }
        }
    L1fbe24:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[3].ud[0] = 8;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d903f0;
            if (call.callGuest(8, 0x20b960, 0x1fbe48)) // MenuClsMes::Step
                return;
        L1fbe48:
            r[1].ud[0] = 0x1d90000;
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuMes(call.ram).alpha));
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d903f0;
            r[1].ud[0] = 0x1d90000;
            r[5].ud[0] = sx(menuMes(call.ram).x);
            r[1].ud[0] = 0x1d90000;
            r[6].ud[0] = sx(menuMes(call.ram).y);
            if (call.callGuest(8, 0x20b9e0, 0x1fbe70)) // MenuClsMes::Draw1
                return;
        }
    L1fbe70:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x260, saves);
    }
    DC_RESUMES(0x1fb760, 0x1fb7ec, 0x1fb800, 0x1fb810, 0x1fb81c, 0x1fb84c, 0x1fb85c, 0x1fb888, 0x1fb8cc, 0x1fb9bc,
               0x1fba00, 0x1fba84, 0x1fbab0, 0x1fbad8, 0x1fbb4c, 0x1fbb80, 0x1fbb8c, 0x1fbb98, 0x1fbbc4, 0x1fbbf4,
               0x1fbc08, 0x1fbc4c, 0x1fbca8, 0x1fbcc0, 0x1fbce0, 0x1fbcf8, 0x1fb8d8, 0x1fbd40, 0x1fbd4c, 0x1fbdb4,
               0x1fbe24, 0x1fbe48, 0x1fbe70);

    // void DrawBuildUpWeaponSelect(int, int, int): the build-up's weapon select drawn.
    DC_FUNCTION(0x200a40, "DrawBuildUpWeaponSelect__Fiii", void, DrawBuildUpWeaponSelect, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        World &w = world();
        MenuTextureReload(w.battleMenuReadBlock);
        int i = 0x293320;
        int i2 = frame + 0x60;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int n = frame + 0x98;
        Float lang4And5 = asFloat(buildUpSelectMesOffsets().lang4And5);
        int lang6 = int16_t(buildUpSelectMesOffsets().lang6);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293358);
        *Pointer<uint32_t>(n + 8) = lang4And5.bits;
        *Pointer<uint16_t>(n + 12) = lang6;
        int menuLanguage = w.menuLanguage;
        Pointer<DrawBuildUpWeaponSelectFrame> drawBuildUpWeaponSelectFrame((menuLanguage << 1) + (frame + 0));
        Pointer<DrawBuildUpWeaponSelectFrame> drawBuildUpWeaponSelectFrame2((menuLanguage << 3) + (frame + 0));
        MenuHelpWinDraw(a0 - 14 + int8_t(drawBuildUpWeaponSelectFrame->offsets[0]), a1 - 12 + int8_t(drawBuildUpWeaponSelectFrame->offsets[1]), asFloat(drawBuildUpWeaponSelectFrame2->scales[0].x), asFloat(drawBuildUpWeaponSelectFrame2->scales[0].y), 128);
        commonMenuMes1().fitToText = 0;
        commonMenuMes1().lines[0].x = a0;
        commonMenuMes1().lines[0].y = a1 - 6;
        int n2 = a1 + commonMenuMes1().cellH;
        commonMenuMes1().lines[1].x = a0;
        commonMenuMes1().lines[1].y = n2 - 6;
        int i4 = n2 + 30;
        int weaponStatusBuildUp = WeaponStatusBuildUp(GetNowSelectWeapon(), frame + 0xac);
        int i5 = 0;
        for (;;)
        {
            if (i5 >= weaponStatusBuildUp)
            {
                MenuTextureReload(commonMenuMes1().fontTexture);
                ClsMes_Step(0x1da0b90);
                ClsMes_DrawMesWin(0x1da0b90);
                return;
            }
            loopTurned();
            int n3 = 0;
            if (i5 == a2)
                n3 = 1;
            DrawWeaponNameBoard(a0 + 16, i4, n3, 128, 110);
            int weaponNamePutX = GetWeaponNamePutX(a0 + 118, ClsMes_GetMesWidth_system(0x1da0b90, Element(ClsMes, textVars, uint32_t((i5 << 2) + 0x1da2270))));
            int n4 = i5 + 2;
            if (n4 >= 0 && n4 < 10)
            {
                int n5 = i5 << 3;
                Pointer<MesLinePos>(n5 + 0x1da22f0)->x = weaponNamePutX;
                Member(MesLinePos, y, uint32_t(n5 + 0x1da22f4)) = i4 + 5;
            }
            i4 += 38;
            i5++;
        }
    }

    // void WeaponMenuAttachWepKey(): the attach mode's weapon keys.
    DC_FUNCTION(0x200120, "WeaponMenuAttachWepKey__Fv", void, WeaponMenuAttachWepKey, ())
    {
        Frame<0x260> frame;
        World &w = world();
        int n = 0;
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        if (CGamePad_Down(0x1cbc540, 32768))
        {
            n = 1;
            int boardCursor = wepMenu().boardCursor;
            if (boardCursor > 0)
                wepMenu().boardCursor = boardCursor - 1;
        }
        int weaponHoleNum = GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId));
        int n2 = weaponHoleNum - 1;
        if (n2 < int(wepMenu().boardCursor))
        {
            wepMenu().boardCursor = n2;
            if (int(wepMenu().boardCursor) < 0)
            {
                wepMenu().boardCursor = 0;
                wepMenu().screen = 8;
                return;
            }
        }
        if (weaponHoleNum <= 0)
        {
            wepMenu().boardCursor = 0;
            wepMenu().screen = 8;
            return;
        }
        if (n)
            return;
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                WepAttachHaveCancel();
                return;
            }
            if (!CGamePad_Down(0x1cbc540, 8192))
            {
                if (CGamePad_Down(0x1cbc540, 128))
                {
                    ComMenuSePlay(2);
                    return;
                }
                if (!CGamePad_Down(0x1cbc540, 16384))
                    return;
                wepMenu().screen = 11;
                wepMenu().row = 0;
                return;
            }
            int boardCursor2 = wepMenu().boardCursor;
            if (boardCursor2 >= weaponHoleNum - 1)
            {
                wepMenu().screen = 10;
                int boardScroll = wepMenu().boardScroll;
                wepMenu().boardCursor = (boardScroll << 2) + boardScroll;
                return;
            }
            wepMenu().boardCursor = boardCursor2 + 1;
            if (int(wepMenu().boardCursor) > 0)
                return;
            wepMenu().boardCursor = 0;
            return;
        }
        if (weaponHoleNum <= 0)
        {
            ComMenuSePlay(2);
            return;
        }
        int boardCursor3 = wepMenu().boardCursor;
        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81)
        {
            int n3 = boardCursor3 << 5;
            int n4 = n3 + nowSelectWeapon.address;
            Pointer<AttachList> attachList(n4 + 40);
            if (int16_t(Pointer<AttachList>(n4 + 40)->itemId) <= 0)
            {
                ComMenuSePlay(2);
                return;
            }
            ComMenuSePlay(6);
            int itemId = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
            int itemId2 = int16_t(attachList->itemId);
            MenuDataSwap5(0x1d9ebc0, nowSelectWeapon.address + n3 + 40);
            Pointer<HaveItem>(w.menuHaveData)->itemId = itemId2;
            attachList->itemId = itemId;
            Pointer<HaveItem>(w.menuHaveData)->fromSlot = wepMenu().boardCursor;
            Pointer<HaveItem>(w.menuHaveData)->kind = 9;
            WeaponAllValueSet(nowSelectWeapon, frame + 0x60, 0);
            WeaponMenuCheckElemValue(nowSelectWeapon, frame + 0x60);
            return;
        }
        int weaponData = GetWeaponData(int16_t(nowSelectWeapon->weaponId));
        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 90 && int8_t(*Pointer<uint8_t>(boardCursor3 + weaponData + 11)) != 2)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(5);
        int n5 = (boardCursor3 << 5) + nowSelectWeapon.address;
        Pointer<AttachList> attachList2(n5 + 40);
        int itemId3 = int16_t(Pointer<AttachList>(n5 + 40)->itemId);
        int itemId4 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
        MenuDataSwap5(attachList2, 0x1d9ebc0);
        attachList2->itemId = itemId4;
        Pointer<HaveItem>(w.menuHaveData)->itemId = itemId3;
        Pointer<HaveItem>(w.menuHaveData)->fromSlot = wepMenu().boardCursor;
        Pointer<HaveItem>(w.menuHaveData)->kind = int16_t(wepMenu().screen);
        WeaponAllValueSet(nowSelectWeapon, frame + 0x160, 0);
        WeaponMenuCheckElemValue(nowSelectWeapon, frame + 0x160);
    }

    // void WeaponMenuAttachKey(): the attach mode's keys.
    DC_FUNCTION(0x200540, "WeaponMenuAttachKey__Fv", void, WeaponMenuAttachKey, ())
    {
        World &w = world();
        if (PersonalBoardKey())
        {
            if (!wepMenu().attachPicked)
            {
                wepMenu().screen = 8;
                return;
            }
            wepMenu().screen = 9;
            Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
            wepMenu().boardCursor = GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId)) - 1;
            return;
        }
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                WepAttachHaveCancel();
                return;
            }
            if (!CGamePad_Down(0x1cbc540, 128))
                return;
            SeitonAttachBoard(w.menuUserStatus + 34044);
            ComMenuSePlay(1);
            return;
        }
        int boardPage = wepMenu().boardPage;
        if (boardPage != 1)
        {
            if (boardPage != 2)
                return;
            InitHaveData(w.menuHaveData);
            InitHaveAttach(0x1d9ebc0);
            ComMenuSePlay(2);
            return;
        }
        int n = w.menuUserStatus + 34044 + (wepMenu().boardCursor << 5);
        if (int16_t(*Pointer<uint16_t>(n)) < 81 && int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(1);
        int itemId = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
        int n2 = int16_t(*Pointer<uint16_t>(n));
        MenuDataSwap5(n, 0x1d9ebc0);
        Pointer<HaveItem>(w.menuHaveData)->itemId = n2;
        *Pointer<uint16_t>(n) = itemId;
        Pointer<HaveItem>(w.menuHaveData)->fromSlot = wepMenu().boardCursor;
        Pointer<HaveItem>(w.menuHaveData)->kind = 10;
        Pointer<HaveItem> menuHaveData(w.menuHaveData);
        if (int16_t(menuHaveData->itemId) >= 81)
        {
            wepMenu().attachPicked = 1;
            return;
        }
        InitHaveData(menuHaveData);
        InitHaveAttach(0x1d9ebc0);
    }

    // void DrawWepStatus(int, int, WEAPON_HAVE *, int, int): a weapon's status drawn.
    DC_FUNCTION(0x1f91f0, "DrawWepStatus__FiiP11WEAPON_HAVEii", void, DrawWepStatus, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        int n = 0;
        if (a3)
            n = 52;
        Pointer<IntRect>(frame + 0x70)->x = 212;
        Member(IntRect, y, frame + 0x74) = n;
        Member(IntRect, w, frame + 0x78) = 172;
        Member(IntRect, h, frame + 0x7c) = 52;
        Pointer<IntRect>(frame + 0x60)->x = a0;
        Member(IntRect, y, frame + 0x64) = a1 + 1;
        Member(IntRect, w, frame + 0x68) = 172;
        Member(IntRect, h, frame + 0x6c) = 51;
        DrawMenu2DSprite(world().wepStatusTexture, frame + 0x60, frame + 0x70, a4);
        int n2 = frame + 0x50;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293030);
        Pointer<ScreenRect>(frame + 0x50)->x = a0 + 62;
        Member(ScreenRect, y, frame + 0x54) = a1 + 15;
        DrawWepDamageDraw(n2, a2, a4);
    }

    // void DrawWeaponNameBoard(int, int, int, int, int): the weapon's name board drawn.
    DC_FUNCTION(0x1f9580, "DrawWeaponNameBoard__Fiiiii", void, DrawWeaponNameBoard, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        World &w = world();
        Pointer<IntRect>(frame + 0x30)->x = a0;
        int n = a1 + 1;
        Member(IntRect, y, frame + 0x34) = n;
        Member(IntRect, w, frame + 0x38) = 40;
        Member(IntRect, h, frame + 0x3c) = 31;
        Pointer<IntRect>(frame + 0x40)->x = a0 + 40;
        Member(IntRect, y, frame + 0x44) = n;
        Member(IntRect, w, frame + 0x48) = 153;
        Member(IntRect, h, frame + 0x4c) = 31;
        Pointer<IntRect>(frame + 0x50)->x = a0 + 172;
        Member(IntRect, y, frame + 0x54) = n;
        Member(IntRect, w, frame + 0x58) = 32;
        Member(IntRect, h, frame + 0x5c) = 31;
        Pointer<IntRect>(frame + 0x60)->x = 224;
        Member(IntRect, y, frame + 0x64) = 424;
        Member(IntRect, w, frame + 0x68) = 40;
        Member(IntRect, h, frame + 0x6c) = 32;
        int n2 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x30, frame + 0x60, n2, a4 & 255, n2, a3);
        Pointer<IntRect>(frame + 0x70)->x = 264;
        Member(IntRect, y, frame + 0x74) = 424;
        Member(IntRect, w, frame + 0x78) = 120;
        Member(IntRect, h, frame + 0x7c) = 32;
        int n3 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x40, frame + 0x70, n3, n3, n3, a3);
        Pointer<IntRect>(frame + 0x80)->x = 212;
        Member(IntRect, y, frame + 0x84) = 468;
        Member(IntRect, w, frame + 0x88) = 32;
        Member(IntRect, h, frame + 0x8c) = 32;
        int n4 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x50, frame + 0x80, n4, n4, n4, a3);
    }

    // void WepStatusVolumeDraw(RECT, int, int *, int, int, int, int): a status value's bar drawn.
    DC_ROUTINE(0x1f9c20, "WepStatusVolumeDraw__F4RECTiPiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1f9cb0: goto L1f9cb0;
        case 0x1f9cd0: goto L1f9cd0;
        case 0x1f9ce4: goto L1f9ce4;
        case 0x1f9d28: goto L1f9d28;
        case 0x1f9d50: goto L1f9d50;
        case 0x1f9d80: goto L1f9d80;
        case 0x1f9dd4: goto L1f9dd4;
        case 0x1f9e10: goto L1f9e10;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[22] = r[9];
        r[23] = r[10];
        r[2].ud[0] = sx(call.sp() + 0xa0);
        f[3] = DC_FIELD(ScreenRect, x, call.ram, r[4].uw[0]);
        f[2] = DC_FIELD(ScreenRect, y, call.ram, r[4].uw[0]);
        f[1] = DC_FIELD(ScreenRect, width, call.ram, r[4].uw[0]);
        f[0] = DC_FIELD(ScreenRect, height, call.ram, r[4].uw[0]);
        DC_MEMBER(WepStatusVolumeDrawFrame, rect.x, call.ram, r[2].uw[0]) = f[3];
        DC_MEMBER(WepStatusVolumeDrawFrame, rect.y, call.ram, r[2].uw[0] + 0x4) = f[2];
        DC_MEMBER(WepStatusVolumeDrawFrame, rect.width, call.ram, r[2].uw[0] + 0x8) = f[1];
        DC_MEMBER(WepStatusVolumeDrawFrame, rect.height, call.ram, r[2].uw[0] + 0xc) = f[0];
        r[16].ud[0] = sx(DC_MEMBER(WepStatusVolumeDrawFrame, rect.y, call.ram, call.sp() + 0xa4));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[21].uw[0]);
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(word(call, r[6].uw[0]));
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f9cb0)) // fptosi
            return;
    L1f9cb0:
        r[17] = r[2];
        r[1].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[17] = r[21];
        }
        r[4] = r[19];
        if (call.callGuest(8, 0x1f3ee0, 0x1f9cd0)) // GetGradationColorInfo2
            return;
    L1f9cd0:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5] = r[2];
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x1f9ce4)) // memcpy
            return;
    L1f9ce4:
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xbf) = static_cast<uint8_t>(r[18].uw[0]);
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xbb) = static_cast<uint8_t>(r[18].uw[0]);
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xb7) = static_cast<uint8_t>(r[18].uw[0]);
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xb3) = static_cast<uint8_t>(r[18].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = DC_MEMBER(WepStatusVolumeDrawFrame, rect.x, call.ram, call.sp() + 0xa0);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[16].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[17].uw[0];
        r[2].ud[0] = 8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xb4);
        r[7].ud[0] = sx(call.sp() + 0xb8);
        r[8].ud[0] = sx(call.sp() + 0xbc);
        if (call.callGuest(8, 0x22d3d0, 0x1f9d28)) // DrawMenuColorGradation
            return;
    L1f9d28:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[21].uw[0]);
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(word(call, r[20].uw[0]));
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f9d50)) // fptosi
            return;
    L1f9d50:
        r[17] = r[2];
        r[1].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f9d60;
    L1f9d60:
        r[2].ud[0] = 0x3fc00000;
        f[1] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(r[18].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f9d80)) // fptosi
            return;
    L1f9d80:
        r[2].ud[0] = 1;
        if (r[22].ud[0] == r[2].ud[0])
        {
            if (sd(r[23].ud[0]) > 0)
            {
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[18].ud[0];
                r[3].ud[0] = sx(DC_MEMBER(WepStatusVolumeDrawFrame, rect.x, call.ram, call.sp() + 0xa0));
                r[5].ud[0] = sx(r[3].uw[0] + DC_MEMBER(WepStatusVolumeDrawFrame, rect.width, call.ram, call.sp() + 0xa8));
                r[6].ud[0] = sx(r[16].uw[0] + DC_MEMBER(WepStatusVolumeDrawFrame, rect.height, call.ram, call.sp() + 0xac));
                r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = 0x290000;
                r[7].ud[0] = 0x293070;
                r[8].ud[0] = sx(w.wepStatusTexture);
                r[9].ud[0] = 2;
                r[10].ud[0] = 0xdc;
                r[11] = {};
                if (call.callGuest(8, 0x217e20, 0x1f9dd4)) // DrawMenuNumber
                    return;
            L1f9dd4:
                goto L1f9e10;
            }
        }
        r[3].ud[0] = sx(DC_MEMBER(WepStatusVolumeDrawFrame, rect.x, call.ram, call.sp() + 0xa0));
        r[5].ud[0] = sx(r[3].uw[0] + DC_MEMBER(WepStatusVolumeDrawFrame, rect.width, call.ram, call.sp() + 0xa8));
        r[6].ud[0] = sx(r[16].uw[0] + DC_MEMBER(WepStatusVolumeDrawFrame, rect.height, call.ram, call.sp() + 0xac));
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[7].ud[0] = sx(w.wepStatusTexture);
        r[2].ud[0] = 0x290000;
        r[8].ud[0] = 0x293070;
        r[9].ud[0] = 2;
        r[10] = r[18];
        if (call.callGuest(8, 0x217dc0, 0x1f9e10)) // DrawMenuNumber
            return;
    L1f9e10:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1f9c20, 0x1f9cb0, 0x1f9cd0, 0x1f9ce4, 0x1f9d28, 0x1f9d50, 0x1f9d80, 0x1f9dd4, 0x1f9e10);

    // void DrawLimmitMax(int, int, int): a value's limit mark drawn.
    DC_FUNCTION(0x1f9eb0, "DrawLimmitMax__Fiii", void, DrawLimmitMax, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<IntRect>(frame + 0x20)->x = 248;
        Member(IntRect, y, frame + 0x24) = 344;
        Member(IntRect, w, frame + 0x28) = 30;
        Member(IntRect, h, frame + 0x2c) = 10;
        Pointer<IntRect>(frame + 0x10)->x = a0;
        Member(IntRect, y, frame + 0x14) = a1;
        Member(IntRect, w, frame + 0x18) = 30;
        Member(IntRect, h, frame + 0x1c) = 10;
        DrawMenu2DSprite(world().wepStatusTexture, frame + 0x10, frame + 0x20, a2);
    }

    // void DrawWeaponStatusTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's status tag drawn.
    DC_ROUTINE(0x1fa0b0, "DrawWeaponStatusTag__FiiP11WEAPON_HAVEiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1fa110: goto L1fa110;
        case 0x1fa160: goto L1fa160;
        case 0x1fa180: goto L1fa180;
        case 0x1fa1b8: goto L1fa1b8;
        case 0x1fa250: goto L1fa250;
        case 0x1fa25c: goto L1fa25c;
        case 0x1fa270: goto L1fa270;
        case 0x1fa2b4: goto L1fa2b4;
        case 0x1fa2cc: goto L1fa2cc;
        case 0x1fa2d8: goto L1fa2d8;
        case 0x1fa314: goto L1fa314;
        case 0x1fa36c: goto L1fa36c;
        case 0x1fa394: goto L1fa394;
        case 0x1fa3b4: goto L1fa3b4;
        case 0x1fa42c: goto L1fa42c;
        case 0x1fa440: goto L1fa440;
        case 0x1fa448: goto L1fa448;
        case 0x1fa490: goto L1fa490;
        case 0x1fa4ec: goto L1fa4ec;
        case 0x1fa514: goto L1fa514;
        case 0x1fa5b0: goto L1fa5b0;
        case 0x1fa5f8: goto L1fa5f8;
        case 0x1fa5e8: goto L1fa5e8;
        case 0x1fa634: goto L1fa634;
        case 0x1fa67c: goto L1fa67c;
        case 0x1fa698: goto L1fa698;
        case 0x1fa730: goto L1fa730;
        case 0x1fa798: goto L1fa798;
        case 0x1fa7cc: goto L1fa7cc;
        case 0x1fa7f0: goto L1fa7f0;
        case 0x1fa814: goto L1fa814;
        case 0x1fa6fc: goto L1fa6fc;
        default: break;
        }
        call.open(0x1c0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0xbc) = r[4].uw[0];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xb8) = r[5].uw[0];
        r[21] = r[6];
        r[22] = r[7];
        r[20] = r[9];
        r[16] = {};
        r[2].ud[0] = 1;
        if (r[22].ud[0] == r[2].ud[0])
        {
            r[4] = r[8];
            if (call.callGuest(8, 0x1d0f50, 0x1fa110)) // GetWeaponData
                return;
        L1fa110:
            r[16] = r[2];
        }
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293090;
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_MEMBER(DrawWeaponStatusTagFrame, penX, call.ram, call.sp() + 0xc0) = DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0xbc) + 0x4b;
        r[23].ud[0] = sx(call.sp() + 0xc4);
        DC_MEMBER(DrawWeaponStatusTagFrame, penY, call.ram, r[23].uw[0]) = DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xb8) + 0x30;
        r[2].ud[0] = sx(call.sp() + 0x1bc);
        f[0] = gpWord(call, -0x7788);
        word(call, r[2].uw[0]) = f[0];
        f[20] = DC_FIELD(WeaponHave, whp, call.ram, r[21].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1fa160)) // fptosi
            return;
    L1fa160:
        DC_MEMBER(DrawWeaponStatusTagFrame, whpNow, call.ram, call.sp() + 0x1bc) = static_cast<uint16_t>(r[2].uw[0]);
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[21].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, whpMax, call.ram, call.sp() + 0x1be) = static_cast<uint16_t>(r[19].uw[0]);
        r[17].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, penX, call.ram, call.sp() + 0xc0));
        r[18].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, penY, call.ram, r[23].uw[0]));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1fa180)) // fptosi
            return;
    L1fa180:
        DC_MEMBER(DrawWeaponStatusTagFrame, whp, call.ram, call.sp() + 0xb4) = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1fa1bc;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1fa1b8)) // fptosi
            return;
    L1fa1b8:
        DC_MEMBER(DrawWeaponStatusTagFrame, whp, call.ram, call.sp() + 0xb4) = r[2].uw[0];
    L1fa1bc:
        r[3].ud[0] = sx(((r[19].uw[0] << 6) - r[19].uw[0]) << 1);
        r[2].ud[0] = 0x63;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x1fa1d8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, whp, call.ram, call.sp() + 0xb4));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[19].uw[0]);
        if (r[19].ud[0] == 0)
        {
            call.ctx->pc = 0x1fa1f4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[30].ud[0] = call.ctx->lo;
        r[2].ud[0] = sd(r[30].ud[0]) < 126 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[30].ud[0] = 0x7e;
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = DC_MEMBER(DrawWeaponStatusTagFrame, penX, call.ram, call.sp() + 0xc0) << 4;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1) << 4;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[3].uw[0] << 4;
        r[2].ud[0] = 0x40;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
        r[8].ud[0] = r[20].ud[0] & 0xff;
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = 0x4f;
        r[6] = r[5];
        r[7] = r[5];
        if (call.callGuest(8, 0x12fa70, 0x1fa250)) // MGFillBox
            return;
    L1fa250:
        r[4].ud[0] = 0x19;
        if (call.callGuest(8, 0x1f3ee0, 0x1fa25c)) // GetGradationColorInfo2
            return;
    L1fa25c:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[2];
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x1fa270)) // memcpy
            return;
    L1fa270:
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xdf) = static_cast<uint8_t>(r[20].uw[0]);
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xdb) = static_cast<uint8_t>(r[20].uw[0]);
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xd7) = static_cast<uint8_t>(r[20].uw[0]);
        DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xd3) = static_cast<uint8_t>(r[20].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = DC_MEMBER(DrawWeaponStatusTagFrame, penX, call.ram, call.sp() + 0xc0);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[18].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[30].uw[0];
        r[2].ud[0] = 8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xd4);
        r[7].ud[0] = sx(call.sp() + 0xd8);
        r[8].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, 0x22d3d0, 0x1fa2b4)) // DrawMenuColorGradation
            return;
    L1fa2b4:
        r[30].ud[0] = sx(call.sp() + 0xcc);
        r[2].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, digitStepY, call.ram, r[30].uw[0]));
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4] = r[19];
        if (call.callGuest(8, 0x22df00, 0x1fa2cc)) // GetNumberKeta
            return;
    L1fa2cc:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        goto L1fa2e4;
        for (;;)
        {
        L1fa2d8:
            r[3].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, digitStepX, call.ram, call.sp() + 0xc8));
            r[17].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        L1fa2e4:
            if (sd(r[2].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1fa2d8))
                return;
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[21].uw[0])));
        r[5] = r[17];
        r[6] = r[18];
        r[7].ud[0] = sx(w.wepStatusTexture);
        r[2].ud[0] = 0x290000;
        r[8].ud[0] = 0x293070;
        r[9].ud[0] = 1;
        r[10] = r[20];
        if (call.callGuest(8, 0x217dc0, 0x1fa314)) // DrawMenuNumber
            return;
    L1fa314:
        r[1].ud[0] = 0x290000;
        r[3].ud[0] = sx(weaponVolumeNumberRect(call.ram).texV);
        r[1].ud[0] = 0x290000;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = weaponVolumeNumberRect(call.ram).texU + 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[3].uw[0];
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[17].uw[0] - 0x20;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[18].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
        r[2].ud[0] = 0xb;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[2].uw[0];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[6].ud[0] = sx(call.sp() + 0x160);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x1fa36c)) // DrawMenu2DSprite
            return;
    L1fa36c:
        r[5].ud[0] = sx(r[17].uw[0] - 0x20);
        r[4].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, whp, call.ram, call.sp() + 0xb4));
        r[6] = r[18];
        r[7].ud[0] = sx(w.wepStatusTexture);
        r[2].ud[0] = 0x290000;
        r[8].ud[0] = 0x293070;
        r[9].ud[0] = 1;
        r[10] = r[20];
        if (call.callGuest(8, 0x217dc0, 0x1fa394)) // DrawMenuNumber
            return;
    L1fa394:
        r[2].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, penY, call.ram, r[23].uw[0]) + 0x18);
        DC_MEMBER(DrawWeaponStatusTagFrame, penY, call.ram, r[23].uw[0]) = r[2].uw[0];
        r[17].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, penX, call.ram, call.sp() + 0xc0));
        r[18].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, penY, call.ram, r[23].uw[0]));
        r[4] = r[21];
        if (call.callGuest(8, 0x232080, 0x1fa3b4)) // GetWeaponMaxExp
            return;
    L1fa3b4:
        r[19] = r[2];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[21].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 7);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[19].uw[0]);
        if (r[19].ud[0] == 0)
        {
            call.ctx->pc = 0x1fa3cc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[4].ud[0] = call.ctx->lo;
        r[1].ud[0] = sd(r[4].ud[0]) < 127 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x7e;
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0x100;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0x78;
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[3].uw[0];
        r[2].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, penX, call.ram, call.sp() + 0xc0));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[18].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[3].uw[0];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x170);
        r[6].ud[0] = sx(call.sp() + 0x180);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x1fa42c)) // DrawMenu2DSprite
            return;
    L1fa42c:
        r[2].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, digitStepY, call.ram, r[30].uw[0]));
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4] = r[19];
        if (call.callGuest(8, 0x22df00, 0x1fa440)) // GetNumberKeta
            return;
    L1fa440:
        goto L1fa45c;
        for (;;)
        {
        L1fa448:
            r[1].ud[0] = 0x290000;
            r[3].ud[0] = sx(weaponVolumeNumberRect(call.ram).digitW << 1);
            r[17].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        L1fa45c:
            r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x1fa448))
                return;
        }
        r[4] = r[19];
        r[5] = r[17];
        r[6] = r[18];
        r[7].ud[0] = sx(w.wepStatusTexture);
        r[2].ud[0] = 0x290000;
        r[8].ud[0] = 0x293070;
        r[9].ud[0] = 1;
        r[10] = r[20];
        if (call.callGuest(8, 0x217dc0, 0x1fa490)) // DrawMenuNumber
            return;
    L1fa490:
        r[17] = r[2];
        r[1].ud[0] = 0x290000;
        r[3].ud[0] = sx(weaponVolumeNumberRect(call.ram).texV);
        r[1].ud[0] = 0x290000;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = weaponVolumeNumberRect(call.ram).texU + 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[3].uw[0];
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[17].uw[0] - 0xb;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[18].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
        r[2].ud[0] = 0xb;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[6].ud[0] = sx(call.sp() + 0x1a0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x1fa4ec)) // DrawMenu2DSprite
            return;
    L1fa4ec:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[21].uw[0])));
        r[5].ud[0] = sx(r[17].uw[0] - 0xb);
        r[6] = r[18];
        r[7].ud[0] = sx(w.wepStatusTexture);
        r[2].ud[0] = 0x290000;
        r[8].ud[0] = 0x293070;
        r[9].ud[0] = 2;
        r[10] = r[20];
        if (call.callGuest(8, 0x217dc0, 0x1fa514)) // DrawMenuNumber
            return;
    L1fa514:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2930a0;
        r[3].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[21].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, values[0], call.ram, call.sp() + 0xe0) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[21].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, values[1], call.ram, call.sp() + 0xe4) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[21].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, values[2], call.ram, call.sp() + 0xe8) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[21].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, values[3], call.ram, call.sp() + 0xec) = r[2].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2930b0;
        r[3].ud[0] = sx(call.sp() + 0xf0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2930c0;
        r[3].ud[0] = sx(call.sp() + 0x100);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 1;
        if (r[22].ud[0] == r[2].ud[0])
        {
            if (r[16].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
                DC_MEMBER(DrawWeaponStatusTagFrame, others[0], call.ram, call.sp() + 0x100) = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
                DC_MEMBER(DrawWeaponStatusTagFrame, others[1], call.ram, call.sp() + 0x104) = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x6)));
                DC_MEMBER(DrawWeaponStatusTagFrame, others[2], call.ram, call.sp() + 0x108) = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                DC_MEMBER(DrawWeaponStatusTagFrame, others[3], call.ram, call.sp() + 0x10c) = r[2].uw[0];
            }
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[21].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x1fa5b0)) // GetWeaponData
            return;
    L1fa5b0:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2930d0;
        r[4].ud[0] = sx(call.sp() + 0x110);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, attackMax, call.ram, r[2].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, maxima[0], call.ram, call.sp() + 0x110) = r[3].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, magicMax, call.ram, r[2].uw[0])));
        DC_MEMBER(DrawWeaponStatusTagFrame, maxima[3], call.ram, call.sp() + 0x11c) = r[2].uw[0];
        if (r[22].ud[0] == 0)
        {
            r[16] = {};
            goto L1fa61c;
            for (;;)
            {
            L1fa5e8:
                r[5].ud[0] = sx(r[16].uw[0] + 0x1);
                r[4] = r[21];
                if (call.callGuest(8, 0x225970, 0x1fa5f8)) // GetWeaponAttachStatusUp
                    return;
            L1fa5f8:
                r[3].ud[0] = sx(((r[16].uw[0] << 2) + call.sp()) + 0xf0);
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                if (sd(r[2].ud[0]) < 0)
                {
                    word(call, r[3].uw[0]) = 0;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1fa61c:
                r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1fa5e8))
                    return;
            }
        }
        r[4] = r[21];
        if (call.callGuest(8, 0x20cdd0, 0x1fa634)) // GetNowWeaponRate
            return;
    L1fa634:
        f[20] = f[0];
        r[3].ud[0] = 1;
        if (r[22].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x3f800000;
            f[20] = r[3].uw[0];
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1fa69c;
        }
        f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponStatusTagFrame, maxima[0], call.ram, call.sp() + 0x110));
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1fa67c)) // fptosi
            return;
    L1fa67c:
        DC_MEMBER(DrawWeaponStatusTagFrame, maxima[0], call.ram, call.sp() + 0x110) = r[2].uw[0];
        r[16].ud[0] = sx(call.sp() + 0x11c);
        f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponStatusTagFrame, maxima[3], call.ram, r[16].uw[0]));
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1fa698)) // fptosi
            return;
    L1fa698:
        DC_MEMBER(DrawWeaponStatusTagFrame, maxima[3], call.ram, r[16].uw[0]) = r[2].uw[0];
    L1fa69c:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2930e0;
        r[6].ud[0] = sx(call.sp() + 0x120);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x120) = DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0xbc) + 0x4a;
        r[21].ud[0] = sx(call.sp() + 0x124);
        DC_MEMBER(ScreenRect, y, call.ram, r[21].uw[0]) = DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xb8) + 0x60;
        r[3].ud[0] = 0x290000;
        r[7].ud[0] = 0x2930f0;
        r[6].ud[0] = sx(call.sp() + 0x1b0);
        f[0] = wepStatusBarValues(call.ram).base;
        dword(call, r[6].uw[0]) = dword(call, r[7].uw[0]);
        DC_MEMBER(DrawWeaponStatusTagFrame, barBase[2], call.ram, r[6].uw[0] + 0x8) = f[0];
        r[3].ud[0] = 0x64;
        DC_MEMBER(DrawWeaponStatusTagFrame, barBase[0], call.ram, call.sp() + 0x1b0) = r[3].uw[0];
        r[16] = {};
        goto L1fa824;
        for (;;)
        {
        L1fa6fc:
            r[23] = {};
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + call.sp());
            r[19].ud[0] = sx(DC_ELEMENT(DrawWeaponStatusTagFrame, values, call.ram, r[2].uw[0] + 0xe0));
            r[2].ud[0] = sx(r[19].uw[0] + DC_ELEMENT(DrawWeaponStatusTagFrame, gains, call.ram, r[2].uw[0] + 0xf0));
            r[18].ud[0] = sx(call.sp() + 0x1b4);
            DC_MEMBER(DrawWeaponStatusTagFrame, barBase[1], call.ram, r[18].uw[0]) = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponStatusTagFrame, barBase[1], call.ram, r[18].uw[0]));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x1fa730)) // fptosi
                return;
        L1fa730:
            DC_MEMBER(DrawWeaponStatusTagFrame, barBase[1], call.ram, r[18].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, barBase[1], call.ram, r[18].uw[0]));
            r[6].ud[0] = sx(DC_ELEMENT(DrawWeaponStatusTagFrame, maxima, call.ram, (r[17].uw[0] + call.sp()) + 0x110));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                DC_MEMBER(DrawWeaponStatusTagFrame, barBase[1], call.ram, r[18].uw[0]) = r[6].uw[0];
                r[23].ud[0] = 1;
            }
            r[3].ud[0] = sx(call.sp() + 0x1b8);
            DC_MEMBER(DrawWeaponStatusTagFrame, barBase[2], call.ram, r[3].uw[0]) = r[19].uw[0];
            r[2].ud[0] = sd(sx(DC_MEMBER(DrawWeaponStatusTagFrame, barBase[2], call.ram, r[3].uw[0]))) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                DC_MEMBER(DrawWeaponStatusTagFrame, barBase[2], call.ram, r[3].uw[0]) = r[6].uw[0];
            }
            r[2].ud[0] = sx(DC_MEMBER(DrawWeaponStatusTagFrame, barBase[1], call.ram, r[18].uw[0]) << 7);
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponStatusTagFrame, barBase[0], call.ram, call.sp() + 0x1b0));
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1fa798)) // fptosi
                return;
        L1fa798:
            r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x80;
            }
            r[3].ud[0] = sx(DC_ELEMENT(DrawWeaponStatusTagFrame, others, call.ram, (r[17].uw[0] + call.sp()) + 0x100));
            r[17].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x120));
            r[5].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, r[21].uw[0]));
            r[6] = r[2];
            r[7] = r[23];
            if (call.callGuest(8, 0x1f9e40, 0x1fa7cc)) // DrawWeaponStatusWaku
                return;
        L1fa7cc:
            r[7].ud[0] = sx(r[16].uw[0] + 0x3);
            r[4].ud[0] = sx(call.sp() + 0x120);
            r[5].ud[0] = 0x80;
            r[6].ud[0] = sx(call.sp() + 0x1b0);
            r[8] = r[20];
            r[9] = r[22];
            r[10] = r[17];
            if (call.callGuest(8, 0x1f9c20, 0x1fa7f0)) // WepStatusVolumeDraw
                return;
        L1fa7f0:
            if (r[23].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x120) + 0x4);
                r[2].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, r[21].uw[0]));
                r[5].ud[0] = sx(r[2].uw[0] + 0x3);
                r[6].ud[0] = 0x80;
                if (call.callGuest(8, 0x1f9eb0, 0x1fa814)) // DrawLimmitMax
                    return;
            }
        L1fa814:
            r[3].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, r[21].uw[0]) + 0x10);
            DC_MEMBER(ScreenRect, y, call.ram, r[21].uw[0]) = r[3].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1fa824:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fa6fc))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x1fa0b0, 0x1fa110, 0x1fa160, 0x1fa180, 0x1fa1b8, 0x1fa250, 0x1fa25c, 0x1fa270, 0x1fa2b4, 0x1fa2cc,
               0x1fa2d8, 0x1fa314, 0x1fa36c, 0x1fa394, 0x1fa3b4, 0x1fa42c, 0x1fa440, 0x1fa448, 0x1fa490, 0x1fa4ec,
               0x1fa514, 0x1fa5b0, 0x1fa5f8, 0x1fa5e8, 0x1fa634, 0x1fa67c, 0x1fa698, 0x1fa730, 0x1fa798, 0x1fa7cc,
               0x1fa7f0, 0x1fa814, 0x1fa6fc);

    // void DrawWeaponElemTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's elements' tag drawn.
    DC_FUNCTION(0x1fa870, "DrawWeaponElemTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponElemTag, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4, int a5))
    {
        Frame<0x170> frame;
        World &w = world();
        int weaponData = 0;
        if (a3 == 1)
            weaponData = GetWeaponData(a4);
        int element = int8_t(a2->element);
        if (element < 5)
        {
            int n = ((element << 1) + element) << 3;
            Pointer<IntRect>(frame + 0x130)->x = 212;
            Member(IntRect, y, frame + 0x134) = n + 104;
            Member(IntRect, w, frame + 0x138) = 44;
            Member(IntRect, h, frame + 0x13c) = 24;
            Pointer<IntRect>(frame + 0x120)->x = a0 + 6;
            Member(IntRect, y, frame + 0x124) = a1 + 36 + n + 1;
            Member(IntRect, w, frame + 0x128) = 44;
            Member(IntRect, h, frame + 0x12c) = 24;
            DrawMenu2DSprite(w.wepStatusTexture, frame + 0x120, frame + 0x130, a5);
        }
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x293100);
        Pointer<ScreenRect>(frame + 0xd0)->x = a0 + 74;
        Member(ScreenRect, y, frame + 0xd4) = a1 + 48;
        Float nowWeaponRate = GetNowWeaponRate(a2);
        int n2 = frame + 0xe0;
        Float elem4 = asFloat(wepElemAttachUp().elem4);
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293110);
        Member(DrawWeaponElemTagFrame, attachUps[4], uint32_t(n2 + 16)) = elem4.bits;
        int n3 = frame + 0x100;
        Float elem42 = asFloat(wepElemCompare().elem4);
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x293130);
        Member(DrawWeaponElemTagFrame, compare[4], uint32_t(n3 + 16)) = elem42.bits;
        if (!a3)
        {
            for (int i = 0; turn(i < 5); i++)
                Pointer<DrawWeaponElemTagFrame>(frame + 0)->attachUps[i] = GetWeaponAttachStatusUp(a2, i + 8);
        }
        if (a3 == 1 && weaponData)
        {
            for (int i2 = 0; turn(i2 < 5); i2++)
                Pointer<DrawWeaponElemTagFrame>(frame + 0)->compare[i2] = int16_t(*Pointer<uint16_t>((i2 << 1) + weaponData + 18));
        }
        int n4 = frame + 0x160;
        Float base = asFloat(wepElemBarValues().base);
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x293148);
        Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n4 + 8)) = base.bits;
        Member(DrawWeaponElemTagFrame, barValues[0], frame + 0x160) = Float(Float::raw(0x64)).bits;
        for (int i3 = 0; turn(i3 < 5); i3++)
        {
            int n5 = 0;
            Pointer<WeaponHave> weaponHave(i3 + a2.address);
            Member(DrawWeaponElemTagFrame, elementValue, frame + 0xb0) = weaponHave.address + 23;
            int elementValues = int8_t(weaponHave->elementValues[0]);
            Member(DrawWeaponElemTagFrame, elementOffset, frame + 0xc0) = i3 << 2;
            int n6 = frame + 0x164;
            Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) = elementValues + Pointer<DrawWeaponElemTagFrame>(Member(DrawWeaponElemTagFrame, elementOffset, frame + 0xc0) + (frame + 0))->attachUps[0];
            Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) = fptosi(Float(int(Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)))) * nowWeaponRate);
            if (int(Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6))) >= 99)
            {
                Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) = Float(Float::raw(0x63)).bits;
                n5 = 1;
            }
            int n7 = frame + 0x168;
            Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n7)) = int8_t(Element(WeaponHave, elementValues, Member(DrawWeaponElemTagFrame, elementValue, frame + 0xb0)));
            if (int(Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n7))) >= 99)
                Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n7)) = Float(Float::raw(0x63)).bits;
            Float f = Float(int(Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) << 7)) / Float(int(Member(DrawWeaponElemTagFrame, barValues[0], frame + 0x160)));
            fptosi(f);
            int fptosi2 = fptosi(f);
            DrawWeaponStatusWaku(Pointer<ScreenRect>(frame + 0xd0)->x, Member(ScreenRect, y, frame + 0xd4), fptosi2, n5);
            WepStatusVolumeDraw(frame + 0xd0, 128, frame + 0x160, i3 + 7, a5, a3, Pointer<DrawWeaponElemTagFrame>(Member(DrawWeaponElemTagFrame, elementOffset, frame + 0xc0) + (frame + 0))->compare[0] - int8_t(Element(WeaponHave, elementValues, Member(DrawWeaponElemTagFrame, elementValue, frame + 0xb0))));
            if (n5)
                DrawLimmitMax(Pointer<ScreenRect>(frame + 0xd0)->x + 2, Member(ScreenRect, y, frame + 0xd4) + 4, 128);
            Member(ScreenRect, y, frame + 0xd4) += 24;
        }
        if (element >= 5)
            return;
        Pointer<IntRect>(frame + 0x150)->x = 212;
        Member(IntRect, y, frame + 0x154) = 400;
        Member(IntRect, w, frame + 0x158) = 66;
        Member(IntRect, h, frame + 0x15c) = 22;
        Pointer<IntRect>(frame + 0x140)->x = a0 + 138;
        Member(IntRect, y, frame + 0x144) = a1 + 48 + (((element << 1) + element) << 3);
        Member(IntRect, w, frame + 0x148) = 66;
        Member(IntRect, h, frame + 0x14c) = 21;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x140, frame + 0x150, (((((a5 << 3) - a5) << 3) - a5) << 1) >> 7);
    }

    // void DrawWeaponTagBoard(int, int, WEAPON_HAVE *, int, int, int): the weapon's tag board drawn.
    DC_FUNCTION(0x1faff0, "DrawWeaponTagBoard__FiiP11WEAPON_HAVEiii", void, DrawWeaponTagBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xe0> frame;
        int column = int8_t(wepMenu().column);
        int i = 0;
        int i2 = 0;
        uint32_t n = 1;
        uint32_t n2 = 0;
        while (turn(i2 < 3))
        {
            int n3 = 128;
            if (column == i)
            {
                if (n2)
                    i = column;
                else
                {
                    i = 2;
                    n = -1;
                    n2 = 1;
                }
            }
            if (int16_t(wepMenu().screen) == 2 && i != 1)
                n3 = 64;
            int n4 = (i << 4) + i;
            Pointer<IntRect>(frame + 0xd0)->x = 0;
            Member(IntRect, y, frame + 0xd4) = (n4 + (n4 << 2)) << 1;
            Member(IntRect, w, frame + 0xd8) = 212;
            Member(IntRect, h, frame + 0xdc) = 170;
            Pointer<IntRect>(frame + 0xc0)->x = a0;
            Member(IntRect, y, frame + 0xc4) = a1;
            Member(IntRect, w, frame + 0xc8) = 212;
            Member(IntRect, h, frame + 0xcc) = 170;
            int n5 = n3 & 255;
            DrawMenu2DSprite2(world().wepStatusTexture, frame + 0xc0, frame + 0xd0, n5, n5, n5, a5);
            i += int(n);
            i2++;
        }
        if (!a2)
            return;
        if (column == 2)
        {
            DrawWeaponVsMonster(a0, a1, a2, a3, a4, a5);
            return;
        }
        if (column == 1)
        {
            DrawWeaponElemTag(a0, a1, a2, a3, a4, a5);
            return;
        }
        if (column)
            return;
        DrawWeaponStatusTag(a0, a1, a2, a3, a4, a5);
    }

    // void DrawWepHole(int, int, WEAPON_HAVE *, int, int): the weapon's attachment slots drawn.
    DC_FUNCTION(0x20b2e0, "DrawWepHole__FiiP11WEAPON_HAVEii", void, DrawWepHole, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        World &w = world();
        if (a0 < 10)
            return;
        if (a0 >= 621)
            return;
        if (!a2)
            return;
        int weaponData = GetWeaponData(int16_t(a2->weaponId));
        int n = frame + 0xe0;
        int color2B = wepHoleColors().color2B;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293948);
        *Pointer<uint8_t>(n + 8) = color2B;
        int fptosi2 = fptosi(Float(a0) + 10.0f);
        int i = 0;
        int n5;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            Pointer<WeaponData> weaponData2(i + weaponData);
            int n2 = weaponData2.address + 11;
            if (int8_t(weaponData2->slots[0]) - 1 < 0)
                return;
            if (int8_t(*Pointer<uint8_t>(i + a2.address + 232)) == 3)
            {
                Pointer<IntRect>(frame + 0xb0)->x = 212;
                Member(IntRect, y, frame + 0xb4) = 308;
                Member(IntRect, w, frame + 0xb8) = 26;
                Member(IntRect, h, frame + 0xbc) = 13;
                Pointer<IntRect>(frame + 0xa0)->x = fptosi2 + 8;
                Member(IntRect, y, frame + 0xa4) = a1 + 16;
                Member(IntRect, w, frame + 0xa8) = fptosi(26.0f);
                Member(IntRect, h, frame + 0xac) = fptosi(12.0f);
                DrawMenu2DSprite(w.wepStatusTexture, frame + 0xa0, frame + 0xb0, a4);
            }
            int n3 = 224;
            int n4 = 0;
            if (int16_t(Pointer<AttachList>((i << 5) + a2.address + 40)->itemId) > 0)
            {
                n3 = 266;
                n4 = 1;
            }
            Pointer<IntRect>(frame + 0x90)->x = 212;
            Member(IntRect, y, frame + 0x94) = n3;
            Member(IntRect, w, frame + 0x98) = 42;
            Member(IntRect, h, frame + 0x9c) = 42;
            Pointer<IntRect>(frame + 0xc0)->x = fptosi2 + 1;
            Member(IntRect, y, frame + 0xc4) = a1 + 2;
            Member(IntRect, w, frame + 0xc8) = 42;
            Member(IntRect, h, frame + 0xcc) = 41;
            DrawMenu2DSprite2(w.wepStatusTexture, frame + 0xc0, frame + 0x90, 0, 0, 0, (((a4 << 2) + a4) << 4) >> 7);
            if (int8_t(Element(WeaponData, slots, uint32_t(n2))) != 2)
                n5 = frame + 0xe0;
            else
            {
                n5 = frame + 0xe3;
                if (n4)
                    n5 = frame + 0xe6;
            }
            Pointer<IntRect>(frame + 0xd0)->x = fptosi2;
            Member(IntRect, y, frame + 0xd4) = a1 + 1;
            Member(IntRect, w, frame + 0xd8) = 42;
            Member(IntRect, h, frame + 0xdc) = 41;
            DrawMenu2DSprite2(w.wepStatusTexture, frame + 0xd0, frame + 0x90, *Pointer<uint8_t>(n5), *Pointer<uint8_t>(n5 + 1), *Pointer<uint8_t>(n5 + 2), a4);
            fptosi2 += 42;
            i++;
        }
    }

    // int WeaponDataChangeByRGate(WEAPON_HAVE *, int): a weapon's data changed by the gate; 1 when it changed.
    DC_FUNCTION(0x20fce0, "WeaponDataChangeByRGate__FP11WEAPON_HAVEi", int, WeaponDataChangeByRGate, (Pointer<WeaponHave> a0, int a1))
    {
        World &w = world();
        if (!a0)
            return -1;
        int n = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            if (int16_t(a0->weaponId) == *Pointer<uint32_t>((i << 2) + 0x293960))
                n = 1;
        }
        if (uint32_t(a1) >= 6)
            at_104698(0x29e2c8);
        else
        {
            jumpTable();
            switch (a1)
            {
            case 0:
                at_104698(0x29e200);
                if (n == 1)
                    at_104698(0x29e210);
                else
                    a0->abs = GetWeaponMaxExp(a0);
                break;
            case 1:
                if (IsDefaultWeapon(int16_t(a0->weaponId)) >= 0)
                    at_104698(0x29e230);
                else
                {
                    int at_1046f82 = at_1046f8();
                    int i2 = at_1046f82 & 3;
                    if (at_1046f82 < 0 && i2)
                        i2 -= 4;
                    int n2 = at_1046f8() % 3 + 2;
                    if (i2 == 3)
                    {
                        a0->magic -= n2;
                        if (int16_t(a0->magic) < 0)
                            a0->magic = 0;
                    }
                    else if (i2 == 2)
                    {
                        a0->speed -= n2;
                        if (int16_t(a0->speed) < 0)
                            a0->speed = 0;
                    }
                    else if (i2 != 1)
                    {
                        if (!i2)
                        {
                            a0->attack -= n2;
                            if (int16_t(a0->attack) <= 0)
                                a0->attack = 1;
                        }
                    }
                    else
                    {
                        a0->endurance -= n2;
                        if (int16_t(a0->endurance) < 0)
                            a0->endurance = 0;
                    }
                    LocalWeaponDataChange(a0.address + 23, 5, 2, 3);
                    LocalWeaponDataChange(a0.address + 28, 3, 2, 2);
                    LocalWeaponDataChange(a0.address + 31, 3, 2, 2);
                    LocalWeaponDataChange(a0.address + 34, 4, 2, 2);
                }
                break;
            case 2:
                if (IsDefaultWeapon(int16_t(a0->weaponId)) >= 0)
                    at_104698(0x29e240);
                else
                {
                    int at_1046f83 = at_1046f8();
                    a0->maxWhp += at_1046f83 % 3 + 3;
                    if (int16_t(a0->maxWhp) >= 100)
                        a0->maxWhp = 99;
                    at_104698(0x29e260);
                    at_104698(0x29e270);
                }
                break;
            case 3:
                if (IsDefaultWeapon(int16_t(a0->weaponId)) < 0)
                {
                    int at_1046f84 = at_1046f8();
                    a0->maxWhp -= at_1046f84 % 3 + 3;
                    Float f = Float(int16_t(a0->maxWhp));
                    if (f < asFloat(a0->whp))
                        a0->whp = f.bits;
                    if (int16_t(a0->maxWhp) <= 0)
                        a0->maxWhp = 1;
                    at_104698(0x29e290);
                    at_104698(0x29e270);
                }
                break;
            case 4:
                at_104698(0x29e2a0);
                if (n == 1)
                {
                    Pointer<CDngStatusData> dunStatus(w.dunStatus);
                    if (dunStatus)
                    {
                        int chara = int8_t(dunStatus->chara);
                        EquipWeaponFrame(0x1ea5230, chara, w.dunWeaponFlag);
                        if (chara == 5)
                        {
                            w.dunShotEffect = 0x1e97bc0;
                            btActStatus().weaponEffectKind = 0;
                        }
                        int dunStatus2 = w.dunStatus;
                        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus2)->weaponSlots[0]);
                        MenuWeaponSpSet(0x1ea4080, dunStatus2 + chara * 2728 + 17676 + (((weaponSlots << 5) - weaponSlots) << 3));
                        at_104698(0x29e2b0);
                    }
                }
                else
                    a0->whp = Float(int16_t(a0->maxWhp)).bits;
                break;
            default:
            {
                Float f2 = asFloat(a0->whp) / 4.0f;
                a0->whp = f2.bits;
                if (f2 < 1.0f)
                    a0->whp = Float(1.0f).bits;
                break;
            }
            }
        }
        return 1;
    }

    // WEAPON_HAVE *GetNowSelectWeapon(): the weapon selected now (in menuUserStatus).
    DC_FUNCTION(0x1f3f00, "GetNowSelectWeapon__Fv", int, GetNowSelectWeapon, ())
    {
        int weaponSlot = int8_t(wepMenu().weaponSlot);
        return world().menuUserStatus + int8_t(wepMenu().character) * 2728 + 17676 + (((weaponSlot << 5) - weaponSlot) << 3);
    }

    // void DrawNowEquipWeaponMark(int, int, int, int, int): the equipped weapon's mark drawn.
    DC_FUNCTION(0x22f9d0, "DrawNowEquipWeaponMark__Fiiiii", void, DrawNowEquipWeaponMark, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        World &w = world();
        Member(ArgSpills, r5, frame + 0x74) = a1;
        Pointer<MenuClipV>(frame + 0x78)->v = 192;
        Pointer<MenuClipHeight>(frame + 0x7c)->height = 40;
        MenuTextureClip(frame + 0x74, frame + 0x78, frame + 0x7c, a2, a3);
        int r5 = Member(ArgSpills, r5, frame + 0x74);
        if (int(r5 + Pointer<MenuClipHeight>(frame + 0x7c)->height) < a2)
            return;
        if (r5 >= a3)
            return;
        MenuTextureReload(int16_t(Pointer<CTexture>(w.perBrdTexture)->group));
        int height = Pointer<MenuClipHeight>(frame + 0x7c)->height;
        int v = Pointer<MenuClipV>(frame + 0x78)->v;
        Pointer<IntRect>(frame + 0x60)->x = 276;
        Member(IntRect, y, frame + 0x64) = v;
        Member(IntRect, w, frame + 0x68) = 40;
        Member(IntRect, h, frame + 0x6c) = height;
        int r52 = Member(ArgSpills, r5, frame + 0x74);
        Pointer<IntRect>(frame + 0x50)->x = a0;
        Member(IntRect, y, frame + 0x54) = r52;
        Member(IntRect, w, frame + 0x58) = 40;
        Member(IntRect, h, frame + 0x5c) = height;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x50, frame + 0x60, a4);
    }

    // void WeaponAllValueSet(WEAPON_HAVE *, WEAPON_HAVE *, int): a weapon's values (its attack, endurance and
    // attributes) set from another's and its attachments.
    DC_FUNCTION(0x225b60, "WeaponAllValueSet__FP11WEAPON_HAVEP11WEAPON_HAVEi", void, WeaponAllValueSet, (Pointer<WeaponHave> a0, Pointer<WeaponHave> a1, int a2))
    {
        Frame<0xd0> frame;
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a0->weaponId)));
        if (!weaponData)
            return;
        int n = a0.address + 40;
        at_103568(frame + 0xa0, 0, 32);
        Float nowWeaponRate = GetNowWeaponRate(a0);
        if (a2)
            nowWeaponRate = 1.0f;
        int statusFlags = int16_t(a0->statusFlags);
        at_1033b0(a1.address, a0.address, 248);
        for (int i = 0; turn(i < GetWeaponHoleNum(int16_t(a0->weaponId))); i++)
        {
            if (int8_t(Pointer<WeaponData>(i + weaponData.address)->slots[0]) <= 0)
                break;
            Float f = 1.0f;
            if (int8_t(Pointer<WeaponHave>(i + a0.address)->attachBytes[0]) == 3)
                f = 2.0f;
            Pointer<AttachList> attachList(n + (i << 5));
            PlusAttachmentVolume(frame + 0xa0, attachList, f);
            if (int16_t(attachList->itemId) == 90)
            {
                int statusFlags2 = int16_t(attachList->statusFlags);
                if (statusFlags2 && statusFlags2 != 1)
                    statusFlags = statusFlags | statusFlags2;
            }
        }
        a1->statusFlags = CheckWeaponOptionStatus(statusFlags);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x294170);
        Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0) = int16_t(weaponData->attackMax);
        Member(WeaponAllValueSetFrame, maxima[3], frame + 0xcc) = int16_t(weaponData->magicMax);
        Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0) = fptosi(Float(int(Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0))) * nowWeaponRate);
        int n2 = frame + 0xcc;
        Member(WeaponAllValueSetFrame, maxima[3], uint32_t(n2)) = fptosi(Float(int(Member(WeaponAllValueSetFrame, maxima[3], uint32_t(n2)))) * nowWeaponRate);
        int fptosi2 = fptosi(Float(int16_t(a1->attack) + int16_t(Member(WeaponAllValueSetFrame, sum.values[0], frame + 0xa8))) * nowWeaponRate);
        if (int(Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0)) < fptosi2)
            a1->attack = Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0);
        else
            a1->attack = fptosi2;
        int fptosi3 = fptosi(Float(int16_t(a1->endurance) + int16_t(Member(WeaponAllValueSetFrame, sum.values[1], frame + 0xaa))) * nowWeaponRate);
        int n3 = frame + 0xc4;
        if (int(Member(WeaponAllValueSetFrame, maxima[1], uint32_t(n3))) < fptosi3)
            a1->endurance = *Pointer<uint16_t>(n3);
        else
            a1->endurance = fptosi3;
        int fptosi4 = fptosi(Float(int16_t(a1->speed) + int16_t(Member(WeaponAllValueSetFrame, sum.values[2], frame + 0xac))) * nowWeaponRate);
        int n4 = frame + 0xc8;
        if (fptosi4 >= int(Member(WeaponAllValueSetFrame, maxima[2], uint32_t(n4))))
            a1->speed = *Pointer<uint16_t>(n4);
        else
            a1->speed = fptosi4;
        int fptosi5 = fptosi(Float(int16_t(a1->magic) + int16_t(Member(WeaponAllValueSetFrame, sum.values[3], frame + 0xae))) * nowWeaponRate);
        if (int(Member(WeaponAllValueSetFrame, maxima[3], uint32_t(n2))) < fptosi5)
            a1->magic = *Pointer<uint16_t>(n2);
        else
            a1->magic = fptosi5;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<WeaponHave> weaponHave(i2 + a1.address);
            int n5 = weaponHave.address + 23;
            int fptosi6 = fptosi(Float(int8_t(weaponHave->elementValues[0]) + int8_t(Pointer<WeaponAllValueSetFrame>(i2 + (frame + 0))->sum.elements[0])) * nowWeaponRate);
            if (fptosi6 >= 99)
                Element(WeaponHave, elementValues, uint32_t(n5)) = 99;
            else
                Element(WeaponHave, elementValues, uint32_t(n5)) = fptosi6;
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return;
            loopTurned();
            Pointer<WeaponHave> weaponHave2(i3 + a1.address);
            int n6 = weaponHave2.address + 28;
            int fptosi7 = fptosi(Float(int8_t(weaponHave2->vsValues[0]) + int8_t(Pointer<WeaponAllValueSetFrame>(i3 + (frame + 0))->sum.vsValues[0])) * nowWeaponRate);
            if (fptosi7 >= 99)
                Element(WeaponHave, vsValues, uint32_t(n6)) = 99;
            else
                Element(WeaponHave, vsValues, uint32_t(n6)) = fptosi7;
            i3++;
        }
    }

    // void WeaponOptionStatusDraw(WEAPON_HAVE *, int, int, int): a weapon's status page drawn (its values and bars).
    DC_FUNCTION(0x20f7f0, "WeaponOptionStatusDraw__FP11WEAPON_HAVEiii", void, WeaponOptionStatusDraw, (Pointer<WeaponHave> a0, int a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        int i = a1;
        int i2 = a2;
        int statusFlags = int16_t(a0->statusFlags);
        for (int i3 = 0; turn(i3 < 6); i3++)
        {
            int statusFlags2 = int16_t(Member(AttachList, statusFlags, uint32_t(a0.address + (i3 << 5) + 44)));
            if (statusFlags2 && statusFlags2 != 1)
                statusFlags = statusFlags | statusFlags2;
        }
        int weaponOptionStatus = CheckWeaponOptionStatus(statusFlags);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29e1c8, -1);
        if (!texture2)
            return;
        int i4 = 0;
        Pointer<IntRect>(frame + 0xa0)->x = 236;
        Member(IntRect, y, frame + 0xa4) = 80;
        Member(IntRect, w, frame + 0xa8) = 20;
        int n = frame + 0xac;
        Member(IntRect, h, uint32_t(n)) = 20;
        int i5 = 1;
        for (;;)
        {
            if (i5 >= 14)
                return;
            loopTurned();
            if (i5 == 8)
                Pointer<IntRect>(frame + 0xa0)->x -= Member(IntRect, w, frame + 0xa8);
            if (weaponOptionStatus & (1 << (i5 & 31)))
            {
                int i6 = i5;
                if (i5 >= 8)
                    i6 = i5 - 7;
                if (i5 == 8 && i6 == 1)
                    i6++;
                if (i5 == 9 && i6 == 2)
                    i6--;
                Member(IntRect, y, frame + 0xa4) = Member(IntRect, h, uint32_t(n)) * (i6 - 1) + 80;
                Pointer<IntRect>(frame + 0xb0)->x = i;
                Member(IntRect, y, frame + 0xb4) = i2;
                Member(IntRect, w, frame + 0xb8) = 20;
                Member(IntRect, h, frame + 0xbc) = 21;
                DrawMenu2DSprite(texture2, frame + 0xb0, frame + 0xa0, a3);
                i += int(Member(IntRect, w, frame + 0xa8));
                i4++;
                if (i4 == 5)
                {
                    i = a1;
                    i2 += int(Member(IntRect, h, uint32_t(n)));
                }
            }
            i5++;
        }
    }

    // void WeaponStarDraw(int, int, WEAPON_HAVE *, int): a weapon's stars drawn.
    DC_ROUTINE(0x20fa20, "WeaponStarDraw__FiiP11WEAPON_HAVEi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20fa80: goto L20fa80;
        case 0x20fafc: goto L20fafc;
        case 0x20facc: goto L20facc;
        case 0x20fb84: goto L20fb84;
        case 0x20fb3c: goto L20fb3c;
        default: break;
        }
        call.open(0xe0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[17] = r[6];
        r[20] = r[7];
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e1d8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x20fa80)) // CTextureManager::GetTexture
                return;
        L20fa80:
            r[16] = r[2];
            r[17].ud[0] = sx(DC_FIELD(WeaponHave, starTotal, call.ram, r[17].uw[0]));
            r[1].ud[0] = sd(r[17].ud[0]) < 50 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[17].ud[0] = 0x31;
            }
            r[18].ud[0] = sx(r[22].uw[0] + 0x4c);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0x108;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0x176;
            r[3].ud[0] = 0x18;
            r[23].ud[0] = sx(call.sp() + 0xa8);
            DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]) = r[3].uw[0];
            r[30].ud[0] = sx(call.sp() + 0xac);
            DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]) = r[3].uw[0];
            r[19] = {};
            goto L20fb08;
            for (;;)
            {
            L20facc:
                r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]));
                r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[18].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[21].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[3].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x20fafc)) // DrawMenu2DSprite
                    return;
            L20fafc:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]));
                r[18].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            L20fb08:
                r[3].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
                if (r[3].ud[0] == 0)
                {
                    call.ctx->pc = 0x20fb18; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[3].ud[0] = sd(r[19].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20facc))
                    return;
            }
            r[22].ud[0] = sx(r[22].uw[0] - 0x6);
            r[18] = {};
            goto L20fb8c;
            for (;;)
            {
            L20fb3c:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x10a;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0x162;
                r[3].ud[0] = 0x14;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[22].uw[0];
                r[2].ud[0] = sx(r[21].uw[0] + 0x16);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[3].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x20fb84)) // DrawMenu2DSprite
                    return;
            L20fb84:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                r[22].ud[0] = sx(r[22].uw[0] + 0x14);
            L20fb8c:
                r[3].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
                r[3].ud[0] = call.ctx->hi;
                r[3].ud[0] = sd(r[18].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20fb3c))
                    return;
            }
        }
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x20fa20, 0x20fa80, 0x20fafc, 0x20facc, 0x20fb84, 0x20fb3c);

    // void MenuWeaponSpSet(CCharacter *, WEAPON_HAVE *): a weapon's special effect set on the menu's character.
    DC_FUNCTION(0x20cf30, "MenuWeaponSpSet__FP10CCharacterP11WEAPON_HAVE", void, MenuWeaponSpSet, (Pointer<CCharacter> a0, Pointer<WeaponHave> a1))
    {
        if (!a0)
            return;
        if (!a1)
            return;
        if (int16_t(a1->weaponId) != 272)
            return;
        Pointer<CFrame> frame(CFrame_SearchFrame(a0->rootFrame, 0x29dd98));
        Pointer<CFrame> frame2(CFrame_SearchFrame(a0->rootFrame, 0x29dda0));
        if (!frame)
            return;
        if (!frame2)
            return;
        uint64_t fptodp2 = fptodp(asFloat(a1->whp));
        uint64_t litodp2 = litodp(int16_t(a1->maxWhp));
        int n;
        int n2;
        if (game_dpfle(fptodp2, dpmul(*Pointer<uint64_t>(0x2a1818), litodp2)))
        {
            n = 1;
            n2 = 2;
        }
        else
        {
            n = 2;
            n2 = 1;
        }
        frame->attr.drawFlags = n2;
        frame2->attr.drawFlags = n;
    }

    // float GetNowWeaponRate(WEAPON_HAVE *): a weapon's level-up rate (its ABS against its threshold).
    DC_FUNCTION(0x20cdd0, "GetNowWeaponRate__FP11WEAPON_HAVE", Float, GetNowWeaponRate, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return Float(1.0f);
        if (int16_t(a0->weaponId) != 272)
            return Float(1.0f);
        if (asFloat(a0->whp) <= asFloat(*Pointer<uint32_t>(0x2a188c)) * Float(int16_t(a0->maxWhp)))
            return Float(1.5f);
        return Float(1.0f);
    }

    // int GetWeaponMsgNo(WEAPON_HAVE *): a weapon's message number.
    DC_FUNCTION(0x22a7e0, "GetWeaponMsgNo__FP11WEAPON_HAVE", int, GetWeaponMsgNo, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        int weaponId = int16_t(a0->weaponId);
        if (weaponId < 257)
            return 999;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(weaponId));
        return int16_t(commonItemInfo->message) + 100;
    }

    // int GetWeaponMaxExp(WEAPON_HAVE *): the ABS a weapon needs to level up (the cheats' weapon level-up calls it).
    DC_FUNCTION(0x232080, "GetWeaponMaxExp__FP11WEAPON_HAVE", int, GetWeaponMaxExp, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a0->weaponId)));
        if (!weaponData)
            return 1;
        int expBase = int8_t(uint8_t(weaponData->expBase));
        for (int i = 0; turn(i < int16_t(a0->level)); i++)
            expBase += int16_t(weaponData->expPerLevel);
        if (expBase >= 1000)
            expBase = 999;
        if (expBase <= 0)
            expBase = 99;
        return expBase;
    }

    // FishRecordViewDraw(): it calls setbilinear, FrameImageDraw, FishImageIconDraw, FishRecordViewBoard.
    DC_FUNCTION(0x1f3c40, "FishRecordViewDraw__Fv", void, FishRecordViewDraw, ())
    {
        World &w = world();
        setbilinear(0);
        int n = 64;
        int n2 = 128;
        int state = w.fishRecord.state;
        if (state != 1)
        {
            if (!state)
            {
                int frames = w.fishRecord.frames;
                n = 128 - (frames << 1);
                n2 = frames << 2;
            }
        }
        else
        {
            int frames2 = w.fishRecord.frames;
            n = (frames2 << 1) + 64;
            n2 = 128 - (frames2 << 2);
        }
        if (n >= 129)
            n = 128;
        if (n < 64)
            n = 64;
        if (n2 >= 129)
            n2 = 128;
        if (n2 < 0)
            n2 = 0;
        FrameImageDraw(n, 128);
        if (!w.fishRecord.texturesEntered)
            return;
        FishImageIconDraw(80, 50, 268, n2);
        FishRecordViewBoard(156, 106, n2);
        setbilinear(1);
    }

    // FishRecordViewLoop(): it calls FishRecordViewKey, FishRecordViewDraw.
    DC_FUNCTION(0x1f3d60, "FishRecordViewLoop__Fv", int, FishRecordViewLoop, ())
    {
        int fishRecordViewKey = FishRecordViewKey();
        FishRecordViewDraw();
        return fishRecordViewKey;
    }

    // GetDefaultWeaponNo(int): a leaf (no calls).
    DC_FUNCTION(0x1f3da0, "GetDefaultWeaponNo__Fi", int, GetDefaultWeaponNo, (int a0))
    {
        return int16_t(*Pointer<uint16_t>((a0 << 1) + 0x292b98));
    }

    // IsDefaultWeapon(int): it calls GetDefaultWeaponNo.
    DC_FUNCTION(0x1f3dc0, "IsDefaultWeapon__Fi", int, IsDefaultWeapon, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return -1;
            loopTurned();
            int defaultWeaponNo = GetDefaultWeaponNo(i);
            if (defaultWeaponNo == a0 || defaultWeaponNo + 1 == a0)
                return i;
            i++;
        }
    }

    // SetNowEquipWeaponDataForMsg(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f3e50, "SetNowEquipWeaponDataForMsg__Fii", void, SetNowEquipWeaponDataForMsg, (int a0, int a1))
    {
        itemMenuMode().nowEquipKind = a0;
        itemMenuMode().nowEquipNumber = a1;
    }

    // GetNowEquipWeaponDataForMsg(int &, int &): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1f3e70, "GetNowEquipWeaponDataForMsg__FRiRi", int, GetNowEquipWeaponDataForMsg, (int a0, int a1))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(int16_t(itemMenuMode().nowEquipKind)));
        if (commonItemInfo)
            *Pointer<uint32_t>(a0) = int16_t(commonItemInfo->message);
        else
            *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a1) = int16_t(itemMenuMode().nowEquipNumber);
        return commonItemInfo.address;
    }

    // GetGradationColorInfo2(int): a leaf (no calls).
    DC_FUNCTION(0x1f3ee0, "GetGradationColorInfo2__Fi", int, GetGradationColorInfo2, (int a0))
    {
        return (a0 << 4) + 0x292cb0;
    }

    // GetWeaponNamePutX(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f96c0, "GetWeaponNamePutX__Fii", int, GetWeaponNamePutX, (int a0, int a1))
    {
        return a0 - (a1 >> 1);
    }

    // DrawWeaponStatusWaku(int, int, int, int): it calls DrawMenuSideGradation.
    DC_FUNCTION(0x1f9e40, "DrawWeaponStatusWaku__Fiiii", int, DrawWeaponStatusWaku, (int a0, int a1, int a2, int a3))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293080);
        Pointer<IntRect>(frame + 0x20)->x = a0 - 1;
        Member(IntRect, y, frame + 0x24) = a1 - 1;
        Member(IntRect, w, frame + 0x28) = a2 + 2;
        Member(IntRect, h, frame + 0x2c) = 10;
        int n = (a3 << 3) + (frame + 0) + 16;
        return DrawMenuSideGradation(frame + 0x20, n, n + 4);
    }

    // DrawWeaponVsMonster(int, int, WEAPON_HAVE *, int, int, int): it calls GetWeaponData, GetWeaponAttachStatusUp,
    // GetNowWeaponRate, fptosi, DrawWeaponStatusWaku, WepStatusVolumeDraw, DrawLimmitMax.
    DC_FUNCTION(0x1faca0, "DrawWeaponVsMonster__FiiP11WEAPON_HAVEiii", void, DrawWeaponVsMonster, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x150> frame;
        Member(ArgSpills, r9, frame + 0xcc) = a5;
        Pointer<WeaponData> weaponData(nullptr);
        if (a3 == 1)
            weaponData = Pointer<WeaponData>(GetWeaponData(a4));
        Member(DrawWeaponVsMonsterFrame, firstRowY, frame + 0xb0) = a1 + 48;
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x293160);
        Pointer<ScreenRect>(frame + 0xd0)->x = a0 + 34;
        int n = frame + 0xd4;
        Member(ScreenRect, y, uint32_t(n)) = Member(DrawWeaponVsMonsterFrame, firstRowY, frame + 0xb0);
        int n2 = frame + 0x140;
        Float base = asFloat(wepVsMonsterBarValues().base);
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x293170);
        Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n2 + 8)) = base.bits;
        int i = 0x293180;
        int i2 = frame + 0xe0;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int i4 = 0x2931b0;
        int i5 = frame + 0x110;
        int i6 = 2;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        if (!a3)
        {
            for (int i7 = 0; turn(i7 < 10); i7++)
                Pointer<DrawWeaponVsMonsterFrame>(frame + 0)->attachUps[i7] = GetWeaponAttachStatusUp(a2, i7 + 14);
        }
        if (a3 == 1)
        {
            for (int i8 = 0; turn(i8 < 10); i8++)
                Pointer<DrawWeaponVsMonsterFrame>(frame + 0)->dataValues[i8] = int16_t(weaponData->vsValues[i8]);
        }
        Float nowWeaponRate = GetNowWeaponRate(a2);
        int i9 = 0;
        for (;;)
        {
            if (i9 >= 10)
                return;
            loopTurned();
            int n3 = 0;
            Pointer<WeaponHave> weaponHave(i9 + a2);
            int n4 = weaponHave.address + 28;
            int n5 = i9 << 2;
            int n6 = frame + 0x144;
            Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) = int8_t(weaponHave->vsValues[0]) + Pointer<DrawWeaponVsMonsterFrame>(n5 + (frame + 0))->attachUps[0];
            Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) = fptosi(Float(int(Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)))) * nowWeaponRate);
            if (int(Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6))) >= 99)
            {
                n3 = 1;
                Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) = 99;
            }
            int n7 = frame + 0x148;
            Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n7)) = int8_t(Element(WeaponHave, vsValues, uint32_t(n4)));
            if (int(Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n7))) >= 99)
                Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n7)) = Float(Float::raw(0x63)).bits;
            Float f = Float(int(Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) << 6)) / Float(int(Member(DrawWeaponVsMonsterFrame, barMax, frame + 0x140)));
            fptosi(f);
            int fptosi2 = fptosi(f);
            DrawWeaponStatusWaku(Pointer<ScreenRect>(frame + 0xd0)->x, Member(ScreenRect, y, uint32_t(n)), fptosi2, n3);
            WepStatusVolumeDraw(frame + 0xd0, 64, frame + 0x140, i9 + 12, Member(ArgSpills, r9, frame + 0xcc), a3, Pointer<DrawWeaponVsMonsterFrame>(n5 + (frame + 0))->dataValues[0] - int8_t(Element(WeaponHave, vsValues, uint32_t(n4))));
            if (n3)
                DrawLimmitMax(Pointer<ScreenRect>(frame + 0xd0)->x + 30, Member(ScreenRect, y, uint32_t(n)) + 4, 128);
            Member(ScreenRect, y, uint32_t(n)) += 24;
            if (i9 == 4)
            {
                Pointer<ScreenRect>(frame + 0xd0)->x = a0 + 138;
                Member(ScreenRect, y, uint32_t(n)) = Member(DrawWeaponVsMonsterFrame, firstRowY, frame + 0xb0);
            }
            i9++;
        }
    }

    // EnableWeaponElemNone(int): it calls WhoIsWeaponEquip.
    DC_FUNCTION(0x1fbfd0, "EnableWeaponElemNone__Fi", int, EnableWeaponElemNone, (int a0))
    {
        if (WhoIsWeaponEquip(a0) == 3)
            return 1;
        if (uint32_t(a0 - 368) >= 2 && a0 != 371 && a0 != 373)
            return 0;
        return 2;
    }

    // WeaponMenuCheckElemValue(WEAPON_HAVE *, WEAPON_HAVE *): it calls EnableWeaponElemNone, SetWeaponElementStatus,
    // printf.
    DC_FUNCTION(0x1fc050, "WeaponMenuCheckElemValue__FP11WEAPON_HAVEP11WEAPON_HAVE", int, WeaponMenuCheckElemValue, (Pointer<WeaponHave> a0, int a1))
    {
        int element = int8_t(a0->element);
        if (element >= 0 && element < 5 && int8_t(*Pointer<uint8_t>(element + a1 + 23)) <= 0)
            a0->element = 5;
        if (int8_t(a0->element) == 5 && EnableWeaponElemNone(int16_t(a0->weaponId)))
            SetWeaponElementStatus(a0);
        at_104698(0x29d890);
        return at_104698(0x29d8b0);
    }

    // WeaponMenuKastumSelectUp(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fde70, "WeaponMenuKastumSelectUp__Fii", int, WeaponMenuKastumSelectUp, (int a0, int a1))
    {
        if (!a0)
            a0 = 7;
        for (;;)
        {
            if (a0 < 4)
                return 3;
            loopTurned();
            if (a1 & (1 << ((a0 - 4) & 31)))
                return a0 - 1;
            a0--;
        }
    }

    // WeaponMenuKastumSelectDown(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fded0, "WeaponMenuKastumSelectDown__Fii", int, WeaponMenuKastumSelectDown, (int a0, int a1))
    {
        for (;;)
        {
            if (a0 >= 7)
                return 0;
            loopTurned();
            if (a1 & (1 << ((a0 - 3) & 31)))
                return a0;
            a0++;
        }
    }

    // WeaponMenuActWepKey(): it calls CGamePad::Down, ComMenuSePlay, WepAttachHaveCancel.
    DC_FUNCTION(0x1ffa90, "WeaponMenuActWepKey__Fv", void, WeaponMenuActWepKey, ())
    {
        if (CGamePad_Down(0x1cbc540, 8192))
        {
            wepMenu().screen = 10;
            int boardScroll = wepMenu().boardScroll;
            wepMenu().boardCursor = (boardScroll << 2) + boardScroll + 10;
            return;
        }
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            wepMenu().screen = 11;
            wepMenu().row = 0;
            return;
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return;
        ComMenuSePlay(2);
        WepAttachHaveCancel();
    }

    // WeaponMenuTagKey(): it calls GetNowSelectWeapon, GetWeaponHoleNum, CGamePad::Down, ComMenuSePlay,
    // WeaponAllValueSet, WeaponMenuCheckEnableSetElem, WepAttachHaveCancel.
    DC_FUNCTION(0x1ffb60, "WeaponMenuTagKey__Fv", void, WeaponMenuTagKey, ())
    {
        Frame<0x130> frame;
        int n = 0;
        int n2 = frame + 0x128;
        int n3 = int16_t(*Pointer<uint16_t>(0x2a207c));
        *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(0x2a2078);
        Member(WeaponMenuTagKeyFrame, columnRows[2], uint32_t(n2 + 4)) = n3;
        if (int8_t(wepMenu().row) < 0)
            wepMenu().row = 0;
        int n4 = (int8_t(wepMenu().column) << 1) + (frame + 0) + 296;
        if (int16_t(*Pointer<uint16_t>(n4)) < int8_t(wepMenu().row))
            wepMenu().row = *Pointer<uint8_t>(n4);
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId));
        int column = int8_t(wepMenu().column);
        if (column == 2)
        {
            if (CGamePad_Down(0x1cbc540, 4096))
            {
                n = 1;
                int row = int8_t(wepMenu().row);
                if (row % 5)
                    wepMenu().row = row - 1;
                else if (wepMenu().attachPicked)
                    wepMenu().screen = 9;
                else
                    wepMenu().screen = 8;
            }
            else if (CGamePad_Down(0x1cbc540, 16384))
            {
                n = 1;
                int row2 = int8_t(wepMenu().row);
                if (row2 % 5 != 4)
                    wepMenu().row = row2 + 1;
            }
            else if (CGamePad_Down(0x1cbc540, 32768))
            {
                n = 1;
                int row3 = int8_t(wepMenu().row);
                if (row3 >= 5)
                    wepMenu().row = row3 - 5;
            }
            else if (CGamePad_Down(0x1cbc540, 64))
            {
                n = 1;
                ComMenuSePlay(2);
            }
        }
        else if (column != 1)
        {
            if (!column)
            {
                if (CGamePad_Down(0x1cbc540, 4096))
                {
                    n = 1;
                    int row4 = int8_t(wepMenu().row);
                    if (row4 > 0)
                        wepMenu().row = row4 - 1;
                    else if (wepMenu().attachPicked)
                        wepMenu().screen = 9;
                    else
                        wepMenu().screen = 8;
                }
                else if (CGamePad_Down(0x1cbc540, 16384))
                {
                    n = 1;
                    int row5 = int8_t(wepMenu().row);
                    if (row5 < int16_t(Pointer<WeaponMenuTagKeyFrame>(frame + 0)->columnRows[int8_t(wepMenu().column)]))
                        wepMenu().row = row5 + 1;
                }
                else if (CGamePad_Down(0x1cbc540, 64))
                {
                    n = 1;
                    ComMenuSePlay(2);
                }
            }
        }
        else if (CGamePad_Down(0x1cbc540, 4096))
        {
            n = 1;
            int row6 = int8_t(wepMenu().row);
            if (row6 > 0)
                wepMenu().row = row6 - 1;
            else if (wepMenu().attachPicked)
                wepMenu().screen = 9;
            else
                wepMenu().screen = 8;
        }
        else if (CGamePad_Down(0x1cbc540, 16384))
        {
            n = 1;
            int row7 = int8_t(wepMenu().row);
            if (row7 < int16_t(Pointer<WeaponMenuTagKeyFrame>(frame + 0)->columnRows[int8_t(wepMenu().column)]))
                wepMenu().row = row7 + 1;
        }
        else if (CGamePad_Down(0x1cbc540, 64))
        {
            n = 1;
            int nowSelectWeapon2 = GetNowSelectWeapon();
            WeaponAllValueSet(nowSelectWeapon2, frame + 0x30, 0);
            if (WeaponMenuCheckEnableSetElem(nowSelectWeapon2, frame + 0x30, int8_t(wepMenu().row)))
                ComMenuSePlay(2);
            else
                ComMenuSePlay(1);
        }
        if (n)
            return;
        if (CGamePad_Down(0x1cbc540, 32))
        {
            ComMenuSePlay(2);
            WepAttachHaveCancel();
            return;
        }
        if (!CGamePad_Down(0x1cbc540, 8192))
            return;
        int column2 = int8_t(wepMenu().column);
        if (column2 == 1 || !column2)
        {
            wepMenu().screen = 10;
            int n5 = wepMenu().boardScroll + 2;
            wepMenu().boardCursor = (n5 << 2) + n5;
            return;
        }
        if (column2 != 2)
            return;
        int row8 = int8_t(wepMenu().row);
        if (row8 < 5)
        {
            wepMenu().row = row8 + 5;
            return;
        }
        wepMenu().screen = 10;
        int n6 = wepMenu().boardScroll + 2;
        wepMenu().boardCursor = (n6 << 2) + n6;
    }

    // WeaponStatusBreakEnable(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20ce30, "WeaponStatusBreakEnable__FP11WEAPON_HAVE", int, WeaponStatusBreakEnable, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        if (int16_t(a0->level) >= 5)
            return 1;
        return 0;
    }

    // WeaponStatusBuildUp(WEAPON_HAVE *, int &): it calls EnableBuildUpModel.
    DC_FUNCTION(0x20ce70, "WeaponStatusBuildUp__FP11WEAPON_HAVERi", int, WeaponStatusBuildUp, (int a0, int a1))
    {
        Frame<0x40> frame;
        if (!a0)
            return 0;
        EnableBuildUpModel(frame + 0x20, a0);
        int i;
        for (i = 0; turn(int16_t(Pointer<WeaponStatusBuildUpFrame>(frame + 0)->buildUps[i * 2]) != -1 && i < 5); i++)
        {
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= i)
                return i;
            loopTurned();
            if (int16_t(Pointer<WeaponStatusBuildUpFrame>(frame + 0)->buildUps[i2 * 2 + 1]) == 1)
                ++*Pointer<uint32_t>(a1);
            i2++;
        }
    }

    // GetMenuWeaponModelData(int): a leaf (no calls).
    DC_FUNCTION(0x20d3b0, "GetMenuWeaponModelData__Fi", int, GetMenuWeaponModelData, (int a0))
    {
        return (a0 << 2) + 0x1d9edd0;
    }

    // InitMenuWeaponModelData(): it calls memset.
    DC_FUNCTION(0x20d3d0, "InitMenuWeaponModelData__Fv", int, InitMenuWeaponModelData, ())
    {
        return at_103568(0x1d9edd0, 0, 168);
    }

    // GetMenuWeaponModelInfo(int): a leaf (no calls).
    DC_FUNCTION(0x20d400, "GetMenuWeaponModelInfo__Fi", int, GetMenuWeaponModelInfo, (int a0))
    {
        return (a0 << 3) + 0x1d9ee80;
    }

    // InitMenuWeaponModelReference(): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d420, "InitMenuWeaponModelReference__Fv", void, InitMenuWeaponModelReference, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            Pointer<MenuWeaponModelRef> menuWeaponModelInfo(GetMenuWeaponModelInfo(i));
            menuWeaponModelInfo->model = -1;
            menuWeaponModelInfo->kind = -1;
            i++;
        }
    }

    // SetMenuWeaponModelReference(int, int, int): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d470, "SetMenuWeaponModelReference__Fiii", int, SetMenuWeaponModelReference, (int a0, int a1, int a2))
    {
        Pointer<MenuWeaponModelRef> menuWeaponModelInfo(GetMenuWeaponModelInfo(a0));
        menuWeaponModelInfo->model = a1;
        menuWeaponModelInfo->kind = a2;
        return menuWeaponModelInfo.address;
    }

    // GetMenuWeaponModelFrameNo(int): a leaf (no calls).
    DC_FUNCTION(0x20d4a0, "GetMenuWeaponModelFrameNo__Fi", int, GetMenuWeaponModelFrameNo, (int a0))
    {
        return Pointer<MenuWeaponModelRef>((a0 << 3) + 0x1d9ee80)->model;
    }

    // SetWeaponElementStatus(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20f680, "SetWeaponElementStatus__FP11WEAPON_HAVE", void, SetWeaponElementStatus, (Pointer<WeaponHave> a0))
    {
        int n = 0;
        int i = 1;
        for (;;)
        {
            if (i >= 5)
            {
                a0->element = n;
                return;
            }
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(n + a0.address + 23)) < int8_t(*Pointer<uint8_t>(i + a0.address + 23)))
                n = i;
            i++;
        }
    }

    // CheckWeaponOptionStatus(int): a leaf (no calls).
    DC_FUNCTION(0x20f6e0, "CheckWeaponOptionStatus__Fi", int, CheckWeaponOptionStatus, (int a0))
    {
        if (a0 & 2 && a0 & 4)
            a0 = a0 & -7;
        if (a0 & 8 && a0 & 16)
            a0 = a0 & -25;
        if (a0 & 256 && a0 & 512)
            a0 = a0 & -769;
        if (!(a0 & 1024))
            return a0;
        if (a0 & 2048)
            return a0 & -3073;
        return a0;
    }

    // IsWeaponOptionGoodOrBad(int): a leaf (no calls).
    DC_FUNCTION(0x20f770, "IsWeaponOptionGoodOrBad__Fi", int, IsWeaponOptionGoodOrBad, (int a0))
    {
        Frame<0x20> frame;
        int n = frame + 0;
        uint64_t options8To11 = weaponOptionGoodBad().options8To11;
        Float options12To13 = asFloat(weaponOptionGoodBad().options12To13);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293c60);
        *Pointer<uint64_t>(n + 16) = options8To11;
        *Pointer<uint32_t>(n + 24) = options12To13.bits;
        return int16_t(*Pointer<uint16_t>((a0 << 1) + (frame + 0)));
    }

    // DefaultWeaponOptionSet(int): it calls GetWeaponData.
    DC_FUNCTION(0x20f7b0, "DefaultWeaponOptionSet__Fi", int, DefaultWeaponOptionSet, (int a0))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(a0));
        if (!weaponData)
            return 1;
        return int16_t(weaponData->statusFlags);
    }

    // LocalWeaponDataChange(char *, int, int, int): it calls printf, rand.
    DC_ROUTINE(0x20fbe0, "LocalWeaponDataChange__FPciii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20fc24: goto L20fc24;
        case 0x20fc34: goto L20fc34;
        case 0x20fc50: goto L20fc50;
        case 0x20fc74: goto L20fc74;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e1f0;
            if (call.callGuest(8, 0x104698, 0x20fc24)) // printf
                return;
        L20fc24:
        }
        else
        {
            if (call.callGuest(8, 0x1046f8, 0x20fc34)) // rand
                return;
        L20fc34:
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[16].uw[0]);
            if (r[16].ud[0] == 0)
            {
                call.ctx->pc = 0x20fc40; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[18].ud[0] = call.ctx->hi;
            if (call.callGuest(8, 0x1046f8, 0x20fc50)) // rand
                return;
        L20fc50:
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[19].uw[0]);
            if (r[19].ud[0] == 0)
            {
                call.ctx->pc = 0x20fc5c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->hi;
            r[4].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
            r[5] = {};
            goto L20fca8;
            for (;;)
            {
            L20fc74:
                if (r[5].ud[0] == r[18].ud[0])
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                    byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[3].uw[0] - r[4].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                    if (sd(r[3].ud[0]) >= 0)
                        goto L20fcb4;
                    byte(call, r[17].uw[0]) = static_cast<uint8_t>(0);
                    goto L20fcb4;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L20fca8:
                r[3].ud[0] = sd(r[5].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20fc74))
                    return;
            }
        }
    L20fcb4:
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x20fbe0, 0x20fc24, 0x20fc34, 0x20fc50, 0x20fc74);

    // GetWeaponMsgNo2(int): it calls GetCommonItemInfo.
    DC_FUNCTION(0x22a840, "GetWeaponMsgNo2__Fi", int, GetWeaponMsgNo2, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (commonItemInfo)
            return int16_t(commonItemInfo->message);
        return 0;
    }

    // DrawWepAttach(int, int, WEAPON_HAVE *, int, int): it calls GetWeaponHoleNum, RetCTex, fptosi, DrawMenu2DSprite,
    // GetAttachVolumeForMsg, DrawAttachNumberOrWeapon.
    DC_FUNCTION(0x22a880, "DrawWepAttach__FiiP11WEAPON_HAVEii", int, DrawWepAttach, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4))
    {
        Frame<0xd0> frame;
        int n = a0;
        int weaponHoleNum = GetWeaponHoleNum(int16_t(a2->weaponId));
        int n2 = weaponHoleNum;
        if (n2 <= 0)
            return weaponHoleNum;
        int i = 0;
        for (;;)
        {
            if (i >= n2)
                return weaponHoleNum;
            loopTurned();
            int n3 = i << 5;
            int itemId = int16_t(Pointer<AttachList>(n3 + a2.address + 40)->itemId);
            if (itemId >= 81)
            {
                int retCTex = RetCTex(int16_t(itemId), frame + 0xc8, frame + 0xcc);
                int n4 = *Pointer<uint32_t>(frame + 0xcc);
                Pointer<IntRect>(frame + 0xa0)->x = *Pointer<uint32_t>(frame + 0xc8);
                Member(IntRect, y, frame + 0xa4) = n4;
                Member(IntRect, w, frame + 0xa8) = 32;
                Member(IntRect, h, frame + 0xac) = 32;
                Pointer<IntRect>(frame + 0xb0)->x = n;
                Member(IntRect, y, frame + 0xb4) = a1;
                Member(IntRect, w, frame + 0xb8) = fptosi(32.0f);
                Member(IntRect, h, frame + 0xbc) = fptosi(32.0f);
                DrawMenu2DSprite(retCTex, frame + 0xb0, frame + 0xa0, a4);
                int attachVolumeForMsg = GetAttachVolumeForMsg(a2.address + n3 + 40);
                if (itemId == 90)
                    attachVolumeForMsg = int16_t(Member(AttachList, weaponId, uint32_t(n3 + a2.address + 42)));
                DrawAttachNumberOrWeapon(n, a1, 0, 640, itemId, attachVolumeForMsg, a4, 0);
            }
            weaponHoleNum = fptosi(Float(n) + 42.0f);
            n = weaponHoleNum;
            i++;
        }
    }

    // GetWeaponHoleNum(int): it calls GetCommonItemInfo, GetWeaponData.
    DC_FUNCTION(0x231f10, "GetWeaponHoleNum__Fi", int, GetWeaponHoleNum, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return 0;
        if (int8_t(commonItemInfo->kind) != 2)
            return 0;
        int weaponData = GetWeaponData(a0);
        if (!weaponData)
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return i;
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(i2 + weaponData + 11)) > 0)
                i++;
            i2++;
        }
    }

    // GetNowWeaponAttachNum(WEAPON_HAVE *): it calls GetWeaponData.
    DC_FUNCTION(0x231fd0, "GetNowWeaponAttachNum__FP11WEAPON_HAVE", int, GetNowWeaponAttachNum, (Pointer<WeaponHave> a0))
    {
        int i = 0;
        if (!a0)
            return 0;
        int weaponData = GetWeaponData(int16_t(a0->weaponId));
        if (weaponData)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                if (int8_t(*Pointer<uint8_t>(i2 + weaponData + 11)) > 0 && int16_t(Pointer<AttachList>((i2 << 5) + a0.address + 40)->itemId) >= 81)
                    i++;
            }
        }
        return i;
    }
}
