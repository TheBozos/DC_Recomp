// The map's objects: CMapObject's and CMapParts' constructors and Initialize, CObjectFrame's Initialize (the frame a
// map object is drawn with) and CFrame's; a part's box check (CheckBox2), its draw at its level of detail and its edit
// effect's draw, and CDungeonParts' draw.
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

    // CMapObject::CMapObject(): a map object set up (CObject's, then its own vtable and fields).
    DC_FUNCTION(0x157970, "__ct__10CMapObjectFv", int, CMapObject_construct, (Pointer<CMapObject> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = CObjectFrameVtable;
        CObjectFrame_Initialize(self, 0);
        self->vtable = CMapObjectVtable.as<CObjectFrameVtbl>();
        CMapObject_Initialize(self);
        return self.address;
    }

    // void CMapObject::Initialize(): a map object reset.
    DC_FUNCTION(0x157910, "Initialize__10CMapObjectFv", void, CMapObject_Initialize, (Pointer<CMapObject> self))
    {
        CObjectFrame_Initialize(self, 0);
        self->index = -1;
        self->category = -1;
        self->shadowFrame = 0;
        self->shadeFrame = 0;
        self->collisionFrame = 0;
        self->collisionFrame2 = 0;
        self->shadowY = -8.0f;
    }

    // CMapParts::CMapParts(): a map part set up (CMapObject's, then its own vtable).
    DC_FUNCTION(0x19a960, "__ct__9CMapPartsFv", int, CMapParts_construct, (Pointer<CMapParts> self))
    {
        CMapObject_construct(self);
        self->vtable = CMapPartsVtable.as<CObjectFrameVtbl>();
        CMapParts_Initialize(self);
        return self.address;
    }

    // void CMapParts::Initialize(): a map part reset.
    DC_FUNCTION(0x19a8c0, "Initialize__9CMapPartsFv", void, CMapParts_Initialize, (Pointer<CMapParts> self))
    {
        CMapObject_Initialize(self);
        self->partsInfo = nullptr;
        self->lastLodFrame = 0;
        self->word100 = 0;
        self->subFrame = nullptr;
        self->word1D4 = 0;
        self->unitSize = 0.0f;
        self->turns = 0;
        self->word114 = 0;
        self->partsKind = 0;
        self->areaNo = -1;
        self->partsNo = -1;
        self->liftY = 0.0f;
        self->word120 = -1.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
            {
                self->word10C = 0;
                self->word110 = 0;
                return;
            }
            loopTurned();
            self->effectUsed[i] = 0;
            self->effects[i] = nullptr;
            i++;
        }
    }

    // void CObjectFrame::Initialize(CFrameVu1 *): an object's frame set.
    DC_FUNCTION(0x157460, "Initialize__12CObjectFrameFP9CFrameVu1", void, CObjectFrame_Initialize, (Pointer<CObjectFrame> self, int a1))
    {
        CObject_Initialize(self, 1.0f);
        self->changed = 0;
        int i = 1;
        self->visible = 1;
        self->frames[0] = Pointer<CFrameVu1>(a1);
        for (;;)
        {
            if (i >= 4)
            {
                self->scaleX = 1.0f;
                self->scaleY = 1.0f;
                self->scaleZ = 1.0f;
                return;
            }
            loopTurned();
            self->frames[i] = nullptr;
            i++;
        }
    }

    // int CMapParts::CheckBox2(CBoxVu0 *): whether a box meets the part's bounds (in the part's frame).
    DC_FUNCTION(0x19aec0, "CheckBox2__9CMapPartsFP7CBoxVu0", int, CMapParts_CheckBox2, (Pointer<CMapParts> self, Pointer<BoxCorners> a1))
    {
        Frame<0x100> frame;
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        RotMatrixY(matrix, self->rotationY);
        sceVu0CopyVector(frame + 0xa0, int(AddressOf(self, bboxMinX).address));
        sceVu0CopyVector(vector.address, int(AddressOf(self, bboxMinX).address));
        sceVu0CopyVector(vector2.address, int(AddressOf(self, bboxMaxX).address));
        sceVu0CopyVector(frame + 0xd0, int(AddressOf(self, bboxMaxX).address));
        vector->z = self->bboxMaxZ;
        vector2->z = self->bboxMinZ;
        sceVu0CopyVector(frame + 0x90, int(AddressOf(self, positionX).address));
        matrix->m33 = 1.0f;
        self->bboxMinW = 1.0f;
        self->bboxMaxW = 1.0f;
        sceVu0ApplyMatrix(frame + 0xa0, matrix.address, frame + 0xa0);
        sceVu0ApplyMatrix(vector.address, matrix.address, vector.address);
        sceVu0ApplyMatrix(vector2.address, matrix.address, vector2.address);
        sceVu0ApplyMatrix(frame + 0xd0, matrix.address, frame + 0xd0);
        VectorMaxMin3(frame + 0xe0, frame + 0xf0, frame + 0xa0, vector, vector2, frame + 0xd0);
        if (asFloat(*Pointer<uint32_t>(frame + 0xe0)) < a1->minX)
            return 0;
        if (asFloat(*Pointer<uint32_t>(frame + 0xe8)) < a1->minZ)
            return 0;
        if (asFloat(*Pointer<uint32_t>(frame + 0xf0)) > a1->maxX)
            return 0;
        if (asFloat(*Pointer<uint32_t>(frame + 0xf8)) <= a1->maxZ)
            return 1;
        return 0;
    }

    // void CMapParts::DrawLOD(float *, int, int, int *): the part drawn at its level of detail (CObjectFrame::DrawLOD).
    DC_FUNCTION(0x19b0a0, "DrawLOD__9CMapPartsFPfiiPi", void, CMapParts_DrawLOD, (Pointer<CMapParts> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        if (self->index < 0)
            return;
        if (!self->shown)
            return;
        sceVu0CopyVector(frame + 0x60, int(AddressOf(self, positionX).address));
        sceVu0CopyVector(frame + 0x90, int(AddressOf(self, rotationX).address));
        sceVu0CopyVector(vector.address, frame + 0x60);
        if (self->liftY > 0.0f)
        {
            vector->w = 1.0f;
            sceVu0ApplyMatrix(vector2.address, 0x1c75530, vector.address);
            Float f2 = vector2->z / 1000.0f;
            if (f2 < 0.1f)
                f2 = 0.02f;
            if (f2 > 2.0f)
                f2 = 2.0f;
            Float liftY = self->liftY;
            if (liftY <= 1.0f)
                vector->y += f2 * liftY;
            else
                vector->y += 0.1f;
        }
        sceVu0CopyVector(int(AddressOf(self, positionX).address), vector.address);
        sceVu0CopyVector(int(AddressOf(self, rotationX).address), frame + 0x90);
        CObjectFrame_DrawLOD(self, a1, a2, a3, a4);
        sceVu0CopyVector(int(AddressOf(self, positionX).address), frame + 0x60);
    }

    // void CMapParts::DrawEffect(CCamera *, float, CEffectGroup *): the part's edit effect drawn when it has one.
    DC_FUNCTION(0x19b550, "DrawEffect__9CMapPartsFP7CCamerafP12CEffectGroup", void, CMapParts_DrawEffect, (Pointer<CMapParts> self, int a1, Float a2, int a3))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x80);
        if (self->index < 0)
            return;
        if (!self->shown)
            return;
        for (int i = 0; turn(i < 24); i++)
        {
            int effectUsed = self->effectUsed[i];
            if (effectUsed < 0)
                return;
            if (effectUsed)
            {
                int effects = self->effects[i].address;
                if (effects && CheckEditEffect(effects, a2))
                {
                    sceVu0CopyVector(frame + 0x70, int(AddressOf(self, positionX).address));
                    sceVu0CopyVector(vector.address, int(AddressOf(self, rotationX).address));
                    int frames = self->frames[0].address;
                    if (frames)
                    {
                        CFrame_SetPosition(frames, frame + 0x70);
                        CFrame_SetRotation(self->frames[0], vector->x, vector->y, vector->z);
                    }
                    DrawEditEffect(effects, a1, a3);
                }
            }
        }
    }

    // void CDungeonParts::Draw(): a dungeon part drawn.
    DC_FUNCTION(0x1c16d0, "Draw__13CDungeonPartsFv", void, CDungeonParts_Draw, (Pointer<CDungeonParts> self))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        for (int i = 0; turn(i < 6); i++)
        {
            int subFrames = self->subFrames[i].address;
            if (subFrames)
            {
                int fptosi2 = fptosi(Float(self->turns) + self->subTurns[i]);
                if (fptosi2 >= 4)
                    fptosi2 -= 3;
                Float f2 = Float(fptosi2);
                if (3.0f == f2)
                    f2 = -1.0f;
                CFrame_SetRotation(subFrames, 0.0f, 3.1415927f * (-90.0f * f2) / 180.0f, 0.0f);
                sceVu0CopyVector(vector.address, int(AddressOf(self, posX).address));
                vector->x += self->subOffsets[i].x;
                vector->y += self->subOffsets[i].y;
                vector->z += self->subOffsets[i].z;
                vector->w = 1.0f;
                CFrame_SetPosition(self->subFrames[i], vector);
                MGDraw(self->subFrames[i]);
            }
        }
    }

    // void CFrame::Initialize(): a frame reset (its attributes, unit matrices, its position and rotation zero).
    DC_FUNCTION(0x127d70, "Initialize__6CFrameFv", int, CFrame_Initialize, (Pointer<CFrame> self))
    {
        self->matrixValid = 0;
        self->noRotation = 1;
        self->word140 = nullptr;
        self->brother = nullptr;
        self->child = nullptr;
        self->parent = nullptr;
        self->scaleW = 1.0f;
        self->scaleZ = 1.0f;
        self->scaleY = 1.0f;
        self->scaleX = 1.0f;
        self->posW = 0;
        self->posZ = 0.0f;
        self->posY = 0.0f;
        self->posX = 0.0f;
        self->word23C = 0;
        self->rotZ = 0.0f;
        self->rotY = 0.0f;
        self->rotX = 0.0f;
        self->boxAZ = 0.0f;
        self->boxAY = 0.0f;
        self->boxAX = 0.0f;
        self->boxBZ = 0.0f;
        self->boxBY = 0.0f;
        self->boxBX = 0.0f;
        sceVu0UnitMatrix(int(AddressOf(self, gap144[12]).address));
        sceVu0UnitMatrix(int(AddressOf(self, gap144[76]).address));
        sceVu0UnitMatrix(int(AddressOf(self, gap144[140]).address));
        int i = 0;
        int n;
        for (;;)
        {
            n = i < 8;
            if (!n)
                break;
            loopTurned();
            self->boxCorners[i].x = 0.0f;
            self->boxCorners[i].y = 0.0f;
            self->boxCorners[i].z = 0.0f;
            self->boxCorners[i].w = 1.0f;
            i++;
        }
        CFrameAttr_Initialize(AddressOf(self, attr));
        self->collisionFlags = 1;
        self->collision = nullptr;
        self->name = 0;
        self->rotType = 0;
        self->touched = 0;
        self->isReference = 0;
        return n;
    }

    // CDungeonParts::GetSearchFrame(char *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1c1590, "GetSearchFrame__13CDungeonPartsFPc", int, CDungeonParts_GetSearchFrame, (Pointer<CDungeonParts> self, int a1))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            int subFrames = self->subFrames[i].address;
            if (subFrames)
            {
                int frame2 = CFrame_SearchFrame(subFrames, a1);
                if (frame2)
                    return frame2;
            }
        }
        int mainFrame = self->mainFrame.address;
        if (mainFrame)
        {
            int frame2 = CFrame_SearchFrame(mainFrame, a1);
            if (frame2)
                return frame2;
        }
        int extraFrame = self->extraFrame.address;
        if (extraFrame)
        {
            int frame2 = CFrame_SearchFrame(extraFrame, a1);
            if (frame2)
                return frame2;
        }
        return 0;
    }

    // CDungeonParts::SetHealZone(float *, float, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1c1670, "SetHealZone__13CDungeonPartsFPfff", void, CDungeonParts_SetHealZone, (Pointer<CDungeonParts> self, int a1, Float a2, Float a3))
    {
        sceVu0CopyVector(int(AddressOf(self, healZonePos).address), a1);
        self->healZoneWidth = a2;
        self->healZoneDepth = a3;
        self->hasHealZone = 1;
    }

    // CDungeonParts::DrawCalc(int, int, int, int): it calls fptosi, CFrame::SetRotation, sceVu0CopyVector,
    // CFrame::SetPosition.
    DC_FUNCTION(0x1c1850, "DrawCalc__13CDungeonPartsFiiii", void, CDungeonParts_DrawCalc, (Pointer<CDungeonParts> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        for (int i = 0; turn(i < 6); i++)
        {
            int subFrames = self->subFrames[i].address;
            if (subFrames)
            {
                int fptosi2 = fptosi(Float(self->turns) + self->subTurns[i]);
                if (fptosi2 >= 4)
                    fptosi2 -= 3;
                Float f2 = Float(fptosi2);
                if (3.0f == f2)
                    f2 = -1.0f;
                CFrame_SetRotation(subFrames, 0.0f, 3.1415927f * (-90.0f * f2) / 180.0f, 0.0f);
                sceVu0CopyVector(vector.address, int(AddressOf(self, posX).address));
                vector->x += self->subOffsets[i].x;
                vector->y += self->subOffsets[i].y;
                vector->z += self->subOffsets[i].z;
                vector->w = 1.0f;
                CFrame_SetPosition(self->subFrames[i], vector);
            }
        }
        int mainFrame = self->mainFrame.address;
        if (!mainFrame)
            return;
        if (a4 == 1)
        {
            int i = a3 + self->mainTurns;
            if (i >= 4)
                i -= 3;
            if (i == 3)
                i = -1;
            CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
            CFrame_SetPosition2(self->mainFrame, 160.0f * Float(a1), 0.0f, 160.0f * Float(a2));
            return;
        }
        int fptosi2 = fptosi(self->subTurns[0] + Float(self->mainTurns));
        if (fptosi2 >= 4)
            fptosi2 -= 3;
        if (fptosi2 == 3)
            fptosi2 = -1;
        CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(fptosi2)) / 180.0f, 0.0f);
        sceVu0CopyVector(vector.address, int(AddressOf(self, posX).address));
        vector->x += self->subOffsets[0].x;
        vector->y += self->subOffsets[0].y;
        vector->z += self->subOffsets[0].z;
        vector->w = 1.0f;
        CFrame_SetPosition(self->mainFrame, AddressOf(self, subOffsets[0]));
    }

    // CDungeonParts::initalize(): a leaf (no calls).
    DC_FUNCTION(0x1c1ba0, "initalize__13CDungeonPartsFv", void, CDungeonParts_initalize, (Pointer<CDungeonParts> self))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            self->subFrames[i] = nullptr;
            self->subTurns[i] = 0.0f;
        }
        self->half000 = 0;
        self->mainFrame = nullptr;
        self->extraFrame = nullptr;
        self->half008 = 0;
        self->mainTurns = 0;
        self->pointCount = 0;
        self->waterSet = 0;
        self->wordEC = 0;
        self->hasHealZone = 0;
        self->turns = 0;
    }

    // CDungeonMap::ClearNPC_Cash(): a leaf (no calls).
    DC_FUNCTION(0x1c1e70, "ClearNPC_Cash__11CDungeonMapFv", void, CDungeonMap_ClearNPC_Cash, (int self))
    {
        for (int i = 0; turn(i < 4); i++)
            Member(DngNpc, drawCount, uint32_t(i * 4912 + self + 53520)) = 0;
    }

    // CDungeonMap::ReservNPC_Draw(int, float, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1c1eb0, "ReservNPC_Draw__11CDungeonMapFifffi", void, CDungeonMap_ReservNPC_Draw, (Pointer<DngNpc> self, int a1, Float a2, Float a3, Float a4, int a5))
    {
        if (!Member(DngNpc, setUp, a1 * 4912 + self.address + 53188))
            return;
        if (!Member(DngNpc, on, a1 * 4912 + self.address + 53192))
            return;
        if (!Member(DngNpc, chara.rootFrame, a1 * 4912 + self.address + 48812))
            return;
        self->drawPlaces[a1 * 307 + Member(DngNpc, drawCount, a1 * 4912 + self.address + 53520) + 3039].x = a2;
        self->drawPlaces[a1 * 307 + Member(DngNpc, drawCount, a1 * 4912 + self.address + 53520) + 3039].y = a3;
        self->drawPlaces[a1 * 307 + Member(DngNpc, drawCount, a1 * 4912 + self.address + 53520) + 3039].z = a4;
        Member(DngNpc, drawDirs[0], (Member(DngNpc, drawCount, a1 * 4912 + self.address + 53520) << 2) + (a1 * 4912 + self.address) + 53456) = a5;
        Member(DngNpc, drawCount, a1 * 4912 + self.address + 53520)++;
    }

    // CMapParts::SetRotY(int): a leaf (no calls).
    DC_FUNCTION(0x19a850, "SetRotY__9CMapPartsFi", void, CMapParts_SetRotY, (Pointer<CMapParts> self, int a1))
    {
        self->turns = a1;
        callAt<void>(self->vtable->setRotationXyz, int(self.address), a1, Float(0.0f), Float(0.5f * (3.1415927f * Float(a1))), Float(0.0f));
    }

    // CMapParts::GetRotY(): a leaf (no calls).
    DC_FUNCTION(0x19a8b0, "GetRotY__9CMapPartsFv", int, CMapParts_GetRotY, (Pointer<CMapParts> self))
    {
        return self->turns;
    }

    // CMapParts::FrameObjectOnOff(char *, int): it calls CMapObject::FrameObjectOnOff, CFrame::SearchFrame.
    DC_FUNCTION(0x19a9b0, "FrameObjectOnOff__9CMapPartsFPci", void, CMapParts_FrameObjectOnOff, (Pointer<CMapParts> self, int a1, int a2))
    {
        CMapObject_FrameObjectOnOff(self, a1, a2);
        int subFrame = self->subFrame.address;
        if (!subFrame)
            return;
        Pointer<CFrame> frame2(CFrame_SearchFrame(subFrame, a1));
        if (!frame2)
            return;
        frame2->attr.drawFlags = a2;
    }

    // CMapParts::GetWidth(): a leaf (no calls).
    DC_FUNCTION(0x19aa20, "GetWidth__9CMapPartsFv", int, CMapParts_GetWidth, (Pointer<CMapParts> self))
    {
        Pointer<EditPartRecord> partsInfo = self->partsInfo;
        if (!partsInfo)
            return 1;
        int turns = self->turns;
        int i = turns & 1;
        if (turns < 0 && i)
            i -= 2;
        if (i)
            return partsInfo->depth;
        return partsInfo->width;
    }

    // CMapParts::GetHeight(): a leaf (no calls).
    DC_FUNCTION(0x19aa80, "GetHeight__9CMapPartsFv", int, CMapParts_GetHeight, (Pointer<CMapParts> self))
    {
        Pointer<EditPartRecord> partsInfo = self->partsInfo;
        if (!partsInfo)
            return 1;
        int turns = self->turns;
        int i = turns & 1;
        if (turns < 0 && i)
            i -= 2;
        if (i)
            return partsInfo->width;
        return partsInfo->depth;
    }

    // CMapParts::GetInfoData(int, int): it calls CMapParts::GetWidth, CMapParts::GetHeight.
    DC_FUNCTION(0x19aae0, "GetInfoData__9CMapPartsFii", int, CMapParts_GetInfoData, (Pointer<CMapParts> self, int a1, int a2))
    {
        if (!self->partsInfo)
            return 0;
        int n = 0;
        int width = CMapParts_GetWidth(self);
        int height = CMapParts_GetHeight(self);
        int turns = self->turns;
        if (turns != 2)
        {
            if (turns != 1)
            {
                if (turns)
                {
                    if (turns == -1)
                        n = *Pointer<uint8_t>(self->partsInfo->header->cellMap + a2 + height * (width - a1 - 1));
                }
                else
                    n = *Pointer<uint8_t>(self->partsInfo->header->cellMap + a1 + a2 * width);
            }
            else
                n = *Pointer<uint8_t>(a1 * height + (height - a2 + self->partsInfo->header->cellMap) - 1);
        }
        else
            n = *Pointer<uint8_t>(width * (height - a2 - 1) + (width - a1 + self->partsInfo->header->cellMap) - 1);
        return n;
    }

    // CMapParts::ChangeAltData(): a leaf (no calls).
    DC_FUNCTION(0x19ac40, "ChangeAltData__9CMapPartsFv", int, CMapParts_ChangeAltData, (Pointer<CMapParts> self))
    {
        Pointer<EditPartRecord> partsInfo = self->partsInfo;
        if (!partsInfo)
            return 0;
        Pointer<EditPartsInfoHeader> header = partsInfo->header;
        if (!header)
            return 0;
        for (int i = 0; turn(i < int(partsInfo->width * partsInfo->depth)); i++)
        {
            int n = int16_t(*Pointer<uint8_t>(header->cellMap + i));
            if (n && n < 128)
                return 1;
        }
        return 0;
    }

    // CMapParts::ChangeDigData(): a leaf (no calls).
    DC_FUNCTION(0x19ace0, "ChangeDigData__9CMapPartsFv", int, CMapParts_ChangeDigData, (Pointer<CMapParts> self))
    {
        Pointer<EditPartRecord> partsInfo = self->partsInfo;
        if (!partsInfo)
            return 0;
        Pointer<EditPartsInfoHeader> header = partsInfo->header;
        if (!header)
            return 0;
        for (int i = 0; turn(i < int(partsInfo->width * partsInfo->depth)); i++)
        {
            int n = int16_t(*Pointer<uint8_t>(header->cellMap + i));
            if (n && n == 129)
                return 1;
        }
        return 0;
    }

    // CMapParts::CheckBox(CBoxVu0 *): it calls RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin.
    DC_FUNCTION(0x19ad80, "CheckBox__9CMapPartsFP7CBoxVu0", int, CMapParts_CheckBox, (Pointer<CMapParts> self, Pointer<BoxCorners> a1))
    {
        Frame<0x90> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        RotMatrixY(matrix, self->rotationY);
        sceVu0CopyVector(frame + 0x60, int(AddressOf(self, positionX).address));
        matrix->m33 = 1.0f;
        self->bboxMinW = 1.0f;
        self->bboxMaxW = 1.0f;
        sceVu0ApplyMatrix(vector2.address, matrix.address, int(AddressOf(self, bboxMaxX).address));
        sceVu0ApplyMatrix(vector.address, matrix.address, int(AddressOf(self, bboxMinX).address));
        VectorMaxMin(vector2, vector, vector2, vector);
        if (vector2->x < a1->minX)
            return 0;
        if (vector2->z < a1->minZ)
            return 0;
        if (vector->x > a1->maxX)
            return 0;
        if (vector->z <= a1->maxZ)
            return 1;
        return 0;
    }

    // CMapParts::DrawParts(float, float *, int, int, int *): it calls CheckEditEffect, MGGetAmbient, MGGetPLight,
    // sceVu0CopyMatrix, sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition and
    // others.
    DC_FUNCTION(0x19b260, "DrawParts__9CMapPartsFfPfiiPi", void, CMapParts_DrawParts, (Pointer<CMapParts> self, Float a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x210> frame;
        Pointer<MapPartsDrawPartsFrame> mapPartsDrawPartsFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x1d0);
        Pointer<FVector> vector2(frame + 0x200);
        if (!self->shown)
            return;
        int n = 0;
        int i = 3;
        Float f2 = (self->bboxMaxX - self->bboxMinX + (self->bboxMaxZ - self->bboxMinZ)) * 0.25f;
        for (int i2 = 0; turn(i2 < 4); i2++)
            mapPartsDrawPartsFrame->lodDistances[i2] = f2 + asFloat(*Pointer<uint32_t>(a2 + i2 * 4));
        for (int i2 = 0; turn(i2 < 24); i2++)
        {
            int effectUsed = self->effectUsed[i2];
            if (effectUsed < 0)
                break;
            if (effectUsed)
            {
                Pointer<EditEffectInfo> effects = self->effects[i2];
                if (effects && effects->kind == 5 && CheckEditEffect(effects, a1) && effects->frame)
                {
                    if (!n)
                    {
                        MGGetAmbient(frame + 0xa0);
                        MGGetPLight(frame + 0xc0, frame + 0x100);
                        sceVu0CopyMatrix(frame + 0x140, frame + 0x100);
                        sceVu0CopyMatrix(frame + 0x180, frame + 0xc0);
                        sceVu0CopyVector(frame + 0xb0, frame + 0xa0);
                        sceVu0CopyVector(frame + 0x1c0, int(AddressOf(self, positionX).address));
                        sceVu0CopyVector(vector.address, int(AddressOf(self, rotationX).address));
                        int frames = self->frames[0].address;
                        if (frames)
                        {
                            CFrame_SetPosition(frames, frame + 0x1c0);
                            CFrame_SetRotation(self->frames[0], vector->x, vector->y, vector->z);
                        }
                        n = 1;
                    }
                    CFrame_GetWorldPosition(effects->frame, frame + 0x1f0, AddressOf(effects, gap024[12]));
                    sceVu0SubVector(vector2.address, frame + 0x1f0, frame + 0x1c0);
                    sceVu0Normalize(vector2.address, vector2.address);
                    Pointer<TitleLightSet>(mapPartsDrawPartsFrame.address)->dirX[i + 48] = vector2->x;
                    Pointer<TitleLightSet>(mapPartsDrawPartsFrame.address)->dirY[i + 48] = vector2->y;
                    Pointer<TitleLightSet>(mapPartsDrawPartsFrame.address)->dirZ[i + 48] = vector2->z;
                    mapPartsDrawPartsFrame->lights.colours[i].x = effects->scaleX;
                    mapPartsDrawPartsFrame->lights.colours[i].y = effects->scaleY;
                    mapPartsDrawPartsFrame->lights.colours[i].z = effects->scaleZ;
                    mapPartsDrawPartsFrame->lights.colours[i].w = 128.0f;
                    i--;
                    if (i < 0)
                        break;
                }
            }
        }
        if (n)
            MGSetPLight(frame + 0xc0, frame + 0x100);
        CMapParts_DrawLOD(self, frame + 0x1e0, a3, a4, a5);
        if (!n)
            return;
        MGSetAmbient(frame + 0xb0);
        MGSetPLight(frame + 0x180, frame + 0x140);
    }

    // GetElementObjName(EDITPARTS_INFO *, char **, int, int): a leaf (no calls).
    DC_FUNCTION(0x19b680, "GetElementObjName__FP14EDITPARTS_INFOPPcii", void, GetElementObjName, (Pointer<EditPartPiece> a0, int a1, int a2, int a3))
    {
        *Pointer<uint8_t>(*Pointer<uint32_t>(a1)) = 0;
        if (!a0)
            return;
        if (a2 < 0)
            return;
        if (a2 >= 6)
            return;
        if (a3 < 0)
            return;
        if (a3 >= 4)
            return;
        int names = a0->names[a2 * 8 + a3 + 9];
        if (!names)
            return;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(names));
            if (!n)
            {
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + i * 4) + i2) = 0;
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + ((i + 1) << 2))) = 0;
                return;
            }
            loopTurned();
            if (int8_t(n) == 32)
            {
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + i * 4) + i2) = 0;
                i2 = 0;
                i++;
            }
            else
            {
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + i * 4) + i2) = n;
                i2++;
            }
            names++;
        }
    }

    // CMapObject::DrawShadow(int): it calls CFrame::SetRotation, sceVu0CopyVector, CFrame::SetPosition,
    // MGDrawShadowFast2, MGDrawShadow.
    DC_FUNCTION(0x157760, "DrawShadow__10CMapObjectFi", void, CMapObject_DrawShadow, (Pointer<CMapObject> self, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        if (!self->shown)
            return;
        if (!self->shadowFrame)
            return;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x2540c0);
        callAt<void>(self->vtable->getRotationPtr, int(self.address), int(vector.address));
        CFrame_SetRotation(self->shadowFrame, vector->x, vector->y, vector->z);
        sceVu0CopyVector(vector.address, int(AddressOf(self, position).address));
        CFrame_SetPosition(self->shadowFrame, vector);
        if (a1)
        {
            vector->y += self->shadowY;
            MGDrawShadowFast2(self->shadowFrame, vector, frame + 0x50);
            return;
        }
        vector->y += self->shadowY;
        MGDrawShadow(self->shadowFrame, vector, frame + 0x50);
    }

    // CMapObject::DrawShade(): it calls CFrame::SetRotation, sceVu0CopyVector, CFrame::SetPosition, MGDrawShade.
    DC_FUNCTION(0x157870, "DrawShade__10CMapObjectFv", void, CMapObject_DrawShade, (Pointer<CMapObject> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        if (!self->shown)
            return;
        if (!self->shadeFrame)
            return;
        callAt<void>(self->vtable->getRotationPtr, int(self.address), int(vector.address));
        CFrame_SetRotation(self->shadeFrame, vector->x, vector->y, vector->z);
        sceVu0CopyVector(vector.address, int(AddressOf(self, position).address));
        CFrame_SetPosition(self->shadeFrame, vector);
        MGDrawShade(self->shadeFrame);
    }

    // CObjectFrame::SetRotation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x157a20, "SetRotation__12CObjectFrameFfff", void, CObjectFrame_SetRotation2, (Pointer<CObjectFrame> self, Float a1, Float a2, Float a3))
    {
        self->rotX = a1;
        self->rotY = a2;
        self->rotZ = a3;
        self->changed = 1;
    }

    // CDungeonMap::SetNPC(int, unsigned int *, int, float *, float *, int, int, CDataAlloc2<1> *): it calls
    // CFrameAttr::CFrameAttr, CTexAnimeData::Initialize, CCharacter::InitializeTexAnime, printf, CFrame::SetAttr,
    // SetFrameAttr, sceVu0CopyVector.
    DC_FUNCTION(0x1c1c00, "SetNPC__11CDungeonMapFiPUiiPfPfiiP14CDataAlloc2<1>", void, CDungeonMap_SetNPC, (int self, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8))
    {
        Frame<0x130> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0xd0);
        uint32_t n = a4;
        uint32_t n2 = a5;
        uint32_t n3 = a6;
        if (Member(DngNpc, setUp, uint32_t(a1 * 4912 + self + 53188)))
            return;
        if (a1 >= 4)
            return;
        if (a1 < 0)
            return;
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        for (int i = 0; turn(i < 32); i++)
            CTexAnimeData_Initialize(BtNPCTexAnimeData + (i * 88 + a1 * 2816));
        CCharacter_InitializeTexAnime(self + a1 * 4912 + 48624, BtNPCTexAnimeData + a1 * 2816, 32);
        callAt<void>(Pointer<CCharacter>(self + a1 * 4912 + 48624)->vtable->loadPackData2, int(self + a1 * 4912 + 48624), a2, int(0x29bdf8 /* "info.cfg" */), a8, int(a1 + 64), a8, 0, a7);
        if (!Member(DngNpc, chara.rootFrame, uint32_t(self + a1 * 4912 + 48812)))
            printf(int(0x29be10 /* "******* NPCEntryErr\n" */));
        CFrame_SetAttr(Member(DngNpc, chara.rootFrame, uint32_t(self + a1 * 4912 + 48812)), frameAttributes, 1, 64);
        SetFrameAttr(Member(DngNpc, chara.rootFrame, uint32_t(self + a1 * 4912 + 48812)), 1);
        sceVu0CopyVector(self + a1 * 4912 + 53152, n);
        sceVu0CopyVector(self + a1 * 4912 + 53168, n2);
        Member(DngNpc, word11D0, uint32_t(a1 * 4912 + self + 53184)) = a3;
        Member(DngNpc, on, uint32_t(a1 * 4912 + self + 53192)) = n3;
        Member(DngNpc, setUp, uint32_t(a1 * 4912 + self + 53188)) = 1;
        Member(DngNpc, word11DC, uint32_t(a1 * 4912 + self + 53196)) = a7;
        Member(DngNpc, chara.motionNo, uint32_t(a1 * 4912 + self + 51800)) = a7;
        Member(DngNpc, chara.motionFlags, uint32_t(a1 * 4912 + self + 51796)) = 0;
        Member(DngNpc, chara.motionOverride, uint32_t(a1 * 4912 + self + 51792)) = -1.0f;
    }

    // CObjectFrame::SetMoment(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x1579e0, "SetMoment__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetMoment, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(frame + 0x10);
        *Pointer<Quad>(int(AddressOf(self, moment).address)) = *Pointer<Quad>(frame + 0x10);
        self->changed = 1;
    }

    // CObjectFrame::SetRotation(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157a40, "SetRotation__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotation, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(frame + 0x10);
        *Pointer<Quad>(int(AddressOf(self, rotX).address)) = *Pointer<Quad>(frame + 0x10);
        self->changed = 1;
    }

    // CObjectFrame::SetRotVelocity(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157a80, "SetRotVelocity__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotVelocity, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(frame + 0x10);
        *Pointer<Quad>(int(AddressOf(self, rotVelocity).address)) = *Pointer<Quad>(frame + 0x10);
        self->changed = 1;
    }

    // LoadMapObject(CMapParts *, unsigned int **, CDataAlloc2<1> *): it calls LoadMDSFileLOD, CFrameAttr::CFrameAttr,
    // CFrame::SetAttr, SetFrameAttr, CObjectFrame::SetFrame, LoadMDSFile, LoadCollisionFile.
    DC_FUNCTION(0x19b790, "LoadMapObject__FP9CMapPartsPPUiP14CDataAlloc2<1>", void, LoadMapObject2, (Pointer<CMapParts> a0, int a1, int a2))
    {
        Frame<0xe0> frame;
        Pointer<LoadMapObjectFrame> loadMapObjectFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x80);
        LoadMDSFileLOD(frame + 0x70, a1, a2, 1);
        CFrameAttr_construct(frameAttributes);
        int i = 1;
        frameAttributes->renderByte = 1;
        frameAttributes->scissor = 0;
        frameAttributes->alphaRef = 64;
        while (turn(i < 4))
        {
            int n = *Pointer<uint32_t>(i * 4 + loadMapObjectFrame.address + 112);
            if (n)
            {
                CFrame_SetAttr(n, frameAttributes, 1, 68);
                SetFrameAttr(*Pointer<uint32_t>(i * 4 + loadMapObjectFrame.address + 112), 1);
            }
            i++;
        }
        frameAttributes->attrFloat = 100.0f;
        frameAttributes->scissor = 1;
        CFrame_SetAttr(loadMapObjectFrame->lodFrames[0], frameAttributes, 1, 0);
        SetFrameAttr(loadMapObjectFrame->lodFrames[0], 1);
        for (int i2 = 0; turn(i2 < 4); i2++)
            CObjectFrame_SetFrame(a0, loadMapObjectFrame->lodFrames[i2], i2);
        int n = *Pointer<uint32_t>(a1 + 16);
        if (n)
            a0->extraModelA = Pointer<CFrameVu1>(LoadMDSFile2(n, a2, 14, 0, 0));
        int n2 = *Pointer<uint32_t>(a1 + 20);
        if (n2)
            a0->collisionFrame = Pointer<CFrame>(LoadCollisionFile2(n2, a2));
        else
            a0->collisionFrame = nullptr;
        int n3 = *Pointer<uint32_t>(a1 + 24);
        if (n3)
            a0->extraModelB = Pointer<CFrameVu1>(LoadMDSFile2(n3, a2, 0, 0, 0));
        int n4 = *Pointer<uint32_t>(a1 + 28);
        if (n4)
            a0->subFrame = Pointer<CFrameVu1>(LoadMDSFile2(n4, a2, 0, 0, 0));
        int n5 = *Pointer<uint32_t>(a1 + 32);
        if (!n5)
            return;
        a0->collisionFrame2 = Pointer<CFrame>(LoadCollisionFile2(n5, a2));
    }

    // CFrameAttr::CFrameAttr(): it calls CFrameAttr::Initialize.
    DC_FUNCTION(0x127d40, "__ct__10CFrameAttrFv", int, CFrameAttr_construct, (int self))
    {
        CFrameAttr_Initialize(self);
        return self;
    }
}
