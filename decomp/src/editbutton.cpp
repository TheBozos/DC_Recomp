// The town editor's buttons (EBInit, EBInitIntro: their textures, their state cleared; DrawButtonSub draws one) and
// the pressed button's bounce (init_draw_ok, set_draw_ok, button_scale: the button pressed and 30 frames from the
// press, its scale growing for 5 frames then shrinking back over the next 5), with the OK that goes with it
// (draw_ok: a blinking word and eight sparks; draw_ok_loop counts its frames down). Their state left guest RAM for
// the native world (world.h: editButton..., drawOk...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        Float f2;
        if (n >= 5)
        {
            if (n >= 10)
                return Float(1.0f);
            f2 = Float::raw(10 - n);
        }
        else
            f2 = Float::raw(n);
        return 1.0f + 0.2f * Float(int(f2.bits));
    }

    // void EBInit(float scale): the buttons' two textures (0x29A1D0's and 0x29A1D8's names); when both are there,
    // the editor's button state cleared (its scale 4 * scale, its selections -1) and no button pressed.
    DC_FUNCTION(0x168110, "EBInit__Ff", void, EBInit, (Float scale))
    {
        World &w = world();
        w.editButtonTexture = CTextureManager_GetTexture2(TexManager, 0x29a1d0 /* "ebat" */, -1);
        if (!w.editButtonTexture)
            return;
        w.ebOkTexture = CTextureManager_GetTexture2(TexManager, 0x29a1d8 /* "ebat2" */, -1);
        if (!w.ebOkTexture)
            return;
        w.ebFrame = 0;
        w.ebCopied = Float(-1.0f).bits;
        w.ebKeyCount = 0;
        w.ebPixelsPerFrame = 4.0f * scale;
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
    DC_FUNCTION(0x169490, "draw_ok__Fi", void, draw_ok, (int x4))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        World &w = world();
        int drawOkFrames = w.drawOkFrames;
        if (drawOkFrames <= 0)
            return;
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x94) = 208;
        *Pointer<uint32_t>(frame + 0x98) = 26;
        *Pointer<uint32_t>(frame + 0x9c) = 16;
        *Pointer<uint32_t>(frame + 0xa0) = 0;
        *Pointer<uint32_t>(frame + 0xa4) = 224;
        *Pointer<uint32_t>(frame + 0xa8) = 40;
        *Pointer<uint32_t>(frame + 0xac) = 16;
        *Pointer<uint32_t>(frame + 0xb0) = 32;
        *Pointer<uint32_t>(frame + 0xb4) = 96;
        *Pointer<uint32_t>(frame + 0xb8) = 32;
        *Pointer<uint32_t>(frame + 0xbc) = 32;
        int n = frame + 0x90;
        if (w.drawOkWhat)
            n = frame + 0xa0;
        int n2 = drawOkFrames / 3;
        int i = n2 & 1;
        if (n2 < 0 && i)
            i -= 2;
        if (i)
        {
            int n3 = *Pointer<uint32_t>(n + 8);
            int n4 = *Pointer<uint32_t>(n + 12);
            intRect->x = 200 - (n3 >> 1);
            intRect->y = 318 - n4;
            intRect->w = n3;
            intRect->h = n4;
            int vif1Packet = GetVif1Packet();
            set2DSprite2(vif1Packet, w.ebOkTexture, intRect, *Pointer<uint32_t>(n), *Pointer<uint32_t>(n + 4));
        }
        int n3 = x4 + 24;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            int n4 = (dir + i2 * 16).address;
            sceVu0Normalize(n4, n4);
            sceVu0ScaleVector(vector.address, n4, 2.0f * Float(int(30 - w.drawOkFrames)));
            int n5 = *Pointer<uint32_t>(frame + 0xb0 + 8);
            int n6 = n3 + fptosi(vector->x) - (n5 >> 1);
            int fptosi2 = fptosi(vector->y);
            int n7 = *Pointer<uint32_t>(frame + 0xb0 + 12);
            int n8 = fptosi2 + 352 - n7 - 2;
            int n9 = 128 - dptoli(dpdiv(dpmul(0x4060000000000000, fptodp(Float(int(30 - (w.drawOkFrames << 1))))), 0x403e000000000000));
            if (n9 > 0)
            {
                intRect2->x = n6;
                intRect2->y = n8;
                intRect2->w = n5;
                intRect2->h = n7;
                int vif1Packet = GetVif1Packet();
                set2DSprite3(vif1Packet, w.editButtonTexture, intRect2, frame + 0xb0, n9 & 255);
            }
        }
    }
    // void EBInitIntro(): the buttons' texture (0x29A1D0) and the OK's (0x29A1D8) found, else nothing;
    // then the intro's frame cleared, the intro on and the screen's rectangle (640 x 448, as 0x280, 0, 0, 0x1C0) to
    // 0x1D18F60.
    DC_FUNCTION(0x168200, "EBInitIntro__Fv", void, EBInitIntro, ())
    {
        World &w = world();
        const int textures = 0x1c75870;
        w.editButtonTexture = CTextureManager_GetTexture2(textures, 0x29a1d0, -1);
        if (!w.editButtonTexture)
            return;
        w.ebOkTexture = CTextureManager_GetTexture2(textures, 0x29a1d8, -1);
        if (!w.ebOkTexture)
            return;
        w.ebIntroFrame = 0;
        w.ebIntro = 1;
        *Pointer<IntRect>(0x1d18f60) = IntRect{640, 0, 0, 448};
    }

    // void DrawButtonSub(int x, int y, int u, int v, float scale): a 32 x 32 button (from (u, v) in the buttons'
    // texture) drawn 32 x scale big, centred where the 32-pixel one would be at (x, y), by 0x15C000.
    DC_FUNCTION(0x169340, "DrawButtonSub__Fiiiif", void, DrawButtonSub, (int x4, int y4, int u, int v, Float scale))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        Float f2 = 32.0f * scale;
        int fptosi2 = fptosi(f2);
        int fptosi3 = fptosi(f2);
        intRect2->x = u;
        intRect2->y = v;
        intRect2->w = 32;
        intRect2->h = 32;
        intRect->x = x4 - ((fptosi2 - 32) >> 1);
        intRect->y = y4 - ((fptosi3 - 32) >> 1);
        intRect->w = fptosi2;
        intRect->h = fptosi3;
        int vif1Packet = GetVif1Packet();
        set2DSprite(vif1Packet, world().editButtonTexture, intRect, intRect2);
    }

    // The button sequence: the motions' table (0x266B90, five words each: the motion, then its start and end frames
    // and speed as floats, then its frames), the keys (0x1D18F70, eb_key: seven words each, at most 64: the frame, the
    // button, the kind, the buttons pressed, done, shown, late) and its state (world.h: eb...).
    namespace
    {
        constexpr uint32_t kMotions = 0x266b90, kKeys = 0x1d18f70, kPad = 0x1cbc540, kFptosi = 0x1110b0;

    }

    // void EBInitialize(): the sequence off.
    DC_FUNCTION(0x168100, "EBInitialize__Fv", void, EBInitialize, ())
    {
        world().ebRunning = 0;
    }

    // void EBFinishSound(int fade, int load): fade the BGM out 100 frames before the end; load (and play at the end)
    // the finish's sound.
    DC_FUNCTION(0x1681f0, "EBFinishSound__Fii", void, EBFinishSound, (int fade4, int load))
    {
        World &w = world();
        w.ebEndSound = fade4;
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
        do
        {
            int n = *Pointer<uint32_t>(motions + i * 4);
            if (n < 0)
                break;
            eb_motion->entries[i].motion = n;
            i++;
        } while (turn(true));
        eb_motion->entries[i].motion = -1;
        w.ebCharacter = Pointer<CCharacter>(who);
        int i2 = 0;
        do
        {
            int motion2 = eb_motion->entries[i2].motion;
            if (motion2 < 0)
            {
                w.ebRunning = 1;
                w.ebAllHit = 1;
                CGamePad_MenuModeOn(GamePad, 80);
                return;
            }
            Pointer<MotionInfo> motionInfo(CCharacter_GetMotionInfo(w.ebCharacter, motion2));
            if (!motionInfo)
                return;
            Float f2 = Float(motionInfo->startFrame);
            Float f3 = Float(motionInfo->endFrame);
            eb_motion->entries[i2].start = f2;
            eb_motion->entries[i2].end = f3;
            eb_motion->entries[i2].speed = motionInfo->step;
            int fptosi2 = fptosi((f3 - f2) / motionInfo->step);
            w.ebLength += fptosi2;
            eb_motion->entries[i2].frames = fptosi2;
            i2++;
        } while (turn(true));
    }

    // void EBSetKey(float time, int button, int kind): a key (when fewer than 64) at the frame time falls on: the
    // motions' frames before the one time is in, plus (time - its start) / its speed; kind at most 5.
    DC_FUNCTION(0x168430, "EBSetKey__Ffii", void, EBSetKey, (Float time, int button, int kind))
    {
        World &w = world();
        int n = kind;
        int ebKeyCount = w.ebKeyCount;
        if (ebKeyCount >= 64)
            return;
        w.ebKeyCount = ebKeyCount + 1;
        eb_key[ebKeyCount].frame = 0;
        int i = 0;
        while (eb_motion->entries[i].motion >= 0)
        {
            Float start = Pointer<EbMotionEntry>(AddressOf(eb_motion, entries[i]).address)->start;
            if (time >= start && time < Pointer<EbMotionEntry>(AddressOf(eb_motion, entries[i]).address)->end)
            {
                eb_key[ebKeyCount].frame = fptosi(Float(eb_key[ebKeyCount].frame) + (time - start) / Pointer<EbMotionEntry>(AddressOf(eb_motion, entries[i]).address)->speed);
                break;
            }
            eb_key[ebKeyCount].frame += Pointer<EbMotionEntry>(AddressOf(eb_motion, entries[i]).address)->frames;
            i++;
            loopTurned();
        }
        eb_key[ebKeyCount].button = button;
        eb_key[ebKeyCount].pressed = 0;
        if (n >= 6)
            n = 5;
        eb_key[ebKeyCount].kind = n;
        eb_key[ebKeyCount].passed = 0;
        eb_key[ebKeyCount].done = 0;
        eb_key[ebKeyCount].ahead = 0;
    }

    // void EBExit(): the sequence and its intro off, the pad out of menu mode, the OK cleared; once the background
    // sound has synced, the background read reset.
    DC_FUNCTION(0x168560, "EBExit__Fv", void, EBExit, ())
    {
        World &w = world();
        w.ebRunning = 0;
        w.ebIntroFrame = 0;
        CGamePad_MenuModeOff(GamePad);
        w.ebIntro = 0;
        w.ebEndWait = 0;
        init_draw_ok();
        do
        {
            if (!SndSPSeSyncBG())
            {
                InitReadBG();
                return;
            }
        } while (turn(true));
    }

    // int EBIntroLoop(): 1 when no intro; else the wipe's two edges (0x1D18F60, 0x1D18F68) at 640 - x and x, x
    // growing 6.4 a frame to 640, and past 100 frames the full screen (0, 0, 640, 448) there and 1; else 0.
    DC_FUNCTION(0x1685c0, "EBIntroLoop__Fv", int, EBIntroLoop, ())
    {
        Frame<0x0> frame;
        World &w = world();
        if (!w.ebIntro)
            return 1;
        int ebIntroFrame = w.ebIntroFrame;
        int n = ebIntroFrame * 640 / 100;
        if (n >= 641)
            n = 640;
        ebDrawRect().x = 640 - n;
        ebDrawRect().w = n;
        w.ebIntroFrame++;
        if (w.ebIntroFrame < 101)
            return 0;
        *Pointer<uint32_t>(frame + -0x10) = 0;
        *Pointer<uint32_t>(frame + -0xc) = 0;
        *Pointer<uint32_t>(frame + -0x8) = 640;
        *Pointer<uint32_t>(frame + -0x4) = 448;
        *draw_rect.as<Quad>() = *Pointer<Quad>(frame + -0x10);
        return 1;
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
        Float ebPixelsPerFrame = w.ebPixelsPerFrame;
        Pointer<EbKey> ebKey(nullptr);
        int n = 0;
        for (int i = 0; turn(i < w.ebKeyCount); i++)
        {
            Float f2 = Float(w.ebFrame - eb_key[i].frame) * ebPixelsPerFrame;
            int n2 = 0;
            int kind = eb_key[i].kind;
            if (kind > 0)
                n2 = (6 - kind) << 6;
            eb_key[i].ahead = 0;
            if (f2 <= 0.0f)
            {
                if (f2 > -16.0f)
                    ebKey = eb_key + i;
                if (n2 > 0 && f2 <= 16.0f - Float(n2))
                    eb_key[i].ahead = 1;
            }
            else
            {
                if (f2 < 48.0f)
                    ebKey = eb_key + i;
                else
                    eb_key[i].passed = 1;
                if (f2 < 24.0f)
                    n = 1;
            }
            if (w.ebDebug && w.ebFrame == eb_key[i].frame)
            {
                SndSePlay(9, -1, 0);
                SndSePlay(1, -1, 0);
            }
        }
        int n2 = 0;
        if (!ebKey)
        {
            if (CGamePad_GetPadDown(GamePad))
                n2 = 1;
        }
        else
        {
            int padDown = CGamePad_GetPadDown(GamePad);
            ebKey->pressed |= padDown;
            if (ebKey->pressed == ebKey->button)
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
            int n3 = ebKey->button;
            if (n3 ^ (n3 | ebKey->pressed))
                n2 = 1;
        }
        int i = 0;
        int ebKeyCount;
        for (;;)
        {
            ebKeyCount = w.ebKeyCount;
            if (i >= ebKeyCount)
                break;
            loopTurned();
            if (!eb_key[i].passed)
                break;
            if (eb_key[i].button != eb_key[i].pressed)
                n2 = 1;
            i++;
        }
        if (n2 && !w.ebDebug && w.ebKeysDone < ebKeyCount && !*EdDebugParamDrawOff)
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
        w.ebResult = (w.ebAllHit != 0) + 1;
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
        Pointer<EBDrawFrame> eBDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        Pointer<IntRect> intRect3(frame + 0x80);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        if (!world().ebIntro && !world().ebRunning)
            return;
        setbilinear(0);
        if (*EdDebugParamDrawOff)
            return;
        if (world().ebEndWait > 0)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 45);
            eBDrawFrame->picture.h = 0;
            eBDrawFrame->picture.w = 0;
            eBDrawFrame->picture.y = 0;
            eBDrawFrame->picture.x = 0;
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
            int w = eBDrawFrame->picture.w;
            int n = 320 - (w >> 1);
            int h = eBDrawFrame->picture.h;
            int n2 = 224 - (h >> 1);
            if (ebResult <= 0)
            {
                int n3 = world().ebEndWait >> 2;
                int i = n3 & 1;
                if (n3 < 0 && i)
                    i -= 2;
                if (!i)
                    return;
            }
            intRect4->x = n;
            intRect4->y = n2;
            intRect4->w = w;
            intRect4->h = h;
            int vif1Packet = GetVif1Packet();
            set2DSprite2(vif1Packet, world().ebOkTexture, intRect4, eBDrawFrame->picture.x, eBDrawFrame->picture.y);
            return;
        }
        // three bands: (0, 0xA00, 0x2800, 0x100), (0xA80, 0xA00, 0x400, 0x100), (0xC00, 0xA00, 0x100, 0x100)
        eBDrawFrame->bands[0].x = 0;
        eBDrawFrame->bands[0].y = 2560;
        eBDrawFrame->bands[0].w = 10240;
        eBDrawFrame->bands[0].h = 256;
        eBDrawFrame->bands[1].x = 2688;
        eBDrawFrame->bands[1].y = 2560;
        eBDrawFrame->bands[1].w = 1024;
        eBDrawFrame->bands[1].h = 256;
        eBDrawFrame->bands[2].x = 3072;
        eBDrawFrame->bands[2].y = 2560;
        eBDrawFrame->bands[2].w = 256;
        eBDrawFrame->bands[2].h = 256;
        if (!world().ebIntro)
        {
            if (!world().ebRunning)
                return;
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 45);
            MGFillBox(intRect, 0, 40, 160, 64);
            MGFillBox(intRect2, 255, 255, 255, 32);
            MGFillBox(intRect3, 255, 255, 255, 32);
            Pointer<CCharacter> ebCharacter = world().ebCharacter;
            CCharacter_GetMotionInfo(ebCharacter, ebCharacter->motionNo);
            Float ebPixelsPerFrame = world().ebPixelsPerFrame;
            for (int ebKeysDone = world().ebKeysDone; turn(ebKeysDone < world().ebKeyCount); ebKeysDone++)
            {
                Float f2 = 200.0f - Float(world().ebFrame - eb_key[ebKeysDone].frame) * ebPixelsPerFrame;
                fptosi(f2);
                int fptosi2 = fptosi(f2);
                Float button_scale2 = button_scale(ebKeysDone);
                DrawButton(eb_key[ebKeysDone].button, fptosi2, 320, button_scale2, eb_key[ebKeysDone].ahead);
            }
            int ebKeysDone = world().ebKeysDone;
            if (ebKeysDone <= 0)
                return;
            Float f2 = 200.0f - Float(world().ebFrame - eb_key[ebKeysDone - 1].frame) * ebPixelsPerFrame;
            fptosi(f2);
            draw_ok(fptosi(f2));
            return;
        }
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 45);
        int n = ebDrawRect().x << 4;
        intRect->x += n;
        intRect2->x += n;
        intRect3->x += n;
        MGFillBox(intRect, 0, 40, 160, 64);
        MGFillBox(intRect2, 255, 255, 255, 32);
        MGFillBox(intRect3, 255, 255, 255, 32);
        int n2 = world().ebIntroFrame >> 2;
        int i = n2 & 1;
        if (n2 < 0 && i)
            i -= 2;
        if (i)
        {
            int width = caution().width;
            int height = caution().height;
            intRect5->x = 320 - (width >> 1);
            intRect5->y = 224 - (height >> 1);
            intRect5->w = width;
            intRect5->h = height;
            int vif1Packet = GetVif1Packet();
            set2DSprite2(vif1Packet, world().ebOkTexture, intRect5, caution().texU, caution().texV);
        }
        int ebIntroFrame = world().ebIntroFrame;
        int i2 = ebIntroFrame & 7;
        if (ebIntroFrame < 0 && i2)
            i2 -= 8;
        if (i2)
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
