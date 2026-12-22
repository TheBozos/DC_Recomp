// The dungeon's escape question (the menu's "leave the dungeon?"): DngEscapeMsgInit loads its picture (d0<n>o.img,
// <n> the dungeon's) and opens its two message windows, DngEscapeMsgLoop takes the answer (left/right picks, O
// answers) and DngEscapeMsgDraw draws the picture and windows under a fade. The second window, the picture's texture,
// its block, the answered flag and the fade and choice left guest RAM for the native world (world.h: escape...); the
// first window is the monster name window's (src/monstername.cpp).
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
    DC_FUNCTION(0x20ef90, "DngEscapeMsgInit__FP6ClsMesP6ClsMesi", void, DngEscapeMsgInit, (int name, int question, int message))
    {
        Frame<0x110> frame;
        World &w = world();
        if (!name)
            return;
        if (!question)
            return;
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        if (!dunStatus)
            return;
        int n = int8_t(dunStatus->dungeon) + 1;
        strcpy(frame + 0x60, GetMenuTextureDir());
        strcat(frame + 0x60, 0x29e1b8 /* "d0%do.img" */);
        int n2 = frame + 0x60;
        sprintf(n2, n2, n);
        LoadFile(frame + 0x60, w.readBuffer, frame + 0x10c);
        int readBuffer = w.readBuffer;
        int i = 0x293c20;
        int i2 = frame + 0xa0;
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
        Member(TextureFileEntry, slot, frame + 0xa4) = 23;
        Pointer<TextureFileEntry>(frame + 0xac)->name = readBuffer;
        Member(TextureFileEntry, slot, frame + 0xb0) = 23;
        CTextureManager_DeleteTextureBlock(kTextures, 23);
        CTextureManager_CleanUpTextureList(kTextures);
        CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0xa0);
        CGamePad_MenuModeOn(kPad, 120);
        CGamePad_SetAutoRepeat(kPad, 61440, 30, 5);
        int n3 = frame + 0xe8;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a20e8);
        sprintf(n3, n3, n, 5);
        w.escapeTexture = CTextureManager_GetTexture2(kTextures, frame + 0xe8, -1);
        w.monsterNameMes = name;
        w.escapeMes = question;
        int menuLangFlag = GetMenuLangFlag();
        int n4 = frame + 0xf0;
        int n5 = int16_t(*Pointer<uint16_t>(0x2a20f4));
        int n6 = *Pointer<uint8_t>(0x2a20f6);
        *Pointer<uint32_t>(n4) = *Pointer<uint32_t>(0x2a20f0);
        *Pointer<uint16_t>(n4 + 4) = n5;
        *Pointer<uint8_t>(n4 + 6) = n6;
        Pointer<ClsMes>(w.monsterNameMes)->x = *Pointer<uint8_t>(menuLangFlag + (frame + 0) + 240);
        *Pointer<uint32_t>(w.monsterNameMes + 4) = 140;
        *Pointer<uint32_t>(w.monsterNameMes + 5820) = -1;
        ClsMes_MakeMesWin(w.monsterNameMes, message + 20);
        int n7 = frame + 0xf8;
        Float f = asFloat(*Pointer<uint32_t>(0x293c50));
        int n8 = int16_t(*Pointer<uint16_t>(0x293c54));
        *Pointer<uint64_t>(n7) = *Pointer<uint64_t>(0x293c48);
        *Pointer<uint32_t>(n7 + 8) = f.bits;
        *Pointer<uint16_t>(n7 + 12) = n8;
        *Pointer<uint32_t>(w.escapeMes + 5820) = -1;
        ClsMes_MakeMesWin(w.escapeMes, 12);
        Pointer<ClsMes> escapeMes(w.escapeMes);
        ClsMes_NeedMesWinWH(escapeMes, escapeMes->mesId, frame + 0xd0);
        Pointer<ClsMes> escapeMes2(w.escapeMes);
        escapeMes2->x = 640 - Member(MesWinSize, widthPx, frame + 0xd8) - 38;
        escapeMes2->y = 320;
        w.escapeChoice = 1;
        w.escapeAnswered = 0;
        w.escapeFade = 128;
        w.escapeTextureBlock = 23;
    }

    // void DngEscapeMsgDraw(): the screen under the menu's fade (128); with both windows, the picture (its block's
    // textures sent again) full size, the windows stepped and drawn (the first's textures sent again, bilinear off,
    // it shown); the fade 3 a frame toward 128 once answered, toward 0 before, and the screen under it.
    DC_FUNCTION(0x20f240, "DngEscapeMsgDraw__Fv", void, DngEscapeMsgDraw, ())
    {
        World &w = world();
        AllFadeForMenu(128);
        if (!w.monsterNameMes)
            return;
        if (!w.escapeMes)
            return;
        MenuTextureReload(int16_t(w.escapeTextureBlock));
        DrawFullSizePicture(w.escapeTexture, 0, 0, 128);
        MenuTextureReload(Pointer<ClsMes>(w.monsterNameMes)->fontTexture);
        setbilinear(0);
        Pointer<ClsMes>(w.monsterNameMes)->fitToText = 1;
        ClsMes_Step(w.monsterNameMes);
        ClsMes_Step(w.escapeMes);
        ClsMes_DrawMesWin(w.monsterNameMes);
        ClsMes_DrawMesWin(w.escapeMes);
        if (w.escapeAnswered)
        {
            w.escapeFade += 3;
            if (int16_t(w.escapeFade) >= 129)
                w.escapeFade = 128;
        }
        else
        {
            w.escapeFade -= 3;
            if (int16_t(w.escapeFade) < 0)
                w.escapeFade = 0;
        }
        AllFadeForMenu(int16_t(w.escapeFade));
    }

    // int DngEscapeMsgLoop(): unanswered, left/right (0x5000) swaps the choice 1/2 with a sound, the first window's
    // cursor on it; O (0x40) answers (sound 1), X (0x20) only sounds (2). Answered and faded up, the pad back out of
    // menu mode, the item volume checked, the cursor off: the choice. The item step and the draw; 0 till then.
    DC_FUNCTION(0x20f360, "DngEscapeMsgLoop__Fv", int, DngEscapeMsgLoop, ())
    {
        World &w = world();
        int escapeChoice = 0;
        if (w.escapeAnswered)
        {
            if (int16_t(w.escapeFade) >= 128)
            {
                escapeChoice = int16_t(w.escapeChoice);
                CGamePad_AutoRepeatOff(kPad);
                CGamePad_MenuModeOff(kPad);
                CMenuItemStep_CheckItemVolume(kItemStep);
                Pointer<ClsMes>(w.monsterNameMes)->cursorLine = -1;
            }
        }
        else
        {
            if (CGamePad_Down(kPad, 20480))
            {
                int escapeChoice2 = int16_t(w.escapeChoice);
                if (escapeChoice2 == 2)
                    w.escapeChoice = 1;
                else if (escapeChoice2 == 1)
                    w.escapeChoice = 2;
                ComMenuSePlay(0);
            }
            Pointer<ClsMes>(w.monsterNameMes)->cursorLine = int16_t(w.escapeChoice) - 1;
            if (CGamePad_Down(kPad, 64))
            {
                w.escapeAnswered = 1;
                ComMenuSePlay(1);
            }
            if (CGamePad_Down(kPad, 32))
                ComMenuSePlay(2);
        }
        CMenuItemStep_LoopStep(kItemStep, 60);
        DngEscapeMsgDraw();
        return escapeChoice;
    }
}
