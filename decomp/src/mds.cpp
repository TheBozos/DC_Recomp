// A model file's load (LoadMDSFile: an MDS file's frames made, each with its visual, CreateVisual). What they keep in
// globals (the visuals' running size, the file's frame count, a loaded flag and its first-call byte) left guest RAM
// for the native world (world.h: mds...); these two are its only readers and writers. The frames, the visuals and the
// allocator stay in guest memory.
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
        constexpr uint32_t kPrintf = 0x104698, kFlushCache = 0x1145a0, kReserve = 0x1278a0, kNewArray = 0x127b90,
                           kNew = 0x127b80, kConstructArray = 0x122400, kFrameCtor = 0x12a260, kMemcmp = 0x103318,
                           kSetScale = 0x127f50, kRotate = 0x128dc0, kSetPosition = 0x127e80, kStrcpy = 0x105568,
                           kSetTransMatrix = 0x128560, kSetFrameAttr = 0x125ef0, kSetParent = 0x128080,
                           kCreateBBox = 0x1274e0, kFrameNameComp = 0x1286e0, kCreateVisual = 0x126770,
                           kSetVisual = 0x12a210, kMdtCtor = 0x134fb0, kVisualCtor = 0x134f00, kAlign64 = 0x127980,
                           kShadowMdt = 0x136530, kArrangeShadow = 0x126b30, kMdt = 0x135aa0, kMemcpy = 0x1033b0;
        constexpr uint32_t kFrameSize = 0x270;
        constexpr std::initializer_list<Call::Save> kLoadSaves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
            {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr std::initializer_list<Call::Save> kVisualSaves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
            {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        // n * 0x270 into v0, as the original multiplies (shifts, adds, a subtraction), each step a word.
        void frames(const Call &call, int n)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(r[n].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[n].uw[0]);
            r[2].ud[0] = sx((r[2].uw[0] << 3) - r[n].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
        }
    }

    // CFrameVu1 *LoadMDSFile(unsigned *file, CDataAlloc2<1> *alloc, int attr, char **shadowed, char **lit): the file
    // (16-byte aligned, else a warning) after a cache flush; its frames (file + 8, 0x70 bytes each from file + 0x10)
    // made as CFrameVu1s (0x270 bytes, new[] from the allocator), each whose name is not "dummy" (0x298DA8) set up:
    // its virtual (+ 0x250, + 0x10), scale 1, no rotation, at 0, its matrix (sp + 0xB0, the entry's 4x4 at + 0x30), its
    // name, parent (+ 0x2C: -1 none), and when it has a model (+ 0x28) its box's eight corners and its visual
    // (CreateVisual, its attributes | 2 | 4 when named in `shadowed`, | 2 in `lit`). The array, or 0 for no file.
    DC_ROUTINE(0x1262b0, "LoadMDSFile__FPUiP14CDataAlloc2<1>iPPcPPc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        const auto sp = [&] { return call.sp(); };
        switch (call.from)
        {
        case 0x126338: goto warned;
        case 0x126344: goto flushed;
        case 0x126398: goto reserved;
        case 0x1263c8: goto allocated;
        case 0x1263e8: goto constructed;
        case 0x1263f8: goto frame;
        case 0x126418: goto compared;
        case 0x12644c: goto virtualDone;
        case 0x12646c: goto scaled;
        case 0x126488: goto rotated;
        case 0x1264a4: goto placed;
        case 0x1264b0: goto row;
        case 0x1264bc: goto cell;
        case 0x12650c: goto named;
        case 0x12651c: goto matrixSet;
        case 0x12652c: goto attrSet;
        case 0x126548: goto parented;
        case 0x126574: goto parented;
        case 0x12659c: goto boxed;
        case 0x1265b8: goto corner;
        case 0x126648: goto shadowName;
        case 0x126654: goto shadowCompared;
        case 0x126694: goto litName;
        case 0x1266a0: goto litCompared;
        case 0x1266dc: goto visualMade;
        case 0x1266f8: goto visualSet;
        case 0x126710: goto visualSet;
        default: break;
        }
        call.open(0x100, kLoadSaves);
        r[21] = r[4], r[30] = r[5], r[20] = r[6];
        word(call, sp() + 0xac) = r[7].uw[0];
        word(call, sp() + 0xa8) = r[8].uw[0];
        if (r[21].ud[0] == 0)
        {
            r[2] = r[0];
            goto out;
        }
        r[2].ud[0] = r[21].ud[0] & 0xf;
        if (sd(r[21].ud[0]) < 0 && r[2].ud[0] != 0)
            r[2].ud[0] = sx(r[2].uw[0] - 0x10);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x298d90);
            r[5] = r[21];
            if (call.callGuest(8, kPrintf, 0x126338))
                return;
        }
    warned:
        r[4] = r[0];
        if (call.callGuest(8, kFlushCache, 0x126344))
            return;
    flushed:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.mdsStarted)));
        if (r[2].ud[0] == 0)
        {
            w.mdsLoaded = 0;
            r[2].ud[0] = 1;
            w.mdsStarted = 1;
        }
        r[17] = r[21];
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        w.mdsVisualSize = 0;
        r[2].ud[0] = sx(DC_MEMBER(MdsHeader, frameCount, call.ram, r[17].uw[0] + 8));
        w.mdsFrameCount = static_cast<int32_t>(r[2].uw[0]);
        r[3].ud[0] = sx(DC_MEMBER(MdsHeader, frameCount, call.ram, r[17].uw[0] + 8));
        frames(call, 3);
        r[5].ud[0] = sx(r[2].uw[0] >> 4);
        r[4] = r[30];
        if (call.callGuest(8, kReserve, 0x126398))
            return;
    reserved:
        // new[] of count * 0x270 + 16 (the count first), in doublewords as the original computes it.
        r[16].ud[0] = DC_MEMBER(MdsHeader, frameCount, call.ram, r[17].uw[0] + 8);
        r[3].ud[0] = (((((r[16].ud[0] << 2) + r[16].ud[0]) << 3) - r[16].ud[0]) << 4) + 0x10;
        r[4].ud[0] = sx(r[3].uw[0]);
        r[5] = r[2];
        if (call.callGuest(8, kNewArray, 0x1263c8))
            return;
    allocated:
        r[4] = r[2];
        r[2].ud[0] = 0x130000;
        r[5].ud[0] = sx(kFrameCtor);
        r[6] = r[0];
        r[7].ud[0] = kFrameSize;
        r[8] = r[16];
        if (call.callGuest(8, kConstructArray, 0x1263e8))
            return;
    constructed:
        r[23] = r[2];
        r[16] = r[0];
        for (;;)
        {
            r[2].ud[0] = r[16].ud[0] < sx(DC_MEMBER(MdsHeader, frameCount, call.ram, r[17].uw[0] + 8)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1263f8))
                return;
        frame:
            r[18] = r[21];
            r[21].ud[0] = sx(r[21].uw[0] + 0x70);
            r[4].ud[0] = sx(r[18].uw[0] + 8);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x298da8);
            r[6].ud[0] = 5;
            if (call.callGuest(8, kMemcmp, 0x126418))
                return;
        compared:
            if (r[2].ud[0] != 0)
            {
                frames(call, 16);
                r[19].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                r[4] = r[19];
                r[25].ud[0] = sx(DC_MEMBER(CFrameVtbl, initialize, call.ram, DC_FIELD(CFrame, vtable, call.ram, r[19].uw[0]) + 0x10));
                if (call.callGuest(8, r[25].uw[0], 0x12644c))
                    return;
            virtualDone:
                r[2].ud[0] = 0x3f800000;
                f[13] = 0x3f800000, f[14] = f[13], f[12] = f[13];
                r[4] = r[19];
                if (call.callGuest(8, kSetScale, 0x12646c))
                    return;
            scaled:
                f[13] = 0, f[12] = f[13], f[14] = f[13];
                r[4] = r[19];
                if (call.callGuest(8, kRotate, 0x126488))
                    return;
            rotated:
                f[12] = 0, f[13] = f[12], f[14] = f[12];
                r[4] = r[19];
                if (call.callGuest(8, kSetPosition, 0x1264a4))
                    return;
            placed:
                // The entry's matrix (+ 0x30, 4x4) to sp + 0xB0.
                r[3] = r[0];
                for (;;)
                {
                    r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1264b0))
                        return;
                row:
                    r[4] = r[0];
                    for (;;)
                    {
                        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1264bc))
                            return;
                    cell:
                        r[5].ud[0] = sx(r[3].uw[0] << 2);
                        r[6].ud[0] = sx(r[4].uw[0] << 4);
                        f[0] = DC_ELEMENT(MdsFrameEntry, matrix, call.ram, (r[5].uw[0] + (r[6].uw[0] + r[18].uw[0])) + 0x30);
                        r[2].ud[0] = sx(r[6].uw[0] + sp());
                        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        word(call, r[2].uw[0] + 0xb0) = f[0];
                        r[4].ud[0] = sx(r[4].uw[0] + 1);
                    }
                    r[3].ud[0] = sx(r[3].uw[0] + 1);
                }
                r[4].ud[0] = sx(r[19].uw[0] + 0x118);
                r[5].ud[0] = sx(r[18].uw[0] + 8);
                if (call.callGuest(8, kStrcpy, 0x12650c))
                    return;
            named:
                r[4] = r[19];
                r[5].ud[0] = sx(sp() + 0xb0);
                if (call.callGuest(8, kSetTransMatrix, 0x12651c))
                    return;
            matrixSet:
                r[4] = r[19];
                r[5] = r[0];
                if (call.callGuest(8, kSetFrameAttr, 0x12652c))
                    return;
            attrSet:
                r[3].ud[0] = sx(DC_MEMBER(MdsFrameEntry, parent, call.ram, r[18].uw[0] + 0x2c));
                if (sd(r[3].ud[0]) < 0)
                {
                    r[4] = r[19];
                    r[5] = r[0];
                    if (call.callGuest(8, kSetParent, 0x126548))
                        return;
                }
                else
                {
                    frames(call, 3);
                    r[5].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                    r[4] = r[19];
                    if (call.callGuest(8, kSetParent, 0x126574))
                        return;
                }
            parented:
                r[2].ud[0] = sx(DC_MEMBER(MdsFrameEntry, model, call.ram, r[18].uw[0] + 0x28));
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(MdtHeader, vertexOffset, call.ram, r[3].uw[0] + 0x10));
                    r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[6].ud[0] = sx(DC_MEMBER(MdtHeader, vertexCount, call.ram, r[3].uw[0] + 0xc));
                    r[4].ud[0] = sx(r[19].uw[0] + 0x10);
                    if (call.callGuest(8, kCreateBBox, 0x12659c))
                        return;
                boxed:
                    // The box's eight corners (+ 0x30 + i * 16: each axis from the min, + 0x10, or the max, + 0x20; w 1).
                    word(call, sp() + 0xf8) = r[19].uw[0] + 0x20;
                    r[2].ud[0] = sx(r[19].uw[0] + 0x10);
                    word(call, sp() + 0xfc) = r[2].uw[0];
                    r[3] = r[0];
                    for (;;)
                    {
                        r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1265b8))
                            return;
                    corner:
                        r[4].ud[0] = 0x3f800000;
                        r[2].ud[0] = sx((r[3].uw[0] << 4) + r[19].uw[0]);
                        DC_MEMBER(CFrame, boxCorners[0].w, call.ram, r[2].uw[0] + 0x3c) = r[4].uw[0];
                        for (uint32_t axis = 0; axis < 3; ++axis)
                        {
                            r[4].ud[0] = r[3].ud[0] & (1ull << axis);
                            r[4].ud[0] = 0 < r[4].ud[0] ? 1 : 0;
                            r[4].ud[0] = sx((r[4].uw[0] << 2) + sp());
                            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0xf8));
                            f[0] = word(call, r[4].uw[0] + axis * 4);
                            word(call, r[2].uw[0] + 0x30 + axis * 4) = f[0];
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 1);
                    }
                    word(call, sp() + 0xa4) = r[20].uw[0];
                    r[22].ud[0] = sx(word(call, sp() + 0xac));
                    r[2] = r[22];
                    if (r[2].ud[0] != 0)
                    {
                        for (;;)
                        {
                            r[5].ud[0] = sx(word(call, r[22].uw[0]));
                            if (r[5].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x126648))
                                return;
                        shadowName:
                            r[4].ud[0] = sx(r[19].uw[0] + 0x118);
                            if (call.callGuest(8, kFrameNameComp, 0x126654))
                                return;
                        shadowCompared:
                            if (r[2].ud[0] != 0)
                            {
                                r[20].ud[0] |= 2;
                                r[20].ud[0] |= 4;
                                break;
                            }
                            r[22].ud[0] = sx(r[22].uw[0] + 4);
                        }
                    }
                    r[22].ud[0] = sx(word(call, sp() + 0xa8));
                    r[2] = r[22];
                    if (r[2].ud[0] != 0)
                    {
                        for (;;)
                        {
                            r[5].ud[0] = sx(word(call, r[22].uw[0]));
                            if (r[5].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x126694))
                                return;
                        litName:
                            r[4].ud[0] = sx(r[19].uw[0] + 0x118);
                            if (call.callGuest(8, kFrameNameComp, 0x1266a0))
                                return;
                        litCompared:
                            if (r[2].ud[0] != 0)
                            {
                                r[20].ud[0] |= 2;
                                break;
                            }
                            r[22].ud[0] = sx(r[22].uw[0] + 4);
                        }
                    }
                    r[2].ud[0] = sx(DC_MEMBER(MdsFrameEntry, model, call.ram, r[18].uw[0] + 0x28));
                    r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[5] = r[30], r[6] = r[20];
                    if (call.callGuest(8, kCreateVisual, 0x1266dc))
                        return;
                visualMade:
                    r[3].ud[0] = r[20].ud[0] & 2;
                    r[4] = r[19], r[5] = r[2];
                    if (call.callGuest(8, kSetVisual, r[3].ud[0] != 0 ? 0x1266f8 : 0x126710))
                        return;
                visualSet:
                    r[20].ud[0] = sx(word(call, sp() + 0xa4));
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        }
        r[2].ud[0] = 1;
        w.mdsLoaded = 1;
        r[2] = r[23];
    out:
        call.close(0x100, kLoadSaves);
    }
    DC_RESUMES(0x1262b0, 0x126338, 0x126344, 0x126398, 0x1263c8, 0x1263e8, 0x1263f8, 0x126418, 0x12644c, 0x12646c,
        0x126488, 0x1264a4, 0x1264b0, 0x1264bc, 0x12650c, 0x12651c, 0x12652c, 0x126548, 0x126574, 0x12659c, 0x1265b8,
        0x126648, 0x126654, 0x126694, 0x1266a0, 0x1266dc, 0x1266f8, 0x126710);

    // CVisualVu1 *CreateVisual(unsigned *model, CDataAlloc2<1> *alloc, int attr): the visual made in the allocator
    // (attr 8: a CVisualMDTVu1, 0x30 bytes, its vtable 0x2A1180 when also 2; else 2: a CVisualMDTVu1 as constructed;
    // else a CVisualVu1, 0x20 bytes), initialized (its virtual + 8), its packets built from the model (attr 8: the
    // shadow's, 0x136530, and the model arranged for it; else 0x135AA0), their size (+ 0x1C) reserved and added to
    // the running total; with attr 2 the model copied into the allocator (and handed to its virtual + 0xC), attr 0x10
    // its flag (+ 0x24), attr 4 (without 0x10) a second packet set (+ 0x28, + 0x2C). 0 for no model.
    DC_ROUTINE(0x126770, "CreateVisual__FPUiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        // The packets' source: the allocator's (+ 0) at its count (+ 8) * 16, in a1; a0 the visual, a2 the model.
        const auto source = [&] {
            r[3].ud[0] = sx(DC_FIELD(CDataAlloc2, used, call.ram, r[21].uw[0]) << 4);
            r[2].ud[0] = sx(DC_FIELD(CDataAlloc2, base, call.ram, r[21].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[16], r[6] = r[22];
        };
        switch (call.from)
        {
        case 0x1267e0: goto reservedA;
        case 0x1267f0: goto newA;
        case 0x126808: goto constructedA;
        case 0x12682c: goto reservedB;
        case 0x12683c: goto newB;
        case 0x126850: goto constructedB;
        case 0x126878: goto reservedC;
        case 0x126888: goto newC;
        case 0x1268a0: goto constructedC;
        case 0x1268c4: goto reservedD;
        case 0x1268d4: goto newD;
        case 0x1268e8: goto constructedD;
        case 0x126900: goto initialized;
        case 0x12690c: goto aligned;
        case 0x126938: goto shadowBuilt;
        case 0x126954: goto built;
        case 0x126984: goto built;
        case 0x126994: goto sized;
        case 0x1269b0: goto aligned2;
        case 0x1269c4: goto aligned3;
        case 0x1269e0: goto copyReserved;
        case 0x1269f8: goto copied;
        case 0x126a18: goto handed;
        case 0x126a4c: goto aligned4;
        case 0x126a7c: goto secondBuilt;
        case 0x126ab4: goto secondBuilt;
        case 0x126ac4: goto secondSized;
        case 0x126af0: goto done;
        default: break;
        }
        call.open(0x90, kVisualSaves);
        r[22] = r[4], r[21] = r[5], r[20] = r[6];
        if (r[22].ud[0] == 0)
        {
            r[2] = r[0];
            goto out;
        }
        r[17].ud[0] = r[20].ud[0] & 2;
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = r[20].ud[0] & 8;
            if (r[2].ud[0] != 0)
            {
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, kReserve, 0x1267e0))
                    return;
            reservedA:
                r[4].ud[0] = 0x30;
                r[5] = r[2];
                if (call.callGuest(8, kNew, 0x1267f0))
                    return;
            newA:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    r[4] = r[16];
                    if (call.callGuest(8, kMdtCtor, 0x126808))
                        return;
                constructedA:
                    r[2].ud[0] = 0x2a0000;
                    r[2].ud[0] = sx(0x2a1180);
                    DC_FIELD(CVisualVu1, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
                }
                goto made;
            }
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, kReserve, 0x12682c))
                return;
        reservedB:
            r[4].ud[0] = 0x30;
            r[5] = r[2];
            if (call.callGuest(8, kNew, 0x12683c))
                return;
        newB:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                if (call.callGuest(8, kMdtCtor, 0x126850))
                    return;
            }
        constructedB:
            r[16] = r[2];
        }
        else
        {
            r[2].ud[0] = r[20].ud[0] & 8;
            if (r[2].ud[0] != 0)
            {
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, kReserve, 0x126878))
                    return;
            reservedC:
                r[4].ud[0] = 0x30;
                r[5] = r[2];
                if (call.callGuest(8, kNew, 0x126888))
                    return;
            newC:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    r[4] = r[16];
                    if (call.callGuest(8, kMdtCtor, 0x1268a0))
                        return;
                constructedC:
                    r[2].ud[0] = 0x2a0000;
                    r[2].ud[0] = sx(0x2a1180);
                    DC_FIELD(CVisualVu1, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
                }
                goto made;
            }
            r[4] = r[21];
            r[5].ud[0] = 2;
            if (call.callGuest(8, kReserve, 0x1268c4))
                return;
        reservedD:
            r[4].ud[0] = 0x20;
            r[5] = r[2];
            if (call.callGuest(8, kNew, 0x1268d4))
                return;
        newD:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                if (call.callGuest(8, kVisualCtor, 0x1268e8))
                    return;
            }
        constructedD:
            r[16] = r[2];

        }
    made:
        r[4] = r[16];
        r[25].ud[0] = sx(word(call, DC_FIELD(CVisualVu1, vtable, call.ram, r[16].uw[0]) + 8));
        if (call.callGuest(8, r[25].uw[0], 0x126900))
            return;
    initialized:
        r[4] = r[21];
        if (call.callGuest(8, kAlign64, 0x12690c))
            return;
    aligned:
        r[19].ud[0] = r[20].ud[0] & 8;
        if (r[19].ud[0] != 0)
        {
            source();
            if (call.callGuest(8, kShadowMdt, 0x126938))
                return;
        shadowBuilt:
            DC_FIELD(CVisualMDTVu1, vuData0, call.ram, r[16].uw[0]) = DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]));
            DC_FIELD(CVisualMDTVu1, vuData1, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4] = r[22];
            if (call.callGuest(8, kArrangeShadow, 0x126954))
                return;
        }
        else
        {
            source();
            r[7] = r[0], r[8] = r[0];
            if (call.callGuest(8, kMdt, 0x126984))
                return;
        }
    built:
        r[5].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[16].uw[0]));
        r[4] = r[21];
        if (call.callGuest(8, kReserve, 0x126994))
            return;
    sized:
        r[3].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(static_cast<uint32_t>(w.mdsVisualSize) + r[3].uw[0]);
        w.mdsVisualSize = static_cast<int32_t>(r[2].uw[0]);
        r[4] = r[21];
        if (call.callGuest(8, kAlign64, 0x1269b0))
            return;
    aligned2:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[21];
            if (call.callGuest(8, kAlign64, 0x1269c4))
                return;
        aligned3:
            // The model copied (its size + 8, in 16-byte units + 1, reserved).
            r[18].ud[0] = sx(r[22].uw[0] + 8);
            r[2].ud[0] = sx(word(call, r[22].uw[0] + 8) >> 4);
            r[5].ud[0] = sx(r[2].uw[0] + 1);
            r[4] = r[21];
            if (call.callGuest(8, kReserve, 0x1269e0))
                return;
        copyReserved:
            r[23] = r[2];
            r[4] = r[23], r[5] = r[22];
            r[6].ud[0] = sx(word(call, r[18].uw[0]));
            if (call.callGuest(8, kMemcpy, 0x1269f8))
                return;
        copied:
            if (r[17].ud[0] != 0)
            {
                r[4] = r[16], r[5] = r[23];
                r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, setMDTDataAddress, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[16].uw[0]) + 0xc));
                if (call.callGuest(8, r[25].uw[0], 0x126a18))
                    return;
            }
        handed:
            r[3].ud[0] = r[20].ud[0] & 0x10;
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                DC_FIELD(CVisualMDTVu1, allocEachDraw, call.ram, r[16].uw[0]) = 1;
            }
            r[2].ud[0] = r[20].ud[0] & 4;
            if (r[2].ud[0] == 0 || r[3].ud[0] != 0)
            {
                DC_FIELD(CVisualMDTVu1, vuData0, call.ram, r[16].uw[0]) = DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]));
                DC_FIELD(CVisualMDTVu1, vuData1, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto last;
            }
            r[4] = r[21];
            if (call.callGuest(8, kAlign64, 0x126a4c))
                return;
        aligned4:
            r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]));
            DC_FIELD(CVisualMDTVu1, vuData0, call.ram, r[16].uw[0]) = r[2].uw[0];
            source();
            if (r[19].ud[0] != 0)
            {
                if (call.callGuest(8, kShadowMdt, 0x126a7c))
                    return;
            }
            else
            {
                r[7] = r[0], r[8] = r[0];
                if (call.callGuest(8, kMdt, 0x126ab4))
                    return;
            }
        secondBuilt:
            r[5].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[16].uw[0]));
            r[4] = r[21];
            if (call.callGuest(8, kReserve, 0x126ac4))
                return;
        secondSized:
            r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]));
            DC_FIELD(CVisualMDTVu1, vuData1, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
    last:
        r[4] = r[21];
        if (call.callGuest(8, kAlign64, 0x126af0))
            return;
    done:
        r[2] = r[16];
    out:
        call.close(0x90, kVisualSaves);
    }
    DC_RESUMES(0x126770, 0x1267e0, 0x1267f0, 0x126808, 0x12682c, 0x12683c, 0x126850, 0x126878, 0x126888, 0x1268a0,
        0x1268c4, 0x1268d4, 0x1268e8, 0x126900, 0x12690c, 0x126938, 0x126954, 0x126984, 0x126994, 0x1269b0, 0x1269c4,
        0x1269e0, 0x1269f8, 0x126a18, 0x126a4c, 0x126a7c, 0x126ab4, 0x126ac4, 0x126af0);

    // ArrangeShadowMDT(unsigned int *): it calls sceVu0SubVector, sceVu0OuterProduct, sceVu0Normalize,
    // sceVu0CopyVector, printf, DistVector.
    DC_ROUTINE(0x126b30, "ArrangeShadowMDT__FPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x126bb8: goto L126bb8;
        case 0x126bdc: goto L126bdc;
        case 0x126bf0: goto L126bf0;
        case 0x126c0c: goto L126c0c;
        case 0x126c28: goto L126c28;
        case 0x126c44: goto L126c44;
        case 0x126d2c: goto L126d2c;
        case 0x126b94: goto L126b94;
        case 0x126b80: goto L126b80;
        case 0x126e18: goto L126e18;
        case 0x126da8: goto L126da8;
        case 0x126d7c: goto L126d7c;
        default: break;
        }
        call.open(0x70c0, saves);
        r[5].ud[0] = sx(r[4].uw[0] + DC_FIELD(MdtHeader, polygonOffset, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(MdtHeader, vertexOffset, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[23].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[20].ud[0] = sx(r[5].uw[0] + 0x10);
        r[16] = {};
        r[18] = {};
        goto L126d64;
        for (;;)
        {
        L126b80:
            r[22].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[20].ud[0] = sx(r[20].uw[0] + 0xc);
            r[19] = {};
            goto L126d3c;
            for (;;)
            {
            L126b94:
                r[5].ud[0] = sx(r[17].uw[0] + (word(call, r[20].uw[0] + 0xc) << 4));
                r[2].ud[0] = sx(word(call, r[20].uw[0]) << 4);
                r[6].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x7090);
                if (call.callGuest(8, 0x1217b8, 0x126bb8)) // sceVu0SubVector
                    return;
            L126bb8:
                r[5].ud[0] = sx(r[17].uw[0] + (word(call, r[20].uw[0] + 0x18) << 4));
                r[2].ud[0] = sx(word(call, r[20].uw[0]) << 4);
                r[6].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x70a0);
                if (call.callGuest(8, 0x1217b8, 0x126bdc)) // sceVu0SubVector
                    return;
            L126bdc:
                r[4].ud[0] = sx(call.sp() + 0x70b0);
                r[5].ud[0] = sx(call.sp() + 0x7090);
                r[6].ud[0] = sx(call.sp() + 0x70a0);
                if (call.callGuest(8, 0x121600, 0x126bf0)) // sceVu0OuterProduct
                    return;
            L126bf0:
                r[2].ud[0] = sx((r[16].uw[0] << 4) + call.sp());
                r[21].ud[0] = sx(r[2].uw[0] + 0x3090);
                r[4] = r[21];
                r[5].ud[0] = sx(call.sp() + 0x70b0);
                if (call.callGuest(8, 0x121648, 0x126c0c)) // sceVu0Normalize
                    return;
            L126c0c:
                r[2].ud[0] = sx(((r[16].uw[0] + 0x1) << 4) + call.sp());
                r[4].ud[0] = sx(r[2].uw[0] + 0x3090);
                r[5] = r[21];
                if (call.callGuest(8, 0x121830, 0x126c28)) // sceVu0CopyVector
                    return;
            L126c28:
                r[2].ud[0] = sx(((r[16].uw[0] + 0x2) << 4) + call.sp());
                r[4].ud[0] = sx(r[2].uw[0] + 0x3090);
                r[5] = r[21];
                if (call.callGuest(8, 0x121830, 0x126c44)) // sceVu0CopyVector
                    return;
            L126c44:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
                r[6].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 2);
                DC_MEMBER(ShadowEdge, from, call.ram, (r[6].uw[0] + call.sp()) + 0x90) = static_cast<uint16_t>(r[4].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0xc)));
                r[3].ud[0] = sx(call.sp() + 0x92);
                DC_MEMBER(ShadowEdge, to, call.ram, r[3].uw[0] + r[6].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x94);
                DC_MEMBER(ShadowEdge, matched, call.ram, r[4].uw[0] + r[6].uw[0]) = static_cast<uint16_t>(0);
                r[5].ud[0] = sx(call.sp() + 0x98);
                DC_MEMBER(ShadowEdge, flagAddr, call.ram, r[5].uw[0] + r[6].uw[0]) = r[20].uw[0] + 0x8;
                word(call, r[20].uw[0] + 0x8) = 0;
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0xc)));
                r[7].ud[0] = sx(r[16].uw[0] + 0x1);
                r[9].ud[0] = sx(((r[7].uw[0] << 1) + r[7].uw[0]) << 2);
                DC_MEMBER(ShadowEdge, from, call.ram, (r[9].uw[0] + call.sp()) + 0x90) = static_cast<uint16_t>(r[8].uw[0]);
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x18)));
                DC_MEMBER(ShadowEdge, to, call.ram, r[3].uw[0] + r[9].uw[0]) = static_cast<uint16_t>(r[7].uw[0]);
                DC_MEMBER(ShadowEdge, matched, call.ram, r[4].uw[0] + r[9].uw[0]) = static_cast<uint16_t>(0);
                DC_MEMBER(ShadowEdge, flagAddr, call.ram, r[5].uw[0] + r[9].uw[0]) = r[20].uw[0] + 0x14;
                word(call, r[20].uw[0] + 0x14) = 0;
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x18)));
                r[7].ud[0] = sx(r[16].uw[0] + 0x2);
                r[7].ud[0] = sx(((r[7].uw[0] << 1) + r[7].uw[0]) << 2);
                DC_MEMBER(ShadowEdge, from, call.ram, (r[7].uw[0] + call.sp()) + 0x90) = static_cast<uint16_t>(r[8].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
                DC_MEMBER(ShadowEdge, to, call.ram, r[3].uw[0] + r[7].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
                DC_MEMBER(ShadowEdge, matched, call.ram, r[4].uw[0] + r[7].uw[0]) = static_cast<uint16_t>(0);
                r[4].ud[0] = sx(r[20].uw[0] + 0x20);
                r[3].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
                DC_MEMBER(ShadowEdge, flagAddr, call.ram, r[3].uw[0]) = r[4].uw[0];
                word(call, r[20].uw[0] + 0x20) = 0;
                r[16].ud[0] = sx(r[16].uw[0] + 0x3);
                r[1].ud[0] = sd(r[16].ud[0]) < 1021 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x298db0;
                    if (call.callGuest(8, 0x104698, 0x126d2c)) // printf
                        return;
                L126d2c:
                    if (call.checkpoint(32, 0x126d2c))
                        return;
                    goto L126d2c;
                }
                r[20].ud[0] = sx(r[20].uw[0] + 0x24);
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L126d3c:
                r[3].ud[0] = 3;
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[3].uw[0]);
                if (r[3].ud[0] == 0)
                {
                    call.ctx->pc = 0x126d4c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[3].ud[0] = sd(r[19].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x126b94))
                    return;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L126d64:
            r[3].ud[0] = sd(r[18].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x126b80))
                return;
        }
        r[17] = {};
        goto L126e70;
        for (;;)
        {
        L126d7c:
            r[20].ud[0] = sx(((r[17].uw[0] << 1) + r[17].uw[0]) << 2);
            r[23].ud[0] = sx(call.sp() + 0x94);
            r[22].ud[0] = sx(r[23].uw[0] + r[20].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShadowEdge, matched, call.ram, r[22].uw[0])));
            if (r[3].ud[0] == 0)
            {
                r[18].ud[0] = sx(r[17].uw[0] + 0x1);
                goto L126e60;
                for (;;)
                {
                L126da8:
                    r[19].ud[0] = sx(((r[18].uw[0] << 1) + r[18].uw[0]) << 2);
                    r[21].ud[0] = sx(r[23].uw[0] + r[19].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShadowEdge, matched, call.ram, r[21].uw[0])));
                    if (r[3].ud[0] == 0)
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShadowEdge, from, call.ram, (r[20].uw[0] + call.sp()) + 0x90)));
                        r[5].ud[0] = sx(call.sp() + 0x92);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShadowEdge, to, call.ram, r[5].uw[0] + r[19].uw[0])));
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShadowEdge, to, call.ram, r[5].uw[0] + r[20].uw[0])));
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShadowEdge, from, call.ram, (r[19].uw[0] + call.sp()) + 0x90)));
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                r[3].ud[0] = sx((r[17].uw[0] << 4) + call.sp());
                                r[2].ud[0] = sx((r[18].uw[0] << 4) + call.sp());
                                r[4].ud[0] = sx(r[3].uw[0] + 0x3090);
                                r[5].ud[0] = sx(r[2].uw[0] + 0x3090);
                                if (call.callGuest(8, 0x123590, 0x126e18)) // DistVector
                                    return;
                            L126e18:
                                f[1] = gpWord(call, -0x7f6c);
                                {
                                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L126e5c;
                                }
                                r[4].ud[0] = 1;
                                DC_MEMBER(ShadowEdge, matched, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x98);
                                word(call, DC_MEMBER(ShadowEdge, flagAddr, call.ram, r[5].uw[0] + r[20].uw[0])) = r[4].uw[0];
                                DC_MEMBER(ShadowEdge, matched, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                                r[3].ud[0] = sx(DC_MEMBER(ShadowEdge, flagAddr, call.ram, r[5].uw[0] + r[19].uw[0]));
                                word(call, r[3].uw[0]) = r[4].uw[0];
                                goto L126e6c;
                            }
                        }
                    }
                L126e5c:
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L126e60:
                    r[3].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x126da8))
                        return;
                }
            }
        L126e6c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L126e70:
            r[3].ud[0] = sd(r[17].ud[0]) < sd(sx(r[16].uw[0] - 0x1)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x126d7c))
                return;
        }
    out:
        call.close(0x70c0, saves);
    }
    DC_RESUMES(0x126b30, 0x126bb8, 0x126bdc, 0x126bf0, 0x126c0c, 0x126c28, 0x126c44, 0x126d2c, 0x126b94, 0x126b80,
               0x126e18, 0x126da8, 0x126d7c);

    // LoadMDSFileLOD(CFrameVu1 **, unsigned int **, CDataAlloc2<1> *, int): it calls LoadMDSFile.
    DC_ROUTINE(0x126eb0, "LoadMDSFileLOD__FPP9CFrameVu1PPUiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x126f28: goto L126f28;
        case 0x126eec: goto L126eec;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = {};
        goto L126f34;
        for (;;)
        {
        L126eec:
            r[21].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[19].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                word(call, r[3].uw[0]) = 0;
            }
            else
            {
                r[5] = r[18];
                r[6] = r[17];
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x126f28)) // LoadMDSFile
                    return;
            L126f28:
                r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                word(call, r[3].uw[0]) = r[2].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L126f34:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x126eec))
                return;
        }
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x126eb0, 0x126f28, 0x126eec);

    // LoadCollisionFile(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nwa,
    // __construct_new_array, strcpy, CFrame::SetTransMatrix, CFrame::SetParent, CreateCollisionMDT,
    // CFrame::SetCollision and others.
    DC_ROUTINE(0x126f70, "LoadCollisionFile__FPUiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x126fe0: goto L126fe0;
        case 0x127010: goto L127010;
        case 0x127030: goto L127030;
        case 0x127074: goto L127074;
        case 0x12708c: goto L12708c;
        case 0x127080: goto L127080;
        case 0x1270dc: goto L1270dc;
        case 0x1270ec: goto L1270ec;
        case 0x127108: goto L127108;
        case 0x127134: goto L127134;
        case 0x127154: goto L127154;
        case 0x127164: goto L127164;
        case 0x12717c: goto L12717c;
        case 0x127198: goto L127198;
        case 0x127040: goto L127040;
        default: break;
        }
        call.open(0xd0, saves);
        r[17] = r[5];
        r[19] = r[4];
        r[20] = r[4];
        r[19].ud[0] = sx(r[19].uw[0] + 0x10);
        r[3].ud[0] = sx(DC_MEMBER(MdsHeader, frameCount, call.ram, r[4].uw[0] + 0x8));
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) - r[3].uw[0]) << 4);
            r[5].ud[0] = sx(r[2].uw[0] >> 4);
            r[4] = r[17];
            if (call.callGuest(8, 0x1278a0, 0x126fe0)) // CDataAlloc2_1_::Alloc
                return;
        L126fe0:
            r[16].ud[0] = DC_MEMBER(MdsHeader, frameCount, call.ram, r[20].uw[0] + 0x8);
            r[3].ud[0] = (((((r[16].ud[0] << 2) + r[16].ud[0]) << 3) - r[16].ud[0]) << 4) + 0x10;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32);
            r[5] = r[2];
            if (call.callGuest(8, 0x127b90, 0x127010)) // __nwa
                return;
        L127010:
            r[4] = r[2];
            r[2].ud[0] = 0x130000;
            r[5].ud[0] = 0x12a260;
            r[6] = {};
            r[7].ud[0] = 0x270;
            r[8] = r[16];
            if (call.callGuest(8, 0x122400, 0x127030)) // __construct_new_array
                return;
        L127030:
            r[16] = r[2];
            r[18] = {};
            goto L127210;
            for (;;)
            {
            L127040:
                r[21] = r[19];
                r[19].ud[0] = sx(r[19].uw[0] + 0x70);
                r[2].ud[0] = sx(((((r[18].uw[0] << 2) + r[18].uw[0]) << 3) - r[18].uw[0]) << 4);
                r[22].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[4] = r[22];
                r[25].ud[0] = sx(DC_MEMBER(CFrameVtbl, initialize, call.ram, DC_MEMBER(CFrame, vtable, call.ram, r[22].uw[0] + 0x250) + 0x10));
                if (call.callGuest(8, r[25].uw[0], 0x127074))
                    return;
            L127074:
                r[3] = {};
                goto L1270c0;
                for (;;)
                {
                L127080:
                    r[4] = {};
                    goto L1270b0;
                    for (;;)
                    {
                    L12708c:
                        r[5].ud[0] = sx(r[3].uw[0] << 2);
                        r[6].ud[0] = sx(r[4].uw[0] << 4);
                        f[0] = DC_ELEMENT(MdsFrameEntry, matrix, call.ram, (r[5].uw[0] + (r[6].uw[0] + r[21].uw[0])) + 0x30);
                        r[2].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] + call.sp()));
                        word(call, r[2].uw[0] + 0x80) = f[0];
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1270b0:
                        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x12708c))
                            return;
                    }
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L1270c0:
                    r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x127080))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + 0x118);
                r[5].ud[0] = sx(r[21].uw[0] + 0x8);
                if (call.callGuest(8, 0x105568, 0x1270dc)) // strcpy
                    return;
            L1270dc:
                r[4] = r[22];
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x128560, 0x1270ec)) // CFrame::SetTransMatrix
                    return;
            L1270ec:
                r[3].ud[0] = sx(DC_MEMBER(MdsFrameEntry, parent, call.ram, r[21].uw[0] + 0x2c));
                if (sd(r[3].ud[0]) < 0)
                {
                    r[4] = r[22];
                    r[5] = {};
                    if (call.callGuest(8, 0x128080, 0x127108)) // CFrame::SetParent
                        return;
                L127108:
                }
                else
                {
                    r[2].ud[0] = sx(((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) - r[3].uw[0]) << 4);
                    r[5].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    r[4] = r[22];
                    if (call.callGuest(8, 0x128080, 0x127134)) // CFrame::SetParent
                        return;
                }
            L127134:
                r[2].ud[0] = sx(DC_MEMBER(MdsFrameEntry, model, call.ram, r[21].uw[0] + 0x28));
                if (r[2].ud[0] != 0)
                {
                    r[21].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[4] = r[21];
                    r[5] = r[17];
                    if (call.callGuest(8, 0x127250, 0x127154)) // CreateCollisionMDT
                        return;
                L127154:
                    r[4] = r[22];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x12a190, 0x127164)) // CFrame::SetCollision
                        return;
                L127164:
                    r[2].ud[0] = sx(DC_MEMBER(MdtHeader, vertexOffset, call.ram, r[21].uw[0] + 0x10));
                    r[5].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[6].ud[0] = sx(DC_MEMBER(MdtHeader, vertexCount, call.ram, r[21].uw[0] + 0xc));
                    r[4].ud[0] = sx(r[22].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1274e0, 0x12717c)) // CreateBBox
                        return;
                L12717c:
                    DC_MEMBER(LoadCollisionFileFrame, corners[0], call.ram, call.sp() + 0xc8) = r[22].uw[0] + 0x20;
                    r[2].ud[0] = sx(r[22].uw[0] + 0x10);
                    DC_MEMBER(LoadCollisionFileFrame, corners[1], call.ram, call.sp() + 0xcc) = r[2].uw[0];
                    r[2] = {};
                    goto L127200;
                    for (;;)
                    {
                    L127198:
                        r[4].ud[0] = sx((r[2].uw[0] << 4) + r[22].uw[0]);
                        DC_MEMBER(CFrame, boxCorners[0].w, call.ram, r[4].uw[0] + 0x3c) = 0x3f800000;
                        r[3].ud[0] = 0 < (r[2].ud[0] & 0x1) ? 1 : 0;
                        DC_MEMBER(CFrame, boxCorners[0].x, call.ram, r[4].uw[0] + 0x30) = DC_FIELD(FVector, x, call.ram, DC_ELEMENT(LoadCollisionFileFrame, corners, call.ram, ((r[3].uw[0] << 2) + call.sp()) + 0xc8));
                        r[3].ud[0] = 0 < (r[2].ud[0] & 0x2) ? 1 : 0;
                        DC_MEMBER(CFrame, boxCorners[0].y, call.ram, r[4].uw[0] + 0x34) = DC_MEMBER(FVector, y, call.ram, DC_ELEMENT(LoadCollisionFileFrame, corners, call.ram, ((r[3].uw[0] << 2) + call.sp()) + 0xc8) + 0x4);
                        r[3].ud[0] = 0 < (r[2].ud[0] & 0x4) ? 1 : 0;
                        r[3].ud[0] = sx(DC_ELEMENT(LoadCollisionFileFrame, corners, call.ram, ((r[3].uw[0] << 2) + call.sp()) + 0xc8));
                        f[0] = DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x8);
                        DC_MEMBER(CFrame, boxCorners[0].z, call.ram, r[4].uw[0] + 0x38) = f[0];
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    L127200:
                        r[3].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x127198))
                            return;
                    }
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L127210:
                r[2].ud[0] = r[18].ud[0] < sx(DC_MEMBER(MdsHeader, frameCount, call.ram, r[20].uw[0] + 0x8)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x127040))
                    return;
            }
            r[2] = r[16];
        }
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x126f70, 0x126fe0, 0x127010, 0x127030, 0x127074, 0x12708c, 0x127080, 0x1270dc, 0x1270ec, 0x127108,
               0x127134, 0x127154, 0x127164, 0x12717c, 0x127198, 0x127040);
}
