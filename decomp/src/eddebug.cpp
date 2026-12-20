// The town editor's debug print and debug camera (EdD...): a debug font's text (AddStr, EdDPrint, EdDPrintVector),
// drawn each frame with a frame count (EdDDrawFont), written out (EdOutPutFile), and the pad-driven camera
// (EdDMoveCamera, EdDMoveCameraRef). What they keep in globals (the debug flag, the font, the frame count and its
// first-call byte) left guest RAM for the native world (world.h: edDebug...); these are its only readers and writers.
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }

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
            DC_FIELD(CDebugFont, textLen, call.ram, r[3].uw[0]) = 0;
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
        r[3].ud[0] = sx(DC_FIELD(CDebugFont, textLen, call.ram, r[3].uw[0]));
        r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 501 ? 1 : 0;
        if (r[1].ud[0] != 0)
            return;
        DC_MEMBER(CDebugFont, textLen, call.ram, r[4].uw[0]) = 0;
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
        r[6].ud[0] = sx(DC_FIELD(CDebugFont, textLen, call.ram, r[2].uw[0]));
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
        r[2].ud[0] = sx(DC_FIELD(CDebugFont, textLen, call.ram, r[3].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        DC_FIELD(CDebugFont, textLen, call.ram, r[3].uw[0]) = r[2].uw[0];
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
        r[2].ud[0] = moveCameraSigns(call.ram).signs;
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
        r[2].ud[0] = moveCameraRefSigns(call.ram).signs;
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

    // CEditArea::Clear(): a leaf (no calls).
    DC_ROUTINE(0x16ffc0, "Clear__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x16ffd8: goto L16ffd8;
        case 0x16ffcc: goto L16ffcc;
        default: break;
        }
        r[7] = {};
        goto L170030;
    L16ffcc:
        r[8] = {};
        goto L17001c;
    L16ffd8:
        r[6].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[7].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[7].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[8].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[8].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0] + 0x28) = r[6].uw[0];
        word(call, r[3].uw[0] + 0x2c) = 0;
        word(call, r[3].uw[0] + 0x30) = 0;
        word(call, r[3].uw[0] + 0x34) = r[6].uw[0];
        word(call, r[3].uw[0] + 0x38) = r[6].uw[0];
        word(call, r[3].uw[0] + 0x3c) = r[6].uw[0];
        word(call, r[3].uw[0] + 0x40) = r[6].uw[0];
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L17001c:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[3].ud[0] = sd(r[8].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x16ffd8))
                return;
            goto L16ffd8;
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L170030:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[3].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x16ffcc))
                return;
            goto L16ffcc;
        }
        r[3].ud[0] = 1;
        word(call, r[4].uw[0] + 0x2050) = r[3].uw[0];
        r[3].ud[0] = 4;
        word(call, r[4].uw[0] + 0x2054) = r[3].uw[0];
        return;
    }
    DC_RESUMES(0x16ffc0, 0x16ffd8, 0x16ffcc);

    // CEditArea::Initialize(): it calls CEditArea::SetOffset, CEditArea::SetSize, CEditArea::Clear.
    DC_ROUTINE(0x170060, "Initialize__9CEditAreaFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x170088: goto L170088;
        case 0x1700ac: goto L1700ac;
        case 0x1700bc: goto L1700bc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x170130, 0x170088)) // CEditArea::SetOffset
            return;
    L170088:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        f[13] = f[12];
        r[4] = r[16];
        r[5].ud[0] = 0x10;
        r[6] = r[5];
        if (call.callGuest(8, 0x16d860, 0x1700ac)) // CEditArea::SetSize
            return;
    L1700ac:
        DC_FIELD(CEditArea, gridFrame, call.ram, r[16].uw[0]) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x16ffc0, 0x1700bc)) // CEditArea::Clear
            return;
    L1700bc:
        DC_FIELD(CEditArea, mapNo, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CEditArea, areaId, call.ram, r[16].uw[0]) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x170060, 0x170088, 0x1700ac, 0x1700bc);

    // CEditArea::SetMapInfo(int, int): a leaf (no calls).
    DC_ROUTINE(0x1700e0, "SetMapInfo__9CEditAreaFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CEditArea, mapNo, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CEditArea, areaId, call.ram, r[4].uw[0]) = r[6].uw[0];
        return;
    }

    // CEditArea::GetMapNo(): a leaf (no calls).
    DC_ROUTINE(0x1700f0, "GetMapNo__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, mapNo, call.ram, r[4].uw[0]));
        return;
    }

    // CEditArea::GetAreaID(): a leaf (no calls).
    DC_ROUTINE(0x170100, "GetAreaID__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, areaId, call.ram, r[4].uw[0]));
        return;
    }

    // CEditArea::SetGridFrame(CFrameVu1 *): a leaf (no calls).
    DC_ROUTINE(0x170110, "SetGridFrame__9CEditAreaFP9CFrameVu1", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CEditArea, gridFrame, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CEditArea::GetGridFrame(): a leaf (no calls).
    DC_ROUTINE(0x170120, "GetGridFrame__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, gridFrame, call.ram, r[4].uw[0]));
        return;
    }

    // CEditArea::SetOffset(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x170130, "SetOffset__9CEditAreaFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CEditArea, offsetX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CEditArea, offsetY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CEditArea, offsetZ, call.ram, r[4].uw[0]) = f[14];
        return;
    }

    // CEditArea::GetOffset(float *): a leaf (no calls).
    DC_ROUTINE(0x170150, "GetOffset__9CEditAreaFPf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CEditArea, offsetX, call.ram, r[4].uw[0]);
        word(call, r[5].uw[0]) = f[0];
        f[0] = DC_FIELD(CEditArea, offsetY, call.ram, r[4].uw[0]);
        word(call, r[5].uw[0] + 0x4) = f[0];
        f[0] = DC_FIELD(CEditArea, offsetZ, call.ram, r[4].uw[0]);
        word(call, r[5].uw[0] + 0x8) = f[0];
        return;
    }

    // CEditArea::GetWidth(): a leaf (no calls).
    DC_ROUTINE(0x170170, "GetWidth__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, width, call.ram, r[4].uw[0]));
        return;
    }

    // CEditArea::GetHeight(): a leaf (no calls).
    DC_ROUTINE(0x170180, "GetHeight__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CEditArea, height, call.ram, r[4].uw[0]));
        return;
    }

    // CEditArea::AddAlt(int, int, int): it calls CEditArea::GetAlt_i, CEditArea::SetAlt.
    DC_ROUTINE(0x170190, "AddAlt__9CEditAreaFiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1701c0: goto L1701c0;
        case 0x1701d8: goto L1701d8;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        if (call.callGuest(8, 0x16dce0, 0x1701c0)) // CEditArea::GetAlt_i
            return;
    L1701c0:
        r[7].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4] = r[19];
        r[5] = r[18];
        r[6] = r[17];
        if (call.callGuest(8, 0x16dc50, 0x1701d8)) // CEditArea::SetAlt
            return;
    L1701d8:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x170190, 0x1701c0, 0x1701d8);

    // CEditArea::GetUnitSize(): a leaf (no calls).
    DC_ROUTINE(0x170200, "GetUnitSize__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CEditArea, unitSize, call.ram, r[4].uw[0]);
        return;
    }

    // CEditArea::GetUnitAlt(): a leaf (no calls).
    DC_ROUTINE(0x170210, "GetUnitAlt__9CEditAreaFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CEditArea, unitAlt, call.ram, r[4].uw[0]);
        return;
    }

    // EdDMoveChara(CCharacter *, CCamera *): it calls CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, atan2f,
    // CGamePad::GetLXf, CGamePad::GetRYf, CGamePad::GetLYf, CGamePad::On and others.
    DC_ROUTINE(0x170b70, "EdDMoveChara__FP10CCharacterP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x170bc0: goto L170bc0;
        case 0x170bd8: goto L170bd8;
        case 0x170be8: goto L170be8;
        case 0x170bf8: goto L170bf8;
        case 0x170c0c: goto L170c0c;
        case 0x170c1c: goto L170c1c;
        case 0x170c38: goto L170c38;
        case 0x170c4c: goto L170c4c;
        case 0x170c60: goto L170c60;
        case 0x170c78: goto L170c78;
        case 0x170ca4: goto L170ca4;
        case 0x170d14: goto L170d14;
        case 0x170d24: goto L170d24;
        case 0x170d40: goto L170d40;
        case 0x170d50: goto L170d50;
        case 0x170d70: goto L170d70;
        case 0x170d94: goto L170d94;
        case 0x170da8: goto L170da8;
        case 0x170dc0: goto L170dc0;
        case 0x170dd8: goto L170dd8;
        case 0x170dec: goto L170dec;
        case 0x170e04: goto L170e04;
        case 0x170e2c: goto L170e2c;
        case 0x170e44: goto L170e44;
        case 0x170e68: goto L170e68;
        case 0x170ea4: goto L170ea4;
        case 0x170ec8: goto L170ec8;
        case 0x170f40: goto L170f40;
        case 0x170f58: goto L170f58;
        case 0x170f64: goto L170f64;
        default: break;
        }
        call.open(0x330, saves);
        word(call, call.sp() + 0x14) = f[25];
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        if (r[18].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x170bc0))
                return;
        L170bc0:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x170bd8))
                return;
        L170bd8:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x124670, 0x170be8)) // CCamera::GetPos
                return;
        L170be8:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x1246a0, 0x170bf8)) // CCamera::GetRef
                return;
        L170bf8:
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x1217b8, 0x170c0c)) // sceVu0SubVector
                return;
        L170c0c:
            f[12] = word(call, call.sp() + 0xa0);
            f[13] = word(call, call.sp() + 0xa8);
            if (call.callGuest(8, 0x11dd40, 0x170c1c)) // atan2f
                return;
        L170c1c:
            f[20] = f[0];
            r[2].ud[0] = 0x3f000000;
            f[21] = r[2].uw[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b710, 0x170c38)) // CGamePad::GetLXf
                return;
        L170c38:
            f[22] = f[0] ^ 0x80000000;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b6d0, 0x170c4c)) // CGamePad::GetRYf
                return;
        L170c4c:
            f[23] = f[0] ^ 0x80000000;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b750, 0x170c60)) // CGamePad::GetLYf
                return;
        L170c60:
            f[24] = f[0] ^ 0x80000000;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x12b810, 0x170c78)) // CGamePad::On
                return;
        L170c78:
            if (r[2].ud[0] != 0)
            {
                f[1] = word(call, call.sp() + 0x94);
                f[0] = gpWord(call, -0x7d5c);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x94) = f[0];
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x12b810, 0x170ca4)) // CGamePad::On
                return;
        L170ca4:
            if (r[2].ud[0] != 0)
            {
                f[1] = word(call, call.sp() + 0x94);
                f[0] = gpWord(call, -0x7d58);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x94) = f[0];
            }
            r[16].ud[0] = sx(call.sp() + 0x94);
            f[1] = word(call, r[16].uw[0]);
            f[0] = gpWord(call, -0x7ed8);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L170ce4;
            }
            f[0] = gpWord(call, -0x7dec);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[16].uw[0]) = f[0];
        L170ce4:
            f[1] = word(call, r[16].uw[0]);
            f[0] = gpWord(call, -0x7d54);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L170d08;
            }
            f[0] = gpWord(call, -0x7d50);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[16].uw[0]) = f[0];
        L170d08:
            f[12] = f[20];
            if (call.callGuest(8, 0x11d6b0, 0x170d14)) // cosf
                return;
        L170d14:
            f[25] = bozo::fmul(call.ctx, f[22], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x11d8a0, 0x170d24)) // sinf
                return;
        L170d24:
            f[0] = bozo::fmul(call.ctx, f[24], f[0]);
            f[0] = bozo::fadd(call.ctx, f[25], f[0]);
            word(call, call.sp() + 0xb0) = f[0];
            word(call, call.sp() + 0xb4) = f[23];
            f[12] = f[20];
            if (call.callGuest(8, 0x11d6b0, 0x170d40)) // cosf
                return;
        L170d40:
            f[23] = bozo::fmul(call.ctx, f[24], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x11d8a0, 0x170d50)) // sinf
                return;
        L170d50:
            f[0] = bozo::fmul(call.ctx, f[22], f[0]);
            f[0] = bozo::fsub(call.ctx, f[23], f[0]);
            word(call, call.sp() + 0xb8) = f[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x12b810, 0x170d70)) // CGamePad::On
                return;
        L170d70:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f800000;
                f[21] = r[2].uw[0];
            }
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5] = r[4];
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x170d94)) // sceVu0ScaleVector
                return;
        L170d94:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = r[4];
            r[6].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x1217a0, 0x170da8)) // sceVu0AddVector
                return;
        L170da8:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x170dc0))
                return;
        L170dc0:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x170dd8))
                return;
        L170dd8:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x12b870, 0x170dec)) // CGamePad::Down
                return;
        L170dec:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x121830, 0x170e04)) // sceVu0CopyVector
                    return;
            L170e04:
                f[1] = gpWord(call, -0x7f2c);
                f[0] = DC_FIELD(CCharacter, shopTalkScale, call.ram, r[18].uw[0]);
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = word(call, call.sp() + 0x84);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0x84) = f[0];
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x124310, 0x170e2c)) // CCamera::SetRef
                    return;
            }
        L170e2c:
            f[20] = DC_FIELD(CCharacter, ambientAddR, call.ram, r[18].uw[0]);
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 2;
            if (call.callGuest(8, 0x12b810, 0x170e44)) // CGamePad::On
                return;
        L170e44:
            if (r[2].ud[0] != 0)
            {
                f[0] = gpWord(call, -0x7f80);
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x12b810, 0x170e68)) // CGamePad::On
                return;
        L170e68:
            if (r[2].ud[0] != 0)
            {
                f[0] = gpWord(call, -0x7f80);
                f[20] = bozo::fsub(call.ctx, f[20], f[0]);
            }
            f[0] = DC_FIELD(CCharacter, ambientAddR, call.ram, r[18].uw[0]);
            {
                const bool c = bozo::ps2f::eq(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L170e98;
            }
            DC_FIELD(CCharacter, ambientAddR, call.ram, r[18].uw[0]) = f[20];
            DC_FIELD(CCharacter, ambientAddG, call.ram, r[18].uw[0]) = f[20];
            DC_FIELD(CCharacter, ambientAddB, call.ram, r[18].uw[0]) = f[20];
        L170e98:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x12a1c0, 0x170ea4)) // C::__ct
                return;
        L170ea4:
            r[3].ud[0] = sx(call.sp() + 0x320);
            r[2].ud[0] = dword(call, call.gpRelative(-0x78b8));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[3].ud[0] = sx(call.sp() + 0x328);
            r[2].ud[0] = dword(call, call.gpRelative(-0x78b0));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[4] = {};
            goto L170f24;
        L170ec8:
            r[2].ud[0] = r[4].ud[0] & 0x1;
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            f[0] = word(call, r[2].uw[0] + 0x320);
            r[2].ud[0] = sx(r[4].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0xf0) = f[0];
            r[2].ud[0] = r[4].ud[0] & 0x2;
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            f[0] = word(call, r[2].uw[0] + 0x328);
            word(call, r[3].uw[0] + 0xf4) = f[0];
            r[2].ud[0] = r[4].ud[0] & 0x4;
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            f[0] = word(call, r[2].uw[0] + 0x320);
            word(call, r[3].uw[0] + 0xf8) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, r[3].uw[0] + 0xfc) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L170f24:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x170ec8))
                    return;
                goto L170ec8;
            }
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x127ee0, 0x170f40)) // CFrame::SetPosition
                return;
        L170f40:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            f[12] = word(call, call.sp() + 0x90);
            f[13] = word(call, r[16].uw[0]);
            f[14] = word(call, call.sp() + 0x98);
            if (call.callGuest(8, 0x128dc0, 0x170f58)) // CFrame::SetRotation
                return;
        L170f58:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x170fa0, 0x170f64)) // DrawBound
                return;
        }
    L170f64:
        f[25] = word(call, call.sp() + 0x14);
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x330, saves);
    }
    DC_RESUMES(0x170b70, 0x170bc0, 0x170bd8, 0x170be8, 0x170bf8, 0x170c0c, 0x170c1c, 0x170c38, 0x170c4c, 0x170c60,
               0x170c78, 0x170ca4, 0x170d14, 0x170d24, 0x170d40, 0x170d50, 0x170d70, 0x170d94, 0x170da8, 0x170dc0,
               0x170dd8, 0x170dec, 0x170e04, 0x170e2c, 0x170e44, 0x170e68, 0x170ea4, 0x170ec8, 0x170f40, 0x170f58,
               0x170f64);

    // DrawBound(CFrame *): it calls CFrame::GetLWMatrix, ApplyMatrixN, MGRotTransPers, DrawLine.
    DC_ROUTINE(0x170fa0, "DrawBound__FP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x170fdc: goto L170fdc;
        case 0x170ff8: goto L170ff8;
        case 0x171020: goto L171020;
        case 0x171004: goto L171004;
        case 0x171060: goto L171060;
        case 0x171084: goto L171084;
        case 0x1710a8: goto L1710a8;
        case 0x1710c8: goto L1710c8;
        case 0x1710f0: goto L1710f0;
        case 0x171114: goto L171114;
        case 0x171138: goto L171138;
        case 0x171158: goto L171158;
        case 0x171178: goto L171178;
        case 0x171198: goto L171198;
        case 0x1711b8: goto L1711b8;
        case 0x1711d8: goto L1711d8;
        default: break;
        }
        call.open(0x1c0, saves);
        r[16] = r[4];
        if (r[16].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x1281b0, 0x170fdc)) // C::GetLWMatrix
                return;
        L170fdc:
            r[17].ud[0] = 1;
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = sx(call.sp() + 0x180);
            r[6].ud[0] = sx(r[16].uw[0] + 0x30);
            r[7].ud[0] = 8;
            if (call.callGuest(8, 0x1237e0, 0x170ff8)) // ApplyMatrixN
                return;
        L170ff8:
            r[16] = {};
            goto L171028;
        L171004:
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x80);
            r[5].ud[0] = sx(r[2].uw[0] + 0x100);
            r[6] = {};
            if (call.callGuest(8, 0x12e290, 0x171020)) // MGRotTransPers
                return;
        L171020:
            r[17].ud[0] = r[17].ud[0] & r[2].ud[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L171028:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x171004))
                    return;
                goto L171004;
            }
            if (r[17].ud[0] != 0)
            {
                r[16].ud[0] = sx(call.sp() + 0x90);
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[16];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171060)) // DrawLine
                    return;
            L171060:
                r[17].ud[0] = sx(call.sp() + 0xd0);
                r[4] = r[16];
                r[5] = r[17];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171084)) // DrawLine
                    return;
            L171084:
                r[18].ud[0] = sx(call.sp() + 0xc0);
                r[4] = r[17];
                r[5] = r[18];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x1710a8)) // DrawLine
                    return;
            L1710a8:
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x80);
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x1710c8)) // DrawLine
                    return;
            L1710c8:
                r[21].ud[0] = sx(call.sp() + 0xa0);
                r[19].ud[0] = sx(call.sp() + 0xb0);
                r[4] = r[21];
                r[5] = r[19];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x1710f0)) // DrawLine
                    return;
            L1710f0:
                r[20].ud[0] = sx(call.sp() + 0xf0);
                r[4] = r[19];
                r[5] = r[20];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171114)) // DrawLine
                    return;
            L171114:
                r[22].ud[0] = sx(call.sp() + 0xe0);
                r[4] = r[20];
                r[5] = r[22];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171138)) // DrawLine
                    return;
            L171138:
                r[4] = r[22];
                r[5] = r[21];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171158)) // DrawLine
                    return;
            L171158:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[21];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171178)) // DrawLine
                    return;
            L171178:
                r[4] = r[18];
                r[5] = r[22];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x171198)) // DrawLine
                    return;
            L171198:
                r[4] = r[17];
                r[5] = r[20];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x1711b8)) // DrawLine
                    return;
            L1711b8:
                r[4] = r[16];
                r[5] = r[19];
                r[6].ud[0] = 0x80;
                r[7].ud[0] = 0x40;
                r[8] = r[7];
                r[9].ud[0] = 0x50;
                if (call.callGuest(8, 0x171210, 0x1711d8)) // DrawLine
                    return;
            }
        }
    L1711d8:
        goto out;
    out:
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x170fa0, 0x170fdc, 0x170ff8, 0x171020, 0x171004, 0x171060, 0x171084, 0x1710a8, 0x1710c8, 0x1710f0,
               0x171114, 0x171138, 0x171158, 0x171178, 0x171198, 0x1711b8, 0x1711d8);

    // EdSetBgmVol(float): it calls EdCheckTime, SndGetDefaultBgmVol, fptosi, SndBgmCheck, SndSetBgmVol, SndBgmStop,
    // fptodp, _dpfgt and others.
    DC_ROUTINE(0x171480, "EdSetBgmVol__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1714b8: goto L1714b8;
        case 0x171508: goto L171508;
        case 0x171520: goto L171520;
        case 0x17153c: goto L17153c;
        case 0x17155c: goto L17155c;
        case 0x17156c: goto L17156c;
        case 0x171580: goto L171580;
        case 0x171590: goto L171590;
        case 0x1715a4: goto L1715a4;
        case 0x1715b0: goto L1715b0;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[21] = f[12];
        r[2].ud[0] = 0x3f800000;
        f[20] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x41300000;
        f[14] = r[2].uw[0];
        if (call.callGuest(8, 0x187dd0, 0x1714b8)) // EdCheckTime
            return;
    L1714b8:
        if (r[2].ud[0] != 0)
        {
            f[20] = 0;
        }
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L171500;
        }
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L171500;
        }
        f[20] = bozo::fsub(call.ctx, f[0], f[21]);
    L171500:
        if (call.callGuest(8, 0x159df0, 0x171508)) // SndGetDefaultBgmVol
            return;
    L171508:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x171520)) // fptosi
            return;
    L171520:
        r[16] = r[2];
        r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            f[20] = 0;
        }
        if (call.callGuest(8, 0x159d00, 0x17153c)) // SndBgmCheck
            return;
    L17153c:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            if (sd(r[16].ud[0]) > 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x159d20, 0x17155c)) // SndSetBgmVol
                    return;
            L17155c:
                goto L1715b0;
            }
            if (call.callGuest(8, 0x159ba0, 0x17156c)) // SndBgmStop
                return;
        L17156c:
        }
        else
        {
            f[12] = f[20];
            if (call.callGuest(8, 0x111240, 0x171580)) // fptodp
                return;
        L171580:
            r[4] = r[2];
            r[5] = {};
            if (call.callGuest(8, 0x100160, 0x171590)) // _dpfgt
                return;
        L171590:
            if (r[2].ud[0] != 0)
            {
                r[4] = {};
                if (call.callGuest(8, 0x159b30, 0x1715a4)) // SndBgmPlay
                    return;
            L1715a4:
                r[4] = r[16];
                if (call.callGuest(8, 0x159d20, 0x1715b0)) // SndSetBgmVol
                    return;
            }
        }
    L1715b0:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x171480, 0x1714b8, 0x171508, 0x171520, 0x17153c, 0x17155c, 0x17156c, 0x171580, 0x171590, 0x1715a4,
               0x1715b0);

    // EdAmbientPlay(float): it calls EdGetTime, SndAmbientPlay.
    DC_ROUTINE(0x1715d0, "EdAmbientPlay__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1715e0: goto L1715e0;
        case 0x171600: goto L171600;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x187e60, 0x1715e0)) // EdGetTime
            return;
    L1715e0:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        r[4] = r[2];
        if (call.callGuest(8, 0x15b110, 0x171600)) // SndAmbientPlay
            return;
    L171600:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1715d0, 0x1715e0, 0x171600);

    // EdSetAmbientVol(float): it calls SndAmbientSetVolf.
    DC_ROUTINE(0x171610, "EdSetAmbientVol__Ff", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x171620: goto L171620;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x15b240, 0x171620)) // SndAmbientSetVolf
            return;
    L171620:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x171610, 0x171620);

    // CEditArea::CEditArea(): it calls CEditArea::Initialize.
    DC_ROUTINE(0x170220, "__ct__9CEditAreaFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x170238: goto L170238;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x170060, 0x170238)) // CEditArea::Initialize
            return;
    L170238:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x170220, 0x170238);

    // DrawLine(int *, int *, unsigned char, unsigned char, unsigned char, unsigned char): it calls GetVif1Packet,
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x171210, "DrawLine__FPiPiUcUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17125c: goto L17125c;
        case 0x171300: goto L171300;
        case 0x171310: goto L171310;
        case 0x171328: goto L171328;
        case 0x171340: goto L171340;
        case 0x171358: goto L171358;
        case 0x17136c: goto L17136c;
        case 0x1713b4: goto L1713b4;
        case 0x1713e0: goto L1713e0;
        case 0x17140c: goto L17140c;
        case 0x171424: goto L171424;
        case 0x17143c: goto L17143c;
        case 0x171448: goto L171448;
        case 0x171454: goto L171454;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[22] = r[9];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x17125c)) // GetVif1Packet
            return;
    L17125c:
        r[16] = r[2];
        r[3].ud[0] = sx(call.sp() + 0x88);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0x88);
        r[3].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = half(call, call.sp() + 0x88);
        r[2].ud[0] = 0 & 0xff;
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(0xfffff00f);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x88) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = byte(call, call.sp() + 0x88);
        r[4].ud[0] = 0 + 0x2;
        r[2].ud[0] = sx(0xfffffff1);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x8a);
        r[2].ud[0] = byte(call, r[6].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = byte(call, r[6].uw[0]);
        r[2].ud[0] = sx(0xfffffff9);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x90);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x171300)) // sceVif1PkCnt
            return;
    L171300:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x171310)) // sceVif1PkOpenDirectCode
            return;
    L171310:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x171328)) // sceVif1PkOpenGifTag
            return;
    L171328:
        r[2].ud[0] = sx(call.sp() + 0x88);
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x171340)) // sceVif1PkAddGsAD
            return;
    L171340:
        r[2].ud[0] = sx(call.sp() + 0x90);
        r[4] = r[16];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x171358)) // sceVif1PkAddGsAD
            return;
    L171358:
        r[4] = r[16];
        r[5] = {};
        r[6].ud[0] = 0x141;
        if (call.callGuest(8, 0x121028, 0x17136c)) // sceVif1PkAddGsAD
            return;
    L17136c:
        r[3].ud[0] = r[19].ud[0] & 0xff;
        r[2].ud[0] = r[18].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 8;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[17].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[22].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x9c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x1713b4)) // sceVif1PkAddGsAD
            return;
    L1713b4:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1713e0)) // sceVif1PkAddGsAD
            return;
    L1713e0:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x17140c)) // sceVif1PkAddGsAD
            return;
    L17140c:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x171424)) // sceVif1PkAddGsAD
            return;
    L171424:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[16];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x17143c)) // sceVif1PkAddGsAD
            return;
    L17143c:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x171448)) // sceVif1PkCloseGifTag
            return;
    L171448:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x171454)) // sceVif1PkCloseDirectCode
            return;
    L171454:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x171210, 0x17125c, 0x171300, 0x171310, 0x171328, 0x171340, 0x171358, 0x17136c, 0x1713b4, 0x1713e0,
               0x17140c, 0x171424, 0x17143c, 0x171448, 0x171454);
    DC_REPLACED(0x171210);
}
