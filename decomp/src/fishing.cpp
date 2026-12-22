// Fishing: FishingInit clears the fishing state (the rod's character made afresh), FishingLoadFish makes a pond's
// fish (their kinds drawn by the pond and the time of day), the bait (FishingLoadEsa, FishingDeleteEsa,
// FishingGetEsaItemNo, one of 13 items with its depth at 0x26AE90) given back on FishingExit, the six fish (0x2410
// bytes each, made by FishingLoadFish) stepped toward the bait and drawn (FishingStepFish, FishingDrawFish),
// FishingBattleFish picks the hooked one (state 8) and sets it fighting, FishingBattleToAngleFish hands it back to
// angling, FishingAngleFish angles one, FishingGetAngleFishSize and FishingDeleteAngleFish measure and drop it. The
// bait, the angled and the battle fish, the fish's texture group, the fish and their count left guest RAM for the
// native world (world.h: fishingBait, fishingAngleFish, fishingBattleFish, fishingTextureGroup, fishingFish,
// fishingFishCount); the rest of the state stays (other routines read it). FishingInitFish places the fish in the
// pond, FishingInitFishStatus clears their status, FishingFishStatus and FishingFishKind read it.
// GS use, reported plainly: FishingDrawFish has ReloadTexture send the fish's texture group through GetVif1Packet's
// packet; the port runs ReloadTexture natively (runtime/dc_native.cpp), keeping a record of what each GS memory place
// holds.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void FishingInit(): the state's words 0 (the bait -1, three -99), 0x12A230 on 0x1D54A10, the rod's
    // CCharacter at 0x1D54C80 initialized.
    DC_FUNCTION(0x1a9070, "FishingInit__Fv", void, FishingInit, ())
    {
        World &w = world();
        w.fishWaterLevel = 0.0f;
        w.fishWaterLevel2 = 0;
        w.fishHookFrame = 0;
        w.fishRodFrame = nullptr;
        w.fishEsaHook = nullptr;
        w.fishingBait = -1;
        CFrameVu1_Initialize(UkiFrameTop);
        CCharacter_Initialize(Rod);
        w.fishEsaArg = -99;
        w.fishingTextureGroup = -99;
        w.fishData = -99;
        w.fishingFish = nullptr;
        w.fishingFishCount = 0;
        w.fishingAngleFish = nullptr;
        w.fishingBattleFish = 0;
        w.fishPolys = 0;
        w.fishPolyCount = 0;
    }

    // void FishingBattleFish(int fish): none, or fish 0..5 when its state (+ 0x50) is 8: CFish::SetBattleMode.
    DC_FUNCTION(0x1a9650, "FishingBattleFish__Fi", void, FishingBattleFish, (int fish))
    {
        World &w = world();
        w.fishingBattleFish = 0;
        if (fish < 0)
            return;
        if (fish >= 6)
            return;
        Pointer<CFish> fishingFish = w.fishingFish;
        if (fishingFish[fish].state != 8)
            return;
        w.fishingBattleFish = int((fishingFish + fish).address);
        CFish_SetBattleMode(fishingFish + fish);
    }

    // void FishingBattleToAngleFish(uint *info, CDataAlloc2<1> *alloc): the battle fish (kept as the angled fish) back
    // to angling: with info, its model's virtual + 0xBC (from its + 0x12F0) reads it ("info..." 0x29B4B0, the count
    // gp - 0x6CA0's + 1); CFish::SetAngleMode; its + 0x5C 1.
    DC_FUNCTION(0x1a9710, "FishingBattleToAngleFish__FPUiP14CDataAlloc2<1>", void, FishingBattleToAngleFish, (Pointer<int> info, int alloc))
    {
        World &w = world();
        w.fishingAngleFish = Pointer<CFish>(w.fishingBattleFish);
        w.fishingBattleFish = 0;
        Pointer<CFish> fishingAngleFish = w.fishingAngleFish;
        if (!fishingAngleFish)
            return;
        if (info)
            fishingAngleFish->secondModelVtable->loadPackData2(AddressOf(fishingAngleFish, gapD0C[1348]), info, 0x29b4b0 /* "info.cfg" */, alloc, w.fishingTextureGroup + 1, alloc, 0);
        CFish_SetAngleMode(w.fishingAngleFish);
        w.fishingAngleFish->useSecondModel = 1;
    }

    // CFish *FishingGetBattleFish(): the battle fish.
    DC_FUNCTION(0x1a97a0, "FishingGetBattleFish__Fv", Pointer<CFish>, FishingGetBattleFish, ())
    {
        World &w = world();
        return Pointer<CFish>(w.fishingBattleFish);
    }

    // void FishingLoadEsa(int item, CFrame *hook, int arg): the bait held given back (EdGetItem(item, 1, -1)); the
    // hook's frame (fishEsaHook) and the argument (fishEsaArg) kept; the bait the item's place among the 13 (0 when
    // it is none of them).
    DC_FUNCTION(0x1a8f50, "FishingLoadEsa__FiP9CFrameVu1i", void, FishingLoadEsa, (int item, Pointer<CFrameVu1> hook, int arg))
    {
        World &w = world();
        int fishingBait = w.fishingBait;
        if (fishingBait >= 0)
            EdGetItem(esa_info[fishingBait * 2], 1, -1);
        w.fishEsaHook = hook;
        w.fishEsaArg = arg;
        w.fishingBait = 0;
        for (int fishingBait2 = 0; turn(fishingBait2 < 13); fishingBait2++)
        {
            if (item == esa_info[fishingBait2 * 2])
            {
                w.fishingBait = fishingBait2;
                return;
            }
        }
    }

    // void FishingDeleteEsa(): no hook frame, no bait.
    DC_FUNCTION(0x1a9010, "FishingDeleteEsa__Fv", void, FishingDeleteEsa, ())
    {
        World &w = world();
        w.fishEsaHook = nullptr;
        w.fishingBait = -1;
    }

    // int FishingGetEsaItemNo(): the bait's item, -1 without one.
    DC_FUNCTION(0x1a9030, "FishingGetEsaItemNo__Fv", int, FishingGetEsaItemNo, ())
    {
        int fishingBait = world().fishingBait;
        if (fishingBait < 0)
            return -1;
        return esa_info[fishingBait * 2];
    }

    // void FishingExit(): the bait given back (EdGetItem(item, 1, -1)), the six fish initialized, FishingInit.
    DC_FUNCTION(0x1a90f0, "FishingExit__Fv", void, FishingExit, ())
    {
        World &w = world();
        int fishingBait = w.fishingBait;
        if (fishingBait >= 0)
            EdGetItem(esa_info[fishingBait * 2], 1, -1);
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                FishingInit();
                return;
            }
            loopTurned();
            uint32_t n = i;
            CFish_Initialize(w.fishingFish + int(n));
            i++;
        }
    }

    // void FishingAngleFish(int fish): none angled, or fish 0..5 when hooked (state 8): CFish::SetAngleMode, its
    // + 0x5C 1.
    DC_FUNCTION(0x1a97b0, "FishingAngleFish__Fi", void, FishingAngleFish, (int fish))
    {
        World &w = world();
        w.fishingAngleFish = nullptr;
        if (fish < 0)
            return;
        if (fish >= 6)
            return;
        Pointer<CFish> fishingFish = w.fishingFish;
        if (fishingFish[fish].state != 8)
            return;
        w.fishingAngleFish = fishingFish + fish;
        CFish_SetAngleMode(fishingFish + fish);
        w.fishingFish[fish].useSecondModel = 1;
    }

    // int FishingGetAngleFishSize(int *size, int *fp): without an angled fish -1; else its size x 10 (fptosi of its
    // + 0x60), its FP and its kind (its first word).
    DC_FUNCTION(0x1a9830, "FishingGetAngleFishSize__FPiPi", int, FishingGetAngleFishSize, (Pointer<int> size, Pointer<int> fp))
    {
        World &w = world();
        Pointer<CFish> fishingAngleFish = w.fishingAngleFish;
        if (!fishingAngleFish)
            return -1;
        *size = fptosi(10.0f * fishingAngleFish->size);
        *fp = CFish_GetFP(w.fishingAngleFish);
        return w.fishingAngleFish->kind;
    }

    // void FishingDeleteAngleFish(): the angled fish's kind -1.
    DC_FUNCTION(0x1a9920, "FishingDeleteAngleFish__Fv", void, FishingDeleteAngleFish, ())
    {
        uint32_t fishingAngleFish = world().fishingAngleFish.address;
        if (!fishingAngleFish)
            return;
        *Pointer<uint32_t>(fishingAngleFish) = -1;
    }

    // void FishingStepFish(): the hook's place (3 lower); with fish, the angled one stepped, or each of the six told
    // where the food is (with the bait and its depth when there is one on a hook frame, else none at depth 0) and
    // stepped.
    DC_FUNCTION(0x1a9940, "FishingStepFish__Fv", void, FishingStepFish, ())
    {
        Frame<0x30> frame;
        Pointer<FVector> hookPos(frame + 0x20);
        World &w = world();
        GetHookPos(hookPos);
        hookPos->y -= 3.0f;
        if (!w.fishingFish)
            return;
        Pointer<CFish> fishingAngleFish = w.fishingAngleFish;
        if (fishingAngleFish)
        {
            CFish_Step(fishingAngleFish);
            return;
        }
        Float foodRange;
        Pointer<CFish> fish;
        for (int i = 0; turn(i < 6); i++)
        {
            int fishingBait = w.fishingBait;
            bool fishEsaHook = bool(fishingBait < 0 || !w.fishEsaHook);
            if (fishEsaHook)
            {
                foodRange = 0.0f;
                uint32_t n = i;
                fish = w.fishingFish + int(n);
                fishingBait = -1;
            }
            else
            {
                foodRange = asFloat(esa_info[fishingBait * 2 + 1]);
                uint32_t n = i;
                fish = w.fishingFish + int(n);
            }
            CFish_SetFoodPos(fish, fishingBait, hookPos, foodRange);
            uint32_t n = i;
            CFish_Step(w.fishingFish + int(n));
        }
    }

    // void FishingDrawFish(): with fish, the fish's textures sent again (group gp - 0x6CA0, + 1 for the angled one):
    // the angled fish drawn alone, on the hook frame (fishHookFrame) at 0x26AF60's place and 0x26AF70's turn; else the
    // six, when fishDrawAll is set.
    DC_FUNCTION(0x1a9a80, "FishingDrawFish__Fv", void, FishingDrawFish, ())
    {
        Frame<0x40> frame;
        Pointer<FVector> position(frame + 0x20);
        Pointer<FVector> rotation(frame + 0x30);
        World &w = world();
        if (!w.fishingFish)
            return;
        if (w.fishingAngleFish)
        {
            int vif1Packet = GetVif1Packet();
            CTextureManager_ReloadTexture(TexManager, vif1Packet, w.fishingTextureGroup + 1);
            CFish_SetReference(w.fishingAngleFish, w.fishHookFrame);
            copyBytes(position, 0x26af60, 32);
            CFish_SetPosition(w.fishingAngleFish, position);
            CFish_SetRotation(w.fishingAngleFish, rotation);
            CFish_Draw(w.fishingAngleFish);
            CFish_DeleteReference(w.fishingAngleFish);
            return;
        }
        int vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(TexManager, vif1Packet, w.fishingTextureGroup);
        if (!w.fishDrawAll)
            return;
        for (int i = 0; turn(i < 6); i++)
        {
            uint32_t n = i;
            CFish_Draw(w.fishingFish + int(n));
        }
    }

    // void FishingLoadFish(int pond, CDataAlloc2<1> *alloc, int group): the six fish made (CFish[6], 0x2410 bytes
    // each, from alloc), the pond's count (5, 4 for ponds 0 and 4), the fish's file `chara/f00s.chr` loaded and each
    // fish's kind drawn by the pond and the time of day (EdGetTime: 50, 20, 35 or 25, else 30 frames' odds) and loaded
    // (LoadFish). The texture group left guest RAM for the native world (world.h: fishingTextureGroup). s6 the pond,
    // s5 alloc, s4 the group, s0 the odds, s2 the fish, s1 0 then 1 (the first loads the file), s3 the kind.
    DC_FUNCTION(0x1a88f0, "FishingLoadFish__FiP14CDataAlloc2<1>i", void, FishingLoadFish, (int spot, Address alloc, int textureGroup))
    {
        World &w = world();
        w.fishDrawAll = spot != 3;
        w.fishingFish = Pointer<CFish>(game_construct_new_array(operator_new_array(0xd870, CDataAlloc2_1_Alloc(alloc, 0xd8c)), 0x1a8dc0, 0, 0x2410, 6));
        w.fishingTextureGroup = textureGroup;
        w.fishingFishCount = spot == 0 || spot == 4 ? 4 : 5;
        // The rare fish: one draw in so many, by the time of day.
        int rare = 30;
        switch (EdGetTime(CSaveData_GetNowTime(w.saveDataPtr)))
        {
        case 0: rare = 50; break;
        case 1: rare = 20; break;
        case 2: rare = 35; break;
        case 3: rare = 25; break;
        }
        LoadFile(0x29b4a0, w.readBuffer, 0); // "chara/f00s.chr"
        for (int i = 0; turn(i < w.fishingFishCount); ++i)
        {
            int kind = -1;
            const int drawn = rand();
            switch (spot)
            {
            case 0:
                switch (fptosi(Float(3.99999f) * rnd()))
                {
                case 0: kind = 1; break;
                case 1: kind = 2; break;
                case 2: kind = 6; break;
                case 3: kind = 7; break;
                }
                break;
            case 1:
            {
                const int percent = fptosi(100.0f * rnd());
                kind = percent < 35 ? 1 : percent < 70 ? 4 : percent < 80 ? 9 : percent < 100 ? 10 : -1;
                break;
            }
            case 2:
                if (drawn % rare)
                    kind = drawn % 3 == 0 ? 2 : drawn % 3 == 1 ? 4 : 6;
                else
                    kind = rand() % 5 == 0 ? 17 : 5;
                break;
            case 3:
            {
                const int percent = drawn % 100;
                kind = percent < 20 ? 0 : percent < 40 ? 3 : percent < 60 ? 11 : percent < 80 ? 12 : 13;
                break;
            }
            case 4:
                if (drawn % rare)
                {
                    const int percent = drawn % 100;
                    kind = percent < 40 ? 14 : percent < 70 ? 15 : 16;
                }
                else
                    kind = rand() % 5 == 0 ? 17 : 5;
                break;
            }
            LoadFish(w.fishingFish + i, kind, textureGroup, alloc, i > 0);
        }
    }

    // void FishingInitFish(CBoxVu0 box): the pond's box kept (0x1D549F0) and each fish set at its middle, 12 under
    // the water's height (fishWaterLevel), on the pond's collision (fishPolys, fishPolyCount). Nothing without fish.
    DC_FUNCTION(0x1a9460, "FishingInitFish__F7CBoxVu0", void, FishingInitFish, (int box))
    {
        Frame<0x60> frame;
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<FVector> position(frame + 0x50);
        World &w = world();
        Quad quad = *Pointer<Quad>(box + 16);
        *values.as<Quad>() = *Pointer<Quad>(box);
        *Pointer<Quad>(values.address + 16) = quad;
        if (!w.fishingFish)
            return;
        memcpy(fish_rect, values, 32);
        for (int fishingFishCount = 0; turn(fishingFishCount < w.fishingFishCount); fishingFishCount++)
        {
            position->x = 0.5f * (asFloat(values[0]) + asFloat(values[4]));
            position->y = w.fishWaterLevel - 12.0f;
            position->z = 0.5f * (asFloat(values[2]) + asFloat(values[6]));
            int n = fishingFishCount * 9232;
            CFish_SetPosition(w.fishingFish.address + n, position);
            CFish_SetCPoly(w.fishingFish.address + n, w.fishPolys, w.fishPolyCount);
        }
    }

    // int FishingFishStatus(int *which): of the six fish, the first hooked (8) or caught (11), else the first biting
    // (7), else -1; -1 without fish. which (when given) gets each fish's place as it is looked at.
    DC_FUNCTION(0x1a9570, "FishingFishStatus__FPi", int, FishingFishStatus, (Pointer<int> which))
    {
        World &w = world();
        if (!w.fishingFish)
            return -1;
        int n = -1;
        for (int i = 0; turn(i < 6); i++)
        {
            if (which)
                *which = i;
            if (n == -1 && w.fishingFish[i].state == 7)
                n = 7;
            int state = w.fishingFish[i].state;
            if (state == 8)
                return 8;
            if (state == 11)
                return 11;
        }
        return n;
    }

    // int FishingFishKind(int i): fish i's kind (its first word; the original's -1 for a bad i is never reached).
    DC_FUNCTION(0x1a96c0, "FishingFishKind__Fi", int, FishingFishKind, (int i))
    {
        World &w = world();
        if (i >= 0)
            return w.fishingFish[i].kind;
        if (i >= 6)
            return -1;
        return w.fishingFish[i].kind;
    }

    // void FishingInitFishStatus(): each of the six fish's status and target -1, its flag 0 (nothing without fish).
    DC_FUNCTION(0x1a98c0, "FishingInitFishStatus__Fv", void, FishingInitFishStatus, ())
    {
        World &w = world();
        if (!w.fishingFish)
            return;
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<CFish> fishingFish = w.fishingFish;
            fishingFish[i].state = -1;
            fishingFish[i].moveMode = -1;
            fishingFish[i].useSecondModel = 0;
        }
    }

    // int FishMenuTextureLoad(): the fish exchange menu's set-up, once (1 while 0x1D90394 is set). 0 while the
    // background read runs. Its texture entries (0x292A60, the block at 0x1D90390) with their file from the background
    // pack loaded after the block is deleted and the list cleaned; three textures kept (fishRecordTexture, the weapon
    // icons and the item icons, world.h: weaponIconTexture, itemIconTexture); the menu's messages (0); the message
    // window (0x1DA52D0) preset, its five exchange items (GetExchangeItemList + 100, at 0x1DA69B0) and window words
    // set, made (200) and stepped; 0x1D90394 set, four words, the help window (0x1DA3B10) made (GetNumberKeta(0) + 205)
    // and 0x1D9039C 126. Then 1.
    DC_FUNCTION(0x1f15d0, "FishMenuTextureLoad__Fv", void, FishMenuTextureLoad, ())
    {
        Frame<0x50> frame;
        Pointer<uint32_t> values(frame + 0x20);
        World &w = world();
        if (w.fishMenu.loaded)
            return;
        if (ReadBGSync())
            return;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        copyBlock(values, 0x292a60, 36, 16);
        int textureBlock = w.fishMenu.textureBlock;
        values[1] = textureBlock;
        values[4] = textureBlock;
        values[3] = GetPackFile2(readBGFile->data, 0x29d428 /* "fishing.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.fishMenu.textureBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        w.fishRecordTexture = CTextureManager_GetTexture2(TexManager, 0x29d438 /* "fishbrd" */, -1).address;
        w.weaponIconTexture = CTextureManager_GetTexture2(TexManager, 0x29d1b0 /* "wepicon" */, -1);
        w.itemIconTexture = CTextureManager_GetTexture2(TexManager, 0x29d1b8 /* "itemicon" */, -1);
        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29d440 /* "fishmes.bin" */, 0));
        commonMenuMes2().mesId = -1;
        ClsMes_Preset(AtoraNameMes, 1);
        for (int half = 0; turn(half < 5); half++)
        {
            uint32_t exchangeItemList = GetExchangeItemList(half).address;
            AtoraNameMes->textVars[half] = *Pointer<int16_t>(exchangeItemList) + 100;
        }
        atoraNameMes().shiftPunct = 1;
        atoraNameMes().frameStyle = 4;
        atoraNameMes().numberSigned = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().mesId = -1;
        ClsMes_MakeMesWin(AtoraNameMes, 200);
        ClsMes_Step(AtoraNameMes);
        w.fishMenu.loaded = 1;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().fitToText = 1;
        commonMenuMes3().number = 0;
        int numberKeta = GetNumberKeta(0);
        commonMenuMes3().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes3, numberKeta + 205);
        w.fishMenu.word0C = 126;
    }

    // void FishingLoad(CDataAlloc2<1> *, int spot): the spot's collision polygons and data loaded (fishPolys,
    // fishPolyCount, fishData), its hook and rod frames, its sounds.
    DC_FUNCTION(0x1a87e0, "FishingLoad__FP14CDataAlloc2<1>i", void, FishingLoad, (Pointer<CDataAlloc2> alloc, int spot))
    {
        Frame<0x90> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x30);
        World &w = world();
        LoadFile(0x29b470 /* "chara/fishing.pak" */, w.readBuffer, 0);
        w.fishData = spot;
        w.fishHookFrame = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29b488 /* "hari.mds" */, 0), alloc, 0, 0, 0).address;
        w.fishRodFrame = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29b498 /* "uki.mds" */, 0), alloc, 0, 0, 0).as<CFrame>();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->ownLight = 1;
        Pointer<CFrame> fishRodFrame = w.fishRodFrame;
        if (fishRodFrame)
            CFrame_SetAttr(fishRodFrame, frameAttributes, 1, 512);
        w.fishPolys = CDataAlloc2_1_Alloc(alloc, 6144);
        w.fishPolyCount = 0;
        SndSPSeLoad(47);
    }

    // void FishingSetWaterLevel(float, float): the water levels, the ground the same.
    DC_FUNCTION(0x1a9190, "FishingSetWaterLevel__Fff", void, FishingSetWaterLevel, (Float fishWaterLevel, Float fishWaterLevel2))
    {
        World &w = world();
        w.fishWaterLevel = fishWaterLevel;
        w.fishWaterLevel2 = fishWaterLevel2.bits;
        FishingSetGroundLevel(fishWaterLevel2, fishWaterLevel2);
    }

    // void FishingSetGroundLevel(float, float): the ground levels under the water.
    DC_FUNCTION(0x1a91c0, "FishingSetGroundLevel__Fff", void, FishingSetGroundLevel, (Float fishGroundLevel, Float fishGroundLevel2))
    {
        World &w = world();
        w.fishGroundLevel = fishGroundLevel;
        w.fishGroundLevel2 = fishGroundLevel2;
    }

    // void FishingSetCPoly(CCPoly *, int): the spot's collision polygons set.
    DC_FUNCTION(0x1a91e0, "FishingSetCPoly__FP6CCPolyi", void, FishingSetCPoly, (int a0, int fishPolyCount))
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= fishPolyCount)
            {
                w.fishPolyCount = fishPolyCount;
                return;
            }
            loopTurned();
            int n = i * 80;
            memcpy(w.fishPolys + n, a0 + n, 80);
            i++;
        }
    }

    // void FishLineStep(float *, float *): the line's and float's step: sinking to the water and the ground, against
    // the spot's polygons (fishLineHit).
    DC_FUNCTION(0x1aa340, "FishLineStep__FPfPf", void, FishLineStep, (Pointer<Float> a0, Pointer<Float> a1))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> q(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> q2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> direction(frame + 0xd0);
        Pointer<FVector> delta2(frame + 0xe0);
        Pointer<FVector> vector4(frame + 0xf0);
        Pointer<FVector> vector5(frame + 0x100);
        World &w = world();
        if (w.fishPolys)
        {
            sceVu0CopyVector(vector, AddressOf(point, points[23]));
            sceVu0CopyVector(q, AddressOf(point, points[23]));
            vector->y += 40.0f;
            q->y -= 40.0f;
            int hit = CheckHit(w.fishPolys, w.fishPolyCount, vector, q, vector3, 1, 0);
            if (hit >= 0)
            {
                sceVu0Normalize(direction, w.fishPolys + hit * 80 + 48);
                Float y = direction->y;
                if (y < 0.0f)
                    y = -y;
                if (y > 0.2f)
                    w.fishGroundLevel2 = 0.2f + vector3->y;
            }
            sceVu0CopyVector(vector2, AddressOf(point, points[18]));
            sceVu0CopyVector(q2, AddressOf(point, points[18]));
            vector2->y += 40.0f;
            q2->y -= 40.0f;
            int hit2 = CheckHit(w.fishPolys, w.fishPolyCount, vector2, q2, vector3, 1, 0);
            if (hit2 >= 0)
            {
                sceVu0Normalize(direction, w.fishPolys + hit2 * 80 + 48);
                Float y = direction->y;
                if (y < 0.0f)
                    y = -y;
                if (y > 0.2f)
                    w.fishGroundLevel = 1.0f + vector3->y;
            }
        }
        Float fishGroundLevel = w.fishGroundLevel;
        Float fishGroundLevel2 = w.fishGroundLevel2;
        if (fishGroundLevel < fishGroundLevel2)
            w.fishLineHit = fishGroundLevel.bits;
        else
            w.fishLineHit = fishGroundLevel2.bits;
        Float fishWaterLevel = w.fishWaterLevel;
        sceVu0CopyVector(rod_top, a0);
        rodTop().w = 1.0f;
        fishhook().w = 1.0f;
        for (int i = 0; turn(i < 24); i++)
        {
            g_velo[i].y += -0.1f;
            g_velo[i].w = 0.0f;
            int n = AddressOf(point, points[i]).address;
            sceVu0AddVector(n, n, g_velo + i);
        }
        Float fishPull = asFloat(w.fishPull);
        fishLinePoints().points[23].y += fishPull;
        for (int i = 0; turn(i < 3); i++)
        {
            hookv[i].y += -0.1f + fishPull;
            hookv[i].w = 0.0f;
            int n = AddressOf(g_hookp, points[i]).address;
            sceVu0AddVector(n, n, hookv + i);
        }
        for (int i = 0; turn(i < 4); i++)
        {
            ukiv[i].y += -0.1f + fishPull;
            ukiv[i].w = 0.0f;
            int n = AddressOf(g_ukip, points[i]).address;
            sceVu0AddVector(n, n, ukiv + i);
        }
        for (int i = 0; turn(i < 16); i++)
        {
            sceVu0CopyVector(point, rod_top);
            sceVu0CopyVector(old_p, rod_top);
            for (int i2 = 1; turn(i2 < 24); i2++)
            {
                Float f = 0.5f;
                if (i2 == 23)
                    f = 0.9f;
                int delta = AddressOf(point, points[i2 - 1]).address;
                int n = AddressOf(point, points[i2]).address;
                sceVu0SubVector(delta2, delta, n);
                Float distVector = DistVector(delta2);
                Float f2 = distVector - asFloat(*distp);
                sceVu0ScaleVector(vector4, delta2, (1.0f - f) * f2 / distVector);
                sceVu0ScaleVector(vector5, delta2, f * f2 / distVector);
                sceVu0SubVector(delta, delta, vector4);
                sceVu0AddVector(n, n, vector5);
            }
            sceVu0CopyVector(g_hookp, AddressOf(point, points[23]));
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                sceVu0SubVector(delta2, AddressOf(g_hookp, points[hook_link[i2].a]), AddressOf(g_hookp, points[hook_link[i2].b]));
                Float distVector = DistVector(delta2);
                sceVu0ScaleVector(vector4, delta2, 0.5f * (distVector - Element(FishLinkLengths, lengths, (hook_dist + i2).address)) / distVector);
                int delta = AddressOf(g_hookp, points[hook_link[i2].a]).address;
                sceVu0SubVector(delta, delta, vector4);
                int n = AddressOf(g_hookp, points[hook_link[i2].b]).address;
                sceVu0AddVector(n, n, vector4);
            }
            sceVu0SubVector(delta2, AddressOf(point, points[18]), g_ukip);
            Float distVector = DistVector(delta2);
            sceVu0ScaleVector(vector4, delta2, distVector * 0.8f / distVector);
            sceVu0ScaleVector(vector5, delta2, distVector * 0.2f / distVector);
            sceVu0SubVector(AddressOf(point, points[18]), AddressOf(point, points[18]), vector4);
            sceVu0AddVector(g_ukip, g_ukip, vector5);
            for (int length = 0; turn(length < 6); length++)
            {
                sceVu0SubVector(delta2, AddressOf(g_ukip, points[uki_link[length].a]), AddressOf(g_ukip, points[uki_link[length].b]));
                Float distVector2 = DistVector(delta2);
                sceVu0ScaleVector(vector4, delta2, 0.5f * (distVector2 - uki_dist->lengths[length]) / distVector2);
                int delta = AddressOf(g_ukip, points[uki_link[length].a]).address;
                sceVu0SubVector(delta, delta, vector4);
                int n = AddressOf(g_ukip, points[uki_link[length].b]).address;
                sceVu0AddVector(n, n, vector4);
            }
            if (w.fishHook)
            {
                sceVu0CopyVector(AddressOf(point, points[23]), g_fishhook);
                sceVu0CopyVector(g_hookp, g_fishhook);
            }
            if (w.fishUki)
            {
                sceVu0CopyVector(AddressOf(point, points[18]), uki);
                sceVu0CopyVector(g_ukip, uki);
            }
        }
        for (int point2 = 0; turn(point2 < 24); point2++)
        {
            int n = AddressOf(point, points[point2]).address;
            int n2 = (old_p + point2).address;
            sceVu0SubVector(g_velo + point2, n, n2);
            if (point2 != 23)
                sceVu0ScaleVector(g_velo + point2, g_velo + point2, 0.96f);
            else
                sceVu0ScaleVector(g_velo + point2, g_velo + point2, 0.999f);
            Float fishLineHit = asFloat(w.fishLineHit);
            if (point->points[point2].y < fishLineHit)
            {
                point->points[point2].y = fishLineHit;
                g_velo[point2].x *= 0.4f;
                g_velo[point2].y *= -0.4f;
                g_velo[point2].z *= 0.4f;
            }
            if (point->points[point2].y < fishWaterLevel)
            {
                sceVu0ScaleVector(g_velo + point2, g_velo + point2, 0.4f);
                if (point2 < 19)
                    g_velo[point2].y += 0.1f;
            }
            sceVu0CopyVector(n2, n);
        }
        for (int point2 = 0; turn(point2 < 3); point2++)
        {
            int n = AddressOf(g_hookp, points[point2]).address;
            int n2 = (hookop + point2).address;
            sceVu0SubVector(hookv + point2, n, n2);
            Float fishGroundLevel22 = w.fishGroundLevel2;
            if (g_hookp->points[point2].y < fishGroundLevel22)
            {
                g_hookp->points[point2].y = fishGroundLevel22;
                hookv[point2].x *= 0.8f;
                hookv[point2].y *= -0.6f;
                hookv[point2].z *= 0.8f;
            }
            sceVu0CopyVector(n2, n);
            sceVu0ScaleVector(hookv + point2, hookv + point2, 0.99f);
        }
        for (int point2 = 0; turn(point2 < 4); point2++)
        {
            int n = AddressOf(g_ukip, points[point2]).address;
            int n2 = (ukiop + point2).address;
            sceVu0SubVector(ukiv + point2, n, n2);
            Float fishGroundLevel3 = w.fishGroundLevel;
            if (g_ukip->points[point2].y < fishGroundLevel3)
            {
                g_ukip->points[point2].y = fishGroundLevel3;
                ukiv[point2].x *= 0.6f;
                ukiv[point2].y *= -0.8f;
                ukiv[point2].z *= 0.6f;
            }
            if (point2 && g_ukip->points[point2].y < fishWaterLevel && ukip().points[0].y < fishWaterLevel)
            {
                sceVu0ScaleVector(ukiv + point2, ukiv + point2, 0.6f);
                ukiv[point2].y += 0.3f;
            }
            Float y = ukip().points[0].y;
            if (y < fishWaterLevel)
            {
                Float y2 = g_ukip->points[point2].y;
                if (y2 >= fishWaterLevel)
                {
                    Float f = y - y2;
                    Float f2 = f;
                    if (f < 0.0f)
                        f2 = -f;
                    ukiv[point2].x *= 0.6f;
                    ukiv[point2].z *= 0.6f;
                    if (f < 0.0f)
                        f = -f;
                    if (f > 0.001f)
                        ukiv[point2].y += 0.3f * (fishWaterLevel - y) / f2;
                }
            }
            Float y2 = g_ukip->points[point2].y;
            if (y2 < fishWaterLevel && y >= fishWaterLevel)
            {
                Float f = y2 - y;
                if (f < 0.0f)
                    f = -f;
                Float f2 = y - y2;
                if (f2 < 0.0f)
                    f2 = -f2;
                if (f2 > 0.001f)
                    ukiv[point2].y += 0.3f * (fishWaterLevel - y2) / f;
            }
            sceVu0CopyVector(n2, n);
            sceVu0ScaleVector(ukiv + point2, ukiv + point2, 0.999f);
        }
        Float fishWaterLevel2 = asFloat(w.fishWaterLevel2);
        w.fishGroundLevel = fishWaterLevel2;
        w.fishGroundLevel2 = fishWaterLevel2;
        w.fishLineHit = fishWaterLevel2.bits;
        w.fishUki = 0;
        w.fishHook = 0;
        w.fishPull = 0;
    }

    // float FishingGetWaterLevel(): the fishing spot's water level.
    DC_FUNCTION(0x1a91d0, "FishingGetWaterLevel__Fv", Float, FishingGetWaterLevel, ())
    {
        return world().fishWaterLevel;
    }

    // void FishLineDraw(int): the fishing line drawn from the rod's tip to the float, bending down to the water
    // (fishWaterLevel).
    DC_FUNCTION(0x1ab0f0, "FishLineDraw__Fi", void, FishLineDraw, (int a0))
    {
        Frame<0x120> frame;
        Pointer<int> out(frame + 0x70);
        Pointer<FVector> delta(frame + 0x80);
        Pointer<FVector> delta2(frame + 0x90);
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xb0);
        Pointer<FVector> direction2(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> position(frame + 0x100);
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, w.fishData);
        int n = 0;
        for (int point2 = 0; turn(point2 < 24); point2++)
        {
            int mGRotTransPers = MGRotTransPers(out, AddressOf(point, points[point2]), 0);
            int flag = 1;
            if (point->points[point2].y <= w.fishWaterLevel)
                flag = 0;
            int n2 = flag & 255;
            int n3 = 4;
            if (!mGRotTransPers || !n)
                n3 = 12;
            if (a0)
            {
                if (!n2)
                    n3 = 12;
            }
            else if (n2 || !w.fishDrawAll)
                n3 = 12;
            portSite(0x1ab290, {{19, point2}, {5, n3}, {3, out}});
            n = mGRotTransPers;
        }
        int flag = 1;
        VectorMax3(vector, g_ukip, AddressOf(g_ukip, points[1]), AddressOf(g_ukip, points[2]), AddressOf(g_ukip, points[3]));
        if (a0)
        {
            if (vector->y < w.fishWaterLevel)
                flag = 0;
        }
        else if (vector->y > w.fishWaterLevel || !w.fishDrawAll)
            flag = 0;
        if (w.fishRodFrame && flag)
        {
            sceVu0AddVector(delta, AddressOf(g_ukip, points[1]), AddressOf(g_ukip, points[2]));
            sceVu0AddVector(delta, delta, AddressOf(g_ukip, points[3]));
            sceVu0ScaleVector(delta, delta, 0.333333f);
            sceVu0SubVector(delta2, g_ukip, delta);
            sceVu0Normalize(direction, delta2);
            direction->w = 0.0f;
            sceVu0SubVector(delta2, delta, AddressOf(g_ukip, points[1]));
            sceVu0Normalize(direction2, delta2);
            sceVu0OuterProduct(matrix, direction, direction2);
            matrix->m03 = 0.0f;
            matrix->m32 = 0.0f;
            matrix->m31 = 0.0f;
            matrix->m30 = 0.0f;
            matrix->m33 = 1.0f;
            CFrameVu1_Initialize(UkiFrameTop);
            CFrame_SetTransMatrix(UkiFrameTop, matrix);
            CFrame_SetPosition(UkiFrameTop, g_ukip);
            CFrame_SetReference(w.fishRodFrame, UkiFrameTop);
            MGDraw(w.fishRodFrame);
        }
        int flag2 = 1;
        VectorMax2(vector2, g_hookp, AddressOf(g_hookp, points[1]), AddressOf(g_hookp, points[2]));
        if (a0)
        {
            if (vector2->y < w.fishWaterLevel)
                flag2 = 0;
        }
        else if (vector2->y > w.fishWaterLevel || !w.fishDrawAll)
            flag2 = 0;
        if (!w.fishHookFrame)
            return;
        if (!flag2)
            return;
        sceVu0AddVector(delta, AddressOf(g_hookp, points[1]), AddressOf(g_hookp, points[2]));
        sceVu0ScaleVector(delta, delta, 0.5f);
        sceVu0SubVector(delta2, g_hookp, delta);
        sceVu0Normalize(direction, delta2);
        direction->w = 0.0f;
        sceVu0SubVector(delta, AddressOf(g_hookp, points[1]), g_hookp);
        sceVu0SubVector(delta2, AddressOf(g_hookp, points[2]), g_hookp);
        sceVu0OuterProduct(direction2, delta, delta2);
        sceVu0Normalize(direction2, direction2);
        direction2->w = 0.0f;
        sceVu0OuterProduct(matrix, direction, direction2);
        matrix->m03 = 0.0f;
        matrix->m32 = 0.0f;
        matrix->m31 = 0.0f;
        matrix->m30 = 0.0f;
        matrix->m33 = 1.0f;
        CFrame_SetTransMatrix(w.fishHookFrame, matrix);
        CFrame_SetPosition(w.fishHookFrame, g_hookp);
        MGDraw(w.fishHookFrame);
        if (!w.fishEsaHook)
            return;
        sceVu0AddVector(position, g_hookp, AddressOf(g_hookp, points[1]));
        sceVu0AddVector(position, position, AddressOf(g_hookp, points[2]));
        sceVu0ScaleVector(position, position, 0.3333f);
        CFrame_SetTransMatrix(w.fishEsaHook, matrix);
        CFrame_SetPosition(w.fishEsaHook, position);
        CTextureManager_ReloadTexture(TexManager, 0, w.fishEsaArg);
        MGDraw(w.fishEsaHook);
    }

    // void FishLineInit(float *): the fishing line's points set from the rod's tip, its hook and float.
    DC_FUNCTION(0x1a9bf0, "FishLineInit__FPf", void, FishLineInit, (Pointer<Float> a0))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        World &w = world();
        w.fishUki = 0;
        w.fishHook = 0;
        w.fishPull = 0;
        copyBytes(vector2, 0x26afd0, 16);
        sceVu0CopyVector(rod_top, a0);
        sceVu0CopyVector(vector, a0);
        vector->w = 1.0f;
        for (int i = 0; turn(i < 24); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + point.address, vector);
            sceVu0CopyVector(n + old_p.address, vector);
            sceVu0CopyVector(n + g_velo.address, vector2);
            vector->y -= asFloat(*distp);
        }
        for (int i = 0; turn(i < 3); i++)
            sceVu0CopyVector(AddressOf(g_hookp, points[i]), AddressOf(point, points[23]));
        for (int point2 = 1; turn(point2 < 3); point2++)
            g_hookp->points[point2].y -= 2.0f;
        hookp().points[1].x -= 1.0f;
        hookp().points[2].x += 1.0f;
        for (int i = 0; turn(i < 3); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + hookop.address, n + g_hookp.address);
            sceVu0CopyVector(n + hookv.address, vector2);
        }
        for (int i = 0; turn(i < 3); i++)
            Element(FishLinkLengths, lengths, (hook_dist + i).address) = DistVector2(AddressOf(g_hookp, points[hook_link[i].a]), AddressOf(g_hookp, points[hook_link[i].b]));
        for (int i = 0; turn(i < 4); i++)
            sceVu0CopyVector(AddressOf(g_ukip, points[i]), AddressOf(point, points[18]));
        for (int point2 = 1; turn(point2 < 4); point2++)
            g_ukip->points[point2].y -= 0.866f;
        ukip().points[1].z += 1.005f;
        ukip().points[2].x += 0.866f;
        ukip().points[2].z -= 0.5f;
        ukip().points[3].x -= 0.866f;
        ukip().points[3].z -= 0.5f;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + ukiop.address, n + g_ukip.address);
            sceVu0CopyVector(n + ukiv.address, vector2);
        }
        for (int length = 0; turn(length < 6); length++)
            uki_dist->lengths[length] = DistVector2(AddressOf(g_ukip, points[uki_link[length].a]), AddressOf(g_ukip, points[uki_link[length].b]));
    }

    // void FishLineSetUki(float *, float): the line's float (fishUki) placed.
    DC_FUNCTION(0x1aa030, "FishLineSetUki__FPff", void, FishLineSetUki, (Pointer<Float> a0, Float a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> delta(frame + 0x20);
        World &w = world();
        if (a1 < 0.0f)
        {
            w.fishUki = 0;
            return;
        }
        sceVu0SubVector(delta, a0, g_ukip);
        sceVu0ScaleVector(delta, delta, a1);
        sceVu0AddVector(uki, g_ukip, delta);
        w.fishUki = 1;
    }

    // void FishLineSetHook(float *, float): the line's hook (fishHook) placed.
    DC_FUNCTION(0x1aa0d0, "FishLineSetHook__FPff", void, FishLineSetHook, (Pointer<Float> a0, Float a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> delta(frame + 0x20);
        World &w = world();
        if (a1 < 0.0f)
        {
            w.fishHook = 0;
            return;
        }
        sceVu0SubVector(delta, a0, g_hookp);
        sceVu0ScaleVector(delta, delta, a1);
        sceVu0AddVector(g_fishhook, g_hookp, delta);
        w.fishHook = 1;
    }

    // void FishPullHook(float): the hook pulled (fishPull).
    DC_FUNCTION(0x1aa170, "FishPullHook__Ff", void, FishPullHook, (Float fishPull))
    {
        world().fishPull = fishPull.bits;
    }

    // void FishImageIconDraw(int, int, int, int): a fish's icon drawn.
    DC_FUNCTION(0x1f2420, "FishImageIconDraw__Fiiii", void, FishImageIconDraw, (int x, int y, int w, int a3))
    {
        DrawMenu2DSprite(world().fishRecordTexture, Rect(x, y, w, 40), Rect(0, 208, w, 40), a3);
    }

    // void FishExchangeItemDraw(int, int, int): the fish points' exchange items drawn.
    DC_FUNCTION(0x1f2480, "FishExchangeItemDraw__Fiii", void, FishExchangeItemDraw, (int x, int y, int alpha))
    {
        Frame<0x170> frame;
        Pointer<FishExchangeItemDrawFrame> fishExchangeItemDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<ScreenRect> screenRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        World &w = world();
        MenuTextureReload(w.fishMenu.textureBlock);
        int alreadyGetMardanWeapon = AlreadyGetMardanWeapon();
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        int partySize = dngStatus->partySize;
        if (partySize <= 0)
            partySize = 1;
        int i = partySize + 25;
        if (alreadyGetMardanWeapon == 1)
            i++;
        DrawMenu2DSprite(w.fishRecordTexture, Rect(x, y, 352, 208), Rect(0, 0, 352, 208), alpha);
        Float f = Float(i);
        int x2 = x + 324;
        int y2 = fptosi(Float(y + 40) + Float(w.fishMenu.half18) * (126.0f / f));
        Float h = Float(630) / f - 8.0f;
        *intRect = {240, 208, 8, 4};
        DrawMenu2DSprite(w.fishRecordTexture, Rect(x2, y2, 8, 4), intRect, alpha);
        intRect->y += 4;
        DrawMenu2DSprite(w.fishRecordTexture, Rect(x2, y2 + 4, 8, fptosi(h)), intRect, alpha);
        intRect->y += 4;
        DrawMenu2DSprite(w.fishRecordTexture, Rect(x2, fptosi(Float(y2 + 4) + h), 8, 4), intRect, alpha);
        int x3 = x + 22;
        int y3 = y + 20;
        int line = 0;
        while (turn(line < 5))
        {
            Pointer<FishExchangeItem> exchangeItemList = GetExchangeItemList(w.fishMenu.half18 + line);
            if (alreadyGetMardanWeapon == 1 && line == 4 && w.fishMenu.half18 + 4 == i)
                exchangeItemList = GetExchangeItemList(32);
            DrawIconParts(exchangeItemList->item, x3, y3, y, y + 206, alpha, 0);
            DrawMenu2DSprite(w.fishRecordTexture, Rect(x3 + 260, y3 + 8, 32, 20), Rect(480, 236, 32, 20), alpha);
            copyBytes(screenRect, 0x292a90, 16);
            DrawMenuNumber(exchangeItemList->points, x3 + 262, y3 + 6, w.fishRecordTexture, screenRect, 1, alpha);
            if (line >= 0 && line < 10)
            {
                AtoraNameMes->lines[line].x = x3 + 36;
                AtoraNameMes->lines[line].y = y3 + 4;
            }
            line++;
            y3 += 34;
        }
        int half = w.fishMenu.half14 - w.fishMenu.half18;
        int half2 = y + 20 + half * 34;
        int x4 = x3 - 28;
        if (w.fishMenu.half16 == 4)
        {
            x4 = 242;
            half2 = (w.fishMenu.half12 << 5) + 258;
        }
        int n = fptosi(Float(half2 - w.fishMenu.word0C) / 4.0f);
        w.fishMenu.word0C += n;
        if (abs(w.fishMenu.word0C - half2) < 2)
            w.fishMenu.word0C = half2;
        int word0C = w.fishMenu.word0C;
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpWinLangOffset(AddressOf(fishExchangeItemDrawFrame, helpX), AddressOf(fishExchangeItemDrawFrame, helpY), AddressOf(fishExchangeItemDrawFrame, helpW), AddressOf(fishExchangeItemDrawFrame, helpH));
        int x5 = fptosi(fishExchangeItemDrawFrame->helpX);
        int y4 = fptosi(fishExchangeItemDrawFrame->helpY);
        MenuHelpWinDraw(x5, y4, fishExchangeItemDrawFrame->helpW, fishExchangeItemDrawFrame->helpH, 128);
        GetMainMenuRightHelpMsgLangOffset(AddressOf(fishExchangeItemDrawFrame, msgX), AddressOf(fishExchangeItemDrawFrame, msgY));
        commonMenuMes2().alpha = alpha;
        commonMenuMes2().x = fptosi(fishExchangeItemDrawFrame->helpX + Float(fishExchangeItemDrawFrame->msgX));
        commonMenuMes2().y = fptosi(fishExchangeItemDrawFrame->helpY + Float(fishExchangeItemDrawFrame->msgY));
        ClsMes_Step(CommonMenuMes2);
        ClsMes_DrawMesWin(CommonMenuMes2);
        atoraNameMes().alpha = alpha;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        int word08 = w.fishMenu.word08;
        if (commonMenuMes3().number != word08)
        {
            commonMenuMes3().number = word08;
            int numberKeta = GetNumberKeta(word08);
            commonMenuMes3().mesId = -1;
            ClsMes_MakeMesWin(CommonMenuMes3, numberKeta + 205);
        }
        commonMenuMes3().alpha = alpha;
        commonMenuMes3().x = 70;
        commonMenuMes3().y = 320;
        ClsMes_Step(CommonMenuMes3);
        ClsMes_DrawMesWin(CommonMenuMes3);
        int half16 = w.fishMenu.half16;
        if (half16 == 4 || half16 == 5)
        {
            AllFadeForMenu(64);
            if (w.fishMenu.half16 == 4)
            {
                *intRect2 = {272, 258, 96, 31};
                *intRect3 = {416, 0, 96, 32};
                MenuTextureReload(w.fishMenu.textureBlock);
                DrawMenu2DSprite(w.fishRecordTexture, intRect2, intRect3, 128);
                intRect2->y += 32;
                intRect3->y = 32;
                DrawMenu2DSprite(w.fishRecordTexture, intRect2, intRect3, 128);
                commonMenuMes1().anchorMode = 5;
            }
            else
                commonMenuMes1().anchorMode = 5;
            MenuTextureReload(commonMenuMes1().fontTexture);
            commonMenuMes1().fitToText = 1;
            commonMenuMes1().x = 220;
            commonMenuMes1().y = 140;
            ClsMes_Step(CommonMenuMes1);
            ClsMes_DrawMesWin(CommonMenuMes1);
        }
        if (w.fishMenu.half16 == 5)
            return;
        DrawMenuObjectVibe(x4, word0C, 1, 64);
    }

    // void FishRecordTextureEnter(): the fish record board's textures sent.
    DC_FUNCTION(0x1f3000, "FishRecordTextureEnter__Fv", void, FishRecordTextureEnter, ())
    {
        Frame<0x50> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x2c);
        World &w = world();
        if (ReadBGSync())
            return;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        copyBlock(textureFileEntry, 0x292ac0, 36, 16);
        int textureBlock = w.fishRecord.textureBlock;
        textureFileEntry->slot = textureBlock;
        textureFileEntry2->slot = textureBlock;
        textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29d478 /* "fishrec.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.fishRecord.textureBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.fishRecordTexture = CTextureManager_GetTexture2(TexManager, 0x29d488 /* "fprecbrd" */, -1).address;
        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29d440 /* "fishmes.bin" */, 0));
        commonMenuMes2().mesId = -1;
        atoraNameMes().mesId = -1;
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                ClsMes_MakeMesWin(AtoraNameMes, 200);
                w.fishRecord.alpha = 126;
                w.fishRecord.texturesEntered = 1;
                return;
            }
            loopTurned();
            Pointer<SaveFishRank> fishingRankData = GetFishingRankData(w.fishRecord.row + i);
            if (fishingRankData)
                AtoraNameMes->textVars[i] = GetFishMsgNo(fishingRankData->fish);
            else
                AtoraNameMes->textVars[i] = 0;
            i++;
        }
    }

    // void FishRecordViewBoard(int, int, int): the fish record board drawn.
    DC_FUNCTION(0x1f35f0, "FishRecordViewBoard__Fiii", void, FishRecordViewBoard, (int x, int y, int alpha))
    {
        Frame<0x1a0> frame;
        Pointer<FishRecordViewBoardFrame> fishRecordViewBoardFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<ScreenRect> screenRect(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        MenuTextureReload(world().fishMenu.textureBlock);
        DrawMenu2DSprite(world().fishRecordTexture, Rect(x, y, 352, 208), Rect(0, 0, 352, 208), alpha);
        int y2 = y - 14;
        int x2 = x + 16;
        *intRect = {352, 26, 68, 28};
        Float xStep2 = asFloat(fishRecordXSteps().xStep2);
        copyBytes(AddressOf(fishRecordViewBoardFrame, xSteps[0]), 0x292ae8 /* "T" */, 8);
        fishRecordViewBoardFrame->xSteps[2] = xStep2.bits;
        int xStep = 0;
        while (turn(xStep < 3))
        {
            if (xStep == 2)
                intRect->w = 116;
            DrawMenu2DSprite(world().fishRecordTexture, Rect(x2, y2, intRect->w, intRect->h - 1), intRect, alpha);
            x2 += fishRecordViewBoardFrame->xSteps[xStep];
            xStep++;
            intRect->y += intRect->h;
        }
        int x3 = x + 324;
        int y3 = fptosi(Float(y + 42) + 6.3f * Float(world().fishRecord.row));
        *intRect2 = {272, 208, 8, 4};
        DrawMenu2DSprite(world().fishRecordTexture, Rect(x3, y3, 8, 4), intRect2, alpha);
        intRect2->y += 4;
        DrawMenu2DSprite(world().fishRecordTexture, Rect(x3, y3 + 4, 8, fptosi(23.5f)), intRect2, alpha);
        intRect2->y += 4;
        DrawMenu2DSprite(world().fishRecordTexture, Rect(x3, fptosi(Float(y3 + 4) + 23.5f), 8, 4), intRect2, alpha);
        int n = x + 18;
        int i = y + 6;
        int line = 0;
        while (turn(line < 5))
        {
            int row = world().fishRecord.row + line;
            Pointer<SaveFishRank> fishingRankData = GetFishingRankData(row);
            copyBytes(screenRect, 0x292b00, 16);
            int column = world().fishRecord.column;
            if (row == column)
                screenRect->y += screenRect->height;
            *intRect3 = {352, 0, 32, 27};
            int x4 = n + 16;
            if (row)
            {
                intRect3->x += 32;
                if (row == column)
                    intRect3->x += 32;
            }
            DrawMenu2DSprite(world().fishRecordTexture, Rect(x4, i + 20, intRect3->w, intRect3->h - 1), intRect3, alpha);
            int penX = x4 + 20;
            if (GetNumberKeta(row + 1) >= 2)
                penX += int(screenRect->width) >> 1;
            DrawMenuNumber(row + 1, penX, i + 24, world().fishRecordTexture, screenRect, 1, alpha);
            int size = 0;
            if (fishingRankData)
                size = fptosi(fishingRankData->size);
            if (size > 0)
            {
                DrawMenuNumber(size, n + 254, i + 24, world().fishRecordTexture, screenRect, 1, alpha);
                int height = screenRect->height;
                int width = screenRect->width;
                int w = width << 1;
                int y4 = screenRect->y;
                DrawMenu2DSprite(world().fishRecordTexture, Rect(n + 254, i + 22, w, height), Rect(screenRect->x + width * 10, y4, w, height), alpha);
                if (line >= 0 && line < 10)
                {
                    AtoraNameMes->lines[line].x = n + 62;
                    AtoraNameMes->lines[line].y = i + 20;
                }
            }
            line++;
            i += 34;
        }
        if (GetMardanGareyanFlag())
        {
            DrawMenu2DSprite(world().fishRecordTexture, Rect(x + 308, y + 182, 40, 40), Rect(472, 180, 40, 40), alpha);
        }
        int n2 = world().fishRecord.column - world().fishRecord.row;
        int alpha2 = y + 20 + n2 * 34;
        int x4 = x - 6;
        int alpha3 = fptosi(Float(alpha2 - world().fishRecord.alpha) / 4.0f);
        world().fishRecord.alpha += alpha3;
        if (abs(world().fishRecord.alpha - alpha2) < 2)
            world().fishRecord.alpha = alpha2;
        int alpha4 = world().fishRecord.alpha;
        MenuTextureReload(commonMenuMes2().fontTexture);
        atoraNameMes().alpha = alpha;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        DrawMenuObjectVibe(x4, alpha4, 1, 64);
    }

    // void LoadFish(CFish *, int, int, CDataAlloc2<1> *, int): a fish loaded (its model and motions).
    DC_FUNCTION(0x2411e0, "LoadFish__FP5CFishiiP14CDataAlloc2<1>i", void, LoadFish, (Pointer<CFish> fish, int kind, int a2, int a3, int a4))
    {
        World &w = world();
        if (kind < 0)
            return;
        if (kind >= 18)
            return;
        LoadFile(0x29fc98 /* "chara/f00s.chr" */, w.readBuffer, 0);
        CFish_Initialize(fish);
        fish->firstModelVtable->loadPackData3(AddressOf(fish, gap09C[4]), w.readBuffer, 0x29fca8 /* "info.cfg" */, a3, a2, a3, a4, 0);
        memcpy(AddressOf(fish, baseSize), fish_info + kind * 72, 72);
        CFish_SetScale(fish);
        fish->kind = kind;
    }

    // ExitFishRecord(): it calls CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpTextureList,
    // CGamePad::AutoRepeatOff, CGamePad::MenuModeOff.
    DC_FUNCTION(0x1f2fa0, "ExitFishRecord__Fv", void, ExitFishRecord, ())
    {
        CTextureManager_DeleteTextureBlock(TexManager, world().fishRecord.textureBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // FishRecordViewKey(): it calls ReadBG, FishRecordTextureEnter, ExitFishRecord, CGamePad::Down, ComMenuSePlay,
    // GetFishingRankData, GetFishMsgNo, ClsMes::MakeMesWin.
    DC_FUNCTION(0x1f31e0, "FishRecordViewKey__Fv", int, FishRecordViewKey, ())
    {
        World &w = world();
        ReadBG();
        switch (w.fishRecord.state)
        {
        case 0:
            w.fishRecord.frames++;
            if (!w.fishRecord.texturesEntered)
            {
                FishRecordTextureEnter();
                return 0;
            }
            if (w.fishRecord.frames < 33)
                return 0;
            w.fishRecord.state = 2;
            w.fishRecord.frames = 0;
            return 0;
        case 1:
            w.fishRecord.frames++;
            if (w.fishRecord.frames < 33)
                return 0;
            ExitFishRecord();
            return 1;
        case 2:
            break;
        default:
            return 0;
        }
        int column = w.fishRecord.column;
        if (CGamePad_Down(GamePad, 8202))
        {
            w.fishRecord.row += 5;
            w.fishRecord.column += 5;
            if (w.fishRecord.row >= 17)
                w.fishRecord.row = 15;
            if (w.fishRecord.column >= 19)
                w.fishRecord.column = 19;
        }
        if (CGamePad_Down(GamePad, 32773))
        {
            w.fishRecord.row -= 5;
            w.fishRecord.column -= 5;
            if (w.fishRecord.column < 0 || w.fishRecord.row < 0)
            {
                w.fishRecord.column = 0;
                w.fishRecord.row = 0;
            }
        }
        if (CGamePad_Down(GamePad, 4096))
        {
            w.fishRecord.column--;
            if (w.fishRecord.column < 0)
                w.fishRecord.column = 0;
            int row = w.fishRecord.row;
            if (w.fishRecord.column < row)
                w.fishRecord.row = row - 1;
            if (w.fishRecord.row < 0)
            {
                w.fishRecord.row = 0;
                w.fishRecord.column = 0;
            }
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            w.fishRecord.column++;
            if (w.fishRecord.column >= 19)
                w.fishRecord.column = 19;
            int row = w.fishRecord.row;
            if (row < w.fishRecord.column - 4)
            {
                w.fishRecord.row = row + 1;
                if (w.fishRecord.row >= 17)
                    w.fishRecord.row = 16;
            }
        }
        if (CGamePad_Down(GamePad, 32))
        {
            w.fishRecord.state = 1;
            w.fishRecord.frames = 0;
        }
        if (column == w.fishRecord.column)
            return 0;
        ComMenuSePlay(0);
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 200);
                return 0;
            }
            loopTurned();
            Pointer<SaveFishRank> fishingRankData = GetFishingRankData(w.fishRecord.row + i);
            if (fishingRankData)
                AtoraNameMes->textVars[i] = GetFishMsgNo(fishingRankData->fish);
            else
                AtoraNameMes->textVars[i] = 0;
            i++;
        }
    }

    // CEditGround::MuskaRequest(CMapParts (**)[64]): it calls CEditGround::CheckPartsRect,
    // CEditGround::GetRectDirParts, CheckRot, CEditPartsInfo::GetCompEvent, CEditGround::GetRectParts,
    // CMapParts::GetRotY.
    DC_FUNCTION(0x1a7920, "MuskaRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_MuskaRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> mapPartsRow, Pointer<CMapParts> requestCheckFrame))
    {
        Frame<0xe0> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<IntRect> intRect3(frame + 0x50);
        Pointer<IntRect> intRect4(frame + 0x60);
        Pointer<IntRect> intRect5(frame + 0x70);
        Pointer<IntRect> intRect6(frame + 0x80);
        Pointer<IntRect> intRect7(frame + 0x90);
        Pointer<IntRect> intRect8(frame + 0xa0);
        Pointer<IntRect> intRect9(frame + 0xb0);
        self->partsInfo->goalCount = 9;
        if (!self->areas[0])
            return;
        if (mapPartsRow->parts[0] && mapPartsRow->parts[512])
        {
            if (CEditGround_CheckPartsRect(self, 0, 0, Rect(1, 0, 6, 3)))
            {
                intRect->h = 0;
                intRect->w = 0;
                intRect->y = 0;
                intRect->x = 0;
                CEditGround_GetRectDirParts(self, intRect, mapPartsRow->parts[0], 2, 14);
                if (CEditGround_CheckPartsRect(self, 8, 0, intRect) && CheckRot(mapPartsRow->parts[0], mapPartsRow->parts[512], 1) && CEditPartsInfo_GetCompEvent(self->partsInfo, 0))
                    self->partsInfo->requests[0] = 1;
            }
        }
        if (mapPartsRow->parts[64] && mapPartsRow->parts[640])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectDirParts(self, intRect2, mapPartsRow->parts[64], 2, 14);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect2) && CheckRot(mapPartsRow->parts[64], mapPartsRow->parts[640], 1))
                self->partsInfo->requests[1] = 1;
        }
        if (mapPartsRow->parts[128] && mapPartsRow->parts[576])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectDirParts(self, intRect3, mapPartsRow->parts[128], 2, 14);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect3) && CheckRot(mapPartsRow->parts[128], mapPartsRow->parts[576], 0))
                self->partsInfo->requests[2] = 1;
        }
        if (mapPartsRow->parts[192] && mapPartsRow->parts[576])
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, mapPartsRow->parts[704], 2);
            if (CEditGround_CheckPartsRect(self, 3, 0, intRect4))
            {
                intRect5->h = 0;
                intRect5->w = 0;
                intRect5->y = 0;
                intRect5->x = 0;
                CEditGround_GetRectDirParts(self, intRect5, mapPartsRow->parts[192], 2, 14);
                if (CEditGround_CheckPartsRect(self, 9, 0, intRect5) && CheckRot(mapPartsRow->parts[192], mapPartsRow->parts[576], 2))
                    self->partsInfo->requests[3] = 1;
            }
        }
        if (mapPartsRow->parts[256] && mapPartsRow->parts[576])
        {
            intRect6->h = 0;
            intRect6->w = 0;
            intRect6->y = 0;
            intRect6->x = 0;
            CEditGround_GetRectDirParts(self, intRect6, mapPartsRow->parts[256], 2, 14);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect6) && CheckRot(mapPartsRow->parts[256], mapPartsRow->parts[576], 1))
                self->partsInfo->requests[4] = 1;
        }
        if (mapPartsRow->parts[320] && mapPartsRow->parts[640])
        {
            intRect7->h = 0;
            intRect7->w = 0;
            intRect7->y = 0;
            intRect7->x = 0;
            CEditGround_GetRectDirParts(self, intRect7, mapPartsRow->parts[320], 2, 14);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect7) && CheckRot(mapPartsRow->parts[320], mapPartsRow->parts[640], 0))
                self->partsInfo->requests[5] = 1;
        }
        if (mapPartsRow->parts[384] && mapPartsRow->parts[512])
        {
            intRect8->h = 0;
            intRect8->w = 0;
            intRect8->y = 0;
            intRect8->x = 0;
            CEditGround_GetRectDirParts(self, intRect8, mapPartsRow->parts[384], 2, 14);
            if (CEditGround_CheckPartsRect(self, 8, 0, intRect8) && CheckRot(mapPartsRow->parts[384], mapPartsRow->parts[512], 0) && CMapParts_GetRotY(mapPartsRow->parts[384]) == 1)
                self->partsInfo->requests[6] = 1;
        }
        if (mapPartsRow->parts[448] && mapPartsRow->parts[512])
        {
            intRect9->h = 0;
            intRect9->w = 0;
            intRect9->y = 0;
            intRect9->x = 0;
            CEditGround_GetRectDirParts(self, intRect9, mapPartsRow->parts[448], 2, 14);
            if (CEditGround_CheckPartsRect(self, 8, 0, intRect9) && CheckRot(mapPartsRow->parts[448], mapPartsRow->parts[512], 2))
                self->partsInfo->requests[7] = 1;
        }
        if (!mapPartsRow->parts[640])
            return;
        if (!CEditGround_CheckPartsRect(self, 10, 0, Rect(2, 0, 3, 14)))
            return;
        if (CMapParts_GetRotY(mapPartsRow->parts[640]))
            return;
        self->partsInfo->requests[10] = 1;
    }

    // CEditGround::YellowRequest(CMapParts (**)[64]): it calls CheckRot, CEditGround::GetRectParts,
    // CEditGround::CheckPartsRect, CMapParts::GetPosition.
    DC_FUNCTION(0x1a7f40, "YellowRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_YellowRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> mapPartsRow, Pointer<CMapParts> requestCheckFrame))
    {
        Frame<0x1d0> frame;
        Pointer<uint32_t> values(frame + 0x60);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x100);
        Pointer<IntRect> intRect6(frame + 0x110);
        Pointer<IntRect> intRect7(frame + 0x120);
        Pointer<IntRect> intRect8(frame + 0x130);
        Pointer<IntRect> intRect9(frame + 0x140);
        Pointer<IntRect> intRect10(frame + 0x150);
        Pointer<IntRect> intRect11(frame + 0x160);
        Pointer<IntRect> intRect12(frame + 0x170);
        Pointer<IntRect> intRect13(frame + 0x180);
        Pointer<IntRect> intRect14(frame + 0x190);
        Pointer<IntRect> intRect15(frame + 0x1a0);
        Pointer<IntRect> intRect16(frame + 0x1b0);
        Pointer<FVector> out(frame + 0x1c0);
        self->partsInfo->goalCount = 13;
        if (!self->areas[0])
            return;
        for (int i = 0; turn(i < 24); i++)
            values[i] = 0;
        if (CheckRot(mapPartsRow->parts[0], mapPartsRow->parts[448], 0))
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts2(self, intRect, mapPartsRow->parts[0], 0, 2);
            CEditGround_GetRectParts2(self, intRect2, mapPartsRow->parts[0], 1, 2);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect) && CEditGround_CheckPartsRect(self, 7, 0, intRect2))
                self->partsInfo->requests[0] = 1;
        }
        if (CheckRot(mapPartsRow->parts[64], mapPartsRow->parts[320], 0))
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectParts2(self, intRect3, mapPartsRow->parts[64], 0, -1);
            if (CEditGround_CheckPartsRect(self, 5, 0, intRect3))
                self->partsInfo->requests[1] = 1;
        }
        if (CheckRot(mapPartsRow->parts[128], mapPartsRow->parts[384], 0))
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts2(self, intRect4, mapPartsRow->parts[128], 0, -1);
            if (CEditGround_CheckPartsRect(self, 6, 0, intRect4))
                self->partsInfo->requests[2] = 1;
        }
        if (CheckRot(mapPartsRow->parts[192], mapPartsRow->parts[448], 0))
        {
            intRect5->h = 0;
            intRect5->w = 0;
            intRect5->y = 0;
            intRect5->x = 0;
            intRect6->h = 0;
            intRect6->w = 0;
            intRect6->y = 0;
            intRect6->x = 0;
            CEditGround_GetRectParts2(self, intRect5, mapPartsRow->parts[192], 2, 1);
            CEditGround_GetRectParts2(self, intRect6, mapPartsRow->parts[192], 2, 0);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect5) && !CEditGround_CheckPartsRect(self, 7, 0, intRect6))
                self->partsInfo->requests[3] = 1;
        }
        if (CheckRot(mapPartsRow->parts[256], mapPartsRow->parts[448], 0))
        {
            intRect7->h = 0;
            intRect7->w = 0;
            intRect7->y = 0;
            intRect7->x = 0;
            intRect8->h = 0;
            intRect8->w = 0;
            intRect8->y = 0;
            intRect8->x = 0;
            CEditGround_GetRectParts2(self, intRect7, mapPartsRow->parts[256], -1, 1);
            CEditGround_GetRectParts2(self, intRect8, mapPartsRow->parts[256], -1, 0);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect7) && !CEditGround_CheckPartsRect(self, 7, 0, intRect8))
                self->partsInfo->requests[4] = 1;
        }
        if (CheckRot(mapPartsRow->parts[320], mapPartsRow->parts[192], 0))
        {
            intRect9->h = 0;
            intRect9->w = 0;
            intRect9->y = 0;
            intRect9->x = 0;
            CEditGround_GetRectParts2(self, intRect9, mapPartsRow->parts[192], 1, 2);
            if (CEditGround_CheckPartsRect(self, 5, 0, intRect9))
                self->partsInfo->requests[5] = 1;
        }
        if (CheckRot(mapPartsRow->parts[384], mapPartsRow->parts[256], 0))
        {
            intRect10->h = 0;
            intRect10->w = 0;
            intRect10->y = 0;
            intRect10->x = 0;
            CEditGround_GetRectParts2(self, intRect10, mapPartsRow->parts[256], 0, 2);
            if (CEditGround_CheckPartsRect(self, 6, 0, intRect10))
                self->partsInfo->requests[6] = 1;
        }
        if (mapPartsRow->parts[448])
            self->partsInfo->requests[7] = 1;
        if (CheckRot(mapPartsRow->parts[512], mapPartsRow->parts[448], 0))
        {
            intRect11->h = 0;
            intRect11->w = 0;
            intRect11->y = 0;
            intRect11->x = 0;
            intRect12->h = 0;
            intRect12->w = 0;
            intRect12->y = 0;
            intRect12->x = 0;
            CEditGround_GetRectParts2(self, intRect11, mapPartsRow->parts[512], 0, -1);
            CEditGround_GetRectParts2(self, intRect12, mapPartsRow->parts[512], 1, -1);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect11) && CEditGround_CheckPartsRect(self, 7, 0, intRect12))
                self->partsInfo->requests[8] = 1;
        }
        if (CheckRot(mapPartsRow->parts[576], mapPartsRow->parts[512], 0))
        {
            intRect13->h = 0;
            intRect13->w = 0;
            intRect13->y = 0;
            intRect13->x = 0;
            CEditGround_GetRectParts2(self, intRect13, mapPartsRow->parts[512], 0, 1);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect13))
                self->partsInfo->requests[9] = 1;
        }
        if (CheckRot(mapPartsRow->parts[640], mapPartsRow->parts[512], 0))
        {
            intRect14->h = 0;
            intRect14->w = 0;
            intRect14->y = 0;
            intRect14->x = 0;
            CEditGround_GetRectParts2(self, intRect14, mapPartsRow->parts[512], 1, 1);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect14))
                self->partsInfo->requests[10] = 1;
        }
        if (CheckRot(mapPartsRow->parts[704], mapPartsRow->parts[576], 0))
        {
            intRect15->h = 0;
            intRect15->w = 0;
            intRect15->y = 0;
            intRect15->x = 0;
            CEditGround_GetRectParts2(self, intRect15, mapPartsRow->parts[704], 0, -1);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect15))
                self->partsInfo->requests[11] = 1;
        }
        if (CheckRot(mapPartsRow->parts[768], mapPartsRow->parts[640], 0))
        {
            intRect16->h = 0;
            intRect16->w = 0;
            intRect16->y = 0;
            intRect16->x = 0;
            CEditGround_GetRectParts2(self, intRect16, mapPartsRow->parts[768], 0, -1);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect16))
                self->partsInfo->requests[12] = 1;
        }
        for (int request = 0; turn(request < 24); request++)
        {
            int n = 2;
            Pointer<CMapParts> partsTable = self->partsTable;
            partsTable[request].vtable->frameObjectOnOff(partsTable + request, 0x29b460 /* "setuzoku" */, 2);
            Pointer<CMapParts> part = mapPartsRow->parts[request * 64];
            if (part)
            {
                CMapParts_GetPosition(part, out);
                if (self->partsInfo->requests[request] && out->y < 1.0f)
                    n = 1;
                Pointer<CMapParts> partsTable2 = self->partsTable;
                partsTable2[request].vtable->frameObjectOnOff(partsTable2 + request, 0x29b460 /* "setuzoku" */, n);
            }
        }
    }

    // FishingSetRect(CBoxVu0): it calls memcpy.
    DC_FUNCTION(0x1a9260, "FishingSetRect__F7CBoxVu0", void, FishingSetRect, (int a0))
    {
        Frame<0x30> frame;
        Pointer<Quad> values(frame + 0x10);
        Quad quad = *Pointer<Quad>(a0 + 16);
        values[0] = *Pointer<Quad>(a0);
        values[1] = quad;
        memcpy(fishing_rect, values, 32);
    }

    // FishingPickUpPoly(CCPoly *): it calls sceVu0CopyVector, memset, PlaneNormal.
    DC_FUNCTION(0x1a92a0, "FishingPickUpPoly__FP6CCPoly", int, FishingPickUpPoly, (int a0))
    {
        Frame<0x150> frame;
        Pointer<FishingPickUpPolyFrame> fishingPickUpPolyFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<uint32_t> values(frame + 0xf0);
        sceVu0CopyVector(vector, fishing_rect + 16);
        sceVu0CopyVector(vector2, fishing_rect);
        for (int corner = 0; turn(corner < 8); corner++)
        {
            fishingPickUpPolyFrame->corners[corner].w = 1.0f;
            fishingPickUpPolyFrame->corners[corner].x = Pointer<FishingPickUpPolyFrame>(((corner & 1) << 4) + bytes.address)->box.maxX;
            fishingPickUpPolyFrame->corners[corner].y = Pointer<FishingPickUpPolyFrame>((((corner & 2) != 0) << 4) + bytes.address)->box.maxY;
            fishingPickUpPolyFrame->corners[corner].z = Pointer<FishingPickUpPolyFrame>((((corner & 4) != 0) << 4) + bytes.address)->box.maxZ;
        }
        copyBlock(values, 0x26af00, 96, 32);
        for (int i = 0; turn(i < 8); i++)
        {
            int n = a0 + i * 80;
            memset(n, 0, 80);
            for (int i2 = 0; turn(i2 < 3); i2++)
                sceVu0CopyVector(n + (i2 << 4), AddressOf(fishingPickUpPolyFrame, corners[int(*Pointer<uint32_t>(i2 * 4 + (i * 12 + bytes.address) + 240))]));
            PlaneNormal(n + 48, n, n + 16, n + 32);
        }
        return 8;
    }

    // GetHookPos(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1a9bc0, "GetHookPos__FPf", void, GetHookPos, (Pointer<Float> a0))
    {
        sceVu0CopyVector(a0, g_hookp);
    }

    // FishLineGetUki(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1aa180, "FishLineGetUki__FPf", void, FishLineGetUki, (Pointer<Float> a0))
    {
        sceVu0CopyVector(a0, AddressOf(point, points[18]));
    }

    // FishLineGetHook(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1aa1b0, "FishLineGetHook__FPf", void, FishLineGetHook, (Pointer<Float> a0))
    {
        sceVu0CopyVector(a0, AddressOf(point, points[23]));
    }

    // FishingCheckUkiHook(): it calls FishLineGetUki, FishLineGetHook, FishingGetWaterLevel.
    DC_FUNCTION(0x1aa1e0, "FishingCheckUkiHook__Fv", int, FishingCheckUkiHook, ())
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        FishLineGetUki(vector);
        FishLineGetHook(vector2);
        for (int i = 0; turn(i < 3); i++)
        {
            Float x = Member(FishingRect, corners[0].x, (fishing_rect + i * 4).address);
            Float f = asFloat(*Pointer<uint32_t>(i * 4 + (frame + 0) + 16));
            if (x < f)
                return 1;
            Float f2 = asFloat(*Pointer<uint32_t>(i * 4 + (frame + 0) + 32));
            if (x < f2)
                return 1;
            Float x2 = Member(FishingRect, corners[1].x, uint32_t((fishing_rect + (i * 4 + 16)).address));
            if (x2 > f)
                return 1;
            if (x2 > f2)
                return 1;
        }
        Float fishingGetWaterLevel = 5.0f + FishingGetWaterLevel();
        if (vector2->y > fishingGetWaterLevel)
            return 1;
        if (vector->y <= fishingGetWaterLevel)
            return 0;
        return 1;
    }

    // CFish::Draw(): a leaf (no calls).
    DC_FUNCTION(0x240c70, "Draw__5CFishFv", void, CFish_Draw, (Pointer<CFish> self))
    {
        if (self->kind < 0)
            return;
        if (self->useSecondModel)
        {
            self->secondModelVtable->draw(AddressOf(self, gapD0C[1348]));
            return;
        }
        self->firstModelVtable->draw(AddressOf(self, gap09C[4]));
    }

    // CFish::SetFoodPos(int, float *, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x240cd0, "SetFoodPos__5CFishFiPff", void, CFish_SetFoodPos, (Pointer<CFish> self, int foodKind, Pointer<Float> a2, Float foodRange))
    {
        self->foodKind = foodKind;
        sceVu0CopyVector(AddressOf(self, foodPosX), a2);
        self->foodRange = foodRange;
    }

    // CFish::SetAngleMode(): a leaf (no calls).
    DC_FUNCTION(0x240d20, "SetAngleMode__5CFishFv", void, CFish_SetAngleMode, (Pointer<CFish> self))
    {
        self->moveMode = 10;
        self->state = 10;
        self->targetSpeed = 0.0f;
    }

    // CFish::SetBattleMode(): a leaf (no calls).
    DC_FUNCTION(0x240d40, "SetBattleMode__5CFishFv", void, CFish_SetBattleMode, (Pointer<CFish> self))
    {
        self->moveMode = 11;
        self->state = 11;
    }

    // CFish::SetScale(): it calls nrnd.
    DC_FUNCTION(0x240d60, "SetScale__5CFishFv", void, CFish_SetScale, (Pointer<CFish> self))
    {
        Float nrnd2 = nrnd();
        self->size = self->minSize;
        if (nrnd2 < 0.0f)
            self->size += nrnd2 * (self->maxSize - self->minSize) / 8.0f;
        else
            self->size += nrnd2 * (self->maxSize - self->minSize) / 4.0f;
        Float size = 0.5f * self->minSize;
        if (self->size < size)
            self->size = size;
        Float maxSize = self->maxSize;
        if (self->size > maxSize)
            self->size = maxSize;
        self->secondModelScale = self->size / self->baseSize;
        self->firstModelScale = self->size / 25.0f;
    }

    // CFish::GetFP(): it calls fptosi.
    DC_FUNCTION(0x240e80, "GetFP__5CFishFv", int, CFish_GetFP, (Pointer<CFish> self))
    {
        Float size = self->size;
        Float minSize = self->minSize;
        Float f;
        if (size < minSize)
        {
            Float minFP = Float(self->minFP);
            f = minFP - 0.5f * (minFP * (minSize - size) / (minSize - 0.5f * minSize));
        }
        else
        {
            int minFP = self->minFP;
            f = Float(minFP) + Float(self->maxFP - minFP) * (size - minSize) / (self->maxSize - minSize);
        }
        return fptosi(f);
    }

    // CFish::SetMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x240f40, "SetMotion__5CFishFii", void, CFish_SetMotion, (Pointer<CFish> self, int firstModelMotionNo, int firstModelMotionFlags))
    {
        self->firstModelMotionNo = firstModelMotionNo;
        self->firstModelMotionFlags = firstModelMotionFlags;
        self->firstModelMotionOverride = 0xbf800000;
        self->secondModelMotionNo = firstModelMotionNo;
        self->secondModelMotionFlags = firstModelMotionFlags;
        self->secondModelMotionOverride = 0xbf800000;
    }

    // CFish::SetPosition(float *): a leaf (no calls).
    DC_FUNCTION(0x240f70, "SetPosition__5CFishFPf", void, CFish_SetPosition, (Pointer<CFish> self, Pointer<Float> a1))
    {
        self->firstModelVtable->setPositionPtr(AddressOf(self, gap09C[4]), a1);
        self->secondModelVtable->setPositionPtr(AddressOf(self, gapD0C[1348]), a1);
    }

    // CFish::GetPosition(float *): a leaf (no calls).
    DC_FUNCTION(0x240fd0, "GetPosition__5CFishFPf", void, CFish_GetPosition, (Pointer<CFish> self, Pointer<Float> out))
    {
        self->secondModelVtable->getPositionPtr(AddressOf(self, gapD0C[1348]), out);
    }

    // CFish::SetRotation(float *): a leaf (no calls).
    DC_FUNCTION(0x241000, "SetRotation__5CFishFPf", void, CFish_SetRotation, (Pointer<CFish> self, Pointer<Float> a1))
    {
        self->firstModelVtable->setRotationPtr(AddressOf(self, gap09C[4]), a1);
        self->secondModelVtable->setRotationPtr(AddressOf(self, gapD0C[1348]), a1);
    }

    // CFish::GetRotation(float *): a leaf (no calls).
    DC_FUNCTION(0x241060, "GetRotation__5CFishFPf", void, CFish_GetRotation, (Pointer<CFish> self, Pointer<Float> xyz))
    {
        self->secondModelVtable->getRotationPtr(AddressOf(self, gapD0C[1348]), xyz);
    }

    // CFish::SetReference(CFrame *): it calls CFrame::SetReference.
    DC_FUNCTION(0x241090, "SetReference__5CFishFP6CFrame", void, CFish_SetReference, (Pointer<CFish> self, Pointer<CFrame> parent))
    {
        Pointer<CFrame> firstModelFrame = self->firstModelFrame;
        if (firstModelFrame)
            CFrame_SetReference(firstModelFrame, parent);
        Pointer<CFrame> secondModelFrame = self->secondModelFrame;
        if (!secondModelFrame)
            return;
        CFrame_SetReference(secondModelFrame, parent);
    }

    // CFish::DeleteReference(): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x2410f0, "DeleteReference__5CFishFv", void, CFish_DeleteReference, (Pointer<CFish> self))
    {
        Pointer<CFrame> firstModelFrame = self->firstModelFrame;
        if (firstModelFrame)
            CFrame_DeleteReference(firstModelFrame);
        Pointer<CFrame> secondModelFrame = self->secondModelFrame;
        if (!secondModelFrame)
            return;
        CFrame_DeleteReference(secondModelFrame);
    }

    // CFish::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x241140, "Initialize__5CFishFv", void, CFish_Initialize, (Pointer<CFish> self))
    {
        self->kind = -1;
        self->state = -1;
        self->moveMode = -1;
        self->moveTimer = 0;
        self->stateTimer = 0;
        self->useSecondModel = 0;
        self->secondModelScale = 1.0f;
        self->size = 10.0f;
        self->firstModelScale = 1.0f;
        self->firstModelVtable->initialize(AddressOf(self, gap09C[4]));
        self->secondModelVtable->initialize(AddressOf(self, gapD0C[1348]));
        self->cpoly = 0;
        self->cpolyCount = 0;
        self->targetRotZ = 0.0f;
        self->targetRotY = 0.0f;
        self->targetRotX = 0.0f;
        self->targetSpeed = 0.0f;
        self->speed = 0.0f;
        self->foodRange = -1.0f;
    }

    // CFish::CFish(): it calls CObject::CObject, CTextureAnime::CTextureAnime, __construct_array, CFish::Initialize.
    DC_FUNCTION(0x1a8dc0, "__ct__5CFishFv", Pointer<CFish>, CFish_construct, (Pointer<CFish> self))
    {
        CObject_construct2(AddressOf(self, gap09C[4]), 1.0f);
        self->firstModelVtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, gap160[28]), 0, 0);
        game_construct_array(AddressOf(self, gap160[864]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gap160[1888]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gapD0C[148]), 0x156b60, 0, 48, 2);
        self->firstModelVtable->initialize(AddressOf(self, gap09C[4]));
        CObject_construct2(AddressOf(self, gapD0C[1348]), 1.0f);
        self->secondModelVtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, gap1310[28]), 0, 0);
        game_construct_array(AddressOf(self, gap1310[864]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gap1310[1888]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gap1EBC[148]), 0x156b60, 0, 48, 2);
        self->secondModelVtable->initialize(AddressOf(self, gapD0C[1348]));
        CFish_Initialize(self);
        return self;
    }
}
