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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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

    // _exit(): a leaf (no calls).
    DC_ROUTINE(0x1000b0, "_exit", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[4].ud[0] = 0 | 0;
        call.callGuest(8, 0x113f40, r[31].uw[0]); // Exit, a tail call (it returns to the caller)
        return;
    }

    // _dpfeq(): it calls dpcmp.
    DC_ROUTINE(0x1000c0, "_dpfeq", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1000d0: goto L1000d0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1103a0, 0x1000d0)) // dpcmp
            return;
    L1000d0:
        r[2].ud[0] = r[2].ud[0] ^ 0;
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1000c0, 0x1000d0);

    // _dpfne(): it calls dpcmp.
    DC_ROUTINE(0x1000f0, "_dpfne", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x100100: goto L100100;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1103a0, 0x100100)) // dpcmp
            return;
    L100100:
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1000f0, 0x100100);

    // _dpflt(): it calls dpcmp.
    DC_ROUTINE(0x100110, "_dpflt", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x100120: goto L100120;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1103a0, 0x100120)) // dpcmp
            return;
    L100120:
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x100110, 0x100120);

    // _dpfle(): it calls dpcmp.
    DC_ROUTINE(0x100130, "_dpfle", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x100140: goto L100140;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1103a0, 0x100140)) // dpcmp
            return;
    L100140:
        r[2].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x100130, 0x100140);

    // _dpfgt(): it calls dpcmp.
    DC_ROUTINE(0x100160, "_dpfgt", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x100170: goto L100170;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1103a0, 0x100170)) // dpcmp
            return;
    L100170:
        r[2].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x100160, 0x100170);

    // _dpfge(): it calls dpcmp.
    DC_ROUTINE(0x100180, "_dpfge", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x100190: goto L100190;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1103a0, 0x100190)) // dpcmp
            return;
    L100190:
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x100180, 0x100190);

    // abort(): it calls raise, _exit.
    DC_ROUTINE(0x1001a8, "abort", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1001b8: goto L1001b8;
        case 0x1001c0: goto L1001c0;
        case 0x1001b0: goto L1001b0;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
    L1001b0:
        r[4].ud[0] = 6;
        if (call.callGuest(8, 0x104ec8, 0x1001b8)) // raise
            return;
    L1001b8:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1000b0, 0x1001c0)) // _exit
            return;
    L1001c0:
        if (call.checkpoint(32, 0x1001b0))
            return;
        goto L1001b0;
    }
    DC_RESUMES(0x1001a8, 0x1001b8, 0x1001c0, 0x1001b0);

    // __assert(): it calls fiprintf.
    DC_ROUTINE(0x1001e0, "__assert", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x100208: goto L100208;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x250000;
        dword(call, call.sp()) = r[31].ud[0];
        r[8].ud[0] = r[5].ud[0] + 0;
        r[3].ud[0] = sx(word(call, 0x24fdec));
        r[7].ud[0] = r[4].ud[0] + 0;
        r[5].ud[0] = 0x290000;
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xc));
        r[5].ud[0] = 0x296780;
        if (call.callGuest(8, 0x101b80, 0x100208)) // fiprintf
            return;
    L100208:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        call.callGuest(8, 0x1001a8, r[31].uw[0]); // abort, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x1001e0, 0x100208);

    // atof(): it calls strtod.
    DC_ROUTINE(0x100218, "atof", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x100228: goto L100228;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x106a30, 0x100228)) // strtod
            return;
    L100228:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x100218, 0x100228);

    // atoi(): it calls strtol.
    DC_ROUTINE(0x100238, "atoi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10024c: goto L10024c;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = 0 + 0;
        dword(call, call.sp()) = r[31].ud[0];
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x106d88, 0x10024c)) // strtol
            return;
    L10024c:
        r[31].ud[0] = dword(call, call.sp());
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x100260);
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x100238, 0x10024c);

    // _close_r(): it calls close.
    DC_ROUTINE(0x100320, "_close_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x100344: goto L100344;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        r[16].ud[0] = 0x1db0000;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = r[5].ud[0] + 0;
        word(call, 0x1dabc94) = 0;
        if (call.callGuest(8, 0x114960, 0x100344)) // close
            return;
    L100344:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x20);
            if (c)
                goto L100364;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0] - 0x436c));
        if (r[2].ud[0] != 0)
        {
            word(call, r[17].uw[0]) = r[2].uw[0];
            goto L100364;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L100364:
        r[2].ud[0] = r[3].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x100320, 0x100344);

    // quorem(): it calls __mcmp.
    DC_ROUTINE(0x100378, "quorem", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x100408: goto L100408;
        case 0x100480: goto L100480;
        case 0x1004ac: goto L1004ac;
        case 0x1004c8: goto L1004c8;
        case 0x100540: goto L100540;
        default: break;
        }
        call.open(0x80, saves);
        r[14].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        r[20].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[22].ud[0];
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = sx(word(call, r[14].uw[0] + 0x10));
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x10));
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L100564;
        }
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        r[11].ud[0] = sx(r[14].uw[0] + 0x14);
        r[7].ud[0] = sx(r[16].uw[0] << 2);
        r[17].ud[0] = sx(r[20].uw[0] + 0x14);
        r[19].ud[0] = sx(r[11].uw[0] + r[7].uw[0]);
        r[8].ud[0] = sx(r[17].uw[0] + r[7].uw[0]);
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[13].ud[0] = sx(word(call, r[8].uw[0]));
        r[10].ud[0] = r[17].ud[0] + 0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        bozo::divu(call.ctx->hi, call.ctx->lo, r[13].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x1003e8;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L1003ec;
        }
    L1003ec:
        r[21].ud[0] = call.ctx->lo;
        r[18].ud[0] = r[21].ud[0] + 0;
        {
            const bool c = r[18].ud[0] == 0;
            r[22].ud[0] = r[11].ud[0] + 0;
            if (c)
                goto L1004a0;
        }
        r[12].ud[0] = 0 + 0;
        r[3].ud[0] = 0 + 0;
    L100408:
        r[4].ud[0] = sx(word(call, r[11].uw[0]));
        r[6].ud[0] = sx(word(call, r[10].uw[0]));
        r[11].ud[0] = sx(r[11].uw[0] + 0x4);
        r[2].ud[0] = r[4].ud[0] & 0xffff;
        r[7].ud[0] = r[19].ud[0] < r[11].ud[0] ? 1 : 0;
        r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[18].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] >> 16);
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[18].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[5].ud[0] = r[2].ud[0] & 0xffff;
        r[3].ud[0] = r[6].ud[0] & 0xffff;
        r[2].ud[0] = sx(r[2].uw[0] >> 16);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[9].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[12].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] >> 16);
        r[2].ud[0] = r[9].ud[0] & 0xffff;
        r[12].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 16));
        r[6].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        r[5].ud[0] = sx(r[6].uw[0] + r[12].uw[0]);
        half(call, r[10].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[10].uw[0] + 0x2) = static_cast<uint16_t>(r[5].uw[0]);
        r[3].ud[0] = sx(r[9].uw[0] >> 16);
        r[12].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        {
            const bool c = r[7].ud[0] == 0;
            r[10].ud[0] = sx(r[10].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x100408))
                    return;
                goto L100408;
            }
        }
        {
            const bool c = r[13].ud[0] != 0;
            r[5].ud[0] = r[14].ud[0] + 0;
            if (c)
                goto L1004a4;
        }
        r[8].ud[0] = sx(r[8].uw[0] - 0x4);
        goto L100484;
    L100480:
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
    L100484:
        r[2].ud[0] = r[17].ud[0] < r[8].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            word(call, r[20].uw[0] + 0x10) = r[16].uw[0];
            goto L1004a0;
        }
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        {
            const bool c = r[2].ud[0] == 0;
            r[8].ud[0] = sx(r[8].uw[0] - 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x100480))
                    return;
                goto L100480;
            }
        }
        word(call, r[20].uw[0] + 0x10) = r[16].uw[0];
    L1004a0:
        r[5].ud[0] = r[14].ud[0] + 0;
    L1004a4:
        r[4].ud[0] = r[20].ud[0] + 0;
        if (call.callGuest(8, 0x103f98, 0x1004ac)) // __mcmp
            return;
    L1004ac:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[11].ud[0] = r[22].ud[0] + 0;
            if (c)
                goto L100560;
        }
        r[18].ud[0] = sx(r[21].uw[0] + 0x1);
        r[12].ud[0] = 0 + 0;
        r[3].ud[0] = 0 + 0;
        r[10].ud[0] = r[17].ud[0] + 0;
        r[7].ud[0] = sx(r[16].uw[0] << 2);
    L1004c8:
        r[4].ud[0] = sx(word(call, r[11].uw[0]));
        r[5].ud[0] = sx(word(call, r[10].uw[0]));
        r[11].ud[0] = sx(r[11].uw[0] + 0x4);
        r[2].ud[0] = r[4].ud[0] & 0xffff;
        r[6].ud[0] = sx(r[4].uw[0] >> 16);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = r[2].ud[0] & 0xffff;
        r[3].ud[0] = r[5].ud[0] & 0xffff;
        r[2].ud[0] = sx(r[2].uw[0] >> 16);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[9].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[12].uw[0]);
        r[2].ud[0] = r[9].ud[0] & 0xffff;
        r[5].ud[0] = sx(r[5].uw[0] >> 16);
        r[12].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 16));
        r[5].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + r[12].uw[0]);
        half(call, r[10].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[10].uw[0] + 0x2) = static_cast<uint16_t>(r[5].uw[0]);
        r[3].ud[0] = sx(r[9].uw[0] >> 16);
        r[12].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        r[2].ud[0] = r[19].ud[0] < r[11].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[10].ud[0] = sx(r[10].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x1004c8))
                    return;
                goto L1004c8;
            }
        }
        r[8].ud[0] = sx(r[17].uw[0] + r[7].uw[0]);
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L100564;
        }
        r[8].ud[0] = sx(r[8].uw[0] - 0x4);
        goto L100544;
    L100540:
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
    L100544:
        r[2].ud[0] = r[17].ud[0] < r[8].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            word(call, r[20].uw[0] + 0x10) = r[16].uw[0];
            goto L100560;
        }
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[8].ud[0] = sx(r[8].uw[0] - 0x4);
            if (call.checkpoint(32, 0x100540))
                return;
            goto L100540;
        }
        word(call, r[20].uw[0] + 0x10) = r[16].uw[0];
    L100560:
        r[2].ud[0] = r[18].ud[0] + 0;
    L100564:
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        r[22].ud[0] = dword(call, call.sp() + 0x60);
        r[21].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x100378, 0x100408, 0x100480, 0x1004ac, 0x1004c8, 0x100540);

    // _dtoa_r(): it calls _Bfree, dpcmp, _d2b, litodp, dpadd, dpsub, dpmul, dptoli and others.
    DC_ROUTINE(0x100590, "_dtoa_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x100600: goto L100600;
        case 0x1006b8: goto L1006b8;
        case 0x100700: goto L100700;
        case 0x1007b0: goto L1007b0;
        case 0x1007c8: goto L1007c8;
        case 0x100808: goto L100808;
        case 0x100818: goto L100818;
        case 0x100828: goto L100828;
        case 0x100834: goto L100834;
        case 0x100844: goto L100844;
        case 0x100850: goto L100850;
        case 0x10085c: goto L10085c;
        case 0x10086c: goto L10086c;
        case 0x10087c: goto L10087c;
        case 0x100888: goto L100888;
        case 0x1008c0: goto L1008c0;
        case 0x100a00: goto L100a00;
        case 0x100a3c: goto L100a3c;
        case 0x100aa4: goto L100aa4;
        case 0x100ad0: goto L100ad0;
        case 0x100ab8: goto L100ab8;
        case 0x100aec: goto L100aec;
        case 0x100b20: goto L100b20;
        case 0x100b48: goto L100b48;
        case 0x100b30: goto L100b30;
        case 0x100b74: goto L100b74;
        case 0x100bac: goto L100bac;
        case 0x100bb8: goto L100bb8;
        case 0x100bc4: goto L100bc4;
        case 0x100bd4: goto L100bd4;
        case 0x100c1c: goto L100c1c;
        case 0x100c2c: goto L100c2c;
        case 0x100c40: goto L100c40;
        case 0x100c4c: goto L100c4c;
        case 0x100c8c: goto L100c8c;
        case 0x100c98: goto L100c98;
        case 0x100cb0: goto L100cb0;
        case 0x100cc4: goto L100cc4;
        case 0x100cd0: goto L100cd0;
        case 0x100cdc: goto L100cdc;
        case 0x100ce8: goto L100ce8;
        case 0x100d04: goto L100d04;
        case 0x100d1c: goto L100d1c;
        case 0x100d28: goto L100d28;
        case 0x100ca0: goto L100ca0;
        case 0x100d6c: goto L100d6c;
        case 0x100d8c: goto L100d8c;
        case 0x100d98: goto L100d98;
        case 0x100da4: goto L100da4;
        case 0x100db0: goto L100db0;
        case 0x100d78: goto L100d78;
        case 0x100dd8: goto L100dd8;
        case 0x100de4: goto L100de4;
        case 0x100dfc: goto L100dfc;
        case 0x100e08: goto L100e08;
        case 0x100e18: goto L100e18;
        case 0x100ea4: goto L100ea4;
        case 0x100eb0: goto L100eb0;
        case 0x100ee0: goto L100ee0;
        case 0x100ef0: goto L100ef0;
        case 0x100f04: goto L100f04;
        case 0x100f0c: goto L100f0c;
        case 0x100f18: goto L100f18;
        case 0x100f24: goto L100f24;
        case 0x100f30: goto L100f30;
        case 0x100ed0: goto L100ed0;
        case 0x100f50: goto L100f50;
        case 0x100f60: goto L100f60;
        case 0x100f74: goto L100f74;
        case 0x100f9c: goto L100f9c;
        case 0x101070: goto L101070;
        case 0x1010f0: goto L1010f0;
        case 0x101104: goto L101104;
        case 0x101114: goto L101114;
        case 0x101130: goto L101130;
        case 0x101144: goto L101144;
        case 0x101154: goto L101154;
        case 0x101170: goto L101170;
        case 0x1011ec: goto L1011ec;
        case 0x10127c: goto L10127c;
        case 0x101298: goto L101298;
        case 0x1012b0: goto L1012b0;
        case 0x1012cc: goto L1012cc;
        case 0x1012f0: goto L1012f0;
        case 0x101330: goto L101330;
        case 0x101340: goto L101340;
        case 0x101388: goto L101388;
        case 0x1013a8: goto L1013a8;
        case 0x1013cc: goto L1013cc;
        case 0x1013dc: goto L1013dc;
        case 0x101404: goto L101404;
        case 0x101428: goto L101428;
        case 0x101448: goto L101448;
        case 0x101460: goto L101460;
        case 0x101474: goto L101474;
        case 0x101484: goto L101484;
        case 0x101498: goto L101498;
        case 0x1014b4: goto L1014b4;
        case 0x1014c4: goto L1014c4;
        case 0x10153c: goto L10153c;
        case 0x10154c: goto L10154c;
        case 0x1013f0: goto L1013f0;
        case 0x1015e4: goto L1015e4;
        case 0x1015f8: goto L1015f8;
        case 0x1015d0: goto L1015d0;
        case 0x101620: goto L101620;
        case 0x101630: goto L101630;
        case 0x101660: goto L101660;
        case 0x1016a0: goto L1016a0;
        case 0x1016cc: goto L1016cc;
        case 0x1016f0: goto L1016f0;
        case 0x1016fc: goto L1016fc;
        case 0x101710: goto L101710;
        default: break;
        }
        call.open(0x100, saves);
        dword(call, call.sp() + 0xe0) = r[30].ud[0];
        dword(call, call.sp() + 0xc0) = r[22].ud[0];
        r[30].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[16].ud[0];
        r[22].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0xf0) = r[31].ud[0];
        r[16].ud[0] = r[9].ud[0] + 0;
        dword(call, call.sp() + 0xd0) = r[23].ud[0];
        dword(call, call.sp() + 0xb0) = r[21].ud[0];
        dword(call, call.sp() + 0xa0) = r[20].ud[0];
        dword(call, call.sp() + 0x90) = r[19].ud[0];
        dword(call, call.sp() + 0x80) = r[18].ud[0];
        dword(call, call.sp() + 0x70) = r[17].ud[0];
        word(call, call.sp() + 0x8) = r[6].uw[0];
        r[11].ud[0] = sx(word(call, r[30].uw[0] + 0x40));
        word(call, call.sp() + 0xc) = r[7].uw[0];
        word(call, call.sp() + 0x10) = r[8].uw[0];
        {
            const bool c = r[11].ud[0] == 0;
            word(call, call.sp() + 0x14) = r[10].uw[0];
            if (c)
                goto L100604;
        }
        r[6].ud[0] = sx(word(call, r[30].uw[0] + 0x44));
        r[3].ud[0] = 1;
        r[5].ud[0] = r[11].ud[0] + 0;
        word(call, r[11].uw[0] + 0x4) = r[6].uw[0];
        r[2].ud[0] = sx(word(call, r[30].uw[0] + 0x44));
        r[3].ud[0] = sx(r[3].uw[0] << (r[2].uw[0] & 31));
        word(call, r[11].uw[0] + 0x8) = r[3].uw[0];
        if (call.callGuest(8, 0x1036e0, 0x100600)) // _Bfree
            return;
    L100600:
        word(call, r[30].uw[0] + 0x40) = 0;
    L100604:
        r[2].ud[0] = r[22].ud[0] >> 32;
        r[4].ud[0] = r[2].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        if (sd(r[4].ud[0]) >= 0)
        {
            word(call, r[16].uw[0]) = 0;
            goto L100644;
        }
        r[2].ud[0] = 0x7fff0000;
        r[3].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = r[3].ud[0] >> 32;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[22].ud[0] = r[22].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[3].ud[0] = 1;
        r[2].ud[0] = r[2].ud[0] << 32;
        word(call, r[16].uw[0]) = r[3].uw[0];
        r[22].ud[0] = r[22].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[22].ud[0] >> 32;
    L100644:
        r[16].ud[0] = r[2].ud[0] << 32;
        r[16].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 32);
        r[3].ud[0] = 0x7ff00000;
        r[2].ud[0] = r[16].ud[0] & r[3].ud[0];
        {
            const bool c = r[2].ud[0] != r[3].ud[0];
            r[4].ud[0] = r[22].ud[0] + 0;
            if (c)
                goto L1006b0;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x10));
        r[3].ud[0] = 0x270f;
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 12;
        r[2].ud[0] = r[22].ud[0] & r[2].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            word(call, r[4].uw[0]) = r[3].uw[0];
            if (c)
                goto L100684;
        }
        r[2].ud[0] = 0x290000;
        r[21].ud[0] = 0x2968c0;
        goto L10068c;
    L100684:
        r[2].ud[0] = 0x290000;
        r[21].ud[0] = 0x2968d0;
    L10068c:
        r[2].ud[0] = sx(word(call, call.sp() + 0x14));
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = sx(r[21].uw[0] + 0x8);
            if (c)
                goto L1006e8;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0] + 0x3)));
        r[3].ud[0] = sx(r[21].uw[0] + 0x3);
        if (r[2].ud[0] != 0) r[3].ud[0] = r[4].ud[0];
        r[4].ud[0] = sx(word(call, call.sp() + 0x14));
        word(call, r[4].uw[0]) = r[3].uw[0];
        goto L1006e8;
    L1006b0:
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1103a0, 0x1006b8)) // dpcmp
            return;
    L1006b8:
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[30].ud[0] + 0;
            if (c)
                goto L1006f0;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x10));
        r[2].ud[0] = 1;
        r[3].ud[0] = 0x290000;
        word(call, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x14));
        {
            const bool c = r[2].ud[0] == 0;
            r[21].ud[0] = 0x2968d8;
            if (c)
                goto L1006e8;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x14));
        r[2].ud[0] = 0x2968d9;
        word(call, r[3].uw[0]) = r[2].uw[0];
    L1006e8:
        r[2].ud[0] = r[21].ud[0] + 0;
        goto L10172c;
    L1006f0:
        r[5].ud[0] = r[22].ud[0] + 0;
        r[6].ud[0] = r[29].ud[0] + 0;
        r[7].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x1043a8, 0x100700)) // _d2b
            return;
    L100700:
        r[3].ud[0] = sx(r[16].uw[0] >> 20);
        r[20].ud[0] = r[3].ud[0] & 0x7ff;
        {
            const bool c = r[20].ud[0] == 0;
            word(call, call.sp() + 0x48) = r[2].uw[0];
            if (c)
                goto L100760;
        }
        r[23].ud[0] = r[22].ud[0] + 0;
        r[2].ud[0] = 0xf0000;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[23].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[3].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[5].ud[0] = 0xffffffffffff0000ull;
        r[5].ud[0] = r[5].ud[0] >> 32;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[23].ud[0] = r[23].ud[0] & r[5].ud[0];
        r[23].ud[0] = r[23].ud[0] | r[3].ud[0];
        r[4].ud[0] = 0x3ff00000;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[23].ud[0]) >> 32);
        r[20].ud[0] = sx(r[20].uw[0] - 0x3ff);
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[23].ud[0] = r[23].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        word(call, call.sp() + 0x44) = 0;
        r[23].ud[0] = r[23].ud[0] | r[2].ud[0];
        r[17].ud[0] = sx(word(call, call.sp() + 0x4));
        goto L1007f8;
    L100760:
        r[2].ud[0] = sx(word(call, call.sp()));
        r[17].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[20].ud[0] = sx(r[4].uw[0] + 0x432);
        r[2].ud[0] = sd(r[20].ud[0]) < 33 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(0 - r[20].uw[0]);
            if (c)
                goto L10079c;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x412);
        r[3].ud[0] = sx(0 - r[20].uw[0]);
        r[2].ud[0] = r[22].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[3].ud[0] = sx(r[16].uw[0] << (r[3].uw[0] & 31));
        r[2].ud[0] = sx(r[2].uw[0] >> (r[4].uw[0] & 31));
        r[16].ud[0] = r[3].ud[0] | r[2].ud[0];
        goto L1007a8;
    L10079c:
        r[3].ud[0] = r[22].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[16].ud[0] = sx(r[3].uw[0] << (r[2].uw[0] & 31));
    L1007a8:
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x1007b0)) // litodp
            return;
    L1007b0:
        {
            const bool c = sd(r[16].ud[0]) >= 0;
            r[23].ud[0] = r[2].ud[0] + 0;
            if (c)
                goto L1007cc;
        }
        r[5].ud[0] = 0x83e0;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x1007c8)) // dpadd
            return;
    L1007c8:
        r[23].ud[0] = r[2].ud[0] + 0;
    L1007cc:
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[23].ud[0]) >> 32);
        r[2].ud[0] = 0xfffffffffe100000ull;
        r[23].ud[0] = r[23].ud[0] & r[4].ud[0];
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = 1;
        r[3].ud[0] = r[3].ud[0] << 32;
        word(call, call.sp() + 0x44) = r[4].uw[0];
        r[20].ud[0] = sx(r[20].uw[0] - 0x433);
        r[23].ud[0] = r[23].ud[0] | r[3].ud[0];
    L1007f8:
        r[5].ud[0] = 0xffe0;
        r[5].ud[0] = r[5].ud[0] << 46;
        r[4].ud[0] = r[23].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100808)) // dpsub
            return;
    L100808:
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x2968e0);
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100818)) // dpmul
            return;
    L100818:
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x2968e8);
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x100828)) // dpadd
            return;
    L100828:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[20].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x100834)) // litodp
            return;
    L100834:
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x2968f0);
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100844)) // dpmul
            return;
    L100844:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x100850)) // dpadd
            return;
    L100850:
        r[18].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1104a8, 0x10085c)) // dptoli
            return;
    L10085c:
        r[19].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1103a0, 0x10086c)) // dpcmp
            return;
    L10086c:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = 1;
            if (c)
                goto L100894;
        }
        r[4].ud[0] = r[19].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x10087c)) // litodp
            return;
    L10087c:
        r[4].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100888)) // dpcmp
            return;
    L100888:
        r[3].ud[0] = sx(r[19].uw[0] - 0x1);
        if (r[2].ud[0] != 0) r[19].ud[0] = r[3].ud[0];
        r[2].ud[0] = 1;
    L100894:
        word(call, call.sp() + 0x30) = r[2].uw[0];
        r[2].ud[0] = r[19].ud[0] < 0x17 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L1008d0;
        }
        r[3].ud[0] = sx(r[19].uw[0] << 3);
        r[2].ud[0] = 0x296978;
        r[4].ud[0] = r[22].ud[0] + 0;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0x30) = 0;
        r[5].ud[0] = dword(call, r[3].uw[0]);
        if (call.callGuest(8, 0x1103a0, 0x1008c0)) // dpcmp
            return;
    L1008c0:
        r[3].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[19].uw[0] - 0x1);
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0) r[19].ud[0] = r[4].ud[0];
    L1008d0:
        r[2].ud[0] = sx(r[17].uw[0] - r[20].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        if (sd(r[16].ud[0]) < 0)
        {
            r[16].ud[0] = sx(0 - r[16].uw[0]);
            goto L1008ec;
        }
        word(call, call.sp() + 0x38) = r[16].uw[0];
        word(call, call.sp() + 0x18) = 0;
        goto L1008f4;
    L1008ec:
        word(call, call.sp() + 0x38) = 0;
        word(call, call.sp() + 0x18) = r[16].uw[0];
    L1008f4:
        {
            const bool c = sd(r[19].ud[0]) < 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x38));
            if (c)
                goto L100910;
        }
        word(call, call.sp() + 0x1c) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        word(call, call.sp() + 0x3c) = r[19].uw[0];
        word(call, call.sp() + 0x38) = r[3].uw[0];
        goto L100928;
    L100910:
        r[4].ud[0] = sx(word(call, call.sp() + 0x18));
        r[2].ud[0] = sx(0 - r[19].uw[0]);
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] - r[19].uw[0]);
        word(call, call.sp() + 0x3c) = 0;
        word(call, call.sp() + 0x18) = r[4].uw[0];
    L100928:
        r[4].ud[0] = sx(word(call, call.sp() + 0x8));
        r[18].ud[0] = 1;
        r[3].ud[0] = r[4].ud[0] < 0xa ? 1 : 0;
        if (r[3].ud[0] == 0) r[4].ud[0] = 0;
        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            word(call, call.sp() + 0x8) = r[4].uw[0];
            if (c)
                goto L100950;
        }
        r[4].ud[0] = sx(r[4].uw[0] - 0x4);
        r[18].ud[0] = 0 + 0;
        word(call, call.sp() + 0x8) = r[4].uw[0];
    L100950:
        r[2].ud[0] = 1;
        r[3].ud[0] = sx(word(call, call.sp() + 0x8));
        word(call, call.sp() + 0x34) = r[2].uw[0];
        r[2].ud[0] = r[3].ud[0] < 0x6 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L1009e4;
        }
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x296900;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        switch (r[4].uw[0]) // a jump table
        {
        case 0x100980: goto L100980;
        case 0x10099c: goto L10099c;
        case 0x1009c0: goto L1009c0;
        case 0x1009a0: goto L1009a0;
        case 0x1009c4: goto L1009c4;
        default: break;
        }
        call.callGuest(8, r[4].uw[0], 0);
        return;
    L100980:
        r[4].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(0xffffffff);
        word(call, call.sp() + 0x28) = r[4].uw[0];
        r[20].ud[0] = 0x12;
        word(call, call.sp() + 0x20) = r[2].uw[0];
        word(call, call.sp() + 0xc) = 0;
        goto L1009e4;
    L10099c:
        word(call, call.sp() + 0x34) = 0;
    L1009a0:
        r[3].ud[0] = sx(word(call, call.sp() + 0xc));
        r[20].ud[0] = 1;
        r[2].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0) r[20].ud[0] = r[3].ud[0];
        word(call, call.sp() + 0xc) = r[20].uw[0];
        word(call, call.sp() + 0x28) = r[20].uw[0];
        word(call, call.sp() + 0x20) = r[20].uw[0];
        goto L1009e4;
    L1009c0:
        word(call, call.sp() + 0x34) = 0;
    L1009c4:
        r[4].ud[0] = sx(word(call, call.sp() + 0xc));
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(r[4].uw[0] + r[19].uw[0]);
        r[20].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, call.sp() + 0x28) = r[2].uw[0];
        word(call, call.sp() + 0x20) = r[20].uw[0];
        r[2].ud[0] = sd(r[0].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0) r[20].ud[0] = r[3].ud[0];
    L1009e4:
        r[16].ud[0] = 4;
        r[2].ud[0] = r[20].ud[0] < 0x18 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            word(call, r[30].uw[0] + 0x44) = 0;
            if (c)
                goto L100a28;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x20));
        r[17].ud[0] = r[2].ud[0] < 0xf ? 1 : 0;
    L100a00:
        r[3].ud[0] = sx(word(call, r[30].uw[0] + 0x44));
        r[16].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[16].uw[0] + 0x14);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[2].ud[0] = r[20].ud[0] < r[2].ud[0] ? 1 : 0;
        word(call, r[30].uw[0] + 0x44) = r[3].uw[0];
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x100a00))
                return;
            goto L100a00;
        }
        r[5].ud[0] = sx(word(call, r[30].uw[0] + 0x44));
        goto L100a34;
    L100a28:
        r[3].ud[0] = sx(word(call, call.sp() + 0x20));
        r[17].ud[0] = r[3].ud[0] < 0xf ? 1 : 0;
        r[5].ud[0] = sx(word(call, r[30].uw[0] + 0x44));
    L100a34:
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x103638, 0x100a3c)) // _Balloc
            return;
    L100a3c:
        word(call, call.sp() + 0x58) = r[2].uw[0];
        word(call, r[30].uw[0] + 0x40) = r[2].uw[0];
        {
            const bool c = r[17].ud[0] == 0;
            r[21].ud[0] = sx(word(call, call.sp() + 0x58));
            if (c)
                goto L100e50;
        }
        {
            const bool c = r[18].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x20));
            if (c)
                goto L100e50;
        }
        r[23].ud[0] = r[22].ud[0] + 0;
        word(call, call.sp() + 0x2c) = r[19].uw[0];
        r[20].ud[0] = 2;
        {
            const bool c = sd(r[19].ud[0]) <= 0;
            word(call, call.sp() + 0x24) = r[4].uw[0];
            if (c)
                goto L100af4;
        }
        r[2].ud[0] = 0x290000;
        r[3].ud[0] = r[19].ud[0] & 0xf;
        r[2].ud[0] = 0x296978;
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 4));
        r[2].ud[0] = r[16].ud[0] & 0x10;
        {
            const bool c = r[2].ud[0] == 0;
            r[18].ud[0] = dword(call, r[3].uw[0]);
            if (c)
                goto L100aa8;
        }
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = dword(call, 0x296a60);
        r[16].ud[0] = r[16].ud[0] & 0xf;
        r[20].ud[0] = 3;
        if (call.callGuest(8, 0x110120, 0x100aa4)) // dpdiv
            return;
    L100aa4:
        r[22].ud[0] = r[2].ud[0] + 0;
    L100aa8:
        {
            const bool c = r[16].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L100ae0;
        }
        r[17].ud[0] = 0x296a40;
    L100ab8:
        r[2].ud[0] = r[16].ud[0] & 0x1;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L100ad4;
        }
        r[5].ud[0] = dword(call, r[17].uw[0]);
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        if (call.callGuest(8, 0x10fe78, 0x100ad0)) // dpmul
            return;
    L100ad0:
        r[18].ud[0] = r[2].ud[0] + 0;
    L100ad4:
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
        {
            const bool c = r[16].ud[0] != 0;
            r[17].ud[0] = sx(r[17].uw[0] + 0x8);
            if (c)
            {
                if (call.checkpoint(32, 0x100ab8))
                    return;
                goto L100ab8;
            }
        }
    L100ae0:
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x110120, 0x100aec)) // dpdiv
            return;
    L100aec:
        r[22].ud[0] = r[2].ud[0] + 0;
        goto L100b58;
    L100af4:
        r[17].ud[0] = sx(0 - r[19].uw[0]);
        {
            const bool c = r[17].ud[0] == 0;
            r[3].ud[0] = 0x290000;
            if (c)
                goto L100b58;
        }
        r[2].ud[0] = r[17].ud[0] & 0xf;
        r[3].ud[0] = 0x296978;
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = r[22].ud[0] + 0;
        r[4].ud[0] = dword(call, r[2].uw[0]);
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 4));
        if (call.callGuest(8, 0x10fe78, 0x100b20)) // dpmul
            return;
    L100b20:
        {
            const bool c = r[16].ud[0] == 0;
            r[22].ud[0] = r[2].ud[0] + 0;
            if (c)
                goto L100b58;
        }
        r[2].ud[0] = 0x290000;
        r[17].ud[0] = 0x296a40;
    L100b30:
        r[2].ud[0] = r[16].ud[0] & 0x1;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = r[22].ud[0] + 0;
            if (c)
                goto L100b4c;
        }
        r[4].ud[0] = dword(call, r[17].uw[0]);
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        if (call.callGuest(8, 0x10fe78, 0x100b48)) // dpmul
            return;
    L100b48:
        r[22].ud[0] = r[2].ud[0] + 0;
    L100b4c:
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
        {
            const bool c = r[16].ud[0] != 0;
            r[17].ud[0] = sx(r[17].uw[0] + 0x8);
            if (c)
            {
                if (call.checkpoint(32, 0x100b30))
                    return;
                goto L100b30;
            }
        }
    L100b58:
        r[2].ud[0] = sx(word(call, call.sp() + 0x30));
        if (r[2].ud[0] == 0)
            goto L100bb0;
        r[5].ud[0] = 0xffc0;
        r[5].ud[0] = r[5].ud[0] << 46;
        r[4].ud[0] = r[22].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100b74)) // dpcmp
            return;
    L100b74:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x20));
            if (c)
                goto L100bb0;
        }
        if (sd(r[3].ud[0]) <= 0)
            goto L100bb0;
        r[4].ud[0] = sx(word(call, call.sp() + 0x28));
        {
            const bool c = sd(r[4].ud[0]) <= 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x28));
            if (c)
                goto L100e3c;
        }
        r[5].ud[0] = r[22].ud[0] + 0;
        r[4].ud[0] = 0x8048;
        r[4].ud[0] = r[4].ud[0] << 47;
        r[19].ud[0] = sx(r[19].uw[0] - 0x1);
        word(call, call.sp() + 0x20) = r[2].uw[0];
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        if (call.callGuest(8, 0x10fe78, 0x100bac)) // dpmul
            return;
    L100bac:
        r[22].ud[0] = r[2].ud[0] + 0;
    L100bb0:
        r[4].ud[0] = r[20].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x100bb8)) // litodp
            return;
    L100bb8:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[22].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100bc4)) // dpmul
            return;
    L100bc4:
        r[5].ud[0] = 0x8038;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x100bd4)) // dpadd
            return;
    L100bd4:
        r[18].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 32);
        r[2].ud[0] = 0xfffffffffcc00000ull;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[18].ud[0] = r[18].ud[0] & r[4].ud[0];
        r[3].ud[0] = r[3].ud[0] << 32;
        r[18].ud[0] = r[18].ud[0] | r[3].ud[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0x20));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, call.sp() + 0x34));
            goto L100c5c;
        }
        r[5].ud[0] = 0x8028;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[4].ud[0] = r[22].ud[0] + 0;
        word(call, call.sp() + 0x50) = 0;
        word(call, call.sp() + 0x54) = 0;
        if (call.callGuest(8, 0x10fe10, 0x100c1c)) // dpsub
            return;
    L100c1c:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100c2c)) // dpcmp
            return;
    L100c2c:
        {
            const bool c = sd(r[2].ud[0]) > 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
            if (c)
                goto L101358;
        }
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x10fe10, 0x100c40)) // dpsub
            return;
    L100c40:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100c4c)) // dpcmp
            return;
    L100c4c:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x24));
            if (c)
                goto L101348;
        }
        r[22].ud[0] = r[23].ud[0] + 0;
        goto L100e44;
    L100c5c:
        {
            const bool c = r[4].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x20));
            if (c)
                goto L100d48;
        }
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x296978;
        r[20].ud[0] = 0 + 0;
        r[2].ud[0] = sx(r[4].uw[0] - 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[4].ud[0] = 0xff80;
        r[4].ud[0] = r[4].ud[0] << 46;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x110120, 0x100c8c)) // dpdiv
            return;
    L100c8c:
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100c98)) // dpsub
            return;
    L100c98:
        r[18].ud[0] = r[2].ud[0] + 0;
        goto L100cc8;
    L100ca0:
        r[4].ud[0] = 0x8048;
        r[4].ud[0] = r[4].ud[0] << 47;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100cb0)) // dpmul
            return;
    L100cb0:
        r[4].ud[0] = 0x8048;
        r[4].ud[0] = r[4].ud[0] << 47;
        r[18].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100cc4)) // dpmul
            return;
    L100cc4:
        r[22].ud[0] = r[2].ud[0] + 0;
    L100cc8:
        r[4].ud[0] = r[22].ud[0] + 0;
        if (call.callGuest(8, 0x1104a8, 0x100cd0)) // dptoli
            return;
    L100cd0:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x100cdc)) // litodp
            return;
    L100cdc:
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100ce8)) // dpsub
            return;
    L100ce8:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x30);
        r[4].ud[0] = r[16].ud[0] + 0;
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        if (call.callGuest(8, 0x1103a0, 0x100d04)) // dpcmp
            return;
    L100d04:
        if (sd(r[2].ud[0]) < 0)
        {
            r[23].ud[0] = sx(r[19].uw[0] + 0x1);
            goto L101704;
        }
        r[4].ud[0] = 0xffc0;
        r[4].ud[0] = r[4].ud[0] << 46;
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100d1c)) // dpsub
            return;
    L100d1c:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100d28)) // dpcmp
            return;
    L100d28:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x20));
            if (c)
                goto L100f8c;
        }
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        r[2].ud[0] = sd(r[20].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x100ca0))
                return;
            goto L100ca0;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x24));
        goto L100e40;
    L100d48:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x296978;
        r[5].ud[0] = r[18].ud[0] + 0;
        r[2].ud[0] = sx(r[4].uw[0] - 0x1);
        r[20].ud[0] = 1;
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10fe78, 0x100d6c)) // dpmul
            return;
    L100d6c:
        r[18].ud[0] = r[2].ud[0] + 0;
        goto L100d90;
    L100d78:
        r[4].ud[0] = 0x8048;
        r[4].ud[0] = r[4].ud[0] << 47;
        r[5].ud[0] = r[16].ud[0] + 0;
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        if (call.callGuest(8, 0x10fe78, 0x100d8c)) // dpmul
            return;
    L100d8c:
        r[22].ud[0] = r[2].ud[0] + 0;
    L100d90:
        r[4].ud[0] = r[22].ud[0] + 0;
        if (call.callGuest(8, 0x1104a8, 0x100d98)) // dptoli
            return;
    L100d98:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x100da4)) // litodp
            return;
    L100da4:
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100db0)) // dpsub
            return;
    L100db0:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x30);
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, call.sp() + 0x20));
        {
            const bool c = r[20].ud[0] != r[2].ud[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x100d78))
                    return;
                goto L100d78;
            }
        }
        r[4].ud[0] = 0xff80;
        r[4].ud[0] = r[4].ud[0] << 46;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x100dd8)) // dpadd
            return;
    L100dd8:
        r[5].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100de4)) // dpcmp
            return;
    L100de4:
        if (sd(r[2].ud[0]) > 0)
        {
            r[23].ud[0] = sx(r[19].uw[0] + 0x1);
            goto L100f90;
        }
        r[4].ud[0] = 0xff80;
        r[4].ud[0] = r[4].ud[0] << 46;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100dfc)) // dpsub
            return;
    L100dfc:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100e08)) // dpcmp
            return;
    L100e08:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x24));
            if (c)
                goto L100e40;
        }
        r[23].ud[0] = sx(r[19].uw[0] + 0x1);
    L100e18:
        r[21].ud[0] = sx(r[21].uw[0] - 0x1);
        r[3].ud[0] = 0x30;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        if (r[2].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x100e18))
                return;
            goto L100e18;
        }
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        goto L101704;
    L100e3c:
        r[4].ud[0] = sx(word(call, call.sp() + 0x24));
    L100e40:
        r[22].ud[0] = r[23].ud[0] + 0;
    L100e44:
        r[19].ud[0] = sx(word(call, call.sp() + 0x2c));
        word(call, call.sp() + 0x20) = r[4].uw[0];
        r[21].ud[0] = sx(word(call, call.sp() + 0x58));
    L100e50:
        r[3].ud[0] = sx(word(call, call.sp()));
        {
            const bool c = sd(r[3].ud[0]) < 0;
            r[2].ud[0] = sd(r[19].ud[0]) < 15 ? 1 : 0;
            if (c)
                goto L100fd0;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L100fd0;
        }
        r[3].ud[0] = sx(r[19].uw[0] << 3);
        r[2].ud[0] = 0x296978;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, call.sp() + 0xc));
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[18].ud[0] = dword(call, r[3].uw[0]);
            if (c)
                goto L100ec0;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x20));
        {
            const bool c = sd(r[3].ud[0]) > 0;
            r[20].ud[0] = 1;
            if (c)
                goto L100ec8;
        }
        word(call, call.sp() + 0x50) = 0;
        {
            const bool c = sd(r[3].ud[0]) < 0;
            word(call, call.sp() + 0x54) = 0;
            if (c)
                goto L101348;
        }
        r[5].ud[0] = 0x8028;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[4].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100ea4)) // dpmul
            return;
    L100ea4:
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100eb0)) // dpcmp
            return;
    L100eb0:
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
            if (c)
                goto L101348;
        }
        r[2].ud[0] = 0x31;
        goto L10135c;
    L100ec0:
        r[20].ud[0] = 1;
    L100ec8:
        r[23].ud[0] = sx(r[19].uw[0] + 0x1);
        goto L100ef8;
    L100ed0:
        r[4].ud[0] = 0x8048;
        r[4].ud[0] = r[4].ud[0] << 47;
        if (call.callGuest(8, 0x10fe78, 0x100ee0)) // dpmul
            return;
    L100ee0:
        r[5].ud[0] = 0 + 0;
        r[4].ud[0] = r[2].ud[0] + 0;
        r[22].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100ef0)) // dpcmp
            return;
    L100ef0:
        {
            const bool c = r[2].ud[0] == 0;
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            if (c)
                goto L101704;
        }
    L100ef8:
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x110120, 0x100f04)) // dpdiv
            return;
    L100f04:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1104a8, 0x100f0c)) // dptoli
            return;
    L100f0c:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x100f18)) // litodp
            return;
    L100f18:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x100f24)) // dpmul
            return;
    L100f24:
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x100f30)) // dpsub
            return;
    L100f30:
        r[5].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x30);
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(word(call, call.sp() + 0x20));
        {
            const bool c = r[20].ud[0] != r[4].ud[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x100ed0))
                    return;
                goto L100ed0;
            }
        }
        r[4].ud[0] = r[5].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x100f50)) // dpadd
            return;
    L100f50:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100f60)) // dpcmp
            return;
    L100f60:
        {
            const bool c = sd(r[2].ud[0]) > 0;
            r[5].ud[0] = 0x39;
            if (c)
                goto L100f94;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x100f74)) // dpcmp
            return;
    L100f74:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[17].ud[0] & 0x1;
            if (c)
                goto L101704;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = 0x39;
            if (c)
                goto L101704;
        }
        r[3].ud[0] = 0x30;
        goto L100f98;
    L100f8c:
        r[23].ud[0] = sx(r[19].uw[0] + 0x1);
    L100f90:
        r[5].ud[0] = 0x39;
    L100f94:
        r[3].ud[0] = 0x30;
    L100f98:
        r[21].ud[0] = sx(r[21].uw[0] - 0x1);
    L100f9c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        {
            const bool c = r[2].ud[0] != r[5].ud[0];
            r[4].ud[0] = byte(call, r[21].uw[0]);
            if (c)
                goto L100fc0;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        if (r[21].ud[0] != r[2].ud[0])
        {
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
            if (call.checkpoint(32, 0x100f9c))
                return;
            goto L100f9c;
        }
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4].ud[0] = r[3].ud[0] + 0;
        r[23].ud[0] = sx(r[23].uw[0] + 0x1);
    L100fc0:
        r[2].ud[0] = sx(r[4].uw[0] + 0x1);
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        goto L101704;
    L100fd0:
        r[4].ud[0] = sx(word(call, call.sp() + 0x34));
        r[17].ud[0] = sx(word(call, call.sp() + 0x18));
        r[18].ud[0] = sx(word(call, call.sp() + 0x1c));
        word(call, call.sp() + 0x4c) = 0;
        {
            const bool c = r[4].ud[0] == 0;
            word(call, call.sp() + 0x50) = 0;
            if (c)
                goto L101090;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x8));
        r[23].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        {
            const bool c = r[23].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x44));
            if (c)
                goto L101010;
        }
        {
            const bool c = r[4].ud[0] != 0;
            r[20].ud[0] = sx(r[3].uw[0] + 0x433);
            if (c)
                goto L101064;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x4));
        r[2].ud[0] = 0x36;
        r[20].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        goto L101064;
    L101010:
        r[2].ud[0] = sx(word(call, call.sp() + 0x20));
        r[3].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x1c));
            if (c)
                goto L101030;
        }
        r[18].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
        goto L10104c;
    L101030:
        r[18].ud[0] = 0 + 0;
        r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
        r[16].ud[0] = sx(r[16].uw[0] - r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, call.sp() + 0x1c) = r[4].uw[0];
        word(call, call.sp() + 0x3c) = r[2].uw[0];
    L10104c:
        r[20].ud[0] = sx(word(call, call.sp() + 0x20));
        {
            const bool c = sd(r[20].ud[0]) >= 0;
            r[4].ud[0] = r[30].ud[0] + 0;
            if (c)
                goto L101068;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x18));
        r[17].ud[0] = sx(r[3].uw[0] - r[20].uw[0]);
        r[20].ud[0] = 0 + 0;
    L101064:
        r[4].ud[0] = r[30].ud[0] + 0;
    L101068:
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x103ab8, 0x101070)) // _i2b
            return;
    L101070:
        word(call, call.sp() + 0x50) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, call.sp() + 0x38));
        r[2].ud[0] = sx(word(call, call.sp() + 0x18));
        r[4].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        word(call, call.sp() + 0x38) = r[4].uw[0];
        word(call, call.sp() + 0x18) = r[2].uw[0];
        goto L101098;
    L101090:
        r[3].ud[0] = sx(word(call, call.sp() + 0x8));
        r[23].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
    L101098:
        {
            const bool c = sd(r[17].ud[0]) <= 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x38));
            if (c)
                goto L1010c8;
        }
        {
            const bool c = sd(r[4].ud[0]) <= 0;
            r[20].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L1010c8;
        }
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0) r[20].ud[0] = r[17].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x18));
        r[4].ud[0] = sx(r[4].uw[0] - r[20].uw[0]);
        word(call, call.sp() + 0x38) = r[4].uw[0];
        r[17].ud[0] = sx(r[17].uw[0] - r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
        word(call, call.sp() + 0x18) = r[2].uw[0];
    L1010c8:
        r[3].ud[0] = sx(word(call, call.sp() + 0x1c));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x34));
            if (c)
                goto L101148;
        }
        {
            const bool c = r[4].ud[0] == 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x48));
            if (c)
                goto L101138;
        }
        {
            const bool c = sd(r[18].ud[0]) <= 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x50));
            if (c)
                goto L101114;
        }
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x103d20, 0x1010f0)) // _pow5mult
            return;
    L1010f0:
        word(call, call.sp() + 0x50) = r[2].uw[0];
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = sx(word(call, call.sp() + 0x48));
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x103af0, 0x101104)) // _multiply
            return;
    L101104:
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        r[4].ud[0] = r[30].ud[0] + 0;
        word(call, call.sp() + 0x48) = r[2].uw[0];
        if (call.callGuest(8, 0x1036e0, 0x101114)) // _Bfree
            return;
    L101114:
        r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[16].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
        {
            const bool c = r[16].ud[0] == 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x48));
            if (c)
                goto L101148;
        }
        r[6].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x103d20, 0x101130)) // _pow5mult
            return;
    L101130:
        word(call, call.sp() + 0x48) = r[2].uw[0];
        goto L101148;
    L101138:
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = sx(word(call, call.sp() + 0x1c));
        if (call.callGuest(8, 0x103d20, 0x101144)) // _pow5mult
            return;
    L101144:
        word(call, call.sp() + 0x48) = r[2].uw[0];
    L101148:
        r[4].ud[0] = r[30].ud[0] + 0;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x103ab8, 0x101154)) // _i2b
            return;
    L101154:
        r[3].ud[0] = sx(word(call, call.sp() + 0x3c));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            word(call, call.sp() + 0x54) = r[2].uw[0];
            if (c)
                goto L101174;
        }
        r[5].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = r[3].ud[0] + 0;
        if (call.callGuest(8, 0x103d20, 0x101170)) // _pow5mult
            return;
    L101170:
        word(call, call.sp() + 0x54) = r[2].uw[0];
    L101174:
        {
            const bool c = r[23].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x3c));
            if (c)
                goto L1011cc;
        }
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 12;
        r[2].ud[0] = r[22].ud[0] & r[2].ud[0];
        if (r[2].ud[0] != 0)
        {
            word(call, call.sp() + 0x40) = 0;
            goto L1011c8;
        }
        r[2].ud[0] = static_cast<uint64_t>(sd(r[22].ud[0]) >> 32);
        r[3].ud[0] = 0x7ff00000;
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x18));
            if (c)
                goto L1011c4;
        }
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(word(call, call.sp() + 0x38));
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        word(call, call.sp() + 0x40) = r[3].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, call.sp() + 0x18) = r[4].uw[0];
        word(call, call.sp() + 0x38) = r[2].uw[0];
        goto L1011c8;
    L1011c4:
        word(call, call.sp() + 0x40) = 0;
    L1011c8:
        r[4].ud[0] = sx(word(call, call.sp() + 0x3c));
    L1011cc:
        {
            const bool c = r[4].ud[0] == 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x54));
            if (c)
                goto L1011f8;
        }
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x10));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
        if (call.callGuest(8, 0x103970, 0x1011ec)) // _hi0bits
            return;
    L1011ec:
        r[4].ud[0] = sx(word(call, call.sp() + 0x38));
        r[2].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
        goto L101200;
    L1011f8:
        r[3].ud[0] = sx(word(call, call.sp() + 0x38));
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
    L101200:
        r[20].ud[0] = r[2].ud[0] & 0x1f;
        {
            const bool c = r[20].ud[0] == 0;
            r[2].ud[0] = 0x20;
            if (c)
                goto L101210;
        }
        r[20].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
    L101210:
        r[2].ud[0] = sd(r[20].ud[0]) < 5 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
            if (c)
                goto L101240;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x38));
        r[20].ud[0] = sx(r[20].uw[0] - 0x4);
        r[2].ud[0] = sx(word(call, call.sp() + 0x18));
        r[17].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        word(call, call.sp() + 0x38) = r[4].uw[0];
        word(call, call.sp() + 0x18) = r[2].uw[0];
        goto L101264;
    L101240:
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x38));
            if (c)
                goto L101264;
        }
        r[20].ud[0] = sx(r[20].uw[0] + 0x1c);
        r[4].ud[0] = sx(word(call, call.sp() + 0x18));
        r[17].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
        word(call, call.sp() + 0x38) = r[3].uw[0];
        word(call, call.sp() + 0x18) = r[4].uw[0];
    L101264:
        r[2].ud[0] = sx(word(call, call.sp() + 0x18));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x48));
            if (c)
                goto L101280;
        }
        r[6].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x103e20, 0x10127c)) // _lshift
            return;
    L10127c:
        word(call, call.sp() + 0x48) = r[2].uw[0];
    L101280:
        r[3].ud[0] = sx(word(call, call.sp() + 0x38));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x54));
            if (c)
                goto L10129c;
        }
        r[6].ud[0] = r[3].ud[0] + 0;
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x103e20, 0x101298)) // _lshift
            return;
    L101298:
        word(call, call.sp() + 0x54) = r[2].uw[0];
    L10129c:
        r[4].ud[0] = sx(word(call, call.sp() + 0x30));
        {
            const bool c = r[4].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x48));
            if (c)
                goto L1012fc;
        }
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        if (call.callGuest(8, 0x103f98, 0x1012b0)) // __mcmp
            return;
    L1012b0:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x20));
            if (c)
                goto L101300;
        }
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x1012cc)) // _multadd
            return;
    L1012cc:
        word(call, call.sp() + 0x48) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x34));
        {
            const bool c = r[2].ud[0] == 0;
            r[19].ud[0] = sx(r[19].uw[0] - 0x1);
            if (c)
                goto L1012f4;
        }
        r[5].ud[0] = sx(word(call, call.sp() + 0x50));
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x1012f0)) // _multadd
            return;
    L1012f0:
        word(call, call.sp() + 0x50) = r[2].uw[0];
    L1012f4:
        r[3].ud[0] = sx(word(call, call.sp() + 0x28));
        word(call, call.sp() + 0x20) = r[3].uw[0];
    L1012fc:
        r[4].ud[0] = sx(word(call, call.sp() + 0x20));
    L101300:
        if (sd(r[4].ud[0]) > 0)
        {
            r[4].ud[0] = sx(word(call, call.sp() + 0x34));
            goto L10136c;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x8));
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, call.sp() + 0x34));
            goto L10136c;
        }
        {
            const bool c = sd(r[4].ud[0]) < 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x54));
            if (c)
                goto L101348;
        }
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 5;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x101330)) // _multadd
            return;
    L101330:
        word(call, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, call.sp() + 0x48));
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x103f98, 0x101340)) // __mcmp
            return;
    L101340:
        {
            const bool c = sd(r[2].ud[0]) > 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
            if (c)
                goto L101358;
        }
    L101348:
        r[4].ud[0] = sx(word(call, call.sp() + 0xc));
        r[19].ud[0] = ~(0 | r[4].ud[0]);
        r[23].ud[0] = sx(r[19].uw[0] + 0x1);
        goto L1016c0;
    L101358:
        r[2].ud[0] = 0x31;
    L10135c:
        r[23].ud[0] = sx(r[19].uw[0] + 0x2);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[21].ud[0] = sx(r[3].uw[0] + 0x1);
        goto L1016c0;
    L10136c:
        {
            const bool c = r[4].ud[0] == 0;
            r[20].ud[0] = 1;
            if (c)
                goto L1015c4;
        }
        {
            const bool c = sd(r[17].ud[0]) <= 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x50));
            if (c)
                goto L10138c;
        }
        r[6].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x103e20, 0x101388)) // _lshift
            return;
    L101388:
        word(call, call.sp() + 0x50) = r[2].uw[0];
    L10138c:
        r[2].ud[0] = sx(word(call, call.sp() + 0x50));
        r[3].ud[0] = sx(word(call, call.sp() + 0x40));
        {
            const bool c = r[3].ud[0] == 0;
            word(call, call.sp() + 0x4c) = r[2].uw[0];
            if (c)
                goto L1013e0;
        }
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x103638, 0x1013a8)) // _Balloc
            return;
    L1013a8:
        r[4].ud[0] = sx(word(call, call.sp() + 0x4c));
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        word(call, call.sp() + 0x50) = r[2].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[4].ud[0] = sx(r[2].uw[0] + 0xc);
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
        r[5].ud[0] = sx(r[2].uw[0] + 0xc);
        if (call.callGuest(8, 0x1033b0, 0x1013cc)) // memcpy
            return;
    L1013cc:
        r[5].ud[0] = sx(word(call, call.sp() + 0x50));
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x103e20, 0x1013dc)) // _lshift
            return;
    L1013dc:
        word(call, call.sp() + 0x50) = r[2].uw[0];
    L1013e0:
        r[20].ud[0] = 1;
        r[23].ud[0] = sx(r[19].uw[0] + 0x1);
        goto L101468;
    L1013f0:
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x101404)) // _multadd
            return;
    L101404:
        r[3].ud[0] = sx(word(call, call.sp() + 0x4c));
        r[4].ud[0] = sx(word(call, call.sp() + 0x50));
        {
            const bool c = r[3].ud[0] != r[4].ud[0];
            word(call, call.sp() + 0x48) = r[2].uw[0];
            if (c)
                goto L101434;
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[4].ud[0] = r[30].ud[0] + 0;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x101428)) // _multadd
            return;
    L101428:
        word(call, call.sp() + 0x50) = r[2].uw[0];
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        goto L101464;
    L101434:
        r[5].ud[0] = sx(word(call, call.sp() + 0x4c));
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x101448)) // _multadd
            return;
    L101448:
        r[5].ud[0] = sx(word(call, call.sp() + 0x50));
        r[4].ud[0] = r[30].ud[0] + 0;
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        r[6].ud[0] = 0xa;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x101460)) // _multadd
            return;
    L101460:
        word(call, call.sp() + 0x50) = r[2].uw[0];
    L101464:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L101468:
        r[4].ud[0] = sx(word(call, call.sp() + 0x48));
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        if (call.callGuest(8, 0x100378, 0x101474)) // quorem
            return;
    L101474:
        r[4].ud[0] = sx(word(call, call.sp() + 0x48));
        r[19].ud[0] = sx(r[2].uw[0] + 0x30);
        r[5].ud[0] = sx(word(call, call.sp() + 0x4c));
        if (call.callGuest(8, 0x103f98, 0x101484)) // __mcmp
            return;
    L101484:
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        r[16].ud[0] = r[2].ud[0] + 0;
        r[6].ud[0] = sx(word(call, call.sp() + 0x50));
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x104000, 0x101498)) // __mdiff
            return;
    L101498:
        r[18].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        {
            const bool c = r[2].ud[0] != 0;
            r[17].ud[0] = 1;
            if (c)
                goto L1014b8;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x48));
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x103f98, 0x1014b4)) // __mcmp
            return;
    L1014b4:
        r[17].ud[0] = r[2].ud[0] + 0;
    L1014b8:
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x1014c4)) // _Bfree
            return;
    L1014c4:
        {
            const bool c = r[17].ud[0] != 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L1014fc;
        }
        if (r[2].ud[0] != 0)
            goto L1014fc;
        r[2].ud[0] = r[22].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x39;
            if (c)
                goto L1014fc;
        }
        {
            const bool c = r[19].ud[0] == r[2].ud[0];
            r[2].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (c)
                goto L101594;
        }
        r[19].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
        goto L1016bc;
    L1014fc:
        if (sd(r[16].ud[0]) < 0)
            goto L101528;
        {
            const bool c = r[16].ud[0] != 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L101584;
        }
        if (r[3].ud[0] != 0)
            goto L101584;
        r[2].ud[0] = r[22].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
            goto L101584;
    L101528:
        {
            const bool c = sd(r[17].ud[0]) <= 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x48));
            if (c)
                goto L10157c;
        }
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x103e20, 0x10153c)) // _lshift
            return;
    L10153c:
        word(call, call.sp() + 0x48) = r[2].uw[0];
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x103f98, 0x10154c)) // __mcmp
            return;
    L10154c:
        r[17].ud[0] = r[2].ud[0] + 0;
        if (sd(r[17].ud[0]) > 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            goto L101570;
        }
        if (r[17].ud[0] != 0)
        {
            byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
            goto L1016bc;
        }
        r[2].ud[0] = r[19].ud[0] & 0x1;
        if (r[2].ud[0] == 0)
        {
            byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
            goto L1016bc;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L101570:
        r[2].ud[0] = 0x3a;
        {
            const bool c = r[19].ud[0] == r[2].ud[0];
            r[2].ud[0] = 0x39;
            if (c)
                goto L101598;
        }
    L10157c:
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
        goto L1016bc;
    L101584:
        {
            const bool c = sd(r[17].ud[0]) <= 0;
            r[2].ud[0] = 0x39;
            if (c)
                goto L1015ac;
        }
        {
            const bool c = r[19].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(r[19].uw[0] + 0x1);
            if (c)
                goto L1015a4;
        }
    L101594:
        r[2].ud[0] = 0x39;
    L101598:
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        goto L101650;
    L1015a4:
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1016bc;
    L1015ac:
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
        r[4].ud[0] = sx(word(call, call.sp() + 0x20));
        {
            const bool c = r[20].ud[0] != r[4].ud[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x1013f0))
                    return;
                goto L1013f0;
            }
        }
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        goto L101614;
    L1015c4:
        r[23].ud[0] = sx(r[19].uw[0] + 0x1);
        goto L1015ec;
    L1015d0:
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x1015e4)) // _multadd
            return;
    L1015e4:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        word(call, call.sp() + 0x48) = r[2].uw[0];
    L1015ec:
        r[4].ud[0] = sx(word(call, call.sp() + 0x48));
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        if (call.callGuest(8, 0x100378, 0x1015f8)) // quorem
            return;
    L1015f8:
        r[19].ud[0] = sx(r[2].uw[0] + 0x30);
        r[3].ud[0] = sx(word(call, call.sp() + 0x20));
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
        r[2].ud[0] = sd(r[20].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x1015d0))
                    return;
                goto L1015d0;
            }
        }
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
    L101614:
        r[4].ud[0] = r[30].ud[0] + 0;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x103e20, 0x101620)) // _lshift
            return;
    L101620:
        word(call, call.sp() + 0x48) = r[2].uw[0];
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x103f98, 0x101630)) // __mcmp
            return;
    L101630:
        r[16].ud[0] = r[2].ud[0] + 0;
        if (sd(r[16].ud[0]) > 0)
        {
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
            goto L101654;
        }
        {
            const bool c = r[16].ud[0] != 0;
            r[3].ud[0] = 0x30;
            if (c)
                goto L1016a0;
        }
        r[2].ud[0] = r[19].ud[0] & 0x1;
        if (r[2].ud[0] == 0)
        {
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
            goto L1016a4;
        }
    L101650:
        r[21].ud[0] = sx(r[21].uw[0] - 0x1);
    L101654:
        r[3].ud[0] = 0x39;
        goto L10166c;
    L101660:
        r[4].ud[0] = sx(word(call, call.sp() + 0x58));
        {
            const bool c = r[21].ud[0] == r[4].ud[0];
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
            if (c)
                goto L101684;
        }
    L10166c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[4].ud[0] = byte(call, r[21].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x101660))
                    return;
                goto L101660;
            }
        }
        r[2].ud[0] = sx(r[4].uw[0] + 0x1);
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1016bc;
    L101684:
        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
        r[2].ud[0] = 0x31;
        r[23].ud[0] = sx(r[23].uw[0] + 0x1);
        r[21].ud[0] = sx(r[3].uw[0] + 0x1);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1016c0;
    L1016a0:
        r[21].ud[0] = sx(r[21].uw[0] - 0x1);
    L1016a4:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        if (r[2].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x1016a0))
                return;
            goto L1016a0;
        }
    L1016bc:
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
    L1016c0:
        r[5].ud[0] = sx(word(call, call.sp() + 0x54));
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x1016cc)) // _Bfree
            return;
    L1016cc:
        r[4].ud[0] = sx(word(call, call.sp() + 0x50));
        {
            const bool c = r[4].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
            if (c)
                goto L101704;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = sx(word(call, call.sp() + 0x50));
            if (c)
                goto L1016f4;
        }
        {
            const bool c = r[2].ud[0] == r[4].ud[0];
            r[5].ud[0] = r[2].ud[0] + 0;
            if (c)
                goto L1016f0;
        }
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x1016f0)) // _Bfree
            return;
    L1016f0:
        r[5].ud[0] = sx(word(call, call.sp() + 0x50));
    L1016f4:
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x1016fc)) // _Bfree
            return;
    L1016fc:
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        goto L101708;
    L101704:
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
    L101708:
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x101710)) // _Bfree
            return;
    L101710:
        byte(call, r[21].uw[0]) = static_cast<uint8_t>(0);
        r[3].ud[0] = sx(word(call, call.sp() + 0x10));
        word(call, r[3].uw[0]) = r[23].uw[0];
        r[4].ud[0] = sx(word(call, call.sp() + 0x14));
        if (r[4].ud[0] != 0)
        {
            word(call, r[4].uw[0]) = r[21].uw[0];
            goto L101728;
        }
    L101728:
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
    L10172c:
        r[31].ud[0] = dword(call, call.sp() + 0xf0);
        r[30].ud[0] = dword(call, call.sp() + 0xe0);
        r[23].ud[0] = dword(call, call.sp() + 0xd0);
        r[22].ud[0] = dword(call, call.sp() + 0xc0);
        r[21].ud[0] = dword(call, call.sp() + 0xb0);
        r[20].ud[0] = dword(call, call.sp() + 0xa0);
        r[19].ud[0] = dword(call, call.sp() + 0x90);
        r[18].ud[0] = dword(call, call.sp() + 0x80);
        r[17].ud[0] = dword(call, call.sp() + 0x70);
        r[16].ud[0] = dword(call, call.sp() + 0x60);
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x100590, 0x100600, 0x1006b8, 0x100700, 0x1007b0, 0x1007c8, 0x100808, 0x100818, 0x100828, 0x100834,
               0x100844, 0x100850, 0x10085c, 0x10086c, 0x10087c, 0x100888, 0x1008c0, 0x100a00, 0x100a3c, 0x100aa4,
               0x100ad0, 0x100ab8, 0x100aec, 0x100b20, 0x100b48, 0x100b30, 0x100b74, 0x100bac, 0x100bb8, 0x100bc4,
               0x100bd4, 0x100c1c, 0x100c2c, 0x100c40, 0x100c4c, 0x100c8c, 0x100c98, 0x100cb0, 0x100cc4, 0x100cd0,
               0x100cdc, 0x100ce8, 0x100d04, 0x100d1c, 0x100d28, 0x100ca0, 0x100d6c, 0x100d8c, 0x100d98, 0x100da4,
               0x100db0, 0x100d78, 0x100dd8, 0x100de4, 0x100dfc, 0x100e08, 0x100e18, 0x100ea4, 0x100eb0, 0x100ee0,
               0x100ef0, 0x100f04, 0x100f0c, 0x100f18, 0x100f24, 0x100f30, 0x100ed0, 0x100f50, 0x100f60, 0x100f74,
               0x100f9c, 0x101070, 0x1010f0, 0x101104, 0x101114, 0x101130, 0x101144, 0x101154, 0x101170, 0x1011ec,
               0x10127c, 0x101298, 0x1012b0, 0x1012cc, 0x1012f0, 0x101330, 0x101340, 0x101388, 0x1013a8, 0x1013cc,
               0x1013dc, 0x101404, 0x101428, 0x101448, 0x101460, 0x101474, 0x101484, 0x101498, 0x1014b4, 0x1014c4,
               0x10153c, 0x10154c, 0x1013f0, 0x1015e4, 0x1015f8, 0x1015d0, 0x101620, 0x101630, 0x101660, 0x1016a0,
               0x1016cc, 0x1016f0, 0x1016fc, 0x101710);

    // __errno(): a leaf (no calls).
    DC_ROUTINE(0x101760, "__errno", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x24fdec));
        return;
    }

    // std(): a leaf (no calls).
    DC_ROUTINE(0x101928, "std", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x100000;
        r[3].ud[0] = 0x100000;
        r[8].ud[0] = 0x100000;
        r[9].ud[0] = 0x100000;
        r[2].ud[0] = 0x1050c8;
        r[3].ud[0] = 0x105130;
        r[8].ud[0] = 0x1051b0;
        r[9].ud[0] = 0x105218;
        word(call, r[4].uw[0] + 0x54) = r[7].uw[0];
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[5].uw[0]);
        half(call, r[4].uw[0] + 0xe) = static_cast<uint16_t>(r[6].uw[0]);
        word(call, r[4].uw[0] + 0x20) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x24) = r[3].uw[0];
        word(call, r[4].uw[0] + 0x28) = r[8].uw[0];
        word(call, r[4].uw[0] + 0x2c) = r[9].uw[0];
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x10) = 0;
        word(call, r[4].uw[0] + 0x18) = 0;
        word(call, r[4].uw[0] + 0x1c) = r[4].uw[0];
        return;
    }

    // __sfmoreglue(): it calls _malloc_r, memset.
    DC_ROUTINE(0x101980, "__sfmoreglue", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1019a8: goto L1019a8;
        case 0x1019d4: goto L1019d4;
        default: break;
        }
        call.open(0x40, saves);
        r[2].ud[0] = 0x58;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[5].ud[0] = sx(r[18].uw[0] + 0xc);
        if (call.callGuest(8, 0x102a80, 0x1019a8)) // _malloc_r
            return;
    L1019a8:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[16].ud[0] == 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L1019d8;
        }
        r[2].ud[0] = sx(r[16].uw[0] + 0xc);
        word(call, r[16].uw[0] + 0x4) = r[17].uw[0];
        word(call, r[16].uw[0]) = 0;
        r[4].ud[0] = r[2].ud[0] + 0;
        r[6].ud[0] = r[18].ud[0] + 0;
        word(call, r[16].uw[0] + 0x8) = r[2].uw[0];
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103568, 0x1019d4)) // memset
            return;
    L1019d4:
        r[2].ud[0] = r[16].ud[0] + 0;
    L1019d8:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x101980, 0x1019a8, 0x1019d4);

    // __sfp(): it calls __sinit, __sfmoreglue.
    DC_ROUTINE(0x1019f0, "__sfp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x101a18: goto L101a18;
        case 0x101a38: goto L101a38;
        case 0x101a24: goto L101a24;
        case 0x101a64: goto L101a64;
        case 0x101a20: goto L101a20;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x38));
        {
            const bool c = r[2].ud[0] != 0;
            r[16].ud[0] = sx(r[17].uw[0] + 0x1d8);
            if (c)
                goto L101a28;
        }
        if (call.callGuest(8, 0x101af0, 0x101a18)) // __sinit
            return;
    L101a18:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        goto L101a2c;
    L101a20:
        r[3].ud[0] = r[2].ud[0] + 0;
    L101a24:
        r[16].ud[0] = r[3].ud[0] + 0;
    L101a28:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
    L101a2c:
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        {
            const bool c = sd(r[3].ud[0]) < 0;
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            if (c)
                goto L101a4c;
        }
    L101a38:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xc)));
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            if (c)
                goto L101a7c;
        }
        {
            const bool c = sd(r[3].ud[0]) >= 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x58);
            if (c)
            {
                if (call.checkpoint(32, 0x101a38))
                    return;
                goto L101a38;
            }
        }
    L101a4c:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x101a24))
                    return;
                goto L101a24;
            }
        }
        r[4].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x101980, 0x101a64)) // __sfmoreglue
            return;
    L101a64:
        {
            const bool c = r[2].ud[0] != 0;
            word(call, r[16].uw[0]) = r[2].uw[0];
            if (c)
            {
                if (call.checkpoint(32, 0x101a20))
                    return;
                goto L101a20;
            }
        }
        r[3].ud[0] = 0xc;
        r[2].ud[0] = 0 + 0;
        word(call, r[17].uw[0]) = r[3].uw[0];
        goto L101abc;
    L101a7c:
        r[2].ud[0] = 1;
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        half(call, r[4].uw[0] + 0xe) = static_cast<uint16_t>(r[3].uw[0]);
        r[2].ud[0] = r[4].ud[0] + 0;
        word(call, r[4].uw[0] + 0x54) = r[17].uw[0];
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x10) = 0;
        word(call, r[4].uw[0] + 0x14) = 0;
        word(call, r[4].uw[0] + 0x18) = 0;
        word(call, r[4].uw[0] + 0x30) = 0;
        word(call, r[4].uw[0] + 0x34) = 0;
        word(call, r[4].uw[0] + 0x44) = 0;
        word(call, r[4].uw[0] + 0x48) = 0;
    L101abc:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1019f0, 0x101a18, 0x101a38, 0x101a24, 0x101a64, 0x101a20);

    // _cleanup_r(): a leaf (no calls).
    DC_ROUTINE(0x101ad0, "_cleanup_r", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = 0x100000;
        r[5].ud[0] = sx(0x101820);
        call.callGuest(8, 0x1024b8, r[31].uw[0]); // _fwalk, a tail call (it returns to the caller)
        return;
    }

    // _cleanup(): a leaf (no calls).
    DC_ROUTINE(0x101ae0, "_cleanup", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x24fdec));
        call.callGuest(8, 0x101ad0, r[31].uw[0]); // _cleanup_r, a tail call (it returns to the caller)
        return;
    }

    // __sinit(): it calls std.
    DC_ROUTINE(0x101af0, "__sinit", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x101b30: goto L101b30;
        case 0x101b44: goto L101b44;
        case 0x101b58: goto L101b58;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x100000;
        dword(call, call.sp()) = r[16].ud[0];
        r[2].ud[0] = 0x101ad0;
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = sx(r[16].uw[0] + 0x1e4);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[3].ud[0] = 1;
        word(call, r[16].uw[0] + 0x3c) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x38) = r[3].uw[0];
        r[4].ud[0] = r[17].ud[0] + 0;
        r[7].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 4;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x101928, 0x101b30)) // std
            return;
    L101b30:
        r[4].ud[0] = sx(r[16].uw[0] + 0x23c);
        r[7].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 9;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x101928, 0x101b44)) // std
            return;
    L101b44:
        r[4].ud[0] = sx(r[16].uw[0] + 0x294);
        r[7].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0xa;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x101928, 0x101b58)) // std
            return;
    L101b58:
        r[2].ud[0] = 3;
        word(call, r[16].uw[0] + 0x1e0) = r[17].uw[0];
        word(call, r[16].uw[0] + 0x1dc) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x1d8) = 0;
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x101af0, 0x101b30, 0x101b44, 0x101b58);

    // fiprintf(): it calls vfiprintf.
    DC_ROUTINE(0x101b80, "fiprintf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x101ba8: goto L101ba8;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x50) = r[6].ud[0];
        dword(call, call.sp()) = r[31].ud[0];
        r[6].ud[0] = sx(call.sp() + 0x50);
        dword(call, call.sp() + 0x58) = r[7].ud[0];
        dword(call, call.sp() + 0x60) = r[8].ud[0];
        dword(call, call.sp() + 0x68) = r[9].ud[0];
        dword(call, call.sp() + 0x70) = r[10].ud[0];
        dword(call, call.sp() + 0x78) = r[11].ud[0];
        if (call.callGuest(8, 0x106ec0, 0x101ba8)) // vfiprintf
            return;
    L101ba8:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x101b80, 0x101ba8);

    // _fstat_r(): it calls fstat.
    DC_ROUTINE(0x102080, "_fstat_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1020a8: goto L1020a8;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[4].ud[0] = r[5].ud[0] + 0;
        r[17].ud[0] = 0x1db0000;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = r[6].ud[0] + 0;
        word(call, 0x1dabc94) = 0;
        if (call.callGuest(8, 0x114a28, 0x1020a8)) // fstat
            return;
    L1020a8:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x20);
            if (c)
                goto L1020c8;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x436c));
        if (r[2].ud[0] != 0)
        {
            word(call, r[16].uw[0]) = r[2].uw[0];
            goto L1020c8;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L1020c8:
        r[2].ud[0] = r[3].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x102080, 0x1020a8);

    // _setlocale_r(): it calls strcmp.
    DC_ROUTINE(0x102550, "_setlocale_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x102588: goto L102588;
        case 0x10259c: goto L10259c;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[16].ud[0] = r[6].ud[0] + 0;
        {
            const bool c = r[16].ud[0] == 0;
            dword(call, call.sp() + 0x30) = r[19].ud[0];
            if (c)
                goto L1025b0;
        }
        r[19].ud[0] = 0x290000;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0x296960;
        if (call.callGuest(8, 0x105420, 0x102588)) // strcmp
            return;
    L102588:
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = 0x290000;
            if (c)
                goto L1025a4;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0x296950;
        if (call.callGuest(8, 0x105420, 0x10259c)) // strcmp
            return;
    L10259c:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L1025b8;
        }
    L1025a4:
        word(call, r[17].uw[0] + 0x34) = r[16].uw[0];
        word(call, r[17].uw[0] + 0x30) = r[18].uw[0];
        goto L1025b4;
    L1025b0:
        r[19].ud[0] = 0x290000;
    L1025b4:
        r[2].ud[0] = sx(r[19].uw[0] + 0x6960);
    L1025b8:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x102550, 0x102588, 0x10259c);

    // _localeconv_r(): a leaf (no calls).
    DC_ROUTINE(0x1025d8, "_localeconv_r", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x296920;
        return;
    }

    // setlocale(): it calls _setlocale_r.
    DC_ROUTINE(0x1025e8, "setlocale", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x102608: goto L102608;
        default: break;
        }
        r[2].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[6].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x102550, 0x102608)) // _setlocale_r
            return;
    L102608:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x1025e8, 0x102608);

    // localeconv(): it calls _localeconv_r.
    DC_ROUTINE(0x102618, "localeconv", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x102630: goto L102630;
        default: break;
        }
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x1025d8, 0x102630)) // _localeconv_r
            return;
    L102630:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x102618, 0x102630);

    // _lseek_r(): it calls lseek.
    DC_ROUTINE(0x102640, "_lseek_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10266c: goto L10266c;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[4].ud[0] = r[5].ud[0] + 0;
        r[17].ud[0] = 0x1db0000;
        r[5].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        word(call, 0x1dabc94) = 0;
        r[6].ud[0] = r[7].ud[0] + 0;
        if (call.callGuest(8, 0x114970, 0x10266c)) // lseek
            return;
    L10266c:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x20);
            if (c)
                goto L10268c;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x436c));
        if (r[2].ud[0] != 0)
        {
            word(call, r[16].uw[0]) = r[2].uw[0];
            goto L10268c;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L10268c:
        r[2].ud[0] = r[3].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x102640, 0x10266c);

    // __smakebuf(): it calls _fstat_r, _malloc_r, isatty.
    DC_ROUTINE(0x1026a0, "__smakebuf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1026f4: goto L1026f4;
        case 0x102768: goto L102768;
        case 0x1027c4: goto L1027c4;
        default: break;
        }
        call.open(0xb0, saves);
        dword(call, call.sp() + 0x70) = r[16].ud[0];
        dword(call, call.sp() + 0xa0) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x90) = r[18].ud[0];
        dword(call, call.sp() + 0x80) = r[17].ud[0];
        r[3].ud[0] = half(call, r[16].uw[0] + 0xc);
        r[2].ud[0] = r[3].ud[0] & 0x2;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
                goto L1026dc;
        }
        r[3].ud[0] = sx(r[16].uw[0] + 0x43);
        word(call, r[16].uw[0] + 0x14) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x10) = r[3].uw[0];
        word(call, r[16].uw[0]) = r[3].uw[0];
        goto L1027d8;
    L1026dc:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        {
            const bool c = sd(r[5].ud[0]) < 0;
            r[2].ud[0] = r[3].ud[0] | 0x800;
            if (c)
                goto L102704;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        r[6].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x102080, 0x1026f4)) // _fstat_r
            return;
    L1026f4:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4));
            if (c)
                goto L102714;
        }
        r[3].ud[0] = half(call, r[16].uw[0] + 0xc);
        r[2].ud[0] = r[3].ud[0] | 0x800;
    L102704:
        r[17].ud[0] = 0 + 0;
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[18].ud[0] = 0x400;
        goto L10275c;
    L102714:
        r[18].ud[0] = 0x400;
        r[4].ud[0] = 0x8000;
        r[17].ud[0] = r[2].ud[0] & 0xf000;
        r[2].ud[0] = r[17].ud[0] + 0;
        r[3].ud[0] = r[17].ud[0] ^ 0x2000;
        {
            const bool c = r[2].ud[0] != r[4].ud[0];
            r[17].ud[0] = r[3].ud[0] < 0x1 ? 1 : 0;
            if (c)
                goto L102750;
        }
        r[2].ud[0] = 0x100000;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
        r[2].ud[0] = 0x1051b0;
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
            if (c)
                goto L102754;
        }
        word(call, r[16].uw[0] + 0x4c) = r[18].uw[0];
        r[2].ud[0] = r[2].ud[0] | 0x400;
        goto L102758;
    L102750:
        r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
    L102754:
        r[2].ud[0] = r[2].ud[0] | 0x800;
    L102758:
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
    L10275c:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        r[5].ud[0] = 0x400;
        if (call.callGuest(8, 0x102a80, 0x102768)) // _malloc_r
            return;
    L102768:
        r[5].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[5].ud[0] != 0;
            r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
            if (c)
                goto L102794;
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0x43);
        r[3].ud[0] = 1;
        word(call, r[16].uw[0] + 0x10) = r[4].uw[0];
        r[2].ud[0] = r[2].ud[0] | 0x2;
        word(call, r[16].uw[0] + 0x14) = r[3].uw[0];
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        word(call, r[16].uw[0]) = r[4].uw[0];
        goto L1027d8;
    L102794:
        r[3].ud[0] = 0x100000;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        r[3].ud[0] = 0x101ad0;
        r[2].ud[0] = r[2].ud[0] | 0x80;
        word(call, r[16].uw[0] + 0x10) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x3c) = r[3].uw[0];
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        word(call, r[16].uw[0] + 0x14) = r[18].uw[0];
        {
            const bool c = r[17].ud[0] == 0;
            word(call, r[16].uw[0]) = r[5].uw[0];
            if (c)
                goto L1027d8;
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        if (call.callGuest(8, 0x114a20, 0x1027c4)) // isatty
            return;
    L1027c4:
        {
            const bool c = r[2].ud[0] == 0;
            r[31].ud[0] = dword(call, call.sp() + 0xa0);
            if (c)
                goto L1027dc;
        }
        r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
        r[2].ud[0] = r[2].ud[0] | 0x1;
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
    L1027d8:
        r[31].ud[0] = dword(call, call.sp() + 0xa0);
    L1027dc:
        r[18].ud[0] = dword(call, call.sp() + 0x90);
        r[17].ud[0] = dword(call, call.sp() + 0x80);
        r[16].ud[0] = dword(call, call.sp() + 0x70);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1027f0);
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1026a0, 0x1026f4, 0x102768, 0x1027c4);

    // _Balloc(): it calls _calloc_r.
    DC_ROUTINE(0x103638, "_Balloc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103664: goto L103664;
        case 0x1036a8: goto L1036a8;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4c));
        {
            const bool c = r[3].ud[0] != 0;
            r[17].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L103670;
        }
        r[5].ud[0] = 4;
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x100260, 0x103664)) // _calloc_r
            return;
    L103664:
        {
            const bool c = r[2].ud[0] == 0;
            word(call, r[16].uw[0] + 0x4c) = r[2].uw[0];
            if (c)
                goto L1036b4;
        }
        r[3].ud[0] = r[2].ud[0] + 0;
    L103670:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
                goto L103690;
        }
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        word(call, r[4].uw[0]) = r[2].uw[0];
        goto L1036c0;
    L103690:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[16].ud[0] = sx(r[2].uw[0] << (r[17].uw[0] & 31));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(r[16].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + 0x14);
        if (call.callGuest(8, 0x100260, 0x1036a8)) // _calloc_r
            return;
    L1036a8:
        r[3].ud[0] = r[2].ud[0] + 0;
        if (r[3].ud[0] != 0)
        {
            word(call, r[3].uw[0] + 0x4) = r[17].uw[0];
            goto L1036bc;
        }
    L1036b4:
        r[2].ud[0] = 0 + 0;
        goto L1036cc;
    L1036bc:
        word(call, r[3].uw[0] + 0x8) = r[16].uw[0];
    L1036c0:
        word(call, r[3].uw[0] + 0x10) = 0;
        r[2].ud[0] = r[3].ud[0] + 0;
        word(call, r[3].uw[0] + 0xc) = 0;
    L1036cc:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x103638, 0x103664, 0x1036a8);

    // _Bfree(): a leaf (no calls).
    DC_ROUTINE(0x1036e0, "_Bfree", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[5].ud[0] == 0)
            goto L103704;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x4c));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[2].uw[0]) = r[5].uw[0];
    L103704:
        return;
    }

    // _multadd(): it calls _Balloc, memcpy, _Bfree.
    DC_ROUTINE(0x103710, "_multadd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103750: goto L103750;
        case 0x1037bc: goto L1037bc;
        case 0x1037d8: goto L1037d8;
        case 0x1037e4: goto L1037e4;
        default: break;
        }
        call.open(0x60, saves);
        r[8].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        r[9].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[20].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[19].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[10].ud[0] = sx(r[17].uw[0] + 0x14);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[7].ud[0] = r[10].ud[0] + 0;
        r[18].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
    L103750:
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        r[6].ud[0] = sd(r[9].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        r[4].ud[0] = r[3].ud[0] & 0xffff;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[8].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] >> 16);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[8].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[5].ud[0] = sx(r[4].uw[0] >> 16);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[4].ud[0] = r[4].ud[0] & 0xffff;
        r[2].ud[0] = sx(r[3].uw[0] << 16);
        r[19].ud[0] = sx(r[3].uw[0] >> 16);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[7].uw[0]) = r[2].uw[0];
        {
            const bool c = r[6].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x103750))
                    return;
                goto L103750;
            }
        }
        {
            const bool c = r[19].ud[0] == 0;
            r[2].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L103804;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            if (c)
                goto L1037f0;
        }
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[4].ud[0] = r[20].ud[0] + 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        if (call.callGuest(8, 0x103638, 0x1037bc)) // _Balloc
            return;
    L1037bc:
        r[6].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = sx(r[17].uw[0] + 0xc);
        r[4].ud[0] = sx(r[16].uw[0] + 0xc);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        if (call.callGuest(8, 0x1033b0, 0x1037d8)) // memcpy
            return;
    L1037d8:
        r[5].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = r[20].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x1037e4)) // _Bfree
            return;
    L1037e4:
        r[17].ud[0] = r[16].ud[0] + 0;
        r[10].ud[0] = sx(r[17].uw[0] + 0x14);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
    L1037f0:
        r[2].ud[0] = sx(r[10].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        word(call, r[2].uw[0]) = r[19].uw[0];
        word(call, r[17].uw[0] + 0x10) = r[18].uw[0];
        r[2].ud[0] = r[17].ud[0] + 0;
    L103804:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x103710, 0x103750, 0x1037bc, 0x1037d8, 0x1037e4);

    // _s2b(): it calls _Balloc, _multadd.
    DC_ROUTINE(0x103828, "_s2b", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103890: goto L103890;
        case 0x1038c4: goto L1038c4;
        case 0x1038f8: goto L1038f8;
        case 0x1038e0: goto L1038e0;
        case 0x10393c: goto L10393c;
        case 0x103920: goto L103920;
        default: break;
        }
        call.open(0x80, saves);
        r[2].ud[0] = 9;
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        r[21].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[22].ud[0];
        r[3].ud[0] = sx(r[21].uw[0] + 0x8);
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[7].ud[0] = 1;
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[20].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[19].ud[0] = r[6].ud[0] + 0;
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x103870;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L103874;
        }
    L103874:
        r[22].ud[0] = r[8].ud[0] + 0;
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L1038b4;
        }
        r[18].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
    L103890:
        r[7].ud[0] = sx(r[7].uw[0] << 1);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x103890))
                return;
            goto L103890;
        }
        r[4].ud[0] = r[20].ud[0] + 0;
        goto L1038bc;
    L1038b4:
        r[18].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
        r[4].ud[0] = r[20].ud[0] + 0;
    L1038bc:
        r[17].ud[0] = 9;
        if (call.callGuest(8, 0x103638, 0x1038c4)) // _Balloc
            return;
    L1038c4:
        r[5].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = 1;
        word(call, r[5].uw[0] + 0x14) = r[22].uw[0];
        {
            const bool c = r[18].ud[0] != 0;
            word(call, r[5].uw[0] + 0x10) = r[2].uw[0];
            if (c)
                goto L103910;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x9);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
    L1038e0:
        r[4].ud[0] = r[20].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        r[7].ud[0] = sx(r[7].uw[0] - 0x30);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, 0x103710, 0x1038f8)) // _multadd
            return;
    L1038f8:
        r[5].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
            if (call.checkpoint(32, 0x1038e0))
                return;
            goto L1038e0;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        goto L103914;
    L103910:
        r[16].ud[0] = sx(r[16].uw[0] + 0xa);
    L103914:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[17].ud[0] = sx(r[21].uw[0] - r[17].uw[0]);
            if (c)
                goto L103944;
        }
    L103920:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        r[4].ud[0] = r[20].ud[0] + 0;
        r[6].ud[0] = 0xa;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[7].ud[0] = sx(r[7].uw[0] - 0x30);
        r[17].ud[0] = sx(r[17].uw[0] - 0x1);
        if (call.callGuest(8, 0x103710, 0x10393c)) // _multadd
            return;
    L10393c:
        {
            const bool c = r[17].ud[0] != 0;
            r[5].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x103920))
                    return;
                goto L103920;
            }
        }
    L103944:
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        r[2].ud[0] = r[5].ud[0] + 0;
        r[22].ud[0] = dword(call, call.sp() + 0x60);
        r[21].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x103828, 0x103890, 0x1038c4, 0x1038f8, 0x1038e0, 0x10393c, 0x103920);

    // _hi0bits(): a leaf (no calls).
    DC_ROUTINE(0x103970, "_hi0bits", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L103988;
        }
        r[5].ud[0] = 0x10;
        r[4].ud[0] = sx(r[4].uw[0] << 16);
    L103988:
        r[2].ud[0] = 0xffffffffff000000ull;
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        if (r[2].ud[0] != 0)
            goto L1039a0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] << 8);
    L1039a0:
        r[2].ud[0] = 0xfffffffff0000000ull;
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        if (r[2].ud[0] != 0)
            goto L1039b8;
        r[5].ud[0] = sx(r[5].uw[0] + 0x4);
        r[4].ud[0] = sx(r[4].uw[0] << 4);
    L1039b8:
        r[2].ud[0] = 0xffffffffc0000000ull;
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        if (r[2].ud[0] != 0)
            goto L1039d0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x2);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
    L1039d0:
        {
            const bool c = sd(r[4].ud[0]) < 0;
            r[3].ud[0] = 0x40000000;
            if (c)
                goto L1039e8;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0x20;
            if (c)
                goto L1039ec;
        }
    L1039e8:
        r[2].ud[0] = r[5].ud[0] + 0;
    L1039ec:
        return;
    }

    // _lo0bits(): a leaf (no calls).
    DC_ROUTINE(0x1039f8, "_lo0bits", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = r[3].ud[0] & 0x7;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] & 0x1;
            if (c)
                goto L103a3c;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] & 0x2;
            if (c)
                goto L103a18;
        }
        r[2].ud[0] = 0 + 0;
        return;
    L103a18:
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] >> 2);
            goto L103a30;
        }
        r[3].ud[0] = sx(r[3].uw[0] >> 1);
        r[2].ud[0] = 1;
        word(call, r[4].uw[0]) = r[3].uw[0];
        return;
    L103a30:
        r[2].ud[0] = 2;
        word(call, r[4].uw[0]) = r[3].uw[0];
        return;
    L103a3c:
        r[2].ud[0] = r[3].ud[0] & 0xffff;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L103a50;
        }
        r[5].ud[0] = 0x10;
        r[3].ud[0] = sx(r[3].uw[0] >> 16);
    L103a50:
        r[2].ud[0] = r[3].ud[0] & 0xff;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] & 0xf;
            if (c)
                goto L103a68;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        r[3].ud[0] = sx(r[3].uw[0] >> 8);
        r[2].ud[0] = r[3].ud[0] & 0xf;
    L103a68:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] & 0x3;
            if (c)
                goto L103a7c;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x4);
        r[3].ud[0] = sx(r[3].uw[0] >> 4);
        r[2].ud[0] = r[3].ud[0] & 0x3;
    L103a7c:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] & 0x1;
            if (c)
                goto L103a90;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x2);
        r[3].ud[0] = sx(r[3].uw[0] >> 2);
        r[2].ud[0] = r[3].ud[0] & 0x1;
    L103a90:
        if (r[2].ud[0] != 0)
        {
            word(call, r[4].uw[0]) = r[3].uw[0];
            goto L103ab0;
        }
        r[3].ud[0] = sx(r[3].uw[0] >> 1);
        {
            const bool c = r[3].ud[0] != 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            if (c)
                goto L103aac;
        }
        r[2].ud[0] = 0x20;
        return;
    L103aac:
        word(call, r[4].uw[0]) = r[3].uw[0];
    L103ab0:
        r[2].ud[0] = r[5].ud[0] + 0;
        return;
    }

    // _i2b(): it calls _Balloc.
    DC_ROUTINE(0x103ab8, "_i2b", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103ad0: goto L103ad0;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x103638, 0x103ad0)) // _Balloc
            return;
    L103ad0:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = 1;
        word(call, r[3].uw[0] + 0x14) = r[16].uw[0];
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        word(call, r[3].uw[0] + 0x10) = r[4].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x103ab8, 0x103ad0);

    // _multiply(): it calls _Balloc.
    DC_ROUTINE(0x103af0, "_multiply", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103b54: goto L103b54;
        case 0x103b80: goto L103b80;
        case 0x103bf0: goto L103bf0;
        case 0x103c70: goto L103c70;
        case 0x103bd0: goto L103bd0;
        case 0x103cd8: goto L103cd8;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[18].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
        r[19].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[25].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L103b3c;
        }
        r[16].ud[0] = r[17].ud[0] + 0;
        r[17].ud[0] = r[25].ud[0] + 0;
        r[18].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
        r[19].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
    L103b3c:
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        r[20].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[5].ud[0] = sd(r[5].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        r[5].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        if (call.callGuest(8, 0x103638, 0x103b54)) // _Balloc
            return;
    L103b54:
        r[25].ud[0] = r[2].ud[0] + 0;
        r[21].ud[0] = sx(r[20].uw[0] << 2);
        r[24].ud[0] = sx(r[25].uw[0] + 0x14);
        r[4].ud[0] = sx(r[24].uw[0] + r[21].uw[0]);
        r[2].ud[0] = r[24].ud[0] < r[4].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[9].ud[0] = r[24].ud[0] + 0;
            if (c)
                goto L103ba4;
        }
        r[14].ud[0] = sx(r[16].uw[0] + 0x14);
        r[5].ud[0] = sx(r[18].uw[0] << 2);
        r[6].ud[0] = sx(r[17].uw[0] + 0x14);
        r[3].ud[0] = sx(r[19].uw[0] << 2);
    L103b80:
        word(call, r[9].uw[0]) = 0;
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[2].ud[0] = r[9].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x103b80))
                return;
            goto L103b80;
        }
        r[12].ud[0] = r[6].ud[0] + 0;
        goto L103bb8;
    L103ba4:
        r[14].ud[0] = sx(r[16].uw[0] + 0x14);
        r[5].ud[0] = sx(r[18].uw[0] << 2);
        r[6].ud[0] = sx(r[17].uw[0] + 0x14);
        r[3].ud[0] = sx(r[19].uw[0] << 2);
        r[12].ud[0] = r[6].ud[0] + 0;
    L103bb8:
        r[17].ud[0] = sx(r[14].uw[0] + r[5].uw[0]);
        r[18].ud[0] = sx(r[12].uw[0] + r[3].uw[0]);
        r[2].ud[0] = r[12].ud[0] < r[18].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[13].ud[0] = r[24].ud[0] + 0;
            if (c)
                goto L103cd4;
        }
    L103bd0:
        r[2].ud[0] = sx(word(call, r[12].uw[0]));
        r[10].ud[0] = r[2].ud[0] & 0xffff;
        {
            const bool c = r[10].ud[0] == 0;
            r[8].ud[0] = r[13].ud[0] + 0;
            if (c)
                goto L103c4c;
        }
        r[9].ud[0] = r[14].ud[0] + 0;
        r[11].ud[0] = 0 + 0;
        r[16].ud[0] = sx(r[12].uw[0] + 0x4);
        r[15].ud[0] = sx(r[8].uw[0] + 0x4);
    L103bf0:
        r[3].ud[0] = sx(word(call, r[9].uw[0]));
        r[4].ud[0] = sx(word(call, r[8].uw[0]));
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[2].ud[0] = r[3].ud[0] & 0xffff;
        r[6].ud[0] = r[9].ud[0] < r[17].ud[0] ? 1 : 0;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[10].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] >> 16);
        r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[3].uw[0], r[10].uw[0]);
        r[5].ud[0] = r[4].ud[0] & 0xffff;
        r[4].ud[0] = sx(r[4].uw[0] >> 16);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[11].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[11].ud[0] = sx(r[2].uw[0] >> 16);
        half(call, r[8].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] + r[11].uw[0]);
        half(call, r[8].uw[0] + 0x2) = static_cast<uint16_t>(r[7].uw[0]);
        r[11].ud[0] = sx(r[7].uw[0] >> 16);
        {
            const bool c = r[6].ud[0] != 0;
            r[8].ud[0] = sx(r[8].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x103bf0))
                    return;
                goto L103bf0;
            }
        }
        word(call, r[8].uw[0]) = r[11].uw[0];
        r[2].ud[0] = sx(word(call, r[12].uw[0]));
        goto L103c54;
    L103c4c:
        r[16].ud[0] = sx(r[12].uw[0] + 0x4);
        r[15].ud[0] = sx(r[13].uw[0] + 0x4);
    L103c54:
        r[10].ud[0] = sx(r[2].uw[0] >> 16);
        {
            const bool c = r[10].ud[0] == 0;
            r[8].ud[0] = r[13].ud[0] + 0;
            if (c)
                goto L103cc4;
        }
        r[9].ud[0] = r[14].ud[0] + 0;
        r[7].ud[0] = sx(word(call, r[8].uw[0]));
        r[11].ud[0] = 0 + 0;
        r[2].ud[0] = r[7].ud[0] + 0;
    L103c70:
        r[4].ud[0] = sx(word(call, r[9].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] >> 16);
        half(call, r[8].uw[0]) = static_cast<uint16_t>(r[7].uw[0]);
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[2].ud[0] = r[4].ud[0] & 0xffff;
        r[5].ud[0] = r[9].ud[0] < r[17].ud[0] ? 1 : 0;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[10].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] >> 16);
        r[4].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[4].uw[0], r[10].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[11].uw[0]);
        half(call, r[8].uw[0] + 0x2) = static_cast<uint16_t>(r[2].uw[0]);
        r[11].ud[0] = sx(r[2].uw[0] >> 16);
        r[8].ud[0] = sx(r[8].uw[0] + 0x4);
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        r[3].ud[0] = r[2].ud[0] & 0xffff;
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[7].ud[0] = sx(r[4].uw[0] + r[11].uw[0]);
        {
            const bool c = r[5].ud[0] != 0;
            r[11].ud[0] = sx(r[7].uw[0] >> 16);
            if (c)
            {
                if (call.checkpoint(32, 0x103c70))
                    return;
                goto L103c70;
            }
        }
        word(call, r[8].uw[0]) = r[7].uw[0];
    L103cc4:
        r[12].ud[0] = r[16].ud[0] + 0;
        r[2].ud[0] = r[12].ud[0] < r[18].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[13].ud[0] = r[15].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x103bd0))
                    return;
                goto L103bd0;
            }
        }
    L103cd4:
        r[8].ud[0] = sx(r[24].uw[0] + r[21].uw[0]);
    L103cd8:
        if (sd(r[20].ud[0]) <= 0)
        {
            word(call, r[25].uw[0] + 0x10) = r[20].uw[0];
            goto L103cf4;
        }
        r[8].ud[0] = sx(r[8].uw[0] - 0x4);
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[20].ud[0] = sx(r[20].uw[0] - 0x1);
            if (call.checkpoint(32, 0x103cd8))
                return;
            goto L103cd8;
        }
        word(call, r[25].uw[0] + 0x10) = r[20].uw[0];
    L103cf4:
        r[2].ud[0] = r[25].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[21].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x103af0, 0x103b54, 0x103b80, 0x103bf0, 0x103c70, 0x103bd0, 0x103cd8);

    // _pow5mult(): it calls _multadd, _i2b, _multiply, _Bfree.
    DC_ROUTINE(0x103d20, "_pow5mult", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103d6c: goto L103d6c;
        case 0x103d94: goto L103d94;
        case 0x103dc0: goto L103dc0;
        case 0x103de4: goto L103de4;
        case 0x103df4: goto L103df4;
        case 0x103da8: goto L103da8;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[17].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[3].ud[0] = r[17].ud[0] & 0x3;
        dword(call, call.sp()) = r[16].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            r[18].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L103d70;
        }
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x296968;
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[6].ud[0] = sx(word(call, r[3].uw[0]));
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103710, 0x103d6c)) // _multadd
            return;
    L103d6c:
        r[18].ud[0] = r[2].ud[0] + 0;
    L103d70:
        r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 2));
        {
            const bool c = r[17].ud[0] == 0;
            r[2].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L103e04;
        }
        r[16].ud[0] = sx(word(call, r[19].uw[0] + 0x48));
        {
            const bool c = r[16].ud[0] != 0;
            r[2].ud[0] = r[17].ud[0] & 0x1;
            if (c)
                goto L103dd0;
        }
        r[4].ud[0] = r[19].ud[0] + 0;
        r[5].ud[0] = 0x271;
        if (call.callGuest(8, 0x103ab8, 0x103d94)) // _i2b
            return;
    L103d94:
        r[16].ud[0] = r[2].ud[0] + 0;
        word(call, r[19].uw[0] + 0x48) = r[2].uw[0];
        word(call, r[16].uw[0]) = 0;
        goto L103dcc;
    L103da8:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = r[2].ud[0] + 0;
            goto L103dcc;
        }
        r[4].ud[0] = r[19].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x103af0, 0x103dc0)) // _multiply
            return;
    L103dc0:
        word(call, r[16].uw[0]) = r[2].uw[0];
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = r[2].ud[0] + 0;
    L103dcc:
        r[2].ud[0] = r[17].ud[0] & 0x1;
    L103dd0:
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L103df4;
        }
        r[4].ud[0] = r[19].ud[0] + 0;
        r[6].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x103af0, 0x103de4)) // _multiply
            return;
    L103de4:
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[19].ud[0] + 0;
        r[18].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x103df4)) // _Bfree
            return;
    L103df4:
        r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1));
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0]));
            if (call.checkpoint(32, 0x103da8))
                return;
            goto L103da8;
        }
        r[2].ud[0] = r[18].ud[0] + 0;
    L103e04:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x103d20, 0x103d6c, 0x103d94, 0x103dc0, 0x103de4, 0x103df4, 0x103da8);

    // _lshift(): it calls _Balloc, _Bfree.
    DC_ROUTINE(0x103e20, "_lshift", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x103e78: goto L103e78;
        case 0x103eac: goto L103eac;
        case 0x103ec0: goto L103ec0;
        case 0x103f00: goto L103f00;
        case 0x103f40: goto L103f40;
        case 0x103f6c: goto L103f6c;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x60) = r[22].ud[0];
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        r[22].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[20].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 5));
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[7].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[3].uw[0] + 0x1);
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            if (c)
                goto L103e9c;
        }
        r[19].ud[0] = r[6].ud[0] & 0x1f;
        r[18].ud[0] = sx(r[17].uw[0] + 0x14);
    L103e78:
        r[7].ud[0] = sx(r[7].uw[0] << 1);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x103e78))
                return;
            goto L103e78;
        }
        goto L103ea4;
    L103e9c:
        r[19].ud[0] = r[6].ud[0] & 0x1f;
        r[18].ud[0] = sx(r[17].uw[0] + 0x14);
    L103ea4:
        r[4].ud[0] = r[22].ud[0] + 0;
        if (call.callGuest(8, 0x103638, 0x103eac)) // _Balloc
            return;
    L103eac:
        r[21].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = sd(r[20].ud[0]) <= 0;
            r[6].ud[0] = sx(r[21].uw[0] + 0x14);
            if (c)
                goto L103edc;
        }
        r[7].ud[0] = r[20].ud[0] + 0;
    L103ec0:
        word(call, r[6].uw[0]) = 0;
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[6].ud[0] = sx(r[6].uw[0] + 0x4);
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x103ec0))
                return;
            goto L103ec0;
        }
    L103edc:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[4].ud[0] = r[18].ud[0] + 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        {
            const bool c = r[19].ud[0] == 0;
            r[7].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            if (c)
                goto L103f38;
        }
        r[2].ud[0] = 0x20;
        r[3].ud[0] = 0 + 0;
        r[5].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[8].ud[0] = sx(r[16].uw[0] + 0x1);
    L103f00:
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << (r[19].uw[0] & 31));
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        word(call, r[6].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x4);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = sx(r[4].uw[0] + 0x4);
        r[2].ud[0] = r[4].ud[0] < r[7].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(r[3].uw[0] >> (r[5].uw[0] & 31));
            if (c)
            {
                if (call.checkpoint(32, 0x103f00))
                    return;
                goto L103f00;
            }
        }
        if (r[3].ud[0] != 0) r[16].ud[0] = r[8].ud[0];
        word(call, r[6].uw[0]) = r[3].uw[0];
        r[5].ud[0] = sx(r[16].uw[0] - 0x1);
        goto L103f5c;
    L103f38:
        r[5].ud[0] = sx(r[16].uw[0] - 0x1);
    L103f40:
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = sx(r[4].uw[0] + 0x4);
        word(call, r[6].uw[0]) = r[2].uw[0];
        r[3].ud[0] = r[4].ud[0] < r[7].ud[0] ? 1 : 0;
        r[6].ud[0] = sx(r[6].uw[0] + 0x4);
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x103f40))
                return;
            goto L103f40;
        }
    L103f5c:
        word(call, r[21].uw[0] + 0x10) = r[5].uw[0];
        r[4].ud[0] = r[22].ud[0] + 0;
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1036e0, 0x103f6c)) // _Bfree
            return;
    L103f6c:
        r[2].ud[0] = r[21].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        r[22].ud[0] = dword(call, call.sp() + 0x60);
        r[21].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x103e20, 0x103e78, 0x103eac, 0x103ec0, 0x103f00, 0x103f40, 0x103f6c);

    // __mcmp(): a leaf (no calls).
    DC_ROUTINE(0x103f98, "__mcmp", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x103fb4: goto L103fb4;
        case 0x103fd8: goto L103fd8;
        default: break;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x10));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            if (c)
                goto L103fc4;
        }
        return;
    L103fb4:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L103fc4:
        r[7].ud[0] = sx(r[4].uw[0] + 0x14);
        r[2].ud[0] = sx(r[5].uw[0] + 0x14);
        r[6].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] - 0x4);
    L103fd8:
        r[3].ud[0] = sx(r[3].uw[0] - 0x4);
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[4].ud[0] = r[2].ud[0] < r[4].ud[0] ? 1 : 0;
            if (call.checkpoint(32, 0x103fb4))
                return;
            goto L103fb4;
        }
        r[2].ud[0] = r[7].ud[0] < r[6].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = sx(r[6].uw[0] - 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x103fd8))
                    return;
                goto L103fd8;
            }
        }
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x103f98, 0x103fb4, 0x103fd8);

    // __mdiff(): it calls __mcmp, _Balloc.
    DC_ROUTINE(0x104000, "__mdiff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104030: goto L104030;
        case 0x104044: goto L104044;
        case 0x10407c: goto L10407c;
        case 0x1040b0: goto L1040b0;
        case 0x104108: goto L104108;
        case 0x104150: goto L104150;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x103f98, 0x104030)) // __mcmp
            return;
    L104030:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[16].ud[0] != 0;
            r[4].ud[0] = r[19].ud[0] + 0;
            if (c)
                goto L104058;
        }
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x103638, 0x104044)) // _Balloc
            return;
    L104044:
        r[11].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = 1;
        word(call, r[11].uw[0] + 0x14) = 0;
        word(call, r[11].uw[0] + 0x10) = r[2].uw[0];
        goto L104170;
    L104058:
        {
            const bool c = sd(r[16].ud[0]) >= 0;
            r[16].ud[0] = 0 + 0;
            if (c)
                goto L104070;
        }
        r[11].ud[0] = r[17].ud[0] + 0;
        r[16].ud[0] = 1;
        r[17].ud[0] = r[18].ud[0] + 0;
        r[18].ud[0] = r[11].ud[0] + 0;
    L104070:
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[4].ud[0] = r[19].ud[0] + 0;
        if (call.callGuest(8, 0x103638, 0x10407c)) // _Balloc
            return;
    L10407c:
        r[11].ud[0] = r[2].ud[0] + 0;
        r[8].ud[0] = sx(r[17].uw[0] + 0x14);
        word(call, r[11].uw[0] + 0xc) = r[16].uw[0];
        r[9].ud[0] = sx(r[18].uw[0] + 0x14);
        r[7].ud[0] = sx(r[11].uw[0] + 0x14);
        r[10].ud[0] = 0 + 0;
        r[12].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
        r[3].ud[0] = sx(r[12].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[13].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
    L1040b0:
        r[5].ud[0] = sx(word(call, r[8].uw[0]));
        r[2].ud[0] = sx(word(call, r[9].uw[0]));
        r[8].ud[0] = sx(r[8].uw[0] + 0x4);
        r[3].ud[0] = r[5].ud[0] & 0xffff;
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[4].ud[0] = r[2].ud[0] & 0xffff;
        r[5].ud[0] = sx(r[5].uw[0] >> 16);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] >> 16);
        r[3].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
        r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 16));
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + r[10].uw[0]);
        r[2].ud[0] = r[9].ud[0] < r[6].ud[0] ? 1 : 0;
        half(call, r[7].uw[0] + 0x2) = static_cast<uint16_t>(r[5].uw[0]);
        r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x1040b0))
                    return;
                goto L1040b0;
            }
        }
        r[2].ud[0] = r[8].ud[0] < r[13].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[7].ud[0] = sx(r[7].uw[0] - 0x4);
            goto L104140;
        }
    L104108:
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        r[8].ud[0] = sx(r[8].uw[0] + 0x4);
        r[3].ud[0] = r[2].ud[0] & 0xffff;
        r[4].ud[0] = r[8].ud[0] < r[13].ud[0] ? 1 : 0;
        r[3].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] >> 16);
        r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 16));
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + r[10].uw[0]);
        half(call, r[7].uw[0] + 0x2) = static_cast<uint16_t>(r[5].uw[0]);
        r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        {
            const bool c = r[4].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x104108))
                    return;
                goto L104108;
            }
        }
        r[7].ud[0] = sx(r[7].uw[0] - 0x4);
    L104140:
        r[2].ud[0] = sx(word(call, r[7].uw[0]));
        if (r[2].ud[0] != 0)
        {
            word(call, r[11].uw[0] + 0x10) = r[12].uw[0];
            goto L104170;
        }
    L104150:
        r[7].ud[0] = sx(r[7].uw[0] - 0x4);
        r[12].ud[0] = sx(r[12].uw[0] - 0x1);
        r[2].ud[0] = sx(word(call, r[7].uw[0]));
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x104150))
                return;
            goto L104150;
        }
        word(call, r[11].uw[0] + 0x10) = r[12].uw[0];
    L104170:
        r[2].ud[0] = r[11].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x104000, 0x104030, 0x104044, 0x10407c, 0x1040b0, 0x104108, 0x104150);

    // _ulp(): a leaf (no calls).
    DC_ROUTINE(0x104190, "_ulp", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[2].ud[0] = 0x7ff00000;
        r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[3].ud[0] = 0xfffffffffcc00000ull;
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        {
            const bool c = sd(r[4].ud[0]) <= 0;
            r[29].ud[0] = sx(call.sp() + 0xfffffff0);
            if (c)
                goto L1041b4;
        }
        r[5].ud[0] = r[4].ud[0] << 32;
        goto L10421c;
    L1041b4:
        r[2].ud[0] = sx(0 - r[4].uw[0]);
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 20));
        r[3].ud[0] = sd(r[4].ud[0]) < 20 ? 1 : 0;
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0x80000;
            if (c)
                goto L1041d4;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> (r[4].uw[0] & 31)));
        r[5].ud[0] = r[2].ud[0] << 32;
        goto L10421c;
    L1041d4:
        r[3].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = r[3].ud[0] >> 32;
        r[4].ud[0] = sx(r[4].uw[0] - 0x14);
        r[2].ud[0] = sd(r[4].ud[0]) < 31 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = r[5].ud[0] & r[3].ud[0];
            if (c)
                goto L104200;
        }
        r[2].ud[0] = 0x1f;
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << (r[2].uw[0] & 31));
        goto L104204;
    L104200:
        r[2].ud[0] = 1;
    L104204:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = sx(0xffffffff);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[5].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[5].ud[0] = r[5].ud[0] | r[2].ud[0];
    L10421c:
        r[2].ud[0] = r[5].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }

    // _b2d(): it calls _hi0bits.
    DC_ROUTINE(0x104228, "_b2d", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104268: goto L104268;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[20].ud[0] = sx(r[4].uw[0] + 0x14);
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[18].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] - 0x4);
        r[19].ud[0] = sx(word(call, r[18].uw[0]));
        r[4].ud[0] = r[19].ud[0] + 0;
        if (call.callGuest(8, 0x103970, 0x104268)) // _hi0bits
            return;
    L104268:
        r[6].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = 0x20;
        r[3].ud[0] = sd(r[6].ud[0]) < 11 ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        {
            const bool c = r[3].ud[0] == 0;
            word(call, r[16].uw[0]) = r[2].uw[0];
            if (c)
                goto L1042e4;
        }
        r[2].ud[0] = 0xb;
        r[4].ud[0] = 0x3ff00000;
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        r[3].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = r[3].ud[0] >> 32;
        r[2].ud[0] = sx(r[19].uw[0] >> (r[2].uw[0] & 31));
        r[17].ud[0] = r[17].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[3].ud[0] = r[20].ud[0] < r[18].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[17].ud[0] = r[17].ud[0] | r[2].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            r[4].ud[0] = 0 + 0;
            if (c)
                goto L1042b8;
        }
        r[4].ud[0] = sx(word(call, r[18].uw[0] - 0x4));
    L1042b8:
        r[2].ud[0] = 0xb;
        r[3].ud[0] = sx(r[6].uw[0] + 0x15);
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        r[3].ud[0] = sx(r[19].uw[0] << (r[3].uw[0] & 31));
        r[2].ud[0] = sx(r[4].uw[0] >> (r[2].uw[0] & 31));
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(0xffffffff);
        r[4].ud[0] = r[4].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[17].ud[0] = r[17].ud[0] & r[4].ud[0];
        goto L10435c;
    L1042e4:
        r[2].ud[0] = r[20].ud[0] < r[18].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[7].ud[0] = 0 + 0;
            if (c)
                goto L1042f8;
        }
        r[18].ud[0] = sx(r[18].uw[0] - 0x4);
        r[7].ud[0] = sx(word(call, r[18].uw[0]));
    L1042f8:
        r[6].ud[0] = sx(r[6].uw[0] - 0xb);
        {
            const bool c = r[6].ud[0] == 0;
            r[2].ud[0] = sx(0 - r[6].uw[0]);
            if (c)
                goto L104368;
        }
        r[5].ud[0] = 0x3ff00000;
        r[2].ud[0] = sx(r[7].uw[0] >> (r[2].uw[0] & 31));
        r[3].ud[0] = sx(r[19].uw[0] << (r[6].uw[0] & 31));
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[17].ud[0] = r[17].ud[0] & r[4].ud[0];
        r[3].ud[0] = r[3].ud[0] << 32;
        r[2].ud[0] = r[20].ud[0] < r[18].ud[0] ? 1 : 0;
        r[17].ud[0] = r[17].ud[0] | r[3].ud[0];
        {
            const bool c = r[2].ud[0] == 0;
            r[19].ud[0] = 0 + 0;
            if (c)
                goto L10433c;
        }
        r[19].ud[0] = sx(word(call, r[18].uw[0] - 0x4));
    L10433c:
        r[2].ud[0] = sx(0 - r[6].uw[0]);
        r[3].ud[0] = sx(r[7].uw[0] << (r[6].uw[0] & 31));
        r[2].ud[0] = sx(r[19].uw[0] >> (r[2].uw[0] & 31));
        r[4].ud[0] = sx(0xffffffff);
        r[4].ud[0] = r[4].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[17].ud[0] = r[17].ud[0] & r[4].ud[0];
        r[3].ud[0] = r[3].ud[0] << 32;
    L10435c:
        r[3].ud[0] = r[3].ud[0] >> 32;
        r[17].ud[0] = r[17].ud[0] | r[3].ud[0];
        goto L104380;
    L104368:
        r[3].ud[0] = 0x3ff00000;
        r[3].ud[0] = r[19].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[7].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[17].ud[0] = r[3].ud[0] << 32;
        r[17].ud[0] = r[17].ud[0] | r[2].ud[0];
    L104380:
        r[2].ud[0] = r[17].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x104228, 0x104268);

    // _d2b(): it calls _Balloc, _lo0bits, _hi0bits.
    DC_ROUTINE(0x1043a8, "_d2b", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1043dc: goto L1043dc;
        case 0x104444: goto L104444;
        case 0x1044a8: goto L1044a8;
        case 0x1044f0: goto L1044f0;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[21].ud[0];
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        r[21].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        r[20].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x103638, 0x1043dc)) // _Balloc
            return;
    L1043dc:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 32);
        r[2].ud[0] = 0x7fff0000;
        r[3].ud[0] = 0xf0000;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[16].ud[0] = r[16].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[16].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[5].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[19].ud[0] = sx(r[17].uw[0] + 0x14);
        r[18].ud[0] = r[16].ud[0] >> 52;
        {
            const bool c = r[18].ud[0] == 0;
            word(call, call.sp() + 0x4) = r[5].uw[0];
            if (c)
                goto L10442c;
        }
        r[2].ud[0] = 0x100000;
        r[2].ud[0] = r[5].ud[0] | r[2].ud[0];
        word(call, call.sp() + 0x4) = r[2].uw[0];
    L10442c:
        r[2].ud[0] = r[16].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        {
            const bool c = r[2].ud[0] == 0;
            word(call, call.sp()) = r[2].uw[0];
            if (c)
                goto L10449c;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1039f8, 0x104444)) // _lo0bits
            return;
    L104444:
        r[5].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[5].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4));
            if (c)
                goto L104474;
        }
        r[4].ud[0] = sx(0 - r[5].uw[0]);
        r[3].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = sx(r[2].uw[0] << (r[4].uw[0] & 31));
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[17].uw[0] + 0x14) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] >> (r[5].uw[0] & 31));
        word(call, call.sp() + 0x4) = r[2].uw[0];
        goto L10447c;
    L104474:
        r[2].ud[0] = sx(word(call, call.sp()));
        word(call, r[17].uw[0] + 0x14) = r[2].uw[0];
    L10447c:
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[3].ud[0] = 1;
        r[4].ud[0] = 2;
        if (r[2].ud[0] != 0) r[3].ud[0] = r[4].ud[0];
        word(call, r[19].uw[0] + 0x4) = r[2].uw[0];
        r[16].ud[0] = r[3].ud[0] + 0;
        word(call, r[17].uw[0] + 0x10) = r[3].uw[0];
        goto L1044bc;
    L10449c:
        r[4].ud[0] = r[29].ud[0] | 0x4;
        r[16].ud[0] = 1;
        if (call.callGuest(8, 0x1039f8, 0x1044a8)) // _lo0bits
            return;
    L1044a8:
        r[4].ud[0] = sx(word(call, call.sp() + 0x4));
        r[3].ud[0] = 1;
        word(call, r[17].uw[0] + 0x10) = r[3].uw[0];
        r[5].ud[0] = sx(r[2].uw[0] + 0x20);
        word(call, r[17].uw[0] + 0x14) = r[4].uw[0];
    L1044bc:
        {
            const bool c = r[18].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] - 0x433);
            if (c)
                goto L1044d8;
        }
        r[3].ud[0] = 0x35;
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        word(call, r[20].uw[0]) = r[2].uw[0];
        goto L1044f8;
    L1044d8:
        r[3].ud[0] = sx(r[5].uw[0] - 0x432);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        word(call, r[20].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] - 0x4));
        if (call.callGuest(8, 0x103970, 0x1044f0)) // _hi0bits
            return;
    L1044f0:
        r[3].ud[0] = sx(r[16].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
    L1044f8:
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[2].ud[0] = r[17].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        r[21].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1043a8, 0x1043dc, 0x104444, 0x1044a8, 0x1044f0);

    // _ratio(): it calls _b2d, dpdiv.
    DC_ROUTINE(0x104528, "_ratio", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10454c: goto L10454c;
        case 0x10455c: goto L10455c;
        case 0x1045d0: goto L1045d0;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x104228, 0x10454c)) // _b2d
            return;
    L10454c:
        r[18].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x104228, 0x10455c)) // _b2d
            return;
    L10455c:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
        r[6].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[2].ud[0] = sx(word(call, call.sp()));
        r[5].ud[0] = sx(word(call, call.sp() + 0x4));
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[2].ud[0] = sx(r[2].uw[0] << 20);
            if (c)
                goto L1045a8;
        }
        r[3].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 32);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[18].ud[0] = r[18].ud[0] & r[4].ud[0];
        r[18].ud[0] = r[18].ud[0] | r[3].ud[0];
        goto L1045c4;
    L1045a8:
        r[3].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[6].ud[0] = r[6].ud[0] & r[4].ud[0];
        r[6].ud[0] = r[6].ud[0] | r[3].ud[0];
    L1045c4:
        r[4].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x110120, 0x1045d0)) // dpdiv
            return;
    L1045d0:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x104528, 0x10454c, 0x10455c, 0x1045d0);

    // _mprec_log10(): it calls dpmul.
    DC_ROUTINE(0x1045e8, "_mprec_log10", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104638: goto L104638;
        case 0x104628: goto L104628;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[4].ud[0] = 0xffc0;
        r[4].ud[0] = r[4].ud[0] << 46;
        r[2].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            dword(call, call.sp() + 0x10) = r[31].ud[0];
            if (c)
                goto L104620;
        }
        r[2].ud[0] = 0x290000;
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = 0x296978;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = dword(call, r[3].uw[0]);
        goto L104644;
    L104620:
        {
            const bool c = sd(r[16].ud[0]) <= 0;
            r[2].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L104644;
        }
    L104628:
        r[5].ud[0] = 0x8048;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        if (call.callGuest(8, 0x10fe78, 0x104638)) // dpmul
            return;
    L104638:
        {
            const bool c = sd(r[16].ud[0]) > 0;
            r[4].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x104628))
                    return;
                goto L104628;
            }
        }
        r[2].ud[0] = r[4].ud[0] + 0;
    L104644:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1045e8, 0x104638, 0x104628);

    // _read_r(): it calls read.
    DC_ROUTINE(0x104728, "_read_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104754: goto L104754;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[4].ud[0] = r[5].ud[0] + 0;
        r[17].ud[0] = 0x1db0000;
        r[5].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        word(call, 0x1dabc94) = 0;
        r[6].ud[0] = r[7].ud[0] + 0;
        if (call.callGuest(8, 0x1148c0, 0x104754)) // read
            return;
    L104754:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x20);
            if (c)
                goto L104774;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x436c));
        if (r[2].ud[0] != 0)
        {
            word(call, r[16].uw[0]) = r[2].uw[0];
            goto L104774;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L104774:
        r[2].ud[0] = r[3].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x104728, 0x104754);

    // copysign(): a leaf (no calls).
    DC_ROUTINE(0x104788, "copysign", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[6].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = 0x7fff0000;
        r[4].ud[0] = 0xffffffff80000000ull;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[5].ud[0] = r[5].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[6].ud[0] = r[6].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[4].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[4].ud[0] + 0;
        return;
    }

    // isinf(): a leaf (no calls).
    DC_ROUTINE(0x1047d0, "isinf", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = r[4].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[3].ud[0] = 0x7fff0000;
        r[5].ud[0] = sx(0 - r[2].uw[0]);
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] >> 31);
        r[5].ud[0] = 0x7ff00000;
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
        r[2].ud[0] = 1;
        r[3].ud[0] = sx(0 - r[4].uw[0]);
        r[4].ud[0] = r[4].ud[0] | r[3].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] >> 31);
        r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        return;
    }

    // isnan(): a leaf (no calls).
    DC_ROUTINE(0x104818, "isnan", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = r[4].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[3].ud[0] = 0x7fff0000;
        r[5].ud[0] = sx(0 - r[2].uw[0]);
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] >> 31);
        r[3].ud[0] = 0x7ff00000;
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] >> 31);
        return;
    }

    // scalbn(): it calls dpmul, dpadd, copysign.
    DC_ROUTINE(0x104850, "scalbn", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1048b0: goto L1048b0;
        case 0x1048f4: goto L1048f4;
        case 0x104918: goto L104918;
        case 0x104988: goto L104988;
        case 0x1049a8: goto L1049a8;
        case 0x1049f0: goto L1049f0;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[2].ud[0] = r[4].ud[0] + 0;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[5].ud[0] = r[2].ud[0] << 32;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[17].ud[0] = 0x7ff00000;
        r[2].ud[0] = r[6].ud[0] & r[17].ud[0];
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 20));
        {
            const bool c = r[3].ud[0] != 0;
            r[2].ud[0] = 0x7ff;
            if (c)
                goto L1048e4;
        }
        r[2].ud[0] = 0x7fff0000;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[5].ud[0] | r[2].ud[0];
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L1049f0;
        }
        r[5].ud[0] = 0x86a0;
        r[5].ud[0] = r[5].ud[0] << 47;
        if (call.callGuest(8, 0x10fe78, 0x1048b0)) // dpmul
            return;
    L1048b0:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[3].ud[0] = r[6].ud[0] & r[17].ud[0];
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 20));
        r[2].ud[0] = r[2].ud[0] | 0x3cb0;
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(r[3].uw[0] - 0x36);
            if (c)
                goto L1048e0;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x296ab8);
        goto L1049e8;
    L1048e0:
        r[2].ud[0] = 0x7ff;
    L1048e4:
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            if (c)
                goto L1048fc;
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x1048f4)) // dpadd
            return;
    L1048f4:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto L1049f4;
    L1048fc:
        r[2].ud[0] = sd(r[3].ud[0]) < 2047 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L104924;
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        r[16].ud[0] = dword(call, 0x296ac0);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x104788, 0x104918)) // copysign
            return;
    L104918:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        goto L1049e8;
    L104924:
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[5].ud[0] = sx(r[3].uw[0] << 20);
            if (c)
                goto L104960;
        }
        r[2].ud[0] = 0xffffffff800f0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[3].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[4].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[4].ud[0] + 0;
        goto L1049f0;
    L104960:
        r[2].ud[0] = sd(r[3].ud[0]) < -53 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0xc350;
            if (c)
                goto L1049b4;
        }
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L104994;
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        r[16].ud[0] = dword(call, 0x296ac0);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x104788, 0x104988)) // copysign
            return;
    L104988:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        goto L1049e8;
    L104994:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = r[4].ud[0] + 0;
        r[16].ud[0] = dword(call, 0x296ab8);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x104788, 0x1049a8)) // copysign
            return;
    L1049a8:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        goto L1049e8;
    L1049b4:
        r[3].ud[0] = sx(r[3].uw[0] + 0x36);
        r[2].ud[0] = 0xffffffff800f0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[5].ud[0] = sx(r[3].uw[0] << 20);
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[3].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = r[3].ud[0] >> 32;
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[5].ud[0] = 0xf240;
        r[5].ud[0] = r[5].ud[0] << 46;
    L1049e8:
        if (call.callGuest(8, 0x10fe78, 0x1049f0)) // dpmul
            return;
    L1049f0:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L1049f4:
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x104850, 0x1048b0, 0x1048f4, 0x104918, 0x104988, 0x1049a8, 0x1049f0);

    // _sbrk_r(): it calls sbrk.
    DC_ROUTINE(0x104a08, "_sbrk_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104a2c: goto L104a2c;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = 0x1db0000;
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = r[5].ud[0] + 0;
        word(call, 0x1dabc94) = 0;
        if (call.callGuest(8, 0x114978, 0x104a2c)) // sbrk
            return;
    L104a2c:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x20);
            if (c)
                goto L104a50;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x436c));
        if (r[2].ud[0] != 0)
        {
            word(call, r[16].uw[0]) = r[2].uw[0];
            goto L104a50;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L104a50:
        r[2].ud[0] = r[3].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x104a08, 0x104a2c);

    // copysignf(): a leaf (no calls).
    DC_ROUTINE(0x104a68, "copysignf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[5].ud[0] = sx(f[12]);
        r[4].ud[0] = sx(f[13]);
        r[3].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = 0x7fff0000;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[4].ud[0] = 0xffffffff80000000ull;
        r[5].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
        r[5].ud[0] = r[5].ud[0] | r[3].ud[0];
        f[0] = r[5].uw[0];
        return;
    }

    // isnanf(): a leaf (no calls).
    DC_ROUTINE(0x104a98, "isnanf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = sx(f[12]);
        r[2].ud[0] = r[3].ud[0] + 0;
        r[4].ud[0] = 0x7fff0000;
        r[4].ud[0] = r[4].ud[0] | 0xffff;
        r[3].ud[0] = 0x7f800000;
        r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] >> 31);
        return;
    }

    // scalbnf(): it calls copysignf.
    DC_ROUTINE(0x104ac0, "scalbnf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104bdc: goto L104bdc;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(f[12]);
        dword(call, call.sp()) = r[31].ud[0];
        r[6].ud[0] = r[5].ud[0] + 0;
        r[7].ud[0] = 0x7f800000;
        r[2].ud[0] = r[6].ud[0] & r[7].ud[0];
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 23));
        {
            const bool c = r[3].ud[0] != 0;
            word(call, call.sp() + 0x10) = f[20];
            if (c)
                goto L104b50;
        }
        r[2].ud[0] = 0x7fff0000;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            r[31].ud[0] = dword(call, call.sp());
            if (c)
                goto L104b08;
        }
        f[0] = r[5].uw[0];
        f[20] = word(call, call.sp() + 0x10);
        goto L104c18;
    L104b08:
        r[1].ud[0] = 0x4c000000;
        f[0] = r[1].uw[0];
        f[1] = r[5].uw[0];
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[5].ud[0] = sx(f[1]);
        r[6].ud[0] = r[5].ud[0] + 0;
        r[3].ud[0] = r[5].ud[0] & r[7].ud[0];
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 23));
        r[2].ud[0] = r[2].ud[0] | 0x3cb0;
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(r[3].uw[0] - 0x19);
            if (c)
                goto L104b50;
        }
        r[1].ud[0] = 0xda20000;
        r[1].ud[0] = r[1].ud[0] | 0x4260;
        f[0] = r[1].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        goto L104c10;
    L104b50:
        r[2].ud[0] = 0xff;
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            if (c)
                goto L104b68;
        }
        f[2] = r[5].uw[0];
        f[0] = bozo::fadd(call.ctx, f[2], f[2]);
        goto L104c10;
    L104b68:
        r[2].ud[0] = sd(r[3].ud[0]) < 255 ? 1 : 0;
        if (r[2].ud[0] == 0)
            goto L104bc4;
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[31].ud[0] = dword(call, call.sp());
            if (c)
                goto L104ba0;
        }
        r[2].ud[0] = 0xffffffff807f0000ull;
        r[3].ud[0] = sx(r[3].uw[0] << 23);
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[5].ud[0] = r[2].ud[0] | r[3].ud[0];
        f[0] = r[5].uw[0];
        f[20] = word(call, call.sp() + 0x10);
        goto L104c18;
    L104ba0:
        r[2].ud[0] = sd(r[3].ud[0]) < -24 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0xc350;
            if (c)
                goto L104be4;
        }
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        r[1].ud[0] = 0xda20000;
        r[1].ud[0] = r[1].ud[0] | 0x4260;
        f[20] = r[1].uw[0];
        if (r[2].ud[0] == 0)
            goto L104bd0;
    L104bc4:
        r[1].ud[0] = 0x71490000;
        r[1].ud[0] = r[1].ud[0] | 0xf2ca;
        f[20] = r[1].uw[0];
    L104bd0:
        f[13] = r[5].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x104a68, 0x104bdc)) // copysignf
            return;
    L104bdc:
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        goto L104c10;
    L104be4:
        r[3].ud[0] = sx(r[3].uw[0] + 0x19);
        r[2].ud[0] = 0xffffffff807f0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[3].ud[0] = sx(r[3].uw[0] << 23);
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[5].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[1].ud[0] = 0x33000000;
        f[0] = r[1].uw[0];
        f[1] = r[5].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
    L104c10:
        r[31].ud[0] = dword(call, call.sp());
        f[20] = word(call, call.sp() + 0x10);
    L104c18:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x104ac0, 0x104bdc);

    // _init_signal_r(): it calls _malloc_r.
    DC_ROUTINE(0x104c20, "_init_signal_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104c44: goto L104c44;
        case 0x104c60: goto L104c60;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1d4));
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L104c80;
        }
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x102a80, 0x104c44)) // _malloc_r
            return;
    L104c44:
        {
            const bool c = r[2].ud[0] != 0;
            word(call, r[16].uw[0] + 0x1d4) = r[2].uw[0];
            if (c)
                goto L104c54;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L104c80;
    L104c54:
        r[2].ud[0] = sx(r[2].uw[0] + 0x7c);
        r[3].ud[0] = 0x1f;
    L104c60:
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
        if (sd(r[3].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x104c60))
                return;
            goto L104c60;
        }
        r[2].ud[0] = 0 + 0;
    L104c80:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x104c20, 0x104c44, 0x104c60);

    // _signal_r(): it calls _init_signal_r.
    DC_ROUTINE(0x104c90, "_signal_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104ce0: goto L104ce0;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[2].ud[0] = r[17].ud[0] < 0x20 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[16].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L104ccc;
        }
        r[3].ud[0] = 0x16;
        r[2].ud[0] = 0xffffffffffff0000ull;
        word(call, r[16].uw[0]) = r[3].uw[0];
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L104d04;
    L104ccc:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1d4));
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            if (c)
                goto L104cf8;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x104c20, 0x104ce0)) // _init_signal_r
            return;
    L104ce0:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1d4));
            goto L104cf4;
        }
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L104d04;
    L104cf4:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
    L104cf8:
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        word(call, r[3].uw[0]) = r[18].uw[0];
    L104d04:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x104c90, 0x104ce0);

    // raise(): it calls _raise_r.
    DC_ROUTINE(0x104ec8, "raise", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x104ee4: goto L104ee4;
        default: break;
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x104d20, 0x104ee4)) // _raise_r
            return;
    L104ee4:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x104ec8, 0x104ee4);

    // signal(): it calls _signal_r.
    DC_ROUTINE(0x104ef0, "signal", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x104f10: goto L104f10;
        default: break;
        }
        r[2].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[6].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x104c90, 0x104f10)) // _signal_r
            return;
    L104f10:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x104ef0, 0x104f10);

    // _init_signal(): it calls _init_signal_r.
    DC_ROUTINE(0x104f20, "_init_signal", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x104f38: goto L104f38;
        default: break;
        }
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x104c20, 0x104f38)) // _init_signal_r
            return;
    L104f38:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x104f20, 0x104f38);

    // __sigtramp(): it calls __sigtramp_r.
    DC_ROUTINE(0x104f48, "__sigtramp", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x104f64: goto L104f64;
        default: break;
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x104e10, 0x104f64)) // __sigtramp_r
            return;
    L104f64:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x104f48, 0x104f64);

    // _kill_r(): it calls kill.
    DC_ROUTINE(0x104f70, "_kill_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104f98: goto L104f98;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[4].ud[0] = r[5].ud[0] + 0;
        r[17].ud[0] = 0x1db0000;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = r[6].ud[0] + 0;
        word(call, 0x1dabc94) = 0;
        if (call.callGuest(8, 0x114a48, 0x104f98)) // kill
            return;
    L104f98:
        r[3].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x20);
            if (c)
                goto L104fb8;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x436c));
        if (r[2].ud[0] != 0)
        {
            word(call, r[16].uw[0]) = r[2].uw[0];
            goto L104fb8;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L104fb8:
        r[2].ud[0] = r[3].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x104f70, 0x104f98);

    // _getpid_r(): it calls getpid.
    DC_ROUTINE(0x104fd0, "_getpid_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x104fe0: goto L104fe0;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x114a40, 0x104fe0)) // getpid
            return;
    L104fe0:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x104fd0, 0x104fe0);

    // _sprintf_r(): it calls vfprintf.
    DC_ROUTINE(0x104ff0, "_sprintf_r", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x105044: goto L105044;
        default: break;
        }
        call.open(0xe0, saves);
        r[12].ud[0] = r[5].ud[0] + 0;
        r[2].ud[0] = 0x7fff0000;
        word(call, call.sp() + 0x54) = r[4].uw[0];
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[5].ud[0] = r[6].ud[0] + 0;
        r[3].ud[0] = 0x208;
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        dword(call, call.sp() + 0xb8) = r[7].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0xc0) = r[8].ud[0];
        r[6].ud[0] = sx(call.sp() + 0xb8);
        dword(call, call.sp() + 0xc8) = r[9].ud[0];
        dword(call, call.sp() + 0xd0) = r[10].ud[0];
        dword(call, call.sp() + 0xd8) = r[11].ud[0];
        half(call, call.sp() + 0xc) = static_cast<uint16_t>(r[3].uw[0]);
        word(call, call.sp() + 0x10) = r[12].uw[0];
        word(call, call.sp() + 0x14) = r[2].uw[0];
        word(call, call.sp()) = r[12].uw[0];
        word(call, call.sp() + 0x8) = r[2].uw[0];
        if (call.callGuest(8, 0x107c08, 0x105044)) // vfprintf
            return;
    L105044:
        r[3].ud[0] = sx(word(call, call.sp()));
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x105058);
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x104ff0, 0x105044);

    // __sread(): it calls _read_r.
    DC_ROUTINE(0x1050c8, "__sread", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1050f0: goto L1050f0;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[7].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[6].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        if (call.callGuest(8, 0x104728, 0x1050f0)) // _read_r
            return;
    L1050f0:
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        if (sd(r[3].ud[0]) < 0)
        {
            r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
            goto L105110;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x50));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[16].uw[0] + 0x50) = r[2].uw[0];
        goto L105118;
    L105110:
        r[2].ud[0] = r[2].ud[0] & 0xefff;
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
    L105118:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[2].ud[0] = r[3].ud[0] + 0;
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1050c8, 0x1050f0);

    // __swrite(): it calls _lseek_r, _write_r.
    DC_ROUTINE(0x105130, "__swrite", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x105170: goto L105170;
        case 0x105190: goto L105190;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
        r[2].ud[0] = r[2].ud[0] & 0x100;
        {
            const bool c = r[2].ud[0] == 0;
            r[17].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L105170;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        r[6].ud[0] = 0 + 0;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        r[7].ud[0] = 2;
        if (call.callGuest(8, 0x102640, 0x105170)) // _lseek_r
            return;
    L105170:
        r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
        r[6].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        r[7].ud[0] = r[18].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] & 0xefff;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x109428, 0x105190)) // _write_r
            return;
    L105190:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x105130, 0x105170, 0x105190);

    // __sseek(): it calls _lseek_r.
    DC_ROUTINE(0x1051b0, "__sseek", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1051d8: goto L1051d8;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[7].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[6].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        if (call.callGuest(8, 0x102640, 0x1051d8)) // _lseek_r
            return;
    L1051d8:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            r[2].ud[0] = half(call, r[16].uw[0] + 0xc);
            if (c)
                goto L1051f0;
        }
        r[2].ud[0] = r[2].ud[0] & 0xefff;
        goto L105200;
    L1051f0:
        r[3].ud[0] = r[4].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        word(call, r[16].uw[0] + 0x50) = r[3].uw[0];
        r[2].ud[0] = r[2].ud[0] | 0x1000;
    L105200:
        half(call, r[16].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[2].ud[0] = r[4].ud[0] + 0;
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1051b0, 0x1051d8);

    // __sclose(): it calls _close_r.
    DC_ROUTINE(0x105218, "__sclose", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10522c: goto L10522c;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xe)));
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x54));
        if (call.callGuest(8, 0x100320, 0x10522c)) // _close_r
            return;
    L10522c:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x105218, 0x10522c);

    // strtod(): it calls _strtod_r.
    DC_ROUTINE(0x106a30, "strtod", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x106a50: goto L106a50;
        default: break;
        }
        r[2].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[6].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x105b30, 0x106a50)) // _strtod_r
            return;
    L106a50:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x106a30, 0x106a50);

    // strtodf(): it calls strtod, dptofp.
    DC_ROUTINE(0x106a60, "strtodf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x106a70: goto L106a70;
        case 0x106a78: goto L106a78;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x106a30, 0x106a70)) // strtod
            return;
    L106a70:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x110648, 0x106a78)) // dptofp
            return;
    L106a78:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x106a60, 0x106a70, 0x106a78);

    // strtok(): it calls strtok_r.
    DC_ROUTINE(0x106a88, "strtok", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x106aa0: goto L106aa0;
        default: break;
        }
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[6].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x5c);
        if (call.callGuest(8, 0x106ab0, 0x106aa0)) // strtok_r
            return;
    L106aa0:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x106a88, 0x106aa0);

    // strtok_r(): a leaf (no calls).
    DC_ROUTINE(0x106ab0, "strtok_r", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x106acc: goto L106acc;
        case 0x106ae0: goto L106ae0;
        case 0x106b20: goto L106b20;
        case 0x106b10: goto L106b10;
        default: break;
        }
        {
            const bool c = r[4].ud[0] != 0;
            r[7].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L106acc;
        }
        r[4].ud[0] = sx(word(call, r[6].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
            goto L106ad0;
        }
        r[2].ud[0] = 0 + 0;
        return;
    L106acc:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
    L106ad0:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        {
            const bool c = r[3].ud[0] == 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            if (c)
                goto L106af4;
        }
    L106ae0:
        if (r[8].ud[0] == r[3].ud[0])
        {
            r[7].ud[0] = r[5].ud[0] + 0;
            if (call.checkpoint(32, 0x106acc))
                return;
            goto L106acc;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
        {
            const bool c = r[3].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x106ae0))
                    return;
                goto L106ae0;
            }
        }
    L106af4:
        {
            const bool c = r[8].ud[0] != 0;
            r[2].ud[0] = sx(r[4].uw[0] - 0x1);
            if (c)
                goto L106b08;
        }
        word(call, r[6].uw[0]) = 0;
        r[2].ud[0] = 0 + 0;
        return;
    L106b08:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
    L106b10:
        r[7].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
    L106b20:
        {
            const bool c = r[3].ud[0] != r[8].ud[0];
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            if (c)
                goto L106b3c;
        }
        if (r[3].ud[0] != 0)
        {
            byte(call, r[4].uw[0] - 0x1) = static_cast<uint8_t>(0);
            goto L106b34;
        }
        r[4].ud[0] = 0 + 0;
    L106b34:
        word(call, r[6].uw[0]) = r[4].uw[0];
        return;
    L106b3c:
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
            if (call.checkpoint(32, 0x106b20))
                return;
            goto L106b20;
        }
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (call.checkpoint(32, 0x106b10))
            return;
        goto L106b10;
    }
    DC_RESUMES(0x106ab0, 0x106acc, 0x106ae0, 0x106b20, 0x106b10);

    // strtol(): it calls _strtol_r.
    DC_ROUTINE(0x106d88, "strtol", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x106db0: goto L106db0;
        default: break;
        }
        r[8].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = r[5].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[7].ud[0] = r[6].ud[0] + 0;
        r[4].ud[0] = sx(word(call, 0x24fdec));
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = r[8].ud[0] + 0;
        r[6].ud[0] = r[3].ud[0] + 0;
        if (call.callGuest(8, 0x106b50, 0x106db0)) // _strtol_r
            return;
    L106db0:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x106d88, 0x106db0);

    // __sprint(): it calls __sfvwrite.
    DC_ROUTINE(0x106dc0, "__sprint", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x106dec: goto L106dec;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L106de4;
        }
        word(call, r[16].uw[0] + 0x4) = 0;
        goto L106df4;
    L106de4:
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1020e0, 0x106dec)) // __sfvwrite
            return;
    L106dec:
        word(call, r[16].uw[0] + 0x4) = 0;
        word(call, r[16].uw[0] + 0x8) = 0;
    L106df4:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x106dc0, 0x106dec);

    // __sbprintf(): it calls vfiprintf, fflush.
    DC_ROUTINE(0x106e08, "__sbprintf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x106e6c: goto L106e6c;
        case 0x106e80: goto L106e80;
        default: break;
        }
        call.open(0x490, saves);
        r[10].ud[0] = 0x400;
        dword(call, call.sp() + 0x470) = r[17].ud[0];
        r[11].ud[0] = sx(call.sp() + 0x60);
        dword(call, call.sp() + 0x460) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x480) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        r[2].ud[0] = half(call, r[17].uw[0] + 0xc);
        r[8].ud[0] = sx(word(call, r[17].uw[0] + 0x54));
        r[9].ud[0] = half(call, r[17].uw[0] + 0xe);
        r[2].ud[0] = r[2].ud[0] & 0xfffd;
        r[7].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
        word(call, call.sp() + 0x54) = r[8].uw[0];
        half(call, call.sp() + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        half(call, call.sp() + 0xe) = static_cast<uint16_t>(r[9].uw[0]);
        word(call, call.sp() + 0x1c) = r[7].uw[0];
        word(call, call.sp() + 0x24) = r[3].uw[0];
        word(call, call.sp() + 0x10) = r[11].uw[0];
        word(call, call.sp() + 0x14) = r[10].uw[0];
        word(call, call.sp()) = r[11].uw[0];
        word(call, call.sp() + 0x8) = r[10].uw[0];
        word(call, call.sp() + 0x18) = 0;
        if (call.callGuest(8, 0x106ec0, 0x106e6c)) // vfiprintf
            return;
    L106e6c:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = sd(r[16].ud[0]) < 0;
            r[2].ud[0] = half(call, call.sp() + 0xc);
            if (c)
                goto L106e8c;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x101820, 0x106e80)) // fflush
            return;
    L106e80:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != 0) r[16].ud[0] = r[3].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0xc);
    L106e8c:
        r[2].ud[0] = r[2].ud[0] & 0x40;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L106ea8;
        }
        r[2].ud[0] = half(call, r[17].uw[0] + 0xc);
        r[2].ud[0] = r[2].ud[0] | 0x40;
        half(call, r[17].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = r[16].ud[0] + 0;
    L106ea8:
        r[31].ud[0] = dword(call, call.sp() + 0x480);
        r[17].ud[0] = dword(call, call.sp() + 0x470);
        r[16].ud[0] = dword(call, call.sp() + 0x460);
        goto out;
    out:
        call.close(0x490, saves);
    }
    DC_RESUMES(0x106e08, 0x106e6c, 0x106e80);

    // vfiprintf(): it calls __sinit, _vfiprintf_r.
    DC_ROUTINE(0x106ec0, "vfiprintf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x106f0c: goto L106f0c;
        case 0x106f20: goto L106f20;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
        {
            const bool c = r[3].ud[0] != 0;
            r[17].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L106ef8;
        }
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, 0x24fdec));
        word(call, r[16].uw[0] + 0x54) = r[3].uw[0];
    L106ef8:
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x38));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
            goto L106f10;
        }
        r[4].ud[0] = r[3].ud[0] + 0;
        if (call.callGuest(8, 0x101af0, 0x106f0c)) // __sinit
            return;
    L106f0c:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x54));
    L106f10:
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = r[17].ud[0] + 0;
        r[7].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x106f38, 0x106f20)) // _vfiprintf_r
            return;
    L106f20:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x106ec0, 0x106f0c, 0x106f20);

    // __sprint(): it calls __sfvwrite.
    DC_ROUTINE(0x107b08, "__sprint", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x107b34: goto L107b34;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L107b2c;
        }
        word(call, r[16].uw[0] + 0x4) = 0;
        goto L107b3c;
    L107b2c:
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1020e0, 0x107b34)) // __sfvwrite
            return;
    L107b34:
        word(call, r[16].uw[0] + 0x4) = 0;
        word(call, r[16].uw[0] + 0x8) = 0;
    L107b3c:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x107b08, 0x107b34);

    // __sbprintf(): it calls vfprintf, fflush.
    DC_ROUTINE(0x107b50, "__sbprintf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x107bb4: goto L107bb4;
        case 0x107bc8: goto L107bc8;
        default: break;
        }
        call.open(0x490, saves);
        r[10].ud[0] = 0x400;
        dword(call, call.sp() + 0x470) = r[17].ud[0];
        r[11].ud[0] = sx(call.sp() + 0x60);
        dword(call, call.sp() + 0x460) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x480) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        r[2].ud[0] = half(call, r[17].uw[0] + 0xc);
        r[8].ud[0] = sx(word(call, r[17].uw[0] + 0x54));
        r[9].ud[0] = half(call, r[17].uw[0] + 0xe);
        r[2].ud[0] = r[2].ud[0] & 0xfffd;
        r[7].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
        word(call, call.sp() + 0x54) = r[8].uw[0];
        half(call, call.sp() + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        half(call, call.sp() + 0xe) = static_cast<uint16_t>(r[9].uw[0]);
        word(call, call.sp() + 0x1c) = r[7].uw[0];
        word(call, call.sp() + 0x24) = r[3].uw[0];
        word(call, call.sp() + 0x10) = r[11].uw[0];
        word(call, call.sp() + 0x14) = r[10].uw[0];
        word(call, call.sp()) = r[11].uw[0];
        word(call, call.sp() + 0x8) = r[10].uw[0];
        word(call, call.sp() + 0x18) = 0;
        if (call.callGuest(8, 0x107c08, 0x107bb4)) // vfprintf
            return;
    L107bb4:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = sd(r[16].ud[0]) < 0;
            r[2].ud[0] = half(call, call.sp() + 0xc);
            if (c)
                goto L107bd4;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x101820, 0x107bc8)) // fflush
            return;
    L107bc8:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != 0) r[16].ud[0] = r[3].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0xc);
    L107bd4:
        r[2].ud[0] = r[2].ud[0] & 0x40;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L107bf0;
        }
        r[2].ud[0] = half(call, r[17].uw[0] + 0xc);
        r[2].ud[0] = r[2].ud[0] | 0x40;
        half(call, r[17].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = r[16].ud[0] + 0;
    L107bf0:
        r[31].ud[0] = dword(call, call.sp() + 0x480);
        r[17].ud[0] = dword(call, call.sp() + 0x470);
        r[16].ud[0] = dword(call, call.sp() + 0x460);
        goto out;
    out:
        call.close(0x490, saves);
    }
    DC_RESUMES(0x107b50, 0x107bb4, 0x107bc8);

    // new_eh_context(): it calls malloc, __terminate, memset.
    DC_ROUTINE(0x10d5f0, "new_eh_context", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10d604: goto L10d604;
        case 0x10d618: goto L10d618;
        case 0x10d628: goto L10d628;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = 0x18;
        if (call.callGuest(8, 0x1027f0, 0x10d604)) // malloc
            return;
    L10d604:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[16].ud[0] != 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L10d61c;
        }
        if (call.callGuest(8, 0x10d590, 0x10d618)) // __terminate
            return;
    L10d618:
        r[4].ud[0] = r[16].ud[0] + 0;
    L10d61c:
        r[5].ud[0] = 0 + 0;
        r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x10d628)) // memset
            return;
    L10d628:
        r[3].ud[0] = sx(r[16].uw[0] + 0x10);
        r[2].ud[0] = r[16].ud[0] + 0;
        word(call, r[16].uw[0] + 0x4) = r[3].uw[0];
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x10d5f0, 0x10d604, 0x10d618, 0x10d628);

    // __get_eh_context(): a leaf (no calls).
    DC_ROUTINE(0x10d648, "__get_eh_context", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10d660: goto L10d660;
        default: break;
        }
        r[3].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[2].ud[0] = sx(word(call, 0x250384));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, r[2].uw[0], 0x10d660))
            return;
    L10d660:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x10d648, 0x10d660);

    // __get_eh_info(): a leaf (no calls).
    DC_ROUTINE(0x10d670, "__get_eh_info", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10d688: goto L10d688;
        default: break;
        }
        r[3].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[2].ud[0] = sx(word(call, 0x250384));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, r[2].uw[0], 0x10d688))
            return;
    L10d688:
        r[31].ud[0] = dword(call, call.sp());
        r[2].ud[0] = sx(r[2].uw[0] + 0x8);
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x10d670, 0x10d688);

    // eh_context_static(): it calls memset.
    DC_ROUTINE(0x10d6c0, "eh_context_static", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10d6fc: goto L10d6fc;
        default: break;
        }
        r[3].ud[0] = 0x2a0000;
        r[29].ud[0] = sx(call.sp() + 0xffffffd0);
        r[2].ud[0] = sx(word(call, 0x2a4f58));
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        {
            const bool c = r[2].ud[0] != 0;
            dword(call, call.sp()) = r[16].ud[0];
            if (c)
                goto L10d70c;
        }
        r[17].ud[0] = 0x2a0000;
        r[2].ud[0] = 1;
        r[16].ud[0] = 0x2a4f48;
        word(call, 0x2a4f58) = r[2].uw[0];
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x103568, 0x10d6fc)) // memset
            return;
    L10d6fc:
        r[3].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x2a4f60;
        word(call, r[16].uw[0] + 0x4) = r[3].uw[0];
        goto L10d710;
    L10d70c:
        r[17].ud[0] = 0x2a0000;
    L10d710:
        r[2].ud[0] = sx(r[17].uw[0] + 0x4f48);
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x30);
        return;
    }
    DC_RESUMES(0x10d6c0, 0x10d6fc);

    // __get_dynamic_handler_chain(): a leaf (no calls).
    DC_ROUTINE(0x10d728, "__get_dynamic_handler_chain", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10d740: goto L10d740;
        default: break;
        }
        r[3].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[2].ud[0] = sx(word(call, 0x250384));
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, r[2].uw[0], 0x10d740))
            return;
    L10d740:
        r[31].ud[0] = dword(call, call.sp());
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x10d728, 0x10d740);

    // __get_eh_table_version(): a leaf (no calls).
    DC_ROUTINE(0x10da28, "__get_eh_table_version", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x6)));
        return;
    }

    // __get_eh_table_language(): a leaf (no calls).
    DC_ROUTINE(0x10da30, "__get_eh_table_language", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x4)));
        return;
    }

    // old_find_exception_handler(): a leaf (no calls).
    DC_ROUTINE(0x10da38, "old_find_exception_handler", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10da70: goto L10da70;
        default: break;
        }
        r[13].ud[0] = r[5].ud[0] + 0;
        {
            const bool c = r[13].ud[0] == 0;
            r[8].ud[0] = sx(0xffffffff);
            if (c)
                goto L10db08;
        }
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = sx(word(call, r[13].uw[0]));
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[10].ud[0] = 0 + 0;
            if (c)
                goto L10daec;
        }
        r[9].ud[0] = 0xffffffffffff0000ull;
        r[12].ud[0] = 0xc;
        r[11].ud[0] = sx(0xffffffff);
        r[9].ud[0] = r[9].ud[0] | 0xffff;
        r[6].ud[0] = r[13].ud[0] + 0;
    L10da70:
        r[7].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = r[4].ud[0] < r[7].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L10dac4;
        r[5].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[2].ud[0] = r[4].ud[0] < r[5].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
            goto L10dac4;
        {
            const bool c = r[8].ud[0] == r[11].ud[0];
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[12].uw[0]);
            if (c)
                goto L10dabc;
        }
        r[3].ud[0] = sx(r[2].uw[0] + r[13].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
        r[2].ud[0] = r[2].ud[0] < r[5].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0xc);
            goto L10dae0;
        }
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = r[7].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0xc);
            goto L10dae0;
        }
    L10dabc:
        r[8].ud[0] = r[10].ud[0] + 0;
        goto L10dadc;
    L10dac4:
        if (sd(r[8].ud[0]) < 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0xc);
            goto L10dae0;
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = r[4].ud[0] < r[2].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L10daf0;
        }
    L10dadc:
        r[6].ud[0] = sx(r[6].uw[0] + 0xc);
    L10dae0:
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        {
            const bool c = r[2].ud[0] != r[9].ud[0];
            r[10].ud[0] = sx(r[10].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x10da70))
                    return;
                goto L10da70;
            }
        }
    L10daec:
        r[2].ud[0] = sx(0xffffffff);
    L10daf0:
        {
            const bool c = r[8].ud[0] == r[2].ud[0];
            r[3].ud[0] = 0xc;
            if (c)
                goto L10db08;
        }
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + r[13].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        return;
    L10db08:
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x10da38, 0x10da70);

    // get_reg_addr(): it calls abort.
    DC_ROUTINE(0x10dc58, "get_reg_addr", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10dc88: goto L10dc88;
        case 0x10dcd4: goto L10dcd4;
        default: break;
        }
        call.open(0x10, saves);
        r[6].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[31].ud[0];
        r[8].ud[0] = sx(r[5].uw[0] + 0x29c);
        r[3].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[2].ud[0] = 2;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
            if (c)
                goto L10dca8;
        }
        r[7].ud[0] = sx(r[5].uw[0] + 0x18);
        r[2].ud[0] = sx(r[6].uw[0] << 3);
        r[4].ud[0] = 2;
    L10dc88:
        r[2].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
        r[3].ud[0] = dword(call, r[2].uw[0]);
        r[6].ud[0] = r[3].ud[0] << 32;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
        r[2].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[3].ud[0] == r[4].ud[0])
        {
            r[2].ud[0] = sx(r[6].uw[0] << 3);
            if (call.checkpoint(32, 0x10dc88))
                return;
            goto L10dc88;
        }
    L10dca8:
        r[4].ud[0] = 1;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        {
            const bool c = r[3].ud[0] != r[4].ud[0];
            r[3].ud[0] = sx(r[6].uw[0] << 3);
            if (c)
                goto L10dccc;
        }
        r[4].ud[0] = sx(word(call, r[5].uw[0]));
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x18));
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        goto L10dcd4;
    L10dccc:
        if (call.callGuest(8, 0x1001a8, 0x10dcd4)) // abort
            return;
    L10dcd4:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x10dc58, 0x10dc88, 0x10dcd4);

    // copy_reg(): it calls get_reg_addr, memcpy.
    DC_ROUTINE(0x10dce0, "copy_reg", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10dd04: goto L10dd04;
        case 0x10dd18: goto L10dd18;
        case 0x10dd44: goto L10dd44;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        r[16].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x10dc58, 0x10dd04)) // get_reg_addr
            return;
    L10dd04:
        r[18].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x10dc58, 0x10dd18)) // get_reg_addr
            return;
    L10dd18:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sd(r[17].ud[0]) < 31 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = 0x10;
            goto L10dd3c;
        }
        r[2].ud[0] = 0x3f;
        r[6].ud[0] = 8;
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        r[3].ud[0] = 4;
        if (r[2].ud[0] == 0) r[6].ud[0] = r[3].ud[0];
    L10dd3c:
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1033b0, 0x10dd44)) // memcpy
            return;
    L10dd44:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10dce0, 0x10dd04, 0x10dd18, 0x10dd44);

    // next_stack_level(): it calls __frame_state_for, get_reg_addr.
    DC_ROUTINE(0x10dd60, "next_stack_level", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10dd7c: goto L10dd7c;
        case 0x10dda8: goto L10dda8;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x111f60, 0x10dd7c)) // __frame_state_for
            return;
    L10dd7c:
        r[16].ud[0] = r[2].ud[0] + 0;
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = half(call, r[16].uw[0] + 0x298);
            goto L10dd90;
        }
        r[2].ud[0] = 0 + 0;
        goto L10ddd8;
    L10dd90:
        r[2].ud[0] = sx(r[17].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x29c)));
        {
            const bool c = r[3].ud[0] == 0;
            r[5].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L10ddbc;
        }
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x10dc58, 0x10dda8)) // get_reg_addr
            return;
    L10dda8:
        r[3].ud[0] = dword(call, r[2].uw[0]);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        word(call, r[16].uw[0]) = r[3].uw[0];
        goto L10ddc4;
    L10ddbc:
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        word(call, r[16].uw[0]) = r[2].uw[0];
    L10ddc4:
        r[3].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[16].uw[0]) = r[3].uw[0];
    L10ddd8:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x10dd60, 0x10dd7c, 0x10dda8);

    // __unwinding_cleanup(): a leaf (no calls).
    DC_ROUTINE(0x10ddf0, "__unwinding_cleanup", leaf, v0)
    {
        return;
    }

    // throw_helper(): it calls find_exception_handler, old_find_exception_handler, get_reg_addr, next_stack_level,
    // __unwinding_cleanup, __terminate, copy_reg.
    DC_ROUTINE(0x10ddf8, "throw_helper", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10dea4: goto L10dea4;
        case 0x10decc: goto L10decc;
        case 0x10dee0: goto L10dee0;
        case 0x10df08: goto L10df08;
        case 0x10df80: goto L10df80;
        case 0x10dfa4: goto L10dfa4;
        case 0x10de60: goto L10de60;
        case 0x10dfd4: goto L10dfd4;
        case 0x10dfe4: goto L10dfe4;
        case 0x10e00c: goto L10e00c;
        case 0x10e070: goto L10e070;
        case 0x10e0a8: goto L10e0a8;
        case 0x10e088: goto L10e088;
        case 0x10e0c4: goto L10e0c4;
        case 0x10e060: goto L10e060;
        default: break;
        }
        call.open(0x6a0, saves);
        dword(call, call.sp() + 0x680) = r[30].ud[0];
        dword(call, call.sp() + 0x660) = r[22].ud[0];
        r[30].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x650) = r[21].ud[0];
        dword(call, call.sp() + 0x640) = r[20].ud[0];
        r[21].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x630) = r[19].ud[0];
        r[20].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0x600) = r[16].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x690) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x670) = r[23].ud[0];
        dword(call, call.sp() + 0x620) = r[18].ud[0];
        dword(call, call.sp() + 0x610) = r[17].ud[0];
        word(call, call.sp() + 0x5e4) = r[7].uw[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[23].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        word(call, call.sp() + 0x5e8) = r[16].uw[0];
        r[22].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[17].ud[0] = sx(word(call, r[7].uw[0]));
        word(call, call.sp() + 0x5f4) = 0;
        word(call, call.sp() + 0x5f8) = 0;
        word(call, call.sp() + 0x5e0) = 0;
        goto L10df90;
    L10de60:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            goto L10de74;
        }
        r[3].ud[0] = 0 + 0;
        goto L10de84;
    L10de74:
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffe;
        r[3].ud[0] = r[3].ud[0] ^ r[2].ud[0];
        r[3].ud[0] = r[3].ud[0] < 0x1 ? 1 : 0;
    L10de84:
        {
            const bool c = r[22].ud[0] == 0;
            r[6].ud[0] = r[23].ud[0] + 0;
            if (c)
                goto L10deb0;
        }
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[7].ud[0] = 1;
        r[8].ud[0] = sx(call.sp() + 0x5e0);
        r[22].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x10db10, 0x10dea4)) // find_exception_handler
            return;
    L10dea4:
        r[21].ud[0] = r[2].ud[0] + 0;
        word(call, r[19].uw[0] + 0xc) = 0;
        goto L10dee4;
    L10deb0:
        {
            const bool c = r[3].ud[0] == 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L10ded4;
        }
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[6].ud[0] = r[23].ud[0] + 0;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = sx(call.sp() + 0x5e0);
        if (call.callGuest(8, 0x10db10, 0x10decc)) // find_exception_handler
            return;
    L10decc:
        r[21].ud[0] = r[2].ud[0] + 0;
        goto L10dee4;
    L10ded4:
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10da38, 0x10dee0)) // old_find_exception_handler
            return;
    L10dee0:
        r[21].ud[0] = r[2].ud[0] + 0;
    L10dee4:
        {
            const bool c = r[21].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x5e0));
            if (c)
                goto L10df70;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x5f8));
            if (c)
                goto L10df68;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = half(call, r[17].uw[0] + 0x29a);
            goto L10df74;
        }
        r[3].ud[0] = sx(call.sp() + 0x2f0);
        r[2].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = sx(r[17].uw[0] + 0x2e0);
    L10df08:
        r[5].ud[0] = dword(call, r[2].uw[0]);
        r[6].ud[0] = dword(call, r[2].uw[0] + 0x8);
        r[7].ud[0] = dword(call, r[2].uw[0] + 0x10);
        r[8].ud[0] = dword(call, r[2].uw[0] + 0x18);
        dword(call, r[3].uw[0]) = r[5].ud[0];
        dword(call, r[3].uw[0] + 0x8) = r[6].ud[0];
        dword(call, r[3].uw[0] + 0x10) = r[7].ud[0];
        dword(call, r[3].uw[0] + 0x18) = r[8].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x20);
        r[3].ud[0] = sx(r[3].uw[0] + 0x20);
        if (r[2].ud[0] != r[4].ud[0])
        {
            if (call.checkpoint(32, 0x10df08))
                return;
            goto L10df08;
        }
        r[4].ud[0] = 1;
        r[5].ud[0] = 1;
        word(call, call.sp() + 0x5f0) = r[16].uw[0];
        word(call, call.sp() + 0x5ec) = r[21].uw[0];
        word(call, call.sp() + 0x5f8) = r[4].uw[0];
        word(call, call.sp() + 0x5f4) = r[5].uw[0];
        r[6].ud[0] = dword(call, r[2].uw[0]);
        r[7].ud[0] = dword(call, r[2].uw[0] + 0x8);
        dword(call, r[3].uw[0]) = r[6].ud[0];
        dword(call, r[3].uw[0] + 0x8) = r[7].ud[0];
        goto L10df70;
    L10df68:
        word(call, call.sp() + 0x5f4) = 0;
        goto L10dfb0;
    L10df70:
        r[4].ud[0] = half(call, r[17].uw[0] + 0x29a);
    L10df74:
        r[6].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x10dc58, 0x10df80)) // get_reg_addr
            return;
    L10df80:
        r[3].ud[0] = dword(call, r[2].uw[0]);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[16].ud[0] = sx(r[3].uw[0] - 0x1);
    L10df90:
        r[18].ud[0] = r[17].ud[0] + 0;
        r[6].ud[0] = r[20].ud[0] + 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10dd60, 0x10dfa4)) // next_stack_level
            return;
    L10dfa4:
        r[17].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[17].ud[0] != 0;
            r[20].ud[0] = r[18].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x10de60))
                    return;
                goto L10de60;
            }
        }
    L10dfb0:
        r[5].ud[0] = sx(word(call, call.sp() + 0x5f8));
        {
            const bool c = r[5].ud[0] == 0;
            r[6].ud[0] = sx(word(call, call.sp() + 0x5f4));
            if (c)
                goto L10dfd4;
        }
        r[17].ud[0] = sx(call.sp() + 0x2f0);
        r[21].ud[0] = sx(word(call, call.sp() + 0x5ec));
        {
            const bool c = r[6].ud[0] == 0;
            r[16].ud[0] = sx(word(call, call.sp() + 0x5f0));
            if (c)
                goto L10dfd4;
        }
        if (call.callGuest(8, 0x10ddf0, 0x10dfd4)) // __unwinding_cleanup
            return;
    L10dfd4:
        if (r[21].ud[0] != 0)
        {
            word(call, r[19].uw[0]) = r[21].uw[0];
            goto L10dfe8;
        }
        if (call.callGuest(8, 0x10d590, 0x10dfe4)) // __terminate
            return;
    L10dfe4:
        word(call, r[19].uw[0]) = r[21].uw[0];
    L10dfe8:
        r[7].ud[0] = sx(word(call, call.sp() + 0x5e8));
        {
            const bool c = r[16].ud[0] != r[7].ud[0];
            r[22].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L10dffc;
        }
        r[17].ud[0] = r[30].ud[0] + 0;
        goto L10e0ec;
    L10dffc:
        r[3].ud[0] = r[17].ud[0] + 0;
        r[16].ud[0] = sx(word(call, call.sp() + 0x5e8));
        r[2].ud[0] = r[30].ud[0] + 0;
        r[4].ud[0] = sx(r[30].uw[0] + 0x2e0);
    L10e00c:
        r[8].ud[0] = dword(call, r[2].uw[0]);
        r[5].ud[0] = dword(call, r[2].uw[0] + 0x8);
        r[6].ud[0] = dword(call, r[2].uw[0] + 0x10);
        r[7].ud[0] = dword(call, r[2].uw[0] + 0x18);
        dword(call, r[3].uw[0]) = r[8].ud[0];
        dword(call, r[3].uw[0] + 0x8) = r[5].ud[0];
        dword(call, r[3].uw[0] + 0x10) = r[6].ud[0];
        dword(call, r[3].uw[0] + 0x18) = r[7].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x20);
        r[3].ud[0] = sx(r[3].uw[0] + 0x20);
        if (r[2].ud[0] != r[4].ud[0])
        {
            if (call.checkpoint(32, 0x10e00c))
                return;
            goto L10e00c;
        }
        r[8].ud[0] = dword(call, r[2].uw[0]);
        r[4].ud[0] = dword(call, r[2].uw[0] + 0x8);
        dword(call, r[3].uw[0]) = r[8].ud[0];
        dword(call, r[3].uw[0] + 0x8) = r[4].ud[0];
        r[7].ud[0] = sx(word(call, call.sp() + 0x5e8));
        if (r[7].ud[0] == r[22].ud[0])
        {
            r[2].ud[0] = half(call, r[17].uw[0] + 0x29a);
            goto L10e0e0;
        }
        r[18].ud[0] = r[17].ud[0] + 0;
    L10e060:
        r[6].ud[0] = r[20].ud[0] + 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10dd60, 0x10e070)) // next_stack_level
            return;
    L10e070:
        r[20].ud[0] = r[18].ud[0] + 0;
        r[17].ud[0] = r[2].ud[0] + 0;
        r[16].ud[0] = 0 + 0;
        r[4].ud[0] = half(call, r[17].uw[0] + 0x29a);
        r[19].ud[0] = sx(r[17].uw[0] + 0x29c);
    L10e088:
        {
            const bool c = r[16].ud[0] == r[4].ud[0];
            r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            if (c)
                goto L10e0ac;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        {
            const bool c = r[3].ud[0] == 0;
            r[5].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L10e0ac;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x10dce0, 0x10e0a8)) // copy_reg
            return;
    L10e0a8:
        r[4].ud[0] = half(call, r[17].uw[0] + 0x29a);
    L10e0ac:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[2].ud[0] = sd(r[16].ud[0]) < 79 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = r[18].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x10e088))
                    return;
                goto L10e088;
            }
        }
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x10dc58, 0x10e0c4)) // get_reg_addr
            return;
    L10e0c4:
        r[3].ud[0] = dword(call, r[2].uw[0]);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[16].ud[0] = sx(r[3].uw[0] - 0x1);
        {
            const bool c = r[16].ud[0] != r[22].ud[0];
            r[18].ud[0] = r[17].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x10e060))
                    return;
                goto L10e060;
            }
        }
        r[2].ud[0] = half(call, r[17].uw[0] + 0x29a);
    L10e0e0:
        r[4].ud[0] = 2;
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x29c)));
    L10e0ec:
        r[8].ud[0] = sx(word(call, call.sp() + 0x5e4));
        r[2].ud[0] = r[21].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x690);
        word(call, r[8].uw[0]) = r[17].uw[0];
        r[30].ud[0] = dword(call, call.sp() + 0x680);
        r[23].ud[0] = dword(call, call.sp() + 0x670);
        r[22].ud[0] = dword(call, call.sp() + 0x660);
        r[21].ud[0] = dword(call, call.sp() + 0x650);
        r[20].ud[0] = dword(call, call.sp() + 0x640);
        r[19].ud[0] = dword(call, call.sp() + 0x630);
        r[18].ud[0] = dword(call, call.sp() + 0x620);
        r[17].ud[0] = dword(call, call.sp() + 0x610);
        r[16].ud[0] = dword(call, call.sp() + 0x600);
        goto out;
    out:
        call.close(0x6a0, saves);
    }
    DC_RESUMES(0x10ddf8, 0x10dea4, 0x10decc, 0x10dee0, 0x10df08, 0x10df80, 0x10dfa4, 0x10de60, 0x10dfd4, 0x10dfe4,
               0x10e00c, 0x10e070, 0x10e0a8, 0x10e088, 0x10e0c4, 0x10e060);

    // __fixdfdi(): it calls dpcmp, dpsub, __fixunsdfdi.
    DC_ROUTINE(0x10e4f0, "__fixdfdi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10e510: goto L10e510;
        case 0x10e520: goto L10e520;
        case 0x10e528: goto L10e528;
        case 0x10e538: goto L10e538;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = 0 + 0;
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x10e510)) // dpcmp
            return;
    L10e510:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[4].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L10e530;
        }
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x10e520)) // dpsub
            return;
    L10e520:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10e550, 0x10e528)) // __fixunsdfdi
            return;
    L10e528:
        r[2].ud[0] = 0 - r[2].ud[0];
        goto L10e538;
    L10e530:
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10e550, 0x10e538)) // __fixunsdfdi
            return;
    L10e538:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x10e4f0, 0x10e510, 0x10e520, 0x10e528, 0x10e538);

    // __fixunsdfdi(): it calls dpcmp, dpmul, dptoul, __floatdidf, dpadd, dpsub.
    DC_ROUTINE(0x10e550, "__fixunsdfdi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10e570: goto L10e570;
        case 0x10e588: goto L10e588;
        case 0x10e590: goto L10e590;
        case 0x10e5a4: goto L10e5a4;
        case 0x10e5b8: goto L10e5b8;
        case 0x10e5c4: goto L10e5c4;
        case 0x10e5d0: goto L10e5d0;
        case 0x10e5e4: goto L10e5e4;
        case 0x10e5f4: goto L10e5f4;
        case 0x10e5fc: goto L10e5fc;
        case 0x10e614: goto L10e614;
        default: break;
        }
        call.open(0x40, saves);
        r[5].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        if (call.callGuest(8, 0x1103a0, 0x10e570)) // dpcmp
            return;
    L10e570:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L10e624;
        }
        r[5].ud[0] = 0xf7c0;
        r[5].ud[0] = r[5].ud[0] << 46;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x10e588)) // dpmul
            return;
    L10e588:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x110540, 0x10e590)) // dptoul
            return;
    L10e590:
        r[16].ud[0] = r[2].ud[0] << 32;
        {
            const bool c = sd(r[16].ud[0]) < 0;
            r[2].ud[0] = r[16].ud[0] & 0x1;
            if (c)
                goto L10e5ac;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10e738, 0x10e5a4)) // __floatdidf
            return;
    L10e5a4:
        r[4].ud[0] = r[17].ud[0] + 0;
        goto L10e5c8;
    L10e5ac:
        r[4].ud[0] = r[16].ud[0] >> 1;
        r[4].ud[0] = r[2].ud[0] | r[4].ud[0];
        if (call.callGuest(8, 0x10e738, 0x10e5b8)) // __floatdidf
            return;
    L10e5b8:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[4].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x10e5c4)) // dpadd
            return;
    L10e5c4:
        r[4].ud[0] = r[17].ud[0] + 0;
    L10e5c8:
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x10e5d0)) // dpsub
            return;
    L10e5d0:
        r[18].ud[0] = 0 + 0;
        r[17].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x10e5e4)) // dpcmp
            return;
    L10e5e4:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[4].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L10e60c;
        }
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x10e5f4)) // dpsub
            return;
    L10e5f4:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x110540, 0x10e5fc)) // dptoul
            return;
    L10e5fc:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[16].ud[0] = r[16].ud[0] - r[2].ud[0];
        goto L10e620;
    L10e60c:
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x110540, 0x10e614)) // dptoul
            return;
    L10e614:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[16].ud[0] = r[16].ud[0] + r[2].ud[0];
    L10e620:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10e624:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10e550, 0x10e570, 0x10e588, 0x10e590, 0x10e5a4, 0x10e5b8, 0x10e5c4, 0x10e5d0, 0x10e5e4, 0x10e5f4,
               0x10e5fc, 0x10e614);

    // __fixunssfdi(): it calls fptodp, dpcmp, dpmul, dptoul, __floatdidf, dpadd, dpsub.
    DC_ROUTINE(0x10e640, "__fixunssfdi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10e658: goto L10e658;
        case 0x10e668: goto L10e668;
        case 0x10e680: goto L10e680;
        case 0x10e688: goto L10e688;
        case 0x10e69c: goto L10e69c;
        case 0x10e6b0: goto L10e6b0;
        case 0x10e6bc: goto L10e6bc;
        case 0x10e6c8: goto L10e6c8;
        case 0x10e6dc: goto L10e6dc;
        case 0x10e6ec: goto L10e6ec;
        case 0x10e6f4: goto L10e6f4;
        case 0x10e70c: goto L10e70c;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        if (call.callGuest(8, 0x111240, 0x10e658)) // fptodp
            return;
    L10e658:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x10e668)) // dpcmp
            return;
    L10e668:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L10e71c;
        }
        r[5].ud[0] = 0xf7c0;
        r[5].ud[0] = r[5].ud[0] << 46;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x10e680)) // dpmul
            return;
    L10e680:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x110540, 0x10e688)) // dptoul
            return;
    L10e688:
        r[16].ud[0] = r[2].ud[0] << 32;
        {
            const bool c = sd(r[16].ud[0]) < 0;
            r[2].ud[0] = r[16].ud[0] & 0x1;
            if (c)
                goto L10e6a4;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10e738, 0x10e69c)) // __floatdidf
            return;
    L10e69c:
        r[4].ud[0] = r[17].ud[0] + 0;
        goto L10e6c0;
    L10e6a4:
        r[4].ud[0] = r[16].ud[0] >> 1;
        r[4].ud[0] = r[2].ud[0] | r[4].ud[0];
        if (call.callGuest(8, 0x10e738, 0x10e6b0)) // __floatdidf
            return;
    L10e6b0:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[4].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x10e6bc)) // dpadd
            return;
    L10e6bc:
        r[4].ud[0] = r[17].ud[0] + 0;
    L10e6c0:
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x10e6c8)) // dpsub
            return;
    L10e6c8:
        r[18].ud[0] = 0 + 0;
        r[17].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x10e6dc)) // dpcmp
            return;
    L10e6dc:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[4].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L10e704;
        }
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x10e6ec)) // dpsub
            return;
    L10e6ec:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x110540, 0x10e6f4)) // dptoul
            return;
    L10e6f4:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[16].ud[0] = r[16].ud[0] - r[2].ud[0];
        goto L10e718;
    L10e704:
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x110540, 0x10e70c)) // dptoul
            return;
    L10e70c:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[16].ud[0] = r[16].ud[0] + r[2].ud[0];
    L10e718:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10e71c:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10e640, 0x10e658, 0x10e668, 0x10e680, 0x10e688, 0x10e69c, 0x10e6b0, 0x10e6bc, 0x10e6c8, 0x10e6dc,
               0x10e6ec, 0x10e6f4, 0x10e70c);

    // __floatdidf(): it calls litodp, dpmul, dpadd.
    DC_ROUTINE(0x10e738, "__floatdidf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10e760: goto L10e760;
        case 0x10e76c: goto L10e76c;
        case 0x10e778: goto L10e778;
        case 0x10e798: goto L10e798;
        case 0x10e7b0: goto L10e7b0;
        case 0x10e7bc: goto L10e7bc;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = 0x81e0;
        r[17].ud[0] = r[17].ud[0] << 47;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 32);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        if (call.callGuest(8, 0x1103f0, 0x10e760)) // litodp
            return;
    L10e760:
        r[5].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x10e76c)) // dpmul
            return;
    L10e76c:
        r[5].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x10e778)) // dpmul
            return;
    L10e778:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[16].ud[0] = r[16].ud[0] & r[2].ud[0];
        r[16].ud[0] = r[16].ud[0] << 32;
        r[16].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 32);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103f0, 0x10e798)) // litodp
            return;
    L10e798:
        {
            const bool c = sd(r[16].ud[0]) >= 0;
            r[4].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L10e7b4;
        }
        r[5].ud[0] = 0x83e0;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x10e7b0)) // dpadd
            return;
    L10e7b0:
        r[4].ud[0] = r[17].ud[0] + 0;
    L10e7b4:
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x10e7bc)) // dpadd
            return;
    L10e7bc:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x10e738, 0x10e760, 0x10e76c, 0x10e778, 0x10e798, 0x10e7b0, 0x10e7bc);

    // __muldi3(): a leaf (no calls).
    DC_ROUTINE(0x10ee38, "__muldi3", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[3].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[4].ud[0] = r[4].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] << 32;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        r[6].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[6].uw[0], r[5].uw[0]);
        bozo::multu(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[5].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        r[2].ud[0] = call.ctx->hi;
        r[4].ud[0] = r[4].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[4].ud[0] = r[4].ud[0] >> 32;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[5].ud[0] = 0xffffffffffff0000ull;
        r[5].ud[0] = r[5].ud[0] >> 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = r[4].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[4].ud[0] | r[2].ud[0];
        return;
    }

    // __pack_d(): a leaf (no calls).
    DC_ROUTINE(0x10f9a8, "__pack_d", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = dword(call, r[4].uw[0] + 0x10);
            if (c)
                goto L10f9d4;
        }
        r[2].ud[0] = 0x8000;
        r[2].ud[0] = r[2].ud[0] << 36;
        r[7].ud[0] = 0x7ff;
        r[5].ud[0] = r[5].ud[0] | r[2].ud[0];
        goto L10fa78;
    L10f9d4:
        r[2].ud[0] = r[3].ud[0] ^ 0x4;
        if (r[2].ud[0] == 0)
        {
            r[7].ud[0] = 0x7ff;
            goto L10fa34;
        }
        r[2].ud[0] = r[3].ud[0] ^ 0x2;
        if (r[2].ud[0] != 0)
            goto L10f9f4;
        r[5].ud[0] = 0 + 0;
        goto L10fa78;
    L10f9f4:
        if (r[5].ud[0] == 0)
            goto L10fa78;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[2].ud[0] = sd(r[3].ud[0]) < -1022 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(0xfffffc02);
            if (c)
                goto L10fa24;
        }
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sd(r[2].ud[0]) < 57 ? 1 : 0;
        {
            const bool c = r[3].ud[0] != 0;
            r[5].ud[0] = r[5].ud[0] >> (r[2].uw[0] & 63);
            if (c)
                goto L10fa74;
        }
        r[5].ud[0] = 0 + 0;
        goto L10fa74;
    L10fa24:
        r[2].ud[0] = sd(r[3].ud[0]) < 1024 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[3].uw[0] + 0x3ff);
            if (c)
                goto L10fa3c;
        }
        r[7].ud[0] = 0x7ff;
    L10fa34:
        r[5].ud[0] = 0 + 0;
        goto L10fa78;
    L10fa3c:
        r[2].ud[0] = 0x80;
        r[3].ud[0] = r[5].ud[0] & 0xff;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[5].ud[0] = r[5].ud[0] + 0x7f;
            goto L10fa58;
        }
        r[3].ud[0] = r[5].ud[0] & 0x100;
        r[2].ud[0] = r[5].ud[0] + 0x80;
        if (r[3].ud[0] != 0) r[5].ud[0] = r[2].ud[0];
    L10fa58:
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 3;
        r[2].ud[0] = r[2].ud[0] < r[5].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = r[5].ud[0] >> 8;
            goto L10fa78;
        }
        r[5].ud[0] = r[5].ud[0] >> 1;
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L10fa74:
        r[5].ud[0] = r[5].ud[0] >> 8;
    L10fa78:
        r[3].ud[0] = 0xfff0;
        r[3].ud[0] = r[3].ud[0] << 48;
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 12;
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[6].ud[0] = r[6].ud[0] & r[3].ud[0];
        r[6].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[3].ud[0] = r[7].ud[0] & 0x7ff;
        r[2].ud[0] = 0xffffffff800f0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[3].ud[0] = r[3].ud[0] << 52;
        r[6].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[4].ud[0] = sx(0xffffffff);
        r[4].ud[0] = r[4].ud[0] >> 1;
        r[6].ud[0] = r[6].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[8].ud[0] << 63;
        r[6].ud[0] = r[6].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[6].ud[0] | r[2].ud[0];
        return;
    }

    // __unpack_d(): a leaf (no calls).
    DC_ROUTINE(0x10fad8, "__unpack_d", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = dword(call, r[4].uw[0]);
        r[3].ud[0] = sx(0xffffffff);
        r[3].ud[0] = r[3].ud[0] >> 12;
        r[4].ud[0] = r[2].ud[0] >> 63;
        r[3].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] >> 52;
        word(call, r[5].uw[0] + 0x4) = r[4].uw[0];
        r[4].ud[0] = r[2].ud[0] & 0x7ff;
        {
            const bool c = r[4].ud[0] != 0;
            r[2].ud[0] = 0x7ff;
            if (c)
                goto L10fb10;
        }
        r[2].ud[0] = 2;
        word(call, r[5].uw[0]) = r[2].uw[0];
        return;
    L10fb10:
        if (r[4].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = r[3].ud[0] << 8;
            goto L10fb50;
        }
        {
            const bool c = r[3].ud[0] != 0;
            r[2].ud[0] = 4;
            if (c)
                goto L10fb28;
        }
        word(call, r[5].uw[0]) = r[2].uw[0];
        return;
    L10fb28:
        r[2].ud[0] = 0x8000;
        r[2].ud[0] = r[2].ud[0] << 36;
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
                goto L10fb44;
        }
        word(call, r[5].uw[0]) = r[2].uw[0];
        goto L10fb48;
    L10fb44:
        word(call, r[5].uw[0]) = 0;
    L10fb48:
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        return;
    L10fb50:
        r[2].ud[0] = 0x8000;
        r[2].ud[0] = r[2].ud[0] << 45;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] - 0x3ff);
        r[2].ud[0] = 3;
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[5].uw[0] + 0x8) = r[4].uw[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        return;
    }

    // _fpadd_parts(): a leaf (no calls).
    DC_ROUTINE(0x10fb78, "_fpadd_parts", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10fb8c: goto L10fb8c;
        case 0x10fba0: goto L10fba0;
        case 0x10fc58: goto L10fc58;
        case 0x10fc90: goto L10fc90;
        case 0x10fd40: goto L10fd40;
        default: break;
        }
        r[8].ud[0] = r[4].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[8].uw[0]));
        r[2].ud[0] = r[4].ud[0] < 0x2 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(word(call, r[5].uw[0]));
            goto L10fb94;
        }
    L10fb8c:
        r[2].ud[0] = r[8].ud[0] + 0;
        return;
    L10fb94:
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[4].ud[0] ^ 0x4;
            if (c)
                goto L10fba8;
        }
    L10fba0:
        r[2].ud[0] = r[5].ud[0] + 0;
        return;
    L10fba8:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x4;
            if (c)
                goto L10fbd0;
        }
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x10fb8c))
                return;
            goto L10fb8c;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[2].ud[0] = 0x2a0000;
            if (c)
            {
                if (call.checkpoint(32, 0x10fb8c))
                    return;
                goto L10fb8c;
            }
        }
        r[2].ud[0] = 0x2a4f68;
        return;
    L10fbd0:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
            {
                if (call.checkpoint(32, 0x10fba0))
                    return;
                goto L10fba0;
            }
        }
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[4].ud[0] ^ 0x2;
            if (c)
                goto L10fc14;
        }
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x10fb8c))
                    return;
                goto L10fb8c;
            }
        }
        r[4].ud[0] = dword(call, r[8].uw[0]);
        dword(call, r[6].uw[0]) = r[4].ud[0];
        r[3].ud[0] = dword(call, r[8].uw[0] + 0x8);
        dword(call, r[6].uw[0] + 0x8) = r[3].ud[0];
        r[4].ud[0] = dword(call, r[8].uw[0] + 0x10);
        dword(call, r[6].uw[0] + 0x10) = r[4].ud[0];
        r[3].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
        word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
        return;
    L10fc14:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(0xffffffff);
            if (c)
            {
                if (call.checkpoint(32, 0x10fba0))
                    return;
                goto L10fba0;
            }
        }
        r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        r[9].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[11].ud[0] = dword(call, r[8].uw[0] + 0x10);
        r[3].ud[0] = sx(r[7].uw[0] - r[9].uw[0]);
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        r[4].ud[0] = sx(0 - r[3].uw[0]);
        if (r[2].ud[0] == 0) r[3].ud[0] = r[4].ud[0];
        r[3].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
        {
            const bool c = r[3].ud[0] == 0;
            r[10].ud[0] = dword(call, r[5].uw[0] + 0x10);
            if (c)
                goto L10fcb4;
        }
        r[2].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[8].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
            if (c)
                goto L10fc7c;
        }
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
    L10fc58:
        r[2].ud[0] = r[10].ud[0] >> 1;
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        r[3].ud[0] = r[10].ud[0] & 0x1;
        r[4].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        r[10].ud[0] = r[3].ud[0] | r[2].ud[0];
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x10fc58))
                return;
            goto L10fc58;
        }
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[9].ud[0]) ? 1 : 0;
        goto L10fc84;
    L10fc7c:
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[9].ud[0]) ? 1 : 0;
    L10fc84:
        if (r[2].ud[0] == 0)
            goto L10fcd8;
        r[7].ud[0] = sx(r[9].uw[0] - r[7].uw[0]);
    L10fc90:
        r[3].ud[0] = r[11].ud[0] >> 1;
        r[2].ud[0] = r[11].ud[0] & 0x1;
        r[11].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x10fc90))
                return;
            goto L10fc90;
        }
        r[7].ud[0] = r[9].ud[0] + 0;
        goto L10fcd8;
    L10fcb4:
        r[2].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[8].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
            if (c)
                goto L10fccc;
        }
        r[10].ud[0] = 0 + 0;
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        goto L10fcd8;
    L10fccc:
        r[7].ud[0] = r[9].ud[0] + 0;
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[11].ud[0] = 0 + 0;
    L10fcd8:
        {
            const bool c = r[8].ud[0] == r[5].ud[0];
            r[2].ud[0] = r[11].ud[0] + r[10].ud[0];
            if (c)
                goto L10fd6c;
        }
        {
            const bool c = r[8].ud[0] != 0;
            r[2].ud[0] = r[10].ud[0] - r[11].ud[0];
            if (c)
                goto L10fcec;
        }
        r[2].ud[0] = r[11].ud[0] - r[10].ud[0];
    L10fcec:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[3].ud[0] = 0 - r[2].ud[0];
            if (c)
                goto L10fd04;
        }
        word(call, r[6].uw[0] + 0x8) = r[7].uw[0];
        dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
        word(call, r[6].uw[0] + 0x4) = 0;
        goto L10fd14;
    L10fd04:
        word(call, r[6].uw[0] + 0x8) = r[7].uw[0];
        r[2].ud[0] = 1;
        dword(call, r[6].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[6].uw[0] + 0x4) = r[2].uw[0];
    L10fd14:
        r[5].ud[0] = dword(call, r[6].uw[0] + 0x10);
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] << 5;
        r[2].ud[0] = r[2].ud[0] >> 4;
        r[3].ud[0] = r[5].ud[0] + 0xffffffffffffffffull;
        r[2].ud[0] = r[2].ud[0] < r[3].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L10fd7c;
        }
        r[5].ud[0] = sx(0xffffffff);
        r[5].ud[0] = r[5].ud[0] << 5;
        r[5].ud[0] = r[5].ud[0] >> 4;
    L10fd40:
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        r[4].ud[0] = r[7].ud[0] << 1;
        r[3].ud[0] = r[4].ud[0] + 0xffffffffffffffffull;
        dword(call, r[6].uw[0] + 0x10) = r[4].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[3].ud[0] = r[5].ud[0] < r[3].ud[0] ? 1 : 0;
        word(call, r[6].uw[0] + 0x8) = r[2].uw[0];
        {
            const bool c = r[3].ud[0] == 0;
            r[7].ud[0] = r[4].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x10fd40))
                    return;
                goto L10fd40;
            }
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        goto L10fd7c;
    L10fd6c:
        word(call, r[6].uw[0] + 0x4) = r[8].uw[0];
        word(call, r[6].uw[0] + 0x8) = r[7].uw[0];
        r[5].ud[0] = r[2].ud[0] + 0;
        dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
    L10fd7c:
        r[3].ud[0] = 3;
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 3;
        r[2].ud[0] = r[2].ud[0] < r[5].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            word(call, r[6].uw[0]) = r[3].uw[0];
            if (c)
                goto L10fdb0;
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        r[4].ud[0] = r[5].ud[0] >> 1;
        r[3].ud[0] = r[5].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        dword(call, r[6].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[6].uw[0] + 0x8) = r[2].uw[0];
    L10fdb0:
        r[2].ud[0] = r[6].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x10fb78, 0x10fb8c, 0x10fba0, 0x10fc58, 0x10fc90, 0x10fd40);

    // dpadd(): it calls __unpack_d, _fpadd_parts, __pack_d.
    DC_ROUTINE(0x10fdb8, "dpadd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10fdd8: goto L10fdd8;
        case 0x10fde8: goto L10fde8;
        case 0x10fdf8: goto L10fdf8;
        case 0x10fe00: goto L10fe00;
        default: break;
        }
        call.open(0x90, saves);
        dword(call, call.sp() + 0x60) = r[4].ud[0];
        dword(call, call.sp() + 0x68) = r[5].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        dword(call, call.sp() + 0x70) = r[16].ud[0];
        dword(call, call.sp() + 0x80) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x10fdd8)) // __unpack_d
            return;
    L10fdd8:
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = sx(call.sp() + 0x68);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x10fde8)) // __unpack_d
            return;
    L10fde8:
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x10fb78, 0x10fdf8)) // _fpadd_parts
            return;
    L10fdf8:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10f9a8, 0x10fe00)) // __pack_d
            return;
    L10fe00:
        r[31].ud[0] = dword(call, call.sp() + 0x80);
        r[16].ud[0] = dword(call, call.sp() + 0x70);
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x10fdb8, 0x10fdd8, 0x10fde8, 0x10fdf8, 0x10fe00);

    // dpsub(): it calls __unpack_d, _fpadd_parts, __pack_d.
    DC_ROUTINE(0x10fe10, "dpsub", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10fe30: goto L10fe30;
        case 0x10fe40: goto L10fe40;
        case 0x10fe5c: goto L10fe5c;
        case 0x10fe64: goto L10fe64;
        default: break;
        }
        call.open(0x90, saves);
        dword(call, call.sp() + 0x60) = r[4].ud[0];
        dword(call, call.sp() + 0x68) = r[5].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        dword(call, call.sp() + 0x70) = r[16].ud[0];
        dword(call, call.sp() + 0x80) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x10fe30)) // __unpack_d
            return;
    L10fe30:
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = sx(call.sp() + 0x68);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x10fe40)) // __unpack_d
            return;
    L10fe40:
        r[2].ud[0] = sx(word(call, call.sp() + 0x24));
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[4].ud[0] = r[29].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        word(call, call.sp() + 0x24) = r[2].uw[0];
        if (call.callGuest(8, 0x10fb78, 0x10fe5c)) // _fpadd_parts
            return;
    L10fe5c:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10f9a8, 0x10fe64)) // __pack_d
            return;
    L10fe64:
        r[31].ud[0] = dword(call, call.sp() + 0x80);
        r[16].ud[0] = dword(call, call.sp() + 0x70);
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x10fe10, 0x10fe30, 0x10fe40, 0x10fe5c, 0x10fe64);

    // dpmul(): it calls __unpack_d, __muldi3, __pack_d.
    DC_ROUTINE(0x10fe78, "dpmul", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10feb4: goto L10feb4;
        case 0x10fec4: goto L10fec4;
        case 0x10ff90: goto L10ff90;
        case 0x10ffa0: goto L10ffa0;
        case 0x10ffb0: goto L10ffb0;
        case 0x10ffc0: goto L10ffc0;
        case 0x110038: goto L110038;
        case 0x110090: goto L110090;
        case 0x1100f4: goto L1100f4;
        default: break;
        }
        call.open(0x100, saves);
        dword(call, call.sp() + 0x60) = r[4].ud[0];
        dword(call, call.sp() + 0x68) = r[5].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        dword(call, call.sp() + 0xe0) = r[23].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[16].ud[0];
        dword(call, call.sp() + 0xf0) = r[31].ud[0];
        dword(call, call.sp() + 0xd0) = r[22].ud[0];
        dword(call, call.sp() + 0xc0) = r[21].ud[0];
        dword(call, call.sp() + 0xb0) = r[20].ud[0];
        dword(call, call.sp() + 0xa0) = r[19].ud[0];
        dword(call, call.sp() + 0x90) = r[18].ud[0];
        dword(call, call.sp() + 0x80) = r[17].ud[0];
        if (call.callGuest(8, 0x10fad8, 0x10feb4)) // __unpack_d
            return;
    L10feb4:
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = sx(call.sp() + 0x68);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x10fec4)) // __unpack_d
            return;
    L10fec4:
        r[4].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = r[4].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[23].ud[0] = sx(call.sp() + 0x40);
            if (c)
                goto L10ff28;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x20));
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, call.sp() + 0x24));
            goto L10ff50;
        }
        r[2].ud[0] = r[4].ud[0] ^ 0x4;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x4;
            if (c)
                goto L10ff04;
        }
        r[2].ud[0] = r[3].ud[0] ^ 0x2;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4));
            if (c)
                goto L10ff14;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        goto L10ff30;
    L10ff04:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[4].ud[0] ^ 0x2;
            if (c)
                goto L10ff20;
        }
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x24));
            if (c)
                goto L10ff50;
        }
    L10ff14:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a4f68;
        goto L1100ec;
    L10ff20:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
                goto L10ff44;
        }
    L10ff28:
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = r[29].ud[0] + 0;
    L10ff30:
        r[3].ud[0] = sx(word(call, call.sp() + 0x24));
        r[2].ud[0] = r[2].ud[0] ^ r[3].ud[0];
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        goto L1100ec;
    L10ff44:
        {
            const bool c = r[2].ud[0] != 0;
            r[19].ud[0] = dword(call, call.sp() + 0x10);
            if (c)
                goto L10ff68;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x24));
    L10ff50:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[2].ud[0] = r[2].ud[0] ^ r[3].ud[0];
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        word(call, call.sp() + 0x24) = r[2].uw[0];
        goto L1100ec;
    L10ff68:
        r[22].ud[0] = 0xffffffffffff0000ull;
        r[22].ud[0] = r[22].ud[0] >> 32;
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = r[19].ud[0] & r[22].ud[0];
        r[21].ud[0] = r[18].ud[0] & r[22].ud[0];
        r[19].ud[0] = r[19].ud[0] >> 32;
        r[18].ud[0] = r[18].ud[0] >> 32;
        r[5].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[21].ud[0] + 0;
        if (call.callGuest(8, 0x10ee38, 0x10ff90)) // __muldi3
            return;
    L10ff90:
        r[20].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10ee38, 0x10ffa0)) // __muldi3
            return;
    L10ffa0:
        r[17].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[21].ud[0] + 0;
        r[5].ud[0] = r[19].ud[0] + 0;
        if (call.callGuest(8, 0x10ee38, 0x10ffb0)) // __muldi3
            return;
    L10ffb0:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = r[19].ud[0] + 0;
        if (call.callGuest(8, 0x10ee38, 0x10ffc0)) // __muldi3
            return;
    L10ffc0:
        r[16].ud[0] = r[17].ud[0] + r[16].ud[0];
        r[5].ud[0] = sx(word(call, call.sp() + 0x8));
        r[4].ud[0] = r[16].ud[0] << 32;
        r[17].ud[0] = r[16].ud[0] < r[17].ud[0] ? 1 : 0;
        r[4].ud[0] = r[20].ud[0] + r[4].ud[0];
        r[16].ud[0] = r[16].ud[0] >> 32;
        r[7].ud[0] = sx(word(call, call.sp() + 0x28));
        r[16].ud[0] = r[16].ud[0] & r[22].ud[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0x4));
        r[17].ud[0] = r[17].ud[0] << 32;
        r[6].ud[0] = sx(word(call, call.sp() + 0x24));
        r[20].ud[0] = r[4].ud[0] < r[20].ud[0] ? 1 : 0;
        r[16].ud[0] = r[16].ud[0] + r[2].ud[0];
        r[5].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        r[3].ud[0] = r[3].ud[0] ^ r[6].ud[0];
        r[17].ud[0] = r[17].ud[0] | r[20].ud[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x4);
        r[17].ud[0] = r[17].ud[0] + r[16].ud[0];
        r[3].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 3;
        word(call, call.sp() + 0x44) = r[3].uw[0];
        r[2].ud[0] = r[2].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            word(call, call.sp() + 0x48) = r[5].uw[0];
            if (c)
                goto L110064;
        }
        r[6].ud[0] = 0x8000;
        r[6].ud[0] = r[6].ud[0] << 48;
        r[3].ud[0] = sx(0xffffffff);
        r[3].ud[0] = r[3].ud[0] >> 3;
        r[2].ud[0] = r[17].ud[0] & 0x1;
    L110038:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            if (c)
                goto L110050;
        }
        r[4].ud[0] = r[4].ud[0] >> 1;
        r[4].ud[0] = r[4].ud[0] | r[6].ud[0];
    L110050:
        r[17].ud[0] = r[17].ud[0] >> 1;
        r[2].ud[0] = r[3].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[17].ud[0] & 0x1;
            if (c)
            {
                if (call.checkpoint(32, 0x110038))
                    return;
                goto L110038;
            }
        }
        word(call, call.sp() + 0x48) = r[5].uw[0];
    L110064:
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 4;
        r[2].ud[0] = r[2].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = r[17].ud[0] & 0xff;
            if (c)
                goto L1100b8;
        }
        r[5].ud[0] = sx(word(call, call.sp() + 0x48));
        r[8].ud[0] = 0x8000;
        r[8].ud[0] = r[8].ud[0] << 48;
        r[7].ud[0] = 1;
        r[6].ud[0] = sx(0xffffffff);
        r[6].ud[0] = r[6].ud[0] >> 4;
    L110090:
        r[17].ud[0] = r[17].ud[0] << 1;
        r[3].ud[0] = r[4].ud[0] & r[8].ud[0];
        r[2].ud[0] = r[17].ud[0] | r[7].ud[0];
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        if (r[3].ud[0] != 0) r[17].ud[0] = r[2].ud[0];
        r[2].ud[0] = r[6].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = r[4].ud[0] << 1;
            if (c)
            {
                if (call.checkpoint(32, 0x110090))
                    return;
                goto L110090;
            }
        }
        word(call, call.sp() + 0x48) = r[5].uw[0];
        r[3].ud[0] = r[17].ud[0] & 0xff;
    L1100b8:
        r[2].ud[0] = 0x80;
        if (r[3].ud[0] != r[2].ud[0])
        {
            dword(call, call.sp() + 0x50) = r[17].ud[0];
            goto L1100e0;
        }
        r[2].ud[0] = r[17].ud[0] & 0x100;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[17].ud[0] + 0x80;
            if (c)
                goto L1100d8;
        }
        r[17].ud[0] = r[17].ud[0] + 0x80;
        goto L1100dc;
    L1100d8:
        if (r[4].ud[0] != 0) r[17].ud[0] = r[2].ud[0];
    L1100dc:
        dword(call, call.sp() + 0x50) = r[17].ud[0];
    L1100e0:
        r[2].ud[0] = 3;
        word(call, r[23].uw[0]) = r[2].uw[0];
        r[4].ud[0] = r[23].ud[0] + 0;
    L1100ec:
        if (call.callGuest(8, 0x10f9a8, 0x1100f4)) // __pack_d
            return;
    L1100f4:
        r[31].ud[0] = dword(call, call.sp() + 0xf0);
        r[23].ud[0] = dword(call, call.sp() + 0xe0);
        r[22].ud[0] = dword(call, call.sp() + 0xd0);
        r[21].ud[0] = dword(call, call.sp() + 0xc0);
        r[20].ud[0] = dword(call, call.sp() + 0xb0);
        r[19].ud[0] = dword(call, call.sp() + 0xa0);
        r[18].ud[0] = dword(call, call.sp() + 0x90);
        r[17].ud[0] = dword(call, call.sp() + 0x80);
        r[16].ud[0] = dword(call, call.sp() + 0x70);
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x10fe78, 0x10feb4, 0x10fec4, 0x10ff90, 0x10ffa0, 0x10ffb0, 0x10ffc0, 0x110038, 0x110090, 0x1100f4);

    // dpdiv(): it calls __unpack_d, __pack_d.
    DC_ROUTINE(0x110120, "dpdiv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110140: goto L110140;
        case 0x110150: goto L110150;
        case 0x110220: goto L110220;
        case 0x110278: goto L110278;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x40) = r[4].ud[0];
        dword(call, call.sp() + 0x48) = r[5].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x40);
        dword(call, call.sp() + 0x50) = r[16].ud[0];
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x110140)) // __unpack_d
            return;
    L110140:
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = sx(call.sp() + 0x48);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x110150)) // __unpack_d
            return;
    L110150:
        r[7].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = r[7].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = r[29].ud[0] + 0;
            if (c)
                goto L110168;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        goto L110270;
    L110168:
        r[6].ud[0] = sx(word(call, call.sp() + 0x20));
        r[2].ud[0] = r[6].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L110270;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = r[7].ud[0] ^ 0x4;
        r[3].ud[0] = sx(word(call, call.sp() + 0x24));
        r[2].ud[0] = r[2].ud[0] ^ r[3].ud[0];
        {
            const bool c = r[4].ud[0] == 0;
            word(call, call.sp() + 0x4) = r[2].uw[0];
            if (c)
                goto L11019c;
        }
        r[2].ud[0] = r[7].ud[0] ^ 0x2;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] ^ 0x4;
            if (c)
                goto L1101b0;
        }
    L11019c:
        {
            const bool c = r[7].ud[0] != r[6].ud[0];
            r[4].ud[0] = r[29].ud[0] + 0;
            if (c)
                goto L110270;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a4f68;
        goto L110270;
    L1101b0:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] ^ 0x2;
            if (c)
                goto L1101c8;
        }
        dword(call, call.sp() + 0x10) = 0;
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x8) = 0;
        goto L110270;
    L1101c8:
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L1101e0;
        }
        r[2].ud[0] = 4;
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp()) = r[2].uw[0];
        goto L110270;
    L1101e0:
        r[2].ud[0] = sx(word(call, call.sp() + 0x28));
        r[4].ud[0] = dword(call, call.sp() + 0x10);
        r[8].ud[0] = dword(call, call.sp() + 0x30);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[6].ud[0] = r[4].ud[0] < r[8].ud[0] ? 1 : 0;
        {
            const bool c = r[6].ud[0] == 0;
            word(call, call.sp() + 0x8) = r[2].uw[0];
            if (c)
                goto L11020c;
        }
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = r[4].ud[0] << 1;
        word(call, call.sp() + 0x8) = r[2].uw[0];
        r[6].ud[0] = r[4].ud[0] < r[8].ud[0] ? 1 : 0;
    L11020c:
        r[2].ud[0] = 0x8000;
        r[2].ud[0] = r[2].ud[0] << 45;
        r[7].ud[0] = 0 + 0;
        goto L110224;
    L110220:
        r[6].ud[0] = r[4].ud[0] < r[8].ud[0] ? 1 : 0;
    L110224:
        if (r[6].ud[0] != 0)
        {
            r[2].ud[0] = r[2].ud[0] >> 1;
            goto L110238;
        }
        r[7].ud[0] = r[7].ud[0] | r[2].ud[0];
        r[4].ud[0] = r[4].ud[0] - r[8].ud[0];
        r[2].ud[0] = r[2].ud[0] >> 1;
    L110238:
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[4].ud[0] << 1;
            if (c)
            {
                if (call.checkpoint(32, 0x110220))
                    return;
                goto L110220;
            }
        }
        r[3].ud[0] = r[7].ud[0] & 0xff;
        r[2].ud[0] = 0x80;
        if (r[3].ud[0] != r[2].ud[0])
        {
            dword(call, r[5].uw[0] + 0x10) = r[7].ud[0];
            goto L11026c;
        }
        r[2].ud[0] = r[7].ud[0] & 0x100;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[7].ud[0] + 0x80;
            if (c)
                goto L110264;
        }
        r[7].ud[0] = r[7].ud[0] + 0x80;
        goto L110268;
    L110264:
        if (r[4].ud[0] != 0) r[7].ud[0] = r[2].ud[0];
    L110268:
        dword(call, r[5].uw[0] + 0x10) = r[7].ud[0];
    L11026c:
        r[4].ud[0] = r[5].ud[0] + 0;
    L110270:
        if (call.callGuest(8, 0x10f9a8, 0x110278)) // __pack_d
            return;
    L110278:
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[16].ud[0] = dword(call, call.sp() + 0x50);
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x110120, 0x110140, 0x110150, 0x110220, 0x110278);

    // __fpcmp_parts_d(): a leaf (no calls).
    DC_ROUTINE(0x110288, "__fpcmp_parts_d", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1102d0: goto L1102d0;
        case 0x110340: goto L110340;
        case 0x11036c: goto L11036c;
        default: break;
        }
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = r[6].ud[0] < 0x2 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1102a8;
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[6].ud[0] ^ 0x4;
            if (c)
                goto L1102b0;
        }
    L1102a8:
        r[2].ud[0] = 1;
        return;
    L1102b0:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x4;
            if (c)
                goto L1102e0;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            goto L1102d0;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        return;
    L1102d0:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L1102e0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[6].ud[0] ^ 0x2;
            goto L1102fc;
        }
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 1;
        if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L1102fc:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
                goto L110324;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
            goto L110314;
        }
        r[2].ud[0] = 0 + 0;
        return;
    L110314:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110324:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            if (call.checkpoint(32, 0x1102d0))
                return;
            goto L1102d0;
        }
        r[7].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        if (r[7].ud[0] == r[2].ud[0])
        {
            r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            goto L11034c;
        }
        r[3].ud[0] = 1;
    L110340:
        r[2].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L11034c:
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            if (call.checkpoint(32, 0x110340))
                return;
            goto L110340;
        }
        r[2].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = dword(call, r[4].uw[0] + 0x10);
            goto L110378;
        }
        r[3].ud[0] = sx(0xffffffff);
    L11036c:
        r[2].ud[0] = 1;
        if (r[7].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110378:
        r[4].ud[0] = dword(call, r[5].uw[0] + 0x10);
        r[2].ud[0] = r[4].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            if (call.checkpoint(32, 0x110340))
                return;
            goto L110340;
        }
        r[2].ud[0] = r[3].ud[0] < r[4].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(0xffffffff);
            if (c)
            {
                if (call.checkpoint(32, 0x11036c))
                    return;
                goto L11036c;
            }
        }
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x110288, 0x1102d0, 0x110340, 0x11036c);

    // dpcmp(): it calls __unpack_d, __fpcmp_parts_d.
    DC_ROUTINE(0x1103a0, "dpcmp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1103c0: goto L1103c0;
        case 0x1103d0: goto L1103d0;
        case 0x1103dc: goto L1103dc;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x40) = r[4].ud[0];
        dword(call, call.sp() + 0x48) = r[5].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x40);
        dword(call, call.sp() + 0x50) = r[16].ud[0];
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x1103c0)) // __unpack_d
            return;
    L1103c0:
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = sx(call.sp() + 0x48);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fad8, 0x1103d0)) // __unpack_d
            return;
    L1103d0:
        r[5].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x110288, 0x1103dc)) // __fpcmp_parts_d
            return;
    L1103dc:
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[16].ud[0] = dword(call, call.sp() + 0x50);
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1103a0, 0x1103c0, 0x1103d0, 0x1103dc);

    // litodp(): it calls __pack_d.
    DC_ROUTINE(0x1103f0, "litodp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110470: goto L110470;
        case 0x11049c: goto L11049c;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 3;
        r[3].ud[0] = sx(r[4].uw[0] >> 31);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        word(call, call.sp()) = r[2].uw[0];
        {
            const bool c = r[4].ud[0] != 0;
            word(call, call.sp() + 0x4) = r[3].uw[0];
            if (c)
                goto L110418;
        }
        r[2].ud[0] = 2;
        word(call, call.sp()) = r[2].uw[0];
        goto L110494;
    L110418:
        r[2].ud[0] = 0x3c;
        {
            const bool c = r[3].ud[0] == 0;
            word(call, call.sp() + 0x8) = r[2].uw[0];
            if (c)
                goto L110448;
        }
        r[2].ud[0] = 0xffffffff80000000ull;
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(0 - r[4].uw[0]);
            if (c)
                goto L110440;
        }
        r[2].ud[0] = 0xc1e0;
        r[2].ud[0] = r[2].ud[0] << 48;
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto L1104a0;
    L110440:
        dword(call, call.sp() + 0x10) = r[2].ud[0];
        goto L11044c;
    L110448:
        dword(call, call.sp() + 0x10) = r[4].ud[0];
    L11044c:
        r[5].ud[0] = dword(call, call.sp() + 0x10);
        r[2].ud[0] = sx(0xffffffff);
        r[2].ud[0] = r[2].ud[0] >> 4;
        r[2].ud[0] = r[2].ud[0] < r[5].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L110494;
        }
        r[6].ud[0] = sx(0xffffffff);
        r[6].ud[0] = r[6].ud[0] >> 4;
    L110470:
        r[3].ud[0] = r[5].ud[0] << 1;
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        r[5].ud[0] = r[3].ud[0] + 0;
        r[2].ud[0] = r[6].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x110470))
                return;
            goto L110470;
        }
        word(call, call.sp() + 0x8) = r[4].uw[0];
        dword(call, call.sp() + 0x10) = r[3].ud[0];
    L110494:
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x10f9a8, 0x11049c)) // __pack_d
            return;
    L11049c:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L1104a0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1103f0, 0x110470, 0x11049c);

    // dptoul(): it calls __unpack_d.
    DC_ROUTINE(0x110540, "dptoul", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110558: goto L110558;
        case 0x110570: goto L110570;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[4].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x10fad8, 0x110558)) // __unpack_d
            return;
    L110558:
        r[3].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = r[3].ud[0] ^ 0x2;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
            if (c)
                goto L110570;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4));
            if (c)
                goto L110578;
        }
    L110570:
        r[2].ud[0] = 0 + 0;
        goto L1105d4;
    L110578:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L1105d4;
        }
        r[2].ud[0] = r[3].ud[0] ^ 0x4;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L11059c;
        }
        {
            const bool c = sd(r[4].ud[0]) < 0;
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (c)
            {
                if (call.checkpoint(32, 0x110570))
                    return;
                goto L110570;
            }
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 61 ? 1 : 0;
            goto L1105a8;
        }
    L11059c:
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L1105d4;
    L1105a8:
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = 0x3c;
            if (c)
                goto L1105c0;
        }
        r[2].ud[0] = dword(call, call.sp() + 0x10);
        r[3].ud[0] = sx(r[4].uw[0] - 0x3c);
        r[2].ud[0] = r[2].ud[0] << (r[3].uw[0] & 63);
        goto L1105cc;
    L1105c0:
        r[2].ud[0] = dword(call, call.sp() + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[2].ud[0] = r[2].ud[0] >> (r[3].uw[0] & 63);
    L1105cc:
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
    L1105d4:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x110540, 0x110558, 0x110570);

    // __negdf2(): it calls __unpack_d, __pack_d.
    DC_ROUTINE(0x1105e0, "__negdf2", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1105f8: goto L1105f8;
        case 0x11060c: goto L11060c;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[4].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x10fad8, 0x1105f8)) // __unpack_d
            return;
    L1105f8:
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = r[29].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        if (call.callGuest(8, 0x10f9a8, 0x11060c)) // __pack_d
            return;
    L11060c:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1105e0, 0x1105f8, 0x11060c);

    // __make_dp(): it calls __pack_d.
    DC_ROUTINE(0x110618, "__make_dp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110638: goto L110638;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = r[4].uw[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x4) = r[5].uw[0];
        word(call, call.sp() + 0x8) = r[6].uw[0];
        dword(call, call.sp() + 0x10) = r[7].ud[0];
        if (call.callGuest(8, 0x10f9a8, 0x110638)) // __pack_d
            return;
    L110638:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x110618, 0x110638);

    // dptofp(): it calls __unpack_d, __make_fp.
    DC_ROUTINE(0x110648, "dptofp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110660: goto L110660;
        case 0x110690: goto L110690;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[4].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x10fad8, 0x110660)) // __unpack_d
            return;
    L110660:
        r[2].ud[0] = dword(call, call.sp() + 0x10);
        r[3].ud[0] = 0x3fff0000;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[4].ud[0] = sx(word(call, call.sp()));
        r[8].ud[0] = r[2].ud[0] << 2;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[5].ud[0] = sx(word(call, call.sp() + 0x4));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[7].ud[0] = r[8].ud[0] | 0x1;
        r[6].ud[0] = sx(word(call, call.sp() + 0x8));
        if (r[2].ud[0] == 0) r[7].ud[0] = r[8].ud[0];
        if (call.callGuest(8, 0x111210, 0x110690)) // __make_fp
            return;
    L110690:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x110648, 0x110660, 0x110690);

    // __pack_f(): a leaf (no calls).
    DC_ROUTINE(0x1106a0, "__pack_f", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
            if (c)
                goto L1106c8;
        }
        r[2].ud[0] = 0x100000;
        r[7].ud[0] = 0xff;
        r[5].ud[0] = r[5].ud[0] | r[2].ud[0];
        goto L11075c;
    L1106c8:
        r[2].ud[0] = r[3].ud[0] ^ 0x4;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
                goto L110720;
        }
        if (r[2].ud[0] != 0)
            goto L1106e4;
        r[5].ud[0] = 0 + 0;
        goto L11075c;
    L1106e4:
        {
            const bool c = r[5].ud[0] == 0;
            r[3].ud[0] = 0xffffffffff800000ull;
            if (c)
                goto L110760;
        }
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[2].ud[0] = sd(r[3].ud[0]) < -126 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(0xffffff82);
            if (c)
                goto L110714;
        }
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sd(r[2].ud[0]) < 26 ? 1 : 0;
        {
            const bool c = r[3].ud[0] != 0;
            r[5].ud[0] = sx(r[5].uw[0] >> (r[2].uw[0] & 31));
            if (c)
                goto L110758;
        }
        r[5].ud[0] = 0 + 0;
        goto L110758;
    L110714:
        r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = sx(r[3].uw[0] + 0x7f);
            if (c)
                goto L11072c;
        }
    L110720:
        r[7].ud[0] = 0xff;
        r[5].ud[0] = 0 + 0;
        goto L11075c;
    L11072c:
        r[2].ud[0] = 0x40;
        r[3].ud[0] = r[5].ud[0] & 0x7f;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x3f);
            goto L110748;
        }
        r[3].ud[0] = r[5].ud[0] & 0x80;
        r[2].ud[0] = sx(r[5].uw[0] + 0x40);
        if (r[3].ud[0] != 0) r[5].ud[0] = r[2].ud[0];
    L110748:
        if (sd(r[5].ud[0]) >= 0)
        {
            r[5].ud[0] = sx(r[5].uw[0] >> 7);
            goto L11075c;
        }
        r[5].ud[0] = sx(r[5].uw[0] >> 1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L110758:
        r[5].ud[0] = sx(r[5].uw[0] >> 7);
    L11075c:
        r[3].ud[0] = 0xffffffffff800000ull;
    L110760:
        r[2].ud[0] = 0x7f0000;
        r[6].ud[0] = r[6].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[3].ud[0] = 0xffffffff807f0000ull;
        r[6].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[4].ud[0] = r[7].ud[0] & 0xff;
        r[6].ud[0] = r[6].ud[0] & r[3].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] << 23);
        r[2].ud[0] = 0x7fff0000;
        r[6].ud[0] = r[6].ud[0] | r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[3].ud[0] = sx(r[8].uw[0] << 31);
        r[6].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[6].ud[0] = r[6].ud[0] | r[3].ud[0];
        f[0] = r[6].uw[0];
        return;
    }

    // __unpack_f(): a leaf (no calls).
    DC_ROUTINE(0x1107b0, "__unpack_f", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = 0x7f0000;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[4].ud[0] = sx(r[2].uw[0] >> 31);
        r[6].ud[0] = sx(r[2].uw[0] >> 23);
        r[3].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[6].ud[0] = r[6].ud[0] & 0xff;
        {
            const bool c = r[6].ud[0] != 0;
            word(call, r[5].uw[0] + 0x4) = r[4].uw[0];
            if (c)
                goto L1107e0;
        }
        r[2].ud[0] = 2;
        word(call, r[5].uw[0]) = r[2].uw[0];
        return;
    L1107e0:
        r[2].ud[0] = 0xff;
        {
            const bool c = r[6].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x40000000;
            if (c)
                goto L110820;
        }
        {
            const bool c = r[3].ud[0] != 0;
            r[2].ud[0] = 0x100000;
            if (c)
                goto L110800;
        }
        r[2].ud[0] = 4;
        word(call, r[5].uw[0]) = r[2].uw[0];
        return;
    L110800:
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
                goto L110814;
        }
        word(call, r[5].uw[0]) = r[2].uw[0];
        goto L110818;
    L110814:
        word(call, r[5].uw[0]) = 0;
    L110818:
        word(call, r[5].uw[0] + 0xc) = r[3].uw[0];
        return;
    L110820:
        r[3].ud[0] = sx(r[3].uw[0] << 7);
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(r[6].uw[0] - 0x7f);
        r[2].ud[0] = 3;
        word(call, r[5].uw[0] + 0xc) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x8) = r[4].uw[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        return;
    }

    // _fpadd_parts(): a leaf (no calls).
    DC_ROUTINE(0x110840, "_fpadd_parts", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x110854: goto L110854;
        case 0x110868: goto L110868;
        case 0x110928: goto L110928;
        case 0x110960: goto L110960;
        case 0x110a08: goto L110a08;
        default: break;
        }
        r[9].ud[0] = r[4].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[9].uw[0]));
        r[2].ud[0] = r[4].ud[0] < 0x2 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(word(call, r[5].uw[0]));
            goto L11085c;
        }
    L110854:
        r[2].ud[0] = r[9].ud[0] + 0;
        return;
    L11085c:
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[4].ud[0] ^ 0x4;
            if (c)
                goto L110870;
        }
    L110868:
        r[2].ud[0] = r[5].ud[0] + 0;
        return;
    L110870:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x4;
            if (c)
                goto L110898;
        }
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x110854))
                return;
            goto L110854;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[9].uw[0] + 0x4));
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[2].ud[0] = 0x2a0000;
            if (c)
            {
                if (call.checkpoint(32, 0x110854))
                    return;
                goto L110854;
            }
        }
        r[2].ud[0] = 0x2a4f80;
        return;
    L110898:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
            {
                if (call.checkpoint(32, 0x110868))
                    return;
                goto L110868;
            }
        }
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[4].ud[0] ^ 0x2;
            if (c)
                goto L1108e8;
        }
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x110854))
                return;
            goto L110854;
        }
        r[2].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[9].uw[0] + 0x7), r[2].ud[0]);
        r[2].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[9].uw[0], r[2].ud[0]);
        r[3].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[9].uw[0] + 0xf), r[3].ud[0]);
        r[3].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[9].uw[0] + 0x8), r[3].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[6].uw[0] + 0x7), r[2].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[6].uw[0], r[2].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[6].uw[0] + 0xf), r[3].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[6].uw[0] + 0x8), r[3].ud[0]);
        r[3].ud[0] = sx(word(call, r[9].uw[0] + 0x4));
        r[2].ud[0] = r[6].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
        word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
        return;
    L1108e8:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(0xffffffff);
            if (c)
            {
                if (call.checkpoint(32, 0x110868))
                    return;
                goto L110868;
            }
        }
        r[7].ud[0] = sx(word(call, r[9].uw[0] + 0x8));
        r[8].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[11].ud[0] = sx(word(call, r[9].uw[0] + 0xc));
        r[3].ud[0] = sx(r[7].uw[0] - r[8].uw[0]);
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        r[4].ud[0] = sx(0 - r[3].uw[0]);
        if (r[2].ud[0] == 0) r[3].ud[0] = r[4].ud[0];
        r[3].ud[0] = sd(r[3].ud[0]) < 32 ? 1 : 0;
        {
            const bool c = r[3].ud[0] == 0;
            r[10].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
            if (c)
                goto L110984;
        }
        r[2].ud[0] = sd(r[8].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[9].ud[0] = sx(word(call, r[9].uw[0] + 0x4));
            if (c)
                goto L11094c;
        }
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
    L110928:
        r[2].ud[0] = sx(r[10].uw[0] >> 1);
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        r[3].ud[0] = r[10].ud[0] & 0x1;
        r[4].ud[0] = sd(r[8].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        r[10].ud[0] = r[3].ud[0] | r[2].ud[0];
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x110928))
                return;
            goto L110928;
        }
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        goto L110954;
    L11094c:
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sd(r[7].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
    L110954:
        if (r[2].ud[0] == 0)
            goto L1109a8;
        r[7].ud[0] = sx(r[8].uw[0] - r[7].uw[0]);
    L110960:
        r[3].ud[0] = sx(r[11].uw[0] >> 1);
        r[2].ud[0] = r[11].ud[0] & 0x1;
        r[11].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x110960))
                return;
            goto L110960;
        }
        r[7].ud[0] = r[8].ud[0] + 0;
        goto L1109a8;
    L110984:
        r[2].ud[0] = sd(r[8].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[9].ud[0] = sx(word(call, r[9].uw[0] + 0x4));
            if (c)
                goto L11099c;
        }
        r[10].ud[0] = 0 + 0;
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        goto L1109a8;
    L11099c:
        r[7].ud[0] = r[8].ud[0] + 0;
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[11].ud[0] = 0 + 0;
    L1109a8:
        {
            const bool c = r[9].ud[0] == r[5].ud[0];
            r[2].ud[0] = sx(r[11].uw[0] + r[10].uw[0]);
            if (c)
                goto L110a34;
        }
        {
            const bool c = r[9].ud[0] != 0;
            r[2].ud[0] = sx(r[10].uw[0] - r[11].uw[0]);
            if (c)
                goto L1109bc;
        }
        r[2].ud[0] = sx(r[11].uw[0] - r[10].uw[0]);
    L1109bc:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[3].ud[0] = sx(0 - r[2].uw[0]);
            if (c)
                goto L1109d4;
        }
        word(call, r[6].uw[0] + 0x8) = r[7].uw[0];
        word(call, r[6].uw[0] + 0xc) = r[2].uw[0];
        word(call, r[6].uw[0] + 0x4) = 0;
        goto L1109e4;
    L1109d4:
        word(call, r[6].uw[0] + 0x8) = r[7].uw[0];
        r[2].ud[0] = 1;
        word(call, r[6].uw[0] + 0xc) = r[3].uw[0];
        word(call, r[6].uw[0] + 0x4) = r[2].uw[0];
    L1109e4:
        r[5].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
        r[2].ud[0] = 0x3fff0000;
        r[2].ud[0] = r[2].ud[0] | 0xfffe;
        r[3].ud[0] = sx(r[5].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] < r[3].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L110a44;
        }
        r[5].ud[0] = 0x3fff0000;
        r[5].ud[0] = r[5].ud[0] | 0xfffe;
    L110a08:
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        r[4].ud[0] = sx(r[7].uw[0] << 1);
        r[3].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[6].uw[0] + 0xc) = r[4].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[3].ud[0] = r[5].ud[0] < r[3].ud[0] ? 1 : 0;
        word(call, r[6].uw[0] + 0x8) = r[2].uw[0];
        {
            const bool c = r[3].ud[0] == 0;
            r[7].ud[0] = r[4].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x110a08))
                    return;
                goto L110a08;
            }
        }
        r[5].ud[0] = r[4].ud[0] + 0;
        goto L110a44;
    L110a34:
        word(call, r[6].uw[0] + 0x4) = r[9].uw[0];
        word(call, r[6].uw[0] + 0x8) = r[7].uw[0];
        r[5].ud[0] = r[2].ud[0] + 0;
        word(call, r[6].uw[0] + 0xc) = r[2].uw[0];
    L110a44:
        r[2].ud[0] = 3;
        {
            const bool c = sd(r[5].ud[0]) >= 0;
            word(call, r[6].uw[0]) = r[2].uw[0];
            if (c)
                goto L110a6c;
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        r[4].ud[0] = sx(r[5].uw[0] >> 1);
        r[3].ud[0] = r[5].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[6].uw[0] + 0xc) = r[3].uw[0];
        word(call, r[6].uw[0] + 0x8) = r[2].uw[0];
    L110a6c:
        r[2].ud[0] = r[6].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x110840, 0x110854, 0x110868, 0x110928, 0x110960, 0x110a08);

    // fpadd(): it calls __unpack_f, _fpadd_parts, __pack_f.
    DC_ROUTINE(0x110a78, "fpadd", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110a98: goto L110a98;
        case 0x110aa8: goto L110aa8;
        case 0x110ab8: goto L110ab8;
        case 0x110ac0: goto L110ac0;
        default: break;
        }
        call.open(0x60, saves);
        dword(call, call.sp() + 0x40) = r[16].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x30) = f[12];
        word(call, call.sp() + 0x34) = f[13];
        if (call.callGuest(8, 0x1107b0, 0x110a98)) // __unpack_f
            return;
    L110a98:
        r[16].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = sx(call.sp() + 0x34);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x110aa8)) // __unpack_f
            return;
    L110aa8:
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x110840, 0x110ab8)) // _fpadd_parts
            return;
    L110ab8:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1106a0, 0x110ac0)) // __pack_f
            return;
    L110ac0:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[16].ud[0] = dword(call, call.sp() + 0x40);
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x110a78, 0x110a98, 0x110aa8, 0x110ab8, 0x110ac0);

    // fpsub(): it calls __unpack_f, _fpadd_parts, __pack_f.
    DC_ROUTINE(0x110ad0, "fpsub", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110af0: goto L110af0;
        case 0x110b00: goto L110b00;
        case 0x110b1c: goto L110b1c;
        case 0x110b24: goto L110b24;
        default: break;
        }
        call.open(0x60, saves);
        dword(call, call.sp() + 0x40) = r[16].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x30) = f[12];
        word(call, call.sp() + 0x34) = f[13];
        if (call.callGuest(8, 0x1107b0, 0x110af0)) // __unpack_f
            return;
    L110af0:
        r[16].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = sx(call.sp() + 0x34);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x110b00)) // __unpack_f
            return;
    L110b00:
        r[2].ud[0] = sx(word(call, call.sp() + 0x14));
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = r[29].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        word(call, call.sp() + 0x14) = r[2].uw[0];
        if (call.callGuest(8, 0x110840, 0x110b1c)) // _fpadd_parts
            return;
    L110b1c:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x1106a0, 0x110b24)) // __pack_f
            return;
    L110b24:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[16].ud[0] = dword(call, call.sp() + 0x40);
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x110ad0, 0x110af0, 0x110b00, 0x110b1c, 0x110b24);

    // fpmul(): it calls __unpack_f, __pack_f.
    DC_ROUTINE(0x110b38, "fpmul", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110b58: goto L110b58;
        case 0x110b68: goto L110b68;
        case 0x110c70: goto L110c70;
        case 0x110cb8: goto L110cb8;
        case 0x110d1c: goto L110d1c;
        default: break;
        }
        call.open(0x60, saves);
        dword(call, call.sp() + 0x40) = r[16].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x30) = f[12];
        word(call, call.sp() + 0x34) = f[13];
        if (call.callGuest(8, 0x1107b0, 0x110b58)) // __unpack_f
            return;
    L110b58:
        r[16].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = sx(call.sp() + 0x34);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x110b68)) // __unpack_f
            return;
    L110b68:
        r[4].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = r[4].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[9].ud[0] = sx(call.sp() + 0x20);
            if (c)
                goto L110bcc;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x10));
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, call.sp() + 0x14));
            goto L110bf4;
        }
        r[2].ud[0] = r[4].ud[0] ^ 0x4;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x4;
            if (c)
                goto L110ba8;
        }
        r[2].ud[0] = r[3].ud[0] ^ 0x2;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4));
            if (c)
                goto L110bb8;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        goto L110bd4;
    L110ba8:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[4].ud[0] ^ 0x2;
            if (c)
                goto L110bc4;
        }
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x14));
            if (c)
                goto L110bf4;
        }
    L110bb8:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a4f80;
        goto L110d14;
    L110bc4:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
                goto L110be8;
        }
    L110bcc:
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = r[29].ud[0] + 0;
    L110bd4:
        r[3].ud[0] = sx(word(call, call.sp() + 0x14));
        r[2].ud[0] = r[2].ud[0] ^ r[3].ud[0];
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        goto L110d14;
    L110be8:
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0xc));
            if (c)
                goto L110c0c;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0x14));
    L110bf4:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[2].ud[0] = r[2].ud[0] ^ r[3].ud[0];
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        word(call, call.sp() + 0x14) = r[2].uw[0];
        goto L110d14;
    L110c0c:
        r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[3].ud[0] = sx(word(call, call.sp() + 0x8));
        bozo::multu(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[6].ud[0] = sx(word(call, call.sp() + 0x14));
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[2].ud[0] = r[2].ud[0] ^ r[6].ud[0];
        r[5].ud[0] = call.ctx->lo;
        r[4].ud[0] = call.ctx->hi;
        r[5].ud[0] = r[5].ud[0] << 32;
        r[4].ud[0] = r[4].ud[0] << 32;
        r[5].ud[0] = r[5].ud[0] >> 32;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        word(call, call.sp() + 0x24) = r[2].uw[0];
        r[5].ud[0] = sx(word(call, call.sp() + 0x18));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x2);
        r[5].ud[0] = r[4].ud[0] << 32;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        {
            const bool c = sd(r[4].ud[0]) >= 0;
            word(call, call.sp() + 0x28) = r[3].uw[0];
            if (c)
                goto L110c90;
        }
        r[6].ud[0] = 0xffffffff80000000ull;
        r[2].ud[0] = r[4].ud[0] & 0x1;
    L110c70:
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            if (c)
                goto L110c80;
        }
        r[5].ud[0] = sx(r[5].uw[0] >> 1);
        r[5].ud[0] = r[5].ud[0] | r[6].ud[0];
    L110c80:
        r[4].ud[0] = sx(r[4].uw[0] >> 1);
        {
            const bool c = sd(r[4].ud[0]) < 0;
            r[2].ud[0] = r[4].ud[0] & 0x1;
            if (c)
            {
                if (call.checkpoint(32, 0x110c70))
                    return;
                goto L110c70;
            }
        }
        word(call, call.sp() + 0x28) = r[3].uw[0];
    L110c90:
        r[2].ud[0] = 0x3fff0000;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] < r[4].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = r[4].ud[0] & 0x7f;
            if (c)
                goto L110ce0;
        }
        r[7].ud[0] = 0x3fff0000;
        r[6].ud[0] = sx(word(call, call.sp() + 0x28));
        r[8].ud[0] = 0xffffffff80000000ull;
        r[7].ud[0] = r[7].ud[0] | 0xffff;
    L110cb8:
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = r[5].ud[0] & r[8].ud[0];
        r[2].ud[0] = r[4].ud[0] | 0x1;
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        if (r[3].ud[0] != 0) r[4].ud[0] = r[2].ud[0];
        r[2].ud[0] = r[7].ud[0] < r[4].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = sx(r[5].uw[0] << 1);
            if (c)
            {
                if (call.checkpoint(32, 0x110cb8))
                    return;
                goto L110cb8;
            }
        }
        word(call, call.sp() + 0x28) = r[6].uw[0];
        r[3].ud[0] = r[4].ud[0] & 0x7f;
    L110ce0:
        r[2].ud[0] = 0x40;
        if (r[3].ud[0] != r[2].ud[0])
        {
            word(call, call.sp() + 0x2c) = r[4].uw[0];
            goto L110d08;
        }
        r[2].ud[0] = r[4].ud[0] & 0x80;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[4].uw[0] + 0x40);
            if (c)
                goto L110d00;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x40);
        goto L110d04;
    L110d00:
        if (r[5].ud[0] != 0) r[4].ud[0] = r[2].ud[0];
    L110d04:
        word(call, call.sp() + 0x2c) = r[4].uw[0];
    L110d08:
        r[2].ud[0] = 3;
        word(call, r[9].uw[0]) = r[2].uw[0];
        r[4].ud[0] = r[9].ud[0] + 0;
    L110d14:
        if (call.callGuest(8, 0x1106a0, 0x110d1c)) // __pack_f
            return;
    L110d1c:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[16].ud[0] = dword(call, call.sp() + 0x40);
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x110b38, 0x110b58, 0x110b68, 0x110c70, 0x110cb8, 0x110d1c);

    // fpdiv(): it calls __unpack_f, __pack_f.
    DC_ROUTINE(0x110d30, "fpdiv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110d50: goto L110d50;
        case 0x110d60: goto L110d60;
        case 0x110e28: goto L110e28;
        case 0x110e80: goto L110e80;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x30) = r[16].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x20) = f[12];
        word(call, call.sp() + 0x24) = f[13];
        if (call.callGuest(8, 0x1107b0, 0x110d50)) // __unpack_f
            return;
    L110d50:
        r[16].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = sx(call.sp() + 0x24);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x110d60)) // __unpack_f
            return;
    L110d60:
        r[7].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = r[7].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = r[29].ud[0] + 0;
            if (c)
                goto L110d78;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        goto L110e78;
    L110d78:
        r[6].ud[0] = sx(word(call, call.sp() + 0x10));
        r[2].ud[0] = r[6].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L110e78;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = r[7].ud[0] ^ 0x4;
        r[3].ud[0] = sx(word(call, call.sp() + 0x14));
        r[2].ud[0] = r[2].ud[0] ^ r[3].ud[0];
        {
            const bool c = r[4].ud[0] == 0;
            word(call, call.sp() + 0x4) = r[2].uw[0];
            if (c)
                goto L110dac;
        }
        r[2].ud[0] = r[7].ud[0] ^ 0x2;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] ^ 0x4;
            if (c)
                goto L110dc0;
        }
    L110dac:
        {
            const bool c = r[7].ud[0] != r[6].ud[0];
            r[4].ud[0] = r[29].ud[0] + 0;
            if (c)
                goto L110e78;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a4f80;
        goto L110e78;
    L110dc0:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[6].ud[0] ^ 0x2;
            if (c)
                goto L110dd8;
        }
        word(call, call.sp() + 0xc) = 0;
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x8) = 0;
        goto L110e78;
    L110dd8:
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L110df0;
        }
        r[2].ud[0] = 4;
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp()) = r[2].uw[0];
        goto L110e78;
    L110df0:
        r[2].ud[0] = sx(word(call, call.sp() + 0x18));
        r[4].ud[0] = sx(word(call, call.sp() + 0xc));
        r[8].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[6].ud[0] = r[4].ud[0] < r[8].ud[0] ? 1 : 0;
        {
            const bool c = r[6].ud[0] == 0;
            word(call, call.sp() + 0x8) = r[2].uw[0];
            if (c)
                goto L110e1c;
        }
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        word(call, call.sp() + 0x8) = r[2].uw[0];
        r[6].ud[0] = r[4].ud[0] < r[8].ud[0] ? 1 : 0;
    L110e1c:
        r[2].ud[0] = 0x40000000;
        r[7].ud[0] = 0 + 0;
        goto L110e2c;
    L110e28:
        r[6].ud[0] = r[4].ud[0] < r[8].ud[0] ? 1 : 0;
    L110e2c:
        if (r[6].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] >> 1);
            goto L110e40;
        }
        r[7].ud[0] = r[7].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] - r[8].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] >> 1);
    L110e40:
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(r[4].uw[0] << 1);
            if (c)
            {
                if (call.checkpoint(32, 0x110e28))
                    return;
                goto L110e28;
            }
        }
        r[3].ud[0] = r[7].ud[0] & 0x7f;
        r[2].ud[0] = 0x40;
        if (r[3].ud[0] != r[2].ud[0])
        {
            word(call, r[5].uw[0] + 0xc) = r[7].uw[0];
            goto L110e74;
        }
        r[2].ud[0] = r[7].ud[0] & 0x80;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[7].uw[0] + 0x40);
            if (c)
                goto L110e6c;
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x40);
        goto L110e70;
    L110e6c:
        if (r[4].ud[0] != 0) r[7].ud[0] = r[2].ud[0];
    L110e70:
        word(call, r[5].uw[0] + 0xc) = r[7].uw[0];
    L110e74:
        r[4].ud[0] = r[5].ud[0] + 0;
    L110e78:
        if (call.callGuest(8, 0x1106a0, 0x110e80)) // __pack_f
            return;
    L110e80:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[16].ud[0] = dword(call, call.sp() + 0x30);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x110d30, 0x110d50, 0x110d60, 0x110e28, 0x110e80);

    // __fpcmp_parts_f(): a leaf (no calls).
    DC_ROUTINE(0x110e90, "__fpcmp_parts_f", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x110ed8: goto L110ed8;
        case 0x110f48: goto L110f48;
        case 0x110f74: goto L110f74;
        default: break;
        }
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = r[6].ud[0] < 0x2 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L110eb0;
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[6].ud[0] ^ 0x4;
            if (c)
                goto L110eb8;
        }
    L110eb0:
        r[2].ud[0] = 1;
        return;
    L110eb8:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x4;
            if (c)
                goto L110ee8;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            goto L110ed8;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        return;
    L110ed8:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110ee8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[6].ud[0] ^ 0x2;
            goto L110f04;
        }
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 1;
        if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110f04:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] ^ 0x2;
            if (c)
                goto L110f2c;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
            goto L110f1c;
        }
        r[2].ud[0] = 0 + 0;
        return;
    L110f1c:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110f2c:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            if (call.checkpoint(32, 0x110ed8))
                return;
            goto L110ed8;
        }
        r[7].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        if (r[7].ud[0] == r[2].ud[0])
        {
            r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            goto L110f54;
        }
        r[3].ud[0] = 1;
    L110f48:
        r[2].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110f54:
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            if (call.checkpoint(32, 0x110f48))
                return;
            goto L110f48;
        }
        r[2].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
            goto L110f80;
        }
        r[3].ud[0] = sx(0xffffffff);
    L110f74:
        r[2].ud[0] = 1;
        if (r[7].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        return;
    L110f80:
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
        r[2].ud[0] = r[4].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            if (call.checkpoint(32, 0x110f48))
                return;
            goto L110f48;
        }
        r[2].ud[0] = r[3].ud[0] < r[4].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(0xffffffff);
            if (c)
            {
                if (call.checkpoint(32, 0x110f74))
                    return;
                goto L110f74;
            }
        }
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x110e90, 0x110ed8, 0x110f48, 0x110f74);

    // fpcmp(): it calls __unpack_f, __fpcmp_parts_f.
    DC_ROUTINE(0x110fa8, "fpcmp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x110fc8: goto L110fc8;
        case 0x110fd8: goto L110fd8;
        case 0x110fe4: goto L110fe4;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x30) = r[16].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x20) = f[12];
        word(call, call.sp() + 0x24) = f[13];
        if (call.callGuest(8, 0x1107b0, 0x110fc8)) // __unpack_f
            return;
    L110fc8:
        r[16].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = sx(call.sp() + 0x24);
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x110fd8)) // __unpack_f
            return;
    L110fd8:
        r[5].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x110e90, 0x110fe4)) // __fpcmp_parts_f
            return;
    L110fe4:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[16].ud[0] = dword(call, call.sp() + 0x30);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x110fa8, 0x110fc8, 0x110fd8, 0x110fe4);

    // sitofp(): it calls __pack_f.
    DC_ROUTINE(0x110ff8, "sitofp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111078: goto L111078;
        case 0x1110a4: goto L1110a4;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 3;
        r[3].ud[0] = sx(r[4].uw[0] >> 31);
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        word(call, call.sp()) = r[2].uw[0];
        {
            const bool c = r[4].ud[0] != 0;
            word(call, call.sp() + 0x4) = r[3].uw[0];
            if (c)
                goto L111020;
        }
        r[2].ud[0] = 2;
        word(call, call.sp()) = r[2].uw[0];
        goto L11109c;
    L111020:
        r[2].ud[0] = 0x1e;
        {
            const bool c = r[3].ud[0] == 0;
            word(call, call.sp() + 0x8) = r[2].uw[0];
            if (c)
                goto L111050;
        }
        r[2].ud[0] = 0xffffffff80000000ull;
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(0 - r[4].uw[0]);
            if (c)
                goto L111048;
        }
        r[1].ud[0] = 0xffffffffcf000000ull;
        f[0] = r[1].uw[0];
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L1110a8;
    L111048:
        word(call, call.sp() + 0xc) = r[2].uw[0];
        goto L111054;
    L111050:
        word(call, call.sp() + 0xc) = r[4].uw[0];
    L111054:
        r[6].ud[0] = sx(word(call, call.sp() + 0xc));
        r[2].ud[0] = 0x3fff0000;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] < r[6].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = 0x3fff0000;
            if (c)
                goto L11109c;
        }
        r[4].ud[0] = sx(word(call, call.sp() + 0x8));
        r[5].ud[0] = r[5].ud[0] | 0xffff;
    L111078:
        r[3].ud[0] = sx(r[6].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        r[6].ud[0] = r[3].ud[0] + 0;
        r[2].ud[0] = r[5].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x111078))
                return;
            goto L111078;
        }
        word(call, call.sp() + 0x8) = r[4].uw[0];
        word(call, call.sp() + 0xc) = r[3].uw[0];
    L11109c:
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1106a0, 0x1110a4)) // __pack_f
            return;
    L1110a4:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
    L1110a8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x110ff8, 0x111078, 0x1110a4);

    // fptoui(): it calls __unpack_f.
    DC_ROUTINE(0x111140, "fptoui", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111158: goto L111158;
        case 0x111170: goto L111170;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x10);
        word(call, call.sp() + 0x10) = f[12];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x111158)) // __unpack_f
            return;
    L111158:
        r[3].ud[0] = sx(word(call, call.sp()));
        r[2].ud[0] = r[3].ud[0] ^ 0x2;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
            if (c)
                goto L111170;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x4));
            if (c)
                goto L111178;
        }
    L111170:
        r[2].ud[0] = 0 + 0;
        goto L1111cc;
    L111178:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L1111cc;
        }
        r[2].ud[0] = r[3].ud[0] ^ 0x4;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = sx(word(call, call.sp() + 0x8));
            if (c)
                goto L11119c;
        }
        {
            const bool c = sd(r[4].ud[0]) < 0;
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (c)
            {
                if (call.checkpoint(32, 0x111170))
                    return;
                goto L111170;
            }
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 31 ? 1 : 0;
            goto L1111a8;
        }
    L11119c:
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L1111cc;
    L1111a8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1e;
            goto L1111c0;
        }
        r[3].ud[0] = sx(word(call, call.sp() + 0xc));
        r[2].ud[0] = sx(r[4].uw[0] - 0x1e);
        r[2].ud[0] = sx(r[3].uw[0] << (r[2].uw[0] & 31));
        goto L1111cc;
    L1111c0:
        r[3].ud[0] = sx(word(call, call.sp() + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] >> (r[2].uw[0] & 31));
    L1111cc:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x111140, 0x111158, 0x111170);

    // __negsf2(): it calls __unpack_f, __pack_f.
    DC_ROUTINE(0x1111d8, "__negsf2", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1111f0: goto L1111f0;
        case 0x111204: goto L111204;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x10);
        word(call, call.sp() + 0x10) = f[12];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x1111f0)) // __unpack_f
            return;
    L1111f0:
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = r[29].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        if (call.callGuest(8, 0x1106a0, 0x111204)) // __pack_f
            return;
    L111204:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1111d8, 0x1111f0, 0x111204);

    // __make_fp(): it calls __pack_f.
    DC_ROUTINE(0x111210, "__make_fp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111230: goto L111230;
        default: break;
        }
        call.open(0x20, saves);
        word(call, call.sp()) = r[4].uw[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x4) = r[5].uw[0];
        word(call, call.sp() + 0x8) = r[6].uw[0];
        word(call, call.sp() + 0xc) = r[7].uw[0];
        if (call.callGuest(8, 0x1106a0, 0x111230)) // __pack_f
            return;
    L111230:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x111210, 0x111230);

    // fptodp(): it calls __unpack_f, __make_dp.
    DC_ROUTINE(0x111240, "fptodp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111258: goto L111258;
        case 0x111274: goto L111274;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x10);
        word(call, call.sp() + 0x10) = f[12];
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1107b0, 0x111258)) // __unpack_f
            return;
    L111258:
        r[7].ud[0] = sx(word(call, call.sp() + 0xc));
        r[4].ud[0] = sx(word(call, call.sp()));
        r[7].ud[0] = r[7].ud[0] << 32;
        r[5].ud[0] = sx(word(call, call.sp() + 0x4));
        r[6].ud[0] = sx(word(call, call.sp() + 0x8));
        r[7].ud[0] = r[7].ud[0] >> 2;
        if (call.callGuest(8, 0x110618, 0x111274)) // __make_dp
            return;
    L111274:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x111240, 0x111258, 0x111274);

    // decode_uleb128(): a leaf (no calls).
    DC_ROUTINE(0x111280, "decode_uleb128", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x111298: goto L111298;
        default: break;
        }
        r[3].ud[0] = byte(call, r[4].uw[0]);
        r[7].ud[0] = 0 + 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[2].ud[0] = r[3].ud[0] & 0x80;
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = r[3].ud[0] & 0x7f;
            if (c)
                goto L1112b8;
        }
    L111298:
        r[3].ud[0] = byte(call, r[4].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x7);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[2].ud[0] = r[3].ud[0] & 0x7f;
        r[2].ud[0] = sx(r[2].uw[0] << (r[7].uw[0] & 31));
        r[3].ud[0] = r[3].ud[0] & 0x80;
        {
            const bool c = r[3].ud[0] != 0;
            r[6].ud[0] = r[6].ud[0] | r[2].ud[0];
            if (c)
            {
                if (call.checkpoint(32, 0x111298))
                    return;
                goto L111298;
            }
        }
    L1112b8:
        word(call, r[5].uw[0]) = r[6].uw[0];
        r[2].ud[0] = r[4].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x111280, 0x111298);

    // decode_sleb128(): a leaf (no calls).
    DC_ROUTINE(0x1112c8, "decode_sleb128", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1112d0: goto L1112d0;
        default: break;
        }
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
    L1112d0:
        r[6].ud[0] = byte(call, r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[2].ud[0] = r[6].ud[0] & 0x7f;
        r[3].ud[0] = r[6].ud[0] & 0x80;
        r[2].ud[0] = sx(r[2].uw[0] << (r[7].uw[0] & 31));
        r[8].ud[0] = r[8].ud[0] | r[2].ud[0];
        {
            const bool c = r[3].ud[0] != 0;
            r[7].ud[0] = sx(r[7].uw[0] + 0x7);
            if (c)
            {
                if (call.checkpoint(32, 0x1112d0))
                    return;
                goto L1112d0;
            }
        }
        r[2].ud[0] = r[7].ud[0] < 0x20 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[6].ud[0] & 0x40;
            if (c)
                goto L11130c;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L11130c;
        }
        r[2].ud[0] = sx(r[2].uw[0] << (r[7].uw[0] & 31));
        r[8].ud[0] = r[8].ud[0] | r[2].ud[0];
    L11130c:
        word(call, r[5].uw[0]) = r[8].uw[0];
        r[2].ud[0] = r[4].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x1112c8, 0x1112d0);

    // fde_merge(): a leaf (no calls).
    DC_ROUTINE(0x111318, "fde_merge", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1113b0: goto L1113b0;
        case 0x111370: goto L111370;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[24].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        {
            const bool c = r[24].ud[0] == 0;
            r[13].ud[0] = r[24].ud[0] + 0;
            if (c)
                goto L111400;
        }
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[4].ud[0] = sx(r[24].uw[0] << 2);
        r[25].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[15].ud[0] = r[25].ud[0] + 0;
        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
        r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[18].ud[0] = r[15].ud[0] + 0;
        r[10].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = sx(r[4].uw[0] + r[15].uw[0]);
        r[9].ud[0] = r[16].ud[0] + 0;
        r[11].ud[0] = sx(r[2].uw[0] + r[15].uw[0]);
    L111370:
        r[5].ud[0] = sx(r[5].uw[0] - 0x4);
        r[4].ud[0] = sx(r[4].uw[0] - 0x4);
        r[14].ud[0] = sx(word(call, r[5].uw[0]));
        {
            const bool c = r[9].ud[0] == 0;
            r[13].ud[0] = sx(r[13].uw[0] - 0x1);
            if (c)
                goto L1113e4;
        }
        r[3].ud[0] = sx(word(call, r[11].uw[0]));
        r[6].ud[0] = sx(word(call, r[14].uw[0] + 0x8));
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[2].ud[0] = sx(r[9].uw[0] << 2);
            if (c)
                goto L1113e4;
        }
        r[12].ud[0] = r[6].ud[0] + 0;
        r[8].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[10].uw[0] + r[25].uw[0]);
        r[6].ud[0] = sx(r[10].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
    L1113b0:
        r[7].ud[0] = sx(r[7].uw[0] - 0x4);
        r[6].ud[0] = sx(r[6].uw[0] - 0x4);
        r[11].ud[0] = sx(r[11].uw[0] - 0x4);
        word(call, r[8].uw[0]) = r[2].uw[0];
        r[10].ud[0] = sx(r[10].uw[0] - 0x4);
        r[9].ud[0] = sx(r[9].uw[0] - 0x1);
        {
            const bool c = r[9].ud[0] == 0;
            r[8].ud[0] = sx(r[8].uw[0] - 0x4);
            if (c)
                goto L1113e4;
        }
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[12].uw[0]);
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(word(call, r[6].uw[0]));
            if (call.checkpoint(32, 0x1113b0))
                return;
            goto L1113b0;
        }
    L1113e4:
        r[2].ud[0] = sx(r[9].uw[0] + r[13].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[15].uw[0]);
        {
            const bool c = r[13].ud[0] != 0;
            word(call, r[2].uw[0]) = r[14].uw[0];
            if (c)
            {
                if (call.checkpoint(32, 0x111370))
                    return;
                goto L111370;
            }
        }
        r[2].ud[0] = sx(r[16].uw[0] + r[24].uw[0]);
        word(call, r[17].uw[0] + 0x4) = r[2].uw[0];
    L111400:
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x111318, 0x1113b0, 0x111370);

    // end_fde_sort(): it calls abort, fde_split, fde_merge, free.
    DC_ROUTINE(0x111418, "end_fde_sort", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111444: goto L111444;
        case 0x111450: goto L111450;
        case 0x11146c: goto L11146c;
        case 0x111490: goto L111490;
        case 0x111480: goto L111480;
        case 0x111590: goto L111590;
        case 0x111560: goto L111560;
        case 0x111658: goto L111658;
        case 0x111660: goto L111660;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        {
            const bool c = r[16].ud[0] == r[5].ud[0];
            r[18].ud[0] = sx(r[17].uw[0] + 0x8);
            if (c)
                goto L111444;
        }
        if (call.callGuest(8, 0x1001a8, 0x111444)) // abort
            return;
    L111444:
        r[4].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x112138, 0x111450)) // fde_split
            return;
    L111450:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (r[2].ud[0] == r[16].ud[0])
        {
            r[13].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            goto L11146c;
        }
        if (call.callGuest(8, 0x1001a8, 0x11146c)) // abort
            return;
    L11146c:
        r[11].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        {
            const bool c = r[13].ud[0] == 0;
            r[14].ud[0] = r[13].ud[0] + 0;
            if (c)
                goto L111544;
        }
        r[15].ud[0] = r[13].ud[0] < 0x2 ? 1 : 0;
        r[4].ud[0] = sx(r[14].uw[0] - 0x1);
    L111480:
        r[10].ud[0] = sx(r[4].uw[0] << 1);
        r[14].ud[0] = r[4].ud[0] + 0;
        goto L111524;
    L111490:
        r[12].ud[0] = sx(r[3].uw[0] + 0x2);
        r[2].ud[0] = r[12].ud[0] < r[13].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[7].ud[0] = sx(r[4].uw[0] << 3);
            if (c)
                goto L1114e8;
        }
        r[8].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
        r[9].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        r[3].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x8));
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            if (c)
                goto L1114ec;
        }
        r[3].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[2].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[7].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
            if (c)
                goto L1114f0;
        }
        word(call, r[3].uw[0]) = r[9].uw[0];
        word(call, r[8].uw[0] + 0x8) = r[4].uw[0];
        r[4].ud[0] = r[12].ud[0] + 0;
        goto L111520;
    L1114e8:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
    L1114ec:
        r[7].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
    L1114f0:
        r[6].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
        r[4].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
        r[5].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        if (sd(r[2].ud[0]) <= 0)
            goto L111534;
        word(call, r[6].uw[0]) = r[4].uw[0];
        word(call, r[7].uw[0] + 0x4) = r[5].uw[0];
        r[4].ud[0] = sx(r[10].uw[0] + 0x1);
    L111520:
        r[10].ud[0] = sx(r[4].uw[0] << 1);
    L111524:
        r[2].ud[0] = sx(r[10].uw[0] + 0x1);
        r[2].ud[0] = r[2].ud[0] < r[13].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = r[10].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x111490))
                    return;
                goto L111490;
            }
        }
    L111534:
        {
            const bool c = r[14].ud[0] != 0;
            r[4].ud[0] = sx(r[14].uw[0] - 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x111480))
                    return;
                goto L111480;
            }
        }
        goto L111548;
    L111544:
        r[15].ud[0] = 1;
    L111548:
        {
            const bool c = r[15].ud[0] != 0;
            r[5].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L111650;
        }
        r[2].ud[0] = sx(r[13].uw[0] << 2);
        r[16].ud[0] = 1;
        r[14].ud[0] = sx(r[2].uw[0] + r[11].uw[0]);
        r[14].ud[0] = sx(r[14].uw[0] - 0x4);
    L111560:
        r[13].ud[0] = sx(r[13].uw[0] - 0x1);
        r[2].ud[0] = sx(word(call, r[11].uw[0]));
        r[3].ud[0] = sx(word(call, r[14].uw[0]));
        word(call, r[11].uw[0]) = r[3].uw[0];
        word(call, r[14].uw[0]) = r[2].uw[0];
        r[2].ud[0] = r[16].ud[0] < r[13].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = 0 + 0;
            if (c)
                goto L111640;
        }
        r[10].ud[0] = 0 + 0;
        r[15].ud[0] = r[13].ud[0] < 0x2 ? 1 : 0;
        r[12].ud[0] = sx(r[10].uw[0] + 0x2);
    L111590:
        r[2].ud[0] = r[12].ud[0] < r[13].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[7].ud[0] = sx(r[4].uw[0] << 3);
            if (c)
                goto L1115e8;
        }
        r[8].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
        r[9].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        r[3].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x8));
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            if (c)
                goto L1115ec;
        }
        r[3].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[2].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[7].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
            if (c)
                goto L1115f0;
        }
        word(call, r[3].uw[0]) = r[9].uw[0];
        word(call, r[8].uw[0] + 0x8) = r[4].uw[0];
        r[4].ud[0] = r[12].ud[0] + 0;
        goto L111620;
    L1115e8:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
    L1115ec:
        r[7].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
    L1115f0:
        r[6].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
        r[4].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
        r[5].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        if (sd(r[2].ud[0]) <= 0)
            goto L111644;
        word(call, r[6].uw[0]) = r[4].uw[0];
        word(call, r[7].uw[0] + 0x4) = r[5].uw[0];
        r[4].ud[0] = sx(r[10].uw[0] + 0x1);
    L111620:
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[10].ud[0] = r[3].ud[0] + 0;
        r[2].ud[0] = sx(r[10].uw[0] + 0x1);
        r[2].ud[0] = r[2].ud[0] < r[13].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[12].ud[0] = sx(r[10].uw[0] + 0x2);
            if (c)
            {
                if (call.checkpoint(32, 0x111590))
                    return;
                goto L111590;
            }
        }
        goto L111644;
    L111640:
        r[15].ud[0] = r[13].ud[0] < 0x2 ? 1 : 0;
    L111644:
        {
            const bool c = r[15].ud[0] == 0;
            r[14].ud[0] = sx(r[14].uw[0] - 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x111560))
                    return;
                goto L111560;
            }
        }
        r[5].ud[0] = r[18].ud[0] + 0;
    L111650:
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x111318, 0x111658)) // fde_merge
            return;
    L111658:
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        if (call.callGuest(8, 0x102818, 0x111660)) // free
            return;
    L111660:
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x111418, 0x111444, 0x111450, 0x11146c, 0x111490, 0x111480, 0x111590, 0x111560, 0x111658, 0x111660);

    // count_fdes(): a leaf (no calls).
    DC_ROUTINE(0x111680, "count_fdes", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x111698: goto L111698;
        default: break;
        }
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        {
            const bool c = r[5].ud[0] == 0;
            r[6].ud[0] = 0 + 0;
            if (c)
                goto L1116c0;
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        goto L1116a0;
    L111698:
        r[5].ud[0] = r[3].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
    L1116a0:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[6].uw[0] + 0x1);
            if (c)
                goto L1116b0;
        }
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        if (r[3].ud[0] != 0) r[6].ud[0] = r[2].ud[0];
    L1116b0:
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        {
            const bool c = r[3].ud[0] != 0;
            r[4].ud[0] = sx(r[2].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x111698))
                    return;
                goto L111698;
            }
        }
    L1116c0:
        r[2].ud[0] = r[6].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x111680, 0x111698);

    // add_fdes(): a leaf (no calls).
    DC_ROUTINE(0x1116c8, "add_fdes", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1116e0: goto L1116e0;
        default: break;
        }
        r[8].ud[0] = r[4].ud[0] + 0;
        r[11].ud[0] = r[5].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
        r[9].ud[0] = sx(word(call, r[6].uw[0]));
        {
            const bool c = r[2].ud[0] == 0;
            r[10].ud[0] = sx(word(call, r[7].uw[0]));
            if (c)
                goto L111744;
        }
    L1116e0:
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[8].uw[0]));
            goto L111734;
        }
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[8].uw[0]));
            goto L111734;
        }
        r[4].ud[0] = sx(word(call, r[11].uw[0] + 0x4));
        r[3].ud[0] = sx(word(call, r[11].uw[0]));
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        word(call, r[2].uw[0]) = r[8].uw[0];
        word(call, r[11].uw[0] + 0x4) = r[4].uw[0];
        r[3].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        r[4].ud[0] = sx(word(call, r[8].uw[0] + 0xc));
        r[5].ud[0] = r[3].ud[0] < r[9].ud[0] ? 1 : 0;
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        if (r[5].ud[0] != 0) r[9].ud[0] = r[3].ud[0];
        r[2].ud[0] = r[10].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0) r[10].ud[0] = r[4].ud[0];
        r[2].ud[0] = sx(word(call, r[8].uw[0]));
    L111734:
        r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        {
            const bool c = r[3].ud[0] != 0;
            r[8].ud[0] = sx(r[2].uw[0] + 0x4);
            if (c)
            {
                if (call.checkpoint(32, 0x1116e0))
                    return;
                goto L1116e0;
            }
        }
    L111744:
        word(call, r[6].uw[0]) = r[9].uw[0];
        word(call, r[7].uw[0]) = r[10].uw[0];
        return;
    }
    DC_RESUMES(0x1116c8, 0x1116e0);

    // frame_init(): it calls count_fdes, malloc, add_fdes, end_fde_sort.
    DC_ROUTINE(0x111750, "frame_init", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111794: goto L111794;
        case 0x111788: goto L111788;
        case 0x1117b0: goto L1117b0;
        case 0x1117c4: goto L1117c4;
        case 0x1117d0: goto L1117d0;
        case 0x111820: goto L111820;
        case 0x111810: goto L111810;
        case 0x11184c: goto L11184c;
        case 0x111858: goto L111858;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x50) = r[19].ud[0];
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[20].ud[0];
        dword(call, call.sp() + 0x40) = r[18].ud[0];
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = r[2].ud[0] + 0;
            if (c)
                goto L1117a8;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[2].ud[0] == 0;
            r[20].ud[0] = 0 + 0;
            if (c)
                goto L1117b4;
        }
    L111788:
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[16].ud[0] = sx(r[16].uw[0] + 0x4);
        if (call.callGuest(8, 0x111680, 0x111794)) // count_fdes
            return;
    L111794:
        r[3].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[3].ud[0] != 0;
            r[20].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x111788))
                    return;
                goto L111788;
            }
        }
        r[16].ud[0] = sx(r[20].uw[0] << 2);
        goto L1117b8;
    L1117a8:
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        if (call.callGuest(8, 0x111680, 0x1117b0)) // count_fdes
            return;
    L1117b0:
        r[20].ud[0] = r[2].ud[0] + 0;
    L1117b4:
        r[16].ud[0] = sx(r[20].uw[0] << 2);
    L1117b8:
        word(call, r[19].uw[0] + 0x10) = r[20].uw[0];
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1027f0, 0x1117c4)) // malloc
            return;
    L1117c4:
        word(call, call.sp()) = r[2].uw[0];
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1027f0, 0x1117d0)) // malloc
            return;
    L1117d0:
        r[3].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        word(call, call.sp() + 0x8) = r[2].uw[0];
        word(call, call.sp() + 0x10) = r[3].uw[0];
        word(call, call.sp() + 0x4) = 0;
        word(call, call.sp() + 0xc) = 0;
        {
            const bool c = r[4].ud[0] == 0;
            word(call, call.sp() + 0x14) = 0;
            if (c)
                goto L111838;
        }
        r[16].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[2].ud[0] == 0;
            r[18].ud[0] = sx(call.sp() + 0x10);
            if (c)
                goto L11184c;
        }
        r[17].ud[0] = sx(call.sp() + 0x14);
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
    L111810:
        r[5].ud[0] = r[29].ud[0] + 0;
        r[6].ud[0] = r[18].ud[0] + 0;
        r[7].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x1116c8, 0x111820)) // add_fdes
            return;
    L111820:
        r[16].ud[0] = sx(r[16].uw[0] + 0x4);
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[16].uw[0]));
            if (call.checkpoint(32, 0x111810))
                return;
            goto L111810;
        }
        r[5].ud[0] = r[20].ud[0] + 0;
        goto L111850;
    L111838:
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[5].ud[0] = r[29].ud[0] + 0;
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(call.sp() + 0x14);
        if (call.callGuest(8, 0x1116c8, 0x11184c)) // add_fdes
            return;
    L11184c:
        r[5].ud[0] = r[20].ud[0] + 0;
    L111850:
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111418, 0x111858)) // end_fde_sort
            return;
    L111858:
        r[4].ud[0] = sx(word(call, call.sp() + 0x10));
        r[3].ud[0] = sx(word(call, call.sp() + 0x14));
        word(call, r[19].uw[0] + 0xc) = r[2].uw[0];
        word(call, r[19].uw[0] + 0x4) = r[3].uw[0];
        word(call, r[19].uw[0]) = r[4].uw[0];
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        r[20].ud[0] = dword(call, call.sp() + 0x60);
        r[19].ud[0] = dword(call, call.sp() + 0x50);
        r[18].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x111750, 0x111794, 0x111788, 0x1117b0, 0x1117c4, 0x1117d0, 0x111820, 0x111810, 0x11184c, 0x111858);

    // find_fde(): it calls frame_init.
    DC_ROUTINE(0x111890, "find_fde", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1118cc: goto L1118cc;
        case 0x1118b0: goto L1118b0;
        case 0x1118fc: goto L1118fc;
        case 0x111918: goto L111918;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x2a0000;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[16].ud[0] = sx(word(call, 0x2a4f90));
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
    L1118b0:
        {
            const bool c = r[16].ud[0] == 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L111960;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[17].ud[0] < r[2].ud[0] ? 1 : 0;
            if (c)
                goto L1118d4;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x111750, 0x1118cc)) // frame_init
            return;
    L1118cc:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = r[17].ud[0] < r[2].ud[0] ? 1 : 0;
    L1118d4:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
            if (call.checkpoint(32, 0x1118b0))
                return;
            goto L1118b0;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[2].ud[0] = r[17].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[16].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
            if (call.checkpoint(32, 0x1118b0))
                return;
            goto L1118b0;
        }
        if (r[16].ud[0] != 0)
        {
            r[7].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
            goto L111904;
        }
        r[2].ud[0] = 0 + 0;
        goto L111960;
    L1118fc:
        r[2].ud[0] = r[3].ud[0] + 0;
        goto L111960;
    L111904:
        {
            const bool c = r[7].ud[0] == 0;
            r[8].ud[0] = 0 + 0;
            if (c)
                goto L11195c;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
        r[2].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
    L111918:
        r[6].ud[0] = sx(r[2].uw[0] >> 1);
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = r[17].ud[0] < r[5].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xc));
            goto L111940;
        }
        r[7].ud[0] = r[6].ud[0] + 0;
        goto L111950;
    L111940:
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = r[17].ud[0] < r[2].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[8].ud[0] = sx(r[6].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x1118fc))
                    return;
                goto L1118fc;
            }
        }
    L111950:
        r[2].ud[0] = r[8].ud[0] < r[7].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x111918))
                    return;
                goto L111918;
            }
        }
    L11195c:
        r[2].ud[0] = 0 + 0;
    L111960:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x111890, 0x1118cc, 0x1118b0, 0x1118fc, 0x111918);

    // extract_cie_info(): it calls strcmp, strlen, decode_uleb128, decode_sleb128.
    DC_ROUTINE(0x111978, "extract_cie_info", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1119b4: goto L1119b4;
        case 0x1119c8: goto L1119c8;
        case 0x1119e8: goto L1119e8;
        case 0x1119fc: goto L1119fc;
        case 0x111a20: goto L111a20;
        case 0x111a2c: goto L111a2c;
        case 0x111a58: goto L111a58;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[5].ud[0] = 0x290000;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[5].ud[0] = 0x297870;
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0xd);
        r[4].ud[0] = r[2].ud[0] + 0;
        word(call, r[17].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x105420, 0x1119b4)) // strcmp
            return;
    L1119b4:
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = 0x290000;
            if (c)
                goto L1119e0;
        }
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[5].ud[0] = 0x297878;
        if (call.callGuest(8, 0x105420, 0x1119c8)) // strcmp
            return;
    L1119c8:
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = 0x7a;
            if (c)
                goto L1119e0;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        {
            const bool c = r[3].ud[0] != r[4].ud[0];
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L111a64;
        }
    L1119e0:
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        if (call.callGuest(8, 0x105680, 0x1119e8)) // strlen
            return;
    L1119e8:
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[5].ud[0] = sx(r[16].uw[0] + 0x7878);
        r[18].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.callGuest(8, 0x105420, 0x1119fc)) // strcmp
            return;
    L1119fc:
        if (r[2].ud[0] != 0)
        {
            word(call, r[17].uw[0] + 0x4) = 0;
            goto L111a14;
        }
        r[2].ud[0] = bozo::lwl(call.ram, call.ctx, call.rt, (r[16].uw[0] + 0x3), r[2].ud[0]);
        r[2].ud[0] = bozo::lwr(call.ram, call.ctx, call.rt, r[16].uw[0], r[2].ud[0]);
        r[16].ud[0] = sx(r[18].uw[0] + 0x5);
        word(call, r[17].uw[0] + 0x4) = r[2].uw[0];
    L111a14:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        if (call.callGuest(8, 0x111280, 0x111a20)) // decode_uleb128
            return;
    L111a20:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = sx(r[17].uw[0] + 0xc);
        if (call.callGuest(8, 0x1112c8, 0x111a2c)) // decode_sleb128
            return;
    L111a2c:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = byte(call, r[16].uw[0]);
        r[4].ud[0] = 0x7a;
        word(call, r[17].uw[0] + 0x10) = r[3].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        {
            const bool c = r[2].ud[0] != r[4].ud[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            if (c)
                goto L111a60;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111280, 0x111a58)) // decode_uleb128
            return;
    L111a58:
        r[3].ud[0] = sx(word(call, call.sp()));
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L111a60:
        r[2].ud[0] = r[16].ud[0] + 0;
    L111a64:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x111978, 0x1119b4, 0x1119c8, 0x1119e8, 0x1119fc, 0x111a20, 0x111a2c, 0x111a58);

    // execute_cfa_insn(): it calls decode_uleb128, malloc, free, abort.
    DC_ROUTINE(0x111a80, "execute_cfa_insn", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111b90: goto L111b90;
        case 0x111b9c: goto L111b9c;
        case 0x111be0: goto L111be0;
        case 0x111c00: goto L111c00;
        case 0x111c0c: goto L111c0c;
        case 0x111c48: goto L111c48;
        case 0x111c54: goto L111c54;
        case 0x111c78: goto L111c78;
        case 0x111c94: goto L111c94;
        case 0x111cac: goto L111cac;
        case 0x111cb8: goto L111cb8;
        case 0x111d1c: goto L111d1c;
        case 0x111d6c: goto L111d6c;
        case 0x111d90: goto L111d90;
        case 0x111de4: goto L111de4;
        case 0x111dfc: goto L111dfc;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = byte(call, r[16].uw[0]);
        r[2].ud[0] = r[3].ud[0] & 0x40;
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            if (c)
                goto L111ac4;
        }
        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = r[3].ud[0] & 0x3f;
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        goto L111b5c;
    L111ac4:
        r[2].ud[0] = r[3].ud[0] & 0x80;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] & 0x3f;
            if (c)
                goto L111adc;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        goto L111b94;
    L111adc:
        r[2].ud[0] = r[3].ud[0] & 0xc0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = r[3].ud[0] & 0x3f;
            if (c)
                goto L111af8;
        }
        r[3].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0x4) = r[2].uw[0];
        byte(call, r[3].uw[0] + 0x29c) = static_cast<uint8_t>(0);
        goto L111dfc;
    L111af8:
        r[2].ud[0] = r[3].ud[0] < 0x2f ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L111df4;
        }
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x297880;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        switch (r[4].uw[0]) // a jump table
        {
        case 0x111dfc: goto L111dfc;
        case 0x111b1c: goto L111b1c;
        case 0x111b30: goto L111b30;
        case 0x111b40: goto L111b40;
        case 0x111b68: goto L111b68;
        case 0x111b84: goto L111b84;
        case 0x111bd4: goto L111bd4;
        case 0x111bf4: goto L111bf4;
        case 0x111ca4: goto L111ca4;
        case 0x111d0c: goto L111d0c;
        case 0x111c3c: goto L111c3c;
        case 0x111c6c: goto L111c6c;
        case 0x111c88: goto L111c88;
        case 0x111df4: goto L111df4;
        case 0x111d74: goto L111d74;
        case 0x111dd8: goto L111dd8;
        default: break;
        }
        call.callGuest(8, r[4].uw[0], 0);
        return;
    L111b1c:
        r[2].ud[0] = bozo::lwl(call.ram, call.ctx, call.rt, (r[16].uw[0] + 0x3), r[2].ud[0]);
        r[2].ud[0] = bozo::lwr(call.ram, call.ctx, call.rt, r[16].uw[0], r[2].ud[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x4);
        word(call, r[7].uw[0]) = r[2].uw[0];
        goto L111dfc;
    L111b30:
        r[3].ud[0] = byte(call, r[16].uw[0]);
        r[2].ud[0] = sx(word(call, r[7].uw[0]));
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        goto L111b78;
    L111b40:
        r[2].ud[0] = byte(call, r[16].uw[0] + 0x1);
        r[4].ud[0] = byte(call, r[16].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 8;
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x2);
        r[2].ud[0] = r[2].ud[0] & 0xffff;
    L111b5c:
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[7].uw[0]) = r[3].uw[0];
        goto L111dfc;
    L111b68:
        r[3].ud[0] = bozo::lwl(call.ram, call.ctx, call.rt, (r[16].uw[0] + 0x3), r[3].ud[0]);
        r[3].ud[0] = bozo::lwr(call.ram, call.ctx, call.rt, r[16].uw[0], r[3].ud[0]);
        r[2].ud[0] = sx(word(call, r[7].uw[0]));
        r[16].ud[0] = sx(r[16].uw[0] + 0x4);
    L111b78:
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[7].uw[0]) = r[2].uw[0];
        goto L111dfc;
    L111b84:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x111280, 0x111b90)) // decode_uleb128
            return;
    L111b90:
        r[4].ud[0] = r[2].ud[0] + 0;
    L111b94:
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111280, 0x111b9c)) // decode_uleb128
            return;
    L111b9c:
        r[4].ud[0] = sx(word(call, call.sp()));
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[6].ud[0] = 1;
        r[2].ud[0] = sx(word(call, call.sp() + 0x4));
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[5].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        byte(call, r[2].uw[0] + 0x29c) = static_cast<uint8_t>(r[6].uw[0]);
        word(call, call.sp()) = r[4].uw[0];
        r[2].ud[0] = r[4].ud[0] + 0;
        dword(call, r[3].uw[0] + 0x18) = r[2].ud[0];
        goto L111dfc;
    L111bd4:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x111280, 0x111be0)) // decode_uleb128
            return;
    L111be0:
        r[3].ud[0] = sx(word(call, call.sp() + 0x4));
        r[16].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        byte(call, r[3].uw[0] + 0x29c) = static_cast<uint8_t>(0);
        goto L111dfc;
    L111bf4:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x111280, 0x111c00)) // decode_uleb128
            return;
    L111c00:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x8;
        if (call.callGuest(8, 0x111280, 0x111c0c)) // decode_uleb128
            return;
    L111c0c:
        r[4].ud[0] = sx(word(call, call.sp() + 0x4));
        r[16].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = sx(word(call, call.sp() + 0x8));
        r[5].ud[0] = 2;
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[4].ud[0] = sx(r[17].uw[0] + r[4].uw[0]);
        r[3].ud[0] = r[3].ud[0] << 32;
        byte(call, r[4].uw[0] + 0x29c) = static_cast<uint8_t>(r[5].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[3].ud[0] = r[3].ud[0] >> 32;
        dword(call, r[2].uw[0] + 0x18) = r[3].ud[0];
        goto L111dfc;
    L111c3c:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x111280, 0x111c48)) // decode_uleb128
            return;
    L111c48:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111280, 0x111c54)) // decode_uleb128
            return;
    L111c54:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = half(call, call.sp() + 0x4);
        r[2].ud[0] = sx(word(call, call.sp()));
        half(call, r[17].uw[0] + 0x298) = static_cast<uint16_t>(r[3].uw[0]);
        dword(call, r[17].uw[0] + 0x8) = r[2].ud[0];
        goto L111dfc;
    L111c6c:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x4;
        if (call.callGuest(8, 0x111280, 0x111c78)) // decode_uleb128
            return;
    L111c78:
        r[3].ud[0] = half(call, call.sp() + 0x4);
        r[16].ud[0] = r[2].ud[0] + 0;
        half(call, r[17].uw[0] + 0x298) = static_cast<uint16_t>(r[3].uw[0]);
        goto L111dfc;
    L111c88:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111280, 0x111c94)) // decode_uleb128
            return;
    L111c94:
        r[3].ud[0] = sx(word(call, call.sp()));
        r[16].ud[0] = r[2].ud[0] + 0;
        dword(call, r[17].uw[0] + 0x8) = r[3].ud[0];
        goto L111dfc;
    L111ca4:
        r[4].ud[0] = 0x2f8;
        if (call.callGuest(8, 0x1027f0, 0x111cac)) // malloc
            return;
    L111cac:
        r[5].ud[0] = sx(r[17].uw[0] + 0x2e0);
        r[4].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = r[17].ud[0] + 0;
    L111cb8:
        r[6].ud[0] = dword(call, r[3].uw[0]);
        r[7].ud[0] = dword(call, r[3].uw[0] + 0x8);
        r[8].ud[0] = dword(call, r[3].uw[0] + 0x10);
        r[9].ud[0] = dword(call, r[3].uw[0] + 0x18);
        dword(call, r[4].uw[0]) = r[6].ud[0];
        dword(call, r[4].uw[0] + 0x8) = r[7].ud[0];
        dword(call, r[4].uw[0] + 0x10) = r[8].ud[0];
        dword(call, r[4].uw[0] + 0x18) = r[9].ud[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        if (r[3].ud[0] != r[5].ud[0])
        {
            if (call.checkpoint(32, 0x111cb8))
                return;
            goto L111cb8;
        }
        r[5].ud[0] = dword(call, r[3].uw[0]);
        r[6].ud[0] = dword(call, r[3].uw[0] + 0x8);
        r[7].ud[0] = dword(call, r[3].uw[0] + 0x10);
        dword(call, r[4].uw[0]) = r[5].ud[0];
        dword(call, r[4].uw[0] + 0x8) = r[6].ud[0];
        dword(call, r[4].uw[0] + 0x10) = r[7].ud[0];
        word(call, r[17].uw[0] + 0x2f0) = r[2].uw[0];
        goto L111dfc;
    L111d0c:
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x2f0));
        r[5].ud[0] = r[17].ud[0] + 0;
        r[2].ud[0] = sx(r[4].uw[0] + 0x2e0);
        r[6].ud[0] = r[4].ud[0] + 0;
    L111d1c:
        r[9].ud[0] = dword(call, r[6].uw[0]);
        r[3].ud[0] = dword(call, r[6].uw[0] + 0x8);
        r[7].ud[0] = dword(call, r[6].uw[0] + 0x10);
        r[8].ud[0] = dword(call, r[6].uw[0] + 0x18);
        dword(call, r[5].uw[0]) = r[9].ud[0];
        dword(call, r[5].uw[0] + 0x8) = r[3].ud[0];
        dword(call, r[5].uw[0] + 0x10) = r[7].ud[0];
        dword(call, r[5].uw[0] + 0x18) = r[8].ud[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (r[6].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x111d1c))
                return;
            goto L111d1c;
        }
        r[9].ud[0] = dword(call, r[6].uw[0]);
        r[2].ud[0] = dword(call, r[6].uw[0] + 0x8);
        r[3].ud[0] = dword(call, r[6].uw[0] + 0x10);
        dword(call, r[5].uw[0]) = r[9].ud[0];
        dword(call, r[5].uw[0] + 0x8) = r[2].ud[0];
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        if (call.callGuest(8, 0x102818, 0x111d6c)) // free
            return;
    L111d6c:
        r[2].ud[0] = r[16].ud[0] + 0;
        goto L111e00;
    L111d74:
        r[2].ud[0] = 0x10;
        r[4].ud[0] = 0x10;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        r[7].ud[0] = 0x10;
        r[9].ud[0] = sx(r[17].uw[0] + 0x29c);
        r[8].ud[0] = sx(r[17].uw[0] + 0x18);
    L111d90:
        r[2].ud[0] = sx(r[4].uw[0] - 0x10);
        r[6].ud[0] = sx(r[4].uw[0] + 0x1);
        r[5].ud[0] = sx(r[9].uw[0] + r[7].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = 1;
        r[4].ud[0] = sx(r[4].uw[0] << 3);
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[4].ud[0] = sx(r[8].uw[0] + r[4].uw[0]);
        r[2].ud[0] = r[2].ud[0] >> 32;
        word(call, call.sp() + 0x4) = r[6].uw[0];
        r[7].ud[0] = r[6].ud[0] + 0;
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[2].ud[0] = r[7].ud[0] < 0x20 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[7].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x111d90))
                    return;
                goto L111d90;
            }
        }
        r[2].ud[0] = r[16].ud[0] + 0;
        goto L111e00;
    L111dd8:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111280, 0x111de4)) // decode_uleb128
            return;
    L111de4:
        r[3].ud[0] = sx(word(call, call.sp()));
        r[16].ud[0] = r[2].ud[0] + 0;
        dword(call, r[17].uw[0] + 0x10) = r[3].ud[0];
        goto L111dfc;
    L111df4:
        if (call.callGuest(8, 0x1001a8, 0x111dfc)) // abort
            return;
    L111dfc:
        r[2].ud[0] = r[16].ud[0] + 0;
    L111e00:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x111a80, 0x111b90, 0x111b9c, 0x111be0, 0x111c00, 0x111c0c, 0x111c48, 0x111c54, 0x111c78, 0x111c94,
               0x111cac, 0x111cb8, 0x111d1c, 0x111d6c, 0x111d90, 0x111de4, 0x111dfc);

    // __register_frame_info(): a leaf (no calls).
    DC_ROUTINE(0x111e18, "__register_frame_info", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(word(call, 0x2a4f90));
        word(call, r[5].uw[0] + 0x8) = r[4].uw[0];
        word(call, r[5].uw[0] + 0x14) = r[3].uw[0];
        word(call, 0x2a4f90) = r[5].uw[0];
        word(call, r[5].uw[0] + 0x4) = 0;
        word(call, r[5].uw[0]) = 0;
        word(call, r[5].uw[0] + 0xc) = 0;
        word(call, r[5].uw[0] + 0x10) = 0;
        return;
    }

    // __register_frame(): it calls malloc.
    DC_ROUTINE(0x111e40, "__register_frame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111e58: goto L111e58;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = 0x18;
        if (call.callGuest(8, 0x1027f0, 0x111e58)) // malloc
            return;
    L111e58:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[5].ud[0] = r[2].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0x20);
        call.callGuest(8, 0x111e18, r[31].uw[0]); // __register_frame_info, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x111e40, 0x111e58);

    // __register_frame_info_table(): a leaf (no calls).
    DC_ROUTINE(0x111e70, "__register_frame_info_table", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x2a0000;
        r[2].ud[0] = sx(word(call, 0x2a4f90));
        word(call, r[5].uw[0] + 0xc) = r[4].uw[0];
        word(call, r[5].uw[0] + 0x14) = r[2].uw[0];
        word(call, 0x2a4f90) = r[5].uw[0];
        word(call, r[5].uw[0] + 0x8) = r[4].uw[0];
        word(call, r[5].uw[0] + 0x4) = 0;
        word(call, r[5].uw[0]) = 0;
        word(call, r[5].uw[0] + 0x10) = 0;
        return;
    }

    // __register_frame_table(): it calls malloc.
    DC_ROUTINE(0x111e98, "__register_frame_table", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111eb0: goto L111eb0;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = 0x18;
        if (call.callGuest(8, 0x1027f0, 0x111eb0)) // malloc
            return;
    L111eb0:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[5].ud[0] = r[2].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0x20);
        call.callGuest(8, 0x111e70, r[31].uw[0]); // __register_frame_info_table, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x111e98, 0x111eb0);

    // __deregister_frame_info(): it calls free.
    DC_ROUTINE(0x111ec8, "__deregister_frame_info", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x111f0c: goto L111f0c;
        case 0x111ee8: goto L111ee8;
        default: break;
        }
        r[2].ud[0] = 0x2a0000;
        r[29].ud[0] = sx(call.sp() + 0xffffffe0);
        r[3].ud[0] = sx(word(call, 0x2a4f90));
        r[5].ud[0] = 0x2a4f90;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            dword(call, call.sp()) = r[16].ud[0];
            if (c)
                goto L111f1c;
        }
    L111ee8:
        r[16].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        {
            const bool c = r[2].ud[0] != r[4].ud[0];
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
            if (c)
                goto L111f14;
        }
        r[3].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[3].ud[0] == 0;
            word(call, r[5].uw[0]) = r[2].uw[0];
            if (c)
                goto L111f2c;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
        if (call.callGuest(8, 0x102818, 0x111f0c)) // free
            return;
    L111f0c:
        r[2].ud[0] = r[16].ud[0] + 0;
        goto L111f30;
    L111f14:
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = sx(r[16].uw[0] + 0x14);
            if (c)
            {
                if (call.checkpoint(32, 0x111ee8))
                    return;
                goto L111ee8;
            }
        }
    L111f1c:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x20);
        call.callGuest(8, 0x1001a8, r[31].uw[0]); // abort, a tail call (it returns to the caller)
        return;
    L111f2c:
        r[2].ud[0] = r[16].ud[0] + 0;
    L111f30:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x20);
        return;
    }
    DC_RESUMES(0x111ec8, 0x111f0c, 0x111ee8);

    // __deregister_frame(): it calls __deregister_frame_info.
    DC_ROUTINE(0x111f40, "__deregister_frame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111f50: goto L111f50;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x111ec8, 0x111f50)) // __deregister_frame_info
            return;
    L111f50:
        r[31].ud[0] = dword(call, call.sp());
        r[4].ud[0] = r[2].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0x10); bozo_tail_call(call.ram, call.ctx, call.rt, 0x102818); return;
    }
    DC_RESUMES(0x111f40, 0x111f50);

    // __frame_state_for(): it calls find_fde, extract_cie_info, memset, execute_cfa_insn, decode_uleb128.
    DC_ROUTINE(0x111f60, "__frame_state_for", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x111f94: goto L111f94;
        case 0x111fa8: goto L111fa8;
        case 0x111fcc: goto L111fcc;
        case 0x112018: goto L112018;
        case 0x112008: goto L112008;
        case 0x112058: goto L112058;
        case 0x1120a0: goto L1120a0;
        case 0x112090: goto L112090;
        case 0x1120c4: goto L1120c4;
        default: break;
        }
        call.open(0x3c0, saves);
        dword(call, call.sp() + 0x390) = r[22].ud[0];
        dword(call, call.sp() + 0x3a0) = r[23].ud[0];
        r[22].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x350) = r[18].ud[0];
        r[23].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x3b0) = r[31].ud[0];
        dword(call, call.sp() + 0x380) = r[21].ud[0];
        dword(call, call.sp() + 0x370) = r[20].ud[0];
        dword(call, call.sp() + 0x360) = r[19].ud[0];
        dword(call, call.sp() + 0x340) = r[17].ud[0];
        dword(call, call.sp() + 0x330) = r[16].ud[0];
        if (call.callGuest(8, 0x111890, 0x111f94)) // find_fde
            return;
    L111f94:
        r[18].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[18].ud[0] == 0;
            r[4].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L111fb4;
        }
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x111978, 0x111fa8)) // extract_cie_info
            return;
    L111fa8:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[16].ud[0] != 0;
            r[20].ud[0] = sx(call.sp() + 0x20);
            if (c)
                goto L111fbc;
        }
    L111fb4:
        r[2].ud[0] = 0 + 0;
        goto L11210c;
    L111fbc:
        r[5].ud[0] = 0 + 0;
        r[4].ud[0] = r[20].ud[0] + 0;
        r[6].ud[0] = 0x2f8;
        if (call.callGuest(8, 0x103568, 0x111fcc)) // memset
            return;
    L111fcc:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[4].ud[0] = half(call, call.sp() + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x4);
        r[5].ud[0] = sx(word(call, call.sp() + 0x4));
        half(call, call.sp() + 0x2ba) = static_cast<uint16_t>(r[4].uw[0]);
        r[3].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] + 0x4);
        r[2].ud[0] = r[16].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            word(call, call.sp() + 0x24) = r[5].uw[0];
            if (c)
                goto L112030;
        }
        r[19].ud[0] = sx(r[18].uw[0] + 0x10);
        r[21].ud[0] = sx(call.sp() + 0x300);
        r[4].ud[0] = r[16].ud[0] + 0;
    L112008:
        r[5].ud[0] = r[20].ud[0] + 0;
        r[6].ud[0] = r[29].ud[0] + 0;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x111a80, 0x112018)) // execute_cfa_insn
            return;
    L112018:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = r[16].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x112008))
                    return;
                goto L112008;
            }
        }
        r[4].ud[0] = sx(word(call, call.sp()));
        goto L11203c;
    L112030:
        r[19].ud[0] = sx(r[18].uw[0] + 0x10);
        r[21].ud[0] = sx(call.sp() + 0x300);
        r[4].ud[0] = sx(word(call, call.sp()));
    L11203c:
        r[3].ud[0] = 0x7a;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        {
            const bool c = r[2].ud[0] != r[3].ud[0];
            r[16].ud[0] = r[19].ud[0] + 0;
            if (c)
                goto L112060;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = sx(call.sp() + 0x320);
        if (call.callGuest(8, 0x111280, 0x112058)) // decode_uleb128
            return;
    L112058:
        r[3].ud[0] = sx(word(call, call.sp() + 0x320));
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L112060:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[5].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x4);
        r[2].ud[0] = r[16].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            word(call, call.sp() + 0x324) = r[5].uw[0];
            if (c)
                goto L1120bc;
        }
        r[2].ud[0] = r[22].ud[0] < r[5].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[20].ud[0] + 0;
            if (c)
                goto L1120c0;
        }
        r[18].ud[0] = sx(call.sp() + 0x324);
        r[4].ud[0] = r[16].ud[0] + 0;
    L112090:
        r[5].ud[0] = r[20].ud[0] + 0;
        r[6].ud[0] = r[29].ud[0] + 0;
        r[7].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x111a80, 0x1120a0)) // execute_cfa_insn
            return;
    L1120a0:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = r[16].ud[0] < r[17].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(word(call, call.sp() + 0x324));
            if (c)
                goto L1120bc;
        }
        r[2].ud[0] = r[22].ud[0] < r[2].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x112090))
                    return;
                goto L112090;
            }
        }
    L1120bc:
        r[4].ud[0] = r[20].ud[0] + 0;
    L1120c0:
        r[2].ud[0] = r[23].ud[0] + 0;
    L1120c4:
        r[3].ud[0] = dword(call, r[4].uw[0]);
        r[5].ud[0] = dword(call, r[4].uw[0] + 0x8);
        r[6].ud[0] = dword(call, r[4].uw[0] + 0x10);
        r[7].ud[0] = dword(call, r[4].uw[0] + 0x18);
        dword(call, r[2].uw[0]) = r[3].ud[0];
        dword(call, r[2].uw[0] + 0x8) = r[5].ud[0];
        dword(call, r[2].uw[0] + 0x10) = r[6].ud[0];
        dword(call, r[2].uw[0] + 0x18) = r[7].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        r[2].ud[0] = sx(r[2].uw[0] + 0x20);
        if (r[4].ud[0] != r[21].ud[0])
        {
            if (call.checkpoint(32, 0x1120c4))
                return;
            goto L1120c4;
        }
        r[3].ud[0] = dword(call, r[4].uw[0]);
        r[5].ud[0] = dword(call, r[4].uw[0] + 0x8);
        dword(call, r[2].uw[0]) = r[3].ud[0];
        dword(call, r[2].uw[0] + 0x8) = r[5].ud[0];
        r[2].ud[0] = r[23].ud[0] + 0;
    L11210c:
        r[31].ud[0] = dword(call, call.sp() + 0x3b0);
        r[23].ud[0] = dword(call, call.sp() + 0x3a0);
        r[22].ud[0] = dword(call, call.sp() + 0x390);
        r[21].ud[0] = dword(call, call.sp() + 0x380);
        r[20].ud[0] = dword(call, call.sp() + 0x370);
        r[19].ud[0] = dword(call, call.sp() + 0x360);
        r[18].ud[0] = dword(call, call.sp() + 0x350);
        r[17].ud[0] = dword(call, call.sp() + 0x340);
        r[16].ud[0] = dword(call, call.sp() + 0x330);
        goto out;
    out:
        call.close(0x3c0, saves);
    }
    DC_RESUMES(0x111f60, 0x111f94, 0x111fa8, 0x111fcc, 0x112018, 0x112008, 0x112058, 0x1120a0, 0x112090, 0x1120c4);

    // fde_split(): a leaf (no calls).
    DC_ROUTINE(0x112138, "fde_split", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1121c8: goto L1121c8;
        case 0x112188: goto L112188;
        case 0x112268: goto L112268;
        default: break;
        }
        call.open(0x40, saves);
        r[15].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[30].ud[0];
        r[4].ud[0] = 0xffffffffffff0000ull;
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[30].ud[0] = r[29].ud[0] + 0;
        r[12].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = r[4].ud[0] | 0xffff;
        r[24].ud[0] = sx(word(call, r[15].uw[0] + 0x4));
        r[9].ud[0] = 0 + 0;
        r[2].ud[0] = sx(r[24].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] >> 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0xf);
        r[2].ud[0] = sx(r[2].uw[0] >> 4);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[29].ud[0] = sx(call.sp() - r[2].uw[0]);
        {
            const bool c = r[24].ud[0] == 0;
            r[16].ud[0] = r[29].ud[0] + 0;
            if (c)
                goto L112254;
        }
        r[13].ud[0] = 0xffffffffffff0000ull;
        r[13].ud[0] = r[13].ud[0] | 0xffff;
    L112188:
        r[8].ud[0] = r[4].ud[0] + 0;
        {
            const bool c = r[8].ud[0] == r[13].ud[0];
            r[11].ud[0] = sx(r[9].uw[0] << 2);
            if (c)
                goto L112234;
        }
        r[7].ud[0] = sx(word(call, r[15].uw[0]));
        r[6].ud[0] = sx(r[8].uw[0] << 2);
        r[2].ud[0] = sx(r[11].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[25].ud[0] = r[11].ud[0] + 0;
            if (c)
                goto L112234;
        }
        r[14].ud[0] = sx(word(call, r[12].uw[0]));
        r[10].ud[0] = sx(r[9].uw[0] + 0x1);
    L1121c8:
        r[4].ud[0] = sx(word(call, r[12].uw[0] + 0x4));
        r[2].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[3].ud[0] = sx(r[16].uw[0] + r[6].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[8].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[14].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        word(call, r[2].uw[0]) = r[5].uw[0];
        word(call, r[12].uw[0] + 0x4) = r[4].uw[0];
        r[7].ud[0] = sx(word(call, r[15].uw[0]));
        r[2].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        {
            const bool c = r[8].ud[0] == r[13].ud[0];
            word(call, r[2].uw[0]) = 0;
            if (c)
                goto L112238;
        }
        r[2].ud[0] = sx(r[8].uw[0] << 2);
        r[3].ud[0] = sx(r[25].uw[0] + r[7].uw[0]);
        r[6].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        {
            const bool c = sd(r[3].ud[0]) < 0;
            r[4].ud[0] = r[9].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x1121c8))
                    return;
                goto L1121c8;
            }
        }
        r[3].ud[0] = sx(r[16].uw[0] + r[11].uw[0]);
        goto L112240;
    L112234:
        r[10].ud[0] = sx(r[9].uw[0] + 0x1);
    L112238:
        r[4].ud[0] = r[9].ud[0] + 0;
        r[3].ud[0] = sx(r[16].uw[0] + r[11].uw[0]);
    L112240:
        r[9].ud[0] = r[10].ud[0] + 0;
        r[2].ud[0] = r[9].ud[0] < r[24].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            word(call, r[3].uw[0]) = r[8].uw[0];
            if (c)
            {
                if (call.checkpoint(32, 0x112188))
                    return;
                goto L112188;
            }
        }
        r[9].ud[0] = 0 + 0;
    L112254:
        {
            const bool c = r[24].ud[0] == 0;
            r[8].ud[0] = 0 + 0;
            if (c)
                goto L112294;
        }
        r[7].ud[0] = sx(word(call, r[15].uw[0]));
        r[2].ud[0] = sx(r[9].uw[0] << 2);
    L112268:
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = sx(r[8].uw[0] << 2);
            if (c)
                goto L112284;
        }
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        word(call, r[2].uw[0]) = r[3].uw[0];
    L112284:
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        r[2].ud[0] = r[9].ud[0] < r[24].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[9].uw[0] << 2);
            if (c)
            {
                if (call.checkpoint(32, 0x112268))
                    return;
                goto L112268;
            }
        }
    L112294:
        word(call, r[15].uw[0] + 0x4) = r[8].uw[0];
        r[29].ud[0] = r[30].ud[0] + 0;
        r[30].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x112138, 0x1121c8, 0x112188, 0x112268);

    // sceGsSetDefDBuff(): it calls sceGsGetGParam, sceGsSetDefDrawEnv, sceGsSetDefClear, sceGszbufaddr.
    DC_ROUTINE(0x112c08, "sceGsSetDefDBuff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x112c64: goto L112c64;
        case 0x112cc4: goto L112cc4;
        case 0x112ce0: goto L112ce0;
        case 0x112d28: goto L112d28;
        case 0x112d58: goto L112d58;
        case 0x112dfc: goto L112dfc;
        default: break;
        }
        call.open(0xd0, saves);
        r[5].ud[0] = sx(r[5].uw[0] << 16);
        dword(call, call.sp() + 0x30) = r[16].ud[0];
        r[8].ud[0] = sx(r[8].uw[0] << 16);
        dword(call, call.sp() + 0xb0) = r[30].ud[0];
        r[16].ud[0] = sx(r[9].uw[0] << 16);
        dword(call, call.sp() + 0xa0) = r[23].ud[0];
        r[10].ud[0] = sx(r[10].uw[0] << 16);
        dword(call, call.sp() + 0x90) = r[22].ud[0];
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 16));
        dword(call, call.sp() + 0x80) = r[21].ud[0];
        r[22].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        dword(call, call.sp() + 0x50) = r[18].ud[0];
        r[21].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 16));
        dword(call, call.sp() + 0x40) = r[17].ud[0];
        r[18].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[20].ud[0];
        r[23].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[10].uw[0]) >> 16));
        dword(call, call.sp() + 0x60) = r[19].ud[0];
        r[17].ud[0] = sx(r[6].uw[0] << 16);
        dword(call, call.sp() + 0xc0) = r[31].ud[0];
        r[30].ud[0] = sx(r[7].uw[0] << 16);
        if (call.callGuest(8, 0x1123c0, 0x112c64)) // sceGsGetGParam
            return;
    L112c64:
        r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 16));
        r[20].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 16));
        word(call, call.sp() + 0x20) = r[2].uw[0];
        r[4].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = r[22].ud[0] + 0;
        r[6].ud[0] = r[19].ud[0] + 0;
        r[7].ud[0] = r[20].ud[0] + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[4].ud[0] = sx(r[18].uw[0] + 0x28);
        r[5].ud[0] = r[22].ud[0] + 0;
        r[6].ud[0] = r[19].ud[0] + 0;
        r[7].ud[0] = r[20].ud[0] + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[4].ud[0] = sx(r[18].uw[0] + 0x60);
        r[5].ud[0] = r[22].ud[0] + 0;
        r[6].ud[0] = r[19].ud[0] + 0;
        r[7].ud[0] = r[20].ud[0] + 0;
        r[8].ud[0] = r[21].ud[0] + 0;
        r[9].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x112830, 0x112cc4)) // sceGsSetDefDrawEnv
            return;
    L112cc4:
        r[9].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = sx(r[18].uw[0] + 0x150);
        r[5].ud[0] = r[22].ud[0] + 0;
        r[6].ud[0] = r[19].ud[0] + 0;
        r[7].ud[0] = r[20].ud[0] + 0;
        r[8].ud[0] = r[21].ud[0] + 0;
        if (call.callGuest(8, 0x112830, 0x112ce0)) // sceGsSetDefDrawEnv
            return;
    L112ce0:
        {
            const bool c = r[23].ud[0] == 0;
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 17));
            if (c)
                goto L112d58;
        }
        r[16].ud[0] = 0x800;
        r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 17));
        word(call, call.sp()) = 0;
        r[17].ud[0] = sx(r[16].uw[0] - r[17].uw[0]);
        word(call, call.sp() + 0x8) = 0;
        r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
        r[4].ud[0] = sx(r[18].uw[0] + 0xe0);
        word(call, call.sp() + 0x10) = 0;
        r[5].ud[0] = r[21].ud[0] + 0;
        r[6].ud[0] = r[16].ud[0] + 0;
        r[7].ud[0] = r[17].ud[0] + 0;
        r[8].ud[0] = r[19].ud[0] + 0;
        r[9].ud[0] = r[20].ud[0] + 0;
        r[10].ud[0] = 0 + 0;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x112a18, 0x112d28)) // sceGsSetDefClear
            return;
    L112d28:
        r[5].ud[0] = r[21].ud[0] + 0;
        r[6].ud[0] = r[16].ud[0] + 0;
        r[7].ud[0] = r[17].ud[0] + 0;
        word(call, call.sp()) = 0;
        word(call, call.sp() + 0x8) = 0;
        r[4].ud[0] = sx(r[18].uw[0] + 0x1d0);
        word(call, call.sp() + 0x10) = 0;
        r[8].ud[0] = r[19].ud[0] + 0;
        r[9].ud[0] = r[20].ud[0] + 0;
        r[10].ud[0] = 0 + 0;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x112a18, 0x112d58)) // sceGsSetDefClear
            return;
    L112d58:
        r[2] = bozo::mmi::por({}, {});
        r[9].ud[0] = 0xe;
        sq(call.ram, (r[18].uw[0] + 0x50), &r[2]);
        r[5].ud[0] = sx(0xffff8000);
        sq(call.ram, (r[18].uw[0] + 0x140), &r[2]);
        r[3].ud[0] = 8;
        r[4].ud[0] = dword(call, r[18].uw[0] + 0x50);
        r[2].ud[0] = 8;
        r[6].ud[0] = dword(call, r[18].uw[0] + 0x140);
        if (r[23].ud[0] != 0) r[2].ud[0] = r[9].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[5].ud[0];
        if (r[23].ud[0] != 0) r[3].ud[0] = r[9].ud[0];
        r[6].ud[0] = r[6].ud[0] & r[5].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[6].ud[0] = r[6].ud[0] | r[3].ud[0];
        r[2].ud[0] = 0x8000;
        r[7].ud[0] = dword(call, r[18].uw[0] + 0x58);
        r[6].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[8].ud[0] = dword(call, r[18].uw[0] + 0x148);
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[3].ud[0] = sx(0xffffffff);
        r[3].ud[0] = r[3].ud[0] >> 4;
        r[5].ud[0] = sx(0xfffffff0);
        r[2].ud[0] = 0x8000;
        r[2].ud[0] = r[2].ud[0] << 45;
        r[6].ud[0] = r[6].ud[0] & r[3].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[8].ud[0] = r[8].ud[0] & r[5].ud[0];
        r[7].ud[0] = r[7].ud[0] & r[5].ud[0];
        r[6].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[8].ud[0] = r[8].ud[0] | r[9].ud[0];
        r[7].ud[0] = r[7].ud[0] | r[9].ud[0];
        dword(call, r[18].uw[0] + 0x50) = r[4].ud[0];
        dword(call, r[18].uw[0] + 0x140) = r[6].ud[0];
        r[4].ud[0] = r[22].ud[0] + 0;
        dword(call, r[18].uw[0] + 0x58) = r[7].ud[0];
        r[5].ud[0] = r[19].ud[0] + 0;
        r[6].ud[0] = r[20].ud[0] + 0;
        dword(call, r[18].uw[0] + 0x148) = r[8].ud[0];
        if (call.callGuest(8, 0x112768, 0x112dfc)) // sceGszbufaddr
            return;
    L112dfc:
        r[3].ud[0] = sx(word(call, call.sp() + 0x20));
        r[6].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = 1;
        r[4].ud[0] = r[4].ud[0] << 32;
        r[4].ud[0] = r[4].ud[0] | 0x1;
        r[2].ud[0] = dword(call, r[3].uw[0]);
        r[3].ud[0] = 0xffff;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        {
            const bool c = r[2].ud[0] == r[4].ud[0];
            r[3].ud[0] = sx(word(call, call.sp() + 0x20));
            if (c)
                goto L112e38;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[31].ud[0] = dword(call, call.sp() + 0xc0);
            if (c)
                goto L112e74;
        }
    L112e38:
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
        r[4].ud[0] = dword(call, r[18].uw[0] + 0x38);
        r[3].ud[0] = dword(call, r[18].uw[0] + 0x60);
        r[2].ud[0] = sx(r[6].uw[0] << 16);
        r[5].ud[0] = sx(0xfffffe00);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 16));
        r[3].ud[0] = r[3].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] & 0x1ff;
        r[4].ud[0] = r[4].ud[0] & r[5].ud[0];
        r[6].ud[0] = r[6].ud[0] & 0x1ff;
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[6].ud[0];
        dword(call, r[18].uw[0] + 0x60) = r[3].ud[0];
        dword(call, r[18].uw[0] + 0x38) = r[4].ud[0];
        r[31].ud[0] = dword(call, call.sp() + 0xc0);
    L112e74:
        r[30].ud[0] = dword(call, call.sp() + 0xb0);
        r[23].ud[0] = dword(call, call.sp() + 0xa0);
        r[22].ud[0] = dword(call, call.sp() + 0x90);
        r[21].ud[0] = dword(call, call.sp() + 0x80);
        r[20].ud[0] = dword(call, call.sp() + 0x70);
        r[19].ud[0] = dword(call, call.sp() + 0x60);
        r[18].ud[0] = dword(call, call.sp() + 0x50);
        r[17].ud[0] = dword(call, call.sp() + 0x40);
        r[16].ud[0] = dword(call, call.sp() + 0x30);
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x112c08, 0x112c64, 0x112cc4, 0x112ce0, 0x112d28, 0x112d58, 0x112dfc);
}
