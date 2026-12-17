// The town editor's parts (Georama): CEditPartsInfo (each part's state, methods at 0x199f90..) and CEditGround's
// placed objects (0x1a1880..), and the sprite table. The info lives in the save data (save_data + 0x6E4 on): its
// requests and completed events (GetRequest, GetCompEvent, SetCompEvent), the next parts, Clear and Initialize.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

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
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a050))
                return;
            goto piece;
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
        if (call.from == 0x1a1890)
            goto object;
        r[2].ud[0] = sx(r[4].uw[0] + kObjects);
        r[4] = {};
        goto test;
    object:
        r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[2].uw[0] + 0xe8});
        if (sd(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[2].uw[0] + 0xf0});
            if (r[3].ud[0] == r[5].ud[0])
                return; // v0: the object
        }
        r[4].ud[0] = sx(r[4].uw[0] + 1);
        r[2].ud[0] = sx(r[2].uw[0] + kObjectSize);
    test:
        r[3].ud[0] = sd(r[4].ud[0]) < static_cast<int64_t>(kObjectCount) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a1890))
                return;
            goto object;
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
        if (r[4].ud[0] == 0)
            goto none;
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
    none:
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
        if (r[2].ud[0] != 0)
            goto yes;
        r[2].ud[0] = sx(static_cast<uint32_t>(world().edEventFlag4));
        if (r[2].ud[0] != 0)
            goto yes;
        if (call.callGuest(8, 0x173640, 0x177f00))
            return;
    message:
        if (r[2].ud[0] != 0)
            goto yes;
        if (call.callGuest(8, 0x173210, 0x177f10))
            return;
    items:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto done;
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
        if (r[2].ud[0] == 0)
            goto no;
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
    no:
        r[2] = {};
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177b70, 0x177bdc);

    namespace
    {
        // The guest's words by reference (this file's word() above reads a float).
        uint32_t &gWord(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &gHalf(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &gByte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &gDword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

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
    L19a28c:
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        gWord(call, r[3].uw[0] + 0x70) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L19a2ac:
        r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a28c))
                return;
            goto L19a28c;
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
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        gWord(call, r[3].uw[0] + 0x64) = r[5].uw[0];
        gWord(call, r[3].uw[0] + 0x6c) = 0;
        gWord(call, r[3].uw[0] + 0x68) = 0;
        gWord(call, r[3].uw[0] + 0x70) = 0;
        r[5] = {};
        goto L19a778;
    L19a774:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L19a778:
        r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a774))
                return;
            goto L19a774;
        }
        r[3].ud[0] = sx(gWord(call, r[6].uw[0] + 0x8));
        r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        gWord(call, r[4].uw[0] + 0x80) = r[3].uw[0];
        r[3].ud[0] = sx(gWord(call, r[6].uw[0] + 0xc));
        gWord(call, r[4].uw[0] + 0x84) = r[3].uw[0];
        gWord(call, r[4].uw[0] + 0x148) = r[6].uw[0];
        return;
    }
    DC_RESUMES(0x19a740, 0x19a774);

    // int CEditPartsInfo::GetRequest(int): a part's request.
    DC_ROUTINE(0x19a140, "GetRequest__14CEditPartsInfoFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L19a154;
        r[2].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L19a160;
    L19a154:
        r[2] = {};
        goto L19a170;
    L19a160:
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(gWord(call, r[2].uw[0] + 0x4));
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
        if (r[2].ud[0] != 0)
            goto L19a124;
        r[2] = {};
        goto L19a130;
    L19a124:
        r[2].ud[0] = sx(gWord(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
    L19a130:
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
        if (r[2].ud[0] == 0)
            goto L19a0ec;
        if (r[16].ud[0] == 0)
            goto L19a0dc;
        r[3].ud[0] = sx(gWord(call, r[2].uw[0] + 0x4));
        r[3].ud[0] = r[3].ud[0] | 0x1;
        gWord(call, r[2].uw[0] + 0x4) = r[3].uw[0];
        goto L19a0ec;
    L19a0dc:
        r[4].ud[0] = sx(gWord(call, r[2].uw[0] + 0x4));
        r[3].ud[0] = sx(0xfffffffe);
        r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
        gWord(call, r[2].uw[0] + 0x4) = r[3].uw[0];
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
        if (r[2].ud[0] == 0)
            goto L19a264;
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
        goto L19a268;
    L19a264:
        r[2].ud[0] = sx(0xffffffff);
    L19a268:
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
        if (r[2].ud[0] == 0)
            goto L19a1e8;
        r[4] = r[2];
        if (call.callGuest(8, 0x199f90, 0x19a1cc)) // CheckPartsInfo
            return;
    L19a1cc:
        if (r[2].ud[0] == 0)
            goto L19a1d8;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19a1d8:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L19a1dc:
        r[2].ud[0] = sd(r[17].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a1a8))
                return;
            goto L19a1a8;
        }
    L19a1e8:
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
    L19a5ac:
        r[5].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[3].uw[0] << 3);
        r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + call.sp());
        gWord(call, r[4].uw[0] + 0x58) = r[5].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L19a5c8:
        r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a5ac))
                return;
            goto L19a5ac;
        }
        gWord(call, r[18].uw[0] + 0x1624) = 0;
        r[16] = {};
        goto L19a710;
    L19a5e4:
        if (sd(r[17].ud[0]) < 0)
            goto L19a5f8;
        r[3].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L19a604;
    L19a5f8:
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
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 3);
        r[6].ud[0] = sx(r[5].uw[0] + r[18].uw[0]);
        gWord(call, r[6].uw[0] + 0x64) = r[16].uw[0];
        gWord(call, r[6].uw[0] + 0x6c) = 0;
        gWord(call, r[6].uw[0] + 0x68) = 0;
        r[3].ud[0] = sx(gWord(call, r[4].uw[0]));
        gWord(call, r[6].uw[0] + 0x7c) = r[3].uw[0];
        gWord(call, r[6].uw[0] + 0x70) = 0;
        r[3].ud[0] = sx(gWord(call, r[4].uw[0] + 0x8));
        gWord(call, r[6].uw[0] + 0x74) = r[3].uw[0];
        r[3].ud[0] = sx(gWord(call, r[4].uw[0] + 0x10));
        gWord(call, r[6].uw[0] + 0x78) = r[3].uw[0];
        r[3] = {};
        goto L19a700;
    L19a664:
        r[6].ud[0] = sx(r[3].uw[0] << 3);
        r[6].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
        r[10].ud[0] = sx(r[6].uw[0] << 2);
        r[9].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
        r[8].ud[0] = sx(gWord(call, r[9].uw[0] + 0x14));
        r[6].ud[0] = sx(r[5].uw[0] + r[18].uw[0]);
        r[11].ud[0] = sx(r[3].uw[0] << 5);
        r[7].ud[0] = sx(r[11].uw[0] + r[6].uw[0]);
        gWord(call, r[7].uw[0] + 0x88) = r[8].uw[0];
        r[6].ud[0] = sx(gWord(call, r[9].uw[0] + 0x18));
        gWord(call, r[7].uw[0] + 0x8c) = r[6].uw[0];
        gWord(call, r[7].uw[0] + 0x90) = 0;
        r[8].ud[0] = sx(r[7].uw[0] + 0x94);
        gWord(call, r[7].uw[0] + 0x94) = 0;
        r[7] = {};
        goto L19a6dc;
    L19a6a8:
        r[9].ud[0] = sx(r[7].uw[0] << 2);
        r[12].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
        gWord(call, r[12].uw[0]) = 0;
        r[6].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[9].uw[0] + r[6].uw[0]);
        r[9].ud[0] = sx(gWord(call, r[6].uw[0] + 0x1c));
        if (r[9].ud[0] == 0)
            goto L19a6d8;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(gByte(call, r[9].uw[0])));
        if (r[6].ud[0] == 0)
            goto L19a6d8;
        gWord(call, r[12].uw[0]) = r[9].uw[0];
    L19a6d8:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L19a6dc:
        r[6].ud[0] = sd(r[7].ud[0]) < 4 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a6a8))
                return;
            goto L19a6a8;
        }
        r[6].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(gWord(call, r[6].uw[0] + 0x2c));
        r[6].ud[0] = sx(r[5].uw[0] + r[18].uw[0]);
        r[6].ud[0] = sx(r[11].uw[0] + r[6].uw[0]);
        gWord(call, r[6].uw[0] + 0xa4) = r[7].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L19a700:
        r[6].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a664))
                return;
            goto L19a664;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19a710:
        r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a5e4))
                return;
            goto L19a5e4;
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
        if (r[3].ud[0] != 0)
            goto L19a43c;
    L19a434:
        goto L19a540;
    L19a43c:
        if (call.callGuest(8, 0x19a570, 0x19a444)) // CEditPartsInfo::Initialize
            return;
    L19a444:
        r[4] = r[19];
        r[5] = r[20];
        if (call.callGuest(8, 0x157fb0, 0x19a454)) // CSaveData::GetGrdData
            return;
    L19a454:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
            goto L19a540;
        if (r[18].ud[0] == 0)
            goto L19a470;
        r[3].ud[0] = sx(gWord(call, r[17].uw[0]));
        gWord(call, r[21].uw[0]) = r[3].uw[0];
    L19a470:
        r[16] = {};
        goto L19a534;
    L19a47c:
        r[4] = r[19];
        r[5] = r[20];
        r[6] = r[16];
        if (call.callGuest(8, 0x157ff0, 0x19a490)) // CSaveData::GetEditPartsInfo
            return;
    L19a490:
        if (r[2].ud[0] == 0)
            goto L19a530;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[2].uw[0] + 0x4)));
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] << 3);
        r[4].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
        gWord(call, r[4].uw[0] + 0x6c) = r[5].uw[0];
        r[3].ud[0] = sx(gWord(call, r[2].uw[0]));
        gWord(call, r[4].uw[0] + 0x68) = r[3].uw[0];
        if (r[18].ud[0] == 0)
            goto L19a4e4;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[2].uw[0] + 0x6)));
        gWord(call, r[4].uw[0] + 0x70) = r[3].uw[0];
        r[5].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(gWord(call, r[3].uw[0] + 0x4));
        r[3].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
        gWord(call, r[3].uw[0] + 0x4) = r[4].uw[0];
    L19a4e4:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[2].uw[0] + 0x8)));
        if (sd(r[4].ud[0]) <= 0)
            goto L19a4f8;
        r[3].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
        gWord(call, r[3].uw[0] + 0x7c) = r[4].uw[0];
    L19a4f8:
        r[6] = {};
        goto L19a524;
    L19a504:
        r[3].ud[0] = sx(r[6].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[3].uw[0] + 0xa)));
        r[4].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        gWord(call, r[3].uw[0] + 0x90) = r[5].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L19a524:
        r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a504))
                return;
            goto L19a504;
        }
    L19a530:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19a534:
        r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a47c))
                return;
            goto L19a47c;
        }
    L19a540:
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
        if (r[17].ud[0] == 0)
            goto L19a3c4;
        r[3].ud[0] = sx(gWord(call, r[20].uw[0]));
        gWord(call, r[17].uw[0]) = r[3].uw[0];
        r[16] = {};
        goto L19a3b8;
    L19a314:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        gWord(call, r[2].uw[0] + 0x4) = r[3].uw[0];
        r[4] = r[18];
        r[5] = r[19];
        r[6] = r[16];
        if (call.callGuest(8, 0x157ff0, 0x19a33c)) // CSaveData::GetEditPartsInfo
            return;
    L19a33c:
        if (r[2].ud[0] == 0)
            goto L19a3b4;
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] << 3);
        r[4].ud[0] = sx(r[6].uw[0] + r[20].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[4].uw[0] + 0x6c)));
        gHalf(call, r[2].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[4].uw[0] + 0x68));
        gWord(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[4].uw[0] + 0x70)));
        gHalf(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[4].uw[0] + 0x7c)));
        gHalf(call, r[2].uw[0] + 0x8) = static_cast<uint16_t>(r[3].uw[0]);
        r[5] = {};
        goto L19a3a8;
    L19a388:
        r[4].ud[0] = sx(r[6].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[3].uw[0] + 0x90)));
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        gHalf(call, r[3].uw[0] + 0xa) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L19a3a8:
        r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a388))
                return;
            goto L19a388;
        }
    L19a3b4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19a3b8:
        r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19a314))
                return;
            goto L19a314;
        }
    L19a3c4:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x19a2c0, 0x19a2f4, 0x19a33c, 0x19a388, 0x19a314);

    namespace
    {
        uint32_t &gpWord(const Call &call, int16_t off) { return gWord(call, call.gpRelative(off)); }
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
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(gWord(call, r[4].uw[0] + 0x4));
        if (r[3].ud[0] == 0)
            goto L1a6d6c;
        r[4].ud[0] = sx(gWord(call, r[16].uw[0]));
        if (r[4].ud[0] == 0)
            goto L1a6a28;
        if (call.callGuest(8, 0x19a8b0, 0x1a6a0c)) // CMapParts::GetRotY
            return;
    L1a6a0c:
        r[4].ud[0] = 1;
        if (r[2].ud[0] != r[4].ud[0])
            goto L1a6a28;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x4) = r[4].uw[0];
    L1a6a28:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x100));
        if (r[3].ud[0] == 0)
            goto L1a6a84;
        r[2].ud[0] = 0xa;
        gWord(call, call.sp() + 0x480) = r[2].uw[0];
        gWord(call, call.sp() + 0x484) = 0;
        r[2].ud[0] = 4;
        gWord(call, call.sp() + 0x488) = r[2].uw[0];
        r[2].ud[0] = 5;
        gWord(call, call.sp() + 0x48c) = r[2].uw[0];
        r[4] = r[17];
        r[5].ud[0] = 1;
        r[6] = {};
        r[7].ud[0] = sx(call.sp() + 0x480);
        if (call.callGuest(8, 0x1a61e0, 0x1a6a68)) // CEditGround::CheckPartsRect
            return;
    L1a6a68:
        if (r[2].ud[0] == 0)
            goto L1a6a84;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x8) = r[4].uw[0];
    L1a6a84:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x200));
        if (r[3].ud[0] == 0)
            goto L1a6ae0;
        r[5].ud[0] = 2;
        gWord(call, call.sp() + 0x490) = r[5].uw[0];
        r[2].ud[0] = 8;
        gWord(call, call.sp() + 0x494) = r[2].uw[0];
        r[2].ud[0] = 9;
        gWord(call, call.sp() + 0x498) = r[2].uw[0];
        r[2].ud[0] = 4;
        gWord(call, call.sp() + 0x49c) = r[2].uw[0];
        r[4] = r[17];
        r[6] = {};
        r[7].ud[0] = sx(call.sp() + 0x490);
        if (call.callGuest(8, 0x1a61e0, 0x1a6ac4)) // CEditGround::CheckPartsRect
            return;
    L1a6ac4:
        if (r[2].ud[0] != 0)
            goto L1a6ae0;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0xc) = r[4].uw[0];
    L1a6ae0:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x300));
        if (r[3].ud[0] == 0)
            goto L1a6b48;
        gWord(call, call.sp() + 0x3c) = 0;
        gWord(call, call.sp() + 0x38) = 0;
        gWord(call, call.sp() + 0x34) = 0;
        gWord(call, call.sp() + 0x30) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = sx(gWord(call, r[16].uw[0] + 0xc00));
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
        if (r[2].ud[0] == 0)
            goto L1a6b48;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x10) = r[4].uw[0];
    L1a6b48:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x400));
        if (r[3].ud[0] == 0)
            goto L1a6bb0;
        gWord(call, call.sp() + 0x4c) = 0;
        gWord(call, call.sp() + 0x48) = 0;
        gWord(call, call.sp() + 0x44) = 0;
        gWord(call, call.sp() + 0x40) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(gWord(call, r[16].uw[0] + 0x600));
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
        if (r[2].ud[0] == 0)
            goto L1a6bb0;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x14) = r[4].uw[0];
    L1a6bb0:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x500));
        if (r[3].ud[0] == 0)
            goto L1a6c38;
        gWord(call, call.sp() + 0x5c) = 0;
        gWord(call, call.sp() + 0x58) = 0;
        gWord(call, call.sp() + 0x54) = 0;
        gWord(call, call.sp() + 0x50) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(gWord(call, r[16].uw[0] + 0x800));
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
        if (r[2].ud[0] == 0)
            goto L1a6c38;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = {};
        if (call.callGuest(8, 0x158320, 0x1a6c18)) // CSaveData::GetGameIntFlag
            return;
    L1a6c18:
        r[3].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1a6c38;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x18) = r[4].uw[0];
    L1a6c38:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x600));
        if (r[3].ud[0] == 0)
            goto L1a6ca0;
        gWord(call, call.sp() + 0x6c) = 0;
        gWord(call, call.sp() + 0x68) = 0;
        gWord(call, call.sp() + 0x64) = 0;
        gWord(call, call.sp() + 0x60) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(gWord(call, r[16].uw[0] + 0x100));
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
        if (r[2].ud[0] != 0)
            goto L1a6ca0;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x1c) = r[4].uw[0];
    L1a6ca0:
        r[3].ud[0] = sx(gWord(call, r[16].uw[0] + 0x700));
        if (r[3].ud[0] == 0)
            goto L1a6d6c;
        gWord(call, call.sp() + 0x47c) = 0;
        gWord(call, call.sp() + 0x478) = 0;
        gWord(call, call.sp() + 0x474) = 0;
        gWord(call, call.sp() + 0x470) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x470);
        r[6].ud[0] = sx(gWord(call, r[16].uw[0] + 0x700));
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x1a62c0, 0x1a6cd4)) // CEditGround::GetRectParts
            return;
    L1a6cd4:
        r[4].ud[0] = sx(gWord(call, r[17].uw[0] + 0x4));
        r[5].ud[0] = sx(call.sp() + 0x470);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7].ud[0] = 0x100;
        if (call.callGuest(8, 0x16fb50, 0x1a6cec)) // CEditArea::GetPartsRect
            return;
    L1a6cec:
        r[5] = {};
        r[6] = {};
        goto L1a6d60;
    L1a6cfc:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[4].ud[0] = sx(gWord(call, r[3].uw[0] + 0x70));
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[4].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[3].uw[0] + 0x120));
        r[1].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1a6d34;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1a6d34:
        r[3].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1a6d5c;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x5030));
        gWord(call, r[3].uw[0] + 0x20) = r[4].uw[0];
        goto L1a6d6c;
    L1a6d5c:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1a6d60:
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a6cfc))
                return;
            goto L1a6cfc;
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
        gWord(call, call.sp() + 0xac) = r[8].uw[0];
        gWord(call, call.sp() + 0xa8) = r[9].uw[0];
        r[30] = r[10];
        r[22] = r[11];
        r[17] = r[5];
        r[2].ud[0] = sx(gWord(call, r[5].uw[0] + 0x4));
        r[16].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(gWord(call, r[16].uw[0] + 0x4));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331b0;
        if (call.callGuest(8, 0x1278a0, 0x182920)) // CDataAlloc2_1_::Alloc
            return;
    L182920:
        r[19] = r[2];
        r[6].ud[0] = sx(gWord(call, r[16].uw[0] + 0x4));
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1033b0, 0x182938)) // memcpy
            return;
    L182938:
        r[2].ud[0] = sx(gWord(call, r[16].uw[0] + 0x3c));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        gWord(call, r[19].uw[0] + 0x3c) = r[2].uw[0];
        r[18] = {};
        goto L18297c;
    L182950:
        r[3].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x58);
        r[2].ud[0] = sx(gWord(call, r[2].uw[0] + 0x58));
        if (r[2].ud[0] == 0)
            goto L182978;
        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(gWord(call, r[2].uw[0] + 0x58));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        gWord(call, r[4].uw[0]) = r[2].uw[0];
    L182978:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L18297c:
        r[2].ud[0] = sd(r[18].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x182950))
                return;
            goto L182950;
        }
        r[2].ud[0] = sx(gWord(call, r[16].uw[0] + 0x70));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        gWord(call, r[19].uw[0] + 0x70) = r[2].uw[0];
        r[3].ud[0] = sx(gWord(call, r[19].uw[0] + 0x70));
        r[18] = {};
        goto L1829ac;
    L1829a4:
        r[3].ud[0] = sx(r[3].uw[0] + 0xc0);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1829ac:
        r[4].ud[0] = sx(gWord(call, r[19].uw[0] + 0x74));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1829a4))
                return;
            goto L1829a4;
        }
        gWord(call, r[21].uw[0] + 0x10c) = r[4].uw[0];
        r[2].ud[0] = sx(gWord(call, r[19].uw[0] + 0x70));
        gWord(call, r[21].uw[0] + 0x110) = r[2].uw[0];
        if (r[22].ud[0] == 0)
            goto L1829f0;
        r[4] = r[21];
        r[5] = r[22];
        r[2].ud[0] = 0x1d40000;
        r[6].ud[0] = 0x1d3a050;
        if (call.callGuest(8, 0x1837a0, 0x1829e8)) // CopyCMapParts
            return;
    L1829e8:
        goto L182b28;
    L1829f0:
        r[2].ud[0] = 0x270000;
        r[5].ud[0] = 0x2698f0;
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[3].ud[0] = 2;
    L182a00:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x182a00))
                return;
            goto L182a00;
        }
        f[2] = gWord(call, r[5].uw[0]);
        gWord(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x58));
        if (sd(r[2].ud[0]) <= 0)
            goto L182a44;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x48));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xb0) = r[2].uw[0];
        goto L182a50;
    L182a44:
        r[2] = r[19];
        goto L182fd0;
    L182a50:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x5c));
        if (sd(r[2].ud[0]) <= 0)
            goto L182a68;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x4c));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xb4) = r[2].uw[0];
    L182a68:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x60));
        if (sd(r[2].ud[0]) <= 0)
            goto L182a80;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x50));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xb8) = r[2].uw[0];
    L182a80:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x64));
        if (sd(r[2].ud[0]) <= 0)
            goto L182a98;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x54));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xbc) = r[2].uw[0];
    L182a98:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x94));
        if (sd(r[2].ud[0]) <= 0)
            goto L182ab0;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x90));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xc0) = r[2].uw[0];
    L182ab0:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x7c));
        if (sd(r[2].ud[0]) <= 0)
            goto L182ac8;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0x78));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xc4) = r[2].uw[0];
    L182ac8:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0xac));
        if (sd(r[2].ud[0]) <= 0)
            goto L182ae0;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0xa8));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xc8) = r[2].uw[0];
    L182ae0:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0xdc));
        if (sd(r[2].ud[0]) <= 0)
            goto L182af8;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0xd8));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xcc) = r[2].uw[0];
    L182af8:
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0xc4));
        if (sd(r[2].ud[0]) <= 0)
            goto L182b10;
        r[2].ud[0] = sx(gWord(call, r[17].uw[0] + 0xc0));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        gWord(call, call.sp() + 0xd0) = r[2].uw[0];
    L182b10:
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[4] = r[21];
        r[2].ud[0] = 0x1d40000;
        r[6].ud[0] = 0x1d3a050;
        if (call.callGuest(8, 0x19b790, 0x182b28)) // LoadMapObject
            return;
    L182b28:
        r[3] = {};
        goto L182b44;
    L182b34:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        gWord(call, r[2].uw[0] + 0xe0) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L182b44:
        r[2].ud[0] = sd(r[3].ud[0]) < 9 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x182b34))
                return;
            goto L182b34;
        }
        r[3] = {};
        goto L182b74;
    L182b5c:
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
        r[4].ud[0] = sx(gWord(call, r[2].uw[0] + 0xb0));
        r[2].ud[0] = sx(r[5].uw[0] + call.sp());
        gWord(call, r[2].uw[0] + 0xe0) = r[4].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L182b74:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x182b5c))
                return;
            goto L182b5c;
        }
        r[2].ud[0] = sx(gWord(call, r[21].uw[0] + 0xd4));
        gWord(call, call.sp() + 0xf0) = r[2].uw[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x1574f0, 0x182b94)) // CMapObject::GetCollisionFrame
            return;
    L182b94:
        gWord(call, call.sp() + 0xf4) = r[2].uw[0];
        r[2].ud[0] = sx(gWord(call, r[21].uw[0] + 0xd8));
        gWord(call, call.sp() + 0xf8) = r[2].uw[0];
        r[2].ud[0] = sx(gWord(call, r[21].uw[0] + 0x104));
        gWord(call, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(gWord(call, r[21].uw[0] + 0xdc));
        if (r[4].ud[0] != 0)
            goto L182bc0;
        r[2] = {};
        goto L182bf4;
    L182bc0:
        f[12] = gWord(call, r[21].uw[0] + 0x10);
        f[13] = gWord(call, r[21].uw[0] + 0x14);
        f[14] = gWord(call, r[21].uw[0] + 0x18);
        if (call.callGuest(8, 0x127e80, 0x182bd4)) // CFrame::SetPosition
            return;
    L182bd4:
        r[4].ud[0] = sx(gWord(call, r[21].uw[0] + 0xdc));
        f[12] = gWord(call, r[21].uw[0] + 0x60);
        f[13] = gWord(call, r[21].uw[0] + 0x64);
        f[14] = gWord(call, r[21].uw[0] + 0x68);
        if (call.callGuest(8, 0x128dc0, 0x182bec)) // CFrame::SetRotation
            return;
    L182bec:
        r[2].ud[0] = sx(gWord(call, r[21].uw[0] + 0xdc));
    L182bf4:
        gWord(call, call.sp() + 0x100) = r[2].uw[0];
        r[4].ud[0] = sx(gWord(call, call.sp() + 0xe0));
        if (r[4].ud[0] != 0)
            goto L182c10;
        r[2] = {};
        goto L182fd0;
    L182c10:
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x128790, 0x182c20)) // C::GetBoundBox
            return;
    L182c20:
        r[4] = r[21];
        if (call.callGuest(8, 0x1574f0, 0x182c2c)) // CMapObject::GetCollisionFrame
            return;
    L182c2c:
        if (r[2].ud[0] == 0)
            goto L182c68;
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
    L182c68:
        r[4].ud[0] = sx(gWord(call, r[21].uw[0] + 0xdc));
        if (r[4].ud[0] != 0)
            goto L182c80;
        r[2] = {};
        goto L182cb4;
    L182c80:
        f[12] = gWord(call, r[21].uw[0] + 0x10);
        f[13] = gWord(call, r[21].uw[0] + 0x14);
        f[14] = gWord(call, r[21].uw[0] + 0x18);
        if (call.callGuest(8, 0x127e80, 0x182c94)) // CFrame::SetPosition
            return;
    L182c94:
        r[4].ud[0] = sx(gWord(call, r[21].uw[0] + 0xdc));
        f[12] = gWord(call, r[21].uw[0] + 0x60);
        f[13] = gWord(call, r[21].uw[0] + 0x64);
        f[14] = gWord(call, r[21].uw[0] + 0x68);
        if (call.callGuest(8, 0x128dc0, 0x182cac)) // CFrame::SetRotation
            return;
    L182cac:
        r[2].ud[0] = sx(gWord(call, r[21].uw[0] + 0xdc));
    L182cb4:
        if (r[2].ud[0] == 0)
            goto L182cf0;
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
    L182cf0:
        r[4].ud[0] = sx(r[21].uw[0] + 0x130);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x182d04)) // memcpy
            return;
    L182d04:
        r[17] = {};
        goto L182d44;
    L182d10:
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(gHalf(call, r[2].uw[0] + 0x268)));
        if (sd(r[3].ud[0]) <= 0)
            goto L182d40;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[5].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x165dd0, 0x182d40)) // InitObjAnime
            return;
    L182d40:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L182d44:
        r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x182d10))
                return;
            goto L182d10;
        }
        r[6].ud[0] = sx(gWord(call, r[19].uw[0] + 0x70));
        r[4] = r[21];
        r[5].ud[0] = sx(r[20].uw[0] + 0x2c8);
        r[7].ud[0] = sx(gWord(call, r[19].uw[0] + 0x74));
        r[8] = r[30];
        r[9].ud[0] = 0x100;
        if (call.callGuest(8, 0x183d50, 0x182d70)) // EdInitEventPoint
            return;
    L182d70:
        r[4].ud[0] = sx(gpWord(call, -0x6fa0));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] - 0x5db0));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        gWord(call, r[1].uw[0] - 0x5db0) = r[2].uw[0];
        r[17].ud[0] = sx(gWord(call, r[19].uw[0] + 0x70));
        r[18] = {};
        goto L182f5c;
    L182da0:
        r[6].ud[0] = sx(gWord(call, r[17].uw[0] + 0x24));
        if (sd(r[6].ud[0]) <= 0)
            goto L182e00;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().mapNo);
        if (call.callGuest(8, 0x158500, 0x182dbc)) // CSaveData::GetMapInitFlag
            return;
    L182dbc:
        if (r[2].ud[0] != 0)
            goto L182e00;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().mapNo);
        r[6].ud[0] = sx(gWord(call, r[17].uw[0] + 0x24));
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x1585a0, 0x182ddc)) // CSaveData::SetMapInitFlag
            return;
    L182ddc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(gByte(call, r[17].uw[0] + 0x28)));
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[7].ud[0] = r[2].ud[0] & 0xff;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().mapNo);
        r[6].ud[0] = sx(gWord(call, r[17].uw[0] + 0x24));
        if (call.callGuest(8, 0x158440, 0x182e00)) // CSaveData::SetMapFlag
            return;
    L182e00:
        r[4] = r[21];
        r[5] = r[17];
        r[6].ud[0] = sx(gWord(call, call.sp() + 0xac));
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x172ac0, 0x182e18)) // EnterPartsEffect
            return;
    L182e18:
        r[2].ud[0] = sx(gpWord(call, -0x6fa0));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] - 0x5dc0));
        r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L182e80;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[7].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = 9;
        r[6] = r[17];
        if (call.callGuest(8, 0x166010, 0x182e58)) // InitObjAnime
            return;
    L182e58:
        if (r[2].ud[0] == 0)
            goto L182e80;
        r[3].ud[0] = sx(gpWord(call, -0x6fa0));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(gWord(call, r[1].uw[0] - 0x5dc0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        gWord(call, r[1].uw[0] - 0x5dc0) = r[2].uw[0];
    L182e80:
        r[3].ud[0] = sx(gWord(call, r[17].uw[0] + 0x10));
        r[2].ud[0] = 9;
        if (r[3].ud[0] != r[2].ud[0])
            goto L182f0c;
        r[4].ud[0] = sx(gpWord(call, -0x6fa0));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] - 0x5db4));
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        gWord(call, r[1].uw[0] - 0x5db4) = r[2].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(gWord(call, call.sp() + 0xa8));
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(gpWord(call, -0x6fa0));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(gWord(call, r[1].uw[0] - 0x5db4));
        r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L182f54;
        r[5].ud[0] = sx(r[17].uw[0] + 0x30);
        r[4] = r[20];
        if (call.callGuest(8, 0x105568, 0x182ee8)) // strcpy
            return;
    L182ee8:
        f[12] = gWord(call, r[17].uw[0] + 0x18);
        if (call.callGuest(8, 0x1740f0, 0x182ef4)) // ConvertTime
            return;
    L182ef4:
        gWord(call, r[20].uw[0] + 0x18) = f[0];
        f[12] = gWord(call, r[17].uw[0] + 0x1c);
        if (call.callGuest(8, 0x1740f0, 0x182f04)) // ConvertTime
            return;
    L182f04:
        gWord(call, r[20].uw[0] + 0x1c) = f[0];
        gWord(call, r[20].uw[0] + 0x10) = r[21].uw[0];
    L182f0c:
        r[3].ud[0] = sx(gWord(call, r[17].uw[0] + 0x10));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L182f54;
        r[4].ud[0] = sx(world().editGround);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(gWord(call, r[1].uw[0] + 0x958));
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        gWord(call, r[1].uw[0] + 0x958) = r[2].uw[0];
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        gWord(call, r[1].uw[0] + 0x758) = r[17].uw[0];
        gWord(call, r[17].uw[0] + 0x14) = r[21].uw[0];
    L182f54:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[17].ud[0] = sx(r[17].uw[0] + 0xc0);
    L182f5c:
        r[2].ud[0] = sx(gWord(call, r[19].uw[0] + 0x74));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x182da0))
                return;
            goto L182da0;
        }
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x269920;
        r[5].ud[0] = sx(call.sp() + 0x150);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        f[0] = gWord(call, r[16].uw[0] + 0x24);
        gWord(call, call.sp() + 0x150) = f[0];
        f[0] = gWord(call, r[16].uw[0] + 0x28);
        gWord(call, call.sp() + 0x154) = f[0];
        f[0] = gWord(call, r[16].uw[0] + 0x2c);
        gWord(call, call.sp() + 0x158) = f[0];
        r[4] = r[21];
        r[25].ud[0] = sx(gWord(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(gWord(call, r[25].uw[0] + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x182fac))
            return;
    L182fac:
        r[4] = r[21];
        f[12] = gWord(call, r[16].uw[0] + 0x30);
        f[13] = gWord(call, r[16].uw[0] + 0x34);
        f[14] = gWord(call, r[16].uw[0] + 0x38);
        r[25].ud[0] = sx(gWord(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(gWord(call, r[25].uw[0] + 0x30));
        if (call.callGuest(8, r[25].uw[0], 0x182fcc))
            return;
    L182fcc:
        r[2] = r[19];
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
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        if (r[3].ud[0] != 0)
            goto L18303c;
    L183034:
        goto L1831a8;
    L18303c:
        r[4] = {};
        goto L183060;
    L183048:
        r[2].ud[0] = sx(r[4].uw[0] << 6);
        r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x20) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L183060:
        r[2].ud[0] = sd(r[4].ud[0]) < 9 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x183048))
                return;
            goto L183048;
        }
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1831c0, 0x18307c)) // LoadMapObject
            return;
    L18307c:
        r[4] = {};
        goto L1830a0;
    L183088:
        r[6].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
        r[3].ud[0] = sx(r[6].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x50) = r[5].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1830a0:
        r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x183088))
                return;
            goto L183088;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x50));
        if (r[4].ud[0] == 0)
            goto L1831a8;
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
        if (r[4].ud[0] == 0)
            goto L183110;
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
    L183110:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xdc));
        if (r[4].ud[0] != 0)
            goto L183128;
        r[4] = {};
        goto L18315c;
    L183128:
        f[12] = word(call, r[16].uw[0] + 0x10);
        f[13] = word(call, r[16].uw[0] + 0x14);
        f[14] = word(call, r[16].uw[0] + 0x18);
        if (call.callGuest(8, 0x127e80, 0x18313c)) // CFrame::SetPosition
            return;
    L18313c:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xdc));
        f[12] = word(call, r[16].uw[0] + 0x60);
        f[13] = word(call, r[16].uw[0] + 0x64);
        f[14] = word(call, r[16].uw[0] + 0x68);
        if (call.callGuest(8, 0x128dc0, 0x183154)) // CFrame::SetRotation
            return;
    L183154:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xdc));
    L18315c:
        if (r[4].ud[0] == 0)
            goto L183194;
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
    L183194:
        r[3].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[3].uw[0], &r[4]);
        lq(call.ram, (r[3].uw[0] + 0x10), &r[3]);
        sq(call.ram, (r[16].uw[0] + 0x130), &r[4]);
        sq(call.ram, (r[16].uw[0] + 0x140), &r[3]);
    L1831a8:
        goto out;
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
        if (r[3].ud[0] != 0)
            goto L18a134;
    L18a12c:
        goto L18a140;
    L18a134:
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x18a140)) // SndSePlay
            return;
    L18a140:
        goto out;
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
        if (r[16].ud[0] == 0)
            goto L18a1d8;
        r[5] = {};
        r[6].ud[0] = 0x88;
        if (call.callGuest(8, 0x103568, 0x18a1b8)) // memset
            return;
    L18a1b8:
        r[3].ud[0] = 0x80;
        half(call, r[16].uw[0] + 0x22) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[16].uw[0] + 0x20) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[16].uw[0] + 0x1e) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[16].uw[0] + 0x1c) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[16].uw[0] + 0x12) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[16].uw[0] + 0x10) = static_cast<uint16_t>(r[3].uw[0]);
    L18a1d8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18a190, 0x18a1b8);

    // GetObjAnime(int): a leaf (no calls).
    DC_ROUTINE(0x18a1f0, "GetObjAnime__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L18a204;
        r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L18a210;
    L18a204:
        r[2] = {};
        goto L18a228;
    L18a210:
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = 0x1d3e5a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L18a228:
        return;
    }
}
