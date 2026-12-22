// The town's menu (EditMenuSelect): the cursor (a byte at 0x1D9EF58) moved by up and down within the menu's count
// (GetEditMenuMax), a sound when it moves; cancel closes (mode 15); OK takes the entry's mode (9..14 from 0x293D20) and
// opens it through a jump table (0x29E480): Atla's (InitMenuAtora1 at the map's Atla area, which it prints, and
// InitMenuAtoraSelect), 4, the editor (its parts info, three words and four halves cleared), the save, the option and
// the manual. AnalyzeBackDraw draws the analysis screen's moving background: 13 x 5 tiles of 54 sliding with a frame
// (0..269) divided by 5. EditMenuInit sets the menu up and EditMenuDraw draws it (its modes through a jump table, the
// help window sliding in). ToAnalyzeEditDraw slides into the analysis screen, AnalyzeEdit leaves it. EditMenuStart
// opens the menu (its textures loaded once the background is read), EditMenuToExit closes it and EditMenuExit drops its
// textures; AtoraSelectDraw draws Atla's select; AnalyzeEditDraw draws the analysis screen. That frame (a half), the
// menu buffer and rect, the help window's slide, message lines, remake flag and shown flag, the frame image's alpha,
// the analysis step and the analysis panels' texture left guest RAM for the native world (world.h: analyzeBackFrame,
// editMenu...); the menu's other words stay (other routines read them).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &gpHalf(const Call &call, int16_t off) { return half(call, call.gpRelative(off)); }

        constexpr uint32_t kPad = 0x1cbc540, kDown = 0x12b870, kSe = 0x22cef0;
        // The menu's mode (a gp word).
        constexpr uint32_t kTextures = 0x1c75870, kTextureDelete = 0x22d130, kSetBilinear = 0x15bc10;

        // A texture info (0x14 bytes) copied from from to to, its first four words the menu's rect (world.h:
        // editMenuGroup, editMenuRect), for MenuTextureDelete (a0 = to).
        void menuRect(const Call &call, uint32_t from, uint32_t to)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            const World &w = world();
            lq(call.ram, from, &r[3]);
            f[2] = word(call, from + 0x10);
            sq(call.ram, to, &r[3]);
            word(call, to + 0x10) = f[2];
            r[2].ud[0] = sx(world().editMenuGroup);
            word(call, to) = r[2].uw[0];
            for (uint32_t i = 0; i < 3; ++i)
            {
                r[2].ud[0] = sx(w.editMenuRect[i]);
                word(call, to + 4 + 4 * i) = r[2].uw[0];
            }
        }

        // While the icons move (world.h: editMenuShown 1 or 2) DrawMoveMenuIcon, else the screen's icon
        // (DrawMenuIcon(icon)).
        bool moveIcons(const Call &call, uint32_t icon, uint32_t moving, uint32_t still)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(world().editMenuShown));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[4].ud[0] = icon;
                    return call.callGuest(8, 0x210320, still); // DrawMenuIcon
                }
            }
            return call.callGuest(8, 0x2104f0, moving); // DrawMoveMenuIcon
        }

        // The icons' move time: + 1.0f while they move, else 0 (world.h: editMenuShownTime).
        void shownTime(const Call &call)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            World &w = world();
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuShown));
            if (r[2].ud[0] == 0)
            {
                w.editMenuShownTime = 0;
                return;
            }
            f[1] = w.editMenuShownTime;
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            w.editMenuShownTime = f[0];
        }

        // Back to the menu: sub-step 0, mode 2 (r3), returned 1.
        void backToMenu(const Call &call)
        {
            auto &r = call.ctx->r;
            World &w = world();
            w.editMenuSub = 0;
            world().editMenuMode = r[3].uw[0];
            r[3].ud[0] = 1;
            w.editMenuReturned = 1;
        }
    }

    // int EditMenuSelect(): 0. s0 the menu's count, then the menu buffer (the menus' last argument); s1 the cursor
    // before.
    DC_ROUTINE(0x2119b0, "EditMenuSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto cursor = [&] {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
        };
        const auto setCursor = [&](uint32_t v) { world().edCur.row = static_cast<uint8_t>(v); };
        const auto down = [&](uint32_t button, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = button;
            return call.callGuest(8, kDown, ret); // CGamePad::Down
        };
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x2119c8: goto counted;
        case 0x2119e8: goto up;
        case 0x211a34: goto downPressed;
        case 0x211a90: goto moved;
        case 0x211aa4: goto cancel;
        case 0x211ab8: goto cancelled;
        case 0x211ae0: goto ok;
        case 0x211b28: goto chosen;
        case 0x211b6c: case 0x211bfc: case 0x211c0c: case 0x211c88: case 0x211cb0: case 0x211cd4:
            target = call.from;
            goto jump;
        case 0x211b94: goto atlaArea;
        case 0x211bc0: goto printed;
        case 0x211bd8: goto atla1;
        case 0x211be4: goto atlaSelect;
        case 0x211c38: goto loaded;
        case 0x211c4c: goto clear;
        case 0x211ca8: goto out;
        case 0x211ccc: goto out;
        case 0x211d20: goto out;
        default: break;
        }
        call.open(0x60, saves);
        if (call.callGuest(8, 0x2102e0, 0x2119c8)) // GetEditMenuMax
            return;
    counted:
        r[16] = r[2];
        r[1].ud[0] = 0x1da0000;
        r[17].ud[0] = cursor();
        if (down(0x9000, 0x2119e8)) // up
            return;
    up:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(static_cast<uint32_t>(cursor()) - 1);
            setCursor(r[2].uw[0]);
            r[2].ud[0] = cursor();
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] - 1);
                setCursor(r[2].uw[0]);
            }
        }
        if (down(0x6000, 0x211a34)) // down
            return;
    downPressed:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(static_cast<uint32_t>(cursor()) + 1);
            setCursor(r[2].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] - 1);
            r[2].ud[0] = sx(static_cast<uint32_t>(cursor()) - 1);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1da0000;
                setCursor(0);
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = cursor();
        if (r[17].ud[0] != r[2].ud[0])
        {
            r[4] = {};
            if (call.callGuest(8, kSe, 0x211a90)) // ComMenuSePlay
                return;
        }
    moved:
        if (down(0x20, 0x211aa4)) // cancel
            return;
    cancel:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 2;
            if (call.callGuest(8, kSe, 0x211ab8))
                return;
        cancelled:
            r[2].ud[0] = 0xf;
            world().editMenuMode = 0xf;
            world().editMenuSub = 0;
            goto out;
        }
        if (down(0x40, 0x211ae0)) // OK
            return;
    ok:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(0x293d20);
        r[4].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, ((static_cast<uint32_t>(cursor()) << 2) + call.sp()) + 0x30));
        world().editMenuMode = r[2].uw[0];
        r[4].ud[0] = 1;
        if (call.callGuest(8, kSe, 0x211b28))
            return;
    chosen:
        world().editMenuSub = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        r[16].ud[0] = sx(w.editMenuBuffer);
        r[2].ud[0] = sx(world().editMenuMode);
        r[4].ud[0] = sx(r[2].uw[0] - 9);
        r[1].ud[0] = r[4].ud[0] < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29e480);
        r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
            return;
    jump:
        switch (target)
        {
        case 0x211b6c: goto atla;
        case 0x211bfc: goto mode4;
        case 0x211c0c: goto edit;
        case 0x211c88: goto save;
        case 0x211cb0: goto option;
        case 0x211cd4: goto manual;
        default: break;
        }
        call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
        return;
    atla:
        r[3].ud[0] = sx(call.sp() + 0x48);
        dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x76b8));
        word(call, call.sp() + 0x48) = world().editMenuGroup;
        r[2].ud[0] = sx(w.editMenuRect[0]);
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        r[4].ud[0] = sx(world().mapNo);
        if (call.callGuest(8, 0x22bd10, 0x211b94)) // GetNowMapTransAtraMap
            return;
    atlaArea:
        if (sd(r[2].ud[0]) < 0)
            r[2] = {};
        else
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] == 0)
                r[2] = {};
        }
        r[3].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29e460); // "now atra load area = %d\n"
        r[5] = r[2];
        if (call.callGuest(8, 0x104698, 0x211bc0)) // printf
            return;
    printed:
        r[4].ud[0] = 2;
        r[5].ud[0] = sx(world().edNowMap);
        r[6].ud[0] = sx(call.sp() + 0x48);
        r[7] = r[16];
        if (call.callGuest(8, 0x21a130, 0x211bd8)) // InitMenuAtora1
            return;
    atla1:
        r[4].ud[0] = sx(world().edNowMap);
        if (call.callGuest(8, 0x21a440, 0x211be4)) // InitMenuAtoraSelect
            return;
    atlaSelect:
        r[2].ud[0] = 1;
        world().editMenuShown = 1;
        world().editMenuShownTime = 0;
        w.editMenuMesRemake = 1;
        goto out;
    mode4:
        r[2].ud[0] = 4;
        world().editMenuMode = 4;
        goto out;
    edit:
        r[2].ud[0] = sx(0x1d19bf0);
        w.edPartsInfo = r[2].uw[0];
        r[4].ud[0] = sx(w.edPartsInfo);
        if (r[4].ud[0] == 0) // never: the parts info is a fixed place
        {
            r[5] = {};
            r[6].ud[0] = sx(world().saveDataPtr);
            r[7].ud[0] = 1;
            if (call.callGuest(8, 0x19a3f0, 0x211c38)) // CEditPartsInfo::Load
                return;
        }
    loaded:
        r[2].ud[0] = 1;
        world().editMenuSub = 1;
        r[4] = {};
        goto clears;
        for (;;)
        {
        clear:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(0x1d9ef60 + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        clears:
            r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x211c4c))
                return;
        }
        world().editMenuAnalyzeSpeed = 0;
        w.analyzeBackFrame = 0;
        w.editMenuAnalyzeStep = 0;
        world().editMenuReturned = 0;
        goto out;
    save:
        world().editMenuReturned = 0;
        r[4].ud[0] = 1;
        world().editMenuShown = 1;
        w.editMenuMesRemake = 1;
        r[5].ud[0] = sx(w.editMenuRect[0]);
        r[6] = r[16];
        if (call.callGuest(8, 0x21fb10, 0x211ca8)) // InitMenuSave
            return;
        goto out;
    option:
        r[4].ud[0] = 1;
        w.editMenuMesRemake = 1;
        world().editMenuShown = 1;
        r[5].ud[0] = sx(w.editMenuRect[0]);
        r[6] = r[16];
        if (call.callGuest(8, 0x21e4d0, 0x211ccc)) // InitMenuOption
            return;
        goto out;
    manual:
        world().editMenuReturned = 0;
        r[2].ud[0] = 1;
        world().editMenuShown = 1;
        r[2].ud[0] = 0x290000;
        r[3].ud[0] = sx(0x293d38);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = dword(call, r[3].uw[0]);
        f[0] = word(call, r[3].uw[0] + 8);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        word(call, r[4].uw[0] + 8) = f[0];
        for (const auto [at, i] : {std::pair{0x50u, 1}, {0x54u, 0}, {0x58u, 2}})
        {
            r[2].ud[0] = sx(w.editMenuRect[i]);
            word(call, call.sp() + at) = r[2].uw[0];
        }
        r[5] = r[16];
        if (call.callGuest(8, 0x233dd0, 0x211d20)) // InitMenuManual
            return;
    out:
        r[2] = {};
        call.close(0x60, saves);
    }
    DC_RESUMES(0x2119b0, 0x2119c8, 0x2119e8, 0x211a34, 0x211a90, 0x211aa4, 0x211ab8, 0x211ae0, 0x211b28, 0x211b6c,
               0x211b94, 0x211bc0, 0x211bd8, 0x211be4, 0x211bfc, 0x211c0c, 0x211c38, 0x211c4c, 0x211c88, 0x211ca8,
               0x211cb0, 0x211ccc, 0x211cd4, 0x211d20);

    // void AnalyzeBackDraw(int a, int alpha): the frame on (0..269); 13 columns from frame / 5 - 54, 54 apart, of 5
    // tiles from 60 down, 54 apart, each clipped to rows 80..284: DrawMenu2DSprite of the menu's texture (gp -
    // 0x69C8) at alpha's grey, a last.
    DC_FUNCTION(0x212110, "AnalyzeBackDraw__Fii", void, AnalyzeBackDraw, (int a, int alpha))
    {
        Frame<0x90> frame;
        World &w = world();
        w.analyzeBackFrame++;
        if (w.analyzeBackFrame >= 270)
            w.analyzeBackFrame = 0;
        int i = w.analyzeBackFrame / 5 - 54;
        int i2 = 60;
        int i3 = 0;
        int n;
        int n2;
        int n3;
        int n4;
        for (;;)
        {
            if (i3 >= 13)
                return;
            loopTurned();
            int i4 = 0;
            while (turn(i4 < 5))
            {
                n = 54;
                n2 = 0;
                if (i2 < 80)
                    n2 = 80 - i2;
                if (i2 + 54 >= 285)
                    n = 284 - i2;
                *Pointer<uint32_t>(frame + 0x80) = 54;
                *Pointer<uint32_t>(frame + 0x84) = n2;
                *Pointer<uint32_t>(frame + 0x88) = 54;
                n3 = n - n2;
                *Pointer<uint32_t>(frame + 0x8c) = n3;
                *Pointer<uint32_t>(frame + 0x70) = i;
                *Pointer<uint32_t>(frame + 0x74) = i2 + n2;
                *Pointer<uint32_t>(frame + 0x78) = 54;
                *Pointer<uint32_t>(frame + 0x7c) = n3;
                n4 = alpha & 255;
                DrawMenu2DSprite2(w.editMenuAnalyzeBar, frame + 0x70, frame + 0x80, n4, n4, n4, a);
                i4++;
                i2 += 54;
            }
            i3++;
            i += 54;
            i2 = 60;
        }
    }

    // void EditMenuInit(int *rect, int atla): the menu's pack (emenu.pak) read in the background into the menu buffer
    // (the CDataAlloc at 0x1D1B3D0's next block; the buffer after it, aligned, world.h: editMenuBuffer), the menu's
    // rectangle kept (world.h: editMenuGroup, editMenuRect), the cursor's texture (stayframe), the pad's menu mode
    // and repeat, the help window's words (its message window to make, 0x15 lines, its slide 0: world.h:
    // editMenuMesRemake, editMenuMesLines, editMenuHelpSlide), the item volumes checked. From Atla's (atla):
    // straight into its select (mode 3); else the menu (mode 1) with its entries' places (0x293CA0's x, 74 + 40 i).
    DC_FUNCTION(0x210ab0, "EditMenuInit__FPii", void, EditMenuInit, (int rect, int atla))
    {
        Frame<0x60> frame;
        World &w = world();
        StartReadBG();
        int n = edMenuBuffer().base + (edMenuBuffer().used << 4);
        w.editMenuBuffer = n + ((LoadFileBGMenuData(0x29e2f8 /* "emenu.pak" */, n) >> 4) << 4) + 16;
        w.editMenuBuffer = MenuCalcBufAlignment(w.editMenuBuffer);
        w.editMenuHelpShown = 0;
        w.editMenuGroup = *Pointer<uint32_t>(rect);
        for (uint32_t n2 = 0; n2 < 3; n2++)
            w.editMenuRect[n2] = *Pointer<uint32_t>(rect + 4 + 4 * n2);
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29e308 /* "stayframe" */, -1);
        CGamePad_MenuModeOn(kPad, 120);
        CGamePad_SetAutoRepeat(kPad, 61440, 30, 9);
        commonMenuMes2().mesId = -1;
        commonMenuMes3().mesId = -1;
        w.editMenuReturned = 1;
        w.editMenuMesRemake = 1;
        w.editMenuMesLines = 21;
        w.editMenuHelpSlide = 0;
        w.editMenuSub = 0;
        w.cursorVibeCnt = 0;
        w.editMenuShown = 0;
        w.editMenuShownTime = 0;
        CMenuItemStep_CheckItemVolume(0x1dabc10);
        if (atla)
        {
            w.editMenuHelpShown = 1;
            w.editMenuFrameAlpha = 64;
            menuIconPos().places[0].x = Float(80.0f).bits;
            menuIconPos().places[0].y = Float(52.0f).bits;
            int n3 = frame + 0x48;
            *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a2118);
            *Pointer<uint32_t>(frame + 0x48) = w.editMenuGroup;
            *Pointer<uint32_t>(frame + 0x4c) = w.editMenuRect[0];
            InitMenuAtora1(2, w.edNowMap, n3, w.editMenuBuffer);
            InitMenuAtoraSelect(w.edNowMap);
            w.editMenuMode = 3;
            commonMenuMes2().alpha = 128;
            commonMenuMes3().alpha = 128;
            return;
        }
        commonMenuMes2().alpha = 0;
        commonMenuMes3().alpha = 0;
        w.edCur.row = 0;
        w.editMenuMode = 1;
        w.editMenuFrameAlpha = 128;
        *Pointer<uint32_t>(0x2a2e74) = Float(325).bits;
        GetMainMenuRightHelpWinLangOffset(0x2a2e70, 0x2a2e74, 0x2a2e78, 0x2a2e7c);
        w.edCur.x = Float(48.0f).bits;
        w.edCur.y = Float(76.0f).bits;
        int n4 = frame + 0x50;
        Float f = asFloat(*Pointer<uint32_t>(0x293ca8));
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x293ca0);
        *Pointer<uint32_t>(n4 + 8) = f.bits;
        int i = 0;
        for (;;)
        {
            if (i >= GetEditMenuMax())
                return;
            loopTurned();
            int n5 = i << 3;
            Pointer<IconPlace>(n5 + 0x1d9ef20)->x = Float(*Pointer<int16_t>((i << 1) + (frame + 0) + 80)).bits;
            Member(IconPlace, y, uint32_t(n5 + 0x1d9ef24)) = Float((((i << 2) + i) << 3) + 74).bits;
            i++;
        }
    }

    // void EditMenuDraw(): the menu's frame (its texture reloaded, bilinear off, FrameImageDraw at gp - 0x69A8's
    // alpha), the mode's draw through a jump table (0x29E380, 22 modes), a frame counter (gp - 0x6908), the help
    // message's place (the language's offsets), and with the help shown (gp - 0x69C4): its slide (world.h:
    // editMenuHelpSlide) in to 128 by 8, or out to 0 when closing (mode 15), the window drawn, its message window
    // made when asked (world.h: editMenuMesRemake, editMenuMesLines) and stepped; bilinear back on.
    DC_ROUTINE(0x210fb0, "EditMenuDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        struct Mode
        {
            uint32_t target, draw;
        };
        static constexpr Mode kModes[] = {
            {0x211010, 0x2112c0}, // EditMenuStart
            {0x211020, 0x211780}, // EditMenuSelectDraw
            {0x211030, 0x2129c0}, // ToAnalyzeEditDraw
            {0x211040, 0x2120d0}, // AtoraMoveDraw
            {0x211050, 0x212d60}, // AnalyzeEditDraw
            {0x211060, 0x212f80}, // FromAnalyzeEditDraw
            {0x211070, 0x211eb0}, // AtoraSelectDraw
            {0x211080, 0x213080}, // EditSaveDraw
            {0x211090, 0x2131e0}, // OptionDraw
            {0x2110a0, 0x213450}, // EdMenuManualDraw
            {0x2110b0, 0x211d40}, // EditMenuToExitDraw
        };
        constexpr uint32_t kMes = 0x1da2350, kTextureReload = 0x22d0e0, kBilinear = 0x15bc10, kFptosi = 0x1110b0;
        const auto slide = [&] { return static_cast<uint64_t>(static_cast<int64_t>(w.editMenuHelpSlide)); };
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x210fc8: goto reloaded;
        case 0x210fd4: goto bilinear;
        case 0x210fe4: goto framed;
        case 0x211010: case 0x211020: case 0x211030: case 0x211040: case 0x211050: case 0x211060: case 0x211070:
        case 0x211080: case 0x211090: case 0x2110a0: case 0x2110b0:
            target = call.from;
            goto jump;
        case 0x211018: case 0x211028: case 0x211038: case 0x211048: case 0x211058: case 0x211068: case 0x211078:
        case 0x211088: case 0x211098: case 0x2110a8: case 0x2110b8:
            goto drawn;
        case 0x2110f0: goto helpReloaded;
        case 0x211100: goto msgOffset;
        case 0x211118: goto winOffset;
        case 0x211130: goto x;
        case 0x211150: goto y;
        case 0x211210: goto shown;
        case 0x211224: goto winX;
        case 0x211234: goto winY;
        case 0x211250: goto window;
        case 0x211270: goto made;
        case 0x211284: goto stepped;
        case 0x211294: goto mesDrawn;
        case 0x2112a0: goto out;
        default: break;
        }
        call.open(0x30, saves);
        r[4].ud[0] = sx(world().editMenuGroup);
        if (call.callGuest(8, kTextureReload, 0x210fc8)) // MenuTextureReload
            return;
    reloaded:
        r[4] = {};
        if (call.callGuest(8, kBilinear, 0x210fd4)) // setbilinear
            return;
    bilinear:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuFrameAlpha));
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x210fe4)) // FrameImageDraw
            return;
    framed:
        r[4].ud[0] = sx(world().editMenuMode);
        r[1].ud[0] = r[4].ud[0] < 0x16 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto drawn;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29e380);
        r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
            return;
    jump:
        if (target == 0x2110b8)
            goto drawn;
        for (const Mode &m : kModes)
            if (m.target == target)
            {
                if (call.callGuest(8, m.draw, m.target == 0x2110b0 ? 0x2110b8 : m.target + 8))
                    return;
                goto drawn;
            }
        call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
        return;
    drawn:
        world().cursorVibeCnt = world().cursorVibeCnt + 1;
        r[3].ud[0] = sx(world().cursorVibeCnt);
        r[2].ud[0] = 0x405f7e00;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
            world().cursorVibeCnt = 0;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
        if (call.callGuest(8, kTextureReload, 0x2110f0))
            return;
    helpReloaded:
        r[4].ud[0] = sx(call.sp() + 0x28);
        r[5].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x22e3c0, 0x211100)) // GetMainMenuRightHelpMsgLangOffset
            return;
    msgOffset:
        r[4].ud[0] = sx(call.gpRelative(-0x6980));
        r[5].ud[0] = sx(call.gpRelative(-0x697c));
        r[6].ud[0] = sx(call.gpRelative(-0x6978));
        r[7].ud[0] = sx(call.gpRelative(-0x6974));
        if (call.callGuest(8, 0x22e310, 0x211118)) // GetMainMenuRightHelpWinLangOffset
            return;
    winOffset:
        f[1] = gpWord(call, -0x6980);
        f[0] = bozo::ps2f::fromInt(word(call, call.sp() + 0x28));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x211130)) // __fixsfsi
            return;
    x:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).x = r[2].uw[0];
        f[1] = gpWord(call, -0x697c);
        f[0] = bozo::ps2f::fromInt(word(call, call.sp() + 0x2c));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x211150))
            return;
    y:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).y = r[2].uw[0];
        r[2].ud[0] = sx(w.editMenuHelpShown);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().editMenuMode);
            r[2].ud[0] = 0xf;
            if (r[3].ud[0] == r[2].ud[0])
            {
                w.editMenuHelpSlide = static_cast<int16_t>(static_cast<uint32_t>(slide()) - 8);
                r[2].ud[0] = slide();
                if (sd(r[2].ud[0]) < 0)
                    w.editMenuHelpSlide = 0;
                r[2].ud[0] = slide();
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).alpha = r[2].uw[0];
            }
            else
            {
                w.editMenuHelpSlide = static_cast<int16_t>(static_cast<uint32_t>(slide()) + 8);
                r[2].ud[0] = slide();
                r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                    w.editMenuHelpSlide = 0x80;
                }
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).alpha = commonMenuMes2(call.ram).alpha + 8;
                r[2].ud[0] = sx(commonMenuMes2(call.ram).alpha);
                r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes2(call.ram).alpha = 0x80;
                }
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(world().editMenuReturned));
            if (call.callGuest(8, 0x210e30, 0x211210)) // GetDrawHelpWindow
                return;
        shown:
            if (r[2].ud[0] != 0)
            {
                f[12] = gpWord(call, -0x6980);
                if (call.callGuest(8, kFptosi, 0x211224))
                    return;
            winX:
                r[16] = r[2];
                f[12] = gpWord(call, -0x697c);
                if (call.callGuest(8, kFptosi, 0x211234))
                    return;
            winY:
                r[6].ud[0] = slide();
                r[4] = r[16];
                r[5] = r[2];
                f[12] = gpWord(call, -0x6978);
                f[13] = gpWord(call, -0x6974);
                if (call.callGuest(8, 0x217a60, 0x211250)) // MenuHelpWinDraw
                    return;
            window:
                r[2].ud[0] = sx(w.editMenuMesRemake);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1da0000;
                    r[4].ud[0] = sx(kMes);
                    r[5].ud[0] = sx(w.editMenuMesLines);
                    if (call.callGuest(8, 0x150550, 0x211270)) // ClsMes::MakeMesWin
                        return;
                made:
                    w.editMenuMesRemake = r[2].uw[0];
                }
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(kMes);
                if (call.callGuest(8, 0x14dd90, 0x211284)) // ClsMes::Step
                    return;
            stepped:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(kMes);
                if (call.callGuest(8, 0x153310, 0x211294)) // ClsMes::DrawMesWin
                    return;
            }
        }
    mesDrawn:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kBilinear, 0x2112a0))
            return;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x210fb0, 0x210fc8, 0x210fd4, 0x210fe4, 0x211010, 0x211018, 0x211020, 0x211028, 0x211030, 0x211038,
               0x211040, 0x211048, 0x211050, 0x211058, 0x211060, 0x211068, 0x211070, 0x211078, 0x211080, 0x211088,
               0x211090, 0x211098, 0x2110a0, 0x2110a8, 0x2110b0, 0x2110b8, 0x2110f0, 0x211100, 0x211118, 0x211130,
               0x211150, 0x211210, 0x211224, 0x211234, 0x211250, 0x211270, 0x211284, 0x211294, 0x2112a0);

    // void ToAnalyzeEditDraw(): the slide into the analysis screen, by the sub-step (gp - 0x69A4, a frame): the
    // menu's three panels, the frame image faded out from the right (640 less 16 a frame, by 80), the moving icon,
    // the analysis background (its alpha 4 a frame to 128, its second 16 + a frame to 64), the bar (its width 20 a
    // frame to 640; past 560 AnalyzeBarDraw, whose 1 ends the slide) and its 54-wide tiles to that width; then
    // the icon moved. At the end the analysis mode (5), its step 0 (world.h: editMenuAnalyzeStep).
    DC_FUNCTION(0x2129c0, "ToAnalyzeEditDraw__Fv", void, ToAnalyzeEditDraw, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        MenuTextureReload(w.editMenuGroup);
        for (int i = 0; turn(i < 3); i++)
        {
            *Pointer<uint32_t>(frame + 0x50) = 128;
            *Pointer<uint32_t>(frame + 0x54) = ((i << 2) + i) << 4;
            *Pointer<uint32_t>(frame + 0x58) = 126;
            *Pointer<uint32_t>(frame + 0x5c) = 80;
            *Pointer<uint32_t>(frame + 0x40) = i * 181 + 86;
            *Pointer<uint32_t>(frame + 0x44) = 310;
            *Pointer<uint32_t>(frame + 0x48) = 126;
            *Pointer<uint32_t>(frame + 0x4c) = 80;
            DrawMenu2DSprite(w.editMenuAnalyzePanel, frame + 0x40, frame + 0x50, 128);
        }
        Float f = Float(int(640 - (w.editMenuSub << 4)));
        int fptosi2 = fptosi(80.0f + f);
        if (f < 0.0f)
            f = 0.0f;
        int fptosi3 = fptosi(Float(fptosi2) - f);
        if (fptosi3 < 0)
            fptosi3 = 0;
        FadeTexX(fptosi(f), fptosi3, 640, 0, 0x29e498 /* "frame_image" */, 0);
        DrawMoveMenuIcon();
        int editMenuSub = w.editMenuSub;
        int n = editMenuSub << 2;
        if (n >= 129)
            n = 128;
        int n2 = editMenuSub + 16;
        if (n2 >= 65)
            n2 = 64;
        AnalyzeBackDraw(n, n2);
        int analyzeBarDraw = 0;
        int editMenuSub2 = w.editMenuSub;
        Float f2 = Float(((editMenuSub2 << 2) + editMenuSub2) << 2);
        if (640.0f < f2)
            f2 = 640.0f;
        if (560.0f < f2)
            analyzeBarDraw = AnalyzeBarDraw();
        if (640.0f < f2)
            f2 = 640.0f;
        *Pointer<uint32_t>(frame + 0x70) = 0;
        *Pointer<uint32_t>(frame + 0x74) = 54;
        *Pointer<uint32_t>(frame + 0x78) = 32;
        *Pointer<uint32_t>(frame + 0x7c) = 24;
        *Pointer<uint32_t>(frame + 0x60) = 0;
        *Pointer<uint32_t>(frame + 0x64) = 284;
        *Pointer<uint32_t>(frame + 0x68) = fptosi(f2);
        *Pointer<uint32_t>(frame + 0x6c) = 24;
        DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x60, frame + 0x70, 128);
        for (int i2 = 117; turn(Float(i2) < f2); i2 += 181)
        {
            int fptosi4 = fptosi(f2 - Float(i2));
            if (fptosi4 >= 61)
                fptosi4 = 60;
            *Pointer<uint32_t>(frame + 0x90) = 32;
            *Pointer<uint32_t>(frame + 0x94) = 54;
            *Pointer<uint32_t>(frame + 0x98) = 54;
            *Pointer<uint32_t>(frame + 0x9c) = 15;
            *Pointer<uint32_t>(frame + 0x80) = i2;
            *Pointer<uint32_t>(frame + 0x84) = 284;
            *Pointer<uint32_t>(frame + 0x88) = fptosi4;
            *Pointer<uint32_t>(frame + 0x8c) = 15;
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x80, frame + 0x90, 128);
        }
        CalMoveFromMenuIcon();
        w.editMenuSub++;
        if (analyzeBarDraw != 1)
            return;
        w.editMenuSub = 0;
        w.editMenuAnalyzeStep = 0;
        w.editMenuMode = 5;
    }

    // int AnalyzeEdit(): 0. On button 0x60 the cancel sound, the analysis left (mode 18, its step 2: world.h:
    // editMenuAnalyzeStep).
    DC_FUNCTION(0x212f20, "AnalyzeEdit__Fv", int, AnalyzeEdit, ())
    {
        World &w = world();
        if (!CGamePad_Down(kPad, 96))
            return 0;
        ComMenuSePlay(2);
        w.editMenuMode = 18;
        w.editMenuAnalyzeStep = 2;
        return 0;
    }

    // void AnalyzeEditDraw(): the analysis screen: the menu's icon 2, the moving background, the three panels
    // ("analyzeB", world.h: editMenuAnalyzePanel), the bars, the bar strip's head ("anabar") and its tiles, each
    // drawn while the value at 0x1D9EF60 (one per tile) is above zero.
    DC_FUNCTION(0x212d60, "AnalyzeEditDraw__Fv", void, AnalyzeEditDraw, ())
    {
        Frame<0x90> frame;
        World &w = world();
        DrawMenuIcon(2);
        AnalyzeBackDraw(128, 64);
        for (int i = 0; turn(i < 3); i++)
        {
            *Pointer<uint32_t>(frame + 0x40) = 128;
            *Pointer<uint32_t>(frame + 0x44) = ((i << 2) + i) << 4;
            *Pointer<uint32_t>(frame + 0x48) = 126;
            *Pointer<uint32_t>(frame + 0x4c) = 80;
            *Pointer<uint32_t>(frame + 0x30) = i * 181 + 86;
            *Pointer<uint32_t>(frame + 0x34) = 310;
            *Pointer<uint32_t>(frame + 0x38) = 126;
            *Pointer<uint32_t>(frame + 0x3c) = 80;
            DrawMenu2DSprite(w.editMenuAnalyzePanel, frame + 0x30, frame + 0x40, 128);
        }
        AnalyzeBarDraw();
        *Pointer<uint32_t>(frame + 0x60) = 0;
        *Pointer<uint32_t>(frame + 0x64) = 54;
        *Pointer<uint32_t>(frame + 0x68) = 32;
        *Pointer<uint32_t>(frame + 0x6c) = 24;
        *Pointer<uint32_t>(frame + 0x50) = 0;
        *Pointer<uint32_t>(frame + 0x54) = 284;
        *Pointer<uint32_t>(frame + 0x58) = 640;
        *Pointer<uint32_t>(frame + 0x5c) = 24;
        DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x50, frame + 0x60, 128);
        int i2 = 117;
        int i3 = 0;
        for (;;)
        {
            if (i2 >= 640)
                return;
            loopTurned();
            int n = 640 - i2;
            if (n >= 61)
                n = 60;
            if (asFloat(*Pointer<uint32_t>((i3 << 2) + 0x1d9ef60)) > 0.0f)
            {
                *Pointer<uint32_t>(frame + 0x80) = 32;
                *Pointer<uint32_t>(frame + 0x84) = 54;
                *Pointer<uint32_t>(frame + 0x88) = 54;
                *Pointer<uint32_t>(frame + 0x8c) = 15;
                *Pointer<uint32_t>(frame + 0x70) = i2;
                *Pointer<uint32_t>(frame + 0x74) = 284;
                *Pointer<uint32_t>(frame + 0x78) = n;
                *Pointer<uint32_t>(frame + 0x7c) = 15;
                DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x70, frame + 0x80, 128);
            }
            i3++;
            i2 += 181;
        }
    }

    // void EditMenuExit(): the menu's textures dropped (its rect, from 0x293CB0's info), the texture list cleaned,
    // the pad's repeat and menu mode off.
    DC_FUNCTION(0x210da0, "EditMenuExit__Fv", void, EditMenuExit, ())
    {
        Frame<0x30> frame;
        World &w = world();
        int n = frame + 0x10;
        uint32_t n2 = n;
        Float f = asFloat(*Pointer<uint32_t>(0x293cc0));
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293cb0);
        *Pointer<uint32_t>(n2 + 16) = f.bits;
        *Pointer<uint32_t>(n2) = w.editMenuGroup;
        for (uint32_t n3 = 0; n3 < 3; n3++)
            *Pointer<uint32_t>(n2 + 4 + 4 * n3) = w.editMenuRect[n3];
        MenuTextureDelete(n);
        CTextureManager_CleanUpTextureList(kTextures);
        CGamePad_AutoRepeatOff(kPad);
        CGamePad_MenuModeOff(kPad);
    }

    // int EditMenuStart(): 0. The menu opening: its entries' x slide a quarter of the way to their places each frame
    // (the 5- or 6-entry tables at gp - 0x76C8 and gp - 0x76D0, else gp - 0x76C0), the frame image's alpha (world.h:
    // editMenuFrameAlpha) down by 4 to 64, the entries' icons drawn (the cursor's 8 left and 2 up, lit), the
    // help's alpha 7 a frame. Once the background is read (and the help not yet shown, world.h: editMenuHelpShown):
    // the menu's textures loaded (0x293CD0's info, the pack's editmenu.img), its five textures (analyzeB, anabar,
    // perbrd, vilname, viltag), Atla's messages and the menu's messages set; the help shown. After 17 frames with
    // the help shown, the select (mode 2) with the cursor at 0.
    DC_FUNCTION(0x2112c0, "EditMenuStart__Fv", int, EditMenuStart, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        // CTextureManager::GetTexture(&textures, name, group).
        int n = frame + 0xc8;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a2124));
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a2120);
        *Pointer<uint16_t>(n + 4) = n2;
        int n3 = frame + 0xd0;
        int n4 = *Pointer<uint8_t>(0x2a212c);
        *Pointer<uint32_t>(n3) = *Pointer<uint32_t>(2761000);
        *Pointer<uint8_t>(n3 + 4) = n4;
        int editMenuMax = GetEditMenuMax();
        int n5 = frame + 0xd8;
        int n6 = int16_t(*Pointer<uint16_t>(0x2a2134));
        *Pointer<uint32_t>(n5) = *Pointer<uint32_t>(0x2a2130);
        *Pointer<uint16_t>(n5 + 4) = n6;
        if (editMenuMax == 5)
        {
            for (int i = 0; turn(i < editMenuMax); i++)
            {
                int n7 = i + (frame + 0);
                *Pointer<uint8_t>(n7 + 216) = *Pointer<uint8_t>(n7 + 208);
            }
        }
        if (editMenuMax == 6)
        {
            for (int i2 = 0; turn(i2 < editMenuMax); i2++)
            {
                int n8 = i2 + (frame + 0);
                *Pointer<uint8_t>(n8 + 216) = *Pointer<uint8_t>(n8 + 200);
            }
        }
        for (int i3 = 0; turn(i3 < editMenuMax); i3++)
        {
            Pointer<IconPlace> iconPlace((i3 << 3) + 0x1d9ef20);
            Float x = asFloat(iconPlace->x);
            iconPlace->x = (x + (Float(*Pointer<uint8_t>(i3 + (frame + 0) + 216)) - x) / 4.0f).bits;
        }
        int editMenuFrameAlpha = w.editMenuFrameAlpha;
        if (editMenuFrameAlpha >= 65)
            w.editMenuFrameAlpha = editMenuFrameAlpha - 4;
        int editMenuSub = w.editMenuSub;
        int n9 = (editMenuSub << 3) - editMenuSub;
        if (n9 >= 129)
            n9 = 128;
        for (int i4 = 0; turn(i4 < GetEditMenuMax()); i4++)
        {
            int n10 = 0;
            int n11 = 0;
            int n12 = int8_t(*Pointer<uint8_t>(i4 + 0x2a20f8));
            GetMenuIconInfo(n12);
            int n13 = 0;
            if (i4 == w.edCur.row)
            {
                n11 = 8;
                n10 = 2;
                n9 = 128;
                n13 = 1;
            }
            int n14 = i4 << 3;
            int fptosi2 = fptosi(asFloat(Pointer<IconPlace>(n14 + 0x1d9ef20)->x) - Float(n11));
            DrawMainMenuIcon(fptosi2, fptosi(asFloat(Member(IconPlace, y, uint32_t(n14 + 0x1d9ef24))) - Float(n10)), n12, n13, 128, n9);
        }
        if (!ReadBGSync() && !w.editMenuHelpShown)
        {
            int i5 = 0x293cd0;
            int i6 = frame + 0x80;
            int i7 = 2;
            do
            {
                Quad quad = *Pointer<Quad>(i5);
                i5 += 16;
                i7--;
                *Pointer<Quad>(i6) = quad;
                i6 += 16;
            } while (turn(i7 > 0));
            *Pointer<uint32_t>(i6) = *Pointer<uint32_t>(i5);
            int editMenuGroup = w.editMenuGroup;
            Member(TextureFileEntry, slot, frame + 0x84) = editMenuGroup;
            Member(TextureFileEntry, slot, frame + 0x90) = editMenuGroup;
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            Pointer<TextureFileEntry>(frame + 0x8c)->name = GetPackFile2(readBGFile->data, 0x29e400 /* "editmenu.img" */, 0);
            int n15 = frame + 0xb0;
            uint32_t n16 = n15;
            Float f = asFloat(*Pointer<uint32_t>(0x293d10));
            *Pointer<Quad>(n16) = *Pointer<Quad>(0x293d00);
            *Pointer<uint32_t>(n16 + 16) = f.bits;
            *Pointer<uint32_t>(n16) = w.editMenuGroup;
            for (uint32_t n17 = 0; n17 < 3; n17++)
                *Pointer<uint32_t>(n16 + 4 + 4 * n17) = w.editMenuRect[n17];
            MenuTextureDelete(n15);
            CTextureManager_CleanUpTextureList(kTextures);
            CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x80);
            w.editMenuAnalyzePanel = CTextureManager_GetTexture2(kTextures, 0x29e410, w.editMenuGroup);
            w.editMenuAnalyzeBar = CTextureManager_GetTexture2(kTextures, 0x29e420, w.editMenuGroup);
            w.perBrdTexture = CTextureManager_GetTexture2(kTextures, 0x29e428, w.editMenuGroup);
            w.atoraVilName = CTextureManager_GetTexture2(kTextures, 0x29e430, -1);
            w.atoraVilTag = CTextureManager_GetTexture2(kTextures, 0x29e438, -1);
            w.atoraMesFile = GetPackFile2(readBGFile->data, 0x29e440 /* "atrames.bin" */, 0);
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29e450 /* "allmenu.mes" */, 0));
            w.editMenuHelpShown = 1;
        }
        w.editMenuSub++;
        if (int(w.editMenuSub) < 17)
            return 0;
        if (!w.editMenuHelpShown)
            return 0;
        w.editMenuMode = 2;
        w.edCur.row = 0;
        w.editMenuSub = 0;
        return 0;
    }

    // int EditMenuToExit(): the menu closing: the frame image's alpha (world.h: editMenuFrameAlpha) up by 3 to 128,
    // two message alphas down by 9 to 0, the entries' x a quarter of the way to -220 each frame; after 22 frames the
    // two map words at 0x1D19BD0 set to -1, the menu left (EditMenuExit) and 1 returned, else 0.
    DC_FUNCTION(0x211d60, "EditMenuToExit__Fv", int, EditMenuToExit, ())
    {
        World &w = world();
        w.editMenuFrameAlpha += 3;
        if (w.editMenuFrameAlpha >= 129)
            w.editMenuFrameAlpha = 128;
        *Pointer<uint32_t>(0x1da3a24) -= 9;
        if (int(*Pointer<uint32_t>(0x1da3a24)) < 0)
            *Pointer<uint32_t>(0x1da3a24) = 0;
        *Pointer<uint32_t>(0x1da51e4) -= 9;
        if (int(*Pointer<uint32_t>(0x1da51e4)) < 0)
            *Pointer<uint32_t>(0x1da51e4) = 0;
        for (int i = 0; turn(i < GetEditMenuMax()); i++)
        {
            Pointer<IconPlace> iconPlace((i << 3) + 0x1d9ef20);
            Float x = asFloat(iconPlace->x);
            iconPlace->x = (x + (-220.0f - x) / 4.0f).bits;
        }
        w.editMenuSub++;
        if (int(w.editMenuSub) < 22)
            return 0;
        w.editMenuSub = 0;
        w.editMenuStatus.mode = -1;
        w.editMenuStatus.part = -1;
        EditMenuExit();
        return 1;
    }

    // void AtoraSelectDraw(): with the background read, the help shown (world.h: editMenuHelpShown); Atla's select
    // drawn, and the moving icon while shown (gp - 0x6988 1 or 2) or without Atla's event.
    DC_FUNCTION(0x211eb0, "AtoraSelectDraw__Fv", void, AtoraSelectDraw, ())
    {
        World &w = world();
        if (!w.editMenuHelpShown && !ReadBGSync())
            w.editMenuHelpShown = 1;
        DrawMenuAtoraSelect();
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2 || editMenuShown == 1)
        {
            DrawMoveMenuIcon();
            return;
        }
        if (GetMenuAtraEventFlag())
            return;
        DrawMoveMenuIcon();
    }

    // void DrawMoveMenuIcon(): the menu's icons (GetEditMenuMax of them) as they move: each one's alpha by the mode
    // (128 in mode 2; 128 - 8 x the sub-step in modes 9..15; 8 x it in 16..21; else as left, within 0..128), its icon
    // (the byte at gp - 0x76F8 + i) prepared, the cursor's one raised (6 left, 2 up, full alpha, lit) and drawn at
    // its place (0x1D9EF20 + 8 i).
    DC_FUNCTION(0x2104f0, "DrawMoveMenuIcon__Fv", void, DrawMoveMenuIcon, ())
    {
        World &w = world();
        int editMenuMax = GetEditMenuMax();
        int i = 0;
        int n = 0;
        for (;;)
        {
            if (i >= editMenuMax)
                return;
            loopTurned();
            int editMenuMode = w.editMenuMode;
            if (editMenuMode == 2)
                n = 128;
            if (editMenuMode >= 9 && editMenuMode < 16)
                n = 128 - (w.editMenuSub << 3);
            if (editMenuMode >= 16 && editMenuMode < 22)
                n = w.editMenuSub << 3;
            if (n < 0)
                n = 0;
            if (n >= 129)
                n = 128;
            int n2 = *Pointer<int8_t>(i + 0x2a20f8);
            GetMenuIconInfo(n2);
            int n3 = 0;
            int n4 = 0;
            int n5 = 0;
            if (i == w.edCur.row)
            {
                n4 = 6;
                n3 = 2;
                n = 128;
                n5 = 1;
            }
            int n6 = i << 3;
            int fptosi2 = fptosi(asFloat(Pointer<IconPlace>(n6 + 0x1d9ef20)->x) - Float(n4));
            DrawMainMenuIcon(fptosi2, fptosi(asFloat(Member(IconPlace, y, uint32_t(n6 + 0x1d9ef24))) - Float(n3)), n2, n5, 128, n);
            i++;
        }
    }

    // int AtoraSelect(): Atla's select. While the icons move (world.h: editMenuShown 1 away, 2 back) it waits for them
    // (away: mode 3; back: mode 2, the cursor on the first entry and its place set); else its keys: 100 goes back
    // (mode 16, the icons moving back), 10 and 110 end it (1). The move's time and sub-step count while they move.
    DC_FUNCTION(0x211f40, "AtoraSelect__Fv", int, AtoraSelect, ())
    {
        World &w = world();
        int n = 0;
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2)
        {
            if (CalMoveToMenuIcon())
            {
                w.editMenuMode = 2;
                w.edCur.row = 0;
                w.edCur.x = Float((w.edCur.row << 4) + 48).bits;
                int row = w.edCur.row;
                w.edCur.y = Float((((row << 2) + row) << 3) + 76).bits;
            }
        }
        else if (editMenuShown == 1)
        {
            if (CalMoveFromMenuIcon())
            {
                w.editMenuMode = 3;
                w.editMenuShown = 0;
                w.editMenuShownTime = 0;
            }
        }
        else
        {
            int menuAtoraSelectKey = MenuAtoraSelectKey();
            if (menuAtoraSelectKey)
            {
                if (menuAtoraSelectKey == 100)
                {
                    w.editMenuMode = 16;
                    w.editMenuShown = 2;
                    w.editMenuShownTime = 0;
                }
                else if (menuAtoraSelectKey == 10 || menuAtoraSelectKey == 110)
                    n = 1;
            }
        }
        if (w.editMenuShown)
        {
            w.editMenuShownTime = (asFloat(w.editMenuShownTime) + 1.0f).bits;
            w.editMenuSub++;
            return n;
        }
        w.editMenuShownTime = 0;
        w.editMenuSub = 0;
        return n;
    }

    // void ToAnalyzeEdit(): on any button the analysis screen's bars start (gp - 0x6990 2) and the slide steps 4.
    DC_FUNCTION(0x212d10, "ToAnalyzeEdit__Fv", void, ToAnalyzeEdit, ())
    {
        World &w = world();
        if (!CGamePad_AllOn(kPad))
            return;
        w.editMenuAnalyzeSpeed = 2;
        w.editMenuSub += 4;
    }

    // void FromAnalyzeEditDraw(): the icons moving, the background sliding out (128 - 10 x the sub-step, at least 0).
    DC_FUNCTION(0x212f80, "FromAnalyzeEditDraw__Fv", void, FromAnalyzeEditDraw, ())
    {
        DrawMoveMenuIcon();
        int editMenuSub = world().editMenuSub;
        int n = 128 - (((editMenuSub << 2) + editMenuSub) << 1);
        if (n < 0)
            n = 0;
        AnalyzeBackDraw(n, 64);
    }

    // void FromAnalyzeEdit(): the icons moved back; after 16 sub-steps the menu again (mode 2, world.h:
    // editMenuReturned 1), the cursor on the third entry and its place set.
    DC_FUNCTION(0x212fd0, "FromAnalyzeEdit__Fv", void, FromAnalyzeEdit, ())
    {
        World &w = world();
        CalMoveToMenuIcon();
        w.editMenuSub++;
        if (int(w.editMenuSub) < 16)
            return;
        w.editMenuSub = 0;
        w.editMenuReturned = 1;
        w.edCur.row = 2;
        w.edCur.x = Float((w.edCur.row << 4) + 48).bits;
        int row = w.edCur.row;
        w.edCur.y = Float((((row << 2) + row) << 3) + 76).bits;
        w.editMenuMode = 2;
    }

    // void EditSaveDraw(): the save screen (0x2203D0 of 0x29E498), bilinear off, the icons moving or the save's icon.
    DC_FUNCTION(0x213080, "EditSaveDraw__Fv", void, EditSaveDraw, ())
    {
        DrawMenuSave(0x29e498 /* "frame_image" */);
        setbilinear(0);
        int editMenuShown = world().editMenuShown;
        if (editMenuShown != 2 && editMenuShown != 1)
        {
            DrawMenuIcon(3);
            return;
        }
        DrawMoveMenuIcon();
    }

    // void OptionDraw(): the option screen, bilinear off, the icons moving or the option's icon.
    DC_FUNCTION(0x2131e0, "OptionDraw__Fv", void, OptionDraw, ())
    {
        DrawMenuOption();
        setbilinear(0);
        int editMenuShown = world().editMenuShown;
        if (editMenuShown != 2 && editMenuShown != 1)
        {
            DrawMenuIcon(4);
            return;
        }
        DrawMoveMenuIcon();
    }

    // void EdMenuManualDraw(): the manual, bilinear off, the icons moving or the manual's icon.
    DC_FUNCTION(0x213450, "EdMenuManualDraw__Fv", void, EdMenuManualDraw, ())
    {
        MenuManualDraw();
        setbilinear(0);
        int editMenuShown = world().editMenuShown;
        if (editMenuShown != 2 && editMenuShown != 1)
        {
            DrawMenuIcon(5);
            return;
        }
        DrawMoveMenuIcon();
    }

    // void EditSaveKey(): the save screen's keys. While the icons move: away (world.h: editMenuShown 1) its end the
    // screen's start (shown 0), back (2) s0 its end; their time counts. Then MenuSaveKey and, once its effect faded
    // out, the icons back (2) and, when back, the menu again (mode 2, sub-step 0, world.h: editMenuReturned 1).
    DC_FUNCTION(0x213100, "EditSaveKey__Fv", void, EditSaveKey, ())
    {
        World &w = world();
        int editMenuShown = w.editMenuShown;
        int calMoveToMenuIcon = 0;
        if (editMenuShown == 2)
            calMoveToMenuIcon = CalMoveToMenuIcon();
        else if (editMenuShown == 1)
        {
            calMoveToMenuIcon = CalMoveFromMenuIcon();
            if (calMoveToMenuIcon)
            {
                w.editMenuShown = 0;
                w.editMenuShownTime = 0;
            }
        }
        if (!w.editMenuShown)
            w.editMenuShownTime = 0;
        else
            w.editMenuShownTime = (asFloat(w.editMenuShownTime) + 1.0f).bits;
        MenuSaveKey();
        if (!SaveMenuEffectFadeOut())
            return;
        w.editMenuShown = 2;
        if (!calMoveToMenuIcon)
            return;
        w.editMenuSub = 0;
        w.editMenuMode = 2;
        w.editMenuReturned = 1;
    }

    // void EdOptionSelect(): the option screen's keys, as EditSaveKey's; the menu again only when the option menu's
    // keys (0x21E9B0) also ended.
    DC_FUNCTION(0x213250, "EdOptionSelect__Fv", void, EdOptionSelect, ())
    {
        World &w = world();
        int calMoveToMenuIcon = 0;
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2)
            calMoveToMenuIcon = CalMoveToMenuIcon();
        else if (editMenuShown == 1)
        {
            calMoveToMenuIcon = CalMoveFromMenuIcon();
            if (calMoveToMenuIcon)
            {
                w.editMenuShown = 0;
                w.editMenuShownTime = 0;
            }
        }
        if (!w.editMenuShown)
            w.editMenuShownTime = 0;
        else
            w.editMenuShownTime = (asFloat(w.editMenuShownTime) + 1.0f).bits;
        int menuOptionKey = MenuOptionKey();
        if (!OptionMenuFadeOutStart())
            return;
        w.editMenuShown = 2;
        if (!calMoveToMenuIcon)
            return;
        if (!menuOptionKey)
            return;
        w.editMenuSub = 0;
        w.editMenuMode = 2;
        w.editMenuReturned = 1;
    }

    // int EdMenuManualKey(): 0. The manual's keys, as EditSaveKey's; the icons back once the manual's mode is 1, the
    // menu again when also the manual's keys (0x234530) ended.
    DC_FUNCTION(0x213350, "EdMenuManualKey__Fv", int, EdMenuManualKey, ())
    {
        World &w = world();
        int calMoveToMenuIcon = 0;
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2)
            calMoveToMenuIcon = CalMoveToMenuIcon();
        else if (editMenuShown == 1)
        {
            calMoveToMenuIcon = CalMoveFromMenuIcon();
            if (calMoveToMenuIcon)
            {
                w.editMenuShown = 0;
                w.editMenuShownTime = 0;
            }
        }
        if (!w.editMenuShown)
            w.editMenuShownTime = 0;
        else
            w.editMenuShownTime = (asFloat(w.editMenuShownTime) + 1.0f).bits;
        int menuManualKey = MenuManualKey();
        if (GetNowManualMenuMode() != 1)
            return 0;
        w.editMenuShown = 2;
        if (!calMoveToMenuIcon)
            return 0;
        if (!menuManualKey)
            return 0;
        w.editMenuSub = 0;
        w.editMenuMode = 2;
        w.editMenuReturned = 1;
        return 0;
    }

    // bool AnalyzeBarDraw(): the analysis screen's three bars. Of the town's 24 parts (CEditPartsInfo::GetPartsInfo)
    // those there count (f20), those complete (f21, CheckComplete) and their six places each (f22, the ones used: r16);
    // with the save's 128 elements set the bars are: what is placed (r18 + r16, per cent of f20 + f22), what is
    // complete (per cent of f20) and the requests (AnalyzeRequestPer), each 144 pixels at 100%. Each bar grows
    // (0x1D9EF60's three floats) by 2 + 2 * the speed-up (2 on a button, world.h: editMenuAnalyzeSpeed) up to its
    // value, one at a time: the next only once this one is near its end (gp - 0x7C94's factor). The bar's body and top
    // (gp - 0x7F30's factor, at most 8), its shine (gp - 0x7F80's), its per cent in digits (GetNumberKeta) and the "%"
    // sign, all from "anabar" (world.h: editMenuAnalyzeBar). True when the third bar reached its value.
    DC_FUNCTION(0x212320, "AnalyzeBarDraw__Fv", int, AnalyzeBarDraw, ())
    {
        Frame<0x160> frame;
        World &w = world();
        Float f = 0.0f;
        Float f2 = 0.0f;
        Float f3 = 0.0f;
        int i = 0;
        int i2 = 0;
        int n;
        for (int i3 = 0; turn(i3 < 24); i3++)
        {
            Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(w.edPartsInfo, i3));
            if (partsInfo && int(partsInfo->totalCount) > 0)
            {
                f += 1.0f;
                if (partsInfo->inUse)
                {
                    i2++;
                    if (CEditPartsInfo_CheckComplete(w.edPartsInfo, i3))
                        f2 += 1.0f;
                }
                for (int i4 = 0; turn(i4 < 6); i4++)
                {
                    n = (i4 << 5) + partsInfo.address;
                    if (int(*Pointer<uint32_t>(n + 36)) < 0)
                        break;
                    f3 += 1.0f;
                    if (*Pointer<uint32_t>(n + 44))
                        i++;
                }
            }
        }
        Pointer<SaveElemData> elemData(CSaveData_GetElemData(w.saveDataPtr, w.edNowMap));
        for (int i5 = 0; turn(i5 < 128); i5++)
        {
            if (int16_t(elemData->chips[i5]) >= 0)
                i++;
        }
        int fptosi2 = fptosi(f + f3);
        if (fptosi2 <= 0)
            *Pointer<uint32_t>(frame + 0x140) = 0;
        else
            *Pointer<uint32_t>(frame + 0x140) = (100.0f * Float(i2 + i) / Float(fptosi2)).bits;
        if (fptosi(f) <= 0)
            *Pointer<uint32_t>(frame + 0x144) = 0;
        else
            *Pointer<uint32_t>(frame + 0x144) = (100.0f * f2 / f).bits;
        *Pointer<uint32_t>(frame + 0x148) = AnalyzeRequestPer().bits;
        for (int i6 = 0; turn(i6 < 3); i6++)
        {
            Pointer<AnalyzeBarDrawFrame> analyzeBarDrawFrame((i6 << 2) + (frame + 0));
            Float f4 = 144.0f * asFloat(analyzeBarDrawFrame->percents[0]) / 100.0f;
            int n2 = analyzeBarDrawFrame.address + 336;
            *Pointer<uint32_t>(n2) = f4.bits;
            if (f4 > 144.0f)
                *Pointer<uint32_t>(n2) = 0x43100000;
        }
        int i7 = 0;
        int i8 = -61;
        int n6;
        int n7;
        int n8;
        for (int i9 = 0; turn(i9 < 3); i9++)
        {
            i8 += 181;
            if (i9 != i7)
                break;
            int n3 = i9 << 2;
            int n4 = n3 + 0x1d9ef60;
            *Pointer<uint32_t>(n4) = (asFloat(*Pointer<uint32_t>(n4)) + (2.0f + 2.0f * Float(w.editMenuAnalyzeSpeed))).bits;
            Float lengths = asFloat(Pointer<AnalyzeBarDrawFrame>(n3 + (frame + 0))->lengths[0]);
            if (lengths < asFloat(*Pointer<uint32_t>(n4)))
                *Pointer<uint32_t>(n4) = lengths.bits;
            Float f5 = asFloat(*Pointer<uint32_t>(n4));
            Float f6 = asFloat(*Pointer<uint32_t>(0x2a18c0)) * f5;
            if (8.0f < f6)
                f6 = 8.0f;
            int fptosi3 = fptosi(286.0f - f5);
            *Pointer<uint32_t>(frame + 0xb0) = 0;
            int n5 = i9 << 4;
            *Pointer<uint32_t>(frame + 0xb4) = n5 + 8;
            *Pointer<uint32_t>(frame + 0xb8) = 54;
            *Pointer<uint32_t>(frame + 0xbc) = 7;
            fptosi(f5);
            *Pointer<uint32_t>(frame + 0xa0) = i8;
            *Pointer<uint32_t>(frame + 0xa4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xa8) = 54;
            *Pointer<uint32_t>(frame + 0xac) = fptosi(f5);
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0xa0, frame + 0xb0, 128);
            *Pointer<uint32_t>(frame + 0xd0) = 0;
            *Pointer<uint32_t>(frame + 0xd4) = n5;
            *Pointer<uint32_t>(frame + 0xd8) = 54;
            *Pointer<uint32_t>(frame + 0xdc) = 8;
            *Pointer<uint32_t>(frame + 0xc0) = i8;
            *Pointer<uint32_t>(frame + 0xc4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xc8) = 54;
            *Pointer<uint32_t>(frame + 0xcc) = fptosi(f6);
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0xc0, frame + 0xd0, 128);
            Float f7 = asFloat(*Pointer<uint32_t>(n4));
            Float f8 = asFloat(*Pointer<uint32_t>(0x2a1870)) * f7;
            if (f7 > 0.0f)
            {
                *Pointer<uint32_t>(frame + 0xf0) = 86;
                *Pointer<uint32_t>(frame + 0xf4) = 54;
                *Pointer<uint32_t>(frame + 0xf8) = 10;
                *Pointer<uint32_t>(frame + 0xfc) = 9;
                *Pointer<uint32_t>(frame + 0xe0) = i8 + 54;
                *Pointer<uint32_t>(frame + 0xe4) = fptosi(Float(fptosi3) + f8);
                *Pointer<uint32_t>(frame + 0xe8) = 10;
                *Pointer<uint32_t>(frame + 0xec) = fptosi(Float(284 - fptosi3) - f8);
                DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0xe0, frame + 0xf0, 128);
            }
            int fptosi4 = fptosi(100.0f * asFloat(*Pointer<uint32_t>(n4)) / 144.0f);
            int fptosi5 = fptosi4;
            Float percents = asFloat(Pointer<AnalyzeBarDrawFrame>(n3 + (frame + 0))->percents[0]);
            if (percents < Float(fptosi4))
                fptosi5 = fptosi(percents);
            int i10 = i8 + 27;
            int numberKeta = GetNumberKeta(fptosi5);
            while (turn(numberKeta))
            {
                n6 = fptosi5 % 10;
                n7 = (((n6 << 1) + n6) << 2) + n6;
                n8 = 111;
                if (n6 >= 9)
                {
                    n7 = 0;
                    n8 = 94;
                }
                *Pointer<uint32_t>(frame + 0x110) = n7;
                *Pointer<uint32_t>(frame + 0x114) = n8;
                *Pointer<uint32_t>(frame + 0x118) = 13;
                *Pointer<uint32_t>(frame + 0x11c) = 17;
                *Pointer<uint32_t>(frame + 0x100) = i10;
                *Pointer<uint32_t>(frame + 0x104) = fptosi3 - 30;
                *Pointer<uint32_t>(frame + 0x108) = 16;
                *Pointer<uint32_t>(frame + 0x10c) = 24;
                DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x100, frame + 0x110, 140);
                fptosi5 = fptosi5 / 10;
                numberKeta--;
                i10 -= 13;
            }
            *Pointer<uint32_t>(frame + 0x130) = 13;
            *Pointer<uint32_t>(frame + 0x134) = 94;
            *Pointer<uint32_t>(frame + 0x138) = 13;
            *Pointer<uint32_t>(frame + 0x13c) = 17;
            *Pointer<uint32_t>(frame + 0x120) = i8 + 40;
            *Pointer<uint32_t>(frame + 0x124) = fptosi3 - 30;
            *Pointer<uint32_t>(frame + 0x128) = 15;
            *Pointer<uint32_t>(frame + 0x12c) = 19;
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x120, frame + 0x130, 128);
            if (asFloat(*Pointer<uint32_t>(0x2a1b5c)) * lengths <= asFloat(*Pointer<uint32_t>(n4)))
                i7++;
        }
        return asFloat(*Pointer<uint32_t>(0x1d9ef68)) == asFloat(*Pointer<uint32_t>(frame + 0x158));
    }

    // bool CalMoveFromMenuIcon(): the menu's icons back: the chosen one (mode - 9) to its place (0x293C80's halves),
    // the others to 0x293C98's x at their own height; each a quarter of the way a frame (0x1D9EF20's x and y floats),
    // set there once within 4 pixels. True once every icon is there.
    DC_FUNCTION(0x2106b0, "CalMoveFromMenuIcon__Fv", int, CalMoveFromMenuIcon, ())
    {
        Frame<0xc0> frame;
        int i = 0;
        int n = frame + 0xa0;
        uint64_t n2 = *Pointer<uint64_t>(0x293c90);
        int n3 = *Pointer<int16_t>(0x293c98);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293c80);
        *Pointer<uint64_t>(n + 16) = n2;
        *Pointer<uint16_t>(n + 24) = n3;
        int editMenuMax = GetEditMenuMax();
        int n5;
        int fptosi2;
        for (int i2 = 0; turn(i2 < editMenuMax); i2++)
        {
            int i3 = 0;
            if (i2 == world().editMenuMode - 9)
            {
                int n4 = (i2 << 2) + (frame + 0);
                n5 = *Pointer<int16_t>(n4 + 160);
                fptosi2 = *Pointer<int16_t>(n4 + 162);
            }
            else
            {
                n5 = *Pointer<int16_t>(frame + 0xb8);
                fptosi2 = fptosi(asFloat(Member(IconPlace, y, uint32_t((i2 << 3) + 0x1d9ef24))));
            }
            int n6 = i2 << 3;
            int n7 = n6 + 0x1d9ef20;
            uint32_t n8 = n7;
            Float f = asFloat(*Pointer<uint32_t>(n8));
            Float f2 = Float(n5) - f;
            *Pointer<uint32_t>(n8) = (f + f2 / 4.0f).bits;
            int abs2 = abs(fptosi(f2));
            uint32_t n9 = n7;
            uint32_t n10 = n5;
            if (Float(abs2) < 4.0f)
            {
                *Pointer<uint32_t>(n9) = Float(int(n10)).bits;
                i3 = 1;
            }
            int n11 = n6 + 0x1d9ef24;
            uint32_t n12 = n11;
            Float f3 = asFloat(*Pointer<uint32_t>(n12));
            Float f4 = Float(fptosi2) - f3;
            *Pointer<uint32_t>(n12) = (f3 + f4 / 4.0f).bits;
            int abs3 = abs(fptosi(f4));
            uint32_t n13 = n11;
            uint32_t n14 = fptosi2;
            if (Float(abs3) < 4.0f)
            {
                *Pointer<uint32_t>(n13) = Float(int(n14)).bits;
                i3++;
            }
            if (i3 >= 2)
                i++;
        }
        if (i >= editMenuMax)
            return 1;
        return 0;
    }

    // int GetDrawHelpWindow(int shown): the help window shown, except in Atla's select, the analysis (9, 3, 0x10)
    // while Atla's event is on (GetMenuAtraEventFlag): then 0.
    DC_FUNCTION(0x210e30, "GetDrawHelpWindow__Fi", int, GetDrawHelpWindow, (int shown))
    {
        int editMenuMode = world().editMenuMode;
        if (editMenuMode != 9 && editMenuMode != 3 && editMenuMode != 16)
            return shown;
        if (GetMenuAtraEventFlag())
            return 0;
        return shown;
    }

    // int EditMenuLoop(): one frame of the town's menu: the background reads served (ReadBG), the mode's routine
    // through a jump table (0x29E320, 22 modes: the select, Atla's move and select, the analysis' way in, screen and
    // way out, the save, option and manual screens, the exit), then the menu drawn. Returns the routine's result
    // where it has one, else 0.
    DC_ROUTINE(0x210ea0, "EditMenuLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        struct Mode
        {
            uint32_t target, routine;
            bool result;
        };
        static constexpr Mode kModes[] = {
            {0x210ee4, 0x2119b0, true},  // EditMenuSelect
            {0x210ef8, 0x212d10, false}, // ToAnalyzeEdit
            {0x210f08, 0x2120e0, true},  // AtoraMove
            {0x210f1c, 0x212f20, true},  // AnalyzeEdit
            {0x210f30, 0x211f40, true},  // AtoraSelect
            {0x210f44, 0x212fd0, false}, // FromAnalyzeEdit
            {0x210f54, 0x213100, false}, // EditSaveKey
            {0x210f64, 0x213250, false}, // EdOptionSelect
            {0x210f74, 0x213350, false}, // EdMenuManualKey
            {0x210f84, 0x211d60, true},  // EditMenuToExit
        };
        uint32_t target = 0;
        for (const Mode &m : kModes)
        {
            if (call.from == m.target)
            {
                target = m.target;
                goto jump;
            }
            if (call.from == m.target + 8)
            {
                if (m.result)
                    r[16] = r[2];
                goto draw;
            }
        }
        switch (call.from)
        {
        case 0x210eb4: goto read;
        case 0x210f90: goto draw;
        case 0x210f98: goto out;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x13ece0, 0x210eb4)) // ReadBG
            return;
    read:
        r[16] = {};
        r[4].ud[0] = sx(world().editMenuMode);
        r[1].ud[0] = r[4].ud[0] < 0x16 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29e320);
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
        jump:
            if (target != 0x210f90)
            {
                for (const Mode &m : kModes)
                    if (m.target == target)
                    {
                        if (call.callGuest(8, m.routine, m.target + 8))
                            return;
                        if (m.result)
                            r[16] = r[2];
                        goto draw;
                    }
                call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
                return;
            }
        }
    draw:
        if (call.callGuest(8, 0x210fb0, 0x210f98)) // EditMenuDraw
            return;
    out:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x210ea0, 0x210eb4, 0x210ee4, 0x210eec, 0x210ef8, 0x210f00, 0x210f08, 0x210f10, 0x210f1c, 0x210f24,
               0x210f30, 0x210f38, 0x210f44, 0x210f4c, 0x210f54, 0x210f5c, 0x210f64, 0x210f6c, 0x210f74, 0x210f7c,
               0x210f84, 0x210f8c, 0x210f90, 0x210f98);

    // float AnalyzeRequestPer(): the town's residents' requests met, as a rate (0..1).
    DC_FUNCTION(0x212270, "AnalyzeRequestPer__Fv", Float, AnalyzeRequestPer, ())
    {
        World &w = world();
        Pointer<EditPartsInfo> edPartsInfo(w.edPartsInfo);
        Float f = Float(int(edPartsInfo->goalCount));
        if (f < 1.0f)
            return Float(100.0f);
        Float f2 = 0.0f;
        for (int i = 0; turn(i < 24); i++)
        {
            if (edPartsInfo->requests[i])
                f2 += 1.0f;
        }
        Float f3 = 100.0f * f2 / f;
        if (f3 < 100.0f)
            return f3;
        return Float(100.0f);
    }

    // GetEditMenuIconPos(int, int *): it calls GetEditMenuMax.
    DC_FUNCTION(0x2103f0, "GetEditMenuIconPos__FiPi", int, GetEditMenuIconPos, (int a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        int n = frame + 0x38;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a2104));
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a2100);
        *Pointer<uint16_t>(n + 4) = n2;
        int n3 = frame + 0x40;
        int n4 = *Pointer<uint8_t>(0x2a210c);
        *Pointer<uint32_t>(n3) = *Pointer<uint32_t>(0x2a2108);
        Member(GetEditMenuIconPosFrame, fiveXs[4], uint32_t(n3 + 4)) = n4;
        int n5 = frame + 0x48;
        int n6 = int16_t(*Pointer<uint16_t>(0x2a2114));
        *Pointer<uint32_t>(n5) = *Pointer<uint32_t>(0x2a2110);
        *Pointer<uint16_t>(n5 + 4) = n6;
        int editMenuMax = GetEditMenuMax();
        if (editMenuMax == 5)
        {
            for (int i = 0; turn(i < editMenuMax); i++)
            {
                Pointer<GetEditMenuIconPosFrame> getEditMenuIconPosFrame(i + (frame + 0));
                getEditMenuIconPosFrame->iconXs[0] = getEditMenuIconPosFrame->fiveXs[0];
            }
        }
        if (editMenuMax == 6)
        {
            for (int i2 = 0; turn(i2 < editMenuMax); i2++)
            {
                Pointer<GetEditMenuIconPosFrame> getEditMenuIconPosFrame2(i2 + (frame + 0));
                getEditMenuIconPosFrame2->iconXs[0] = getEditMenuIconPosFrame2->sixXs[0];
            }
        }
        a1->x = Pointer<GetEditMenuIconPosFrame>(a0 + (frame + 0))->iconXs[0];
        a1->y = (((a0 << 2) + a0) << 3) + 74;
        return editMenuMax;
    }

    // CalMoveToMenuIcon(): it calls GetEditMenuMax, GetEditMenuIconPos, fptosi, abs.
    DC_FUNCTION(0x2108f0, "CalMoveToMenuIcon__Fv", int, CalMoveToMenuIcon, ())
    {
        Frame<0x90> frame;
        int i = 0;
        int editMenuMax = GetEditMenuMax();
        for (int i2 = 0; turn(i2 < editMenuMax); i2++)
        {
            int i3 = 0;
            GetEditMenuIconPos(i2, frame + 0x88);
            int n = i2 << 3;
            Pointer<IconPlace> iconPlace(n + 0x1d9ef20);
            Float x = asFloat(iconPlace->x);
            Float f = Float(int(*Pointer<uint32_t>(frame + 0x88))) - x;
            iconPlace->x = (x + f / 4.0f).bits;
            if (Float(abs(fptosi(f))) < 2.0f)
            {
                iconPlace->x = Float(int(*Pointer<uint32_t>(frame + 0x88))).bits;
                i3 = 1;
            }
            int n2 = frame + 0x8c;
            int n3 = n + 0x1d9ef24;
            Float y = asFloat(Member(IconPlace, y, uint32_t(n3)));
            Float f2 = Float(int(*Pointer<uint32_t>(n2))) - y;
            Member(IconPlace, y, uint32_t(n3)) = (y + f2 / 4.0f).bits;
            if (Float(abs(fptosi(f2))) < 2.0f)
            {
                Member(IconPlace, y, uint32_t(n3)) = Float(int(*Pointer<uint32_t>(n2))).bits;
                i3++;
            }
            if (i3 >= 2)
                i++;
        }
        if (i >= editMenuMax)
            return 1;
        return 0;
    }

    // EditMenuSelectDraw(): it calls DrawMoveMenuIcon, GetEditMenuMax, GetMenuIconInfo, DrawMenuWaku, fptosi,
    // DrawMenuObjectVibe, ClsMes::MakeMesWin.
    DC_FUNCTION(0x211780, "EditMenuSelectDraw__Fv", void, EditMenuSelectDraw, ())
    {
        World &w = world();
        DrawMoveMenuIcon();
        int editMenuMax = GetEditMenuMax();
        int row = w.edCur.row;
        Float f = 48.0f + 16.0f * Float(row);
        if (editMenuMax == 6)
        {
            int n = int8_t(row);
            if (n == editMenuMax - 2)
                f -= 16.0f;
            if (n == editMenuMax - 1)
                f -= 48.0f;
        }
        if (editMenuMax == 5 && int8_t(row) == editMenuMax - 1)
            f -= 32.0f;
        Float f2 = 76.0f + 40.0f * Float(row);
        Float x = asFloat(w.edCur.x);
        w.edCur.x = (x + (f - x) / 4.0f).bits;
        Float y = asFloat(w.edCur.y);
        w.edCur.y = (y + (f2 - y) / 3.0f).bits;
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(int8_t(*Pointer<uint8_t>(w.edCur.row + 0x2a20f8))));
        DrawMenuWaku(18.0f + f, f2 - 15.0f, menuIconInfo->iconWidth + 74, 40, 0, w.stayTexture, 128);
        int fptosi2 = fptosi(asFloat(w.edCur.x));
        DrawMenuObjectVibe(fptosi2, fptosi(asFloat(w.edCur.y)), 1, 64);
        commonMenuMes2().fitToText = 0;
        int n2 = int16_t(*Pointer<uint16_t>(menuIconInfo.address + 36));
        if (commonMenuMes2().mesId == n2)
            return;
        ClsMes_MakeMesWin(0x1da2350, n2);
    }

    // EditMenuToExitDraw(): it calls DrawMoveMenuIcon.
    DC_FUNCTION(0x211d40, "EditMenuToExitDraw__Fv", void, EditMenuToExitDraw, ())
    {
        DrawMoveMenuIcon();
    }

    // AtoraMoveDraw(): a leaf (no calls).
    DC_FUNCTION(0x2120d0, "AtoraMoveDraw__Fv", void, AtoraMoveDraw, ())
    {

    }

    // AtoraMove(): it calls EditMenuExit.
    DC_FUNCTION(0x2120e0, "AtoraMove__Fv", int, AtoraMove, ())
    {
        EditMenuExit();
        world().editMenuStatus.mode = 3;
        return 1;
    }
}
