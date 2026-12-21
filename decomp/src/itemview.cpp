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
    DC_ROUTINE(0x22ac30, "InitItemPolygonView__FiP1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22ac78: goto named;
        case 0x22ac80: goto reading;
        case 0x22ac90: goto aligned;
        case 0x22aca8: goto modelQueued;
        case 0x22acdc: goto aligned2;
        case 0x22acf0: goto texturesQueued;
        default: break;
        }
        call.open(0xb0, saves);
        r[6] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sd(r[6].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sd(r[6].ud[0]) < 257 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto item;
        }
        r[2] = {};
        goto out;
    item:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1b7120, 0x22ac78)) // BtGetItemNamePath
            return;
    named:
        if (call.callGuest(8, 0x13ecc0, 0x22ac80)) // StartReadBG
            return;
    reading:
        world().itemViewLoaded = 0;
        r[4] = r[16];
        if (call.callGuest(8, kAlignment, 0x22ac90)) // MenuCalcBufAlignment
            return;
    aligned:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0xac);
        if (call.callGuest(8, kLoadFileBG, 0x22aca8)) // LoadFileBG
            return;
    modelQueued:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            goto out;
        }
        r[2].ud[0] = sx((r[16].uw[0] + (static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0xac)) >> 4) << 4)) + 0x10);
        r[4] = r[2];
        if (call.callGuest(8, kAlignment, 0x22acdc))
            return;
    aligned2:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0xac);
        if (call.callGuest(8, kLoadFileBG, 0x22acf0))
            return;
    texturesQueued:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            goto out;
        }
        world().itemViewFrame = 0;
        r[2] = {};
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x22ac30, 0x22ac78, 0x22ac80, 0x22ac90, 0x22aca8, 0x22acdc, 0x22acf0);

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
    DC_ROUTINE(0x22af40, "LocalDrawItemPolygonView__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        const auto pad = [&](uint32_t target, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            return call.callGuest(8, target, ret);
        };
        const auto key = [&](uint32_t target, uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = bit;
            return call.callGuest(8, target, ret);
        };
        const auto frame = [&](uint32_t target, uint32_t arg, uint32_t ret) {
            r[4].ud[0] = sx(w.itemViewFrame);
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = sx(arg);
            return call.callGuest(8, target, ret);
        };
        switch (call.from)
        {
        case 0x22af80: goto rx;
        case 0x22af94: goto ry;
        case 0x22afdc: goto wrap;
        case 0x22b058: goto ended;
        case 0x22b078: goto grow;
        case 0x22b08c: goto growing;
        case 0x22b0ec: goto shrink;
        case 0x22b100: goto shrinking;
        case 0x22b164: goto rotated;
        case 0x22b178: goto scaled;
        case 0x22b18c: goto placed;
        case 0x22b198: goto out;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[3].ud[0] = sx(world().itemViewLoaded);
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(w.itemViewFrame);
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(world().itemViewOn);
        if (r[3].ud[0] == 0)
            goto out;
        if (pad(0x12b690, 0x22af80)) // CGamePad::GetRXf
            return;
    rx:
        f[20] = f[0];
        if (pad(0x12b6d0, 0x22af94)) // CGamePad::GetRYf
            return;
    ry:
        r[1].ud[0] = 0x290000;
        r[2].ud[0] = 0x42000000;
        f[2] = 0x42000000; // 32.0f
        itemViewTurn(call.ram).x = bozo::fadd(call.ctx, itemViewTurn(call.ram).x, bozo::fdiv(call.ctx, f[0], f[2]));
        f[1] = itemViewTurn(call.ram).y;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, f[20], f[2]));
        itemViewTurn(call.ram).y = f[0];
        r[4] = {};
        goto wrapTest;
        for (;;)
        {
        wrap:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(kTurn + r[3].uw[0]);
            f[1] = word(call, r[2].uw[0]);
            f[0] = gpWord(call, -0x7d14);
            {
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (lt)
                {
                    f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7cf4));
                    word(call, r[2].uw[0]) = f[0];
                }
            }
            f[1] = word(call, r[2].uw[0]);
            f[0] = gpWord(call, -0x7f50);
            {
                const bool le = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(le);
                if (!le)
                {
                    f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7cf4));
                    word(call, r[2].uw[0]) = f[0];
                }
            }
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        wrapTest:
            r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22afdc))
                return;
        }
        if (key(0x12b8b0, 0x20, 0x22b058)) // CGamePad::Down2
            return;
    ended:
        if (r[2].ud[0] != 0)
            world().itemViewLoaded = 0;
        if (key(kOn2, 0x10, 0x22b078))
            return;
    grow:
        if (r[2].ud[0] != 0)
        {
            r[4] = {};
            goto growTest;
            for (;;)
            {
            growing:
                r[2].ud[0] = sx(kScale);
                r[3].ud[0] = sx(r[2].uw[0] + (r[4].uw[0] << 2));
                f[1] = word(call, r[3].uw[0]);
                r[2].ud[0] = 0x40a00000;
                f[0] = 0x40a00000; // 5.0f
                {
                    const bool le = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(le);
                    if (le)
                    {
                        f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f80));
                        word(call, r[3].uw[0]) = f[0];
                    }
                }
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            growTest:
                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x22b08c))
                    return;
            }
        }
        if (key(kOn2, 0x80, 0x22b0ec))
            return;
    shrink:
        if (r[2].ud[0] != 0)
        {
            r[4] = {};
            goto shrinkTest;
            for (;;)
            {
            shrinking:
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(kScale + r[3].uw[0]);
                f[1] = word(call, r[2].uw[0]);
                f[0] = gpWord(call, -0x7f80);
                {
                    const bool lt = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(lt);
                    if (lt)
                    {
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, r[2].uw[0]) = f[0];
                    }
                }
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            shrinkTest:
                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x22b100))
                    return;
            }
        }
        r[4].ud[0] = sx(w.itemViewFrame);
        r[1].ud[0] = 0x290000;
        f[12] = itemViewTurn(call.ram).x;
        f[13] = itemViewTurn(call.ram).y;
        f[14] = itemViewTurn(call.ram).z;
        if (call.callGuest(8, 0x128dc0, 0x22b164)) // CFrame::SetRotation
            return;
    rotated:
        if (frame(0x127fb0, kScale, 0x22b178)) // CFrame::SetScale
            return;
    scaled:
        if (frame(0x127ee0, kPlace, 0x22b18c)) // CFrame::SetPosition
            return;
    placed:
        r[4].ud[0] = sx(w.itemViewFrame);
        if (call.callGuest(8, 0x12ed80, 0x22b198)) // MGDraw
            return;
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22af40, 0x22af80, 0x22af94, 0x22afdc, 0x22b058, 0x22b078, 0x22b08c, 0x22b0ec, 0x22b100, 0x22b164,
               0x22b178, 0x22b18c, 0x22b198);

    // void DrawItemPolygonView(): the menu's texture block reloaded, then LocalDrawItemPolygonView as its polygon
    // pass at alpha 0x80.
    DC_ROUTINE(0x22b1b0, "DrawItemPolygonView__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22b1c4: goto reloaded;
        case 0x22b1d8: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().itemMenuTexBlock);
        if (call.callGuest(8, 0x22d0e0, 0x22b1c4)) // MenuTextureReload
            return;
    reloaded:
        r[4].ud[0] = 0x80;
        r[2].ud[0] = 0x230000;
        r[5].ud[0] = sx(0x22af40);
        if (call.callGuest(8, 0x22be90, 0x22b1d8)) // MenuPolygonDraw
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22b1b0, 0x22b1c4, 0x22b1d8);

    // int DebugItemGetKey(): the debug item list's keys. The select (0x1DA8FC0, 320 items, 64 a page at 0x1DA8FC4)
    // moved by the pad (up 8, down 8, right 1, left 1, the pages by L1/R1 keys 5 and 10), kept within the list with a
    // sound on a move; key 0x100 switches the view (0x1DA8FC8) and starts reading the item's model; key 0x40 gives
    // the item (CDngStatusData::GetItem, 1..3 of it); key 0x20 leaves (-1, also in 0x1DA3A0C); held 0x40 gives every
    // weapon 0x101..0x178 with a kind other than 0 or 1. Returns 0, or -1 when leaving.
    DC_ROUTINE(0x22b240, "DebugItemGetKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kConv = 0x22b1f0,
                           kSe = 0x22cef0, kGetItem = 0x1be060;
        const auto down = [&](uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = bit;
            return call.callGuest(8, 0x12b870, ret); // CGamePad::Down
        };
        const auto move = [&](int32_t by) {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(debugItemGet(call.ram).select + static_cast<uint32_t>(by));
            debugItemGet(call.ram).select = r[2].uw[0];
        };
        const auto se = [&](uint32_t n, uint32_t ret) {
            r[4].ud[0] = n;
            return call.callGuest(8, kSe, ret); // ComMenuSePlay
        };
        switch (call.from)
        {
        case 0x22b27c: goto up;
        case 0x22b2ac: goto down8;
        case 0x22b2dc: goto right;
        case 0x22b30c: goto left;
        case 0x22b33c: goto view;
        case 0x22b380: goto viewItem;
        case 0x22b390: goto viewStarted;
        case 0x22b3a8: goto pageUp;
        case 0x22b3d8: goto pageDown;
        case 0x22b470: goto give;
        case 0x22b484: goto giveKey;
        case 0x22b498: goto giveSe;
        case 0x22b4a0: goto random;
        case 0x22b4c8: goto giveItem;
        case 0x22b4d8: goto leave;
        case 0x22b4ec: goto leaveKey;
        case 0x22b50c: goto weapons;
        case 0x22b520: goto weaponsKey;
        case 0x22b534: goto weapon;
        case 0x22b540: goto weaponData;
        case 0x22b574: goto nextWeapon;
        case 0x22b590: goto out;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = {};
        r[1].ud[0] = 0x1db0000;
        r[17].ud[0] = sx(debugItemGet(call.ram).select);
        r[18].ud[0] = sx(debugItemGet(call.ram).page);
        if (down(0x1000, 0x22b27c))
            return;
    up:
        if (r[2].ud[0] != 0)
            move(-8);
        if (down(0x4000, 0x22b2ac))
            return;
    down8:
        if (r[2].ud[0] != 0)
            move(8);
        if (down(0x2000, 0x22b2dc))
            return;
    right:
        if (r[2].ud[0] != 0)
            move(1);
        if (down(0x8000, 0x22b30c))
            return;
    left:
        if (r[2].ud[0] != 0)
            move(-1);
        if (down(0x100, 0x22b33c))
            return;
    view:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(debugItemGet(call.ram).view);
            if (r[2].ud[0] != 0)
            {
                debugItemGet(call.ram).view = 0;
            }
            else
            {
                r[2].ud[0] = 1;
                debugItemGet(call.ram).view = 1;
            }
            r[4].ud[0] = sx(debugItemGet(call.ram).select);
            if (call.callGuest(8, kConv, 0x22b380)) // ConvDebugSelectToExcelListNo
                return;
        viewItem:
            r[4] = r[2];
            r[5].ud[0] = sx(world().menuModelBuffer);
            if (call.callGuest(8, 0x22ac30, 0x22b390)) // InitItemPolygonView
                return;
        viewStarted:
            world().itemViewOn = r[2].uw[0];
        }
        if (down(5, 0x22b3a8))
            return;
    pageUp:
        if (r[2].ud[0] != 0)
            move(-0x40);
        if (down(0xa, 0x22b3d8))
            return;
    pageDown:
        if (r[2].ud[0] != 0)
            move(0x40);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(debugItemGet(call.ram).select);
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x140);
            debugItemGet(call.ram).select = r[2].uw[0];
        }
        r[2].ud[0] = sx(debugItemGet(call.ram).select);
        r[1].ud[0] = sd(r[2].ud[0]) < 320 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] - 0x140);
            r[1].ud[0] = 0x1db0000;
            debugItemGet(call.ram).select = r[2].uw[0];
        }
        r[1].ud[0] = 0x1db0000;
        debugItemGet(call.ram).page = static_cast<uint32_t>(static_cast<int32_t>(debugItemGet(call.ram).select) >> 6);
        r[2].ud[0] = sx(debugItemGet(call.ram).select);
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(debugItemGet(call.ram).page);
            if (r[18].ud[0] == r[2].ud[0])
                goto give;
        }
        r[4] = {};
        if (call.callGuest(8, kSe, 0x22b470))
            return;
    give:
        if (down(0x40, 0x22b484))
            return;
    giveKey:
        if (r[2].ud[0] != 0)
        {
            if (se(1, 0x22b498))
                return;
        giveSe:
            if (call.callGuest(8, 0x1046f8, 0x22b4a0)) // rand
                return;
        random:
            r[3].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            r[6].ud[0] = sx(r[2].uw[0] + 1);
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(debugItemGet(call.ram).select);
            if (call.callGuest(8, kConv, 0x22b4c8))
                return;
        giveItem:
            r[4].ud[0] = sx(world().menuUserStatus);
            r[5] = r[2];
            if (call.callGuest(8, kGetItem, 0x22b4d8)) // CDngStatusData::GetItem
                return;
        }
    leave:
        if (down(0x20, 0x22b4ec))
            return;
    leaveKey:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).mesId = 0xffffffff;
            if (se(2, 0x22b50c))
                return;
        }
    weapons:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b8b0, 0x22b520)) // CGamePad::Down2
            return;
    weaponsKey:
        if (r[2].ud[0] == 0)
            goto out;
        r[17].ud[0] = 0x101;
        goto weaponsTest;
        for (;;)
        {
        weapon:
            r[4] = r[17];
            if (call.callGuest(8, 0x1d0f50, 0x22b540)) // GetWeaponData
                return;
        weaponData:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, statusFlags, call.ram, r[2].uw[0]))));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[4].ud[0] = sx(world().menuUserStatus);
                        r[5] = r[17];
                        r[6] = {};
                        if (call.callGuest(8, kGetItem, 0x22b574))
                            return;
                    }
                }
            }
        nextWeapon:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        weaponsTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 377 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22b534))
                return;
        }
        if (se(1, 0x22b590))
            return;
    out:
        r[2] = r[16];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22b240, 0x22b27c, 0x22b2ac, 0x22b2dc, 0x22b30c, 0x22b33c, 0x22b380, 0x22b390, 0x22b3a8, 0x22b3d8,
               0x22b470, 0x22b484, 0x22b498, 0x22b4a0, 0x22b4c8, 0x22b4d8, 0x22b4ec, 0x22b50c, 0x22b520, 0x22b534,
               0x22b540, 0x22b574, 0x22b590);

    // void DrawItemDataView(int item): the debug item view. The menu's texture block reloaded (0x1F or 0xC by the
    // language, menuMode, else the item's number), 0x2943E0's 128-byte name copied to sp + 0x30; while the model
    // is not loaded, "-----ItemData View-----" and the item's lines (0x2943C0's formats) appended to the message
    // buffer at 0x1DA8DA0 (its length at +0x18); key 0x10 starts reading the select's model; the view entered
    // once it is in, and drawn. Items 0..80 draw nothing.
    DC_ROUTINE(0x22b7c0, "DrawItemDataView__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kMes = 0x1da8da0, kFormats = 0x2943c0;
        // The message's length grown by sprintf's count (r2), then r4 = its end's text.
        const auto append = [&] {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(itemViewFont(call.ram).textLen);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            itemViewFont(call.ram).textLen = r[2].uw[0];
        };
        const auto end = [&] {
            r[3].ud[0] = sx(itemViewFont(call.ram).textLen);
            r[2].ud[0] = sx(kMes);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        const auto format = [&](uint32_t n) {
            r[3].ud[0] = sx(n << 2);
            r[2].ud[0] = sx(kFormats + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
        };
        switch (call.from)
        {
        case 0x22b80c: goto reloaded;
        case 0x22b820: goto name;
        case 0x22b8b4: goto titled;
        case 0x22b908: goto line1;
        case 0x22b954: goto line2;
        case 0x22b980: goto key;
        case 0x22b998: goto item;
        case 0x22b9a8: goto started;
        case 0x22b9c0: goto entered;
        case 0x22b9d8: goto out;
        default: break;
        }
        call.open(0xb0, saves);
        r[17] = r[4];
        r[3].ud[0] = sx(world().menuMode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            r[4].ud[0] = 0x1f;
        else if (r[3].ud[0] == 0)
            r[4].ud[0] = 0xc;
        if (call.callGuest(8, 0x22d0e0, 0x22b80c)) // MenuTextureReload
            return;
    reloaded:
        r[16] = {};
        r[3].ud[0] = 0x290000;
        r[7].ud[0] = sx(0x2943e0);
        r[6].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = 4;
        for (;;)
        {
        name:
            lq(call.ram, r[7].uw[0], &r[4]);
            lq(call.ram, r[7].uw[0] + 0x10, &r[3]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x20);
            r[5].ud[0] = sx(r[5].uw[0] - 1);
            sq(call.ram, r[6].uw[0], &r[4]);
            sq(call.ram, r[6].uw[0] + 0x10, &r[3]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            if (sd(r[5].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x22b820))
                return;
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto out;
        }
        r[2].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 255 ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[2].ud[0] = sx(r[17].uw[0] - 0x51);
        }
        r[2].ud[0] = sx(w.itemViewLoaded);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(itemViewFont(call.ram).textLen);
            r[2].ud[0] = sx(kMes + r[3].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29f100); // "-----ItemData View-----\n"
            if (call.callGuest(8, 0x105058, 0x22b8b4)) // sprintf
                return;
        titled:
            append();
            end();
            r[2] = r[16];
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            format(r[2].uw[0]);
            r[6] = r[17];
            if (call.callGuest(8, 0x105058, 0x22b908))
                return;
        line1:
            append();
            end();
            format(r[16].uw[0]);
            r[6].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x105058, 0x22b954))
                return;
        line2:
            append();
            *Ptr<uint8_t>{call.ram, call.sp() + 0x30} = 0;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x10;
        if (call.callGuest(8, 0x12b870, 0x22b980)) // CGamePad::Down
            return;
    key:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(debugItemGet(call.ram).select);
            if (call.callGuest(8, 0x22b1f0, 0x22b998)) // ConvDebugSelectToExcelListNo
                return;
        item:
            r[4] = r[2];
            r[5].ud[0] = sx(world().menuModelBuffer);
            if (call.callGuest(8, 0x22ac30, 0x22b9a8)) // InitItemPolygonView
                return;
        started:
            w.itemViewOn = r[2].uw[0];
        }
        r[3].ud[0] = sx(w.itemViewOn);
        if (r[3].ud[0] == 0)
        {
            if (call.callGuest(8, 0x22ad20, 0x22b9c0)) // EnterItemPolygonView
                return;
        entered:
            w.itemViewOn = r[2].uw[0];
        }
        r[3].ud[0] = sx(w.itemViewOn);
        if (r[3].ud[0] == 0)
            goto out;
        if (call.callGuest(8, 0x22b1b0, 0x22b9d8)) // DrawItemPolygonView
            return;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x22b7c0, 0x22b80c, 0x22b820, 0x22b8b4, 0x22b908, 0x22b954, 0x22b980, 0x22b998, 0x22b9a8, 0x22b9c0,
               0x22b9d8);

    // void DebugItemGetDraw(): the debug item list's screen. Its tab (0x1DA8FC4) picks a texture (the item icons,
    // world.h: itemIconTexture, twice, then weaponIconTexture three times) and a v (0x2943A0's table); the tab's
    // texture reloaded (MenuTextureReload by its first half); the screen darkened (MGFillBox 0x460 x 0x280 at 0x60
    // alpha: a GS-era call the port runs natively) and the 256-wide strip drawn (128 high on tab 4, else 256) at (70,
    // 80); the item at the cursor (0x1DA8FC0, ConvDebugSelectToExcelListNo) shown with its data (while 0x1DA8FC8), the
    // cursor drawn (8 to a row, 32 apart from (46, 80)) and its description's message (+ 500) made when it changed.
    DC_ROUTINE(0x22b5b0, "DebugItemGetDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // 20 bytes from the table at from to sp + to.
        const auto table = [&](uint32_t from, uint32_t to) {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(from);
            r[4].ud[0] = sx(call.sp() + to);
            lq(call.ram, r[2].uw[0], &r[3]);
            f[2] = word(call, r[2].uw[0] + 0x10);
            sq(call.ram, r[4].uw[0], &r[3]);
            word(call, r[4].uw[0] + 0x10) = f[2];
        };
        switch (call.from)
        {
        case 0x22b658: goto reloaded;
        case 0x22b694: goto filled;
        case 0x22b6d8: goto drawn;
        case 0x22b6e8: goto item;
        case 0x22b708: goto viewed;
        case 0x22b75c: goto cursor;
        case 0x22b768: goto info;
        case 0x22b798: goto out;
        default: break;
        }
        call.open(0xb0, saves);
        table(0x294380, 0x40);
        r[2].ud[0] = sx(w.itemIconTexture);
        local(0x40) = r[2].uw[0];
        local(0x44) = r[2].uw[0];
        r[2].ud[0] = sx(world().weaponIconTexture);
        local(0x48) = r[2].uw[0];
        local(0x4c) = r[2].uw[0];
        local(0x50) = r[2].uw[0];
        table(0x2943a0, 0x60);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(debugItemGet(call.ram).page);
        r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
        r[16].ud[0] = sx(DC_ELEMENT(DebugItemGetDrawFrame, pageTextures, call.ram, r[2].uw[0] + 0x40));
        r[17].ud[0] = sx(DC_ELEMENT(DebugItemGetDrawFrame, pageOffsets, call.ram, r[2].uw[0] + 0x60));
        r[18].ud[0] = 0x100;
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            r[18].ud[0] = 0x80;
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[16].uw[0]))));
            if (call.callGuest(8, 0x22d0e0, 0x22b658)) // MenuTextureReload
                return;
        }
    reloaded:
        local(0x80) = 0x460;
        local(0x84) = 0x280;
        local(0x88) = 0x1000;
        r[2].ud[0] = 0x800;
        local(0x8c) = 0x800;
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = {};
        r[6] = {};
        r[7] = {};
        r[8].ud[0] = 0x60;
        if (call.callGuest(8, 0x12fa70, 0x22b694)) // MGFillBox
            return;
    filled:
        local(0xa0) = 0;
        local(0xa4) = r[17].uw[0];
        r[3].ud[0] = 0x100;
        local(0xa8) = 0x100;
        local(0xac) = r[18].uw[0];
        local(0x90) = 0x46;
        r[2].ud[0] = 0x50;
        local(0x94) = 0x50;
        local(0x98) = 0x100;
        local(0x9c) = r[18].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7].ud[0] = 0x80;
        if (call.callGuest(8, 0x22cf20, 0x22b6d8)) // DrawMenu2DSprite
            return;
    drawn:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(debugItemGet(call.ram).select);
        if (call.callGuest(8, 0x22b1f0, 0x22b6e8)) // ConvDebugSelectToExcelListNo
            return;
    item:
        r[16] = r[2];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(debugItemGet(call.ram).view);
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x22b7c0, 0x22b708)) // DrawItemDataView
                return;
        }
    viewed:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(debugItemGet(call.ram).select - (debugItemGet(call.ram).page << 6));
        r[2].ud[0] = r[3].ud[0] & 7;
        if (sd(r[3].ud[0]) < 0 && r[2].ud[0] != 0)
            r[2].ud[0] = sx(r[2].uw[0] - 8);
        r[4].ud[0] = sx((r[2].uw[0] << 5) + 0x2e);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3) << 5);
        r[5].ud[0] = sx(r[2].uw[0] + 0x50);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x216f40, 0x22b75c)) // DrawMenuObjectVibe
            return;
    cursor:
        r[4] = r[16];
        if (call.callGuest(8, 0x1d0dd0, 0x22b768)) // GetCommonItemInfo
            return;
    info:
        if (r[2].ud[0] == 0)
            goto out;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0]))));
        r[5].ud[0] = sx(r[3].uw[0] + 0x1f4);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[3].ud[0] == r[5].ud[0])
            goto out;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da2350);
        if (call.callGuest(8, 0x150550, 0x22b798)) // ClsMes::MakeMesWin
            return;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x22b5b0, 0x22b658, 0x22b694, 0x22b6d8, 0x22b6e8, 0x22b708, 0x22b75c, 0x22b768, 0x22b798);

    // GetDispVolumeForFloat(float): it calls fptosi, fptodp, _dpfgt.
    DC_ROUTINE(0x22abc0, "GetDispVolumeForFloat__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x22abdc: goto L22abdc;
        case 0x22abf8: goto L22abf8;
        case 0x22ac08: goto L22ac08;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        if (call.callGuest(8, 0x1110b0, 0x22abdc)) // fptosi
            return;
    L22abdc:
        r[16] = r[2];
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x111240, 0x22abf8)) // fptodp
            return;
    L22abf8:
        r[4] = r[2];
        r[5] = {};
        if (call.callGuest(8, 0x100160, 0x22ac08)) // _dpfgt
            return;
    L22ac08:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        }
        r[2] = r[16];
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x22abc0, 0x22abdc, 0x22abf8, 0x22ac08);

    // ConvDebugSelectToExcelListNo(int): a leaf (no calls).
    DC_ROUTINE(0x22b1f0, "ConvDebugSelectToExcelListNo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(r[4].uw[0] + 0x81);
        r[1].ud[0] = sd(r[2].ud[0]) < 353 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 312 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L22b234;
            }
        }
        r[3].ud[0] = sd(r[4].ud[0]) < 248 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 288 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] - 0xa7);
            }
        }
    L22b234:
        return;
    }
}
