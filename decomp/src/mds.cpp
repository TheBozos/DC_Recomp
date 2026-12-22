// A model file's load (LoadMDSFile: an MDS file's frames made, each with its visual, CreateVisual). What they keep in
// globals (the visuals' running size, the file's frame count, a loaded flag and its first-call byte) left guest RAM
// for the native world (world.h: mds...); these two are its only readers and writers. The frames, the visuals and the
// allocator stay in guest memory.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        Pointer<uint32_t> values(frame + 0xa4);
        Pointer<FMatrix> matrix(frame + 0xb0);
        Pointer<uint32_t> values2(frame + 0xf8);
        World &w = world();
        int n = attr;
        values[2] = shadowed;
        values[1] = lit;
        if (!file)
            return 0;
        int i = file.address & 15;
        if (int(file.address) < 0 && i)
            i -= 16;
        if (i)
            printf(0x298d90 /* "address error!! %d \n" */, file, attr, shadowed, lit);
        FlushCache();
        if (!w.mdsStarted)
        {
            w.mdsLoaded = 0;
            w.mdsStarted = 1;
        }
        int i2 = file.address + 16;
        w.mdsVisualSize = 0;
        w.mdsFrameCount = file->frameCount;
        int frameCount = file->frameCount;
        int n1_Alloc = CDataAlloc2_1_Alloc(alloc, uint32_t(frameCount * 624) >> 4);
        // new[] of count * 0x270 + 16 (the count first), in doublewords as the original computes it.
        uint64_t frameCount2 = uint64_t(file->frameCount);
        Pointer<CFrame> game_construct_new_array2(game_construct_new_array(operator_new_array(int(frameCount2) * 624 + 16, n1_Alloc), kFrameCtor, 0, kFrameSize, frameCount2));
        int i3 = 0;
        for (;;)
        {
            if (uint32_t(i3) >= file->frameCount)
            {
                w.mdsLoaded = 1;
                return game_construct_new_array2.address;
            }
            loopTurned();
            Pointer<MdsFrameEntry> mdsFrameEntry(i2);
            i2 += 112;
            if (memcmp(AddressOf(mdsFrameEntry, name[0]), 0x298da8 /* "func_" */, 5))
            {
                callAt<void>(Pointer<CFrame>(game_construct_new_array2.address + i3 * 624)->vtable->initialize, game_construct_new_array2.address + i3 * 624);
                CFrame_SetScale2(game_construct_new_array2.address + i3 * 624, 1.0f, 1.0f, 1.0f);
                CFrame_SetRotation(game_construct_new_array2.address + i3 * 624, 0.0f, 0.0f, 0.0f);
                CFrame_SetPosition2(game_construct_new_array2.address + i3 * 624, 0.0f, 0.0f, 0.0f);
                for (int i4 = 0; turn(i4 < 4); i4++)
                {
                    for (int i5 = 0; turn(i5 < 4); i5++)
                        *Pointer<uint32_t>(i4 * 4 + (i5 * 16 + (frame + 0)) + 176) = mdsFrameEntry->matrix[i5 * 4 + i4].bits;
                }
                strcpy(game_construct_new_array2.address + i3 * 624 + 280, AddressOf(mdsFrameEntry, name[0]));
                CFrame_SetTransMatrix(game_construct_new_array2.address + i3 * 624, matrix);
                SetFrameAttr(game_construct_new_array2.address + i3 * 624, 0);
                int parent = mdsFrameEntry->parent;
                if (parent < 0)
                    CFrame_SetParent(game_construct_new_array2.address + i3 * 624, 0);
                else
                    CFrame_SetParent(game_construct_new_array2.address + i3 * 624, game_construct_new_array2.address + parent * 624);
                int model = mdsFrameEntry->model;
                if (model)
                {
                    CreateBBox(game_construct_new_array2.address + i3 * 624 + 16, file.address + model + Pointer<MdtHeader>(file.address + model)->vertexOffset, Pointer<MdtHeader>(file.address + model)->vertexCount);
                    values2[0] = game_construct_new_array2.address + i3 * 624 + 32;
                    values2[1] = game_construct_new_array2.address + i3 * 624 + 16;
                    for (int i4 = 0; turn(i4 < 8); i4++)
                    {
                        game_construct_new_array2->boxCorners[i3 * 39 + i4].w = 1.0f;
                        for (uint32_t n2 = 0; n2 < 3; n2++)
                            *Pointer<uint32_t>(i4 * 16 + (game_construct_new_array2.address + i3 * 624) + 48 + n2 * 4) = *Pointer<uint32_t>(values2[(uint64_t(i4) & (1 << n2)) != 0] + n2 * 4);
                    }
                    values[0] = n;
                    int i4 = values[2];
                    if (i4)
                    {
                        for (;;)
                        {
                            int n2 = *Pointer<uint32_t>(i4);
                            if (!n2)
                                break;
                            loopTurned();
                            if (FrameNameComp(game_construct_new_array2.address + i3 * 624 + 280, n2))
                            {
                                n = n | 2 | 4;
                                break;
                            }
                            i4 += 4;
                        }
                    }
                    int i5 = values[1];
                    if (i5)
                    {
                        for (;;)
                        {
                            int n2 = *Pointer<uint32_t>(i5);
                            if (!n2)
                                break;
                            loopTurned();
                            if (FrameNameComp(game_construct_new_array2.address + i3 * 624 + 280, n2))
                            {
                                n = n | 2;
                                break;
                            }
                            i5 += 4;
                        }
                    }
                    CFrameVu1_SetVisual(game_construct_new_array2.address + i3 * 624, CreateVisual(file.address + mdsFrameEntry->model, alloc, n));
                    n = values[0];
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
                    operator_new2->vtable = CVisualShadowVtable.as<CVisualVu1Vtbl>();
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
                operator_new2->vtable = CVisualShadowVtable.as<CVisualVu1Vtbl>();
            }
        }
        else
        {
            int operator_new3 = operator_new(32, CDataAlloc2_1_Alloc(alloc, 2));
            if (operator_new3)
                operator_new3 = CVisualVu1_construct(operator_new3);
            operator_new2 = Pointer<CVisualVu1>(operator_new3);
        }
        callAt<void>(operator_new2->vtable->initialize, operator_new2);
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
            memcpy(n1_Alloc, model, *Pointer<uint32_t>(model + 8));
            if (n)
                callAt<void>(operator_new2->vtable->setMDTDataAddress, operator_new2, n1_Alloc);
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
    DC_FUNCTION(0x126b30, "ArrangeShadowMDT__FPUi", void, ArrangeShadowMDT, (Pointer<MdtHeader> a0))
    {
        Frame<0x70c0> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint8_t> bytes2(frame + 0x92);
        Pointer<uint8_t> bytes3(frame + 0x94);
        Pointer<uint8_t> bytes4(frame + 0x98);
        Pointer<FVector> vector(frame + 0x7090);
        Pointer<FVector> vector2(frame + 0x70a0);
        Pointer<FVector> vector3(frame + 0x70b0);
        int n = a0.address + a0->polygonOffset;
        int n2 = a0.address + a0->vertexOffset;
        int n3 = *Pointer<uint32_t>(n + 8);
        int i = n + 16;
        int i2 = 0;
        for (int i3 = 0; turn(i3 < n3); i3++)
        {
            int n4 = *Pointer<uint32_t>(i + 4);
            i += 12;
            for (int i4 = 0; turn(i4 < n4 / 3); i4++)
            {
                sceVu0SubVector(vector, n2 + (*Pointer<uint32_t>(i + 12) << 4), n2 + (*Pointer<uint32_t>(i) << 4));
                sceVu0SubVector(vector2, n2 + (*Pointer<uint32_t>(i + 24) << 4), n2 + (*Pointer<uint32_t>(i) << 4));
                sceVu0OuterProduct(vector3, vector, vector2);
                int n5 = (i2 << 4) + bytes.address + 12432;
                sceVu0Normalize(n5, vector3);
                sceVu0CopyVector(((i2 + 1) << 4) + bytes.address + 12432, n5);
                sceVu0CopyVector(((i2 + 2) << 4) + bytes.address + 12432, n5);
                Pointer<ShadowEdge>(i2 * 12 + bytes.address + 144)->from = *Pointer<uint16_t>(i);
                Member(ShadowEdge, to, bytes2.address + i2 * 12) = *Pointer<uint16_t>(i + 12);
                Member(ShadowEdge, matched, bytes3.address + i2 * 12) = 0;
                Member(ShadowEdge, flagAddr, bytes4.address + i2 * 12) = i + 8;
                *Pointer<uint32_t>(i + 8) = 0;
                int n6 = (i2 + 1) * 12;
                Pointer<ShadowEdge>(n6 + bytes.address + 144)->from = *Pointer<uint16_t>(i + 12);
                Member(ShadowEdge, to, bytes2.address + n6) = *Pointer<uint16_t>(i + 24);
                Member(ShadowEdge, matched, bytes3.address + n6) = 0;
                Member(ShadowEdge, flagAddr, bytes4.address + n6) = i + 20;
                *Pointer<uint32_t>(i + 20) = 0;
                int n7 = int16_t(*Pointer<uint16_t>(i + 24));
                int n8 = (i2 + 2) * 12;
                Pointer<ShadowEdge>(n8 + bytes.address + 144)->from = n7;
                int n9 = int16_t(*Pointer<uint16_t>(i));
                Member(ShadowEdge, to, bytes2.address + n8) = n9;
                Member(ShadowEdge, matched, bytes3.address + n8) = 0;
                Member(ShadowEdge, flagAddr, bytes4.address + n8) = i + 32;
                *Pointer<uint32_t>(i + 32) = 0;
                i2 += 3;
                if (i2 >= 1021)
                {
                    printf(0x298db0 /* "shadow initialize failed\n" */, bytes4, n9, n8, n7, n6);
                    do
                    {
                    } while (turn(true));
                }
                i += 36;
            }
        }
        for (int i3 = 0; turn(i3 < i2 - 1); i3++)
        {
            if (!Member(ShadowEdge, matched, bytes3.address + i3 * 12))
            {
                for (int i4 = i3 + 1; turn(i4 < i2); i4++)
                {
                    if (!Member(ShadowEdge, matched, bytes3.address + i4 * 12) && Pointer<ShadowEdge>(i3 * 12 + bytes.address + 144)->from == Member(ShadowEdge, to, bytes2.address + i4 * 12) && Member(ShadowEdge, to, bytes2.address + i3 * 12) == Pointer<ShadowEdge>(i4 * 12 + bytes.address + 144)->from && DistVector2((i3 << 4) + bytes.address + 12432, (i4 << 4) + bytes.address + 12432) < 0.0008f)
                    {
                        Member(ShadowEdge, matched, bytes3.address + i3 * 12) = 1;
                        *Pointer<uint32_t>(Member(ShadowEdge, flagAddr, bytes4.address + i3 * 12)) = 1;
                        Member(ShadowEdge, matched, bytes3.address + i4 * 12) = 1;
                        *Pointer<uint32_t>(Member(ShadowEdge, flagAddr, bytes4.address + i4 * 12)) = 1;
                        break;
                    }
                }
            }
        }
    }

    // LoadMDSFileLOD(CFrameVu1 **, unsigned int **, CDataAlloc2<1> *, int): it calls LoadMDSFile.
    DC_FUNCTION(0x126eb0, "LoadMDSFileLOD__FPP9CFrameVu1PPUiP14CDataAlloc2<1>i", void, LoadMDSFileLOD, (int a0, int a1, int a2, int a3))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            int n = *Pointer<uint32_t>(a1 + i * 4);
            if (!n)
                *Pointer<uint32_t>(a0 + i * 4) = 0;
            else
                *Pointer<uint32_t>(a0 + i * 4) = LoadMDSFile2(n, a2, a3, 0, 0);
        }
    }

    // LoadCollisionFile(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nwa,
    // __construct_new_array, strcpy, CFrame::SetTransMatrix, CFrame::SetParent, CreateCollisionMDT,
    // CFrame::SetCollision and others.
    DC_FUNCTION(0x126f70, "LoadCollisionFile__FPUiP14CDataAlloc2<1>", int, LoadCollisionFile2, (Pointer<MdsHeader> a0, int a1))
    {
        Frame<0xd0> frame;
        Pointer<LoadCollisionFileFrame> loadCollisionFileFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FMatrix> matrix(frame + 0x80);
        int i = a0.address + 16;
        int frameCount = a0->frameCount;
        if (!frameCount)
            return 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(a1, uint32_t(frameCount * 624) >> 4);
        uint64_t frameCount2 = uint64_t(a0->frameCount);
        Pointer<CFrame> game_construct_new_array2(game_construct_new_array(operator_new_array(int(frameCount2) * 624 + 16, n1_Alloc), 0x12a260, 0, 624, frameCount2));
        for (int i2 = 0; turn(uint32_t(i2) < a0->frameCount); i2++)
        {
            Pointer<MdsFrameEntry> mdsFrameEntry(i);
            i += 112;
            callAt<void>(Pointer<CFrame>(game_construct_new_array2.address + i2 * 624)->vtable->initialize, game_construct_new_array2.address + i2 * 624);
            for (int i3 = 0; turn(i3 < 4); i3++)
            {
                for (int i4 = 0; turn(i4 < 4); i4++)
                    *Pointer<uint32_t>(i3 * 4 + (i4 * 16 + bytes.address) + 128) = mdsFrameEntry->matrix[i4 * 4 + i3].bits;
            }
            strcpy(game_construct_new_array2.address + i2 * 624 + 280, AddressOf(mdsFrameEntry, name[0]));
            CFrame_SetTransMatrix(game_construct_new_array2.address + i2 * 624, matrix);
            int parent = mdsFrameEntry->parent;
            if (parent < 0)
                CFrame_SetParent(game_construct_new_array2.address + i2 * 624, 0);
            else
                CFrame_SetParent(game_construct_new_array2.address + i2 * 624, game_construct_new_array2.address + parent * 624);
            int model = mdsFrameEntry->model;
            if (model)
            {
                Pointer<MdtHeader> mdtHeader(a0.address + model);
                CFrame_SetCollision(game_construct_new_array2.address + i2 * 624, CreateCollisionMDT(mdtHeader, a1));
                CreateBBox(game_construct_new_array2.address + i2 * 624 + 16, mdtHeader.address + mdtHeader->vertexOffset, mdtHeader->vertexCount);
                loadCollisionFileFrame->corners[0] = game_construct_new_array2.address + i2 * 624 + 32;
                loadCollisionFileFrame->corners[1] = game_construct_new_array2.address + i2 * 624 + 16;
                for (int i3 = 0; turn(i3 < 8); i3++)
                {
                    game_construct_new_array2->boxCorners[i2 * 39 + i3].w = 1.0f;
                    game_construct_new_array2->boxCorners[i2 * 39 + i3].x = Pointer<FVector>(loadCollisionFileFrame->corners[i3 & 1])->x;
                    game_construct_new_array2->boxCorners[i2 * 39 + i3].y = Pointer<FVector>(loadCollisionFileFrame->corners[(i3 & 2) != 0])->y;
                    game_construct_new_array2->boxCorners[i2 * 39 + i3].z = Pointer<FVector>(loadCollisionFileFrame->corners[(i3 & 4) != 0])->z;
                }
            }
        }
        return game_construct_new_array2.address;
    }
}
