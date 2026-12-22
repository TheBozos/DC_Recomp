// The town editor's parts (Georama): CEditPartsInfo (each part's state, methods at 0x199f90..) and CEditGround's
// placed objects (0x1a1880..), and the sprite table. The info lives in the save data (save_data + 0x6E4 on): its
// requests and completed events (GetRequest, GetCompEvent, SetCompEvent), the next parts, Clear and Initialize.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        constexpr uint32_t kPartsInfo = 0x64, kPartsInfoSize = 0xe8; // CEditPartsInfo: EDITPARTS_INFO[24] at + 0x64
        constexpr int32_t kParts = 24;
        constexpr uint32_t kObjects = 0x30, kObjectSize = 0x2a0;     // CEditGround: 128 placed objects at + 0x30
        constexpr uint32_t kObjectCount = 128;
        constexpr uint32_t kSprites = 0x1d3dd20, kSpriteSize = 0x88; // 16 sprites
        constexpr int32_t kSpriteCount = 16;

        // EDITPARTS_INFO *CEditPartsInfo::GetPartsInfo(int i): nullptr (v0 cleared whole) out of range.
        uint32_t partsInfo(const Call &call, uint32_t self, int32_t i)
        {
            if (i < 0 || i >= kParts)
            {
                call.ctx->r[2] = {};
                return 0;
            }
            const uint32_t info = self + static_cast<uint32_t>(i) * kPartsInfoSize + kPartsInfo;
            call.ret(info);
            return info;
        }
    }

    DC_ROUTINE(0x199fd0, "GetPartsInfo__14CEditPartsInfoFi", leaf, v0)
    {
        partsInfo(call, call.arg(0), static_cast<int32_t>(call.arg(1)));
    }

    // int CheckPartsInfo(EDITPARTS_INFO *): whether the part is in use (+ 0x08) with a count above 0 (+ 0x18).
    DC_ROUTINE(0x199f90, "CheckPartsInfo__FP14EDITPARTS_INFO", leaf, v0)
    {
        const uint32_t info = call.arg(0);
        if (*Ptr<uint32_t>{call.ram, info + 0x8} == 0 || static_cast<int32_t>(*Ptr<uint32_t>{call.ram, info + 0x18}) <= 0)
            call.ctx->r[2] = {};
        else
            call.ret(1);
    }

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
    }

    // int CEditPartsInfo::CheckComplete(int i): part i's six pieces all done: none with a state >= 0 (+ 0x24) and
    // + 0x2C zero. The original's registers: v0 the part (GetPartsInfo's answer), a1 the piece's index, a0 the piece,
    // v1 what it last read; its loop's head 0x19A050.
    DC_ROUTINE(0x19a020, "CheckComplete__14CEditPartsInfoFi", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19a030: goto found;
        case 0x19a050: goto piece;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        if (call.callSite(8, 0x199fd0, 0x19a030))
            return;
        call.ret(partsInfo(call, call.arg(0), static_cast<int32_t>(call.arg(1))));
    found:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto done;
        }
        r[5] = {};
        goto test;
        for (;;)
        {
        piece:
            r[3].ud[0] = sx(r[5].uw[0] << 5);
            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[4].uw[0] + 0x24});
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[4].uw[0] + 0x2c});
                if (r[3].ud[0] == 0)
                {
                    r[2] = {};
                    goto done;
                }
            }
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        test:
            r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19a050))
                return;
        }
        r[2].ud[0] = 1;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x19a020, 0x19a030, 0x19a050);

    // CEditObject *CEditGround::GetPartsObject(int id): the placed object with that id (+ 0xF0) among those in use
    // (+ 0xE8 >= 0), nullptr (v0 cleared whole) if none. v0 walks the objects, a0 counts them, v1 what it last
    // compared; its loop's head 0x1A1890.
    DC_ROUTINE(0x1a1880, "GetPartsObject__11CEditGroundFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x1a1890)
        {
            r[2].ud[0] = sx(r[4].uw[0] + kObjects);
            r[4] = {};
            goto test;
        }
        for (;;)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[2].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[2].uw[0]));
                if (r[3].ud[0] == r[5].ud[0])
                    return; // v0: the object
            }
            r[4].ud[0] = sx(r[4].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] + kObjectSize);
        test:
            r[3].ud[0] = sd(r[4].ud[0]) < static_cast<int64_t>(kObjectCount) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a1890))
                return;
        }
        r[2] = {};
    }
    DC_RESUMES(0x1a1880, 0x1a1890);

    // CSprite *GetSprite(int i): one of the 16 sprites, nullptr (v0 cleared whole) out of range.
    DC_ROUTINE(0x18a150, "GetSprite__Fi", leaf, v0)
    {
        const int32_t i = static_cast<int32_t>(call.arg(0));
        if (i < 0 || i >= kSpriteCount)
        {
            call.ctx->r[2] = {};
            return;
        }
        call.leave(3, static_cast<uint32_t>(i) * 17 * 8);
        call.ret(kSprites + static_cast<uint32_t>(i) * kSpriteSize);
    }

    namespace
    {
        float fword(const Call &call, uint32_t a) { return ps2::value(*Ptr<uint32_t>{call.ram, a}); }
        float wordInt(const Call &call, uint32_t a) { return ps2::fromInt(static_cast<int32_t>(*Ptr<uint32_t>{call.ram, a})); }
        float fdiv(const Call &call, float a, float b)
        {
            if (bozo::ps2f::isZero(ps2::bits(b)))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            return ps2::div(a, b);
        }
    }

    // CEditArea: a grid over the town, origin (+ 0x10, + 0x14, + 0x18), cell sizes (+ 0x20 across x and z, + 0x24 up),
    // cells (+ 0x08 across, + 0x0C deep), each cell's code at + 0x38 + 0x1C0 i + 0x1C j.

    // int CEditArea::CheckArea(float x, float y, float z): (x, z) inside the grid, edges included. 1, or v0 cleared
    // whole; f0-f3 and FCR31.C as the original's compares leave them.
    DC_ROUTINE(0x16f090, "CheckArea__9CEditAreaFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        const uint32_t self = call.arg(0);
        const float x = call.farg(0), z = call.farg(2);
        const float left = fword(call, self + 0x10), near = fword(call, self + 0x18), cell = fword(call, self + 0x20);
        call.leaveF(1, left);
        bool c = ps2::less(x, left);
        call.leaveCondition(c);
        if (c)
            return void(r[2] = {});
        call.leaveF(3, near);
        c = ps2::less(z, near);
        call.leaveCondition(c);
        if (c)
            return void(r[2] = {});
        call.leaveF(2, cell);
        float edge = ps2::add(left, ps2::mul(cell, wordInt(call, self + 8)));
        call.leaveF(0, edge);
        c = ps2::lessEqual(x, edge);
        call.leaveCondition(c);
        if (!c)
            return void(r[2] = {});
        edge = ps2::add(near, ps2::mul(cell, wordInt(call, self + 0xc)));
        call.leaveF(0, edge);
        c = ps2::lessEqual(z, edge);
        call.leaveCondition(c);
        if (!c)
            return void(r[2] = {});
        r[2].ud[0] = 1;
    }

    // int CEditArea::GetCode(int i, int j): the cell's code, -1 outside the grid. v1 the row (this + 0x1C0 i) when
    // both are inside.
    DC_ROUTINE(0x16dbd0, "GetCode__9CEditAreaFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        const uint32_t self = call.arg(0);
        const int32_t i = static_cast<int32_t>(call.arg(1)), j = static_cast<int32_t>(call.arg(2));
        auto inside = [&](int32_t k, uint32_t count) {
            if (k < 0)
                return false;
            const bool in = k < static_cast<int32_t>(*Ptr<uint32_t>{call.ram, self + count});
            r[2].ud[0] = in ? 1 : 0;
            return in;
        };
        if (!inside(i, 8) || !inside(j, 0xc))
            return call.ret(0xffffffffu);
        const uint32_t row = self + static_cast<uint32_t>(i) * 0x1c0;
        call.leave(3, row);
        call.ret(*Ptr<uint32_t>{call.ram, row + static_cast<uint32_t>(j) * 0x1c + 0x38});
    }

    // void CEditArea::GetPos(CVector3<int> *cell, float x, float y, float z): the cell holding a point: (x - left +
    // half) / size, (y - bottom) / height, (z - near + half) / size, each through __fixsfsi (guest code; the half at
    // gp - 0x7F80). s1 this, s0 cell; f21 f20 y and z on the way.
    DC_ROUTINE(0x16d880, "GetPos__9CEditAreaFP11CVector3<i>fff", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x16d8d4: goto x;
        case 0x16d8e8: goto y;
        case 0x16d8fc: goto z;
        default: break;
        }
        call.open(0x40, saves);
        *Ptr<uint32_t>{call.ram, call.sp() + 4} = call.ctx->fu[21];
        *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
        r[17] = r[4], r[16] = r[5];
        {
            const uint32_t self = r[4].uw[0];
            float fx = ps2::sub(call.farg(0), fword(call, self + 0x10));
            call.leaveF(21, ps2::sub(call.farg(1), fword(call, self + 0x14)));
            float fz = ps2::sub(call.farg(2), fword(call, self + 0x18));
            const float half = fword(call, call.gpRelative(-0x7f80));
            fx = ps2::add(fx, half), fz = ps2::add(fz, half);
            call.leaveF(20, fz);
            const float size = fword(call, self + 0x20);
            call.leaveF(0, size);
            call.leaveF(12, fdiv(call, fx, size));
        }
        if (call.callGuest(8, 0x1110b0, 0x16d8d4))
            return;
    x:
        *Ptr<uint32_t>{call.ram, r[16].uw[0]} = r[2].uw[0];
        call.leaveF(0, fword(call, r[17].uw[0] + 0x24));
        call.leaveF(12, fdiv(call, ps2::value(call.ctx->fu[21]), ps2::value(call.ctx->fu[0])));
        if (call.callGuest(8, 0x1110b0, 0x16d8e8))
            return;
    y:
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 4} = r[2].uw[0];
        call.leaveF(0, fword(call, r[17].uw[0] + 0x20));
        call.leaveF(12, fdiv(call, ps2::value(call.ctx->fu[20]), ps2::value(call.ctx->fu[0])));
        if (call.callGuest(8, 0x1110b0, 0x16d8fc))
            return;
    z:
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 8} = r[2].uw[0];
        call.ctx->fu[21] = *Ptr<uint32_t>{call.ram, call.sp() + 4};
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x40, saves);
    }
    DC_RESUMES(0x16d880, 0x16d8d4, 0x16d8e8, 0x16d8fc);

    // void CEditArea::GetPos(CVector3<float> *p, int i, int j, int k): a cell's corner (origin + cell * size). f0 the
    // last sum, f1 its product.
    DC_ROUTINE(0x16d920, "GetPos__9CEditAreaFP11CVector3<f>iii", leaf, none)
    {
        const uint32_t self = call.arg(0), out = call.arg(1);
        const uint32_t size[3] = {0x20, 0x24, 0x20};
        for (int a = 0; a < 3; ++a)
        {
            const float product =
                ps2::mul(ps2::fromInt(static_cast<int32_t>(call.arg(2 + a))), fword(call, self + size[a]));
            const float sum = ps2::add(fword(call, self + 0x10 + 4 * a), product);
            call.leaveF(1, product), call.leaveF(0, sum);
            *Ptr<uint32_t>{call.ram, out + 4 * a} = ps2::bits(sum);
        }
    }

    // int CEditGround::GetAreaCode(float x, float y, float z): the first of its 4 areas (+ 0x04 + 4 i, up to the first
    // empty) holding the point (CheckArea), -1 if none. s1 this, s0 the area's index; f22 f21 f20 the point; the
    // loop's head 0x1A16E8.
    DC_ROUTINE(0x1a16b0, "GetAreaCode__11CEditGroundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a16e8: goto area;
        case 0x1a1710: goto checked;
        default: break;
        }
        call.open(0x40, saves);
        *Ptr<uint32_t>{call.ram, call.sp() + 8} = fu[22];
        *Ptr<uint32_t>{call.ram, call.sp() + 4} = fu[21];
        *Ptr<uint32_t>{call.ram, call.sp()} = fu[20];
        r[17] = r[4], fu[22] = fu[12], fu[21] = fu[13], fu[20] = fu[14];
        r[16] = {};
        goto test;
    area:
        r[2].ud[0] = sx(r[16].uw[0] * 4 + r[17].uw[0]);
        r[4].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[2].uw[0] + 4});
        if (r[4].ud[0] != 0)
        {
            fu[12] = fu[22], fu[13] = fu[21], fu[14] = fu[20];
            if (call.callGuest(8, 0x16f090, 0x1a1710))
                return;
        checked:
            if (r[2].ud[0] != 0)
            {
                r[2] = r[16];
                goto done;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        test:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a16e8))
                    return;
                goto area;
            }
        }
        r[2].ud[0] = sx(0xffffffffu);
    done:
        fu[22] = *Ptr<uint32_t>{call.ram, call.sp() + 8};
        fu[21] = *Ptr<uint32_t>{call.ram, call.sp() + 4};
        fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a16b0, 0x1a16e8, 0x1a1710);

    // int run_event_check(): whether an event keeps the town editor busy: one of four flags (0x2A2878, 0x2A2888,
    // 0x2A2898, edEventFlag4), the system message (EdSystemMesCheck), the items-over warning (EdCheckItemOver). 1, or
    // v0 cleared whole.
    DC_ROUTINE(0x177ec0, "run_event_check__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x177f00: goto message;
        case 0x177f10: goto items;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        for (int32_t flag : {world().gotoDungeon, world().gotoMenu})
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(flag));
            if (r[2].ud[0] != 0)
                goto yes;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(world().edFadeEventPending));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(world().edEventFlag4));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x173640, 0x177f00))
                    return;
            message:
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x173210, 0x177f10))
                        return;
                items:
                    if (r[2].ud[0] == 0)
                    {
                        r[2] = {};
                        goto done;
                    }
                }
            }
        }
    yes:
        r[2].ud[0] = 1;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x177ec0, 0x177f00, 0x177f10);

    // int FadeOutToEvent(int event, int priority): with the editor's events on (gp - 0x78D0), and no fade to an event
    // pending (edFadeEventPending) or one of a lower priority (edFadePriority below this one): the event and its
    // priority kept, the fade to black started (0x189790: colour 0, 0, 0 over 60 frames); 1. Otherwise 0.
    DC_ROUTINE(0x177b70, "FadeOutToEvent__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        World &w = world();
        switch (call.from)
        {
        case 0x177bdc: goto faded;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.gpRelative(-0x78d0)});
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.edFadeEventPending));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(w.edFadePriority));
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto no;
            }
            w.edFadeEventPending = static_cast<int32_t>(r[4].uw[0]);
            w.edFadePriority = static_cast<int32_t>(r[5].uw[0]);
            f[12] = 0;
            f[13] = f[12];
            f[14] = f[12];
            r[4].ud[0] = 0x3c;
            if (call.callGuest(8, 0x189790, 0x177bdc))
                return;
        faded:
            r[2].ud[0] = 1;
            goto out;
        }
    no:
        r[2] = {};
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177b70, 0x177bdc);


    // void CEditPartsInfo::Clear(): the info cleared.
    DC_ROUTINE(0x19a280, "Clear__14CEditPartsInfoFv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19a28c: goto L19a28c;
        default: break;
        }
        r[5] = {};
        goto L19a2ac;
        for (;;)
        {
        L19a28c:
            r[3].ud[0] = sx((((((r[5].uw[0] << 3) - r[5].uw[0]) << 2) + r[5].uw[0]) << 3) + r[4].uw[0]);
            DC_MEMBER(EditPartRecord, placedCount, call.ram, r[3].uw[0] + 0x70) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L19a2ac:
            r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19a28c))
                return;
        }
        return;
    }
    DC_RESUMES(0x19a280, 0x19a28c);

    // void CEditPartsInfo::Initialize(int, EPARTS_INFO_HEADER *): the info set up from its header.
    DC_ROUTINE(0x19a740, "Initialize__14CEditPartsInfoFiP18EPARTS_INFO_HEADER", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19a774: goto L19a774;
        default: break;
        }
        r[7].ud[0] = sx(((((r[5].uw[0] << 3) - r[5].uw[0]) << 2) + r[5].uw[0]) << 3);
        r[3].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        DC_MEMBER(EditPartRecord, partNo, call.ram, r[3].uw[0] + 0x64) = r[5].uw[0];
        DC_MEMBER(EditPartRecord, inUse, call.ram, r[3].uw[0] + 0x6c) = 0;
        DC_MEMBER(EditPartRecord, flags, call.ram, r[3].uw[0] + 0x68) = 0;
        DC_MEMBER(EditPartRecord, placedCount, call.ram, r[3].uw[0] + 0x70) = 0;
        r[5] = {};
        goto L19a778;
        for (;;)
        {
        L19a774:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L19a778:
            r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19a774))
                return;
        }
        r[3].ud[0] = sx(DC_FIELD(EditPartsInfoHeader, width, call.ram, r[6].uw[0]));
        r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        DC_MEMBER(EditPartRecord, width, call.ram, r[4].uw[0] + 0x80) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(EditPartsInfoHeader, depth, call.ram, r[6].uw[0]));
        DC_MEMBER(EditPartRecord, depth, call.ram, r[4].uw[0] + 0x84) = r[3].uw[0];
        DC_MEMBER(EditPartRecord, header, call.ram, r[4].uw[0] + 0x148) = r[6].uw[0];
        return;
    }
    DC_RESUMES(0x19a740, 0x19a774);

    // int CEditPartsInfo::GetRequest(int): a part's request.
    DC_ROUTINE(0x19a140, "GetRequest__14CEditPartsInfoFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L19a160;
        }
        r[2] = {};
        goto L19a170;
    L19a160:
        r[2].ud[0] = sx(DC_ELEMENT(EditPartsInfo, requests, call.ram, ((r[5].uw[0] << 2) + r[4].uw[0]) + 0x4));
    L19a170:
        return;
    }

    // int CEditPartsInfo::GetCompEvent(int): whether a part's event is completed (GetPartsInfo).
    DC_ROUTINE(0x19a100, "GetCompEvent__14CEditPartsInfoFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x19a110: goto L19a110;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x199fd0, 0x19a110)) // CEditPartsInfo::GetPartsInfo
            return;
    L19a110:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0 < (sx(DC_FIELD(EditPartRecord, flags, call.ram, r[2].uw[0])) & 0x1) ? 1 : 0;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x19a100, 0x19a110);

    // void CEditPartsInfo::SetCompEvent(int, int): a part's event marked completed.
    DC_ROUTINE(0x19a0a0, "SetCompEvent__14CEditPartsInfoFii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a0b8: goto L19a0b8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[6];
        if (call.callGuest(8, 0x199fd0, 0x19a0b8)) // CEditPartsInfo::GetPartsInfo
            return;
    L19a0b8:
        if (r[2].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(EditPartRecord, flags, call.ram, r[2].uw[0])) | 0x1;
                DC_FIELD(EditPartRecord, flags, call.ram, r[2].uw[0]) = r[3].uw[0];
                goto L19a0ec;
            }
            r[4].ud[0] = sx(DC_FIELD(EditPartRecord, flags, call.ram, r[2].uw[0]));
            r[3].ud[0] = r[4].ud[0] & sx(0xfffffffe);
            DC_FIELD(EditPartRecord, flags, call.ram, r[2].uw[0]) = r[3].uw[0];
        }
    L19a0ec:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x19a0a0, 0x19a0b8);

    // int CEditPartsInfo::GetNextParts(int): the next part (CheckPartsInfo), -1 if none.
    DC_ROUTINE(0x19a210, "GetNextParts__14CEditPartsInfoFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a23c: goto L19a23c;
        case 0x19a250: goto L19a250;
        case 0x19a228: goto L19a228;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
    L19a228:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[4] = r[17];
        r[5] = r[16];
        if (call.callGuest(8, 0x199fd0, 0x19a23c)) // CEditPartsInfo::GetPartsInfo
            return;
    L19a23c:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x199f90, 0x19a250)) // CheckPartsInfo
                return;
        L19a250:
            if (r[2].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x19a228))
                    return;
                goto L19a228;
            }
            r[2] = r[16];
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x19a210, 0x19a23c, 0x19a250, 0x19a228);

    // int CEditPartsInfo::GetNextPartsNum(int): the parts left (CheckPartsInfo).
    DC_ROUTINE(0x19a180, "GetNextPartsNum__14CEditPartsInfoFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a1b8: goto L19a1b8;
        case 0x19a1cc: goto L19a1cc;
        case 0x19a1a8: goto L19a1a8;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16] = {};
        r[17].ud[0] = sx(r[5].uw[0] + 0x1);
        goto L19a1dc;
    L19a1a8:
        r[4] = r[18];
        r[5] = r[17];
        if (call.callGuest(8, 0x199fd0, 0x19a1b8)) // CEditPartsInfo::GetPartsInfo
            return;
    L19a1b8:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x199f90, 0x19a1cc)) // CheckPartsInfo
                return;
        L19a1cc:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L19a1dc:
            r[2].ud[0] = sd(r[17].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19a1a8))
                    return;
                goto L19a1a8;
            }
        }
        r[2] = r[16];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x19a180, 0x19a1b8, 0x19a1cc, 0x19a1a8);

    // void CEditPartsInfo::Initialize(int): a village's info set up from its Atla parts data.
    DC_ROUTINE(0x19a570, "Initialize__14CEditPartsInfoFi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a5a0: goto L19a5a0;
        case 0x19a5ac: goto L19a5ac;
        case 0x19a614: goto L19a614;
        case 0x19a6a8: goto L19a6a8;
        case 0x19a664: goto L19a664;
        case 0x19a5e4: goto L19a5e4;
        default: break;
        }
        call.open(0x100, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = {};
        r[6].ud[0] = 0xbc;
        if (call.callGuest(8, 0x103568, 0x19a5a0)) // memset
            return;
    L19a5a0:
        r[3] = {};
        goto L19a5c8;
        for (;;)
        {
        L19a5ac:
            r[5].ud[0] = sx(0xffffffff);
            r[4].ud[0] = sx((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + call.sp());
            word(call, r[4].uw[0] + 0x58) = r[5].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L19a5c8:
            r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[4].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19a5ac))
                return;
        }
        DC_FIELD(EditPartsInfo, word1624, call.ram, r[18].uw[0]) = 0;
        r[16] = {};
        goto L19a710;
        for (;;)
        {
        L19a5e4:
            if (sd(r[17].ud[0]) >= 0)
            {
                r[3].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L19a604;
            }
            r[4].ud[0] = sx(call.sp() + 0x40);
            goto L19a618;
        L19a604:
            r[4] = r[17];
            r[5] = r[16];
            if (call.callGuest(8, 0x158e00, 0x19a614)) // GetEditAtraPartsData
                return;
        L19a614:
            r[4] = r[2];
        L19a618:
            r[5].ud[0] = sx(((((r[16].uw[0] << 3) - r[16].uw[0]) << 2) + r[16].uw[0]) << 3);
            r[6].ud[0] = sx(r[5].uw[0] + r[18].uw[0]);
            DC_MEMBER(EditPartRecord, partNo, call.ram, r[6].uw[0] + 0x64) = r[16].uw[0];
            DC_MEMBER(EditPartRecord, inUse, call.ram, r[6].uw[0] + 0x6c) = 0;
            DC_MEMBER(EditPartRecord, flags, call.ram, r[6].uw[0] + 0x68) = 0;
            r[3].ud[0] = sx(DC_FIELD(AtlaPartsData, count, call.ram, r[4].uw[0]));
            DC_MEMBER(EditPartRecord, totalCount, call.ram, r[6].uw[0] + 0x7c) = r[3].uw[0];
            DC_MEMBER(EditPartRecord, placedCount, call.ram, r[6].uw[0] + 0x70) = 0;
            r[3].ud[0] = sx(DC_MEMBER(AtlaPartsData, icon, call.ram, r[4].uw[0] + 0x8));
            DC_MEMBER(EditPartRecord, icon, call.ram, r[6].uw[0] + 0x74) = r[3].uw[0];
            r[3].ud[0] = sx(DC_MEMBER(AtlaPartsData, value10, call.ram, r[4].uw[0] + 0x10));
            DC_MEMBER(EditPartRecord, atla14, call.ram, r[6].uw[0] + 0x78) = r[3].uw[0];
            r[3] = {};
            goto L19a700;
            for (;;)
            {
            L19a664:
                r[10].ud[0] = sx(((r[3].uw[0] << 3) - r[3].uw[0]) << 2);
                r[9].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
                r[8].ud[0] = sx(DC_MEMBER(AtlaPartsData, pieces[0].tipId, call.ram, r[9].uw[0] + 0x14));
                r[11].ud[0] = sx(r[3].uw[0] << 5);
                r[7].ud[0] = sx(r[11].uw[0] + (r[5].uw[0] + r[18].uw[0]));
                DC_MEMBER(EditPartsInfo, records[0].pieces[0].tipId, call.ram, r[7].uw[0] + 0x88) = r[8].uw[0];
                r[6].ud[0] = sx(DC_MEMBER(AtlaPartsData, pieces[0].word04, call.ram, r[9].uw[0] + 0x18));
                DC_MEMBER(EditPartsInfo, records[0].pieces[0].word04, call.ram, r[7].uw[0] + 0x8c) = r[6].uw[0];
                DC_MEMBER(EditPartsInfo, records[0].pieces[0].got, call.ram, r[7].uw[0] + 0x90) = 0;
                r[8].ud[0] = sx(r[7].uw[0] + 0x94);
                DC_ELEMENT(EditPartPiece, names, call.ram, r[7].uw[0] + 0x94) = 0;
                r[7] = {};
                goto L19a6dc;
                for (;;)
                {
                L19a6a8:
                    r[9].ud[0] = sx(r[7].uw[0] << 2);
                    r[12].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
                    DC_ELEMENT(EditPartPiece, names, call.ram, r[12].uw[0]) = 0;
                    r[6].ud[0] = sx(r[9].uw[0] + (r[10].uw[0] + r[4].uw[0]));
                    r[9].ud[0] = sx(DC_MEMBER(AtlaPartsData, pieces[0].names[0], call.ram, r[6].uw[0] + 0x1c));
                    if (r[9].ud[0] != 0)
                    {
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[9].uw[0])));
                        if (r[6].ud[0] != 0)
                        {
                            DC_ELEMENT(EditPartPiece, names, call.ram, r[12].uw[0]) = r[9].uw[0];
                        }
                    }
                    r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                L19a6dc:
                    r[6].ud[0] = sd(r[7].ud[0]) < 4 ? 1 : 0;
                    if (r[6].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x19a6a8))
                        return;
                }
                r[7].ud[0] = sx(DC_MEMBER(AtlaPartsData, pieces[0].person, call.ram, (r[10].uw[0] + r[4].uw[0]) + 0x2c));
                r[6].ud[0] = sx(r[11].uw[0] + (r[5].uw[0] + r[18].uw[0]));
                DC_MEMBER(EditPartsInfo, records[0].pieces[0].person, call.ram, r[6].uw[0] + 0xa4) = r[7].uw[0];
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L19a700:
                r[6].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                if (r[6].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x19a664))
                    return;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L19a710:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19a5e4))
                return;
        }
        call.close(0x100, saves);
    }
    DC_RESUMES(0x19a570, 0x19a5a0, 0x19a5ac, 0x19a614, 0x19a6a8, 0x19a664, 0x19a5e4);

    // void CEditPartsInfo::Load(int, CSaveData *, int): a village's info loaded from the save data.
    DC_ROUTINE(0x19a3f0, "Load__14CEditPartsInfoFiP9CSaveDatai", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a444: goto L19a444;
        case 0x19a454: goto L19a454;
        case 0x19a490: goto L19a490;
        case 0x19a504: goto L19a504;
        case 0x19a47c: goto L19a47c;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        if (sd(r[20].ud[0]) < 0)
            goto L19a434;
        r[3].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L19a434:
        }
        else
        {
            if (call.callGuest(8, 0x19a570, 0x19a444)) // CEditPartsInfo::Initialize
                return;
        L19a444:
            r[4] = r[19];
            r[5] = r[20];
            if (call.callGuest(8, 0x157fb0, 0x19a454)) // CSaveData::GetGrdData
                return;
        L19a454:
            r[17] = r[2];
            if (r[17].ud[0] != 0)
            {
                if (r[18].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(SaveGround, goalCount, call.ram, r[17].uw[0]));
                    DC_FIELD(EditPartsInfo, goalCount, call.ram, r[21].uw[0]) = r[3].uw[0];
                }
                r[16] = {};
                goto L19a534;
                for (;;)
                {
                L19a47c:
                    r[4] = r[19];
                    r[5] = r[20];
                    r[6] = r[16];
                    if (call.callGuest(8, 0x157ff0, 0x19a490)) // CSaveData::GetEditPartsInfo
                        return;
                L19a490:
                    if (r[2].ud[0] != 0)
                    {
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, inUse, call.ram, r[2].uw[0])));
                        r[7].ud[0] = sx(((((r[16].uw[0] << 3) - r[16].uw[0]) << 2) + r[16].uw[0]) << 3);
                        r[4].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                        DC_MEMBER(EditPartRecord, inUse, call.ram, r[4].uw[0] + 0x6c) = r[5].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(SavePartInfo, flags, call.ram, r[2].uw[0]));
                        DC_MEMBER(EditPartRecord, flags, call.ram, r[4].uw[0] + 0x68) = r[3].uw[0];
                        if (r[18].ud[0] != 0)
                        {
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, placedCount, call.ram, r[2].uw[0])));
                            DC_MEMBER(EditPartRecord, placedCount, call.ram, r[4].uw[0] + 0x70) = r[3].uw[0];
                            r[5].ud[0] = sx(r[16].uw[0] << 2);
                            r[4].ud[0] = sx(DC_ELEMENT(SaveGround, requests, call.ram, (r[5].uw[0] + r[17].uw[0]) + 0x4));
                            r[3].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                            DC_ELEMENT(EditPartsInfo, requests, call.ram, r[3].uw[0] + 0x4) = r[4].uw[0];
                        }
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, totalCount, call.ram, r[2].uw[0])));
                        if (sd(r[4].ud[0]) > 0)
                        {
                            r[3].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                            DC_MEMBER(EditPartRecord, totalCount, call.ram, r[3].uw[0] + 0x7c) = r[4].uw[0];
                        }
                        r[6] = {};
                        goto L19a524;
                        for (;;)
                        {
                        L19a504:
                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(SavePartInfo, piecesGot, call.ram, ((r[6].uw[0] << 1) + r[2].uw[0]) + 0xa)));
                            r[4].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                            r[3].ud[0] = sx((r[6].uw[0] << 5) + r[4].uw[0]);
                            DC_MEMBER(EditPartPiece, got, call.ram, r[3].uw[0] + 0x90) = r[5].uw[0];
                            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                        L19a524:
                            r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x19a504))
                                return;
                        }
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L19a534:
                    r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x19a47c))
                        return;
                }
            }
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x19a3f0, 0x19a444, 0x19a454, 0x19a490, 0x19a504, 0x19a47c);

    // void CEditPartsInfo::Save(int, CSaveData *): a village's info saved to the save data.
    DC_ROUTINE(0x19a2c0, "Save__14CEditPartsInfoFiP9CSaveData", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19a2f4: goto L19a2f4;
        case 0x19a33c: goto L19a33c;
        case 0x19a388: goto L19a388;
        case 0x19a314: goto L19a314;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[4] = r[18];
        if (call.callGuest(8, 0x157fb0, 0x19a2f4)) // CSaveData::GetGrdData
            return;
    L19a2f4:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(EditPartsInfo, goalCount, call.ram, r[20].uw[0]));
            DC_FIELD(SaveGround, goalCount, call.ram, r[17].uw[0]) = r[3].uw[0];
            r[16] = {};
            goto L19a3b8;
            for (;;)
            {
            L19a314:
                r[4].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = sx(DC_ELEMENT(EditPartsInfo, requests, call.ram, (r[4].uw[0] + r[20].uw[0]) + 0x4));
                r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                DC_ELEMENT(SaveGround, requests, call.ram, r[2].uw[0] + 0x4) = r[3].uw[0];
                r[4] = r[18];
                r[5] = r[19];
                r[6] = r[16];
                if (call.callGuest(8, 0x157ff0, 0x19a33c)) // CSaveData::GetEditPartsInfo
                    return;
            L19a33c:
                if (r[2].ud[0] != 0)
                {
                    r[6].ud[0] = sx(((((r[16].uw[0] << 3) - r[16].uw[0]) << 2) + r[16].uw[0]) << 3);
                    r[4].ud[0] = sx(r[6].uw[0] + r[20].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(EditPartRecord, inUse, call.ram, r[4].uw[0] + 0x6c))));
                    DC_FIELD(SavePartInfo, inUse, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    r[3].ud[0] = sx(DC_MEMBER(EditPartRecord, flags, call.ram, r[4].uw[0] + 0x68));
                    DC_FIELD(SavePartInfo, flags, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(EditPartRecord, placedCount, call.ram, r[4].uw[0] + 0x70))));
                    DC_FIELD(SavePartInfo, placedCount, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(EditPartRecord, totalCount, call.ram, r[4].uw[0] + 0x7c))));
                    DC_FIELD(SavePartInfo, totalCount, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    r[5] = {};
                    goto L19a3a8;
                    for (;;)
                    {
                    L19a388:
                        r[3].ud[0] = sx((r[5].uw[0] << 5) + (r[6].uw[0] + r[20].uw[0]));
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x90)));
                        r[3].ud[0] = sx((r[5].uw[0] << 1) + r[2].uw[0]);
                        DC_ELEMENT(SavePartInfo, piecesGot, call.ram, r[3].uw[0] + 0xa) = static_cast<uint16_t>(r[4].uw[0]);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L19a3a8:
                        r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x19a388))
                            return;
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L19a3b8:
                r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x19a314))
                    return;
            }
        }
        call.close(0x60, saves);
    }
    DC_RESUMES(0x19a2c0, 0x19a2f4, 0x19a33c, 0x19a388, 0x19a314);

    namespace
    {
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CEditGround::NornRequest(CMapParts *(*)[64]): the parts' requests checked against their places (an int
    // flag).
    DC_ROUTINE(0x1a69c0, "NornRequest__11CEditGroundFPA64_P9CMapParts", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6a0c: goto L1a6a0c;
        case 0x1a6a68: goto L1a6a68;
        case 0x1a6ac4: goto L1a6ac4;
        case 0x1a6b14: goto L1a6b14;
        case 0x1a6b2c: goto L1a6b2c;
        case 0x1a6b7c: goto L1a6b7c;
        case 0x1a6b94: goto L1a6b94;
        case 0x1a6be8: goto L1a6be8;
        case 0x1a6c00: goto L1a6c00;
        case 0x1a6c18: goto L1a6c18;
        case 0x1a6c6c: goto L1a6c6c;
        case 0x1a6c84: goto L1a6c84;
        case 0x1a6cd4: goto L1a6cd4;
        case 0x1a6cec: goto L1a6cec;
        case 0x1a6cfc: goto L1a6cfc;
        default: break;
        }
        call.open(0x4a0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = 8;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
        DC_FIELD(EditPartsInfo, goalCount, call.ram, r[3].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x19a8b0, 0x1a6a0c)) // CMapParts::GetRotY
                    return;
            L1a6a0c:
                r[4].ud[0] = 1;
                if (r[2].ud[0] == r[4].ud[0])
                {
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[0], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x480) = 0xau;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x484) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x488) = 4u;
                r[2].ud[0] = 5;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x48c) = r[2].uw[0];
                r[4] = r[17];
                r[5].ud[0] = 1;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x480);
                if (call.callGuest(8, 0x1a61e0, 0x1a6a68)) // CEditGround::CheckPartsRect
                    return;
            L1a6a68:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[1], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
            if (r[3].ud[0] != 0)
            {
                r[5].ud[0] = 2;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x490) = r[5].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x494) = 8u;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x498) = 9u;
                r[2].ud[0] = 4;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x49c) = r[2].uw[0];
                r[4] = r[17];
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x490);
                if (call.callGuest(8, 0x1a61e0, 0x1a6ac4)) // CEditGround::CheckPartsRect
                    return;
            L1a6ac4:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[2], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x38) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x34) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x30) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xc00));
                r[7].ud[0] = 2;
                if (call.callGuest(8, 0x1a62c0, 0x1a6b14)) // CEditGround::GetRectParts
                    return;
            L1a6b14:
                r[4] = r[17];
                r[5].ud[0] = 3;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1a61e0, 0x1a6b2c)) // CEditGround::CheckPartsRect
                    return;
            L1a6b2c:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[3], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x400));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
                r[7].ud[0] = 4;
                if (call.callGuest(8, 0x1a62c0, 0x1a6b7c)) // CEditGround::GetRectParts
                    return;
            L1a6b7c:
                r[4] = r[17];
                r[5].ud[0] = 4;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1a61e0, 0x1a6b94)) // CEditGround::CheckPartsRect
                    return;
            L1a6b94:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[4], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x500));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x50);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                r[7].ud[0] = 2;
                r[8].ud[0] = 4;
                if (call.callGuest(8, 0x1a6750, 0x1a6be8)) // CEditGround::GetRectDirParts
                    return;
            L1a6be8:
                r[4] = r[17];
                r[5].ud[0] = 5;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x1a61e0, 0x1a6c00)) // CEditGround::CheckPartsRect
                    return;
            L1a6c00:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    r[5] = {};
                    if (call.callGuest(8, 0x158320, 0x1a6c18)) // CSaveData::GetGameIntFlag
                        return;
                L1a6c18:
                    r[3].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[5], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                r[7].ud[0] = 4;
                if (call.callGuest(8, 0x1a62c0, 0x1a6c6c)) // CEditGround::GetRectParts
                    return;
            L1a6c6c:
                r[4] = r[17];
                r[5].ud[0] = 6;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x1a61e0, 0x1a6c84)) // CEditGround::CheckPartsRect
                    return;
            L1a6c84:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[6], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x47c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x478) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x474) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x470) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x470);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
                r[7].ud[0] = 4;
                if (call.callGuest(8, 0x1a62c0, 0x1a6cd4)) // CEditGround::GetRectParts
                    return;
            L1a6cd4:
                r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x470);
                r[6].ud[0] = sx(call.sp() + 0x70);
                r[7].ud[0] = 0x100;
                if (call.callGuest(8, 0x16fb50, 0x1a6cec)) // CEditArea::GetPartsRect
                    return;
            L1a6cec:
                r[5] = {};
                r[6] = {};
                goto L1a6d60;
                for (;;)
                {
                L1a6cfc:
                    r[4].ud[0] = sx(DC_ELEMENT(NornRequestFrame, parts, call.ram, ((r[6].uw[0] << 2) + call.sp()) + 0x70));
                    r[4].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
                    r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsNo, call.ram, ((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[17].uw[0]) + 0x120));
                    r[1].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[7], call.ram, r[3].uw[0]) = r[4].uw[0];
                        goto L1a6d6c;
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1a6d60:
                    r[3].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1a6cfc))
                        return;
                }
            }
        }
    L1a6d6c:
        call.close(0x4a0, saves);
    }
    DC_RESUMES(0x1a69c0, 0x1a6a0c, 0x1a6a68, 0x1a6ac4, 0x1a6b14, 0x1a6b2c, 0x1a6b7c, 0x1a6b94, 0x1a6be8, 0x1a6c00,
               0x1a6c18, 0x1a6c6c, 0x1a6c84, 0x1a6cd4, 0x1a6cec, 0x1a6cfc);

    // int LoadPTS(CMapParts *, unsigned *, ...): a map's parts loaded: their objects, frames, effects, timers and event
    // points; the map flags.
    DC_ROUTINE(0x1828b0,
               "LoadPTS__FP9CMapPartsPUiP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFO"
               "P17EDIT_OBJECT_TIMERP14ED_EVENT_POINTP9CMapParts",
               calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x182920: goto L182920;
        case 0x182938: goto L182938;
        case 0x182950: goto L182950;
        case 0x1829a4: goto L1829a4;
        case 0x1829e8: goto L1829e8;
        case 0x182a00: goto L182a00;
        case 0x182b28: goto L182b28;
        case 0x182b34: goto L182b34;
        case 0x182b5c: goto L182b5c;
        case 0x182b94: goto L182b94;
        case 0x182bd4: goto L182bd4;
        case 0x182bec: goto L182bec;
        case 0x182c20: goto L182c20;
        case 0x182c2c: goto L182c2c;
        case 0x182c48: goto L182c48;
        case 0x182c68: goto L182c68;
        case 0x182c94: goto L182c94;
        case 0x182cac: goto L182cac;
        case 0x182cd0: goto L182cd0;
        case 0x182cf0: goto L182cf0;
        case 0x182d04: goto L182d04;
        case 0x182d40: goto L182d40;
        case 0x182d10: goto L182d10;
        case 0x182d70: goto L182d70;
        case 0x182dbc: goto L182dbc;
        case 0x182ddc: goto L182ddc;
        case 0x182e00: goto L182e00;
        case 0x182e18: goto L182e18;
        case 0x182e58: goto L182e58;
        case 0x182ee8: goto L182ee8;
        case 0x182ef4: goto L182ef4;
        case 0x182f04: goto L182f04;
        case 0x182da0: goto L182da0;
        case 0x182fac: goto L182fac;
        case 0x182fcc: goto L182fcc;
        default: break;
        }
        call.open(0x160, saves);
        r[21] = r[4];
        r[20] = r[6];
        r[23] = r[7];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac) = r[8].uw[0];
        DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8) = r[9].uw[0];
        r[30] = r[10];
        r[22] = r[11];
        r[17] = r[5];
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[16].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, size, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) + 0x1);
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331b0;
        if (call.callGuest(8, 0x1278a0, 0x182920)) // CDataAlloc2_1_::Alloc
            return;
    L182920:
        r[19] = r[2];
        r[6].ud[0] = sx(DC_FIELD(PtsInfo, size, call.ram, r[16].uw[0]));
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1033b0, 0x182938)) // memcpy
            return;
    L182938:
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, table3C, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        DC_FIELD(PtsInfo, table3C, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[18] = {};
        goto L18297c;
        for (;;)
        {
        L182950:
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x58);
            r[2].ud[0] = sx(DC_MEMBER(PtsInfo, tables[0], call.ram, r[2].uw[0] + 0x58));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, (r[3].uw[0] + r[16].uw[0]) + 0x58));
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                DC_MEMBER(PtsInfo, tables[0], call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L18297c:
            r[2].ud[0] = sd(r[18].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182950))
                return;
        }
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
        r[18] = {};
        goto L1829ac;
        for (;;)
        {
        L1829a4:
            r[3].ud[0] = sx(r[3].uw[0] + 0xc0);
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1829ac:
            r[4].ud[0] = sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[19].uw[0]));
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1829a4))
                return;
        }
        DC_FIELD(CMapParts, word10C, call.ram, r[21].uw[0]) = r[4].uw[0];
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
        DC_FIELD(CMapParts, word110, call.ram, r[21].uw[0]) = r[2].uw[0];
        if (r[22].ud[0] != 0)
        {
            r[4] = r[21];
            r[5] = r[22];
            r[2].ud[0] = 0x1d40000;
            r[6].ud[0] = 0x1d3a050;
            if (call.callGuest(8, 0x1837a0, 0x1829e8)) // CopyCMapParts
                return;
        L1829e8:
        }
        else
        {
            r[2].ud[0] = 0x270000;
            r[5].ud[0] = 0x2698f0;
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[3].ud[0] = 2;
            for (;;)
            {
            L182a00:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x182a00))
                    return;
            }
            f[2] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0]) = f[2];
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[0], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[0], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[0], call.ram, call.sp() + 0xb0) = r[2].uw[0];
            }
            else
            {
                r[2] = r[19];
                goto L182fd0;
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[1], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[1], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[1], call.ram, call.sp() + 0xb4) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[2], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[2], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[2], call.ram, call.sp() + 0xb8) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[3], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[3], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[3], call.ram, call.sp() + 0xbc) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, extraASize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, extraAOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, extraA, call.ram, call.sp() + 0xc0) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, collisionSize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, collisionOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, collision, call.ram, call.sp() + 0xc4) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, extraBSize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, extraBOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, extraB, call.ram, call.sp() + 0xc8) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, subSize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, subOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, sub, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, collision2Size, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, collision2Offset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, collision2, call.ram, call.sp() + 0xd0) = r[2].uw[0];
            }
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[4] = r[21];
            r[2].ud[0] = 0x1d40000;
            r[6].ud[0] = 0x1d3a050;
            if (call.callGuest(8, 0x19b790, 0x182b28)) // LoadMapObject
                return;
        }
    L182b28:
        r[3] = {};
        goto L182b44;
        for (;;)
        {
        L182b34:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
            DC_ELEMENT(LoadPTSPartsFrame, frames, call.ram, r[2].uw[0] + 0xe0) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L182b44:
            r[2].ud[0] = sd(r[3].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182b34))
                return;
        }
        r[3] = {};
        goto L182b74;
        for (;;)
        {
        L182b5c:
            r[5].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(DC_ELEMENT(CMapParts, frames, call.ram, (r[5].uw[0] + r[21].uw[0]) + 0xb0));
            r[2].ud[0] = sx(r[5].uw[0] + call.sp());
            DC_ELEMENT(LoadPTSPartsFrame, frames, call.ram, r[2].uw[0] + 0xe0) = r[4].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L182b74:
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182b5c))
                return;
        }
        r[2].ud[0] = sx(DC_FIELD(CMapParts, extraModelA, call.ram, r[21].uw[0]));
        DC_MEMBER(LoadPTSPartsFrame, extraModelA, call.ram, call.sp() + 0xf0) = r[2].uw[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x1574f0, 0x182b94)) // CMapObject::GetCollisionFrame
            return;
    L182b94:
        DC_MEMBER(LoadPTSPartsFrame, collisionFrame, call.ram, call.sp() + 0xf4) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CMapParts, extraModelB, call.ram, r[21].uw[0]));
        DC_MEMBER(LoadPTSPartsFrame, extraModelB, call.ram, call.sp() + 0xf8) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[21].uw[0]));
        DC_MEMBER(LoadPTSPartsFrame, subFrame, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[21].uw[0]);
            f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[21].uw[0]);
            f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x127e80, 0x182bd4)) // CFrame::SetPosition
                return;
        L182bd4:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[21].uw[0]);
            f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[21].uw[0]);
            f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x128dc0, 0x182bec)) // CFrame::SetRotation
                return;
        L182bec:
            r[2].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
        }
        DC_MEMBER(LoadPTSPartsFrame, collisionFrame2, call.ram, call.sp() + 0x100) = r[2].uw[0];
        r[4].ud[0] = sx(DC_MEMBER(LoadPTSPartsFrame, frames[0], call.ram, call.sp() + 0xe0));
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x128790, 0x182c20)) // C::GetBoundBox
                return;
        L182c20:
            r[4] = r[21];
            if (call.callGuest(8, 0x1574f0, 0x182c2c)) // CMapObject::GetCollisionFrame
                return;
        L182c2c:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x130);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x128790, 0x182c48)) // C::GetBoundBox
                    return;
            L182c48:
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[6] = r[4];
                r[7] = r[5];
                r[8].ud[0] = sx(call.sp() + 0x130);
                r[9].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1230c0, 0x182c68)) // VectorMaxMin
                    return;
            }
        L182c68:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
            }
            else
            {
                f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[21].uw[0]);
                f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[21].uw[0]);
                f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x127e80, 0x182c94)) // CFrame::SetPosition
                    return;
            L182c94:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
                f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[21].uw[0]);
                f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[21].uw[0]);
                f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x182cac)) // CFrame::SetRotation
                    return;
            L182cac:
                r[2].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            }
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x130);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x128790, 0x182cd0)) // C::GetBoundBox
                    return;
            L182cd0:
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[6] = r[4];
                r[7] = r[5];
                r[8].ud[0] = sx(call.sp() + 0x130);
                r[9].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1230c0, 0x182cf0)) // VectorMaxMin
                    return;
            }
        L182cf0:
            r[4].ud[0] = sx(r[21].uw[0] + 0x130);
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x1033b0, 0x182d04)) // memcpy
                return;
        L182d04:
            r[17] = {};
            goto L182d44;
            for (;;)
            {
            L182d10:
                r[2].ud[0] = sx((r[17].uw[0] << 1) + r[20].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(MapPartsInfo, objAnimes, call.ram, r[2].uw[0] + 0x268)));
                if (sd(r[3].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                    r[5].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x165dd0, 0x182d40)) // InitObjAnime
                        return;
                }
            L182d40:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L182d44:
                r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x182d10))
                    return;
            }
            r[6].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
            r[4] = r[21];
            r[5].ud[0] = sx(r[20].uw[0] + 0x2c8);
            r[7].ud[0] = sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[19].uw[0]));
            r[8] = r[30];
            r[9].ud[0] = 0x100;
            if (call.callGuest(8, 0x183d50, 0x182d70)) // EdInitEventPoint
                return;
        L182d70:
            r[4].ud[0] = sx(world().editMapList);
            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
            r[3].ud[0] = sx(DC_MEMBER(EditMapInfo, eventPointCount, call.ram, r[1].uw[0] - 0x5db0));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
            DC_MEMBER(EditMapInfo, eventPointCount, call.ram, r[1].uw[0] - 0x5db0) = r[2].uw[0];
            r[17].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
            r[18] = {};
            goto L182f5c;
            for (;;)
            {
            L182da0:
                r[6].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
                if (sd(r[6].ud[0]) > 0)
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    r[5].ud[0] = sx(world().mapNo);
                    if (call.callGuest(8, 0x158500, 0x182dbc)) // CSaveData::GetMapInitFlag
                        return;
                L182dbc:
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().saveDataPtr);
                        r[5].ud[0] = sx(world().mapNo);
                        r[6].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
                        r[7].ud[0] = 1;
                        if (call.callGuest(8, 0x1585a0, 0x182ddc)) // CSaveData::SetMapInitFlag
                            return;
                    L182ddc:
                        r[2].ud[0] = 0 < static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(EditPartFunction, startState, call.ram, r[17].uw[0]))) ? 1 : 0;
                        r[2].ud[0] = r[2].ud[0] ^ 0x1;
                        r[7].ud[0] = r[2].ud[0] & 0xff;
                        r[4].ud[0] = sx(world().saveDataPtr);
                        r[5].ud[0] = sx(world().mapNo);
                        r[6].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x158440, 0x182e00)) // CSaveData::SetMapFlag
                            return;
                    }
                }
            L182e00:
                r[4] = r[21];
                r[5] = r[17];
                r[6].ud[0] = sx(DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac));
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x172ac0, 0x182e18)) // EnterPartsEffect
                    return;
            L182e18:
                r[2].ud[0] = sx(world().editMapList);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                r[3].ud[0] = sx(DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0));
                r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                    r[7].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5].ud[0] = 9;
                    r[6] = r[17];
                    if (call.callGuest(8, 0x166010, 0x182e58)) // InitObjAnime
                        return;
                L182e58:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(world().editMapList);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0) = r[2].uw[0];
                    }
                }
                r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[17].uw[0]));
                r[2].ud[0] = 9;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(world().editMapList);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    r[3].ud[0] = sx(DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4));
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4) = r[3].uw[0] + 0x1;
                    r[3].ud[0] = sx(r[3].uw[0] << 5);
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8));
                    r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = sx(world().editMapList + 0x20000u);
                    r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4));
                    r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L182f54;
                    r[5].ud[0] = sx(r[17].uw[0] + 0x30);
                    r[4] = r[20];
                    if (call.callGuest(8, 0x105568, 0x182ee8)) // strcpy
                        return;
                L182ee8:
                    f[12] = DC_FIELD(EditPartFunction, hourFrom, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1740f0, 0x182ef4)) // ConvertTime
                        return;
                L182ef4:
                    word(call, r[20].uw[0] + 0x18) = f[0];
                    f[12] = DC_FIELD(EditPartFunction, hourTo, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1740f0, 0x182f04)) // ConvertTime
                        return;
                L182f04:
                    word(call, r[20].uw[0] + 0x1c) = f[0];
                    word(call, r[20].uw[0] + 0x10) = r[21].uw[0];
                }
                r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[17].uw[0]));
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(world().editGround);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, peoplePointCount, call.ram, r[1].uw[0] + 0x958));
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    DC_MEMBER(CEditGround, peoplePointCount, call.ram, r[1].uw[0] + 0x958) = r[3].uw[0] + 0x1;
                    r[2].ud[0] = sx((r[3].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    DC_MEMBER(CEditGround, peoplePoints[0], call.ram, r[1].uw[0] + 0x758) = r[17].uw[0];
                    DC_FIELD(EditPartFunction, frame, call.ram, r[17].uw[0]) = r[21].uw[0];
                }
            L182f54:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                r[17].ud[0] = sx(r[17].uw[0] + 0xc0);
            L182f5c:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[19].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x182da0))
                    return;
            }
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269920;
            r[5].ud[0] = sx(call.sp() + 0x150);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            f[0] = DC_FIELD(PtsInfo, positionX, call.ram, r[16].uw[0]);
            DC_MEMBER(LoadPTSPartsFrame, position.x, call.ram, call.sp() + 0x150) = f[0];
            f[0] = DC_FIELD(PtsInfo, positionY, call.ram, r[16].uw[0]);
            DC_MEMBER(LoadPTSPartsFrame, position.y, call.ram, call.sp() + 0x154) = f[0];
            f[0] = DC_FIELD(PtsInfo, positionZ, call.ram, r[16].uw[0]);
            DC_MEMBER(LoadPTSPartsFrame, position.z, call.ram, call.sp() + 0x158) = f[0];
            r[4] = r[21];
            r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[21].uw[0]));
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x182fac))
                return;
        L182fac:
            r[4] = r[21];
            f[12] = DC_FIELD(PtsInfo, rotationX, call.ram, r[16].uw[0]);
            f[13] = DC_FIELD(PtsInfo, rotationY, call.ram, r[16].uw[0]);
            f[14] = DC_FIELD(PtsInfo, rotationZ, call.ram, r[16].uw[0]);
            r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[21].uw[0]));
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationXyz, call.ram, r[25].uw[0] + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x182fcc))
                return;
        L182fcc:
            r[2] = r[19];
        }
    L182fd0:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x1828b0, 0x182920, 0x182938, 0x182950, 0x1829a4, 0x1829e8, 0x182a00, 0x182b28, 0x182b34, 0x182b5c,
               0x182b94, 0x182bd4, 0x182bec, 0x182c20, 0x182c2c, 0x182c48, 0x182c68, 0x182c94, 0x182cac, 0x182cd0,
               0x182cf0, 0x182d04, 0x182d40, 0x182d10, 0x182d70, 0x182dbc, 0x182ddc, 0x182e00, 0x182e18, 0x182e58,
               0x182ee8, 0x182ef4, 0x182f04, 0x182da0, 0x182fac, 0x182fcc);

    // LoadPTS(CMapParts *, MAP_PARTS_INFO *, OBJ_ANIME_SEQ *, EDIT_EFFECT_INFO *, EDIT_OBJECT_TIMER *, ED_EVENT_POINT
    // *): it calls LoadMapObject, CFrame::GetBoundBox, CMapObject::GetCollisionFrame, VectorMaxMin,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_ROUTINE(0x183010,
               "LoadPTS__FP9CMapPartsP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_E"
               "VENT_POINT", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x183048: goto L183048;
        case 0x18307c: goto L18307c;
        case 0x183088: goto L183088;
        case 0x1830c8: goto L1830c8;
        case 0x1830d4: goto L1830d4;
        case 0x1830f0: goto L1830f0;
        case 0x183110: goto L183110;
        case 0x18313c: goto L18313c;
        case 0x183154: goto L183154;
        case 0x183174: goto L183174;
        case 0x183194: goto L183194;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        if (r[5].ud[0] == 0)
            goto L183034;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(MapPartsInfo, names[0].first, call.ram, r[5].uw[0])));
        if (r[3].ud[0] == 0)
        {
        L183034:
        }
        else
        {
            r[4] = {};
            goto L183060;
            for (;;)
            {
            L183048:
                r[3].ud[0] = sx(r[5].uw[0] + (r[4].uw[0] << 6));
                r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                DC_ELEMENT(LoadPTSInfoFrame, names, call.ram, r[2].uw[0] + 0x20) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L183060:
                r[2].ud[0] = sd(r[4].ud[0]) < 9 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x183048))
                    return;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x1831c0, 0x18307c)) // LoadMapObject
                return;
        L18307c:
            r[4] = {};
            goto L1830a0;
            for (;;)
            {
            L183088:
                r[6].ud[0] = sx(r[4].uw[0] << 2);
                r[5].ud[0] = sx(DC_ELEMENT(CMapParts, frames, call.ram, (r[6].uw[0] + r[16].uw[0]) + 0xb0));
                r[3].ud[0] = sx(r[6].uw[0] + call.sp());
                DC_ELEMENT(LoadPTSInfoFrame, frames, call.ram, r[3].uw[0] + 0x50) = r[5].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1830a0:
                r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x183088))
                    return;
            }
            r[4].ud[0] = sx(DC_MEMBER(LoadPTSInfoFrame, frames[0], call.ram, call.sp() + 0x50));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x128790, 0x1830c8)) // C::GetBoundBox
                    return;
            L1830c8:
                r[4] = r[16];
                if (call.callGuest(8, 0x1574f0, 0x1830d4)) // CMapObject::GetCollisionFrame
                    return;
            L1830d4:
                r[4] = r[2];
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x128790, 0x1830f0)) // C::GetBoundBox
                        return;
                L1830f0:
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[6] = r[4];
                    r[7] = r[5];
                    r[8].ud[0] = sx(call.sp() + 0x80);
                    r[9].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1230c0, 0x183110)) // VectorMaxMin
                        return;
                }
            L183110:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[16].uw[0]));
                if (r[4].ud[0] == 0)
                {
                    r[4] = {};
                }
                else
                {
                    f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[16].uw[0]);
                    f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[16].uw[0]);
                    f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[16].uw[0]);
                    if (call.callGuest(8, 0x127e80, 0x18313c)) // CFrame::SetPosition
                        return;
                L18313c:
                    r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[16].uw[0]));
                    f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[16].uw[0]);
                    f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[16].uw[0]);
                    f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[16].uw[0]);
                    if (call.callGuest(8, 0x128dc0, 0x183154)) // CFrame::SetRotation
                        return;
                L183154:
                    r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[16].uw[0]));
                }
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x128790, 0x183174)) // C::GetBoundBox
                        return;
                L183174:
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[6] = r[4];
                    r[7] = r[5];
                    r[8].ud[0] = sx(call.sp() + 0x80);
                    r[9].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1230c0, 0x183194)) // VectorMaxMin
                        return;
                }
            L183194:
                r[3].ud[0] = sx(call.sp() + 0x60);
                lq(call.ram, r[3].uw[0], &r[4]);
                lq(call.ram, (r[3].uw[0] + 0x10), &r[3]);
                sq(call.ram, (r[16].uw[0] + 0x130), &r[4]);
                sq(call.ram, (r[16].uw[0] + 0x140), &r[3]);
            }
        }
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x183010, 0x183048, 0x18307c, 0x183088, 0x1830c8, 0x1830d4, 0x1830f0, 0x183110, 0x18313c, 0x183154,
               0x183174, 0x183194);

    // EdSePlay(ED_SOUND_ID, int): it calls SndSePlay.
    DC_ROUTINE(0x18a110, "EdSePlay__F11ED_SOUND_IDi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18a140: goto L18a140;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[4].ud[0]) < 0)
            goto L18a12c;
        r[3].ud[0] = sd(r[4].ud[0]) < 15 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L18a12c:
        }
        else
        {
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x18a140)) // SndSePlay
                return;
        }
    L18a140:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18a110, 0x18a140);

    // InitSprite(ED_SPRITE *): it calls memset.
    DC_ROUTINE(0x18a190, "InitSprite__FP9ED_SPRITE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18a1b8: goto L18a1b8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] != 0)
        {
            r[5] = {};
            r[6].ud[0] = 0x88;
            if (call.callGuest(8, 0x103568, 0x18a1b8)) // memset
                return;
        L18a1b8:
            r[3].ud[0] = 0x80;
            DC_FIELD(EdSprite, alpha, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(EdSprite, blue, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(EdSprite, green, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(EdSprite, red, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(EdSprite, height, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(EdSprite, width, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18a190, 0x18a1b8);

    // GetObjAnime(int): a leaf (no calls).
    DC_ROUTINE(0x18a1f0, "GetObjAnime__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18a210;
        }
        r[2] = {};
        goto L18a228;
    L18a210:
        r[3].ud[0] = sx(((r[4].uw[0] << 3) + r[4].uw[0]) << 4);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3e5a0u + r[3].uw[0]);
    L18a228:
        return;
    }

    // EdInitHashigo(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector, fptosi.
    DC_ROUTINE(0x16d720, "EdInitHashigo__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16d758: goto L16d758;
        case 0x16d768: goto L16d768;
        case 0x16d784: goto L16d784;
        case 0x16d794: goto L16d794;
        case 0x16d7ac: goto L16d7ac;
        case 0x16d7bc: goto L16d7bc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[17] = r[5];
        r[3].ud[0] = sx(DC_FIELD(EdEventParam, kind, call.ram, r[5].uw[0]));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(r[16].uw[0] + 0x3d0);
            r[5].ud[0] = sx(r[17].uw[0] + 0x10);
            if (call.callGuest(8, 0x121830, 0x16d758)) // sceVu0CopyVector
                return;
        L16d758:
            r[4].ud[0] = sx(r[16].uw[0] + 0x3c0);
            r[5].ud[0] = sx(r[17].uw[0] + 0x20);
            if (call.callGuest(8, 0x121830, 0x16d768)) // sceVu0CopyVector
                return;
        L16d768:
            DC_FIELD(EdEventInfo, iArgs[0], call.ram, r[16].uw[0]) = 0;
        }
        else
        {
            r[4].ud[0] = sx(r[16].uw[0] + 0x3c0);
            r[5].ud[0] = sx(r[17].uw[0] + 0x10);
            if (call.callGuest(8, 0x121830, 0x16d784)) // sceVu0CopyVector
                return;
        L16d784:
            r[4].ud[0] = sx(r[16].uw[0] + 0x3d0);
            r[5].ud[0] = sx(r[17].uw[0] + 0x20);
            if (call.callGuest(8, 0x121830, 0x16d794)) // sceVu0CopyVector
                return;
        L16d794:
            r[2].ud[0] = 1;
            DC_FIELD(EdEventInfo, iArgs[0], call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0x3e0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x30);
        if (call.callGuest(8, 0x121830, 0x16d7ac)) // sceVu0CopyVector
            return;
    L16d7ac:
        r[2].ud[0] = sx(DC_FIELD(EdEventParam, point, call.ram, r[17].uw[0]));
        f[12] = DC_FIELD(EdEventPoint, size.w, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x16d7bc)) // fptosi
            return;
    L16d7bc:
        DC_FIELD(EdEventInfo, fArgs[0], call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(EdEventInfo, iArgs[1], call.ram, r[16].uw[0]) = DC_FIELD(EdEventPoint, side, call.ram, DC_FIELD(EdEventParam, point, call.ram, r[17].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(EdEventPoint, value20, call.ram, DC_FIELD(EdEventParam, point, call.ram, r[17].uw[0])));
        DC_FIELD(EdEventInfo, iArgs[2], call.ram, r[16].uw[0]) = r[3].uw[0];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16d720, 0x16d758, 0x16d768, 0x16d784, 0x16d794, 0x16d7ac, 0x16d7bc);

    // EdInitGotoInterior(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x16d7f0, "EdInitGotoInterior__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16d818: goto L16d818;
        case 0x16d828: goto L16d828;
        case 0x16d838: goto L16d838;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(r[17].uw[0] + 0x3c0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x16d818)) // sceVu0CopyVector
            return;
    L16d818:
        r[4].ud[0] = sx(r[17].uw[0] + 0x3d0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x30);
        if (call.callGuest(8, 0x121830, 0x16d828)) // sceVu0CopyVector
            return;
    L16d828:
        r[4].ud[0] = sx(r[17].uw[0] + 0x3e0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x16d838)) // sceVu0CopyVector
            return;
    L16d838:
        r[2].ud[0] = sx(DC_FIELD(EdEventPoint, value24, call.ram, DC_FIELD(EdEventParam, point, call.ram, r[16].uw[0])));
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16d7f0, 0x16d818, 0x16d828, 0x16d838);

    // CEditArea::SetSize(int, int, float, float): a leaf (no calls).
    DC_ROUTINE(0x16d860, "SetSize__9CEditAreaFiiff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(CEditArea, unitSize, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CEditArea, unitAlt, call.ram, r[4].uw[0]) = f[13];
        return;
    }

    // CEditArea::SetPartsNo(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x16d990, "SetPartsNo__9CEditAreaFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16d9a8;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L16d9a8:
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16d9c8;
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L16d9c8:
                goto L16d9f4;
            }
            r[4].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[3].ud[0] = sx((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[4].uw[0]);
            DC_MEMBER(CEditArea, cells[0].partsNo, call.ram, r[3].uw[0] + 0x28) = r[7].uw[0];
        }
    L16d9f4:
        return;
    }

    // CEditArea::SetPartsID(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x16da00, "SetPartsID__9CEditAreaFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16da18;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L16da18:
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16da38;
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L16da38:
                goto L16da64;
            }
            r[4].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[3].ud[0] = sx((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[4].uw[0]);
            DC_MEMBER(CEditArea, cells[0].partsId, call.ram, r[3].uw[0] + 0x34) = r[7].uw[0];
        }
    L16da64:
        return;
    }

    // CEditArea::SetPartsExtra(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x16da70, "SetPartsExtra__9CEditAreaFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16da88;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L16da88:
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16daa8;
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L16daa8:
                goto L16dad4;
            }
            r[4].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[3].ud[0] = sx((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[4].uw[0]);
            DC_MEMBER(CEditArea, cells[0].partsExtra, call.ram, r[3].uw[0] + 0x3c) = r[7].uw[0];
        }
    L16dad4:
        return;
    }

    // CEditArea::SetCode(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x16dae0, "SetCode__9CEditAreaFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16daf8;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L16daf8:
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16db18;
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L16db18:
                goto L16db44;
            }
            r[4].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[3].ud[0] = sx((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[4].uw[0]);
            DC_MEMBER(CEditArea, cells[0].code, call.ram, r[3].uw[0] + 0x38) = r[7].uw[0];
        }
    L16db44:
        return;
    }

    // CEditArea::GetPartsID(int, int): a leaf (no calls).
    DC_ROUTINE(0x16db50, "GetPartsID__9CEditAreaFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16db68;
        r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16db68:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16db8c;
            r[2].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L16db8c:
                r[2].ud[0] = sx(0xffffffff);
                goto L16dbc0;
            }
            r[3].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].partsId, call.ram, ((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[3].uw[0]) + 0x34));
        }
    L16dbc0:
        return;
    }

    // CEditArea::SetAlt(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x16dc50, "SetAlt__9CEditAreaFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16dc68;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L16dc68:
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16dc88;
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L16dc88:
                goto L16dcd0;
            }
            if (sd(r[7].ud[0]) < 0)
            {
                r[7] = {};
            }
            r[3].ud[0] = sd(r[7].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[7].ud[0] = 0x7f;
            }
            r[4].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[3].ud[0] = sx((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[4].uw[0]);
            DC_MEMBER(CEditArea, cells[0].alt, call.ram, r[3].uw[0] + 0x2c) = r[7].uw[0];
        }
    L16dcd0:
        return;
    }

    // CEditArea::GetAlt_i(int, int): a leaf (no calls).
    DC_ROUTINE(0x16dce0, "GetAlt_i__9CEditAreaFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L16dcf8;
        r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16dcf8:
            r[2] = {};
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16dd1c;
            r[2].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L16dd1c:
                r[2] = {};
                goto L16dd50;
            }
            r[3].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].alt, call.ram, ((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[3].uw[0]) + 0x2c));
        }
    L16dd50:
        return;
    }

    // CEditArea::GetAlt(int, int): a leaf (no calls).
    DC_ROUTINE(0x16dd60, "GetAlt__9CEditAreaFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        if (sd(r[5].ud[0]) < 0)
            goto L16dd78;
        r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16dd78:
            f[0] = 0;
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16dd9c;
            r[2].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L16dd9c:
                f[0] = 0;
                goto L16dde0;
            }
            r[3].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[2].ud[0] = sx((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[3].uw[0]);
            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(DC_MEMBER(CEditArea, cells[0].alt, call.ram, r[2].uw[0] + 0x2c)), DC_FIELD(CEditArea, unitAlt, call.ram, r[4].uw[0]));
            f[0] = bozo::fadd(call.ctx, DC_FIELD(CEditArea, offsetY, call.ram, r[4].uw[0]), f[1]);
        }
    L16dde0:
        return;
    }

    // CEditArea::GetAlt(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt.
    DC_ROUTINE(0x16ddf0, "GetAlt__9CEditAreaFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16de0c: goto L16de0c;
        case 0x16de20: goto L16de20;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x16d880, 0x16de0c)) // CEditArea::GetPos
            return;
    L16de0c:
        r[4] = r[16];
        r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x20));
        r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x28));
        if (call.callGuest(8, 0x16dd60, 0x16de20)) // CEditArea::GetAlt
            return;
    L16de20:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16ddf0, 0x16de0c, 0x16de20);

    // CEditArea::GetAlt_i(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt_i.
    DC_ROUTINE(0x16de40, "GetAlt_i__9CEditAreaFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16de5c: goto L16de5c;
        case 0x16de70: goto L16de70;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x16d880, 0x16de5c)) // CEditArea::GetPos
            return;
    L16de5c:
        r[4] = r[16];
        r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x20));
        r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x28));
        if (call.callGuest(8, 0x16dce0, 0x16de70)) // CEditArea::GetAlt_i
            return;
    L16de70:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16de40, 0x16de5c, 0x16de70);

    // CEditArea::GetPartsExtra(int, int): a leaf (no calls).
    DC_ROUTINE(0x16de90, "GetPartsExtra__9CEditAreaFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, mapNo, call.ram, r[4].uw[0]));
        r[7].ud[0] = 1;
        if (r[2].ud[0] != r[7].ud[0])
        {
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CEditArea, areaId, call.ram, r[4].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
                goto L16df54;
            if (r[3].ud[0] != r[7].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L16df98;
                }
                r[3].ud[0] = 5;
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        goto L16e008;
                    }
                }
                r[2].ud[0] = 2;
                if (r[5].ud[0] != r[2].ud[0])
                    goto L16df98;
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                    goto L16df98;
                goto L16e008;
            }
            r[3].ud[0] = 3;
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 6;
                if (r[6].ud[0] == r[3].ud[0])
                {
                    goto L16e008;
                }
            }
            r[2].ud[0] = 0xc;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[6].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    goto L16e008;
                L16df54:
                    r[3].ud[0] = 4;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(0xffffffff);
                        if (r[6].ud[0] == r[3].ud[0])
                        {
                            goto L16e008;
                        }
                    }
                    r[2].ud[0] = 3;
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 8;
                        if (r[6].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            goto L16e008;
                        }
                    }
                }
            }
        }
    L16df98:
        if (sd(r[5].ud[0]) < 0)
            goto L16dfb0;
        r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16dfb0:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (sd(r[6].ud[0]) < 0)
                goto L16dfd4;
            r[2].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L16dfd4:
                r[2].ud[0] = sx(0xffffffff);
                goto L16e008;
            }
            r[3].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 6) + r[4].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].partsExtra, call.ram, ((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[3].uw[0]) + 0x3c));
        }
    L16e008:
        return;
    }

    // CEditArea::SetMapParts(int, CMapParts *, float, float, float, int): it calls CMapParts::GetWidth,
    // CMapParts::GetHeight, CEditArea::GetPos, CMapParts::GetInfoData, CEditArea::SetCode, CEditArea::AddAlt,
    // CEditArea::SetPartsNo, CEditArea::SetPartsID and others.
    DC_ROUTINE(0x16e010, "SetMapParts__9CEditAreaFiP9CMapPartsfffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x16e088: goto L16e088;
        case 0x16e098: goto L16e098;
        case 0x16e0b8: goto L16e0b8;
        case 0x16e108: goto L16e108;
        case 0x16e12c: goto L16e12c;
        case 0x16e150: goto L16e150;
        case 0x16e170: goto L16e170;
        case 0x16e188: goto L16e188;
        case 0x16e1a0: goto L16e1a0;
        case 0x16e0d0: goto L16e0d0;
        case 0x16e0c4: goto L16e0c4;
        default: break;
        }
        call.open(0xd0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[23] = r[5];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[3].ud[0] = sx((r[5].uw[0] << 3) - r[23].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
        r[18].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        f[0] = DC_FIELD(CEditArea, unitSize, call.ram, r[4].uw[0]);
        DC_FIELD(CMapParts, unitSize, call.ram, r[18].uw[0]) = f[0];
        r[4] = r[18];
        if (call.callGuest(8, 0x19aa20, 0x16e088)) // CMapParts::GetWidth
            return;
    L16e088:
        DC_MEMBER(EditAreaSetMapPartsFrame, width, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        r[4] = r[18];
        if (call.callGuest(8, 0x19aa80, 0x16e098)) // CMapParts::GetHeight
            return;
    L16e098:
        r[30] = r[2];
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        f[12] = f[22];
        f[13] = f[21];
        f[14] = f[20];
        if (call.callGuest(8, 0x16d880, 0x16e0b8)) // CEditArea::GetPos
            return;
    L16e0b8:
        r[16] = {};
        goto L16e1b4;
        for (;;)
        {
        L16e0c4:
            r[17] = {};
            goto L16e1a4;
            for (;;)
            {
            L16e0d0:
                r[2].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xc0) - static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EditAreaSetMapPartsFrame, width, call.ram, call.sp() + 0xbc)) >> 1));
                r[19].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 1));
                r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xc8) - r[3].uw[0]);
                r[20].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[4] = r[18];
                r[5] = r[16];
                r[6] = r[17];
                if (call.callGuest(8, 0x19aae0, 0x16e108)) // CMapParts::GetInfoData
                    return;
            L16e108:
                r[21] = r[2];
                if (r[21].ud[0] != 0)
                {
                    r[4] = r[22];
                    r[5] = r[19];
                    r[6] = r[20];
                    r[7] = r[21];
                    if (call.callGuest(8, 0x16dae0, 0x16e12c)) // CEditArea::SetCode
                        return;
                L16e12c:
                    r[1].ud[0] = sd(r[21].ud[0]) < 128 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4] = r[22];
                        r[5] = r[19];
                        r[6] = r[20];
                        r[7] = r[21];
                        if (call.callGuest(8, 0x170190, 0x16e150)) // CEditArea::AddAlt
                            return;
                    L16e150:
                        goto L16e1a0;
                    }
                    r[4] = r[22];
                    r[5] = r[19];
                    r[6] = r[20];
                    r[7].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[18].uw[0]));
                    if (call.callGuest(8, 0x16d990, 0x16e170)) // CEditArea::SetPartsNo
                        return;
                L16e170:
                    r[4] = r[22];
                    r[5] = r[19];
                    r[6] = r[20];
                    r[7] = r[23];
                    if (call.callGuest(8, 0x16da00, 0x16e188)) // CEditArea::SetPartsID
                        return;
                L16e188:
                    r[4] = r[22];
                    r[5] = r[19];
                    r[6] = r[20];
                    r[7].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[18].uw[0]));
                    if (call.callGuest(8, 0x16da70, 0x16e1a0)) // CEditArea::SetPartsExtra
                        return;
                }
            L16e1a0:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L16e1a4:
                r[2].ud[0] = sd(r[17].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16e0d0))
                    return;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L16e1b4:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(EditAreaSetMapPartsFrame, width, call.ram, call.sp() + 0xbc))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x16e0c4))
                return;
        }
        r[2].ud[0] = 1;
        DC_FIELD(CEditArea, gridChanged, call.ram, r[22].uw[0]) = r[2].uw[0];
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x16e010, 0x16e088, 0x16e098, 0x16e0b8, 0x16e108, 0x16e12c, 0x16e150, 0x16e170, 0x16e188, 0x16e1a0,
               0x16e0d0, 0x16e0c4);

    // CEditArea::DeleteMapParts(int, CMapParts *, float, float, float): it calls CEditArea::GetPos,
    // CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData, CEditArea::GetPartsID, CEditArea::AddAlt,
    // CMapParts::GetPosition, CEditArea::GetAlt and others.
    DC_ROUTINE(0x16e210, "DeleteMapParts__9CEditAreaFiP9CMapPartsfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16e254: goto L16e254;
        case 0x16e28c: goto L16e28c;
        case 0x16e29c: goto L16e29c;
        case 0x16e2f4: goto L16e2f4;
        case 0x16e324: goto L16e324;
        case 0x16e340: goto L16e340;
        case 0x16e370: goto L16e370;
        case 0x16e384: goto L16e384;
        case 0x16e3a0: goto L16e3a0;
        case 0x16e3c0: goto L16e3c0;
        case 0x16e3d8: goto L16e3d8;
        case 0x16e3f0: goto L16e3f0;
        case 0x16e408: goto L16e408;
        case 0x16e2b8: goto L16e2b8;
        case 0x16e2ac: goto L16e2ac;
        default: break;
        }
        call.open(0xd0, saves);
        r[22] = r[4];
        r[16] = r[5];
        r[30] = r[6];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x16d880, 0x16e254)) // CEditArea::GetPos
            return;
    L16e254:
        if (sd(r[16].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[2].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
            r[23].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
            r[4] = r[23];
            if (call.callGuest(8, 0x19aa20, 0x16e28c)) // CMapParts::GetWidth
                return;
        L16e28c:
            DC_MEMBER(DeleteMapPartsFrame, partWidth, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            r[4] = r[23];
            if (call.callGuest(8, 0x19aa80, 0x16e29c)) // CMapParts::GetHeight
                return;
        L16e29c:
            DC_MEMBER(DeleteMapPartsFrame, partHeight, call.ram, call.sp() + 0xac) = r[2].uw[0];
            r[16] = {};
            goto L16e420;
            for (;;)
            {
            L16e2ac:
                r[17] = {};
                goto L16e40c;
                for (;;)
                {
                L16e2b8:
                    r[2].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xb0) - static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(DeleteMapPartsFrame, partWidth, call.ram, call.sp() + 0xa8)) >> 1));
                    r[18].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(DeleteMapPartsFrame, partHeight, call.ram, call.sp() + 0xac)) >> 1));
                    r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xb8) - r[3].uw[0]);
                    r[19].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[4] = r[23];
                    r[5] = r[16];
                    r[6] = r[17];
                    if (call.callGuest(8, 0x19aae0, 0x16e2f4)) // CMapParts::GetInfoData
                        return;
                L16e2f4:
                    r[21].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
                    if (r[21].ud[0] != 0)
                    {
                        r[1].ud[0] = sd(r[21].ud[0]) < 128 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4] = r[22];
                            r[5] = r[18];
                            r[6] = r[19];
                            if (call.callGuest(8, 0x16db50, 0x16e324)) // CEditArea::GetPartsID
                                return;
                        L16e324:
                            r[20] = r[2];
                            r[7].ud[0] = sx(0 - r[21].uw[0]);
                            r[4] = r[22];
                            r[5] = r[18];
                            r[6] = r[19];
                            if (call.callGuest(8, 0x170190, 0x16e340)) // CEditArea::AddAlt
                                return;
                        L16e340:
                            if (sd(r[20].ud[0]) < 0)
                                goto L16e408;
                            r[3].ud[0] = sx((r[20].uw[0] << 3) - r[20].uw[0]);
                            r[2].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                            r[20].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
                            r[4] = r[20];
                            r[5].ud[0] = sx(call.sp() + 0xc0);
                            if (call.callGuest(8, 0x19a7b0, 0x16e370)) // CMapParts::GetPosition
                                return;
                        L16e370:
                            r[4] = r[22];
                            r[5] = r[18];
                            r[6] = r[19];
                            if (call.callGuest(8, 0x16dd60, 0x16e384)) // CEditArea::GetAlt
                                return;
                        L16e384:
                            DC_MEMBER(DeleteMapPartsFrame, pos.y, call.ram, call.sp() + 0xc4) = f[0];
                            r[4] = r[20];
                            r[5].ud[0] = sx(call.sp() + 0xc0);
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[20].uw[0]) + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x16e3a0))
                                return;
                        L16e3a0:
                            goto L16e408;
                        }
                        r[4] = r[22];
                        r[5] = r[18];
                        r[6] = r[19];
                        r[7].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x16d990, 0x16e3c0)) // CEditArea::SetPartsNo
                            return;
                    L16e3c0:
                        r[4] = r[22];
                        r[5] = r[18];
                        r[6] = r[19];
                        r[7].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x16da00, 0x16e3d8)) // CEditArea::SetPartsID
                            return;
                    L16e3d8:
                        r[4] = r[22];
                        r[5] = r[18];
                        r[6] = r[19];
                        r[7].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x16da70, 0x16e3f0)) // CEditArea::SetPartsExtra
                            return;
                    L16e3f0:
                        r[4] = r[22];
                        r[5] = r[18];
                        r[6] = r[19];
                        r[7].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x16dae0, 0x16e408)) // CEditArea::SetCode
                            return;
                    }
                L16e408:
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L16e40c:
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_MEMBER(DeleteMapPartsFrame, partHeight, call.ram, call.sp() + 0xac))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x16e2b8))
                        return;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L16e420:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(DeleteMapPartsFrame, partWidth, call.ram, call.sp() + 0xa8))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16e2ac))
                    return;
            }
            r[2].ud[0] = 1;
            DC_FIELD(CEditArea, gridChanged, call.ram, r[22].uw[0]) = r[2].uw[0];
        }
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x16e210, 0x16e254, 0x16e28c, 0x16e29c, 0x16e2f4, 0x16e324, 0x16e340, 0x16e370, 0x16e384, 0x16e3a0,
               0x16e3c0, 0x16e3d8, 0x16e3f0, 0x16e408, 0x16e2b8, 0x16e2ac);

    // CEditArea::SetRiverParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_ROUTINE(0x16e470, "SetRiverParts__9CEditAreaFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16e4ec: goto L16e4ec;
        case 0x16e518: goto L16e518;
        case 0x16e530: goto L16e530;
        case 0x16e548: goto L16e548;
        case 0x16e560: goto L16e560;
        case 0x16e6ac: goto L16e6ac;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        if (sd(r[20].ud[0]) < 0)
            goto L16e4b4;
        r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[21].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16e4b4:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (sd(r[19].ud[0]) < 0)
                goto L16e4d8;
            r[2].ud[0] = sd(r[19].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[21].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L16e4d8:
                r[2].ud[0] = sx(0xffffffff);
                goto L16e888;
            }
            if (call.callGuest(8, 0x16de90, 0x16e4ec)) // CEditArea::GetPartsExtra
                return;
        L16e4ec:
            r[3].ud[0] = 2;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L16e888;
            }
            r[6].ud[0] = sx(r[19].uw[0] - 0x1);
            r[4] = r[21];
            r[5] = r[20];
            if (call.callGuest(8, 0x16de90, 0x16e518)) // CEditArea::GetPartsExtra
                return;
        L16e518:
            r[16] = r[2];
            r[5].ud[0] = sx(r[20].uw[0] + 0x1);
            r[4] = r[21];
            r[6] = r[19];
            if (call.callGuest(8, 0x16de90, 0x16e530)) // CEditArea::GetPartsExtra
                return;
        L16e530:
            r[17] = r[2];
            r[6].ud[0] = sx(r[19].uw[0] + 0x1);
            r[4] = r[21];
            r[5] = r[20];
            if (call.callGuest(8, 0x16de90, 0x16e548)) // CEditArea::GetPartsExtra
                return;
        L16e548:
            r[18] = r[2];
            r[5].ud[0] = sx(r[20].uw[0] - 0x1);
            r[4] = r[21];
            r[6] = r[19];
            if (call.callGuest(8, 0x16de90, 0x16e560)) // CEditArea::GetPartsExtra
                return;
        L16e560:
            r[3].ud[0] = (r[16].ud[0] ^ 0x2) < 0x1 ? 1 : 0;
            DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70) = r[3].uw[0];
            r[3].ud[0] = (r[17].ud[0] ^ 0x2) < 0x1 ? 1 : 0;
            r[5].ud[0] = sx(call.sp() + 0x74);
            DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]) = r[3].uw[0];
            r[3].ud[0] = (r[18].ud[0] ^ 0x2) < 0x1 ? 1 : 0;
            r[6].ud[0] = sx(call.sp() + 0x78);
            DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]) = r[3].uw[0];
            r[3].ud[0] = (r[2].ud[0] ^ 0x2) < 0x1 ? 1 : 0;
            r[7].ud[0] = sx(call.sp() + 0x7c);
            DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70)) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[16].ud[0] ^ 0x3) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0])) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[17].ud[0] ^ 0x3) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0])) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[18].ud[0] ^ 0x3) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0])) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[2].ud[0] ^ 0x3) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70)) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[16].ud[0] ^ 0x5) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0])) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[17].ud[0] ^ 0x5) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0])) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = (r[18].ud[0] ^ 0x5) < 0x1 ? 1 : 0;
            }
            r[3].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0 < sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0])) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = r[2].ud[0] ^ 0x5;
                r[3].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
            }
            r[2].ud[0] = r[3].ud[0] & 0xff;
            DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]) = r[2].uw[0];
            r[2] = {};
            r[4] = {};
            goto L16e6c0;
            for (;;)
            {
            L16e6ac:
                r[3].ud[0] = sx(DC_ELEMENT(SetRiverPartsFrame, linked, call.ram, ((r[4].uw[0] << 2) + call.sp()) + 0x70));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L16e6c0:
                r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16e6ac))
                    return;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[4] = {};
            r[8].ud[0] = 4;
            if (r[2].ud[0] == r[8].ud[0])
            {
                r[3] = r[8];
            }
            r[9].ud[0] = 3;
            if (r[2].ud[0] == r[9].ud[0])
            {
                r[3] = r[9];
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70));
                if (r[8].ud[0] == 0)
                {
                    r[4] = r[9];
                }
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]));
                if (r[8].ud[0] == 0)
                {
                    r[4].ud[0] = 2;
                }
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]));
                if (r[8].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                }
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]));
                if (r[8].ud[0] == 0)
                {
                    r[4] = {};
                }
            }
            r[8].ud[0] = 2;
            if (r[2].ud[0] == r[8].ud[0])
            {
                r[3].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]));
                    if (r[3].ud[0] != 0)
                        goto L16e770;
                }
                r[9].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]));
                if (r[9].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                    L16e770:
                        r[3].ud[0] = 2;
                        r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70));
                        if (r[8].ud[0] != 0)
                        {
                            r[4] = {};
                        }
                        r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]));
                        if (r[8].ud[0] == 0)
                            goto L16e808;
                        r[4].ud[0] = 1;
                        goto L16e808;
                    }
                }
                r[3].ud[0] = 1;
                if (r[9].ud[0] != 0)
                {
                    r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]));
                    if (r[8].ud[0] != 0)
                    {
                        r[4].ud[0] = 3;
                    }
                }
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]));
                if (r[8].ud[0] != 0)
                {
                    r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]));
                    if (r[8].ud[0] != 0)
                    {
                        r[4].ud[0] = 2;
                    }
                }
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]));
                if (r[8].ud[0] != 0)
                {
                    r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70));
                    if (r[8].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                    }
                }
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70));
                if (r[8].ud[0] != 0)
                {
                    if (r[9].ud[0] != 0)
                    {
                        r[4] = {};
                    }
                }
            }
        L16e808:
            r[8].ud[0] = 1;
            if (r[2].ud[0] == r[8].ud[0])
            {
                r[3].ud[0] = 6;
                r[8].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[0], call.ram, call.sp() + 0x70));
                if (r[8].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                }
                r[5].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[1], call.ram, r[5].uw[0]));
                if (r[5].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                }
                r[5].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[2], call.ram, r[6].uw[0]));
                if (r[5].ud[0] != 0)
                {
                    r[4] = {};
                }
                r[5].ud[0] = sx(DC_MEMBER(SetRiverPartsFrame, linked[3], call.ram, r[7].uw[0]));
                if (r[5].ud[0] != 0)
                {
                    r[4].ud[0] = 3;
                }
            }
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 5;
            }
            if (sd(r[3].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L16e888;
            }
            r[3].ud[0] = sx(r[3].uw[0] << 4) & 0xff0;
            r[2].ud[0] = r[3].ud[0] | (r[4].ud[0] & 0xf);
        }
    L16e888:
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x16e470, 0x16e4ec, 0x16e518, 0x16e530, 0x16e548, 0x16e560, 0x16e6ac);

    // CEditArea::SetRoadParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_ROUTINE(0x16e8b0, "SetRoadParts__9CEditAreaFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16e928: goto L16e928;
        case 0x16e954: goto L16e954;
        case 0x16e974: goto L16e974;
        case 0x16e998: goto L16e998;
        case 0x16e9bc: goto L16e9bc;
        case 0x16e9dc: goto L16e9dc;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        if (sd(r[19].ud[0]) < 0)
            goto L16e8f0;
        r[2].ud[0] = sd(r[19].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[20].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16e8f0:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (sd(r[18].ud[0]) < 0)
                goto L16e914;
            r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[20].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L16e914:
                r[2].ud[0] = sx(0xffffffff);
                goto L16ebb8;
            }
            if (call.callGuest(8, 0x16de90, 0x16e928)) // CEditArea::GetPartsExtra
                return;
        L16e928:
            r[3].ud[0] = 1;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L16ebb8;
            }
            r[6].ud[0] = sx(r[18].uw[0] - 0x1);
            r[4] = r[20];
            r[5] = r[19];
            if (call.callGuest(8, 0x16de90, 0x16e954)) // CEditArea::GetPartsExtra
                return;
        L16e954:
            r[2].ud[0] = (r[2].ud[0] ^ 0x1) < 0x1 ? 1 : 0;
            DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60) = r[2].uw[0];
            r[5].ud[0] = sx(r[19].uw[0] + 0x1);
            r[4] = r[20];
            r[6] = r[18];
            if (call.callGuest(8, 0x16de90, 0x16e974)) // CEditArea::GetPartsExtra
                return;
        L16e974:
            r[2].ud[0] = (r[2].ud[0] ^ 0x1) < 0x1 ? 1 : 0;
            r[16].ud[0] = sx(call.sp() + 0x64);
            DC_MEMBER(SetRoadPartsFrame, linked[1], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[6].ud[0] = sx(r[18].uw[0] + 0x1);
            r[4] = r[20];
            r[5] = r[19];
            if (call.callGuest(8, 0x16de90, 0x16e998)) // CEditArea::GetPartsExtra
                return;
        L16e998:
            r[2].ud[0] = (r[2].ud[0] ^ 0x1) < 0x1 ? 1 : 0;
            r[17].ud[0] = sx(call.sp() + 0x68);
            DC_MEMBER(SetRoadPartsFrame, linked[2], call.ram, r[17].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(r[19].uw[0] - 0x1);
            r[4] = r[20];
            r[6] = r[18];
            if (call.callGuest(8, 0x16de90, 0x16e9bc)) // CEditArea::GetPartsExtra
                return;
        L16e9bc:
            r[2].ud[0] = (r[2].ud[0] ^ 0x1) < 0x1 ? 1 : 0;
            r[5].ud[0] = sx(call.sp() + 0x6c);
            DC_MEMBER(SetRoadPartsFrame, linked[3], call.ram, r[5].uw[0]) = r[2].uw[0];
            r[2] = {};
            r[4] = {};
            goto L16e9f0;
            for (;;)
            {
            L16e9dc:
                r[3].ud[0] = sx(DC_ELEMENT(SetRoadPartsFrame, linked, call.ram, ((r[4].uw[0] << 2) + call.sp()) + 0x60));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L16e9f0:
                r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16e9dc))
                    return;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[4] = {};
            r[6].ud[0] = 4;
            if (r[2].ud[0] == r[6].ud[0])
            {
                r[3] = r[6];
            }
            r[6].ud[0] = 3;
            if (r[2].ud[0] == r[6].ud[0])
            {
                r[3] = r[6];
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60));
                if (r[6].ud[0] == 0)
                {
                    r[4] = {};
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[1], call.ram, r[16].uw[0]));
                if (r[6].ud[0] == 0)
                {
                    r[4].ud[0] = 3;
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[2], call.ram, r[17].uw[0]));
                if (r[6].ud[0] == 0)
                {
                    r[4].ud[0] = 2;
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[3], call.ram, r[5].uw[0]));
                if (r[6].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                }
            }
            r[6].ud[0] = 2;
            if (r[2].ud[0] == r[6].ud[0])
            {
                r[3].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[2], call.ram, r[17].uw[0]));
                    if (r[3].ud[0] != 0)
                        goto L16eaa0;
                }
                r[7].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[1], call.ram, r[16].uw[0]));
                if (r[7].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[3], call.ram, r[5].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                    L16eaa0:
                        r[3].ud[0] = 2;
                        r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60));
                        if (r[6].ud[0] != 0)
                        {
                            r[4] = {};
                        }
                        r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[1], call.ram, r[16].uw[0]));
                        if (r[6].ud[0] == 0)
                            goto L16eb38;
                        r[4].ud[0] = 1;
                        goto L16eb38;
                    }
                }
                r[3].ud[0] = 1;
                if (r[7].ud[0] != 0)
                {
                    r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[2], call.ram, r[17].uw[0]));
                    if (r[6].ud[0] != 0)
                    {
                        r[4] = {};
                    }
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[2], call.ram, r[17].uw[0]));
                if (r[6].ud[0] != 0)
                {
                    r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[3], call.ram, r[5].uw[0]));
                    if (r[6].ud[0] != 0)
                    {
                        r[4].ud[0] = 3;
                    }
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[3], call.ram, r[5].uw[0]));
                if (r[6].ud[0] != 0)
                {
                    r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60));
                    if (r[6].ud[0] != 0)
                    {
                        r[4].ud[0] = 2;
                    }
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60));
                if (r[6].ud[0] != 0)
                {
                    if (r[7].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                    }
                }
            }
        L16eb38:
            r[6].ud[0] = 1;
            if (r[2].ud[0] == r[6].ud[0])
            {
                r[3].ud[0] = 6;
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[0], call.ram, call.sp() + 0x60));
                if (r[6].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[1], call.ram, r[16].uw[0]));
                if (r[6].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                }
                r[6].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[2], call.ram, r[17].uw[0]));
                if (r[6].ud[0] != 0)
                {
                    r[4] = {};
                }
                r[5].ud[0] = sx(DC_MEMBER(SetRoadPartsFrame, linked[3], call.ram, r[5].uw[0]));
                if (r[5].ud[0] != 0)
                {
                    r[4].ud[0] = 3;
                }
            }
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 5;
            }
            if (sd(r[3].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L16ebb8;
            }
            r[3].ud[0] = sx(r[3].uw[0] << 4) & 0xff0;
            r[2].ud[0] = r[3].ud[0] | (r[4].ud[0] & 0xf);
        }
    L16ebb8:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x16e8b0, 0x16e928, 0x16e954, 0x16e974, 0x16e998, 0x16e9bc, 0x16e9dc);

    // CEditArea::SearchPartsID(float, float, float): it calls CEditArea::GetPos.
    DC_ROUTINE(0x16ebe0, "SearchPartsID__9CEditAreaFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16ebfc: goto L16ebfc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x16d880, 0x16ebfc)) // CEditArea::GetPos
            return;
    L16ebfc:
        r[3].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x20));
        r[4].ud[0] = sx((((r[3].uw[0] << 3) - r[3].uw[0]) << 6) + r[16].uw[0]);
        r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x28));
        r[2].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].partsId, call.ram, ((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[4].uw[0]) + 0x34));
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16ebe0, 0x16ebfc);

    // CEditArea::SearchPartsExtra(float, float, float): it calls CEditArea::GetPos, CEditArea::GetPartsExtra.
    DC_ROUTINE(0x16ec40, "SearchPartsExtra__9CEditAreaFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16ec5c: goto L16ec5c;
        case 0x16ec70: goto L16ec70;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x16d880, 0x16ec5c)) // CEditArea::GetPos
            return;
    L16ec5c:
        r[4] = r[16];
        r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x20));
        r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x28));
        if (call.callGuest(8, 0x16de90, 0x16ec70)) // CEditArea::GetPartsExtra
            return;
    L16ec70:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x16ec40, 0x16ec5c, 0x16ec70);

    // CEditArea::RemakeGrid(): it calls CFrameVu1::GetVisual, CEditArea::GetCode, sceVu0CopyVector.
    DC_ROUTINE(0x16ecf0, "RemakeGrid__9CEditAreaFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16ed28: goto L16ed28;
        case 0x16ed44: goto L16ed44;
        case 0x16ed90: goto L16ed90;
        case 0x16edbc: goto L16edbc;
        case 0x16edd4: goto L16edd4;
        case 0x16edec: goto L16edec;
        case 0x16ed6c: goto L16ed6c;
        case 0x16ed60: goto L16ed60;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x12a220, 0x16ed28)) // CFrameVu1::GetVisual
                return;
        L16ed28:
            r[4] = r[2];
            if (r[4].ud[0] != 0)
            {
                r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, getMDTDataAddress, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[4].uw[0]) + 0x10));
                if (call.callGuest(8, r[25].uw[0], 0x16ed44))
                    return;
            L16ed44:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(MdtHeader, vertexOffset, call.ram, r[2].uw[0]));
                    r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[18] = {};
                    goto L16ee84;
                    for (;;)
                    {
                    L16ed60:
                        r[17] = {};
                        goto L16ee70;
                        for (;;)
                        {
                        L16ed6c:
                            r[2].ud[0] = sx(DC_FIELD(CEditArea, width, call.ram, r[21].uw[0]));
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[19].ud[0] = sx((r[18].uw[0] + r[2].uw[0]) << 2);
                            r[4] = r[21];
                            r[5] = r[18];
                            r[6] = r[17];
                            if (call.callGuest(8, 0x16dbd0, 0x16ed90)) // CEditArea::GetCode
                                return;
                        L16ed90:
                            r[3].ud[0] = 0x81;
                            if (r[2].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = sx(r[16].uw[0] + ((r[19].uw[0] + 0x1) << 4));
                                r[2].ud[0] = sx(r[19].uw[0] << 4);
                                r[20].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                                r[5] = r[20];
                                if (call.callGuest(8, 0x121830, 0x16edbc)) // sceVu0CopyVector
                                    return;
                            L16edbc:
                                r[2].ud[0] = sx((r[19].uw[0] + 0x2) << 4);
                                r[4].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                                r[5] = r[20];
                                if (call.callGuest(8, 0x121830, 0x16edd4)) // sceVu0CopyVector
                                    return;
                            L16edd4:
                                r[2].ud[0] = sx((r[19].uw[0] + 0x3) << 4);
                                r[4].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                                r[5] = r[20];
                                if (call.callGuest(8, 0x121830, 0x16edec)) // sceVu0CopyVector
                                    return;
                            L16edec:
                            }
                            else
                            {
                                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e8c), DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx(r[16].uw[0] + (r[19].uw[0] << 4));
                                DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x10) = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, r[3].uw[0]));
                                DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x18) = DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x8);
                                DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x20) = DC_MEMBER(FVector, x, call.ram, r[3].uw[0]);
                                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e8c), DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]));
                                DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x28) = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x8));
                                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e8c), DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]));
                                DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x30) = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, r[3].uw[0]));
                                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e8c), DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]));
                                f[0] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x8));
                                DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x38) = f[0];
                            }
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        L16ee70:
                            r[3].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[21].uw[0]))) ? 1 : 0;
                            if (r[3].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x16ed6c))
                                return;
                        }
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    L16ee84:
                        r[3].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[21].uw[0]))) ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x16ed60))
                            return;
                    }
                    r[4].ud[0] = 1;
                    r[3].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[21].uw[0]));
                    DC_FIELD(CFrame, attr.visualDirty, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                }
            }
        }
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x16ecf0, 0x16ed28, 0x16ed44, 0x16ed90, 0x16edbc, 0x16edd4, 0x16edec, 0x16ed6c, 0x16ed60);

    // CEditArea::GetPartsBox(CBoxVu0 *): it calls memcpy.
    DC_ROUTINE(0x16eed0, "GetPartsBox__9CEditAreaFP7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x16eef0: goto L16eef0;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[4] = r[5];
        r[5].ud[0] = sx(r[2].uw[0] + 0x2030);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x16eef0)) // memcpy
            return;
    L16eef0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x16eed0, 0x16eef0);

    // CEditArea::MakePartsBox(): it calls CEditArea::GetPos.
    DC_ROUTINE(0x16ef00, "MakePartsBox__9CEditAreaFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x16ef40: goto L16ef40;
        case 0x16ef34: goto L16ef34;
        case 0x16eff4: goto L16eff4;
        case 0x16f048: goto L16f048;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[6] = {};
        r[8] = {};
        r[16] = {};
        r[4] = {};
        goto L16efd0;
        for (;;)
        {
        L16ef34:
            r[5] = {};
            goto L16efbc;
            for (;;)
            {
            L16ef40:
                r[3].ud[0] = sx((((r[5].uw[0] << 3) - r[5].uw[0]) << 2) + ((((r[4].uw[0] << 3) - r[4].uw[0]) << 6) + r[17].uw[0]));
                r[2].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].partsNo, call.ram, r[3].uw[0] + 0x28));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].partsId, call.ram, r[3].uw[0] + 0x34));
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[6] = r[4];
                        }
                        r[1].ud[0] = sd(r[8].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[8] = r[5];
                        }
                        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[6] = r[4];
                        }
                        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[16] = r[5];
                        }
                    }
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L16efbc:
                r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[17].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16ef40))
                    return;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L16efd0:
            r[2].ud[0] = sd(r[4].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[17].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x16ef34))
                return;
        }
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[7] = {};
        if (call.callGuest(8, 0x16d920, 0x16eff4)) // CEditArea::GetPos
            return;
    L16eff4:
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x50), DC_FIELD(CEditArea, unitSize, call.ram, r[17].uw[0]));
        DC_FIELD(CEditArea, partsBoxMaxX, call.ram, r[17].uw[0]) = f[0];
        r[18].ud[0] = sx(call.sp() + 0x54);
        DC_FIELD(CEditArea, partsBoxMaxY, call.ram, r[17].uw[0]) = DC_MEMBER(FVector3, y, call.ram, r[18].uw[0]);
        r[19].ud[0] = sx(call.sp() + 0x58);
        f[1] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], DC_FIELD(CEditArea, unitSize, call.ram, r[17].uw[0]));
        DC_FIELD(CEditArea, partsBoxMaxZ, call.ram, r[17].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(CEditArea, partsBoxMaxW, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6] = {};
        r[7] = {};
        r[8] = r[16];
        if (call.callGuest(8, 0x16d920, 0x16f048)) // CEditArea::GetPos
            return;
    L16f048:
        DC_FIELD(CEditArea, partsBoxMinX, call.ram, r[17].uw[0]) = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x50);
        DC_FIELD(CEditArea, partsBoxMinY, call.ram, r[17].uw[0]) = DC_MEMBER(FVector3, y, call.ram, r[18].uw[0]);
        f[0] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
        DC_FIELD(CEditArea, partsBoxMinZ, call.ram, r[17].uw[0]) = f[0];
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CEditArea, partsBoxMinW, call.ram, r[17].uw[0]) = r[3].uw[0];
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x16ef00, 0x16ef40, 0x16ef34, 0x16eff4, 0x16f048);

    // CEditArea::CheckAreaRect(float, float, float, int, int): it calls CEditArea::GetPos.
    DC_ROUTINE(0x16f140, "CheckAreaRect__9CEditAreaFfffii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16f16c: goto L16f16c;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[18] = r[5];
        r[16] = r[6];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x16d880, 0x16f16c)) // CEditArea::GetPos
            return;
    L16f16c:
        r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x40) - static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
        r[4].ud[0] = sx((r[18].uw[0] + r[5].uw[0]) - 0x1);
        r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x48) - static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
        r[2].ud[0] = sx(r[16].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] - 0x1);
        if (sd(r[5].ud[0]) >= 0)
        {
            if (sd(r[6].ud[0]) >= 0)
                goto L16f1b0;
        }
        r[2] = {};
        goto L16f1e0;
    L16f1b0:
        r[2].ud[0] = sx(DC_FIELD(CEditArea, width, call.ram, r[17].uw[0]));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L16f1d0;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[17].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L16f1d0:
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
    L16f1e0:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x16f140, 0x16f16c);

    // CEditArea::CheckParts(CMapParts *, float, float, float, int): it calls CEditArea::GetPos,
    // CEditArea::GetPartsExtra, CMapParts::SetRotY, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData,
    // CEditArea::GetAlt_i.
    DC_ROUTINE(0x16f200, "CheckParts__9CEditAreaFP9CMapPartsfffi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16f25c: goto L16f25c;
        case 0x16f280: goto L16f280;
        case 0x16f2b4: goto L16f2b4;
        case 0x16f2c0: goto L16f2c0;
        case 0x16f2d0: goto L16f2d0;
        case 0x16f368: goto L16f368;
        case 0x16f3b0: goto L16f3b0;
        case 0x16f2ec: goto L16f2ec;
        case 0x16f2e0: goto L16f2e0;
        case 0x16f424: goto L16f424;
        case 0x16f450: goto L16f450;
        case 0x16f46c: goto L16f46c;
        case 0x16f488: goto L16f488;
        case 0x16f4a4: goto L16f4a4;
        case 0x16f4b4: goto L16f4b4;
        case 0x16f554: goto L16f554;
        case 0x16f5ac: goto L16f5ac;
        case 0x16f580: goto L16f580;
        case 0x16f574: goto L16f574;
        default: break;
        }
        call.open(0xc0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[16] = r[6];
        r[2].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[5].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x16d880, 0x16f25c)) // CEditArea::GetPos
                return;
        L16f25c:
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[21].uw[0]));
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = r[22];
                r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xa8));
                if (call.callGuest(8, 0x16de90, 0x16f280)) // CEditArea::GetPartsExtra
                    return;
            L16f280:
                r[3].ud[0] = 2;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[2] = {};
                }
                else
                {
                    r[2].ud[0] = 1;
                }
                goto L16f620;
            }
            r[4] = r[21];
            r[5] = r[16];
            if (call.callGuest(8, 0x19a850, 0x16f2b4)) // CMapParts::SetRotY
                return;
        L16f2b4:
            r[4] = r[21];
            if (call.callGuest(8, 0x19aa20, 0x16f2c0)) // CMapParts::GetWidth
                return;
        L16f2c0:
            r[23] = r[2];
            r[4] = r[21];
            if (call.callGuest(8, 0x19aa80, 0x16f2d0)) // CMapParts::GetHeight
                return;
        L16f2d0:
            r[18] = r[2];
            r[16] = {};
            goto L16f3f0;
            for (;;)
            {
            L16f2e0:
                r[17] = {};
                goto L16f3e0;
                for (;;)
                {
                L16f2ec:
                    r[19].ud[0] = sx(r[16].uw[0] + (DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0) - static_cast<uint32_t>(static_cast<int32_t>(r[23].uw[0]) >> 1)));
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
                    r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xa8) - r[3].uw[0]);
                    r[20].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (sd(r[19].ud[0]) < 0)
                        goto L16f324;
                    r[2].ud[0] = sd(r[19].ud[0]) < sd(sx(DC_FIELD(CEditArea, width, call.ram, r[22].uw[0]))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                    L16f324:
                        r[2] = {};
                        goto L16f620;
                    }
                    if (sd(r[20].ud[0]) < 0)
                        goto L16f348;
                    r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(DC_FIELD(CEditArea, height, call.ram, r[22].uw[0]))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                    L16f348:
                        r[2] = {};
                        goto L16f620;
                    }
                    r[4] = r[21];
                    r[5] = r[16];
                    r[6] = r[17];
                    if (call.callGuest(8, 0x19aae0, 0x16f368)) // CMapParts::GetInfoData
                        return;
                L16f368:
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx((((r[19].uw[0] << 3) - r[19].uw[0]) << 6) + r[22].uw[0]);
                        r[2].ud[0] = sx((((r[20].uw[0] << 3) - r[20].uw[0]) << 2) + r[3].uw[0]);
                        r[30].ud[0] = sx(DC_MEMBER(CEditArea, cells[0].partsNo, call.ram, r[2].uw[0] + 0x28));
                        r[4] = r[22];
                        r[5] = r[19];
                        r[6] = r[20];
                        if (call.callGuest(8, 0x16de90, 0x16f3b0)) // CEditArea::GetPartsExtra
                            return;
                    L16f3b0:
                        r[4].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[21].uw[0]));
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            if (r[2].ud[0] == r[3].ud[0])
                                goto L16f3dc;
                        }
                        if (sd(r[30].ud[0]) >= 0)
                        {
                            r[2] = {};
                            goto L16f620;
                        }
                    }
                L16f3dc:
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L16f3e0:
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x16f2ec))
                        return;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L16f3f0:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16f2e0))
                    return;
            }
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[21].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[16].ud[0] = sx(call.sp() + 0xa8);
                r[4] = r[22];
                r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x16dce0, 0x16f424)) // CEditArea::GetAlt_i
                    return;
            L16f424:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2] = {};
                    goto L16f620;
                }
                r[2].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                r[5].ud[0] = sx(r[2].uw[0] + 0x1);
                r[4] = r[22];
                r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x16de90, 0x16f450)) // CEditArea::GetPartsExtra
                    return;
            L16f450:
                DC_MEMBER(CheckPartsFrame, neighbourExtras[0], call.ram, call.sp() + 0xb0) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                r[5].ud[0] = sx(r[2].uw[0] - 0x1);
                r[4] = r[22];
                r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x16de90, 0x16f46c)) // CEditArea::GetPartsExtra
                    return;
            L16f46c:
                DC_MEMBER(CheckPartsFrame, neighbourExtras[1], call.ram, call.sp() + 0xb4) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[16].uw[0]));
                r[6].ud[0] = sx(r[2].uw[0] - 0x1);
                r[4] = r[22];
                r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                if (call.callGuest(8, 0x16de90, 0x16f488)) // CEditArea::GetPartsExtra
                    return;
            L16f488:
                DC_MEMBER(CheckPartsFrame, neighbourExtras[2], call.ram, call.sp() + 0xb8) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[16].uw[0]));
                r[6].ud[0] = sx(r[2].uw[0] + 0x1);
                r[4] = r[22];
                r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                if (call.callGuest(8, 0x16de90, 0x16f4a4)) // CEditArea::GetPartsExtra
                    return;
            L16f4a4:
                DC_MEMBER(CheckPartsFrame, neighbourExtras[3], call.ram, call.sp() + 0xbc) = r[2].uw[0];
                r[3] = {};
                goto L16f520;
                for (;;)
                {
                L16f4b4:
                    r[4].ud[0] = sx(DC_ELEMENT(CheckPartsFrame, neighbourExtras, call.ram, ((r[3].uw[0] << 2) + call.sp()) + 0xb0));
                    r[2].ud[0] = 3;
                    if (r[4].ud[0] == r[2].ud[0])
                    {
                        r[2] = {};
                        goto L16f620;
                    }
                    r[2].ud[0] = 4;
                    if (r[4].ud[0] == r[2].ud[0])
                    {
                        r[2] = {};
                        goto L16f620;
                    }
                    r[2].ud[0] = 5;
                    if (r[4].ud[0] == r[2].ud[0])
                    {
                        r[2] = {};
                        goto L16f620;
                    }
                    if (r[4].ud[0] == r[2].ud[0])
                    {
                        r[2] = {};
                        goto L16f620;
                    }
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L16f520:
                    r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x16f4b4))
                        return;
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[21].uw[0]));
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[19].ud[0] = sx(call.sp() + 0xa8);
                r[4] = r[22];
                r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0));
                r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
                if (call.callGuest(8, 0x16dce0, 0x16f554)) // CEditArea::GetAlt_i
                    return;
            L16f554:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2] = {};
                    goto L16f620;
                }
                r[16].ud[0] = sx(0xffffffff);
                goto L16f60c;
                for (;;)
                {
                L16f574:
                    r[17].ud[0] = sx(0xffffffff);
                    goto L16f5f8;
                    for (;;)
                    {
                    L16f580:
                        r[2].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0) - static_cast<uint32_t>(static_cast<int32_t>(r[23].uw[0]) >> 1));
                        r[5].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
                        r[6].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        r[4] = r[22];
                        if (call.callGuest(8, 0x16de90, 0x16f5ac)) // CEditArea::GetPartsExtra
                            return;
                    L16f5ac:
                        r[3].ud[0] = 3;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2] = {};
                            goto L16f620;
                        }
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2] = {};
                            goto L16f620;
                        }
                        r[3].ud[0] = 5;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2] = {};
                            goto L16f620;
                        }
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    L16f5f8:
                        r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] + 0x1)) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x16f580))
                            return;
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L16f60c:
                    r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(r[23].uw[0] + 0x1)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x16f574))
                        return;
                }
            }
            r[2].ud[0] = 1;
        }
    L16f620:
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x16f200, 0x16f25c, 0x16f280, 0x16f2b4, 0x16f2c0, 0x16f2d0, 0x16f368, 0x16f3b0, 0x16f2ec, 0x16f2e0,
               0x16f424, 0x16f450, 0x16f46c, 0x16f488, 0x16f4a4, 0x16f4b4, 0x16f554, 0x16f5ac, 0x16f580, 0x16f574);

    // CEditArea::PickUpPoly(CCPoly *, float, float, float): it calls CEditArea::CheckArea, CEditArea::GetPos,
    // CEditArea::PickUpPoly.
    DC_ROUTINE(0x16f660, "PickUpPoly__9CEditAreaFP6CCPolyfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x16f698: goto L16f698;
        case 0x16f6c8: goto L16f6c8;
        case 0x16f700: goto L16f700;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x16f090, 0x16f698)) // CEditArea::CheckArea
            return;
    L16f698:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x40);
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16d880, 0x16f6c8)) // CEditArea::GetPos
                return;
        L16f6c8:
            r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x48) - 0x1);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x40) - 0x1;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[3].uw[0];
            r[2].ud[0] = 2;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[2].uw[0];
            r[4] = r[17];
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x16f730, 0x16f700)) // CEditArea::PickUpPoly
                return;
        }
    L16f700:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x16f660, 0x16f698, 0x16f6c8, 0x16f700);

    // CEditGround::SetRoadParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditArea::SetRoadParts, CObjectFrame::SetFrame, CMapObject::GetCollisionFrame,
    // CMapParts::SetRotY.
    DC_ROUTINE(0x1a0fe0, "SetRoadParts__11CEditGroundFfffii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a1028: goto L1a1028;
        case 0x1a1064: goto L1a1064;
        case 0x1a1094: goto L1a1094;
        case 0x1a1108: goto L1a1108;
        case 0x1a11ac: goto L1a11ac;
        case 0x1a1168: goto L1a1168;
        case 0x1a11ec: goto L1a11ec;
        case 0x1a1200: goto L1a1200;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[19] = r[5];
        r[18] = r[6];
        if (call.callGuest(8, 0x1a16b0, 0x1a1028)) // CEditGround::GetAreaCode
            return;
    L1a1028:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[16].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x70);
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16d880, 0x1a1064)) // CEditArea::GetPos
                return;
        L1a1064:
            DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70) + r[19].uw[0];
            r[19].ud[0] = sx(call.sp() + 0x78);
            r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]) + r[18].uw[0]);
            DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[4] = r[17];
            r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70));
            r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x16db50, 0x1a1094)) // CEditArea::GetPartsID
                return;
        L1a1094:
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L1a1254;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 3) - r[2].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[18].ud[0] = sx(r[2].uw[0] + 0x30);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[2].uw[0] + 0x148));
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
                goto L1a10e8;
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38));
            if (r[2].ud[0] == 0)
            {
            L1a10e8:
                r[2] = {};
                goto L1a1254;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70));
            r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x16e8b0, 0x1a1108)) // CEditArea::SetRoadParts
                return;
        L1a1108:
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L1a1254;
            }
            r[3].ud[0] = r[2].ud[0] & 0xff0;
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
            r[19].ud[0] = r[2].ud[0] & 0xf;
            r[2].ud[0] = sx(r[17].uw[0] - 0x1);
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L1a114c;
            }
            r[2] = {};
            goto L1a1254;
        L1a114c:
            r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[19].ud[0] = sx(0xffffffff);
            }
            r[20] = {};
            goto L1a11b0;
            for (;;)
            {
            L1a1168:
                r[3].ud[0] = sx(r[17].uw[0] - 0x1);
                r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38) + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
                r[2].ud[0] = sx((r[20].uw[0] << 2) + r[3].uw[0]);
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
                r[4] = r[18];
                r[6] = r[20];
                if (call.callGuest(8, 0x1570c0, 0x1a11ac)) // CObject::SetFrame
                    return;
            L1a11ac:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1a11b0:
                r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a1168))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] - 0x1);
            r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
            r[17].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38));
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            if (call.callGuest(8, 0x1574f0, 0x1a11ec)) // CMapObject::GetCollisionFrame
                return;
        L1a11ec:
            DC_MEMBER(CMapParts, collisionFrame, call.ram, r[18].uw[0] + 0xd0) = r[2].uw[0];
            r[4] = r[18];
            r[5] = r[19];
            if (call.callGuest(8, 0x19a850, 0x1a1200)) // CMapParts::SetRotY
                return;
        L1a1200:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, index, call.ram, r[18].uw[0] + 0xe8) = word(call, (r[17].uw[0] + DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38)) + 0xe8);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, partsKind, call.ram, r[18].uw[0] + 0x118) = word(call, (r[17].uw[0] + DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38)) + 0x118);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(r[17].uw[0] + DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38));
            lq(call.ram, (r[2].uw[0] + 0x130), &r[3]);
            lq(call.ram, (r[2].uw[0] + 0x140), &r[2]);
            sq(call.ram, (r[18].uw[0] + 0x130), &r[3]);
            sq(call.ram, (r[18].uw[0] + 0x140), &r[2]);
            r[2].ud[0] = 1;
        }
    L1a1254:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1a0fe0, 0x1a1028, 0x1a1064, 0x1a1094, 0x1a1108, 0x1a11ac, 0x1a1168, 0x1a11ec, 0x1a1200);

    // CEditGround::DeleteMapParts(int *, int *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY, CMapParts::GetPosition, memcpy, CMapParts::SetRotY,
    // CEditArea::SetMapParts and others.
    DC_ROUTINE(0x1a1290, "DeleteMapParts__11CEditGroundFPiPifff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a12e8: goto L1a12e8;
        case 0x1a1320: goto L1a1320;
        case 0x1a1370: goto L1a1370;
        case 0x1a13ac: goto L1a13ac;
        case 0x1a13c0: goto L1a13c0;
        case 0x1a13e8: goto L1a13e8;
        case 0x1a1400: goto L1a1400;
        case 0x1a1410: goto L1a1410;
        case 0x1a1434: goto L1a1434;
        case 0x1a1454: goto L1a1454;
        case 0x1a14a8: goto L1a14a8;
        case 0x1a14dc: goto L1a14dc;
        case 0x1a1514: goto L1a1514;
        case 0x1a154c: goto L1a154c;
        case 0x1a156c: goto L1a156c;
        case 0x1a158c: goto L1a158c;
        case 0x1a15ac: goto L1a15ac;
        case 0x1a15d8: goto L1a15d8;
        case 0x1a15f8: goto L1a15f8;
        case 0x1a1618: goto L1a1618;
        case 0x1a1638: goto L1a1638;
        case 0x1a1658: goto L1a1658;
        default: break;
        }
        call.open(0xd0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[23] = r[5];
        r[30] = r[6];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x1a16b0, 0x1a12e8)) // CEditGround::GetAreaCode
            return;
    L1a12e8:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[22].uw[0]);
            r[16].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[4] = r[16];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16ebe0, 0x1a1320)) // CEditArea::SearchPartsID
                return;
        L1a1320:
            r[17] = r[2];
            if (sd(r[17].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a1668;
            }
            r[3].ud[0] = sx((r[17].uw[0] << 3) - r[17].uw[0]);
            r[18].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
            r[2].ud[0] = sx(r[22].uw[0] + r[18].uw[0]);
            r[19].ud[0] = sx(r[2].uw[0] + 0x30);
            r[4] = r[16];
            r[5] = r[19];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x1a5b20, 0x1a1370)) // CheckDelete
                return;
        L1a1370:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a1668;
            }
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[19].uw[0]));
            r[2].ud[0] = 3;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1a1484;
            }
            r[4] = r[19];
            if (call.callGuest(8, 0x19a8b0, 0x1a13ac)) // CMapParts::GetRotY
                return;
        L1a13ac:
            r[18] = r[2];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x19a7b0, 0x1a13c0)) // CMapParts::GetPosition
                return;
        L1a13c0:
            r[20].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[19].uw[0]));
            word(call, r[23].uw[0]) = r[20].uw[0];
            r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
            r[4] = r[19];
            r[5].ud[0] = sx(r[2].uw[0] + 0x2a0);
            r[6].ud[0] = 0x2a0;
            if (call.callGuest(8, 0x1033b0, 0x1a13e8)) // memcpy
                return;
        L1a13e8:
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[19].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x1a1400))
                return;
        L1a1400:
            r[4] = r[19];
            r[5] = r[18];
            if (call.callGuest(8, 0x19a850, 0x1a1410)) // CMapParts::SetRotY
                return;
        L1a1410:
            r[4] = r[16];
            r[5] = r[17];
            r[6].ud[0] = sx(r[22].uw[0] + 0x30);
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            r[7] = r[18];
            if (call.callGuest(8, 0x16e010, 0x1a1434)) // CEditArea::SetMapParts
                return;
        L1a1434:
            r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[20];
                if (call.callGuest(8, 0x199fd0, 0x1a1454)) // CEditPartsInfo::GetPartsInfo
                    return;
            L1a1454:
                if (r[2].ud[0] != 0)
                {
                    DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) = DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) - 0x1;
                    r[3].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]));
                    if (sd(r[3].ud[0]) < 0)
                    {
                        DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) = 0;
                    }
                }
            }
            r[2] = r[17];
            goto L1a1668;
        L1a1484:
            r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            if (r[4].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[5].ud[0] = sx(DC_MEMBER(CMapParts, partsNo, call.ram, r[2].uw[0] + 0x120));
                if (call.callGuest(8, 0x199fd0, 0x1a14a8)) // CEditPartsInfo::GetPartsInfo
                    return;
            L1a14a8:
                if (r[2].ud[0] != 0)
                {
                    DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) = DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) - 0x1;
                    r[3].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]));
                    if (sd(r[3].ud[0]) < 0)
                    {
                        DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) = 0;
                    }
                }
            }
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x19a7b0, 0x1a14dc)) // CMapParts::GetPosition
                return;
        L1a14dc:
            r[2].ud[0] = 0x3f800000;
            f[1] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0));
            r[20].ud[0] = sx(call.sp() + 0xc8);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
            f[14] = bozo::fadd(call.ctx, f[1], f[0]);
            r[21].ud[0] = sx(call.sp() + 0xc4);
            r[4] = r[16];
            r[5] = r[17];
            r[6].ud[0] = sx(r[22].uw[0] + 0x30);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x16e210, 0x1a1514)) // CEditArea::DeleteMapParts
                return;
        L1a1514:
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[16].ud[0] = sx(r[2].uw[0] + 0x148);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[2].uw[0] + 0x148));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5].ud[0] = 1;
                r[6] = {};
                if (call.callGuest(8, 0x1a0c10, 0x1a154c)) // CEditGround::SetRiverParts
                    return;
            L1a154c:
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5] = {};
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x1a0c10, 0x1a156c)) // CEditGround::SetRiverParts
                    return;
            L1a156c:
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x1a0c10, 0x1a158c)) // CEditGround::SetRiverParts
                    return;
            L1a158c:
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5] = {};
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a0c10, 0x1a15ac)) // CEditGround::SetRiverParts
                    return;
            }
        L1a15ac:
            r[2].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[16].uw[0]));
            r[5].ud[0] = 1;
            if (r[2].ud[0] == r[5].ud[0])
            {
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[6] = {};
                if (call.callGuest(8, 0x1a0fe0, 0x1a15d8)) // CEditGround::SetRoadParts
                    return;
            L1a15d8:
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5] = {};
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x1a0fe0, 0x1a15f8)) // CEditGround::SetRoadParts
                    return;
            L1a15f8:
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x1a0fe0, 0x1a1618)) // CEditGround::SetRoadParts
                    return;
            L1a1618:
                r[4] = r[22];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                r[5] = {};
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a0fe0, 0x1a1638)) // CEditGround::SetRoadParts
                    return;
            }
        L1a1638:
            r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            word(call, r[23].uw[0]) = DC_MEMBER(CMapParts, partsNo, call.ram, r[3].uw[0] + 0x120);
            r[2].ud[0] = sx(DC_MEMBER(CMapParts, turns, call.ram, r[3].uw[0] + 0x128));
            word(call, r[30].uw[0]) = r[2].uw[0];
            r[4] = r[19];
            if (call.callGuest(8, 0x19a8c0, 0x1a1658)) // CMapParts::Initialize
                return;
        L1a1658:
            r[3].ud[0] = sx(0xffffffff);
            DC_MEMBER(CMapParts, index, call.ram, (r[18].uw[0] + r[22].uw[0]) + 0x118) = r[3].uw[0];
            r[2] = r[17];
        }
    L1a1668:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1a1290, 0x1a12e8, 0x1a1320, 0x1a1370, 0x1a13ac, 0x1a13c0, 0x1a13e8, 0x1a1400, 0x1a1410, 0x1a1434,
               0x1a1454, 0x1a14a8, 0x1a14dc, 0x1a1514, 0x1a154c, 0x1a156c, 0x1a158c, 0x1a15ac, 0x1a15d8, 0x1a15f8,
               0x1a1618, 0x1a1638, 0x1a1658);

    // CEditGround::GetAlt(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::GetAlt.
    DC_ROUTINE(0x1a1760, "GetAlt__11CEditGroundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a1790: goto L1a1790;
        case 0x1a17c4: goto L1a17c4;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x1a16b0, 0x1a1790)) // CEditGround::GetAreaCode
            return;
    L1a1790:
        if (sd(r[2].ud[0]) < 0)
        {
            f[0] = 0;
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[16].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16ddf0, 0x1a17c4)) // CEditArea::GetAlt
                return;
        }
    L1a17c4:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a1760, 0x1a1790, 0x1a17c4);

    // CEditGround::GetAlt_i(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::GetAlt_i.
    DC_ROUTINE(0x1a17f0, "GetAlt_i__11CEditGroundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a1820: goto L1a1820;
        case 0x1a1854: goto L1a1854;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x1a16b0, 0x1a1820)) // CEditGround::GetAreaCode
            return;
    L1a1820:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[16].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16de40, 0x1a1854)) // CEditArea::GetAlt_i
                return;
        }
    L1a1854:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a17f0, 0x1a1820, 0x1a1854);

    // CEditGround::GetPartsID(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID.
    DC_ROUTINE(0x1a18d0, "GetPartsID__11CEditGroundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a1900: goto L1a1900;
        case 0x1a1934: goto L1a1934;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x1a16b0, 0x1a1900)) // CEditGround::GetAreaCode
            return;
    L1a1900:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[16].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16ebe0, 0x1a1934)) // CEditArea::SearchPartsID
                return;
        }
    L1a1934:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a18d0, 0x1a1900, 0x1a1934);

    // CEditGround::GetParts(float, float, float): it calls CEditGround::GetPartsID.
    DC_ROUTINE(0x1a1960, "GetParts__11CEditGroundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a1978: goto L1a1978;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1a18d0, 0x1a1978)) // CEditGround::GetPartsID
            return;
    L1a1978:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx((r[2].uw[0] << 3) - r[2].uw[0]);
            r[2].ud[0] = sx((r[16].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5)) + 0x30);
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1a1960, 0x1a1978);

    // CEditGround::CheckEffect(): a leaf (no calls).
    DC_ROUTINE(0x1a19c0, "CheckEffect__11CEditGroundFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[2].ud[0] = sd(r[0].ud[0]) < sd(sx(DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00))) ? 1 : 0;
        return;
    }

    // CEditGround::SetBuildEffect(int): it calls CMapParts::GetPosition.
    DC_ROUTINE(0x1a19e0, "SetBuildEffect__11CEditGroundFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a1a68: goto L1a1a68;
        case 0x1a1aac: goto L1a1aac;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) < 0)
            goto L1a1a0c;
        r[3].ud[0] = sd(r[5].ud[0]) < 128 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L1a1a0c:
        }
        else
        {
            r[4].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
            r[4].ud[0] = sx((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[16].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[4].uw[0] + 0x148));
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04) = r[5].uw[0];
                r[2].ud[0] = 0xf;
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00) = r[2].uw[0];
                r[18].ud[0] = sx(r[4].uw[0] + 0x30);
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x19a7b0, 0x1a1a68)) // CMapParts::GetPosition
                    return;
            L1a1a68:
                r[17].ud[0] = sx(call.sp() + 0x44);
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                DC_MEMBER(CEditGround, effectTo, call.ram, r[1].uw[0] + 0x5f0c) = word(call, r[17].uw[0]);
                f[1] = word(call, r[17].uw[0]);
                r[2].ud[0] = 0x42480000;
                f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
                word(call, r[17].uw[0]) = f[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[18].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1a1aac))
                    return;
            L1a1aac:
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                DC_MEMBER(CEditGround, effectFrom, call.ram, r[1].uw[0] + 0x5f08) = word(call, r[17].uw[0]);
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                f[1] = DC_MEMBER(CEditGround, effectTo, call.ram, r[1].uw[0] + 0x5f0c);
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                f[1] = bozo::fsub(call.ctx, f[1], DC_MEMBER(CEditGround, effectFrom, call.ram, r[1].uw[0] + 0x5f08));
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                f[0] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00)));
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                DC_MEMBER(CEditGround, effectStep, call.ram, r[1].uw[0] + 0x5f10) = f[0];
            }
        }
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1a19e0, 0x1a1a68, 0x1a1aac);

    // CEditGround::EffectTask(): it calls CMapParts::GetPosition.
    DC_ROUTINE(0x1a1b20, "EffectTask__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a1c30: goto L1a1c30;
        case 0x1a1c88: goto L1a1c88;
        case 0x1a1ce8: goto L1a1ce8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[3].ud[0] = 0 + 0x1;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[4].ud[0] = sx(DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04));
        if (sd(r[4].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3] = {};
            }
        }
        r[3].ud[0] = 0 < (r[3].ud[0] & 0xff) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[3].ud[0] = sd(r[0].ud[0]) < sd(sx(DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00))) ? 1 : 0;
            r[3].ud[0] = r[3].ud[0] ^ 0x1;
        }
        r[3].ud[0] = 0 < (r[3].ud[0] & 0xff) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
            r[3].ud[0] = sd(sx(DC_MEMBER(CMapParts, index, call.ram, ((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[17].uw[0]) + 0x118))) < sd(r[0].ud[0]) ? 1 : 0;
        }
        r[3].ud[0] = r[3].ud[0] & 0xff;
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04) = r[3].uw[0];
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00) = r[3].uw[0];
        }
        else
        {
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00) - 0x1);
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00) = r[2].uw[0];
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04));
            r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[4].ud[0] = sx(r[2].uw[0] + 0x30);
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x19a7b0, 0x1a1c30)) // CMapParts::GetPosition
                return;
        L1a1c30:
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            f[1] = DC_MEMBER(CEditGround, effectStep, call.ram, r[1].uw[0] + 0x5f10);
            r[16].ud[0] = sx(call.sp() + 0x34);
            f[0] = bozo::fadd(call.ctx, word(call, r[16].uw[0]), f[1]);
            word(call, r[16].uw[0]) = f[0];
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04));
            r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[4].ud[0] = sx(r[2].uw[0] + 0x30);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[2].uw[0] + 0xd0) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x1a1c88))
                return;
        L1a1c88:
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                f[0] = DC_MEMBER(CEditGround, effectTo, call.ram, r[1].uw[0] + 0x5f0c);
                word(call, r[16].uw[0]) = f[0];
                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04));
                r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
                r[4].ud[0] = sx(r[2].uw[0] + 0x30);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[2].uw[0] + 0xd0) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1a1ce8))
                    return;
            }
        }
    L1a1ce8:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a1b20, 0x1a1c30, 0x1a1c88, 0x1a1ce8);

    // CEditGround::SetFocusParts(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID,
    // CheckDelete, CEditGround::GetPartsID.
    DC_ROUTINE(0x1a1d00, "SetFocusParts__11CEditGroundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a1d44: goto L1a1d44;
        case 0x1a1d7c: goto L1a1d7c;
        case 0x1a1dc4: goto L1a1dc4;
        case 0x1a1df0: goto L1a1df0;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, focusPart, call.ram, r[1].uw[0] + 0x5f14) = r[2].uw[0];
        if (call.callGuest(8, 0x1a16b0, 0x1a1d44)) // CEditGround::GetAreaCode
            return;
    L1a1d44:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[16].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[4] = r[17];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16ebe0, 0x1a1d7c)) // CEditArea::SearchPartsID
                return;
        L1a1d7c:
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a1e0c;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 3) - r[2].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            r[4] = r[17];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x1a5b20, 0x1a1dc4)) // CheckDelete
                return;
        L1a1dc4:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a1e0c;
            }
            r[4] = r[16];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x1a18d0, 0x1a1df0)) // CEditGround::GetPartsID
                return;
        L1a1df0:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, focusPart, call.ram, r[1].uw[0] + 0x5f14) = r[2].uw[0];
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, focusPart, call.ram, r[1].uw[0] + 0x5f14));
        }
    L1a1e0c:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a1d00, 0x1a1d44, 0x1a1d7c, 0x1a1dc4, 0x1a1df0);

    // CEditGround::EditAreaClip(CCamera *, float): it calls CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // CEditGround::GetAreaCode, sceVu0Normalize, sceVu0ScaleVector, sceVu0AddVector, sceVu0CopyVector and others.
    DC_ROUTINE(0x1a1e30, "EditAreaClip__11CEditGroundFP7CCameraf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a1e94: goto L1a1e94;
        case 0x1a1ea4: goto L1a1ea4;
        case 0x1a1eb8: goto L1a1eb8;
        case 0x1a1ed0: goto L1a1ed0;
        case 0x1a1eec: goto L1a1eec;
        case 0x1a1f00: goto L1a1f00;
        case 0x1a1f18: goto L1a1f18;
        case 0x1a1f2c: goto L1a1f2c;
        case 0x1a1f44: goto L1a1f44;
        case 0x1a1f54: goto L1a1f54;
        case 0x1a1f8c: goto L1a1f8c;
        case 0x1a1f98: goto L1a1f98;
        case 0x1a1fcc: goto L1a1fcc;
        case 0x1a1fd8: goto L1a1fd8;
        case 0x1a1fe8: goto L1a1fe8;
        case 0x1a2010: goto L1a2010;
        case 0x1a2038: goto L1a2038;
        case 0x1a2048: goto L1a2048;
        case 0x1a208c: goto L1a208c;
        case 0x1a20c8: goto L1a20c8;
        case 0x1a20e0: goto L1a20e0;
        case 0x1a20f4: goto L1a20f4;
        case 0x1a2104: goto L1a2104;
        case 0x1a2140: goto L1a2140;
        case 0x1a2154: goto L1a2154;
        case 0x1a2200: goto L1a2200;
        case 0x1a2274: goto L1a2274;
        case 0x1a234c: goto L1a234c;
        case 0x1a23c0: goto L1a23c0;
        case 0x1a1f64: goto L1a1f64;
        case 0x1a249c: goto L1a249c;
        case 0x1a24d0: goto L1a24d0;
        case 0x1a2448: goto L1a2448;
        case 0x1a260c: goto L1a260c;
        default: break;
        }
        call.open(0x170, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        r[17] = r[5];
        f[21] = f[12];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26ae50;
        r[5].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        if (r[17].ud[0] == 0)
            goto L1a1f34;
        r[4] = r[17];
        if (call.callGuest(8, 0x124670, 0x1a1e94)) // CCamera::GetPos
            return;
    L1a1e94:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x1246a0, 0x1a1ea4)) // CCamera::GetRef
            return;
    L1a1ea4:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1217b8, 0x1a1eb8)) // sceVu0SubVector
            return;
    L1a1eb8:
        r[4] = r[16];
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
        f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
        f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8);
        if (call.callGuest(8, 0x1a16b0, 0x1a1ed0)) // CEditGround::GetAreaCode
            return;
    L1a1ed0:
        if (sd(r[2].ud[0]) < 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x1217b8, 0x1a1eec)) // sceVu0SubVector
                return;
        L1a1eec:
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4) = 0;
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1a1f00)) // sceVu0Normalize
                return;
        L1a1f00:
            r[2].ud[0] = 0x43fa0000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5] = r[4];
            if (call.callGuest(8, 0x1217e8, 0x1a1f18)) // sceVu0ScaleVector
                return;
        L1a1f18:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x1217a0, 0x1a1f2c)) // sceVu0AddVector
                return;
        L1a1f2c:
            goto L1a1f54;
        L1a1f34:
            r[4] = r[5];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x121830, 0x1a1f44)) // sceVu0CopyVector
                return;
        L1a1f44:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x121830, 0x1a1f54)) // sceVu0CopyVector
                return;
        }
    L1a1f54:
        f[20] = 0;
        r[17] = {};
        goto L1a23f8;
    L1a1f64:
        r[20].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
        r[18].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
        if (r[18].ud[0] != 0)
        {
            r[19].ud[0] = sx(call.sp() + 0xa0);
            r[4] = r[18];
            r[5] = r[19];
            if (call.callGuest(8, 0x170150, 0x1a1f8c)) // CEditArea::GetOffset
                return;
        L1a1f8c:
            r[4] = r[18];
            if (call.callGuest(8, 0x170210, 0x1a1f98)) // CEditArea::GetUnitAlt
                return;
        L1a1f98:
            f[1] = bozo::fmul(call.ctx, 0x40000000u, f[0]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4), f[1]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = f[0];
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0xac) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[19];
            if (call.callGuest(8, 0x121830, 0x1a1fcc)) // sceVu0CopyVector
                return;
        L1a1fcc:
            r[4] = r[18];
            if (call.callGuest(8, 0x170200, 0x1a1fd8)) // CEditArea::GetUnitSize
                return;
        L1a1fd8:
            f[22] = f[0];
            r[4] = r[18];
            if (call.callGuest(8, 0x170170, 0x1a1fe8)) // CEditArea::GetWidth
                return;
        L1a1fe8:
            f[1] = bozo::fmul(call.ctx, f[22], bozo::ps2f::fromInt(r[2].uw[0]));
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(EditAreaClipFrame, box[0].x, call.ram, call.sp() + 0x90), f[1]);
            DC_MEMBER(EditAreaClipFrame, box[0].x, call.ram, call.sp() + 0x90) = f[0];
            r[4] = r[18];
            if (call.callGuest(8, 0x170210, 0x1a2010)) // CEditArea::GetUnitAlt
                return;
        L1a2010:
            r[2].ud[0] = 0x42000000;
            f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(EditAreaClipFrame, box[0].y, call.ram, call.sp() + 0x94), f[1]);
            DC_MEMBER(EditAreaClipFrame, box[0].y, call.ram, call.sp() + 0x94) = f[0];
            r[4] = r[18];
            if (call.callGuest(8, 0x170200, 0x1a2038)) // CEditArea::GetUnitSize
                return;
        L1a2038:
            f[22] = f[0];
            r[4] = r[18];
            if (call.callGuest(8, 0x170180, 0x1a2048)) // CEditArea::GetHeight
                return;
        L1a2048:
            f[1] = bozo::fmul(call.ctx, f[22], bozo::ps2f::fromInt(r[2].uw[0]));
            r[21].ud[0] = sx(call.sp() + 0x98);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(EditAreaClipFrame, box[0].z, call.ram, r[21].uw[0]), f[1]);
            DC_MEMBER(EditAreaClipFrame, box[0].z, call.ram, r[21].uw[0]) = f[0];
            r[3].ud[0] = 0xffffffffbf800000ull;
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[22].ud[0] = sx(r[2].uw[0] + 0xf0);
            DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = r[3].uw[0];
            r[18].ud[0] = sx(r[2].uw[0] + 0x100);
            DC_ELEMENT(EditAreaClipFrame, areaDots, call.ram, r[18].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x12ec80, 0x1a208c)) // MGClipBox
                return;
        L1a208c:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                DC_ELEMENT(CEditGround, areaShown, call.ram, r[3].uw[0] + 0x14) = 0;
            }
            else
            {
                r[3].ud[0] = 1;
                r[2].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                r[20].ud[0] = sx(r[2].uw[0] + 0x14);
                DC_ELEMENT(CEditGround, areaShown, call.ram, r[2].uw[0] + 0x14) = r[3].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x120);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6] = r[19];
                if (call.callGuest(8, 0x1217a0, 0x1a20c8)) // sceVu0AddVector
                    return;
            L1a20c8:
                r[2].ud[0] = 0x3f000000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x120);
                r[5] = r[4];
                if (call.callGuest(8, 0x1217e8, 0x1a20e0)) // sceVu0ScaleVector
                    return;
            L1a20e0:
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[6].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1217b8, 0x1a20f4)) // sceVu0SubVector
                    return;
            L1a20f4:
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x121620, 0x1a2104)) // sceVu0InnerProduct
                    return;
            L1a2104:
                DC_ELEMENT(EditAreaClipFrame, areaDots, call.ram, r[18].uw[0]) = f[0];
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a2130;
                }
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            L1a2130:
                r[4].ud[0] = sx(call.sp() + 0x150);
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121830, 0x1a2140)) // sceVu0CopyVector
                    return;
            L1a2140:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x154) = 0;
                r[4].ud[0] = sx(call.sp() + 0x160);
                r[5] = r[19];
                if (call.callGuest(8, 0x121830, 0x1a2154)) // sceVu0CopyVector
                    return;
            L1a2154:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x164) = 0;
                f[1] = DC_MEMBER(EditAreaClipFrame, box[0].x, call.ram, call.sp() + 0x90);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x130) = f[1];
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x134) = 0;
                f[3] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x138) = f[3];
                f[0] = DC_MEMBER(FVector, x, call.ram, r[19].uw[0]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140) = f[0];
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144) = 0;
                f[4] = DC_MEMBER(EditAreaClipFrame, box[0].z, call.ram, r[21].uw[0]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148) = f[4];
                r[3] = {};
                r[6] = {};
                f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1a21a0;
                }
                r[3].ud[0] = sx(0xffffffff);
            L1a21a0:
                {
                    const bool c = bozo::ps2f::le(f[2], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a21b4;
                }
                r[3].ud[0] = 1;
            L1a21b4:
                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[3]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1a21cc;
                }
                r[6].ud[0] = sx(0xffffffff);
            L1a21cc:
                {
                    const bool c = bozo::ps2f::le(f[1], f[4]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a21e0;
                }
                r[6].ud[0] = 1;
            L1a21e0:
                if (sd(r[3].ud[0]) < 0)
                {
                    if (sd(r[6].ud[0]) < 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5].ud[0] = sx(call.sp() + 0x160);
                        if (call.callGuest(8, 0x123590, 0x1a2200)) // DistVector
                            return;
                    L1a2200:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[0];
                        goto L1a23c4;
                    }
                }
                if (r[3].ud[0] == 0)
                {
                    if (sd(r[6].ud[0]) < 0)
                    {
                        f[1] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168));
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a2248;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L1a2248:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[1];
                        goto L1a23c4;
                    }
                }
                if (sd(r[3].ud[0]) > 0)
                {
                    if (sd(r[6].ud[0]) < 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5].ud[0] = sx(call.sp() + 0x130);
                        if (call.callGuest(8, 0x123590, 0x1a2274)) // DistVector
                            return;
                    L1a2274:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[0];
                        goto L1a23c4;
                    }
                }
                if (sd(r[3].ud[0]) < 0)
                {
                    if (r[6].ud[0] == 0)
                    {
                        f[1] = bozo::fsub(call.ctx, f[2], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160));
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a22bc;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L1a22bc:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[1];
                        goto L1a23c4;
                    }
                }
                if (r[3].ud[0] == 0)
                {
                    if (r[6].ud[0] == 0)
                    {
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = 0;
                        goto L1a23c4;
                    }
                }
                if (sd(r[3].ud[0]) > 0)
                {
                    if (r[6].ud[0] == 0)
                    {
                        f[1] = bozo::fsub(call.ctx, f[2], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x150));
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a2320;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L1a2320:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[1];
                        goto L1a23c4;
                    }
                }
                if (sd(r[3].ud[0]) < 0)
                {
                    if (sd(r[6].ud[0]) > 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5].ud[0] = sx(call.sp() + 0x140);
                        if (call.callGuest(8, 0x123590, 0x1a234c)) // DistVector
                            return;
                    L1a234c:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[0];
                        goto L1a23c4;
                    }
                }
                if (r[3].ud[0] == 0)
                {
                    if (sd(r[6].ud[0]) > 0)
                    {
                        f[1] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x158));
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a2394;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L1a2394:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[1];
                        goto L1a23c4;
                    }
                }
                if (sd(r[3].ud[0]) > 0)
                {
                    if (sd(r[6].ud[0]) > 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5].ud[0] = sx(call.sp() + 0x150);
                        if (call.callGuest(8, 0x123590, 0x1a23c0)) // DistVector
                            return;
                    L1a23c0:
                        DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]) = f[0];
                    }
                }
            L1a23c4:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[21], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a23f4;
                }
                f[0] = DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[22].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[21]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a23f4;
                }
                DC_ELEMENT(CEditGround, areaShown, call.ram, r[20].uw[0]) = 0;
            }
        L1a23f4:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1a23f8:
            r[3].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a1f64))
                    return;
                goto L1a1f64;
            }
        }
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1a2434;
        }
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c) = r[3].uw[0];
        goto L1a2694;
    L1a2434:
        r[17].ud[0] = sx(0xffffffff);
        r[7] = r[17];
        r[18] = {};
        goto L1a24d8;
    L1a2448:
        r[8].ud[0] = sx(r[18].uw[0] << 2);
        r[6].ud[0] = sx(r[8].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[6].uw[0] + 0x4));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areaShown, call.ram, r[6].uw[0] + 0x14));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[8].uw[0] + call.sp());
                f[12] = DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[3].uw[0] + 0xf0);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[12], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a24d4;
                }
                if (sd(r[17].ud[0]) < 0)
                {
                    r[17] = r[18];
                    if (call.callGuest(8, 0x1110b0, 0x1a249c)) // fptosi
                        return;
                L1a249c:
                    r[7] = r[2];
                    goto L1a24d4;
                }
                f[0] = bozo::ps2f::fromInt(r[7].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[12]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a24d4;
                }
                r[17] = r[18];
                if (call.callGuest(8, 0x1110b0, 0x1a24d0)) // fptosi
                    return;
            L1a24d0:
                r[7] = r[2];
            }
        L1a24d4:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1a24d8:
            r[3].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1a2448))
                    return;
                goto L1a2448;
            }
        }
        r[5].ud[0] = sx(DC_FIELD(CEditGround, town, call.ram, r[16].uw[0]));
        r[3].ud[0] = 2;
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[4].ud[0] = 1;
            if (r[5].ud[0] != r[4].ud[0])
            {
                goto L1a2694;
            }
            f[1] = DC_MEMBER(EditAreaClipFrame, areaDepths[0], call.ram, call.sp() + 0xf0);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1a253c;
            }
            r[3].ud[0] = sx(DC_FIELD(CEditGround, areaShown[2], call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_FIELD(CEditGround, areaShown[0], call.ram, r[16].uw[0]) = 0;
                DC_FIELD(CEditGround, areaShown[2], call.ram, r[16].uw[0]) = r[4].uw[0];
                goto L1a2550;
            L1a253c:
                r[3].ud[0] = sx(DC_FIELD(CEditGround, areaShown[0], call.ram, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(CEditGround, areaShown[0], call.ram, r[16].uw[0]) = r[4].uw[0];
                    DC_FIELD(CEditGround, areaShown[2], call.ram, r[16].uw[0]) = 0;
                }
            }
        L1a2550:
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[21], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1a25e8;
            }
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            f[1] = DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1a25a0;
            }
            r[3].ud[0] = 0x44960000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1a2694;
            }
        L1a25a0:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipX, call.ram, r[1].uw[0] + 0x5f20) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipY, call.ram, r[1].uw[0] + 0x5f24) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipZ, call.ram, r[1].uw[0] + 0x5f28) = f[0];
            r[3].ud[0] = 0x44960000;
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c) = r[3].uw[0];
            goto L1a2694;
        L1a25e8:
            r[3].ud[0] = 0xffffffffbf800000ull;
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c) = r[3].uw[0];
        }
        else
        {
            r[5] = {};
            goto L1a2688;
        L1a260c:
            r[6].ud[0] = sx(r[5].uw[0] << 2);
            r[4].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[4].uw[0] + 0x4));
            if (r[3].ud[0] != 0)
            {
                if (r[5].ud[0] == r[17].ud[0])
                {
                    r[3].ud[0] = 1;
                    DC_ELEMENT(CEditGround, areaShown, call.ram, r[4].uw[0] + 0x14) = r[3].uw[0];
                }
                else
                {
                    DC_ELEMENT(CEditGround, areaShown, call.ram, r[4].uw[0] + 0x14) = 0;
                }
                r[3].ud[0] = sx(r[6].uw[0] + call.sp());
                f[1] = DC_ELEMENT(EditAreaClipFrame, areaDepths, call.ram, r[3].uw[0] + 0xf0);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1a2684;
                }
                r[3].ud[0] = 0x44160000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1a2684;
                }
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                DC_ELEMENT(CEditGround, areaShown, call.ram, r[3].uw[0] + 0x14) = r[4].uw[0];
            L1a2684:
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1a2688:
                r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1a260c))
                        return;
                    goto L1a260c;
                }
            }
        }
    L1a2694:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x170, saves);
    }
    DC_RESUMES(0x1a1e30, 0x1a1e94, 0x1a1ea4, 0x1a1eb8, 0x1a1ed0, 0x1a1eec, 0x1a1f00, 0x1a1f18, 0x1a1f2c, 0x1a1f44,
               0x1a1f54, 0x1a1f8c, 0x1a1f98, 0x1a1fcc, 0x1a1fd8, 0x1a1fe8, 0x1a2010, 0x1a2038, 0x1a2048, 0x1a208c,
               0x1a20c8, 0x1a20e0, 0x1a20f4, 0x1a2104, 0x1a2140, 0x1a2154, 0x1a2200, 0x1a2274, 0x1a234c, 0x1a23c0,
               0x1a1f64, 0x1a249c, 0x1a24d0, 0x1a2448, 0x1a260c);

    // CEditGround::GetRandomPlanePos(float *, float (*)[4], int, float *): it calls CEditArea::GetWidth,
    // CEditArea::GetHeight, CEditArea::GetPartsID, CEditArea::GetPartsExtra, CEditArea::GetPos, CEditArea::GetAlt,
    // DistVector, CEditArea::GetAlt_i and others.
    DC_ROUTINE(0x1a26d0, "GetRandomPlanePos__11CEditGroundFPfPA4_fiPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a271c: goto L1a271c;
        case 0x1a2778: goto L1a2778;
        case 0x1a2788: goto L1a2788;
        case 0x1a27b8: goto L1a27b8;
        case 0x1a27d4: goto L1a27d4;
        case 0x1a2800: goto L1a2800;
        case 0x1a281c: goto L1a281c;
        case 0x1a2858: goto L1a2858;
        case 0x1a28a0: goto L1a28a0;
        case 0x1a2880: goto L1a2880;
        case 0x1a28f4: goto L1a28f4;
        case 0x1a27a4: goto L1a27a4;
        case 0x1a2798: goto L1a2798;
        case 0x1a2760: goto L1a2760;
        case 0x1a2984: goto L1a2984;
        case 0x1a29e0: goto L1a29e0;
        case 0x1a29ec: goto L1a29ec;
        case 0x1a2a20: goto L1a2a20;
        case 0x1a2a34: goto L1a2a34;
        default: break;
        }
        call.open(0x2120, saves);
        r[22] = r[4];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xe0) = r[5].uw[0];
        DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xd0) = r[6].uw[0];
        DC_MEMBER(ArgSpills, r7, call.ram, call.sp() + 0xcc) = r[7].uw[0];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xc0) = r[8].uw[0];
        r[16] = {};
        r[30] = {};
        r[17] = {};
    L1a271c:
        r[2].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, ((r[17].uw[0] << 2) + r[22].uw[0]) + 0x4));
        if (r[2].ud[0] != 0)
        {
            r[30].ud[0] = sx(r[30].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            if (call.checkpoint(32, 0x1a271c))
                return;
            goto L1a271c;
        }
        if (r[30].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[19] = {};
            goto L1a295c;
            for (;;)
            {
            L1a2760:
                r[2].ud[0] = sx((r[19].uw[0] << 2) + r[22].uw[0]);
                r[21].ud[0] = sx(r[2].uw[0] + 0x4);
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
                if (call.callGuest(8, 0x170170, 0x1a2778)) // CEditArea::GetWidth
                    return;
            L1a2778:
                DC_MEMBER(GetRandomPlanePosFrame, areaWidth, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                if (call.callGuest(8, 0x170180, 0x1a2788)) // CEditArea::GetHeight
                    return;
            L1a2788:
                DC_MEMBER(GetRandomPlanePosFrame, areaHeight, call.ram, call.sp() + 0xac) = r[2].uw[0];
                r[17].ud[0] = 2;
                goto L1a2944;
                for (;;)
                {
                L1a2798:
                    r[18].ud[0] = 2;
                    goto L1a292c;
                    for (;;)
                    {
                    L1a27a4:
                        r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                        r[5] = r[17];
                        r[6] = r[18];
                        if (call.callGuest(8, 0x16db50, 0x1a27b8)) // CEditArea::GetPartsID
                            return;
                    L1a27b8:
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                            r[5] = r[17];
                            r[6] = r[18];
                            if (call.callGuest(8, 0x16de90, 0x1a27d4)) // CEditArea::GetPartsExtra
                                return;
                        L1a27d4:
                            r[3].ud[0] = 1;
                            if (r[2].ud[0] != r[3].ud[0])
                                goto L1a2928;
                        }
                        r[23] = {};
                        r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x2100);
                        r[6] = r[17];
                        r[7] = {};
                        r[8] = r[18];
                        if (call.callGuest(8, 0x16d920, 0x1a2800)) // CEditArea::GetPos
                            return;
                    L1a2800:
                        f[0] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x2100);
                        DC_MEMBER(GetRandomPlanePosFrame, partPos.x, call.ram, call.sp() + 0x20f0) = f[0];
                        r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                        r[5] = r[17];
                        r[6] = r[18];
                        if (call.callGuest(8, 0x16dd60, 0x1a281c)) // CEditArea::GetAlt
                            return;
                    L1a281c:
                        DC_MEMBER(GetRandomPlanePosFrame, partPos.y, call.ram, call.sp() + 0x20f4) = f[0];
                        DC_MEMBER(GetRandomPlanePosFrame, partPos.z, call.ram, call.sp() + 0x20f8) = DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x2108);
                        r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xc0));
                        f[1] = word(call, r[2].uw[0] + 0xc);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a2874;
                        }
                        r[4] = r[2];
                        r[5].ud[0] = sx(call.sp() + 0x20f0);
                        if (call.callGuest(8, 0x123590, 0x1a2858)) // DistVector
                            return;
                    L1a2858:
                        r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xc0));
                        f[1] = word(call, r[2].uw[0] + 0xc);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1a2874;
                        }
                        r[23].ud[0] = 1;
                    L1a2874:
                        r[20] = {};
                        goto L1a28d0;
                        for (;;)
                        {
                        L1a2880:
                            DC_MEMBER(GetRandomPlanePosFrame, pointOffset, call.ram, call.sp() + 0xb0) = r[20].uw[0] << 4;
                            r[3].ud[0] = sx(DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xd0));
                            r[2].ud[0] = sx(DC_MEMBER(GetRandomPlanePosFrame, pointOffset, call.ram, call.sp() + 0xb0));
                            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x20f0);
                            if (call.callGuest(8, 0x123590, 0x1a28a0)) // DistVector
                                return;
                        L1a28a0:
                            r[3].ud[0] = sx(DC_MEMBER(GetRandomPlanePosFrame, pointOffset, call.ram, call.sp() + 0xb0));
                            r[2].ud[0] = sx(r[3].uw[0] + DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xd0));
                            f[1] = word(call, r[2].uw[0] + 0xc);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1a28cc;
                            }
                            r[23].ud[0] = 1;
                            goto L1a28e0;
                        L1a28cc:
                            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                        L1a28d0:
                            r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(DC_MEMBER(ArgSpills, r7, call.ram, call.sp() + 0xcc))) ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1a2880))
                                return;
                        }
                    L1a28e0:
                        r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[21].uw[0]));
                        r[5] = r[17];
                        r[6] = r[18];
                        if (call.callGuest(8, 0x16dce0, 0x1a28f4)) // CEditArea::GetAlt_i
                            return;
                    L1a28f4:
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[23].ud[0] = 1;
                        }
                        if (r[23].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(r[19].uw[0] << 16) | (r[17].ud[0] | sx(r[18].uw[0] << 8));
                            r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                            DC_ELEMENT(GetRandomPlanePosFrame, cells, call.ram, r[2].uw[0] + 0xf0) = r[3].uw[0];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        }
                    L1a2928:
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    L1a292c:
                        r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_MEMBER(GetRandomPlanePosFrame, areaHeight, call.ram, call.sp() + 0xac) - 0x2)) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1a27a4))
                            return;
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L1a2944:
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_MEMBER(GetRandomPlanePosFrame, areaWidth, call.ram, call.sp() + 0xa8) - 0x2)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1a2798))
                        return;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1a295c:
                r[2].ud[0] = sd(r[19].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a2760))
                    return;
            }
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L1a2a58;
            }
            if (call.callGuest(8, 0x1046f8, 0x1a2984)) // rand
                return;
        L1a2984:
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[16].uw[0]);
            if (r[16].ud[0] == 0)
            {
                call.ctx->pc = 0x1a2990; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->hi;
            r[3].ud[0] = sx(DC_ELEMENT(GetRandomPlanePosFrame, cells, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0xf0));
            r[16].ud[0] = r[3].ud[0] & 0xff;
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 8)) & 0xff;
            r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 16)) & 0xff;
            r[2].ud[0] = sx((r[19].uw[0] << 2) + r[22].uw[0]);
            r[18].ud[0] = sx(r[2].uw[0] + 0x4);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[5].ud[0] = sx(call.sp() + 0x2110);
            r[6] = r[16];
            r[7] = {};
            r[8] = r[17];
            if (call.callGuest(8, 0x16d920, 0x1a29e0)) // CEditArea::GetPos
                return;
        L1a29e0:
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            if (call.callGuest(8, 0x170200, 0x1a29ec)) // CEditArea::GetUnitSize
                return;
        L1a29ec:
            f[1] = bozo::fmul(call.ctx, 0x3f000000u, f[0]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x2110), f[1]);
            r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xe0));
            word(call, r[2].uw[0]) = f[0];
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[22].uw[0]));
            r[5] = r[16];
            r[6] = r[17];
            if (call.callGuest(8, 0x16dd60, 0x1a2a20)) // CEditArea::GetAlt
                return;
        L1a2a20:
            r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xe0));
            word(call, r[2].uw[0] + 0x4) = f[0];
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            if (call.callGuest(8, 0x170200, 0x1a2a34)) // CEditArea::GetUnitSize
                return;
        L1a2a34:
            f[1] = bozo::fmul(call.ctx, 0x3f000000u, f[0]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x2118), f[1]);
            word(call, DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xe0) + 0x8) = f[0];
            r[2].ud[0] = 1;
        }
    L1a2a58:
    out:
        call.close(0x2120, saves);
    }
    DC_RESUMES(0x1a26d0, 0x1a271c, 0x1a2778, 0x1a2788, 0x1a27b8, 0x1a27d4, 0x1a2800, 0x1a281c, 0x1a2858, 0x1a28a0,
               0x1a2880, 0x1a28f4, 0x1a27a4, 0x1a2798, 0x1a2760, 0x1a2984, 0x1a29e0, 0x1a29ec, 0x1a2a20, 0x1a2a34);

    // CEditGround::GetNearParts(CMapParts **, int, CBoxVu0 *, CBoxVu0 *): it calls CMapParts::CheckBox,
    // CMapParts::CheckBox2.
    DC_ROUTINE(0x1a2a90, "GetNearParts__11CEditGroundFPP9CMapPartsiP7CBoxVu0P7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1a2afc: goto L1a2afc;
        case 0x1a2ae0: goto L1a2ae0;
        case 0x1a2b9c: goto L1a2b9c;
        case 0x1a2b54: goto L1a2b54;
        default: break;
        }
        call.open(0x90, saves);
        r[23] = r[4];
        r[22] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[17] = {};
        r[18].ud[0] = sx(r[23].uw[0] + 0x30);
        r[16] = {};
        goto L1a2b30;
        for (;;)
        {
        L1a2ae0:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xe8));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4] = r[18];
                r[5] = r[20];
                if (call.callGuest(8, 0x19ad80, 0x1a2afc)) // CMapParts::CheckBox
                    return;
            L1a2afc:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2] = r[17];
                        goto L1a2bdc;
                    }
                    word(call, r[22].uw[0]) = r[18].uw[0];
                    r[22].ud[0] = sx(r[22].uw[0] + 0x4);
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x2a0);
        L1a2b30:
            r[2].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a2ae0))
                return;
        }
        if (r[19].ud[0] == 0)
        {
            r[19] = r[20];
        }
        r[16] = {};
        goto L1a2bcc;
        for (;;)
        {
        L1a2b54:
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[3].ud[0] = sx((((r[3].uw[0] << 2) - r[3].uw[0]) << 5) + r[23].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CMapParts, index, call.ram, r[1].uw[0] + 0x6028));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x5f40;
                r[18].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[4] = r[18];
                r[5] = r[19];
                if (call.callGuest(8, 0x19aec0, 0x1a2b9c)) // CMapParts::CheckBox2
                    return;
            L1a2b9c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2] = r[17];
                        goto L1a2bdc;
                    }
                    word(call, r[22].uw[0]) = r[18].uw[0];
                    r[22].ud[0] = sx(r[22].uw[0] + 0x4);
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a2bcc:
            r[2].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a2b54))
                return;
        }
        r[2] = r[17];
    L1a2bdc:
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1a2a90, 0x1a2afc, 0x1a2ae0, 0x1a2b9c, 0x1a2b54);

    // CEditGround::Clear(): it calls CMapParts::Initialize, CEditArea::Clear, CEditPartsInfo::Clear,
    // CEditPartsInfo::GetPartsInfo, CEditArea::GetPos, CEditGround::SetMapParts.
    DC_ROUTINE(0x1a5510, "Clear__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a5560: goto L1a5560;
        case 0x1a553c: goto L1a553c;
        case 0x1a5598: goto L1a5598;
        case 0x1a557c: goto L1a557c;
        case 0x1a5610: goto L1a5610;
        case 0x1a5638: goto L1a5638;
        case 0x1a566c: goto L1a566c;
        case 0x1a5694: goto L1a5694;
        case 0x1a56b0: goto L1a56b0;
        case 0x1a56d0: goto L1a56d0;
        case 0x1a56ec: goto L1a56ec;
        case 0x1a570c: goto L1a570c;
        case 0x1a5728: goto L1a5728;
        case 0x1a5748: goto L1a5748;
        case 0x1a5764: goto L1a5764;
        case 0x1a5784: goto L1a5784;
        case 0x1a57a0: goto L1a57a0;
        case 0x1a57c0: goto L1a57c0;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1a5564;
        for (;;)
        {
        L1a553c:
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[4].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x19a8c0, 0x1a5560)) // CMapParts::Initialize
                return;
        L1a5560:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a5564:
            r[3].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a553c))
                return;
        }
        r[16] = {};
        goto L1a55a8;
        for (;;)
        {
        L1a557c:
            r[18].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x16ffc0, 0x1a5598)) // CEditArea::Clear
                    return;
            }
        L1a5598:
            r[4].ud[0] = 1;
            r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
            DC_ELEMENT(CEditGround, areaShown, call.ram, r[3].uw[0] + 0x14) = r[4].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a55a8:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a557c))
                return;
        }
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, effectTime, call.ram, r[1].uw[0] + 0x5f00) = r[3].uw[0];
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, effectPart, call.ram, r[1].uw[0] + 0x5f04) = r[3].uw[0];
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, effectFrom, call.ram, r[1].uw[0] + 0x5f08) = 0;
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, effectTo, call.ram, r[1].uw[0] + 0x5f0c) = 0;
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, effectStep, call.ram, r[1].uw[0] + 0x5f10) = 0;
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x19a280, 0x1a5610)) // CEditPartsInfo::Clear
                return;
        }
    L1a5610:
        r[4].ud[0] = sx(DC_FIELD(CEditGround, town, call.ram, r[17].uw[0]));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x199fd0, 0x1a5638)) // CEditPartsInfo::GetPartsInfo
                return;
        L1a5638:
            r[16] = r[2];
            r[18].ud[0] = sx(DC_FIELD(EditPartRecord, inUse, call.ram, r[2].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[2].uw[0]) + 0x6);
            DC_FIELD(EditPartRecord, totalCount, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(EditPartRecord, inUse, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = 5;
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x16d920, 0x1a566c)) // CEditArea::GetPos
                return;
        L1a566c:
            r[20].ud[0] = sx(call.sp() + 0x64);
            r[19].ud[0] = sx(call.sp() + 0x68);
            r[4] = r[17];
            r[5].ud[0] = 0x10;
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[20].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x1a0470, 0x1a5694)) // CEditGround::SetMapParts
                return;
        L1a5694:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = 2;
            r[7] = {};
            r[8].ud[0] = 7;
            if (call.callGuest(8, 0x16d920, 0x1a56b0)) // CEditArea::GetPos
                return;
        L1a56b0:
            r[4] = r[17];
            r[5].ud[0] = 0x10;
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[20].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x1a0470, 0x1a56d0)) // CEditGround::SetMapParts
                return;
        L1a56d0:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[1], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = 3;
            r[7] = {};
            r[8].ud[0] = 5;
            if (call.callGuest(8, 0x16d920, 0x1a56ec)) // CEditArea::GetPos
                return;
        L1a56ec:
            r[4] = r[17];
            r[5].ud[0] = 0x10;
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[20].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x1a0470, 0x1a570c)) // CEditGround::SetMapParts
                return;
        L1a570c:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[1], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = 0xb;
            r[7] = {};
            r[8].ud[0] = 3;
            if (call.callGuest(8, 0x16d920, 0x1a5728)) // CEditArea::GetPos
                return;
        L1a5728:
            r[4] = r[17];
            r[5].ud[0] = 0x10;
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[20].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x1a0470, 0x1a5748)) // CEditGround::SetMapParts
                return;
        L1a5748:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[2], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = 4;
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x16d920, 0x1a5764)) // CEditArea::GetPos
                return;
        L1a5764:
            r[4] = r[17];
            r[5].ud[0] = 0x10;
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[20].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x1a0470, 0x1a5784)) // CEditGround::SetMapParts
                return;
        L1a5784:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[2], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = 3;
            r[7] = {};
            r[8].ud[0] = 7;
            if (call.callGuest(8, 0x16d920, 0x1a57a0)) // CEditArea::GetPos
                return;
        L1a57a0:
            r[4] = r[17];
            r[5].ud[0] = 0x10;
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[20].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[19].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x1a0470, 0x1a57c0)) // CEditGround::SetMapParts
                return;
        L1a57c0:
            DC_FIELD(EditPartRecord, placedCount, call.ram, r[16].uw[0]) = 0;
            r[3].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[16].uw[0]) - 0x6);
            DC_FIELD(EditPartRecord, totalCount, call.ram, r[16].uw[0]) = r[3].uw[0];
            DC_FIELD(EditPartRecord, inUse, call.ram, r[16].uw[0]) = r[18].uw[0];
        }
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1a5510, 0x1a5560, 0x1a553c, 0x1a5598, 0x1a557c, 0x1a5610, 0x1a5638, 0x1a566c, 0x1a5694, 0x1a56b0,
               0x1a56d0, 0x1a56ec, 0x1a570c, 0x1a5728, 0x1a5748, 0x1a5764, 0x1a5784, 0x1a57a0, 0x1a57c0);

    // CEditGround::Initialize(): it calls CMapParts::Initialize, CEditGround::Clear.
    DC_ROUTINE(0x1a5800, "Initialize__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a5854: goto L1a5854;
        case 0x1a58b0: goto L1a58b0;
        case 0x1a5884: goto L1a5884;
        case 0x1a58cc: goto L1a58cc;
        case 0x1a58f8: goto L1a58f8;
        case 0x1a5938: goto L1a5938;
        case 0x1a5980: goto L1a5980;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        DC_FIELD(CEditGround, town, call.ram, r[4].uw[0]) = 0;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30) = 0;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34) = 0;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38) = 0;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030) = 0;
        r[4] = {};
        goto L1a586c;
        for (;;)
        {
        L1a5854:
            r[3].ud[0] = sx((r[4].uw[0] << 2) + r[17].uw[0]);
            DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4) = 0;
            r[2].ud[0] = 1;
            DC_ELEMENT(CEditGround, areaShown, call.ram, r[3].uw[0] + 0x14) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1a586c:
            r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a5854))
                return;
        }
        r[16] = {};
        goto L1a58b4;
        for (;;)
        {
        L1a5884:
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x5f40;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            if (call.callGuest(8, 0x19a8c0, 0x1a58b0)) // CMapParts::Initialize
                return;
        L1a58b0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a58b4:
            r[2].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a5884))
                return;
        }
        r[16] = {};
        goto L1a58e4;
        for (;;)
        {
        L1a58cc:
            r[2].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, word20740, call.ram, r[1].uw[0] + 0x740) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a58e4:
            if (sd(r[16].ud[0]) > 0)
                break;
            if (call.checkpoint(32, 0x1a58cc))
                return;
        }
        r[16] = {};
        goto L1a5920;
        for (;;)
        {
        L1a58f8:
            r[2].ud[0] = sx((((((r[16].uw[0] << 4) - r[16].uw[0]) << 2) - r[16].uw[0]) << 4) + r[17].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, waters[0].on, call.ram, r[1].uw[0] + 0x5060) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a5920:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a58f8))
                return;
        }
        r[16] = {};
        goto L1a5950;
        for (;;)
        {
        L1a5938:
            r[2].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, peoplePoints[0], call.ram, r[1].uw[0] + 0x758) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a5950:
            r[2].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a5938))
                return;
        }
        r[1].ud[0] = sx(r[17].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, peoplePointCount, call.ram, r[1].uw[0] + 0x958) = 0;
        r[1].ud[0] = sx(r[17].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, waterOff, call.ram, r[1].uw[0] + 0x95c) = 0;
        r[4] = r[17];
        if (call.callGuest(8, 0x1a5510, 0x1a5980)) // CEditGround::Clear
            return;
    L1a5980:
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c) = r[3].uw[0];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a5800, 0x1a5854, 0x1a58b0, 0x1a5884, 0x1a58cc, 0x1a58f8, 0x1a5938, 0x1a5980);

    // CEditGround::RemakeGrid(): a leaf (no calls).
    DC_ROUTINE(0x1a59b0, "RemakeGrid__11CEditGroundFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1a59bc: goto L1a59bc;
        default: break;
        }
        r[5] = {};
        goto L1a59dc;
        for (;;)
        {
        L1a59bc:
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            r[6].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[6].ud[0] != 0)
            {
                r[3].ud[0] = 1;
                DC_FIELD(CEditArea, gridChanged, call.ram, r[6].uw[0]) = r[3].uw[0];
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1a59dc:
            r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a59bc))
                return;
        }
        return;
    }
    DC_RESUMES(0x1a59b0, 0x1a59bc);

    // CheckDelete(CEditArea *, CMapParts *, float, float, float): it calls CEditArea::GetPos, CEditArea::GetMapNo,
    // CEditArea::GetAreaID.
    DC_ROUTINE(0x1a5b20, "CheckDelete__FP9CEditAreaP9CMapPartsfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1a5b4c: goto L1a5b4c;
        case 0x1a5b64: goto L1a5b64;
        case 0x1a5b90: goto L1a5b90;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x16d880, 0x1a5b4c)) // CEditArea::GetPos
            return;
    L1a5b4c:
        r[16].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x50));
        r[17].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x58));
        r[18].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[18].uw[0]));
        r[4] = r[19];
        if (call.callGuest(8, 0x1700f0, 0x1a5b64)) // CEditArea::GetMapNo
            return;
    L1a5b64:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = 3;
            if (r[18].ud[0] != r[2].ud[0])
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x170100, 0x1a5b90)) // CEditArea::GetAreaID
                    return;
            L1a5b90:
                r[3].ud[0] = 2;
                if (r[2].ud[0] == r[3].ud[0])
                    goto L1a5c44;
                r[3].ud[0] = 1;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    if (r[2].ud[0] != 0)
                    {
                        goto L1a5c88;
                    }
                    r[2].ud[0] = 5;
                    if (r[16].ud[0] == r[2].ud[0])
                    {
                        if (r[17].ud[0] == 0)
                        {
                            r[2] = r[3];
                            goto L1a5c8c;
                        }
                    }
                    r[2].ud[0] = 2;
                    if (r[16].ud[0] != r[2].ud[0])
                        goto L1a5c88;
                    r[2].ud[0] = 7;
                    if (r[17].ud[0] != r[2].ud[0])
                        goto L1a5c88;
                    r[2].ud[0] = 1;
                    goto L1a5c8c;
                }
                r[2].ud[0] = 3;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    if (r[17].ud[0] == r[2].ud[0])
                    {
                        r[2] = r[3];
                        goto L1a5c8c;
                    }
                }
                r[2].ud[0] = 0xb;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[17].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        goto L1a5c8c;
                    L1a5c44:
                        r[2].ud[0] = 4;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            if (r[17].ud[0] == 0)
                            {
                                r[2].ud[0] = 1;
                                goto L1a5c8c;
                            }
                        }
                        r[2].ud[0] = 3;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 7;
                            if (r[17].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 1;
                                goto L1a5c8c;
                            }
                        }
                    }
                }
            }
        }
    L1a5c88:
        r[2] = {};
    L1a5c8c:
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1a5b20, 0x1a5b4c, 0x1a5b64, 0x1a5b90);

    // CPartsCursor::Draw(float *, int, int): it calls sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation,
    // CFrame::SetScale, MGDraw.
    DC_ROUTINE(0x1a5cb0, "Draw__12CPartsCursorFPfii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a5cfc: goto L1a5cfc;
        case 0x1a5d94: goto L1a5d94;
        case 0x1a5ef0: goto L1a5ef0;
        case 0x1a5f1c: goto L1a5f1c;
        case 0x1a5f40: goto L1a5f40;
        case 0x1a5f4c: goto L1a5f4c;
        case 0x1a5db8: goto L1a5db8;
        case 0x1a5da0: goto L1a5da0;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[17] = r[6];
        r[16] = r[7];
        r[18].ud[0] = sx(r[6].uw[0] << 1);
        r[19].ud[0] = sx(r[7].uw[0] << 1);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x1a5cfc)) // sceVu0CopyVector
            return;
    L1a5cfc:
        f[0] = bozo::fmul(call.ctx, DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0]), bozo::ps2f::fromInt(r[17].uw[0]));
        f[2] = 0x3f000000;
        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0), f[1]);
        f[0] = bozo::fmul(call.ctx, DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0]), bozo::ps2f::fromInt(r[16].uw[0]));
        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
        r[23].ud[0] = sx(call.sp() + 0xb8);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[23].uw[0]), f[1]);
        r[2].ud[0] = 0x3e800000;
        f[2] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
        f[0] = bozo::fadd(call.ctx, f[0], bozo::fmul(call.ctx, f[2], DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0])));
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = f[0];
        f[1] = bozo::fmul(call.ctx, f[2], DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0]));
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[23].uw[0]), f[1]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x1a5d94)) // sceVu0CopyVector
            return;
    L1a5d94:
        r[16] = {};
        goto L1a5f98;
        for (;;)
        {
        L1a5da0:
            f[0] = DC_MEMBER(FVector, z, call.ram, r[23].uw[0]);
            r[30].ud[0] = sx(call.sp() + 0xa8);
            DC_MEMBER(FVector, z, call.ram, r[30].uw[0]) = f[0];
            r[17] = {};
            goto L1a5f6c;
            for (;;)
            {
            L1a5db8:
                r[3].ud[0] = 2;
                r[20] = {};
                if (r[16].ud[0] == 0)
                {
                    if (r[17].ud[0] == 0)
                    {
                        r[3] = {};
                    }
                }
                if (sd(r[16].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] - 0x1);
                    r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (r[17].ud[0] == 0)
                        {
                            r[3].ud[0] = 1;
                            r[20].ud[0] = 2;
                        }
                    }
                }
                r[2].ud[0] = sx(r[18].uw[0] - 0x1);
                if (r[16].ud[0] == r[2].ud[0])
                {
                    if (r[17].ud[0] == 0)
                    {
                        r[3] = {};
                        r[20].ud[0] = sx(0xffffffff);
                    }
                }
                r[2].ud[0] = sx(r[18].uw[0] - 0x1);
                if (r[16].ud[0] == r[2].ud[0])
                {
                    if (sd(r[17].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = 1;
                            r[20] = r[3];
                        }
                    }
                }
                r[2].ud[0] = sx(r[18].uw[0] - 0x1);
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                    if (r[17].ud[0] == r[2].ud[0])
                    {
                        r[3] = {};
                        r[20].ud[0] = 2;
                    }
                }
                if (sd(r[16].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] - 0x1);
                    r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = 1;
                            r[20] = {};
                        }
                    }
                }
                if (r[16].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                    if (r[17].ud[0] == r[2].ud[0])
                    {
                        r[3] = {};
                        r[20].ud[0] = 1;
                    }
                }
                if (r[16].ud[0] == 0)
                {
                    if (sd(r[17].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = 1;
                            r[20].ud[0] = sx(0xffffffff);
                        }
                    }
                }
                r[2].ud[0] = sx((r[3].uw[0] << 2) + r[21].uw[0]);
                r[22].ud[0] = sx(r[2].uw[0] + 0x8);
                r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x127ee0, 0x1a5ef0)) // CFrame::SetPosition
                    return;
            L1a5ef0:
                f[1] = bozo::ps2f::fromInt(r[20].uw[0]);
                f[0] = gpWord(call, -0x7f38);
                f[13] = bozo::fmul(call.ctx, f[0], f[1]);
                f[12] = 0;
                f[14] = f[12];
                r[4].ud[0] = sx(word(call, r[22].uw[0]));
                if (call.callGuest(8, 0x128dc0, 0x1a5f1c)) // CFrame::SetRotation
                    return;
            L1a5f1c:
                r[2].ud[0] = 0x42c80000;
                f[1] = r[2].uw[0];
                f[0] = DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0]);
                f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
                r[4].ud[0] = sx(word(call, r[22].uw[0]));
                f[13] = f[12];
                f[14] = f[12];
                if (call.callGuest(8, 0x127f50, 0x1a5f40)) // CFrame::SetScale
                    return;
            L1a5f40:
                r[4].ud[0] = sx(word(call, r[22].uw[0]));
                if (call.callGuest(8, 0x12ed80, 0x1a5f4c)) // MGDraw
                    return;
            L1a5f4c:
                r[3].ud[0] = 0x3f000000;
                f[1] = bozo::fmul(call.ctx, r[3].uw[0], DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0]));
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[1]);
                DC_MEMBER(FVector, z, call.ram, r[30].uw[0]) = f[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1a5f6c:
                r[3].ud[0] = sd(r[17].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a5db8))
                    return;
            }
            r[3].ud[0] = 0x3f000000;
            f[1] = bozo::fmul(call.ctx, r[3].uw[0], DC_FIELD(CPartsCursor, unitSize, call.ram, r[21].uw[0]));
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0), f[1]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a5f98:
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a5da0))
                return;
        }
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1a5cb0, 0x1a5cfc, 0x1a5d94, 0x1a5ef0, 0x1a5f1c, 0x1a5f40, 0x1a5f4c, 0x1a5db8, 0x1a5da0);

    // CEditGround::RequestCheck(): it calls memset, CEditGround::NornRequest, CEditGround::MatatagiRequest,
    // CEditGround::QueensRequest, CEditGround::MuskaRequest, CEditGround::YellowRequest, CEditPartsInfo::CheckComplete.
    DC_ROUTINE(0x1a5fe0, "RequestCheck__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6008: goto L1a6008;
        case 0x1a6018: goto L1a6018;
        case 0x1a6054: goto L1a6054;
        case 0x1a6108: goto L1a6108;
        case 0x1a6120: goto L1a6120;
        case 0x1a6138: goto L1a6138;
        case 0x1a6150: goto L1a6150;
        case 0x1a6168: goto L1a6168;
        case 0x1a618c: goto L1a618c;
        case 0x1a6174: goto L1a6174;
        default: break;
        }
        call.open(0x1890, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = {};
        r[6].ud[0] = 0x1800;
        if (call.callGuest(8, 0x103568, 0x1a6008)) // memset
            return;
    L1a6008:
        r[7].ud[0] = sx(r[17].uw[0] + 0x30);
        r[16] = {};
        goto L1a603c;
        for (;;)
        {
        L1a6018:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            DC_ELEMENT(RequestCheckFrame, counts, call.ram, (r[4].uw[0] + call.sp()) + 0x1830) = 0;
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[3].ud[0] = sx(r[4].uw[0] + DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            word(call, r[3].uw[0] + 0x4) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a603c:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a6018))
                return;
        }
        r[16] = {};
        goto L1a60a8;
        for (;;)
        {
        L1a6054:
            r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[7].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[4].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[7].uw[0]));
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[6].ud[0] = sx((r[4].uw[0] << 8) + call.sp());
                        r[5].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                        r[4].ud[0] = sx(DC_ELEMENT(RequestCheckFrame, counts, call.ram, r[5].uw[0] + 0x1830));
                        DC_ELEMENT(RequestCheckFrame, counts, call.ram, r[5].uw[0] + 0x1830) = r[4].uw[0] + 0x1;
                        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[6].uw[0]);
                        DC_ELEMENT(RequestCheckFrame, partsByNo, call.ram, r[3].uw[0] + 0x30) = r[7].uw[0];
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[7].ud[0] = sx(r[7].uw[0] + 0x2a0);
        L1a60a8:
            r[3].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a6054))
                return;
        }
        r[4].ud[0] = sx(DC_FIELD(CEditGround, town, call.ram, r[17].uw[0]));
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 3;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        if (r[4].ud[0] != 0)
                        {
                            goto L1a6168;
                        }
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x30);
                        if (call.callGuest(8, 0x1a69c0, 0x1a6108)) // CEditGround::NornRequest
                            return;
                    L1a6108:
                        goto L1a6168;
                    }
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    if (call.callGuest(8, 0x1a6d90, 0x1a6120)) // CEditGround::MatatagiRequest
                        return;
                L1a6120:
                    goto L1a6168;
                }
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1a73f0, 0x1a6138)) // CEditGround::QueensRequest
                    return;
            L1a6138:
                goto L1a6168;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x1a7920, 0x1a6150)) // CEditGround::MuskaRequest
                return;
        L1a6150:
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x1a7f40, 0x1a6168)) // CEditGround::YellowRequest
                return;
        }
    L1a6168:
        r[16] = {};
        goto L1a61b0;
        for (;;)
        {
        L1a6174:
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            r[5] = r[16];
            if (call.callGuest(8, 0x19a020, 0x1a618c)) // CEditPartsInfo::CheckComplete
                return;
        L1a618c:
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                r[3].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                DC_ELEMENT(EditPartsInfo, requests, call.ram, r[3].uw[0] + 0x4) = 0;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a61b0:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a6174))
                return;
        }
    out:
        call.close(0x1890, saves);
    }
    DC_RESUMES(0x1a5fe0, 0x1a6008, 0x1a6018, 0x1a6054, 0x1a6108, 0x1a6120, 0x1a6138, 0x1a6150, 0x1a6168, 0x1a618c,
               0x1a6174);

    // CEditGround::MatatagiRequest(CMapParts (**)[64]): it calls CEditArea::ChainWorkClear, CEditArea::CheckRiverChain,
    // CEditGround::CheckPartsRect, CEditGround::GetRectParts, CEditArea::GetPartsRect, CMapParts::GetPosition,
    // CEditGround::GetAlt_i.
    DC_ROUTINE(0x1a6d90, "MatatagiRequest__11CEditGroundFPA64_P9CMapParts", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6df4: goto L1a6df4;
        case 0x1a6e10: goto L1a6e10;
        case 0x1a6e20: goto L1a6e20;
        case 0x1a6e3c: goto L1a6e3c;
        case 0x1a6e4c: goto L1a6e4c;
        case 0x1a6e68: goto L1a6e68;
        case 0x1a6ec4: goto L1a6ec4;
        case 0x1a6f0c: goto L1a6f0c;
        case 0x1a6f5c: goto L1a6f5c;
        case 0x1a6f84: goto L1a6f84;
        case 0x1a6f94: goto L1a6f94;
        case 0x1a7038: goto L1a7038;
        case 0x1a7058: goto L1a7058;
        case 0x1a708c: goto L1a708c;
        case 0x1a70c0: goto L1a70c0;
        case 0x1a7110: goto L1a7110;
        case 0x1a712c: goto L1a712c;
        case 0x1a7188: goto L1a7188;
        case 0x1a71bc: goto L1a71bc;
        case 0x1a71d4: goto L1a71d4;
        case 0x1a7230: goto L1a7230;
        case 0x1a724c: goto L1a724c;
        case 0x1a7280: goto L1a7280;
        case 0x1a7298: goto L1a7298;
        case 0x1a72e8: goto L1a72e8;
        case 0x1a7310: goto L1a7310;
        case 0x1a7320: goto L1a7320;
        default: break;
        }
        call.open(0x8e0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = 0xa;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
        DC_FIELD(EditPartsInfo, goalCount, call.ram, r[3].uw[0]) = r[5].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[4].uw[0]));
        if (r[4].ud[0] == 0)
            goto L1a6de4;
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[1], call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1a6de4;
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[2], call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L1a6de4:
        }
        else
        {
            if (call.callGuest(8, 0x16fca0, 0x1a6df4)) // CEditArea::ChainWorkClear
                return;
        L1a6df4:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[17].uw[0]));
            r[5].ud[0] = 5;
            r[6] = {};
            r[7].ud[0] = 2;
            r[8].ud[0] = 7;
            if (call.callGuest(8, 0x16fd00, 0x1a6e10)) // CEditArea::CheckRiverChain
                return;
        L1a6e10:
            r[18] = r[2];
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[1], call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x16fca0, 0x1a6e20)) // CEditArea::ChainWorkClear
                return;
        L1a6e20:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[1], call.ram, r[17].uw[0]));
            r[5].ud[0] = 3;
            r[6].ud[0] = 5;
            r[7].ud[0] = 0xb;
            r[8] = r[5];
            if (call.callGuest(8, 0x16fd00, 0x1a6e3c)) // CEditArea::CheckRiverChain
                return;
        L1a6e3c:
            r[18].ud[0] = r[18].ud[0] & r[2].ud[0];
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[2], call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x16fca0, 0x1a6e4c)) // CEditArea::ChainWorkClear
                return;
        L1a6e4c:
            r[4].ud[0] = sx(DC_FIELD(CEditGround, areas[2], call.ram, r[17].uw[0]));
            r[5].ud[0] = 4;
            r[6] = {};
            r[7].ud[0] = 3;
            r[8].ud[0] = 7;
            if (call.callGuest(8, 0x16fd00, 0x1a6e68)) // CEditArea::CheckRiverChain
                return;
        L1a6e68:
            r[18].ud[0] = r[18].ud[0] & r[2].ud[0];
            if (r[18].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                DC_FIELD(EditPartsInfo, requests[16], call.ram, r[3].uw[0]) = r[4].uw[0];
            }
            r[3].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x8b0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x8b4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x8b8) = 4;
                r[2].ud[0] = 1;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8bc) = r[2].uw[0];
                r[4] = r[17];
                r[5] = {};
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x8b0);
                if (call.callGuest(8, 0x1a61e0, 0x1a6ec4)) // CEditGround::CheckPartsRect
                    return;
            L1a6ec4:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[0], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x8c0) = 0;
                r[2].ud[0] = 5;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x8c4) = r[2].uw[0];
                r[6].ud[0] = 1;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x8c8) = r[6].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8cc) = r[6].uw[0];
                r[4] = r[17];
                r[5] = {};
                r[7].ud[0] = sx(call.sp() + 0x8c0);
                if (call.callGuest(8, 0x1a61e0, 0x1a6f0c)) // CEditGround::CheckPartsRect
                    return;
            L1a6f0c:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[0], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x44c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x448) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x444) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x440) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x440);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                r[7].ud[0] = 1;
                if (call.callGuest(8, 0x1a62c0, 0x1a6f5c)) // CEditGround::GetRectParts
                    return;
            L1a6f5c:
                r[2].ud[0] = sx((DC_FIELD(CMapParts, areaNo, call.ram, DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100)) << 2) + r[17].uw[0]);
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
                r[5].ud[0] = sx(call.sp() + 0x440);
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7].ud[0] = 0x100;
                if (call.callGuest(8, 0x16fb50, 0x1a6f84)) // CEditArea::GetPartsRect
                    return;
            L1a6f84:
                r[5] = {};
                r[6] = {};
                goto L1a6ff8;
                for (;;)
                {
                L1a6f94:
                    r[4].ud[0] = sx(DC_ELEMENT(MatatagiRequestFrame, parts, call.ram, ((r[6].uw[0] << 2) + call.sp()) + 0x40));
                    r[4].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
                    r[4].ud[0] = sx(DC_MEMBER(CMapParts, partsNo, call.ram, ((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[17].uw[0]) + 0x120));
                    r[3].ud[0] = 0xf;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[1], call.ram, r[3].uw[0]) = r[4].uw[0];
                        goto L1a7004;
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1a6ff8:
                    r[3].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1a6f94))
                        return;
                }
            }
        L1a7004:
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x45c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x458) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x454) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x450) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x450);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
                r[7].ud[0] = 3;
                if (call.callGuest(8, 0x1a62c0, 0x1a7038)) // CEditGround::GetRectParts
                    return;
            L1a7038:
                r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
                r[18].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                r[4] = r[17];
                r[5].ud[0] = 0xb;
                r[6] = r[18];
                r[7].ud[0] = sx(call.sp() + 0x450);
                if (call.callGuest(8, 0x1a61e0, 0x1a7058)) // CEditGround::CheckPartsRect
                    return;
            L1a7058:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[2], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
                r[4] = r[17];
                r[5].ud[0] = 0xc;
                r[6] = r[18];
                r[7].ud[0] = sx(call.sp() + 0x450);
                if (call.callGuest(8, 0x1a61e0, 0x1a708c)) // CEditGround::CheckPartsRect
                    return;
            L1a708c:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[2], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
                r[4] = r[17];
                r[5].ud[0] = 0xd;
                r[6] = r[18];
                r[7].ud[0] = sx(call.sp() + 0x450);
                if (call.callGuest(8, 0x1a61e0, 0x1a70c0)) // CEditGround::CheckPartsRect
                    return;
            L1a70c0:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[2], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x46c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x468) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x464) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x460) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x460);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                r[7].ud[0] = 4;
                if (call.callGuest(8, 0x1a62c0, 0x1a7110)) // CEditGround::GetRectParts
                    return;
            L1a7110:
                r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                r[4] = r[17];
                r[5].ud[0] = 0xe;
                r[7].ud[0] = sx(call.sp() + 0x460);
                if (call.callGuest(8, 0x1a61e0, 0x1a712c)) // CEditGround::CheckPartsRect
                    return;
            L1a712c:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[3], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x400));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x8d0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x8d4) = 5;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x8d8) = 7;
                r[2].ud[0] = 3;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8dc) = r[2].uw[0];
                r[4] = r[17];
                r[5].ud[0] = 4;
                r[6].ud[0] = 2;
                r[7].ud[0] = sx(call.sp() + 0x8d0);
                if (call.callGuest(8, 0x1a61e0, 0x1a7188)) // CEditGround::CheckPartsRect
                    return;
            L1a7188:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[4], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x500));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x470);
                if (call.callGuest(8, 0x19a7b0, 0x1a71bc)) // CMapParts::GetPosition
                    return;
            L1a71bc:
                r[4] = r[17];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x470);
                f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x474);
                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x478);
                if (call.callGuest(8, 0x1a17f0, 0x1a71d4)) // CEditGround::GetAlt_i
                    return;
            L1a71d4:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[5], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x48c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x488) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x484) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x480) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x480);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                    r[7].ud[0] = 3;
                    if (call.callGuest(8, 0x1a62c0, 0x1a7230)) // CEditGround::GetRectParts
                        return;
                L1a7230:
                    r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                    r[4] = r[17];
                    r[5].ud[0] = 6;
                    r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                    r[7].ud[0] = sx(call.sp() + 0x480);
                    if (call.callGuest(8, 0x1a61e0, 0x1a724c)) // CEditGround::CheckPartsRect
                        return;
                L1a724c:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[6], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x490);
                if (call.callGuest(8, 0x19a7b0, 0x1a7280)) // CMapParts::GetPosition
                    return;
            L1a7280:
                r[4] = r[17];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x490);
                f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x494);
                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x498);
                if (call.callGuest(8, 0x1a17f0, 0x1a7298)) // CEditGround::GetAlt_i
                    return;
            L1a7298:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[7], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xe00));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8ac) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x8a8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x8a4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x8a0) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x8a0);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xe00));
                r[7].ud[0] = 1;
                if (call.callGuest(8, 0x1a62c0, 0x1a72e8)) // CEditGround::GetRectParts
                    return;
            L1a72e8:
                r[2].ud[0] = sx((DC_FIELD(CMapParts, areaNo, call.ram, DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xe00)) << 2) + r[17].uw[0]);
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
                r[5].ud[0] = sx(call.sp() + 0x8a0);
                r[6].ud[0] = sx(call.sp() + 0x4a0);
                r[7].ud[0] = 0x100;
                if (call.callGuest(8, 0x16fb50, 0x1a7310)) // CEditArea::GetPartsRect
                    return;
            L1a7310:
                r[5] = {};
                r[6] = {};
                goto L1a73c4;
                for (;;)
                {
                L1a7320:
                    r[4].ud[0] = sx(DC_ELEMENT(MatatagiRequestFrame, parts2, call.ram, ((r[6].uw[0] << 2) + call.sp()) + 0x4a0));
                    r[4].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
                    r[4].ud[0] = sx(DC_MEMBER(CMapParts, partsNo, call.ram, ((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[17].uw[0]) + 0x120));
                    r[3].ud[0] = 0x10;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = 0x11;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = 0xb;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = 0xc;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = 0xd;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[3].ud[0] = sd(r[5].ud[0]) < 14 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[14], call.ram, r[3].uw[0]) = r[4].uw[0];
                        goto L1a73d0;
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1a73c4:
                    r[3].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1a7320))
                        return;
                }
            }
        }
    L1a73d0:
    out:
        call.close(0x8e0, saves);
    }
    DC_RESUMES(0x1a6d90, 0x1a6df4, 0x1a6e10, 0x1a6e20, 0x1a6e3c, 0x1a6e4c, 0x1a6e68, 0x1a6ec4, 0x1a6f0c, 0x1a6f5c,
               0x1a6f84, 0x1a6f94, 0x1a7038, 0x1a7058, 0x1a708c, 0x1a70c0, 0x1a7110, 0x1a712c, 0x1a7188, 0x1a71bc,
               0x1a71d4, 0x1a7230, 0x1a724c, 0x1a7280, 0x1a7298, 0x1a72e8, 0x1a7310, 0x1a7320);

    // CEditGround::QueensRequest(CMapParts (**)[64]): it calls CEditGround::CheckPartsRect, CEditGround::GetRectParts,
    // CMapParts::GetRotY.
    DC_ROUTINE(0x1a73f0, "QueensRequest__11CEditGroundFPA64_P9CMapParts", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a747c: goto L1a747c;
        case 0x1a74c8: goto L1a74c8;
        case 0x1a7524: goto L1a7524;
        case 0x1a7540: goto L1a7540;
        case 0x1a759c: goto L1a759c;
        case 0x1a75b8: goto L1a75b8;
        case 0x1a7614: goto L1a7614;
        case 0x1a7630: goto L1a7630;
        case 0x1a76b8: goto L1a76b8;
        case 0x1a76f4: goto L1a76f4;
        case 0x1a7728: goto L1a7728;
        case 0x1a7744: goto L1a7744;
        case 0x1a77c4: goto L1a77c4;
        case 0x1a77e0: goto L1a77e0;
        case 0x1a783c: goto L1a783c;
        case 0x1a7858: goto L1a7858;
        default: break;
        }
        call.open(0xb0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = 0xa;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        word(call, DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030)) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1a7440;
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[1], call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1a7440;
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[2], call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L1a7440:
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0;
                r[6].ud[0] = 1;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[6].uw[0];
                r[2].ud[0] = 7;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
                r[5] = {};
                r[7].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x1a61e0, 0x1a747c)) // CEditGround::CheckPartsRect
                    return;
            L1a747c:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[0], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = 1;
                r[2].ud[0] = 8;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
                r[4] = r[17];
                r[5] = {};
                r[6].ud[0] = 2;
                r[7].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1a61e0, 0x1a74c8)) // CEditGround::CheckPartsRect
                    return;
            L1a74c8:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[0], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x38) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x34) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x30) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                    r[7].ud[0] = 3;
                    if (call.callGuest(8, 0x1a62c0, 0x1a7524)) // CEditGround::GetRectParts
                        return;
                L1a7524:
                    r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                    r[4] = r[17];
                    r[5].ud[0] = 1;
                    r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                    r[7].ud[0] = sx(call.sp() + 0x30);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7540)) // CEditGround::CheckPartsRect
                        return;
                L1a7540:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[1], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                    r[7].ud[0] = 2;
                    if (call.callGuest(8, 0x1a62c0, 0x1a759c)) // CEditGround::GetRectParts
                        return;
                L1a759c:
                    r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                    r[4] = r[17];
                    r[5].ud[0] = 2;
                    r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                    r[7].ud[0] = sx(call.sp() + 0x40);
                    if (call.callGuest(8, 0x1a61e0, 0x1a75b8)) // CEditGround::CheckPartsRect
                        return;
                L1a75b8:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[2], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                    r[7].ud[0] = 2;
                    if (call.callGuest(8, 0x1a62c0, 0x1a7614)) // CEditGround::GetRectParts
                        return;
                L1a7614:
                    r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                    r[4] = r[17];
                    r[5].ud[0] = 3;
                    r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                    r[7].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7630)) // CEditGround::CheckPartsRect
                        return;
                L1a7630:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[3], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x400));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                if (r[3].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[4], call.ram, r[3].uw[0]) = r[4].uw[0];
                    goto L1a76a4;
                }
                r[4].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[4].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[3].uw[0]));
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[4], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
        L1a76a4:
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x500));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x19a8b0, 0x1a76b8)) // CMapParts::GetRotY
                    return;
            L1a76b8:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[5], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xb00));
                if (r[3].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x19a8b0, 0x1a76f4)) // CMapParts::GetRotY
                        return;
                L1a76f4:
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = 0;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = 0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xb00));
                        r[7].ud[0] = 3;
                        if (call.callGuest(8, 0x1a62c0, 0x1a7728)) // CEditGround::GetRectParts
                            return;
                    L1a7728:
                        r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xb00));
                        r[4] = r[17];
                        r[5].ud[0] = 6;
                        r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                        r[7].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x1a61e0, 0x1a7744)) // CEditGround::CheckPartsRect
                            return;
                    L1a7744:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 1;
                            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                            r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                            DC_FIELD(EditPartsInfo, requests[6], call.ram, r[3].uw[0]) = r[4].uw[0];
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[3].uw[0]));
                if (r[3].ud[0] == 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[7], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0;
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x70);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                r[7] = {};
                r[8].ud[0] = 3;
                if (call.callGuest(8, 0x1a6410, 0x1a77c4)) // CEditGround::GetRectParts
                    return;
            L1a77c4:
                r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                r[4] = r[17];
                r[5].ud[0] = 0xd;
                r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                r[7].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x1a61e0, 0x1a77e0)) // CEditGround::CheckPartsRect
                    return;
            L1a77e0:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[8], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                    r[7].ud[0] = 1;
                    if (call.callGuest(8, 0x1a62c0, 0x1a783c)) // CEditGround::GetRectParts
                        return;
                L1a783c:
                    r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                    r[4] = r[17];
                    r[5].ud[0] = 9;
                    r[6].ud[0] = sx(DC_FIELD(CMapParts, areaNo, call.ram, r[2].uw[0]));
                    r[7].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7858)) // CEditGround::CheckPartsRect
                        return;
                L1a7858:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[9], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
        }
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1a73f0, 0x1a747c, 0x1a74c8, 0x1a7524, 0x1a7540, 0x1a759c, 0x1a75b8, 0x1a7614, 0x1a7630, 0x1a76b8,
               0x1a76f4, 0x1a7728, 0x1a7744, 0x1a77c4, 0x1a77e0, 0x1a783c, 0x1a7858);

    // CheckRot(CMapParts *, CMapParts *, int): it calls CMapParts::GetRotY.
    DC_ROUTINE(0x1a7890, "CheckRot__FP9CMapPartsP9CMapPartsi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a78cc: goto L1a78cc;
        case 0x1a78dc: goto L1a78dc;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        r[16] = r[6];
        if (r[4].ud[0] != 0)
        {
            if (r[17].ud[0] != 0)
                goto L1a78c4;
        }
        r[2] = {};
        goto L1a7904;
    L1a78c4:
        if (call.callGuest(8, 0x19a8b0, 0x1a78cc)) // CMapParts::GetRotY
            return;
    L1a78cc:
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4] = r[17];
        if (call.callGuest(8, 0x19a8b0, 0x1a78dc)) // CMapParts::GetRotY
            return;
    L1a78dc:
        r[1].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] - 0x4);
        }
        r[1].ud[0] = sd(r[16].ud[0]) < -1 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x4);
        }
        r[2].ud[0] = (r[16].ud[0] ^ r[2].ud[0]) < 0x1 ? 1 : 0;
    L1a7904:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a7890, 0x1a78cc, 0x1a78dc);

    // CEditArea::GetGrid(CVector3<f> *, float, float, float): it calls CEditArea::GetPos.
    DC_ROUTINE(0x16ec90, "GetGrid__9CEditAreaFP11CVector3<f>fff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16ecb4: goto L16ecb4;
        case 0x16ecd0: goto L16ecd0;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x16d880, 0x16ecb4)) // CEditArea::GetPos
            return;
    L16ecb4:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x30));
        r[7].ud[0] = sx(DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x34));
        r[8].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x38));
        if (call.callGuest(8, 0x16d920, 0x16ecd0)) // CEditArea::GetPos
            return;
    L16ecd0:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x16ec90, 0x16ecb4, 0x16ecd0);

    // CEditArea::PickUpPoly(CCPoly *, CRect<i>): it calls CEditArea::GetCode, CEditArea::GetPos, memset,
    // sceVu0CopyVector.
    DC_ROUTINE(0x16f730, "PickUpPoly__9CEditAreaFP6CCPoly8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16f7d4: goto L16f7d4;
        case 0x16f7fc: goto L16f7fc;
        case 0x16f810: goto L16f810;
        case 0x16f880: goto L16f880;
        case 0x16f894: goto L16f894;
        case 0x16f8a8: goto L16f8a8;
        case 0x16f93c: goto L16f93c;
        case 0x16f94c: goto L16f94c;
        case 0x16f95c: goto L16f95c;
        case 0x16f96c: goto L16f96c;
        case 0x16f9a0: goto L16f9a0;
        case 0x16f9b0: goto L16f9b0;
        case 0x16f9c0: goto L16f9c0;
        case 0x16f9d0: goto L16f9d0;
        case 0x16f790: goto L16f790;
        case 0x16f780: goto L16f780;
        default: break;
        }
        call.open(0x120, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[3].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[6].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        r[17].ud[0] = sx(DC_MEMBER(PickUpPolyFrame, area.x, call.ram, call.sp() + 0xa0));
        goto L16fa18;
        for (;;)
        {
        L16f780:
            r[19].ud[0] = sx(DC_MEMBER(PickUpPolyFrame, area.y, call.ram, call.sp() + 0xa4));
            r[18] = r[19];
            goto L16fa00;
            for (;;)
            {
            L16f790:
                if (sd(r[17].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CEditArea, width, call.ram, r[21].uw[0]));
                    r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (sd(r[18].ud[0]) >= 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(CEditArea, height, call.ram, r[21].uw[0]));
                            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4] = r[21];
                                r[5] = r[17];
                                r[6] = r[18];
                                if (call.callGuest(8, 0x16dbd0, 0x16f7d4)) // CEditArea::GetCode
                                    return;
                            L16f7d4:
                                r[3].ud[0] = 0x81;
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[4] = r[21];
                                    r[5].ud[0] = sx(call.sp() + 0xb0);
                                    r[6] = r[17];
                                    r[7] = {};
                                    r[8] = r[18];
                                    if (call.callGuest(8, 0x16d920, 0x16f7fc)) // CEditArea::GetPos
                                        return;
                                L16f7fc:
                                    r[4].ud[0] = sx(call.sp() + 0x110);
                                    r[5] = {};
                                    r[6].ud[0] = 0x10;
                                    if (call.callGuest(8, 0x103568, 0x16f810)) // memset
                                        return;
                                L16f810:
                                    r[3].ud[0] = sx(DC_FIELD(CEditArea, mapNo, call.ram, r[21].uw[0]) << 2);
                                    r[2].ud[0] = 0x260000;
                                    r[2].ud[0] = sx(0x266ed0u + r[3].uw[0]);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                                    half(call, call.sp() + 0x112) = static_cast<uint16_t>(r[2].uw[0]);
                                    f[2] = gpWord(call, -0x7f34);
                                    f[1] = bozo::fmul(call.ctx, f[2], DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]));
                                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0) = bozo::fsub(call.ctx, DC_MEMBER(FVector3, x, call.ram, call.sp() + 0xb0), f[1]);
                                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = DC_MEMBER(FVector3, y, call.ram, call.sp() + 0xb4);
                                    f[1] = bozo::fmul(call.ctx, f[2], DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]));
                                    f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector3, z, call.ram, call.sp() + 0xb8), f[1]);
                                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8) = f[0];
                                    r[2].ud[0] = 0x3f800000;
                                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                                    r[22].ud[0] = sx(call.sp() + 0xd0);
                                    r[4] = r[22];
                                    r[5].ud[0] = sx(call.sp() + 0xc0);
                                    if (call.callGuest(8, 0x121830, 0x16f880)) // sceVu0CopyVector
                                        return;
                                L16f880:
                                    r[23].ud[0] = sx(call.sp() + 0xe0);
                                    r[4] = r[23];
                                    r[5].ud[0] = sx(call.sp() + 0xc0);
                                    if (call.callGuest(8, 0x121830, 0x16f894)) // sceVu0CopyVector
                                        return;
                                L16f894:
                                    r[30].ud[0] = sx(call.sp() + 0xf0);
                                    r[4] = r[30];
                                    r[5].ud[0] = sx(call.sp() + 0xc0);
                                    if (call.callGuest(8, 0x121830, 0x16f8a8)) // sceVu0CopyVector
                                        return;
                                L16f8a8:
                                    f[2] = DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]);
                                    f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[2]);
                                    word(call, r[22].uw[0]) = bozo::fadd(call.ctx, bozo::fmul(call.ctx, gpWord(call, -0x7ee8), f[2]), f[0]);
                                    f[3] = DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]);
                                    f[2] = gpWord(call, -0x7ee8);
                                    r[2].ud[0] = sx(call.sp() + 0xc8);
                                    f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[3]);
                                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0xe8) = bozo::fadd(call.ctx, bozo::fmul(call.ctx, f[2], f[3]), f[0]);
                                    f[3] = DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]);
                                    f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[3]);
                                    DC_MEMBER(FVector, x, call.ram, r[30].uw[0]) = bozo::fadd(call.ctx, bozo::fmul(call.ctx, f[2], f[3]), f[0]);
                                    f[2] = DC_FIELD(CEditArea, unitSize, call.ram, r[21].uw[0]);
                                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7ee8), f[2]);
                                    f[0] = bozo::fadd(call.ctx, f[1], bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[2]));
                                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = f[0];
                                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100) = 0;
                                    r[2].ud[0] = 0x3f800000;
                                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x104) = r[2].uw[0];
                                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x108) = 0;
                                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0x10c) = 0;
                                    r[4] = r[20];
                                    r[5].ud[0] = sx(call.sp() + 0xc0);
                                    if (call.callGuest(8, 0x121830, 0x16f93c)) // sceVu0CopyVector
                                        return;
                                L16f93c:
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x10);
                                    r[5] = r[22];
                                    if (call.callGuest(8, 0x121830, 0x16f94c)) // sceVu0CopyVector
                                        return;
                                L16f94c:
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x20);
                                    r[5] = r[23];
                                    if (call.callGuest(8, 0x121830, 0x16f95c)) // sceVu0CopyVector
                                        return;
                                L16f95c:
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x30);
                                    r[5].ud[0] = sx(call.sp() + 0x100);
                                    if (call.callGuest(8, 0x121830, 0x16f96c)) // sceVu0CopyVector
                                        return;
                                L16f96c:
                                    r[2].ud[0] = sx(call.sp() + 0x110);
                                    f[3] = DC_MEMBER(PickUpPolyFrame, attr40, call.ram, r[2].uw[0]);
                                    f[2] = DC_MEMBER(PickUpPolyFrame, attr44, call.ram, r[2].uw[0] + 0x4);
                                    f[1] = DC_MEMBER(PickUpPolyFrame, word48, call.ram, r[2].uw[0] + 0x8);
                                    f[0] = DC_MEMBER(PickUpPolyFrame, word4C, call.ram, r[2].uw[0] + 0xc);
                                    DC_FIELD(CollisionPoly, attr40, call.ram, r[20].uw[0]) = f[3];
                                    DC_FIELD(CollisionPoly, attr44, call.ram, r[20].uw[0]) = f[2];
                                    DC_FIELD(CollisionPoly, word48, call.ram, r[20].uw[0]) = f[1];
                                    DC_FIELD(CollisionPoly, word4C, call.ram, r[20].uw[0]) = f[0];
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x50);
                                    r[5] = r[23];
                                    if (call.callGuest(8, 0x121830, 0x16f9a0)) // sceVu0CopyVector
                                        return;
                                L16f9a0:
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x60);
                                    r[5] = r[22];
                                    if (call.callGuest(8, 0x121830, 0x16f9b0)) // sceVu0CopyVector
                                        return;
                                L16f9b0:
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x70);
                                    r[5] = r[30];
                                    if (call.callGuest(8, 0x121830, 0x16f9c0)) // sceVu0CopyVector
                                        return;
                                L16f9c0:
                                    r[4].ud[0] = sx(r[20].uw[0] + 0x80);
                                    r[5].ud[0] = sx(call.sp() + 0x100);
                                    if (call.callGuest(8, 0x121830, 0x16f9d0)) // sceVu0CopyVector
                                        return;
                                L16f9d0:
                                    r[2].ud[0] = sx(call.sp() + 0x110);
                                    f[3] = DC_MEMBER(PickUpPolyFrame, attr40, call.ram, r[2].uw[0]);
                                    f[2] = DC_MEMBER(PickUpPolyFrame, attr44, call.ram, r[2].uw[0] + 0x4);
                                    f[1] = DC_MEMBER(PickUpPolyFrame, word48, call.ram, r[2].uw[0] + 0x8);
                                    f[0] = DC_MEMBER(PickUpPolyFrame, word4C, call.ram, r[2].uw[0] + 0xc);
                                    DC_FIELD(CollisionPoly, attr40, call.ram, r[20].uw[0] + 0x50) = f[3];
                                    DC_FIELD(CollisionPoly, attr44, call.ram, r[20].uw[0] + 0x50) = f[2];
                                    DC_FIELD(CollisionPoly, word48, call.ram, r[20].uw[0] + 0x50) = f[1];
                                    DC_FIELD(CollisionPoly, word4C, call.ram, r[20].uw[0] + 0x50) = f[0];
                                    r[20].ud[0] = sx(r[20].uw[0] + 0xa0);
                                    r[16].ud[0] = sx(r[16].uw[0] + 0x2);
                                }
                            }
                        }
                    }
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L16fa00:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(r[19].uw[0] + DC_MEMBER(PickUpPolyFrame, area.h, call.ram, call.sp() + 0xac))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16f790))
                    return;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L16fa18:
            r[3].ud[0] = sx(DC_MEMBER(PickUpPolyFrame, area.x, call.ram, call.sp() + 0xa0));
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[3].uw[0] + DC_MEMBER(PickUpPolyFrame, area.w, call.ram, call.sp() + 0xa8))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x16f780))
                return;
        }
        r[2] = r[16];
    out:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x16f730, 0x16f7d4, 0x16f7fc, 0x16f810, 0x16f880, 0x16f894, 0x16f8a8, 0x16f93c, 0x16f94c, 0x16f95c,
               0x16f96c, 0x16f9a0, 0x16f9b0, 0x16f9c0, 0x16f9d0, 0x16f790, 0x16f780);

    // CEditGround::CheckPartsRect(int, int, CRect<i> &): it calls CEditArea::GetPartsRect.
    DC_ROUTINE(0x1a61e0, "CheckPartsRect__11CEditGroundFiiR8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a624c: goto L1a624c;
        case 0x1a6258: goto L1a6258;
        default: break;
        }
        call.open(0x430, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (sd(r[6].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1a6218;
        }
        r[2] = {};
        goto L1a62a8;
    L1a6218:
        r[2].ud[0] = sx((r[6].uw[0] << 2) + r[17].uw[0]);
        r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[5] = r[7];
            r[6].ud[0] = sx(call.sp() + 0x30);
            r[7].ud[0] = 0x100;
            if (call.callGuest(8, 0x16fb50, 0x1a624c)) // CEditArea::GetPartsRect
                return;
        L1a624c:
            r[5] = {};
            goto L1a6298;
            for (;;)
            {
            L1a6258:
                r[4].ud[0] = sx(DC_ELEMENT(CheckPartsRectFrame, parts, call.ram, ((r[5].uw[0] << 2) + call.sp()) + 0x30));
                r[4].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsNo, call.ram, ((((r[4].uw[0] << 2) - r[4].uw[0]) << 5) + r[17].uw[0]) + 0x120));
                if (r[3].ud[0] == r[16].ud[0])
                {
                    r[2].ud[0] = 1;
                    goto L1a62a8;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1a6298:
                r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a6258))
                    return;
            }
            r[2] = {};
        }
    L1a62a8:
    out:
        call.close(0x430, saves);
    }
    DC_RESUMES(0x1a61e0, 0x1a624c, 0x1a6258);

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight.
    DC_ROUTINE(0x1a62c0, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6324: goto L1a6324;
        case 0x1a6344: goto L1a6344;
        case 0x1a638c: goto L1a638c;
        case 0x1a6398: goto L1a6398;
        case 0x1a63a8: goto L1a63a8;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        word(call, call.sp() + 0x90) = 0;
        word(call, call.sp() + 0x94) = 0;
        word(call, call.sp() + 0x98) = 0;
        word(call, call.sp() + 0x9c) = 0;
        r[3].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        if (r[19].ud[0] != 0)
        {
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x19a7b0, 0x1a6324)) // CMapParts::GetPosition
                return;
        L1a6324:
            r[17].ud[0] = sx(call.sp() + 0x74);
            r[16].ud[0] = sx(call.sp() + 0x78);
            r[4] = r[21];
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
            f[14] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
            if (call.callGuest(8, 0x1a16b0, 0x1a6344)) // CEditGround::GetAreaCode
                return;
        L1a6344:
            if (sd(r[2].ud[0]) < 0)
                goto L1a6358;
            r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L1a6358:
                goto L1a63e4;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 2) + r[21].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x80);
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x16d880, 0x1a638c)) // CEditArea::GetPos
                    return;
            L1a638c:
                r[4] = r[19];
                if (call.callGuest(8, 0x19aa20, 0x1a6398)) // CMapParts::GetWidth
                    return;
            L1a6398:
                r[16] = r[2];
                r[4] = r[19];
                if (call.callGuest(8, 0x19aa80, 0x1a63a8)) // CMapParts::GetHeight
                    return;
            L1a63a8:
                r[3].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x80) - static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
                DC_FIELD(IntRect, x, call.ram, r[20].uw[0]) = r[3].uw[0] - r[18].uw[0];
                r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x88) - static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) = r[3].uw[0] - r[18].uw[0];
                r[4].ud[0] = sx(r[18].uw[0] << 1);
                DC_FIELD(IntRect, w, call.ram, r[20].uw[0]) = r[16].uw[0] + r[4].uw[0];
                r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                DC_FIELD(IntRect, h, call.ram, r[20].uw[0]) = r[3].uw[0];
            }
        }
    L1a63e4:
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a62c0, 0x1a6324, 0x1a6344, 0x1a638c, 0x1a6398, 0x1a63a8);

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetRotY, CMapParts::SetRotY, CMapParts::GetWidth,
    // CMapParts::GetHeight.
    DC_ROUTINE(0x1a6410, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6484: goto L1a6484;
        case 0x1a64a4: goto L1a64a4;
        case 0x1a64ec: goto L1a64ec;
        case 0x1a64f8: goto L1a64f8;
        case 0x1a650c: goto L1a650c;
        case 0x1a6518: goto L1a6518;
        case 0x1a6528: goto L1a6528;
        case 0x1a653c: goto L1a653c;
        case 0x1a6670: goto L1a6670;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        r[23] = r[5];
        r[22] = r[6];
        r[21] = r[7];
        r[20] = r[8];
        DC_MEMBER(GetRectPartsFrame, empty.x, call.ram, call.sp() + 0xe0) = 0;
        DC_MEMBER(GetRectPartsFrame, empty.y, call.ram, call.sp() + 0xe4) = 0;
        DC_MEMBER(GetRectPartsFrame, empty.w, call.ram, call.sp() + 0xe8) = 0;
        DC_MEMBER(GetRectPartsFrame, empty.h, call.ram, call.sp() + 0xec) = 0;
        r[3].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        if (r[22].ud[0] != 0)
        {
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x19a7b0, 0x1a6484)) // CMapParts::GetPosition
                return;
        L1a6484:
            r[16].ud[0] = sx(call.sp() + 0xc4);
            r[18].ud[0] = sx(call.sp() + 0xc8);
            r[4] = r[17];
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            f[14] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x1a16b0, 0x1a64a4)) // CEditGround::GetAreaCode
                return;
        L1a64a4:
            if (sd(r[2].ud[0]) < 0)
                goto L1a64b8;
            r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L1a64b8:
                goto L1a6714;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 2) + r[17].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0xd0);
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x16d880, 0x1a64ec)) // CEditArea::GetPos
                    return;
            L1a64ec:
                r[4] = r[22];
                if (call.callGuest(8, 0x19a8b0, 0x1a64f8)) // CMapParts::GetRotY
                    return;
            L1a64f8:
                r[17] = r[2];
                r[4] = r[22];
                r[5] = {};
                if (call.callGuest(8, 0x19a850, 0x1a650c)) // CMapParts::SetRotY
                    return;
            L1a650c:
                r[4] = r[22];
                if (call.callGuest(8, 0x19aa20, 0x1a6518)) // CMapParts::GetWidth
                    return;
            L1a6518:
                DC_MEMBER(GetRectPartsFrame, width, call.ram, call.sp() + 0xac) = r[2].uw[0];
                r[4] = r[22];
                if (call.callGuest(8, 0x19aa80, 0x1a6528)) // CMapParts::GetHeight
                    return;
            L1a6528:
                r[16] = r[2];
                r[4] = r[22];
                r[5] = r[17];
                if (call.callGuest(8, 0x19a850, 0x1a653c)) // CMapParts::SetRotY
                    return;
            L1a653c:
                r[21].ud[0] = sx(r[21].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(GetRectPartsFrame, width, call.ram, call.sp() + 0xac)) >> 1));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
                r[20].ud[0] = sx(r[20].uw[0] - r[2].uw[0]);
                r[18] = {};
                r[19] = {};
                r[2].ud[0] = sx(DC_MEMBER(GetRectPartsFrame, width, call.ram, call.sp() + 0xac));
                r[4].ud[0] = r[2].ud[0] & 0x1;
                if (sd(r[2].ud[0]) < 0)
                {
                    if (r[4].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[4].uw[0] - 0x2);
                    }
                }
                r[2].ud[0] = 1;
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = r[16].ud[0] & 0x1;
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                        }
                    }
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18] = r[2];
                        }
                        r[2].ud[0] = 2;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(0xffffffff);
                        }
                    }
                }
                if (r[4].ud[0] == 0)
                {
                    r[3].ud[0] = r[16].ud[0] & 0x1;
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                        }
                    }
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(0xffffffff);
                        }
                        r[2].ud[0] = 2;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18].ud[0] = sx(0xffffffff);
                        }
                    }
                }
                if (r[4].ud[0] == 0)
                {
                    r[2].ud[0] = r[16].ud[0] & 0x1;
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                        }
                    }
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18] = r[2];
                        }
                        r[2].ud[0] = 1;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(0xffffffff);
                        }
                        r[2].ud[0] = 2;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18].ud[0] = sx(0xffffffff);
                            r[19] = r[18];
                        }
                    }
                }
                r[4] = r[22];
                if (call.callGuest(8, 0x19a8b0, 0x1a6670)) // CMapParts::GetRotY
                    return;
            L1a6670:
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            if (r[2].ud[0] != 0)
                            {
                                goto L1a66e4;
                            }
                            DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[21].uw[0];
                            r[30] = r[20];
                            goto L1a66e4;
                        }
                        DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[20].uw[0];
                        r[30].ud[0] = sx(0 - r[21].uw[0]);
                        goto L1a66e4;
                    }
                    r[3].ud[0] = sx(0 - r[21].uw[0]);
                    DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[3].uw[0];
                    r[30].ud[0] = sx(0 - r[20].uw[0]);
                }
                else
                {
                    r[3].ud[0] = sx(0 - r[20].uw[0]);
                    DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[3].uw[0];
                    r[30] = r[21];
                }
            L1a66e4:
                r[4].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xd0));
                DC_FIELD(IntRect, x, call.ram, r[23].uw[0]) = r[18].uw[0] + (r[4].uw[0] + DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0));
                DC_FIELD(IntRect, y, call.ram, r[23].uw[0]) = r[19].uw[0] + (DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xd8) + r[30].uw[0]);
                r[3].ud[0] = 1;
                DC_FIELD(IntRect, w, call.ram, r[23].uw[0]) = r[3].uw[0];
                DC_FIELD(IntRect, h, call.ram, r[23].uw[0]) = r[3].uw[0];
            }
        }
    L1a6714:
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1a6410, 0x1a6484, 0x1a64a4, 0x1a64ec, 0x1a64f8, 0x1a650c, 0x1a6518, 0x1a6528, 0x1a653c, 0x1a6670);

    // CEditGround::GetRectDirParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetRotY.
    DC_ROUTINE(0x1a6750, "GetRectDirParts__11CEditGroundFP8CRect<i>P9CMapPartsii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a67bc: goto L1a67bc;
        case 0x1a67dc: goto L1a67dc;
        case 0x1a6824: goto L1a6824;
        case 0x1a6830: goto L1a6830;
        case 0x1a6840: goto L1a6840;
        case 0x1a6850: goto L1a6850;
        default: break;
        }
        call.open(0xb0, saves);
        r[22] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        word(call, call.sp() + 0xa0) = 0;
        word(call, call.sp() + 0xa4) = 0;
        word(call, call.sp() + 0xa8) = 0;
        word(call, call.sp() + 0xac) = 0;
        r[3].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        if (r[18].ud[0] != 0)
        {
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x19a7b0, 0x1a67bc)) // CMapParts::GetPosition
                return;
        L1a67bc:
            r[21].ud[0] = sx(call.sp() + 0x84);
            r[20].ud[0] = sx(call.sp() + 0x88);
            r[4] = r[22];
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
            f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x1a16b0, 0x1a67dc)) // CEditGround::GetAreaCode
                return;
        L1a67dc:
            if (sd(r[2].ud[0]) < 0)
                goto L1a67f0;
            r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L1a67f0:
                goto L1a6988;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 2) + r[22].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x90);
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                if (call.callGuest(8, 0x16d880, 0x1a6824)) // CEditArea::GetPos
                    return;
            L1a6824:
                r[4] = r[18];
                if (call.callGuest(8, 0x19aa20, 0x1a6830)) // CMapParts::GetWidth
                    return;
            L1a6830:
                r[20] = r[2];
                r[4] = r[18];
                if (call.callGuest(8, 0x19aa80, 0x1a6840)) // CMapParts::GetHeight
                    return;
            L1a6840:
                r[21] = r[2];
                r[4] = r[18];
                if (call.callGuest(8, 0x19a8b0, 0x1a6850)) // CMapParts::GetRotY
                    return;
            L1a6850:
                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[17].ud[0] = sx(r[17].uw[0] - 0x4);
                }
                r[1].ud[0] = sd(r[17].ud[0]) < -1 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[17].ud[0] = sx(r[17].uw[0] + 0x4);
                }
                r[3].ud[0] = sd(r[17].ud[0]) < -1 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L1a688c;
                r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                L1a688c:
                    goto L1a6988;
                }
                r[3].ud[0] = r[17].ud[0] & 0x1;
                if (sd(r[17].ud[0]) < 0)
                {
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                    }
                }
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(IntRect, w, call.ram, r[19].uw[0]) = r[16].uw[0];
                    DC_FIELD(IntRect, h, call.ram, r[19].uw[0]) = r[21].uw[0];
                    r[3].ud[0] = 1;
                    if (r[17].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x90) - static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 1));
                        DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) = r[4].uw[0] - DC_FIELD(IntRect, w, call.ram, r[19].uw[0]);
                        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0]) >> 1));
                        r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x98) - r[4].uw[0]);
                        DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) = r[3].uw[0];
                        goto L1a6988;
                    }
                    r[3].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x90) - static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 1));
                    DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) = r[20].uw[0] + r[3].uw[0];
                    r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0]) >> 1));
                    r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x98) - r[4].uw[0]);
                    DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) = r[3].uw[0];
                    goto L1a6988;
                }
                DC_FIELD(IntRect, w, call.ram, r[19].uw[0]) = r[20].uw[0];
                DC_FIELD(IntRect, h, call.ram, r[19].uw[0]) = r[16].uw[0];
                if (r[17].ud[0] == 0)
                {
                    DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x90) - static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 1);
                    r[4].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x98) - static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0]) >> 1));
                    r[3].ud[0] = sx(r[4].uw[0] - DC_FIELD(IntRect, h, call.ram, r[19].uw[0]));
                    DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) = r[3].uw[0];
                    goto L1a6988;
                }
                DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x90) - static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 1);
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0]) >> 1));
                r[3].ud[0] = sx(r[21].uw[0] + (DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x98) - r[4].uw[0]));
                DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) = r[3].uw[0];
            }
        }
    L1a6988:
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1a6750, 0x1a67bc, 0x1a67dc, 0x1a6824, 0x1a6830, 0x1a6840, 0x1a6850);

    // ED_SPRITE::ED_SPRITE(): it calls CTexture::CTexture.
    DC_ROUTINE(0x199f50, "__ct__9ED_SPRITEFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x199f6c: goto L199f6c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x38);
        if (call.callGuest(8, 0x130ef0, 0x199f6c)) // CTexture::CTexture
            return;
    L199f6c:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x199f50, 0x199f6c);

    // CEditGround::CEditGround(): it calls __construct_array, CEditGround::Initialize.
    DC_ROUTINE(0x1a59f0, "__ct__11CEditGroundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a5a20: goto L1a5a20;
        case 0x1a5a48: goto L1a5a48;
        case 0x1a5a70: goto L1a5a70;
        case 0x1a5abc: goto L1a5abc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x19a960;
        r[6] = {};
        r[7].ud[0] = 0x2a0;
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x1222d0, 0x1a5a20)) // __construct_array
            return;
    L1a5a20:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x5040;
        r[4].ud[0] = sx(r[16].uw[0] + r[1].uw[0]);
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x1a5ae0;
        r[6] = {};
        r[7].ud[0] = 0x3b0;
        r[8].ud[0] = 4;
        if (call.callGuest(8, 0x1222d0, 0x1a5a48)) // __construct_array
            return;
    L1a5a48:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x5f40;
        r[4].ud[0] = sx(r[16].uw[0] + r[1].uw[0]);
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x19a960;
        r[6] = {};
        r[7].ud[0] = 0x2a0;
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x1222d0, 0x1a5a70)) // __construct_array
            return;
    L1a5a70:
        r[1].ud[0] = sx(r[16].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, groundModelState, call.ram, r[1].uw[0] + 0x744) = 0;
        r[1].ud[0] = sx(r[16].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, peoplePoints[0], call.ram, r[1].uw[0] + 0x758) = 0;
        r[1].ud[0] = sx(r[16].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, groundModel1, call.ram, r[1].uw[0] + 0x750) = 0;
        r[1].ud[0] = sx(r[16].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, groundModel0, call.ram, r[1].uw[0] + 0x74c) = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = sx(r[16].uw[0] + 0x20000u);
        DC_MEMBER(CEditGround, word20748, call.ram, r[1].uw[0] + 0x748) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x1a5800, 0x1a5abc)) // CEditGround::Initialize
            return;
    L1a5abc:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1a59f0, 0x1a5a20, 0x1a5a48, 0x1a5a70, 0x1a5abc);

    // CGroundWater::CGroundWater(): it calls CWater::CWater.
    DC_ROUTINE(0x1a5ae0, "__ct__12CGroundWaterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a5afc: goto L1a5afc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x90);
        if (call.callGuest(8, 0x1615c0, 0x1a5afc)) // CWater::__ct
            return;
    L1a5afc:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1a5ae0, 0x1a5afc);
}
