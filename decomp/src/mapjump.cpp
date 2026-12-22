// A dungeon map jump's load (BtMapJumpLoad): the dungeon's messages for its floor band (steve0N_M.mes, the seventh
// dungeon's steve07_N_M.mes; read again only when the band changed), the item textures' block and the shown monsters
// cleared, then, unless the same map is loaded already, the map named: the characters' frames reset, the sub-map,
// its 64 parts and 96 objects cleared, its config (dun/NAME.cfg) parsed, its map data (dun/mpd_pack/NAME.mpd, at
// most 0x61A800 bytes, else "MAPDATA BUFFER OVER!!" and exit) read and its images and models loaded, the treasure
// boxes' models and collisions (ibox, iboxs) and the item-get motions, then the memory left printed. Returns 1 when
// it loaded, 0 when the map was loaded already. BtMapJumpCashClear forgets the loaded map. The loaded flag and the
// band whose messages are loaded left guest RAM for the native world (world.h: mapJumpLoaded, mapJumpMessages).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void BtMapJumpCashClear().
    DC_FUNCTION(0x1b20c0, "BtMapJumpCashClear__Fv", void, BtMapJumpCashClear, ())
    {
        World &w = world();
        *BtCfgCash = 0;
        w.mapJumpLoaded = 0;
        w.mapJumpMessages = -1;
    }

    // int BtMapJumpLoad(char *name): s3 the name, s0 the floor band (then the work buffer it borrows), s1 the
    // message buffer (then a character index), s2 the characters; sp + 0x50 the map data's path, + 0x90 the
    // config's, + 0xD0 the messages', + 0x110 a frame attribute, + 0x178 / + 0x17C the files' sizes.
    DC_FUNCTION(0x1b20e0, "BtMapJumpLoad__FPc", void, BtMapJumpLoad, (Pointer<char> name))
    {
        Frame<0x180> frame;
        Pointer<char> file(frame + 0x50);
        Pointer<char> name2(frame + 0x90);
        Pointer<char> file2(frame + 0xd0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x110);
        Pointer<int> value(frame + 0x178);
        Pointer<int> value2(frame + 0x17c);
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int mapJumpMessages = dunStatus->dungeon;
        int floor2 = dunStatus->floor;
        if (mapJumpMessages >= 6)
        {
            if (floor2 >= 20)
                mapJumpMessages++;
            if (floor2 >= 40)
                mapJumpMessages++;
            if (floor2 >= 60)
                mapJumpMessages++;
            if (floor2 >= 80)
                mapJumpMessages++;
        }
        if (mapJumpMessages != w.mapJumpMessages)
        {
            btSteebMesBuffer().used = 0;
            int readBuffer = btSteebMesBuffer().base + (btSteebMesBuffer().used << 4);
            if (dunStatus->dungeon == 6)
                sprintf(file2, 0x29b560 /* "dun/message/ww_mes/steve07_%d_%d.mes" */, mapJumpMessages - 5, w.languageCode);
            else
                sprintf(file2, 0x29b590 /* "dun/message/ww_mes/steve0%d_%d.mes" */, mapJumpMessages + 1, w.languageCode);
            LoadFile(file2, readBuffer, value);
            wait_now_loading_vsync();
            ClsMes_SetBuff(DngMesStb, readBuffer);
            CDataAlloc2_1_Alloc(BtSteebMesBuffer, (((*value >> 6) + 1) << 6) >> 4);
            CDataAlloc2_1_Align64(BtSteebMesBuffer);
            w.mapJumpMessages = mapJumpMessages;
        }
        CTextureManager_DeleteTextureBlock(TexManager, 42);
        CMonstorUnit_CleanViewMonstor(MainMonstorUnit, 0);
        w.nowDngMap = MainDungeonMap;
        w.dunEventMan = DngEventMan.address;
        if (!strcmp(BtCfgCash, name) && w.mapJumpLoaded)
            return;
        strcpy(BtCfgCash, name);
        mapModelBuffer().used = 0;
        int readBuffer = w.readBuffer;
        w.readBuffer = w.dunDataBuffer;
        Pointer<DranMapField> nowDranMapField = w.nowDranMapField;
        for (int colFrame = 0; turn(colFrame < 12); colFrame++)
        {
            nowDranMapField->models[colFrame].vtable->initialize(AddressOf(nowDranMapField, models[colFrame]));
            nowDranMapField->colFrames[colFrame] = nullptr;
            nowDranMapField->pieceStates[colFrame] = 3;
        }
        nowDranMapField->modelCount = 0;
        nowDranMapField->colCount = 0;
        CDungeonMap_initSubmap(MainDungeonMap, MapModelBuffer);
        for (int event2 = 0; turn(event2 < 64); event2++)
        {
            DngEventMan->events[event2].name[0] = 0;
            DngEventMan->events[event2].word20 = -1;
            DngEventMan->events[event2].partsId = -1;
            DngEventMan->events[event2].active = 0;
            DngEventMan->events[event2].used = 0;
        }
        for (int slot = 0; turn(slot < 96); slot++)
        {
            DngEventMan->slots[slot].event = nullptr;
            DngEventMan->slots[slot].active = 0;
            DngEventMan->slots[slot].used = 0;
            DngEventMan->slots[slot].word30 = 0;
            DngEventMan->slots[slot].word3C = -1;
        }
        strcpy(file, 0x29b5b8 /* "dun/mpd_pack/" */);
        strcat(file, name);
        strcat(file, 0x29b5c8 /* ".mpd" */);
        strcpy(name2, 0x29b5d0 /* "dun/" */);
        strcat(name2, name);
        strcat(name2, 0x29b5d8 /* ".cfg" */);
        TEIGIAnalyz(name2);
        *value2 = 0;
        LoadFile(file, w.readBuffer, value2);
        wait_now_loading_vsync();
        int n = *value2;
        if (n >= (GlobalDataBuffer + (GlobalDataBuffer + 0xc4700).address).address)
        {
            printf(0x29b5e0 /* "MAPDATA BUFFER OVER!! %d\n" */, n);
            game_exit2(1);
        }
        TEIGIImgLoad(w.readBuffer, MapModelBuffer);
        TEIGIMdsLoad(w.readBuffer, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        frameAttributes->attrFloat = 100.0f;
        frameAttributes->scissor = 0;
        frameAttributes->renderBit = 0;
        int loadMDSFilePack = LoadMDSFilePack(w.readBuffer, 0x29b600 /* "ibox_0.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxModel0 = loadMDSFilePack;
        int loadMDSFilePack2 = LoadMDSFilePack(w.readBuffer, 0x29b610 /* "ibox_t.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxTop0 = loadMDSFilePack2;
        int loadCollisionFilePack = LoadCollisionFilePack(w.readBuffer, 0x29b620 /* "ibox_a.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxCollision = Pointer<CFrame>(loadCollisionFilePack);
        CFrame_SetAttr(w.nowDngMap->treasureBoxModel0, frameAttributes, 1, 0);
        CFrame_SetAttr(w.nowDngMap->treasureBoxTop0, frameAttributes, 1, 0);
        int loadMDSFilePack3 = LoadMDSFilePack(w.readBuffer, 0x29b630 /* "iboxs_0.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxModel1 = loadMDSFilePack3;
        int loadMDSFilePack4 = LoadMDSFilePack(w.readBuffer, 0x29b640 /* "iboxs_t.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxTop1 = loadMDSFilePack4;
        int loadCollisionFilePack2 = LoadCollisionFilePack(w.readBuffer, 0x29b650 /* "iboxs_a.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxCollision1 = loadCollisionFilePack2;
        CFrame_SetAttr(w.nowDngMap->treasureBoxModel1, frameAttributes, 1, 0);
        CFrame_SetAttr(w.nowDngMap->treasureBoxTop1, frameAttributes, 1, 0);
        CMotionModel_LoadPack(g_itemOpenSmall, w.readBuffer, 0x29b660 /* "dun/etc/itemget_s/d01i02m" */, MapModelBuffer, MapModelBuffer, itemOpenSmall_info, 0);
        CMotionModel_LoadPack(g_itemOpenBig, w.readBuffer, 0x29b680 /* "dun/etc/itemget_b/d01i01m" */, MapModelBuffer, MapModelBuffer, itemOpenBig_info, 0);
        int used = mapModelBuffer().used;
        monstorModelBuffer().base = mapModelBuffer().base + (used << 4);
        monstorModelBuffer().size = 688000 - used;
        monstorModelBuffer().used = 0;
        w.readBuffer = readBuffer;
        printf(0x29b6a0 /* "TotalMem = %d\n" */, 688000);
        int used2 = MapModelBuffer->used;
        printf(0x29b6b0 /* "MapVisualData   [%x]  %d/%d\n" */, MapModelBuffer->base + (used2 << 4), used2, MapModelBuffer->size);
        int used3 = MonstorModelBuffer->used;
        printf(0x29b6d0 /* "MonstorData     [%x]  %d/%d\n" */, MonstorModelBuffer->base + (used3 << 4), used3, MonstorModelBuffer->size);
        w.mapJumpLoaded = 1;
    }
    DC_WAITS(0x1b20e0);

    // void EdMapJump(int, char *): a jump to another town map (its files read).
    DC_FUNCTION(0x184eb0, "EdMapJump__FiPc", void, EdMapJump, (int a0, Pointer<char> names))
    {
        Frame<0xa0> frame;
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<char> path(frame + 0x50);
        Pointer<FileSize> fileSize(frame + 0x9c);
        if (!names)
            return;
        if (!*names)
            return;
        Float word10 = asFloat(edMapJumpInit().word10);
        copyBytes(values, 0x269950, 16);
        values[4] = word10.bits;
        StartReadBG();
        int readBuffer = world().readBuffer;
        sprintf(path, 0x29b070 /* "%s.scn" */, names);
        if (!LoadFileBG(path, readBuffer, fileSize))
        {
            names[strlen(names) - 1] = 0;
            sprintf(path, 0x29b070 /* "%s.scn" */, names);
            if (!LoadFileBG(path, readBuffer, fileSize))
                return;
        }
        int dest = readBuffer + (((((fileSize->size >> 6) + 1) << 6) >> 4) << 4);
        sprintf(path, 0x29b078 /* "%s.cfg" */, names);
        LoadFileBG(path, dest, fileSize);
        int dest2 = edNPCBuffer().base + (edNPCBuffer().used << 4);
        sprintf(path, 0x29b080 /* "%s.pak" */, names);
        if (!LoadFileBG(path, dest2, fileSize))
        {
            sprintf(path, 0x29b088 /* "%s.img" */, names);
            if (!LoadFileBG(path, dest2, fileSize))
                return;
        }
        if (fileSize->size < 0x200001)
            return;
        printf(0x29b090 /* "img size over!!!\n" */);
        do
        {
        } while (turn(true));
    }

    // EdSearchEvent(ED_EVENT_PARAM *, char *, int, float): it calls CheckEventPoint, strcmp, sceVu0CopyVector,
    // CEditGround::GetPartsObject, GetPosRot.
    DC_FUNCTION(0x184cb0, "EdSearchEvent__FP14ED_EVENT_PARAMPcif", int, EdSearchEvent, (Pointer<EdEventParam> edEventParam, Pointer<char> name, int target, Float now))
    {
        Frame<0xc0> frame;
        Pointer<FVector> local(frame + 0x80);
        Pointer<FVector> posRot(frame + 0x90);
        Pointer<FVector> local2(frame + 0xa0);
        Pointer<FVector> posRot2(frame + 0xb0);
        World &w = world();
        Pointer<CEditGround> word0C = w.edExchangeInfo.word0C;
        Pointer<EdEventPoint> point2 = AddressOf(w.editMapList, eventPoints[0]);
        int i = 0;
        for (;;)
        {
            if (i >= 256)
                return 0;
            loopTurned();
            if (CheckEventPoint(point2, now) && !strcmp(AddressOf(point2, name), name) && point2->target == target)
                break;
            i++;
            point2++;
        }
        sceVu0CopyVector(local, AddressOf(point2, point));
        sceVu0CopyVector(local2, AddressOf(point2, gap080[0]));
        sceVu0CopyVector(posRot, AddressOf(point2, turn));
        sceVu0CopyVector(posRot2, AddressOf(point2, turn));
        Pointer<CMapObject> object(point2->object);
        int partsNo = point2->partsNo;
        if (partsNo >= 0)
        {
            Pointer<CMapObject> partsObject(CEditGround_GetPartsObject(word0C, partsNo));
            if (partsObject)
                GetPosRot(partsObject, local, posRot);
            if (partsObject)
                GetPosRot(partsObject, local2, posRot2);
        }
        else
        {
            if (object)
                GetPosRot(object, local, posRot);
            if (object)
                GetPosRot(object, local2, posRot2);
        }
        edEventParam->kind = point2->kind;
        edEventParam->partsObject = point2->partsNo;
        sceVu0CopyVector(AddressOf(edEventParam, gap008[8]), local);
        sceVu0CopyVector(AddressOf(edEventParam, gap008[24]), local2);
        sceVu0CopyVector(AddressOf(edEventParam, gap008[40]), posRot);
        edEventParam->point = point2;
        return 1;
    }

    // EdPartsObjectOnOff(CMapParts *, EDITPARTS_INFO *, int): it calls GetElementObjName.
    DC_FUNCTION(0x1850a0, "EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi", void, EdPartsObjectOnOff, (Pointer<CMapParts> mapParts, Pointer<EditPartsInfo> editPartsInfo2, int a2))
    {
        Frame<0x510> frame;
        Pointer<EdPartsObjectOnOffFrame> edPartsObjectOnOffFrame(frame + 0x0);
        copyBytes(AddressOf(edPartsObjectOnOffFrame, onOffValues[0]), 0x2a1f80, 16);
        for (int i = 0; turn(i < 6); i++)
        {
            int tipId = AddressOf(editPartsInfo2, requests[i * 8 + 8]).as<EditPartPiece>()->tipId;
            if (tipId >= 0 && tipId < 36)
            {
                int onOffValue = Member(EditPartPiece, got, int(AddressOf(editPartsInfo2, requests[i * 8 + 10]).address)) != 0;
                for (int name = 0; turn(name < 32); name++)
                {
                    edPartsObjectOnOffFrame->names[name] = AddressOf(edPartsObjectOnOffFrame, nameBuffers[name * 32]);
                    *edPartsObjectOnOffFrame->names[name] = 0;
                }
                GetElementObjName(editPartsInfo2, AddressOf(edPartsObjectOnOffFrame, names[0]), i, a2);
                int name = 0;
                for (;;)
                {
                    Pointer<uint8_t> name2 = edPartsObjectOnOffFrame->names[name];
                    int n = int8_t(*name2);
                    if (!n)
                        break;
                    loopTurned();
                    if (int8_t(n) == 42)
                    {
                        if (onOffValue)
                            mapParts->vtable->frameObjectOnOff(mapParts, name2 + 1, edPartsObjectOnOffFrame->onOffValues[1]);
                        else
                            mapParts->vtable->frameObjectOnOff(mapParts, name2 + 1, 0);
                    }
                    Pointer<uint8_t> name3 = edPartsObjectOnOffFrame->names[name];
                    if (int8_t(*name3) == 45)
                        mapParts->vtable->frameObjectOnOff(mapParts, name3 + 1, edPartsObjectOnOffFrame->onOffValues[!onOffValue]);
                    else
                        mapParts->vtable->frameObjectOnOff(mapParts, name3, edPartsObjectOnOffFrame->onOffValues[onOffValue]);
                    name++;
                }
            }
        }
    }

    // EdInitVillagerControl(): a leaf (no calls).
    DC_FUNCTION(0x1852b0, "EdInitVillagerControl__Fv", void, EdInitVillagerControl, ())
    {
        for (int i = 0; turn(i < 16); i++)
        {
            appear[i].state = 0;
            appear[i].moveTo = -1;
            appear[i].priority = -1;
        }
    }

    // EdCreateVillagerTable(EDIT_MAP_INFO *): it calls rand.
    DC_FUNCTION(0x185320, "EdCreateVillagerTable__FP13EDIT_MAP_INFO", void, EdCreateVillagerTable, (Pointer<EditMapInfo> editMapInfo))
    {
        Frame<0xa0> frame;
        Pointer<EdCreateVillagerTableFrame> edCreateVillagerTableFrame(frame + 0x0);
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            edCreateVillagerTableFrame->people[i2] = -1;
        for (int i2 = 0; turn(i2 < 15); i2++)
        {
            int peopleList = editMapInfo->peopleList[i2];
            if (peopleList >= 0)
            {
                edCreateVillagerTableFrame->people[i] = peopleList;
                i++;
            }
        }
        if (i <= 0)
            return;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            for (int i3 = 0; turn(i3 < 100); i3++)
            {
                int n = rand();
                int n2 = rand();
                int n3 = n % i;
                int people = edCreateVillagerTableFrame->people[n3];
                int n4 = n2 % i;
                edCreateVillagerTableFrame->people[n3] = edCreateVillagerTableFrame->people[n4];
                edCreateVillagerTableFrame->people[n4] = people;
            }
            for (int i3 = 0; turn(i3 < 10); i3++)
                editMapInfo->timeTables[i3 + i2 * 16] = edCreateVillagerTableFrame->people[i3];
        }
    }

    // EdInitVillagerTable(float, EDIT_MAP_INFO *): it calls EdGetTime.
    DC_FUNCTION(0x1854c0, "EdInitVillagerTable__FfP13EDIT_MAP_INFO", void, EdInitVillagerTable, (Float now, Pointer<EditMapInfo> editMapInfo))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            int edGetTime = int(AddressOf(editMapInfo, modelEffects[49].gap024[i * 4 + EdGetTime(now) * 64 + 12]).address);
            appear_table[i] = Element(EditMapInfo, timeTables, uint32_t(edGetTime - 29440));
        }
    }

    // EdVillagerAppearOut(int, int): a leaf (no calls).
    DC_FUNCTION(0x185560, "EdVillagerAppearOut__Fii", void, EdVillagerAppearOut, (int a0, int priority))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (priority < appear[a0].priority)
            return;
        appear[a0].state = 2;
        appear[a0].priority = priority;
    }

    // EdVillagerAppearIn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1855d0, "EdVillagerAppearIn__Fii", void, EdVillagerAppearIn, (int a0, int priority))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (priority < appear[a0].priority)
            return;
        appear[a0].state = 1;
        appear[a0].priority = priority;
    }

    // EdVillagerAppearOff(int, int): a leaf (no calls).
    DC_FUNCTION(0x185640, "EdVillagerAppearOff__Fii", void, EdVillagerAppearOff, (int a0, int priority))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (priority < appear[a0].priority)
            return;
        appear[a0].state = 3;
        appear[a0].priority = priority;
    }

    // EdVillagerAppearOn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1856b0, "EdVillagerAppearOn__Fii", void, EdVillagerAppearOn, (int a0, int priority))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (priority < appear[a0].priority)
            return;
        appear[a0].state = 4;
        appear[a0].priority = priority;
    }

    // BtSet3DCellModel(float *, CTexture *, float, int, int, int, int, int): it calls MGRotTransPers3DSprite,
    // set3DSprite.
    DC_FUNCTION(0x1b27f0, "BtSet3DCellModel__FPfP8CTexturefiiiii", void, BtSet3DCellModel, (Pointer<Float> pos, Pointer<CTexture> texture, Float sizes, int x, int y, int w, int h, int alphas))
    {
        Frame<0xc0> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<IntVector> intVector2(frame + 0x80);
        Pointer<IntVector> intVector3(frame + 0x90);
        Pointer<IntVector> intVector4(frame + 0xa0);
        pos[3] = 1.0f;
        if (MGRotTransPers3DSprite(intVector, intVector4, pos, sizes, sizes / 2.0f, 0) != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, texture, Rect(x, y, w, h), intVector, intVector2, intVector3, intVector4, alphas & 255);
    }

    // CHealEffect::Set(float *): it calls sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b2900, "Set__11CHealEffectFPf", void, CHealEffect_Set, (Pointer<CHealEffect> self, Pointer<Float> a1))
    {
        sceVu0CopyVector(self, a1);
        self->active = 1;
        for (int phase = 0; turn(phase < 32); phase++)
        {
            self->radii[phase] = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->angles[phase] = 6.2831855f * Float(rand()) / 2.1474836e+09f - 3.1415927f;
            self->spins[phase] = 0.034906585f * (5.0f * Float(rand()) / 2.1474836e+09f);
            self->sizes[phase] = 0.4f + 0.6f * Float(rand()) / 2.1474836e+09f;
            self->alphas[phase] = 0.0f;
            self->phases[phase] = 0.1f * Float(rand()) / 2.1474836e+09f;
            self->phases[phase] = 0.0f;
            self->offsets[phase].y = 2.0f + 10.0f * Float(rand()) / 2.1474836e+09f;
        }
    }
}
