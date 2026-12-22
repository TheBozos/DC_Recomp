// The town editor's Atla plates (DrawAtora: the plate, its icon, its tips' chips and marks, an event plate's swaying
// picture) and the tips' relation marks (AtoraTipRelationDraw, the town editor's part info): a part's relation count
// draws a small mark (shifted by the count's last digit, blinking on a 460-frame cycle) and, from ten, a large one. The
// cycle's frame count and its first-call byte left guest RAM for the native world (world.h: atoraTip...), and
// DrawAtora's frame count (world.h: atoraFrame).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void AtoraTipRelationDraw(int x, int y, EDITPARTS_INFO *info, int, int count, int alpha): nothing without the
    // info. A count from 20 to 48 draws nothing (the cycle stays). Else the small mark (from 0xAC, 0x186, 12 x 14;
    // from 0xB8 at (x - 10, y + 8) for a count whose last digit is 1, at (x + 12, y - 12) for 2), 3 lower from 0x194
    // and 10 high past frame 200 of the 460-frame cycle, for a count of 1 to 49; from ten the large one (from 0xDC,
    // 0x15A, 36 x 37, 35 high) at (x, y); both from gp - 0x694C's texture. The cycle counts on, back to 0 at a
    // million.
    DC_FUNCTION(0x218960, "AtoraTipRelationDraw__FiiP14EDITPARTS_INFOiii", void, AtoraTipRelationDraw, (int x, int y, int info, int a3, int count, int alpha))
    {
        Frame<0x90> frame;
        World &w = world();
        int n = y;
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
        if (count > 0)
        {
            int n5 = count % 10;
            if (n5 == 2)
            {
                y = 12;
                info = -12;
            }
            else if (n5 == 1)
            {
                y = -10;
                info = 8;
                n2 = 184;
            }
        }
        if (int(w.atoraTipFrame) % 460 >= 201)
        {
            info += 3;
            n3 = 404;
            n4 = 10;
        }
        if (count < 49 && count >= 20)
            return;
        if (count < 50 && count > 0)
        {
            Pointer<IntRect>(frame + 0x60)->x = n2;
            Member(IntRect, y, frame + 0x64) = n3;
            Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0x6c) = n4;
            Pointer<IntRect>(frame + 0x50)->x = x + y;
            Member(IntRect, y, frame + 0x54) = n + info;
            Member(IntRect, w, frame + 0x58) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0x5c) = n4;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x50, frame + 0x60, alpha);
        }
        if (count >= 10)
        {
            Pointer<IntRect>(frame + 0x80)->x = Float(Float::raw(0xdc)).bits;
            Member(IntRect, y, frame + 0x84) = Float(Float::raw(0x15a)).bits;
            Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x24)).bits;
            Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x25)).bits;
            Pointer<IntRect>(frame + 0x70)->x = x;
            Member(IntRect, y, frame + 0x74) = n;
            Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x24)).bits;
            Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x23)).bits;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x70, frame + 0x80, alpha);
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
        World &w = world();
        if (y < -100)
            return;
        if (y >= 461)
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
        if (atoraAllTipGet || (partsInfo->inUse && int(partsInfo->pieces[0].tipId) < 0))
            *Pointer<uint32_t>(frame + 0x1c8) = 120;
        *Pointer<uint32_t>(frame + 0xf0) = 0;
        *Pointer<uint32_t>(frame + 0xf4) = *Pointer<uint32_t>(frame + 0x1c8);
        *Pointer<uint32_t>(frame + 0xf8) = 256;
        *Pointer<uint32_t>(frame + 0xfc) = 121;
        *Pointer<uint32_t>(frame + 0xe0) = x;
        *Pointer<uint32_t>(frame + 0xe4) = y;
        *Pointer<uint32_t>(frame + 0xe8) = 256;
        *Pointer<uint32_t>(frame + 0xec) = 120;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0xe0, frame + 0xf0, alpha);
        if (int(partsInfo->totalCount) > 0 && *Pointer<int16_t>(0x1da80dc) != 5)
            AtoraPlateDrawHaichiBar(partsInfo, x, y, alpha);
        int n = x + 32;
        int n2 = y + 8;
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
                n = x + 20;
                n2 = y + 12;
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
            *Pointer<uint32_t>(frame + 0x120) = x + 136;
            *Pointer<uint32_t>(frame + 0x124) = y - 1;
            *Pointer<uint32_t>(frame + 0x128) = 120;
            *Pointer<uint32_t>(frame + 0x12c) = 93;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x120, frame + 0x130, alpha);
            *Pointer<uint32_t>(frame + 0x150) = 0;
            *Pointer<uint32_t>(frame + 0x154) = 356;
            *Pointer<uint32_t>(frame + 0x158) = 100;
            *Pointer<uint32_t>(frame + 0x15c) = 28;
            *Pointer<uint32_t>(frame + 0x140) = x + 136;
            *Pointer<uint32_t>(frame + 0x144) = y + 7;
            *Pointer<uint32_t>(frame + 0x148) = 100;
            *Pointer<uint32_t>(frame + 0x14c) = 28;
            DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x140, frame + 0x150, alpha);
        }
        else if (!atoraCompOrEvent)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                int n10 = i2 * 28;
                GetEditAtraChipData(*Pointer<int16_t>(0x1da80dc), *Pointer<uint32_t>(n10 + editAtraPartsData + 20));
                int n11 = editAtraPartsData + n10;
                Pointer<EditChipAttachment> editChipAttachment(n11 + 20);
                if (int(*Pointer<uint32_t>(n11 + 20)) >= 0)
                {
                    uint32_t atoraTipStatusSearch = AtoraTipStatusSearch(partsInfo, i2);
                    if (!AtraTipCanDisplay(editChipAttachment))
                        atoraTipStatusSearch = 50;
                    int n12 = x + i;
                    int n13 = y + n9;
                    AtoraTipRelationDraw(n12, n13, partsInfo, i2, atoraTipStatusSearch, alpha);
                    if ((int(*Pointer<uint32_t>(editChipAttachment.address + 4)) < 0 || int(atoraTipStatusSearch) < 3) && atoraTipStatusSearch != 50)
                    {
                        AtoraTipGetTexPos(editChipAttachment->chipNo, frame + 0x1c4, frame + 0x1c8);
                        int atoraTipHoleTexInfoGet = AtoraTipHoleTexInfoGet(atoraAllTipGet, frame + 0x1cc);
                        *Pointer<uint32_t>(frame + 0x170) = *Pointer<uint32_t>(frame + 0x1c4);
                        *Pointer<uint32_t>(frame + 0x174) = *Pointer<uint32_t>(frame + 0x1c8);
                        *Pointer<uint32_t>(frame + 0x178) = 36;
                        *Pointer<uint32_t>(frame + 0x17c) = 37;
                        *Pointer<uint32_t>(frame + 0x160) = n12;
                        *Pointer<uint32_t>(frame + 0x164) = n13;
                        *Pointer<uint32_t>(frame + 0x168) = 36;
                        *Pointer<uint32_t>(frame + 0x16c) = 36;
                        DrawMenu2DSprite2(atoraTipHoleTexInfoGet, frame + 0x160, frame + 0x170, *Pointer<uint8_t>(frame + 0x1cc), *Pointer<uint8_t>(frame + 0x1cd), *Pointer<uint8_t>(frame + 0x1ce), alpha);
                    }
                    int n14 = (i2 << 5) + partsInfo.address;
                    if (Member(EditPartPiece, got, uint32_t(n14 + 44)))
                    {
                        AtoraTipObjectOrPerson(n12, n13, Pointer<EditPartPiece>(n14 + 36)->tipId, atoraAllTipGet, alpha);
                        if (!complete && int(editChipAttachment->npcNo) >= 0 && !AlreadyPeopleTalk(*Pointer<int16_t>(0x1da80dc), editChipAttachment->chipNo) && w.atoraTalkFrame % int(editChipAttachment->chipNo + 75) < 70)
                        {
                            *Pointer<uint32_t>(frame + 0x190) = 226;
                            *Pointer<uint32_t>(frame + 0x194) = 0;
                            *Pointer<uint32_t>(frame + 0x198) = 32;
                            *Pointer<uint32_t>(frame + 0x19c) = 22;
                            *Pointer<uint32_t>(frame + 0x180) = n12 - 9;
                            *Pointer<uint32_t>(frame + 0x184) = n13 - 7;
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
            int n15 = x + 112;
            int n16 = y + 6;
            int i3 = 0;
            for (int i4 = 0; turn(i4 < 6); i4++)
            {
                int tipId = Pointer<EditPartPiece>((i4 << 5) + partsInfo.address + 36)->tipId;
                if (tipId < 0)
                    break;
                if (tipId >= 0)
                    i3++;
            }
            Float cosf2 = cosf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(w.atoraFrame) / (160.0f + Float(i3 >> 1)));
            Float f = 6.0f * cosf2;
            int fptosi2 = fptosi(Float(n15 - 6) + f);
            int fptosi3 = fptosi(Float(n16) + 2.0f * cosf2);
            Float f2 = 128.0f + f;
            fptosi(f2);
            Float f3 = 88.0f + 3.0f * cosf2;
            fptosi(f3);
            int fptosi4 = fptosi(Float(fptosi2) + 8.0f * cosf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(w.atoraFrame) / (180.0f + Float(i3))));
            int fptosi5 = fptosi(Float(fptosi3) + 4.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(w.atoraFrame) / (140.0f + Float(i3))));
            *Pointer<uint32_t>(frame + 0x1b0) = 0;
            *Pointer<uint32_t>(frame + 0x1b4) = 40;
            *Pointer<uint32_t>(frame + 0x1b8) = 128;
            *Pointer<uint32_t>(frame + 0x1bc) = 88;
            *Pointer<uint32_t>(frame + 0x1a0) = fptosi4;
            *Pointer<uint32_t>(frame + 0x1a4) = fptosi5;
            *Pointer<uint32_t>(frame + 0x1a8) = fptosi(f2);
            *Pointer<uint32_t>(frame + 0x1ac) = fptosi(f3);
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
    DC_FUNCTION(0x219210, "AtoraPlateDrawHaichiBar__FP14EDITPARTS_INFOiii", void, AtoraPlateDrawHaichiBar, (Pointer<EditPartRecord> info, int x, int y, int alpha))
    {
        Frame<0x70> frame;
        int n = 83 - int(info->placedCount * 83) / int(info->totalCount);
        Pointer<IntRect>(frame + 0x60)->x = Float(Float::raw(0xf4)).bits;
        Member(IntRect, y, frame + 0x64) = 323 - n;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x6c) = n;
        Pointer<IntRect>(frame + 0x50)->x = x + 12;
        Member(IntRect, y, frame + 0x54) = y + 107 - n;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x5c) = n;
        DrawMenu2DSprite(world().atoraPlateTexture, frame + 0x50, frame + 0x60, alpha);
        DrawAtraBuildNum(info, x, y, alpha);
    }

    // void DrawAtoraNothing(int x, int y, int alpha): the empty plate: nine sprites from atoraPlateTexture.
    DC_FUNCTION(0x219cc0, "DrawAtoraNothing__Fiii", void, DrawAtoraNothing, (int x, int y, int alpha))
    {
        Frame<0x160> frame;
        World &w = world();
        Pointer<IntRect>(frame + 0x50)->x = Float(Float::raw(0xb8)).bits;
        Member(IntRect, y, frame + 0x54) = Float(Float::raw(0x15a)).bits;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x12)).bits;
        Pointer<IntRect>(frame + 0x40)->x = x;
        Member(IntRect, y, frame + 0x44) = y;
        Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x12)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x40, frame + 0x50, alpha);
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0xc8)).bits;
        Member(IntRect, y, frame + 0x74) = Float(Float::raw(0x15a)).bits;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x12)).bits;
        Pointer<IntRect>(frame + 0x60)->x = x + 18;
        Member(IntRect, y, frame + 0x64) = y;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xdc)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x12)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x60, frame + 0x70, alpha);
        Pointer<IntRect>(frame + 0x90)->x = Float(Float::raw(0xca)).bits;
        Member(IntRect, y, frame + 0x94) = Float(Float::raw(0x15a)).bits;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x12)).bits;
        Pointer<IntRect>(frame + 0x80)->x = x + 238;
        Member(IntRect, y, frame + 0x84) = y;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x12)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x80, frame + 0x90, alpha);
        Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0xb8)).bits;
        Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0x168)).bits;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x4)).bits;
        Pointer<IntRect>(frame + 0xa0)->x = x;
        Member(IntRect, y, frame + 0xa4) = y + 18;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x54)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0xa0, frame + 0xb0, alpha);
        Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0xca)).bits;
        Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x168)).bits;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x4)).bits;
        Pointer<IntRect>(frame + 0xc0)->x = x + 238;
        Member(IntRect, y, frame + 0xc4) = y + 18;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x54)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0xc0, frame + 0xd0, alpha);
        Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0xb8)).bits;
        Member(IntRect, y, frame + 0xf4) = Float(Float::raw(0x16c)).bits;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x12)).bits;
        Pointer<IntRect>(frame + 0xe0)->x = x;
        Member(IntRect, y, frame + 0xe4) = y + 102;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x12)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0xe0, frame + 0xf0, alpha);
        Pointer<IntRect>(frame + 0x110)->x = Float(Float::raw(0xc8)).bits;
        Member(IntRect, y, frame + 0x114) = Float(Float::raw(0x16c)).bits;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x12)).bits;
        Pointer<IntRect>(frame + 0x100)->x = x + 18;
        Member(IntRect, y, frame + 0x104) = y + 102;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0xdc)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x12)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x100, frame + 0x110, alpha);
        Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0xca)).bits;
        Member(IntRect, y, frame + 0x134) = Float(Float::raw(0x16c)).bits;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x12)).bits;
        Pointer<IntRect>(frame + 0x120)->x = x + 238;
        Member(IntRect, y, frame + 0x124) = y + 102;
        Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x12)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x120, frame + 0x130, alpha);
        Pointer<IntRect>(frame + 0x150)->x = Float(Float::raw(0x7c)).bits;
        Member(IntRect, y, frame + 0x154) = Float(Float::raw(0x1a2)).bits;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x84)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x1e)).bits;
        Pointer<IntRect>(frame + 0x140)->x = x + 64;
        Member(IntRect, y, frame + 0x144) = y + 44;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x84)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x1e)).bits;
        DrawMenu2DSprite(w.atoraPlateTexture, frame + 0x140, frame + 0x150, alpha);
    }

    // int SearchAtoraInfo(int atla): the part of the parts info (edPartsInfo) holding this Atla, or 0.
    DC_FUNCTION(0x218470, "SearchAtoraInfo__Fi", int, SearchAtoraInfo, (int atla))
    {
        World &w = world();
        int nextParts = CEditPartsInfo_GetNextParts(w.edPartsInfo, -1);
        int i = -1;
        for (;;)
        {
            if (nextParts == -1)
                return 0;
            loopTurned();
            i++;
            if (atla == i)
                return CEditPartsInfo_GetPartsInfo(w.edPartsInfo, nextParts);
            nextParts = CEditPartsInfo_GetNextParts(w.edPartsInfo, nextParts);
        }
    }

    // int AtoraAllTipGet(int atla): whether every tip of this Atla is found.
    DC_FUNCTION(0x218500, "AtoraAllTipGet__Fi", int, AtoraAllTipGet, (int atla))
    {
        int partsInfo, n, i;
        Pointer<EditPartPiece> editPartPiece;
        partsInfo = CEditPartsInfo_GetPartsInfo(world().edPartsInfo, atla);
        if (!partsInfo)
            return 0;
        n = 1;
        i = 0;
        for (;;)
        {
            if (i >= 6)
                goto L1;
            loopTurned();
            editPartPiece = Pointer<EditPartPiece>(partsInfo + (i << 5) + 36);
            if (!editPartPiece)
                goto L1;
            if (int(editPartPiece->tipId) >= 0 && !editPartPiece->got)
                break;
            i++;
        }
        n = 0;
    L1:
        return n;
    }

    // int AtoraCompOrEvent(EDITPARTS_INFO *): whether the part's Atla is complete or tied to an event.
    DC_FUNCTION(0x218610, "AtoraCompOrEvent__FP14EDITPARTS_INFO", int, AtoraCompOrEvent, (Pointer<EditPartRecord> a0))
    {
        int editAtraPartsData = GetEditAtraPartsData(int16_t(menuAtoraSel().village), a0->partNo);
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
                int n4 = a0.address + (i << 5);
                int tipId = Pointer<EditPartPiece>(n4 + 36)->tipId;
                if (tipId >= 40 && int(Member(EditPartPiece, person, uint32_t(n4 + 64))) >= 0 && !AlreadyPeopleTalk(int16_t(menuAtoraSel().village), tipId))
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
        World &w = world();
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x293e60);
        int n = a1 + 8;
        int totalCount = a0->totalCount;
        int n2;
        if (int(totalCount - a0->placedCount) / 10 > 0)
            n2 = n + 24;
        else
            n2 = n + 12;
        int n3;
        if (totalCount / 10 > 0)
            n3 = n2 + 24;
        else
            n3 = n2 + 12;
        int drawMenuNumber = DrawMenuNumber(totalCount, n3, a2 + 5, w.stayTexture, frame + 0x50, 1, a3);
        int y = Member(ScreenRect, y, frame + 0x54);
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x78)).bits;
        Member(IntRect, y, frame + 0x74) = y;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0x60)->x = drawMenuNumber - 10;
        Member(IntRect, y, frame + 0x64) = a2 + 5;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0xc)).bits;
        DrawMenu2DSprite(w.stayTexture, frame + 0x60, frame + 0x70, a3);
        DrawMenuNumber(a0->totalCount - a0->placedCount, drawMenuNumber - 7, a2 + 5, w.stayTexture, frame + 0x50, 1, a3);
    }
}
