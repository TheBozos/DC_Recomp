// The name entry (InitNameRegist, NameEnterKey, NameEnterDraw and their draws): its name, textures and table left
// guest RAM for the native world (world.h: name...), and its state is a typed record there (world.h: NameSelect, was
// 0x1DABC40).
#include "dc/decomp/ps2float.h"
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

    // void InitNameRegist(int, int, ...): the name entry set up: the character and its name (nameEnterChara,
    // nameEnterName), the cursor.
    DC_FUNCTION(0x2384a0, "InitNameRegist__FiiP1", void, InitNameRegist, (int a0, int a1, int a2))
    {
        World &w = world();
        int readBuffer = a2;
        StartReadBG();
        if (!readBuffer)
            readBuffer = w.readBuffer;
        LoadFileBGMenuData(0x29f5d0, MenuCalcBufAlignment(readBuffer));
        w.nameSelect.lang = GetMenuLangFlag();
        CGamePad_MenuModeOn(0x1cbc540, 120);
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 30, 9);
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
        w.nameSelect.x = Float(100.0f).bits;
        w.nameSelect.y = Float(242.0f).bits;
        w.nameSelect.blink = 0;
        w.nameEnterName = CSaveData_GetCharaName(w.saveDataPtr, w.nameSelect.chara);
        NameDefaultSet(w.nameSelect.chara);
        w.nameSelect.length = 0;
    }

    // void DrawCharaName(int, int, int, int, int): a character's name drawn.
    DC_FUNCTION(0x238760, "DrawCharaName__Fiiiii", void, DrawCharaName, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        World &w = world();
        int i = a1;
        int n = frame + 0x88;
        Float texture2 = asFloat(nameTextureInit().texture2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2959c0);
        *Pointer<uint32_t>(n + 8) = texture2.bits;
        *Pointer<uint32_t>(frame + 0x88) = w.nameTexture3;
        *Pointer<uint32_t>(frame + 0x8c) = w.nameTexture2;
        *Pointer<uint32_t>(frame + 0x90) = w.nameTexture1;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 10)
                return;
            loopTurned();
            int nameTextureInfo = GetNameTextureInfo(frame + 0x88, int16_t(Pointer<SaveCharaName>(w.nameEnterName)->text[i2]), frame + 0x98, frame + 0x9c);
            int n2 = *Pointer<uint32_t>(frame + 0x9c);
            Pointer<IntRect>(frame + 0x70)->x = *Pointer<uint32_t>(frame + 0x98);
            Member(IntRect, y, frame + 0x74) = n2;
            Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x16)).bits;
            Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x16)).bits;
            Pointer<IntRect>(frame + 0x60)->x = i;
            Member(IntRect, y, frame + 0x64) = a2;
            Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x16)).bits;
            Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x16)).bits;
            int n3 = a3 & 255;
            DrawMenu2DSprite2(nameTextureInfo, frame + 0x60, frame + 0x70, n3, n3, n3, a4);
            i += 22;
            i2++;
        }
    }

    // void DrawNameRegiWaku(int, int, int, int, int): the name entry's frame drawn.
    DC_FUNCTION(0x238880, "DrawNameRegiWaku__Fiiiii", void, DrawNameRegiWaku, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xd0> frame;
        World &w = world();
        Float f = asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(w.nameSelect.blink % 29);
        Member(DrawNameRegiWakuFrame, box[0], frame + 0x80) = fptosi(Float(a0) + f);
        int fptosi2 = fptosi(Float(a1) + f);
        int n = frame + 0x84;
        Member(DrawNameRegiWakuFrame, box[1], uint32_t(n)) = fptosi2;
        int fptosi3 = fptosi(Float(a0 + a2) - f);
        int n2 = frame + 0x88;
        Member(DrawNameRegiWakuFrame, box[2], uint32_t(n2)) = fptosi3;
        int fptosi4 = fptosi(Float(a1 + a2) - f);
        int n3 = frame + 0x8c;
        Member(DrawNameRegiWakuFrame, box[3], uint32_t(n3)) = fptosi4;
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x2959d0);
        int box = int16_t(uint16_t(Member(DrawNameRegiWakuFrame, box[0], frame + 0x80)));
        Member(DrawNameRegiWakuFrame, corners[0], frame + 0x90) = box;
        int box2 = int16_t(uint16_t(Member(DrawNameRegiWakuFrame, box[1], uint32_t(n))));
        Member(DrawNameRegiWakuFrame, corners[1], frame + 0x92) = box2;
        int box3 = int16_t(uint16_t(Member(DrawNameRegiWakuFrame, box[2], uint32_t(n2))));
        Member(DrawNameRegiWakuFrame, corners[2], frame + 0x94) = box3;
        Member(DrawNameRegiWakuFrame, corners[3], frame + 0x96) = box2;
        Member(DrawNameRegiWakuFrame, corners[4], frame + 0x98) = box;
        int box4 = int16_t(uint16_t(Member(DrawNameRegiWakuFrame, box[3], uint32_t(n3))));
        Member(DrawNameRegiWakuFrame, corners[5], frame + 0x9a) = box4;
        Member(DrawNameRegiWakuFrame, corners[6], frame + 0x9c) = box3;
        Member(DrawNameRegiWakuFrame, corners[7], frame + 0x9e) = box4;
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2959e0);
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            Pointer<DrawNameRegiWakuFrame> drawNameRegiWakuFrame((i << 2) + (frame + 0));
            int texCorners = int16_t(drawNameRegiWakuFrame->texCorners[1]);
            Pointer<IntRect>(frame + 0xc0)->x = int16_t(drawNameRegiWakuFrame->texCorners[0]);
            Member(IntRect, y, frame + 0xc4) = texCorners;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x10)).bits;
            int corners = int16_t(drawNameRegiWakuFrame->corners[1]);
            Pointer<IntRect>(frame + 0xb0)->x = int16_t(drawNameRegiWakuFrame->corners[0]);
            Member(IntRect, y, frame + 0xb4) = corners;
            Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0xc)).bits;
            int n4 = a3 & 255;
            DrawMenu2DSprite2(w.nameTexture0, frame + 0xb0, frame + 0xc0, n4, n4, n4, a4);
            i++;
        }
    }

    // void DrawCharaNameUp(int, int, int, int): the name being entered drawn above the table.
    DC_FUNCTION(0x238a70, "DrawCharaNameUp__Fiiii", void, DrawCharaNameUp, (int a0, int a1, int a2, int a3))
    {
        Frame<0x190> frame;
        World &w = world();
        int chara = w.nameSelect.chara;
        int n = a0 - 2;
        int n2 = a1 + 14;
        int n3 = 0;
        int n4 = chara * 106;
        if (chara >= 3)
        {
            n3 = 106;
            n4 = (chara - 3) * 106;
        }
        Pointer<IntRect>(frame + 0xe0)->x = n3;
        Member(IntRect, y, frame + 0xe4) = n4;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x6a)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x6a)).bits;
        Pointer<IntRect>(frame + 0xd0)->x = n;
        Member(IntRect, y, frame + 0xd4) = n2;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x58)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x58)).bits;
        DrawMenu2DSprite(w.nameEnterChara, frame + 0xd0, frame + 0xe0, a3);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29f5e0, -1);
        DrawMenuHelpWindow(texture2, -1, n + 102, n2 + 16, asFloat(*Pointer<uint32_t>(0x2a19ac)), 1.0f, a3);
        Pointer<IntRect>(frame + 0x100)->x = 0;
        Member(IntRect, y, frame + 0x104) = Float(Float::raw(0x100)).bits;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0xf0)->x = n + 97;
        Member(IntRect, y, frame + 0xf4) = n2 + 16;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x17)).bits;
        int n5 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0xf0, frame + 0x100, n5, n5, n5, a3);
        Pointer<IntRect>(frame + 0x120)->x = Float(Float::raw(0x1a)).bits;
        Member(IntRect, y, frame + 0x124) = Float(Float::raw(0x100)).bits;
        Member(IntRect, w, frame + 0x128) = Float(Float::raw(0xac)).bits;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x110)->x = n + 123;
        Member(IntRect, y, frame + 0x114) = n2 + 16;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0xd2)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x17)).bits;
        int n6 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0x110, frame + 0x120, n6, n6, n6, a3);
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0xc6)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x100)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x130)->x = n + 333;
        Member(IntRect, y, frame + 0x134) = n2 + 16;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x17)).bits;
        int n7 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0x130, frame + 0x140, n7, n7, n7, a3);
        MenuTextureReload(atoraNameMes().fontTexture);
        int mesLen_system = ClsMes_GetMesLen_system(0x1da52d0, chara - 1220);
        int n8 = frame + 0x90;
        uint64_t widths45 = nameCharWidths().widths45;
        Float width6 = asFloat(nameCharWidths().width6);
        *Pointer<Quad>(n8) = *Pointer<Quad>(2710000);
        *Pointer<uint64_t>(n8 + 16) = widths45;
        *Pointer<uint32_t>(n8 + 24) = width6.bits;
        atoraNameMes().lines[0].x = fptosi(290.0f - asFloat(*Pointer<uint32_t>((w.nameSelect.lang << 2) + (frame + 0) + 144)) * (Float(mesLen_system) / 2.0f));
        atoraNameMes().lines[0].y = 82;
        atoraNameMes().alpha = a3;
        ClsMes_Step(0x1da52d0);
        ClsMes_DrawMesWin(0x1da52d0);
        MenuTextureReload(w.nameSelect.textureBlock);
        if (w.nameSelect.focus < 6)
        {
            Pointer<IntRect>(frame + 0xb0)->x = n + 89;
            Member(IntRect, y, frame + 0xb4) = n2 + 25;
            Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x18)).bits;
            Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x18)).bits;
            Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x18)).bits;
            Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0x1d8)).bits;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x18)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x18)).bits;
            DrawMenu2DSprite(w.nameTexture0, frame + 0xb0, frame + 0xc0, a3);
            Pointer<IntRect>(frame + 0xc0)->x += 25;
            Pointer<IntRect>(frame + 0xb0)->x = n + 331;
            DrawMenu2DSprite(w.nameTexture0, frame + 0xb0, frame + 0xc0, a3);
        }
        DrawCharaName(chara, a0 + 120, a1 + 58, a2, a3);
        int i = a0 + 122;
        int n9 = a1 + 82;
        int i2 = 0;
        if (w.nameSelect.focus == 7)
        {
            for (i2 = 10; turn(i2 > 0); i2--)
            {
                int text = int16_t(Pointer<SaveCharaName>(w.nameEnterName)->text[i2 - 1]);
                if (text && text != 230)
                    break;
            }
        }
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n10 = a2;
            if (w.nameSelect.focus == 7 && i3 >= i2)
                n10 = 56;
            Pointer<IntRect>(frame + 0x160)->x = Float(Float::raw(0x1d6)).bits;
            Member(IntRect, y, frame + 0x164) = Float(Float::raw(0x148)).bits;
            Member(IntRect, w, frame + 0x168) = Float(Float::raw(0x12)).bits;
            Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x2)).bits;
            Pointer<IntRect>(frame + 0x150)->x = i;
            Member(IntRect, y, frame + 0x154) = n9;
            Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x12)).bits;
            Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x2)).bits;
            int n11 = n10 & 255;
            DrawMenu2DSprite2(w.nameTexture0, frame + 0x150, frame + 0x160, n11, n11, n11, a3);
            i += 22;
        }
        int length = w.nameSelect.length;
        if (length >= 10)
            length = 9;
        int n12 = a0 + 110 + length * 22;
        int n13 = a1 + 48;
        int state = w.nameSelect.state;
        if (state == 2)
            return;
        if (state == 1)
            return;
        if (w.nameSelect.focus >= 6)
            return;
        DrawNameRegiWaku(n12, n13, 30, a2, a3);
        int n14 = w.nameSelect.blink - 15;
        if (w.nameSelect.focus >= 6)
            n14 = 0;
        int fptosi2 = fptosi(Float(n13 - 20) + 4.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a19b0)) * Float(n14 % 31)));
        Pointer<IntRect>(frame + 0x180)->x = Float(Float::raw(0x1e8)).bits;
        Member(IntRect, y, frame + 0x184) = Float(Float::raw(0x148)).bits;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x170)->x = n12 + 20;
        Member(IntRect, y, frame + 0x174) = fptosi2;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x18)).bits;
        int n15 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0x170, frame + 0x180, n15, n15, n15, a3);
    }

    // void DrawNameTemplete(int, int, int, int): the letters' table drawn.
    DC_FUNCTION(0x2390a0, "DrawNameTemplete__Fiiii", void, DrawNameTemplete, (int a0, int a1, int a2, int a3))
    {
        Frame<0x210> frame;
        World &w = world();
        int table, lastCursor, n, lang, i, i2, i3, i4, i5, i6;
        int n2, n3, n4, n5, n6, n7, i7, i8, i9, n8;
        int columnW, n9, n10, n11, n12, i10, i11, columnW2, n13, n14;
        int n15, i12, i13, i14, i15, n16, n17, n18, i16, i17;
        int n19, n20, n21, n22, n23, n24, n25, i18, i19, n26;
        int n27, n28;
        Quad quad, quad2;
        Float f, f2;
        table = w.nameSelect.table;
        lastCursor = w.nameSelect.lastCursor;
        *Pointer<uint64_t>(frame + 0x208) = *Pointer<uint64_t>(0x2a2200);
        Pointer<IntRect>(frame + 0x150)->x = 0;
        Member(IntRect, y, frame + 0x154) = 0;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x200)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x100)).bits;
        Pointer<IntRect>(frame + 0x140)->x = a0;
        Member(IntRect, y, frame + 0x144) = a1;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x200)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x100)).bits;
        n = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0x140, frame + 0x150, n, n, n, a3);
        lang = w.nameSelect.lang;
        if (lang > 0)
            lang = 1;
        i = 0x295a10;
        i2 = frame + 0xc0;
        i3 = 2;
        do
        {
            quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        i4 = 0x295a40;
        i5 = frame + 0xf0;
        i6 = 2;
        do
        {
            quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        f2 = asFloat(*Pointer<uint32_t>(i4 + 8));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        *Pointer<uint32_t>(i5 + 8) = f2.bits;
        n2 = 24;
        if (w.nameSelect.state == 6)
        {
            n3 = lang * 22;
            n4 = lastCursor << 1;
            n5 = a0 + int16_t(Pointer<DrawNameTempleteFrame>(n4 + n3 + (frame + 0))->columnX[0]);
            n6 = lastCursor / 6;
            n7 = n6 * 9;
            i7 = a1 + 6 + n7 * 3;
            i8 = 0;
            if (lastCursor < 6)
            {
                i9 = 0;
                n8 = 328;
            }
            else
            {
                i9 = 6;
                n8 = 352;
            }
            while (turn(i9 < lastCursor))
            {
                i8 += int16_t(Pointer<DrawNameTempleteFrame>(n3 + (frame + 0))->columnW[i9]);
                i9++;
            }
            if (lastCursor == 5)
            {
                i7 += 4;
                n2 = 40;
            }
            columnW = int16_t(Pointer<DrawNameTempleteFrame>(n4 + n3 + (frame + 0))->columnW[0]);
            Pointer<IntRect>(frame + 0x170)->x = i8;
            Member(IntRect, y, frame + 0x174) = n8;
            Member(IntRect, w, frame + 0x178) = columnW;
            Member(IntRect, h, frame + 0x17c) = n2;
            Pointer<IntRect>(frame + 0x160)->x = n5;
            Member(IntRect, y, frame + 0x164) = i7;
            Member(IntRect, w, frame + 0x168) = columnW;
            Member(IntRect, h, frame + 0x16c) = n2;
            n9 = a2 & 255;
            DrawMenu2DSprite2(w.nameTexture0, frame + 0x160, frame + 0x170, n9, n9, n9, a3);
        }
        n10 = lang * 22;
        Member(DrawNameTempleteFrame, tableOffset, frame + 0xb0) = table << 1;
        n11 = a0 + int16_t(Pointer<DrawNameTempleteFrame>(Member(DrawNameTempleteFrame, tableOffset, frame + 0xb0) + n10 + (frame + 0))->columnX[0]);
        n12 = a1 + 6;
        i10 = 0;
        i11 = 0;
        while (turn(i10 < table))
        {
            i11 += int16_t(Pointer<DrawNameTempleteFrame>(n10 + (frame + 0))->columnW[i10]);
            i10++;
        }
        columnW2 = int16_t(Pointer<DrawNameTempleteFrame>(Member(DrawNameTempleteFrame, tableOffset, frame + 0xb0) + n10 + (frame + 0))->columnW[0]);
        Pointer<IntRect>(frame + 0x190)->x = i11;
        Member(IntRect, y, frame + 0x194) = Float(Float::raw(0x148)).bits;
        Member(IntRect, w, frame + 0x198) = columnW2;
        Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x180)->x = n11;
        Member(IntRect, y, frame + 0x184) = n12;
        Member(IntRect, w, frame + 0x188) = columnW2;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x18)).bits;
        n13 = a2 & 255;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0x180, frame + 0x190, n13, n13, n13, a3);
        n14 = a0 + 56;
        n15 = a1 + 84;
        i12 = n15;
        if (!table)
            Member(DrawNameTempleteFrame, texture, frame + 0xa0) = w.nameTexture2;
        if (table == 1)
            Member(DrawNameTempleteFrame, texture, frame + 0xa0) = w.nameTexture1;
        if (table == 3)
        {
            i13 = n14;
            i14 = 0;
            for (;;)
            {
                if (i14 >= int16_t(Member(DrawNameTempleteFrame, counts[3], frame + 0x20e)))
                    return;
                loopTurned();
                i15 = i14 + 2;
                if (i14 >= 12 && i14 < 15)
                    i15++;
                if (i14 >= 15 && i14 < 20)
                    i15 += 2;
                if (i14 >= 20)
                    i15 = i14 + 23;
                n16 = i15 % 10;
                n17 = i15 / 10;
                Pointer<IntRect>(frame + 0x1f0)->x = n16 * 22;
                Member(IntRect, y, frame + 0x1f4) = n17 * 22 + 110;
                Member(IntRect, w, frame + 0x1f8) = Float(Float::raw(0x16)).bits;
                Member(IntRect, h, frame + 0x1fc) = Float(Float::raw(0x17)).bits;
                Pointer<IntRect>(frame + 0x1e0)->x = i13;
                Member(IntRect, y, frame + 0x1e4) = i12;
                Member(IntRect, w, frame + 0x1e8) = Float(Float::raw(0x16)).bits;
                Member(IntRect, h, frame + 0x1ec) = Float(Float::raw(0x16)).bits;
                n18 = a2 & 255;
                DrawMenu2DSprite2(w.nameTexture3, frame + 0x1e0, frame + 0x1f0, n18, n18, n18, a3);
                i13 += 38;
                if (i14 % 10 == 9)
                {
                    i13 -= 380;
                    i12 += 26;
                }
                i14++;
            }
        }
        if (table == 2)
        {
            i16 = n14 - 14;
            i17 = 0;
            for (;;)
            {
                if (i17 >= int16_t(Member(DrawNameTempleteFrame, counts[2], frame + 0x20c)))
                    return;
                loopTurned();
                n19 = i17 % 10;
                n20 = n19 * 22;
                n21 = i17 / 10;
                n22 = n21 * 22;
                if (i17 >= 52)
                {
                    n23 = i17 - 52;
                    n20 = n23 * 22;
                    n22 = 176;
                }
                Pointer<IntRect>(frame + 0x130)->x = n20;
                Member(IntRect, y, frame + 0x134) = n22;
                Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x16)).bits;
                Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x17)).bits;
                Pointer<IntRect>(frame + 0x1c0)->x = i16 + 1;
                Member(IntRect, y, frame + 0x1c4) = i12 + 1;
                Member(IntRect, w, frame + 0x1c8) = Float(Float::raw(0x16)).bits;
                Member(IntRect, h, frame + 0x1cc) = Float(Float::raw(0x16)).bits;
                DrawMenu2DSprite2(w.nameTexture3, frame + 0x1c0, frame + 0x130, 0, 0, 0, (a3 * 80) >> 7);
                Pointer<IntRect>(frame + 0x1d0)->x = i16;
                Member(IntRect, y, frame + 0x1d4) = i12;
                Member(IntRect, w, frame + 0x1d8) = Float(Float::raw(0x16)).bits;
                Member(IntRect, h, frame + 0x1dc) = Float(Float::raw(0x16)).bits;
                n24 = a2 & 255;
                DrawMenu2DSprite2(w.nameTexture3, frame + 0x1d0, frame + 0x130, n24, n24, n24, a3);
                i16 += 34;
                if (i17 < 26)
                {
                    if (i17 % 13 == 12)
                    {
                        i12 += 26;
                        i16 -= 442;
                    }
                    if (i17 == 25)
                        i16 = n14 - 14;
                }
                else if (i17 < 52)
                {
                    n25 = i17 - 26;
                    if (n25 % 13 == 12)
                    {
                        i16 -= 442;
                        i12 += 30;
                    }
                    if (n25 == 25)
                        i16 = n14 - 14;
                }
                i17++;
            }
        }
        if (table != 1 && table)
            return;
        i18 = n14 - 8;
        i19 = 0;
        for (;;)
        {
            if (i19 >= int16_t(Pointer<DrawNameTempleteFrame>(Member(DrawNameTempleteFrame, tableOffset, frame + 0xb0) + (frame + 0))->counts[0]))
                return;
            loopTurned();
            n26 = i19 % 10;
            n27 = i19 / 10;
            Pointer<IntRect>(frame + 0x120)->x = n26 * 22;
            Member(IntRect, y, frame + 0x124) = n27 * 22;
            Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x16)).bits;
            Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x17)).bits;
            Pointer<IntRect>(frame + 0x1a0)->x = i18 + 1;
            Member(IntRect, y, frame + 0x1a4) = i12 + 1;
            Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x16)).bits;
            Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0x16)).bits;
            DrawMenu2DSprite2(Member(DrawNameTempleteFrame, texture, frame + 0xa0), frame + 0x1a0, frame + 0x120, 0, 0, 0, (a3 * 80) >> 7);
            Pointer<IntRect>(frame + 0x1b0)->x = i18;
            Member(IntRect, y, frame + 0x1b4) = i12;
            Member(IntRect, w, frame + 0x1b8) = Float(Float::raw(0x16)).bits;
            Member(IntRect, h, frame + 0x1bc) = Float(Float::raw(0x16)).bits;
            n28 = a2 & 255;
            DrawMenu2DSprite2(Member(DrawNameTempleteFrame, texture, frame + 0xa0), frame + 0x1b0, frame + 0x120, n28, n28, n28, a3);
            if (i19 < 35 && i19 != 29)
            {
                i18 += 38;
                if (i19 % 5 == 4)
                {
                    i18 -= 190;
                    i12 += 26;
                }
            }
            else if (i19 >= 80)
                i12 += 26;
            else
            {
                if (i19 != 54)
                {
                    if (i19 == 45 || i19 == 42 || i19 == 37)
                    {
                        i18 -= 152;
                        i12 += 26;
                        goto L1;
                    }
                    if (i19 == 49)
                    {
                        i18 -= 114;
                        i12 += 26;
                        goto L1;
                    }
                    if (i19 == 44 || i19 == 43 || i19 == 36 || i19 == 35)
                    {
                        i18 += 76;
                        goto L1;
                    }
                    if (i19 == 29)
                    {
                        i18 = n14 + 202;
                        i12 = n15;
                        goto L1;
                    }
                }
                else
                {
                    i12 = n15;
                    if (!table)
                        i19 = 80;
                    if (table == 1)
                        i19 = 79;
                }
                i18 += 38;
            }
        L1:
            i19++;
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
            int text = int16_t(Pointer<SaveCharaName>(w.nameEnterName)->text[i5]);
            if (!text || text == 230)
                i4++;
        }
        if (i4 >= 10)
            return 2;
        for (int i6 = 0; turn(i6 < 2); i6++)
        {
            if (!NameCompare(w.nameEnterName, i6 * 20 + (frame + 0) + 32))
                return 0;
        }
        int i7 = w.nameSelect.chara - 1;
        for (;;)
        {
            if (i7 < 0)
                return 1;
            loopTurned();
            int charaName = CSaveData_GetCharaName(w.saveDataPtr, i7);
            if (!NameCompare(w.nameEnterName, charaName))
                return 0;
            i7--;
        }
    }

    // void NameEnterDraw(): the name entry drawn: its frame, table, name, cursor.
    DC_FUNCTION(0x239ba0, "NameEnterDraw__Fv", void, NameEnterDraw, ())
    {
        Frame<0x190> frame;
        World &w = world();
        Float f = 0, f2 = 0, scale, scale2, cursorX89, x, y, f3, f4, f5;
        Float f6;
        int i, i2, i3, textureBlock, packFile2, packFile22, n, last, lang, chara;
        int n2, n3, frames, texture2, n4, focus, n5, last2, n6, cursorX10;
        int cursor, table, n7, n8, n9, n10, cursor2, n11, row, state;
        int fptosi2, n12, focus2, n13, n14, n15, focus3, state2, frames2, n16;
        int frames3, n17;
        Quad quad;
        Pointer<ReadBGRequest> readBGFile;
        Pointer<NameEnterDrawFrame> nameEnterDrawFrame;
        Member(FloatSaves, f21, frame + 0x4) = f.bits;
        Pointer<FloatSaves>(frame + 0)->f20 = f2.bits;
        setbilinear(0);
        if (w.nameSelect.chara)
            AllFadeForMenu(128);
        if (!w.nameSelect.drawn)
        {
            ReadBG();
            if (!ReadBGSync())
            {
                i = 0x295aa0;
                i2 = frame + 0x60;
                i3 = 2;
                do
                {
                    quad = *Pointer<Quad>(i);
                    i += 16;
                    i3--;
                    *Pointer<Quad>(i2) = quad;
                    i2 += 16;
                } while (turn(i3 > 0));
                *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
                textureBlock = w.nameSelect.textureBlock;
                Member(TextureFileEntry, slot, frame + 0x64) = textureBlock;
                Member(TextureFileEntry, slot, frame + 0x70) = textureBlock;
                readBGFile = Pointer<ReadBGRequest>(GetReadBGFile(0));
                Pointer<TextureFileEntry>(frame + 0x6c)->name = GetPackFile2(readBGFile->data, 0x29f610, 0);
                CTextureManager_DeleteTextureBlock(0x1c75870, w.nameSelect.textureBlock);
                CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x60);
                w.nameTexture0 = CTextureManager_GetTexture2(0x1c75870, 0x29f620, -1);
                w.nameTexture1 = CTextureManager_GetTexture2(0x1c75870, 2750000, -1);
                w.nameTexture2 = CTextureManager_GetTexture2(0x1c75870, 0x29f638, -1);
                w.nameTexture3 = CTextureManager_GetTexture2(0x1c75870, 0x29f640, -1);
                w.nameEnterChara = CTextureManager_GetTexture2(0x1c75870, 0x29f650, -1);
                w.nameSelect.drawn = 1;
                packFile2 = GetPackFile2(readBGFile->data, 0x29f660, 0);
                packFile22 = GetPackFile2(readBGFile->data, 0x29f670, 0);
                InitMenuMesSet(3, packFile2);
                ClsMes_SetBuff(0x1da2350, packFile22);
                n = frame + 0x180;
                scale = asFloat(nameEnterDrawInit().scale);
                last = int16_t(nameEnterDrawInit().last);
                *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x295ac8);
                *Pointer<uint32_t>(n + 8) = scale.bits;
                *Pointer<uint16_t>(n + 12) = last;
                nameEnterDrawFrame = Pointer<NameEnterDrawFrame>((w.nameSelect.lang << 1) + (frame + 0));
                commonMenuMes2().cellW = int8_t(nameEnterDrawFrame->cellSizes[0].x);
                commonMenuMes2().cellH = int8_t(nameEnterDrawFrame->cellSizes[0].y);
                commonMenuMes2().fitToText = 0;
                commonMenuMes3().fitToText = 0;
                atoraNameMes().textVars[0] = w.nameSelect.chara + 60;
                ClsMes_MakeMesWin(0x1da52d0, 30);
            }
            if (!w.nameSelect.chara)
                return;
        }
        lang = w.nameSelect.lang;
        MenuTextureReload(w.nameSelect.textureBlock);
        chara = w.nameSelect.chara;
        n2 = 128;
        n3 = 128;
        if (w.nameSelect.state == 1)
        {
            frames = w.nameSelect.frames;
            n2 = frames * 5;
            if (n2 >= 129)
            {
                n2 = 128;
                w.nameSelect.state = 0;
            }
        }
        if (w.nameSelect.focus >= 6)
            n3 = 56;
        texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29f680, -1);
        if ((chara || !w.nameSelect.drawn) && texture2)
            FrameImageDraw(128, 128);
        if (!w.nameSelect.drawn)
            return;
        MenuTextureReload(w.nameSelect.textureBlock);
        Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0x1c0)).bits;
        Member(IntRect, y, frame + 0xf4) = Float(Float::raw(0x100)).bits;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x3c)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x28)).bits;
        Pointer<IntRect>(frame + 0xe0)->x = Float(Float::raw(0x30)).bits;
        Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0x21)).bits;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x3c)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x27)).bits;
        DrawMenu2DSprite(w.nameTexture0, frame + 0xe0, frame + 0xf0, n2);
        Pointer<IntRect>(frame + 0x110)->x = Float(Float::raw(0xc0)).bits;
        Member(IntRect, y, frame + 0x114) = Float(Float::raw(0x178)).bits;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0xae)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0x100)->x = Float(Float::raw(0x6e)).bits;
        Member(IntRect, y, frame + 0x104) = Float(Float::raw(0x24)).bits;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0xae)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x1f)).bits;
        DrawMenu2DSprite(w.nameTexture0, frame + 0x100, frame + 0x110, n2);
        n4 = n3;
        if (w.nameSelect.focus >= 6)
            n4 = 128;
        DrawCharaNameUp(62, 54, n4, n2);
        DrawNameTemplete(66, 158, n3, n2);
        focus = w.nameSelect.focus;
        if (focus != 4)
        {
            if (focus == 5)
            {
                if (lang != 1 && !lang)
                {
                    n5 = frame + 0x90;
                    scale2 = asFloat(nameEnterDrawInit2().scale);
                    last2 = int16_t(nameEnterDrawInit2().last);
                    *Pointer<Quad>(n5) = *Pointer<Quad>(0x295ae0);
                    *Pointer<uint32_t>(n5 + 16) = scale2.bits;
                    Member(NameEnterDrawFrame, keyTable[10], uint32_t(n5 + 20)) = last2;
                    f2 = Float(int16_t(Pointer<NameEnterDrawFrame>(frame + 0)->keyTable[w.nameSelect.cursor]));
                }
                else
                {
                    n6 = frame + 0xb0;
                    cursorX89 = asFloat(nameCursorXs().cursorX89);
                    cursorX10 = int16_t(nameCursorXs().cursorX10);
                    *Pointer<Quad>(n6) = *Pointer<Quad>(0x295b00);
                    *Pointer<uint32_t>(n6 + 16) = cursorX89.bits;
                    Member(NameEnterDrawFrame, cursorXs[10], uint32_t(n6 + 20)) = cursorX10;
                    f2 = Float(int16_t(Pointer<NameEnterDrawFrame>(frame + 0)->cursorXs[w.nameSelect.cursor]));
                }
                cursor = w.nameSelect.cursor;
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
            table = w.nameSelect.table;
            n7 = int16_t(*Pointer<uint16_t>((table << 1) + 0x2a21f0));
            n8 = table << 2;
            n9 = int16_t(*Pointer<uint16_t>(n8 + 0x2959b0));
            n10 = int16_t(*Pointer<uint16_t>(n8 + 0x2959b2));
            cursor2 = w.nameSelect.cursor;
            n11 = cursor2 % n7;
            f2 = Float(n9 * n11 + 98);
            f = Float(n10 * (cursor2 / n7) + 238);
            if (table < 2)
            {
                f2 -= 8.0f;
                if (n11 >= 5)
                    f2 += 20.0f;
                row = w.nameSelect.row;
                if (row > 0)
                {
                    f2 = Float(n9 * n7 + 110);
                    f = Float(n10 * (row - 1) + 238);
                }
            }
            if (table == 2)
                f2 -= 14.0f;
        }
        if (focus < 6)
        {
            if (abs(fptosi(f2 - asFloat(w.nameSelect.x))) < 324)
            {
                x = asFloat(w.nameSelect.x);
                w.nameSelect.x = (x + (f2 - x) / 4.0f).bits;
                y = asFloat(w.nameSelect.y);
                w.nameSelect.y = (y + (f - y) / 4.0f).bits;
            }
            else
                w.nameSelect.x = f2.bits;
        }
        state = w.nameSelect.state;
        if (state != 2 && state != 1)
        {
            if (w.nameSelect.focus == 4 && 234.0f <= asFloat(w.nameSelect.y))
            {
                fptosi2 = fptosi(16.0f + f2);
                DrawNameRegiWaku(fptosi2, fptosi(f - 6.0f), 28, n3, n2);
            }
            f3 = 5.0f * cosf(asFloat(*Pointer<uint32_t>(0x2a19b4)) * Float(w.nameSelect.blink));
            f4 = asFloat(w.nameSelect.x) + f3;
            f5 = 3.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a19b8)) * Float(w.nameSelect.blink));
            f6 = asFloat(w.nameSelect.y) + f5;
            if (w.nameSelect.focus < 8)
            {
                Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x1c0)).bits;
                Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x128)).bits;
                Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x20)).bits;
                Pointer<IntRect>(frame + 0x120)->x = fptosi(2.0f + f4);
                Member(IntRect, y, frame + 0x124) = fptosi(2.0f + f6);
                Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x20)).bits;
                DrawMenu2DSprite2(w.nameTexture0, frame + 0x120, frame + 0xd0, 0, 0, 0, (n2 * 80) >> 7);
                Pointer<IntRect>(frame + 0x130)->x = fptosi(f4);
                Member(IntRect, y, frame + 0x134) = fptosi(f6);
                Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x20)).bits;
                n12 = n3 & 255;
                DrawMenu2DSprite2(w.nameTexture0, frame + 0x130, frame + 0xd0, n12, n12, n12, n2);
            }
        }
        w.nameSelect.blink++;
        if (w.nameSelect.blink >= 0x7a121)
            w.nameSelect.blink = 0;
        commonMenuMes3().x = 438;
        commonMenuMes3().y = 88;
        Pointer<IntRect>(frame + 0x150)->x = 0;
        Member(IntRect, y, frame + 0x154) = Float(Float::raw(0x178)).bits;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0xc0)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x61)).bits;
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x1a3)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x46)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0xb8)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x51)).bits;
        DrawMenu2DSprite2(w.nameTexture0, frame + 0x140, frame + 0x150, 100, 100, 100, n2);
        focus2 = w.nameSelect.focus;
        if (focus2 >= 6)
        {
            n13 = 174;
            n14 = 170;
            n15 = 300;
            if (focus2 != 8)
            {
                if (focus2 == 7)
                {
                    n13 = 216;
                    n14 = 184;
                    n15 = 218;
                }
            }
            else
            {
                n13 = 186;
                n14 = 184;
                n15 = 278;
            }
            Pointer<IntRect>(frame + 0x170)->x = 0;
            Member(IntRect, y, frame + 0x174) = Float(Float::raw(0x178)).bits;
            Member(IntRect, w, frame + 0x178) = Float(Float::raw(0xc0)).bits;
            Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x61)).bits;
            Pointer<IntRect>(frame + 0x160)->x = n13;
            Member(IntRect, y, frame + 0x164) = n14;
            Member(IntRect, w, frame + 0x168) = n15;
            Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x60)).bits;
            DrawMenu2DSprite2(w.nameTexture0, frame + 0x160, frame + 0x170, 100, 100, 100, n2);
            commonMenuMes2().x = n13 + 16;
            commonMenuMes2().y = n14 + 14;
        }
        MenuTextureReload(commonMenuMes2().fontTexture);
        commonMenuMes3().alpha = n2;
        ClsMes_Step(0x1da3b10);
        ClsMes_DrawMesWin(0x1da3b10);
        focus3 = w.nameSelect.focus;
        if (focus3 == 8 || focus3 == 7 || focus3 == 6)
        {
            commonMenuMes2().alpha = n2;
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
        }
        setbilinear(0);
        state2 = w.nameSelect.state;
        if (state2 != 2)
        {
            if (state2 != 3)
            {
                if (state2 != 1)
                    goto L1;
                frames2 = w.nameSelect.frames;
                n16 = 128 - frames2 * 6;
                if (n16 < 0)
                    n16 = 0;
                if (!w.nameSelect.chara)
                    goto L1;
                FrameImageDraw(128, n16);
                goto L1;
            }
            ExitNameEnterFunc();
        }
        frames3 = w.nameSelect.frames;
        n17 = frames3 * 3;
        if (n17 >= 129)
            n17 = 128;
        AllFadeForMenu(n17);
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
        int lang, chara, state, cursor, row, length, n, n2, focus, n3;
        int row2, row3, n4, n5, i, table, cursor2, cursor3, n6, cursor4;
        int n7, cursor5, cursor6, cursor7, cursor8, cursor9, cursor10, cursor11, cursor12, cursor13;
        int n8, table2, i2, name, i3, text, i4, i5, length2, length3;
        int length4, i6, i7, length5, i8, cursor14, length6, n9, row4, n10;
        int n11, i9, n12, length7, n13, n14, text2, n15, n16, text3;
        int n17, length8, length9, n18, length10, length11, n19, text4, table3, cursor15;
        int i10, i11, cursor16, n20, i12, row5, n21;
        Float word08, scale;
        uint64_t pair;
        Pointer<SaveCharaName> saveCharaName, saveCharaName2, saveCharaName3, saveCharaName4, saveCharaName5, saveCharaName6, saveCharaName7, saveCharaName8;
        if (!w.nameSelect.drawn)
            return 0;
        lang = w.nameSelect.lang;
        chara = w.nameSelect.chara;
        state = w.nameSelect.state;
        if (state != 6)
        {
            if (state == 2)
            {
                if (w.nameSelect.frames < 84)
                    return 0;
                CGamePad_AutoRepeatOff(0x1cbc540);
                CGamePad_MenuModeOff(0x1cbc540);
                w.nameSelect.state = 3;
                return 1;
            }
        }
        else if (w.nameSelect.frames >= 9)
            w.nameSelect.state = 0;
        cursor = w.nameSelect.cursor;
        row = w.nameSelect.row;
        length = w.nameSelect.length;
        n = -1;
        n2 = -1;
        focus = w.nameSelect.focus;
        if (focus != 5)
        {
            if (focus != 4)
            {
                if (focus != 8 && focus != 7)
                {
                    if (focus == 6)
                    {
                        n2 = chara + 100;
                        if (CGamePad_Down(0x1cbc540, 64) || CGamePad_Down(0x1cbc540, 32))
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
                    if (CGamePad_Down(0x1cbc540, 64))
                    {
                        w.nameSelect.state = 0;
                        n = 50;
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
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
                    n3 = -1;
                    if (CGamePad_Down(0x1cbc540, 4096))
                    {
                        row2 = w.nameSelect.row;
                        if (row2 == 1)
                        {
                            w.nameSelect.row = 0;
                            w.nameSelect.focus = 5;
                            w.nameSelect.cursor = 5;
                        }
                        else
                            w.nameSelect.row = row2 - 1;
                    }
                    else if (CGamePad_Down(0x1cbc540, 16384))
                    {
                        row3 = w.nameSelect.row;
                        if (row3 < 6)
                            w.nameSelect.row = row3 + 1;
                    }
                    else if (CGamePad_Down(0x1cbc540, 32768))
                        n3 = 1;
                    else if (CGamePad_Down(0x1cbc540, 8192))
                        n3 = 0;
                    if (n3 != -1)
                    {
                        n4 = w.nameSelect.row - 1;
                        w.nameSelect.cursor = n4 * 10 + n3 * 9;
                        w.nameSelect.row = 0;
                    }
                }
                else
                {
                    n5 = int16_t(*Pointer<uint16_t>((w.nameSelect.table << 1) + 0x2a21f0));
                    if (CGamePad_Down(0x1cbc540, 16384))
                    {
                        i = 5;
                        table = w.nameSelect.table;
                        if (table != 2)
                        {
                            if (table != 3)
                                goto L1;
                            i = 3;
                        }
                        i--;
                    L1:
                        if (w.nameSelect.cursor / n5 < i)
                            w.nameSelect.cursor += n5;
                    }
                    else if (CGamePad_Down(0x1cbc540, 32768))
                    {
                        cursor2 = w.nameSelect.cursor;
                        if (cursor2 % n5)
                            w.nameSelect.cursor--;
                        else if (w.nameSelect.table >= 2)
                            w.nameSelect.cursor += n5 - 1;
                        else
                            w.nameSelect.row = cursor2 / n5 + 1;
                    }
                    else if (CGamePad_Down(0x1cbc540, 8192))
                    {
                        cursor3 = w.nameSelect.cursor;
                        if (n5 - 1 != cursor3 % n5)
                            w.nameSelect.cursor++;
                        else if (w.nameSelect.table >= 2)
                            w.nameSelect.cursor -= n5 - 1;
                        else
                            w.nameSelect.row = cursor3 / n5 + 1;
                    }
                    else if (CGamePad_Down(0x1cbc540, 4096))
                    {
                        n6 = w.nameSelect.cursor / n5;
                        if (n6 > 0)
                            w.nameSelect.cursor -= n5;
                        else if (n6 <= 0)
                        {
                            w.nameSelect.focus = 5;
                            cursor4 = w.nameSelect.cursor;
                            if (cursor4 < 4)
                                w.nameSelect.cursor = cursor4 + 6;
                            else if (cursor4 >= 4 && cursor4 < 7)
                                w.nameSelect.cursor = 10;
                            else
                                w.nameSelect.cursor = 5;
                        }
                    }
                }
                if (CGamePad_Down(0x1cbc540, 64))
                    n = 100;
                else if (CGamePad_Down(0x1cbc540, 32))
                    n = 250;
            }
        }
        else
        {
            n7 = frame + 0xb0;
            word08 = asFloat(nameEnterKeyInit().word08);
            *Pointer<uint64_t>(n7) = *Pointer<uint64_t>(0x295b18);
            *Pointer<uint32_t>(n7 + 8) = word08.bits;
            if (CGamePad_Down(0x1cbc540, 4096))
            {
                if (lang != 1 && !lang)
                {
                    cursor5 = w.nameSelect.cursor;
                    if (cursor5 >= 6)
                    {
                        if (cursor5 < 8)
                            w.nameSelect.cursor = 0;
                        else if (cursor5 < 10)
                            w.nameSelect.cursor = 1;
                        else if (cursor5 == 10)
                            w.nameSelect.cursor = 2;
                    }
                }
                else
                {
                    cursor6 = w.nameSelect.cursor;
                    if (cursor6 >= 6)
                    {
                        if (cursor6 < 10)
                            w.nameSelect.cursor = 2;
                        else if (cursor6 < 11)
                            w.nameSelect.cursor = 3;
                        else if (cursor6 == 10)
                            w.nameSelect.cursor = 4;
                    }
                }
            }
            else if (CGamePad_Down(0x1cbc540, 16384))
            {
                cursor7 = w.nameSelect.cursor;
                if (cursor7 >= 6)
                {
                    w.nameSelect.focus = 4;
                    cursor8 = w.nameSelect.cursor;
                    if (cursor8 != 10)
                    {
                        if (cursor8 != 9)
                        {
                            if (cursor8 != 8)
                            {
                                if (cursor8 == 7 || cursor8 == 6)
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
                else if (cursor7 < 6)
                {
                    if (lang != 1 && !lang)
                    {
                        if (cursor7 != 5)
                        {
                            if (cursor7 != 1)
                            {
                                if (cursor7)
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
                    else if (cursor7 != 5)
                    {
                        if (cursor7 != 3)
                        {
                            if (cursor7 != 2)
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
            if (CGamePad_Down(0x1cbc540, 32768))
            {
                if (lang != 1 && !lang)
                {
                    cursor9 = w.nameSelect.cursor;
                    if (cursor9 != 5)
                    {
                        if (cursor9 != 6 && cursor9)
                            w.nameSelect.cursor = cursor9 - 1;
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
                    cursor10 = w.nameSelect.cursor;
                    if (cursor10 != 5)
                    {
                        if (cursor10 != 6 && cursor10 != 2)
                            w.nameSelect.cursor = cursor10 - 1;
                        else
                            w.nameSelect.cursor = 5;
                    }
                    else if (w.nameEnterKana)
                        w.nameSelect.cursor = 4;
                    else
                        w.nameSelect.cursor = 10;
                }
            }
            else if (CGamePad_Down(0x1cbc540, 8192))
            {
                if (lang != 1 && !lang)
                {
                    cursor11 = w.nameSelect.cursor;
                    if (cursor11 != 10)
                    {
                        if (cursor11 != 5)
                            w.nameSelect.cursor = cursor11 + 1;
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
                    cursor12 = w.nameSelect.cursor;
                    if (cursor12 != 10)
                    {
                        if (cursor12 != 5)
                            w.nameSelect.cursor = cursor12 + 1;
                        else if (!w.nameEnterKana)
                            w.nameSelect.cursor = 2;
                        else
                            w.nameSelect.cursor = 6;
                    }
                    else
                        w.nameSelect.cursor = 5;
                }
            }
            if (CGamePad_Down(0x1cbc540, 32))
                n = 250;
            else if (CGamePad_Down(0x1cbc540, 64))
            {
                w.nameSelect.lastCursor = w.nameSelect.cursor;
                cursor13 = w.nameSelect.cursor;
                if (cursor13 < 4)
                {
                    if (w.nameSelect.table != cursor13)
                        w.nameSelect.table = w.nameSelect.cursor;
                }
                else
                {
                    w.nameSelect.state = 6;
                    w.nameSelect.frames = 0;
                    n8 = frame + 0x90;
                    pair = nameEnterSelInit().pair;
                    scale = asFloat(nameEnterSelInit().scale);
                    *Pointer<Quad>(n8) = *Pointer<Quad>(0x295b30);
                    *Pointer<uint64_t>(n8 + 16) = pair;
                    *Pointer<uint32_t>(n8 + 24) = scale.bits;
                    n = *Pointer<uint32_t>((w.nameSelect.cursor << 2) + (frame + 0) + 128);
                }
            }
        }
        if (CGamePad_Down(0x1cbc540, 2048) && w.nameSelect.focus < 6)
            n = 49;
        CGamePad_Down(0x1cbc540, 16);
        if (CGamePad_Down(0x1cbc540, 4))
            n = 500;
        if (CGamePad_Down(0x1cbc540, 8))
            n = 600;
        if (w.nameSelect.focus < 6)
        {
            if (CGamePad_Down(0x1cbc540, 2))
                n = 400;
            if (CGamePad_Down(0x1cbc540, 1))
                n = 450;
        }
        table2 = w.nameSelect.table;
        if (n == 50)
        {
            for (i2 = 0; turn(i2 < 10); i2++)
                printf(int(0x29f6b0), chara, i2, int(int16_t(Pointer<SaveCharaName>(w.nameEnterName)->text[i2])));
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
            w.nameSelect.focus = 4;
            w.nameSelect.state = 2;
            w.nameSelect.frames = 0;
        }
        else if (n == 49)
        {
            name = CheckName();
            if (name != 2)
            {
                if (name)
                {
                    if (name == 1)
                    {
                        w.nameSelect.focus = 7;
                        for (i3 = 10; turn(i3 > 0); i3--)
                        {
                            text = int16_t(Pointer<SaveCharaName>(w.nameEnterName)->text[i3 - 1]);
                            if (text && text != 230)
                                break;
                        }
                        for (i4 = 0; turn(i4 < i3); i4++)
                        {
                            saveCharaName = Pointer<SaveCharaName>(w.nameEnterName + (i4 << 1));
                            if (!saveCharaName->text[0])
                                saveCharaName->text[0] = 230;
                        }
                        while (turn(i3 < 32))
                        {
                            Pointer<SaveCharaName>(w.nameEnterName)->text[i3] = 0;
                            i3++;
                        }
                    }
                }
                else
                {
                    for (i5 = 0; turn(i5 < 10); i5++)
                        Pointer<SaveCharaName>(w.nameEnterName)->text[i5] = 0;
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
            length2 = w.nameSelect.length;
            if (length2 < 10)
                w.nameSelect.length = length2 + 1;
        }
        else if (n == 500)
        {
            length3 = w.nameSelect.length;
            if (length3 > 0)
            {
                if (length3 >= 10)
                    w.nameSelect.length = length3 - 1;
                w.nameSelect.length--;
            }
        }
        else if (n == 450)
        {
            if (lang != 1 && !lang)
            {
                if (table2 > 0)
                    w.nameSelect.table = table2 - 1;
                else
                    w.nameSelect.table = 3;
            }
            else if (table2 >= 3)
                w.nameSelect.table--;
            else
                w.nameSelect.table = 3;
        }
        else if (n == 400)
        {
            if (lang != 1 && !lang)
            {
                if (table2 < 3)
                    w.nameSelect.table = table2 + 1;
                else
                    w.nameSelect.table = 0;
            }
            else if (table2 < 3)
                w.nameSelect.table++;
            else
                w.nameSelect.table = 2;
        }
        else if (n == 300)
        {
            length4 = w.nameSelect.length;
            for (i6 = 9; turn(i6 >= length4); i6--)
            {
                saveCharaName2 = Pointer<SaveCharaName>(w.nameEnterName + (i6 << 1));
                saveCharaName2->text[1] = saveCharaName2->text[0];
            }
            Pointer<SaveCharaName>(w.nameEnterName)->text[i6 + 1] = 230;
            for (i7 = 10; turn(i7 < 32); i7++)
                Pointer<SaveCharaName>(w.nameEnterName)->text[i7] = 230;
        }
        else if (n == 250)
        {
            length5 = w.nameSelect.length;
            if (length5 >= 10)
            {
                w.nameSelect.length = length5 - 1;
                Pointer<SaveCharaName>(w.nameEnterName)->text[w.nameSelect.length] = 230;
            }
            else if (length5 > 0)
            {
                Pointer<SaveCharaName>(w.nameEnterName)->text[length5] = 230;
                w.nameSelect.length--;
            }
            else
                Pointer<SaveCharaName>(w.nameEnterName)->text[0] = 230;
        }
        else if (n == 200)
        {
            for (i8 = w.nameSelect.length + 1; turn(i8 < 12); i8++)
            {
                saveCharaName3 = Pointer<SaveCharaName>(w.nameEnterName + (i8 << 1));
                Element(SaveCharaName, text, uint32_t(saveCharaName3.address - 2)) = saveCharaName3->text[0];
            }
        }
        else if (n != 900)
        {
            if (n == 100)
            {
                cursor14 = w.nameSelect.cursor;
                length6 = w.nameSelect.length;
                if (table2 != 3)
                {
                    if (table2 != 2)
                    {
                        if (!table2 || table2 == 1)
                        {
                            n9 = 1;
                            if (table2 == 1)
                                n9 = 82;
                            row4 = w.nameSelect.row;
                            if (!row4)
                            {
                                n10 = cursor14 % 10;
                                if (n10 < 5)
                                {
                                    n11 = cursor14 / 10;
                                    i9 = n10 + n11 * 5;
                                }
                                else
                                {
                                    n12 = cursor14 / 10;
                                    i9 = n10 + 25 + n12 * 5;
                                }
                                if (i9 >= 36)
                                {
                                    if (i9 >= 40 && i9 < 46)
                                        i9 -= 2;
                                    else if (i9 >= 50 && i9 < 54)
                                        i9 -= 4;
                                    else if (i9 >= 55 && i9 < 60)
                                        i9 -= 5;
                                    else
                                    {
                                        if (i9 != 37)
                                        {
                                            if (i9 != 39 && i9 != 45)
                                            {
                                                if (i9 != 47)
                                                {
                                                    if (i9 != 49)
                                                    {
                                                        i9 = 230 - n9;
                                                        goto L2;
                                                    }
                                                    i9--;
                                                }
                                                i9--;
                                            }
                                            i9--;
                                        }
                                        i9--;
                                    }
                                }
                            L2:
                                if (length6 >= 10)
                                    length6--;
                                Pointer<SaveCharaName>(w.nameEnterName)->text[length6] = i9 + n9;
                                length7 = w.nameSelect.length;
                                if (length7 < 10)
                                    w.nameSelect.length = length7 + 1;
                            }
                            else if (row4 != 3)
                            {
                                if (row4 != 2)
                                {
                                    if (row4 != 1)
                                        Pointer<SaveCharaName>(w.nameEnterName)->text[length6] = 230;
                                    else if (length6 > 0)
                                    {
                                        n13 = (length6 << 1) + w.nameEnterName;
                                        n14 = n13 - 2;
                                        text2 = int16_t(Element(SaveCharaName, text, uint32_t(n13 - 2)));
                                        if ((text2 < 6 || text2 >= 21) && (text2 < 26 || text2 >= 31) && (text2 < 87 || text2 >= 102) && (text2 < 107 || text2 >= 112))
                                        {
                                            if (text2 == 3)
                                                *Pointer<uint16_t>(n14) = 81;
                                        }
                                        else
                                            *Pointer<uint16_t>(n14) += 50;
                                    }
                                }
                                else if (length6 > 0)
                                {
                                    n15 = (length6 << 1) + w.nameEnterName;
                                    n16 = n15 - 2;
                                    text3 = int16_t(Element(SaveCharaName, text, uint32_t(n15 - 2)));
                                    if ((text3 >= 26 && text3 < 31) || (text3 >= 107 && text3 < 112))
                                        *Pointer<uint16_t>(n16) += 45;
                                }
                            }
                            else
                            {
                                n17 = 222 - n9;
                                if (length6 >= 10)
                                    length6--;
                                Pointer<SaveCharaName>(w.nameEnterName)->text[length6] = n17 + n9;
                                length8 = w.nameSelect.length;
                                if (length8 < 10)
                                    w.nameSelect.length = length8 + 1;
                            }
                        }
                    }
                    else
                    {
                        if (cursor14 >= 52)
                        {
                            if (cursor14 < 62)
                                cursor14 += 28;
                            else
                                cursor14 = 68;
                        }
                        if (length6 >= 10)
                            length6--;
                        Pointer<SaveCharaName>(w.nameEnterName)->text[length6] = cursor14 + 162;
                        length9 = w.nameSelect.length;
                        if (length9 < 10)
                            w.nameSelect.length = length9 + 1;
                    }
                }
                else
                {
                    if (cursor14 >= 12)
                    {
                        if (cursor14 >= 12 && cursor14 < 15)
                            cursor14++;
                        else if (cursor14 >= 15 && cursor14 < 20)
                            cursor14 += 2;
                        else if (cursor14 >= 20 && cursor14 < 25)
                            cursor14 += 21;
                        else
                            cursor14 = 16;
                    }
                    if (length6 >= 10)
                        length6--;
                    n18 = length6 << 1;
                    Pointer<SaveCharaName>(w.nameEnterName + n18)->text[0] = cursor14 + 214;
                    length10 = w.nameSelect.length;
                    if (length10 < 10)
                        w.nameSelect.length = length10 + 1;
                    printf(int(0x29f690), int(int16_t(Pointer<SaveCharaName>(w.nameEnterName + n18)->text[0])));
                }
            }
        }
        else
        {
            length11 = w.nameSelect.length;
            if (length11 <= 0)
                length11 = 0;
            n19 = length11 << 1;
            saveCharaName4 = Pointer<SaveCharaName>(w.nameEnterName + n19);
            text4 = int16_t(saveCharaName4->text[0]);
            if ((text4 < 36 || text4 >= 39) && (text4 < 117 || text4 >= 120))
            {
                if ((text4 >= 47 && text4 < 50) || (text4 >= 128 && text4 < 131))
                    saveCharaName4->text[0] -= 11;
            }
            else
                saveCharaName4->text[0] += 11;
            if (text4 == 18)
                Pointer<SaveCharaName>(w.nameEnterName + n19)->text[0] = 50;
            else if (text4 == 50)
                Pointer<SaveCharaName>(w.nameEnterName + n19)->text[0] = 68;
            else if (text4 == 68)
                Pointer<SaveCharaName>(w.nameEnterName + n19)->text[0] = 18;
            else if ((text4 < 6 || text4 >= 21) && (text4 < 26 || text4 >= 31) && (text4 < 87 || text4 >= 102) && (text4 < 107 || text4 >= 112))
            {
                if ((text4 >= 56 && text4 < 71) || (text4 >= 76 && text4 < 81) || (text4 >= 137 && text4 < 152) || (text4 >= 157 && text4 < 162))
                {
                    saveCharaName5 = Pointer<SaveCharaName>(w.nameEnterName + n19);
                    saveCharaName5->text[0] -= 50;
                }
            }
            else
            {
                saveCharaName6 = Pointer<SaveCharaName>(w.nameEnterName + n19);
                saveCharaName6->text[0] += 50;
            }
            if (text4 >= 162 && text4 < 188)
            {
                saveCharaName7 = Pointer<SaveCharaName>(w.nameEnterName + n19);
                saveCharaName7->text[0] += 26;
            }
            else if (text4 >= 188 && text4 < 214)
            {
                saveCharaName8 = Pointer<SaveCharaName>(w.nameEnterName + n19);
                saveCharaName8->text[0] -= 26;
            }
        }
        table3 = w.nameSelect.table;
        if (table2 != table3 && w.nameSelect.focus != 5)
        {
            if (table3 != 2)
            {
                if ((table3 == 3 || table3 == 1) && table2 == 2)
                {
                    cursor15 = w.nameSelect.cursor;
                    i10 = cursor15 / 13;
                    i11 = cursor15 % 13;
                    if (table3 == 1 && i11 == 12)
                        w.nameSelect.row = i10 + 1;
                    else
                    {
                        if (i11 >= 5)
                            i11--;
                        if (table3 == 3)
                        {
                            while (turn(i11 >= 10))
                                i11--;
                            if (w.nameSelect.lang > 0)
                            {
                                while (turn(i10 >= 3))
                                    i10--;
                            }
                        }
                        w.nameSelect.cursor = i11 + i10 * 10;
                    }
                }
            }
            else
            {
                cursor16 = w.nameSelect.cursor;
                n20 = cursor16 / 10;
                i12 = cursor16 % 10;
                row5 = w.nameSelect.row;
                if (row5 > 0)
                    w.nameSelect.cursor = row5 * 13 - 1;
                else
                {
                    if (i12 >= 5)
                        i12++;
                    if (n20 >= 4)
                        n20 = 4;
                    w.nameSelect.cursor = i12 + n20 * 13;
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
        n21 = -1;
        if (cursor != w.nameSelect.cursor || row != w.nameSelect.row)
            n21 = 0;
        if (length != w.nameSelect.length || table2 != w.nameSelect.table)
            n21 = 1;
        if (CGamePad_Down(0x1cbc540, 64))
            n21 = 1;
        if (CGamePad_Down(0x1cbc540, 32) || n == 200 || n == 250)
            n21 = 2;
        if (commonMenuMes3().mesId)
            ClsMes_MakeMesWin(0x1da3b10, 0);
        if (commonMenuMes2().mesId != n2)
            ClsMes_MakeMesWin(0x1da2350, n2);
        ComMenuSePlay(n21);
        return 0;
    }

    // CMenuIconAutoGet::IconMoveTarSet(int, int, int, int, float, float): a leaf (no calls).
    DC_FUNCTION(0x238360, "IconMoveTarSet__16CMenuIconAutoGetFiiiiff", void, CMenuIconAutoGet_IconMoveTarSet, (int self, int a1, int a2, int a3, int a4, Float a5, Float a6))
    {
        Pointer<MenuIconMove> menuIconMove((a1 << 4) + self);
        menuIconMove->target = a2;
        menuIconMove->item = a3;
        menuIconMove->uses = a4;
        menuIconMove->x = a5.bits;
        menuIconMove->y = a6.bits;
    }

    // CMenuIconAutoGet::IconAutoMoveDraw(): it calls fptosi, DrawIconParts.
    DC_FUNCTION(0x238390, "IconAutoMoveDraw__16CMenuIconAutoGetFv", void, CMenuIconAutoGet_IconAutoMoveDraw, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            int n = i << 4;
            Pointer<MenuIconMove> menuIconMove(n + self);
            int item = int16_t(menuIconMove->item);
            if (item >= 132)
            {
                int fptosi2 = fptosi(asFloat(menuIconMove->x));
                DrawIconParts(item, fptosi2, fptosi(asFloat(Pointer<MenuIconMove>(n + self)->y)), 0, 640, 128, 0);
            }
            i++;
        }
    }

    // GlobalNameInit(): it calls NameDefaultSet.
    DC_FUNCTION(0x238450, "GlobalNameInit__Fv", void, GlobalNameInit, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            NameDefaultSet(i);
            i++;
        }
    }

    // ExitNameEnterFunc(): it calls MenuTextureDelete, CTextureManager::CleanUpTextureList, CGamePad::AutoRepeatOff,
    // CGamePad::MenuModeOff.
    DC_FUNCTION(0x238630, "ExitNameEnterFunc__Fv", void, ExitNameEnterFunc, ())
    {
        Frame<0x20> frame;
        int n = frame + 0x18;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a21f8);
        *Pointer<uint32_t>(frame + 0x18) = world().nameSelect.textureBlock;
        MenuTextureDelete(n);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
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
            int n = i2 << 1;
            if (uint32_t(int16_t(*Pointer<uint16_t>(a0 + n)) ^ int16_t(*Pointer<uint16_t>(a1 + n))) < 1)
                i++;
        }
        if (i >= 10)
            return 0;
        return 1;
    }
}
