// The title overlay's data load for its opening (LoadData at 0x1DB5420): the four dancers' packs, the two set
// models, the dancers' places, a model, the effect group with its buffer and the shadow model; and the shadow's draw
// (DrawShadow). The effect buffer and the shadow model left guest RAM for the native world (world.h:
// titleEffectBuffer, titleShadowModel); the group itself (gp - 0x6728) stays, its address is taken.
#include "dc/decomp/routine.h"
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kWaitLoading = 0x153f70, kFrameAttr = 0x127d40, kSetAttr = 0x128b50,
                           kInitialize = 0x1399d0, kGetPackFile = 0x13f720, kLoadMDS = 0x1262b0, kLoadMDS2 = 0x1274a0,
                           kModels = 0x1defe40;
        void copy16(const Call &call, uint32_t from, uint32_t to)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(from);
            r[3].ud[0] = sx(to);
            bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
            bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        }
    }

    // void LoadData() (0x1DB5420, the opening's): the four dancers (0x11B0 apart from 0x1DEFEE0) from the pack (gp -
    // 0x746C), named by 0x1DD63F0's four pointers, their frames' attributes set (1, 4), 10 at + 0x2F0, gp - 0x7F00
    // (0.05) at + 0x2F8, + 0x304 and + 0x308 cleared; 115 at 0x1DF1380. After a wait each set model (0x1DF6900 from
    // 0x1DDDD08, 0x1DF7AB0 from 0x1DDDD18) initialized, its MDS loaded into its + 0xBC, attributes set; the second's
    // frame 0x1DDDD28 scaled by 0x1DD6400's vector. The dancers placed (InitDancerPos); after a wait the model from
    // 0x1DDDD30 (into 0x1E1E57C) at (0, 50, 20); the effect group (gp - 0x6728) over a 0x3200-byte buffer, 50 effects,
    // cleared; the shadow model from 0x1DDDD40.
    DC_OVERLAY_ROUTINE(title, 0x1db5420, "LoadData__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // The two set models: the character, its pack name, its attribute record and the return sites (its
        // Initialize, GetPackFile, LoadMDSFile, CFrameAttr and SetAttr; the wait before it).
        struct Set
        {
            uint32_t chara, name, attr, initialized, file, loaded, constructed, attributed;
        };
        static constexpr Set kSets[2] = {
            {0x1df6900, 0x1dddd08, 0xa0, 0x1db5538, 0x1db5550, 0x1db5570, 0x1db5584, 0x1db55a4},
            {0x1df7ab0, 0x1dddd18, 0x100, 0x1db55bc, 0x1db55d4, 0x1db55f4, 0x1db5608, 0x1db5628}};
        uint32_t set = 0;
        switch (call.from)
        {
        case 0x1db5450: goto dancer;
        case 0x1db5488: goto dancerLoaded;
        case 0x1db5494: goto dancerAttr;
        case 0x1db54bc: goto dancerSet;
        case 0x1db5528: set = 0; goto setWaited;
        case 0x1db5538: set = 0; goto setInitialized;
        case 0x1db5550: set = 0; goto setFile;
        case 0x1db5570: set = 0; goto setLoaded;
        case 0x1db5584: set = 0; goto setAttr;
        case 0x1db55a4: set = 0; goto setDone;
        case 0x1db55ac: set = 1; goto setWaited;
        case 0x1db55bc: set = 1; goto setInitialized;
        case 0x1db55d4: set = 1; goto setFile;
        case 0x1db55f4: set = 1; goto setLoaded;
        case 0x1db5608: set = 1; goto setAttr;
        case 0x1db5628: set = 1; goto setDone;
        case 0x1db5654: goto found;
        case 0x1db5664: goto scaled;
        case 0x1db566c: goto placed;
        case 0x1db5674: goto waited;
        case 0x1db568c: goto modelFile;
        case 0x1db56a0: goto modelLoaded;
        case 0x1db56cc: goto positioned;
        case 0x1db56e0: goto allocated;
        case 0x1db56f8: goto grouped;
        case 0x1db5704: goto cleared;
        case 0x1db571c: goto lastFile;
        case 0x1db5730: goto lastLoaded;
        default: break;
        }
        call.open(0x170, saves);
        copy16(call, 0x1dd63f0, call.sp() + 0x30);
        r[16] = {};
        goto dancerTest;
    dancer:
        r[2].ud[0] = 0x11b0;
        r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(0x1defee0);
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[5].ud[0] = sx(gpWord(call, -0x746c));
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = sx(0x1defe00);
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1db5488)) // CCharacter::LoadPackData
            return;
    dancerLoaded:
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, kFrameAttr, 0x1db5494)) // CFrameAttr::CFrameAttr
            return;
    dancerAttr:
        *Ptr<uint8_t>{call.ram, call.sp() + 0x48} = 0;
        r[2].ud[0] = sx(0x1deff9c + r[17].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, kSetAttr, 0x1db54bc)) // CFrame::SetAttr
            return;
    dancerSet:
        r[3].ud[0] = 0x41200000;
        word(call, 0x1df01d0 + r[17].uw[0]) = 0x41200000; // 10
        f[0] = gpWord(call, -0x7f00);
        word(call, 0x1df01d8 + r[17].uw[0]) = f[0];
        word(call, 0x1df01e4 + r[17].uw[0]) = 0;
        r[2].ud[0] = sx(0x1df01e8 + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    dancerTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db5450))
                return;
            goto dancer;
        }
        r[2].ud[0] = 0x42e60000;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df1380) = 0x42e60000; // 115
    setWait:
        if (call.callGuest(8, kWaitLoading, set == 0 ? 0x1db5528 : 0x1db55ac))
            return;
    setWaited:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(kSets[set].chara);
        if (call.callGuest(8, kInitialize, kSets[set].initialized)) // CCharacter::Initialize
            return;
    setInitialized:
        r[4].ud[0] = sx(gpWord(call, -0x746c));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(kSets[set].name);
        r[6] = {};
        if (call.callGuest(8, kGetPackFile, kSets[set].file))
            return;
    setFile:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = sx(kModels);
        r[6].ud[0] = 6;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, kLoadMDS, kSets[set].loaded)) // LoadMDSFile(..., CDataAlloc2<1> *, ...)
            return;
    setLoaded:
        r[1].ud[0] = 0x1df0000;
        word(call, kSets[set].chara + 0xbc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + kSets[set].attr);
        if (call.callGuest(8, kFrameAttr, kSets[set].constructed))
            return;
    setAttr:
        *Ptr<uint8_t>{call.ram, call.sp() + kSets[set].attr + 8} = 0;
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, kSets[set].chara + 0xbc));
        r[5].ud[0] = sx(call.sp() + kSets[set].attr);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, kSetAttr, kSets[set].attributed))
            return;
    setDone:
        if (set == 0)
        {
            set = 1;
            goto setWait;
        }
        copy16(call, 0x1dd6400, call.sp() + 0x160);
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, 0x1df7b6c));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1dddd28);
        if (call.callGuest(8, 0x128700, 0x1db5654)) // CFrame::SearchFrame
            return;
    found:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x160);
        if (call.callGuest(8, 0x128920, 0x1db5664)) // CFrame::ScaleBoundBox
            return;
    scaled:
        if (call.callGuest(8, 0x1db58a0, 0x1db566c)) // InitDancerPos
            return;
    placed:
        if (call.callGuest(8, kWaitLoading, 0x1db5674))
            return;
    waited:
        r[4].ud[0] = sx(gpWord(call, -0x746c));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1dddd30);
        r[6] = {};
        if (call.callGuest(8, kGetPackFile, 0x1db568c))
            return;
    modelFile:
        r[4] = r[2];
        r[5].ud[0] = 2;
        r[6] = {};
        if (call.callGuest(8, kLoadMDS2, 0x1db56a0)) // LoadMDSFile(..., int, int)
            return;
    modelLoaded:
        r[1].ud[0] = 0x1e20000;
        word(call, 0x1e1e57c) = r[2].uw[0];
        f[12] = 0;
        r[2].ud[0] = 0x42480000;
        f[13] = 0x42480000; // 50
        r[2].ud[0] = 0x41a00000;
        f[14] = 0x41a00000; // 20
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(0x1e1e4c0);
        if (call.callGuest(8, 0x138fb0, 0x1db56cc)) // CCharacter::SetPosition
            return;
    positioned:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1defeb0);
        r[5].ud[0] = 0x3200;
        if (call.callGuest(8, 0x1278a0, 0x1db56e0)) // CDataAlloc2<1>::Alloc
            return;
    allocated:
        w.titleEffectBuffer = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6728));
        r[5].ud[0] = sx(w.titleEffectBuffer);
        r[6].ud[0] = 0x32;
        if (call.callGuest(8, 0x164b20, 0x1db56f8)) // CEffectGroup::Initialize
            return;
    grouped:
        r[4].ud[0] = sx(call.gpRelative(-0x6728));
        if (call.callGuest(8, 0x164ac0, 0x1db5704)) // CEffectGroup::Clear
            return;
    cleared:
        r[4].ud[0] = sx(gpWord(call, -0x746c));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1dddd40);
        r[6] = {};
        if (call.callGuest(8, kGetPackFile, 0x1db571c))
            return;
    lastFile:
        r[4] = r[2];
        r[5].ud[0] = 2;
        r[6] = {};
        if (call.callGuest(8, kLoadMDS2, 0x1db5730))
            return;
    lastLoaded:
        w.titleShadowModel = r[2].uw[0];
        call.close(0x170, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db5420, 0x1db5450, 0x1db5488, 0x1db5494, 0x1db54bc, 0x1db5528, 0x1db5538, 0x1db5550,
                       0x1db5570, 0x1db5584, 0x1db55a4, 0x1db55ac, 0x1db55bc, 0x1db55d4, 0x1db55f4, 0x1db5608,
                       0x1db5628, 0x1db5654, 0x1db5664, 0x1db566c, 0x1db5674, 0x1db568c, 0x1db56a0, 0x1db56cc,
                       0x1db56e0, 0x1db56f8, 0x1db5704, 0x1db571c, 0x1db5730);
    DC_OVERLAY_WAITS(title, 0x1db5420);
    // void DrawShadow(float x, float height, float z): the ambient light (0x1DD6790's colour) darkened by 10 x the
    // height, nothing when that leaves none, at most opAShade; the shadow model at (x, gp - 0x7C20 (0.05), z),
    // turned (gp - 0x7C1C (1.55), atan2f(x, z), 0) and drawn; the ambient back to 0x251C00's.
    DC_OVERLAY_ROUTINE(title, 0x1db7a80, "DrawShadow__Ffff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1db7b0c: goto darkened;
        case 0x1db7b1c: goto angle;
        case 0x1db7b38: goto placed;
        case 0x1db7b50: goto turned;
        case 0x1db7b5c: goto drawn;
        case 0x1db7b6c: goto out;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 8) = f[22];
        word(call, call.sp() + 4) = f[21];
        word(call, call.sp()) = f[20];
        f[22] = f[12];
        f[21] = f[14];
        r[3].ud[0] = 0x1dd0000;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = sx(0x1dd6790);
        bozo::load128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[3]);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
        r[4].ud[0] = sx(call.sp() + 0x2c);
        f[1] = word(call, r[4].uw[0]);
        r[3].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10
        f[0] = bozo::fmul(call.ctx, f[0], f[13]);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0]) = f[1];
        f[0] = 0;
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (bozo::ps2f::le(f[1], f[0]))
            goto out;
        f[0] = w.opAShade;
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (!bozo::ps2f::le(f[1], f[0]))
            word(call, r[4].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dd00, 0x1db7b0c)) // MGSetAmbient
            return;
    darkened:
        f[12] = f[22];
        f[13] = f[21];
        if (call.callGuest(8, 0x11dd40, 0x1db7b1c)) // atan2f
            return;
    angle:
        f[20] = f[0];
        r[4].ud[0] = sx(w.titleShadowModel);
        f[12] = f[22];
        f[13] = gpWord(call, -0x7c20);
        f[14] = f[21];
        if (call.callGuest(8, 0x127e80, 0x1db7b38)) // CFrame::SetPosition
            return;
    placed:
        f[14] = 0;
        r[4].ud[0] = sx(w.titleShadowModel);
        f[12] = gpWord(call, -0x7c1c);
        f[13] = f[20];
        if (call.callGuest(8, 0x128dc0, 0x1db7b50)) // CFrame::SetRotation
            return;
    turned:
        r[4].ud[0] = sx(w.titleShadowModel);
        if (call.callGuest(8, 0x12ed80, 0x1db7b5c)) // MGDraw
            return;
    drawn:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(0x251c00);
        if (call.callGuest(8, 0x12dd00, 0x1db7b6c)) // MGSetAmbient
            return;
    out:
        f[22] = word(call, call.sp() + 8);
        f[21] = word(call, call.sp() + 4);
        f[20] = word(call, call.sp());
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db7a80, 0x1db7b0c, 0x1db7b1c, 0x1db7b38, 0x1db7b50, 0x1db7b5c, 0x1db7b6c);
}
