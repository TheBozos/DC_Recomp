// The town editor's menus: which one opens (EdInitMenu's kind), the shop and the character naming them
// (EdSetShopNo, EdSetNameRegChara), EdInitModeFinish, which waits out four frames and then opens the menu of that
// kind (the edit menu, a battle menu, a shop, the event item selects, the naming, the move menu, the fishing
// exchange or record), and EdMenuMode, which runs a frame of it. The kind, the shop, the character and the frame
// count left guest RAM for the native world (world.h: edMenu...).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void EdSetNameRegChara(int chara).
    DC_FUNCTION(0x172cb0, "EdSetNameRegChara__Fi", void, EdSetNameRegChara, (int chara))
    {
        world().edMenuNameChara = chara;
    }

    // void EdSetShopNo(int shop).
    DC_FUNCTION(0x172cc0, "EdSetShopNo__Fi", void, EdSetShopNo, (int shop))
    {
        world().edMenuShop = shop;
    }

    // int EdInitMenu(int kind): the kind kept and the frame count cleared; none (0 or less) gives 0. Else a frame
    // flipped, then 0x1735E0, 0x1600D0 and 0x1F3FC0(0) run, and 1.
    DC_FUNCTION(0x172cd0, "EdInitMenu__Fi", int, EdInitMenu, (int kind))
    {
        World &w = world();
        w.edMenuKind = kind;
        w.edMenuFrames = 0;
        if (kind <= 0)
            return 0;
        MGFlipWaitVSync(1);
        EdClearSystemMes();
        ClearSystemMes();
        SetInteriorOutFlag(0);
        return 1;
    }

    // int EdInitModeFinish(CCamera *camera, CTexture *texture): 0 for the first three frames (the count held at 4
    // after). Then the texture (if any) given to 0x173E00, the pad's menu mode on (120), the 20 bytes at 0x266F70
    // copied to sp + 0x10, and the menu of the kind (0x29A2B0's 11 entries) opened: the edit menu (6 when it ends
    // there), else 8.
    DC_FUNCTION(0x172d30, "EdInitModeFinish__FP7CCameraP8CTexture", int, EdInitModeFinish, (int camera, int texture))
    {
        Frame<0x30> frame;
        World &w = world();
        bool c;
        int n, n2, edMenuKind, dngStatus;
        Float f;
        c = false;
        n = w.edMenuFrames + 1;
        w.edMenuFrames = n;
        if (n >= 4)
            w.edMenuFrames = 4;
        if (int(w.edMenuFrames) < 4)
            return 0;
        if (texture)
            EdSaveFrameImage(texture);
        CGamePad_MenuModeOn(0x1cbc540, 120);
        n2 = frame + 0x10;
        f = asFloat(*Pointer<uint32_t>(0x266f80));
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x266f70);
        *Pointer<uint32_t>(n2 + 16) = f.bits;
        edMenuKind = w.edMenuKind;
        if (uint32_t(edMenuKind) < 11)
        {
            jumpTable();
            switch (edMenuKind)
            {
            case 1:
                EditMenuInit(frame + 0x10, uint32_t(w.editMenuStatus.mode) < 1);
                return 6;
            case 2:
                BattleMenuInit(n2, 1);
                goto L1;
            case 3:
            case 4:
                ShopNoInput(frame + 0x10, w.edMenuShop, 1);
                goto L1;
            case 5:
                dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
                break;
            case 6:
                InitNameRegist(w.edMenuNameChara, 16, 0);
                goto L1;
            case 7:
                InitMenuMove(5, 16, w.readBuffer);
                goto L1;
            case 8:
                InitFishingExchange(0, n2, 0);
                goto L1;
            case 9:
                dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
                c = true;
                break;
            default:
                InitFishRecordView(0, n2, 0);
                goto L1;
            }
            // InitEventItemSelect(16, 0x1D19A00, the pack + 0x4360, 180, 210, 1, 0 or 1).
            InitEventItemSelect(16, 0x1d19a00, dngStatus + 17248, 180, 210, 1, c);
        }
    L1:
        return 8;
    }
    // bool EdMenuMode(): a frame of the open menu (the kind's, 0x29A2E0's 11 entries): the battle menu's cursor and
    // draw (its item-over flag cleared when it ends), the shop, the event item select (its result to gp - 0x7090),
    // the naming's keys and draw, the move menu's keys and draw, the fishing exchange or record. True when it ends.
    DC_FUNCTION(0x172f80, "EdMenuMode__Fv", int, EdMenuMode, ())
    {
        int edMenuKind = world().edMenuKind;
        if (uint32_t(edMenuKind) >= 11)
            return 0;
        jumpTable();
        int commonShopLoop;
        switch (edMenuKind)
        {
        case 2:
        {
            int n = (BattleMenuCursor() != 0 ^ 1) & 255;
            BattleMenuDraw();
            if (!n)
                return n;
            EdClearItemOverFlag();
            return n;
        }
        case 3:
        case 4:
            commonShopLoop = CommonShopLoop();
            break;
        case 5:
        case 9:
            commonShopLoop = EventItemSelectLoop(0x2a2760);
            break;
        case 6:
        {
            int nameEnterKey = NameEnterKey();
            NameEnterDraw();
            return nameEnterKey;
        }
        case 7:
        {
            int n2 = (MenuMoveKey() != 0 ^ 1) & 255;
            DrawMenuMove();
            return n2;
        }
        case 8:
            commonShopLoop = FishingExchangeLoop();
            break;
        default:
            commonShopLoop = FishRecordViewLoop();
            break;
        }
        return commonShopLoop;
    }

    // EnterPartsEffect(CMapParts *, EPARTS_FUNC_DATA *, EDIT_EFFECT_INFO *, int): it calls InitEditEffect.
    DC_FUNCTION(0x172ac0, "EnterPartsEffect__FP9CMapPartsP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFOi", void, EnterPartsEffect, (Pointer<CMapParts> a0, int a1, int a2, int a3))
    {
        Pointer<EditEffectInfo> editEffectInfo(a2);
        int i = 1;
        while (turn(a3 >= i))
        {
            if (i == a3)
                return;
            if (int(editEffectInfo->kind) <= 0)
                break;
            i++;
            editEffectInfo = Pointer<EditEffectInfo>(editEffectInfo.address + 112);
        }
        if (!InitEditEffect2(a0->frames[0], a1, editEffectInfo))
            return;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 24)
                return;
            loopTurned();
            Pointer<CMapParts> mapParts((i2 << 2) + a0.address);
            int n = mapParts.address + 472;
            if (!mapParts->effectUsed[0])
            {
                Element(CMapParts, effectUsed, uint32_t(n)) = 1;
                mapParts->effects[0] = editEffectInfo.address;
                return;
            }
            i2++;
        }
    }

    // ConvertItemNo(int): it calls TransWepNo.
    DC_FUNCTION(0x172b90, "ConvertItemNo__Fi", int, ConvertItemNo, (int a0))
    {
        return TransWepNo(a0);
    }

    // InvertItemNo(int): it calls TransWepNoNewToOld.
    DC_FUNCTION(0x172bb0, "InvertItemNo__Fi", int, InvertItemNo, (int a0))
    {
        return TransWepNoNewToOld(a0);
    }

    // EdUseItemInit(): a leaf (no calls).
    DC_FUNCTION(0x172bd0, "EdUseItemInit__Fv", void, EdUseItemInit, ())
    {
        useItemList().items[0] = 100;
        useItemList().items[1] = -1;
        *Pointer<uint32_t>(0x2a2760) = -1;
    }

    // EdSetUseItem(int *): it calls ConvertItemNo.
    DC_FUNCTION(0x172c00, "EdSetUseItem__FPi", void, EdSetUseItem, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int n = i << 2;
            int convertItemNo = ConvertItemNo(*Pointer<uint32_t>(a0 + n));
            Pointer<UseItemList> useItemList2(n + 0x1d19a00);
            useItemList2->items[0] = convertItemNo;
            if (int(useItemList2->items[0]) < 0)
                return;
            i++;
        }
    }

    // EdGetUseItem(): it calls InvertItemNo.
    DC_FUNCTION(0x172c80, "EdGetUseItem__Fv", int, EdGetUseItem, ())
    {
        return InvertItemNo(*Pointer<uint32_t>(0x2a2760));
    }

    // EdExitMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MGFlipWaitVSync.
    DC_FUNCTION(0x172f30, "EdExitMenu__Fv", void, EdExitMenu, ())
    {
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
        MGFlipWaitVSync(0);
    }
}
