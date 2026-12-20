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
        r[2].ud[0] = sx((static_cast<uint32_t>(cursor()) << 2) + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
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
        r[2].ud[0] = sx((r[4].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[2].ud[0] = dword(call, call.gpRelative(-0x76b8));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = sx(world().editMenuGroup);
        word(call, call.sp() + 0x48) = r[2].uw[0];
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
    clear:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(0x1d9ef60 + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    clears:
        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x211c4c))
                return;
            goto clear;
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
    DC_ROUTINE(0x212110, "AnalyzeBackDraw__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto frame = [&] { return static_cast<uint64_t>(static_cast<int64_t>(w.analyzeBackFrame)); };
        switch (call.from)
        {
        case 0x212188: goto column;
        case 0x212194: goto tile;
        case 0x212218: goto drawn;
        default: break;
        }
        call.open(0x90, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[3].ud[0] = sx(static_cast<uint32_t>(frame()) + 1);
        w.analyzeBackFrame = static_cast<int16_t>(r[3].uw[0]);
        r[3].ud[0] = sd(frame()) < 270 ? 1 : 0;
        if (r[3].ud[0] == 0)
            w.analyzeBackFrame = 0;
        r[4].ud[0] = frame();
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], 5);
        r[3].ud[0] = call.ctx->lo;
        r[16].ud[0] = sx(r[3].uw[0] - 0x36);
        r[17].ud[0] = 0x3c;
        r[18] = {};
        goto columns;
    column:
        r[19] = {};
        goto tiles;
    tile:
        r[4].ud[0] = 0x36;
        r[5] = {};
        r[1].ud[0] = sd(r[17].ud[0]) < 80 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x50;
            r[5].ud[0] = sx(0x50 - r[17].uw[0]);
        }
        r[2].ud[0] = sx(r[17].uw[0] + 0x36);
        r[1].ud[0] = sd(r[2].ud[0]) < 285 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x11c;
            r[4].ud[0] = sx(0x11c - r[17].uw[0]);
        }
        r[3].ud[0] = 0x36;
        local(0x80) = 0x36;
        local(0x84) = r[5].uw[0];
        local(0x88) = 0x36;
        r[4].ud[0] = sx(r[4].uw[0] - r[5].uw[0]);
        local(0x8c) = r[4].uw[0];
        local(0x70) = r[16].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
        local(0x74) = r[2].uw[0];
        local(0x78) = 0x36;
        local(0x7c) = r[4].uw[0];
        r[7].ud[0] = r[20].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(world().editMenuAnalyzeBar);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[10] = r[21];
        if (call.callGuest(8, 0x22cf90, 0x212218)) // DrawMenu2DSprite (coloured)
            return;
    drawn:
        r[19].ud[0] = sx(r[19].uw[0] + 1);
        r[17].ud[0] = sx(r[17].uw[0] + 0x36);
    tiles:
        r[3].ud[0] = sd(r[19].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212194))
                return;
            goto tile;
        }
        r[18].ud[0] = sx(r[18].uw[0] + 1);
        r[16].ud[0] = sx(r[16].uw[0] + 0x36);
        r[17].ud[0] = 0x3c;
    columns:
        r[3].ud[0] = sd(r[18].ud[0]) < 13 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212188))
                return;
            goto column;
        }
        call.close(0x90, saves);
    }
    DC_RESUMES(0x212110, 0x212188, 0x212194, 0x212218);

    // void EditMenuInit(int *rect, int atla): the menu's pack (emenu.pak) read in the background into the menu buffer
    // (the CDataAlloc at 0x1D1B3D0's next block; the buffer after it, aligned, world.h: editMenuBuffer), the menu's
    // rectangle kept (world.h: editMenuGroup, editMenuRect), the cursor's texture (stayframe), the pad's menu mode
    // and repeat, the help window's words (its message window to make, 0x15 lines, its slide 0: world.h:
    // editMenuMesRemake, editMenuMesLines, editMenuHelpSlide), the item volumes checked. From Atla's (atla):
    // straight into its select (mode 3); else the menu (mode 1) with its entries' places (0x293CA0's x, 74 + 40 i).
    DC_ROUTINE(0x210ab0, "EditMenuInit__FPii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x210ad4: goto reading;
        case 0x210b00: goto read;
        case 0x210b20: goto aligned;
        case 0x210b64: goto textured;
        case 0x210b7c: goto menuMode;
        case 0x210b98: goto repeat;
        case 0x210be4: goto checked;
        case 0x210c44: goto atla1;
        case 0x210c50: goto atlaSelect;
        case 0x210cc8: goto helpPlaced;
        case 0x210d08: goto entry;
        case 0x210d6c: goto counted;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x13ecc0, 0x210ad4)) // StartReadBG
            return;
    reading:
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMenuBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(edMenuBuffer(call.ram).base);
        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29e2f8); // "emenu.pak"
        r[5] = r[18];
        if (call.callGuest(8, 0x22bab0, 0x210b00)) // LoadFileBGMenuData
            return;
    read:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0] + 0x10);
        w.editMenuBuffer = r[2].uw[0];
        r[4].ud[0] = sx(w.editMenuBuffer);
        if (call.callGuest(8, 0x22bc00, 0x210b20)) // MenuCalcBufAlignment
            return;
    aligned:
        w.editMenuBuffer = r[2].uw[0];
        w.editMenuHelpShown = 0;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        world().editMenuGroup = r[2].uw[0];
        for (uint32_t i = 0; i < 3; ++i)
        {
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 4 + 4 * i));
            w.editMenuRect[i] = r[2].uw[0];
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e308); // "stayframe"
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x210b64)) // CTextureManager::GetTexture
            return;
    textured:
        world().stayTexture = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x210b7c)) // CGamePad::MenuModeOn
            return;
    menuMode:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x12b560, 0x210b98)) // CGamePad::SetAutoRepeat
            return;
    repeat:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 1;
        world().editMenuReturned = 1;
        w.editMenuMesRemake = 1;
        r[2].ud[0] = 0x15;
        w.editMenuMesLines = 0x15;
        w.editMenuHelpSlide = 0;
        world().editMenuSub = 0;
        world().cursorVibeCnt = 0;
        world().editMenuShown = 0;
        world().editMenuShownTime = 0;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(0x1dabc10);
        if (call.callGuest(8, 0x235720, 0x210be4)) // CMenuItemStep::CheckItemVolume
            return;
    checked:
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.editMenuHelpShown = 1;
            r[2].ud[0] = 0x40;
            w.editMenuFrameAlpha = 0x40;
            r[2].ud[0] = 0x42a00000;
            r[1].ud[0] = 0x1da0000;
            menuIconPos(call.ram).x0 = 0x42a00000; // 80.0f
            r[2].ud[0] = 0x42500000;
            menuIconPos(call.ram).y0 = 0x42500000; // 52.0f
            r[6].ud[0] = sx(call.sp() + 0x48);
            r[2].ud[0] = dword(call, call.gpRelative(-0x76d8));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[2].ud[0] = sx(world().editMenuGroup);
            word(call, call.sp() + 0x48) = r[2].uw[0];
            r[2].ud[0] = sx(w.editMenuRect[0]);
            word(call, call.sp() + 0x4c) = r[2].uw[0];
            r[4].ud[0] = 2;
            r[5].ud[0] = sx(world().edNowMap);
            r[7].ud[0] = sx(w.editMenuBuffer);
            if (call.callGuest(8, 0x21a130, 0x210c44)) // InitMenuAtora1
                return;
        atla1:
            r[4].ud[0] = sx(world().edNowMap);
            if (call.callGuest(8, 0x21a440, 0x210c50)) // InitMenuAtoraSelect
                return;
        atlaSelect:
            r[3].ud[0] = 3;
            world().editMenuMode = 3;
            r[3].ud[0] = 0x80;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).alpha = 0x80;
            commonMenuMes3(call.ram).alpha = 0x80;
            goto out;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).alpha = 0;
        commonMenuMes3(call.ram).alpha = 0;
        world().edCur.row = 0;
        r[2].ud[0] = 1;
        world().editMenuMode = 1;
        r[2].ud[0] = 0x80;
        w.editMenuFrameAlpha = 0x80;
        r[2].ud[0] = 0x145;
        f[0] = bozo::ps2f::fromInt(0x145);
        gpWord(call, -0x697c) = f[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6980));
        r[5].ud[0] = sx(call.gpRelative(-0x697c));
        r[6].ud[0] = sx(call.gpRelative(-0x6978));
        r[7].ud[0] = sx(call.gpRelative(-0x6974));
        if (call.callGuest(8, 0x22e310, 0x210cc8)) // GetMainMenuRightHelpWinLangOffset
            return;
    helpPlaced:
        r[2].ud[0] = 0x42400000;
        r[1].ud[0] = 0x1da0000;
        world().edCur.x = 0x42400000; // 48.0f
        r[2].ud[0] = 0x42980000;
        world().edCur.y = 0x42980000; // 76.0f
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = sx(0x293ca0);
        r[3].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = word(call, r[4].uw[0] + 8);
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, r[3].uw[0] + 8) = f[0];
        r[16] = {};
        goto count;
    entry:
        r[2].ud[0] = sx((r[16].uw[0] << 1) + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0x50}));
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(0x1d9ef20 + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx((((r[16].uw[0] << 2) + r[16].uw[0]) << 3) + 0x4a);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = sx(0x1d9ef24 + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    count:
        if (call.callGuest(8, 0x2102e0, 0x210d6c)) // GetEditMenuMax
            return;
    counted:
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x210d08))
                return;
            goto entry;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x210ab0, 0x210ad4, 0x210b00, 0x210b20, 0x210b64, 0x210b7c, 0x210b98, 0x210be4, 0x210c44, 0x210c50,
               0x210cc8, 0x210d08, 0x210d6c);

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
        r[2].ud[0] = sx((r[4].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[2].ud[0] = sx(world().cursorVibeCnt + 1);
        world().cursorVibeCnt = r[2].uw[0];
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
        word(call, kMes) = r[2].uw[0];
        f[1] = gpWord(call, -0x697c);
        f[0] = bozo::ps2f::fromInt(word(call, call.sp() + 0x2c));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x211150))
            return;
    y:
        r[1].ud[0] = 0x1da0000;
        word(call, kMes + 4) = r[2].uw[0];
        r[2].ud[0] = sx(w.editMenuHelpShown);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().editMenuMode);
            r[2].ud[0] = 0xf;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(slide()) - 8);
                w.editMenuHelpSlide = static_cast<int16_t>(r[2].uw[0]);
                r[2].ud[0] = slide();
                if (sd(r[2].ud[0]) < 0)
                    w.editMenuHelpSlide = 0;
                r[2].ud[0] = slide();
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).alpha = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(slide()) + 8);
                w.editMenuHelpSlide = static_cast<int16_t>(r[2].uw[0]);
                r[2].ud[0] = slide();
                r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                    w.editMenuHelpSlide = 0x80;
                }
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes2(call.ram).alpha + 8);
                commonMenuMes2(call.ram).alpha = r[2].uw[0];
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
    DC_ROUTINE(0x2129c0, "ToAnalyzeEditDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kSprite = 0x22cf20, kFptosi = 0x1110b0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = width;
            local(at + 0xc) = height;
        };
        const auto sprite = [&](uint32_t texture, uint32_t to, uint32_t from, uint32_t ret) {
            r[4].ud[0] = sx(texture);
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = sx(call.sp() + from);
            return call.callGuest(8, kSprite, ret);
        };
        // f20 = 640 when beyond it.
        const auto clamp = [&] {
            r[2].ud[0] = 0x44200000;
            f[0] = 0x44200000; // 640.0f
            const bool lt = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(lt);
            if (lt)
                f[20] = f[0];
        };
        switch (call.from)
        {
        case 0x2129e0: goto reloaded;
        case 0x2129ec: goto panel;
        case 0x212a48: goto panelDrawn;
        case 0x212a8c: goto right;
        case 0x212ac4: goto left;
        case 0x212ae0: goto faded;
        case 0x212b04: goto faded2;
        case 0x212b0c: goto icon;
        case 0x212b40: goto back;
        case 0x212ba4: goto bar;
        case 0x212bfc: goto barWidth;
        case 0x212c20: goto barDrawn;
        case 0x212c2c: goto tile;
        case 0x212c44: goto tileWidth;
        case 0x212c9c: goto tileDrawn;
        case 0x212cc4: goto moved;
        default: break;
        }
        call.open(0xa0, saves);
        local(0) = f[20];
        r[4].ud[0] = sx(world().editMenuGroup);
        if (call.callGuest(8, 0x22d0e0, 0x2129e0)) // MenuTextureReload
            return;
    reloaded:
        r[16] = {};
        goto panels;
    panel:
        r[7].ud[0] = 0x80;
        r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
        r[4].ud[0] = 0x7e;
        r[3].ud[0] = 0x50;
        rect(0x50, 0x80, r[2].uw[0], 0x7e, 0x50);
        r[2].ud[0] = 0xb5;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], 0xb5);
        r[2].ud[0] = sx(r[2].uw[0] + 0x56);
        rect(0x40, r[2].uw[0], 0x136, 0x7e, 0x50);
        r[2].ud[0] = 0x136;
        if (sprite(w.editMenuAnalyzePanel, 0x40, 0x50, 0x212a48))
            return;
    panelDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    panels:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2129ec))
                return;
            goto panel;
        }
        r[3].ud[0] = 0x280;
        r[2].ud[0] = sx(world().editMenuSub << 4);
        r[2].ud[0] = sx(0x280 - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42a00000;
        f[0] = 0x42a00000; // 80.0f
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, kFptosi, 0x212a8c))
            return;
    right:
        r[16] = r[2];
        f[0] = 0;
        {
            const bool lt = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(lt);
            if (lt)
                f[20] = f[0];
        }
        f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (call.callGuest(8, kFptosi, 0x212ac4))
            return;
    left:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
            r[16] = {};
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x212ae0))
            return;
    faded:
        r[4] = r[2];
        r[5] = r[16];
        r[6].ud[0] = 0x280;
        r[7] = {};
        r[2].ud[0] = 0x2a0000;
        r[8].ud[0] = sx(0x29e498); // "frame_image"
        r[9] = {};
        if (call.callGuest(8, 0x22d9f0, 0x212b04)) // FadeTexX
            return;
    faded2:
        if (call.callGuest(8, 0x2104f0, 0x212b0c)) // DrawMoveMenuIcon
            return;
    icon:
        r[2].ud[0] = sx(world().editMenuSub);
        r[4].ud[0] = sx(r[2].uw[0] << 2);
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[4].ud[0] = 0x80;
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        r[1].ud[0] = sd(r[5].ud[0]) < 65 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x212110, 0x212b40)) // AnalyzeBackDraw
            return;
    back:
        r[16] = {};
        r[3].ud[0] = sx(world().editMenuSub);
        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 2);
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        clamp();
        r[2].ud[0] = 0x440c0000;
        f[0] = 0x440c0000; // 560.0f
        {
            const bool lt = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(lt);
            if (!lt)
                goto barClamped;
        }
        if (call.callGuest(8, 0x212320, 0x212ba4)) // AnalyzeBarDraw
            return;
    bar:
        r[16] = r[2];
    barClamped:
        clamp();
        rect(0x70, 0, 0x36, 0x20, 0x18);
        local(0x60) = 0;
        r[2].ud[0] = 0x11c;
        local(0x64) = 0x11c;
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x212bfc))
            return;
    barWidth:
        local(0x68) = r[2].uw[0];
        r[2].ud[0] = 0x18;
        local(0x6c) = 0x18;
        r[7].ud[0] = 0x80;
        if (sprite(world().editMenuAnalyzeBar, 0x60, 0x70, 0x212c20))
            return;
    barDrawn:
        r[17].ud[0] = 0x75;
        goto tiles;
    tile:
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[20], f[0]);
        if (call.callGuest(8, kFptosi, 0x212c44))
            return;
    tileWidth:
        r[1].ud[0] = sd(r[2].ud[0]) < 61 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[2].ud[0] = 0x3c;
        r[3].ud[0] = 0x36;
        r[4].ud[0] = 0xf;
        rect(0x90, 0x20, 0x36, 0x36, 0xf);
        r[3].ud[0] = 0x11c;
        rect(0x80, r[17].uw[0], 0x11c, r[2].uw[0], 0xf);
        r[7].ud[0] = 0x80;
        if (sprite(world().editMenuAnalyzeBar, 0x80, 0x90, 0x212c9c))
            return;
    tileDrawn:
        r[17].ud[0] = sx(r[17].uw[0] + 0xb5);
    tiles:
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        {
            const bool lt = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(lt);
            if (lt)
            {
                if (call.checkpoint(32, 0x212c2c))
                    return;
                goto tile;
            }
        }
        if (call.callGuest(8, 0x2106b0, 0x212cc4)) // CalMoveFromMenuIcon
            return;
    moved:
        r[3].ud[0] = sx(world().editMenuSub + 1);
        world().editMenuSub = r[3].uw[0];
        r[3].ud[0] = 1;
        if (r[16].ud[0] == r[3].ud[0])
        {
            world().editMenuSub = 0;
            w.editMenuAnalyzeStep = 0;
            r[3].ud[0] = 5;
            world().editMenuMode = 5;
        }
        f[20] = local(0);
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x2129c0, 0x2129e0, 0x2129ec, 0x212a48, 0x212a8c, 0x212ac4, 0x212ae0, 0x212b04, 0x212b0c, 0x212b40,
               0x212ba4, 0x212bfc, 0x212c20, 0x212c2c, 0x212c44, 0x212c9c, 0x212cc4);

    // int AnalyzeEdit(): 0. On button 0x60 the cancel sound, the analysis left (mode 18, its step 2: world.h:
    // editMenuAnalyzeStep).
    DC_ROUTINE(0x212f20, "AnalyzeEdit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x212f3c: goto pressed;
        case 0x212f50: goto played;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x60;
        if (call.callGuest(8, kDown, 0x212f3c)) // CGamePad::Down
            return;
    pressed:
        if (r[2].ud[0] == 0)
            goto out;
        r[4].ud[0] = 2;
        if (call.callGuest(8, kSe, 0x212f50)) // ComMenuSePlay
            return;
    played:
        r[2].ud[0] = 0x12;
        world().editMenuMode = 0x12;
        r[2].ud[0] = 2;
        world().editMenuAnalyzeStep = 2;
    out:
        r[2] = {};
        call.close(0x10, saves);
    }
    DC_RESUMES(0x212f20, 0x212f3c, 0x212f50);

    // void AnalyzeEditDraw(): the analysis screen: the menu's icon 2, the moving background, the three panels
    // ("analyzeB", world.h: editMenuAnalyzePanel), the bars, the bar strip's head ("anabar") and its tiles, each
    // drawn while the value at 0x1D9EF60 (one per tile) is above zero.
    DC_ROUTINE(0x212d60, "AnalyzeEditDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kSprite = 0x22cf20, kValues = 0x1d9ef60;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = width;
            local(at + 0xc) = height;
        };
        switch (call.from)
        {
        case 0x212d7c: goto icon;
        case 0x212d8c: goto back;
        case 0x212d98: goto panel;
        case 0x212df4: goto panelDrawn;
        case 0x212e0c: goto bars;
        case 0x212e58: goto head;
        case 0x212e68: goto tile;
        case 0x212ef4: goto tileDrawn;
        default: break;
        }
        call.open(0x90, saves);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x210320, 0x212d7c)) // DrawMenuIcon
            return;
    icon:
        r[4].ud[0] = 0x80;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x212110, 0x212d8c)) // AnalyzeBackDraw
            return;
    back:
        r[16] = {};
        goto panels;
    panel:
        r[7].ud[0] = 0x80;
        r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
        r[4].ud[0] = 0x7e;
        r[3].ud[0] = 0x50;
        rect(0x40, 0x80, r[2].uw[0], 0x7e, 0x50);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], 0xb5);
        r[2].ud[0] = sx(r[2].uw[0] + 0x56);
        rect(0x30, r[2].uw[0], 0x136, 0x7e, 0x50);
        r[2].ud[0] = 0x136;
        r[4].ud[0] = sx(world().editMenuAnalyzePanel);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, kSprite, 0x212df4)) // DrawMenu2DSprite
            return;
    panelDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    panels:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212d98))
                return;
            goto panel;
        }
        if (call.callGuest(8, 0x212320, 0x212e0c)) // AnalyzeBarDraw
            return;
    bars:
        rect(0x60, 0, 0x36, 0x20, 0x18);
        r[3].ud[0] = 0x18;
        rect(0x50, 0, 0x11c, 0x280, 0x18);
        r[2].ud[0] = 0x280;
        r[4].ud[0] = sx(world().editMenuAnalyzeBar);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7].ud[0] = 0x80;
        if (call.callGuest(8, kSprite, 0x212e58))
            return;
    head:
        r[16].ud[0] = 0x75;
        r[17] = {};
        goto tiles;
    tile:
        r[3].ud[0] = 0x280;
        r[5].ud[0] = sx(0x280 - r[16].uw[0]);
        r[1].ud[0] = sd(r[5].ud[0]) < 61 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[5].ud[0] = 0x3c;
        r[4].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(kValues + r[4].uw[0]);
        f[1] = word(call, r[3].uw[0]);
        f[0] = 0;
        {
            const bool le = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(le);
            if (le)
                goto tileDrawn;
        }
        r[3].ud[0] = 0xf;
        rect(0x80, 0x20, 0x36, 0x36, 0xf);
        r[2].ud[0] = 0x11c;
        rect(0x70, r[16].uw[0], 0x11c, r[5].uw[0], 0xf);
        r[4].ud[0] = sx(world().editMenuAnalyzeBar);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7].ud[0] = 0x80;
        if (call.callGuest(8, kSprite, 0x212ef4))
            return;
    tileDrawn:
        r[17].ud[0] = sx(r[17].uw[0] + 1);
        r[16].ud[0] = sx(r[16].uw[0] + 0xb5);
    tiles:
        r[3].ud[0] = sd(r[16].ud[0]) < 640 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212e68))
                return;
            goto tile;
        }
        call.close(0x90, saves);
    }
    DC_RESUMES(0x212d60, 0x212d7c, 0x212d8c, 0x212d98, 0x212df4, 0x212e0c, 0x212e58, 0x212e68, 0x212ef4);

    // void EditMenuExit(): the menu's textures dropped (its rect, from 0x293CB0's info), the texture list cleaned,
    // the pad's repeat and menu mode off.
    DC_ROUTINE(0x210da0, "EditMenuExit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x210dec: goto deleted;
        case 0x210dfc: goto cleaned;
        case 0x210e0c: goto repeatOff;
        case 0x210e1c: goto out;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(0x293cb0);
        r[4].ud[0] = sx(call.sp() + 0x10);
        menuRect(call, r[2].uw[0], r[4].uw[0]);
        if (call.callGuest(8, kTextureDelete, 0x210dec)) // MenuTextureDelete
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x210dfc)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b8f0, 0x210e0c)) // CGamePad::AutoRepeatOff
            return;
    repeatOff:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b930, 0x210e1c)) // CGamePad::MenuModeOff
            return;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x210da0, 0x210dec, 0x210dfc, 0x210e0c, 0x210e1c);

    // int EditMenuStart(): 0. The menu opening: its entries' x slide a quarter of the way to their places each frame
    // (the 5- or 6-entry tables at gp - 0x76C8 and gp - 0x76D0, else gp - 0x76C0), the frame image's alpha (world.h:
    // editMenuFrameAlpha) down by 4 to 64, the entries' icons drawn (the cursor's 8 left and 2 up, lit), the
    // help's alpha 7 a frame. Once the background is read (and the help not yet shown, world.h: editMenuHelpShown):
    // the menu's textures loaded (0x293CD0's info, the pack's editmenu.img), its five textures (analyzeB, anabar,
    // perbrd, vilname, viltag), Atla's messages and the menu's messages set; the help shown. After 17 frames with
    // the help shown, the select (mode 2) with the cursor at 0.
    DC_ROUTINE(0x2112c0, "EditMenuStart__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kFptosi = 0x1110b0, kMax = 0x2102e0, kGetPackFile = 0x13f720, kGetTexture = 0x1312d0;
        // Six bytes (a word and a half, or a word and a byte) from gp + from to sp + to.
        const auto table = [&](uint32_t to, int16_t from, bool byteTail) {
            r[3].ud[0] = sx(call.sp() + to);
            f[0] = gpWord(call, from);
            if (byteTail)
                r[2].ud[0] = *Ptr<uint8_t>{call.ram, call.gpRelative(static_cast<int16_t>(from + 4))};
            else
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(
                    static_cast<int16_t>(gpHalf(call, static_cast<int16_t>(from + 4)))));
            word(call, r[3].uw[0]) = f[0];
            if (byteTail)
                *Ptr<uint8_t>{call.ram, r[3].uw[0] + 4} = static_cast<uint8_t>(r[2].uw[0]);
            else
                half(call, r[3].uw[0] + 4) = static_cast<uint16_t>(r[2].uw[0]);
        };
        // CTextureManager::GetTexture(&textures, name, group).
        const auto texture = [&](uint32_t name, uint32_t group, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(group);
            return call.callGuest(8, kGetTexture, ret);
        };
        switch (call.from)
        {
        case 0x211314: goto counted;
        case 0x211340: goto copy5;
        case 0x211374: goto copy6;
        case 0x21139c: goto slide;
        case 0x21145c: goto entry;
        case 0x21147c: goto iconInfo;
        case 0x2114cc: goto iconX;
        case 0x2114f8: goto iconY;
        case 0x211518: goto iconDrawn;
        case 0x211524: goto entries;
        case 0x211538: goto synced;
        case 0x21155c: goto copyInfo;
        case 0x211598: goto bgFile;
        case 0x2115b4: goto packed;
        case 0x2115fc: goto deleted;
        case 0x21160c: goto cleaned;
        case 0x211624: goto loaded;
        case 0x211640: goto texture1;
        case 0x211660: goto texture2;
        case 0x211680: goto texture3;
        case 0x2116a0: goto texture4;
        case 0x2116c0: goto texture5;
        case 0x2116dc: goto atlaMes;
        case 0x2116f8: goto menuMes;
        case 0x211708: goto mesSet;
        default: break;
        }
        call.open(0xe0, saves);
        table(0xc8, -0x76d0, false);
        table(0xd0, -0x76c8, true);
        if (call.callGuest(8, kMax, 0x211314)) // GetEditMenuMax
            return;
    counted:
        r[4].ud[0] = sx(call.sp() + 0xd8);
        f[0] = gpWord(call, -0x76c0);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(gpHalf(call, -0x76bc))));
        word(call, r[4].uw[0]) = f[0];
        half(call, r[4].uw[0] + 4) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = 5;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[5] = {};
            goto test5;
        copy5:
            r[4].ud[0] = sx(r[5].uw[0] + call.sp());
            r[3].ud[0] = *Ptr<uint8_t>{call.ram, r[4].uw[0] + 0xd0};
            *Ptr<uint8_t>{call.ram, r[4].uw[0] + 0xd8} = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        test5:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x211340))
                    return;
                goto copy5;
            }
        }
        r[3].ud[0] = 6;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[5] = {};
            goto test6;
        copy6:
            r[4].ud[0] = sx(r[5].uw[0] + call.sp());
            r[3].ud[0] = *Ptr<uint8_t>{call.ram, r[4].uw[0] + 0xc8};
            *Ptr<uint8_t>{call.ram, r[4].uw[0] + 0xd8} = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        test6:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x211374))
                    return;
                goto copy6;
            }
        }
        r[5] = {};
        goto slides;
    slide:
        r[4].ud[0] = sx(r[5].uw[0] << 3);
        r[3].ud[0] = 0x1da0000;
        r[6].ud[0] = sx(0x1d9ef20 + r[4].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] + call.sp());
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, r[3].uw[0] + 0xd8};
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        f[2] = word(call, r[6].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[3].ud[0] = 0x40800000;
        f[0] = 0x40800000; // 4.0f
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, r[6].uw[0]) = f[0];
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    slides:
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21139c))
                return;
            goto slide;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuFrameAlpha));
        r[1].ud[0] = sd(r[2].ud[0]) < 65 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] - 4);
            w.editMenuFrameAlpha = static_cast<int16_t>(r[2].uw[0]);
        }
        r[3].ud[0] = sx(world().editMenuSub);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[16].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[16].ud[0] = 0x80;
        r[18] = {};
        goto count;
    entry:
        r[17] = {};
        r[22] = {};
        r[2].ud[0] = sx(call.gpRelative(-0x76f8) + r[18].uw[0]);
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*Ptr<uint8_t>{call.ram,
                                                                                                    r[2].uw[0]})));
        r[4] = r[19];
        if (call.callGuest(8, 0x22df40, 0x21147c)) // GetMenuIconInfo
            return;
    iconInfo:
        r[20] = {};
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[22].ud[0] = 8;
            r[17].ud[0] = 2;
            r[16].ud[0] = 0x80;
            r[20].ud[0] = 1;
        }
        r[21].ud[0] = sx(r[18].uw[0] << 3);
        r[2].ud[0] = sx(0x1d9ef20 + r[21].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[22].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x2114cc))
            return;
    iconX:
        r[22] = r[2];
        r[2].ud[0] = sx(0x1d9ef24 + r[21].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x2114f8))
            return;
    iconY:
        r[4] = r[22];
        r[5] = r[2];
        r[6] = r[19];
        r[7] = r[20];
        r[8].ud[0] = 0x80;
        r[9] = r[16];
        if (call.callGuest(8, 0x22dfa0, 0x211518)) // DrawMainMenuIcon
            return;
    iconDrawn:
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    count:
        if (call.callGuest(8, kMax, 0x211524))
            return;
    entries:
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21145c))
                return;
            goto entry;
        }
        if (call.callGuest(8, 0x13ee30, 0x211538)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.editMenuHelpShown);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x290000;
                r[5].ud[0] = sx(0x293cd0);
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[3].ud[0] = 2;
            copyInfo:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x21155c))
                        return;
                    goto copyInfo;
                }
                f[2] = word(call, r[5].uw[0]);
                word(call, r[4].uw[0]) = f[2];
                r[2].ud[0] = sx(world().editMenuGroup);
                word(call, call.sp() + 0x84) = r[2].uw[0];
                word(call, call.sp() + 0x90) = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x13ec60, 0x211598)) // GetReadBGFile
                    return;
            bgFile:
                r[16] = r[2];
                r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x29e400); // "editmenu.img"
                r[6] = {};
                if (call.callGuest(8, kGetPackFile, 0x2115b4)) // GetPackFile
                    return;
            packed:
                word(call, call.sp() + 0x8c) = r[2].uw[0];
                r[2].ud[0] = sx(0x293d00);
                r[4].ud[0] = sx(call.sp() + 0xb0);
                menuRect(call, r[2].uw[0], r[4].uw[0]);
                if (call.callGuest(8, kTextureDelete, 0x2115fc)) // MenuTextureDelete
                    return;
            deleted:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = sx(kTextures);
                if (call.callGuest(8, 0x133a60, 0x21160c)) // CTextureManager::CleanUpTextureList
                    return;
            cleaned:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = sx(kTextures);
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x1340c0, 0x211624)) // CTextureManager::LoadTextureBlockEX
                    return;
            loaded:
                if (texture(0x29e410, world().editMenuGroup, 0x211640)) // "analyzeB"
                    return;
            texture1:
                world().editMenuAnalyzePanel = r[2].uw[0];
                if (texture(0x29e420, world().editMenuGroup, 0x211660)) // "anabar"
                    return;
            texture2:
                world().editMenuAnalyzeBar = r[2].uw[0];
                if (texture(0x29e428, world().editMenuGroup, 0x211680)) // "perbrd"
                    return;
            texture3:
                world().perBrdTexture = r[2].uw[0];
                if (texture(0x29e430, 0xffffffff, 0x2116a0)) // "vilname"
                    return;
            texture4:
                world().atoraVilName = r[2].uw[0];
                if (texture(0x29e438, 0xffffffff, 0x2116c0)) // "viltag"
                    return;
            texture5:
                world().atoraVilTag = r[2].uw[0];
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x29e440); // "atrames.bin"
                r[6] = {};
                if (call.callGuest(8, kGetPackFile, 0x2116dc))
                    return;
            atlaMes:
                world().atoraMesFile = r[2].uw[0];
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x29e450); // "allmenu.mes"
                r[6] = {};
                if (call.callGuest(8, kGetPackFile, 0x2116f8))
                    return;
            menuMes:
                r[4] = {};
                r[5] = r[2];
                if (call.callGuest(8, 0x22c140, 0x211708)) // InitMenuMesSet
                    return;
            mesSet:
                r[2].ud[0] = 1;
                w.editMenuHelpShown = 1;
            }
        }
        r[2].ud[0] = sx(world().editMenuSub + 1);
        world().editMenuSub = r[2].uw[0];
        r[2].ud[0] = sx(world().editMenuSub);
        r[2].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.editMenuHelpShown);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                world().editMenuMode = 2;
                r[1].ud[0] = 0x1da0000;
                world().edCur.row = 0;
                world().editMenuSub = 0;
            }
        }
        r[2] = {};
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x2112c0, 0x211314, 0x211340, 0x211374, 0x21139c, 0x21145c, 0x21147c, 0x2114cc, 0x2114f8, 0x211518,
               0x211524, 0x211538, 0x21155c, 0x211598, 0x2115b4, 0x2115fc, 0x21160c, 0x211624, 0x211640, 0x211660,
               0x211680, 0x2116a0, 0x2116c0, 0x2116dc, 0x2116f8, 0x211708);

    // int EditMenuToExit(): the menu closing: the frame image's alpha (world.h: editMenuFrameAlpha) up by 3 to 128,
    // two message alphas down by 9 to 0, the entries' x a quarter of the way to -220 each frame; after 22 frames the
    // two map words at 0x1D19BD0 set to -1, the menu left (EditMenuExit) and 1 returned, else 0.
    DC_ROUTINE(0x211d60, "EditMenuToExit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        const auto fadeOut = [&](uint32_t a) {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(word(call, a) - 9);
            word(call, a) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, a));
            if (sd(r[2].ud[0]) < 0)
                word(call, a) = 0;
        };
        switch (call.from)
        {
        case 0x211df4: goto slide;
        case 0x211e38: goto counted;
        case 0x211e80: goto left;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(w.editMenuFrameAlpha)) + 3);
        w.editMenuFrameAlpha = static_cast<int16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuFrameAlpha));
        r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x80;
            w.editMenuFrameAlpha = 0x80;
        }
        fadeOut(0x1da3a24);
        fadeOut(0x1da51e4);
        r[16] = {};
        goto count;
    slide:
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(0x1d9ef20 + r[3].uw[0]);
        r[2].ud[0] = sx(0xc35c0000);
        f[0] = 0xc35c0000; // -220.0f
        f[2] = word(call, r[3].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000; // 4.0f
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, r[3].uw[0]) = f[0];
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    count:
        if (call.callGuest(8, 0x2102e0, 0x211e38)) // GetEditMenuMax
            return;
    counted:
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x211df4))
                return;
            goto slide;
        }
        r[2].ud[0] = sx(world().editMenuSub + 1);
        world().editMenuSub = r[2].uw[0];
        r[2].ud[0] = sx(world().editMenuSub);
        r[1].ud[0] = sd(r[2].ud[0]) < 22 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
            goto out;
        }
        world().editMenuSub = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1d20000;
        world().editMenuStatus.mode = 0xffffffff;
        world().editMenuStatus.part = 0xffffffff;
        if (call.callGuest(8, 0x210da0, 0x211e80)) // EditMenuExit
            return;
    left:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x211d60, 0x211df4, 0x211e38, 0x211e80);

    // void AtoraSelectDraw(): with the background read, the help shown (world.h: editMenuHelpShown); Atla's select
    // drawn, and the moving icon while shown (gp - 0x6988 1 or 2) or without Atla's event.
    DC_ROUTINE(0x211eb0, "AtoraSelectDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x211ecc: goto synced;
        case 0x211ee4: goto drawn;
        case 0x211f10: case 0x211f30: goto out;
        case 0x211f20: goto flag;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.editMenuHelpShown);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x211ecc)) // ReadBGSync
                return;
        synced:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                w.editMenuHelpShown = 1;
            }
        }
        if (call.callGuest(8, 0x21aa80, 0x211ee4)) // DrawMenuAtoraSelect
            return;
    drawn:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(world().editMenuShown)));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (call.callGuest(8, 0x21a090, 0x211f20)) // GetMenuAtraEventFlag
                    return;
            flag:
                if (r[2].ud[0] != 0)
                    goto out;
                if (call.callGuest(8, 0x2104f0, 0x211f30)) // DrawMoveMenuIcon
                    return;
                goto out;
            }
        }
        if (call.callGuest(8, 0x2104f0, 0x211f10))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x211eb0, 0x211ecc, 0x211ee4, 0x211f10, 0x211f20, 0x211f30);

    // void DrawMoveMenuIcon(): the menu's icons (GetEditMenuMax of them) as they move: each one's alpha by the mode
    // (128 in mode 2; 128 - 8 x the sub-step in modes 9..15; 8 x it in 16..21; else as left, within 0..128), its icon
    // (the byte at gp - 0x76F8 + i) prepared, the cursor's one raised (6 left, 2 up, full alpha, lit) and drawn at
    // its place (0x1D9EF20 + 8 i).
    DC_ROUTINE(0x2104f0, "DrawMoveMenuIcon__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        constexpr uint32_t kFptosi = 0x1110b0;
        switch (call.from)
        {
        case 0x210520: goto counted;
        case 0x210530: goto icon;
        case 0x2105c0: goto prepared;
        case 0x210618: goto x;
        case 0x210644: goto y;
        case 0x210664: goto drawn;
        default: break;
        }
        call.open(0x90, saves);
        if (call.callGuest(8, 0x2102e0, 0x210520)) // GetEditMenuMax
            return;
    counted:
        r[18] = r[2];
        r[19] = {};
        goto icons;
    icon:
        r[4].ud[0] = sx(world().editMenuMode);
        r[2].ud[0] = 2;
        if (r[4].ud[0] == r[2].ud[0])
            r[17].ud[0] = 0x80;
        r[2].ud[0] = sd(r[4].ud[0]) < 9 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = 0x80;
                r[2].ud[0] = sx(w.editMenuSub);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[17].ud[0] = sx(0x80 - r[2].uw[0]);
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 22 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.editMenuSub);
                r[17].ud[0] = sx(r[2].uw[0] << 3);
            }
        }
        if (sd(r[17].ud[0]) < 0)
            r[17] = {};
        r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[17].ud[0] = 0x80;
        r[2].ud[0] = sx(call.gpRelative(-0x76f8));
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0]}));
        r[4] = r[20];
        if (call.callGuest(8, 0x22df40, 0x2105c0)) // the icon prepared
            return;
    prepared:
        r[16] = {};
        r[3] = {};
        r[21] = {};
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 6;
            r[16].ud[0] = 2;
            r[17].ud[0] = 0x80;
            r[21].ud[0] = 1;
        }
        r[22].ud[0] = sx(r[19].uw[0] << 3);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(0x1d9ef20 + r[22].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x210618))
            return;
    x:
        r[23] = r[2];
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(0x1d9ef24 + r[22].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x210644))
            return;
    y:
        r[4] = r[23];
        r[5] = r[2];
        r[6] = r[20];
        r[7] = r[21];
        r[8].ud[0] = 0x80;
        r[9] = r[17];
        if (call.callGuest(8, 0x22dfa0, 0x210664)) // DrawMainMenuIcon
            return;
    drawn:
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    icons:
        r[3].ud[0] = sd(r[19].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x210530))
                return;
            goto icon;
        }
        call.close(0x90, saves);
    }
    DC_RESUMES(0x2104f0, 0x210520, 0x210530, 0x2105c0, 0x210618, 0x210644, 0x210664);

    // int AtoraSelect(): Atla's select. While the icons move (world.h: editMenuShown 1 away, 2 back) it waits for them
    // (away: mode 3; back: mode 2, the cursor on the first entry and its place set); else its keys: 100 goes back
    // (mode 16, the icons moving back), 10 and 110 end it (1). The move's time and sub-step count while they move.
    DC_ROUTINE(0x211f40, "AtoraSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x211f7c: goto away;
        case 0x211fa4: goto back;
        case 0x21201c: goto keyed;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuShown));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x2108f0, 0x211fa4)) // CalMoveToMenuIcon
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x2106b0, 0x211f7c)) // CalMoveFromMenuIcon
                return;
        away:
            if (r[2].ud[0] == 0)
                goto timed;
            r[2].ud[0] = 3;
            world().editMenuMode = 3;
            w.editMenuShown = 0;
            w.editMenuShownTime = 0;
            goto timed;
        back:
            if (r[2].ud[0] == 0)
                goto timed;
            r[2].ud[0] = 2;
            world().editMenuMode = 2;
            r[1].ud[0] = 0x1da0000;
            world().edCur.row = 0;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x30);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            world().edCur.x = f[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x4c);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            world().edCur.y = f[0];
            goto timed;
        }
        if (call.callGuest(8, 0x21c2e0, 0x21201c)) // MenuAtoraSelectKey
            return;
    keyed:
        if (r[2].ud[0] == 0)
            goto timed;
        r[3].ud[0] = 0x64;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x10;
            world().editMenuMode = 0x10;
            r[2].ud[0] = 2;
            w.editMenuShown = 2;
            w.editMenuShownTime = 0;
            goto timed;
        }
        r[3].ud[0] = 0xa;
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0x6e;
            if (r[2].ud[0] != r[3].ud[0])
                goto timed;
        }
        r[16].ud[0] = 1;
    timed:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuShown));
        if (r[2].ud[0] != 0)
        {
            f[1] = w.editMenuShownTime;
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            w.editMenuShownTime = f[0];
            r[2].ud[0] = sx(w.editMenuSub + 1);
            w.editMenuSub = r[2].uw[0];
        }
        else
        {
            w.editMenuShownTime = 0;
            w.editMenuSub = 0;
        }
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x211f40, 0x211f7c, 0x211fa4, 0x21201c);

    // void ToAnalyzeEdit(): on any button the analysis screen's bars start (gp - 0x6990 2) and the slide steps 4.
    DC_ROUTINE(0x212d10, "ToAnalyzeEdit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x212d28)
            goto pressed;
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b430, 0x212d28)) // CGamePad::AllOn
            return;
    pressed:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 2;
            world().editMenuAnalyzeSpeed = 2;
            r[3].ud[0] = sx(w.editMenuSub + 4);
            w.editMenuSub = r[3].uw[0];
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x212d10, 0x212d28);

    // void FromAnalyzeEditDraw(): the icons moving, the background sliding out (128 - 10 x the sub-step, at least 0).
    DC_ROUTINE(0x212f80, "FromAnalyzeEditDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x212f90: goto icons;
        case 0x212fc0: goto out;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x2104f0, 0x212f90)) // DrawMoveMenuIcon
            return;
    icons:
        r[4].ud[0] = 0x80;
        r[3].ud[0] = sx(world().editMenuSub);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[4].ud[0] = sx(0x80 - r[2].uw[0]);
        if (sd(r[4].ud[0]) < 0)
            r[4] = {};
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x212110, 0x212fc0)) // AnalyzeBackDraw
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x212f80, 0x212f90, 0x212fc0);

    // void FromAnalyzeEdit(): the icons moved back; after 16 sub-steps the menu again (mode 2, world.h:
    // editMenuReturned 1), the cursor on the third entry and its place set.
    DC_ROUTINE(0x212fd0, "FromAnalyzeEdit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x212fe0)
            goto moved;
        call.open(0x10, saves);
        if (call.callGuest(8, 0x2108f0, 0x212fe0)) // CalMoveToMenuIcon
            return;
    moved:
        r[3].ud[0] = sx(w.editMenuSub + 1);
        w.editMenuSub = r[3].uw[0];
        r[3].ud[0] = sx(w.editMenuSub);
        r[3].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        w.editMenuSub = 0;
        r[3].ud[0] = 1;
        w.editMenuReturned = 1;
        r[5].ud[0] = 2;
        r[1].ud[0] = 0x1da0000;
        world().edCur.row = 2;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + 0x30);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        world().edCur.x = f[0];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edCur.row)));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + 0x4c);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        world().edCur.y = f[0];
        world().editMenuMode = 2;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x212fd0, 0x212fe0);

    // void EditSaveDraw(): the save screen (0x2203D0 of 0x29E498), bilinear off, the icons moving or the save's icon.
    DC_ROUTINE(0x213080, "EditSaveDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x213098: goto drawn;
        case 0x2130a4: goto bilinear;
        case 0x2130d0: case 0x2130e4: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29e498);
        if (call.callGuest(8, 0x2203d0, 0x213098))
            return;
    drawn:
        r[4] = {};
        if (call.callGuest(8, kSetBilinear, 0x2130a4)) // setbilinear
            return;
    bilinear:
        if (moveIcons(call, 3, 0x2130d0, 0x2130e4))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x213080, 0x213098, 0x2130a4, 0x2130d0, 0x2130e4);

    // void OptionDraw(): the option screen, bilinear off, the icons moving or the option's icon.
    DC_ROUTINE(0x2131e0, "OptionDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2131f0: goto drawn;
        case 0x2131fc: goto bilinear;
        case 0x213228: case 0x21323c: goto out;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x21f2b0, 0x2131f0)) // the option menu drawn
            return;
    drawn:
        r[4] = {};
        if (call.callGuest(8, kSetBilinear, 0x2131fc))
            return;
    bilinear:
        if (moveIcons(call, 4, 0x213228, 0x21323c))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2131e0, 0x2131f0, 0x2131fc, 0x213228, 0x21323c);

    // void EdMenuManualDraw(): the manual, bilinear off, the icons moving or the manual's icon.
    DC_ROUTINE(0x213450, "EdMenuManualDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x213460: goto drawn;
        case 0x21346c: goto bilinear;
        case 0x213498: case 0x2134ac: goto out;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x234cd0, 0x213460)) // MenuManualDraw
            return;
    drawn:
        r[4] = {};
        if (call.callGuest(8, kSetBilinear, 0x21346c))
            return;
    bilinear:
        if (moveIcons(call, 5, 0x213498, 0x2134ac))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x213450, 0x213460, 0x21346c, 0x213498, 0x2134ac);

    // void EditSaveKey(): the save screen's keys. While the icons move: away (world.h: editMenuShown 1) its end the
    // screen's start (shown 0), back (2) s0 its end; their time counts. Then MenuSaveKey and, once its effect faded
    // out, the icons back (2) and, when back, the menu again (mode 2, sub-step 0, world.h: editMenuReturned 1).
    DC_ROUTINE(0x213100, "EditSaveKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213138: goto away;
        case 0x21315c: goto back;
        case 0x213198: goto keyed;
        case 0x2131a0: goto faded;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuShown));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x2108f0, 0x21315c)) // CalMoveToMenuIcon
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto timed;
        if (call.callGuest(8, 0x2106b0, 0x213138)) // CalMoveFromMenuIcon
            return;
    away:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            w.editMenuShown = 0;
            w.editMenuShownTime = 0;
        }
        goto timed;
    back:
        r[16] = r[2];
    timed:
        shownTime(call);
        if (call.callGuest(8, 0x21fed0, 0x213198)) // MenuSaveKey
            return;
    keyed:
        if (call.callGuest(8, 0x222910, 0x2131a0)) // SaveMenuEffectFadeOut
            return;
    faded:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 2;
            w.editMenuShown = 2;
            if (r[16].ud[0] != 0)
                backToMenu(call);
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x213100, 0x213138, 0x21315c, 0x213198, 0x2131a0);

    // void EdOptionSelect(): the option screen's keys, as EditSaveKey's; the menu again only when the option menu's
    // keys (0x21E9B0) also ended.
    DC_ROUTINE(0x213250, "EdOptionSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213290: goto away;
        case 0x2132b4: goto back;
        case 0x2132f0: goto keyed;
        case 0x2132fc: goto faded;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuShown));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x2108f0, 0x2132b4))
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto timed;
        if (call.callGuest(8, 0x2106b0, 0x213290))
            return;
    away:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            w.editMenuShown = 0;
            w.editMenuShownTime = 0;
        }
        goto timed;
    back:
        r[16] = r[2];
    timed:
        shownTime(call);
        if (call.callGuest(8, 0x21e9b0, 0x2132f0)) // the option menu's keys
            return;
    keyed:
        r[17] = r[2];
        if (call.callGuest(8, 0x21fae0, 0x2132fc)) // OptionMenuFadeOutStart
            return;
    faded:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 2;
            w.editMenuShown = 2;
            if (r[16].ud[0] != 0 && r[17].ud[0] != 0)
                backToMenu(call);
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x213250, 0x213290, 0x2132b4, 0x2132f0, 0x2132fc);

    // int EdMenuManualKey(): 0. The manual's keys, as EditSaveKey's; the icons back once the manual's mode is 1, the
    // menu again when also the manual's keys (0x234530) ended.
    DC_ROUTINE(0x213350, "EdMenuManualKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213390: goto away;
        case 0x2133b4: goto back;
        case 0x2133f0: goto keyed;
        case 0x2133fc: goto mode;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuShown));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x2108f0, 0x2133b4))
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto timed;
        if (call.callGuest(8, 0x2106b0, 0x213390))
            return;
    away:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            w.editMenuShown = 0;
            w.editMenuShownTime = 0;
        }
        goto timed;
    back:
        r[16] = r[2];
    timed:
        shownTime(call);
        if (call.callGuest(8, 0x234530, 0x2133f0)) // the manual's keys
            return;
    keyed:
        r[17] = r[2];
        if (call.callGuest(8, 0x234520, 0x2133fc)) // GetNowManualMenuMode
            return;
    mode:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 2;
            w.editMenuShown = 2;
            if (r[16].ud[0] != 0 && r[17].ud[0] != 0)
            {
                w.editMenuSub = 0;
                world().editMenuMode = 2;
                w.editMenuReturned = 1;
            }
        }
        r[2] = {};
        call.close(0x30, saves);
    }
    DC_RESUMES(0x213350, 0x213390, 0x2133b4, 0x2133f0, 0x2133fc);

    // bool AnalyzeBarDraw(): the analysis screen's three bars. Of the town's 24 parts (CEditPartsInfo::GetPartsInfo)
    // those there count (f20), those complete (f21, CheckComplete) and their six places each (f22, the ones used: r16);
    // with the save's 128 elements set the bars are: what is placed (r18 + r16, per cent of f20 + f22), what is
    // complete (per cent of f20) and the requests (AnalyzeRequestPer), each 144 pixels at 100%. Each bar grows
    // (0x1D9EF60's three floats) by 2 + 2 * the speed-up (2 on a button, world.h: editMenuAnalyzeSpeed) up to its
    // value, one at a time: the next only once this one is near its end (gp - 0x7C94's factor). The bar's body and top
    // (gp - 0x7F30's factor, at most 8), its shine (gp - 0x7F80's), its per cent in digits (GetNumberKeta) and the "%"
    // sign, all from "anabar" (world.h: editMenuAnalyzeBar). True when the third bar reached its value.
    DC_ROUTINE(0x212320, "AnalyzeBarDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        constexpr uint32_t kSprite = 0x22cf20, kFptosi = 0x1110b0, kBars = 0x1d9ef60;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto one = [&](uint32_t &sum) {
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            sum = bozo::fadd(call.ctx, sum, f[0]);
        };
        const auto sprite = [&](uint32_t to, uint32_t from, uint32_t alpha, uint32_t ret) {
            r[4].ud[0] = sx(w.editMenuAnalyzeBar);
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = sx(call.sp() + from);
            r[7].ud[0] = alpha;
            return call.callGuest(8, kSprite, ret); // DrawMenu2DSprite
        };
        // A rect: four words at sp + off.
        const auto rect = [&](uint32_t off, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(off) = x;
            local(off + 4) = y;
            local(off + 8) = width;
            local(off + 0xc) = height;
        };
        switch (call.from)
        {
        case 0x212378: goto part;
        case 0x212388: goto info;
        case 0x2123d0: goto complete;
        case 0x2123f4: goto place;
        case 0x212458: goto elements;
        case 0x212464: goto element;
        case 0x21249c: goto placed;
        case 0x2124f0: goto completed;
        case 0x212524: goto requests;
        case 0x212534: goto length;
        case 0x21259c: goto bar;
        case 0x212648: goto top;
        case 0x212678: goto bodyHeight;
        case 0x212694: goto body;
        case 0x2126b0: goto bodyDrawn;
        case 0x2126e0: goto head;
        case 0x2126fc: goto headDrawn;
        case 0x212760: goto shineTop;
        case 0x21278c: goto shine;
        case 0x2127a8: goto shown;
        case 0x2127d0: goto percent;
        case 0x212800: goto rounded;
        case 0x212814: goto digits;
        case 0x212820: goto digit;
        case 0x2128a8: goto digitDrawn;
        case 0x212924: goto sign;
        default: break;
        }
        call.open(0x160, saves);
        local(8) = f[22];
        local(4) = f[21];
        local(0) = f[20];
        f[20] = 0;
        f[21] = f[20];
        f[22] = f[20];
        r[16] = {};
        r[18] = {};
        r[17] = {};
        goto parts;
    part:
        r[4].ud[0] = sx(world().edPartsInfo);
        r[5] = r[17];
        if (call.callGuest(8, 0x199fd0, 0x212388)) // CEditPartsInfo::GetPartsInfo
            return;
    info:
        r[19] = r[2];
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x18));
            if (sd(r[2].ud[0]) > 0)
            {
                one(f[20]);
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 8));
                if (r[2].ud[0] != 0)
                {
                    r[18].ud[0] = sx(r[18].uw[0] + 1);
                    r[4].ud[0] = sx(world().edPartsInfo);
                    r[5] = r[17];
                    if (call.callGuest(8, 0x19a020, 0x2123d0)) // CEditPartsInfo::CheckComplete
                        return;
                complete:
                    if (r[2].ud[0] != 0)
                        one(f[21]);
                }
                r[4] = {};
                goto placesTest;
            place:
                r[2].ud[0] = sx(r[4].uw[0] << 5);
                r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
                if (sd(r[2].ud[0]) >= 0)
                {
                    one(f[22]);
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
                    if (r[2].ud[0] != 0)
                        r[16].ud[0] = sx(r[16].uw[0] + 1);
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                placesTest:
                    r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x2123f4))
                            return;
                        goto place;
                    }
                }
            }
        }
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    parts:
        r[2].ud[0] = sd(r[17].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212378))
                return;
            goto part;
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().edNowMap);
        if (call.callGuest(8, 0x1581a0, 0x212458)) // CSaveData::GetElemData
            return;
    elements:
        r[17] = {};
        goto elementsTest;
    element:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0]}));
        r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    elementsTest:
        r[3].ud[0] = sd(r[17].ud[0]) < 128 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212464))
                return;
            goto element;
        }
        f[12] = bozo::fadd(call.ctx, f[20], f[22]);
        if (call.callGuest(8, kFptosi, 0x21249c))
            return;
    placed:
        if (sd(r[2].ud[0]) <= 0)
        {
            local(0x140) = 0;
        }
        else
        {
            r[3].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
            f[0] = r[3].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x42c80000;
            f[0] = 0x42c80000; // 100.0f
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
            local(0x140) = f[0];
        }
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x2124f0))
            return;
    completed:
        if (sd(r[2].ud[0]) <= 0)
        {
            local(0x144) = 0;
        }
        else
        {
            r[2].ud[0] = 0x42c80000;
            f[0] = 0x42c80000;
            f[0] = bozo::fmul(call.ctx, f[0], f[21]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
            local(0x144) = f[0];
        }
        if (call.callGuest(8, 0x212270, 0x212524)) // AnalyzeRequestPer
            return;
    requests:
        local(0x148) = f[0];
        r[17] = {};
        goto lengthsTest;
    length:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[6].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = 0x43100000;
        f[2] = 0x43100000; // 144.0f
        f[0] = word(call, r[6].uw[0] + 0x140);
        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = 0x42c80000;
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(r[6].uw[0] + 0x150);
        word(call, r[2].uw[0]) = f[0];
        {
            const bool le = bozo::ps2f::le(f[0], f[2]);
            call.leaveCondition(le);
            if (!le)
                word(call, r[2].uw[0]) = r[3].uw[0];
        }
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    lengthsTest:
        r[2].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x212534))
                return;
            goto length;
        }
        r[23] = {};
        r[16].ud[0] = sx(0xffffffc3); // x: -61, then 181 more each bar
        r[17] = {};
        goto barsTest;
    bar:
        r[16].ud[0] = sx(r[16].uw[0] + 0xb5);
        if (r[17].ud[0] == r[23].ud[0])
        {
            r[2].ud[0] = 0x40000000;
            f[1] = 0x40000000; // 2.0f
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.editMenuAnalyzeSpeed));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            r[19].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(kBars);
            r[21].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            f[0] = word(call, r[21].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[21].uw[0]) = f[0];
            r[2].ud[0] = sx(r[19].uw[0] + call.sp());
            f[20] = word(call, r[2].uw[0] + 0x150);
            f[0] = word(call, r[21].uw[0]);
            {
                const bool lt = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(lt);
                if (lt)
                    word(call, r[21].uw[0]) = f[20];
            }
            f[22] = word(call, r[21].uw[0]);
            f[0] = gpWord(call, -0x7f30);
            f[21] = bozo::fmul(call.ctx, f[0], f[22]);
            r[2].ud[0] = 0x41000000;
            f[0] = 0x41000000; // 8.0f
            {
                const bool lt = bozo::ps2f::lt(f[0], f[21]);
                call.leaveCondition(lt);
                if (lt)
                    f[21] = f[0];
            }
            r[2].ud[0] = 0x438f0000;
            f[0] = 0x438f0000; // 286.0f
            f[12] = bozo::fsub(call.ctx, f[0], f[22]);
            if (call.callGuest(8, kFptosi, 0x212648))
                return;
        top:
            r[18] = r[2];
            local(0xb0) = 0;
            r[20].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[20].uw[0] + 8);
            local(0xb4) = r[2].uw[0];
            r[2].ud[0] = 0x36;
            local(0xb8) = 0x36;
            r[2].ud[0] = 7;
            local(0xbc) = 7;
            f[12] = f[22];
            if (call.callGuest(8, kFptosi, 0x212678))
                return;
        bodyHeight:
            local(0xa0) = r[16].uw[0];
            local(0xa4) = r[18].uw[0];
            r[2].ud[0] = 0x36;
            local(0xa8) = 0x36;
            f[12] = f[22];
            if (call.callGuest(8, kFptosi, 0x212694))
                return;
        body:
            local(0xac) = r[2].uw[0];
            if (sprite(0xa0, 0xb0, 0x80, 0x2126b0))
                return;
        bodyDrawn:
            local(0xd0) = 0;
            local(0xd4) = r[20].uw[0];
            r[3].ud[0] = 0x36;
            local(0xd8) = 0x36;
            r[2].ud[0] = 8;
            local(0xdc) = 8;
            local(0xc0) = r[16].uw[0];
            local(0xc4) = r[18].uw[0];
            local(0xc8) = 0x36;
            f[12] = f[21];
            if (call.callGuest(8, kFptosi, 0x2126e0))
                return;
        head:
            local(0xcc) = r[2].uw[0];
            if (sprite(0xc0, 0xd0, 0x80, 0x2126fc))
                return;
        headDrawn:
            f[1] = word(call, r[21].uw[0]);
            f[0] = gpWord(call, -0x7f80);
            f[21] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = 0;
            {
                const bool le = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(le);
                if (le)
                    goto shown;
            }
            r[2].ud[0] = 9;
            rect(0xf0, 0x56, 0x36, 0xa, 9);
            r[2].ud[0] = sx(r[16].uw[0] + 0x36);
            local(0xe0) = r[2].uw[0];
            f[0] = r[18].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[21]);
            if (call.callGuest(8, kFptosi, 0x212760))
                return;
        shineTop:
            local(0xe4) = r[2].uw[0];
            r[2].ud[0] = 0xa;
            local(0xe8) = 0xa;
            r[2].ud[0] = 0x11c;
            r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fsub(call.ctx, f[0], f[21]);
            if (call.callGuest(8, kFptosi, 0x21278c))
                return;
        shine:
            local(0xec) = r[2].uw[0];
            if (sprite(0xe0, 0xf0, 0x80, 0x2127a8))
                return;
        shown:
            r[2].ud[0] = 0x42c80000;
            f[1] = 0x42c80000;
            f[0] = word(call, r[21].uw[0]);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x43100000;
            f[0] = 0x43100000;
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kFptosi, 0x2127d0))
                return;
        percent:
            r[20] = r[2];
            r[3].ud[0] = sx(r[19].uw[0] + call.sp());
            f[12] = word(call, r[3].uw[0] + 0x140);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool lt = bozo::ps2f::lt(f[12], f[0]);
                call.leaveCondition(lt);
                if (!lt)
                    goto counted;
            }
            if (call.callGuest(8, kFptosi, 0x212800)) // the per cent itself when below the bar's
                return;
        rounded:
            r[20] = r[2];
        counted:
            r[22].ud[0] = sx(r[16].uw[0] + 0x1b);
            r[4] = r[20];
            if (call.callGuest(8, 0x22df00, 0x212814)) // GetNumberKeta
                return;
        digits:
            r[19] = r[2];
            goto digitsTest;
        digit:
            r[2].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = 0x6f;
            r[1].ud[0] = sd(r[3].ud[0]) < 9 ? 1 : 0;
            if (r[1].ud[0] == 0) // a 9: the second row's start
            {
                r[2] = {};
                r[4].ud[0] = 0x5e;
            }
            local(0x110) = r[2].uw[0];
            local(0x114) = r[4].uw[0];
            r[2].ud[0] = 0x18;
            local(0x118) = 0xd;
            local(0x11c) = 0x11;
            local(0x100) = r[22].uw[0];
            local(0x104) = static_cast<uint32_t>(r[18].uw[0] - 0x1e);
            local(0x108) = 0x10;
            local(0x10c) = 0x18;
            if (sprite(0x100, 0x110, 0x8c, 0x2128a8))
                return;
        digitDrawn:
            r[2].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
            r[20].ud[0] = call.ctx->lo;
            r[19].ud[0] = sx(r[19].uw[0] - 1);
            r[22].ud[0] = sx(r[22].uw[0] - 0xd);
        digitsTest:
            if (r[19].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x212820))
                    return;
                goto digit;
            }
            r[3].ud[0] = 0xd;
            r[2].ud[0] = 0x13;
            rect(0x130, 0xd, 0x5e, 0xd, 0x11);
            rect(0x120, r[16].uw[0] + 0x28, r[18].uw[0] - 0x1e, 0xf, 0x13);
            if (sprite(0x120, 0x130, 0x80, 0x212924))
                return;
        sign:
            f[0] = gpWord(call, -0x7c94);
            f[1] = bozo::fmul(call.ctx, f[0], f[20]);
            f[0] = word(call, r[21].uw[0]);
            {
                const bool le = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(le);
                if (le)
                    r[23].ud[0] = sx(r[23].uw[0] + 1);
            }
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        barsTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x21259c))
                    return;
                goto bar;
            }
        }
        r[1].ud[0] = 0x1da0000;
        f[1] = word(call, kBars + 8);
        f[0] = local(0x158);
        {
            const bool eq = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(eq);
            r[2].ud[0] = eq ? 1 : 0;
        }
        f[22] = local(8);
        f[21] = local(4);
        f[20] = local(0);
        call.close(0x160, saves);
    }
    DC_RESUMES(0x212320, 0x212378, 0x212388, 0x2123d0, 0x2123f4, 0x212458, 0x212464, 0x21249c, 0x2124f0, 0x212524,
               0x212534, 0x21259c, 0x212648, 0x212678, 0x212694, 0x2126b0, 0x2126e0, 0x2126fc, 0x212760, 0x21278c,
               0x2127a8, 0x2127d0, 0x212800, 0x212814, 0x212820, 0x2128a8, 0x212924);

    // bool CalMoveFromMenuIcon(): the menu's icons back: the chosen one (mode - 9) to its place (0x293C80's halves),
    // the others to 0x293C98's x at their own height; each a quarter of the way a frame (0x1D9EF20's x and y floats),
    // set there once within 4 pixels. True once every icon is there.
    DC_ROUTINE(0x2106b0, "CalMoveFromMenuIcon__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        constexpr uint32_t kFptosi = 0x1110b0, kAbs = 0x1001c8;
        // Within 4 pixels (|r2| < 4.0f): the coordinate at place set to the goal, counted in s4.
        const auto near = [&](uint32_t place, uint32_t goal) {
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40800000;
            f[0] = 0x40800000; // 4.0f
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (lt)
            {
                f[0] = goal;
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, place) = f[0];
                r[20].ud[0] = sx(r[20].uw[0] + 1);
            }
        };
        // The coordinate at place a quarter of the way to goal; f12 the distance before.
        const auto step = [&](uint32_t place) {
            f[1] = word(call, place);
            f[12] = bozo::fsub(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x40800000;
            f[0] = 0x40800000;
            f[0] = bozo::fdiv(call.ctx, f[12], f[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, place) = f[0];
        };
        switch (call.from)
        {
        case 0x210710: goto counted;
        case 0x210720: goto icon;
        case 0x210754: goto chosenY;
        case 0x2107b8: goto xDistance;
        case 0x2107c4: goto xAbs;
        case 0x210840: goto yDistance;
        case 0x21084c: goto yAbs;
        default: break;
        }
        call.open(0xc0, saves);
        r[22] = {};
        r[16] = {};
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x293c80);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[4]);
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0x18}));
        sq(call.ram, r[5].uw[0], &r[4]);
        *Ptr<uint64_t>{call.ram, r[5].uw[0] + 0x10} = r[3].ud[0];
        *Ptr<uint16_t>{call.ram, r[5].uw[0] + 0x18} = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x2102e0, 0x210710)) // GetEditMenuMax
            return;
    counted:
        r[30] = r[2];
        r[19] = {};
        goto iconsTest;
    icon:
        r[20] = {};
        r[2].ud[0] = sx(w.editMenuMode);
        r[2].ud[0] = sx(r[2].uw[0] - 9);
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[19].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0xa0}));
            r[18].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0xa2}));
        }
        else
        {
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, call.sp() + 0xb8}));
            r[3].ud[0] = sx(r[19].uw[0] << 3);
            r[2].ud[0] = sx(0x1d9ef24 + r[3].uw[0]);
            f[12] = word(call, r[2].uw[0]);
            if (call.callGuest(8, kFptosi, 0x210754))
                return;
        chosenY:
            r[18] = r[2];
        }
        r[23].ud[0] = sx(r[19].uw[0] << 3);
        r[2].ud[0] = sx(0x1d9ef20);
        r[21].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        step(r[21].uw[0]);
        if (call.callGuest(8, kFptosi, 0x2107b8))
            return;
    xDistance:
        r[4] = r[2];
        if (call.callGuest(8, kAbs, 0x2107c4)) // abs
            return;
    xAbs:
        near(r[21].uw[0], r[17].uw[0]);
        f[0] = r[18].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(0x1d9ef24);
        r[17].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
        step(r[17].uw[0]);
        if (call.callGuest(8, kFptosi, 0x210840))
            return;
    yDistance:
        r[4] = r[2];
        if (call.callGuest(8, kAbs, 0x21084c))
            return;
    yAbs:
        near(r[17].uw[0], r[18].uw[0]);
        r[2].ud[0] = sd(r[20].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    iconsTest:
        r[2].ud[0] = sd(r[19].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x210720))
                return;
            goto icon;
        }
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[22].ud[0] = 1;
        r[2] = r[22];
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x2106b0, 0x210710, 0x210720, 0x210754, 0x2107b8, 0x2107c4, 0x210840, 0x21084c);

    // int GetDrawHelpWindow(int shown): the help window shown, except in Atla's select, the analysis (9, 3, 0x10)
    // while Atla's event is on (GetMenuAtraEventFlag): then 0.
    DC_ROUTINE(0x210e30, "GetDrawHelpWindow__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x210e70: goto flag;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(world().editMenuMode);
        r[2].ud[0] = 9;
        if (r[3].ud[0] != 9)
        {
            r[2].ud[0] = 3;
            if (r[3].ud[0] != 3)
            {
                r[2].ud[0] = 0x10;
                if (r[3].ud[0] != 0x10)
                    goto out;
            }
        }
        if (call.callGuest(8, 0x21a090, 0x210e70)) // GetMenuAtraEventFlag
            return;
    flag:
        if (r[2].ud[0] != 0)
            r[16] = {};
    out:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x210e30, 0x210e70);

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
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
    DC_ROUTINE(0x212270, "AnalyzeRequestPer__Fv", leaf, f0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        switch (call.from)
        {
        case 0x2122b8: goto L2122b8;
        default: break;
        }
        r[4].ud[0] = sx(w.edPartsInfo);
        f[0] = word(call, r[4].uw[0]);
        f[2] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2122a8;
        }
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        goto L212314;
    L2122a8:
        f[3] = 0;
        r[3] = {};
        goto L2122e0;
    L2122b8:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[3] = bozo::fadd(call.ctx, f[3], f[0]);
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L2122e0:
        r[2].ud[0] = sd(r[3].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2122b8))
                return;
            goto L2122b8;
        }
        r[2].ud[0] = 0x42c80000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L212314;
        }
        f[0] = f[1];
    L212314:
        return;
    }
    DC_RESUMES(0x212270, 0x2122b8);

    // GetEditMenuIconPos(int, int *): it calls GetEditMenuMax.
    DC_ROUTINE(0x2103f0, "GetEditMenuIconPos__FiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21044c: goto L21044c;
        case 0x210464: goto L210464;
        case 0x210498: goto L210498;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[3].ud[0] = sx(call.sp() + 0x38);
        f[0] = gpWord(call, -0x76f0);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x76ec))));
        word(call, r[3].uw[0]) = f[0];
        half(call, r[3].uw[0] + 0x4) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x40);
        f[0] = gpWord(call, -0x76e8);
        r[2].ud[0] = byte(call, call.gpRelative(-0x76e4));
        word(call, r[3].uw[0]) = f[0];
        byte(call, r[3].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x48);
        f[0] = gpWord(call, -0x76e0);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x76dc))));
        word(call, r[3].uw[0]) = f[0];
        half(call, r[3].uw[0] + 0x4) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x2102e0, 0x21044c)) // GetEditMenuMax
            return;
    L21044c:
        r[3].ud[0] = 5;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[5] = {};
            goto L210474;
        L210464:
            r[4].ud[0] = sx(r[5].uw[0] + call.sp());
            r[3].ud[0] = byte(call, r[4].uw[0] + 0x40);
            byte(call, r[4].uw[0] + 0x48) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L210474:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x210464))
                    return;
                goto L210464;
            }
        }
        r[3].ud[0] = 6;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[5] = {};
            goto L2104a8;
        L210498:
            r[4].ud[0] = sx(r[5].uw[0] + call.sp());
            r[3].ud[0] = byte(call, r[4].uw[0] + 0x38);
            byte(call, r[4].uw[0] + 0x48) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L2104a8:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x210498))
                    return;
                goto L210498;
            }
        }
        r[3].ud[0] = sx(r[17].uw[0] + call.sp());
        r[3].ud[0] = byte(call, r[3].uw[0] + 0x48);
        word(call, r[16].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + 0x4a);
        word(call, r[16].uw[0] + 0x4) = r[3].uw[0];
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x2103f0, 0x21044c, 0x210464, 0x210498);

    // CalMoveToMenuIcon(): it calls GetEditMenuMax, GetEditMenuIconPos, fptosi, abs.
    DC_ROUTINE(0x2108f0, "CalMoveToMenuIcon__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x210924: goto L210924;
        case 0x210948: goto L210948;
        case 0x210988: goto L210988;
        case 0x210994: goto L210994;
        case 0x210a0c: goto L210a0c;
        case 0x210a18: goto L210a18;
        case 0x210934: goto L210934;
        default: break;
        }
        call.open(0x90, saves);
        r[18] = {};
        r[19] = {};
        if (call.callGuest(8, 0x2102e0, 0x210924)) // GetEditMenuMax
            return;
    L210924:
        r[20] = r[2];
        r[21] = {};
        goto L210a64;
    L210934:
        r[22] = {};
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x88);
        if (call.callGuest(8, 0x2103f0, 0x210948)) // GetEditMenuIconPos
            return;
    L210948:
        r[16].ud[0] = sx(r[21].uw[0] << 3);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef20;
        r[17].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, call.sp() + 0x88);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[12], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        if (call.callGuest(8, 0x1110b0, 0x210988)) // fptosi
            return;
    L210988:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x210994)) // abs
            return;
    L210994:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2109cc;
        }
        f[0] = word(call, call.sp() + 0x88);
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
    L2109cc:
        r[17].ud[0] = sx(call.sp() + 0x8c);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef24;
        r[16].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        f[1] = word(call, r[16].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[12], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[0];
        if (call.callGuest(8, 0x1110b0, 0x210a0c)) // fptosi
            return;
    L210a0c:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x210a18)) // abs
            return;
    L210a18:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L210a50;
        }
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[16].uw[0]) = f[0];
        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
    L210a50:
        r[2].ud[0] = sd(r[22].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        }
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
    L210a64:
        r[2].ud[0] = sd(r[21].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x210934))
                return;
            goto L210934;
        }
        r[2].ud[0] = sd(r[19].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = 1;
        }
        r[2] = r[18];
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x2108f0, 0x210924, 0x210948, 0x210988, 0x210994, 0x210a0c, 0x210a18, 0x210934);

    // EditMenuSelectDraw(): it calls DrawMoveMenuIcon, GetEditMenuMax, GetMenuIconInfo, DrawMenuWaku, fptosi,
    // DrawMenuObjectVibe, ClsMes::MakeMesWin.
    DC_ROUTINE(0x211780, "EditMenuSelectDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x2117a0: goto L2117a0;
        case 0x2117a8: goto L2117a8;
        case 0x2118e0: goto L2118e0;
        case 0x211924: goto L211924;
        case 0x211934: goto L211934;
        case 0x211948: goto L211948;
        case 0x211960: goto L211960;
        case 0x21198c: goto L21198c;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        if (call.callGuest(8, 0x2104f0, 0x2117a0)) // DrawMoveMenuIcon
            return;
    L2117a0:
        if (call.callGuest(8, 0x2102e0, 0x2117a8)) // GetEditMenuMax
            return;
    L2117a8:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().edCur.row));
        f[0] = r[4].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 0x41800000;
        f[2] = r[3].uw[0];
        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
        r[3].ud[0] = 0x42400000;
        f[0] = r[3].uw[0];
        f[20] = bozo::fadd(call.ctx, f[0], f[1]);
        r[3].ud[0] = 6;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = r[4].ud[0] << 56;
            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 56);
            r[3].ud[0] = sx(r[2].uw[0] - 0x2);
            if (r[5].ud[0] == r[3].ud[0])
            {
                f[20] = bozo::fsub(call.ctx, f[20], f[2]);
            }
            r[3].ud[0] = sx(r[2].uw[0] - 0x1);
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x42400000;
                f[0] = r[3].uw[0];
                f[20] = bozo::fsub(call.ctx, f[20], f[0]);
            }
        }
        r[3].ud[0] = 5;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = r[4].ud[0] << 56;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x42000000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fsub(call.ctx, f[20], f[0]);
            }
        }
        r[2].ud[0] = 0x42200000;
        f[1] = r[2].uw[0];
        f[0] = r[4].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42980000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fadd(call.ctx, f[0], f[1]);
        r[1].ud[0] = 0x1da0000;
        f[2] = world().edCur.x;
        f[1] = bozo::fsub(call.ctx, f[20], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        r[1].ud[0] = 0x1da0000;
        world().edCur.x = f[0];
        r[1].ud[0] = 0x1da0000;
        f[2] = world().edCur.y;
        f[1] = bozo::fsub(call.ctx, f[21], f[2]);
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        r[1].ud[0] = 0x1da0000;
        world().edCur.y = f[0];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().edCur.row));
        r[2].ud[0] = sx(call.gpRelative(-0x76f8));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (call.callGuest(8, 0x22df40, 0x2118e0)) // GetMenuIconInfo
            return;
    L2118e0:
        r[17] = r[2];
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1c));
        r[4].ud[0] = sx(r[2].uw[0] + 0x4a);
        r[2].ud[0] = 0x41900000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        r[2].ud[0] = 0x41700000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fsub(call.ctx, f[21], f[0]);
        r[5].ud[0] = 0x28;
        r[6] = {};
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x217b00, 0x211924)) // DrawMenuWaku
            return;
    L211924:
        r[1].ud[0] = 0x1da0000;
        f[12] = world().edCur.x;
        if (call.callGuest(8, 0x1110b0, 0x211934)) // fptosi
            return;
    L211934:
        r[16] = r[2];
        r[1].ud[0] = 0x1da0000;
        f[12] = world().edCur.y;
        if (call.callGuest(8, 0x1110b0, 0x211948)) // fptosi
            return;
    L211948:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x216f40, 0x211960)) // DrawMenuObjectVibe
            return;
    L211960:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x24)));
        if (r[3].ud[0] != r[5].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x150550, 0x21198c)) // ClsMes::MakeMesWin
                return;
        }
    L21198c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x211780, 0x2117a0, 0x2117a8, 0x2118e0, 0x211924, 0x211934, 0x211948, 0x211960, 0x21198c);

    // EditMenuToExitDraw(): it calls DrawMoveMenuIcon.
    DC_ROUTINE(0x211d40, "EditMenuToExitDraw__Fv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x211d50: goto L211d50;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x2104f0, 0x211d50)) // DrawMoveMenuIcon
            return;
    L211d50:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x211d40, 0x211d50);

    // AtoraMoveDraw(): a leaf (no calls).
    DC_ROUTINE(0x2120d0, "AtoraMoveDraw__Fv", leaf, v0)
    {
        return;
    }

    // AtoraMove(): it calls EditMenuExit.
    DC_ROUTINE(0x2120e0, "AtoraMove__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2120f0: goto L2120f0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x210da0, 0x2120f0)) // EditMenuExit
            return;
    L2120f0:
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d20000;
        world().editMenuStatus.mode = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2120e0, 0x2120f0);
}
