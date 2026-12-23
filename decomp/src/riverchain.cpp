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

    DC_FUNCTION(0x16fd00, "CheckRiverChain__9CEditAreaFiiii", int, CEditArea_CheckRiverChain, (Pointer<CEditArea> self, int width, int height, int goalX, int goalY))
    {
        World &w = world();
        if (width >= 0 && height >= 0 && width < 16 && height < 16 && !self->riverChecked[width][height])
        {
            self->riverChecked[width][height] = 1;
            if (!w.riverPartStarted)
            {
                w.riverPartExtra = 0;
                w.riverPartStarted = 1;
            }
            w.riverPartExtra = CEditArea_GetPartsExtra(self, width, height);
            if (w.riverPartExtra == 2 || w.riverPartExtra == 3 || w.riverPartExtra == 5)
            {
                if ((width != goalX || height != goalY) && !CEditArea_CheckRiverChain(self, width - 1, height, goalX, goalY) && !CEditArea_CheckRiverChain(self, width + 1, height, goalX, goalY) && !CEditArea_CheckRiverChain(self, width, height - 1, goalX, goalY))
                    return CEditArea_CheckRiverChain(self, width, height + 1, goalX, goalY) != 0;
                return 1;
            }
        }
        return 0;
    }

    // CEditArea::PickUpPoly(CCPoly *, CBoxVu0): it calls CEditArea::GetPos, CEditArea::PickUpPoly.
    DC_FUNCTION(0x16fa70, "PickUpPoly__9CEditAreaFP6CCPoly7CBoxVu0", int, CEditArea_PickUpPoly2, (Pointer<CEditArea> self, int collisionPoly, int boxCorners))
    {
        Frame<0xa0> frame;
        Pointer<uint32_t> values(frame + 0x60);
        Pointer<IntVector> cell(frame + 0x80);
        Quad quad = *Pointer<Quad>(boxCorners + 16);
        *values.as<Quad>() = *Pointer<Quad>(boxCorners);
        *Pointer<Quad>(values.address + 16) = quad;
        CEditArea_GetPos(self, cell, asFloat(values[4]), asFloat(values[5]), asFloat(values[6]));
        int x = cell->x;
        int z = cell->z;
        CEditArea_GetPos(self, cell, asFloat(values[0]), asFloat(values[1]), asFloat(values[2]));
        int x2 = cell->x;
        return CEditArea_PickUpPoly(self, collisionPoly, Rect(x - 1, z - 1, x2 - x + 2, cell->z - z + 2));
    }

    // CEditArea::ChainWorkClear(): a leaf (no calls).
    DC_FUNCTION(0x16fca0, "ChainWorkClear__9CEditAreaFv", void, CEditArea_ChainWorkClear, (Pointer<CEditArea> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
                self->riverChecked[i][i2] = 0;
        }
    }

    // CEditArea::DrawGrid(): it calls CEditArea::RemakeGrid, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x16fef0, "DrawGrid__9CEditAreaFv", void, CEditArea_DrawGrid, (Pointer<CEditArea> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> position(frame + 0x20);
        self->gridRemakeFrames--;
        if (self->gridChanged)
            self->gridRemakeFrames = 2;
        if (self->gridRemakeFrames > 0)
        {
            CEditArea_RemakeGrid(self);
            if (self->gridFrame)
                self->gridFrame->attr.boxTest = 0;
        }
        else
        {
            if (self->gridFrame)
                self->gridFrame->attr.boxTest = 1;
        }
        self->gridChanged = 0;
        if (self->gridRemakeFrames < 0)
            self->gridRemakeFrames = 0;
        position->x = self->offsetX;
        position->y = self->offsetY;
        position->z = self->offsetZ;
        CFrame_SetPosition(self->gridFrame, position);
        MGDraw(self->gridFrame);
    }

    // CEditArea::GetPartsRect(CRect<i> &, int *, int): it calls CEditArea::GetPartsID.
    DC_FUNCTION(0x16fb50, "GetPartsRect__9CEditAreaFR8CRect<i>Pii", int, CEditArea_GetPartsRect, (Pointer<CEditArea> self, Pointer<IntRect> intRect, Pointer<int> parts, int maxParts))
    {
        int count = 0;
        for (int width = intRect->x; turn(width < intRect->x + intRect->w); width++)
        {
            for (int height = intRect->y; turn(height < intRect->y + intRect->h); height++)
            {
                if (count >= maxParts)
                    break;
                int partsID = CEditArea_GetPartsID(self, width, height);
                if (partsID >= 0)
                {
                    if (!count)
                    {
                        parts[count] = partsID;
                        count++;
                    }
                    else
                    {
                        int flag = 0;
                        for (int i = 0; turn(i < count); i++)
                        {
                            if (partsID == parts[i])
                                flag = 1;
                        }
                        if (!flag)
                        {
                            parts[count] = partsID;
                            count++;
                        }
                    }
                }
            }
        }
        return count;
    }
}
