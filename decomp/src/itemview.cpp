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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kPad = 0x1cbc540, kPlace = 0x2942f0, kTurn = 0x294300, kScale = 0x294310;
        constexpr uint32_t kAlignment = 0x22bc00, kLoadFileBG = 0x13eab0, kGetReadBGFile = 0x13ec60,
                           kTextures = 0x1c75870, kMemcpy = 0x1033b0, kOn2 = 0x12b840;
    }

    // int InitItemPolygonView(int item, void *buffer): 0 when started (or no model for the item), 1 when a read
    // could not be queued. The model's path at sp + 0x20, the textures' at sp + 0x60.
    DC_FUNCTION(0x22ac30, "InitItemPolygonView__FiP1", int, InitItemPolygonView, (int item, int buffer))
    {
        Frame<0xb0> frame;
        World &w = world();
        if (item < 81 || item >= 257)
            return 0;
        BtGetItemNamePath(frame + 0x20, frame + 0x60, item);
        StartReadBG();
        w.itemViewLoaded = 0;
        int menuCalcBufAlignment = MenuCalcBufAlignment(buffer);
        if (!LoadFileBG(frame + 0x20, menuCalcBufAlignment, frame + 0xac))
            return 1;
        if (!LoadFileBG(frame + 0x60, MenuCalcBufAlignment(menuCalcBufAlignment + ((int(Pointer<FileSize>(frame + 0xac)->size) >> 4) << 4) + 16), frame + 0xac))
            return 1;
        w.itemViewFrame = 0;
        return 0;
    }

    // bool EnterItemPolygonView(): true once the item's model is loaded and placed; false while the reads go on, the
    // view is on or already loaded, or a file is missing.
    DC_ROUTINE(0x22ad20, "EnterItemPolygonView__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // memcpy(to, sp + from's 16 bytes).
        const auto copy = [&](uint32_t to, uint32_t ret) {
            r[2].ud[0] = 0x290000;
            r[4].ud[0] = sx(to);
            r[6].ud[0] = 0x10;
            return call.callGuest(8, kMemcpy, ret);
        };
        switch (call.from)
        {
        case 0x22ad38: goto synced;
        case 0x22ad68: goto info;
        case 0x22ada4: goto model;
        case 0x22adb4: goto textures;
        case 0x22add4: goto deleted;
        case 0x22ade4: goto cleaned;
        case 0x22adfc: goto loaded;
        case 0x22ae80: goto modelLoaded;
        case 0x22aee4: goto placed;
        case 0x22aefc: goto turned;
        case 0x22af14: goto scaled;
        default: break;
        }
        call.open(0x90, saves);
        if (call.callGuest(8, 0x13ee30, 0x22ad38)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(world().itemViewOn);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().itemViewLoaded);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x290000;
                    r[5].ud[0] = sx(0x294320);
                    r[4].ud[0] = sx(call.sp() + 0x30);
                    r[3].ud[0] = 2;
                info:
                    lq(call.ram, r[5].uw[0], &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                    r[3].ud[0] = sx(r[3].uw[0] - 1);
                    sq(call.ram, r[4].uw[0], &r[2]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        if (call.checkpoint(32, 0x22ad68))
                            return;
                        goto info;
                    }
                    f[2] = word(call, r[5].uw[0]);
                    word(call, r[4].uw[0]) = f[2];
                    r[2].ud[0] = sx(world().itemMenuTexBlock);
                    DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x34) = r[2].uw[0];
                    DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x40) = r[2].uw[0];
                    r[4] = {};
                    if (call.callGuest(8, kGetReadBGFile, 0x22ada4))
                        return;
                model:
                    r[16] = r[2];
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, kGetReadBGFile, 0x22adb4))
                        return;
                textures:
                    r[17] = r[2];
                    DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x3c) = DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]);
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(kTextures);
                    r[5].ud[0] = sx(world().itemMenuTexBlock);
                    if (call.callGuest(8, 0x133700, 0x22add4)) // CTextureManager::DeleteTextureBlock
                        return;
                deleted:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(kTextures);
                    if (call.callGuest(8, 0x133a60, 0x22ade4)) // CTextureManager::CleanUpTextureList
                        return;
                cleaned:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(kTextures);
                    r[5].ud[0] = sx(0xffffffff);
                    r[6].ud[0] = sx(call.sp() + 0x30);
                    if (call.callGuest(8, 0x1340c0, 0x22adfc)) // CTextureManager::LoadTextureBlockEX
                        return;
                loaded:
                    if (r[16].ud[0] == 0 || r[17].ud[0] == 0)
                    {
                        r[2] = {};
                        goto out;
                    }
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ReadBGRequest, size, call.ram, r[17].uw[0])) >> 4) << 4);
                    r[1].ud[0] = 0x1db0000;
                    menuItemCashBuffer(call.ram).base = (DC_FIELD(ReadBGRequest, data, call.ram, r[17].uw[0]) + r[3].uw[0]) + 0x10;
                    r[2].ud[0] = 0x6080;
                    menuItemCashBuffer(call.ram).size = 0x6080;
                    menuItemCashBuffer(call.ram).used = 0;
                    r[2].ud[0] = 1;
                    world().itemViewLoaded = 1;
                    r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
                    r[2].ud[0] = 0x1db0000;
                    r[5].ud[0] = sx(0x1da8d90);
                    r[6] = {};
                    r[7] = {};
                    r[8] = {};
                    if (call.callGuest(8, 0x1262b0, 0x22ae80)) // LoadMDSFile
                        return;
                modelLoaded:
                    world().itemViewFrame = r[2].uw[0];
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = sx(0x294350);
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[5].uw[0], &r[2]);
                    for (const auto [from, to] : {std::pair<uint32_t, uint32_t>{0x294360, 0x70}, {0x294370, 0x80}})
                    {
                        r[2].ud[0] = 0x290000;
                        r[4].ud[0] = sx(from);
                        r[3].ud[0] = sx(call.sp() + to);
                        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
                        f[0] = word(call, r[4].uw[0] + 8);
                        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
                        word(call, r[3].uw[0] + 8) = f[0];
                    }
                    if (copy(kPlace, 0x22aee4)) // r5: sp + 0x60
                        return;
                placed:
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (copy(kTurn, 0x22aefc))
                        return;
                turned:
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    if (copy(kScale, 0x22af14))
                        return;
                scaled:
                    r[2].ud[0] = 1;
                    goto out;
                }
            }
        }
        r[2] = {};
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x22ad20, 0x22ad38, 0x22ad68, 0x22ada4, 0x22adb4, 0x22add4, 0x22ade4, 0x22adfc, 0x22ae80, 0x22aee4,
               0x22aefc, 0x22af14);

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
        Float rXf = CGamePad_GetRXf(kPad);
        Float rYf = CGamePad_GetRYf(kPad);
        itemViewTurn().x = (asFloat(itemViewTurn().x) + rYf / 32.0f).bits;
        itemViewTurn().y = (asFloat(itemViewTurn().y) + rXf / 32.0f).bits;
        for (int i = 0; turn(i < 3); i++)
        {
            int n = (i << 2) + kTurn;
            Float f = asFloat(*Pointer<uint32_t>(n));
            if (f < asFloat(*Pointer<uint32_t>(0x2a1adc)))
                *Pointer<uint32_t>(n) = (f + asFloat(*Pointer<uint32_t>(0x2a1afc))).bits;
            Float f2 = asFloat(*Pointer<uint32_t>(n));
            if (f2 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                *Pointer<uint32_t>(n) = (f2 - asFloat(*Pointer<uint32_t>(0x2a1afc))).bits;
        }
        if (CGamePad_Down2(kPad, 32))
            w.itemViewLoaded = 0;
        if (CGamePad_On2(kPad, 16))
        {
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                int n2 = (i2 << 2) + kScale;
                Float f3 = asFloat(*Pointer<uint32_t>(n2));
                if (f3 <= 5.0f)
                    *Pointer<uint32_t>(n2) = (f3 + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
            }
        }
        if (CGamePad_On2(kPad, 128))
        {
            for (int i3 = 0; turn(i3 < 3); i3++)
            {
                int n3 = (i3 << 2) + kScale;
                Float f4 = asFloat(*Pointer<uint32_t>(n3));
                Float f5 = asFloat(*Pointer<uint32_t>(0x2a1870));
                if (f5 < f4)
                    *Pointer<uint32_t>(n3) = (f4 - f5).bits;
            }
        }
        CFrame_SetRotation(w.itemViewFrame, asFloat(itemViewTurn().x), asFloat(itemViewTurn().y), asFloat(itemViewTurn().z));
        CFrame_SetScale(w.itemViewFrame, kScale);
        CFrame_SetPosition(w.itemViewFrame, kPlace);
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
        int select = debugItemGet().select;
        int page = debugItemGet().page;
        if (CGamePad_Down(kPad, 4096))
            debugItemGet().select -= 8;
        if (CGamePad_Down(kPad, 16384))
            debugItemGet().select += 8;
        if (CGamePad_Down(kPad, 8192))
            debugItemGet().select++;
        if (CGamePad_Down(kPad, 32768))
            debugItemGet().select--;
        if (CGamePad_Down(kPad, 256))
        {
            if (debugItemGet().view)
                debugItemGet().view = 0;
            else
                debugItemGet().view = 1;
            int convDebugSelectToExcelListNo = ConvDebugSelectToExcelListNo(debugItemGet().select);
            w.itemViewOn = InitItemPolygonView(convDebugSelectToExcelListNo, w.menuModelBuffer);
        }
        if (CGamePad_Down(kPad, 5))
            debugItemGet().select -= 64;
        if (CGamePad_Down(kPad, 10))
            debugItemGet().select += 64;
        int select2 = debugItemGet().select;
        if (select2 < 0)
            debugItemGet().select = select2 + 320;
        int select3 = debugItemGet().select;
        if (select3 >= 320)
            debugItemGet().select = select3 - 320;
        debugItemGet().page = int(debugItemGet().select) >> 6;
        if (select != debugItemGet().select || page != debugItemGet().page)
            ComMenuSePlay(0);
        if (CGamePad_Down(kPad, 64))
        {
            ComMenuSePlay(1);
            int at_1046f82 = at_1046f8();
            int convDebugSelectToExcelListNo2 = ConvDebugSelectToExcelListNo(debugItemGet().select);
            CDngStatusData_GetItem(w.menuUserStatus, convDebugSelectToExcelListNo2, at_1046f82 % 3 + 1);
        }
        if (CGamePad_Down(kPad, 32))
        {
            n = -1;
            commonMenuMes2().mesId = -1;
            ComMenuSePlay(2);
        }
        if (!CGamePad_Down2(kPad, 64))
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
                int statusFlags = int16_t(weaponData->statusFlags);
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
            int at_1050582 = at_105058(itemViewFont().textLen + 0x1da8dbc, 0x29f100 /* "-----ItemData View-----\n" */);
            itemViewFont().textLen += at_1050582;
            int at_1050583 = at_105058(itemViewFont().textLen + 0x1da8dbc, *Pointer<uint32_t>(0x2943c0));
            itemViewFont().textLen += at_1050583;
            int at_1050584 = at_105058(itemViewFont().textLen + 0x1da8dbc, *Pointer<uint32_t>(0x2943c4));
            itemViewFont().textLen += at_1050584;
            *Pointer<uint8_t>(frame + 0x30) = 0;
        }
        if (CGamePad_Down(kPad, 16))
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
        World &w = world();
        int n = frame + 0x40;
        Float f = asFloat(*Pointer<uint32_t>(0x294390));
        *Pointer<Quad>(n) = *Pointer<Quad>(0x294380);
        *Pointer<uint32_t>(n + 16) = f.bits;
        int itemIconTexture = w.itemIconTexture;
        *Pointer<uint32_t>(frame + 0x40) = itemIconTexture;
        *Pointer<uint32_t>(frame + 0x44) = itemIconTexture;
        int weaponIconTexture = w.weaponIconTexture;
        *Pointer<uint32_t>(frame + 0x48) = weaponIconTexture;
        *Pointer<uint32_t>(frame + 0x4c) = weaponIconTexture;
        *Pointer<uint32_t>(frame + 0x50) = weaponIconTexture;
        int n2 = frame + 0x60;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2943b0));
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x2943a0);
        *Pointer<uint32_t>(n2 + 16) = f2.bits;
        int page = debugItemGet().page;
        Pointer<DebugItemGetDrawFrame> debugItemGetDrawFrame((page << 2) + (frame + 0));
        Pointer<CTexture> pageTextures(debugItemGetDrawFrame->pageTextures[0]);
        int pageOffsets = debugItemGetDrawFrame->pageOffsets[0];
        int n3 = 256;
        if (page == 4)
            n3 = 128;
        if (pageTextures)
            MenuTextureReload(int16_t(pageTextures->group));
        *Pointer<uint32_t>(frame + 0x80) = 1120;
        *Pointer<uint32_t>(frame + 0x84) = 640;
        *Pointer<uint32_t>(frame + 0x88) = 4096;
        *Pointer<uint32_t>(frame + 0x8c) = 2048;
        MGFillBox(frame + 0x80, 0, 0, 0, 96);
        *Pointer<uint32_t>(frame + 0xa0) = 0;
        *Pointer<uint32_t>(frame + 0xa4) = pageOffsets;
        *Pointer<uint32_t>(frame + 0xa8) = 256;
        *Pointer<uint32_t>(frame + 0xac) = n3;
        *Pointer<uint32_t>(frame + 0x90) = 70;
        *Pointer<uint32_t>(frame + 0x94) = 80;
        *Pointer<uint32_t>(frame + 0x98) = 256;
        *Pointer<uint32_t>(frame + 0x9c) = n3;
        DrawMenu2DSprite(pageTextures, frame + 0x90, frame + 0xa0, 128);
        int convDebugSelectToExcelListNo = ConvDebugSelectToExcelListNo(debugItemGet().select);
        if (debugItemGet().view)
            DrawItemDataView(convDebugSelectToExcelListNo);
        int n4 = debugItemGet().select - (debugItemGet().page << 6);
        int i = n4 & 7;
        if (n4 < 0 && i)
            i -= 8;
        DrawMenuObjectVibe((i << 5) + 46, ((n4 >> 3) << 5) + 80, 1, 64);
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(convDebugSelectToExcelListNo));
        if (!commonItemInfo)
            return;
        int n5 = int16_t(commonItemInfo->message) + 500;
        if (commonMenuMes2().mesId == n5)
            return;
        ClsMes_MakeMesWin(0x1da2350, n5);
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
