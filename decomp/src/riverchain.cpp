// The town editor's river check (CEditArea::CheckRiverChain): whether a square's water (river parts) reaches the
// target square, by a flood over the 16x16 grid. The kind of part last looked at (and its first-call flag) left guest
// RAM for the native world (world.h: riverPartExtra...); this routine is their only reader and writer. The grid's
// visited marks (this + 0x1C28, a word a square) stay in guest memory.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    DC_FUNCTION(0x16fd00, "CheckRiverChain__9CEditAreaFiiii", int, CEditArea_CheckRiverChain, (int self, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        if (a1 >= 0 && a2 >= 0 && a1 < 16 && a2 < 16 && !*Pointer<uint32_t>(a2 * 4 + (a1 * 64 + self) + 7208))
        {
            *Pointer<uint32_t>(a2 * 4 + (a1 * 64 + self) + 7208) = 1;
            if (!w.riverPartStarted)
            {
                w.riverPartExtra = 0;
                w.riverPartStarted = 1;
            }
            w.riverPartExtra = CEditArea_GetPartsExtra(self, a1, a2);
            int riverPartExtra = w.riverPartExtra;
            if (riverPartExtra == 2 || riverPartExtra == 3 || riverPartExtra == 5)
            {
                if ((a1 != a3 || a2 != a4) && !CEditArea_CheckRiverChain(self, a1 - 1, a2, a3, a4) && !CEditArea_CheckRiverChain(self, a1 + 1, a2, a3, a4) && !CEditArea_CheckRiverChain(self, a1, a2 - 1, a3, a4))
                    return CEditArea_CheckRiverChain(self, a1, a2 + 1, a3, a4) != 0;
                return 1;
            }
        }
        return 0;
    }

    // CEditArea::PickUpPoly(CCPoly *, CBoxVu0): it calls CEditArea::GetPos, CEditArea::PickUpPoly.
    DC_FUNCTION(0x16fa70, "PickUpPoly__9CEditAreaFP6CCPoly7CBoxVu0", int, CEditArea_PickUpPoly2, (int self, int a1, int a2))
    {
        Frame<0xa0> frame;
        Pointer<IntVector> intVector(frame + 0x80);
        Pointer<IntRect> intRect(frame + 0x90);
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(a2);
        *Pointer<Quad>(frame + 0x60 + 16) = quad;
        CEditArea_GetPos(self, intVector, asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
        int x4 = intVector->x;
        int z = intVector->z;
        CEditArea_GetPos(self, intVector, asFloat(*Pointer<uint32_t>(frame + 0x60)), asFloat(*Pointer<uint32_t>(frame + 0x64)), asFloat(*Pointer<uint32_t>(frame + 0x68)));
        int x5 = intVector->x;
        int z2 = intVector->z;
        intRect->x = x4 - 1;
        intRect->y = z - 1;
        intRect->w = x5 - x4 + 2;
        intRect->h = z2 - z + 2;
        return CEditArea_PickUpPoly(self, a1, intRect);
    }

    // CEditArea::ChainWorkClear(): a leaf (no calls).
    DC_FUNCTION(0x16fca0, "ChainWorkClear__9CEditAreaFv", void, CEditArea_ChainWorkClear, (int self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
                *Pointer<uint32_t>(i2 * 4 + (i * 64 + self) + 7208) = 0;
        }
    }

    // CEditArea::DrawGrid(): it calls CEditArea::RemakeGrid, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x16fef0, "DrawGrid__9CEditAreaFv", void, CEditArea_DrawGrid, (Pointer<CEditArea> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        self->gridRemakeFrames--;
        if (self->gridChanged)
            self->gridRemakeFrames = 2;
        if (self->gridRemakeFrames > 0)
        {
            CEditArea_RemakeGrid(self);
            Pointer<CFrame> gridFrame = self->gridFrame;
            if (gridFrame)
                gridFrame->attr.boxTest = 0;
        }
        else
        {
            Pointer<CFrame> gridFrame = self->gridFrame;
            if (gridFrame)
                gridFrame->attr.boxTest = 1;
        }
        self->gridChanged = 0;
        if (self->gridRemakeFrames < 0)
            self->gridRemakeFrames = 0;
        vector->x = self->offsetX;
        vector->y = self->offsetY;
        vector->z = self->offsetZ;
        CFrame_SetPosition(self->gridFrame, vector);
        MGDraw(self->gridFrame);
    }

    // CEditArea::GetPartsRect(CRect<i> &, int *, int): it calls CEditArea::GetPartsID.
    DC_FUNCTION(0x16fb50, "GetPartsRect__9CEditAreaFR8CRect<i>Pii", int, CEditArea_GetPartsRect, (int self, Pointer<IntRect> a1, int a2, int a3))
    {
        int i = 0;
        for (int x4 = a1->x; turn(x4 < a1->x + a1->w); x4++)
        {
            for (int y4 = a1->y; turn(y4 < a1->y + a1->h); y4++)
            {
                if (i >= a3)
                    break;
                int partsID = CEditArea_GetPartsID(self, x4, y4);
                if (partsID >= 0)
                {
                    if (!i)
                    {
                        *Pointer<uint32_t>(a2 + i * 4) = partsID;
                        i++;
                    }
                    else
                    {
                        int n = 0;
                        for (int i2 = 0; turn(i2 < i); i2++)
                        {
                            if (partsID == *Pointer<uint32_t>(a2 + i2 * 4))
                                n = 1;
                        }
                        if (!n)
                        {
                            *Pointer<uint32_t>(a2 + i * 4) = partsID;
                            i++;
                        }
                    }
                }
            }
        }
        return i;
    }
}
