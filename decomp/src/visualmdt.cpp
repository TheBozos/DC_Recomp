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
    DC_FUNCTION(0x1360e0, "DrawVu1__13CVisualMDTVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu1, (Pointer<CVisualMDTVu1> self, Pointer<int> current, Pointer<FMatrix> matrix, int mgRenderInfo2, int program, int colors, int colorCount, int keepLights))
    {
        self->vuData = AddressOf(self, vuData0)[*DBuffID];
        if (self->allocEachDraw)
            self->vuData = CDataAlloc2_1_Alloc64(*ActiveData, self->vuDataSize).address;
        int packetWords = CVisualVu1_DrawVu12(self, current, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
        self->vuData = AddressOf(self, vuData0)[*DBuffID];
        return packetWords;
    }

    // int CVisualMDTVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built in a VIF1 packet.
    DC_FUNCTION(0x136200, "DrawVu1__13CVisualMDTVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualMDTVu1_DrawVu12, (Pointer<CVisualMDTVu1> self, int vif1Packet, Pointer<FMatrix> matrix, int mgRenderInfo2, int program, int colors, int colorCount, int keepLights))
    {
        self->vuData = AddressOf(self, vuData0)[*DBuffID];
        return CVisualVu1_DrawVu1(self, vif1Packet, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
    }

    // SetVuData(int, P *, unsigned int, P *, P, P, i): a leaf (no calls).
    DC_FUNCTION(0x135970, "SetVuData__FiP1PUiP1P1P1P1i", int, SetVuData, (int count, Pointer<int> out, Pointer<int> indexes, int vertices, int normals, int texCoords, int colors, int primitive))
    {
        *out = count | 32768;
        Pointer<int> words;
        if (primitive != 4)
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
        words[2] = count;
        words[3] = primitive;
        if (colors)
            words[4] = 256;
        else
            words[4] = 0;
        int address = int((out + 8).address);
        int arrayBytes = count << 4;
        int address2 = address + arrayBytes;
        int address3 = address2 + arrayBytes;
        int address4 = address3 + arrayBytes;
        for (int i = count; turn(i > 0); i--)
        {
            *Pointer<Quad>(address) = *Pointer<Quad>(vertices + (*indexes << 4));
            address += 16;
            *Pointer<Quad>(address2) = *Pointer<Quad>(normals + (indexes[1] << 4));
            address2 += 16;
            *Pointer<Quad>(address3) = *Pointer<Quad>(texCoords + (indexes[2] << 4));
            address3 += 16;
            indexes += 3;
            if (colors)
            {
                *Pointer<Quad>(address4) = *Pointer<Quad>(colors + (*indexes << 4));
                address4 += 16;
                indexes++;
            }
        }
        if (colors)
            return (count << 2) + 2;
        return count * 3 + 2;
    }

    // CVisualMDTVu1::RemakeData(unsigned int *): it calls CVisualVu1::CreateVUdataFromMDTRemake.
    DC_FUNCTION(0x136240, "RemakeData__13CVisualMDTVu1FPUi", int, CVisualMDTVu1_RemakeData, (Pointer<CVisualMDTVu1> self, Pointer<int> unused))
    {
        int mdtData = self->mdtData.address;
        if (!mdtData)
            return 0;
        return CVisualVu1_CreateVUdataFromMDTRemake(self, AddressOf(self, vuData0)[*DBuffID], mdtData, 1);
    }

    // CVisualShadow::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_FUNCTION(0x1363e0, "DrawVu1__13CVisualShadowFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualShadow_DrawVu12, (Pointer<CVisualShadow> self, int vif1Packet, Pointer<FMatrix> matrix, Pointer<MgRenderInfo> mgRenderInfo2, int program, int colors, int colorCount, int keepLights))
    {
        if (mgRenderInfo2->drawMode != 2)
            return CVisualMDTVu1_DrawVu12(self, vif1Packet, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
        int vuBuffer = self->vuBuffer0;
        int vuBuffer2 = self->vuBuffer1;
        int vuDataSize = self->vuDataSize;
        CDataAlloc2_1_Align64(*ActiveData);
        Pointer<int> words(*ActiveData);
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *words + (words[2] << 4), self->mdtData, mgRenderInfo2, matrix);
        CDataAlloc2_1_Alloc(*ActiveData, createVUdataShadowCLIP);
        self->vuBuffer0 = self->vuData.address;
        self->vuBuffer1 = self->vuData.address;
        int packetWords = CVisualMDTVu1_DrawVu12(self, vif1Packet, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
        self->vuBuffer0 = vuBuffer;
        self->vuBuffer1 = vuBuffer2;
        self->vuDataSize = vuDataSize;
        return packetWords;
    }

    // CVisualShadow::RemakeData(unsigned int *): it calls CVisualShadow::CreateVUdataShadow.
    DC_FUNCTION(0x136840, "RemakeData__13CVisualShadowFPUi", int, CVisualShadow_RemakeData, (Pointer<CVisualShadow> self, Pointer<int> unused))
    {
        if (!self->mdtData)
            return 0;
        return CVisualShadow_CreateVUdataShadow(self, AddressOf(self, vuBuffer0)[*DBuffID], self->mdtData);
    }

    // CVisualShadow::CreateVUdataShadowCLIP(unsigned int *, unsigned int *, RenderInfo *, float (*)[4]): it calls
    // sceVu0TransposeMatrix, sceVu0ApplyMatrix, MulMatrix, sceVu0Normalize, sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0DropShadowMatrix, sceVu0CopyMatrix and others.
    DC_FUNCTION(0x136890, "CreateVUdataShadowCLIP__13CVisualShadowFPUiPUiP10RenderInfoPA4_f", int, CVisualShadow_CreateVUdataShadowCLIP, (Pointer<CVisualShadow> self, Pointer<int> vuData, Pointer<int> mdtData, Pointer<MgRenderInfo> mgRenderInfo2, Pointer<FMatrix> matrix))
    {
        Frame<0x560> frame;
        Pointer<FMatrix> product(frame + 0x1c0);
        Pointer<FMatrix> matrix2(frame + 0x200);
        Pointer<FVector> transformed(frame + 0x240);
        Pointer<FVector> vector(frame + 0x250);
        Pointer<FVector> direction(frame + 0x260);
        Pointer<FMatrix> product2(frame + 0x270);
        Pointer<FMatrix> product3(frame + 0x2b0);
        Pointer<FMatrix> matrix3(frame + 0x2f0);
        Pointer<FMatrix> matrix4(frame + 0x330);
        Pointer<FMatrix> matrix5(frame + 0x370);
        Pointer<FVector> shadowPoint(frame + 0x3b0);
        Pointer<FVector> shadowNormal(frame + 0x3c0);
        Pointer<FVector> direction2(frame + 0x3d0);
        Pointer<FVector> direction3(frame + 0x3e0);
        Pointer<FVector> vector2(frame + 0x3f0);
        Pointer<FVector> vector3(frame + 0x400);
        Pointer<Quad> values(frame + 0x410);
        Pointer<uint32_t> values2(frame + 0x420);
        Pointer<FVector> normal(frame + 0x430);
        Pointer<FVector> delta(frame + 0x440);
        Pointer<FVector> delta2(frame + 0x450);
        Pointer<FMatrix> transformed2(frame + 0x460);
        Pointer<FVector> transformed3(frame + 0x470);
        Pointer<FVector> vector4(frame + 0x480);
        Pointer<FVector> vector5(frame + 0x490);
        Pointer<FVector> matrix6(frame + 0x4a0);
        Pointer<FVector> vector6(frame + 0x4b0);
        Pointer<FVector> vector7(frame + 0x4c0);
        Pointer<FVector> vector8(frame + 0x4d0);
        Pointer<FVector> vector9(frame + 0x4e0);
        Pointer<FMatrix> matrix7(frame + 0x4f0);
        Pointer<FVector> delta3(frame + 0x530);
        Pointer<FVector> delta4(frame + 0x540);
        Pointer<uint32_t> values3(frame + 0x550);
        int vuDataSize;
        if (!mdtData)
            vuDataSize = 0;
        else
        {
            *vector = {mgRenderInfo2->lightDirs.m00, mgRenderInfo2->lightDirs.m10, mgRenderInfo2->lightDirs.m20, 0.0f};
            sceVu0TransposeMatrix(matrix3, matrix);
            sceVu0ApplyMatrix(transformed, matrix3, vector);
            MulMatrix(matrix4, AddressOf(mgRenderInfo2, viewMatrix), matrix);
            sceVu0ApplyMatrix(direction, AddressOf(mgRenderInfo2, viewMatrix), vector);
            MulMatrix(product3, AddressOf(mgRenderInfo2, clipMatrix), matrix4);
            sceVu0Normalize(direction, direction);
            sceVu0CopyVector(shadowPoint, AddressOf(mgRenderInfo2, shadowPoint));
            sceVu0CopyVector(shadowNormal, AddressOf(mgRenderInfo2, shadowNormal));
            *direction2 = {mgRenderInfo2->lightDirs.m00, mgRenderInfo2->lightDirs.m10, mgRenderInfo2->lightDirs.m20, 0.0f};
            Float dot = sceVu0InnerProduct(shadowNormal, shadowPoint);
            if (0.0f == dot)
            {
                shadowPoint->x -= 0.1f * shadowNormal->x;
                shadowPoint->y -= 0.1f * shadowNormal->y;
                shadowPoint->z -= 0.1f * shadowNormal->z;
                dot = 1.0f;
            }
            Float scale = 1.0f / dot;
            Float x = shadowNormal->x * scale;
            Float y = shadowNormal->y * scale;
            Float z = shadowNormal->z * scale;
            sceVu0Normalize(direction2, direction2);
            sceVu0DropShadowMatrix(product2, direction2, 0, x, y, z);
            MulMatrix(product2, product2, matrix);
            MulMatrix(matrix5, AddressOf(mgRenderInfo2, viewMatrix), product2);
            MulMatrix(product2, AddressOf(mgRenderInfo2, clipMatrix), matrix5);
            MulMatrix(product, AddressOf(mgRenderInfo2, viewMatrix), matrix);
            copyBytes(vector2, 0x250ef0, 32);
            vector3->z = mgRenderInfo2->nearDist;
            Float sceVu0InnerProduct2 = 1.0f / sceVu0InnerProduct(vector2, vector3);
            Float x2 = vector2->x * sceVu0InnerProduct2;
            Float y2 = vector2->y * sceVu0InnerProduct2;
            Float z2 = vector2->z * sceVu0InnerProduct2;
            sceVu0Normalize(direction3, direction);
            sceVu0DropShadowMatrix(matrix2, direction3, 0, x2, y2, z2);
            sceVu0CopyMatrix(product, AddressOf(mgRenderInfo2, clipMatrix));
            uint32_t open = 1;
            int i = 0;
            copyBytes(values, 0x250f10, 16);
            self->vuData = vuData;
            int materialOffset = mdtData[10];
            int vertexOffset = mdtData[4];
            uint32_t count = *Pointer<uint32_t>(mdtData.address + materialOffset + 8);
            int scratchVertices = mdtData[3];
            for (int i2 = 0; turn(uint32_t(i2) < uint32_t(mdtData[3])); i2++)
            {
                int vertexBytes = i2 << 4;
                int address = mdtData.address + vertexOffset + vertexBytes;
                sceVu0ApplyMatrix(vertexBytes + 0x70000000, matrix4, address);
                sceVu0ApplyMatrix(scratchVertices * 16 + 0x70000000 + vertexBytes, matrix5, address);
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
                Pointer<int> words(mdtData.address + materialOffset + 16);
                for (uint32_t count2 = 0; turn(int(count2) < int(count)); count2++)
                {
                    uint32_t triangleCount = words[1];
                    words += 3;
                    uint32_t placed = 0;
                    uint32_t triangle = 0;
                    setAll(values2, {0, 0, 0, 0});
                    while (turn(int(triangle) < int(triangleCount)))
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
                        int dataPos = i + 12;
                        int address = int((vuData + dataPos).address);
                        int i3 = 0;
                        for (uint32_t count3 = 0; turn(int(count3) < 12 && int(triangle) < int(triangleCount)); count3++, triangle += 3, words += 9)
                        {
                            int vertexA = *words;
                            int vertexB = words[3];
                            uint32_t vertexC = words[6];
                            values2[0] = words[2];
                            values2[1] = words[5];
                            values2[2] = words[8];
                            *Pointer<Quad>(address + 16) = *Pointer<Quad>(mdtData.address + vertexOffset + vertexA * 16);
                            *Pointer<Quad>(address + 32) = *Pointer<Quad>(mdtData.address + vertexOffset + vertexB * 16);
                            *Pointer<Quad>(address + 48) = *Pointer<Quad>(mdtData.address + vertexOffset + vertexC * 16);
                            sceVu0SubVector(delta, address + 32, address + 16);
                            sceVu0SubVector(delta2, address + 48, address + 16);
                            sceVu0OuterProduct(normal, delta, delta2);
                            if (sceVu0InnerProduct(normal, transformed) <= 0.0f)
                            {
                                *Pointer<Quad>(address + 64) = *Pointer<Quad>(mdtData.address + vertexOffset + vertexC * 16);
                                i3++;
                                *Pointer<Quad>(address) = *values2.as<Quad>();
                                *transformed2.as<Quad>() = *Pointer<Quad>(vertexA * 16 + 0x70000000);
                                *transformed3 = *Pointer<FVector>(vertexB * 16 + 0x70000000);
                                *vector4 = *Pointer<FVector>(vertexC * 16 + 0x70000000);
                                *vector5 = *Pointer<FVector>(vertexA * 16 + 0x70000000);
                                *matrix7.as<Quad>() = *Pointer<Quad>(scratchVertices * 16 + 0x70000000 + vertexA * 16);
                                *Pointer<Quad>(frame + 0x500) = *Pointer<Quad>(scratchVertices * 16 + 0x70000000 + vertexB * 16);
                                *Pointer<Quad>(frame + 0x510) = *Pointer<Quad>(scratchVertices * 16 + 0x70000000 + vertexC * 16);
                                *Pointer<Quad>(frame + 0x520) = *Pointer<Quad>(scratchVertices * 16 + 0x70000000 + vertexA * 16);
                                uint32_t scissior2 = scissior(matrix6, transformed2, matrix7, mgRenderInfo2->nearDist);
                                sceVu0SubVector(delta3, vector6, matrix6);
                                sceVu0SubVector(delta4, vector7, matrix6);
                                sceVu0ApplyMatrix(transformed2, product, matrix6);
                                sceVu0ApplyMatrix(transformed3, product, vector6);
                                sceVu0ApplyMatrix(vector4, product, vector7);
                                sceVu0ApplyMatrix(vector5, product, vector8);
                                sceVu0ApplyMatrix(matrix6, product, vector9);
                                setAll(values3, {0, 0, 0, 1});
                                int clippedCount = scissior2;
                                values3[0] = clippedCount;
                                if (clippedCount >= 5)
                                {
                                    values3[0] = 4;
                                    values3[1] = 3;
                                }
                                if (i2)
                                {
                                    values3[0] = 0;
                                    values3[1] = 0;
                                }
                                *Pointer<Quad>(address + 80) = *values3.as<Quad>();
                                if (!i2)
                                {
                                    *Pointer<Quad>(address + 96) = *matrix6.as<Quad>();
                                    *Pointer<Quad>(address + 112) = *vector5.as<Quad>();
                                    *Pointer<Quad>(address + 128) = *vector4.as<Quad>();
                                    *Pointer<Quad>(address + 144) = *transformed3.as<Quad>();
                                    *Pointer<Quad>(address + 160) = *transformed2.as<Quad>();
                                    address += 176;
                                }
                                else
                                {
                                    *Pointer<Quad>(address + 96) = *transformed2.as<Quad>();
                                    *Pointer<Quad>(address + 112) = *transformed2.as<Quad>();
                                    *Pointer<Quad>(address + 128) = *transformed2.as<Quad>();
                                    *Pointer<Quad>(address + 144) = *transformed2.as<Quad>();
                                    *Pointer<Quad>(address + 160) = *transformed2.as<Quad>();
                                    address += 176;
                                }
                            }
                        }
                        if (i3 > 0)
                        {
                            vuData[i + 4] |= i3;
                            vuData[i + 3] |= (i3 * 11 + 2) << 16;
                            vuData[dataPos + i3 * 44] = 0;
                            vuData[dataPos + i3 * 44 + 1] = 0;
                            vuData[dataPos + i3 * 44 + 2] = 0;
                            if (!placed)
                            {
                                if (open)
                                {
                                    vuData[dataPos + i3 * 44 + 3] = 0x14000000;
                                    i = dataPos + i3 * 44 + 4;
                                    open = 0;
                                }
                                else
                                {
                                    vuData[dataPos + i3 * 44 + 3] = 0x14000001;
                                    i = dataPos + i3 * 44 + 4;
                                }
                                placed = 1;
                            }
                            else
                            {
                                vuData[dataPos + i3 * 44 + 3] = 0x17000000;
                                i = dataPos + i3 * 44 + 4;
                            }
                        }
                        else
                            i = dataPos - 12;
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
    DC_FUNCTION(0x135aa0, "CreateVUdataFromMDT__10CVisualVu1FPUiPUiii", int, CVisualVu1_CreateVUdataFromMDT, (Pointer<CVisualVu1> self, Pointer<int> vuData, Pointer<int> model, int unused, int unused2))
    {
        Frame<0x140> frame;
        Pointer<Quad> values(frame + 0x130);
        uint32_t firstBlock = 1;
        int i = 0;
        copyBytes(values, 0x250ec0, 16);
        self->vuData = vuData;
        int primitiveOffset = model[10];
        uint32_t address = model.address + model[4];
        uint32_t address2 = model.address + model[6];
        uint32_t address3 = model.address + model[12];
        if (model[12] <= 0)
            address3 = address;
        int colors = model.address + model[8];
        int indexStride;
        if (model[8] <= 0)
        {
            indexStride = 3;
            colors = 0;
        }
        else
            indexStride = 4;
        uint32_t address4 = model.address + model[14];
        Pointer<int> words(model.address + primitiveOffset + 16);
        uint32_t count = *Pointer<uint32_t>(model.address + primitiveOffset + 8);
        for (int i2 = 0; turn(i2 < int(count)); i2++)
        {
            int i3 = words[1];
            uint32_t primitive = *words;
            int materialNo = words[2];
            int material = address4 + materialNo * 96;
            words += 3;
            if (materialNo != -1)
            {
                int textureHandle = CTextureManager_GetTextureHandle(TexManager, material + 52, -1);
                Pointer<CTexture> texture = CTextureManager_GetTexture(TexManager, textureHandle);
                Pointer<CTexture> texture2 = CTextureManager_GetTexture(TexManager, textureHandle);
                int dataPos = i + SetTEX0(vuData + i, texture->tex0, texture2->tex1);
                i = dataPos + SetMaterial(vuData + dataPos, material);
            }
            int maxVertices = 54;
            if (colors)
                maxVertices = 33;
            int flag = 0;
            for (; turn(i3 > 0); i3 -= maxVertices)
            {
                int count2 = maxVertices;
                if (i3 < maxVertices)
                    count2 = i3;
                vuData[i] = 0;
                vuData[i + 1] = 0;
                vuData[i + 2] = 0;
                vuData[i + 3] = 0x6c008000;
                int setVuData = SetVuData(count2, vuData + (i + 4), words, address, address2, address3, colors, primitive);
                if (primitive == 4 && maxVertices < i3)
                {
                    words = Pointer<int>(words.address - (indexStride << 3));
                    i3 += 2;
                }
                words = words + count2 * indexStride;
                vuData[i + 3] |= setVuData << 16;
                vuData[i + 4 + setVuData * 4] = 0;
                vuData[i + 4 + setVuData * 4 + 1] = 0;
                vuData[i + 4 + setVuData * 4 + 2] = 0;
                if (!flag)
                {
                    if (firstBlock)
                    {
                        vuData[i + 4 + setVuData * 4 + 3] = 0x14000000;
                        i = i + 4 + setVuData * 4 + 4;
                        firstBlock = 0;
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
            }
            *(vuData + i).as<Quad>() = values[0];
            i += 4;
        }
        self->vuDataSize = i >> 2;
        return self->vuDataSize;
    }
    DC_REPLACED(0x135aa0);

    // CVisualVu1::CreateVUdataFromMDTRemake(unsigned int *, unsigned int *, int): it calls SetMaterial.
    DC_FUNCTION(0x135e50, "CreateVUdataFromMDTRemake__10CVisualVu1FPUiPUii", int, CVisualVu1_CreateVUdataFromMDTRemake, (Pointer<CVisualVu1> self, Pointer<int> vuData, Pointer<int> mdtData, int unused))
    {
        int i = 0;
        uint32_t n = 0;
        self->vuData = vuData;
        int primitiveOffset = mdtData[10];
        int vertexOffset = mdtData[4];
        int normals = mdtData.address + mdtData[8];
        int indexStride;
        if (mdtData[8] <= 0)
        {
            indexStride = 3;
            normals = 0;
        }
        else
            indexStride = 4;
        uint32_t address = mdtData.address + mdtData[14];
        Pointer<int> words(mdtData.address + primitiveOffset + 16);
        uint32_t count = *Pointer<uint32_t>(mdtData.address + primitiveOffset + 8);
        int count2 = 0;
        for (; turn(count2 < int(count)); count2++)
        {
            int i2 = words[1];
            uint32_t n8 = *words;
            int n9 = words[2];
            words += 3;
            if (n9 != -1)
            {
                int dataPos = i + 16;
                i = dataPos + SetMaterial(vuData + dataPos, address + n9 * 96);
            }
            n9 = 54;
            if (normals)
                n9 = 33;
            for (; turn(i2 > 0); i2 -= n9)
            {
                int n10 = n9;
                if (i2 < n9)
                    n10 = i2;
                int vuStart = i + 4;
                Pointer<int> words2 = words;
                words = words + n10 * indexStride;
                int address2 = int((vuData + vuStart + 8).address);
                int i3 = address2 + n10 * 48;
                if (!normals)
                {
                    for (int i4 = n10; turn(i4 > 0); i4--)
                    {
                        *Pointer<Quad>(address2) = *Pointer<Quad>(mdtData.address + vertexOffset + (*words2 << 4));
                        address2 += 16;
                        words2 += 3;
                    }
                    primitiveOffset = n10 * 3 + 2;
                }
                else
                {
                    for (int i4 = n10; turn(i4 > 0); i4--)
                    {
                        *Pointer<Quad>(address2) = *Pointer<Quad>(mdtData.address + vertexOffset + (*words2 << 4));
                        address2 += 16;
                        *Pointer<Quad>(i3) = *Pointer<Quad>(normals + (words2[3] << 4));
                        i3 += 16;
                        words2 += 4;
                    }
                    primitiveOffset = (n10 << 2) + 2;
                }
                if (n8 == 4 && n9 < i2)
                {
                    words = Pointer<int>(words.address - (indexStride << 3));
                    i2 += 2;
                }
                n += primitiveOffset;
                i = vuStart + (primitiveOffset << 2) + 4;
            }
            i += 4;
        }
        self->vuDataSize = i >> 2;
        return self->vuDataSize;
    }
    DC_REPLACED(0x135e50);

    // CVisualShadow::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_FUNCTION(0x136290, "DrawVu1__13CVisualShadowFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualShadow_DrawVu1, (Pointer<CVisualShadow> self, Pointer<int> current, Pointer<FMatrix> matrix, Pointer<MgRenderInfo> mgRenderInfo2, int program, int colors, int colorCount, int keepLights))
    {
        if (mgRenderInfo2->drawMode != 2)
            return CVisualMDTVu1_DrawVu1(self, current, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
        int vuBuffer = self->vuBuffer0;
        int vuBuffer2 = self->vuBuffer1;
        int vuDataSize = self->vuDataSize;
        CDataAlloc2_1_Align64(*ActiveData);
        Pointer<int> words(*ActiveData);
        int createVUdataShadowCLIP = CVisualShadow_CreateVUdataShadowCLIP(self, *words + (words[2] << 4), self->mdtData, mgRenderInfo2, matrix);
        CDataAlloc2_1_Alloc(*ActiveData, createVUdataShadowCLIP);
        self->vuBuffer0 = self->vuData.address;
        self->vuBuffer1 = self->vuData.address;
        int packetWords = CVisualMDTVu1_DrawVu1(self, current, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
        self->vuBuffer0 = vuBuffer;
        self->vuBuffer1 = vuBuffer2;
        self->vuDataSize = vuDataSize;
        return packetWords;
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
        int vertexOffset = model[4];
        Pointer<int> words(model.address + model[10] + 16);
        int count = *Pointer<uint32_t>(model.address + model[10] + 8);
        for (int i2 = 0; turn(i2 < count); i2++)
        {
            int triangleCount = words[1];
            words += 3;
            int flag2 = 0;
            int i3 = 0;
            copyBytes(values2, 0x250ee0, 16);
            while (turn(i3 < triangleCount))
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
                int address = int((vuData + (i + 8)).address);
                int i4 = 0;
                for (; turn(i4 < 10 && i3 < triangleCount); words2 += 9, i4++, i3 += 3)
                {
                    *Pointer<Quad>(address) = values2[0];
                    *Pointer<Quad>(address + 16) = values2[0];
                    *Pointer<Quad>(address + 32) = values2[0];
                    *Pointer<Quad>(address + 48) = *Pointer<Quad>(model.address + vertexOffset + (*words2 << 4));
                    *Pointer<Quad>(address + 64) = *Pointer<Quad>(model.address + vertexOffset + (words2[3] << 4));
                    *Pointer<Quad>(address + 80) = *Pointer<Quad>(model.address + vertexOffset + (words2[6] << 4));
                    address += 96;
                }
                words = words + i4 * 9;
                vuData[i + 4] |= i4;
                vuData[i + 3] |= (i4 * 6 + 1) << 16;
                vuData[i + 8 + i4 * 24] = 0;
                vuData[i + 8 + i4 * 24 + 1] = 0;
                vuData[i + 8 + i4 * 24 + 2] = 0;
                if (!flag2)
                {
                    if (flag)
                    {
                        vuData[i + 8 + i4 * 24 + 3] = 0x14000000;
                        i = i + 8 + i4 * 24 + 4;
                        flag = 0;
                    }
                    else
                    {
                        vuData[i + 8 + i4 * 24 + 3] = 0x14000001;
                        i = i + 8 + i4 * 24 + 4;
                    }
                    flag2 = 1;
                }
                else
                {
                    vuData[i + 8 + i4 * 24 + 3] = 0x17000000;
                    i = i + 8 + i4 * 24 + 4;
                }
            }
            *(vuData + i).as<Quad>() = values[0];
            i += 4;
        }
        self->vuDataSize = i >> 2;
        return self->vuDataSize;
    }
    DC_REPLACED(0x136530);
}
