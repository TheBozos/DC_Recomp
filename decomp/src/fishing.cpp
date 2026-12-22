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
        w.fishRodFrame = 0;
        w.fishEsaHook = 0;
        w.fishingBait = -1;
        CFrameVu1_Initialize(UkiFrameTop);
        CCharacter_Initialize(Rod);
        w.fishEsaArg = -99;
        w.fishingTextureGroup = -99;
        w.fishData = -99;
        w.fishingFish = nullptr;
        w.fishingFishCount = 0;
        w.fishingAngleFish = nullptr;
        w.fishingBattleFish = nullptr;
        w.fishPolys = 0;
        w.fishPolyCount = 0;
    }

    // void FishingBattleFish(int fish): none, or fish 0..5 when its state (+ 0x50) is 8: CFish::SetBattleMode.
    DC_FUNCTION(0x1a9650, "FishingBattleFish__Fi", void, FishingBattleFish, (int fish))
    {
        World &w = world();
        w.fishingBattleFish = nullptr;
        if (fish < 0)
            return;
        if (fish >= 6)
            return;
        Pointer<CFish> fish2(w.fishingFish.address + fish * 9232);
        if (fish2->state != 8)
            return;
        w.fishingBattleFish = fish2;
        CFish_SetBattleMode(fish2);
    }

    // void FishingBattleToAngleFish(uint *info, CDataAlloc2<1> *alloc): the battle fish (kept as the angled fish) back
    // to angling: with info, its model's virtual + 0xBC (from its + 0x12F0) reads it ("info..." 0x29B4B0, the count
    // gp - 0x6CA0's + 1); CFish::SetAngleMode; its + 0x5C 1.
    DC_FUNCTION(0x1a9710, "FishingBattleToAngleFish__FPUiP14CDataAlloc2<1>", void, FishingBattleToAngleFish, (int info, int alloc))
    {
        World &w = world();
        w.fishingAngleFish = w.fishingBattleFish;
        w.fishingBattleFish = nullptr;
        Pointer<CFish> fishingAngleFish = w.fishingAngleFish;
        if (!fishingAngleFish)
            return;
        if (info)
            callAt<void>(fishingAngleFish->secondModelVtable->loadPackData2, int(AddressOf(fishingAngleFish, gapD0C[1348]).address), info, int(0x29b4b0 /* "info.cfg" */), alloc, int(w.fishingTextureGroup + 1), alloc, 0);
        CFish_SetAngleMode(w.fishingAngleFish);
        w.fishingAngleFish->useSecondModel = 1;
    }

    // CFish *FishingGetBattleFish(): the battle fish.
    DC_FUNCTION(0x1a97a0, "FishingGetBattleFish__Fv", int, FishingGetBattleFish, ())
    {
        return world().fishingBattleFish.address;
    }

    // void FishingLoadEsa(int item, CFrame *hook, int arg): the bait held given back (EdGetItem(item, 1, -1)); the
    // hook's frame (fishEsaHook) and the argument (fishEsaArg) kept; the bait the item's place among the 13 (0 when
    // it is none of them).
    DC_FUNCTION(0x1a8f50, "FishingLoadEsa__FiP9CFrameVu1i", void, FishingLoadEsa, (int item, int hook, int arg))
    {
        World &w = world();
        int fishingBait = w.fishingBait;
        if (fishingBait >= 0)
            EdGetItem(esa_info[fishingBait * 2], 1, -1);
        w.fishEsaHook = hook;
        w.fishEsaArg = arg;
        w.fishingBait = 0;
        for (int i = 0; turn(i < 13); i++)
        {
            if (item == esa_info[i * 2])
            {
                w.fishingBait = i;
                return;
            }
        }
    }

    // void FishingDeleteEsa(): no hook frame, no bait.
    DC_FUNCTION(0x1a9010, "FishingDeleteEsa__Fv", void, FishingDeleteEsa, ())
    {
        World &w = world();
        w.fishEsaHook = 0;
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
            CFish_Initialize(w.fishingFish.address + n * 9232);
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
        Pointer<CFish> fish2(w.fishingFish.address + fish * 9232);
        if (fish2->state != 8)
            return;
        w.fishingAngleFish = fish2;
        CFish_SetAngleMode(fish2);
        Pointer<CFish>(w.fishingFish.address + fish * 9232)->useSecondModel = 1;
    }

    // int FishingGetAngleFishSize(int *size, int *fp): without an angled fish -1; else its size x 10 (fptosi of its
    // + 0x60), its FP and its kind (its first word).
    DC_FUNCTION(0x1a9830, "FishingGetAngleFishSize__FPiPi", int, FishingGetAngleFishSize, (int size, int fp))
    {
        World &w = world();
        Pointer<CFish> fishingAngleFish = w.fishingAngleFish;
        if (!fishingAngleFish)
            return -1;
        *Pointer<uint32_t>(size) = fptosi(10.0f * fishingAngleFish->size);
        *Pointer<uint32_t>(fp) = CFish_GetFP(w.fishingAngleFish);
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
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        GetHookPos(vector);
        vector->y -= 3.0f;
        if (!w.fishingFish)
            return;
        int fishingAngleFish = w.fishingAngleFish.address;
        if (fishingAngleFish)
        {
            CFish_Step(fishingAngleFish);
            return;
        }
        Float f2;
        int n;
        for (int i = 0; turn(i < 6); i++)
        {
            int fishingBait = w.fishingBait;
            bool c = fishingBait < 0;
            if (!c)
                c = !w.fishEsaHook;
            if (c)
            {
                f2 = 0.0f;
                uint32_t n2 = i;
                n = w.fishingFish.address + n2 * 9232;
                fishingBait = -1;
            }
            else
            {
                f2 = asFloat(esa_info[fishingBait * 2 + 1]);
                uint32_t n2 = i;
                n = w.fishingFish.address + n2 * 9232;
            }
            CFish_SetFoodPos(n, fishingBait, vector, f2);
            uint32_t n2 = i;
            CFish_Step(w.fishingFish.address + n2 * 9232);
        }
    }

    // void FishingDrawFish(): with fish, the fish's textures sent again (group gp - 0x6CA0, + 1 for the angled one):
    // the angled fish drawn alone, on the hook frame (fishHookFrame) at 0x26AF60's place and 0x26AF70's turn; else the
    // six, when fishDrawAll is set.
    DC_FUNCTION(0x1a9a80, "FishingDrawFish__Fv", void, FishingDrawFish, ())
    {
        Frame<0x40> frame;
        World &w = world();
        if (!w.fishingFish)
            return;
        if (w.fishingAngleFish)
        {
            int vif1Packet = GetVif1Packet();
            CTextureManager_ReloadTexture(TexManager, vif1Packet, w.fishingTextureGroup + 1);
            CFish_SetReference(w.fishingAngleFish, w.fishHookFrame);
            *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x26af60);
            *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x26af70);
            CFish_SetPosition(w.fishingAngleFish, frame + 0x20);
            CFish_SetRotation(w.fishingAngleFish, frame + 0x30);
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
            CFish_Draw(w.fishingFish.address + n * 9232);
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
        World &w = world();
        Quad quad = *Pointer<Quad>(box + 16);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(box);
        *Pointer<Quad>(frame + 0x30 + 16) = quad;
        if (!w.fishingFish)
            return;
        memcpy(fish_rect.address, frame + 0x30, 32);
        for (int i = 0; turn(i < w.fishingFishCount); i++)
        {
            *Pointer<uint32_t>(frame + 0x50) = (0.5f * (asFloat(*Pointer<uint32_t>(frame + 0x30)) + asFloat(*Pointer<uint32_t>(frame + 0x40)))).bits;
            *Pointer<uint32_t>(frame + 0x54) = (w.fishWaterLevel - 12.0f).bits;
            *Pointer<uint32_t>(frame + 0x58) = (0.5f * (asFloat(*Pointer<uint32_t>(frame + 0x38)) + asFloat(*Pointer<uint32_t>(frame + 0x48)))).bits;
            int n = i * 9232;
            CFish_SetPosition(w.fishingFish.address + n, frame + 0x50);
            CFish_SetCPoly(w.fishingFish.address + n, w.fishPolys, w.fishPolyCount);
        }
    }

    // int FishingFishStatus(int *which): of the six fish, the first hooked (8) or caught (11), else the first biting
    // (7), else -1; -1 without fish. which (when given) gets each fish's place as it is looked at.
    DC_FUNCTION(0x1a9570, "FishingFishStatus__FPi", int, FishingFishStatus, (int which))
    {
        World &w = world();
        if (!w.fishingFish)
            return -1;
        int n = -1;
        for (int i = 0; turn(i < 6); i++)
        {
            if (which)
                *Pointer<uint32_t>(which) = i;
            if (n == -1 && Pointer<CFish>(w.fishingFish.address + i * 9232)->state == 7)
                n = 7;
            int state = Pointer<CFish>(w.fishingFish.address + i * 9232)->state;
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
            return *Pointer<uint32_t>(w.fishingFish.address + i * 9232);
        if (i >= 6)
            return -1;
        return *Pointer<uint32_t>(w.fishingFish.address + i * 9232);
    }

    // void FishingInitFishStatus(): each of the six fish's status and target -1, its flag 0 (nothing without fish).
    DC_FUNCTION(0x1a98c0, "FishingInitFishStatus__Fv", void, FishingInitFishStatus, ())
    {
        World &w = world();
        if (!w.fishingFish)
            return;
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<CFish> fish(w.fishingFish.address + i * 9232);
            fish->state = -1;
            fish->moveMode = -1;
            fish->useSecondModel = 0;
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
        World &w = world();
        if (w.fishMenu.loaded)
            return;
        if (ReadBGSync())
            return;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int i = 0x292a60;
        int i2 = frame + 0x20;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int textureBlock = w.fishMenu.textureBlock;
        *Pointer<uint32_t>(frame + 0x24) = textureBlock;
        *Pointer<uint32_t>(frame + 0x30) = textureBlock;
        *Pointer<uint32_t>(frame + 0x2c) = GetPackFile2(readBGFile->data, 0x29d428 /* "fishing.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.fishMenu.textureBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x20);
        w.fishRecordTexture = CTextureManager_GetTexture2(TexManager, 0x29d438 /* "fishbrd" */, -1);
        w.weaponIconTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29d1b0 /* "wepicon" */, -1));
        w.itemIconTexture = CTextureManager_GetTexture2(TexManager, 0x29d1b8 /* "itemicon" */, -1);
        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29d440 /* "fishmes.bin" */, 0));
        commonMenuMes2().mesId = -1;
        ClsMes_Preset(AtoraNameMes, 1);
        for (int i4 = 0; turn(i4 < 5); i4++)
        {
            uint32_t exchangeItemList = GetExchangeItemList(i4);
            AtoraNameMes->textVars[i4] = *Pointer<int16_t>(exchangeItemList) + 100;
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
    DC_FUNCTION(0x1a87e0, "FishingLoad__FP14CDataAlloc2<1>i", void, FishingLoad, (int a0, int spot))
    {
        Frame<0x90> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x30);
        World &w = world();
        LoadFile(0x29b470 /* "chara/fishing.pak" */, w.readBuffer, 0);
        w.fishData = spot;
        w.fishHookFrame = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29b488 /* "hari.mds" */, 0), a0, 0, 0, 0);
        w.fishRodFrame = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29b498 /* "uki.mds" */, 0), a0, 0, 0, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->ownLight = 1;
        int fishRodFrame = w.fishRodFrame;
        if (fishRodFrame)
            CFrame_SetAttr(fishRodFrame, frameAttributes, 1, 512);
        w.fishPolys = CDataAlloc2_1_Alloc(a0, 6144);
        w.fishPolyCount = 0;
        SndSPSeLoad(47);
    }

    // void FishingSetWaterLevel(float, float): the water levels, the ground the same.
    DC_FUNCTION(0x1a9190, "FishingSetWaterLevel__Fff", void, FishingSetWaterLevel, (Float a0, Float a1))
    {
        World &w = world();
        w.fishWaterLevel = a0;
        w.fishWaterLevel2 = a1.bits;
        FishingSetGroundLevel(a1, a1);
    }

    // void FishingSetGroundLevel(float, float): the ground levels under the water.
    DC_FUNCTION(0x1a91c0, "FishingSetGroundLevel__Fff", void, FishingSetGroundLevel, (Float a0, Float a1))
    {
        World &w = world();
        w.fishGroundLevel = a0;
        w.fishGroundLevel2 = a1;
    }

    // void FishingSetCPoly(CCPoly *, int): the spot's collision polygons set.
    DC_FUNCTION(0x1a91e0, "FishingSetCPoly__FP6CCPolyi", void, FishingSetCPoly, (int a0, int a1))
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= a1)
            {
                w.fishPolyCount = a1;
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
    DC_FUNCTION(0x1aa340, "FishLineStep__FPfPf", void, FishLineStep, (int a0, int a1))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        Pointer<FVector> vector5(frame + 0xd0);
        World &w = world();
        if (w.fishPolys)
        {
            sceVu0CopyVector(vector.address, 0x1d55fa0);
            sceVu0CopyVector(vector2.address, 0x1d55fa0);
            vector->y += 40.0f;
            vector2->y -= 40.0f;
            int hit = CheckHit(w.fishPolys, w.fishPolyCount, vector, vector2, frame + 0xc0, 1, 0);
            if (hit >= 0)
            {
                sceVu0Normalize(vector5.address, w.fishPolys + hit * 80 + 48);
                Float y4 = vector5->y;
                if (y4 < 0.0f)
                    y4 = -y4;
                if (y4 > 0.2f)
                    w.fishGroundLevel2 = 0.2f + asFloat(*Pointer<uint32_t>(frame + 0xc4));
            }
            sceVu0CopyVector(vector3.address, 0x1d55f50);
            sceVu0CopyVector(vector4.address, 0x1d55f50);
            vector3->y += 40.0f;
            vector4->y -= 40.0f;
            int hit2 = CheckHit(w.fishPolys, w.fishPolyCount, vector3, vector4, frame + 0xc0, 1, 0);
            if (hit2 >= 0)
            {
                sceVu0Normalize(vector5.address, w.fishPolys + hit2 * 80 + 48);
                Float y4 = vector5->y;
                if (y4 < 0.0f)
                    y4 = -y4;
                if (y4 > 0.2f)
                    w.fishGroundLevel = 1.0f + asFloat(*Pointer<uint32_t>(frame + 0xc4));
            }
        }
        Float fishGroundLevel = w.fishGroundLevel;
        Float fishGroundLevel2 = w.fishGroundLevel2;
        if (fishGroundLevel < fishGroundLevel2)
            w.fishLineHit = fishGroundLevel.bits;
        else
            w.fishLineHit = fishGroundLevel2.bits;
        Float fishWaterLevel = w.fishWaterLevel;
        sceVu0CopyVector(rod_top.address, a0);
        rodTop().w = 1.0f;
        fishhook().w = 1.0f;
        for (int i = 0; turn(i < 24); i++)
        {
            g_velo[i].y += -0.1f;
            g_velo[i].w = 0.0f;
            int n = AddressOf(point, points[i]).address;
            sceVu0AddVector(n, n, (g_velo + i).address);
        }
        Float fishPull = asFloat(w.fishPull);
        fishLinePoints().points[23].y += fishPull;
        for (int i = 0; turn(i < 3); i++)
        {
            hookv[i].y += -0.1f + fishPull;
            hookv[i].w = 0.0f;
            int n = AddressOf(g_hookp, points[i]).address;
            sceVu0AddVector(n, n, (hookv + i).address);
        }
        for (int i = 0; turn(i < 4); i++)
        {
            ukiv[i].y += -0.1f + fishPull;
            ukiv[i].w = 0.0f;
            int n = AddressOf(g_ukip, points[i]).address;
            sceVu0AddVector(n, n, (ukiv + i).address);
        }
        for (int i = 0; turn(i < 16); i++)
        {
            sceVu0CopyVector(point.address, rod_top.address);
            sceVu0CopyVector(old_p.address, rod_top.address);
            for (int i2 = 1; turn(i2 < 24); i2++)
            {
                Float f2 = 0.5f;
                if (i2 == 23)
                    f2 = 0.9f;
                int n = AddressOf(point, points[i2 - 1]).address;
                int n2 = AddressOf(point, points[i2]).address;
                sceVu0SubVector(frame + 0xe0, n, n2);
                Float distVector = DistVector(frame + 0xe0);
                Float f3 = distVector - asFloat(*distp);
                sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, (1.0f - f2) * f3 / distVector);
                sceVu0ScaleVector(frame + 0x100, frame + 0xe0, f2 * f3 / distVector);
                sceVu0SubVector(n, n, frame + 0xf0);
                sceVu0AddVector(n2, n2, frame + 0x100);
            }
            sceVu0CopyVector(g_hookp.address, 0x1d55fa0);
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                sceVu0SubVector(frame + 0xe0, AddressOf(g_hookp, points[hook_link[i2].a]).address, AddressOf(g_hookp, points[hook_link[i2].b]).address);
                Float distVector = DistVector(frame + 0xe0);
                sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, 0.5f * (distVector - Element(FishLinkLengths, lengths, (hook_dist + i2 * 4).address)) / distVector);
                int n = AddressOf(g_hookp, points[hook_link[i2].a]).address;
                sceVu0SubVector(n, n, frame + 0xf0);
                int n2 = AddressOf(g_hookp, points[hook_link[i2].b]).address;
                sceVu0AddVector(n2, n2, frame + 0xf0);
            }
            sceVu0SubVector(frame + 0xe0, 0x1d55f50, g_ukip.address);
            Float distVector = DistVector(frame + 0xe0);
            sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, distVector * 0.8f / distVector);
            sceVu0ScaleVector(frame + 0x100, frame + 0xe0, distVector * 0.2f / distVector);
            sceVu0SubVector(0x1d55f50, 0x1d55f50, frame + 0xf0);
            sceVu0AddVector(g_ukip.address, g_ukip.address, frame + 0x100);
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                sceVu0SubVector(frame + 0xe0, AddressOf(g_ukip, points[uki_link[i2].a]).address, AddressOf(g_ukip, points[uki_link[i2].b]).address);
                Float distVector2 = DistVector(frame + 0xe0);
                sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, 0.5f * (distVector2 - uki_dist->lengths[i2]) / distVector2);
                int n = AddressOf(g_ukip, points[uki_link[i2].a]).address;
                sceVu0SubVector(n, n, frame + 0xf0);
                int n2 = AddressOf(g_ukip, points[uki_link[i2].b]).address;
                sceVu0AddVector(n2, n2, frame + 0xf0);
            }
            if (w.fishHook)
            {
                sceVu0CopyVector(0x1d55fa0, g_fishhook.address);
                sceVu0CopyVector(g_hookp.address, g_fishhook.address);
            }
            if (w.fishUki)
            {
                sceVu0CopyVector(0x1d55f50, uki.address);
                sceVu0CopyVector(g_ukip.address, uki.address);
            }
        }
        for (int i = 0; turn(i < 24); i++)
        {
            int n = AddressOf(point, points[i]).address;
            int n2 = (old_p + i).address;
            sceVu0SubVector((g_velo + i).address, n, n2);
            if (i != 23)
                sceVu0ScaleVector((g_velo + i).address, (g_velo + i).address, 0.96f);
            else
                sceVu0ScaleVector((g_velo + i).address, (g_velo + i).address, 0.999f);
            Float fishLineHit = asFloat(w.fishLineHit);
            if (point->points[i].y < fishLineHit)
            {
                point->points[i].y = fishLineHit;
                g_velo[i].x *= 0.4f;
                g_velo[i].y *= -0.4f;
                g_velo[i].z *= 0.4f;
            }
            if (point->points[i].y < fishWaterLevel)
            {
                sceVu0ScaleVector((g_velo + i).address, (g_velo + i).address, 0.4f);
                if (i < 19)
                    g_velo[i].y += 0.1f;
            }
            sceVu0CopyVector(n2, n);
        }
        for (int i = 0; turn(i < 3); i++)
        {
            int n = AddressOf(g_hookp, points[i]).address;
            int n2 = (hookop + i).address;
            sceVu0SubVector((hookv + i).address, n, n2);
            Float fishGroundLevel22 = w.fishGroundLevel2;
            if (g_hookp->points[i].y < fishGroundLevel22)
            {
                g_hookp->points[i].y = fishGroundLevel22;
                hookv[i].x *= 0.8f;
                hookv[i].y *= -0.6f;
                hookv[i].z *= 0.8f;
            }
            sceVu0CopyVector(n2, n);
            sceVu0ScaleVector((hookv + i).address, (hookv + i).address, 0.99f);
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int n = AddressOf(g_ukip, points[i]).address;
            int n2 = (ukiop + i).address;
            sceVu0SubVector((ukiv + i).address, n, n2);
            Float fishGroundLevel3 = w.fishGroundLevel;
            if (g_ukip->points[i].y < fishGroundLevel3)
            {
                g_ukip->points[i].y = fishGroundLevel3;
                ukiv[i].x *= 0.6f;
                ukiv[i].y *= -0.8f;
                ukiv[i].z *= 0.6f;
            }
            if (i && g_ukip->points[i].y < fishWaterLevel && ukip().points[0].y < fishWaterLevel)
            {
                sceVu0ScaleVector((ukiv + i).address, (ukiv + i).address, 0.6f);
                ukiv[i].y += 0.3f;
            }
            Float y4 = ukip().points[0].y;
            if (y4 < fishWaterLevel)
            {
                Float y5 = g_ukip->points[i].y;
                if (y5 >= fishWaterLevel)
                {
                    Float f2 = y4 - y5;
                    Float f3 = f2;
                    if (f2 < 0.0f)
                        f3 = -f2;
                    ukiv[i].x *= 0.6f;
                    ukiv[i].z *= 0.6f;
                    if (f2 < 0.0f)
                        f2 = -f2;
                    if (f2 > 0.001f)
                        ukiv[i].y += 0.3f * (fishWaterLevel - y4) / f3;
                }
            }
            Float y5 = g_ukip->points[i].y;
            if (y5 < fishWaterLevel && y4 >= fishWaterLevel)
            {
                Float f2 = y5 - y4;
                if (f2 < 0.0f)
                    f2 = -f2;
                Float f3 = y4 - y5;
                if (f3 < 0.0f)
                    f3 = -f3;
                if (f3 > 0.001f)
                    ukiv[i].y += 0.3f * (fishWaterLevel - y5) / f2;
            }
            sceVu0CopyVector(n2, n);
            sceVu0ScaleVector((ukiv + i).address, (ukiv + i).address, 0.999f);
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
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xe0);
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, w.fishData);
        int n = 0;
        for (int i = 0; turn(i < 24); i++)
        {
            int mGRotTransPers = MGRotTransPers(frame + 0x70, AddressOf(point, points[i]), 0);
            int n2 = 1;
            if (point->points[i].y <= w.fishWaterLevel)
                n2 = 0;
            int n3 = n2 & 255;
            int n4 = 4;
            if (!mGRotTransPers || !n)
                n4 = 12;
            if (a0)
            {
                if (!n3)
                    n4 = 12;
            }
            else if (n3 || !w.fishDrawAll)
                n4 = 12;
            portSite(0x1ab290, {{19, uint32_t(i)}, {5, uint32_t(n4)}, {3, uint32_t(frame + 0x70)}});
            n = mGRotTransPers;
        }
        int n2 = 1;
        VectorMax3(vector3, g_ukip, AddressOf(g_ukip, points[1]), AddressOf(g_ukip, points[2]), AddressOf(g_ukip, points[3]));
        if (a0)
        {
            if (vector3->y < w.fishWaterLevel)
                n2 = 0;
        }
        else if (vector3->y > w.fishWaterLevel || !w.fishDrawAll)
            n2 = 0;
        if (w.fishRodFrame && n2)
        {
            sceVu0AddVector(frame + 0x80, 0x1d56360, 0x1d56370);
            sceVu0AddVector(frame + 0x80, frame + 0x80, 0x1d56380);
            sceVu0ScaleVector(frame + 0x80, frame + 0x80, 0.333333f);
            sceVu0SubVector(frame + 0x90, g_ukip.address, frame + 0x80);
            sceVu0Normalize(vector.address, frame + 0x90);
            vector->w = 0.0f;
            sceVu0SubVector(frame + 0x90, frame + 0x80, 0x1d56360);
            sceVu0Normalize(vector2.address, frame + 0x90);
            sceVu0OuterProduct(matrix.address, vector.address, vector2.address);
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
        int n3 = 1;
        VectorMax2(frame + 0xf0, g_hookp, AddressOf(g_hookp, points[1]), AddressOf(g_hookp, points[2]));
        if (a0)
        {
            if (asFloat(*Pointer<uint32_t>(frame + 0xf4)) < w.fishWaterLevel)
                n3 = 0;
        }
        else if (asFloat(*Pointer<uint32_t>(frame + 0xf4)) > w.fishWaterLevel || !w.fishDrawAll)
            n3 = 0;
        if (!w.fishHookFrame)
            return;
        if (!n3)
            return;
        sceVu0AddVector(frame + 0x80, 0x1d562c0, 0x1d562d0);
        sceVu0ScaleVector(frame + 0x80, frame + 0x80, 0.5f);
        sceVu0SubVector(frame + 0x90, g_hookp.address, frame + 0x80);
        sceVu0Normalize(vector.address, frame + 0x90);
        vector->w = 0.0f;
        sceVu0SubVector(frame + 0x80, 0x1d562c0, g_hookp.address);
        sceVu0SubVector(frame + 0x90, 0x1d562d0, g_hookp.address);
        sceVu0OuterProduct(vector2.address, frame + 0x80, frame + 0x90);
        sceVu0Normalize(vector2.address, vector2.address);
        vector2->w = 0.0f;
        sceVu0OuterProduct(matrix.address, vector.address, vector2.address);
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
        sceVu0AddVector(frame + 0x100, g_hookp.address, 0x1d562c0);
        sceVu0AddVector(frame + 0x100, frame + 0x100, 0x1d562d0);
        sceVu0ScaleVector(frame + 0x100, frame + 0x100, 0.3333f);
        CFrame_SetTransMatrix(w.fishEsaHook, matrix);
        CFrame_SetPosition(w.fishEsaHook, frame + 0x100);
        CTextureManager_ReloadTexture(TexManager, 0, w.fishEsaArg);
        MGDraw(w.fishEsaHook);
    }

    // void FishLineInit(float *): the fishing line's points set from the rod's tip, its hook and float.
    DC_FUNCTION(0x1a9bf0, "FishLineInit__FPf", void, FishLineInit, (int a0))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        World &w = world();
        w.fishUki = 0;
        w.fishHook = 0;
        w.fishPull = 0;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26afd0);
        sceVu0CopyVector(rod_top.address, a0);
        sceVu0CopyVector(vector.address, a0);
        vector->w = 1.0f;
        for (int i = 0; turn(i < 24); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + point.address, vector.address);
            sceVu0CopyVector(n + old_p.address, vector.address);
            sceVu0CopyVector(n + g_velo.address, frame + 0x40);
            vector->y -= asFloat(*distp);
        }
        for (int i = 0; turn(i < 3); i++)
            sceVu0CopyVector(AddressOf(g_hookp, points[i]).address, 0x1d55fa0);
        for (int i = 1; turn(i < 3); i++)
            g_hookp->points[i].y -= 2.0f;
        hookp().points[1].x -= 1.0f;
        hookp().points[2].x += 1.0f;
        for (int i = 0; turn(i < 3); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + hookop.address, n + g_hookp.address);
            sceVu0CopyVector(n + hookv.address, frame + 0x40);
        }
        for (int i = 0; turn(i < 3); i++)
            Element(FishLinkLengths, lengths, (hook_dist + i * 4).address) = DistVector2(AddressOf(g_hookp, points[hook_link[i].a]), AddressOf(g_hookp, points[hook_link[i].b]));
        for (int i = 0; turn(i < 4); i++)
            sceVu0CopyVector(AddressOf(g_ukip, points[i]).address, 0x1d55f50);
        for (int i = 1; turn(i < 4); i++)
            g_ukip->points[i].y -= 0.866f;
        ukip().points[1].z += 1.005f;
        ukip().points[2].x += 0.866f;
        ukip().points[2].z -= 0.5f;
        ukip().points[3].x -= 0.866f;
        ukip().points[3].z -= 0.5f;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + ukiop.address, n + g_ukip.address);
            sceVu0CopyVector(n + ukiv.address, frame + 0x40);
        }
        for (int i = 0; turn(i < 6); i++)
            uki_dist->lengths[i] = DistVector2(AddressOf(g_ukip, points[uki_link[i].a]), AddressOf(g_ukip, points[uki_link[i].b]));
    }

    // void FishLineSetUki(float *, float): the line's float (fishUki) placed.
    DC_FUNCTION(0x1aa030, "FishLineSetUki__FPff", void, FishLineSetUki, (int a0, Float a1))
    {
        Frame<0x30> frame;
        World &w = world();
        if (a1 < 0.0f)
        {
            w.fishUki = 0;
            return;
        }
        sceVu0SubVector(frame + 0x20, a0, g_ukip.address);
        sceVu0ScaleVector(frame + 0x20, frame + 0x20, a1);
        sceVu0AddVector(uki.address, g_ukip.address, frame + 0x20);
        w.fishUki = 1;
    }

    // void FishLineSetHook(float *, float): the line's hook (fishHook) placed.
    DC_FUNCTION(0x1aa0d0, "FishLineSetHook__FPff", void, FishLineSetHook, (int a0, Float a1))
    {
        Frame<0x30> frame;
        World &w = world();
        if (a1 < 0.0f)
        {
            w.fishHook = 0;
            return;
        }
        sceVu0SubVector(frame + 0x20, a0, g_hookp.address);
        sceVu0ScaleVector(frame + 0x20, frame + 0x20, a1);
        sceVu0AddVector(g_fishhook.address, g_hookp.address, frame + 0x20);
        w.fishHook = 1;
    }

    // void FishPullHook(float): the hook pulled (fishPull).
    DC_FUNCTION(0x1aa170, "FishPullHook__Ff", void, FishPullHook, (Float a0))
    {
        world().fishPull = a0.bits;
    }

    // void FishImageIconDraw(int, int, int, int): a fish's icon drawn.
    DC_FUNCTION(0x1f2420, "FishImageIconDraw__Fiiii", void, FishImageIconDraw, (int a0, int a1, int a2, int a3))
    {
        Frame<0x30> frame;
        Pointer<IntRect> intRect(frame + 0x10);
        Pointer<IntRect> intRect2(frame + 0x20);
        intRect2->x = 0;
        intRect2->y = 208;
        intRect2->w = a2;
        intRect2->h = 40;
        intRect->x = a0;
        intRect->y = a1;
        intRect->w = a2;
        intRect->h = 40;
        DrawMenu2DSprite(world().fishRecordTexture, intRect, intRect2, a3);
    }

    // void FishExchangeItemDraw(int, int, int): the fish points' exchange items drawn.
    DC_FUNCTION(0x1f2480, "FishExchangeItemDraw__Fiii", void, FishExchangeItemDraw, (int a0, int a1, int a2))
    {
        Frame<0x170> frame;
        Pointer<FishExchangeItemDrawFrame> fishExchangeItemDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        Pointer<IntRect> intRect4(frame + 0xe0);
        Pointer<IntRect> intRect5(frame + 0xf0);
        Pointer<IntRect> intRect6(frame + 0x100);
        Pointer<IntRect> intRect7(frame + 0x110);
        Pointer<IntRect> intRect8(frame + 0x120);
        Pointer<IntRect> intRect9(frame + 0x130);
        Pointer<IntRect> intRect10(frame + 0x140);
        World &w = world();
        MenuTextureReload(w.fishMenu.textureBlock);
        int alreadyGetMardanWeapon = AlreadyGetMardanWeapon();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int partySize = dngStatus->partySize;
        if (partySize <= 0)
            partySize = 1;
        int i = partySize + 25;
        if (alreadyGetMardanWeapon == 1)
            i++;
        intRect5->x = 0;
        intRect5->y = 0;
        intRect5->w = 352;
        intRect5->h = 208;
        intRect4->x = a0;
        intRect4->y = a1;
        intRect4->w = 352;
        intRect4->h = 208;
        DrawMenu2DSprite(w.fishRecordTexture, intRect4, intRect5, a2);
        Float f2 = Float(i);
        int n = a0 + 324;
        int fptosi2 = fptosi(Float(a1 + 40) + Float(w.fishMenu.half18) * (126.0f / f2));
        Float f3 = Float(630) / f2 - 8.0f;
        intRect->x = 240;
        intRect->y = 208;
        intRect->w = 8;
        intRect->h = 4;
        intRect6->x = n;
        intRect6->y = fptosi2;
        intRect6->w = 8;
        intRect6->h = 4;
        DrawMenu2DSprite(w.fishRecordTexture, intRect6, intRect, a2);
        intRect->y += 4;
        intRect7->x = n;
        intRect7->y = fptosi2 + 4;
        intRect7->w = 8;
        intRect7->h = fptosi(f3);
        DrawMenu2DSprite(w.fishRecordTexture, intRect7, intRect, a2);
        intRect->y += 4;
        intRect8->x = n;
        intRect8->y = fptosi(Float(fptosi2 + 4) + f3);
        intRect8->w = 8;
        intRect8->h = 4;
        DrawMenu2DSprite(w.fishRecordTexture, intRect8, intRect, a2);
        int n2 = a0 + 22;
        int i2 = a1 + 20;
        int i3 = 0;
        while (turn(i3 < 5))
        {
            Pointer<FishExchangeItem> exchangeItemList(GetExchangeItemList(w.fishMenu.half18 + i3));
            if (alreadyGetMardanWeapon == 1 && i3 == 4 && w.fishMenu.half18 + 4 == i)
                exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(32));
            DrawIconParts(exchangeItemList->item, n2, i2, a1, a1 + 206, a2, 0);
            intRect10->x = 480;
            intRect10->y = 236;
            intRect10->w = 32;
            intRect10->h = 20;
            intRect9->x = n2 + 260;
            intRect9->y = i2 + 8;
            intRect9->w = 32;
            intRect9->h = 20;
            DrawMenu2DSprite(w.fishRecordTexture, intRect9, intRect10, a2);
            *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x292a90);
            DrawMenuNumber(exchangeItemList->points, n2 + 262, i2 + 6, w.fishRecordTexture, frame + 0xb0, 1, a2);
            if (i3 >= 0 && i3 < 10)
            {
                AtoraNameMes->lines[i3].x = n2 + 36;
                AtoraNameMes->lines[i3].y = i2 + 4;
            }
            i3++;
            i2 += 34;
        }
        int n3 = w.fishMenu.half14 - w.fishMenu.half18;
        int n4 = a1 + 20 + n3 * 34;
        int n5 = n2 - 28;
        if (w.fishMenu.half16 == 4)
        {
            n5 = 242;
            n4 = (w.fishMenu.half12 << 5) + 258;
        }
        int fptosi3 = fptosi(Float(n4 - w.fishMenu.word0C) / 4.0f);
        w.fishMenu.word0C += fptosi3;
        if (abs(w.fishMenu.word0C - n4) < 2)
            w.fishMenu.word0C = n4;
        int word0C = w.fishMenu.word0C;
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpWinLangOffset(frame + 0x158, frame + 0x15c, frame + 0x164, frame + 0x160);
        int fptosi4 = fptosi(fishExchangeItemDrawFrame->helpX);
        int fptosi5 = fptosi(fishExchangeItemDrawFrame->helpY);
        MenuHelpWinDraw(fptosi4, fptosi5, fishExchangeItemDrawFrame->helpW, fishExchangeItemDrawFrame->helpH, 128);
        GetMainMenuRightHelpMsgLangOffset(frame + 0x168, frame + 0x16c);
        commonMenuMes2().alpha = a2;
        commonMenuMes2().x = fptosi(fishExchangeItemDrawFrame->helpX + Float(fishExchangeItemDrawFrame->msgX));
        commonMenuMes2().y = fptosi(fishExchangeItemDrawFrame->helpY + Float(fishExchangeItemDrawFrame->msgY));
        ClsMes_Step(CommonMenuMes2);
        ClsMes_DrawMesWin(CommonMenuMes2);
        atoraNameMes().alpha = a2;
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
        commonMenuMes3().alpha = a2;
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
                intRect2->x = 272;
                intRect2->y = 258;
                intRect2->w = 96;
                intRect2->h = 31;
                intRect3->x = 416;
                intRect3->y = 0;
                intRect3->w = 96;
                intRect3->h = 32;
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
        DrawMenuObjectVibe(n5, word0C, 1, 64);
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
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int i = 0x292ac0;
        int i2 = textureFileEntry.address;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int textureBlock = w.fishRecord.textureBlock;
        textureFileEntry->slot = textureBlock;
        textureFileEntry2->slot = textureBlock;
        textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29d478 /* "fishrec.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.fishRecord.textureBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.fishRecordTexture = CTextureManager_GetTexture2(TexManager, 0x29d488 /* "fprecbrd" */, -1);
        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29d440 /* "fishmes.bin" */, 0));
        commonMenuMes2().mesId = -1;
        atoraNameMes().mesId = -1;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 5)
            {
                ClsMes_MakeMesWin(AtoraNameMes, 200);
                w.fishRecord.alpha = 126;
                w.fishRecord.texturesEntered = 1;
                return;
            }
            loopTurned();
            Pointer<SaveFishRank> fishingRankData(GetFishingRankData(w.fishRecord.row + i4));
            if (fishingRankData)
                AtoraNameMes->textVars[i4] = GetFishMsgNo(fishingRankData->fish);
            else
                AtoraNameMes->textVars[i4] = 0;
            i4++;
        }
    }

    // void FishRecordViewBoard(int, int, int): the fish record board drawn.
    DC_FUNCTION(0x1f35f0, "FishRecordViewBoard__Fiii", void, FishRecordViewBoard, (int a0, int a1, int a2))
    {
        Frame<0x1a0> frame;
        Pointer<FishRecordViewBoardFrame> fishRecordViewBoardFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<ScreenRect> screenRect(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        Pointer<IntRect> intRect4(frame + 0xe0);
        Pointer<IntRect> intRect5(frame + 0xf0);
        Pointer<IntRect> intRect6(frame + 0x100);
        Pointer<IntRect> intRect7(frame + 0x110);
        Pointer<IntRect> intRect8(frame + 0x120);
        Pointer<IntRect> intRect9(frame + 0x130);
        Pointer<IntRect> intRect10(frame + 0x140);
        Pointer<IntRect> intRect11(frame + 0x150);
        Pointer<IntRect> intRect12(frame + 0x160);
        Pointer<IntRect> intRect13(frame + 0x170);
        Pointer<IntRect> intRect14(frame + 0x180);
        World &w = world();
        MenuTextureReload(w.fishMenu.textureBlock);
        intRect5->x = 0;
        intRect5->y = 0;
        intRect5->w = 352;
        intRect5->h = 208;
        intRect4->x = a0;
        intRect4->y = a1;
        intRect4->w = 352;
        intRect4->h = 208;
        DrawMenu2DSprite(w.fishRecordTexture, intRect4, intRect5, a2);
        int n = a1 - 14;
        int i = a0 + 16;
        intRect->x = 352;
        intRect->y = 26;
        intRect->w = 68;
        intRect->h = 28;
        Float xStep2 = asFloat(fishRecordXSteps().xStep2);
        *Pointer<uint64_t>(frame + 0x190) = *Pointer<uint64_t>(0x292ae8 /* "T" */);
        fishRecordViewBoardFrame->xSteps[2] = xStep2.bits;
        int i2 = 0;
        while (turn(i2 < 3))
        {
            if (i2 == 2)
                intRect->w = 116;
            intRect6->x = i;
            intRect6->y = n;
            intRect6->w = intRect->w;
            intRect6->h = intRect->h - 1;
            DrawMenu2DSprite(w.fishRecordTexture, intRect6, intRect, a2);
            i += fishRecordViewBoardFrame->xSteps[i2];
            i2++;
            intRect->y += intRect->h;
        }
        int n2 = a0 + 324;
        int fptosi2 = fptosi(Float(a1 + 42) + 6.3f * Float(w.fishRecord.row));
        intRect2->x = 272;
        intRect2->y = 208;
        intRect2->w = 8;
        intRect2->h = 4;
        intRect7->x = n2;
        intRect7->y = fptosi2;
        intRect7->w = 8;
        intRect7->h = 4;
        DrawMenu2DSprite(w.fishRecordTexture, intRect7, intRect2, a2);
        intRect2->y += 4;
        intRect8->x = n2;
        intRect8->y = fptosi2 + 4;
        intRect8->w = 8;
        intRect8->h = fptosi(23.5f);
        DrawMenu2DSprite(w.fishRecordTexture, intRect8, intRect2, a2);
        intRect2->y += 4;
        intRect9->x = n2;
        intRect9->y = fptosi(Float(fptosi2 + 4) + 23.5f);
        intRect9->w = 8;
        intRect9->h = 4;
        DrawMenu2DSprite(w.fishRecordTexture, intRect9, intRect2, a2);
        int n3 = a0 + 18;
        int i3 = a1 + 6;
        int i4 = 0;
        while (turn(i4 < 5))
        {
            int n4 = w.fishRecord.row + i4;
            Pointer<SaveFishRank> fishingRankData(GetFishingRankData(n4));
            *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x292b00);
            int column = w.fishRecord.column;
            if (n4 == column)
                screenRect->y += screenRect->height;
            intRect3->x = 352;
            intRect3->y = 0;
            intRect3->w = 32;
            intRect3->h = 27;
            int n5 = n3 + 16;
            if (n4)
            {
                intRect3->x += 32;
                if (n4 == column)
                    intRect3->x += 32;
            }
            intRect10->x = n5;
            intRect10->y = i3 + 20;
            intRect10->w = intRect3->w;
            intRect10->h = intRect3->h - 1;
            DrawMenu2DSprite(w.fishRecordTexture, intRect10, intRect3, a2);
            int i5 = n5 + 20;
            if (GetNumberKeta(n4 + 1) >= 2)
                i5 += int(screenRect->width) >> 1;
            DrawMenuNumber(n4 + 1, i5, i3 + 24, w.fishRecordTexture, screenRect, 1, a2);
            int fptosi3 = 0;
            if (fishingRankData)
                fptosi3 = fptosi(fishingRankData->size);
            if (fptosi3 > 0)
            {
                DrawMenuNumber(fptosi3, n3 + 254, i3 + 24, w.fishRecordTexture, screenRect, 1, a2);
                int height = screenRect->height;
                int width = screenRect->width;
                int n6 = width << 1;
                int y4 = screenRect->y;
                intRect12->x = screenRect->x + width * 10;
                intRect12->y = y4;
                intRect12->w = n6;
                intRect12->h = height;
                intRect11->x = n3 + 254;
                intRect11->y = i3 + 22;
                intRect11->w = n6;
                intRect11->h = height;
                DrawMenu2DSprite(w.fishRecordTexture, intRect11, intRect12, a2);
                if (i4 >= 0 && i4 < 10)
                {
                    AtoraNameMes->lines[i4].x = n3 + 62;
                    AtoraNameMes->lines[i4].y = i3 + 20;
                }
            }
            i4++;
            i3 += 34;
        }
        if (GetMardanGareyanFlag())
        {
            intRect14->x = 472;
            intRect14->y = 180;
            intRect14->w = 40;
            intRect14->h = 40;
            intRect13->x = a0 + 308;
            intRect13->y = a1 + 182;
            intRect13->w = 40;
            intRect13->h = 40;
            DrawMenu2DSprite(w.fishRecordTexture, intRect13, intRect14, a2);
        }
        int n4 = w.fishRecord.column - w.fishRecord.row;
        int n5 = a1 + 20 + n4 * 34;
        int n6 = a0 - 6;
        int fptosi3 = fptosi(Float(n5 - w.fishRecord.alpha) / 4.0f);
        w.fishRecord.alpha += fptosi3;
        if (abs(w.fishRecord.alpha - n5) < 2)
            w.fishRecord.alpha = n5;
        int alpha = w.fishRecord.alpha;
        MenuTextureReload(commonMenuMes2().fontTexture);
        atoraNameMes().alpha = a2;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        DrawMenuObjectVibe(n6, alpha, 1, 64);
    }

    // void LoadFish(CFish *, int, int, CDataAlloc2<1> *, int): a fish loaded (its model and motions).
    DC_FUNCTION(0x2411e0, "LoadFish__FP5CFishiiP14CDataAlloc2<1>i", void, LoadFish, (Pointer<CFish> a0, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        if (a1 < 0)
            return;
        if (a1 >= 18)
            return;
        LoadFile(0x29fc98 /* "chara/f00s.chr" */, w.readBuffer, 0);
        CFish_Initialize(a0);
        callAt<void>(a0->firstModelVtable->loadPackData3, int(AddressOf(a0, gap09C[4]).address), int(w.readBuffer), int(0x29fca8 /* "info.cfg" */), a3, a2, a3, a4, 0);
        memcpy(int(AddressOf(a0, baseSize).address), (fish_info + a1 * 72).address, 72);
        CFish_SetScale(a0);
        a0->kind = a1;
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
        int state = w.fishRecord.state;
        if (state != 2)
        {
            if (state == 1)
            {
                w.fishRecord.frames++;
                if (w.fishRecord.frames < 33)
                    return 0;
                ExitFishRecord();
                return 1;
            }
            if (state)
                return 0;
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
            Pointer<SaveFishRank> fishingRankData(GetFishingRankData(w.fishRecord.row + i));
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
    DC_FUNCTION(0x1a7920, "MuskaRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_MuskaRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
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
        Pointer<IntRect> intRect10(frame + 0xc0);
        Pointer<IntRect> intRect11(frame + 0xd0);
        self->partsInfo->goalCount = 9;
        if (!self->areas[0])
            return;
        if (a1->parts[0] && a1->parts[512])
        {
            intRect10->x = 1;
            intRect10->y = 0;
            intRect10->w = 6;
            intRect10->h = 3;
            if (CEditGround_CheckPartsRect(self, 0, 0, intRect10))
            {
                intRect->h = 0;
                intRect->w = 0;
                intRect->y = 0;
                intRect->x = 0;
                CEditGround_GetRectDirParts(self, intRect, a1->parts[0], 2, 14);
                if (CEditGround_CheckPartsRect(self, 8, 0, intRect) && CheckRot(a1->parts[0], a1->parts[512], 1) && CEditPartsInfo_GetCompEvent(self->partsInfo, 0))
                    self->partsInfo->requests[0] = 1;
            }
        }
        if (a1->parts[64] && a1->parts[640])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectDirParts(self, intRect2, a1->parts[64], 2, 14);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect2) && CheckRot(a1->parts[64], a1->parts[640], 1))
                self->partsInfo->requests[1] = 1;
        }
        if (a1->parts[128] && a1->parts[576])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectDirParts(self, intRect3, a1->parts[128], 2, 14);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect3) && CheckRot(a1->parts[128], a1->parts[576], 0))
                self->partsInfo->requests[2] = 1;
        }
        if (a1->parts[192] && a1->parts[576])
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, a1->parts[704], 2);
            if (CEditGround_CheckPartsRect(self, 3, 0, intRect4))
            {
                intRect5->h = 0;
                intRect5->w = 0;
                intRect5->y = 0;
                intRect5->x = 0;
                CEditGround_GetRectDirParts(self, intRect5, a1->parts[192], 2, 14);
                if (CEditGround_CheckPartsRect(self, 9, 0, intRect5) && CheckRot(a1->parts[192], a1->parts[576], 2))
                    self->partsInfo->requests[3] = 1;
            }
        }
        if (a1->parts[256] && a1->parts[576])
        {
            intRect6->h = 0;
            intRect6->w = 0;
            intRect6->y = 0;
            intRect6->x = 0;
            CEditGround_GetRectDirParts(self, intRect6, a1->parts[256], 2, 14);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect6) && CheckRot(a1->parts[256], a1->parts[576], 1))
                self->partsInfo->requests[4] = 1;
        }
        if (a1->parts[320] && a1->parts[640])
        {
            intRect7->h = 0;
            intRect7->w = 0;
            intRect7->y = 0;
            intRect7->x = 0;
            CEditGround_GetRectDirParts(self, intRect7, a1->parts[320], 2, 14);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect7) && CheckRot(a1->parts[320], a1->parts[640], 0))
                self->partsInfo->requests[5] = 1;
        }
        if (a1->parts[384] && a1->parts[512])
        {
            intRect8->h = 0;
            intRect8->w = 0;
            intRect8->y = 0;
            intRect8->x = 0;
            CEditGround_GetRectDirParts(self, intRect8, a1->parts[384], 2, 14);
            if (CEditGround_CheckPartsRect(self, 8, 0, intRect8) && CheckRot(a1->parts[384], a1->parts[512], 0) && CMapParts_GetRotY(a1->parts[384]) == 1)
                self->partsInfo->requests[6] = 1;
        }
        if (a1->parts[448] && a1->parts[512])
        {
            intRect9->h = 0;
            intRect9->w = 0;
            intRect9->y = 0;
            intRect9->x = 0;
            CEditGround_GetRectDirParts(self, intRect9, a1->parts[448], 2, 14);
            if (CEditGround_CheckPartsRect(self, 8, 0, intRect9) && CheckRot(a1->parts[448], a1->parts[512], 2))
                self->partsInfo->requests[7] = 1;
        }
        if (!a1->parts[640])
            return;
        intRect11->x = 2;
        intRect11->y = 0;
        intRect11->w = 3;
        intRect11->h = 14;
        if (!CEditGround_CheckPartsRect(self, 10, 0, intRect11))
            return;
        if (CMapParts_GetRotY(a1->parts[640]))
            return;
        self->partsInfo->requests[10] = 1;
    }

    // CEditGround::YellowRequest(CMapParts (**)[64]): it calls CheckRot, CEditGround::GetRectParts,
    // CEditGround::CheckPartsRect, CMapParts::GetPosition.
    DC_FUNCTION(0x1a7f40, "YellowRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_YellowRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0x1d0> frame;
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
        self->partsInfo->goalCount = 13;
        if (!self->areas[0])
            return;
        for (int i = 0; turn(i < 24); i++)
            *Pointer<uint32_t>(i * 4 + (frame + 0) + 96) = 0;
        if (CheckRot(a1->parts[0], a1->parts[448], 0))
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts2(self, intRect, a1->parts[0], 0, 2);
            CEditGround_GetRectParts2(self, intRect2, a1->parts[0], 1, 2);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect) && CEditGround_CheckPartsRect(self, 7, 0, intRect2))
                self->partsInfo->requests[0] = 1;
        }
        if (CheckRot(a1->parts[64], a1->parts[320], 0))
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectParts2(self, intRect3, a1->parts[64], 0, -1);
            if (CEditGround_CheckPartsRect(self, 5, 0, intRect3))
                self->partsInfo->requests[1] = 1;
        }
        if (CheckRot(a1->parts[128], a1->parts[384], 0))
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts2(self, intRect4, a1->parts[128], 0, -1);
            if (CEditGround_CheckPartsRect(self, 6, 0, intRect4))
                self->partsInfo->requests[2] = 1;
        }
        if (CheckRot(a1->parts[192], a1->parts[448], 0))
        {
            intRect5->h = 0;
            intRect5->w = 0;
            intRect5->y = 0;
            intRect5->x = 0;
            intRect6->h = 0;
            intRect6->w = 0;
            intRect6->y = 0;
            intRect6->x = 0;
            CEditGround_GetRectParts2(self, intRect5, a1->parts[192], 2, 1);
            CEditGround_GetRectParts2(self, intRect6, a1->parts[192], 2, 0);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect5) && !CEditGround_CheckPartsRect(self, 7, 0, intRect6))
                self->partsInfo->requests[3] = 1;
        }
        if (CheckRot(a1->parts[256], a1->parts[448], 0))
        {
            intRect7->h = 0;
            intRect7->w = 0;
            intRect7->y = 0;
            intRect7->x = 0;
            intRect8->h = 0;
            intRect8->w = 0;
            intRect8->y = 0;
            intRect8->x = 0;
            CEditGround_GetRectParts2(self, intRect7, a1->parts[256], -1, 1);
            CEditGround_GetRectParts2(self, intRect8, a1->parts[256], -1, 0);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect7) && !CEditGround_CheckPartsRect(self, 7, 0, intRect8))
                self->partsInfo->requests[4] = 1;
        }
        if (CheckRot(a1->parts[320], a1->parts[192], 0))
        {
            intRect9->h = 0;
            intRect9->w = 0;
            intRect9->y = 0;
            intRect9->x = 0;
            CEditGround_GetRectParts2(self, intRect9, a1->parts[192], 1, 2);
            if (CEditGround_CheckPartsRect(self, 5, 0, intRect9))
                self->partsInfo->requests[5] = 1;
        }
        if (CheckRot(a1->parts[384], a1->parts[256], 0))
        {
            intRect10->h = 0;
            intRect10->w = 0;
            intRect10->y = 0;
            intRect10->x = 0;
            CEditGround_GetRectParts2(self, intRect10, a1->parts[256], 0, 2);
            if (CEditGround_CheckPartsRect(self, 6, 0, intRect10))
                self->partsInfo->requests[6] = 1;
        }
        if (a1->parts[448])
            self->partsInfo->requests[7] = 1;
        if (CheckRot(a1->parts[512], a1->parts[448], 0))
        {
            intRect11->h = 0;
            intRect11->w = 0;
            intRect11->y = 0;
            intRect11->x = 0;
            intRect12->h = 0;
            intRect12->w = 0;
            intRect12->y = 0;
            intRect12->x = 0;
            CEditGround_GetRectParts2(self, intRect11, a1->parts[512], 0, -1);
            CEditGround_GetRectParts2(self, intRect12, a1->parts[512], 1, -1);
            if (CEditGround_CheckPartsRect(self, 7, 0, intRect11) && CEditGround_CheckPartsRect(self, 7, 0, intRect12))
                self->partsInfo->requests[8] = 1;
        }
        if (CheckRot(a1->parts[576], a1->parts[512], 0))
        {
            intRect13->h = 0;
            intRect13->w = 0;
            intRect13->y = 0;
            intRect13->x = 0;
            CEditGround_GetRectParts2(self, intRect13, a1->parts[512], 0, 1);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect13))
                self->partsInfo->requests[9] = 1;
        }
        if (CheckRot(a1->parts[640], a1->parts[512], 0))
        {
            intRect14->h = 0;
            intRect14->w = 0;
            intRect14->y = 0;
            intRect14->x = 0;
            CEditGround_GetRectParts2(self, intRect14, a1->parts[512], 1, 1);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect14))
                self->partsInfo->requests[10] = 1;
        }
        if (CheckRot(a1->parts[704], a1->parts[576], 0))
        {
            intRect15->h = 0;
            intRect15->w = 0;
            intRect15->y = 0;
            intRect15->x = 0;
            CEditGround_GetRectParts2(self, intRect15, a1->parts[704], 0, -1);
            if (CEditGround_CheckPartsRect(self, 9, 0, intRect15))
                self->partsInfo->requests[11] = 1;
        }
        if (CheckRot(a1->parts[768], a1->parts[640], 0))
        {
            intRect16->h = 0;
            intRect16->w = 0;
            intRect16->y = 0;
            intRect16->x = 0;
            CEditGround_GetRectParts2(self, intRect16, a1->parts[768], 0, -1);
            if (CEditGround_CheckPartsRect(self, 10, 0, intRect16))
                self->partsInfo->requests[12] = 1;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            int n = 2;
            int n2 = i * 7;
            int n3 = n2 * 96;
            Pointer<CMapParts> mapParts(self->partsTable.address + n3);
            callAt<void>(mapParts->vtable->frameObjectOnOff, int(mapParts.address), int(0x29b460 /* "setuzoku" */), 2);
            int n4 = a1->parts[i * 64].address;
            if (n4)
            {
                CMapParts_GetPosition(n4, frame + 0x1c0);
                if (self->partsInfo->requests[i] && asFloat(*Pointer<uint32_t>(frame + 0x1c4)) < 1.0f)
                    n = 1;
                Pointer<CMapParts> mapParts2(self->partsTable.address + n3);
                callAt<void>(mapParts2->vtable->frameObjectOnOff, int(mapParts2.address), int(0x29b460 /* "setuzoku" */), n);
            }
        }
    }

    // FishingSetRect(CBoxVu0): it calls memcpy.
    DC_FUNCTION(0x1a9260, "FishingSetRect__F7CBoxVu0", void, FishingSetRect, (int a0))
    {
        Frame<0x30> frame;
        Quad quad = *Pointer<Quad>(a0 + 16);
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(a0);
        *Pointer<Quad>(frame + 0x10 + 16) = quad;
        memcpy(fishing_rect.address, frame + 0x10, 32);
    }

    // FishingPickUpPoly(CCPoly *): it calls sceVu0CopyVector, memset, PlaneNormal.
    DC_FUNCTION(0x1a92a0, "FishingPickUpPoly__FP6CCPoly", int, FishingPickUpPoly, (int a0))
    {
        Frame<0x150> frame;
        Pointer<FishingPickUpPolyFrame> fishingPickUpPolyFrame(frame + 0x0);
        sceVu0CopyVector(frame + 0xd0, 0x1d549e0);
        sceVu0CopyVector(frame + 0xe0, fishing_rect.address);
        for (int i = 0; turn(i < 8); i++)
        {
            fishingPickUpPolyFrame->corners[i].w = 1.0f;
            fishingPickUpPolyFrame->corners[i].x = Pointer<FishingPickUpPolyFrame>(((i & 1) << 4) + fishingPickUpPolyFrame.address)->box.maxX;
            fishingPickUpPolyFrame->corners[i].y = Pointer<FishingPickUpPolyFrame>((((i & 2) != 0) << 4) + fishingPickUpPolyFrame.address)->box.maxY;
            fishingPickUpPolyFrame->corners[i].z = Pointer<FishingPickUpPolyFrame>((((i & 4) != 0) << 4) + fishingPickUpPolyFrame.address)->box.maxZ;
        }
        int i = 0x26af00;
        int i2 = frame + 0xf0;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        for (int i4 = 0; turn(i4 < 8); i4++)
        {
            int n = a0 + i4 * 80;
            memset(n, 0, 80);
            for (int i5 = 0; turn(i5 < 3); i5++)
                sceVu0CopyVector(n + (i5 << 4), (*Pointer<uint32_t>(i5 * 4 + (i4 * 12 + fishingPickUpPolyFrame.address) + 240) << 4) + fishingPickUpPolyFrame.address + 80);
            PlaneNormal(n + 48, n, n + 16, n + 32);
        }
        return 8;
    }

    // GetHookPos(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1a9bc0, "GetHookPos__FPf", void, GetHookPos, (int a0))
    {
        sceVu0CopyVector(a0, g_hookp.address);
    }

    // FishLineGetUki(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1aa180, "FishLineGetUki__FPf", void, FishLineGetUki, (int a0))
    {
        sceVu0CopyVector(a0, 0x1d55f50);
    }

    // FishLineGetHook(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1aa1b0, "FishLineGetHook__FPf", void, FishLineGetHook, (int a0))
    {
        sceVu0CopyVector(a0, 0x1d55fa0);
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
            Float x4 = Member(FishingRect, corners[0].x, (fishing_rect + i * 4).address);
            Float f2 = asFloat(*Pointer<uint32_t>(i * 4 + (frame + 0) + 16));
            int n = 1;
            if (x4 >= f2)
                n = 0;
            if (n)
                return 1;
            Float f3 = asFloat(*Pointer<uint32_t>(i * 4 + (frame + 0) + 32));
            if (x4 < f3)
                return 1;
            Float x5 = Member(FishingRect, corners[1].x, uint32_t((fishing_rect + (i * 4 + 16)).address));
            if (x5 > f2)
                return 1;
            if (x5 > f3)
                return 1;
        }
        Float f2 = 5.0f + FishingGetWaterLevel();
        if (vector2->y > f2)
            return 1;
        if (vector->y <= f2)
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
            callAt<void>(self->secondModelVtable->draw, int(AddressOf(self, gapD0C[1348]).address));
            return;
        }
        callAt<void>(self->firstModelVtable->draw, int(AddressOf(self, gap09C[4]).address));
    }

    // CFish::SetFoodPos(int, float *, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x240cd0, "SetFoodPos__5CFishFiPff", void, CFish_SetFoodPos, (Pointer<CFish> self, int a1, int a2, Float a3))
    {
        self->foodKind = a1;
        sceVu0CopyVector(int(AddressOf(self, foodPosX).address), a2);
        self->foodRange = a3;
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
        Float f2 = 0.5f * self->minSize;
        if (self->size < f2)
            self->size = f2;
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
        Float f2;
        if (size < minSize)
        {
            Float f3 = Float(self->minFP);
            f2 = f3 - 0.5f * (f3 * (minSize - size) / (minSize - 0.5f * minSize));
        }
        else
        {
            int minFP = self->minFP;
            f2 = Float(minFP) + Float(self->maxFP - minFP) * (size - minSize) / (self->maxSize - minSize);
        }
        return fptosi(f2);
    }

    // CFish::SetMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x240f40, "SetMotion__5CFishFii", void, CFish_SetMotion, (Pointer<CFish> self, int a1, int a2))
    {
        self->firstModelMotionNo = a1;
        self->firstModelMotionFlags = a2;
        self->firstModelMotionOverride = 0xbf800000;
        self->secondModelMotionNo = a1;
        self->secondModelMotionFlags = a2;
        self->secondModelMotionOverride = 0xbf800000;
    }

    // CFish::SetPosition(float *): a leaf (no calls).
    DC_FUNCTION(0x240f70, "SetPosition__5CFishFPf", void, CFish_SetPosition, (Pointer<CFish> self, int a1))
    {
        callAt<void>(self->firstModelVtable->setPositionPtr, int(AddressOf(self, gap09C[4]).address), a1);
        callAt<void>(self->secondModelVtable->setPositionPtr, int(AddressOf(self, gapD0C[1348]).address), a1);
    }

    // CFish::GetPosition(float *): a leaf (no calls).
    DC_FUNCTION(0x240fd0, "GetPosition__5CFishFPf", void, CFish_GetPosition, (Pointer<CFish> self, int a1))
    {
        callAt<void>(self->secondModelVtable->getPositionPtr, int(AddressOf(self, gapD0C[1348]).address), a1);
    }

    // CFish::SetRotation(float *): a leaf (no calls).
    DC_FUNCTION(0x241000, "SetRotation__5CFishFPf", void, CFish_SetRotation, (Pointer<CFish> self, int a1))
    {
        callAt<void>(self->firstModelVtable->setRotationPtr, int(AddressOf(self, gap09C[4]).address), a1);
        callAt<void>(self->secondModelVtable->setRotationPtr, int(AddressOf(self, gapD0C[1348]).address), a1);
    }

    // CFish::GetRotation(float *): a leaf (no calls).
    DC_FUNCTION(0x241060, "GetRotation__5CFishFPf", void, CFish_GetRotation, (Pointer<CFish> self, int a1))
    {
        callAt<void>(self->secondModelVtable->getRotationPtr, int(AddressOf(self, gapD0C[1348]).address), a1);
    }

    // CFish::SetReference(CFrame *): it calls CFrame::SetReference.
    DC_FUNCTION(0x241090, "SetReference__5CFishFP6CFrame", void, CFish_SetReference, (Pointer<CFish> self, int a1))
    {
        int firstModelFrame = self->firstModelFrame;
        if (firstModelFrame)
            CFrame_SetReference(firstModelFrame, a1);
        int secondModelFrame = self->secondModelFrame;
        if (!secondModelFrame)
            return;
        CFrame_SetReference(secondModelFrame, a1);
    }

    // CFish::DeleteReference(): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x2410f0, "DeleteReference__5CFishFv", void, CFish_DeleteReference, (Pointer<CFish> self))
    {
        int firstModelFrame = self->firstModelFrame;
        if (firstModelFrame)
            CFrame_DeleteReference(firstModelFrame);
        int secondModelFrame = self->secondModelFrame;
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
        callAt<void>(self->firstModelVtable->initialize, int(AddressOf(self, gap09C[4]).address));
        callAt<void>(self->secondModelVtable->initialize, int(AddressOf(self, gapD0C[1348]).address));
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
    DC_FUNCTION(0x1a8dc0, "__ct__5CFishFv", int, CFish_construct, (Pointer<CFish> self))
    {
        CObject_construct2(AddressOf(self, gap09C[4]), 1.0f);
        self->firstModelVtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, gap160[28]), 0, 0);
        game_construct_array(int(AddressOf(self, gap160[864]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gap160[1888]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gapD0C[148]).address), 0x156b60, 0, 48, 2);
        callAt<void>(self->firstModelVtable->initialize, int(AddressOf(self, gap09C[4]).address));
        CObject_construct2(AddressOf(self, gapD0C[1348]), 1.0f);
        self->secondModelVtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, gap1310[28]), 0, 0);
        game_construct_array(int(AddressOf(self, gap1310[864]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gap1310[1888]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gap1EBC[148]).address), 0x156b60, 0, 48, 2);
        callAt<void>(self->secondModelVtable->initialize, int(AddressOf(self, gapD0C[1348]).address));
        CFish_Initialize(self);
        return self.address;
    }
}
