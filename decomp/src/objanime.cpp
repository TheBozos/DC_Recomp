// The map's animated objects (OBJ_ANIME_SEQ: a part turning, swaying or shaking, a map's script sets them going), and
// the switch that stops them all. The switch left guest RAM for the native world (world.h: objAnimeStopped); these
// three are its only readers and writers. The sequences themselves stay in guest memory.
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x165ce0, "ObjAnimeAllStop__Fv", leaf, none)
    {
        call.ctx->r[3].ud[0] = 1;
        world().objAnimeStopped = 1;
    }

    DC_ROUTINE(0x165cf0, "ObjAnimeAllStart__Fv", leaf, none)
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
    DC_ROUTINE(0x165c90, "Initialize__13OBJ_ANIME_SEQFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(ObjAnimeSeq, type, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(ObjAnimeSeq, word88, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // InitObjAnime(CFrame *, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_ROUTINE(0x165d00, "InitObjAnime__FP6CFrameP13OBJ_ANIME_SEQ", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x165d1c: goto L165d1c;
        case 0x165d6c: goto L165d6c;
        case 0x165dac: goto L165dac;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        r[3] = {};
        goto L165d2c;
        for (;;)
        {
        L165d1c:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
            DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[2].uw[0] + 0x60) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L165d2c:
            r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x165d1c))
                return;
        }
        r[2].ud[0] = sx(DC_FIELD(ObjAnimeSeq, type, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ObjAnimeSeq, frameName, call.ram, r[16].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x128700, 0x165d6c)) // CFrame::SearchFrame
                    return;
            L165d6c:
                DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
                DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[2].uw[0] + 0x60) = r[4].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(ObjAnimeSeq, frames[0], call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L165db0;
            }
            r[4].ud[0] = sx(r[16].uw[0] + 0x50);
            r[5].ud[0] = sx(r[16].uw[0] + 0x20);
            if (call.callGuest(8, 0x121830, 0x165dac)) // sceVu0CopyVector
                return;
        L165dac:
            r[2].ud[0] = 1;
        }
    L165db0:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x165d00, 0x165d1c, 0x165d6c, 0x165dac);

    // InitObjAnime(CFrame **, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_ROUTINE(0x165dd0, "InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x165e18: goto L165e18;
        case 0x165e78: goto L165e78;
        case 0x165e40: goto L165e40;
        case 0x165ea8: goto L165ea8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[2].ud[0] = sx(DC_FIELD(ObjAnimeSeq, type, call.ram, r[5].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            goto L165e28;
            for (;;)
            {
            L165e18:
                r[2].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
                DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[2].uw[0] + 0x60) = 0;
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L165e28:
                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x165e18))
                    return;
            }
            r[16] = {};
            goto L165e8c;
            for (;;)
            {
            L165e40:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[19].ud[0] = sx(r[2].uw[0] + 0x60);
                DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[2].uw[0] + 0x60) = 0;
                r[2].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ObjAnimeSeq, frameName, call.ram, r[17].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        r[5] = r[17];
                        if (call.callGuest(8, 0x128700, 0x165e78)) // CFrame::SearchFrame
                            return;
                    L165e78:
                        DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[19].uw[0]) = r[2].uw[0];
                        goto L165e88;
                    }
                    DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[19].uw[0]) = r[4].uw[0];
                }
            L165e88:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L165e8c:
                r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x165e40))
                    return;
            }
            r[4].ud[0] = sx(r[17].uw[0] + 0x50);
            r[5].ud[0] = sx(r[17].uw[0] + 0x20);
            if (call.callGuest(8, 0x121830, 0x165ea8)) // sceVu0CopyVector
                return;
        L165ea8:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x165dd0, 0x165e18, 0x165e78, 0x165e40, 0x165ea8);

    // InitObjAnime(CFrame **, int, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_ROUTINE(0x165ed0, "InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x165f34: goto L165f34;
        case 0x165f88: goto L165f88;
        case 0x165f5c: goto L165f5c;
        case 0x165fe0: goto L165fe0;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = {};
        r[2].ud[0] = sx(DC_FIELD(ObjAnimeSeq, type, call.ram, r[6].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[19].ud[0]) < 11 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[19].ud[0] = 0xa;
            }
            r[16] = {};
            goto L165f44;
            for (;;)
            {
            L165f34:
                r[2].ud[0] = sx((r[16].uw[0] << 2) + r[18].uw[0]);
                DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[2].uw[0] + 0x60) = 0;
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L165f44:
                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x165f34))
                    return;
            }
            r[16] = {};
            goto L165fc4;
            for (;;)
            {
            L165f5c:
                r[2].ud[0] = sx(r[20].uw[0] + (r[16].uw[0] << 2));
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ObjAnimeSeq, frameName, call.ram, r[18].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        r[5] = r[18];
                        if (call.callGuest(8, 0x128700, 0x165f88)) // CFrame::SearchFrame
                            return;
                    L165f88:
                        r[3].ud[0] = sx((r[17].uw[0] << 2) + r[18].uw[0]);
                        DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[3].uw[0] + 0x60) = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = sx((r[17].uw[0] << 2) + r[18].uw[0]);
                        DC_ELEMENT(ObjAnimeSeq, frames, call.ram, r[2].uw[0] + 0x60) = r[4].uw[0];
                    }
                    r[2].ud[0] = sx(DC_ELEMENT(ObjAnimeSeq, frames, call.ram, ((r[17].uw[0] << 2) + r[18].uw[0]) + 0x60));
                    if (r[2].ud[0] != 0)
                    {
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L165fc4:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x165f5c))
                    return;
            }
            r[4].ud[0] = sx(r[18].uw[0] + 0x50);
            r[5].ud[0] = sx(r[18].uw[0] + 0x20);
            if (call.callGuest(8, 0x121830, 0x165fe0)) // sceVu0CopyVector
                return;
        L165fe0:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x165ed0, 0x165f34, 0x165f88, 0x165f5c, 0x165fe0);

    // InitObjAnime(CFrame **, int, EPARTS_FUNC_DATA *, OBJ_ANIME_SEQ *): it calls fptosi, strcpy, sceVu0CopyVector,
    // sceVu0SubVector, sceVu0ScaleVector, InitObjAnime.
    DC_ROUTINE(0x166010, "InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x166064: goto L166064;
        case 0x166074: goto L166074;
        case 0x166088: goto L166088;
        case 0x166098: goto L166098;
        case 0x1660a4: goto L1660a4;
        case 0x1660c4: goto L1660c4;
        case 0x1660ec: goto L1660ec;
        case 0x166104: goto L166104;
        case 0x166114: goto L166114;
        case 0x166128: goto L166128;
        case 0x166140: goto L166140;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[6].uw[0]));
        r[2].ud[0] = 6;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            f[12] = DC_FIELD(EditPartFunction, point.x, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x166064)) // fptosi
                return;
        L166064:
            DC_FIELD(ObjAnimeSeq, type, call.ram, r[16].uw[0]) = r[2].uw[0];
            f[12] = DC_FIELD(EditPartFunction, point.y, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x166074)) // fptosi
                return;
        L166074:
            DC_FIELD(ObjAnimeSeq, mode, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(r[17].uw[0] + 0x30);
            r[4] = r[16];
            if (call.callGuest(8, 0x105568, 0x166088)) // strcpy
                return;
        L166088:
            r[4].ud[0] = sx(r[16].uw[0] + 0x20);
            r[5].ud[0] = sx(r[17].uw[0] + 0x50);
            if (call.callGuest(8, 0x121830, 0x166098)) // sceVu0CopyVector
                return;
        L166098:
            f[12] = DC_FIELD(EditPartFunction, point.z, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1660a4)) // fptosi
                return;
        L1660a4:
            r[20] = r[2];
            if (sd(r[20].ud[0]) > 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(r[17].uw[0] + 0x70);
                r[6].ud[0] = sx(r[17].uw[0] + 0x50);
                if (call.callGuest(8, 0x1217b8, 0x1660c4)) // sceVu0SubVector
                    return;
            L1660c4:
                r[2].ud[0] = 0x3f800000;
                f[1] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(r[20].uw[0]);
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(r[16].uw[0] + 0x40);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x1217e8, 0x1660ec)) // sceVu0ScaleVector
                    return;
            L1660ec:
            }
            else
            {
                r[4].ud[0] = sx(r[16].uw[0] + 0x40);
                r[5].ud[0] = sx(r[17].uw[0] + 0x60);
                if (call.callGuest(8, 0x121830, 0x166104)) // sceVu0CopyVector
                    return;
            }
        L166104:
            r[4].ud[0] = sx(r[16].uw[0] + 0x30);
            r[5].ud[0] = sx(r[17].uw[0] + 0x70);
            if (call.callGuest(8, 0x121830, 0x166114)) // sceVu0CopyVector
                return;
        L166114:
            r[4] = r[19];
            r[5] = r[18];
            r[6] = r[16];
            if (call.callGuest(8, 0x165ed0, 0x166128)) // InitObjAnime
                return;
        L166128:
            if (sd(r[20].ud[0]) > 0)
            {
                r[4].ud[0] = sx(r[16].uw[0] + 0x50);
                r[5].ud[0] = sx(r[17].uw[0] + 0x60);
                if (call.callGuest(8, 0x121830, 0x166140)) // sceVu0CopyVector
                    return;
            }
        L166140:
            DC_FIELD(ObjAnimeSeq, word88, call.ram, r[16].uw[0]) = DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]);
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x166010, 0x166064, 0x166074, 0x166088, 0x166098, 0x1660a4, 0x1660c4, 0x1660ec, 0x166104, 0x166114,
               0x166128, 0x166140);

    // end_check(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x166170, "end_check__Ffff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[14], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1661b0;
        }
        {
            const bool c = bozo::ps2f::le(f[12], f[13]);
            call.leaveCondition(c);
            if (c)
                goto L1661a4;
        }
        r[2].ud[0] = 1;
        goto L1661a8;
    L1661a4:
        r[2] = {};
    L1661a8:
        goto L1661d0;
    L1661b0:
        {
            const bool c = bozo::ps2f::lt(f[12], f[13]);
            call.leaveCondition(c);
            if (!c)
                goto L1661cc;
        }
        r[2].ud[0] = 1;
        goto L1661d0;
    L1661cc:
        r[2] = {};
    L1661d0:
        return;
    }

    // OBJ_ANIME_SEQ::OBJ_ANIME_SEQ(): it calls OBJ_ANIME_SEQ::Initialize.
    DC_ROUTINE(0x165cb0, "__ct__13OBJ_ANIME_SEQFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x165cc8: goto L165cc8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x165c90, 0x165cc8)) // OBJ_ANIME_SEQ::Initialize
            return;
    L165cc8:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x165cb0, 0x165cc8);
}
