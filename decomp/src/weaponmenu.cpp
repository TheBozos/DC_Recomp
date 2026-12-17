// The weapon menu's attach mode: the keys that move between its three columns and hand the rest to the screen in front.
// A word it clears each frame left guest RAM for the native world (world.h: weaponMenuAttachClear); this routine is its
// only reader and writer. The menu's own state stays in guest RAM (0x1D9EA72: the screen, 0x1D9EBE8: the column,
// 0x1D9EBE9: the row). The menu's weapon models (EnterWeaponModel, WeaponModelBuildFunc): their build buffer is native
// (world.h: weaponModelBuildBuffer); the effect read buffer after them is too (weaponEffectReadBuf); the menu's texture
// block (gp - 0x6B0C), which others read, stays guest; the icons' texture is native (world.h: weaponIconTexture).
#include "dc/decomp/routine.h"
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
        constexpr uint32_t kScreen = 0x1d9ea72, kColumn = 0x1d9ebe8, kRow = 0x1d9ebe9;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*Ptr<uint8_t>{call.ram, a})));
        }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(*Ptr<uint16_t>{call.ram, a})));
        }
        void setByte(const Call &call, uint32_t a, uint64_t v) { *Ptr<uint8_t>{call.ram, a} = static_cast<uint8_t>(v); }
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
        r[4].ud[0] = shalf(call, kScreen);
        for (const uint32_t s : {8u, 0xau, 9u, 0xbu})
        {
            r[3].ud[0] = s;
            if (r[4].ud[0] == r[3].ud[0])
                goto columns;
        }
        goto keys;
    columns:
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = sbyte(call, kColumn);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, kDown, 0x1ff8bc)) // CGamePad::Down
            return;
    right:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(static_cast<uint32_t>(sbyte(call, kColumn)) + 1);
            setByte(call, kColumn, r[2].ud[0]);
            r[2].ud[0] = sbyte(call, kColumn);
            r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1da0000;
                setByte(call, kColumn, 0);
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
            r[3].ud[0] = sx(static_cast<uint32_t>(sbyte(call, kColumn)) - 1);
            setByte(call, kColumn, r[3].ud[0]);
            r[3].ud[0] = sbyte(call, kColumn);
            if (static_cast<int64_t>(r[3].ud[0]) < 0)
            {
                r[3].ud[0] = 2;
                setByte(call, kColumn, 2);
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = sbyte(call, kColumn);
        if (r[16].ud[0] == r[5].ud[0])
            goto keys;
        {
            // The columns' row counts (three words from 0x293308) at sp + 0x30.
            r[2].ud[0] = 0x290000;
            r[4].ud[0] = sx(0x293308);
            r[3].ud[0] = sx(call.sp() + 0x30);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
            fu[0] = *Ptr<uint32_t>{call.ram, r[4].uw[0] + 8};
            *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
            *Ptr<uint32_t>{call.ram, r[3].uw[0] + 8} = fu[0];
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x30);
            r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[4].uw[0]});
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sbyte(call, kRow);
            r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < static_cast<int64_t>(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sbyte(call, r[4].uw[0]);
                r[1].ud[0] = 0x1da0000;
                setByte(call, kRow, r[2].ud[0]);
            }
        }
        r[4] = r[0];
        if (call.callGuest(8, kSe, 0x1ff9a8)) // ComMenuSePlay
            return;
    keys:
        r[1].ud[0] = 0x1da0000;
        r[17].ud[0] = sbyte(call, kRow);
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = shalf(call, kScreen);
        world().weaponMenuAttachClear = 0;
        r[3].ud[0] = 0xa;
        if (r[16].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x200540, 0x1ffa2c)) // WeaponMenuAttachKey
                return;
            goto screenDone;
        }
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
    screenDone:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sbyte(call, kRow);
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = shalf(call, kScreen);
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
            bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
            bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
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
        r[2].ud[0] = sx(0x292ba8);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0]}));
        copy24(0x293a30, 0xc0);
        if (call.callGuest(8, 0x20d1c0, 0x20d57c)) // GetNowTestNo
            return;
    tested:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto built;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x293a50);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[3].ud[0] = 2;
    iconCopy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x20d5a8))
                return;
            goto iconCopy;
        }
        call.ctx->fu[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = call.ctx->fu[2];
        r[5].ud[0] = sx(gpWord(call, -0x6b0c));
        local(0x174) = r[5].uw[0];
        local(0x180) = r[5].uw[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8c));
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
        r[6].ud[0] = sx(gpWord(call, -0x6b0c));
        if (call.callGuest(8, 0x1312d0, 0x20d634)) // CTextureManager::GetTexture
            return;
    icons:
        world().weaponIconTexture = r[2].uw[0];
        r[3] = {};
        goto orderTest;
    order:
        r[2].ud[0] = sx(r[3].uw[0] + call.sp());
        *Ptr<uint8_t>{call.ram, r[2].uw[0] + 0xe0} = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    orderTest:
        r[16].ud[0] = r[20].ud[0] << 48;
        r[16].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 48);
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20d644))
                return;
            goto order;
        }
        if (call.callGuest(8, 0x20d3d0, 0x20d66c)) // InitMenuWeaponModelData
            return;
    dataReady:
        r[20] = {};
        goto modelTest;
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
        r[4].ud[0] = sx(word(call, r[30].uw[0] + 0x8c));
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x20d868)) // GetPackFile
            return;
    packed:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
            goto next;
        r[4] = r[20];
        if (call.callGuest(8, 0x20d3b0, 0x20d880)) // GetMenuWeaponModelData
            return;
    stored:
        word(call, r[2].uw[0]) = r[5].uw[0];
    next:
        r[20].ud[0] = sx(r[20].uw[0] + 1);
    modelTest:
        r[2].ud[0] = sd(r[20].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20d678))
                return;
            goto model;
        }
        if (r[19].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x90));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8c));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x10);
            goto build;
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x8c));
        if (call.callGuest(8, 0x20d0a0, 0x20d8a8)) // SetWepEffectMenuReadBuf
            return;
    effect:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8c));
        r[1].ud[0] = 0x2d010;
        r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
    build:
        w.weaponModelBuildBuffer = r[2].uw[0];
        r[4] = r[17];
        r[5] = r[22];
        if (call.callGuest(8, 0x20d930, 0x20d8ec)) // WeaponModelBuildFunc
            return;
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
    // 0x1D91630 and 0x1D927E0) then, for each of the character's ten weapon slots (gp - 0x6B2C's + 0xAA8 * chara +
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
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
        *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        word(call, call.sp() + 0x94) = r[16].uw[0];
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
        r[2].ud[0] = sx(w.weaponModelBuildBuffer);
        r[1].ud[0] = 0x1d90000;
        word(call, kWeapons) = r[2].uw[0];
        r[2].ud[0] = 0xec00;
        word(call, kWeapons + 0xc) = r[2].uw[0];
        word(call, kWeapons + 8) = 0;
        r[3].ud[0] = sx(gpWord(call, -0x6b2c));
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
    slot:
        r[2].ud[0] = sx(r[19].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            r[4] = r[19];
            r[5].ud[0] = sx(0xfffffffe);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, kReference, 0x20db20)) // SetMenuWeaponModelReference
                return;
            goto slotNext;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0]}));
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
    info:
        if (call.callGuest(8, 0x20d400, 0x20db98)) // GetMenuWeaponModelInfo
            return;
    infoGot:
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 4));
        if (r[6].ud[0] != r[20].ud[0])
        {
            r[4].ud[0] = sx(r[4].uw[0] + 1);
            goto infoTest;
        }
        r[21].ud[0] = 1;
        r[4] = r[19];
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, kReference, 0x20dbb8))
            return;
        goto shared;
    infoTest:
        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20db90))
                return;
            goto info;
        }
    shared:
        if (r[21].ud[0] != 0)
            goto slotNext;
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
    slotNext:
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    slotTest:
        r[2].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20daf4))
                return;
            goto slot;
        }
        r[2].ud[0] = sx(w.weaponModelBuildBuffer);
        r[1].ud[0] = 0xec010;
        r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        world().weaponEffectReadBuf = r[2].uw[0];
        r[4].ud[0] = sx(world().weaponEffectReadBuf);
        if (call.callGuest(8, 0x22bc00, 0x20dcb0)) // MenuCalcBufAlignment
            return;
    aligned:
        world().weaponEffectReadBuf = r[2].uw[0];
        r[5].ud[0] = sx(gpWord(call, -0x746c));
        if (print(0x29dfb0, 0x20dcc8)) // "read buffer           = %p\n"
            return;
    log2:
        r[5].ud[0] = sx(w.weaponModelBuildBuffer);
        if (print(0x29dfd0, 0x20dcdc)) // "model build buffer    = %p\n"
            return;
    log3:
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(word(call, kWeapons + 0xc));
        if (print(0x29dff0, 0x20dcf4)) // "WeaponBuffer Size     = %d\n"
            return;
    log4:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, kWeapons + 8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, kWeapons));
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
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ff48c;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29d9c0;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
            call.callGuest(8, target, 0);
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
        if (r[2].ud[0] == 0)
            goto L1fdfbc;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fdfbc;
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea74) = static_cast<uint8_t>(r[2].uw[0]);
    L1fdfbc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x1fdfd0)) // CGamePad::Down
            return;
    L1fdfd0:
        if (r[2].ud[0] == 0)
            goto L1fdff8;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fdff8;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea74) = static_cast<uint8_t>(r[2].uw[0]);
    L1fdff8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1fe00c)) // CGamePad::Down
            return;
    L1fe00c:
        if (r[2].ud[0] == 0)
            goto L1fe08c;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fe020)) // ComMenuSePlay
            return;
    L1fe020:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea70)));
        if (r[3].ud[0] == 0)
            goto L1fe044;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1fe080;
        goto L1fe080;
    L1fe044:
        r[2].ud[0] = sx(gpWord(call, -0x6b28));
        if (r[2].ud[0] != 0)
            goto L1fe064;
        r[4].ud[0] = sx(gpWord(call, -0x6b0c));
        if (call.callGuest(8, 0x22d0e0, 0x1fe05c)) // MenuTextureReload
            return;
    L1fe05c:
        if (call.callGuest(8, 0x22a6b0, 0x1fe064)) // DngActiveWeaponTextureCopy
            return;
    L1fe064:
        r[2].ud[0] = 0x12;
        gpWord(call, -0x77e0) = r[2].uw[0];
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea80) = 0;
    L1fe080:
        r[19].ud[0] = 1;
        goto L1fe130;
    L1fe08c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fe0a0)) // CGamePad::Down
            return;
    L1fe0a0:
        if (r[2].ud[0] == 0)
            goto L1fe130;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea70)));
        if (r[2].ud[0] == 0)
            goto L1fe0c0;
        goto L1fe12c;
    L1fe0c0:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (call.callGuest(8, 0x1f3da0, 0x1fe0d0)) // GetDefaultWeaponNo
            return;
    L1fe0d0:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[3].ud[0] = sx(r[4].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(gpWord(call, -0x6aec));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fe110;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fe108)) // ComMenuSePlay
            return;
    L1fe108:
        goto L1fe12c;
    L1fe110:
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        if (call.callGuest(8, 0x22cef0, 0x1fe12c)) // ComMenuSePlay
            return;
    L1fe12c:
        r[19].ud[0] = 1;
    L1fe130:
        if (r[19].ud[0] != 0)
            goto L1ff48c;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x12b870, 0x1fe14c)) // CGamePad::Down
            return;
    L1fe14c:
        if (r[2].ud[0] == 0)
            goto L1fe184;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea75) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1fe184;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea75) = static_cast<uint8_t>(0);
    L1fe184:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x12b870, 0x1fe198)) // CGamePad::Down
            return;
    L1fe198:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea75) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (sd(r[2].ud[0]) >= 0)
            goto L1ff48c;
        r[2].ud[0] = sx(r[17].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea75) = static_cast<uint8_t>(r[2].uw[0]);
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
        if (r[2].ud[0] == 0)
            goto L1fe258;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea90));
        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fe244;
        r[1].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fe244;
        r[2].ud[0] = sx(r[4].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
        goto L1fe258;
    L1fe244:
        r[5] = r[19];
        if (call.callGuest(8, 0x1fde70, 0x1fe250)) // WeaponMenuKastumSelectUp
            return;
    L1fe250:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1fe258:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x1fe26c)) // CGamePad::Down
            return;
    L1fe26c:
        if (r[2].ud[0] == 0)
            goto L1fe2b4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1fe2a8;
        r[4].ud[0] = sx(r[3].uw[0] + 0x1);
        r[5] = r[19];
        if (call.callGuest(8, 0x1fded0, 0x1fe298)) // WeaponMenuKastumSelectDown
            return;
    L1fe298:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
        goto L1fe2b4;
    L1fe2a8:
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1fe2b4:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x1fe2c8)) // CGamePad::Down
            return;
    L1fe2c8:
        if (r[2].ud[0] == 0)
            goto L1fe30c;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] != 0)
            goto L1fe30c;
        r[2].ud[0] = 0xc;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea79) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = {};
        if (call.callGuest(8, 0x22cef0, 0x1fe304)) // ComMenuSePlay
            return;
    L1fe304:
        goto L1ff48c;
    L1fe30c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fe320)) // CGamePad::Down
            return;
    L1fe320:
        if (r[2].ud[0] == 0)
            goto L1feb4c;
        r[1].ud[0] = 0x1da0000;
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[4] = r[17];
        if (call.callGuest(8, 0x1fbeb0, 0x1fe33c)) // NowWeaponStatusValue
            return;
    L1fe33c:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea90));
        r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ff48c;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29d9a0;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
            call.callGuest(8, target, 0);
            return;
        }
    L1fe36c:
        r[5].ud[0] = sx(gpWord(call, -0x6b2c));
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x42c8));
        r[2].ud[0] = r[2].ud[0] & 0x20;
        if (r[2].ud[0] == 0)
            goto L1fe3bc;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fe39c)) // ComMenuSePlay
            return;
    L1fe39c:
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1ff48c;
    L1fe3bc:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
        r[2].ud[0] = 0xa;
        if (r[4].ud[0] != r[2].ud[0])
            goto L1fe400;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fe3f8)) // ComMenuSePlay
            return;
    L1fe3f8:
        goto L1ff48c;
    L1fe400:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1fe438;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[4].uw[0]);
        if (call.callGuest(8, 0x22cef0, 0x1fe430)) // ComMenuSePlay
            return;
    L1fe430:
        goto L1ff48c;
    L1fe438:
        r[2].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        byte(call, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[19].uw[0]);
        gpWord(call, -0x6a88) = 0;
        r[3].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[3].uw[0]);
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        r[2].ud[0] = sx(gpWord(call, -0x6b28));
        if (r[2].ud[0] != 0)
            goto L1fe4a8;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1fe47c;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (r[2].ud[0] == r[3].ud[0])
            goto L1fe498;
    L1fe47c:
        r[3].ud[0] = 3;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1fe4a8;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (r[2].ud[0] != r[3].ud[0])
            goto L1fe4a8;
    L1fe498:
        if (call.callGuest(8, 0x13ecc0, 0x1fe4a0)) // StartReadBG
            return;
    L1fe4a0:
        if (call.callGuest(8, 0x20d0b0, 0x1fe4a8)) // DngWepEffectReadStart
            return;
    L1fe4a8:
        r[4].ud[0] = 0x17;
        if (call.callGuest(8, 0x22cef0, 0x1fe4b4)) // ComMenuSePlay
            return;
    L1fe4b4:
        goto L1ff48c;
    L1fe4bc:
        r[2].ud[0] = 0xa;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(0);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x16)));
        if (call.callGuest(8, 0x20d090, 0x1fe4e4)) // SetOldEffectKind
            return;
    L1fe4e4:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x1fe4f0)) // GetWeaponHoleNum
            return;
    L1fe4f0:
        r[17] = r[2];
        r[4].ud[0] = sx(gpWord(call, -0x72e4));
        if (call.callGuest(8, 0x157b40, 0x1fe500)) // CSaveData::GetMenuCursor
            return;
    L1fe500:
        r[19] = r[2];
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22f760, 0x1fe510)) // PersonalRetMax
            return;
    L1fe510:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        if (r[3].ud[0] != 0)
            goto L1fe69c;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x1a)));
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1fe548;
        r[1].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1fe554;
    L1fe548:
        r[3].ud[0] = 0xa;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[3].uw[0]);
    L1fe554:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x6)));
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1fe758;
        r[3].ud[0] = 8;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1fe68c;
        r[3].ud[0] = 0xa;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1fe5c8;
        r[3].ud[0] = 9;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1fe5a0;
        goto L1fe758;
    L1fe5a0:
        r[4].ud[0] = sx(r[17].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fe758;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[4].uw[0];
        goto L1fe758;
    L1fe5c8:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L1fe5e4;
        call.ctx->pc = 0x1fe5e0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1fe5e4:
        r[3].ud[0] = call.ctx->lo;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea9c) = r[3].uw[0];
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L1fe604;
        call.ctx->pc = 0x1fe600; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1fe604:
        r[3].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(r[3].uw[0] - 0x4);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea9c));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fe758;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea9c) = r[4].uw[0];
        goto L1fe644;
    L1fe630:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sx(r[3].uw[0] - 0x5);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[3].uw[0];
    L1fe644:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1fe630))
                return;
            goto L1fe630;
        }
        goto L1fe674;
    L1fe660:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sx(r[3].uw[0] + 0x5);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[3].uw[0];
    L1fe674:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        if (sd(r[3].ud[0]) < 0)
        {
            if (call.checkpoint(32, 0x1fe660))
                return;
            goto L1fe660;
        }
        goto L1fe758;
    L1fe68c:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        goto L1fe758;
    L1fe69c:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L1fe6b8;
        call.ctx->pc = 0x1fe6b4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1fe6b8:
        r[3].ud[0] = call.ctx->lo;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea9c) = r[3].uw[0];
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L1fe6d8;
        call.ctx->pc = 0x1fe6d4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1fe6d8:
        r[3].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(r[3].uw[0] - 0x4);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea9c));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fe758;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea9c) = r[4].uw[0];
        goto L1fe718;
    L1fe704:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sx(r[3].uw[0] - 0x5);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[3].uw[0];
    L1fe718:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1fe704))
                return;
            goto L1fe704;
        }
        goto L1fe748;
    L1fe734:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sx(r[3].uw[0] + 0x5);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[3].uw[0];
    L1fe748:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        if (sd(r[3].ud[0]) < 0)
        {
            if (call.checkpoint(32, 0x1fe734))
                return;
            goto L1fe734;
        }
    L1fe758:
        if (sd(r[17].ud[0]) > 0)
            goto L1fe770;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea76) = static_cast<uint8_t>(0);
        goto L1fe77c;
    L1fe770:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea76) = static_cast<uint8_t>(r[3].uw[0]);
    L1fe77c:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        if (sd(r[3].ud[0]) >= 0)
            goto L1fe794;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
    L1fe794:
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L1fe7a8;
        call.ctx->pc = 0x1fe7a4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1fe7a8:
        r[5].ud[0] = call.ctx->lo;
        r[4].ud[0] = 0x7f;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea9c));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea94) = f[0];
        r[2].ud[0] = 0x42e40000;
        f[1] = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        f[0] = word(call, 0x1d9ea9c);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = r[5].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x430c0000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea98) = f[0];
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x22cef0, 0x1fe828)) // ComMenuSePlay
            return;
    L1fe828:
        goto L1ff48c;
    L1fe830:
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x16)));
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea77) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea77)));
        if (sd(r[2].ud[0]) < 0)
            goto L1fe870;
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1fe878;
    L1fe870:
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea77) = static_cast<uint8_t>(0);
    L1fe878:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x22cef0, 0x1fe884)) // ComMenuSePlay
            return;
    L1fe884:
        goto L1ff48c;
    L1fe88c:
        r[4].ud[0] = 0xb1;
        r[5].ud[0] = sx(gpWord(call, -0x6aa0));
        if (call.callGuest(8, 0x232130, 0x1fe89c)) // GetNowItemNum
            return;
    L1fe89c:
        if (sd(r[2].ud[0]) > 0)
            goto L1fe8b8;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fe8b0)) // ComMenuSePlay
            return;
    L1fe8b0:
        goto L1ff48c;
    L1fe8b8:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[4].ud[0] = sx(gpWord(call, -0x6b2c));
        r[5].ud[0] = 0xb1;
        r[7].ud[0] = 4;
        r[8] = r[17];
        if (call.callGuest(8, 0x20c3e0, 0x1fe8d8)) // ItemUseFunc
            return;
    L1fe8d8:
        r[4].ud[0] = 2;
        if (r[2].ud[0] != r[4].ud[0])
            goto L1fe978;
        r[4].ud[0] = 0xb1;
        r[5].ud[0] = sx(gpWord(call, -0x6aa0));
        if (call.callGuest(8, 0x2321c0, 0x1fe8f4)) // DeleteItemAfterUseItem
            return;
    L1fe8f4:
        r[4].ud[0] = 0x18;
        if (call.callGuest(8, 0x22cef0, 0x1fe900)) // ComMenuSePlay
            return;
    L1fe900:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        if (call.callGuest(8, 0x1f3dc0, 0x1fe90c)) // IsDefaultWeapon
            return;
    L1fe90c:
        if (sd(r[2].ud[0]) < 0)
            goto L1fe92c;
        r[4].ud[0] = r[19].ud[0] << 56;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
        r[5].ud[0] = 1;
        r[6] = r[5];
        if (call.callGuest(8, 0x20d470, 0x1fe92c)) // SetMenuWeaponModelReference
            return;
    L1fe92c:
        r[3].ud[0] = r[19].ud[0] << 56;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1d90000;
        r[2].ud[0] = 0x1d91630;
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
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
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        goto L1ff48c;
    L1fe978:
        if (call.callGuest(8, 0x22cef0, 0x1fe980)) // ComMenuSePlay
            return;
    L1fe980:
        goto L1ff48c;
    L1fe988:
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (call.callGuest(8, 0x1f3da0, 0x1fe99c)) // GetDefaultWeaponNo
            return;
    L1fe99c:
        if (r[19].ud[0] != r[2].ud[0])
            goto L1fe9d0;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fe9c8)) // ComMenuSePlay
            return;
    L1fe9c8:
        goto L1ff48c;
    L1fe9d0:
        r[2].ud[0] = 0x10c;
        if (r[19].ud[0] != r[2].ud[0])
            goto L1fea18;
        if (call.callGuest(8, 0x20bf80, 0x1fe9e4)) // GetMenuHebikiriFlag
            return;
    L1fe9e4:
        if (r[2].ud[0] != 0)
            goto L1fea18;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fea10)) // ComMenuSePlay
            return;
    L1fea10:
        goto L1ff48c;
    L1fea18:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x2)));
        r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1fea54;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 8;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fea4c)) // ComMenuSePlay
            return;
    L1fea4c:
        goto L1ff48c;
    L1fea54:
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[4].uw[0];
        if (call.callGuest(8, 0x22cef0, 0x1fea74)) // ComMenuSePlay
            return;
    L1fea74:
        goto L1ff48c;
    L1fea7c:
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[5].ud[0] = sx(r[2].uw[0] + 0x504);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        r[3] = {};
        r[4] = {};
        goto L1feab8;
    L1fea98:
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1feab4;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1feab4:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1feab8:
        r[2].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1fea98))
                return;
            goto L1fea98;
        }
        r[2].ud[0] = sd(r[3].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1feafc;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1feaf4)) // ComMenuSePlay
            return;
    L1feaf4:
        goto L1ff48c;
    L1feafc:
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[4].uw[0];
        if (call.callGuest(8, 0x22cef0, 0x1feb1c)) // ComMenuSePlay
            return;
    L1feb1c:
        goto L1ff48c;
    L1feb24:
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x22cef0, 0x1feb44)) // ComMenuSePlay
            return;
    L1feb44:
        goto L1ff48c;
    L1feb4c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1feb60)) // CGamePad::Down
            return;
    L1feb60:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(0);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1feb7c)) // ComMenuSePlay
            return;
    L1feb7c:
        goto L1ff48c;
    L1feb84:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf;
        if (call.callGuest(8, 0x12b870, 0x1feba4)) // CGamePad::Down
            return;
    L1feba4:
        if (r[2].ud[0] == 0)
            goto L1febb8;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1febb8)) // ComMenuSePlay
            return;
    L1febb8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x1febcc)) // CGamePad::Down
            return;
    L1febcc:
        if (r[2].ud[0] == 0)
            goto L1febf4;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea77)));
        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1febf4;
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea77) = static_cast<uint8_t>(r[2].uw[0]);
    L1febf4:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x1fec08)) // CGamePad::Down
            return;
    L1fec08:
        if (r[2].ud[0] == 0)
            goto L1fec30;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea77)));
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1fec30;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea77) = static_cast<uint8_t>(r[2].uw[0]);
    L1fec30:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fec44)) // CGamePad::Down
            return;
    L1fec44:
        if (r[2].ud[0] == 0)
            goto L1fecb4;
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
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea77)));
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1fc110, 0x1fec84)) // WeaponMenuCheckEnableSetElem
            return;
    L1fec84:
        if (r[2].ud[0] == 0)
            goto L1feca0;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fec98)) // ComMenuSePlay
            return;
    L1fec98:
        goto L1ff48c;
    L1feca0:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x22cef0, 0x1fecac)) // ComMenuSePlay
            return;
    L1fecac:
        goto L1ff48c;
    L1fecb4:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1fecc8)) // CGamePad::Down
            return;
    L1fecc8:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(gpWord(call, -0x6b28));
        if (r[2].ud[0] != 0)
            goto L1fed1c;
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        r[3].ud[0] = 3;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1fed1c;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (r[2].ud[0] != r[3].ud[0])
            goto L1fed1c;
        if (call.callGuest(8, 0x13ecc0, 0x1fed14)) // StartReadBG
            return;
    L1fed14:
        if (call.callGuest(8, 0x20d0b0, 0x1fed1c)) // DngWepEffectReadStart
            return;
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
        if (r[2].ud[0] == 0)
            goto L1fed78;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] == 0)
            goto L1fed6c;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        goto L1fed78;
    L1fed6c:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1fed78:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] != 0)
            goto L1fee54;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fed9c)) // CGamePad::Down
            return;
    L1fed9c:
        if (r[2].ud[0] == 0)
            goto L1fee54;
        r[1].ud[0] = 0x1da0000;
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[2].ud[0] = sx(r[19].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(gpWord(call, -0x6aec));
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        if (call.callGuest(8, 0x232080, 0x1fedc8)) // GetWeaponMaxExp
            return;
    L1fedc8:
        r[3].ud[0] = sx(gpWord(call, -0x6aec));
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x14)));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
            goto L1fedf0;
        r[4].ud[0] = 0xb2;
        r[5].ud[0] = sx(gpWord(call, -0x6aa0));
        if (call.callGuest(8, 0x2321c0, 0x1fedf0)) // DeleteItemAfterUseItem
            return;
    L1fedf0:
        r[2].ud[0] = sx(gpWord(call, -0x6aec));
        r[5].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1d90000;
        r[2].ud[0] = 0x1d91630;
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daa8e0;
        r[7].ud[0] = sx(w.weaponEffectReadBuf);
        r[8].ud[0] = sx(w.itemMenuTexBlock);
        if (call.callGuest(8, 0x236280, 0x1fee24)) // CWeaponLevelUp::SetLevelUpValue
            return;
    L1fee24:
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x22cef0, 0x1fee4c)) // ComMenuSePlay
            return;
    L1fee4c:
        goto L1ff48c;
    L1fee54:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1fee84;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fee7c)) // CGamePad::Down
            return;
    L1fee7c:
        if (r[2].ud[0] != 0)
            goto L1feea0;
    L1fee84:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1fee98)) // CGamePad::Down
            return;
    L1fee98:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
    L1feea0:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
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
        if (r[2].ud[0] == 0)
            goto L1fef14;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] == 0)
            goto L1fef08;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        goto L1fef14;
    L1fef08:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1fef14:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1fef44;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fef3c)) // CGamePad::Down
            return;
    L1fef3c:
        if (r[2].ud[0] != 0)
            goto L1fef60;
    L1fef44:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1fef58)) // CGamePad::Down
            return;
    L1fef58:
        if (r[2].ud[0] == 0)
            goto L1fef8c;
    L1fef60:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1fef84)) // ComMenuSePlay
            return;
    L1fef84:
        goto L1ff48c;
    L1fef8c:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] != 0)
            goto L1ff48c;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1fefb0)) // CGamePad::Down
            return;
    L1fefb0:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90418));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90410));
        r[7].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(gpWord(call, -0x6aec));
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1d90000;
        r[2].ud[0] = 0x1d91630;
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daa8e0;
        r[8].ud[0] = sx(w.itemMenuTexBlock);
        if (call.callGuest(8, 0x2368d0, 0x1ff014)) // CWeaponLevelUp::SetStatusBreak
            return;
    L1ff014:
        r[2].ud[0] = 8;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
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
        if (r[2].ud[0] == 0)
            goto L1ff0a4;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1ff0a4:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x1ff0b8)) // CGamePad::Down
            return;
    L1ff0b8:
        if (r[2].ud[0] == 0)
            goto L1ff0d4;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1ff0d4:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (sd(r[2].ud[0]) >= 0)
            goto L1ff0f0;
        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1ff0f0:
        r[3].ud[0] = sx(r[19].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ff110;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
    L1ff110:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1ff124)) // CGamePad::Down
            return;
    L1ff124:
        if (r[2].ud[0] == 0)
            goto L1ff14c;
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        goto L1ff48c;
    L1ff14c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1ff160)) // CGamePad::Down
            return;
    L1ff160:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[19] = {};
        r[20] = {};
        goto L1ff198;
    L1ff178:
        r[2].ud[0] = sx(r[20].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x28)));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1ff194;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L1ff194:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L1ff198:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x1ff1a4)) // GetWeaponHoleNum
            return;
    L1ff1a4:
        r[2].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ff178))
                return;
            goto L1ff178;
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x160)));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x162)));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1ff200;
        if (r[19].ud[0] != 0)
            goto L1ff200;
        r[1].ud[0] = 0x1db0000;
        half(call, 0x1dabbbe) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[3].uw[0];
        goto L1ff48c;
    L1ff200:
        if (r[4].ud[0] != 0)
            goto L1ff224;
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(0);
        goto L1ff48c;
    L1ff224:
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea78) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1ff48c;
    L1ff244:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        if (call.callGuest(8, 0x12b870, 0x1ff258)) // CGamePad::Down
            return;
    L1ff258:
        if (r[2].ud[0] == 0)
            goto L1ff28c;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] == 0)
            goto L1ff280;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
        goto L1ff28c;
    L1ff280:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
    L1ff28c:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1ff2bc;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1ff2b4)) // CGamePad::Down
            return;
    L1ff2b4:
        if (r[2].ud[0] != 0)
            goto L1ff2d8;
    L1ff2bc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1ff2d0)) // CGamePad::Down
            return;
    L1ff2d0:
        if (r[2].ud[0] == 0)
            goto L1ff304;
    L1ff2d8:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = r[2].uw[0];
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1ff2fc)) // ComMenuSePlay
            return;
    L1ff2fc:
        goto L1ff48c;
    L1ff304:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1d9ea90));
        if (r[2].ud[0] != 0)
            goto L1ff48c;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1ff328)) // CGamePad::Down
            return;
    L1ff328:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(gpWord(call, -0x6aec));
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1d90000;
        r[2].ud[0] = 0x1d91630;
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daa8e0;
        r[7].ud[0] = sx(w.weaponEffectReadBuf);
        r[8].ud[0] = sx(w.itemMenuTexBlock);
        if (call.callGuest(8, 0x236c30, 0x1ff378)) // CWeaponLevelUp::SetBuildUp
            return;
    L1ff378:
        r[2].ud[0] = 9;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea90) = 0;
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
        if (r[2].ud[0] == 0)
            goto L1ff400;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ebe8)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ebe8)));
        if (sd(r[2].ud[0]) >= 0)
            goto L1ff3f4;
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(r[2].uw[0]);
    L1ff3f4:
        r[4] = {};
        if (call.callGuest(8, 0x22cef0, 0x1ff400)) // ComMenuSePlay
            return;
    L1ff400:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x12b870, 0x1ff414)) // CGamePad::Down
            return;
    L1ff414:
        if (r[2].ud[0] == 0)
            goto L1ff458;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ebe8)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ebe8)));
        r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1ff44c;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ebe8) = static_cast<uint8_t>(0);
    L1ff44c:
        r[4] = {};
        if (call.callGuest(8, 0x22cef0, 0x1ff458)) // ComMenuSePlay
            return;
    L1ff458:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1ff46c)) // CGamePad::Down
            return;
    L1ff46c:
        if (r[2].ud[0] == 0)
            goto L1ff48c;
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea72) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1ff48c)) // ComMenuSePlay
            return;
    L1ff48c:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        if (r[18].ud[0] == r[2].ud[0])
            goto L1ff684;
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        r[2].ud[0] = sx(gpWord(call, -0x6b28));
        if (r[2].ud[0] != 0)
            goto L1ff4c8;
        if (r[4].ud[0] != r[18].ud[0])
            goto L1ff4c8;
        r[5].ud[0] = sx(gpWord(call, -0x6b00));
        r[6].ud[0] = sx(gpWord(call, -0x6b1c));
        if (call.callGuest(8, 0x20dd60, 0x1ff4c8)) // DngWeaponEquipModelBuild
            return;
    L1ff4c8:
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[3].ud[0] = sx(gpWord(call, -0x6b2c));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x450c);
        gpWord(call, -0x6aec) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6b1c));
        if (call.callGuest(8, 0x20d1d0, 0x1ff4f4)) // StartReadWepMDS
            return;
    L1ff4f4:
        if (r[2].ud[0] == 0)
            goto L1ff678;
        gpWord(call, -0x6afc) = 0;
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea80) = 0;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[4].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        if (call.callGuest(8, 0x1001c8, 0x1ff528)) // abs
            return;
    L1ff528:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1ff5ac;
        r[4] = {};
        goto L1ff5a0;
    L1ff540:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b50;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x10e);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1ff5a0:
        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ff540))
                return;
            goto L1ff540;
        }
    L1ff5ac:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[4].ud[0] = sx(gpWord(call, -0x6b2c));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x450c);
        gpWord(call, -0x6aec) = r[2].uw[0];
        r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea74) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        if (sd(r[2].ud[0]) < 0)
            goto L1ff5f8;
        r[2].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1ff600;
    L1ff5f8:
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea74) = static_cast<uint8_t>(0);
    L1ff600:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[2].ud[0] = 0xd6;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0xe8;
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        gpWord(call, -0x6a84) = f[0];
        r[2].ud[0] = sx(0 - r[4].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        gpWord(call, -0x6a80) = f[0];
        r[1].ud[0] = 0x1da0000;
        half(call, 0x1d9ea7c) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1d9ea80) = 0;
        r[16] = {};
        goto L1ff684;
    L1ff678:
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1ff684)) // ComMenuSePlay
            return;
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
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        if (call.callGuest(8, 0x1f58a0, 0x200cb4)) // BtlMenuTexBlockEnter
            return;
    L200cb4:
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea7c)));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L200d08;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L200ce0;
        goto L200d28;
    L200ce0:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea80));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L200d28;
        r[16].ud[0] = 0x80;
        goto L200d28;
    L200d08:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea80));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
        if (sd(r[16].ud[0]) >= 0)
            goto L200d28;
        r[16] = {};
    L200d28:
        r[17] = {};
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[1].ud[0] = r[6].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L201048;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29da40;
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            switch (target)
            {
            case 0x200d60: goto L200d60;
            case 0x200d5c: goto L200d5c;
            default: break;
            }
            call.callGuest(8, target, 0);
            return;
        }
    L200d5c:
        r[17].ud[0] = 1;
    L200d60:
        r[19] = {};
        goto L200eb0;
    L200d6c:
        r[2].ud[0] = sx(r[19].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[7].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b50;
        r[8].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[8].uw[0])));
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[3].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + 0x10e);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[7].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[2] = word(call, r[7].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, r[7].uw[0]) = f[0];
        if (r[17].ud[0] == 0)
            goto L200df4;
        if (r[19].ud[0] != r[6].ud[0])
            goto L200eac;
    L200df4:
        r[21].ud[0] = sx(w.charaFaceTexture);
        r[18] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[8].uw[0])));
        r[3].ud[0] = 0x6a;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L200e20;
        r[18] = r[3];
        r[2].ud[0] = sx(r[2].uw[0] - 0x3);
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
    L200e20:
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L200e40;
        r[21].ud[0] = sx(w.btStatus2Texture);
        r[18].ud[0] = 0x8c;
        r[6] = r[18];
    L200e40:
        word(call, call.sp() + 0x1c0) = r[18].uw[0];
        word(call, call.sp() + 0x1c4) = r[6].uw[0];
        r[2].ud[0] = 0x6a;
        word(call, call.sp() + 0x1c8) = r[2].uw[0];
        word(call, call.sp() + 0x1cc) = r[2].uw[0];
        f[21] = word(call, r[7].uw[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x200e64)) // fptosi
            return;
    L200e64:
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x200e70)) // fptosi
            return;
    L200e70:
        word(call, call.sp() + 0x1b0) = r[2].uw[0];
        r[2].ud[0] = 0xe;
        word(call, call.sp() + 0x1b4) = r[2].uw[0];
        r[2].ud[0] = 0x64;
        word(call, call.sp() + 0x1b8) = r[2].uw[0];
        word(call, call.sp() + 0x1bc) = r[2].uw[0];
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x200d6c))
                return;
            goto L200d6c;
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
        if (r[17].ud[0] != 0)
            goto L201048;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.weaponMenuBlinkSet));
        if (r[2].ud[0] != 0)
            goto L200f00;
        w.weaponMenuBlink = 0;
        r[2].ud[0] = 1;
        w.weaponMenuBlinkSet = static_cast<uint8_t>(r[2].uw[0]);
    L200f00:
        r[18] = r[16];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        if (r[2].ud[0] != 0)
            goto L200f44;
        r[2].ud[0] = sx(w.weaponMenuBlink);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.weaponMenuBlink = r[2].uw[0];
        r[2].ud[0] = sx(w.weaponMenuBlink);
        r[1].ud[0] = 0xf0000;
        r[1].ud[0] = r[1].ud[0] | 0x4241;
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L200f48;
        w.weaponMenuBlink = 0;
        goto L200f48;
    L200f44:
        r[18] = {};
    L200f48:
        r[3].ud[0] = sx(w.weaponMenuBlink);
        r[2].ud[0] = 0x32;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        r[1].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L201048;
        r[2].ud[0] = 0x1e;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L200f94;
        call.ctx->pc = 0x200f90; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L200f94:
        r[2].ud[0] = call.ctx->lo;
        r[19].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = 0x60;
        word(call, call.sp() + 0x90) = r[2].uw[0];
        r[2].ud[0] = 0x68;
        word(call, call.sp() + 0x94) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        r[21].ud[0] = sx(call.sp() + 0x98);
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x18;
        r[22].ud[0] = sx(call.sp() + 0x9c);
        word(call, r[22].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[22].uw[0]));
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = 0x102;
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        word(call, call.sp() + 0x1d0) = r[2].uw[0];
        r[2].ud[0] = 0x48;
        word(call, call.sp() + 0x1d4) = r[2].uw[0];
        word(call, call.sp() + 0x1d8) = r[3].uw[0];
        word(call, call.sp() + 0x1dc) = r[4].uw[0];
        r[4].ud[0] = sx(w.btStatus2Texture);
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7] = r[18];
        if (call.callGuest(8, 0x22cf20, 0x201000)) // DrawMenu2DSprite
            return;
    L201000:
        r[3].ud[0] = sx(word(call, call.sp() + 0x90));
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[22].uw[0]));
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = sx(r[19].uw[0] + 0x174);
        word(call, call.sp() + 0x1e0) = r[2].uw[0];
        r[2].ud[0] = 0x48;
        word(call, call.sp() + 0x1e4) = r[2].uw[0];
        word(call, call.sp() + 0x1e8) = r[3].uw[0];
        word(call, call.sp() + 0x1ec) = r[4].uw[0];
        r[4].ud[0] = sx(w.btStatus2Texture);
        r[5].ud[0] = sx(call.sp() + 0x1e0);
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7] = r[18];
        if (call.callGuest(8, 0x22cf20, 0x201048)) // DrawMenu2DSprite
            return;
    L201048:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[1].ud[0] = r[6].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L201140;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29da10;
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            switch (target)
            {
            case 0x201078: goto L201078;
            case 0x2010c8: goto L2010c8;
            default: break;
            }
            call.callGuest(8, target, 0);
            return;
        }
    L201078:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[2].ud[0] = 0xd6;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0xe8;
        r[20].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(0 - r[6].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fadd(call.ctx, f[0], f[1]);
        goto L201140;
    L2010c8:
        r[1].ud[0] = 0x1da0000;
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[2].ud[0] = 0xd6;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42a00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x2010fc)) // fptosi
            return;
    L2010fc:
        r[20] = r[2];
        r[2].ud[0] = sx(0 - r[18].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0xffffffffc1300000ull;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fadd(call.ctx, f[0], f[1]);
    L201140:
        f[0] = r[20].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = gpWord(call, -0x6a84);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40800000;
        f[2] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        gpWord(call, -0x6a84) = f[0];
        f[1] = gpWord(call, -0x6a80);
        f[0] = bozo::fsub(call.ctx, f[20], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        gpWord(call, -0x6a80) = f[0];
        r[18] = r[16];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea7c)));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2011e8;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2011e8;
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2011d0;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2011c4;
        goto L2011ec;
    L2011c4:
        r[18].ud[0] = sx(r[16].uw[0] - 0x9);
        goto L2011ec;
    L2011d0:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea80));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        goto L2011ec;
    L2011e8:
        r[18] = r[16];
    L2011ec:
        if (sd(r[18].ud[0]) >= 0)
            goto L2011f8;
        r[18] = {};
    L2011f8:
        r[1].ud[0] = sd(r[18].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L201208;
        r[18].ud[0] = 0x80;
    L201208:
        f[12] = gpWord(call, -0x6a84);
        if (call.callGuest(8, 0x1110b0, 0x201214)) // fptosi
            return;
    L201214:
        r[20] = r[2];
        f[12] = gpWord(call, -0x6a80);
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea75)));
        r[4] = r[20];
        r[6] = r[18];
        if (call.callGuest(8, 0x1fb760, 0x201234)) // BtlWeaponDraw
            return;
    L201234:
        if (r[17].ud[0] != 0)
            goto L201250;
        r[4].ud[0] = 0x4e;
        r[5].ud[0] = 0x144;
        r[6] = r[16];
        if (call.callGuest(8, 0x2007b0, 0x201250)) // RepairAndLevelUpDraw
            return;
    L201250:
        r[17].ud[0] = 0x70;
        r[4].ud[0] = sx(gpWord(call, -0x6b20));
        if (call.callGuest(8, 0x22d0e0, 0x201260)) // MenuTextureReload
            return;
    L201260:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[1].ud[0] = r[4].ud[0] < 0xc ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L201520;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29d9e0;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
            call.callGuest(8, target, 0);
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
        word(call, 0x1da0c28) = 0;
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da2264) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da22dc));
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
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[2].uw[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0c28) = r[2].uw[0];
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da2264) = r[2].uw[0];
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
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xa0)));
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
        r[6].ud[0] = sx(word(call, 0x1d9ea90));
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
        if (r[2].ud[0] == 0)
            goto L201520;
        r[4] = r[17];
        r[5] = r[4];
        r[6] = r[18];
        if (call.callGuest(8, 0x1fc220, 0x201444)) // DrawWeaponSelectDialog
            return;
    L201444:
        goto L201520;
    L20144c:
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L201520;
        r[4].ud[0] = 0xe6;
        r[5].ud[0] = 0x12;
        r[6].ud[0] = 0x96;
        r[7] = r[16];
        if (call.callGuest(8, 0x1f9f10, 0x201478)) // DrawBtlMenuLRCursor
            return;
    L201478:
        goto L201520;
    L201480:
        r[4].ud[0] = sx(gpWord(call, -0x6b20));
        if (call.callGuest(8, 0x22d0e0, 0x20148c)) // MenuTextureReload
            return;
    L20148c:
        r[4].ud[0] = 0x154;
        r[5].ud[0] = 0x78;
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = sx(word(call, 0x1d9ea88));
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
        r[2].ud[0] = sx(gpWord(call, -0x6a8c));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x10)));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L201520;
        r[4].ud[0] = sx(gpWord(call, -0x6b0c));
        if (call.callGuest(8, 0x22d0e0, 0x2014e0)) // MenuTextureReload
            return;
    L2014e0:
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90460);
        if (call.callGuest(8, 0x1110b0, 0x2014f0)) // fptosi
            return;
    L2014f0:
        r[16] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90464);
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
    L201520:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        if (sd(r[3].ud[0]) >= 0)
            goto L201538;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea74) = static_cast<uint8_t>(0);
    L201538:
        r[1].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L201550;
        r[2].ud[0] = 9;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1d9ea74) = static_cast<uint8_t>(r[2].uw[0]);
    L201550:
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(gpWord(call, -0x6aec));
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (call.callGuest(8, 0x231f10, 0x201570)) // GetWeaponHoleNum
            return;
    L201570:
        r[3].ud[0] = 0x290000;
        r[6].ud[0] = 0x293370;
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[4].ud[0] = 3;
    L201580:
        bozo::load128(call.ram, call.ctx, call.rt, r[6].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x201580))
                return;
            goto L201580;
        }
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea90)));
        r[4].ud[0] = sx(r[3].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[6].ud[0] = r[4].ud[0] << 48;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
        r[4].ud[0] = sx(r[17].uw[0] + r[6].uw[0]);
        half(call, call.sp() + 0xc6) = static_cast<uint16_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea77)));
        r[4].ud[0] = sx(r[5].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 3);
        r[4].ud[0] = sx(r[4].uw[0] + 0x86);
        half(call, call.sp() + 0xca) = static_cast<uint16_t>(r[4].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] + 0xdc);
        half(call, call.sp() + 0xce) = static_cast<uint16_t>(r[7].uw[0]);
        r[4].ud[0] = sx(r[6].uw[0] + 0xf2);
        half(call, call.sp() + 0xd2) = static_cast<uint16_t>(r[4].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] << 3);
        r[4].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[5].ud[0] = sx(r[4].uw[0] + 0xba);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1da0b9c)));
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        half(call, call.sp() + 0xd6) = static_cast<uint16_t>(r[4].uw[0]);
        half(call, call.sp() + 0xda) = static_cast<uint16_t>(r[7].uw[0]);
        half(call, call.sp() + 0xde) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = 0x90;
        r[4].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[4].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        half(call, call.sp() + 0xe4) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xc0)));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xc2)));
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea7c)));
        r[3].ud[0] = 0xc;
        if (r[4].ud[0] != r[3].ud[0])
            goto L201684;
        r[19].ud[0] = 0xb4;
        r[5].ud[0] = sx(r[17].uw[0] + 0x2e);
    L201684:
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] != r[3].ud[0])
            goto L2016b4;
        r[19].ud[0] = 0x171;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea79)));
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[5].ud[0] = sx(r[3].uw[0] + 0xbe);
    L2016b4:
        r[3].ud[0] = 0x290000;
        r[8].ud[0] = 0x2933a0;
        r[7].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = 6;
    L2016c4:
        bozo::load128(call.ram, call.ctx, call.rt, r[8].uw[0], &r[4]);
        bozo::load128(call.ram, call.ctx, call.rt, (r[8].uw[0] + 0x10), &r[3]);
        r[8].ud[0] = sx(r[8].uw[0] + 0x20);
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[7].uw[0], &r[4]);
        bozo::store128(call.ram, call.ctx, call.rt, (r[7].uw[0] + 0x10), &r[3]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        if (sd(r[6].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x2016c4))
                return;
            goto L2016c4;
        }
        r[3].ud[0] = sx(r[19].uw[0] + 0x19);
        word(call, call.sp() + 0x100) = r[3].uw[0];
        r[6].ud[0] = sx(r[5].uw[0] - 0x6);
        word(call, call.sp() + 0x104) = r[6].uw[0];
        r[3].ud[0] = sx(r[19].uw[0] + 0x1a);
        word(call, call.sp() + 0x110) = r[3].uw[0];
        word(call, call.sp() + 0x114) = r[6].uw[0];
        r[3].ud[0] = sx(r[19].uw[0] + 0x18);
        word(call, call.sp() + 0x120) = r[3].uw[0];
        word(call, call.sp() + 0x124) = r[6].uw[0];
        word(call, call.sp() + 0x130) = r[3].uw[0];
        word(call, call.sp() + 0x134) = r[6].uw[0];
        word(call, call.sp() + 0x140) = r[3].uw[0];
        r[4].ud[0] = sx(r[5].uw[0] - 0x8);
        word(call, call.sp() + 0x144) = r[4].uw[0];
        word(call, call.sp() + 0x150) = r[3].uw[0];
        word(call, call.sp() + 0x154) = r[6].uw[0];
        word(call, call.sp() + 0x160) = r[3].uw[0];
        word(call, call.sp() + 0x164) = r[4].uw[0];
        r[3].ud[0] = sx(r[19].uw[0] + 0x12);
        word(call, call.sp() + 0x170) = r[3].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] - 0x18);
        word(call, call.sp() + 0x174) = r[3].uw[0];
        r[3].ud[0] = sx(r[19].uw[0] + 0xc);
        word(call, call.sp() + 0x180) = r[3].uw[0];
        word(call, call.sp() + 0x184) = r[4].uw[0];
        word(call, call.sp() + 0x190) = r[3].uw[0];
        word(call, call.sp() + 0x194) = r[4].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = sx(r[2].uw[0] + 0xf0);
        r[2].ud[0] = sx(call.sp() + 0xb0);
        f[3] = word(call, r[3].uw[0]);
        f[2] = word(call, r[3].uw[0] + 0x4);
        f[1] = word(call, r[3].uw[0] + 0x8);
        f[0] = word(call, r[3].uw[0] + 0xc);
        word(call, r[2].uw[0]) = f[3];
        word(call, r[2].uw[0] + 0x4) = f[2];
        word(call, r[2].uw[0] + 0x8) = f[1];
        word(call, r[2].uw[0] + 0xc) = f[0];
        if (call.callGuest(8, 0x1f3f00, 0x201790)) // GetNowSelectWeapon
            return;
    L201790:
        if (r[2].ud[0] == 0)
            goto L2017d0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L2017d0;
        r[4].ud[0] = sx(call.sp() + 0x1a0);
        r[3].ud[0] = sx(call.sp() + 0xb0);
        f[3] = word(call, r[4].uw[0]);
        f[2] = word(call, r[4].uw[0] + 0x4);
        f[1] = word(call, r[4].uw[0] + 0x8);
        f[0] = word(call, r[4].uw[0] + 0xc);
        word(call, r[3].uw[0]) = f[3];
        word(call, r[3].uw[0] + 0x4) = f[2];
        word(call, r[3].uw[0] + 0x8) = f[1];
        word(call, r[3].uw[0] + 0xc) = f[0];
    L2017d0:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea7c)));
        r[3].ud[0] = 0xc;
        if (r[4].ud[0] != r[3].ud[0])
            goto L201804;
        r[3].ud[0] = sx(r[19].uw[0] + 0x19);
        word(call, call.sp() + 0xb0) = r[3].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] - 0x4);
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        r[3].ud[0] = 0x60;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        r[3].ud[0] = 0x18;
        word(call, call.sp() + 0xbc) = r[3].uw[0];
    L201804:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] == r[3].ud[0])
            goto L2019a4;
        r[3].ud[0] = 0xa;
        if (r[4].ud[0] == r[3].ud[0])
            goto L2018e4;
        r[3].ud[0] = 9;
        if (r[4].ud[0] == r[3].ud[0])
            goto L201ac4;
        r[3].ud[0] = 5;
        if (r[4].ud[0] == r[3].ud[0])
            goto L201ac4;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L201850;
        goto L201ac4;
    L201850:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L201ac4;
        r[18] = {};
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ea74)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(gpWord(call, -0x6aec));
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1fbeb0, 0x20188c)) // NowWeaponStatusValue
            return;
    L20188c:
        r[5].ud[0] = 4;
        goto L2018b8;
    L201898:
        r[4].ud[0] = sx(r[5].uw[0] - 0x3);
        r[3].ud[0] = 1;
        r[3].ud[0] = sx(r[3].uw[0] << (r[4].uw[0] & 31));
        r[3].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[3].ud[0] == 0)
            goto L2018b4;
        r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
    L2018b4:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L2018b8:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ea90));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x201898))
                return;
            goto L201898;
        }
        r[3].ud[0] = sx(r[17].uw[0] + 0x4e);
        r[5].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] - 0x6);
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        goto L201ac4;
    L2018e4:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea8c));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L201978;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L20190c;
        goto L201980;
    L20190c:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = sx(word(call, 0x1d9ea90));
        r[5].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[19].ud[0] = sx(r[3].uw[0] + 0x154);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea9c));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
        if (r[5].ud[0] != 0)
            goto L20195c;
        call.ctx->pc = 0x201958; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L20195c:
        r[4].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[5].ud[0] = sx(r[3].uw[0] + 0x7e);
        goto L201980;
    L201978:
        r[19].ud[0] = 0x220;
        r[5].ud[0] = 0x110;
    L201980:
        r[3].ud[0] = sx(r[19].uw[0] + 0xc);
        word(call, call.sp() + 0xb0) = r[3].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] - 0x8);
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        r[3].ud[0] = 0x26;
        word(call, call.sp() + 0xbc) = r[3].uw[0];
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        goto L201ac4;
    L2019a4:
        r[1].ud[0] = 0x1da0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ebe9)));
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d9ebe8)));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L201a50;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L201a2c;
        if (r[4].ud[0] == 0)
            goto L2019dc;
        goto L201aac;
    L2019dc:
        r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L201a0c;
        r[19].ud[0] = 0x24;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + 0x114);
        r[3].ud[0] = 0xca;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        goto L201aac;
    L201a0c:
        r[19].ud[0] = 0x2a;
        r[3].ud[0] = sx(r[6].uw[0] - 0x2);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[5].ud[0] = sx(r[3].uw[0] + 0x148);
        r[3].ud[0] = 0xc4;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        goto L201aac;
    L201a2c:
        r[19].ud[0] = 0x2a;
        r[3].ud[0] = sx(r[6].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[5].ud[0] = sx(r[3].uw[0] + 0x112);
        r[3].ud[0] = 0xc4;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        goto L201aac;
    L201a50:
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L201a64;
        call.ctx->pc = 0x201a60; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L201a64:
        r[4].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[19].ud[0] = sx(r[3].uw[0] + 0x28);
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[5].ud[0] = sx(r[3].uw[0] + 0x112);
        r[3].ud[0] = 0x66;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
    L201aac:
        r[3].ud[0] = sx(r[19].uw[0] + 0x1c);
        word(call, call.sp() + 0xb0) = r[3].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] - 0x6);
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        r[3].ud[0] = 0x18;
        word(call, call.sp() + 0xbc) = r[3].uw[0];
    L201ac4:
        r[3].ud[0] = sx(gpWord(call, -0x6b2c));
        r[7].ud[0] = sx(r[3].uw[0] + 0x504);
        r[7].ud[0] = sx(r[7].uw[0] + 0x7ff8);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea72)));
        if (sd(r[3].ud[0]) > 0)
            goto L201aec;
        r[18].ud[0] = 0x40;
        goto L201b8c;
    L201aec:
        r[4].ud[0] = sx(gpWord(call, -0x6a8c));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x10)));
        r[4].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[4].ud[0] != 0)
            goto L201b14;
        r[19].ud[0] = sx(r[19].uw[0] + 0x12);
        r[5].ud[0] = sx(r[5].uw[0] + 0xe);
        r[18].ud[0] = 0x80;
        goto L201b8c;
    L201b14:
        r[4].ud[0] = 9;
        if (r[3].ud[0] != r[4].ud[0])
            goto L201b48;
        r[4].ud[0] = sx(gpWord(call, -0x6aec));
        r[6].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea90));
        r[4].ud[0] = sx(r[4].uw[0] << 5);
        r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x28)));
        r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L201b74;
    L201b48:
        r[4].ud[0] = 0xa;
        if (r[3].ud[0] != r[4].ud[0])
            goto L201b88;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1d9ea90));
        r[4].ud[0] = sx(r[4].uw[0] << 5);
        r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        r[4].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[4].ud[0] != 0)
            goto L201b88;
    L201b74:
        r[19].ud[0] = sx(r[19].uw[0] + 0xa);
        r[5].ud[0] = sx(r[5].uw[0] + 0x18);
        r[18].ud[0] = 0x60;
        goto L201b8c;
    L201b88:
        r[18].ud[0] = 0x40;
    L201b8c:
        f[0] = r[19].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[1] = word(call, 0x1d90460);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[4].ud[0] = 0x40800000;
        f[2] = r[4].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90460) = f[0];
        f[0] = r[5].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[1] = word(call, 0x1d90464);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90464) = f[0];
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ea7c)));
        r[4].ud[0] = 0xe;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c78;
        r[4].ud[0] = 0xb;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c78;
        r[4].ud[0] = 0xa;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        r[4].ud[0] = 9;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        r[4].ud[0] = 8;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        r[4].ud[0] = 7;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        r[4].ud[0] = 4;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        r[4].ud[0] = 2;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        r[4].ud[0] = 1;
        if (r[5].ud[0] == r[4].ud[0])
            goto L201c64;
        goto L201cbc;
    L201c64:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[3].uw[0];
        goto L201df4;
    L201c78:
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da22dc));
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
        if (r[3].ud[0] != 0)
            goto L201ccc;
        r[16] = r[4];
    L201ccc:
        r[2].ud[0] = 0xd;
        if (r[5].ud[0] != r[2].ud[0])
            goto L201d78;
        r[4].ud[0] = 0x190;
        r[5].ud[0] = 0xbe;
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x1f3fe0, 0x201cec)) // DrawDngYesNoDialog
            return;
    L201cec:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293460;
        r[4].ud[0] = sx(call.sp() + 0x1f0);
        r[3].ud[0] = dword(call, r[2].uw[0]);
        f[0] = word(call, 0x293468);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x29346c)));
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[2].uw[0];
        r[2].ud[0] = sx(gpWord(call, -0x77e4));
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x1f0)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x190);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0b90) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x1f1)));
        r[2].ud[0] = sx(r[2].uw[0] + 0xbe);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0b94) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da22dc));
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
    L201d78:
        f[0] = word(call, call.sp() + 0xb0);
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, call.sp() + 0xb4);
        f[13] = bozo::ps2f::fromInt(f[0]);
        r[4].ud[0] = sx(word(call, call.sp() + 0xb8));
        r[5].ud[0] = sx(word(call, call.sp() + 0xbc));
        r[6] = r[16];
        r[7].ud[0] = sx(gpWord(call, -0x6960));
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x217b00, 0x201da4)) // DrawMenuWaku
            return;
    L201da4:
        r[17].ud[0] = 1;
        r[2].ud[0] = sd(r[18].ud[0]) < 128 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L201db8;
        r[17] = {};
    L201db8:
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90460);
        if (call.callGuest(8, 0x1110b0, 0x201dc8)) // fptosi
            return;
    L201dc8:
        r[16] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90464);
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
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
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
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x1f931c)) // GetWeaponData
            return;
    L1f931c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
            goto L1f9540;
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6] = {};
        if (call.callGuest(8, 0x225b60, 0x1f933c)) // WeaponAllValueSet
            return;
    L1f933c:
        r[2].ud[0] = 0x110;
        word(call, call.sp() + 0x1b0) = r[2].uw[0];
        r[2].ud[0] = 0xcc;
        r[22].ud[0] = sx(call.sp() + 0x1b4);
        word(call, r[22].uw[0]) = r[2].uw[0];
        r[4].ud[0] = 0x10;
        r[23].ud[0] = sx(call.sp() + 0x1b8);
        word(call, r[23].uw[0]) = r[4].uw[0];
        r[30].ud[0] = sx(call.sp() + 0x1bc);
        word(call, r[30].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(word(call, r[30].uw[0]));
        r[2].ud[0] = sx(word(call, r[23].uw[0]));
        word(call, call.sp() + 0x1c0) = r[21].uw[0];
        r[17].ud[0] = sx(call.sp() + 0x1c4);
        word(call, r[17].uw[0]) = r[20].uw[0];
        word(call, call.sp() + 0x1c8) = r[2].uw[0];
        word(call, call.sp() + 0x1cc) = r[3].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293040;
        r[3].ud[0] = sx(call.sp() + 0x1d0);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0] + 0x16)));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f93ec;
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0xe0;
        word(call, call.sp() + 0x210) = r[2].uw[0];
        word(call, call.sp() + 0x214) = r[3].uw[0];
        r[3].ud[0] = 0x20;
        word(call, call.sp() + 0x218) = r[3].uw[0];
        word(call, call.sp() + 0x21c) = r[4].uw[0];
        word(call, call.sp() + 0x200) = r[21].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] - 0x10);
        word(call, call.sp() + 0x204) = r[2].uw[0];
        word(call, call.sp() + 0x208) = r[3].uw[0];
        word(call, call.sp() + 0x20c) = r[4].uw[0];
        r[4].ud[0] = sx(w.charaFaceTexture);
        r[5].ud[0] = sx(call.sp() + 0x200);
        r[6].ud[0] = sx(call.sp() + 0x210);
        r[7] = r[18];
        if (call.callGuest(8, 0x22cf20, 0x1f93ec)) // DrawMenu2DSprite
            return;
    L1f93ec:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293050;
        r[3].ud[0] = sx(call.sp() + 0x1e0);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xb4)));
        word(call, call.sp() + 0x1e0) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xb6)));
        word(call, call.sp() + 0x1e4) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xb8)));
        word(call, call.sp() + 0x1e8) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xba)));
        word(call, call.sp() + 0x1ec) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x20cdd0, 0x1f942c)) // GetNowWeaponRate
            return;
    L1f942c:
        f[20] = f[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293060;
        r[3].ud[0] = sx(call.sp() + 0x1f0);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x44)));
        word(call, call.sp() + 0x1f0) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x46)));
        word(call, call.sp() + 0x1fc) = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x1f0);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1f9468)) // fptosi
            return;
    L1f9468:
        word(call, call.sp() + 0x1f0) = r[2].uw[0];
        r[16].ud[0] = sx(call.sp() + 0x1fc);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1f9484)) // fptosi
            return;
    L1f9484:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[16] = {};
        goto L1f9534;
    L1f9494:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x1f0));
        r[19].ud[0] = sx(r[2].uw[0] + 0x1e0);
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
            goto L1f94b8;
        word(call, r[19].uw[0]) = r[3].uw[0];
    L1f94b8:
        r[4].ud[0] = sx(gpWord(call, -0x6ad4));
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[6].ud[0] = sx(call.sp() + 0x1b0);
        r[7] = r[18];
        if (call.callGuest(8, 0x22cf20, 0x1f94d0)) // DrawMenu2DSprite
            return;
    L1f94d0:
        r[3].ud[0] = sx(word(call, call.sp() + 0x1c0));
        r[2].ud[0] = sx(word(call, r[23].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(word(call, call.sp() + 0x1d8));
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] - 0x2);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[6].ud[0] = sx(r[2].uw[0] + 0x2);
        r[4].ud[0] = sx(word(call, r[19].uw[0]));
        r[7].ud[0] = sx(gpWord(call, -0x6ad4));
        r[8].ud[0] = sx(call.sp() + 0x1d0);
        r[9].ud[0] = 1;
        r[10] = r[18];
        if (call.callGuest(8, 0x217dc0, 0x1f9514)) // DrawMenuNumber
            return;
    L1f9514:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[4].ud[0] = sx(word(call, r[30].uw[0]));
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[22].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[22].uw[0]) = r[3].uw[0];
    L1f9534:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f9494))
                return;
            goto L1f9494;
        }
    L1f9540:
        f[20] = word(call, call.sp());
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
        r[4].ud[0] = sx(gpWord(call, -0x6b20));
        if (call.callGuest(8, 0x22d0e0, 0x200804)) // MenuTextureReload
            return;
    L200804:
        r[3].ud[0] = sx(call.sp() + 0xc0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7770));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[17] = {};
        goto L20094c;
    L20081c:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0xc0));
        r[4].ud[0] = r[18].ud[0] << 48;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
        r[5].ud[0] = sx(gpWord(call, -0x6aa0));
        if (call.callGuest(8, 0x232130, 0x20083c)) // GetNowItemNum
            return;
    L20083c:
        r[22] = r[2];
        r[4].ud[0] = r[18].ud[0] << 48;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
        r[5].ud[0] = sx(call.sp() + 0xc8);
        r[6].ud[0] = sx(call.sp() + 0xcc);
        if (call.callGuest(8, 0x22dd90, 0x200858)) // RetCTex
            return;
    L200858:
        r[4].ud[0] = sx(word(call, call.sp() + 0xcc));
        r[3].ud[0] = sx(word(call, call.sp() + 0xc8));
        word(call, call.sp() + 0x90) = r[3].uw[0];
        word(call, call.sp() + 0x94) = r[4].uw[0];
        r[4].ud[0] = 0x20;
        word(call, call.sp() + 0x98) = r[4].uw[0];
        word(call, call.sp() + 0x9c) = r[4].uw[0];
        r[3].ud[0] = sx(r[21].uw[0] + 0x10);
        word(call, call.sp() + 0x80) = r[3].uw[0];
        word(call, call.sp() + 0x84) = r[16].uw[0];
        word(call, call.sp() + 0x88) = r[4].uw[0];
        word(call, call.sp() + 0x8c) = r[4].uw[0];
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x2008a0)) // DrawMenu2DSprite
            return;
    L2008a0:
        r[2].ud[0] = 0x60;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = 0x58;
        word(call, call.sp() + 0xb4) = r[2].uw[0];
        r[3].ud[0] = 0x10;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        word(call, call.sp() + 0xbc) = r[3].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x9a);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] + 0x8);
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        word(call, call.sp() + 0xa8) = r[3].uw[0];
        word(call, call.sp() + 0xac) = r[3].uw[0];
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
        if (r[2].ud[0] != 0)
            goto L200904;
        call.ctx->pc = 0x200900; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L200904:
        r[2].ud[0] = call.ctx->lo;
        if (sd(r[2].ud[0]) <= 0)
            goto L200920;
        r[1].ud[0] = 0x290000;
        r[2].ud[0] = sx(word(call, 0x292b28));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[5].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
    L200920:
        r[6].ud[0] = sx(r[16].uw[0] + 0x8);
        r[4] = r[22];
        r[7].ud[0] = sx(gpWord(call, -0x6960));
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20081c))
                return;
            goto L20081c;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da525c));
        if (call.callGuest(8, 0x22d0e0, 0x200968)) // MenuTextureReload
            return;
    L200968:
        r[4].ud[0] = sx(r[21].uw[0] + 0x36);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5260) = r[4].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0xc);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5264) = r[2].uw[0];
        r[3].ud[0] = sx(r[21].uw[0] + 0x4a);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5268) = r[3].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x1c);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da526c) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5270) = r[4].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x2e);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5274) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5278) = r[3].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x3e);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da527c) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3ba8) = 0;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1da51cc));
        r[5].ud[0] = 0x1a7;
        if (r[2].ud[0] == r[5].ud[0])
            goto L2009ec;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x150550, 0x2009ec)) // ClsMes::MakeMesWin
            return;
    L2009ec:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da51e4) = r[19].uw[0];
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
        word(call, call.sp() + 0x50) = r[4].uw[0];
        r[17].ud[0] = sx(call.sp() + 0x54);
        word(call, r[17].uw[0]) = r[5].uw[0];
        r[4].ud[0] = 0x60;
        word(call, call.sp() + 0x58) = r[4].uw[0];
        r[3].ud[0] = 0x20;
        word(call, call.sp() + 0x5c) = r[3].uw[0];
        word(call, call.sp() + 0x60) = 0;
        r[18].ud[0] = sx(call.sp() + 0x64);
        word(call, r[18].uw[0]) = 0;
        word(call, call.sp() + 0x68) = r[4].uw[0];
        word(call, call.sp() + 0x6c) = r[3].uw[0];
        r[16] = {};
        goto L1f406c;
    L1f4038:
        r[4].ud[0] = sx(w.btStatus2Texture);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f4050)) // DrawMenu2DSprite
            return;
    L1f4050:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1c);
        word(call, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + 0x20);
        word(call, r[18].uw[0]) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1f406c:
        r[3].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f4038))
                return;
            goto L1f4038;
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1f3fe0, 0x1f4050, 0x1f4038);
}
