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

    namespace
    {
        constexpr uint32_t kMapName = 0x1d565c0, kMapAlloc = 0x1f06650, kMesAlloc = 0x1f066b0;
    }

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
                sprintf(int(frame + 0xd0), int(0x29b560 /* "dun/message/ww_mes/steve07_%d_%d.mes" */), int(dungeon - 5), int(w.languageCode));
            else
                sprintf(int(frame + 0xd0), int(0x29b590 /* "dun/message/ww_mes/steve0%d_%d.mes" */), int(dungeon + 1), int(w.languageCode));
            LoadFile(frame + 0xd0, n, frame + 0x178);
            wait_now_loading_vsync();
            ClsMes_SetBuff(DngMesStb, n);
            CDataAlloc2_1_Alloc(BtSteebMesBuffer, (((int(*Pointer<uint32_t>(frame + 0x178)) >> 6) + 1) << 6) >> 4);
            CDataAlloc2_1_Align64(BtSteebMesBuffer);
            w.mapJumpMessages = dungeon;
        }
        CTextureManager_DeleteTextureBlock(TexManager, 42);
        CMonstorUnit_CleanViewMonstor(MainMonstorUnit, 0);
        w.nowDngMap = MainDungeonMap;
        w.dunEventMan = DngEventMan.address;
        if (!strcmp(kMapName, name2) && w.mapJumpLoaded)
            return;
        strcpy(kMapName, name2);
        mapModelBuffer().used = 0;
        int readBuffer = w.readBuffer;
        w.readBuffer = w.dunDataBuffer;
        Pointer<DranMapField> nowDranMapField = w.nowDranMapField;
        for (int i = 0; turn(i < 12); i++)
        {
            callAt<void>(nowDranMapField->models[i].vtable->initialize, int(AddressOf(nowDranMapField, models[i]).address));
            nowDranMapField->colFrames[i] = nullptr;
            nowDranMapField->pieceStates[i] = 3;
        }
        nowDranMapField->modelCount = 0;
        nowDranMapField->colCount = 0;
        CDungeonMap_initSubmap(MainDungeonMap, MapModelBuffer);
        for (int i = 0; turn(i < 64); i++)
        {
            *Pointer<uint8_t>(AddressOf(DngEventMan, events[i]).address) = 0;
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
        strcpy(frame + 0x50, 0x29b5b8 /* "dun/mpd_pack/" */);
        strcat(frame + 0x50, name2);
        strcat(frame + 0x50, 0x29b5c8 /* ".mpd" */);
        strcpy(frame + 0x90, 0x29b5d0 /* "dun/" */);
        strcat(frame + 0x90, name2);
        strcat(frame + 0x90, 0x29b5d8 /* ".cfg" */);
        TEIGIAnalyz(frame + 0x90);
        *Pointer<uint32_t>(frame + 0x17c) = 0;
        LoadFile(frame + 0x50, w.readBuffer, frame + 0x17c);
        wait_now_loading_vsync();
        int n = *Pointer<uint32_t>(frame + 0x17c);
        if (n >= 6400000)
        {
            printf(int(0x29b5e0 /* "MAPDATA BUFFER OVER!! %d\n" */), n);
            game_exit2(1);
        }
        TEIGIImgLoad(w.readBuffer, MapModelBuffer);
        TEIGIMdsLoad(w.readBuffer, 0);
        CFrameAttr_construct(frame + 0x110);
        *Pointer<uint8_t>(frame + 0x11c) = 1;
        *Pointer<uint32_t>(frame + 0x114) = 0x42c80000;
        *Pointer<uint8_t>(frame + 0x118) = 0;
        *Pointer<uint8_t>(frame + 0x11b) = 0;
        int loadMDSFilePack = LoadMDSFilePack(w.readBuffer, 0x29b600 /* "ibox_0.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxModel0 = loadMDSFilePack;
        int loadMDSFilePack2 = LoadMDSFilePack(w.readBuffer, 0x29b610 /* "ibox_t.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxTop0 = loadMDSFilePack2;
        int loadCollisionFilePack = LoadCollisionFilePack(w.readBuffer, 0x29b620 /* "ibox_a.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxCollision = loadCollisionFilePack;
        CFrame_SetAttr(w.nowDngMap->treasureBoxModel0, frame + 0x110, 1, 0);
        CFrame_SetAttr(w.nowDngMap->treasureBoxTop0, frame + 0x110, 1, 0);
        int loadMDSFilePack3 = LoadMDSFilePack(w.readBuffer, 0x29b630 /* "iboxs_0.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxModel1 = loadMDSFilePack3;
        int loadMDSFilePack4 = LoadMDSFilePack(w.readBuffer, 0x29b640 /* "iboxs_t.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxTop1 = loadMDSFilePack4;
        int loadCollisionFilePack2 = LoadCollisionFilePack(w.readBuffer, 0x29b650 /* "iboxs_a.mds" */, MapModelBuffer);
        w.nowDngMap->treasureBoxCollision1 = loadCollisionFilePack2;
        CFrame_SetAttr(w.nowDngMap->treasureBoxModel1, frame + 0x110, 1, 0);
        CFrame_SetAttr(w.nowDngMap->treasureBoxTop1, frame + 0x110, 1, 0);
        CMotionModel_LoadPack(g_itemOpenSmall, w.readBuffer, 0x29b660 /* "dun/etc/itemget_s/d01i02m" */, MapModelBuffer, MapModelBuffer, itemOpenSmall_info, 0);
        CMotionModel_LoadPack(g_itemOpenBig, w.readBuffer, 0x29b680 /* "dun/etc/itemget_b/d01i01m" */, MapModelBuffer, MapModelBuffer, itemOpenBig_info, 0);
        int used = mapModelBuffer().used;
        monstorModelBuffer().base = mapModelBuffer().base + (used << 4);
        monstorModelBuffer().size = 688000 - used;
        monstorModelBuffer().used = 0;
        w.readBuffer = readBuffer;
        printf(int(0x29b6a0 /* "TotalMem = %d\n" */), 688000);
        int n2 = MapModelBuffer->used;
        printf(int(0x29b6b0 /* "MapVisualData   [%x]  %d/%d\n" */), int(MapModelBuffer->base + (n2 << 4)), n2, int(MapModelBuffer->size));
        int n3 = MonstorModelBuffer->used;
        printf(int(0x29b6d0 /* "MonstorData     [%x]  %d/%d\n" */), int(MonstorModelBuffer->base + (n3 << 4)), n3, int(MonstorModelBuffer->size));
        w.mapJumpLoaded = 1;
    }
    DC_WAITS(0x1b20e0);

    // void EdMapJump(int, char *): a jump to another town map (its files read).
    DC_FUNCTION(0x184eb0, "EdMapJump__FiPc", void, EdMapJump, (int a0, int a1))
    {
        Frame<0xa0> frame;
        Pointer<FileSize> fileSize(frame + 0x9c);
        if (!a1)
            return;
        if (!*Pointer<uint8_t>(a1))
            return;
        Float word10 = asFloat(edMapJumpInit().word10);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x269950);
        *Pointer<uint32_t>(frame + 0x30 + 16) = word10.bits;
        StartReadBG();
        int readBuffer = world().readBuffer;
        sprintf(int(frame + 0x50), int(0x29b070 /* "%s.scn" */), a1);
        if (!LoadFileBG(frame + 0x50, readBuffer, fileSize))
        {
            *Pointer<uint8_t>(strlen(a1) + a1 - 1) = 0;
            sprintf(int(frame + 0x50), int(0x29b070 /* "%s.scn" */), a1);
            if (!LoadFileBG(frame + 0x50, readBuffer, fileSize))
                return;
        }
        int n = readBuffer + (((((fileSize->size >> 6) + 1) << 6) >> 4) << 4);
        sprintf(int(frame + 0x50), int(0x29b078 /* "%s.cfg" */), a1);
        LoadFileBG(frame + 0x50, n, fileSize);
        int n2 = edNPCBuffer().base + (edNPCBuffer().used << 4);
        sprintf(int(frame + 0x50), int(0x29b080 /* "%s.pak" */), a1);
        if (!LoadFileBG(frame + 0x50, n2, fileSize))
        {
            sprintf(int(frame + 0x50), int(0x29b088 /* "%s.img" */), a1);
            if (!LoadFileBG(frame + 0x50, n2, fileSize))
                return;
        }
        if (fileSize->size < 0x200001)
            return;
        printf(int(0x29b090 /* "img size over!!!\n" */));
        do
        {
        } while (turn(true));
    }

    // EdSearchEvent(ED_EVENT_PARAM *, char *, int, float): it calls CheckEventPoint, strcmp, sceVu0CopyVector,
    // CEditGround::GetPartsObject, GetPosRot.
    DC_FUNCTION(0x184cb0, "EdSearchEvent__FP14ED_EVENT_PARAMPcif", int, EdSearchEvent, (Pointer<EdEventParam> a0, int a1, int a2, Float a3))
    {
        Frame<0xc0> frame;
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
        sceVu0CopyVector(frame + 0x80, i + 80);
        sceVu0CopyVector(frame + 0xa0, i + 128);
        sceVu0CopyVector(frame + 0x90, i + 112);
        sceVu0CopyVector(frame + 0xb0, i + 112);
        int n = *Pointer<uint32_t>(i + 20);
        int n2 = *Pointer<uint32_t>(i + 12);
        if (n2 >= 0)
        {
            int partsObject = CEditGround_GetPartsObject(word0C, n2);
            if (partsObject)
                GetPosRot(partsObject, frame + 0x80, frame + 0x90);
            if (partsObject)
                GetPosRot(partsObject, frame + 0xa0, frame + 0xb0);
        }
        else
        {
            if (n)
                GetPosRot(n, frame + 0x80, frame + 0x90);
            if (n)
                GetPosRot(n, frame + 0xa0, frame + 0xb0);
        }
        a0->kind = *Pointer<uint32_t>(i + 16);
        a0->partsObject = *Pointer<uint32_t>(i + 12);
        sceVu0CopyVector(int(AddressOf(a0, gap008[8]).address), frame + 0x80);
        sceVu0CopyVector(int(AddressOf(a0, gap008[24]).address), frame + 0xa0);
        sceVu0CopyVector(int(AddressOf(a0, gap008[40]).address), frame + 0x90);
        a0->point = Pointer<EdEventPoint>(i);
        return 1;
    }

    // EdPartsObjectOnOff(CMapParts *, EDITPARTS_INFO *, int): it calls GetElementObjName.
    DC_FUNCTION(0x1850a0, "EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi", void, EdPartsObjectOnOff, (Pointer<CMapParts> a0, int a1, int a2))
    {
        Frame<0x510> frame;
        Pointer<EdPartsObjectOnOffFrame> edPartsObjectOnOffFrame(frame + 0x0);
        *Pointer<uint64_t>(frame + 0x500) = *Pointer<uint64_t>(0x2a1f80);
        *Pointer<uint64_t>(frame + 0x508) = *Pointer<uint64_t>(0x2a1f88);
        for (int i = 0; turn(i < 6); i++)
        {
            int tipId = Pointer<EditPartPiece>(i * 32 + a1 + 36)->tipId;
            if (tipId >= 0 && tipId < 36)
            {
                int n = Member(EditPartPiece, got, uint32_t(i * 32 + a1 + 44)) != 0;
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    *Pointer<uint32_t>(i2 * 4 + edPartsObjectOnOffFrame.address + 1152) = (i2 << 5) + edPartsObjectOnOffFrame.address + 128;
                    *Pointer<uint8_t>(*Pointer<uint32_t>(i2 * 4 + edPartsObjectOnOffFrame.address + 1152)) = 0;
                }
                GetElementObjName(a1, frame + 0x480, i, a2);
                int i2 = 0;
                for (;;)
                {
                    int n2 = *Pointer<uint32_t>(i2 * 4 + edPartsObjectOnOffFrame.address + 1152);
                    int n3 = int8_t(*Pointer<uint8_t>(n2));
                    if (!n3)
                        break;
                    loopTurned();
                    if (int8_t(n3) == 42)
                    {
                        if (n)
                            callAt<void>(a0->vtable->frameObjectOnOff, int(a0.address), int(n2 + 1), int(edPartsObjectOnOffFrame->onOffValues[1]));
                        else
                            callAt<void>(a0->vtable->frameObjectOnOff, int(a0.address), int(n2 + 1), 0);
                    }
                    int n4 = *Pointer<uint32_t>(i2 * 4 + edPartsObjectOnOffFrame.address + 1152);
                    if (int8_t(*Pointer<uint8_t>(n4)) == 45)
                        callAt<void>(a0->vtable->frameObjectOnOff, int(a0.address), int(n4 + 1), int(edPartsObjectOnOffFrame->onOffValues[(n != 0 ^ 1) & 255]));
                    else
                        callAt<void>(a0->vtable->frameObjectOnOff, int(a0.address), n4, int(edPartsObjectOnOffFrame->onOffValues[n]));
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
                int n = ((rand2 % i) << 2) + edCreateVillagerTableFrame.address + 96;
                int people = Element(EdCreateVillagerTableFrame, people, uint32_t(n));
                int n2 = ((rand3 % i) << 2) + edCreateVillagerTableFrame.address + 96;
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
        Pointer<IntRect> intRect(frame + 0xb0);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(intVector, intVector4, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        intVector2->x = intVector4->x;
        intVector2->y = intVector->y;
        intVector2->z = intVector->z;
        intVector3->x = intVector->x;
        intVector3->y = intVector4->y;
        intVector3->z = intVector4->z;
        intRect->x = a3;
        intRect->y = a4;
        intRect->w = a5;
        intRect->h = a6;
        set3DSprite2(0, a1, intRect, intVector, intVector2, intVector3, intVector4, a7 & 255);
    }

    // CHealEffect::Set(float *): it calls sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b2900, "Set__11CHealEffectFPf", void, CHealEffect_Set, (Pointer<CHealEffect> self, int a1))
    {
        sceVu0CopyVector(self.address, a1);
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
