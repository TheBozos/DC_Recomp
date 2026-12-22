// The town editor's river check (CEditArea::CheckRiverChain): whether a square's water (river parts) reaches the
// target square, by a flood over the 16x16 grid. The kind of part last looked at (and its first-call flag) left guest
// RAM for the native world (world.h: riverPartExtra...); this routine is their only reader and writer. The grid's
// visited marks (this + 0x1C28, a word a square) stay in guest memory.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kSelf = 0x16fd00, kGetPartsExtra = 0x16de90;
        constexpr std::initializer_list<Call::Save> kSaves = {
            {31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

        // int CEditArea::CheckRiverChain(int x, int z, int toX, int toZ), one level: 0 off the grid or already
        // visited; the square marked; its part's kind (GetPartsExtra) a river's (2, 3 or 5), else 0; 1 at the target;
        // else whether a neighbour (x - 1, x + 1, z - 1, z + 1, in that order) reaches it. s4 this, s3 x, s2 z, s1 toX,
        // s0 toZ.
        void riverChain(const Call &call, uint32_t from)
        {
            auto &r = call.ctx->r;
            bool recursed = false; // the generated code's (Call::recursedReturn)
            World &w = world();
            switch (from)
            {
            case 0x16fdc0: goto got;
            case 0x16fe30: goto left;
            case 0x16fe60: goto right;
            case 0x16fe90: goto up;
            case 0x16fec0: goto down;
            default: break;
            }
            call.open(0x60, kSaves);
            r[20] = r[4], r[19] = r[5], r[18] = r[6], r[17] = r[7], r[16] = r[8];
            if (sd(r[19].ud[0]) < 0 || sd(r[18].ud[0]) < 0)
                goto none;
            r[1].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto none;
            r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                goto none;
            r[3].ud[0] = sx((r[19].uw[0] << 6) + r[20].uw[0]);
            r[2].ud[0] = sx((r[18].uw[0] << 2) + r[3].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x1c28);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1c28));
            if (r[2].ud[0] != 0)
                goto none;
            r[3].ud[0] = 1;
            word(call, r[4].uw[0]) = 1;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.riverPartStarted)));
            if (r[2].ud[0] == 0)
            {
                w.riverPartExtra = 0;
                w.riverPartStarted = 1;
            }
            r[4] = r[20], r[5] = r[19], r[6] = r[18];
            if (call.callGuest(8, kGetPartsExtra, 0x16fdc0))
                return;
        got:
            w.riverPartExtra = static_cast<int32_t>(r[2].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(w.riverPartExtra));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != 2)
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != 3)
                {
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != 5)
                        goto none;
                }
            }
            if (!(r[19].ud[0] == r[17].ud[0] && r[18].ud[0] == r[16].ud[0]))
            {

                r[5].ud[0] = sx(r[19].uw[0] - 1);
                r[4] = r[20], r[6] = r[18], r[7] = r[17], r[8] = r[16];
                recursed = true;
                if (call.callSite(8, kSelf, 0x16fe30))
                    return;
                riverChain(call, 0);
                if (call.left())
                    return;
                if (call.recursionReturned(0x16fe30))
                    return;
            left:
                if (r[2].ud[0] == 0)
                {
                    r[5].ud[0] = sx(r[19].uw[0] + 1);
                    r[4] = r[20], r[6] = r[18], r[7] = r[17], r[8] = r[16];
                    recursed = true;
                    if (call.callSite(8, kSelf, 0x16fe60))
                        return;
                    riverChain(call, 0);
                    if (call.left())
                        return;
                    if (call.recursionReturned(0x16fe60))
                        return;
                right:
                    if (r[2].ud[0] == 0)
                    {
                        r[6].ud[0] = sx(r[18].uw[0] - 1);
                        r[4] = r[20], r[5] = r[19], r[7] = r[17], r[8] = r[16];
                        recursed = true;
                        if (call.callSite(8, kSelf, 0x16fe90))
                            return;
                        riverChain(call, 0);
                        if (call.left())
                            return;
                        if (call.recursionReturned(0x16fe90))
                            return;
                    up:
                        if (r[2].ud[0] == 0)
                        {
                            r[6].ud[0] = sx(r[18].uw[0] + 1);
                            r[4] = r[20], r[5] = r[19], r[7] = r[17], r[8] = r[16];
                            recursed = true;
                            if (call.callSite(8, kSelf, 0x16fec0))
                                return;
                            riverChain(call, 0);
                            if (call.left())
                                return;
                            if (call.recursionReturned(0x16fec0))
                                return;
                        down:
                            r[3].ud[0] = r[2].ud[0] == 0 ? 0 : 1;
                            r[2] = r[3];
                            goto out;
                        none:
                            r[2] = r[0];
                            goto out;
                        }
                    }
                }
            }
            r[2].ud[0] = 1;
        out:
            call.close(0x60, kSaves);
            call.recursedReturn(recursed, {0x16fe30, 0x16fe60, 0x16fe90, 0x16fec0});
        }
    }

    DC_FUNCTION(0x16fd00, "CheckRiverChain__9CEditAreaFiiii", int, CEditArea_CheckRiverChain, (int self, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        if (a1 >= 0 && a2 >= 0 && a1 < 16 && a2 < 16)
        {
            int n = (a2 << 2) + ((a1 << 6) + self);
            int n2 = n + 7208;
            if (!*Pointer<uint32_t>(n + 7208))
            {
                *Pointer<uint32_t>(n2) = 1;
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
        }
        return 0;
    }

    // CEditArea::PickUpPoly(CCPoly *, CBoxVu0): it calls CEditArea::GetPos, CEditArea::PickUpPoly.
    DC_FUNCTION(0x16fa70, "PickUpPoly__9CEditAreaFP6CCPoly7CBoxVu0", int, CEditArea_PickUpPoly2, (int self, int a1, int a2))
    {
        Frame<0xa0> frame;
        int n = frame + 0x60;
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a2);
        *Pointer<Quad>(n + 16) = quad;
        CEditArea_GetPos(self, frame + 0x80, asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
        int x = Pointer<IntVector>(frame + 0x80)->x;
        int n2 = frame + 0x88;
        int z = Member(IntVector, z, uint32_t(n2));
        CEditArea_GetPos(self, frame + 0x80, asFloat(*Pointer<uint32_t>(frame + 0x60)), asFloat(*Pointer<uint32_t>(frame + 0x64)), asFloat(*Pointer<uint32_t>(frame + 0x68)));
        int x2 = Pointer<IntVector>(frame + 0x80)->x;
        int z2 = Member(IntVector, z, uint32_t(n2));
        Pointer<IntRect>(frame + 0x90)->x = x - 1;
        Member(IntRect, y, frame + 0x94) = z - 1;
        Member(IntRect, w, frame + 0x98) = x2 - x + 2;
        Member(IntRect, h, frame + 0x9c) = z2 - z + 2;
        return CEditArea_PickUpPoly(self, a1, frame + 0x90);
    }

    // CEditArea::ChainWorkClear(): a leaf (no calls).
    DC_FUNCTION(0x16fca0, "ChainWorkClear__9CEditAreaFv", void, CEditArea_ChainWorkClear, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            for (int i2 = 0; turn(i2 < 16); i2++)
                *Pointer<uint32_t>((i2 << 2) + ((i << 6) + self) + 7208) = 0;
            i++;
        }
    }

    // CEditArea::DrawGrid(): it calls CEditArea::RemakeGrid, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x16fef0, "DrawGrid__9CEditAreaFv", void, CEditArea_DrawGrid, (Pointer<CEditArea> self))
    {
        Frame<0x30> frame;
        self->gridRemakeFrames--;
        if (self->gridChanged)
            self->gridRemakeFrames = 2;
        if (int(self->gridRemakeFrames) > 0)
        {
            CEditArea_RemakeGrid(self);
            Pointer<CFrame> gridFrame(self->gridFrame);
            if (gridFrame)
                gridFrame->attr.boxTest = 0;
        }
        else
        {
            Pointer<CFrame> gridFrame2(self->gridFrame);
            if (gridFrame2)
                gridFrame2->attr.boxTest = 1;
        }
        self->gridChanged = 0;
        if (int(self->gridRemakeFrames) < 0)
            self->gridRemakeFrames = 0;
        Pointer<FVector>(frame + 0x20)->x = self->offsetX;
        Member(FVector, y, frame + 0x24) = self->offsetY;
        Member(FVector, z, frame + 0x28) = self->offsetZ;
        CFrame_SetPosition(self->gridFrame, frame + 0x20);
        MGDraw(self->gridFrame);
    }

    // CEditArea::GetPartsRect(CRect<i> &, int *, int): it calls CEditArea::GetPartsID.
    DC_FUNCTION(0x16fb50, "GetPartsRect__9CEditAreaFR8CRect<i>Pii", int, CEditArea_GetPartsRect, (int self, Pointer<IntRect> a1, int a2, int a3))
    {
        int i = 0;
        int x = a1->x;
        int partsID;
        int n;
        int i2;
        for (;;)
        {
            if (x >= int(a1->x + a1->w))
                return i;
            loopTurned();
            for (int y = a1->y; turn(y < int(a1->y + a1->h)); y++)
            {
                if (i >= a3)
                    break;
                partsID = CEditArea_GetPartsID(self, x, y);
                if (partsID >= 0)
                {
                    if (!i)
                    {
                        *Pointer<uint32_t>(a2 + (i << 2)) = partsID;
                        i++;
                    }
                    else
                    {
                        n = 0;
                        for (i2 = 0; turn(i2 < i); i2++)
                        {
                            if (partsID == *Pointer<uint32_t>(a2 + (i2 << 2)))
                                n = 1;
                        }
                        if (!n)
                        {
                            *Pointer<uint32_t>(a2 + (i << 2)) = partsID;
                            i++;
                        }
                    }
                }
            }
            x++;
        }
    }
}
