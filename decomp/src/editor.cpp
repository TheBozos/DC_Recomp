// The town editor's frame image (EdSaveFrameImage*): the picture of the town the editor keeps (a CTexture at
// 0x1D19AA0) and its flag "waiting to be saved", which left guest RAM for the native world (world.h: saveFrameImage).
// Every routine that reads or writes the flag is here, each one resumable at its labels (DC_RESUMES), so no original
// code runs on after a stop inside them and reads the flag's old guest word.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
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
        if (r[3].ud[0] == 0)
            goto yes;
        if (!on())
            goto no;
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
    no:
        r[2] = {};
        goto done;
    yes:
        r[2].ud[0] = 1;
    done:
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x30, saves);
    }
    DC_RESUMES(0x166bb0, 0x166bf4, 0x166cc8);
}
