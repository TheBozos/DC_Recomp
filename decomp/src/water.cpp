// CWater::DrawVu1: the water's height field drawn (its rows and columns, its VU1 packet: the port draws the water
// natively from the same data, and the packet bytes are the ones the original writes in RAM).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CWater::DrawVu1(RenderInfo *, sceVif1Packet *, ...): the water's packet built.
    DC_FUNCTION(0x160f20, "DrawVu1__6CWaterFP10RenderInfoP13sceVif1PacketP1", int, CWater_DrawVu1, (Pointer<CWater> self, int a1, int a2, int a3))
    {
        Frame<0x90> frame;
        if (CWater_CheckClip(self))
            return 0;
        CFrame_GetLWMatrix(self.address + 176, frame + 0x40);
        CWater_CreateVUData(self, *Pointer<uint32_t>((((*Pointer<uint32_t>(0x2a23b0) ^ 1) & 255) << 2) + self.address + 100), 0x1c75520);
        *Pointer<uint32_t>(a1 + 804) = 0;
        return callAt<int>(Pointer<CVisualVu1Vtbl>(self->visualVtable)->drawVu1Packet, int(self.address + 112), a2, int(frame + 0x40), a1, 15, 0, 0, 0);
    }

    // CWater::CheckClip(): it calls CFrame::GetWorldPosition, VectorMaxMin, MGClipBox.
    DC_FUNCTION(0x161100, "CheckClip__6CWaterFv", int, CWater_CheckClip, (int self))
    {
        Frame<0xb0> frame;
        CFrame_GetWorldPosition(self + 176, frame + 0x70, self + 32);
        int n = frame + 0x80;
        CFrame_GetWorldPosition(self + 176, n, self + 48);
        int n2 = frame + 0x90;
        CFrame_GetWorldPosition(self + 176, n2, self + 64);
        int n3 = frame + 0xa0;
        CFrame_GetWorldPosition(self + 176, n3, self + 80);
        VectorMaxMin3(frame + 0x50, frame + 0x60, frame + 0x70, n, n2, n3);
        return MGClipBox(frame + 0x50);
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
        Float ripple = asFloat(self->ripple);
        Float f = ripple * ripple;
        Float f2 = 2.0f * (1.0f - 2.0f * f);
        Float damping = asFloat(self->damping);
        int i = 1;
        int columns;
        int n;
        int n2;
        int n3;
        int n4;
        Float f3;
        Float f4;
        for (;;)
        {
            if (i >= int(self->rows - 1))
                return;
            loopTurned();
            int i2 = 1;
            for (;;)
            {
                columns = self->columns;
                if (i2 >= columns - 1)
                    break;
                loopTurned();
                n = (i2 + i * columns) << 2;
                n2 = heightsA + n;
                n3 = heightsB + n;
                n4 = columns << 2;
                f3 = asFloat(*Pointer<uint32_t>(n2));
                f4 = asFloat(*Pointer<uint32_t>(n3));
                *Pointer<uint32_t>(n3) = ((asFloat(*Pointer<uint32_t>(n2 - n4)) + (asFloat(*Pointer<uint32_t>(n2 - 4)) + asFloat(*Pointer<uint32_t>(n2 + 4)) + asFloat(*Pointer<uint32_t>(n2 + n4)))) * f + (f2 * f3 - f4) - damping * (f3 - f4)).bits;
                i2++;
            }
            i++;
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
    DC_ROUTINE(0x161370, "Shake__6CWaterFiif", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[4].uw[0]));
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x161380; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[5].ud[0] = call.ctx->hi;
        r[7].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[4].uw[0]));
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
        if (r[7].ud[0] == 0)
        {
            call.ctx->pc = 0x161398; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[6].ud[0] = call.ctx->hi;
        if (sd(r[5].ud[0]) <= 0)
        {
            r[5].ud[0] = 1;
        }
        if (sd(r[6].ud[0]) <= 0)
        {
            r[6].ud[0] = 1;
        }
        r[3].ud[0] = sx(r[3].uw[0] - 0x2);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5] = r[3];
        }
        r[3].ud[0] = sx(r[7].uw[0] - 0x2);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[6] = r[3];
        }
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[4].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[7].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + (r[3].uw[0] << 2));
        f[0] = bozo::fadd(call.ctx, word(call, r[3].uw[0]), f[12]);
        word(call, r[3].uw[0]) = f[0];
        return;
    }

    // CWater::SetSize(int, int, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Align64,
    // CWater::CreateVUData, CDataAlloc2_1_::Alloc64.
    DC_FUNCTION(0x161410, "SetSize__6CWaterFiiP14CDataAlloc2<1>", int, CWater_SetSize, (Pointer<CWater> self, int a1, int a2, int a3))
    {
        Frame<0x3b0> frame;
        Pointer<CDataAlloc2> dataAlloc2(a3);
        if (!dataAlloc2)
            dataAlloc2 = Pointer<CDataAlloc2>(0x2ab040);
        int n = ((a1 * a2) >> 2) + 1;
        self->heightsA = CDataAlloc2_1_Alloc(dataAlloc2, n);
        self->heightsB = CDataAlloc2_1_Alloc(dataAlloc2, n);
        self->rows = a1;
        self->columns = a2;
        for (int i = 0; turn(i < int(self->rows * self->columns)); i++)
        {
            int n2 = i << 2;
            *Pointer<uint32_t>(self->heightsB + n2) = 0;
            *Pointer<uint32_t>(self->heightsA + n2) = 0;
        }
        self->heights = self->heightsA;
        Member(MgRenderInfo, scissor, frame + 0x374) = 0;
        Member(MgRenderInfo, drawFlags, frame + 0x370) = 0;
        Member(MgRenderInfo, scissorForce, frame + 0x378) = 0;
        Member(MgRenderInfo, word31C, frame + 0x37c) = 0;
        Member(MgRenderInfo, drawMode, frame + 0x380) = 0;
        Member(MgRenderInfo, word324, frame + 0x384) = 0;
        Member(MgRenderInfo, fogScale, frame + 0x38c) = 0;
        Member(MgRenderInfo, fogOffset, frame + 0x388) = 0;
        Member(MgRenderInfo, fogMin, frame + 0x390) = 0;
        Member(MgRenderInfo, fogMax, frame + 0x394) = Float(255.0f).bits;
        Member(MgRenderInfo, fogB, frame + 0x39a) = 255;
        Member(MgRenderInfo, fogG, frame + 0x399) = 255;
        Member(MgRenderInfo, fogR, frame + 0x398) = 255;
        Member(MgRenderInfo, skyFlag, frame + 0x3a0) = 0;
        self->vuDataBuilt = 0;
        CDataAlloc2_1_Align64(dataAlloc2);
        self->vuDataA = dataAlloc2->base + (dataAlloc2->used << 4);
        int createVUData = CWater_CreateVUData(self, self->vuDataA, frame + 0x60);
        CDataAlloc2_1_Alloc(dataAlloc2, createVUData);
        self->vuDataB = CDataAlloc2_1_Alloc64(dataAlloc2, createVUData);
        int createVUData2 = CWater_CreateVUData(self, self->vuDataB, frame + 0x60);
        self->vuDataBuilt = 1;
        return createVUData2;
    }
}
