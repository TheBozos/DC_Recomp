// The dungeon's escape question (the menu's "leave the dungeon?"): DngEscapeMsgInit loads its picture (d0<n>o.img,
// <n> the dungeon's) and opens its two message windows, DngEscapeMsgLoop takes the answer (left/right picks, O
// answers) and DngEscapeMsgDraw draws the picture and windows under a fade. The second window, the picture's texture,
// its block, the answered flag and the fade and choice left guest RAM for the native world (world.h: escape...); the
// first window is the monster name window's (src/monstername.cpp).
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

    // void DngEscapeMsgInit(ClsMes *name, ClsMes *question, int message): nothing without both windows or the
    // dungeon (dunStatus). Its picture (the menu texture folder's d0<n>o.img, n its number + 1) loaded from the pack
    // into block 23 (0x293C20's load record), the pad in menu mode repeating, the texture d0<n>o found. The first
    // window (the language's colour of gp - 0x7700's, x 140) made from message + 0x14, the second message 12, placed
    // 38 left of its width from 640, at 320. Choice 1, not answered, fade 128.
    DC_FUNCTION(0x20ef90, "DngEscapeMsgInit__FP6ClsMesP6ClsMesi", void, DngEscapeMsgInit, (int name2, int question, int message))
    {
        Frame<0x110> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0xa0);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0xac);
        Pointer<MesWinSize> mesWinSize(frame + 0xd0);
        World &w = world();
        if (!name2)
            return;
        if (!question)
            return;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        if (!dunStatus)
            return;
        int n = dunStatus->dungeon + 1;
        strcpy(frame + 0x60, GetMenuTextureDir());
        strcat(frame + 0x60, 0x29e1b8 /* "d0%do.img" */);
        sprintf(int(frame + 0x60), int(frame + 0x60), n);
        LoadFile(frame + 0x60, w.readBuffer, frame + 0x10c);
        int readBuffer = w.readBuffer;
        int i = 0x293c20;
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
        textureFileEntry->slot = 23;
        textureFileEntry2->name = readBuffer;
        textureFileEntry2->slot = 23;
        CTextureManager_DeleteTextureBlock(TexManager, 23);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        CGamePad_MenuModeOn(GamePad, 120);
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        *Pointer<uint64_t>(frame + 0xe8) = *Pointer<uint64_t>(0x2a20e8 /* "d0%do" */);
        sprintf(int(frame + 0xe8), int(frame + 0xe8), n, 5);
        w.escapeTexture = CTextureManager_GetTexture2(TexManager, frame + 0xe8, -1);
        w.monsterNameMes = Pointer<ClsMes>(name2);
        w.escapeMes = Pointer<ClsMes>(question);
        int menuLangFlag = GetMenuLangFlag();
        int n2 = int16_t(*Pointer<uint16_t>(0x2a20f4));
        int n3 = *Pointer<uint8_t>(0x2a20f6);
        *Pointer<uint32_t>(frame + 0xf0) = *Pointer<uint32_t>(0x2a20f0);
        *Pointer<uint16_t>(frame + 0xf0 + 4) = n2;
        *Pointer<uint8_t>(frame + 0xf0 + 6) = n3;
        w.monsterNameMes->x = *Pointer<uint8_t>(menuLangFlag + (frame + 0) + 240);
        w.monsterNameMes->y = 140;
        w.monsterNameMes->mesId = -1;
        ClsMes_MakeMesWin(w.monsterNameMes, message + 20);
        Float f2 = asFloat(*Pointer<uint32_t>(0x293c50));
        int n4 = int16_t(*Pointer<uint16_t>(0x293c54));
        *Pointer<uint64_t>(frame + 0xf8) = *Pointer<uint64_t>(0x293c48);
        *Pointer<uint32_t>(frame + 0xf8 + 8) = f2.bits;
        *Pointer<uint16_t>(frame + 0xf8 + 12) = n4;
        w.escapeMes->mesId = -1;
        ClsMes_MakeMesWin(w.escapeMes, 12);
        Pointer<ClsMes> escapeMes = w.escapeMes;
        ClsMes_NeedMesWinWH(escapeMes, escapeMes->mesId, mesWinSize);
        Pointer<ClsMes> escapeMes2 = w.escapeMes;
        escapeMes2->x = 640 - mesWinSize->widthPx - 38;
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
        MenuTextureReload(w.escapeTextureBlock);
        DrawFullSizePicture(w.escapeTexture, 0, 0, 128);
        MenuTextureReload(w.monsterNameMes->fontTexture);
        setbilinear(0);
        w.monsterNameMes->fitToText = 1;
        ClsMes_Step(w.monsterNameMes);
        ClsMes_Step(w.escapeMes);
        ClsMes_DrawMesWin(w.monsterNameMes);
        ClsMes_DrawMesWin(w.escapeMes);
        if (w.escapeAnswered)
        {
            w.escapeFade += 3;
            if (w.escapeFade >= 129)
                w.escapeFade = 128;
        }
        else
        {
            w.escapeFade -= 3;
            if (w.escapeFade < 0)
                w.escapeFade = 0;
        }
        AllFadeForMenu(w.escapeFade);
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
            if (w.escapeFade >= 128)
            {
                escapeChoice = w.escapeChoice;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                CMenuItemStep_CheckItemVolume(ItemVolumeStep);
                w.monsterNameMes->cursorLine = -1;
            }
        }
        else
        {
            if (CGamePad_Down(GamePad, 20480))
            {
                int escapeChoice2 = w.escapeChoice;
                if (escapeChoice2 == 2)
                    w.escapeChoice = 1;
                else if (escapeChoice2 == 1)
                    w.escapeChoice = 2;
                ComMenuSePlay(0);
            }
            w.monsterNameMes->cursorLine = w.escapeChoice - 1;
            if (CGamePad_Down(GamePad, 64))
            {
                w.escapeAnswered = 1;
                ComMenuSePlay(1);
            }
            if (CGamePad_Down(GamePad, 32))
                ComMenuSePlay(2);
        }
        CMenuItemStep_LoopStep(ItemVolumeStep, 60);
        DngEscapeMsgDraw();
        return escapeChoice;
    }
}
