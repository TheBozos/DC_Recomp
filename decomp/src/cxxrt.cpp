// The C++ runtime the game links (CodeWarrior's): operator delete, std::exception and std::bad_exception, terminate
// and unexpected with their default handlers, and the registration of global objects for destruction at exit.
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // __dl(void *): it calls free, __unexpected.
    DC_ROUTINE(0x122550, "__dl__FPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {30, 0}};
        switch (call.from)
        {
        case 0x122564: goto L122564;
        case 0x122574: goto L122574;
        default: break;
        }
        call.open(0x40, saves);
        r[30].ud[0] = sx(call.sp() + 0);
        if (call.callGuest(8, 0x102818, 0x122564)) // free
            return;
    L122564:
        r[29].ud[0] = sx(r[30].uw[0] + 0);
        goto L122580;
        r[4].ud[0] = sx(r[30].uw[0] + 0x20);
        if (call.callGuest(8, 0x122b40, 0x122574)) // __unexpected
            return;
    L122574:
        if (call.checkpoint(32, 0x122574))
            return;
        goto L122574;
        r[29].ud[0] = sx(r[30].uw[0] + 0);
    L122580:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x122550, 0x122564, 0x122574);

    // std::exception::what() const: a leaf (no calls).
    DC_ROUTINE(0x122600, "what__Q23std9exceptionCFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x298cc8;
        return;
    }

    // std::unexpected(): a leaf (no calls).
    DC_ROUTINE(0x122880, "unexpected__3stdFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x122898: goto L122898;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x250b28));
        if (call.callGuest(8, r[2].uw[0], 0x122898))
            return;
    L122898:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x122880, 0x122898);

    // std::terminate(): a leaf (no calls).
    DC_ROUTINE(0x1228b0, "terminate__3stdFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1228c8: goto L1228c8;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x250b20));
        if (call.callGuest(8, r[2].uw[0], 0x1228c8))
            return;
    L1228c8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1228b0, 0x1228c8);

    // std::duhandler(): a leaf (no calls).
    DC_ROUTINE(0x1228e0, "duhandler__3stdFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1228f8: goto L1228f8;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x250b20));
        if (call.callGuest(8, r[2].uw[0], 0x1228f8))
            return;
    L1228f8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1228e0, 0x1228f8);

    // std::dthandler(): it calls abort.
    DC_ROUTINE(0x122910, "dthandler__3stdFv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x122920: goto L122920;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1001a8, 0x122920)) // abort
            return;
    L122920:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x122910, 0x122920);

    // __register_global_object(): a leaf (no calls).
    DC_ROUTINE(0x122930, "__register_global_object", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x2b0000;
        r[3].ud[0] = sx(word(call, 0x2aa000));
        r[2] = r[4];
        word(call, r[6].uw[0]) = r[3].uw[0];
        word(call, r[6].uw[0] + 0x4) = r[5].uw[0];
        word(call, r[6].uw[0] + 0x8) = r[4].uw[0];
        r[1].ud[0] = 0x2b0000;
        word(call, 0x2aa000) = r[6].uw[0];
        return;
    }

    // std::bad_exception::~bad_exception(): it calls __dl, __unexpected.
    DC_ROUTINE(0x122d00, "__dt__Q23std13bad_exceptionFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {30, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x122d50: goto L122d50;
        case 0x122d64: goto L122d64;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        {
            const bool c = r[16].ud[0] == 0;
            r[30].ud[0] = sx(call.sp() + 0);
            if (c)
                goto L122d50;
        }
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1080;
        {
            const bool c = r[16].ud[0] == 0;
            word(call, r[16].uw[0]) = r[2].uw[0];
            if (c)
                goto L122d38;
        }
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1070;
        word(call, r[16].uw[0]) = r[2].uw[0];
    L122d38:
        r[2].ud[0] = r[5].ud[0] << 48;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[2] = r[16];
            if (c)
                goto L122d54;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x122550, 0x122d50)) // __dl
            return;
    L122d50:
        r[2] = r[16];
    L122d54:
        r[29].ud[0] = sx(r[30].uw[0] + 0);
        goto L122d70;
        r[4].ud[0] = sx(r[30].uw[0] + 0x30);
        if (call.callGuest(8, 0x122b40, 0x122d64)) // __unexpected
            return;
    L122d64:
        if (call.checkpoint(32, 0x122d64))
            return;
        goto L122d64;
        r[29].ud[0] = sx(r[30].uw[0] + 0);
    L122d70:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x122d00, 0x122d50, 0x122d64);

    // std::bad_exception::what() const: a leaf (no calls).
    DC_ROUTINE(0x122d90, "what__Q23std13bad_exceptionCFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x298d78;
        return;
    }

    // __construct_array(): a leaf (no calls).
    DC_ROUTINE(0x1222d0, "__construct_array", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x122344: goto L122344;
        case 0x12233c: goto L12233c;
        case 0x1223b0: goto L1223b0;
        case 0x122398: goto L122398;
        default: break;
        }
        call.open(0xb0, saves);
        r[19].ud[0] = sx(call.sp() + 0x94);
        r[21] = r[7];
        word(call, call.sp() + 0x90) = r[4].uw[0];
        r[23].ud[0] = sx(call.sp() + 0x98);
        r[20] = r[8];
        word(call, r[19].uw[0]) = r[21].uw[0];
        r[18].ud[0] = sx(call.sp() + 0x9c);
        word(call, r[23].uw[0]) = r[20].uw[0];
        word(call, r[18].uw[0]) = r[6].uw[0];
        r[3].ud[0] = sx(word(call, r[23].uw[0]));
        r[17].ud[0] = sx(call.sp() + 0xa0);
        r[22] = r[5];
        r[16] = r[4];
        word(call, r[17].uw[0]) = r[3].uw[0];
        word(call, r[17].uw[0]) = 0;
        goto L122358;
        r[5].ud[0] = 1;
    L12233c:
        r[4] = r[16];
        if (call.callGuest(8, r[22].uw[0], 0x122344))
            return;
    L122344:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[16].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        word(call, r[17].uw[0]) = r[3].uw[0];
    L122358:
        r[5].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = r[5].ud[0] < r[20].ud[0] ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            r[5].ud[0] = 1;
            if (call.checkpoint(32, 0x12233c))
                return;
            goto L12233c;
        }
        r[3].ud[0] = sx(word(call, r[23].uw[0]));
        r[1].ud[0] = r[5].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1223d0;
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1223d0;
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[4].ud[0] = sx(word(call, call.sp() + 0x90));
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
        r[16].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        goto L1223c0;
    L122398:
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[5].ud[0] = sx(0xffffffff);
        r[16].ud[0] = sx(r[16].uw[0] - r[3].uw[0]);
        r[4] = r[16];
        if (call.callGuest(8, r[2].uw[0], 0x1223b0))
            return;
    L1223b0:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[17].uw[0]) = r[3].uw[0];
    L1223c0:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x122398))
                return;
            goto L122398;
        }
    L1223d0:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1222d0, 0x122344, 0x12233c, 0x1223b0, 0x122398);

    // __construct_new_array(): a leaf (no calls).
    DC_ROUTINE(0x122400, "__construct_new_array", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x122490: goto L122490;
        case 0x122488: goto L122488;
        case 0x1224f8: goto L1224f8;
        case 0x1224e0: goto L1224e0;
        default: break;
        }
        call.open(0xc0, saves);
        r[22] = r[5];
        r[21] = r[7];
        r[20] = r[8];
        {
            const bool c = r[4].ud[0] == 0;
            r[16] = r[4];
            if (c)
                goto L122518;
        }
        word(call, r[16].uw[0]) = r[21].uw[0];
        word(call, r[16].uw[0] + 0x4) = r[20].uw[0];
        {
            const bool c = r[22].ud[0] == 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x10);
            if (c)
                goto L122518;
        }
        r[19].ud[0] = sx(call.sp() + 0xa4);
        word(call, call.sp() + 0xa0) = r[16].uw[0];
        r[30].ud[0] = sx(call.sp() + 0xa8);
        word(call, r[19].uw[0]) = r[21].uw[0];
        r[23].ud[0] = sx(call.sp() + 0xac);
        word(call, r[30].uw[0]) = r[20].uw[0];
        word(call, r[23].uw[0]) = r[6].uw[0];
        r[2].ud[0] = sx(word(call, r[30].uw[0]));
        r[18].ud[0] = sx(call.sp() + 0xb0);
        r[17] = r[16];
        word(call, r[18].uw[0]) = r[2].uw[0];
        word(call, r[18].uw[0]) = 0;
        goto L1224a0;
        r[5].ud[0] = 1;
    L122488:
        r[4] = r[17];
        if (call.callGuest(8, r[22].uw[0], 0x122490))
            return;
    L122490:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[17].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[18].uw[0]) = r[2].uw[0];
    L1224a0:
        r[4].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = r[4].ud[0] < r[20].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = 1;
            if (c)
            {
                if (call.checkpoint(32, 0x122488))
                    return;
                goto L122488;
            }
        }
        r[2].ud[0] = sx(word(call, r[30].uw[0]));
        r[1].ud[0] = r[4].ud[0] < r[2].ud[0] ? 1 : 0;
        {
            const bool c = r[1].ud[0] == 0;
            r[2] = r[16];
            if (c)
                goto L12251c;
        }
        r[2].ud[0] = sx(word(call, r[23].uw[0]));
        if (r[2].ud[0] == 0)
            goto L122518;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        goto L122508;
    L1224e0:
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[23].uw[0]));
        r[5].ud[0] = sx(0xffffffff);
        r[17].ud[0] = sx(r[17].uw[0] - r[3].uw[0]);
        r[4] = r[17];
        if (call.callGuest(8, r[2].uw[0], 0x1224f8))
            return;
    L1224f8:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        word(call, r[18].uw[0]) = r[2].uw[0];
    L122508:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1224e0))
                return;
            goto L1224e0;
        }
    L122518:
        r[2] = r[16];
    L12251c:
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x122400, 0x122490, 0x122488, 0x1224f8, 0x1224e0);

    // std::exception::~exception(): it calls __dl, __unexpected.
    DC_ROUTINE(0x122590, "__dt__Q23std9exceptionFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {30, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1225cc: goto L1225cc;
        case 0x1225dc: goto L1225dc;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        {
            const bool c = r[16].ud[0] == 0;
            r[30].ud[0] = sx(call.sp() + 0);
            if (c)
                goto L1225cc;
        }
        r[3].ud[0] = 0x2a0000;
        r[2].ud[0] = r[5].ud[0] << 48;
        r[3].ud[0] = 0x2a1070;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            word(call, r[16].uw[0]) = r[3].uw[0];
            if (c)
                goto L1225cc;
        }
        if (call.callGuest(8, 0x122550, 0x1225cc)) // __dl
            return;
    L1225cc:
        r[2] = r[16];
        goto L1225e4;
        r[4].ud[0] = sx(r[30].uw[0] + 0x30);
        if (call.callGuest(8, 0x122b40, 0x1225dc)) // __unexpected
            return;
    L1225dc:
        if (call.checkpoint(32, 0x1225dc))
            return;
        goto L1225dc;
    L1225e4:
        r[29].ud[0] = sx(r[30].uw[0] + 0);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x122590, 0x1225cc, 0x1225dc);

    // __throw_catch_compare(): a leaf (no calls).
    DC_ROUTINE(0x122610, "__throw_catch_compare", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1226ec: goto L1226ec;
        case 0x122714: goto L122714;
        case 0x122748: goto L122748;
        case 0x122768: goto L122768;
        case 0x1226f0: goto L1226f0;
        case 0x1227a8: goto L1227a8;
        case 0x122844: goto L122844;
        default: break;
        }
        dword(call, r[6].uw[0]) = 0;
        {
            const bool c = r[5].ud[0] != 0;
            r[2] = r[5];
            if (c)
                goto L122624;
        }
        r[2].ud[0] = 1;
        goto L122874;
    L122624:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        r[3].ud[0] = 0x50;
        if (r[7].ud[0] != r[3].ud[0])
            goto L12269c;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[3].ud[0] = 0x43;
        if (r[7].ud[0] != r[3].ud[0])
            goto L12264c;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L12264c:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[3].ud[0] = 0x56;
        if (r[7].ud[0] != r[3].ud[0])
            goto L122660;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L122660:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x76;
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[2] = r[5];
            if (c)
                goto L12269c;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[2].ud[0] = 0x50;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = 1;
            if (c)
                goto L122690;
        }
        r[2].ud[0] = 0x2a;
        if (r[3].ud[0] != r[2].ud[0])
            goto L122698;
        r[2].ud[0] = 1;
    L122690:
        goto L122874;
    L122698:
        r[2] = r[5];
    L12269c:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[3].ud[0] = 0x21;
        {
            const bool c = r[7].ud[0] == r[3].ud[0];
            r[3] = r[4];
            if (c)
                goto L1226d0;
        }
        r[3].ud[0] = 0x2a;
        if (r[7].ud[0] == r[3].ud[0])
            goto L1226cc;
        r[5].ud[0] = 0x52;
        r[9].ud[0] = 0x43;
        r[7].ud[0] = 0x56;
        r[6].ud[0] = 0x50;
        goto L12281c;
    L1226cc:
        r[3] = r[4];
    L1226d0:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        r[4].ud[0] = sx(r[3].uw[0] + 0x1);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        {
            const bool c = r[7].ud[0] == r[3].ud[0];
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            if (c)
                goto L1226ec;
        }
        r[2] = {};
        goto L122874;
    L1226ec:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
    L1226f0:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        {
            const bool c = r[8].ud[0] != r[3].ud[0];
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            if (c)
                goto L122748;
        }
        r[7].ud[0] = 0x21;
        {
            const bool c = r[8].ud[0] != r[7].ud[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x1226ec))
                    return;
                goto L1226ec;
            }
        }
        r[5] = {};
        goto L122730;
        r[3].ud[0] = r[2].ud[0] << 32;
    L122714:
        r[2].ud[0] = r[5].ud[0] << 2;
        r[2].ud[0] = r[2].ud[0] + r[5].ud[0];
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 1;
        r[2].ud[0] = r[3].ud[0] + r[2].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[5].ud[0] = r[2].ud[0] + 0xffffffffffffffd0ull;
    L122730:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        {
            const bool c = r[2].ud[0] != r[7].ud[0];
            r[3].ud[0] = r[2].ud[0] << 32;
            if (c)
            {
                if (call.checkpoint(32, 0x122714))
                    return;
                goto L122714;
            }
        }
        r[2].ud[0] = 1;
        dword(call, r[6].uw[0]) = r[5].ud[0];
        goto L122874;
    L122748:
        r[2] = r[4];
        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[3].ud[0] = 0x21;
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x122748))
                return;
            goto L122748;
        }
    L122768:
        r[2] = r[4];
        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x122768))
                return;
            goto L122768;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[5].uw[0] + 0x1);
            if (c)
                goto L12279c;
        }
        r[2] = {};
        goto L122874;
        r[2].ud[0] = sx(r[5].uw[0] + 0x1);
    L12279c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (call.checkpoint(32, 0x1226f0))
            return;
        goto L1226f0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1227a8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        {
            const bool c = r[3].ud[0] != r[9].ud[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            if (c)
                goto L1227d0;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[3].ud[0] != r[9].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            goto L1227cc;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1227cc:
    L1227d0:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[8].ud[0] != r[9].ud[0])
            goto L1227e4;
        r[2] = {};
        goto L122874;
    L1227e4:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[3].ud[0] != r[7].ud[0])
            goto L122808;
        if (r[8].ud[0] != r[7].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            goto L122804;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L122804:
    L122808:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[3].ud[0] != r[7].ud[0])
            goto L12281c;
        r[2] = {};
        goto L122874;
    L12281c:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[8].ud[0] == r[6].ud[0])
            goto L122830;
        if (r[8].ud[0] != r[5].ud[0])
            goto L122860;
    L122830:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[8].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            if (call.checkpoint(32, 0x1227a8))
                return;
            goto L1227a8;
        }
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        goto L122864;
    L122844:
        if (r[5].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            goto L122858;
        }
        r[2].ud[0] = 1;
        goto L122874;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L122858:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L122860:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
    L122864:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[5].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x122844))
                return;
            goto L122844;
        }
        r[2] = {};
    L122874:
        return;
    }
    DC_RESUMES(0x122610, 0x1226ec, 0x122714, 0x122748, 0x122768, 0x1226f0, 0x1227a8, 0x122844);

    // __initialize_cpp_rts(): a leaf (no calls).
    DC_ROUTINE(0x122960, "__initialize_cpp_rts", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}};
        switch (call.from)
        {
        case 0x12298c: goto L12298c;
        case 0x122980: goto L122980;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        sq(call.ram, call.sp(), &r[16]);
        r[1].ud[0] = r[4].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[1].ud[0] == 0;
            r[16] = r[4];
            if (c)
                goto L1229a0;
        }
    L122980:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, r[2].uw[0], 0x12298c))
            return;
    L12298c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x4);
        r[3].ud[0] = r[16].ud[0] < r[17].ud[0] ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x122980))
                return;
            goto L122980;
        }
    L1229a0:
        lq(call.ram, call.sp(), &r[16]);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x122960, 0x12298c, 0x122980);

    // __DecodeUnsignedNumber(char *, unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x1229c0, "__DecodeUnsignedNumber__FPcPUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = byte(call, r[4].uw[0]);
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
            goto L1229e0;
        r[2].ud[0] = sx(r[3].uw[0] >> 1);
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x1);
        goto L122a58;
    L1229e0:
        r[2].ud[0] = r[3].ud[0] & 0x2;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = byte(call, r[4].uw[0] + 0x1);
            if (c)
                goto L122a04;
        }
        r[2].ud[0] = sx(r[3].uw[0] >> 2);
        r[2].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = r[2].ud[0] | r[7].ud[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x2);
        goto L122a58;
    L122a04:
        r[2].ud[0] = r[3].ud[0] & 0x4;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = byte(call, r[4].uw[0] + 0x2);
            if (c)
                goto L122a30;
        }
        r[2].ud[0] = sx(r[3].uw[0] >> 3);
        r[3].ud[0] = sx(r[2].uw[0] << 16);
        r[2].ud[0] = sx(r[7].uw[0] << 8);
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[6].ud[0] | r[2].ud[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x3);
        goto L122a58;
    L122a30:
        r[2].ud[0] = sx(r[3].uw[0] >> 3);
        r[3].ud[0] = sx(r[2].uw[0] << 24);
        r[2].ud[0] = sx(r[7].uw[0] << 16);
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(r[6].uw[0] << 8);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[3].ud[0] = byte(call, r[4].uw[0] + 0x3);
        r[2].ud[0] = sx(r[4].uw[0] + 0x4);
        r[3].ud[0] = r[3].ud[0] | r[6].ud[0];
        word(call, r[5].uw[0]) = r[3].uw[0];
    L122a58:
        return;
    }

    // __DecodeSignedNumber(char *, int *): a leaf (no calls).
    DC_ROUTINE(0x122a60, "__DecodeSignedNumber__FPcPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
            goto L122a80;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x1);
        goto L122af8;
    L122a80:
        r[2].ud[0] = r[3].ud[0] & 0x2;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = byte(call, r[4].uw[0] + 0x1);
            if (c)
                goto L122aa4;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
        r[2].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = r[2].ud[0] | r[7].ud[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x2);
        goto L122af8;
    L122aa4:
        r[2].ud[0] = r[3].ud[0] & 0x4;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = byte(call, r[4].uw[0] + 0x2);
            if (c)
                goto L122ad0;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
        r[3].ud[0] = sx(r[2].uw[0] << 16);
        r[2].ud[0] = sx(r[7].uw[0] << 8);
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[6].ud[0] | r[2].ud[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x3);
        goto L122af8;
    L122ad0:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
        r[3].ud[0] = sx(r[2].uw[0] << 24);
        r[2].ud[0] = sx(r[7].uw[0] << 16);
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(r[6].uw[0] << 8);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[3].ud[0] = byte(call, r[4].uw[0] + 0x3);
        r[2].ud[0] = sx(r[4].uw[0] + 0x4);
        r[3].ud[0] = r[3].ud[0] | r[6].ud[0];
        word(call, r[5].uw[0]) = r[3].uw[0];
    L122af8:
        return;
    }

    // __end__catch(): a leaf (no calls).
    DC_ROUTINE(0x122b00, "__end__catch", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x122b2c: goto L122b2c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L122b2c;
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        if (r[6].ud[0] == 0)
            goto L122b2c;
        r[5].ud[0] = sx(0xffffffff);
        r[4] = r[3];
        if (call.callGuest(8, r[6].uw[0], 0x122b2c))
            return;
    L122b2c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x122b00, 0x122b2c);

    // __unexpected(): it calls std::unexpected, __DecodeUnsignedNumber, __DecodeSignedNumber, __throw_catch_compare,
    // __throw, __end__catch, std::terminate.
    DC_ROUTINE(0x122b40, "__unexpected", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {30, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x122b6c: goto L122b6c;
        case 0x122b80: goto L122b80;
        case 0x122b8c: goto L122b8c;
        case 0x122b98: goto L122b98;
        case 0x122be8: goto L122be8;
        case 0x122bb4: goto L122bb4;
        case 0x122c2c: goto L122c2c;
        case 0x122c70: goto L122c70;
        case 0x122c38: goto L122c38;
        case 0x122cc8: goto L122cc8;
        case 0x122cd4: goto L122cd4;
        case 0x122cdc: goto L122cdc;
        default: break;
        }
        call.open(0xa0, saves);
        r[16].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
        r[30].ud[0] = sx(call.sp() + 0);
        word(call, r[30].uw[0] + 0x84) = call.sp();
        if (call.callGuest(8, 0x122880, 0x122b6c)) // std::unexpected
            return;
    L122b6c:
        goto L122cd4;
        r[4].ud[0] = sx(r[16].uw[0] + 0x1);
        r[5].ud[0] = sx(r[30].uw[0] + 0x60);
        if (call.callGuest(8, 0x1229c0, 0x122b80)) // __DecodeUnsignedNumber
            return;
    L122b80:
        r[5].ud[0] = sx(r[30].uw[0] + 0x64);
        r[4] = r[2];
        if (call.callGuest(8, 0x1229c0, 0x122b8c)) // __DecodeUnsignedNumber
            return;
    L122b8c:
        r[5].ud[0] = sx(r[30].uw[0] + 0x68);
        r[4] = r[2];
        if (call.callGuest(8, 0x122a60, 0x122b98)) // __DecodeSignedNumber
            return;
    L122b98:
        r[19].ud[0] = sx(r[30].uw[0] + 0x6c);
        word(call, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[30].uw[0] + 0x70);
        r[17].ud[0] = sx(word(call, r[19].uw[0]));
        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[16] = {};
        goto L122c00;
    L122bb4:
        r[7].ud[0] = byte(call, r[17].uw[0] + 0x1);
        r[3].ud[0] = byte(call, r[17].uw[0] + 0x2);
        r[2].ud[0] = byte(call, r[17].uw[0] + 0x3);
        r[5].ud[0] = byte(call, r[17].uw[0]);
        r[6].ud[0] = sx(r[30].uw[0] + 0x88);
        r[7].ud[0] = sx(r[7].uw[0] << 8);
        r[3].ud[0] = sx(r[3].uw[0] << 16);
        r[2].ud[0] = sx(r[2].uw[0] << 24);
        r[5].ud[0] = r[5].ud[0] | r[7].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        r[4] = r[18];
        r[5].ud[0] = r[2].ud[0] | r[3].ud[0];
        if (call.callGuest(8, 0x122610, 0x122be8)) // __throw_catch_compare
            return;
    L122be8:
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x4);
            goto L122bfc;
        }
        r[2].ud[0] = 1;
        goto L122c14;
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
    L122bfc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L122c00:
        r[2].ud[0] = sx(word(call, r[30].uw[0] + 0x60));
        r[2].ud[0] = r[16].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x122bb4))
                return;
            goto L122bb4;
        }
        r[2] = {};
    L122c14:
        if (r[2].ud[0] == 0)
            goto L122c2c;
        r[4] = {};
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x10e128, 0x122c2c)) // __throw
            return;
    L122c2c:
        r[17].ud[0] = sx(word(call, r[19].uw[0]));
        r[16] = {};
        goto L122c88;
    L122c38:
        r[7].ud[0] = byte(call, r[17].uw[0] + 0x1);
        r[6].ud[0] = byte(call, r[17].uw[0]);
        r[5].ud[0] = byte(call, r[17].uw[0] + 0x2);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298ce0;
        r[3].ud[0] = byte(call, r[17].uw[0] + 0x3);
        r[2].ud[0] = sx(r[7].uw[0] << 8);
        r[6].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(r[5].uw[0] << 16);
        r[5].ud[0] = r[2].ud[0] | r[6].ud[0];
        r[6].ud[0] = sx(r[30].uw[0] + 0x90);
        r[2].ud[0] = sx(r[3].uw[0] << 24);
        r[5].ud[0] = r[2].ud[0] | r[5].ud[0];
        if (call.callGuest(8, 0x122610, 0x122c70)) // __throw_catch_compare
            return;
    L122c70:
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x4);
            goto L122c84;
        }
        r[2].ud[0] = 1;
        goto L122c9c;
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
    L122c84:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L122c88:
        r[2].ud[0] = sx(word(call, r[30].uw[0] + 0x60));
        r[2].ud[0] = r[16].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x122c38))
                return;
            goto L122c38;
        }
        r[2] = {};
    L122c9c:
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = sx(r[30].uw[0] + 0x70);
            if (c)
                goto L122ccc;
        }
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1080;
        word(call, r[30].uw[0] + 0x9c) = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298d00;
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = sx(r[30].uw[0] + 0x9c);
        r[6].ud[0] = 0x122d00;
        if (call.callGuest(8, 0x10e128, 0x122cc8)) // __throw
            return;
    L122cc8:
        r[4].ud[0] = sx(r[30].uw[0] + 0x70);
    L122ccc:
        if (call.callGuest(8, 0x122b00, 0x122cd4)) // __end__catch
            return;
    L122cd4:
        if (call.callGuest(8, 0x1228b0, 0x122cdc)) // std::terminate
            return;
    L122cdc:
        r[29].ud[0] = sx(r[30].uw[0] + 0);
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x122b40, 0x122b6c, 0x122b80, 0x122b8c, 0x122b98, 0x122be8, 0x122bb4, 0x122c2c, 0x122c70, 0x122c38,
               0x122cc8, 0x122cd4, 0x122cdc);
}
