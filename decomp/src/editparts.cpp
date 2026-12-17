// The town editor's parts (Georama): CEditPartsInfo (each part's state, methods at 0x199f90..) and CEditGround's
// placed objects (0x1a1880..), and the sprite table. The info lives in the save data (save_data + 0x6E4 on): its
// requests and completed events (GetRequest, GetCompEvent, SetCompEvent), the next parts, Clear and Initialize.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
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
        float word(const Call &call, uint32_t a) { return ps2::value(*Ptr<uint32_t>{call.ram, a}); }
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
        const float left = word(call, self + 0x10), near = word(call, self + 0x18), cell = word(call, self + 0x20);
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
            float fx = ps2::sub(call.farg(0), word(call, self + 0x10));
            call.leaveF(21, ps2::sub(call.farg(1), word(call, self + 0x14)));
            float fz = ps2::sub(call.farg(2), word(call, self + 0x18));
            const float half = word(call, call.gpRelative(-0x7f80));
            fx = ps2::add(fx, half), fz = ps2::add(fz, half);
            call.leaveF(20, fz);
            const float size = word(call, self + 0x20);
            call.leaveF(0, size);
            call.leaveF(12, fdiv(call, fx, size));
        }
        if (call.callGuest(8, 0x1110b0, 0x16d8d4))
            return;
    x:
        *Ptr<uint32_t>{call.ram, r[16].uw[0]} = r[2].uw[0];
        call.leaveF(0, word(call, r[17].uw[0] + 0x24));
        call.leaveF(12, fdiv(call, ps2::value(call.ctx->fu[21]), ps2::value(call.ctx->fu[0])));
        if (call.callGuest(8, 0x1110b0, 0x16d8e8))
            return;
    y:
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 4} = r[2].uw[0];
        call.leaveF(0, word(call, r[17].uw[0] + 0x20));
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
            const float product = ps2::mul(ps2::fromInt(static_cast<int32_t>(call.arg(2 + a))), word(call, self + size[a]));
            const float sum = ps2::add(word(call, self + 0x10 + 4 * a), product);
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
        for (int16_t flag : {int16_t(-0x6f78), int16_t(-0x6f68), int16_t(-0x6f58)})
        {
            r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.gpRelative(flag)});
            if (r[2].ud[0] != 0)
                goto yes;
        }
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
    // pending (gp - 0x6F58) or one of a lower priority (edFadePriority below this one): the event and its priority
    // kept, the fade to black started (0x189790: colour 0, 0, 0 over 60 frames); 1. Otherwise 0.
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
        r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.gpRelative(-0x6f58)});
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.edFadePriority));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto no;
        }
        *Ptr<uint32_t>{call.ram, call.gpRelative(-0x6f58)} = r[4].uw[0];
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
}
