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
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + y4, n + info, 12, n4), Rect(n2, n3, 12, n4), alpha);
        }
        if (count2 >= 10)
        {
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4, n, 36, 35), Rect(220, 346, 36, 37), alpha);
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
        Pointer<int> value(frame + 0x1c4);
        Pointer<int> value2(frame + 0x1c8);
        Pointer<char> text(frame + 0x1cc);
        World &w = world();
        if (y4 < -100)
            return;
        if (y4 >= 461)
            return;
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(w.edPartsInfo, part));
        if (!partsInfo)
            return;
        uint32_t editAtraPartsData = GetEditAtraPartsData(g_MenuAtoraSel->village, partsInfo->partNo);
        uint32_t complete = CEditPartsInfo_CheckComplete(w.edPartsInfo, part);
        uint32_t atoraAllTipGet = AtoraAllTipGet(part);
        int atoraCompOrEvent = AtoraCompOrEvent(partsInfo);
        *value = 0;
        *value2 = 0;
        if (atoraAllTipGet || (partsInfo->inUse && partsInfo->pieces[0].tipId < 0))
            *value2 = 120;
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4, y4, 256, 120), Rect(0, *value2, 256, 121), alpha);
        if (partsInfo->totalCount > 0 && g_MenuAtoraSel->village != 5)
            AtoraPlateDrawHaichiBar(partsInfo, x4, y4, alpha);
        int n = x4 + 32;
        int n2 = y4 + 8;
        int n3 = 1;
        int n4 = *Pointer<uint32_t>(editAtraPartsData + 8);
        int n5 = n4 / 6;
        int n6 = n5 * 7;
        *value = n6 * 12 + 260;
        int n7 = (n4 + 6) % 6;
        int n8 = n7 * 7;
        *value2 = n8 * 12;
        if (g_MenuAtoraSel->village == 5)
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
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(n, n2, 84, 84), Rect(*value, *value2, 84, 84), alpha);
        }
        *value = 0;
        *value2 = 0;
        int i = 120;
        uint32_t n9 = 8;
        if (int(*Pointer<uint32_t>(editAtraPartsData + 20)) < 0)
        {
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 136, y4 - 1, 120, 93), Rect(0, 240, 120, 92), alpha);
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 136, y4 + 7, 100, 28), Rect(0, 356, 100, 28), alpha);
        }
        else if (!atoraCompOrEvent)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                GetEditAtraChipData(g_MenuAtoraSel->village, *Pointer<uint32_t>(i2 * 28 + editAtraPartsData + 20));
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
                        AtoraTipGetTexPos(Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->chipNo, value, value2);
                        int atoraTipHoleTexInfoGet = AtoraTipHoleTexInfoGet(atoraAllTipGet, text);
                        DrawMenu2DSprite2(atoraTipHoleTexInfoGet, Rect(n10, n11, 36, 36), Rect(*value, *value2, 36, 37), uint8_t(text[0]), uint8_t(text[1]), uint8_t(text[2]), alpha);
                    }
                    if (partsInfo->pieces[i2].got)
                    {
                        AtoraTipObjectOrPerson(n10, n11, partsInfo->pieces[i2].tipId, atoraAllTipGet, alpha);
                        if (!complete && Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->npcNo >= 0 && !AlreadyPeopleTalk(g_MenuAtoraSel->village, Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->chipNo) && w.atoraTalkFrame % (Pointer<EditChipAttachment>(editAtraPartsData + i2 * 28 + 20)->chipNo + 75) < 70)
                        {
                            DrawMenu2DSprite(w.atoraCompleteTexture, Rect(n10 - 9, n11 - 7, 32, 21), Rect(226, 0, 32, 22), alpha);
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
            DrawMenu2DSprite(w.atoraCompleteTexture, Rect(fptosi4, fptosi5, fptosi(f3), fptosi(f4)), Rect(0, 40, 128, 88), alpha);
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
        int n = 83 - info->placedCount * 83 / info->totalCount;
        DrawMenu2DSprite(world().atoraPlateTexture, Rect(x4 + 12, y4 + 107 - n, 12, n), Rect(244, 323 - n, 12, n), alpha);
        DrawAtraBuildNum(info, x4, y4, alpha);
    }

    // void DrawAtoraNothing(int x, int y, int alpha): the empty plate: nine sprites from atoraPlateTexture.
    DC_FUNCTION(0x219cc0, "DrawAtoraNothing__Fiii", void, DrawAtoraNothing, (int x4, int y4, int alpha))
    {
        World &w = world();
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4, y4, 18, 18), Rect(184, 346, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 18, y4, 220, 18), Rect(200, 346, 4, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 238, y4, 18, 18), Rect(202, 346, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4, y4 + 18, 18, 84), Rect(184, 360, 18, 4), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 238, y4 + 18, 18, 84), Rect(202, 360, 18, 4), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4, y4 + 102, 18, 18), Rect(184, 364, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 18, y4 + 102, 220, 18), Rect(200, 364, 4, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 238, y4 + 102, 18, 18), Rect(202, 364, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x4 + 64, y4 + 44, 132, 30), Rect(124, 418, 132, 30), alpha);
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
        World &w = world();
        copyBytes(screenRect, 0x293e60, 16);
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
        DrawMenu2DSprite(w.stayTexture, Rect(drawMenuNumber - 10, a2 + 5, 12, 12), Rect(120, y4, 12, 12), a3);
        DrawMenuNumber(a0->totalCount - a0->placedCount, drawMenuNumber - 7, a2 + 5, w.stayTexture, screenRect, 1, a3);
    }
}
