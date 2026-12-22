// The town editor's buttons (EBInit, EBInitIntro: their textures, their state cleared; DrawButtonSub draws one) and
// the pressed button's bounce (init_draw_ok, set_draw_ok, button_scale: the button pressed and 30 frames from the
// press, its scale growing for 5 frames then shrinking back over the next 5), with the OK that goes with it
// (draw_ok: a blinking word and eight sparks; draw_ok_loop counts its frames down). Their state left guest RAM for
// the native world (world.h: editButton..., drawOk...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x169420, "init_draw_ok__Fv", void, init_draw_ok, ())
    {
        World &w = world();
        w.drawOkFrames = 0;
        w.drawOkButton = -1;
    }

    // void set_draw_ok(int what, int button): the button pressed, 30 frames to go.
    DC_FUNCTION(0x169440, "set_draw_ok__Fii", void, set_draw_ok, (int what, int button))
    {
        World &w = world();
        w.drawOkButton = button;
        w.drawOkFrames = 30;
        w.drawOkWhat = what;
    }

    // float button_scale(int button): 1, or for the pressed one 1 + k * t over the first 5 frames, 1 + k * (10 - t)
    // over the next 5 (k gp - 0x7D64's float, t the frames since the press).
    DC_FUNCTION(0x169730, "button_scale__Fi", Float, button_scale, (int button))
    {
        World &w = world();
        if (button != w.drawOkButton)
            return Float(1.0f);
        int n = 30 - w.drawOkFrames;
        Float f;
        if (n >= 5)
        {
            if (n >= 10)
                return Float(1.0f);
            f = Float::raw(10 - n);
        }
        else
            f = Float::raw(n);
        return 1.0f + asFloat(*Pointer<uint32_t>(0x2a1a8c)) * Float(int(f.bits));
    }

    // void EBInit(float scale): the buttons' two textures (0x29A1D0's and 0x29A1D8's names); when both are there,
    // the editor's button state cleared (its scale 4 * scale, its selections -1) and no button pressed.
    DC_FUNCTION(0x168110, "EBInit__Ff", void, EBInit, (Float scale))
    {
        World &w = world();
        w.editButtonTexture = CTextureManager_GetTexture2(kTextures, 0x29a1d0, -1);
        if (!w.editButtonTexture)
            return;
        w.ebOkTexture = CTextureManager_GetTexture2(kTextures, 0x29a1d8, -1);
        if (!w.ebOkTexture)
            return;
        w.ebFrame = 0;
        w.ebCopied = Float(-1.0f).bits;
        w.ebKeyCount = 0;
        w.ebPixelsPerFrame = (4.0f * scale).bits;
        w.ebLength = 0;
        w.editButtonSelect = -1;
        w.editButtonA = 0;
        w.ebDebug = 0;
        ebMotion().entries[0].motion = -1;
        w.ebKeysDone = 0;
        w.ebEndWait = 0;
        w.editButtonB = 0;
        init_draw_ok();
        w.ebEndSound = 1;
        w.ebLoadSound = 1;
    }
    // void draw_ok_loop(): the OK's frames count down to 0.
    DC_FUNCTION(0x169460, "draw_ok_loop__Fv", void, draw_ok_loop, ())
    {
        World &w = world();
        int drawOkFrames = w.drawOkFrames;
        if (drawOkFrames <= 0)
            return;
        w.drawOkFrames = drawOkFrames - 1;
        if (int(w.drawOkFrames) >= 0)
            return;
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
    DC_FUNCTION(0x169340, "DrawButtonSub__Fiiiif", void, DrawButtonSub, (int x, int y, int u, int v, Float scale))
    {
        Frame<0x90> frame;
        Float f = 32.0f * scale;
        int fptosi2 = fptosi(f);
        int fptosi3 = fptosi(f);
        Pointer<IntRect>(frame + 0x80)->x = u;
        Member(IntRect, y, frame + 0x84) = v;
        Member(IntRect, w, frame + 0x88) = 32;
        Member(IntRect, h, frame + 0x8c) = 32;
        Pointer<IntRect>(frame + 0x70)->x = x - ((fptosi2 - 32) >> 1);
        Member(IntRect, y, frame + 0x74) = y - ((fptosi3 - 32) >> 1);
        Member(IntRect, w, frame + 0x78) = fptosi2;
        Member(IntRect, h, frame + 0x7c) = fptosi3;
        int vif1Packet = GetVif1Packet();
        set2DSprite(vif1Packet, world().editButtonTexture, frame + 0x70, frame + 0x80);
    }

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
    DC_FUNCTION(0x168100, "EBInitialize__Fv", void, EBInitialize, ())
    {
        world().ebRunning = 0;
    }

    // void EBFinishSound(int fade, int load): fade the BGM out 100 frames before the end; load (and play at the end)
    // the finish's sound.
    DC_FUNCTION(0x1681f0, "EBFinishSound__Fii", void, EBFinishSound, (int fade, int load))
    {
        World &w = world();
        w.ebEndSound = fade;
        w.ebLoadSound = load;
    }

    // void EBDebug(int on): every key plays itself.
    DC_FUNCTION(0x168420, "EBDebug__Fi", void, EBDebug, (int on))
    {
        world().ebDebug = on;
    }

    // void EBSetMotion(CCharacter *who, int *motions): the motions (to the first negative) copied into the table,
    // each one's start, end and speed from GetMotionInfo and its frames ((end - start) / speed) added to the length;
    // then the sequence on, every key hit so far and the pad in menu mode (0x50).
    DC_FUNCTION(0x1682b0, "EBSetMotion__FP10CCharacterPi", void, EBSetMotion, (int who, int motions))
    {
        World &w = world();
        if (!who)
            return;
        int i = 0;
        int n;
        while (turn(true))
        {
            n = i << 2;
            int n2 = *Pointer<uint32_t>(motions + n);
            if (n2 < 0)
                break;
            Pointer<EbMotionEntry>(((n + i) << 2) + kMotions)->motion = n2;
            i++;
        }
        Pointer<EbMotionEntry>(((n + i) << 2) + kMotions)->motion = -1;
        w.ebCharacter = who;
        int i2 = 0;
        while (turn(true))
        {
            int n3 = ((i2 << 2) + i2) << 2;
            int motion = Pointer<EbMotionEntry>(n3 + kMotions)->motion;
            if (motion < 0)
            {
                w.ebRunning = 1;
                w.ebAllHit = 1;
                CGamePad_MenuModeOn(kPad, 80);
                return;
            }
            Pointer<MotionInfo> motionInfo(CCharacter_GetMotionInfo(w.ebCharacter, motion));
            if (!motionInfo)
                return;
            Float f = Float(int(motionInfo->startFrame));
            Float f2 = Float(int(motionInfo->endFrame));
            Member(EbMotionEntry, start, uint32_t(n3 + 0x266b94)) = f.bits;
            Member(EbMotionEntry, end, uint32_t(n3 + 0x266b98)) = f2.bits;
            Member(EbMotionEntry, speed, uint32_t(n3 + 0x266b9c)) = motionInfo->step;
            int fptosi2 = fptosi((f2 - f) / asFloat(motionInfo->step));
            w.ebLength += fptosi2;
            Member(EbMotionEntry, frames, uint32_t(n3 + 0x266ba0)) = fptosi2;
            i2++;
        }
    }

    // void EBSetKey(float time, int button, int kind): a key (when fewer than 64) at the frame time falls on: the
    // motions' frames before the one time is in, plus (time - its start) / its speed; kind at most 5.
    DC_FUNCTION(0x168430, "EBSetKey__Ffii", void, EBSetKey, (Float time, int button, int kind))
    {
        World &w = world();
        int n, ebKeyCount, i;
        Pointer<EbKey> ebKey;
        Pointer<EbMotionEntry> ebMotionEntry;
        Float start;
        n = kind;
        ebKeyCount = w.ebKeyCount;
        if (ebKeyCount >= 64)
            return;
        ebKey = Pointer<EbKey>((((ebKeyCount << 3) - ebKeyCount) << 2) + kKeys);
        w.ebKeyCount = ebKeyCount + 1;
        ebKey->frame = 0;
        i = 0;
        while (turn(true))
        {
            ebMotionEntry = Pointer<EbMotionEntry>((((i << 2) + i) << 2) + kMotions);
            if (int(ebMotionEntry->motion) < 0)
                goto L1;
            start = asFloat(ebMotionEntry->start);
            if (time >= start && time < asFloat(ebMotionEntry->end))
                break;
            ebKey->frame += ebMotionEntry->frames;
            i++;
        }
        ebKey->frame = fptosi(Float(int(ebKey->frame)) + (time - start) / asFloat(ebMotionEntry->speed));
    L1:
        ebKey->button = button;
        ebKey->pressed = 0;
        if (n >= 6)
            n = 5;
        ebKey->kind = n;
        ebKey->passed = 0;
        ebKey->done = 0;
        ebKey->ahead = 0;
    }

    // void EBExit(): the sequence and its intro off, the pad out of menu mode, the OK cleared; once the background
    // sound has synced, the background read reset.
    DC_FUNCTION(0x168560, "EBExit__Fv", void, EBExit, ())
    {
        World &w = world();
        w.ebRunning = 0;
        w.ebIntroFrame = 0;
        CGamePad_MenuModeOff(kPad);
        w.ebIntro = 0;
        w.ebEndWait = 0;
        init_draw_ok();
        while (turn(true))
        {
            if (!SndSPSeSyncBG())
            {
                InitReadBG();
                return;
            }
        }
    }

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
    DC_FUNCTION(0x168690, "EBLoop__Fv", int, EBLoop, ())
    {
        Frame<0x70> frame;
        World &w = world();
        if (!w.ebRunning)
            return 1;
        int ebEndWait = w.ebEndWait;
        if (ebEndWait > 0)
        {
            if (ebEndWait == 1)
            {
                EBExit();
                return w.ebResult;
            }
            w.ebEndWait = ebEndWait - 1;
            return 0;
        }
        if (!w.ebFrame && w.ebLoadSound)
        {
            StartReadBG();
            SndSPSeLoadBG(47, w.readBuffer, frame + 0x6c);
        }
        ReadBG();
        Float ebPixelsPerFrame = asFloat(w.ebPixelsPerFrame);
        Pointer<EbKey> ebKey(nullptr);
        int n = 0;
        for (int i = 0; turn(i < w.ebKeyCount); i++)
        {
            Pointer<EbKey> ebKey2((((i << 3) - i) << 2) + kKeys);
            Float f = Float(int(w.ebFrame - ebKey2->frame)) * ebPixelsPerFrame;
            int n2 = 0;
            int kind = ebKey2->kind;
            if (kind > 0)
                n2 = (6 - kind) << 6;
            ebKey2->ahead = 0;
            if (f <= 0.0f)
            {
                if (f > -16.0f)
                    ebKey = ebKey2;
                if (n2 > 0 && f <= 16.0f - Float(n2))
                    ebKey2->ahead = 1;
            }
            else
            {
                if (f < 48.0f)
                    ebKey = ebKey2;
                else
                    ebKey2->passed = 1;
                if (f < 24.0f)
                    n = 1;
            }
            if (w.ebDebug && w.ebFrame == ebKey2->frame)
            {
                SndSePlay(9, -1, 0);
                SndSePlay(1, -1, 0);
            }
        }
        int n3 = 0;
        if (!ebKey)
        {
            if (CGamePad_GetPadDown(kPad))
                n3 = 1;
        }
        else
        {
            int padDown = CGamePad_GetPadDown(kPad);
            ebKey->pressed |= padDown;
            if (ebKey->pressed == *Pointer<uint32_t>(ebKey.address + 4))
            {
                if (!ebKey->done)
                {
                    if (n)
                        SndSePlay(10, -1, 0);
                    else
                        SndSePlay(9, -1, 0);
                    set_draw_ok(n, int(ebKey.address - kKeys) / 28);
                    w.ebAllHit &= n;
                    w.ebKeysDone++;
                }
                ebKey->done = 1;
            }
            int n4 = *Pointer<uint32_t>(ebKey.address + 4);
            if (n4 ^ (n4 | ebKey->pressed))
                n3 = 1;
        }
        int i2 = 0;
        int ebKeyCount;
        for (;;)
        {
            ebKeyCount = w.ebKeyCount;
            if (i2 >= ebKeyCount)
                break;
            loopTurned();
            Pointer<EbKey> ebKey3((((i2 << 3) - i2) << 2) + kKeys);
            if (!ebKey3->passed)
                break;
            if (*Pointer<uint32_t>(ebKey3.address + 4) != ebKey3->pressed)
                n3 = 1;
            i2++;
        }
        if (n3 && !w.ebDebug && w.ebKeysDone < ebKeyCount && !*Pointer<uint32_t>(0x2a2734))
        {
            SndBgmFadeOut(40, 0);
            w.ebEndWait = 80;
            w.ebResult = -1;
            w.ebFrame++;
            return 0;
        }
        if (w.ebFrame == w.ebLength - 100 && w.ebEndSound)
            SndBgmFadeOut(100, 0);
        if (w.ebFrame < w.ebLength)
        {
            w.ebCopied = w.ebNeverSet;
            draw_ok_loop();
            w.ebFrame++;
            return 0;
        }
        if (w.ebLoadSound)
        {
            do
            {
            } while (turn(SndSPSeSyncBG()));
            SndSPSePlay(47, -1);
        }
        w.ebEndWait = 160;
        w.ebResult = w.ebAllHit + 1;
        return 0;
    }

    // void EBDraw(): while the intro or the sequence runs (bilinear off, nothing when the editor's draw is off): at
    // the end the result's word (missed / one late / all hit, from the OK's texture) blinking at the centre; in the
    // intro the three bands (40, 160, 64 black; two white over 32) sliding in with the wipe and the start word
    // blinking (0x29A1C0's rectangle), a tick every 8 frames; in the sequence the bands, then each key not yet done
    // as its button (DrawButton) 200 - frames x ebPixelsPerFrame along, scaled by button_scale, and the last done
    // one's OK.
    DC_FUNCTION(0x168b80, "EBDraw__Fv", void, EBDraw, ())
    {
        Frame<0xe0> frame;
        if (!world().ebIntro && !world().ebRunning)
            return;
        setbilinear(0);
        if (*Pointer<uint32_t>(0x2a2734))
            return;
        if (world().ebEndWait > 0)
        {
            CTextureManager_ReloadTexture(kTextures, GetVif1Packet(), 45);
            int n = frame + 0x5c;
            Member(EBDrawFrame, picture.h, uint32_t(n)) = 0;
            int n2 = frame + 0x58;
            Member(EBDrawFrame, picture.w, uint32_t(n2)) = 0;
            int n3 = frame + 0x54;
            Member(EBDrawFrame, picture.y, uint32_t(n3)) = 0;
            Member(EBDrawFrame, picture.x, frame + 0x50) = 0;
            int ebResult = world().ebResult;
            if (ebResult < 0)
            {
                *Pointer<uint32_t>(frame + 0x90) = 0;
                *Pointer<uint32_t>(frame + 0x94) = 80;
                *Pointer<uint32_t>(frame + 0x98) = 146;
                *Pointer<uint32_t>(frame + 0x9c) = 60;
                *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(frame + 0x90);
            }
            if (ebResult == 2)
            {
                *Pointer<uint32_t>(frame + 0xa0) = 0;
                *Pointer<uint32_t>(frame + 0xa4) = 0;
                *Pointer<uint32_t>(frame + 0xa8) = 256;
                *Pointer<uint32_t>(frame + 0xac) = 70;
                *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(frame + 0xa0);
            }
            if (ebResult == 1)
            {
                *Pointer<uint32_t>(frame + 0xb0) = 0;
                *Pointer<uint32_t>(frame + 0xb4) = 146;
                *Pointer<uint32_t>(frame + 0xb8) = 184;
                *Pointer<uint32_t>(frame + 0xbc) = 64;
                *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(frame + 0xb0);
            }
            int w = Member(EBDrawFrame, picture.w, uint32_t(n2));
            int n4 = 320 - (w >> 1);
            int h = Member(EBDrawFrame, picture.h, uint32_t(n));
            int n5 = 224 - (h >> 1);
            if (ebResult <= 0)
            {
                int n6 = world().ebEndWait >> 2;
                int i = n6 & 1;
                if (n6 < 0 && i)
                    i -= 2;
                if (!i)
                    return;
            }
            Pointer<IntRect>(frame + 0xc0)->x = n4;
            Member(IntRect, y, frame + 0xc4) = n5;
            Member(IntRect, w, frame + 0xc8) = w;
            Member(IntRect, h, frame + 0xcc) = h;
            int vif1Packet = GetVif1Packet();
            set2DSprite2(vif1Packet, world().ebOkTexture, frame + 0xc0, Member(EBDrawFrame, picture.x, frame + 0x50), Member(EBDrawFrame, picture.y, uint32_t(n3)));
            return;
        }
        // three bands: (0, 0xA00, 0x2800, 0x100), (0xA80, 0xA00, 0x400, 0x100), (0xC00, 0xA00, 0x100, 0x100)
        Member(EBDrawFrame, bands[0].x, frame + 0x60) = 0;
        Member(EBDrawFrame, bands[0].y, frame + 0x64) = 2560;
        Member(EBDrawFrame, bands[0].w, frame + 0x68) = 10240;
        Member(EBDrawFrame, bands[0].h, frame + 0x6c) = 256;
        Member(EBDrawFrame, bands[1].x, frame + 0x70) = 2688;
        Member(EBDrawFrame, bands[1].y, frame + 0x74) = 2560;
        Member(EBDrawFrame, bands[1].w, frame + 0x78) = 1024;
        Member(EBDrawFrame, bands[1].h, frame + 0x7c) = 256;
        Member(EBDrawFrame, bands[2].x, frame + 0x80) = 3072;
        Member(EBDrawFrame, bands[2].y, frame + 0x84) = 2560;
        Member(EBDrawFrame, bands[2].w, frame + 0x88) = 256;
        Member(EBDrawFrame, bands[2].h, frame + 0x8c) = 256;
        if (!world().ebIntro)
        {
            if (!world().ebRunning)
                return;
            CTextureManager_ReloadTexture(kTextures, GetVif1Packet(), 45);
            MGFillBox(frame + 0x60, 0, 40, 160, 64);
            MGFillBox(frame + 0x70, 255, 255, 255, 32);
            MGFillBox(frame + 0x80, 255, 255, 255, 32);
            Pointer<CCharacter> ebCharacter(world().ebCharacter);
            CCharacter_GetMotionInfo(ebCharacter, ebCharacter->motionNo);
            Float ebPixelsPerFrame = asFloat(world().ebPixelsPerFrame);
            for (int ebKeysDone = world().ebKeysDone; turn(ebKeysDone < world().ebKeyCount); ebKeysDone++)
            {
                Pointer<EbKey> ebKey((((ebKeysDone << 3) - ebKeysDone) << 2) + kKeys);
                Float f = 200.0f - Float(int(world().ebFrame - ebKey->frame)) * ebPixelsPerFrame;
                fptosi(f);
                int fptosi2 = fptosi(f);
                Float button_scale2 = button_scale(ebKeysDone);
                DrawButton(ebKey->button, fptosi2, 320, button_scale2, ebKey->ahead);
            }
            int ebKeysDone2 = world().ebKeysDone;
            if (ebKeysDone2 <= 0)
                return;
            int n7 = ebKeysDone2 - 1;
            Float f2 = 200.0f - Float(int(world().ebFrame - Pointer<EbKey>((((n7 << 3) - n7) << 2) + kKeys)->frame)) * ebPixelsPerFrame;
            fptosi(f2);
            draw_ok(fptosi(f2));
            return;
        }
        CTextureManager_ReloadTexture(kTextures, GetVif1Packet(), 45);
        int n8 = ebDrawRect().x << 4;
        Pointer<IntRect>(frame + 0x60)->x += n8;
        Pointer<IntRect>(frame + 0x70)->x += n8;
        Pointer<IntRect>(frame + 0x80)->x += n8;
        MGFillBox(frame + 0x60, 0, 40, 160, 64);
        MGFillBox(frame + 0x70, 255, 255, 255, 32);
        MGFillBox(frame + 0x80, 255, 255, 255, 32);
        int n9 = world().ebIntroFrame >> 2;
        int i2 = n9 & 1;
        if (n9 < 0 && i2)
            i2 -= 2;
        if (i2)
        {
            int width = caution().width;
            int height = caution().height;
            Pointer<IntRect>(frame + 0xd0)->x = 320 - (width >> 1);
            Member(IntRect, y, frame + 0xd4) = 224 - (height >> 1);
            Member(IntRect, w, frame + 0xd8) = width;
            Member(IntRect, h, frame + 0xdc) = height;
            int vif1Packet2 = GetVif1Packet();
            set2DSprite2(vif1Packet2, world().ebOkTexture, frame + 0xd0, caution().texU, caution().texV);
        }
        int ebIntroFrame = world().ebIntroFrame;
        int i3 = ebIntroFrame & 7;
        if (ebIntroFrame < 0 && i3)
            i3 -= 8;
        if (i3)
            return;
        SndSePlay(8, -1, 0);
    }

    // CommandTEX_ANIME_END(void **): a leaf (no calls).
    DC_FUNCTION(0x1680f0, "CommandTEX_ANIME_END__FPPv", void, CommandTEX_ANIME_END, (int a0))
    {

    }

    // DrawButton(int, int, int, float, int): it calls DrawButtonSub.
    DC_FUNCTION(0x1690e0, "DrawButton__Fiiifi", void, DrawButton, (int a0, int a1, int a2, Float a3, int a4))
    {
        if (a1 < -32)
            return;
        if (a1 >= 641)
            return;
        if (a4)
        {
            DrawButtonSub(a1, a2, 0, 96, a3);
            return;
        }
        if (a0 & 32)
        {
            DrawButtonSub(a1, a2, 0, 0, a3);
            return;
        }
        if (a0 & 16)
        {
            DrawButtonSub(a1, a2, 32, 0, a3);
            return;
        }
        if (a0 & 128)
        {
            DrawButtonSub(a1, a2, 64, 0, a3);
            return;
        }
        if (a0 & 64)
        {
            DrawButtonSub(a1, a2, 96, 0, a3);
            return;
        }
        if (a0 & 4096)
        {
            if (a0 & 32768)
            {
                DrawButtonSub(a1, a2, 32, 64, a3);
                return;
            }
            if (a0 & 8192)
            {
                DrawButtonSub(a1, a2, 0, 64, a3);
                return;
            }
            DrawButtonSub(a1, a2, 0, 32, a3);
            return;
        }
        int n = a0 & 32768;
        if (n)
        {
            DrawButtonSub(a1, a2, 96, 32, a3);
            return;
        }
        int n2 = a0 & 8192;
        if (n2)
        {
            DrawButtonSub(a1, a2, 64, 32, a3);
            return;
        }
        if (!(a0 & 16384))
            return;
        if (n)
        {
            DrawButtonSub(a1, a2, 96, 64, a3);
            return;
        }
        if (n2)
        {
            DrawButtonSub(a1, a2, 64, 64, a3);
            return;
        }
        DrawButtonSub(a1, a2, 32, 32, a3);
    }
}
