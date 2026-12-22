// The dungeon's floor definitions (TEIGIAnalyz): a text file ("def" lines) read into the data allocator, its line ends
// cut, then each tag matched against the keyword table at 0x27A4D0 (null-ended) and its arguments read (checkArg) into
// the targets at 0x27A570; keywords 11 and 12 take a number into the current entry of the table at 0x1D6B620 (0x90
// bytes each, 640 at most). Before reading, a random number 0..4 is drawn into dunRubyElement (0 on floor 8 of dungeon
// 2). The table's end mark (0x7E, which the routine sets and checks at its end) left guest RAM for the native world
// (world.h: teigiEndMark): this routine is its only reader and writer. TEIGIMdsLoad turns the table into the floor; its
// counts and colours are native too (world.h: teigi..., dun...Colour).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kRand = 0x1046f8, kFptosi = 0x1110b0, kAlign64 = 0x127980, kAlloc = 0x1278a0,
                           kLoadFile = 0x13f360, kWaitLoading = 0x153f70, kSkipSpace = 0x1cd910, kCheckArg = 0x1cda20,
                           kStrlen = 0x105680, kMemcmp = 0x103318, kPrintf = 0x104698, kExit = 0x101770;
        constexpr uint32_t kAllocator = 0x1f06650; // CDataAlloc2<1>: its base at +0, its used 16-byte blocks at +8
        constexpr uint32_t kKeywords = 0x27a4d0, kTargets = 0x27a570, kEntries = 0x1d6b620;
        constexpr int16_t kSize = -0x6bf0;
        constexpr uint32_t kEndMark = 0x7e;
    }

    // void TEIGIAnalyz(char *name). s0 name, then the read position; s1 the keyword's slot; s2 matched; s3 its
    // length; s4 the text; s5 the slot's address; s6 the slot x 4.
    DC_FUNCTION(0x1ce090, "TEIGIAnalyz__FPc", void, TEIGIAnalyz, (int name))
    {
        World &w = world();
        int dunRubyElement, n, i, n2, n3, skipSpace2, skipSpace3, i2, n4, n5;
        int n6, n7, strlen2, teigiEntry, skipSpace4, checkArg2;
        w.teigiEntry = 0;
        w.teigiEndMark = kEndMark;
        w.dunRubyElement = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
        dunRubyElement = w.dunRubyElement;
        if (dunRubyElement < 0 || dunRubyElement >= 5)
            w.dunRubyElement = 0;
        if (w.dunNumber == 2 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) == 8)
            w.dunRubyElement = 0;
        CDataAlloc2_1_Align64(kAllocator);
        n = mapModelBuffer().base + (mapModelBuffer().used << 4);
        if (!LoadFile(name, n, 0x2a2c00))
            return;
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(kAllocator, (int(*Pointer<uint32_t>(0x2a2c00)) >> 4) + 1);
        CDataAlloc2_1_Align64(kAllocator);
        for (i = 0; turn(i < int(*Pointer<uint32_t>(0x2a2c00))); i++)
        {
            n2 = n + i;
            if (int8_t(*Pointer<uint8_t>(n2)) == 13)
            {
                n3 = n2 + 1;
                if (int8_t(*Pointer<uint8_t>(n2 + 1)) == 10)
                {
                    *Pointer<uint8_t>(n3) = 0;
                    *Pointer<uint8_t>(n2) = 0;
                }
            }
        }
        skipSpace2 = 0;
        for (;;)
        {
            if (skipSpace2 >= int(*Pointer<uint32_t>(0x2a2c00)))
                goto L1;
            loopTurned();
            skipSpace3 = skipSpace(n, skipSpace2);
            i2 = 0;
            n4 = 0;
            for (;;)
            {
                n5 = i2 << 2;
                n6 = n5 + kKeywords;
                n7 = *Pointer<uint32_t>(n6);
                if (!n7)
                    goto L2;
                loopTurned();
                strlen2 = strlen(n7);
                if (!memcmp(n + skipSpace3, *Pointer<uint32_t>(n6), strlen2))
                    break;
                i2++;
            }
            if (uint32_t(i2 - 11) < 2)
            {
                skipSpace3 = skipSpace(n, skipSpace3 + strlen2);
                teigiEntry = w.teigiEntry;
                *Pointer<uint32_t>(teigiEntry * 144 + kEntries) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(n5 + kTargets)))).bits;
            }
            else
            {
                skipSpace4 = skipSpace(n, skipSpace3 + strlen2);
                checkArg2 = checkArg(n, skipSpace4, *Pointer<uint32_t>(n5 + kTargets));
                if (checkArg2 == -1)
                {
                    printf(int(0x29c220 /* "def Error:%s\n" */), int(*Pointer<uint32_t>(n6)));
                    game_exit2(-1);
                }
                skipSpace3 = skipSpace(n, checkArg2);
            }
            w.teigiEntry++;
            if (w.teigiEntry >= 640)
                break;
            n4 = 1;
        L2:
            if (!n4)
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
    L1:
        if (w.teigiEndMark == kEndMark)
            return;
        printf(int(0x29c270 /* "TAG MEM ERR2 !!\n" */));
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
        World &w = world();
        Pointer<CFrame> cols, frameSearch, frame2;
        int i, i2, n, fptosi2, n2, n3, n4, n5, n6, n7;
        int fptosi3, n8, n9, n10, n11, n12, n13, dunBgColour, dunBgColour2, dunBgColour3;
        int packFile2, loadMDSFile2, bgModelCount, n14, n15, packFile22, loadMDSFile22, dummyModelCount, n16, packFile23;
        int packFile24, teigiFilePathCount, n17, i3, files = 0, packFile25, fptosi4, fptosi5, teigiPartsCount, nowDngMap3;
        int n18, teigiColCount, n19, i4, packFile26, fptosi6, teigiPartsCount2, n20, teigiColCount2, n21;
        int i5, cols2, packFile27, fptosi7, teigiPartsCount3, n22, n23, n24, teigiFrameAnimCount, teigiFrameAnimCount2;
        int n25, teigiFrameAnimCount3, teigiFrameAnimCount4, teigiPartsCount4, n26, pointCount, teigiPartsCount5, teigiPartsCount6, nowDngMap4, n27;
        int n28, n29, n30, fptosi8, teigiPartsCount7, fptosi9, teigiPartsCount8, teigiFrameAnimCount5, teigiFrameAnimCount6, n31;
        int teigiFrameAnimCount7, teigiFrameAnimCount8, teigiFrameAnimCount9, n32, teigiFrameAnimCount10, fptosi10, i6, n33, fptosi11, fptosi12;
        int packFile28, teigiPartsCount9, n34, pointCount2;
        Pointer<TeigiEntry> teigiEntry;
        Float values, values2, values3, f, f2, f3, f4, f5, f6, values4;
        Float values5, values6, values7, values8, values9, values10, values11, values12, values13, f7;
        Float f8, f9, f10, f11, values14, values15, f12, f13, values16, values17;
        Float values18;
        Pointer<DngMap> nowDngMap, nowDngMap2, dngMap, dngMap2;
        Pointer<CDungeonEvent> slot, slot2;
        Member(ArgSpills, r5, frame + 0x12c) = floor2;
        cols = nullptr;
        CFrameAttr_construct(frame + 0x130);
        CFrameAttr_construct(frame + 0x190);
        Member(FrameAttributes, attrFloat, frame + 0x194) = Float(20.0f).bits;
        Member(FrameAttributes, scissor, frame + 0x198) = 1;
        Member(FrameAttributes, renderBit, frame + 0x19b) = 0;
        w.teigiFrameAnimCount = 0;
        for (i = 0; turn(i < 48); i++)
            Member(ObjAnimeSeq, type, uint32_t(i * 144 + 0x1d81f30)) = -1;
        w.teigiPartsCount = 0;
        if (!Member(ArgSpills, r5, frame + 0x12c))
        {
            w.teigiFilePathCount = 0;
            w.teigiColCount = 0;
        }
        strcpy(0x1d81e20, 0x29c288);
        i2 = 0;
        for (;;)
        {
            if (i2 >= w.teigiEntry)
                return;
            loopTurned();
            n = i2 * 144;
            teigiEntry = Pointer<TeigiEntry>(n + 0x1d6b620);
            if (dunTeigiDebugFlag().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                w.teigiDebug = fptosi(asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624))));
                printf(int(0x29c2d0), int(w.teigiDebug));
            }
            values = asFloat(teigiEntry->values[0]);
            if (dunTeigiRunSpeed().tagId == fptosi(values))
                w.dunMoveScale = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
            if (dunTeigiLightC().tagId == fptosi(values))
            {
                fptosi2 = fptosi(asFloat(Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c))));
                Pointer<FVector>(frame + 0x270)->x = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
                n2 = frame + 0x274;
                Member(FVector, y, uint32_t(n2)) = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                n3 = frame + 0x278;
                Member(FVector, z, uint32_t(n3)) = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
                n4 = frame + 0x270;
                sceVu0Normalize(n4, n4);
                n5 = fptosi2 - 1;
                n6 = n5 << 2;
                Element(TitleLightSet, dirX, uint32_t(n6 + 0x1df86b0)) = Pointer<FVector>(frame + 0x270)->x;
                Element(TitleLightSet, dirY, uint32_t(n6 + 0x1df86c0)) = Member(FVector, y, uint32_t(n2));
                Element(TitleLightSet, dirZ, uint32_t(n6 + 0x1df86d0)) = Member(FVector, z, uint32_t(n3));
                n7 = n5 << 4;
                Member(TitleLightSet, colours[0].x, uint32_t(n7 + 0x1df86f0)) = Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630));
                Member(TitleLightSet, colours[0].y, uint32_t(n7 + 0x1df86f4)) = Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634));
                Member(TitleLightSet, colours[0].z, uint32_t(n7 + 0x1df86f8)) = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
            }
            values2 = asFloat(teigiEntry->values[0]);
            if (dunTeigiAmbient().tagId == fptosi(values2))
            {
                mainAmbientLight().x = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
                mainAmbientLight().y = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                mainAmbientLight().z = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
            }
            if (dunTeigiUraLightC().tagId == fptosi(values2))
            {
                fptosi3 = fptosi(asFloat(Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c))));
                Pointer<FVector>(frame + 0x280)->x = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
                n8 = frame + 0x284;
                Member(FVector, y, uint32_t(n8)) = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                n9 = frame + 0x288;
                Member(FVector, z, uint32_t(n9)) = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
                n10 = frame + 0x280;
                sceVu0Normalize(n10, n10);
                n11 = fptosi3 - 1;
                n12 = n11 << 2;
                Element(TitleLightSet, dirX, uint32_t(n12 + 0x1df8740)) = Pointer<FVector>(frame + 0x280)->x;
                Element(TitleLightSet, dirY, uint32_t(n12 + 0x1df8750)) = Member(FVector, y, uint32_t(n8));
                Element(TitleLightSet, dirZ, uint32_t(n12 + 0x1df8760)) = Member(FVector, z, uint32_t(n9));
                n13 = n11 << 4;
                Member(TitleLightSet, colours[0].x, uint32_t(n13 + 0x1df8780)) = Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630));
                Member(TitleLightSet, colours[0].y, uint32_t(n13 + 0x1df8784)) = Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634));
                Member(TitleLightSet, colours[0].z, uint32_t(n13 + 0x1df8788)) = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
            }
            values3 = asFloat(teigiEntry->values[0]);
            if (dunTeigiUraAmbient().tagId == fptosi(values3))
            {
                subAmbientLight().x = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
                subAmbientLight().y = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                subAmbientLight().z = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
            }
            if (dunTeigiFog().tagId == fptosi(values3))
            {
                mainFogRate().fogNear = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
                mainFogRate().fogFar = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                mainFogRate().fogParam2 = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
                mainFogRate().fogParam3 = Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c));
                w.dunFogColour[0] = fptoui(asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c))));
                w.dunFogColour[1] = fptoui(asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630))));
                w.dunFogColour[2] = fptoui(asFloat(Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634))));
                Member(FrameAttributes, renderByte, frame + 0x19c) = 1;
            }
            if (dunTeigiBgCol().tagId == fptosi(values3))
            {
                w.dunBgColour[0] = fptoui(asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624))));
                w.dunBgColour[1] = fptoui(asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628))));
                w.dunBgColour[2] = fptoui(asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c))));
                dunBgColour = w.dunBgColour[0];
                if (dunBgColour >= 0)
                    f = Float(dunBgColour);
                else
                {
                    f2 = Float(int((uint32_t(dunBgColour) >> 1) | (dunBgColour & 1)));
                    f = f2 + f2;
                }
                dunBgColour2 = w.dunBgColour[1];
                if (dunBgColour2 >= 0)
                    f3 = Float(dunBgColour2);
                else
                {
                    f4 = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                    f3 = f4 + f4;
                }
                dunBgColour3 = w.dunBgColour[2];
                if (dunBgColour3 >= 0)
                    f5 = Float(dunBgColour3);
                else
                {
                    f6 = Float(int((uint32_t(dunBgColour3) >> 1) | (dunBgColour3 & 1)));
                    f5 = f6 + f6;
                }
                MGSetBGColor2(f, f3, f5, 128.0f);
            }
            values4 = asFloat(teigiEntry->values[0]);
            if (dunTeigiUraBgCol().tagId == fptosi(values4))
            {
                w.dunBgColour2[0] = fptoui(asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624))));
                w.dunBgColour2[1] = fptoui(asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628))));
                w.dunBgColour2[2] = fptoui(asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c))));
            }
            if (dunTeigiUraFog().tagId == fptosi(values4))
            {
                subFogRate().fogNear = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
                subFogRate().fogFar = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                subFogRate().fogParam2 = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
                subFogRate().fogParam3 = Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c));
                w.dunFogColour2[0] = fptoui(asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c))));
                w.dunFogColour2[1] = fptoui(asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630))));
                w.dunFogColour2[2] = fptoui(asFloat(Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634))));
                Member(FrameAttributes, renderByte, frame + 0x19c) = 1;
            }
            if (dunTeigiSetPath().tagId == fptosi(values4))
                strcpy(0x1d81e20, i2 * 36 + 0x1d65c20);
            if (dunTeigiViewLevel().tagId == fptosi(asFloat(teigiEntry->values[0])))
                Pointer<DngMap>(w.nowDngMap)->viewLevel = Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624));
            if (dunTeigiBgModel().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                packFile2 = GetPackFile2(pack, i2 * 36 + 0x1d65c20, frame + 0x388);
                if (!packFile2)
                    printf(int(0x29c2e0), int(frame + 0x1f0));
                loadMDSFile2 = LoadMDSFile2(packFile2, 0x1f06650, 0, 0, 0);
                nowDngMap = Pointer<DngMap>(w.nowDngMap);
                bgModelCount = nowDngMap->bgModelCount;
                if (bgModelCount < 6)
                {
                    nowDngMap->bgModels[bgModelCount] = loadMDSFile2;
                    nowDngMap->bgModelCount++;
                }
            }
            if (dunTeigiDrawFlag().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                n14 = i2 * 36 + 0x1d65c20;
                frameSearch = Pointer<CFrame>(CDungeonMap_GetFrameSearch(w.nowDngMap, n14));
                if (!frameSearch)
                    goto L1;
                values5 = asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                fptosi(values5);
                n15 = 2;
                if (fptosi(values5))
                    n15 = 1;
                frameSearch->attr.drawFlags = n15;
                frameSearch->collisionFlags = n15;
            }
            if (dunTeigiDummyModel().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                packFile22 = GetPackFile2(pack, i2 * 36 + 0x1d65c20, frame + 0x388);
                if (!packFile22)
                    printf(int(0x29c2e0), int(frame + 0x1f0));
                loadMDSFile22 = LoadMDSFile2(packFile22, 0x1f06650, 0, 0, 0);
                CFrame_SetAttr(loadMDSFile22, frame + 0x190, 1, 64);
                SetFrameAttr(loadMDSFile22, 1);
                nowDngMap2 = Pointer<DngMap>(w.nowDngMap);
                dummyModelCount = nowDngMap2->dummyModelCount;
                if (dummyModelCount < 3)
                {
                    nowDngMap2->dummyModels[dummyModelCount] = loadMDSFile22;
                    nowDngMap2->dummyModelCount++;
                }
            }
            if (dunTeigiDranParts().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                n16 = i2 * 36 + 0x1d65c20;
                packFile23 = GetPackFile2(pack, n16, frame + 0x388);
                if (!packFile23)
                    printf(int(0x29c2e0), int(frame + 0x1f0));
                printf(int(0x29c310), n16);
                CDranMapField_LoadModel(w.nowDranMapField, packFile23, 0x1f06650);
            }
            if (dunTeigiDranCols().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                packFile24 = GetPackFile2(pack, i2 * 36 + 0x1d65c20, frame + 0x388);
                if (!packFile24)
                    printf(int(0x29c2e0), int(frame + 0x1f0));
                CDranMapField_LoadCollision(w.nowDranMapField, packFile24, 0x1f06650);
            }
            values6 = asFloat(teigiEntry->values[0]);
            if (*Pointer<uint32_t>(0x2a1fd8) == fptosi(values6))
                Member(TeigiMdsLoadFrame, slot, frame + 0xc0) = 0;
            if (*Pointer<uint32_t>(0x2a1fe0) == fptosi(values6))
            {
                w.teigiPartsCount++;
                if (w.teigiPartsCount >= 72)
                    goto L2;
            }
            if (dunTeigiPtBase().tagId == fptosi(values6))
            {
                if (int(Member(TeigiMdsLoadFrame, slot, frame + 0xc0)) >= 6)
                    goto L3;
                teigiFilePathCount = w.teigiFilePathCount;
                if (teigiFilePathCount >= 72)
                    goto L4;
                strcpy(frame + 0x1f0, 0x1d81e20);
                strcat(frame + 0x1f0, i2 * 36 + 0x1d65c20);
                n17 = -1;
                for (i3 = 0; turn(i3 < w.teigiFilePathCount); i3++)
                {
                    if (!strcmp((i3 << 6) + 0x1d83a20, frame + 0x1f0))
                        n17 = i3;
                }
                if (n17 != -1)
                    files = Element(TeigiLoads, files, uint32_t((n17 << 2) + 0x1d84c20));
                else
                {
                    if (Member(ArgSpills, r5, frame + 0x12c))
                    {
                        printf(2737000, int(frame + 0x1f0));
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        packFile25 = GetPackFile2(pack, frame + 0x1f0, frame + 0x388);
                        if (!packFile25)
                            printf(int(0x29c2e0), int(frame + 0x1f0));
                        files = LoadMDSFile2(packFile25, 0x1f06650, 0, 0, 0);
                    }
                    else
                    {
                        LoadFile(frame + 0x1f0, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        files = LoadMDSFile2(w.readBuffer, 0x1f06650, 0, 0, 0);
                    }
                    CFrame_SetAttr(files, frame + 0x190, 1, 64);
                    SetFrameAttr(files, 1);
                    strcpy((w.teigiFilePathCount << 6) + 0x1d83a20, frame + 0x1f0);
                    Element(TeigiLoads, files, uint32_t((w.teigiFilePathCount << 2) + 0x1d84c20)) = files;
                    w.teigiFilePathCount++;
                }
                fptosi4 = fptosi(asFloat(Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638))));
                values7 = asFloat(Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634)));
                values8 = asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630)));
                values9 = asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c)));
                fptosi5 = fptosi(asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628))));
                teigiPartsCount = w.teigiPartsCount;
                nowDngMap3 = w.nowDngMap;
                if (teigiPartsCount < 72)
                {
                    n18 = teigiPartsCount * 464 + nowDngMap3;
                    dngMap = Pointer<DngMap>((Member(TeigiMdsLoadFrame, slot, frame + 0xc0) << 2) + n18);
                    dngMap->parts[0].subFrames[0] = files;
                    dngMap2 = Pointer<DngMap>((Member(TeigiMdsLoadFrame, slot, frame + 0xc0) << 4) + n18);
                    dngMap2->parts[0].subOffsets[0].x = (10.0f * values9).bits;
                    dngMap2->parts[0].subOffsets[0].y = (10.0f * values8).bits;
                    dngMap2->parts[0].subOffsets[0].z = (10.0f * values7).bits;
                    dngMap2->parts[0].subOffsets[0].w = Float(1.0f).bits;
                    dngMap->parts[0].subTurns[0] = Float(fptosi4).bits;
                    Pointer<CDungeonParts>(n18 + 1168)->half000 = fptosi5;
                }
                Member(TeigiMdsLoadFrame, slot, frame + 0xc0)++;
            }
            if (dunTeigiPtCols().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                teigiColCount = w.teigiColCount;
                if (teigiColCount >= 72)
                    goto L5;
                strcpy(frame + 0x1f0, 0x1d81e20);
                strcat(frame + 0x1f0, i2 * 36 + 0x1d65c20);
                n19 = -1;
                for (i4 = 0; turn(i4 < w.teigiColCount); i4++)
                {
                    if (!strcmp((i4 << 6) + 0x1d84d40, frame + 0x1f0))
                        n19 = i4;
                }
                if (n19 != -1)
                    cols = Pointer<CFrame>(Element(TeigiLoads, cols, uint32_t((n19 << 2) + 0x1d87140)));
                else
                {
                    if (Member(ArgSpills, r5, frame + 0x12c))
                    {
                        printf(int(0x29c3a0), int(frame + 0x1f0));
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        packFile26 = GetPackFile2(pack, frame + 0x1f0, frame + 0x388);
                        if (!packFile26)
                            printf(int(0x29c2e0), int(frame + 0x1f0));
                        cols = Pointer<CFrame>(LoadCollisionFile2(packFile26, 0x1f06650));
                    }
                    else
                    {
                        LoadFile(frame + 0x1f0, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        cols = Pointer<CFrame>(LoadCollisionFile2(w.readBuffer, 0x1f06650));
                    }
                    cols->collisionFlags = 1;
                    if (CFrame_SearchFrame(cols, 0x29c3b8))
                        printf(int(0x29c3d0));
                    strcpy((w.teigiColCount << 6) + 0x1d84d40, frame + 0x1f0);
                    Element(TeigiLoads, cols, uint32_t((w.teigiColCount << 2) + 0x1d87140)) = cols.address;
                    w.teigiColCount++;
                }
                fptosi6 = fptosi(asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628))));
                teigiPartsCount2 = w.teigiPartsCount;
                n20 = teigiPartsCount2 * 464 + w.nowDngMap;
                Member(CDungeonParts, mainFrame, uint32_t(n20 + 1180)) = cols.address;
                Member(CDungeonParts, mainTurns, uint32_t(n20 + 1184)) = fptosi6;
            }
            if (dunTeigiPtCam().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                teigiColCount2 = w.teigiColCount;
                if (teigiColCount2 >= 72)
                    goto L6;
                strcpy(frame + 0x1f0, 0x1d81e20);
                strcat(frame + 0x1f0, i2 * 36 + 0x1d65c20);
                n21 = -1;
                for (i5 = 0; turn(i5 < w.teigiColCount); i5++)
                {
                    if (!strcmp((i5 << 6) + 0x1d84d40, frame + 0x1f0))
                        n21 = i5;
                }
                if (n21 != -1)
                    cols2 = Element(TeigiLoads, cols, uint32_t((n21 << 2) + 0x1d87140));
                else
                {
                    if (Member(ArgSpills, r5, frame + 0x12c))
                    {
                        printf(int(0x29c3f0), int(frame + 0x1f0));
                        game_exit2(-1);
                    }
                    if (pack)
                    {
                        packFile27 = GetPackFile2(pack, frame + 0x1f0, frame + 0x388);
                        if (!packFile27)
                            break;
                        cols2 = LoadCollisionFile2(packFile27, 0x1f06650);
                    }
                    else
                    {
                        LoadFile(frame + 0x1f0, w.readBuffer, 0);
                        wait_now_loading_vsync();
                        cols2 = LoadCollisionFile2(w.readBuffer, 0x1f06650);
                    }
                    *Pointer<uint32_t>(cols2) = 1;
                    strcpy((w.teigiColCount << 6) + 0x1d84d40, frame + 0x1f0);
                    Element(TeigiLoads, cols, uint32_t((w.teigiColCount << 2) + 0x1d87140)) = cols2;
                    w.teigiColCount++;
                }
                fptosi7 = fptosi(asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628))));
                teigiPartsCount3 = w.teigiPartsCount;
                n22 = teigiPartsCount3 * 464 + w.nowDngMap;
                Member(CDungeonParts, extraFrame, uint32_t(n22 + 1172)) = cols2;
                Member(CDungeonParts, half008, uint32_t(n22 + 1176)) = fptosi7;
            }
            if (dunTeigiPtDrawFlag().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                n23 = i2 * 36 + 0x1d65c20;
                frame2 = Pointer<CFrame>(CFrame_SearchFrame(files, n23));
                if (!frame2)
                    goto L7;
                values10 = asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                fptosi(values10);
                n24 = 2;
                if (fptosi(values10))
                    n24 = 1;
                frame2->attr.drawFlags = n24;
                frame2->collisionFlags = n24;
            }
            if (dunTeigiPtGlight().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                *Pointer<Quad>(frame + 0x290) = *Pointer<Quad>(0x27a6a0);
                *Pointer<Quad>(frame + 0x2a0) = *Pointer<Quad>(0x27a6b0);
                teigiFrameAnimCount = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount >= 48)
                    printf(int(0x29c410));
                else
                {
                    strcpy(teigiFrameAnimCount * 144 + 0x1d81f20, i2 * 36 + 0x1d65c20);
                    teigiFrameAnimCount2 = w.teigiFrameAnimCount;
                    n25 = teigiFrameAnimCount2 * 144;
                    Member(ObjAnimeSeq, type, uint32_t(n25 + 0x1d81f30)) = 3;
                    Member(ObjAnimeSeq, mode, uint32_t(n25 + 0x1d81f34)) = 6;
                    sceVu0CopyVector(n25 + 0x1d81f40, frame + 0x290);
                    teigiFrameAnimCount3 = w.teigiFrameAnimCount;
                    sceVu0CopyVector(teigiFrameAnimCount3 * 144 + 0x1d81f50, frame + 0x2a0);
                    teigiFrameAnimCount4 = w.teigiFrameAnimCount;
                    InitObjAnime(files, teigiFrameAnimCount4 * 144 + 0x1d81f20);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtLight().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                teigiPartsCount4 = w.teigiPartsCount;
                values11 = asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c)));
                values12 = asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                values13 = asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624)));
                n26 = teigiPartsCount4 * 464 + w.nowDngMap;
                pointCount = int16_t(Member(CDungeonParts, pointCount, uint32_t(n26 + 1186)));
                if (pointCount < 6)
                {
                    Pointer<FVector>((pointCount << 4) + n26 + 1200)->x = values13.bits;
                    Member(FVector, y, uint32_t((int16_t(Member(CDungeonParts, pointCount, uint32_t(n26 + 1186))) << 4) + n26 + 1204)) = values12.bits;
                    Member(FVector, z, uint32_t((int16_t(Member(CDungeonParts, pointCount, uint32_t(n26 + 1186))) << 4) + n26 + 1208)) = values11.bits;
                    Pointer<CDungeonParts>(int16_t(Member(CDungeonParts, pointCount, uint32_t(n26 + 1186))) + n26)->pointKinds[1168] = 2;
                    Member(CDungeonParts, pointCount, uint32_t(n26 + 1186))++;
                }
            }
            if (dunTeigiPtHealZone().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                Pointer<FVector>(frame + 0x2b0)->x = (10.0f * asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624)))).bits;
                Member(FVector, y, frame + 0x2b4) = (10.0f * asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)))).bits;
                Member(FVector, z, frame + 0x2b8) = (10.0f * asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c)))).bits;
                teigiPartsCount5 = w.teigiPartsCount;
                CDungeonParts_SetHealZone(w.nowDngMap + teigiPartsCount5 * 464 + 1168, frame + 0x2b0, 10.0f * asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630))), 10.0f * asFloat(Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634))));
            }
            if (dunTeigiPtWater().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                f7 = 10.0f * asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624)));
                Pointer<FVector>(frame + 0x2e0)->x = f7.bits;
                Pointer<FVector>(frame + 0x2c0)->x = f7.bits;
                f8 = 10.0f * asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630)));
                Pointer<FVector>(frame + 0x2f0)->x = f8.bits;
                Pointer<FVector>(frame + 0x2d0)->x = f8.bits;
                f9 = 10.0f * asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                Member(FVector, y, frame + 0x2f4) = f9.bits;
                Member(FVector, y, frame + 0x2e4) = f9.bits;
                Member(FVector, y, frame + 0x2d4) = f9.bits;
                Member(FVector, y, frame + 0x2c4) = f9.bits;
                f10 = 10.0f * asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c)));
                Member(FVector, z, frame + 0x2d8) = f10.bits;
                Member(FVector, z, frame + 0x2c8) = f10.bits;
                f11 = 10.0f * asFloat(Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638)));
                Member(FVector, z, frame + 0x2f8) = f11.bits;
                Member(FVector, z, frame + 0x2e8) = f11.bits;
                Member(TeigiMdsLoadFrame, waterRed, frame + 0xd0) = fptoui(asFloat(Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c))));
                Member(TeigiMdsLoadFrame, waterGreen, frame + 0xe0) = fptoui(asFloat(Member(TeigiEntry, values[8], uint32_t(n + 0x1d6b640))));
                Member(TeigiMdsLoadFrame, waterBlue, frame + 0xf0) = fptoui(asFloat(Member(TeigiEntry, values[9], uint32_t(n + 0x1d6b644))));
                teigiPartsCount6 = w.teigiPartsCount;
                nowDngMap4 = w.nowDngMap;
                n27 = teigiPartsCount6 * 464;
                n28 = n27 + nowDngMap4;
                Member(CDungeonParts, waterSet, uint32_t(n28 + 1312)) = 1;
                n29 = n28 + 1168;
                sceVu0CopyVector(n29 + 160, frame + 0x2c0);
                sceVu0CopyVector(n29 + 176, frame + 0x2d0);
                sceVu0CopyVector(n29 + 192, frame + 0x2e0);
                sceVu0CopyVector(n29 + 208, frame + 0x2f0);
                n30 = n27 + nowDngMap4;
                Member(CDungeonParts, waterR, uint32_t(n30 + 1392)) = Member(TeigiMdsLoadFrame, waterRed, frame + 0xd0);
                Member(CDungeonParts, waterG, uint32_t(n30 + 1396)) = Member(TeigiMdsLoadFrame, waterGreen, frame + 0xe0);
                Member(CDungeonParts, waterB, uint32_t(n30 + 1400)) = Member(TeigiMdsLoadFrame, waterBlue, frame + 0xf0);
                Member(CDungeonParts, wordEC, uint32_t(n30 + 1404)) = 0;
            }
            if (dunTeigiPtMarker().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                strcpy(frame + 0x300, i2 * 36 + 0x1d65c20);
                values14 = asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                Member(TeigiMdsLoadFrame, event1Word20, frame + 0x10c) = fptosi(asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c))));
                Member(TeigiMdsLoadFrame, event1Word28, frame + 0x110) = fptosi(asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630))));
                Member(TeigiMdsLoadFrame, event1Word24, frame + 0x114) = fptosi(asFloat(Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634))));
                Member(TeigiMdsLoadFrame, event1Active, frame + 0x118) = fptosi(asFloat(Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638))));
                fptosi8 = fptosi(asFloat(Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c))));
                slot = Pointer<CDungeonEvent>(CDungeonEventMan_SearchSlot(w.dunEventMan));
                if (slot)
                {
                    teigiPartsCount7 = w.teigiPartsCount;
                    if (cols)
                    {
                        slot->frame = cols.address;
                        slot->markerFrame = CFrame_SearchFrame(slot->frame, frame + 0x300);
                        if (!slot->markerFrame)
                        {
                            printf(int(0x29c430), int(frame + 0x300));
                            goto L8;
                        }
                    }
                    slot->partsId = teigiPartsCount7;
                    strcpy(slot.address, frame + 0x300);
                    slot->radius = values14.bits;
                    slot->word20 = Member(TeigiMdsLoadFrame, event1Word20, frame + 0x10c);
                    slot->word28 = Member(TeigiMdsLoadFrame, event1Word28, frame + 0x110);
                    slot->word24 = Member(TeigiMdsLoadFrame, event1Word24, frame + 0x114);
                    slot->hitKind = -1;
                    slot->element = -1;
                    slot->active = Member(TeigiMdsLoadFrame, event1Active, frame + 0x118);
                    slot->word38 = fptosi8;
                    slot->used = 1;
                }
            }
        L8:
            if (dunTeigiPtHitMarker().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                strcpy(frame + 0x320, i2 * 36 + 0x1d65c20);
                values15 = asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                Member(TeigiMdsLoadFrame, event2Word20, frame + 0x11c) = fptosi(asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c))));
                Member(TeigiMdsLoadFrame, event2HitKind, frame + 0x120) = fptosi(asFloat(Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630))));
                fptosi9 = fptosi(asFloat(Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634))));
                if (fptosi9 == -2)
                    fptosi9 = w.dunRubyElement;
                Member(TeigiMdsLoadFrame, event2Active, frame + 0x124) = fptosi(asFloat(Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638))));
                Member(TeigiMdsLoadFrame, event2Word38, frame + 0x128) = fptosi(asFloat(Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c))));
                slot2 = Pointer<CDungeonEvent>(CDungeonEventMan_SearchSlot(w.dunEventMan));
                if (slot2)
                {
                    teigiPartsCount8 = w.teigiPartsCount;
                    if (cols)
                    {
                        slot2->frame = cols.address;
                        slot2->markerFrame = CFrame_SearchFrame(slot2->frame, frame + 0x320);
                        if (!slot2->markerFrame)
                        {
                            printf(int(0x29c430), int(frame + 0x320));
                            goto L9;
                        }
                    }
                    slot2->partsId = teigiPartsCount8;
                    strcpy(slot2.address, frame + 0x320);
                    slot2->radius = values15.bits;
                    slot2->word20 = Member(TeigiMdsLoadFrame, event2Word20, frame + 0x11c);
                    slot2->word28 = 0;
                    slot2->word24 = 0;
                    slot2->hitKind = Member(TeigiMdsLoadFrame, event2HitKind, frame + 0x120);
                    slot2->element = fptosi9;
                    slot2->active = Member(TeigiMdsLoadFrame, event2Active, frame + 0x124);
                    slot2->word38 = Member(TeigiMdsLoadFrame, event2Word38, frame + 0x128);
                    slot2->used = 1;
                }
            }
        L9:
            if (dunTeigiPtRot().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                teigiFrameAnimCount5 = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount5 >= 48)
                    printf(int(0x29c410));
                else
                {
                    OBJ_ANIME_SEQ_Initialize(teigiFrameAnimCount5 * 144 + 0x1d81f20);
                    teigiFrameAnimCount6 = w.teigiFrameAnimCount;
                    n31 = teigiFrameAnimCount6 * 144;
                    Member(ObjAnimeSeq, type, uint32_t(n31 + 0x1d81f30)) = 0;
                    Member(ObjAnimeSeq, mode, uint32_t(n31 + 0x1d81f34)) = 0;
                    Member(ObjAnimeSeq, start[0], uint32_t(n31 + 0x1d81f40)) = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                    Member(ObjAnimeSeq, start[1], uint32_t(n31 + 0x1d81f44)) = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
                    Member(ObjAnimeSeq, start[2], uint32_t(n31 + 0x1d81f48)) = Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630));
                    Member(ObjAnimeSeq, speed[0], uint32_t(n31 + 0x1d81f60)) = Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634));
                    Member(ObjAnimeSeq, speed[1], uint32_t(n31 + 0x1d81f64)) = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
                    Member(ObjAnimeSeq, speed[2], uint32_t(n31 + 0x1d81f68)) = Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c));
                    strcpy(n31 + 0x1d81f20, i2 * 36 + 0x1d65c20);
                    teigiFrameAnimCount7 = w.teigiFrameAnimCount;
                    InitObjAnime(files, teigiFrameAnimCount7 * 144 + 0x1d81f20);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtScale().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                teigiFrameAnimCount8 = w.teigiFrameAnimCount;
                if (teigiFrameAnimCount8 >= 48)
                    printf(int(0x29c410));
                else
                {
                    OBJ_ANIME_SEQ_Initialize(teigiFrameAnimCount8 * 144 + 0x1d81f20);
                    teigiFrameAnimCount9 = w.teigiFrameAnimCount;
                    n32 = teigiFrameAnimCount9 * 144;
                    Member(ObjAnimeSeq, type, uint32_t(n32 + 0x1d81f30)) = 2;
                    Member(ObjAnimeSeq, mode, uint32_t(n32 + 0x1d81f34)) = 2;
                    Member(ObjAnimeSeq, start[0], uint32_t(n32 + 0x1d81f40)) = Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628));
                    Member(ObjAnimeSeq, start[1], uint32_t(n32 + 0x1d81f44)) = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
                    Member(ObjAnimeSeq, start[2], uint32_t(n32 + 0x1d81f48)) = Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630));
                    Member(ObjAnimeSeq, end[0], uint32_t(n32 + 0x1d81f50)) = Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634));
                    Member(ObjAnimeSeq, end[1], uint32_t(n32 + 0x1d81f54)) = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
                    Member(ObjAnimeSeq, end[2], uint32_t(n32 + 0x1d81f58)) = Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c));
                    Member(ObjAnimeSeq, speed[0], uint32_t(n32 + 0x1d81f60)) = Member(TeigiEntry, values[8], uint32_t(n + 0x1d6b640));
                    Member(ObjAnimeSeq, speed[1], uint32_t(n32 + 0x1d81f64)) = Member(TeigiEntry, values[9], uint32_t(n + 0x1d6b644));
                    Member(ObjAnimeSeq, speed[2], uint32_t(n32 + 0x1d81f68)) = Member(TeigiEntry, values[10], uint32_t(n + 0x1d6b648));
                    strcpy(n32 + 0x1d81f20, i2 * 36 + 0x1d65c20);
                    teigiFrameAnimCount10 = w.teigiFrameAnimCount;
                    InitObjAnime(files, teigiFrameAnimCount10 * 144 + 0x1d81f20);
                    w.teigiFrameAnimCount++;
                }
            }
            if (dunTeigiPtNpc().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                strcpy(frame + 0x340, i2 * 36 + 0x1d65c20);
                fptosi10 = fptosi(asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628))));
                Pointer<FVector>(frame + 0x360)->x = Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c));
                Member(FVector, y, frame + 0x364) = Member(TeigiEntry, values[4], uint32_t(n + 0x1d6b630));
                Member(FVector, z, frame + 0x368) = Member(TeigiEntry, values[5], uint32_t(n + 0x1d6b634));
                Member(FVector, w, frame + 0x36c) = Float(1.0f).bits;
                Pointer<FVector>(frame + 0x370)->x = Member(TeigiEntry, values[6], uint32_t(n + 0x1d6b638));
                Member(FVector, y, frame + 0x374) = Member(TeigiEntry, values[7], uint32_t(n + 0x1d6b63c));
                Member(FVector, z, frame + 0x378) = Member(TeigiEntry, values[8], uint32_t(n + 0x1d6b640));
                for (i6 = 0; turn(i6 < 3); i6++)
                {
                    n33 = (i6 << 2) + (frame + 0) + 880;
                    f12 = asFloat(*Pointer<uint32_t>(0x2a1990)) * asFloat(*Pointer<uint32_t>(n33));
                    *Pointer<uint32_t>(n33) = f12.bits;
                    if (f12 > asFloat(*Pointer<uint32_t>(0x2a1918)))
                        *Pointer<uint32_t>(n33) = (asFloat(*Pointer<uint32_t>(n33)) - asFloat(*Pointer<uint32_t>(0x2a193c))).bits;
                    f13 = asFloat(*Pointer<uint32_t>(n33));
                    if (f13 < asFloat(*Pointer<uint32_t>(0x2a1994)))
                        *Pointer<uint32_t>(n33) = (f13 + asFloat(*Pointer<uint32_t>(0x2a1998))).bits;
                }
                fptosi11 = fptosi(asFloat(Member(TeigiEntry, values[9], uint32_t(n + 0x1d6b644))));
                fptosi12 = fptosi(asFloat(Member(TeigiEntry, values[10], uint32_t(n + 0x1d6b648))));
                packFile28 = GetPackFile2(pack, frame + 0x340, frame + 0x38c);
                Pointer<StackArgs>(frame + 0)->arg9 = 0x1f06650;
                CDungeonMap_SetNPC(w.nowDngMap, fptosi10, packFile28, w.teigiPartsCount, frame + 0x360, frame + 0x370, fptosi11, fptosi12, int(*Pointer<uint64_t>(frame + 0)));
            }
            if (dunTeigiPtFire().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                teigiPartsCount9 = w.teigiPartsCount;
                values16 = asFloat(Member(TeigiEntry, values[3], uint32_t(n + 0x1d6b62c)));
                values17 = asFloat(Member(TeigiEntry, values[2], uint32_t(n + 0x1d6b628)));
                values18 = asFloat(Member(TeigiEntry, values[1], uint32_t(n + 0x1d6b624)));
                n34 = teigiPartsCount9 * 464 + w.nowDngMap;
                pointCount2 = int16_t(Member(CDungeonParts, pointCount, uint32_t(n34 + 1186)));
                if (pointCount2 < 6)
                {
                    Pointer<FVector>((pointCount2 << 4) + n34 + 1200)->x = values18.bits;
                    Member(FVector, y, uint32_t((int16_t(Member(CDungeonParts, pointCount, uint32_t(n34 + 1186))) << 4) + n34 + 1204)) = values17.bits;
                    Member(FVector, z, uint32_t((int16_t(Member(CDungeonParts, pointCount, uint32_t(n34 + 1186))) << 4) + n34 + 1208)) = values16.bits;
                    Pointer<CDungeonParts>(int16_t(Member(CDungeonParts, pointCount, uint32_t(n34 + 1186))) + n34)->pointKinds[1168] = 3;
                    Member(CDungeonParts, pointCount, uint32_t(n34 + 1186))++;
                }
            }
            i2++;
        }
        printf(int(0x29c2e0), int(frame + 0x1f0));
        do
        {
        } while (turn(true));
    L7:
        printf(int(0x29c2f0), n23);
        do
        {
        } while (turn(true));
    L6:
        printf(int(0x29c380), teigiColCount2);
        do
        {
        } while (turn(true));
    L5:
        printf(int(0x29c380), teigiColCount);
        do
        {
        } while (turn(true));
    L4:
        printf(int(0x29c350), teigiFilePathCount);
        do
        {
        } while (turn(true));
    L3:
        printf(int(0x29c330), int(w.teigiPartsCount));
        do
        {
        } while (turn(true));
    L2:
        printf(int(0x29c320));
        do
        {
        } while (turn(true));
    L1:
        printf(int(0x29c2f0), n14);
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
        int skipSpace2, i, teigiEntry, n, argKinds, i2, i3, n2, skipSpace3, i4;
        int n3, teigiEntry2, teigiEntry3, n4, n5, teigiEntry4, i5, n6, n7, n8;
        int teigiEntry5, teigiEntry6, n9, n10, teigiEntry7, i6, n11, n12;
        Float dptofp2, dptofp3;
        skipSpace2 = a1;
        if (!a2->argCount)
            return a1;
        i = 0;
        for (;;)
        {
            if (i >= int(a2->argCount))
                return skipSpace2;
            loopTurned();
            teigiEntry = w.teigiEntry;
            Pointer<TeigiEntry>(teigiEntry * 144 + 0x1d6b620)->values[0] = Float(int(a2->tagId)).bits;
            n = i << 2;
            argKinds = Pointer<TeigiTag>(n + a2.address)->argKinds[0];
            if (argKinds != 2)
            {
                if (argKinds != 1)
                {
                    if (!argKinds)
                    {
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) != 34)
                            return -1;
                        i2 = skipSpace2 + 1;
                        i3 = 0;
                        for (;;)
                        {
                            if (i3 >= 32)
                                goto L1;
                            loopTurned();
                            n2 = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n2 == 34)
                                break;
                            *Pointer<uint8_t>(i3 + (teigiEntry * 36 + 0x1d65c20)) = n2;
                            i2++;
                            i3++;
                        }
                        *Pointer<uint8_t>(i3 + (teigiEntry * 36 + 0x1d65c20)) = 0;
                        i2++;
                    L1:
                        if (i3 == 32)
                            return -1;
                        skipSpace2 = skipSpace(a0, i2);
                    }
                }
                else
                {
                    if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) != 44)
                        return -1;
                    skipSpace3 = skipSpace(a0, skipSpace2 + 1);
                    i4 = skipSpace3;
                    n3 = a0 + skipSpace3;
                    if (!memcmp(n3, 0x29c1f0, 2))
                    {
                        teigiEntry2 = w.teigiEntry;
                        Element(TeigiEntry, values, uint32_t(n + (teigiEntry2 * 144 + 0x1d6b624))) = Float(1.0f).bits;
                        if (i >= 32)
                            printf(int(0x29c200));
                        i4 += 2;
                    }
                    else if (!memcmp(n3, 0x29c218, 3))
                    {
                        teigiEntry3 = w.teigiEntry;
                        Element(TeigiEntry, values, uint32_t(n + (teigiEntry3 * 144 + 0x1d6b624))) = 0;
                        if (i >= 32)
                            printf(int(0x29c200));
                        i4 += 3;
                    }
                    else
                    {
                        n4 = 0;
                        n5 = int8_t(*Pointer<uint8_t>(n3));
                        if (n5 == 45)
                            n4 = 1;
                        if (n5 >= 48 && n5 < 58)
                            n4 = 1;
                        if (!n4)
                            return -1;
                        dptofp2 = dptofp(atof(n3));
                        teigiEntry4 = w.teigiEntry;
                        Element(TeigiEntry, values, uint32_t(n + (teigiEntry4 * 144 + 0x1d6b624))) = dptofp2.bits;
                        if (i >= 32)
                            printf(int(0x29c200));
                        for (i5 = 0; turn(i5 < 32); i5++)
                        {
                            n6 = 0;
                            if (int8_t(*Pointer<uint8_t>(a0 + i4)) == 45)
                            {
                                i4++;
                                n6 = 1;
                            }
                            n7 = int8_t(*Pointer<uint8_t>(a0 + i4));
                            if (n7 >= 48 && n7 < 58)
                            {
                                i4++;
                                n6 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a0 + i4)) == 46)
                            {
                                i4++;
                                n6 = 1;
                            }
                            if (!n6)
                                break;
                        }
                        if (i5 == 32)
                            return -1;
                    }
                    skipSpace2 = skipSpace(a0, i4);
                }
            }
            else
            {
                n8 = a0 + skipSpace2;
                if (!memcmp(n8, 0x29c1f0, 2))
                {
                    teigiEntry5 = w.teigiEntry;
                    Element(TeigiEntry, values, uint32_t(n + (teigiEntry5 * 144 + 0x1d6b624))) = Float(1.0f).bits;
                    if (i >= 32)
                        printf(int(0x29c200));
                    skipSpace2 += 2;
                }
                else if (!memcmp(n8, 0x29c218, 3))
                {
                    teigiEntry6 = w.teigiEntry;
                    Element(TeigiEntry, values, uint32_t(n + (teigiEntry6 * 144 + 0x1d6b624))) = 0;
                    if (i >= 32)
                        printf(int(0x29c200));
                    skipSpace2 += 3;
                }
                else
                {
                    n9 = 0;
                    n10 = int8_t(*Pointer<uint8_t>(n8));
                    if (n10 == 45)
                        n9 = 1;
                    if (n10 >= 48 && n10 < 58)
                        n9 = 1;
                    if (!n9)
                        return -1;
                    dptofp3 = dptofp(atof(n8));
                    teigiEntry7 = w.teigiEntry;
                    Element(TeigiEntry, values, uint32_t(n + (teigiEntry7 * 144 + 0x1d6b624))) = dptofp3.bits;
                    if (i >= 32)
                        printf(int(0x29c200));
                    for (i6 = 0; turn(i6 < 32); i6++)
                    {
                        n11 = 0;
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) == 45)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        n12 = int8_t(*Pointer<uint8_t>(a0 + skipSpace2));
                        if (n12 >= 48 && n12 < 58)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) == 46)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        if (!n11)
                            break;
                    }
                    if (i6 == 32)
                        return -1;
                }
                skipSpace2 = skipSpace(a0, skipSpace2);
            }
            i++;
        }
    }

    // void TEIGIImgLoad(unsigned *pack, CDataAlloc2<1> *): the floor definitions' images loaded from the pack.
    DC_FUNCTION(0x1ce450, "TEIGIImgLoad__FPUiP14CDataAlloc2<1>", void, TEIGIImgLoad, (int pack, Pointer<CDataAlloc2> a1))
    {
        Frame<0x220> frame;
        int i = 0;
        strcpy(0x1d81e20, 0x29c288);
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
        Float f = asFloat(*Pointer<uint32_t>(i2 + 8));
        *Pointer<uint64_t>(i3) = *Pointer<uint64_t>(i2);
        *Pointer<uint32_t>(i3 + 8) = f.bits;
        int i5 = 0x27a650;
        int i6 = frame + 0x1d0;
        int i7 = 2;
        do
        {
            Quad quad2 = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad2;
            i6 += 16;
        } while (turn(i7 > 0));
        *Pointer<uint32_t>(i6) = *Pointer<uint32_t>(i5);
        int n = frame + 0x200;
        uint64_t dword10 = minimapTexInit().dword10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27a680);
        *Pointer<uint64_t>(n + 16) = dword10;
        for (int i8 = 0; turn(i8 < 4); i8++)
            CTextureManager_DeleteTextureBlock(0x1c75870, i8 + 64);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_CleanUpBuffer(0x1c75870);
        int i9 = 0;
        for (;;)
        {
            if (i9 >= world().teigiEntry)
                return;
            loopTurned();
            int n2 = i9 * 144;
            Pointer<TeigiEntry> teigiEntry(n2 + 0x1d6b620);
            if (dunTeigiSetPath().tagId == fptosi(asFloat(teigiEntry->values[0])))
                strcpy(0x1d81e20, i9 * 36 + 0x1d65c20);
            if (dunTeigiGrdImg().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                strcpy(frame + 0x90, 0x1d81e20);
                int n3 = i9 * 36 + 0x1d65c20;
                strcat(frame + 0x90, n3);
                strcpy(n3, frame + 0x90);
                int n4 = a1->base + (a1->used << 4);
                int packFile2 = GetPackFile2(pack, n3, frame + 0x21c);
                CDataAlloc2_1_Alloc(a1, (((int(Member(TEIGIImgLoadFrame, packSize, frame + 0x21c)) >> 6) + 1) << 6) >> 4);
                memcpy(n4, packFile2, Member(TEIGIImgLoadFrame, packSize, frame + 0x21c));
                int n5 = i * 12;
                Pointer<TEIGIImgLoadFrame> tEIGIImgLoadFrame(n5 + (frame + 0));
                tEIGIImgLoadFrame->textures[0].name = n4;
                tEIGIImgLoadFrame->textures[0].slot = 3;
                Pointer<TEIGIImgLoadFrame>(n5 + (frame + 0))->textures[0].value = fptosi(asFloat(Member(TeigiEntry, values[2], uint32_t(n2 + 0x1d6b628))));
                i++;
                Pointer<TEIGIImgLoadFrame>(frame + 0)->textures[i].name = 0;
                CTextureManager_DeleteTextureBlock(0x1c75870, 3);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_CleanUpBuffer(0x1c75870);
                CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x190);
                CTextureAnime_Initialize(0x1f00150, 0x1f00340, 96);
                int packFile22 = GetPackFile2(pack, 0x29c2a8, frame + 0x21c);
                if (packFile22)
                {
                    for (int i10 = 0; turn(i10 < 96); i10++)
                        CTexAnimeData_Initialize(i10 * 88 + 0x1f00340);
                    CTextureAnime_LoadCFGFile(0x1f00150, packFile22, Member(TEIGIImgLoadFrame, packSize, frame + 0x21c));
                }
            }
            if (dunTeigiFireImg().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                strcpy(frame + 0x90, 0x1d81e20);
                int n6 = i9 * 36 + 0x1d65c20;
                strcat(frame + 0x90, n6);
                printf(int(0x29c2b8), n6);
                int packFile23 = GetPackFile2(pack, 0x29c2c0, frame + 0x21c);
                int n7 = frame + 0x1dc;
                Member(TEIGIImgLoadFrame, textures2[1].name, uint32_t(n7)) = packFile23;
                if (!Member(TEIGIImgLoadFrame, textures2[1].name, uint32_t(n7)))
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(0x1c75870, 14);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_CleanUpBuffer(0x1c75870);
                CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x1d0);
            }
            if (dunTeigiMinimapImg().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                strcpy(frame + 0x90, 0x1d81e20);
                strcat(frame + 0x90, i9 * 36 + 0x1d65c20);
                Pointer<TextureFileEntry>(frame + 0x200)->name = GetPackFile2(pack, frame + 0x90, frame + 0x21c);
                if (!Pointer<TextureFileEntry>(frame + 0x200)->name)
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(0x1c75870, 31);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_CleanUpBuffer(0x1c75870);
                CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x200);
            }
            i9++;
        }
    }

    // CDranMapField::AddCollision(CCPoly *, int, CBoxVu0): it calls CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1cd510, "AddCollision__13CDranMapFieldFP6CCPolyi7CBoxVu0", int, CDranMapField_AddCollision, (Pointer<DranMapField> self, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        int i = a2;
        int n = frame + 0x50;
        Quad quad = *Pointer<Quad>(a3 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a3);
        *Pointer<Quad>(n + 16) = quad;
        if (!self->colCount)
            return i;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(self->colCount))
                return i;
            loopTurned();
            Pointer<DranMapField> dranMapField2((i2 << 2) + self.address);
            int colFrames = dranMapField2->colFrames[0];
            if (colFrames && int(dranMapField2->pieceStates[0]) >= 2)
                i += CFrame_PickUpNearPoly(colFrames, a1 + i * 80, frame + 0x50);
            i2++;
        }
    }

    // CDranMapField::Draw(): a leaf (no calls).
    DC_FUNCTION(0x1cd720, "Draw__13CDranMapFieldFv", void, CDranMapField_Draw, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->modelCount))
                return;
            loopTurned();
            Pointer<CCharacter> character(i * 4528 + self.address);
            if (character->rootFrame && self->pieceStates[i])
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->draw, int(character.address));
            i++;
        }
    }

    // CDranMapField::Step(): it calls SndSePlay, CCharacter::GetNowTime.
    DC_FUNCTION(0x1cd7d0, "Step__13CDranMapFieldFv", void, CDranMapField_Step, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->modelCount))
                return;
            loopTurned();
            int n = i * 4528;
            if (Pointer<CCharacter>(n + self.address)->rootFrame)
            {
                int n2 = (i << 2) + self.address + 54384;
                int pieceStates = Element(DranMapField, pieceStates, uint32_t(n2));
                if (pieceStates > 0)
                {
                    if (pieceStates == 2)
                    {
                        SndSePlay(1737, -1, 0);
                        Element(DranMapField, pieceStates, uint32_t(n2))--;
                    }
                    if (Element(DranMapField, pieceStates, uint32_t(n2)) == 1)
                    {
                        Pointer<CCharacter> character(self.address + n);
                        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->step, int(character.address));
                        if (CCharacter_GetNowTime(character) >= 59.0f)
                            Element(DranMapField, pieceStates, uint32_t(n2))--;
                    }
                }
            }
            i++;
        }
    }

    // skipSpace(char *, int): it calls memcmp.
    DC_FUNCTION(0x1cd910, "skipSpace__FPci", int, skipSpace, (int a0, int a1))
    {
        int i = a1;
        for (;;)
        {
            int n = *Pointer<uint32_t>(0x2a2c00);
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
            printf(int(0x29bfd0), a1, a2);
            return;
        }
        Pointer<CCharacter> character(self.address + modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->initialize, int(character.address), a1, a2);
        Pointer<CCharacter> character2(self.address + self->modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character2->vtable)->loadPackData, int(character2.address), a1, int(0x29bdf8), a2, a2);
        Pointer<CCharacter> character3(self.address + self->modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character3->vtable)->setPositionXyz, int(character3.address), Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CCharacter> character4(self.address + self->modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character4->vtable)->setRotationXyz, int(character4.address), Float(0.0f), Float(0.0f), Float(0.0f));
        self->modelCount++;
    }

    // CDranMapField::LoadCollision(unsigned int *, CDataAlloc2<1> *): it calls LoadCollisionFile, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1cd610, "LoadCollision__13CDranMapFieldFPUiP14CDataAlloc2<1>", void, CDranMapField_LoadCollision, (Pointer<DranMapField> self, int a1, int a2))
    {
        if (int(self->colCount) >= 12)
        {
            printf(int(0x29bfd0), a1, a2);
            return;
        }
        int loadCollisionFile2 = LoadCollisionFile2(a1, a2);
        self->colFrames[int(self->colCount)] = loadCollisionFile2;
        CFrame_SetPosition2(self->colFrames[int(self->colCount)], 0.0f, 0.0f, 0.0f);
        CFrame_SetRotation(self->colFrames[int(self->colCount)], 0.0f, 0.0f, 0.0f);
        self->colCount++;
    }
}
