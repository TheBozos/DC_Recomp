// The town editor's menus: which one opens (EdInitMenu's kind), the shop and the character naming them
// (EdSetShopNo, EdSetNameRegChara), EdInitModeFinish, which waits out four frames and then opens the menu of that
// kind (the edit menu, a battle menu, a shop, the event item selects, the naming, the move menu, the fishing
// exchange or record), and EdMenuMode, which runs a frame of it. The kind, the shop, the character and the frame
// count left guest RAM for the native world (world.h: edMenu...).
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

    // void EdSetNameRegChara(int chara).
    DC_FUNCTION(0x172cb0, "EdSetNameRegChara__Fi", void, EdSetNameRegChara, (int chara2))
    {
        world().edMenuNameChara = chara2;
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
    DC_FUNCTION(0x172d30, "EdInitModeFinish__FP7CCameraP8CTexture", int, EdInitModeFinish, (Pointer<CCamera> camera2, Pointer<CTexture> texture))
    {
        Frame<0x30> frame;
        Pointer<int> params(frame + 0x10);
        World &w = world();
        bool kind = false;
        int edMenuFrames = w.edMenuFrames + 1;
        w.edMenuFrames = edMenuFrames;
        if (edMenuFrames >= 4)
            w.edMenuFrames = 4;
        if (w.edMenuFrames < 4)
            return 0;
        if (texture)
            EdSaveFrameImage(texture);
        CGamePad_MenuModeOn(GamePad, 120);
        setAll(params, {16, 17, 18, 25, 32});
        int edMenuKind = w.edMenuKind;
        if (uint32_t(edMenuKind) < 11)
        {
            jumpTable();
            Pointer<CDngStatusData> dngStatus;
            switch (edMenuKind)
            {
            case 1:
                EditMenuInit(params, !w.editMenuStatus.mode);
                return 6;
            case 2:
                BattleMenuInit(params, 1);
                break;
            case 3:
            case 4:
                ShopNoInput(params, w.edMenuShop, 1);
                break;
            case 5:
                dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
                // InitEventItemSelect(16, 0x1D19A00, the pack + 0x4360, 180, 210, 1, 0 or 1).
                InitEventItemSelect(16, use_item_list, AddressOf(dngStatus, packSize), 180, 210, 1, kind);
                break;
            case 6:
                InitNameRegist(w.edMenuNameChara, 16, 0);
                break;
            case 7:
                InitMenuMove(5, 16, w.readBuffer);
                break;
            case 8:
                InitFishingExchange(0, params, 0);
                break;
            case 9:
                dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
                kind = true;
                // InitEventItemSelect(16, 0x1D19A00, the pack + 0x4360, 180, 210, 1, 0 or 1).
                InitEventItemSelect(16, use_item_list, AddressOf(dngStatus, packSize), 180, 210, 1, kind);
                break;
            default:
                InitFishRecordView(0, params, 0);
                break;
            }
        }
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
            int battleMenuCursor = !BattleMenuCursor();
            BattleMenuDraw();
            if (!battleMenuCursor)
                return battleMenuCursor;
            EdClearItemOverFlag();
            return battleMenuCursor;
        }
        case 3:
        case 4:
            commonShopLoop = CommonShopLoop();
            break;
        case 5:
        case 9:
            commonShopLoop = EventItemSelectLoop(use_item);
            break;
        case 6:
        {
            int nameEnterKey = NameEnterKey();
            NameEnterDraw();
            return nameEnterKey;
        }
        case 7:
        {
            int menuMoveKey = !MenuMoveKey();
            DrawMenuMove();
            return menuMoveKey;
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
    DC_FUNCTION(0x172ac0, "EnterPartsEffect__FP9CMapPartsP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFOi", void, EnterPartsEffect, (Pointer<CMapParts> mapParts, int editPartFunction, Pointer<EditEffectInfo> editEffectInfo, int effectCount))
    {
        Pointer<EditEffectInfo> effects = editEffectInfo;
        for (int i = 1; turn(effectCount >= i); i++, effects++)
        {
            if (i == effectCount)
                return;
            if (effects->kind <= 0)
                break;
        }
        if (!InitEditEffect2(mapParts->frames[0], editPartFunction, effects))
            return;
        for (int effect = 0; turn(effect < 24); effect++)
        {
            if (!mapParts->effectUsed[effect])
            {
                mapParts->effectUsed[effect] = 1;
                mapParts->effects[effect] = effects;
                return;
            }
        }
    }

    // ConvertItemNo(int): it calls TransWepNo.
    DC_FUNCTION(0x172b90, "ConvertItemNo__Fi", int, ConvertItemNo, (int side))
    {
        return TransWepNo(side);
    }

    // InvertItemNo(int): it calls TransWepNoNewToOld.
    DC_FUNCTION(0x172bb0, "InvertItemNo__Fi", int, InvertItemNo, (int weaponId))
    {
        return TransWepNoNewToOld(weaponId);
    }

    // EdUseItemInit(): a leaf (no calls).
    DC_FUNCTION(0x172bd0, "EdUseItemInit__Fv", void, EdUseItemInit, ())
    {
        useItemList().items[0] = 100;
        useItemList().items[1] = -1;
        *use_item = -1;
    }

    // EdSetUseItem(int *): it calls ConvertItemNo.
    DC_FUNCTION(0x172c00, "EdSetUseItem__FPi", void, EdSetUseItem, (Pointer<int> itemNos))
    {
        for (int item = 0; turn(item < 32); item++)
        {
            use_item_list->items[item] = ConvertItemNo(itemNos[item]);
            if (use_item_list->items[item] < 0)
                return;
        }
    }

    // EdGetUseItem(): it calls InvertItemNo.
    DC_FUNCTION(0x172c80, "EdGetUseItem__Fv", int, EdGetUseItem, ())
    {
        return InvertItemNo(*use_item);
    }

    // EdExitMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MGFlipWaitVSync.
    DC_FUNCTION(0x172f30, "EdExitMenu__Fv", void, EdExitMenu, ())
    {
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
        MGFlipWaitVSync(0);
    }
}
