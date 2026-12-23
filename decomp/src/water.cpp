// CWater::DrawVu1: the water's height field drawn (its rows and columns, its VU1 packet: the port draws the water
// natively from the same data, and the packet bytes are the ones the original writes in RAM).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void CWater::DrawVu1(RenderInfo *, sceVif1Packet *, ...): the water's packet built.
    DC_FUNCTION(0x160f20, "DrawVu1__6CWaterFP10RenderInfoP13sceVif1PacketP1", void, CWater_DrawVu1, (Pointer<CWater> self, Pointer<int> out, int packet, int unused))
    {
        Frame<0x90> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x40);
        if (CWater_CheckClip(self))
            return;
        CFrame_GetLWMatrix(AddressOf(self, frame), lWMatrix);
        CWater_CreateVUData(self, AddressOf(self, vuDataA)[!*DBuffID], g_mgRenderInfo);
        out[201] = 0;
        self->visual.vtable->drawVu1Packet(AddressOf(self, visual), packet, lWMatrix, out, 15, 0, 0, 0);
    }

    // CWater::CheckClip(): it calls CFrame::GetWorldPosition, VectorMaxMin, MGClipBox.
    DC_FUNCTION(0x161100, "CheckClip__6CWaterFv", int, CWater_CheckClip, (Pointer<CWater> self))
    {
        Frame<0xb0> frame;
        Pointer<FVector> r(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> worldPos(frame + 0x70);
        Pointer<FVector> worldPos2(frame + 0x80);
        Pointer<FVector> worldPos3(frame + 0x90);
        Pointer<FVector> out(frame + 0xa0);
        CFrame_GetWorldPosition(AddressOf(self, frame), worldPos, AddressOf(self, corners));
        CFrame_GetWorldPosition(AddressOf(self, frame), worldPos2, AddressOf(self, corners[1]));
        CFrame_GetWorldPosition(AddressOf(self, frame), worldPos3, AddressOf(self, corners[2]));
        CFrame_GetWorldPosition(AddressOf(self, frame), out, AddressOf(self, corners[3]));
        VectorMaxMin3(r, vector, worldPos, worldPos2, worldPos3, out);
        return MGClipBox(r);
    }

    // CWater::Hamon(): a leaf (no calls).
    DC_FUNCTION(0x1611d0, "Hamon__6CWaterFv", void, CWater_Hamon, (Pointer<CWater> self))
    {
        Pointer<Float> heightsA(self->heightsA);
        Pointer<Float> heightsB;
        if (self->heights.address == heightsA.address)
            heightsB = Pointer<Float>(self->heightsB);
        else
        {
            heightsB = heightsA;
            heightsA = Pointer<Float>(self->heightsB);
        }
        self->heights = heightsB;
        Float rippleSquared = self->ripple * self->ripple;
        Float centerWeight = 2.0f * (1.0f - 2.0f * rippleSquared);
        Float damping = self->damping;
        for (int i = 1; turn(i < self->rows - 1); i++)
        {
            int i2 = 1;
            for (;;)
            {
                int columns = self->columns;
                if (i2 >= columns - 1)
                    break;
                loopTurned();
                int rowStart = i * columns;
                Float height = heightsA[i2 + rowStart];
                Float heightBefore = heightsB[i2 + rowStart];
                heightsB[i2 + rowStart] = (asFloat(*Pointer<uint32_t>(int((heightsA + (i2 + rowStart)).address) - columns * 4)) + (heightsA[i2 + rowStart - 1] + heightsA[i2 + rowStart + 1] + heightsA[i2 + rowStart + columns])) * rippleSquared + (centerWeight * height - heightBefore) - damping * (height - heightBefore);
                i2++;
            }
        }
    }

    // CWater::SetVertex(float *, float *, float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1612e0, "SetVertex__6CWaterFPfPfPfPf", void, CWater_SetVertex, (Pointer<CWater> self, Pointer<Float> cornerA, Pointer<Float> cornerB, Pointer<Float> cornerC, Pointer<Float> cornerD))
    {
        sceVu0CopyVector(AddressOf(self, corners), cornerA);
        sceVu0CopyVector(AddressOf(self, corners[1]), cornerB);
        sceVu0CopyVector(AddressOf(self, corners[2]), cornerC);
        sceVu0CopyVector(AddressOf(self, corners[3]), cornerD);
    }

    // CWater::Shake(int, int, float): a leaf (no calls).
    DC_FUNCTION(0x161370, "Shake__6CWaterFiif", void, CWater_Shake, (Pointer<CWater> self, int row, int column, Float force))
    {
        int rowNo = row % self->rows;
        int columnNo = column % self->columns;
        if (rowNo <= 0)
            rowNo = 1;
        if (columnNo <= 0)
            columnNo = 1;
        int lastInside = self->rows - 2;
        if (lastInside < rowNo)
            rowNo = lastInside;
        lastInside = self->columns - 2;
        if (lastInside < columnNo)
            columnNo = lastInside;
        self->heights[columnNo + (rowNo * self->columns)] += force;
    }

    // CWater::SetSize(int, int, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Align64,
    // CWater::CreateVUData, CDataAlloc2_1_::Alloc64.
    DC_FUNCTION(0x161410, "SetSize__6CWaterFiiP14CDataAlloc2<1>", void, CWater_SetSize, (Pointer<CWater> self, int rows, int columns, Pointer<CDataAlloc2> dataAlloc))
    {
        Frame<0x3b0> frame;
        Pointer<MgRenderInfo> mgRenderInfo(frame + 0x60);
        if (!dataAlloc)
            dataAlloc = WaterData;
        int size = ((rows * columns) >> 2) + 1;
        self->heightsA = CDataAlloc2_1_Alloc(dataAlloc, size);
        self->heightsB = CDataAlloc2_1_Alloc(dataAlloc, size);
        self->rows = rows;
        self->columns = columns;
        for (int i = 0; turn(i < self->rows * self->columns); i++)
        {
            *Pointer<uint32_t>(self->heightsB + i * 4) = 0;
            *Pointer<uint32_t>(self->heightsA + i * 4) = 0;
        }
        self->heights = Pointer<Float>(self->heightsA);
        mgRenderInfo->scissor = 0;
        mgRenderInfo->drawFlags = 0;
        mgRenderInfo->scissorForce = 0;
        mgRenderInfo->word31C = 0;
        mgRenderInfo->drawMode = 0;
        mgRenderInfo->word324 = 0;
        mgRenderInfo->fogScale = 0.0f;
        mgRenderInfo->fogOffset = 0.0f;
        mgRenderInfo->fogMin = 0.0f;
        mgRenderInfo->fogMax = 255.0f;
        mgRenderInfo->fogB = -1;
        mgRenderInfo->fogG = -1;
        mgRenderInfo->fogR = -1;
        mgRenderInfo->skyFlag = 0;
        self->vuDataBuilt = 0;
        CDataAlloc2_1_Align64(dataAlloc);
        self->vuDataA = dataAlloc->base + (dataAlloc->used << 4);
        int createVUData = CWater_CreateVUData(self, self->vuDataA, mgRenderInfo);
        CDataAlloc2_1_Alloc(dataAlloc, createVUData);
        self->vuDataB = CDataAlloc2_1_Alloc64(dataAlloc, createVUData).address;
        CWater_CreateVUData(self, self->vuDataB, mgRenderInfo);
        self->vuDataBuilt = 1;
    }
}
