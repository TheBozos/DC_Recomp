// A model file's load (LoadMDSFile: an MDS file's frames made, each with its visual, CreateVisual). What they keep in
// globals (the visuals' running size, the file's frame count, a loaded flag and its first-call byte) left guest RAM
// for the native world (world.h: mds...); these two are its only readers and writers. The frames, the visuals and the
// allocator stay in guest memory.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x1262b0, "LoadMDSFile__FPUiP14CDataAlloc2<1>iPPcPPc", int, LoadMDSFile2, (Pointer<MdsHeader> file, int alloc, int attr, int shadowed, int lit))
    {
        Frame<0x100> frame;
        World &w = world();
        int n, i, i2, frameCount, n1_Alloc, game_construct_new_array2, i3, i4, i5, n2;
        int n3, parent, model, i6, i7, n5, i8, n6;
        uint64_t frameCount2;
        Pointer<MdsFrameEntry> mdsFrameEntry;
        Pointer<CFrame> frame2, frame3;
        Pointer<MdtHeader> mdtHeader;
        uint32_t n4;
        n = attr;
        *Pointer<uint32_t>(frame + 0xac) = shadowed;
        *Pointer<uint32_t>(frame + 0xa8) = lit;
        if (!file)
            return 0;
        i = file.address & 15;
        if (int(file.address) < 0 && i)
            i -= 16;
        if (i)
            at_104698(0x298d90);
        at_1145a0(0);
        if (!w.mdsStarted)
        {
            w.mdsLoaded = 0;
            w.mdsStarted = 1;
        }
        i2 = file.address + 16;
        w.mdsVisualSize = 0;
        w.mdsFrameCount = file->frameCount;
        frameCount = file->frameCount;
        n1_Alloc = CDataAlloc2_1_Alloc(alloc, uint32_t(((((frameCount << 2) + frameCount) << 3) - frameCount) << 4) >> 4);
        // new[] of count * 0x270 + 16 (the count first), in doublewords as the original computes it.
        frameCount2 = uint64_t(file->frameCount);
        game_construct_new_array2 = game_construct_new_array(operator_new_array((((int(frameCount2) << 2) + int(frameCount2) << 3) - int(frameCount2) << 4) + 16, n1_Alloc), kFrameCtor, 0, kFrameSize, frameCount2);
        i3 = 0;
        for (;;)
        {
            if (uint32_t(i3) >= file->frameCount)
            {
                w.mdsLoaded = 1;
                return game_construct_new_array2;
            }
            loopTurned();
            mdsFrameEntry = Pointer<MdsFrameEntry>(i2);
            i2 += 112;
            if (memcmp(mdsFrameEntry.address + 8, 0x298da8, 5))
            {
                frame2 = Pointer<CFrame>(game_construct_new_array2 + (((((i3 << 2) + i3) << 3) - i3) << 4));
                callAt<void>(Pointer<CFrameVtbl>(frame2->vtable)->initialize, int(frame2.address));
                CFrame_SetScale2(frame2, 1.0f, 1.0f, 1.0f);
                CFrame_SetRotation(frame2, 0.0f, 0.0f, 0.0f);
                CFrame_SetPosition2(frame2, 0.0f, 0.0f, 0.0f);
                for (i4 = 0; turn(i4 < 4); i4++)
                {
                    for (i5 = 0; turn(i5 < 4); i5++)
                    {
                        n2 = i4 << 2;
                        n3 = i5 << 4;
                        *Pointer<uint32_t>(n2 + (n3 + (frame + 0)) + 176) = Pointer<MdsFrameEntry>(n2 + n3 + mdsFrameEntry.address)->matrix[0];
                    }
                }
                at_105568(frame2.address + 280);
                CFrame_SetTransMatrix(frame2, frame + 0xb0);
                SetFrameAttr(frame2, 0);
                parent = mdsFrameEntry->parent;
                if (parent < 0)
                    CFrame_SetParent(frame2, 0);
                else
                    CFrame_SetParent(frame2, game_construct_new_array2 + (((((parent << 2) + parent) << 3) - parent) << 4));
                model = mdsFrameEntry->model;
                if (model)
                {
                    mdtHeader = Pointer<MdtHeader>(file.address + model);
                    CreateBBox(frame2.address + 16, mdtHeader.address + mdtHeader->vertexOffset, mdtHeader->vertexCount);
                    *Pointer<uint32_t>(frame + 0xf8) = frame2.address + 32;
                    *Pointer<uint32_t>(frame + 0xfc) = frame2.address + 16;
                    for (i6 = 0; turn(i6 < 8); i6++)
                    {
                        frame3 = Pointer<CFrame>((i6 << 4) + frame2.address);
                        frame3->boxCorners[0].w = Float(1.0f).bits;
                        for (n4 = 0; n4 < 3; n4++)
                            *Pointer<uint32_t>(frame3.address + 48 + n4 * 4) = *Pointer<uint32_t>(*Pointer<uint32_t>(((uint64_t(i6) & (1 << n4)) << 2) + (frame + 0) + 248) + n4 * 4);
                    }
                    *Pointer<uint32_t>(frame + 0xa4) = n;
                    i7 = *Pointer<uint32_t>(frame + 0xac);
                    if (i7)
                    {
                        for (;;)
                        {
                            n5 = *Pointer<uint32_t>(i7);
                            if (!n5)
                                goto L1;
                            loopTurned();
                            if (FrameNameComp(frame2.address + 280, n5))
                                break;
                            i7 += 4;
                        }
                        n = n | 2 | 4;
                    }
                L1:
                    i8 = *Pointer<uint32_t>(frame + 0xa8);
                    if (i8)
                    {
                        for (;;)
                        {
                            n6 = *Pointer<uint32_t>(i8);
                            if (!n6)
                                goto L2;
                            loopTurned();
                            if (FrameNameComp(frame2.address + 280, n6))
                                break;
                            i8 += 4;
                        }
                        n = n | 2;
                    }
                L2:
                    CFrameVu1_SetVisual(frame2, CreateVisual(file.address + mdsFrameEntry->model, alloc, n));
                    n = *Pointer<uint32_t>(frame + 0xa4);
                }
            }
            i3++;
        }
    }

    // CVisualVu1 *CreateVisual(unsigned *model, CDataAlloc2<1> *alloc, int attr): the visual made in the allocator
    // (attr 8: a CVisualMDTVu1, 0x30 bytes, its vtable 0x2A1180 when also 2; else 2: a CVisualMDTVu1 as constructed;
    // else a CVisualVu1, 0x20 bytes), initialized (its virtual + 8), its packets built from the model (attr 8: the
    // shadow's, 0x136530, and the model arranged for it; else 0x135AA0), their size (+ 0x1C) reserved and added to
    // the running total; with attr 2 the model copied into the allocator (and handed to its virtual + 0xC), attr 0x10
    // its flag (+ 0x24), attr 4 (without 0x10) a second packet set (+ 0x28, + 0x2C). 0 for no model.
    DC_FUNCTION(0x126770, "CreateVisual__FPUiP14CDataAlloc2<1>i", int, CreateVisual, (int model, Pointer<CDataAlloc2> alloc, int attr))
    {
        if (!model)
            return 0;
        int n = attr & 2;
        Pointer<CVisualVu1> operator_new2;
        if (n)
        {
            if (attr & 8)
            {
                operator_new2 = Pointer<CVisualVu1>(operator_new(48, CDataAlloc2_1_Alloc(alloc, 3)));
                if (operator_new2)
                {
                    CVisualMDTVu1_construct(operator_new2);
                    operator_new2->vtable = 0x2a1180;
                }
            }
            else
            {
                int operator_new3 = operator_new(48, CDataAlloc2_1_Alloc(alloc, 3));
                if (operator_new3)
                    operator_new3 = CVisualMDTVu1_construct(operator_new3);
                operator_new2 = Pointer<CVisualVu1>(operator_new3);
            }
        }
        else if (attr & 8)
        {
            operator_new2 = Pointer<CVisualVu1>(operator_new(48, CDataAlloc2_1_Alloc(alloc, 3)));
            if (operator_new2)
            {
                CVisualMDTVu1_construct(operator_new2);
                operator_new2->vtable = 0x2a1180;
            }
        }
        else
        {
            int operator_new4 = operator_new(32, CDataAlloc2_1_Alloc(alloc, 2));
            if (operator_new4)
                operator_new4 = CVisualVu1_construct(operator_new4);
            operator_new2 = Pointer<CVisualVu1>(operator_new4);
        }
        callAt<void>(*Pointer<uint32_t>(operator_new2->vtable + 8), int(operator_new2.address));
        CDataAlloc2_1_Align64(alloc);
        int n2 = attr & 8;
        if (n2)
        {
            CVisualShadow_CreateVUdataShadow(operator_new2, alloc->base + (alloc->used << 4), model);
            Pointer<CVisualMDTVu1>(operator_new2.address)->vuData0 = operator_new2->vuData;
            Pointer<CVisualMDTVu1>(operator_new2.address)->vuData1 = operator_new2->vuData;
            ArrangeShadowMDT(model);
        }
        else
            CVisualVu1_CreateVUdataFromMDT(operator_new2, alloc->base + (alloc->used << 4), model, 0, 0);
        CDataAlloc2_1_Alloc(alloc, operator_new2->vuDataSize);
        world().mdsVisualSize += int(operator_new2->vuDataSize);
        CDataAlloc2_1_Align64(alloc);
        if (n)
        {
            CDataAlloc2_1_Align64(alloc);
            // The model copied (its size + 8, in 16-byte units + 1, reserved).
            int n1_Alloc = CDataAlloc2_1_Alloc(alloc, (*Pointer<uint32_t>(model + 8) >> 4) + 1);
            at_1033b0(n1_Alloc, model, *Pointer<uint32_t>(model + 8));
            if (n)
                callAt<void>(Pointer<CVisualVu1Vtbl>(operator_new2->vtable)->setMDTDataAddress, int(operator_new2.address), n1_Alloc);
            int n3 = attr & 16;
            if (n3)
                Pointer<CVisualMDTVu1>(operator_new2.address)->allocEachDraw = 1;
            if (attr & 4 && !n3)
            {
                CDataAlloc2_1_Align64(alloc);
                Pointer<CVisualMDTVu1>(operator_new2.address)->vuData0 = operator_new2->vuData;
                int n4 = alloc->base + (alloc->used << 4);
                int n5 = operator_new2.address;
                if (n2)
                    CVisualShadow_CreateVUdataShadow(n5, n4, model);
                else
                    CVisualVu1_CreateVUdataFromMDT(n5, n4, model, 0, 0);
                CDataAlloc2_1_Alloc(alloc, operator_new2->vuDataSize);
                Pointer<CVisualMDTVu1>(operator_new2.address)->vuData1 = operator_new2->vuData;
            }
            else
            {
                Pointer<CVisualMDTVu1>(operator_new2.address)->vuData0 = operator_new2->vuData;
                Pointer<CVisualMDTVu1>(operator_new2.address)->vuData1 = operator_new2->vuData;
            }
        }
        CDataAlloc2_1_Align64(alloc);
        return operator_new2.address;
    }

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
    DC_FUNCTION(0x126eb0, "LoadMDSFileLOD__FPP9CFrameVu1PPUiP14CDataAlloc2<1>i", void, LoadMDSFileLOD, (int a0, int a1, int a2, int a3))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int n = i << 2;
            int n2 = *Pointer<uint32_t>(a1 + n);
            if (!n2)
                *Pointer<uint32_t>(a0 + n) = 0;
            else
                *Pointer<uint32_t>(a0 + n) = LoadMDSFile2(n2, a2, a3, 0, 0);
            i++;
        }
    }

    // LoadCollisionFile(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nwa,
    // __construct_new_array, strcpy, CFrame::SetTransMatrix, CFrame::SetParent, CreateCollisionMDT,
    // CFrame::SetCollision and others.
    DC_FUNCTION(0x126f70, "LoadCollisionFile__FPUiP14CDataAlloc2<1>", int, LoadCollisionFile2, (Pointer<MdsHeader> a0, int a1))
    {
        Frame<0xd0> frame;
        int i = a0.address + 16;
        int frameCount = a0->frameCount;
        if (!frameCount)
            return 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(a1, uint32_t(((((frameCount << 2) + frameCount) << 3) - frameCount) << 4) >> 4);
        uint64_t frameCount2 = uint64_t(a0->frameCount);
        int game_construct_new_array2 = game_construct_new_array(operator_new_array((((int(frameCount2) << 2) + int(frameCount2) << 3) - int(frameCount2) << 4) + 16, n1_Alloc), 0x12a260, 0, 624, frameCount2);
        int i2 = 0;
        int i4;
        int n;
        int n2;
        Pointer<CFrame> frame3;
        for (;;)
        {
            if (uint32_t(i2) >= a0->frameCount)
                return game_construct_new_array2;
            loopTurned();
            Pointer<MdsFrameEntry> mdsFrameEntry(i);
            i += 112;
            Pointer<CFrame> frame2(game_construct_new_array2 + (((((i2 << 2) + i2) << 3) - i2) << 4));
            callAt<void>(Pointer<CFrameVtbl>(frame2->vtable)->initialize, int(frame2.address));
            for (int i3 = 0; turn(i3 < 4); i3++)
            {
                for (i4 = 0; turn(i4 < 4); i4++)
                {
                    n = i3 << 2;
                    n2 = i4 << 4;
                    *Pointer<uint32_t>(n + (n2 + (frame + 0)) + 128) = Pointer<MdsFrameEntry>(n + n2 + mdsFrameEntry.address)->matrix[0];
                }
            }
            at_105568(frame2.address + 280);
            CFrame_SetTransMatrix(frame2, frame + 0x80);
            int parent = mdsFrameEntry->parent;
            if (parent < 0)
                CFrame_SetParent(frame2, 0);
            else
                CFrame_SetParent(frame2, game_construct_new_array2 + (((((parent << 2) + parent) << 3) - parent) << 4));
            int model = mdsFrameEntry->model;
            if (model)
            {
                Pointer<MdtHeader> mdtHeader(a0.address + model);
                CFrame_SetCollision(frame2, CreateCollisionMDT(mdtHeader, a1));
                CreateBBox(frame2.address + 16, mdtHeader.address + mdtHeader->vertexOffset, mdtHeader->vertexCount);
                Member(LoadCollisionFileFrame, corners[0], frame + 0xc8) = frame2.address + 32;
                Member(LoadCollisionFileFrame, corners[1], frame + 0xcc) = frame2.address + 16;
                for (int i5 = 0; turn(i5 < 8); i5++)
                {
                    frame3 = Pointer<CFrame>((i5 << 4) + frame2.address);
                    frame3->boxCorners[0].w = Float(1.0f).bits;
                    frame3->boxCorners[0].x = Pointer<FVector>(Pointer<LoadCollisionFileFrame>(frame + 0)->corners[i5 & 1])->x;
                    frame3->boxCorners[0].y = Pointer<FVector>(Pointer<LoadCollisionFileFrame>(frame + 0)->corners[i5 & 2])->y;
                    frame3->boxCorners[0].z = Pointer<FVector>(Pointer<LoadCollisionFileFrame>(frame + 0)->corners[i5 & 4])->z;
                }
            }
            i2++;
        }
    }
}
