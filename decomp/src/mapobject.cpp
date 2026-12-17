// The map's objects set up: CMapObject's and CMapParts' constructors and Initialize, CObjectFrame's Initialize (the
// frame a map object is drawn with).
#include "dc/decomp/routine.h"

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
        word(call, r[16].uw[0] + 0xa0) = r[2].uw[0];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x157460, 0x1579ac)) // CObject::Initialize
            return;
    L1579ac:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1490;
        word(call, r[16].uw[0] + 0xa0) = r[2].uw[0];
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
        word(call, r[16].uw[0] + 0xe8) = r[3].uw[0];
        word(call, r[16].uw[0] + 0xe4) = r[3].uw[0];
        word(call, r[16].uw[0] + 0xd4) = 0;
        word(call, r[16].uw[0] + 0xd8) = 0;
        word(call, r[16].uw[0] + 0xd0) = 0;
        word(call, r[16].uw[0] + 0xdc) = 0;
        r[3].ud[0] = 0xffffffffc1000000ull;
        word(call, r[16].uw[0] + 0xe0) = r[3].uw[0];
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
        word(call, r[16].uw[0] + 0xa0) = r[2].uw[0];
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
        word(call, r[16].uw[0] + 0x108) = 0;
        word(call, r[16].uw[0] + 0xfc) = 0;
        word(call, r[16].uw[0] + 0x100) = 0;
        word(call, r[16].uw[0] + 0x104) = 0;
        word(call, r[16].uw[0] + 0x1d4) = 0;
        word(call, r[16].uw[0] + 0x1d0) = 0;
        word(call, r[16].uw[0] + 0xf8) = 0;
        word(call, r[16].uw[0] + 0x114) = 0;
        word(call, r[16].uw[0] + 0x118) = 0;
        r[3].ud[0] = sx(0xffffffff);
        word(call, r[16].uw[0] + 0xf4) = r[3].uw[0];
        word(call, r[16].uw[0] + 0xf0) = r[3].uw[0];
        word(call, r[16].uw[0] + 0x11c) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        word(call, r[16].uw[0] + 0x120) = r[3].uw[0];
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
        word(call, r[16].uw[0] + 0x10c) = 0;
        word(call, r[16].uw[0] + 0x110) = 0;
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
        word(call, r[17].uw[0] + 0xc0) = 0;
        r[4].ud[0] = 1;
        word(call, r[17].uw[0] + 0xc4) = r[4].uw[0];
        word(call, r[17].uw[0] + 0xb0) = r[16].uw[0];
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
        word(call, r[17].uw[0] + 0x90) = r[3].uw[0];
        word(call, r[17].uw[0] + 0x94) = r[3].uw[0];
        word(call, r[17].uw[0] + 0x98) = r[3].uw[0];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x157460, 0x157488, 0x1574a0);
}
