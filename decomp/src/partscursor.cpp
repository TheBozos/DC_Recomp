// The town editor's part cursor (CEditGround::DrawPartsCursor): the part held drawn where it would go, the cursor
// eased towards it. A word it sets once (-1, never read) and its flag left guest RAM for the native world (world.h:
// partsCursor...); this routine is their only reader and writer.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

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
            r[2].ud[0] = sx((r[3].uw[0] << 2) - r[3].uw[0]);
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
        }
        else
        {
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
            r[19].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, ((r[2].uw[0] << 2) + r[18].uw[0]) + 4));
            r[3].ud[0] = sx(entry(call, 22));
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30));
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
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[20].uw[0]));
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                // A kind 5 part (deleting): placeable only where CheckDelete finds nothing and over a part of kind 1.
                r[4] = r[19], r[5] = r[20];
                position(call);
                if (call.callGuest(8, kCheckDelete, 0x1a4110))
                    return;
            deletable:
                if (r[2].ud[0] != 0)
                    r[21] = r[0];
                if (sd(r[23].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(entry(call, 23));
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, parts[0].index, call.ram, (r[2].uw[0] + r[18].uw[0]) + 0x118));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                        r[21] = r[0];
                }
            }
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[22];
                if (call.callGuest(8, kPartsInfo, 0x1a4170))
                    return;
            informed:
                if (r[2].ud[0] != 0)
                {
                    // Placeable only while fewer than its limit are placed.
                    r[3].ud[0] = sx(DC_MEMBER(EditPartRecord, placedCount, call.ram, r[2].uw[0] + 0xc));
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_MEMBER(EditPartRecord, totalCount, call.ram, r[2].uw[0] + 0x18))) ? 1 : 0;
                    r[21].ud[0] &= r[2].ud[0];
                }
            }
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
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = r[19];
                if (call.callGuest(8, kUnitSize, 0x1a421c))
                    return;
            wide:
                halfUnit(call, 0);
            }
            r[3].ud[0] = odd(r[30].ud[0]);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = r[19];
                if (call.callGuest(8, kUnitSize, 0x1a4268))
                    return;
            deep:
                halfUnit(call, 8);
            }
            if (r[21].ud[0] == 0)
            {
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
                    lq(call.ram, from, &r[2]);
                    sq(call.ram, r[4].uw[0], &r[2]);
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
            }
        unsized:
            r[4] = r[19];
            if (call.callGuest(8, kUnitSize, 0x1a42e8))
                return;
        sized:
            DC_MEMBER(CEditGround, word20748, call.ram, (r[18].uw[0] + 0x20000) + 0x748) = fu[0];
            r[1].ud[0] = sx(r[18].uw[0] + 0x20000);
            r[3].ud[0] = sx(DC_MEMBER(CEditGround, groundModelState, call.ram, r[1].uw[0] + 0x744));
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
            if (r[21].ud[0] == 0)
            {
                r[4].ud[0] = sx(sp() + 0x180);
                if (call.callGuest(8, kSetColor, 0x1a4340))
                    return;
            colourBack:
                r[4].ud[0] = sx(sp() + 0x100);
                r[5].ud[0] = sx(sp() + 0x140);
                if (call.callGuest(8, kSetMatrix, 0x1a4350))
                    return;
            }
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
            r[4].ud[0] = sx(DC_FIELD(CMapParts, category, call.ram, r[20].uw[0]));
            r[3].ud[0] = arg(0xcc);
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[20].uw[0]));
                if (r[22].ud[0] != 0)
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 3;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[17] = r[0];
                            r[2].ud[0] = 5;
                            if (r[4].ud[0] == r[2].ud[0])
                            {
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
                                if (sd(r[23].ud[0]) >= 0)
                                {
                                    {
                                        // The part under the cursor's virtual (vtable + 0x58)(its object at entry + 0x30, at).
                                        r[2].ud[0] = sx(entry(call, 23));
                                        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                                        r[4].ud[0] = sx(r[2].uw[0] + 0x30);
                                        r[5].ud[0] = arg(0xd0);
                                        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_MEMBER(CEditGround, parts[0].vtable, call.ram, r[2].uw[0] + 0xd0) + 0x58));
                                        if (call.callGuest(8, r[25].uw[0], 0x1a458c))
                                            return;
                                    }
                                }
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
                        }
                    }
                }
            }
        }
    done:
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x1a3f30, 0x1a3fb8, 0x1a3fd8, 0x1a3ff0, 0x1a4034, 0x1a4044, 0x1a4068, 0x1a4080, 0x1a40a4, 0x1a40c4,
        0x1a40e0, 0x1a4110, 0x1a4170, 0x1a41a4, 0x1a421c, 0x1a4268, 0x1a4298, 0x1a42a8, 0x1a42c4, 0x1a42dc, 0x1a42e8,
        0x1a432c, 0x1a4340, 0x1a4350, 0x1a4378, 0x1a4538, 0x1a458c, 0x1a459c, 0x1a45b8, 0x1a45c4);

    // CEditGround::MakePartsBox(): it calls CEditArea::MakePartsBox.
    DC_FUNCTION(0x1a2c10, "MakePartsBox__11CEditGroundFv", void, CEditGround_MakePartsBox, (Pointer<CEditGround> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int areas = self->areas[i];
            if (areas)
                CEditArea_MakePartsBox(areas);
            i++;
        }
    }

    // CEditGround::GetPartsBox(CBoxVu0 *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::GetPartsBox.
    DC_FUNCTION(0x1a2c80, "GetPartsBox__11CEditGroundFP7CBoxVu0fff", int, CEditGround_GetPartsBox, (Pointer<CEditGround> self, Pointer<BoxCorners> a1, Float a2, Float a3, Float a4))
    {
        int areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode];
            if (areas)
                return CEditArea_GetPartsBox(areas, a1);
            return areaCode;
        }
        a1->maxZ = 0;
        a1->maxY = 0;
        a1->maxX = 0;
        a1->maxW = 0x3f800000;
        a1->minZ = 0;
        a1->minY = 0;
        a1->minX = 0;
        a1->minW = 0x3f800000;
        return areaCode;
    }

    // CEditGround::GetPeoplePos(int, float *): it calls CEditGround::GetPartsObject, sceVu0CopyVector,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition, CFrame::GetRotation,
    // AngleLimit.
    DC_FUNCTION(0x1a2d10, "GetPeoplePos__11CEditGroundFiPf", int, CEditGround_GetPeoplePos, (Pointer<CEditGround> self, int a1, int a2))
    {
        Frame<0x70> frame;
        int i = 0;
        Pointer<EdEventPoint> peoplePoints;
        for (;;)
        {
            if (i >= int(*Pointer<uint32_t>(self.address + 0x20958)))
                return 0;
            loopTurned();
            peoplePoints = Pointer<EdEventPoint>(self->peoplePoints[i]);
            if (peoplePoints->kind == 1 && peoplePoints->value20 == a1)
                break;
            i++;
        }
        Pointer<CMapParts> object(peoplePoints->object);
        int partsNo = object->partsNo;
        if (partsNo >= 0)
            object = Pointer<CMapParts>(CEditGround_GetPartsObject(self, partsNo));
        if (!object)
            return 0;
        sceVu0CopyVector(a2, peoplePoints.address + 64);
        int frames = object->frames[0];
        if (!frames)
            return 0;
        CMapParts_GetPosition(object, frame + 0x50);
        CFrame_SetPosition(frames, frame + 0x50);
        callAt<void>(Pointer<CObjectFrameVtbl>(object->vtable)->getRotationPtr, int(object.address), int(frame + 0x50));
        CFrame_SetRotation(frames, asFloat(Pointer<FVector>(frame + 0x50)->x), asFloat(Member(FVector, y, frame + 0x54)), asFloat(Member(FVector, z, frame + 0x58)));
        *Pointer<uint32_t>(a2 + 12) = 0x3f800000;
        CFrame_GetWorldPosition(frames, a2, a2);
        CFrame_GetRotation(frames, frame + 0x60);
        *Pointer<uint32_t>(a2 + 12) = AngleLimit(asFloat(*Pointer<uint32_t>(frame + 0x64)) + asFloat(peoplePoints->point.y)).bits;
        return peoplePoints.address;
    }

    // CEditGround::DrawBaseGround(): it calls CEditArea::DrawGrid.
    DC_FUNCTION(0x1a2ea0, "DrawBaseGround__11CEditGroundFv", void, CEditGround_DrawBaseGround, (Pointer<CEditGround> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int areas = self->areas[i];
            if (!areas)
                return;
            CEditArea_DrawGrid(areas);
            i++;
        }
    }

    // CEditGround::Draw(float, int, int, int, int, int): it calls CMapParts::DrawParts, CMapParts::GetPosition,
    // DistVector, CMapParts::ChangeDigData, MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1a2f10, "Draw__11CEditGroundFfiiiii", void, CEditGround_Draw, (Pointer<CEditGround> self, Float a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        int i, n, n2, i2, i3, n3;
        Float distVector2;
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x26ae60);
        for (i = 0; turn(i < 64); i++)
        {
            n = (i << 3) - i;
            n2 = (((n << 2) - n) << 5) + self.address;
            if (Member(CMapParts, category, uint32_t(n2 + 0x16024)) == a2)
                CMapParts_DrawParts(n2 + 0x15f40, a1, frame + 0x90, a5, a6, 0);
        }
        i2 = self.address + 48;
        i3 = 0;
        for (;;)
        {
            if (i3 >= 128)
                return;
            loopTurned();
            if (*Pointer<uint32_t>(i2 + 228) == a2 && int(*Pointer<uint32_t>(i2 + 232)) >= 0)
            {
                n3 = *Pointer<uint32_t>(i2 + 244);
                if (n3 < 0 || self->areaShown[n3])
                {
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        CMapParts_GetPosition(i2, frame + 0xa0);
                        distVector2 = DistVector2(frame + 0xa0, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(i2))
                            goto L1;
                    }
                    *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x26ae70);
                    MGGetAmbient(frame + 0xb0);
                    if (self->focusPart == i3)
                        MGSetAmbient(frame + 0xc0);
                    CMapParts_DrawParts(i2, a1, frame + 0x90, a3, a4, 0);
                    MGSetAmbient(frame + 0xb0);
                }
            }
        L1:
            i3++;
            i2 += 672;
        }
    }

    // CEditGround::StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x1a3150, "StepWater__11CEditGroundFv", void, CEditGround_StepWater, (int self))
    {
        Pointer<CGroundWater> groundWater(self + 0x15040);
        int i = 0;
        int n;
        Pointer<CGroundWater> groundWater2;
        int n2;
        int fptosi2;
        int fptosi3;
        Float f;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            if (groundWater->on && !CWater_CheckClip(groundWater.address + 144))
            {
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    n = i2 << 4;
                    groundWater2 = Pointer<CGroundWater>(n + groundWater.address);
                    n2 = groundWater2.address + 92;
                    if (0.0f == asFloat(groundWater2->shakes[0].height) && 0.0f == asFloat(groundWater2->shakes[0].spread))
                        break;
                    fptosi2 = fptosi(asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].row));
                    fptosi3 = fptosi(asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].column));
                    if (fptosi2 < 0)
                        fptosi2 = fptosi(Float(int(groundWater->water.rows)) * Float(at_1046f8()) / 2.1474836e+09f);
                    if (fptosi3 < 0)
                        fptosi3 = fptosi(Float(int(groundWater->water.rows)) * Float(at_1046f8()) / 2.1474836e+09f);
                    f = Float(at_1046f8());
                    CWater_Shake(groundWater.address + 144, fptosi2, fptosi3, asFloat(Member(CGroundWater, shakes[0].height, uint32_t(n2))) + asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].spread) * f / 2.1474836e+09f);
                }
                CWater_Hamon(groundWater.address + 144);
            }
            i++;
            groundWater = Pointer<CGroundWater>(groundWater.address + 944);
        }
    }

    // CEditGround::DrawWaterSurface(CCamera *): it calls CCamera::GetPos, CCamera::GetDir, sceVu0Normalize,
    // sceVu0CopyVector, CEditGround::GetPartsObject, CFrame::SearchFrame, CMapParts::GetPosition, DistVector and
    // others.
    DC_FUNCTION(0x1a3360, "DrawWaterSurface__11CEditGroundFP7CCamera", void, CEditGround_DrawWaterSurface, (Pointer<CEditGround> self, int a1))
    {
        Frame<0xa0> frame;
        int i, n, i2, n2, n3, subFrame, n4, n5;
        Pointer<CMapParts> partsObject;
        Pointer<CFrame> frame2;
        Float distVector2;
        i = self.address + 0x15040;
        CCamera_GetPos(a1, frame + 0x60);
        CCamera_GetDir(a1, frame + 0x80);
        Member(FVector, y, frame + 0x84) = 0;
        n = frame + 0x80;
        sceVu0Normalize(n, n);
        i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
                return;
            loopTurned();
            if (*Pointer<uint32_t>(i + 32))
            {
                n2 = i + 144;
                sceVu0CopyVector(frame + 0x70, i + 64);
                n3 = *Pointer<uint32_t>(i + 52);
                if (n3 < 0)
                {
                    if (*Pointer<uint32_t>(i + 36))
                        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + 50.0f * asFloat(Pointer<FVector>(frame + 0x80)->x)).bits;
                    if (*Pointer<uint32_t>(i + 40))
                        Member(FVector, y, frame + 0x74) = Member(FVector, y, frame + 0x64);
                    if (*Pointer<uint32_t>(i + 44))
                        Member(FVector, z, frame + 0x78) = (asFloat(Member(FVector, z, frame + 0x68)) + 50.0f * asFloat(Member(FVector, z, frame + 0x88))).bits;
                    CFrame_SetRotation(n2 + 176, 0.0f, 0.0f, 0.0f);
                    CFrame_SetPosition(n2 + 176, frame + 0x70);
                }
                else
                {
                    partsObject = Pointer<CMapParts>(CEditGround_GetPartsObject(self, n3));
                    if (!partsObject)
                        goto L1;
                    subFrame = partsObject->subFrame;
                    if (subFrame && *Pointer<uint8_t>(i))
                    {
                        frame2 = Pointer<CFrame>(CFrame_SearchFrame(subFrame, i));
                        if (frame2 && !(int16_t(frame2->attr.drawFlags) & 1))
                            goto L1;
                    }
                    CMapParts_GetPosition(partsObject, frame + 0x90);
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        distVector2 = DistVector2(frame + 0x90, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(partsObject))
                            goto L1;
                    }
                    n4 = frame + 0x70;
                    n5 = frame + 0x90;
                    sceVu0AddVector(n4, n4, n5);
                    CFrame_SetPosition(n2 + 176, frame + 0x70);
                    callAt<void>(Pointer<CObjectFrameVtbl>(partsObject->vtable)->getRotationPtr, int(partsObject.address), int(frame + 0x90), n5);
                    CFrame_SetRotation(n2 + 176, asFloat(Pointer<FVector>(frame + 0x90)->x), asFloat(Member(FVector, y, frame + 0x94)), asFloat(Member(FVector, z, frame + 0x98)));
                }
                CWater_DrawVu1(n2, 0x1c75520, GetVif1Packet(), 0);
            }
        L1:
            i2++;
            i += 944;
        }
    }

    // CEditGround::DrawWater(int): it calls CMapParts::GetPosition, CMapParts::GetWidth, CMapParts::GetHeight,
    // CEditArea::GetUnitSize, sceVu0CopyVector.
    DC_FUNCTION(0x1a3620, "DrawWater__11CEditGroundFi", void, CEditGround_DrawWater, (Pointer<CEditGround> self, int a1))
    {
        Frame<0xa0> frame;
        Pointer<CMapParts> mapParts(self.address + 48);
        int i = 0;
        while (turn(i < 128))
        {
            if (self->waterOff)
                break;
            if (int(mapParts->index) >= 0)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    Pointer<CMapParts> mapParts2(self->riverParts + 4704);
                    CMapParts_GetPosition(mapParts, frame + 0x80);
                    int partsKind = mapParts->partsKind;
                    if (partsKind != 4)
                    {
                        if (partsKind == 3 || partsKind == 5 || partsKind == 2)
                        {
                            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x80));
                            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        }
                    }
                    else if (int(mapParts->areaNo) >= 0 && CMapParts_GetWidth(mapParts) == 2 && CMapParts_GetHeight(mapParts) == 2)
                    {
                        Float unitSize = CEditArea_GetUnitSize(self->areas[int(mapParts->areaNo)]);
                        Float f = 0.5f * unitSize;
                        Pointer<FVector>(frame + 0x80)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) + f).bits;
                        int n = frame + 0x88;
                        Member(FVector, z, uint32_t(n)) = (asFloat(Member(FVector, z, uint32_t(n))) + f).bits;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x80));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        sceVu0CopyVector(frame + 0x90, frame + 0x80);
                        Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) - unitSize).bits;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x90));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, uint32_t(n))) - unitSize).bits;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x90));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        Pointer<FVector>(frame + 0x90)->x = Pointer<FVector>(frame + 0x80)->x;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x90));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                    }
                }
            }
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 64)
                return;
            loopTurned();
            int n2 = (i2 << 3) - i2;
            int n3 = (((n2 << 2) - n2) << 5) + self.address;
            if (Member(CMapParts, category, uint32_t(n3 + 0x16024)) == a1)
            {
                Pointer<CMapParts> mapParts3(n3 + 0x15f40);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts3->vtable)->draw, int(mapParts3.address));
            }
            i2++;
        }
    }

    // CEditGround::DrawRipple(int): it calls CMapParts::GetPosition, DistVector, CMapParts::ChangeDigData,
    // CFrame::SetPosition, CMapParts::GetRotY, CMapParts::SetRotY, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1a3940, "DrawRipple__11CEditGroundFi", void, CEditGround_DrawRipple, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x80> frame;
        Pointer<CMapParts> mapParts, mapParts2;
        int i, areaNo, i2, n, n2, n3;
        Float distVector2;
        mapParts = Pointer<CMapParts>(self.address + 48);
        i = 0;
        while (turn(i < 128))
        {
            if (self->waterOff)
                break;
            if (int(mapParts->index) >= 0 && mapParts->subFrame && mapParts->shown)
            {
                areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, frame + 0x70);
                        distVector2 = DistVector2(frame + 0x70, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    if (mapParts->subFrame)
                    {
                        CMapParts_GetPosition(mapParts, frame + 0x60);
                        CFrame_SetPosition(mapParts->subFrame, frame + 0x60);
                        CMapParts_SetRotY(mapParts, CMapParts_GetRotY(mapParts));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->getRotationPtr, int(mapParts.address), int(frame + 0x60));
                        CFrame_SetRotation(mapParts->subFrame, asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, y, frame + 0x64)), asFloat(Member(FVector, z, frame + 0x68)));
                        MGDraw(mapParts->subFrame);
                    }
                }
            }
        L1:
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        i2 = 0;
        for (;;)
        {
            if (i2 >= 64)
                return;
            loopTurned();
            n = (i2 << 3) - i2;
            n2 = (((n << 2) - n) << 5) + self.address;
            if (Member(CMapParts, category, uint32_t(n2 + 0x16024)) == a1)
            {
                n3 = n2 + 0x16044;
                if (Member(CMapParts, subFrame, uint32_t(n3)) && Member(CMapParts, shown, uint32_t(n2 + 0x16004)))
                {
                    mapParts2 = Pointer<CMapParts>(n2 + 0x15f40);
                    CMapParts_GetPosition(mapParts2, frame + 0x60);
                    CFrame_SetPosition(Member(CMapParts, subFrame, uint32_t(n3)), frame + 0x60);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->getRotationPtr, int(mapParts2.address), int(frame + 0x60));
                    CFrame_SetRotation(Member(CMapParts, subFrame, uint32_t(n3)), asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, y, frame + 0x64)), asFloat(Member(FVector, z, frame + 0x68)));
                    MGDraw(Member(CMapParts, subFrame, uint32_t(n3)));
                }
            }
            i2++;
        }
    }

    // CEditGround::DrawShadow(int, float, float): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::ChangeDigData, sceVu0ApplyMatrix, CMapObject::DrawShade, CMapObject::DrawShadow, sceVu0CopyVector.
    DC_FUNCTION(0x1a3be0, "DrawShadow__11CEditGroundFiff", void, CEditGround_DrawShadow, (Pointer<CEditGround> self, int a1, Float a2, Float a3))
    {
        Frame<0xa0> frame;
        Float f, distVector2, distVector, z, z2;
        Pointer<CMapParts> mapParts;
        int i, areaNo, n, n2, i2, n3, n4, n5;
        Pointer<CMapObject> mapObject;
        f = a2;
        if (f < 1.0f)
            f = Float(-10000000);
        mapParts = Pointer<CMapParts>(self.address + 48);
        i = 0;
        while (turn(i < 128))
        {
            if (int(mapParts->category) >= 0 && int(mapParts->index) >= 0)
            {
                areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, frame + 0x90);
                        distVector2 = DistVector2(frame + 0x90, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    CMapParts_GetPosition(mapParts, frame + 0x70);
                    Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                    sceVu0ApplyMatrix(frame + 0x80, 0x1c75530, frame + 0x70);
                    if (asFloat(mapParts->word120) > 0.0f && !a1)
                    {
                        distVector = DistVector(frame + 0x80);
                        if (asFloat(mapParts->word120) < distVector)
                            goto L1;
                    }
                    n = frame + 0x88;
                    z = asFloat(Member(FVector, z, uint32_t(n)));
                    if (z > f && z < a3)
                    {
                        CMapObject_DrawShade(mapParts);
                        if (mapParts->extraModelA)
                        {
                            n2 = a1;
                            if (asFloat(Member(FVector, z, uint32_t(n))) > 300.0f)
                                n2 = 1;
                            CMapObject_DrawShadow(mapParts, n2);
                        }
                    }
                }
            }
        L1:
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        i2 = 0;
        for (;;)
        {
            if (i2 >= 64)
                return;
            loopTurned();
            n3 = (i2 << 3) - i2;
            mapObject = Pointer<CMapObject>(self.address + (((n3 << 2) - n3) << 5) + 0x15f40);
            if (int(mapObject->category) >= 0 && int(mapObject->index) >= 0)
            {
                sceVu0CopyVector(frame + 0x70, mapObject.address + 16);
                Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                sceVu0ApplyMatrix(frame + 0x80, 0x1c75530, frame + 0x70);
                n4 = frame + 0x88;
                z2 = asFloat(Member(FVector, z, uint32_t(n4)));
                if (z2 > f && z2 < a3)
                {
                    CMapObject_DrawShade(mapObject);
                    if (mapObject->shadowFrame)
                    {
                        n5 = a1;
                        if (asFloat(Member(FVector, z, uint32_t(n4))) > 300.0f)
                            n5 = 1;
                        CMapObject_DrawShadow(mapObject, n5);
                    }
                }
            }
            i2++;
        }
    }

    // CEditGround::DrawEffect(CCameraFollow *, float, CEffectGroup *): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::DrawEffect.
    DC_FUNCTION(0x1a4610, "DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup", void, CEditGround_DrawEffect, (Pointer<CEditGround> self, int a1, Float a2, int a3))
    {
        Frame<0x80> frame;
        int i, i2, n, i3, n2;
        Float distVector2;
        i = self.address + 48;
        i2 = 0;
        while (turn(i2 < 128))
        {
            n = *Pointer<uint32_t>(i + 244);
            if (n < 0 || self->areaShown[n])
            {
                if (asFloat(self->clipDist) > 0.0f)
                {
                    CMapParts_GetPosition(i, frame + 0x70);
                    distVector2 = DistVector2(frame + 0x70, self.address + 0x15f20);
                    if (distVector2 > asFloat(self->clipDist))
                        goto L1;
                }
                CMapParts_DrawEffect(i, a1, a2, a3);
            }
        L1:
            i2++;
            i += 672;
        }
        i3 = 0;
        for (;;)
        {
            if (i3 >= 64)
                return;
            loopTurned();
            n2 = (i3 << 3) - i3;
            CMapParts_DrawEffect(self.address + (((n2 << 2) - n2) << 5) + 0x15f40, a1, a2, a3);
            i3++;
        }
    }

    // CEditGround::Save(char *): it calls CMapParts::GetPosition, WriteFile.
    DC_FUNCTION(0x1a4780, "Save__11CEditGroundFPc", int, CEditGround_Save, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x1020> frame;
        Pointer<TownPartsFile> townPartsFile;
        Pointer<TownPartsRecord> townPartsRecord;
        int i, n, n2, index, partsKind, i2, n3, n4;
        Pointer<CMapParts> mapParts, mapParts2;
        townPartsFile = Pointer<TownPartsFile>(frame + 0x70);
        townPartsRecord = Pointer<TownPartsRecord>(townPartsFile.address + 8);
        townPartsFile->recordsOffset = 8;
        townPartsFile->count = 0;
        for (i = 0; turn(i < 128); i++)
        {
            n = (i << 3) - i;
            n2 = self.address + (((n << 2) - n) << 5);
            mapParts = Pointer<CMapParts>(n2 + 48);
            index = Member(CMapParts, index, uint32_t(n2 + 280));
            if (index >= 0)
            {
                partsKind = mapParts->partsKind;
                if (partsKind > 0)
                {
                    i2 = 0;
                    for (;;)
                    {
                        if (i2 >= 24)
                            goto L1;
                        loopTurned();
                        n3 = (i2 << 3) - i2;
                        mapParts2 = Pointer<CMapParts>((((n3 << 2) - n3) << 5) + self->partsTable);
                        if (partsKind == mapParts2->partsKind)
                            break;
                        i2++;
                    }
                    index = mapParts2->index;
                }
            L1:
                CMapParts_GetPosition(mapParts, frame + 0x1010);
                townPartsRecord->partsNo = index;
                townPartsRecord->turns = mapParts->turns;
                townPartsRecord->x = Pointer<FVector>(frame + 0x1010)->x;
                townPartsRecord->y = Member(FVector, y, frame + 0x1014);
                townPartsRecord->z = Member(FVector, z, frame + 0x1018);
                townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
                townPartsFile->count++;
            }
        }
        townPartsRecord->partsNo = 65535;
        townPartsRecord->turns = 65535;
        townPartsRecord->x = 0;
        townPartsRecord->y = 0;
        townPartsRecord->z = 0;
        n4 = frame + 0x70;
        townPartsFile->size = townPartsRecord.address + 16 - n4;
        return WriteFile(0x29b430, n4, int16_t(townPartsFile->size));
    }

    // CEditGround::Load(char *): it calls CEditGround::Clear, LoadFile2, CMapParts::ChangeAltData,
    // CEditGround::SetMapParts, CEditArea::RemakeGrid.
    DC_FUNCTION(0x1a4910, "Load__11CEditGroundFPc", void, CEditGround_Load, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x1000> frame;
        Pointer<TownPartsFile> townPartsFile;
        int n, i, partsNo, n2, i2, partsNo2, n3, n4, n5, i3;
        int n6, i4, partsNo3, n7, partsKind, i5, n8, areas;
        Pointer<TownPartsRecord> townPartsRecord, townPartsRecord2, townPartsRecord3;
        Pointer<CEditGround> editGround;
        CEditGround_Clear(self);
        townPartsFile = Pointer<TownPartsFile>(frame + 0x60);
        if (a1)
            townPartsFile = Pointer<TownPartsFile>(a1);
        else if (!LoadFile2(0x29b450, townPartsFile, 0, 0))
            return;
        n = townPartsFile.address + int16_t(townPartsFile->recordsOffset);
        townPartsRecord = Pointer<TownPartsRecord>(n);
        i = 0;
        while (turn(i < int16_t(townPartsFile->count)))
        {
            partsNo = int16_t(townPartsRecord->partsNo);
            if (partsNo < 0 || partsNo >= 24)
                break;
            n2 = (partsNo << 3) - partsNo;
            if (CMapParts_ChangeAltData(self->partsTable + (((n2 << 2) - n2) << 5)))
                CEditGround_SetMapParts(self, int16_t(townPartsRecord->partsNo), 1.0f + asFloat(townPartsRecord->x), asFloat(townPartsRecord->y), 1.0f + asFloat(townPartsRecord->z), int16_t(townPartsRecord->turns));
            i++;
            townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
        }
        townPartsRecord2 = Pointer<TownPartsRecord>(n);
        i2 = 0;
        while (turn(i2 < int16_t(townPartsFile->count)))
        {
            partsNo2 = int16_t(townPartsRecord2->partsNo);
            if (partsNo2 < 0 || partsNo2 >= 24)
                break;
            n3 = self->partsTable + 280;
            n4 = (partsNo2 << 3) - partsNo2;
            n5 = *Pointer<uint32_t>(n3 + (((n4 << 2) - n4) << 5));
            if (n5 != 3 && n5 != 5)
                CEditGround_SetMapParts(self, partsNo2, 1.0f + asFloat(townPartsRecord2->x), asFloat(townPartsRecord2->y), 1.0f + asFloat(townPartsRecord2->z), int16_t(townPartsRecord2->turns));
            else
            {
                i3 = 0;
                for (;;)
                {
                    if (i3 >= 24)
                        goto L1;
                    loopTurned();
                    n6 = (i3 << 3) - i3;
                    if (*Pointer<uint32_t>(n3 + (((n6 << 2) - n6) << 5)) == 2)
                        break;
                    i3++;
                }
                CEditGround_SetMapParts(self, i3, 1.0f + asFloat(townPartsRecord2->x), asFloat(townPartsRecord2->y), 1.0f + asFloat(townPartsRecord2->z), int16_t(townPartsRecord2->turns));
            }
        L1:
            i2++;
            townPartsRecord2 = Pointer<TownPartsRecord>(townPartsRecord2.address + 16);
        }
        townPartsRecord3 = Pointer<TownPartsRecord>(n);
        i4 = 0;
        while (turn(i4 < int16_t(townPartsFile->count)))
        {
            partsNo3 = int16_t(townPartsRecord3->partsNo);
            if (partsNo3 < 0 || partsNo3 >= 24)
                break;
            n7 = (partsNo3 << 3) - partsNo3;
            partsKind = Pointer<CMapParts>((((n7 << 2) - n7) << 5) + self->partsTable)->partsKind;
            if (partsKind == 5 || partsKind == 3)
                CEditGround_SetMapParts(self, partsNo3, 1.0f + asFloat(townPartsRecord3->x), asFloat(townPartsRecord3->y), 1.0f + asFloat(townPartsRecord3->z), int16_t(townPartsRecord3->turns));
            i4++;
            townPartsRecord3 = Pointer<TownPartsRecord>(townPartsRecord3.address + 16);
        }
        i5 = 0;
        for (;;)
        {
            if (i5 >= 4)
                return;
            loopTurned();
            editGround = Pointer<CEditGround>((i5 << 2) + self.address);
            n8 = editGround.address + 4;
            areas = editGround->areas[0];
            if (areas)
            {
                CEditArea_RemakeGrid(areas);
                CEditArea_RemakeGrid(Element(CEditGround, areas, uint32_t(n8)));
            }
            i5++;
        }
    }

    // CEditGround::Save(int, CSaveData *): it calls CSaveData::GetParts, CMapParts::GetPosition.
    DC_FUNCTION(0x1a4c90, "Save__11CEditGroundFiP9CSaveData", void, CEditGround_Save2, (Pointer<CEditGround> self, int a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<TownPartsRecord> parts;
        int i, n, n2, index, partsKind, i2, n3;
        Pointer<CMapParts> mapParts, mapParts2;
        parts = Pointer<TownPartsRecord>(CSaveData_GetParts(a2, a1, frame + 0x7c));
        if (!parts)
            return;
        for (i = 0; turn(i < 128); i++)
        {
            n = (i << 3) - i;
            n2 = self.address + (((n << 2) - n) << 5);
            mapParts = Pointer<CMapParts>(n2 + 48);
            index = Member(CMapParts, index, uint32_t(n2 + 280));
            if (index >= 0)
            {
                partsKind = mapParts->partsKind;
                if (partsKind == 3 || partsKind == 2 || partsKind == 1)
                {
                    i2 = 0;
                    for (;;)
                    {
                        if (i2 >= 24)
                            goto L1;
                        loopTurned();
                        n3 = (i2 << 3) - i2;
                        mapParts2 = Pointer<CMapParts>((((n3 << 2) - n3) << 5) + self->partsTable);
                        if (partsKind == mapParts2->partsKind)
                            break;
                        i2++;
                    }
                    index = mapParts2->index;
                }
            L1:
                CMapParts_GetPosition(mapParts, frame + 0x60);
                parts->partsNo = index;
                parts->turns = *Pointer<uint16_t>(mapParts.address + 248);
                parts->x = Pointer<FVector>(frame + 0x60)->x;
                parts->y = Member(FVector, y, frame + 0x64);
                parts->z = Member(FVector, z, frame + 0x68);
                parts = Pointer<TownPartsRecord>(parts.address + 16);
            }
        }
        parts->partsNo = 65535;
        parts->turns = 65535;
        parts->x = 0;
        parts->y = 0;
        parts->z = 0;
    }

    // CEditGround::Load(int, CSaveData *): it calls CSaveData::GetParts, CEditGround::Load.
    DC_FUNCTION(0x1a4e10, "Load__11CEditGroundFiP9CSaveData", void, CEditGround_Load2, (int self, int a1, int a2))
    {
        Frame<0x5050> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x40);
        Pointer<TownPartsRecord> townPartsRecord(frame + 0x48);
        Pointer<TownPartsRecord> parts(CSaveData_GetParts(a2, a1, frame + 0x504c));
        if (!parts)
            return;
        townPartsFile->count = *Pointer<uint16_t>(frame + 0x504c);
        townPartsFile->recordsOffset = 8;
        int i = 0;
        for (;;)
        {
            if (i >= int(*Pointer<uint32_t>(frame + 0x504c)))
            {
                townPartsRecord->partsNo = 65535;
                townPartsRecord->turns = 65535;
                CEditGround_Load(self, frame + 0x40);
                return;
            }
            loopTurned();
            townPartsRecord->partsNo = parts->partsNo;
            townPartsRecord->turns = parts->turns;
            townPartsRecord->x = parts->x;
            townPartsRecord->y = parts->y;
            townPartsRecord->z = parts->z;
            parts = Pointer<TownPartsRecord>(parts.address + 16);
            townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
            i++;
        }
    }

    // CEditGround::PickUpPoly(CCPoly *, float, float, float): it calls CEditGround::PickUpPoly.
    DC_FUNCTION(0x1a4ee0, "PickUpPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpPoly2, (int self, int a1, Float a2, Float a3, Float a4))
    {
        Frame<0x30> frame;
        Pointer<BoxCorners>(frame + 0x10)->maxX = (30.0f + a2).bits;
        Member(BoxCorners, minX, frame + 0x20) = (a2 - 30.0f).bits;
        Member(BoxCorners, maxZ, frame + 0x18) = (30.0f + a4).bits;
        Member(BoxCorners, minZ, frame + 0x28) = (a4 - 30.0f).bits;
        Member(BoxCorners, maxY, frame + 0x14) = (100.0f + a3).bits;
        Member(BoxCorners, minY, frame + 0x24) = (a3 - 100.0f).bits;
        return CEditGround_PickUpPoly(self, a1, frame + 0x10, 0);
    }

    // CEditGround::PickUpPoly(CCPoly *, CBoxVu0, int): it calls CMapObject::GetCollisionFrame, CMapParts::CheckBox,
    // CFrame::PickUpNearPoly, CMapParts::CheckBox2, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a4f50, "PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i", int, CEditGround_PickUpPoly, (Pointer<CEditGround> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int n = frame + 0x80;
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a2);
        *Pointer<Quad>(n + 16) = quad;
        int i = 0;
        int i2 = a1;
        int i3 = self.address + 48;
        int i4 = 0;
        while (turn(i4 < 128))
        {
            if (int(*Pointer<uint32_t>(i3 + 232)) >= 0 && (!a3 || *Pointer<uint32_t>(i3 + 280)))
            {
                int collisionFrame = CMapObject_GetCollisionFrame(i3);
                if (collisionFrame && CMapParts_CheckBox(i3, frame + 0x80))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame, i2, frame + 0x80);
                    i2 += ((pickUpNearPoly << 2) + pickUpNearPoly) << 4;
                    i += pickUpNearPoly;
                }
            }
            i4++;
            i3 += 672;
        }
        for (int i5 = 0; turn(i5 < 64); i5++)
        {
            int n2 = (i5 << 3) - i5;
            int n3 = (((n2 << 2) - n2) << 5) + self.address;
            if (int(Member(CMapParts, index, uint32_t(n3 + 0x16028))) >= 0)
            {
                int n4 = n3 + 0x15f40;
                int collisionFrame2 = CMapObject_GetCollisionFrame(n4);
                if (collisionFrame2 && CMapParts_CheckBox2(n4, frame + 0x80))
                {
                    int pickUpNearPoly2 = CFrame_PickUpNearPoly(collisionFrame2, i2, frame + 0x80);
                    i2 += ((pickUpNearPoly2 << 2) + pickUpNearPoly2) << 4;
                    i += pickUpNearPoly2;
                }
            }
        }
        int i6 = 0;
        for (;;)
        {
            if (i6 >= 4)
                return i;
            loopTurned();
            int areas = self->areas[i6];
            if (areas)
            {
                int pickUpPoly2 = CEditArea_PickUpPoly2(areas, i2, frame + 0x80);
                i2 += ((pickUpPoly2 << 2) + pickUpPoly2) << 4;
                i += pickUpPoly2;
            }
            i6++;
        }
    }

    // CEditGround::PickUpEditAreaPoly(CCPoly *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a5170, "PickUpEditAreaPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpEditAreaPoly, (Pointer<CEditGround> self, int a1, Float a2, Float a3, Float a4))
    {
        int areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
        int pickUpPoly3;
        if (areaCode < 0)
            pickUpPoly3 = 0;
        else
            pickUpPoly3 = CEditArea_PickUpPoly3(self->areas[areaCode], a1, a2, a3, a4);
        return pickUpPoly3;
    }

    // CEditGround::PickUpCameraPoly(CCPoly *, CBoxVu0 &, int): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CMapParts::CheckBox, CFrame::PickUpNearPoly, sceVu0AddVector, sceVu0ScaleVector, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a5210, "PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i", int, CEditGround_PickUpCameraPoly, (int self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int i = 0;
        int i2 = a1;
        Pointer<CMapParts> mapParts(self + 48);
        int i3 = 0;
        int collisionFrame22;
        while (turn(i3 < 128 && a3 & 2))
        {
            if (int(mapParts->index) >= 0)
            {
                int collisionFrame2 = mapParts->collisionFrame2;
                if (!collisionFrame2)
                    collisionFrame22 = 0;
                else
                {
                    CFrame_SetPosition2(collisionFrame2, asFloat(mapParts->positionX), asFloat(mapParts->positionY), asFloat(mapParts->positionZ));
                    CFrame_SetRotation(mapParts->collisionFrame2, asFloat(mapParts->rotationX), asFloat(mapParts->rotationY), asFloat(mapParts->rotationZ));
                    collisionFrame22 = mapParts->collisionFrame2;
                }
                if (collisionFrame22 && CMapParts_CheckBox(mapParts, a2))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame22, i2, a2);
                    i2 += ((pickUpNearPoly << 2) + pickUpNearPoly) << 4;
                    i += pickUpNearPoly;
                }
            }
            i3++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        int collisionFrame24;
        for (int i4 = 0; turn(i4 < 64 && a3 & 1); i4++)
        {
            int n = (i4 << 3) - i4;
            int n2 = ((n << 2) - n) << 5;
            int n3 = n2 + self;
            if (int(Member(CMapParts, index, uint32_t(n3 + 0x16028))) >= 0)
            {
                int n4 = n3 + 0x1601c;
                int collisionFrame23 = Member(CMapParts, collisionFrame2, uint32_t(n4));
                if (!collisionFrame23)
                    collisionFrame24 = 0;
                else
                {
                    CFrame_SetPosition2(collisionFrame23, asFloat(Member(CMapParts, positionX, uint32_t(n3 + 0x15f50))), asFloat(Member(CMapParts, positionY, uint32_t(n3 + 0x15f54))), asFloat(Member(CMapParts, positionZ, uint32_t(n3 + 0x15f58))));
                    int n5 = n2 + self;
                    CFrame_SetRotation(Member(CMapParts, collisionFrame2, uint32_t(n4)), asFloat(Member(CMapParts, rotationX, uint32_t(n5 + 0x15fa0))), asFloat(Member(CMapParts, rotationY, uint32_t(n5 + 0x15fa4))), asFloat(Member(CMapParts, rotationZ, uint32_t(n5 + 0x15fa8))));
                    collisionFrame24 = Member(CMapParts, collisionFrame2, uint32_t(n4));
                }
                if (collisionFrame24 && CMapParts_CheckBox(self + n2 + 0x15f40, a2))
                {
                    int pickUpNearPoly2 = CFrame_PickUpNearPoly(collisionFrame24, i2, a2);
                    i2 += ((pickUpNearPoly2 << 2) + pickUpNearPoly2) << 4;
                    i += pickUpNearPoly2;
                }
            }
        }
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 4)
                return i;
            loopTurned();
            Pointer<CEditGround> editGround((i5 << 2) + self);
            int n6 = editGround.address + 4;
            if (editGround->areas[0])
            {
                sceVu0AddVector(frame + 0x90, a2, a2 + 16);
                int n7 = frame + 0x90;
                sceVu0ScaleVector(n7, n7, 0.5f);
                i += CEditArea_PickUpPoly3(Element(CEditGround, areas, uint32_t(n6)), i2, asFloat(Pointer<FVector>(frame + 0x90)->x), asFloat(Member(FVector, y, frame + 0x94)), asFloat(Member(FVector, z, frame + 0x98)));
            }
            i5++;
        }
    }
}
