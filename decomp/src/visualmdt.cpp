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
    DC_FUNCTION(0x1360e0, "DrawVu1__13CVisualMDTVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu1, (Pointer<CVisualMDTVu1> self, Pointer<int> current, Pointer<FMatrix> matrix, int mgRenderInfo2, int a4, int a5, int a6, int a7))
    {
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40);
        if (self->allocEachDraw)
            self->vuData = CDataAlloc2_1_Alloc64(*ActiveData, self->vuDataSize).address;
        int drawVu = CVisualVu1_DrawVu12(self, current, matrix, mgRenderInfo2, a4, a5, a6, a7);
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40);
        return drawVu;
    }

    // int CVisualMDTVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built in a VIF1 packet.
    DC_FUNCTION(0x136200, "DrawVu1__13CVisualMDTVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu12, (Pointer<CVisualMDTVu1> self, int vif1Packet, Pointer<FMatrix> matrix, int mgRenderInfo2, int a4, int a5, int a6, int a7))
    {
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40);
        return CVisualVu1_DrawVu1(self, vif1Packet, matrix, mgRenderInfo2, a4, a5, a6, a7);
    }

    // SetVuData(int, P *, unsigned int, P *, P, P, i): a leaf (no calls).
    DC_FUNCTION(0x135970, "SetVuData__FiP1PUiP1P1P1P1i", int, SetVuData, (int a0, Pointer<int> out, Pointer<int> a2, int a3, int a4, int a5, int a6, int a7))
    {
        *out = a0 | 32768;
        Pointer<int> words;
        if (a7 != 4)
        {
            out[1] = 0x302dc000;
            words = out + 2;
        }
        else
        {
            out[1] = 0x302e4000;
            words = out + 2;
        }
        *words = 1042;
        words[1] = 0;
        words[2] = a0;
        words[3] = a7;
        if (a6)
            words[4] = 256;
        else
            words[4] = 0;
        int i = int((out + 8).address);
        int n = a0 << 4;
        int i2 = i + n;
        int i3 = i2 + n;
        int i4 = i3 + n;
        for (int i5 = a0; turn(i5 > 0); i5--)
        {
            *Pointer<Quad>(i) = *Pointer<Quad>(a3 + (*a2 << 4));
            i += 16;
            *Pointer<Quad>(i2) = *Pointer<Quad>(a4 + (a2[1] << 4));
            i2 += 16;
            *Pointer<Quad>(i3) = *Pointer<Quad>(a5 + (a2[2] << 4));
            i3 += 16;
            a2 += 3;
            if (a6)
            {
                *Pointer<Quad>(i4) = *Pointer<Quad>(a6 + (*a2 << 4));
                i4 += 16;
                a2++;
            }
        }
        int n2 = a0 * 3 + 2;
        if (a6)
            return (a0 << 2) + 2;
        return n2;
    }

    // CVisualMDTVu1::RemakeData(unsigned int *): it calls CVisualVu1::CreateVUdataFromMDTRemake.
    DC_FUNCTION(0x136240, "RemakeData__13CVisualMDTVu1FPUi", int, CVisualMDTVu1_RemakeData, (Pointer<CVisualMDTVu1> self, Pointer<int> a1))
    {
        int mdtData = self->mdtData.address;
        if (!mdtData)
            return 0;
        return CVisualVu1_CreateVUdataFromMDTRemake(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40), mdtData, 1);
    }

    // CVisualShadow::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_FUNCTION(0x1363e0, "DrawVu1__13CVisualShadowFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualShadow_DrawVu12, (Pointer<CVisualShadow> self, int vif1Packet, Pointer<FMatrix> matrix, Pointer<MgRenderInfo> mgRenderInfo2, int a4, int a5, int a6, int a7))
    {
        uint32_t n = a5;
        uint32_t n2 = a6;
        uint32_t n3 = a7;
        if (mgRenderInfo2->drawMode != 2)
            return CVisualMDTVu1_DrawVu12(self, vif1Packet, matrix, mgRenderInfo2, a4, a5, a6, a7);
        int vuBuffer0 = self->vuBuffer0;
        int vuBuffer1 = self->vuBuffer1;
        int vuDataSize = self->vuDataSize;
        CDataAlloc2_1_Align64(*ActiveData);
        Pointer<int> words(*ActiveData);
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *words + (words[2] << 4), self->mdtData, mgRenderInfo2, matrix);
        CDataAlloc2_1_Alloc(*ActiveData, createVUdataShadowCLIP);
        self->vuBuffer0 = self->vuData.address;
        self->vuBuffer1 = self->vuData.address;
        int drawVu = CVisualMDTVu1_DrawVu12(self, vif1Packet, matrix, mgRenderInfo2, a4, n, n2, n3);
        self->vuBuffer0 = vuBuffer0;
        self->vuBuffer1 = vuBuffer1;
        self->vuDataSize = vuDataSize;
        return drawVu;
    }

    // CVisualShadow::RemakeData(unsigned int *): it calls CVisualShadow::CreateVUdataShadow.
    DC_FUNCTION(0x136840, "RemakeData__13CVisualShadowFPUi", int, CVisualShadow_RemakeData, (Pointer<CVisualShadow> self, Pointer<int> a1))
    {
        int mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        return CVisualShadow_CreateVUdataShadow(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 40), mdtData);
    }

    // CVisualShadow::CreateVUdataShadowCLIP(unsigned int *, unsigned int *, RenderInfo *, float (*)[4]): it calls
    // sceVu0TransposeMatrix, sceVu0ApplyMatrix, MulMatrix, sceVu0Normalize, sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0DropShadowMatrix, sceVu0CopyMatrix and others.
    DC_FUNCTION(0x136890, "CreateVUdataShadowCLIP__13CVisualShadowFPUiPUiP10RenderInfoPA4_f", int, CVisualShadow_CreateVUdataShadowCLIP, (Pointer<CVisualShadow> self, Pointer<int> vuData, Pointer<int> mdtData, Pointer<MgRenderInfo> mgRenderInfo2, Pointer<FMatrix> matrix))
    {
        Frame<0x560> frame;
        Pointer<FMatrix> matrix2(frame + 0x1c0);
        Pointer<FMatrix> matrix3(frame + 0x200);
        Pointer<FVector> vector(frame + 0x240);
        Pointer<FVector> vector2(frame + 0x250);
        Pointer<FVector> direction(frame + 0x260);
        Pointer<FMatrix> matrix4(frame + 0x270);
        Pointer<FMatrix> matrix5(frame + 0x2b0);
        Pointer<FMatrix> matrix6(frame + 0x2f0);
        Pointer<FMatrix> matrix7(frame + 0x330);
        Pointer<FMatrix> matrix8(frame + 0x370);
        Pointer<FVector> vector3(frame + 0x3b0);
        Pointer<FVector> vector4(frame + 0x3c0);
        Pointer<FVector> direction2(frame + 0x3d0);
        Pointer<FVector> direction3(frame + 0x3e0);
        Pointer<FVector> vector5(frame + 0x3f0);
        Pointer<FVector> vector6(frame + 0x400);
        Pointer<Quad> values(frame + 0x410);
        Pointer<uint32_t> values2(frame + 0x420);
        Pointer<FVector> normal(frame + 0x430);
        Pointer<FVector> delta(frame + 0x440);
        Pointer<FVector> delta2(frame + 0x450);
        Pointer<FMatrix> matrix9(frame + 0x460);
        Pointer<FVector> vector7(frame + 0x470);
        Pointer<FVector> vector8(frame + 0x480);
        Pointer<FVector> vector9(frame + 0x490);
        Pointer<FVector> matrix10(frame + 0x4a0);
        Pointer<FVector> vector10(frame + 0x4b0);
        Pointer<FVector> vector11(frame + 0x4c0);
        Pointer<FVector> vector12(frame + 0x4d0);
        Pointer<FVector> vector13(frame + 0x4e0);
        Pointer<FMatrix> matrix11(frame + 0x4f0);
        Pointer<FVector> delta3(frame + 0x530);
        Pointer<FVector> delta4(frame + 0x540);
        Pointer<uint32_t> values3(frame + 0x550);
        int vuDataSize;
        if (!mdtData)
            vuDataSize = 0;
        else
        {
            *vector2 = {mgRenderInfo2->lightDir00, mgRenderInfo2->lightDir10, mgRenderInfo2->lightDir20, 0.0f};
            sceVu0TransposeMatrix(matrix6, matrix);
            sceVu0ApplyMatrix(vector, matrix6, vector2);
            MulMatrix(matrix7, AddressOf(mgRenderInfo2, gap004[12]), matrix);
            sceVu0ApplyMatrix(direction, AddressOf(mgRenderInfo2, gap004[12]), vector2);
            MulMatrix(matrix5, AddressOf(mgRenderInfo2, gap230[0]), matrix7);
            sceVu0Normalize(direction, direction);
            sceVu0CopyVector(vector3, AddressOf(mgRenderInfo2, gap2B0[0]));
            sceVu0CopyVector(vector4, AddressOf(mgRenderInfo2, gap2B0[16]));
            *direction2 = {mgRenderInfo2->lightDir00, mgRenderInfo2->lightDir10, mgRenderInfo2->lightDir20, 0.0f};
            Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector4, vector3);
            if (0.0f == sceVu0InnerProduct2)
            {
                vector3->x -= 0.1f * vector4->x;
                vector3->y -= 0.1f * vector4->y;
                vector3->z -= 0.1f * vector4->z;
                sceVu0InnerProduct2 = 1.0f;
            }
            Float f = 1.0f / sceVu0InnerProduct2;
            Float x = vector4->x * f;
            Float y = vector4->y * f;
            Float z = vector4->z * f;
            sceVu0Normalize(direction2, direction2);
            sceVu0DropShadowMatrix(matrix4, direction2, 0, x, y, z);
            MulMatrix(matrix4, matrix4, matrix);
            MulMatrix(matrix8, AddressOf(mgRenderInfo2, gap004[12]), matrix4);
            MulMatrix(matrix4, AddressOf(mgRenderInfo2, gap230[0]), matrix8);
            MulMatrix(matrix2, AddressOf(mgRenderInfo2, gap004[12]), matrix);
            copyBytes(vector5, 0x250ef0, 32);
            vector6->z = mgRenderInfo2->nearDist;
            Float sceVu0InnerProduct3 = 1.0f / sceVu0InnerProduct(vector5, vector6);
            Float x2 = vector5->x * sceVu0InnerProduct3;
            Float y2 = vector5->y * sceVu0InnerProduct3;
            Float z2 = vector5->z * sceVu0InnerProduct3;
            sceVu0Normalize(direction3, direction);
            sceVu0DropShadowMatrix(matrix3, direction3, 0, x2, y2, z2);
            sceVu0CopyMatrix(matrix2, AddressOf(mgRenderInfo2, gap230[0]));
            uint32_t n = 1;
            int i = 0;
            copyBytes(values, 0x250f10, 16);
            self->vuData = vuData;
            int n2 = mdtData[10];
            int n3 = mdtData[4];
            uint32_t n4 = *Pointer<uint32_t>(mdtData.address + n2 + 8);
            int n5 = mdtData[3];
            for (int i2 = 0; turn(uint32_t(i2) < uint32_t(mdtData[3])); i2++)
            {
                int n6 = i2 << 4;
                int n7 = mdtData.address + n3 + n6;
                sceVu0ApplyMatrix(n6 + 0x70000000, matrix7, n7);
                sceVu0ApplyMatrix(n5 * 16 + 0x70000000 + n6, matrix8, n7);
            }
            for (int i2 = 0; turn(i2 < 2); i2++)
            {
                vuData[i] = 0;
                vuData[i + 1] = 0;
                vuData[i + 2] = 0;
                vuData[i + 3] = 0x50000002;
                vuData[i + 4] = 32769;
                vuData[i + 5] = 0x102e8000;
                vuData[i + 6] = 14;
                vuData[i + 7] = 0;
                if (!i2)
                {
                    vuData[i + 8] = 104;
                    vuData[i + 9] = 128;
                    vuData[i + 10] = 66;
                    vuData[i + 11] = 0;
                    i += 12;
                }
                else
                {
                    vuData[i + 8] = 98;
                    vuData[i + 9] = 128;
                    vuData[i + 10] = 66;
                    vuData[i + 11] = 0;
                    i += 12;
                }
                Pointer<int> words(mdtData.address + n2 + 16);
                for (uint32_t n6 = 0; turn(int(n6) < int(n4)); n6++)
                {
                    uint32_t n7 = words[1];
                    words += 3;
                    uint32_t n8 = 0;
                    uint32_t n9 = 0;
                    copyBytes(values2, 0x250f20, 16);
                    while (turn(int(n9) < int(n7)))
                    {
                        vuData[i] = 0;
                        vuData[i + 1] = 0;
                        vuData[i + 2] = 0;
                        vuData[i + 3] = 0x6c008000;
                        vuData[i + 4] = 32768;
                        vuData[i + 5] = 0x2022c000;
                        vuData[i + 6] = 65;
                        vuData[i + 7] = 0;
                        vuData[i + 8] = i2 != 0;
                        vuData[i + 9] = 0;
                        vuData[i + 10] = 0;
                        vuData[i + 11] = 0;
                        int n10 = i + 12;
                        int i3 = int((vuData + n10).address);
                        int i4 = 0;
                        uint32_t n11 = 0;
                        while (turn(int(n11) < 12 && int(n9) < int(n7)))
                        {
                            int n12 = *words;
                            int n13 = words[3];
                            uint32_t n14 = words[6];
                            values2[0] = words[2];
                            values2[1] = words[5];
                            values2[2] = words[8];
                            *Pointer<Quad>(i3 + 16) = *Pointer<Quad>(mdtData.address + n3 + n12 * 16);
                            *Pointer<Quad>(i3 + 32) = *Pointer<Quad>(mdtData.address + n3 + n13 * 16);
                            *Pointer<Quad>(i3 + 48) = *Pointer<Quad>(mdtData.address + n3 + n14 * 16);
                            sceVu0SubVector(delta, i3 + 32, i3 + 16);
                            sceVu0SubVector(delta2, i3 + 48, i3 + 16);
                            sceVu0OuterProduct(normal, delta, delta2);
                            if (sceVu0InnerProduct(normal, vector) <= 0.0f)
                            {
                                *Pointer<Quad>(i3 + 64) = *Pointer<Quad>(mdtData.address + n3 + n14 * 16);
                                i4++;
                                *Pointer<Quad>(i3) = *values2.as<Quad>();
                                *matrix9.as<Quad>() = *Pointer<Quad>(n12 * 16 + 0x70000000);
                                *vector7 = *Pointer<FVector>(n13 * 16 + 0x70000000);
                                *vector8 = *Pointer<FVector>(n14 * 16 + 0x70000000);
                                *vector9 = *Pointer<FVector>(n12 * 16 + 0x70000000);
                                *matrix11.as<Quad>() = *Pointer<Quad>(n5 * 16 + 0x70000000 + n12 * 16);
                                *Pointer<Quad>(frame + 0x500) = *Pointer<Quad>(n5 * 16 + 0x70000000 + n13 * 16);
                                *Pointer<Quad>(frame + 0x510) = *Pointer<Quad>(n5 * 16 + 0x70000000 + n14 * 16);
                                *Pointer<Quad>(frame + 0x520) = *Pointer<Quad>(n5 * 16 + 0x70000000 + n12 * 16);
                                uint32_t scissior2 = scissior(matrix10, matrix9, matrix11, mgRenderInfo2->nearDist);
                                sceVu0SubVector(delta3, vector10, matrix10);
                                sceVu0SubVector(delta4, vector11, matrix10);
                                sceVu0ApplyMatrix(matrix9, matrix2, matrix10);
                                sceVu0ApplyMatrix(vector7, matrix2, vector10);
                                sceVu0ApplyMatrix(vector8, matrix2, vector11);
                                sceVu0ApplyMatrix(vector9, matrix2, vector12);
                                sceVu0ApplyMatrix(matrix10, matrix2, vector13);
                                copyBytes(values3, 0x250f30, 16);
                                int n15 = scissior2;
                                values3[0] = n15;
                                if (n15 >= 5)
                                {
                                    values3[0] = 4;
                                    values3[1] = 3;
                                }
                                if (i2)
                                {
                                    values3[0] = 0;
                                    values3[1] = 0;
                                }
                                *Pointer<Quad>(i3 + 80) = *values3.as<Quad>();
                                if (!i2)
                                {
                                    *Pointer<Quad>(i3 + 96) = *matrix10.as<Quad>();
                                    *Pointer<Quad>(i3 + 112) = *vector9.as<Quad>();
                                    *Pointer<Quad>(i3 + 128) = *vector8.as<Quad>();
                                    *Pointer<Quad>(i3 + 144) = *vector7.as<Quad>();
                                    *Pointer<Quad>(i3 + 160) = *matrix9.as<Quad>();
                                    i3 += 176;
                                }
                                else
                                {
                                    *Pointer<Quad>(i3 + 96) = *matrix9.as<Quad>();
                                    *Pointer<Quad>(i3 + 112) = *matrix9.as<Quad>();
                                    *Pointer<Quad>(i3 + 128) = *matrix9.as<Quad>();
                                    *Pointer<Quad>(i3 + 144) = *matrix9.as<Quad>();
                                    *Pointer<Quad>(i3 + 160) = *matrix9.as<Quad>();
                                    i3 += 176;
                                }
                            }
                            n11++;
                            n9 += 3;
                            words += 9;
                        }
                        if (i4 > 0)
                        {
                            vuData[i + 4] |= i4;
                            vuData[i + 3] |= (i4 * 11 + 2) << 16;
                            vuData[n10 + i4 * 44] = 0;
                            vuData[n10 + i4 * 44 + 1] = 0;
                            vuData[n10 + i4 * 44 + 2] = 0;
                            if (!n8)
                            {
                                if (n)
                                {
                                    vuData[n10 + i4 * 44 + 3] = 0x14000000;
                                    i = n10 + i4 * 44 + 4;
                                    n = 0;
                                }
                                else
                                {
                                    vuData[n10 + i4 * 44 + 3] = 0x14000001;
                                    i = n10 + i4 * 44 + 4;
                                }
                                n8 = 1;
                            }
                            else
                            {
                                vuData[n10 + i4 * 44 + 3] = 0x17000000;
                                i = n10 + i4 * 44 + 4;
                            }
                        }
                        else
                            i = n10 - 12;
                    }
                    *(vuData + i).as<Quad>() = values[0];
                    i += 4;
                }
            }
            self->vuDataSize = i >> 2;
            vuDataSize = self->vuDataSize;
        }
        return vuDataSize;
    }

    // CVisualVu1::CreateVUdataFromMDT(unsigned int *, unsigned int *, int, int): it calls
    // CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0, SetMaterial, SetVuData.
    DC_FUNCTION(0x135aa0, "CreateVUdataFromMDT__10CVisualVu1FPUiPUiii", int, CVisualVu1_CreateVUdataFromMDT, (Pointer<CVisualVu1> self, Pointer<int> vuData, Pointer<int> model, int a3, int a4))
    {
        Frame<0x140> frame;
        Pointer<Quad> values(frame + 0x130);
        uint32_t n = 1;
        int i = 0;
        copyBytes(values, 0x250ec0, 16);
        self->vuData = vuData;
        int n2 = model[10];
        uint32_t n3 = model.address + model[4];
        uint32_t n4 = model.address + model[6];
        int n5 = model[12];
        uint32_t n6 = model.address + n5;
        if (n5 <= 0)
            n6 = n3;
        int n7 = model[8];
        int n8 = model.address + n7;
        int n9;
        if (n7 <= 0)
        {
            n9 = 3;
            n8 = 0;
        }
        else
            n9 = 4;
        uint32_t n10 = model.address + model[14];
        Pointer<int> words(model.address + n2 + 16);
        uint32_t n11 = *Pointer<uint32_t>(model.address + n2 + 8);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(n11))
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int i3 = words[1];
            uint32_t n12 = *words;
            int n13 = words[2];
            int n14 = n10 + n13 * 96;
            words += 3;
            if (n13 != -1)
            {
                int textureHandle = CTextureManager_GetTextureHandle(TexManager, n14 + 52, -1);
                Pointer<CTexture> texture = CTextureManager_GetTexture(TexManager, textureHandle);
                Pointer<CTexture> texture2 = CTextureManager_GetTexture(TexManager, textureHandle);
                int n15 = i + SetTEX0(vuData + i, texture->tex0, texture2->tex1);
                i = n15 + SetMaterial(vuData + n15, n14);
            }
            int n15 = 54;
            if (n8)
                n15 = 33;
            int flag = 0;
            while (turn(i3 > 0))
            {
                int n16 = n15;
                if (i3 < n15)
                    n16 = i3;
                vuData[i] = 0;
                vuData[i + 1] = 0;
                vuData[i + 2] = 0;
                vuData[i + 3] = 0x6c008000;
                int setVuData = SetVuData(n16, vuData + (i + 4), words, n3, n4, n6, n8, n12);
                if (n12 == 4 && n15 < i3)
                {
                    words = Pointer<int>(words.address - (n9 << 3));
                    i3 += 2;
                }
                words = words + n16 * n9;
                vuData[i + 3] |= setVuData << 16;
                vuData[i + 4 + setVuData * 4] = 0;
                vuData[i + 4 + setVuData * 4 + 1] = 0;
                vuData[i + 4 + setVuData * 4 + 2] = 0;
                if (!flag)
                {
                    if (n)
                    {
                        vuData[i + 4 + setVuData * 4 + 3] = 0x14000000;
                        i = i + 4 + setVuData * 4 + 4;
                        n = 0;
                    }
                    else
                    {
                        vuData[i + 4 + setVuData * 4 + 3] = 0x14000001;
                        i = i + 4 + setVuData * 4 + 4;
                    }
                    flag = 1;
                }
                else
                {
                    vuData[i + 4 + setVuData * 4 + 3] = 0x17000000;
                    i = i + 4 + setVuData * 4 + 4;
                }
                i3 -= n15;
            }
            *(vuData + i).as<Quad>() = values[0];
            i += 4;
            i2++;
        }
    }
    DC_REPLACED(0x135aa0);

    // CVisualVu1::CreateVUdataFromMDTRemake(unsigned int *, unsigned int *, int): it calls SetMaterial.
    DC_FUNCTION(0x135e50, "CreateVUdataFromMDTRemake__10CVisualVu1FPUiPUii", int, CVisualVu1_CreateVUdataFromMDTRemake, (Pointer<CVisualVu1> self, Pointer<int> vuData, Pointer<int> mdtData, int a3))
    {
        int i = 0;
        uint32_t n = 0;
        self->vuData = vuData;
        int n2 = mdtData[10];
        int n3 = mdtData[4];
        int n4 = mdtData[8];
        int n5 = mdtData.address + n4;
        int n6;
        if (n4 <= 0)
        {
            n6 = 3;
            n5 = 0;
        }
        else
            n6 = 4;
        uint32_t n7 = mdtData.address + mdtData[14];
        Pointer<int> words(mdtData.address + n2 + 16);
        uint32_t n8 = *Pointer<uint32_t>(mdtData.address + n2 + 8);
        int i2 = 0;
        int n9;
        for (;;)
        {
            if (i2 >= int(n8))
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int i3 = words[1];
            uint32_t n10 = *words;
            int n11 = words[2];
            int n12 = n7 + n11 * 96;
            words += 3;
            if (n11 != -1)
            {
                int n13 = i + 16;
                i = n13 + SetMaterial(vuData + n13, n12);
            }
            int n13 = 54;
            if (n5)
                n13 = 33;
            while (turn(i3 > 0))
            {
                int n14 = n13;
                if (i3 < n13)
                    n14 = i3;
                int n15 = i + 4;
                Pointer<int> words2 = words;
                words = words + n14 * n6;
                int i4 = int((vuData + n15 + 8).address);
                int i5 = i4 + n14 * 48;
                if (!n5)
                {
                    for (int i6 = n14; turn(i6 > 0); i6--)
                    {
                        *Pointer<Quad>(i4) = *Pointer<Quad>(mdtData.address + n3 + (*words2 << 4));
                        i4 += 16;
                        words2 += 3;
                    }
                    n9 = n14 * 3 + 2;
                }
                else
                {
                    for (int i6 = n14; turn(i6 > 0); i6--)
                    {
                        *Pointer<Quad>(i4) = *Pointer<Quad>(mdtData.address + n3 + (*words2 << 4));
                        i4 += 16;
                        *Pointer<Quad>(i5) = *Pointer<Quad>(n5 + (words2[3] << 4));
                        i5 += 16;
                        words2 += 4;
                    }
                    n9 = (n14 << 2) + 2;
                }
                if (n10 == 4 && n13 < i3)
                {
                    words = Pointer<int>(words.address - (n6 << 3));
                    i3 += 2;
                }
                n = n + n9;
                i = n15 + (n9 << 2) + 4;
                i3 -= n13;
            }
            i += 4;
            i2++;
        }
    }
    DC_REPLACED(0x135e50);

    // CVisualShadow::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_FUNCTION(0x136290, "DrawVu1__13CVisualShadowFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualShadow_DrawVu1, (Pointer<CVisualShadow> self, Pointer<int> a1, Pointer<FMatrix> matrix, Pointer<MgRenderInfo> mgRenderInfo2, int a4, int a5, int a6, int a7))
    {
        uint32_t n = a5;
        uint32_t n2 = a6;
        uint32_t n3 = a7;
        if (mgRenderInfo2->drawMode != 2)
            return CVisualMDTVu1_DrawVu1(self, a1, matrix, mgRenderInfo2, a4, a5, a6, a7);
        int vuBuffer0 = self->vuBuffer0;
        int vuBuffer1 = self->vuBuffer1;
        int vuDataSize = self->vuDataSize;
        CDataAlloc2_1_Align64(*ActiveData);
        Pointer<int> words(*ActiveData);
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *words + (words[2] << 4), self->mdtData, mgRenderInfo2, matrix);
        CDataAlloc2_1_Alloc(*ActiveData, createVUdataShadowCLIP);
        self->vuBuffer0 = self->vuData.address;
        self->vuBuffer1 = self->vuData.address;
        int drawVu = CVisualMDTVu1_DrawVu1(self, a1, matrix, mgRenderInfo2, a4, n, n2, n3);
        self->vuBuffer0 = vuBuffer0;
        self->vuBuffer1 = vuBuffer1;
        self->vuDataSize = vuDataSize;
        return drawVu;
    }
    DC_REPLACED(0x136290);

    // CVisualShadow::CreateVUdataShadow(unsigned int *, unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x136530, "CreateVUdataShadow__13CVisualShadowFPUiPUi", int, CVisualShadow_CreateVUdataShadow, (Pointer<CVisualShadow> self, Pointer<int> vuData, Pointer<int> model))
    {
        Frame<0x50> frame;
        Pointer<Quad> values(frame + 0x30);
        Pointer<Quad> values2(frame + 0x40);
        int flag = 1;
        int i = 0;
        copyBytes(values, 0x250ed0, 16);
        self->vuData = vuData;
        int n = model[10];
        int n2 = model[4];
        Pointer<int> words(model.address + n + 16);
        int n3 = *Pointer<uint32_t>(model.address + n + 8);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= n3)
            {
                self->vuDataSize = i >> 2;
                return self->vuDataSize;
            }
            loopTurned();
            int n4 = words[1];
            words += 3;
            int flag2 = 0;
            int i3 = 0;
            copyBytes(values2, 0x250ee0, 16);
            while (turn(i3 < n4))
            {
                vuData[i] = 0;
                vuData[i + 1] = 0;
                vuData[i + 2] = 0;
                vuData[i + 3] = 0x6c008000;
                vuData[i + 4] = 32768;
                vuData[i + 5] = 0x2022c000;
                vuData[i + 6] = 65;
                vuData[i + 7] = 0;
                Pointer<int> words2 = words;
                int i4 = int((vuData + (i + 8)).address);
                int i5 = 0;
                while (turn(i5 < 10 && i3 < n4))
                {
                    *Pointer<Quad>(i4) = values2[0];
                    *Pointer<Quad>(i4 + 16) = values2[0];
                    *Pointer<Quad>(i4 + 32) = values2[0];
                    *Pointer<Quad>(i4 + 48) = *Pointer<Quad>(model.address + n2 + (*words2 << 4));
                    *Pointer<Quad>(i4 + 64) = *Pointer<Quad>(model.address + n2 + (words2[3] << 4));
                    *Pointer<Quad>(i4 + 80) = *Pointer<Quad>(model.address + n2 + (words2[6] << 4));
                    i4 += 96;
                    words2 += 9;
                    i5++;
                    i3 += 3;
                }
                words = words + i5 * 9;
                vuData[i + 4] |= i5;
                vuData[i + 3] |= (i5 * 6 + 1) << 16;
                vuData[i + 8 + i5 * 24] = 0;
                vuData[i + 8 + i5 * 24 + 1] = 0;
                vuData[i + 8 + i5 * 24 + 2] = 0;
                if (!flag2)
                {
                    if (flag)
                    {
                        vuData[i + 8 + i5 * 24 + 3] = 0x14000000;
                        i = i + 8 + i5 * 24 + 4;
                        flag = 0;
                    }
                    else
                    {
                        vuData[i + 8 + i5 * 24 + 3] = 0x14000001;
                        i = i + 8 + i5 * 24 + 4;
                    }
                    flag2 = 1;
                }
                else
                {
                    vuData[i + 8 + i5 * 24 + 3] = 0x17000000;
                    i = i + 8 + i5 * 24 + 4;
                }
            }
            *(vuData + i).as<Quad>() = values[0];
            i += 4;
            i2++;
        }
    }
    DC_REPLACED(0x136530);
}
