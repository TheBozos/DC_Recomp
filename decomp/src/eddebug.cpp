// The town editor's debug print and debug camera (EdD...): a debug font's text (AddStr, EdDPrint, EdDPrintVector),
// drawn each frame with a frame count (EdDDrawFont), written out (EdOutPutFile), and the pad-driven camera
// (EdDMoveCamera, EdDMoveCameraRef). What they keep in globals (the debug flag, the font, the frame count and its
// first-call byte) left guest RAM for the native world (world.h: edDebug...); these are its only readers and writers.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"
#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kSprintf = 0x105058, kStrlen = 0x105680, kStrcpy = 0x105568, kEdDPrint = 0x170510,
                           kAddStr = 0x1703d0, kOpen = 0x117e18, kWrite = 0x118460, kClose = 0x117fd8,
                           kFptodp = 0x111240;
        constexpr uint32_t kSub = 0x1217b8, kAdd = 0x1217a0, kScale = 0x1217e8, kSqrtf = 0x11de68, kAtan2f = 0x11dd40,
                           kCosf = 0x11d6b0, kSinf = 0x11d8a0, kPad = 0x1cbc540, kStickX = 0x12b710,
                           kStickY = 0x12b6d0, kStickZ = 0x12b750, kButton = 0x12b810, kGetProjection = 0x12d990,
                           kSetProjection = 0x12d960, kFrameCtor = 0x12a1c0, kSetFramePos = 0x127ee0,
                           kDrawBound = 0x170fa0;
        constexpr uint32_t kSpeed = 0x2a1a14; // gp - 0x7DDC, .sdata: the camera's sideways speed
        constexpr uint32_t kSign = 0x80000000;
        constexpr std::initializer_list<Call::Save> kCameraSaves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // a0 the pad (0x1CBC540), as the original makes it (v0 0x1CC0000 first).
        void pad(const Call &call)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
        }

        void saveFloats(const Call &call)
        {
            for (uint32_t i = 0; i < 5; ++i)
                word(call, call.sp() + i * 4) = call.ctx->fu[20 + i];
        }
        void restoreFloats(const Call &call)
        {
            for (uint32_t i = 0; i < 5; ++i)
                call.ctx->fu[20 + i] = word(call, call.sp() + i * 4);
        }

        // The camera's distance (f20, from the offset at sp + 0x60) is the caller's; this is its step: sp + 0x70
        // the move (x f22 cos + f24 sin, y f23, z f24 cos - f22 sin of the angle f21).
        void move(const Call &call, int part)
        {
            auto &f = call.ctx->fu;
            switch (part)
            {
            case 0: f[20] = bozo::fmul(call.ctx, f[22], f[0]); break;
            case 1:
                f[0] = bozo::fmul(call.ctx, f[24], f[0]);
                f[0] = bozo::fadd(call.ctx, f[20], f[0]);
                word(call, call.sp() + 0x70) = f[0];
                word(call, call.sp() + 0x74) = f[23];
                break;
            case 2: f[20] = bozo::fmul(call.ctx, f[24], f[0]); break;
            default:
                f[0] = bozo::fmul(call.ctx, f[22], f[0]);
                f[0] = bozo::fsub(call.ctx, f[20], f[0]);
                word(call, call.sp() + 0x78) = f[0];
                return;
            }
            f[12] = f[21];
        }

        // One corner (a0 its index) of the bound box drawn: each axis from the pair at sp + 0x2E8, w 1.
        void corner(const Call &call)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            for (uint32_t axis = 0; axis < 3; ++axis)
            {
                r[2].ud[0] = r[4].ud[0] & (1ull << axis);
                r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[0] = word(call, r[2].uw[0] + 0x2e8);
                if (axis == 0)
                {
                    r[2].ud[0] = sx(r[4].uw[0] << 4);
                    r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                }
                word(call, r[3].uw[0] + 0xb0 + axis * 4) = f[0];
            }
            r[2].ud[0] = 0x3f800000;
            word(call, r[3].uw[0] + 0xbc) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
    }

    // void EdDDebug(int): the debug print off.
    DC_ROUTINE(0x170250, "EdDDebug__Fi", leaf, none)
    {
        world().edDebugOn = 0;
    }

    // void EdDSetFont(CDebugFont *font).
    DC_ROUTINE(0x170260, "EdDSetFont__FP10CDebugFont", leaf, none)
    {
        world().edDebugFont = call.ctx->r[4].uw[0];
    }

    // void EdDDrawFont(): with a font, the frame count printed ("%d", 0x29A268) and, with the debug print on, the
    // font's text drawn (0x12E280's packet, 0x133070 at 0x1C75870, 0x13DF40); off, the text dropped.
    DC_ROUTINE(0x170270, "EdDDrawFont__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1702bc: goto printed;
        case 0x1702c8: goto added;
        case 0x1702ec: goto packet;
        case 0x170304: goto drawn;
        case 0x170310: goto out;
        default: break;
        }
        call.open(0x80, saves);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.edDebugStarted)));
        if (r[3].ud[0] == 0)
        {
            w.edDebugFrame = 0;
            r[3].ud[0] = 1;
            w.edDebugStarted = 1;
        }
        r[3].ud[0] = sx(w.edDebugFont);
        if (r[3].ud[0] == 0)
            goto out;
        r[6].ud[0] = sx(static_cast<uint32_t>(w.edDebugFrame));
        r[2].ud[0] = sx(r[6].uw[0] + 1);
        w.edDebugFrame = static_cast<int32_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29a268);
        if (call.callGuest(8, kSprintf, 0x1702bc))
            return;
    printed:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, kEdDPrint, 0x1702c8))
            return;
    added:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.edDebugOn));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(w.edDebugFont);
            word(call, r[3].uw[0] + 0x18) = 0;
            goto out;
        }
        if (call.callGuest(8, 0x12e280, 0x1702ec))
            return;
    packet:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5] = r[2];
        r[6].ud[0] = 0x1f;
        if (call.callGuest(8, 0x133070, 0x170304))
            return;
    drawn:
        r[4].ud[0] = sx(w.edDebugFont);
        if (call.callGuest(8, 0x13df40, 0x170310))
            return;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x170270, 0x1702bc, 0x1702c8, 0x1702ec, 0x170304, 0x170310);

    // void EdDCheck(): the font's text dropped past 500 characters.
    DC_ROUTINE(0x170320, "EdDCheck__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(world().edDebugFont);
        if (r[3].ud[0] == 0)
            return;
        r[4].ud[0] = sx(r[3].uw[0] + 0x18);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x18));
        r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 501 ? 1 : 0;
        if (r[1].ud[0] != 0)
            return;
        word(call, r[4].uw[0]) = 0;
    }

    // void EdOutPutFile(): with the debug print on and a font, its text written to a file (0x29A270, mode 0x602).
    DC_ROUTINE(0x170350, "EdOutPutFile__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x170388: goto opened;
        case 0x1703ac: goto written;
        case 0x1703b8: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.edDebugOn));
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(w.edDebugFont);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29a270);
        r[5].ud[0] = 0x602;
        if (call.callGuest(8, kOpen, 0x170388))
            return;
    opened:
        r[16] = r[2];
        if (static_cast<int64_t>(r[16].ud[0]) < 0)
            goto out;
        r[2].ud[0] = sx(w.edDebugFont);
        r[4] = r[16];
        r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x18));
        if (call.callGuest(8, kWrite, 0x1703ac))
            return;
    written:
        r[4] = r[16];
        if (call.callGuest(8, kClose, 0x1703b8))
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x170350, 0x170388, 0x1703ac, 0x1703b8);

    // int AddStr(CDebugFont *font, char *s): s appended to the font's text (+ 0x1C, its length + 0x18); the
    // length added to the debug font's (as the original does, the global's, not the argument's). s's length.
    DC_ROUTINE(0x1703d0, "AddStr__FP10CDebugFontPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1703f8: goto measured;
        case 0x170414: goto copied;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4], r[17] = r[5];
        r[4] = r[17];
        if (call.callGuest(8, kStrlen, 0x1703f8))
            return;
    measured:
        r[16] = r[2];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x18));
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[5] = r[17];
        if (call.callGuest(8, kStrcpy, 0x170414))
            return;
    copied:
        r[3].ud[0] = sx(world().edDebugFont);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x18));
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0] + 0x18) = r[2].uw[0];
        r[2] = r[16];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1703d0, 0x1703f8, 0x170414);

    // void EdDPrintVector(char *name, float *v): with the debug print on and a font, "name x y z" (0x29A280) added.
    DC_ROUTINE(0x170450, "EdDPrintVector__FPcPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x170494: goto x;
        case 0x1704a4: goto y;
        case 0x1704b4: goto z;
        case 0x1704d8: goto printed;
        case 0x1704e8: goto out;
        default: break;
        }
        call.open(0xd0, saves);
        r[16] = r[4], r[19] = r[5];
        r[3].ud[0] = sx(static_cast<uint32_t>(w.edDebugOn));
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(w.edDebugFont);
        if (r[3].ud[0] == 0)
            goto out;
        f[12] = word(call, r[19].uw[0]);
        if (call.callGuest(8, kFptodp, 0x170494))
            return;
    x:
        r[18] = r[2];
        f[12] = word(call, r[19].uw[0] + 4);
        if (call.callGuest(8, kFptodp, 0x1704a4))
            return;
    y:
        r[17] = r[2];
        f[12] = word(call, r[19].uw[0] + 8);
        if (call.callGuest(8, kFptodp, 0x1704b4))
            return;
    z:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[3].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29a280);
        r[6] = r[16], r[7] = r[18], r[8] = r[17], r[9] = r[2];
        if (call.callGuest(8, kSprintf, 0x1704d8))
            return;
    printed:
        r[4].ud[0] = sx(w.edDebugFont);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kAddStr, 0x1704e8))
            return;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x170450, 0x170494, 0x1704a4, 0x1704b4, 0x1704d8, 0x1704e8);

    // void EdDPrint(char *s): with the debug print on and a font, s added.
    DC_ROUTINE(0x170510, "EdDPrint__FPc", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x17053c)
            goto out;
        call.open(0x10, saves);
        r[5] = r[4];
        r[3].ud[0] = sx(static_cast<uint32_t>(w.edDebugOn));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(w.edDebugFont);
        if (r[4].ud[0] == 0)
            goto out;
        if (call.callGuest(8, kAddStr, 0x17053c))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x170510, 0x17053c);

    // void EdDMoveCamera(float *eye, float *ref): with the debug print on, the camera moved by the pad around ref
    // (sticks and buttons 8/4: sideways, at the speed 0x2A1A14 times the distance; 0x40: three times as fast;
    // 0x80 without 0xC: ref moved too), the projection by 0x2000/0x8000 (+-1, kept in 100..2000), and ref's bound
    // drawn.
    DC_ROUTINE(0x170550, "EdDMoveCamera__FPfPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        switch (call.from)
        {
        case 0x17059c: goto offset;
        case 0x1705b8: goto distance;
        case 0x1705cc: goto angle;
        case 0x1705e0: goto stickX;
        case 0x1705f8: goto left;
        case 0x17061c: goto right;
        case 0x170640: goto stickY;
        case 0x170654: goto stickZ;
        case 0x170664: goto cos1;
        case 0x170674: goto sin1;
        case 0x170690: goto cos2;
        case 0x1706a0: goto sin2;
        case 0x1706c0: goto fast;
        case 0x1706e0: goto scaled;
        case 0x1706f4: goto eyeMoved;
        case 0x170708: goto button80;
        case 0x170724: goto buttonC;
        case 0x170740: goto refMoved;
        case 0x170748: goto projection;
        case 0x170760: goto wider;
        case 0x17078c: goto narrower;
        case 0x1707f0: goto projected;
        case 0x1707fc: goto frameMade;
        case 0x170814: goto cornerNext;
        case 0x17088c: goto placed;
        case 0x170898: goto out;
        default: break;
        }
        call.open(0x2f0, kCameraSaves);
        saveFloats(call);
        r[17] = r[4], r[16] = r[5];
        r[3].ud[0] = sx(static_cast<uint32_t>(world().edDebugOn));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[17];
        if (call.callGuest(8, kSub, 0x17059c))
            return;
    offset:
        f[0] = word(call, call.sp() + 0x60);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[0]);
        r[18].ud[0] = sx(call.sp() + 0x68);
        f[0] = word(call, r[18].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, kSqrtf, 0x1705b8))
            return;
    distance:
        f[20] = f[0];
        f[12] = word(call, call.sp() + 0x60);
        f[13] = word(call, r[18].uw[0]);
        if (call.callGuest(8, kAtan2f, 0x1705cc))
            return;
    angle:
        f[21] = f[0];
        pad(call);
        if (call.callGuest(8, kStickX, 0x1705e0))
            return;
    stickX:
        f[22] = f[0] ^ kSign;
        pad(call);
        r[5].ud[0] = 8;
        if (call.callGuest(8, kButton, 0x1705f8))
            return;
    left:
        if (r[2].ud[0] != 0)
        {
            f[0] = word(call, kSpeed);
            f[22] = bozo::fmul(call.ctx, f[0], f[20]);
        }
        pad(call);
        r[5].ud[0] = 4;
        if (call.callGuest(8, kButton, 0x17061c))
            return;
    right:
        if (r[2].ud[0] != 0)
        {
            f[1] = f[20] ^ kSign;
            f[0] = word(call, kSpeed);
            f[22] = bozo::fmul(call.ctx, f[0], f[1]);
        }
        pad(call);
        if (call.callGuest(8, kStickY, 0x170640))
            return;
    stickY:
        f[23] = f[0] ^ kSign;
        pad(call);
        if (call.callGuest(8, kStickZ, 0x170654))
            return;
    stickZ:
        f[24] = f[0] ^ kSign;
        f[12] = f[21];
        if (call.callGuest(8, kCosf, 0x170664))
            return;
    cos1:
        move(call, 0);
        if (call.callGuest(8, kSinf, 0x170674))
            return;
    sin1:
        move(call, 1);
        if (call.callGuest(8, kCosf, 0x170690))
            return;
    cos2:
        move(call, 2);
        if (call.callGuest(8, kSinf, 0x1706a0))
            return;
    sin2:
        move(call, 3);
        pad(call);
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, kButton, 0x1706c0))
            return;
    fast:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x40400000;
            f[12] = 0x40400000;
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5] = r[4];
            if (call.callGuest(8, kScale, 0x1706e0))
                return;
        }
    scaled:
        r[4] = r[17], r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, kAdd, 0x1706f4))
            return;
    eyeMoved:
        pad(call);
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, kButton, 0x170708))
            return;
    button80:
        if (r[2].ud[0] == 0)
            goto refMoved;
        pad(call);
        r[5].ud[0] = 0xc;
        if (call.callGuest(8, kButton, 0x170724))
            return;
    buttonC:
        if (r[2].ud[0] != 0)
            goto refMoved;
        r[4] = r[16], r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, kAdd, 0x170740))
            return;
    refMoved:
        if (call.callGuest(8, kGetProjection, 0x170748))
            return;
    projection:
        f[20] = f[0];
        pad(call);
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, kButton, 0x170760))
            return;
    wider:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000;
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        }
        pad(call);
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, kButton, 0x17078c))
            return;
    narrower:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000;
            f[20] = bozo::fsub(call.ctx, f[20], f[0]);
        }
        r[2].ud[0] = 0x42c80000;
        f[0] = 0x42c80000;
        if (cond(bozo::ps2f::lt(f[20], f[0])))
            f[20] = f[0];
        r[2].ud[0] = 0x44fa0000;
        f[0] = 0x44fa0000;
        if (!cond(bozo::ps2f::le(f[20], f[0])))
            f[20] = f[0];
        f[12] = f[20];
        if (call.callGuest(8, kSetProjection, 0x1707f0))
            return;
    projected:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kFrameCtor, 0x1707fc))
            return;
    frameMade:
        r[3].ud[0] = sx(call.sp() + 0x2e8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, 0x2a1f28};
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x170814))
                return;
        cornerNext:
            corner(call);
        }
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[16];
        if (call.callGuest(8, kSetFramePos, 0x17088c))
            return;
    placed:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kDrawBound, 0x170898))
            return;
    out:
        restoreFloats(call);
        call.close(0x2f0, kCameraSaves);
    }
    DC_RESUMES(0x170550, 0x17059c, 0x1705b8, 0x1705cc, 0x1705e0, 0x1705f8, 0x17061c, 0x170640, 0x170654, 0x170664,
        0x170674, 0x170690, 0x1706a0, 0x1706c0, 0x1706e0, 0x1706f4, 0x170708, 0x170724, 0x170740, 0x170748, 0x170760,
        0x17078c, 0x1707f0, 0x1707fc, 0x170814, 0x17088c, 0x170898);

    // void EdDMoveCameraRef(float *eye, float *ref): EdDMoveCamera turned around: ref moved (sideways the other
    // way, y unturned), eye with it on 0x80 without 0xC; no projection change; the bound at eye, from 0x2A1F30.
    DC_ROUTINE(0x1708d0, "EdDMoveCameraRef__FPfPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x17091c: goto offset;
        case 0x170938: goto distance;
        case 0x17094c: goto angle;
        case 0x170960: goto stickX;
        case 0x170978: goto left;
        case 0x1709a0: goto right;
        case 0x1709c0: goto stickY;
        case 0x1709d4: goto stickZ;
        case 0x1709e4: goto cos1;
        case 0x1709f4: goto sin1;
        case 0x170a10: goto cos2;
        case 0x170a20: goto sin2;
        case 0x170a40: goto refMoved;
        case 0x170a54: goto button80;
        case 0x170a70: goto buttonC;
        case 0x170a8c: goto eyeMoved;
        case 0x170a98: goto frameMade;
        case 0x170ab0: goto cornerNext;
        case 0x170b28: goto placed;
        case 0x170b34: goto out;
        default: break;
        }
        call.open(0x2f0, kCameraSaves);
        saveFloats(call);
        r[17] = r[4], r[16] = r[5];
        r[3].ud[0] = sx(static_cast<uint32_t>(world().edDebugOn));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[17];
        if (call.callGuest(8, kSub, 0x17091c))
            return;
    offset:
        f[0] = word(call, call.sp() + 0x60);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[0]);
        r[18].ud[0] = sx(call.sp() + 0x68);
        f[0] = word(call, r[18].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, kSqrtf, 0x170938))
            return;
    distance:
        f[20] = f[0];
        f[12] = word(call, call.sp() + 0x60);
        f[13] = word(call, r[18].uw[0]);
        if (call.callGuest(8, kAtan2f, 0x17094c))
            return;
    angle:
        f[21] = f[0];
        pad(call);
        if (call.callGuest(8, kStickX, 0x170960))
            return;
    stickX:
        f[22] = f[0] ^ kSign;
        pad(call);
        r[5].ud[0] = 8;
        if (call.callGuest(8, kButton, 0x170978))
            return;
    left:
        if (r[2].ud[0] != 0)
        {
            f[1] = f[20] ^ kSign;
            f[0] = word(call, kSpeed);
            f[22] = bozo::fmul(call.ctx, f[0], f[1]);
        }
        pad(call);
        r[5].ud[0] = 4;
        if (call.callGuest(8, kButton, 0x1709a0))
            return;
    right:
        if (r[2].ud[0] != 0)
        {
            f[0] = word(call, kSpeed);
            f[22] = bozo::fmul(call.ctx, f[0], f[20]);
        }
        pad(call);
        if (call.callGuest(8, kStickY, 0x1709c0))
            return;
    stickY:
        f[23] = f[0];
        pad(call);
        if (call.callGuest(8, kStickZ, 0x1709d4))
            return;
    stickZ:
        f[24] = f[0] ^ kSign;
        f[12] = f[21];
        if (call.callGuest(8, kCosf, 0x1709e4))
            return;
    cos1:
        move(call, 0);
        if (call.callGuest(8, kSinf, 0x1709f4))
            return;
    sin1:
        move(call, 1);
        if (call.callGuest(8, kCosf, 0x170a10))
            return;
    cos2:
        move(call, 2);
        if (call.callGuest(8, kSinf, 0x170a20))
            return;
    sin2:
        move(call, 3);
        r[4] = r[16], r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, kAdd, 0x170a40))
            return;
    refMoved:
        pad(call);
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, kButton, 0x170a54))
            return;
    button80:
        if (r[2].ud[0] == 0)
            goto eyeMoved;
        pad(call);
        r[5].ud[0] = 0xc;
        if (call.callGuest(8, kButton, 0x170a70))
            return;
    buttonC:
        if (r[2].ud[0] != 0)
            goto eyeMoved;
        r[4] = r[17], r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, kAdd, 0x170a8c))
            return;
    eyeMoved:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kFrameCtor, 0x170a98))
            return;
    frameMade:
        r[3].ud[0] = sx(call.sp() + 0x2e8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, 0x2a1f30};
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x170ab0))
                return;
        cornerNext:
            corner(call);
        }
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[16];
        if (call.callGuest(8, kSetFramePos, 0x170b28))
            return;
    placed:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kDrawBound, 0x170b34))
            return;
    out:
        restoreFloats(call);
        call.close(0x2f0, kCameraSaves);
    }
    DC_RESUMES(0x1708d0, 0x17091c, 0x170938, 0x17094c, 0x170960, 0x170978, 0x1709a0, 0x1709c0, 0x1709d4, 0x1709e4,
        0x1709f4, 0x170a10, 0x170a20, 0x170a40, 0x170a54, 0x170a70, 0x170a8c, 0x170a98, 0x170ab0, 0x170b28, 0x170b34);
}
