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
    DC_FUNCTION(0x2384a0, "InitNameRegist__FiiP1", void, InitNameRegist, (int chara2, int textureBlock, int openingBookBuffer))
    {
        World &w = world();
        int readBuffer = openingBookBuffer;
        StartReadBG();
        if (!readBuffer)
            readBuffer = w.readBuffer;
        LoadFileBGMenuData(0x29f5d0 /* "nameregi.pak" */, MenuCalcBufAlignment(readBuffer));
        w.nameSelect.lang = GetMenuLangFlag();
        CGamePad_MenuModeOn(GamePad, 120);
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 9);
        w.nameSelect.chara = chara2;
        w.nameSelect.focus = 4;
        w.nameSelect.cursor = 0;
        if (w.nameSelect.lang != 1 && !w.nameSelect.lang)
            w.nameSelect.table = 0;
        else
            w.nameSelect.table = 2;
        w.nameSelect.row = 0;
        w.nameSelect.state = 1;
        w.nameSelect.frames = 0;
        w.nameSelect.drawn = 0;
        w.nameSelect.textureBlock = textureBlock;
        w.nameSelect.x = 100.0f;
        w.nameSelect.y = 242.0f;
        w.nameSelect.blink = 0;
        w.nameEnterName = Pointer<SaveCharaName>(CSaveData_GetCharaName(w.saveDataPtr, w.nameSelect.chara));
        NameDefaultSet(w.nameSelect.chara);
        w.nameSelect.length = 0;
    }

    // void DrawCharaName(int, int, int, int, int): a character's name drawn.
    DC_FUNCTION(0x238760, "DrawCharaName__Fiiiii", void, DrawCharaName, (int chara2, int a1, int y, int a3, int alpha))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        Pointer<uint32_t> values(frame + 0x88);
        Pointer<int> out(frame + 0x98);
        Pointer<int> out2(frame + 0x9c);
        World &w = world();
        int x = a1;
        Float texture = asFloat(nameTextureInit().texture2);
        copyBytes(values, 0x2959c0, 8);
        values[2] = texture.bits;
        values[0] = w.nameTexture3;
        values[1] = w.nameTexture2;
        values[2] = w.nameTexture1;
        for (int i = 0; turn(i < 10); i++)
        {
            Pointer<CTexture> nameTextureInfo = GetNameTextureInfo(values, w.nameEnterName->text[i], out, out2);
            *intRect2 = {*out, *out2, 22, 22};
            *intRect = {x, y, 22, 22};
            int n = a3 & 255;
            DrawMenu2DSprite2(nameTextureInfo, intRect, intRect2, n, n, n, alpha);
            x += 22;
        }
    }

    // void DrawNameRegiWaku(int, int, int, int, int): the name entry's frame drawn.
    DC_FUNCTION(0x238880, "DrawNameRegiWaku__Fiiiii", void, DrawNameRegiWaku, (int a0, int a1, int a2, int a3, int alpha))
    {
        Frame<0xd0> frame;
        Pointer<DrawNameRegiWakuFrame> drawNameRegiWakuFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        World &w = world();
        Float blink = 0.1f * Float(w.nameSelect.blink % 29);
        drawNameRegiWakuFrame->box[0] = fptosi(Float(a0) + blink);
        drawNameRegiWakuFrame->box[1] = fptosi(Float(a1) + blink);
        drawNameRegiWakuFrame->box[2] = fptosi(Float(a0 + a2) - blink);
        drawNameRegiWakuFrame->box[3] = fptosi(Float(a1 + a2) - blink);
        copyBytes(AddressOf(drawNameRegiWakuFrame, corners[0]), 0x2959d0, 16);
        int box = int16_t(uint16_t(drawNameRegiWakuFrame->box[0]));
        drawNameRegiWakuFrame->corners[0] = box;
        int box2 = int16_t(uint16_t(drawNameRegiWakuFrame->box[1]));
        drawNameRegiWakuFrame->corners[1] = box2;
        int box3 = int16_t(uint16_t(drawNameRegiWakuFrame->box[2]));
        drawNameRegiWakuFrame->corners[2] = box3;
        drawNameRegiWakuFrame->corners[3] = box2;
        drawNameRegiWakuFrame->corners[4] = box;
        box = int16_t(uint16_t(drawNameRegiWakuFrame->box[3]));
        drawNameRegiWakuFrame->corners[5] = box;
        drawNameRegiWakuFrame->corners[6] = box3;
        drawNameRegiWakuFrame->corners[7] = box;
        copyBytes(AddressOf(drawNameRegiWakuFrame, texCorners[0]), 0x2959e0, 16);
        for (int i = 0; turn(i < 4); i++)
        {
            *intRect2 = {drawNameRegiWakuFrame->texCorners[i * 2], drawNameRegiWakuFrame->texCorners[i * 2 + 1], 16, 16};
            *intRect = {drawNameRegiWakuFrame->corners[i * 2], drawNameRegiWakuFrame->corners[i * 2 + 1], 12, 12};
            int n = a3 & 255;
            DrawMenu2DSprite2(w.nameTexture0, intRect, intRect2, n, n, n, alpha);
        }
    }

    // void DrawCharaNameUp(int, int, int, int): the name being entered drawn above the table.
    DC_FUNCTION(0x238a70, "DrawCharaNameUp__Fiiii", void, DrawCharaNameUp, (int a0, int a1, int a2, int alpha))
    {
        Frame<0x190> frame;
        Pointer<Float> values(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xf0);
        Pointer<IntRect> intRect4(frame + 0x100);
        Pointer<IntRect> intRect5(frame + 0x110);
        Pointer<IntRect> intRect6(frame + 0x120);
        Pointer<IntRect> intRect7(frame + 0x130);
        Pointer<IntRect> intRect8(frame + 0x140);
        Pointer<IntRect> intRect9(frame + 0x150);
        Pointer<IntRect> intRect10(frame + 0x160);
        Pointer<IntRect> intRect11(frame + 0x170);
        Pointer<IntRect> intRect12(frame + 0x180);
        World &w = world();
        int chara = w.nameSelect.chara;
        int x = a0 - 2;
        int y = a1 + 14;
        int x2 = 0;
        int y2 = chara * 106;
        if (chara >= 3)
        {
            x2 = 106;
            y2 = (chara - 3) * 106;
        }
        DrawMenu2DSprite(w.nameEnterChara, Rect(x, y, 88, 88), Rect(x2, y2, 106, 106), alpha);
        DrawMenuHelpWindow(CTextureManager_GetTexture2(TexManager, 0x29f5e0 /* "window" */, -1), -1, x + 102, y + 16, 8.6f, 1.0f, alpha);
        *intRect4 = {0, 256, 26, 24};
        *intRect3 = {x + 97, y + 16, 26, 23};
        int n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect3, intRect4, n, n, n, alpha);
        *intRect6 = {26, 256, 172, 24};
        *intRect5 = {x + 123, y + 16, 210, 23};
        n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect5, intRect6, n, n, n, alpha);
        *intRect8 = {198, 256, 26, 24};
        *intRect7 = {x + 333, y + 16, 26, 23};
        n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect7, intRect8, n, n, n, alpha);
        MenuTextureReload(atoraNameMes().fontTexture);
        int mesLen_system = ClsMes_GetMesLen_system(AtoraNameMes, chara - 1220);
        uint64_t widths = nameCharWidths().widths45;
        Float width = nameCharWidths().width6;
        copyBytes(values, 2710000, 16);
        *Pointer<uint64_t>(values.address + 16) = widths;
        values[6] = width;
        atoraNameMes().lines[0].x = fptosi(290.0f - values[w.nameSelect.lang] * (Float(mesLen_system) / 2.0f));
        atoraNameMes().lines[0].y = 82;
        atoraNameMes().alpha = alpha;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        MenuTextureReload(w.nameSelect.textureBlock);
        if (w.nameSelect.focus < 6)
        {
            *intRect = {x + 89, y + 25, 24, 24};
            *intRect2 = {24, 472, 24, 24};
            DrawMenu2DSprite(w.nameTexture0, intRect, intRect2, alpha);
            intRect2->x += 25;
            intRect->x = x + 331;
            DrawMenu2DSprite(w.nameTexture0, intRect, intRect2, alpha);
        }
        DrawCharaName(chara, a0 + 120, a1 + 58, a2, alpha);
        x = a0 + 122;
        y = a1 + 82;
        int i = 0;
        if (w.nameSelect.focus == 7)
        {
            for (i = 10; turn(i > 0); i--)
            {
                int text = w.nameEnterName->text[i - 1];
                if (text && text != 230)
                    break;
            }
        }
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            n = a2;
            if (w.nameSelect.focus == 7 && i2 >= i)
                n = 56;
            *intRect10 = {470, 328, 18, 2};
            *intRect9 = {x, y, 18, 2};
            int n2 = n & 255;
            DrawMenu2DSprite2(w.nameTexture0, intRect9, intRect10, n2, n2, n2, alpha);
            x += 22;
        }
        int length = w.nameSelect.length;
        if (length >= 10)
            length = 9;
        n = a0 + 110 + length * 22;
        int n2 = a1 + 48;
        int state = w.nameSelect.state;
        if (state == 2)
            return;
        if (state == 1)
            return;
        if (w.nameSelect.focus >= 6)
            return;
        DrawNameRegiWaku(n, n2, 30, a2, alpha);
        int blink = w.nameSelect.blink - 15;
        if (w.nameSelect.focus >= 6)
            blink = 0;
        y = fptosi(Float(n2 - 20) + 4.0f * sinf(0.20943952f * Float(blink % 31)));
        *intRect12 = {488, 328, 24, 24};
        *intRect11 = {n + 20, y, 24, 24};
        n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect11, intRect12, n, n, n, alpha);
    }

    // void DrawNameTemplete(int, int, int, int): the letters' table drawn.
    DC_FUNCTION(0x2390a0, "DrawNameTemplete__Fiiii", void, DrawNameTemplete, (int x, int y, int a2, int alpha))
    {
        Frame<0x210> frame;
        Pointer<DrawNameTempleteFrame> drawNameTempleteFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<IntRect> intRect2(frame + 0x130);
        Pointer<IntRect> intRect3(frame + 0x140);
        Pointer<IntRect> intRect4(frame + 0x150);
        Pointer<IntRect> intRect5(frame + 0x160);
        Pointer<IntRect> intRect6(frame + 0x170);
        Pointer<IntRect> intRect7(frame + 0x180);
        Pointer<IntRect> intRect8(frame + 0x190);
        Pointer<IntRect> intRect9(frame + 0x1b0);
        Pointer<IntRect> intRect10(frame + 0x1d0);
        Pointer<IntRect> intRect11(frame + 0x1e0);
        Pointer<IntRect> intRect12(frame + 0x1f0);
        World &w = world();
        int table = w.nameSelect.table;
        int lastCursor = w.nameSelect.lastCursor;
        copyBytes(AddressOf(drawNameTempleteFrame, counts[0]), 0x2a2200 /* "Y" */, 8);
        *intRect4 = {0, 0, 512, 256};
        *intRect3 = {x, y, 512, 256};
        int n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect3, intRect4, n, n, n, alpha);
        int lang = w.nameSelect.lang;
        if (lang > 0)
            lang = 1;
        copyBlock(AddressOf(drawNameTempleteFrame, columnX[0]), 0x295a10, 44, 16);
        copyBlock(AddressOf(drawNameTempleteFrame, columnW[0]), 0x295a40 /* "N" */, 44, 16);
        int h = 24;
        if (w.nameSelect.state == 6)
        {
            int x2 = x + drawNameTempleteFrame->columnX[lang * 11 + lastCursor];
            int y2 = y + 6 + ((lastCursor / 6) * 9) * 3;
            int x3 = 0;
            int i;
            int y3;
            if (lastCursor < 6)
            {
                i = 0;
                y3 = 328;
            }
            else
            {
                i = 6;
                y3 = 352;
            }
            for (; turn(i < lastCursor); i++)
                x3 += drawNameTempleteFrame->columnW[lang * 11 + i];
            if (lastCursor == 5)
            {
                y2 += 4;
                h = 40;
            }
            int columnW = drawNameTempleteFrame->columnW[lang * 11 + lastCursor];
            *intRect6 = {x3, y3, columnW, h};
            *intRect5 = {x2, y2, columnW, h};
            n = a2 & 255;
            DrawMenu2DSprite2(w.nameTexture0, intRect5, intRect6, n, n, n, alpha);
        }
        drawNameTempleteFrame->tableOffset = table << 1;
        int x2 = x + Pointer<DrawNameTempleteFrame>(drawNameTempleteFrame->tableOffset + bytes.address)->columnX[lang * 11];
        int i = 0;
        int x3 = 0;
        for (; turn(i < table); i++)
            x3 += drawNameTempleteFrame->columnW[lang * 11 + i];
        int columnW = Pointer<DrawNameTempleteFrame>(drawNameTempleteFrame->tableOffset + bytes.address)->columnW[lang * 11];
        *intRect8 = {x3, 328, columnW, 24};
        *intRect7 = {x2, y + 6, columnW, 24};
        n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, intRect7, intRect8, n, n, n, alpha);
        n = x + 56;
        int n2 = y + 84;
        int y2 = n2;
        if (!table)
            drawNameTempleteFrame->texture = w.nameTexture2;
        if (table == 1)
            drawNameTempleteFrame->texture = w.nameTexture1;
        if (table == 3)
        {
            x2 = n;
            for (int counts = 0; turn(counts < drawNameTempleteFrame->counts[3]); counts++)
            {
                i = counts + 2;
                if (counts >= 12 && counts < 15)
                    i++;
                if (counts >= 15 && counts < 20)
                    i += 2;
                if (counts >= 20)
                    i = counts + 23;
                *intRect12 = {(i % 10) * 22, (i / 10) * 22 + 110, 22, 23};
                *intRect11 = {x2, y2, 22, 22};
                int n3 = a2 & 255;
                DrawMenu2DSprite2(w.nameTexture3, intRect11, intRect12, n3, n3, n3, alpha);
                x2 += 38;
                if (counts % 10 == 9)
                {
                    x2 -= 380;
                    y2 += 26;
                }
            }
            return;
        }
        if (table == 2)
        {
            x2 = n - 14;
            for (int counts = 0; turn(counts < drawNameTempleteFrame->counts[2]); counts++)
            {
                x3 = (counts % 10) * 22;
                int y3 = (counts / 10) * 22;
                if (counts >= 52)
                {
                    x3 = (counts - 52) * 22;
                    y3 = 176;
                }
                *intRect2 = {x3, y3, 22, 23};
                DrawMenu2DSprite2(w.nameTexture3, Rect(x2 + 1, y2 + 1, 22, 22), intRect2, 0, 0, 0, (alpha * 80) >> 7);
                *intRect10 = {x2, y2, 22, 22};
                int n3 = a2 & 255;
                DrawMenu2DSprite2(w.nameTexture3, intRect10, intRect2, n3, n3, n3, alpha);
                x2 += 34;
                if (counts < 26)
                {
                    if (counts % 13 == 12)
                    {
                        y2 += 26;
                        x2 -= 442;
                    }
                    if (counts == 25)
                        x2 = n - 14;
                }
                else if (counts < 52)
                {
                    n3 = counts - 26;
                    if (n3 % 13 == 12)
                    {
                        x2 -= 442;
                        y2 += 30;
                    }
                    if (n3 == 25)
                        x2 = n - 14;
                }
            }
            return;
        }
        if (table != 1 && table)
            return;
        x2 = n - 8;
        for (int counts = 0; turn(counts < Pointer<DrawNameTempleteFrame>(drawNameTempleteFrame->tableOffset + bytes.address)->counts[0]); counts++)
        {
            *intRect = {(counts % 10) * 22, (counts / 10) * 22, 22, 23};
            DrawMenu2DSprite2(drawNameTempleteFrame->texture, Rect(x2 + 1, y2 + 1, 22, 22), intRect, 0, 0, 0, (alpha * 80) >> 7);
            *intRect9 = {x2, y2, 22, 22};
            int n3 = a2 & 255;
            DrawMenu2DSprite2(drawNameTempleteFrame->texture, intRect9, intRect, n3, n3, n3, alpha);
            if (counts < 35 && counts != 29)
            {
                x2 += 38;
                if (counts % 5 == 4)
                {
                    x2 -= 190;
                    y2 += 26;
                }
            }
            else if (counts >= 80)
                y2 += 26;
            else
            {
                switch (counts)
                {
                case 29:
                    x2 = n + 202;
                    y2 = n2;
                    break;
                case 35:
                case 36:
                case 43:
                case 44:
                    x2 += 76;
                    break;
                case 37:
                case 42:
                case 45:
                    x2 -= 152;
                    y2 += 26;
                    break;
                case 49:
                    x2 -= 114;
                    y2 += 26;
                    break;
                case 54:
                    y2 = n2;
                    if (!table)
                        counts = 80;
                    if (table == 1)
                        counts = 79;
                    x2 += 38;
                    break;
                default:
                    x2 += 38;
                    break;
                }
            }
        }
    }

    // int CheckName(): whether the name entered is allowed (NameCompare against the others).
    DC_FUNCTION(0x239a40, "CheckName__Fv", int, CheckName, ())
    {
        Frame<0x50> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x20);
        World &w = world();
        copyBlock(values, 0x295a70, 40, 16);
        int i = 0;
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            int text = w.nameEnterName->text[i2];
            if (!text || text == 230)
                i++;
        }
        if (i >= 10)
            return 2;
        for (int i2 = 0; turn(i2 < 2); i2++)
        {
            if (!NameCompare(w.nameEnterName, i2 * 20 + bytes.address + 32))
                return 0;
        }
        for (int i2 = w.nameSelect.chara - 1; turn(i2 >= 0); i2--)
        {
            int charaName = CSaveData_GetCharaName(w.saveDataPtr, i2);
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
        Pointer<IntRect> intRect2(frame + 0x130);
        Float f = 0;
        nameEnterDrawFrame.as<FloatSaves>()->f21 = f;
        Float x = 0;
        nameEnterDrawFrame.as<FloatSaves>()->f20 = x;
        setbilinear(0);
        if (world().nameSelect.chara)
            AllFadeForMenu(128);
        if (!world().nameSelect.drawn)
        {
            ReadBG();
            if (!ReadBGSync())
            {
                copyBlock(textureFileEntry, 0x295aa0, 36, 16);
                int textureBlock = world().nameSelect.textureBlock;
                textureFileEntry->slot = textureBlock;
                textureFileEntry2->slot = textureBlock;
                Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
                textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29f610 /* "nameregi.img" */, 0);
                CTextureManager_DeleteTextureBlock(TexManager, world().nameSelect.textureBlock);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
                world().nameTexture0 = CTextureManager_GetTexture2(TexManager, 0x29f620 /* "nametemp" */, -1).address;
                world().nameTexture1 = CTextureManager_GetTexture2(TexManager, 0x29f630 /* "hira" */, -1).address;
                world().nameTexture2 = CTextureManager_GetTexture2(TexManager, 0x29f638 /* "kata" */, -1).address;
                world().nameTexture3 = CTextureManager_GetTexture2(TexManager, 0x29f640 /* "alphabet" */, -1).address;
                world().nameEnterChara = CTextureManager_GetTexture2(TexManager, 0x29f650 /* "charaface" */, -1).address;
                world().nameSelect.drawn = 1;
                int packFile = GetPackFile2(readBGFile->data, 0x29f660 /* "nameregi.bin" */, 0);
                int packFile2 = GetPackFile2(readBGFile->data, 0x29f670 /* "nameregi2.bin" */, 0);
                InitMenuMesSet(3, packFile);
                ClsMes_SetBuff(CommonMenuMes2, packFile2);
                Float scale = nameEnterDrawInit().scale;
                int last = nameEnterDrawInit().last;
                copyBytes(AddressOf(nameEnterDrawFrame, cellSizes[0]), 0x295ac8, 8);
                *AddressOf(nameEnterDrawFrame, cellSizes[4]).as<uint32_t>() = scale.bits;
                *AddressOf(nameEnterDrawFrame, cellSizes[6]).as<uint16_t>() = last;
                int lang = world().nameSelect.lang;
                commonMenuMes2().cellW = nameEnterDrawFrame->cellSizes[lang].x;
                commonMenuMes2().cellH = nameEnterDrawFrame->cellSizes[lang].y;
                commonMenuMes2().fitToText = 0;
                commonMenuMes3().fitToText = 0;
                atoraNameMes().textVars[0] = world().nameSelect.chara + 60;
                ClsMes_MakeMesWin(AtoraNameMes, 30);
            }
            if (!world().nameSelect.chara)
                return;
        }
        int lang = world().nameSelect.lang;
        MenuTextureReload(world().nameSelect.textureBlock);
        int chara = world().nameSelect.chara;
        int alpha = 128;
        int n = 128;
        if (world().nameSelect.state == 1)
        {
            alpha = world().nameSelect.frames * 5;
            if (alpha >= 129)
            {
                alpha = 128;
                world().nameSelect.state = 0;
            }
        }
        if (world().nameSelect.focus >= 6)
            n = 56;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29f680 /* "frame_image" */, -1);
        if ((chara || !world().nameSelect.drawn) && texture)
            FrameImageDraw(128, 128);
        if (!world().nameSelect.drawn)
            return;
        MenuTextureReload(world().nameSelect.textureBlock);
        DrawMenu2DSprite(world().nameTexture0, Rect(48, 33, 60, 39), Rect(448, 256, 60, 40), alpha);
        DrawMenu2DSprite(world().nameTexture0, Rect(110, 36, 174, 31), Rect(192, 376, 174, 32), alpha);
        int n2 = n;
        if (world().nameSelect.focus >= 6)
            n2 = 128;
        DrawCharaNameUp(62, 54, n2, alpha);
        DrawNameTemplete(66, 158, n, alpha);
        int focus = world().nameSelect.focus;
        if (focus != 4)
        {
            if (focus == 5)
            {
                if (lang != 1 && !lang)
                {
                    Float scale = nameEnterDrawInit2().scale;
                    int last = nameEnterDrawInit2().last;
                    copyBytes(AddressOf(nameEnterDrawFrame, keyTable[0]), 0x295ae0 /* "X" */, 16);
                    *AddressOf(nameEnterDrawFrame, keyTable[8]).as<uint32_t>() = scale.bits;
                    nameEnterDrawFrame->keyTable[10] = last;
                    x = Float(nameEnterDrawFrame->keyTable[world().nameSelect.cursor]);
                }
                else
                {
                    Float cursorX = asFloat(nameCursorXs().cursorX89);
                    int cursorX2 = nameCursorXs().cursorX10;
                    copyBytes(AddressOf(nameEnterDrawFrame, cursorXs[0]), 0x295b00 /* "X" */, 16);
                    *AddressOf(nameEnterDrawFrame, cursorXs[8]).as<uint32_t>() = cursorX.bits;
                    nameEnterDrawFrame->cursorXs[10] = cursorX2;
                    x = Float(nameEnterDrawFrame->cursorXs[world().nameSelect.cursor]);
                }
                int cursor = world().nameSelect.cursor;
                if (cursor < 6)
                {
                    f = 164.0f;
                    if (cursor == 5)
                        f = Float(164.0f) + 4.0f;
                }
                else
                    f = 188.0f;
            }
        }
        else
        {
            int table = world().nameSelect.table;
            n2 = int16_t(InputModeOrikaeshi[table]);
            int n3 = int16_t(InputModeMovetbl[table * 2]);
            int n4 = int16_t(InputModeMovetbl[table * 2 + 1]);
            int cursor = world().nameSelect.cursor;
            int n5 = cursor % n2;
            x = Float(n3 * n5 + 98);
            f = Float(n4 * (cursor / n2) + 238);
            if (table < 2)
            {
                x -= 8.0f;
                if (n5 >= 5)
                    x += 20.0f;
                int row = world().nameSelect.row;
                if (row > 0)
                {
                    x = Float(n3 * n2 + 110);
                    f = Float(n4 * (row - 1) + 238);
                }
            }
            if (table == 2)
                x -= 14.0f;
        }
        if (focus < 6)
        {
            if (abs(fptosi(x - world().nameSelect.x)) < 324)
            {
                Float x2 = world().nameSelect.x;
                world().nameSelect.x = x2 + (x - x2) / 4.0f;
                Float y = world().nameSelect.y;
                world().nameSelect.y = y + (f - y) / 4.0f;
            }
            else
                world().nameSelect.x = x;
        }
        int state = world().nameSelect.state;
        if (state != 2 && state != 1)
        {
            if (world().nameSelect.focus == 4 && 234.0f <= world().nameSelect.y)
            {
                n2 = fptosi(16.0f + x);
                DrawNameRegiWaku(n2, fptosi(f - 6.0f), 28, n, alpha);
            }
            f = 5.0f * cosf(0.07853982f * Float(world().nameSelect.blink));
            x = world().nameSelect.x + f;
            f = 3.0f * sinf(0.1308997f * Float(world().nameSelect.blink));
            Float y = world().nameSelect.y + f;
            if (world().nameSelect.focus < 8)
            {
                *intRect = {448, 296, 32, 32};
                DrawMenu2DSprite2(world().nameTexture0, Rect(fptosi(2.0f + x), fptosi(2.0f + y), 32, 32), intRect, 0, 0, 0, (alpha * 80) >> 7);
                *intRect2 = {fptosi(x), fptosi(y), 32, 32};
                n &= 255;
                DrawMenu2DSprite2(world().nameTexture0, intRect2, intRect, n, n, n, alpha);
            }
        }
        world().nameSelect.blink++;
        if (world().nameSelect.blink >= 0x7a121)
            world().nameSelect.blink = 0;
        commonMenuMes3().x = 438;
        commonMenuMes3().y = 88;
        DrawMenu2DSprite2(world().nameTexture0, Rect(419, 70, 184, 81), Rect(0, 376, 192, 97), 100, 100, 100, alpha);
        focus = world().nameSelect.focus;
        if (focus >= 6)
        {
            int x2 = 174;
            int y = 170;
            int w = 300;
            if (focus != 8)
            {
                if (focus == 7)
                {
                    x2 = 216;
                    y = 184;
                    w = 218;
                }
            }
            else
            {
                x2 = 186;
                y = 184;
                w = 278;
            }
            DrawMenu2DSprite2(world().nameTexture0, Rect(x2, y, w, 96), Rect(0, 376, 192, 97), 100, 100, 100, alpha);
            commonMenuMes2().x = x2 + 16;
            commonMenuMes2().y = y + 14;
        }
        MenuTextureReload(commonMenuMes2().fontTexture);
        commonMenuMes3().alpha = alpha;
        ClsMes_Step(CommonMenuMes3);
        ClsMes_DrawMesWin(CommonMenuMes3);
        focus = world().nameSelect.focus;
        if (focus == 8 || focus == 7 || focus == 6)
        {
            commonMenuMes2().alpha = alpha;
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
        }
        setbilinear(0);
        switch (world().nameSelect.state)
        {
        case 1:
        {
            int stepFrames = 128 - world().nameSelect.frames * 6;
            if (stepFrames < 0)
                stepFrames = 0;
            if (!world().nameSelect.chara)
                break;
            FrameImageDraw(128, stepFrames);
            break;
        }
        case 3:
            ExitNameEnterFunc();
            [[fallthrough]];
        case 2:
        {
            int frames = world().nameSelect.frames * 3;
            if (frames >= 129)
                frames = 128;
            AllFadeForMenu(frames);
            break;
        }
        }
        if (world().nameSelect.state)
            world().nameSelect.frames++;
        setbilinear(1);
    }

    // int NameEnterKey(): the name entry's keys: the cursor, the letters, the table (nameEnterKana), done.
    DC_FUNCTION(0x23a840, "NameEnterKey__Fv", int, NameEnterKey, ())
    {
        Frame<0xc0> frame;
        Pointer<uint32_t> values(frame + 0x80);
        Pointer<Float> values2(frame + 0x90);
        Pointer<Float> values3(frame + 0xb0);
        World &w = world();
        if (!w.nameSelect.drawn)
            return 0;
        int lang = w.nameSelect.lang;
        int chara = w.nameSelect.chara;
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
        int cursor2 = -1;
        int mesId = -1;
        switch (w.nameSelect.focus)
        {
        case 4:
            if (w.nameSelect.table >= 2)
                w.nameSelect.row = 0;
            if (w.nameSelect.row)
            {
                int n = -1;
                if (CGamePad_Down(GamePad, 4096))
                {
                    if (w.nameSelect.row == 1)
                    {
                        w.nameSelect.row = 0;
                        w.nameSelect.focus = 5;
                        w.nameSelect.cursor = 5;
                    }
                    else
                        w.nameSelect.row--;
                }
                else if (CGamePad_Down(GamePad, 16384))
                {
                    if (w.nameSelect.row < 6)
                        w.nameSelect.row++;
                }
                else if (CGamePad_Down(GamePad, 32768))
                    n = 1;
                else if (CGamePad_Down(GamePad, 8192))
                    n = 0;
                if (n != -1)
                {
                    w.nameSelect.cursor = (w.nameSelect.row - 1) * 10 + n * 9;
                    w.nameSelect.row = 0;
                }
            }
            else
            {
                int table = int16_t(InputModeOrikaeshi[w.nameSelect.table]);
                if (CGamePad_Down(GamePad, 16384))
                {
                    int i = 5;
                    int table2 = w.nameSelect.table;
                    if (table2 != 2)
                    {
                        if (table2 == 3)
                        {
                            i = 3;
                            i--;
                        }
                    }
                    else
                        i--;
                    if (w.nameSelect.cursor / table < i)
                        w.nameSelect.cursor += table;
                }
                else if (CGamePad_Down(GamePad, 32768))
                {
                    int cursor3 = w.nameSelect.cursor;
                    if (cursor3 % table)
                        w.nameSelect.cursor--;
                    else if (w.nameSelect.table >= 2)
                        w.nameSelect.cursor += table - 1;
                    else
                        w.nameSelect.row = cursor3 / table + 1;
                }
                else if (CGamePad_Down(GamePad, 8192))
                {
                    if (table - 1 != w.nameSelect.cursor % table)
                        w.nameSelect.cursor++;
                    else if (w.nameSelect.table >= 2)
                        w.nameSelect.cursor -= table - 1;
                    else
                        w.nameSelect.row = w.nameSelect.cursor / table + 1;
                }
                else if (CGamePad_Down(GamePad, 4096))
                {
                    int cursor3 = w.nameSelect.cursor / table;
                    if (cursor3 > 0)
                        w.nameSelect.cursor -= table;
                    else if (cursor3 <= 0)
                    {
                        w.nameSelect.focus = 5;
                        if (w.nameSelect.cursor < 4)
                            w.nameSelect.cursor += 6;
                        else if (w.nameSelect.cursor >= 4 && w.nameSelect.cursor < 7)
                            w.nameSelect.cursor = 10;
                        else
                            w.nameSelect.cursor = 5;
                    }
                }
            }
            if (CGamePad_Down(GamePad, 64))
                cursor2 = 100;
            else if (CGamePad_Down(GamePad, 32))
                cursor2 = 250;
            break;
        case 5:
        {
            Float word = asFloat(nameEnterKeyInit().word08);
            copyBytes(values3, 0x295b18, 8);
            values3[2] = word;
            if (CGamePad_Down(GamePad, 4096))
            {
                if (lang != 1 && !lang)
                {
                    if (w.nameSelect.cursor >= 6)
                    {
                        if (w.nameSelect.cursor < 8)
                            w.nameSelect.cursor = 0;
                        else if (w.nameSelect.cursor < 10)
                            w.nameSelect.cursor = 1;
                        else if (w.nameSelect.cursor == 10)
                            w.nameSelect.cursor = 2;
                    }
                }
                else
                {
                    if (w.nameSelect.cursor >= 6)
                    {
                        if (w.nameSelect.cursor < 10)
                            w.nameSelect.cursor = 2;
                        else if (w.nameSelect.cursor < 11)
                            w.nameSelect.cursor = 3;
                        else if (w.nameSelect.cursor == 10)
                            w.nameSelect.cursor = 4;
                    }
                }
            }
            else if (CGamePad_Down(GamePad, 16384))
            {
                int cursor3 = w.nameSelect.cursor;
                if (cursor3 >= 6)
                {
                    w.nameSelect.focus = 4;
                    switch (w.nameSelect.cursor)
                    {
                    case 6:
                    case 7:
                        w.nameSelect.cursor = 0;
                        break;
                    case 8:
                        w.nameSelect.cursor = 1;
                        break;
                    case 9:
                        w.nameSelect.cursor = 3;
                        break;
                    case 10:
                        w.nameSelect.cursor = 4;
                        break;
                    }
                }
                else if (cursor3 < 6)
                {
                    if (lang != 1 && !lang)
                    {
                        switch (cursor3)
                        {
                        case 0:
                            w.nameSelect.cursor = 6;
                            break;
                        case 1:
                            w.nameSelect.cursor = 8;
                            break;
                        case 5:
                            w.nameSelect.cursor = 8;
                            w.nameSelect.focus = 4;
                            break;
                        default:
                            w.nameSelect.cursor = 10;
                            break;
                        }
                    }
                    else if (cursor3 != 5)
                    {
                        if (cursor3 != 3)
                        {
                            if (cursor3 != 2)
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
                    if (w.nameSelect.cursor != 5)
                    {
                        if (w.nameSelect.cursor != 6 && w.nameSelect.cursor)
                            w.nameSelect.cursor--;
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
                    if (w.nameSelect.cursor != 5)
                    {
                        if (w.nameSelect.cursor != 6 && w.nameSelect.cursor != 2)
                            w.nameSelect.cursor--;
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
                    if (w.nameSelect.cursor != 10)
                    {
                        if (w.nameSelect.cursor != 5)
                            w.nameSelect.cursor++;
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
                    if (w.nameSelect.cursor != 10)
                    {
                        if (w.nameSelect.cursor != 5)
                            w.nameSelect.cursor++;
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
                cursor2 = 250;
            else if (CGamePad_Down(GamePad, 64))
            {
                w.nameSelect.lastCursor = w.nameSelect.cursor;
                if (w.nameSelect.cursor < 4)
                {
                    if (w.nameSelect.table != w.nameSelect.cursor)
                        w.nameSelect.table = w.nameSelect.cursor;
                }
                else
                {
                    w.nameSelect.state = 6;
                    w.nameSelect.frames = 0;
                    uint64_t pair = nameEnterSelInit().pair;
                    Float scale = nameEnterSelInit().scale;
                    copyBytes(values2, 0x295b30, 16);
                    *Pointer<uint64_t>(values2.address + 16) = pair;
                    values2[6] = scale;
                    cursor2 = values[w.nameSelect.cursor];
                }
            }
            break;
        }
        case 6:
            mesId = chara + 100;
            if (CGamePad_Down(GamePad, 64) || CGamePad_Down(GamePad, 32))
            {
                w.nameSelect.focus = 5;
                w.nameSelect.state = 0;
            }
            break;
        case 7:
        case 8:
            if (w.nameSelect.focus == 7)
                mesId = 91;
            if (w.nameSelect.focus == 8)
                mesId = 95;
            if (CGamePad_Down(GamePad, 64))
            {
                w.nameSelect.state = 0;
                cursor2 = 50;
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                w.nameSelect.focus = 4;
                w.nameSelect.state = 0;
            }
            break;
        }
        if (CGamePad_Down(GamePad, 2048) && w.nameSelect.focus < 6)
            cursor2 = 49;
        CGamePad_Down(GamePad, 16);
        if (CGamePad_Down(GamePad, 4))
            cursor2 = 500;
        if (CGamePad_Down(GamePad, 8))
            cursor2 = 600;
        if (w.nameSelect.focus < 6)
        {
            if (CGamePad_Down(GamePad, 2))
                cursor2 = 400;
            if (CGamePad_Down(GamePad, 1))
                cursor2 = 450;
        }
        int table = w.nameSelect.table;
        switch (cursor2)
        {
        case 49:
        {
            int name = CheckName();
            switch (name)
            {
            case 0:
                for (int i = 0; turn(i < 10); i++)
                    w.nameEnterName->text[i] = 0;
                w.nameSelect.length = 0;
                break;
            case 1:
            {
                w.nameSelect.focus = 7;
                int i;
                for (i = 10; turn(i > 0); i--)
                {
                    int text = w.nameEnterName->text[i - 1];
                    if (text && text != 230)
                        break;
                }
                for (int i2 = 0; turn(i2 < i); i2++)
                {
                    if (!w.nameEnterName->text[i2])
                        w.nameEnterName->text[i2] = 230;
                }
                for (; turn(i < 32); i++)
                    w.nameEnterName->text[i] = 0;
                break;
            }
            case 2:
                NameDefaultSet(w.nameSelect.chara);
                mesId = 95;
                w.nameSelect.focus = 8;
                break;
            }
            break;
        }
        case 50:
            for (int i = 0; turn(i < 10); i++)
                printf(0x29f6b0 /* "CharaName[%d][%d] = %d\n" */, chara, i, w.nameEnterName->text[i]);
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            w.nameSelect.focus = 4;
            w.nameSelect.state = 2;
            w.nameSelect.frames = 0;
            break;
        case 100:
        {
            int cursor3 = w.nameSelect.cursor;
            int length2 = w.nameSelect.length;
            switch (table)
            {
            case 0:
            case 1:
            {
                int n = 1;
                if (table == 1)
                    n = 82;
                switch (w.nameSelect.row)
                {
                case 0:
                {
                    int n2 = cursor3 % 10;
                    int i;
                    if (n2 < 5)
                    {
                        i = n2 + (cursor3 / 10) * 5;
                    }
                    else
                    {
                        i = n2 + 25 + (cursor3 / 10) * 5;
                    }
                    if (i >= 36)
                    {
                        if (i >= 40 && i < 46)
                            i -= 2;
                        else if (i >= 50 && i < 54)
                            i -= 4;
                        else if (i >= 55 && i < 60)
                            i -= 5;
                        else if (i != 37)
                        {
                            if (i != 39 && i != 45)
                            {
                                switch (i)
                                {
                                case 49:
                                    i--;
                                    [[fallthrough]];
                                case 47:
                                    i--;
                                    i--;
                                    i--;
                                    break;
                                default:
                                    i = 230 - n;
                                    break;
                                }
                            }
                            else
                            {
                                i--;
                                i--;
                            }
                        }
                        else
                            i--;
                    }
                    if (length2 >= 10)
                        length2--;
                    w.nameEnterName->text[length2] = i + n;
                    if (w.nameSelect.length < 10)
                        w.nameSelect.length++;
                    break;
                }
                case 1:
                    if (length2 > 0)
                    {
                        int text = w.nameEnterName->text[length2 - 1];
                        if ((text < 6 || text >= 21) && (text < 26 || text >= 31) && (text < 87 || text >= 102) && (text < 107 || text >= 112))
                        {
                            if (text == 3)
                                *Pointer<uint16_t>(length2 * 2 + w.nameEnterName.address - 2) = 81;
                        }
                        else
                            *Pointer<uint16_t>(length2 * 2 + w.nameEnterName.address - 2) += 50;
                    }
                    break;
                case 2:
                    if (length2 > 0)
                    {
                        int text = w.nameEnterName->text[length2 - 1];
                        if ((text >= 26 && text < 31) || (text >= 107 && text < 112))
                            *Pointer<uint16_t>(length2 * 2 + w.nameEnterName.address - 2) += 45;
                    }
                    break;
                case 3:
                {
                    if (length2 >= 10)
                        length2--;
                    w.nameEnterName->text[length2] = (222 - n) + n;
                    if (w.nameSelect.length < 10)
                        w.nameSelect.length++;
                    break;
                }
                default:
                    w.nameEnterName->text[length2] = 230;
                    break;
                }
                break;
            }
            case 2:
            {
                if (cursor3 >= 52)
                {
                    if (cursor3 < 62)
                        cursor3 += 28;
                    else
                        cursor3 = 68;
                }
                if (length2 >= 10)
                    length2--;
                w.nameEnterName->text[length2] = cursor3 + 162;
                if (w.nameSelect.length < 10)
                    w.nameSelect.length++;
                break;
            }
            case 3:
            {
                if (cursor3 >= 12)
                {
                    if (cursor3 >= 12 && cursor3 < 15)
                        cursor3++;
                    else if (cursor3 >= 15 && cursor3 < 20)
                        cursor3 += 2;
                    else if (cursor3 >= 20 && cursor3 < 25)
                        cursor3 += 21;
                    else
                        cursor3 = 16;
                }
                if (length2 >= 10)
                    length2--;
                w.nameEnterName->text[length2] = cursor3 + 214;
                if (w.nameSelect.length < 10)
                    w.nameSelect.length++;
                printf(0x29f690 /* "now Input CHaraID = %d\n" */, w.nameEnterName->text[length2]);
                break;
            }
            }
            break;
        }
        case 200:
            for (int i = w.nameSelect.length + 1; turn(i < 12); i++)
            {
                w.nameEnterName->text[i - 1] = uint16_t(w.nameEnterName->text[i]);
            }
            break;
        case 250:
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
            break;
        }
        case 300:
        {
            int length2 = w.nameSelect.length;
            int i;
            for (i = 9; turn(i >= length2); i--)
            {
                w.nameEnterName->text[i + 1] = uint16_t(w.nameEnterName->text[i]);
            }
            w.nameEnterName->text[i + 1] = 230;
            for (int i2 = 10; turn(i2 < 32); i2++)
                w.nameEnterName->text[i2] = 230;
            break;
        }
        case 400:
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
            break;
        case 450:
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
            break;
        case 500:
        {
            int length2 = w.nameSelect.length;
            if (length2 > 0)
            {
                if (length2 >= 10)
                    w.nameSelect.length = length2 - 1;
                w.nameSelect.length--;
            }
            break;
        }
        case 600:
        {
            if (w.nameSelect.length < 10)
                w.nameSelect.length++;
            break;
        }
        case 700:
            NameDefaultSet(w.nameSelect.chara);
            break;
        case 800:
            w.nameSelect.focus = 6;
            w.nameSelect.state = 8;
            break;
        case 900:
        {
            int length2 = w.nameSelect.length;
            if (length2 <= 0)
                length2 = 0;
            int text = w.nameEnterName->text[length2];
            if ((text < 36 || text >= 39) && (text < 117 || text >= 120))
            {
                if ((text >= 47 && text < 50) || (text >= 128 && text < 131))
                    w.nameEnterName->text[length2] -= 11;
            }
            else
                w.nameEnterName->text[length2] += 11;
            switch (text)
            {
            case 18:
                w.nameEnterName->text[length2] = 50;
                break;
            case 50:
                w.nameEnterName->text[length2] = 68;
                break;
            case 68:
                w.nameEnterName->text[length2] = 18;
                break;
            default:
                if ((text < 6 || text >= 21) && (text < 26 || text >= 31) && (text < 87 || text >= 102) && (text < 107 || text >= 112))
                {
                    if ((text >= 56 && text < 71) || (text >= 76 && text < 81) || (text >= 137 && text < 152) || (text >= 157 && text < 162))
                    {
                        w.nameEnterName->text[length2] -= 50;
                    }
                }
                else
                {
                    w.nameEnterName->text[length2] += 50;
                }
                break;
            }
            if (text >= 162 && text < 188)
            {
                w.nameEnterName->text[length2] += 26;
            }
            else if (text >= 188 && text < 214)
            {
                w.nameEnterName->text[length2] -= 26;
            }
            break;
        }
        }
        int table2 = w.nameSelect.table;
        if (table != table2 && w.nameSelect.focus != 5)
        {
            if (table2 != 2)
            {
                if ((table2 == 3 || table2 == 1) && table == 2)
                {
                    int i = w.nameSelect.cursor / 13;
                    int i2 = w.nameSelect.cursor % 13;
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
                int n = w.nameSelect.cursor / 10;
                int i = w.nameSelect.cursor % 10;
                int row2 = w.nameSelect.row;
                if (row2 > 0)
                    w.nameSelect.cursor = row2 * 13 - 1;
                else
                {
                    if (i >= 5)
                        i++;
                    if (n >= 4)
                        n = 4;
                    w.nameSelect.cursor = i + n * 13;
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
        int se = -1;
        if (cursor != w.nameSelect.cursor || row != w.nameSelect.row)
            se = 0;
        if (length != w.nameSelect.length || table != w.nameSelect.table)
            se = 1;
        if (CGamePad_Down(GamePad, 64))
            se = 1;
        if (CGamePad_Down(GamePad, 32) || cursor2 == 200 || cursor2 == 250)
            se = 2;
        if (commonMenuMes3().mesId)
            ClsMes_MakeMesWin(CommonMenuMes3, 0);
        if (commonMenuMes2().mesId != mesId)
            ClsMes_MakeMesWin(CommonMenuMes2, mesId);
        ComMenuSePlay(se);
        return 0;
    }

    // CMenuIconAutoGet::IconMoveTarSet(int, int, int, int, float, float): a leaf (no calls).
    DC_FUNCTION(0x238360, "IconMoveTarSet__16CMenuIconAutoGetFiiiiff", void, CMenuIconAutoGet_IconMoveTarSet, (Pointer<CMenuIconAutoGet> self, int icon, int target, int item, int uses, Float x, Float y))
    {
        self->icons[icon].target = target;
        self->icons[icon].item = item;
        self->icons[icon].uses = uses;
        self->icons[icon].x = x;
        self->icons[icon].y = y;
    }

    // CMenuIconAutoGet::IconAutoMoveDraw(): it calls fptosi, DrawIconParts.
    DC_FUNCTION(0x238390, "IconAutoMoveDraw__16CMenuIconAutoGetFv", void, CMenuIconAutoGet_IconAutoMoveDraw, (Pointer<CMenuIconAutoGet> self))
    {
        for (int icon = 0; turn(icon < 3); icon++)
        {
            int item = self->icons[icon].item;
            if (item >= 132)
            {
                int x = fptosi(self->icons[icon].x);
                DrawIconParts(item, x, fptosi(self->icons[icon].y), 0, 640, 128, 0);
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
        Pointer<int> values(frame + 0x18);
        copyBytes(values, 0x2a21f8, 8);
        values[0] = world().nameSelect.textureBlock;
        MenuTextureDelete(values);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // GetNameTextureInfo(CTexture **, int, int &, int &): a leaf (no calls).
    DC_FUNCTION(0x2386a0, "GetNameTextureInfo__FPP8CTextureiRiRi", Pointer<CTexture>, GetNameTextureInfo, (Pointer<int> a0, int a1, Pointer<int> out, Pointer<int> out2))
    {
        int n;
        int n2;
        if (!a1)
        {
            n = 230;
            n2 = *a0;
        }
        else if (a1 < 82)
        {
            n = a1 - 1;
            n2 = a0[1];
        }
        else if (a1 < 162)
        {
            n = a1 - 82;
            n2 = a0[2];
        }
        else
        {
            n = a1 - 162;
            n2 = *a0;
        }
        *out = (n % 10) * 22;
        *out2 = (n / 10) * 22;
        return Pointer<CTexture>(n2);
    }

    // NameCompare(short *, short *): a leaf (no calls).
    DC_FUNCTION(0x2399d0, "NameCompare__FPsPs", int, NameCompare, (Pointer<int16_t> nameEnterName, Pointer<int16_t> charaName))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            if (nameEnterName[i2] == charaName[i2])
                i++;
        }
        if (i >= 10)
            return 0;
        return 1;
    }
}
