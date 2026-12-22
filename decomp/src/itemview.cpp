// The menus' turning item model (the item polygon view). InitItemPolygonView starts reading an item's model and
// textures (items 81..256: weapons and attachments; their paths from BtGetItemNamePath) into the buffer, read in the
// background. EnterItemPolygonView, once both are in: the menu's texture block (world.h: itemMenuTexBlock) replaced by
// the item's (0x294320's LOADTEXTURE_INFO2), the model loaded into the allocator at 0x1DA8D90 just past the textures
// (LoadMDSFile, its frame kept), its place, turn and scale (0x2942F0, 0x294300, 0x294310) set from 0x294350..
// LocalDrawItemPolygonView, while on, turns it by the right stick (1/32 of the stick a frame on each axis, kept within
// a turn), grows (key 0x10) or shrinks (0x80) it within 5, ends the view on key 0x20, and draws it (MGDraw);
// DrawItemPolygonView reloads the texture block and draws that as the menu's polygon pass. The model's frame, loaded
// flag and on flag left guest RAM for the native world (world.h: itemViewFrame, itemViewLoaded, itemViewOn). The debug
// item list (DebugItemGetKey, DrawItemDataView) is the view's other user.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kPad = 0x1cbc540, kPlace = 0x2942f0, kTurn = 0x294300, kScale = 0x294310;
    }

    // int InitItemPolygonView(int item, void *buffer): 0 when started (or no model for the item), 1 when a read
    // could not be queued. The model's path at sp + 0x20, the textures' at sp + 0x60.
    DC_FUNCTION(0x22ac30, "InitItemPolygonView__FiP1", int, InitItemPolygonView, (int item, int buffer2))
    {
        Frame<0xb0> frame;
        Pointer<FileSize> fileSize(frame + 0xac);
        World &w = world();
        if (item < 81 || item >= 257)
            return 0;
        BtGetItemNamePath(frame + 0x20, frame + 0x60, item);
        StartReadBG();
        w.itemViewLoaded = 0;
        int menuCalcBufAlignment = MenuCalcBufAlignment(buffer2);
        if (!LoadFileBG(frame + 0x20, menuCalcBufAlignment, fileSize))
            return 1;
        if (!LoadFileBG(frame + 0x60, MenuCalcBufAlignment(menuCalcBufAlignment + ((fileSize->size >> 4) << 4) + 16), fileSize))
            return 1;
        w.itemViewFrame = 0;
        return 0;
    }

    // bool EnterItemPolygonView(): true once the item's model is loaded and placed; false while the reads go on, the
    // view is on or already loaded, or a file is missing.
    DC_FUNCTION(0x22ad20, "EnterItemPolygonView__Fv", int, EnterItemPolygonView, ())
    {
        Frame<0x90> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x3c);
        World &w = world();
        if (ReadBGSync() || w.itemViewOn || w.itemViewLoaded)
            return 0;
        int i = 0x294320;
        int i2 = textureFileEntry.address;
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
        int itemMenuTexBlock = w.itemMenuTexBlock;
        textureFileEntry->slot = itemMenuTexBlock;
        textureFileEntry2->slot = itemMenuTexBlock;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(1));
        textureFileEntry2->name = readBGFile2->data;
        CTextureManager_DeleteTextureBlock(TexManager, w.itemMenuTexBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        if (!readBGFile || !readBGFile2)
            return 0;
        menuItemCashBuffer().base = readBGFile2->data + ((readBGFile2->size >> 4) << 4) + 16;
        menuItemCashBuffer().size = 24704;
        menuItemCashBuffer().used = 0;
        w.itemViewLoaded = 1;
        w.itemViewFrame = LoadMDSFile2(readBGFile->data, MenuItemCashBuffer, 0, 0, 0);
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x294350);
        Float f2 = asFloat(*Pointer<uint32_t>(0x294368));
        *Pointer<uint64_t>(frame + 0x70) = *Pointer<uint64_t>(0x294360);
        *Pointer<uint32_t>(frame + 0x70 + 8) = f2.bits;
        Float f3 = asFloat(*Pointer<uint32_t>(0x294378));
        *Pointer<uint64_t>(frame + 0x80) = *Pointer<uint64_t>(0x294370);
        *Pointer<uint32_t>(frame + 0x80 + 8) = f3.bits;
        memcpy(kPlace, frame + 0x60, 16);
        memcpy(kTurn, frame + 0x70, 16);
        memcpy(kScale, frame + 0x80, 16);
        return 1;
    }

    // void LocalDrawItemPolygonView(): MenuPolygonDraw's pass (see the file's comment).
    DC_FUNCTION(0x22af40, "LocalDrawItemPolygonView__Fv", void, LocalDrawItemPolygonView, ())
    {
        World &w = world();
        if (!w.itemViewLoaded)
            return;
        if (!w.itemViewFrame)
            return;
        if (!w.itemViewOn)
            return;
        Float rXf = CGamePad_GetRXf(GamePad);
        Float rYf = CGamePad_GetRYf(GamePad);
        itemViewTurn().x += rYf / 32.0f;
        itemViewTurn().y += rXf / 32.0f;
        for (int i = 0; turn(i < 3); i++)
        {
            Float f2 = asFloat(*(menudebugrot + i * 4).as<uint32_t>());
            if (f2 < -3.1415927f)
                *(menudebugrot + i * 4).as<uint32_t>() = (f2 + 6.2831855f).bits;
            Float f3 = asFloat(*(menudebugrot + i * 4).as<uint32_t>());
            if (f3 > 3.1415927f)
                *(menudebugrot + i * 4).as<uint32_t>() = (f3 - 6.2831855f).bits;
        }
        if (CGamePad_Down2(GamePad, 32))
            w.itemViewLoaded = 0;
        if (CGamePad_On2(GamePad, 16))
        {
            for (int i = 0; turn(i < 3); i++)
            {
                Float f2 = asFloat(menudebugrscale[i]);
                if (f2 <= 5.0f)
                    menudebugrscale[i] = (f2 + 0.1f).bits;
            }
        }
        if (CGamePad_On2(GamePad, 128))
        {
            for (int i = 0; turn(i < 3); i++)
            {
                Float f2 = asFloat(menudebugrscale[i]);
                if (0.1f < f2)
                    menudebugrscale[i] = (f2 - 0.1f).bits;
            }
        }
        CFrame_SetRotation(w.itemViewFrame, itemViewTurn().x, itemViewTurn().y, itemViewTurn().z);
        CFrame_SetScale(w.itemViewFrame, menudebugrscale);
        CFrame_SetPosition(w.itemViewFrame, menudebugpos);
        MGDraw(w.itemViewFrame);
    }

    // void DrawItemPolygonView(): the menu's texture block reloaded, then LocalDrawItemPolygonView as its polygon
    // pass at alpha 0x80.
    DC_FUNCTION(0x22b1b0, "DrawItemPolygonView__Fv", void, DrawItemPolygonView, ())
    {
        MenuTextureReload(world().itemMenuTexBlock);
        MenuPolygonDraw(128, 0x22af40);
    }

    // int DebugItemGetKey(): the debug item list's keys. The select (0x1DA8FC0, 320 items, 64 a page at 0x1DA8FC4)
    // moved by the pad (up 8, down 8, right 1, left 1, the pages by L1/R1 keys 5 and 10), kept within the list with a
    // sound on a move; key 0x100 switches the view (0x1DA8FC8) and starts reading the item's model; key 0x40 gives
    // the item (CDngStatusData::GetItem, 1..3 of it); key 0x20 leaves (-1, also in 0x1DA3A0C); held 0x40 gives every
    // weapon 0x101..0x178 with a kind other than 0 or 1. Returns 0, or -1 when leaving.
    DC_FUNCTION(0x22b240, "DebugItemGetKey__Fv", int, DebugItemGetKey, ())
    {
        World &w = world();
        int n = 0;
        int select2 = debugItemGet().select;
        int page = debugItemGet().page;
        if (CGamePad_Down(GamePad, 4096))
            debugItemGet().select -= 8;
        if (CGamePad_Down(GamePad, 16384))
            debugItemGet().select += 8;
        if (CGamePad_Down(GamePad, 8192))
            debugItemGet().select++;
        if (CGamePad_Down(GamePad, 32768))
            debugItemGet().select--;
        if (CGamePad_Down(GamePad, 256))
        {
            if (debugItemGet().view)
                debugItemGet().view = 0;
            else
                debugItemGet().view = 1;
            int convDebugSelectToExcelListNo = ConvDebugSelectToExcelListNo(debugItemGet().select);
            w.itemViewOn = InitItemPolygonView(convDebugSelectToExcelListNo, w.menuModelBuffer);
        }
        if (CGamePad_Down(GamePad, 5))
            debugItemGet().select -= 64;
        if (CGamePad_Down(GamePad, 10))
            debugItemGet().select += 64;
        int select3 = debugItemGet().select;
        if (select3 < 0)
            debugItemGet().select = select3 + 320;
        int select4 = debugItemGet().select;
        if (select4 >= 320)
            debugItemGet().select = select4 - 320;
        debugItemGet().page = debugItemGet().select >> 6;
        if (select2 != debugItemGet().select || page != debugItemGet().page)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 64))
        {
            ComMenuSePlay(1);
            int rand2 = rand();
            int convDebugSelectToExcelListNo = ConvDebugSelectToExcelListNo(debugItemGet().select);
            CDngStatusData_GetItem(w.menuUserStatus, convDebugSelectToExcelListNo, rand2 % 3 + 1);
        }
        if (CGamePad_Down(GamePad, 32))
        {
            n = -1;
            commonMenuMes2().mesId = -1;
            ComMenuSePlay(2);
        }
        if (!CGamePad_Down2(GamePad, 64))
            return n;
        int i = 257;
        for (;;)
        {
            if (i >= 377)
            {
                ComMenuSePlay(1);
                return n;
            }
            loopTurned();
            Pointer<WeaponData> weaponData(GetWeaponData(i));
            if (weaponData)
            {
                int statusFlags = weaponData->statusFlags;
                if (statusFlags && statusFlags != 1)
                    CDngStatusData_GetItem(w.menuUserStatus, i, 0);
            }
            i++;
        }
    }

    // void DrawItemDataView(int item): the debug item view. The menu's texture block reloaded (0x1F or 0xC by the
    // language, menuMode, else the item's number), 0x2943E0's 128-byte name copied to sp + 0x30; while the model
    // is not loaded, "-----ItemData View-----" and the item's lines (0x2943C0's formats) appended to the message
    // buffer at 0x1DA8DA0 (its length at +0x18); key 0x10 starts reading the select's model; the view entered
    // once it is in, and drawn. Items 0..80 draw nothing.
    DC_FUNCTION(0x22b7c0, "DrawItemDataView__Fi", void, DrawItemDataView, (int item))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = item;
        int menuMode = w.menuMode;
        if (menuMode == 1)
            item = 31;
        else if (!menuMode)
            item = 12;
        MenuTextureReload(item);
        int i = 0x2943e0;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        if (n >= 0 && n < 81)
            return;
        if (!w.itemViewLoaded)
        {
            int sprintf2 = sprintf(int(itemViewFont().textLen + 0x1da8dbc), int(0x29f100 /* "-----ItemData View-----\n" */), i2, i);
            itemViewFont().textLen += sprintf2;
            int sprintf3 = sprintf(int(itemViewFont().textLen + 0x1da8dbc), int(*ItemTemplete), n);
            itemViewFont().textLen += sprintf3;
            int sprintf4 = sprintf(int(itemViewFont().textLen + 0x1da8dbc), int(ItemTemplete[1]), int(frame + 0x30));
            itemViewFont().textLen += sprintf4;
            *Pointer<uint8_t>(frame + 0x30) = 0;
        }
        if (CGamePad_Down(GamePad, 16))
        {
            int convDebugSelectToExcelListNo = ConvDebugSelectToExcelListNo(debugItemGet().select);
            w.itemViewOn = InitItemPolygonView(convDebugSelectToExcelListNo, w.menuModelBuffer);
        }
        if (!w.itemViewOn)
            w.itemViewOn = EnterItemPolygonView();
        if (!w.itemViewOn)
            return;
        DrawItemPolygonView();
    }

    // void DebugItemGetDraw(): the debug item list's screen. Its tab (0x1DA8FC4) picks a texture (the item icons,
    // world.h: itemIconTexture, twice, then weaponIconTexture three times) and a v (0x2943A0's table); the tab's
    // texture reloaded (MenuTextureReload by its first half); the screen darkened (MGFillBox 0x460 x 0x280 at 0x60
    // alpha: a GS-era call the port runs natively) and the 256-wide strip drawn (128 high on tab 4, else 256) at (70,
    // 80); the item at the cursor (0x1DA8FC0, ConvDebugSelectToExcelListNo) shown with its data (while 0x1DA8FC8), the
    // cursor drawn (8 to a row, 32 apart from (46, 80)) and its description's message (+ 500) made when it changed.
    DC_FUNCTION(0x22b5b0, "DebugItemGetDraw__Fv", void, DebugItemGetDraw, ())
    {
        Frame<0xb0> frame;
        Pointer<DebugItemGetDrawFrame> debugItemGetDrawFrame(frame + 0x0);
        World &w = world();
        Float f2 = asFloat(*Pointer<uint32_t>(0x294390));
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x294380);
        *Pointer<uint32_t>(frame + 0x40 + 16) = f2.bits;
        int itemIconTexture = w.itemIconTexture;
        *Pointer<uint32_t>(frame + 0x40) = itemIconTexture;
        *Pointer<uint32_t>(frame + 0x44) = itemIconTexture;
        int weaponIconTexture = w.weaponIconTexture.address;
        *Pointer<uint32_t>(frame + 0x48) = weaponIconTexture;
        *Pointer<uint32_t>(frame + 0x4c) = weaponIconTexture;
        *Pointer<uint32_t>(frame + 0x50) = weaponIconTexture;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2943b0));
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x2943a0);
        *Pointer<uint32_t>(frame + 0x60 + 16) = f3.bits;
        int page = debugItemGet().page;
        Pointer<CTexture> pageTextures = debugItemGetDrawFrame->pageTextures[page];
        int pageOffsets = debugItemGetDrawFrame->pageOffsets[page];
        int n = 256;
        if (page == 4)
            n = 128;
        if (pageTextures)
            MenuTextureReload(pageTextures->group);
        *Pointer<uint32_t>(frame + 0x80) = 1120;
        *Pointer<uint32_t>(frame + 0x84) = 640;
        *Pointer<uint32_t>(frame + 0x88) = 4096;
        *Pointer<uint32_t>(frame + 0x8c) = 2048;
        MGFillBox(frame + 0x80, 0, 0, 0, 96);
        *Pointer<uint32_t>(frame + 0xa0) = 0;
        *Pointer<uint32_t>(frame + 0xa4) = pageOffsets;
        *Pointer<uint32_t>(frame + 0xa8) = 256;
        *Pointer<uint32_t>(frame + 0xac) = n;
        *Pointer<uint32_t>(frame + 0x90) = 70;
        *Pointer<uint32_t>(frame + 0x94) = 80;
        *Pointer<uint32_t>(frame + 0x98) = 256;
        *Pointer<uint32_t>(frame + 0x9c) = n;
        DrawMenu2DSprite(pageTextures, frame + 0x90, frame + 0xa0, 128);
        int convDebugSelectToExcelListNo = ConvDebugSelectToExcelListNo(debugItemGet().select);
        if (debugItemGet().view)
            DrawItemDataView(convDebugSelectToExcelListNo);
        int n2 = debugItemGet().select - (debugItemGet().page << 6);
        int i = n2 & 7;
        if (n2 < 0 && i)
            i -= 8;
        DrawMenuObjectVibe((i << 5) + 46, ((n2 >> 3) << 5) + 80, 1, 64);
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(convDebugSelectToExcelListNo));
        if (!commonItemInfo)
            return;
        int n3 = commonItemInfo->message + 500;
        if (commonMenuMes2().mesId == n3)
            return;
        ClsMes_MakeMesWin(CommonMenuMes2, n3);
    }

    // GetDispVolumeForFloat(float): it calls fptosi, fptodp, _dpfgt.
    DC_FUNCTION(0x22abc0, "GetDispVolumeForFloat__Ff", int, GetDispVolumeForFloat, (Float a0))
    {
        int fptosi2 = fptosi(a0);
        if (game_dpfgt(fptodp(a0 - Float(fptosi2)), 0))
            return fptosi2 + 1;
        return fptosi2;
    }

    // ConvDebugSelectToExcelListNo(int): a leaf (no calls).
    DC_FUNCTION(0x22b1f0, "ConvDebugSelectToExcelListNo__Fi", int, ConvDebugSelectToExcelListNo, (int a0))
    {
        int n = a0 + 129;
        if (n >= 353 && n < 312)
            return -1;
        if (a0 < 248)
            return n;
        if (a0 < 288)
            return a0 - 167;
        return n;
    }
}
