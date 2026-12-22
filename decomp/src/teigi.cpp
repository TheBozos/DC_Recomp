// The dungeon's floor definitions (TEIGIAnalyz): a text file ("def" lines) read into the data allocator, its line ends
// cut, then each tag matched against the keyword table at 0x27A4D0 (null-ended) and its arguments read (checkArg) into
// the targets at 0x27A570; keywords 11 and 12 take a number into the current entry of the table at 0x1D6B620 (0x90
// bytes each, 640 at most). Before reading, a random number 0..4 is drawn into dunRubyElement (0 on floor 8 of dungeon
// 2). The table's end mark (0x7E, which the routine sets and checks at its end) left guest RAM for the native world
// (world.h: teigiEndMark): this routine is its only reader and writer. TEIGIMdsLoad turns the table into the floor; its
// counts and colours are native too (world.h: teigi..., dun...Colour).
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
        constexpr uint32_t kEndMark = 0x7e;
    }

    // void TEIGIAnalyz(char *name). s0 name, then the read position; s1 the keyword's slot; s2 matched; s3 its
    // length; s4 the text; s5 the slot's address; s6 the slot x 4.
    DC_FUNCTION(0x1ce090, "TEIGIAnalyz__FPc", void, TEIGIAnalyz, (Pointer<char> name))
    {
        World &w = world();
        w.teigiEntry = 0;
        w.teigiEndMark = kEndMark;
        w.dunRubyElement = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
        int dunRubyElement = w.dunRubyElement;
        if (dunRubyElement < 0 || dunRubyElement >= 5)
            w.dunRubyElement = 0;
        if (w.dunNumber == 2 && w.dunStatus->floor == 8)
            w.dunRubyElement = 0;
        CDataAlloc2_1_Align64(MapModelBuffer);
        int base = mapModelBuffer().base;
        int used = mapModelBuffer().used;
        if (!LoadFile(name, base + used * 16, teigiFileSize))
            return;
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(MapModelBuffer, (int(*teigiFileSize) >> 4) + 1);
        CDataAlloc2_1_Align64(MapModelBuffer);
        for (int i = 0; turn(i < int(*teigiFileSize)); i++)
        {
            if (int8_t(*Pointer<uint8_t>(base + used * 16 + i)) == 13 && int8_t(*Pointer<uint8_t>(base + used * 16 + i + 1)) == 10)
            {
                *Pointer<uint8_t>(base + used * 16 + i + 1) = 0;
                *Pointer<uint8_t>(base + used * 16 + i) = 0;
            }
        }
        int skipSpace2 = 0;
        int strlen2;
        for (;;)
        {
            if (skipSpace2 >= int(*teigiFileSize))
            {
                if (w.teigiEndMark == kEndMark)
                    return;
                printf(0x29c270 /* "TAG MEM ERR2 !!\n" */);
                do
                {
                } while (turn(true));
            }
            loopTurned();
            int skipSpace3 = skipSpace(base + used * 16, skipSpace2);
            int i = 0;
            for (;;)
            {
                int n = TEIGI_TABLE[i];
                if (!n)
                    goto L1;
                loopTurned();
                strlen2 = strlen(n);
                if (!memcmp(base + used * 16 + skipSpace3, TEIGI_TABLE[i], strlen2))
                    break;
                i++;
            }
            if (uint32_t(i - 11) < 2)
            {
                skipSpace3 = skipSpace(base + used * 16, skipSpace3 + strlen2);
                g_argValBuff[w.teigiEntry].values[0] = Float(int(*Pointer<uint32_t>(TEIGI_ARG_TABLE[i])));
            }
            else
            {
                int skipSpace4 = skipSpace(base + used * 16, skipSpace3 + strlen2);
                int checkArg2 = checkArg(base + used * 16, skipSpace4, TEIGI_ARG_TABLE[i]);
                if (checkArg2 == -1)
                {
                    printf(0x29c220 /* "def Error:%s\n" */, TEIGI_TABLE[i]);
                    game_exit2(-1);
                }
                skipSpace3 = skipSpace(base + used * 16, checkArg2);
            }
            w.teigiEntry++;
            if (w.teigiEntry >= 640)
                break;
            goto L2;
        L1:
            printf(0x29c250 /* "TAG SyntaxError!! >>%s\n" */, base + used * 16 + skipSpace3);
            game_exit2(-1);
        L2:
            skipSpace2 = skipSpace(base + used * 16, skipSpace3);
        }
        printf(0x29c230 /* "arg line level err!!\n" */);
        do
        {
        } while (turn(true));
    }
    DC_WAITS(0x1ce090);

    // void TEIGIMdsLoad(unsigned *pack, int floor): the floor's definitions (the table at 0x1D6B620 that TEIGIAnalyz
    // filled, 0x10 bytes a value) turned into the floor: by each entry's keyword (the ids at 0x27A180..) the debug
    // value (teigiDebug, printed), the fog's and the background's colours (dunFogColour, dunFogColour2, dunBgColour,
    // dunBgColour2 from the floats, fptoui; MGSetBGColor with the first background), the parts (their models and
    // collisions from the pack: GetPackFile, LoadMDSFile, LoadCollisionFile; teigiPartsCount, at most 72), the file
    // paths (teigiFilePathCount, 72) and collisions (teigiColCount, 72), the frame animations (teigiFrameAnimCount, 48:
    // InitObjAnime), the heal zones, the NPCs (CDungeonMap::SetNPC), the event slots, the dran map field's model and
    // collision; an overflow printed and exit. It loads files and waits on the loading screen: DC_WAITS.
    DC_FUNCTION(0x1ce9f0, "TEIGIMdsLoad__FPUii", void, TEIGIMdsLoad, (Pointer<int> pack, int floor2))
    {
        Frame<0x390> frame;
        Pointer<TeigiMdsLoadFrame> teigiMdsLoadFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0x128);
        Pointer<FrameAttributes> frameAttributes(frame + 0x190);
        Pointer<char> file(frame + 0x1f0);
        Pointer<FVector> direction(frame + 0x270);
        Pointer<FVector> direction2(frame + 0x280);
        Pointer<FVector> vector(frame + 0x290);
        Pointer<FVector> vector2(frame + 0x2a0);
        Pointer<FVector> vector3(frame + 0x2b0);
        Pointer<FVector> vector4(frame + 0x2c0);
        Pointer<FVector> vector5(frame + 0x2d0);
        Pointer<FVector> vector6(frame + 0x2e0);
        Pointer<FVector> vector7(frame + 0x2f0);
        Pointer<char> frame3(frame + 0x300);
        Pointer<char> frame4(frame + 0x320);
        Pointer<char> packFile2(frame + 0x340);
        Pointer<FVector> vector8(frame + 0x360);
        Pointer<FVector> vector9(frame + 0x370);
        Pointer<int> packFile3(frame + 0x388);
        Pointer<int> packFile4(frame + 0x38c);
        World &w = world();
        argSpills->r5 = Pointer<VillagerInfo>(floor2);
        Pointer<CFrame> cols(nullptr);
        CFrameAttr_construct(AddressOf(argSpills, r6));
        CFrameAttr_construct(frameAttributes);
        frameAttributes->attrFloat = 20.0f;
        frameAttributes->scissor = 1;
        frameAttributes->renderBit = 0;
        w.teigiFrameAnimCount = 0;
        for (int i = 0; turn(i < 48); i++)
            FrameObjAnim[i].type = -1;
        w.teigiPartsCount = 0;
        if (!argSpills->r5)
        {
            w.teigiFilePathCount = 0;
            w.teigiColCount = 0;
        }
        strcpy(pathName, 0x29c288);
        int teigiEntry = 0;
        Float red;
        Float green;
        Float blue;
        Pointer<CFrameVu1> files;
        Pointer<CFrame> cols2;
        for (;;)
        {
            if (teigiEntry >= w.teigiEntry)
                return;
            loopTurned();
            if (dunTeigiDebugFlag().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                w.teigiDebug = fptosi(g_argValBuff[teigiEntry].values[1]);
                printf(0x29c2d0 /* "debug = %d\n" */, w.teigiDebug);
            }
            Float values = g_argValBuff[teigiEntry].values[0];
            if (dunTeigiRunSpeed().tagId == fptosi(values))
                w.dunMoveScale = g_argValBuff[teigiEntry].values[1].bits;
            if (dunTeigiLightC().tagId == fptosi(values))
            {
                int n = fptosi(g_argValBuff[teigiEntry].values[7]);
                direction->x = g_argValBuff[teigiEntry].values[1];
                direction->y = g_argValBuff[teigiEntry].values[2];
                direction->z = g_argValBuff[teigiEntry].values[3];
                sceVu0Normalize(direction, direction);
                Element(TitleLightSet, dirX, (main_light + (n - 1)).address) = direction->x;
                Element(TitleLightSet, dirY, uint32_t((main_light + (n + 3)).address)) = direction->y;
                Element(TitleLightSet, dirZ, uint32_t((main_light + (n + 7)).address)) = direction->z;
                Member(TitleLightSet, colours[0].x, (main_lightcolor + (n - 1) * 16).address) = g_argValBuff[teigiEntry].values[4];
                Member(TitleLightSet, colours[0].y, uint32_t((main_lightcolor + ((n - 1) * 16 + 4)).address)) = g_argValBuff[teigiEntry].values[5];
                Member(TitleLightSet, colours[0].z, uint32_t((main_lightcolor + ((n - 1) * 16 + 8)).address)) = g_argValBuff[teigiEntry].values[6];
            }
            Float values2 = g_argValBuff[teigiEntry].values[0];
            if (dunTeigiAmbient().tagId == fptosi(values2))
            {
                mainAmbientLight().x = g_argValBuff[teigiEntry].values[1];
                mainAmbientLight().y = g_argValBuff[teigiEntry].values[2];
                mainAmbientLight().z = g_argValBuff[teigiEntry].values[3];
            }
            if (dunTeigiUraLightC().tagId == fptosi(values2))
            {
                int n = fptosi(g_argValBuff[teigiEntry].values[7]);
                direction2->x = g_argValBuff[teigiEntry].values[1];
                direction2->y = g_argValBuff[teigiEntry].values[2];
                direction2->z = g_argValBuff[teigiEntry].values[3];
                sceVu0Normalize(direction2, direction2);
                Element(TitleLightSet, dirX, (sub_light + (n - 1)).address) = direction2->x;
                Element(TitleLightSet, dirY, uint32_t((sub_light + (n + 3)).address)) = direction2->y;
                Element(TitleLightSet, dirZ, uint32_t((sub_light + (n + 7)).address)) = direction2->z;
                Member(TitleLightSet, colours[0].x, (sub_lightcolor + (n - 1) * 16).address) = g_argValBuff[teigiEntry].values[4];
                Member(TitleLightSet, colours[0].y, uint32_t((sub_lightcolor + ((n - 1) * 16 + 4)).address)) = g_argValBuff[teigiEntry].values[5];
                Member(TitleLightSet, colours[0].z, uint32_t((sub_lightcolor + ((n - 1) * 16 + 8)).address)) = g_argValBuff[teigiEntry].values[6];
            }
            Float values3 = g_argValBuff[teigiEntry].values[0];
            if (dunTeigiUraAmbient().tagId == fptosi(values3))
            {
                subAmbientLight().x = g_argValBuff[teigiEntry].values[1];
                subAmbientLight().y = g_argValBuff[teigiEntry].values[2];
                subAmbientLight().z = g_argValBuff[teigiEntry].values[3];
            }
            if (dunTeigiFog().tagId == fptosi(values3))
            {
                mainFogRate().fogNear = g_argValBuff[teigiEntry].values[1];
                mainFogRate().fogFar = g_argValBuff[teigiEntry].values[2];
                mainFogRate().fogParam2 = g_argValBuff[teigiEntry].values[6];
                mainFogRate().fogParam3 = g_argValBuff[teigiEntry].values[7];
                w.dunFogColour[0] = fptoui(g_argValBuff[teigiEntry].values[3]);
                w.dunFogColour[1] = fptoui(g_argValBuff[teigiEntry].values[4]);
                w.dunFogColour[2] = fptoui(g_argValBuff[teigiEntry].values[5]);
                frameAttributes->renderByte = 1;
            }
            if (dunTeigiBgCol().tagId == fptosi(values3))
            {
                w.dunBgColour[0] = fptoui(g_argValBuff[teigiEntry].values[1]);
                w.dunBgColour[1] = fptoui(g_argValBuff[teigiEntry].values[2]);
                w.dunBgColour[2] = fptoui(g_argValBuff[teigiEntry].values[3]);
                int dunBgColour = w.dunBgColour[0];
                if (dunBgColour >= 0)
                    red = Float(dunBgColour);
                else
                {
                    Float f = Float(int((uint32_t(dunBgColour) >> 1) | (dunBgColour & 1)));
                    red = f + f;
                }
                int dunBgColour2 = w.dunBgColour[1];
                if (dunBgColour2 >= 0)
                    green = Float(dunBgColour2);
                else
                {
                    Float f = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                    green = f + f;
                }
                int dunBgColour3 = w.dunBgColour[2];
                if (dunBgColour3 >= 0)
                    blue = Float(dunBgColour3);
                else
                {
                    Float f = Float(int((uint32_t(dunBgColour3) >> 1) | (dunBgColour3 & 1)));
                    blue = f + f;
                }
                MGSetBGColor2(red, green, blue, 128.0f);
            }
            Float values4 = g_argValBuff[teigiEntry].values[0];
            if (dunTeigiUraBgCol().tagId == fptosi(values4))
            {
                w.dunBgColour2[0] = fptoui(g_argValBuff[teigiEntry].values[1]);
                w.dunBgColour2[1] = fptoui(g_argValBuff[teigiEntry].values[2]);
                w.dunBgColour2[2] = fptoui(g_argValBuff[teigiEntry].values[3]);
            }
            if (dunTeigiUraFog().tagId == fptosi(values4))
            {
                subFogRate().fogNear = g_argValBuff[teigiEntry].values[1];
                subFogRate().fogFar = g_argValBuff[teigiEntry].values[2];
                subFogRate().fogParam2 = g_argValBuff[teigiEntry].values[6];
                subFogRate().fogParam3 = g_argValBuff[teigiEntry].values[7];
                w.dunFogColour2[0] = fptoui(g_argValBuff[teigiEntry].values[3]);
                w.dunFogColour2[1] = fptoui(g_argValBuff[teigiEntry].values[4]);
                w.dunFogColour2[2] = fptoui(g_argValBuff[teigiEntry].values[5]);
                frameAttributes->renderByte = 1;
            }
            if (dunTeigiSetPath().tagId == fptosi(values4))
                strcpy(pathName, argStrBuff + teigiEntry * 36);
            if (dunTeigiViewLevel().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
                w.nowDngMap->viewLevel = g_argValBuff[teigiEntry].values[1];
            if (dunTeigiBgModel().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int packFile = GetPackFile2(pack, argStrBuff + teigiEntry * 36, packFile3);
                if (!packFile)
                    printf(0x29c2e0 /* "ERR = %s\n" */, file);
                Pointer<CFrameVu1> loadMDSFile = LoadMDSFile2(packFile, MapModelBuffer, 0, 0, 0);
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int bgModelCount = nowDngMap->bgModelCount;
                if (bgModelCount < 6)
                {
                    nowDngMap->bgModels[bgModelCount] = loadMDSFile.address;
                    nowDngMap->bgModelCount++;
                }
            }
            if (dunTeigiDrawFlag().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int stackString = (argStrBuff + teigiEntry * 36).address;
                Pointer<CFrame> frameSearch(CDungeonMap_GetFrameSearch(w.nowDngMap, stackString));
                if (!frameSearch)
                {
                    printf(0x29c2f0 /* "**** DFLAG:%s NotFound ****\n" */, stackString);
                    do
                    {
                    } while (turn(true));
                }
                Float values5 = g_argValBuff[teigiEntry].values[2];
                fptosi(values5);
                int collisionFlags = 2;
                if (fptosi(values5))
                    collisionFlags = 1;
                frameSearch->attr.drawFlags = collisionFlags;
                frameSearch->collisionFlags = Pointer<CFrame>(collisionFlags);
            }
            if (dunTeigiDummyModel().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int packFile = GetPackFile2(pack, argStrBuff + teigiEntry * 36, packFile3);
                if (!packFile)
                    printf(0x29c2e0 /* "ERR = %s\n" */, file);
                Pointer<CFrameVu1> loadMDSFile = LoadMDSFile2(packFile, MapModelBuffer, 0, 0, 0);
                CFrame_SetAttr(loadMDSFile, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile, 1);
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int dummyModelCount = nowDngMap->dummyModelCount;
                if (dummyModelCount < 3)
                {
                    nowDngMap->dummyModels[dummyModelCount] = loadMDSFile;
                    nowDngMap->dummyModelCount++;
                }
            }
            if (dunTeigiDranParts().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int n = (argStrBuff + teigiEntry * 36).address;
                int packFile = GetPackFile2(pack, n, packFile3);
                if (!packFile)
                    printf(0x29c2e0 /* "ERR = %s\n" */, file);
                printf(0x29c310 /* "load dran %s\n" */, n);
                CDranMapField_LoadModel(w.nowDranMapField, packFile, MapModelBuffer);
            }
            if (dunTeigiDranCols().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int packFile = GetPackFile2(pack, argStrBuff + teigiEntry * 36, packFile3);
                if (!packFile)
                    printf(0x29c2e0 /* "ERR = %s\n" */, file);
                CDranMapField_LoadCollision(w.nowDranMapField, packFile, MapModelBuffer);
            }
            Float values5 = g_argValBuff[teigiEntry].values[0];
            if (*TEIGI_DEF_PATS == fptosi(values5))
                teigiMdsLoadFrame->slot = 0;
            if (*TEIGI_DEF_ENDS == fptosi(values5))
            {
                w.teigiPartsCount++;
                if (w.teigiPartsCount >= 72)
                {
                    printf(0x29c320 /* "parts cnt over\n" */);
                    do
                    {
                    } while (turn(true));
                }
            }
            if (dunTeigiPtBase().tagId == fptosi(values5))
            {
                if (teigiMdsLoadFrame->slot >= 6)
                {
                    printf(0x29c330 /* "[%d]parts num over !!\n" */, w.teigiPartsCount);
                    do
                    {
                    } while (turn(true));
                }
                int teigiFilePathCount = w.teigiFilePathCount;
                if (teigiFilePathCount >= 72)
                {
                    printf(0x29c350 /* "filePathNumOver = %d\n" */, teigiFilePathCount);
                    do
                    {
                    } while (turn(true));
                }
                strcpy(file, pathName);
                strcat(file, argStrBuff + teigiEntry * 36);
                int n = -1;
                for (int teigiFilePathCount2 = 0; turn(teigiFilePathCount2 < w.teigiFilePathCount); teigiFilePathCount2++)
                {
                    if (!strcmp(filePathList + teigiFilePathCount2 * 64, file))
                        n = teigiFilePathCount2;
                }
                if (n != -1)
                    files = Element(TeigiLoads, files, (frameList + n).address);
                else
                {
                    if (argSpills->r5)
                    {
                        printf(0x29c368 /* "MISS DATA %s\n" */, file);
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        int packFile = GetPackFile2(pack, file, packFile3);
                        if (!packFile)
                            printf(0x29c2e0 /* "ERR = %s\n" */, file);
                        files = LoadMDSFile2(packFile, MapModelBuffer, 0, 0, 0);
                    }
                    else
                    {
                        LoadFile(file, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        files = LoadMDSFile2(w.readBuffer, MapModelBuffer, 0, 0, 0);
                    }
                    CFrame_SetAttr(files, frameAttributes, 1, 64);
                    SetFrameAttr(files, 1);
                    strcpy(filePathList + w.teigiFilePathCount * 64, file);
                    Element(TeigiLoads, files, (frameList + w.teigiFilePathCount).address) = files;
                    w.teigiFilePathCount++;
                }
                int n2 = fptosi(g_argValBuff[teigiEntry].values[6]);
                Float values6 = g_argValBuff[teigiEntry].values[5];
                Float values7 = g_argValBuff[teigiEntry].values[4];
                Float values8 = g_argValBuff[teigiEntry].values[3];
                int half000 = fptosi(g_argValBuff[teigiEntry].values[2]);
                int teigiPartsCount = w.teigiPartsCount;
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                if (teigiPartsCount < 72)
                {
                    int slot = teigiMdsLoadFrame->slot;
                    nowDngMap->parts[teigiPartsCount].subFrames[slot] = files.as<CFrame>();
                    int slot2 = teigiMdsLoadFrame->slot;
                    nowDngMap->parts[teigiPartsCount].subOffsets[slot2].x = 10.0f * values8;
                    nowDngMap->parts[teigiPartsCount].subOffsets[slot2].y = 10.0f * values7;
                    nowDngMap->parts[teigiPartsCount].subOffsets[slot2].z = 10.0f * values6;
                    nowDngMap->parts[teigiPartsCount].subOffsets[slot2].w = 1.0f;
                    nowDngMap->parts[teigiPartsCount].subTurns[slot] = Float(n2);
                    nowDngMap->parts[teigiPartsCount].half000 = half000;
                }
                teigiMdsLoadFrame->slot++;
            }
            if (dunTeigiPtCols().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int teigiColCount = w.teigiColCount;
                if (teigiColCount >= 72)
                {
                    printf(0x29c380 /* "colNumOver = %d\n" */, teigiColCount);
                    do
                    {
                    } while (turn(true));
                }
                strcpy(file, pathName);
                strcat(file, argStrBuff + teigiEntry * 36);
                int n = -1;
                for (int teigiColCount2 = 0; turn(teigiColCount2 < w.teigiColCount); teigiColCount2++)
                {
                    if (!strcmp(filePathColList + teigiColCount2 * 64, file))
                        n = teigiColCount2;
                }
                if (n != -1)
                    cols = Element(TeigiLoads, cols, (frameListCol + n).address);
                else
                {
                    if (argSpills->r5)
                    {
                        printf(0x29c3a0 /* "MISS COL DATA %s\n" */, file);
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        int packFile = GetPackFile2(pack, file, packFile3);
                        if (!packFile)
                            printf(0x29c2e0 /* "ERR = %s\n" */, file);
                        cols = Pointer<CFrame>(LoadCollisionFile2(packFile, MapModelBuffer));
                    }
                    else
                    {
                        LoadFile(file, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        cols = Pointer<CFrame>(LoadCollisionFile2(w.readBuffer, MapModelBuffer));
                    }
                    cols->collisionFlags = Pointer<CFrame>(1);
                    if (CFrame_SearchFrame(cols, 0x29c3b8 /* "cdoor_al" */).address)
                        printf(0x29c3d0 /* "****** cdoor_al\n" */);
                    strcpy(filePathColList + w.teigiColCount * 64, file);
                    Element(TeigiLoads, cols, (frameListCol + w.teigiColCount).address) = cols;
                    w.teigiColCount++;
                }
                int mainTurns = fptosi(g_argValBuff[teigiEntry].values[2]);
                int teigiPartsCount = w.teigiPartsCount;
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                nowDngMap->parts[teigiPartsCount].mainFrame = cols;
                nowDngMap->parts[teigiPartsCount].mainTurns = mainTurns;
            }
            if (dunTeigiPtCam().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int teigiColCount = w.teigiColCount;
                if (teigiColCount >= 72)
                {
                    printf(0x29c380 /* "colNumOver = %d\n" */, teigiColCount);
                    do
                    {
                    } while (turn(true));
                }
                strcpy(file, pathName);
                strcat(file, argStrBuff + teigiEntry * 36);
                int n = -1;
                for (int teigiColCount2 = 0; turn(teigiColCount2 < w.teigiColCount); teigiColCount2++)
                {
                    if (!strcmp(filePathColList + teigiColCount2 * 64, file))
                        n = teigiColCount2;
                }
                if (n != -1)
                    cols2 = Element(TeigiLoads, cols, (frameListCol + n).address);
                else
                {
                    if (argSpills->r5)
                    {
                        printf(0x29c3f0 /* "MISS CAM DATA %s\n" */, file);
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        int packFile = GetPackFile2(pack, file, packFile3);
                        if (!packFile)
                            break;
                        cols2 = Pointer<CFrame>(LoadCollisionFile2(packFile, MapModelBuffer));
                    }
                    else
                    {
                        LoadFile(file, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        cols2 = Pointer<CFrame>(LoadCollisionFile2(w.readBuffer, MapModelBuffer));
                    }
                    cols2->collisionFlags = Pointer<CFrame>(1);
                    strcpy(filePathColList + w.teigiColCount * 64, file);
                    Element(TeigiLoads, cols, (frameListCol + w.teigiColCount).address) = cols2;
                    w.teigiColCount++;
                }
                int half008 = fptosi(g_argValBuff[teigiEntry].values[2]);
                int teigiPartsCount = w.teigiPartsCount;
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                nowDngMap->parts[teigiPartsCount].extraFrame = cols2;
                nowDngMap->parts[teigiPartsCount].half008 = half008;
            }
            if (dunTeigiPtDrawFlag().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int n = (argStrBuff + teigiEntry * 36).address;
                Pointer<CFrame> frame2 = CFrame_SearchFrame(files, n);
                if (!frame2)
                {
                    printf(0x29c2f0 /* "**** DFLAG:%s NotFound ****\n" */, n);
                    do
                    {
                    } while (turn(true));
                }
                Float values6 = g_argValBuff[teigiEntry].values[2];
                fptosi(values6);
                int collisionFlags = 2;
                if (fptosi(values6))
                    collisionFlags = 1;
                frame2->attr.drawFlags = collisionFlags;
                frame2->collisionFlags = Pointer<CFrame>(collisionFlags);
            }
            if (dunTeigiPtGlight().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                copyBytes(vector, 0x27a6a0, 32);
                int teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(0x29c410 /* "over frame anim!\n" */);
                else
                {
                    strcpy(FrameObjAnim + teigiFrameAnimCount, argStrBuff + teigiEntry * 36);
                    int teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    FrameObjAnim[teigiFrameAnimCount2].type = 3;
                    FrameObjAnim[teigiFrameAnimCount2].mode = 6;
                    sceVu0CopyVector(AddressOf(FrameObjAnim + teigiFrameAnimCount2, start[0]), vector);
                    int teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    sceVu0CopyVector(AddressOf(FrameObjAnim + teigiFrameAnimCount3, end[0]), vector2);
                    int teigiFrameAnimCount4 = w.teigiFrameAnimCount;
                    InitObjAnime(files, FrameObjAnim + teigiFrameAnimCount4);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtLight().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int teigiPartsCount = w.teigiPartsCount;
                Float values6 = g_argValBuff[teigiEntry].values[3];
                Float values7 = g_argValBuff[teigiEntry].values[2];
                Float values8 = g_argValBuff[teigiEntry].values[1];
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int pointCount = nowDngMap->parts[teigiPartsCount].pointCount;
                if (pointCount < 6)
                {
                    nowDngMap->parts[teigiPartsCount].points[pointCount].x = values8;
                    nowDngMap->parts[teigiPartsCount].points[nowDngMap->parts[teigiPartsCount].pointCount].y = values7;
                    nowDngMap->parts[teigiPartsCount].points[nowDngMap->parts[teigiPartsCount].pointCount].z = values6;
                    Pointer<CDungeonParts>(nowDngMap->parts[teigiPartsCount].pointCount + teigiPartsCount * 464 + nowDngMap.address)->pointKinds[1168] = 2;
                    nowDngMap->parts[teigiPartsCount].pointCount++;
                }
            }
            if (dunTeigiPtHealZone().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                vector3->x = 10.0f * g_argValBuff[teigiEntry].values[1];
                vector3->y = 10.0f * g_argValBuff[teigiEntry].values[2];
                vector3->z = 10.0f * g_argValBuff[teigiEntry].values[3];
                int teigiPartsCount = w.teigiPartsCount;
                CDungeonParts_SetHealZone(AddressOf(w.nowDngMap, parts[teigiPartsCount]), vector3, 10.0f * g_argValBuff[teigiEntry].values[4], 10.0f * g_argValBuff[teigiEntry].values[5]);
            }
            if (dunTeigiPtWater().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                Float x = 10.0f * g_argValBuff[teigiEntry].values[1];
                vector6->x = x;
                vector4->x = x;
                Float x2 = 10.0f * g_argValBuff[teigiEntry].values[4];
                vector7->x = x2;
                vector5->x = x2;
                Float y = 10.0f * g_argValBuff[teigiEntry].values[2];
                vector7->y = y;
                vector6->y = y;
                vector5->y = y;
                vector4->y = y;
                Float z = 10.0f * g_argValBuff[teigiEntry].values[3];
                vector5->z = z;
                vector4->z = z;
                Float z2 = 10.0f * g_argValBuff[teigiEntry].values[6];
                vector7->z = z2;
                vector6->z = z2;
                teigiMdsLoadFrame->waterRed = fptoui(g_argValBuff[teigiEntry].values[7]);
                teigiMdsLoadFrame->waterGreen = fptoui(g_argValBuff[teigiEntry].values[8]);
                teigiMdsLoadFrame->waterBlue = fptoui(g_argValBuff[teigiEntry].values[9]);
                int teigiPartsCount = w.teigiPartsCount;
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                nowDngMap->parts[teigiPartsCount].waterSet = 1;
                Pointer<CDungeonParts> dungeonParts = AddressOf(nowDngMap, parts[teigiPartsCount]);
                sceVu0CopyVector(AddressOf(dungeonParts, waterCorners[0]), vector4);
                sceVu0CopyVector(AddressOf(dungeonParts, waterCorners[1]), vector5);
                sceVu0CopyVector(AddressOf(dungeonParts, waterCorners[2]), vector6);
                sceVu0CopyVector(AddressOf(dungeonParts, waterCorners[3]), vector7);
                nowDngMap->parts[teigiPartsCount].waterR = teigiMdsLoadFrame->waterRed;
                nowDngMap->parts[teigiPartsCount].waterG = teigiMdsLoadFrame->waterGreen;
                nowDngMap->parts[teigiPartsCount].waterB = teigiMdsLoadFrame->waterBlue;
                nowDngMap->parts[teigiPartsCount].wordEC = 0;
            }
            if (dunTeigiPtMarker().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                strcpy(frame3, argStrBuff + teigiEntry * 36);
                Float values6 = g_argValBuff[teigiEntry].values[2];
                teigiMdsLoadFrame->event1Word20 = fptosi(g_argValBuff[teigiEntry].values[3]);
                teigiMdsLoadFrame->event1Word28 = fptosi(g_argValBuff[teigiEntry].values[4]);
                teigiMdsLoadFrame->event1Word24 = fptosi(g_argValBuff[teigiEntry].values[5]);
                teigiMdsLoadFrame->event1Active = fptosi(g_argValBuff[teigiEntry].values[6]);
                int n = fptosi(g_argValBuff[teigiEntry].values[7]);
                Pointer<CDungeonEvent> slot = CDungeonEventMan_SearchSlot(w.dunEventMan);
                if (slot)
                {
                    int teigiPartsCount = w.teigiPartsCount;
                    if (cols)
                    {
                        slot->frame = cols;
                        slot->markerFrame = CFrame_SearchFrame(slot->frame, frame3).address;
                        if (!slot->markerFrame)
                        {
                            printf(0x29c430 /* "*********** not fount null == %s\n" */, frame3);
                            goto L1;
                        }
                    }
                    slot->partsId = teigiPartsCount;
                    strcpy(slot, frame3);
                    slot->radius = values6;
                    slot->word20 = teigiMdsLoadFrame->event1Word20;
                    slot->word28 = teigiMdsLoadFrame->event1Word28;
                    slot->word24 = teigiMdsLoadFrame->event1Word24;
                    slot->hitKind = -1;
                    slot->element = -1;
                    slot->active = teigiMdsLoadFrame->event1Active;
                    slot->word38 = n;
                    slot->used = 1;
                }
            }
        L1:
            if (dunTeigiPtHitMarker().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                strcpy(frame4, argStrBuff + teigiEntry * 36);
                Float values6 = g_argValBuff[teigiEntry].values[2];
                teigiMdsLoadFrame->event2Word20 = fptosi(g_argValBuff[teigiEntry].values[3]);
                teigiMdsLoadFrame->event2HitKind = fptosi(g_argValBuff[teigiEntry].values[4]);
                int element = fptosi(g_argValBuff[teigiEntry].values[5]);
                if (element == -2)
                    element = w.dunRubyElement;
                teigiMdsLoadFrame->event2Active = fptosi(g_argValBuff[teigiEntry].values[6]);
                teigiMdsLoadFrame->event2Word38 = fptosi(g_argValBuff[teigiEntry].values[7]);
                Pointer<CDungeonEvent> slot = CDungeonEventMan_SearchSlot(w.dunEventMan);
                if (slot)
                {
                    int teigiPartsCount = w.teigiPartsCount;
                    if (cols)
                    {
                        slot->frame = cols;
                        slot->markerFrame = CFrame_SearchFrame(slot->frame, frame4).address;
                        if (!slot->markerFrame)
                        {
                            printf(0x29c430 /* "*********** not fount null == %s\n" */, frame4);
                            goto L2;
                        }
                    }
                    slot->partsId = teigiPartsCount;
                    strcpy(slot, frame4);
                    slot->radius = values6;
                    slot->word20 = teigiMdsLoadFrame->event2Word20;
                    slot->word28 = 0;
                    slot->word24 = 0;
                    slot->hitKind = teigiMdsLoadFrame->event2HitKind;
                    slot->element = element;
                    slot->active = teigiMdsLoadFrame->event2Active;
                    slot->word38 = teigiMdsLoadFrame->event2Word38;
                    slot->used = 1;
                }
            }
        L2:
            if (dunTeigiPtRot().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(0x29c410 /* "over frame anim!\n" */);
                else
                {
                    OBJ_ANIME_SEQ_Initialize(FrameObjAnim + teigiFrameAnimCount);
                    int teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    FrameObjAnim[teigiFrameAnimCount2].type = 0;
                    FrameObjAnim[teigiFrameAnimCount2].mode = 0;
                    FrameObjAnim[teigiFrameAnimCount2].start[0] = g_argValBuff[teigiEntry].values[2];
                    FrameObjAnim[teigiFrameAnimCount2].start[1] = g_argValBuff[teigiEntry].values[3];
                    FrameObjAnim[teigiFrameAnimCount2].start[2] = g_argValBuff[teigiEntry].values[4];
                    FrameObjAnim[teigiFrameAnimCount2].speed[0] = g_argValBuff[teigiEntry].values[5];
                    FrameObjAnim[teigiFrameAnimCount2].speed[1] = g_argValBuff[teigiEntry].values[6];
                    FrameObjAnim[teigiFrameAnimCount2].speed[2] = g_argValBuff[teigiEntry].values[7];
                    strcpy(FrameObjAnim + teigiFrameAnimCount2, argStrBuff + teigiEntry * 36);
                    int teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    InitObjAnime(files, FrameObjAnim + teigiFrameAnimCount3);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtScale().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(0x29c410 /* "over frame anim!\n" */);
                else
                {
                    OBJ_ANIME_SEQ_Initialize(FrameObjAnim + teigiFrameAnimCount);
                    int teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    FrameObjAnim[teigiFrameAnimCount2].type = 2;
                    FrameObjAnim[teigiFrameAnimCount2].mode = 2;
                    FrameObjAnim[teigiFrameAnimCount2].start[0] = g_argValBuff[teigiEntry].values[2];
                    FrameObjAnim[teigiFrameAnimCount2].start[1] = g_argValBuff[teigiEntry].values[3];
                    FrameObjAnim[teigiFrameAnimCount2].start[2] = g_argValBuff[teigiEntry].values[4];
                    FrameObjAnim[teigiFrameAnimCount2].end[0] = g_argValBuff[teigiEntry].values[5];
                    FrameObjAnim[teigiFrameAnimCount2].end[1] = g_argValBuff[teigiEntry].values[6];
                    FrameObjAnim[teigiFrameAnimCount2].end[2] = g_argValBuff[teigiEntry].values[7];
                    FrameObjAnim[teigiFrameAnimCount2].speed[0] = g_argValBuff[teigiEntry].values[8];
                    FrameObjAnim[teigiFrameAnimCount2].speed[1] = g_argValBuff[teigiEntry].values[9];
                    FrameObjAnim[teigiFrameAnimCount2].speed[2] = g_argValBuff[teigiEntry].values[10];
                    strcpy(FrameObjAnim + teigiFrameAnimCount2, argStrBuff + teigiEntry * 36);
                    int teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    InitObjAnime(files, FrameObjAnim + teigiFrameAnimCount3);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtNpc().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                strcpy(packFile2, argStrBuff + teigiEntry * 36);
                int npc = fptosi(g_argValBuff[teigiEntry].values[2]);
                *vector8 = {g_argValBuff[teigiEntry].values[3], g_argValBuff[teigiEntry].values[4], g_argValBuff[teigiEntry].values[5], 1.0f};
                vector9->x = g_argValBuff[teigiEntry].values[6];
                vector9->y = g_argValBuff[teigiEntry].values[7];
                vector9->z = g_argValBuff[teigiEntry].values[8];
                for (int i = 0; turn(i < 3); i++)
                {
                    Float f = 0.017453289f * asFloat(*Pointer<uint32_t>(i * 4 + value.address + 880));
                    *Pointer<uint32_t>(i * 4 + value.address + 880) = f.bits;
                    if (f > 3.141592f)
                        *Pointer<uint32_t>(i * 4 + value.address + 880) = (asFloat(*Pointer<uint32_t>(i * 4 + value.address + 880)) - 6.283184f).bits;
                    Float f2 = asFloat(*Pointer<uint32_t>(i * 4 + value.address + 880));
                    if (f2 < -3.141592f)
                        *Pointer<uint32_t>(i * 4 + value.address + 880) = (f2 + 6.283184f).bits;
                }
                int n = fptosi(g_argValBuff[teigiEntry].values[9]);
                int motionNo = fptosi(g_argValBuff[teigiEntry].values[10]);
                int packFile = GetPackFile2(pack, packFile2, packFile4);
                teigiMdsLoadFrame.as<StackArgs>()->arg9 = 0x1f06650;
                CDungeonMap_SetNPC(w.nowDngMap, npc, packFile, w.teigiPartsCount, vector8, vector9, n, motionNo, int(*value));
            }
            if (dunTeigiPtFire().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                int teigiPartsCount = w.teigiPartsCount;
                Float values6 = g_argValBuff[teigiEntry].values[3];
                Float values7 = g_argValBuff[teigiEntry].values[2];
                Float values8 = g_argValBuff[teigiEntry].values[1];
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int pointCount = nowDngMap->parts[teigiPartsCount].pointCount;
                if (pointCount < 6)
                {
                    nowDngMap->parts[teigiPartsCount].points[pointCount].x = values8;
                    nowDngMap->parts[teigiPartsCount].points[nowDngMap->parts[teigiPartsCount].pointCount].y = values7;
                    nowDngMap->parts[teigiPartsCount].points[nowDngMap->parts[teigiPartsCount].pointCount].z = values6;
                    Pointer<CDungeonParts>(nowDngMap->parts[teigiPartsCount].pointCount + teigiPartsCount * 464 + nowDngMap.address)->pointKinds[1168] = 3;
                    nowDngMap->parts[teigiPartsCount].pointCount++;
                }
            }
            teigiEntry++;
        }
        printf(0x29c2e0 /* "ERR = %s\n" */, file);
        do
        {
        } while (turn(true));
    }
    DC_WAITS(0x1ce9f0);

    // int checkArg(char *, int, int *): a definition line's arguments read into the current entry (teigiEntry):
    // numbers, floats and names by the keyword's kinds; the characters read.
    DC_FUNCTION(0x1cda20, "checkArg__FPciPi", int, checkArg, (Pointer<char> a0, int skipSpace2, Pointer<TeigiTag> teigiTag))
    {
        World &w = world();
        int skipSpace3 = skipSpace2;
        if (!teigiTag->argCount)
            return skipSpace2;
        for (int argCount = 0; turn(argCount < teigiTag->argCount); argCount++)
        {
            int teigiEntry = w.teigiEntry;
            g_argValBuff[teigiEntry].values[0] = Float(teigiTag->tagId);
            switch (int(teigiTag->argKinds[argCount]))
            {
            case 0:
            {
                if (a0[skipSpace3] != 34)
                    return -1;
                int skipSpace4 = skipSpace3 + 1;
                int i;
                for (i = 0; turn(i < 32); i++)
                {
                    int n = a0[skipSpace4];
                    if (n == 34)
                    {
                        argStrBuff[i + teigiEntry * 36] = 0;
                        skipSpace4++;
                        break;
                    }
                    argStrBuff[i + teigiEntry * 36] = n;
                    skipSpace4++;
                }
                if (i == 32)
                    return -1;
                skipSpace3 = skipSpace(a0, skipSpace4);
                break;
            }
            case 1:
            {
                if (a0[skipSpace3] != 44)
                    return -1;
                int skipSpace4 = skipSpace(a0, skipSpace3 + 1);
                int skipSpace5 = skipSpace4;
                Pointer<uint8_t> bytes = (a0 + skipSpace4).as<uint8_t>();
                if (!memcmp(bytes, 0x29c1f0 /* "ON" */, 2))
                {
                    g_argValBuff[w.teigiEntry].values[argCount + 1] = 1.0f;
                    if (argCount >= 32)
                        printf(0x29c200 /* "************TAG OVER!!\n" */);
                    skipSpace5 += 2;
                }
                else if (!memcmp(bytes, 0x29c218 /* "OFF" */, 3))
                {
                    g_argValBuff[w.teigiEntry].values[argCount + 1] = 0.0f;
                    if (argCount >= 32)
                        printf(0x29c200 /* "************TAG OVER!!\n" */);
                    skipSpace5 += 3;
                }
                else
                {
                    int flag = 0;
                    int n = int8_t(*bytes);
                    if (n == 45)
                        flag = 1;
                    if ((n < 48 || n >= 58) && !flag)
                        return -1;
                    Float dptofp2 = dptofp(atof(bytes));
                    g_argValBuff[w.teigiEntry].values[argCount + 1] = dptofp2;
                    if (argCount >= 32)
                        printf(0x29c200 /* "************TAG OVER!!\n" */);
                    int i;
                    for (i = 0; turn(i < 32); i++)
                    {
                        int flag2 = 0;
                        if (a0[skipSpace5] == 45)
                        {
                            skipSpace5++;
                            flag2 = 1;
                        }
                        int n2 = a0[skipSpace5];
                        if (n2 >= 48 && n2 < 58)
                        {
                            skipSpace5++;
                            flag2 = 1;
                        }
                        if (a0[skipSpace5] == 46)
                            skipSpace5++;
                        else if (!flag2)
                            break;
                    }
                    if (i == 32)
                        return -1;
                }
                skipSpace3 = skipSpace(a0, skipSpace5);
                break;
            }
            case 2:
            {
                Pointer<uint8_t> bytes = (a0 + skipSpace3).as<uint8_t>();
                if (!memcmp(bytes, 0x29c1f0 /* "ON" */, 2))
                {
                    g_argValBuff[w.teigiEntry].values[argCount + 1] = 1.0f;
                    if (argCount >= 32)
                        printf(0x29c200 /* "************TAG OVER!!\n" */);
                    skipSpace3 += 2;
                }
                else if (!memcmp(bytes, 0x29c218 /* "OFF" */, 3))
                {
                    g_argValBuff[w.teigiEntry].values[argCount + 1] = 0.0f;
                    if (argCount >= 32)
                        printf(0x29c200 /* "************TAG OVER!!\n" */);
                    skipSpace3 += 3;
                }
                else
                {
                    int flag = 0;
                    int n = int8_t(*bytes);
                    if (n == 45)
                        flag = 1;
                    if ((n < 48 || n >= 58) && !flag)
                        return -1;
                    Float dptofp2 = dptofp(atof(bytes));
                    g_argValBuff[w.teigiEntry].values[argCount + 1] = dptofp2;
                    if (argCount >= 32)
                        printf(0x29c200 /* "************TAG OVER!!\n" */);
                    int i;
                    for (i = 0; turn(i < 32); i++)
                    {
                        int flag2 = 0;
                        if (a0[skipSpace3] == 45)
                        {
                            skipSpace3++;
                            flag2 = 1;
                        }
                        int n2 = a0[skipSpace3];
                        if (n2 >= 48 && n2 < 58)
                        {
                            skipSpace3++;
                            flag2 = 1;
                        }
                        if (a0[skipSpace3] == 46)
                            skipSpace3++;
                        else if (!flag2)
                            break;
                    }
                    if (i == 32)
                        return -1;
                }
                skipSpace3 = skipSpace(a0, skipSpace3);
                break;
            }
            }
        }
        return skipSpace3;
    }

    // void TEIGIImgLoad(unsigned *pack, CDataAlloc2<1> *): the floor definitions' images loaded from the pack.
    DC_FUNCTION(0x1ce450, "TEIGIImgLoad__FPUiP14CDataAlloc2<1>", void, TEIGIImgLoad, (Pointer<int> pack, Pointer<CDataAlloc2> dataAlloc2))
    {
        Frame<0x220> frame;
        Pointer<TEIGIImgLoadFrame> tEIGIImgLoadFrame(frame + 0x0);
        Pointer<char> packFile3(frame + 0x90);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x200);
        Pointer<uint64_t> value(frame + 0x210);
        int texture = 0;
        strcpy(pathName, 0x29c288);
        copyBlock(AddressOf(tEIGIImgLoadFrame, textures[0]), 0x27a610, 60, 16);
        copyBlock(AddressOf(tEIGIImgLoadFrame, textures2[0]), 0x27a650, 36, 16);
        uint64_t dword10 = minimapTexInit().dword10;
        copyBytes(textureFileEntry, 0x27a680, 16);
        *value = dword10;
        for (int i = 0; turn(i < 4); i++)
            CTextureManager_DeleteTextureBlock(TexManager, i + 64);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_CleanUpBuffer(TexManager);
        for (int teigiEntry = 0; turn(teigiEntry < world().teigiEntry); teigiEntry++)
        {
            if (dunTeigiSetPath().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
                strcpy(pathName, argStrBuff + teigiEntry * 36);
            if (dunTeigiGrdImg().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                strcpy(packFile3, pathName);
                int n = (argStrBuff + teigiEntry * 36).address;
                strcat(packFile3, n);
                strcpy(n, packFile3);
                int name = dataAlloc2->base + (dataAlloc2->used << 4);
                int packFile = GetPackFile2(pack, n, AddressOf(tEIGIImgLoadFrame, packSize));
                CDataAlloc2_1_Alloc(dataAlloc2, (((tEIGIImgLoadFrame->packSize >> 6) + 1) << 6) >> 4);
                memcpy(name, packFile, tEIGIImgLoadFrame->packSize);
                tEIGIImgLoadFrame->textures[texture].name = name;
                tEIGIImgLoadFrame->textures[texture].slot = 3;
                tEIGIImgLoadFrame->textures[texture].value = fptosi(g_argValBuff[teigiEntry].values[2]);
                texture++;
                tEIGIImgLoadFrame->textures[texture].name = 0;
                CTextureManager_DeleteTextureBlock(TexManager, 3);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_CleanUpBuffer(TexManager);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, AddressOf(tEIGIImgLoadFrame, textures[0]));
                CTextureAnime_Initialize(BtTexAnime, BtTexAnimeData, 96);
                int packFile2 = GetPackFile2(pack, 0x29c2a8 /* "texanime.cfg" */, AddressOf(tEIGIImgLoadFrame, packSize));
                if (packFile2)
                {
                    for (int i = 0; turn(i < 96); i++)
                        CTexAnimeData_Initialize(BtTexAnimeData + i * 88);
                    CTextureAnime_LoadCFGFile(BtTexAnime, packFile2, tEIGIImgLoadFrame->packSize);
                }
            }
            if (dunTeigiFireImg().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                strcpy(packFile3, pathName);
                int n = (argStrBuff + teigiEntry * 36).address;
                strcat(packFile3, n);
                printf(0x29c2b8 /* "%s\n" */, n);
                tEIGIImgLoadFrame->textures2[1].name = GetPackFile2(pack, 0x29c2c0 /* "fire.img" */, AddressOf(tEIGIImgLoadFrame, packSize));
                if (!tEIGIImgLoadFrame->textures2[1].name)
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(TexManager, 14);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_CleanUpBuffer(TexManager);
                CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(tEIGIImgLoadFrame, textures2[0]));
            }
            if (dunTeigiMinimapImg().tagId == fptosi(g_argValBuff[teigiEntry].values[0]))
            {
                strcpy(packFile3, pathName);
                strcat(packFile3, argStrBuff + teigiEntry * 36);
                textureFileEntry->name = GetPackFile2(pack, packFile3, AddressOf(tEIGIImgLoadFrame, packSize));
                if (!textureFileEntry->name)
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(TexManager, 31);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_CleanUpBuffer(TexManager);
                CTextureManager_LoadTextureBlock2(TexManager, -1, textureFileEntry);
            }
        }
    }

    // CDranMapField::AddCollision(CCPoly *, int, CBoxVu0): it calls CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1cd510, "AddCollision__13CDranMapFieldFP6CCPolyi7CBoxVu0", int, CDranMapField_AddCollision, (Pointer<DranMapField> self, int n1_Alloc, int dunMoveCount, int a3))
    {
        Frame<0x70> frame;
        Pointer<Quad> values(frame + 0x50);
        int i = dunMoveCount;
        Quad quad = *Pointer<Quad>(a3 + 16);
        values[0] = *Pointer<Quad>(a3);
        values[1] = quad;
        if (!self->colCount)
            return i;
        for (int colCount = 0; turn(colCount < self->colCount); colCount++)
        {
            Pointer<CFrame> colFrames = self->colFrames[colCount];
            if (colFrames && self->pieceStates[colCount] >= 2)
                i += CFrame_PickUpNearPoly(colFrames, n1_Alloc + i * 80, values);
        }
        return i;
    }

    // CDranMapField::Draw(): a leaf (no calls).
    DC_FUNCTION(0x1cd720, "Draw__13CDranMapFieldFv", void, CDranMapField_Draw, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        for (int model = 0; turn(model < self->modelCount); model++)
        {
            if (self->models[model].rootFrame && self->pieceStates[model])
                self->models[model].vtable->draw(AddressOf(self, models[model]));
        }
    }

    // CDranMapField::Step(): it calls SndSePlay, CCharacter::GetNowTime.
    DC_FUNCTION(0x1cd7d0, "Step__13CDranMapFieldFv", void, CDranMapField_Step, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        for (int pieceState = 0; turn(pieceState < self->modelCount); pieceState++)
        {
            if (self->models[pieceState].rootFrame)
            {
                int pieceStates = self->pieceStates[pieceState];
                if (pieceStates > 0)
                {
                    if (pieceStates == 2)
                    {
                        SndSePlay(1737, -1, 0);
                        self->pieceStates[pieceState]--;
                    }
                    if (self->pieceStates[pieceState] == 1)
                    {
                        self->models[pieceState].vtable->step(AddressOf(self, models[pieceState]));
                        if (CCharacter_GetNowTime(AddressOf(self, models[pieceState])) >= 59.0f)
                            self->pieceStates[pieceState]--;
                    }
                }
            }
        }
    }

    // skipSpace(char *, int): it calls memcmp.
    DC_FUNCTION(0x1cd910, "skipSpace__FPci", int, skipSpace, (Pointer<char> a0, int skipSpace2))
    {
        int i = skipSpace2;
        for (;;)
        {
            int n = *teigiFileSize;
            if (i >= n)
                return n;
            loopTurned();
            int flag = 0;
            if (!memcmp(a0 + i, 0x29c1e0, 2))
            {
                i++;
                flag = 1;
            }
            int n2 = a0[i];
            if (n2 == 32)
                flag = 1;
            if (n2 == 9)
                flag = 1;
            if (!n2)
            {
                i++;
                flag = 1;
            }
            if (!memcmp(a0 + i, 0x29c1e8, 2))
            {
                while (turn(a0[i]))
                    i++;
                i++;
            }
            else if (!flag)
                return i;
            i++;
        }
    }

    // CDranMapField::LoadModel(unsigned int *, CDataAlloc2<1> *): it calls printf.
    DC_FUNCTION(0x1cd3c0, "LoadModel__13CDranMapFieldFPUiP14CDataAlloc2<1>", void, CDranMapField_LoadModel, (Pointer<DranMapField> self, Pointer<int> packFile, int a2))
    {
        int modelCount = self->modelCount;
        if (modelCount >= 12)
        {
            printf(0x29bfd0 /* " ************* over!!\n" */, packFile, a2);
            return;
        }
        self->models[modelCount].vtable->initialize(AddressOf(self, models[modelCount]));
        int modelCount2 = self->modelCount;
        self->models[modelCount2].vtable->loadPackData(AddressOf(self, models[modelCount2]), packFile, 0x29bdf8 /* "info.cfg" */, a2, a2);
        int modelCount3 = self->modelCount;
        self->models[modelCount3].vtable->setPositionXyz(AddressOf(self, models[modelCount3]), 0.0f, 0.0f, 0.0f);
        int modelCount4 = self->modelCount;
        self->models[modelCount4].vtable->setRotationXyz(AddressOf(self, models[modelCount4]), 0.0f, 0.0f, 0.0f);
        self->modelCount++;
    }

    // CDranMapField::LoadCollision(unsigned int *, CDataAlloc2<1> *): it calls LoadCollisionFile, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1cd610, "LoadCollision__13CDranMapFieldFPUiP14CDataAlloc2<1>", void, CDranMapField_LoadCollision, (Pointer<DranMapField> self, Pointer<int> mdsHeader, int dataAlloc))
    {
        if (self->colCount >= 12)
        {
            printf(0x29bfd0 /* " ************* over!!\n" */, mdsHeader, dataAlloc);
            return;
        }
        int loadCollisionFile = LoadCollisionFile2(mdsHeader, dataAlloc);
        self->colFrames[self->colCount] = Pointer<CFrame>(loadCollisionFile);
        CFrame_SetPosition2(self->colFrames[self->colCount], 0.0f, 0.0f, 0.0f);
        CFrame_SetRotation(self->colFrames[self->colCount], 0.0f, 0.0f, 0.0f);
        self->colCount++;
    }
}
