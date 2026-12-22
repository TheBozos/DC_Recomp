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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kMapName = 0x1d565c0, kMapAlloc = 0x1f06650, kMesAlloc = 0x1f066b0;
    }

    // void BtMapJumpCashClear().
    DC_FUNCTION(0x1b20c0, "BtMapJumpCashClear__Fv", void, BtMapJumpCashClear, ())
    {
        World &w = world();
        *Pointer<uint8_t>(kMapName) = 0;
        w.mapJumpLoaded = 0;
        w.mapJumpMessages = -1;
    }

    // int BtMapJumpLoad(char *name): s3 the name, s0 the floor band (then the work buffer it borrows), s1 the
    // message buffer (then a character index), s2 the characters; sp + 0x50 the map data's path, + 0x90 the
    // config's, + 0xD0 the messages', + 0x110 a frame attribute, + 0x178 / + 0x17C the files' sizes.
    DC_FUNCTION(0x1b20e0, "BtMapJumpLoad__FPc", void, BtMapJumpLoad, (int name))
    {
        Frame<0x180> frame;
        World &w = world();
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int dungeon = int8_t(dunStatus->dungeon);
        int floor2 = int8_t(dunStatus->floor);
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
            if (int8_t(dunStatus->dungeon) == 6)
                sprintf(int(frame + 0xd0), int(0x29b560), int(dungeon - 5), int(w.languageCode));
            else
                sprintf(int(frame + 0xd0), int(0x29b590), int(dungeon + 1), int(w.languageCode));
            LoadFile(frame + 0xd0, n, frame + 0x178);
            wait_now_loading_vsync();
            ClsMes_SetBuff(0x1eb93a0, n);
            CDataAlloc2_1_Alloc(kMesAlloc, (((int(*Pointer<uint32_t>(frame + 0x178)) >> 6) + 1) << 6) >> 4);
            CDataAlloc2_1_Align64(kMesAlloc);
            w.mapJumpMessages = dungeon;
        }
        CTextureManager_DeleteTextureBlock(0x1c75870, 42);
        CMonstorUnit_CleanViewMonstor(0x1df87d0, 0);
        w.nowDngMap = 0x1dc4be0;
        w.dunEventMan = 0x1df36b0;
        if (!strcmp(kMapName, name) && w.mapJumpLoaded)
            return;
        strcpy(kMapName, name);
        mapModelBuffer().used = 0;
        int readBuffer = w.readBuffer;
        w.readBuffer = w.dunDataBuffer;
        Pointer<DranMapField> nowDranMapField(w.nowDranMapField);
        for (int i = 0; turn(i < 12); i++)
        {
            Pointer<CCharacter> character(nowDranMapField.address + i * 4528);
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->initialize, int(character.address));
            Pointer<DranMapField> dranMapField2((i << 2) + nowDranMapField.address);
            dranMapField2->colFrames[0] = 0;
            dranMapField2->pieceStates[0] = 3;
        }
        nowDranMapField->modelCount = 0;
        nowDranMapField->colCount = 0;
        CDungeonMap_initSubmap(0x1dc4be0, kMapAlloc);
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            Pointer<CDungeonEvent> dungeonEvent((i2 << 6) + 0x1df36b0);
            *Pointer<uint8_t>(dungeonEvent.address) = 0;
            dungeonEvent->word20 = -1;
            dungeonEvent->partsId = -1;
            dungeonEvent->active = 0;
            dungeonEvent->used = 0;
        }
        for (int i3 = 0; turn(i3 < 96); i3++)
        {
            Pointer<CDungeonEventMan> dungeonEventMan((i3 << 6) + 0x1df36b0);
            dungeonEventMan->slots[0].event = 0;
            dungeonEventMan->slots[0].active = 0;
            dungeonEventMan->slots[0].used = 0;
            dungeonEventMan->slots[0].word30 = 0;
            dungeonEventMan->slots[0].word3C = -1;
        }
        strcpy(frame + 0x50, 0x29b5b8);
        strcat(frame + 0x50, name);
        strcat(frame + 0x50, 0x29b5c8);
        strcpy(frame + 0x90, 0x29b5d0);
        strcat(frame + 0x90, name);
        strcat(frame + 0x90, 0x29b5d8);
        TEIGIAnalyz(frame + 0x90);
        *Pointer<uint32_t>(frame + 0x17c) = 0;
        LoadFile(frame + 0x50, w.readBuffer, frame + 0x17c);
        wait_now_loading_vsync();
        int n2 = *Pointer<uint32_t>(frame + 0x17c);
        if (n2 >= 6400000)
        {
            printf(int(0x29b5e0), n2);
            game_exit2(1);
        }
        TEIGIImgLoad(w.readBuffer, kMapAlloc);
        TEIGIMdsLoad(w.readBuffer, 0);
        CFrameAttr_construct(frame + 0x110);
        *Pointer<uint8_t>(frame + 0x11c) = 1;
        *Pointer<uint32_t>(frame + 0x114) = 0x42c80000;
        *Pointer<uint8_t>(frame + 0x118) = 0;
        *Pointer<uint8_t>(frame + 0x11b) = 0;
        int loadMDSFilePack = LoadMDSFilePack(w.readBuffer, 0x29b600, kMapAlloc);
        *Pointer<uint32_t>(w.nowDngMap + 48232) = loadMDSFilePack;
        int loadMDSFilePack2 = LoadMDSFilePack(w.readBuffer, 0x29b610, kMapAlloc);
        *Pointer<uint32_t>(w.nowDngMap + 48228) = loadMDSFilePack2;
        int loadCollisionFilePack = LoadCollisionFilePack(w.readBuffer, 0x29b620, kMapAlloc);
        *Pointer<uint32_t>(w.nowDngMap + 48236) = loadCollisionFilePack;
        CFrame_SetAttr(*Pointer<uint32_t>(w.nowDngMap + 48232), frame + 0x110, 1, 0);
        CFrame_SetAttr(*Pointer<uint32_t>(w.nowDngMap + 48228), frame + 0x110, 1, 0);
        int loadMDSFilePack3 = LoadMDSFilePack(w.readBuffer, 0x29b630, kMapAlloc);
        *Pointer<uint32_t>(w.nowDngMap + 48244) = loadMDSFilePack3;
        int loadMDSFilePack4 = LoadMDSFilePack(w.readBuffer, 0x29b640, kMapAlloc);
        *Pointer<uint32_t>(w.nowDngMap + 48240) = loadMDSFilePack4;
        int loadCollisionFilePack2 = LoadCollisionFilePack(w.readBuffer, 0x29b650, kMapAlloc);
        *Pointer<uint32_t>(w.nowDngMap + 48248) = loadCollisionFilePack2;
        CFrame_SetAttr(*Pointer<uint32_t>(w.nowDngMap + 48244), frame + 0x110, 1, 0);
        CFrame_SetAttr(*Pointer<uint32_t>(w.nowDngMap + 48240), frame + 0x110, 1, 0);
        CMotionModel_LoadPack(0x1eb5e50, w.readBuffer, 0x29b660, kMapAlloc, kMapAlloc, 0x1dc2510, 0);
        CMotionModel_LoadPack(0x1eb5f90, w.readBuffer, 0x29b680, kMapAlloc, kMapAlloc, 0x1dc2530, 0);
        int used = mapModelBuffer().used;
        monstorModelBuffer().base = mapModelBuffer().base + (used << 4);
        monstorModelBuffer().size = 688000 - used;
        monstorModelBuffer().used = 0;
        w.readBuffer = readBuffer;
        printf(int(0x29b6a0), 688000);
        int n3 = *Pointer<uint32_t>(0x1f06658);
        printf(int(0x29b6b0), int(*Pointer<uint32_t>(kMapAlloc) + (n3 << 4)), n3, int(*Pointer<uint32_t>(0x1f0665c)));
        int n4 = *Pointer<uint32_t>(0x1f066d8);
        printf(int(0x29b6d0), int(*Pointer<uint32_t>(0x1f066d0) + (n4 << 4)), n4, int(*Pointer<uint32_t>(0x1f066dc)));
        w.mapJumpLoaded = 1;
    }
    DC_WAITS(0x1b20e0);

    // void EdMapJump(int, char *): a jump to another town map (its files read).
    DC_FUNCTION(0x184eb0, "EdMapJump__FiPc", void, EdMapJump, (int a0, int a1))
    {
        Frame<0xa0> frame;
        if (!a1)
            return;
        if (!*Pointer<uint8_t>(a1))
            return;
        int n = frame + 0x30;
        Float word10 = asFloat(edMapJumpInit().word10);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x269950);
        *Pointer<uint32_t>(n + 16) = word10.bits;
        StartReadBG();
        int readBuffer = world().readBuffer;
        sprintf(int(frame + 0x50), int(0x29b070), a1);
        if (!LoadFileBG(frame + 0x50, readBuffer, frame + 0x9c))
        {
            *Pointer<uint8_t>(strlen(a1) + a1 - 1) = 0;
            sprintf(int(frame + 0x50), int(0x29b070), a1);
            if (!LoadFileBG(frame + 0x50, readBuffer, frame + 0x9c))
                return;
        }
        int n2 = readBuffer + (((((int(Pointer<FileSize>(frame + 0x9c)->size) >> 6) + 1) << 6) >> 4) << 4);
        sprintf(int(frame + 0x50), int(0x29b078), a1);
        LoadFileBG(frame + 0x50, n2, frame + 0x9c);
        int n3 = edNPCBuffer().base + (edNPCBuffer().used << 4);
        sprintf(int(frame + 0x50), int(0x29b080), a1);
        if (!LoadFileBG(frame + 0x50, n3, frame + 0x9c))
        {
            sprintf(int(frame + 0x50), int(0x29b088), a1);
            if (!LoadFileBG(frame + 0x50, n3, frame + 0x9c))
                return;
        }
        if (int(Pointer<FileSize>(frame + 0x9c)->size) < 0x200001)
            return;
        printf(int(0x29b090));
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
        int i = w.editMapList + 0x23260;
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
        sceVu0CopyVector(a0.address + 16, frame + 0x80);
        sceVu0CopyVector(a0.address + 32, frame + 0xa0);
        sceVu0CopyVector(a0.address + 48, frame + 0x90);
        a0->point = i;
        return 1;
    }

    // EdPartsObjectOnOff(CMapParts *, EDITPARTS_INFO *, int): it calls GetElementObjName.
    DC_FUNCTION(0x1850a0, "EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi", void, EdPartsObjectOnOff, (Pointer<CMapParts> a0, int a1, int a2))
    {
        Frame<0x510> frame;
        *Pointer<uint64_t>(frame + 0x500) = *Pointer<uint64_t>(0x2a1f80);
        *Pointer<uint64_t>(frame + 0x508) = *Pointer<uint64_t>(0x2a1f88);
        int i = 0;
        int n3;
        int n4;
        int n5;
        int n6;
        int n7;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            int n = (i << 5) + a1;
            int tipId = Pointer<EditPartPiece>(n + 36)->tipId;
            if (tipId >= 0 && tipId < 36)
            {
                int n2 = Member(EditPartPiece, got, uint32_t(n + 44)) != 0;
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    n3 = (i2 << 2) + (frame + 0) + 1152;
                    *Pointer<uint32_t>(n3) = (i2 << 5) + (frame + 0) + 128;
                    *Pointer<uint8_t>(*Pointer<uint32_t>(n3)) = 0;
                }
                GetElementObjName(a1, frame + 0x480, i, a2);
                int i3 = 0;
                for (;;)
                {
                    n4 = (i3 << 2) + (frame + 0) + 1152;
                    n5 = *Pointer<uint32_t>(n4);
                    n6 = int8_t(*Pointer<uint8_t>(n5));
                    if (!n6)
                        break;
                    loopTurned();
                    if (int8_t(n6) == 42)
                    {
                        if (n2)
                            callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), int(n5 + 1), int(Member(EdPartsObjectOnOffFrame, onOffValues[1], frame + 0x504)));
                        else
                            callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), int(n5 + 1), 0);
                    }
                    n7 = *Pointer<uint32_t>(n4);
                    if (int8_t(*Pointer<uint8_t>(n7)) == 45)
                        callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), int(n7 + 1), int(Pointer<EdPartsObjectOnOffFrame>(frame + 0)->onOffValues[(n2 != 0 ^ 1) & 255]));
                    else
                        callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), n7, int(Pointer<EdPartsObjectOnOffFrame>(frame + 0)->onOffValues[n2]));
                    i3++;
                }
            }
            i++;
        }
    }

    // EdInitVillagerControl(): a leaf (no calls).
    DC_FUNCTION(0x1852b0, "EdInitVillagerControl__Fv", void, EdInitVillagerControl, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i * 12;
            Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 0;
            Member(VillagerAppear, moveTo, uint32_t(n + 0x1d3cb68)) = -1;
            Member(VillagerAppear, priority, uint32_t(n + 0x1d3cb64)) = -1;
            i++;
        }
    }

    // EdCreateVillagerTable(EDIT_MAP_INFO *): it calls rand.
    DC_FUNCTION(0x185320, "EdCreateVillagerTable__FP13EDIT_MAP_INFO", void, EdCreateVillagerTable, (Pointer<EditMapInfo> a0))
    {
        Frame<0xa0> frame;
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            Pointer<EdCreateVillagerTableFrame>(frame + 0)->people[i2] = -1;
        for (int i3 = 0; turn(i3 < 15); i3++)
        {
            int peopleList = a0->peopleList[i3];
            if (peopleList >= 0)
            {
                Pointer<EdCreateVillagerTableFrame>(frame + 0)->people[i] = peopleList;
                i++;
            }
        }
        if (i <= 0)
            return;
        int i4 = 0;
        int rand2;
        int rand3;
        int n;
        int people;
        int n2;
        int n3;
        for (;;)
        {
            if (i4 >= 4)
                return;
            loopTurned();
            for (int i5 = 0; turn(i5 < 100); i5++)
            {
                rand2 = rand();
                rand3 = rand();
                n = ((rand2 % i) << 2) + (frame + 0) + 96;
                people = Element(EdCreateVillagerTableFrame, people, uint32_t(n));
                n2 = ((rand3 % i) << 2) + (frame + 0) + 96;
                Element(EdCreateVillagerTableFrame, people, uint32_t(n)) = Element(EdCreateVillagerTableFrame, people, uint32_t(n2));
                Element(EdCreateVillagerTableFrame, people, uint32_t(n2)) = people;
            }
            for (int i6 = 0; turn(i6 < 10); i6++)
            {
                n3 = i6 << 2;
                Pointer<EditMapInfo>(n3 + a0.address)->timeTables[i4 * 16] = Pointer<EdCreateVillagerTableFrame>(n3 + (frame + 0))->people[0];
            }
            i4++;
        }
    }

    // EdInitVillagerTable(float, EDIT_MAP_INFO *): it calls EdGetTime.
    DC_FUNCTION(0x1854c0, "EdInitVillagerTable__FfP13EDIT_MAP_INFO", void, EdInitVillagerTable, (Float a0, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            int n = i << 2;
            int n2 = n + ((EdGetTime(a0) << 6) + a1) + 0x20000;
            Element(VillagerControl, table, uint32_t(n + 0x1d3cb00)) = Element(EditMapInfo, timeTables, uint32_t(n2 - 29440));
            i++;
        }
    }

    // EdVillagerAppearOut(int, int): a leaf (no calls).
    DC_FUNCTION(0x185560, "EdVillagerAppearOut__Fii", void, EdVillagerAppearOut, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = a0 * 12;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 2;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // EdVillagerAppearIn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1855d0, "EdVillagerAppearIn__Fii", void, EdVillagerAppearIn, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = a0 * 12;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 1;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // EdVillagerAppearOff(int, int): a leaf (no calls).
    DC_FUNCTION(0x185640, "EdVillagerAppearOff__Fii", void, EdVillagerAppearOff, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = a0 * 12;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 3;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // EdVillagerAppearOn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1856b0, "EdVillagerAppearOn__Fii", void, EdVillagerAppearOn, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = a0 * 12;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 4;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // BtSet3DCellModel(float *, CTexture *, float, int, int, int, int, int): it calls MGRotTransPers3DSprite,
    // set3DSprite.
    DC_FUNCTION(0x1b27f0, "BtSet3DCellModel__FPfP8CTexturefiiiii", void, BtSet3DCellModel, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xc0> frame;
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(frame + 0x70, frame + 0xa0, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        Pointer<IntVector>(frame + 0x80)->x = Pointer<IntVector>(frame + 0xa0)->x;
        Member(IntVector, y, frame + 0x84) = Member(IntVector, y, frame + 0x74);
        Member(IntVector, z, frame + 0x88) = Member(IntVector, z, frame + 0x78);
        Pointer<IntVector>(frame + 0x90)->x = Pointer<IntVector>(frame + 0x70)->x;
        Member(IntVector, y, frame + 0x94) = Member(IntVector, y, frame + 0xa4);
        Member(IntVector, z, frame + 0x98) = Member(IntVector, z, frame + 0xa8);
        Pointer<IntRect>(frame + 0xb0)->x = a3;
        Member(IntRect, y, frame + 0xb4) = a4;
        Member(IntRect, w, frame + 0xb8) = a5;
        Member(IntRect, h, frame + 0xbc) = a6;
        set3DSprite2(0, a1, frame + 0xb0, frame + 0x70, frame + 0x80, frame + 0x90, frame + 0xa0, a7 & 255);
    }

    // CHealEffect::Set(float *): it calls sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b2900, "Set__11CHealEffectFPf", void, CHealEffect_Set, (Pointer<CHealEffect> self, int a1))
    {
        sceVu0CopyVector(self.address, a1);
        self->active = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Float f = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            int n = i << 2;
            Pointer<CHealEffect>(n + self.address)->radii[0] = f.bits;
            int rand2 = rand();
            Pointer<CHealEffect>(n + self.address)->angles[0] = (asFloat(*Pointer<uint32_t>(0x2a1d20)) * Float(rand2) / 2.1474836e+09f - asFloat(*Pointer<uint32_t>(0x2a18a0))).bits;
            Float f2 = 5.0f * Float(rand()) / 2.1474836e+09f;
            Pointer<CHealEffect>(n + self.address)->spins[0] = (asFloat(*Pointer<uint32_t>(0x2a1d30)) * f2).bits;
            int rand3 = rand();
            Pointer<CHealEffect> healEffect2(n + self.address);
            healEffect2->sizes[0] = (asFloat(*Pointer<uint32_t>(0x2a1b5c)) + asFloat(*Pointer<uint32_t>(0x2a1d34)) * Float(rand3) / 2.1474836e+09f).bits;
            healEffect2->alphas[0] = 0;
            int rand4 = rand();
            Pointer<CHealEffect> healEffect3(n + self.address);
            healEffect3->phases[0] = (asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(rand4) / 2.1474836e+09f).bits;
            healEffect3->phases[0] = 0;
            Member(FVector, y, uint32_t((i << 4) + self.address + 20)) = (2.0f + 10.0f * Float(rand()) / 2.1474836e+09f).bits;
            i++;
        }
    }
}
