// The background file reads: up to 32 requests (ReadBGRequest at 0x1CBB0C0, 0x9C bytes each: + 0x00 in use,
// + 0x04 the read under way, + 0x08 done, + 0x0C the name, + 0x8C the destination, + 0x90 the size, + 0x94 the first
// sector, + 0x98 the sector count), served one at a time, once a frame. The frame noted and a frame count left guest
// RAM for the native world (world.h: readBg...).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kRequests = 0x1cbb0c0, kRequestSize = 0x9c;
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // void InitReadBG(): every request free; no frame served yet. a1 the request, v1 its address (i * 39 * 4).
    DC_FUNCTION(0x13ea50, "InitReadBG__Fv", void, InitReadBG, ())
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                w.readBgFrame = -1;
                w.readBgFrames = 0;
                return;
            }
            loopTurned();
            Pointer<ReadBGRequest>(i * kRequestSize + kRequests)->busy = 0;
            i++;
        }
    }

    // void ReadBG(): once a vsync (MGGetVSyncCount): the first request in use and not done (s0) either started
    // (sceCdRead(first sector, sectors, destination, mode at sp + 0x2C: 0, 1, 0), the read's id kept) or, under way,
    // polled (sceCdSync(1); finished: sceCdGetError, an error printed and the read restarted, else done). a0 the index.
    DC_FUNCTION(0x13ece0, "ReadBG__Fv", void, ReadBG, ())
    {
        Frame<0x30> frame;
        World &w = world();
        int mGGetVSyncCount = MGGetVSyncCount();
        if (w.readBgFrame == mGGetVSyncCount)
            return;
        w.readBgFrame = mGGetVSyncCount;
        w.readBgFrames++;
        *Pointer<uint8_t>(frame + 0x2c) = 0;
        *Pointer<uint8_t>(frame + 0x2d) = 1;
        *Pointer<uint8_t>(frame + 0x2e) = 0;
        Pointer<ReadBGRequest> readBGRequest(kRequests);
        int i = 0;
        while (turn(i < 32))
        {
            if (readBGRequest->busy && !readBGRequest->done)
                break;
            i++;
            readBGRequest = Pointer<ReadBGRequest>(readBGRequest.address + kRequestSize);
        }
        if (i == 32)
            return;
        if (!readBGRequest->readId)
        {
            w.readBgFrames = 0;
            readBGRequest->readId = sceCdRead(readBGRequest->firstSector, readBGRequest->sectorCount, readBGRequest->data, frame + 0x2c);
            return;
        }
        if (at_10ad98(1))
            return;
        if (!sceCdGetError())
        {
            readBGRequest->done = 1;
            return;
        }
        printf(int(0x2990b8), int(readBGRequest.address + 12));
        readBGRequest->readId = 0;
    }

    // GetReadBGFile(int): a leaf (no calls).
    DC_FUNCTION(0x13ec60, "GetReadBGFile__Fi", int, GetReadBGFile, (int a0))
    {
        if (a0 < 0 || a0 >= 32)
            return 0;
        Pointer<ReadBGRequest> readBGRequest(a0 * 156 + 0x1cbb0c0);
        if (!readBGRequest->busy)
            return 0;
        return readBGRequest.address;
    }

    // StartReadBG(): it calls InitReadBG.
    DC_FUNCTION(0x13ecc0, "StartReadBG__Fv", void, StartReadBG, ())
    {
        InitReadBG();
    }
}
