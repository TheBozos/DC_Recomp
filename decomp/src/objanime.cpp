// The map's animated objects (OBJ_ANIME_SEQ: a part turning, swaying or shaking, a map's script sets them going), and
// the switch that stops them all. The switch left guest RAM for the native world (world.h: objAnimeStopped); these
// three are its only readers and writers. The sequences themselves stay in guest memory.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kSetRotation = 0x128e80, kRotate = 0x128dc0, kSetPosition = 0x127ee0, kSetScale = 0x127fb0,
                           kCopyVector = 0x121830, kGetRotation = 0x128e30, kAddVector = 0x1217a0, kEndCheck = 0x166170,
                           kRand = 0x1046f8;
        constexpr uint32_t k180 = 0x43340000, kMinus180 = 0xc3340000, k360 = 0x43b40000, kTwo31 = 0x4f000000,
                           kHalf = 0x3f000000, kMinusOne = 0xbf800000;
        constexpr int16_t kPi = -0x7f50; // gp (.sdata): pi

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // void ObjAnimeAllStop(), ObjAnimeAllStart(): every sequence held, or let go.
    DC_FUNCTION(0x165ce0, "ObjAnimeAllStop__Fv", void, ObjAnimeAllStop, ())
    {
        world().objAnimeStopped = 1;
    }

    DC_FUNCTION(0x165cf0, "ObjAnimeAllStart__Fv", void, ObjAnimeAllStart, ())
    {
        world().objAnimeStopped = 0;
    }

    // void ObjAnimePlay(OBJ_ANIME_SEQ *seq): unless all are held or the sequence is off (type < 0), its value (+ 0x50)
    // applied to its frame (+ 0x60) by type: 0 a rotation (degrees to radians), 1 the position, 2 the scale, 3 the
    // frame's matrix vector (+ 0xB0 + 0x20) and its dirty byte; then the frame's position, scale and rotation handed
    // to its nine children (+ 0x64..), a type 3 child's matrix vector too. Then the value moved by mode (+ 0x14, a jump
    // table at 0x29A130): 0 by its speed (+ 0x40); 1 by its speed, each axis past its end (+ 0x30) back to its start
    // (+ 0x20); 2 the same, each axis bouncing (speed negated, start and end swapped); 3 stopping at its end, speed 0;
    // 4 a random point between start and end, per axis; 6 the same, one for all three; 5 a random step (speed times
    // -0.5..0.5) per axis, clamped to start..end; 7 the same, one for all three. A rotation's kept in -180..180.
    // s1 seq; f20..f22 the rotation in radians, then the random's scale.
    DC_ROUTINE(0x1661e0, "ObjAnimePlay__FP13OBJ_ANIME_SEQ", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        // A random in 0..1 (rand() / 2^31) from v0, into f1.
        const auto unit = [&] {
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[3].ud[0] = kTwo31;
            f[0] = kTwo31;
        };
        switch (call.from)
        {
        case 0x1662a0: goto rotationSet;
        case 0x1662b8: goto common;
        case 0x1662d8: goto common;
        case 0x1662f8: goto common;
        case 0x166320: goto vectorCopied;
        case 0x166344: goto positionCopied;
        case 0x166370: goto rotationGot;
        case 0x16637c: goto child;
        case 0x1663a0: goto childRotationSet;
        case 0x1663b8: goto childRotated;
        case 0x1663c8: goto childPlaced;
        case 0x1663d8: goto childScaled;
        case 0x166400: goto childVectorCopied;
        case 0x166444: goto mode0;
        case 0x166458: goto wrap;
        case 0x166460: goto mode1;
        case 0x166474: goto mode1Added;
        case 0x166488: goto mode1X;
        case 0x1664ac: goto mode1Y;
        case 0x1664d0: goto mode1Z;
        case 0x1664e8: goto mode2;
        case 0x1664fc: goto mode2Added;
        case 0x166508: goto mode2Axis;
        case 0x166530: goto mode2Checked;
        case 0x166580: goto mode3;
        case 0x166594: goto mode3Added;
        case 0x1665a0: goto mode3Axis;
        case 0x1665c8: goto mode3Checked;
        case 0x1665f4: goto mode4;
        case 0x166600: goto mode4Axis;
        case 0x166620: goto mode4Random;
        case 0x166668: goto mode6;
        case 0x16667c: goto mode6Random;
        case 0x1666bc: goto mode5;
        case 0x1666c8: goto mode5Axis;
        case 0x1666d0: goto mode5Random;
        case 0x166770: goto mode7;
        case 0x166778: goto mode7Random;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[3].ud[0] = sx(static_cast<uint32_t>(w.objAnimeStopped));
        if (r[3].ud[0] != 0)
            goto out;
        r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, type, call.ram, r[17].uw[0]));
        r[1].ud[0] = sd(r[4].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        r[3].ud[0] = 3;
        if (r[4].ud[0] == 3)
            goto type3;
        r[5].ud[0] = 2;
        if (r[4].ud[0] == 2)
            goto type2;
        r[3].ud[0] = 1;
        if (r[4].ud[0] != 1)
        {
            if (r[4].ud[0] != 0)
                goto common;

            // Type 0: the rotation, degrees * pi / 180.
            r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
            if (r[4].ud[0] == 0)
                goto common;
            f[2] = word(call, call.gpRelative(kPi));
            f[0] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]);
            r[2].ud[0] = k180;
            f[1] = k180;
            f[20] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], f[0]), f[1]);
            f[0] = DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]);
            f[21] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], f[0]), f[1]);
            f[0] = DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[2], f[0]);
            f[22] = bozo::fdiv(call.ctx, f[0], f[1]);
            if (call.callGuest(8, kSetRotation, 0x1662a0))
                return;
        rotationSet:
            r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
            f[12] = f[20], f[13] = f[21], f[14] = f[22];
            if (call.callGuest(8, kRotate, 0x1662b8))
                return;
            goto common;

        }
        r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(r[17].uw[0] + 0x50);
            if (call.callGuest(8, kSetPosition, 0x1662d8))
                return;
            goto common;

        type2:
            r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[17].uw[0] + 0x50);
                if (call.callGuest(8, kSetScale, 0x1662f8))
                    return;
                goto common;

            type3:
                r[3].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[3].uw[0] + 0xb0);
                    r[4].ud[0] = sx(r[16].uw[0] + 0x20);
                    r[5].ud[0] = sx(r[17].uw[0] + 0x50);
                    if (call.callGuest(8, kCopyVector, 0x166320))
                        return;
                vectorCopied:
                    r[3].ud[0] = 1;
                    *at(call.ram, r[16].uw[0] + 0x14, 1) = 1;

                }
            }
        }
    common:
        // The children: the frame's position (sp + 0x60), scale (sp + 0x70) and rotation (sp + 0x80).
        r[3].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(r[3].uw[0] + 0x220);
            if (call.callGuest(8, kCopyVector, 0x166344))
                return;
        positionCopied:
            r[2].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = DC_FIELD(CFrame, scaleX, call.ram, r[2].uw[0]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = DC_FIELD(CFrame, scaleY, call.ram, r[2].uw[0]);
            f[0] = DC_FIELD(CFrame, scaleZ, call.ram, r[2].uw[0]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78) = f[0];
            r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, kGetRotation, 0x166370))
                return;
        rotationGot:
            r[16].ud[0] = 1;
            for (;;)
            {
                r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16637c))
                    return;
            child:
                r[3].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
                r[18].ud[0] = sx(r[3].uw[0] + 0x60);
                r[4].ud[0] = sx(DC_MEMBER(ObjAnimeSeq, frames[0], call.ram, r[3].uw[0] + 0x60));
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = 2;
                    if (call.callGuest(8, kSetRotation, 0x1663a0))
                        return;
                childRotationSet:
                    r[4].ud[0] = sx(DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[18].uw[0]));
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88);
                    if (call.callGuest(8, kRotate, 0x1663b8))
                        return;
                childRotated:
                    r[4].ud[0] = sx(DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[18].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, kSetPosition, 0x1663c8))
                        return;
                childPlaced:
                    r[4].ud[0] = sx(DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[18].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, kSetScale, 0x1663d8))
                        return;
                childScaled:
                    r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, type, call.ram, r[17].uw[0]));
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] == 3)
                    {
                        r[2].ud[0] = sx(DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[18].uw[0]));
                        r[18].ud[0] = sx(r[2].uw[0] + 0xb0);
                        r[4].ud[0] = sx(r[18].uw[0] + 0x20);
                        r[5].ud[0] = sx(r[17].uw[0] + 0x50);
                        if (call.callGuest(8, kCopyVector, 0x166400))
                            return;
                    childVectorCopied:
                        r[3].ud[0] = 1;
                        *at(call.ram, r[18].uw[0] + 0x14, 1) = 1;
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            }

        }
        r[5].ud[0] = sx(DC_FIELD(ObjAnimeSeq, mode, call.ram, r[17].uw[0]));
        r[1].ud[0] = r[5].ud[0] < 8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            {
                r[3].ud[0] = 0x2a0000;
                r[4].ud[0] = sx(0x29a130);
                r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x166444: goto mode0;
                case 0x166460: goto mode1;
                case 0x1664e8: goto mode2;
                case 0x166580: goto mode3;
                case 0x1665f4: goto mode4;
                case 0x1666bc: goto mode5;
                case 0x166668: goto mode6;
                case 0x166770: goto mode7;
                default: goto wrap; // the table is the ELF's own (.rodata): these eight
                }
            }

        mode0:
            r[4].ud[0] = sx(r[17].uw[0] + 0x50);
            r[5] = r[4];
            r[6].ud[0] = sx(r[17].uw[0] + 0x40);
            if (call.callGuest(8, kAddVector, 0x166458))
                return;
            goto wrap;

        mode1:
            r[4].ud[0] = sx(r[17].uw[0] + 0x50);
            r[5] = r[4];
            r[6].ud[0] = sx(r[17].uw[0] + 0x40);
            if (call.callGuest(8, kAddVector, 0x166474))
                return;
        mode1Added:
            f[12] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]), f[13] = DC_FIELD(ObjAnimeSeq, end[0], call.ram, r[17].uw[0]), f[14] = DC_FIELD(ObjAnimeSeq, speed[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, kEndCheck, 0x166488))
                return;
        mode1X:
            if (r[2].ud[0] != 0)
            {
                f[0] = DC_FIELD(ObjAnimeSeq, start[0], call.ram, r[17].uw[0]);
                DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]) = f[0];
            }
            f[12] = DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]), f[13] = DC_FIELD(ObjAnimeSeq, end[1], call.ram, r[17].uw[0]), f[14] = DC_FIELD(ObjAnimeSeq, speed[1], call.ram, r[17].uw[0]);
            if (call.callGuest(8, kEndCheck, 0x1664ac))
                return;
        mode1Y:
            if (r[2].ud[0] != 0)
            {
                f[0] = DC_FIELD(ObjAnimeSeq, start[1], call.ram, r[17].uw[0]);
                DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]) = f[0];
            }
            f[12] = DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0]), f[13] = DC_FIELD(ObjAnimeSeq, end[2], call.ram, r[17].uw[0]), f[14] = DC_FIELD(ObjAnimeSeq, speed[2], call.ram, r[17].uw[0]);
            if (call.callGuest(8, kEndCheck, 0x1664d0))
                return;
        mode1Z:
            if (r[2].ud[0] != 0)
            {
                f[0] = DC_FIELD(ObjAnimeSeq, start[2], call.ram, r[17].uw[0]);
                DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0]) = f[0];
                goto wrap;

            mode2:
                r[4].ud[0] = sx(r[17].uw[0] + 0x50);
                r[5] = r[4];
                r[6].ud[0] = sx(r[17].uw[0] + 0x40);
                if (call.callGuest(8, kAddVector, 0x1664fc))
                    return;
            mode2Added:
                r[4] = r[0];
                for (;;)
                {
                    r[3].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x166508))
                        return;
                mode2Axis:
                    // a0 the axis, a1 its offset; t0 the value, a3 its end, a2 its speed.
                    r[5].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                    r[8].ud[0] = sx(r[2].uw[0] + 0x50);
                    r[7].ud[0] = sx(r[2].uw[0] + 0x30);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x40);
                    f[12] = DC_MEMBER(ObjAnimeSeq, value[0], call.ram, r[2].uw[0] + 0x50);
                    f[13] = DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[2].uw[0] + 0x30);
                    f[14] = DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[2].uw[0] + 0x40);
                    if (call.callGuest(8, kEndCheck, 0x166530))
                        return;
                mode2Checked:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(kMinusOne);
                        f[1] = kMinusOne;
                        DC_ELEMENT(ObjAnimeSeq, speed, call.ram, r[6].uw[0]) = bozo::fmul(call.ctx, DC_ELEMENT(ObjAnimeSeq, speed, call.ram, r[6].uw[0]), f[1]);
                        DC_ELEMENT(ObjAnimeSeq, value, call.ram, r[8].uw[0]) = DC_ELEMENT(ObjAnimeSeq, end, call.ram, r[7].uw[0]);
                        r[3].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                        f[20] = DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[3].uw[0] + 0x20);
                        f[0] = DC_ELEMENT(ObjAnimeSeq, end, call.ram, r[7].uw[0]);
                        DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[3].uw[0] + 0x20) = f[0];
                        DC_ELEMENT(ObjAnimeSeq, end, call.ram, r[7].uw[0]) = f[20];
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                }
                goto wrap;

            mode3:
                r[4].ud[0] = sx(r[17].uw[0] + 0x50);
                r[5] = r[4];
                r[6].ud[0] = sx(r[17].uw[0] + 0x40);
                if (call.callGuest(8, kAddVector, 0x166594))
                    return;
            mode3Added:
                r[4] = r[0];
                for (;;)
                {
                    r[3].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1665a0))
                        return;
                mode3Axis:
                    r[2].ud[0] = sx((r[4].uw[0] << 2) + r[17].uw[0]);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x50);
                    r[3].ud[0] = sx(r[2].uw[0] + 0x30);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x40);
                    f[12] = DC_MEMBER(ObjAnimeSeq, value[0], call.ram, r[2].uw[0] + 0x50);
                    f[13] = DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[2].uw[0] + 0x30);
                    f[14] = DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[2].uw[0] + 0x40);
                    if (call.callGuest(8, kEndCheck, 0x1665c8))
                        return;
                mode3Checked:
                    if (r[2].ud[0] != 0)
                    {
                        f[0] = DC_ELEMENT(ObjAnimeSeq, end, call.ram, r[3].uw[0]);
                        DC_ELEMENT(ObjAnimeSeq, value, call.ram, r[5].uw[0]) = f[0];
                        DC_ELEMENT(ObjAnimeSeq, speed, call.ram, r[6].uw[0]) = 0;
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                }
                goto wrap;

            mode4:
                r[16] = r[0];
                for (;;)
                {
                    r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x166600))
                        return;
                mode4Axis:
                    r[18].ud[0] = sx(r[16].uw[0] << 2);
                    r[2].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
                    f[1] = DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[2].uw[0] + 0x30);
                    r[19].ud[0] = sx(r[2].uw[0] + 0x20);
                    f[0] = DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[2].uw[0] + 0x20);
                    f[20] = bozo::fsub(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, kRand, 0x166620))
                        return;
                mode4Random:
                    unit();
                    f[20] = bozo::fmul(call.ctx, f[20], bozo::fdiv(call.ctx, f[1], f[0]));
                    f[0] = bozo::fadd(call.ctx, DC_ELEMENT(ObjAnimeSeq, start, call.ram, r[19].uw[0]), f[20]);
                    r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
                    DC_MEMBER(ObjAnimeSeq, value[0], call.ram, r[3].uw[0] + 0x50) = f[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 1);
                }
                goto wrap;

            mode6:
                f[1] = DC_FIELD(ObjAnimeSeq, end[0], call.ram, r[17].uw[0]);
                f[0] = DC_FIELD(ObjAnimeSeq, start[0], call.ram, r[17].uw[0]);
                f[20] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, kRand, 0x16667c))
                    return;
            mode6Random:
                unit();
                f[20] = bozo::fmul(call.ctx, f[20], bozo::fdiv(call.ctx, f[1], f[0]));
                f[0] = DC_FIELD(ObjAnimeSeq, start[0], call.ram, r[17].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[20]);
                DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]) = f[0];
                DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]) = f[0];
                f[0] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]);
                DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0]) = f[0];
                goto wrap;

            mode5:
                r[16] = r[0];
                for (;;)
                {
                    r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1666c8))
                        return;
                mode5Axis:
                    if (call.callGuest(8, kRand, 0x1666d0))
                        return;
                mode5Random:
                    unit();
                    f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                    r[3].ud[0] = kHalf;
                    f[0] = kHalf;
                    f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[4].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                    f[20] = bozo::fmul(call.ctx, DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[3].uw[0] + 0x40), f[1]);
                    r[5].ud[0] = sx(r[3].uw[0] + 0x50);
                    DC_MEMBER(ObjAnimeSeq, value[0], call.ram, r[3].uw[0] + 0x50) = bozo::fadd(call.ctx, DC_MEMBER(ObjAnimeSeq, value[0], call.ram, r[3].uw[0] + 0x50), f[20]);
                    f[1] = DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[3].uw[0] + 0x20);
                    f[0] = DC_MEMBER(ObjAnimeSeq, value[0], call.ram, r[3].uw[0] + 0x50);
                    if (cond(bozo::ps2f::lt(f[0], f[1])))
                        DC_ELEMENT(ObjAnimeSeq, value, call.ram, r[5].uw[0]) = f[1];
                    r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                    f[1] = DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[3].uw[0] + 0x30);
                    f[0] = DC_ELEMENT(ObjAnimeSeq, value, call.ram, r[5].uw[0]);
                    if (!cond(bozo::ps2f::le(f[0], f[1])))
                        DC_ELEMENT(ObjAnimeSeq, value, call.ram, r[5].uw[0]) = f[1];
                    r[16].ud[0] = sx(r[16].uw[0] + 1);
                }
                goto wrap;

            mode7:
                if (call.callGuest(8, kRand, 0x166778))
                    return;
            mode7Random:
                unit();
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[3].ud[0] = kHalf;
                f[0] = kHalf;
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                f[0] = DC_FIELD(ObjAnimeSeq, speed[0], call.ram, r[17].uw[0]);
                f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                f[0] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[20]);
                DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]) = f[0];
                f[1] = DC_FIELD(ObjAnimeSeq, start[0], call.ram, r[17].uw[0]);
                if (cond(bozo::ps2f::lt(f[0], f[1])))
                    DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]) = f[1];
                f[0] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]);
                f[1] = DC_FIELD(ObjAnimeSeq, end[0], call.ram, r[17].uw[0]);
                if (!cond(bozo::ps2f::le(f[0], f[1])))
                    DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]) = f[1];
                f[0] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]);
                DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]) = f[0];
                f[0] = DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]);
                DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0]) = f[0];

            }
        }
    wrap:
        // A rotation (type 0) kept in -180..180.
        r[3].ud[0] = sx(DC_FIELD(ObjAnimeSeq, type, call.ram, r[17].uw[0]));
        if (r[3].ud[0] != 0)
            goto out;
        for (uint32_t *value : {&DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]),
                                &DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]),
                                &DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0])})
        {
            f[1] = *value;
            r[3].ud[0] = k180;
            f[0] = k180;
            if (!cond(bozo::ps2f::le(f[1], f[0])))
            {
                r[3].ud[0] = k360;
                f[0] = k360;
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                *value = f[0];
            }
        }
        for (uint32_t *value : {&DC_FIELD(ObjAnimeSeq, value[0], call.ram, r[17].uw[0]),
                                &DC_FIELD(ObjAnimeSeq, value[1], call.ram, r[17].uw[0]),
                                &DC_FIELD(ObjAnimeSeq, value[2], call.ram, r[17].uw[0])})
        {
            f[1] = *value;
            r[3].ud[0] = sx(kMinus180);
            f[0] = kMinus180;
            if (cond(bozo::ps2f::lt(f[1], f[0])))
            {
                r[3].ud[0] = k360;
                f[0] = k360;
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                *value = f[0];
            }
        }

    out:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1661e0, 0x1662a0, 0x1662b8, 0x1662d8, 0x1662f8, 0x166320, 0x166344, 0x166370, 0x16637c, 0x1663a0,
        0x1663b8, 0x1663c8, 0x1663d8, 0x166400, 0x166444, 0x166458, 0x166460, 0x166474, 0x166488, 0x1664ac, 0x1664d0,
        0x1664e8, 0x1664fc, 0x166508, 0x166530, 0x166580, 0x166594, 0x1665a0, 0x1665c8, 0x1665f4, 0x166600, 0x166620,
        0x166668, 0x16667c, 0x1666bc, 0x1666c8, 0x1666d0, 0x166770, 0x166778);

    // void OBJ_ANIME_SEQ::Initialize(): an animated object's sequence cleared.
    DC_FUNCTION(0x165c90, "Initialize__13OBJ_ANIME_SEQFv", void, OBJ_ANIME_SEQ_Initialize, (Pointer<ObjAnimeSeq> self))
    {
        self->type = -1;
        self->word88 = 0;
    }

    // InitObjAnime(CFrame *, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165d00, "InitObjAnime__FP6CFrameP13OBJ_ANIME_SEQ", int, InitObjAnime, (int a0, Pointer<ObjAnimeSeq> a1))
    {
        int i;
        for (i = 0; turn(i < 10); i++)
            a1->frames[i] = 0;
        if (int(a1->type) < 0)
            return 0;
        if (a1->frameName)
            a1->frames[0] = CFrame_SearchFrame(a0, a1);
        else
            a1->frames[i] = a0;
        if (!a1->frames[0])
            return 0;
        sceVu0CopyVector(a1.address + 80, a1.address + 32);
        return 1;
    }

    // InitObjAnime(CFrame **, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165dd0, "InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ", void, InitObjAnime2, (int a0, Pointer<ObjAnimeSeq> a1))
    {
        if (int(a1->type) < 0)
            return;
        for (int i = 0; turn(i < 10); i++)
            a1->frames[i] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
            {
                sceVu0CopyVector(a1.address + 80, a1.address + 32);
                return;
            }
            loopTurned();
            int n = i2 << 2;
            Pointer<ObjAnimeSeq> objAnimeSeq(n + a1.address);
            int n2 = objAnimeSeq.address + 96;
            objAnimeSeq->frames[0] = 0;
            int n3 = *Pointer<uint32_t>(a0 + n);
            if (n3)
            {
                if (a1->frameName)
                    Element(ObjAnimeSeq, frames, uint32_t(n2)) = CFrame_SearchFrame(n3, a1);
                else
                    Element(ObjAnimeSeq, frames, uint32_t(n2)) = n3;
            }
            i2++;
        }
    }

    // InitObjAnime(CFrame **, int, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165ed0, "InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ", void, InitObjAnime3, (int a0, int a1, Pointer<ObjAnimeSeq> a2))
    {
        int n = a1;
        int i = 0;
        if (int(a2->type) < 0)
            return;
        if (n >= 11)
            n = 10;
        for (int i2 = 0; turn(i2 < 10); i2++)
            a2->frames[i2] = 0;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= n)
            {
                sceVu0CopyVector(a2.address + 80, a2.address + 32);
                return;
            }
            loopTurned();
            int n2 = *Pointer<uint32_t>(a0 + (i3 << 2));
            if (n2)
            {
                if (a2->frameName)
                    a2->frames[i] = CFrame_SearchFrame(n2, a2);
                else
                    a2->frames[i] = n2;
                if (a2->frames[i])
                    i++;
            }
            i3++;
        }
    }

    // InitObjAnime(CFrame **, int, EPARTS_FUNC_DATA *, OBJ_ANIME_SEQ *): it calls fptosi, strcpy, sceVu0CopyVector,
    // sceVu0SubVector, sceVu0ScaleVector, InitObjAnime.
    DC_FUNCTION(0x166010, "InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ", int, InitObjAnime4, (int a0, int a1, Pointer<EditPartFunction> a2, Pointer<ObjAnimeSeq> a3))
    {
        Frame<0x70> frame;
        if (a2->kind != 6)
            return 0;
        a3->type = fptosi(asFloat(a2->point.x));
        a3->mode = fptosi(asFloat(a2->point.y));
        strcpy(a3.address, a2.address + 48);
        sceVu0CopyVector(a3.address + 32, a2.address + 80);
        int fptosi2 = fptosi(asFloat(a2->point.z));
        if (fptosi2 > 0)
        {
            sceVu0SubVector(frame + 0x60, a2.address + 112, a2.address + 80);
            sceVu0ScaleVector(a3.address + 64, frame + 0x60, 1.0f / Float(fptosi2));
        }
        else
            sceVu0CopyVector(a3.address + 64, a2.address + 96);
        sceVu0CopyVector(a3.address + 48, a2.address + 112);
        InitObjAnime3(a0, a1, a3);
        if (fptosi2 > 0)
            sceVu0CopyVector(a3.address + 80, a2.address + 96);
        a3->word88 = a2->mapFlag;
        return 1;
    }

    // end_check(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x166170, "end_check__Ffff", int, end_check, (Float a0, Float a1, Float a2))
    {
        if (a2 <= 0.0f)
        {
            if (a0 < a1)
                return 1;
            return 0;
        }
        if (a0 <= a1)
            return 0;
        return 1;
    }

    // OBJ_ANIME_SEQ::OBJ_ANIME_SEQ(): it calls OBJ_ANIME_SEQ::Initialize.
    DC_FUNCTION(0x165cb0, "__ct__13OBJ_ANIME_SEQFv", int, OBJ_ANIME_SEQ_construct, (int self))
    {
        OBJ_ANIME_SEQ_Initialize(self);
        return self;
    }
}
