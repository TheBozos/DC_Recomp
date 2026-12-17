// The game's own C library string routines (newlib's, linked into the ELF; the engine's library takes memcpy, memset,
// strlen, strcpy, strcmp and the others it knows): strcasecmp through the ctype table, strcat, strncmp and strncpy, a
// doubleword at a time when both strings are aligned. Their bytes are read through at(), so the names they compare in
// the native blocks (the pack files' header names, the sound tables) stay home.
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // int strcasecmp(const char *, const char *): the names compared, each letter lowered first (the ctype table at
    // 0x2967B1: bit 1 an upper-case letter); the difference of the first lowered bytes that differ.
    DC_ROUTINE(0x105238, "strcasecmp", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x105250: goto L105250;
        default: break;
        }
        r[9].ud[0] = r[4].ud[0] + 0;
        r[10].ud[0] = r[5].ud[0] + 0;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[9].uw[0])));
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = byte(call, r[9].uw[0]);
            if (c)
                goto L1052ac;
        }
        r[11].ud[0] = 0x290000;
    L105250:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[10].uw[0])));
        r[2].ud[0] = sx(r[11].uw[0] + 0x67b1);
        r[6].ud[0] = sx(r[6].uw[0] << 24);
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 24));
        r[8].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = byte(call, r[2].uw[0]);
        r[3].ud[0] = sx(r[7].uw[0] + 0x20);
        r[2].ud[0] = byte(call, r[8].uw[0]);
        r[4].ud[0] = r[4].ud[0] & 0x1;
        r[2].ud[0] = r[2].ud[0] & 0x1;
        if (r[4].ud[0] == 0) r[5].ud[0] = r[6].ud[0];
        if (r[2].ud[0] == 0) r[3].ud[0] = r[7].ud[0];
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[7].ud[0] = byte(call, r[9].uw[0]);
            goto L1052b4;
        }
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[9].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = byte(call, r[9].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x105250))
                    return;
                goto L105250;
            }
        }
        r[7].ud[0] = byte(call, r[9].uw[0]);
        goto L1052b4;
    L1052ac:
        r[11].ud[0] = 0x290000;
        r[7].ud[0] = byte(call, r[9].uw[0]);
    L1052b4:
        r[2].ud[0] = sx(r[11].uw[0] + 0x67b1);
        r[6].ud[0] = byte(call, r[10].uw[0]);
        r[8].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[7].uw[0] + 0x20);
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[3].ud[0] = byte(call, r[8].uw[0]);
        r[4].ud[0] = byte(call, r[2].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] + 0x20);
        r[3].ud[0] = r[3].ud[0] & 0x1;
        r[4].ud[0] = r[4].ud[0] & 0x1;
        if (r[3].ud[0] == 0) r[5].ud[0] = r[7].ud[0];
        if (r[4].ud[0] == 0) r[2].ud[0] = r[6].ud[0];
        r[2].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
        return;
    }
    DC_RESUMES(0x105238, 0x105250);

    // char *strcat(char *, const char *): the second string added at the first one's end (its end found a doubleword at
    // a time when aligned, then strcpy).
    DC_ROUTINE(0x1052f0, "strcat", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{16, 0}, {31, 0x10}};
        switch (call.from)
        {
        case 0x105374: goto L105374;
        case 0x1053c4: goto L1053c4;
        case 0x1053e4: goto L1053e4;
        case 0x105408: goto L105408;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = r[16].ud[0] & 0x7;
        if (r[2].ud[0] != 0) // ra saved with s0 (open): the original's sq ra sits in this branch's delay slot
            goto L1053e4;
        r[2].ud[0] = r[16].ud[0] & 0xf;
        r[3].ud[0] = 0x1010000;
        r[3].ud[0] = r[3].ud[0] | 0x101;
        r[3].ud[0] = r[3].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | 0x101;
        r[3].ud[0] = r[3].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | 0x101;
        r[4].ud[0] = 0xffffffff80800000ull;
        r[4].ud[0] = r[4].ud[0] | 0x8080;
        r[4].ud[0] = r[4].ud[0] << 16;
        r[4].ud[0] = r[4].ud[0] | 0x8080;
        r[4].ud[0] = r[4].ud[0] << 16;
        r[4].ud[0] = r[4].ud[0] | 0x8080;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = dword(call, r[16].uw[0]);
            if (c)
                goto L1053a0;
        }
        lq(call.ram, r[16].uw[0], &r[2]);
        r[7] = bozo::mmi::pcpyld(r[3], r[3]);
        r[8] = bozo::mmi::pcpyld(r[4], r[4]);
        r[3] = bozo::mmi::psubb(r[2], r[7]);
        r[2] = bozo::mmi::pnor({}, r[2]);
        r[3] = bozo::mmi::pand(r[3], r[2]);
        r[3] = bozo::mmi::pand(r[3], r[8]);
        r[2] = bozo::mmi::pcpyud(r[3], r[3]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        {
            const bool c = r[3].ud[0] != 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L1053e4;
        }
        r[6].ud[0] = sx(r[4].uw[0] + 0x10);
    L105374:
        lq(call.ram, r[6].uw[0], &r[2]);
        r[3] = bozo::mmi::pnor({}, r[2]);
        r[2] = bozo::mmi::psubb(r[2], r[7]);
        r[2] = bozo::mmi::pand(r[2], r[3]);
        r[2] = bozo::mmi::pand(r[2], r[8]);
        r[3] = bozo::mmi::pcpyud(r[2], r[2]);
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        if (r[2].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            if (call.checkpoint(32, 0x105374))
                return;
            goto L105374;
        }
        r[4].ud[0] = r[6].ud[0] + 0;
        goto L1053e4;
    L1053a0:
        r[7].ud[0] = r[3].ud[0] + 0;
        r[8].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = r[6].ud[0] - r[3].ud[0];
        r[2].ud[0] = ~(0 | r[6].ud[0]);
        r[3].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
        {
            const bool c = r[3].ud[0] != 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L1053e4;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x8);
    L1053c4:
        r[2].ud[0] = dword(call, r[6].uw[0]);
        r[3].ud[0] = ~(0 | r[2].ud[0]);
        r[2].ud[0] = r[2].ud[0] - r[7].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[8].ud[0];
        if (r[2].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            if (call.checkpoint(32, 0x1053c4))
                return;
            goto L1053c4;
        }
        r[4].ud[0] = r[6].ud[0] + 0;
    L1053e4:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            if (call.checkpoint(32, 0x1053e4))
                return;
            goto L1053e4;
        }
        if (call.callGuest(8, 0x105568, 0x105408)) // strcpy
            return;
    L105408:
        r[2].ud[0] = r[16].ud[0] + 0;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1052f0, 0x105374, 0x1053c4, 0x1053e4, 0x105408);

    // int strncmp(const char *, const char *, size_t): at most n bytes compared, a doubleword at a time when both are
    // aligned.
    DC_ROUTINE(0x1057b8, "strncmp", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1057c0: goto L1057c0;
        case 0x105844: goto L105844;
        case 0x1058d8: goto L1058d8;
        case 0x105938: goto L105938;
        default: break;
        }
        {
            const bool c = r[6].ud[0] != 0;
            r[3].ud[0] = r[4].ud[0] | r[5].ud[0];
            if (c)
                goto L1057c8;
        }
    L1057c0:
        { const uint32_t target = r[31].uw[0]; r[2].ud[0] = 0 + 0; call.ctx->pc = target; return; }
    L1057c8:
        r[2].ud[0] = r[3].ud[0] & 0x7;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] + 0;
            if (c)
                goto L105924;
        }
        r[2].ud[0] = r[3].ud[0] & 0xf;
        r[7].ud[0] = r[6].ud[0] < 0x10 ? 1 : 0;
        r[9].ud[0] = 0x1010000;
        r[9].ud[0] = r[9].ud[0] | 0x101;
        r[9].ud[0] = r[9].ud[0] << 16;
        r[9].ud[0] = r[9].ud[0] | 0x101;
        r[9].ud[0] = r[9].ud[0] << 16;
        r[9].ud[0] = r[9].ud[0] | 0x101;
        r[2].ud[0] = r[2].ud[0] | r[7].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L1058a0;
        }
        lq(call.ram, r[4].uw[0], &r[3]);
        r[10] = bozo::mmi::pcpyld(r[9], r[9]);
        lq(call.ram, r[5].uw[0], &r[2]);
        r[8].ud[0] = 0xffffffff80800000ull;
        r[8].ud[0] = r[8].ud[0] | 0x8080;
        r[8].ud[0] = r[8].ud[0] << 16;
        r[8].ud[0] = r[8].ud[0] | 0x8080;
        r[8].ud[0] = r[8].ud[0] << 16;
        r[8].ud[0] = r[8].ud[0] | 0x8080;
        r[3] = bozo::mmi::psubw(r[3], r[2]);
        r[9] = bozo::mmi::pcpyld(r[8], r[8]);
        r[2] = bozo::mmi::pcpyud(r[3], r[4]);
        r[8].ud[0] = r[5].ud[0] + 0;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        {
            const bool c = r[3].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] + 0;
            if (c)
                goto L105924;
        }
        r[6].ud[0] = sx(r[6].uw[0] - 0x10);
    L105844:
        if (r[6].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1057c0))
                return;
            goto L1057c0;
        }
        lq(call.ram, r[7].uw[0], &r[2]);
        r[3] = bozo::mmi::pnor({}, r[2]);
        r[2] = bozo::mmi::psubb(r[2], r[10]);
        r[2] = bozo::mmi::pand(r[2], r[3]);
        r[3] = bozo::mmi::pand(r[2], r[9]);
        r[2] = bozo::mmi::pcpyud(r[3], r[4]);
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x10);
            if (c)
            {
                if (call.checkpoint(32, 0x1057c0))
                    return;
                goto L1057c0;
            }
        }
        r[2].ud[0] = r[6].ud[0] < 0x10 ? 1 : 0;
        lq(call.ram, r[7].uw[0], &r[3]);
        {
            const bool c = r[2].ud[0] != 0;
            r[8].ud[0] = sx(r[8].uw[0] + 0x10);
            if (c)
                goto L105918;
        }
        lq(call.ram, r[8].uw[0], &r[2]);
        r[3] = bozo::mmi::psubw(r[3], r[2]);
        r[2] = bozo::mmi::pcpyud(r[3], r[4]);
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        if (r[2].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] - 0x10);
            if (call.checkpoint(32, 0x105844))
                return;
            goto L105844;
        }
        r[4].ud[0] = r[7].ud[0] + 0;
        goto L10591c;
    L1058a0:
        r[2].ud[0] = r[6].ud[0] < 0x8 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[8].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L105918;
        }
        r[3].ud[0] = dword(call, r[4].uw[0]);
        r[2].ud[0] = dword(call, r[5].uw[0]);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[2].ud[0] = r[6].ud[0] + 0;
            if (c)
                goto L105924;
        }
        r[6].ud[0] = sx(r[6].uw[0] - 0x8);
        r[10].ud[0] = 0xffffffff80800000ull;
        r[10].ud[0] = r[10].ud[0] | 0x8080;
        r[10].ud[0] = r[10].ud[0] << 16;
        r[10].ud[0] = r[10].ud[0] | 0x8080;
        r[10].ud[0] = r[10].ud[0] << 16;
        r[10].ud[0] = r[10].ud[0] | 0x8080;
    L1058d8:
        if (r[6].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1057c0))
                return;
            goto L1057c0;
        }
        r[2].ud[0] = dword(call, r[7].uw[0]);
        r[3].ud[0] = ~(0 | r[2].ud[0]);
        r[2].ud[0] = r[2].ud[0] - r[9].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[10].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x8);
            if (c)
            {
                if (call.checkpoint(32, 0x1057c0))
                    return;
                goto L1057c0;
            }
        }
        r[2].ud[0] = r[6].ud[0] < 0x8 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[8].ud[0] = sx(r[8].uw[0] + 0x8);
            if (c)
                goto L105918;
        }
        r[3].ud[0] = dword(call, r[7].uw[0]);
        r[2].ud[0] = dword(call, r[8].uw[0]);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[6].ud[0] = sx(r[6].uw[0] - 0x8);
            if (call.checkpoint(32, 0x1058d8))
                return;
            goto L1058d8;
        }
    L105918:
        r[4].ud[0] = r[7].ud[0] + 0;
    L10591c:
        r[5].ud[0] = r[8].ud[0] + 0;
        r[2].ud[0] = r[6].ud[0] + 0;
    L105924:
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = sx(r[6].uw[0] - 0x1);
            if (c)
                goto L105960;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        goto L105954;
    L105938:
        if (r[6].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1057c0))
                return;
            goto L1057c0;
        }
        {
            const bool c = r[7].ud[0] == 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x1057c0))
                    return;
                goto L1057c0;
            }
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
    L105954:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[7].ud[0] = byte(call, r[4].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x105938))
                    return;
                goto L105938;
            }
        }
    L105960:
        r[2].ud[0] = byte(call, r[5].uw[0]);
        r[3].ud[0] = byte(call, r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        return;
    }
    DC_RESUMES(0x1057b8, 0x1057c0, 0x105844, 0x1058d8, 0x105938);

    // char *strncpy(char *, const char *, size_t): at most n bytes copied, the rest of the n filled with zeros.
    DC_ROUTINE(0x105970, "strncpy", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x105aa0: goto L105aa0;
        case 0x105ad8: goto L105ad8;
        case 0x105b08: goto L105b08;
        default: break;
        }
        r[8].ud[0] = r[4].ud[0] + 0;
        r[7].ud[0] = r[5].ud[0] | r[4].ud[0];
        r[10].ud[0] = 0x10;
        r[2].ud[0] = r[7].ud[0] & 0x7;
        r[9].ud[0] = 8;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[7].ud[0] & 0xf;
            if (c)
                goto L105ad8;
        }
        if (r[2].ud[0] == 0) r[9].ud[0] = r[10].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] < r[9].ud[0] ? 1 : 0;
            if (c)
                goto L105a44;
        }
        if (r[2].ud[0] != 0)
            goto L105ad8;
        r[7].ud[0] = 0x1010000;
        r[7].ud[0] = r[7].ud[0] | 0x101;
        r[7].ud[0] = r[7].ud[0] << 16;
        r[7].ud[0] = r[7].ud[0] | 0x101;
        r[7].ud[0] = r[7].ud[0] << 16;
        r[7].ud[0] = r[7].ud[0] | 0x101;
        lq(call.ram, r[5].uw[0], &r[3]);
        r[9] = bozo::mmi::pcpyld(r[7], r[7]);
        r[3] = bozo::mmi::pnor({}, r[3]);
        r[7].ud[0] = 0xffffffff80800000ull;
        r[7].ud[0] = r[7].ud[0] | 0x8080;
        r[7].ud[0] = r[7].ud[0] << 16;
        r[7].ud[0] = r[7].ud[0] | 0x8080;
        r[7].ud[0] = r[7].ud[0] << 16;
        r[7].ud[0] = r[7].ud[0] | 0x8080;
        r[2] = bozo::mmi::psubb(r[3], r[9]);
        r[10] = bozo::mmi::pcpyld(r[7], r[7]);
        r[2] = bozo::mmi::pand(r[2], r[3]);
        r[2] = bozo::mmi::pand(r[2], r[10]);
        r[3] = bozo::mmi::pcpyud(r[2], r[4]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        {
            const bool c = r[3].ud[0] != 0;
            r[7].ud[0] = r[8].ud[0] + 0;
            if (c)
                goto L105ad4;
        }
        lq(call.ram, r[5].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] - 0x10);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[2].ud[0] = r[6].ud[0] < 0x10 ? 1 : 0;
        sq(call.ram, r[7].uw[0], &r[3]);
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x10);
            if (c)
                goto L105ad4;
        }
        lq(call.ram, r[5].uw[0], &r[2]);
        r[3] = bozo::mmi::pnor({}, r[2]);
        r[2] = bozo::mmi::psubb(r[2], r[9]);
        r[2] = bozo::mmi::pand(r[2], r[3]);
        r[2] = bozo::mmi::pand(r[2], r[10]);
        r[3] = bozo::mmi::pcpyud(r[2], r[4]);
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        if (r[2].ud[0] == 0)
        {
            lq(call.ram, r[5].uw[0], &r[3]);
            goto L105aa0;
        }
        r[4].ud[0] = r[7].ud[0] + 0;
        goto L105ad8;
    L105a44:
        if (r[2].ud[0] != 0)
            goto L105ad8;
        r[3].ud[0] = dword(call, r[5].uw[0]);
        r[9].ud[0] = 0x1010000;
        r[9].ud[0] = r[9].ud[0] | 0x101;
        r[9].ud[0] = r[9].ud[0] << 16;
        r[9].ud[0] = r[9].ud[0] | 0x101;
        r[9].ud[0] = r[9].ud[0] << 16;
        r[9].ud[0] = r[9].ud[0] | 0x101;
        r[10].ud[0] = 0xffffffff80800000ull;
        r[10].ud[0] = r[10].ud[0] | 0x8080;
        r[10].ud[0] = r[10].ud[0] << 16;
        r[10].ud[0] = r[10].ud[0] | 0x8080;
        r[10].ud[0] = r[10].ud[0] << 16;
        r[10].ud[0] = r[10].ud[0] | 0x8080;
        r[2].ud[0] = r[3].ud[0] - r[9].ud[0];
        r[3].ud[0] = ~(0 | r[3].ud[0]);
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[10].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = r[8].ud[0] + 0;
            if (c)
                goto L105ad4;
        }
        r[3].ud[0] = dword(call, r[5].uw[0]);
    L105aa0:
        r[6].ud[0] = sx(r[6].uw[0] - 0x8);
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        r[2].ud[0] = r[6].ud[0] < 0x8 ? 1 : 0;
        dword(call, r[7].uw[0]) = r[3].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x8);
            if (c)
                goto L105ad4;
        }
        r[2].ud[0] = dword(call, r[5].uw[0]);
        r[3].ud[0] = ~(0 | r[2].ud[0]);
        r[2].ud[0] = r[2].ud[0] - r[9].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[10].ud[0];
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = dword(call, r[5].uw[0]);
            if (call.checkpoint(32, 0x105aa0))
                return;
            goto L105aa0;
        }
    L105ad4:
        r[4].ud[0] = r[7].ud[0] + 0;
    L105ad8:
        {
            const bool c = r[6].ud[0] == 0;
            r[2].ud[0] = r[6].ud[0] + 0;
            if (c)
                goto L105b24;
        }
        r[2].ud[0] = byte(call, r[5].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 24);
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x105ad8))
                    return;
                goto L105ad8;
            }
        }
        r[2].ud[0] = r[6].ud[0] + 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = sx(r[6].uw[0] - 0x1);
            if (c)
                goto L105b24;
        }
    L105b08:
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
        r[2].ud[0] = r[6].ud[0] + 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = sx(r[6].uw[0] - 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x105b08))
                    return;
                goto L105b08;
            }
        }
    L105b24:
        { const uint32_t target = r[31].uw[0]; r[2].ud[0] = r[8].ud[0] + 0; call.ctx->pc = target; return; }
    }
    DC_RESUMES(0x105970, 0x105aa0, 0x105ad8, 0x105b08);
}
