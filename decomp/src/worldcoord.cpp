// An event's world coordinates: a script (`_SET_WORLD_COORD`) places its positions relative to a point and a turn,
// kept at 0x1D3EEE0 (the point, its turn, the matrix to the world and its inverse); GetWorldPos/GetLocalPos map a
// position through them once set. Whether they are set left guest RAM for the native world (world.h:
// worldCoordSet), so every routine that reads or writes it is here, written register by register and resumable at
// each call. The coordinates themselves stay in guest RAM.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kCopyVector = 0x121830, kUnitMatrix = 0x1218a8, kRotMatrixY = 0x121a98;
        constexpr uint32_t kInversMatrix = 0x1216c8, kApplyMatrix = 0x121588, kGetStackFloat = 0x18a3a0;
        constexpr uint32_t kSetWorldCoord = 0x18b360, kRun = 0x23de70;
        constexpr uint32_t kHi = 0x1d40000; // lui of the coordinates' block
        // The block (0x1D3EEE0): the point (xyz, w 1), the turn (y in its second word), the world matrix and its
        // inverse, and a copy of the point.
        constexpr uint32_t kPoint = 0x1d3eee0, kTurn = 0x1d3eef0, kMatrix = 0x1d3ef00, kPointCopy = 0x1d3ef30;
        constexpr uint32_t kInverse = 0x1d3ef40;
        constexpr uint32_t kOne = 0x3f800000;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // void SetWorldCoord(float *point, float *turn): the point and turn kept, the world matrix made (a unit matrix
    // turned by the turn's y), the point copied, the inverse made; the coordinates set.
    DC_ROUTINE(0x18b360, "SetWorldCoord__FPfPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b388: goto point;
        case 0x18b3a8: goto turn;
        case 0x18b3c0: goto unit;
        case 0x18b3e0: goto turned;
        case 0x18b3f8: goto copied;
        case 0x18b410: goto inverse;
        default: break;
        }
        call.open(0x20, saves);
        r[3] = r[4];
        r[16] = r[5];
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kPoint);
        r[5] = r[3];
        if (call.callGuest(8, kCopyVector, 0x18b388))
            return;
    point:
        r[2].ud[0] = kOne;
        r[1].ud[0] = kHi;
        word(call, kPoint + 0xc) = kOne;
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kTurn);
        r[5] = r[16];
        if (call.callGuest(8, kCopyVector, 0x18b3a8))
            return;
    turn:
        r[1].ud[0] = kHi;
        word(call, kTurn + 0xc) = 0;
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kMatrix);
        if (call.callGuest(8, kUnitMatrix, 0x18b3c0))
            return;
    unit:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kMatrix);
        r[2].ud[0] = kHi;
        r[5].ud[0] = sx(kMatrix);
        r[1].ud[0] = kHi;
        fu[12] = word(call, kTurn + 4);
        if (call.callGuest(8, kRotMatrixY, 0x18b3e0))
            return;
    turned:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kPointCopy);
        r[2].ud[0] = kHi;
        r[5].ud[0] = sx(kPoint);
        if (call.callGuest(8, kCopyVector, 0x18b3f8))
            return;
    copied:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kInverse);
        r[2].ud[0] = kHi;
        r[5].ud[0] = sx(kMatrix);
        if (call.callGuest(8, kInversMatrix, 0x18b410))
            return;
    inverse:
        r[3].ud[0] = 1;
        world().worldCoordSet = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b360, 0x18b388, 0x18b3a8, 0x18b3c0, 0x18b3e0, 0x18b3f8, 0x18b410);

    namespace
    {
        // GetWorldPos and GetLocalPos: out = in, or (once the coordinates are set) the matrix applied to in, its w
        // made 1 first. a2 keeps `in`.
        void mapped(const Call &call, uint32_t matrix, uint32_t copied, uint32_t applied)
        {
            auto &r = call.ctx->r;
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
            if (call.from == copied || call.from == applied)
            {
                call.close(0x10, saves);
                return;
            }
            call.open(0x10, saves);
            r[6] = r[5];
            r[2].ud[0] = sx(static_cast<uint32_t>(world().worldCoordSet));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, kCopyVector, copied))
                    return;
            }
            else
            {
                r[2].ud[0] = kOne;
                word(call, r[6].uw[0] + 0xc) = kOne;
                r[2].ud[0] = kHi;
                r[5].ud[0] = sx(matrix);
                if (call.callGuest(8, kApplyMatrix, applied))
                    return;
            }
            call.close(0x10, saves);
        }
    }

    // void GetWorldPos(float *out, float *in): a position in the coordinates, in the world.
    DC_ROUTINE(0x18b430, "GetWorldPos__FPfPf", calls, none)
    {
        mapped(call, kMatrix, 0x18b450, 0x18b470);
    }
    DC_RESUMES(0x18b430, 0x18b450, 0x18b470);

    // void GetLocalPos(float *out, float *in): a world position, in the coordinates.
    DC_ROUTINE(0x18b510, "GetLocalPos__FPfPf", calls, none)
    {
        mapped(call, kInverse, 0x18b530, 0x18b550);
    }
    DC_RESUMES(0x18b510, 0x18b530, 0x18b550);

    // int _SET_WORLD_COORD(RS_STACKDATA *args, int count): the script's command. Six floats (the point's xyz, the
    // turn's xyz) set the coordinates (SetWorldCoord); any other count clears them (the point and turn zero, both
    // matrices unit). 1. The args pointer moves on in v1, which GetStackFloat leaves alone.
    DC_ROUTINE(0x18bc30, "_SET_WORLD_COORD__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        static constexpr uint32_t kLabel[6] = {0x18bc50, 0x18bc68, 0x18bc80, 0x18bca4, 0x18bcbc, 0x18bcd0};
        static constexpr uint32_t kDest[6] = {kPoint, kPoint + 4, kPoint + 8, kTurn, kTurn + 4, kTurn + 8};
        int i = 0;
        switch (call.from)
        {
        case 0x18bc50: i = 0; goto got;
        case 0x18bc68: i = 1; goto got;
        case 0x18bc80: i = 2; goto got;
        case 0x18bca4: i = 3; goto got;
        case 0x18bcbc: i = 4; goto got;
        case 0x18bcd0: i = 5; goto got;
        case 0x18bcf8: goto end;
        case 0x18bd40: goto unit;
        case 0x18bd50: goto inverse;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 6;
        if (r[5].ud[0] != r[2].ud[0])
            goto clear;
        r[3].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, kGetStackFloat, kLabel[0]))
            return;
        for (;;)
        {
        got:
            r[1].ud[0] = kHi;
            word(call, kDest[i]) = fu[0];
            if (i == 2)
            {
                r[2].ud[0] = kOne;
                r[1].ud[0] = kHi;
                word(call, kPoint + 0xc) = kOne;
            }
            if (i == 5)
                break;
            r[4] = r[3];
            if (i < 4)
                r[3].ud[0] = sx(r[4].uw[0] + 8);
            ++i;
            if (call.callGuest(8, kGetStackFloat, kLabel[i]))
                return;
        }
        r[1].ud[0] = kHi;
        word(call, kTurn + 0xc) = 0;
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kPoint);
        r[2].ud[0] = kHi;
        r[5].ud[0] = sx(kTurn);
        if (call.callGuest(8, kSetWorldCoord, 0x18bcf8))
            return;
        goto end;
    clear:
        r[1].ud[0] = kHi;
        for (const uint32_t a : {kPoint + 8, kPoint + 4, kPoint, kTurn + 8, kTurn + 4, kTurn})
            word(call, a) = 0;
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kMatrix);
        if (call.callGuest(8, kUnitMatrix, 0x18bd40))
            return;
    unit:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kInverse);
        if (call.callGuest(8, kUnitMatrix, 0x18bd50))
            return;
    inverse:
        world().worldCoordSet = 0;
    end:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bc30, 0x18bc50, 0x18bc68, 0x18bc80, 0x18bca4, 0x18bcbc, 0x18bcd0, 0x18bcf8, 0x18bd40, 0x18bd50);

    // int RunEvent(CRunScript *script, int entry, CDataAlloc2<1> *alloc): the script's work memory (0x1D1B370: the
    // allocator's free space, from its next block, and its size) given, the coordinates cleared, the script run;
    // what CRunScript::run answers.
    DC_ROUTINE(0x1976a0, "RunEvent__FP10CRunScriptiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x197720: goto copied;
        case 0x197730: goto unit;
        case 0x197740: goto inverse;
        case 0x197754: goto ran;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4], r[16] = r[5];
        {
            const uint32_t alloc = r[6].uw[0];
            r[4].ud[0] = sx(word(call, alloc + 8));
            r[3].ud[0] = sx(r[4].uw[0] << 4);
            r[2].ud[0] = sx(word(call, alloc));
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, alloc + 0xc));
            r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        }
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b370) = r[3].uw[0];
        word(call, 0x1d1b37c) = r[2].uw[0];
        word(call, 0x1d1b378) = 0;
        r[1].ud[0] = kHi;
        for (const uint32_t a : {kTurn + 0xc, kTurn + 8, kTurn + 4, kTurn})
            word(call, a) = 0;
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kPoint);
        r[2].ud[0] = kHi;
        r[5].ud[0] = sx(kTurn);
        if (call.callGuest(8, kCopyVector, 0x197720))
            return;
    copied:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kMatrix);
        if (call.callGuest(8, kUnitMatrix, 0x197730))
            return;
    unit:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kInverse);
        if (call.callGuest(8, kUnitMatrix, 0x197740))
            return;
    inverse:
        world().worldCoordSet = 0;
        r[4] = r[17], r[5] = r[16];
        if (call.callGuest(8, kRun, 0x197754)) // CRunScript::run
            return;
    ran:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1976a0, 0x197720, 0x197730, 0x197740, 0x197754);
}
