// The town editor's frame image (EdSaveFrameImage*): the picture of the town the editor keeps (a CTexture at
// 0x1D19AA0) and its flag "waiting to be saved", which left guest RAM for the native world (world.h: saveFrameImage).
// Every routine that reads or writes the flag is here, each one resumable at its labels (DC_RESUMES), so no original
// code runs on after a stop inside them and reads the flag's old guest word.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        constexpr uint32_t kFrameImage = 0x1d19aa0; // CTexture, 0x50 bytes (5 quadwords)
        constexpr uint32_t kFrameImageSave = 0x1d19ac8; // inside it: what the save routine is given

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        void set(const Call &call, int r, uint32_t v) { call.ctx->r[r].ud[0] = sx(v); }
    }

    // void EdSaveFrameImage(CTexture texture): the texture (passed by value: a0 is the caller's copy) copied to a
    // stack copy of its own (doublewords, 5 times 16 bytes), the flag set, the copy then stored as the frame image
    // (quadwords). The registers move as the original's: a0/a2/a3 the first loop's source, count and destination (a1,
    // v1 the doublewords); a2/a0/a1 the second's source, count and destination (v1 the quadword).
    DC_ROUTINE(0x173e00, "EdSaveFrameImage__F8CTexture", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x173e0c: goto copyIn;
        case 0x173e48: goto copyOut;
        default: break;
        }
        set(call, 29, call.sp() - 0x50);
        set(call, 7, call.sp());
        set(call, 6, 5);
    copyIn:
        std::memcpy(&r[5].ud[0], at(call.ram, r[4].uw[0], 8), 8);
        std::memcpy(&r[3].ud[0], at(call.ram, r[4].uw[0] + 8, 8), 8);
        set(call, 4, r[4].uw[0] + 16);
        set(call, 6, r[6].uw[0] - 1);
        std::memcpy(at(call.ram, r[7].uw[0], 8), &r[5].ud[0], 8);
        std::memcpy(at(call.ram, r[7].uw[0] + 8, 8), &r[3].ud[0], 8);
        set(call, 7, r[7].uw[0] + 16);
        if (static_cast<int64_t>(r[6].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x173e0c))
                return;
            goto copyIn;
        }
        set(call, 3, 1);
        world().saveFrameImage = 1;
        set(call, 6, call.sp());
        set(call, 3, 0x1d20000);
        set(call, 5, kFrameImage);
        set(call, 4, 5);
    copyOut:
        std::memcpy(&r[3], at(call.ram, r[6].uw[0] & ~15u, 16), 16);
        set(call, 6, r[6].uw[0] + 16);
        set(call, 4, r[4].uw[0] - 1);
        std::memcpy(at(call.ram, r[5].uw[0] & ~15u, 16), &r[3], 16);
        set(call, 5, r[5].uw[0] + 16);
        if (static_cast<int64_t>(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x173e48))
                return;
            goto copyOut;
        }
        set(call, 29, call.sp() + 0x50);
    }
    DC_RESUMES(0x173e00, 0x173e0c, 0x173e48);

    // void EdSaveFrameImageTask(): each frame, while the flag is set, the frame image is saved (0x12F970, guest
    // code, given the image's +0x28 and three zero quadwords) and re-initialized (CTexture::Initialize), the flag then
    // cleared. v1 keeps the flag as read.
    DC_ROUTINE(0x173e70, "EdSaveFrameImageTask__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x173ea0: goto saved;
        case 0x173eb0: goto cleared;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        set(call, 3, static_cast<uint32_t>(world().saveFrameImage));
        if (world().saveFrameImage == 0)
            goto done;
        set(call, 2, 0x1d20000);
        set(call, 4, kFrameImageSave);
        r[5] = {}, r[6] = {}, r[7] = {};
        if (call.callGuest(8, 0x12f970, 0x173ea0))
            return;
    saved:
        set(call, 2, 0x1d20000);
        set(call, 4, kFrameImage);
        if (call.callGuest(8, 0x130f20, 0x173eb0))
            return;
    cleared:
        world().saveFrameImage = 0;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173e70, 0x173ea0, 0x173eb0);

    // void EdSaveFrameImageInit(): the frame image initialized (CTexture::Initialize), nothing waiting.
    DC_ROUTINE(0x173ed0, "EdSaveFrameImageInit__Fv", calls, none)
    {
        if (call.from != 0x173ee8)
        {
            call.open(0x10, {{31, 0}});
            set(call, 2, 0x1d20000);
            set(call, 4, kFrameImage);
            if (call.callGuest(8, 0x130f20, 0x173ee8))
                return;
        }
        world().saveFrameImage = 0;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173ed0, 0x173ee8);

    // int CheckEditEffect(EDIT_EFFECT_INFO *info, float now): whether an editor effect shows: on (+ 0x10 > 0), its map
    // flag (+ 0x14, when > 0) not set, the hour inside its window (+ 0x18 to + 0x1C, which may wrap past midnight),
    // and its frame (+ 0x20, when there) and every parent (+ 0x110) on (+ 0xB0 bit 0). 1, or v0 cleared whole. s0
    // info, f20 now; v1 walks the frames, its loop's head 0x166CC8.
    DC_ROUTINE(0x166bb0, "CheckEditEffect__FP16EDIT_EFFECT_INFOf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        auto word = [&](uint32_t a) { return sx(*Ptr<uint32_t>{call.ram, a}); };
        auto on = [&] {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0] + 0xb0})) & 1;
            return r[2].ud[0] != 0;
        };
        switch (call.from)
        {
        case 0x166bf4: goto flagged;
        case 0x166cc8: goto frame;
        default: break;
        }
        call.open(0x30, saves);
        *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
        r[16] = r[4], call.ctx->fu[20] = call.ctx->fu[12];
        r[2].ud[0] = word(r[4].uw[0] + 0x10);
        if (static_cast<int64_t>(r[2].ud[0]) <= 0)
            goto no;
        r[4].ud[0] = word(r[16].uw[0] + 0x14);
        if (static_cast<int64_t>(r[4].ud[0]) > 0)
        {
            if (call.callGuest(8, 0x178050, 0x166bf4)) // EdGetMapFlag
                return;
        flagged:
            if (r[2].ud[0] != 0)
                goto no;
        }
        {
            const uint32_t fromBits = *Ptr<uint32_t>{call.ram, r[16].uw[0] + 0x18};
            const uint32_t toBits = *Ptr<uint32_t>{call.ram, r[16].uw[0] + 0x1c};
            call.ctx->fu[0] = fromBits, call.ctx->fu[1] = toBits;
            const float from = ps2::value(fromBits), to = ps2::value(toBits), now = ps2::value(call.ctx->fu[20]);
            auto test = [&](bool c) { call.leaveCondition(c); return c; };
            if (!test(ps2::lessEqual(from, to)) && !test(ps2::lessEqual(from, now)) && test(ps2::lessEqual(to, now)))
                goto no; // a window past midnight, now in its gap
            if (test(ps2::less(from, to)))
            {
                if (!test(ps2::lessEqual(from, now)))
                    goto no;
                if (test(ps2::lessEqual(to, now)))
                    goto no;
            }
        }
        r[3].ud[0] = word(r[16].uw[0] + 0x20);
        if (r[3].ud[0] != 0)
        {
            if (on())
            {
                r[3].ud[0] = word(r[3].uw[0] + 0x110);
                for (;;)
                {
                    if (r[3].ud[0] == 0)
                        goto yes;
                    if (call.checkpoint(32, 0x166cc8))
                        return;
                frame:
                    if (!on())
                        goto no;
                    r[3].ud[0] = word(r[3].uw[0] + 0x110);
                }
            }
        no:
            r[2] = {};
            goto done;
        }
    yes:
        r[2].ud[0] = 1;
    done:
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x30, saves);
    }
    DC_RESUMES(0x166bb0, 0x166bf4, 0x166cc8);

    // InitEditEffect(CFrame *, EDIT_EFFECT_INFO *): it calls CFrame::SearchFrame.
    DC_ROUTINE(0x166970, "InitEditEffect__FP6CFrameP16EDIT_EFFECT_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1669a4: goto L1669a4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[17].ud[0] == 0)
        {
            DC_FIELD(EditEffectInfo, frame, call.ram, r[16].uw[0]) = 0;
        }
        else
        {
            if (call.callGuest(8, 0x128700, 0x1669a4)) // CFrame::SearchFrame
                return;
        L1669a4:
            DC_FIELD(EditEffectInfo, frame, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(EditEffectInfo, frame, call.ram, r[16].uw[0]));
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(EditEffectInfo, frame, call.ram, r[16].uw[0]) = r[17].uw[0];
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x166970, 0x1669a4);

    // InitEditEffect(CFrame *, EPARTS_FUNC_DATA *, EDIT_EFFECT_INFO *): it calls strcpy, ConvertTime, InitEditEffect.
    DC_ROUTINE(0x1669d0, "InitEditEffect__FP6CFrameP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x166af8: goto L166af8;
        case 0x166b10: goto L166b10;
        case 0x166b1c: goto L166b1c;
        case 0x166b2c: goto L166b2c;
        case 0x166b3c: goto L166b3c;
        case 0x166b90: goto L166b90;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[5].uw[0]));
        r[2].ud[0] = 0x15;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xf;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0xe;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0xc;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0xd;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 3;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        goto L166ac8;
                                    }
                                    r[2].ud[0] = 1;
                                    DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
                                    goto L166ad4;
                                }
                            }
                            r[2].ud[0] = 3;
                            DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
                            goto L166ad4;
                        }
                        r[2].ud[0] = 2;
                        DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L166ad4;
                    }
                    DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L166ad4;
                }
                r[2].ud[0] = 5;
                DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L166ad4;
            }
            r[2].ud[0] = 6;
            DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 7;
            DC_FIELD(EditEffectInfo, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
            goto L166ad4;
        L166ac8:
            r[2] = {};
            goto L166b94;
        }
    L166ad4:
        r[2].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
        DC_FIELD(EditEffectInfo, mapFlag, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = DC_FIELD(EditPartFunction, frameName, call.ram, r[17].uw[0]);
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = sx(r[17].uw[0] + 0x30);
            r[4] = r[16];
            if (call.callGuest(8, 0x105568, 0x166af8)) // strcpy
                return;
        L166af8:
        }
        else
        {
            r[4] = r[16];
            r[5].ud[0] = sx(r[18].uw[0] + 0x118);
            if (call.callGuest(8, 0x105568, 0x166b10)) // strcpy
                return;
        }
    L166b10:
        f[12] = DC_FIELD(EditPartFunction, hourFrom, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x1740f0, 0x166b1c)) // ConvertTime
            return;
    L166b1c:
        DC_FIELD(EditEffectInfo, hourFrom, call.ram, r[16].uw[0]) = f[0];
        f[12] = DC_FIELD(EditPartFunction, hourTo, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x1740f0, 0x166b2c)) // ConvertTime
            return;
    L166b2c:
        DC_FIELD(EditEffectInfo, hourTo, call.ram, r[16].uw[0]) = f[0];
        r[4] = {};
        goto L166b6c;
    L166b3c:
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        f[0] = word(call, r[3].uw[0] + 0x40);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[2].uw[0] + 0x30) = f[0];
        f[0] = word(call, r[3].uw[0] + 0x50);
        word(call, r[2].uw[0] + 0x40) = f[0];
        f[0] = word(call, r[3].uw[0] + 0x60);
        word(call, r[2].uw[0] + 0x50) = f[0];
        f[0] = word(call, r[3].uw[0] + 0x70);
        word(call, r[2].uw[0] + 0x60) = f[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L166b6c:
        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x166b3c))
                return;
            goto L166b3c;
        }
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(EditEffectInfo, posW, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[18];
        r[5] = r[16];
        if (call.callGuest(8, 0x166970, 0x166b90)) // InitEditEffect
            return;
    L166b90:
        r[2].ud[0] = 1;
    L166b94:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1669d0, 0x166af8, 0x166b10, 0x166b1c, 0x166b2c, 0x166b3c, 0x166b90);

    // EditEffectStep(): it calls CFireOmni::FireStep, CCandleEffect::Step, CTextureManager::GetTexture,
    // CCandleEffect::SetTexture, CFireOmni::SetTexture.
    DC_ROUTINE(0x166d10, "EditEffectStep__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x166d2c: goto L166d2c;
        case 0x166d3c: goto L166d3c;
        case 0x166d58: goto L166d58;
        case 0x166d6c: goto L166d6c;
        case 0x166d88: goto L166d88;
        case 0x166da8: goto L166da8;
        case 0x166dc0: goto L166dc0;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18ef0;
        if (call.callGuest(8, 0x1616f0, 0x166d2c)) // C::FireStep
            return;
    L166d2c:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18f30;
        if (call.callGuest(8, 0x163ae0, 0x166d3c)) // CCandleEffect::Step
            return;
    L166d3c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a150;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x166d58)) // CTextureManager::GetTexture
            return;
    L166d58:
        r[3].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18f30;
        r[5] = r[2];
        if (call.callGuest(8, 0x163a90, 0x166d6c)) // CCandleEffect::SetTexture
            return;
    L166d6c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a158;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x166d88)) // CTextureManager::GetTexture
            return;
    L166d88:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a168;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x166da8)) // CTextureManager::GetTexture
            return;
    L166da8:
        r[3].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18ef0;
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x161aa0, 0x166dc0)) // C::SetTexture
            return;
    L166dc0:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x166d10, 0x166d2c, 0x166d3c, 0x166d58, 0x166d6c, 0x166d88, 0x166da8, 0x166dc0);

    // EditEffectStep2(): it calls CFireOmni::FireCreate.
    DC_ROUTINE(0x166de0, "EditEffectStep2__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x166df8: goto L166df8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18ef0;
        if (call.callGuest(8, 0x1617c0, 0x166df8)) // CFireOmni::FireCreate
            return;
    L166df8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x166de0, 0x166df8);

    // EdMenuLoop(ClsMes *): it calls ClsMes::Step, CGamePad::Down, ClsMes::State, ClsMes::InitMesWinTbl,
    // ClsMes::GoNextPage.
    DC_ROUTINE(0x173f00, "EdMenuLoop__FP6ClsMes", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x173f2c: goto L173f2c;
        case 0x173f40: goto L173f40;
        case 0x173f54: goto L173f54;
        case 0x173fc4: goto L173fc4;
        case 0x173ff4: goto L173ff4;
        case 0x174020: goto L174020;
        case 0x174074: goto L174074;
        case 0x1740b0: goto L1740b0;
        case 0x1740c8: goto L1740c8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            if (call.callGuest(8, 0x14dd90, 0x173f2c)) // ClsMes::Step
                return;
        L173f2c:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x60;
            if (call.callGuest(8, 0x12b870, 0x173f40)) // CGamePad::Down
                return;
        L173f40:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x14e080, 0x173f54)) // ClsMes::State
                    return;
            L173f54:
                r[3].ud[0] = 3;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
                    DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = f[0];
                    r[2].ud[0] = sx(0xffffffff);
                    DC_FIELD(ClsMes, mesId, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, fadeIn, call.ram, r[16].uw[0]) = 0;
                    r[2].ud[0] = 0x46;
                    DC_FIELD(ClsMes, cols, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 0xa;
                    DC_FIELD(ClsMes, rows, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, lineCount, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, textWidthPx, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, textHeightPx, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = 0;
                    r[2].ud[0] = 1;
                    DC_FIELD(ClsMes, fadeIn, call.ram, r[16].uw[0]) = r[2].uw[0];
                    f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
                    DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = f[0];
                    DC_FIELD(ClsMes, pageEnd, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, pageStart, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, pageLast, call.ram, r[16].uw[0]) = 0;
                    r[4] = r[16];
                    if (call.callGuest(8, 0x14f590, 0x173fc4)) // ClsMes::InitMesWinTbl
                        return;
                L173fc4:
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
                    DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, waitFrames, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, pageFrames, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[16].uw[0]) = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    DC_FIELD(ClsMes, mesId, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 0x80;
                    DC_FIELD(ClsMes, alpha, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[4] = {};
                    goto L174008;
                L173ff4:
                    r[3].ud[0] = sx(0xffffffff);
                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    word(call, r[2].uw[0] + 0x16e0) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L174008:
                    r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x173ff4))
                            return;
                        goto L173ff4;
                    }
                    r[3] = {};
                    goto L174030;
                L174020:
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    word(call, r[2].uw[0] + 0x1708) = 0;
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L174030:
                    r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x174020))
                            return;
                        goto L174020;
                    }
                    DC_FIELD(ClsMes, number, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, numberSigned, call.ram, r[16].uw[0]) = 0;
                    r[2].ud[0] = 1;
                    DC_FIELD(ClsMes, numberZero, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, numberNarrow, call.ram, r[16].uw[0]) = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    DC_FIELD(ClsMes, extraW, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, extraH, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, cursorLine, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, cursorY, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, cursorOnly, call.ram, r[16].uw[0]) = 0;
                    r[4] = {};
                    goto L17408c;
                L174074:
                    r[3].ud[0] = sx(0xffffffff);
                    r[2].ud[0] = sx(r[4].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    word(call, r[2].uw[0] + 0x1750) = r[3].uw[0];
                    word(call, r[2].uw[0] + 0x1754) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L17408c:
                    r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x174074))
                            return;
                        goto L174074;
                    }
                    r[2].ud[0] = 1;
                    goto L1740d8;
                }
                r[4] = r[16];
                if (call.callGuest(8, 0x14e080, 0x1740b0)) // ClsMes::State
                    return;
            L1740b0:
                r[3].ud[0] = 5;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[4] = r[16];
                    if (call.callGuest(8, 0x14e170, 0x1740c8)) // ClsMes::GoNextPage
                        return;
                L1740c8:
                    goto L1740d4;
                }
                DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = 0;
            }
        L1740d4:
            r[2] = {};
        }
    L1740d8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x173f00, 0x173f2c, 0x173f40, 0x173f54, 0x173fc4, 0x173ff4, 0x174020, 0x174074, 0x1740b0, 0x1740c8);
}
