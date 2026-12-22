// The weapon menu's attach mode: the keys that move between its three columns and hand the rest to the screen in front.
// A word it clears each frame left guest RAM for the native world (world.h: weaponMenuAttachClear); this routine is its
// only reader and writer. The menu's own state stays in guest RAM (0x1D9EA72: the screen, 0x1D9EBE8: the column,
// 0x1D9EBE9: the row). The menu's weapon models (EnterWeaponModel, WeaponModelBuildFunc): their build buffer is native
// (world.h: weaponModelBuildBuffer); the effect read buffer after them is too (weaponEffectReadBuf); the menu's texture
// block is native too (menuTexBlock); the icons' texture is native (world.h: weaponIconTexture).
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x1ff850, "WeaponMenuAttachModeKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ff8bc: goto right;
        case 0x1ff908: goto left;
        case 0x1ff9a8: goto keys;
        case 0x1ff9fc:
        case 0x1ffa0c:
        case 0x1ffa1c:
        case 0x1ffa2c: goto screenDone;
        case 0x1ffa60: goto held;
        case 0x1ffa74: goto done;
        default: break;
        }
        call.open(0x40, saves);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        for (const uint32_t s : {8u, 0xau, 9u, 0xbu})
        {
            r[3].ud[0] = s;
            if (r[4].ud[0] == r[3].ud[0])
                goto columns;
        }
        goto keys;
    columns:
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, kDown, 0x1ff8bc)) // CGamePad::Down
            return;
    right:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column))) + 1);
            wepMenu(call.ram).column = static_cast<uint8_t>(r[2].ud[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
            r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).column = static_cast<uint8_t>(0);
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 5;
        if (call.callGuest(8, kDown, 0x1ff908))
            return;
    left:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column))) - 1);
            wepMenu(call.ram).column = static_cast<uint8_t>(r[3].ud[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
            if (static_cast<int64_t>(r[3].ud[0]) < 0)
            {
                r[3].ud[0] = 2;
                wepMenu(call.ram).column = static_cast<uint8_t>(2);
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
        if (r[16].ud[0] != r[5].ud[0])
        {
            {
                // The columns' row counts (three words from 0x293308) at sp + 0x30.
                r[2].ud[0] = 0x290000;
                r[4].ud[0] = sx(0x293308);
                r[3].ud[0] = sx(call.sp() + 0x30);
                r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
                fu[0] = *Ptr<uint32_t>{call.ram, r[4].uw[0] + 8};
                *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
                *Ptr<uint32_t>{call.ram, r[3].uw[0] + 8} = fu[0];
                r[2].ud[0] = sx((r[5].uw[0] << 2) + call.sp());
                r[4].ud[0] = sx(r[2].uw[0] + 0x30);
                r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[4].uw[0]});
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < static_cast<int64_t>(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).row = static_cast<uint8_t>(r[2].ud[0]);
                }
            }
            r[4] = r[0];
            if (call.callGuest(8, kSe, 0x1ff9a8)) // ComMenuSePlay
                return;
        }
    keys:
        r[1].ud[0] = 0x1da0000;
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        world().weaponMenuAttachClear = 0;
        r[3].ud[0] = 0xa;
        if (r[16].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x200540, 0x1ffa2c)) // WeaponMenuAttachKey
                return;
        }
        else
        {
            r[3].ud[0] = 9;
            if (r[16].ud[0] == r[3].ud[0])
            {
                if (call.callGuest(8, 0x200120, 0x1ffa1c)) // WeaponMenuAttachWepKey
                    return;
                goto screenDone;
            }
            r[3].ud[0] = 0xb;
            if (r[16].ud[0] == r[3].ud[0])
            {
                if (call.callGuest(8, 0x1ffb60, 0x1ffa0c)) // WeaponMenuTagKey
                    return;
                goto screenDone;
            }
            r[3].ud[0] = 8;
            if (r[16].ud[0] == r[3].ud[0])
                if (call.callGuest(8, 0x1ffa90, 0x1ff9fc)) // WeaponMenuActWepKey
                    return;
        }
    screenDone:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
            if (r[16].ud[0] == r[3].ud[0])
                goto done;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, kDown, 0x1ffa60))
            return;
    held:
        if (r[2].ud[0] == 0)
        {
            r[4] = r[0];
            if (call.callGuest(8, kSe, 0x1ffa74))
                return;
        }
    done:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1ff850, 0x1ff8bc, 0x1ff908, 0x1ff9a8, 0x1ff9fc, 0x1ffa0c, 0x1ffa1c, 0x1ffa2c, 0x1ffa60, 0x1ffa74);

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
    DC_ROUTINE(0x20d930, "WeaponModelBuildFunc__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                     {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                     {16, 0}};
        constexpr uint32_t kPrintf = 0x104698, kData = 0x20d3b0, kPath = 0x1b7250, kPack = 0x139890,
                           kReference = 0x20d470, kWeapons = 0x1d90410;
        // printf(text, a1).
        const auto print = [&](uint32_t text, uint32_t ret) {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(text);
            return call.callGuest(8, kPrintf, ret);
        };
        // BtGetWeaponNamePath2(sp + 0xB0, sp + 0xD0, chara, kind).
        const auto path = [&](uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6] = r[17];
            return call.callGuest(8, kPath, ret);
        };
        // CCharacter::LoadPackData3(r4, the pack (r5), sp + 0xD0, the weapon buffer, the block, it again, 1, 0).
        const auto pack = [&](uint32_t ret) {
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[2].ud[0] = 0x1d90000;
            r[7].ud[0] = sx(kWeapons);
            r[8] = r[16];
            r[2].ud[0] = 0x1d90000;
            r[9].ud[0] = sx(kWeapons);
            r[10].ud[0] = 1;
            r[11] = {};
            return call.callGuest(8, kPack, ret);
        };
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
        };
        switch (call.from)
        {
        case 0x20d970: goto started;
        case 0x20d978: goto reset;
        case 0x20d9ac: goto deleted;
        case 0x20d9bc: goto cleaned;
        case 0x20d9d4: goto loaded;
        case 0x20d9e8: goto logged;
        case 0x20da28: goto defaulted;
        case 0x20da3c: goto data0;
        case 0x20da58: goto path0;
        case 0x20da8c: goto pack0;
        case 0x20da98: goto data1;
        case 0x20dab4: goto path1;
        case 0x20dae8: goto slots;
        case 0x20daf4: goto slot;
        case 0x20db20: case 0x20db4c: case 0x20db78: goto slotNext;
        case 0x20db90: goto info;
        case 0x20db98: goto infoGot;
        case 0x20dbb8: goto shared;
        case 0x20dbe4: goto kindData;
        case 0x20dc08: goto slotNext;
        case 0x20dc28: goto kindPath;
        case 0x20dc68: goto kindPack;
        case 0x20dc7c: goto kindSet;
        case 0x20dcb0: goto aligned;
        case 0x20dcc8: goto log2;
        case 0x20dcdc: goto log3;
        case 0x20dcf4: goto log4;
        case 0x20dd1c: goto log5;
        case 0x20dd30: goto out;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (print(0x29df50, 0x20d970)) // "weapon model build func start\n"
            return;
    started:
        if (call.callGuest(8, 0x20d420, 0x20d978)) // InitMenuWeaponModelReference
            return;
    reset:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x293a80);
        r[4].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        sq(call.ram, r[4].uw[0], &r[3]);
        *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x94) = r[16].uw[0];
        textures();
        r[5] = r[16];
        if (call.callGuest(8, 0x133700, 0x20d9ac)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        textures();
        if (call.callGuest(8, 0x133a60, 0x20d9bc)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        textures();
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1340c0, 0x20d9d4)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        r[5].ud[0] = sx(w.weaponModelBuildBuffer);
        if (print(0x29df70, 0x20d9e8)) // "modelbuildbuffer = %p\n"
            return;
    logged:
        r[1].ud[0] = 0x1d90000;
        menuExCashBuffer(call.ram).base = w.weaponModelBuildBuffer;
        menuExCashBuffer(call.ram).size = 0xec00;
        menuExCashBuffer(call.ram).used = 0;
        r[3].ud[0] = sx(world().menuUserStatus);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[22].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[4] = r[17];
        if (call.callGuest(8, 0x1f3da0, 0x20da28)) // GetDefaultWeaponNo
            return;
    defaulted:
        r[23] = r[2];
        r[18].ud[0] = 2;
        r[4] = {};
        if (call.callGuest(8, kData, 0x20da3c)) // GetMenuWeaponModelData
            return;
    data0:
        r[19] = r[2];
        r[7] = {};
        if (path(0x20da58))
            return;
    path0:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(0x1d91630);
        r[5].ud[0] = sx(word(call, r[19].uw[0]));
        if (pack(0x20da8c))
            return;
    pack0:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kData, 0x20da98))
            return;
    data1:
        r[19] = r[2];
        r[7].ud[0] = 1;
        if (path(0x20dab4))
            return;
    path1:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(0x1d927e0);
        r[5].ud[0] = sx(word(call, r[19].uw[0]));
        if (pack(0x20dae8))
            return;
    slots:
        r[19] = {};
        goto slotTest;
        for (;;)
        {
        slot:
            r[2].ud[0] = sx(r[22].uw[0] + (((r[19].uw[0] << 5) - r[19].uw[0]) << 3));
            if (r[2].ud[0] == 0)
            {
                r[4] = r[19];
                r[5].ud[0] = sx(0xfffffffe);
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, kReference, 0x20db20)) // SetMenuWeaponModelReference
                    return;
            }
            else
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0]))));
                r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[5].ud[0] = sx(0xfffffffe);
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, kReference, 0x20db4c))
                        return;
                    goto slotNext;
                }
                r[20].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
                r[1].ud[0] = r[20].ud[0] < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[5] = r[20];
                    r[6] = r[20];
                    if (call.callGuest(8, kReference, 0x20db78))
                        return;
                    goto slotNext;
                }
                r[21] = {};
                r[4] = {};
                goto infoTest;
                for (;;)
                {
                info:
                    if (call.callGuest(8, 0x20d400, 0x20db98)) // GetMenuWeaponModelInfo
                        return;
                infoGot:
                    r[6].ud[0] = sx(DC_FIELD(MenuWeaponModelRef, kind, call.ram, r[2].uw[0]));
                    if (r[6].ud[0] != r[20].ud[0])
                    {
                        r[4].ud[0] = sx(r[4].uw[0] + 1);
                    }
                    else
                    {
                        r[21].ud[0] = 1;
                        r[4] = r[19];
                        r[5].ud[0] = sx(DC_FIELD(MenuWeaponModelRef, model, call.ram, r[2].uw[0]));
                        if (call.callGuest(8, kReference, 0x20dbb8))
                            return;
                        goto shared;
                    }
                infoTest:
                    r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x20db90))
                        return;
                }
            shared:
                if (r[21].ud[0] == 0)
                {
                    r[4] = r[20];
                    if (call.callGuest(8, kData, 0x20dbe4))
                        return;
                kindData:
                    r[21] = r[2];
                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[5] = r[20];
                        if (print(0x29df90, 0x20dc08)) // "%d pack data is NULL\n"
                            return;
                        goto slotNext;
                    }
                    r[7] = r[20];
                    if (path(0x20dc28))
                        return;
                kindPath:
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(0x1d91630);
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(word(call, r[21].uw[0]));
                    if (pack(0x20dc68))
                        return;
                kindPack:
                    r[4] = r[19];
                    r[5] = r[18];
                    r[6] = r[20];
                    if (call.callGuest(8, kReference, 0x20dc7c))
                        return;
                kindSet:
                    r[18].ud[0] = sx(r[18].uw[0] + 1);
                }
            }
        slotNext:
            r[19].ud[0] = sx(r[19].uw[0] + 1);
        slotTest:
            r[2].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20daf4))
                return;
        }
        r[1].ud[0] = 0xec010;
        r[2].ud[0] = sx(w.weaponModelBuildBuffer + r[1].uw[0]);
        world().weaponEffectReadBuf = r[2].uw[0];
        r[4].ud[0] = sx(world().weaponEffectReadBuf);
        if (call.callGuest(8, 0x22bc00, 0x20dcb0)) // MenuCalcBufAlignment
            return;
    aligned:
        world().weaponEffectReadBuf = r[2].uw[0];
        r[5].ud[0] = sx(world().readBuffer);
        if (print(0x29dfb0, 0x20dcc8)) // "read buffer           = %p\n"
            return;
    log2:
        r[5].ud[0] = sx(w.weaponModelBuildBuffer);
        if (print(0x29dfd0, 0x20dcdc)) // "model build buffer    = %p\n"
            return;
    log3:
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(menuExCashBuffer(call.ram).size);
        if (print(0x29dff0, 0x20dcf4)) // "WeaponBuffer Size     = %d\n"
            return;
    log4:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(menuExCashBuffer(call.ram).used << 4);
        r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (print(0x29e010, 0x20dd1c)) // "WeaponBuffer address  = %p\n"
            return;
    log5:
        r[5].ud[0] = sx(world().weaponEffectReadBuf);
        if (print(0x29e030, 0x20dd30)) // "WepMenuEffectReadBuf = %p\n"
            return;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x20d930, 0x20d970, 0x20d978, 0x20d9ac, 0x20d9bc, 0x20d9d4, 0x20d9e8, 0x20da28, 0x20da3c, 0x20da58,
               0x20da8c, 0x20da98, 0x20dab4, 0x20dae8, 0x20daf4, 0x20db20, 0x20db4c, 0x20db78, 0x20db90, 0x20db98,
               0x20dbb8, 0x20dbe4, 0x20dc08, 0x20dc28, 0x20dc68, 0x20dc7c, 0x20dcb0, 0x20dcc8, 0x20dcdc, 0x20dcf4,
               0x20dd1c, 0x20dd30);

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
    DC_ROUTINE(0x1f92d0, "DrawWepVolumeDisplay__FiiP11WEAPON_HAVEi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1f931c: goto L1f931c;
        case 0x1f933c: goto L1f933c;
        case 0x1f93ec: goto L1f93ec;
        case 0x1f942c: goto L1f942c;
        case 0x1f9468: goto L1f9468;
        case 0x1f9484: goto L1f9484;
        case 0x1f94d0: goto L1f94d0;
        case 0x1f9514: goto L1f9514;
        case 0x1f9494: goto L1f9494;
        default: break;
        }
        call.open(0x220, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[6].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x1f931c)) // GetWeaponData
            return;
    L1f931c:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6] = {};
            if (call.callGuest(8, 0x225b60, 0x1f933c)) // WeaponAllValueSet
                return;
        L1f933c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = 0x110;
            r[22].ud[0] = sx(call.sp() + 0x1b4);
            DC_MEMBER(IntRect, y, call.ram, r[22].uw[0]) = 0xcc;
            r[4].ud[0] = 0x10;
            r[23].ud[0] = sx(call.sp() + 0x1b8);
            DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]) = r[4].uw[0];
            r[30].ud[0] = sx(call.sp() + 0x1bc);
            DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]) = r[4].uw[0];
            r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]));
            r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[21].uw[0];
            r[17].ud[0] = sx(call.sp() + 0x1c4);
            DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = r[3].uw[0];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293040;
            r[3].ud[0] = sx(call.sp() + 0x1d0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[19].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x210) = 0xe0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x214) = r[3].uw[0];
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x218) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x21c) = r[4].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x200) = r[21].uw[0];
                r[2].ud[0] = sx(r[20].uw[0] - 0x10);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x204) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x208) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x20c) = r[4].uw[0];
                r[4].ud[0] = sx(w.charaFaceTexture);
                r[5].ud[0] = sx(call.sp() + 0x200);
                r[6].ud[0] = sx(call.sp() + 0x210);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x1f93ec)) // DrawMenu2DSprite
                    return;
            }
        L1f93ec:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293050;
            r[3].ud[0] = sx(call.sp() + 0x1e0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, attack, call.ram, call.sp() + 0xb4)));
            DC_MEMBER(DrawWepVolumeDisplayFrame, values[0], call.ram, call.sp() + 0x1e0) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, endurance, call.ram, call.sp() + 0xb6)));
            DC_MEMBER(DrawWepVolumeDisplayFrame, values[1], call.ram, call.sp() + 0x1e4) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, speed, call.ram, call.sp() + 0xb8)));
            DC_MEMBER(DrawWepVolumeDisplayFrame, values[2], call.ram, call.sp() + 0x1e8) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, magic, call.ram, call.sp() + 0xba)));
            DC_MEMBER(DrawWepVolumeDisplayFrame, values[3], call.ram, call.sp() + 0x1ec) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x20cdd0, 0x1f942c)) // GetNowWeaponRate
                return;
        L1f942c:
            f[20] = f[0];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293060;
            r[3].ud[0] = sx(call.sp() + 0x1f0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, attackMax, call.ram, r[16].uw[0])));
            DC_MEMBER(DrawWepVolumeDisplayFrame, maxima[0], call.ram, call.sp() + 0x1f0) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, magicMax, call.ram, r[16].uw[0])));
            DC_MEMBER(DrawWepVolumeDisplayFrame, maxima[3], call.ram, call.sp() + 0x1fc) = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWepVolumeDisplayFrame, maxima[0], call.ram, call.sp() + 0x1f0));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x1f9468)) // fptosi
                return;
        L1f9468:
            DC_MEMBER(DrawWepVolumeDisplayFrame, maxima[0], call.ram, call.sp() + 0x1f0) = r[2].uw[0];
            r[16].ud[0] = sx(call.sp() + 0x1fc);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWepVolumeDisplayFrame, maxima[3], call.ram, r[16].uw[0]));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x1f9484)) // fptosi
                return;
        L1f9484:
            DC_MEMBER(DrawWepVolumeDisplayFrame, maxima[3], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[16] = {};
            goto L1f9534;
            for (;;)
            {
            L1f9494:
                r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                r[3].ud[0] = sx(DC_ELEMENT(DrawWepVolumeDisplayFrame, maxima, call.ram, r[2].uw[0] + 0x1f0));
                r[19].ud[0] = sx(r[2].uw[0] + 0x1e0);
                r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_ELEMENT(DrawWepVolumeDisplayFrame, values, call.ram, r[19].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    DC_ELEMENT(DrawWepVolumeDisplayFrame, values, call.ram, r[19].uw[0]) = r[3].uw[0];
                }
                r[4].ud[0] = sx(world().wepStatusTexture);
                r[5].ud[0] = sx(call.sp() + 0x1c0);
                r[6].ud[0] = sx(call.sp() + 0x1b0);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x1f94d0)) // DrawMenu2DSprite
                    return;
            L1f94d0:
                r[3].ud[0] = sx(DC_MEMBER(ScreenRect, width, call.ram, call.sp() + 0x1d8));
                r[5].ud[0] = sx(((DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) + DC_MEMBER(IntRect, w, call.ram, r[23].uw[0])) + ((r[3].uw[0] << 1) + r[3].uw[0])) - 0x2);
                r[2].ud[0] = sx(DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]));
                r[6].ud[0] = sx(r[2].uw[0] + 0x2);
                r[4].ud[0] = sx(DC_ELEMENT(DrawWepVolumeDisplayFrame, values, call.ram, r[19].uw[0]));
                r[7].ud[0] = sx(world().wepStatusTexture);
                r[8].ud[0] = sx(call.sp() + 0x1d0);
                r[9].ud[0] = 1;
                r[10] = r[18];
                if (call.callGuest(8, 0x217dc0, 0x1f9514)) // DrawMenuNumber
                    return;
            L1f9514:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]));
                DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]) + r[4].uw[0];
                r[3].ud[0] = sx(DC_MEMBER(IntRect, y, call.ram, r[22].uw[0]) + r[4].uw[0]);
                DC_MEMBER(IntRect, y, call.ram, r[22].uw[0]) = r[3].uw[0];
            L1f9534:
                r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f9494))
                    return;
            }
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x220, saves);
    }
    DC_RESUMES(0x1f92d0, 0x1f931c, 0x1f933c, 0x1f93ec, 0x1f942c, 0x1f9468, 0x1f9484, 0x1f94d0, 0x1f9514, 0x1f9494);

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
    DC_ROUTINE(0x1f3fe0, "DrawDngYesNoDialog__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1f4050: goto L1f4050;
        case 0x1f4038: goto L1f4038;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[6];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[4].uw[0];
        r[17].ud[0] = sx(call.sp() + 0x54);
        DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]) = r[5].uw[0];
        r[4].ud[0] = 0x60;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[4].uw[0];
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
        r[18].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[3].uw[0];
        r[16] = {};
        goto L1f406c;
        for (;;)
        {
        L1f4038:
            r[4].ud[0] = sx(w.btStatus2Texture);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x1f4050)) // DrawMenu2DSprite
                return;
        L1f4050:
            DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[17].uw[0]) + 0x1c;
            r[3].ud[0] = sx(DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) + 0x20);
            DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = r[3].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1f406c:
            r[3].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f4038))
                return;
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1f3fe0, 0x1f4050, 0x1f4038);

    // void InitWeaponSelect(int, int): the weapon select set up: the character's weapons, the scroll
    // (weaponSelectScroll, weaponSelectSpeed), the models.
    DC_ROUTINE(0x1fc750, "InitWeaponSelect__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fc788: goto L1fc788;
        case 0x1fc804: goto L1fc804;
        case 0x1fc860: goto L1fc860;
        case 0x1fc82c: goto L1fc82c;
        case 0x1fc8e4: goto L1fc8e4;
        case 0x1fc9f0: goto L1fc9f0;
        case 0x1fca00: goto L1fca00;
        case 0x1fca30: goto L1fca30;
        case 0x1fca64: goto L1fca64;
        case 0x1fca70: goto L1fca70;
        case 0x1fcac8: goto L1fcac8;
        case 0x1fcae4: goto L1fcae4;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[17] = r[5];
        r[4].ud[0] = sx(world().menuUserStatus);
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1d9ea84;
        r[6].ud[0] = 1;
        r[7].ud[0] = 2;
        if (call.callGuest(8, 0x22e740, 0x1fc788)) // InitPersonalBoardMode
            return;
    L1fc788:
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).openMode = static_cast<uint16_t>(r[16].uw[0]);
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).screen = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).character = static_cast<uint8_t>(r[17].uw[0]);
        r[2].ud[0] = 2;
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[16].ud[0] != r[2].ud[0])
            {
                if (r[16].ud[0] != 0)
                {
                    goto L1fc7ec;
                }
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1da0000;
                r[2].ud[0] = 0x1d9eab4;
                w.menuHaveData = r[2].uw[0];
                goto L1fc7ec;
            }
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).step = static_cast<uint16_t>(0);
        }
    L1fc7ec:
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).stepFrames = 0;
        r[4].ud[0] = sx(w.menuModelBuffer);
        r[5] = r[17];
        if (call.callGuest(8, 0x20d1d0, 0x1fc804)) // StartReadWepMDS
            return;
    L1fc804:
        w.menuWeaponModelRead = 0;
        r[3].ud[0] = sx(world().menuUserStatus);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) + 0x450c);
        w.menuWeapon = r[2].uw[0];
        r[16] = {};
        goto L1fc874;
        for (;;)
        {
        L1fc82c:
            r[18].ud[0] = sx(((r[16].uw[0] << 5) - r[16].uw[0]) << 3);
            r[4].ud[0] = sx(w.menuWeapon + r[18].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[4].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5] = {};
                r[6].ud[0] = 0xf8;
                if (call.callGuest(8, 0x103568, 0x1fc860)) // memset
                    return;
            L1fc860:
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx(w.menuWeapon + r[18].uw[0]);
                DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1fc874:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fc82c))
                return;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[17].uw[0] + world().menuUserStatus) + 0x4340)));
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1fc8b8;
        }
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).weaponSlot = static_cast<uint8_t>(0);
    L1fc8b8:
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = 0x436b0000u;
        r[2].ud[0] = 0x43250000;
        r[1].ud[0] = 0x1d90000;
        world().sysCur.y = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).character = static_cast<uint8_t>(r[17].uw[0]);
        r[4] = {};
        goto L1fc958;
        for (;;)
        {
        L1fc8e4:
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
            r[3].ud[0] = 0x41600000;
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x292b58u + r[5].uw[0]);
            DC_MEMBER(SysCharaSlot, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1fc958:
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fc8e4))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        r[2].ud[0] = 0xd6;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(0xe8u - r[3].uw[0]);
        w.weaponSelectScroll = bozo::ps2f::fromInt(r[2].uw[0]);
        f[1] = bozo::fmul(call.ctx, 0x41800000u, bozo::ps2f::fromInt(0 - r[4].uw[0]));
        w.weaponSelectSpeed = bozo::fadd(call.ctx, 0x40000000u, f[1]);
        f[0] = gpWord(call, -0x7f50);
        w.weaponSelectWave = f[0];
        r[1].ud[0] = 0x1da0000;
        wepMenu(call.ram).stepMessage = static_cast<uint8_t>(0xffffffff);
        r[1].ud[0] = 0x1db0000;
        menuWepLevelUp(call.ram).buildModelFlag = static_cast<uint8_t>(0);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x1fc9f0)) // ClsMes::Preset
            return;
    L1fc9f0:
        r[4].ud[0] = sx(w.menuLanguage);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x1fca00)) // GetMenuCommonFontW
            return;
    L1fca00:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cellW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberZero = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberNarrow = 0;
        r[4].ud[0] = sx(w.menuLanguage);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x1fca30)) // GetMenuCommonFontW
            return;
    L1fca30:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cellW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).frameStyle = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).shiftPunct = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(atoraNameMes(call.ram).glyphBuf);
        r[5] = {};
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x103568, 0x1fca64)) // memset
            return;
    L1fca64:
        r[4] = {};
        goto L1fca9c;
        for (;;)
        {
        L1fca70:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69b0u + r[5].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69d8u + r[5].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1fca9c:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fca70))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).maxCols = 0x10;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x1fcac8)) // ClsMes::Preset
            return;
    L1fcac8:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d903f0;
        if (call.callGuest(8, 0x20b5a0, 0x1fcae4)) // MenuClsMes::InitData
            return;
    L1fcae4:
        r[4].ud[0] = 0x10;
        r[1].ud[0] = 0x1d90000;
        word(call, menuMes(call.ram).windowPtr + 0x2c) = r[4].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(menuMes(call.ram).windowPtr);
        word(call, r[3].uw[0] + 0x30) = r[4].uw[0];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1fc750, 0x1fc788, 0x1fc804, 0x1fc860, 0x1fc82c, 0x1fc8e4, 0x1fc9f0, 0x1fca00, 0x1fca30, 0x1fca64,
               0x1fca70, 0x1fcac8, 0x1fcae4);

    // void ExitWeaponMenuSelect(): the weapon select left: its models freed, the menu's weapon kept.
    DC_ROUTINE(0x1fcb20, "ExitWeaponMenuSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1fcb5c: goto L1fcb5c;
        case 0x1fcb70: goto L1fcb70;
        case 0x1fcb80: goto L1fcb80;
        case 0x1fcb88: goto L1fcb88;
        case 0x1fcc1c: goto L1fcc1c;
        case 0x1fcc68: goto L1fcc68;
        case 0x1fcc9c: goto L1fcc9c;
        case 0x1fcd1c: goto L1fcd1c;
        case 0x1fcd68: goto L1fcd68;
        case 0x1fcd78: goto L1fcd78;
        case 0x1fcdc0: goto L1fcdc0;
        case 0x1fcdd8: goto L1fcdd8;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().menuUserStatus)));
        r[2].ud[0] = sx(w.menuMode);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(w.menuWeaponModel);
                r[6].ud[0] = sx(w.menuModelBuffer);
                if (call.callGuest(8, 0x20dd60, 0x1fcb5c)) // DngWeaponEquipModelBuild
                    return;
            }
        }
    L1fcb5c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(w.menuWeaponModel);
        if (call.callGuest(8, 0x133700, 0x1fcb70)) // CTextureManager::DeleteTextureBlock
            return;
    L1fcb70:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x1fcb80)) // CTextureManager::CleanUpTextureList
            return;
    L1fcb80:
        if (call.callGuest(8, 0x1f58a0, 0x1fcb88)) // BtlMenuTexBlockEnter
            return;
    L1fcb88:
        world().battleMenuFlag = 0x12;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cols = 0x46;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).rows = 0xa;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lineCount = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).textWidthPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).textHeightPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fade = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fadeIn = 1;
        r[1].ud[0] = 0x1da0000;
        f[0] = commonMenuMes3(call.ram).textSpeedNormal;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).textSpeed = f[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageEnd = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).shownChars = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).entriesDone = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageStart = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageLast = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x14f590, 0x1fcc1c)) // ClsMes::InitMesWinTbl
            return;
    L1fcc1c:
        r[1].ud[0] = 0x1da0000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).clutDefault = commonMenuMes3(call.ram).clutNow;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).waitFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageAutoFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).alpha = r[2].uw[0];
        r[5] = {};
        goto L1fcc84;
        for (;;)
        {
        L1fcc68:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da51f0u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1fcc84:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fcc68))
                return;
        }
        r[4] = {};
        goto L1fccb4;
        for (;;)
        {
        L1fcc9c:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da5218u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1fccb4:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fcc9c))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).number = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberZero = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberNarrow = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).extraW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).extraH = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cursorLine = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cursorY = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cursorOnly = 0;
        r[4] = {};
        goto L1fcd48;
        for (;;)
        {
        L1fcd1c:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da5260u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da5264u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1fcd48:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fcd1c))
                return;
        }
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x1fcd68)) // ClsMes::Preset
            return;
    L1fcd68:
        r[4].ud[0] = sx(w.menuLanguage);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x1fcd78)) // GetMenuCommonFontW
            return;
    L1fcd78:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cellW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cellH = 0x16;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberNarrow = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberZero = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberNarrow = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).shiftPunct = 0;
        r[4].ud[0] = sx(w.menuLanguage);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x1fcdc0)) // GetMenuCommonFontW
            return;
    L1fcdc0:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cellW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).numberNarrow = 0;
        if (call.callGuest(8, 0x1f7200, 0x1fcdd8)) // ForBackMenu
            return;
    L1fcdd8:
        world().battleMenuFlag = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1fcb20, 0x1fcb5c, 0x1fcb70, 0x1fcb80, 0x1fcb88, 0x1fcc1c, 0x1fcc68, 0x1fcc9c, 0x1fcd1c, 0x1fcd68,
               0x1fcd78, 0x1fcdc0, 0x1fcdd8);

    // void WeaponMenuSelect(): the weapon select's frame: its keys, the scroll, the weapon equipped.
    DC_ROUTINE(0x1fcdf0, "WeaponMenuSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1fce5c: goto L1fce5c;
        case 0x1fce98: goto L1fce98;
        case 0x1fcec8: goto L1fcec8;
        case 0x1fced4: goto L1fced4;
        case 0x1fcf18: goto L1fcf18;
        case 0x1fd550: goto L1fd550;
        case 0x1fcfc0: goto L1fcfc0;
        case 0x1fd01c: goto L1fd01c;
        case 0x1fd648: goto L1fd648;
        case 0x1fd534: goto L1fd534;
        case 0x1fd514: goto L1fd514;
        case 0x1fd048: goto L1fd048;
        case 0x1fd214: goto L1fd214;
        case 0x1fd278: goto L1fd278;
        case 0x1fd388: goto L1fd388;
        case 0x1fd24c: goto L1fd24c;
        case 0x1fd040: goto L1fd040;
        case 0x1fd06c: goto L1fd06c;
        case 0x1fd104: goto L1fd104;
        case 0x1fd14c: goto L1fd14c;
        case 0x1fd130: goto L1fd130;
        case 0x1fd1b4: goto L1fd1b4;
        case 0x1fd1f4: goto L1fd1f4;
        case 0x1fd204: goto L1fd204;
        case 0x1fd228: goto L1fd228;
        case 0x1fd260: goto L1fd260;
        case 0x1fd28c: goto L1fd28c;
        case 0x1fd29c: goto L1fd29c;
        case 0x1fd2ac: goto L1fd2ac;
        case 0x1fd2c4: goto L1fd2c4;
        case 0x1fd2f0: goto L1fd2f0;
        case 0x1fd310: goto L1fd310;
        case 0x1fd330: goto L1fd330;
        case 0x1fd34c: goto L1fd34c;
        case 0x1fd368: goto L1fd368;
        case 0x1fd39c: goto L1fd39c;
        case 0x1fd3dc: goto L1fd3dc;
        case 0x1fd3f0: goto L1fd3f0;
        case 0x1fd410: goto L1fd410;
        case 0x1fd420: goto L1fd420;
        case 0x1fd438: goto L1fd438;
        case 0x1fd44c: goto L1fd44c;
        case 0x1fd458: goto L1fd458;
        case 0x1fd48c: goto L1fd48c;
        case 0x1fd498: goto L1fd498;
        case 0x1fd4b4: goto L1fd4b4;
        case 0x1fd4d0: goto L1fd4d0;
        case 0x1fd4ec: goto L1fd4ec;
        case 0x1fd5a0: goto L1fd5a0;
        case 0x1fd5e4: goto L1fd5e4;
        case 0x1fd5a8: goto L1fd5a8;
        case 0x1fd5b8: goto L1fd5b8;
        case 0x1fd5cc: goto L1fd5cc;
        case 0x1fd5dc: goto L1fd5dc;
        case 0x1fd5ec: goto L1fd5ec;
        case 0x1fd694: goto L1fd694;
        case 0x1fd8b8: goto L1fd8b8;
        case 0x1fd7a8: goto L1fd7a8;
        case 0x1fd988: goto L1fd988;
        case 0x1fdacc: goto L1fdacc;
        case 0x1fd7e8: goto L1fd7e8;
        case 0x1fd8e0: goto L1fd8e0;
        case 0x1fd9dc: goto L1fd9dc;
        case 0x1fd9a8: goto L1fd9a8;
        case 0x1fd7f8: goto L1fd7f8;
        case 0x1fd80c: goto L1fd80c;
        case 0x1fd804: goto L1fd804;
        case 0x1fd8d0: goto L1fd8d0;
        case 0x1fd910: goto L1fd910;
        case 0x1fd93c: goto L1fd93c;
        case 0x1fd954: goto L1fd954;
        case 0x1fda2c: goto L1fda2c;
        case 0x1fda54: goto L1fda54;
        case 0x1fda8c: goto L1fda8c;
        case 0x1fdabc: goto L1fdabc;
        case 0x1fdb4c: goto L1fdb4c;
        case 0x1fdbf0: goto L1fdbf0;
        case 0x1fdc20: goto L1fdc20;
        case 0x1fdce4: goto L1fdce4;
        case 0x1fde3c: goto L1fde3c;
        default: break;
        }
        call.open(0xf0, saves);
        r[4].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L1fce54;
            }
            r[4] = {};
        }
        else
        {
            r[4].ud[0] = 1;
        }
    L1fce54:
        if (call.callGuest(8, 0x1f6f60, 0x1fce5c)) // ToFromSelect
            return;
    L1fce5c:
        r[16] = r[2];
        r[4].ud[0] = sx(w.menuWeaponModelRead);
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1fcf38;
        if (r[4].ud[0] != 0)
        {
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(menuWepLevelUp(call.ram).buildModelFlag));
            if (r[3].ud[0] == 0)
            {
                if (call.callGuest(8, 0x13ee30, 0x1fce98)) // ReadBGSync
                    return;
            L1fce98:
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = sx(w.menuWeaponModelRead);
                    if (r[3].ud[0] != 0)
                        goto L1fcf5c;
                    r[1].ud[0] = 0x1da0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                    r[1].ud[0] = 0x1da0000;
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                    r[5].ud[0] = sx(w.menuWeaponModel);
                    if (call.callGuest(8, 0x20d4c0, 0x1fcec8)) // EnterWeaponModel
                        return;
                L1fcec8:
                    w.menuWeaponModelRead = r[2].uw[0];
                    if (call.callGuest(8, 0x1f58a0, 0x1fced4)) // BtlMenuTexBlockEnter
                        return;
                L1fced4:
                    w.menuChara = 0;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).stepFrames = 0;
                    goto L1fcef0;
                }
                goto L1fde3c;
            }
        L1fcef0:
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(menuWepLevelUp(call.ram).buildModelFlag));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                r[5].ud[0] = sx(w.menuWeaponModel);
                if (call.callGuest(8, 0x20d930, 0x1fcf18)) // WeaponModelBuildFunc
                    return;
            L1fcf18:
                w.menuChara = 0;
                r[1].ud[0] = 0x1db0000;
                menuWepLevelUp(call.ram).buildModelFlag = static_cast<uint8_t>(0);
                r[3].ud[0] = sx(w.menuWeaponModelRead + 0x1);
                w.menuWeaponModelRead = r[3].uw[0];
                goto L1fcf5c;
            L1fcf38:
                w.menuChara = w.menuChara + 0x1;
                r[3].ud[0] = sx(w.menuChara);
                r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = 2;
                    w.menuWeaponModelRead = r[3].uw[0];
                }
            }
        }
    L1fcf5c:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(wepMenu(call.ram).stepFrames + 0x1);
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).stepFrames = r[3].uw[0];
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).stepFrames = 0;
        }
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[1].ud[0] = r[5].ud[0] < 0xf ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d960;
            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1fd550: goto L1fd550;
                case 0x1fcfc0: goto L1fcfc0;
                case 0x1fd01c: goto L1fd01c;
                case 0x1fd648: goto L1fd648;
                case 0x1fd534: goto L1fd534;
                case 0x1fd514: goto L1fd514;
                case 0x1fd048: goto L1fd048;
                case 0x1fd214: goto L1fd214;
                case 0x1fd278: goto L1fd278;
                case 0x1fd388: goto L1fd388;
                case 0x1fd24c: goto L1fd24c;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1fcfc0:
            r[1].ud[0] = 0x1da0000;
            f[1] = bozo::ps2f::fromInt(wepMenu(call.ram).stepFrames);
            r[3].ud[0] = 0x41900000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1fd648;
            }
            if (r[16].ud[0] != 0)
            {
                r[3].ud[0] = sx(w.menuWeaponModelRead);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 2;
                    world().battleMenuFlag = r[3].uw[0];
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).step = static_cast<uint16_t>(0);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).stepFrames = 0;
                    goto L1fd648;
                L1fd01c:
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(wepMenu(call.ram).stepFrames);
                    r[1].ud[0] = sd(r[3].ud[0]) < 21 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        if (r[16].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x1fcb20, 0x1fd040)) // ExitWeaponMenuSelect
                                return;
                        L1fd040:
                            goto L1fd648;
                        L1fd048:
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).lockFlag));
                            if (r[3].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x60;
                                if (call.callGuest(8, 0x12b870, 0x1fd06c)) // CGamePad::Down
                                    return;
                            L1fd06c:
                                if (r[2].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).menuKind));
                                    r[3].ud[0] = 6;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 3;
                                        if (r[4].ud[0] != r[3].ud[0])
                                        {
                                            r[3].ud[0] = 9;
                                            if (r[4].ud[0] != r[3].ud[0])
                                            {
                                                r[3].ud[0] = 0xb;
                                                if (r[4].ud[0] != r[3].ud[0])
                                                    goto L1fd648;
                                            }
                                        }
                                    }
                                    r[1].ud[0] = 0x1db0000;
                                    r[16].ud[0] = sx(menuWepLevelUp(call.ram).weaponPtr);
                                    r[1].ud[0] = 0x1da0000;
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                                    r[2].ud[0] = 0xa;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 9;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 8;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 7;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    goto L1fd1bc;
                                                }
                                                r[2].ud[0] = 0x1db0000;
                                                r[4].ud[0] = 0x1daa8e0;
                                                if (call.callGuest(8, 0x236770, 0x1fd104)) // CWeaponLevelUp::SetLevelUpWeaponData
                                                    return;
                                            L1fd104:
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[16].uw[0])));
                                                DC_FIELD(WeaponHave, level, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0] + 0x1);
                                                r[1].ud[0] = 0x1db0000;
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).expGain));
                                                r[2].ud[0] = sx(DC_FIELD(WeaponHave, starTotal, call.ram, r[16].uw[0]) + r[3].uw[0]);
                                                DC_FIELD(WeaponHave, starTotal, call.ram, r[16].uw[0]) = r[2].uw[0];
                                                r[17] = {};
                                                goto L1fd150;
                                                for (;;)
                                                {
                                                L1fd130:
                                                    r[2].ud[0] = sx(r[16].uw[0] + (r[17].uw[0] << 5));
                                                    r[4].ud[0] = sx(r[2].uw[0] + 0x28);
                                                    r[5] = {};
                                                    r[6].ud[0] = 0x20;
                                                    if (call.callGuest(8, 0x103568, 0x1fd14c)) // memset
                                                        return;
                                                L1fd14c:
                                                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                                                L1fd150:
                                                    r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
                                                    if (r[2].ud[0] == 0)
                                                        break;
                                                    if (call.checkpoint(32, 0x1fd130))
                                                        return;
                                                }
                                                goto L1fd1bc;
                                            }
                                            r[1].ud[0] = 0x1da0000;
                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                            r[2].ud[0] = sx(r[4].uw[0] + world().menuUserStatus);
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340)));
                                            r[1].ud[0] = 0x1da0000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                            if (r[2].ud[0] == r[3].ud[0])
                                                goto L1fd1ac;
                                            r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CharaWeapons, weapons[0].weaponId, call.ram, w.menuWeapon + r[3].uw[0])));
                                            r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                            {
                                            L1fd1ac:
                                                if (call.callGuest(8, 0x20bfb0, 0x1fd1b4)) // EquipDefaultWeapon
                                                    return;
                                            }
                                        L1fd1b4:
                                            r[1].ud[0] = 0x1db0000;
                                            menuWepLevelUp(call.ram).hideMessage = static_cast<uint8_t>(0);
                                        }
                                    }
                                L1fd1bc:
                                    r[1].ud[0] = 0x1da0000;
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                                    r[2].ud[0] = 0xa;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[1].ud[0] = 0x1db0000;
                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).soundA));
                                        r[1].ud[0] = 0x1db0000;
                                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).soundB));
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1daa8e0;
                                        r[7].ud[0] = 7;
                                        if (call.callGuest(8, 0x236eb0, 0x1fd1f4)) // CWeaponLevelUp::SetSnd
                                            return;
                                    }
                                L1fd1f4:
                                    r[2].ud[0] = 0x1db0000;
                                    r[4].ud[0] = 0x1daa8e0;
                                    if (call.callGuest(8, 0x2361f0, 0x1fd204)) // CWeaponLevelUp::Initialize
                                        return;
                                L1fd204:
                                    r[1].ud[0] = 0x1da0000;
                                    wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                    goto L1fd648;
                                L1fd214:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x60;
                                    if (call.callGuest(8, 0x12b870, 0x1fd228)) // CGamePad::Down
                                        return;
                                L1fd228:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                        r[3].ud[0] = sx(0xffffffff);
                                        r[1].ud[0] = 0x1da0000;
                                        wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[3].uw[0]);
                                        goto L1fd648;
                                    L1fd24c:
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0x60;
                                        if (call.callGuest(8, 0x12b870, 0x1fd260)) // CGamePad::Down
                                            return;
                                    L1fd260:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[1].ud[0] = 0x1da0000;
                                            wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                            goto L1fd648;
                                        L1fd278:
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x40;
                                            if (call.callGuest(8, 0x12b870, 0x1fd28c)) // CGamePad::Down
                                                return;
                                        L1fd28c:
                                            if (r[2].ud[0] != 0)
                                            {
                                                if (call.callGuest(8, 0x1f3f00, 0x1fd29c)) // GetNowSelectWeapon
                                                    return;
                                            L1fd29c:
                                                r[16] = r[2];
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                if (call.callGuest(8, 0x1f3dc0, 0x1fd2ac)) // IsDefaultWeapon
                                                    return;
                                            L1fd2ac:
                                                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                                                if (r[1].ud[0] == 0)
                                                {
                                                    r[4].ud[0] = 2;
                                                    if (call.callGuest(8, 0x22cef0, 0x1fd2c4)) // ComMenuSePlay
                                                        return;
                                                L1fd2c4:
                                                    r[3].ud[0] = 0xe;
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).step = static_cast<uint16_t>(r[3].uw[0]);
                                                    goto L1fd368;
                                                }
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
                                                r[2].ud[0] = 0x10c;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    if (call.callGuest(8, 0x20bf80, 0x1fd2f0)) // GetMenuHebikiriFlag
                                                        return;
                                                L1fd2f0:
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = 0xe;
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                        r[4].ud[0] = 2;
                                                        if (call.callGuest(8, 0x22cef0, 0x1fd310)) // ComMenuSePlay
                                                            return;
                                                    L1fd310:
                                                        goto L1fd368;
                                                    }
                                                }
                                                r[2].ud[0] = 0xd;
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                r[4].ud[0] = 1;
                                                if (call.callGuest(8, 0x22cef0, 0x1fd330)) // ComMenuSePlay
                                                    return;
                                            L1fd330:
                                            }
                                            else
                                            {
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x8020;
                                                if (call.callGuest(8, 0x12b870, 0x1fd34c)) // CGamePad::Down
                                                    return;
                                            L1fd34c:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                                    r[4] = {};
                                                    if (call.callGuest(8, 0x22cef0, 0x1fd368)) // ComMenuSePlay
                                                        return;
                                                }
                                            }
                                        L1fd368:
                                            r[1].ud[0] = 0x1da0000;
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                                            if (r[3].ud[0] == 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                wepMenu(call.ram).boardCursor = 0;
                                                goto L1fd648;
                                            L1fd388:
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x5000;
                                                if (call.callGuest(8, 0x12b870, 0x1fd39c)) // CGamePad::Down
                                                    return;
                                            L1fd39c:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).yesNoChoice));
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).yesNoChoice = static_cast<uint8_t>(0);
                                                    }
                                                    else
                                                    {
                                                        r[2].ud[0] = 1;
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).yesNoChoice = static_cast<uint8_t>(r[2].uw[0]);
                                                    }
                                                    r[4] = {};
                                                    if (call.callGuest(8, 0x22cef0, 0x1fd3dc)) // ComMenuSePlay
                                                        return;
                                                }
                                            L1fd3dc:
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x40;
                                                if (call.callGuest(8, 0x12b870, 0x1fd3f0)) // CGamePad::Down
                                                    return;
                                            L1fd3f0:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).yesNoChoice));
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        if (call.callGuest(8, 0x1f3f00, 0x1fd410)) // GetNowSelectWeapon
                                                            return;
                                                    L1fd410:
                                                        r[16] = r[2];
                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                        if (call.callGuest(8, 0x1f3dc0, 0x1fd420)) // IsDefaultWeapon
                                                            return;
                                                    L1fd420:
                                                        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                                                        if (r[1].ud[0] == 0)
                                                        {
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x1fd438)) // ComMenuSePlay
                                                                return;
                                                        L1fd438:
                                                            goto L1fd4ec;
                                                        }
                                                        r[4] = r[16];
                                                        if (call.callGuest(8, 0x22e470, 0x1fd44c)) // InitHaveWep
                                                            return;
                                                    L1fd44c:
                                                        r[4].ud[0] = 1;
                                                        if (call.callGuest(8, 0x22cef0, 0x1fd458)) // ComMenuSePlay
                                                            return;
                                                    L1fd458:
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                                        r[2].ud[0] = sx(r[4].uw[0] + world().menuUserStatus);
                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340)));
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                                        if (r[2].ud[0] == r[3].ud[0])
                                                        {
                                                            if (call.callGuest(8, 0x20bfb0, 0x1fd48c)) // EquipDefaultWeapon
                                                                return;
                                                        }
                                                    L1fd48c:
                                                        r[4].ud[0] = 1;
                                                        if (call.callGuest(8, 0x22cef0, 0x1fd498)) // ComMenuSePlay
                                                            return;
                                                    L1fd498:
                                                        goto L1fd4ec;
                                                    }
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                                    r[4].ud[0] = 2;
                                                    if (call.callGuest(8, 0x22cef0, 0x1fd4b4)) // ComMenuSePlay
                                                        return;
                                                L1fd4b4:
                                                }
                                                else
                                                {
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x8020;
                                                    if (call.callGuest(8, 0x12b870, 0x1fd4d0)) // CGamePad::Down
                                                        return;
                                                L1fd4d0:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                                        r[4] = {};
                                                        if (call.callGuest(8, 0x22cef0, 0x1fd4ec)) // ComMenuSePlay
                                                            return;
                                                    }
                                                }
                                            L1fd4ec:
                                                r[1].ud[0] = 0x1da0000;
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                                                if (r[3].ud[0] == 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).boardCursor = 0;
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).screen = static_cast<uint16_t>(0);
                                                    goto L1fd648;
                                                L1fd514:
                                                    f[1] = w.weaponSelectWave;
                                                    f[0] = gpWord(call, -0x7f50);
                                                    {
                                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                                        call.leaveCondition(c);
                                                        if (c)
                                                            goto L1fd534;
                                                    }
                                                    r[1].ud[0] = 0x1da0000;
                                                    wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                                L1fd534:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = sd(sx(wepMenu(call.ram).stepFrames)) < 26 ? 1 : 0;
                                                    if (r[3].ud[0] == 0)
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        wepMenu(call.ram).step = static_cast<uint16_t>(0);
                                                    }
                                                L1fd550:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[17].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[18].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
                                                    r[1].ud[0] = r[20].ud[0] < 0xc ? 1 : 0;
                                                    if (r[1].ud[0] != 0)
                                                    {
                                                        r[3].ud[0] = 0x2a0000;
                                                        r[4].ud[0] = 0x29d930;
                                                        r[3].ud[0] = sx(word(call, (r[20].uw[0] << 2) + r[4].uw[0]));
                                                        {
                                                            const uint32_t target = r[3].uw[0];
                                                            if (call.checkpoint(8, target))
                                                                return;
                                                            if (call.jump(target))
                                                                return;
                                                            switch (target)
                                                            {
                                                            case 0x1fd5a0: goto L1fd5a0;
                                                            case 0x1fd5e4: goto L1fd5e4;
                                                            default: break;
                                                            }
                                                            call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                            return;
                                                        }
                                                    L1fd5a0:
                                                        if (call.callGuest(8, 0x20d060, 0x1fd5a8)) // GetMenuCharaEffectReadFlag
                                                            return;
                                                    L1fd5a8:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            if (call.callGuest(8, 0x13ee30, 0x1fd5b8)) // ReadBGSync
                                                                return;
                                                        L1fd5b8:
                                                            if (r[2].ud[0] != 0)
                                                                goto L1fd5ec;
                                                            r[4] = {};
                                                            if (call.callGuest(8, 0x20d050, 0x1fd5cc)) // SetMenuCharaEffectReadFlag
                                                                return;
                                                        L1fd5cc:
                                                            goto L1fd5ec;
                                                        }
                                                        if (call.callGuest(8, 0x1fdf20, 0x1fd5dc)) // WeaponSelectKey
                                                            return;
                                                    L1fd5dc:
                                                        goto L1fd5ec;
                                                    L1fd5e4:
                                                        if (call.callGuest(8, 0x1ff850, 0x1fd5ec)) // WeaponMenuAttachModeKey
                                                            return;
                                                    }
                                                L1fd5ec:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
                                                    if (r[16].ud[0] == r[3].ud[0])
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                                                        if (r[20].ud[0] == r[3].ud[0])
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                                                            if (r[17].ud[0] != r[3].ud[0])
                                                                goto L1fd63c;
                                                        }
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                                                        if (r[18].ud[0] == r[3].ud[0])
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
                                                            if (r[19].ud[0] == r[3].ud[0])
                                                                goto L1fd648;
                                                        }
                                                    }
                                                L1fd63c:
                                                    r[4] = {};
                                                    if (call.callGuest(8, 0x22cef0, 0x1fd648)) // ComMenuSePlay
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
    L1fd648:
        r[16] = {};
        r[18].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(0xfffffe0d);
        r[19] = {};
        r[21].ud[0] = sx((world().menuUserStatus + 0x504) + 0x7ff8);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        r[4].ud[0] = sx(((r[4].uw[0] << 5) - r[4].uw[0]) << 3);
        r[3].ud[0] = sx(w.menuWeapon);
        r[20].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        if (r[20].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
            if (call.callGuest(8, 0x22a840, 0x1fd694)) // GetWeaponMsgNo2
                return;
        L1fd694:
            r[6] = r[2];
        }
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2932c0;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[3].uw[0], &r[4]);
        r[3].ud[0] = weaponMenuScreenMes(call.ram).screens8To11;
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(wepMenu(call.ram).boardCursor)));
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[1], call.ram, call.sp() + 0xa2) = static_cast<uint16_t>(r[3].uw[0] + 0x68);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).elemChoice));
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[2], call.ram, call.sp() + 0xa4) = static_cast<uint16_t>(r[3].uw[0] + 0x82);
        r[4].ud[0] = sx(r[6].uw[0] + 0x1f4);
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[3], call.ram, call.sp() + 0xa6) = static_cast<uint16_t>(r[4].uw[0]);
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[4], call.ram, call.sp() + 0xa8) = static_cast<uint16_t>(r[4].uw[0]);
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[5], call.ram, call.sp() + 0xaa) = static_cast<uint16_t>(r[4].uw[0]);
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[6], call.ram, call.sp() + 0xac) = static_cast<uint16_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
        r[6].ud[0] = sx(r[4].uw[0] + 0x2);
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
        DC_MEMBER(WeaponMenuSelectFrame, screenMes[11], call.ram, call.sp() + 0xb6) = static_cast<uint16_t>(r[5].uw[0] + ((((r[6].uw[0] << 2) + r[6].uw[0]) << 1) + 0x64));
        r[1].ud[0] = 0x1da0000;
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[9].ud[0] = sx((r[10].uw[0] << 1) + call.sp());
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, screenMes, call.ram, r[9].uw[0] + 0xa0)));
        r[6].ud[0] = sd(r[10].ud[0]) < 3 ? 1 : 0;
        if (r[6].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[10].ud[0]) < 8 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[6].ud[0] = 0x290000;
                r[8].ud[0] = sx(call.sp() + 0xd8);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(weaponMenuSelectTable(call.ram).half08));
                dword(call, r[8].uw[0]) = dword(call, 0x2932d8u);
                DC_MEMBER(WeaponMenuSelectFrame, buildMes[4], call.ram, r[8].uw[0] + 0x8) = static_cast<uint16_t>(r[6].uw[0]);
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildMes, call.ram, r[9].uw[0] + 0xd2)));
                r[1].ud[0] = 0x1db0000;
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode));
                r[6].ud[0] = sx(0xffffffff);
                if (r[7].ud[0] != r[6].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    r[16].ud[0] = sx(commonMenuMes1(call.ram).mesId);
                }
            }
        }
        r[1].ud[0] = r[10].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[6].ud[0] = 0x2a0000;
            r[7].ud[0] = 0x29d900;
            r[6].ud[0] = sx(word(call, (r[10].uw[0] << 2) + r[7].uw[0]));
            {
                const uint32_t target = r[6].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1fd8b8: goto L1fd8b8;
                case 0x1fd7a8: goto L1fd7a8;
                case 0x1fd988: goto L1fd988;
                case 0x1fdacc: goto L1fdacc;
                case 0x1fd7e8: goto L1fd7e8;
                case 0x1fd8e0: goto L1fd8e0;
                case 0x1fd9dc: goto L1fd9dc;
                case 0x1fd9a8: goto L1fd9a8;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1fd7a8:
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
            r[3].ud[0] = 0xe;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0xd;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0xc;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L1fdacc;
                    }
                }
            }
            r[17].ud[0] = 0xa4;
            goto L1fdacc;
        L1fd7e8:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[20];
            if (call.callGuest(8, 0x235480, 0x1fd7f8)) // EnableBuildUpModel
                return;
        L1fd7f8:
            r[21] = {};
            goto L1fd844;
        L1fd804:
            if (call.callGuest(8, 0x1d0dd0, 0x1fd80c)) // GetCommonItemInfo
                return;
        L1fd80c:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, (r[23].uw[0] + call.sp()) + 0x92)));
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 2;
                    DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
            }
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            r[1].ud[0] = sd(r[21].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            L1fd844:
                r[23].ud[0] = sx(r[21].uw[0] << 2);
                r[22].ud[0] = sx((r[23].uw[0] + call.sp()) + 0x90);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, r[22].uw[0])));
                r[3].ud[0] = sx(0xffffffff);
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (call.checkpoint(32, 0x1fd804))
                        return;
                    goto L1fd804;
                }
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
            r[3].ud[0] = 5;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx((wepMenu(call.ram).boardCursor << 2) + call.sp());
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, r[3].uw[0] + 0x92)));
                if (r[4].ud[0] != 0)
                {
                    r[17].ud[0] = 0xae;
                    r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, r[3].uw[0] + 0x90)));
                }
                r[3].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                if (r[3].ud[0] == 0)
                {
                    r[17].ud[0] = 0xad;
                    goto L1fdacc;
                L1fd8b8:
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                    r[3].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x22a840, 0x1fd8d0)) // GetWeaponMsgNo2
                            return;
                    L1fd8d0:
                        r[17].ud[0] = sx(r[2].uw[0] + 0x1f4);
                        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[20].uw[0])));
                        goto L1fdacc;
                    L1fd8e0:
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx((wepMenu(call.ram).boardCursor << 5) + r[20].uw[0]);
                        r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, attach[0].itemId, call.ram, r[3].uw[0] + 0x28)));
                        r[2].ud[0] = sd(r[21].ud[0]) < 81 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[21].uw[0] + 0x1f4);
                            r[4].ud[0] = sx(r[3].uw[0] + 0x28);
                            if (call.callGuest(8, 0x2260b0, 0x1fd910)) // GetAttachVolumeForMsg
                                return;
                        L1fd910:
                            r[19] = r[2];
                            r[3].ud[0] = 0x5a;
                            if (r[21].ud[0] != r[3].ud[0])
                                goto L1fdacc;
                            r[1].ud[0] = 0x1da0000;
                            r[2].ud[0] = sx((wepMenu(call.ram).boardCursor << 5) + r[20].uw[0]);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, attach[0].weaponId, call.ram, r[2].uw[0] + 0x2a)));
                            if (call.callGuest(8, 0x22a840, 0x1fd93c)) // GetWeaponMsgNo2
                                return;
                        L1fd93c:
                            r[18] = r[2];
                            goto L1fdacc;
                        }
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                        if (call.callGuest(8, 0x1d0f50, 0x1fd954)) // GetWeaponData
                            return;
                    L1fd954:
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor + r[2].uw[0]);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0xb)));
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[17].ud[0] = 0x70;
                            goto L1fdacc;
                        }
                        r[17].ud[0] = 0x71;
                        goto L1fdacc;
                    L1fd988:
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[20].uw[0])));
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 56) >> 56);
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[17].ud[0] = sx(r[17].uw[0] + 0x15);
                            goto L1fdacc;
                        L1fd9a8:
                            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 56) >> 56);
                            r[3].ud[0] = 1;
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[20].uw[0])));
                                r[3].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0] << 56) >> 56);
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    r[17].ud[0] = sx(r[17].uw[0] + 0x15);
                                    goto L1fdacc;
                                L1fd9dc:
                                    r[1].ud[0] = 0x1da0000;
                                    r[4].ud[0] = sx(wepMenu(call.ram).boardPage);
                                    r[3].ud[0] = 2;
                                    if (r[4].ud[0] == r[3].ud[0])
                                        goto L1fdac8;
                                    r[3].ud[0] = 1;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        goto L1fdacc;
                                    }
                                    r[3].ud[0] = sx(w.menuHaveData);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                    r[3].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                                    if (r[3].ud[0] == 0)
                                    {
                                        r[17].ud[0] = sx(r[4].uw[0] + 0x1f4);
                                        r[2].ud[0] = 0x1da0000;
                                        r[4].ud[0] = 0x1d9ebc0;
                                        if (call.callGuest(8, 0x2260b0, 0x1fda2c)) // GetAttachVolumeForMsg
                                            return;
                                    L1fda2c:
                                        r[19] = r[2];
                                        r[3].ud[0] = sx(w.menuHaveData);
                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                        r[3].ud[0] = 0x5a;
                                        if (r[4].ud[0] != r[3].ud[0])
                                            goto L1fdacc;
                                        r[1].ud[0] = 0x1da0000;
                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).attachMsgItem));
                                        if (call.callGuest(8, 0x22a840, 0x1fda54)) // GetWeaponMsgNo2
                                            return;
                                    L1fda54:
                                        r[18] = r[2];
                                        goto L1fdacc;
                                    }
                                    r[1].ud[0] = 0x1da0000;
                                    r[4].ud[0] = sx(r[21].uw[0] + (wepMenu(call.ram).boardCursor << 5));
                                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[4].uw[0])));
                                    r[3].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
                                    if (r[3].ud[0] == 0)
                                    {
                                        r[17].ud[0] = sx(r[5].uw[0] + 0x1f4);
                                        if (call.callGuest(8, 0x2260b0, 0x1fda8c)) // GetAttachVolumeForMsg
                                            return;
                                    L1fda8c:
                                        r[19] = r[2];
                                        r[1].ud[0] = 0x1da0000;
                                        r[5].ud[0] = sx(r[21].uw[0] + (wepMenu(call.ram).boardCursor << 5));
                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                                        r[3].ud[0] = 0x5a;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x2)));
                                            if (call.callGuest(8, 0x22a840, 0x1fdabc)) // GetWeaponMsgNo2
                                                return;
                                        L1fdabc:
                                            r[18] = r[2];
                                            goto L1fdacc;
                                        L1fdac8:
                                            r[17].ud[0] = 0xbe;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L1fdacc:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[3].ud[0] = 0xb;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = 0x2932f0;
            r[5].ud[0] = sx(call.sp() + 0xc0);
            lq(call.ram, r[3].uw[0], &r[4]);
            f[3] = weaponMenuStepMes(call.ram).steps8And9;
            sq(call.ram, r[5].uw[0], &r[4]);
            word(call, r[5].uw[0] + 0x10) = f[3];
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).stepMessage));
            r[3].ud[0] = sx((r[3].uw[0] << 1) + call.sp());
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, stepMes, call.ram, r[3].uw[0] + 0xc0)));
        }
        r[3].ud[0] = 0xd;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[16].ud[0] = 0xa5;
        }
        r[3].ud[0] = 0xe;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[16].ud[0] = 0xa6;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
            r[3].ud[0] = 0x10c;
            if (r[4].ud[0] == r[3].ud[0])
            {
                if (call.callGuest(8, 0x20bf80, 0x1fdb4c)) // GetMenuHebikiriFlag
                    return;
            L1fdb4c:
                if (r[2].ud[0] == 0)
                {
                    r[16].ud[0] = 0xa7;
                }
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[4].ud[0] == r[17].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = sx(commonMenuMes2(call.ram).number);
            if (r[5].ud[0] == r[19].ud[0])
            {
                r[3].ud[0] = 0x24e;
                if (r[4].ud[0] != r[3].ud[0])
                    goto L1fdbf0;
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes2(call.ram).textVars[0]);
                r[3].ud[0] = sx(r[18].uw[0] + 0x64);
                if (r[4].ud[0] == r[3].ud[0])
                {
                    if (r[5].ud[0] == r[19].ud[0])
                        goto L1fdbf0;
                }
            }
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberSigned = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberZero = 0;
        if (sd(r[18].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[18].uw[0] + 0x64);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).textVars[0] = r[2].uw[0];
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).number = r[19].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        r[5] = r[17];
        if (call.callGuest(8, 0x150550, 0x1fdbf0)) // ClsMes::MakeMesWin
            return;
    L1fdbf0:
        r[3] = {};
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[5].ud[0] = 5;
        if (r[4].ud[0] != r[5].ud[0])
        {
            r[5].ud[0] = 7;
            if (r[4].ud[0] != r[5].ud[0])
                goto L1fdcc4;
        }
        r[7] = {};
        goto L1fdcb0;
        for (;;)
        {
        L1fdc20:
            r[8].ud[0] = sx(r[7].uw[0] << 2);
            r[5].ud[0] = 0x1da0000;
            r[10].ud[0] = sx(0x1da2270u + r[8].uw[0]);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_ELEMENT(ClsMes, textVars, call.ram, r[10].uw[0]))));
            r[5].ud[0] = sx(((r[7].uw[0] << 1) + call.sp()) + 0xe8);
            DC_ELEMENT(WeaponMenuSelectFrame, shownWeapons, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, shownWeapons, call.ram, r[5].uw[0])));
            r[5].ud[0] = sx(r[8].uw[0] + call.sp());
            r[11].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, r[5].uw[0] + 0x90)));
            r[9].ud[0] = sx(r[11].uw[0] + 0x64);
            if (r[6].ud[0] != r[9].ud[0])
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 101 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = 1;
                }
            }
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuSelectFrame, buildUps, call.ram, (r[8].uw[0] + call.sp()) + 0x92)));
            r[5].ud[0] = 1;
            if (r[6].ud[0] == r[5].ud[0])
            {
                DC_ELEMENT(ClsMes, textVars, call.ram, r[10].uw[0]) = r[9].uw[0];
            }
            else
            {
                if (r[6].ud[0] == 0)
                {
                    r[5].ud[0] = 2;
                    DC_ELEMENT(ClsMes, textVars, call.ram, r[10].uw[0]) = r[5].uw[0];
                }
            }
            if (sd(r[11].ud[0]) <= 0)
            {
                r[5].ud[0] = sx(0xffffffff);
                DC_ELEMENT(ClsMes, textVars, call.ram, r[10].uw[0]) = r[5].uw[0];
            }
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1fdcb0:
            r[5].ud[0] = sd(r[7].ud[0]) < 3 ? 1 : 0;
            if (r[5].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fdc20))
                return;
        }
        goto L1fdd44;
    L1fdcc4:
        r[1].ud[0] = 0x1db0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode));
        r[5].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[5].ud[0])
        {
            r[8] = {};
            goto L1fdd38;
            for (;;)
            {
            L1fdce4:
                r[7].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(r[8].uw[0] << 2);
                r[5].ud[0] = 0x1da0000;
                r[5].ud[0] = sx(0x1da2270u + r[6].uw[0]);
                DC_ELEMENT(ClsMes, textVars, call.ram, r[5].uw[0]) = r[7].uw[0];
                if (sd(r[8].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[8].ud[0]) < 10 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[6].ud[0] = sx(r[8].uw[0] << 3);
                        r[5].ud[0] = 0x1da0000;
                        r[5].ud[0] = sx(0x1da22e0u + r[6].uw[0]);
                        DC_MEMBER(MesLinePos, x, call.ram, r[5].uw[0]) = r[7].uw[0];
                        r[5].ud[0] = 0x1da0000;
                        r[5].ud[0] = sx(0x1da22e4u + r[6].uw[0]);
                        DC_MEMBER(MesLinePos, y, call.ram, r[5].uw[0]) = r[7].uw[0];
                    }
                }
                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            L1fdd38:
                r[5].ud[0] = sd(r[8].ud[0]) < 4 ? 1 : 0;
                if (r[5].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1fdce4))
                    return;
            }
        }
    L1fdd44:
        r[1].ud[0] = 0x1da0000;
        r[7].ud[0] = sx(commonMenuMes1(call.ram).mesId);
        if (r[7].ud[0] != r[16].ud[0])
        {
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode));
            r[5].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] == r[5].ud[0])
                goto L1fdddc;
        }
        r[5].ud[0] = 5;
        if (r[4].ud[0] != r[5].ud[0])
        {
            r[5].ud[0] = 7;
            if (r[4].ud[0] != r[5].ud[0])
                goto L1fdd88;
        }
        if (r[3].ud[0] == 0)
        {
        L1fdd88:
            if (r[7].ud[0] != r[16].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                r[3].ud[0] = 0xb;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L1fdddc;
            }
            if (r[7].ud[0] != r[16].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
                r[3].ud[0] = 0xd;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L1fdddc;
            }
            if (r[7].ud[0] == r[16].ud[0])
                goto L1fde3c;
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
            r[3].ud[0] = 0xe;
            if (r[4].ud[0] != r[3].ud[0])
                goto L1fde3c;
        }
    L1fdddc:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[2].ud[0] = 0xe;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xd;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0xb;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L1fde1c;
                }
            }
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fitToText = r[2].uw[0];
    L1fde1c:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        r[5] = r[16];
        if (call.callGuest(8, 0x150550, 0x1fde3c)) // ClsMes::MakeMesWin
            return;
    L1fde3c:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1fcdf0, 0x1fce5c, 0x1fce98, 0x1fcec8, 0x1fced4, 0x1fcf18, 0x1fd550, 0x1fcfc0, 0x1fd01c, 0x1fd648,
               0x1fd534, 0x1fd514, 0x1fd048, 0x1fd214, 0x1fd278, 0x1fd388, 0x1fd24c, 0x1fd040, 0x1fd06c, 0x1fd104,
               0x1fd14c, 0x1fd130, 0x1fd1b4, 0x1fd1f4, 0x1fd204, 0x1fd228, 0x1fd260, 0x1fd28c, 0x1fd29c, 0x1fd2ac,
               0x1fd2c4, 0x1fd2f0, 0x1fd310, 0x1fd330, 0x1fd34c, 0x1fd368, 0x1fd39c, 0x1fd3dc, 0x1fd3f0, 0x1fd410,
               0x1fd420, 0x1fd438, 0x1fd44c, 0x1fd458, 0x1fd48c, 0x1fd498, 0x1fd4b4, 0x1fd4d0, 0x1fd4ec, 0x1fd5a0,
               0x1fd5e4, 0x1fd5a8, 0x1fd5b8, 0x1fd5cc, 0x1fd5dc, 0x1fd5ec, 0x1fd694, 0x1fd8b8, 0x1fd7a8, 0x1fd988,
               0x1fdacc, 0x1fd7e8, 0x1fd8e0, 0x1fd9dc, 0x1fd9a8, 0x1fd7f8, 0x1fd80c, 0x1fd804, 0x1fd8d0, 0x1fd910,
               0x1fd93c, 0x1fd954, 0x1fda2c, 0x1fda54, 0x1fda8c, 0x1fdabc, 0x1fdb4c, 0x1fdbf0, 0x1fdc20, 0x1fdce4,
               0x1fde3c);

    // int NowWeaponStatusValue(WEAPON_HAVE *): a weapon's status value now.
    DC_ROUTINE(0x1fbeb0, "NowWeaponStatusValue__FP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fbeec: goto L1fbeec;
        case 0x1fbf08: goto L1fbf08;
        case 0x1fbf20: goto L1fbf20;
        case 0x1fbf44: goto L1fbf44;
        case 0x1fbf58: goto L1fbf58;
        case 0x1fbf7c: goto L1fbf7c;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        if (r[18].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[18].uw[0])));
            if (call.callGuest(8, 0x232080, 0x1fbeec)) // GetWeaponMaxExp
                return;
        L1fbeec:
            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L1fbf10;
            r[4].ud[0] = 0xb2;
            r[5].ud[0] = sx(w.menuItems);
            if (call.callGuest(8, 0x232130, 0x1fbf08)) // GetNowItemNum
                return;
        L1fbf08:
            if (sd(r[2].ud[0]) > 0)
            {
            L1fbf10:
                r[16].ud[0] = r[16].ud[0] | 0x2;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x20ce30, 0x1fbf20)) // WeaponStatusBreakEnable
                return;
        L1fbf20:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = r[16].ud[0] | 0x4;
            }
            r[16].ud[0] = r[16].ud[0] | 0x8;
            DC_MEMBER(NowWeaponStatusValueFrame, buildUpCount, call.ram, call.sp() + 0x4c) = 0;
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x4c);
            if (call.callGuest(8, 0x20ce70, 0x1fbf44)) // WeaponStatusBuildUp
                return;
        L1fbf44:
            if (sd(r[2].ud[0]) > 0)
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x231fd0, 0x1fbf58)) // GetNowWeaponAttachNum
                    return;
            L1fbf58:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(NowWeaponStatusValueFrame, buildUpCount, call.ram, call.sp() + 0x4c));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[16].ud[0] = r[16].ud[0] | 0x10;
                    }
                }
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[18].uw[0])));
            if (call.callGuest(8, 0x2352c0, 0x1fbf7c)) // IsNotBuildUpWeapon
                return;
        L1fbf7c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = r[16].ud[0] & 0x8;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(0xfffffff7);
                    r[16].ud[0] = r[16].ud[0] & r[2].ud[0];
                }
                r[2].ud[0] = r[16].ud[0] & 0x10;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(0xffffffef);
                    r[16].ud[0] = r[16].ud[0] & r[2].ud[0];
                }
            }
            r[2] = r[16];
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1fbeb0, 0x1fbeec, 0x1fbf08, 0x1fbf20, 0x1fbf44, 0x1fbf58, 0x1fbf7c);

    // void WepAttachHaveCancel(): the attachment held given back.
    DC_ROUTINE(0x1ff6b0, "WepAttachHaveCancel__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ff768: goto L1ff768;
        case 0x1ff790: goto L1ff790;
        case 0x1ff7a4: goto L1ff7a4;
        case 0x1ff7ec: goto L1ff7ec;
        case 0x1ff824: goto L1ff824;
        case 0x1ff82c: goto L1ff82c;
        default: break;
        }
        call.open(0x40, saves);
        r[5].ud[0] = sx(w.menuHaveData);
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[5].uw[0])));
        r[3].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1ff798;
        r[4].ud[0] = sx(DC_FIELD(HaveItem, kind, call.ram, r[5].uw[0]));
        r[3].ud[0] = 9;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0xa;
            if (r[4].ud[0] != r[3].ud[0])
            {
                goto L1ff748;
            }
            r[4].ud[0] = sx((world().menuUserStatus + 0x504) + 0x7ff8);
            r[3].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[5].uw[0]) << 5);
            r[16].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
            r[4].ud[0] = sx(w.menuWeapon + (((r[4].uw[0] << 5) - r[4].uw[0]) << 3));
            r[3].ud[0] = sx(r[4].uw[0] + (DC_FIELD(HaveItem, fromSlot, call.ram, r[5].uw[0]) << 5));
            r[16].ud[0] = sx(r[3].uw[0] + 0x28);
        }
    L1ff748:
        if (r[16].ud[0] != 0)
        {
            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
            r[4] = r[16];
            r[2].ud[0] = 0x1da0000;
            r[5].ud[0] = 0x1d9ebc0;
            if (call.callGuest(8, 0x22e5d0, 0x1ff768)) // MenuDataSwap
                return;
        L1ff768:
            r[3].ud[0] = sx(w.menuHaveData);
            DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
            half(call, r[16].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
        }
        r[4].ud[0] = sx(w.menuHaveData);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.callGuest(8, 0x22e440, 0x1ff790)) // InitHaveData
                return;
        L1ff790:
            goto L1ff82c;
        L1ff798:
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b40, 0x1ff7a4)) // CSaveData::GetMenuCursor
                return;
        L1ff7a4:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuCursor, reset, call.ram, r[2].uw[0])));
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                DC_FIELD(CMenuCursor, screen[2], call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                DC_FIELD(CMenuCursor, cursor[2], call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).boardCursor = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).attachPicked = static_cast<uint8_t>(0);
            if (call.callGuest(8, 0x1f3f00, 0x1ff7ec)) // GetNowSelectWeapon
                return;
        L1ff7ec:
            r[3].ud[0] = sx(w.menuMode);
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().menuUserStatus)));
                r[4].ud[0] = 3;
                if (r[3].ud[0] == r[4].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                    if (r[3].ud[0] == r[4].ud[0])
                    {
                        if (call.callGuest(8, 0x13ecc0, 0x1ff824)) // StartReadBG
                            return;
                    L1ff824:
                        if (call.callGuest(8, 0x20d0b0, 0x1ff82c)) // DngWepEffectReadStart
                            return;
                    }
                }
            }
        }
    L1ff82c:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1ff6b0, 0x1ff768, 0x1ff790, 0x1ff7a4, 0x1ff7ec, 0x1ff824, 0x1ff82c);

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
    DC_ROUTINE(0x1fb200, "DrawAallWeapon__FiifP10CCharacterP11WEAPON_HAVEiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1fb268: goto L1fb268;
        case 0x1fb2a0: goto L1fb2a0;
        case 0x1fb34c: goto L1fb34c;
        case 0x1fb36c: goto L1fb36c;
        case 0x1fb398: goto L1fb398;
        case 0x1fb3a8: goto L1fb3a8;
        case 0x1fb3b8: goto L1fb3b8;
        case 0x1fb3c8: goto L1fb3c8;
        case 0x1fb3d4: goto L1fb3d4;
        case 0x1fb414: goto L1fb414;
        case 0x1fb424: goto L1fb424;
        case 0x1fb44c: goto L1fb44c;
        case 0x1fb45c: goto L1fb45c;
        case 0x1fb47c: goto L1fb47c;
        case 0x1fb48c: goto L1fb48c;
        case 0x1fb4bc: goto L1fb4bc;
        case 0x1fb4d0: goto L1fb4d0;
        case 0x1fb4dc: goto L1fb4dc;
        case 0x1fb50c: goto L1fb50c;
        case 0x1fb544: goto L1fb544;
        case 0x1fb52c: goto L1fb52c;
        case 0x1fb560: goto L1fb560;
        case 0x1fb5b8: goto L1fb5b8;
        case 0x1fb5d0: goto L1fb5d0;
        case 0x1fb624: goto L1fb624;
        case 0x1fb664: goto L1fb664;
        case 0x1fb67c: goto L1fb67c;
        case 0x1fb6c4: goto L1fb6c4;
        case 0x1fb6f8: goto L1fb6f8;
        case 0x1fb704: goto L1fb704;
        case 0x1fb720: goto L1fb720;
        default: break;
        }
        call.open(0xe0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[21] = f[12];
        r[18] = r[6];
        r[21] = r[7];
        r[22] = r[8];
        r[20] = r[9];
        r[19] = r[10];
        if (r[21].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.menuWeaponModel);
            if (call.callGuest(8, 0x22d0e0, 0x1fb268)) // MenuTextureReload
                return;
        L1fb268:
            f[20] = 0;
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2931e0;
            r[3].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = f[21];
            if (r[18].ud[0] != 0)
            {
                if (r[22].ud[0] != 0)
                {
                    f[12] = w.weaponSelectWave;
                    if (call.callGuest(8, 0x11d8a0, 0x1fb2a0)) // sinf
                        return;
                L1fb2a0:
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = bozo::fadd(call.ctx, gpWord(call, -0x7d10), f[0]);
                    w.weaponSelectWave = bozo::fadd(call.ctx, w.weaponSelectWave, gpWord(call, -0x7d0c));
                    f[1] = gpWord(call, -0x7f50);
                    f[0] = w.weaponSelectWave;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1fb2d8;
                    }
                    w.weaponSelectWave = f[1];
                L1fb2d8:
                    f[1] = gpWord(call, -0x7f50);
                    f[0] = w.weaponSelectWave;
                    {
                        const bool c = bozo::ps2f::eq(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1fb2f4;
                    }
                    f[20] = 0;
                }
            L1fb2f4:
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
                r[3].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x292bc0;
                r[23].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0), word(call, r[23].uw[0]));
                f[1] = word(call, r[23].uw[0] + 0x4);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4), f[1]);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = f[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1fb34c))
                    return;
            L1fb34c:
                f[12] = word(call, r[23].uw[0] + 0xc);
                r[4] = r[18];
                f[13] = f[12];
                f[14] = f[12];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setScaleXyz, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0x84));
                if (call.callGuest(8, r[25].uw[0], 0x1fb36c))
                    return;
            L1fb36c:
                if (r[20].ud[0] != 0)
                {
                    r[3].ud[0] = sx(world().cursorVibeCnt);
                    r[2].ud[0] = 0xdb;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[4].ud[0] = sx(r[2].uw[0] - 0x6e);
                    if (call.callGuest(8, 0x1103f0, 0x1fb398)) // litodp
                        return;
                L1fb398:
                    r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fe78, 0x1fb3a8)) // dpmul
                        return;
                L1fb3a8:
                    r[23] = r[2];
                    r[4].ud[0] = 0x6e;
                    if (call.callGuest(8, 0x1103f0, 0x1fb3b8)) // litodp
                        return;
                L1fb3b8:
                    r[4] = r[23];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x110120, 0x1fb3c8)) // dpdiv
                        return;
                L1fb3c8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1fb3d4)) // dptofp
                        return;
                L1fb3d4:
                    f[20] = f[0];
                }
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L1fb4bc;
                    }
                }
                f[21] = gpWord(call, -0x7d08);
                f[12] = f[21];
                if (call.callGuest(8, 0x111240, 0x1fb414)) // fptodp
                    return;
            L1fb414:
                r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                r[4] = r[2];
                if (call.callGuest(8, 0x100160, 0x1fb424)) // _dpfgt
                    return;
            L1fb424:
                if (r[2].ud[0] != 0)
                {
                    f[0] = gpWord(call, -0x7f50);
                    f[21] = bozo::fsub(call.ctx, f[21], f[0]);
                }
                f[0] = 0;
                f[20] = bozo::fadd(call.ctx, f[0], f[20]);
                f[12] = f[20];
                if (call.callGuest(8, 0x111240, 0x1fb44c)) // fptodp
                    return;
            L1fb44c:
                r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                r[4] = r[2];
                if (call.callGuest(8, 0x100160, 0x1fb45c)) // _dpfgt
                    return;
            L1fb45c:
                if (r[2].ud[0] != 0)
                {
                    f[0] = gpWord(call, -0x7f50);
                    f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                }
                f[22] = gpWord(call, -0x7d04);
                f[12] = f[22];
                if (call.callGuest(8, 0x111240, 0x1fb47c)) // fptodp
                    return;
            L1fb47c:
                r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                r[4] = r[2];
                if (call.callGuest(8, 0x100160, 0x1fb48c)) // _dpfgt
                    return;
            L1fb48c:
                if (r[2].ud[0] != 0)
                {
                    f[0] = gpWord(call, -0x7f50);
                    f[22] = bozo::fsub(call.ctx, f[22], f[0]);
                }
                r[4] = r[18];
                f[12] = f[21];
                f[13] = f[20];
                f[14] = f[22];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x1fb4bc))
                    return;
            L1fb4bc:
                r[4] = r[18];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0xac));
                if (call.callGuest(8, r[25].uw[0], 0x1fb4d0))
                    return;
            }
        L1fb4d0:
            r[4].ud[0] = sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x22d0e0, 0x1fb4dc)) // MenuTextureReload
                return;
        L1fb4dc:
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
            r[1].ud[0] = r[4].ud[0] < 0xc ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29d800;
                r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
                {
                    const uint32_t target = r[2].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x1fb50c: goto L1fb50c;
                    case 0x1fb544: goto L1fb544;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L1fb50c:
                r[18].ud[0] = sx(r[17].uw[0] + 0x2);
                r[5].ud[0] = sx(r[16].uw[0] + 0x66);
                r[4] = r[18];
                r[6] = r[21];
                r[7] = r[22];
                r[8] = r[19];
                if (call.callGuest(8, 0x1f91f0, 0x1fb52c)) // DrawWepStatus
                    return;
            L1fb52c:
                r[5].ud[0] = sx(r[16].uw[0] + 0x14);
                r[4] = r[17];
                r[6] = r[21];
                r[7] = r[19];
                if (call.callGuest(8, 0x1f92d0, 0x1fb544)) // DrawWepVolumeDisplay
                    return;
            }
        L1fb544:
            r[4].ud[0] = sx(r[17].uw[0] - 0x11);
            r[5].ud[0] = sx(r[16].uw[0] - 0x32);
            r[6] = r[22];
            r[7] = r[19];
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x1f9580, 0x1fb560)) // DrawWeaponNameBoard
                return;
        L1fb560:
            if (r[22].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0xd4;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0x141;
                r[4].ud[0] = 0x40;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[4].uw[0];
                r[3].ud[0] = 0x17;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[17].uw[0] + 0xa;
                r[2].ud[0] = sx(r[16].uw[0] - 0x15);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[3].uw[0];
                r[4].ud[0] = sx(world().wepStatusTexture);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                r[6].ud[0] = sx(call.sp() + 0xc0);
                r[7] = r[19];
                if (call.callGuest(8, 0x22cf20, 0x1fb5b8)) // DrawMenu2DSprite
                    return;
            }
        L1fb5b8:
            r[4].ud[0] = sx(r[17].uw[0] + 0x4);
            r[5].ud[0] = sx(r[16].uw[0] + 0x3c);
            r[6] = r[21];
            r[7] = r[19];
            if (call.callGuest(8, 0x20fa20, 0x1fb5d0)) // WeaponStarDraw
                return;
        L1fb5d0:
            if (r[20].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                menuMes(call.ram).x = r[17].uw[0] + 0xbe;
                r[2].ud[0] = sx(r[16].uw[0] + 0xe);
                r[1].ud[0] = 0x1d90000;
                menuMes(call.ram).y = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = 0x280;
                r[1].ud[0] = 0x1d90000;
                menuMes(call.ram).x = r[2].uw[0];
                r[1].ud[0] = 0x1d90000;
                menuMes(call.ram).y = 0;
                r[5].ud[0] = sx(r[17].uw[0] + 0x50);
                r[6].ud[0] = sx(r[16].uw[0] - 0x12);
                r[4] = r[21];
                r[7] = r[19];
                if (call.callGuest(8, 0x20f7f0, 0x1fb624)) // WeaponOptionStatusDraw
                    return;
            }
        L1fb624:
            if (r[20].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                menuMes(call.ram).x = r[17].uw[0] + 0xa0;
                r[2].ud[0] = sx(r[16].uw[0] + 0xe);
                r[1].ud[0] = 0x1d90000;
                menuMes(call.ram).y = r[2].uw[0];
            }
            else
            {
                r[5].ud[0] = sx(r[17].uw[0] + 0x50);
                r[6].ud[0] = sx(r[16].uw[0] - 0x12);
                r[4] = r[21];
                r[7] = r[19];
                if (call.callGuest(8, 0x20f7f0, 0x1fb664)) // WeaponOptionStatusDraw
                    return;
            }
        L1fb664:
            r[3].ud[0] = sx(call.sp() + 0xd8);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7780));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[21].uw[0])));
            if (call.callGuest(8, 0x231f10, 0x1fb67c)) // GetWeaponHoleNum
                return;
        L1fb67c:
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            f[1] = bozo::ps2f::fromInt(((r[3].uw[0] + r[2].uw[0]) << 1) + 0xa);
            f[1] = bozo::fmul(call.ctx, f[1], DC_ELEMENT(DrawAallWeaponFrame, holeScales, call.ram, ((r[20].uw[0] << 2) + call.sp()) + 0xd8));
            r[2].ud[0] = sx(r[17].uw[0] + 0x52);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fsub(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x1fb6c4)) // fptosi
                return;
        L1fb6c4:
            r[18] = r[2];
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen))) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4] = r[18];
                r[5].ud[0] = 0xb8;
                r[6] = r[21];
                r[7] = r[20];
                r[8] = r[19];
                if (call.callGuest(8, 0x20b2e0, 0x1fb6f8)) // DrawWepHole
                    return;
            L1fb6f8:
                r[4].ud[0] = sx(w.menuTexBlock);
                if (call.callGuest(8, 0x22d0e0, 0x1fb704)) // MenuTextureReload
                    return;
            L1fb704:
                r[4].ud[0] = sx(r[18].uw[0] + 0xe);
                r[5].ud[0] = 0xbe;
                r[6] = r[21];
                r[7] = r[20];
                r[8] = r[19];
                if (call.callGuest(8, 0x22a880, 0x1fb720)) // DrawWepAttach
                    return;
            }
        }
    L1fb720:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1fb200, 0x1fb268, 0x1fb2a0, 0x1fb34c, 0x1fb36c, 0x1fb398, 0x1fb3a8, 0x1fb3b8, 0x1fb3c8, 0x1fb3d4,
               0x1fb414, 0x1fb424, 0x1fb44c, 0x1fb45c, 0x1fb47c, 0x1fb48c, 0x1fb4bc, 0x1fb4d0, 0x1fb4dc, 0x1fb50c,
               0x1fb544, 0x1fb52c, 0x1fb560, 0x1fb5b8, 0x1fb5d0, 0x1fb624, 0x1fb664, 0x1fb67c, 0x1fb6c4, 0x1fb6f8,
               0x1fb704, 0x1fb720);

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
    DC_ROUTINE(0x200a40, "DrawBuildUpWeaponSelect__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x200a74: goto L200a74;
        case 0x200a84: goto L200a84;
        case 0x200b0c: goto L200b0c;
        case 0x200b54: goto L200b54;
        case 0x200b64: goto L200b64;
        case 0x200b9c: goto L200b9c;
        case 0x200bc0: goto L200bc0;
        case 0x200bd0: goto L200bd0;
        case 0x200b74: goto L200b74;
        case 0x200c34: goto L200c34;
        case 0x200c44: goto L200c44;
        case 0x200c54: goto L200c54;
        default: break;
        }
        call.open(0xb0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[4].ud[0] = sx(world().battleMenuReadBlock);
        if (call.callGuest(8, 0x22d0e0, 0x200a74)) // MenuTextureReload
            return;
    L200a74:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293320;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 3;
        for (;;)
        {
        L200a84:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x200a84))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = sx(call.sp() + 0x98);
        f[0] = buildUpSelectMesOffsets(call.ram).lang4And5;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(buildUpSelectMesOffsets(call.ram).lang6));
        dword(call, r[4].uw[0]) = dword(call, 0x293358u);
        word(call, r[4].uw[0] + 0x8) = f[0];
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(w.menuLanguage);
        r[6].ud[0] = sx(r[2].uw[0] << 3);
        r[5].ud[0] = sx((r[2].uw[0] << 1) + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(DrawBuildUpWeaponSelectFrame, offsets, call.ram, r[5].uw[0] + 0x98)));
        r[4].ud[0] = sx((r[20].uw[0] - 0xe) + r[2].uw[0]);
        r[3].ud[0] = sx(r[19].uw[0] - 0xc);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(DrawBuildUpWeaponSelectFrame, offsets[1], call.ram, r[5].uw[0] + 0x99)));
        r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] + call.sp());
        f[12] = DC_MEMBER(DrawBuildUpWeaponSelectFrame, scales[0].x, call.ram, r[2].uw[0] + 0x60);
        f[13] = DC_MEMBER(DrawBuildUpWeaponSelectFrame, scales[0].y, call.ram, r[2].uw[0] + 0x64);
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x217a60, 0x200b0c)) // MenuHelpWinDraw
            return;
    L200b0c:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).lines[0].x = r[20].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).lines[0].y = r[19].uw[0] - 0x6;
        r[1].ud[0] = 0x1da0000;
        r[19].ud[0] = sx(r[19].uw[0] + commonMenuMes1(call.ram).cellH);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).lines[1].x = r[20].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] - 0x6);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).lines[1].y = r[2].uw[0];
        r[19].ud[0] = sx(r[19].uw[0] + 0x1e);
        if (call.callGuest(8, 0x1f3f00, 0x200b54)) // GetNowSelectWeapon
            return;
    L200b54:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0xac);
        if (call.callGuest(8, 0x20ce70, 0x200b64)) // WeaponStatusBuildUp
            return;
    L200b64:
        r[16] = r[2];
        r[17] = {};
        goto L200c18;
        for (;;)
        {
        L200b74:
            r[6] = {};
            if (r[17].ud[0] == r[18].ud[0])
            {
                r[6].ud[0] = 1;
            }
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[5] = r[19];
            r[7].ud[0] = 0x80;
            r[8].ud[0] = 0x6e;
            if (call.callGuest(8, 0x1f9580, 0x200b9c)) // DrawWeaponNameBoard
                return;
        L200b9c:
            r[2].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(0x1da2270u + (r[17].uw[0] << 2));
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            r[5].ud[0] = sx(DC_ELEMENT(ClsMes, textVars, call.ram, r[3].uw[0]));
            if (call.callGuest(8, 0x14f320, 0x200bc0)) // ClsMes::GetMesWidth_system
                return;
        L200bc0:
            r[4].ud[0] = sx(r[20].uw[0] + 0x76);
            r[5] = r[2];
            if (call.callGuest(8, 0x1f96c0, 0x200bd0)) // GetWeaponNamePutX
                return;
        L200bd0:
            r[3].ud[0] = sx(r[17].uw[0] + 0x2);
            if (sd(r[3].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[17].uw[0] << 3);
                    r[3].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(0x1da22f0u + r[4].uw[0]);
                    DC_MEMBER(MesLinePos, x, call.ram, r[3].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(r[19].uw[0] + 0x5);
                    r[2].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(0x1da22f4u + r[4].uw[0]);
                    DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x26);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L200c18:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x200b74))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x200c34)) // MenuTextureReload
            return;
    L200c34:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x14dd90, 0x200c44)) // ClsMes::Step
            return;
    L200c44:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x153310, 0x200c54)) // ClsMes::DrawMesWin
            return;
    L200c54:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x200a40, 0x200a74, 0x200a84, 0x200b0c, 0x200b54, 0x200b64, 0x200b9c, 0x200bc0, 0x200bd0, 0x200b74,
               0x200c34, 0x200c44, 0x200c54);

    // void WeaponMenuAttachWepKey(): the attach mode's weapon keys.
    DC_ROUTINE(0x200120, "WeaponMenuAttachWepKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x200148: goto L200148;
        case 0x200160: goto L200160;
        case 0x200198: goto L200198;
        case 0x200228: goto L200228;
        case 0x200244: goto L200244;
        case 0x20028c: goto L20028c;
        case 0x2002a0: goto L2002a0;
        case 0x2002c4: goto L2002c4;
        case 0x200300: goto L200300;
        case 0x200310: goto L200310;
        case 0x200324: goto L200324;
        case 0x200354: goto L200354;
        case 0x200368: goto L200368;
        case 0x200394: goto L200394;
        case 0x2003d4: goto L2003d4;
        case 0x2003e4: goto L2003e4;
        case 0x200400: goto L200400;
        case 0x200414: goto L200414;
        case 0x20041c: goto L20041c;
        case 0x200438: goto L200438;
        case 0x2004c4: goto L2004c4;
        case 0x2004d8: goto L2004d8;
        case 0x2004f4: goto L2004f4;
        default: break;
        }
        call.open(0x260, saves);
        r[16] = {};
        if (call.callGuest(8, 0x1f3f00, 0x200148)) // GetNowSelectWeapon
            return;
    L200148:
        r[17] = r[2];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, 0x12b870, 0x200160)) // CGamePad::Down
            return;
    L200160:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(wepMenu(call.ram).boardCursor);
            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).boardCursor = r[2].uw[0];
            }
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x200198)) // GetWeaponHoleNum
            return;
    L200198:
        r[18] = r[2];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(wepMenu(call.ram).boardCursor);
        r[3].ud[0] = sx(r[18].uw[0] - 0x1);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).boardCursor = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
            if (sd(r[3].ud[0]) < 0)
            {
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).boardCursor = 0;
                r[3].ud[0] = 8;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                goto L200510;
            }
        }
        if (sd(r[18].ud[0]) <= 0)
        {
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).boardCursor = 0;
            r[3].ud[0] = 8;
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
        }
        else
        {
            if (r[16].ud[0] == 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x200228)) // CGamePad::Down
                    return;
            L200228:
                if (r[2].ud[0] != 0)
                {
                    if (sd(r[18].ud[0]) <= 0)
                    {
                        r[4].ud[0] = 2;
                        if (call.callGuest(8, 0x22cef0, 0x200244)) // ComMenuSePlay
                            return;
                    L200244:
                        goto L200510;
                    }
                    r[1].ud[0] = 0x1da0000;
                    r[16].ud[0] = sx(wepMenu(call.ram).boardCursor);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData)));
                    r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[20].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
                        r[19].ud[0] = sx(r[2].uw[0] + 0x28);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[2].uw[0] + 0x28)));
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22cef0, 0x20028c)) // ComMenuSePlay
                                return;
                        L20028c:
                            goto L200510;
                        }
                        r[4].ud[0] = 6;
                        if (call.callGuest(8, 0x22cef0, 0x2002a0)) // ComMenuSePlay
                            return;
                    L2002a0:
                        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData)));
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[19].uw[0])));
                        r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                        r[2].ud[0] = 0x1da0000;
                        r[4].ud[0] = 0x1d9ebc0;
                        r[5].ud[0] = sx(r[3].uw[0] + 0x28);
                        if (call.callGuest(8, 0x22e5d0, 0x2002c4)) // MenuDataSwap
                            return;
                    L2002c4:
                        DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData) = static_cast<uint16_t>(r[18].uw[0]);
                        DC_MEMBER(AttachList, itemId, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                        r[1].ud[0] = 0x1da0000;
                        DC_FIELD(HaveItem, fromSlot, call.ram, w.menuHaveData) = wepMenu(call.ram).boardCursor;
                        r[3].ud[0] = 9;
                        r[2].ud[0] = sx(w.menuHaveData);
                        DC_FIELD(HaveItem, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[6] = {};
                        if (call.callGuest(8, 0x225b60, 0x200300)) // WeaponAllValueSet
                            return;
                    L200300:
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x1fc050, 0x200310)) // WeaponMenuCheckElemValue
                            return;
                    L200310:
                        goto L200510;
                    }
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                    if (call.callGuest(8, 0x1d0f50, 0x200324)) // GetWeaponData
                        return;
                L200324:
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[16].uw[0] + r[2].uw[0]) + 0xb)));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData)));
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = 2;
                        if (r[5].ud[0] != r[4].ud[0])
                        {
                            if (call.callGuest(8, 0x22cef0, 0x200354)) // ComMenuSePlay
                                return;
                        L200354:
                            goto L200510;
                        }
                    }
                    r[4].ud[0] = 5;
                    if (call.callGuest(8, 0x22cef0, 0x200368)) // ComMenuSePlay
                        return;
                L200368:
                    r[2].ud[0] = sx((r[16].uw[0] << 5) + r[17].uw[0]);
                    r[16].ud[0] = sx(r[2].uw[0] + 0x28);
                    r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[2].uw[0] + 0x28)));
                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData)));
                    r[4] = r[16];
                    r[2].ud[0] = 0x1da0000;
                    r[5].ud[0] = 0x1d9ebc0;
                    if (call.callGuest(8, 0x22e5d0, 0x200394)) // MenuDataSwap
                        return;
                L200394:
                    DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                    DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData) = static_cast<uint16_t>(r[18].uw[0]);
                    r[1].ud[0] = 0x1da0000;
                    DC_FIELD(HaveItem, fromSlot, call.ram, w.menuHaveData) = wepMenu(call.ram).boardCursor;
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
                    r[2].ud[0] = sx(w.menuHaveData);
                    DC_FIELD(HaveItem, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x160);
                    r[6] = {};
                    if (call.callGuest(8, 0x225b60, 0x2003d4)) // WeaponAllValueSet
                        return;
                L2003d4:
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x160);
                    if (call.callGuest(8, 0x1fc050, 0x2003e4)) // WeaponMenuCheckElemValue
                        return;
                L2003e4:
                    goto L200510;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b870, 0x200400)) // CGamePad::Down
                    return;
            L200400:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x200414)) // ComMenuSePlay
                        return;
                L200414:
                    if (call.callGuest(8, 0x1ff6b0, 0x20041c)) // WepAttachHaveCancel
                        return;
                L20041c:
                    goto L200510;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x2000;
                if (call.callGuest(8, 0x12b870, 0x200438)) // CGamePad::Down
                    return;
            L200438:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[4].ud[0] = sx(wepMenu(call.ram).boardCursor);
                    r[3].ud[0] = sx(r[18].uw[0] - 0x1);
                    r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).boardCursor = r[4].uw[0] + 0x1;
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(wepMenu(call.ram).boardCursor);
                        if (sd(r[3].ud[0]) > 0)
                            goto L200510;
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).boardCursor = 0;
                        goto L200510;
                    }
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).screen = static_cast<uint16_t>(0xa);
                    r[1].ud[0] = 0x1da0000;
                    r[4].ud[0] = sx(wepMenu(call.ram).boardScroll);
                    r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).boardCursor = r[3].uw[0];
                    goto L200510;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x80;
                if (call.callGuest(8, 0x12b870, 0x2004c4)) // CGamePad::Down
                    return;
            L2004c4:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x2004d8)) // ComMenuSePlay
                        return;
                L2004d8:
                    goto L200510;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x4000;
                if (call.callGuest(8, 0x12b870, 0x2004f4)) // CGamePad::Down
                    return;
            L2004f4:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 0xb;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).row = static_cast<uint8_t>(0);
                }
            }
        }
    L200510:
        call.close(0x260, saves);
    }
    DC_RESUMES(0x200120, 0x200148, 0x200160, 0x200198, 0x200228, 0x200244, 0x20028c, 0x2002a0, 0x2002c4, 0x200300,
               0x200310, 0x200324, 0x200354, 0x200368, 0x200394, 0x2003d4, 0x2003e4, 0x200400, 0x200414, 0x20041c,
               0x200438, 0x2004c4, 0x2004d8, 0x2004f4);

    // void WeaponMenuAttachKey(): the attach mode's keys.
    DC_ROUTINE(0x200540, "WeaponMenuAttachKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20055c: goto L20055c;
        case 0x200588: goto L200588;
        case 0x200594: goto L200594;
        case 0x2005d0: goto L2005d0;
        case 0x20060c: goto L20060c;
        case 0x20061c: goto L20061c;
        case 0x200628: goto L200628;
        case 0x20067c: goto L20067c;
        case 0x20069c: goto L20069c;
        case 0x2006f4: goto L2006f4;
        case 0x200704: goto L200704;
        case 0x200718: goto L200718;
        case 0x200734: goto L200734;
        case 0x200748: goto L200748;
        case 0x200750: goto L200750;
        case 0x20076c: goto L20076c;
        case 0x200788: goto L200788;
        case 0x200794: goto L200794;
        default: break;
        }
        call.open(0x40, saves);
        if (call.callGuest(8, 0x22ef60, 0x20055c)) // PersonalBoardKey
            return;
    L20055c:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).attachPicked));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 9;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).screen = static_cast<uint16_t>(r[2].uw[0]);
                if (call.callGuest(8, 0x1f3f00, 0x200588)) // GetNowSelectWeapon
                    return;
            L200588:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                if (call.callGuest(8, 0x231f10, 0x200594)) // GetWeaponHoleNum
                    return;
            L200594:
                r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).boardCursor = r[3].uw[0];
                goto L200794;
            }
            r[3].ud[0] = 8;
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x2005d0)) // CGamePad::Down
                return;
        L2005d0:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(wepMenu(call.ram).boardPage);
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L200794;
                    }
                    r[4].ud[0] = sx(w.menuHaveData);
                    if (call.callGuest(8, 0x22e440, 0x20060c)) // InitHaveData
                        return;
                L20060c:
                    r[2].ud[0] = 0x1da0000;
                    r[4].ud[0] = 0x1d9ebc0;
                    if (call.callGuest(8, 0x22e4b0, 0x20061c)) // InitHaveAttach
                        return;
                L20061c:
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x200628)) // ComMenuSePlay
                        return;
                L200628:
                    goto L200794;
                }
                r[3].ud[0] = sx((world().menuUserStatus + 0x504) + 0x7ff8);
                r[1].ud[0] = 0x1da0000;
                r[16].ud[0] = sx(r[3].uw[0] + (wepMenu(call.ram).boardCursor << 5));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData)));
                    r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L20070c;
                }
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x20067c)) // ComMenuSePlay
                    return;
            L20067c:
                r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData)));
                r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                r[4] = r[16];
                r[2].ud[0] = 0x1da0000;
                r[5].ud[0] = 0x1d9ebc0;
                if (call.callGuest(8, 0x22e5d0, 0x20069c)) // MenuDataSwap
                    return;
            L20069c:
                DC_FIELD(HaveItem, itemId, call.ram, w.menuHaveData) = static_cast<uint16_t>(r[18].uw[0]);
                half(call, r[16].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
                r[1].ud[0] = 0x1da0000;
                DC_FIELD(HaveItem, fromSlot, call.ram, w.menuHaveData) = wepMenu(call.ram).boardCursor;
                DC_FIELD(HaveItem, kind, call.ram, w.menuHaveData) = 0xa;
                r[4].ud[0] = sx(w.menuHaveData);
                r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])))) < 81 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).attachPicked = static_cast<uint8_t>(r[3].uw[0]);
                    goto L200794;
                }
                if (call.callGuest(8, 0x22e440, 0x2006f4)) // InitHaveData
                    return;
            L2006f4:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1d9ebc0;
                if (call.callGuest(8, 0x22e4b0, 0x200704)) // InitHaveAttach
                    return;
            L200704:
                goto L200794;
            L20070c:
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x200718)) // ComMenuSePlay
                    return;
            L200718:
                goto L200794;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x200734)) // CGamePad::Down
                return;
        L200734:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x200748)) // ComMenuSePlay
                    return;
            L200748:
                if (call.callGuest(8, 0x1ff6b0, 0x200750)) // WepAttachHaveCancel
                    return;
            L200750:
                goto L200794;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x12b870, 0x20076c)) // CGamePad::Down
                return;
        L20076c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(world().menuUserStatus);
                r[4].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                if (call.callGuest(8, 0x231d90, 0x200788)) // SeitonAttachBoard
                    return;
            L200788:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x200794)) // ComMenuSePlay
                    return;
            }
        }
    L200794:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x200540, 0x20055c, 0x200588, 0x200594, 0x2005d0, 0x20060c, 0x20061c, 0x200628, 0x20067c, 0x20069c,
               0x2006f4, 0x200704, 0x200718, 0x200734, 0x200748, 0x200750, 0x20076c, 0x200788, 0x200794);

    // void DrawWepStatus(int, int, WEAPON_HAVE *, int, int): a weapon's status drawn.
    DC_ROUTINE(0x1f91f0, "DrawWepStatus__FiiP11WEAPON_HAVEii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1f9274: goto L1f9274;
        case 0x1f92a8: goto L1f92a8;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[8];
        r[3] = {};
        if (r[7].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x34);
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0xd4;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[3].uw[0];
        r[3].ud[0] = 0xac;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = 0x34;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[18].uw[0] + 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[3].uw[0];
        r[2].ud[0] = 0x33;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x1f9274)) // DrawMenu2DSprite
            return;
    L1f9274:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293030;
        r[4].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x50) = r[19].uw[0] + 0x3e;
        r[2].ud[0] = sx(r[18].uw[0] + 0xf);
        DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[5] = r[17];
        r[6] = r[16];
        if (call.callGuest(8, 0x1f8d30, 0x1f92a8)) // DrawWepDamageDraw
            return;
    L1f92a8:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1f91f0, 0x1f9274, 0x1f92a8);

    // void DrawWeaponNameBoard(int, int, int, int, int): the weapon's name board drawn.
    DC_ROUTINE(0x1f9580, "DrawWeaponNameBoard__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f9620: goto L1f9620;
        case 0x1f9664: goto L1f9664;
        case 0x1f96a4: goto L1f96a4;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[7];
        r[16] = r[8];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x30) = r[4].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] + 0x1);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x34) = r[3].uw[0];
        r[6].ud[0] = 0x28;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x38) = r[6].uw[0];
        r[5].ud[0] = 0x1f;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3c) = r[5].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = r[4].uw[0] + 0x28;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = r[3].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = 0x99;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = r[5].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[4].uw[0] + 0xac;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[3].uw[0];
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[5].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0xe0;
        r[2].ud[0] = 0x1a8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[6].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[3].uw[0];
        r[7].ud[0] = r[8].ud[0] & 0xff;
        r[8].ud[0] = r[8].ud[0] & 0xff;
        r[9] = r[7];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[10] = r[17];
        if (call.callGuest(8, 0x22cf90, 0x1f9620)) // DrawMenu2DSprite
            return;
    L1f9620:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0x108;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0x1a8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 0x78;
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
        r[7].ud[0] = r[16].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[10] = r[17];
        if (call.callGuest(8, 0x22cf90, 0x1f9664)) // DrawMenu2DSprite
            return;
    L1f9664:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0xd4;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0x1d4;
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[2].uw[0];
        r[7].ud[0] = r[16].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[10] = r[17];
        if (call.callGuest(8, 0x22cf90, 0x1f96a4)) // DrawMenu2DSprite
            return;
    L1f96a4:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1f9580, 0x1f9620, 0x1f9664, 0x1f96a4);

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
    DC_ROUTINE(0x1f9eb0, "DrawLimmitMax__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f9f00: goto L1f9f00;
        default: break;
        }
        call.open(0x30, saves);
        r[7] = r[6];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0xf8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = 0x158;
        r[3].ud[0] = 0x1e;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = r[3].uw[0];
        r[2].ud[0] = 0xa;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x10) = r[4].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x14) = r[5].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x18) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1c) = r[2].uw[0];
        r[4].ud[0] = sx(w.wepStatusTexture);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x22cf20, 0x1f9f00)) // DrawMenu2DSprite
            return;
    L1f9f00:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f9eb0, 0x1f9f00);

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
    DC_ROUTINE(0x1fa870, "DrawWeaponElemTag__FiiP11WEAPON_HAVEiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1fa8d4: goto L1fa8d4;
        case 0x1fa94c: goto L1fa94c;
        case 0x1fa980: goto L1fa980;
        case 0x1fa9e0: goto L1fa9e0;
        case 0x1fa9d0: goto L1fa9d0;
        case 0x1faa1c: goto L1faa1c;
        case 0x1faabc: goto L1faabc;
        case 0x1fab30: goto L1fab30;
        case 0x1fab3c: goto L1fab3c;
        case 0x1fab58: goto L1fab58;
        case 0x1fab90: goto L1fab90;
        case 0x1fabb8: goto L1fabb8;
        case 0x1faa74: goto L1faa74;
        case 0x1fac60: goto L1fac60;
        default: break;
        }
        call.open(0x170, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[23] = r[4];
        r[30] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[9];
        r[17] = {};
        r[2].ud[0] = 1;
        if (r[20].ud[0] == r[2].ud[0])
        {
            r[4] = r[8];
            if (call.callGuest(8, 0x1d0f50, 0x1fa8d4)) // GetWeaponData
                return;
        L1fa8d4:
            r[17] = r[2];
        }
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[21].uw[0])));
        r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 3);
            r[5].ud[0] = sx((r[30].uw[0] + 0x24) + r[3].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0xd4;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[3].uw[0] + 0x68;
            r[4].ud[0] = 0x2c;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[4].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[23].uw[0] + 0x6;
            r[2].ud[0] = sx(r[5].uw[0] + 0x1);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[3].uw[0];
            r[4].ud[0] = sx(w.wepStatusTexture);
            r[5].ud[0] = sx(call.sp() + 0x120);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x1fa94c)) // DrawMenu2DSprite
                return;
        }
    L1fa94c:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293100;
        r[3].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0) = r[23].uw[0] + 0x4a;
        r[3].ud[0] = sx(r[30].uw[0] + 0x30);
        r[2].ud[0] = sx(call.sp() + 0xd4);
        DC_MEMBER(ScreenRect, y, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x20cdd0, 0x1fa980)) // GetNowWeaponRate
            return;
    L1fa980:
        f[20] = f[0];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x293110;
        r[7].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[3].uw[0], &r[6]);
        f[3] = wepElemAttachUp(call.ram).elem4;
        sq(call.ram, r[7].uw[0], &r[6]);
        DC_MEMBER(DrawWeaponElemTagFrame, attachUps[4], call.ram, r[7].uw[0] + 0x10) = f[3];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x293130;
        r[7].ud[0] = sx(call.sp() + 0x100);
        lq(call.ram, r[3].uw[0], &r[6]);
        f[3] = wepElemCompare(call.ram).elem4;
        sq(call.ram, r[7].uw[0], &r[6]);
        DC_MEMBER(DrawWeaponElemTagFrame, compare[4], call.ram, r[7].uw[0] + 0x10) = f[3];
        if (r[20].ud[0] == 0)
        {
            r[18] = {};
            goto L1fa9f0;
            for (;;)
            {
            L1fa9d0:
                r[5].ud[0] = sx(r[18].uw[0] + 0x8);
                r[4] = r[21];
                if (call.callGuest(8, 0x225970, 0x1fa9e0)) // GetWeaponAttachStatusUp
                    return;
            L1fa9e0:
                r[3].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
                DC_ELEMENT(DrawWeaponElemTagFrame, attachUps, call.ram, r[3].uw[0] + 0xe0) = r[2].uw[0];
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1fa9f0:
                r[3].ud[0] = sd(r[18].ud[0]) < 5 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1fa9d0))
                    return;
            }
        }
        r[3].ud[0] = 1;
        if (r[20].ud[0] == r[3].ud[0])
        {
            if (r[17].ud[0] != 0)
            {
                r[7] = {};
                goto L1faa38;
                for (;;)
                {
                L1faa1c:
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[7].uw[0] << 1) + r[17].uw[0]) + 0x12)));
                    r[3].ud[0] = sx((r[7].uw[0] << 2) + call.sp());
                    DC_ELEMENT(DrawWeaponElemTagFrame, compare, call.ram, r[3].uw[0] + 0x100) = r[6].uw[0];
                    r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                L1faa38:
                    r[3].ud[0] = sd(r[7].ud[0]) < 5 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1faa1c))
                        return;
                }
            }
        }
        r[3].ud[0] = 0x290000;
        r[7].ud[0] = 0x293148;
        r[6].ud[0] = sx(call.sp() + 0x160);
        f[0] = wepElemBarValues(call.ram).base;
        dword(call, r[6].uw[0]) = dword(call, r[7].uw[0]);
        DC_MEMBER(DrawWeaponElemTagFrame, barValues[2], call.ram, r[6].uw[0] + 0x8) = f[0];
        r[3].ud[0] = 0x64;
        DC_MEMBER(DrawWeaponElemTagFrame, barValues[0], call.ram, call.sp() + 0x160) = r[3].uw[0];
        r[17] = {};
        goto L1fabd0;
        for (;;)
        {
        L1faa74:
            r[22] = {};
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_MEMBER(DrawWeaponElemTagFrame, elementValue, call.ram, call.sp() + 0xb0) = r[3].uw[0] + 0x17;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, r[3].uw[0] + 0x17)));
            DC_MEMBER(DrawWeaponElemTagFrame, elementOffset, call.ram, call.sp() + 0xc0) = r[17].uw[0] << 2;
            r[2].ud[0] = sx(r[3].uw[0] + DC_ELEMENT(DrawWeaponElemTagFrame, attachUps, call.ram, (DC_MEMBER(DrawWeaponElemTagFrame, elementOffset, call.ram, call.sp() + 0xc0) + call.sp()) + 0xe0));
            r[18].ud[0] = sx(call.sp() + 0x164);
            DC_MEMBER(DrawWeaponElemTagFrame, barValues[1], call.ram, r[18].uw[0]) = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponElemTagFrame, barValues[1], call.ram, r[18].uw[0]));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x1faabc)) // fptosi
                return;
        L1faabc:
            DC_MEMBER(DrawWeaponElemTagFrame, barValues[1], call.ram, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sd(sx(DC_MEMBER(DrawWeaponElemTagFrame, barValues[1], call.ram, r[18].uw[0]))) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_MEMBER(DrawWeaponElemTagFrame, barValues[1], call.ram, r[18].uw[0]) = r[2].uw[0];
                r[22].ud[0] = 1;
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, DC_MEMBER(DrawWeaponElemTagFrame, elementValue, call.ram, call.sp() + 0xb0))));
            r[3].ud[0] = sx(call.sp() + 0x168);
            DC_MEMBER(DrawWeaponElemTagFrame, barValues[2], call.ram, r[3].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sd(sx(DC_MEMBER(DrawWeaponElemTagFrame, barValues[2], call.ram, r[3].uw[0]))) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_MEMBER(DrawWeaponElemTagFrame, barValues[2], call.ram, r[3].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_MEMBER(DrawWeaponElemTagFrame, barValues[1], call.ram, r[18].uw[0]) << 7);
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponElemTagFrame, barValues[0], call.ram, call.sp() + 0x160));
            f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1fab30)) // fptosi
                return;
        L1fab30:
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1fab3c)) // fptosi
                return;
        L1fab3c:
            r[4].ud[0] = sx(DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0));
            r[3].ud[0] = sx(call.sp() + 0xd4);
            r[5].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, r[3].uw[0]));
            r[6] = r[2];
            r[7] = r[22];
            if (call.callGuest(8, 0x1f9e40, 0x1fab58)) // DrawWeaponStatusWaku
                return;
        L1fab58:
            r[3].ud[0] = sx(DC_ELEMENT(DrawWeaponElemTagFrame, compare, call.ram, (DC_MEMBER(DrawWeaponElemTagFrame, elementOffset, call.ram, call.sp() + 0xc0) + call.sp()) + 0x100));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, DC_MEMBER(DrawWeaponElemTagFrame, elementValue, call.ram, call.sp() + 0xb0))));
            r[10].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            r[7].ud[0] = sx(r[17].uw[0] + 0x7);
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = 0x80;
            r[6].ud[0] = sx(call.sp() + 0x160);
            r[8] = r[19];
            r[9] = r[20];
            if (call.callGuest(8, 0x1f9c20, 0x1fab90)) // WepStatusVolumeDraw
                return;
        L1fab90:
            if (r[22].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0) + 0x2);
                r[2].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0xd4));
                r[5].ud[0] = sx(r[2].uw[0] + 0x4);
                r[6].ud[0] = 0x80;
                if (call.callGuest(8, 0x1f9eb0, 0x1fabb8)) // DrawLimmitMax
                    return;
            }
        L1fabb8:
            r[6].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0xd4) + 0x18);
            r[3].ud[0] = sx(call.sp() + 0xd4);
            DC_MEMBER(ScreenRect, y, call.ram, r[3].uw[0]) = r[6].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1fabd0:
            r[3].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1faa74))
                return;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = 0xd4;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = 0x190;
            r[3].ud[0] = 0x42;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = 0x16;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[23].uw[0] + 0x8a;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = (r[30].uw[0] + 0x30) + (((r[16].uw[0] << 1) + r[16].uw[0]) << 3);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = 0x15;
            r[2].ud[0] = sx(((((r[19].uw[0] << 3) - r[19].uw[0]) << 3) - r[19].uw[0]) << 1);
            r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
            r[4].ud[0] = sx(w.wepStatusTexture);
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x22cf20, 0x1fac60)) // DrawMenu2DSprite
                return;
        }
    L1fac60:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x170, saves);
    }
    DC_RESUMES(0x1fa870, 0x1fa8d4, 0x1fa94c, 0x1fa980, 0x1fa9e0, 0x1fa9d0, 0x1faa1c, 0x1faabc, 0x1fab30, 0x1fab3c,
               0x1fab58, 0x1fab90, 0x1fabb8, 0x1faa74, 0x1fac60);

    // void DrawWeaponTagBoard(int, int, WEAPON_HAVE *, int, int, int): the weapon's tag board drawn.
    DC_ROUTINE(0x1faff0, "DrawWeaponTagBoard__FiiP11WEAPON_HAVEiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fb114: goto L1fb114;
        case 0x1fb058: goto L1fb058;
        case 0x1fb17c: goto L1fb17c;
        case 0x1fb1a4: goto L1fb1a4;
        case 0x1fb1cc: goto L1fb1cc;
        default: break;
        }
        call.open(0xe0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[22] = r[7];
        r[23] = r[8];
        r[18] = r[9];
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
        r[17] = {};
        r[30] = {};
        r[3].ud[0] = 1;
        DC_MEMBER(DrawWeaponTagBoardFrame, step, call.ram, call.sp() + 0xa0) = r[3].uw[0];
        DC_MEMBER(DrawWeaponTagBoardFrame, turned, call.ram, call.sp() + 0xb0) = 0;
        goto L1fb120;
        for (;;)
        {
        L1fb058:
            r[4].ud[0] = 0x80;
            if (r[16].ud[0] == r[17].ud[0])
            {
                r[2].ud[0] = sx(DC_MEMBER(DrawWeaponTagBoardFrame, turned, call.ram, call.sp() + 0xb0));
                if (r[2].ud[0] != 0)
                {
                    r[17] = r[16];
                    goto L1fb090;
                }
                r[17].ud[0] = 2;
                DC_MEMBER(DrawWeaponTagBoardFrame, step, call.ram, call.sp() + 0xa0) = 0xffffffff;
                r[2].ud[0] = 1;
                DC_MEMBER(DrawWeaponTagBoardFrame, turned, call.ram, call.sp() + 0xb0) = r[2].uw[0];
            }
        L1fb090:
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[4].ud[0] = 0x40;
                }
            }
            r[3].ud[0] = sx((r[17].uw[0] << 4) + r[17].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = (r[3].uw[0] + (r[3].uw[0] << 2)) << 1;
            r[3].ud[0] = 0xd4;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
            r[2].ud[0] = 0xaa;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[7].ud[0] = r[4].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4].ud[0] = sx(w.wepStatusTexture);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[10] = r[18];
            if (call.callGuest(8, 0x22cf90, 0x1fb114)) // DrawMenu2DSprite
                return;
        L1fb114:
            r[3].ud[0] = sx(DC_MEMBER(DrawWeaponTagBoardFrame, step, call.ram, call.sp() + 0xa0));
            r[17].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[30].ud[0] = sx(r[30].uw[0] + 0x1);
        L1fb120:
            r[3].ud[0] = sd(r[30].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fb058))
                return;
        }
        if (r[19].ud[0] != 0)
        {
            r[3].ud[0] = 2;
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[16].ud[0] != r[3].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        goto L1fb1cc;
                    }
                    r[4] = r[21];
                    r[5] = r[20];
                    r[6] = r[19];
                    r[7] = r[22];
                    r[8] = r[23];
                    r[9] = r[18];
                    if (call.callGuest(8, 0x1fa0b0, 0x1fb17c)) // DrawWeaponStatusTag
                        return;
                L1fb17c:
                    goto L1fb1cc;
                }
                r[4] = r[21];
                r[5] = r[20];
                r[6] = r[19];
                r[7] = r[22];
                r[8] = r[23];
                r[9] = r[18];
                if (call.callGuest(8, 0x1fa870, 0x1fb1a4)) // DrawWeaponElemTag
                    return;
            L1fb1a4:
                goto L1fb1cc;
            }
            r[4] = r[21];
            r[5] = r[20];
            r[6] = r[19];
            r[7] = r[22];
            r[8] = r[23];
            r[9] = r[18];
            if (call.callGuest(8, 0x1faca0, 0x1fb1cc)) // DrawWeaponVsMonster
                return;
        }
    L1fb1cc:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1faff0, 0x1fb114, 0x1fb058, 0x1fb17c, 0x1fb1a4, 0x1fb1cc);

    // void DrawWepHole(int, int, WEAPON_HAVE *, int, int): the weapon's attachment slots drawn.
    DC_ROUTINE(0x20b2e0, "DrawWepHole__FiiP11WEAPON_HAVEii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x20b34c: goto L20b34c;
        case 0x20b390: goto L20b390;
        case 0x20b40c: goto L20b40c;
        case 0x20b420: goto L20b420;
        case 0x20b43c: goto L20b43c;
        case 0x20b4c4: goto L20b4c4;
        case 0x20b530: goto L20b530;
        case 0x20b3a0: goto L20b3a0;
        default: break;
        }
        call.open(0xf0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[8];
        r[3].ud[0] = sd(r[21].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L20b330;
        r[1].ud[0] = sd(r[21].ud[0]) < 621 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L20b330:
        }
        else
        {
            if (r[19].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[19].uw[0])));
                if (call.callGuest(8, 0x1d0f50, 0x20b34c)) // GetWeaponData
                    return;
            L20b34c:
                r[23] = r[2];
                r[2].ud[0] = 0x290000;
                r[6].ud[0] = sx(call.sp() + 0xe0);
                r[3].ud[0] = dword(call, 0x293948u);
                r[2].ud[0] = wepHoleColors(call.ram).color2B;
                dword(call, r[6].uw[0]) = r[3].ud[0];
                byte(call, r[6].uw[0] + 0x8) = static_cast<uint8_t>(r[2].uw[0]);
                f[1] = bozo::ps2f::fromInt(r[21].uw[0]);
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x20b390)) // fptosi
                    return;
            L20b390:
                r[21] = r[2];
                r[16] = {};
                goto L20b538;
            L20b3a0:
                r[3].ud[0] = sx(r[16].uw[0] + r[23].uw[0]);
                r[22].ud[0] = sx(r[3].uw[0] + 0xb);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponData, slots, call.ram, r[3].uw[0] + 0xb)));
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[16].uw[0] + r[19].uw[0]) + 0xe8)));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0xd4;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = 0x134;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = 0x1a;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 0xd;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[21].uw[0] + 0x8;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[20].uw[0] + 0x10;
                        r[2].ud[0] = 0x41d00000;
                        f[12] = r[2].uw[0];
                        if (call.callGuest(8, 0x1110b0, 0x20b40c)) // fptosi
                            return;
                    L20b40c:
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                        r[2].ud[0] = 0x41400000;
                        f[12] = r[2].uw[0];
                        if (call.callGuest(8, 0x1110b0, 0x20b420)) // fptosi
                            return;
                    L20b420:
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
                        r[4].ud[0] = sx(w.wepStatusTexture);
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        r[6].ud[0] = sx(call.sp() + 0xb0);
                        r[7] = r[18];
                        if (call.callGuest(8, 0x22cf20, 0x20b43c)) // DrawMenu2DSprite
                            return;
                    }
                L20b43c:
                    r[3].ud[0] = 0xe0;
                    r[17] = {};
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, ((r[16].uw[0] << 5) + r[19].uw[0]) + 0x28)));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[3].ud[0] = 0x10a;
                        r[17].ud[0] = 1;
                    }
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0xd4;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[3].uw[0];
                    r[3].ud[0] = 0x2a;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[21].uw[0] + 0x1;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[20].uw[0] + 0x2;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0x29;
                    r[2].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 4);
                    r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
                    r[4].ud[0] = sx(w.wepStatusTexture);
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    r[7] = {};
                    r[8] = {};
                    r[9] = {};
                    if (call.callGuest(8, 0x22cf90, 0x20b4c4)) // DrawMenu2DSprite
                        return;
                L20b4c4:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponData, slots, call.ram, r[22].uw[0])));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L20b4ec;
                    r[3].ud[0] = sx(call.sp() + 0xe3);
                    if (r[17].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(call.sp() + 0xe6);
                        goto L20b4f0;
                    L20b4ec:
                        r[3].ud[0] = sx(call.sp() + 0xe0);
                    }
                L20b4f0:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[21].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[20].uw[0] + 0x1;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 0x2a;
                    r[2].ud[0] = 0x29;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                    r[4].ud[0] = sx(w.wepStatusTexture);
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    r[7].ud[0] = byte(call, r[3].uw[0]);
                    r[8].ud[0] = byte(call, r[3].uw[0] + 0x1);
                    r[9].ud[0] = byte(call, r[3].uw[0] + 0x2);
                    r[10] = r[18];
                    if (call.callGuest(8, 0x22cf90, 0x20b530)) // DrawMenu2DSprite
                        return;
                L20b530:
                    r[21].ud[0] = sx(r[21].uw[0] + 0x2a);
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L20b538:
                    r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x20b3a0))
                            return;
                        goto L20b3a0;
                    }
                }
            }
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x20b2e0, 0x20b34c, 0x20b390, 0x20b40c, 0x20b420, 0x20b43c, 0x20b4c4, 0x20b530, 0x20b3a0);

    // int WeaponDataChangeByRGate(WEAPON_HAVE *, int): a weapon's data changed by the gate; 1 when it changed.
    DC_ROUTINE(0x20fce0, "WeaponDataChangeByRGate__FP11WEAPON_HAVEi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20fd18: goto L20fd18;
        case 0x20fd74: goto L20fd74;
        case 0x20fdc0: goto L20fdc0;
        case 0x20ff4c: goto L20ff4c;
        case 0x20ffec: goto L20ffec;
        case 0x210094: goto L210094;
        case 0x210168: goto L210168;
        case 0x20fd84: goto L20fd84;
        case 0x20fda0: goto L20fda0;
        case 0x20fdb4: goto L20fdb4;
        case 0x20fdcc: goto L20fdcc;
        case 0x20fde4: goto L20fde4;
        case 0x20fdf4: goto L20fdf4;
        case 0x20fe14: goto L20fe14;
        case 0x20fefc: goto L20fefc;
        case 0x20ff14: goto L20ff14;
        case 0x20ff2c: goto L20ff2c;
        case 0x20ff44: goto L20ff44;
        case 0x20ff58: goto L20ff58;
        case 0x20ff74: goto L20ff74;
        case 0x20ff84: goto L20ff84;
        case 0x20ffd0: goto L20ffd0;
        case 0x20ffe4: goto L20ffe4;
        case 0x20fff8: goto L20fff8;
        case 0x210008: goto L210008;
        case 0x210078: goto L210078;
        case 0x21008c: goto L21008c;
        case 0x2100a4: goto L2100a4;
        case 0x2100d8: goto L2100d8;
        case 0x210134: goto L210134;
        case 0x210144: goto L210144;
        case 0x2101b4: goto L2101b4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[16] = {};
            r[6] = {};
            goto L20fd40;
            for (;;)
            {
            L20fd18:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(0x293960u + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[16].ud[0] = 1;
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L20fd40:
                r[2].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20fd18))
                    return;
            }
            r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L2101a4;
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29e2e0;
            r[2].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x20fd74: goto L20fd74;
                case 0x20fdc0: goto L20fdc0;
                case 0x20ff4c: goto L20ff4c;
                case 0x20ffec: goto L20ffec;
                case 0x210094: goto L210094;
                case 0x210168: goto L210168;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L20fd74:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e200;
            if (call.callGuest(8, 0x104698, 0x20fd84)) // printf
                return;
        L20fd84:
            r[2].ud[0] = 1;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e210;
                if (call.callGuest(8, 0x104698, 0x20fda0)) // printf
                    return;
            L20fda0:
            }
            else
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x232080, 0x20fdb4)) // GetWeaponMaxExp
                    return;
            L20fdb4:
                DC_FIELD(WeaponHave, abs, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                goto L2101b4;
            L20fdc0:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                if (call.callGuest(8, 0x1f3dc0, 0x20fdcc)) // IsDefaultWeapon
                    return;
            L20fdcc:
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e230;
                    if (call.callGuest(8, 0x104698, 0x20fde4)) // printf
                        return;
                L20fde4:
                    goto L2101b4;
                }
                if (call.callGuest(8, 0x1046f8, 0x20fdf4)) // rand
                    return;
            L20fdf4:
                r[16].ud[0] = r[2].ud[0] & 0x3;
                if (sd(r[2].ud[0]) < 0)
                {
                    if (r[16].ud[0] != 0)
                    {
                        r[16].ud[0] = sx(r[16].uw[0] - 0x4);
                    }
                }
                if (call.callGuest(8, 0x1046f8, 0x20fe14)) // rand
                    return;
            L20fe14:
                r[3].ud[0] = 3;
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                r[4].ud[0] = sx(r[2].uw[0] + 0x2);
                if (r[16].ud[0] == r[3].ud[0])
                    goto L20fec8;
                r[2].ud[0] = 2;
                if (r[16].ud[0] == r[2].ud[0])
                    goto L20fea4;
                r[3].ud[0] = 1;
                if (r[16].ud[0] != r[3].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        goto L20fee4;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[17].uw[0])));
                    DC_FIELD(WeaponHave, attack, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] - r[4].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[17].uw[0])));
                    if (sd(r[2].ud[0]) > 0)
                        goto L20fee4;
                    DC_FIELD(WeaponHave, attack, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                else
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[17].uw[0])));
                    DC_FIELD(WeaponHave, endurance, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] - r[4].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[17].uw[0])));
                    if (sd(r[2].ud[0]) < 0)
                    {
                        DC_FIELD(WeaponHave, endurance, call.ram, r[17].uw[0]) = static_cast<uint16_t>(0);
                        goto L20fee4;
                    L20fea4:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[17].uw[0])));
                        DC_FIELD(WeaponHave, speed, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] - r[4].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[17].uw[0])));
                        if (sd(r[2].ud[0]) < 0)
                        {
                            DC_FIELD(WeaponHave, speed, call.ram, r[17].uw[0]) = static_cast<uint16_t>(0);
                            goto L20fee4;
                        L20fec8:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[17].uw[0])));
                            DC_FIELD(WeaponHave, magic, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] - r[4].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[17].uw[0])));
                            if (sd(r[2].ud[0]) < 0)
                            {
                                DC_FIELD(WeaponHave, magic, call.ram, r[17].uw[0]) = static_cast<uint16_t>(0);
                            }
                        }
                    }
                }
            L20fee4:
                r[4].ud[0] = sx(r[17].uw[0] + 0x17);
                r[5].ud[0] = 5;
                r[6].ud[0] = 2;
                r[7].ud[0] = 3;
                if (call.callGuest(8, 0x20fbe0, 0x20fefc)) // LocalWeaponDataChange
                    return;
            L20fefc:
                r[4].ud[0] = sx(r[17].uw[0] + 0x1c);
                r[5].ud[0] = 3;
                r[6].ud[0] = 2;
                r[7] = r[6];
                if (call.callGuest(8, 0x20fbe0, 0x20ff14)) // LocalWeaponDataChange
                    return;
            L20ff14:
                r[4].ud[0] = sx(r[17].uw[0] + 0x1f);
                r[5].ud[0] = 3;
                r[6].ud[0] = 2;
                r[7] = r[6];
                if (call.callGuest(8, 0x20fbe0, 0x20ff2c)) // LocalWeaponDataChange
                    return;
            L20ff2c:
                r[4].ud[0] = sx(r[17].uw[0] + 0x22);
                r[5].ud[0] = 4;
                r[6].ud[0] = 2;
                r[7] = r[6];
                if (call.callGuest(8, 0x20fbe0, 0x20ff44)) // LocalWeaponDataChange
                    return;
            L20ff44:
                goto L2101b4;
            L20ff4c:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                if (call.callGuest(8, 0x1f3dc0, 0x20ff58)) // IsDefaultWeapon
                    return;
            L20ff58:
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e240;
                    if (call.callGuest(8, 0x104698, 0x20ff74)) // printf
                        return;
                L20ff74:
                    goto L2101b4;
                }
                if (call.callGuest(8, 0x1046f8, 0x20ff84)) // rand
                    return;
            L20ff84:
                r[3].ud[0] = 3;
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                r[5].ud[0] = sx(r[2].uw[0] + 0x3);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] + r[5].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x63;
                    DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e260;
                if (call.callGuest(8, 0x104698, 0x20ffd0)) // printf
                    return;
            L20ffd0:
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e270;
                if (call.callGuest(8, 0x104698, 0x20ffe4)) // printf
                    return;
            L20ffe4:
                goto L2101b4;
            L20ffec:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                if (call.callGuest(8, 0x1f3dc0, 0x20fff8)) // IsDefaultWeapon
                    return;
            L20fff8:
                if (sd(r[2].ud[0]) < 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x210008)) // rand
                        return;
                L210008:
                    r[3].ud[0] = 3;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[5].ud[0] = sx(r[2].uw[0] + 0x3);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                    DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] - r[5].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[0] = DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L210054;
                    }
                    DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]) = f[1];
                L210054:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[2].ud[0] = 1;
                        DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e290;
                    if (call.callGuest(8, 0x104698, 0x210078)) // printf
                        return;
                L210078:
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e270;
                    if (call.callGuest(8, 0x104698, 0x21008c)) // printf
                        return;
                L21008c:
                    goto L2101b4;
                L210094:
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e2a0;
                    if (call.callGuest(8, 0x104698, 0x2100a4)) // printf
                        return;
                L2100a4:
                    r[2].ud[0] = 1;
                    if (r[16].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(world().dunStatus);
                        if (r[2].ud[0] == 0)
                            goto L2101b4;
                        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea5230;
                        r[5] = r[16];
                        r[6].ud[0] = sx(w.dunWeaponFlag);
                        if (call.callGuest(8, 0x1db9660, 0x2100d8)) // EquipWeaponFrame
                            return;
                    L2100d8:
                        r[2].ud[0] = 5;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1e90000;
                            r[2].ud[0] = 0x1e97bc0;
                            world().dunShotEffect = r[2].uw[0];
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).weaponEffectKind = 0;
                        }
                        r[4].ud[0] = sx(world().dunStatus);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[16].uw[0] + r[4].uw[0]) + 0x4340)));
                        r[2].ud[0] = 0xaa8;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                        r[5].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea4080;
                        if (call.callGuest(8, 0x20cf30, 0x210134)) // MenuWeaponSpSet
                            return;
                    L210134:
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29e2b0;
                        if (call.callGuest(8, 0x104698, 0x210144)) // printf
                            return;
                    L210144:
                        goto L2101b4;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                    DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]) = f[0];
                    goto L2101b4;
                L210168:
                    f[1] = bozo::fdiv(call.ctx, DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]), 0x40800000u);
                    DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]) = f[1];
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L2101b4;
                    }
                    DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]) = r[2].uw[0];
                    goto L2101b4;
                L2101a4:
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e2c8;
                    if (call.callGuest(8, 0x104698, 0x2101b4)) // printf
                        return;
                }
            }
        L2101b4:
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x20fce0, 0x20fd18, 0x20fd74, 0x20fdc0, 0x20ff4c, 0x20ffec, 0x210094, 0x210168, 0x20fd84, 0x20fda0,
               0x20fdb4, 0x20fdcc, 0x20fde4, 0x20fdf4, 0x20fe14, 0x20fefc, 0x20ff14, 0x20ff2c, 0x20ff44, 0x20ff58,
               0x20ff74, 0x20ff84, 0x20ffd0, 0x20ffe4, 0x20fff8, 0x210008, 0x210078, 0x21008c, 0x2100a4, 0x2100d8,
               0x210134, 0x210144, 0x2101b4);

    // WEAPON_HAVE *GetNowSelectWeapon(): the weapon selected now (in menuUserStatus).
    DC_ROUTINE(0x1f3f00, "GetNowSelectWeapon__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).character));
        r[4].ud[0] = sx(w.menuUserStatus);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).weaponSlot));
        r[2].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
        return;
    }

    // void DrawNowEquipWeaponMark(int, int, int, int, int): the equipped weapon's mark drawn.
    DC_ROUTINE(0x22f9d0, "DrawNowEquipWeaponMark__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x22fa28: goto L22fa28;
        case 0x22fa64: goto L22fa64;
        case 0x22fab0: goto L22fab0;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x74) = r[5].uw[0];
        DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x78) = 0xc0;
        r[2].ud[0] = 0x28;
        DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x74);
        r[5].ud[0] = sx(call.sp() + 0x78);
        r[6].ud[0] = sx(call.sp() + 0x7c);
        r[7] = r[18];
        r[8] = r[17];
        if (call.callGuest(8, 0x22de80, 0x22fa28)) // MenuTextureClip
            return;
    L22fa28:
        r[4].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x74));
        r[3].ud[0] = sd(sx(r[4].uw[0] + DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x7c))) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L22fa4c;
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L22fa4c:
        }
        else
        {
            r[2].ud[0] = sx(w.perBrdTexture);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x22d0e0, 0x22fa64)) // MenuTextureReload
                return;
        L22fa64:
            r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x7c));
            r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x78));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0x114;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[3].uw[0];
            r[2].ud[0] = 0x28;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[4].uw[0];
            r[3].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x74));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[4].uw[0];
            r[4].ud[0] = sx(w.perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22fab0)) // DrawMenu2DSprite
                return;
        }
    L22fab0:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x22f9d0, 0x22fa28, 0x22fa64, 0x22fab0);

    // void WeaponAllValueSet(WEAPON_HAVE *, WEAPON_HAVE *, int): a weapon's values (its attack, endurance and
    // attributes) set from another's and its attachments.
    DC_ROUTINE(0x225b60, "WeaponAllValueSet__FP11WEAPON_HAVEP11WEAPON_HAVEi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x225ba4: goto L225ba4;
        case 0x225bc8: goto L225bc8;
        case 0x225bd4: goto L225bd4;
        case 0x225c08: goto L225c08;
        case 0x225c60: goto L225c60;
        case 0x225ca0: goto L225ca0;
        case 0x225c14: goto L225c14;
        case 0x225cb8: goto L225cb8;
        case 0x225cf4: goto L225cf4;
        case 0x225d10: goto L225d10;
        case 0x225d38: goto L225d38;
        case 0x225d80: goto L225d80;
        case 0x225dcc: goto L225dcc;
        case 0x225e18: goto L225e18;
        case 0x225e78: goto L225e78;
        case 0x225e48: goto L225e48;
        case 0x225ee4: goto L225ee4;
        case 0x225eb4: goto L225eb4;
        default: break;
        }
        call.open(0xd0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        r[16] = r[6];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x225ba4)) // GetWeaponData
            return;
    L225ba4:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
        {
            r[23].ud[0] = sx(r[22].uw[0] + 0x28);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = {};
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x103568, 0x225bc8)) // memset
                return;
        L225bc8:
            r[4] = r[22];
            if (call.callGuest(8, 0x20cdd0, 0x225bd4)) // GetNowWeaponRate
                return;
        L225bd4:
            f[20] = f[0];
            if (r[16].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f800000;
                f[20] = r[2].uw[0];
            }
            r[18] = {};
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[22].uw[0])));
            r[18].ud[0] = r[18].ud[0] | r[2].ud[0];
            r[4] = r[21];
            r[5] = r[22];
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x225c08)) // memcpy
                return;
        L225c08:
            r[16] = {};
            goto L225c94;
        L225c14:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponData, slots, call.ram, (r[16].uw[0] + r[17].uw[0]) + 0xb)));
            if (sd(r[2].ud[0]) > 0)
            {
                f[12] = 0x3f800000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, attachBytes, call.ram, (r[16].uw[0] + r[22].uw[0]) + 0xe8)));
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x40000000;
                    f[12] = r[2].uw[0];
                }
                r[20].ud[0] = sx(r[16].uw[0] << 5);
                r[19].ud[0] = sx(r[23].uw[0] + r[20].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5] = r[19];
                if (call.callGuest(8, 0x225810, 0x225c60)) // PlusAttachmentVolume
                    return;
            L225c60:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[19].uw[0])));
                r[2].ud[0] = 0x5a;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2] = r[19];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, statusFlags, call.ram, r[2].uw[0] + 0x4)));
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[18].ud[0] = r[18].ud[0] | r[3].ud[0];
                        }
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L225c94:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[22].uw[0])));
                if (call.callGuest(8, 0x231f10, 0x225ca0)) // GetWeaponHoleNum
                    return;
            L225ca0:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x225c14))
                        return;
                    goto L225c14;
                }
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x20f6e0, 0x225cb8)) // CheckWeaponOptionStatus
                return;
        L225cb8:
            DC_FIELD(WeaponHave, statusFlags, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x294170;
            r[3].ud[0] = sx(call.sp() + 0xc0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, attackMax, call.ram, r[17].uw[0])));
            DC_MEMBER(WeaponAllValueSetFrame, maxima[0], call.ram, call.sp() + 0xc0) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, magicMax, call.ram, r[17].uw[0])));
            DC_MEMBER(WeaponAllValueSetFrame, maxima[3], call.ram, call.sp() + 0xcc) = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(WeaponAllValueSetFrame, maxima[0], call.ram, call.sp() + 0xc0));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x225cf4)) // fptosi
                return;
        L225cf4:
            DC_MEMBER(WeaponAllValueSetFrame, maxima[0], call.ram, call.sp() + 0xc0) = r[2].uw[0];
            r[16].ud[0] = sx(call.sp() + 0xcc);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(WeaponAllValueSetFrame, maxima[3], call.ram, r[16].uw[0]));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x225d10)) // fptosi
                return;
        L225d10:
            DC_MEMBER(WeaponAllValueSetFrame, maxima[3], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[21].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponAllValueSetFrame, sum.values[0], call.ram, call.sp() + 0xa8)));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x225d38)) // fptosi
                return;
        L225d38:
            r[3].ud[0] = sx(DC_MEMBER(WeaponAllValueSetFrame, maxima[0], call.ram, call.sp() + 0xc0));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(WeaponAllValueSetFrame, maxima[0], call.ram, call.sp() + 0xc0))));
                DC_FIELD(WeaponHave, attack, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            else
            {
                DC_FIELD(WeaponHave, attack, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[21].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponAllValueSetFrame, sum.values[1], call.ram, call.sp() + 0xaa)));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x225d80)) // fptosi
                return;
        L225d80:
            r[6].ud[0] = sx(call.sp() + 0xc4);
            r[3].ud[0] = sx(DC_MEMBER(WeaponAllValueSetFrame, maxima[1], call.ram, r[6].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                DC_FIELD(WeaponHave, endurance, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            else
            {
                DC_FIELD(WeaponHave, endurance, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[21].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponAllValueSetFrame, sum.values[2], call.ram, call.sp() + 0xac)));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x225dcc)) // fptosi
                return;
        L225dcc:
            r[6].ud[0] = sx(call.sp() + 0xc8);
            r[3].ud[0] = sd(r[2].ud[0]) < sd(sx(DC_MEMBER(WeaponAllValueSetFrame, maxima[2], call.ram, r[6].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                DC_FIELD(WeaponHave, speed, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            else
            {
                DC_FIELD(WeaponHave, speed, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[21].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponAllValueSetFrame, sum.values[3], call.ram, call.sp() + 0xae)));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x225e18)) // fptosi
                return;
        L225e18:
            r[3].ud[0] = sx(DC_MEMBER(WeaponAllValueSetFrame, maxima[3], call.ram, r[16].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                DC_FIELD(WeaponHave, magic, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            else
            {
                DC_FIELD(WeaponHave, magic, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[16] = {};
            goto L225e9c;
            for (;;)
            {
            L225e48:
                r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x17);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, r[2].uw[0] + 0x17)));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(WeaponAllValueSetFrame, sum.elements[0], call.ram, (r[16].uw[0] + call.sp()) + 0xb0)));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[0], f[20]);
                if (call.callGuest(8, 0x1110b0, 0x225e78)) // fptosi
                    return;
            L225e78:
                r[3].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 0x63;
                    DC_ELEMENT(WeaponHave, elementValues, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                }
                else
                {
                    DC_ELEMENT(WeaponHave, elementValues, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L225e9c:
                r[3].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x225e48))
                    return;
            }
            r[16] = {};
            goto L225f08;
            for (;;)
            {
            L225eb4:
                r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, vsValues, call.ram, r[2].uw[0] + 0x1c)));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(WeaponAllValueSetFrame, sum.vsValues[0], call.ram, (r[16].uw[0] + call.sp()) + 0xb5)));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[0], f[20]);
                if (call.callGuest(8, 0x1110b0, 0x225ee4)) // fptosi
                    return;
            L225ee4:
                r[3].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 0x63;
                    DC_ELEMENT(WeaponHave, vsValues, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                }
                else
                {
                    DC_ELEMENT(WeaponHave, vsValues, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L225f08:
                r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x225eb4))
                    return;
            }
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x225b60, 0x225ba4, 0x225bc8, 0x225bd4, 0x225c08, 0x225c60, 0x225ca0, 0x225c14, 0x225cb8, 0x225cf4,
               0x225d10, 0x225d38, 0x225d80, 0x225dcc, 0x225e18, 0x225e78, 0x225e48, 0x225ee4, 0x225eb4);

    // void WeaponOptionStatusDraw(WEAPON_HAVE *, int, int, int): a weapon's status page drawn (its values and bars).
    DC_ROUTINE(0x20f7f0, "WeaponOptionStatusDraw__FP11WEAPON_HAVEiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20f83c: goto L20f83c;
        case 0x20f87c: goto L20f87c;
        case 0x20f89c: goto L20f89c;
        case 0x20f9a8: goto L20f9a8;
        case 0x20f8e0: goto L20f8e0;
        default: break;
        }
        call.open(0xc0, saves);
        r[22] = r[5];
        r[23] = r[7];
        r[16] = r[22];
        r[17] = r[6];
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[4].uw[0])));
        r[5] = {};
        goto L20f864;
        for (;;)
        {
        L20f83c:
            r[2].ud[0] = sx(r[4].uw[0] + (r[5].uw[0] << 5));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, statusFlags, call.ram, r[2].uw[0] + 0x2c)));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[18].ud[0] = r[18].ud[0] | r[3].ud[0];
                }
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L20f864:
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20f83c))
                return;
        }
        r[4] = r[18];
        if (call.callGuest(8, 0x20f6e0, 0x20f87c)) // CheckWeaponOptionStatus
            return;
    L20f87c:
        r[18] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e1c8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x20f89c)) // CTextureManager::GetTexture
            return;
    L20f89c:
        r[19] = r[2];
        if (r[19].ud[0] != 0)
        {
            r[20] = {};
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0xec;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0x50;
            r[4].ud[0] = 0x14;
            r[3].ud[0] = sx(call.sp() + 0xa8);
            DC_MEMBER(IntRect, w, call.ram, r[3].uw[0]) = r[4].uw[0];
            r[30].ud[0] = sx(call.sp() + 0xac);
            DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]) = r[4].uw[0];
            r[21].ud[0] = 1;
            goto L20f9d4;
            for (;;)
            {
            L20f8e0:
                r[3].ud[0] = 8;
                if (r[21].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0));
                    r[3].ud[0] = sx(r[4].uw[0] - DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[3].uw[0];
                }
                r[3].ud[0] = r[18].ud[0] & sx(1u << (r[21].uw[0] & 31));
                if (r[3].ud[0] != 0)
                {
                    r[3] = r[21];
                    r[1].ud[0] = sd(r[21].ud[0]) < 8 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(r[21].uw[0] - 0x7);
                    }
                    r[2].ud[0] = 8;
                    if (r[21].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        }
                    }
                    r[2].ud[0] = 9;
                    if (r[21].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                        }
                    }
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    r[2].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] + 0x50);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[16].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[17].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = 0x14;
                    r[2].ud[0] = 0x15;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    r[7] = r[23];
                    if (call.callGuest(8, 0x22cf20, 0x20f9a8)) // DrawMenu2DSprite
                        return;
                L20f9a8:
                    r[16].ud[0] = sx(r[16].uw[0] + DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8));
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    r[3].ud[0] = 5;
                    if (r[20].ud[0] == r[3].ud[0])
                    {
                        r[16] = r[22];
                        r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[30].uw[0]));
                        r[17].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                    }
                }
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L20f9d4:
                r[1].ud[0] = sd(r[21].ud[0]) < 14 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20f8e0))
                    return;
            }
        }
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x20f7f0, 0x20f83c, 0x20f87c, 0x20f89c, 0x20f9a8, 0x20f8e0);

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
    DC_ROUTINE(0x20cf30, "MenuWeaponSpSet__FP10CCharacterP11WEAPON_HAVE", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x20cf8c: goto L20cf8c;
        case 0x20cfa4: goto L20cfa4;
        case 0x20cfcc: goto L20cfcc;
        case 0x20cfdc: goto L20cfdc;
        case 0x20cfec: goto L20cfec;
        case 0x20cffc: goto L20cffc;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[17].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
                goto L20cf68;
        }
        goto L20d024;
    L20cf68:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
        r[3].ud[0] = 0x110;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29dd98;
            if (call.callGuest(8, 0x128700, 0x20cf8c)) // CFrame::SearchFrame
                return;
        L20cf8c:
            r[18] = r[2];
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29dda0;
            if (call.callGuest(8, 0x128700, 0x20cfa4)) // CFrame::SearchFrame
                return;
        L20cfa4:
            r[19] = r[2];
            if (r[18].ud[0] != 0)
            {
                if (r[19].ud[0] != 0)
                    goto L20cfc0;
            }
            goto L20d024;
        L20cfc0:
            f[12] = DC_FIELD(WeaponHave, whp, call.ram, r[16].uw[0]);
            if (call.callGuest(8, 0x111240, 0x20cfcc)) // fptodp
                return;
        L20cfcc:
            r[17] = r[2];
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[16].uw[0])));
            if (call.callGuest(8, 0x1103f0, 0x20cfdc)) // litodp
                return;
        L20cfdc:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fd8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x20cfec)) // dpmul
                return;
        L20cfec:
            r[4] = r[17];
            r[5] = r[2];
            if (call.callGuest(8, 0x100130, 0x20cffc)) // _dpfle
                return;
        L20cffc:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = 1;
                r[4].ud[0] = 2;
            }
            else
            {
                r[3].ud[0] = 2;
                r[4].ud[0] = 1;
            }
            DC_FIELD(CFrame, attr.drawFlags, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
            DC_FIELD(CFrame, attr.drawFlags, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L20d024:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x20cf30, 0x20cf8c, 0x20cfa4, 0x20cfcc, 0x20cfdc, 0x20cfec, 0x20cffc);

    // float GetNowWeaponRate(WEAPON_HAVE *): a weapon's level-up rate (its ABS against its threshold).
    DC_ROUTINE(0x20cdd0, "GetNowWeaponRate__FP11WEAPON_HAVE", leaf, f0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[4].uw[0])));
            r[2].ud[0] = 0x110;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[4].uw[0])));
                f[2] = bozo::fmul(call.ctx, gpWord(call, -0x7f64), bozo::ps2f::fromInt(r[2].uw[0]));
                f[1] = DC_FIELD(WeaponHave, whp, call.ram, r[4].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[1], f[2]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L20ce24;
                }
                r[2].ud[0] = 0x3fc00000;
                f[0] = r[2].uw[0];
            }
        }
    L20ce24:
        return;
    }

    // int GetWeaponMsgNo(WEAPON_HAVE *): a weapon's message number.
    DC_ROUTINE(0x22a7e0, "GetWeaponMsgNo__FP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22a820: goto L22a820;
        default: break;
        }
        call.open(0x10, saves);
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[4].uw[0])));
            r[1].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x3e7;
                goto L22a828;
            }
            if (call.callGuest(8, 0x1d0dd0, 0x22a820)) // GetCommonItemInfo
                return;
        L22a820:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + 0x64);
        }
    L22a828:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22a7e0, 0x22a820);

    // int GetWeaponMaxExp(WEAPON_HAVE *): the ABS a weapon needs to level up (the cheats' weapon level-up calls it).
    DC_ROUTINE(0x232080, "GetWeaponMaxExp__FP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2320b0: goto L2320b0;
        case 0x2320d4: goto L2320d4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
            if (call.callGuest(8, 0x1d0f50, 0x2320b0)) // GetWeaponData
                return;
        L2320b0:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                goto L232110;
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(static_cast<uint8_t>(DC_FIELD(WeaponData, expBase, call.ram, r[2].uw[0]))));
            r[5] = {};
            goto L2320e0;
            for (;;)
            {
            L2320d4:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, expPerLevel, call.ram, r[2].uw[0])));
                r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L2320e0:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[16].uw[0])));
                r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x2320d4))
                    return;
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 1000 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 0x3e7;
            }
            if (sd(r[4].ud[0]) <= 0)
            {
                r[4].ud[0] = 0x63;
            }
            r[2] = r[4];
        }
    L232110:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x232080, 0x2320b0, 0x2320d4);

    // FishRecordViewDraw(): it calls setbilinear, FrameImageDraw, FishImageIconDraw, FishRecordViewBoard.
    DC_ROUTINE(0x1f3c40, "FishRecordViewDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3c58: goto L1f3c58;
        case 0x1f3d00: goto L1f3d00;
        case 0x1f3d28: goto L1f3d28;
        case 0x1f3d3c: goto L1f3d3c;
        case 0x1f3d48: goto L1f3d48;
        default: break;
        }
        call.open(0x20, saves);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f3c58)) // setbilinear
            return;
    L1f3c58:
        r[4].ud[0] = 0x40;
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(world().fishRecord.state);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L1f3cb8;
            }
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(world().fishRecord.frames);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[4].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            r[16].ud[0] = sx(r[3].uw[0] << 2);
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(world().fishRecord.frames);
            r[4].ud[0] = sx((r[3].uw[0] << 1) + 0x40);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
        }
    L1f3cb8:
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x80;
        }
        r[1].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 0x40;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[16].ud[0] = 0x80;
        }
        if (sd(r[16].ud[0]) < 0)
        {
            r[16] = {};
        }
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x1f3d00)) // FrameImageDraw
            return;
    L1f3d00:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(world().fishRecord.texturesEntered);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = 0x50;
            r[5].ud[0] = 0x32;
            r[6].ud[0] = 0x10c;
            r[7] = r[16];
            if (call.callGuest(8, 0x1f2420, 0x1f3d28)) // FishImageIconDraw
                return;
        L1f3d28:
            r[4].ud[0] = 0x9c;
            r[5].ud[0] = 0x6a;
            r[6] = r[16];
            if (call.callGuest(8, 0x1f35f0, 0x1f3d3c)) // FishRecordViewBoard
                return;
        L1f3d3c:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x15bc10, 0x1f3d48)) // setbilinear
                return;
        }
    L1f3d48:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f3c40, 0x1f3c58, 0x1f3d00, 0x1f3d28, 0x1f3d3c, 0x1f3d48);

    // FishRecordViewLoop(): it calls FishRecordViewKey, FishRecordViewDraw.
    DC_ROUTINE(0x1f3d60, "FishRecordViewLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3d74: goto L1f3d74;
        case 0x1f3d80: goto L1f3d80;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x1f31e0, 0x1f3d74)) // FishRecordViewKey
            return;
    L1f3d74:
        r[16] = r[2];
        if (call.callGuest(8, 0x1f3c40, 0x1f3d80)) // FishRecordViewDraw
            return;
    L1f3d80:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f3d60, 0x1f3d74, 0x1f3d80);

    // GetDefaultWeaponNo(int): a leaf (no calls).
    DC_ROUTINE(0x1f3da0, "GetDefaultWeaponNo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292b98u + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        return;
    }

    // IsDefaultWeapon(int): it calls GetDefaultWeaponNo.
    DC_ROUTINE(0x1f3dc0, "IsDefaultWeapon__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3df4: goto L1f3df4;
        case 0x1f3de8: goto L1f3de8;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16].ud[0] = sx(0xffffffff);
        r[17] = {};
        goto L1f3e18;
        for (;;)
        {
        L1f3de8:
            r[4] = r[17];
            if (call.callGuest(8, 0x1f3da0, 0x1f3df4)) // GetDefaultWeaponNo
                return;
        L1f3df4:
            if (r[2].ud[0] != r[18].ud[0])
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                if (r[2].ud[0] != r[18].ud[0])
                    goto L1f3e14;
            }
            r[16] = r[17];
            goto L1f3e24;
        L1f3e14:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1f3e18:
            r[1].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f3de8))
                return;
        }
    L1f3e24:
        r[2] = r[16];
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1f3dc0, 0x1f3df4, 0x1f3de8);

    // SetNowEquipWeaponDataForMsg(int, int): a leaf (no calls).
    DC_ROUTINE(0x1f3e50, "SetNowEquipWeaponDataForMsg__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1da0000;
        itemMenuMode(call.ram).nowEquipKind = static_cast<uint16_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1da0000;
        itemMenuMode(call.ram).nowEquipNumber = static_cast<uint16_t>(r[5].uw[0]);
        return;
    }

    // GetNowEquipWeaponDataForMsg(int &, int &): it calls GetCommonItemInfo.
    DC_ROUTINE(0x1f3e70, "GetNowEquipWeaponDataForMsg__FRiRi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3e98: goto L1f3e98;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).nowEquipKind));
        if (call.callGuest(8, 0x1d0dd0, 0x1f3e98)) // GetCommonItemInfo
            return;
    L1f3e98:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
            word(call, r[17].uw[0]) = r[3].uw[0];
        }
        else
        {
            word(call, r[17].uw[0]) = 0;
        }
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).nowEquipNumber));
        word(call, r[16].uw[0]) = r[3].uw[0];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f3e70, 0x1f3e98);

    // GetGradationColorInfo2(int): a leaf (no calls).
    DC_ROUTINE(0x1f3ee0, "GetGradationColorInfo2__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292cb0u + r[3].uw[0]);
        return;
    }

    // GetWeaponNamePutX(int, int): a leaf (no calls).
    DC_ROUTINE(0x1f96c0, "GetWeaponNamePutX__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(r[4].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 1));
        return;
    }

    // DrawWeaponStatusWaku(int, int, int, int): it calls DrawMenuSideGradation.
    DC_ROUTINE(0x1f9e40, "DrawWeaponStatusWaku__Fiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f9e98: goto L1f9e98;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293080;
        r[3].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = r[4].uw[0] - 0x1;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = r[5].uw[0] - 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = r[6].uw[0] + 0x2;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = 0xa;
        r[2].ud[0] = sx((r[7].uw[0] << 3) + call.sp());
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = sx(r[5].uw[0] + 0x4);
        if (call.callGuest(8, 0x22d450, 0x1f9e98)) // DrawMenuSideGradation
            return;
    L1f9e98:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f9e40, 0x1f9e98);

    // DrawWeaponVsMonster(int, int, WEAPON_HAVE *, int, int, int): it calls GetWeaponData, GetWeaponAttachStatusUp,
    // GetNowWeaponRate, fptosi, DrawWeaponStatusWaku, WepStatusVolumeDraw, DrawLimmitMax.
    DC_ROUTINE(0x1faca0, "DrawWeaponVsMonster__FiiP11WEAPON_HAVEiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1fad04: goto L1fad04;
        case 0x1fad64: goto L1fad64;
        case 0x1fad98: goto L1fad98;
        case 0x1fade0: goto L1fade0;
        case 0x1fadd0: goto L1fadd0;
        case 0x1fae14: goto L1fae14;
        case 0x1fae48: goto L1fae48;
        case 0x1fae94: goto L1fae94;
        case 0x1faf04: goto L1faf04;
        case 0x1faf10: goto L1faf10;
        case 0x1faf28: goto L1faf28;
        case 0x1faf58: goto L1faf58;
        case 0x1faf7c: goto L1faf7c;
        case 0x1fae58: goto L1fae58;
        default: break;
        }
        call.open(0x150, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[17] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xcc) = r[9].uw[0];
        r[16] = {};
        r[2].ud[0] = 1;
        if (r[20].ud[0] == r[2].ud[0])
        {
            r[4] = r[8];
            if (call.callGuest(8, 0x1d0f50, 0x1fad04)) // GetWeaponData
                return;
        L1fad04:
            r[16] = r[2];
        }
        DC_MEMBER(DrawWeaponVsMonsterFrame, firstRowY, call.ram, call.sp() + 0xb0) = r[17].uw[0] + 0x30;
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293160;
        r[3].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0) = r[22].uw[0] + 0x22;
        r[19].ud[0] = sx(call.sp() + 0xd4);
        DC_MEMBER(ScreenRect, y, call.ram, r[19].uw[0]) = DC_MEMBER(DrawWeaponVsMonsterFrame, firstRowY, call.ram, call.sp() + 0xb0);
        r[2].ud[0] = 0x290000;
        r[3].ud[0] = sx(call.sp() + 0x140);
        f[0] = wepVsMonsterBarValues(call.ram).base;
        dword(call, r[3].uw[0]) = dword(call, 0x293170u);
        DC_MEMBER(DrawWeaponVsMonsterFrame, barBase, call.ram, r[3].uw[0] + 0x8) = f[0];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293180;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[3].ud[0] = 2;
        for (;;)
        {
        L1fad64:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1fad64))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x2931b0;
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[3].ud[0] = 2;
        for (;;)
        {
        L1fad98:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1fad98))
                return;
        }
        r[2].ud[0] = dword(call, r[5].uw[0]);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        if (r[20].ud[0] == 0)
        {
            r[17] = {};
            goto L1fadf0;
            for (;;)
            {
            L1fadd0:
                r[5].ud[0] = sx(r[17].uw[0] + 0xe);
                r[4] = r[21];
                if (call.callGuest(8, 0x225970, 0x1fade0)) // GetWeaponAttachStatusUp
                    return;
            L1fade0:
                r[3].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                DC_ELEMENT(DrawWeaponVsMonsterFrame, attachUps, call.ram, r[3].uw[0] + 0xe0) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1fadf0:
                r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1fadd0))
                    return;
            }
        }
        r[2].ud[0] = 1;
        if (r[20].ud[0] == r[2].ud[0])
        {
            r[4] = {};
            goto L1fae30;
            for (;;)
            {
            L1fae14:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponData, vsValues, call.ram, ((r[4].uw[0] << 1) + r[16].uw[0]) + 0x1c)));
                r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                DC_ELEMENT(DrawWeaponVsMonsterFrame, dataValues, call.ram, r[2].uw[0] + 0x110) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1fae30:
                r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1fae14))
                    return;
            }
        }
        r[4] = r[21];
        if (call.callGuest(8, 0x20cdd0, 0x1fae48)) // GetNowWeaponRate
            return;
    L1fae48:
        f[20] = f[0];
        r[16] = {};
        goto L1fafa8;
        for (;;)
        {
        L1fae58:
            r[17] = {};
            r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
            r[30].ud[0] = sx(r[2].uw[0] + 0x1c);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, vsValues, call.ram, r[2].uw[0] + 0x1c)));
            r[23].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + DC_ELEMENT(DrawWeaponVsMonsterFrame, attachUps, call.ram, (r[23].uw[0] + call.sp()) + 0xe0));
            r[18].ud[0] = sx(call.sp() + 0x144);
            DC_MEMBER(DrawWeaponVsMonsterFrame, barValue, call.ram, r[18].uw[0]) = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponVsMonsterFrame, barValue, call.ram, r[18].uw[0]));
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x1fae94)) // fptosi
                return;
        L1fae94:
            DC_MEMBER(DrawWeaponVsMonsterFrame, barValue, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sd(sx(DC_MEMBER(DrawWeaponVsMonsterFrame, barValue, call.ram, r[18].uw[0]))) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[17].ud[0] = 1;
                r[2].ud[0] = 0x63;
                DC_MEMBER(DrawWeaponVsMonsterFrame, barValue, call.ram, r[18].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, vsValues, call.ram, r[30].uw[0])));
            r[3].ud[0] = sx(call.sp() + 0x148);
            DC_MEMBER(DrawWeaponVsMonsterFrame, barBase, call.ram, r[3].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sd(sx(DC_MEMBER(DrawWeaponVsMonsterFrame, barBase, call.ram, r[3].uw[0]))) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_MEMBER(DrawWeaponVsMonsterFrame, barBase, call.ram, r[3].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_MEMBER(DrawWeaponVsMonsterFrame, barValue, call.ram, r[18].uw[0]) << 6);
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(DrawWeaponVsMonsterFrame, barMax, call.ram, call.sp() + 0x140));
            f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1faf04)) // fptosi
                return;
        L1faf04:
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1faf10)) // fptosi
                return;
        L1faf10:
            r[4].ud[0] = sx(DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0));
            r[5].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, r[19].uw[0]));
            r[6] = r[2];
            r[7] = r[17];
            if (call.callGuest(8, 0x1f9e40, 0x1faf28)) // DrawWeaponStatusWaku
                return;
        L1faf28:
            r[3].ud[0] = sx(DC_ELEMENT(DrawWeaponVsMonsterFrame, dataValues, call.ram, (r[23].uw[0] + call.sp()) + 0x110));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, vsValues, call.ram, r[30].uw[0])));
            r[10].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            r[7].ud[0] = sx(r[16].uw[0] + 0xc);
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = 0x40;
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[8].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xcc));
            r[9] = r[20];
            if (call.callGuest(8, 0x1f9c20, 0x1faf58)) // WepStatusVolumeDraw
                return;
        L1faf58:
            if (r[17].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0) + 0x1e);
                r[2].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, r[19].uw[0]));
                r[5].ud[0] = sx(r[2].uw[0] + 0x4);
                r[6].ud[0] = 0x80;
                if (call.callGuest(8, 0x1f9eb0, 0x1faf7c)) // DrawLimmitMax
                    return;
            }
        L1faf7c:
            DC_MEMBER(ScreenRect, y, call.ram, r[19].uw[0]) = DC_MEMBER(ScreenRect, y, call.ram, r[19].uw[0]) + 0x18;
            r[3].ud[0] = 4;
            if (r[16].ud[0] == r[3].ud[0])
            {
                DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xd0) = r[22].uw[0] + 0x8a;
                r[3].ud[0] = sx(DC_MEMBER(DrawWeaponVsMonsterFrame, firstRowY, call.ram, call.sp() + 0xb0));
                DC_MEMBER(ScreenRect, y, call.ram, r[19].uw[0]) = r[3].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1fafa8:
            r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fae58))
                return;
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1faca0, 0x1fad04, 0x1fad64, 0x1fad98, 0x1fade0, 0x1fadd0, 0x1fae14, 0x1fae48, 0x1fae94, 0x1faf04,
               0x1faf10, 0x1faf28, 0x1faf58, 0x1faf7c, 0x1fae58);

    // EnableWeaponElemNone(int): it calls WhoIsWeaponEquip.
    DC_ROUTINE(0x1fbfd0, "EnableWeaponElemNone__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fbfe8: goto L1fbfe8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x231e90, 0x1fbfe8)) // WhoIsWeaponEquip
            return;
    L1fbfe8:
        r[3].ud[0] = 3;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = sx(r[16].uw[0] - 0x170);
            r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x173;
                if (r[16].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x175;
                    if (r[16].ud[0] != r[2].ud[0])
                        goto L1fc034;
                }
            }
            r[2].ud[0] = 2;
            goto L1fc038;
        L1fc034:
            r[2] = {};
        }
    L1fc038:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1fbfd0, 0x1fbfe8);

    // WeaponMenuCheckElemValue(WEAPON_HAVE *, WEAPON_HAVE *): it calls EnableWeaponElemNone, SetWeaponElementStatus,
    // printf.
    DC_ROUTINE(0x1fc050, "WeaponMenuCheckElemValue__FP11WEAPON_HAVEP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fc0b0: goto L1fc0b0;
        case 0x1fc0c4: goto L1fc0c4;
        case 0x1fc0d8: goto L1fc0d8;
        case 0x1fc0f4: goto L1fc0f4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[4].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[2].uw[0] + r[5].uw[0]) + 0x17)));
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2].ud[0] = 5;
                    DC_FIELD(WeaponHave, element, call.ram, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                }
            }
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[16].uw[0])));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
            if (call.callGuest(8, 0x1fbfd0, 0x1fc0b0)) // EnableWeaponElemNone
                return;
        L1fc0b0:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x20f680, 0x1fc0c4)) // SetWeaponElementStatus
                    return;
            }
        }
    L1fc0c4:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[16].uw[0])));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d890;
        if (call.callGuest(8, 0x104698, 0x1fc0d8)) // printf
            return;
    L1fc0d8:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[16].uw[0])));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[2].uw[0] + r[16].uw[0]) + 0x17)));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d8b0;
        if (call.callGuest(8, 0x104698, 0x1fc0f4)) // printf
            return;
    L1fc0f4:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1fc050, 0x1fc0b0, 0x1fc0c4, 0x1fc0d8, 0x1fc0f4);

    // WeaponMenuKastumSelectUp(int, int): a leaf (no calls).
    DC_ROUTINE(0x1fde70, "WeaponMenuKastumSelectUp__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1fde88: goto L1fde88;
        default: break;
        }
        if (r[4].ud[0] == 0)
        {
            r[4].ud[0] = 7;
        }
        r[2].ud[0] = 3;
        goto L1fdeb0;
    L1fde88:
        r[6].ud[0] = sx(r[4].uw[0] - 0x4);
        r[3].ud[0] = r[5].ud[0] & sx(1u << (r[6].uw[0] & 31));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[4].uw[0] - 0x1);
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        L1fdeb0:
            r[1].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x1fde88))
                    return;
                goto L1fde88;
            }
        }
        return;
    }
    DC_RESUMES(0x1fde70, 0x1fde88);

    // WeaponMenuKastumSelectDown(int, int): a leaf (no calls).
    DC_ROUTINE(0x1fded0, "WeaponMenuKastumSelectDown__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1fdedc: goto L1fdedc;
        default: break;
        }
        r[2] = {};
        goto L1fdf04;
    L1fdedc:
        r[6].ud[0] = sx(r[4].uw[0] - 0x3);
        r[3].ud[0] = r[5].ud[0] & sx(1u << (r[6].uw[0] & 31));
        if (r[3].ud[0] != 0)
        {
            r[2] = r[4];
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1fdf04:
            r[1].ud[0] = sd(r[4].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1fdedc))
                    return;
                goto L1fdedc;
            }
        }
        return;
    }
    DC_RESUMES(0x1fded0, 0x1fdedc);

    // WeaponMenuActWepKey(): it calls CGamePad::Down, ComMenuSePlay, WepAttachHaveCancel.
    DC_ROUTINE(0x1ffa90, "WeaponMenuActWepKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1ffaac: goto L1ffaac;
        case 0x1ffaf8: goto L1ffaf8;
        case 0x1ffb30: goto L1ffb30;
        case 0x1ffb44: goto L1ffb44;
        case 0x1ffb4c: goto L1ffb4c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x1ffaac)) // CGamePad::Down
            return;
    L1ffaac:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).screen = static_cast<uint16_t>(0xa);
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(wepMenu(call.ram).boardScroll);
            r[3].ud[0] = sx(((r[4].uw[0] << 2) + r[4].uw[0]) + 0xa);
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).boardCursor = r[3].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x1ffaf8)) // CGamePad::Down
                return;
        L1ffaf8:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = 0xb;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).row = static_cast<uint8_t>(0);
                goto L1ffb4c;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x1ffb30)) // CGamePad::Down
                return;
        L1ffb30:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x1ffb44)) // ComMenuSePlay
                    return;
            L1ffb44:
                if (call.callGuest(8, 0x1ff6b0, 0x1ffb4c)) // WepAttachHaveCancel
                    return;
            }
        }
    L1ffb4c:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1ffa90, 0x1ffaac, 0x1ffaf8, 0x1ffb30, 0x1ffb44, 0x1ffb4c);

    // WeaponMenuTagKey(): it calls GetNowSelectWeapon, GetWeaponHoleNum, CGamePad::Down, ComMenuSePlay,
    // WeaponAllValueSet, WeaponMenuCheckEnableSetElem, WepAttachHaveCancel.
    DC_ROUTINE(0x1ffb60, "WeaponMenuTagKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ffbe0: goto L1ffbe0;
        case 0x1ffbec: goto L1ffbec;
        case 0x1ffc30: goto L1ffc30;
        case 0x1ffcb0: goto L1ffcb0;
        case 0x1ffd0c: goto L1ffd0c;
        case 0x1ffd24: goto L1ffd24;
        case 0x1ffd40: goto L1ffd40;
        case 0x1ffdc0: goto L1ffdc0;
        case 0x1ffe1c: goto L1ffe1c;
        case 0x1ffe30: goto L1ffe30;
        case 0x1ffe48: goto L1ffe48;
        case 0x1ffe60: goto L1ffe60;
        case 0x1ffe74: goto L1ffe74;
        case 0x1ffe88: goto L1ffe88;
        case 0x1ffea4: goto L1ffea4;
        case 0x1fff34: goto L1fff34;
        case 0x1fff90: goto L1fff90;
        case 0x1fffd8: goto L1fffd8;
        case 0x1ffff0: goto L1ffff0;
        case 0x20000c: goto L20000c;
        case 0x200020: goto L200020;
        case 0x200028: goto L200028;
        case 0x200044: goto L200044;
        default: break;
        }
        call.open(0x130, saves);
        r[16] = {};
        r[3].ud[0] = sx(call.sp() + 0x128);
        f[0] = gpWord(call, -0x7778);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7774))));
        word(call, r[3].uw[0]) = f[0];
        DC_MEMBER(WeaponMenuTagKeyFrame, columnRows[2], call.ram, r[3].uw[0] + 0x4) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
        if (sd(r[2].ud[0]) < 0)
        {
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).row = static_cast<uint8_t>(0);
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
        r[4].ud[0] = sx(((r[2].uw[0] << 1) + call.sp()) + 0x128);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).row = static_cast<uint8_t>(r[2].uw[0]);
        }
        if (call.callGuest(8, 0x1f3f00, 0x1ffbe0)) // GetNowSelectWeapon
            return;
    L1ffbe0:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x1ffbec)) // GetWeaponHoleNum
            return;
    L1ffbec:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1ffe90;
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (r[4].ud[0] != 0)
            {
                goto L1ffff0;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x1000;
            if (call.callGuest(8, 0x12b870, 0x1ffc30)) // CGamePad::Down
                return;
        L1ffc30:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).attachPicked));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 9;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[3].ud[0] = 8;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                goto L1ffff0;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x1ffcb0)) // CGamePad::Down
                return;
        L1ffcb0:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuTagKeyFrame, columnRows, call.ram, ((r[3].uw[0] << 1) + call.sp()) + 0x128)));
                r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L1ffff0;
                r[3].ud[0] = sx(r[4].uw[0] + 0x1);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                goto L1ffff0;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x1ffd0c)) // CGamePad::Down
                return;
        L1ffd0c:
            if (r[2].ud[0] == 0)
                goto L1ffff0;
            r[16].ud[0] = 1;
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x22cef0, 0x1ffd24)) // ComMenuSePlay
                return;
        L1ffd24:
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x1000;
            if (call.callGuest(8, 0x12b870, 0x1ffd40)) // CGamePad::Down
                return;
        L1ffd40:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).attachPicked));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 9;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[3].ud[0] = 8;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                goto L1ffff0;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x1ffdc0)) // CGamePad::Down
                return;
        L1ffdc0:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponMenuTagKeyFrame, columnRows, call.ram, ((r[3].uw[0] << 1) + call.sp()) + 0x128)));
                r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L1ffff0;
                r[3].ud[0] = sx(r[4].uw[0] + 0x1);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                goto L1ffff0;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x1ffe1c)) // CGamePad::Down
                return;
        L1ffe1c:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = 1;
                if (call.callGuest(8, 0x1f3f00, 0x1ffe30)) // GetNowSelectWeapon
                    return;
            L1ffe30:
                r[17] = r[2];
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[6] = {};
                if (call.callGuest(8, 0x225b60, 0x1ffe48)) // WeaponAllValueSet
                    return;
            L1ffe48:
                r[1].ud[0] = 0x1da0000;
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1fc110, 0x1ffe60)) // WeaponMenuCheckEnableSetElem
                    return;
            L1ffe60:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1ffe74)) // ComMenuSePlay
                        return;
                L1ffe74:
                    goto L1ffff0;
                }
                r[4] = r[16];
                if (call.callGuest(8, 0x22cef0, 0x1ffe88)) // ComMenuSePlay
                    return;
            L1ffe88:
                goto L1ffff0;
            L1ffe90:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x1000;
                if (call.callGuest(8, 0x12b870, 0x1ffea4)) // CGamePad::Down
                    return;
            L1ffea4:
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                    r[1].ud[0] = 0x1da0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                    r[3].ud[0] = 5;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[4].uw[0] - 0x1);
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                        goto L1ffff0;
                    }
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).attachPicked));
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 9;
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                        goto L1ffff0;
                    }
                    r[3].ud[0] = 8;
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).screen = static_cast<uint16_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x4000;
                if (call.callGuest(8, 0x12b870, 0x1fff34)) // CGamePad::Down
                    return;
            L1fff34:
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                    r[1].ud[0] = 0x1da0000;
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                    r[3].ud[0] = 5;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
                    r[4].ud[0] = call.ctx->hi;
                    r[3].ud[0] = 4;
                    if (r[4].ud[0] == r[3].ud[0])
                        goto L1ffff0;
                    r[3].ud[0] = sx(r[5].uw[0] + 0x1);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x8000;
                if (call.callGuest(8, 0x12b870, 0x1fff90)) // CGamePad::Down
                    return;
            L1fff90:
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                    r[1].ud[0] = 0x1da0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                    r[3].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                        goto L1ffff0;
                    r[3].ud[0] = sx(r[4].uw[0] - 0x5);
                    r[1].ud[0] = 0x1da0000;
                    wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                    goto L1ffff0;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x1fffd8)) // CGamePad::Down
                    return;
            L1fffd8:
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1ffff0)) // ComMenuSePlay
                        return;
                }
            }
        }
    L1ffff0:
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x20000c)) // CGamePad::Down
                return;
        L20000c:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x200020)) // ComMenuSePlay
                    return;
            L200020:
                if (call.callGuest(8, 0x1ff6b0, 0x200028)) // WepAttachHaveCancel
                    return;
            L200028:
                goto L2000fc;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x2000;
            if (call.callGuest(8, 0x12b870, 0x200044)) // CGamePad::Down
                return;
        L200044:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).column));
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L2000fc;
                        }
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(wepMenu(call.ram).row));
                        r[1].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] + 0x5);
                            r[1].ud[0] = 0x1da0000;
                            wepMenu(call.ram).row = static_cast<uint8_t>(r[3].uw[0]);
                            goto L2000fc;
                        }
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).screen = static_cast<uint16_t>(0xa);
                        r[1].ud[0] = 0x1da0000;
                        r[4].ud[0] = sx(wepMenu(call.ram).boardScroll + 0x2);
                        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                        r[1].ud[0] = 0x1da0000;
                        wepMenu(call.ram).boardCursor = r[3].uw[0];
                        goto L2000fc;
                    }
                }
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).screen = static_cast<uint16_t>(0xa);
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(wepMenu(call.ram).boardScroll + 0x2);
                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).boardCursor = r[3].uw[0];
            }
        }
    L2000fc:
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1ffb60, 0x1ffbe0, 0x1ffbec, 0x1ffc30, 0x1ffcb0, 0x1ffd0c, 0x1ffd24, 0x1ffd40, 0x1ffdc0, 0x1ffe1c,
               0x1ffe30, 0x1ffe48, 0x1ffe60, 0x1ffe74, 0x1ffe88, 0x1ffea4, 0x1fff34, 0x1fff90, 0x1fffd8, 0x1ffff0,
               0x20000c, 0x200020, 0x200028, 0x200044);

    // WeaponStatusBreakEnable(WEAPON_HAVE *): a leaf (no calls).
    DC_ROUTINE(0x20ce30, "WeaponStatusBreakEnable__FP11WEAPON_HAVE", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[4].uw[0])))) < 5 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 1;
            }
        }
        return;
    }

    // WeaponStatusBuildUp(WEAPON_HAVE *, int &): it calls EnableBuildUpModel.
    DC_ROUTINE(0x20ce70, "WeaponStatusBuildUp__FP11WEAPON_HAVERi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20cea8: goto L20cea8;
        case 0x20ceb4: goto L20ceb4;
        case 0x20cee8: goto L20cee8;
        default: break;
        }
        call.open(0x40, saves);
        r[2] = r[4];
        r[16] = r[5];
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5] = r[2];
            if (call.callGuest(8, 0x235480, 0x20cea8)) // EnableBuildUpModel
                return;
        L20cea8:
            r[2] = {};
            goto L20ceb8;
        L20ceb4:
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L20ceb8:
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponStatusBuildUpFrame, buildUps, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0x20)));
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x20ceb4))
                        return;
                    goto L20ceb4;
                }
            }
            r[5] = {};
            goto L20cf10;
            for (;;)
            {
            L20cee8:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponStatusBuildUpFrame, buildUps, call.ram, ((r[5].uw[0] << 2) + call.sp()) + 0x22)));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(word(call, r[16].uw[0]) + 0x1);
                    word(call, r[16].uw[0]) = r[3].uw[0];
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L20cf10:
                r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20cee8))
                    return;
            }
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20ce70, 0x20cea8, 0x20ceb4, 0x20cee8);

    // GetMenuWeaponModelData(int): a leaf (no calls).
    DC_ROUTINE(0x20d3b0, "GetMenuWeaponModelData__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(0x1d9edd0u + r[3].uw[0]);
        return;
    }

    // InitMenuWeaponModelData(): it calls memset.
    DC_ROUTINE(0x20d3d0, "InitMenuWeaponModelData__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20d3f0: goto L20d3f0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1d9edd0;
        r[5] = {};
        r[6].ud[0] = 0xa8;
        if (call.callGuest(8, 0x103568, 0x20d3f0)) // memset
            return;
    L20d3f0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20d3d0, 0x20d3f0);

    // GetMenuWeaponModelInfo(int): a leaf (no calls).
    DC_ROUTINE(0x20d400, "GetMenuWeaponModelInfo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(0x1d9ee80u + r[3].uw[0]);
        return;
    }

    // InitMenuWeaponModelReference(): it calls GetMenuWeaponModelInfo.
    DC_ROUTINE(0x20d420, "InitMenuWeaponModelReference__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20d43c: goto L20d43c;
        case 0x20d434: goto L20d434;
        default: break;
        }
        call.open(0x10, saves);
        r[4] = {};
        goto L20d44c;
        for (;;)
        {
        L20d434:
            if (call.callGuest(8, 0x20d400, 0x20d43c)) // GetMenuWeaponModelInfo
                return;
        L20d43c:
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(MenuWeaponModelRef, model, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(MenuWeaponModelRef, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L20d44c:
            r[3].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20d434))
                return;
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20d420, 0x20d43c, 0x20d434);

    // SetMenuWeaponModelReference(int, int, int): it calls GetMenuWeaponModelInfo.
    DC_ROUTINE(0x20d470, "SetMenuWeaponModelReference__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20d480: goto L20d480;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x20d400, 0x20d480)) // GetMenuWeaponModelInfo
            return;
    L20d480:
        DC_FIELD(MenuWeaponModelRef, model, call.ram, r[2].uw[0]) = r[5].uw[0];
        DC_FIELD(MenuWeaponModelRef, kind, call.ram, r[2].uw[0]) = r[6].uw[0];
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20d470, 0x20d480);

    // GetMenuWeaponModelFrameNo(int): a leaf (no calls).
    DC_ROUTINE(0x20d4a0, "GetMenuWeaponModelFrameNo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(0x1d9ee80u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_MEMBER(MenuWeaponModelRef, model, call.ram, r[2].uw[0]));
        return;
    }

    // SetWeaponElementStatus(WEAPON_HAVE *): a leaf (no calls).
    DC_ROUTINE(0x20f680, "SetWeaponElementStatus__FP11WEAPON_HAVE", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x20f6a0: goto L20f6a0;
        default: break;
        }
        r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[4].uw[0])))) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L20f690;
    L20f690:
        r[6] = {};
        r[7].ud[0] = 1;
        goto L20f6c4;
        for (;;)
        {
        L20f6a0:
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[7].uw[0] + r[4].uw[0]) + 0x17)));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[6].uw[0] + r[4].uw[0]) + 0x17)));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[6] = r[7];
            }
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L20f6c4:
            r[3].ud[0] = sd(r[7].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20f6a0))
                return;
        }
        DC_FIELD(WeaponHave, element, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        return;
    }
    DC_RESUMES(0x20f680, 0x20f6a0);

    // CheckWeaponOptionStatus(int): a leaf (no calls).
    DC_ROUTINE(0x20f6e0, "CheckWeaponOptionStatus__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = r[4].ud[0] & 0x2;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[4].ud[0] & 0x4;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xfffffff9);
                r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
            }
        }
        r[2].ud[0] = r[4].ud[0] & 0x8;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[4].ud[0] & 0x10;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffe7);
                r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
            }
        }
        r[2].ud[0] = r[4].ud[0] & 0x100;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[4].ud[0] & 0x200;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xfffffcff);
                r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
            }
        }
        r[2].ud[0] = r[4].ud[0] & 0x400;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[4].ud[0] & 0x800;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xfffff3ff);
                r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
            }
        }
        r[2] = r[4];
        return;
    }

    // IsWeaponOptionGoodOrBad(int): a leaf (no calls).
    DC_ROUTINE(0x20f770, "IsWeaponOptionGoodOrBad__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293c60;
        r[6].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[2].uw[0], &r[5]);
        r[3].ud[0] = weaponOptionGoodBad(call.ram).options8To11;
        f[2] = weaponOptionGoodBad(call.ram).options12To13;
        sq(call.ram, r[6].uw[0], &r[5]);
        dword(call, r[6].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[6].uw[0] + 0x18) = f[2];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[4].uw[0] << 1) + call.sp())));
    out:
        call.close(0x20, saves);
    }

    // DefaultWeaponOptionSet(int): it calls GetWeaponData.
    DC_ROUTINE(0x20f7b0, "DefaultWeaponOptionSet__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20f7c0: goto L20f7c0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1d0f50, 0x20f7c0)) // GetWeaponData
            return;
    L20f7c0:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, statusFlags, call.ram, r[2].uw[0])));
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20f7b0, 0x20f7c0);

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
    DC_ROUTINE(0x22a840, "GetWeaponMsgNo2__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22a850: goto L22a850;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1d0dd0, 0x22a850)) // GetCommonItemInfo
            return;
    L22a850:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
        }
        else
        {
            r[2] = {};
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22a840, 0x22a850);

    // DrawWepAttach(int, int, WEAPON_HAVE *, int, int): it calls GetWeaponHoleNum, RetCTex, fptosi, DrawMenu2DSprite,
    // GetAttachVolumeForMsg, DrawAttachNumberOrWeapon.
    DC_ROUTINE(0x22a880, "DrawWepAttach__FiiP11WEAPON_HAVEii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22a8c8: goto L22a8c8;
        case 0x22a910: goto L22a910;
        case 0x22a948: goto L22a948;
        case 0x22a95c: goto L22a95c;
        case 0x22a978: goto L22a978;
        case 0x22a988: goto L22a988;
        case 0x22a9c8: goto L22a9c8;
        case 0x22a9ec: goto L22a9ec;
        case 0x22a8e0: goto L22a8e0;
        default: break;
        }
        call.open(0xd0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[8];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[6].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x22a8c8)) // GetWeaponHoleNum
            return;
    L22a8c8:
        r[23] = r[2];
        if (sd(r[23].ud[0]) > 0)
        {
            r[17] = {};
            goto L22a9f4;
            for (;;)
            {
            L22a8e0:
                r[18].ud[0] = sx(r[17].uw[0] << 5);
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, (r[18].uw[0] + r[20].uw[0]) + 0x28)));
                r[2].ud[0] = sd(r[16].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
                    r[5].ud[0] = sx(call.sp() + 0xc8);
                    r[6].ud[0] = sx(call.sp() + 0xcc);
                    if (call.callGuest(8, 0x22dd90, 0x22a910)) // RetCTex
                        return;
                L22a910:
                    r[30] = r[2];
                    r[3].ud[0] = sx(word(call, call.sp() + 0xcc));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = word(call, call.sp() + 0xc8);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[3].uw[0];
                    r[2].ud[0] = 0x20;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[22].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[21].uw[0];
                    r[2].ud[0] = 0x42000000;
                    f[12] = r[2].uw[0];
                    if (call.callGuest(8, 0x1110b0, 0x22a948)) // fptosi
                        return;
                L22a948:
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
                    r[2].ud[0] = 0x42000000;
                    f[12] = r[2].uw[0];
                    if (call.callGuest(8, 0x1110b0, 0x22a95c)) // fptosi
                        return;
                L22a95c:
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                    r[4] = r[30];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    r[7] = r[19];
                    if (call.callGuest(8, 0x22cf20, 0x22a978)) // DrawMenu2DSprite
                        return;
                L22a978:
                    r[2].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x28);
                    if (call.callGuest(8, 0x2260b0, 0x22a988)) // GetAttachVolumeForMsg
                        return;
                L22a988:
                    r[3].ud[0] = 0x5a;
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, weaponId, call.ram, (r[18].uw[0] + r[20].uw[0]) + 0x2a)));
                    }
                    r[4] = r[22];
                    r[5] = r[21];
                    r[6] = {};
                    r[7].ud[0] = 0x280;
                    r[8] = r[16];
                    r[9] = r[2];
                    r[10] = r[19];
                    r[11] = {};
                    if (call.callGuest(8, 0x22d780, 0x22a9c8)) // DrawAttachNumberOrWeapon
                        return;
                }
            L22a9c8:
                f[1] = bozo::ps2f::fromInt(r[22].uw[0]);
                r[2].ud[0] = 0x42280000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x22a9ec)) // fptosi
                    return;
            L22a9ec:
                r[22] = r[2];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L22a9f4:
                r[3].ud[0] = sd(r[17].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x22a8e0))
                    return;
            }
        }
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x22a880, 0x22a8c8, 0x22a910, 0x22a948, 0x22a95c, 0x22a978, 0x22a988, 0x22a9c8, 0x22a9ec, 0x22a8e0);

    // GetWeaponHoleNum(int): it calls GetCommonItemInfo, GetWeaponData.
    DC_ROUTINE(0x231f10, "GetWeaponHoleNum__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x231f28: goto L231f28;
        case 0x231f64: goto L231f64;
        case 0x231f88: goto L231f88;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1d0dd0, 0x231f28)) // GetCommonItemInfo
            return;
    L231f28:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemInfo, kind, call.ram, r[2].uw[0])));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2] = {};
                goto L231fb0;
            }
            r[4] = r[16];
            if (call.callGuest(8, 0x1d0f50, 0x231f64)) // GetWeaponData
                return;
        L231f64:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L231fb0;
            }
            r[4] = {};
            r[5] = {};
            goto L231fa0;
            for (;;)
            {
            L231f88:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[5].uw[0] + r[2].uw[0]) + 0xb)));
                if (sd(r[3].ud[0]) > 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L231fa0:
                r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x231f88))
                    return;
            }
            r[2] = r[4];
        }
    L231fb0:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x231f10, 0x231f28, 0x231f64, 0x231f88);

    // GetNowWeaponAttachNum(WEAPON_HAVE *): it calls GetWeaponData.
    DC_ROUTINE(0x231fd0, "GetNowWeaponAttachNum__FP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x232008: goto L232008;
        case 0x23201c: goto L23201c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[17] = {};
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
            if (call.callGuest(8, 0x1d0f50, 0x232008)) // GetWeaponData
                return;
        L232008:
            if (r[2].ud[0] != 0)
            {
                r[4] = {};
                goto L23204c;
                for (;;)
                {
                L23201c:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[4].uw[0] + r[2].uw[0]) + 0xb)));
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, ((r[4].uw[0] << 5) + r[16].uw[0]) + 0x28)));
                        r[3].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                        if (r[3].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        }
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L23204c:
                    r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x23201c))
                        return;
                }
            }
            r[2] = r[17];
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x231fd0, 0x232008, 0x23201c);
}
