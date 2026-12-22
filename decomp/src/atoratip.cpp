// The town editor's Atla plates (DrawAtora: the plate, its icon, its tips' chips and marks, an event plate's swaying
// picture) and the tips' relation marks (AtoraTipRelationDraw, the town editor's part info): a part's relation count
// draws a small mark (shifted by the count's last digit, blinking on a 460-frame cycle) and, from ten, a large one. The
// cycle's frame count and its first-call byte left guest RAM for the native world (world.h: atoraTip...), and
// DrawAtora's frame count (world.h: atoraFrame).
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

    // void AtoraTipRelationDraw(int x, int y, EDITPARTS_INFO *info, int, int count, int alpha): nothing without the
    // info. A count from 20 to 48 draws nothing (the cycle stays). Else the small mark (from 0xAC, 0x186, 12 x 14;
    // from 0xB8 at (x - 10, y + 8) for a count whose last digit is 1, at (x + 12, y - 12) for 2), 3 lower from 0x194
    // and 10 high past frame 200 of the 460-frame cycle, for a count of 1 to 49; from ten the large one (from 0xDC,
    // 0x15A, 36 x 37, 35 high) at (x, y); both from gp - 0x694C's texture. The cycle counts on, back to 0 at a
    // million.
    DC_FUNCTION(0x218960, "AtoraTipRelationDraw__FiiP14EDITPARTS_INFOiii", void, AtoraTipRelationDraw, (int x4, int y4, int info, int a3, int count2, int alpha))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<IntRect> intRect3(frame + 0x70);
        Pointer<IntRect> intRect4(frame + 0x80);
        World &w = world();
        int n = y4;
        if (!info)
            return;
        if (!w.atoraTipStarted)
        {
            w.atoraTipFrame = 0;
            w.atoraTipStarted = 1;
        }
        int n2 = 172;
        int n3 = 390;
        int n4 = 14;
        if (count2 > 0)
        {
            int n5 = count2 % 10;
            if (n5 == 2)
            {
                y4 = 12;
                info = -12;
            }
            else if (n5 == 1)
            {
                y4 = -10;
                info = 8;
                n2 = 184;
            }
        }
        if (w.atoraTipFrame % 460 >= 201)
        {
            info += 3;
            n3 = 404;
            n4 = 10;
        }
        if (count2 < 49 && count2 >= 20)
            return;
        if (count2 < 50 && count2 > 0)
        {
            intRect2->x = n2;
            intRect2->y = n3;
            intRect2->w = 12;
            intRect2->h = n4;
            intRect->x = x4 + y4;
            intRect->y = n + info;
            intRect->w = 12;
            intRect->h = n4;
            DrawMenu2DSprite(w.atoraPlateTexture, intRect, intRect2, alpha);
        }
        if (count2 >= 10)
        {
            intRect4->x = 220;
            intRect4->y = 346;
            intRect4->w = 36;
            intRect4->h = 37;
            intRect3->x = x4;
            intRect3->y = n;
            intRect3->w = 36;
            intRect3->h = 35;
            DrawMenu2DSprite(w.atoraPlateTexture, intRect3, intRect4, alpha);
        }
        w.atoraTipFrame++;
        int atoraTipFrame = w.atoraTipFrame;
        if (atoraTipFrame >= 0 && atoraTipFrame < 1000000)
            return;
        w.atoraTipFrame = 0;
    }

    // void DrawAtora(int x, int y, int part, int alpha): the town editor's Atla plate for a part, at (x, y) while y is
    // -100..460. Its info (CEditPartsInfo, edPartsInfo), its Atla data, whether it is complete and all its tips got,
    // and its kind (AtoraCompOrEvent). The plate (256 x 121 from gp - 0x694C's texture, the lower half when all are got
    // or it is placed, not yet set); its placement bar while placed (not in town 5); its icon (the data's + 8: 6 to a
    // row of 84 x 84 cells from 0x104, at (x + 32, y + 8), or (x + 20, y + 12) when complete in town 5 - none when
    // not). With no chips a "none" label (two sprites at x + 136); for a plate of tips up to six chips in two rows of
    // three (44 apart): the chip's status (50 when it cannot show), its relation marks, its hole (AtoraTipGetTexPos,
    // AtoraTipHoleTexInfoGet's tint) unless 50 or (placed and) below 3, its object or person, and for a person not yet
    // talked to and not complete a "talk" mark 70 of every (number + 75) frames (world.h: atoraTalkFrame); for an event
    // plate its picture sways by cosines of the frame (world.h: atoraFrame) over 160, 180 and 140 plus half the found
    // count. The frame counts on, back to 0 at 320000.
    DC_FUNCTION(0x219460, "DrawAtora__Fiiii", void, DrawAtora, (int x4, int y4, int part, int alpha))
    {
        Frame<0x1d0> frame;
        World &w = world();
        if (y4 < -100)
            return;
        if (y4 >= 461)
            return;
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(w.edPartsInfo, part));
        if (!partsInfo)
            return;
        uint32_t editAtraPartsData = GetEditAtraPartsData(*Pointer<int16_t>(0x1da80dc), partsInfo->partNo);
        uint32_t complete = CEditPartsInfo_CheckComplete(w.edPartsInfo, part);
        uint32_t atoraAllTipGet = AtoraAllTipGet(part);
        int atoraCompOrEvent = AtoraCompOrEvent(partsInfo);
        *Pointer<uint32_t>(frame + 0x1c4) = 0;
        *Pointer<uint32_t>(frame + 0x1c8) = 0;
        if (atoraAllTipGet || (partsInfo->inUse && partsInfo->pieces[0].tipId < 0))
            *Pointer<uint32_t>(frame + 0x1c8) = 120;
        *Pointer<uint32_t>(frame + 0xf0) = 0;
        *Pointer<uint32_t>(frame + 0xf4) = *Pointer<uint32_t>(frame + 0x1c8);
        *Pointer<uint32_t>(frame + 0xf8) = 256;
        *Pointer<uint32_t>(frame + 0xfc) = 121;
        *Pointer<uint32_t>(frame + 0xe0) = x4;
        *Pointer<uint32_t>(frame + 0xe4) = y4;
        *Pointer<uint32_t>(frame + 0xe8) = 256;
        *Pointer<uint32_t>(frame + 0xec) = 120;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0xe0, frame + 0xf0, alpha);
        if (partsInfo->totalCount > 0 && *Pointer<int16_t>(0x1da80dc) != 5)
            AtoraPlateDrawHaichiBar(partsInfo, x4, y4, alpha);
        int n = x4 + 32;
        int n2 = y4 + 8;
        int n3 = 1;
        int n4 = *Pointer<uint32_t>(editAtraPartsData + 8);
        int n5 = n4 / 6;
        int n6 = n5 * 7;
        *Pointer<uint32_t>(frame + 0x1c4) = n6 * 12 + 260;
        int n7 = (n4 + 6) % 6;
        int n8 = n7 * 7;
        *Pointer<uint32_t>(frame + 0x1c8) = n8 * 12;
        if (*Pointer<int16_t>(0x1da80dc) == 5)
        {
            if (!complete)
                n3 = 0;
            else
            {
                n = x4 + 20;
                n2 = y4 + 12;
            }
        }
        if (n3)
        {
            *Pointer<uint32_t>(frame + 0x110) = *Pointer<uint32_t>(frame + 0x1c4);
            *Pointer<uint32_t>(frame + 0x114) = *Pointer<uint32_t>(frame + 0x1c8);
            *Pointer<uint32_t>(frame + 0x118) = 84;
            *Pointer<uint32_t>(frame + 0x11c) = 84;
            *Pointer<uint32_t>(frame + 0x100) = n;
            *Pointer<uint32_t>(frame + 0x104) = n2;
            *Pointer<uint32_t>(frame + 0x108) = 84;
            *Pointer<uint32_t>(frame + 0x10c) = 84;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x100, frame + 0x110, alpha);
        }
        *Pointer<uint32_t>(frame + 0x1c4) = 0;
        *Pointer<uint32_t>(frame + 0x1c8) = 0;
        int i = 120;
        uint32_t n9 = 8;
        if (int(*Pointer<uint32_t>(editAtraPartsData + 20)) < 0)
        {
            *Pointer<uint32_t>(frame + 0x130) = 0;
            *Pointer<uint32_t>(frame + 0x134) = 240;
            *Pointer<uint32_t>(frame + 0x138) = 120;
            *Pointer<uint32_t>(frame + 0x13c) = 92;
            *Pointer<uint32_t>(frame + 0x120) = x4 + 136;
            *Pointer<uint32_t>(frame + 0x124) = y4 - 1;
            *Pointer<uint32_t>(frame + 0x128) = 120;
            *Pointer<uint32_t>(frame + 0x12c) = 93;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x120, frame + 0x130, alpha);
            *Pointer<uint32_t>(frame + 0x150) = 0;
            *Pointer<uint32_t>(frame + 0x154) = 356;
            *Pointer<uint32_t>(frame + 0x158) = 100;
            *Pointer<uint32_t>(frame + 0x15c) = 28;
            *Pointer<uint32_t>(frame + 0x140) = x4 + 136;
            *Pointer<uint32_t>(frame + 0x144) = y4 + 7;
            *Pointer<uint32_t>(frame + 0x148) = 100;
            *Pointer<uint32_t>(frame + 0x14c) = 28;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x140, frame + 0x150, alpha);
        }
        else if (!atoraCompOrEvent)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                GetEditAtraChipData(*Pointer<int16_t>(0x1da80dc), *Pointer<uint32_t>(i2 * 28 + editAtraPartsData + 20));
                if (int(*Pointer<uint32_t>(editAtraPartsData + i2 * 28 + 20)) >= 0)
                {
                    uint32_t atoraTipStatusSearch = AtoraTipStatusSearch(partsInfo, i2);
                    if (!AtraTipCanDisplay(editAtraPartsData + i2 * 28 + 20))
                        atoraTipStatusSearch = 50;
                    int n10 = x4 + i;
                    int n11 = y4 + n9;
                    AtoraTipRelationDraw(n10, n11, partsInfo, i2, atoraTipStatusSearch, alpha);
                    if ((int(*Pointer<uint32_t>(editAtraPartsData + i2 * 28 + 24)) < 0 || int(atoraTipStatusSearch) < 3) && atoraTipStatusSearch != 50)
                    {
                        AtoraTipGetTexPos(Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->chipNo, frame + 0x1c4, frame + 0x1c8);
                        int atoraTipHoleTexInfoGet = AtoraTipHoleTexInfoGet(atoraAllTipGet, frame + 0x1cc);
                        *Pointer<uint32_t>(frame + 0x170) = *Pointer<uint32_t>(frame + 0x1c4);
                        *Pointer<uint32_t>(frame + 0x174) = *Pointer<uint32_t>(frame + 0x1c8);
                        *Pointer<uint32_t>(frame + 0x178) = 36;
                        *Pointer<uint32_t>(frame + 0x17c) = 37;
                        *Pointer<uint32_t>(frame + 0x160) = n10;
                        *Pointer<uint32_t>(frame + 0x164) = n11;
                        *Pointer<uint32_t>(frame + 0x168) = 36;
                        *Pointer<uint32_t>(frame + 0x16c) = 36;
                        DrawMenu2DSprite2(atoraTipHoleTexInfoGet, frame + 0x160, frame + 0x170, *Pointer<uint8_t>(frame + 0x1cc), *Pointer<uint8_t>(frame + 0x1cd), *Pointer<uint8_t>(frame + 0x1ce), alpha);
                    }
                    if (partsInfo->pieces[i2].got)
                    {
                        AtoraTipObjectOrPerson(n10, n11, partsInfo->pieces[i2].tipId, atoraAllTipGet, alpha);
                        if (!complete && Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->npcNo >= 0 && !AlreadyPeopleTalk(*Pointer<int16_t>(0x1da80dc), Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->chipNo) && w.atoraTalkFrame % (Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->chipNo + 75) < 70)
                        {
                            *Pointer<uint32_t>(frame + 0x190) = 226;
                            *Pointer<uint32_t>(frame + 0x194) = 0;
                            *Pointer<uint32_t>(frame + 0x198) = 32;
                            *Pointer<uint32_t>(frame + 0x19c) = 22;
                            *Pointer<uint32_t>(frame + 0x180) = n10 - 9;
                            *Pointer<uint32_t>(frame + 0x184) = n11 - 7;
                            *Pointer<uint32_t>(frame + 0x188) = 32;
                            *Pointer<uint32_t>(frame + 0x18c) = 21;
                            DrawMenu2DSprite(w.atoraCompleteTexture, frame + 0x180, frame + 0x190, alpha);
                        }
                    }
                }
                i += 44;
                if (i2 == 2)
                {
                    i = 120;
                    n9 = 53;
                }
            }
        }
        else
        {
            int n10 = x4 + 112;
            int n11 = y4 + 6;
            int i2 = 0;
            for (int i3 = 0; turn(i3 < 6); i3++)
            {
                int tipId = partsInfo->pieces[i3].tipId;
                if (tipId < 0)
                    break;
                if (tipId >= 0)
                    i2++;
            }
            Float cosf2 = cosf(3.1415927f * Float(w.atoraFrame) / (160.0f + Float(i2 >> 1)));
            Float f2 = 6.0f * cosf2;
            int fptosi2 = fptosi(Float(n10 - 6) + f2);
            int fptosi3 = fptosi(Float(n11) + 2.0f * cosf2);
            Float f3 = 128.0f + f2;
            fptosi(f3);
            Float f4 = 88.0f + 3.0f * cosf2;
            fptosi(f4);
            int fptosi4 = fptosi(Float(fptosi2) + 8.0f * cosf(3.1415927f * Float(w.atoraFrame) / (180.0f + Float(i2))));
            int fptosi5 = fptosi(Float(fptosi3) + 4.0f * sinf(3.1415927f * Float(w.atoraFrame) / (140.0f + Float(i2))));
            *Pointer<uint32_t>(frame + 0x1b0) = 0;
            *Pointer<uint32_t>(frame + 0x1b4) = 40;
            *Pointer<uint32_t>(frame + 0x1b8) = 128;
            *Pointer<uint32_t>(frame + 0x1bc) = 88;
            *Pointer<uint32_t>(frame + 0x1a0) = fptosi4;
            *Pointer<uint32_t>(frame + 0x1a4) = fptosi5;
            *Pointer<uint32_t>(frame + 0x1a8) = fptosi(f3);
            *Pointer<uint32_t>(frame + 0x1ac) = fptosi(f4);
            DrawMenu2DSprite(w.atoraCompleteTexture, frame + 0x1a0, frame + 0x1b0, alpha);
        }
        w.atoraFrame++;
        int atoraFrame = w.atoraFrame;
        if (atoraFrame < 320000 && atoraFrame >= 0)
            return;
        w.atoraFrame = 0;
    }

    // void AtoraPlateDrawHaichiBar(EDITPARTS_INFO *info, int x, int y, int alpha): a part's placed bar on the Atla
    // plate (atoraPlateTexture, its width by the part's count over its total at + 0x18) and the number built
    // (DrawAtraBuildNum).
    DC_FUNCTION(0x219210, "AtoraPlateDrawHaichiBar__FP14EDITPARTS_INFOiii", void, AtoraPlateDrawHaichiBar, (Pointer<EditPartRecord> info, int x4, int y4, int alpha))
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        int n = 83 - info->placedCount * 83 / info->totalCount;
        intRect2->x = 244;
        intRect2->y = 323 - n;
        intRect2->w = 12;
        intRect2->h = n;
        intRect->x = x4 + 12;
        intRect->y = y4 + 107 - n;
        intRect->w = 12;
        intRect->h = n;
        DrawMenu2DSprite(world().atoraPlateTexture, intRect, intRect2, alpha);
        DrawAtraBuildNum(info, x4, y4, alpha);
    }

    // void DrawAtoraNothing(int x, int y, int alpha): the empty plate: nine sprites from atoraPlateTexture.
    DC_FUNCTION(0x219cc0, "DrawAtoraNothing__Fiii", void, DrawAtoraNothing, (int x4, int y4, int alpha))
    {
        Frame<0x160> frame;
        Pointer<IntRect> intRect(frame + 0x40);
        Pointer<IntRect> intRect2(frame + 0x50);
        Pointer<IntRect> intRect3(frame + 0x60);
        Pointer<IntRect> intRect4(frame + 0x70);
        Pointer<IntRect> intRect5(frame + 0x80);
        Pointer<IntRect> intRect6(frame + 0x90);
        Pointer<IntRect> intRect7(frame + 0xa0);
        Pointer<IntRect> intRect8(frame + 0xb0);
        Pointer<IntRect> intRect9(frame + 0xc0);
        Pointer<IntRect> intRect10(frame + 0xd0);
        Pointer<IntRect> intRect11(frame + 0xe0);
        Pointer<IntRect> intRect12(frame + 0xf0);
        Pointer<IntRect> intRect13(frame + 0x100);
        Pointer<IntRect> intRect14(frame + 0x110);
        Pointer<IntRect> intRect15(frame + 0x120);
        Pointer<IntRect> intRect16(frame + 0x130);
        Pointer<IntRect> intRect17(frame + 0x140);
        Pointer<IntRect> intRect18(frame + 0x150);
        World &w = world();
        intRect2->x = 184;
        intRect2->y = 346;
        intRect2->w = 18;
        intRect2->h = 18;
        intRect->x = x4;
        intRect->y = y4;
        intRect->w = 18;
        intRect->h = 18;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect, intRect2, alpha);
        intRect4->x = 200;
        intRect4->y = 346;
        intRect4->w = 4;
        intRect4->h = 18;
        intRect3->x = x4 + 18;
        intRect3->y = y4;
        intRect3->w = 220;
        intRect3->h = 18;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect3, intRect4, alpha);
        intRect6->x = 202;
        intRect6->y = 346;
        intRect6->w = 18;
        intRect6->h = 18;
        intRect5->x = x4 + 238;
        intRect5->y = y4;
        intRect5->w = 18;
        intRect5->h = 18;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect5, intRect6, alpha);
        intRect8->x = 184;
        intRect8->y = 360;
        intRect8->w = 18;
        intRect8->h = 4;
        intRect7->x = x4;
        intRect7->y = y4 + 18;
        intRect7->w = 18;
        intRect7->h = 84;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect7, intRect8, alpha);
        intRect10->x = 202;
        intRect10->y = 360;
        intRect10->w = 18;
        intRect10->h = 4;
        intRect9->x = x4 + 238;
        intRect9->y = y4 + 18;
        intRect9->w = 18;
        intRect9->h = 84;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect9, intRect10, alpha);
        intRect12->x = 184;
        intRect12->y = 364;
        intRect12->w = 18;
        intRect12->h = 18;
        intRect11->x = x4;
        intRect11->y = y4 + 102;
        intRect11->w = 18;
        intRect11->h = 18;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect11, intRect12, alpha);
        intRect14->x = 200;
        intRect14->y = 364;
        intRect14->w = 4;
        intRect14->h = 18;
        intRect13->x = x4 + 18;
        intRect13->y = y4 + 102;
        intRect13->w = 220;
        intRect13->h = 18;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect13, intRect14, alpha);
        intRect16->x = 202;
        intRect16->y = 364;
        intRect16->w = 18;
        intRect16->h = 18;
        intRect15->x = x4 + 238;
        intRect15->y = y4 + 102;
        intRect15->w = 18;
        intRect15->h = 18;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect15, intRect16, alpha);
        intRect18->x = 124;
        intRect18->y = 418;
        intRect18->w = 132;
        intRect18->h = 30;
        intRect17->x = x4 + 64;
        intRect17->y = y4 + 44;
        intRect17->w = 132;
        intRect17->h = 30;
        DrawMenu2DSprite(w.atoraPlateTexture, intRect17, intRect18, alpha);
    }

    // int SearchAtoraInfo(int atla): the part of the parts info (edPartsInfo) holding this Atla, or 0.
    DC_FUNCTION(0x218470, "SearchAtoraInfo__Fi", int, SearchAtoraInfo, (int atla))
    {
        World &w = world();
        int nextParts = CEditPartsInfo_GetNextParts(w.edPartsInfo, -1);
        int i = -1;
        while (turn(nextParts != -1))
        {
            i++;
            if (atla == i)
                return CEditPartsInfo_GetPartsInfo(w.edPartsInfo, nextParts);
            nextParts = CEditPartsInfo_GetNextParts(w.edPartsInfo, nextParts);
        }
        return 0;
    }

    // int AtoraAllTipGet(int atla): whether every tip of this Atla is found.
    DC_FUNCTION(0x218500, "AtoraAllTipGet__Fi", int, AtoraAllTipGet, (int atla))
    {
        int partsInfo = CEditPartsInfo_GetPartsInfo(world().edPartsInfo, atla);
        if (!partsInfo)
            return 0;
        int n = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return n;
            loopTurned();
            if (!(partsInfo + i * 32 + 36))
                return n;
            if (Pointer<EditPartPiece>(partsInfo + i * 32 + 36)->tipId >= 0 && !Member(EditPartPiece, got, uint32_t(partsInfo + i * 32 + 44)))
                break;
            i++;
        }
        return 0;
    }

    // int AtoraCompOrEvent(EDITPARTS_INFO *): whether the part's Atla is complete or tied to an event.
    DC_FUNCTION(0x218610, "AtoraCompOrEvent__FP14EDITPARTS_INFO", int, AtoraCompOrEvent, (Pointer<EditPartRecord> a0))
    {
        int editAtraPartsData = GetEditAtraPartsData(menuAtoraSel().village, a0->partNo);
        if (!editAtraPartsData)
            return 0;
        if (!*Pointer<uint32_t>(editAtraPartsData + 16))
            return 0;
        int complete = CEditPartsInfo_CheckComplete(world().edPartsInfo, a0->partNo);
        int n = 0;
        int n2 = 1;
        int n3 = 0;
        if (a0)
        {
            if (a0->placedCount == a0->totalCount)
                n = 1;
            for (int i = 0; turn(i < 6); i++)
            {
                int tipId = a0->pieces[i].tipId;
                if (tipId >= 40 && a0->pieces[i].person >= 0 && !AlreadyPeopleTalk(menuAtoraSel().village, tipId))
                    n2 = 0;
            }
            if (a0->flags & 1)
                n3 = 1;
        }
        if (!complete)
            return 0;
        if (!n)
            return 0;
        if (!n2)
            return 0;
        if (!n3)
            return 1;
        return 0;
    }

    // DrawAtraBuildNum(EDITPARTS_INFO *, int, int, int): it calls DrawMenuNumber, DrawMenu2DSprite.
    DC_FUNCTION(0x2192f0, "DrawAtraBuildNum__FP14EDITPARTS_INFOiii", void, DrawAtraBuildNum, (Pointer<EditPartRecord> a0, int a1, int a2, int a3))
    {
        Frame<0x80> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        World &w = world();
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x293e60);
        int n = a1 + 8;
        int totalCount = a0->totalCount;
        int n2;
        if ((totalCount - a0->placedCount) / 10 > 0)
            n2 = n + 24;
        else
            n2 = n + 12;
        int n3;
        if (totalCount / 10 > 0)
            n3 = n2 + 24;
        else
            n3 = n2 + 12;
        int drawMenuNumber = DrawMenuNumber(totalCount, n3, a2 + 5, w.stayTexture, screenRect, 1, a3);
        int y4 = screenRect->y;
        intRect2->x = 120;
        intRect2->y = y4;
        intRect2->w = 12;
        intRect2->h = 12;
        intRect->x = drawMenuNumber - 10;
        intRect->y = a2 + 5;
        intRect->w = 12;
        intRect->h = 12;
        DrawMenu2DSprite(w.stayTexture, intRect, intRect2, a3);
        DrawMenuNumber(a0->totalCount - a0->placedCount, drawMenuNumber - 7, a2 + 5, w.stayTexture, screenRect, 1, a3);
    }
}
