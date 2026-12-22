// The dungeon-entry menu's draw (DunEnterDraw). Not shown (0x1DA8B8C) or in mode 3 (0x1DA8D24): a black box
// (MGFillBox). Else its background and board at its alpha (fading in by 6 a frame while opening, mode 1, its frame at
// 0x1DA8D28), the menu's frame counter (gp - 0x6908), and while idle (mode 0) its cursor: four corners of the menu's
// texture (0x2941B0's rect) breathing out by 0.2 a frame over 30 frames round the floor picked (40 a row from 0x1DA8B81
// to 0x1DA8B82), two arrows beside it; then its help message (ClsMes at 0x1DA2350). Opening or closing (mode 2), a
// black box over it at 128 less 6 a frame, or 9 a frame. The cursor's frame (a function static with its started byte)
// left guest RAM for the native world (world.h: dunEnterCursorFrame). The menu's keys (DunEnterMenuKey: its texture
// block loaded on opening, the cursor and the list moved, a floor picked) and a floor's row (DrawDunEnterFloorName: the
// dungeon's name strip and the floor's number); the name strip's and the board's textures are native (world.h:
// dunEnterFloorTexture, dunEnterTexture); the menu (0x1DA8B80..0x1DA8D28) stays in guest RAM. GS use, reported plainly:
// MGFillBox draws its box through the GS packet path (the port's 2D sprites run it natively).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void DunEnterDraw(): s0 the alpha, s1 the cursor's row y, s2/s3 a corner's width and height, s4 the corners'
    // texture y, s5 their right texture x, s6/s7/s8 the corners' screen y (top), y (bottom) and x (right), f20 the
    // breath.
    DC_FUNCTION(0x226d10, "DunEnterDraw__Fv", void, DunEnterDraw, ())
    {
        Frame<0x170> frame;
        World &w = world();
        setbilinear(0);
        *Pointer<uint32_t>(frame + 0xc0) = 0;
        *Pointer<uint32_t>(frame + 0xc4) = 0;
        *Pointer<uint32_t>(frame + 0xc8) = 10240;
        *Pointer<uint32_t>(frame + 0xcc) = 7168;
        int n = 128;
        int n2 = 128;
        int mode = int16_t(dEnterMenu().mode);
        if (mode == 1 && dEnterMenu().loaded)
        {
            int frame2 = dEnterMenu().frame;
            n2 = ((frame2 << 1) + frame2) << 1;
            n = n2;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        if (dEnterMenu().loaded && mode != 3)
        {
            MenuTextureReload(int8_t(dEnterMenu().textureBlock));
            DrawDunEnterBack(n);
            DunEnterBoard(70, 90, n);
            w.cursorVibeCnt++;
            if (int(w.cursorVibeCnt) >= 0x107ac1)
                w.cursorVibeCnt = 0;
            if (!dEnterMenu().mode)
            {
                int n3 = int8_t(dEnterMenu().cursor) - int8_t(dEnterMenu().top);
                int n4 = (((n3 << 2) + n3) << 3) + 116;
                if (!w.dunEnterCursorStarted)
                {
                    w.dunEnterCursorFrame = 0;
                    w.dunEnterCursorStarted = 1;
                }
                Float f = asFloat(*Pointer<uint32_t>(0x2a1d0c)) * Float(w.dunEnterCursorFrame);
                uint32_t fptosi2 = fptosi(94.0f + f);
                int fptosi3 = fptosi(Float(n4) + f);
                int fptosi4 = fptosi(204.0f - f);
                int fptosi5 = fptosi(Float(n4 + 24) - f);
                *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x2941b0);
                int n5 = *Pointer<uint32_t>(frame + 0xdc);
                int n6 = *Pointer<uint32_t>(frame + 0xd8);
                int n7 = *Pointer<uint32_t>(frame + 0xd4);
                *Pointer<uint32_t>(frame + 0x100) = *Pointer<uint32_t>(frame + 0xd0);
                *Pointer<uint32_t>(frame + 0x104) = n7;
                *Pointer<uint32_t>(frame + 0x108) = n6;
                *Pointer<uint32_t>(frame + 0x10c) = n5;
                *Pointer<uint32_t>(frame + 0xf0) = fptosi2;
                *Pointer<uint32_t>(frame + 0xf4) = fptosi3;
                *Pointer<uint32_t>(frame + 0xf8) = n6;
                *Pointer<uint32_t>(frame + 0xfc) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0xf0, frame + 0x100, n);
                int n8 = *Pointer<uint32_t>(frame + 0xd0) + n6;
                *Pointer<uint32_t>(frame + 0x120) = n8;
                *Pointer<uint32_t>(frame + 0x124) = n7;
                *Pointer<uint32_t>(frame + 0x128) = n6;
                *Pointer<uint32_t>(frame + 0x12c) = n5;
                *Pointer<uint32_t>(frame + 0x110) = fptosi4;
                *Pointer<uint32_t>(frame + 0x114) = fptosi3;
                *Pointer<uint32_t>(frame + 0x118) = n6;
                *Pointer<uint32_t>(frame + 0x11c) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x110, frame + 0x120, n);
                int n9 = n7 + n5;
                *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0xd0);
                *Pointer<uint32_t>(frame + 0x144) = n9;
                *Pointer<uint32_t>(frame + 0x148) = n6;
                *Pointer<uint32_t>(frame + 0x14c) = n5;
                *Pointer<uint32_t>(frame + 0x130) = fptosi2;
                *Pointer<uint32_t>(frame + 0x134) = fptosi5;
                *Pointer<uint32_t>(frame + 0x138) = n6;
                *Pointer<uint32_t>(frame + 0x13c) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x130, frame + 0x140, n);
                *Pointer<uint32_t>(frame + 0x160) = n8;
                *Pointer<uint32_t>(frame + 0x164) = n9;
                *Pointer<uint32_t>(frame + 0x168) = n6;
                *Pointer<uint32_t>(frame + 0x16c) = n5;
                *Pointer<uint32_t>(frame + 0x150) = fptosi4;
                *Pointer<uint32_t>(frame + 0x154) = fptosi5;
                *Pointer<uint32_t>(frame + 0x158) = n6;
                *Pointer<uint32_t>(frame + 0x15c) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x150, frame + 0x160, n);
                w.dunEnterCursorFrame++;
                int dunEnterCursorFrame = w.dunEnterCursorFrame;
                if (dunEnterCursorFrame < 0)
                    w.dunEnterCursorFrame = 0;
                else if (dunEnterCursorFrame >= 30)
                    w.dunEnterCursorFrame = 0;
                *Pointer<uint32_t>(frame + 0xe0) = 32;
                *Pointer<uint32_t>(frame + 0xe4) = 96;
                *Pointer<uint32_t>(frame + 0xe8) = 32;
                *Pointer<uint32_t>(frame + 0xec) = 32;
                DrawObjectVibe(73, n4 + 2, w.dunEnterTexture, frame + 0xe0, 0, n);
                DrawObjectVibe(70, n4, w.dunEnterTexture, frame + 0xe0, 128, n);
            }
            MenuTextureReload(commonMenuMes2().fontTexture);
            commonMenuMes2().fitToText = 1;
            commonMenuMes2().alpha = n;
            commonMenuMes2().y = 344;
            GetMenuCommonPutXY(0x1da2350, 328 - (int(commonMenuMes2().cellW) >> 1));
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
        }
        else
            MGFillBox(frame + 0xc0, 0, 0, 0, 128);
        int n10 = 128;
        int mode2 = int16_t(dEnterMenu().mode);
        if (mode2 == 2)
        {
            int frame3 = dEnterMenu().frame;
            n10 = (frame3 << 3) + frame3;
        }
        else if (mode2 == 1)
        {
            int frame4 = dEnterMenu().frame;
            n10 = 128 - (((frame4 << 1) + frame4) << 1);
        }
        if (n10 < 0)
            n10 = 0;
        if (n10 >= 129)
            n10 = 128;
        if (mode2 == 2 || mode2 == 1)
            MGFillBox(frame + 0xc0, 0, 0, 0, n10 & 255);
        setbilinear(1);
    }

    // int DunEnterMenuKey(): the dungeon-entry menu's keys by its mode (0x1DA8D24). 1 and 3 (opening): once the
    // background read is in (ReadBGSync) and not yet loaded (0x1DA8B8C), its texture block (0x294180's entry, block
    // 0x1DA8B8D) reloaded with "dunenter.img", the "dunenter" (dunEnterTexture) and "kaisou" (world.h:
    // dunEnterFloorTexture) textures found, its messages (dunlog.bin) set, the message window made; while loading a
    // frame counted (dunEnterLoadFrame). Loaded, its frame counted (0x1DA8D28) to 31: mode 0, or 2 with the last floor
    // (0x1DA8B83) picked (0x1DA8B90) when there is one (1). 2 (closing): 47 frames, then 1. 0: the cursor's floor
    // (0x1DA8B82) and the list's top (0x1DA8B81) moved by up / down (0x1000 / 0x4000) or five at a time (0x200A /
    // 0x8005), kept in the floors (0x1DA8B8F) with five shown; a jump of five or more rows resets the scroll bar's
    // place (0x1DA8B84, 0x1DA8B88); the cursor's sound on a move; 0x40 picks the floor (mode 2, its sound), 0x20 its
    // cancel sound. -1 unless the menu closes on a pick.
    DC_FUNCTION(0x226620, "DunEnterMenuKey__Fv", int, DunEnterMenuKey, ())
    {
        Frame<0x70> frame;
        World &w = world();
        int mode = int16_t(dEnterMenu().mode);
        if (mode)
        {
            if (mode == 2)
            {
                dEnterMenu().frame++;
                if (int(dEnterMenu().frame) < 47)
                    return -1;
                return 1;
            }
            if (mode != 3 && mode != 1)
                return -1;
            if (!dEnterMenu().loaded && !ReadBGSync())
            {
                int i = 0x294180;
                int i2 = frame + 0x40;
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
                int textureBlock = int8_t(dEnterMenu().textureBlock);
                Member(TextureFileEntry, slot, frame + 0x44) = textureBlock;
                Member(TextureFileEntry, slot, frame + 0x50) = textureBlock;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                Pointer<TextureFileEntry>(frame + 0x4c)->name = GetPackFile2(readBGFile->data, 0x29ef10 /* "dunenter.img" */, 0);
                CTextureManager_DeleteTextureBlock(0x1c75870, int8_t(dEnterMenu().textureBlock));
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x40);
                w.dunEnterTexture = CTextureManager_GetTexture2(0x1c75870, 0x29ef20 /* "dunenter" */, int8_t(dEnterMenu().textureBlock));
                w.dunEnterFloorTexture = CTextureManager_GetTexture2(0x1c75870, 0x29ef30 /* "kaisou" */, int8_t(dEnterMenu().textureBlock));
                InitMenuMesSet(7, GetPackFile2(readBGFile->data, 0x29ef38 /* "dunlog.bin" */, 0));
                commonMenuMes2().mesId = -1;
                ClsMes_MakeMesWin(0x1da2350, 10);
                dEnterMenu().loaded = 1;
                dEnterMenu().shown = 0;
                at_104698(0x29ef50 /* "tex enter end \n" */);
            }
            else
                w.dunEnterLoadFrame++;
            if (dEnterMenu().loaded)
                dEnterMenu().frame++;
            if (!dEnterMenu().loaded)
                return -1;
            if (int(dEnterMenu().frame) < 31)
                return -1;
            dEnterMenu().mode = 0;
            dEnterMenu().frame = 0;
            if (int8_t(dEnterMenu().lastFloor) < 0)
                return -1;
            dEnterMenu().mode = 2;
            dEnterMenu().picked = dEnterMenu().lastFloor;
            return 1;
        }
        int cursor = int8_t(dEnterMenu().cursor);
        int top = int8_t(dEnterMenu().top);
        if (!CGamePad_Down(0x1cbc540, 4096))
        {
            if (!CGamePad_Down(0x1cbc540, 16384))
            {
                if (!CGamePad_Down(0x1cbc540, 8202))
                {
                    if (CGamePad_Down(0x1cbc540, 32773))
                    {
                        dEnterMenu().top -= 5;
                        dEnterMenu().cursor -= 5;
                    }
                }
                else
                {
                    dEnterMenu().top += 5;
                    dEnterMenu().cursor += 5;
                }
            }
            else
            {
                dEnterMenu().cursor++;
                int top2 = int8_t(dEnterMenu().top);
                if (top2 + 4 < int8_t(dEnterMenu().cursor))
                    dEnterMenu().top = top2 + 1;
            }
        }
        else
        {
            dEnterMenu().cursor--;
            int top3 = int8_t(dEnterMenu().top);
            if (int8_t(dEnterMenu().cursor) < top3)
                dEnterMenu().top = top3 - 1;
        }
        if (int8_t(dEnterMenu().top) < 0 || int8_t(dEnterMenu().cursor) < 0)
        {
            dEnterMenu().cursor = 0;
            dEnterMenu().top = 0;
        }
        int n = int8_t(dEnterMenu().floors) - 1;
        if (n < int8_t(dEnterMenu().cursor))
        {
            dEnterMenu().cursor = n;
            dEnterMenu().top = int8_t(dEnterMenu().cursor) - 4;
            if (int8_t(dEnterMenu().top) < 0)
                dEnterMenu().top = 0;
        }
        int n2 = int8_t(dEnterMenu().floors) - 1;
        if (n2 < int8_t(dEnterMenu().cursor))
            dEnterMenu().cursor = n2;
        int floors = int8_t(dEnterMenu().floors);
        if (floors < 6)
        {
            int n3 = floors - 1;
            if (n3 < int8_t(dEnterMenu().cursor) || n3 < int8_t(dEnterMenu().top))
            {
                dEnterMenu().cursor = floors - 1;
                dEnterMenu().top = 0;
            }
        }
        else
        {
            int n4 = floors - 5;
            if (n4 < int8_t(dEnterMenu().top))
            {
                dEnterMenu().top = n4;
                if (int8_t(dEnterMenu().top) < 0)
                {
                    dEnterMenu().top = 0;
                    dEnterMenu().cursor = 0;
                }
            }
        }
        if (int8_t(dEnterMenu().top) < 0 || int8_t(dEnterMenu().cursor) < 0)
        {
            dEnterMenu().top = 0;
            dEnterMenu().cursor = 0;
        }
        if (abs(int8_t(dEnterMenu().top) - top) >= 5)
        {
            dEnterMenu().listY = (118.0f - 40.0f * Float(int8_t(dEnterMenu().top))).bits;
            dEnterMenu().thumbY = (122.0f + 108.0f * Float(int8_t(dEnterMenu().top)) / Float(int8_t(dEnterMenu().floors))).bits;
        }
        if (cursor != int8_t(dEnterMenu().cursor) || top != int8_t(dEnterMenu().top))
            ComMenuSePlay(0);
        if (CGamePad_Down(0x1cbc540, 64))
        {
            dEnterMenu().picked = dEnterMenu().cursor;
            dEnterMenu().mode = 2;
            ComMenuSePlay(1);
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return -1;
        ComMenuSePlay(2);
        return -1;
    }

    // void DrawDunEnterFloorName(int x, int y, int floor, int top, int bottom, int alpha): a floor's row in the
    // dungeon-entry menu, clipped to the list (MenuTextureClip): the dungeon's name (the "kaisou" texture, world.h:
    // dunEnterFloorTexture, its 112 x 28 strip by the dungeon 0x1DA8B80, the second column from the sixth) and the
    // floor's number (DrawMenuNumber), its x by the digits, the dungeon and the language (0x2941E0's offsets, 7 a
    // language); the fifth dungeon's floors by their level (BtGetFloorLevel).
    DC_ROUTINE(0x2283f0, "DrawDunEnterFloorName__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                     {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto dungeon = [&] {
            r[1].ud[0] = 0x1db0000;
            return static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        };
        switch (call.from)
        {
        case 0x228490: goto clipped;
        case 0x2284e8: goto number;
        case 0x228508: goto level;
        case 0x228590: goto language;
        case 0x2285b0: goto copy;
        case 0x2285dc: goto offsets;
        case 0x228654: goto out;
        default: break;
        }
        call.open(0x110, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[22] = r[9];
        local(0x104) = r[19].uw[0];
        r[1].ud[0] = sd(r[19].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x1c;
        local(0x108) = 0x1c;
        r[21] = {};
        r[3].ud[0] = dungeon();
        local(0x10c) = r[3].uw[0] << 5;
        r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[21].ud[0] = 0x80;
            r[2].ud[0] = sx((r[3].uw[0] - 6) << 5);
            local(0x10c) = r[2].uw[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x104);
        r[5].ud[0] = sx(call.sp() + 0x10c);
        r[6].ud[0] = sx(call.sp() + 0x108);
        r[7] = r[17];
        r[8] = r[16];
        if (call.callGuest(8, 0x22de80, 0x228490)) // MenuTextureClip
            return;
    clipped:
        r[4].ud[0] = sx(local(0x104));
        r[3].ud[0] = sx(local(0x108));
        r[2].ud[0] = sd(sx(r[4].uw[0] + r[3].uw[0])) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(local(0x10c));
            local(0xf0) = r[21].uw[0];
            local(0xf4) = r[2].uw[0];
            r[2].ud[0] = 0x70;
            local(0xf8) = 0x70;
            local(0xfc) = r[3].uw[0];
            local(0xe0) = r[20].uw[0];
            local(0xe4) = r[4].uw[0];
            local(0xe8) = r[2].uw[0];
            local(0xec) = r[3].uw[0];
            r[4].ud[0] = sx(w.dunEnterFloorTexture);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[22];
            if (call.callGuest(8, 0x22cf20, 0x2284e8)) // DrawMenu2DSprite
                return;
        }
    number:
        r[3].ud[0] = dungeon();
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(r[18].uw[0] - 1);
            if (call.callGuest(8, 0x1b77c0, 0x228508)) // BtGetFloorLevel
                return;
        }
        else
        {
            goto digits;
        }
    level:
        r[18] = r[2];
    digits:
        r[21] = {};
        r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[21].ud[0] = sx(0xfffffffa);
        r[3].ud[0] = dungeon();
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
                goto table;
        }
        r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[21].ud[0] = sx(0xfffffff4);
        r[2].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[18].ud[0]) < 100 ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[21].ud[0] = sx(0xfffffffa);
        }
        r[2].ud[0] = sd(r[18].ud[0]) < 100 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[21] = {};
            r[2].ud[0] = 6;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x22ba00, 0x228590)) // GetMenuLangFlag
                    return;
            language:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                    r[21].ud[0] = sx(r[21].uw[0] + 4);
            }
        }
    table:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2941e0);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = 3;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x2285b0))
                return;
            goto copy;
        }
        r[2].ud[0] = *Ptr<uint8_t>{call.ram, r[5].uw[0]};
        *Ptr<uint8_t>{call.ram, r[4].uw[0]} = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x22ba00, 0x2285dc)) // GetMenuLangFlag
            return;
    offsets:
        r[4].ud[0] = sx(((r[2].uw[0] << 3) - r[2].uw[0]) + call.sp());
        r[3].ud[0] = dungeon();
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[3].uw[0] + r[4].uw[0]) + 0x90)));
        r[20].ud[0] = sx(r[21].uw[0] + (r[20].uw[0] + r[3].uw[0]));
        local(0x104) = r[19].uw[0];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = sx(0x294220);
        r[7].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[7].uw[0], &r[3]);
        r[3].ud[0] = sx(local(0x108));
        r[3].ud[0] = sd(sx(r[19].uw[0] + r[3].uw[0])) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        *Ptr<uint64_t>{call.ram, call.sp()} = r[22].ud[0];
        r[4] = r[18];
        r[5] = r[20];
        r[6] = r[19];
        r[8].ud[0] = sx(w.dunEnterFloorTexture);
        r[9] = {};
        r[10] = r[17];
        r[11] = r[16];
        if (call.callGuest(8, 0x217fd0, 0x228654)) // DrawMenuNumber
            return;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x2283f0, 0x228490, 0x2284e8, 0x228508, 0x228590, 0x2285b0, 0x2285dc, 0x228654);

    // void DunEnterBoardWaku(int, int, int): the dungeon entry board's frame drawn.
    DC_ROUTINE(0x227250, "DunEnterBoardWaku__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2272c4: goto L2272c4;
        case 0x22730c: goto L22730c;
        case 0x22735c: goto L22735c;
        case 0x2273ac: goto L2273ac;
        case 0x22741c: goto L22741c;
        case 0x227458: goto L227458;
        case 0x22747c: goto L22747c;
        case 0x227488: goto L227488;
        case 0x2274e8: goto L2274e8;
        case 0x227534: goto L227534;
        case 0x227584: goto L227584;
        case 0x22763c: goto L22763c;
        case 0x22768c: goto L22768c;
        case 0x2276d4: goto L2276d4;
        default: break;
        }
        call.open(0x1b0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0;
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = 0xf8;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[18].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[17].uw[0] - 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
        r[2].ud[0] = 0xfa;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2272c4)) // DrawMenu2DSprite
            return;
    L2272c4:
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[3].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = 0x1b8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[18].uw[0] + 0x20;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[17].uw[0];
        r[2].ud[0] = 0x1cc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x22730c)) // DrawMenu2DSprite
            return;
    L22730c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x1d8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0;
        r[3].ud[0] = 0x28;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0xf8;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[18].uw[0] + 0x1ec;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[17].uw[0] - 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 0xfa;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x22735c)) // DrawMenu2DSprite
            return;
    L22735c:
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[3].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0xd8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = 0x1b8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[18].uw[0] + 0x20;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[17].uw[0] + 0xd9;
        r[2].ud[0] = 0x1cc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2273ac)) // DrawMenu2DSprite
            return;
    L2273ac:
        r[1].ud[0] = 0x1db0000;
        r[21].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
        r[1].ud[0] = sd(r[21].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[21].ud[0] = 5;
        }
        r[19].ud[0] = sx(r[18].uw[0] + 0x1fc);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
        f[2] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42d80000u, bozo::ps2f::fromInt(r[2].uw[0])), bozo::ps2f::fromInt(r[21].uw[0]));
        r[2].ud[0] = 0x42000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(r[17].uw[0]));
        f[12] = bozo::fadd(call.ctx, f[0], f[2]);
        if (call.callGuest(8, 0x1110b0, 0x22741c)) // fptosi
            return;
    L22741c:
        r[1].ud[0] = 0x1db0000;
        f[2] = dEnterMenu(call.ram).thumbY;
        f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).thumbY = f[12];
        if (call.callGuest(8, 0x1110b0, 0x227458)) // fptosi
            return;
    L227458:
        r[20] = r[2];
        r[2].ud[0] = 0x44070000;
        f[1] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(r[21].uw[0]);
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x22747c)) // fptosi
            return;
    L22747c:
        r[21] = r[2];
        goto L22748c;
        for (;;)
        {
        L227488:
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
        L22748c:
            r[3].ud[0] = sx(r[17].uw[0] + 0x98);
            r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(r[20].uw[0] + (r[21].uw[0] + 0x8))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x227488))
                return;
        }
        r[2].ud[0] = 0x60;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[2].uw[0];
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0x100);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2274e8)) // DrawMenu2DSprite
            return;
    L2274e8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0x60;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0x64;
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = 4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[19].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x4);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[21].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x227534)) // DrawMenu2DSprite
            return;
    L227534:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0x60;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0x68;
        r[4].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
        r[3].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[19].uw[0];
        r[2].ud[0] = sx((r[20].uw[0] + r[21].uw[0]) + 0x4);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x130);
        r[6].ud[0] = sx(call.sp() + 0x140);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x227584)) // DrawMenu2DSprite
            return;
    L227584:
        r[19].ud[0] = sx(r[18].uw[0] + 0x28);
        r[20].ud[0] = sx(r[17].uw[0] - 0x14);
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        r[3] = r[5];
        r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 5;
        }
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x2275b8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x100);
        r[2].ud[0] = 6;
        if (r[5].ud[0] == r[2].ud[0])
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = 0x20;
            r[3].ud[0] = 0x80;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = 0x24;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
            r[2].ud[0] = 0x23;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x150);
            r[6].ud[0] = sx(call.sp() + 0x160);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22763c)) // DrawMenu2DSprite
                return;
        L22763c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0x20;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0xa4;
            r[3].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = 0x24;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[19].uw[0] + 0x80;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[3].uw[0];
            r[2].ud[0] = 0x23;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x170);
            r[6].ud[0] = sx(call.sp() + 0x180);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22768c)) // DrawMenu2DSprite
                return;
        L22768c:
        }
        else
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[4].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[3].uw[0];
            r[3].ud[0] = 0x100;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[3].uw[0];
            r[2].ud[0] = 0x28;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x190);
            r[6].ud[0] = sx(call.sp() + 0x1a0);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x2276d4)) // DrawMenu2DSprite
                return;
        }
    L2276d4:
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x227250, 0x2272c4, 0x22730c, 0x22735c, 0x2273ac, 0x22741c, 0x227458, 0x22747c, 0x227488, 0x2274e8,
               0x227534, 0x227584, 0x22763c, 0x22768c, 0x2276d4);

    // void DunEnterBoard(int, int, int): the dungeon entry board drawn: the floors, the monsters left, the Atla got.
    DC_FUNCTION(0x227700, "DunEnterBoard__Fiii", void, DunEnterBoard, (int a0, int a1, int a2))
    {
        Frame<0x260> frame;
        World &w = world();
        uint32_t n = a0;
        Float f = Float(a0);
        int n2 = a1 + 25;
        int n3 = a1 + 239;
        int top = int8_t(dEnterMenu().top);
        int n4 = a1 + 28 - (((top << 2) + top) << 3);
        int fptosi2 = fptosi(Float(n4) - asFloat(dEnterMenu().listY));
        dEnterMenu().listY = (asFloat(dEnterMenu().listY) + Float(fptosi2 >> 2)).bits;
        if (abs(fptosi2) < 2)
            dEnterMenu().listY = Float(n4).bits;
        int fptosi3 = fptosi(asFloat(dEnterMenu().listY));
        Pointer<IntRect>(frame + 0x140)->x = 32;
        Member(IntRect, y, frame + 0x144) = 32;
        Member(IntRect, w, frame + 0x148) = 40;
        Member(IntRect, h, frame + 0x14c) = 7;
        int n5 = (((a2 << 2) + a2) << 4) >> 7;
        int fptosi4 = fptosi(32.0f + f);
        if (!dEnterMenu().top)
        {
            Pointer<IntRect>(frame + 0x180)->x = fptosi4 - 10;
            Member(IntRect, y, frame + 0x184) = 115;
            Member(IntRect, w, frame + 0x188) = 10;
            Member(IntRect, h, frame + 0x18c) = 3;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x180, frame + 0x140, n5);
            for (int i = 0; turn(i < 11); i++)
            {
                Pointer<IntRect>(frame + 0x190)->x = fptosi4;
                Member(IntRect, y, frame + 0x194) = 115;
                Member(IntRect, w, frame + 0x198) = 40;
                Member(IntRect, h, frame + 0x19c) = 3;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x190, frame + 0x140, n5);
                fptosi4 += 40;
            }
            Pointer<IntRect>(frame + 0x1a0)->x = fptosi4;
            Member(IntRect, y, frame + 0x1a4) = 115;
            Member(IntRect, w, frame + 0x1a8) = 10;
            Member(IntRect, h, frame + 0x1ac) = 3;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1a0, frame + 0x140, n5);
        }
        int n6 = n + 32;
        uint32_t clipHeight2;
        int clipV2;
        uint32_t clipY2;
        int clipHeight5;
        int clipV4;
        int clipY5;
        int clipHeight6;
        int clipV5;
        int clipY6;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            Member(DunEnterBoardFrame, clipV, frame + 0x254) = 32;
            Member(DunEnterBoardFrame, clipHeight, frame + 0x258) = 40;
            Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3;
            Float f2 = Float(n6);
            if (fptosi3 >= n3)
                break;
            if (n2 >= fptosi3 + 40)
                fptosi3 += 40;
            else
            {
                MenuTextureClip(frame + 0x25c, frame + 0x254, frame + 0x258, n2, n3);
                int clipHeight = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                int clipV = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                Pointer<IntRect>(frame + 0x150)->x = 32;
                Member(IntRect, y, frame + 0x154) = clipV;
                Member(IntRect, w, frame + 0x158) = 10;
                Member(IntRect, h, frame + 0x15c) = clipHeight;
                uint32_t clipY = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                Pointer<IntRect>(frame + 0x1b0)->x = fptosi(f2 - 10.0f);
                Member(IntRect, y, frame + 0x1b4) = clipY;
                Member(IntRect, w, frame + 0x1b8) = 10;
                Member(IntRect, h, frame + 0x1bc) = clipHeight;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1b0, frame + 0x150, n5);
                for (int i3 = 0; turn(i3 < 12); i3++)
                {
                    clipHeight2 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                    clipV2 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                    Pointer<IntRect>(frame + 0x1d0)->x = 32;
                    Member(IntRect, y, frame + 0x1d4) = clipV2;
                    Member(IntRect, w, frame + 0x1d8) = 40;
                    Member(IntRect, h, frame + 0x1dc) = clipHeight2;
                    clipY2 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                    Pointer<IntRect>(frame + 0x1c0)->x = fptosi(f2);
                    Member(IntRect, y, frame + 0x1c4) = clipY2;
                    Member(IntRect, w, frame + 0x1c8) = 40;
                    Member(IntRect, h, frame + 0x1cc) = clipHeight2;
                    DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1c0, frame + 0x1d0, n5);
                    f2 += 40.0f;
                }
                int clipHeight3 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                uint32_t clipY3 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                Pointer<IntRect>(frame + 0x1e0)->x = fptosi(f2);
                Member(IntRect, y, frame + 0x1e4) = clipY3;
                Member(IntRect, w, frame + 0x1e8) = 10;
                Member(IntRect, h, frame + 0x1ec) = clipHeight3;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1e0, frame + 0x150, n5);
                if (int8_t(dEnterMenu().floors) - 1 < i2)
                    fptosi3 += 40;
                else
                {
                    Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3 + 4;
                    DrawDunEnterFloorName(n6, Member(DunEnterBoardFrame, clipY, frame + 0x25c), i2 + 1, n2, n3, a2);
                    int dungeon = int8_t(dEnterMenu().dungeon);
                    if (i2 == Element(DunFloorCounts, counts, uint32_t((dungeon << 2) + 0x294150)) - 1)
                    {
                        int n7 = frame + 0x160;
                        uint64_t dword10 = dunEnterBoardInit().dword10;
                        *Pointer<Quad>(n7) = *Pointer<Quad>(0x2941c0);
                        *Pointer<uint64_t>(n7 + 16) = dword10;
                        int n8 = n6 + 130;
                        Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3 + 6;
                        Member(DunEnterBoardFrame, clipHeight, frame + 0x258) = 24;
                        Member(DunEnterBoardFrame, clipV, frame + 0x254) = (((dungeon << 1) + dungeon) << 3) + 32;
                        MenuTextureClip(frame + 0x25c, frame + 0x254, frame + 0x258, n2, n3);
                        int clipY4 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                        if (clipY4 < n3)
                        {
                            int clipHeight4 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                            int clipV3 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                            Pointer<IntRect>(frame + 0x200)->x = 252;
                            Member(IntRect, y, frame + 0x204) = clipV3;
                            Member(IntRect, w, frame + 0x208) = 220;
                            Member(IntRect, h, frame + 0x20c) = clipHeight4;
                            Pointer<IntRect>(frame + 0x1f0)->x = n8;
                            Member(IntRect, y, frame + 0x1f4) = clipY4;
                            Member(IntRect, w, frame + 0x1f8) = 220;
                            Member(IntRect, h, frame + 0x1fc) = clipHeight4;
                            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1f0, frame + 0x200, a2);
                        }
                    }
                    else if (dungeon < 6)
                    {
                        int i4 = n6 + 114;
                        Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3;
                        Member(DunEnterBoardFrame, clipHeight, frame + 0x258) = 32;
                        Member(DunEnterBoardFrame, clipV, frame + 0x254) = 32;
                        MenuTextureClip(frame + 0x25c, frame + 0x254, frame + 0x258, n2 - 10, n3);
                        if (int(Member(DunEnterBoardFrame, clipY, frame + 0x25c)) < n3)
                        {
                            uint32_t n9 = i2 + 0x1da8bf5;
                            uint32_t n10 = Element(DEnterMenu, maxAtla, uint32_t(i2 + 0x1da8b91)) - Element(DEnterMenu, atla, n9);
                            for (uint32_t n11 = 0; turn(int(n11) < int(n10)); n11++)
                            {
                                clipHeight5 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                                clipV4 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                                Pointer<IntRect>(frame + 0x220)->x = 72;
                                Member(IntRect, y, frame + 0x224) = clipV4;
                                Member(IntRect, w, frame + 0x228) = 32;
                                Member(IntRect, h, frame + 0x22c) = clipHeight5;
                                clipY5 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                                Pointer<IntRect>(frame + 0x210)->x = i4;
                                Member(IntRect, y, frame + 0x214) = clipY5;
                                Member(IntRect, w, frame + 0x218) = 32;
                                Member(IntRect, h, frame + 0x21c) = clipHeight5;
                                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x210, frame + 0x220, a2);
                                i4 += 26;
                            }
                            for (uint32_t n12 = 0; turn(int(n12) < *Pointer<uint8_t>(n9)); n12++)
                            {
                                clipHeight6 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                                clipV5 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                                Pointer<IntRect>(frame + 0x240)->x = 104;
                                Member(IntRect, y, frame + 0x244) = clipV5;
                                Member(IntRect, w, frame + 0x248) = 32;
                                Member(IntRect, h, frame + 0x24c) = clipHeight6;
                                clipY6 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                                Pointer<IntRect>(frame + 0x230)->x = i4;
                                Member(IntRect, y, frame + 0x234) = clipY6;
                                Member(IntRect, w, frame + 0x238) = 32;
                                Member(IntRect, h, frame + 0x23c) = clipHeight6;
                                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x230, frame + 0x240, a2);
                                i4 += 26;
                            }
                        }
                    }
                    fptosi3 += 40;
                }
            }
        }
        MenuTextureReload(int16_t(Pointer<CTexture>(w.dunEnterTexture)->group));
        int i5 = fptosi(asFloat(dEnterMenu().listY)) - 1;
        for (int i6 = 0; turn(i6 < 100); i6++)
        {
            if (i6 == Element(DunFloorCounts, counts, uint32_t((int8_t(dEnterMenu().dungeon) << 2) + 0x294150)) - 1)
                break;
            if (int8_t(dEnterMenu().floors) - 1 >= i6)
            {
                int n13 = n + 366;
                if (i5 < n3)
                    DrawGetAtoraNumBoard(i6, n13, i5, n2, n3, a2);
                i5 += 40;
            }
        }
        DunEnterBoardWaku(n, a1, a2);
    }

    // void DrawEnemyNum(int, int, int, int, int, int): a number drawn with the board's digits.
    DC_ROUTINE(0x227ec0, "DrawEnemyNum__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x227f0c: goto L227f0c;
        case 0x227f70: goto L227f70;
        case 0x227fbc: goto L227fbc;
        case 0x227f18: goto L227f18;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[22] = r[9];
        r[4] = r[17];
        if (call.callGuest(8, 0x22df00, 0x227f0c)) // GetNumberKeta
            return;
    L227f0c:
        r[16] = r[2];
        goto L227fd8;
        for (;;)
        {
        L227f18:
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0];
            r[2].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[21].ud[0] = sx(r[21].uw[0] - 0xb);
            r[23].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + 0x20);
            DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8) = 0x48;
            r[2].ud[0] = 0xc;
            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xb4);
            r[5].ud[0] = sx(call.sp() + 0xb8);
            r[6].ud[0] = sx(call.sp() + 0xbc);
            r[7] = r[19];
            r[8] = r[18];
            if (call.callGuest(8, 0x22de80, 0x227f70)) // MenuTextureClip
                return;
        L227f70:
            r[3].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc));
            r[2].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[23].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = 0xc;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
            r[4].ud[0] = sx(r[3].uw[0] - 0x1);
            r[3].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[4].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7] = r[22];
            if (call.callGuest(8, 0x22cf20, 0x227fbc)) // DrawMenu2DSprite
                return;
        L227fbc:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x227fcc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[17].ud[0] = call.ctx->lo;
            r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        L227fd8:
            r[3].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x227f18))
                return;
        }
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x227ec0, 0x227f0c, 0x227f70, 0x227fbc, 0x227f18);

    // void DrawGetAtoraNumBoard(int, int, int, int, int, int): the Atla got on a floor drawn.
    DC_FUNCTION(0x228020, "DrawGetAtoraNumBoard__Fiiiiii", void, DrawGetAtoraNumBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xc0> frame;
        World &w = world();
        Pointer<MenuClipY>(frame + 0xb4)->y = a2;
        Pointer<MenuClipV>(frame + 0xb8)->v = 32;
        Pointer<MenuClipHeight>(frame + 0xbc)->height = 36;
        if (a3 >= a2 + 36)
            return;
        if (a2 >= a4)
            return;
        MenuTextureClip(frame + 0xb4, frame + 0xb8, frame + 0xbc, a3, a4);
        int height = Pointer<MenuClipHeight>(frame + 0xbc)->height;
        int v = Pointer<MenuClipV>(frame + 0xb8)->v;
        Pointer<IntRect>(frame + 0x80)->x = 136;
        Member(IntRect, y, frame + 0x84) = v;
        Member(IntRect, w, frame + 0x88) = 43;
        Member(IntRect, h, frame + 0x8c) = height;
        int y = Pointer<MenuClipY>(frame + 0xb4)->y;
        Pointer<IntRect>(frame + 0x70)->x = a1;
        Member(IntRect, y, frame + 0x74) = y;
        Member(IntRect, w, frame + 0x78) = 43;
        Member(IntRect, h, frame + 0x7c) = height;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x70, frame + 0x80, a5);
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 8;
        int atla = Element(DEnterMenu, atla, uint32_t(a0 + 0x1da8bf5));
        int y2 = Pointer<MenuClipY>(frame + 0xb4)->y;
        if (a3 < y2)
            DrawDunNumberClip(a1 + 5, y2, a3, a4, atla, a5);
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 16;
        DrawDunNumberClip(a1 + 27, Pointer<MenuClipY>(frame + 0xb4)->y, a3, a4, Element(DEnterMenu, maxAtla, uint32_t(a0 + 0x1da8b91)), a5);
        int kills = int16_t(Element(DEnterMenu, kills, uint32_t((a0 << 1) + 0x1da8c5a)));
        int n = a1 + 54;
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 1;
        Pointer<MenuClipV>(frame + 0xb8)->v = 32;
        Pointer<MenuClipHeight>(frame + 0xbc)->height = 35;
        MenuTextureClip(frame + 0xb4, frame + 0xb8, frame + 0xbc, a3, a4);
        int y3 = Pointer<MenuClipY>(frame + 0xb4)->y;
        if (y3 < a4)
        {
            int height2 = Pointer<MenuClipHeight>(frame + 0xbc)->height;
            int v2 = Pointer<MenuClipV>(frame + 0xb8)->v;
            Pointer<IntRect>(frame + 0xa0)->x = 179;
            Member(IntRect, y, frame + 0xa4) = v2;
            Member(IntRect, w, frame + 0xa8) = 30;
            Member(IntRect, h, frame + 0xac) = height2;
            Pointer<IntRect>(frame + 0x90)->x = n;
            Member(IntRect, y, frame + 0x94) = y3;
            Member(IntRect, w, frame + 0x98) = 30;
            Member(IntRect, h, frame + 0x9c) = height2;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x90, frame + 0xa0, a5);
        }
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 16;
        int y4 = Pointer<MenuClipY>(frame + 0xb4)->y;
        if (y4 >= a4 - 4)
            return;
        DrawEnemyNum(n + 68, y4, a3, a4 - 6, kills, a5);
    }

    // void DrawDunNumberClip(int, int, int, int, int, int): a floor's number drawn, clipped.
    DC_FUNCTION(0x228270, "DrawDunNumberClip__Fiiiiii", void, DrawDunNumberClip, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x80> frame;
        Member(ArgSpills, r5, frame + 0x74) = a1;
        int n = (((a4 << 1) + a4) << 2) + 32;
        Pointer<MenuClipV>(frame + 0x78)->v = 72;
        Pointer<MenuClipHeight>(frame + 0x7c)->height = 12;
        MenuTextureClip(frame + 0x74, frame + 0x78, frame + 0x7c, a2, a3);
        int r5 = Member(ArgSpills, r5, frame + 0x74);
        if (r5 >= a3)
            return;
        int height = Pointer<MenuClipHeight>(frame + 0x7c)->height;
        int v = Pointer<MenuClipV>(frame + 0x78)->v;
        Pointer<IntRect>(frame + 0x60)->x = n;
        Member(IntRect, y, frame + 0x64) = v;
        Member(IntRect, w, frame + 0x68) = 12;
        Member(IntRect, h, frame + 0x6c) = height;
        Pointer<IntRect>(frame + 0x50)->x = a0;
        Member(IntRect, y, frame + 0x54) = r5;
        Member(IntRect, w, frame + 0x58) = 12;
        Member(IntRect, h, frame + 0x5c) = height;
        DrawMenu2DSprite(world().dunEnterTexture, frame + 0x50, frame + 0x60, a5);
    }

    // int InitDunEnterMenu(int, int, int): the dungeon-entry menu set up: its status (dunEnterStatus), the floors'
    // Atlas and kills, its background and messages read (dunEnterLoadFrame cleared).
    DC_FUNCTION(0x226110, "InitDunEnterMenu__Fiii", int, InitDunEnterMenu, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        World &w = world();
        CSaveData_QuestDungeon(w.saveDataPtr, a1, 1);
        w.dunEnterStatus = w.dunStatus;
        StartReadBG();
        int menuCalcBufAlignment = MenuCalcBufAlignment(w.readBuffer);
        dEnterMenu().dungeon = a1;
        GetPathReadDifferntLang(frame + 0x60);
        strcat(frame + 0x60, 0x29ee80);
        int n = frame + 0x60;
        at_105058(n, n);
        LoadFileBG(frame + 0x60, menuCalcBufAlignment, frame + 0xac);
        ReadBG();
        w.dunEnterLoadFrame = 0;
        dEnterMenu().textureBlock = a0;
        dEnterMenu().loaded = 0;
        dEnterMenu().shown = 1;
        dEnterMenu().frame = 0;
        dEnterMenu().mode = 1;
        dEnterMenu().lastFloor = a2;
        if (a2 >= 0)
        {
            dEnterMenu().mode = 3;
            return 1;
        }
        int n2 = -1;
        int n3 = int8_t(*Pointer<uint8_t>(a1 + w.dunEnterStatus + 17087));
        if (a1 == 5)
        {
            int counts = Element(DunFloorCounts, counts, uint32_t((a1 << 2) + 0x294150));
            if (n3 >= counts)
                n3 = counts - 1;
            at_104698(0x29ee98);
        }
        if (n3 >= 0)
            dEnterMenu().floors = n3 + 1;
        else
            dEnterMenu().floors = 1;
        for (int i = 0; turn(i < int(Element(DunFloorCounts, counts, uint32_t((a1 << 2) + 0x294150)))); i++)
        {
            int maxAtraNum = CDngStatusData_GetMaxAtraNum(w.dunEnterStatus, a1, i);
            int n4 = i + 0x1da8b91;
            Element(DEnterMenu, maxAtla, uint32_t(n4)) = maxAtraNum;
            int atraNum = CDngStatusData_GetAtraNum(w.dunEnterStatus, a1, i);
            int n5 = i + 0x1da8bf5;
            Element(DEnterMenu, atla, uint32_t(n5)) = atraNum;
            int chkKills = CDngStatusData_ChkKills(w.dunEnterStatus, a1, i);
            int n6 = (i << 1) + 0x1da8c5a;
            Element(DEnterMenu, kills, uint32_t(n6)) = chkKills;
            if (int16_t(Element(DEnterMenu, kills, uint32_t(n6))) >= 1000)
                Element(DEnterMenu, kills, uint32_t(n6)) = 999;
            if (n2 == -1 && Element(DEnterMenu, maxAtla, uint32_t(n4)) != Element(DEnterMenu, atla, uint32_t(n5)))
                n2 = i;
        }
        dEnterMenu().cursor = int8_t(dEnterMenu().floors) - 1;
        dEnterMenu().top = dEnterMenu().cursor;
        if (n2 >= 0)
        {
            dEnterMenu().cursor = n2;
            dEnterMenu().top = dEnterMenu().cursor;
        }
        int n7 = int8_t(dEnterMenu().floors) - 5;
        if (n7 < int8_t(dEnterMenu().top))
        {
            dEnterMenu().top = n7;
            if (int8_t(dEnterMenu().top) < 0)
                dEnterMenu().top = 0;
        }
        at_104698(0x29eeb0);
        at_104698(0x29eed0);
        dEnterMenu().listY = (118.0f - 40.0f * Float(int8_t(dEnterMenu().top))).bits;
        int floors = int8_t(dEnterMenu().floors);
        if (floors < 5)
            floors = 5;
        dEnterMenu().thumbY = (122.0f + 108.0f * Float(int8_t(dEnterMenu().top)) / Float(floors)).bits;
        CGamePad_SetAutoRepeat(0x1cbc540, 61455, 30, 5);
        CGamePad_MenuModeOn(0x1cbc540, 120);
        return 1;
    }

    // GetAttachVolumeForMsg(ATTACH_LIST *): a leaf (no calls).
    DC_FUNCTION(0x2260b0, "GetAttachVolumeForMsg__FP11ATTACH_LIST", int, GetAttachVolumeForMsg, (Pointer<AttachList> a0))
    {
        if (!a0)
            return 0;
        int values = 0;
        int itemId = int16_t(a0->itemId);
        if (itemId >= 91 && itemId < 95)
            values = int16_t(a0->values[itemId - 91]);
        if (itemId == 90)
            return int8_t(a0->weaponLevel);
        return values;
    }

    // ExitDunEnterMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MenuTextureReload,
    // DngActiveItemTextureCopy, DngActiveWeaponTextureCopy, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x226520, "ExitDunEnterMenu__Fv", int, ExitDunEnterMenu, ())
    {
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
        MenuTextureReload(int8_t(dEnterMenu().textureBlock));
        DngActiveItemTextureCopy();
        DngActiveWeaponTextureCopy();
        return CTextureManager_DeleteTextureBlock(0x1c75870, int8_t(dEnterMenu().textureBlock));
    }

    // DunEnterMenuLoop(): it calls rand, ReadBG, DunEnterMenuKey, DunEnterDraw, CMenuItemStep::LoopStep,
    // ExitDunEnterMenu, CMenuItemStep::CheckItemVolume.
    DC_FUNCTION(0x226590, "DunEnterMenuLoop__Fv", int, DunEnterMenuLoop, ())
    {
        at_1046f8();
        ReadBG();
        int dunEnterMenuKey = DunEnterMenuKey();
        DunEnterDraw();
        CMenuItemStep_LoopStep(0x1dabc10, 60);
        if (dunEnterMenuKey < 0)
            return dunEnterMenuKey;
        ExitDunEnterMenu();
        CMenuItemStep_CheckItemVolume(0x1dabc10);
        return int8_t(dEnterMenu().picked);
    }

    // DrawDunEnterBack(int): it calls CTextureManager::GetTexture, DrawMenu2DSprite, MGFillBox.
    DC_FUNCTION(0x228350, "DrawDunEnterBack__Fi", int, DrawDunEnterBack, (int a0))
    {
        Frame<0x30> frame;
        DrawMenu2DSprite(CTextureManager_GetTexture2(0x1c75870, 0x29ef60, -1), 0x1da6a90, 0x1da6a90, 128);
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = 0;
        Member(IntRect, w, frame + 0x28) = 10240;
        Member(IntRect, h, frame + 0x2c) = 7168;
        return MGFillBox(frame + 0x20, 10, 10, 10, ((a0 << 2) >> 7) & 255);
    }
}
