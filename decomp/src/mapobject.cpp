// The map's objects: CMapObject's and CMapParts' constructors and Initialize, CObjectFrame's Initialize (the frame a
// map object is drawn with) and CFrame's; a part's box check (CheckBox2), its draw at its level of detail and its edit
// effect's draw, and CDungeonParts' draw.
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // CMapObject::CMapObject(): a map object set up (CObject's, then its own vtable and fields).
    DC_FUNCTION(0x157970, "__ct__10CMapObjectFv", int, CMapObject_construct, (Pointer<CMapObject> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = 0x2a1530;
        CObjectFrame_Initialize(self, 0);
        self->vtable = 0x2a1490;
        CMapObject_Initialize(self);
        return self.address;
    }

    // void CMapObject::Initialize(): a map object reset.
    DC_FUNCTION(0x157910, "Initialize__10CMapObjectFv", int, CMapObject_Initialize, (Pointer<CMapObject> self))
    {
        int initialize = CObjectFrame_Initialize(self, 0);
        self->index = -1;
        self->category = -1;
        self->shadowFrame = 0;
        self->shadeFrame = 0;
        self->collisionFrame = 0;
        self->collisionFrame2 = 0;
        self->shadowY = Float(-8.0f).bits;
        return initialize;
    }

    // CMapParts::CMapParts(): a map part set up (CMapObject's, then its own vtable).
    DC_FUNCTION(0x19a960, "__ct__9CMapPartsFv", int, CMapParts_construct, (Pointer<CMapParts> self))
    {
        CMapObject_construct(self);
        self->vtable = 0x2a1680;
        CMapParts_Initialize(self);
        return self.address;
    }

    // void CMapParts::Initialize(): a map part reset.
    DC_FUNCTION(0x19a8c0, "Initialize__9CMapPartsFv", void, CMapParts_Initialize, (Pointer<CMapParts> self))
    {
        CMapObject_Initialize(self);
        self->partsInfo = 0;
        self->lastLodFrame = 0;
        self->word100 = 0;
        self->subFrame = 0;
        self->word1D4 = 0;
        self->unitSize = 0;
        self->turns = 0;
        self->word114 = 0;
        self->partsKind = 0;
        self->areaNo = -1;
        self->partsNo = -1;
        self->liftY = 0;
        self->word120 = Float(-1.0f).bits;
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
            Pointer<CMapParts> mapParts((i << 2) + self.address);
            mapParts->effectUsed[0] = 0;
            mapParts->effects[0] = 0;
            i++;
        }
    }

    // void CObjectFrame::Initialize(CFrameVu1 *): an object's frame set.
    DC_FUNCTION(0x157460, "Initialize__12CObjectFrameFP9CFrameVu1", int, CObjectFrame_Initialize, (Pointer<CObjectFrame> self, int a1))
    {
        CObject_Initialize(self, 1.0f);
        self->changed = 0;
        int i = 1;
        self->visible = 1;
        self->frames[0] = a1;
        for (;;)
        {
            if (i >= 4)
            {
                self->scaleX = Float(1.0f).bits;
                self->scaleY = Float(1.0f).bits;
                self->scaleZ = Float(1.0f).bits;
                return 0x3f800000;
            }
            loopTurned();
            self->frames[i] = 0;
            i++;
        }
    }

    // int CMapParts::CheckBox2(CBoxVu0 *): whether a box meets the part's bounds (in the part's frame).
    DC_FUNCTION(0x19aec0, "CheckBox2__9CMapPartsFP7CBoxVu0", int, CMapParts_CheckBox2, (Pointer<CMapParts> self, Pointer<BoxCorners> a1))
    {
        Frame<0x100> frame;
        RotMatrixY(frame + 0x60, asFloat(self->rotationY));
        sceVu0CopyVector(frame + 0xa0, self.address + 320);
        int n = frame + 0xb0;
        sceVu0CopyVector(n, self.address + 320);
        int n2 = frame + 0xc0;
        sceVu0CopyVector(n2, self.address + 304);
        int n3 = frame + 0xd0;
        sceVu0CopyVector(n3, self.address + 304);
        Member(FVector, z, frame + 0xb8) = self->bboxMaxZ;
        Member(FVector, z, frame + 0xc8) = self->bboxMinZ;
        sceVu0CopyVector(frame + 0x90, self.address + 16);
        Member(FMatrix, m33, frame + 0x9c) = Float(1.0f).bits;
        self->bboxMinW = 0x3f800000;
        self->bboxMaxW = 0x3f800000;
        int n4 = frame + 0xa0;
        sceVu0ApplyMatrix(n4, frame + 0x60, n4);
        sceVu0ApplyMatrix(n, frame + 0x60, n);
        sceVu0ApplyMatrix(n2, frame + 0x60, n2);
        sceVu0ApplyMatrix(n3, frame + 0x60, n3);
        VectorMaxMin3(frame + 0xe0, frame + 0xf0, frame + 0xa0, n, n2, n3);
        if (asFloat(*Pointer<uint32_t>(frame + 0xe0)) < asFloat(a1->minX))
            return 0;
        if (asFloat(*Pointer<uint32_t>(frame + 0xe8)) < asFloat(a1->minZ))
            return 0;
        if (asFloat(*Pointer<uint32_t>(frame + 0xf0)) > asFloat(a1->maxX))
            return 0;
        if (asFloat(*Pointer<uint32_t>(frame + 0xf8)) <= asFloat(a1->maxZ))
            return 1;
        return 0;
    }

    // void CMapParts::DrawLOD(float *, int, int, int *): the part drawn at its level of detail (CObjectFrame::DrawLOD).
    DC_FUNCTION(0x19b0a0, "DrawLOD__9CMapPartsFPfiiPi", void, CMapParts_DrawLOD, (Pointer<CMapParts> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        if (int(self->index) < 0)
            return;
        if (!self->shown)
            return;
        sceVu0CopyVector(frame + 0x60, self.address + 16);
        sceVu0CopyVector(frame + 0x90, self.address + 96);
        sceVu0CopyVector(frame + 0x70, frame + 0x60);
        if (asFloat(self->liftY) > 0.0f)
        {
            Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
            sceVu0ApplyMatrix(frame + 0x80, 0x1c75530, frame + 0x70);
            Float f = asFloat(Member(FVector, z, frame + 0x88)) / 1000.0f;
            if (f < asFloat(*Pointer<uint32_t>(0x2a1870)))
                f = asFloat(*Pointer<uint32_t>(0x2a1908));
            if (f > 2.0f)
                f = 2.0f;
            Float liftY = asFloat(self->liftY);
            if (liftY <= 1.0f)
                Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x74)) + f * liftY).bits;
            else
                Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x74)) + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
        }
        sceVu0CopyVector(self.address + 16, frame + 0x70);
        sceVu0CopyVector(self.address + 96, frame + 0x90);
        CObjectFrame_DrawLOD(self, a1, a2, a3, a4);
        sceVu0CopyVector(self.address + 16, frame + 0x60);
    }

    // void CMapParts::DrawEffect(CCamera *, float, CEffectGroup *): the part's edit effect drawn when it has one.
    DC_FUNCTION(0x19b550, "DrawEffect__9CMapPartsFP7CCamerafP12CEffectGroup", void, CMapParts_DrawEffect, (Pointer<CMapParts> self, int a1, Float a2, int a3))
    {
        Frame<0x90> frame;
        if (int(self->index) < 0)
            return;
        if (!self->shown)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            Pointer<CMapParts> mapParts((i << 2) + self.address);
            int effectUsed = mapParts->effectUsed[0];
            if (effectUsed < 0)
                return;
            if (effectUsed)
            {
                int effects = mapParts->effects[0];
                if (effects && CheckEditEffect(effects, a2))
                {
                    sceVu0CopyVector(frame + 0x70, self.address + 16);
                    sceVu0CopyVector(frame + 0x80, self.address + 96);
                    int frames = self->frames[0];
                    if (frames)
                    {
                        CFrame_SetPosition(frames, frame + 0x70);
                        CFrame_SetRotation(self->frames[0], asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, frame + 0x84)), asFloat(Member(FVector, z, frame + 0x88)));
                    }
                    DrawEditEffect(effects, a1, a3);
                }
            }
            i++;
        }
    }

    // void CDungeonParts::Draw(): a dungeon part drawn.
    DC_FUNCTION(0x1c16d0, "Draw__13CDungeonPartsFv", void, CDungeonParts_Draw, (Pointer<CDungeonParts> self))
    {
        Frame<0x60> frame;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            Pointer<CDungeonParts> dungeonParts((i << 2) + self.address);
            int n = dungeonParts.address + 432;
            int subFrames = dungeonParts->subFrames[0];
            if (subFrames)
            {
                int fptosi2 = fptosi(Float(int16_t(self->turns)) + asFloat(dungeonParts->subTurns[0]));
                if (fptosi2 >= 4)
                    fptosi2 -= 3;
                Float f = Float(fptosi2);
                if (3.0f == f)
                    f = -1.0f;
                CFrame_SetRotation(subFrames, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * f) / 180.0f, 0.0f);
                sceVu0CopyVector(frame + 0x50, self.address + 240);
                int n2 = (i << 4) + self.address;
                Pointer<FVector>(frame + 0x50)->x = (asFloat(Pointer<FVector>(frame + 0x50)->x) + asFloat(Pointer<FVector>(n2 + 272)->x)).bits;
                Member(FVector, y, frame + 0x54) = (asFloat(Member(FVector, y, frame + 0x54)) + asFloat(Member(FVector, y, uint32_t(n2 + 276)))).bits;
                Member(FVector, z, frame + 0x58) = (asFloat(Member(FVector, z, frame + 0x58)) + asFloat(Member(FVector, z, uint32_t(n2 + 280)))).bits;
                Member(FVector, w, frame + 0x5c) = Float(1.0f).bits;
                CFrame_SetPosition(Element(CDungeonParts, subFrames, uint32_t(n)), frame + 0x50);
                MGDraw(Element(CDungeonParts, subFrames, uint32_t(n)));
            }
            i++;
        }
    }

    // void CFrame::Initialize(): a frame reset (its attributes, unit matrices, its position and rotation zero).
    DC_FUNCTION(0x127d70, "Initialize__6CFrameFv", int, CFrame_Initialize, (Pointer<CFrame> self))
    {
        self->matrixValid = 0;
        self->noRotation = 1;
        self->word140 = 0;
        self->brother = 0;
        self->child = 0;
        self->parent = 0;
        self->scaleW = 0x3f800000;
        self->scaleZ = Float(1.0f).bits;
        self->scaleY = 0x3f800000;
        self->scaleX = 0x3f800000;
        self->posW = 0;
        self->posZ = 0;
        self->posY = 0;
        self->posX = 0;
        self->word23C = 0;
        self->rotZ = 0;
        self->rotY = 0;
        self->rotX = 0;
        self->boxAZ = 0;
        self->boxAY = 0;
        self->boxAX = 0;
        self->boxBZ = 0;
        self->boxBY = 0;
        self->boxBX = 0;
        sceVu0UnitMatrix(self.address + 336);
        sceVu0UnitMatrix(self.address + 400);
        sceVu0UnitMatrix(self.address + 464);
        int i = 0;
        int n;
        for (;;)
        {
            n = i < 8;
            if (!n)
                break;
            loopTurned();
            int n2 = (i << 4) + self.address;
            Pointer<FVector>(n2 + 48)->x = 0;
            Member(FVector, y, uint32_t(n2 + 52)) = 0;
            Member(FVector, z, uint32_t(n2 + 56)) = 0;
            Member(FVector, w, uint32_t(n2 + 60)) = Float(1.0f).bits;
            i++;
        }
        CFrameAttr_Initialize(self.address + 176);
        self->collisionFlags = 1;
        self->collision = 0;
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
            int subFrames = self->subFrames[i];
            if (subFrames)
            {
                int frame2 = CFrame_SearchFrame(subFrames, a1);
                if (frame2)
                    return frame2;
            }
        }
        int mainFrame = self->mainFrame;
        if (mainFrame)
        {
            int frame3 = CFrame_SearchFrame(mainFrame, a1);
            if (frame3)
                return frame3;
        }
        int extraFrame = self->extraFrame;
        if (extraFrame)
        {
            int frame4 = CFrame_SearchFrame(extraFrame, a1);
            if (frame4)
                return frame4;
        }
        return 0;
    }

    // CDungeonParts::SetHealZone(float *, float, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1c1670, "SetHealZone__13CDungeonPartsFPfff", void, CDungeonParts_SetHealZone, (Pointer<CDungeonParts> self, int a1, Float a2, Float a3))
    {
        sceVu0CopyVector(self.address + 400, a1);
        self->healZoneWidth = a2.bits;
        self->healZoneDepth = a3.bits;
        self->hasHealZone = 1;
    }

    // CDungeonParts::DrawCalc(int, int, int, int): it calls fptosi, CFrame::SetRotation, sceVu0CopyVector,
    // CFrame::SetPosition.
    DC_FUNCTION(0x1c1850, "DrawCalc__13CDungeonPartsFiiii", void, CDungeonParts_DrawCalc, (Pointer<CDungeonParts> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<CDungeonParts> dungeonParts((i << 2) + self.address);
            int n = dungeonParts.address + 432;
            int subFrames = dungeonParts->subFrames[0];
            if (subFrames)
            {
                int fptosi2 = fptosi(Float(int16_t(self->turns)) + asFloat(dungeonParts->subTurns[0]));
                if (fptosi2 >= 4)
                    fptosi2 -= 3;
                Float f = Float(fptosi2);
                if (3.0f == f)
                    f = -1.0f;
                CFrame_SetRotation(subFrames, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * f) / 180.0f, 0.0f);
                sceVu0CopyVector(frame + 0x90, self.address + 240);
                int n2 = (i << 4) + self.address;
                Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) + asFloat(Pointer<FVector>(n2 + 272)->x)).bits;
                Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) + asFloat(Member(FVector, y, uint32_t(n2 + 276)))).bits;
                Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, frame + 0x98)) + asFloat(Member(FVector, z, uint32_t(n2 + 280)))).bits;
                Member(FVector, w, frame + 0x9c) = Float(1.0f).bits;
                CFrame_SetPosition(Element(CDungeonParts, subFrames, uint32_t(n)), frame + 0x90);
            }
        }
        int mainFrame = self->mainFrame;
        if (!mainFrame)
            return;
        if (a4 == 1)
        {
            int i2 = a3 + int16_t(self->mainTurns);
            if (i2 >= 4)
                i2 -= 3;
            if (i2 == 3)
                i2 = -1;
            CFrame_SetRotation(mainFrame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i2)) / 180.0f, 0.0f);
            CFrame_SetPosition2(self->mainFrame, 160.0f * Float(a1), 0.0f, 160.0f * Float(a2));
            return;
        }
        int fptosi3 = fptosi(asFloat(self->subTurns[0]) + Float(int16_t(self->mainTurns)));
        if (fptosi3 >= 4)
            fptosi3 -= 3;
        if (fptosi3 == 3)
            fptosi3 = -1;
        CFrame_SetRotation(mainFrame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(fptosi3)) / 180.0f, 0.0f);
        sceVu0CopyVector(frame + 0x90, self.address + 240);
        Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) + asFloat(self->subOffsets[0].x)).bits;
        Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) + asFloat(self->subOffsets[0].y)).bits;
        Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, frame + 0x98)) + asFloat(self->subOffsets[0].z)).bits;
        Member(FVector, w, frame + 0x9c) = Float(1.0f).bits;
        CFrame_SetPosition(self->mainFrame, self.address + 272);
    }

    // CDungeonParts::initalize(): a leaf (no calls).
    DC_FUNCTION(0x1c1ba0, "initalize__13CDungeonPartsFv", void, CDungeonParts_initalize, (Pointer<CDungeonParts> self))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<CDungeonParts> dungeonParts((i << 2) + self.address);
            dungeonParts->subFrames[0] = 0;
            dungeonParts->subTurns[0] = 0;
        }
        self->half000 = 0;
        self->mainFrame = 0;
        self->extraFrame = 0;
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
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            Member(DngNpc, drawCount, uint32_t(i * 4912 + self + 53520)) = 0;
            i++;
        }
    }

    // CDungeonMap::ReservNPC_Draw(int, float, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1c1eb0, "ReservNPC_Draw__11CDungeonMapFifffi", void, CDungeonMap_ReservNPC_Draw, (int self, int a1, Float a2, Float a3, Float a4, int a5))
    {
        Pointer<DngNpc> dngNpc(a1 * 4912 + self);
        if (!Member(DngNpc, setUp, uint32_t(dngNpc.address + 53188)))
            return;
        if (!Member(DngNpc, on, uint32_t(dngNpc.address + 53192)))
            return;
        if (!Member(DngNpc, chara.rootFrame, uint32_t(dngNpc.address + 48812)))
            return;
        int n = dngNpc.address + 53520;
        dngNpc->drawPlaces[Member(DngNpc, drawCount, uint32_t(n)) + 3039].x = a2.bits;
        dngNpc->drawPlaces[Member(DngNpc, drawCount, uint32_t(n)) + 3039].y = a3.bits;
        dngNpc->drawPlaces[Member(DngNpc, drawCount, uint32_t(n)) + 3039].z = a4.bits;
        Member(DngNpc, drawDirs[0], uint32_t((Member(DngNpc, drawCount, uint32_t(n)) << 2) + dngNpc.address + 53456)) = a5;
        Member(DngNpc, drawCount, uint32_t(n))++;
    }

    // CMapParts::SetRotY(int): a leaf (no calls).
    DC_FUNCTION(0x19a850, "SetRotY__9CMapPartsFi", void, CMapParts_SetRotY, (Pointer<CMapParts> self, int a1))
    {
        self->turns = a1;
        callAt<void>(Pointer<CObjectFrameVtbl>(self->vtable)->setRotationXyz, int(self.address), a1, Float(0.0f), Float(0.5f * (asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(a1))), Float(0.0f));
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
        int subFrame = self->subFrame;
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
        Pointer<EditPartRecord> partsInfo(self->partsInfo);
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
        Pointer<EditPartRecord> partsInfo(self->partsInfo);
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
                        n = *Pointer<uint8_t>(*Pointer<uint32_t>(Pointer<EditPartRecord>(self->partsInfo)->header + 60) + a2 + height * (width - a1 - 1));
                }
                else
                    n = *Pointer<uint8_t>(*Pointer<uint32_t>(Pointer<EditPartRecord>(self->partsInfo)->header + 60) + a1 + a2 * width);
            }
            else
                n = *Pointer<uint8_t>(a1 * height + (height - a2 + *Pointer<uint32_t>(Pointer<EditPartRecord>(self->partsInfo)->header + 60)) - 1);
        }
        else
            n = *Pointer<uint8_t>(width * (height - a2 - 1) + (width - a1 + *Pointer<uint32_t>(Pointer<EditPartRecord>(self->partsInfo)->header + 60)) - 1);
        return n;
    }

    // CMapParts::ChangeAltData(): a leaf (no calls).
    DC_FUNCTION(0x19ac40, "ChangeAltData__9CMapPartsFv", int, CMapParts_ChangeAltData, (Pointer<CMapParts> self))
    {
        Pointer<EditPartRecord> partsInfo(self->partsInfo);
        if (!partsInfo)
            return 0;
        Pointer<EditPartsInfoHeader> header(partsInfo->header);
        if (!header)
            return 0;
        int i = 0;
        for (;;)
        {
            if (i >= int(partsInfo->width * partsInfo->depth))
                return 0;
            loopTurned();
            int n = int16_t(*Pointer<uint8_t>(header->cellMap + i));
            if (n && n < 128)
                return 1;
            i++;
        }
    }

    // CMapParts::ChangeDigData(): a leaf (no calls).
    DC_FUNCTION(0x19ace0, "ChangeDigData__9CMapPartsFv", int, CMapParts_ChangeDigData, (Pointer<CMapParts> self))
    {
        Pointer<EditPartRecord> partsInfo(self->partsInfo);
        if (!partsInfo)
            return 0;
        Pointer<EditPartsInfoHeader> header(partsInfo->header);
        if (!header)
            return 0;
        int i = 0;
        for (;;)
        {
            if (i >= int(partsInfo->width * partsInfo->depth))
                return 0;
            loopTurned();
            int n = int16_t(*Pointer<uint8_t>(header->cellMap + i));
            if (n && n == 129)
                return 1;
            i++;
        }
    }

    // CMapParts::CheckBox(CBoxVu0 *): it calls RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin.
    DC_FUNCTION(0x19ad80, "CheckBox__9CMapPartsFP7CBoxVu0", int, CMapParts_CheckBox, (Pointer<CMapParts> self, Pointer<BoxCorners> a1))
    {
        Frame<0x90> frame;
        RotMatrixY(frame + 0x30, asFloat(self->rotationY));
        sceVu0CopyVector(frame + 0x60, self.address + 16);
        Member(FMatrix, m33, frame + 0x6c) = Float(1.0f).bits;
        self->bboxMinW = 0x3f800000;
        self->bboxMaxW = 0x3f800000;
        sceVu0ApplyMatrix(frame + 0x80, frame + 0x30, self.address + 304);
        sceVu0ApplyMatrix(frame + 0x70, frame + 0x30, self.address + 320);
        int n = frame + 0x80;
        int n2 = frame + 0x70;
        VectorMaxMin(n, n2, n, n2);
        if (asFloat(Pointer<FVector>(frame + 0x80)->x) < asFloat(a1->minX))
            return 0;
        if (asFloat(Member(FVector, z, frame + 0x88)) < asFloat(a1->minZ))
            return 0;
        if (asFloat(Pointer<FVector>(frame + 0x70)->x) > asFloat(a1->maxX))
            return 0;
        if (asFloat(Member(FVector, z, frame + 0x78)) <= asFloat(a1->maxZ))
            return 1;
        return 0;
    }

    // CMapParts::DrawParts(float, float *, int, int, int *): it calls CheckEditEffect, MGGetAmbient, MGGetPLight,
    // sceVu0CopyMatrix, sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition and
    // others.
    DC_FUNCTION(0x19b260, "DrawParts__9CMapPartsFfPfiiPi", void, CMapParts_DrawParts, (Pointer<CMapParts> self, Float a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x210> frame;
        if (!self->shown)
            return;
        int n = 0;
        int i = 3;
        Float f = (asFloat(self->bboxMaxX) - asFloat(self->bboxMinX) + (asFloat(self->bboxMaxZ) - asFloat(self->bboxMinZ))) * 0.25f;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int n2 = i2 << 2;
            Pointer<MapPartsDrawPartsFrame>(n2 + (frame + 0))->lodDistances[0] = (f + asFloat(*Pointer<uint32_t>(a2 + n2))).bits;
        }
        for (int i3 = 0; turn(i3 < 24); i3++)
        {
            Pointer<CMapParts> mapParts((i3 << 2) + self.address);
            int effectUsed = mapParts->effectUsed[0];
            if (effectUsed < 0)
                break;
            if (effectUsed)
            {
                Pointer<EditEffectInfo> effects(mapParts->effects[0]);
                if (effects && effects->kind == 5 && CheckEditEffect(effects, a1) && effects->frame)
                {
                    if (!n)
                    {
                        MGGetAmbient(frame + 0xa0);
                        MGGetPLight(frame + 0xc0, frame + 0x100);
                        sceVu0CopyMatrix(frame + 0x140, frame + 0x100);
                        sceVu0CopyMatrix(frame + 0x180, frame + 0xc0);
                        sceVu0CopyVector(frame + 0xb0, frame + 0xa0);
                        sceVu0CopyVector(frame + 0x1c0, self.address + 16);
                        sceVu0CopyVector(frame + 0x1d0, self.address + 96);
                        int frames = self->frames[0];
                        if (frames)
                        {
                            CFrame_SetPosition(frames, frame + 0x1c0);
                            CFrame_SetRotation(self->frames[0], asFloat(Pointer<FVector>(frame + 0x1d0)->x), asFloat(Member(FVector, y, frame + 0x1d4)), asFloat(Member(FVector, z, frame + 0x1d8)));
                        }
                        n = 1;
                    }
                    CFrame_GetWorldPosition(effects->frame, frame + 0x1f0, effects.address + 48);
                    sceVu0SubVector(frame + 0x200, frame + 0x1f0, frame + 0x1c0);
                    int n3 = frame + 0x200;
                    sceVu0Normalize(n3, n3);
                    Pointer<TitleLightSet> titleLightSet((i << 2) + (frame + 0));
                    titleLightSet->dirX[48] = Pointer<FVector>(frame + 0x200)->x;
                    titleLightSet->dirY[48] = Member(FVector, y, frame + 0x204);
                    titleLightSet->dirZ[48] = Member(FVector, z, frame + 0x208);
                    Pointer<MapPartsDrawPartsFrame> mapPartsDrawPartsFrame((i << 4) + (frame + 0));
                    mapPartsDrawPartsFrame->lights.colours[0].x = effects->scaleX;
                    mapPartsDrawPartsFrame->lights.colours[0].y = effects->scaleY;
                    mapPartsDrawPartsFrame->lights.colours[0].z = effects->scaleZ;
                    mapPartsDrawPartsFrame->lights.colours[0].w = Float(128.0f).bits;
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
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + (i << 2)) + i2) = 0;
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + ((i + 1) << 2))) = 0;
                return;
            }
            loopTurned();
            if (int8_t(n) == 32)
            {
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + (i << 2)) + i2) = 0;
                i2 = 0;
                i++;
            }
            else
            {
                *Pointer<uint8_t>(*Pointer<uint32_t>(a1 + (i << 2)) + i2) = n;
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
        if (!self->shown)
            return;
        if (!self->shadowFrame)
            return;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x2540c0);
        callAt<void>(Pointer<CObjectFrameVtbl>(self->vtable)->getRotationPtr, int(self.address), int(frame + 0x40));
        int n = frame + 0x44;
        CFrame_SetRotation(self->shadowFrame, asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, frame + 0x48)));
        sceVu0CopyVector(frame + 0x40, self.address + 16);
        CFrame_SetPosition(self->shadowFrame, frame + 0x40);
        if (a1)
        {
            Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) + asFloat(self->shadowY)).bits;
            MGDrawShadowFast2(self->shadowFrame, frame + 0x40, frame + 0x50);
            return;
        }
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) + asFloat(self->shadowY)).bits;
        MGDrawShadow(self->shadowFrame, frame + 0x40, frame + 0x50);
    }

    // CMapObject::DrawShade(): it calls CFrame::SetRotation, sceVu0CopyVector, CFrame::SetPosition, MGDrawShade.
    DC_FUNCTION(0x157870, "DrawShade__10CMapObjectFv", void, CMapObject_DrawShade, (Pointer<CMapObject> self))
    {
        Frame<0x30> frame;
        if (!self->shown)
            return;
        if (!self->shadeFrame)
            return;
        callAt<void>(Pointer<CObjectFrameVtbl>(self->vtable)->getRotationPtr, int(self.address), int(frame + 0x20));
        CFrame_SetRotation(self->shadeFrame, asFloat(Pointer<FVector>(frame + 0x20)->x), asFloat(Member(FVector, y, frame + 0x24)), asFloat(Member(FVector, z, frame + 0x28)));
        sceVu0CopyVector(frame + 0x20, self.address + 16);
        CFrame_SetPosition(self->shadeFrame, frame + 0x20);
        MGDrawShade(self->shadeFrame);
    }

    // CObjectFrame::SetRotation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x157a20, "SetRotation__12CObjectFrameFfff", void, CObjectFrame_SetRotation2, (Pointer<CObjectFrame> self, Float a1, Float a2, Float a3))
    {
        self->rotX = a1.bits;
        self->rotY = a2.bits;
        self->rotZ = a3.bits;
        self->changed = 1;
    }

    // CDungeonMap::SetNPC(int, unsigned int *, int, float *, float *, int, int, CDataAlloc2<1> *): it calls
    // CFrameAttr::CFrameAttr, CTexAnimeData::Initialize, CCharacter::InitializeTexAnime, printf, CFrame::SetAttr,
    // SetFrameAttr, sceVu0CopyVector.
    DC_FUNCTION(0x1c1c00, "SetNPC__11CDungeonMapFiPUiiPfPfiiP14CDataAlloc2<1>", void, CDungeonMap_SetNPC, (int self, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8))
    {
        Frame<0x130> frame;
        uint32_t n = a4;
        uint32_t n2 = a5;
        uint32_t n3 = a6;
        int n4 = a1 * 4912;
        int n5 = n4 + self + 53188;
        if (Member(DngNpc, setUp, uint32_t(n5)))
            return;
        if (a1 >= 4)
            return;
        if (a1 < 0)
            return;
        CFrameAttr_construct(frame + 0xd0);
        Member(FrameAttributes, renderByte, frame + 0xdc) = 1;
        for (int i = 0; turn(i < 32); i++)
            CTexAnimeData_Initialize(i * 88 + (a1 * 2816 + 0x1f02440));
        int n6 = self + n4;
        Pointer<CCharacter> character(n6 + 48624);
        CCharacter_InitializeTexAnime(character, a1 * 2816 + 0x1f02440, 32);
        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->loadPackData2, int(character.address), a2, int(0x29bdf8), a8, int(a1 + 64), a8, 0, a7);
        int n7 = n6 + 48812;
        if (!Member(DngNpc, chara.rootFrame, uint32_t(n7)))
            printf(int(0x29be10));
        CFrame_SetAttr(Member(DngNpc, chara.rootFrame, uint32_t(n7)), frame + 0xd0, 1, 64);
        SetFrameAttr(Member(DngNpc, chara.rootFrame, uint32_t(n7)), 1);
        sceVu0CopyVector(n6 + 53152, n);
        sceVu0CopyVector(n6 + 53168, n2);
        int n8 = n4 + self;
        Member(DngNpc, word11D0, uint32_t(n8 + 53184)) = a3;
        Member(DngNpc, on, uint32_t(n8 + 53192)) = n3;
        Member(DngNpc, setUp, uint32_t(n5)) = 1;
        Member(DngNpc, word11DC, uint32_t(n8 + 53196)) = a7;
        Member(DngNpc, chara.motionNo, uint32_t(n8 + 51800)) = a7;
        Member(DngNpc, chara.motionFlags, uint32_t(n8 + 51796)) = 0;
        Member(DngNpc, chara.motionOverride, uint32_t(n8 + 51792)) = Float(-1.0f).bits;
    }

    // CObjectFrame::SetMoment(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x1579e0, "SetMoment__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetMoment, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(n);
        *Pointer<Quad>(self.address + 80) = *Pointer<Quad>(n);
        self->changed = 1;
    }

    // CObjectFrame::SetRotation(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157a40, "SetRotation__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotation, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(n);
        *Pointer<Quad>(self.address + 96) = *Pointer<Quad>(n);
        self->changed = 1;
    }

    // CObjectFrame::SetRotVelocity(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157a80, "SetRotVelocity__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotVelocity, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(n);
        *Pointer<Quad>(self.address + 112) = *Pointer<Quad>(n);
        self->changed = 1;
    }

    // LoadMapObject(CMapParts *, unsigned int **, CDataAlloc2<1> *): it calls LoadMDSFileLOD, CFrameAttr::CFrameAttr,
    // CFrame::SetAttr, SetFrameAttr, CObjectFrame::SetFrame, LoadMDSFile, LoadCollisionFile.
    DC_FUNCTION(0x19b790, "LoadMapObject__FP9CMapPartsPPUiP14CDataAlloc2<1>", void, LoadMapObject2, (Pointer<CMapParts> a0, int a1, int a2))
    {
        Frame<0xe0> frame;
        LoadMDSFileLOD(frame + 0x70, a1, a2, 1);
        CFrameAttr_construct(frame + 0x80);
        int i = 1;
        Member(FrameAttributes, renderByte, frame + 0x8c) = 1;
        int n = frame + 0x88;
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        Member(FrameAttributes, alphaRef, frame + 0xd0) = 64;
        while (turn(i < 4))
        {
            int n2 = (i << 2) + (frame + 0) + 112;
            int n3 = *Pointer<uint32_t>(n2);
            if (n3)
            {
                CFrame_SetAttr(n3, frame + 0x80, 1, 68);
                SetFrameAttr(*Pointer<uint32_t>(n2), 1);
            }
            i++;
        }
        Member(FrameAttributes, attrFloat, frame + 0x84) = Float(100.0f).bits;
        Member(FrameAttributes, scissor, uint32_t(n)) = 1;
        CFrame_SetAttr(Member(LoadMapObjectFrame, lodFrames[0], frame + 0x70), frame + 0x80, 1, 0);
        SetFrameAttr(Member(LoadMapObjectFrame, lodFrames[0], frame + 0x70), 1);
        for (int i2 = 0; turn(i2 < 4); i2++)
            CObjectFrame_SetFrame(a0, Pointer<LoadMapObjectFrame>(frame + 0)->lodFrames[i2], i2);
        int n4 = *Pointer<uint32_t>(a1 + 16);
        if (n4)
            a0->extraModelA = LoadMDSFile2(n4, a2, 14, 0, 0);
        int n5 = *Pointer<uint32_t>(a1 + 20);
        if (n5)
            a0->collisionFrame = LoadCollisionFile2(n5, a2);
        else
            a0->collisionFrame = 0;
        int n6 = *Pointer<uint32_t>(a1 + 24);
        if (n6)
            a0->extraModelB = LoadMDSFile2(n6, a2, 0, 0, 0);
        int n7 = *Pointer<uint32_t>(a1 + 28);
        if (n7)
            a0->subFrame = LoadMDSFile2(n7, a2, 0, 0, 0);
        int n8 = *Pointer<uint32_t>(a1 + 32);
        if (!n8)
            return;
        a0->collisionFrame2 = LoadCollisionFile2(n8, a2);
    }

    // CFrameAttr::CFrameAttr(): it calls CFrameAttr::Initialize.
    DC_FUNCTION(0x127d40, "__ct__10CFrameAttrFv", int, CFrameAttr_construct, (int self))
    {
        CFrameAttr_Initialize(self);
        return self;
    }
}
