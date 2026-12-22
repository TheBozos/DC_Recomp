// CVisualMDTVu1::DrawVu1: a model's draw packet for VU1 (its matrices, its render info, the program;
// CVisualVu1::DrawVu1 builds the rest). The port draws the models natively from their MDT data (VU1 runs nothing);
// these build the same packet bytes the original writes in RAM.
#include "dc/decomp/ps2float.h"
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

    // int CVisualMDTVu1::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built at a buffer.
    DC_FUNCTION(0x1360e0, "DrawVu1__13CVisualMDTVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu1, (Pointer<CVisualMDTVu1> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40);
        if (self->allocEachDraw)
            self->vuData = CDataAlloc2_1_Alloc64(*ActiveData, self->vuDataSize);
        int drawVu12 = CVisualVu1_DrawVu12(self, a1, a2, a3, a4, a5, a6, a7);
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40);
        return drawVu12;
    }

    // int CVisualMDTVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built in a VIF1 packet.
    DC_FUNCTION(0x136200, "DrawVu1__13CVisualMDTVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu12, (Pointer<CVisualMDTVu1> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40);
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
        int n3 = a0 * 3 + 2;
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
        return CVisualVu1_CreateVUdataFromMDTRemake(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40), mdtData, 1);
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
        CDataAlloc2_1_Align64(*ActiveData);
        int n4 = *ActiveData;
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *Pointer<uint32_t>(n4) + (*Pointer<uint32_t>(n4 + 8) << 4), self->mdtData, a3, a2);
        CDataAlloc2_1_Alloc(*ActiveData, createVUdataShadowCLIP);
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
        return CVisualShadow_CreateVUdataShadow(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40), mdtData);
    }

    // CVisualShadow::CreateVUdataShadowCLIP(unsigned int *, unsigned int *, RenderInfo *, float (*)[4]): it calls
    // sceVu0TransposeMatrix, sceVu0ApplyMatrix, MulMatrix, sceVu0Normalize, sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0DropShadowMatrix, sceVu0CopyMatrix and others.
    DC_FUNCTION(0x136890, "CreateVUdataShadowCLIP__13CVisualShadowFPUiPUiP10RenderInfoPA4_f", int, CVisualShadow_CreateVUdataShadowCLIP, (int self, int a1, int a2, Pointer<MgRenderInfo> a3, int a4))
    {
        Frame<0x560> frame;
        Pointer<FMatrix> matrix(frame + 0x1c0);
        Pointer<FMatrix> matrix2(frame + 0x200);
        Pointer<FVector> vector(frame + 0x240);
        Pointer<FVector> vector2(frame + 0x250);
        Pointer<FVector> vector3(frame + 0x260);
        Pointer<FMatrix> matrix3(frame + 0x270);
        Pointer<FMatrix> matrix4(frame + 0x2b0);
        Pointer<FMatrix> matrix5(frame + 0x2f0);
        Pointer<FMatrix> matrix6(frame + 0x330);
        Pointer<FMatrix> matrix7(frame + 0x370);
        Pointer<FVector> vector4(frame + 0x3b0);
        Pointer<FVector> vector5(frame + 0x3c0);
        Pointer<FVector> vector6(frame + 0x3d0);
        Pointer<FVector> vector7(frame + 0x3e0);
        Pointer<FVector> vector8(frame + 0x3f0);
        Pointer<FVector> vector9(frame + 0x400);
        Pointer<Quad> values(frame + 0x410);
        Pointer<uint32_t> values2(frame + 0x420);
        Pointer<FVector> vector10(frame + 0x430);
        Pointer<FVector> vector11(frame + 0x440);
        Pointer<FVector> vector12(frame + 0x450);
        Pointer<FMatrix> matrix8(frame + 0x460);
        Pointer<FVector> vector13(frame + 0x470);
        Pointer<FVector> vector14(frame + 0x480);
        Pointer<FVector> vector15(frame + 0x490);
        Pointer<FVector> vector16(frame + 0x4a0);
        Pointer<FVector> vector17(frame + 0x4b0);
        Pointer<FVector> vector18(frame + 0x4c0);
        Pointer<FVector> vector19(frame + 0x4d0);
        Pointer<FVector> vector20(frame + 0x4e0);
        Pointer<FMatrix> matrix9(frame + 0x4f0);
        Pointer<FVector> vector21(frame + 0x530);
        Pointer<FVector> vector22(frame + 0x540);
        Pointer<uint32_t> values3(frame + 0x550);
        int n;
        if (!a2)
            n = 0;
        else
        {
            *vector2 = {a3->lightDir00, a3->lightDir10, a3->lightDir20, 0.0f};
            sceVu0TransposeMatrix(matrix5, a4);
            sceVu0ApplyMatrix(vector, matrix5, vector2);
            MulMatrix(matrix6, AddressOf(a3, gap004[12]), a4);
            sceVu0ApplyMatrix(vector3, AddressOf(a3, gap004[12]), vector2);
            MulMatrix(matrix4, AddressOf(a3, gap230[0]), matrix6);
            sceVu0Normalize(vector3, vector3);
            sceVu0CopyVector(vector4, AddressOf(a3, gap2B0[0]));
            sceVu0CopyVector(vector5, AddressOf(a3, gap2B0[16]));
            *vector6 = {a3->lightDir00, a3->lightDir10, a3->lightDir20, 0.0f};
            Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector5, vector4);
            if (0.0f == sceVu0InnerProduct2)
            {
                vector4->x -= 0.1f * vector5->x;
                vector4->y -= 0.1f * vector5->y;
                vector4->z -= 0.1f * vector5->z;
                sceVu0InnerProduct2 = 1.0f;
            }
            Float f2 = 1.0f / sceVu0InnerProduct2;
            Float f3 = vector5->x * f2;
            Float f4 = vector5->y * f2;
            Float f5 = vector5->z * f2;
            sceVu0Normalize(vector6, vector6);
            sceVu0DropShadowMatrix(matrix3, vector6, 0, f3, f4, f5);
            MulMatrix(matrix3, matrix3, a4);
            MulMatrix(matrix7, AddressOf(a3, gap004[12]), matrix3);
            MulMatrix(matrix3, AddressOf(a3, gap230[0]), matrix7);
            MulMatrix(matrix, AddressOf(a3, gap004[12]), a4);
            copyBytes(vector8, 0x250ef0, 32);
            vector9->z = a3->nearDist;
            Float f6 = 1.0f / sceVu0InnerProduct(vector8, vector9);
            Float f7 = vector8->x * f6;
            Float f8 = vector8->y * f6;
            Float f9 = vector8->z * f6;
            sceVu0Normalize(vector7, vector3);
            sceVu0DropShadowMatrix(matrix2, vector7, 0, f7, f8, f9);
            sceVu0CopyMatrix(matrix, AddressOf(a3, gap230[0]));
            uint32_t n2 = 1;
            int i = 0;
            copyBytes(values, 0x250f10, 16);
            *Pointer<uint32_t>(self + 24) = a1;
            uint32_t n3 = a2 + *Pointer<uint32_t>(a2 + 40);
            int n4 = a2 + *Pointer<uint32_t>(a2 + 16);
            uint32_t n5 = *Pointer<uint32_t>(n3 + 8);
            uint32_t n6 = (*Pointer<uint32_t>(a2 + 12) << 4) + 0x70000000;
            for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(a2 + 12)); i2++)
            {
                int n7 = i2 << 4;
                int n8 = n4 + n7;
                sceVu0ApplyMatrix(n7 + 0x70000000, matrix6, n8);
                sceVu0ApplyMatrix(n6 + n7, matrix7, n8);
            }
            for (int i2 = 0; turn(i2 < 2); i2++)
            {
                *Pointer<uint32_t>(a1 + i * 4) = 0;
                *Pointer<uint32_t>(a1 + ((i + 1) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 2) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 3) << 2)) = 0x50000002;
                *Pointer<uint32_t>(a1 + ((i + 4) << 2)) = 32769;
                *Pointer<uint32_t>(a1 + ((i + 5) << 2)) = 0x102e8000;
                *Pointer<uint32_t>(a1 + ((i + 6) << 2)) = 14;
                *Pointer<uint32_t>(a1 + ((i + 7) << 2)) = 0;
                if (!i2)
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
                int i3 = n3 + 16;
                for (uint32_t n7 = 0; turn(int(n7) < int(n5)); n7++)
                {
                    uint32_t n8 = *Pointer<uint32_t>(i3 + 4);
                    i3 += 12;
                    uint32_t n9 = 0;
                    uint32_t n10 = 0;
                    copyBytes(values2, 0x250f20, 16);
                    while (turn(int(n10) < int(n8)))
                    {
                        *Pointer<uint32_t>(a1 + i * 4) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 1) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 2) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 3) << 2)) = 0x6c008000;
                        *Pointer<uint32_t>(a1 + ((i + 4) << 2)) = 32768;
                        *Pointer<uint32_t>(a1 + ((i + 5) << 2)) = 0x2022c000;
                        *Pointer<uint32_t>(a1 + ((i + 6) << 2)) = 65;
                        *Pointer<uint32_t>(a1 + ((i + 7) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 8) << 2)) = i2 != 0;
                        *Pointer<uint32_t>(a1 + ((i + 9) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 10) << 2)) = 0;
                        *Pointer<uint32_t>(a1 + ((i + 11) << 2)) = 0;
                        int n11 = i + 12;
                        int i4 = a1 + (n11 << 2);
                        int i5 = 0;
                        uint32_t n12 = 0;
                        while (turn(int(n12) < 12 && int(n10) < int(n8)))
                        {
                            int n13 = *Pointer<uint32_t>(i3);
                            int n14 = *Pointer<uint32_t>(i3 + 12);
                            uint32_t n15 = *Pointer<uint32_t>(i3 + 24);
                            values2[0] = *Pointer<uint32_t>(i3 + 8);
                            values2[1] = *Pointer<uint32_t>(i3 + 20);
                            values2[2] = *Pointer<uint32_t>(i3 + 32);
                            *Pointer<Quad>(i4 + 16) = *Pointer<Quad>(n4 + n13 * 16);
                            *Pointer<Quad>(i4 + 32) = *Pointer<Quad>(n4 + n14 * 16);
                            *Pointer<Quad>(i4 + 48) = *Pointer<Quad>(n4 + n15 * 16);
                            sceVu0SubVector(vector11, i4 + 32, i4 + 16);
                            sceVu0SubVector(vector12, i4 + 48, i4 + 16);
                            sceVu0OuterProduct(vector10, vector11, vector12);
                            if (sceVu0InnerProduct(vector10, vector) <= 0.0f)
                            {
                                *Pointer<Quad>(i4 + 64) = *Pointer<Quad>(n4 + n15 * 16);
                                i5++;
                                *Pointer<Quad>(i4) = *Pointer<Quad>(values2.address);
                                *matrix8.as<Quad>() = *Pointer<Quad>(n13 * 16 + 0x70000000);
                                *vector13 = *Pointer<FVector>(n14 * 16 + 0x70000000);
                                *vector14 = *Pointer<FVector>(n15 * 16 + 0x70000000);
                                *vector15 = *Pointer<FVector>(n13 * 16 + 0x70000000);
                                *matrix9.as<Quad>() = *Pointer<Quad>(n6 + n13 * 16);
                                *Pointer<Quad>(frame + 0x500) = *Pointer<Quad>(n6 + n14 * 16);
                                *Pointer<Quad>(frame + 0x510) = *Pointer<Quad>(n6 + n15 * 16);
                                *Pointer<Quad>(frame + 0x520) = *Pointer<Quad>(n6 + n13 * 16);
                                uint32_t scissior2 = scissior(vector16, matrix8, matrix9, a3->nearDist);
                                sceVu0SubVector(vector21, vector17, vector16);
                                sceVu0SubVector(vector22, vector18, vector16);
                                sceVu0ApplyMatrix(matrix8, matrix, vector16);
                                sceVu0ApplyMatrix(vector13, matrix, vector17);
                                sceVu0ApplyMatrix(vector14, matrix, vector18);
                                sceVu0ApplyMatrix(vector15, matrix, vector19);
                                sceVu0ApplyMatrix(vector16, matrix, vector20);
                                copyBytes(values3, 0x250f30, 16);
                                int n16 = scissior2;
                                values3[0] = n16;
                                if (n16 >= 5)
                                {
                                    values3[0] = 4;
                                    values3[1] = 3;
                                }
                                if (i2)
                                {
                                    values3[0] = 0;
                                    values3[1] = 0;
                                }
                                *Pointer<Quad>(i4 + 80) = *Pointer<Quad>(values3.address);
                                if (!i2)
                                {
                                    *Pointer<Quad>(i4 + 96) = *vector16.as<Quad>();
                                    *Pointer<Quad>(i4 + 112) = *vector15.as<Quad>();
                                    *Pointer<Quad>(i4 + 128) = *vector14.as<Quad>();
                                    *Pointer<Quad>(i4 + 144) = *vector13.as<Quad>();
                                    *Pointer<Quad>(i4 + 160) = *matrix8.as<Quad>();
                                    i4 += 176;
                                }
                                else
                                {
                                    *Pointer<Quad>(i4 + 96) = *matrix8.as<Quad>();
                                    *Pointer<Quad>(i4 + 112) = *matrix8.as<Quad>();
                                    *Pointer<Quad>(i4 + 128) = *matrix8.as<Quad>();
                                    *Pointer<Quad>(i4 + 144) = *matrix8.as<Quad>();
                                    *Pointer<Quad>(i4 + 160) = *matrix8.as<Quad>();
                                    i4 += 176;
                                }
                            }
                            n12++;
                            n10 += 3;
                            i3 += 36;
                        }
                        if (i5 > 0)
                        {
                            *Pointer<uint32_t>(a1 + ((i + 4) << 2)) |= i5;
                            *Pointer<uint32_t>(a1 + ((i + 3) << 2)) |= (i5 * 11 + 2) << 16;
                            *Pointer<uint32_t>(a1 + ((n11 + i5 * 44) << 2)) = 0;
                            *Pointer<uint32_t>(a1 + ((n11 + i5 * 44 + 1) << 2)) = 0;
                            *Pointer<uint32_t>(a1 + ((n11 + i5 * 44 + 2) << 2)) = 0;
                            if (!n9)
                            {
                                if (n2)
                                {
                                    *Pointer<uint32_t>(a1 + ((n11 + i5 * 44 + 3) << 2)) = 0x14000000;
                                    i = n11 + i5 * 44 + 4;
                                    n2 = 0;
                                }
                                else
                                {
                                    *Pointer<uint32_t>(a1 + ((n11 + i5 * 44 + 3) << 2)) = 0x14000001;
                                    i = n11 + i5 * 44 + 4;
                                }
                                n9 = 1;
                            }
                            else
                            {
                                *Pointer<uint32_t>(a1 + ((n11 + i5 * 44 + 3) << 2)) = 0x17000000;
                                i = n11 + i5 * 44 + 4;
                            }
                        }
                        else
                            i = n11 - 12;
                    }
                    *Pointer<Quad>(a1 + i * 4) = values[0];
                    i += 4;
                }
            }
            *Pointer<uint32_t>(self + 28) = i >> 2;
            n = *Pointer<uint32_t>(self + 28);
        }
        return n;
    }

    // CVisualVu1::CreateVUdataFromMDT(unsigned int *, unsigned int *, int, int): it calls
    // CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0, SetMaterial, SetVuData.
    DC_FUNCTION(0x135aa0, "CreateVUdataFromMDT__10CVisualVu1FPUiPUiii", int, CVisualVu1_CreateVUdataFromMDT, (Pointer<CVisualVu1> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x140> frame;
        Pointer<Quad> values(frame + 0x130);
        uint32_t n = 1;
        int i = 0;
        copyBytes(values, 0x250ec0, 16);
        self->vuData = a1;
        int n2 = a2 + *Pointer<uint32_t>(a2 + 40);
        uint32_t n3 = a2 + *Pointer<uint32_t>(a2 + 16);
        uint32_t n4 = a2 + *Pointer<uint32_t>(a2 + 24);
        int n5 = *Pointer<uint32_t>(a2 + 48);
        uint32_t n6 = a2 + n5;
        if (n5 <= 0)
            n6 = n3;
        int n7 = *Pointer<uint32_t>(a2 + 32);
        int n8 = a2 + n7;
        int n9;
        if (n7 <= 0)
        {
            n9 = 3;
            n8 = 0;
        }
        else
            n9 = 4;
        uint32_t n10 = a2 + *Pointer<uint32_t>(a2 + 56);
        int i2 = n2 + 16;
        uint32_t n11 = *Pointer<uint32_t>(n2 + 8);
        int i3 = 0;
        for (;;)
        {
            if (i3 >= int(n11))
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int i4 = *Pointer<uint32_t>(i2 + 4);
            uint32_t n12 = *Pointer<uint32_t>(i2);
            int n13 = *Pointer<uint32_t>(i2 + 8);
            int n14 = n10 + n13 * 96;
            i2 += 12;
            if (n13 != -1)
            {
                int textureHandle = CTextureManager_GetTextureHandle(TexManager, n14 + 52, -1);
                int texture = CTextureManager_GetTexture(TexManager, textureHandle);
                Pointer<CTexture> texture2(CTextureManager_GetTexture(TexManager, textureHandle));
                int n15 = i + SetTEX0(a1 + (i << 2), *Pointer<uint64_t>(texture + 40), texture2->tex1);
                i = n15 + SetMaterial(a1 + (n15 << 2), n14);
            }
            int n15 = 54;
            if (n8)
                n15 = 33;
            int n16 = 0;
            while (turn(i4 > 0))
            {
                int n17 = n15;
                if (i4 < n15)
                    n17 = i4;
                *Pointer<uint32_t>(a1 + i * 4) = 0;
                *Pointer<uint32_t>(a1 + ((i + 1) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 2) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 3) << 2)) = 0x6c008000;
                int setVuData = SetVuData(n17, a1 + ((i + 4) << 2), i2, n3, n4, n6, n8, n12);
                if (n12 == 4 && n15 < i4)
                {
                    i2 -= n9 << 3;
                    i4 += 2;
                }
                i2 += (n17 * n9) << 2;
                *Pointer<uint32_t>(a1 + ((i + 3) << 2)) |= setVuData << 16;
                *Pointer<uint32_t>(a1 + ((i + 4 + setVuData * 4) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 4 + setVuData * 4 + 1) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 4 + setVuData * 4 + 2) << 2)) = 0;
                if (!n16)
                {
                    if (n)
                    {
                        *Pointer<uint32_t>(a1 + ((i + 4 + setVuData * 4 + 3) << 2)) = 0x14000000;
                        i = i + 4 + setVuData * 4 + 4;
                        n = 0;
                    }
                    else
                    {
                        *Pointer<uint32_t>(a1 + ((i + 4 + setVuData * 4 + 3) << 2)) = 0x14000001;
                        i = i + 4 + setVuData * 4 + 4;
                    }
                    n16 = 1;
                }
                else
                {
                    *Pointer<uint32_t>(a1 + ((i + 4 + setVuData * 4 + 3) << 2)) = 0x17000000;
                    i = i + 4 + setVuData * 4 + 4;
                }
                i4 -= n15;
            }
            *Pointer<Quad>(a1 + i * 4) = values[0];
            i += 4;
            i3++;
        }
    }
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
        int n9;
        for (;;)
        {
            if (i3 >= int(n8))
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int i4 = *Pointer<uint32_t>(i2 + 4);
            uint32_t n10 = *Pointer<uint32_t>(i2);
            int n11 = *Pointer<uint32_t>(i2 + 8);
            int n12 = n7 + n11 * 96;
            i2 += 12;
            if (n11 != -1)
            {
                int n13 = i + 16;
                i = n13 + SetMaterial(a1 + (n13 << 2), n12);
            }
            int n13 = 54;
            if (n5)
                n13 = 33;
            while (turn(i4 > 0))
            {
                int n14 = n13;
                if (i4 < n13)
                    n14 = i4;
                int n15 = i + 4;
                int i5 = i2;
                i2 += (n14 * n6) << 2;
                int i6 = a1 + (n15 << 2) + 32;
                int i7 = i6 + n14 * 48;
                if (!n5)
                {
                    for (int i8 = n14; turn(i8 > 0); i8--)
                    {
                        *Pointer<Quad>(i6) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5) << 4));
                        i6 += 16;
                        i5 += 12;
                    }
                    n9 = n14 * 3 + 2;
                }
                else
                {
                    for (int i8 = n14; turn(i8 > 0); i8--)
                    {
                        *Pointer<Quad>(i6) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5) << 4));
                        i6 += 16;
                        *Pointer<Quad>(i7) = *Pointer<Quad>(n5 + (*Pointer<uint32_t>(i5 + 12) << 4));
                        i7 += 16;
                        i5 += 16;
                    }
                    n9 = (n14 << 2) + 2;
                }
                if (n10 == 4 && n13 < i4)
                {
                    i2 -= n6 << 3;
                    i4 += 2;
                }
                n = n + n9;
                i = n15 + (n9 << 2) + 4;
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
        CDataAlloc2_1_Align64(*ActiveData);
        int n4 = *ActiveData;
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *Pointer<uint32_t>(n4) + (*Pointer<uint32_t>(n4 + 8) << 4), self->mdtData, a3, a2);
        CDataAlloc2_1_Alloc(*ActiveData, createVUdataShadowCLIP);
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
    DC_FUNCTION(0x136530, "CreateVUdataShadow__13CVisualShadowFPUiPUi", int, CVisualShadow_CreateVUdataShadow, (Pointer<CVisualShadow> self, int a1, int a2))
    {
        Frame<0x50> frame;
        Pointer<Quad> values(frame + 0x30);
        Pointer<Quad> values2(frame + 0x40);
        int n = 1;
        int i = 0;
        copyBytes(values, 0x250ed0, 16);
        self->vuData = a1;
        int n2 = a2 + *Pointer<uint32_t>(a2 + 40);
        int n3 = a2 + *Pointer<uint32_t>(a2 + 16);
        int i2 = n2 + 16;
        int n4 = *Pointer<uint32_t>(n2 + 8);
        int i3 = 0;
        for (;;)
        {
            if (i3 >= n4)
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int n5 = *Pointer<uint32_t>(i2 + 4);
            i2 += 12;
            int n6 = 0;
            int i4 = 0;
            copyBytes(values2, 0x250ee0, 16);
            while (turn(i4 < n5))
            {
                *Pointer<uint32_t>(a1 + i * 4) = 0;
                *Pointer<uint32_t>(a1 + ((i + 1) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 2) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 3) << 2)) = 0x6c008000;
                *Pointer<uint32_t>(a1 + ((i + 4) << 2)) = 32768;
                *Pointer<uint32_t>(a1 + ((i + 5) << 2)) = 0x2022c000;
                *Pointer<uint32_t>(a1 + ((i + 6) << 2)) = 65;
                *Pointer<uint32_t>(a1 + ((i + 7) << 2)) = 0;
                int i5 = i2;
                int i6 = a1 + ((i + 8) << 2);
                int i7 = 0;
                while (turn(i7 < 10 && i4 < n5))
                {
                    *Pointer<Quad>(i6) = values2[0];
                    *Pointer<Quad>(i6 + 16) = values2[0];
                    *Pointer<Quad>(i6 + 32) = values2[0];
                    *Pointer<Quad>(i6 + 48) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5) << 4));
                    *Pointer<Quad>(i6 + 64) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5 + 12) << 4));
                    *Pointer<Quad>(i6 + 80) = *Pointer<Quad>(n3 + (*Pointer<uint32_t>(i5 + 24) << 4));
                    i6 += 96;
                    i5 += 36;
                    i7++;
                    i4 += 3;
                }
                i2 += i7 * 36;
                *Pointer<uint32_t>(a1 + ((i + 4) << 2)) |= i7;
                *Pointer<uint32_t>(a1 + ((i + 3) << 2)) |= (i7 * 6 + 1) << 16;
                *Pointer<uint32_t>(a1 + ((i + 8 + i7 * 24) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 8 + i7 * 24 + 1) << 2)) = 0;
                *Pointer<uint32_t>(a1 + ((i + 8 + i7 * 24 + 2) << 2)) = 0;
                if (!n6)
                {
                    if (n)
                    {
                        *Pointer<uint32_t>(a1 + ((i + 8 + i7 * 24 + 3) << 2)) = 0x14000000;
                        i = i + 8 + i7 * 24 + 4;
                        n = 0;
                    }
                    else
                    {
                        *Pointer<uint32_t>(a1 + ((i + 8 + i7 * 24 + 3) << 2)) = 0x14000001;
                        i = i + 8 + i7 * 24 + 4;
                    }
                    n6 = 1;
                }
                else
                {
                    *Pointer<uint32_t>(a1 + ((i + 8 + i7 * 24 + 3) << 2)) = 0x17000000;
                    i = i + 8 + i7 * 24 + 4;
                }
            }
            *Pointer<Quad>(a1 + i * 4) = values[0];
            i += 4;
            i3++;
        }
    }
    DC_REPLACED(0x136530);
}
