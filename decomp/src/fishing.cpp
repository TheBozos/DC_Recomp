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
    DC_ROUTINE(0x1a9070, "FishingInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a90a4: goto cleared;
        case 0x1a90b4: goto made;
        default: break;
        }
        call.open(0x10, saves);
        world().fishWaterLevel = 0;
        world().fishWaterLevel2 = 0;
        world().fishHookFrame = 0;
        world().fishRodFrame = 0;
        world().fishEsaHook = 0;
        r[2].ud[0] = sx(0xffffffff);
        world().fishingBait = -1;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d54a10);
        if (call.callGuest(8, 0x12a230, 0x1a90a4))
            return;
    cleared:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d54c80);
        if (call.callGuest(8, 0x1399d0, 0x1a90b4)) // CCharacter::Initialize
            return;
    made:
        r[3].ud[0] = sx(0xffffff9d);
        world().fishEsaArg = 0xffffff9d;
        world().fishingTextureGroup = -99;
        world().fishData = 0xffffff9d;
        world().fishingFish = 0;
        world().fishingFishCount = 0;
        world().fishingAngleFish = 0;
        world().fishingBattleFish = 0;
        world().fishPolys = 0;
        world().fishPolyCount = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1a9070, 0x1a90a4, 0x1a90b4);

    // void FishingBattleFish(int fish): none, or fish 0..5 when its state (+ 0x50) is 8: CFish::SetBattleMode.
    DC_ROUTINE(0x1a9650, "FishingBattleFish__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1a96a8)
            goto out;
        call.open(0x10, saves);
        w.fishingBattleFish = 0;
        if (sd(r[4].ud[0]) < 0)
            goto out;
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(world().fishingFish + (((((r[4].uw[0] << 3) + r[4].uw[0]) << 6) + r[4].uw[0]) << 4));
        r[5].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[4].uw[0]));
        r[3].ud[0] = 8;
        if (r[5].ud[0] != 8)
            goto out;
        w.fishingBattleFish = r[4].uw[0];
        if (call.callGuest(8, 0x240d40, 0x1a96a8)) // CFish::SetBattleMode
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1a9650, 0x1a96a8);

    // void FishingBattleToAngleFish(uint *info, CDataAlloc2<1> *alloc): the battle fish (kept as the angled fish) back
    // to angling: with info, its model's virtual + 0xBC (from its + 0x12F0) reads it ("info..." 0x29B4B0, the count
    // gp - 0x6CA0's + 1); CFish::SetAngleMode; its + 0x5C 1.
    DC_ROUTINE(0x1a9710, "FishingBattleToAngleFish__FPUiP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a9770: goto read;
        case 0x1a977c: goto angling;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[4];
        r[7] = r[5];
        w.fishingAngleFish = w.fishingBattleFish;
        w.fishingBattleFish = 0;
        r[3].ud[0] = sx(w.fishingAngleFish);
        if (r[3].ud[0] == 0)
            goto out;
        if (r[6].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[3].uw[0] + 0x1250);
            r[8].ud[0] = sx(static_cast<uint32_t>(world().fishingTextureGroup) + 1);
            r[5] = r[6];
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = sx(0x29b4b0);
            r[9] = r[7];
            r[10] = {};
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData2, call.ram, DC_FIELD(CFish, secondModelVtable, call.ram, r[3].uw[0]) + 0xbc));
            if (call.callGuest(8, r[25].uw[0], 0x1a9770))
                return;
        }
    read:
        r[4].ud[0] = sx(w.fishingAngleFish);
        if (call.callGuest(8, 0x240d20, 0x1a977c)) // CFish::SetAngleMode
            return;
    angling:
        r[4].ud[0] = sx(w.fishingAngleFish);
        r[3].ud[0] = 1;
        DC_FIELD(CFish, useSecondModel, call.ram, r[4].uw[0]) = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1a9710, 0x1a9770, 0x1a977c);

    // CFish *FishingGetBattleFish(): the battle fish.
    DC_ROUTINE(0x1a97a0, "FishingGetBattleFish__Fv", leaf, v0)
    {
        call.ctx->r[2].ud[0] = sx(world().fishingBattleFish);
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
    DC_ROUTINE(0x1a8f50, "FishingLoadEsa__FiP9CFrameVu1i", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a8fa0: goto given;
        case 0x1a8fb8: goto find;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[3].ud[0] = sx(static_cast<uint32_t>(w.fishingBait));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(kBaits + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kEdGetItem, 0x1a8fa0))
                return;
        }
    given:
        world().fishEsaHook = r[17].uw[0];
        world().fishEsaArg = r[16].uw[0];
        w.fishingBait = 0;
        r[5] = {};
        goto findTest;
        for (;;)
        {
        find:
            r[4].ud[0] = sx(r[5].uw[0] << 3);
            r[3].ud[0] = sx(kBaits + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[18].ud[0] == r[3].ud[0])
            {
                w.fishingBait = static_cast<int32_t>(r[5].uw[0]);
                goto out;
            }
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        findTest:
            r[3].ud[0] = sd(r[5].ud[0]) < 13 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a8fb8))
                return;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a8f50, 0x1a8fa0, 0x1a8fb8);

    // void FishingDeleteEsa(): no hook frame, no bait.
    DC_ROUTINE(0x1a9010, "FishingDeleteEsa__Fv", leaf, none)
    {
        world().fishEsaHook = 0;
        call.ctx->r[3].ud[0] = sx(0xffffffffu);
        world().fishingBait = -1;
    }

    // int FishingGetEsaItemNo(): the bait's item, -1 without one.
    DC_ROUTINE(0x1a9030, "FishingGetEsaItemNo__Fv", leaf, v0)
    {
        const int32_t bait = world().fishingBait;
        if (bait < 0)
        {
            call.ret(0xffffffffu);
            return;
        }
        call.ctx->r[3].ud[0] = sx(static_cast<uint32_t>(bait) << 3);
        call.ret(word(call, kBaits + (static_cast<uint32_t>(bait) << 3)));
    }

    // void FishingExit(): the bait given back (EdGetItem(item, 1, -1)), the six fish initialized, FishingInit.
    DC_ROUTINE(0x1a90f0, "FishingExit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a912c: goto given;
        case 0x1a9138: goto fish;
        case 0x1a915c: goto initialized;
        case 0x1a9174: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(static_cast<uint32_t>(world().fishingBait));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(kBaits + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kEdGetItem, 0x1a912c))
                return;
        }
    given:
        r[16] = {};
        goto fishTest;
    fish:
        r[4].ud[0] = sx(fishAt(call, r[16].uw[0]));
        if (call.callGuest(8, 0x241140, 0x1a915c)) // CFish::Initialize
            return;
    initialized:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    fishTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a9138))
                return;
            goto fish;
        }
        if (call.callGuest(8, 0x1a9070, 0x1a9174)) // FishingInit
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1a90f0, 0x1a912c, 0x1a9138, 0x1a915c, 0x1a9174);

    // void FishingAngleFish(int fish): none angled, or fish 0..5 when hooked (state 8): CFish::SetAngleMode, its
    // + 0x5C 1.
    DC_ROUTINE(0x1a97b0, "FishingAngleFish__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a980c: goto angling;
        default: break;
        }
        call.open(0x20, saves);
        w.fishingAngleFish = 0;
        if (sd(r[4].ud[0]) < 0)
            goto out;
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[16].ud[0] = sx(((((r[4].uw[0] << 3) + r[4].uw[0]) << 6) + r[4].uw[0]) << 4);
        r[4].ud[0] = sx(world().fishingFish + r[16].uw[0]);
        r[5].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[4].uw[0]));
        r[3].ud[0] = 8;
        if (r[5].ud[0] != 8)
            goto out;
        w.fishingAngleFish = r[4].uw[0];
        if (call.callGuest(8, 0x240d20, 0x1a980c)) // CFish::SetAngleMode
            return;
    angling:
        r[4].ud[0] = sx(world().fishingFish + r[16].uw[0]);
        r[3].ud[0] = 1;
        DC_FIELD(CFish, useSecondModel, call.ram, r[4].uw[0]) = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1a97b0, 0x1a980c);

    // int FishingGetAngleFishSize(int *size, int *fp): without an angled fish -1; else its size x 10 (fptosi of its
    // + 0x60), its FP and its kind (its first word).
    DC_ROUTINE(0x1a9830, "FishingGetAngleFishSize__FPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a987c: goto sized;
        case 0x1a988c: goto fp;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sx(w.fishingAngleFish);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            goto out;
        }
        f[1] = DC_FIELD(CFish, size, call.ram, r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1a987c)) // fptosi
            return;
    sized:
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishingAngleFish);
        if (call.callGuest(8, 0x240e80, 0x1a988c)) // CFish::GetFP
            return;
    fp:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CFish, kind, call.ram, w.fishingAngleFish));
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a9830, 0x1a987c, 0x1a988c);

    // void FishingDeleteAngleFish(): the angled fish's kind -1.
    DC_ROUTINE(0x1a9920, "FishingDeleteAngleFish__Fv", leaf, none)
    {
        const uint32_t fish = world().fishingAngleFish;
        call.ctx->r[4].ud[0] = sx(fish);
        if (fish == 0)
            return;
        call.ctx->r[3].ud[0] = sx(0xffffffffu);
        word(call, fish) = 0xffffffff;
    }

    // void FishingStepFish(): the hook's place (3 lower); with fish, the angled one stepped, or each of the six told
    // where the food is (with the bait and its depth when there is one on a hook frame, else none at depth 0) and
    // stepped.
    DC_ROUTINE(0x1a9940, "FishingStepFish__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a9958: goto hook;
        case 0x1a9990: goto out;
        case 0x1a99a4: goto fish;
        case 0x1a99ec: goto food;
        case 0x1a9a30: goto food;
        case 0x1a9a54: goto stepped;
        default: break;
        }
        call.open(0x30, saves);
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1a9bc0, 0x1a9958)) // GetHookPos
            return;
    hook:
        f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24);
        r[3].ud[0] = 0x40400000;
        f[0] = 0x40400000; // 3
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = f[0];
        r[3].ud[0] = sx(world().fishingFish);
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(w.fishingAngleFish);
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, kFishStep, 0x1a9990))
                return;
            goto out;
        }
        r[16] = {};
        goto fishTest;
    fish:
    {
        r[5].ud[0] = sx(static_cast<uint32_t>(w.fishingBait));
        bool none = sd(r[5].ud[0]) < 0;
        if (!none)
        {
            r[2].ud[0] = sx(world().fishEsaHook);
            none = r[2].ud[0] == 0;
        }
        if (none)
        {
            f[12] = 0;
            r[4].ud[0] = sx(fishAt(call, r[16].uw[0]));
            r[5].ud[0] = sx(0xffffffffu);
        }
        else
        {
            r[3].ud[0] = sx(r[5].uw[0] << 3);
            r[2].ud[0] = sx(kBaits + 4 + r[3].uw[0]);
            f[12] = word(call, r[2].uw[0]);
            r[4].ud[0] = sx(fishAt(call, r[16].uw[0]));
        }
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, kSetFoodPos, none ? 0x1a99ec : 0x1a9a30))
            return;
    }
    food:
        r[4].ud[0] = sx(fishAt(call, r[16].uw[0]));
        if (call.callGuest(8, kFishStep, 0x1a9a54))
            return;
    stepped:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    fishTest:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a99a4))
                return;
            goto fish;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a9940, 0x1a9958, 0x1a9990, 0x1a99a4, 0x1a99ec, 0x1a9a30, 0x1a9a54);

    // void FishingDrawFish(): with fish, the fish's textures sent again (group gp - 0x6CA0, + 1 for the angled one):
    // the angled fish drawn alone, on the hook frame (fishHookFrame) at 0x26AF60's place and 0x26AF70's turn; else the
    // six, when fishDrawAll is set.
    DC_ROUTINE(0x1a9a80, "FishingDrawFish__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a9aac: goto anglePacket;
        case 0x1a9ac8: goto angleTextures;
        case 0x1a9ad8: goto referenced;
        case 0x1a9b0c: goto placed;
        case 0x1a9b1c: goto turned;
        case 0x1a9b28: goto drawn;
        case 0x1a9b34: goto out;
        case 0x1a9b44: goto packet;
        case 0x1a9b5c: goto textures;
        case 0x1a9b74: goto fish;
        case 0x1a9b98: goto fishDrawn;
        default: break;
        }
        call.open(0x40, saves);
        r[3].ud[0] = sx(world().fishingFish);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(w.fishingAngleFish);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, kGetVif1Packet, 0x1a9b44))
                return;
        }
        else
        {
            if (call.callGuest(8, kGetVif1Packet, 0x1a9aac))
                return;
        anglePacket:
            r[6].ud[0] = sx(static_cast<uint32_t>(w.fishingTextureGroup) + 1);
            r[3].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = r[2];
            if (call.callGuest(8, kReloadTexture, 0x1a9ac8))
                return;
        angleTextures:
            r[4].ud[0] = sx(w.fishingAngleFish);
            r[5].ud[0] = sx(world().fishHookFrame);
            if (call.callGuest(8, 0x241090, 0x1a9ad8)) // CFish::SetReference
                return;
        referenced:
            r[2].ud[0] = sx(0x26af60);
            r[5].ud[0] = sx(call.sp() + 0x20);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = sx(0x26af70);
            r[3].ud[0] = sx(call.sp() + 0x30);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(w.fishingAngleFish);
            if (call.callGuest(8, 0x240f70, 0x1a9b0c)) // CFish::SetPosition
                return;
        placed:
            r[4].ud[0] = sx(w.fishingAngleFish);
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x241000, 0x1a9b1c)) // CFish::SetRotation
                return;
        turned:
            r[4].ud[0] = sx(w.fishingAngleFish);
            if (call.callGuest(8, kFishDraw, 0x1a9b28))
                return;
        drawn:
            r[4].ud[0] = sx(w.fishingAngleFish);
            if (call.callGuest(8, 0x2410f0, 0x1a9b34)) // CFish::DeleteReference
                return;
            goto out;
        }
    packet:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[2];
        r[6].ud[0] = sx(static_cast<uint32_t>(w.fishingTextureGroup));
        if (call.callGuest(8, kReloadTexture, 0x1a9b5c))
            return;
    textures:
        r[3].ud[0] = sx(world().fishDrawAll);
        if (r[3].ud[0] == 0)
            goto out;
        r[16] = {};
        goto fishTest;
    fish:
        r[4].ud[0] = sx(fishAt(call, r[16].uw[0]));
        if (call.callGuest(8, kFishDraw, 0x1a9b98))
            return;
    fishDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    fishTest:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a9b74))
                return;
            goto fish;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a9a80, 0x1a9aac, 0x1a9ac8, 0x1a9ad8, 0x1a9b0c, 0x1a9b1c, 0x1a9b28, 0x1a9b34, 0x1a9b44, 0x1a9b5c,
               0x1a9b74, 0x1a9b98);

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
    DC_ROUTINE(0x1a9460, "FishingInitFish__F7CBoxVu0", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        switch (call.from)
        {
        case 0x1a94a4: goto kept;
        case 0x1a94b0: goto fish;
        case 0x1a9524: goto placed;
        case 0x1a953c: goto next;
        default: break;
        }
        call.open(0x60, saves);
        r[5].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[4].uw[0], &r[6]);
        lq(call.ram, r[4].uw[0] + 0x10, &r[3]);
        sq(call.ram, r[5].uw[0], &r[6]);
        sq(call.ram, r[5].uw[0] + 0x10, &r[3]);
        r[3].ud[0] = sx(w.fishingFish);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d549f0);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x1a94a4)) // memcpy
            return;
    kept:
        r[16] = {};
        goto test;
    fish:
        f[1] = local(0x30);
        f[0] = local(0x40);
        r[2].ud[0] = 0x3f000000;
        f[2] = 0x3f000000; // 0.5f
        local(0x50) = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, f[1], f[0]));
        r[2].ud[0] = 0x41400000;
        f[0] = 0x41400000; // 12.0f
        local(0x54) = bozo::fsub(call.ctx, world().fishWaterLevel, f[0]);
        f[1] = local(0x38);
        f[0] = local(0x48);
        f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, f[1], f[0]));
        local(0x58) = f[0];
        r[17].ud[0] = sx(((((r[16].uw[0] << 3) + r[16].uw[0]) << 6) + r[16].uw[0]) << 4);
        r[2].ud[0] = sx(w.fishingFish);
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x240f70, 0x1a9524)) // CFish::SetPosition
            return;
    placed:
        r[2].ud[0] = sx(w.fishingFish);
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sx(world().fishPolys);
        r[6].ud[0] = sx(world().fishPolyCount);
        if (call.callGuest(8, 0x240470, 0x1a953c)) // CFish::SetCPoly
            return;
    next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(static_cast<uint32_t>(w.fishingFishCount))) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a94b0))
                return;
            goto fish;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1a9460, 0x1a94a4, 0x1a94b0, 0x1a9524, 0x1a953c);

    // int FishingFishStatus(int *which): of the six fish, the first hooked (8) or caught (11), else the first biting
    // (7), else -1; -1 without fish. which (when given) gets each fish's place as it is looked at.
    DC_ROUTINE(0x1a9570, "FishingFishStatus__FPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        const auto status = [&] {
            r[3].ud[0] = sx(world().fishingFish + (((((r[6].uw[0] << 3) + r[6].uw[0]) << 6) + r[6].uw[0]) << 4));
            r[5].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[3].uw[0]));
        };
        if (call.from == 0x1a9598)
            goto fish;
        r[2].ud[0] = sx(world().fishingFish);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            return;
        }
        r[2].ud[0] = sx(0xffffffff);
        r[6] = {};
        goto test;
    fish:
        if (r[4].ud[0] != 0)
            word(call, r[4].uw[0]) = r[6].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] == r[3].ud[0])
        {
            status();
            r[3].ud[0] = 7;
            if (r[5].ud[0] == r[3].ud[0])
                r[2] = r[3];
        }
        status();
        r[3].ud[0] = 8;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[2] = r[3];
            return;
        }
        r[3].ud[0] = 0xb;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[2] = r[3];
            return;
        }
        r[6].ud[0] = sx(r[6].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a9598))
                return;
            goto fish;
        }
    }
    DC_RESUMES(0x1a9570, 0x1a9598);

    // int FishingFishKind(int i): fish i's kind (its first word; the original's -1 for a bad i is never reached).
    DC_ROUTINE(0x1a96c0, "FishingFishKind__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0) // never
            {
                r[2].ud[0] = sx(0xffffffff);
                return;
            }
        }
        r[3].ud[0] = sx(((((r[4].uw[0] << 3) + r[4].uw[0]) << 6) + r[4].uw[0]) << 4);
        r[2].ud[0] = sx(word(call, world().fishingFish + r[3].uw[0]));
    }

    // void FishingInitFishStatus(): each of the six fish's status and target -1, its flag 0 (nothing without fish).
    DC_ROUTINE(0x1a98c0, "FishingInitFishStatus__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x1a98d8)
            goto fish;
        r[3].ud[0] = sx(world().fishingFish);
        if (r[3].ud[0] == 0)
            return;
        r[5] = {};
        goto test;
    fish:
        r[4].ud[0] = sx(world().fishingFish + (((((r[5].uw[0] << 3) + r[5].uw[0]) << 6) + r[5].uw[0]) << 4));
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CFish, state, call.ram, r[4].uw[0]) = 0xffffffff;
        DC_FIELD(CFish, moveMode, call.ram, r[4].uw[0]) = 0xffffffff;
        DC_FIELD(CFish, useSecondModel, call.ram, r[4].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1a98d8))
                return;
            goto fish;
        }
    }
    DC_RESUMES(0x1a98c0, 0x1a98d8);

    // int FishMenuTextureLoad(): the fish exchange menu's set-up, once (1 while 0x1D90394 is set). 0 while the
    // background read runs. Its texture entries (0x292A60, the block at 0x1D90390) with their file from the background
    // pack loaded after the block is deleted and the list cleaned; three textures kept (fishRecordTexture, the weapon
    // icons and the item icons, world.h: weaponIconTexture, itemIconTexture); the menu's messages (0); the message
    // window (0x1DA52D0) preset, its five exchange items (GetExchangeItemList + 100, at 0x1DA69B0) and window words
    // set, made (200) and stepped; 0x1D90394 set, four words, the help window (0x1DA3B10) made (GetNumberKeta(0) + 205)
    // and 0x1D9039C 126. Then 1.
    DC_ROUTINE(0x1f15d0, "FishMenuTextureLoad__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kGetTexture = 0x1312d0, kPackFile = 0x13f720,
                           kWindow = 0x1da52d0, kMakeMesWin = 0x150550;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto shalf = [&](uint32_t a) -> uint64_t {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        };
        const auto at = [&](uint32_t a) -> uint32_t & {
            r[1].ud[0] = sx((a + 0x8000) & 0xffff0000u);
            return word(call, a);
        };
        // GetPackFile(the background pack, name, 0).
        const auto packFile = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kPackFile, ret);
        };
        // CTextureManager::GetTexture(the textures, name, any block).
        const auto texture = [&](uint32_t name, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, kGetTexture, ret);
        };
        switch (call.from)
        {
        case 0x1f15f8: goto synced;
        case 0x1f160c: goto bgFile;
        case 0x1f1620: goto copy;
        case 0x1f166c: goto file;
        case 0x1f1688: goto deleted;
        case 0x1f1698: goto cleaned;
        case 0x1f16b0: goto loaded;
        case 0x1f16cc: goto tex1;
        case 0x1f16ec: goto tex2;
        case 0x1f170c: goto tex3;
        case 0x1f1728: goto mes;
        case 0x1f1738: goto mesSet;
        case 0x1f1758: goto preset;
        case 0x1f1764: goto item;
        case 0x1f176c: goto itemGot;
        case 0x1f17e0: goto made;
        case 0x1f17f0: goto stepped;
        case 0x1f1828: goto keta;
        case 0x1f1848: goto help;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(world().fishMenu.loaded)));
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 1;
            goto out;
        }
        if (call.callGuest(8, 0x13ee30, 0x1f15f8)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto out;
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x1f160c)) // GetReadBGFile
            return;
    bgFile:
        r[16] = r[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x292a60);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 2;
        for (;;)
        {
        copy:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1f1620))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(world().fishMenu.textureBlock)));
        local(0x24) = r[2].uw[0];
        local(0x30) = r[2].uw[0];
        if (packFile(0x29d428, 0x1f166c))
            return;
    file:
        local(0x2c) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(world().fishMenu.textureBlock)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133700, 0x1f1688)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x1f1698)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1340c0, 0x1f16b0)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        if (texture(0x29d438, 0x1f16cc))
            return;
    tex1:
        world().fishRecordTexture = r[2].uw[0];
        if (texture(0x29d1b0, 0x1f16ec))
            return;
    tex2:
        world().weaponIconTexture = r[2].uw[0];
        if (texture(0x29d1b8, 0x1f170c)) // "itemicon"
            return;
    tex3:
        w.itemIconTexture = r[2].uw[0];
        if (packFile(0x29d440, 0x1f1728))
            return;
    mes:
        r[4] = {};
        r[5] = r[2];
        if (call.callGuest(8, 0x22c140, 0x1f1738)) // InitMenuMesSet
            return;
    mesSet:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kWindow);
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x1f1758)) // ClsMes::Preset
            return;
    preset:
        r[4] = {};
        goto itemTest;
        for (;;)
        {
        item:
            if (call.callGuest(8, 0x1f1250, 0x1f176c)) // GetExchangeItemList
                return;
        itemGot:
            r[2].ud[0] = shalf(r[2].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] + 0x64);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(0x1da69b0 + r[3].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[5].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        itemTest:
            r[2].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f1764))
                return;
        }
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).shiftPunct = 1;
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).frameStyle = 4;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberZero = 1;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kWindow);
        r[5].ud[0] = 0xc8;
        if (call.callGuest(8, kMakeMesWin, 0x1f17e0)) // ClsMes::MakeMesWin
            return;
    made:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kWindow);
        if (call.callGuest(8, 0x14dd90, 0x1f17f0)) // ClsMes::Step
            return;
    stepped:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.loaded = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberZero = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fitToText = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).number = 0;
        r[4] = {};
        if (call.callGuest(8, 0x22df00, 0x1f1828)) // GetNumberKeta
            return;
    keta:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        r[5].ud[0] = sx(r[2].uw[0] + 0xcd);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da3b10);
        if (call.callGuest(8, kMakeMesWin, 0x1f1848))
            return;
    help:
        r[2].ud[0] = 0x7e;
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.word0C = 0x7e;
        r[16].ud[0] = 1;
    out:
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1f15d0, 0x1f15f8, 0x1f160c, 0x1f1620, 0x1f166c, 0x1f1688, 0x1f1698, 0x1f16b0, 0x1f16cc, 0x1f16ec,
               0x1f170c, 0x1f1728, 0x1f1738, 0x1f1758, 0x1f1764, 0x1f176c, 0x1f17e0, 0x1f17f0, 0x1f1828, 0x1f1848);

    // void FishingLoad(CDataAlloc2<1> *, int spot): the spot's collision polygons and data loaded (fishPolys,
    // fishPolyCount, fishData), its hook and rod frames, its sounds.
    DC_ROUTINE(0x1a87e0, "FishingLoad__FP14CDataAlloc2<1>i", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a8810: goto L1a8810;
        case 0x1a882c: goto L1a882c;
        case 0x1a8848: goto L1a8848;
        case 0x1a8864: goto L1a8864;
        case 0x1a8880: goto L1a8880;
        case 0x1a8890: goto L1a8890;
        case 0x1a88b4: goto L1a88b4;
        case 0x1a88c4: goto L1a88c4;
        case 0x1a88d8: goto L1a88d8;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b470;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1a8810)) // LoadFile
            return;
    L1a8810:
        world().fishData = r[16].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b488;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1a882c)) // GetPackFile
            return;
    L1a882c:
        r[4] = r[2];
        r[5] = r[17];
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1a8848)) // LoadMDSFile
            return;
    L1a8848:
        world().fishHookFrame = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b498;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1a8864)) // GetPackFile
            return;
    L1a8864:
        r[4] = r[2];
        r[5] = r[17];
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1a8880)) // LoadMDSFile
            return;
    L1a8880:
        world().fishRodFrame = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x127d40, 0x1a8890)) // C::__ct
            return;
    L1a8890:
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, ownLight, call.ram, call.sp() + 0x44) = static_cast<uint8_t>(r[6].uw[0]);
        r[4].ud[0] = sx(world().fishRodFrame);
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[7].ud[0] = 0x200;
            if (call.callGuest(8, 0x128b50, 0x1a88b4)) // C::SetAttr
                return;
        }
    L1a88b4:
        r[4] = r[17];
        r[5].ud[0] = 0x1800;
        if (call.callGuest(8, 0x1278a0, 0x1a88c4)) // CDataAlloc2_1_::Alloc
            return;
    L1a88c4:
        w.fishPolys = r[2].uw[0];
        w.fishPolyCount = 0;
        r[4].ud[0] = 0x2f;
        if (call.callGuest(8, 0x15b6d0, 0x1a88d8)) // SndSPSeLoad
            return;
    L1a88d8:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1a87e0, 0x1a8810, 0x1a882c, 0x1a8848, 0x1a8864, 0x1a8880, 0x1a8890, 0x1a88b4, 0x1a88c4, 0x1a88d8);

    // void FishingSetWaterLevel(float, float): the water levels, the ground the same.
    DC_ROUTINE(0x1a9190, "FishingSetWaterLevel__Fff", calls, none)
    {
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a91ac: goto L1a91ac;
        default: break;
        }
        call.open(0x10, saves);
        w.fishWaterLevel = f[12];
        w.fishWaterLevel2 = f[13];
        f[12] = f[13];
        if (call.callGuest(8, 0x1a91c0, 0x1a91ac)) // FishingSetGroundLevel
            return;
    L1a91ac:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1a9190, 0x1a91ac);

    // void FishingSetGroundLevel(float, float): the ground levels under the water.
    DC_ROUTINE(0x1a91c0, "FishingSetGroundLevel__Fff", leaf, none)
    {
        world().fishGroundLevel = call.ctx->fu[12];
        world().fishGroundLevel2 = call.ctx->fu[13];
    }

    // void FishingSetCPoly(CCPoly *, int): the spot's collision polygons set.
    DC_ROUTINE(0x1a91e0, "FishingSetCPoly__FP6CCPolyi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a922c: goto L1a922c;
        case 0x1a9208: goto L1a9208;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[18] = {};
        goto L1a9230;
        for (;;)
        {
        L1a9208:
            r[3].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 4);
            r[2].ud[0] = sx(w.fishPolys);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[6].ud[0] = 0x50;
            if (call.callGuest(8, 0x1033b0, 0x1a922c)) // memcpy
                return;
        L1a922c:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1a9230:
            r[3].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9208))
                return;
        }
        w.fishPolyCount = r[16].uw[0];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a91e0, 0x1a922c, 0x1a9208);

    // void FishLineStep(float *, float *): the line's and float's step: sinking to the water and the ground, against
    // the spot's polygons (fishLineHit).
    DC_ROUTINE(0x1aa340, "FishLineStep__FPfPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1aa390: goto L1aa390;
        case 0x1aa3a4: goto L1aa3a4;
        case 0x1aa3ec: goto L1aa3ec;
        case 0x1aa418: goto L1aa418;
        case 0x1aa474: goto L1aa474;
        case 0x1aa488: goto L1aa488;
        case 0x1aa4d0: goto L1aa4d0;
        case 0x1aa4fc: goto L1aa4fc;
        case 0x1aa58c: goto L1aa58c;
        case 0x1aa600: goto L1aa600;
        case 0x1aa5ac: goto L1aa5ac;
        case 0x1aa68c: goto L1aa68c;
        case 0x1aa634: goto L1aa634;
        case 0x1aa700: goto L1aa700;
        case 0x1aa6a8: goto L1aa6a8;
        case 0x1aa734: goto L1aa734;
        case 0x1aa74c: goto L1aa74c;
        case 0x1aa7bc: goto L1aa7bc;
        case 0x1aa7c8: goto L1aa7c8;
        case 0x1aa7f0: goto L1aa7f0;
        case 0x1aa804: goto L1aa804;
        case 0x1aa818: goto L1aa818;
        case 0x1aa82c: goto L1aa82c;
        case 0x1aa758: goto L1aa758;
        case 0x1aa854: goto L1aa854;
        case 0x1aa8b0: goto L1aa8b0;
        case 0x1aa8bc: goto L1aa8bc;
        case 0x1aa8f8: goto L1aa8f8;
        case 0x1aa91c: goto L1aa91c;
        case 0x1aa940: goto L1aa940;
        case 0x1aa860: goto L1aa860;
        case 0x1aa96c: goto L1aa96c;
        case 0x1aa978: goto L1aa978;
        case 0x1aa9a0: goto L1aa9a0;
        case 0x1aa9b4: goto L1aa9b4;
        case 0x1aa9d0: goto L1aa9d0;
        case 0x1aa9ec: goto L1aa9ec;
        case 0x1aaa48: goto L1aaa48;
        case 0x1aaa54: goto L1aaa54;
        case 0x1aaa90: goto L1aaa90;
        case 0x1aaab4: goto L1aaab4;
        case 0x1aaad8: goto L1aaad8;
        case 0x1aa9f8: goto L1aa9f8;
        case 0x1aab0c: goto L1aab0c;
        case 0x1aab24: goto L1aab24;
        case 0x1aab48: goto L1aab48;
        case 0x1aab60: goto L1aab60;
        case 0x1aa71c: goto L1aa71c;
        case 0x1aabb8: goto L1aabb8;
        case 0x1aabd8: goto L1aabd8;
        case 0x1aabf4: goto L1aabf4;
        case 0x1aac88: goto L1aac88;
        case 0x1aacc0: goto L1aacc0;
        case 0x1aab7c: goto L1aab7c;
        case 0x1aad18: goto L1aad18;
        case 0x1aad98: goto L1aad98;
        case 0x1aadac: goto L1aadac;
        case 0x1aacdc: goto L1aacdc;
        case 0x1aae04: goto L1aae04;
        case 0x1aaeb8: goto L1aaeb8;
        case 0x1ab074: goto L1ab074;
        case 0x1ab088: goto L1ab088;
        case 0x1aadc8: goto L1aadc8;
        default: break;
        }
        call.open(0x110, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        r[2].ud[0] = sx(w.fishPolys);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55fa0;
            if (call.callGuest(8, 0x121830, 0x1aa390)) // sceVu0CopyVector
                return;
        L1aa390:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55fa0;
            if (call.callGuest(8, 0x121830, 0x1aa3a4)) // sceVu0CopyVector
                return;
        L1aa3a4:
            r[2].ud[0] = 0x42200000;
            f[1] = r[2].uw[0];
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84), f[1]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94), f[1]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = f[0];
            r[4].ud[0] = sx(w.fishPolys);
            r[5].ud[0] = sx(w.fishPolyCount);
            r[6].ud[0] = sx(call.sp() + 0x80);
            r[7].ud[0] = sx(call.sp() + 0x90);
            r[8].ud[0] = sx(call.sp() + 0xc0);
            r[9].ud[0] = 1;
            r[10] = {};
            if (call.callGuest(8, 0x149d50, 0x1aa3ec)) // CheckHit
                return;
        L1aa3ec:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                r[2].ud[0] = sx(w.fishPolys + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                if (call.callGuest(8, 0x121648, 0x1aa418)) // sceVu0Normalize
                    return;
            L1aa418:
                f[2] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1aa440;
                }
                f[2] = f[2] ^ 0x80000000;
            L1aa440:
                f[1] = gpWord(call, -0x7d8c);
                {
                    const bool c = bozo::ps2f::le(f[2], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1aa460;
                }
                f[0] = bozo::fadd(call.ctx, f[1], word(call, call.sp() + 0xc4));
                w.fishGroundLevel2 = f[0];
            }
        L1aa460:
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55f50;
            if (call.callGuest(8, 0x121830, 0x1aa474)) // sceVu0CopyVector
                return;
        L1aa474:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55f50;
            if (call.callGuest(8, 0x121830, 0x1aa488)) // sceVu0CopyVector
                return;
        L1aa488:
            r[2].ud[0] = 0x42200000;
            f[1] = r[2].uw[0];
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4), f[1]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4), f[1]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = f[0];
            r[4].ud[0] = sx(w.fishPolys);
            r[5].ud[0] = sx(w.fishPolyCount);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7].ud[0] = sx(call.sp() + 0xb0);
            r[8].ud[0] = sx(call.sp() + 0xc0);
            r[9].ud[0] = 1;
            r[10] = {};
            if (call.callGuest(8, 0x149d50, 0x1aa4d0)) // CheckHit
                return;
        L1aa4d0:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4);
                r[2].ud[0] = sx(w.fishPolys + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                if (call.callGuest(8, 0x121648, 0x1aa4fc)) // sceVu0Normalize
                    return;
            L1aa4fc:
                f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1aa524;
                }
                f[1] = f[1] ^ 0x80000000;
            L1aa524:
                f[0] = gpWord(call, -0x7d8c);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1aa54c;
                }
                r[2].ud[0] = 0x3f800000;
                f[1] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[1], word(call, call.sp() + 0xc4));
                w.fishGroundLevel = f[0];
            }
        }
    L1aa54c:
        f[0] = w.fishGroundLevel;
        f[1] = w.fishGroundLevel2;
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1aa570;
        }
        w.fishLineHit = f[0];
        goto L1aa574;
    L1aa570:
        w.fishLineHit = f[1];
    L1aa574:
        f[20] = w.fishWaterLevel;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56430;
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x1aa58c)) // sceVu0CopyVector
            return;
    L1aa58c:
        r[3].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1d50000;
        rodTop(call.ram).w = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        fishhook(call.ram).w = r[3].uw[0];
        r[16] = {};
        goto L1aa604;
        for (;;)
        {
        L1aa5ac:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d56134u + r[3].uw[0]);
            f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7d88));
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d5613cu + r[3].uw[0]);
            DC_MEMBER(FVector, w, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d55e30u + r[3].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56130;
            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5] = r[4];
            if (call.callGuest(8, 0x1217a0, 0x1aa600)) // sceVu0AddVector
                return;
        L1aa600:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aa604:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aa5ac))
                return;
        }
        f[21] = world().fishPull;
        r[1].ud[0] = 0x1d50000;
        f[0] = bozo::fadd(call.ctx, fishLinePoints(call.ram).points[23].y, f[21]);
        r[1].ud[0] = 0x1d50000;
        fishLinePoints(call.ram).points[23].y = f[0];
        r[16] = {};
        goto L1aa690;
        for (;;)
        {
        L1aa634:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d56314u + r[3].uw[0]);
            f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], bozo::fadd(call.ctx, gpWord(call, -0x7d88), f[21]));
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d5631cu + r[3].uw[0]);
            DC_MEMBER(FVector, w, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d562b0u + r[3].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56310;
            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5] = r[4];
            if (call.callGuest(8, 0x1217a0, 0x1aa68c)) // sceVu0AddVector
                return;
        L1aa68c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aa690:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aa634))
                return;
        }
        r[16] = {};
        goto L1aa704;
        for (;;)
        {
        L1aa6a8:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563d4u + r[3].uw[0]);
            f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], bozo::fadd(call.ctx, gpWord(call, -0x7d88), f[21]));
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563dcu + r[3].uw[0]);
            DC_MEMBER(FVector, w, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d56350u + r[3].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d563d0;
            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5] = r[4];
            if (call.callGuest(8, 0x1217a0, 0x1aa700)) // sceVu0AddVector
                return;
        L1aa700:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aa704:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aa6a8))
                return;
        }
        r[17] = {};
        goto L1aab64;
        for (;;)
        {
        L1aa71c:
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d55e30;
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d56430;
            if (call.callGuest(8, 0x121830, 0x1aa734)) // sceVu0CopyVector
                return;
        L1aa734:
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d55fb0;
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d56430;
            if (call.callGuest(8, 0x121830, 0x1aa74c)) // sceVu0CopyVector
                return;
        L1aa74c:
            r[16].ud[0] = 1;
            goto L1aa830;
            for (;;)
            {
            L1aa758:
                f[21] = 0x3f000000;
                r[2].ud[0] = 0x17;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    f[21] = gpWord(call, -0x7f7c);
                }
                f[0] = 0x3f800000;
                f[22] = bozo::fsub(call.ctx, f[0], f[21]);
                r[2].ud[0] = 0x1d50000;
                r[18].ud[0] = sx(0x1d55e30u + ((r[16].uw[0] - 0x1) << 4));
                r[3].ud[0] = sx(r[16].uw[0] << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d55e30;
                r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5] = r[18];
                r[6] = r[19];
                if (call.callGuest(8, 0x1217b8, 0x1aa7bc)) // sceVu0SubVector
                    return;
            L1aa7bc:
                r[4].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x123560, 0x1aa7c8)) // DistVector
                    return;
            L1aa7c8:
                f[2] = bozo::fsub(call.ctx, f[0], gpWord(call, -0x784c));
                f[12] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[22], f[2]), f[0]);
                f[1] = bozo::fmul(call.ctx, f[21], f[2]);
                f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(call.sp() + 0xf0);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1217e8, 0x1aa7f0)) // sceVu0ScaleVector
                    return;
            L1aa7f0:
                r[4].ud[0] = sx(call.sp() + 0x100);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                f[12] = f[21];
                if (call.callGuest(8, 0x1217e8, 0x1aa804)) // sceVu0ScaleVector
                    return;
            L1aa804:
                r[4] = r[18];
                r[5] = r[18];
                r[6].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x1217b8, 0x1aa818)) // sceVu0SubVector
                    return;
            L1aa818:
                r[4] = r[19];
                r[5] = r[19];
                r[6].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x1217a0, 0x1aa82c)) // sceVu0AddVector
                    return;
            L1aa82c:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1aa830:
                r[2].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1aa758))
                    return;
            }
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d562b0;
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55fa0;
            if (call.callGuest(8, 0x121830, 0x1aa854)) // sceVu0CopyVector
                return;
        L1aa854:
            r[16] = {};
            goto L1aa944;
            for (;;)
            {
            L1aa860:
                r[4].ud[0] = sx(r[16].uw[0] << 3);
                r[2].ud[0] = 0x270000;
                r[18].ud[0] = sx(0x26af80u + r[4].uw[0]);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = sx(0x1d562b0u + (DC_FIELD(FishLinePair, a, call.ram, r[18].uw[0]) << 4));
                r[2].ud[0] = 0x270000;
                r[19].ud[0] = sx(0x26af84u + r[4].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(FishLinePair, b, call.ram, r[19].uw[0]) << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d562b0;
                r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1217b8, 0x1aa8b0)) // sceVu0SubVector
                    return;
            L1aa8b0:
                r[4].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x123560, 0x1aa8bc)) // DistVector
                    return;
            L1aa8bc:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(0x1d56340u + r[3].uw[0]);
                f[2] = bozo::fsub(call.ctx, f[0], DC_ELEMENT(FishLinkLengths, lengths, call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x3f000000;
                f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[2]);
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(call.sp() + 0xf0);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1217e8, 0x1aa8f8)) // sceVu0ScaleVector
                    return;
            L1aa8f8:
                r[3].ud[0] = sx(DC_FIELD(FishLinePair, a, call.ram, r[18].uw[0]) << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d562b0;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x1217b8, 0x1aa91c)) // sceVu0SubVector
                    return;
            L1aa91c:
                r[3].ud[0] = sx(DC_MEMBER(FishLinePair, b, call.ram, r[19].uw[0]) << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d562b0;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x1217a0, 0x1aa940)) // sceVu0AddVector
                    return;
            L1aa940:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1aa944:
                r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1aa860))
                    return;
            }
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55f50;
            r[2].ud[0] = 0x1d50000;
            r[6].ud[0] = 0x1d56350;
            if (call.callGuest(8, 0x1217b8, 0x1aa96c)) // sceVu0SubVector
                return;
        L1aa96c:
            r[4].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x123560, 0x1aa978)) // DistVector
                return;
        L1aa978:
            f[12] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[0], gpWord(call, -0x7e00)), f[0]);
            f[1] = bozo::fmul(call.ctx, f[0], gpWord(call, -0x7d8c));
            f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x1217e8, 0x1aa9a0)) // sceVu0ScaleVector
                return;
        L1aa9a0:
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x1aa9b4)) // sceVu0ScaleVector
                return;
        L1aa9b4:
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d55f50;
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55f50;
            r[6].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x1217b8, 0x1aa9d0)) // sceVu0SubVector
                return;
        L1aa9d0:
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d56350;
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d56350;
            r[6].ud[0] = sx(call.sp() + 0x100);
            if (call.callGuest(8, 0x1217a0, 0x1aa9ec)) // sceVu0AddVector
                return;
        L1aa9ec:
            r[16] = {};
            goto L1aaadc;
            for (;;)
            {
            L1aa9f8:
                r[4].ud[0] = sx(r[16].uw[0] << 3);
                r[2].ud[0] = 0x270000;
                r[18].ud[0] = sx(0x26afa0u + r[4].uw[0]);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = sx(0x1d56350u + (DC_FIELD(FishLinePair, a, call.ram, r[18].uw[0]) << 4));
                r[2].ud[0] = 0x270000;
                r[19].ud[0] = sx(0x26afa4u + r[4].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(FishLinePair, b, call.ram, r[19].uw[0]) << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d56350;
                r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1217b8, 0x1aaa48)) // sceVu0SubVector
                    return;
            L1aaa48:
                r[4].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x123560, 0x1aaa54)) // DistVector
                    return;
            L1aaa54:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(0x1d56410u + r[3].uw[0]);
                f[2] = bozo::fsub(call.ctx, f[0], DC_ELEMENT(FishLinkLengths, lengths, call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x3f000000;
                f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[2]);
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(call.sp() + 0xf0);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1217e8, 0x1aaa90)) // sceVu0ScaleVector
                    return;
            L1aaa90:
                r[3].ud[0] = sx(DC_FIELD(FishLinePair, a, call.ram, r[18].uw[0]) << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d56350;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x1217b8, 0x1aaab4)) // sceVu0SubVector
                    return;
            L1aaab4:
                r[3].ud[0] = sx(DC_MEMBER(FishLinePair, b, call.ram, r[19].uw[0]) << 4);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d56350;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x1217a0, 0x1aaad8)) // sceVu0AddVector
                    return;
            L1aaad8:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1aaadc:
                r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1aa9f8))
                    return;
            }
            r[3].ud[0] = sx(world().fishHook);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d55fa0;
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56440;
                if (call.callGuest(8, 0x121830, 0x1aab0c)) // sceVu0CopyVector
                    return;
            L1aab0c:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d562b0;
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56440;
                if (call.callGuest(8, 0x121830, 0x1aab24)) // sceVu0CopyVector
                    return;
            }
        L1aab24:
            r[3].ud[0] = sx(world().fishUki);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d55f50;
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56450;
                if (call.callGuest(8, 0x121830, 0x1aab48)) // sceVu0CopyVector
                    return;
            L1aab48:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d56350;
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d56450;
                if (call.callGuest(8, 0x121830, 0x1aab60)) // sceVu0CopyVector
                    return;
            }
        L1aab60:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1aab64:
            r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aa71c))
                return;
        }
        r[16] = {};
        goto L1aacc4;
        for (;;)
        {
        L1aab7c:
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[18].ud[0] = sx(0x1d56130u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[19].ud[0] = sx(0x1d55e30u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d55fb0;
            r[20].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4] = r[18];
            r[5] = r[19];
            r[6] = r[20];
            if (call.callGuest(8, 0x1217b8, 0x1aabb8)) // sceVu0SubVector
                return;
        L1aabb8:
            r[2].ud[0] = 0x17;
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[4] = r[18];
                r[5] = r[18];
                f[12] = gpWord(call, -0x7f70);
                if (call.callGuest(8, 0x1217e8, 0x1aabd8)) // sceVu0ScaleVector
                    return;
            L1aabd8:
            }
            else
            {
                r[4] = r[18];
                r[5] = r[18];
                f[12] = gpWord(call, -0x7d84);
                if (call.callGuest(8, 0x1217e8, 0x1aabf4)) // sceVu0ScaleVector
                    return;
            }
        L1aabf4:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d55e34;
            r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            f[0] = DC_MEMBER(FVector, y, call.ram, r[3].uw[0]);
            f[1] = w.fishLineHit;
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aac60;
            }
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = f[1];
            f[2] = gpWord(call, -0x7e2c);
            DC_FIELD(FVector, x, call.ram, r[18].uw[0]) = bozo::fmul(call.ctx, DC_FIELD(FVector, x, call.ram, r[18].uw[0]), f[2]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d56134u + r[17].uw[0]);
            f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7d80));
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d56138u + r[17].uw[0]);
            f[0] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[2]);
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = f[0];
        L1aac60:
            f[0] = DC_MEMBER(FVector, y, call.ram, r[3].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aacb0;
            }
            r[4] = r[18];
            r[5] = r[18];
            f[12] = gpWord(call, -0x7e2c);
            if (call.callGuest(8, 0x1217e8, 0x1aac88)) // sceVu0ScaleVector
                return;
        L1aac88:
            r[1].ud[0] = sd(r[16].ud[0]) < 19 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(0x1d56134u + r[17].uw[0]);
                f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f80));
                DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
            }
        L1aacb0:
            r[4] = r[20];
            r[5] = r[19];
            if (call.callGuest(8, 0x121830, 0x1aacc0)) // sceVu0CopyVector
                return;
        L1aacc0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aacc4:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aab7c))
                return;
        }
        r[16] = {};
        goto L1aadb0;
        for (;;)
        {
        L1aacdc:
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[18].ud[0] = sx(0x1d56310u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[19].ud[0] = sx(0x1d562b0u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d562e0;
            r[20].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4] = r[18];
            r[5] = r[19];
            r[6] = r[20];
            if (call.callGuest(8, 0x1217b8, 0x1aad18)) // sceVu0SubVector
                return;
        L1aad18:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d562b4u + r[17].uw[0]);
            f[0] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
            f[1] = w.fishGroundLevel2;
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aad88;
            }
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[1];
            DC_FIELD(FVector, x, call.ram, r[18].uw[0]) = bozo::fmul(call.ctx, DC_FIELD(FVector, x, call.ram, r[18].uw[0]), gpWord(call, -0x7e00));
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d56314u + r[17].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = bozo::fmul(call.ctx, DC_MEMBER(FVector, y, call.ram, r[2].uw[0]), gpWord(call, -0x7d7c));
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d56318u + r[17].uw[0]);
            f[1] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7e00));
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = f[0];
        L1aad88:
            r[4] = r[20];
            r[5] = r[19];
            if (call.callGuest(8, 0x121830, 0x1aad98)) // sceVu0CopyVector
                return;
        L1aad98:
            r[4] = r[18];
            r[5] = r[18];
            f[12] = gpWord(call, -0x7d78);
            if (call.callGuest(8, 0x1217e8, 0x1aadac)) // sceVu0ScaleVector
                return;
        L1aadac:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aadb0:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aacdc))
                return;
        }
        r[16] = {};
        goto L1ab08c;
        for (;;)
        {
        L1aadc8:
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[19].ud[0] = sx(0x1d563d0u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[20].ud[0] = sx(0x1d56350u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56390;
            r[21].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4] = r[19];
            r[5] = r[20];
            r[6] = r[21];
            if (call.callGuest(8, 0x1217b8, 0x1aae04)) // sceVu0SubVector
                return;
        L1aae04:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56354;
            r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            f[0] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
            f[1] = w.fishGroundLevel;
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aae70;
            }
            DC_MEMBER(FVector, y, call.ram, r[18].uw[0]) = f[1];
            f[2] = gpWord(call, -0x7f60);
            DC_FIELD(FVector, x, call.ram, r[19].uw[0]) = bozo::fmul(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), f[2]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563d4u + r[17].uw[0]);
            f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7d74));
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563d8u + r[17].uw[0]);
            f[0] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[2]);
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = f[0];
        L1aae70:
            if (r[16].ud[0] != 0)
            {
                f[0] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1aaed4;
                }
                r[1].ud[0] = 0x1d50000;
                f[0] = ukip(call.ram).points[0].y;
                {
                    const bool c = bozo::ps2f::lt(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1aaed4;
                }
                r[4] = r[19];
                r[5] = r[19];
                f[12] = gpWord(call, -0x7f60);
                if (call.callGuest(8, 0x1217e8, 0x1aaeb8)) // sceVu0ScaleVector
                    return;
            L1aaeb8:
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(0x1d563d4u + r[17].uw[0]);
                f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7d70));
                DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
            }
        L1aaed4:
            r[1].ud[0] = 0x1d50000;
            f[3] = ukip(call.ram).points[0].y;
            {
                const bool c = bozo::ps2f::lt(f[3], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aafb4;
            }
            f[0] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[20]);
                call.leaveCondition(c);
                if (c)
                    goto L1aafb4;
            }
            f[4] = bozo::fsub(call.ctx, f[3], f[0]);
            f[2] = f[4];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[4], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aaf2c;
            }
            f[2] = f[4] ^ 0x80000000;
        L1aaf2c:
            f[1] = gpWord(call, -0x7f60);
            DC_FIELD(FVector, x, call.ram, r[19].uw[0]) = bozo::fmul(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), f[1]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563d8u + r[17].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[1]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[4], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aaf78;
            }
            f[4] = f[4] ^ 0x80000000;
        L1aaf78:
            f[0] = gpWord(call, -0x7f5c);
            {
                const bool c = bozo::ps2f::le(f[4], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1aafb4;
            }
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, gpWord(call, -0x7d70), bozo::fsub(call.ctx, f[20], f[3])), f[2]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563d4u + r[17].uw[0]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[2].uw[0]), f[1]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
        L1aafb4:
            f[4] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[4], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab064;
            }
            {
                const bool c = bozo::ps2f::lt(f[3], f[20]);
                call.leaveCondition(c);
                if (c)
                    goto L1ab064;
            }
            f[2] = bozo::fsub(call.ctx, f[4], f[3]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab000;
            }
            f[2] = f[2] ^ 0x80000000;
        L1ab000:
            f[1] = bozo::fsub(call.ctx, f[3], f[4]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab028;
            }
            f[1] = f[1] ^ 0x80000000;
        L1ab028:
            f[0] = gpWord(call, -0x7f5c);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1ab064;
            }
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, gpWord(call, -0x7d70), bozo::fsub(call.ctx, f[20], f[4])), f[2]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d563d4u + r[17].uw[0]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[2].uw[0]), f[1]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
        L1ab064:
            r[4] = r[21];
            r[5] = r[20];
            if (call.callGuest(8, 0x121830, 0x1ab074)) // sceVu0CopyVector
                return;
        L1ab074:
            r[4] = r[19];
            r[5] = r[19];
            f[12] = gpWord(call, -0x7d84);
            if (call.callGuest(8, 0x1217e8, 0x1ab088)) // sceVu0ScaleVector
                return;
        L1ab088:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ab08c:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aadc8))
                return;
        }
        f[0] = w.fishWaterLevel2;
        w.fishGroundLevel = f[0];
        w.fishGroundLevel2 = f[0];
        w.fishLineHit = f[0];
        world().fishUki = 0;
        world().fishHook = 0;
        world().fishPull = 0;
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1aa340, 0x1aa390, 0x1aa3a4, 0x1aa3ec, 0x1aa418, 0x1aa474, 0x1aa488, 0x1aa4d0, 0x1aa4fc, 0x1aa58c,
               0x1aa600, 0x1aa5ac, 0x1aa68c, 0x1aa634, 0x1aa700, 0x1aa6a8, 0x1aa734, 0x1aa74c, 0x1aa7bc, 0x1aa7c8,
               0x1aa7f0, 0x1aa804, 0x1aa818, 0x1aa82c, 0x1aa758, 0x1aa854, 0x1aa8b0, 0x1aa8bc, 0x1aa8f8, 0x1aa91c,
               0x1aa940, 0x1aa860, 0x1aa96c, 0x1aa978, 0x1aa9a0, 0x1aa9b4, 0x1aa9d0, 0x1aa9ec, 0x1aaa48, 0x1aaa54,
               0x1aaa90, 0x1aaab4, 0x1aaad8, 0x1aa9f8, 0x1aab0c, 0x1aab24, 0x1aab48, 0x1aab60, 0x1aa71c, 0x1aabb8,
               0x1aabd8, 0x1aabf4, 0x1aac88, 0x1aacc0, 0x1aab7c, 0x1aad18, 0x1aad98, 0x1aadac, 0x1aacdc, 0x1aae04,
               0x1aaeb8, 0x1ab074, 0x1ab088, 0x1aadc8);

    // float FishingGetWaterLevel(): the fishing spot's water level.
    DC_ROUTINE(0x1a91d0, "FishingGetWaterLevel__Fv", leaf, f0) { call.ctx->fu[0] = world().fishWaterLevel; }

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
    DC_ROUTINE(0x1a9bf0, "FishLineInit__FPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a9c38: goto L1a9c38;
        case 0x1a9c48: goto L1a9c48;
        case 0x1a9c78: goto L1a9c78;
        case 0x1a9c90: goto L1a9c90;
        case 0x1a9ca8: goto L1a9ca8;
        case 0x1a9c5c: goto L1a9c5c;
        case 0x1a9cf4: goto L1a9cf4;
        case 0x1a9cd4: goto L1a9cd4;
        case 0x1a9d10: goto L1a9d10;
        case 0x1a9dac: goto L1a9dac;
        case 0x1a9dc4: goto L1a9dc4;
        case 0x1a9d88: goto L1a9d88;
        case 0x1a9e2c: goto L1a9e2c;
        case 0x1a9de0: goto L1a9de0;
        case 0x1a9e7c: goto L1a9e7c;
        case 0x1a9e5c: goto L1a9e5c;
        case 0x1a9e98: goto L1a9e98;
        case 0x1a9f70: goto L1a9f70;
        case 0x1a9f88: goto L1a9f88;
        case 0x1a9f4c: goto L1a9f4c;
        case 0x1a9ff0: goto L1a9ff0;
        case 0x1a9fa4: goto L1a9fa4;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        w.fishUki = 0;
        w.fishHook = 0;
        w.fishPull = 0;
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26afd0;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56430;
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x1a9c38)) // sceVu0CopyVector
            return;
    L1a9c38:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x1a9c48)) // sceVu0CopyVector
            return;
    L1a9c48:
        r[3].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x3c) = r[3].uw[0];
        r[16] = {};
        goto L1a9cbc;
        for (;;)
        {
        L1a9c5c:
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d55e30;
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x121830, 0x1a9c78)) // sceVu0CopyVector
                return;
        L1a9c78:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d55fb0;
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x121830, 0x1a9c90)) // sceVu0CopyVector
                return;
        L1a9c90:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56130;
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x121830, 0x1a9ca8)) // sceVu0CopyVector
                return;
        L1a9ca8:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x784c));
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9cbc:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9c5c))
                return;
        }
        r[16] = {};
        goto L1a9cf8;
        for (;;)
        {
        L1a9cd4:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d562b0u + r[3].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55fa0;
            if (call.callGuest(8, 0x121830, 0x1a9cf4)) // sceVu0CopyVector
                return;
        L1a9cf4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9cf8:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9cd4))
                return;
        }
        r[16].ud[0] = 1;
        goto L1a9d3c;
        for (;;)
        {
        L1a9d10:
            r[3].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d562b4u + (r[16].uw[0] << 4));
            f[1] = DC_MEMBER(HookPoints, points[0].y, call.ram, r[4].uw[0]);
            r[3].ud[0] = 0x40000000;
            f[0] = bozo::fsub(call.ctx, f[1], r[3].uw[0]);
            DC_MEMBER(HookPoints, points[0].y, call.ram, r[4].uw[0]) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9d3c:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9d10))
                return;
        }
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x3f800000;
        f[1] = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        hookp(call.ram).points[1].x = bozo::fsub(call.ctx, hookp(call.ram).points[1].x, f[1]);
        r[1].ud[0] = 0x1d50000;
        f[0] = bozo::fadd(call.ctx, hookp(call.ram).points[2].x, f[1]);
        r[1].ud[0] = 0x1d50000;
        hookp(call.ram).points[2].x = f[0];
        r[16] = {};
        goto L1a9dc8;
        for (;;)
        {
        L1a9d88:
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d562e0u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d562b0;
            r[5].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            if (call.callGuest(8, 0x121830, 0x1a9dac)) // sceVu0CopyVector
                return;
        L1a9dac:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56310;
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x121830, 0x1a9dc4)) // sceVu0CopyVector
                return;
        L1a9dc4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9dc8:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9d88))
                return;
        }
        r[16] = {};
        goto L1a9e44;
        for (;;)
        {
        L1a9de0:
            r[5].ud[0] = sx(r[16].uw[0] << 3);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x26af80u + r[5].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(FishLinePair, a, call.ram, r[2].uw[0]) << 4);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d562b0u + r[3].uw[0]);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x26af84u + r[5].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(FishLinePair, b, call.ram, r[2].uw[0]) << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d562b0;
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x123590, 0x1a9e2c)) // DistVector
                return;
        L1a9e2c:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = sx(0x1d56340u + r[4].uw[0]);
            DC_ELEMENT(FishLinkLengths, lengths, call.ram, r[3].uw[0]) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9e44:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9de0))
                return;
        }
        r[16] = {};
        goto L1a9e80;
        for (;;)
        {
        L1a9e5c:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d56350u + r[3].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d55f50;
            if (call.callGuest(8, 0x121830, 0x1a9e7c)) // sceVu0CopyVector
                return;
        L1a9e7c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9e80:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9e5c))
                return;
        }
        r[16].ud[0] = 1;
        goto L1a9ebc;
        for (;;)
        {
        L1a9e98:
            r[4].ud[0] = sx(r[16].uw[0] << 4);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = sx(0x1d56354u + r[4].uw[0]);
            f[1] = DC_MEMBER(Ukip, points[0].y, call.ram, r[3].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7ee4));
            DC_MEMBER(Ukip, points[0].y, call.ram, r[3].uw[0]) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9ebc:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9e98))
                return;
        }
        r[1].ud[0] = 0x1d50000;
        r[1].ud[0] = 0x1d50000;
        ukip(call.ram).points[1].z = bozo::fadd(call.ctx, ukip(call.ram).points[1].z, gpWord(call, -0x7ee0));
        r[1].ud[0] = 0x1d50000;
        f[2] = gpWord(call, -0x7ee4);
        r[1].ud[0] = 0x1d50000;
        ukip(call.ram).points[2].x = bozo::fadd(call.ctx, ukip(call.ram).points[2].x, f[2]);
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x3f000000;
        f[1] = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        ukip(call.ram).points[2].z = bozo::fsub(call.ctx, ukip(call.ram).points[2].z, f[1]);
        r[1].ud[0] = 0x1d50000;
        r[1].ud[0] = 0x1d50000;
        ukip(call.ram).points[3].x = bozo::fsub(call.ctx, ukip(call.ram).points[3].x, f[2]);
        r[1].ud[0] = 0x1d50000;
        f[0] = bozo::fsub(call.ctx, ukip(call.ram).points[3].z, f[1]);
        r[1].ud[0] = 0x1d50000;
        ukip(call.ram).points[3].z = f[0];
        r[16] = {};
        goto L1a9f8c;
        for (;;)
        {
        L1a9f4c:
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d56390u + r[17].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56350;
            r[5].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            if (call.callGuest(8, 0x121830, 0x1a9f70)) // sceVu0CopyVector
                return;
        L1a9f70:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d563d0;
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x121830, 0x1a9f88)) // sceVu0CopyVector
                return;
        L1a9f88:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a9f8c:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9f4c))
                return;
        }
        r[16] = {};
        goto L1aa008;
        for (;;)
        {
        L1a9fa4:
            r[5].ud[0] = sx(r[16].uw[0] << 3);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x26afa0u + r[5].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(FishLinePair, a, call.ram, r[2].uw[0]) << 4);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d56350u + r[3].uw[0]);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x26afa4u + r[5].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(FishLinePair, b, call.ram, r[2].uw[0]) << 4);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56350;
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x123590, 0x1a9ff0)) // DistVector
                return;
        L1a9ff0:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = sx(0x1d56410u + r[4].uw[0]);
            DC_ELEMENT(FishLinkLengths, lengths, call.ram, r[3].uw[0]) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aa008:
            r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9fa4))
                return;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1a9bf0, 0x1a9c38, 0x1a9c48, 0x1a9c78, 0x1a9c90, 0x1a9ca8, 0x1a9c5c, 0x1a9cf4, 0x1a9cd4, 0x1a9d10,
               0x1a9dac, 0x1a9dc4, 0x1a9d88, 0x1a9e2c, 0x1a9de0, 0x1a9e7c, 0x1a9e5c, 0x1a9e98, 0x1a9f70, 0x1a9f88,
               0x1a9f4c, 0x1a9ff0, 0x1a9fa4);

    // void FishLineSetUki(float *, float): the line's float (fishUki) placed.
    DC_ROUTINE(0x1aa030, "FishLineSetUki__FPff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1aa07c: goto L1aa07c;
        case 0x1aa090: goto L1aa090;
        case 0x1aa0ac: goto L1aa0ac;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[5] = r[4];
        f[20] = f[12];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1aa068;
        }
        w.fishUki = 0;
        goto L1aa0b4;
    L1aa068:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56350;
        if (call.callGuest(8, 0x1217b8, 0x1aa07c)) // sceVu0SubVector
            return;
    L1aa07c:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[4];
        f[12] = f[20];
        if (call.callGuest(8, 0x1217e8, 0x1aa090)) // sceVu0ScaleVector
            return;
    L1aa090:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56450;
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56350;
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1217a0, 0x1aa0ac)) // sceVu0AddVector
            return;
    L1aa0ac:
        r[3].ud[0] = 1;
        w.fishUki = r[3].uw[0];
    L1aa0b4:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1aa030, 0x1aa07c, 0x1aa090, 0x1aa0ac);

    // void FishLineSetHook(float *, float): the line's hook (fishHook) placed.
    DC_ROUTINE(0x1aa0d0, "FishLineSetHook__FPff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1aa11c: goto L1aa11c;
        case 0x1aa130: goto L1aa130;
        case 0x1aa14c: goto L1aa14c;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[5] = r[4];
        f[20] = f[12];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1aa108;
        }
        w.fishHook = 0;
        goto L1aa154;
    L1aa108:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d562b0;
        if (call.callGuest(8, 0x1217b8, 0x1aa11c)) // sceVu0SubVector
            return;
    L1aa11c:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[4];
        f[12] = f[20];
        if (call.callGuest(8, 0x1217e8, 0x1aa130)) // sceVu0ScaleVector
            return;
    L1aa130:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56440;
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d562b0;
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1217a0, 0x1aa14c)) // sceVu0AddVector
            return;
    L1aa14c:
        r[3].ud[0] = 1;
        w.fishHook = r[3].uw[0];
    L1aa154:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1aa0d0, 0x1aa11c, 0x1aa130, 0x1aa14c);

    // void FishPullHook(float): the hook pulled (fishPull).
    DC_ROUTINE(0x1aa170, "FishPullHook__Ff", leaf, none) { world().fishPull = call.ctx->fu[12]; }

    // void FishImageIconDraw(int, int, int, int): a fish's icon drawn.
    DC_ROUTINE(0x1f2420, "FishImageIconDraw__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f2464: goto L1f2464;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = 0xd0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = r[6].uw[0];
        r[2].ud[0] = 0x28;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x10) = r[4].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x14) = r[5].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x18) = r[6].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x22cf20, 0x1f2464)) // DrawMenu2DSprite
            return;
    L1f2464:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f2420, 0x1f2464);

    // void FishExchangeItemDraw(int, int, int): the fish points' exchange items drawn.
    DC_ROUTINE(0x1f2480, "FishExchangeItemDraw__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1f24c8: goto L1f24c8;
        case 0x1f24d0: goto L1f24d0;
        case 0x1f24e0: goto L1f24e0;
        case 0x1f2544: goto L1f2544;
        case 0x1f2598: goto L1f2598;
        case 0x1f260c: goto L1f260c;
        case 0x1f2638: goto L1f2638;
        case 0x1f2654: goto L1f2654;
        case 0x1f2680: goto L1f2680;
        case 0x1f26ac: goto L1f26ac;
        case 0x1f26d4: goto L1f26d4;
        case 0x1f2710: goto L1f2710;
        case 0x1f2738: goto L1f2738;
        case 0x1f2788: goto L1f2788;
        case 0x1f27bc: goto L1f27bc;
        case 0x1f26c0: goto L1f26c0;
        case 0x1f2894: goto L1f2894;
        case 0x1f28bc: goto L1f28bc;
        case 0x1f28e8: goto L1f28e8;
        case 0x1f2900: goto L1f2900;
        case 0x1f290c: goto L1f290c;
        case 0x1f291c: goto L1f291c;
        case 0x1f2938: goto L1f2938;
        case 0x1f2948: goto L1f2948;
        case 0x1f2968: goto L1f2968;
        case 0x1f2988: goto L1f2988;
        case 0x1f29a0: goto L1f29a0;
        case 0x1f29b0: goto L1f29b0;
        case 0x1f29c8: goto L1f29c8;
        case 0x1f29d8: goto L1f29d8;
        case 0x1f2a00: goto L1f2a00;
        case 0x1f2a20: goto L1f2a20;
        case 0x1f2a50: goto L1f2a50;
        case 0x1f2a60: goto L1f2a60;
        case 0x1f2a8c: goto L1f2a8c;
        case 0x1f2af0: goto L1f2af0;
        case 0x1f2b08: goto L1f2b08;
        case 0x1f2b34: goto L1f2b34;
        case 0x1f2b64: goto L1f2b64;
        case 0x1f2b98: goto L1f2b98;
        case 0x1f2ba8: goto L1f2ba8;
        case 0x1f2bd4: goto L1f2bd4;
        default: break;
        }
        call.open(0x170, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.textureBlock));
        if (call.callGuest(8, 0x22d0e0, 0x1f24c8)) // MenuTextureReload
            return;
    L1f24c8:
        if (call.callGuest(8, 0x1f13a0, 0x1f24d0)) // AlreadyGetMardanWeapon
            return;
    L1f24d0:
        r[23] = r[2];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1f24e0)) // CSaveData::GetDngStatus
            return;
    L1f24e0:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2].ud[0] = 1;
        }
        r[16].ud[0] = sx(r[2].uw[0] + 0x19);
        r[2].ud[0] = 1;
        if (r[23].ud[0] == r[2].ud[0])
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0;
        r[3].ud[0] = 0x160;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
        r[2].ud[0] = 0xd0;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f2544)) // DrawMenu2DSprite
            return;
    L1f2544:
        f[20] = bozo::ps2f::fromInt(r[16].uw[0]);
        r[22].ud[0] = sx(r[21].uw[0] + 0x144);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
        f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), bozo::fdiv(call.ctx, 0x42fc0000u, f[20]));
        r[2].ud[0] = sx(r[20].uw[0] + 0x28);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1f2598)) // fptosi
            return;
    L1f2598:
        r[17] = r[2];
        f[1] = bozo::fdiv(call.ctx, bozo::ps2f::fromInt(0x276u), f[20]);
        f[0] = 0x41000000;
        f[20] = bozo::fsub(call.ctx, f[1], f[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0xf0;
        r[18].ud[0] = sx(call.sp() + 0xa4);
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = 0xd0;
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[3].uw[0];
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[22].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[17].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f260c)) // DrawMenu2DSprite
            return;
    L1f260c:
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) + 0x4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[22].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[17].uw[0] + 0x4;
        r[2].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1f2638)) // fptosi
            return;
    L1f2638:
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f2654)) // DrawMenu2DSprite
            return;
    L1f2654:
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) + 0x4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[22].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] + 0x4);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1f2680)) // fptosi
            return;
    L1f2680:
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = 8;
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f26ac)) // DrawMenu2DSprite
            return;
    L1f26ac:
        r[21].ud[0] = sx(r[21].uw[0] + 0x16);
        r[17].ud[0] = sx(r[20].uw[0] + 0x14);
        r[18] = {};
        goto L1f2804;
        for (;;)
        {
        L1f26c0:
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
            r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            if (call.callGuest(8, 0x1f1250, 0x1f26d4)) // GetExchangeItemList
                return;
        L1f26d4:
            r[22] = r[2];
            r[2].ud[0] = 1;
            if (r[23].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 4;
                if (r[18].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x4);
                    if (r[2].ud[0] == r[16].ud[0])
                    {
                        r[4].ud[0] = 0x20;
                        if (call.callGuest(8, 0x1f1250, 0x1f2710)) // GetExchangeItemList
                            return;
                    L1f2710:
                        r[22] = r[2];
                    }
                }
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FishExchangeItem, item, call.ram, r[22].uw[0])));
            r[8].ud[0] = sx(r[20].uw[0] + 0xce);
            r[5] = r[21];
            r[6] = r[17];
            r[7] = r[20];
            r[9] = r[19];
            r[10] = {};
            if (call.callGuest(8, 0x22d5a0, 0x1f2738)) // DrawIconParts
                return;
        L1f2738:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0x1e0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0xec;
            r[4].ud[0] = 0x20;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
            r[3].ud[0] = 0x14;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[21].uw[0] + 0x104;
            r[2].ud[0] = sx(r[17].uw[0] + 0x8);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
            r[4].ud[0] = sx(w.fishRecordTexture);
            r[5].ud[0] = sx(call.sp() + 0x130);
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x1f2788)) // DrawMenu2DSprite
                return;
        L1f2788:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x292a90;
            r[8].ud[0] = sx(call.sp() + 0xb0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[8].uw[0], &r[2]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FishExchangeItem, points, call.ram, r[22].uw[0])));
            r[5].ud[0] = sx(r[21].uw[0] + 0x106);
            r[6].ud[0] = sx(r[17].uw[0] + 0x6);
            r[7].ud[0] = sx(w.fishRecordTexture);
            r[9].ud[0] = 1;
            r[10] = r[19];
            if (call.callGuest(8, 0x217dc0, 0x1f27bc)) // DrawMenuNumber
                return;
        L1f27bc:
            if (sd(r[18].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[6].ud[0] = sx(r[18].uw[0] << 3);
                    r[2].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(0x1da6a20u + r[6].uw[0]);
                    DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[21].uw[0] + 0x24;
                    r[3].ud[0] = sx(r[17].uw[0] + 0x4);
                    r[2].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(0x1da6a24u + r[6].uw[0]);
                    DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x22);
        L1f2804:
            r[2].ud[0] = sd(r[18].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f26c0))
                return;
        }
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
        r[6].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[16].ud[0] = sx((r[20].uw[0] + 0x14) + (((r[6].uw[0] << 4) + r[6].uw[0]) << 1));
        r[17].ud[0] = sx(r[21].uw[0] - 0x1c);
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half16));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[17].ud[0] = 0xf2;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half12));
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[16].ud[0] = sx(r[2].uw[0] + 0x102);
        }
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishMenu.word0C);
        f[1] = bozo::ps2f::fromInt(r[16].uw[0] - r[2].uw[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f2894)) // fptosi
            return;
    L1f2894:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(world().fishMenu.word0C);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.word0C = r[3].uw[0] + r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishMenu.word0C);
        r[4].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        if (call.callGuest(8, 0x1001c8, 0x1f28bc)) // abs
            return;
    L1f28bc:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            world().fishMenu.word0C = r[16].uw[0];
        }
        r[1].ud[0] = 0x1d90000;
        r[16].ud[0] = sx(world().fishMenu.word0C);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x1f28e8)) // MenuTextureReload
            return;
    L1f28e8:
        r[4].ud[0] = sx(call.sp() + 0x158);
        r[5].ud[0] = sx(call.sp() + 0x15c);
        r[6].ud[0] = sx(call.sp() + 0x164);
        r[7].ud[0] = sx(call.sp() + 0x160);
        if (call.callGuest(8, 0x22e310, 0x1f2900)) // GetMainMenuRightHelpWinLangOffset
            return;
    L1f2900:
        f[12] = DC_MEMBER(FishExchangeItemDrawFrame, helpX, call.ram, call.sp() + 0x158);
        if (call.callGuest(8, 0x1110b0, 0x1f290c)) // fptosi
            return;
    L1f290c:
        r[18] = r[2];
        f[12] = DC_MEMBER(FishExchangeItemDrawFrame, helpY, call.ram, call.sp() + 0x15c);
        if (call.callGuest(8, 0x1110b0, 0x1f291c)) // fptosi
            return;
    L1f291c:
        r[4] = r[18];
        r[5] = r[2];
        f[12] = DC_MEMBER(FishExchangeItemDrawFrame, helpW, call.ram, call.sp() + 0x164);
        f[13] = DC_MEMBER(FishExchangeItemDrawFrame, helpH, call.ram, call.sp() + 0x160);
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x217a60, 0x1f2938)) // MenuHelpWinDraw
            return;
    L1f2938:
        r[4].ud[0] = sx(call.sp() + 0x168);
        r[5].ud[0] = sx(call.sp() + 0x16c);
        if (call.callGuest(8, 0x22e3c0, 0x1f2948)) // GetMainMenuRightHelpMsgLangOffset
            return;
    L1f2948:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).alpha = r[19].uw[0];
        f[1] = DC_MEMBER(FishExchangeItemDrawFrame, helpX, call.ram, call.sp() + 0x158);
        f[0] = bozo::ps2f::fromInt(DC_MEMBER(FishExchangeItemDrawFrame, msgX, call.ram, call.sp() + 0x168));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f2968)) // fptosi
            return;
    L1f2968:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).x = r[2].uw[0];
        f[1] = DC_MEMBER(FishExchangeItemDrawFrame, helpY, call.ram, call.sp() + 0x15c);
        f[0] = bozo::ps2f::fromInt(DC_MEMBER(FishExchangeItemDrawFrame, msgY, call.ram, call.sp() + 0x16c));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f2988)) // fptosi
            return;
    L1f2988:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).y = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        if (call.callGuest(8, 0x14dd90, 0x1f29a0)) // ClsMes::Step
            return;
    L1f29a0:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        if (call.callGuest(8, 0x153310, 0x1f29b0)) // ClsMes::DrawMesWin
            return;
    L1f29b0:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).alpha = r[19].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14dd90, 0x1f29c8)) // ClsMes::Step
            return;
    L1f29c8:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x153310, 0x1f29d8)) // ClsMes::DrawMesWin
            return;
    L1f29d8:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(world().fishMenu.word08);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes3(call.ram).number);
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).number = r[4].uw[0];
            if (call.callGuest(8, 0x22df00, 0x1f2a00)) // GetNumberKeta
                return;
        L1f2a00:
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).mesId = r[3].uw[0];
            r[5].ud[0] = sx(r[2].uw[0] + 0xcd);
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x150550, 0x1f2a20)) // ClsMes::MakeMesWin
                return;
        }
    L1f2a20:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).alpha = r[19].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).x = 0x46;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).y = 0x140;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x14dd90, 0x1f2a50)) // ClsMes::Step
            return;
    L1f2a50:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x153310, 0x1f2a60)) // ClsMes::DrawMesWin
            return;
    L1f2a60:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half16));
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 5;
            if (r[4].ud[0] != r[3].ud[0])
                goto L1f2ba8;
        }
        r[4].ud[0] = 0x40;
        if (call.callGuest(8, 0x22d280, 0x1f2a8c)) // AllFadeForMenu
            return;
    L1f2a8c:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half16));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x110;
            r[18].ud[0] = sx(call.sp() + 0xc4);
            DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = 0x102;
            r[3].ud[0] = 0x60;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0x1f;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x1a0;
            r[19].ud[0] = sx(call.sp() + 0xd4);
            DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.textureBlock));
            if (call.callGuest(8, 0x22d0e0, 0x1f2af0)) // MenuTextureReload
                return;
        L1f2af0:
            r[4].ud[0] = sx(w.fishRecordTexture);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x1f2b08)) // DrawMenu2DSprite
                return;
        L1f2b08:
            DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) + 0x20;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(w.fishRecordTexture);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x1f2b34)) // DrawMenu2DSprite
                return;
        L1f2b34:
            r[2].ud[0] = 5;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).anchorMode = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 5;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).anchorMode = r[2].uw[0];
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x1f2b64)) // MenuTextureReload
            return;
    L1f2b64:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fitToText = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).x = 0xdc;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).y = 0x8c;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x14dd90, 0x1f2b98)) // ClsMes::Step
            return;
    L1f2b98:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x153310, 0x1f2ba8)) // ClsMes::DrawMesWin
            return;
    L1f2ba8:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half16));
        r[3].ud[0] = 5;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[4] = r[17];
            r[5] = r[16];
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x216f40, 0x1f2bd4)) // DrawMenuObjectVibe
                return;
        }
    L1f2bd4:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x170, saves);
    }
    DC_RESUMES(0x1f2480, 0x1f24c8, 0x1f24d0, 0x1f24e0, 0x1f2544, 0x1f2598, 0x1f260c, 0x1f2638, 0x1f2654, 0x1f2680,
               0x1f26ac, 0x1f26d4, 0x1f2710, 0x1f2738, 0x1f2788, 0x1f27bc, 0x1f26c0, 0x1f2894, 0x1f28bc, 0x1f28e8,
               0x1f2900, 0x1f290c, 0x1f291c, 0x1f2938, 0x1f2948, 0x1f2968, 0x1f2988, 0x1f29a0, 0x1f29b0, 0x1f29c8,
               0x1f29d8, 0x1f2a00, 0x1f2a20, 0x1f2a50, 0x1f2a60, 0x1f2a8c, 0x1f2af0, 0x1f2b08, 0x1f2b34, 0x1f2b64,
               0x1f2b98, 0x1f2ba8, 0x1f2bd4);

    // void FishRecordTextureEnter(): the fish record board's textures sent.
    DC_ROUTINE(0x1f3000, "FishRecordTextureEnter__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3014: goto L1f3014;
        case 0x1f3028: goto L1f3028;
        case 0x1f303c: goto L1f303c;
        case 0x1f3088: goto L1f3088;
        case 0x1f30a4: goto L1f30a4;
        case 0x1f30b4: goto L1f30b4;
        case 0x1f30cc: goto L1f30cc;
        case 0x1f30e8: goto L1f30e8;
        case 0x1f3104: goto L1f3104;
        case 0x1f3114: goto L1f3114;
        case 0x1f3148: goto L1f3148;
        case 0x1f315c: goto L1f315c;
        case 0x1f3134: goto L1f3134;
        case 0x1f31b0: goto L1f31b0;
        default: break;
        }
        call.open(0x50, saves);
        if (call.callGuest(8, 0x13ee30, 0x1f3014)) // ReadBGSync
            return;
    L1f3014:
        if (r[2].ud[0] == 0)
        {
            r[4] = {};
            if (call.callGuest(8, 0x13ec60, 0x1f3028)) // GetReadBGFile
                return;
        L1f3028:
            r[16] = r[2];
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = 0x292ac0;
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[3].ud[0] = 2;
            for (;;)
            {
            L1f303c:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1f303c))
                    return;
            }
            f[2] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0]) = f[2];
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishRecord.textureBlock);
            DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x24) = r[2].uw[0];
            DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x30) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29d478;
            r[6] = {};
            if (call.callGuest(8, 0x13f720, 0x1f3088)) // GetPackFile
                return;
        L1f3088:
            DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x2c) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[1].ud[0] = 0x1d90000;
            r[5].ud[0] = sx(world().fishRecord.textureBlock);
            if (call.callGuest(8, 0x133700, 0x1f30a4)) // CTextureManager::DeleteTextureBlock
                return;
        L1f30a4:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133a60, 0x1f30b4)) // CTextureManager::CleanUpTextureList
                return;
        L1f30b4:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x1340c0, 0x1f30cc)) // CTextureManager::LoadTextureBlockEX
                return;
        L1f30cc:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29d488;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1f30e8)) // CTextureManager::GetTexture
                return;
        L1f30e8:
            w.fishRecordTexture = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29d440;
            r[6] = {};
            if (call.callGuest(8, 0x13f720, 0x1f3104)) // GetPackFile
                return;
        L1f3104:
            r[4] = {};
            r[5] = r[2];
            if (call.callGuest(8, 0x22c140, 0x1f3114)) // InitMenuMesSet
                return;
        L1f3114:
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).mesId = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).mesId = r[2].uw[0];
            r[16] = {};
            goto L1f3190;
            for (;;)
            {
            L1f3134:
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.row);
                r[4].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                if (call.callGuest(8, 0x1f2e50, 0x1f3148)) // GetFishingRankData
                    return;
            L1f3148:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(SaveFishRank, fish, call.ram, r[2].uw[0]));
                    if (call.callGuest(8, 0x1f2e10, 0x1f315c)) // GetFishMsgNo
                        return;
                L1f315c:
                    r[4].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(0x1da69b0u + r[4].uw[0]);
                    DC_ELEMENT(ClsMes, textVars, call.ram, r[3].uw[0]) = r[2].uw[0];
                }
                else
                {
                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                    r[2].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(0x1da69b0u + r[3].uw[0]);
                    DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = 0;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1f3190:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f3134))
                    return;
            }
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 0xc8;
            if (call.callGuest(8, 0x150550, 0x1f31b0)) // ClsMes::MakeMesWin
                return;
        L1f31b0:
            r[1].ud[0] = 0x1d90000;
            world().fishRecord.alpha = 0x7eu;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1d90000;
            world().fishRecord.texturesEntered = r[3].uw[0];
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1f3000, 0x1f3014, 0x1f3028, 0x1f303c, 0x1f3088, 0x1f30a4, 0x1f30b4, 0x1f30cc, 0x1f30e8, 0x1f3104,
               0x1f3114, 0x1f3148, 0x1f315c, 0x1f3134, 0x1f31b0);

    // void FishRecordViewBoard(int, int, int): the fish record board drawn.
    DC_ROUTINE(0x1f35f0, "FishRecordViewBoard__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3638: goto L1f3638;
        case 0x1f3678: goto L1f3678;
        case 0x1f371c: goto L1f371c;
        case 0x1f36d4: goto L1f36d4;
        case 0x1f3780: goto L1f3780;
        case 0x1f37d0: goto L1f37d0;
        case 0x1f3800: goto L1f3800;
        case 0x1f381c: goto L1f381c;
        case 0x1f3854: goto L1f3854;
        case 0x1f3880: goto L1f3880;
        case 0x1f38ac: goto L1f38ac;
        case 0x1f396c: goto L1f396c;
        case 0x1f397c: goto L1f397c;
        case 0x1f39b8: goto L1f39b8;
        case 0x1f39d0: goto L1f39d0;
        case 0x1f39fc: goto L1f39fc;
        case 0x1f3a60: goto L1f3a60;
        case 0x1f3894: goto L1f3894;
        case 0x1f3abc: goto L1f3abc;
        case 0x1f3b10: goto L1f3b10;
        case 0x1f3b70: goto L1f3b70;
        case 0x1f3b98: goto L1f3b98;
        case 0x1f3bc4: goto L1f3bc4;
        case 0x1f3bdc: goto L1f3bdc;
        case 0x1f3bec: goto L1f3bec;
        case 0x1f3c04: goto L1f3c04;
        default: break;
        }
        call.open(0x1a0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.textureBlock));
        if (call.callGuest(8, 0x22d0e0, 0x1f3638)) // MenuTextureReload
            return;
    L1f3638:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0;
        r[3].ud[0] = 0x160;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
        r[2].ud[0] = 0xd0;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f3678)) // DrawMenu2DSprite
            return;
    L1f3678:
        r[30].ud[0] = sx(r[20].uw[0] - 0xe);
        r[16].ud[0] = sx(r[21].uw[0] + 0x10);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0x160;
        r[18].ud[0] = sx(call.sp() + 0xa4);
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = 0x1a;
        r[23].ud[0] = sx(call.sp() + 0xa8);
        DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]) = 0x44;
        r[22].ud[0] = sx(call.sp() + 0xac);
        DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]) = 0x1c;
        r[2].ud[0] = 0x290000;
        r[6].ud[0] = 0x292ae8;
        r[3].ud[0] = sx(call.sp() + 0x190);
        r[2].ud[0] = dword(call, r[6].uw[0]);
        f[0] = fishRecordXSteps(call.ram).xStep2;
        dword(call, r[3].uw[0]) = r[2].ud[0];
        DC_MEMBER(FishRecordViewBoardFrame, xSteps[2], call.ram, r[3].uw[0] + 0x8) = f[0];
        r[17] = {};
        goto L1f3740;
        for (;;)
        {
        L1f36d4:
            r[2].ud[0] = 2;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x74;
                DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]) = r[2].uw[0];
            }
            r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]) - 0x1);
            r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[3].uw[0];
            r[4].ud[0] = sx(w.fishRecordTexture);
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x1f371c)) // DrawMenu2DSprite
                return;
        L1f371c:
            r[16].ud[0] = sx(r[16].uw[0] + DC_ELEMENT(FishRecordViewBoardFrame, xSteps, call.ram, ((r[17].uw[0] << 2) + call.sp()) + 0x190));
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[3].ud[0] = sx(DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
            DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = r[2].uw[0];
        L1f3740:
            r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f36d4))
                return;
        }
        r[16].ud[0] = sx(r[21].uw[0] + 0x144);
        r[2].ud[0] = sx(r[20].uw[0] + 0x2a);
        f[2] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        f[0] = world().fishRecord.row;
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7ce8), f[1]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f3780)) // fptosi
            return;
    L1f3780:
        r[17] = r[2];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0x110;
        r[18].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = 0xd0;
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[16].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[17].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f37d0)) // DrawMenu2DSprite
            return;
    L1f37d0:
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) + 0x4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[16].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[17].uw[0] + 0x4;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = 8;
        r[2].ud[0] = 0x41bc0000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x1110b0, 0x1f3800)) // fptosi
            return;
    L1f3800:
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f381c)) // DrawMenu2DSprite
            return;
    L1f381c:
        DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[18].uw[0]) + 0x4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[16].uw[0];
        f[1] = bozo::ps2f::fromInt(r[17].uw[0] + 0x4);
        r[2].ud[0] = 0x41bc0000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f3854)) // fptosi
            return;
    L1f3854:
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 8;
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
        r[4].ud[0] = sx(w.fishRecordTexture);
        r[5].ud[0] = sx(call.sp() + 0x130);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x1f3880)) // DrawMenu2DSprite
            return;
    L1f3880:
        r[16].ud[0] = sx(r[21].uw[0] + 0x12);
        r[17].ud[0] = sx(r[20].uw[0] + 0x6);
        r[18] = {};
        goto L1f3aa8;
        for (;;)
        {
        L1f3894:
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishRecord.row);
            r[22].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[4] = r[22];
            if (call.callGuest(8, 0x1f2e50, 0x1f38ac)) // GetFishingRankData
                return;
        L1f38ac:
            r[30] = r[2];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x292b00;
            r[3].ud[0] = sx(call.sp() + 0xc0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(world().fishRecord.column);
            if (r[22].ud[0] == r[4].ud[0])
            {
                r[3].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0xc4));
                r[2].ud[0] = sx(r[3].uw[0] + DC_MEMBER(ScreenRect, height, call.ram, call.sp() + 0xcc));
                DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x160;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
            r[5].ud[0] = sx(call.sp() + 0xd8);
            DC_MEMBER(IntRect, w, call.ram, r[5].uw[0]) = 0x20;
            r[2].ud[0] = 0x1b;
            r[3].ud[0] = sx(call.sp() + 0xdc);
            DC_MEMBER(IntRect, h, call.ram, r[3].uw[0]) = r[2].uw[0];
            r[23].ud[0] = sx(r[16].uw[0] + 0x10);
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) + 0x20);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                if (r[22].ud[0] == r[4].ud[0])
                {
                    r[2].ud[0] = sx(DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) + 0x20);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[3].uw[0]) - 0x1);
            r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[5].uw[0]));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[23].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] + 0x14);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[4].uw[0];
            r[4].ud[0] = sx(w.fishRecordTexture);
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x1f396c)) // DrawMenu2DSprite
                return;
        L1f396c:
            r[23].ud[0] = sx(r[23].uw[0] + 0x14);
            r[4].ud[0] = sx(r[22].uw[0] + 0x1);
            if (call.callGuest(8, 0x22df00, 0x1f397c)) // GetNumberKeta
                return;
        L1f397c:
            r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(ScreenRect, width, call.ram, call.sp() + 0xc8)) >> 1));
                r[23].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            }
            r[4].ud[0] = sx(r[22].uw[0] + 0x1);
            r[6].ud[0] = sx(r[17].uw[0] + 0x18);
            r[5] = r[23];
            r[7].ud[0] = sx(w.fishRecordTexture);
            r[8].ud[0] = sx(call.sp() + 0xc0);
            r[9].ud[0] = 1;
            r[10] = r[19];
            if (call.callGuest(8, 0x217dc0, 0x1f39b8)) // DrawMenuNumber
                return;
        L1f39b8:
            r[2] = {};
            if (r[30].ud[0] != 0)
            {
                f[12] = DC_FIELD(SaveFishRank, size, call.ram, r[30].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1f39d0)) // fptosi
                    return;
            }
        L1f39d0:
            if (sd(r[2].ud[0]) > 0)
            {
                r[5].ud[0] = sx(r[16].uw[0] + 0xfe);
                r[6].ud[0] = sx(r[17].uw[0] + 0x18);
                r[4] = r[2];
                r[7].ud[0] = sx(w.fishRecordTexture);
                r[8].ud[0] = sx(call.sp() + 0xc0);
                r[9].ud[0] = 1;
                r[10] = r[19];
                if (call.callGuest(8, 0x217dc0, 0x1f39fc)) // DrawMenuNumber
                    return;
            L1f39fc:
                r[6].ud[0] = sx(DC_MEMBER(ScreenRect, height, call.ram, call.sp() + 0xcc));
                r[3].ud[0] = sx(DC_MEMBER(ScreenRect, width, call.ram, call.sp() + 0xc8));
                r[5].ud[0] = sx(r[3].uw[0] << 1);
                r[4].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0xc4));
                r[3].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 1);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0xc0) + r[3].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[4].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[5].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[6].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[16].uw[0] + 0xfe;
                r[2].ud[0] = sx(r[17].uw[0] + 0x16);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[5].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[6].uw[0];
                r[4].ud[0] = sx(w.fishRecordTexture);
                r[5].ud[0] = sx(call.sp() + 0x150);
                r[6].ud[0] = sx(call.sp() + 0x160);
                r[7] = r[19];
                if (call.callGuest(8, 0x22cf20, 0x1f3a60)) // DrawMenu2DSprite
                    return;
            L1f3a60:
                if (sd(r[18].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[18].uw[0] << 3);
                        r[2].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(0x1da6a20u + r[4].uw[0]);
                        DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[16].uw[0] + 0x3e;
                        r[3].ud[0] = sx(r[17].uw[0] + 0x14);
                        r[2].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(0x1da6a24u + r[4].uw[0]);
                        DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                    }
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x22);
        L1f3aa8:
            r[2].ud[0] = sd(r[18].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f3894))
                return;
        }
        if (call.callGuest(8, 0x1f1270, 0x1f3abc)) // GetMardanGareyanFlag
            return;
    L1f3abc:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[21].uw[0] + 0x134);
            r[17].ud[0] = sx(r[20].uw[0] + 0xb6);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0x1d8;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0xb4;
            r[2].ud[0] = 0x28;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            r[4].ud[0] = sx(w.fishRecordTexture);
            r[5].ud[0] = sx(call.sp() + 0x170);
            r[6].ud[0] = sx(call.sp() + 0x180);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x1f3b10)) // DrawMenu2DSprite
                return;
        }
    L1f3b10:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(world().fishRecord.column);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishRecord.row);
        r[6].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[3].ud[0] = sx(r[20].uw[0] + 0x14);
        r[17].ud[0] = sx(r[3].uw[0] + (((r[6].uw[0] << 4) + r[6].uw[0]) << 1));
        r[16].ud[0] = sx((r[21].uw[0] + 0x16) - 0x1c);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishRecord.alpha);
        f[1] = bozo::ps2f::fromInt(r[17].uw[0] - r[2].uw[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f3b70)) // fptosi
            return;
    L1f3b70:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(world().fishRecord.alpha);
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.alpha = r[3].uw[0] + r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishRecord.alpha);
        r[4].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        if (call.callGuest(8, 0x1001c8, 0x1f3b98)) // abs
            return;
    L1f3b98:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            world().fishRecord.alpha = r[17].uw[0];
        }
        r[1].ud[0] = 0x1d90000;
        r[17].ud[0] = sx(world().fishRecord.alpha);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x1f3bc4)) // MenuTextureReload
            return;
    L1f3bc4:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).alpha = r[19].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14dd90, 0x1f3bdc)) // ClsMes::Step
            return;
    L1f3bdc:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x153310, 0x1f3bec)) // ClsMes::DrawMesWin
            return;
    L1f3bec:
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x216f40, 0x1f3c04)) // DrawMenuObjectVibe
            return;
    L1f3c04:
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x1f35f0, 0x1f3638, 0x1f3678, 0x1f371c, 0x1f36d4, 0x1f3780, 0x1f37d0, 0x1f3800, 0x1f381c, 0x1f3854,
               0x1f3880, 0x1f38ac, 0x1f396c, 0x1f397c, 0x1f39b8, 0x1f39d0, 0x1f39fc, 0x1f3a60, 0x1f3894, 0x1f3abc,
               0x1f3b10, 0x1f3b70, 0x1f3b98, 0x1f3bc4, 0x1f3bdc, 0x1f3bec, 0x1f3c04);

    // void LoadFish(CFish *, int, int, CDataAlloc2<1> *, int): a fish loaded (its model and motions).
    DC_ROUTINE(0x2411e0, "LoadFish__FP5CFishiiP14CDataAlloc2<1>i", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x241244: goto L241244;
        case 0x241250: goto L241250;
        case 0x241284: goto L241284;
        case 0x2412ac: goto L2412ac;
        case 0x2412b8: goto L2412b8;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        if (sd(r[19].ud[0]) < 0)
            goto L241224;
        r[3].ud[0] = sd(r[19].ud[0]) < 18 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L241224:
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29fc98;
            r[5].ud[0] = sx(w.readBuffer);
            r[6] = {};
            if (call.callGuest(8, 0x13f360, 0x241244)) // LoadFile
                return;
        L241244:
            r[4] = r[20];
            if (call.callGuest(8, 0x241140, 0x241250)) // C::Initialize
                return;
        L241250:
            r[4].ud[0] = sx(r[20].uw[0] + 0xa0);
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x29fca8;
            r[7] = r[17];
            r[8] = r[18];
            r[9] = r[17];
            r[10] = r[16];
            r[11] = {};
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData3, call.ram, DC_FIELD(CFish, firstModelVtable, call.ram, r[20].uw[0]) + 0xc0));
            if (call.callGuest(8, r[25].uw[0], 0x241284))
                return;
        L241284:
            r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 3);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x296050;
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[20].uw[0] + 0x4);
            r[6].ud[0] = 0x48;
            if (call.callGuest(8, 0x1033b0, 0x2412ac)) // memcpy
                return;
        L2412ac:
            r[4] = r[20];
            if (call.callGuest(8, 0x240d60, 0x2412b8)) // C::SetScale
                return;
        L2412b8:
            DC_FIELD(CFish, kind, call.ram, r[20].uw[0]) = r[19].uw[0];
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x2411e0, 0x241244, 0x241250, 0x241284, 0x2412ac, 0x2412b8);

    // ExitFishRecord(): it calls CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpTextureList,
    // CGamePad::AutoRepeatOff, CGamePad::MenuModeOff.
    DC_ROUTINE(0x1f2fa0, "ExitFishRecord__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f2fc0: goto L1f2fc0;
        case 0x1f2fd0: goto L1f2fd0;
        case 0x1f2fe0: goto L1f2fe0;
        case 0x1f2ff0: goto L1f2ff0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(world().fishRecord.textureBlock);
        if (call.callGuest(8, 0x133700, 0x1f2fc0)) // CTextureManager::DeleteTextureBlock
            return;
    L1f2fc0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x1f2fd0)) // CTextureManager::CleanUpTextureList
            return;
    L1f2fd0:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x1f2fe0)) // CGamePad::AutoRepeatOff
            return;
    L1f2fe0:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x1f2ff0)) // CGamePad::MenuModeOff
            return;
    L1f2ff0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f2fa0, 0x1f2fc0, 0x1f2fd0, 0x1f2fe0, 0x1f2ff0);

    // FishRecordViewKey(): it calls ReadBG, FishRecordTextureEnter, ExitFishRecord, CGamePad::Down, ComMenuSePlay,
    // GetFishingRankData, GetFishMsgNo, ClsMes::MakeMesWin.
    DC_ROUTINE(0x1f31e0, "FishRecordViewKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f31f8: goto L1f31f8;
        case 0x1f3258: goto L1f3258;
        case 0x1f32bc: goto L1f32bc;
        case 0x1f32e4: goto L1f32e4;
        case 0x1f3368: goto L1f3368;
        case 0x1f33dc: goto L1f33dc;
        case 0x1f346c: goto L1f346c;
        case 0x1f3508: goto L1f3508;
        case 0x1f3540: goto L1f3540;
        case 0x1f3560: goto L1f3560;
        case 0x1f3574: goto L1f3574;
        case 0x1f354c: goto L1f354c;
        case 0x1f35d4: goto L1f35d4;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x13ece0, 0x1f31f8)) // ReadBG
            return;
    L1f31f8:
        r[16] = {};
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(world().fishRecord.state);
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[4].ud[0] != r[2].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    goto L1f35d4;
                }
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.frames);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.frames = r[2].uw[0] + 0x1;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.texturesEntered);
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1f3000, 0x1f3258)) // FishRecordTextureEnter
                        return;
                L1f3258:
                    goto L1f35d4;
                }
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.frames);
                r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L1f35d4;
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.state = r[3].uw[0];
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.frames = 0;
                goto L1f35d4;
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishRecord.frames);
            r[1].ud[0] = 0x1d90000;
            world().fishRecord.frames = r[2].uw[0] + 0x1;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishRecord.frames);
            r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1f35d4;
            if (call.callGuest(8, 0x1f2fa0, 0x1f32bc)) // ExitFishRecord
                return;
        L1f32bc:
            r[16].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[17].ud[0] = sx(world().fishRecord.column);
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x200a;
            if (call.callGuest(8, 0x12b870, 0x1f32e4)) // CGamePad::Down
                return;
        L1f32e4:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.row);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.row = r[2].uw[0] + 0x5;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.column = r[2].uw[0] + 0x5;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.row);
                r[1].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0xf;
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.row = r[2].uw[0];
                }
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sd(sx(world().fishRecord.column)) < 19 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x13;
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.column = r[2].uw[0];
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x8005;
            if (call.callGuest(8, 0x12b870, 0x1f3368)) // CGamePad::Down
                return;
        L1f3368:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.row);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.row = r[2].uw[0] - 0x5;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.column = r[2].uw[0] - 0x5;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(world().fishRecord.row);
                    if (sd(r[2].ud[0]) >= 0)
                        goto L1f33c8;
                }
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.column = 0;
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.row = 0;
            }
        L1f33c8:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x1000;
            if (call.callGuest(8, 0x12b870, 0x1f33dc)) // CGamePad::Down
                return;
        L1f33dc:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.column = r[2].uw[0] - 0x1;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                if (sd(r[2].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.column = 0;
                }
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(world().fishRecord.column);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.row);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.row = r[2].uw[0];
                }
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.row);
                if (sd(r[2].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.row = 0;
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.column = 0;
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x1f346c)) // CGamePad::Down
                return;
        L1f346c:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.column = r[2].uw[0] + 0x1;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sd(sx(world().fishRecord.column)) < 19 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x13;
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.column = r[2].uw[0];
                }
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(world().fishRecord.row);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishRecord.column);
                r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishRecord.row = r[3].uw[0] + 0x1;
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(world().fishRecord.row);
                    r[1].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x10;
                        r[1].ud[0] = 0x1d90000;
                        world().fishRecord.row = r[2].uw[0];
                    }
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x1f3508)) // CGamePad::Down
                return;
        L1f3508:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.state = r[2].uw[0];
                r[1].ud[0] = 0x1d90000;
                world().fishRecord.frames = 0;
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishRecord.column);
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[4] = {};
                if (call.callGuest(8, 0x22cef0, 0x1f3540)) // ComMenuSePlay
                    return;
            L1f3540:
                r[17] = {};
                goto L1f35a8;
                for (;;)
                {
                L1f354c:
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(world().fishRecord.row);
                    r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    if (call.callGuest(8, 0x1f2e50, 0x1f3560)) // GetFishingRankData
                        return;
                L1f3560:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(SaveFishRank, fish, call.ram, r[2].uw[0]));
                        if (call.callGuest(8, 0x1f2e10, 0x1f3574)) // GetFishMsgNo
                            return;
                    L1f3574:
                        r[4].ud[0] = sx(r[17].uw[0] << 2);
                        r[3].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(0x1da69b0u + r[4].uw[0]);
                        DC_ELEMENT(ClsMes, textVars, call.ram, r[3].uw[0]) = r[2].uw[0];
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[17].uw[0] << 2);
                        r[2].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(0x1da69b0u + r[3].uw[0]);
                        DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = 0;
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L1f35a8:
                    r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1f354c))
                        return;
                }
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).mesId = 0xffffffff;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                r[5].ud[0] = 0xc8;
                if (call.callGuest(8, 0x150550, 0x1f35d4)) // ClsMes::MakeMesWin
                    return;
            }
        }
    L1f35d4:
        r[2] = r[16];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f31e0, 0x1f31f8, 0x1f3258, 0x1f32bc, 0x1f32e4, 0x1f3368, 0x1f33dc, 0x1f346c, 0x1f3508, 0x1f3540,
               0x1f3560, 0x1f3574, 0x1f354c, 0x1f35d4);

    // CEditGround::MuskaRequest(CMapParts (**)[64]): it calls CEditGround::CheckPartsRect,
    // CEditGround::GetRectDirParts, CheckRot, CEditPartsInfo::GetCompEvent, CEditGround::GetRectParts,
    // CMapParts::GetRotY.
    DC_ROUTINE(0x1a7920, "MuskaRequest__11CEditGroundFPA64_P9CMapParts", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a79a0: goto L1a79a0;
        case 0x1a79d4: goto L1a79d4;
        case 0x1a79ec: goto L1a79ec;
        case 0x1a7a08: goto L1a7a08;
        case 0x1a7a28: goto L1a7a28;
        case 0x1a7a88: goto L1a7a88;
        case 0x1a7aa0: goto L1a7aa0;
        case 0x1a7abc: goto L1a7abc;
        case 0x1a7b1c: goto L1a7b1c;
        case 0x1a7b34: goto L1a7b34;
        case 0x1a7b50: goto L1a7b50;
        case 0x1a7bac: goto L1a7bac;
        case 0x1a7bc4: goto L1a7bc4;
        case 0x1a7bf8: goto L1a7bf8;
        case 0x1a7c10: goto L1a7c10;
        case 0x1a7c2c: goto L1a7c2c;
        case 0x1a7c8c: goto L1a7c8c;
        case 0x1a7ca4: goto L1a7ca4;
        case 0x1a7cc0: goto L1a7cc0;
        case 0x1a7d20: goto L1a7d20;
        case 0x1a7d38: goto L1a7d38;
        case 0x1a7d54: goto L1a7d54;
        case 0x1a7db4: goto L1a7db4;
        case 0x1a7dcc: goto L1a7dcc;
        case 0x1a7de8: goto L1a7de8;
        case 0x1a7dfc: goto L1a7dfc;
        case 0x1a7e5c: goto L1a7e5c;
        case 0x1a7e74: goto L1a7e74;
        case 0x1a7e90: goto L1a7e90;
        case 0x1a7eec: goto L1a7eec;
        case 0x1a7f00: goto L1a7f00;
        default: break;
        }
        call.open(0xe0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = 9;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        word(call, DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030)) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 1;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = 6;
                    r[2].ud[0] = 3;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                    r[5] = {};
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x1a61e0, 0x1a79a0)) // CEditGround::CheckPartsRect
                        return;
                L1a79a0:
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3c) = 0;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x38) = 0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x34) = 0;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x30) = 0;
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x30);
                        r[6].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[16].uw[0]));
                        r[7].ud[0] = 2;
                        r[8].ud[0] = 0xe;
                        if (call.callGuest(8, 0x1a6750, 0x1a79d4)) // CEditGround::GetRectDirParts
                            return;
                    L1a79d4:
                        r[4] = r[17];
                        r[5].ud[0] = 8;
                        r[6] = {};
                        r[7].ud[0] = sx(call.sp() + 0x30);
                        if (call.callGuest(8, 0x1a61e0, 0x1a79ec)) // CEditGround::CheckPartsRect
                            return;
                    L1a79ec:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[16].uw[0]));
                            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                            r[6].ud[0] = 1;
                            if (call.callGuest(8, 0x1a7890, 0x1a7a08)) // CheckRot
                                return;
                        L1a7a08:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                                r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                                r[5] = {};
                                if (call.callGuest(8, 0x19a100, 0x1a7a28)) // CEditPartsInfo::GetCompEvent
                                    return;
                            L1a7a28:
                                if (r[2].ud[0] != 0)
                                {
                                    r[4].ud[0] = 1;
                                    r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                                    DC_FIELD(EditPartsInfo, requests[0], call.ram, r[3].uw[0]) = r[4].uw[0];
                                }
                            }
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = 0xe;
                    if (call.callGuest(8, 0x1a6750, 0x1a7a88)) // CEditGround::GetRectDirParts
                        return;
                L1a7a88:
                    r[4] = r[17];
                    r[5].ud[0] = 0xa;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x40);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7aa0)) // CEditGround::CheckPartsRect
                        return;
                L1a7aa0:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x100));
                        r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                        r[6].ud[0] = 1;
                        if (call.callGuest(8, 0x1a7890, 0x1a7abc)) // CheckRot
                            return;
                    L1a7abc:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 1;
                            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                            r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                            DC_FIELD(EditPartsInfo, requests[1], call.ram, r[3].uw[0]) = r[4].uw[0];
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = 0xe;
                    if (call.callGuest(8, 0x1a6750, 0x1a7b1c)) // CEditGround::GetRectDirParts
                        return;
                L1a7b1c:
                    r[4] = r[17];
                    r[5].ud[0] = 9;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7b34)) // CEditGround::CheckPartsRect
                        return;
                L1a7b34:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x200));
                        r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                        r[6] = {};
                        if (call.callGuest(8, 0x1a7890, 0x1a7b50)) // CheckRot
                            return;
                    L1a7b50:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 1;
                            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                            r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                            DC_FIELD(EditPartsInfo, requests[2], call.ram, r[3].uw[0]) = r[4].uw[0];
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xb00));
                    r[7].ud[0] = 2;
                    if (call.callGuest(8, 0x1a62c0, 0x1a7bac)) // CEditGround::GetRectParts
                        return;
                L1a7bac:
                    r[4] = r[17];
                    r[5].ud[0] = 3;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7bc4)) // CEditGround::CheckPartsRect
                        return;
                L1a7bc4:
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = 0;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0;
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                        r[7].ud[0] = 2;
                        r[8].ud[0] = 0xe;
                        if (call.callGuest(8, 0x1a6750, 0x1a7bf8)) // CEditGround::GetRectDirParts
                            return;
                    L1a7bf8:
                        r[4] = r[17];
                        r[5].ud[0] = 9;
                        r[6] = {};
                        r[7].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x1a61e0, 0x1a7c10)) // CEditGround::CheckPartsRect
                            return;
                    L1a7c10:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x300));
                            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                            r[6].ud[0] = 2;
                            if (call.callGuest(8, 0x1a7890, 0x1a7c2c)) // CheckRot
                                return;
                        L1a7c2c:
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = 1;
                                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                                r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                                DC_FIELD(EditPartsInfo, requests[3], call.ram, r[3].uw[0]) = r[4].uw[0];
                            }
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x400));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x400));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = 0xe;
                    if (call.callGuest(8, 0x1a6750, 0x1a7c8c)) // CEditGround::GetRectDirParts
                        return;
                L1a7c8c:
                    r[4] = r[17];
                    r[5].ud[0] = 9;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7ca4)) // CEditGround::CheckPartsRect
                        return;
                L1a7ca4:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x400));
                        r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x900));
                        r[6].ud[0] = 1;
                        if (call.callGuest(8, 0x1a7890, 0x1a7cc0)) // CheckRot
                            return;
                    L1a7cc0:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 1;
                            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                            r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                            DC_FIELD(EditPartsInfo, requests[4], call.ram, r[3].uw[0]) = r[4].uw[0];
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x500));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x500));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = 0xe;
                    if (call.callGuest(8, 0x1a6750, 0x1a7d20)) // CEditGround::GetRectDirParts
                        return;
                L1a7d20:
                    r[4] = r[17];
                    r[5].ud[0] = 0xa;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7d38)) // CEditGround::CheckPartsRect
                        return;
                L1a7d38:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x500));
                        r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                        r[6] = {};
                        if (call.callGuest(8, 0x1a7890, 0x1a7d54)) // CheckRot
                            return;
                    L1a7d54:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 1;
                            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                            r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                            DC_FIELD(EditPartsInfo, requests[5], call.ram, r[3].uw[0]) = r[4].uw[0];
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = 0xe;
                    if (call.callGuest(8, 0x1a6750, 0x1a7db4)) // CEditGround::GetRectDirParts
                        return;
                L1a7db4:
                    r[4] = r[17];
                    r[5].ud[0] = 8;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7dcc)) // CEditGround::CheckPartsRect
                        return;
                L1a7dcc:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
                        r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                        r[6] = {};
                        if (call.callGuest(8, 0x1a7890, 0x1a7de8)) // CheckRot
                            return;
                    L1a7de8:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x600));
                            if (call.callGuest(8, 0x19a8b0, 0x1a7dfc)) // CMapParts::GetRotY
                                return;
                        L1a7dfc:
                            r[4].ud[0] = 1;
                            if (r[2].ud[0] == r[4].ud[0])
                            {
                                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                                r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                                DC_FIELD(EditPartsInfo, requests[6], call.ram, r[3].uw[0]) = r[4].uw[0];
                            }
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                if (r[3].ud[0] != 0)
                {
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = 0;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0;
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = 0xe;
                    if (call.callGuest(8, 0x1a6750, 0x1a7e5c)) // CEditGround::GetRectDirParts
                        return;
                L1a7e5c:
                    r[4] = r[17];
                    r[5].ud[0] = 8;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1a61e0, 0x1a7e74)) // CEditGround::CheckPartsRect
                        return;
                L1a7e74:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x700));
                        r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0x800));
                        r[6].ud[0] = 2;
                        if (call.callGuest(8, 0x1a7890, 0x1a7e90)) // CheckRot
                            return;
                    L1a7e90:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 1;
                            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                            r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                            DC_FIELD(EditPartsInfo, requests[7], call.ram, r[3].uw[0]) = r[4].uw[0];
                        }
                    }
                }
            }
            r[3].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 2;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 3;
                r[2].ud[0] = 0xe;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                r[4] = r[17];
                r[5].ud[0] = 0xa;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x1a61e0, 0x1a7eec)) // CEditGround::CheckPartsRect
                    return;
            L1a7eec:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[16].uw[0] + 0xa00));
                    if (call.callGuest(8, 0x19a8b0, 0x1a7f00)) // CMapParts::GetRotY
                        return;
                L1a7f00:
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 1;
                        r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[10], call.ram, r[3].uw[0]) = r[4].uw[0];
                    }
                }
            }
        }
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1a7920, 0x1a79a0, 0x1a79d4, 0x1a79ec, 0x1a7a08, 0x1a7a28, 0x1a7a88, 0x1a7aa0, 0x1a7abc, 0x1a7b1c,
               0x1a7b34, 0x1a7b50, 0x1a7bac, 0x1a7bc4, 0x1a7bf8, 0x1a7c10, 0x1a7c2c, 0x1a7c8c, 0x1a7ca4, 0x1a7cc0,
               0x1a7d20, 0x1a7d38, 0x1a7d54, 0x1a7db4, 0x1a7dcc, 0x1a7de8, 0x1a7dfc, 0x1a7e5c, 0x1a7e74, 0x1a7e90,
               0x1a7eec, 0x1a7f00);

    // CEditGround::YellowRequest(CMapParts (**)[64]): it calls CheckRot, CEditGround::GetRectParts,
    // CEditGround::CheckPartsRect, CMapParts::GetPosition.
    DC_ROUTINE(0x1a7f40, "YellowRequest__11CEditGroundFPA64_P9CMapParts", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a7f90: goto L1a7f90;
        case 0x1a7fc0: goto L1a7fc0;
        case 0x1a8004: goto L1a8004;
        case 0x1a8020: goto L1a8020;
        case 0x1a8038: goto L1a8038;
        case 0x1a8058: goto L1a8058;
        case 0x1a8088: goto L1a8088;
        case 0x1a80bc: goto L1a80bc;
        case 0x1a80d4: goto L1a80d4;
        case 0x1a8104: goto L1a8104;
        case 0x1a8138: goto L1a8138;
        case 0x1a8150: goto L1a8150;
        case 0x1a8180: goto L1a8180;
        case 0x1a81c4: goto L1a81c4;
        case 0x1a81e0: goto L1a81e0;
        case 0x1a81f8: goto L1a81f8;
        case 0x1a8218: goto L1a8218;
        case 0x1a8248: goto L1a8248;
        case 0x1a828c: goto L1a828c;
        case 0x1a82a8: goto L1a82a8;
        case 0x1a82c0: goto L1a82c0;
        case 0x1a82e0: goto L1a82e0;
        case 0x1a8310: goto L1a8310;
        case 0x1a8344: goto L1a8344;
        case 0x1a835c: goto L1a835c;
        case 0x1a838c: goto L1a838c;
        case 0x1a83c0: goto L1a83c0;
        case 0x1a83d8: goto L1a83d8;
        case 0x1a8428: goto L1a8428;
        case 0x1a846c: goto L1a846c;
        case 0x1a8488: goto L1a8488;
        case 0x1a84a0: goto L1a84a0;
        case 0x1a84c0: goto L1a84c0;
        case 0x1a84f0: goto L1a84f0;
        case 0x1a8524: goto L1a8524;
        case 0x1a853c: goto L1a853c;
        case 0x1a856c: goto L1a856c;
        case 0x1a85a0: goto L1a85a0;
        case 0x1a85b8: goto L1a85b8;
        case 0x1a85e8: goto L1a85e8;
        case 0x1a861c: goto L1a861c;
        case 0x1a8634: goto L1a8634;
        case 0x1a8664: goto L1a8664;
        case 0x1a8698: goto L1a8698;
        case 0x1a86b0: goto L1a86b0;
        case 0x1a871c: goto L1a871c;
        case 0x1a873c: goto L1a873c;
        case 0x1a87ac: goto L1a87ac;
        case 0x1a86d8: goto L1a86d8;
        default: break;
        }
        call.open(0x1d0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[5].ud[0] = 0xd;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        word(call, DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030)) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEditGround, areas[0], call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3] = {};
            goto L1a7fa0;
            for (;;)
            {
            L1a7f90:
                r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
                word(call, r[2].uw[0] + 0x60) = 0;
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L1a7fa0:
                r[2].ud[0] = sd(r[3].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a7f90))
                    return;
            }
            r[4].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[19].uw[0]));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x700));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a7fc0)) // CheckRot
                return;
        L1a7fc0:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[19].uw[0]));
                r[7] = {};
                r[8].ud[0] = 2;
                if (call.callGuest(8, 0x1a6410, 0x1a8004)) // CEditGround::GetRectParts
                    return;
            L1a8004:
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0xd0);
                r[6].ud[0] = sx(DC_FIELD(MapPartsRow, parts[0], call.ram, r[19].uw[0]));
                r[7].ud[0] = 1;
                r[8].ud[0] = 2;
                if (call.callGuest(8, 0x1a6410, 0x1a8020)) // CEditGround::GetRectParts
                    return;
            L1a8020:
                r[4] = r[20];
                r[5].ud[0] = 7;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x1a61e0, 0x1a8038)) // CEditGround::CheckPartsRect
                    return;
            L1a8038:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[20];
                    r[5].ud[0] = 7;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x1a61e0, 0x1a8058)) // CEditGround::CheckPartsRect
                        return;
                L1a8058:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 1;
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[0], call.ram, r[2].uw[0]) = r[3].uw[0];
                    }
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x100));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x500));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8088)) // CheckRot
                return;
        L1a8088:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x100));
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a6410, 0x1a80bc)) // CEditGround::GetRectParts
                    return;
            L1a80bc:
                r[4] = r[20];
                r[5].ud[0] = 5;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1a61e0, 0x1a80d4)) // CEditGround::CheckPartsRect
                    return;
            L1a80d4:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[1], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x200));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x600));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8104)) // CheckRot
                return;
        L1a8104:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0xf0);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x200));
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a6410, 0x1a8138)) // CEditGround::GetRectParts
                    return;
            L1a8138:
                r[4] = r[20];
                r[5].ud[0] = 6;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x1a61e0, 0x1a8150)) // CEditGround::CheckPartsRect
                    return;
            L1a8150:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[2], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x300));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x700));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8180)) // CheckRot
                return;
        L1a8180:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x100);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x300));
                r[7].ud[0] = 2;
                r[8].ud[0] = 1;
                if (call.callGuest(8, 0x1a6410, 0x1a81c4)) // CEditGround::GetRectParts
                    return;
            L1a81c4:
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x300));
                r[7].ud[0] = 2;
                r[8] = {};
                if (call.callGuest(8, 0x1a6410, 0x1a81e0)) // CEditGround::GetRectParts
                    return;
            L1a81e0:
                r[4] = r[20];
                r[5].ud[0] = 7;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x1a61e0, 0x1a81f8)) // CEditGround::CheckPartsRect
                    return;
            L1a81f8:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[20];
                    r[5].ud[0] = 7;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x110);
                    if (call.callGuest(8, 0x1a61e0, 0x1a8218)) // CEditGround::CheckPartsRect
                        return;
                L1a8218:
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = 1;
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[3], call.ram, r[2].uw[0]) = r[3].uw[0];
                    }
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x400));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x700));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8248)) // CheckRot
                return;
        L1a8248:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x400));
                r[7].ud[0] = sx(0xffffffff);
                r[8].ud[0] = 1;
                if (call.callGuest(8, 0x1a6410, 0x1a828c)) // CEditGround::GetRectParts
                    return;
            L1a828c:
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x130);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x400));
                r[7].ud[0] = sx(0xffffffff);
                r[8] = {};
                if (call.callGuest(8, 0x1a6410, 0x1a82a8)) // CEditGround::GetRectParts
                    return;
            L1a82a8:
                r[4] = r[20];
                r[5].ud[0] = 7;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x120);
                if (call.callGuest(8, 0x1a61e0, 0x1a82c0)) // CEditGround::CheckPartsRect
                    return;
            L1a82c0:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[20];
                    r[5].ud[0] = 7;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x130);
                    if (call.callGuest(8, 0x1a61e0, 0x1a82e0)) // CEditGround::CheckPartsRect
                        return;
                L1a82e0:
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = 1;
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[4], call.ram, r[2].uw[0]) = r[3].uw[0];
                    }
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x500));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x300));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8310)) // CheckRot
                return;
        L1a8310:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x140);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x300));
                r[7].ud[0] = 1;
                r[8].ud[0] = 2;
                if (call.callGuest(8, 0x1a6410, 0x1a8344)) // CEditGround::GetRectParts
                    return;
            L1a8344:
                r[4] = r[20];
                r[5].ud[0] = 5;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1a61e0, 0x1a835c)) // CEditGround::CheckPartsRect
                    return;
            L1a835c:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[5], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x600));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x400));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a838c)) // CheckRot
                return;
        L1a838c:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x150);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x400));
                r[7] = {};
                r[8].ud[0] = 2;
                if (call.callGuest(8, 0x1a6410, 0x1a83c0)) // CEditGround::GetRectParts
                    return;
            L1a83c0:
                r[4] = r[20];
                r[5].ud[0] = 6;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x150);
                if (call.callGuest(8, 0x1a61e0, 0x1a83d8)) // CEditGround::CheckPartsRect
                    return;
            L1a83d8:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[6], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[2].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x700));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                DC_FIELD(EditPartsInfo, requests[7], call.ram, r[2].uw[0]) = r[3].uw[0];
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x700));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8428)) // CheckRot
                return;
        L1a8428:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = 0;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x160);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a6410, 0x1a846c)) // CEditGround::GetRectParts
                    return;
            L1a846c:
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x170);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
                r[7].ud[0] = 1;
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a6410, 0x1a8488)) // CEditGround::GetRectParts
                    return;
            L1a8488:
                r[4] = r[20];
                r[5].ud[0] = 7;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x160);
                if (call.callGuest(8, 0x1a61e0, 0x1a84a0)) // CEditGround::CheckPartsRect
                    return;
            L1a84a0:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[20];
                    r[5].ud[0] = 7;
                    r[6] = {};
                    r[7].ud[0] = sx(call.sp() + 0x170);
                    if (call.callGuest(8, 0x1a61e0, 0x1a84c0)) // CEditGround::CheckPartsRect
                        return;
                L1a84c0:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 1;
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                        DC_FIELD(EditPartsInfo, requests[8], call.ram, r[2].uw[0]) = r[3].uw[0];
                    }
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x900));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a84f0)) // CheckRot
                return;
        L1a84f0:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x180);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
                r[7] = {};
                r[8].ud[0] = 1;
                if (call.callGuest(8, 0x1a6410, 0x1a8524)) // CEditGround::GetRectParts
                    return;
            L1a8524:
                r[4] = r[20];
                r[5].ud[0] = 9;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x180);
                if (call.callGuest(8, 0x1a61e0, 0x1a853c)) // CEditGround::CheckPartsRect
                    return;
            L1a853c:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[9], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0xa00));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a856c)) // CheckRot
                return;
        L1a856c:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x190);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x800));
                r[7].ud[0] = 1;
                r[8] = r[7];
                if (call.callGuest(8, 0x1a6410, 0x1a85a0)) // CEditGround::GetRectParts
                    return;
            L1a85a0:
                r[4] = r[20];
                r[5].ud[0] = 0xa;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x190);
                if (call.callGuest(8, 0x1a61e0, 0x1a85b8)) // CEditGround::CheckPartsRect
                    return;
            L1a85b8:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[10], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0xb00));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0x900));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a85e8)) // CheckRot
                return;
        L1a85e8:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x1a0);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0xb00));
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a6410, 0x1a861c)) // CEditGround::GetRectParts
                    return;
            L1a861c:
                r[4] = r[20];
                r[5].ud[0] = 9;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x1a0);
                if (call.callGuest(8, 0x1a61e0, 0x1a8634)) // CEditGround::CheckPartsRect
                    return;
            L1a8634:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[11], call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0xc00));
            r[5].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0xa00));
            r[6] = {};
            if (call.callGuest(8, 0x1a7890, 0x1a8664)) // CheckRot
                return;
        L1a8664:
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = 0;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = 0;
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                r[6].ud[0] = sx(DC_MEMBER(MapPartsRow, parts[0], call.ram, r[19].uw[0] + 0xc00));
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a6410, 0x1a8698)) // CEditGround::GetRectParts
                    return;
            L1a8698:
                r[4] = r[20];
                r[5].ud[0] = 0xa;
                r[6] = {};
                r[7].ud[0] = sx(call.sp() + 0x1b0);
                if (call.callGuest(8, 0x1a61e0, 0x1a86b0)) // CEditGround::CheckPartsRect
                    return;
            L1a86b0:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    DC_FIELD(EditPartsInfo, requests[12], call.ram, r[3].uw[0]) = r[4].uw[0];
                }
            }
            r[16] = {};
            goto L1a87b0;
            for (;;)
            {
            L1a86d8:
                r[17].ud[0] = 2;
                r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
                r[18].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30) + r[18].uw[0]);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b460;
                r[6] = r[17];
                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x90));
                if (call.callGuest(8, r[25].uw[0], 0x1a871c))
                    return;
            L1a871c:
                r[3].ud[0] = sx(r[19].uw[0] + (r[16].uw[0] << 8));
                r[4].ud[0] = sx(word(call, r[3].uw[0]));
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x19a7b0, 0x1a873c)) // CMapParts::GetPosition
                        return;
                L1a873c:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                    r[2].ud[0] = sx(DC_ELEMENT(EditPartsInfo, requests, call.ram, ((r[16].uw[0] << 2) + r[3].uw[0]) + 0x4));
                    if (r[2].ud[0] != 0)
                    {
                        f[1] = word(call, call.sp() + 0x1c4);
                        r[2].ud[0] = 0x3f800000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1a8780;
                        }
                        r[17].ud[0] = 1;
                    }
                L1a8780:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30) + r[18].uw[0]);
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29b460;
                    r[6] = r[17];
                    r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x90));
                    if (call.callGuest(8, r[25].uw[0], 0x1a87ac))
                        return;
                }
            L1a87ac:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1a87b0:
                r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a86d8))
                    return;
            }
        }
    out:
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x1a7f40, 0x1a7f90, 0x1a7fc0, 0x1a8004, 0x1a8020, 0x1a8038, 0x1a8058, 0x1a8088, 0x1a80bc, 0x1a80d4,
               0x1a8104, 0x1a8138, 0x1a8150, 0x1a8180, 0x1a81c4, 0x1a81e0, 0x1a81f8, 0x1a8218, 0x1a8248, 0x1a828c,
               0x1a82a8, 0x1a82c0, 0x1a82e0, 0x1a8310, 0x1a8344, 0x1a835c, 0x1a838c, 0x1a83c0, 0x1a83d8, 0x1a8428,
               0x1a846c, 0x1a8488, 0x1a84a0, 0x1a84c0, 0x1a84f0, 0x1a8524, 0x1a853c, 0x1a856c, 0x1a85a0, 0x1a85b8,
               0x1a85e8, 0x1a861c, 0x1a8634, 0x1a8664, 0x1a8698, 0x1a86b0, 0x1a871c, 0x1a873c, 0x1a87ac, 0x1a86d8);

    // FishingSetRect(CBoxVu0): it calls memcpy.
    DC_ROUTINE(0x1a9260, "FishingSetRect__F7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a9290: goto L1a9290;
        default: break;
        }
        call.open(0x30, saves);
        r[5].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[4].uw[0], &r[3]);
        lq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d549d0;
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x1a9290)) // memcpy
            return;
    L1a9290:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a9260, 0x1a9290);

    // FishingPickUpPoly(CCPoly *): it calls sceVu0CopyVector, memset, PlaneNormal.
    DC_ROUTINE(0x1a92a0, "FishingPickUpPoly__FP6CCPoly", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1a92d0: goto L1a92d0;
        case 0x1a92e4: goto L1a92e4;
        case 0x1a92f0: goto L1a92f0;
        case 0x1a9368: goto L1a9368;
        case 0x1a93bc: goto L1a93bc;
        case 0x1a9400: goto L1a9400;
        case 0x1a93c8: goto L1a93c8;
        case 0x1a9428: goto L1a9428;
        case 0x1a9398: goto L1a9398;
        default: break;
        }
        call.open(0x150, saves);
        r[19] = r[4];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d549e0;
        if (call.callGuest(8, 0x121830, 0x1a92d0)) // sceVu0CopyVector
            return;
    L1a92d0:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d549d0;
        if (call.callGuest(8, 0x121830, 0x1a92e4)) // sceVu0CopyVector
            return;
    L1a92e4:
        r[4] = {};
        goto L1a934c;
        for (;;)
        {
        L1a92f0:
            r[3].ud[0] = sx((r[4].uw[0] << 4) + call.sp());
            DC_MEMBER(FishingPickUpPolyFrame, corners[0].w, call.ram, r[3].uw[0] + 0x5c) = 0x3f800000;
            r[2].ud[0] = 0 < (r[4].ud[0] & 0x1) ? 1 : 0;
            DC_MEMBER(FishingPickUpPolyFrame, corners[0].x, call.ram, r[3].uw[0] + 0x50) = DC_MEMBER(FishingPickUpPolyFrame, box.maxX, call.ram, ((r[2].uw[0] << 4) + call.sp()) + 0xd0);
            r[2].ud[0] = 0 < (r[4].ud[0] & 0x2) ? 1 : 0;
            DC_MEMBER(FishingPickUpPolyFrame, corners[0].y, call.ram, r[3].uw[0] + 0x54) = DC_MEMBER(FishingPickUpPolyFrame, box.maxY, call.ram, ((r[2].uw[0] << 4) + call.sp()) + 0xd4);
            r[2].ud[0] = 0 < (r[4].ud[0] & 0x4) ? 1 : 0;
            r[2].ud[0] = sx((r[2].uw[0] << 4) + call.sp());
            f[0] = DC_MEMBER(FishingPickUpPolyFrame, box.maxZ, call.ram, r[2].uw[0] + 0xd8);
            DC_MEMBER(FishingPickUpPolyFrame, corners[0].z, call.ram, r[3].uw[0] + 0x58) = f[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1a934c:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a92f0))
                return;
        }
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = 0x26af00;
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[4].ud[0] = 3;
        for (;;)
        {
        L1a9368:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1a9368))
                return;
        }
        r[16] = {};
        goto L1a942c;
        for (;;)
        {
        L1a9398:
            r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
            r[17].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[4] = r[17];
            r[5] = {};
            r[6].ud[0] = 0x50;
            if (call.callGuest(8, 0x103568, 0x1a93bc)) // memset
                return;
        L1a93bc:
            r[18] = {};
            goto L1a9404;
            for (;;)
            {
            L1a93c8:
                r[4].ud[0] = sx(r[17].uw[0] + (r[18].uw[0] << 4));
                r[3].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
                r[2].ud[0] = sx((word(call, ((r[18].uw[0] << 2) + r[3].uw[0]) + 0xf0) << 4) + call.sp());
                r[5].ud[0] = sx(r[2].uw[0] + 0x50);
                if (call.callGuest(8, 0x121830, 0x1a9400)) // sceVu0CopyVector
                    return;
            L1a9400:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1a9404:
                r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a93c8))
                    return;
            }
            r[4].ud[0] = sx(r[17].uw[0] + 0x30);
            r[5] = r[17];
            r[6].ud[0] = sx(r[17].uw[0] + 0x10);
            r[7].ud[0] = sx(r[17].uw[0] + 0x20);
            if (call.callGuest(8, 0x123100, 0x1a9428)) // PlaneNormal
                return;
        L1a9428:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a942c:
            r[2].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a9398))
                return;
        }
        r[2].ud[0] = 8;
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1a92a0, 0x1a92d0, 0x1a92e4, 0x1a92f0, 0x1a9368, 0x1a93bc, 0x1a9400, 0x1a93c8, 0x1a9428, 0x1a9398);

    // GetHookPos(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1a9bc0, "GetHookPos__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a9bd8: goto L1a9bd8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d562b0;
        if (call.callGuest(8, 0x121830, 0x1a9bd8)) // sceVu0CopyVector
            return;
    L1a9bd8:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1a9bc0, 0x1a9bd8);

    // FishLineGetUki(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1aa180, "FishLineGetUki__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1aa198: goto L1aa198;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d55f50;
        if (call.callGuest(8, 0x121830, 0x1aa198)) // sceVu0CopyVector
            return;
    L1aa198:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1aa180, 0x1aa198);

    // FishLineGetHook(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1aa1b0, "FishLineGetHook__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1aa1c8: goto L1aa1c8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d55fa0;
        if (call.callGuest(8, 0x121830, 0x1aa1c8)) // sceVu0CopyVector
            return;
    L1aa1c8:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1aa1b0, 0x1aa1c8);

    // FishingCheckUkiHook(): it calls FishLineGetUki, FishLineGetHook, FishingGetWaterLevel.
    DC_ROUTINE(0x1aa1e0, "FishingCheckUkiHook__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1aa1f4: goto L1aa1f4;
        case 0x1aa200: goto L1aa200;
        case 0x1aa20c: goto L1aa20c;
        case 0x1aa2d4: goto L1aa2d4;
        default: break;
        }
        call.open(0x30, saves);
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x1aa180, 0x1aa1f4)) // FishLineGetUki
            return;
    L1aa1f4:
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1aa1b0, 0x1aa200)) // FishLineGetHook
            return;
    L1aa200:
        r[3] = {};
        goto L1aa2c0;
    L1aa20c:
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(0x1d549d0u + r[4].uw[0]);
        f[0] = DC_MEMBER(FishingRect, corners[0].x, call.ram, r[2].uw[0]);
        f[1] = word(call, (r[4].uw[0] + call.sp()) + 0x10);
        r[2].ud[0] = 1;
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1aa23c;
        }
        r[2] = {};
    L1aa23c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = sx(r[4].uw[0] + call.sp());
            f[2] = word(call, r[2].uw[0] + 0x20);
            {
                const bool c = bozo::ps2f::lt(f[0], f[2]);
                call.leaveCondition(c);
                if (!c)
                    goto L1aa274;
            }
            r[2].ud[0] = 1;
            goto L1aa328;
        L1aa274:
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d549e0u + r[4].uw[0]);
            f[0] = DC_MEMBER(FishingRect, corners[1].x, call.ram, r[2].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1aa2a0;
            }
            r[2].ud[0] = 1;
            goto L1aa328;
        L1aa2a0:
            {
                const bool c = bozo::ps2f::le(f[0], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L1aa2bc;
            }
            r[2].ud[0] = 1;
            goto L1aa328;
        L1aa2bc:
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1aa2c0:
            r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1aa20c))
                    return;
                goto L1aa20c;
            }
            if (call.callGuest(8, 0x1a91d0, 0x1aa2d4)) // FishingGetWaterLevel
                return;
        L1aa2d4:
            r[2].ud[0] = 0x40a00000;
            f[1] = bozo::fadd(call.ctx, r[2].uw[0], f[0]);
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1aa304;
            }
            r[2].ud[0] = 1;
            goto L1aa328;
        L1aa304:
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1aa324;
            }
            r[2].ud[0] = 1;
            goto L1aa328;
        L1aa324:
            r[2] = {};
        }
    L1aa328:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1aa1e0, 0x1aa1f4, 0x1aa200, 0x1aa20c, 0x1aa2d4);

    // CFish::Draw(): a leaf (no calls).
    DC_ROUTINE(0x240c70, "Draw__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x240ca4: goto L240ca4;
        case 0x240cc0: goto L240cc0;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(CFish, kind, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(DC_FIELD(CFish, useSecondModel, call.ram, r[4].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[4].uw[0] + 0x1250);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_MEMBER(CFish, secondModelVtable, call.ram, r[4].uw[0] + 0xa0) + 0xac));
                if (call.callGuest(8, r[25].uw[0], 0x240ca4))
                    return;
            L240ca4:
                goto L240cc0;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0xa0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_MEMBER(CFish, firstModelVtable, call.ram, r[4].uw[0] + 0xa0) + 0xac));
            if (call.callGuest(8, r[25].uw[0], 0x240cc0))
                return;
        }
    L240cc0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x240c70, 0x240ca4, 0x240cc0);

    // CFish::SetFoodPos(int, float *, float): it calls sceVu0CopyVector.
    DC_ROUTINE(0x240cd0, "SetFoodPos__5CFishFiPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x240cfc: goto L240cfc;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[20] = f[12];
        DC_FIELD(CFish, foodKind, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x90);
        r[5] = r[6];
        if (call.callGuest(8, 0x121830, 0x240cfc)) // sceVu0CopyVector
            return;
    L240cfc:
        DC_FIELD(CFish, foodRange, call.ram, r[16].uw[0]) = f[20];
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x240cd0, 0x240cfc);

    // CFish::SetAngleMode(): a leaf (no calls).
    DC_ROUTINE(0x240d20, "SetAngleMode__5CFishFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xa;
        DC_FIELD(CFish, moveMode, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CFish, state, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CFish, targetSpeed, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CFish::SetBattleMode(): a leaf (no calls).
    DC_ROUTINE(0x240d40, "SetBattleMode__5CFishFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xb;
        DC_FIELD(CFish, moveMode, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CFish, state, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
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
    DC_ROUTINE(0x240e80, "GetFP__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x240f24: goto L240f24;
        default: break;
        }
        call.open(0x10, saves);
        f[2] = DC_FIELD(CFish, size, call.ram, r[4].uw[0]);
        f[4] = DC_FIELD(CFish, minSize, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[4]);
            call.leaveCondition(c);
            if (c)
                goto L240ee4;
        }
        r[3].ud[0] = sx(DC_FIELD(CFish, minFP, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CFish, maxFP, call.ram, r[4].uw[0]) - r[3].uw[0]);
        f[0] = bozo::fsub(call.ctx, DC_FIELD(CFish, maxSize, call.ram, r[4].uw[0]), f[4]);
        f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), bozo::fsub(call.ctx, f[2], f[4])), f[0]);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        goto L240f1c;
    L240ee4:
        f[3] = bozo::ps2f::fromInt(DC_FIELD(CFish, minFP, call.ram, r[4].uw[0]));
        f[2] = bozo::fmul(call.ctx, f[3], bozo::fsub(call.ctx, f[4], f[2]));
        r[2].ud[0] = 0x3f000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], bozo::fdiv(call.ctx, f[2], bozo::fsub(call.ctx, f[4], bozo::fmul(call.ctx, f[1], f[4]))));
        f[12] = bozo::fsub(call.ctx, f[3], f[0]);
    L240f1c:
        if (call.callGuest(8, 0x1110b0, 0x240f24)) // fptosi
            return;
    L240f24:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x240e80, 0x240f24);

    // CFish::SetMotion(int, int): a leaf (no calls).
    DC_ROUTINE(0x240f40, "SetMotion__5CFishFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CFish, firstModelMotionNo, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CFish, firstModelMotionFlags, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[3].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CFish, firstModelMotionOverride, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CFish, secondModelMotionNo, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CFish, secondModelMotionFlags, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(CFish, secondModelMotionOverride, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CFish::SetPosition(float *): a leaf (no calls).
    DC_ROUTINE(0x240f70, "SetPosition__5CFishFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x240f9c: goto L240f9c;
        case 0x240fb4: goto L240fb4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(r[17].uw[0] + 0xa0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CFish, firstModelVtable, call.ram, r[17].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x240f9c))
            return;
    L240f9c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x1250);
        r[5] = r[16];
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CFish, secondModelVtable, call.ram, r[17].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x240fb4))
            return;
    L240fb4:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x240f70, 0x240f9c, 0x240fb4);

    // CFish::GetPosition(float *): a leaf (no calls).
    DC_ROUTINE(0x240fd0, "GetPosition__5CFishFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x240fec: goto L240fec;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1250);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CFish, secondModelVtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x240fec))
            return;
    L240fec:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x240fd0, 0x240fec);

    // CFish::SetRotation(float *): a leaf (no calls).
    DC_ROUTINE(0x241000, "SetRotation__5CFishFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x24102c: goto L24102c;
        case 0x241044: goto L241044;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(r[17].uw[0] + 0xa0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CFish, firstModelVtable, call.ram, r[17].uw[0]) + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x24102c))
            return;
    L24102c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x1250);
        r[5] = r[16];
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CFish, secondModelVtable, call.ram, r[17].uw[0]) + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x241044))
            return;
    L241044:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x241000, 0x24102c, 0x241044);

    // CFish::GetRotation(float *): a leaf (no calls).
    DC_ROUTINE(0x241060, "GetRotation__5CFishFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x24107c: goto L24107c;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1250);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_MEMBER(CFish, secondModelVtable, call.ram, r[4].uw[0] + 0xa0) + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x24107c))
            return;
    L24107c:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x241060, 0x24107c);

    // CFish::SetReference(CFrame *): it calls CFrame::SetReference.
    DC_ROUTINE(0x241090, "SetReference__5CFishFP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2410bc: goto L2410bc;
        case 0x2410d4: goto L2410d4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(DC_FIELD(CFish, firstModelFrame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x128180, 0x2410bc)) // C::SetReference
                return;
        }
    L2410bc:
        r[4].ud[0] = sx(DC_FIELD(CFish, secondModelFrame, call.ram, r[17].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[16];
            if (call.callGuest(8, 0x128180, 0x2410d4)) // C::SetReference
                return;
        }
    L2410d4:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x241090, 0x2410bc, 0x2410d4);

    // CFish::DeleteReference(): it calls CFrame::DeleteReference.
    DC_ROUTINE(0x2410f0, "DeleteReference__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x241114: goto L241114;
        case 0x241128: goto L241128;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CFish, firstModelFrame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1281a0, 0x241114)) // C::DeleteReference
                return;
        }
    L241114:
        r[4].ud[0] = sx(DC_FIELD(CFish, secondModelFrame, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1281a0, 0x241128)) // C::DeleteReference
                return;
        }
    L241128:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2410f0, 0x241114, 0x241128);

    // CFish::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x241140, "Initialize__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x241194: goto L241194;
        case 0x2411a8: goto L2411a8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CFish, kind, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFish, state, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFish, moveMode, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFish, moveTimer, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFish, stateTimer, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFish, useSecondModel, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CFish, secondModelScale, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x41200000;
        DC_FIELD(CFish, size, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFish, firstModelScale, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CFish, firstModelVtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x241194))
            return;
    L241194:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1250);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CFish, secondModelVtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2411a8))
            return;
    L2411a8:
        DC_FIELD(CFish, cpoly, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFish, cpolyCount, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFish, targetRotZ, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFish, targetRotX, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFish, speed, call.ram, r[16].uw[0]) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CFish, foodRange, call.ram, r[16].uw[0]) = r[3].uw[0];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x241140, 0x241194, 0x2411a8);

    // CFish::CFish(): it calls CObject::CObject, CTextureAnime::CTextureAnime, __construct_array, CFish::Initialize.
    DC_ROUTINE(0x1a8dc0, "__ct__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a8de4: goto L1a8de4;
        case 0x1a8e04: goto L1a8e04;
        case 0x1a8e24: goto L1a8e24;
        case 0x1a8e44: goto L1a8e44;
        case 0x1a8e64: goto L1a8e64;
        case 0x1a8e78: goto L1a8e78;
        case 0x1a8e8c: goto L1a8e8c;
        case 0x1a8eac: goto L1a8eac;
        case 0x1a8ecc: goto L1a8ecc;
        case 0x1a8eec: goto L1a8eec;
        case 0x1a8f0c: goto L1a8f0c;
        case 0x1a8f20: goto L1a8f20;
        case 0x1a8f2c: goto L1a8f2c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
        if (call.callGuest(8, 0x157010, 0x1a8de4)) // CObject::CObject
            return;
    L1a8de4:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        DC_FIELD(CFish, firstModelVtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x17c);
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1a8e04)) // CTextureAnime::__ct
            return;
    L1a8e04:
        r[4].ud[0] = sx(r[16].uw[0] + 0x4c0);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1a8e24)) // __construct_array
            return;
    L1a8e24:
        r[4].ud[0] = sx(r[16].uw[0] + 0x8c0);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1a8e44)) // __construct_array
            return;
    L1a8e44:
        r[4].ud[0] = sx(r[16].uw[0] + 0xda0);
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x1a8e64)) // __construct_array
            return;
    L1a8e64:
        r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CFish, firstModelVtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1a8e78))
            return;
    L1a8e78:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x1250);
        if (call.callGuest(8, 0x157010, 0x1a8e8c)) // CObject::CObject
            return;
    L1a8e8c:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        DC_FIELD(CFish, secondModelVtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x132c);
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1a8eac)) // CTextureAnime::__ct
            return;
    L1a8eac:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1670);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1a8ecc)) // __construct_array
            return;
    L1a8ecc:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1a70);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1a8eec)) // __construct_array
            return;
    L1a8eec:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1f50);
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x1a8f0c)) // __construct_array
            return;
    L1a8f0c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1250);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CFish, secondModelVtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1a8f20))
            return;
    L1a8f20:
        r[4] = r[16];
        if (call.callGuest(8, 0x241140, 0x1a8f2c)) // CFish::Initialize
            return;
    L1a8f2c:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1a8dc0, 0x1a8de4, 0x1a8e04, 0x1a8e24, 0x1a8e44, 0x1a8e64, 0x1a8e78, 0x1a8e8c, 0x1a8eac, 0x1a8ecc,
               0x1a8eec, 0x1a8f0c, 0x1a8f20, 0x1a8f2c);
}
