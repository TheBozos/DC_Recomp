// The background file reads: up to 32 requests (ReadBGRequest at 0x1CBB0C0, 0x9C bytes each: + 0x00 in use,
// + 0x04 the read under way, + 0x08 done, + 0x0C the name, + 0x8C the destination, + 0x90 the size, + 0x94 the first
// sector, + 0x98 the sector count), served one at a time, once a frame. The frame noted and a frame count left guest
// RAM for the native world (world.h: readBg...).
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
        constexpr uint32_t kRequests = 0x1cbb0c0, kRequestSize = 0x9c;
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // void InitReadBG(): every request free; no frame served yet. a1 the request, v1 its address (i * 39 * 4).
    DC_ROUTINE(0x13ea50, "InitReadBG__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x13ea5c)
            goto clear;
        r[5] = {};
        for (;;)
        {
            r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13ea5c))
                return;
        clear:
            r[4].ud[0] = sx(r[5].uw[0] * kRequestSize);
            r[3].ud[0] = sx(kRequests + r[4].uw[0]);
            DC_FIELD(ReadBGRequest, busy, call.ram, r[3].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        }
        r[3].ud[0] = sx(0xffffffffu);
        world().readBgFrame = -1, world().readBgFrames = 0;
    }
    DC_RESUMES(0x13ea50, 0x13ea5c);

    // void ReadBG(): once a vsync (MGGetVSyncCount): the first request in use and not done (s0) either started
    // (sceCdRead(first sector, sectors, destination, mode at sp + 0x2C: 0, 1, 0), the read's id kept) or, under way,
    // polled (sceCdSync(1); finished: sceCdGetError, an error printed and the read restarted, else done). a0 the index.
    DC_ROUTINE(0x13ece0, "ReadBG__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13ecf4: goto counted;
        case 0x13ed34: goto request;
        case 0x13edb4: goto started;
        case 0x13edd4: goto synced;
        case 0x13ede4: goto checked;
        case 0x13ee00: goto printed;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x12c210, 0x13ecf4)) // MGGetVSyncCount
            return;
    counted:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.readBgFrame));
        if (r[3].ud[0] != r[2].ud[0])
        {
            w.readBgFrame = static_cast<int32_t>(r[2].uw[0]);
            w.readBgFrames += 1;
            r[3].ud[0] = sx(static_cast<uint32_t>(w.readBgFrames));
            *at(call.ram, call.sp() + 0x2c, 1) = 0;
            r[3].ud[0] = 1;
            *at(call.ram, call.sp() + 0x2d, 1) = 1;
            *at(call.ram, call.sp() + 0x2e, 1) = 0;
            r[3].ud[0] = 0x1cc0000;
            r[16].ud[0] = kRequests;
            r[4] = {};
            for (;;)
            {
                r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13ed34))
                    return;
            request:
                r[3].ud[0] = sx(DC_FIELD(ReadBGRequest, busy, call.ram, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = sx(DC_FIELD(ReadBGRequest, readId, call.ram, r[16].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(ReadBGRequest, done, call.ram, r[16].uw[0]));
                    if (r[3].ud[0] == 0)
                        break;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 1);
                r[16].ud[0] = sx(r[16].uw[0] + kRequestSize);
            }
            r[3].ud[0] = 0x20;
            if (r[4].ud[0] != 0x20)
            {
                r[3].ud[0] = sx(DC_FIELD(ReadBGRequest, readId, call.ram, r[16].uw[0]));
                if (r[3].ud[0] == 0)
                {
                    w.readBgFrames = 0;
                    r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, firstSector, call.ram, r[16].uw[0]));
                    r[5].ud[0] = sx(DC_FIELD(ReadBGRequest, sectorCount, call.ram, r[16].uw[0]));
                    r[6].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
                    r[7].ud[0] = sx(call.sp() + 0x2c);
                    if (call.callGuest(8, 0x10a4c0, 0x13edb4)) // sceCdRead
                        return;
                started:
                    DC_FIELD(ReadBGRequest, readId, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto done;
                }
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x10ad98, 0x13edd4)) // sceCdSync(1)
                    return;
            synced:
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x10b6f8, 0x13ede4)) // sceCdGetError
                        return;
                checked:
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = 1;
                        DC_FIELD(ReadBGRequest, done, call.ram, r[16].uw[0]) = 1;
                        goto done;
                    }
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x2990b8;
                    r[5].ud[0] = sx(r[16].uw[0] + 0xc);
                    if (call.callGuest(8, 0x104698, 0x13ee00)) // printf
                        return;
                printed:
                    DC_FIELD(ReadBGRequest, readId, call.ram, r[16].uw[0]) = 0;
                }
            }
        }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x13ece0, 0x13ecf4, 0x13ed34, 0x13edb4, 0x13edd4, 0x13ede4, 0x13ee00);

    // GetReadBGFile(int): a leaf (no calls).
    DC_ROUTINE(0x13ec60, "GetReadBGFile__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L13ec80;
        }
        r[2] = {};
        goto L13ecb0;
    L13ec80:
        r[2].ud[0] = 0x1cc0000;
        r[2].ud[0] = sx(0x1cbb0c0u + (((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) - r[4].uw[0]) << 2));
        r[3].ud[0] = sx(DC_FIELD(ReadBGRequest, busy, call.ram, r[2].uw[0]));
        if (r[3].ud[0] == 0) r[2].ud[0] = 0;
    L13ecb0:
        return;
    }

    // StartReadBG(): it calls InitReadBG.
    DC_ROUTINE(0x13ecc0, "StartReadBG__Fv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13ecd0: goto L13ecd0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x13ea50, 0x13ecd0)) // InitReadBG
            return;
    L13ecd0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13ecc0, 0x13ecd0);
}
