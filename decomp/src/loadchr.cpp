// The event script's character file loads (_LOAD_CHR_FILE, _LOAD_SYNC): the files named on the script's stack read
// in the background one after another into the buffer at gp - 0x746C's, each one's address in the table at
// 0x1D4A4D0 (16 slots, emptied first; each file's size rounded up to 64 bytes); _LOAD_SYNC waits for the reads and
// pushes the result. The "loading" flag between them left guest RAM for the native world (world.h: loadChrPending).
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
        constexpr uint32_t kFiles = 0x1d4a4d0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // int _LOAD_CHR_FILE(RS_STACKDATA *args, int count): see above; 1 (StartReadBG; each string argument's file name
    // (GetFileName into sp + 0x50) printed (0x29B0F0) and read (0x13EAB0, its size at sp + 0xDC)). s3 the
    // arguments, s2 their count, s1 the file, s0 where the next goes.
    DC_ROUTINE(0x18c350, "_LOAD_CHR_FILE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18c378: goto started;
        case 0x18c388: goto clear;
        case 0x18c3b8: goto file;
        case 0x18c3c8: goto string;
        case 0x18c3e0: goto named;
        case 0x18c3f4: goto printed;
        case 0x18c41c: goto read;
        default: break;
        }
        call.open(0xe0, saves);
        r[19] = r[4];
        r[18] = r[5];
        if (call.callGuest(8, 0x13ecc0, 0x18c378)) // StartReadBG
            return;
    started:
        r[16].ud[0] = sx(word(call, call.gpRelative(-0x746c)));
        r[17] = {};
        goto clearTest;
    clear:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(kFiles);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    clearTest:
        r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x18c388))
                return;
            goto clear;
        }
        r[17] = {};
        goto fileTest;
    file:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, 0x18a3d0, 0x18c3c8)) // GetStackString
            return;
    string:
        if (r[2].ud[0] == 0)
            goto next;
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5] = r[2];
        if (call.callGuest(8, 0x18b7b0, 0x18c3e0)) // GetFileName
            return;
    named:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29b0f0);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x104698, 0x18c3f4)) // printf
            return;
    printed:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(kFiles);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[16].uw[0];
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, 0x13eab0, 0x18c41c))
            return;
    read:
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
    next:
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    fileTest:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x18c3b8))
                return;
            goto file;
        }
        r[2].ud[0] = 1;
        world().loadChrPending = 1;
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x18c350, 0x18c378, 0x18c388, 0x18c3b8, 0x18c3c8, 0x18c3e0, 0x18c3f4, 0x18c41c);

    // int _LOAD_SYNC(RS_STACKDATA *args, int count): 0 without an argument; else the reads waited for (ReadBGSync),
    // the result set into the first (SetStack), the flag cleared, 1.
    DC_ROUTINE(0x18c470, "_LOAD_SYNC__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18c49c: goto synced;
        case 0x18c4ac: goto set;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
            goto out;
        }
        if (call.callGuest(8, 0x13ee30, 0x18c49c)) // ReadBGSync
            return;
    synced:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x18c4ac)) // SetStack
            return;
    set:
        world().loadChrPending = 0;
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18c470, 0x18c49c, 0x18c4ac);
}
