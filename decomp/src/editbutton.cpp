// The town editor's buttons (EBInit, EBInitIntro: their textures, their state cleared; DrawButtonSub draws one) and
// the pressed button's bounce (init_draw_ok, set_draw_ok, button_scale: the button pressed and 30 frames from the
// press, its scale growing for 5 frames then shrinking back over the next 5), with the OK that goes with it
// (draw_ok: a blinking word and eight sparks; draw_ok_loop counts its frames down). Their state left guest RAM for
// the native world (world.h: editButton..., drawOk...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kGetTexture = 0x1312d0, kTextures = 0x1c75870;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void init_draw_ok(): no button pressed.
    DC_ROUTINE(0x169420, "init_draw_ok__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        world().drawOkFrames = 0;
        r[3].ud[0] = sx(0xffffffff);
        world().drawOkButton = -1;
    }

    // void set_draw_ok(int what, int button): the button pressed, 30 frames to go.
    DC_ROUTINE(0x169440, "set_draw_ok__Fii", leaf, none)
    {
        auto &r = call.ctx->r;
        world().drawOkButton = static_cast<int32_t>(r[5].uw[0]);
        r[3].ud[0] = 0x1e;
        world().drawOkFrames = 0x1e;
        world().drawOkWhat = r[4].uw[0];
    }

    // float button_scale(int button): 1, or for the pressed one 1 + k * t over the first 5 frames, 1 + k * (10 - t)
    // over the next 5 (k gp - 0x7D64's float, t the frames since the press).
    DC_ROUTINE(0x169730, "button_scale__Fi", leaf, f0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2].ud[0] = sx(static_cast<uint32_t>(world().drawOkButton));
        if (r[4].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000;
            return;
        }
        r[3].ud[0] = sx(0x1eu - world().drawOkFrames);
        r[2].ud[0] = 0x3f800000;
        f[0] = 0x3f800000;
        r[1].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] == 0)
                return;
            r[2].ud[0] = sx(10 - r[3].uw[0]);
            f[1] = r[2].uw[0];
        }
        else
            f[1] = r[3].uw[0];
        f[2] = bozo::ps2f::fromInt(f[1]);
        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d64), f[2]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
    }

    // void EBInit(float scale): the buttons' two textures (0x29A1D0's and 0x29A1D8's names); when both are there,
    // the editor's button state cleared (its scale 4 * scale, its selections -1) and no button pressed.
    DC_ROUTINE(0x168110, "EBInit__Ff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x16813c: goto first;
        case 0x168168: goto second;
        case 0x1681cc: goto cleared;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0x29a1d0);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x16813c))
            return;
    first:
        w.editButtonTexture = r[2].uw[0];
        r[3].ud[0] = sx(w.editButtonTexture);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0x29a1d8);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x168168))
            return;
    second:
        w.ebOkTexture = r[2].uw[0];
        r[3].ud[0] = sx(w.ebOkTexture);
        if (r[3].ud[0] == 0)
            goto out;
        w.ebFrame = 0;
        r[2].ud[0] = sx(0xbf800000);
        w.ebCopied = 0xbf800000; // -1.0f
        w.ebKeyCount = 0;
        r[2].ud[0] = 0x40800000;
        f[0] = bozo::fmul(call.ctx, 0x40800000u, f[20]);
        w.ebPixelsPerFrame = f[0];
        w.ebLength = 0;
        r[2].ud[0] = sx(0xffffffff);
        w.editButtonSelect = -1;
        w.editButtonA = 0;
        w.ebDebug = 0;
        r[1].ud[0] = 0x260000;
        ebMotion(call.ram).entries[0].motion = 0xffffffff;
        w.ebKeysDone = 0;
        w.ebEndWait = 0;
        w.editButtonB = 0;
        if (call.callGuest(8, 0x169420, 0x1681cc)) // init_draw_ok
            return;
    cleared:
        r[3].ud[0] = 1;
        w.ebEndSound = 1;
        w.ebLoadSound = 1;
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x168110, 0x16813c, 0x168168, 0x1681cc);
    // void draw_ok_loop(): the OK's frames count down to 0.
    DC_ROUTINE(0x169460, "draw_ok_loop__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = sx(w.drawOkFrames);
        if (sd(r[3].ud[0]) <= 0)
            return;
        w.drawOkFrames = r[3].uw[0] - 1;
        r[3].ud[0] = sx(w.drawOkFrames);
        if (sd(r[3].ud[0]) < 0)
            w.drawOkFrames = 0;
    }

    // void draw_ok(int x): while the OK runs, its word (26 x 16 from (0, 208), or 40 x 16 from (0, 224) for the second
    // kind) blinking every three frames, centred at (200, 318) from the OK's texture (ebOkTexture) by 0x15BD00; and
    // eight sparks (32 x 32 from (32, 96), gp - 0x7128's texture, by 0x15C310) flying out along 0x266E10's eight
    // directions (normalised in place) 2 x (30 - frames) far from (x + 24, 352), fading as 128 x (30 - 2 x frames) / 30
    // (doubles) is subtracted from 128.
    DC_ROUTINE(0x169490, "draw_ok__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x169594: goto word1;
        case 0x1695b0: goto sparks;
        case 0x1695c4: goto spark;
        case 0x1695e4: goto normalised;
        case 0x16961c: goto scaled;
        case 0x169630: goto sparkX;
        case 0x169644: goto sparkY;
        case 0x169678: goto widened;
        case 0x16968c: goto multiplied;
        case 0x1696a0: goto divided;
        case 0x1696ac: goto faded;
        case 0x1696d4: goto sparkBase;
        case 0x1696f0: goto next;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        r[5].ud[0] = sx(w.drawOkFrames);
        if (sd(r[5].ud[0]) <= 0)
            goto out;
        for (const auto [off, v] : {std::pair{0x90u, 0u}, {0x94u, 0xd0u}, {0x98u, 0x1au}, {0x9cu, 0x10u}, {0xa0u, 0u},
                                    {0xa4u, 0xe0u}, {0xa8u, 0x28u}, {0xacu, 0x10u}, {0xb0u, 0x20u}, {0xb4u, 0x60u},
                                    {0xb8u, 0x20u}, {0xbcu, 0x20u}})
            word(call, call.sp() + off) = v;
        r[3].ud[0] = 0x60;
        r[4].ud[0] = 0x20;
        r[16].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = sx(w.drawOkWhat);
        if (r[3].ud[0] != 0)
            r[16].ud[0] = sx(call.sp() + 0xa0);
        r[3].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        r[3].ud[0] = r[4].ud[0] & 1;
        if (sd(r[4].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 2);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 8));
            r[5].ud[0] = sx(0xc8u - static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[2].ud[0] = sx(0x13eu - r[3].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[5].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
            if (call.callGuest(8, 0x12e280, 0x169594))
                return;
        word1:
            r[4] = r[2];
            r[5].ud[0] = sx(w.ebOkTexture);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = sx(word(call, r[16].uw[0]));
            r[8].ud[0] = sx(word(call, r[16].uw[0] + 4));
            if (call.callGuest(8, 0x15bd00, 0x1695b0))
                return;
        }
    sparks:
        r[16].ud[0] = sx(call.sp() + 0xb0);
        r[23].ud[0] = sx(r[17].uw[0] + 0x18);
        r[17] = {};
        goto test;
        for (;;)
        {
        spark:
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = 0x260000;
            r[2].ud[0] = sx(0x266e10);
            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[18];
            r[5] = r[18];
            if (call.callGuest(8, 0x121648, 0x1695e4)) // sceVu0Normalize
                return;
        normalised:
            r[3].ud[0] = 0x1e;
            f[1] = bozo::ps2f::fromInt(r[3].uw[0] - w.drawOkFrames);
            r[2].ud[0] = 0x40000000;
            f[0] = 0x40000000; // 2
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5] = r[18];
            if (call.callGuest(8, 0x1217e8, 0x16961c)) // sceVu0ScaleVector
                return;
        scaled:
            r[21].ud[0] = sx(word(call, r[16].uw[0] + 8));
            r[18].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0]) >> 1));
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
            if (call.callGuest(8, 0x1110b0, 0x169630)) // fptosi
                return;
        sparkX:
            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            r[22].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4);
            if (call.callGuest(8, 0x1110b0, 0x169644)) // fptosi
                return;
        sparkY:
            r[20].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[18].ud[0] = sx(((r[2].uw[0] + 0x160) - r[20].uw[0]) - 2);
            r[3].ud[0] = 0x1e;
            r[2].ud[0] = sx(r[3].uw[0] - (w.drawOkFrames << 1));
            f[0] = r[2].uw[0];
            f[12] = bozo::ps2f::fromInt(f[0]);
            if (call.callGuest(8, 0x111240, 0x169678)) // fptodp
                return;
        widened:
            r[3].ud[0] = 0x40600000;
            r[4].ud[0] = r[3].ud[0] << 32; // 128.0
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x16968c)) // dpmul
                return;
        multiplied:
            r[3].ud[0] = 0x403e0000;
            r[5].ud[0] = r[3].ud[0] << 32; // 30.0
            r[4] = r[2];
            if (call.callGuest(8, 0x110120, 0x1696a0)) // dpdiv
                return;
        divided:
            r[4] = r[2];
            if (call.callGuest(8, 0x1104a8, 0x1696ac)) // dptoli
                return;
        faded:
            r[3].ud[0] = 0x80;
            r[19].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[19].ud[0]) > 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[22].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[18].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[21].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[20].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1696d4))
                    return;
            sparkBase:
                r[8].ud[0] = r[19].ud[0] & 0xff;
                r[4] = r[2];
                r[5].ud[0] = sx(w.editButtonTexture);
                r[6].ud[0] = sx(call.sp() + 0xe0);
                r[7].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x15c310, 0x1696f0))
                    return;
            }
        next:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        test:
            r[3].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1695c4))
                return;
        }
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x169490, 0x169594, 0x1695b0, 0x1695c4, 0x1695e4, 0x16961c, 0x169630, 0x169644, 0x169678, 0x16968c,
               0x1696a0, 0x1696ac, 0x1696d4, 0x1696f0);
    // void EBInitIntro(): the buttons' texture (0x29A1D0) and the OK's (0x29A1D8) found, else nothing;
    // then the intro's frame cleared, the intro on and the screen's rectangle (640 x 448, as 0x280, 0, 0, 0x1C0) to
    // 0x1D18F60.
    DC_ROUTINE(0x168200, "EBInitIntro__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x168224: goto buttons;
        case 0x168250: goto ok;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29a1d0);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x168224))
            return;
    buttons:
        w.editButtonTexture = r[2].uw[0];
        r[3].ud[0] = sx(w.editButtonTexture);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29a1d8);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x168250))
            return;
    ok:
        w.ebOkTexture = r[2].uw[0];
        r[3].ud[0] = sx(w.ebOkTexture);
        if (r[3].ud[0] == 0)
            goto out;
        w.ebIntroFrame = 0;
        r[3].ud[0] = 1;
        w.ebIntro = 1;
        r[3].ud[0] = 0x280;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x10) = 0x280;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x14) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x18) = 0;
        r[3].ud[0] = 0x1c0;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1c) = 0x1c0;
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[3].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(0x1d18f60);
        for (uint32_t i = 0; i < 4; ++i)
            r[3].uw[i] = word(call, r[5].uw[0] + i * 4);
        for (uint32_t i = 0; i < 4; ++i)
            word(call, r[4].uw[0] + i * 4) = r[3].uw[i];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x168200, 0x168224, 0x168250);

    // void DrawButtonSub(int x, int y, int u, int v, float scale): a 32 x 32 button (from (u, v) in the buttons'
    // texture) drawn 32 x scale big, centred where the 32-pixel one would be at (x, y), by 0x15C000.
    DC_ROUTINE(0x169340, "DrawButtonSub__Fiiiif", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x16938c: goto width;
        case 0x16939c: goto height;
        case 0x1693e0: goto base;
        case 0x1693f8: goto out;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[2].ud[0] = 0x42000000;
        f[0] = 0x42000000; // 32
        f[20] = bozo::fmul(call.ctx, f[0], f[12]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x16938c)) // fptosi
            return;
    width:
        r[16] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x16939c)) // fptosi
            return;
    height:
        r[20].ud[0] = sx(r[20].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0] - 32) >> 1));
        r[19].ud[0] = sx(r[19].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0] - 32) >> 1));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[18].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[17].uw[0];
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = 0x20;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[20].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[19].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[16].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1693e0))
            return;
    base:
        r[4] = r[2];
        r[5].ud[0] = sx(w.editButtonTexture);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x15c000, 0x1693f8))
            return;
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x90, saves);
    }
    DC_RESUMES(0x169340, 0x16938c, 0x16939c, 0x1693e0, 0x1693f8);

    // The button sequence: the motions' table (0x266B90, five words each: the motion, then its start and end frames
    // and speed as floats, then its frames), the keys (0x1D18F70, eb_key: seven words each, at most 64: the frame, the
    // button, the kind, the buttons pressed, done, shown, late) and its state (world.h: eb...).
    namespace
    {
        constexpr uint32_t kMotions = 0x266b90, kKeys = 0x1d18f70, kPad = 0x1cbc540, kFptosi = 0x1110b0;
        constexpr uint32_t kSePlay = 0x15a6b0, kSyncBG = 0x15b800, kFadeOut = 0x159f10, kPacket = 0x12e280;
        constexpr uint32_t kReload = 0x133070, kFillBox = 0x12fa70, kSprite = 0x15bd00, kMotionInfo = 0x138470;
        constexpr int16_t kDrawOff = -0x70bc;

        // A key's address: kKeys + 28 i.
        void keyAt(const Call &call, int n, int base)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = sx(((r[16].uw[0] << 3) - r[16].uw[0]) << 2);
            r[2].ud[0] = kKeys;
            r[n].ud[0] = sx(r[base].uw[0] + r[3].uw[0]);
        }
    }

    // void EBInitialize(): the sequence off.
    DC_ROUTINE(0x168100, "EBInitialize__Fv", leaf, none)
    {
        world().ebRunning = 0;
    }

    // void EBFinishSound(int fade, int load): fade the BGM out 100 frames before the end; load (and play at the end)
    // the finish's sound.
    DC_ROUTINE(0x1681f0, "EBFinishSound__Fii", leaf, none)
    {
        world().ebEndSound = call.ctx->r[4].uw[0];
        world().ebLoadSound = call.ctx->r[5].uw[0];
    }

    // void EBDebug(int on): every key plays itself.
    DC_ROUTINE(0x168420, "EBDebug__Fi", leaf, none)
    {
        world().ebDebug = call.ctx->r[4].uw[0];
    }

    // void EBSetMotion(CCharacter *who, int *motions): the motions (to the first negative) copied into the table,
    // each one's start, end and speed from GetMotionInfo and its frames ((end - start) / speed) added to the length;
    // then the sequence on, every key hit so far and the pad in menu mode (0x50).
    DC_ROUTINE(0x1682b0, "EBSetMotion__FP10CCharacterPi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1682cc: goto copy;
        case 0x168328: goto motion;
        case 0x168358: goto info;
        case 0x1683b8: goto frames;
        case 0x168400: goto out;
        default: break;
        }
        call.open(0x30, saves);
        if (r[4].ud[0] == 0)
            goto out;
        r[16] = {};
    copy:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        if (sd(r[6].ud[0]) >= 0)
        {
            r[3].ud[0] = sx((r[3].uw[0] + r[16].uw[0]) << 2);
            r[2].ud[0] = sx(kMotions + r[3].uw[0]);
            DC_FIELD(EbMotionEntry, motion, call.ram, r[2].uw[0]) = r[6].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            if (call.checkpoint(32, 0x1682cc))
                return;
            goto copy;
        }
        r[5].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx((r[3].uw[0] + r[16].uw[0]) << 2);
        r[2].ud[0] = sx(kMotions + r[3].uw[0]);
        DC_FIELD(EbMotionEntry, motion, call.ram, r[2].uw[0]) = r[5].uw[0];
        w.ebCharacter = r[4].uw[0];
        r[16] = {};
    motion:
        r[17].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 2);
        r[2].ud[0] = sx(kMotions + r[17].uw[0]);
        r[5].ud[0] = sx(DC_FIELD(EbMotionEntry, motion, call.ram, r[2].uw[0]));
        if (sd(r[5].ud[0]) < 0)
            goto done;
        r[4].ud[0] = sx(w.ebCharacter);
        if (call.callGuest(8, kMotionInfo, 0x168358))
            return;
    info:
        if (r[2].ud[0] == 0)
            goto out;
        f[1] = bozo::ps2f::fromInt(DC_FIELD(MotionInfo, startFrame, call.ram, r[2].uw[0]));
        f[2] = bozo::ps2f::fromInt(DC_FIELD(MotionInfo, endFrame, call.ram, r[2].uw[0]));
        r[3].ud[0] = sx(kMotions + 4 + r[17].uw[0]);
        DC_MEMBER(EbMotionEntry, start, call.ram, r[3].uw[0]) = f[1];
        r[3].ud[0] = sx(kMotions + 8 + r[17].uw[0]);
        DC_MEMBER(EbMotionEntry, end, call.ram, r[3].uw[0]) = f[2];
        r[3].ud[0] = sx(kMotions + 0xc + r[17].uw[0]);
        DC_MEMBER(EbMotionEntry, speed, call.ram, r[3].uw[0]) = DC_FIELD(MotionInfo, step, call.ram, r[2].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[2], f[1]);
        f[0] = DC_FIELD(MotionInfo, step, call.ram, r[2].uw[0]);
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x1683b8))
            return;
    frames:
        w.ebLength = static_cast<int32_t>(static_cast<uint32_t>(w.ebLength) + r[2].uw[0]);
        r[3].ud[0] = sx(kMotions + 0x10 + r[17].uw[0]);
        DC_MEMBER(EbMotionEntry, frames, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        if (call.checkpoint(32, 0x168328))
            return;
        goto motion;
    done:
        r[2].ud[0] = 1;
        w.ebRunning = 1;
        w.ebAllHit = 1;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = 0x50;
        if (call.callGuest(8, 0x12b920, 0x168400)) // CGamePad::MenuModeOn
            return;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1682b0, 0x1682cc, 0x168328, 0x168358, 0x1683b8, 0x168400);

    // void EBSetKey(float time, int button, int kind): a key (when fewer than 64) at the frame time falls on: the
    // motions' frames before the one time is in, plus (time - its start) / its speed; kind at most 5.
    DC_ROUTINE(0x168430, "EBSetKey__Ffii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x168484: goto motion;
        case 0x1684f0: goto converted;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[7].ud[0] = sx(static_cast<uint32_t>(w.ebKeyCount));
        r[1].ud[0] = sd(r[7].ud[0]) < 64 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[6].ud[0] = sx(((r[7].uw[0] << 3) - r[7].uw[0]) << 2);
        r[3].ud[0] = kKeys;
        r[16].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[7].uw[0] + 1);
        w.ebKeyCount = static_cast<int32_t>(r[3].uw[0]);
        DC_FIELD(EbKey, frame, call.ram, r[16].uw[0]) = 0;
        r[7] = {};
    motion:
        r[6].ud[0] = sx(((r[7].uw[0] << 2) + r[7].uw[0]) << 2);
        r[3].ud[0] = kMotions;
        r[8].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(EbMotionEntry, motion, call.ram, r[8].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            {
                f[1] = DC_FIELD(EbMotionEntry, start, call.ram, r[8].uw[0]);
                bool c = bozo::ps2f::lt(f[12], f[1]);
                call.leaveCondition(c);
                if (!c)
                {
                    f[0] = DC_FIELD(EbMotionEntry, end, call.ram, r[8].uw[0]);
                    c = bozo::ps2f::lt(f[12], f[0]);
                    call.leaveCondition(c);
                    if (c)
                    {
                        f[1] = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[12], f[1]), DC_FIELD(EbMotionEntry, speed, call.ram, r[8].uw[0]));
                        f[0] = bozo::ps2f::fromInt(DC_FIELD(EbKey, frame, call.ram, r[16].uw[0]));
                        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                        if (call.callGuest(8, kFptosi, 0x1684f0))
                            return;
                        goto converted;
                    }
                }
            }
            r[6].ud[0] = sx(DC_FIELD(EbKey, frame, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[6].uw[0] + DC_FIELD(EbMotionEntry, frames, call.ram, r[8].uw[0]));
            DC_FIELD(EbKey, frame, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[7].ud[0] = sx(r[7].uw[0] + 1);
            if (call.checkpoint(32, 0x168484))
                return;
            goto motion;
        converted:
            DC_FIELD(EbKey, frame, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        DC_FIELD(EbKey, button, call.ram, r[16].uw[0]) = r[18].uw[0];
        DC_FIELD(EbKey, pressed, call.ram, r[16].uw[0]) = 0;
        r[1].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[17].ud[0] = 5;
        DC_FIELD(EbKey, kind, call.ram, r[16].uw[0]) = r[17].uw[0];
        DC_FIELD(EbKey, passed, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(EbKey, done, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(EbKey, ahead, call.ram, r[16].uw[0]) = 0;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x168430, 0x168484, 0x1684f0);

    // void EBExit(): the sequence and its intro off, the pad out of menu mode, the OK cleared; once the background
    // sound has synced, the background read reset.
    DC_ROUTINE(0x168560, "EBExit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x168580: goto padOff;
        case 0x168590: goto sync;
        case 0x168598: goto synced;
        case 0x1685a8: goto out;
        default: break;
        }
        call.open(0x10, saves);
        w.ebRunning = 0;
        w.ebIntroFrame = 0;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        if (call.callGuest(8, 0x12b930, 0x168580)) // CGamePad::MenuModeOff
            return;
    padOff:
        w.ebIntro = 0;
        w.ebEndWait = 0;
        if (call.callGuest(8, 0x169420, 0x168590)) // init_draw_ok
            return;
    sync:
        if (call.callGuest(8, kSyncBG, 0x168598))
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x168590))
                return;
            goto sync;
        }
        if (call.callGuest(8, 0x13ea50, 0x1685a8)) // InitReadBG
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x168560, 0x168580, 0x168590, 0x168598, 0x1685a8);

    // int EBIntroLoop(): 1 when no intro; else the wipe's two edges (0x1D18F60, 0x1D18F68) at 640 - x and x, x
    // growing 6.4 a frame to 640, and past 100 frames the full screen (0, 0, 640, 448) there and 1; else 0.
    DC_ROUTINE(0x1685c0, "EBIntroLoop__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        const uint32_t sp = r[29].uw[0] - 0x10;
        r[2].ud[0] = sx(w.ebIntro);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            return;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebIntroFrame));
        r[3].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 7);
        r[2].ud[0] = 0x64;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        r[1].ud[0] = sd(r[4].ud[0]) < 641 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[4].ud[0] = 0x280;
        r[3].ud[0] = 0x280;
        r[1].ud[0] = 0x1d20000;
        ebDrawRect(call.ram).x = r[3].uw[0] - r[4].uw[0];
        ebDrawRect(call.ram).w = r[4].uw[0];
        w.ebIntroFrame = static_cast<int32_t>(static_cast<uint32_t>(w.ebIntroFrame) + 1);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ebIntroFrame));
        r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
            return;
        }
        word(call, sp) = 0;
        word(call, sp + 4) = 0;
        word(call, sp + 8) = r[3].uw[0];
        r[2].ud[0] = 0x1c0;
        word(call, sp + 0xc) = 0x1c0;
        r[4].ud[0] = sx(sp);
        r[2].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(0x1d18f60);
        lq(call.ram, r[4].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 1;
    }

    // int EBLoop(): 1 when the sequence is off; while it ends, the end's wait counted down (0), then EBExit and the
    // result (-1 missed, 1 some keys late, 2 all hit). Otherwise one frame: on the first, the finish's sound loaded
    // in the background; the background read stepped; each key 0..48 pixels ahead (frames x ebPixelsPerFrame) is the
    // one to press (shown once under 48, a sure hit under 24), one passed by up to 16 (less its kind's grace) too,
    // and one just past its grace late; the debug plays every key. The key to press takes the pad's new buttons: when
    // they are its button, a hit (10 when sure, else 9, the OK shown, every key hit cleared when not sure); a wrong
    // button, or any button with no key, or a shown key passed unpressed, is a miss: unless debugging, with keys
    // left and the editor drawing, the BGM fades (40) and the result is -1 in 80 frames. 100 frames before the end
    // the BGM fades out (ebEndSound); at the end the finish's sound plays and the result is set in 160 frames.
    DC_ROUTINE(0x168690, "EBLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        auto lt = [&](uint32_t a, uint32_t b) { const bool c = bozo::ps2f::lt(a, b); call.leaveCondition(c); return c; };
        auto le = [&](uint32_t a, uint32_t b) { const bool c = bozo::ps2f::le(a, b); call.leaveCondition(c); return c; };
        auto se = [&](uint32_t which, uint32_t ret) {
            r[4].ud[0] = which;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            return call.callGuest(8, kSePlay, ret);
        };
        switch (call.from)
        {
        case 0x1686e4: goto exited;
        case 0x168724: goto started;
        case 0x168738: goto load;
        case 0x168740: goto read;
        case 0x168758: goto key;
        case 0x1688a4: goto played;
        case 0x1688b8: goto nextKey;
        case 0x1688e8: goto padA;
        case 0x16892c: goto hitSound;
        case 0x168948: goto hitSound;
        case 0x168978: goto shown;
        case 0x1689d0: goto padB;
        case 0x1689e8: goto passed;
        case 0x168a74: goto missed;
        case 0x168acc: goto faded;
        case 0x168aec: goto sync;
        case 0x168af4: goto synced;
        case 0x168b0c: goto finished;
        case 0x168b40: goto stepped;
        default: break;
        }
        call.open(0x70, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[2].ud[0] = sx(w.ebRunning);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            goto out;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebEndWait));
        if (sd(r[3].ud[0]) > 0)
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x168560, 0x1686e4)) // EBExit
                    return;
                goto exited;
            }
            r[2].ud[0] = sx(r[3].uw[0] - 1);
            w.ebEndWait = static_cast<int32_t>(r[2].uw[0]);
            r[2] = {};
            goto out;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ebFrame));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.ebLoadSound);
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x13ecc0, 0x168724)) // StartReadBG
                    return;
            started:
                r[4].ud[0] = 0x2f;
                r[5].ud[0] = sx(world().readBuffer);
                r[6].ud[0] = sx(call.sp() + 0x6c);
                if (call.callGuest(8, 0x15b760, 0x168738)) // SndSPSeLoadBG
                    return;
            }
        }
    load:
        if (call.callGuest(8, 0x13ece0, 0x168740)) // ReadBG
            return;
    read:
        f[20] = w.ebPixelsPerFrame;
        r[17] = {};
        r[18] = {};
        r[16] = {};
        goto keysLeft;
    key:
        keyAt(call, 4, 2);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebFrame));
        r[2].ud[0] = sx(r[3].uw[0] - DC_FIELD(EbKey, frame, call.ram, r[4].uw[0]));
        f[0] = r[2].uw[0];
        f[2] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(f[0]), f[20]);
        r[3] = {};
        r[5].ud[0] = sx(DC_FIELD(EbKey, kind, call.ram, r[4].uw[0]));
        if (sd(r[5].ud[0]) > 0)
        {
            r[2].ud[0] = sx(6 - r[5].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 6);
        }
        DC_FIELD(EbKey, ahead, call.ram, r[4].uw[0]) = 0;
        f[0] = 0;
        if (!le(f[2], f[0]))
        {
            r[2].ud[0] = 0x42400000;
            f[0] = 0x42400000; // 48.0f
            if (lt(f[2], f[0]))
                r[17] = r[4];
            else
            {
                r[2].ud[0] = 1;
                DC_FIELD(EbKey, passed, call.ram, r[4].uw[0]) = 1;
            }
            r[2].ud[0] = 0x41c00000;
            f[0] = 0x41c00000; // 24.0f
            if (lt(f[2], f[0]))
                r[18].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0xffffffffc1800000ull;
            f[0] = 0xc1800000; // -16.0f
            if (!le(f[2], f[0]))
                r[17] = r[4];
            if (sd(r[3].ud[0]) > 0)
            {
                r[2].ud[0] = 0x41800000;
                f[1] = 0x41800000; // 16.0f
                f[0] = bozo::fsub(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
                if (le(f[2], f[0]))
                {
                    r[2].ud[0] = 1;
                    DC_FIELD(EbKey, ahead, call.ram, r[4].uw[0]) = 1;
                }
            }
        }
        r[2].ud[0] = sx(w.ebDebug);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(static_cast<uint32_t>(w.ebFrame));
            r[2].ud[0] = sx(DC_FIELD(EbKey, frame, call.ram, r[4].uw[0]));
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (se(9, 0x1688a4))
                    return;
            played:
                if (se(1, 0x1688b8))
                    return;
            }
        }
    nextKey:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    keysLeft:
        r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(static_cast<uint32_t>(w.ebKeyCount))) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x168758))
                return;
            goto key;
        }
        r[19] = {};
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = kPad;
            if (call.callGuest(8, 0x12b630, 0x1689d0)) // CGamePad::GetPadDown
                return;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = kPad;
            if (call.callGuest(8, 0x12b630, 0x1688e8)) // CGamePad::GetPadDown
                return;
        padA:
            r[2].ud[0] = sx(DC_FIELD(EbKey, pressed, call.ram, r[17].uw[0])) | r[2].ud[0];
            DC_FIELD(EbKey, pressed, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(EbKey, pressed, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 4));
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(DC_FIELD(EbKey, done, call.ram, r[17].uw[0]));
                if (r[2].ud[0] != 0)
                    goto done;
                if (r[18].ud[0] != 0)
                {
                    if (se(0xa, 0x16892c))
                        return;
                }
                else if (se(9, 0x168948))
                    return;
            hitSound:
                r[2].ud[0] = kKeys;
                r[3].ud[0] = sx(r[17].uw[0] - r[2].uw[0]);
                r[2].ud[0] = 0x1c;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[5].ud[0] = call.ctx->lo;
                r[4] = r[18];
                if (call.callGuest(8, 0x169440, 0x168978)) // set_draw_ok
                    return;
            shown:
                r[2].ud[0] = sx(w.ebAllHit) & r[18].ud[0];
                w.ebAllHit = r[2].uw[0];
                r[2].ud[0] = sx(static_cast<uint32_t>(w.ebKeysDone) + 1);
                w.ebKeysDone = static_cast<int32_t>(r[2].uw[0]);
            done:
                r[2].ud[0] = 1;
                DC_FIELD(EbKey, done, call.ram, r[17].uw[0]) = 1;
            }
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 4));
            r[2].ud[0] = 0 < (r[3].ud[0] ^ (r[3].ud[0] | sx(DC_FIELD(EbKey, pressed, call.ram, r[17].uw[0])))) ? 1 : 0;
            if (r[2].ud[0] != 0)
                r[19].ud[0] = 1;
            goto check;
        }
    padB:
        if (r[2].ud[0] != 0)
            r[19].ud[0] = 1;
    check:
        r[16] = {};
        goto checkLeft;
    passed:
        keyAt(call, 4, 2);
        r[2].ud[0] = sx(DC_FIELD(EbKey, passed, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 4));
            r[2].ud[0] = sx(DC_FIELD(EbKey, pressed, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != r[2].ud[0])
                r[19].ud[0] = 1;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        checkLeft:
            r[5].ud[0] = sx(static_cast<uint32_t>(w.ebKeyCount));
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1689e8))
                    return;
                goto passed;
            }
        }
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.ebDebug);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(w.ebKeysDone));
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(gpWord(call, kDrawOff));
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 0x28;
                        r[5] = {};
                        if (call.callGuest(8, kFadeOut, 0x168a74))
                            return;
                    missed:
                        r[2].ud[0] = 0x50;
                        w.ebEndWait = 0x50;
                        r[2].ud[0] = sx(0xffffffff);
                        w.ebResult = -1;
                        r[2].ud[0] = sx(static_cast<uint32_t>(w.ebFrame) + 1);
                        w.ebFrame = static_cast<int32_t>(r[2].uw[0]);
                        r[2] = {};
                        goto out;
                    }
                }
            }
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebFrame));
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ebLength) - 100);
        if (r[3].ud[0] != r[2].ud[0])
            goto faded;
        r[2].ud[0] = sx(w.ebEndSound);
        if (r[2].ud[0] == 0)
            goto faded;
        r[4].ud[0] = 0x64;
        r[5] = {};
        if (call.callGuest(8, kFadeOut, 0x168acc))
            return;
    faded:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebFrame));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(static_cast<uint32_t>(w.ebLength))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.ebLoadSound);
            if (r[2].ud[0] != 0)
            {
            sync:
                if (call.callGuest(8, kSyncBG, 0x168af4))
                    return;
            synced:
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x168aec))
                        return;
                    goto sync;
                }
                r[4].ud[0] = 0x2f;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x15b880, 0x168b0c)) // SndSPSePlay
                    return;
            }
        finished:
            r[2].ud[0] = 0xa0;
            w.ebEndWait = 0xa0;
            r[2].ud[0] = 0 < sx(w.ebAllHit) ? 1 : 0;
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            w.ebResult = static_cast<int32_t>(r[2].uw[0]);
            r[2] = {};
            goto out;
        }
        f[0] = w.ebNeverSet;
        w.ebCopied = f[0];
        if (call.callGuest(8, 0x169460, 0x168b40)) // draw_ok_loop
            return;
    stepped:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ebFrame) + 1);
        w.ebFrame = static_cast<int32_t>(r[2].uw[0]);
        r[2] = {};
        goto out;
    exited:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ebResult));
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x168690, 0x1686e4, 0x168724, 0x168738, 0x168740, 0x168758, 0x1688a4, 0x1688b8, 0x1688e8, 0x16892c,
               0x168948, 0x168978, 0x1689d0, 0x1689e8, 0x168a74, 0x168acc, 0x168aec, 0x168af4, 0x168b0c, 0x168b40);

    // void EBDraw(): while the intro or the sequence runs (bilinear off, nothing when the editor's draw is off): at
    // the end the result's word (missed / one late / all hit, from the OK's texture) blinking at the centre; in the
    // intro the three bands (40, 160, 64 black; two white over 32) sliding in with the wipe and the start word
    // blinking (0x29A1C0's rectangle), a tick every 8 frames; in the sequence the bands, then each key not yet done
    // as its button (DrawButton) 200 - frames x ebPixelsPerFrame along, scaled by button_scale, and the last done
    // one's OK.
    DC_ROUTINE(0x168b80, "EBDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        auto reload = [&](uint32_t ret) {
            r[3].ud[0] = 0x1c70000;
            r[4].ud[0] = kTextures;
            r[5] = r[2];
            r[6].ud[0] = 0x2d;
            return call.callGuest(8, kReload, ret);
        };
        auto box = [&](uint32_t at, bool black, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            if (black)
            {
                r[5] = {};
                r[6].ud[0] = 0x28;
                r[7].ud[0] = 0xa0;
                r[8].ud[0] = 0x40;
            }
            else
            {
                r[5].ud[0] = 0xff;
                r[6] = r[5];
                r[7] = r[5];
                r[8].ud[0] = 0x20;
            }
            return call.callGuest(8, kFillBox, ret);
        };
        // The result's picture in the OK texture (u 0, v, w, h) built at sp + at and copied to sp + 0x50.
        auto rect = [&](uint32_t at, uint32_t v, uint32_t wd, uint32_t ht) {
            word(call, call.sp() + at) = 0;
            r[6].ud[0] = v;
            word(call, call.sp() + at + 4) = v;
            r[6].ud[0] = wd;
            word(call, call.sp() + at + 8) = wd;
            r[6].ud[0] = ht;
            word(call, call.sp() + at + 0xc) = ht;
            r[6].ud[0] = sx(call.sp() + at);
            r[7].ud[0] = sx(call.sp() + 0x50);
            lq(call.ram, r[6].uw[0], &r[6]);
            sq(call.ram, r[7].uw[0], &r[6]);
        };
        // n mod 2 or 8 the MIPS way (the remainder keeps n's sign).
        auto rem = [&](uint32_t mask) {
            r[3].ud[0] = r[4].ud[0] & mask;
            if (sd(r[4].ud[0]) < 0 && r[3].ud[0] != 0)
                r[3].ud[0] = sx(r[3].uw[0] - (mask + 1));
        };
        auto fromStart = [&](uint32_t key) { // 200 - (frame - the key's frame) x ebPixelsPerFrame
            r[3].ud[0] = sx(static_cast<uint32_t>(w.ebFrame));
            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[3].uw[0] - DC_FIELD(EbKey, frame, call.ram, key)), f[20]);
            r[2].ud[0] = 0x43480000;
            f[0] = 0x43480000; // 200.0f
            return bozo::fsub(call.ctx, f[0], f[1]);
        };
        switch (call.from)
        {
        case 0x168bc0: goto bilinear;
        case 0x168be0: goto endPacket;
        case 0x168bf8: goto endReloaded;
        case 0x168d20: goto endSprite;
        case 0x168d3c: goto out;
        case 0x168da0: goto introPacket;
        case 0x168db8: goto introReloaded;
        case 0x168e04: goto introBox1;
        case 0x168e20: goto introBox2;
        case 0x168e3c: goto introBoxes;
        case 0x168ea4: goto introSprite;
        case 0x168ec8: goto introDrawn;
        case 0x168f00: goto out;
        case 0x168f1c: goto runPacket;
        case 0x168f34: goto runReloaded;
        case 0x168f50: goto runBox1;
        case 0x168f6c: goto runBox2;
        case 0x168f88: goto runBoxes;
        case 0x168f98: goto motionInfo;
        case 0x168fa8: goto key;
        case 0x168ff8: goto keyX;
        case 0x169004: goto keyY;
        case 0x169014: goto keyScale;
        case 0x169030: goto keyDrawn;
        case 0x1690a4: goto okX;
        case 0x1690b0: goto okY;
        case 0x1690bc: goto out;
        default: break;
        }
        call.open(0xe0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[3].ud[0] = sx(w.ebIntro);
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(w.ebRunning);
            if (r[3].ud[0] == 0)
                goto out;
        }
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x168bc0)) // setbilinear
            return;
    bilinear:
        r[3].ud[0] = sx(gpWord(call, kDrawOff));
        if (r[3].ud[0] != 0)
            goto out;
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebEndWait));
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.callGuest(8, kPacket, 0x168be0))
                return;
        endPacket:
            if (reload(0x168bf8))
                return;
        endReloaded:
            r[5].ud[0] = sx(call.sp() + 0x5c);
            DC_MEMBER(EBDrawFrame, picture.h, call.ram, r[5].uw[0]) = 0;
            r[4].ud[0] = sx(call.sp() + 0x58);
            DC_MEMBER(EBDrawFrame, picture.w, call.ram, r[4].uw[0]) = 0;
            r[16].ud[0] = sx(call.sp() + 0x54);
            DC_MEMBER(EBDrawFrame, picture.y, call.ram, r[16].uw[0]) = 0;
            DC_MEMBER(EBDrawFrame, picture.x, call.ram, call.sp() + 0x50) = 0;
            r[3].ud[0] = sx(static_cast<uint32_t>(w.ebResult));
            if (sd(r[3].ud[0]) < 0)
                rect(0x90, 0x50, 0x92, 0x3c);
            r[6].ud[0] = 2;
            if (r[3].ud[0] == r[6].ud[0])
                rect(0xa0, 0, 0x100, 0x46);
            r[6].ud[0] = 1;
            if (r[3].ud[0] == r[6].ud[0])
                rect(0xb0, 0x92, 0xb8, 0x40);
            r[8].ud[0] = sx(DC_MEMBER(EBDrawFrame, picture.w, call.ram, r[4].uw[0]));
            r[6].ud[0] = sx(0x140u - static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
            r[7].ud[0] = sx(DC_MEMBER(EBDrawFrame, picture.h, call.ram, r[5].uw[0]));
            r[4].ud[0] = 0xe0;
            r[5].ud[0] = sx(r[4].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[3].ud[0] = sx(static_cast<uint32_t>(w.ebEndWait));
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
                rem(1);
                if (r[3].ud[0] == 0)
                    goto out;
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[6].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[5].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[8].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[7].uw[0];
            if (call.callGuest(8, kPacket, 0x168d20))
                return;
        endSprite:
            r[4] = r[2];
            r[5].ud[0] = sx(w.ebOkTexture);
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7].ud[0] = sx(DC_MEMBER(EBDrawFrame, picture.x, call.ram, call.sp() + 0x50));
            r[8].ud[0] = sx(DC_MEMBER(EBDrawFrame, picture.y, call.ram, r[16].uw[0]));
            if (call.callGuest(8, kSprite, 0x168d3c))
                return;
            goto out;

        }
    // three bands: (0, 0xA00, 0x2800, 0x100), (0xA80, 0xA00, 0x400, 0x100), (0xC00, 0xA00, 0x100, 0x100)
        DC_MEMBER(EBDrawFrame, bands[0].x, call.ram, call.sp() + 0x60) = 0;
        r[5].ud[0] = 0xa00;
        DC_MEMBER(EBDrawFrame, bands[0].y, call.ram, call.sp() + 0x64) = 0xa00;
        r[3].ud[0] = 0x2800;
        DC_MEMBER(EBDrawFrame, bands[0].w, call.ram, call.sp() + 0x68) = 0x2800;
        r[4].ud[0] = 0x100;
        DC_MEMBER(EBDrawFrame, bands[0].h, call.ram, call.sp() + 0x6c) = 0x100;
        r[3].ud[0] = 0xa80;
        DC_MEMBER(EBDrawFrame, bands[1].x, call.ram, call.sp() + 0x70) = 0xa80;
        DC_MEMBER(EBDrawFrame, bands[1].y, call.ram, call.sp() + 0x74) = 0xa00;
        r[3].ud[0] = 0x400;
        DC_MEMBER(EBDrawFrame, bands[1].w, call.ram, call.sp() + 0x78) = 0x400;
        DC_MEMBER(EBDrawFrame, bands[1].h, call.ram, call.sp() + 0x7c) = 0x100;
        r[3].ud[0] = 0xc00;
        DC_MEMBER(EBDrawFrame, bands[2].x, call.ram, call.sp() + 0x80) = 0xc00;
        DC_MEMBER(EBDrawFrame, bands[2].y, call.ram, call.sp() + 0x84) = 0xa00;
        DC_MEMBER(EBDrawFrame, bands[2].w, call.ram, call.sp() + 0x88) = 0x100;
        DC_MEMBER(EBDrawFrame, bands[2].h, call.ram, call.sp() + 0x8c) = 0x100;
        r[3].ud[0] = sx(w.ebIntro);
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, kPacket, 0x168da0))
                return;
        introPacket:
            if (reload(0x168db8))
                return;
        introReloaded:
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(ebDrawRect(call.ram).x);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            for (const uint32_t at : {0x60u, 0x70u, 0x80u})
            {
                r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, call.sp() + at) + r[3].uw[0]);
                DC_FIELD(IntRect, x, call.ram, call.sp() + at) = r[2].uw[0];
            }
            if (box(0x60, true, 0x168e04))
                return;
        introBox1:
            if (box(0x70, false, 0x168e20))
                return;
        introBox2:
            if (box(0x80, false, 0x168e3c))
                return;
        introBoxes:
            r[3].ud[0] = sx(static_cast<uint32_t>(w.ebIntroFrame));
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
            rem(1);
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(caution(call.ram).width);
                r[6].ud[0] = sx(0x140u - static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 1));
                r[4].ud[0] = sx(caution(call.ram).height);
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
                r[2].ud[0] = sx(0xe0u - r[3].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[6].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[5].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[4].uw[0];
                if (call.callGuest(8, kPacket, 0x168ea4))
                    return;
            introSprite:
                r[4] = r[2];
                r[5].ud[0] = sx(w.ebOkTexture);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[1].ud[0] = 0x2a0000;
                r[7].ud[0] = sx(caution(call.ram).texU);
                r[8].ud[0] = sx(caution(call.ram).texV);
                if (call.callGuest(8, kSprite, 0x168ec8))
                    return;
            }
        introDrawn:
            r[4].ud[0] = sx(static_cast<uint32_t>(w.ebIntroFrame));
            rem(7);
            if (r[3].ud[0] != 0)
                goto out;
            r[4].ud[0] = 8;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, kSePlay, 0x168f00))
                return;
            goto out;

        }
        r[3].ud[0] = sx(w.ebRunning);
        if (r[3].ud[0] == 0)
            goto out;
        if (call.callGuest(8, kPacket, 0x168f1c))
            return;
    runPacket:
        if (reload(0x168f34))
            return;
    runReloaded:
        if (box(0x60, true, 0x168f50))
            return;
    runBox1:
        if (box(0x70, false, 0x168f6c))
            return;
    runBox2:
        if (box(0x80, false, 0x168f88))
            return;
    runBoxes:
        r[4].ud[0] = sx(w.ebCharacter);
        r[5].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[4].uw[0]));
        if (call.callGuest(8, kMotionInfo, 0x168f98))
            return;
    motionInfo:
        f[20] = w.ebPixelsPerFrame;
        r[16].ud[0] = sx(static_cast<uint32_t>(w.ebKeysDone));
        goto keysLeft;
    key:
        keyAt(call, 18, 2);
        f[21] = fromStart(r[18].uw[0]);
        f[12] = f[21];
        if (call.callGuest(8, kFptosi, 0x168ff8))
            return;
    keyX:
        f[12] = f[21];
        if (call.callGuest(8, kFptosi, 0x169004))
            return;
    keyY:
        r[17] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x169730, 0x169014)) // button_scale
            return;
    keyScale:
        r[4].ud[0] = sx(DC_FIELD(EbKey, button, call.ram, r[18].uw[0]));
        r[5] = r[17];
        r[6].ud[0] = 0x140;
        f[12] = f[0];
        r[7].ud[0] = sx(DC_FIELD(EbKey, ahead, call.ram, r[18].uw[0]));
        if (call.callGuest(8, 0x1690e0, 0x169030)) // DrawButton
            return;
    keyDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    keysLeft:
        r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(static_cast<uint32_t>(w.ebKeyCount))) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x168fa8))
                return;
            goto key;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ebKeysDone));
        if (sd(r[3].ud[0]) <= 0)
            goto out;
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        r[3].ud[0] = sx(((r[3].uw[0] << 3) - r[3].uw[0]) << 2);
        r[2].ud[0] = sx(kKeys + r[3].uw[0]);
        f[20] = fromStart(r[2].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x1690a4))
            return;
    okX:
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x1690b0))
            return;
    okY:
        r[4] = r[2];
        if (call.callGuest(8, 0x169490, 0x1690bc)) // draw_ok
            return;
    out:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x168b80, 0x168bc0, 0x168be0, 0x168bf8, 0x168d20, 0x168d3c, 0x168da0, 0x168db8, 0x168e04, 0x168e20,
               0x168e3c, 0x168ea4, 0x168ec8, 0x168f00, 0x168f1c, 0x168f34, 0x168f50, 0x168f6c, 0x168f88, 0x168f98,
               0x168fa8, 0x168ff8, 0x169004, 0x169014, 0x169030, 0x1690a4, 0x1690b0, 0x1690bc);

    // CommandTEX_ANIME_END(void **): a leaf (no calls).
    DC_ROUTINE(0x1680f0, "CommandTEX_ANIME_END__FPPv", leaf, v0)
    {
        return;
    }

    // DrawButton(int, int, int, float, int): it calls DrawButtonSub.
    DC_ROUTINE(0x1690e0, "DrawButton__Fiiifi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169120: goto L169120;
        case 0x16914c: goto L16914c;
        case 0x169178: goto L169178;
        case 0x1691a4: goto L1691a4;
        case 0x1691d0: goto L1691d0;
        case 0x169208: goto L169208;
        case 0x169234: goto L169234;
        case 0x169254: goto L169254;
        case 0x169280: goto L169280;
        case 0x1692ac: goto L1692ac;
        case 0x1692e0: goto L1692e0;
        case 0x169308: goto L169308;
        case 0x169328: goto L169328;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sd(r[5].ud[0]) < -32 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 641 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (r[7].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6] = {};
                    r[7].ud[0] = 0x60;
                    if (call.callGuest(8, 0x169340, 0x169120)) // DrawButtonSub
                        return;
                L169120:
                    goto L169330;
                }
                r[3].ud[0] = r[4].ud[0] & 0x20;
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6] = {};
                    r[7] = {};
                    if (call.callGuest(8, 0x169340, 0x16914c)) // DrawButtonSub
                        return;
                L16914c:
                    goto L169330;
                }
                r[3].ud[0] = r[4].ud[0] & 0x10;
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6].ud[0] = 0x20;
                    r[7] = {};
                    if (call.callGuest(8, 0x169340, 0x169178)) // DrawButtonSub
                        return;
                L169178:
                    goto L169330;
                }
                r[3].ud[0] = r[4].ud[0] & 0x80;
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6].ud[0] = 0x40;
                    r[7] = {};
                    if (call.callGuest(8, 0x169340, 0x1691a4)) // DrawButtonSub
                        return;
                L1691a4:
                    goto L169330;
                }
                r[3].ud[0] = r[4].ud[0] & 0x40;
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6].ud[0] = 0x60;
                    r[7] = {};
                    if (call.callGuest(8, 0x169340, 0x1691d0)) // DrawButtonSub
                        return;
                L1691d0:
                    goto L169330;
                }
                r[3].ud[0] = r[4].ud[0] & 0x1000;
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = r[4].ud[0] & 0x8000;
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[5];
                        r[5] = r[6];
                        r[6].ud[0] = 0x20;
                        r[7].ud[0] = 0x40;
                        if (call.callGuest(8, 0x169340, 0x169208)) // DrawButtonSub
                            return;
                    L169208:
                        goto L169330;
                    }
                    r[2].ud[0] = r[4].ud[0] & 0x2000;
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[5];
                        r[5] = r[6];
                        r[6] = {};
                        r[7].ud[0] = 0x40;
                        if (call.callGuest(8, 0x169340, 0x169234)) // DrawButtonSub
                            return;
                    L169234:
                        goto L169330;
                    }
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6] = {};
                    r[7].ud[0] = 0x20;
                    if (call.callGuest(8, 0x169340, 0x169254)) // DrawButtonSub
                        return;
                L169254:
                    goto L169330;
                }
                r[7].ud[0] = r[4].ud[0] & 0x8000;
                if (r[7].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6].ud[0] = 0x60;
                    r[7].ud[0] = 0x20;
                    if (call.callGuest(8, 0x169340, 0x169280)) // DrawButtonSub
                        return;
                L169280:
                    goto L169330;
                }
                r[8].ud[0] = r[4].ud[0] & 0x2000;
                if (r[8].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6].ud[0] = 0x40;
                    r[7].ud[0] = 0x20;
                    if (call.callGuest(8, 0x169340, 0x1692ac)) // DrawButtonSub
                        return;
                L1692ac:
                    goto L169330;
                }
                r[3].ud[0] = r[4].ud[0] & 0x4000;
                if (r[3].ud[0] != 0)
                {
                    if (r[7].ud[0] != 0)
                    {
                        r[4] = r[5];
                        r[5] = r[6];
                        r[6].ud[0] = 0x60;
                        r[7].ud[0] = 0x40;
                        if (call.callGuest(8, 0x169340, 0x1692e0)) // DrawButtonSub
                            return;
                    L1692e0:
                        goto L169330;
                    }
                    if (r[8].ud[0] != 0)
                    {
                        r[4] = r[5];
                        r[5] = r[6];
                        r[6].ud[0] = 0x40;
                        r[7] = r[6];
                        if (call.callGuest(8, 0x169340, 0x169308)) // DrawButtonSub
                            return;
                    L169308:
                        goto L169330;
                    }
                    r[4] = r[5];
                    r[5] = r[6];
                    r[6].ud[0] = 0x20;
                    r[7] = r[6];
                    if (call.callGuest(8, 0x169340, 0x169328)) // DrawButtonSub
                        return;
                L169328:
                    goto L169330;
                }
            }
        }
    L169330:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1690e0, 0x169120, 0x16914c, 0x169178, 0x1691a4, 0x1691d0, 0x169208, 0x169234, 0x169254, 0x169280,
               0x1692ac, 0x1692e0, 0x169308, 0x169328);
}
