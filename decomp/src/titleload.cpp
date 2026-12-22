// The title overlay's data load for its opening (LoadData at 0x1DB5420): the four dancers' packs, the two set
// models, the dancers' places, a model, the effect group with its buffer and the shadow model; and the shadow's draw
// (DrawShadow). The effect buffer and the shadow model left guest RAM for the native world (world.h:
// titleEffectBuffer, titleShadowModel); the group itself (gp - 0x6728) stays, its address is taken.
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
    DC_OVERLAY_FUNCTION(title, 0x1db7a80, "DrawShadow__Ffff", void, DrawShadow, (Float x, Float height, Float z))
    {
        Frame<0x30> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1dd6790);
        int n = frame + 0x2c;
        Float f = asFloat(*Pointer<uint32_t>(n)) - 10.0f * height;
        *Pointer<uint32_t>(n) = f.bits;
        if (f > 0.0f)
        {
            Float opAShade = asFloat(w.opAShade);
            if (f > opAShade)
                *Pointer<uint32_t>(n) = opAShade.bits;
            MGSetAmbient(frame + 0x20);
            Float atan2f2 = atan2f(x, z);
            CFrame_SetPosition2(w.titleShadowModel, x, asFloat(*Pointer<uint32_t>(0x2a1bd0)), z);
            CFrame_SetRotation(w.titleShadowModel, asFloat(*Pointer<uint32_t>(0x2a1bd4)), atan2f2, 0.0f);
            MGDraw(w.titleShadowModel);
            MGSetAmbient(2432000);
        }
    }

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
    DC_OVERLAY_FUNCTION(title, 0x1dd1760, "InitProcTitle__Fv", void, InitProcTitle, ())
    {
        Frame<0x50> frame;
        int i = 0x1ddba70;
        int i2 = frame + 0x10;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        *Pointer<uint32_t>(frame + 0x34) = GetPackFile2(world().readBuffer, 0x1de0bc8, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x10);
    }

    // ShisaiShadow(): it calls CTextureManager::ReloadTexture, CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db79b0, "ShisaiShadow__Fv", void, ShisaiShadow, ())
    {
        Frame<0x80> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 6);
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 2).rootFrame, 0x1dddf40), frame + 0x40);
        int n = frame + 0x70;
        int n2 = frame + 0x74;
        int n3 = frame + 0x78;
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 2).rootFrame, 0x1dddf48), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
    }

    // DrawProcI(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // sceVu0CopyMatrix, MGSetPLight, CTextureManager::GetTexture, MGBeginDrawShadow and others.
    DC_OVERLAY_FUNCTION(title, 0x1dd14c0, "DrawProcI__Fv", int, DrawProcI, ())
    {
        Frame<0xb0> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        if (titleScript().step == 18)
            CMap_Draw(0x1e1af40);
        if (titleScript().actors[1].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[1]));
            CCharacter_Step(0x1df1090);
            CCharacter_Draw(0x1df1090);
        }
        if (titleScript().actors[2].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[2]));
            CCharacter_Step(0x1df2240);
            CCharacter_Draw(0x1df2240);
        }
        if (titleScript().actors[0].on)
        {
            sceVu0CopyMatrix(frame + 0x20, 0x251b80);
            sceVu0CopyMatrix(frame + 0x60, 0x251bc0);
            titleLightMatrix().m10 = *Pointer<uint32_t>(0x2a19c0);
            MGSetPLight(0x251b80, 0x251bc0);
            CTextureManager_ReloadTexture(0x1c75870, 0, 23);
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
            MGBeginDrawShadow(int(texture2->tex0));
            CCharacter_ShadowStep(0x1defee0);
            CCharacter_DrawShadow(0x1defee0);
            MGEndDrawShadow(52);
            sceVu0CopyMatrix(0x251b80, frame + 0x20);
            sceVu0CopyMatrix(0x251bc0, frame + 0x60);
            MGSetPLight(0x251b80, 0x251bc0);
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[0]));
            CCharacter_Step(0x1defee0);
            CCharacter_ClothStep(0x1defee0, 0);
            CCharacter_Draw(0x1defee0);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int n = frame + 0xa8;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a22c8);
        return DepthOfField(n, 2, 32, 0);
    }
}
