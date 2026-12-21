// The title overlay's data load for its opening (LoadData at 0x1DB5420): the four dancers' packs, the two set
// models, the dancers' places, a model, the effect group with its buffer and the shadow model; and the shadow's draw
// (DrawShadow). The effect buffer and the shadow model left guest RAM for the native world (world.h:
// titleEffectBuffer, titleShadowModel); the group itself (gp - 0x6728) stays, its address is taken.
#include "dc/decomp/ps2float.h"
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kWaitLoading = 0x153f70, kFrameAttr = 0x127d40, kSetAttr = 0x128b50,
                           kInitialize = 0x1399d0, kGetPackFile = 0x13f720, kLoadMDS = 0x1262b0, kLoadMDS2 = 0x1274a0,
                           kModels = 0x1defe40;
        void copy16(const Call &call, uint32_t from, uint32_t to)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(from);
            r[3].ud[0] = sx(to);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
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
        for (;;)
        {
        dancer:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleLoadDataFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x30));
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
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, kSetAttr, 0x1db54bc)) // CFrame::SetAttr
                return;
        dancerSet:
            r[3].ud[0] = 0x41200000;
            DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1df01d0 + r[17].uw[0]) = 0x41200000; // 10
            f[0] = gpWord(call, -0x7f00);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, 0x1df01d8 + r[17].uw[0]) = f[0];
            DC_MEMBER(CCharacter, stepMotion, call.ram, 0x1df01e4 + r[17].uw[0]) = 0;
            r[2].ud[0] = sx(0x1df01e8 + r[17].uw[0]);
            DC_MEMBER(CCharacter, lastMotion, call.ram, r[2].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        dancerTest:
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db5450))
                return;
        }
        r[2].ud[0] = 0x42e60000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = 0x42e60000; // 115
    setWait:
        if (call.callGuest(8, kWaitLoading, set == 0 ? 0x1db5528 : 0x1db55ac))
            return;
    setWaited:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(kSets[set].chara);
        if (call.callGuest(8, kInitialize, kSets[set].initialized)) // CCharacter::Initialize
            return;
    setInitialized:
        r[4].ud[0] = sx(world().readBuffer);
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
        r[4].ud[0] = sx(opChara(call.ram, 7).rootFrame);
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
        r[4].ud[0] = sx(world().readBuffer);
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
        titleCloudSky(call.ram).rootFrame = r[2].uw[0];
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
        r[4].ud[0] = sx(world().readBuffer);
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
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[22] = f[12];
        f[21] = f[14];
        r[3].ud[0] = 0x1dd0000;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = sx(0x1dd6790);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[4].ud[0] = sx(call.sp() + 0x2c);
        r[3].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10
        f[1] = bozo::fsub(call.ctx, word(call, r[4].uw[0]), bozo::fmul(call.ctx, f[0], f[13]));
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
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db7a80, 0x1db7b0c, 0x1db7b1c, 0x1db7b38, 0x1db7b50, 0x1db7b5c, 0x1db7b6c);

    // void DataLoad(): the title's data read.
    DC_OVERLAY_ROUTINE(title, 0x1dcb2b0, "DataLoad__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dcb2d4: goto L1dcb2d4;
        case 0x1dcb2cc: goto L1dcb2cc;
        case 0x1dcb30c: goto L1dcb30c;
        case 0x1dcb32c: goto L1dcb32c;
        case 0x1dcb34c: goto L1dcb34c;
        case 0x1dcb36c: goto L1dcb36c;
        case 0x1dcb38c: goto L1dcb38c;
        case 0x1dcb3ac: goto L1dcb3ac;
        case 0x1dcb3cc: goto L1dcb3cc;
        case 0x1dcb3ec: goto L1dcb3ec;
        case 0x1dcb40c: goto L1dcb40c;
        case 0x1dcb42c: goto L1dcb42c;
        case 0x1dcb324: goto L1dcb324;
        case 0x1dcb344: goto L1dcb344;
        case 0x1dcb364: goto L1dcb364;
        case 0x1dcb384: goto L1dcb384;
        case 0x1dcb3a4: goto L1dcb3a4;
        case 0x1dcb3c4: goto L1dcb3c4;
        case 0x1dcb3e4: goto L1dcb3e4;
        case 0x1dcb404: goto L1dcb404;
        case 0x1dcb424: goto L1dcb424;
        case 0x1dcb444: goto L1dcb444;
        case 0x1dcb468: goto L1dcb468;
        case 0x1dcb460: goto L1dcb460;
        case 0x1dcb478: goto L1dcb478;
        case 0x1dcb4a8: goto L1dcb4a8;
        case 0x1dcb4b8: goto L1dcb4b8;
        case 0x1dcb4c8: goto L1dcb4c8;
        case 0x1dcb4d8: goto L1dcb4d8;
        case 0x1dcb4e8: goto L1dcb4e8;
        case 0x1dcb4f8: goto L1dcb4f8;
        case 0x1dcb508: goto L1dcb508;
        case 0x1dcb518: goto L1dcb518;
        case 0x1dcb528: goto L1dcb528;
        case 0x1dcb538: goto L1dcb538;
        case 0x1dcb4b0: goto L1dcb4b0;
        case 0x1dcb4c0: goto L1dcb4c0;
        case 0x1dcb4d0: goto L1dcb4d0;
        case 0x1dcb4e0: goto L1dcb4e0;
        case 0x1dcb4f0: goto L1dcb4f0;
        case 0x1dcb500: goto L1dcb500;
        case 0x1dcb510: goto L1dcb510;
        case 0x1dcb520: goto L1dcb520;
        case 0x1dcb530: goto L1dcb530;
        case 0x1dcb540: goto L1dcb540;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(titleScript(call.ram).dataLoad);
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[3].ud[0])
        {
            for (;;)
            {
            L1dcb2cc:
                if (call.callGuest(8, 0x13ee30, 0x1dcb2d4)) // ReadBGSync
                    return;
            L1dcb2d4:
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dcb2cc))
                    return;
            }
        }
        r[1].ud[0] = 0x1e30000;
        r[5].ud[0] = sx(titleScript(call.ram).dataLoad);
        r[1].ud[0] = r[5].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de0110;
            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dcb30c: goto L1dcb30c;
                case 0x1dcb32c: goto L1dcb32c;
                case 0x1dcb34c: goto L1dcb34c;
                case 0x1dcb36c: goto L1dcb36c;
                case 0x1dcb38c: goto L1dcb38c;
                case 0x1dcb3ac: goto L1dcb3ac;
                case 0x1dcb3cc: goto L1dcb3cc;
                case 0x1dcb3ec: goto L1dcb3ec;
                case 0x1dcb40c: goto L1dcb40c;
                case 0x1dcb42c: goto L1dcb42c;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dcb30c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1ddffb0;
            r[6] = {};
            if (call.callGuest(8, 0x13f360, 0x1dcb324)) // LoadFile
                return;
        L1dcb324:
            goto L1dcb444;
        L1dcb32c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1ddffd0;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb344)) // LoadFileBG
                return;
        L1dcb344:
            goto L1dcb444;
        L1dcb34c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1ddfff0;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb364)) // LoadFileBG
                return;
        L1dcb364:
            goto L1dcb444;
        L1dcb36c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de0010;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb384)) // LoadFileBG
                return;
        L1dcb384:
            goto L1dcb444;
        L1dcb38c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de0030;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb3a4)) // LoadFileBG
                return;
        L1dcb3a4:
            goto L1dcb444;
        L1dcb3ac:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de0050;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb3c4)) // LoadFileBG
                return;
        L1dcb3c4:
            goto L1dcb444;
        L1dcb3cc:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de0070;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb3e4)) // LoadFileBG
                return;
        L1dcb3e4:
            goto L1dcb444;
        L1dcb3ec:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de0090;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb404)) // LoadFileBG
                return;
        L1dcb404:
            goto L1dcb444;
        L1dcb40c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de00b0;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb424)) // LoadFileBG
                return;
        L1dcb424:
            goto L1dcb444;
        L1dcb42c:
            r[5].ud[0] = sx(w.readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de00d0;
            r[6] = {};
            if (call.callGuest(8, 0x13eab0, 0x1dcb444)) // LoadFileBG
                return;
        }
    L1dcb444:
        r[4].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1e30000;
        titleScript(call.ram).dataLoad = r[4].uw[0];
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).initAct);
        if (r[3].ud[0] != r[4].ud[0])
        {
            for (;;)
            {
            L1dcb460:
                if (call.callGuest(8, 0x13ee30, 0x1dcb468)) // ReadBGSync
                    return;
            L1dcb468:
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dcb460))
                    return;
            }
            if (call.callGuest(8, 0x13ecc0, 0x1dcb478)) // StartReadBG
                return;
        }
    L1dcb478:
        r[1].ud[0] = 0x1e30000;
        r[5].ud[0] = sx(titleScript(call.ram).initAct);
        r[1].ud[0] = r[5].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1de00e0;
            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dcb4a8: goto L1dcb4a8;
                case 0x1dcb4b8: goto L1dcb4b8;
                case 0x1dcb4c8: goto L1dcb4c8;
                case 0x1dcb4d8: goto L1dcb4d8;
                case 0x1dcb4e8: goto L1dcb4e8;
                case 0x1dcb4f8: goto L1dcb4f8;
                case 0x1dcb508: goto L1dcb508;
                case 0x1dcb518: goto L1dcb518;
                case 0x1dcb528: goto L1dcb528;
                case 0x1dcb538: goto L1dcb538;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dcb4a8:
            if (call.callGuest(8, 0x1dcb560, 0x1dcb4b0)) // InitProcA
                return;
        L1dcb4b0:
            goto L1dcb540;
        L1dcb4b8:
            if (call.callGuest(8, 0x1dcc570, 0x1dcb4c0)) // InitProcB
                return;
        L1dcb4c0:
            goto L1dcb540;
        L1dcb4c8:
            if (call.callGuest(8, 0x1dcd460, 0x1dcb4d0)) // InitProcC
                return;
        L1dcb4d0:
            goto L1dcb540;
        L1dcb4d8:
            if (call.callGuest(8, 0x1dcde60, 0x1dcb4e0)) // InitProcD
                return;
        L1dcb4e0:
            goto L1dcb540;
        L1dcb4e8:
            if (call.callGuest(8, 0x1dce6a0, 0x1dcb4f0)) // InitProcE
                return;
        L1dcb4f0:
            goto L1dcb540;
        L1dcb4f8:
            if (call.callGuest(8, 0x1dcee10, 0x1dcb500)) // InitProcF
                return;
        L1dcb500:
            goto L1dcb540;
        L1dcb508:
            if (call.callGuest(8, 0x1dcf720, 0x1dcb510)) // InitProcG
                return;
        L1dcb510:
            goto L1dcb540;
        L1dcb518:
            if (call.callGuest(8, 0x1dcfef0, 0x1dcb520)) // InitProcH
                return;
        L1dcb520:
            goto L1dcb540;
        L1dcb528:
            if (call.callGuest(8, 0x1dd0ca0, 0x1dcb530)) // InitProcI
                return;
        L1dcb530:
            goto L1dcb540;
        L1dcb538:
            if (call.callGuest(8, 0x1dd1760, 0x1dcb540)) // InitProcTitle
                return;
        }
    L1dcb540:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1e30000;
        titleScript(call.ram).initAct = r[3].uw[0];
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcb2b0, 0x1dcb2d4, 0x1dcb2cc, 0x1dcb30c, 0x1dcb32c, 0x1dcb34c, 0x1dcb36c, 0x1dcb38c,
                              0x1dcb3ac, 0x1dcb3cc, 0x1dcb3ec, 0x1dcb40c, 0x1dcb42c, 0x1dcb324, 0x1dcb344, 0x1dcb364,
                              0x1dcb384, 0x1dcb3a4, 0x1dcb3c4, 0x1dcb3e4, 0x1dcb404, 0x1dcb424, 0x1dcb444, 0x1dcb468,
                              0x1dcb460, 0x1dcb478, 0x1dcb4a8, 0x1dcb4b8, 0x1dcb4c8, 0x1dcb4d8, 0x1dcb4e8, 0x1dcb4f8,
                              0x1dcb508, 0x1dcb518, 0x1dcb528, 0x1dcb538, 0x1dcb4b0, 0x1dcb4c0, 0x1dcb4d0, 0x1dcb4e0,
                              0x1dcb4f0, 0x1dcb500, 0x1dcb510, 0x1dcb520, 0x1dcb530, 0x1dcb540);
    DC_OVERLAY_WAITS(title, 0x1dcb2b0);

    // void InitProcTitle(): the title's process set up.
    DC_OVERLAY_ROUTINE(title, 0x1dd1760, "InitProcTitle__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dd1778: goto L1dd1778;
        case 0x1dd17bc: goto L1dd17bc;
        case 0x1dd17d4: goto L1dd17d4;
        case 0x1dd17ec: goto L1dd17ec;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddba70;
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[3].ud[0] = 3;
        for (;;)
        {
        L1dd1778:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd1778))
                return;
        }
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[2] = word(call, r[5].uw[0] + 0x8);
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[2];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0bc8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd17bc)) // GetPackFile
            return;
    L1dd17bc:
        word(call, call.sp() + 0x34) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dd17d4)) // CTextureManager::Initialize
            return;
    L1dd17d4:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x133f20, 0x1dd17ec)) // CTextureManager::LoadTextureBlock
            return;
    L1dd17ec:
    out:
        call.close(0x50, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd1760, 0x1dd1778, 0x1dd17bc, 0x1dd17d4, 0x1dd17ec);

    // ShisaiShadow(): it calls CTextureManager::ReloadTexture, CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_ROUTINE(title, 0x1db79b0, "ShisaiShadow__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db79dc: goto L1db79dc;
        case 0x1db79f4: goto L1db79f4;
        case 0x1db7a04: goto L1db7a04;
        case 0x1db7a24: goto L1db7a24;
        case 0x1db7a3c: goto L1db7a3c;
        case 0x1db7a4c: goto L1db7a4c;
        case 0x1db7a60: goto L1db7a60;
        default: break;
        }
        call.open(0x80, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 6;
        if (call.callGuest(8, 0x133070, 0x1db79dc)) // CTextureManager::ReloadTexture
            return;
    L1db79dc:
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 2).rootFrame);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddf40;
        if (call.callGuest(8, 0x128700, 0x1db79f4)) // CFrame::SearchFrame
            return;
    L1db79f4:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1281b0, 0x1db7a04)) // CFrame::GetLWMatrix
            return;
    L1db7a04:
        r[18].ud[0] = sx(call.sp() + 0x70);
        f[12] = word(call, r[18].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0x74);
        f[13] = word(call, r[17].uw[0]);
        r[16].ud[0] = sx(call.sp() + 0x78);
        f[14] = word(call, r[16].uw[0]);
        if (call.callGuest(8, 0x1db7a80, 0x1db7a24)) // DrawShadow
            return;
    L1db7a24:
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 2).rootFrame);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddf48;
        if (call.callGuest(8, 0x128700, 0x1db7a3c)) // CFrame::SearchFrame
            return;
    L1db7a3c:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1281b0, 0x1db7a4c)) // CFrame::GetLWMatrix
            return;
    L1db7a4c:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        if (call.callGuest(8, 0x1db7a80, 0x1db7a60)) // DrawShadow
            return;
    L1db7a60:
    out:
        call.close(0x80, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db79b0, 0x1db79dc, 0x1db79f4, 0x1db7a04, 0x1db7a24, 0x1db7a3c, 0x1db7a4c, 0x1db7a60);

    // DrawProcI(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // sceVu0CopyMatrix, MGSetPLight, CTextureManager::GetTexture, MGBeginDrawShadow and others.
    DC_OVERLAY_ROUTINE(title, 0x1dd14c0, "DrawProcI__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1dd14e0: goto L1dd14e0;
        case 0x1dd14f0: goto L1dd14f0;
        case 0x1dd1500: goto L1dd1500;
        case 0x1dd1524: goto L1dd1524;
        case 0x1dd1550: goto L1dd1550;
        case 0x1dd1560: goto L1dd1560;
        case 0x1dd1570: goto L1dd1570;
        case 0x1dd159c: goto L1dd159c;
        case 0x1dd15ac: goto L1dd15ac;
        case 0x1dd15bc: goto L1dd15bc;
        case 0x1dd15e0: goto L1dd15e0;
        case 0x1dd15f4: goto L1dd15f4;
        case 0x1dd1618: goto L1dd1618;
        case 0x1dd1630: goto L1dd1630;
        case 0x1dd164c: goto L1dd164c;
        case 0x1dd1658: goto L1dd1658;
        case 0x1dd1668: goto L1dd1668;
        case 0x1dd1678: goto L1dd1678;
        case 0x1dd1684: goto L1dd1684;
        case 0x1dd1698: goto L1dd1698;
        case 0x1dd16ac: goto L1dd16ac;
        case 0x1dd16c4: goto L1dd16c4;
        case 0x1dd16e0: goto L1dd16e0;
        case 0x1dd16f0: goto L1dd16f0;
        case 0x1dd1704: goto L1dd1704;
        case 0x1dd1714: goto L1dd1714;
        case 0x1dd172c: goto L1dd172c;
        case 0x1dd174c: goto L1dd174c;
        default: break;
        }
        call.open(0xb0, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dd14e0)) // CTextureManager::ReloadTexture
            return;
    L1dd14e0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dd14f0)) // CMap::Draw
            return;
    L1dd14f0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1dd1500)) // CMap::Draw
            return;
    L1dd1500:
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).step);
        r[2].ud[0] = 0x12;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1e20000;
            r[4].ud[0] = 0x1e1af40;
            if (call.callGuest(8, 0x1439c0, 0x1dd1524)) // CMap::Draw
                return;
        }
    L1dd1524:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = titleScript(call.ram).actors[1].on;
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1e40000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(titleCharaTex(call.ram).texSlot[1]));
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1dd1550)) // CTextureManager::ReloadTexture
                return;
        L1dd1550:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df1090;
            if (call.callGuest(8, 0x138530, 0x1dd1560)) // CCharacter::Step
                return;
        L1dd1560:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df1090;
            if (call.callGuest(8, 0x139310, 0x1dd1570)) // CCharacter::Draw
                return;
        }
    L1dd1570:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = titleScript(call.ram).actors[2].on;
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1e40000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(titleCharaTex(call.ram).texSlot[2]));
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1dd159c)) // CTextureManager::ReloadTexture
                return;
        L1dd159c:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df2240;
            if (call.callGuest(8, 0x138530, 0x1dd15ac)) // CCharacter::Step
                return;
        L1dd15ac:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df2240;
            if (call.callGuest(8, 0x139310, 0x1dd15bc)) // CCharacter::Draw
                return;
        }
    L1dd15bc:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = titleScript(call.ram).actors[0].on;
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = 0x251b80;
            if (call.callGuest(8, 0x121840, 0x1dd15e0)) // sceVu0CopyMatrix
                return;
        L1dd15e0:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = 0x251bc0;
            if (call.callGuest(8, 0x121840, 0x1dd15f4)) // sceVu0CopyMatrix
                return;
        L1dd15f4:
            f[0] = gpWord(call, -0x7e30);
            r[1].ud[0] = 0x250000;
            titleLightMatrix(call.ram).m10 = f[0];
            r[2].ud[0] = 0x250000;
            r[4].ud[0] = 0x251b80;
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = 0x251bc0;
            if (call.callGuest(8, 0x12dc20, 0x1dd1618)) // MGSetPLight
                return;
        L1dd1618:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 0x17;
            if (call.callGuest(8, 0x133070, 0x1dd1630)) // CTextureManager::ReloadTexture
                return;
        L1dd1630:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1de0488;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dd164c)) // CTextureManager::GetTexture
                return;
        L1dd164c:
            r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
            if (call.callGuest(8, 0x1308a0, 0x1dd1658)) // MGBeginDrawShadow
                return;
        L1dd1658:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1defee0;
            if (call.callGuest(8, 0x138c90, 0x1dd1668)) // CCharacter::ShadowStep
                return;
        L1dd1668:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1defee0;
            if (call.callGuest(8, 0x139700, 0x1dd1678)) // CCharacter::DrawShadow
                return;
        L1dd1678:
            r[4].ud[0] = 0x34;
            if (call.callGuest(8, 0x130b30, 0x1dd1684)) // MGEndDrawShadow
                return;
        L1dd1684:
            r[2].ud[0] = 0x250000;
            r[4].ud[0] = 0x251b80;
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x121840, 0x1dd1698)) // sceVu0CopyMatrix
                return;
        L1dd1698:
            r[2].ud[0] = 0x250000;
            r[4].ud[0] = 0x251bc0;
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x121840, 0x1dd16ac)) // sceVu0CopyMatrix
                return;
        L1dd16ac:
            r[2].ud[0] = 0x250000;
            r[4].ud[0] = 0x251b80;
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = 0x251bc0;
            if (call.callGuest(8, 0x12dc20, 0x1dd16c4)) // MGSetPLight
                return;
        L1dd16c4:
            r[1].ud[0] = 0x1e40000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(titleCharaTex(call.ram).texSlot[0]));
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1dd16e0)) // CTextureManager::ReloadTexture
                return;
        L1dd16e0:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1defee0;
            if (call.callGuest(8, 0x138530, 0x1dd16f0)) // CCharacter::Step
                return;
        L1dd16f0:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1defee0;
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x1dd1704)) // CCharacter::ClothStep
                return;
        L1dd1704:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1defee0;
            if (call.callGuest(8, 0x139310, 0x1dd1714)) // CCharacter::Draw
                return;
        }
    L1dd1714:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dd172c)) // CTextureManager::ReloadTexture
            return;
    L1dd172c:
        r[4].ud[0] = sx(call.sp() + 0xa8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7528));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dd174c)) // DepthOfField
            return;
    L1dd174c:
    out:
        call.close(0xb0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd14c0, 0x1dd14e0, 0x1dd14f0, 0x1dd1500, 0x1dd1524, 0x1dd1550, 0x1dd1560, 0x1dd1570,
                              0x1dd159c, 0x1dd15ac, 0x1dd15bc, 0x1dd15e0, 0x1dd15f4, 0x1dd1618, 0x1dd1630, 0x1dd164c,
                              0x1dd1658, 0x1dd1668, 0x1dd1678, 0x1dd1684, 0x1dd1698, 0x1dd16ac, 0x1dd16c4, 0x1dd16e0,
                              0x1dd16f0, 0x1dd1704, 0x1dd1714, 0x1dd172c, 0x1dd174c);
}
