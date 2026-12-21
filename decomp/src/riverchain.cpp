// The town editor's river check (CEditArea::CheckRiverChain): whether a square's water (river parts) reaches the
// target square, by a flood over the 16x16 grid. The kind of part last looked at (and its first-call flag) left guest
// RAM for the native world (world.h: riverPartExtra...); this routine is their only reader and writer. The grid's
// visited marks (this + 0x1C28, a word a square) stay in guest memory.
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

    DC_ROUTINE(0x16fd00, "CheckRiverChain__9CEditAreaFiiii", calls, v0) { riverChain(call, call.from); }
    DC_RESUMES(0x16fd00, 0x16fdc0, 0x16fe30, 0x16fe60, 0x16fe90, 0x16fec0);

    // CEditArea::PickUpPoly(CCPoly *, CBoxVu0): it calls CEditArea::GetPos, CEditArea::PickUpPoly.
    DC_ROUTINE(0x16fa70, "PickUpPoly__9CEditAreaFP6CCPoly7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16fac0: goto L16fac0;
        case 0x16fae8: goto L16fae8;
        case 0x16fb2c: goto L16fb2c;
        default: break;
        }
        call.open(0xa0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(call.sp() + 0x80);
        f[12] = word(call, call.sp() + 0x70);
        f[13] = word(call, call.sp() + 0x74);
        f[14] = word(call, call.sp() + 0x78);
        if (call.callGuest(8, 0x16d880, 0x16fac0)) // CEditArea::GetPos
            return;
    L16fac0:
        r[18].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x80));
        r[20].ud[0] = sx(call.sp() + 0x88);
        r[19].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[20].uw[0]));
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x80);
        f[12] = word(call, call.sp() + 0x60);
        f[13] = word(call, call.sp() + 0x64);
        f[14] = word(call, call.sp() + 0x68);
        if (call.callGuest(8, 0x16d880, 0x16fae8)) // CEditArea::GetPos
            return;
    L16fae8:
        r[3].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x80));
        r[4].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[20].uw[0]));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[18].uw[0] - 0x1;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[19].uw[0] - 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = (r[3].uw[0] - r[18].uw[0]) + 0x2;
        r[2].ud[0] = sx((r[4].uw[0] - r[19].uw[0]) + 0x2);
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x16f730, 0x16fb2c)) // CEditArea::PickUpPoly
            return;
    L16fb2c:
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x16fa70, 0x16fac0, 0x16fae8, 0x16fb2c);

    // CEditArea::ChainWorkClear(): a leaf (no calls).
    DC_ROUTINE(0x16fca0, "ChainWorkClear__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x16fcb8: goto L16fcb8;
        case 0x16fcac: goto L16fcac;
        default: break;
        }
        r[6] = {};
        goto L16fce0;
        for (;;)
        {
        L16fcac:
            r[7] = {};
            goto L16fcd0;
            for (;;)
            {
            L16fcb8:
                r[5].ud[0] = sx((r[6].uw[0] << 6) + r[4].uw[0]);
                r[3].ud[0] = sx((r[7].uw[0] << 2) + r[5].uw[0]);
                word(call, r[3].uw[0] + 0x1c28) = 0;
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L16fcd0:
                r[3].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16fcb8))
                    return;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L16fce0:
            r[3].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x16fcac))
                return;
        }
        return;
    }
    DC_RESUMES(0x16fca0, 0x16fcb8, 0x16fcac);

    // CEditArea::DrawGrid(): it calls CEditArea::RemakeGrid, CFrame::SetPosition, MGDraw.
    DC_ROUTINE(0x16fef0, "DrawGrid__9CEditAreaFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16ff38: goto L16ff38;
        case 0x16ffa0: goto L16ffa0;
        case 0x16ffac: goto L16ffac;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        DC_FIELD(CEditArea, gridRemakeFrames, call.ram, r[4].uw[0]) = DC_FIELD(CEditArea, gridRemakeFrames, call.ram, r[4].uw[0]) - 0x1;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, gridChanged, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            DC_FIELD(CEditArea, gridRemakeFrames, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(CEditArea, gridRemakeFrames, call.ram, r[16].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x16ecf0, 0x16ff38)) // CEditArea::RemakeGrid
                return;
        L16ff38:
            r[2].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
                goto L16ff64;
            DC_FIELD(CFrame, attr.boxTest, call.ram, r[2].uw[0]) = static_cast<uint8_t>(0);
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                DC_FIELD(CFrame, attr.boxTest, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
        }
    L16ff64:
        DC_FIELD(CEditArea, gridChanged, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, gridRemakeFrames, call.ram, r[16].uw[0]));
        if (sd(r[2].ud[0]) < 0)
        {
            DC_FIELD(CEditArea, gridRemakeFrames, call.ram, r[16].uw[0]) = 0;
        }
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = DC_FIELD(CEditArea, offsetX, call.ram, r[16].uw[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = DC_FIELD(CEditArea, offsetY, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CEditArea, offsetZ, call.ram, r[16].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = f[0];
        r[4].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x127ee0, 0x16ffa0)) // CFrame::SetPosition
            return;
    L16ffa0:
        r[4].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x12ed80, 0x16ffac)) // MGDraw
            return;
    L16ffac:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16fef0, 0x16ff38, 0x16ffa0, 0x16ffac);

    // CEditArea::GetPartsRect(CRect<i> &, int *, int): it calls CEditArea::GetPartsID.
    DC_ROUTINE(0x16fb50, "GetPartsRect__9CEditAreaFR8CRect<i>Pii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16fbc0: goto L16fbc0;
        case 0x16fbf8: goto L16fbf8;
        case 0x16fba0: goto L16fba0;
        case 0x16fb94: goto L16fb94;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = {};
        r[16].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[5].uw[0]));
        goto L16fc58;
        for (;;)
        {
        L16fb94:
            r[17].ud[0] = sx(DC_FIELD(IntRect, y, call.ram, r[21].uw[0]));
            goto L16fc3c;
        L16fba0:
            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = r[22];
                r[5] = r[16];
                r[6] = r[17];
                if (call.callGuest(8, 0x16db50, 0x16fbc0)) // CEditArea::GetPartsID
                    return;
            L16fbc0:
                if (sd(r[2].ud[0]) >= 0)
                {
                    if (r[18].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(r[20].uw[0] + (r[18].uw[0] << 2));
                        word(call, r[3].uw[0]) = r[2].uw[0];
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                        goto L16fc38;
                    }
                    r[4] = {};
                    r[5] = {};
                    goto L16fc14;
                    for (;;)
                    {
                    L16fbf8:
                        r[3].ud[0] = sx(word(call, r[20].uw[0] + (r[5].uw[0] << 2)));
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 1;
                        }
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L16fc14:
                        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x16fbf8))
                            return;
                    }
                    if (r[4].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(r[20].uw[0] + (r[18].uw[0] << 2));
                        word(call, r[3].uw[0]) = r[2].uw[0];
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    }
                }
            L16fc38:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L16fc3c:
                r[3].ud[0] = sx(DC_FIELD(IntRect, y, call.ram, r[21].uw[0]));
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[3].uw[0] + DC_FIELD(IntRect, h, call.ram, r[21].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x16fba0))
                        return;
                    goto L16fba0;
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L16fc58:
            r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[21].uw[0]));
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[21].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x16fb94))
                return;
        }
        r[2] = r[18];
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x16fb50, 0x16fbc0, 0x16fbf8, 0x16fba0, 0x16fb94);
}
