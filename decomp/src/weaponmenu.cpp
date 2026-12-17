// The weapon menu's attach mode: the keys that move between its three columns and hand the rest to the screen in front.
// A word it clears each frame left guest RAM for the native world (world.h: weaponMenuAttachClear); this routine is its
// only reader and writer. The menu's own state stays in guest RAM (0x1D9EA72: the screen, 0x1D9EBE8: the column,
// 0x1D9EBE9: the row). The menu's weapon models (EnterWeaponModel, WeaponModelBuildFunc): their build buffer is native
// (world.h: weaponModelBuildBuffer); the effect read buffer after them (gp - 0x6AE8) stays guest, WeaponSelectKey reads
// it, as does the menu's texture block (gp - 0x6B0C), which others read; the icons' texture is native (world.h:
// weaponIconTexture).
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
    // read buffer after it (gp - 0x6AE8: the build buffer + 0xEC010, MenuCalcBufAlignment).
    DC_ROUTINE(0x20d930, "WeaponModelBuildFunc__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                     {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                     {16, 0}};
        constexpr uint32_t kPrintf = 0x104698, kData = 0x20d3b0, kPath = 0x1b7250, kPack = 0x139890,
                           kReference = 0x20d470, kWeapons = 0x1d90410;
        constexpr int16_t kReadBuf = -0x6ae8;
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
        gpWord(call, kReadBuf) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, kReadBuf));
        if (call.callGuest(8, 0x22bc00, 0x20dcb0)) // MenuCalcBufAlignment
            return;
    aligned:
        gpWord(call, kReadBuf) = r[2].uw[0];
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
        r[5].ud[0] = sx(gpWord(call, kReadBuf));
        if (print(0x29e030, 0x20dd30)) // "WepMenuEffectReadBuf = %p\n"
            return;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x20d930, 0x20d970, 0x20d978, 0x20d9ac, 0x20d9bc, 0x20d9d4, 0x20d9e8, 0x20da28, 0x20da3c, 0x20da58,
               0x20da8c, 0x20da98, 0x20dab4, 0x20dae8, 0x20daf4, 0x20db20, 0x20db4c, 0x20db78, 0x20db90, 0x20db98,
               0x20dbb8, 0x20dbe4, 0x20dc08, 0x20dc28, 0x20dc68, 0x20dc7c, 0x20dcb0, 0x20dcc8, 0x20dcdc, 0x20dcf4,
               0x20dd1c, 0x20dd30);
}
