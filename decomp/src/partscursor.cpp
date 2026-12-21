// The town editor's part cursor (CEditGround::DrawPartsCursor): the part held drawn where it would go, the cursor
// eased towards it. A word it sets once (-1, never read) and its flag left guest RAM for the native world (world.h:
// partsCursor...); this routine is their only reader and writer.
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x1a2c10, "MakePartsBox__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a2c4c: goto L1a2c4c;
        case 0x1a2c30: goto L1a2c30;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1a2c50;
        for (;;)
        {
        L1a2c30:
            r[3].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x16ef00, 0x1a2c4c)) // CEditArea::MakePartsBox
                    return;
            }
        L1a2c4c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a2c50:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a2c30))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a2c10, 0x1a2c4c, 0x1a2c30);

    // CEditGround::GetPartsBox(CBoxVu0 *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::GetPartsBox.
    DC_ROUTINE(0x1a2c80, "GetPartsBox__11CEditGroundFP7CBoxVu0fff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a2ca0: goto L1a2ca0;
        case 0x1a2cf4: goto L1a2cf4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1a16b0, 0x1a2ca0)) // CEditGround::GetAreaCode
            return;
    L1a2ca0:
        if (sd(r[2].ud[0]) < 0)
        {
            DC_FIELD(BoxCorners, maxZ, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(BoxCorners, maxY, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(BoxCorners, maxX, call.ram, r[16].uw[0]) = 0;
            r[3].ud[0] = 0x3f800000;
            DC_FIELD(BoxCorners, maxW, call.ram, r[16].uw[0]) = r[3].uw[0];
            DC_FIELD(BoxCorners, minZ, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(BoxCorners, minY, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(BoxCorners, minX, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(BoxCorners, minW, call.ram, r[16].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[3].ud[0] = sx((r[2].uw[0] << 2) + r[17].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x16eed0, 0x1a2cf4)) // CEditArea::GetPartsBox
                    return;
            }
        }
    L1a2cf4:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a2c80, 0x1a2ca0, 0x1a2cf4);

    // CEditGround::GetPeoplePos(int, float *): it calls CEditGround::GetPartsObject, sceVu0CopyVector,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition, CFrame::GetRotation,
    // AngleLimit.
    DC_ROUTINE(0x1a2d10, "GetPeoplePos__11CEditGroundFiPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1a2d80: goto L1a2d80;
        case 0x1a2da8: goto L1a2da8;
        case 0x1a2dd0: goto L1a2dd0;
        case 0x1a2de0: goto L1a2de0;
        case 0x1a2df8: goto L1a2df8;
        case 0x1a2e10: goto L1a2e10;
        case 0x1a2e2c: goto L1a2e2c;
        case 0x1a2e3c: goto L1a2e3c;
        case 0x1a2e50: goto L1a2e50;
        case 0x1a2d38: goto L1a2d38;
        default: break;
        }
        call.open(0x70, saves);
        r[16] = r[6];
        r[6] = {};
        goto L1a2e64;
        for (;;)
        {
        L1a2d38:
            r[1].ud[0] = sx(((r[6].uw[0] << 2) + r[4].uw[0]) + 0x20000u);
            r[17].ud[0] = sx(DC_MEMBER(CEditGround, peoplePoints[0], call.ram, r[1].uw[0] + 0x758));
            r[3].ud[0] = sx(DC_FIELD(EdEventPoint, kind, call.ram, r[17].uw[0]));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(DC_FIELD(EdEventPoint, value20, call.ram, r[17].uw[0]));
                if (r[2].ud[0] == r[5].ud[0])
                {
                    r[18].ud[0] = sx(DC_FIELD(EdEventPoint, object, call.ram, r[17].uw[0]));
                    r[5].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[18].uw[0]));
                    if (sd(r[5].ud[0]) >= 0)
                    {
                        if (call.callGuest(8, 0x1a1880, 0x1a2d80)) // CEditGround::GetPartsObject
                            return;
                    L1a2d80:
                        r[18] = r[2];
                    }
                    if (r[18].ud[0] == 0)
                    {
                        r[2] = {};
                        goto L1a2e80;
                    }
                    r[4] = r[16];
                    r[5].ud[0] = sx(r[17].uw[0] + 0x40);
                    if (call.callGuest(8, 0x121830, 0x1a2da8)) // sceVu0CopyVector
                        return;
                L1a2da8:
                    r[19].ud[0] = sx(DC_FIELD(CMapParts, frames[0], call.ram, r[18].uw[0]));
                    if (r[19].ud[0] == 0)
                    {
                        r[2] = {};
                        goto L1a2e80;
                    }
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x19a7b0, 0x1a2dd0)) // CMapParts::GetPosition
                        return;
                L1a2dd0:
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x127ee0, 0x1a2de0)) // CFrame::SetPosition
                        return;
                L1a2de0:
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[18].uw[0]) + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x1a2df8))
                        return;
                L1a2df8:
                    r[4] = r[19];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58);
                    if (call.callGuest(8, 0x128dc0, 0x1a2e10)) // CFrame::SetRotation
                        return;
                L1a2e10:
                    r[2].ud[0] = 0x3f800000;
                    word(call, r[16].uw[0] + 0xc) = r[2].uw[0];
                    r[4] = r[19];
                    r[5] = r[16];
                    r[6] = r[16];
                    if (call.callGuest(8, 0x128d60, 0x1a2e2c)) // CFrame::GetWorldPosition
                        return;
                L1a2e2c:
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x128e30, 0x1a2e3c)) // CFrame::GetRotation
                        return;
                L1a2e3c:
                    f[1] = DC_FIELD(EdEventPoint, point.y, call.ram, r[17].uw[0]);
                    f[0] = word(call, call.sp() + 0x64);
                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x123be0, 0x1a2e50)) // AngleLimit
                        return;
                L1a2e50:
                    word(call, r[16].uw[0] + 0xc) = f[0];
                    r[2] = r[17];
                    goto L1a2e80;
                }
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1a2e64:
            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
            r[2].ud[0] = sd(r[6].ud[0]) < sd(sx(word(call, r[1].uw[0] + 0x958))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a2d38))
                return;
        }
        r[2] = {};
    L1a2e80:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1a2d10, 0x1a2d80, 0x1a2da8, 0x1a2dd0, 0x1a2de0, 0x1a2df8, 0x1a2e10, 0x1a2e2c, 0x1a2e3c, 0x1a2e50,
               0x1a2d38);

    // CEditGround::DrawBaseGround(): it calls CEditArea::DrawGrid.
    DC_ROUTINE(0x1a2ea0, "DrawBaseGround__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a2edc: goto L1a2edc;
        case 0x1a2ec0: goto L1a2ec0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1a2ee0;
    L1a2ec0:
        r[3].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
        r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x16fef0, 0x1a2edc)) // CEditArea::DrawGrid
                return;
        L1a2edc:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a2ee0:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a2ec0))
                    return;
                goto L1a2ec0;
            }
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a2ea0, 0x1a2edc, 0x1a2ec0);

    // CEditGround::Draw(float, int, int, int, int, int): it calls CMapParts::DrawParts, CMapParts::GetPosition,
    // DistVector, CMapParts::ChangeDigData, MGGetAmbient, MGSetAmbient.
    DC_ROUTINE(0x1a2f10, "Draw__11CEditGroundFfiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a2fc8: goto L1a2fc8;
        case 0x1a2f74: goto L1a2f74;
        case 0x1a3054: goto L1a3054;
        case 0x1a306c: goto L1a306c;
        case 0x1a3094: goto L1a3094;
        case 0x1a30bc: goto L1a30bc;
        case 0x1a30dc: goto L1a30dc;
        case 0x1a30fc: goto L1a30fc;
        case 0x1a3108: goto L1a3108;
        case 0x1a2fe8: goto L1a2fe8;
        default: break;
        }
        call.open(0xd0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        f[20] = f[12];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[22] = r[8];
        r[21] = r[9];
        r[3].ud[0] = 0x270000;
        r[3].ud[0] = 0x26ae60;
        r[4].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[20] = {};
        goto L1a2fcc;
        for (;;)
        {
        L1a2f74:
            r[4].ud[0] = sx((r[20].uw[0] << 3) - r[20].uw[0]);
            r[4].ud[0] = sx((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[19].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, category, call.ram, r[1].uw[0] + 0x6024));
            if (r[3].ud[0] == r[18].ud[0])
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x5f40;
                r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                f[12] = f[20];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6] = r[22];
                r[7] = r[21];
                r[8] = {};
                if (call.callGuest(8, 0x19b260, 0x1a2fc8)) // CMapParts::DrawParts
                    return;
            }
        L1a2fc8:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1a2fcc:
            r[3].ud[0] = sd(r[20].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a2f74))
                return;
        }
        r[21].ud[0] = sx(r[19].uw[0] + 0x30);
        r[20] = {};
        goto L1a3110;
        for (;;)
        {
        L1a2fe8:
            r[3].ud[0] = sx(word(call, r[21].uw[0] + 0xe4));
            if (r[3].ud[0] == r[18].ud[0])
            {
                r[3].ud[0] = sx(word(call, r[21].uw[0] + 0xe8));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(word(call, r[21].uw[0] + 0xf4));
                    if (sd(r[3].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areaShown, call.ram, ((r[3].uw[0] << 2) + r[19].uw[0]) + 0x14));
                        if (r[3].ud[0] == 0)
                            goto L1a3108;
                    }
                    r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                    f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a309c;
                    }
                    r[4] = r[21];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x19a7b0, 0x1a3054)) // CMapParts::GetPosition
                        return;
                L1a3054:
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0x5f20;
                    r[5].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
                    if (call.callGuest(8, 0x123590, 0x1a306c)) // DistVector
                        return;
                L1a306c:
                    r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                    f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a309c;
                    }
                    r[4] = r[21];
                    if (call.callGuest(8, 0x19ace0, 0x1a3094)) // CMapParts::ChangeDigData
                        return;
                L1a3094:
                    if (r[2].ud[0] != 0)
                    {
                    L1a309c:
                        r[2].ud[0] = 0x270000;
                        r[2].ud[0] = 0x26ae70;
                        r[3].ud[0] = sx(call.sp() + 0xc0);
                        lq(call.ram, r[2].uw[0], &r[2]);
                        sq(call.ram, r[3].uw[0], &r[2]);
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x12dd30, 0x1a30bc)) // MGGetAmbient
                            return;
                    L1a30bc:
                        r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(CEditGround, focusPart, call.ram, r[1].uw[0] + 0x5f14));
                        if (r[2].ud[0] == r[20].ud[0])
                        {
                            r[4].ud[0] = sx(call.sp() + 0xc0);
                            if (call.callGuest(8, 0x12dd00, 0x1a30dc)) // MGSetAmbient
                                return;
                        }
                    L1a30dc:
                        r[4] = r[21];
                        f[12] = f[20];
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        r[6] = r[17];
                        r[7] = r[16];
                        r[8] = {};
                        if (call.callGuest(8, 0x19b260, 0x1a30fc)) // CMapParts::DrawParts
                            return;
                    L1a30fc:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x12dd00, 0x1a3108)) // MGSetAmbient
                            return;
                    }
                }
            }
        L1a3108:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            r[21].ud[0] = sx(r[21].uw[0] + 0x2a0);
        L1a3110:
            r[3].ud[0] = sd(r[20].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a2fe8))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1a2f10, 0x1a2fc8, 0x1a2f74, 0x1a3054, 0x1a306c, 0x1a3094, 0x1a30bc, 0x1a30dc, 0x1a30fc, 0x1a3108,
               0x1a2fe8);

    // CEditGround::StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_ROUTINE(0x1a3150, "StepWater__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a31a4: goto L1a31a4;
        case 0x1a3204: goto L1a3204;
        case 0x1a3218: goto L1a3218;
        case 0x1a3230: goto L1a3230;
        case 0x1a3264: goto L1a3264;
        case 0x1a327c: goto L1a327c;
        case 0x1a32b0: goto L1a32b0;
        case 0x1a32bc: goto L1a32bc;
        case 0x1a3300: goto L1a3300;
        case 0x1a31b8: goto L1a31b8;
        case 0x1a331c: goto L1a331c;
        case 0x1a318c: goto L1a318c;
        default: break;
        }
        call.open(0x80, saves);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x5040;
        r[18].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[16] = {};
        goto L1a3324;
        for (;;)
        {
        L1a318c:
            r[3].ud[0] = sx(DC_FIELD(CGroundWater, on, call.ram, r[18].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                if (call.callGuest(8, 0x161100, 0x1a31a4)) // CWater::CheckClip
                    return;
            L1a31a4:
                if (r[2].ud[0] == 0)
                {
                    r[17] = {};
                    goto L1a3304;
                    for (;;)
                    {
                    L1a31b8:
                        r[21].ud[0] = sx(r[17].uw[0] << 4);
                        r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                        r[22].ud[0] = sx(r[2].uw[0] + 0x5c);
                        f[0] = DC_MEMBER(CGroundWater, shakes[0].height, call.ram, r[2].uw[0] + 0x5c);
                        f[1] = 0;
                        {
                            const bool c = bozo::ps2f::eq(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a31f4;
                        }
                        f[0] = DC_MEMBER(CGroundWater, shakes[0].spread, call.ram, r[2].uw[0] + 0x58);
                        {
                            const bool c = bozo::ps2f::eq(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a3310;
                        }
                    L1a31f4:
                        r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                        f[12] = DC_MEMBER(CGroundWater, shakes[0].row, call.ram, r[2].uw[0] + 0x50);
                        if (call.callGuest(8, 0x1110b0, 0x1a3204)) // fptosi
                            return;
                    L1a3204:
                        r[19] = r[2];
                        r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                        f[12] = DC_MEMBER(CGroundWater, shakes[0].column, call.ram, r[2].uw[0] + 0x54);
                        if (call.callGuest(8, 0x1110b0, 0x1a3218)) // fptosi
                            return;
                    L1a3218:
                        r[20] = r[2];
                        if (sd(r[19].ud[0]) < 0)
                        {
                            r[19].ud[0] = sx(DC_MEMBER(CGroundWater, water.rows, call.ram, r[18].uw[0] + 0x90));
                            if (call.callGuest(8, 0x1046f8, 0x1a3230)) // rand
                                return;
                        L1a3230:
                            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[19].uw[0]), bozo::ps2f::fromInt(r[2].uw[0]));
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1a3264)) // fptosi
                                return;
                        L1a3264:
                            r[19] = r[2];
                        }
                        if (sd(r[20].ud[0]) < 0)
                        {
                            r[20].ud[0] = sx(DC_MEMBER(CGroundWater, water.rows, call.ram, r[18].uw[0] + 0x90));
                            if (call.callGuest(8, 0x1046f8, 0x1a327c)) // rand
                                return;
                        L1a327c:
                            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[20].uw[0]), bozo::ps2f::fromInt(r[2].uw[0]));
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1a32b0)) // fptosi
                                return;
                        L1a32b0:
                            r[20] = r[2];
                        }
                        if (call.callGuest(8, 0x1046f8, 0x1a32bc)) // rand
                            return;
                    L1a32bc:
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        r[2].ud[0] = 0x4f000000;
                        f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, DC_MEMBER(CGroundWater, shakes[0].spread, call.ram, (r[21].uw[0] + r[18].uw[0]) + 0x58), f[1]), r[2].uw[0]);
                        f[0] = DC_MEMBER(CGroundWater, shakes[0].height, call.ram, r[22].uw[0]);
                        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                        r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                        r[5] = r[19];
                        r[6] = r[20];
                        if (call.callGuest(8, 0x161370, 0x1a3300)) // CWater::Shake
                            return;
                    L1a3300:
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    L1a3304:
                        r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1a31b8))
                            return;
                    }
                L1a3310:
                    r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                    if (call.callGuest(8, 0x1611d0, 0x1a331c)) // CWater::Hamon
                        return;
                }
            }
        L1a331c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x3b0);
        L1a3324:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a318c))
                return;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1a3150, 0x1a31a4, 0x1a3204, 0x1a3218, 0x1a3230, 0x1a3264, 0x1a327c, 0x1a32b0, 0x1a32bc, 0x1a3300,
               0x1a31b8, 0x1a331c, 0x1a318c);

    // CEditGround::DrawWaterSurface(CCamera *): it calls CCamera::GetPos, CCamera::GetDir, sceVu0Normalize,
    // sceVu0CopyVector, CEditGround::GetPartsObject, CFrame::SearchFrame, CMapParts::GetPosition, DistVector and
    // others.
    DC_ROUTINE(0x1a3360, "DrawWaterSurface__11CEditGroundFP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a33a0: goto L1a33a0;
        case 0x1a33b0: goto L1a33b0;
        case 0x1a33c4: goto L1a33c4;
        case 0x1a33f0: goto L1a33f0;
        case 0x1a3408: goto L1a3408;
        case 0x1a3438: goto L1a3438;
        case 0x1a3464: goto L1a3464;
        case 0x1a34a0: goto L1a34a0;
        case 0x1a34c8: goto L1a34c8;
        case 0x1a34e4: goto L1a34e4;
        case 0x1a34f4: goto L1a34f4;
        case 0x1a350c: goto L1a350c;
        case 0x1a3524: goto L1a3524;
        case 0x1a35ac: goto L1a35ac;
        case 0x1a35bc: goto L1a35bc;
        case 0x1a35c4: goto L1a35c4;
        case 0x1a35e0: goto L1a35e0;
        case 0x1a33d0: goto L1a33d0;
        default: break;
        }
        call.open(0xa0, saves);
        r[20] = r[4];
        r[16] = r[5];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x5040;
        r[17].ud[0] = sx(r[20].uw[0] + r[1].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x124670, 0x1a33a0)) // CCamera::GetPos
            return;
    L1a33a0:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1243a0, 0x1a33b0)) // CCamera::GetDir
            return;
    L1a33b0:
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = 0;
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1a33c4)) // sceVu0Normalize
            return;
    L1a33c4:
        r[16] = {};
        goto L1a35e8;
        for (;;)
        {
        L1a33d0:
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x20));
            if (r[3].ud[0] != 0)
            {
                r[18].ud[0] = sx(r[17].uw[0] + 0x90);
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(r[17].uw[0] + 0x40);
                if (call.callGuest(8, 0x121830, 0x1a33f0)) // sceVu0CopyVector
                    return;
            L1a33f0:
                r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x34));
                if (sd(r[5].ud[0]) < 0)
                    goto L1a352c;
                r[4] = r[20];
                if (call.callGuest(8, 0x1a1880, 0x1a3408)) // CEditGround::GetPartsObject
                    return;
            L1a3408:
                r[19] = r[2];
                if (r[19].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[19].uw[0]));
                    if (r[4].ud[0] != 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            r[5] = r[17];
                            if (call.callGuest(8, 0x128700, 0x1a3438)) // CFrame::SearchFrame
                                return;
                        L1a3438:
                            r[4] = r[2];
                            if (r[4].ud[0] != 0)
                            {
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrame, attr.drawFlags, call.ram, r[4].uw[0]))) & 0x1;
                                if (r[3].ud[0] == 0)
                                    goto L1a35e0;
                            }
                        }
                    }
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x19a7b0, 0x1a3464)) // CMapParts::GetPosition
                        return;
                L1a3464:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a34d0;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0x5f20;
                    r[5].ud[0] = sx(r[20].uw[0] + r[1].uw[0]);
                    if (call.callGuest(8, 0x123590, 0x1a34a0)) // DistVector
                        return;
                L1a34a0:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a34d0;
                    }
                    r[4] = r[19];
                    if (call.callGuest(8, 0x19ace0, 0x1a34c8)) // CMapParts::ChangeDigData
                        return;
                L1a34c8:
                    if (r[2].ud[0] != 0)
                    {
                    L1a34d0:
                        r[4].ud[0] = sx(call.sp() + 0x70);
                        r[5] = r[4];
                        r[6].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x1217a0, 0x1a34e4)) // sceVu0AddVector
                            return;
                    L1a34e4:
                        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x127ee0, 0x1a34f4)) // CFrame::SetPosition
                            return;
                    L1a34f4:
                        r[4] = r[19];
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[19].uw[0]) + 0x58));
                        if (call.callGuest(8, r[25].uw[0], 0x1a350c))
                            return;
                    L1a350c:
                        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
                        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
                        f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94);
                        f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98);
                        if (call.callGuest(8, 0x128dc0, 0x1a3524)) // CFrame::SetRotation
                            return;
                    L1a3524:
                        goto L1a35bc;
                    L1a352c:
                        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
                        if (r[2].ud[0] != 0)
                        {
                            f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
                            r[2].ud[0] = 0x42480000;
                            f[1] = r[2].uw[0];
                            f[0] = bozo::fadd(call.ctx, f[2], bozo::fmul(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80)));
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = f[0];
                        }
                        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x28));
                        if (r[2].ud[0] != 0)
                        {
                            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = f[0];
                        }
                        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x2c));
                        if (r[2].ud[0] != 0)
                        {
                            f[2] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
                            r[2].ud[0] = 0x42480000;
                            f[1] = r[2].uw[0];
                            f[0] = bozo::fadd(call.ctx, f[2], bozo::fmul(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88)));
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78) = f[0];
                        }
                        f[13] = 0;
                        f[14] = f[13];
                        f[12] = f[13];
                        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
                        if (call.callGuest(8, 0x128dc0, 0x1a35ac)) // CFrame::SetRotation
                            return;
                    L1a35ac:
                        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x127ee0, 0x1a35bc)) // CFrame::SetPosition
                            return;
                    L1a35bc:
                        if (call.callGuest(8, 0x12e280, 0x1a35c4)) // GetVif1Packet
                            return;
                    L1a35c4:
                        r[4] = r[18];
                        r[3].ud[0] = 0x1c70000;
                        r[5].ud[0] = 0x1c75520;
                        r[6] = r[2];
                        r[7] = {};
                        if (call.callGuest(8, 0x160f20, 0x1a35e0)) // CWater::DrawVu1
                            return;
                    }
                }
            }
        L1a35e0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x3b0);
        L1a35e8:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a33d0))
                return;
        }
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a3360, 0x1a33a0, 0x1a33b0, 0x1a33c4, 0x1a33f0, 0x1a3408, 0x1a3438, 0x1a3464, 0x1a34a0, 0x1a34c8,
               0x1a34e4, 0x1a34f4, 0x1a350c, 0x1a3524, 0x1a35ac, 0x1a35bc, 0x1a35c4, 0x1a35e0, 0x1a33d0);

    // CEditGround::DrawWater(int): it calls CMapParts::GetPosition, CMapParts::GetWidth, CMapParts::GetHeight,
    // CEditArea::GetUnitSize, sceVu0CopyVector.
    DC_ROUTINE(0x1a3620, "DrawWater__11CEditGroundFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a36bc: goto L1a36bc;
        case 0x1a3710: goto L1a3710;
        case 0x1a3724: goto L1a3724;
        case 0x1a3744: goto L1a3744;
        case 0x1a375c: goto L1a375c;
        case 0x1a3780: goto L1a3780;
        case 0x1a37c8: goto L1a37c8;
        case 0x1a37dc: goto L1a37dc;
        case 0x1a37ec: goto L1a37ec;
        case 0x1a3810: goto L1a3810;
        case 0x1a3824: goto L1a3824;
        case 0x1a3848: goto L1a3848;
        case 0x1a385c: goto L1a385c;
        case 0x1a387c: goto L1a387c;
        case 0x1a3890: goto L1a3890;
        case 0x1a365c: goto L1a365c;
        case 0x1a38f8: goto L1a38f8;
        case 0x1a38b0: goto L1a38b0;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[16].ud[0] = sx(r[20].uw[0] + 0x30);
        r[17] = {};
        goto L1a3898;
    L1a365c:
        r[1].ud[0] = sx(r[20].uw[0] + 0x20000u);
        r[3].ud[0] = sx(DC_MEMBER(CEditGround, waterOff, call.ram, r[1].uw[0] + 0x95c));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[16].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[16].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areaShown, call.ram, ((r[3].uw[0] << 2) + r[20].uw[0]) + 0x14));
                    if (r[3].ud[0] == 0)
                        goto L1a3890;
                }
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[2].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
                r[18].ud[0] = sx(r[2].uw[0] + 0x1260);
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x19a7b0, 0x1a36bc)) // CMapParts::GetPosition
                    return;
            L1a36bc:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[16].uw[0]));
                r[3].ud[0] = 4;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 5;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 2;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                goto L1a3890;
                            }
                        }
                    }
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x14));
                    if (call.callGuest(8, r[25].uw[0], 0x1a3710))
                        return;
                L1a3710:
                    r[4] = r[18];
                    r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x94));
                    if (call.callGuest(8, r[25].uw[0], 0x1a3724))
                        return;
                L1a3724:
                    goto L1a3890;
                }
                r[3].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[16].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[4] = r[16];
                    if (call.callGuest(8, 0x19aa20, 0x1a3744)) // CMapParts::GetWidth
                        return;
                L1a3744:
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[4] = r[16];
                        if (call.callGuest(8, 0x19aa80, 0x1a375c)) // CMapParts::GetHeight
                            return;
                    L1a375c:
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = sx((DC_FIELD(CMapParts, areaNo, call.ram, r[16].uw[0]) << 2) + r[20].uw[0]);
                            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
                            if (call.callGuest(8, 0x170200, 0x1a3780)) // CEditArea::GetUnitSize
                                return;
                        L1a3780:
                            f[20] = f[0];
                            f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
                            r[2].ud[0] = 0x3f000000;
                            f[2] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = bozo::fadd(call.ctx, f[1], f[2]);
                            r[21].ud[0] = sx(call.sp() + 0x88);
                            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[21].uw[0]), f[2]);
                            DC_MEMBER(FVector, z, call.ram, r[21].uw[0]) = f[0];
                            r[4] = r[18];
                            r[5].ud[0] = sx(call.sp() + 0x80);
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1a37c8))
                                return;
                        L1a37c8:
                            r[4] = r[18];
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x94));
                            if (call.callGuest(8, r[25].uw[0], 0x1a37dc))
                                return;
                        L1a37dc:
                            r[4].ud[0] = sx(call.sp() + 0x90);
                            r[5].ud[0] = sx(call.sp() + 0x80);
                            if (call.callGuest(8, 0x121830, 0x1a37ec)) // sceVu0CopyVector
                                return;
                        L1a37ec:
                            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80), f[20]);
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = f[0];
                            r[4] = r[18];
                            r[5].ud[0] = sx(call.sp() + 0x90);
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1a3810))
                                return;
                        L1a3810:
                            r[4] = r[18];
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x94));
                            if (call.callGuest(8, r[25].uw[0], 0x1a3824))
                                return;
                        L1a3824:
                            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[21].uw[0]), f[20]);
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = f[0];
                            r[4] = r[18];
                            r[5].ud[0] = sx(call.sp() + 0x90);
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1a3848))
                                return;
                        L1a3848:
                            r[4] = r[18];
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x94));
                            if (call.callGuest(8, r[25].uw[0], 0x1a385c))
                                return;
                        L1a385c:
                            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = f[0];
                            r[4] = r[18];
                            r[5].ud[0] = sx(call.sp() + 0x90);
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1a387c))
                                return;
                        L1a387c:
                            r[4] = r[18];
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x94));
                            if (call.callGuest(8, r[25].uw[0], 0x1a3890))
                                return;
                        }
                    }
                }
            }
        L1a3890:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[16].ud[0] = sx(r[16].uw[0] + 0x2a0);
        L1a3898:
            r[3].ud[0] = sd(r[17].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a365c))
                    return;
                goto L1a365c;
            }
        }
        r[16] = {};
        goto L1a38fc;
        for (;;)
        {
        L1a38b0:
            r[4].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[4].ud[0] = sx((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[20].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, category, call.ram, r[1].uw[0] + 0x6024));
            if (r[3].ud[0] == r[19].ud[0])
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x5f40;
                r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x94));
                if (call.callGuest(8, r[25].uw[0], 0x1a38f8))
                    return;
            }
        L1a38f8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a38fc:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a38b0))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a3620, 0x1a36bc, 0x1a3710, 0x1a3724, 0x1a3744, 0x1a375c, 0x1a3780, 0x1a37c8, 0x1a37dc, 0x1a37ec,
               0x1a3810, 0x1a3824, 0x1a3848, 0x1a385c, 0x1a387c, 0x1a3890, 0x1a365c, 0x1a38f8, 0x1a38b0);

    // CEditGround::DrawRipple(int): it calls CMapParts::GetPosition, DistVector, CMapParts::ChangeDigData,
    // CFrame::SetPosition, CMapParts::GetRotY, CMapParts::SetRotY, CFrame::SetRotation, MGDraw.
    DC_ROUTINE(0x1a3940, "DrawRipple__11CEditGroundFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a3a00: goto L1a3a00;
        case 0x1a3a18: goto L1a3a18;
        case 0x1a3a40: goto L1a3a40;
        case 0x1a3a64: goto L1a3a64;
        case 0x1a3a74: goto L1a3a74;
        case 0x1a3a80: goto L1a3a80;
        case 0x1a3a90: goto L1a3a90;
        case 0x1a3aa8: goto L1a3aa8;
        case 0x1a3ac0: goto L1a3ac0;
        case 0x1a3acc: goto L1a3acc;
        case 0x1a3974: goto L1a3974;
        case 0x1a3b60: goto L1a3b60;
        case 0x1a3b70: goto L1a3b70;
        case 0x1a3b88: goto L1a3b88;
        case 0x1a3ba0: goto L1a3ba0;
        case 0x1a3bac: goto L1a3bac;
        case 0x1a3aec: goto L1a3aec;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[16].ud[0] = sx(r[19].uw[0] + 0x30);
        r[17] = {};
        goto L1a3ad4;
    L1a3974:
        r[1].ud[0] = sx(r[19].uw[0] + 0x20000u);
        r[3].ud[0] = sx(DC_MEMBER(CEditGround, waterOff, call.ram, r[1].uw[0] + 0x95c));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[16].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(CMapParts, shown, call.ram, r[16].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[16].uw[0]));
                        if (sd(r[3].ud[0]) >= 0)
                        {
                            r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areaShown, call.ram, ((r[3].uw[0] << 2) + r[19].uw[0]) + 0x14));
                            if (r[3].ud[0] == 0)
                                goto L1a3acc;
                        }
                        r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                        f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a3a48;
                        }
                        r[4] = r[16];
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x19a7b0, 0x1a3a00)) // CMapParts::GetPosition
                            return;
                    L1a3a00:
                        r[4].ud[0] = sx(call.sp() + 0x70);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0x5f20;
                        r[5].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
                        if (call.callGuest(8, 0x123590, 0x1a3a18)) // DistVector
                            return;
                    L1a3a18:
                        r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                        f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a3a48;
                        }
                        r[4] = r[16];
                        if (call.callGuest(8, 0x19ace0, 0x1a3a40)) // CMapParts::ChangeDigData
                            return;
                    L1a3a40:
                        if (r[2].ud[0] != 0)
                        {
                        L1a3a48:
                            r[3].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[16].uw[0]));
                            if (r[3].ud[0] != 0)
                            {
                                r[4] = r[16];
                                r[5].ud[0] = sx(call.sp() + 0x60);
                                if (call.callGuest(8, 0x19a7b0, 0x1a3a64)) // CMapParts::GetPosition
                                    return;
                            L1a3a64:
                                r[4].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[16].uw[0]));
                                r[5].ud[0] = sx(call.sp() + 0x60);
                                if (call.callGuest(8, 0x127ee0, 0x1a3a74)) // CFrame::SetPosition
                                    return;
                            L1a3a74:
                                r[4] = r[16];
                                if (call.callGuest(8, 0x19a8b0, 0x1a3a80)) // CMapParts::GetRotY
                                    return;
                            L1a3a80:
                                r[4] = r[16];
                                r[5] = r[2];
                                if (call.callGuest(8, 0x19a850, 0x1a3a90)) // CMapParts::SetRotY
                                    return;
                            L1a3a90:
                                r[4] = r[16];
                                r[5].ud[0] = sx(call.sp() + 0x60);
                                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[16].uw[0]) + 0x58));
                                if (call.callGuest(8, r[25].uw[0], 0x1a3aa8))
                                    return;
                            L1a3aa8:
                                r[4].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[16].uw[0]));
                                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
                                f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
                                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
                                if (call.callGuest(8, 0x128dc0, 0x1a3ac0)) // CFrame::SetRotation
                                    return;
                            L1a3ac0:
                                r[4].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[16].uw[0]));
                                if (call.callGuest(8, 0x12ed80, 0x1a3acc)) // MGDraw
                                    return;
                            }
                        }
                    }
                }
            }
        L1a3acc:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[16].ud[0] = sx(r[16].uw[0] + 0x2a0);
        L1a3ad4:
            r[3].ud[0] = sd(r[17].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a3974))
                    return;
                goto L1a3974;
            }
        }
        r[16] = {};
        goto L1a3bb0;
        for (;;)
        {
        L1a3aec:
            r[4].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[4].ud[0] = sx((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[19].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, category, call.ram, r[1].uw[0] + 0x6024));
            if (r[3].ud[0] == r[18].ud[0])
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x6044;
                r[17].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(CMapParts, subFrame, call.ram, r[17].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CMapParts, shown, call.ram, r[1].uw[0] + 0x6004));
                    if (r[3].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0x5f40;
                        r[20].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[4] = r[20];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x19a7b0, 0x1a3b60)) // CMapParts::GetPosition
                            return;
                    L1a3b60:
                        r[4].ud[0] = sx(DC_MEMBER(CMapParts, subFrame, call.ram, r[17].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x127ee0, 0x1a3b70)) // CFrame::SetPosition
                            return;
                    L1a3b70:
                        r[4] = r[20];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[20].uw[0]) + 0x58));
                        if (call.callGuest(8, r[25].uw[0], 0x1a3b88))
                            return;
                    L1a3b88:
                        r[4].ud[0] = sx(DC_MEMBER(CMapParts, subFrame, call.ram, r[17].uw[0]));
                        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
                        f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
                        f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
                        if (call.callGuest(8, 0x128dc0, 0x1a3ba0)) // CFrame::SetRotation
                            return;
                    L1a3ba0:
                        r[4].ud[0] = sx(DC_MEMBER(CMapParts, subFrame, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x12ed80, 0x1a3bac)) // MGDraw
                            return;
                    }
                }
            }
        L1a3bac:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a3bb0:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a3aec))
                return;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1a3940, 0x1a3a00, 0x1a3a18, 0x1a3a40, 0x1a3a64, 0x1a3a74, 0x1a3a80, 0x1a3a90, 0x1a3aa8, 0x1a3ac0,
               0x1a3acc, 0x1a3974, 0x1a3b60, 0x1a3b70, 0x1a3b88, 0x1a3ba0, 0x1a3bac, 0x1a3aec);

    // CEditGround::DrawShadow(int, float, float): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::ChangeDigData, sceVu0ApplyMatrix, CMapObject::DrawShade, CMapObject::DrawShadow, sceVu0CopyVector.
    DC_ROUTINE(0x1a3be0, "DrawShadow__11CEditGroundFiff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a3cc0: goto L1a3cc0;
        case 0x1a3cd8: goto L1a3cd8;
        case 0x1a3d00: goto L1a3d00;
        case 0x1a3d18: goto L1a3d18;
        case 0x1a3d38: goto L1a3d38;
        case 0x1a3d68: goto L1a3d68;
        case 0x1a3db0: goto L1a3db0;
        case 0x1a3df0: goto L1a3df0;
        case 0x1a3c54: goto L1a3c54;
        case 0x1a3e5c: goto L1a3e5c;
        case 0x1a3e7c: goto L1a3e7c;
        case 0x1a3eb0: goto L1a3eb0;
        case 0x1a3ef0: goto L1a3ef0;
        case 0x1a3e10: goto L1a3e10;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        f[21] = f[12];
        f[20] = f[13];
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1a3c44;
        }
        r[3].ud[0] = 0xffffffffff670000ull;
        r[3].ud[0] = r[3].ud[0] | 0x6980;
        f[0] = r[3].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
    L1a3c44:
        r[17].ud[0] = sx(r[19].uw[0] + 0x30);
        r[16] = {};
        goto L1a3df8;
        for (;;)
        {
        L1a3c54:
            r[3].ud[0] = sx(DC_FIELD(CMapParts, category, call.ram, r[17].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[17].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[17].uw[0]));
                    if (sd(r[3].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areaShown, call.ram, ((r[3].uw[0] << 2) + r[19].uw[0]) + 0x14));
                        if (r[3].ud[0] == 0)
                            goto L1a3df0;
                    }
                    r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                    f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a3d08;
                    }
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x19a7b0, 0x1a3cc0)) // CMapParts::GetPosition
                        return;
                L1a3cc0:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0x5f20;
                    r[5].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
                    if (call.callGuest(8, 0x123590, 0x1a3cd8)) // DistVector
                        return;
                L1a3cd8:
                    r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                    f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a3d08;
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x19ace0, 0x1a3d00)) // CMapParts::ChangeDigData
                        return;
                L1a3d00:
                    if (r[2].ud[0] != 0)
                    {
                    L1a3d08:
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x19a7b0, 0x1a3d18)) // CMapParts::GetPosition
                            return;
                    L1a3d18:
                        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x7c) = 0x3f800000;
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[2].ud[0] = 0x1c70000;
                        r[5].ud[0] = 0x1c75530;
                        r[6].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x121588, 0x1a3d38)) // sceVu0ApplyMatrix
                            return;
                    L1a3d38:
                        f[1] = DC_FIELD(CMapParts, word120, call.ram, r[17].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a3d7c;
                        }
                        if (r[18].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0x80);
                            if (call.callGuest(8, 0x123560, 0x1a3d68)) // DistVector
                                return;
                        L1a3d68:
                            f[1] = DC_FIELD(CMapParts, word120, call.ram, r[17].uw[0]);
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1a3df0;
                            }
                        }
                    L1a3d7c:
                        r[20].ud[0] = sx(call.sp() + 0x88);
                        f[0] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a3df0;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a3df0;
                        }
                        r[4] = r[17];
                        if (call.callGuest(8, 0x157870, 0x1a3db0)) // CMapObject::DrawShade
                            return;
                    L1a3db0:
                        r[3].ud[0] = sx(DC_FIELD(CMapParts, extraModelA, call.ram, r[17].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[5].ud[0] = 0 < r[18].ud[0] ? 1 : 0;
                            f[1] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                            r[2].ud[0] = 0x43960000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1a3de4;
                            }
                            r[5].ud[0] = 1;
                        L1a3de4:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x157760, 0x1a3df0)) // CMapObject::DrawShadow
                                return;
                        }
                    }
                }
            }
        L1a3df0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x2a0);
        L1a3df8:
            r[3].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a3c54))
                return;
        }
        r[16] = {};
        goto L1a3ef4;
        for (;;)
        {
        L1a3e10:
            r[4].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x5f40;
            r[17].ud[0] = sx((r[19].uw[0] + (((r[4].uw[0] << 2) - r[4].uw[0]) << 5)) + r[1].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(CMapObject, category, call.ram, r[17].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapObject, index, call.ram, r[17].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x70);
                    r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                    if (call.callGuest(8, 0x121830, 0x1a3e5c)) // sceVu0CopyVector
                        return;
                L1a3e5c:
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0x7c) = 0x3f800000;
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[2].ud[0] = 0x1c70000;
                    r[5].ud[0] = 0x1c75530;
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x121588, 0x1a3e7c)) // sceVu0ApplyMatrix
                        return;
                L1a3e7c:
                    r[20].ud[0] = sx(call.sp() + 0x88);
                    f[0] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[21]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1a3ef0;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1a3ef0;
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x157870, 0x1a3eb0)) // CMapObject::DrawShade
                        return;
                L1a3eb0:
                    r[3].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[17].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                        r[5].ud[0] = 0 < r[18].ud[0] ? 1 : 0;
                        f[1] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                        r[2].ud[0] = 0x43960000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a3ee4;
                        }
                        r[5].ud[0] = 1;
                    L1a3ee4:
                        r[4] = r[17];
                        if (call.callGuest(8, 0x157760, 0x1a3ef0)) // CMapObject::DrawShadow
                            return;
                    }
                }
            }
        L1a3ef0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a3ef4:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a3e10))
                return;
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a3be0, 0x1a3cc0, 0x1a3cd8, 0x1a3d00, 0x1a3d18, 0x1a3d38, 0x1a3d68, 0x1a3db0, 0x1a3df0, 0x1a3c54,
               0x1a3e5c, 0x1a3e7c, 0x1a3eb0, 0x1a3ef0, 0x1a3e10);

    // CEditGround::DrawEffect(CCameraFollow *, float, CEffectGroup *): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::DrawEffect.
    DC_ROUTINE(0x1a4610, "DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a46a4: goto L1a46a4;
        case 0x1a46bc: goto L1a46bc;
        case 0x1a46f0: goto L1a46f0;
        case 0x1a4650: goto L1a4650;
        case 0x1a4748: goto L1a4748;
        case 0x1a4710: goto L1a4710;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        f[20] = f[12];
        r[18] = r[6];
        r[17].ud[0] = sx(r[20].uw[0] + 0x30);
        r[16] = {};
        goto L1a46f8;
        for (;;)
        {
        L1a4650:
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xf4));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areaShown, call.ram, ((r[3].uw[0] << 2) + r[20].uw[0]) + 0x14));
                if (r[3].ud[0] == 0)
                    goto L1a46f0;
            }
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1a46d8;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x19a7b0, 0x1a46a4)) // CMapParts::GetPosition
                return;
        L1a46a4:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x5f20;
            r[5].ud[0] = sx(r[20].uw[0] + r[1].uw[0]);
            if (call.callGuest(8, 0x123590, 0x1a46bc)) // DistVector
                return;
        L1a46bc:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1a46f0;
            }
        L1a46d8:
            r[4] = r[17];
            r[5] = r[19];
            f[12] = f[20];
            r[6] = r[18];
            if (call.callGuest(8, 0x19b550, 0x1a46f0)) // CMapParts::DrawEffect
                return;
        L1a46f0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x2a0);
        L1a46f8:
            r[3].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a4650))
                return;
        }
        r[16] = {};
        goto L1a474c;
        for (;;)
        {
        L1a4710:
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[2].ud[0] = sx(r[20].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x5f40;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5] = r[19];
            f[12] = f[20];
            r[6] = r[18];
            if (call.callGuest(8, 0x19b550, 0x1a4748)) // CMapParts::DrawEffect
                return;
        L1a4748:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a474c:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a4710))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1a4610, 0x1a46a4, 0x1a46bc, 0x1a46f0, 0x1a4650, 0x1a4748, 0x1a4710);

    // CEditGround::Save(char *): it calls CMapParts::GetPosition, WriteFile.
    DC_ROUTINE(0x1a4780, "Save__11CEditGroundFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a4804: goto L1a4804;
        case 0x1a4860: goto L1a4860;
        case 0x1a47c4: goto L1a47c4;
        case 0x1a48e0: goto L1a48e0;
        default: break;
        }
        call.open(0x1020, saves);
        r[21] = r[4];
        r[16].ud[0] = sx(call.sp() + 0x70);
        r[17].ud[0] = sx(r[16].uw[0] + 0x8);
        r[2].ud[0] = 8;
        DC_FIELD(TownPartsFile, recordsOffset, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(TownPartsFile, count, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        r[18] = {};
        goto L1a4898;
        for (;;)
        {
        L1a47c4:
            r[3].ud[0] = sx((r[18].uw[0] << 3) - r[18].uw[0]);
            r[2].ud[0] = sx(r[21].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[19].ud[0] = sx(r[2].uw[0] + 0x30);
            r[20].ud[0] = sx(DC_MEMBER(CMapParts, index, call.ram, r[2].uw[0] + 0x118));
            if (sd(r[20].ud[0]) >= 0)
            {
                r[5].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[19].uw[0] + 0x118));
                if (sd(r[5].ud[0]) > 0)
                {
                    r[4] = {};
                    goto L1a4844;
                    for (;;)
                    {
                    L1a4804:
                        r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                        r[6].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30));
                        r[3].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
                        r[3].ud[0] = sx((((r[3].uw[0] << 2) - r[3].uw[0]) << 5) + r[6].uw[0]);
                        r[2].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[3].uw[0]));
                        if (r[5].ud[0] == r[2].ud[0])
                        {
                            r[20].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[3].uw[0]));
                            goto L1a4850;
                        }
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1a4844:
                        r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1a4804))
                            return;
                    }
                }
            L1a4850:
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x1010);
                if (call.callGuest(8, 0x19a7b0, 0x1a4860)) // CMapParts::GetPosition
                    return;
            L1a4860:
                DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(CMapParts, turns, call.ram, r[19].uw[0] + 0xf8))));
                DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1010);
                DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1014);
                f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1018);
                DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]) = f[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x10);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsFile, count, call.ram, r[16].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(TownPartsFile, count, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1a4898:
            r[2].ud[0] = sd(r[18].ud[0]) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a47c4))
                return;
        }
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]) = 0;
        r[5].ud[0] = sx(call.sp() + 0x70);
        DC_FIELD(TownPartsFile, size, call.ram, r[16].uw[0]) = static_cast<uint16_t>((r[17].uw[0] + 0x10) - r[5].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsFile, size, call.ram, r[16].uw[0])));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b430;
        if (call.callGuest(8, 0x13f620, 0x1a48e0)) // WriteFile
            return;
    L1a48e0:
        call.close(0x1020, saves);
    }
    DC_RESUMES(0x1a4780, 0x1a4804, 0x1a4860, 0x1a47c4, 0x1a48e0);

    // CEditGround::Load(char *): it calls CEditGround::Clear, LoadFile2, CMapParts::ChangeAltData,
    // CEditGround::SetMapParts, CEditArea::RemakeGrid.
    DC_ROUTINE(0x1a4910, "Load__11CEditGroundFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a493c: goto L1a493c;
        case 0x1a4964: goto L1a4964;
        case 0x1a49d4: goto L1a49d4;
        case 0x1a4a10: goto L1a4a10;
        case 0x1a4990: goto L1a4990;
        case 0x1a4af8: goto L1a4af8;
        case 0x1a4aa0: goto L1a4aa0;
        case 0x1a4b48: goto L1a4b48;
        case 0x1a4a38: goto L1a4a38;
        case 0x1a4c00: goto L1a4c00;
        case 0x1a4b70: goto L1a4b70;
        case 0x1a4c44: goto L1a4c44;
        case 0x1a4c50: goto L1a4c50;
        case 0x1a4c24: goto L1a4c24;
        default: break;
        }
        call.open(0x1000, saves);
        r[20] = r[4];
        r[17] = r[5];
        if (call.callGuest(8, 0x1a5510, 0x1a493c)) // CEditGround::Clear
            return;
    L1a493c:
        r[16].ud[0] = sx(call.sp() + 0x60);
        if (r[17].ud[0] != 0)
            goto L1a4974;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b450;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x1a4964)) // LoadFile2
            return;
    L1a4964:
        if (r[2].ud[0] == 0)
        {
            goto L1a4c60;
        L1a4974:
            r[16] = r[17];
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsFile, recordsOffset, call.ram, r[16].uw[0])));
        r[18].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[17] = r[18];
        r[19] = {};
        goto L1a4a18;
    L1a4990:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0])));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[3].ud[0]) < 24 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30));
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x19ac40, 0x1a49d4)) // CMapParts::ChangeAltData
                    return;
            L1a49d4:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    f[1] = r[2].uw[0];
                    f[12] = bozo::fadd(call.ctx, f[1], DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]));
                    f[0] = DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]);
                    f[14] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0])));
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0])));
                    r[4] = r[20];
                    f[13] = DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1a0470, 0x1a4a10)) // CEditGround::SetMapParts
                        return;
                }
            L1a4a10:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                r[17].ud[0] = sx(r[17].uw[0] + 0x10);
            L1a4a18:
                r[3].ud[0] = sd(r[19].ud[0]) < sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsFile, count, call.ram, r[16].uw[0])))) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1a4990))
                        return;
                    goto L1a4990;
                }
            }
        }
        r[17] = r[18];
        r[19] = {};
        goto L1a4b50;
    L1a4a38:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0])));
        if (sd(r[5].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30) + 0x118);
                r[6].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
                r[6].ud[0] = sx(word(call, r[3].uw[0] + (((r[6].uw[0] << 2) - r[6].uw[0]) << 5)));
                r[4].ud[0] = 3;
                if (r[6].ud[0] != r[4].ud[0])
                {
                    r[4].ud[0] = 5;
                    if (r[6].ud[0] != r[4].ud[0])
                        goto L1a4b18;
                }
                r[5] = {};
                goto L1a4b04;
            L1a4aa0:
                r[6].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
                r[6].ud[0] = sx(word(call, r[3].uw[0] + (((r[6].uw[0] << 2) - r[6].uw[0]) << 5)));
                r[4].ud[0] = 2;
                if (r[6].ud[0] == r[4].ud[0])
                {
                    r[2].ud[0] = 0x3f800000;
                    f[1] = r[2].uw[0];
                    f[12] = bozo::fadd(call.ctx, f[1], DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]));
                    f[0] = DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]);
                    f[14] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0])));
                    r[4] = r[20];
                    f[13] = DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1a0470, 0x1a4af8)) // CEditGround::SetMapParts
                        return;
                L1a4af8:
                }
                else
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L1a4b04:
                    r[4].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
                    if (r[4].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1a4aa0))
                            return;
                        goto L1a4aa0;
                    }
                    goto L1a4b48;
                L1a4b18:
                    r[2].ud[0] = 0x3f800000;
                    f[1] = r[2].uw[0];
                    f[12] = bozo::fadd(call.ctx, f[1], DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]));
                    f[0] = DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]);
                    f[14] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0])));
                    r[4] = r[20];
                    f[13] = DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1a0470, 0x1a4b48)) // CEditGround::SetMapParts
                        return;
                }
            L1a4b48:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                r[17].ud[0] = sx(r[17].uw[0] + 0x10);
            L1a4b50:
                r[3].ud[0] = sd(r[19].ud[0]) < sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsFile, count, call.ram, r[16].uw[0])))) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1a4a38))
                        return;
                    goto L1a4a38;
                }
            }
        }
        r[17] = r[18];
        r[19] = {};
        goto L1a4c08;
    L1a4b70:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0])));
        if (sd(r[5].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[6].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30));
                r[4].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
                r[4].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, ((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[6].uw[0]) + 0x118));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L1a4c00;
                    }
                }
                r[2].ud[0] = 0x3f800000;
                f[1] = r[2].uw[0];
                f[12] = bozo::fadd(call.ctx, f[1], DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]));
                f[0] = DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]);
                f[14] = bozo::fadd(call.ctx, f[1], f[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0])));
                r[4] = r[20];
                f[13] = DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]);
                if (call.callGuest(8, 0x1a0470, 0x1a4c00)) // CEditGround::SetMapParts
                    return;
            L1a4c00:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                r[17].ud[0] = sx(r[17].uw[0] + 0x10);
            L1a4c08:
                r[3].ud[0] = sd(r[19].ud[0]) < sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsFile, count, call.ram, r[16].uw[0])))) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1a4b70))
                        return;
                    goto L1a4b70;
                }
            }
        }
        r[19] = {};
        goto L1a4c54;
        for (;;)
        {
        L1a4c24:
            r[3].ud[0] = sx((r[19].uw[0] << 2) + r[20].uw[0]);
            r[16].ud[0] = sx(r[3].uw[0] + 0x4);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x16ecf0, 0x1a4c44)) // CEditArea::RemakeGrid
                    return;
            L1a4c44:
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x16ecf0, 0x1a4c50)) // CEditArea::RemakeGrid
                    return;
            }
        L1a4c50:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1a4c54:
            r[3].ud[0] = sd(r[19].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a4c24))
                return;
        }
    L1a4c60:
        call.close(0x1000, saves);
    }
    DC_RESUMES(0x1a4910, 0x1a493c, 0x1a4964, 0x1a49d4, 0x1a4a10, 0x1a4990, 0x1a4af8, 0x1a4aa0, 0x1a4b48, 0x1a4a38,
               0x1a4c00, 0x1a4b70, 0x1a4c44, 0x1a4c50, 0x1a4c24);

    // CEditGround::Save(int, CSaveData *): it calls CSaveData::GetParts, CMapParts::GetPosition.
    DC_ROUTINE(0x1a4c90, "Save__11CEditGroundFiP9CSaveData", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a4cc0: goto L1a4cc0;
        case 0x1a4d3c: goto L1a4d3c;
        case 0x1a4d98: goto L1a4d98;
        case 0x1a4cd8: goto L1a4cd8;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[4] = r[6];
        r[6].ud[0] = sx(call.sp() + 0x7c);
        if (call.callGuest(8, 0x158060, 0x1a4cc0)) // CSaveData::GetParts
            return;
    L1a4cc0:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
        {
            r[16] = {};
            goto L1a4dc4;
            for (;;)
            {
            L1a4cd8:
                r[4].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
                r[3].ud[0] = sx(r[20].uw[0] + (((r[4].uw[0] << 2) - r[4].uw[0]) << 5));
                r[18].ud[0] = sx(r[3].uw[0] + 0x30);
                r[19].ud[0] = sx(DC_MEMBER(CMapParts, index, call.ram, r[3].uw[0] + 0x118));
                if (sd(r[19].ud[0]) >= 0)
                {
                    r[5].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[18].uw[0] + 0x118));
                    r[2].ud[0] = 3;
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[5].ud[0] != r[2].ud[0])
                            {
                                goto L1a4d88;
                            }
                        }
                    }
                    r[4] = {};
                    goto L1a4d7c;
                L1a4d3c:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[6].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30));
                    r[3].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
                    r[3].ud[0] = sx((((r[3].uw[0] << 2) - r[3].uw[0]) << 5) + r[6].uw[0]);
                    r[2].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[3].uw[0]));
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        r[19].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[3].uw[0]));
                    }
                    else
                    {
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1a4d7c:
                        r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1a4d3c))
                                return;
                            goto L1a4d3c;
                        }
                    }
                L1a4d88:
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x19a7b0, 0x1a4d98)) // CMapParts::GetPosition
                        return;
                L1a4d98:
                    DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xf8)));
                    DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
                    DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
                    f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
                    DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]) = f[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x10);
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1a4dc4:
                r[3].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a4cd8))
                    return;
            }
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(TownPartsRecord, partsNo, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(TownPartsRecord, turns, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(TownPartsRecord, x, call.ram, r[17].uw[0]) = 0;
            DC_FIELD(TownPartsRecord, y, call.ram, r[17].uw[0]) = 0;
            DC_FIELD(TownPartsRecord, z, call.ram, r[17].uw[0]) = 0;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1a4c90, 0x1a4cc0, 0x1a4d3c, 0x1a4d98, 0x1a4cd8);

    // CEditGround::Load(int, CSaveData *): it calls CSaveData::GetParts, CEditGround::Load.
    DC_ROUTINE(0x1a4e10, "Load__11CEditGroundFiP9CSaveData", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a4e40: goto L1a4e40;
        case 0x1a4e64: goto L1a4e64;
        case 0x1a4ec4: goto L1a4ec4;
        default: break;
        }
        call.open(0x5050, saves);
        r[17] = r[4];
        r[18].ud[0] = sx(call.sp() + 0x40);
        r[16].ud[0] = sx(call.sp() + 0x48);
        r[4] = r[6];
        r[6].ud[0] = sx(call.sp() + 0x504c);
        if (call.callGuest(8, 0x158060, 0x1a4e40)) // CSaveData::GetParts
            return;
    L1a4e40:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x504c)));
            DC_FIELD(TownPartsFile, count, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = 8;
            DC_FIELD(TownPartsFile, recordsOffset, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[4] = {};
            goto L1a4e98;
            for (;;)
            {
            L1a4e64:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, partsNo, call.ram, r[2].uw[0])));
                DC_FIELD(TownPartsRecord, partsNo, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(TownPartsRecord, turns, call.ram, r[2].uw[0])));
                DC_FIELD(TownPartsRecord, turns, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                DC_FIELD(TownPartsRecord, x, call.ram, r[16].uw[0]) = DC_FIELD(TownPartsRecord, x, call.ram, r[2].uw[0]);
                DC_FIELD(TownPartsRecord, y, call.ram, r[16].uw[0]) = DC_FIELD(TownPartsRecord, y, call.ram, r[2].uw[0]);
                f[0] = DC_FIELD(TownPartsRecord, z, call.ram, r[2].uw[0]);
                DC_FIELD(TownPartsRecord, z, call.ram, r[16].uw[0]) = f[0];
                r[2].ud[0] = sx(r[2].uw[0] + 0x10);
                r[16].ud[0] = sx(r[16].uw[0] + 0x10);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1a4e98:
                r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(word(call, call.sp() + 0x504c))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a4e64))
                    return;
            }
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(TownPartsRecord, partsNo, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(TownPartsRecord, turns, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1a4910, 0x1a4ec4)) // CEditGround::Load
                return;
        }
    L1a4ec4:
        call.close(0x5050, saves);
    }
    DC_RESUMES(0x1a4e10, 0x1a4e40, 0x1a4e64, 0x1a4ec4);

    // CEditGround::PickUpPoly(CCPoly *, float, float, float): it calls CEditGround::PickUpPoly.
    DC_ROUTINE(0x1a4ee0, "PickUpPoly__11CEditGroundFP6CCPolyfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a4f40: goto L1a4f40;
        default: break;
        }
        call.open(0x30, saves);
        f[1] = 0x41f00000;
        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x10) = bozo::fadd(call.ctx, f[1], f[12]);
        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x20) = bozo::fsub(call.ctx, f[12], f[1]);
        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x18) = bozo::fadd(call.ctx, f[1], f[14]);
        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x28) = bozo::fsub(call.ctx, f[14], f[1]);
        r[2].ud[0] = 0x42c80000;
        f[1] = r[2].uw[0];
        DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x14) = bozo::fadd(call.ctx, f[1], f[13]);
        f[0] = bozo::fsub(call.ctx, f[13], f[1]);
        DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x24) = f[0];
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7] = {};
        if (call.callGuest(8, 0x1a4f50, 0x1a4f40)) // CEditGround::PickUpPoly
            return;
    L1a4f40:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a4ee0, 0x1a4f40);

    // CEditGround::PickUpPoly(CCPoly *, CBoxVu0, int): it calls CMapObject::GetCollisionFrame, CMapParts::CheckBox,
    // CFrame::PickUpNearPoly, CMapParts::CheckBox2, CEditArea::PickUpPoly.
    DC_ROUTINE(0x1a4f50, "PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a4fd4: goto L1a4fd4;
        case 0x1a4ff0: goto L1a4ff0;
        case 0x1a500c: goto L1a500c;
        case 0x1a4fa8: goto L1a4fa8;
        case 0x1a5084: goto L1a5084;
        case 0x1a50a0: goto L1a50a0;
        case 0x1a50bc: goto L1a50bc;
        case 0x1a5040: goto L1a5040;
        case 0x1a5110: goto L1a5110;
        case 0x1a50ec: goto L1a50ec;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[4].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
        r[17] = {};
        r[18] = r[5];
        r[19].ud[0] = sx(r[21].uw[0] + 0x30);
        r[16] = {};
        goto L1a5028;
        for (;;)
        {
        L1a4fa8:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xe8));
            if (sd(r[2].ud[0]) >= 0)
            {
                if (r[20].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x118));
                    if (r[2].ud[0] == 0)
                        goto L1a5020;
                }
                r[4] = r[19];
                if (call.callGuest(8, 0x1574f0, 0x1a4fd4)) // CMapObject::GetCollisionFrame
                    return;
            L1a4fd4:
                r[22] = r[2];
                if (r[22].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x19ad80, 0x1a4ff0)) // CMapParts::CheckBox
                        return;
                L1a4ff0:
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[22];
                        r[5] = r[18];
                        r[6].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x12a390, 0x1a500c)) // C::PickUpNearPoly
                            return;
                    L1a500c:
                        r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                        r[18].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    }
                }
            }
        L1a5020:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[19].ud[0] = sx(r[19].uw[0] + 0x2a0);
        L1a5028:
            r[2].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a4fa8))
                return;
        }
        r[16] = {};
        goto L1a50d4;
        for (;;)
        {
        L1a5040:
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[3].ud[0] = sx((((r[3].uw[0] << 2) - r[3].uw[0]) << 5) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CMapParts, index, call.ram, r[1].uw[0] + 0x6028));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x5f40;
                r[19].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[4] = r[19];
                if (call.callGuest(8, 0x1574f0, 0x1a5084)) // CMapObject::GetCollisionFrame
                    return;
            L1a5084:
                r[22] = r[2];
                if (r[22].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x19aec0, 0x1a50a0)) // CMapParts::CheckBox2
                        return;
                L1a50a0:
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[22];
                        r[5] = r[18];
                        r[6].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x12a390, 0x1a50bc)) // C::PickUpNearPoly
                            return;
                    L1a50bc:
                        r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                        r[18].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a50d4:
            r[2].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a5040))
                return;
        }
        r[16] = {};
        goto L1a5128;
        for (;;)
        {
        L1a50ec:
            r[2].ud[0] = sx((r[16].uw[0] << 2) + r[21].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x16fa70, 0x1a5110)) // CEditArea::PickUpPoly
                    return;
            L1a5110:
                r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                r[18].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a5128:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a50ec))
                return;
        }
        r[2] = r[17];
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a4f50, 0x1a4fd4, 0x1a4ff0, 0x1a500c, 0x1a4fa8, 0x1a5084, 0x1a50a0, 0x1a50bc, 0x1a5040, 0x1a5110,
               0x1a50ec);

    // CEditGround::PickUpEditAreaPoly(CCPoly *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::PickUpPoly.
    DC_ROUTINE(0x1a5170, "PickUpEditAreaPoly__11CEditGroundFP6CCPolyfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a51a8: goto L1a51a8;
        case 0x1a51e0: goto L1a51e0;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x1a16b0, 0x1a51a8)) // CEditGround::GetAreaCode
            return;
    L1a51a8:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[17].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[5] = r[16];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16f660, 0x1a51e0)) // CEditArea::PickUpPoly
                return;
        }
    L1a51e0:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a5170, 0x1a51a8, 0x1a51e0);

    // CEditGround::PickUpCameraPoly(CCPoly *, CBoxVu0 &, int): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CMapParts::CheckBox, CFrame::PickUpNearPoly, sceVu0AddVector, sceVu0ScaleVector, CEditArea::PickUpPoly.
    DC_ROUTINE(0x1a5210, "PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1a5294: goto L1a5294;
        case 0x1a52ac: goto L1a52ac;
        case 0x1a52cc: goto L1a52cc;
        case 0x1a52e8: goto L1a52e8;
        case 0x1a525c: goto L1a525c;
        case 0x1a53a4: goto L1a53a4;
        case 0x1a53d8: goto L1a53d8;
        case 0x1a5404: goto L1a5404;
        case 0x1a5420: goto L1a5420;
        case 0x1a5328: goto L1a5328;
        case 0x1a5488: goto L1a5488;
        case 0x1a54a0: goto L1a54a0;
        case 0x1a54bc: goto L1a54bc;
        case 0x1a545c: goto L1a545c;
        default: break;
        }
        call.open(0xa0, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[23] = r[7];
        r[19] = {};
        r[20] = r[5];
        r[21].ud[0] = sx(r[17].uw[0] + 0x30);
        r[18] = {};
        goto L1a5304;
    L1a525c:
        r[2].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[21].uw[0]));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[22] = {};
            }
            else
            {
                f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[21].uw[0]);
                f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[21].uw[0]);
                f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x127e80, 0x1a5294)) // CFrame::SetPosition
                    return;
            L1a5294:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
                f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[21].uw[0]);
                f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[21].uw[0]);
                f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x1a52ac)) // CFrame::SetRotation
                    return;
            L1a52ac:
                r[22].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            }
            if (r[22].ud[0] != 0)
            {
                r[4] = r[21];
                r[5] = r[16];
                if (call.callGuest(8, 0x19ad80, 0x1a52cc)) // CMapParts::CheckBox
                    return;
            L1a52cc:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[22];
                    r[5] = r[20];
                    r[6] = r[16];
                    if (call.callGuest(8, 0x12a390, 0x1a52e8)) // C::PickUpNearPoly
                        return;
                L1a52e8:
                    r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                    r[20].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                    r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                }
            }
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[21].ud[0] = sx(r[21].uw[0] + 0x2a0);
    L1a5304:
        r[1].ud[0] = sd(r[18].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = r[23].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a525c))
                    return;
                goto L1a525c;
            }
        }
        r[18] = {};
        goto L1a5438;
    L1a5328:
        r[3].ud[0] = sx((r[18].uw[0] << 3) - r[18].uw[0]);
        r[21].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
        r[3].ud[0] = sx(r[21].uw[0] + r[17].uw[0]);
        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
        r[2].ud[0] = sx(DC_MEMBER(CMapParts, index, call.ram, r[1].uw[0] + 0x6028));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x601c;
            r[22].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CMapParts, collisionFrame2, call.ram, r[22].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[22] = {};
            }
            else
            {
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                f[12] = DC_MEMBER(CMapParts, positionX, call.ram, r[1].uw[0] + 0x5f50);
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                f[13] = DC_MEMBER(CMapParts, positionY, call.ram, r[1].uw[0] + 0x5f54);
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                f[14] = DC_MEMBER(CMapParts, positionZ, call.ram, r[1].uw[0] + 0x5f58);
                if (call.callGuest(8, 0x127e80, 0x1a53a4)) // CFrame::SetPosition
                    return;
            L1a53a4:
                r[2].ud[0] = sx(r[21].uw[0] + r[17].uw[0]);
                r[4].ud[0] = sx(DC_MEMBER(CMapParts, collisionFrame2, call.ram, r[22].uw[0]));
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                f[12] = DC_MEMBER(CMapParts, rotationX, call.ram, r[1].uw[0] + 0x5fa0);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                f[13] = DC_MEMBER(CMapParts, rotationY, call.ram, r[1].uw[0] + 0x5fa4);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                f[14] = DC_MEMBER(CMapParts, rotationZ, call.ram, r[1].uw[0] + 0x5fa8);
                if (call.callGuest(8, 0x128dc0, 0x1a53d8)) // CFrame::SetRotation
                    return;
            L1a53d8:
                r[22].ud[0] = sx(DC_MEMBER(CMapParts, collisionFrame2, call.ram, r[22].uw[0]));
            }
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x5f40;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5] = r[16];
                if (call.callGuest(8, 0x19ad80, 0x1a5404)) // CMapParts::CheckBox
                    return;
            L1a5404:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[22];
                    r[5] = r[20];
                    r[6] = r[16];
                    if (call.callGuest(8, 0x12a390, 0x1a5420)) // C::PickUpNearPoly
                        return;
                L1a5420:
                    r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                    r[20].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                    r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                }
            }
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1a5438:
        r[1].ud[0] = sd(r[18].ud[0]) < 64 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = r[23].ud[0] & 0x1;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a5328))
                    return;
                goto L1a5328;
            }
        }
        r[18] = {};
        goto L1a54c4;
        for (;;)
        {
        L1a545c:
            r[2].ud[0] = sx((r[18].uw[0] << 2) + r[17].uw[0]);
            r[21].ud[0] = sx(r[2].uw[0] + 0x4);
            r[2].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[16];
                r[6].ud[0] = sx(r[16].uw[0] + 0x10);
                if (call.callGuest(8, 0x1217a0, 0x1a5488)) // sceVu0AddVector
                    return;
            L1a5488:
                r[2].ud[0] = 0x3f000000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[4];
                if (call.callGuest(8, 0x1217e8, 0x1a54a0)) // sceVu0ScaleVector
                    return;
            L1a54a0:
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                r[5] = r[20];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
                f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94);
                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98);
                if (call.callGuest(8, 0x16f660, 0x1a54bc)) // CEditArea::PickUpPoly
                    return;
            L1a54bc:
                r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1a54c4:
            r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a545c))
                return;
        }
        r[2] = r[19];
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a5210, 0x1a5294, 0x1a52ac, 0x1a52cc, 0x1a52e8, 0x1a525c, 0x1a53a4, 0x1a53d8, 0x1a5404, 0x1a5420,
               0x1a5328, 0x1a5488, 0x1a54a0, 0x1a54bc, 0x1a545c);
}
