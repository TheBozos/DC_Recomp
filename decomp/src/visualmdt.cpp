// CVisualMDTVu1::DrawVu1: a model's draw packet for VU1 (its matrices, its render info, the program;
// CVisualVu1::DrawVu1 builds the rest). The port draws the models natively from their MDT data (VU1 runs nothing);
// these build the same packet bytes the original writes in RAM.
#include "dc/decomp/ps2float.h"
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int CVisualMDTVu1::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built at a buffer.
    DC_FUNCTION(0x1360e0, "DrawVu1__13CVisualMDTVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu1, (Pointer<CVisualMDTVu1> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        self->vuData = *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 40);
        if (self->allocEachDraw)
            self->vuData = CDataAlloc2_1_Alloc64(*Pointer<uint32_t>(0x2a238c), self->vuDataSize);
        int drawVu12 = CVisualVu1_DrawVu12(self, a1, a2, a3, a4, a5, a6, a7);
        self->vuData = *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 40);
        return drawVu12;
    }

    // int CVisualMDTVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built in a VIF1 packet.
    DC_FUNCTION(0x136200, "DrawVu1__13CVisualMDTVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu12, (Pointer<CVisualMDTVu1> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        self->vuData = *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 40);
        return CVisualVu1_DrawVu1(self, a1, a2, a3, a4, a5, a6, a7);
    }

    // SetVuData(int, P *, unsigned int, P *, P, P, i): a leaf (no calls).
    DC_FUNCTION(0x135970, "SetVuData__FiP1PUiP1P1P1P1i", int, SetVuData, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        *Pointer<uint32_t>(a1) = a0 | 32768;
        int n;
        if (a7 != 4)
        {
            *Pointer<uint32_t>(a1 + 4) = 0x302dc000;
            n = a1 + 8;
        }
        else
        {
            *Pointer<uint32_t>(a1 + 4) = 0x302e4000;
            n = a1 + 8;
        }
        *Pointer<uint32_t>(n) = 1042;
        *Pointer<uint32_t>(n + 4) = 0;
        *Pointer<uint32_t>(n + 8) = a0;
        *Pointer<uint32_t>(n + 12) = a7;
        if (a6)
            *Pointer<uint32_t>(n + 16) = 256;
        else
            *Pointer<uint32_t>(n + 16) = 0;
        int i = a1 + 32;
        int n2 = a0 << 4;
        int i2 = i + n2;
        int i3 = i2 + n2;
        int i4 = i3 + n2;
        for (int i5 = a0; turn(i5 > 0); i5--)
        {
            *Pointer<Quad>(i) = *Pointer<Quad>(a3 + (*Pointer<uint32_t>(a2) << 4));
            i += 16;
            *Pointer<Quad>(i2) = *Pointer<Quad>(a4 + (*Pointer<uint32_t>(a2 + 4) << 4));
            i2 += 16;
            *Pointer<Quad>(i3) = *Pointer<Quad>(a5 + (*Pointer<uint32_t>(a2 + 8) << 4));
            i3 += 16;
            a2 += 12;
            if (a6)
            {
                *Pointer<Quad>(i4) = *Pointer<Quad>(a6 + (*Pointer<uint32_t>(a2) << 4));
                i4 += 16;
                a2 += 4;
            }
        }
        int n3 = (a0 << 1) + a0 + 2;
        if (a6)
            return (a0 << 2) + 2;
        return n3;
    }

    // CVisualMDTVu1::RemakeData(unsigned int *): it calls CVisualVu1::CreateVUdataFromMDTRemake.
    DC_FUNCTION(0x136240, "RemakeData__13CVisualMDTVu1FPUi", int, CVisualMDTVu1_RemakeData, (Pointer<CVisualMDTVu1> self, int a1))
    {
        int mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        return CVisualVu1_CreateVUdataFromMDTRemake(self, *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 40), mdtData, 1);
    }

    // CVisualShadow::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_FUNCTION(0x1363e0, "DrawVu1__13CVisualShadowFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualShadow_DrawVu12, (Pointer<CVisualShadow> self, int a1, int a2, Pointer<MgRenderInfo> a3, int a4, int a5, int a6, int a7))
    {
        uint32_t n = a5;
        uint32_t n2 = a6;
        uint32_t n3 = a7;
        if (a3->drawMode != 2)
            return CVisualMDTVu1_DrawVu12(self, a1, a2, a3, a4, a5, a6, a7);
        int vuBuffer0 = self->vuBuffer0;
        int vuBuffer1 = self->vuBuffer1;
        int vuDataSize = self->vuDataSize;
        CDataAlloc2_1_Align64(*Pointer<uint32_t>(0x2a238c));
        int n4 = *Pointer<uint32_t>(0x2a238c);
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *Pointer<uint32_t>(n4) + (*Pointer<uint32_t>(n4 + 8) << 4), self->mdtData, a3, a2);
        CDataAlloc2_1_Alloc(*Pointer<uint32_t>(0x2a238c), createVUdataShadowCLIP);
        self->vuBuffer0 = self->vuData;
        self->vuBuffer1 = self->vuData;
        int drawVu12 = CVisualMDTVu1_DrawVu12(self, a1, a2, a3, a4, n, n2, n3);
        self->vuBuffer0 = vuBuffer0;
        self->vuBuffer1 = vuBuffer1;
        self->vuDataSize = vuDataSize;
        return drawVu12;
    }

    // CVisualShadow::RemakeData(unsigned int *): it calls CVisualShadow::CreateVUdataShadow.
    DC_FUNCTION(0x136840, "RemakeData__13CVisualShadowFPUi", int, CVisualShadow_RemakeData, (Pointer<CVisualShadow> self, int a1))
    {
        int mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        return CVisualShadow_CreateVUdataShadow(self, *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 40), mdtData);
    }

    // CVisualShadow::CreateVUdataShadowCLIP(unsigned int *, unsigned int *, RenderInfo *, float (*)[4]): it calls
    // sceVu0TransposeMatrix, sceVu0ApplyMatrix, MulMatrix, sceVu0Normalize, sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0DropShadowMatrix, sceVu0CopyMatrix and others.
    DC_FUNCTION(0x136890, "CreateVUdataShadowCLIP__13CVisualShadowFPUiPUiP10RenderInfoPA4_f", int, CVisualShadow_CreateVUdataShadowCLIP, (int self, int a1, int a2, Pointer<MgRenderInfo> a3, int a4))
    {
        Frame<0x560> frame;
        uint32_t n = self;
        int n2;
        if (!a2)
            n2 = 0;
        else
        {
            Pointer<FVector>(frame + 0x250)->x = a3->lightDir00;
            Member(FVector, y, frame + 0x254) = a3->lightDir10;
            Member(FVector, z, frame + 0x258) = a3->lightDir20;
            Member(FVector, w, frame + 0x25c) = 0;
            sceVu0TransposeMatrix(frame + 0x2f0, a4);
            sceVu0ApplyMatrix(frame + 0x240, frame + 0x2f0, frame + 0x250);
            MulMatrix(frame + 0x330, a3.address + 16, a4);
            sceVu0ApplyMatrix(frame + 0x260, a3.address + 16, frame + 0x250);
            MulMatrix(frame + 0x2b0, a3.address + 560, frame + 0x330);
            int n3 = frame + 0x260;
            sceVu0Normalize(n3, n3);
            sceVu0CopyVector(frame + 0x3b0, a3.address + 688);
            sceVu0CopyVector(frame + 0x3c0, a3.address + 704);
            Pointer<FVector>(frame + 0x3d0)->x = a3->lightDir00;
            Member(FVector, y, frame + 0x3d4) = a3->lightDir10;
            Member(FVector, z, frame + 0x3d8) = a3->lightDir20;
            Member(FVector, w, frame + 0x3dc) = 0;
            Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x3c0, frame + 0x3b0);
            if (0.0f == sceVu0InnerProduct2)
            {
                Float f = asFloat(*Pointer<uint32_t>(0x2a1870));
                Pointer<FVector>(frame + 0x3b0)->x = (asFloat(Pointer<FVector>(frame + 0x3b0)->x) - f * asFloat(Pointer<FVector>(frame + 0x3c0)->x)).bits;
                Member(FVector, y, frame + 0x3b4) = (asFloat(Member(FVector, y, frame + 0x3b4)) - f * asFloat(Member(FVector, y, frame + 0x3c4))).bits;
                Member(FVector, z, frame + 0x3b8) = (asFloat(Member(FVector, z, frame + 0x3b8)) - f * asFloat(Member(FVector, z, frame + 0x3c8))).bits;
                sceVu0InnerProduct2 = 1.0f;
            }
            Float f2 = 1.0f / sceVu0InnerProduct2;
            Float f3 = asFloat(Pointer<FVector>(frame + 0x3c0)->x) * f2;
            Float f4 = asFloat(Member(FVector, y, frame + 0x3c4)) * f2;
            Float f5 = asFloat(Member(FVector, z, frame + 0x3c8)) * f2;
            int n4 = frame + 0x3d0;
            sceVu0Normalize(n4, n4);
            sceVu0DropShadowMatrix(frame + 0x270, frame + 0x3d0, 0, a3.address, f3, f4, f5);
            int n5 = frame + 0x270;
            MulMatrix(n5, n5, a4);
            MulMatrix(frame + 0x370, a3.address + 16, frame + 0x270);
            MulMatrix(frame + 0x270, a3.address + 560, frame + 0x370);
            MulMatrix(frame + 0x1c0, a3.address + 16, a4);
            int n6 = frame + 0x3f0;
            *Pointer<Quad>(n6) = *Pointer<Quad>(0x250ef0);
            int n7 = frame + 0x400;
            *Pointer<Quad>(n7) = *Pointer<Quad>(0x250f00);
            Member(FVector, z, frame + 0x408) = a3->nearDist;
            Float f6 = 1.0f / sceVu0InnerProduct(n6, n7);
            Float f7 = asFloat(Pointer<FVector>(frame + 0x3f0)->x) * f6;
            Float f8 = asFloat(Member(FVector, y, frame + 0x3f4)) * f6;
            Float f9 = asFloat(Member(FVector, z, frame + 0x3f8)) * f6;
            sceVu0Normalize(frame + 0x3e0, frame + 0x260);
            sceVu0DropShadowMatrix(frame + 0x200, frame + 0x3e0, 0, a3.address, f7, f8, f9);
            sceVu0CopyMatrix(frame + 0x1c0, a3.address + 560);
            uint32_t n8 = 1;
            int i = 0;
            *Pointer<Quad>(frame + 0x410) = *Pointer<Quad>(0x250f10);
            *Pointer<uint32_t>(n + 24) = a1;
            uint32_t n9 = a2 + *Pointer<uint32_t>(a2 + 40);
            int n10 = a2 + *Pointer<uint32_t>(a2 + 16);
            uint32_t n11 = *Pointer<uint32_t>(n9 + 8);
            uint32_t n12 = (*Pointer<uint32_t>(a2 + 12) << 4) + 0x70000000;
            for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(a2 + 12)); i2++)
            {
                int n13 = i2 << 4;
                int n14 = n10 + n13;
                sceVu0ApplyMatrix(n13 + 0x70000000, frame + 0x330, n14);
                sceVu0ApplyMatrix(n12 + n13, frame + 0x370, n14);
            }
            uint32_t n16;
            uint32_t n17;
            uint32_t n18;
            uint32_t n19;
            uint32_t n20;
            int n21;
            int i5;
            int i6;
            uint32_t n22;
            int n23;
            int n24;
            uint32_t n25;
            uint32_t n26;
            uint32_t n27;
            uint32_t n28;
            int n29;
            int n30;
            int n31;
            int n32;
            int n33;
            uint32_t scissior2;
            int n34;
            int n35;
            int n36;
            int n37;
            int n38;
            int n39;
            for (int i3 = 0; turn(i3 < 2); i3++)
            {
                *Pointer<uint32_t>(a1 + (i << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 1) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 2) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 3) << 2)) = 0x50000002;
                *Pointer<uint32_t>(a1 + ((i + 4) << 2)) = 32769;
                *Pointer<uint32_t>(a1 + ((i + 5) << 2)) = 0x102e8000;
                *Pointer<uint32_t>(a1 + ((i + 6) << 2)) = 14;
                *Pointer<uint32_t>(a1 + ((i + 7) << 2)) = 0;
                if (!i3)
                {
                    *Pointer<uint32_t>(a1 + ((i + 8) << 2)) = 104;
                    *Pointer<uint32_t>(a1 + ((i + 9) << 2)) = 128;
                    *Pointer<uint32_t>(a1 + ((i + 10) << 2)) = 66;
                    *Pointer<uint32_t>(a1 + ((i + 11) << 2)) = 0;
                    i += 12;
                }
                else
                {
                    *Pointer<uint32_t>(a1 + ((i + 8) << 2)) = 98;
                    *Pointer<uint32_t>(a1 + ((i + 9) << 2)) = 128;
                    *Pointer<uint32_t>(a1 + ((i + 10) << 2)) = 66;
                    *Pointer<uint32_t>(a1 + ((i + 11) << 2)) = 0;
                    i += 12;
                }
                int i4 = n9 + 16;
                for (uint32_t n15 = 0; turn(int(n15) < int(n11)); n15++)
                {
                    n16 = *Pointer<uint32_t>(i4 + 4);
                    i4 += 12;
                    n17 = 0;
                    n18 = 0;
                    *Pointer<Quad>(frame + 0x420) = *Pointer<Quad>(0x250f20);
                    while (turn(int(n18) < int(n16)))
                    {
                        *Pointer<uint32_t>(a1 + (i << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 1) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 2) << 2)) = 0;
                        n19 = i + 3;
                        *Pointer<uint32_t>(a1 + (n19 << 2)) = 0x6c008000;
                        n20 = i + 4;
                        *Pointer<uint32_t>(a1 + (n20 << 2)) = 32768;
                        *Pointer<uint32_t>(a1 + ((i + 5) << 2)) = 0x2022c000;
                        *Pointer<uint32_t>(a1 + ((i + 6) << 2)) = 65;
                        *Pointer<uint32_t>(a1 + ((i + 7) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 8) << 2)) = i3;
                        *Pointer<uint32_t>(a1 + ((i + 9) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 10) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 11) << 2)) = 0;
                        n21 = i + 12;
                        i5 = a1 + (n21 << 2);
                        i6 = 0;
                        n22 = 0;
                        while (turn(int(n22) < 12 && int(n18) < int(n16)))
                        {
                            n23 = *Pointer<uint32_t>(i4);
                            n24 = *Pointer<uint32_t>(i4 + 12);
                            n25 = *Pointer<uint32_t>(i4 + 24);
                            *Pointer<uint32_t>(frame + 0x420) = *Pointer<uint32_t>(i4 + 8);
                            *Pointer<uint32_t>(frame + 0x424) = *Pointer<uint32_t>(i4 + 20);
                            *Pointer<uint32_t>(frame + 0x428) = *Pointer<uint32_t>(i4 + 32);
                            n26 = n23 << 4;
                            *Pointer<Quad>(i5 + 16) = *Pointer<Quad>(n10 + n26);
                            n27 = n24 << 4;
                            *Pointer<Quad>(i5 + 32) = *Pointer<Quad>(n10 + n27);
                            n28 = n25 << 4;
                            *Pointer<Quad>(i5 + 48) = *Pointer<Quad>(n10 + n28);
                            sceVu0SubVector(frame + 0x440, i5 + 32, i5 + 16);
                            sceVu0SubVector(frame + 0x450, i5 + 48, i5 + 16);
                            sceVu0OuterProduct(frame + 0x430, frame + 0x440, frame + 0x450);
                            if (sceVu0InnerProduct(frame + 0x430, frame + 0x240) <= 0.0f)
                            {
                                *Pointer<Quad>(i5 + 64) = *Pointer<Quad>(n10 + (n25 << 4));
                                i6++;
                                *Pointer<Quad>(i5) = *Pointer<Quad>(frame + 0x420);
                                n29 = n26 + 0x70000000;
                                n30 = frame + 0x460;
                                *Pointer<Quad>(n30) = *Pointer<Quad>(n29);
                                *Pointer<Quad>(frame + 0x470) = *Pointer<Quad>(n27 + 0x70000000);
                                *Pointer<Quad>(frame + 0x480) = *Pointer<Quad>(n28 + 0x70000000);
                                *Pointer<Quad>(frame + 0x490) = *Pointer<Quad>(n29);
                                n31 = n12;
                                n32 = n31 + n26;
                                n33 = frame + 0x4f0;
                                *Pointer<Quad>(n33) = *Pointer<Quad>(n32);
                                *Pointer<Quad>(frame + 0x500) = *Pointer<Quad>(n31 + n27);
                                *Pointer<Quad>(frame + 0x510) = *Pointer<Quad>(n12 + n28);
                                *Pointer<Quad>(frame + 0x520) = *Pointer<Quad>(n32);
                                scissior2 = scissior(frame + 0x4a0, n30, n33, asFloat(a3->nearDist));
                                sceVu0SubVector(frame + 0x530, frame + 0x4b0, frame + 0x4a0);
                                sceVu0SubVector(frame + 0x540, frame + 0x4c0, frame + 0x4a0);
                                sceVu0ApplyMatrix(frame + 0x460, frame + 0x1c0, frame + 0x4a0);
                                sceVu0ApplyMatrix(frame + 0x470, frame + 0x1c0, frame + 0x4b0);
                                sceVu0ApplyMatrix(frame + 0x480, frame + 0x1c0, frame + 0x4c0);
                                sceVu0ApplyMatrix(frame + 0x490, frame + 0x1c0, frame + 0x4d0);
                                sceVu0ApplyMatrix(frame + 0x4a0, frame + 0x1c0, frame + 0x4e0);
                                *Pointer<Quad>(frame + 0x550) = *Pointer<Quad>(0x250f30);
                                n34 = scissior2;
                                *Pointer<uint32_t>(frame + 0x550) = n34;
                                if (n34 >= 5)
                                {
                                    *Pointer<uint32_t>(frame + 0x550) = 4;
                                    *Pointer<uint32_t>(frame + 0x554) = 3;
                                }
                                if (i3)
                                {
                                    *Pointer<uint32_t>(frame + 0x550) = 0;
                                    *Pointer<uint32_t>(frame + 0x554) = 0;
                                }
                                *Pointer<Quad>(i5 + 80) = *Pointer<Quad>(frame + 0x550);
                                if (!i3)
                                {
                                    *Pointer<Quad>(i5 + 96) = *Pointer<Quad>(frame + 0x4a0);
                                    *Pointer<Quad>(i5 + 112) = *Pointer<Quad>(frame + 0x490);
                                    *Pointer<Quad>(i5 + 128) = *Pointer<Quad>(frame + 0x480);
                                    *Pointer<Quad>(i5 + 144) = *Pointer<Quad>(frame + 0x470);
                                    *Pointer<Quad>(i5 + 160) = *Pointer<Quad>(frame + 0x460);
                                    i5 += 176;
                                }
                                else
                                {
                                    n35 = frame + 0x460;
                                    *Pointer<Quad>(i5 + 96) = *Pointer<Quad>(n35);
                                    *Pointer<Quad>(i5 + 112) = *Pointer<Quad>(n35);
                                    *Pointer<Quad>(i5 + 128) = *Pointer<Quad>(n35);
                                    *Pointer<Quad>(i5 + 144) = *Pointer<Quad>(n35);
                                    *Pointer<Quad>(i5 + 160) = *Pointer<Quad>(n35);
                                    i5 += 176;
                                }
                            }
                            n22++;
                            n18 += 3;
                            i4 += 36;
                        }
                        if (i6 > 0)
                        {
                            n36 = (((i6 << 2) + i6) << 1) + i6;
                            n37 = n21 + (n36 << 2);
                            n38 = a1 + (n20 << 2);
                            *Pointer<uint32_t>(n38) |= i6;
                            n39 = a1 + (n19 << 2);
                            *Pointer<uint32_t>(n39) |= (n36 + 2) << 16;
                            *Pointer<uint32_t>(a1 + (n37 << 2)) = 0;
                            *Pointer<uint32_t>(a1 + ((n37 + 1) << 2)) = 0;
                            *Pointer<uint32_t>(a1 + ((n37 + 2) << 2)) = 0;
                            if (!n17)
                            {
                                if (n8)
                                {
                                    *Pointer<uint32_t>(a1 + ((n37 + 3) << 2)) = 0x14000000;
                                    i = n37 + 4;
                                    n8 = 0;
                                }
                                else
                                {
                                    *Pointer<uint32_t>(a1 + ((n37 + 3) << 2)) = 0x14000001;
                                    i = n37 + 4;
                                }
                                n17 = 1;
                            }
                            else
                            {
                                *Pointer<uint32_t>(a1 + ((n37 + 3) << 2)) = 0x17000000;
                                i = n37 + 4;
                            }
                        }
                        else
                            i = n21 - 12;
                    }
                    *Pointer<Quad>(a1 + (i << 2)) = *Pointer<Quad>(frame + 0x410);
                    i += 4;
                }
            }
            int n40 = n;
            *Pointer<uint32_t>(n40 + 28) = i >> 2;
            n2 = *Pointer<uint32_t>(n40 + 28);
        }
        return n2;
    }

    // CVisualVu1::CreateVUdataFromMDT(unsigned int *, unsigned int *, int, int): it calls
    // CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0, SetMaterial, SetVuData.
    DC_ROUTINE(0x135aa0, "CreateVUdataFromMDT__10CVisualVu1FPUiPUiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x135bc4: goto L135bc4;
        case 0x135bdc: goto L135bdc;
        case 0x135bf4: goto L135bf4;
        case 0x135c10: goto L135c10;
        case 0x135c28: goto L135c28;
        case 0x135cd0: goto L135cd0;
        case 0x135c48: goto L135c48;
        case 0x135b7c: goto L135b7c;
        default: break;
        }
        call.open(0x140, saves);
        DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0x12c) = r[4].uw[0];
        r[22] = r[5];
        r[2].ud[0] = 1;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[17] = {};
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250ec0;
        r[3].ud[0] = sx(call.sp() + 0x130);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_FIELD(CVisualVu1, vuData, call.ram, r[4].uw[0]) = r[22].uw[0];
        r[3].ud[0] = sx(r[6].uw[0] + word(call, r[6].uw[0] + 0x28));
        word(call, call.sp() + 0xc0) = r[6].uw[0] + word(call, r[6].uw[0] + 0x10);
        word(call, call.sp() + 0xd0) = r[6].uw[0] + word(call, r[6].uw[0] + 0x18);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x30));
        r[2].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        if (sd(r[4].ud[0]) <= 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            word(call, call.sp() + 0xe0) = r[2].uw[0];
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x20));
        r[19].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        if (sd(r[2].ud[0]) <= 0)
        {
            r[18].ud[0] = 3;
            r[19] = {};
        }
        else
        {
            r[18].ud[0] = 4;
        }
        word(call, call.sp() + 0xf0) = r[6].uw[0] + word(call, r[6].uw[0] + 0x38);
        r[21].ud[0] = sx(r[3].uw[0] + 0x10);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        word(call, call.sp() + 0x100) = r[2].uw[0];
        r[16] = {};
        goto L135df4;
        for (;;)
        {
        L135b7c:
            r[20].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
            word(call, call.sp() + 0x110) = word(call, r[21].uw[0]);
            r[4].ud[0] = sx(word(call, r[21].uw[0] + 0x8));
            r[3].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 5);
            r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
            r[30].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + 0xc);
            r[6].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[6].ud[0])
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(r[30].uw[0] + 0x34);
                if (call.callGuest(8, 0x131250, 0x135bc4)) // CTextureManager::GetTextureHandle
                    return;
            L135bc4:
                r[23] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[23];
                if (call.callGuest(8, 0x131290, 0x135bdc)) // CTextureManager::GetTexture
                    return;
            L135bdc:
                sq(call.ram, (call.sp() + 0xa0), &r[2]);
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[23];
                if (call.callGuest(8, 0x131290, 0x135bf4)) // CTextureManager::GetTexture
                    return;
            L135bf4:
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[4].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                lq(call.ram, (call.sp() + 0xa0), &r[3]);
                r[5].ud[0] = dword(call, r[3].uw[0] + 0x28);
                r[6].ud[0] = DC_FIELD(CTexture, tex1, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x134dc0, 0x135c10)) // SetTEX0
                    return;
            L135c10:
                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] << 2);
                r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[5] = r[30];
                if (call.callGuest(8, 0x134d40, 0x135c28)) // SetMaterial
                    return;
            L135c28:
                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            }
            r[23].ud[0] = 0x36;
            if (r[19].ud[0] != 0)
            {
                r[23].ud[0] = 0x21;
            }
            r[24] = {};
            goto L135dd0;
            for (;;)
            {
            L135c48:
                r[4] = r[23];
                r[1].ud[0] = sd(r[20].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[20];
                }
                r[15] = {};
                word(call, r[22].uw[0] + (r[17].uw[0] << 2)) = 0;
                word(call, r[22].uw[0] + ((r[17].uw[0] + 0x1) << 2)) = 0;
                word(call, r[22].uw[0] + ((r[17].uw[0] + 0x2) << 2)) = 0;
                r[14].ud[0] = sx(r[17].uw[0] + 0x3);
                r[2].ud[0] = 0x6c000000;
                r[3].ud[0] = r[2].ud[0] | 0x8000;
                word(call, r[22].uw[0] + (r[14].uw[0] << 2)) = r[3].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x4);
                r[2].ud[0] = sx(r[17].uw[0] << 2);
                r[5].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[6] = r[21];
                r[7].ud[0] = sx(word(call, call.sp() + 0xc0));
                r[8].ud[0] = sx(word(call, call.sp() + 0xd0));
                r[9].ud[0] = sx(word(call, call.sp() + 0xe0));
                r[10] = r[19];
                r[11].ud[0] = sx(word(call, call.sp() + 0x110));
                if (call.callGuest(8, 0x135970, 0x135cd0)) // SetVuData
                    return;
            L135cd0:
                r[5].ud[0] = 4;
                r[3].ud[0] = sx(word(call, call.sp() + 0x110));
                if (r[3].ud[0] == r[5].ud[0])
                {
                    r[1].ud[0] = sd(r[23].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[18].uw[0] << 3);
                        r[21].ud[0] = sx(r[21].uw[0] - r[3].uw[0]);
                        r[20].ud[0] = sx(r[20].uw[0] + 0x2);
                    }
                }
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[18].uw[0]);
                r[21].ud[0] = sx(r[21].uw[0] + (r[3].uw[0] << 2));
                r[15].ud[0] = sx(r[15].uw[0] + r[2].uw[0]);
                r[17].ud[0] = sx(r[17].uw[0] + (r[2].uw[0] << 2));
                r[4].ud[0] = sx(r[15].uw[0] << 16);
                r[3].ud[0] = sx(r[22].uw[0] + (r[14].uw[0] << 2));
                r[2].ud[0] = sx(word(call, r[3].uw[0])) | r[4].ud[0];
                word(call, r[3].uw[0]) = r[2].uw[0];
                word(call, r[22].uw[0] + (r[17].uw[0] << 2)) = 0;
                word(call, r[22].uw[0] + ((r[17].uw[0] + 0x1) << 2)) = 0;
                r[2].ud[0] = sx(r[22].uw[0] + ((r[17].uw[0] + 0x2) << 2));
                word(call, r[2].uw[0]) = 0;
                if (r[24].ud[0] == 0)
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x14000000;
                        r[2].ud[0] = sx(r[22].uw[0] + ((r[17].uw[0] + 0x3) << 2));
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
                        word(call, call.sp() + 0xb0) = 0;
                    }
                    else
                    {
                        r[2].ud[0] = 0x14000000;
                        r[3].ud[0] = r[2].ud[0] | 0x1;
                        r[2].ud[0] = sx(r[22].uw[0] + ((r[17].uw[0] + 0x3) << 2));
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
                    }
                    r[24].ud[0] = 1;
                }
                else
                {
                    r[3].ud[0] = 0x17000000;
                    r[2].ud[0] = sx(r[22].uw[0] + ((r[17].uw[0] + 0x3) << 2));
                    word(call, r[2].uw[0]) = r[3].uw[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x4);
                }
                r[20].ud[0] = sx(r[20].uw[0] - r[23].uw[0]);
            L135dd0:
                if (sd(r[20].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x135c48))
                    return;
            }
            r[2].ud[0] = sx(call.sp() + 0x130);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(r[22].uw[0] + (r[17].uw[0] << 2));
            sq(call.ram, r[2].uw[0], &r[3]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x4);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L135df4:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(word(call, call.sp() + 0x100))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x135b7c))
                return;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 2));
        r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0x12c));
        word(call, r[2].uw[0] + 0x1c) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1c));
        call.close(0x140, saves);
    }
    DC_RESUMES(0x135aa0, 0x135bc4, 0x135bdc, 0x135bf4, 0x135c10, 0x135c28, 0x135cd0, 0x135c48, 0x135b7c);
    DC_REPLACED(0x135aa0);

    // CVisualVu1::CreateVUdataFromMDTRemake(unsigned int *, unsigned int *, int): it calls SetMaterial.
    DC_FUNCTION(0x135e50, "CreateVUdataFromMDTRemake__10CVisualVu1FPUiPUii", int, CVisualVu1_CreateVUdataFromMDTRemake, (Pointer<CVisualVu1> self, int a1, int a2, int a3))
    {
        int i = 0;
        uint32_t n = 0;
        self->vuData = a1;
        int n2 = a2 + *Pointer<uint32_t>(a2 + 40);
        int n3 = a2 + *Pointer<uint32_t>(a2 + 16);
        int n4 = *Pointer<uint32_t>(a2 + 32);
        int n5 = a2 + n4;
        int n6;
        if (n4 <= 0)
        {
            n6 = 3;
            n5 = 0;
        }
        else
            n6 = 4;
        uint32_t n7 = a2 + *Pointer<uint32_t>(a2 + 56);
        int i2 = n2 + 16;
        uint32_t n8 = *Pointer<uint32_t>(n2 + 8);
        int i3 = 0;
        int n14;
        int n15;
        int i5;
        int i6;
        int i7;
        int i8;
        int n16;
        int i9;
        for (;;)
        {
            if (i3 >= int(n8))
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int i4 = *Pointer<uint32_t>(i2 + 4);
            uint32_t n9 = *Pointer<uint32_t>(i2);
            int n10 = *Pointer<uint32_t>(i2 + 8);
            int n11 = n7 + (((n10 << 1) + n10) << 5);
            i2 += 12;
            if (n10 != -1)
            {
                int n12 = i + 16;
                i = n12 + SetMaterial(a1 + (n12 << 2), n11);
            }
            int n13 = 54;
            if (n5)
                n13 = 33;
            while (turn(i4 > 0))
            {
                n14 = n13;
                if (i4 < n13)
                    n14 = i4;
                n15 = i + 4;
                i5 = i2;
                i2 += (n14 * n6) << 2;
                i6 = a1 + (n15 << 2) + 32;
                i7 = i6 + (((n14 << 1) + n14) << 4);
                if (!n5)
                {
                    for (i8 = n14; turn(i8 > 0); i8--)
                    {
                        *Pointer<Quad>(i6) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5) << 4));
                        i6 += 16;
                        i5 += 12;
                    }
                    n16 = (n14 << 1) + n14 + 2;
                }
                else
                {
                    for (i9 = n14; turn(i9 > 0); i9--)
                    {
                        *Pointer<Quad>(i6) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5) << 4));
                        i6 += 16;
                        *Pointer<Quad>(i7) = *Pointer<Quad>(n5 + (*Pointer<uint32_t>(i5 + 12) << 4));
                        i7 += 16;
                        i5 += 16;
                    }
                    n16 = (n14 << 2) + 2;
                }
                if (n9 == 4 && n13 < i4)
                {
                    i2 -= n6 << 3;
                    i4 += 2;
                }
                n = n + n16;
                i = n15 + (n16 << 2) + 4;
                i4 -= n13;
            }
            i += 4;
            i3++;
        }
    }
    DC_REPLACED(0x135e50);

    // CVisualShadow::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_FUNCTION(0x136290, "DrawVu1__13CVisualShadowFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualShadow_DrawVu1, (Pointer<CVisualShadow> self, int a1, int a2, Pointer<MgRenderInfo> a3, int a4, int a5, int a6, int a7))
    {
        uint32_t n = a5;
        uint32_t n2 = a6;
        uint32_t n3 = a7;
        if (a3->drawMode != 2)
            return CVisualMDTVu1_DrawVu1(self, a1, a2, a3, a4, a5, a6, a7);
        int vuBuffer0 = self->vuBuffer0;
        int vuBuffer1 = self->vuBuffer1;
        int vuDataSize = self->vuDataSize;
        CDataAlloc2_1_Align64(*Pointer<uint32_t>(0x2a238c));
        int n4 = *Pointer<uint32_t>(0x2a238c);
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *Pointer<uint32_t>(n4) + (*Pointer<uint32_t>(n4 + 8) << 4), self->mdtData, a3, a2);
        CDataAlloc2_1_Alloc(*Pointer<uint32_t>(0x2a238c), createVUdataShadowCLIP);
        self->vuBuffer0 = self->vuData;
        self->vuBuffer1 = self->vuData;
        int drawVu1 = CVisualMDTVu1_DrawVu1(self, a1, a2, a3, a4, n, n2, n3);
        self->vuBuffer0 = vuBuffer0;
        self->vuBuffer1 = vuBuffer1;
        self->vuDataSize = vuDataSize;
        return drawVu1;
    }
    DC_REPLACED(0x136290);

    // CVisualShadow::CreateVUdataShadow(unsigned int *, unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x136530, "CreateVUdataShadow__13CVisualShadowFPUiPUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x136668: goto L136668;
        case 0x1365b0: goto L1365b0;
        case 0x136584: goto L136584;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 1;
        r[7] = {};
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x250ed0;
        r[8].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[8].uw[0], &r[3]);
        DC_FIELD(CVisualShadow, vuData, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[8].ud[0] = sx(r[6].uw[0] + word(call, r[6].uw[0] + 0x28));
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
        r[9].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[11].ud[0] = sx(r[8].uw[0] + 0x10);
        r[10].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        r[3] = {};
        goto L136804;
        for (;;)
        {
        L136584:
            r[12].ud[0] = sx(word(call, r[11].uw[0] + 0x4));
            r[11].ud[0] = sx(r[11].uw[0] + 0xc);
            r[13] = {};
            r[14] = {};
            r[6].ud[0] = 0x250000;
            r[6].ud[0] = 0x250ee0;
            r[8].ud[0] = sx(call.sp() + 0x40);
            lq(call.ram, r[6].uw[0], &r[6]);
            sq(call.ram, r[8].uw[0], &r[6]);
            goto L1367dc;
            for (;;)
            {
            L1365b0:
                r[8] = {};
                word(call, r[5].uw[0] + (r[7].uw[0] << 2)) = 0;
                word(call, r[5].uw[0] + ((r[7].uw[0] + 0x1) << 2)) = 0;
                word(call, r[5].uw[0] + ((r[7].uw[0] + 0x2) << 2)) = 0;
                r[6].ud[0] = sx(r[7].uw[0] + 0x3);
                r[15].ud[0] = 0x6c000000;
                r[16].ud[0] = r[15].ud[0] | 0x8000;
                word(call, r[5].uw[0] + (r[6].uw[0] << 2)) = r[16].uw[0];
                r[24].ud[0] = sx(r[7].uw[0] + 0x4);
                word(call, r[5].uw[0] + (r[24].uw[0] << 2)) = 0x8000;
                r[15].ud[0] = 0x20220000;
                r[16].ud[0] = r[15].ud[0] | 0xc000;
                word(call, r[5].uw[0] + ((r[7].uw[0] + 0x5) << 2)) = r[16].uw[0];
                r[16].ud[0] = 0x41;
                word(call, r[5].uw[0] + ((r[7].uw[0] + 0x6) << 2)) = r[16].uw[0];
                word(call, r[5].uw[0] + ((r[7].uw[0] + 0x7) << 2)) = 0;
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                r[25] = r[11];
                r[15].ud[0] = sx(r[7].uw[0] << 2);
                r[31].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
                r[15] = {};
                goto L1366d0;
            L136668:
                r[17].ud[0] = sx(call.sp() + 0x40);
                lq(call.ram, r[17].uw[0], &r[16]);
                sq(call.ram, r[31].uw[0], &r[16]);
                lq(call.ram, r[17].uw[0], &r[16]);
                sq(call.ram, (r[31].uw[0] + 0x10), &r[16]);
                lq(call.ram, r[17].uw[0], &r[16]);
                sq(call.ram, (r[31].uw[0] + 0x20), &r[16]);
                r[16].ud[0] = sx(r[9].uw[0] + (word(call, r[25].uw[0]) << 4));
                lq(call.ram, r[16].uw[0], &r[16]);
                sq(call.ram, (r[31].uw[0] + 0x30), &r[16]);
                r[16].ud[0] = sx(r[9].uw[0] + (word(call, r[25].uw[0] + 0xc) << 4));
                lq(call.ram, r[16].uw[0], &r[16]);
                sq(call.ram, (r[31].uw[0] + 0x40), &r[16]);
                r[16].ud[0] = sx(r[9].uw[0] + (word(call, r[25].uw[0] + 0x18) << 4));
                lq(call.ram, r[16].uw[0], &r[16]);
                sq(call.ram, (r[31].uw[0] + 0x50), &r[16]);
                r[31].ud[0] = sx(r[31].uw[0] + 0x60);
                r[25].ud[0] = sx(r[25].uw[0] + 0x24);
                r[15].ud[0] = sx(r[15].uw[0] + 0x1);
                r[14].ud[0] = sx(r[14].uw[0] + 0x3);
            L1366d0:
                r[1].ud[0] = sd(r[15].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sd(r[14].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
                    if (r[16].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x136668))
                            return;
                        goto L136668;
                    }
                }
                r[31].ud[0] = sx((r[15].uw[0] << 1) + r[15].uw[0]);
                r[7].ud[0] = sx(r[7].uw[0] + (r[31].uw[0] << 3));
                r[11].ud[0] = sx(r[11].uw[0] + (((r[15].uw[0] << 3) + r[15].uw[0]) << 2));
                r[25].ud[0] = sx(r[5].uw[0] + (r[24].uw[0] << 2));
                r[24].ud[0] = sx(word(call, r[25].uw[0]));
                r[15].ud[0] = r[24].ud[0] | r[15].ud[0];
                word(call, r[25].uw[0]) = r[15].uw[0];
                r[15].ud[0] = sx((r[8].uw[0] + (r[31].uw[0] << 1)) << 16);
                r[8].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] << 2));
                r[6].ud[0] = sx(word(call, r[8].uw[0])) | r[15].ud[0];
                word(call, r[8].uw[0]) = r[6].uw[0];
                word(call, r[5].uw[0] + (r[7].uw[0] << 2)) = 0;
                word(call, r[5].uw[0] + ((r[7].uw[0] + 0x1) << 2)) = 0;
                r[6].ud[0] = sx(r[5].uw[0] + ((r[7].uw[0] + 0x2) << 2));
                word(call, r[6].uw[0]) = 0;
                if (r[13].ud[0] == 0)
                {
                    if (r[2].ud[0] != 0)
                    {
                        r[6].ud[0] = 0x14000000;
                        r[2].ud[0] = sx(r[5].uw[0] + ((r[7].uw[0] + 0x3) << 2));
                        word(call, r[2].uw[0]) = r[6].uw[0];
                        r[7].ud[0] = sx(r[7].uw[0] + 0x4);
                        r[2] = {};
                    }
                    else
                    {
                        r[6].ud[0] = 0x14000000;
                        r[8].ud[0] = r[6].ud[0] | 0x1;
                        r[6].ud[0] = sx(r[5].uw[0] + ((r[7].uw[0] + 0x3) << 2));
                        word(call, r[6].uw[0]) = r[8].uw[0];
                        r[7].ud[0] = sx(r[7].uw[0] + 0x4);
                    }
                    r[13].ud[0] = 1;
                }
                else
                {
                    r[8].ud[0] = 0x17000000;
                    r[6].ud[0] = sx(r[5].uw[0] + ((r[7].uw[0] + 0x3) << 2));
                    word(call, r[6].uw[0]) = r[8].uw[0];
                    r[7].ud[0] = sx(r[7].uw[0] + 0x4);
                }
            L1367dc:
                r[6].ud[0] = sd(r[14].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
                if (r[6].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1365b0))
                    return;
            }
            r[6].ud[0] = sx(call.sp() + 0x30);
            lq(call.ram, r[6].uw[0], &r[8]);
            r[6].ud[0] = sx(r[5].uw[0] + (r[7].uw[0] << 2));
            sq(call.ram, r[6].uw[0], &r[8]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x4);
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L136804:
            r[6].ud[0] = sd(r[3].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
            if (r[6].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x136584))
                return;
        }
        DC_FIELD(CVisualShadow, vuDataSize, call.ram, r[4].uw[0]) = static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 2);
        r[2].ud[0] = sx(DC_FIELD(CVisualShadow, vuDataSize, call.ram, r[4].uw[0]));
        call.close(0x50, saves);
    }
    DC_RESUMES(0x136530, 0x136668, 0x1365b0, 0x136584);
    DC_REPLACED(0x136530);
}
