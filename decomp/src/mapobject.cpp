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
    DC_FUNCTION(0x157970, "__ct__10CMapObjectFv", Pointer<CMapObject>, CMapObject_construct, (Pointer<CMapObject> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = CObjectFrameVtable;
        CObjectFrame_Initialize(self, 0);
        self->vtable = CMapObjectVtable.as<CObjectFrameVtbl>();
        CMapObject_Initialize(self);
        return self;
    }

    // void CMapObject::Initialize(): a map object reset.
    DC_FUNCTION(0x157910, "Initialize__10CMapObjectFv", void, CMapObject_Initialize, (Pointer<CMapObject> self))
    {
        CObjectFrame_Initialize(self, 0);
        self->index = -1;
        self->category = -1;
        self->shadowFrame = nullptr;
        self->shadeFrame = nullptr;
        self->collisionFrame = nullptr;
        self->collisionFrame2 = nullptr;
        self->shadowY = -8.0f;
    }

    // CMapParts::CMapParts(): a map part set up (CMapObject's, then its own vtable).
    DC_FUNCTION(0x19a960, "__ct__9CMapPartsFv", Pointer<CMapParts>, CMapParts_construct, (Pointer<CMapParts> self))
    {
        CMapObject_construct(self);
        self->vtable = CMapPartsVtable.as<CObjectFrameVtbl>();
        CMapParts_Initialize(self);
        return self;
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
        int effect = 0;
        for (;;)
        {
            if (effect >= 24)
            {
                self->word10C = 0;
                self->word110 = 0;
                return;
            }
            loopTurned();
            self->effectUsed[effect] = 0;
            self->effects[effect] = nullptr;
            effect++;
        }
    }

    // void CObjectFrame::Initialize(CFrameVu1 *): an object's frame set.
    DC_FUNCTION(0x157460, "Initialize__12CObjectFrameFP9CFrameVu1", void, CObjectFrame_Initialize, (Pointer<CObjectFrame> self, Pointer<CFrameVu1> frames))
    {
        CObject_Initialize(self, 1.0f);
        self->changed = 0;
        int frame2 = 1;
        self->visible = 1;
        self->frames[0] = frames.as<CFrame>();
        for (;;)
        {
            if (frame2 >= 4)
            {
                self->scaleX = 1.0f;
                self->scaleY = 1.0f;
                self->scaleZ = 1.0f;
                return;
            }
            loopTurned();
            self->frames[frame2] = nullptr;
            frame2++;
        }
    }

    // int CMapParts::CheckBox2(CBoxVu0 *): whether a box meets the part's bounds (in the part's frame).
    DC_FUNCTION(0x19aec0, "CheckBox2__9CMapPartsFP7CBoxVu0", int, CMapParts_CheckBox2, (Pointer<CMapParts> self, Pointer<BoxCorners> boxCorners))
    {
        Frame<0x100> frame;
        Pointer<FMatrix> m(frame + 0x60);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> vector3(frame + 0xb0);
        Pointer<FVector> vector4(frame + 0xc0);
        Pointer<FVector> vector5(frame + 0xd0);
        Pointer<FVector> vector6(frame + 0xe0);
        Pointer<FVector> vector7(frame + 0xf0);
        RotMatrixY(m, self->rotationY);
        sceVu0CopyVector(vector2, AddressOf(self, bboxMinX));
        sceVu0CopyVector(vector3, AddressOf(self, bboxMinX));
        sceVu0CopyVector(vector4, AddressOf(self, bboxMaxX));
        sceVu0CopyVector(vector5, AddressOf(self, bboxMaxX));
        vector3->z = self->bboxMaxZ;
        vector4->z = self->bboxMinZ;
        sceVu0CopyVector(vector, AddressOf(self, positionX));
        m->m33 = 1.0f;
        self->bboxMinW = 1.0f;
        self->bboxMaxW = 1.0f;
        sceVu0ApplyMatrix(vector2, m, vector2);
        sceVu0ApplyMatrix(vector3, m, vector3);
        sceVu0ApplyMatrix(vector4, m, vector4);
        sceVu0ApplyMatrix(vector5, m, vector5);
        VectorMaxMin3(vector6, vector7, vector2, vector3, vector4, vector5);
        if (vector6->x < boxCorners->minX)
            return 0;
        if (vector6->z < boxCorners->minZ)
            return 0;
        if (vector7->x > boxCorners->maxX)
            return 0;
        if (vector7->z <= boxCorners->maxZ)
            return 1;
        return 0;
    }

    // void CMapParts::DrawLOD(float *, int, int, int *): the part drawn at its level of detail (CObjectFrame::DrawLOD).
    DC_FUNCTION(0x19b0a0, "DrawLOD__9CMapPartsFPfiiPi", void, CMapParts_DrawLOD, (Pointer<CMapParts> self, Pointer<Float> a1, int a2, int a3, Pointer<int> out))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        if (self->index < 0)
            return;
        if (!self->shown)
            return;
        sceVu0CopyVector(vector, AddressOf(self, positionX));
        sceVu0CopyVector(vector4, AddressOf(self, rotationX));
        sceVu0CopyVector(vector2, vector);
        if (self->liftY > 0.0f)
        {
            vector2->w = 1.0f;
            sceVu0ApplyMatrix(vector3, AddressOf(g_mgRenderInfo, gap004[12]), vector2);
            Float z = vector3->z / 1000.0f;
            if (z < 0.1f)
                z = 0.02f;
            if (z > 2.0f)
                z = 2.0f;
            Float liftY = self->liftY;
            if (liftY <= 1.0f)
                vector2->y += z * liftY;
            else
                vector2->y += 0.1f;
        }
        sceVu0CopyVector(AddressOf(self, positionX), vector2);
        sceVu0CopyVector(AddressOf(self, rotationX), vector4);
        CObjectFrame_DrawLOD(self, a1, a2, a3, out);
        sceVu0CopyVector(AddressOf(self, positionX), vector);
    }

    // void CMapParts::DrawEffect(CCamera *, float, CEffectGroup *): the part's edit effect drawn when it has one.
    DC_FUNCTION(0x19b550, "DrawEffect__9CMapPartsFP7CCamerafP12CEffectGroup", void, CMapParts_DrawEffect, (Pointer<CMapParts> self, Pointer<CCamera> camera2, Float now, Pointer<CEffectGroup> group))
    {
        Frame<0x90> frame;
        Pointer<FVector> position(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        if (self->index < 0)
            return;
        if (!self->shown)
            return;
        for (int effect = 0; turn(effect < 24); effect++)
        {
            int effectUsed = self->effectUsed[effect];
            if (effectUsed < 0)
                return;
            if (effectUsed)
            {
                Pointer<EditEffectInfo> effects = self->effects[effect];
                if (effects && CheckEditEffect(effects, now))
                {
                    sceVu0CopyVector(position, AddressOf(self, positionX));
                    sceVu0CopyVector(vector, AddressOf(self, rotationX));
                    Pointer<CFrame> frame2 = self->frames[0];
                    if (frame2)
                    {
                        CFrame_SetPosition(frame2, position);
                        CFrame_SetRotation(self->frames[0], vector->x, vector->y, vector->z);
                    }
                    DrawEditEffect(effects, camera2, group);
                }
            }
        }
    }

    // void CDungeonParts::Draw(): a dungeon part drawn.
    DC_FUNCTION(0x1c16d0, "Draw__13CDungeonPartsFv", void, CDungeonParts_Draw, (Pointer<CDungeonParts> self))
    {
        Frame<0x60> frame;
        Pointer<FVector> position(frame + 0x50);
        for (int subFrame = 0; turn(subFrame < 6); subFrame++)
        {
            Pointer<CFrame> subFrames = self->subFrames[subFrame];
            if (subFrames)
            {
                int i = fptosi(Float(self->turns) + self->subTurns[subFrame]);
                if (i >= 4)
                    i -= 3;
                Float f = Float(i);
                if (3.0f == f)
                    f = -1.0f;
                CFrame_SetRotation(subFrames, 0.0f, 3.1415927f * (-90.0f * f) / 180.0f, 0.0f);
                sceVu0CopyVector(position, AddressOf(self, posX));
                position->x += self->subOffsets[subFrame].x;
                position->y += self->subOffsets[subFrame].y;
                position->z += self->subOffsets[subFrame].z;
                position->w = 1.0f;
                CFrame_SetPosition(self->subFrames[subFrame], position);
                MGDraw(self->subFrames[subFrame]);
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
        sceVu0UnitMatrix(AddressOf(self, gap144[12]));
        sceVu0UnitMatrix(AddressOf(self, gap144[76]));
        sceVu0UnitMatrix(AddressOf(self, gap144[140]));
        int boxCorner = 0;
        int n;
        for (;;)
        {
            n = boxCorner < 8;
            if (!n)
                break;
            loopTurned();
            self->boxCorners[boxCorner].x = 0.0f;
            self->boxCorners[boxCorner].y = 0.0f;
            self->boxCorners[boxCorner].z = 0.0f;
            self->boxCorners[boxCorner].w = 1.0f;
            boxCorner++;
        }
        CFrameAttr_Initialize(AddressOf(self, attr));
        self->collisionFlags = Pointer<CFrame>(1);
        self->collision = nullptr;
        self->name = 0;
        self->rotType = 0;
        self->touched = 0;
        self->isReference = 0;
        return n;
    }

    // CDungeonParts::GetSearchFrame(char *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1c1590, "GetSearchFrame__13CDungeonPartsFPc", Pointer<CFrame>, CDungeonParts_GetSearchFrame, (Pointer<CDungeonParts> self, Pointer<char> stackString))
    {
        for (int subFrame = 0; turn(subFrame < 6); subFrame++)
        {
            Pointer<CFrame> subFrames = self->subFrames[subFrame];
            if (subFrames)
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(subFrames, stackString);
                if (frame2)
                    return frame2;
            }
        }
        Pointer<CFrame> mainFrame = self->mainFrame;
        if (mainFrame)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(mainFrame, stackString);
            if (frame2)
                return frame2;
        }
        Pointer<CFrame> extraFrame = self->extraFrame;
        if (extraFrame)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(extraFrame, stackString);
            if (frame2)
                return frame2;
        }
        return nullptr;
    }

    // CDungeonParts::SetHealZone(float *, float, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1c1670, "SetHealZone__13CDungeonPartsFPfff", void, CDungeonParts_SetHealZone, (Pointer<CDungeonParts> self, Pointer<Float> a1, Float healZoneWidth, Float healZoneDepth))
    {
        sceVu0CopyVector(AddressOf(self, healZonePos), a1);
        self->healZoneWidth = healZoneWidth;
        self->healZoneDepth = healZoneDepth;
        self->hasHealZone = 1;
    }

    // CDungeonParts::DrawCalc(int, int, int, int): it calls fptosi, CFrame::SetRotation, sceVu0CopyVector,
    // CFrame::SetPosition.
    DC_FUNCTION(0x1c1850, "DrawCalc__13CDungeonPartsFiiii", void, CDungeonParts_DrawCalc, (Pointer<CDungeonParts> self, int a1, int a2, int a3, int mapNumber))
    {
        Frame<0xa0> frame;
        Pointer<FVector> position(frame + 0x90);
        for (int subOffset = 0; turn(subOffset < 6); subOffset++)
        {
            Pointer<CFrame> subFrames = self->subFrames[subOffset];
            if (subFrames)
            {
                int i = fptosi(Float(self->turns) + self->subTurns[subOffset]);
                if (i >= 4)
                    i -= 3;
                Float f = Float(i);
                if (3.0f == f)
                    f = -1.0f;
                CFrame_SetRotation(subFrames, 0.0f, 3.1415927f * (-90.0f * f) / 180.0f, 0.0f);
                sceVu0CopyVector(position, AddressOf(self, posX));
                position->x += self->subOffsets[subOffset].x;
                position->y += self->subOffsets[subOffset].y;
                position->z += self->subOffsets[subOffset].z;
                position->w = 1.0f;
                CFrame_SetPosition(self->subFrames[subOffset], position);
            }
        }
        Pointer<CFrame> mainFrame = self->mainFrame;
        if (!mainFrame)
            return;
        if (mapNumber == 1)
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
        int i = fptosi(self->subTurns[0] + Float(self->mainTurns));
        if (i >= 4)
            i -= 3;
        if (i == 3)
            i = -1;
        CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
        sceVu0CopyVector(position, AddressOf(self, posX));
        position->x += self->subOffsets[0].x;
        position->y += self->subOffsets[0].y;
        position->z += self->subOffsets[0].z;
        position->w = 1.0f;
        CFrame_SetPosition(self->mainFrame, AddressOf(self, subOffsets[0]));
    }

    // CDungeonParts::initalize(): a leaf (no calls).
    DC_FUNCTION(0x1c1ba0, "initalize__13CDungeonPartsFv", void, CDungeonParts_initalize, (Pointer<CDungeonParts> self))
    {
        for (int subFrame = 0; turn(subFrame < 6); subFrame++)
        {
            self->subFrames[subFrame] = nullptr;
            self->subTurns[subFrame] = 0.0f;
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
    DC_FUNCTION(0x1c1e70, "ClearNPC_Cash__11CDungeonMapFv", void, CDungeonMap_ClearNPC_Cash, (Pointer<DngMap> self))
    {
        for (int npc = 0; turn(npc < 4); npc++)
            self->npcs[npc].drawCount = 0;
    }

    // CDungeonMap::ReservNPC_Draw(int, float, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1c1eb0, "ReservNPC_Draw__11CDungeonMapFifffi", void, CDungeonMap_ReservNPC_Draw, (Pointer<DngMap> self, int npc, Float x, Float y, Float z, int drawDirs))
    {
        if (!self->npcs[npc].setUp)
            return;
        if (!self->npcs[npc].on)
            return;
        if (!self->npcs[npc].chara.rootFrame)
            return;
        self->npcs[npc].drawPlaces[self->npcs[npc].drawCount].x = x;
        self->npcs[npc].drawPlaces[self->npcs[npc].drawCount].y = y;
        self->npcs[npc].drawPlaces[self->npcs[npc].drawCount].z = z;
        self->npcs[npc].drawDirs[self->npcs[npc].drawCount] = drawDirs;
        self->npcs[npc].drawCount++;
    }

    // CMapParts::SetRotY(int): a leaf (no calls).
    DC_FUNCTION(0x19a850, "SetRotY__9CMapPartsFi", void, CMapParts_SetRotY, (Pointer<CMapParts> self, int turns))
    {
        self->turns = turns;
        self->vtable->setRotationXyz(self, 0.0f, 0.5f * (3.1415927f * Float(turns)), 0.0f);
    }

    // CMapParts::GetRotY(): a leaf (no calls).
    DC_FUNCTION(0x19a8b0, "GetRotY__9CMapPartsFv", int, CMapParts_GetRotY, (Pointer<CMapParts> self))
    {
        return self->turns;
    }

    // CMapParts::FrameObjectOnOff(char *, int): it calls CMapObject::FrameObjectOnOff, CFrame::SearchFrame.
    DC_FUNCTION(0x19a9b0, "FrameObjectOnOff__9CMapPartsFPci", void, CMapParts_FrameObjectOnOff, (Pointer<CMapParts> self, Pointer<char> a1, int drawFlags))
    {
        CMapObject_FrameObjectOnOff(self, a1, drawFlags);
        Pointer<CFrame> subFrame = self->subFrame;
        if (!subFrame)
            return;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(subFrame, a1);
        if (!frame2)
            return;
        frame2->attr.drawFlags = drawFlags;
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
        switch (int(self->turns))
        {
        case -1:
            n = self->partsInfo->header->cellMap[a2 + height * (width - a1 - 1)];
            break;
        case 0:
            n = self->partsInfo->header->cellMap[a1 + a2 * width];
            break;
        case 1:
            n = self->partsInfo->header->cellMap[a1 * height + (height - a2) - 1];
            break;
        case 2:
            n = self->partsInfo->header->cellMap[width * (height - a2 - 1) + (width - a1) - 1];
            break;
        }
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
            int cellMap = int16_t(header->cellMap[i]);
            if (cellMap && cellMap < 128)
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
            int cellMap = int16_t(header->cellMap[i]);
            if (cellMap && cellMap == 129)
                return 1;
        }
        return 0;
    }

    // CMapParts::CheckBox(CBoxVu0 *): it calls RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin.
    DC_FUNCTION(0x19ad80, "CheckBox__9CMapPartsFP7CBoxVu0", int, CMapParts_CheckBox, (Pointer<CMapParts> self, Pointer<BoxCorners> boxCorners))
    {
        Frame<0x90> frame;
        Pointer<FMatrix> m(frame + 0x30);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        RotMatrixY(m, self->rotationY);
        sceVu0CopyVector(vector, AddressOf(self, positionX));
        m->m33 = 1.0f;
        self->bboxMinW = 1.0f;
        self->bboxMaxW = 1.0f;
        sceVu0ApplyMatrix(vector3, m, AddressOf(self, bboxMaxX));
        sceVu0ApplyMatrix(vector2, m, AddressOf(self, bboxMinX));
        VectorMaxMin(vector3, vector2, vector3, vector2);
        if (vector3->x < boxCorners->minX)
            return 0;
        if (vector3->z < boxCorners->minZ)
            return 0;
        if (vector2->x > boxCorners->maxX)
            return 0;
        if (vector2->z <= boxCorners->maxZ)
            return 1;
        return 0;
    }

    // CMapParts::DrawParts(float, float *, int, int, int *): it calls CheckEditEffect, MGGetAmbient, MGGetPLight,
    // sceVu0CopyMatrix, sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition and
    // others.
    DC_FUNCTION(0x19b260, "DrawParts__9CMapPartsFfPfiiPi", void, CMapParts_DrawParts, (Pointer<CMapParts> self, Float now, Pointer<Float> a2, int a3, int a4, Pointer<int> a5))
    {
        Frame<0x210> frame;
        Pointer<MapPartsDrawPartsFrame> mapPartsDrawPartsFrame(frame + 0x0);
        Pointer<FVector> color2(frame + 0xa0);
        Pointer<FVector> color3(frame + 0xb0);
        Pointer<FMatrix> light2(frame + 0xc0);
        Pointer<FMatrix> color4(frame + 0x100);
        Pointer<FMatrix> color5(frame + 0x140);
        Pointer<FMatrix> light3(frame + 0x180);
        Pointer<FVector> position(frame + 0x1c0);
        Pointer<FVector> vector(frame + 0x1d0);
        Pointer<FVector> vector2(frame + 0x1e0);
        Pointer<FVector> out(frame + 0x1f0);
        Pointer<FVector> delta(frame + 0x200);
        if (!self->shown)
            return;
        int flag = 0;
        int colour = 3;
        Float f = (self->bboxMaxX - self->bboxMinX + (self->bboxMaxZ - self->bboxMinZ)) * 0.25f;
        for (int lodDistance = 0; turn(lodDistance < 4); lodDistance++)
            mapPartsDrawPartsFrame->lodDistances[lodDistance] = f + a2[lodDistance];
        for (int effect = 0; turn(effect < 24); effect++)
        {
            int effectUsed = self->effectUsed[effect];
            if (effectUsed < 0)
                break;
            if (effectUsed)
            {
                Pointer<EditEffectInfo> effects = self->effects[effect];
                if (effects && effects->kind == 5 && CheckEditEffect(effects, now) && effects->frame)
                {
                    if (!flag)
                    {
                        MGGetAmbient(color2);
                        MGGetPLight(light2, color4);
                        sceVu0CopyMatrix(color5, color4);
                        sceVu0CopyMatrix(light3, light2);
                        sceVu0CopyVector(color3, color2);
                        sceVu0CopyVector(position, AddressOf(self, positionX));
                        sceVu0CopyVector(vector, AddressOf(self, rotationX));
                        Pointer<CFrame> frame2 = self->frames[0];
                        if (frame2)
                        {
                            CFrame_SetPosition(frame2, position);
                            CFrame_SetRotation(self->frames[0], vector->x, vector->y, vector->z);
                        }
                        flag = 1;
                    }
                    CFrame_GetWorldPosition(effects->frame, out, AddressOf(effects, gap024[12]));
                    sceVu0SubVector(delta, out, position);
                    sceVu0Normalize(delta, delta);
                    mapPartsDrawPartsFrame.as<TitleLightSet>()->dirX[colour + 48] = delta->x;
                    mapPartsDrawPartsFrame.as<TitleLightSet>()->dirY[colour + 48] = delta->y;
                    mapPartsDrawPartsFrame.as<TitleLightSet>()->dirZ[colour + 48] = delta->z;
                    mapPartsDrawPartsFrame->lights.colours[colour].x = effects->scaleX;
                    mapPartsDrawPartsFrame->lights.colours[colour].y = effects->scaleY;
                    mapPartsDrawPartsFrame->lights.colours[colour].z = effects->scaleZ;
                    mapPartsDrawPartsFrame->lights.colours[colour].w = 128.0f;
                    colour--;
                    if (colour < 0)
                        break;
                }
            }
        }
        if (flag)
            MGSetPLight(light2, color4);
        CMapParts_DrawLOD(self, vector2, a3, a4, a5);
        if (!flag)
            return;
        MGSetAmbient(color3);
        MGSetPLight(light3, color5);
    }

    // GetElementObjName(EDITPARTS_INFO *, char **, int, int): a leaf (no calls).
    DC_FUNCTION(0x19b680, "GetElementObjName__FP14EDITPARTS_INFOPPcii", void, GetElementObjName, (Pointer<EditPartsInfo> editPartsInfo2, Pointer<int> a1, int a2, int a3))
    {
        *Pointer<uint8_t>(*a1) = 0;
        if (!editPartsInfo2)
            return;
        if (a2 < 0)
            return;
        if (a2 >= 6)
            return;
        if (a3 < 0)
            return;
        if (a3 >= 4)
            return;
        Pointer<uint8_t> names = editPartsInfo2.as<EditPartPiece>()->names[a2 * 8 + a3 + 9];
        if (!names)
            return;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            int n = int8_t(*names);
            if (!n)
            {
                *Pointer<uint8_t>(a1[i] + i2) = 0;
                *Pointer<uint8_t>(a1[i + 1]) = 0;
                return;
            }
            loopTurned();
            if (int8_t(n) == 32)
            {
                *Pointer<uint8_t>(a1[i] + i2) = 0;
                i2 = 0;
                i++;
            }
            else
            {
                *Pointer<uint8_t>(a1[i] + i2) = n;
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
        Pointer<FVector> position(frame + 0x40);
        Pointer<FVector> vector(frame + 0x50);
        if (!self->shown)
            return;
        if (!self->shadowFrame)
            return;
        copyBytes(vector, 0x2540c0, 16);
        self->vtable->getRotationPtr(self, position);
        CFrame_SetRotation(self->shadowFrame, position->x, position->y, position->z);
        sceVu0CopyVector(position, AddressOf(self, position));
        CFrame_SetPosition(self->shadowFrame, position);
        if (a1)
        {
            position->y += self->shadowY;
            MGDrawShadowFast2(self->shadowFrame, position, vector);
            return;
        }
        position->y += self->shadowY;
        MGDrawShadow(self->shadowFrame, position, vector);
    }

    // CMapObject::DrawShade(): it calls CFrame::SetRotation, sceVu0CopyVector, CFrame::SetPosition, MGDrawShade.
    DC_FUNCTION(0x157870, "DrawShade__10CMapObjectFv", void, CMapObject_DrawShade, (Pointer<CMapObject> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> position(frame + 0x20);
        if (!self->shown)
            return;
        if (!self->shadeFrame)
            return;
        self->vtable->getRotationPtr(self, position);
        CFrame_SetRotation(self->shadeFrame, position->x, position->y, position->z);
        sceVu0CopyVector(position, AddressOf(self, position));
        CFrame_SetPosition(self->shadeFrame, position);
        MGDrawShade(self->shadeFrame);
    }

    // CObjectFrame::SetRotation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x157a20, "SetRotation__12CObjectFrameFfff", void, CObjectFrame_SetRotation2, (Pointer<CObjectFrame> self, Float rotX, Float rotY, Float rotZ))
    {
        self->rotX = rotX;
        self->rotY = rotY;
        self->rotZ = rotZ;
        self->changed = 1;
    }

    // CDungeonMap::SetNPC(int, unsigned int *, int, float *, float *, int, int, CDataAlloc2<1> *): it calls
    // CFrameAttr::CFrameAttr, CTexAnimeData::Initialize, CCharacter::InitializeTexAnime, printf, CFrame::SetAttr,
    // SetFrameAttr, sceVu0CopyVector.
    DC_FUNCTION(0x1c1c00, "SetNPC__11CDungeonMapFiPUiiPfPfiiP14CDataAlloc2<1>", void, CDungeonMap_SetNPC, (Pointer<DngMap> self, int npc, Pointer<int> packFile, int teigiPartsCount, Pointer<Float> a4, Pointer<Float> a5, int a6, int motionNo, int a8))
    {
        Frame<0x130> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0xd0);
        uint32_t n = a4.address;
        uint32_t n2 = a5.address;
        uint32_t on = a6;
        if (self->npcs[npc].setUp)
            return;
        if (npc >= 4)
            return;
        if (npc < 0)
            return;
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        for (int i = 0; turn(i < 32); i++)
            CTexAnimeData_Initialize(BtNPCTexAnimeData + (i * 88 + npc * 2816));
        CCharacter_InitializeTexAnime(AddressOf(self, npcs[npc]), BtNPCTexAnimeData + npc * 2816, 32);
        self->npcs[npc].chara.vtable->loadPackData2(AddressOf(self, npcs[npc]), packFile, 0x29bdf8 /* "info.cfg" */, a8, npc + 64, a8, 0);
        if (!self->npcs[npc].chara.rootFrame)
            printf(0x29be10 /* "******* NPCEntryErr\n" */);
        CFrame_SetAttr(self->npcs[npc].chara.rootFrame, frameAttributes, 1, 64);
        SetFrameAttr(self->npcs[npc].chara.rootFrame, 1);
        sceVu0CopyVector(AddressOf(self, npcs[npc].place), n);
        sceVu0CopyVector(AddressOf(self, npcs[npc].turn), n2);
        self->npcs[npc].word11D0 = teigiPartsCount;
        self->npcs[npc].on = on;
        self->npcs[npc].setUp = 1;
        self->npcs[npc].word11DC = motionNo;
        self->npcs[npc].chara.motionNo = motionNo;
        self->npcs[npc].chara.motionFlags = 0;
        self->npcs[npc].chara.motionOverride = -1.0f;
    }

    // CObjectFrame::SetMoment(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x1579e0, "SetMoment__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetMoment, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        Pointer<Quad> values(frame + 0x0);
        values[1] = *Pointer<Quad>(a1);
        values[0] = values[1];
        *AddressOf(self, moment).as<Quad>() = values[1];
        self->changed = 1;
    }

    // CObjectFrame::SetRotation(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157a40, "SetRotation__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotation, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        Pointer<Quad> values(frame + 0x0);
        values[1] = *Pointer<Quad>(a1);
        values[0] = values[1];
        *AddressOf(self, rotX).as<Quad>() = values[1];
        self->changed = 1;
    }

    // CObjectFrame::SetRotVelocity(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157a80, "SetRotVelocity__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotVelocity, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        Pointer<Quad> values(frame + 0x0);
        values[1] = *Pointer<Quad>(a1);
        values[0] = values[1];
        *AddressOf(self, rotVelocity).as<Quad>() = values[1];
        self->changed = 1;
    }

    // LoadMapObject(CMapParts *, unsigned int **, CDataAlloc2<1> *): it calls LoadMDSFileLOD, CFrameAttr::CFrameAttr,
    // CFrame::SetAttr, SetFrameAttr, CObjectFrame::SetFrame, LoadMDSFile, LoadCollisionFile.
    DC_FUNCTION(0x19b790, "LoadMapObject__FP9CMapPartsPPUiP14CDataAlloc2<1>", void, LoadMapObject2, (Pointer<CMapParts> mapParts, Pointer<int> a1, int alloc))
    {
        Frame<0xe0> frame;
        Pointer<LoadMapObjectFrame> loadMapObjectFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x80);
        LoadMDSFileLOD(AddressOf(loadMapObjectFrame, lodFrames[0]), a1, alloc, 1);
        CFrameAttr_construct(frameAttributes);
        int lodFrame = 1;
        frameAttributes->renderByte = 1;
        frameAttributes->scissor = 0;
        frameAttributes->alphaRef = 64;
        while (turn(lodFrame < 4))
        {
            Pointer<CFrame> lodFrame2 = loadMapObjectFrame->lodFrames[lodFrame];
            if (lodFrame2)
            {
                CFrame_SetAttr(lodFrame2, frameAttributes, 1, 68);
                SetFrameAttr(loadMapObjectFrame->lodFrames[lodFrame], 1);
            }
            lodFrame++;
        }
        frameAttributes->attrFloat = 100.0f;
        frameAttributes->scissor = 1;
        CFrame_SetAttr(loadMapObjectFrame->lodFrames[0], frameAttributes, 1, 0);
        SetFrameAttr(loadMapObjectFrame->lodFrames[0], 1);
        for (int frame2 = 0; turn(frame2 < 4); frame2++)
            CObjectFrame_SetFrame(mapParts, loadMapObjectFrame->lodFrames[frame2], frame2);
        int file = a1[4];
        if (file)
            mapParts->extraModelA = LoadMDSFile2(file, alloc, 14, 0, 0);
        int mdsHeader = a1[5];
        if (mdsHeader)
            mapParts->collisionFrame = Pointer<CFrame>(LoadCollisionFile2(mdsHeader, alloc));
        else
            mapParts->collisionFrame = nullptr;
        int file2 = a1[6];
        if (file2)
            mapParts->extraModelB = LoadMDSFile2(file2, alloc, 0, 0, 0);
        int file3 = a1[7];
        if (file3)
            mapParts->subFrame = LoadMDSFile2(file3, alloc, 0, 0, 0).as<CFrame>();
        int mdsHeader2 = a1[8];
        if (!mdsHeader2)
            return;
        mapParts->collisionFrame2 = Pointer<CFrame>(LoadCollisionFile2(mdsHeader2, alloc));
    }

    // CFrameAttr::CFrameAttr(): it calls CFrameAttr::Initialize.
    DC_FUNCTION(0x127d40, "__ct__10CFrameAttrFv", int, CFrameAttr_construct, (int self))
    {
        CFrameAttr_Initialize(self);
        return self;
    }
}
