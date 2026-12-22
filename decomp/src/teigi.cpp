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
    DC_FUNCTION(0x1ce090, "TEIGIAnalyz__FPc", void, TEIGIAnalyz, (int name2))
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
        int n = mapModelBuffer().base + (mapModelBuffer().used << 4);
        if (!LoadFile(name2, n, teigiFileSize))
            return;
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(MapModelBuffer, (int(*teigiFileSize) >> 4) + 1);
        CDataAlloc2_1_Align64(MapModelBuffer);
        for (int i = 0; turn(i < int(*teigiFileSize)); i++)
        {
            if (int8_t(*Pointer<uint8_t>(n + i)) == 13 && int8_t(*Pointer<uint8_t>(n + i + 1)) == 10)
            {
                *Pointer<uint8_t>(n + i + 1) = 0;
                *Pointer<uint8_t>(n + i) = 0;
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
                printf(int(0x29c270 /* "TAG MEM ERR2 !!\n" */));
                do
                {
                } while (turn(true));
            }
            loopTurned();
            int skipSpace3 = skipSpace(n, skipSpace2);
            int i = 0;
            int n2 = 0;
            for (;;)
            {
                int n3 = TEIGI_TABLE[i];
                if (!n3)
                    goto L1;
                loopTurned();
                strlen2 = strlen(n3);
                if (!memcmp(n + skipSpace3, TEIGI_TABLE[i], strlen2))
                    break;
                i++;
            }
            if (uint32_t(i - 11) < 2)
            {
                skipSpace3 = skipSpace(n, skipSpace3 + strlen2);
                g_argValBuff[w.teigiEntry].values[0] = Float(int(*Pointer<uint32_t>(TEIGI_ARG_TABLE[i])));
            }
            else
            {
                int skipSpace4 = skipSpace(n, skipSpace3 + strlen2);
                int checkArg2 = checkArg(n, skipSpace4, TEIGI_ARG_TABLE[i]);
                if (checkArg2 == -1)
                {
                    printf(int(0x29c220 /* "def Error:%s\n" */), int(TEIGI_TABLE[i]));
                    game_exit2(-1);
                }
                skipSpace3 = skipSpace(n, checkArg2);
            }
            w.teigiEntry++;
            if (w.teigiEntry >= 640)
                break;
            n2 = 1;
        L1:
            if (!n2)
            {
                printf(int(0x29c250 /* "TAG SyntaxError!! >>%s\n" */), int(n + skipSpace3));
                game_exit2(-1);
            }
            skipSpace2 = skipSpace(n, skipSpace3);
        }
        printf(int(0x29c230 /* "arg line level err!!\n" */));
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
    DC_FUNCTION(0x1ce9f0, "TEIGIMdsLoad__FPUii", void, TEIGIMdsLoad, (int pack, int floor2))
    {
        Frame<0x390> frame;
        Pointer<TeigiMdsLoadFrame> teigiMdsLoadFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0x128);
        Pointer<FrameAttributes> frameAttributes(frame + 0x190);
        Pointer<FVector> vector(frame + 0x270);
        Pointer<FVector> vector2(frame + 0x280);
        Pointer<FVector> vector3(frame + 0x2b0);
        Pointer<FVector> vector4(frame + 0x2c0);
        Pointer<FVector> vector5(frame + 0x2d0);
        Pointer<FVector> vector6(frame + 0x2e0);
        Pointer<FVector> vector7(frame + 0x2f0);
        Pointer<FVector> vector8(frame + 0x360);
        Pointer<FVector> vector9(frame + 0x370);
        World &w = world();
        argSpills->r5 = floor2;
        Pointer<CFrame> cols(nullptr);
        CFrameAttr_construct(frame + 0x130);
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
        strcpy(pathName.address, 0x29c288);
        int i = 0;
        Float f2;
        Float f3;
        Float f4;
        int files = 0;
        int cols2;
        for (;;)
        {
            if (i >= w.teigiEntry)
                return;
            loopTurned();
            if (dunTeigiDebugFlag().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                w.teigiDebug = fptosi(g_argValBuff[i].values[1]);
                printf(int(0x29c2d0 /* "debug = %d\n" */), int(w.teigiDebug));
            }
            Float values = g_argValBuff[i].values[0];
            if (dunTeigiRunSpeed().tagId == fptosi(values))
                w.dunMoveScale = g_argValBuff[i].values[1].bits;
            if (dunTeigiLightC().tagId == fptosi(values))
            {
                int fptosi2 = fptosi(g_argValBuff[i].values[7]);
                vector->x = g_argValBuff[i].values[1];
                vector->y = g_argValBuff[i].values[2];
                vector->z = g_argValBuff[i].values[3];
                sceVu0Normalize(vector.address, vector.address);
                Element(TitleLightSet, dirX, (main_light + (fptosi2 - 1) * 4).address) = vector->x;
                Element(TitleLightSet, dirY, uint32_t((main_light + ((fptosi2 - 1) * 4 + 16)).address)) = vector->y;
                Element(TitleLightSet, dirZ, uint32_t((main_light + ((fptosi2 - 1) * 4 + 32)).address)) = vector->z;
                Member(TitleLightSet, colours[0].x, (main_lightcolor + (fptosi2 - 1) * 16).address) = g_argValBuff[i].values[4];
                Member(TitleLightSet, colours[0].y, uint32_t((main_lightcolor + ((fptosi2 - 1) * 16 + 4)).address)) = g_argValBuff[i].values[5];
                Member(TitleLightSet, colours[0].z, uint32_t((main_lightcolor + ((fptosi2 - 1) * 16 + 8)).address)) = g_argValBuff[i].values[6];
            }
            Float values2 = g_argValBuff[i].values[0];
            if (dunTeigiAmbient().tagId == fptosi(values2))
            {
                mainAmbientLight().x = g_argValBuff[i].values[1];
                mainAmbientLight().y = g_argValBuff[i].values[2];
                mainAmbientLight().z = g_argValBuff[i].values[3];
            }
            if (dunTeigiUraLightC().tagId == fptosi(values2))
            {
                int fptosi2 = fptosi(g_argValBuff[i].values[7]);
                vector2->x = g_argValBuff[i].values[1];
                vector2->y = g_argValBuff[i].values[2];
                vector2->z = g_argValBuff[i].values[3];
                sceVu0Normalize(vector2.address, vector2.address);
                Element(TitleLightSet, dirX, (sub_light + (fptosi2 - 1) * 4).address) = vector2->x;
                Element(TitleLightSet, dirY, uint32_t((sub_light + ((fptosi2 - 1) * 4 + 16)).address)) = vector2->y;
                Element(TitleLightSet, dirZ, uint32_t((sub_light + ((fptosi2 - 1) * 4 + 32)).address)) = vector2->z;
                Member(TitleLightSet, colours[0].x, (sub_lightcolor + (fptosi2 - 1) * 16).address) = g_argValBuff[i].values[4];
                Member(TitleLightSet, colours[0].y, uint32_t((sub_lightcolor + ((fptosi2 - 1) * 16 + 4)).address)) = g_argValBuff[i].values[5];
                Member(TitleLightSet, colours[0].z, uint32_t((sub_lightcolor + ((fptosi2 - 1) * 16 + 8)).address)) = g_argValBuff[i].values[6];
            }
            Float values3 = g_argValBuff[i].values[0];
            if (dunTeigiUraAmbient().tagId == fptosi(values3))
            {
                subAmbientLight().x = g_argValBuff[i].values[1];
                subAmbientLight().y = g_argValBuff[i].values[2];
                subAmbientLight().z = g_argValBuff[i].values[3];
            }
            if (dunTeigiFog().tagId == fptosi(values3))
            {
                mainFogRate().fogNear = g_argValBuff[i].values[1];
                mainFogRate().fogFar = g_argValBuff[i].values[2];
                mainFogRate().fogParam2 = g_argValBuff[i].values[6];
                mainFogRate().fogParam3 = g_argValBuff[i].values[7];
                w.dunFogColour[0] = fptoui(g_argValBuff[i].values[3]);
                w.dunFogColour[1] = fptoui(g_argValBuff[i].values[4]);
                w.dunFogColour[2] = fptoui(g_argValBuff[i].values[5]);
                frameAttributes->renderByte = 1;
            }
            if (dunTeigiBgCol().tagId == fptosi(values3))
            {
                w.dunBgColour[0] = fptoui(g_argValBuff[i].values[1]);
                w.dunBgColour[1] = fptoui(g_argValBuff[i].values[2]);
                w.dunBgColour[2] = fptoui(g_argValBuff[i].values[3]);
                int dunBgColour = w.dunBgColour[0];
                if (dunBgColour >= 0)
                    f2 = Float(dunBgColour);
                else
                {
                    Float f5 = Float(int((uint32_t(dunBgColour) >> 1) | (dunBgColour & 1)));
                    f2 = f5 + f5;
                }
                int dunBgColour2 = w.dunBgColour[1];
                if (dunBgColour2 >= 0)
                    f3 = Float(dunBgColour2);
                else
                {
                    Float f5 = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                    f3 = f5 + f5;
                }
                int dunBgColour3 = w.dunBgColour[2];
                if (dunBgColour3 >= 0)
                    f4 = Float(dunBgColour3);
                else
                {
                    Float f5 = Float(int((uint32_t(dunBgColour3) >> 1) | (dunBgColour3 & 1)));
                    f4 = f5 + f5;
                }
                MGSetBGColor2(f2, f3, f4, 128.0f);
            }
            Float values4 = g_argValBuff[i].values[0];
            if (dunTeigiUraBgCol().tagId == fptosi(values4))
            {
                w.dunBgColour2[0] = fptoui(g_argValBuff[i].values[1]);
                w.dunBgColour2[1] = fptoui(g_argValBuff[i].values[2]);
                w.dunBgColour2[2] = fptoui(g_argValBuff[i].values[3]);
            }
            if (dunTeigiUraFog().tagId == fptosi(values4))
            {
                subFogRate().fogNear = g_argValBuff[i].values[1];
                subFogRate().fogFar = g_argValBuff[i].values[2];
                subFogRate().fogParam2 = g_argValBuff[i].values[6];
                subFogRate().fogParam3 = g_argValBuff[i].values[7];
                w.dunFogColour2[0] = fptoui(g_argValBuff[i].values[3]);
                w.dunFogColour2[1] = fptoui(g_argValBuff[i].values[4]);
                w.dunFogColour2[2] = fptoui(g_argValBuff[i].values[5]);
                frameAttributes->renderByte = 1;
            }
            if (dunTeigiSetPath().tagId == fptosi(values4))
                strcpy(pathName.address, (argStrBuff + i * 36).address);
            if (dunTeigiViewLevel().tagId == fptosi(g_argValBuff[i].values[0]))
                w.nowDngMap->viewLevel = g_argValBuff[i].values[1];
            if (dunTeigiBgModel().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int packFile2 = GetPackFile2(pack, argStrBuff + i * 36, frame + 0x388);
                if (!packFile2)
                    printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
                int loadMDSFile2 = LoadMDSFile2(packFile2, MapModelBuffer, 0, 0, 0);
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int bgModelCount = nowDngMap->bgModelCount;
                if (bgModelCount < 6)
                {
                    nowDngMap->bgModels[bgModelCount] = loadMDSFile2;
                    nowDngMap->bgModelCount++;
                }
            }
            if (dunTeigiDrawFlag().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int n = (argStrBuff + i * 36).address;
                Pointer<CFrame> frameSearch(CDungeonMap_GetFrameSearch(w.nowDngMap, n));
                if (!frameSearch)
                {
                    printf(int(0x29c2f0 /* "**** DFLAG:%s NotFound ****\n" */), n);
                    do
                    {
                    } while (turn(true));
                }
                Float values5 = g_argValBuff[i].values[2];
                fptosi(values5);
                int n2 = 2;
                if (fptosi(values5))
                    n2 = 1;
                frameSearch->attr.drawFlags = n2;
                frameSearch->collisionFlags = n2;
            }
            if (dunTeigiDummyModel().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int packFile2 = GetPackFile2(pack, argStrBuff + i * 36, frame + 0x388);
                if (!packFile2)
                    printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
                int loadMDSFile2 = LoadMDSFile2(packFile2, MapModelBuffer, 0, 0, 0);
                CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile2, 1);
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int dummyModelCount = nowDngMap->dummyModelCount;
                if (dummyModelCount < 3)
                {
                    nowDngMap->dummyModels[dummyModelCount] = loadMDSFile2;
                    nowDngMap->dummyModelCount++;
                }
            }
            if (dunTeigiDranParts().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int n = (argStrBuff + i * 36).address;
                int packFile2 = GetPackFile2(pack, n, frame + 0x388);
                if (!packFile2)
                    printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
                printf(int(0x29c310 /* "load dran %s\n" */), n);
                CDranMapField_LoadModel(w.nowDranMapField, packFile2, MapModelBuffer);
            }
            if (dunTeigiDranCols().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int packFile2 = GetPackFile2(pack, argStrBuff + i * 36, frame + 0x388);
                if (!packFile2)
                    printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
                CDranMapField_LoadCollision(w.nowDranMapField, packFile2, MapModelBuffer);
            }
            Float values5 = g_argValBuff[i].values[0];
            if (*TEIGI_DEF_PATS == fptosi(values5))
                teigiMdsLoadFrame->slot = 0;
            if (*TEIGI_DEF_ENDS == fptosi(values5))
            {
                w.teigiPartsCount++;
                if (w.teigiPartsCount >= 72)
                {
                    printf(int(0x29c320 /* "parts cnt over\n" */));
                    do
                    {
                    } while (turn(true));
                }
            }
            if (dunTeigiPtBase().tagId == fptosi(values5))
            {
                if (int(teigiMdsLoadFrame->slot) >= 6)
                {
                    printf(int(0x29c330 /* "[%d]parts num over !!\n" */), int(w.teigiPartsCount));
                    do
                    {
                    } while (turn(true));
                }
                int teigiFilePathCount = w.teigiFilePathCount;
                if (teigiFilePathCount >= 72)
                {
                    printf(int(0x29c350 /* "filePathNumOver = %d\n" */), teigiFilePathCount);
                    do
                    {
                    } while (turn(true));
                }
                strcpy(frame + 0x1f0, pathName.address);
                strcat(frame + 0x1f0, (argStrBuff + i * 36).address);
                int n = -1;
                for (int i2 = 0; turn(i2 < w.teigiFilePathCount); i2++)
                {
                    if (!strcmp((filePathList + i2 * 64).address, frame + 0x1f0))
                        n = i2;
                }
                if (n != -1)
                    files = Element(TeigiLoads, files, (frameList + n * 4).address).address;
                else
                {
                    if (argSpills->r5)
                    {
                        printf(int(0x29c368 /* "MISS DATA %s\n" */), int(frame + 0x1f0));
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        int packFile2 = GetPackFile2(pack, frame + 0x1f0, frame + 0x388);
                        if (!packFile2)
                            printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
                        files = LoadMDSFile2(packFile2, MapModelBuffer, 0, 0, 0);
                    }
                    else
                    {
                        LoadFile(frame + 0x1f0, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        files = LoadMDSFile2(w.readBuffer, MapModelBuffer, 0, 0, 0);
                    }
                    CFrame_SetAttr(files, frameAttributes, 1, 64);
                    SetFrameAttr(files, 1);
                    strcpy((filePathList + w.teigiFilePathCount * 64).address, frame + 0x1f0);
                    Element(TeigiLoads, files, (frameList + w.teigiFilePathCount * 4).address) = Pointer<CFrame>(files);
                    w.teigiFilePathCount++;
                }
                int fptosi2 = fptosi(g_argValBuff[i].values[6]);
                Float values6 = g_argValBuff[i].values[5];
                Float values7 = g_argValBuff[i].values[4];
                Float values8 = g_argValBuff[i].values[3];
                int fptosi3 = fptosi(g_argValBuff[i].values[2]);
                int teigiPartsCount = w.teigiPartsCount;
                int nowDngMap = w.nowDngMap.address;
                if (teigiPartsCount < 72)
                {
                    Pointer<DngMap> dngMap((teigiMdsLoadFrame->slot << 2) + (teigiPartsCount * 464 + nowDngMap));
                    dngMap->parts[0].subFrames[0] = Pointer<CFrame>(files);
                    Pointer<DngMap> dngMap2((teigiMdsLoadFrame->slot << 4) + (teigiPartsCount * 464 + nowDngMap));
                    dngMap2->parts[0].subOffsets[0].x = 10.0f * values8;
                    dngMap2->parts[0].subOffsets[0].y = 10.0f * values7;
                    dngMap2->parts[0].subOffsets[0].z = 10.0f * values6;
                    dngMap2->parts[0].subOffsets[0].w = 1.0f;
                    dngMap->parts[0].subTurns[0] = Float(fptosi2);
                    Pointer<CDungeonParts>(teigiPartsCount * 464 + nowDngMap + 1168)->half000 = fptosi3;
                }
                teigiMdsLoadFrame->slot++;
            }
            if (dunTeigiPtCols().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int teigiColCount = w.teigiColCount;
                if (teigiColCount >= 72)
                {
                    printf(int(0x29c380 /* "colNumOver = %d\n" */), teigiColCount);
                    do
                    {
                    } while (turn(true));
                }
                strcpy(frame + 0x1f0, pathName.address);
                strcat(frame + 0x1f0, (argStrBuff + i * 36).address);
                int n = -1;
                for (int i2 = 0; turn(i2 < w.teigiColCount); i2++)
                {
                    if (!strcmp((filePathColList + i2 * 64).address, frame + 0x1f0))
                        n = i2;
                }
                if (n != -1)
                    cols = Element(TeigiLoads, cols, (frameListCol + n * 4).address);
                else
                {
                    if (argSpills->r5)
                    {
                        printf(int(0x29c3a0 /* "MISS COL DATA %s\n" */), int(frame + 0x1f0));
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        int packFile2 = GetPackFile2(pack, frame + 0x1f0, frame + 0x388);
                        if (!packFile2)
                            printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
                        cols = Pointer<CFrame>(LoadCollisionFile2(packFile2, MapModelBuffer));
                    }
                    else
                    {
                        LoadFile(frame + 0x1f0, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        cols = Pointer<CFrame>(LoadCollisionFile2(w.readBuffer, MapModelBuffer));
                    }
                    cols->collisionFlags = 1;
                    if (CFrame_SearchFrame(cols, 0x29c3b8 /* "cdoor_al" */))
                        printf(int(0x29c3d0 /* "****** cdoor_al\n" */));
                    strcpy((filePathColList + w.teigiColCount * 64).address, frame + 0x1f0);
                    Element(TeigiLoads, cols, (frameListCol + w.teigiColCount * 4).address) = cols;
                    w.teigiColCount++;
                }
                int fptosi2 = fptosi(g_argValBuff[i].values[2]);
                int teigiPartsCount = w.teigiPartsCount;
                int n2 = teigiPartsCount * 464 + w.nowDngMap.address;
                Member(CDungeonParts, mainFrame, uint32_t(n2 + 1180)) = cols;
                Member(CDungeonParts, mainTurns, uint32_t(n2 + 1184)) = fptosi2;
            }
            if (dunTeigiPtCam().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int teigiColCount = w.teigiColCount;
                if (teigiColCount >= 72)
                {
                    printf(int(0x29c380 /* "colNumOver = %d\n" */), teigiColCount);
                    do
                    {
                    } while (turn(true));
                }
                strcpy(frame + 0x1f0, pathName.address);
                strcat(frame + 0x1f0, (argStrBuff + i * 36).address);
                int n = -1;
                for (int i2 = 0; turn(i2 < w.teigiColCount); i2++)
                {
                    if (!strcmp((filePathColList + i2 * 64).address, frame + 0x1f0))
                        n = i2;
                }
                if (n != -1)
                    cols2 = Element(TeigiLoads, cols, (frameListCol + n * 4).address).address;
                else
                {
                    if (argSpills->r5)
                    {
                        printf(int(0x29c3f0 /* "MISS CAM DATA %s\n" */), int(frame + 0x1f0));
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        int packFile2 = GetPackFile2(pack, frame + 0x1f0, frame + 0x388);
                        if (!packFile2)
                            break;
                        cols2 = LoadCollisionFile2(packFile2, MapModelBuffer);
                    }
                    else
                    {
                        LoadFile(frame + 0x1f0, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        cols2 = LoadCollisionFile2(w.readBuffer, MapModelBuffer);
                    }
                    *Pointer<uint32_t>(cols2) = 1;
                    strcpy((filePathColList + w.teigiColCount * 64).address, frame + 0x1f0);
                    Element(TeigiLoads, cols, (frameListCol + w.teigiColCount * 4).address) = Pointer<CFrame>(cols2);
                    w.teigiColCount++;
                }
                int fptosi2 = fptosi(g_argValBuff[i].values[2]);
                int teigiPartsCount = w.teigiPartsCount;
                int n2 = teigiPartsCount * 464 + w.nowDngMap.address;
                Member(CDungeonParts, extraFrame, uint32_t(n2 + 1172)) = Pointer<CFrame>(cols2);
                Member(CDungeonParts, half008, uint32_t(n2 + 1176)) = fptosi2;
            }
            if (dunTeigiPtDrawFlag().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int n = (argStrBuff + i * 36).address;
                Pointer<CFrame> frame2(CFrame_SearchFrame(files, n));
                if (!frame2)
                {
                    printf(int(0x29c2f0 /* "**** DFLAG:%s NotFound ****\n" */), n);
                    do
                    {
                    } while (turn(true));
                }
                Float values6 = g_argValBuff[i].values[2];
                fptosi(values6);
                int n2 = 2;
                if (fptosi(values6))
                    n2 = 1;
                frame2->attr.drawFlags = n2;
                frame2->collisionFlags = n2;
            }
            if (dunTeigiPtGlight().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                *Pointer<Quad>(frame + 0x290) = *Pointer<Quad>(0x27a6a0);
                *Pointer<Quad>(frame + 0x2a0) = *Pointer<Quad>(0x27a6b0);
                int teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(int(0x29c410 /* "over frame anim!\n" */));
                else
                {
                    strcpy((FrameObjAnim + teigiFrameAnimCount).address, (argStrBuff + i * 36).address);
                    int teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    FrameObjAnim[teigiFrameAnimCount2].type = 3;
                    FrameObjAnim[teigiFrameAnimCount2].mode = 6;
                    sceVu0CopyVector(AddressOf(FrameObjAnim + teigiFrameAnimCount2, start[0]).address, frame + 0x290);
                    int teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    sceVu0CopyVector(AddressOf(FrameObjAnim + teigiFrameAnimCount3, end[0]).address, frame + 0x2a0);
                    int teigiFrameAnimCount4 = w.teigiFrameAnimCount;
                    InitObjAnime(files, FrameObjAnim + teigiFrameAnimCount4);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtLight().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int teigiPartsCount = w.teigiPartsCount;
                Float values6 = g_argValBuff[i].values[3];
                Float values7 = g_argValBuff[i].values[2];
                Float values8 = g_argValBuff[i].values[1];
                int n = teigiPartsCount * 464 + w.nowDngMap.address;
                int pointCount = Member(CDungeonParts, pointCount, uint32_t(n + 1186));
                if (pointCount < 6)
                {
                    Pointer<FVector>(pointCount * 16 + n + 1200)->x = values8;
                    Member(FVector, y, uint32_t((Member(CDungeonParts, pointCount, uint32_t(n + 1186)) << 4) + n + 1204)) = values7;
                    Member(FVector, z, uint32_t((Member(CDungeonParts, pointCount, uint32_t(n + 1186)) << 4) + n + 1208)) = values6;
                    Pointer<CDungeonParts>(Member(CDungeonParts, pointCount, uint32_t(n + 1186)) + n)->pointKinds[1168] = 2;
                    Member(CDungeonParts, pointCount, uint32_t(n + 1186))++;
                }
            }
            if (dunTeigiPtHealZone().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                vector3->x = 10.0f * g_argValBuff[i].values[1];
                vector3->y = 10.0f * g_argValBuff[i].values[2];
                vector3->z = 10.0f * g_argValBuff[i].values[3];
                int teigiPartsCount = w.teigiPartsCount;
                CDungeonParts_SetHealZone(AddressOf(w.nowDngMap, parts[teigiPartsCount]), vector3, 10.0f * g_argValBuff[i].values[4], 10.0f * g_argValBuff[i].values[5]);
            }
            if (dunTeigiPtWater().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                Float f5 = 10.0f * g_argValBuff[i].values[1];
                vector6->x = f5;
                vector4->x = f5;
                Float f6 = 10.0f * g_argValBuff[i].values[4];
                vector7->x = f6;
                vector5->x = f6;
                Float f7 = 10.0f * g_argValBuff[i].values[2];
                vector7->y = f7;
                vector6->y = f7;
                vector5->y = f7;
                vector4->y = f7;
                Float f8 = 10.0f * g_argValBuff[i].values[3];
                vector5->z = f8;
                vector4->z = f8;
                Float f9 = 10.0f * g_argValBuff[i].values[6];
                vector7->z = f9;
                vector6->z = f9;
                teigiMdsLoadFrame->waterRed = fptoui(g_argValBuff[i].values[7]);
                teigiMdsLoadFrame->waterGreen = fptoui(g_argValBuff[i].values[8]);
                teigiMdsLoadFrame->waterBlue = fptoui(g_argValBuff[i].values[9]);
                int teigiPartsCount = w.teigiPartsCount;
                int nowDngMap = w.nowDngMap.address;
                Member(CDungeonParts, waterSet, uint32_t(teigiPartsCount * 464 + nowDngMap + 1312)) = 1;
                int n = teigiPartsCount * 464 + nowDngMap + 1168;
                sceVu0CopyVector(n + 160, vector4.address);
                sceVu0CopyVector(n + 176, vector5.address);
                sceVu0CopyVector(n + 192, vector6.address);
                sceVu0CopyVector(n + 208, vector7.address);
                Member(CDungeonParts, waterR, uint32_t(teigiPartsCount * 464 + nowDngMap + 1392)) = teigiMdsLoadFrame->waterRed;
                Member(CDungeonParts, waterG, uint32_t(teigiPartsCount * 464 + nowDngMap + 1396)) = teigiMdsLoadFrame->waterGreen;
                Member(CDungeonParts, waterB, uint32_t(teigiPartsCount * 464 + nowDngMap + 1400)) = teigiMdsLoadFrame->waterBlue;
                Member(CDungeonParts, wordEC, uint32_t(teigiPartsCount * 464 + nowDngMap + 1404)) = 0;
            }
            if (dunTeigiPtMarker().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                strcpy(frame + 0x300, (argStrBuff + i * 36).address);
                Float values6 = g_argValBuff[i].values[2];
                teigiMdsLoadFrame->event1Word20 = fptosi(g_argValBuff[i].values[3]);
                teigiMdsLoadFrame->event1Word28 = fptosi(g_argValBuff[i].values[4]);
                teigiMdsLoadFrame->event1Word24 = fptosi(g_argValBuff[i].values[5]);
                teigiMdsLoadFrame->event1Active = fptosi(g_argValBuff[i].values[6]);
                int fptosi2 = fptosi(g_argValBuff[i].values[7]);
                Pointer<CDungeonEvent> slot(CDungeonEventMan_SearchSlot(w.dunEventMan));
                if (slot)
                {
                    int teigiPartsCount = w.teigiPartsCount;
                    if (cols)
                    {
                        slot->frame = cols;
                        slot->markerFrame = CFrame_SearchFrame(slot->frame, frame + 0x300);
                        if (!slot->markerFrame)
                        {
                            printf(int(0x29c430 /* "*********** not fount null == %s\n" */), int(frame + 0x300));
                            goto L1;
                        }
                    }
                    slot->partsId = teigiPartsCount;
                    strcpy(slot.address, frame + 0x300);
                    slot->radius = values6;
                    slot->word20 = teigiMdsLoadFrame->event1Word20;
                    slot->word28 = teigiMdsLoadFrame->event1Word28;
                    slot->word24 = teigiMdsLoadFrame->event1Word24;
                    slot->hitKind = -1;
                    slot->element = -1;
                    slot->active = teigiMdsLoadFrame->event1Active;
                    slot->word38 = fptosi2;
                    slot->used = 1;
                }
            }
        L1:
            if (dunTeigiPtHitMarker().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                strcpy(frame + 0x320, (argStrBuff + i * 36).address);
                Float values6 = g_argValBuff[i].values[2];
                teigiMdsLoadFrame->event2Word20 = fptosi(g_argValBuff[i].values[3]);
                teigiMdsLoadFrame->event2HitKind = fptosi(g_argValBuff[i].values[4]);
                int fptosi2 = fptosi(g_argValBuff[i].values[5]);
                if (fptosi2 == -2)
                    fptosi2 = w.dunRubyElement;
                teigiMdsLoadFrame->event2Active = fptosi(g_argValBuff[i].values[6]);
                teigiMdsLoadFrame->event2Word38 = fptosi(g_argValBuff[i].values[7]);
                Pointer<CDungeonEvent> slot(CDungeonEventMan_SearchSlot(w.dunEventMan));
                if (slot)
                {
                    int teigiPartsCount = w.teigiPartsCount;
                    if (cols)
                    {
                        slot->frame = cols;
                        slot->markerFrame = CFrame_SearchFrame(slot->frame, frame + 0x320);
                        if (!slot->markerFrame)
                        {
                            printf(int(0x29c430 /* "*********** not fount null == %s\n" */), int(frame + 0x320));
                            goto L2;
                        }
                    }
                    slot->partsId = teigiPartsCount;
                    strcpy(slot.address, frame + 0x320);
                    slot->radius = values6;
                    slot->word20 = teigiMdsLoadFrame->event2Word20;
                    slot->word28 = 0;
                    slot->word24 = 0;
                    slot->hitKind = teigiMdsLoadFrame->event2HitKind;
                    slot->element = fptosi2;
                    slot->active = teigiMdsLoadFrame->event2Active;
                    slot->word38 = teigiMdsLoadFrame->event2Word38;
                    slot->used = 1;
                }
            }
        L2:
            if (dunTeigiPtRot().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(int(0x29c410 /* "over frame anim!\n" */));
                else
                {
                    OBJ_ANIME_SEQ_Initialize(FrameObjAnim + teigiFrameAnimCount);
                    int teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    FrameObjAnim[teigiFrameAnimCount2].type = 0;
                    FrameObjAnim[teigiFrameAnimCount2].mode = 0;
                    FrameObjAnim[teigiFrameAnimCount2].start[0] = g_argValBuff[i].values[2];
                    FrameObjAnim[teigiFrameAnimCount2].start[1] = g_argValBuff[i].values[3];
                    FrameObjAnim[teigiFrameAnimCount2].start[2] = g_argValBuff[i].values[4];
                    FrameObjAnim[teigiFrameAnimCount2].speed[0] = g_argValBuff[i].values[5];
                    FrameObjAnim[teigiFrameAnimCount2].speed[1] = g_argValBuff[i].values[6];
                    FrameObjAnim[teigiFrameAnimCount2].speed[2] = g_argValBuff[i].values[7];
                    strcpy((FrameObjAnim + teigiFrameAnimCount2).address, (argStrBuff + i * 36).address);
                    int teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    InitObjAnime(files, FrameObjAnim + teigiFrameAnimCount3);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtScale().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(int(0x29c410 /* "over frame anim!\n" */));
                else
                {
                    OBJ_ANIME_SEQ_Initialize(FrameObjAnim + teigiFrameAnimCount);
                    int teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    FrameObjAnim[teigiFrameAnimCount2].type = 2;
                    FrameObjAnim[teigiFrameAnimCount2].mode = 2;
                    FrameObjAnim[teigiFrameAnimCount2].start[0] = g_argValBuff[i].values[2];
                    FrameObjAnim[teigiFrameAnimCount2].start[1] = g_argValBuff[i].values[3];
                    FrameObjAnim[teigiFrameAnimCount2].start[2] = g_argValBuff[i].values[4];
                    FrameObjAnim[teigiFrameAnimCount2].end[0] = g_argValBuff[i].values[5];
                    FrameObjAnim[teigiFrameAnimCount2].end[1] = g_argValBuff[i].values[6];
                    FrameObjAnim[teigiFrameAnimCount2].end[2] = g_argValBuff[i].values[7];
                    FrameObjAnim[teigiFrameAnimCount2].speed[0] = g_argValBuff[i].values[8];
                    FrameObjAnim[teigiFrameAnimCount2].speed[1] = g_argValBuff[i].values[9];
                    FrameObjAnim[teigiFrameAnimCount2].speed[2] = g_argValBuff[i].values[10];
                    strcpy((FrameObjAnim + teigiFrameAnimCount2).address, (argStrBuff + i * 36).address);
                    int teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    InitObjAnime(files, FrameObjAnim + teigiFrameAnimCount3);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtNpc().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                strcpy(frame + 0x340, (argStrBuff + i * 36).address);
                int fptosi2 = fptosi(g_argValBuff[i].values[2]);
                vector8->x = g_argValBuff[i].values[3];
                vector8->y = g_argValBuff[i].values[4];
                vector8->z = g_argValBuff[i].values[5];
                vector8->w = 1.0f;
                vector9->x = g_argValBuff[i].values[6];
                vector9->y = g_argValBuff[i].values[7];
                vector9->z = g_argValBuff[i].values[8];
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    Float f5 = 0.017453289f * asFloat(*Pointer<uint32_t>(i2 * 4 + teigiMdsLoadFrame.address + 880));
                    *Pointer<uint32_t>(i2 * 4 + teigiMdsLoadFrame.address + 880) = f5.bits;
                    if (f5 > 3.141592f)
                        *Pointer<uint32_t>(i2 * 4 + teigiMdsLoadFrame.address + 880) = (asFloat(*Pointer<uint32_t>(i2 * 4 + teigiMdsLoadFrame.address + 880)) - 6.283184f).bits;
                    Float f6 = asFloat(*Pointer<uint32_t>(i2 * 4 + teigiMdsLoadFrame.address + 880));
                    if (f6 < -3.141592f)
                        *Pointer<uint32_t>(i2 * 4 + teigiMdsLoadFrame.address + 880) = (f6 + 6.283184f).bits;
                }
                int fptosi3 = fptosi(g_argValBuff[i].values[9]);
                int fptosi4 = fptosi(g_argValBuff[i].values[10]);
                int packFile2 = GetPackFile2(pack, frame + 0x340, frame + 0x38c);
                Pointer<StackArgs>(teigiMdsLoadFrame.address)->arg9 = 0x1f06650;
                CDungeonMap_SetNPC(w.nowDngMap, fptosi2, packFile2, w.teigiPartsCount, vector8, vector9, fptosi3, fptosi4, int(*Pointer<uint64_t>(teigiMdsLoadFrame.address)));
            }
            if (dunTeigiPtFire().tagId == fptosi(g_argValBuff[i].values[0]))
            {
                int teigiPartsCount = w.teigiPartsCount;
                Float values6 = g_argValBuff[i].values[3];
                Float values7 = g_argValBuff[i].values[2];
                Float values8 = g_argValBuff[i].values[1];
                int n = teigiPartsCount * 464 + w.nowDngMap.address;
                int pointCount = Member(CDungeonParts, pointCount, uint32_t(n + 1186));
                if (pointCount < 6)
                {
                    Pointer<FVector>(pointCount * 16 + n + 1200)->x = values8;
                    Member(FVector, y, uint32_t((Member(CDungeonParts, pointCount, uint32_t(n + 1186)) << 4) + n + 1204)) = values7;
                    Member(FVector, z, uint32_t((Member(CDungeonParts, pointCount, uint32_t(n + 1186)) << 4) + n + 1208)) = values6;
                    Pointer<CDungeonParts>(Member(CDungeonParts, pointCount, uint32_t(n + 1186)) + n)->pointKinds[1168] = 3;
                    Member(CDungeonParts, pointCount, uint32_t(n + 1186))++;
                }
            }
            i++;
        }
        printf(int(0x29c2e0 /* "ERR = %s\n" */), int(frame + 0x1f0));
        do
        {
        } while (turn(true));
    }
    DC_WAITS(0x1ce9f0);

    // int checkArg(char *, int, int *): a definition line's arguments read into the current entry (teigiEntry):
    // numbers, floats and names by the keyword's kinds; the characters read.
    DC_FUNCTION(0x1cda20, "checkArg__FPciPi", int, checkArg, (int a0, int a1, Pointer<TeigiTag> a2))
    {
        World &w = world();
        int skipSpace2 = a1;
        if (!a2->argCount)
            return a1;
        for (int i = 0; turn(i < a2->argCount); i++)
        {
            int teigiEntry = w.teigiEntry;
            g_argValBuff[teigiEntry].values[0] = Float(a2->tagId);
            int argKinds = a2->argKinds[i];
            if (argKinds != 2)
            {
                if (argKinds != 1)
                {
                    if (!argKinds)
                    {
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) != 34)
                            return -1;
                        int i2 = skipSpace2 + 1;
                        int i3;
                        for (i3 = 0; turn(i3 < 32); i3++)
                        {
                            int n = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n == 34)
                            {
                                argStrBuff[i3 + teigiEntry * 36] = 0;
                                i2++;
                                break;
                            }
                            argStrBuff[i3 + teigiEntry * 36] = n;
                            i2++;
                        }
                        if (i3 == 32)
                            return -1;
                        skipSpace2 = skipSpace(a0, i2);
                    }
                }
                else
                {
                    if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) != 44)
                        return -1;
                    int skipSpace3 = skipSpace(a0, skipSpace2 + 1);
                    int i2 = skipSpace3;
                    int n = a0 + skipSpace3;
                    if (!memcmp(n, 0x29c1f0 /* "ON" */, 2))
                    {
                        g_argValBuff[w.teigiEntry].values[i + 1] = 1.0f;
                        if (i >= 32)
                            printf(int(0x29c200 /* "************TAG OVER!!\n" */));
                        i2 += 2;
                    }
                    else if (!memcmp(n, 0x29c218 /* "OFF" */, 3))
                    {
                        g_argValBuff[w.teigiEntry].values[i + 1] = 0.0f;
                        if (i >= 32)
                            printf(int(0x29c200 /* "************TAG OVER!!\n" */));
                        i2 += 3;
                    }
                    else
                    {
                        int n2 = 0;
                        int n3 = int8_t(*Pointer<uint8_t>(n));
                        if (n3 == 45)
                            n2 = 1;
                        if (n3 >= 48 && n3 < 58)
                            n2 = 1;
                        if (!n2)
                            return -1;
                        Float dptofp2 = dptofp(atof(n));
                        g_argValBuff[w.teigiEntry].values[i + 1] = dptofp2;
                        if (i >= 32)
                            printf(int(0x29c200 /* "************TAG OVER!!\n" */));
                        int i3;
                        for (i3 = 0; turn(i3 < 32); i3++)
                        {
                            int n4 = 0;
                            if (int8_t(*Pointer<uint8_t>(a0 + i2)) == 45)
                            {
                                i2++;
                                n4 = 1;
                            }
                            int n5 = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n5 >= 48 && n5 < 58)
                            {
                                i2++;
                                n4 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a0 + i2)) == 46)
                            {
                                i2++;
                                n4 = 1;
                            }
                            if (!n4)
                                break;
                        }
                        if (i3 == 32)
                            return -1;
                    }
                    skipSpace2 = skipSpace(a0, i2);
                }
            }
            else
            {
                int n = a0 + skipSpace2;
                if (!memcmp(n, 0x29c1f0 /* "ON" */, 2))
                {
                    g_argValBuff[w.teigiEntry].values[i + 1] = 1.0f;
                    if (i >= 32)
                        printf(int(0x29c200 /* "************TAG OVER!!\n" */));
                    skipSpace2 += 2;
                }
                else if (!memcmp(n, 0x29c218 /* "OFF" */, 3))
                {
                    g_argValBuff[w.teigiEntry].values[i + 1] = 0.0f;
                    if (i >= 32)
                        printf(int(0x29c200 /* "************TAG OVER!!\n" */));
                    skipSpace2 += 3;
                }
                else
                {
                    int n2 = 0;
                    int n3 = int8_t(*Pointer<uint8_t>(n));
                    if (n3 == 45)
                        n2 = 1;
                    if (n3 >= 48 && n3 < 58)
                        n2 = 1;
                    if (!n2)
                        return -1;
                    Float dptofp2 = dptofp(atof(n));
                    g_argValBuff[w.teigiEntry].values[i + 1] = dptofp2;
                    if (i >= 32)
                        printf(int(0x29c200 /* "************TAG OVER!!\n" */));
                    int i2;
                    for (i2 = 0; turn(i2 < 32); i2++)
                    {
                        int n4 = 0;
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) == 45)
                        {
                            skipSpace2++;
                            n4 = 1;
                        }
                        int n5 = int8_t(*Pointer<uint8_t>(a0 + skipSpace2));
                        if (n5 >= 48 && n5 < 58)
                        {
                            skipSpace2++;
                            n4 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) == 46)
                        {
                            skipSpace2++;
                            n4 = 1;
                        }
                        if (!n4)
                            break;
                    }
                    if (i2 == 32)
                        return -1;
                }
                skipSpace2 = skipSpace(a0, skipSpace2);
            }
        }
        return skipSpace2;
    }

    // void TEIGIImgLoad(unsigned *pack, CDataAlloc2<1> *): the floor definitions' images loaded from the pack.
    DC_FUNCTION(0x1ce450, "TEIGIImgLoad__FPUiP14CDataAlloc2<1>", void, TEIGIImgLoad, (int pack, Pointer<CDataAlloc2> a1))
    {
        Frame<0x220> frame;
        Pointer<TEIGIImgLoadFrame> tEIGIImgLoadFrame(frame + 0x0);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x200);
        int i = 0;
        strcpy(pathName.address, 0x29c288);
        int i2 = 0x27a610;
        int i3 = frame + 0x190;
        int i4 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i2 + 8));
        *Pointer<uint64_t>(i3) = *Pointer<uint64_t>(i2);
        *Pointer<uint32_t>(i3 + 8) = f2.bits;
        int i5 = 0x27a650;
        int i6 = frame + 0x1d0;
        int i7 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad;
            i6 += 16;
        } while (turn(i7 > 0));
        *Pointer<uint32_t>(i6) = *Pointer<uint32_t>(i5);
        uint64_t dword10 = minimapTexInit().dword10;
        *Pointer<Quad>(textureFileEntry.address) = *Pointer<Quad>(0x27a680);
        *Pointer<uint64_t>(textureFileEntry.address + 16) = dword10;
        for (int i8 = 0; turn(i8 < 4); i8++)
            CTextureManager_DeleteTextureBlock(TexManager, i8 + 64);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_CleanUpBuffer(TexManager);
        for (int i8 = 0; turn(i8 < world().teigiEntry); i8++)
        {
            if (dunTeigiSetPath().tagId == fptosi(g_argValBuff[i8].values[0]))
                strcpy(pathName.address, (argStrBuff + i8 * 36).address);
            if (dunTeigiGrdImg().tagId == fptosi(g_argValBuff[i8].values[0]))
            {
                strcpy(frame + 0x90, pathName.address);
                int n = (argStrBuff + i8 * 36).address;
                strcat(frame + 0x90, n);
                strcpy(n, frame + 0x90);
                int n2 = a1->base + (a1->used << 4);
                int packFile2 = GetPackFile2(pack, n, frame + 0x21c);
                CDataAlloc2_1_Alloc(a1, (((tEIGIImgLoadFrame->packSize >> 6) + 1) << 6) >> 4);
                memcpy(n2, packFile2, tEIGIImgLoadFrame->packSize);
                tEIGIImgLoadFrame->textures[i].name = n2;
                tEIGIImgLoadFrame->textures[i].slot = 3;
                tEIGIImgLoadFrame->textures[i].value = fptosi(g_argValBuff[i8].values[2]);
                i++;
                tEIGIImgLoadFrame->textures[i].name = 0;
                CTextureManager_DeleteTextureBlock(TexManager, 3);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_CleanUpBuffer(TexManager);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x190);
                CTextureAnime_Initialize(BtTexAnime, BtTexAnimeData, 96);
                int packFile22 = GetPackFile2(pack, 0x29c2a8 /* "texanime.cfg" */, frame + 0x21c);
                if (packFile22)
                {
                    for (int i9 = 0; turn(i9 < 96); i9++)
                        CTexAnimeData_Initialize(BtTexAnimeData + i9 * 88);
                    CTextureAnime_LoadCFGFile(BtTexAnime, packFile22, tEIGIImgLoadFrame->packSize);
                }
            }
            if (dunTeigiFireImg().tagId == fptosi(g_argValBuff[i8].values[0]))
            {
                strcpy(frame + 0x90, pathName.address);
                int n = (argStrBuff + i8 * 36).address;
                strcat(frame + 0x90, n);
                printf(int(0x29c2b8 /* "%s\n" */), n);
                tEIGIImgLoadFrame->textures2[1].name = GetPackFile2(pack, 0x29c2c0 /* "fire.img" */, frame + 0x21c);
                if (!tEIGIImgLoadFrame->textures2[1].name)
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(TexManager, 14);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_CleanUpBuffer(TexManager);
                CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x1d0);
            }
            if (dunTeigiMinimapImg().tagId == fptosi(g_argValBuff[i8].values[0]))
            {
                strcpy(frame + 0x90, pathName.address);
                strcat(frame + 0x90, (argStrBuff + i8 * 36).address);
                textureFileEntry->name = GetPackFile2(pack, frame + 0x90, frame + 0x21c);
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
    DC_FUNCTION(0x1cd510, "AddCollision__13CDranMapFieldFP6CCPolyi7CBoxVu0", int, CDranMapField_AddCollision, (Pointer<DranMapField> self, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        int i = a2;
        Quad quad = *Pointer<Quad>(a3 + 16);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(a3);
        *Pointer<Quad>(frame + 0x50 + 16) = quad;
        if (!self->colCount)
            return i;
        for (int i2 = 0; turn(i2 < self->colCount); i2++)
        {
            int colFrames = self->colFrames[i2].address;
            if (colFrames && self->pieceStates[i2] >= 2)
                i += CFrame_PickUpNearPoly(colFrames, a1 + i * 80, frame + 0x50);
        }
        return i;
    }

    // CDranMapField::Draw(): a leaf (no calls).
    DC_FUNCTION(0x1cd720, "Draw__13CDranMapFieldFv", void, CDranMapField_Draw, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        for (int i = 0; turn(i < self->modelCount); i++)
        {
            if (self->models[i].rootFrame && self->pieceStates[i])
                callAt<void>(self->models[i].vtable->draw, int(AddressOf(self, models[i]).address));
        }
    }

    // CDranMapField::Step(): it calls SndSePlay, CCharacter::GetNowTime.
    DC_FUNCTION(0x1cd7d0, "Step__13CDranMapFieldFv", void, CDranMapField_Step, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        for (int i = 0; turn(i < self->modelCount); i++)
        {
            if (self->models[i].rootFrame)
            {
                int pieceStates = self->pieceStates[i];
                if (pieceStates > 0)
                {
                    if (pieceStates == 2)
                    {
                        SndSePlay(1737, -1, 0);
                        self->pieceStates[i]--;
                    }
                    if (self->pieceStates[i] == 1)
                    {
                        callAt<void>(self->models[i].vtable->step, int(AddressOf(self, models[i]).address));
                        if (CCharacter_GetNowTime(AddressOf(self, models[i])) >= 59.0f)
                            self->pieceStates[i]--;
                    }
                }
            }
        }
    }

    // skipSpace(char *, int): it calls memcmp.
    DC_FUNCTION(0x1cd910, "skipSpace__FPci", int, skipSpace, (int a0, int a1))
    {
        int i = a1;
        for (;;)
        {
            int n = *teigiFileSize;
            if (i >= n)
                return n;
            loopTurned();
            int n2 = 0;
            if (!memcmp(a0 + i, 0x29c1e0, 2))
            {
                i++;
                n2 = 1;
            }
            int n3 = int8_t(*Pointer<uint8_t>(a0 + i));
            if (n3 == 32)
                n2 = 1;
            if (n3 == 9)
                n2 = 1;
            if (!n3)
            {
                i++;
                n2 = 1;
            }
            if (!memcmp(a0 + i, 0x29c1e8, 2))
            {
                while (turn(*Pointer<uint8_t>(a0 + i)))
                    i++;
                i++;
                n2 = 1;
            }
            if (!n2)
                return i;
            i++;
        }
    }

    // CDranMapField::LoadModel(unsigned int *, CDataAlloc2<1> *): it calls printf.
    DC_FUNCTION(0x1cd3c0, "LoadModel__13CDranMapFieldFPUiP14CDataAlloc2<1>", void, CDranMapField_LoadModel, (Pointer<DranMapField> self, int a1, int a2))
    {
        int modelCount = self->modelCount;
        if (modelCount >= 12)
        {
            printf(int(0x29bfd0 /* " ************* over!!\n" */), a1, a2);
            return;
        }
        callAt<void>(self->models[modelCount].vtable->initialize, int(AddressOf(self, models[modelCount]).address), a1, a2);
        Pointer<CCharacter> character2 = AddressOf(self, models[self->modelCount]);
        callAt<void>(character2->vtable->loadPackData, int(character2.address), a1, int(0x29bdf8 /* "info.cfg" */), a2, a2);
        Pointer<CCharacter> character3 = AddressOf(self, models[self->modelCount]);
        callAt<void>(character3->vtable->setPositionXyz, int(character3.address), Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CCharacter> character4 = AddressOf(self, models[self->modelCount]);
        callAt<void>(character4->vtable->setRotationXyz, int(character4.address), Float(0.0f), Float(0.0f), Float(0.0f));
        self->modelCount++;
    }

    // CDranMapField::LoadCollision(unsigned int *, CDataAlloc2<1> *): it calls LoadCollisionFile, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1cd610, "LoadCollision__13CDranMapFieldFPUiP14CDataAlloc2<1>", void, CDranMapField_LoadCollision, (Pointer<DranMapField> self, int a1, int a2))
    {
        if (self->colCount >= 12)
        {
            printf(int(0x29bfd0 /* " ************* over!!\n" */), a1, a2);
            return;
        }
        int loadCollisionFile2 = LoadCollisionFile2(a1, a2);
        self->colFrames[self->colCount] = Pointer<CFrame>(loadCollisionFile2);
        CFrame_SetPosition2(self->colFrames[self->colCount], 0.0f, 0.0f, 0.0f);
        CFrame_SetRotation(self->colFrames[self->colCount], 0.0f, 0.0f, 0.0f);
        self->colCount++;
    }
}
