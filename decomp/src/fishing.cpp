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

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void FishingInit(): the state's words 0 (the bait -1, three -99), 0x12A230 on 0x1D54A10, the rod's
    // CCharacter at 0x1D54C80 initialized.
    DC_FUNCTION(0x1a9070, "FishingInit__Fv", void, FishingInit, ())
    {
        World &w = world();
        w.fishWaterLevel = 0;
        w.fishWaterLevel2 = 0;
        w.fishHookFrame = 0;
        w.fishRodFrame = 0;
        w.fishEsaHook = 0;
        w.fishingBait = -1;
        CFrameVu1_Initialize(0x1d54a10);
        CCharacter_Initialize(0x1d54c80);
        w.fishEsaArg = -99;
        w.fishingTextureGroup = -99;
        w.fishData = -99;
        w.fishingFish = 0;
        w.fishingFishCount = 0;
        w.fishingAngleFish = 0;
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
        Pointer<CFish> fish2(w.fishingFish + (((((fish << 3) + fish) << 6) + fish) << 4));
        if (fish2->state != 8)
            return;
        w.fishingBattleFish = fish2.address;
        CFish_SetBattleMode(fish2);
    }

    // void FishingBattleToAngleFish(uint *info, CDataAlloc2<1> *alloc): the battle fish (kept as the angled fish) back
    // to angling: with info, its model's virtual + 0xBC (from its + 0x12F0) reads it ("info..." 0x29B4B0, the count
    // gp - 0x6CA0's + 1); CFish::SetAngleMode; its + 0x5C 1.
    DC_FUNCTION(0x1a9710, "FishingBattleToAngleFish__FPUiP14CDataAlloc2<1>", void, FishingBattleToAngleFish, (int info, int alloc))
    {
        World &w = world();
        w.fishingAngleFish = w.fishingBattleFish;
        w.fishingBattleFish = 0;
        Pointer<CFish> fishingAngleFish(w.fishingAngleFish);
        if (!fishingAngleFish)
            return;
        if (info)
            callAt<void>(Pointer<CCharacterVtbl>(fishingAngleFish->secondModelVtable)->loadPackData2, int(fishingAngleFish.address + 4688), info, int(0x29b4b0), alloc, int(w.fishingTextureGroup + 1), alloc, 0);
        CFish_SetAngleMode(w.fishingAngleFish);
        Pointer<CFish>(w.fishingAngleFish)->useSecondModel = 1;
    }

    // CFish *FishingGetBattleFish(): the battle fish.
    DC_FUNCTION(0x1a97a0, "FishingGetBattleFish__Fv", int, FishingGetBattleFish, ())
    {
        return world().fishingBattleFish;
    }
    namespace
    {
        constexpr uint32_t kBaits = 0x26ae90, kEdGetItem = 0x1730a0, kFishStep = 0x240480, kSetFoodPos = 0x240cd0,
                           kFishDraw = 0x240c70, kGetVif1Packet = 0x12e280, kReloadTexture = 0x133070,
                           kTextures = 0x1c75870;
        // The six fish: fishingFish + i x 0x2410, as the original reckons it.
        uint32_t fishAt(const Call &call, uint32_t i)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(i << 3);
            r[2].ud[0] = sx(r[2].uw[0] + i);
            r[2].ud[0] = sx((r[2].uw[0] << 6) + i);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(world().fishingFish);
            return r[2].uw[0] + r[3].uw[0];
        }
    }

    // void FishingLoadEsa(int item, CFrame *hook, int arg): the bait held given back (EdGetItem(item, 1, -1)); the
    // hook's frame (fishEsaHook) and the argument (fishEsaArg) kept; the bait the item's place among the 13 (0 when
    // it is none of them).
    DC_FUNCTION(0x1a8f50, "FishingLoadEsa__FiP9CFrameVu1i", void, FishingLoadEsa, (int item, int hook, int arg))
    {
        World &w = world();
        int fishingBait = w.fishingBait;
        if (fishingBait >= 0)
            EdGetItem(*Pointer<uint32_t>((fishingBait << 3) + kBaits), 1, -1);
        w.fishEsaHook = hook;
        w.fishEsaArg = arg;
        w.fishingBait = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 13)
                return;
            loopTurned();
            if (item == *Pointer<uint32_t>((i << 3) + kBaits))
            {
                w.fishingBait = i;
                return;
            }
            i++;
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
        return *Pointer<uint32_t>((fishingBait << 3) + kBaits);
    }

    // void FishingExit(): the bait given back (EdGetItem(item, 1, -1)), the six fish initialized, FishingInit.
    DC_FUNCTION(0x1a90f0, "FishingExit__Fv", void, FishingExit, ())
    {
        World &w = world();
        int fishingBait = w.fishingBait;
        if (fishingBait >= 0)
            EdGetItem(*Pointer<uint32_t>((fishingBait << 3) + kBaits), 1, -1);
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
            CFish_Initialize(w.fishingFish + (((((n << 3) + n) << 6) + n) << 4));
            i++;
        }
    }

    // void FishingAngleFish(int fish): none angled, or fish 0..5 when hooked (state 8): CFish::SetAngleMode, its
    // + 0x5C 1.
    DC_FUNCTION(0x1a97b0, "FishingAngleFish__Fi", void, FishingAngleFish, (int fish))
    {
        World &w = world();
        w.fishingAngleFish = 0;
        if (fish < 0)
            return;
        if (fish >= 6)
            return;
        int n = ((((fish << 3) + fish) << 6) + fish) << 4;
        Pointer<CFish> fish2(w.fishingFish + n);
        if (fish2->state != 8)
            return;
        w.fishingAngleFish = fish2.address;
        CFish_SetAngleMode(fish2);
        Pointer<CFish>(w.fishingFish + n)->useSecondModel = 1;
    }

    // int FishingGetAngleFishSize(int *size, int *fp): without an angled fish -1; else its size x 10 (fptosi of its
    // + 0x60), its FP and its kind (its first word).
    DC_FUNCTION(0x1a9830, "FishingGetAngleFishSize__FPiPi", int, FishingGetAngleFishSize, (int size, int fp))
    {
        World &w = world();
        Pointer<CFish> fishingAngleFish(w.fishingAngleFish);
        if (!fishingAngleFish)
            return -1;
        *Pointer<uint32_t>(size) = fptosi(10.0f * asFloat(fishingAngleFish->size));
        *Pointer<uint32_t>(fp) = CFish_GetFP(w.fishingAngleFish);
        return Pointer<CFish>(w.fishingAngleFish)->kind;
    }

    // void FishingDeleteAngleFish(): the angled fish's kind -1.
    DC_FUNCTION(0x1a9920, "FishingDeleteAngleFish__Fv", void, FishingDeleteAngleFish, ())
    {
        uint32_t fishingAngleFish = world().fishingAngleFish;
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
        World &w = world();
        GetHookPos(frame + 0x20);
        Member(FVector, y, frame + 0x24) = (asFloat(Member(FVector, y, frame + 0x24)) - 3.0f).bits;
        if (!w.fishingFish)
            return;
        int fishingAngleFish = w.fishingAngleFish;
        if (fishingAngleFish)
        {
            CFish_Step(fishingAngleFish);
            return;
        }
        int i = 0;
        Float f;
        int n2;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            int fishingBait = w.fishingBait;
            bool c = fishingBait < 0;
            if (!c)
                c = !w.fishEsaHook;
            if (c)
            {
                f = 0.0f;
                uint32_t n = i;
                n2 = w.fishingFish + (((((n << 3) + n) << 6) + n) << 4);
                fishingBait = -1;
            }
            else
            {
                f = asFloat(*Pointer<uint32_t>((fishingBait << 3) + 0x26ae94));
                uint32_t n3 = i;
                n2 = w.fishingFish + (((((n3 << 3) + n3) << 6) + n3) << 4);
            }
            CFish_SetFoodPos(n2, fishingBait, frame + 0x20, f);
            uint32_t n4 = i;
            CFish_Step(w.fishingFish + (((((n4 << 3) + n4) << 6) + n4) << 4));
            i++;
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
            CTextureManager_ReloadTexture(kTextures, vif1Packet, w.fishingTextureGroup + 1);
            CFish_SetReference(w.fishingAngleFish, w.fishHookFrame);
            int n = frame + 0x20;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x26af60);
            *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x26af70);
            CFish_SetPosition(w.fishingAngleFish, n);
            CFish_SetRotation(w.fishingAngleFish, frame + 0x30);
            CFish_Draw(w.fishingAngleFish);
            CFish_DeleteReference(w.fishingAngleFish);
            return;
        }
        int vif1Packet2 = GetVif1Packet();
        CTextureManager_ReloadTexture(kTextures, vif1Packet2, w.fishingTextureGroup);
        if (!w.fishDrawAll)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            uint32_t n2 = i;
            CFish_Draw(w.fishingFish + (((((n2 << 3) + n2) << 6) + n2) << 4));
            i++;
        }
    }

    // void FishingLoadFish(int pond, CDataAlloc2<1> *alloc, int group): the six fish made (CFish[6], 0x2410 bytes
    // each, from alloc), the pond's count (5, 4 for ponds 0 and 4), the fish's file `chara/f00s.chr` loaded and each
    // fish's kind drawn by the pond and the time of day (EdGetTime: 50, 20, 35 or 25, else 30 frames' odds) and loaded
    // (LoadFish). The texture group left guest RAM for the native world (world.h: fishingTextureGroup). s6 the pond,
    // s5 alloc, s4 the group, s0 the odds, s2 the fish, s1 0 then 1 (the first loads the file), s3 the kind.
    DC_ROUTINE(0x1a88f0, "FishingLoadFish__FiP14CDataAlloc2<1>i", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        // HI of v0 / b (b never 0 here).
        auto rem = [&](uint32_t b) {
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], b);
            return call.ctx->hi;
        };
        // The first kind whose bound v0 is below (at1 the last test); s3 kept past them all.
        auto pick = [&](std::initializer_list<std::pair<int64_t, uint64_t>> kinds) {
            for (const auto &[below, kind] : kinds)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < below ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[19].ud[0] = kind;
                    return;
                }
            }
        };
        switch (call.from)
        {
        case 0x1a8948: goto allocated;
        case 0x1a8958: goto arrayAllocated;
        case 0x1a8978: goto made;
        case 0x1a89b8: goto now;
        case 0x1a89c4: goto timed;
        case 0x1a8a3c: goto loaded;
        case 0x1a8a48: goto fish;
        case 0x1a8a54: goto drawn;
        case 0x1a8a9c: goto rnd0;
        case 0x1a8aac: goto kind0;
        case 0x1a8b08: goto rnd1;
        case 0x1a8b20: goto kind1;
        case 0x1a8ba4: goto rare2;
        case 0x1a8cc0: goto rare4;
        case 0x1a8d78: goto next;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[2].ud[0] = 1;
        world().fishDrawAll = 1;
        r[2].ud[0] = 3;
        if (r[22].ud[0] == r[2].ud[0])
            world().fishDrawAll = 0;
        r[4] = r[21];
        r[5].ud[0] = 0xd8c;
        if (call.callGuest(8, 0x1278a0, 0x1a8948)) // CDataAlloc2<1>::Alloc
            return;
    allocated:
        r[4].ud[0] = 0xd870;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b90, 0x1a8958)) // operator new[]
            return;
    arrayAllocated:
        r[4] = r[2];
        r[2].ud[0] = 0x1b0000;
        r[5].ud[0] = sx(0x1a8dc0); // CFish::CFish
        r[6] = {};
        r[7].ud[0] = 0x2410;
        r[8].ud[0] = 6;
        if (call.callGuest(8, 0x122400, 0x1a8978)) // __construct_new_array
            return;
    made:
        w.fishingFish = r[2].uw[0];
        w.fishingTextureGroup = static_cast<int32_t>(r[20].uw[0]);
        r[2].ud[0] = 5;
        w.fishingFishCount = 5;
        if (r[22].ud[0] == 0)
        {
            r[2].ud[0] = 4;
            w.fishingFishCount = 4;
        }
        r[2].ud[0] = 4;
        if (r[22].ud[0] == r[2].ud[0])
            w.fishingFishCount = 4;
        r[16].ud[0] = 0x1e;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157bd0, 0x1a89b8)) // CSaveData::GetNowTime
            return;
    now:
        f[12] = f[0];
        if (call.callGuest(8, 0x187e60, 0x1a89c4)) // EdGetTime
            return;
    timed:
        r[3].ud[0] = 3;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[16].ud[0] = 0x19;
        }
        else
        {
            r[3].ud[0] = 2;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[16].ud[0] = 0x23;
                goto odds;
            }
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[16].ud[0] = 0x14;
                goto odds;
            }
            if (r[2].ud[0] == 0)
                r[16].ud[0] = 0x32;
        }
    odds:
        r[17] = {};
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29b4a0); // "chara/f00s.chr"
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1a8a3c)) // LoadFile
            return;
    loaded:
        r[18] = {};
        goto test;
    fish:
        r[19].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1046f8, 0x1a8a54)) // rand
            return;
    drawn:
        r[3].ud[0] = 4;
        if (r[22].ud[0] != r[3].ud[0])
        {
            r[4].ud[0] = 3;
            if (r[22].ud[0] != r[4].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[22].ud[0] != r[3].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[22].ud[0] != r[2].ud[0])
                    {
                        if (r[22].ud[0] != 0)
                            goto load;
                        if (call.callGuest(8, 0x123cb0, 0x1a8a9c)) // rnd
                            return;
                    rnd0:
                        f[1] = gpWord(call, -0x7edc); // 3.99998f
                        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1a8aac)) // __fixsfsi
                            return;
                    kind0:
                        r[3].ud[0] = 3;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[19].ud[0] = 7;
                            goto load;
                        }
                        r[4].ud[0] = 2;
                        if (r[2].ud[0] == r[4].ud[0])
                        {
                            r[19].ud[0] = 6;
                            goto load;
                        }
                        r[3].ud[0] = 1;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[19] = r[4];
                            goto load;
                        }
                        if (r[2].ud[0] == 0)
                            r[19].ud[0] = r[3].ud[0];
                        goto load;
                    }
                    if (call.callGuest(8, 0x123cb0, 0x1a8b08)) // rnd
                        return;
                rnd1:
                    r[2].ud[0] = 0x42c80000;
                    f[1] = 0x42c80000; // 100.0f
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1a8b20)) // __fixsfsi
                        return;
                kind1:
                    pick({{35, 1}, {70, 4}, {80, 9}, {100, 10}});
                    goto load;
                }
                r[3].ud[0] = rem(r[16].uw[0]);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 3;
                    r[2].ud[0] = rem(3);
                    if (r[2].ud[0] == 0)
                        r[19].ud[0] = 2;
                    r[3].ud[0] = 1;
                    if (r[2].ud[0] == r[3].ud[0])
                        r[19].ud[0] = 4;
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] == r[3].ud[0])
                        r[19].ud[0] = 6;
                    goto load;
                }
                if (call.callGuest(8, 0x1046f8, 0x1a8ba4)) // rand
                    return;
            rare2:
                r[19].ud[0] = 5;
                r[2].ud[0] = rem(5);
                if (r[2].ud[0] == 0)
                    r[19].ud[0] = 0x11;
                goto load;
            }
            r[3].ud[0] = 0x64;
            r[2].ud[0] = rem(0x64);
            r[1].ud[0] = sd(r[2].ud[0]) < 20 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[19] = {};
                goto load;
            }
            r[1].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[19] = r[4];
                goto load;
            }
            r[1].ud[0] = sd(r[2].ud[0]) < 60 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[19].ud[0] = 0xb;
                goto load;
            }
            r[1].ud[0] = sd(r[2].ud[0]) < 80 ? 1 : 0;
            r[19].ud[0] = r[1].ud[0] != 0 ? 0xc : 0xd;
        }
        else
        {
            r[3].ud[0] = rem(r[16].uw[0]);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x64;
                r[2].ud[0] = rem(0x64);
                pick({{40, 0xe}, {70, 0xf}, {100, 0x10}});
                goto load;
            }
            if (call.callGuest(8, 0x1046f8, 0x1a8cc0)) // rand
                return;
        rare4:
            r[19].ud[0] = 5;
            r[2].ud[0] = rem(5);
            if (r[2].ud[0] == 0)
                r[19].ud[0] = 0x11;
        }
    load:
        r[3].ud[0] = sx(r[18].uw[0] * 0x2410u);
        r[2].ud[0] = sx(world().fishingFish);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5] = r[19];
        r[6] = r[20];
        r[7] = r[21];
        r[8] = r[17];
        if (call.callGuest(8, 0x2411e0, 0x1a8d78)) // LoadFish
            return;
    next:
        r[17].ud[0] = 1;
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[18].ud[0]) < sd(sx(static_cast<uint32_t>(world().fishingFishCount))) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a8a48))
                return;
            goto fish;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1a88f0, 0x1a8948, 0x1a8958, 0x1a8978, 0x1a89b8, 0x1a89c4, 0x1a8a3c, 0x1a8a48, 0x1a8a54, 0x1a8a9c,
               0x1a8aac, 0x1a8b08, 0x1a8b20, 0x1a8ba4, 0x1a8cc0, 0x1a8d78);

    // void FishingInitFish(CBoxVu0 box): the pond's box kept (0x1D549F0) and each fish set at its middle, 12 under
    // the water's height (fishWaterLevel), on the pond's collision (fishPolys, fishPolyCount). Nothing without fish.
    DC_FUNCTION(0x1a9460, "FishingInitFish__F7CBoxVu0", void, FishingInitFish, (int box))
    {
        Frame<0x60> frame;
        World &w = world();
        int n = frame + 0x30;
        Quad quad = *Pointer<Quad>(box + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(box);
        *Pointer<Quad>(n + 16) = quad;
        if (!w.fishingFish)
            return;
        at_1033b0(0x1d549f0, n, 32);
        int i = 0;
        for (;;)
        {
            if (i >= w.fishingFishCount)
                return;
            loopTurned();
            *Pointer<uint32_t>(frame + 0x50) = (0.5f * (asFloat(*Pointer<uint32_t>(frame + 0x30)) + asFloat(*Pointer<uint32_t>(frame + 0x40)))).bits;
            *Pointer<uint32_t>(frame + 0x54) = (asFloat(w.fishWaterLevel) - 12.0f).bits;
            *Pointer<uint32_t>(frame + 0x58) = (0.5f * (asFloat(*Pointer<uint32_t>(frame + 0x38)) + asFloat(*Pointer<uint32_t>(frame + 0x48)))).bits;
            int n2 = ((((i << 3) + i) << 6) + i) << 4;
            CFish_SetPosition(w.fishingFish + n2, frame + 0x50);
            CFish_SetCPoly(w.fishingFish + n2, w.fishPolys, w.fishPolyCount);
            i++;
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
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return n;
            loopTurned();
            if (which)
                *Pointer<uint32_t>(which) = i;
            if (n == -1 && Pointer<CFish>(w.fishingFish + (((((i << 3) + i) << 6) + i) << 4))->state == 7)
                n = 7;
            int state = Pointer<CFish>(w.fishingFish + (((((i << 3) + i) << 6) + i) << 4))->state;
            if (state == 8)
                return 8;
            if (state == 11)
                return 11;
            i++;
        }
    }

    // int FishingFishKind(int i): fish i's kind (its first word; the original's -1 for a bad i is never reached).
    DC_FUNCTION(0x1a96c0, "FishingFishKind__Fi", int, FishingFishKind, (int i))
    {
        World &w = world();
        if (i >= 0)
            return *Pointer<uint32_t>(w.fishingFish + (((((i << 3) + i) << 6) + i) << 4));
        if (i >= 6)
            return -1;
        return *Pointer<uint32_t>(w.fishingFish + (((((i << 3) + i) << 6) + i) << 4));
    }

    // void FishingInitFishStatus(): each of the six fish's status and target -1, its flag 0 (nothing without fish).
    DC_FUNCTION(0x1a98c0, "FishingInitFishStatus__Fv", void, FishingInitFishStatus, ())
    {
        World &w = world();
        if (!w.fishingFish)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            Pointer<CFish> fish(w.fishingFish + (((((i << 3) + i) << 6) + i) << 4));
            fish->state = -1;
            fish->moveMode = -1;
            fish->useSecondModel = 0;
            i++;
        }
    }

    // int FishMenuTextureLoad(): the fish exchange menu's set-up, once (1 while 0x1D90394 is set). 0 while the
    // background read runs. Its texture entries (0x292A60, the block at 0x1D90390) with their file from the background
    // pack loaded after the block is deleted and the list cleaned; three textures kept (fishRecordTexture, the weapon
    // icons and the item icons, world.h: weaponIconTexture, itemIconTexture); the menu's messages (0); the message
    // window (0x1DA52D0) preset, its five exchange items (GetExchangeItemList + 100, at 0x1DA69B0) and window words
    // set, made (200) and stepped; 0x1D90394 set, four words, the help window (0x1DA3B10) made (GetNumberKeta(0) + 205)
    // and 0x1D9039C 126. Then 1.
    DC_FUNCTION(0x1f15d0, "FishMenuTextureLoad__Fv", int, FishMenuTextureLoad, ())
    {
        Frame<0x50> frame;
        World &w = world();
        // GetPackFile(the background pack, name, 0).
        // CTextureManager::GetTexture(the textures, name, any block).
        if (w.fishMenu.loaded)
            return 1;
        if (ReadBGSync())
            return 0;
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
        *Pointer<uint32_t>(frame + 0x2c) = GetPackFile2(readBGFile->data, 0x29d428, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.fishMenu.textureBlock);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x20);
        w.fishRecordTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d438, -1);
        w.weaponIconTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d1b0, -1);
        w.itemIconTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d1b8, -1);
        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29d440, 0));
        commonMenuMes2().mesId = -1;
        ClsMes_Preset(0x1da52d0, 1);
        for (int i4 = 0; turn(i4 < 5); i4++)
        {
            uint32_t exchangeItemList = GetExchangeItemList(i4);
            Element(ClsMes, textVars, uint32_t((i4 << 2) + 0x1da69b0)) = *Pointer<int16_t>(exchangeItemList) + 100;
        }
        atoraNameMes().shiftPunct = 1;
        atoraNameMes().frameStyle = 4;
        atoraNameMes().numberSigned = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().mesId = -1;
        ClsMes_MakeMesWin(0x1da52d0, 200);
        ClsMes_Step(0x1da52d0);
        w.fishMenu.loaded = 1;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().fitToText = 1;
        commonMenuMes3().number = 0;
        int numberKeta = GetNumberKeta(0);
        commonMenuMes3().mesId = -1;
        ClsMes_MakeMesWin(0x1da3b10, numberKeta + 205);
        w.fishMenu.word0C = 126;
        return 1;
    }

    // void FishingLoad(CDataAlloc2<1> *, int spot): the spot's collision polygons and data loaded (fishPolys,
    // fishPolyCount, fishData), its hook and rod frames, its sounds.
    DC_FUNCTION(0x1a87e0, "FishingLoad__FP14CDataAlloc2<1>i", void, FishingLoad, (int a0, int spot))
    {
        Frame<0x90> frame;
        World &w = world();
        LoadFile(0x29b470, w.readBuffer, 0);
        w.fishData = spot;
        w.fishHookFrame = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29b488, 0), a0, 0, 0, 0);
        w.fishRodFrame = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29b498, 0), a0, 0, 0, 0);
        CFrameAttr_construct(frame + 0x30);
        Member(FrameAttributes, ownLight, frame + 0x44) = 1;
        int fishRodFrame = w.fishRodFrame;
        if (fishRodFrame)
            CFrame_SetAttr(fishRodFrame, frame + 0x30, 1, 512);
        w.fishPolys = CDataAlloc2_1_Alloc(a0, 6144);
        w.fishPolyCount = 0;
        SndSPSeLoad(47);
    }

    // void FishingSetWaterLevel(float, float): the water levels, the ground the same.
    DC_FUNCTION(0x1a9190, "FishingSetWaterLevel__Fff", void, FishingSetWaterLevel, (Float a0, Float a1))
    {
        World &w = world();
        w.fishWaterLevel = a0.bits;
        w.fishWaterLevel2 = a1.bits;
        FishingSetGroundLevel(a1, a1);
    }

    // void FishingSetGroundLevel(float, float): the ground levels under the water.
    DC_FUNCTION(0x1a91c0, "FishingSetGroundLevel__Fff", void, FishingSetGroundLevel, (Float a0, Float a1))
    {
        World &w = world();
        w.fishGroundLevel = a0.bits;
        w.fishGroundLevel2 = a1.bits;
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
            int n = ((i << 2) + i) << 4;
            at_1033b0(w.fishPolys + n, a0 + n, 80);
            i++;
        }
    }

    // void FishLineStep(float *, float *): the line's and float's step: sinking to the water and the ground, against
    // the spot's polygons (fishLineHit).
    DC_FUNCTION(0x1aa340, "FishLineStep__FPfPf", void, FishLineStep, (int a0, int a1))
    {
        Frame<0x110> frame;
        World &w = world();
        if (w.fishPolys)
        {
            sceVu0CopyVector(frame + 0x80, 0x1d55fa0);
            sceVu0CopyVector(frame + 0x90, 0x1d55fa0);
            Member(FVector, y, frame + 0x84) = (asFloat(Member(FVector, y, frame + 0x84)) + 40.0f).bits;
            Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) - 40.0f).bits;
            int hit = CheckHit(w.fishPolys, w.fishPolyCount, frame + 0x80, frame + 0x90, frame + 0xc0, 1, 0);
            if (hit >= 0)
            {
                sceVu0Normalize(frame + 0xd0, w.fishPolys + (((hit << 2) + hit) << 4) + 48);
                Float y = asFloat(Member(FVector, y, frame + 0xd4));
                if (y < 0.0f)
                    y = -y;
                Float f = asFloat(*Pointer<uint32_t>(0x2a1a64));
                if (y > f)
                    w.fishGroundLevel2 = (f + asFloat(*Pointer<uint32_t>(frame + 0xc4))).bits;
            }
            sceVu0CopyVector(frame + 0xa0, 0x1d55f50);
            sceVu0CopyVector(frame + 0xb0, 0x1d55f50);
            Member(FVector, y, frame + 0xa4) = (asFloat(Member(FVector, y, frame + 0xa4)) + 40.0f).bits;
            Member(FVector, y, frame + 0xb4) = (asFloat(Member(FVector, y, frame + 0xb4)) - 40.0f).bits;
            int hit2 = CheckHit(w.fishPolys, w.fishPolyCount, frame + 0xa0, frame + 0xb0, frame + 0xc0, 1, 0);
            if (hit2 >= 0)
            {
                sceVu0Normalize(frame + 0xd0, w.fishPolys + (((hit2 << 2) + hit2) << 4) + 48);
                Float y2 = asFloat(Member(FVector, y, frame + 0xd4));
                if (y2 < 0.0f)
                    y2 = -y2;
                if (y2 > asFloat(*Pointer<uint32_t>(0x2a1a64)))
                    w.fishGroundLevel = (1.0f + asFloat(*Pointer<uint32_t>(frame + 0xc4))).bits;
            }
        }
        Float fishGroundLevel = asFloat(w.fishGroundLevel);
        Float fishGroundLevel2 = asFloat(w.fishGroundLevel2);
        if (fishGroundLevel < fishGroundLevel2)
            w.fishLineHit = fishGroundLevel.bits;
        else
            w.fishLineHit = fishGroundLevel2.bits;
        Float fishWaterLevel = asFloat(w.fishWaterLevel);
        sceVu0CopyVector(0x1d56430, a0);
        rodTop().w = Float(1.0f).bits;
        fishhook().w = Float(1.0f).bits;
        for (int i = 0; turn(i < 24); i++)
        {
            int n = i << 4;
            int n2 = n + 0x1d56134;
            Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) + asFloat(*Pointer<uint32_t>(0x2a1a68))).bits;
            Member(FVector, w, uint32_t(n + 0x1d5613c)) = 0;
            int n3 = n + 0x1d55e30;
            sceVu0AddVector(n3, n3, n + 0x1d56130);
        }
        Float fishPull = asFloat(w.fishPull);
        fishLinePoints().points[23].y = (asFloat(fishLinePoints().points[23].y) + fishPull).bits;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int n4 = i2 << 4;
            int n5 = n4 + 0x1d56314;
            Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n5))) + (asFloat(*Pointer<uint32_t>(0x2a1a68)) + fishPull)).bits;
            Member(FVector, w, uint32_t(n4 + 0x1d5631c)) = 0;
            int n6 = n4 + 0x1d562b0;
            sceVu0AddVector(n6, n6, n4 + 0x1d56310);
        }
        for (int i3 = 0; turn(i3 < 4); i3++)
        {
            int n7 = i3 << 4;
            int n8 = n7 + 0x1d563d4;
            Member(FVector, y, uint32_t(n8)) = (asFloat(Member(FVector, y, uint32_t(n8))) + (asFloat(*Pointer<uint32_t>(0x2a1a68)) + fishPull)).bits;
            Member(FVector, w, uint32_t(n7 + 0x1d563dc)) = 0;
            int n9 = n7 + 0x1d56350;
            sceVu0AddVector(n9, n9, n7 + 0x1d563d0);
        }
        Float f2;
        int n10;
        int n11;
        Float distVector;
        Float f3;
        int n12;
        Pointer<FishLinePair> fishLinePair;
        int n13;
        Float distVector2;
        int n14;
        int n15;
        int n16;
        Pointer<FishLinePair> fishLinePair2;
        int n17;
        Float distVector4;
        int n18;
        int n19;
        for (int i4 = 0; turn(i4 < 16); i4++)
        {
            sceVu0CopyVector(0x1d55e30, 0x1d56430);
            sceVu0CopyVector(0x1d55fb0, 0x1d56430);
            for (int i5 = 1; turn(i5 < 24); i5++)
            {
                f2 = 0.5f;
                if (i5 == 23)
                    f2 = asFloat(*Pointer<uint32_t>(0x2a1874));
                n10 = ((i5 - 1) << 4) + 0x1d55e30;
                n11 = (i5 << 4) + 0x1d55e30;
                sceVu0SubVector(frame + 0xe0, n10, n11);
                distVector = DistVector(frame + 0xe0);
                f3 = distVector - asFloat(*Pointer<uint32_t>(0x2a1fa4));
                sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, (1.0f - f2) * f3 / distVector);
                sceVu0ScaleVector(frame + 0x100, frame + 0xe0, f2 * f3 / distVector);
                sceVu0SubVector(n10, n10, frame + 0xf0);
                sceVu0AddVector(n11, n11, frame + 0x100);
            }
            sceVu0CopyVector(0x1d562b0, 0x1d55fa0);
            for (int i6 = 0; turn(i6 < 3); i6++)
            {
                n12 = i6 << 3;
                fishLinePair = Pointer<FishLinePair>(n12 + 0x26af80);
                n13 = n12 + 0x26af84;
                sceVu0SubVector(frame + 0xe0, (fishLinePair->a << 4) + 0x1d562b0, (Member(FishLinePair, b, uint32_t(n13)) << 4) + 0x1d562b0);
                distVector2 = DistVector(frame + 0xe0);
                sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, 0.5f * (distVector2 - asFloat(Element(FishLinkLengths, lengths, uint32_t((i6 << 2) + 0x1d56340)))) / distVector2);
                n14 = (fishLinePair->a << 4) + 0x1d562b0;
                sceVu0SubVector(n14, n14, frame + 0xf0);
                n15 = (Member(FishLinePair, b, uint32_t(n13)) << 4) + 0x1d562b0;
                sceVu0AddVector(n15, n15, frame + 0xf0);
            }
            sceVu0SubVector(frame + 0xe0, 0x1d55f50, 0x1d56350);
            Float distVector3 = DistVector(frame + 0xe0);
            Float f4 = distVector3 * asFloat(*Pointer<uint32_t>(0x2a1a64)) / distVector3;
            sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, distVector3 * asFloat(*Pointer<uint32_t>(0x2a19f0)) / distVector3);
            sceVu0ScaleVector(frame + 0x100, frame + 0xe0, f4);
            sceVu0SubVector(0x1d55f50, 0x1d55f50, frame + 0xf0);
            sceVu0AddVector(0x1d56350, 0x1d56350, frame + 0x100);
            for (int i7 = 0; turn(i7 < 6); i7++)
            {
                n16 = i7 << 3;
                fishLinePair2 = Pointer<FishLinePair>(n16 + 0x26afa0);
                n17 = n16 + 0x26afa4;
                sceVu0SubVector(frame + 0xe0, (fishLinePair2->a << 4) + 0x1d56350, (Member(FishLinePair, b, uint32_t(n17)) << 4) + 0x1d56350);
                distVector4 = DistVector(frame + 0xe0);
                sceVu0ScaleVector(frame + 0xf0, frame + 0xe0, 0.5f * (distVector4 - asFloat(Element(FishLinkLengths, lengths, uint32_t((i7 << 2) + 0x1d56410)))) / distVector4);
                n18 = (fishLinePair2->a << 4) + 0x1d56350;
                sceVu0SubVector(n18, n18, frame + 0xf0);
                n19 = (Member(FishLinePair, b, uint32_t(n17)) << 4) + 0x1d56350;
                sceVu0AddVector(n19, n19, frame + 0xf0);
            }
            if (w.fishHook)
            {
                sceVu0CopyVector(0x1d55fa0, 0x1d56440);
                sceVu0CopyVector(0x1d562b0, 0x1d56440);
            }
            if (w.fishUki)
            {
                sceVu0CopyVector(0x1d55f50, 0x1d56450);
                sceVu0CopyVector(0x1d56350, 0x1d56450);
            }
        }
        for (int i8 = 0; turn(i8 < 24); i8++)
        {
            int n20 = i8 << 4;
            Pointer<FVector> fVector(n20 + 0x1d56130);
            int n21 = n20 + 0x1d55e30;
            int n22 = n20 + 0x1d55fb0;
            sceVu0SubVector(fVector.address, n21, n22);
            if (i8 != 23)
                sceVu0ScaleVector(fVector.address, fVector.address, asFloat(*Pointer<uint32_t>(0x2a1880)));
            else
                sceVu0ScaleVector(fVector.address, fVector.address, asFloat(*Pointer<uint32_t>(0x2a1a6c)));
            int n23 = n20 + 0x1d55e34;
            Float fishLineHit = asFloat(w.fishLineHit);
            if (asFloat(Member(FVector, y, uint32_t(n23))) < fishLineHit)
            {
                Member(FVector, y, uint32_t(n23)) = fishLineHit.bits;
                Float f5 = asFloat(*Pointer<uint32_t>(0x2a19c4));
                fVector->x = (asFloat(fVector->x) * f5).bits;
                int n24 = n20 + 0x1d56134;
                Member(FVector, y, uint32_t(n24)) = (asFloat(Member(FVector, y, uint32_t(n24))) * asFloat(*Pointer<uint32_t>(0x2a1a70))).bits;
                int n25 = n20 + 0x1d56138;
                Member(FVector, z, uint32_t(n25)) = (asFloat(Member(FVector, z, uint32_t(n25))) * f5).bits;
            }
            if (asFloat(Member(FVector, y, uint32_t(n23))) < fishWaterLevel)
            {
                sceVu0ScaleVector(fVector.address, fVector.address, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                if (i8 < 19)
                {
                    int n26 = n20 + 0x1d56134;
                    Member(FVector, y, uint32_t(n26)) = (asFloat(Member(FVector, y, uint32_t(n26))) + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                }
            }
            sceVu0CopyVector(n22, n21);
        }
        for (int i9 = 0; turn(i9 < 3); i9++)
        {
            int n27 = i9 << 4;
            Pointer<FVector> fVector2(n27 + 0x1d56310);
            int n28 = n27 + 0x1d562b0;
            int n29 = n27 + 0x1d562e0;
            sceVu0SubVector(fVector2.address, n28, n29);
            int n30 = n27 + 0x1d562b4;
            Float fishGroundLevel22 = asFloat(w.fishGroundLevel2);
            if (asFloat(Member(FVector, y, uint32_t(n30))) < fishGroundLevel22)
            {
                Member(FVector, y, uint32_t(n30)) = fishGroundLevel22.bits;
                fVector2->x = (asFloat(fVector2->x) * asFloat(*Pointer<uint32_t>(0x2a19f0))).bits;
                int n31 = n27 + 0x1d56314;
                Member(FVector, y, uint32_t(n31)) = (asFloat(Member(FVector, y, uint32_t(n31))) * asFloat(*Pointer<uint32_t>(0x2a1a74))).bits;
                int n32 = n27 + 0x1d56318;
                Member(FVector, z, uint32_t(n32)) = (asFloat(Member(FVector, z, uint32_t(n32))) * asFloat(*Pointer<uint32_t>(0x2a19f0))).bits;
            }
            sceVu0CopyVector(n29, n28);
            sceVu0ScaleVector(fVector2.address, fVector2.address, asFloat(*Pointer<uint32_t>(0x2a1a78)));
        }
        for (int i10 = 0; turn(i10 < 4); i10++)
        {
            int n33 = i10 << 4;
            Pointer<FVector> fVector3(n33 + 0x1d563d0);
            int n34 = n33 + 0x1d56350;
            int n35 = n33 + 0x1d56390;
            sceVu0SubVector(fVector3.address, n34, n35);
            int n36 = n33 + 0x1d56354;
            Float fishGroundLevel3 = asFloat(w.fishGroundLevel);
            if (asFloat(Member(FVector, y, uint32_t(n36))) < fishGroundLevel3)
            {
                Member(FVector, y, uint32_t(n36)) = fishGroundLevel3.bits;
                Float f6 = asFloat(*Pointer<uint32_t>(0x2a1890));
                fVector3->x = (asFloat(fVector3->x) * f6).bits;
                int n37 = n33 + 0x1d563d4;
                Member(FVector, y, uint32_t(n37)) = (asFloat(Member(FVector, y, uint32_t(n37))) * asFloat(*Pointer<uint32_t>(0x2a1a7c))).bits;
                int n38 = n33 + 0x1d563d8;
                Member(FVector, z, uint32_t(n38)) = (asFloat(Member(FVector, z, uint32_t(n38))) * f6).bits;
            }
            if (i10 && asFloat(Member(FVector, y, uint32_t(n36))) < fishWaterLevel && asFloat(ukip().points[0].y) < fishWaterLevel)
            {
                sceVu0ScaleVector(fVector3.address, fVector3.address, asFloat(*Pointer<uint32_t>(0x2a1890)));
                int n39 = n33 + 0x1d563d4;
                Member(FVector, y, uint32_t(n39)) = (asFloat(Member(FVector, y, uint32_t(n39))) + asFloat(*Pointer<uint32_t>(0x2a1a80))).bits;
            }
            Float y3 = asFloat(ukip().points[0].y);
            if (y3 < fishWaterLevel)
            {
                Float y4 = asFloat(Member(FVector, y, uint32_t(n36)));
                if (y4 >= fishWaterLevel)
                {
                    Float f7 = y3 - y4;
                    Float f8 = f7;
                    if (f7 < 0.0f)
                        f8 = -f7;
                    Float f9 = asFloat(*Pointer<uint32_t>(0x2a1890));
                    fVector3->x = (asFloat(fVector3->x) * f9).bits;
                    int n40 = n33 + 0x1d563d8;
                    Member(FVector, z, uint32_t(n40)) = (asFloat(Member(FVector, z, uint32_t(n40))) * f9).bits;
                    if (f7 < 0.0f)
                        f7 = -f7;
                    if (f7 > asFloat(*Pointer<uint32_t>(0x2a1894)))
                    {
                        int n41 = n33 + 0x1d563d4;
                        Member(FVector, y, uint32_t(n41)) = (asFloat(Member(FVector, y, uint32_t(n41))) + asFloat(*Pointer<uint32_t>(0x2a1a80)) * (fishWaterLevel - y3) / f8).bits;
                    }
                }
            }
            Float y5 = asFloat(Member(FVector, y, uint32_t(n36)));
            if (y5 < fishWaterLevel && y3 >= fishWaterLevel)
            {
                Float f10 = y5 - y3;
                if (f10 < 0.0f)
                    f10 = -f10;
                Float f11 = y3 - y5;
                if (f11 < 0.0f)
                    f11 = -f11;
                if (f11 > asFloat(*Pointer<uint32_t>(0x2a1894)))
                {
                    int n42 = n33 + 0x1d563d4;
                    Member(FVector, y, uint32_t(n42)) = (asFloat(Member(FVector, y, uint32_t(n42))) + asFloat(*Pointer<uint32_t>(0x2a1a80)) * (fishWaterLevel - y5) / f10).bits;
                }
            }
            sceVu0CopyVector(n35, n34);
            sceVu0ScaleVector(fVector3.address, fVector3.address, asFloat(*Pointer<uint32_t>(0x2a1a6c)));
        }
        Float fishWaterLevel2 = asFloat(w.fishWaterLevel2);
        w.fishGroundLevel = fishWaterLevel2.bits;
        w.fishGroundLevel2 = fishWaterLevel2.bits;
        w.fishLineHit = fishWaterLevel2.bits;
        w.fishUki = 0;
        w.fishHook = 0;
        w.fishPull = 0;
    }

    // float FishingGetWaterLevel(): the fishing spot's water level.
    DC_FUNCTION(0x1a91d0, "FishingGetWaterLevel__Fv", Float, FishingGetWaterLevel, ())
    {
        return asFloat(world().fishWaterLevel);
    }

    // void FishLineDraw(int): the fishing line drawn from the rod's tip to the float, bending down to the water
    // (fishWaterLevel).
    DC_ROUTINE(0x1ab0f0, "FishLineDraw__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ab134: goto L1ab134;
        case 0x1ab154: goto L1ab154;
        case 0x1ab164: goto L1ab164;
        case 0x1ab17c: goto L1ab17c;
        case 0x1ab190: goto L1ab190;
        case 0x1ab1ac: goto L1ab1ac;
        case 0x1ab1e8: goto L1ab1e8;
        case 0x1ab214: goto L1ab214;
        case 0x1ab2b8: goto L1ab2b8;
        case 0x1ab1f4: goto L1ab1f4;
        case 0x1ab2e4: goto L1ab2e4;
        case 0x1ab2f0: goto L1ab2f0;
        case 0x1ab2fc: goto L1ab2fc;
        case 0x1ab32c: goto L1ab32c;
        case 0x1ab3b0: goto L1ab3b0;
        case 0x1ab3c8: goto L1ab3c8;
        case 0x1ab3dc: goto L1ab3dc;
        case 0x1ab3f4: goto L1ab3f4;
        case 0x1ab408: goto L1ab408;
        case 0x1ab424: goto L1ab424;
        case 0x1ab438: goto L1ab438;
        case 0x1ab44c: goto L1ab44c;
        case 0x1ab474: goto L1ab474;
        case 0x1ab488: goto L1ab488;
        case 0x1ab4a0: goto L1ab4a0;
        case 0x1ab4b4: goto L1ab4b4;
        case 0x1ab4c0: goto L1ab4c0;
        case 0x1ab4e8: goto L1ab4e8;
        case 0x1ab56c: goto L1ab56c;
        case 0x1ab584: goto L1ab584;
        case 0x1ab59c: goto L1ab59c;
        case 0x1ab5b0: goto L1ab5b0;
        case 0x1ab5d0: goto L1ab5d0;
        case 0x1ab5ec: goto L1ab5ec;
        case 0x1ab604: goto L1ab604;
        case 0x1ab614: goto L1ab614;
        case 0x1ab62c: goto L1ab62c;
        case 0x1ab654: goto L1ab654;
        case 0x1ab668: goto L1ab668;
        case 0x1ab674: goto L1ab674;
        case 0x1ab69c: goto L1ab69c;
        case 0x1ab6b4: goto L1ab6b4;
        case 0x1ab6c8: goto L1ab6c8;
        case 0x1ab6d8: goto L1ab6d8;
        case 0x1ab6e8: goto L1ab6e8;
        case 0x1ab708: goto L1ab708;
        case 0x1ab714: goto L1ab714;
        default: break;
        }
        call.open(0x120, saves);
        r[16] = r[4];
        r[2].ud[0] = 0;
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6].ud[0] = sx(world().fishData);
        if (call.callGuest(8, 0x133070, 0x1ab134)) // CTextureManager::ReloadTexture
            return;
    L1ab134:
        r[18] = {};
        goto L1ab1e8;
        r[20] = r[2];
        r[4] = r[20];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x1ab154)) // sceVif1PkCnt
            return;
    L1ab154:
        r[4] = r[20];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1ab164)) // sceVif1PkOpenDirectCode
            return;
    L1ab164:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[20];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1ab17c)) // sceVif1PkOpenGifTag
            return;
    L1ab17c:
        r[4] = r[20];
        r[5] = {};
        r[6].ud[0] = 0x14a;
        if (call.callGuest(8, 0x121028, 0x1ab190)) // sceVif1PkAddGsAD
            return;
    L1ab190:
        r[4] = r[20];
        r[5].ud[0] = 1;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[2].ud[0] | 0x8080;
        if (call.callGuest(8, 0x121028, 0x1ab1ac)) // sceVif1PkAddGsAD
            return;
    L1ab1ac:
        r[6].ud[0] = sx(call.sp() + 0x118);
        dword(call, r[6].uw[0]) = dword(call, call.gpRelative(-0x7418));
        r[4].ud[0] = half(call, call.sp() + 0x118);
        r[2].ud[0] = 0 & 0xff;
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffff00f)) | r[3].ud[0];
        half(call, call.sp() + 0x118) = static_cast<uint16_t>(r[2].uw[0]);
        r[4] = r[20];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1ab1e8)) // sceVif1PkAddGsAD
            return;
    L1ab1e8:
        r[19] = {};
        goto L1ab2c0;
        for (;;)
        {
        L1ab1f4:
            r[21].ud[0] = sx(r[19].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d55e30;
            r[5].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[6] = {};
            if (call.callGuest(8, 0x12e290, 0x1ab214)) // MGRotTransPers
                return;
        L1ab214:
            r[17] = r[2];
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d55e34u + r[21].uw[0]);
            f[1] = DC_MEMBER(FishLinePoints, points[0].y, call.ram, r[2].uw[0]);
            f[0] = w.fishWaterLevel;
            r[2].ud[0] = 1;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab240;
            }
            r[2] = {};
        L1ab240:
            r[2].ud[0] = r[2].ud[0] & 0xff;
            r[5].ud[0] = 4;
            if (r[17].ud[0] != 0)
            {
                if (r[18].ud[0] != 0)
                    goto L1ab25c;
            }
            r[5].ud[0] = 0xc;
        L1ab25c:
            if (r[16].ud[0] != 0)
            {
                if (r[2].ud[0] != 0)
                    goto L1ab290;
                r[5].ud[0] = 0xc;
            }
            else
            {
                if (r[2].ud[0] != 0)
                    goto L1ab28c;
                r[2].ud[0] = sx(world().fishDrawAll);
                if (r[2].ud[0] == 0)
                {
                L1ab28c:
                    r[5].ud[0] = 0xc;
                }
            }
        L1ab290:
            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x1ab290)) // the port's native fishing-line site
                r[3].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70));
            goto L1ab2b8;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x78)) << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[20];
            if (call.callGuest(8, 0x121028, 0x1ab2b8)) // sceVif1PkAddGsAD
                return;
        L1ab2b8:
            r[18] = r[17];
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1ab2c0:
            r[2].ud[0] = sd(r[19].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ab1f4))
                return;
        }
        goto L1ab2fc;
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1ab2e4)) // sceVif1PkAddGsAD
            return;
    L1ab2e4:
        r[4] = r[20];
        if (call.callGuest(8, 0x120ed8, 0x1ab2f0)) // sceVif1PkCloseGifTag
            return;
    L1ab2f0:
        r[4] = r[20];
        if (call.callGuest(8, 0x120e90, 0x1ab2fc)) // sceVif1PkCloseDirectCode
            return;
    L1ab2fc:
        r[17].ud[0] = 1;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56350;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56360;
        r[2].ud[0] = 0x1d50000;
        r[7].ud[0] = 0x1d56370;
        r[2].ud[0] = 0x1d50000;
        r[8].ud[0] = 0x1d56380;
        if (call.callGuest(8, 0x122ff0, 0x1ab32c)) // VectorMax
            return;
    L1ab32c:
        if (r[16].ud[0] != 0)
        {
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
            f[0] = w.fishWaterLevel;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab380;
            }
            r[17] = {};
        }
        else
        {
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
            f[0] = w.fishWaterLevel;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab37c;
            }
            r[2].ud[0] = sx(world().fishDrawAll);
            if (r[2].ud[0] == 0)
            {
            L1ab37c:
                r[17] = {};
            }
        }
    L1ab380:
        r[2].ud[0] = sx(world().fishRodFrame);
        if (r[2].ud[0] != 0)
        {
            if (r[17].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56360;
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56370;
                if (call.callGuest(8, 0x1217a0, 0x1ab3b0)) // sceVu0AddVector
                    return;
            L1ab3b0:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[4];
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56380;
                if (call.callGuest(8, 0x1217a0, 0x1ab3c8)) // sceVu0AddVector
                    return;
            L1ab3c8:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[4];
                f[12] = gpWord(call, -0x7c90);
                if (call.callGuest(8, 0x1217e8, 0x1ab3dc)) // sceVu0ScaleVector
                    return;
            L1ab3dc:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56350;
                r[6].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x1217b8, 0x1ab3f4)) // sceVu0SubVector
                    return;
            L1ab3f4:
                r[18].ud[0] = sx(call.sp() + 0xb0);
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121648, 0x1ab408)) // sceVu0Normalize
                    return;
            L1ab408:
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0xbc) = 0;
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(call.sp() + 0x80);
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56360;
                if (call.callGuest(8, 0x1217b8, 0x1ab424)) // sceVu0SubVector
                    return;
            L1ab424:
                r[17].ud[0] = sx(call.sp() + 0xc0);
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121648, 0x1ab438)) // sceVu0Normalize
                    return;
            L1ab438:
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5] = r[18];
                r[6] = r[17];
                if (call.callGuest(8, 0x121600, 0x1ab44c)) // sceVu0OuterProduct
                    return;
            L1ab44c:
                DC_MEMBER(FMatrix, m03, call.ram, call.sp() + 0xac) = 0;
                DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xd8) = 0;
                DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0xd4) = 0;
                DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0xd0) = 0;
                DC_MEMBER(FMatrix, m33, call.ram, call.sp() + 0xdc) = 0x3f800000;
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d54a10;
                if (call.callGuest(8, 0x12a230, 0x1ab474)) // CFrameVu1::Initialize
                    return;
            L1ab474:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d54a10;
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x128560, 0x1ab488)) // C::SetTransMatrix
                    return;
            L1ab488:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d54a10;
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56350;
                if (call.callGuest(8, 0x127ee0, 0x1ab4a0)) // CFrame::SetPosition
                    return;
            L1ab4a0:
                r[4].ud[0] = sx(world().fishRodFrame);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d54a10;
                if (call.callGuest(8, 0x128180, 0x1ab4b4)) // C::SetReference
                    return;
            L1ab4b4:
                r[4].ud[0] = sx(world().fishRodFrame);
                if (call.callGuest(8, 0x12ed80, 0x1ab4c0)) // MGDraw
                    return;
            }
        }
    L1ab4c0:
        r[17].ud[0] = 1;
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d562b0;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d562c0;
        r[2].ud[0] = 0x1d50000;
        r[7].ud[0] = 0x1d562d0;
        if (call.callGuest(8, 0x122fd0, 0x1ab4e8)) // VectorMax
            return;
    L1ab4e8:
        if (r[16].ud[0] != 0)
        {
            f[1] = word(call, call.sp() + 0xf4);
            f[0] = w.fishWaterLevel;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab53c;
            }
            r[17] = {};
        }
        else
        {
            f[1] = word(call, call.sp() + 0xf4);
            f[0] = w.fishWaterLevel;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab538;
            }
            r[3].ud[0] = sx(world().fishDrawAll);
            if (r[3].ud[0] == 0)
            {
            L1ab538:
                r[17] = {};
            }
        }
    L1ab53c:
        r[3].ud[0] = sx(world().fishHookFrame);
        if (r[3].ud[0] != 0)
        {
            if (r[17].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d562c0;
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d562d0;
                if (call.callGuest(8, 0x1217a0, 0x1ab56c)) // sceVu0AddVector
                    return;
            L1ab56c:
                r[2].ud[0] = 0x3f000000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[4];
                if (call.callGuest(8, 0x1217e8, 0x1ab584)) // sceVu0ScaleVector
                    return;
            L1ab584:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d562b0;
                r[6].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x1217b8, 0x1ab59c)) // sceVu0SubVector
                    return;
            L1ab59c:
                r[17].ud[0] = sx(call.sp() + 0xb0);
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121648, 0x1ab5b0)) // sceVu0Normalize
                    return;
            L1ab5b0:
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0xbc) = 0;
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d562c0;
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d562b0;
                if (call.callGuest(8, 0x1217b8, 0x1ab5d0)) // sceVu0SubVector
                    return;
            L1ab5d0:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d562d0;
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d562b0;
                if (call.callGuest(8, 0x1217b8, 0x1ab5ec)) // sceVu0SubVector
                    return;
            L1ab5ec:
                r[16].ud[0] = sx(call.sp() + 0xc0);
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x80);
                r[6].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121600, 0x1ab604)) // sceVu0OuterProduct
                    return;
            L1ab604:
                r[4] = r[16];
                r[5] = r[16];
                if (call.callGuest(8, 0x121648, 0x1ab614)) // sceVu0Normalize
                    return;
            L1ab614:
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0xcc) = 0;
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5] = r[17];
                r[6] = r[16];
                if (call.callGuest(8, 0x121600, 0x1ab62c)) // sceVu0OuterProduct
                    return;
            L1ab62c:
                DC_MEMBER(FMatrix, m03, call.ram, call.sp() + 0xac) = 0;
                DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xd8) = 0;
                DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0xd4) = 0;
                DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0xd0) = 0;
                r[2].ud[0] = 0x3f800000;
                DC_MEMBER(FMatrix, m33, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                r[4].ud[0] = sx(world().fishHookFrame);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x128560, 0x1ab654)) // C::SetTransMatrix
                    return;
            L1ab654:
                r[4].ud[0] = sx(world().fishHookFrame);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d562b0;
                if (call.callGuest(8, 0x127ee0, 0x1ab668)) // CFrame::SetPosition
                    return;
            L1ab668:
                r[4].ud[0] = sx(world().fishHookFrame);
                if (call.callGuest(8, 0x12ed80, 0x1ab674)) // MGDraw
                    return;
            L1ab674:
                r[3].ud[0] = sx(world().fishEsaHook);
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[2].ud[0] = 0x1d50000;
                    r[5].ud[0] = 0x1d562b0;
                    r[2].ud[0] = 0x1d50000;
                    r[6].ud[0] = 0x1d562c0;
                    if (call.callGuest(8, 0x1217a0, 0x1ab69c)) // sceVu0AddVector
                        return;
                L1ab69c:
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[5] = r[4];
                    r[2].ud[0] = 0x1d50000;
                    r[6].ud[0] = 0x1d562d0;
                    if (call.callGuest(8, 0x1217a0, 0x1ab6b4)) // sceVu0AddVector
                        return;
                L1ab6b4:
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[5] = r[4];
                    f[12] = gpWord(call, -0x7c8c);
                    if (call.callGuest(8, 0x1217e8, 0x1ab6c8)) // sceVu0ScaleVector
                        return;
                L1ab6c8:
                    r[4].ud[0] = sx(world().fishEsaHook);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x128560, 0x1ab6d8)) // C::SetTransMatrix
                        return;
                L1ab6d8:
                    r[4].ud[0] = sx(world().fishEsaHook);
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x127ee0, 0x1ab6e8)) // CFrame::SetPosition
                        return;
                L1ab6e8:
                    r[2].ud[0] = 0;
                    r[3].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5] = r[2];
                    r[6].ud[0] = sx(world().fishEsaArg);
                    if (call.callGuest(8, 0x133070, 0x1ab708)) // CTextureManager::ReloadTexture
                        return;
                L1ab708:
                    r[4].ud[0] = sx(world().fishEsaHook);
                    if (call.callGuest(8, 0x12ed80, 0x1ab714)) // MGDraw
                        return;
                }
            }
        }
    L1ab714:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x1ab0f0, 0x1ab134, 0x1ab154, 0x1ab164, 0x1ab17c, 0x1ab190, 0x1ab1ac, 0x1ab1e8, 0x1ab214, 0x1ab2b8,
               0x1ab1f4, 0x1ab2e4, 0x1ab2f0, 0x1ab2fc, 0x1ab32c, 0x1ab3b0, 0x1ab3c8, 0x1ab3dc, 0x1ab3f4, 0x1ab408,
               0x1ab424, 0x1ab438, 0x1ab44c, 0x1ab474, 0x1ab488, 0x1ab4a0, 0x1ab4b4, 0x1ab4c0, 0x1ab4e8, 0x1ab56c,
               0x1ab584, 0x1ab59c, 0x1ab5b0, 0x1ab5d0, 0x1ab5ec, 0x1ab604, 0x1ab614, 0x1ab62c, 0x1ab654, 0x1ab668,
               0x1ab674, 0x1ab69c, 0x1ab6b4, 0x1ab6c8, 0x1ab6d8, 0x1ab6e8, 0x1ab708, 0x1ab714);

    // void FishLineInit(float *): the fishing line's points set from the rod's tip, its hook and float.
    DC_FUNCTION(0x1a9bf0, "FishLineInit__FPf", void, FishLineInit, (int a0))
    {
        Frame<0x50> frame;
        World &w = world();
        w.fishUki = 0;
        w.fishHook = 0;
        w.fishPull = 0;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26afd0);
        sceVu0CopyVector(0x1d56430, a0);
        sceVu0CopyVector(frame + 0x30, a0);
        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
        for (int i = 0; turn(i < 24); i++)
        {
            int n = i << 4;
            sceVu0CopyVector(n + 0x1d55e30, frame + 0x30);
            sceVu0CopyVector(n + 0x1d55fb0, frame + 0x30);
            sceVu0CopyVector(n + 0x1d56130, frame + 0x40);
            Member(FVector, y, frame + 0x34) = (asFloat(Member(FVector, y, frame + 0x34)) - asFloat(*Pointer<uint32_t>(0x2a1fa4))).bits;
        }
        for (int i2 = 0; turn(i2 < 3); i2++)
            sceVu0CopyVector((i2 << 4) + 0x1d562b0, 0x1d55fa0);
        for (int i3 = 1; turn(i3 < 3); i3++)
        {
            int n2 = (i3 << 4) + 0x1d562b4;
            Member(HookPoints, points[0].y, uint32_t(n2)) = (asFloat(Member(HookPoints, points[0].y, uint32_t(n2))) - 2.0f).bits;
        }
        hookp().points[1].x = (asFloat(hookp().points[1].x) - 1.0f).bits;
        hookp().points[2].x = (asFloat(hookp().points[2].x) + 1.0f).bits;
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            int n3 = i4 << 4;
            sceVu0CopyVector(n3 + 0x1d562e0, n3 + 0x1d562b0);
            sceVu0CopyVector(n3 + 0x1d56310, frame + 0x40);
        }
        for (int i5 = 0; turn(i5 < 3); i5++)
        {
            int n4 = i5 << 3;
            Element(FishLinkLengths, lengths, uint32_t((i5 << 2) + 0x1d56340)) = DistVector2((Pointer<FishLinePair>(n4 + 0x26af80)->a << 4) + 0x1d562b0, (Member(FishLinePair, b, uint32_t(n4 + 0x26af84)) << 4) + 0x1d562b0).bits;
        }
        for (int i6 = 0; turn(i6 < 4); i6++)
            sceVu0CopyVector((i6 << 4) + 0x1d56350, 0x1d55f50);
        for (int i7 = 1; turn(i7 < 4); i7++)
        {
            int n5 = (i7 << 4) + 0x1d56354;
            Member(Ukip, points[0].y, uint32_t(n5)) = (asFloat(Member(Ukip, points[0].y, uint32_t(n5))) - asFloat(*Pointer<uint32_t>(0x2a190c))).bits;
        }
        ukip().points[1].z = (asFloat(ukip().points[1].z) + asFloat(*Pointer<uint32_t>(0x2a1910))).bits;
        Float f = asFloat(*Pointer<uint32_t>(0x2a190c));
        ukip().points[2].x = (asFloat(ukip().points[2].x) + f).bits;
        ukip().points[2].z = (asFloat(ukip().points[2].z) - 0.5f).bits;
        ukip().points[3].x = (asFloat(ukip().points[3].x) - f).bits;
        ukip().points[3].z = (asFloat(ukip().points[3].z) - 0.5f).bits;
        for (int i8 = 0; turn(i8 < 4); i8++)
        {
            int n6 = i8 << 4;
            sceVu0CopyVector(n6 + 0x1d56390, n6 + 0x1d56350);
            sceVu0CopyVector(n6 + 0x1d563d0, frame + 0x40);
        }
        int i9 = 0;
        for (;;)
        {
            if (i9 >= 6)
                return;
            loopTurned();
            int n7 = i9 << 3;
            Element(FishLinkLengths, lengths, uint32_t((i9 << 2) + 0x1d56410)) = DistVector2((Pointer<FishLinePair>(n7 + 0x26afa0)->a << 4) + 0x1d56350, (Member(FishLinePair, b, uint32_t(n7 + 0x26afa4)) << 4) + 0x1d56350).bits;
            i9++;
        }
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
        sceVu0SubVector(frame + 0x20, a0, 0x1d56350);
        int n = frame + 0x20;
        sceVu0ScaleVector(n, n, a1);
        sceVu0AddVector(0x1d56450, 0x1d56350, frame + 0x20);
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
        sceVu0SubVector(frame + 0x20, a0, 0x1d562b0);
        int n = frame + 0x20;
        sceVu0ScaleVector(n, n, a1);
        sceVu0AddVector(0x1d56440, 0x1d562b0, frame + 0x20);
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
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = 208;
        Member(IntRect, w, frame + 0x28) = a2;
        Member(IntRect, h, frame + 0x2c) = 40;
        Pointer<IntRect>(frame + 0x10)->x = a0;
        Member(IntRect, y, frame + 0x14) = a1;
        Member(IntRect, w, frame + 0x18) = a2;
        Member(IntRect, h, frame + 0x1c) = 40;
        DrawMenu2DSprite(world().fishRecordTexture, frame + 0x10, frame + 0x20, a3);
    }

    // void FishExchangeItemDraw(int, int, int): the fish points' exchange items drawn.
    DC_FUNCTION(0x1f2480, "FishExchangeItemDraw__Fiii", void, FishExchangeItemDraw, (int a0, int a1, int a2))
    {
        Frame<0x170> frame;
        World &w = world();
        MenuTextureReload(w.fishMenu.textureBlock);
        int alreadyGetMardanWeapon = AlreadyGetMardanWeapon();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int partySize = int8_t(dngStatus->partySize);
        if (partySize <= 0)
            partySize = 1;
        int i = partySize + 25;
        if (alreadyGetMardanWeapon == 1)
            i++;
        Pointer<IntRect>(frame + 0xf0)->x = 0;
        Member(IntRect, y, frame + 0xf4) = 0;
        Member(IntRect, w, frame + 0xf8) = 352;
        Member(IntRect, h, frame + 0xfc) = 208;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        Member(IntRect, y, frame + 0xe4) = a1;
        Member(IntRect, w, frame + 0xe8) = 352;
        Member(IntRect, h, frame + 0xec) = 208;
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0xe0, frame + 0xf0, a2);
        Float f = Float(i);
        int n = a0 + 324;
        int fptosi2 = fptosi(Float(a1 + 40) + Float(w.fishMenu.half18) * (126.0f / f));
        Float f2 = Float(630) / f - 8.0f;
        Pointer<IntRect>(frame + 0xa0)->x = 240;
        int n2 = frame + 0xa4;
        Member(IntRect, y, uint32_t(n2)) = 208;
        Member(IntRect, w, frame + 0xa8) = 8;
        Member(IntRect, h, frame + 0xac) = 4;
        Pointer<IntRect>(frame + 0x100)->x = n;
        Member(IntRect, y, frame + 0x104) = fptosi2;
        Member(IntRect, w, frame + 0x108) = 8;
        Member(IntRect, h, frame + 0x10c) = 4;
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0x100, frame + 0xa0, a2);
        Member(IntRect, y, uint32_t(n2)) += 4;
        Pointer<IntRect>(frame + 0x110)->x = n;
        Member(IntRect, y, frame + 0x114) = fptosi2 + 4;
        Member(IntRect, w, frame + 0x118) = 8;
        Member(IntRect, h, frame + 0x11c) = fptosi(f2);
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0x110, frame + 0xa0, a2);
        Member(IntRect, y, uint32_t(n2)) += 4;
        Pointer<IntRect>(frame + 0x120)->x = n;
        Member(IntRect, y, frame + 0x124) = fptosi(Float(fptosi2 + 4) + f2);
        Member(IntRect, w, frame + 0x128) = 8;
        Member(IntRect, h, frame + 0x12c) = 4;
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0x120, frame + 0xa0, a2);
        int n3 = a0 + 22;
        int i2 = a1 + 20;
        int i3 = 0;
        while (turn(i3 < 5))
        {
            Pointer<FishExchangeItem> exchangeItemList(GetExchangeItemList(w.fishMenu.half18 + i3));
            if (alreadyGetMardanWeapon == 1 && i3 == 4 && w.fishMenu.half18 + 4 == i)
                exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(32));
            DrawIconParts(exchangeItemList->item, n3, i2, a1, a1 + 206, a2, 0);
            Pointer<IntRect>(frame + 0x140)->x = 480;
            Member(IntRect, y, frame + 0x144) = 236;
            Member(IntRect, w, frame + 0x148) = 32;
            Member(IntRect, h, frame + 0x14c) = 20;
            Pointer<IntRect>(frame + 0x130)->x = n3 + 260;
            Member(IntRect, y, frame + 0x134) = i2 + 8;
            Member(IntRect, w, frame + 0x138) = 32;
            Member(IntRect, h, frame + 0x13c) = 20;
            DrawMenu2DSprite(w.fishRecordTexture, frame + 0x130, frame + 0x140, a2);
            int n4 = frame + 0xb0;
            *Pointer<Quad>(n4) = *Pointer<Quad>(0x292a90);
            DrawMenuNumber(exchangeItemList->points, n3 + 262, i2 + 6, w.fishRecordTexture, n4, 1, a2);
            if (i3 >= 0 && i3 < 10)
            {
                int n5 = i3 << 3;
                Pointer<MesLinePos>(n5 + 0x1da6a20)->x = n3 + 36;
                Member(MesLinePos, y, uint32_t(n5 + 0x1da6a24)) = i2 + 4;
            }
            i3++;
            i2 += 34;
        }
        int n6 = w.fishMenu.half14 - w.fishMenu.half18;
        int n7 = a1 + 20 + (((n6 << 4) + n6) << 1);
        int n8 = n3 - 28;
        if (w.fishMenu.half16 == 4)
        {
            n8 = 242;
            n7 = (w.fishMenu.half12 << 5) + 258;
        }
        int fptosi3 = fptosi(Float(n7 - w.fishMenu.word0C) / 4.0f);
        w.fishMenu.word0C += fptosi3;
        if (abs(w.fishMenu.word0C - n7) < 2)
            w.fishMenu.word0C = n7;
        int word0C = w.fishMenu.word0C;
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpWinLangOffset(frame + 0x158, frame + 0x15c, frame + 0x164, frame + 0x160);
        int fptosi4 = fptosi(asFloat(Member(FishExchangeItemDrawFrame, helpX, frame + 0x158)));
        int fptosi5 = fptosi(asFloat(Member(FishExchangeItemDrawFrame, helpY, frame + 0x15c)));
        MenuHelpWinDraw(fptosi4, fptosi5, asFloat(Member(FishExchangeItemDrawFrame, helpW, frame + 0x164)), asFloat(Member(FishExchangeItemDrawFrame, helpH, frame + 0x160)), 128);
        GetMainMenuRightHelpMsgLangOffset(frame + 0x168, frame + 0x16c);
        commonMenuMes2().alpha = a2;
        commonMenuMes2().x = fptosi(asFloat(Member(FishExchangeItemDrawFrame, helpX, frame + 0x158)) + Float(int(Member(FishExchangeItemDrawFrame, msgX, frame + 0x168))));
        commonMenuMes2().y = fptosi(asFloat(Member(FishExchangeItemDrawFrame, helpY, frame + 0x15c)) + Float(int(Member(FishExchangeItemDrawFrame, msgY, frame + 0x16c))));
        ClsMes_Step(0x1da2350);
        ClsMes_DrawMesWin(0x1da2350);
        atoraNameMes().alpha = a2;
        ClsMes_Step(0x1da52d0);
        ClsMes_DrawMesWin(0x1da52d0);
        int word08 = w.fishMenu.word08;
        if (commonMenuMes3().number != word08)
        {
            commonMenuMes3().number = word08;
            int numberKeta = GetNumberKeta(word08);
            commonMenuMes3().mesId = -1;
            ClsMes_MakeMesWin(0x1da3b10, numberKeta + 205);
        }
        commonMenuMes3().alpha = a2;
        commonMenuMes3().x = 70;
        commonMenuMes3().y = 320;
        ClsMes_Step(0x1da3b10);
        ClsMes_DrawMesWin(0x1da3b10);
        int half16 = w.fishMenu.half16;
        if (half16 == 4 || half16 == 5)
        {
            AllFadeForMenu(64);
            if (w.fishMenu.half16 == 4)
            {
                Pointer<IntRect>(frame + 0xc0)->x = 272;
                int n9 = frame + 0xc4;
                Member(IntRect, y, uint32_t(n9)) = 258;
                Member(IntRect, w, frame + 0xc8) = 96;
                Member(IntRect, h, frame + 0xcc) = 31;
                Pointer<IntRect>(frame + 0xd0)->x = 416;
                int n10 = frame + 0xd4;
                Member(IntRect, y, uint32_t(n10)) = 0;
                Member(IntRect, w, frame + 0xd8) = 96;
                Member(IntRect, h, frame + 0xdc) = 32;
                MenuTextureReload(w.fishMenu.textureBlock);
                DrawMenu2DSprite(w.fishRecordTexture, frame + 0xc0, frame + 0xd0, 128);
                Member(IntRect, y, uint32_t(n9)) += 32;
                Member(IntRect, y, uint32_t(n10)) = 32;
                DrawMenu2DSprite(w.fishRecordTexture, frame + 0xc0, frame + 0xd0, 128);
                commonMenuMes1().anchorMode = 5;
            }
            else
                commonMenuMes1().anchorMode = 5;
            MenuTextureReload(commonMenuMes1().fontTexture);
            commonMenuMes1().fitToText = 1;
            commonMenuMes1().x = 220;
            commonMenuMes1().y = 140;
            ClsMes_Step(0x1da0b90);
            ClsMes_DrawMesWin(0x1da0b90);
        }
        if (w.fishMenu.half16 == 5)
            return;
        DrawMenuObjectVibe(n8, word0C, 1, 64);
    }

    // void FishRecordTextureEnter(): the fish record board's textures sent.
    DC_FUNCTION(0x1f3000, "FishRecordTextureEnter__Fv", void, FishRecordTextureEnter, ())
    {
        Frame<0x50> frame;
        World &w = world();
        if (ReadBGSync())
            return;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int i = 0x292ac0;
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
        int textureBlock = w.fishRecord.textureBlock;
        Member(TextureFileEntry, slot, frame + 0x24) = textureBlock;
        Member(TextureFileEntry, slot, frame + 0x30) = textureBlock;
        Pointer<TextureFileEntry>(frame + 0x2c)->name = GetPackFile2(readBGFile->data, 0x29d478, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.fishRecord.textureBlock);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x20);
        w.fishRecordTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d488, -1);
        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29d440, 0));
        commonMenuMes2().mesId = -1;
        atoraNameMes().mesId = -1;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 5)
            {
                ClsMes_MakeMesWin(0x1da52d0, 200);
                w.fishRecord.alpha = 126;
                w.fishRecord.texturesEntered = 1;
                return;
            }
            loopTurned();
            Pointer<SaveFishRank> fishingRankData(GetFishingRankData(w.fishRecord.row + i4));
            if (fishingRankData)
                Element(ClsMes, textVars, uint32_t((i4 << 2) + 0x1da69b0)) = GetFishMsgNo(fishingRankData->fish);
            else
                Element(ClsMes, textVars, uint32_t((i4 << 2) + 0x1da69b0)) = 0;
            i4++;
        }
    }

    // void FishRecordViewBoard(int, int, int): the fish record board drawn.
    DC_FUNCTION(0x1f35f0, "FishRecordViewBoard__Fiii", void, FishRecordViewBoard, (int a0, int a1, int a2))
    {
        Frame<0x1a0> frame;
        World &w = world();
        MenuTextureReload(w.fishMenu.textureBlock);
        Pointer<IntRect>(frame + 0xf0)->x = 0;
        Member(IntRect, y, frame + 0xf4) = 0;
        Member(IntRect, w, frame + 0xf8) = 352;
        Member(IntRect, h, frame + 0xfc) = 208;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        Member(IntRect, y, frame + 0xe4) = a1;
        Member(IntRect, w, frame + 0xe8) = 352;
        Member(IntRect, h, frame + 0xec) = 208;
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0xe0, frame + 0xf0, a2);
        int n = a1 - 14;
        int i = a0 + 16;
        Pointer<IntRect>(frame + 0xa0)->x = 352;
        int n2 = frame + 0xa4;
        Member(IntRect, y, uint32_t(n2)) = 26;
        int n3 = frame + 0xa8;
        Member(IntRect, w, uint32_t(n3)) = 68;
        int n4 = frame + 0xac;
        Member(IntRect, h, uint32_t(n4)) = 28;
        int n5 = frame + 0x190;
        Float xStep2 = asFloat(fishRecordXSteps().xStep2);
        *Pointer<uint64_t>(n5) = *Pointer<uint64_t>(0x292ae8);
        Member(FishRecordViewBoardFrame, xSteps[2], uint32_t(n5 + 8)) = xStep2.bits;
        int i2 = 0;
        while (turn(i2 < 3))
        {
            if (i2 == 2)
                Member(IntRect, w, uint32_t(n3)) = 116;
            Pointer<IntRect>(frame + 0x100)->x = i;
            Member(IntRect, y, frame + 0x104) = n;
            Member(IntRect, w, frame + 0x108) = Member(IntRect, w, uint32_t(n3));
            Member(IntRect, h, frame + 0x10c) = Member(IntRect, h, uint32_t(n4)) - 1;
            DrawMenu2DSprite(w.fishRecordTexture, frame + 0x100, frame + 0xa0, a2);
            i += int(Pointer<FishRecordViewBoardFrame>(frame + 0)->xSteps[i2]);
            i2++;
            Member(IntRect, y, uint32_t(n2)) += Member(IntRect, h, uint32_t(n4));
        }
        int n6 = a0 + 324;
        int fptosi2 = fptosi(Float(a1 + 42) + asFloat(*Pointer<uint32_t>(0x2a1b08)) * Float(w.fishRecord.row));
        Pointer<IntRect>(frame + 0xb0)->x = 272;
        int n7 = frame + 0xb4;
        Member(IntRect, y, uint32_t(n7)) = 208;
        Member(IntRect, w, frame + 0xb8) = 8;
        Member(IntRect, h, frame + 0xbc) = 4;
        Pointer<IntRect>(frame + 0x110)->x = n6;
        Member(IntRect, y, frame + 0x114) = fptosi2;
        Member(IntRect, w, frame + 0x118) = 8;
        Member(IntRect, h, frame + 0x11c) = 4;
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0x110, frame + 0xb0, a2);
        Member(IntRect, y, uint32_t(n7)) += 4;
        Pointer<IntRect>(frame + 0x120)->x = n6;
        Member(IntRect, y, frame + 0x124) = fptosi2 + 4;
        Member(IntRect, w, frame + 0x128) = 8;
        Member(IntRect, h, frame + 0x12c) = fptosi(23.5f);
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0x120, frame + 0xb0, a2);
        Member(IntRect, y, uint32_t(n7)) += 4;
        Pointer<IntRect>(frame + 0x130)->x = n6;
        Member(IntRect, y, frame + 0x134) = fptosi(Float(fptosi2 + 4) + 23.5f);
        Member(IntRect, w, frame + 0x138) = 8;
        Member(IntRect, h, frame + 0x13c) = 4;
        DrawMenu2DSprite(w.fishRecordTexture, frame + 0x130, frame + 0xb0, a2);
        int n8 = a0 + 18;
        int i3 = a1 + 6;
        int i4 = 0;
        while (turn(i4 < 5))
        {
            int n9 = w.fishRecord.row + i4;
            Pointer<SaveFishRank> fishingRankData(GetFishingRankData(n9));
            *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x292b00);
            int column = w.fishRecord.column;
            if (n9 == column)
                Member(ScreenRect, y, frame + 0xc4) += Member(ScreenRect, height, frame + 0xcc);
            Pointer<IntRect>(frame + 0xd0)->x = 352;
            Member(IntRect, y, frame + 0xd4) = 0;
            int n10 = frame + 0xd8;
            Member(IntRect, w, uint32_t(n10)) = 32;
            int n11 = frame + 0xdc;
            Member(IntRect, h, uint32_t(n11)) = 27;
            int n12 = n8 + 16;
            if (n9)
            {
                Pointer<IntRect>(frame + 0xd0)->x += 32;
                if (n9 == column)
                    Pointer<IntRect>(frame + 0xd0)->x += 32;
            }
            Pointer<IntRect>(frame + 0x140)->x = n12;
            Member(IntRect, y, frame + 0x144) = i3 + 20;
            Member(IntRect, w, frame + 0x148) = Member(IntRect, w, uint32_t(n10));
            Member(IntRect, h, frame + 0x14c) = Member(IntRect, h, uint32_t(n11)) - 1;
            DrawMenu2DSprite(w.fishRecordTexture, frame + 0x140, frame + 0xd0, a2);
            int i5 = n12 + 20;
            if (GetNumberKeta(n9 + 1) >= 2)
                i5 += int(Member(ScreenRect, width, frame + 0xc8)) >> 1;
            DrawMenuNumber(n9 + 1, i5, i3 + 24, w.fishRecordTexture, frame + 0xc0, 1, a2);
            int fptosi3 = 0;
            if (fishingRankData)
                fptosi3 = fptosi(asFloat(fishingRankData->size));
            if (fptosi3 > 0)
            {
                DrawMenuNumber(fptosi3, n8 + 254, i3 + 24, w.fishRecordTexture, frame + 0xc0, 1, a2);
                int height = Member(ScreenRect, height, frame + 0xcc);
                int width = Member(ScreenRect, width, frame + 0xc8);
                int n13 = width << 1;
                int y = Member(ScreenRect, y, frame + 0xc4);
                Pointer<IntRect>(frame + 0x160)->x = Pointer<ScreenRect>(frame + 0xc0)->x + (((width << 2) + width) << 1);
                Member(IntRect, y, frame + 0x164) = y;
                Member(IntRect, w, frame + 0x168) = n13;
                Member(IntRect, h, frame + 0x16c) = height;
                Pointer<IntRect>(frame + 0x150)->x = n8 + 254;
                Member(IntRect, y, frame + 0x154) = i3 + 22;
                Member(IntRect, w, frame + 0x158) = n13;
                Member(IntRect, h, frame + 0x15c) = height;
                DrawMenu2DSprite(w.fishRecordTexture, frame + 0x150, frame + 0x160, a2);
                if (i4 >= 0 && i4 < 10)
                {
                    int n14 = i4 << 3;
                    Pointer<MesLinePos>(n14 + 0x1da6a20)->x = n8 + 62;
                    Member(MesLinePos, y, uint32_t(n14 + 0x1da6a24)) = i3 + 20;
                }
            }
            i4++;
            i3 += 34;
        }
        if (GetMardanGareyanFlag())
        {
            Pointer<IntRect>(frame + 0x180)->x = 472;
            Member(IntRect, y, frame + 0x184) = 180;
            Member(IntRect, w, frame + 0x188) = 40;
            Member(IntRect, h, frame + 0x18c) = 40;
            Pointer<IntRect>(frame + 0x170)->x = a0 + 308;
            Member(IntRect, y, frame + 0x174) = a1 + 182;
            Member(IntRect, w, frame + 0x178) = 40;
            Member(IntRect, h, frame + 0x17c) = 40;
            DrawMenu2DSprite(w.fishRecordTexture, frame + 0x170, frame + 0x180, a2);
        }
        int n15 = w.fishRecord.column - w.fishRecord.row;
        int n16 = a1 + 20 + (((n15 << 4) + n15) << 1);
        int n17 = a0 - 6;
        int fptosi4 = fptosi(Float(n16 - w.fishRecord.alpha) / 4.0f);
        w.fishRecord.alpha += fptosi4;
        if (abs(w.fishRecord.alpha - n16) < 2)
            w.fishRecord.alpha = n16;
        int alpha = w.fishRecord.alpha;
        MenuTextureReload(commonMenuMes2().fontTexture);
        atoraNameMes().alpha = a2;
        ClsMes_Step(0x1da52d0);
        ClsMes_DrawMesWin(0x1da52d0);
        DrawMenuObjectVibe(n17, alpha, 1, 64);
    }

    // void LoadFish(CFish *, int, int, CDataAlloc2<1> *, int): a fish loaded (its model and motions).
    DC_FUNCTION(0x2411e0, "LoadFish__FP5CFishiiP14CDataAlloc2<1>i", void, LoadFish, (Pointer<CFish> a0, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        if (a1 < 0)
            return;
        if (a1 >= 18)
            return;
        LoadFile(0x29fc98, w.readBuffer, 0);
        CFish_Initialize(a0);
        callAt<void>(Pointer<CCharacterVtbl>(a0->firstModelVtable)->loadPackData3, int(a0.address + 160), int(w.readBuffer), int(0x29fca8), a3, a2, a3, a4, 0);
        at_1033b0(a0.address + 4, (((a1 << 3) + a1) << 3) + 0x296050, 72);
        CFish_SetScale(a0);
        a0->kind = a1;
    }

    // ExitFishRecord(): it calls CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpTextureList,
    // CGamePad::AutoRepeatOff, CGamePad::MenuModeOff.
    DC_FUNCTION(0x1f2fa0, "ExitFishRecord__Fv", int, ExitFishRecord, ())
    {
        CTextureManager_DeleteTextureBlock(0x1c75870, world().fishRecord.textureBlock);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
        return 0x1cc0000;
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
        if (CGamePad_Down(0x1cbc540, 8202))
        {
            w.fishRecord.row += 5;
            w.fishRecord.column += 5;
            if (w.fishRecord.row >= 17)
                w.fishRecord.row = 15;
            if (w.fishRecord.column >= 19)
                w.fishRecord.column = 19;
        }
        if (CGamePad_Down(0x1cbc540, 32773))
        {
            w.fishRecord.row -= 5;
            w.fishRecord.column -= 5;
            if (w.fishRecord.column < 0 || w.fishRecord.row < 0)
            {
                w.fishRecord.column = 0;
                w.fishRecord.row = 0;
            }
        }
        if (CGamePad_Down(0x1cbc540, 4096))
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
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            w.fishRecord.column++;
            if (w.fishRecord.column >= 19)
                w.fishRecord.column = 19;
            int row2 = w.fishRecord.row;
            if (row2 < w.fishRecord.column - 4)
            {
                w.fishRecord.row = row2 + 1;
                if (w.fishRecord.row >= 17)
                    w.fishRecord.row = 16;
            }
        }
        if (CGamePad_Down(0x1cbc540, 32))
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
                ClsMes_MakeMesWin(0x1da52d0, 200);
                return 0;
            }
            loopTurned();
            Pointer<SaveFishRank> fishingRankData(GetFishingRankData(w.fishRecord.row + i));
            if (fishingRankData)
                Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da69b0)) = GetFishMsgNo(fishingRankData->fish);
            else
                Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da69b0)) = 0;
            i++;
        }
    }

    // CEditGround::MuskaRequest(CMapParts (**)[64]): it calls CEditGround::CheckPartsRect,
    // CEditGround::GetRectDirParts, CheckRot, CEditPartsInfo::GetCompEvent, CEditGround::GetRectParts,
    // CMapParts::GetRotY.
    DC_FUNCTION(0x1a7920, "MuskaRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_MuskaRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0xe0> frame;
        *Pointer<uint32_t>(self->partsInfo) = 9;
        if (!self->areas[0])
            return;
        if (a1->parts[0] && a1->parts[512])
        {
            Pointer<IntRect>(frame + 0xc0)->x = 1;
            Member(IntRect, y, frame + 0xc4) = 0;
            Member(IntRect, w, frame + 0xc8) = 6;
            Member(IntRect, h, frame + 0xcc) = 3;
            if (CEditGround_CheckPartsRect(self, 0, 0, frame + 0xc0))
            {
                Member(IntRect, h, frame + 0x3c) = 0;
                Member(IntRect, w, frame + 0x38) = 0;
                Member(IntRect, y, frame + 0x34) = 0;
                Pointer<IntRect>(frame + 0x30)->x = 0;
                CEditGround_GetRectDirParts(self, frame + 0x30, a1->parts[0], 2, 14);
                if (CEditGround_CheckPartsRect(self, 8, 0, frame + 0x30) && CheckRot(a1->parts[0], a1->parts[512], 1) && CEditPartsInfo_GetCompEvent(self->partsInfo, 0))
                    Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
            }
        }
        if (a1->parts[64] && a1->parts[640])
        {
            Member(IntRect, h, frame + 0x4c) = 0;
            Member(IntRect, w, frame + 0x48) = 0;
            Member(IntRect, y, frame + 0x44) = 0;
            Pointer<IntRect>(frame + 0x40)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0x40, a1->parts[64], 2, 14);
            if (CEditGround_CheckPartsRect(self, 10, 0, frame + 0x40) && CheckRot(a1->parts[64], a1->parts[640], 1))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[1] = 1;
        }
        if (a1->parts[128] && a1->parts[576])
        {
            Member(IntRect, h, frame + 0x5c) = 0;
            Member(IntRect, w, frame + 0x58) = 0;
            Member(IntRect, y, frame + 0x54) = 0;
            Pointer<IntRect>(frame + 0x50)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0x50, a1->parts[128], 2, 14);
            if (CEditGround_CheckPartsRect(self, 9, 0, frame + 0x50) && CheckRot(a1->parts[128], a1->parts[576], 0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
        }
        if (a1->parts[192] && a1->parts[576])
        {
            Member(IntRect, h, frame + 0x6c) = 0;
            Member(IntRect, w, frame + 0x68) = 0;
            Member(IntRect, y, frame + 0x64) = 0;
            Pointer<IntRect>(frame + 0x60)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x60, a1->parts[704], 2);
            if (CEditGround_CheckPartsRect(self, 3, 0, frame + 0x60))
            {
                Member(IntRect, h, frame + 0x7c) = 0;
                Member(IntRect, w, frame + 0x78) = 0;
                Member(IntRect, y, frame + 0x74) = 0;
                Pointer<IntRect>(frame + 0x70)->x = 0;
                CEditGround_GetRectDirParts(self, frame + 0x70, a1->parts[192], 2, 14);
                if (CEditGround_CheckPartsRect(self, 9, 0, frame + 0x70) && CheckRot(a1->parts[192], a1->parts[576], 2))
                    Pointer<EditPartsInfo>(self->partsInfo)->requests[3] = 1;
            }
        }
        if (a1->parts[256] && a1->parts[576])
        {
            Member(IntRect, h, frame + 0x8c) = 0;
            Member(IntRect, w, frame + 0x88) = 0;
            Member(IntRect, y, frame + 0x84) = 0;
            Pointer<IntRect>(frame + 0x80)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0x80, a1->parts[256], 2, 14);
            if (CEditGround_CheckPartsRect(self, 9, 0, frame + 0x80) && CheckRot(a1->parts[256], a1->parts[576], 1))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[4] = 1;
        }
        if (a1->parts[320] && a1->parts[640])
        {
            Member(IntRect, h, frame + 0x9c) = 0;
            Member(IntRect, w, frame + 0x98) = 0;
            Member(IntRect, y, frame + 0x94) = 0;
            Pointer<IntRect>(frame + 0x90)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0x90, a1->parts[320], 2, 14);
            if (CEditGround_CheckPartsRect(self, 10, 0, frame + 0x90) && CheckRot(a1->parts[320], a1->parts[640], 0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[5] = 1;
        }
        if (a1->parts[384] && a1->parts[512])
        {
            Member(IntRect, h, frame + 0xac) = 0;
            Member(IntRect, w, frame + 0xa8) = 0;
            Member(IntRect, y, frame + 0xa4) = 0;
            Pointer<IntRect>(frame + 0xa0)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0xa0, a1->parts[384], 2, 14);
            if (CEditGround_CheckPartsRect(self, 8, 0, frame + 0xa0) && CheckRot(a1->parts[384], a1->parts[512], 0) && CMapParts_GetRotY(a1->parts[384]) == 1)
                Pointer<EditPartsInfo>(self->partsInfo)->requests[6] = 1;
        }
        if (a1->parts[448] && a1->parts[512])
        {
            Member(IntRect, h, frame + 0xbc) = 0;
            Member(IntRect, w, frame + 0xb8) = 0;
            Member(IntRect, y, frame + 0xb4) = 0;
            Pointer<IntRect>(frame + 0xb0)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0xb0, a1->parts[448], 2, 14);
            if (CEditGround_CheckPartsRect(self, 8, 0, frame + 0xb0) && CheckRot(a1->parts[448], a1->parts[512], 2))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[7] = 1;
        }
        if (!a1->parts[640])
            return;
        Pointer<IntRect>(frame + 0xd0)->x = 2;
        Member(IntRect, y, frame + 0xd4) = 0;
        Member(IntRect, w, frame + 0xd8) = 3;
        Member(IntRect, h, frame + 0xdc) = 14;
        if (!CEditGround_CheckPartsRect(self, 10, 0, frame + 0xd0))
            return;
        if (CMapParts_GetRotY(a1->parts[640]))
            return;
        Pointer<EditPartsInfo>(self->partsInfo)->requests[10] = 1;
    }

    // CEditGround::YellowRequest(CMapParts (**)[64]): it calls CheckRot, CEditGround::GetRectParts,
    // CEditGround::CheckPartsRect, CMapParts::GetPosition.
    DC_FUNCTION(0x1a7f40, "YellowRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_YellowRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0x1d0> frame;
        *Pointer<uint32_t>(self->partsInfo) = 13;
        if (!self->areas[0])
            return;
        for (int i = 0; turn(i < 24); i++)
            *Pointer<uint32_t>((i << 2) + (frame + 0) + 96) = 0;
        if (CheckRot(a1->parts[0], a1->parts[448], 0))
        {
            Member(IntRect, h, frame + 0xcc) = 0;
            Member(IntRect, w, frame + 0xc8) = 0;
            Member(IntRect, y, frame + 0xc4) = 0;
            Pointer<IntRect>(frame + 0xc0)->x = 0;
            Member(IntRect, h, frame + 0xdc) = 0;
            Member(IntRect, w, frame + 0xd8) = 0;
            Member(IntRect, y, frame + 0xd4) = 0;
            Pointer<IntRect>(frame + 0xd0)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0xc0, a1->parts[0], 0, 2);
            CEditGround_GetRectParts2(self, frame + 0xd0, a1->parts[0], 1, 2);
            if (CEditGround_CheckPartsRect(self, 7, 0, frame + 0xc0) && CEditGround_CheckPartsRect(self, 7, 0, frame + 0xd0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
        }
        if (CheckRot(a1->parts[64], a1->parts[320], 0))
        {
            Member(IntRect, h, frame + 0xec) = 0;
            Member(IntRect, w, frame + 0xe8) = 0;
            Member(IntRect, y, frame + 0xe4) = 0;
            Pointer<IntRect>(frame + 0xe0)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0xe0, a1->parts[64], 0, -1);
            if (CEditGround_CheckPartsRect(self, 5, 0, frame + 0xe0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[1] = 1;
        }
        if (CheckRot(a1->parts[128], a1->parts[384], 0))
        {
            Member(IntRect, h, frame + 0xfc) = 0;
            Member(IntRect, w, frame + 0xf8) = 0;
            Member(IntRect, y, frame + 0xf4) = 0;
            Pointer<IntRect>(frame + 0xf0)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0xf0, a1->parts[128], 0, -1);
            if (CEditGround_CheckPartsRect(self, 6, 0, frame + 0xf0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
        }
        if (CheckRot(a1->parts[192], a1->parts[448], 0))
        {
            Member(IntRect, h, frame + 0x10c) = 0;
            Member(IntRect, w, frame + 0x108) = 0;
            Member(IntRect, y, frame + 0x104) = 0;
            Pointer<IntRect>(frame + 0x100)->x = 0;
            Member(IntRect, h, frame + 0x11c) = 0;
            Member(IntRect, w, frame + 0x118) = 0;
            Member(IntRect, y, frame + 0x114) = 0;
            Pointer<IntRect>(frame + 0x110)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x100, a1->parts[192], 2, 1);
            CEditGround_GetRectParts2(self, frame + 0x110, a1->parts[192], 2, 0);
            if (CEditGround_CheckPartsRect(self, 7, 0, frame + 0x100) && !CEditGround_CheckPartsRect(self, 7, 0, frame + 0x110))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[3] = 1;
        }
        if (CheckRot(a1->parts[256], a1->parts[448], 0))
        {
            Member(IntRect, h, frame + 0x12c) = 0;
            Member(IntRect, w, frame + 0x128) = 0;
            Member(IntRect, y, frame + 0x124) = 0;
            Pointer<IntRect>(frame + 0x120)->x = 0;
            Member(IntRect, h, frame + 0x13c) = 0;
            Member(IntRect, w, frame + 0x138) = 0;
            Member(IntRect, y, frame + 0x134) = 0;
            Pointer<IntRect>(frame + 0x130)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x120, a1->parts[256], -1, 1);
            CEditGround_GetRectParts2(self, frame + 0x130, a1->parts[256], -1, 0);
            if (CEditGround_CheckPartsRect(self, 7, 0, frame + 0x120) && !CEditGround_CheckPartsRect(self, 7, 0, frame + 0x130))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[4] = 1;
        }
        if (CheckRot(a1->parts[320], a1->parts[192], 0))
        {
            Member(IntRect, h, frame + 0x14c) = 0;
            Member(IntRect, w, frame + 0x148) = 0;
            Member(IntRect, y, frame + 0x144) = 0;
            Pointer<IntRect>(frame + 0x140)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x140, a1->parts[192], 1, 2);
            if (CEditGround_CheckPartsRect(self, 5, 0, frame + 0x140))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[5] = 1;
        }
        if (CheckRot(a1->parts[384], a1->parts[256], 0))
        {
            Member(IntRect, h, frame + 0x15c) = 0;
            Member(IntRect, w, frame + 0x158) = 0;
            Member(IntRect, y, frame + 0x154) = 0;
            Pointer<IntRect>(frame + 0x150)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x150, a1->parts[256], 0, 2);
            if (CEditGround_CheckPartsRect(self, 6, 0, frame + 0x150))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[6] = 1;
        }
        if (a1->parts[448])
            Pointer<EditPartsInfo>(self->partsInfo)->requests[7] = 1;
        if (CheckRot(a1->parts[512], a1->parts[448], 0))
        {
            Member(IntRect, h, frame + 0x16c) = 0;
            Member(IntRect, w, frame + 0x168) = 0;
            Member(IntRect, y, frame + 0x164) = 0;
            Pointer<IntRect>(frame + 0x160)->x = 0;
            Member(IntRect, h, frame + 0x17c) = 0;
            Member(IntRect, w, frame + 0x178) = 0;
            Member(IntRect, y, frame + 0x174) = 0;
            Pointer<IntRect>(frame + 0x170)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x160, a1->parts[512], 0, -1);
            CEditGround_GetRectParts2(self, frame + 0x170, a1->parts[512], 1, -1);
            if (CEditGround_CheckPartsRect(self, 7, 0, frame + 0x160) && CEditGround_CheckPartsRect(self, 7, 0, frame + 0x170))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[8] = 1;
        }
        if (CheckRot(a1->parts[576], a1->parts[512], 0))
        {
            Member(IntRect, h, frame + 0x18c) = 0;
            Member(IntRect, w, frame + 0x188) = 0;
            Member(IntRect, y, frame + 0x184) = 0;
            Pointer<IntRect>(frame + 0x180)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x180, a1->parts[512], 0, 1);
            if (CEditGround_CheckPartsRect(self, 9, 0, frame + 0x180))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[9] = 1;
        }
        if (CheckRot(a1->parts[640], a1->parts[512], 0))
        {
            Member(IntRect, h, frame + 0x19c) = 0;
            Member(IntRect, w, frame + 0x198) = 0;
            Member(IntRect, y, frame + 0x194) = 0;
            Pointer<IntRect>(frame + 0x190)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x190, a1->parts[512], 1, 1);
            if (CEditGround_CheckPartsRect(self, 10, 0, frame + 0x190))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[10] = 1;
        }
        if (CheckRot(a1->parts[704], a1->parts[576], 0))
        {
            Member(IntRect, h, frame + 0x1ac) = 0;
            Member(IntRect, w, frame + 0x1a8) = 0;
            Member(IntRect, y, frame + 0x1a4) = 0;
            Pointer<IntRect>(frame + 0x1a0)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x1a0, a1->parts[704], 0, -1);
            if (CEditGround_CheckPartsRect(self, 9, 0, frame + 0x1a0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[11] = 1;
        }
        if (CheckRot(a1->parts[768], a1->parts[640], 0))
        {
            Member(IntRect, h, frame + 0x1bc) = 0;
            Member(IntRect, w, frame + 0x1b8) = 0;
            Member(IntRect, y, frame + 0x1b4) = 0;
            Pointer<IntRect>(frame + 0x1b0)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x1b0, a1->parts[768], 0, -1);
            if (CEditGround_CheckPartsRect(self, 10, 0, frame + 0x1b0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[12] = 1;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 24)
                return;
            loopTurned();
            int n = 2;
            int n2 = (i2 << 3) - i2;
            int n3 = ((n2 << 2) - n2) << 5;
            Pointer<CMapParts> mapParts(self->partsTable + n3);
            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->frameObjectOnOff, int(mapParts.address), int(0x29b460), 2);
            int n4 = *Pointer<uint32_t>(a1.address + (i2 << 8));
            if (n4)
            {
                CMapParts_GetPosition(n4, frame + 0x1c0);
                if (Pointer<EditPartsInfo>(self->partsInfo)->requests[i2] && asFloat(*Pointer<uint32_t>(frame + 0x1c4)) < 1.0f)
                    n = 1;
                Pointer<CMapParts> mapParts2(self->partsTable + n3);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->frameObjectOnOff, int(mapParts2.address), int(0x29b460), n);
            }
            i2++;
        }
    }

    // FishingSetRect(CBoxVu0): it calls memcpy.
    DC_FUNCTION(0x1a9260, "FishingSetRect__F7CBoxVu0", int, FishingSetRect, (int a0))
    {
        Frame<0x30> frame;
        int n = frame + 0x10;
        Quad quad = *Pointer<Quad>(a0 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a0);
        *Pointer<Quad>(n + 16) = quad;
        return at_1033b0(0x1d549d0, n, 32);
    }

    // FishingPickUpPoly(CCPoly *): it calls sceVu0CopyVector, memset, PlaneNormal.
    DC_FUNCTION(0x1a92a0, "FishingPickUpPoly__FP6CCPoly", int, FishingPickUpPoly, (int a0))
    {
        Frame<0x150> frame;
        sceVu0CopyVector(frame + 0xd0, 0x1d549e0);
        sceVu0CopyVector(frame + 0xe0, 0x1d549d0);
        for (int i = 0; turn(i < 8); i++)
        {
            Pointer<FishingPickUpPolyFrame> fishingPickUpPolyFrame((i << 4) + (frame + 0));
            fishingPickUpPolyFrame->corners[0].w = Float(1.0f).bits;
            fishingPickUpPolyFrame->corners[0].x = Pointer<FishingPickUpPolyFrame>(((i & 1) << 4) + (frame + 0))->box.maxX;
            fishingPickUpPolyFrame->corners[0].y = Pointer<FishingPickUpPolyFrame>(((i & 2) << 4) + (frame + 0))->box.maxY;
            fishingPickUpPolyFrame->corners[0].z = Pointer<FishingPickUpPolyFrame>(((i & 4) << 4) + (frame + 0))->box.maxZ;
        }
        int i2 = 0x26af00;
        int i3 = frame + 0xf0;
        int i4 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            Quad quad2 = *Pointer<Quad>(i2 + 16);
            i2 += 32;
            i4--;
            *Pointer<Quad>(i3) = quad;
            *Pointer<Quad>(i3 + 16) = quad2;
            i3 += 32;
        } while (turn(i4 > 0));
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 8)
                return 8;
            loopTurned();
            int n = a0 + (((i5 << 2) + i5) << 4);
            at_103568(n, 0, 80);
            for (int i6 = 0; turn(i6 < 3); i6++)
                sceVu0CopyVector(n + (i6 << 4), (*Pointer<uint32_t>((i6 << 2) + ((((i5 << 1) + i5) << 2) + (frame + 0)) + 240) << 4) + (frame + 0) + 80);
            PlaneNormal(n + 48, n, n + 16, n + 32);
            i5++;
        }
    }

    // GetHookPos(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1a9bc0, "GetHookPos__FPf", int, GetHookPos, (int a0))
    {
        sceVu0CopyVector(a0, 0x1d562b0);
        return 0x1d50000;
    }

    // FishLineGetUki(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1aa180, "FishLineGetUki__FPf", int, FishLineGetUki, (int a0))
    {
        sceVu0CopyVector(a0, 0x1d55f50);
        return 0x1d50000;
    }

    // FishLineGetHook(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1aa1b0, "FishLineGetHook__FPf", int, FishLineGetHook, (int a0))
    {
        sceVu0CopyVector(a0, 0x1d55fa0);
        return 0x1d50000;
    }

    // FishingCheckUkiHook(): it calls FishLineGetUki, FishLineGetHook, FishingGetWaterLevel.
    DC_FUNCTION(0x1aa1e0, "FishingCheckUkiHook__Fv", int, FishingCheckUkiHook, ())
    {
        Frame<0x30> frame;
        FishLineGetUki(frame + 0x10);
        FishLineGetHook(frame + 0x20);
        for (int i = 0; turn(i < 3); i++)
        {
            int n = i << 2;
            Float x = asFloat(Member(FishingRect, corners[0].x, uint32_t(n + 0x1d549d0)));
            Float f = asFloat(*Pointer<uint32_t>(n + (frame + 0) + 16));
            int n2 = 1;
            if (x >= f)
                n2 = 0;
            if (n2)
                return 1;
            Float f2 = asFloat(*Pointer<uint32_t>(n + (frame + 0) + 32));
            if (x < f2)
                return 1;
            Float x2 = asFloat(Member(FishingRect, corners[1].x, uint32_t(n + 0x1d549e0)));
            if (x2 > f)
                return 1;
            if (x2 > f2)
                return 1;
        }
        Float f3 = 5.0f + FishingGetWaterLevel();
        if (asFloat(Member(FVector, y, frame + 0x24)) > f3)
            return 1;
        if (asFloat(Member(FVector, y, frame + 0x14)) <= f3)
            return 0;
        return 1;
    }

    // CFish::Draw(): a leaf (no calls).
    DC_FUNCTION(0x240c70, "Draw__5CFishFv", void, CFish_Draw, (Pointer<CFish> self))
    {
        if (int(self->kind) < 0)
            return;
        if (self->useSecondModel)
        {
            int n = self.address + 4688;
            callAt<void>(Pointer<CCharacterVtbl>(Member(CFish, secondModelVtable, uint32_t(n + 160)))->draw, n);
            return;
        }
        int n2 = self.address + 160;
        callAt<void>(Pointer<CCharacterVtbl>(Member(CFish, firstModelVtable, uint32_t(n2 + 160)))->draw, n2);
    }

    // CFish::SetFoodPos(int, float *, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x240cd0, "SetFoodPos__5CFishFiPff", void, CFish_SetFoodPos, (Pointer<CFish> self, int a1, int a2, Float a3))
    {
        self->foodKind = a1;
        sceVu0CopyVector(self.address + 144, a2);
        self->foodRange = a3.bits;
    }

    // CFish::SetAngleMode(): a leaf (no calls).
    DC_FUNCTION(0x240d20, "SetAngleMode__5CFishFv", void, CFish_SetAngleMode, (Pointer<CFish> self))
    {
        self->moveMode = 10;
        self->state = 10;
        self->targetSpeed = 0;
    }

    // CFish::SetBattleMode(): a leaf (no calls).
    DC_FUNCTION(0x240d40, "SetBattleMode__5CFishFv", void, CFish_SetBattleMode, (Pointer<CFish> self))
    {
        self->moveMode = 11;
        self->state = 11;
    }

    // CFish::SetScale(): it calls nrnd.
    DC_ROUTINE(0x240d60, "SetScale__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x240d78: goto L240d78;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x123cf0, 0x240d78)) // nrnd
            return;
    L240d78:
        DC_FIELD(CFish, size, call.ram, r[16].uw[0]) = DC_FIELD(CFish, minSize, call.ram, r[16].uw[0]);
        f[1] = 0;
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L240dcc;
        }
        f[2] = DC_FIELD(CFish, maxSize, call.ram, r[16].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[0], bozo::fsub(call.ctx, f[2], DC_FIELD(CFish, minSize, call.ram, r[16].uw[0])));
        r[3].ud[0] = 0x40800000;
        f[1] = bozo::fdiv(call.ctx, f[1], r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, DC_FIELD(CFish, size, call.ram, r[16].uw[0]), f[1]);
        DC_FIELD(CFish, size, call.ram, r[16].uw[0]) = f[0];
        goto L240df8;
    L240dcc:
        f[2] = DC_FIELD(CFish, maxSize, call.ram, r[16].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[0], bozo::fsub(call.ctx, f[2], DC_FIELD(CFish, minSize, call.ram, r[16].uw[0])));
        r[3].ud[0] = 0x41000000;
        f[1] = bozo::fdiv(call.ctx, f[1], r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, DC_FIELD(CFish, size, call.ram, r[16].uw[0]), f[1]);
        DC_FIELD(CFish, size, call.ram, r[16].uw[0]) = f[0];
    L240df8:
        f[2] = DC_FIELD(CFish, size, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x3f000000;
        f[1] = r[3].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], DC_FIELD(CFish, minSize, call.ram, r[16].uw[0]));
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L240e20;
        }
        DC_FIELD(CFish, size, call.ram, r[16].uw[0]) = f[0];
    L240e20:
        f[0] = DC_FIELD(CFish, size, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(CFish, maxSize, call.ram, r[16].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L240e3c;
        }
        DC_FIELD(CFish, size, call.ram, r[16].uw[0]) = f[1];
    L240e3c:
        f[0] = bozo::fdiv(call.ctx, DC_FIELD(CFish, size, call.ram, r[16].uw[0]), DC_FIELD(CFish, baseSize, call.ram, r[16].uw[0]));
        DC_FIELD(CFish, secondModelScale, call.ram, r[16].uw[0]) = f[0];
        r[3].ud[0] = 0x41c80000;
        f[1] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, DC_FIELD(CFish, size, call.ram, r[16].uw[0]), f[1]);
        DC_FIELD(CFish, firstModelScale, call.ram, r[16].uw[0]) = f[0];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x240d60, 0x240d78);

    // CFish::GetFP(): it calls fptosi.
    DC_FUNCTION(0x240e80, "GetFP__5CFishFv", int, CFish_GetFP, (Pointer<CFish> self))
    {
        Float size = asFloat(self->size);
        Float minSize = asFloat(self->minSize);
        Float f2;
        if (size < minSize)
        {
            Float f = Float(int(self->minFP));
            f2 = f - 0.5f * (f * (minSize - size) / (minSize - 0.5f * minSize));
        }
        else
        {
            int minFP = self->minFP;
            f2 = Float(minFP) + Float(int(self->maxFP - minFP)) * (size - minSize) / (asFloat(self->maxSize) - minSize);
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
    DC_FUNCTION(0x240f70, "SetPosition__5CFishFPf", int, CFish_SetPosition, (Pointer<CFish> self, int a1))
    {
        callAt<void>(Pointer<CCharacterVtbl>(self->firstModelVtable)->setPositionPtr, int(self.address + 160), a1);
        return callAt<int>(Pointer<CCharacterVtbl>(self->secondModelVtable)->setPositionPtr, int(self.address + 4688), a1);
    }

    // CFish::GetPosition(float *): a leaf (no calls).
    DC_FUNCTION(0x240fd0, "GetPosition__5CFishFPf", int, CFish_GetPosition, (int self, int a1))
    {
        int n = self + 4688;
        return callAt<int>(Pointer<CCharacterVtbl>(Member(CFish, secondModelVtable, uint32_t(n + 160)))->getPositionPtr, n, a1);
    }

    // CFish::SetRotation(float *): a leaf (no calls).
    DC_FUNCTION(0x241000, "SetRotation__5CFishFPf", int, CFish_SetRotation, (Pointer<CFish> self, int a1))
    {
        callAt<void>(Pointer<CCharacterVtbl>(self->firstModelVtable)->setRotationPtr, int(self.address + 160), a1);
        return callAt<int>(Pointer<CCharacterVtbl>(self->secondModelVtable)->setRotationPtr, int(self.address + 4688), a1);
    }

    // CFish::GetRotation(float *): a leaf (no calls).
    DC_FUNCTION(0x241060, "GetRotation__5CFishFPf", int, CFish_GetRotation, (int self, int a1))
    {
        int n = self + 4688;
        return callAt<int>(Pointer<CCharacterVtbl>(Member(CFish, secondModelVtable, uint32_t(n + 160)))->getRotationPtr, n, a1);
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
    DC_FUNCTION(0x241140, "Initialize__5CFishFv", int, CFish_Initialize, (Pointer<CFish> self))
    {
        self->kind = -1;
        self->state = -1;
        self->moveMode = -1;
        self->moveTimer = 0;
        self->stateTimer = 0;
        self->useSecondModel = 0;
        self->secondModelScale = Float(1.0f).bits;
        self->size = Float(10.0f).bits;
        self->firstModelScale = Float(1.0f).bits;
        callAt<void>(Pointer<CCharacterVtbl>(self->firstModelVtable)->initialize, int(self.address + 160));
        int n = callAt<int>(Pointer<CCharacterVtbl>(self->secondModelVtable)->initialize, int(self.address + 4688));
        self->cpoly = 0;
        self->cpolyCount = 0;
        self->targetRotZ = 0;
        self->targetRotY = 0;
        self->targetRotX = 0;
        self->targetSpeed = 0;
        self->speed = 0;
        self->foodRange = Float(-1.0f).bits;
        return n;
    }

    // CFish::CFish(): it calls CObject::CObject, CTextureAnime::CTextureAnime, __construct_array, CFish::Initialize.
    DC_FUNCTION(0x1a8dc0, "__ct__5CFishFv", int, CFish_construct, (Pointer<CFish> self))
    {
        CObject_construct2(self.address + 160, 1.0f);
        self->firstModelVtable = 0x2a12b0;
        CTextureAnime_construct2(self.address + 380, 0, 0);
        game_construct_array(self.address + 1216, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 2240, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 3488, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(self->firstModelVtable)->initialize, int(self.address + 160));
        CObject_construct2(self.address + 4688, 1.0f);
        self->secondModelVtable = 0x2a12b0;
        CTextureAnime_construct2(self.address + 4908, 0, 0);
        game_construct_array(self.address + 5744, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 6768, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 8016, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(self->secondModelVtable)->initialize, int(self.address + 4688));
        CFish_Initialize(self);
        return self.address;
    }
}
