// The town editor's parts (Georama): CEditPartsInfo (each part's state, methods at 0x199f90..) and CEditGround's
// placed objects (0x1a1880..), and the sprite table.
#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kPartsInfo = 0x64, kPartsInfoSize = 0xe8; // CEditPartsInfo: EDITPARTS_INFO[24] at + 0x64
        constexpr int32_t kParts = 24;
        constexpr uint32_t kObjects = 0x30, kObjectSize = 0x2a0;     // CEditGround: 128 placed objects at + 0x30
        constexpr uint32_t kObjectCount = 128;
        constexpr uint32_t kSprites = 0x1d3dd20, kSpriteSize = 0x88; // 16 sprites
        constexpr int32_t kSpriteCount = 16;

        // EDITPARTS_INFO *CEditPartsInfo::GetPartsInfo(int i): nullptr (v0 cleared whole) out of range.
        uint32_t partsInfo(const Call &call, uint32_t self, int32_t i)
        {
            if (i < 0 || i >= kParts)
            {
                call.ctx->r[2] = {};
                return 0;
            }
            const uint32_t info = self + static_cast<uint32_t>(i) * kPartsInfoSize + kPartsInfo;
            call.ret(info);
            return info;
        }
    }

    DC_ROUTINE(0x199fd0, "GetPartsInfo__14CEditPartsInfoFi", leaf, v0)
    {
        partsInfo(call, call.arg(0), static_cast<int32_t>(call.arg(1)));
    }

    // int CheckPartsInfo(EDITPARTS_INFO *): whether the part is in use (+ 0x08) with a count above 0 (+ 0x18).
    DC_ROUTINE(0x199f90, "CheckPartsInfo__FP14EDITPARTS_INFO", leaf, v0)
    {
        const uint32_t info = call.arg(0);
        if (*Ptr<uint32_t>{call.ram, info + 0x8} == 0 || static_cast<int32_t>(*Ptr<uint32_t>{call.ram, info + 0x18}) <= 0)
            call.ctx->r[2] = {};
        else
            call.ret(1);
    }

    // int CEditPartsInfo::CheckComplete(int i): part i's six pieces all done: none with a state >= 0 (+ 0x24) and
    // + 0x2C zero. Its loop (label 0x19a050) has a checkpoint of 32 cycles a turn.
    DC_ROUTINE(0x19a020, "CheckComplete__14CEditPartsInfoFi", calls, v0)
    {
        call.open(0x10, {{31, 0}});
        if (call.callSite(8, 0x199fd0, 0x19a030))
            return;
        const uint32_t info = partsInfo(call, call.arg(0), static_cast<int32_t>(call.arg(1)));
        if (info == 0)
            call.ctx->r[2] = {};
        else
        {
            call.ctx->r[5] = {};
            bool done = true;
            for (uint32_t j = 0; j < 6; ++j)
            {
                call.leave(3, 1); // j < 6
                if (call.checkpoint(32, 0x19a050))
                    return;
                const uint32_t piece = j * 32 + info;
                call.leave(3, j * 32), call.leave(4, piece);
                const int32_t state = static_cast<int32_t>(*Ptr<uint32_t>{call.ram, piece + 0x24});
                call.leave(3, static_cast<uint32_t>(state));
                if (state >= 0)
                {
                    const uint32_t finished = *Ptr<uint32_t>{call.ram, piece + 0x2c};
                    call.leave(3, finished);
                    if (finished == 0)
                    {
                        call.ctx->r[2] = {};
                        done = false;
                        break;
                    }
                }
                call.leave(5, j + 1);
            }
            if (done)
                call.leave(3, 0), call.ret(1); // 6 < 6
        }
        call.close(0x10, {{31, 0}});
    }

    // CEditObject *CEditGround::GetPartsObject(int id): the placed object with that id (+ 0xF0) among those in use
    // (+ 0xE8 >= 0), nullptr (v0 cleared whole) if none. Its loop (label 0x1a1890) has a checkpoint of 32 cycles a
    // turn; v0 walks the objects, a0 counts them.
    DC_ROUTINE(0x1a1880, "GetPartsObject__11CEditGroundFi", leaf, v0)
    {
        const uint32_t self = call.arg(0);
        const uint64_t id = call.ctx->r[5].ud[0];
        call.leave(2, self + kObjects);
        call.ctx->r[4] = {};
        for (uint32_t i = 0;; ++i)
        {
            call.leave64(3, i < kObjectCount ? 1 : 0);
            if (i >= kObjectCount)
                break;
            if (call.checkpoint(32, 0x1a1890))
                return;
            const uint32_t object = self + kObjects + i * kObjectSize;
            const int32_t used = static_cast<int32_t>(*Ptr<uint32_t>{call.ram, object + 0xe8});
            call.leave(3, static_cast<uint32_t>(used));
            if (used >= 0)
            {
                call.leave(3, *Ptr<uint32_t>{call.ram, object + 0xf0});
                if (call.ctx->r[3].ud[0] == id)
                    return; // v0: the object
            }
            call.leave(4, i + 1), call.leave(2, object + kObjectSize);
        }
        call.ctx->r[2] = {};
    }

    // CSprite *GetSprite(int i): one of the 16 sprites, nullptr (v0 cleared whole) out of range.
    DC_ROUTINE(0x18a150, "GetSprite__Fi", leaf, v0)
    {
        const int32_t i = static_cast<int32_t>(call.arg(0));
        if (i < 0 || i >= kSpriteCount)
        {
            call.ctx->r[2] = {};
            return;
        }
        call.leave(3, static_cast<uint32_t>(i) * 17 * 8);
        call.ret(kSprites + static_cast<uint32_t>(i) * kSpriteSize);
    }
}
