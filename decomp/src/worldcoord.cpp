// An event's world coordinates: a script (`_SET_WORLD_COORD`) places its positions relative to a point and a turn,
// kept at 0x1D3EEE0 (the point, its turn, the matrix to the world and its inverse); GetWorldPos/GetLocalPos map a
// position through them once set. Whether they are set left guest RAM for the native world (world.h:
// worldCoordSet), so every routine that reads or writes it is here, written register by register and resumable at
// each call. The coordinates themselves stay in guest RAM.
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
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
        if (r[5].ud[0] == r[2].ud[0])
        {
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
        }
        else
        {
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
        }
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
        edEventBuffer(call.ram).base = r[3].uw[0];
        edEventBuffer(call.ram).size = r[2].uw[0];
        edEventBuffer(call.ram).used = 0;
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

    // set_obj_scale(OBJ_HANDLE *, float *): it calls CFrame::SetScale.
    DC_ROUTINE(0x18ac50, "set_obj_scale__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ac88: goto L18ac88;
        case 0x18acac: goto L18acac;
        case 0x18ace0: goto L18ace0;
        case 0x18acc0: goto L18acc0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[4].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x88));
            if (call.callGuest(8, r[25].uw[0], 0x18ac88))
                return;
        L18ac88:
        }
        else
        {
            r[4].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[18].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x88));
                if (call.callGuest(8, r[25].uw[0], 0x18acac))
                    return;
            L18acac:
                goto L18acf0;
            }
            r[16] = {};
            goto L18ace4;
        L18acc0:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[17];
                if (call.callGuest(8, 0x127fb0, 0x18ace0)) // CFrame::SetScale
                    return;
            }
        L18ace0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L18ace4:
            r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18acc0))
                    return;
                goto L18acc0;
            }
        }
    L18acf0:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18ac50, 0x18ac88, 0x18acac, 0x18ace0, 0x18acc0);

    // get_obj_scale(OBJ_HANDLE *, float *): a leaf (no calls).
    DC_ROUTINE(0x18ad10, "get_obj_scale__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18ad38: goto L18ad38;
        case 0x18ad60: goto L18ad60;
        case 0x18ad74: goto L18ad74;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[3];
            r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[3].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8c));
            if (call.callGuest(8, r[25].uw[0], 0x18ad38))
                return;
        L18ad38:
        }
        else
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            if (r[3].ud[0] != 0)
            {
                r[4] = r[3];
                r[25].ud[0] = sx(word(call, r[3].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8c));
                if (call.callGuest(8, r[25].uw[0], 0x18ad60))
                    return;
            L18ad60:
                goto L18adb8;
            }
            r[6] = {};
            goto L18adac;
        L18ad74:
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
            if (r[3].ud[0] != 0)
            {
                f[0] = word(call, r[3].uw[0] + 0x210);
                word(call, r[5].uw[0]) = f[0];
                f[0] = word(call, r[3].uw[0] + 0x214);
                word(call, r[5].uw[0] + 0x4) = f[0];
                f[0] = word(call, r[3].uw[0] + 0x218);
                word(call, r[5].uw[0] + 0x8) = f[0];
                goto L18adb8;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L18adac:
            r[3].ud[0] = sd(r[6].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18ad74))
                    return;
                goto L18ad74;
            }
        }
    L18adb8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18ad10, 0x18ad38, 0x18ad60, 0x18ad74);

    // init_obj_anime(int, int, int, int, float *, float *, float *): it calls GetObjAnime, GetObjHandle,
    // sceVu0CopyVector, InitObjAnime.
    DC_ROUTINE(0x18add0, "init_obj_anime__FiiiiPfPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18adf8: goto L18adf8;
        case 0x18ae08: goto L18ae08;
        case 0x18ae44: goto L18ae44;
        case 0x18ae54: goto L18ae54;
        case 0x18ae64: goto L18ae64;
        case 0x18ae78: goto L18ae78;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[9];
        r[18] = r[10];
        if (call.callGuest(8, 0x18a1f0, 0x18adf8)) // GetObjAnime
            return;
    L18adf8:
        r[16] = r[2];
        r[4] = r[5];
        if (call.callGuest(8, 0x18a430, 0x18ae08)) // GetObjHandle
            return;
    L18ae08:
        r[17] = r[2];
        if (r[16].ud[0] != 0)
        {
            if (r[17].ud[0] != 0)
                goto L18ae28;
        }
        r[2] = {};
        goto L18ae78;
    L18ae28:
        word(call, r[16].uw[0] + 0x10) = r[6].uw[0];
        word(call, r[16].uw[0] + 0x14) = r[7].uw[0];
        byte(call, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(r[16].uw[0] + 0x40);
        r[5] = r[8];
        if (call.callGuest(8, 0x121830, 0x18ae44)) // sceVu0CopyVector
            return;
    L18ae44:
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5] = r[19];
        if (call.callGuest(8, 0x121830, 0x18ae54)) // sceVu0CopyVector
            return;
    L18ae54:
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x18ae64)) // sceVu0CopyVector
            return;
    L18ae64:
        r[4].ud[0] = sx(r[17].uw[0] + 0x8);
        r[5].ud[0] = 0xc;
        r[6] = r[16];
        if (call.callGuest(8, 0x165ed0, 0x18ae78)) // InitObjAnime
            return;
    L18ae78:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18add0, 0x18adf8, 0x18ae08, 0x18ae44, 0x18ae54, 0x18ae64, 0x18ae78);

    // sync_obj_obj(OBJ_HANDLE *, OBJ_HANDLE *): it calls CFrame::SetReference.
    DC_ROUTINE(0x18aea0, "sync_obj_obj__FP10OBJ_HANDLEP10OBJ_HANDLE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18aec8: goto L18aec8;
        case 0x18af2c: goto L18af2c;
        case 0x18af0c: goto L18af0c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[16] = {};
        r[17] = {};
        goto L18aeec;
    L18aec8:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        if (r[3].ud[0] != 0)
        {
            r[16] = r[3];
        }
        else
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18aeec:
            r[3].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18aec8))
                    return;
                goto L18aec8;
            }
        }
        if (r[16].ud[0] != 0)
        {
            r[17] = {};
            goto L18af30;
        L18af0c:
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x128180, 0x18af2c)) // C::SetReference
                    return;
            }
        L18af2c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18af30:
            r[3].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18af0c))
                    return;
                goto L18af0c;
            }
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18aea0, 0x18aec8, 0x18af2c, 0x18af0c);

    // release_obj_obj(OBJ_HANDLE *): it calls CFrame::DeleteReference.
    DC_ROUTINE(0x18af60, "release_obj_obj__FP10OBJ_HANDLE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18af9c: goto L18af9c;
        case 0x18af80: goto L18af80;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L18afa0;
    L18af80:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1281a0, 0x18af9c)) // C::DeleteReference
                return;
        }
    L18af9c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L18afa0:
        r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x18af80))
                return;
            goto L18af80;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18af60, 0x18af9c, 0x18af80);

    // set_attr_obj(OBJ_HANDLE *, CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_ROUTINE(0x18afd0, "set_attr_obj__FP10OBJ_HANDLER10CFrameAttrii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b01c: goto L18b01c;
        case 0x18b058: goto L18b058;
        case 0x18b030: goto L18b030;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[3].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xbc));
            if (r[4].ud[0] == 0)
                goto L18b068;
            if (call.callGuest(8, 0x128b50, 0x18b01c)) // C::SetAttr
                return;
        L18b01c:
        }
        else
        {
            r[20] = {};
            goto L18b05c;
        L18b030:
            r[3].ud[0] = sx(r[20].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                r[6] = r[17];
                r[7] = r[16];
                if (call.callGuest(8, 0x128b50, 0x18b058)) // C::SetAttr
                    return;
            }
        L18b058:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L18b05c:
            r[3].ud[0] = sd(r[20].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18b030))
                    return;
                goto L18b030;
            }
        }
    L18b068:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x18afd0, 0x18b01c, 0x18b058, 0x18b030);

    // GetActSeq(int): a leaf (no calls).
    DC_ROUTINE(0x18b090, "GetActSeq__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18b0b0;
        }
        r[2] = {};
        goto L18b0d0;
    L18b0b0:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = 0x1d41150;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L18b0d0:
        return;
    }

    // turn_chara(CCharacter *, float *, float): it calls sceVu0SubVector, atan2f, AngleInterpolate.
    DC_ROUTINE(0x18b0e0, "turn_chara__FP10CCharacterPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x18b114: goto L18b114;
        case 0x18b12c: goto L18b12c;
        case 0x18b140: goto L18b140;
        case 0x18b150: goto L18b150;
        case 0x18b16c: goto L18b16c;
        case 0x18b188: goto L18b188;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[20] = f[12];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x18b114))
            return;
    L18b114:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x18b12c))
            return;
    L18b12c:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1217b8, 0x18b140)) // sceVu0SubVector
            return;
    L18b140:
        f[12] = word(call, call.sp() + 0x60);
        f[13] = word(call, call.sp() + 0x68);
        if (call.callGuest(8, 0x11dd40, 0x18b150)) // atan2f
            return;
    L18b150:
        r[16].ud[0] = sx(call.sp() + 0x54);
        f[12] = word(call, r[16].uw[0]);
        f[13] = f[0];
        f[14] = f[20];
        r[4] = {};
        if (call.callGuest(8, 0x1239d0, 0x18b16c)) // AngleInterpolate
            return;
    L18b16c:
        word(call, r[16].uw[0]) = f[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x18b188))
            return;
    L18b188:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x18b0e0, 0x18b114, 0x18b12c, 0x18b140, 0x18b150, 0x18b16c, 0x18b188);

    // GetScene(int): a leaf (no calls).
    DC_ROUTINE(0x18b1b0, "GetScene__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d48fb0;
        return;
    }

    // GetNPC(int): a leaf (no calls).
    DC_ROUTINE(0x18b1c0, "GetNPC__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L18b1dc;
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).villagerCount);
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L18b1dc:
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(r[4].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        return;
    }

    // GetChara(int): a leaf (no calls).
    DC_ROUTINE(0x18b210, "GetChara__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).player);
        }
        else
        {
            if (sd(r[4].ud[0]) < 0)
                goto L18b248;
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).villagerCount);
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L18b248:
                r[2] = {};
                goto L18b274;
            }
            r[2].ud[0] = sx(r[4].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
    L18b274:
        return;
    }

    // GetItemFrame(int): a leaf (no calls).
    DC_ROUTINE(0x18b280, "GetItemFrame__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            if (sd(r[4].ud[0]) <= 0)
                goto L18b29c;
        }
        r[2] = {};
        goto L18b2b4;
    L18b29c:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = 0x1d3d42c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
    L18b2b4:
        return;
    }

    // DeleteItemFrame(int): it calls CFrame::DeleteReference.
    DC_ROUTINE(0x18b2c0, "DeleteItemFrame__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b308: goto L18b308;
        default: break;
        }
        call.open(0x20, saves);
        if (sd(r[4].ud[0]) >= 0)
        {
            if (sd(r[4].ud[0]) <= 0)
                goto L18b2e4;
        }
        goto L18b30c;
    L18b2e4:
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = 0x1d40000;
        r[3].ud[0] = 0x1d3d42c;
        r[16].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1281a0, 0x18b308)) // C::DeleteReference
                return;
        L18b308:
            word(call, r[16].uw[0]) = 0;
        }
    L18b30c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b2c0, 0x18b308);

    // GetVillagerInfo(int): a leaf (no calls).
    DC_ROUTINE(0x18b320, "GetVillagerInfo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18b340;
        }
        r[2] = {};
        goto L18b358;
    L18b340:
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).villagerInfo);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L18b358:
        return;
    }

    // GetWorldRotY(float): a leaf (no calls).
    DC_ROUTINE(0x18b480, "GetWorldRotY__Ff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[1].ud[0] = 0x1d40000;
        f[0] = worldCoordTurn(call.ram).y;
        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
        f[0] = gpWord(call, -0x7ed8);
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L18b4a8;
        }
        f[0] = gpWord(call, -0x7ed4);
        f[12] = bozo::fsub(call.ctx, f[12], f[0]);
    L18b4a8:
        f[0] = gpWord(call, -0x7ed0);
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L18b4c4;
        }
        f[0] = gpWord(call, -0x7ecc);
        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
    L18b4c4:
        f[0] = f[12];
        return;
    }

    // GetWorldRot(float *, float *): it calls sceVu0CopyVector, GetWorldRotY.
    DC_ROUTINE(0x18b4d0, "GetWorldRot__FPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b4e8: goto L18b4e8;
        case 0x18b4f4: goto L18b4f4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x121830, 0x18b4e8)) // sceVu0CopyVector
            return;
    L18b4e8:
        f[12] = word(call, r[16].uw[0] + 0x4);
        if (call.callGuest(8, 0x18b480, 0x18b4f4)) // GetWorldRotY
            return;
    L18b4f4:
        word(call, r[16].uw[0] + 0x4) = f[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b4d0, 0x18b4e8, 0x18b4f4);

    // GetLocalRotY(float): a leaf (no calls).
    DC_ROUTINE(0x18b560, "GetLocalRotY__Ff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[1].ud[0] = 0x1d40000;
        f[0] = worldCoordTurn(call.ram).y;
        f[12] = bozo::fsub(call.ctx, f[12], f[0]);
        f[0] = gpWord(call, -0x7ed8);
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L18b588;
        }
        f[0] = gpWord(call, -0x7ecc);
        f[12] = bozo::fsub(call.ctx, f[12], f[0]);
    L18b588:
        f[0] = gpWord(call, -0x7eb8);
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L18b5a4;
        }
        f[0] = gpWord(call, -0x7eb4);
        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
    L18b5a4:
        f[0] = f[12];
        return;
    }

    // GetLocalRot(float *, float *): it calls sceVu0CopyVector, GetLocalRotY.
    DC_ROUTINE(0x18b5b0, "GetLocalRot__FPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b5c8: goto L18b5c8;
        case 0x18b5d4: goto L18b5d4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x121830, 0x18b5c8)) // sceVu0CopyVector
            return;
    L18b5c8:
        f[12] = word(call, r[16].uw[0] + 0x4);
        if (call.callGuest(8, 0x18b560, 0x18b5d4)) // GetLocalRotY
            return;
    L18b5d4:
        word(call, r[16].uw[0] + 0x4) = f[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b5b0, 0x18b5c8, 0x18b5d4);

    // GetPosition(RS_STACKDATA *, float *): it calls GetStackFloat, GetWorldPos.
    DC_ROUTINE(0x18b5f0, "GetPosition__FP12RS_STACKDATAPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18b604: goto L18b604;
        case 0x18b618: goto L18b618;
        case 0x18b628: goto L18b628;
        case 0x18b640: goto L18b640;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x18b604)) // GetStackFloat
            return;
    L18b604:
        word(call, r[5].uw[0]) = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x18b618)) // GetStackFloat
            return;
    L18b618:
        word(call, r[5].uw[0] + 0x4) = f[0];
        r[4] = r[3];
        if (call.callGuest(8, 0x18a3a0, 0x18b628)) // GetStackFloat
            return;
    L18b628:
        word(call, r[5].uw[0] + 0x8) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[5].uw[0] + 0xc) = r[2].uw[0];
        r[4] = r[5];
        if (call.callGuest(8, 0x18b430, 0x18b640)) // GetWorldPos
            return;
    L18b640:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18b5f0, 0x18b604, 0x18b618, 0x18b628, 0x18b640);

    // SetPosition(RS_STACKDATA *, float *): it calls GetLocalPos, SetStack.
    DC_ROUTINE(0x18b650, "SetPosition__FP12RS_STACKDATAPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b67c: goto L18b67c;
        case 0x18b690: goto L18b690;
        case 0x18b6a4: goto L18b6a4;
        case 0x18b6b4: goto L18b6b4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x3f800000;
        word(call, r[5].uw[0] + 0xc) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x18b510, 0x18b67c)) // GetLocalPos
            return;
    L18b67c:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, r[16].uw[0]);
        if (call.callGuest(8, 0x18a400, 0x18b690)) // SetStack
            return;
    L18b690:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, r[16].uw[0] + 0x4);
        if (call.callGuest(8, 0x18a400, 0x18b6a4)) // SetStack
            return;
    L18b6a4:
        r[4] = r[17];
        f[12] = word(call, r[16].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a400, 0x18b6b4)) // SetStack
            return;
    L18b6b4:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18b650, 0x18b67c, 0x18b690, 0x18b6a4, 0x18b6b4);

    // GetRotation(RS_STACKDATA *, float *): it calls GetStackFloat, GetWorldRot.
    DC_ROUTINE(0x18b6d0, "GetRotation__FP12RS_STACKDATAPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18b6e4: goto L18b6e4;
        case 0x18b6f8: goto L18b6f8;
        case 0x18b708: goto L18b708;
        case 0x18b71c: goto L18b71c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x18b6e4)) // GetStackFloat
            return;
    L18b6e4:
        word(call, r[5].uw[0]) = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x18b6f8)) // GetStackFloat
            return;
    L18b6f8:
        word(call, r[5].uw[0] + 0x4) = f[0];
        r[4] = r[3];
        if (call.callGuest(8, 0x18a3a0, 0x18b708)) // GetStackFloat
            return;
    L18b708:
        word(call, r[5].uw[0] + 0x8) = f[0];
        word(call, r[5].uw[0] + 0xc) = 0;
        r[4] = r[5];
        if (call.callGuest(8, 0x18b4d0, 0x18b71c)) // GetWorldRot
            return;
    L18b71c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18b6d0, 0x18b6e4, 0x18b6f8, 0x18b708, 0x18b71c);

    // SetRotation(RS_STACKDATA *, float *): it calls GetLocalRot, SetStack.
    DC_ROUTINE(0x18b730, "SetRotation__FP12RS_STACKDATAPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b758: goto L18b758;
        case 0x18b76c: goto L18b76c;
        case 0x18b780: goto L18b780;
        case 0x18b790: goto L18b790;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        word(call, r[5].uw[0] + 0xc) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x18b5b0, 0x18b758)) // GetLocalRot
            return;
    L18b758:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, r[16].uw[0]);
        if (call.callGuest(8, 0x18a400, 0x18b76c)) // SetStack
            return;
    L18b76c:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, r[16].uw[0] + 0x4);
        if (call.callGuest(8, 0x18a400, 0x18b780)) // SetStack
            return;
    L18b780:
        r[4] = r[17];
        f[12] = word(call, r[16].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a400, 0x18b790)) // SetStack
            return;
    L18b790:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18b730, 0x18b758, 0x18b76c, 0x18b780, 0x18b790);

    // GetFileName(char *, char *): it calls strcpy, strcat.
    DC_ROUTINE(0x18b7b0, "GetFileName__FPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b7e4: goto L18b7e4;
        case 0x18b7fc: goto L18b7fc;
        case 0x18b80c: goto L18b80c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        r[2].ud[0] = 0x2f;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[5].ud[0] = sx(r[16].uw[0] + 0x1);
            if (call.callGuest(8, 0x105568, 0x18b7e4)) // strcpy
                return;
        L18b7e4:
        }
        else
        {
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3eea0;
            if (call.callGuest(8, 0x105568, 0x18b7fc)) // strcpy
                return;
        L18b7fc:
            r[4] = r[17];
            r[5] = r[16];
            if (call.callGuest(8, 0x1052f0, 0x18b80c)) // strcat
                return;
        }
    L18b80c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18b7b0, 0x18b7e4, 0x18b7fc, 0x18b80c);

    // _TEST(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x18b830, "_TEST__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // exch_ok_cancel(int): a leaf (no calls).
    DC_ROUTINE(0x18b840, "exch_ok_cancel__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = r[4].ud[0] & 0x20;
        r[5].ud[0] = r[4].ud[0] & 0x40;
        r[2].ud[0] = sx(0xffffff9f);
        r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = r[4].ud[0] | 0x40;
        }
        if (r[5].ud[0] != 0)
        {
            r[4].ud[0] = r[4].ud[0] | 0x20;
        }
        r[2] = r[4];
        return;
    }

    // _GET_PADON(RS_STACKDATA *, int): it calls CGamePad::GetPadOn, exch_ok_cancel, SetStack.
    DC_ROUTINE(0x18b880, "_GET_PADON__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b8b4: goto L18b8b4;
        case 0x18b8c0: goto L18b8c0;
        case 0x18b8d0: goto L18b8d0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b600, 0x18b8b4)) // CGamePad::GetPadOn
                return;
        L18b8b4:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b840, 0x18b8c0)) // exch_ok_cancel
                return;
        L18b8c0:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a3e0, 0x18b8d0)) // SetStack
                return;
        L18b8d0:
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b880, 0x18b8b4, 0x18b8c0, 0x18b8d0);

    // _GET_PADDOWN(RS_STACKDATA *, int): it calls CGamePad::GetPadDown, exch_ok_cancel, SetStack.
    DC_ROUTINE(0x18b8f0, "_GET_PADDOWN__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b924: goto L18b924;
        case 0x18b930: goto L18b930;
        case 0x18b940: goto L18b940;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b630, 0x18b924)) // CGamePad::GetPadDown
                return;
        L18b924:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b840, 0x18b930)) // exch_ok_cancel
                return;
        L18b930:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a3e0, 0x18b940)) // SetStack
                return;
        L18b940:
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b8f0, 0x18b924, 0x18b930, 0x18b940);

    // _GET_PADUP(RS_STACKDATA *, int): it calls CGamePad::GetPadUp, exch_ok_cancel, SetStack.
    DC_ROUTINE(0x18b960, "_GET_PADUP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18b994: goto L18b994;
        case 0x18b9a0: goto L18b9a0;
        case 0x18b9b0: goto L18b9b0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b660, 0x18b994)) // CGamePad::GetPadUp
                return;
        L18b994:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b840, 0x18b9a0)) // exch_ok_cancel
                return;
        L18b9a0:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a3e0, 0x18b9b0)) // SetStack
                return;
        L18b9b0:
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18b960, 0x18b994, 0x18b9a0, 0x18b9b0);

    // _GET_APAD(RS_STACKDATA *, int): it calls CGamePad::GetLXf, SetStack, CGamePad::GetLYf, CGamePad::GetRXf,
    // CGamePad::GetRYf.
    DC_ROUTINE(0x18b9d0, "_GET_APAD__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ba00: goto L18ba00;
        case 0x18ba14: goto L18ba14;
        case 0x18ba30: goto L18ba30;
        case 0x18ba44: goto L18ba44;
        case 0x18ba60: goto L18ba60;
        case 0x18ba74: goto L18ba74;
        case 0x18ba90: goto L18ba90;
        case 0x18baa0: goto L18baa0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (sd(r[16].ud[0]) > 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b710, 0x18ba00)) // CGamePad::GetLXf
                return;
        L18ba00:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = f[0];
            if (call.callGuest(8, 0x18a400, 0x18ba14)) // SetStack
                return;
        }
    L18ba14:
        r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b750, 0x18ba30)) // CGamePad::GetLYf
                return;
        L18ba30:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = f[0];
            if (call.callGuest(8, 0x18a400, 0x18ba44)) // SetStack
                return;
        }
    L18ba44:
        r[1].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b690, 0x18ba60)) // CGamePad::GetRXf
                return;
        L18ba60:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = f[0];
            if (call.callGuest(8, 0x18a400, 0x18ba74)) // SetStack
                return;
        }
    L18ba74:
        r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b6d0, 0x18ba90)) // CGamePad::GetRYf
                return;
        L18ba90:
            r[4] = r[17];
            f[12] = f[0];
            if (call.callGuest(8, 0x18a400, 0x18baa0)) // SetStack
                return;
        }
    L18baa0:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18b9d0, 0x18ba00, 0x18ba14, 0x18ba30, 0x18ba44, 0x18ba60, 0x18ba74, 0x18ba90, 0x18baa0);

    // _GET_RANDOM(RS_STACKDATA *, int): it calls rand, SetStack.
    DC_ROUTINE(0x18bac0, "_GET_RANDOM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18baec: goto L18baec;
        case 0x18bafc: goto L18bafc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x1046f8, 0x18baec)) // rand
                return;
        L18baec:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a3e0, 0x18bafc)) // SetStack
                return;
        L18bafc:
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18bac0, 0x18baec, 0x18bafc);

    // _SET_RETURN_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18bb20, "_SET_RETURN_CODE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bb30: goto L18bb30;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18bb30)) // GetStackInt
            return;
    L18bb30:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).result = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bb20, 0x18bb30);

    // _NEXT_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18bb50, "_NEXT_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bb60: goto L18bb60;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18bb60)) // GetStackInt
            return;
    L18bb60:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).nextEvent = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bb50, 0x18bb60);

    // _GOTO_INTERIOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, strcpy.
    DC_ROUTINE(0x18bb80, "_GOTO_INTERIOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18bba0: goto L18bba0;
        case 0x18bbb8: goto L18bbb8;
        case 0x18bbcc: goto L18bbcc;
        case 0x18bbe4: goto L18bbe4;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18bba0)) // GetStackInt
            return;
    L18bba0:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).interiorNo = r[2].uw[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3d0, 0x18bbb8)) // GetStackString
            return;
    L18bbb8:
        r[3].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3d480;
        r[5] = r[2];
        if (call.callGuest(8, 0x105568, 0x18bbcc)) // strcpy
            return;
    L18bbcc:
        r[1].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18bbe4)) // GetStackInt
                return;
        L18bbe4:
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).interiorArg = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).interiorArg = r[2].uw[0];
        }
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).result = r[2].uw[0];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18bb80, 0x18bba0, 0x18bbb8, 0x18bbcc, 0x18bbe4);

    // EdResumeEvent(): it calls CRunScript::resume.
    DC_ROUTINE(0x1977b0, "EdResumeEvent__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1977c8: goto L1977c8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        if (call.callGuest(8, 0x23de40, 0x1977c8)) // CRunScript::resume
            return;
    L1977c8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1977b0, 0x1977c8);

    // EdEventSkip(): it calls CRunScript::skip.
    DC_ROUTINE(0x1977e0, "EdEventSkip__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1977f8: goto L1977f8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        if (call.callGuest(8, 0x23e050, 0x1977f8)) // CRunScript::skip
            return;
    L1977f8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1977e0, 0x1977f8);

    // EdEventAllClear(): it calls CCharacter::ClearTexAnime, CTexAnimeData::Initialize, CCharacter::InitializeTexAnime,
    // CCharacter::DeleteExtendTexture, CCharacter::DeleteExtendMotion, GetNPC, CTextureManager::DeleteTextureBlock,
    // CCharacter::SetMotionCamera and others.
    DC_ROUTINE(0x197810, "EdEventAllClear__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x197830: goto L197830;
        case 0x197874: goto L197874;
        case 0x19784c: goto L19784c;
        case 0x1978a4: goto L1978a4;
        case 0x1978bc: goto L1978bc;
        case 0x1978cc: goto L1978cc;
        case 0x1978fc: goto L1978fc;
        case 0x197928: goto L197928;
        case 0x19793c: goto L19793c;
        case 0x197950: goto L197950;
        case 0x1978f0: goto L1978f0;
        case 0x197980: goto L197980;
        case 0x197998: goto L197998;
        case 0x19798c: goto L19798c;
        case 0x1979b4: goto L1979b4;
        case 0x1979d4: goto L1979d4;
        case 0x1979c0: goto L1979c0;
        case 0x197a18: goto L197a18;
        case 0x1979f0: goto L1979f0;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        if (call.callGuest(8, 0x138020, 0x197830)) // CCharacter::ClearTexAnime
            return;
    L197830:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).playerTexAnime);
        if (r[2].ud[0] != 0)
        {
            r[16] = {};
            goto L197878;
        L19784c:
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).playerTexAnime);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x197874)) // CTexAnimeData::Initialize
                return;
        L197874:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L197878:
            r[1].ud[0] = 0x1d40000;
            r[6].ud[0] = sx(edEventInfo(call.ram).playerTexAnimeCount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19784c))
                    return;
                goto L19784c;
            }
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[1].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(edEventInfo(call.ram).playerTexAnime);
            if (call.callGuest(8, 0x137ff0, 0x1978a4)) // CCharacter::InitializeTexAnime
                return;
        }
    L1978a4:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[1].ud[0] = 0x1d40000;
        r[5].ud[0] = sx(edEventInfo(call.ram).playerExtTex);
        if (call.callGuest(8, 0x1398d0, 0x1978bc)) // CCharacter::DeleteExtendTexture
            return;
    L1978bc:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        if (call.callGuest(8, 0x139990, 0x1978cc)) // CCharacter::DeleteExtendMotion
            return;
    L1978cc:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).player);
        DC_FIELD(CCharacter, motionNo, call.ram, r[3].uw[0]) = 0;
        DC_FIELD(CCharacter, motionFlags, call.ram, r[3].uw[0]) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CCharacter, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[16] = {};
        goto L197954;
    L1978f0:
        r[4] = r[16];
        if (call.callGuest(8, 0x18b1c0, 0x1978fc)) // GetNPC
            return;
    L1978fc:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
        {
            r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x148c));
            r[2].ud[0] = sd(r[5].ud[0]) < 54 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133700, 0x197928)) // CTextureManager::DeleteTextureBlock
                    return;
            }
        L197928:
            r[4] = r[17];
            r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x19793c))
                return;
        L19793c:
            r[4] = r[17];
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x137ff0, 0x197950)) // CCharacter::InitializeTexAnime
                return;
        }
    L197950:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L197954:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).villagerCount);
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1978f0))
                return;
            goto L1978f0;
        }
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[1].ud[0] = 0x1d40000;
        r[5].ud[0] = sx(edEventInfo(call.ram).camera);
        if (call.callGuest(8, 0x138370, 0x197980)) // CCharacter::SetMotionCamera
            return;
    L197980:
        r[16] = {};
        goto L19799c;
    L19798c:
        r[4] = r[16];
        if (call.callGuest(8, 0x18b2c0, 0x197998)) // DeleteItemFrame
            return;
    L197998:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19799c:
        if (sd(r[16].ud[0]) <= 0)
        {
            if (call.checkpoint(32, 0x19798c))
                return;
            goto L19798c;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48fb0;
        if (call.callGuest(8, 0x1399d0, 0x1979b4)) // CCharacter::Initialize
            return;
    L1979b4:
        r[16].ud[0] = 0x2d;
        goto L1979d8;
    L1979c0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        if (call.callGuest(8, 0x133700, 0x1979d4)) // CTextureManager::DeleteTextureBlock
            return;
    L1979d4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1979d8:
        r[1].ud[0] = sd(r[16].ud[0]) < 50 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1979c0))
                return;
            goto L1979c0;
        }
        r[16] = {};
        goto L197a1c;
    L1979f0:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = 0x1d41150;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x154bc0, 0x197a18)) // CActionSeq::ClearSeq
            return;
    L197a18:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L197a1c:
        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1979f0))
                return;
            goto L1979f0;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x197810, 0x197830, 0x197874, 0x19784c, 0x1978a4, 0x1978bc, 0x1978cc, 0x1978fc, 0x197928, 0x19793c,
               0x197950, 0x1978f0, 0x197980, 0x197998, 0x19798c, 0x1979b4, 0x1979d4, 0x1979c0, 0x197a18, 0x1979f0);

    // EdRunEvent(int, CDataAlloc2<1> *): it calls RunEvent.
    DC_ROUTINE(0x197770, "EdRunEvent__FiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x197794: goto L197794;
        default: break;
        }
        call.open(0x10, saves);
        r[3] = r[4];
        r[6] = r[5];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        r[5] = r[3];
        if (call.callGuest(8, 0x1976a0, 0x197794)) // RunEvent
            return;
    L197794:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x197770, 0x197794);
}
