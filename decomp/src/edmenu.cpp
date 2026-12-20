// The town editor's menus: which one opens (EdInitMenu's kind), the shop and the character naming them
// (EdSetShopNo, EdSetNameRegChara), EdInitModeFinish, which waits out four frames and then opens the menu of that
// kind (the edit menu, a battle menu, a shop, the event item selects, the naming, the move menu, the fishing
// exchange or record), and EdMenuMode, which runs a frame of it. The kind, the shop, the character and the frame
// count left guest RAM for the native world (world.h: edMenu...).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void EdSetNameRegChara(int chara).
    DC_ROUTINE(0x172cb0, "EdSetNameRegChara__Fi", leaf, none)
    {
        world().edMenuNameChara = call.ctx->r[4].uw[0];
    }

    // void EdSetShopNo(int shop).
    DC_ROUTINE(0x172cc0, "EdSetShopNo__Fi", leaf, none)
    {
        world().edMenuShop = call.ctx->r[4].uw[0];
    }

    // int EdInitMenu(int kind): the kind kept and the frame count cleared; none (0 or less) gives 0. Else a frame
    // flipped, then 0x1735E0, 0x1600D0 and 0x1F3FC0(0) run, and 1.
    DC_ROUTINE(0x172cd0, "EdInitMenu__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172d00: goto flipped;
        case 0x172d08: goto second;
        case 0x172d10: goto third;
        case 0x172d1c: goto done;
        default: break;
        }
        call.open(0x10, saves);
        world().edMenuKind = r[4].uw[0];
        world().edMenuFrames = 0;
        if (sd(r[4].ud[0]) <= 0)
        {
            r[2] = {};
            goto out;
        }
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x12d6d0, 0x172d00)) // MGFlipWaitVSync
            return;
    flipped:
        if (call.callGuest(8, 0x1735e0, 0x172d08))
            return;
    second:
        if (call.callGuest(8, 0x1600d0, 0x172d10))
            return;
    third:
        r[4] = {};
        if (call.callGuest(8, 0x1f3fc0, 0x172d1c))
            return;
    done:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172cd0, 0x172d00, 0x172d08, 0x172d10, 0x172d1c);

    // int EdInitModeFinish(CCamera *camera, CTexture *texture): 0 for the first three frames (the count held at 4
    // after). Then the texture (if any) given to 0x173E00, the pad's menu mode on (120), the 20 bytes at 0x266F70
    // copied to sp + 0x10, and the menu of the kind (0x29A2B0's 11 entries) opened: the edit menu (6 when it ends
    // there), else 8.
    DC_ROUTINE(0x172d30, "EdInitModeFinish__FP7CCameraP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        bool second = false; // the second event item select
        switch (call.from)
        {
        case 0x172d8c: goto textured;
        case 0x172da0: goto padded;
        case 0x172de8: goto edit;
        case 0x172e04: goto edited;
        case 0x172e10: goto battle;
        case 0x172e28: goto shop;
        case 0x172e44: goto event;
        case 0x172e50: goto eventItems;
        case 0x172e80: goto event2;
        case 0x172e8c: goto event2Items;
        case 0x172ebc: goto naming;
        case 0x172ed8: goto move;
        case 0x172ef4: goto exchange;
        case 0x172f0c: goto record;
        case 0x172e20: case 0x172e3c: case 0x172e78: case 0x172eb4: case 0x172ed0: case 0x172eec: case 0x172f04:
        case 0x172f1c:
            goto opened;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(w.edMenuFrames + 1);
        w.edMenuFrames = r[2].uw[0];
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 4;
            w.edMenuFrames = 4;
        }
        r[2].ud[0] = sx(w.edMenuFrames);
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
            goto out;
        }
        if (r[5].ud[0] != 0)
        {
            r[4] = r[5];
            if (call.callGuest(8, 0x173e00, 0x172d8c))
                return;
        }
    textured:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x172da0)) // CGamePad::MenuModeOn
            return;
    padded:
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = sx(0x266f70);
        r[5].ud[0] = sx(call.sp() + 0x10);
        for (uint32_t i = 0; i < 4; ++i)
            r[3].uw[i] = word(call, r[2].uw[0] + i * 4);
        f[2] = word(call, r[2].uw[0] + 0x10);
        for (uint32_t i = 0; i < 4; ++i)
            word(call, r[5].uw[0] + i * 4) = r[3].uw[i];
        word(call, r[5].uw[0] + 0x10) = f[2];
        r[4].ud[0] = sx(w.edMenuKind);
        r[1].ud[0] = r[4].ud[0] < 0xb ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = sx(0x29a2b0);
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x172de8: goto edit;
                case 0x172e10: goto battle;
                case 0x172e28: goto shop;
                case 0x172e44: goto event;
                case 0x172e80: goto event2;
                case 0x172ebc: goto naming;
                case 0x172ed8: goto move;
                case 0x172ef4: goto exchange;
                case 0x172f0c: goto record;
                default: goto opened; // the table is the ELF's own (.rodata): these and 0x172F1C
                }
            }
        edit:
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(world().editMenuStatus.mode);
            r[5].ud[0] = r[2].ud[0] ^ r[0].ud[0];
            r[5].ud[0] = r[5].ud[0] < 1 ? 1 : 0;
            r[4].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x210ab0, 0x172e04)) // EditMenuInit
                return;
        edited:
            r[2].ud[0] = 6;
            goto out;
        battle:
            r[4] = r[5];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x1f5cf0, 0x172e20)) // BattleMenuInit
                return;
            goto opened;
        shop:
            r[4].ud[0] = sx(call.sp() + 0x10);
            r[5].ud[0] = sx(w.edMenuShop);
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x1e6f40, 0x172e3c)) // ShopNoInput
                return;
            goto opened;
        event:
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x172e50))
                return;
        eventItems:
            goto items;
        event2:
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x172e8c))
                return;
        event2Items:
            second = true;
        items:
            // InitEventItemSelect(16, 0x1D19A00, the pack + 0x4360, 180, 210, 1, 0 or 1).
            r[4].ud[0] = 0x10;
            r[3].ud[0] = 0x1d20000;
            r[5].ud[0] = sx(0x1d19a00);
            r[6].ud[0] = sx(r[2].uw[0] + 0x4360);
            r[7].ud[0] = 0xb4;
            r[8].ud[0] = 0xd2;
            r[9].ud[0] = 1;
            r[10] = second ? r[9] : r[0];
            if (call.callGuest(8, 0x223c60, second ? 0x172eb4 : 0x172e78)) // InitEventItemSelect
                return;
            goto opened;
        naming:
            r[4].ud[0] = sx(w.edMenuNameChara);
            r[5].ud[0] = 0x10;
            r[6] = {};
            if (call.callGuest(8, 0x2384a0, 0x172ed0)) // InitNameRegist
                return;
            goto opened;
        move:
            r[6].ud[0] = sx(world().readBuffer);
            r[4].ud[0] = 5;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x207ef0, 0x172eec)) // InitMenuMove
                return;
            goto opened;
        exchange:
            r[4] = {};
            r[6] = {};
            if (call.callGuest(8, 0x1f1410, 0x172f04)) // InitFishingExchange
                return;
            goto opened;
        record:
            r[4] = {};
            r[6] = {};
            if (call.callGuest(8, 0x1f2e80, 0x172f1c)) // InitFishRecordView
                return;
        }
    opened:
        r[2].ud[0] = 8;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x172d30, 0x172d8c, 0x172da0, 0x172de8, 0x172e04, 0x172e10, 0x172e20, 0x172e28, 0x172e3c, 0x172e44,
               0x172e50, 0x172e78, 0x172e80, 0x172e8c, 0x172eb4, 0x172ebc, 0x172ed0, 0x172ed8, 0x172eec, 0x172ef4,
               0x172f04, 0x172f0c, 0x172f1c);
    // bool EdMenuMode(): a frame of the open menu (the kind's, 0x29A2E0's 11 entries): the battle menu's cursor and
    // draw (its item-over flag cleared when it ends), the shop, the event item select (its result to gp - 0x7090),
    // the naming's keys and draw, the move menu's keys and draw, the fishing exchange or record. True when it ends.
    DC_ROUTINE(0x172f80, "EdMenuMode__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        // A menu's result (v0 == 0) as the bool, as the original folds it (sltu, xori, andi).
        const auto ended = [&] {
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 1;
            r[16].ud[0] = r[2].ud[0] & 0xff;
        };
        switch (call.from)
        {
        case 0x172fbc: goto battle;
        case 0x172fc4: goto battleKeyed;
        case 0x172fd8: goto battleDrawn;
        case 0x172ff0: goto shop;
        case 0x172ff8: case 0x173010: case 0x173064: case 0x173078: goto result;
        case 0x173004: goto items;
        case 0x17301c: goto naming;
        case 0x173024: goto namingKeyed;
        case 0x173038: goto move;
        case 0x173040: goto moveKeyed;
        case 0x17305c: goto exchange;
        case 0x173070: goto record;
        case 0x17307c: case 0x172fe8: case 0x173030: case 0x173054: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[4].ud[0] = sx(world().edMenuKind);
        r[1].ud[0] = r[4].ud[0] < 0xb ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29a2e0);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            switch (target)
            {
            case 0x172fbc: goto battle;
            case 0x172ff0: goto shop;
            case 0x173004: goto items;
            case 0x17301c: goto naming;
            case 0x173038: goto move;
            case 0x17305c: goto exchange;
            case 0x173070: goto record;
            default: goto out; // the table is the ELF's own (.rodata): these and 0x17307C
            }
        }
    battle:
        if (call.callGuest(8, 0x1f6720, 0x172fc4)) // BattleMenuCursor
            return;
    battleKeyed:
        ended();
        if (call.callGuest(8, 0x1f61e0, 0x172fd8))
            return;
    battleDrawn:
        if (r[16].ud[0] == 0)
            goto out;
        if (call.callGuest(8, 0x173240, 0x172fe8)) // EdClearItemOverFlag
            return;
        goto out;
    shop:
        if (call.callGuest(8, 0x1e7020, 0x172ff8)) // CommonShopLoop
            return;
        goto result;
    items:
        r[4].ud[0] = sx(call.gpRelative(-0x7090));
        if (call.callGuest(8, 0x224140, 0x173010)) // EventItemSelectLoop
            return;
        goto result;
    naming:
        if (call.callGuest(8, 0x23a840, 0x173024)) // NameEnterKey
            return;
    namingKeyed:
        r[16] = r[2];
        if (call.callGuest(8, 0x239ba0, 0x173030)) // NameEnterDraw
            return;
        goto out;
    move:
        if (call.callGuest(8, 0x208490, 0x173040)) // MenuMoveKey
            return;
    moveKeyed:
        ended();
        if (call.callGuest(8, 0x208ff0, 0x173054)) // DrawMenuMove
            return;
        goto out;
    exchange:
        if (call.callGuest(8, 0x1f2db0, 0x173064)) // FishingExchangeLoop
            return;
        goto result;
    record:
        if (call.callGuest(8, 0x1f3d60, 0x173078)) // FishRecordViewLoop
            return;
    result:
        r[16] = r[2];
    out:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x172f80, 0x172fbc, 0x172fc4, 0x172fd8, 0x172fe8, 0x172ff0, 0x172ff8, 0x173004, 0x173010, 0x17301c,
               0x173024, 0x173030, 0x173038, 0x173040, 0x173054, 0x17305c, 0x173064, 0x173070, 0x173078, 0x17307c);

    // EnterPartsEffect(CMapParts *, EPARTS_FUNC_DATA *, EDIT_EFFECT_INFO *, int): it calls InitEditEffect.
    DC_ROUTINE(0x172ac0, "EnterPartsEffect__FP9CMapPartsP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFOi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x172ae4: goto L172ae4;
        case 0x172b1c: goto L172b1c;
        case 0x172b30: goto L172b30;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[4].ud[0] = 1;
        goto L172b00;
    L172ae4:
        if (r[4].ud[0] != r[7].ud[0])
        {
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
            if (sd(r[3].ud[0]) > 0)
            {
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                r[16].ud[0] = sx(r[16].uw[0] + 0x70);
            L172b00:
                r[1].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (call.checkpoint(32, 0x172ae4))
                        return;
                    goto L172ae4;
                }
            }
            r[4].ud[0] = sx(DC_FIELD(CMapParts, frame, call.ram, r[17].uw[0]));
            r[6] = r[16];
            if (call.callGuest(8, 0x1669d0, 0x172b1c)) // InitEditEffect
                return;
        L172b1c:
            if (r[2].ud[0] != 0)
            {
                r[5] = {};
                goto L172b60;
            L172b30:
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1d8);
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1d8));
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 1;
                    word(call, r[6].uw[0]) = r[3].uw[0];
                    word(call, r[4].uw[0] + 0x238) = r[16].uw[0];
                    goto L172b6c;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L172b60:
                r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x172b30))
                        return;
                    goto L172b30;
                }
            }
        }
    L172b6c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x172ac0, 0x172ae4, 0x172b1c, 0x172b30);

    // ConvertItemNo(int): it calls TransWepNo.
    DC_ROUTINE(0x172b90, "ConvertItemNo__Fi", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172ba0: goto L172ba0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x225600, 0x172ba0)) // TransWepNo
            return;
    L172ba0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172b90, 0x172ba0);

    // InvertItemNo(int): it calls TransWepNoNewToOld.
    DC_ROUTINE(0x172bb0, "InvertItemNo__Fi", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172bc0: goto L172bc0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x2256e0, 0x172bc0)) // TransWepNoNewToOld
            return;
    L172bc0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172bb0, 0x172bc0);

    // EdUseItemInit(): a leaf (no calls).
    DC_ROUTINE(0x172bd0, "EdUseItemInit__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x64;
        r[1].ud[0] = 0x1d20000;
        useItemList(call.ram).item0 = r[3].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1d20000;
        useItemList(call.ram).item1 = r[3].uw[0];
        gpWord(call, -0x7090) = r[3].uw[0];
        return;
    }

    // EdSetUseItem(int *): it calls ConvertItemNo.
    DC_ROUTINE(0x172c00, "EdSetUseItem__FPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x172c38: goto L172c38;
        case 0x172c24: goto L172c24;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[17] = {};
        goto L172c58;
    L172c24:
        r[18].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x172b90, 0x172c38)) // ConvertItemNo
            return;
    L172c38:
        r[3].ud[0] = 0x1d20000;
        r[3].ud[0] = 0x1d19a00;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L172c58:
            r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x172c24))
                    return;
                goto L172c24;
            }
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x172c00, 0x172c38, 0x172c24);

    // EdGetUseItem(): it calls InvertItemNo.
    DC_ROUTINE(0x172c80, "EdGetUseItem__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172c94: goto L172c94;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(gpWord(call, -0x7090));
        if (call.callGuest(8, 0x172bb0, 0x172c94)) // InvertItemNo
            return;
    L172c94:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172c80, 0x172c94);

    // EdExitMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MGFlipWaitVSync.
    DC_ROUTINE(0x172f30, "EdExitMenu__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172f48: goto L172f48;
        case 0x172f58: goto L172f58;
        case 0x172f64: goto L172f64;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x172f48)) // CGamePad::AutoRepeatOff
            return;
    L172f48:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x172f58)) // CGamePad::MenuModeOff
            return;
    L172f58:
        r[4] = {};
        if (call.callGuest(8, 0x12d6d0, 0x172f64)) // MGFlipWaitVSync
            return;
    L172f64:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172f30, 0x172f48, 0x172f58, 0x172f64);
}
