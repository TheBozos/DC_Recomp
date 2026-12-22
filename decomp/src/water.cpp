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
    DC_FUNCTION(0x160f20, "DrawVu1__6CWaterFP10RenderInfoP13sceVif1PacketP1", void, CWater_DrawVu1, (Pointer<CWater> self, int a1, int a2, int a3))
    {
        Frame<0x90> frame;
        Pointer<FMatrix> matrix(frame + 0x40);
        if (CWater_CheckClip(self))
            return;
        CFrame_GetLWMatrix(self.address + 176, matrix);
        CWater_CreateVUData(self, *Pointer<uint32_t>((!*DBuffID << 2) + self.address + 100), g_mgRenderInfo);
        *Pointer<uint32_t>(a1 + 804) = 0;
        callAt<int>(self->visualVtable->drawVu1Packet, AddressOf(self, gap06C[4]), a2, matrix, a1, 15, 0, 0, 0);
    }

    // CWater::CheckClip(): it calls CFrame::GetWorldPosition, VectorMaxMin, MGClipBox.
    DC_FUNCTION(0x161100, "CheckClip__6CWaterFv", int, CWater_CheckClip, (int self))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<FVector> vector5(frame + 0x90);
        Pointer<FVector> vector6(frame + 0xa0);
        CFrame_GetWorldPosition(self + 176, vector3, self + 32);
        CFrame_GetWorldPosition(self + 176, vector4, self + 48);
        CFrame_GetWorldPosition(self + 176, vector5, self + 64);
        CFrame_GetWorldPosition(self + 176, vector6, self + 80);
        VectorMaxMin3(vector, vector2, vector3, vector4, vector5, vector6);
        return MGClipBox(vector);
    }

    // CWater::Hamon(): a leaf (no calls).
    DC_FUNCTION(0x1611d0, "Hamon__6CWaterFv", void, CWater_Hamon, (Pointer<CWater> self))
    {
        int heightsA = self->heightsA;
        int heightsB;
        if (self->heights == heightsA)
            heightsB = self->heightsB;
        else
        {
            heightsB = heightsA;
            heightsA = self->heightsB;
        }
        self->heights = heightsB;
        Float ripple = self->ripple;
        Float f2 = ripple * ripple;
        Float f3 = 2.0f * (1.0f - 2.0f * f2);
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
                int n = (i2 + i * columns) << 2;
                Float f4 = asFloat(*Pointer<uint32_t>(heightsA + n));
                Float f5 = asFloat(*Pointer<uint32_t>(heightsB + n));
                *Pointer<uint32_t>(heightsB + n) = ((asFloat(*Pointer<uint32_t>(heightsA + n - columns * 4)) + (asFloat(*Pointer<uint32_t>(heightsA + n - 4)) + asFloat(*Pointer<uint32_t>(heightsA + n + 4)) + asFloat(*Pointer<uint32_t>(heightsA + n + columns * 4)))) * f2 + (f3 * f4 - f5) - damping * (f4 - f5)).bits;
                i2++;
            }
        }
    }

    // CWater::SetVertex(float *, float *, float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1612e0, "SetVertex__6CWaterFPfPfPfPf", void, CWater_SetVertex, (int self, int a1, int a2, int a3, int a4))
    {
        sceVu0CopyVector(self + 32, a1);
        sceVu0CopyVector(self + 48, a2);
        sceVu0CopyVector(self + 64, a3);
        sceVu0CopyVector(self + 80, a4);
    }

    // CWater::Shake(int, int, float): a leaf (no calls).
    DC_FUNCTION(0x161370, "Shake__6CWaterFiif", void, CWater_Shake, (Pointer<CWater> self, int a1, int a2, Float a3))
    {
        int rows = self->rows;
        int n = a1 % rows;
        int columns = self->columns;
        int n2 = a2 % columns;
        if (n <= 0)
            n = 1;
        if (n2 <= 0)
            n2 = 1;
        int n3 = rows - 2;
        if (n3 < n)
            n = n3;
        int n4 = columns - 2;
        if (n4 < n2)
            n2 = n4;
        int n5 = self->heights + (n2 << 2) + ((n * columns) << 2);
        *Pointer<uint32_t>(n5) = (asFloat(*Pointer<uint32_t>(n5)) + a3).bits;
    }

    // CWater::SetSize(int, int, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Align64,
    // CWater::CreateVUData, CDataAlloc2_1_::Alloc64.
    DC_FUNCTION(0x161410, "SetSize__6CWaterFiiP14CDataAlloc2<1>", void, CWater_SetSize, (Pointer<CWater> self, int a1, int a2, int a3))
    {
        Frame<0x3b0> frame;
        Pointer<MgRenderInfo> mgRenderInfo2(frame + 0x60);
        Pointer<CDataAlloc2> dataAlloc2(a3);
        if (!dataAlloc2)
            dataAlloc2 = WaterData;
        int n = ((a1 * a2) >> 2) + 1;
        self->heightsA = CDataAlloc2_1_Alloc(dataAlloc2, n);
        self->heightsB = CDataAlloc2_1_Alloc(dataAlloc2, n);
        self->rows = a1;
        self->columns = a2;
        for (int i = 0; turn(i < self->rows * self->columns); i++)
        {
            *Pointer<uint32_t>(self->heightsB + i * 4) = 0;
            *Pointer<uint32_t>(self->heightsA + i * 4) = 0;
        }
        self->heights = self->heightsA;
        mgRenderInfo2->scissor = 0;
        mgRenderInfo2->drawFlags = 0;
        mgRenderInfo2->scissorForce = 0;
        mgRenderInfo2->word31C = 0;
        mgRenderInfo2->drawMode = 0;
        mgRenderInfo2->word324 = 0;
        mgRenderInfo2->fogScale = 0.0f;
        mgRenderInfo2->fogOffset = 0.0f;
        mgRenderInfo2->fogMin = 0.0f;
        mgRenderInfo2->fogMax = 255.0f;
        mgRenderInfo2->fogB = -1;
        mgRenderInfo2->fogG = -1;
        mgRenderInfo2->fogR = -1;
        mgRenderInfo2->skyFlag = 0;
        self->vuDataBuilt = 0;
        CDataAlloc2_1_Align64(dataAlloc2);
        self->vuDataA = dataAlloc2->base + (dataAlloc2->used << 4);
        int createVUData = CWater_CreateVUData(self, self->vuDataA, mgRenderInfo2);
        CDataAlloc2_1_Alloc(dataAlloc2, createVUData);
        self->vuDataB = CDataAlloc2_1_Alloc64(dataAlloc2, createVUData);
        CWater_CreateVUData(self, self->vuDataB, mgRenderInfo2);
        self->vuDataBuilt = 1;
    }
}
