// The town editor's part cursor (CEditGround::DrawPartsCursor): the part held drawn where it would go, the cursor
// eased towards it. A word it sets once (-1, never read) and its flag left guest RAM for the native world (world.h:
// partsCursor...); this routine is their only reader and writer.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"
#include "bozo/runtime_api.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kCopyVector = 0x121830, kGetArea = 0x1a16b0, kGetWidth = 0x19aa20, kGetHeight = 0x19aa80,
                           kCheckAreaRect = 0x16f140, kGridPos = 0x16d880, kCheckParts = 0x16f200,
                           kSearchPartsID = 0x16ebe0, kCheckDelete = 0x1a5b20, kPartsInfo = 0x199fd0,
                           kSnapPos = 0x16d920, kUnitSize = 0x170200, kGetColor = 0x12dd30, kGetMatrix = 0x12dcb0,
                           kSetColor = 0x12dd00, kSetMatrix = 0x12dc20, kCursorDraw = 0x1a5cb0, kSearchFrame = 0x128700,
                           kSetPos = 0x127ee0, kSetRot = 0x128dc0, kDraw = 0x12ed80;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // f12-f14: the position at s1.
        void position(const Call &call)
        {
            const uint32_t p = call.ctx->r[17].uw[0];
            call.ctx->fu[12] = word(call, p), call.ctx->fu[13] = word(call, p + 4), call.ctx->fu[14] = word(call, p + 8);
        }

        // The editor's entry for part `index` (this + index * 0x1A0, as the original's shifts make it).
        uint32_t entry(const Call &call, int reg)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(r[reg].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] - r[reg].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            return r[2].uw[0] << 5;
        }

        // An odd size: the position moved half a unit (GetUnitSize's in f0) along the axis at s1 + off.
        void halfUnit(const Call &call, uint32_t off)
        {
            auto &fu = call.ctx->fu;
            call.ctx->r[2].ud[0] = 0x3f000000;
            fu[1] = 0x3f000000;
            fu[1] = bozo::fmul(call.ctx, fu[1], fu[0]);
            fu[0] = word(call, call.ctx->r[17].uw[0] + off);
            fu[0] = bozo::fadd(call.ctx, fu[0], fu[1]);
            word(call, call.ctx->r[17].uw[0] + off) = fu[0];
        }

        // The cursor's axis at s0 + off eased towards the target's (sp + 0x1A0 + off): there when under 1, else an
        // eighth of the way.
        void ease(const Call &call, uint32_t off)
        {
            auto &fu = call.ctx->fu;
            auto &r = call.ctx->r;
            const uint32_t at = r[16].uw[0] + off;
            fu[3] = word(call, call.sp() + 0x1a0 + off);
            fu[0] = word(call, at);
            fu[2] = bozo::fsub(call.ctx, fu[3], fu[0]);
            fu[0] = 0;
            bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[2], fu[0]));
            fu[1] = bozo::fcond(call.ctx) ? fu[2] ^ 0x80000000u : fu[2];
            r[3].ud[0] = 0x3f800000;
            fu[0] = 0x3f800000;
            bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[1], fu[0]));
            if (bozo::fcond(call.ctx))
            {
                word(call, at) = fu[3];
                return;
            }
            fu[1] = word(call, at);
            r[3].ud[0] = 0x41000000;
            fu[0] = 0x41000000;
            fu[0] = bozo::fdiv(call.ctx, fu[2], fu[0]);
            fu[0] = bozo::fadd(call.ctx, fu[1], fu[0]);
            word(call, at) = fu[0];
        }

        // Odd (the original's remainder of 2, negative kept negative): 1.
        uint64_t odd(uint64_t v)
        {
            uint64_t m = v & 1;
            if (sd(v) < 0 && m != 0)
                m = sx(static_cast<uint32_t>(m) - 2);
            return m;
        }
    }

    // void CEditGround::DrawPartsCursor(int part, float *pos, float *cursor, int place, float *at, int area): for a
    // part (0..23) over an area of the editor (GetArea at pos), placeable there (CheckAreaRect): pos snapped to the
    // grid (half a unit more for an odd size), lifted 5; the part drawn there (its colour and matrix kept when it
    // cannot be placed: the 0x26AE80 colour), the cursor (CPartsCursor::Draw) when the area is the one shown; the
    // cursor eased towards pos + 50 up. In any other case the cursor is set to pos. Then the part's model (its frame
    // named 0x29B428 kept at 2 while a house's is drawn) moved to `at` and drawn. s2 this, s6 part, s1 pos, s0 cursor,
    // s5 place, s3 the area, s4 the part's data, fp its height, s7 the part under the cursor.
    DC_ROUTINE(0x1a3f30, "DrawPartsCursor__11CEditGroundFiPfPfiPfi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &wd = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
            {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto sp = [&] { return call.sp(); };
        const auto arg = [&](uint32_t off) { return sx(word(call, sp() + off)); };
        switch (call.from)
        {
        case 0x1a3fb8:
        case 0x1a3ff0:
        case 0x1a4080: goto done;
        case 0x1a3fd8: goto area;
        case 0x1a4034: goto width;
        case 0x1a4044: goto height;
        case 0x1a4068: goto placeable;
        case 0x1a40a4: goto gridded;
        case 0x1a40c4: goto checked;
        case 0x1a40e0: goto searched;
        case 0x1a4110: goto deletable;
        case 0x1a4170: goto informed;
        case 0x1a41a4: goto snapped;
        case 0x1a421c: goto wide;
        case 0x1a4268: goto deep;
        case 0x1a4298: goto colourKept;
        case 0x1a42a8: goto matrixKept;
        case 0x1a42c4: goto coloured;
        case 0x1a42dc: goto unsized;
        case 0x1a42e8: goto sized;
        case 0x1a432c: goto cursorDrawn;
        case 0x1a4340: goto colourBack;
        case 0x1a4350: goto restored;
        case 0x1a4378: goto target;
        case 0x1a4538: goto framed;
        case 0x1a458c: goto moved;
        case 0x1a459c: goto placed;
        case 0x1a45b8: goto turned;
        case 0x1a45c4: goto drawn;
        default: break;
        }
        call.open(0x1b0, saves);
        r[18] = r[4], r[22] = r[5], r[17] = r[6], r[16] = r[7], r[21] = r[8];
        word(call, sp() + 0xd0) = r[9].uw[0];
        word(call, sp() + 0xcc) = r[10].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(wd.partsCursorStarted)));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            wd.partsCursorWord = -1;
            r[2].ud[0] = 1;
            wd.partsCursorStarted = 1;
        }
        if (sd(r[22].ud[0]) < 0 || (r[2].ud[0] = sd(r[22].ud[0]) < 24 ? 1 : 0) == 0)
        {
            r[4] = r[16], r[5] = r[17];
            if (call.callGuest(8, kCopyVector, 0x1a3fb8)) // no part: the cursor at pos
                return;
            goto done;
        }
        r[4] = r[18];
        position(call);
        if (call.callGuest(8, kGetArea, 0x1a3fd8))
            return;
    area:
        if (sd(r[2].ud[0]) < 0)
        {
            r[4] = r[16], r[5] = r[17];
            if (call.callGuest(8, kCopyVector, 0x1a3ff0))
                return;
            goto done;
        }
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[19].ud[0] = sx(word(call, r[2].uw[0] + 4));
        r[3].ud[0] = sx(entry(call, 22));
        r[1].ud[0] = sx(r[18].uw[0] + 0x10000);
        r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5f30));
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[20];
        if (call.callGuest(8, kGetWidth, 0x1a4034))
            return;
    width:
        word(call, sp() + 0xac) = r[2].uw[0];
        r[4] = r[20];
        if (call.callGuest(8, kGetHeight, 0x1a4044))
            return;
    height:
        r[30] = r[2];
        r[4] = r[19];
        position(call);
        r[5].ud[0] = arg(0xac);
        r[6] = r[30];
        if (call.callGuest(8, kCheckAreaRect, 0x1a4068))
            return;
    placeable:
        if (r[2].ud[0] == 0)
        {
            r[4] = r[16], r[5] = r[17];
            if (call.callGuest(8, kCopyVector, 0x1a4080))
                return;
            goto done;
        }
        r[4] = r[19];
        r[5].ud[0] = sx(sp() + 0xf0);
        position(call);
        if (call.callGuest(8, kGridPos, 0x1a40a4))
            return;
    gridded:
        r[4] = r[19], r[5] = r[20];
        position(call);
        r[6] = r[21];
        if (call.callGuest(8, kCheckParts, 0x1a40c4))
            return;
    checked:
        r[21] = r[2];
        r[4] = r[19];
        position(call);
        if (call.callGuest(8, kSearchPartsID, 0x1a40e0))
            return;
    searched:
        r[23] = r[2];
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x118));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
            goto info;
        // A kind 5 part (deleting): placeable only where CheckDelete finds nothing and over a part of kind 1.
        r[4] = r[19], r[5] = r[20];
        position(call);
        if (call.callGuest(8, kCheckDelete, 0x1a4110))
            return;
    deletable:
        if (r[2].ud[0] != 0)
            r[21] = r[0];
        if (sd(r[23].ud[0]) < 0)
            goto info;
        r[2].ud[0] = sx(entry(call, 23));
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x118));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            r[21] = r[0];
    info:
        r[1].ud[0] = sx(r[18].uw[0] + 0x10000);
        r[4].ud[0] = sx(word(call, r[1].uw[0] + 0x5030));
        if (r[4].ud[0] == 0)
            goto snap;
        r[5] = r[22];
        if (call.callGuest(8, kPartsInfo, 0x1a4170))
            return;
    informed:
        if (r[2].ud[0] != 0)
        {
            // Placeable only while fewer than its limit are placed.
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x18));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[21].ud[0] &= r[2].ud[0];
        }
    snap:
        r[4] = r[19];
        r[5].ud[0] = sx(sp() + 0xe0);
        r[6].ud[0] = arg(0xf0), r[7].ud[0] = arg(0xf4), r[8].ud[0] = arg(0xf8);
        if (call.callGuest(8, kSnapPos, 0x1a41a4))
            return;
    snapped:
        fu[0] = word(call, sp() + 0xe0);
        word(call, r[17].uw[0]) = fu[0];
        r[2].ud[0] = 0x40a00000;
        fu[1] = 0x40a00000;
        fu[0] = word(call, sp() + 0xe4);
        fu[0] = bozo::fadd(call.ctx, fu[1], fu[0]);
        word(call, r[17].uw[0] + 4) = fu[0];
        fu[0] = word(call, sp() + 0xe8);
        word(call, r[17].uw[0] + 8) = fu[0];
        word(call, r[17].uw[0] + 0xc) = 0;
        r[22].ud[0] = sx(word(call, r[20].uw[0] + (r[21].ud[0] != 0 ? 0xfc : 0x100))); // the model: placeable or not
        r[2].ud[0] = arg(0xac);
        r[3].ud[0] = odd(r[2].ud[0]);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto depth;
        r[4] = r[19];
        if (call.callGuest(8, kUnitSize, 0x1a421c))
            return;
    wide:
        halfUnit(call, 0);
    depth:
        r[3].ud[0] = odd(r[30].ud[0]);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto colour;
        r[4] = r[19];
        if (call.callGuest(8, kUnitSize, 0x1a4268))
            return;
    deep:
        halfUnit(call, 8);
    colour:
        if (r[21].ud[0] != 0)
            goto unsized;
        r[4].ud[0] = sx(sp() + 0x180);
        if (call.callGuest(8, kGetColor, 0x1a4298))
            return;
    colourKept:
        r[4].ud[0] = sx(sp() + 0x100);
        r[5].ud[0] = sx(sp() + 0x140);
        if (call.callGuest(8, kGetMatrix, 0x1a42a8))
            return;
    matrixKept:
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26ae80);
        r[4].ud[0] = sx(sp() + 0x190);
        {
            const uint32_t from = r[2].uw[0];
            bozo::load128(call.ram, call.ctx, call.rt, from, &r[2]);
            bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        }
        if (call.callGuest(8, kSetColor, 0x1a42c4))
            return;
    coloured:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = sx(0x1c7a740);
        r[2].ud[0] = 0x1c80000;
        r[5].ud[0] = sx(0x1c7a740);
        if (call.callGuest(8, kSetMatrix, 0x1a42dc))
            return;
    unsized:
        r[4] = r[19];
        if (call.callGuest(8, kUnitSize, 0x1a42e8))
            return;
    sized:
        r[1].ud[0] = sx(r[18].uw[0] + 0x20000);
        word(call, r[1].uw[0] + 0x748) = fu[0];
        r[1].ud[0] = sx(r[18].uw[0] + 0x20000);
        r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x744));
        r[2].ud[0] = arg(0xcc);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x20744;
            r[4].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
            r[5] = r[17];
            r[6].ud[0] = arg(0xac);
            r[7] = r[30];
            if (call.callGuest(8, kCursorDraw, 0x1a432c))
                return;
        }
    cursorDrawn:
        if (r[21].ud[0] != 0)
            goto restored;
        r[4].ud[0] = sx(sp() + 0x180);
        if (call.callGuest(8, kSetColor, 0x1a4340))
            return;
    colourBack:
        r[4].ud[0] = sx(sp() + 0x100);
        r[5].ud[0] = sx(sp() + 0x140);
        if (call.callGuest(8, kSetMatrix, 0x1a4350))
            return;
    restored:
        fu[1] = word(call, r[17].uw[0] + 4);
        r[2].ud[0] = 0x42480000;
        fu[0] = 0x42480000;
        fu[0] = bozo::fadd(call.ctx, fu[1], fu[0]);
        word(call, r[17].uw[0] + 4) = fu[0];
        r[4].ud[0] = sx(sp() + 0x1a0);
        r[5] = r[17];
        if (call.callGuest(8, kCopyVector, 0x1a4378))
            return;
    target:
        ease(call, 0);
        ease(call, 4);
        ease(call, 8);
        // The part's model, when the area is the one shown and the part is one of the placeable kinds.
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0xe4));
        r[3].ud[0] = arg(0xcc);
        if (r[4].ud[0] != r[3].ud[0])
            goto done;
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x118));
        if (r[22].ud[0] == 0)
            goto done;
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto done;
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
            goto done;
        r[17] = r[0];
        r[2].ud[0] = 5;
        if (r[4].ud[0] != r[2].ud[0])
            goto moved;
        r[4] = r[22];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29b428);
        if (call.callGuest(8, kSearchFrame, 0x1a4538))
            return;
    framed:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[17].uw[0] + 0xb0}));
            word(call, sp() + 0xb0) = r[2].uw[0];
            r[2].ud[0] = 2;
            *Ptr<uint16_t>{call.ram, r[17].uw[0] + 0xb0} = 2;
        }
        if (sd(r[23].ud[0]) < 0)
            goto moved;
        {
            // The part under the cursor's virtual (vtable + 0x58)(its object at entry + 0x30, at).
            r[2].ud[0] = sx(entry(call, 23));
            r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x30);
            r[5].ud[0] = arg(0xd0);
            r[25].ud[0] = sx(word(call, r[2].uw[0] + 0xd0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x1a458c))
                return;
        }
    moved:
        r[4] = r[22], r[5] = r[16];
        if (call.callGuest(8, kSetPos, 0x1a459c))
            return;
    placed:
        r[4] = r[22];
        r[2].ud[0] = arg(0xd0);
        fu[12] = word(call, r[2].uw[0]), fu[13] = word(call, r[2].uw[0] + 4), fu[14] = word(call, r[2].uw[0] + 8);
        if (call.callGuest(8, kSetRot, 0x1a45b8))
            return;
    turned:
        r[4] = r[22];
        if (call.callGuest(8, kDraw, 0x1a45c4))
            return;
    drawn:
        if (r[17].ud[0] != 0)
        {
            r[3].ud[0] = arg(0xb0);
            *Ptr<uint16_t>{call.ram, r[17].uw[0] + 0xb0} = static_cast<uint16_t>(r[3].uw[0]);
        }
    done:
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x1a3f30, 0x1a3fb8, 0x1a3fd8, 0x1a3ff0, 0x1a4034, 0x1a4044, 0x1a4068, 0x1a4080, 0x1a40a4, 0x1a40c4,
        0x1a40e0, 0x1a4110, 0x1a4170, 0x1a41a4, 0x1a421c, 0x1a4268, 0x1a4298, 0x1a42a8, 0x1a42c4, 0x1a42dc, 0x1a42e8,
        0x1a432c, 0x1a4340, 0x1a4350, 0x1a4378, 0x1a4538, 0x1a458c, 0x1a459c, 0x1a45b8, 0x1a45c4);
}
