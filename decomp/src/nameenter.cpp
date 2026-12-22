// The name entry (InitNameRegist, NameEnterKey, NameEnterDraw and their draws): its name, textures and table left
// guest RAM for the native world (world.h: name...), and its state is a typed record there (world.h: NameSelect, was
// 0x1DABC40).
#include "dc/decomp/ps2float.h"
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

    // void InitNameRegist(int, int, ...): the name entry set up: the character and its name (nameEnterChara,
    // nameEnterName), the cursor.
    DC_FUNCTION(0x2384a0, "InitNameRegist__FiiP1", void, InitNameRegist, (int a0, int a1, int a2))
    {
        World &w = world();
        int readBuffer = a2;
        StartReadBG();
        if (!readBuffer)
            readBuffer = w.readBuffer;
        LoadFileBGMenuData(0x29f5d0 /* "nameregi.pak" */, MenuCalcBufAlignment(readBuffer));
        w.nameSelect.lang = GetMenuLangFlag();
        CGamePad_MenuModeOn(GamePad, 120);
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 9);
        w.nameSelect.chara = a0;
        w.nameSelect.focus = 4;
        w.nameSelect.cursor = 0;
        int lang = w.nameSelect.lang;
        if (lang != 1 && !lang)
            w.nameSelect.table = 0;
        else
            w.nameSelect.table = 2;
        w.nameSelect.row = 0;
        w.nameSelect.state = 1;
        w.nameSelect.frames = 0;
        w.nameSelect.drawn = 0;
        w.nameSelect.textureBlock = a1;
        w.nameSelect.x = 100.0f;
        w.nameSelect.y = 242.0f;
        w.nameSelect.blink = 0;
        w.nameEnterName = Pointer<SaveCharaName>(CSaveData_GetCharaName(w.saveDataPtr, w.nameSelect.chara));
        NameDefaultSet(w.nameSelect.chara);
        w.nameSelect.length = 0;
    }

    // void DrawCharaName(int, int, int, int, int): a character's name drawn.
    DC_FUNCTION(0x238760, "DrawCharaName__Fiiiii", void, DrawCharaName, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        World &w = world();
        int i = a1;
        Float texture2 = asFloat(nameTextureInit().texture2);
        *Pointer<uint64_t>(frame + 0x88) = *Pointer<uint64_t>(0x2959c0);
        *Pointer<uint32_t>(frame + 0x88 + 8) = texture2.bits;
        *Pointer<uint32_t>(frame + 0x88) = w.nameTexture3;
        *Pointer<uint32_t>(frame + 0x8c) = w.nameTexture2;
        *Pointer<uint32_t>(frame + 0x90) = w.nameTexture1;
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            int nameTextureInfo = GetNameTextureInfo(frame + 0x88, w.nameEnterName->text[i2], frame + 0x98, frame + 0x9c);
            int n = *Pointer<uint32_t>(frame + 0x9c);
            intRect2->x = *Pointer<uint32_t>(frame + 0x98);
            intRect2->y = n;
            intRect2->w = 22;
            intRect2->h = 22;
            intRect->x = i;
            intRect->y = a2;
            intRect->w = 22;
            intRect->h = 22;
            int n2 = a3 & 255;
            DrawMenu2DSprite2(nameTextureInfo, intRect, intRect2, n2, n2, n2, a4);
            i += 22;
        }
    }

    // void DrawNameRegiWaku(int, int, int, int, int): the name entry's frame drawn.
    DC_FUNCTION(0x238880, "DrawNameRegiWaku__Fiiiii", void, DrawNameRegiWaku, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xd0> frame;
        Pointer<DrawNameRegiWakuFrame> drawNameRegiWakuFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        World &w = world();
        Float f2 = 0.1f * Float(w.nameSelect.blink % 29);
        drawNameRegiWakuFrame->box[0] = fptosi(Float(a0) + f2);
        drawNameRegiWakuFrame->box[1] = fptosi(Float(a1) + f2);
        drawNameRegiWakuFrame->box[2] = fptosi(Float(a0 + a2) - f2);
        drawNameRegiWakuFrame->box[3] = fptosi(Float(a1 + a2) - f2);
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x2959d0);
        int box = int16_t(uint16_t(drawNameRegiWakuFrame->box[0]));
        drawNameRegiWakuFrame->corners[0] = box;
        int box2 = int16_t(uint16_t(drawNameRegiWakuFrame->box[1]));
        drawNameRegiWakuFrame->corners[1] = box2;
        int box3 = int16_t(uint16_t(drawNameRegiWakuFrame->box[2]));
        drawNameRegiWakuFrame->corners[2] = box3;
        drawNameRegiWakuFrame->corners[3] = box2;
        drawNameRegiWakuFrame->corners[4] = box;
        int box4 = int16_t(uint16_t(drawNameRegiWakuFrame->box[3]));
        drawNameRegiWakuFrame->corners[5] = box4;
        drawNameRegiWakuFrame->corners[6] = box3;
        drawNameRegiWakuFrame->corners[7] = box4;
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2959e0);
        for (int i = 0; turn(i < 4); i++)
        {
            int texCorners = drawNameRegiWakuFrame->texCorners[i * 2 + 1];
            intRect2->x = drawNameRegiWakuFrame->texCorners[i * 2];
            intRect2->y = texCorners;
            intRect2->w = 16;
            intRect2->h = 16;
            int corners = drawNameRegiWakuFrame->corners[i * 2 + 1];
            intRect->x = drawNameRegiWakuFrame->corners[i * 2];
            intRect->y = corners;
            intRect->w = 12;
            intRect->h = 12;
            int n = a3 & 255;
            DrawMenu2DSprite2(w.nameTexture0, intRect, intRect2, n, n, n, a4);
        }
    }

    // void DrawCharaNameUp(int, int, int, int): the name being entered drawn above the table.
    DC_FUNCTION(0x238a70, "DrawCharaNameUp__Fiiii", void, DrawCharaNameUp, (int a0, int a1, int a2, int a3))
    {
        Frame<0x190> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        Pointer<IntRect> intRect4(frame + 0xe0);
        Pointer<IntRect> intRect5(frame + 0xf0);
        Pointer<IntRect> intRect6(frame + 0x100);
        Pointer<IntRect> intRect7(frame + 0x110);
        Pointer<IntRect> intRect8(frame + 0x120);
        Pointer<IntRect> intRect9(frame + 0x130);
        Pointer<IntRect> intRect10(frame + 0x140);
        Pointer<IntRect> intRect11(frame + 0x150);
        Pointer<IntRect> intRect12(frame + 0x160);
        Pointer<IntRect> intRect13(frame + 0x170);
        Pointer<IntRect> intRect14(frame + 0x180);
        World &w = world();
        int chara2 = w.nameSelect.chara;
        int n = a0 - 2;
        int n2 = a1 + 14;
        int n3 = 0;
        int n4 = chara2 * 106;
        if (chara2 >= 3)
        {
            n3 = 106;
            n4 = (chara2 - 3) * 106;
        }
        intRect4->x = n3;
        intRect4->y = n4;
        intRect4->w = 106;
        intRect4->h = 106;
        intRect3->x = n;
        intRect3->y = n2;
        intRect3->w = 88;
        intRect3->h = 88;
        DrawMenu2DSprite(w.nameEnterChara, intRect3, intRect4, a3);
        DrawMenuHelpWindow(CTextureManager_GetTexture2(TexManager, 0x29f5e0 /* "window" */, -1), -1, n + 102, n2 + 16, 8.6f, 1.0f, a3);
        intRect6->x = 0;
        intRect6->y = 256;
        intRect6->w = 26;
        intRect6->h = 24;
        intRect5->x = n + 97;
        intRect5->y = n2 + 16;
        intRect5->w = 26;
        intRect5->h = 23;
        int n5 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect5, intRect6, n5, n5, n5, a3);
        intRect8->x = 26;
        intRect8->y = 256;
        intRect8->w = 172;
        intRect8->h = 24;
        intRect7->x = n + 123;
        intRect7->y = n2 + 16;
        intRect7->w = 210;
        intRect7->h = 23;
        int n6 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect7, intRect8, n6, n6, n6, a3);
        intRect10->x = 198;
        intRect10->y = 256;
        intRect10->w = 26;
        intRect10->h = 24;
        intRect9->x = n + 333;
        intRect9->y = n2 + 16;
        intRect9->w = 26;
        intRect9->h = 23;
        int n7 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect9, intRect10, n7, n7, n7, a3);
        MenuTextureReload(atoraNameMes().fontTexture);
        int mesLen_system = ClsMes_GetMesLen_system(AtoraNameMes, chara2 - 1220);
        uint64_t widths45 = nameCharWidths().widths45;
        Float width6 = nameCharWidths().width6;
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(2710000);
        *Pointer<uint64_t>(frame + 0x90 + 16) = widths45;
        *Pointer<uint32_t>(frame + 0x90 + 24) = width6.bits;
        atoraNameMes().lines[0].x = fptosi(290.0f - asFloat(*Pointer<uint32_t>((w.nameSelect.lang << 2) + (frame + 0) + 144)) * (Float(mesLen_system) / 2.0f));
        atoraNameMes().lines[0].y = 82;
        atoraNameMes().alpha = a3;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        MenuTextureReload(w.nameSelect.textureBlock);
        if (w.nameSelect.focus < 6)
        {
            intRect->x = n + 89;
            intRect->y = n2 + 25;
            intRect->w = 24;
            intRect->h = 24;
            intRect2->x = 24;
            intRect2->y = 472;
            intRect2->w = 24;
            intRect2->h = 24;
            DrawMenu2DSprite(w.nameTexture0, intRect, intRect2, a3);
            intRect2->x += 25;
            intRect->x = n + 331;
            DrawMenu2DSprite(w.nameTexture0, intRect, intRect2, a3);
        }
        DrawCharaName(chara2, a0 + 120, a1 + 58, a2, a3);
        int i = a0 + 122;
        int n8 = a1 + 82;
        int i2 = 0;
        if (w.nameSelect.focus == 7)
        {
            for (i2 = 10; turn(i2 > 0); i2--)
            {
                int text = Element(SaveCharaName, text, i2 * 2 + w.nameEnterName.address - 2);
                if (text && text != 230)
                    break;
            }
        }
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n9 = a2;
            if (w.nameSelect.focus == 7 && i3 >= i2)
                n9 = 56;
            intRect12->x = 470;
            intRect12->y = 328;
            intRect12->w = 18;
            intRect12->h = 2;
            intRect11->x = i;
            intRect11->y = n8;
            intRect11->w = 18;
            intRect11->h = 2;
            int n10 = n9 & 255;
            DrawMenu2DSprite2(w.nameTexture0, intRect11, intRect12, n10, n10, n10, a3);
            i += 22;
        }
        int length = w.nameSelect.length;
        if (length >= 10)
            length = 9;
        int n9 = a0 + 110 + length * 22;
        int n10 = a1 + 48;
        int state = w.nameSelect.state;
        if (state == 2)
            return;
        if (state == 1)
            return;
        if (w.nameSelect.focus >= 6)
            return;
        DrawNameRegiWaku(n9, n10, 30, a2, a3);
        int n11 = w.nameSelect.blink - 15;
        if (w.nameSelect.focus >= 6)
            n11 = 0;
        int fptosi2 = fptosi(Float(n10 - 20) + 4.0f * sinf(0.20943952f * Float(n11 % 31)));
        intRect14->x = 488;
        intRect14->y = 328;
        intRect14->w = 24;
        intRect14->h = 24;
        intRect13->x = n9 + 20;
        intRect13->y = fptosi2;
        intRect13->w = 24;
        intRect13->h = 24;
        int n12 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect13, intRect14, n12, n12, n12, a3);
    }

    // void DrawNameTemplete(int, int, int, int): the letters' table drawn.
    DC_FUNCTION(0x2390a0, "DrawNameTemplete__Fiiii", void, DrawNameTemplete, (int a0, int a1, int a2, int a3))
    {
        Frame<0x210> frame;
        Pointer<DrawNameTempleteFrame> drawNameTempleteFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<IntRect> intRect2(frame + 0x130);
        Pointer<IntRect> intRect3(frame + 0x140);
        Pointer<IntRect> intRect4(frame + 0x150);
        Pointer<IntRect> intRect5(frame + 0x160);
        Pointer<IntRect> intRect6(frame + 0x170);
        Pointer<IntRect> intRect7(frame + 0x180);
        Pointer<IntRect> intRect8(frame + 0x190);
        Pointer<IntRect> intRect9(frame + 0x1a0);
        Pointer<IntRect> intRect10(frame + 0x1b0);
        Pointer<IntRect> intRect11(frame + 0x1c0);
        Pointer<IntRect> intRect12(frame + 0x1d0);
        Pointer<IntRect> intRect13(frame + 0x1e0);
        Pointer<IntRect> intRect14(frame + 0x1f0);
        World &w = world();
        int table = w.nameSelect.table;
        int lastCursor = w.nameSelect.lastCursor;
        *Pointer<uint64_t>(frame + 0x208) = *Pointer<uint64_t>(0x2a2200 /* "Y" */);
        intRect4->x = 0;
        intRect4->y = 0;
        intRect4->w = 512;
        intRect4->h = 256;
        intRect3->x = a0;
        intRect3->y = a1;
        intRect3->w = 512;
        intRect3->h = 256;
        int n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect3, intRect4, n, n, n, a3);
        int lang = w.nameSelect.lang;
        if (lang > 0)
            lang = 1;
        int i = 0x295a10;
        int i2 = frame + 0xc0;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        int i4 = 0x295a40 /* "N" */;
        int i5 = frame + 0xf0;
        int i6 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        Float f3 = asFloat(*Pointer<uint32_t>(i4 + 8));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        *Pointer<uint32_t>(i5 + 8) = f3.bits;
        int n2 = 24;
        if (w.nameSelect.state == 6)
        {
            int n3 = a0 + drawNameTempleteFrame->columnX[lang * 11 + lastCursor];
            int n4 = lastCursor / 6;
            int n5 = n4 * 9;
            int i7 = a1 + 6 + n5 * 3;
            int i8 = 0;
            int i9;
            int n6;
            if (lastCursor < 6)
            {
                i9 = 0;
                n6 = 328;
            }
            else
            {
                i9 = 6;
                n6 = 352;
            }
            while (turn(i9 < lastCursor))
            {
                i8 += drawNameTempleteFrame->columnW[lang * 11 + i9];
                i9++;
            }
            if (lastCursor == 5)
            {
                i7 += 4;
                n2 = 40;
            }
            int columnW = drawNameTempleteFrame->columnW[lang * 11 + lastCursor];
            intRect6->x = i8;
            intRect6->y = n6;
            intRect6->w = columnW;
            intRect6->h = n2;
            intRect5->x = n3;
            intRect5->y = i7;
            intRect5->w = columnW;
            intRect5->h = n2;
            int n7 = a2 & 255;
            DrawMenu2DSprite2(w.nameTexture0, intRect5, intRect6, n7, n7, n7, a3);
        }
        drawNameTempleteFrame->tableOffset = table << 1;
        int n3 = a0 + Pointer<DrawNameTempleteFrame>(drawNameTempleteFrame->tableOffset + drawNameTempleteFrame.address)->columnX[lang * 11];
        int n4 = a1 + 6;
        int i7 = 0;
        int i8 = 0;
        while (turn(i7 < table))
        {
            i8 += drawNameTempleteFrame->columnW[lang * 11 + i7];
            i7++;
        }
        int columnW = Pointer<DrawNameTempleteFrame>(drawNameTempleteFrame->tableOffset + drawNameTempleteFrame.address)->columnW[lang * 11];
        intRect8->x = i8;
        intRect8->y = 328;
        intRect8->w = columnW;
        intRect8->h = 24;
        intRect7->x = n3;
        intRect7->y = n4;
        intRect7->w = columnW;
        intRect7->h = 24;
        int n5 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect7, intRect8, n5, n5, n5, a3);
        int n6 = a0 + 56;
        int n7 = a1 + 84;
        int i9 = n7;
        if (!table)
            drawNameTempleteFrame->texture = w.nameTexture2;
        if (table == 1)
            drawNameTempleteFrame->texture = w.nameTexture1;
        if (table == 3)
        {
            int i10 = n6;
            for (int i11 = 0; turn(i11 < drawNameTempleteFrame->counts[3]); i11++)
            {
                int i12 = i11 + 2;
                if (i11 >= 12 && i11 < 15)
                    i12++;
                if (i11 >= 15 && i11 < 20)
                    i12 += 2;
                if (i11 >= 20)
                    i12 = i11 + 23;
                int n8 = i12 % 10;
                int n9 = i12 / 10;
                intRect14->x = n8 * 22;
                intRect14->y = n9 * 22 + 110;
                intRect14->w = 22;
                intRect14->h = 23;
                intRect13->x = i10;
                intRect13->y = i9;
                intRect13->w = 22;
                intRect13->h = 22;
                int n10 = a2 & 255;
                DrawMenu2DSprite2(w.nameTexture3, intRect13, intRect14, n10, n10, n10, a3);
                i10 += 38;
                if (i11 % 10 == 9)
                {
                    i10 -= 380;
                    i9 += 26;
                }
            }
            return;
        }
        if (table == 2)
        {
            int i10 = n6 - 14;
            for (int i11 = 0; turn(i11 < drawNameTempleteFrame->counts[2]); i11++)
            {
                int n8 = i11 % 10;
                int n9 = n8 * 22;
                int n10 = i11 / 10;
                int n11 = n10 * 22;
                if (i11 >= 52)
                {
                    int n12 = i11 - 52;
                    n9 = n12 * 22;
                    n11 = 176;
                }
                intRect2->x = n9;
                intRect2->y = n11;
                intRect2->w = 22;
                intRect2->h = 23;
                intRect11->x = i10 + 1;
                intRect11->y = i9 + 1;
                intRect11->w = 22;
                intRect11->h = 22;
                DrawMenu2DSprite2(w.nameTexture3, intRect11, intRect2, 0, 0, 0, (a3 * 80) >> 7);
                intRect12->x = i10;
                intRect12->y = i9;
                intRect12->w = 22;
                intRect12->h = 22;
                int n12 = a2 & 255;
                DrawMenu2DSprite2(w.nameTexture3, intRect12, intRect2, n12, n12, n12, a3);
                i10 += 34;
                if (i11 < 26)
                {
                    if (i11 % 13 == 12)
                    {
                        i9 += 26;
                        i10 -= 442;
                    }
                    if (i11 == 25)
                        i10 = n6 - 14;
                }
                else if (i11 < 52)
                {
                    int n13 = i11 - 26;
                    if (n13 % 13 == 12)
                    {
                        i10 -= 442;
                        i9 += 30;
                    }
                    if (n13 == 25)
                        i10 = n6 - 14;
                }
            }
            return;
        }
        if (table != 1 && table)
            return;
        int i10 = n6 - 8;
        for (int i11 = 0; turn(i11 < Pointer<DrawNameTempleteFrame>(drawNameTempleteFrame->tableOffset + drawNameTempleteFrame.address)->counts[0]); i11++)
        {
            int n8 = i11 % 10;
            int n9 = i11 / 10;
            intRect->x = n8 * 22;
            intRect->y = n9 * 22;
            intRect->w = 22;
            intRect->h = 23;
            intRect9->x = i10 + 1;
            intRect9->y = i9 + 1;
            intRect9->w = 22;
            intRect9->h = 22;
            DrawMenu2DSprite2(drawNameTempleteFrame->texture, intRect9, intRect, 0, 0, 0, (a3 * 80) >> 7);
            intRect10->x = i10;
            intRect10->y = i9;
            intRect10->w = 22;
            intRect10->h = 22;
            int n10 = a2 & 255;
            DrawMenu2DSprite2(drawNameTempleteFrame->texture, intRect10, intRect, n10, n10, n10, a3);
            if (i11 < 35 && i11 != 29)
            {
                i10 += 38;
                if (i11 % 5 == 4)
                {
                    i10 -= 190;
                    i9 += 26;
                }
            }
            else if (i11 >= 80)
                i9 += 26;
            else
            {
                if (i11 != 54)
                {
                    if (i11 == 45 || i11 == 42 || i11 == 37)
                    {
                        i10 -= 152;
                        i9 += 26;
                        goto L1;
                    }
                    if (i11 == 49)
                    {
                        i10 -= 114;
                        i9 += 26;
                        goto L1;
                    }
                    if (i11 == 44 || i11 == 43 || i11 == 36 || i11 == 35)
                    {
                        i10 += 76;
                        goto L1;
                    }
                    if (i11 == 29)
                    {
                        i10 = n6 + 202;
                        i9 = n7;
                        goto L1;
                    }
                }
                else
                {
                    i9 = n7;
                    if (!table)
                        i11 = 80;
                    if (table == 1)
                        i11 = 79;
                }
                i10 += 38;
            }
        L1:
            ;
        }
    }

    // int CheckName(): whether the name entered is allowed (NameCompare against the others).
    DC_FUNCTION(0x239a40, "CheckName__Fv", int, CheckName, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int i = 0x295a70;
        int i2 = frame + 0x20;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int i4 = 0;
        for (int i5 = 0; turn(i5 < 10); i5++)
        {
            int text = w.nameEnterName->text[i5];
            if (!text || text == 230)
                i4++;
        }
        if (i4 >= 10)
            return 2;
        for (int i5 = 0; turn(i5 < 2); i5++)
        {
            if (!NameCompare(w.nameEnterName, i5 * 20 + (frame + 0) + 32))
                return 0;
        }
        for (int i5 = w.nameSelect.chara - 1; turn(i5 >= 0); i5--)
        {
            int charaName = CSaveData_GetCharaName(w.saveDataPtr, i5);
            if (!NameCompare(w.nameEnterName, charaName))
                return 0;
        }
        return 1;
    }

    // void NameEnterDraw(): the name entry drawn: its frame, table, name, cursor.
    DC_FUNCTION(0x239ba0, "NameEnterDraw__Fv", void, NameEnterDraw, ())
    {
        Frame<0x190> frame;
        Pointer<NameEnterDrawFrame> nameEnterDrawFrame(frame + 0x0);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x60);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x6c);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        Pointer<IntRect> intRect3(frame + 0xf0);
        Pointer<IntRect> intRect4(frame + 0x100);
        Pointer<IntRect> intRect5(frame + 0x110);
        Pointer<IntRect> intRect6(frame + 0x120);
        Pointer<IntRect> intRect7(frame + 0x130);
        Pointer<IntRect> intRect8(frame + 0x140);
        Pointer<IntRect> intRect9(frame + 0x150);
        Pointer<IntRect> intRect10(frame + 0x160);
        Pointer<IntRect> intRect11(frame + 0x170);
        World &w = world();
        int frames, n;
        Float f2 = 0;
        Pointer<FloatSaves>(nameEnterDrawFrame.address)->f21 = f2;
        Float f3 = 0;
        Pointer<FloatSaves>(nameEnterDrawFrame.address)->f20 = f3;
        setbilinear(0);
        if (w.nameSelect.chara)
            AllFadeForMenu(128);
        if (!w.nameSelect.drawn)
        {
            ReadBG();
            if (!ReadBGSync())
            {
                int i = 0x295aa0;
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
                int textureBlock = w.nameSelect.textureBlock;
                textureFileEntry->slot = textureBlock;
                textureFileEntry2->slot = textureBlock;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29f610 /* "nameregi.img" */, 0);
                CTextureManager_DeleteTextureBlock(TexManager, w.nameSelect.textureBlock);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
                w.nameTexture0 = CTextureManager_GetTexture2(TexManager, 0x29f620 /* "nametemp" */, -1);
                w.nameTexture1 = CTextureManager_GetTexture2(TexManager, 0x29f630 /* "hira" */, -1);
                w.nameTexture2 = CTextureManager_GetTexture2(TexManager, 0x29f638 /* "kata" */, -1);
                w.nameTexture3 = CTextureManager_GetTexture2(TexManager, 0x29f640 /* "alphabet" */, -1);
                w.nameEnterChara = CTextureManager_GetTexture2(TexManager, 0x29f650 /* "charaface" */, -1);
                w.nameSelect.drawn = 1;
                int packFile2 = GetPackFile2(readBGFile->data, 0x29f660 /* "nameregi.bin" */, 0);
                int packFile22 = GetPackFile2(readBGFile->data, 0x29f670 /* "nameregi2.bin" */, 0);
                InitMenuMesSet(3, packFile2);
                ClsMes_SetBuff(CommonMenuMes2, packFile22);
                Float scale = nameEnterDrawInit().scale;
                int last = nameEnterDrawInit().last;
                *Pointer<uint64_t>(frame + 0x180) = *Pointer<uint64_t>(0x295ac8);
                *Pointer<uint32_t>(frame + 0x180 + 8) = scale.bits;
                *Pointer<uint16_t>(frame + 0x180 + 12) = last;
                Pointer<NameEnterDrawFrame> nameEnterDrawFrame2((w.nameSelect.lang << 1) + nameEnterDrawFrame.address);
                commonMenuMes2().cellW = nameEnterDrawFrame2->cellSizes[0].x;
                commonMenuMes2().cellH = nameEnterDrawFrame2->cellSizes[0].y;
                commonMenuMes2().fitToText = 0;
                commonMenuMes3().fitToText = 0;
                atoraNameMes().textVars[0] = w.nameSelect.chara + 60;
                ClsMes_MakeMesWin(AtoraNameMes, 30);
            }
            if (!w.nameSelect.chara)
                return;
        }
        int lang = w.nameSelect.lang;
        MenuTextureReload(w.nameSelect.textureBlock);
        int chara2 = w.nameSelect.chara;
        int n2 = 128;
        int n3 = 128;
        if (w.nameSelect.state == 1)
        {
            int frames2 = w.nameSelect.frames;
            n2 = frames2 * 5;
            if (n2 >= 129)
            {
                n2 = 128;
                w.nameSelect.state = 0;
            }
        }
        if (w.nameSelect.focus >= 6)
            n3 = 56;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29f680 /* "frame_image" */, -1);
        if ((chara2 || !w.nameSelect.drawn) && texture2)
            FrameImageDraw(128, 128);
        if (!w.nameSelect.drawn)
            return;
        MenuTextureReload(w.nameSelect.textureBlock);
        intRect3->x = 448;
        intRect3->y = 256;
        intRect3->w = 60;
        intRect3->h = 40;
        intRect2->x = 48;
        intRect2->y = 33;
        intRect2->w = 60;
        intRect2->h = 39;
        DrawMenu2DSprite(w.nameTexture0, intRect2, intRect3, n2);
        intRect5->x = 192;
        intRect5->y = 376;
        intRect5->w = 174;
        intRect5->h = 32;
        intRect4->x = 110;
        intRect4->y = 36;
        intRect4->w = 174;
        intRect4->h = 31;
        DrawMenu2DSprite(w.nameTexture0, intRect4, intRect5, n2);
        int n4 = n3;
        if (w.nameSelect.focus >= 6)
            n4 = 128;
        DrawCharaNameUp(62, 54, n4, n2);
        DrawNameTemplete(66, 158, n3, n2);
        int focus = w.nameSelect.focus;
        if (focus != 4)
        {
            if (focus == 5)
            {
                if (lang != 1 && !lang)
                {
                    Float scale = nameEnterDrawInit2().scale;
                    int last = nameEnterDrawInit2().last;
                    *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x295ae0 /* "X" */);
                    *Pointer<uint32_t>(frame + 0x90 + 16) = scale.bits;
                    nameEnterDrawFrame->keyTable[10] = last;
                    f3 = Float(nameEnterDrawFrame->keyTable[w.nameSelect.cursor]);
                }
                else
                {
                    Float cursorX89 = asFloat(nameCursorXs().cursorX89);
                    int cursorX10 = nameCursorXs().cursorX10;
                    *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x295b00 /* "X" */);
                    *Pointer<uint32_t>(frame + 0xb0 + 16) = cursorX89.bits;
                    nameEnterDrawFrame->cursorXs[10] = cursorX10;
                    f3 = Float(nameEnterDrawFrame->cursorXs[w.nameSelect.cursor]);
                }
                int cursor = w.nameSelect.cursor;
                if (cursor < 6)
                {
                    f2 = 164.0f;
                    if (cursor == 5)
                        f2 = Float(164.0f) + 4.0f;
                }
                else
                    f2 = 188.0f;
            }
        }
        else
        {
            int table = w.nameSelect.table;
            int n5 = int16_t(InputModeOrikaeshi[table]);
            int n6 = int16_t(InputModeMovetbl[table * 2]);
            int n7 = int16_t(InputModeMovetbl[table * 2 + 1]);
            int cursor = w.nameSelect.cursor;
            int n8 = cursor % n5;
            f3 = Float(n6 * n8 + 98);
            f2 = Float(n7 * (cursor / n5) + 238);
            if (table < 2)
            {
                f3 -= 8.0f;
                if (n8 >= 5)
                    f3 += 20.0f;
                int row = w.nameSelect.row;
                if (row > 0)
                {
                    f3 = Float(n6 * n5 + 110);
                    f2 = Float(n7 * (row - 1) + 238);
                }
            }
            if (table == 2)
                f3 -= 14.0f;
        }
        if (focus < 6)
        {
            if (abs(fptosi(f3 - w.nameSelect.x)) < 324)
            {
                Float x4 = w.nameSelect.x;
                w.nameSelect.x = x4 + (f3 - x4) / 4.0f;
                Float y4 = w.nameSelect.y;
                w.nameSelect.y = y4 + (f2 - y4) / 4.0f;
            }
            else
                w.nameSelect.x = f3;
        }
        int state = w.nameSelect.state;
        if (state != 2 && state != 1)
        {
            if (w.nameSelect.focus == 4 && 234.0f <= w.nameSelect.y)
            {
                int fptosi2 = fptosi(16.0f + f3);
                DrawNameRegiWaku(fptosi2, fptosi(f2 - 6.0f), 28, n3, n2);
            }
            Float f4 = 5.0f * cosf(0.07853982f * Float(w.nameSelect.blink));
            Float f5 = w.nameSelect.x + f4;
            Float f6 = 3.0f * sinf(0.1308997f * Float(w.nameSelect.blink));
            Float f7 = w.nameSelect.y + f6;
            if (w.nameSelect.focus < 8)
            {
                intRect->x = 448;
                intRect->y = 296;
                intRect->w = 32;
                intRect->h = 32;
                intRect6->x = fptosi(2.0f + f5);
                intRect6->y = fptosi(2.0f + f7);
                intRect6->w = 32;
                intRect6->h = 32;
                DrawMenu2DSprite2(w.nameTexture0, intRect6, intRect, 0, 0, 0, (n2 * 80) >> 7);
                intRect7->x = fptosi(f5);
                intRect7->y = fptosi(f7);
                intRect7->w = 32;
                intRect7->h = 32;
                int n5 = n3 & 255;
                DrawMenu2DSprite2(w.nameTexture0, intRect7, intRect, n5, n5, n5, n2);
            }
        }
        w.nameSelect.blink++;
        if (w.nameSelect.blink >= 0x7a121)
            w.nameSelect.blink = 0;
        commonMenuMes3().x = 438;
        commonMenuMes3().y = 88;
        intRect9->x = 0;
        intRect9->y = 376;
        intRect9->w = 192;
        intRect9->h = 97;
        intRect8->x = 419;
        intRect8->y = 70;
        intRect8->w = 184;
        intRect8->h = 81;
        DrawMenu2DSprite2(w.nameTexture0, intRect8, intRect9, 100, 100, 100, n2);
        int focus2 = w.nameSelect.focus;
        if (focus2 >= 6)
        {
            int n5 = 174;
            int n6 = 170;
            int n7 = 300;
            if (focus2 != 8)
            {
                if (focus2 == 7)
                {
                    n5 = 216;
                    n6 = 184;
                    n7 = 218;
                }
            }
            else
            {
                n5 = 186;
                n6 = 184;
                n7 = 278;
            }
            intRect11->x = 0;
            intRect11->y = 376;
            intRect11->w = 192;
            intRect11->h = 97;
            intRect10->x = n5;
            intRect10->y = n6;
            intRect10->w = n7;
            intRect10->h = 96;
            DrawMenu2DSprite2(w.nameTexture0, intRect10, intRect11, 100, 100, 100, n2);
            commonMenuMes2().x = n5 + 16;
            commonMenuMes2().y = n6 + 14;
        }
        MenuTextureReload(commonMenuMes2().fontTexture);
        commonMenuMes3().alpha = n2;
        ClsMes_Step(CommonMenuMes3);
        ClsMes_DrawMesWin(CommonMenuMes3);
        int focus3 = w.nameSelect.focus;
        if (focus3 == 8 || focus3 == 7 || focus3 == 6)
        {
            commonMenuMes2().alpha = n2;
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
        }
        setbilinear(0);
        int state2 = w.nameSelect.state;
        if (state2 != 2)
        {
            if (state2 != 3)
            {
                if (state2 != 1)
                    goto L1;
                int frames2 = w.nameSelect.frames;
                int n5 = 128 - frames2 * 6;
                if (n5 < 0)
                    n5 = 0;
                if (!w.nameSelect.chara)
                    goto L1;
                FrameImageDraw(128, n5);
                goto L1;
            }
            ExitNameEnterFunc();
        }
        frames = w.nameSelect.frames;
        n = frames * 3;
        if (n >= 129)
            n = 128;
        AllFadeForMenu(n);
    L1:
        if (w.nameSelect.state)
            w.nameSelect.frames++;
        setbilinear(1);
    }

    // int NameEnterKey(): the name entry's keys: the cursor, the letters, the table (nameEnterKana), done.
    DC_FUNCTION(0x23a840, "NameEnterKey__Fv", int, NameEnterKey, ())
    {
        Frame<0xc0> frame;
        World &w = world();
        if (!w.nameSelect.drawn)
            return 0;
        int lang = w.nameSelect.lang;
        int chara2 = w.nameSelect.chara;
        int state = w.nameSelect.state;
        if (state != 6)
        {
            if (state == 2)
            {
                if (w.nameSelect.frames < 84)
                    return 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                w.nameSelect.state = 3;
                return 1;
            }
        }
        else if (w.nameSelect.frames >= 9)
            w.nameSelect.state = 0;
        int cursor = w.nameSelect.cursor;
        int row = w.nameSelect.row;
        int length = w.nameSelect.length;
        int n = -1;
        int n2 = -1;
        int focus = w.nameSelect.focus;
        if (focus != 5)
        {
            if (focus != 4)
            {
                if (focus != 8 && focus != 7)
                {
                    if (focus == 6)
                    {
                        n2 = chara2 + 100;
                        if (CGamePad_Down(GamePad, 64) || CGamePad_Down(GamePad, 32))
                        {
                            w.nameSelect.focus = 5;
                            w.nameSelect.state = 0;
                        }
                    }
                }
                else
                {
                    if (focus == 7)
                        n2 = 91;
                    if (focus == 8)
                        n2 = 95;
                    if (CGamePad_Down(GamePad, 64))
                    {
                        w.nameSelect.state = 0;
                        n = 50;
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        w.nameSelect.focus = 4;
                        w.nameSelect.state = 0;
                    }
                }
            }
            else
            {
                if (w.nameSelect.table >= 2)
                    w.nameSelect.row = 0;
                if (w.nameSelect.row)
                {
                    int n3 = -1;
                    if (CGamePad_Down(GamePad, 4096))
                    {
                        int row2 = w.nameSelect.row;
                        if (row2 == 1)
                        {
                            w.nameSelect.row = 0;
                            w.nameSelect.focus = 5;
                            w.nameSelect.cursor = 5;
                        }
                        else
                            w.nameSelect.row = row2 - 1;
                    }
                    else if (CGamePad_Down(GamePad, 16384))
                    {
                        int row2 = w.nameSelect.row;
                        if (row2 < 6)
                            w.nameSelect.row = row2 + 1;
                    }
                    else if (CGamePad_Down(GamePad, 32768))
                        n3 = 1;
                    else if (CGamePad_Down(GamePad, 8192))
                        n3 = 0;
                    if (n3 != -1)
                    {
                        int n4 = w.nameSelect.row - 1;
                        w.nameSelect.cursor = n4 * 10 + n3 * 9;
                        w.nameSelect.row = 0;
                    }
                }
                else
                {
                    int n3 = int16_t(InputModeOrikaeshi[w.nameSelect.table]);
                    if (CGamePad_Down(GamePad, 16384))
                    {
                        int i = 5;
                        int table = w.nameSelect.table;
                        if (table != 2)
                        {
                            if (table != 3)
                                goto L1;
                            i = 3;
                        }
                        i--;
                    L1:
                        if (w.nameSelect.cursor / n3 < i)
                            w.nameSelect.cursor += n3;
                    }
                    else if (CGamePad_Down(GamePad, 32768))
                    {
                        int cursor2 = w.nameSelect.cursor;
                        if (cursor2 % n3)
                            w.nameSelect.cursor--;
                        else if (w.nameSelect.table >= 2)
                            w.nameSelect.cursor += n3 - 1;
                        else
                            w.nameSelect.row = cursor2 / n3 + 1;
                    }
                    else if (CGamePad_Down(GamePad, 8192))
                    {
                        int cursor2 = w.nameSelect.cursor;
                        if (n3 - 1 != cursor2 % n3)
                            w.nameSelect.cursor++;
                        else if (w.nameSelect.table >= 2)
                            w.nameSelect.cursor -= n3 - 1;
                        else
                            w.nameSelect.row = cursor2 / n3 + 1;
                    }
                    else if (CGamePad_Down(GamePad, 4096))
                    {
                        int n4 = w.nameSelect.cursor / n3;
                        if (n4 > 0)
                            w.nameSelect.cursor -= n3;
                        else if (n4 <= 0)
                        {
                            w.nameSelect.focus = 5;
                            int cursor2 = w.nameSelect.cursor;
                            if (cursor2 < 4)
                                w.nameSelect.cursor = cursor2 + 6;
                            else if (cursor2 >= 4 && cursor2 < 7)
                                w.nameSelect.cursor = 10;
                            else
                                w.nameSelect.cursor = 5;
                        }
                    }
                }
                if (CGamePad_Down(GamePad, 64))
                    n = 100;
                else if (CGamePad_Down(GamePad, 32))
                    n = 250;
            }
        }
        else
        {
            Float word08 = asFloat(nameEnterKeyInit().word08);
            *Pointer<uint64_t>(frame + 0xb0) = *Pointer<uint64_t>(0x295b18);
            *Pointer<uint32_t>(frame + 0xb0 + 8) = word08.bits;
            if (CGamePad_Down(GamePad, 4096))
            {
                if (lang != 1 && !lang)
                {
                    int cursor2 = w.nameSelect.cursor;
                    if (cursor2 >= 6)
                    {
                        if (cursor2 < 8)
                            w.nameSelect.cursor = 0;
                        else if (cursor2 < 10)
                            w.nameSelect.cursor = 1;
                        else if (cursor2 == 10)
                            w.nameSelect.cursor = 2;
                    }
                }
                else
                {
                    int cursor2 = w.nameSelect.cursor;
                    if (cursor2 >= 6)
                    {
                        if (cursor2 < 10)
                            w.nameSelect.cursor = 2;
                        else if (cursor2 < 11)
                            w.nameSelect.cursor = 3;
                        else if (cursor2 == 10)
                            w.nameSelect.cursor = 4;
                    }
                }
            }
            else if (CGamePad_Down(GamePad, 16384))
            {
                int cursor2 = w.nameSelect.cursor;
                if (cursor2 >= 6)
                {
                    w.nameSelect.focus = 4;
                    int cursor3 = w.nameSelect.cursor;
                    if (cursor3 != 10)
                    {
                        if (cursor3 != 9)
                        {
                            if (cursor3 != 8)
                            {
                                if (cursor3 == 7 || cursor3 == 6)
                                    w.nameSelect.cursor = 0;
                            }
                            else
                                w.nameSelect.cursor = 1;
                        }
                        else
                            w.nameSelect.cursor = 3;
                    }
                    else
                        w.nameSelect.cursor = 4;
                }
                else if (cursor2 < 6)
                {
                    if (lang != 1 && !lang)
                    {
                        if (cursor2 != 5)
                        {
                            if (cursor2 != 1)
                            {
                                if (cursor2)
                                    w.nameSelect.cursor = 10;
                                else
                                    w.nameSelect.cursor = 6;
                            }
                            else
                                w.nameSelect.cursor = 8;
                        }
                        else
                        {
                            w.nameSelect.cursor = 8;
                            w.nameSelect.focus = 4;
                        }
                    }
                    else if (cursor2 != 5)
                    {
                        if (cursor2 != 3)
                        {
                            if (cursor2 != 2)
                                w.nameSelect.cursor = 10;
                            else
                                w.nameSelect.cursor = 6;
                        }
                        else
                            w.nameSelect.cursor = 10;
                    }
                    else
                    {
                        w.nameSelect.cursor = 8;
                        w.nameSelect.focus = 4;
                    }
                }
            }
            if (!w.nameEnterCursorSet)
            {
                w.nameEnterKana = 0;
                w.nameEnterCursorSet = 1;
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                if (lang != 1 && !lang)
                {
                    int cursor2 = w.nameSelect.cursor;
                    if (cursor2 != 5)
                    {
                        if (cursor2 != 6 && cursor2)
                            w.nameSelect.cursor = cursor2 - 1;
                        else
                            w.nameSelect.cursor = 5;
                    }
                    else if (w.nameEnterKana)
                        w.nameSelect.cursor = 4;
                    else
                        w.nameSelect.cursor = 10;
                }
                else
                {
                    int cursor2 = w.nameSelect.cursor;
                    if (cursor2 != 5)
                    {
                        if (cursor2 != 6 && cursor2 != 2)
                            w.nameSelect.cursor = cursor2 - 1;
                        else
                            w.nameSelect.cursor = 5;
                    }
                    else if (w.nameEnterKana)
                        w.nameSelect.cursor = 4;
                    else
                        w.nameSelect.cursor = 10;
                }
            }
            else if (CGamePad_Down(GamePad, 8192))
            {
                if (lang != 1 && !lang)
                {
                    int cursor2 = w.nameSelect.cursor;
                    if (cursor2 != 10)
                    {
                        if (cursor2 != 5)
                            w.nameSelect.cursor = cursor2 + 1;
                        else if (!w.nameEnterKana)
                            w.nameSelect.cursor = 0;
                        else
                            w.nameSelect.cursor = 6;
                    }
                    else
                        w.nameSelect.cursor = 5;
                }
                else
                {
                    int cursor2 = w.nameSelect.cursor;
                    if (cursor2 != 10)
                    {
                        if (cursor2 != 5)
                            w.nameSelect.cursor = cursor2 + 1;
                        else if (!w.nameEnterKana)
                            w.nameSelect.cursor = 2;
                        else
                            w.nameSelect.cursor = 6;
                    }
                    else
                        w.nameSelect.cursor = 5;
                }
            }
            if (CGamePad_Down(GamePad, 32))
                n = 250;
            else if (CGamePad_Down(GamePad, 64))
            {
                w.nameSelect.lastCursor = w.nameSelect.cursor;
                int cursor2 = w.nameSelect.cursor;
                if (cursor2 < 4)
                {
                    if (w.nameSelect.table != cursor2)
                        w.nameSelect.table = w.nameSelect.cursor;
                }
                else
                {
                    w.nameSelect.state = 6;
                    w.nameSelect.frames = 0;
                    uint64_t pair = nameEnterSelInit().pair;
                    Float scale = nameEnterSelInit().scale;
                    *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x295b30);
                    *Pointer<uint64_t>(frame + 0x90 + 16) = pair;
                    *Pointer<uint32_t>(frame + 0x90 + 24) = scale.bits;
                    n = *Pointer<uint32_t>((w.nameSelect.cursor << 2) + (frame + 0) + 128);
                }
            }
        }
        if (CGamePad_Down(GamePad, 2048) && w.nameSelect.focus < 6)
            n = 49;
        CGamePad_Down(GamePad, 16);
        if (CGamePad_Down(GamePad, 4))
            n = 500;
        if (CGamePad_Down(GamePad, 8))
            n = 600;
        if (w.nameSelect.focus < 6)
        {
            if (CGamePad_Down(GamePad, 2))
                n = 400;
            if (CGamePad_Down(GamePad, 1))
                n = 450;
        }
        int table = w.nameSelect.table;
        if (n == 50)
        {
            for (int i = 0; turn(i < 10); i++)
                printf(int(0x29f6b0 /* "CharaName[%d][%d] = %d\n" */), chara2, i, int(w.nameEnterName->text[i]));
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            w.nameSelect.focus = 4;
            w.nameSelect.state = 2;
            w.nameSelect.frames = 0;
        }
        else if (n == 49)
        {
            int name2 = CheckName();
            if (name2 != 2)
            {
                if (name2)
                {
                    if (name2 == 1)
                    {
                        w.nameSelect.focus = 7;
                        int i;
                        for (i = 10; turn(i > 0); i--)
                        {
                            int text = Element(SaveCharaName, text, i * 2 + w.nameEnterName.address - 2);
                            if (text && text != 230)
                                break;
                        }
                        for (int i2 = 0; turn(i2 < i); i2++)
                        {
                            Pointer<SaveCharaName> saveCharaName = AddressOf(w.nameEnterName, text[i2]).as<SaveCharaName>();
                            if (!saveCharaName->text[0])
                                saveCharaName->text[0] = 230;
                        }
                        while (turn(i < 32))
                        {
                            w.nameEnterName->text[i] = 0;
                            i++;
                        }
                    }
                }
                else
                {
                    for (int i = 0; turn(i < 10); i++)
                        w.nameEnterName->text[i] = 0;
                    w.nameSelect.length = 0;
                }
            }
            else
            {
                NameDefaultSet(w.nameSelect.chara);
                n2 = 95;
                w.nameSelect.focus = 8;
            }
        }
        else if (n == 700)
            NameDefaultSet(w.nameSelect.chara);
        else if (n == 800)
        {
            w.nameSelect.focus = 6;
            w.nameSelect.state = 8;
        }
        else if (n == 600)
        {
            int length2 = w.nameSelect.length;
            if (length2 < 10)
                w.nameSelect.length = length2 + 1;
        }
        else if (n == 500)
        {
            int length2 = w.nameSelect.length;
            if (length2 > 0)
            {
                if (length2 >= 10)
                    w.nameSelect.length = length2 - 1;
                w.nameSelect.length--;
            }
        }
        else if (n == 450)
        {
            if (lang != 1 && !lang)
            {
                if (table > 0)
                    w.nameSelect.table = table - 1;
                else
                    w.nameSelect.table = 3;
            }
            else if (table >= 3)
                w.nameSelect.table--;
            else
                w.nameSelect.table = 3;
        }
        else if (n == 400)
        {
            if (lang != 1 && !lang)
            {
                if (table < 3)
                    w.nameSelect.table = table + 1;
                else
                    w.nameSelect.table = 0;
            }
            else if (table < 3)
                w.nameSelect.table++;
            else
                w.nameSelect.table = 2;
        }
        else if (n == 300)
        {
            int length2 = w.nameSelect.length;
            int i;
            for (i = 9; turn(i >= length2); i--)
            {
                Pointer<SaveCharaName> saveCharaName = AddressOf(w.nameEnterName, text[i]).as<SaveCharaName>();
                saveCharaName->text[1] = uint16_t(saveCharaName->text[0]);
            }
            w.nameEnterName->text[i + 1] = 230;
            for (int i2 = 10; turn(i2 < 32); i2++)
                w.nameEnterName->text[i2] = 230;
        }
        else if (n == 250)
        {
            int length2 = w.nameSelect.length;
            if (length2 >= 10)
            {
                w.nameSelect.length = length2 - 1;
                w.nameEnterName->text[w.nameSelect.length] = 230;
            }
            else if (length2 > 0)
            {
                w.nameEnterName->text[length2] = 230;
                w.nameSelect.length--;
            }
            else
                w.nameEnterName->text[0] = 230;
        }
        else if (n == 200)
        {
            for (int i = w.nameSelect.length + 1; turn(i < 12); i++)
            {
                Pointer<SaveCharaName> saveCharaName = AddressOf(w.nameEnterName, text[i]).as<SaveCharaName>();
                Element(SaveCharaName, text, saveCharaName.address - 2) = uint16_t(saveCharaName->text[0]);
            }
        }
        else if (n != 900)
        {
            if (n == 100)
            {
                int cursor2 = w.nameSelect.cursor;
                int length2 = w.nameSelect.length;
                if (table != 3)
                {
                    if (table != 2)
                    {
                        if (!table || table == 1)
                        {
                            int n3 = 1;
                            if (table == 1)
                                n3 = 82;
                            int row2 = w.nameSelect.row;
                            if (!row2)
                            {
                                int n4 = cursor2 % 10;
                                int i;
                                if (n4 < 5)
                                {
                                    int n5 = cursor2 / 10;
                                    i = n4 + n5 * 5;
                                }
                                else
                                {
                                    int n5 = cursor2 / 10;
                                    i = n4 + 25 + n5 * 5;
                                }
                                if (i >= 36)
                                {
                                    if (i >= 40 && i < 46)
                                        i -= 2;
                                    else if (i >= 50 && i < 54)
                                        i -= 4;
                                    else if (i >= 55 && i < 60)
                                        i -= 5;
                                    else
                                    {
                                        if (i != 37)
                                        {
                                            if (i != 39 && i != 45)
                                            {
                                                if (i != 47)
                                                {
                                                    if (i != 49)
                                                    {
                                                        i = 230 - n3;
                                                        goto L2;
                                                    }
                                                    i--;
                                                }
                                                i--;
                                            }
                                            i--;
                                        }
                                        i--;
                                    }
                                }
                            L2:
                                if (length2 >= 10)
                                    length2--;
                                w.nameEnterName->text[length2] = i + n3;
                                int length3 = w.nameSelect.length;
                                if (length3 < 10)
                                    w.nameSelect.length = length3 + 1;
                            }
                            else if (row2 != 3)
                            {
                                if (row2 != 2)
                                {
                                    if (row2 != 1)
                                        w.nameEnterName->text[length2] = 230;
                                    else if (length2 > 0)
                                    {
                                        int n4 = int(AddressOf(w.nameEnterName, text[length2]).address);
                                        int text = Element(SaveCharaName, text, uint32_t(n4 - 2));
                                        if ((text < 6 || text >= 21) && (text < 26 || text >= 31) && (text < 87 || text >= 102) && (text < 107 || text >= 112))
                                        {
                                            if (text == 3)
                                                *Pointer<uint16_t>(n4 - 2) = 81;
                                        }
                                        else
                                            *Pointer<uint16_t>(n4 - 2) += 50;
                                    }
                                }
                                else if (length2 > 0)
                                {
                                    int n4 = int(AddressOf(w.nameEnterName, text[length2]).address);
                                    int text = Element(SaveCharaName, text, uint32_t(n4 - 2));
                                    if ((text >= 26 && text < 31) || (text >= 107 && text < 112))
                                        *Pointer<uint16_t>(n4 - 2) += 45;
                                }
                            }
                            else
                            {
                                int n4 = 222 - n3;
                                if (length2 >= 10)
                                    length2--;
                                w.nameEnterName->text[length2] = n4 + n3;
                                int length3 = w.nameSelect.length;
                                if (length3 < 10)
                                    w.nameSelect.length = length3 + 1;
                            }
                        }
                    }
                    else
                    {
                        if (cursor2 >= 52)
                        {
                            if (cursor2 < 62)
                                cursor2 += 28;
                            else
                                cursor2 = 68;
                        }
                        if (length2 >= 10)
                            length2--;
                        w.nameEnterName->text[length2] = cursor2 + 162;
                        int length3 = w.nameSelect.length;
                        if (length3 < 10)
                            w.nameSelect.length = length3 + 1;
                    }
                }
                else
                {
                    if (cursor2 >= 12)
                    {
                        if (cursor2 >= 12 && cursor2 < 15)
                            cursor2++;
                        else if (cursor2 >= 15 && cursor2 < 20)
                            cursor2 += 2;
                        else if (cursor2 >= 20 && cursor2 < 25)
                            cursor2 += 21;
                        else
                            cursor2 = 16;
                    }
                    if (length2 >= 10)
                        length2--;
                    w.nameEnterName->text[length2] = cursor2 + 214;
                    int length3 = w.nameSelect.length;
                    if (length3 < 10)
                        w.nameSelect.length = length3 + 1;
                    printf(int(0x29f690 /* "now Input CHaraID = %d\n" */), int(w.nameEnterName->text[length2]));
                }
            }
        }
        else
        {
            int length2 = w.nameSelect.length;
            if (length2 <= 0)
                length2 = 0;
            Pointer<SaveCharaName> saveCharaName = AddressOf(w.nameEnterName, text[length2]).as<SaveCharaName>();
            int text = saveCharaName->text[0];
            if ((text < 36 || text >= 39) && (text < 117 || text >= 120))
            {
                if ((text >= 47 && text < 50) || (text >= 128 && text < 131))
                    saveCharaName->text[0] -= 11;
            }
            else
                saveCharaName->text[0] += 11;
            if (text == 18)
                w.nameEnterName->text[length2] = 50;
            else if (text == 50)
                w.nameEnterName->text[length2] = 68;
            else if (text == 68)
                w.nameEnterName->text[length2] = 18;
            else if ((text < 6 || text >= 21) && (text < 26 || text >= 31) && (text < 87 || text >= 102) && (text < 107 || text >= 112))
            {
                if ((text >= 56 && text < 71) || (text >= 76 && text < 81) || (text >= 137 && text < 152) || (text >= 157 && text < 162))
                {
                    Pointer<SaveCharaName> saveCharaName2 = AddressOf(w.nameEnterName, text[length2]).as<SaveCharaName>();
                    saveCharaName2->text[0] -= 50;
                }
            }
            else
            {
                Pointer<SaveCharaName> saveCharaName2 = AddressOf(w.nameEnterName, text[length2]).as<SaveCharaName>();
                saveCharaName2->text[0] += 50;
            }
            if (text >= 162 && text < 188)
            {
                Pointer<SaveCharaName> saveCharaName2 = AddressOf(w.nameEnterName, text[length2]).as<SaveCharaName>();
                saveCharaName2->text[0] += 26;
            }
            else if (text >= 188 && text < 214)
            {
                Pointer<SaveCharaName> saveCharaName2 = AddressOf(w.nameEnterName, text[length2]).as<SaveCharaName>();
                saveCharaName2->text[0] -= 26;
            }
        }
        int table2 = w.nameSelect.table;
        if (table != table2 && w.nameSelect.focus != 5)
        {
            if (table2 != 2)
            {
                if ((table2 == 3 || table2 == 1) && table == 2)
                {
                    int cursor2 = w.nameSelect.cursor;
                    int i = cursor2 / 13;
                    int i2 = cursor2 % 13;
                    if (table2 == 1 && i2 == 12)
                        w.nameSelect.row = i + 1;
                    else
                    {
                        if (i2 >= 5)
                            i2--;
                        if (table2 == 3)
                        {
                            while (turn(i2 >= 10))
                                i2--;
                            if (w.nameSelect.lang > 0)
                            {
                                while (turn(i >= 3))
                                    i--;
                            }
                        }
                        w.nameSelect.cursor = i2 + i * 10;
                    }
                }
            }
            else
            {
                int cursor2 = w.nameSelect.cursor;
                int n3 = cursor2 / 10;
                int i = cursor2 % 10;
                int row2 = w.nameSelect.row;
                if (row2 > 0)
                    w.nameSelect.cursor = row2 * 13 - 1;
                else
                {
                    if (i >= 5)
                        i++;
                    if (n3 >= 4)
                        n3 = 4;
                    w.nameSelect.cursor = i + n3 * 13;
                }
            }
        }
        if (w.nameSelect.table == 3)
        {
            while (turn(w.nameSelect.cursor >= 40))
                w.nameSelect.cursor -= 10;
        }
        if (w.nameSelect.table == 2)
        {
            while (turn(w.nameSelect.cursor >= 66))
                w.nameSelect.cursor -= 13;
        }
        int n3 = -1;
        if (cursor != w.nameSelect.cursor || row != w.nameSelect.row)
            n3 = 0;
        if (length != w.nameSelect.length || table != w.nameSelect.table)
            n3 = 1;
        if (CGamePad_Down(GamePad, 64))
            n3 = 1;
        if (CGamePad_Down(GamePad, 32) || n == 200 || n == 250)
            n3 = 2;
        if (commonMenuMes3().mesId)
            ClsMes_MakeMesWin(CommonMenuMes3, 0);
        if (commonMenuMes2().mesId != n2)
            ClsMes_MakeMesWin(CommonMenuMes2, n2);
        ComMenuSePlay(n3);
        return 0;
    }

    // CMenuIconAutoGet::IconMoveTarSet(int, int, int, int, float, float): a leaf (no calls).
    DC_FUNCTION(0x238360, "IconMoveTarSet__16CMenuIconAutoGetFiiiiff", void, CMenuIconAutoGet_IconMoveTarSet, (int self, int a1, int a2, int a3, int a4, Float a5, Float a6))
    {
        Pointer<MenuIconMove>(a1 * 16 + self)->target = a2;
        Pointer<MenuIconMove>(a1 * 16 + self)->item = a3;
        Pointer<MenuIconMove>(a1 * 16 + self)->uses = a4;
        Pointer<MenuIconMove>(a1 * 16 + self)->x = a5;
        Pointer<MenuIconMove>(a1 * 16 + self)->y = a6;
    }

    // CMenuIconAutoGet::IconAutoMoveDraw(): it calls fptosi, DrawIconParts.
    DC_FUNCTION(0x238390, "IconAutoMoveDraw__16CMenuIconAutoGetFv", void, CMenuIconAutoGet_IconAutoMoveDraw, (int self))
    {
        for (int i = 0; turn(i < 3); i++)
        {
            int item = Pointer<MenuIconMove>(i * 16 + self)->item;
            if (item >= 132)
            {
                int fptosi2 = fptosi(Pointer<MenuIconMove>(i * 16 + self)->x);
                DrawIconParts(item, fptosi2, fptosi(Pointer<MenuIconMove>(i * 16 + self)->y), 0, 640, 128, 0);
            }
        }
    }

    // GlobalNameInit(): it calls NameDefaultSet.
    DC_FUNCTION(0x238450, "GlobalNameInit__Fv", void, GlobalNameInit, ())
    {
        for (int i = 0; turn(i < 6); i++)
            NameDefaultSet(i);
    }

    // ExitNameEnterFunc(): it calls MenuTextureDelete, CTextureManager::CleanUpTextureList, CGamePad::AutoRepeatOff,
    // CGamePad::MenuModeOff.
    DC_FUNCTION(0x238630, "ExitNameEnterFunc__Fv", void, ExitNameEnterFunc, ())
    {
        Frame<0x20> frame;
        *Pointer<uint64_t>(frame + 0x18) = *Pointer<uint64_t>(0x2a21f8);
        *Pointer<uint32_t>(frame + 0x18) = world().nameSelect.textureBlock;
        MenuTextureDelete(frame + 0x18);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // GetNameTextureInfo(CTexture **, int, int &, int &): a leaf (no calls).
    DC_FUNCTION(0x2386a0, "GetNameTextureInfo__FPP8CTextureiRiRi", int, GetNameTextureInfo, (int a0, int a1, int a2, int a3))
    {
        int n;
        int n2;
        if (!a1)
        {
            n = 230;
            n2 = *Pointer<uint32_t>(a0);
        }
        else if (a1 < 82)
        {
            n = a1 - 1;
            n2 = *Pointer<uint32_t>(a0 + 4);
        }
        else if (a1 < 162)
        {
            n = a1 - 82;
            n2 = *Pointer<uint32_t>(a0 + 8);
        }
        else
        {
            n = a1 - 162;
            n2 = *Pointer<uint32_t>(a0);
        }
        int n3 = n % 10;
        *Pointer<uint32_t>(a2) = n3 * 22;
        int n4 = n / 10;
        *Pointer<uint32_t>(a3) = n4 * 22;
        return n2;
    }

    // NameCompare(short *, short *): a leaf (no calls).
    DC_FUNCTION(0x2399d0, "NameCompare__FPsPs", int, NameCompare, (int a0, int a1))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            if (uint32_t(int16_t(*Pointer<uint16_t>(a0 + i2 * 2)) ^ int16_t(*Pointer<uint16_t>(a1 + i2 * 2))) < 1)
                i++;
        }
        if (i >= 10)
            return 0;
        return 1;
    }
}
