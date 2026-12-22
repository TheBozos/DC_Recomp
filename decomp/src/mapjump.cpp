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
    DC_FUNCTION(0x1b20e0, "BtMapJumpLoad__FPc", void, BtMapJumpLoad, (int name2))
    {
        Frame<0x180> frame;
        Pointer<char> text(frame + 0x50);
        Pointer<char> text2(frame + 0x90);
        Pointer<char> text3(frame + 0xd0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x110);
        Pointer<int> value(frame + 0x178);
        Pointer<int> value2(frame + 0x17c);
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int dungeon = dunStatus->dungeon;
        int floor2 = dunStatus->floor;
        if (dungeon >= 6)
        {
            if (floor2 >= 20)
                dungeon++;
            if (floor2 >= 40)
                dungeon++;
            if (floor2 >= 60)
                dungeon++;
            if (floor2 >= 80)
                dungeon++;
        }
        if (dungeon != w.mapJumpMessages)
        {
            btSteebMesBuffer().used = 0;
            int n = btSteebMesBuffer().base + (btSteebMesBuffer().used << 4);
            if (dunStatus->dungeon == 6)
                sprintf(text3, 0x29b560 /* "dun/message/ww_mes/steve07_%d_%d.mes" */, dungeon - 5, w.languageCode);
            else
                sprintf(text3, 0x29b590 /* "dun/message/ww_mes/steve0%d_%d.mes" */, dungeon + 1, w.languageCode);
            LoadFile(text3, n, value);
            wait_now_loading_vsync();
            ClsMes_SetBuff(DngMesStb, n);
            CDataAlloc2_1_Alloc(BtSteebMesBuffer, (((*value >> 6) + 1) << 6) >> 4);
            CDataAlloc2_1_Align64(BtSteebMesBuffer);
            w.mapJumpMessages = dungeon;
        }
        CTextureManager_DeleteTextureBlock(TexManager, 42);
        CMonstorUnit_CleanViewMonstor(MainMonstorUnit, 0);
        w.nowDngMap = MainDungeonMap;
        w.dunEventMan = DngEventMan.address;
        if (!strcmp(BtCfgCash, name2) && w.mapJumpLoaded)
            return;
        strcpy(BtCfgCash, name2);
        mapModelBuffer().used = 0;
        int readBuffer = w.readBuffer;
        w.readBuffer = w.dunDataBuffer;
        Pointer<DranMapField> nowDranMapField = w.nowDranMapField;
        for (int i = 0; turn(i < 12); i++)
        {
            callAt<void>(nowDranMapField->models[i].vtable->initialize, AddressOf(nowDranMapField, models[i]));
            nowDranMapField->colFrames[i] = nullptr;
            nowDranMapField->pieceStates[i] = 3;
        }
        nowDranMapField->modelCount = 0;
        nowDranMapField->colCount = 0;
        CDungeonMap_initSubmap(MainDungeonMap, MapModelBuffer);
        for (int i = 0; turn(i < 64); i++)
        {
            DngEventMan->events[i].name[0] = 0;
            DngEventMan->events[i].word20 = -1;
            DngEventMan->events[i].partsId = -1;
            DngEventMan->events[i].active = 0;
            DngEventMan->events[i].used = 0;
        }
        for (int i = 0; turn(i < 96); i++)
        {
            DngEventMan->slots[i].event = nullptr;
            DngEventMan->slots[i].active = 0;
            DngEventMan->slots[i].used = 0;
            DngEventMan->slots[i].word30 = 0;
            DngEventMan->slots[i].word3C = -1;
        }
        strcpy(text, 0x29b5b8 /* "dun/mpd_pack/" */);
        strcat(text, name2);
        strcat(text, 0x29b5c8 /* ".mpd" */);
        strcpy(text2, 0x29b5d0 /* "dun/" */);
        strcat(text2, name2);
        strcat(text2, 0x29b5d8 /* ".cfg" */);
        TEIGIAnalyz(text2);
        *value2 = 0;
        LoadFile(text, w.readBuffer, value2);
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
        w.nowDngMap->treasureBoxCollision = loadCollisionFilePack;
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
    DC_FUNCTION(0x184eb0, "EdMapJump__FiPc", void, EdMapJump, (int a0, int a1))
    {
        Frame<0xa0> frame;
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<char> text(frame + 0x50);
        Pointer<FileSize> fileSize(frame + 0x9c);
        if (!a1)
            return;
        if (!*Pointer<uint8_t>(a1))
            return;
        Float word10 = asFloat(edMapJumpInit().word10);
        copyBytes(values, 0x269950, 16);
        values[4] = word10.bits;
        StartReadBG();
        int readBuffer = world().readBuffer;
        sprintf(text, 0x29b070 /* "%s.scn" */, a1);
        if (!LoadFileBG(text, readBuffer, fileSize))
        {
            *Pointer<uint8_t>(strlen(a1) + a1 - 1) = 0;
            sprintf(text, 0x29b070 /* "%s.scn" */, a1);
            if (!LoadFileBG(text, readBuffer, fileSize))
                return;
        }
        int n = readBuffer + (((((fileSize->size >> 6) + 1) << 6) >> 4) << 4);
        sprintf(text, 0x29b078 /* "%s.cfg" */, a1);
        LoadFileBG(text, n, fileSize);
        int n2 = edNPCBuffer().base + (edNPCBuffer().used << 4);
        sprintf(text, 0x29b080 /* "%s.pak" */, a1);
        if (!LoadFileBG(text, n2, fileSize))
        {
            sprintf(text, 0x29b088 /* "%s.img" */, a1);
            if (!LoadFileBG(text, n2, fileSize))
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
    DC_FUNCTION(0x184cb0, "EdSearchEvent__FP14ED_EVENT_PARAMPcif", int, EdSearchEvent, (Pointer<EdEventParam> a0, int a1, int a2, Float a3))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        World &w = world();
        int word0C = w.edExchangeInfo.word0C;
        int i = int(AddressOf(w.editMapList, eventPoints[0]).address);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 256)
                return 0;
            loopTurned();
            if (CheckEventPoint(i, a3) && !strcmp(i + 48, a1) && *Pointer<uint32_t>(i + 4) == a2)
                break;
            i2++;
            i += 144;
        }
        sceVu0CopyVector(vector, i + 80);
        sceVu0CopyVector(vector3, i + 128);
        sceVu0CopyVector(vector2, i + 112);
        sceVu0CopyVector(vector4, i + 112);
        int n = *Pointer<uint32_t>(i + 20);
        int n2 = *Pointer<uint32_t>(i + 12);
        if (n2 >= 0)
        {
            int partsObject = CEditGround_GetPartsObject(word0C, n2);
            if (partsObject)
                GetPosRot(partsObject, vector, vector2);
            if (partsObject)
                GetPosRot(partsObject, vector3, vector4);
        }
        else
        {
            if (n)
                GetPosRot(n, vector, vector2);
            if (n)
                GetPosRot(n, vector3, vector4);
        }
        a0->kind = *Pointer<uint32_t>(i + 16);
        a0->partsObject = *Pointer<uint32_t>(i + 12);
        sceVu0CopyVector(AddressOf(a0, gap008[8]), vector);
        sceVu0CopyVector(AddressOf(a0, gap008[24]), vector3);
        sceVu0CopyVector(AddressOf(a0, gap008[40]), vector2);
        a0->point = Pointer<EdEventPoint>(i);
        return 1;
    }

    // EdPartsObjectOnOff(CMapParts *, EDITPARTS_INFO *, int): it calls GetElementObjName.
    DC_FUNCTION(0x1850a0, "EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi", void, EdPartsObjectOnOff, (Pointer<CMapParts> a0, int a1, int a2))
    {
        Frame<0x510> frame;
        Pointer<EdPartsObjectOnOffFrame> edPartsObjectOnOffFrame(frame + 0x0);
        copyBytes(AddressOf(edPartsObjectOnOffFrame, onOffValues[0]), 0x2a1f80, 16);
        for (int i = 0; turn(i < 6); i++)
        {
            int tipId = Pointer<EditPartPiece>(i * 32 + a1 + 36)->tipId;
            if (tipId >= 0 && tipId < 36)
            {
                int n = Member(EditPartPiece, got, uint32_t(i * 32 + a1 + 44)) != 0;
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    edPartsObjectOnOffFrame->names[i2] = int(AddressOf(edPartsObjectOnOffFrame, nameBuffers[i2 * 32]).address);
                    *Pointer<uint8_t>(edPartsObjectOnOffFrame->names[i2]) = 0;
                }
                GetElementObjName(a1, AddressOf(edPartsObjectOnOffFrame, names[0]), i, a2);
                int i2 = 0;
                for (;;)
                {
                    int names = edPartsObjectOnOffFrame->names[i2];
                    int n2 = int8_t(*Pointer<uint8_t>(names));
                    if (!n2)
                        break;
                    loopTurned();
                    if (int8_t(n2) == 42)
                    {
                        if (n)
                            callAt<void>(a0->vtable->frameObjectOnOff, a0, names + 1, edPartsObjectOnOffFrame->onOffValues[1]);
                        else
                            callAt<void>(a0->vtable->frameObjectOnOff, a0, names + 1, 0);
                    }
                    int names2 = edPartsObjectOnOffFrame->names[i2];
                    if (int8_t(*Pointer<uint8_t>(names2)) == 45)
                        callAt<void>(a0->vtable->frameObjectOnOff, a0, names2 + 1, edPartsObjectOnOffFrame->onOffValues[!n]);
                    else
                        callAt<void>(a0->vtable->frameObjectOnOff, a0, names2, edPartsObjectOnOffFrame->onOffValues[n]);
                    i2++;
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
    DC_FUNCTION(0x185320, "EdCreateVillagerTable__FP13EDIT_MAP_INFO", void, EdCreateVillagerTable, (Pointer<EditMapInfo> a0))
    {
        Frame<0xa0> frame;
        Pointer<EdCreateVillagerTableFrame> edCreateVillagerTableFrame(frame + 0x0);
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            edCreateVillagerTableFrame->people[i2] = -1;
        for (int i2 = 0; turn(i2 < 15); i2++)
        {
            int peopleList = a0->peopleList[i2];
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
                int rand2 = rand();
                int rand3 = rand();
                int n = int(AddressOf(edCreateVillagerTableFrame, people[rand2 % i]).address);
                int people = Element(EdCreateVillagerTableFrame, people, uint32_t(n));
                int n2 = int(AddressOf(edCreateVillagerTableFrame, people[rand3 % i]).address);
                Element(EdCreateVillagerTableFrame, people, uint32_t(n)) = Element(EdCreateVillagerTableFrame, people, uint32_t(n2));
                Element(EdCreateVillagerTableFrame, people, uint32_t(n2)) = people;
            }
            for (int i3 = 0; turn(i3 < 10); i3++)
                a0->timeTables[i2 * 16 + i3] = edCreateVillagerTableFrame->people[i3];
        }
    }

    // EdInitVillagerTable(float, EDIT_MAP_INFO *): it calls EdGetTime.
    DC_FUNCTION(0x1854c0, "EdInitVillagerTable__FfP13EDIT_MAP_INFO", void, EdInitVillagerTable, (Float a0, int a1))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i * 4 + ((EdGetTime(a0) << 6) + a1) + 0x20000;
            Element(VillagerControl, table, (appear_table + i * 4).address) = Element(EditMapInfo, timeTables, uint32_t(n - 29440));
        }
    }

    // EdVillagerAppearOut(int, int): a leaf (no calls).
    DC_FUNCTION(0x185560, "EdVillagerAppearOut__Fii", void, EdVillagerAppearOut, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (a1 < appear[a0].priority)
            return;
        appear[a0].state = 2;
        appear[a0].priority = a1;
    }

    // EdVillagerAppearIn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1855d0, "EdVillagerAppearIn__Fii", void, EdVillagerAppearIn, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (a1 < appear[a0].priority)
            return;
        appear[a0].state = 1;
        appear[a0].priority = a1;
    }

    // EdVillagerAppearOff(int, int): a leaf (no calls).
    DC_FUNCTION(0x185640, "EdVillagerAppearOff__Fii", void, EdVillagerAppearOff, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (a1 < appear[a0].priority)
            return;
        appear[a0].state = 3;
        appear[a0].priority = a1;
    }

    // EdVillagerAppearOn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1856b0, "EdVillagerAppearOn__Fii", void, EdVillagerAppearOn, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (a1 < appear[a0].priority)
            return;
        appear[a0].state = 4;
        appear[a0].priority = a1;
    }

    // BtSet3DCellModel(float *, CTexture *, float, int, int, int, int, int): it calls MGRotTransPers3DSprite,
    // set3DSprite.
    DC_FUNCTION(0x1b27f0, "BtSet3DCellModel__FPfP8CTexturefiiiii", void, BtSet3DCellModel, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xc0> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<IntVector> intVector2(frame + 0x80);
        Pointer<IntVector> intVector3(frame + 0x90);
        Pointer<IntVector> intVector4(frame + 0xa0);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(intVector, intVector4, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, a1, Rect(a3, a4, a5, a6), intVector, intVector2, intVector3, intVector4, a7 & 255);
    }

    // CHealEffect::Set(float *): it calls sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b2900, "Set__11CHealEffectFPf", void, CHealEffect_Set, (Pointer<CHealEffect> self, int a1))
    {
        sceVu0CopyVector(self, a1);
        self->active = 1;
        for (int i = 0; turn(i < 32); i++)
        {
            self->radii[i] = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->angles[i] = 6.2831855f * Float(rand()) / 2.1474836e+09f - 3.1415927f;
            self->spins[i] = 0.034906585f * (5.0f * Float(rand()) / 2.1474836e+09f);
            self->sizes[i] = 0.4f + 0.6f * Float(rand()) / 2.1474836e+09f;
            self->alphas[i] = 0.0f;
            self->phases[i] = 0.1f * Float(rand()) / 2.1474836e+09f;
            self->phases[i] = 0.0f;
            self->offsets[i].y = 2.0f + 10.0f * Float(rand()) / 2.1474836e+09f;
        }
    }
}
