// The dungeon's escape question (the menu's "leave the dungeon?"): DngEscapeMsgInit loads its picture (d0<n>o.img,
// <n> the dungeon's) and opens its two message windows, DngEscapeMsgLoop takes the answer (left/right picks, O
// answers) and DngEscapeMsgDraw draws the picture and windows under a fade. The second window, the picture's texture,
// its block, the answered flag and the fade and choice left guest RAM for the native world (world.h: escape...); the
// first window is the monster name window's (src/monstername.cpp).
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
        uint64_t sh(uint16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kTextures = 0x1c75870, kPad = 0x1cbc540, kItemStep = 0x1dabc10, kSprintf = 0x105058,
                           kMakeMesWin = 0x150550, kDown = 0x12b870, kSePlay = 0x22cef0, kFade = 0x22d280,
                           kReload = 0x22d0e0, kStep = 0x14dd90, kDrawMesWin = 0x153310;
    }

    // void DngEscapeMsgInit(ClsMes *name, ClsMes *question, int message): nothing without both windows or the
    // dungeon (dunStatus). Its picture (the menu texture folder's d0<n>o.img, n its number + 1) loaded from the pack
    // into block 23 (0x293C20's load record), the pad in menu mode repeating, the texture d0<n>o found. The first
    // window (the language's colour of gp - 0x7700's, x 140) made from message + 0x14, the second message 12, placed
    // 38 left of its width from 640, at 320. Choice 1, not answered, fade 128.
    DC_ROUTINE(0x20ef90, "DngEscapeMsgInit__FP6ClsMesP6ClsMesi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20efec: goto dir;
        case 0x20effc: goto copied;
        case 0x20f010: goto joined;
        case 0x20f024: goto named;
        case 0x20f038: goto loaded;
        case 0x20f050: goto copy;
        case 0x20f094: goto deleted;
        case 0x20f0a4: goto cleaned;
        case 0x20f0bc: goto blocked;
        case 0x20f0d0: goto menuMode;
        case 0x20f0ec: goto repeating;
        case 0x20f108: goto textureNamed;
        case 0x20f120: goto found;
        case 0x20f134: goto language;
        case 0x20f188: goto first;
        case 0x20f1cc: goto second;
        case 0x20f1e0: goto measured;
        default: break;
        }
        call.open(0x110, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        if (r[20].ud[0] == 0 || r[19].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(world().dunStatus);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[3].uw[0]))));
        r[16].ud[0] = sx(r[2].uw[0] + 1);
        if (call.callGuest(8, 0x22b9f0, 0x20efec)) // GetMenuTextureDir
            return;
    dir:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[2];
        if (call.callGuest(8, 0x105568, 0x20effc)) // strcpy
            return;
    copied:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e1b8); // "d0%do.img"
        if (call.callGuest(8, 0x1052f0, 0x20f010)) // strcat
            return;
    joined:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        r[6] = r[16];
        if (call.callGuest(8, kSprintf, 0x20f024)) // over its own format
            return;
    named:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x10c);
        if (call.callGuest(8, 0x13f360, 0x20f038)) // LoadFile
            return;
    loaded:
        r[17].ud[0] = 0x17;
        r[6].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x293c20);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[3].ud[0] = 2;
        for (;;)
        {
        copy:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (!(static_cast<int64_t>(r[3].ud[0]) > 0))
                break;
            if (call.checkpoint(32, 0x20f050))
                return;
        }
        call.ctx->fu[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = call.ctx->fu[2];
        r[5].ud[0] = 0x17;
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xa4) = 0x17;
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0xac) = r[6].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xb0) = 0x17;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133700, 0x20f094)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x20f0a4)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffffu);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1340c0, 0x20f0bc)) // CTextureManager::LoadTextureBlockEX
            return;
    blocked:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x20f0d0)) // CGamePad::MenuModeOn
            return;
    menuMode:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x12b560, 0x20f0ec)) // CGamePad::SetAutoRepeat
            return;
    repeating:
        r[4].ud[0] = sx(call.sp() + 0xe8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7708)}; // "d0%do"
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        r[5] = r[4];
        r[6] = r[16];
        if (call.callGuest(8, kSprintf, 0x20f108))
            return;
    textureNamed:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(call.sp() + 0xe8);
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, 0x1312d0, 0x20f120)) // CTextureManager::GetTexture
            return;
    found:
        w.escapeTexture = r[2].uw[0];
        w.monsterNameMes = r[20].uw[0];
        w.escapeMes = r[19].uw[0];
        if (call.callGuest(8, 0x22ba00, 0x20f134)) // GetMenuLangFlag
            return;
    language:
        r[5].ud[0] = sx(call.sp() + 0xf0);
        call.ctx->fu[0] = gpWord(call, -0x7700);
        r[4].ud[0] = sh(*Ptr<uint16_t>{call.ram, call.gpRelative(-0x76fc)});
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, call.gpRelative(-0x76fa)};
        word(call, r[5].uw[0]) = call.ctx->fu[0];
        *Ptr<uint16_t>{call.ram, r[5].uw[0] + 4} = static_cast<uint16_t>(r[4].uw[0]);
        *Ptr<uint8_t>{call.ram, r[5].uw[0] + 6} = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, r[2].uw[0] + 0xf0};
        r[2].ud[0] = sx(w.monsterNameMes);
        DC_FIELD(ClsMes, x, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x8c;
        word(call, w.monsterNameMes + 4) = 0x8c;
        r[3].ud[0] = sx(0xffffffffu);
        word(call, w.monsterNameMes + 0x16bc) = 0xffffffff;
        r[5].ud[0] = sx(r[18].uw[0] + 0x14);
        r[4].ud[0] = sx(w.monsterNameMes);
        if (call.callGuest(8, kMakeMesWin, 0x20f188)) // ClsMes::MakeMesWin
            return;
    first:
    {
        r[2].ud[0] = sx(0x293c48);
        r[4].ud[0] = sx(call.sp() + 0xf8);
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0]};
        call.ctx->fu[0] = word(call, r[2].uw[0] + 8);
        r[2].ud[0] = sh(*Ptr<uint16_t>{call.ram, r[2].uw[0] + 0xc});
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[3].ud[0];
        word(call, r[4].uw[0] + 8) = call.ctx->fu[0];
        *Ptr<uint16_t>{call.ram, r[4].uw[0] + 0xc} = static_cast<uint16_t>(r[2].uw[0]);
        r[16].ud[0] = 0x280;
        r[3].ud[0] = sx(0xffffffffu);
        r[2].ud[0] = sx(w.escapeMes);
        word(call, w.escapeMes + 0x16bc) = 0xffffffff;
        r[4].ud[0] = sx(w.escapeMes);
        r[5].ud[0] = 0xc;
        if (call.callGuest(8, kMakeMesWin, 0x20f1cc))
            return;
    }
    second:
        r[4].ud[0] = sx(w.escapeMes);
        r[5].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]));
        r[6].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x14fd60, 0x20f1e0)) // ClsMes::NeedMesWinWH
            return;
    measured:
        r[16].ud[0] = sx(r[16].uw[0] - DC_MEMBER(MesWinSize, widthPx, call.ram, call.sp() + 0xd8));
        r[3].ud[0] = sx(w.escapeMes);
        DC_FIELD(ClsMes, x, call.ram, r[3].uw[0]) = r[16].uw[0] - 0x26;
        r[4].ud[0] = 0x140;
        DC_FIELD(ClsMes, y, call.ram, r[3].uw[0]) = 0x140;
        r[3].ud[0] = 1;
        w.escapeChoice = 1;
        w.escapeAnswered = 0;
        r[3].ud[0] = 0x80;
        w.escapeFade = 0x80;
        w.escapeTextureBlock = 0x17;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x20ef90, 0x20efec, 0x20effc, 0x20f010, 0x20f024, 0x20f038, 0x20f050, 0x20f094, 0x20f0a4, 0x20f0bc,
               0x20f0d0, 0x20f0ec, 0x20f108, 0x20f120, 0x20f134, 0x20f188, 0x20f1cc, 0x20f1e0);

    // void DngEscapeMsgDraw(): the screen under the menu's fade (128); with both windows, the picture (its block's
    // textures sent again) full size, the windows stepped and drawn (the first's textures sent again, bilinear off,
    // it shown); the fade 3 a frame toward 128 once answered, toward 0 before, and the screen under it.
    DC_ROUTINE(0x20f240, "DngEscapeMsgDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20f254: goto faded;
        case 0x20f280: goto reloaded;
        case 0x20f298: goto pictured;
        case 0x20f2a8: goto reloaded2;
        case 0x20f2b4: goto bilinear;
        case 0x20f2cc: goto stepped;
        case 0x20f2d8: goto stepped2;
        case 0x20f2e4: goto drawn;
        case 0x20f2f0: goto drawn2;
        case 0x20f350: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = 0x80;
        if (call.callGuest(8, kFade, 0x20f254)) // AllFadeForMenu
            return;
    faded:
        r[3].ud[0] = sx(w.monsterNameMes);
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(w.escapeMes);
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sh(w.escapeTextureBlock);
        if (call.callGuest(8, kReload, 0x20f280)) // MenuTextureReload
            return;
    reloaded:
        r[4].ud[0] = sx(w.escapeTexture);
        r[5] = {};
        r[6] = {};
        r[7].ud[0] = 0x80;
        if (call.callGuest(8, 0x2327d0, 0x20f298)) // DrawFullSizePicture
            return;
    pictured:
        r[2].ud[0] = sx(w.monsterNameMes);
        r[4].ud[0] = sx(DC_FIELD(ClsMes, fontTexture, call.ram, r[2].uw[0]));
        if (call.callGuest(8, kReload, 0x20f2a8))
            return;
    reloaded2:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x20f2b4)) // setbilinear
            return;
    bilinear:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(w.monsterNameMes);
        DC_FIELD(ClsMes, fitToText, call.ram, r[2].uw[0]) = 1;
        r[4].ud[0] = sx(w.monsterNameMes);
        if (call.callGuest(8, kStep, 0x20f2cc)) // ClsMes::Step
            return;
    stepped:
        r[4].ud[0] = sx(w.escapeMes);
        if (call.callGuest(8, kStep, 0x20f2d8))
            return;
    stepped2:
        r[4].ud[0] = sx(w.monsterNameMes);
        if (call.callGuest(8, kDrawMesWin, 0x20f2e4)) // ClsMes::DrawMesWin
            return;
    drawn:
        r[4].ud[0] = sx(w.escapeMes);
        if (call.callGuest(8, kDrawMesWin, 0x20f2f0))
            return;
    drawn2:
        if (w.escapeAnswered != 0)
        {
            w.escapeFade = static_cast<uint16_t>(static_cast<int16_t>(w.escapeFade) + 3);
            if (static_cast<int16_t>(w.escapeFade) >= 129)
                w.escapeFade = 0x80;
        }
        else
        {
            w.escapeFade = static_cast<uint16_t>(static_cast<int16_t>(w.escapeFade) - 3);
            if (static_cast<int16_t>(w.escapeFade) < 0)
                w.escapeFade = 0;
        }
        r[2].ud[0] = sh(w.escapeFade);
        r[4].ud[0] = sh(w.escapeFade);
        if (call.callGuest(8, kFade, 0x20f350))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20f240, 0x20f254, 0x20f280, 0x20f298, 0x20f2a8, 0x20f2b4, 0x20f2cc, 0x20f2d8, 0x20f2e4, 0x20f2f0,
               0x20f350);

    // int DngEscapeMsgLoop(): unanswered, left/right (0x5000) swaps the choice 1/2 with a sound, the first window's
    // cursor on it; O (0x40) answers (sound 1), X (0x20) only sounds (2). Answered and faded up, the pad back out of
    // menu mode, the item volume checked, the cursor off: the choice. The item step and the draw; 0 till then.
    DC_ROUTINE(0x20f360, "DngEscapeMsgLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20f390: goto swapped;
        case 0x20f3d4: goto sounded;
        case 0x20f3f8: goto answered;
        case 0x20f410: goto answerSound;
        case 0x20f424: goto cancelled;
        case 0x20f438: goto step;
        case 0x20f464: goto repeatOff;
        case 0x20f474: goto menuOff;
        case 0x20f484: goto checked;
        case 0x20f4a4: goto stepped;
        case 0x20f4ac: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[2].ud[0] = sh(w.escapeAnswered);
        if (r[2].ud[0] != 0)
            goto done;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x5000;
        if (call.callGuest(8, kDown, 0x20f390)) // CGamePad::Down
            return;
    swapped:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sh(w.escapeChoice);
            r[3].ud[0] = 2;
            r[2].ud[0] = 1;
            if (r[4].ud[0] == 2)
                w.escapeChoice = 1;
            else if (r[4].ud[0] == 1)
                w.escapeChoice = 2;
            r[4] = {};
            if (call.callGuest(8, kSePlay, 0x20f3d4)) // ComMenuSePlay
                return;
        }
    sounded:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(w.escapeChoice)) - 1));
        r[3].ud[0] = sx(w.monsterNameMes);
        DC_FIELD(ClsMes, cursorLine, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, kDown, 0x20f3f8))
            return;
    answered:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 1;
            w.escapeAnswered = 1;
            if (call.callGuest(8, kSePlay, 0x20f410))
                return;
        }
    answerSound:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, kDown, 0x20f424))
            return;
    cancelled:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 2;
            if (call.callGuest(8, kSePlay, 0x20f438))
                return;
            goto step;
        done:
            r[2].ud[0] = static_cast<int64_t>(sh(w.escapeFade)) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = sh(w.escapeChoice);
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = sx(kPad);
                if (call.callGuest(8, 0x12b8f0, 0x20f464)) // CGamePad::AutoRepeatOff
                    return;
            repeatOff:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = sx(kPad);
                if (call.callGuest(8, 0x12b930, 0x20f474)) // CGamePad::MenuModeOff
                    return;
            menuOff:
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = sx(kItemStep);
                if (call.callGuest(8, 0x235720, 0x20f484)) // CMenuItemStep::CheckItemVolume
                    return;
            checked:
                r[3].ud[0] = sx(w.monsterNameMes);
                r[2].ud[0] = sx(0xffffffffu);
                DC_FIELD(ClsMes, cursorLine, call.ram, r[3].uw[0]) = 0xffffffff;
            }
        }
    step:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(kItemStep);
        r[5].ud[0] = 0x3c;
        if (call.callGuest(8, 0x2356d0, 0x20f4a4)) // CMenuItemStep::LoopStep
            return;
    stepped:
        if (call.callGuest(8, 0x20f240, 0x20f4ac)) // DngEscapeMsgDraw
            return;
    out:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20f360, 0x20f390, 0x20f3d4, 0x20f3f8, 0x20f410, 0x20f424, 0x20f438, 0x20f464, 0x20f474, 0x20f484,
               0x20f4a4, 0x20f4ac);
}
