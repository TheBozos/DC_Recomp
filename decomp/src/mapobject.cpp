// The map's objects: CMapObject's and CMapParts' constructors and Initialize, CObjectFrame's Initialize (the frame a
// map object is drawn with) and CFrame's; a part's box check (CheckBox2), its draw at its level of detail and its edit
// effect's draw, and CDungeonParts' draw.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // CMapObject::CMapObject(): a map object set up (CObject's, then its own vtable and fields).
    DC_ROUTINE(0x157970, "__ct__10CMapObjectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x157990: goto L157990;
        case 0x1579ac: goto L1579ac;
        case 0x1579c4: goto L1579c4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x157010, 0x157990)) // CObject::CObject
            return;
    L157990:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1530;
        DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x157460, 0x1579ac)) // CObject::Initialize
            return;
    L1579ac:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1490;
        DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x157910, 0x1579c4)) // CMapObject::Initialize
            return;
    L1579c4:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x157970, 0x157990, 0x1579ac, 0x1579c4);

    // void CMapObject::Initialize(): a map object reset.
    DC_ROUTINE(0x157910, "Initialize__10CMapObjectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15792c: goto L15792c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        if (call.callGuest(8, 0x157460, 0x15792c)) // CObject::Initialize
            return;
    L15792c:
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CMapObject, index, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CMapObject, category, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CMapObject, shadowFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapObject, shadeFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapObject, collisionFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapObject, collisionFrame2, call.ram, r[16].uw[0]) = 0;
        r[3].ud[0] = 0xffffffffc1000000ull;
        DC_FIELD(CMapObject, shadowY, call.ram, r[16].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x157910, 0x15792c);

    // CMapParts::CMapParts(): a map part set up (CMapObject's, then its own vtable).
    DC_ROUTINE(0x19a960, "__ct__9CMapPartsFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a978: goto L19a978;
        case 0x19a990: goto L19a990;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x157970, 0x19a978)) // CMapObject::__ct
            return;
    L19a978:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1680;
        DC_FIELD(CMapParts, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x19a8c0, 0x19a990)) // CMapParts::Initialize
            return;
    L19a990:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x19a960, 0x19a978, 0x19a990);

    // void CMapParts::Initialize(): a map part reset.
    DC_ROUTINE(0x19a8c0, "Initialize__9CMapPartsFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a8d8: goto L19a8d8;
        case 0x19a920: goto L19a920;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x157910, 0x19a8d8)) // CMapObject::Initialize
            return;
    L19a8d8:
        DC_FIELD(CMapParts, partsInfo, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, lastLodFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, word100, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, subFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, word1D4, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, unitSize, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, turns, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, word114, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, word118, call.ram, r[16].uw[0]) = 0;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CMapParts, areaNo, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CMapParts, partsNo, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CMapParts, liftY, call.ram, r[16].uw[0]) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CMapParts, word120, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[4] = {};
        goto L19a934;
    L19a920:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0] + 0x1d8) = 0;
        word(call, r[3].uw[0] + 0x238) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L19a934:
        r[3].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a920))
                return;
            goto L19a920;
        }
        DC_FIELD(CMapParts, word10C, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMapParts, word110, call.ram, r[16].uw[0]) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x19a8c0, 0x19a8d8, 0x19a920);

    // void CObjectFrame::Initialize(CFrameVu1 *): an object's frame set.
    DC_ROUTINE(0x157460, "Initialize__12CObjectFrameFP9CFrameVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x157488: goto L157488;
        case 0x1574a0: goto L1574a0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x157050, 0x157488)) // CObject::Initialize
            return;
    L157488:
        DC_FIELD(CObjectFrame, changed, call.ram, r[17].uw[0]) = 0;
        r[4].ud[0] = 1;
        DC_FIELD(CObjectFrame, visible, call.ram, r[17].uw[0]) = r[4].uw[0];
        DC_FIELD(CObjectFrame, frame, call.ram, r[17].uw[0]) = r[16].uw[0];
        goto L1574b0;
    L1574a0:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0xb0) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1574b0:
        r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1574a0))
                return;
            goto L1574a0;
        }
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CObjectFrame, scaleX, call.ram, r[17].uw[0]) = r[3].uw[0];
        DC_FIELD(CObjectFrame, scaleY, call.ram, r[17].uw[0]) = r[3].uw[0];
        DC_FIELD(CObjectFrame, scaleZ, call.ram, r[17].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x157460, 0x157488, 0x1574a0);

    // int CMapParts::CheckBox2(CBoxVu0 *): whether a box meets the part's bounds (in the part's frame).
    DC_ROUTINE(0x19aec0, "CheckBox2__9CMapPartsFP7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19aef4: goto L19aef4;
        case 0x19af04: goto L19af04;
        case 0x19af18: goto L19af18;
        case 0x19af2c: goto L19af2c;
        case 0x19af40: goto L19af40;
        case 0x19af60: goto L19af60;
        case 0x19af84: goto L19af84;
        case 0x19af98: goto L19af98;
        case 0x19afac: goto L19afac;
        case 0x19afc0: goto L19afc0;
        case 0x19afe0: goto L19afe0;
        default: break;
        }
        call.open(0x100, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x60);
        f[12] = DC_FIELD(CMapParts, rotationY, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x123650, 0x19aef4)) // RotMatrixY
            return;
    L19aef4:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(r[20].uw[0] + 0x140);
        if (call.callGuest(8, 0x121830, 0x19af04)) // sceVu0CopyVector
            return;
    L19af04:
        r[16].ud[0] = sx(call.sp() + 0xb0);
        r[4] = r[16];
        r[5].ud[0] = sx(r[20].uw[0] + 0x140);
        if (call.callGuest(8, 0x121830, 0x19af18)) // sceVu0CopyVector
            return;
    L19af18:
        r[17].ud[0] = sx(call.sp() + 0xc0);
        r[4] = r[17];
        r[5].ud[0] = sx(r[20].uw[0] + 0x130);
        if (call.callGuest(8, 0x121830, 0x19af2c)) // sceVu0CopyVector
            return;
    L19af2c:
        r[18].ud[0] = sx(call.sp() + 0xd0);
        r[4] = r[18];
        r[5].ud[0] = sx(r[20].uw[0] + 0x130);
        if (call.callGuest(8, 0x121830, 0x19af40)) // sceVu0CopyVector
            return;
    L19af40:
        f[0] = DC_FIELD(CMapParts, bboxMaxZ, call.ram, r[20].uw[0]);
        word(call, call.sp() + 0xb8) = f[0];
        f[0] = DC_FIELD(CMapParts, bboxMinZ, call.ram, r[20].uw[0]);
        word(call, call.sp() + 0xc8) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(r[20].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x19af60)) // sceVu0CopyVector
            return;
    L19af60:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        DC_FIELD(CMapParts, bboxMinW, call.ram, r[20].uw[0]) = r[2].uw[0];
        DC_FIELD(CMapParts, bboxMaxW, call.ram, r[20].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x19af84)) // sceVu0ApplyMatrix
            return;
    L19af84:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[16];
        if (call.callGuest(8, 0x121588, 0x19af98)) // sceVu0ApplyMatrix
            return;
    L19af98:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[17];
        if (call.callGuest(8, 0x121588, 0x19afac)) // sceVu0ApplyMatrix
            return;
    L19afac:
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[18];
        if (call.callGuest(8, 0x121588, 0x19afc0)) // sceVu0ApplyMatrix
            return;
    L19afc0:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[16];
        r[8] = r[17];
        r[9] = r[18];
        if (call.callGuest(8, 0x1230c0, 0x19afe0)) // VectorMaxMin
            return;
    L19afe0:
        f[1] = DC_FIELD(BoxCorners, minX, call.ram, r[19].uw[0]);
        f[0] = word(call, call.sp() + 0xe0);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L19b004;
        }
        r[2] = {};
        goto L19b074;
    L19b004:
        f[1] = DC_FIELD(BoxCorners, minZ, call.ram, r[19].uw[0]);
        f[0] = word(call, call.sp() + 0xe8);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L19b028;
        }
        r[2] = {};
        goto L19b074;
    L19b028:
        f[1] = word(call, call.sp() + 0xf0);
        f[0] = DC_FIELD(BoxCorners, maxX, call.ram, r[19].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L19b04c;
        }
        r[2] = {};
        goto L19b074;
    L19b04c:
        f[1] = DC_FIELD(BoxCorners, maxZ, call.ram, r[19].uw[0]);
        f[0] = word(call, call.sp() + 0xf8);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L19b070;
        }
        r[2] = {};
        goto L19b074;
    L19b070:
        r[2].ud[0] = 1;
    L19b074:
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x19aec0, 0x19aef4, 0x19af04, 0x19af18, 0x19af2c, 0x19af40, 0x19af60, 0x19af84, 0x19af98, 0x19afac,
               0x19afc0, 0x19afe0);

    // void CMapParts::DrawLOD(float *, int, int, int *): the part drawn at its level of detail (CObjectFrame::DrawLOD).
    DC_ROUTINE(0x19b0a0, "DrawLOD__9CMapPartsFPfiiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19b0f8: goto L19b0f8;
        case 0x19b108: goto L19b108;
        case 0x19b118: goto L19b118;
        case 0x19b154: goto L19b154;
        case 0x19b1f8: goto L19b1f8;
        case 0x19b208: goto L19b208;
        case 0x19b224: goto L19b224;
        case 0x19b234: goto L19b234;
        default: break;
        }
        call.open(0xa0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapParts, shown, call.ram, r[20].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x19b0f8)) // sceVu0CopyVector
                    return;
            L19b0f8:
                r[5].ud[0] = sx(r[20].uw[0] + 0x60);
                r[4].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121830, 0x19b108)) // sceVu0CopyVector
                    return;
            L19b108:
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x121830, 0x19b118)) // sceVu0CopyVector
                    return;
            L19b118:
                f[1] = DC_FIELD(CMapParts, liftY, call.ram, r[20].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L19b1e8;
                }
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x7c) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[2].ud[0] = 0x1c70000;
                r[5].ud[0] = 0x1c75530;
                r[6].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x121588, 0x19b154)) // sceVu0ApplyMatrix
                    return;
            L19b154:
                r[2].ud[0] = 0x447a0000;
                f[1] = r[2].uw[0];
                f[0] = word(call, call.sp() + 0x88);
                f[2] = bozo::fdiv(call.ctx, f[0], f[1]);
                f[0] = gpWord(call, -0x7f80);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L19b180;
                }
                f[2] = gpWord(call, -0x7ee8);
            L19b180:
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L19b1a0;
                }
                f[2] = f[0];
            L19b1a0:
                f[3] = DC_FIELD(CMapParts, liftY, call.ram, r[20].uw[0]);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[3], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L19b1d8;
                }
                f[1] = word(call, call.sp() + 0x74);
                f[0] = gpWord(call, -0x7f80);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x74) = f[0];
                goto L19b1e8;
            L19b1d8:
                f[1] = word(call, call.sp() + 0x74);
                f[0] = bozo::fmul(call.ctx, f[2], f[3]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x74) = f[0];
            L19b1e8:
                r[4].ud[0] = sx(r[20].uw[0] + 0x10);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x121830, 0x19b1f8)) // sceVu0CopyVector
                    return;
            L19b1f8:
                r[4].ud[0] = sx(r[20].uw[0] + 0x60);
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121830, 0x19b208)) // sceVu0CopyVector
                    return;
            L19b208:
                r[4] = r[20];
                r[5] = r[19];
                r[6] = r[18];
                r[7] = r[17];
                r[8] = r[16];
                if (call.callGuest(8, 0x157220, 0x19b224)) // CObject::DrawLOD
                    return;
            L19b224:
                r[4].ud[0] = sx(r[20].uw[0] + 0x10);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x121830, 0x19b234)) // sceVu0CopyVector
                    return;
            }
        }
    L19b234:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x19b0a0, 0x19b0f8, 0x19b108, 0x19b118, 0x19b154, 0x19b1f8, 0x19b208, 0x19b224, 0x19b234);

    // void CMapParts::DrawEffect(CCamera *, float, CEffectGroup *): the part's edit effect drawn when it has one.
    DC_ROUTINE(0x19b550, "DrawEffect__9CMapPartsFP7CCamerafP12CEffectGroup", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x19b5dc: goto L19b5dc;
        case 0x19b5f4: goto L19b5f4;
        case 0x19b604: goto L19b604;
        case 0x19b61c: goto L19b61c;
        case 0x19b634: goto L19b634;
        case 0x19b648: goto L19b648;
        case 0x19b5a4: goto L19b5a4;
        default: break;
        }
        call.open(0x90, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[20] = f[12];
        r[16] = r[6];
        r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapParts, shown, call.ram, r[18].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[19] = {};
                goto L19b64c;
            L19b5a4:
                r[3].ud[0] = sx(r[19].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x1d8));
                if (sd(r[4].ud[0]) >= 0)
                {
                    if (r[4].ud[0] != 0)
                    {
                        r[20].ud[0] = sx(word(call, r[3].uw[0] + 0x238));
                        if (r[20].ud[0] != 0)
                        {
                            r[4] = r[20];
                            f[12] = f[20];
                            if (call.callGuest(8, 0x166bb0, 0x19b5dc)) // CheckEditEffect
                                return;
                        L19b5dc:
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(call.sp() + 0x70);
                                r[5].ud[0] = sx(r[18].uw[0] + 0x10);
                                if (call.callGuest(8, 0x121830, 0x19b5f4)) // sceVu0CopyVector
                                    return;
                            L19b5f4:
                                r[5].ud[0] = sx(r[18].uw[0] + 0x60);
                                r[4].ud[0] = sx(call.sp() + 0x80);
                                if (call.callGuest(8, 0x121830, 0x19b604)) // sceVu0CopyVector
                                    return;
                            L19b604:
                                r[4].ud[0] = sx(DC_FIELD(CMapParts, frame, call.ram, r[18].uw[0]));
                                if (r[4].ud[0] != 0)
                                {
                                    r[5].ud[0] = sx(call.sp() + 0x70);
                                    if (call.callGuest(8, 0x127ee0, 0x19b61c)) // CFrame::SetPosition
                                        return;
                                L19b61c:
                                    r[4].ud[0] = sx(DC_FIELD(CMapParts, frame, call.ram, r[18].uw[0]));
                                    f[12] = word(call, call.sp() + 0x80);
                                    f[13] = word(call, call.sp() + 0x84);
                                    f[14] = word(call, call.sp() + 0x88);
                                    if (call.callGuest(8, 0x128dc0, 0x19b634)) // CFrame::SetRotation
                                        return;
                                }
                            L19b634:
                                r[4] = r[20];
                                r[5] = r[17];
                                r[6] = r[16];
                                if (call.callGuest(8, 0x166e10, 0x19b648)) // DrawEditEffect
                                    return;
                            }
                        }
                    }
                L19b648:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L19b64c:
                    r[3].ud[0] = sd(r[19].ud[0]) < 24 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x19b5a4))
                            return;
                        goto L19b5a4;
                    }
                }
            }
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x19b550, 0x19b5dc, 0x19b5f4, 0x19b604, 0x19b61c, 0x19b634, 0x19b648, 0x19b5a4);

    // void CDungeonParts::Draw(): a dungeon part drawn.
    DC_ROUTINE(0x1c16d0, "Draw__13CDungeonPartsFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c1730: goto L1c1730;
        case 0x1c17b0: goto L1c17b0;
        case 0x1c17c0: goto L1c17c0;
        case 0x1c1810: goto L1c1810;
        case 0x1c181c: goto L1c181c;
        case 0x1c16f8: goto L1c16f8;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[16] = {};
        goto L1c1820;
    L1c16f8:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[18].ud[0] = sx(r[3].uw[0] + 0x1b0);
        r[17].ud[0] = sx(word(call, r[3].uw[0] + 0x1b0));
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDungeonParts, turns, call.ram, r[19].uw[0])));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = word(call, r[3].uw[0] + 0x170);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c1730)) // fptosi
                return;
        L1c1730:
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x3);
            }
            f[0] = r[2].uw[0];
            f[13] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40400000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::eq(f[0], f[13]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c1770;
            }
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[13] = r[2].uw[0];
        L1c1770:
            r[2].ud[0] = 0xffffffffc2b40000ull;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[13]);
            f[0] = gpWord(call, -0x7f50);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = 0;
            f[14] = f[12];
            r[4] = r[17];
            if (call.callGuest(8, 0x128dc0, 0x1c17b0)) // CFrame::SetRotation
                return;
        L1c17b0:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(r[19].uw[0] + 0xf0);
            if (call.callGuest(8, 0x121830, 0x1c17c0)) // sceVu0CopyVector
                return;
        L1c17c0:
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            f[1] = word(call, r[2].uw[0] + 0x110);
            f[0] = word(call, call.sp() + 0x50);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x50) = f[0];
            f[1] = word(call, r[2].uw[0] + 0x114);
            f[0] = word(call, call.sp() + 0x54);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x54) = f[0];
            f[1] = word(call, r[2].uw[0] + 0x118);
            f[0] = word(call, call.sp() + 0x58);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x58) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x5c) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[18].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x127ee0, 0x1c1810)) // CFrame::SetPosition
                return;
        L1c1810:
            r[4].ud[0] = sx(word(call, r[18].uw[0]));
            if (call.callGuest(8, 0x12ed80, 0x1c181c)) // MGDraw
                return;
        }
    L1c181c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c1820:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c16f8))
                return;
            goto L1c16f8;
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1c16d0, 0x1c1730, 0x1c17b0, 0x1c17c0, 0x1c1810, 0x1c181c, 0x1c16f8);

    // void CFrame::Initialize(): a frame reset (its attributes, unit matrices, its position and rotation zero).
    DC_ROUTINE(0x127d70, "Initialize__6CFrameFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x127df4: goto L127df4;
        case 0x127e00: goto L127e00;
        case 0x127e0c: goto L127e0c;
        case 0x127e18: goto L127e18;
        case 0x127e50: goto L127e50;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(CFrame, matrixValid, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(CFrame, noRotation, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFrame, word140, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, brother, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, child, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, parent, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(CFrame, scaleW, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFrame, scaleZ, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFrame, scaleY, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFrame, scaleX, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFrame, posW, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, posZ, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, posY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, posX, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, word23C, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, rotZ, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, rotY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, rotX, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, boxAZ, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, boxAY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, boxAX, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, boxBZ, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, boxBY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, boxBX, call.ram, r[4].uw[0]) = 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x150);
        if (call.callGuest(8, 0x1218a8, 0x127df4)) // sceVu0UnitMatrix
            return;
    L127df4:
        r[4].ud[0] = sx(r[16].uw[0] + 0x190);
        if (call.callGuest(8, 0x1218a8, 0x127e00)) // sceVu0UnitMatrix
            return;
    L127e00:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x1218a8, 0x127e0c)) // sceVu0UnitMatrix
            return;
    L127e0c:
        r[4] = {};
        goto L127e38;
    L127e18:
        r[2].ud[0] = sx(r[4].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0] + 0x30) = 0;
        word(call, r[3].uw[0] + 0x34) = 0;
        word(call, r[3].uw[0] + 0x38) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x3c) = r[2].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L127e38:
        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x127e18))
                return;
            goto L127e18;
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0xb0);
        if (call.callGuest(8, 0x127cc0, 0x127e50)) // CFrameAttr::Initialize
            return;
    L127e50:
        r[3].ud[0] = 1;
        DC_FIELD(CFrame, collisionFlags, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CFrame, collision, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, name, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        DC_FIELD(CFrame, rotType, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, touched, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, isReference, call.ram, r[16].uw[0]) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x127d70, 0x127df4, 0x127e00, 0x127e0c, 0x127e18, 0x127e50);

    // CDungeonParts::GetSearchFrame(char *): it calls CFrame::SearchFrame.
    DC_ROUTINE(0x1c1590, "GetSearchFrame__13CDungeonPartsFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c15d8: goto L1c15d8;
        case 0x1c15b8: goto L1c15b8;
        case 0x1c1610: goto L1c1610;
        case 0x1c1638: goto L1c1638;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        goto L1c15ec;
    L1c15b8:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x1b0));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[17];
            if (call.callGuest(8, 0x128700, 0x1c15d8)) // CFrame::SearchFrame
                return;
        L1c15d8:
            if (r[2].ud[0] != 0)
            {
                goto L1c164c;
            }
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c15ec:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c15b8))
                return;
            goto L1c15b8;
        }
        r[4].ud[0] = sx(DC_FIELD(CDungeonParts, mainFrame, call.ram, r[18].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[17];
            if (call.callGuest(8, 0x128700, 0x1c1610)) // CFrame::SearchFrame
                return;
        L1c1610:
            if (r[2].ud[0] != 0)
            {
                goto L1c164c;
            }
        }
        r[4].ud[0] = sx(DC_FIELD(CDungeonParts, extraFrame, call.ram, r[18].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[17];
            if (call.callGuest(8, 0x128700, 0x1c1638)) // CFrame::SearchFrame
                return;
        L1c1638:
            if (r[2].ud[0] != 0)
            {
                goto L1c164c;
            }
        }
        r[2] = {};
    L1c164c:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1c1590, 0x1c15d8, 0x1c15b8, 0x1c1610, 0x1c1638);

    // CDungeonParts::SetHealZone(float *, float, float): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1c1670, "SetHealZone__13CDungeonPartsFPfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c169c: goto L1c169c;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[21] = f[12];
        f[20] = f[13];
        r[4].ud[0] = sx(r[16].uw[0] + 0x190);
        if (call.callGuest(8, 0x121830, 0x1c169c)) // sceVu0CopyVector
            return;
    L1c169c:
        DC_FIELD(CDungeonParts, healZoneWidth, call.ram, r[16].uw[0]) = f[21];
        DC_FIELD(CDungeonParts, healZoneDepth, call.ram, r[16].uw[0]) = f[20];
        r[3].ud[0] = 1;
        DC_FIELD(CDungeonParts, hasHealZone, call.ram, r[16].uw[0]) = r[3].uw[0];
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1c1670, 0x1c169c);

    // CDungeonParts::DrawCalc(int, int, int, int): it calls fptosi, CFrame::SetRotation, sceVu0CopyVector,
    // CFrame::SetPosition.
    DC_ROUTINE(0x1c1850, "DrawCalc__13CDungeonPartsFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c18d0: goto L1c18d0;
        case 0x1c1950: goto L1c1950;
        case 0x1c1960: goto L1c1960;
        case 0x1c19b0: goto L1c19b0;
        case 0x1c1898: goto L1c1898;
        case 0x1c1a48: goto L1c1a48;
        case 0x1c1a80: goto L1c1a80;
        case 0x1c1aa8: goto L1c1aa8;
        case 0x1c1b10: goto L1c1b10;
        case 0x1c1b20: goto L1c1b20;
        case 0x1c1b68: goto L1c1b68;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[22] = r[8];
        r[16] = {};
        goto L1c19b4;
    L1c1898:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[23].ud[0] = sx(r[3].uw[0] + 0x1b0);
        r[17].ud[0] = sx(word(call, r[3].uw[0] + 0x1b0));
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDungeonParts, turns, call.ram, r[21].uw[0])));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = word(call, r[3].uw[0] + 0x170);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c18d0)) // fptosi
                return;
        L1c18d0:
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x3);
            }
            f[0] = r[2].uw[0];
            f[13] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40400000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::eq(f[0], f[13]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c1910;
            }
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[13] = r[2].uw[0];
        L1c1910:
            r[2].ud[0] = 0xffffffffc2b40000ull;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[13]);
            f[0] = gpWord(call, -0x7f50);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = 0;
            f[14] = f[12];
            r[4] = r[17];
            if (call.callGuest(8, 0x128dc0, 0x1c1950)) // CFrame::SetRotation
                return;
        L1c1950:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(r[21].uw[0] + 0xf0);
            if (call.callGuest(8, 0x121830, 0x1c1960)) // sceVu0CopyVector
                return;
        L1c1960:
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            f[1] = word(call, r[2].uw[0] + 0x110);
            f[0] = word(call, call.sp() + 0x90);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x90) = f[0];
            f[1] = word(call, r[2].uw[0] + 0x114);
            f[0] = word(call, call.sp() + 0x94);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x94) = f[0];
            f[1] = word(call, r[2].uw[0] + 0x118);
            f[0] = word(call, call.sp() + 0x98);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x98) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x9c) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[23].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x127ee0, 0x1c19b0)) // CFrame::SetPosition
                return;
        }
    L1c19b0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c19b4:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c1898))
                return;
            goto L1c1898;
        }
        r[16].ud[0] = sx(DC_FIELD(CDungeonParts, mainFrame, call.ram, r[21].uw[0]));
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            if (r[22].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDungeonParts, mainTurns, call.ram, r[21].uw[0])));
                r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x3);
                }
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[3].ud[0] = sx(0xffffffff);
                }
                r[2].ud[0] = 0xffffffffc2b40000ull;
                f[1] = r[2].uw[0];
                f[0] = r[3].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7f50);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x43340000;
                f[0] = r[2].uw[0];
                f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[12] = 0;
                f[14] = f[12];
                r[4] = r[16];
                if (call.callGuest(8, 0x128dc0, 0x1c1a48)) // CFrame::SetRotation
                    return;
            L1c1a48:
                r[2].ud[0] = 0x43200000;
                f[1] = r[2].uw[0];
                f[0] = r[20].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = r[19].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[14] = bozo::fmul(call.ctx, f[1], f[0]);
                f[13] = 0;
                r[4].ud[0] = sx(DC_FIELD(CDungeonParts, mainFrame, call.ram, r[21].uw[0]));
                if (call.callGuest(8, 0x127e80, 0x1c1a80)) // CFrame::SetPosition
                    return;
            L1c1a80:
                goto L1c1b68;
            }
            f[1] = DC_FIELD(CDungeonParts, subTurns0, call.ram, r[21].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDungeonParts, mainTurns, call.ram, r[21].uw[0])));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c1aa8)) // fptosi
                return;
        L1c1aa8:
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x3);
            }
            r[3].ud[0] = 3;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
            }
            r[3].ud[0] = 0xffffffffc2b40000ull;
            f[1] = r[3].uw[0];
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            f[0] = gpWord(call, -0x7f50);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = 0;
            f[14] = f[12];
            r[4] = r[16];
            if (call.callGuest(8, 0x128dc0, 0x1c1b10)) // CFrame::SetRotation
                return;
        L1c1b10:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(r[21].uw[0] + 0xf0);
            if (call.callGuest(8, 0x121830, 0x1c1b20)) // sceVu0CopyVector
                return;
        L1c1b20:
            f[1] = DC_FIELD(CDungeonParts, subOffset0X, call.ram, r[21].uw[0]);
            f[0] = word(call, call.sp() + 0x90);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x90) = f[0];
            f[1] = DC_FIELD(CDungeonParts, subOffset0Y, call.ram, r[21].uw[0]);
            f[0] = word(call, call.sp() + 0x94);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x94) = f[0];
            f[1] = DC_FIELD(CDungeonParts, subOffset0Z, call.ram, r[21].uw[0]);
            f[0] = word(call, call.sp() + 0x98);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x98) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x9c) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CDungeonParts, mainFrame, call.ram, r[21].uw[0]));
            r[5].ud[0] = sx(r[21].uw[0] + 0x110);
            if (call.callGuest(8, 0x127ee0, 0x1c1b68)) // CFrame::SetPosition
                return;
        }
    L1c1b68:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1c1850, 0x1c18d0, 0x1c1950, 0x1c1960, 0x1c19b0, 0x1c1898, 0x1c1a48, 0x1c1a80, 0x1c1aa8, 0x1c1b10,
               0x1c1b20, 0x1c1b68);

    // CDungeonParts::initalize(): a leaf (no calls).
    DC_ROUTINE(0x1c1ba0, "initalize__13CDungeonPartsFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c1bac: goto L1c1bac;
        default: break;
        }
        r[5] = {};
        goto L1c1bc0;
    L1c1bac:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x1b0) = 0;
        word(call, r[3].uw[0] + 0x170) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c1bc0:
        r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c1bac))
                return;
            goto L1c1bac;
        }
        half(call, r[4].uw[0]) = static_cast<uint16_t>(0);
        word(call, r[4].uw[0] + 0xc) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        half(call, r[4].uw[0] + 0x8) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x10) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x12) = static_cast<uint16_t>(0);
        word(call, r[4].uw[0] + 0x90) = 0;
        word(call, r[4].uw[0] + 0xec) = 0;
        word(call, r[4].uw[0] + 0x1a8) = 0;
        half(call, r[4].uw[0] + 0x100) = static_cast<uint16_t>(0);
        return;
    }
    DC_RESUMES(0x1c1ba0, 0x1c1bac);

    // CDungeonMap::ClearNPC_Cash(): a leaf (no calls).
    DC_ROUTINE(0x1c1e70, "ClearNPC_Cash__11CDungeonMapFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c1e7c: goto L1c1e7c;
        default: break;
        }
        r[5] = {};
        goto L1c1e98;
    L1c1e7c:
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x2ef0) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c1e98:
        r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c1e7c))
                return;
            goto L1c1e7c;
        }
        return;
    }
    DC_RESUMES(0x1c1e70, 0x1c1e7c);

    // CDungeonMap::ReservNPC_Draw(int, float, float, float, int): a leaf (no calls).
    DC_ROUTINE(0x1c1eb0, "ReservNPC_Draw__11CDungeonMapFifffi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x303c));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x3038));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4154));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[4].uw[0] + 0x5118);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                    r[3].ud[0] = sx(word(call, r[5].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x3030) = f[12];
                    r[3].ud[0] = sx(word(call, r[5].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x302c) = f[13];
                    r[3].ud[0] = sx(word(call, r[5].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x3028) = f[14];
                    r[3].ud[0] = sx(word(call, r[5].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x2f30) = r[6].uw[0];
                    r[3].ud[0] = sx(word(call, r[5].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                }
            }
        }
        return;
    }

    // CMapParts::SetRotY(int): a leaf (no calls).
    DC_ROUTINE(0x19a850, "SetRotY__9CMapPartsFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x19a89c: goto L19a89c;
        default: break;
        }
        call.open(0x10, saves);
        DC_FIELD(CMapParts, turns, call.ram, r[4].uw[0]) = r[5].uw[0];
        f[0] = r[5].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f50);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fmul(call.ctx, f[0], f[1]);
        f[14] = 0;
        f[12] = f[14];
        r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
        if (call.callGuest(8, r[25].uw[0], 0x19a89c))
            return;
    L19a89c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x19a850, 0x19a89c);

    // CMapParts::GetRotY(): a leaf (no calls).
    DC_ROUTINE(0x19a8b0, "GetRotY__9CMapPartsFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CMapParts, turns, call.ram, r[4].uw[0]));
        return;
    }

    // CMapParts::FrameObjectOnOff(char *, int): it calls CMapObject::FrameObjectOnOff, CFrame::SearchFrame.
    DC_ROUTINE(0x19a9b0, "FrameObjectOnOff__9CMapPartsFPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a9d8: goto L19a9d8;
        case 0x19a9f0: goto L19a9f0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (call.callGuest(8, 0x157590, 0x19a9d8)) // CMapObject::FrameObjectOnOff
            return;
    L19a9d8:
        r[4].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[18].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[17];
            if (call.callGuest(8, 0x128700, 0x19a9f0)) // CFrame::SearchFrame
                return;
        L19a9f0:
            if (r[2].ud[0] != 0)
            {
                half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(r[16].uw[0]);
            }
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x19a9b0, 0x19a9d8, 0x19a9f0);

    // CMapParts::GetWidth(): a leaf (no calls).
    DC_ROUTINE(0x19aa20, "GetWidth__9CMapPartsFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[4].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xf8));
            r[2].ud[0] = r[3].ud[0] & 0x1;
            if (sd(r[3].ud[0]) < 0)
            {
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                }
            }
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x20));
                goto L19aa70;
            }
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x1c));
        }
    L19aa70:
        return;
    }

    // CMapParts::GetHeight(): a leaf (no calls).
    DC_ROUTINE(0x19aa80, "GetHeight__9CMapPartsFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[4].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xf8));
            r[2].ud[0] = r[3].ud[0] & 0x1;
            if (sd(r[3].ud[0]) < 0)
            {
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                }
            }
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x1c));
                goto L19aad0;
            }
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x20));
        }
    L19aad0:
        return;
    }

    // CMapParts::GetInfoData(int, int): it calls CMapParts::GetWidth, CMapParts::GetHeight.
    DC_ROUTINE(0x19aae0, "GetInfoData__9CMapPartsFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19ab2c: goto L19ab2c;
        case 0x19ab3c: goto L19ab3c;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[2].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[20] = {};
            if (call.callGuest(8, 0x19aa20, 0x19ab2c)) // CMapParts::GetWidth
                return;
        L19ab2c:
            r[16] = r[2];
            r[4] = r[19];
            if (call.callGuest(8, 0x19aa80, 0x19ab3c)) // CMapParts::GetHeight
                return;
        L19ab3c:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, turns, call.ram, r[19].uw[0]));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(0xffffffff);
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L19ac18;
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[19].uw[0]));
                        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xe4));
                        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x3c));
                        r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                        r[3].ud[0] = sx(r[16].uw[0] - r[18].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[20].ud[0] = byte(call, r[2].uw[0]);
                        goto L19ac18;
                    }
                    r[2].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[19].uw[0]));
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xe4));
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3c));
                    r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[16].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[20].ud[0] = byte(call, r[2].uw[0]);
                    goto L19ac18;
                }
                r[3].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[19].uw[0]));
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xe4));
                r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x3c));
                r[3].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[20].ud[0] = byte(call, r[2].uw[0] - 0x1);
            }
            else
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[19].uw[0]));
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xe4));
                r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x3c));
                r[3].ud[0] = sx(r[16].uw[0] - r[18].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[20].ud[0] = byte(call, r[2].uw[0] - 0x1);
            }
        L19ac18:
            r[2] = r[20];
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x19aae0, 0x19ab2c, 0x19ab3c);

    // CMapParts::ChangeAltData(): a leaf (no calls).
    DC_ROUTINE(0x19ac40, "ChangeAltData__9CMapPartsFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19ac7c: goto L19ac7c;
        default: break;
        }
        r[5].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[4].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[6].ud[0] = sx(word(call, r[5].uw[0] + 0xe4));
            if (r[6].ud[0] == 0)
            {
                r[2] = {};
                goto L19acd0;
            }
            r[4] = {};
            goto L19acb4;
        L19ac7c:
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x3c));
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 48;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    goto L19acd0;
                }
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L19acb4:
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x1c));
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x20));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19ac7c))
                    return;
                goto L19ac7c;
            }
            r[2] = {};
        }
    L19acd0:
        return;
    }
    DC_RESUMES(0x19ac40, 0x19ac7c);

    // CMapParts::ChangeDigData(): a leaf (no calls).
    DC_ROUTINE(0x19ace0, "ChangeDigData__9CMapPartsFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19ad1c: goto L19ad1c;
        default: break;
        }
        r[5].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[4].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[6].ud[0] = sx(word(call, r[5].uw[0] + 0xe4));
            if (r[6].ud[0] == 0)
            {
                r[2] = {};
                goto L19ad70;
            }
            r[4] = {};
            goto L19ad54;
        L19ad1c:
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x3c));
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = byte(call, r[2].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 48;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x81;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    goto L19ad70;
                }
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L19ad54:
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x1c));
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x20));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19ad1c))
                    return;
                goto L19ad1c;
            }
            r[2] = {};
        }
    L19ad70:
        return;
    }
    DC_RESUMES(0x19ace0, 0x19ad1c);

    // CMapParts::CheckBox(CBoxVu0 *): it calls RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin.
    DC_ROUTINE(0x19ad80, "CheckBox__9CMapPartsFP7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19ada8: goto L19ada8;
        case 0x19adb8: goto L19adb8;
        case 0x19addc: goto L19addc;
        case 0x19adf0: goto L19adf0;
        case 0x19ae08: goto L19ae08;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x30);
        f[12] = DC_FIELD(CMapParts, rotationY, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x123650, 0x19ada8)) // RotMatrixY
            return;
    L19ada8:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x19adb8)) // sceVu0CopyVector
            return;
    L19adb8:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        DC_FIELD(CMapParts, bboxMinW, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(CMapParts, bboxMaxW, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = sx(r[17].uw[0] + 0x130);
        if (call.callGuest(8, 0x121588, 0x19addc)) // sceVu0ApplyMatrix
            return;
    L19addc:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = sx(r[17].uw[0] + 0x140);
        if (call.callGuest(8, 0x121588, 0x19adf0)) // sceVu0ApplyMatrix
            return;
    L19adf0:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6] = r[4];
        r[7] = r[5];
        if (call.callGuest(8, 0x123070, 0x19ae08)) // VectorMaxMin
            return;
    L19ae08:
        f[1] = DC_FIELD(BoxCorners, minX, call.ram, r[16].uw[0]);
        f[0] = word(call, call.sp() + 0x80);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L19ae2c;
        }
        r[2] = {};
        goto L19ae9c;
    L19ae2c:
        f[1] = DC_FIELD(BoxCorners, minZ, call.ram, r[16].uw[0]);
        f[0] = word(call, call.sp() + 0x88);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L19ae50;
        }
        r[2] = {};
        goto L19ae9c;
    L19ae50:
        f[1] = word(call, call.sp() + 0x70);
        f[0] = DC_FIELD(BoxCorners, maxX, call.ram, r[16].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L19ae74;
        }
        r[2] = {};
        goto L19ae9c;
    L19ae74:
        f[1] = DC_FIELD(BoxCorners, maxZ, call.ram, r[16].uw[0]);
        f[0] = word(call, call.sp() + 0x78);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L19ae98;
        }
        r[2] = {};
        goto L19ae9c;
    L19ae98:
        r[2].ud[0] = 1;
    L19ae9c:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x19ad80, 0x19ada8, 0x19adb8, 0x19addc, 0x19adf0, 0x19ae08);

    // CMapParts::DrawParts(float, float *, int, int, int *): it calls CheckEditEffect, MGGetAmbient, MGGetPLight,
    // sceVu0CopyMatrix, sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition and
    // others.
    DC_ROUTINE(0x19b260, "DrawParts__9CMapPartsFfPfiiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x19b2ec: goto L19b2ec;
        case 0x19b368: goto L19b368;
        case 0x19b390: goto L19b390;
        case 0x19b3a0: goto L19b3a0;
        case 0x19b3b0: goto L19b3b0;
        case 0x19b3c0: goto L19b3c0;
        case 0x19b3d0: goto L19b3d0;
        case 0x19b3e0: goto L19b3e0;
        case 0x19b3f0: goto L19b3f0;
        case 0x19b408: goto L19b408;
        case 0x19b420: goto L19b420;
        case 0x19b438: goto L19b438;
        case 0x19b44c: goto L19b44c;
        case 0x19b45c: goto L19b45c;
        case 0x19b320: goto L19b320;
        case 0x19b4d8: goto L19b4d8;
        case 0x19b4f4: goto L19b4f4;
        case 0x19b508: goto L19b508;
        case 0x19b518: goto L19b518;
        default: break;
        }
        call.open(0x210, saves);
        word(call, call.sp()) = f[20];
        r[22] = r[4];
        f[20] = f[12];
        r[21] = r[6];
        r[20] = r[7];
        r[23] = r[8];
        r[3].ud[0] = sx(DC_FIELD(CMapParts, shown, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[16] = {};
            r[17].ud[0] = 3;
            f[1] = DC_FIELD(CMapParts, bboxMaxX, call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CMapParts, bboxMinX, call.ram, r[22].uw[0]);
            f[2] = bozo::fsub(call.ctx, f[1], f[0]);
            f[1] = DC_FIELD(CMapParts, bboxMaxZ, call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CMapParts, bboxMinZ, call.ram, r[22].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            f[2] = bozo::fadd(call.ctx, f[2], f[0]);
            r[2].ud[0] = 0x3e800000;
            f[0] = r[2].uw[0];
            f[2] = bozo::fmul(call.ctx, f[2], f[0]);
            r[18] = {};
            goto L19b308;
        L19b2ec:
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[2], f[0]);
            r[2].ud[0] = sx(r[3].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x1e0) = f[0];
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L19b308:
            r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19b2ec))
                    return;
                goto L19b2ec;
            }
            r[18] = {};
            goto L19b4b4;
        L19b320:
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x1d8));
            if (sd(r[3].ud[0]) >= 0)
            {
                if (r[3].ud[0] == 0)
                    goto L19b4b0;
                r[19].ud[0] = sx(word(call, r[2].uw[0] + 0x238));
                if (r[19].ud[0] == 0)
                    goto L19b4b0;
                r[3].ud[0] = sx(DC_FIELD(EditEffectInfo, kind, call.ram, r[19].uw[0]));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L19b4b0;
                r[4] = r[19];
                f[12] = f[20];
                if (call.callGuest(8, 0x166bb0, 0x19b368)) // CheckEditEffect
                    return;
            L19b368:
                if (r[2].ud[0] == 0)
                    goto L19b4b0;
                r[2].ud[0] = sx(DC_FIELD(EditEffectInfo, frame, call.ram, r[19].uw[0]));
                if (r[2].ud[0] == 0)
                    goto L19b4b0;
                if (r[16].ud[0] == 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x12dd30, 0x19b390)) // MGGetAmbient
                        return;
                L19b390:
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x12dcb0, 0x19b3a0)) // MGGetPLight
                        return;
                L19b3a0:
                    r[4].ud[0] = sx(call.sp() + 0x140);
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x121840, 0x19b3b0)) // sceVu0CopyMatrix
                        return;
                L19b3b0:
                    r[4].ud[0] = sx(call.sp() + 0x180);
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x121840, 0x19b3c0)) // sceVu0CopyMatrix
                        return;
                L19b3c0:
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x121830, 0x19b3d0)) // sceVu0CopyVector
                        return;
                L19b3d0:
                    r[4].ud[0] = sx(call.sp() + 0x1c0);
                    r[5].ud[0] = sx(r[22].uw[0] + 0x10);
                    if (call.callGuest(8, 0x121830, 0x19b3e0)) // sceVu0CopyVector
                        return;
                L19b3e0:
                    r[5].ud[0] = sx(r[22].uw[0] + 0x60);
                    r[4].ud[0] = sx(call.sp() + 0x1d0);
                    if (call.callGuest(8, 0x121830, 0x19b3f0)) // sceVu0CopyVector
                        return;
                L19b3f0:
                    r[4].ud[0] = sx(DC_FIELD(CMapParts, frame, call.ram, r[22].uw[0]));
                    if (r[4].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(call.sp() + 0x1c0);
                        if (call.callGuest(8, 0x127ee0, 0x19b408)) // CFrame::SetPosition
                            return;
                    L19b408:
                        r[4].ud[0] = sx(DC_FIELD(CMapParts, frame, call.ram, r[22].uw[0]));
                        f[12] = word(call, call.sp() + 0x1d0);
                        f[13] = word(call, call.sp() + 0x1d4);
                        f[14] = word(call, call.sp() + 0x1d8);
                        if (call.callGuest(8, 0x128dc0, 0x19b420)) // CFrame::SetRotation
                            return;
                    }
                L19b420:
                    r[16].ud[0] = 1;
                }
                r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                r[5].ud[0] = sx(call.sp() + 0x1f0);
                r[6].ud[0] = sx(r[19].uw[0] + 0x30);
                if (call.callGuest(8, 0x128d60, 0x19b438)) // CFrame::GetWorldPosition
                    return;
            L19b438:
                r[4].ud[0] = sx(call.sp() + 0x200);
                r[5].ud[0] = sx(call.sp() + 0x1f0);
                r[6].ud[0] = sx(call.sp() + 0x1c0);
                if (call.callGuest(8, 0x1217b8, 0x19b44c)) // sceVu0SubVector
                    return;
            L19b44c:
                r[4].ud[0] = sx(call.sp() + 0x200);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x19b45c)) // sceVu0Normalize
                    return;
            L19b45c:
                f[0] = word(call, call.sp() + 0x200);
                r[2].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                word(call, r[2].uw[0] + 0xc0) = f[0];
                f[0] = word(call, call.sp() + 0x204);
                word(call, r[2].uw[0] + 0xd0) = f[0];
                f[0] = word(call, call.sp() + 0x208);
                word(call, r[2].uw[0] + 0xe0) = f[0];
                f[0] = word(call, r[19].uw[0] + 0x50);
                r[2].ud[0] = sx(r[17].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                word(call, r[3].uw[0] + 0x100) = f[0];
                f[0] = word(call, r[19].uw[0] + 0x54);
                word(call, r[3].uw[0] + 0x104) = f[0];
                f[0] = word(call, r[19].uw[0] + 0x58);
                word(call, r[3].uw[0] + 0x108) = f[0];
                r[2].ud[0] = 0x43000000;
                word(call, r[3].uw[0] + 0x10c) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] - 0x1);
                if (sd(r[17].ud[0]) >= 0)
                {
                L19b4b0:
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L19b4b4:
                    r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x19b320))
                            return;
                        goto L19b320;
                    }
                }
            }
            if (r[16].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xc0);
                r[5].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x12dc20, 0x19b4d8)) // MGSetPLight
                    return;
            }
        L19b4d8:
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x1e0);
            r[6] = r[21];
            r[7] = r[20];
            r[8] = r[23];
            if (call.callGuest(8, 0x19b0a0, 0x19b4f4)) // CMapParts::DrawLOD
                return;
        L19b4f4:
            if (r[16].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x12dd00, 0x19b508)) // MGSetAmbient
                    return;
            L19b508:
                r[4].ud[0] = sx(call.sp() + 0x180);
                r[5].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x12dc20, 0x19b518)) // MGSetPLight
                    return;
            }
        }
    L19b518:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x210, saves);
    }
    DC_RESUMES(0x19b260, 0x19b2ec, 0x19b368, 0x19b390, 0x19b3a0, 0x19b3b0, 0x19b3c0, 0x19b3d0, 0x19b3e0, 0x19b3f0,
               0x19b408, 0x19b420, 0x19b438, 0x19b44c, 0x19b45c, 0x19b320, 0x19b4d8, 0x19b4f4, 0x19b508, 0x19b518);

    // GetElementObjName(EDITPARTS_INFO *, char **, int, int): a leaf (no calls).
    DC_ROUTINE(0x19b680, "GetElementObjName__FP14EDITPARTS_INFOPPcii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19b6f4: goto L19b6f4;
        default: break;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
        if (r[4].ud[0] != 0)
        {
            if (sd(r[6].ud[0]) < 0)
                goto L19b6a4;
            r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L19b6a4:
                goto L19b77c;
            }
            if (sd(r[7].ud[0]) < 0)
                goto L19b6c0;
            r[3].ud[0] = sd(r[7].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L19b6c0:
                goto L19b77c;
            }
            r[3].ud[0] = sx(r[6].uw[0] << 5);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x30));
            if (r[6].ud[0] != 0)
            {
                r[7] = {};
                r[8] = {};
                goto L19b748;
            L19b6f4:
                r[4].ud[0] = r[9].ud[0] << 56;
                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                r[3].ud[0] = 0x20;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[7].uw[0] << 2);
                    r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[3].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
                    r[8] = {};
                    r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                }
                else
                {
                    r[3].ud[0] = sx(r[7].uw[0] << 2);
                    r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[3].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[9].uw[0]);
                    r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L19b748:
                r[9].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
                if (r[9].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x19b6f4))
                        return;
                    goto L19b6f4;
                }
                r[3].ud[0] = sx(r[7].uw[0] << 2);
                r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
                byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
                r[3].ud[0] = sx(r[7].uw[0] + 0x1);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
            }
        }
    L19b77c:
        return;
    }
    DC_RESUMES(0x19b680, 0x19b6f4);

    // CMapObject::DrawShadow(int): it calls CFrame::SetRotation, sceVu0CopyVector, CFrame::SetPosition,
    // MGDrawShadowFast2, MGDrawShadow.
    DC_ROUTINE(0x157760, "DrawShadow__10CMapObjectFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1577bc: goto L1577bc;
        case 0x1577d8: goto L1577d8;
        case 0x1577e8: goto L1577e8;
        case 0x1577f8: goto L1577f8;
        case 0x157824: goto L157824;
        case 0x157850: goto L157850;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[3].ud[0] = sx(DC_FIELD(CMapObject, shown, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[17].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x250000;
                r[2].ud[0] = 0x2540c0;
                r[3].ud[0] = sx(call.sp() + 0x50);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[25].ud[0] = sx(DC_FIELD(CMapObject, vtable, call.ram, r[17].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x1577bc))
                    return;
            L1577bc:
                r[4].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[17].uw[0]));
                r[18].ud[0] = sx(call.sp() + 0x44);
                f[12] = word(call, call.sp() + 0x40);
                f[13] = word(call, r[18].uw[0]);
                f[14] = word(call, call.sp() + 0x48);
                if (call.callGuest(8, 0x128dc0, 0x1577d8)) // CFrame::SetRotation
                    return;
            L1577d8:
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1577e8)) // sceVu0CopyVector
                    return;
            L1577e8:
                r[4].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x127ee0, 0x1577f8)) // CFrame::SetPosition
                    return;
            L1577f8:
                if (r[16].ud[0] != 0)
                {
                    f[1] = DC_FIELD(CMapObject, shadowY, call.ram, r[17].uw[0]);
                    f[0] = word(call, r[18].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    word(call, r[18].uw[0]) = f[0];
                    r[4].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[17].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[6].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x1304d0, 0x157824)) // MGDrawShadowFast2
                        return;
                L157824:
                    goto L157850;
                }
                f[1] = DC_FIELD(CMapObject, shadowY, call.ram, r[17].uw[0]);
                f[0] = word(call, r[18].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[18].uw[0]) = f[0];
                r[4].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x1305f0, 0x157850)) // MGDrawShadow
                    return;
            }
        }
    L157850:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x157760, 0x1577bc, 0x1577d8, 0x1577e8, 0x1577f8, 0x157824, 0x157850);

    // CMapObject::DrawShade(): it calls CFrame::SetRotation, sceVu0CopyVector, CFrame::SetPosition, MGDrawShade.
    DC_ROUTINE(0x157870, "DrawShade__10CMapObjectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1578ac: goto L1578ac;
        case 0x1578c4: goto L1578c4;
        case 0x1578d4: goto L1578d4;
        case 0x1578e4: goto L1578e4;
        case 0x1578f0: goto L1578f0;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMapObject, shown, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapObject, shadeFrame, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x20);
                r[25].ud[0] = sx(DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x1578ac))
                    return;
            L1578ac:
                r[4].ud[0] = sx(DC_FIELD(CMapObject, shadeFrame, call.ram, r[16].uw[0]));
                f[12] = word(call, call.sp() + 0x20);
                f[13] = word(call, call.sp() + 0x24);
                f[14] = word(call, call.sp() + 0x28);
                if (call.callGuest(8, 0x128dc0, 0x1578c4)) // CFrame::SetRotation
                    return;
            L1578c4:
                r[4].ud[0] = sx(call.sp() + 0x20);
                r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1578d4)) // sceVu0CopyVector
                    return;
            L1578d4:
                r[4].ud[0] = sx(DC_FIELD(CMapObject, shadeFrame, call.ram, r[16].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x20);
                if (call.callGuest(8, 0x127ee0, 0x1578e4)) // CFrame::SetPosition
                    return;
            L1578e4:
                r[4].ud[0] = sx(DC_FIELD(CMapObject, shadeFrame, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x130760, 0x1578f0)) // MGDrawShade
                    return;
            }
        }
    L1578f0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x157870, 0x1578ac, 0x1578c4, 0x1578d4, 0x1578e4, 0x1578f0);

    // CObjectFrame::SetRotation(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x157a20, "SetRotation__12CObjectFrameFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CObjectFrame, rotX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CObjectFrame, rotY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CObjectFrame, rotZ, call.ram, r[4].uw[0]) = f[14];
        r[3].ud[0] = 1;
        DC_FIELD(CObjectFrame, changed, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CDungeonMap::SetNPC(int, unsigned int *, int, float *, float *, int, int, CDataAlloc2<1> *): it calls
    // CFrameAttr::CFrameAttr, CTexAnimeData::Initialize, CCharacter::InitializeTexAnime, printf, CFrame::SetAttr,
    // SetFrameAttr, sceVu0CopyVector.
    DC_ROUTINE(0x1c1c00, "SetNPC__11CDungeonMapFiPUiiPfPfiiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c1c94: goto L1c1c94;
        case 0x1c1ce8: goto L1c1ce8;
        case 0x1c1ca8: goto L1c1ca8;
        case 0x1c1d34: goto L1c1d34;
        case 0x1c1d64: goto L1c1d64;
        case 0x1c1d8c: goto L1c1d8c;
        case 0x1c1da4: goto L1c1da4;
        case 0x1c1db4: goto L1c1db4;
        case 0x1c1dc8: goto L1c1dc8;
        case 0x1c1ddc: goto L1c1ddc;
        default: break;
        }
        call.open(0x130, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[23] = r[6];
        r[30] = r[7];
        word(call, call.sp() + 0xc0) = r[8].uw[0];
        word(call, call.sp() + 0xb0) = r[9].uw[0];
        word(call, call.sp() + 0xac) = r[10].uw[0];
        r[20] = r[11];
        r[3].ud[0] = 0x1330;
        r[16].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[19].ud[0] = sx(r[3].uw[0] + 0x4fcc);
        r[19].ud[0] = sx(r[19].uw[0] + 0x7ff8);
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[21].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (sd(r[21].ud[0]) >= 0)
                    goto L1c1c88;
            }
            goto L1c1e38;
        L1c1c88:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x127d40, 0x1c1c94)) // C::__ct
                return;
        L1c1c94:
            r[2].ud[0] = 1;
            byte(call, call.sp() + 0xdc) = static_cast<uint8_t>(r[2].uw[0]);
            r[17] = {};
            goto L1c1cec;
        L1c1ca8:
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 8);
            r[2].ud[0] = 0x1f00000;
            r[2].ud[0] = 0x1f02440;
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1c1ce8)) // CTexAnimeData::Initialize
                return;
        L1c1ce8:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1c1cec:
            r[2].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c1ca8))
                    return;
                goto L1c1ca8;
            }
            r[18].ud[0] = sx(r[22].uw[0] + r[16].uw[0]);
            r[17].ud[0] = sx(r[18].uw[0] + 0x3df8);
            r[17].ud[0] = sx(r[17].uw[0] + 0x7ff8);
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 8);
            r[2].ud[0] = 0x1f00000;
            r[2].ud[0] = 0x1f02440;
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[17];
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x137ff0, 0x1c1d34)) // CCharacter::InitializeTexAnime
                return;
        L1c1d34:
            r[8].ud[0] = sx(r[21].uw[0] + 0x40);
            r[4] = r[17];
            r[5] = r[23];
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x29bdf8;
            r[7].ud[0] = sx(word(call, call.sp() + 0x130));
            r[9] = r[7];
            r[10] = {};
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xbc));
            if (call.callGuest(8, r[25].uw[0], 0x1c1d64))
                return;
        L1c1d64:
            r[2] = r[18];
            r[17].ud[0] = sx(r[2].uw[0] + 0x3eb4);
            r[17].ud[0] = sx(r[17].uw[0] + 0x7ff8);
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29be10;
                if (call.callGuest(8, 0x104698, 0x1c1d8c)) // printf
                    return;
            }
        L1c1d8c:
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x128b50, 0x1c1da4)) // CFrame::SetAttr
                return;
        L1c1da4:
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x125ef0, 0x1c1db4)) // SetFrameAttr
                return;
        L1c1db4:
            r[4].ud[0] = sx(r[18].uw[0] + 0x4fa8);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[5].ud[0] = sx(word(call, call.sp() + 0xc0));
            if (call.callGuest(8, 0x121830, 0x1c1dc8)) // sceVu0CopyVector
                return;
        L1c1dc8:
            r[4].ud[0] = sx(r[18].uw[0] + 0x4fb8);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[5].ud[0] = sx(word(call, call.sp() + 0xb0));
            if (call.callGuest(8, 0x121830, 0x1c1ddc)) // sceVu0CopyVector
                return;
        L1c1ddc:
            r[4].ud[0] = sx(r[16].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x3040) = r[30].uw[0];
            r[3].ud[0] = sx(word(call, call.sp() + 0xac));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x3038) = r[3].uw[0];
            r[3].ud[0] = 1;
            word(call, r[19].uw[0]) = r[3].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x3034) = r[20].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x35a8) = r[20].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x35ac) = 0;
            r[3].ud[0] = 0xffffffffbf800000ull;
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x35b0) = r[3].uw[0];
        }
    L1c1e38:
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1c1c00, 0x1c1c94, 0x1c1ce8, 0x1c1ca8, 0x1c1d34, 0x1c1d64, 0x1c1d8c, 0x1c1da4, 0x1c1db4, 0x1c1dc8,
               0x1c1ddc);

    // CObjectFrame::SetMoment(CVector3<f>): a leaf (no calls).
    DC_ROUTINE(0x1579e0, "SetMoment__12CObjectFrameF11CVector3<f>", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[6].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        r[5].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x50), &r[3]);
        r[3].ud[0] = 1;
        DC_FIELD(CObjectFrame, changed, call.ram, r[4].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }

    // CObjectFrame::SetRotation(CVector3<f>): a leaf (no calls).
    DC_ROUTINE(0x157a40, "SetRotation__12CObjectFrameF11CVector3<f>", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[6].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        r[5].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x60), &r[3]);
        r[3].ud[0] = 1;
        DC_FIELD(CObjectFrame, changed, call.ram, r[4].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }

    // CObjectFrame::SetRotVelocity(CVector3<f>): a leaf (no calls).
    DC_ROUTINE(0x157a80, "SetRotVelocity__12CObjectFrameF11CVector3<f>", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[6].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        r[5].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x70), &r[3]);
        r[3].ud[0] = 1;
        DC_FIELD(CObjectFrame, changed, call.ram, r[4].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }

    // LoadMapObject(CMapParts *, unsigned int **, CDataAlloc2<1> *): it calls LoadMDSFileLOD, CFrameAttr::CFrameAttr,
    // CFrame::SetAttr, SetFrameAttr, CObjectFrame::SetFrame, LoadMDSFile, LoadCollisionFile.
    DC_ROUTINE(0x19b790, "LoadMapObject__FP9CMapPartsPPUiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19b7cc: goto L19b7cc;
        case 0x19b7d8: goto L19b7d8;
        case 0x19b824: goto L19b824;
        case 0x19b834: goto L19b834;
        case 0x19b7f8: goto L19b7f8;
        case 0x19b868: goto L19b868;
        case 0x19b878: goto L19b878;
        case 0x19b8a0: goto L19b8a0;
        case 0x19b884: goto L19b884;
        case 0x19b8d4: goto L19b8d4;
        case 0x19b8f0: goto L19b8f0;
        case 0x19b924: goto L19b924;
        case 0x19b94c: goto L19b94c;
        case 0x19b968: goto L19b968;
        default: break;
        }
        call.open(0xe0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x126eb0, 0x19b7cc)) // LoadMDSFileLOD
            return;
    L19b7cc:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x127d40, 0x19b7d8)) // C::__ct
            return;
    L19b7d8:
        r[16].ud[0] = 1;
        byte(call, call.sp() + 0x8c) = static_cast<uint8_t>(r[16].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0x88);
        byte(call, r[17].uw[0]) = static_cast<uint8_t>(0);
        r[2].ud[0] = 0x40;
        half(call, call.sp() + 0xd0) = static_cast<uint16_t>(r[2].uw[0]);
        goto L19b838;
    L19b7f8:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[21].ud[0] = sx(r[2].uw[0] + 0x70);
        r[4].ud[0] = sx(word(call, r[21].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x44;
            if (call.callGuest(8, 0x128b50, 0x19b824)) // CFrame::SetAttr
                return;
        L19b824:
            r[4].ud[0] = sx(word(call, r[21].uw[0]));
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x125ef0, 0x19b834)) // SetFrameAttr
                return;
        }
    L19b834:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19b838:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19b7f8))
                return;
            goto L19b7f8;
        }
        r[2].ud[0] = 0x42c80000;
        word(call, call.sp() + 0x84) = r[2].uw[0];
        r[6].ud[0] = 1;
        byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4].ud[0] = sx(word(call, call.sp() + 0x70));
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[7] = {};
        if (call.callGuest(8, 0x128b50, 0x19b868)) // CFrame::SetAttr
            return;
    L19b868:
        r[4].ud[0] = sx(word(call, call.sp() + 0x70));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x19b878)) // SetFrameAttr
            return;
    L19b878:
        r[16] = {};
        goto L19b8a4;
    L19b884:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4] = r[20];
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x70));
        r[6] = r[16];
        if (call.callGuest(8, 0x1570c0, 0x19b8a0)) // CObjectFrame::SetFrame
            return;
    L19b8a0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19b8a4:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19b884))
                return;
            goto L19b884;
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            r[6].ud[0] = 0xe;
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x19b8d4)) // LoadMDSFile
                return;
        L19b8d4:
            DC_FIELD(CMapParts, extraModelA, call.ram, r[20].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x14));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            if (call.callGuest(8, 0x126f70, 0x19b8f0)) // LoadCollisionFile
                return;
        L19b8f0:
            DC_FIELD(CMapParts, collisionFrame, call.ram, r[20].uw[0]) = r[2].uw[0];
        }
        else
        {
            DC_FIELD(CMapParts, collisionFrame, call.ram, r[20].uw[0]) = 0;
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x18));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x19b924)) // LoadMDSFile
                return;
        L19b924:
            DC_FIELD(CMapParts, extraModelB, call.ram, r[20].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x1c));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x19b94c)) // LoadMDSFile
                return;
        L19b94c:
            DC_FIELD(CMapParts, subFrame, call.ram, r[20].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            if (call.callGuest(8, 0x126f70, 0x19b968)) // LoadCollisionFile
                return;
        L19b968:
            DC_FIELD(CMapParts, collisionFrame2, call.ram, r[20].uw[0]) = r[2].uw[0];
        }
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x19b790, 0x19b7cc, 0x19b7d8, 0x19b824, 0x19b834, 0x19b7f8, 0x19b868, 0x19b878, 0x19b8a0, 0x19b884,
               0x19b8d4, 0x19b8f0, 0x19b924, 0x19b94c, 0x19b968);

    // CFrameAttr::CFrameAttr(): it calls CFrameAttr::Initialize.
    DC_ROUTINE(0x127d40, "__ct__10CFrameAttrFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x127d58: goto L127d58;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x127cc0, 0x127d58)) // CFrameAttr::Initialize
            return;
    L127d58:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x127d40, 0x127d58);
}
