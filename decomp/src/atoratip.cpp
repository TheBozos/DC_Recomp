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
    DC_FUNCTION(0x218960, "AtoraTipRelationDraw__FiiP14EDITPARTS_INFOiii", void, AtoraTipRelationDraw, (int x, int y, Pointer<EditPartsInfo> info, int piece, int count2, int alpha))
    {
        World &w = world();
        int y2 = y;
        if (!info)
            return;
        if (!w.atoraTipStarted)
        {
            w.atoraTipFrame = 0;
            w.atoraTipStarted = 1;
        }
        int x2 = 172;
        int y3 = 390;
        int h = 14;
        if (count2 > 0)
        {
            int n = count2 % 10;
            if (n == 2)
            {
                y = 12;
                info = Pointer<EditPartsInfo>(-12);
            }
            else if (n == 1)
            {
                y = -10;
                info = Pointer<EditPartsInfo>(8);
                x2 = 184;
            }
        }
        if (w.atoraTipFrame % 460 >= 201)
        {
            info = Pointer<EditPartsInfo>(info.address + 3);
            y3 = 404;
            h = 10;
        }
        if (count2 < 49 && count2 >= 20)
            return;
        if (count2 < 50 && count2 > 0)
        {
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + y, y2 + info.address, 12, h), Rect(x2, y3, 12, h), alpha);
        }
        if (count2 >= 10)
        {
            DrawMenu2DSprite(w.atoraPlateTexture, Rect(x, y2, 36, 35), Rect(220, 346, 36, 37), alpha);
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
    DC_FUNCTION(0x219460, "DrawAtora__Fiiii", void, DrawAtora, (int x, int y, int part, int alpha))
    {
        Frame<0x1d0> frame;
        Pointer<int> out(frame + 0x1c4);
        Pointer<int> out2(frame + 0x1c8);
        Pointer<char> rgb(frame + 0x1cc);
        if (y < -100)
            return;
        if (y >= 461)
            return;
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(world().edPartsInfo, part));
        if (!partsInfo)
            return;
        uint32_t editAtraPartsData = GetEditAtraPartsData(g_MenuAtoraSel->village, partsInfo->partNo);
        uint32_t complete = CEditPartsInfo_CheckComplete(world().edPartsInfo, part);
        uint32_t atoraAllTipGet = AtoraAllTipGet(part);
        int atoraCompOrEvent = AtoraCompOrEvent(partsInfo);
        *out = 0;
        *out2 = 0;
        if (atoraAllTipGet || (partsInfo->inUse && partsInfo->pieces[0].tipId < 0))
            *out2 = 120;
        DrawMenu2DSprite(world().atoraPlateTexture, Rect(x, y, 256, 120), Rect(0, *out2, 256, 121), alpha);
        if (partsInfo->totalCount > 0 && g_MenuAtoraSel->village != 5)
            AtoraPlateDrawHaichiBar(partsInfo, x, y, alpha);
        int x2 = x + 32;
        int y2 = y + 8;
        int n = *Pointer<uint32_t>(editAtraPartsData + 8);
        int n2 = n / 6;
        int n3 = n2 * 7;
        *out = n3 * 12 + 260;
        int n4 = (n + 6) % 6;
        int n5 = n4 * 7;
        *out2 = n5 * 12;
        if (g_MenuAtoraSel->village == 5)
        {
            if (!complete)
                goto L1;
            x2 = x + 20;
            y2 = y + 12;
        }
        DrawMenu2DSprite(world().atoraPlateTexture, Rect(x2, y2, 84, 84), Rect(*out, *out2, 84, 84), alpha);
    L1:
        *out = 0;
        *out2 = 0;
        int i = 120;
        uint32_t n6 = 8;
        if (int(*Pointer<uint32_t>(editAtraPartsData + 20)) < 0)
        {
            DrawMenu2DSprite(world().atoraPlateTexture, Rect(x + 136, y - 1, 120, 93), Rect(0, 240, 120, 92), alpha);
            DrawMenu2DSprite(world().atoraPlateTexture, Rect(x + 136, y + 7, 100, 28), Rect(0, 356, 100, 28), alpha);
        }
        else if (!atoraCompOrEvent)
        {
            for (int piece = 0; turn(piece < 6); piece++)
            {
                GetEditAtraChipData(g_MenuAtoraSel->village, *Pointer<uint32_t>(piece * 28 + editAtraPartsData + 20));
                if (int(*Pointer<uint32_t>(editAtraPartsData + piece * 28 + 20)) >= 0)
                {
                    uint32_t atoraTipStatusSearch = AtoraTipStatusSearch(partsInfo, piece);
                    if (!AtraTipCanDisplay(editAtraPartsData + piece * 28 + 20))
                        atoraTipStatusSearch = 50;
                    int x3 = x + i;
                    int y3 = y + n6;
                    AtoraTipRelationDraw(x3, y3, partsInfo, piece, atoraTipStatusSearch, alpha);
                    if ((int(*Pointer<uint32_t>(editAtraPartsData + piece * 28 + 24)) < 0 || int(atoraTipStatusSearch) < 3) && atoraTipStatusSearch != 50)
                    {
                        AtoraTipGetTexPos(Pointer<EditChipAttachment>(editAtraPartsData + piece * 28 + 20)->chipNo, out, out2);
                        Pointer<CTexture> atoraTipHoleTexInfoGet = AtoraTipHoleTexInfoGet(atoraAllTipGet, rgb);
                        DrawMenu2DSprite2(atoraTipHoleTexInfoGet, Rect(x3, y3, 36, 36), Rect(*out, *out2, 36, 37), uint8_t(rgb[0]), uint8_t(rgb[1]), uint8_t(rgb[2]), alpha);
                    }
                    if (partsInfo->pieces[piece].got)
                    {
                        AtoraTipObjectOrPerson(x3, y3, partsInfo->pieces[piece].tipId, atoraAllTipGet, alpha);
                        if (!complete && Pointer<EditChipAttachment>(editAtraPartsData + piece * 28 + 20)->npcNo >= 0 && !AlreadyPeopleTalk(g_MenuAtoraSel->village, Pointer<EditChipAttachment>(editAtraPartsData + piece * 28 + 20)->chipNo) && world().atoraTalkFrame % (Pointer<EditChipAttachment>(editAtraPartsData + piece * 28 + 20)->chipNo + 75) < 70)
                        {
                            DrawMenu2DSprite(world().atoraCompleteTexture, Rect(x3 - 9, y3 - 7, 32, 21), Rect(226, 0, 32, 22), alpha);
                        }
                    }
                }
                i += 44;
                if (piece == 2)
                {
                    i = 120;
                    n6 = 53;
                }
            }
        }
        else
        {
            int n7 = x + 112;
            int n8 = y + 6;
            int i2 = 0;
            for (int piece = 0; turn(piece < 6); piece++)
            {
                int tipId = partsInfo->pieces[piece].tipId;
                if (tipId < 0)
                    break;
                if (tipId >= 0)
                    i2++;
            }
            Float cosf2 = cosf(3.1415927f * Float(world().atoraFrame) / (160.0f + Float(i2 >> 1)));
            Float f = 6.0f * cosf2;
            int n9 = fptosi(Float(n7 - 6) + f);
            int n10 = fptosi(Float(n8) + 2.0f * cosf2);
            Float w = 128.0f + f;
            fptosi(w);
            Float h = 88.0f + 3.0f * cosf2;
            fptosi(h);
            int x3 = fptosi(Float(n9) + 8.0f * cosf(3.1415927f * Float(world().atoraFrame) / (180.0f + Float(i2))));
            int y3 = fptosi(Float(n10) + 4.0f * sinf(3.1415927f * Float(world().atoraFrame) / (140.0f + Float(i2))));
            DrawMenu2DSprite(world().atoraCompleteTexture, Rect(x3, y3, fptosi(w), fptosi(h)), Rect(0, 40, 128, 88), alpha);
        }
        world().atoraFrame++;
        int atoraFrame = world().atoraFrame;
        if (atoraFrame < 320000 && atoraFrame >= 0)
            return;
        world().atoraFrame = 0;
    }

    // void AtoraPlateDrawHaichiBar(EDITPARTS_INFO *info, int x, int y, int alpha): a part's placed bar on the Atla
    // plate (atoraPlateTexture, its width by the part's count over its total at + 0x18) and the number built
    // (DrawAtraBuildNum).
    DC_FUNCTION(0x219210, "AtoraPlateDrawHaichiBar__FP14EDITPARTS_INFOiii", void, AtoraPlateDrawHaichiBar, (Pointer<EditPartsInfo> info, int x, int y, int alpha))
    {
        int h = 83 - info.as<EditPartRecord>()->placedCount * 83 / info.as<EditPartRecord>()->totalCount;
        DrawMenu2DSprite(world().atoraPlateTexture, Rect(x + 12, y + 107 - h, 12, h), Rect(244, 323 - h, 12, h), alpha);
        DrawAtraBuildNum(info, x, y, alpha);
    }

    // void DrawAtoraNothing(int x, int y, int alpha): the empty plate: nine sprites from atoraPlateTexture.
    DC_FUNCTION(0x219cc0, "DrawAtoraNothing__Fiii", void, DrawAtoraNothing, (int x, int y, int alpha))
    {
        World &w = world();
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x, y, 18, 18), Rect(184, 346, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + 18, y, 220, 18), Rect(200, 346, 4, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + 238, y, 18, 18), Rect(202, 346, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x, y + 18, 18, 84), Rect(184, 360, 18, 4), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + 238, y + 18, 18, 84), Rect(202, 360, 18, 4), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x, y + 102, 18, 18), Rect(184, 364, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + 18, y + 102, 220, 18), Rect(200, 364, 4, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + 238, y + 102, 18, 18), Rect(202, 364, 18, 18), alpha);
        DrawMenu2DSprite(w.atoraPlateTexture, Rect(x + 64, y + 44, 132, 30), Rect(124, 418, 132, 30), alpha);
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
    DC_FUNCTION(0x218610, "AtoraCompOrEvent__FP14EDITPARTS_INFO", int, AtoraCompOrEvent, (Pointer<EditPartsInfo> editPartsInfo2))
    {
        Pointer<int> editAtraPartsData(GetEditAtraPartsData(menuAtoraSel().village, editPartsInfo2.as<EditPartRecord>()->partNo));
        if (!editAtraPartsData)
            return 0;
        if (!editAtraPartsData[4])
            return 0;
        int complete = CEditPartsInfo_CheckComplete(world().edPartsInfo, editPartsInfo2.as<EditPartRecord>()->partNo);
        int flag = 0;
        int flag2 = 1;
        int flag3 = 0;
        if (editPartsInfo2)
        {
            if (editPartsInfo2.as<EditPartRecord>()->placedCount == editPartsInfo2.as<EditPartRecord>()->totalCount)
                flag = 1;
            for (int i = 0; turn(i < 6); i++)
            {
                int tipId = AddressOf(editPartsInfo2, requests[i * 8 + 8]).as<EditPartPiece>()->tipId;
                if (tipId >= 40 && Member(EditPartPiece, person, int(AddressOf(editPartsInfo2, requests[i * 8 + 15]).address)) >= 0 && !AlreadyPeopleTalk(menuAtoraSel().village, tipId))
                    flag2 = 0;
            }
            if (editPartsInfo2.as<EditPartRecord>()->flags & 1)
                flag3 = 1;
        }
        if (!complete)
            return 0;
        if (!flag)
            return 0;
        if (!flag2)
            return 0;
        if (!flag3)
            return 1;
        return 0;
    }

    // DrawAtraBuildNum(EDITPARTS_INFO *, int, int, int): it calls DrawMenuNumber, DrawMenu2DSprite.
    DC_FUNCTION(0x2192f0, "DrawAtraBuildNum__FP14EDITPARTS_INFOiii", void, DrawAtraBuildNum, (Pointer<EditPartsInfo> editPartsInfo2, int x, int y, int alpha))
    {
        Frame<0x80> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        World &w = world();
        copyBytes(screenRect, 0x293e60, 16);
        int n = x + 8;
        int totalCount = editPartsInfo2.as<EditPartRecord>()->totalCount;
        int n2;
        if ((totalCount - editPartsInfo2.as<EditPartRecord>()->placedCount) / 10 > 0)
            n2 = n + 24;
        else
            n2 = n + 12;
        int penX;
        if (totalCount / 10 > 0)
            penX = n2 + 24;
        else
            penX = n2 + 12;
        int drawMenuNumber = DrawMenuNumber(totalCount, penX, y + 5, w.stayTexture, screenRect, 1, alpha);
        int y2 = screenRect->y;
        DrawMenu2DSprite(w.stayTexture, Rect(drawMenuNumber - 10, y + 5, 12, 12), Rect(120, y2, 12, 12), alpha);
        DrawMenuNumber(editPartsInfo2.as<EditPartRecord>()->totalCount - editPartsInfo2.as<EditPartRecord>()->placedCount, drawMenuNumber - 7, y + 5, w.stayTexture, screenRect, 1, alpha);
    }
}
