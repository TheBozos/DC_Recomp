// The "now loading" screen's start: init_now_loading reads its pictures (by the scene: the dungeon's, the town's or the
// 801st, the opening's) and starts the loading animation (VSyncCallBack_Load, which the port hooks); now_loading_off
// skips the next one. The skip and a word it clears left guest RAM for the native world (world.h: nowLoading...); the
// animation's own words stay in guest RAM (VSyncCallBack_Load reads them).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kSprintf = 0x105058, kLoadFile2 = 0x13f3d0, kPictures = 0x1cfb390;
        constexpr uint32_t kFrame = 0xfac0, kDir = 0xfa40, kPath = 0xfa80; // the dir and path at sp + these
    }

    // void now_loading_off(): the next init_now_loading skipped.
    DC_ROUTINE(0x153fb0, "now_loading_off__Fv", leaf, none)
    {
        call.ctx->r[3].ud[0] = 1;
        world().nowLoadingOff = 1;
    }

    // void init_now_loading(int scene): gp - 0x7920 set; a skip (now_loading_off) spent instead. Else the word at
    // gp - 0x7238 cleared; the directory (0x254030's 64 bytes, at sp + 0xFA40) and, with a language (gp - 0x7968
    // above 0), "<0x299BA8 with it>"; the path (0x254070's 64 bytes, at sp + 0xFA80): below 5 "<0x299BB0 dir,
    // scene + 1>", below 100 "<0x299BC0 dir, scene>", else "<0x299BC0 dir, scene - 99>". Scene 801 reads
    // "<0x299BD0 dir>" into the buffer (sp + 0x40, aligned to 64) and loads its two textures (0x299BE0 at 0x1CFB390,
    // 0x299BE8 at 0x1CFB3E0); others, when the path is set, read it there and load its TM2 at 0x1CFB390. A missing
    // file ends it. Then the scene and 20 frames (gp - 0x7220, gp - 0x7234), the two sprites' colours (0x1CFB240,
    // 0x1CFB330: black, alpha 128), the animation's words (gp - 0x7230..-0x7218) reset and VSyncCallBack_Load
    // (0x154320) set as the vblank callback. A VIF1 packet's start (0x120C08, which the port retires: reaching it
    // throws) after the colours is never run (its jump skips it), kept only for the resumes. Setting the callback
    // waits for the VSync callback to be out (MGInitVSyncCallBack): DC_WAITS.
    DC_ROUTINE(0x153fc0, "init_now_loading__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // Which of the two 64-byte copies (a1 to a0, v1 blocks) runs: its back-edge.
        uint32_t copyLoop = 0;
        switch (call.from)
        {
        case 0x154040: copyLoop = 0x154040; goto copy;
        case 0x154080: goto language;
        case 0x154094: copyLoop = 0x154094; goto copy;
        case 0x1540e0: case 0x154118: case 0x154144: goto pathed;
        case 0x154170: goto opening;
        case 0x15418c: goto openingRead;
        case 0x1541b8: goto firstTexture;
        case 0x1541dc: goto loaded;
        case 0x154214: goto sceneRead;
        case 0x154238: goto loaded;
        case 0x1542c8: goto colours;
        case 0x1542f8: goto out;
        default: break;
        }
        call.open(kFrame, saves);
        r[17] = r[4];
        r[3].ud[0] = 1;
        world().loadingEnd = 1;
        r[3].ud[0] = sx(w.nowLoadingOff);
        if (r[3].ud[0] != 0)
        {
            w.nowLoadingOff = 0;
            goto out;
        }
        r[16].ud[0] = sx(call.sp() + 0x40);
        r[3].ud[0] = r[16].ud[0] & 0x3f;
        if (static_cast<int64_t>(r[16].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 0x40);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x40 - r[3].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        }
        w.nowLoadingWord = 0;
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x254030);
        r[4].ud[0] = sx(call.sp() + kDir);
        r[3].ud[0] = 4;
        copyLoop = 0x154040;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (static_cast<int64_t>(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, copyLoop))
                return;
            goto copy;
        }
        if (copyLoop != 0x154094)
        {
            r[6].ud[0] = sx(world().languageCode);
            if (static_cast<int64_t>(r[6].ud[0]) > 0)
            {
                r[4].ud[0] = sx(call.sp() + kDir);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x299ba8);
                if (call.callGuest(8, kSprintf, 0x154080))
                    return;
            }
        language:
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = sx(0x254070);
            r[4].ud[0] = sx(call.sp() + kPath);
            r[3].ud[0] = 4;
            copyLoop = 0x154094;
            goto copy;
        }
        r[1].ud[0] = static_cast<int64_t>(r[17].ud[0]) < 5 ? 1 : 0;
        r[4].ud[0] = sx(call.sp() + kPath);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(call.sp() + kDir);
        if (r[1].ud[0] != 0)
        {
            r[7].ud[0] = sx(r[17].uw[0] + 1);
            r[5].ud[0] = sx(0x299bb0);
            if (call.callGuest(8, kSprintf, 0x1540e0))
                return;
        }
        else
        {
            r[1].ud[0] = static_cast<int64_t>(r[17].ud[0]) < 100 ? 1 : 0;
            r[5].ud[0] = sx(0x299bc0);
            if (r[1].ud[0] != 0)
            {
                r[7] = r[17];
                if (call.callGuest(8, kSprintf, 0x154118))
                    return;
                goto pathed;
            }
            r[7].ud[0] = sx(r[17].uw[0] - 99);
            if (call.callGuest(8, kSprintf, 0x154144))
                return;
        }
    pathed:
        r[3].ud[0] = 0x321;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + kPath);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x299bd0);
            r[6].ud[0] = sx(call.sp() + kDir);
            if (call.callGuest(8, kSprintf, 0x154170))
                return;
        opening:
            r[4].ud[0] = sx(call.sp() + kPath);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x3c);
            r[7] = {};
            if (call.callGuest(8, kLoadFile2, 0x15418c))
                return;
        openingRead:
            if (r[2].ud[0] == 0)
                goto out;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299be0);
            r[5] = r[16];
            r[2].ud[0] = 0x1d00000;
            r[6].ud[0] = sx(kPictures);
            r[7].ud[0] = 0x1a40;
            r[8].ud[0] = 0x2710;
            if (call.callGuest(8, 0x154770, 0x1541b8)) // the texture's load (the port's hook)
                return;
        firstTexture:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299be8);
            r[5] = r[16];
            r[2].ud[0] = 0x1d00000;
            r[6].ud[0] = sx(0x1cfb3e0);
            r[7].ud[0] = 0x1f40;
            r[8].ud[0] = 0x2774;
            if (call.callGuest(8, 0x154770, 0x1541dc))
                return;
        }
        else
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(call.sp() + 0x10000);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, call.sp() + kPath}));
            if (r[3].ud[0] == 0)
                goto out;
            r[4].ud[0] = sx(call.sp() + kPath);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x3c);
            r[7] = {};
            if (call.callGuest(8, kLoadFile2, 0x154214))
                return;
        sceneRead:
            if (r[2].ud[0] == 0)
                goto out;
            r[4] = r[16];
            r[2].ud[0] = 0x1d00000;
            r[5].ud[0] = sx(kPictures);
            r[6].ud[0] = 0x1a40;
            r[7].ud[0] = 0x1f40;
            if (call.callGuest(8, 0x154950, 0x154238)) // the TM2's load (the port's hook)
                return;
        }
    loaded:
        world().loadingTitleNo = r[17].uw[0];
        r[2].ud[0] = 0x14;
        world().loadingStartCount = 0x14;
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(0x1cfb140);
        r[5] = {};
        r[6].ud[0] = 0x280;
        r[7].ud[0] = 0xe0;
        r[8].ud[0] = 2;
        r[9].ud[0] = 0x31;
        r[10].ud[0] = 1;
        r[1].ud[0] = 0x1d00000;
        for (const uint32_t at : {0x1cfb240u, 0x1cfb330u})
        {
            *Ptr<uint8_t>{call.ram, at} = 0;
            *Ptr<uint8_t>{call.ram, at + 1} = 0;
            *Ptr<uint8_t>{call.ram, at + 2} = 0;
            *Ptr<uint8_t>{call.ram, at + 3} = 0x80;
        }
        r[2].ud[0] = 0x80;
        goto colours;
        // Never run (the jump above skips it): a VIF1 packet's start (0x120C08, which the port retires: reaching it
        // throws), kept only for the resumes.
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(0x1cf9200);
        if (call.callGuest(8, 0x120c08, 0x1542c8))
            return;
    colours:
        world().loadingColour = 0;
        r[2].ud[0] = 0x3f800000;
        world().loadingColourStep = 0x3f800000; // 1.0
        world().loadingCount = 0;
        world().loadingLogoCount = 0;
        world().loadingEnd = 0;
        r[2].ud[0] = 1;
        world().loadingVSyncEnd = 1;
        r[2].ud[0] = 0x150000;
        r[4].ud[0] = sx(0x154320);
        if (call.callGuest(8, 0x12c700, 0x1542f8)) // MGInitVSyncCallBack(VSyncCallBack_Load)
            return;
    out:
        call.close(kFrame, saves);
    }
    DC_RESUMES(0x153fc0, 0x154040, 0x154080, 0x154094, 0x1540e0, 0x154118, 0x154144, 0x154170, 0x15418c, 0x1541b8,
               0x1541dc, 0x154214, 0x154238, 0x1542c8, 0x1542f8);
    DC_WAITS(0x153fc0);

    // CActionSeq::Initialize(ACT_SEQ *, int): it calls CActionSeq::ClearSeq.
    DC_ROUTINE(0x154b30, "Initialize__10CActionSeqFP7ACT_SEQi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154b58: goto L154b58;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (call.callGuest(8, 0x154bc0, 0x154b58)) // CActionSeq::ClearSeq
            return;
    L154b58:
        DC_FIELD(CActionSeq, seqPool, call.ram, r[18].uw[0]) = r[17].uw[0];
        DC_FIELD(CActionSeq, seqCount, call.ram, r[18].uw[0]) = r[16].uw[0];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x154b30, 0x154b58);

    // CActionSeq::ClearSeq(): a leaf (no calls).
    DC_ROUTINE(0x154bc0, "ClearSeq__10CActionSeqFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CActionSeq, chara, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, moveTail, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, moveHead, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, moveFrame, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, rotMode, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, rotDone, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, word84, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, rotQueue, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, rotFrame, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, motionTail, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, motionHead, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, animeTail, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, animeHead, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, rotDelay, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, animeFrame, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, motionTrigger, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, animeTrigger, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CActionSeq::GetNextSeq(): a leaf (no calls).
    DC_ROUTINE(0x154c20, "GetNextSeq__10CActionSeqFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x154c30: goto L154c30;
        default: break;
        }
        r[2].ud[0] = sx(DC_FIELD(CActionSeq, seqPool, call.ram, r[4].uw[0]));
        r[5] = {};
        goto L154c50;
    L154c30:
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[3].ud[0] == 0)
        {
            word(call, r[2].uw[0] + 0xc) = 0;
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] + 0x20);
        L154c50:
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc4));
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x154c30))
                    return;
                goto L154c30;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x154c20, 0x154c30);

    // CActionSeq::SyncChara(CCharacter *): it calls CActionSeq::SetPos, CActionSeq::SetRot.
    DC_ROUTINE(0x154c70, "SyncChara__10CActionSeqFP10CCharacter", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154cac: goto L154cac;
        case 0x154cc4: goto L154cc4;
        case 0x154cd4: goto L154cd4;
        case 0x154ce4: goto L154ce4;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        DC_FIELD(CActionSeq, chara, call.ram, r[4].uw[0]) = r[16].uw[0];
        if (r[16].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x154cac))
                return;
        L154cac:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x154cc4))
                return;
        L154cc4:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x154fc0, 0x154cd4)) // CActionSeq::SetPos
                return;
        L154cd4:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1551e0, 0x154ce4)) // CActionSeq::SetRot
                return;
        }
    L154ce4:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x154c70, 0x154cac, 0x154cc4, 0x154cd4, 0x154ce4);

    // CActionSeq::NextMoveSeq(): it calls CActionSeq::GetNextSeq.
    DC_ROUTINE(0x154d00, "NextMoveSeq__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154d18: goto L154d18;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x154c20, 0x154d18)) // CActionSeq::GetNextSeq
            return;
    L154d18:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, moveTail, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                word(call, r[3].uw[0] + 0xc) = r[2].uw[0];
            }
            DC_FIELD(CActionSeq, moveTail, call.ram, r[16].uw[0]) = r[2].uw[0];
            word(call, r[2].uw[0] + 0xc) = 0;
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, moveHead, call.ram, r[16].uw[0]));
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(CActionSeq, moveHead, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x154d00, 0x154d18);

    // CActionSeq::NextMotionSeq(): it calls CActionSeq::GetNextSeq.
    DC_ROUTINE(0x154d70, "NextMotionSeq__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154d88: goto L154d88;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x154c20, 0x154d88)) // CActionSeq::GetNextSeq
            return;
    L154d88:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionTail, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                word(call, r[3].uw[0] + 0xc) = r[2].uw[0];
            }
            DC_FIELD(CActionSeq, motionTail, call.ram, r[16].uw[0]) = r[2].uw[0];
            word(call, r[2].uw[0] + 0xc) = 0;
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[16].uw[0]));
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(CActionSeq, motionHead, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x154d70, 0x154d88);

    // CActionSeq::NextAnimeSeq(): it calls CActionSeq::GetNextSeq.
    DC_ROUTINE(0x154de0, "NextAnimeSeq__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154df8: goto L154df8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x154c20, 0x154df8)) // CActionSeq::GetNextSeq
            return;
    L154df8:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeTail, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                word(call, r[3].uw[0] + 0xc) = r[2].uw[0];
            }
            DC_FIELD(CActionSeq, animeTail, call.ram, r[16].uw[0]) = r[2].uw[0];
            word(call, r[2].uw[0] + 0xc) = 0;
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeHead, call.ram, r[16].uw[0]));
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(CActionSeq, animeHead, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x154de0, 0x154df8);

    // CActionSeq::MoveSeq(float *, int): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_ROUTINE(0x154e50, "MoveSeq__10CActionSeqFPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x154e7c: goto L154e7c;
        case 0x154ea0: goto L154ea0;
        case 0x154eb0: goto L154eb0;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        if (call.callGuest(8, 0x154d00, 0x154e7c)) // CActionSeq::NextMoveSeq
            return;
    L154e7c:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            word(call, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[16].uw[0] + 0x10);
            r[5] = r[18];
            if (call.callGuest(8, 0x121830, 0x154ea0)) // sceVu0CopyVector
                return;
        L154ea0:
            r[4].ud[0] = sx(r[19].uw[0] + 0x30);
            r[5] = r[18];
            if (call.callGuest(8, 0x121830, 0x154eb0)) // sceVu0CopyVector
                return;
        L154eb0:
            word(call, r[16].uw[0] + 0x4) = r[17].uw[0];
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x154e50, 0x154e7c, 0x154ea0, 0x154eb0);

    // CActionSeq::MoveSeq(float *, float): it calls DistVector, fptosi, fptodp, _dpfgt, CActionSeq::MoveSeq.
    DC_ROUTINE(0x154ee0, "MoveSeq__10CActionSeqFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x154f14: goto L154f14;
        case 0x154f24: goto L154f24;
        case 0x154f40: goto L154f40;
        case 0x154f50: goto L154f50;
        case 0x154f70: goto L154f70;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[20] = f[12];
        r[4] = r[17];
        r[5].ud[0] = sx(r[18].uw[0] + 0x30);
        if (call.callGuest(8, 0x123590, 0x154f14)) // DistVector
            return;
    L154f14:
        f[20] = bozo::fdiv(call.ctx, f[0], f[20]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x154f24)) // fptosi
            return;
    L154f24:
        r[16] = r[2];
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x111240, 0x154f40)) // fptodp
            return;
    L154f40:
        r[4] = r[2];
        r[5] = {};
        if (call.callGuest(8, 0x100160, 0x154f50)) // _dpfgt
            return;
    L154f50:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        }
        r[4] = r[18];
        r[5] = r[17];
        r[6] = r[16];
        if (call.callGuest(8, 0x154e50, 0x154f70)) // CActionSeq::MoveSeq
            return;
    L154f70:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x154ee0, 0x154f14, 0x154f24, 0x154f40, 0x154f50, 0x154f70);

    // CActionSeq::MoveSeq(int): it calls CActionSeq::MoveSeq.
    DC_ROUTINE(0x154f90, "MoveSeq__10CActionSeqFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x154fa8: goto L154fa8;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[5];
        r[5].ud[0] = sx(r[4].uw[0] + 0x30);
        if (call.callGuest(8, 0x154e50, 0x154fa8)) // CActionSeq::MoveSeq
            return;
    L154fa8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x154f90, 0x154fa8);

    // VSyncCallBack_Load(int): the loading screen's vblank callback (init_now_loading sets it). The field from the GS
    // CSR (0x12001000, the port's native site), the loading animation's sprites drawn (set2DSprite: the port's native
    // sprites), the buffers swapped; it sets the flag wait_now_loading_vsync spins on (gp - 0x7218). Its VIF1 packet
    // reset (0x120C18, which the port retires) is never run (its jump skips it), kept only for the resumes. It calls
    // sceVif1PkReset, fptosi, set2DSprite, sceVif1PkEnd, sceVif1PkTerminate, sceGsSetHalfOffset, iSyncDCache,
    // sceGsSwapDBuff. The vblank interrupt's callback: like VSyncCallBack, not checked (DC_WAITS).
    DC_ROUTINE(0x154320, "VSyncCallBack_Load__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x154398: goto L154398;
        case 0x1543f0: goto L1543f0;
        case 0x154414: goto L154414;
        case 0x15445c: goto L15445c;
        case 0x154480: goto L154480;
        case 0x1545a0: goto L1545a0;
        case 0x1545c4: goto L1545c4;
        case 0x154678: goto L154678;
        case 0x154688: goto L154688;
        case 0x1546fc: goto L1546fc;
        case 0x154718: goto L154718;
        case 0x15472c: goto L15472c;
        default: break;
        }
        call.open(0x70, saves);
        r[2].ud[0] = sx(world().loadingEnd);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            world().loadingVSyncEnd = r[2].uw[0];
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x12000000;
            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x15434c)) // the port's native site (the GS CSR)
                r[2].ud[0] = dword(call, 0x12001000);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            r[2].ud[0] = r[2].ud[0] & 0xff;
            world().loadingField = r[2].uw[0];
            r[2].ud[0] = sx(world().loadingStartCount);
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(gpWord(call, -0x7438));
                r[5] = {};
                r[6] = {};
                goto L154398;
                if (call.callGuest(8, 0x120c18, 0x154398)) // sceVif1PkReset
                    return;
            L154398:
                r[3].ud[0] = sx(world().loadingTitleNo);
                r[2].ud[0] = 0x321;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L154568;
                r[2].ud[0] = sx(world().loadingLogoCount);
                if (r[2].ud[0] == 0)
                {
                    word(call, call.sp() + 0x20) = 0;
                    word(call, call.sp() + 0x24) = 0;
                    r[6].ud[0] = 0x1c0;
                    word(call, call.sp() + 0x28) = r[6].uw[0];
                    r[3].ud[0] = 0x40;
                    word(call, call.sp() + 0x2c) = r[3].uw[0];
                    r[2].ud[0] = 0x60;
                    word(call, call.sp() + 0x10) = r[2].uw[0];
                    r[2].ud[0] = 0xc0;
                    word(call, call.sp() + 0x14) = r[2].uw[0];
                    word(call, call.sp() + 0x18) = r[6].uw[0];
                    word(call, call.sp() + 0x1c) = r[3].uw[0];
                    f[12] = world().loadingColour;
                    if (call.callGuest(8, 0x1110b0, 0x1543f0)) // fptosi
                        return;
                L1543f0:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[2].ud[0] = 0x1d00000;
                    r[4].ud[0] = 0x1cfb370;
                    r[2].ud[0] = 0x1d00000;
                    r[5].ud[0] = 0x1cfb390;
                    r[6].ud[0] = sx(call.sp() + 0x10);
                    r[7].ud[0] = sx(call.sp() + 0x20);
                    if (call.callGuest(8, 0x15c310, 0x154414)) // set2DSprite
                        return;
                }
            L154414:
                r[3].ud[0] = sx(world().loadingLogoCount);
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    word(call, call.sp() + 0x40) = 0;
                    word(call, call.sp() + 0x44) = 0;
                    r[3].ud[0] = 0x80;
                    word(call, call.sp() + 0x48) = r[3].uw[0];
                    word(call, call.sp() + 0x4c) = r[3].uw[0];
                    r[2].ud[0] = 0x100;
                    word(call, call.sp() + 0x30) = r[2].uw[0];
                    r[2].ud[0] = 0xa0;
                    word(call, call.sp() + 0x34) = r[2].uw[0];
                    word(call, call.sp() + 0x38) = r[3].uw[0];
                    word(call, call.sp() + 0x3c) = r[3].uw[0];
                    f[12] = world().loadingColour;
                    if (call.callGuest(8, 0x1110b0, 0x15445c)) // fptosi
                        return;
                L15445c:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[2].ud[0] = 0x1d00000;
                    r[4].ud[0] = 0x1cfb370;
                    r[2].ud[0] = 0x1d00000;
                    r[5].ud[0] = 0x1cfb3e0;
                    r[6].ud[0] = sx(call.sp() + 0x30);
                    r[7].ud[0] = sx(call.sp() + 0x40);
                    if (call.callGuest(8, 0x15c310, 0x154480)) // set2DSprite
                        return;
                }
            L154480:
                r[2].ud[0] = sx(world().loadingCount);
                if (r[2].ud[0] == 0)
                {
                    f[2] = world().loadingColour;
                    r[2].ud[0] = 0x40000000;
                    f[1] = r[2].uw[0];
                    f[0] = world().loadingColourStep;
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                    world().loadingColour = f[0];
                }
                f[1] = world().loadingColour;
                r[3].ud[0] = 0x43000000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1544e8;
                }
                r[2].ud[0] = 0xdc;
                world().loadingCount = r[2].uw[0];
                world().loadingColour = r[3].uw[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                f[1] = r[2].uw[0];
                f[0] = world().loadingColourStep;
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                world().loadingColourStep = f[0];
            L1544e8:
                f[1] = world().loadingColour;
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L154544;
                }
                r[2].ud[0] = 0x64;
                world().loadingCount = r[2].uw[0];
                world().loadingColour = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                f[1] = r[2].uw[0];
                f[0] = world().loadingColourStep;
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                world().loadingColourStep = f[0];
                r[3].ud[0] = sx(world().loadingLogoCount);
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    world().loadingEnd = r[2].uw[0];
                }
                r[2].ud[0] = sx(world().loadingLogoCount);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                world().loadingLogoCount = r[2].uw[0];
            L154544:
                r[2].ud[0] = sx(world().loadingCount);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                world().loadingCount = r[2].uw[0];
                r[2].ud[0] = sx(world().loadingCount);
                if (sd(r[2].ud[0]) < 0)
                {
                    world().loadingCount = 0;
                    goto L154664;
                L154568:
                    word(call, call.sp() + 0x60) = 0;
                    word(call, call.sp() + 0x64) = 0;
                    r[6].ud[0] = 0x180;
                    word(call, call.sp() + 0x68) = r[6].uw[0];
                    r[3].ud[0] = 0x80;
                    word(call, call.sp() + 0x6c) = r[3].uw[0];
                    word(call, call.sp() + 0x50) = r[3].uw[0];
                    r[2].ud[0] = 0xa0;
                    word(call, call.sp() + 0x54) = r[2].uw[0];
                    word(call, call.sp() + 0x58) = r[6].uw[0];
                    word(call, call.sp() + 0x5c) = r[3].uw[0];
                    f[12] = world().loadingColour;
                    if (call.callGuest(8, 0x1110b0, 0x1545a0)) // fptosi
                        return;
                L1545a0:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[2].ud[0] = 0x1d00000;
                    r[4].ud[0] = 0x1cfb370;
                    r[2].ud[0] = 0x1d00000;
                    r[5].ud[0] = 0x1cfb390;
                    r[6].ud[0] = sx(call.sp() + 0x50);
                    r[7].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x15c310, 0x1545c4)) // set2DSprite
                        return;
                L1545c4:
                    r[2].ud[0] = sx(world().loadingCount);
                    if (r[2].ud[0] == 0)
                    {
                        f[1] = world().loadingColour;
                        f[0] = world().loadingColourStep;
                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                        world().loadingColour = f[0];
                    }
                    f[1] = world().loadingColour;
                    r[3].ud[0] = 0x43000000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L154620;
                    }
                    r[2].ud[0] = 0x78;
                    world().loadingCount = r[2].uw[0];
                    world().loadingColour = r[3].uw[0];
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    f[1] = r[2].uw[0];
                    f[0] = world().loadingColourStep;
                    f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                    world().loadingColourStep = f[0];
                L154620:
                    f[1] = world().loadingColour;
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L154648;
                    }
                    r[2].ud[0] = 1;
                    world().loadingEnd = r[2].uw[0];
                    world().loadingColour = 0;
                L154648:
                    r[2].ud[0] = sx(world().loadingCount);
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    world().loadingCount = r[2].uw[0];
                    r[2].ud[0] = sx(world().loadingCount);
                    if (sd(r[2].ud[0]) < 0)
                    {
                        world().loadingCount = 0;
                    }
                }
            L154664:
                goto L154688;
                r[5] = {};
                if (call.callGuest(8, 0x120de0, 0x154678)) // sceVif1PkEnd
                    return;
            L154678:
                r[2].ud[0] = 0x1d00000;
                r[4].ud[0] = 0x1cfb370;
                if (call.callGuest(8, 0x120c28, 0x154688)) // sceVif1PkTerminate
                    return;
            L154688:
                r[4] = {};
                r[4].ud[0] = sx(gpWord(call, -0x7438));
                r[1].ud[0] = 0x1d00000;
                r[5].ud[0] = 0;
            }
            r[2].ud[0] = sx(world().loadingStartCount);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            world().loadingStartCount = r[2].uw[0];
            r[2].ud[0] = sx(world().loadingStartCount);
            if (sd(r[2].ud[0]) < 0)
            {
                world().loadingStartCount = 0;
            }
            goto L15472c;
            r[2].ud[0] = 0x1d00000;
            r[4].ud[0] = 0x1cfb290;
            goto L1546e8;
            r[2].ud[0] = 0x1d00000;
            r[4].ud[0] = 0x1cfb1a0;
        L1546e8:
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().loadingField));
            r[5].ud[0] = 0x800;
            r[6] = r[5];
            if (call.callGuest(8, 0x113e48, 0x1546fc)) // sceGsSetHalfOffset
                return;
        L1546fc:
            r[2].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cfb140;
            r[2].ud[0] = 0x1d00000;
            r[4].ud[0] = 0x1cfb140;
            r[5].ud[0] = 0x1cfb370;
            if (call.callGuest(8, 0x114c50, 0x154718)) // iSyncDCache
                return;
        L154718:
            r[2].ud[0] = 0x1d00000;
            r[4].ud[0] = 0x1cfb140;
            r[5].ud[0] = sx(gpWord(call, -0x7440));
            if (call.callGuest(8, 0x112ea0, 0x15472c)) // sceGsSwapDBuff
                return;
        L15472c:
            r[2].ud[0] = sx(gpWord(call, -0x7440));
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            r[2].ud[0] = r[2].ud[0] & 0xff;
            gpWord(call, -0x7440) = r[2].uw[0];
            r[4].ud[0] = sx(world().dmaCh2);
            r[5] = {};
            r[6] = {};
            r[2].ud[0] = 1;
            world().loadingVSyncEnd = r[2].uw[0];
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x154320, 0x154398, 0x1543f0, 0x154414, 0x15445c, 0x154480, 0x1545a0, 0x1545c4, 0x154678, 0x154688,
               0x1546fc, 0x154718, 0x15472c);
    DC_WAITS(0x154320);

    // CActionSeq::CActionSeq(): it calls CActionSeq::Initialize.
    DC_ROUTINE(0x154b80, "__ct__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154ba0: goto L154ba0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x154b30, 0x154ba0)) // CActionSeq::Initialize
            return;
    L154ba0:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x154b80, 0x154ba0);

    // LoadTexture(char *, unsigned char *, CTexture *, int, int): it calls SetTextureInfo, sceGsSetDefLoadImage,
    // FlushCache, sceGsExecLoadImage.
    DC_ROUTINE(0x154770, "LoadTexture__FPcPUcP8CTextureii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1547b0: goto L1547b0;
        case 0x154800: goto L154800;
        case 0x15480c: goto L15480c;
        case 0x15481c: goto L15481c;
        case 0x154854: goto L154854;
        case 0x15488c: goto L15488c;
        case 0x154898: goto L154898;
        case 0x1548b8: goto L1548b8;
        default: break;
        }
        call.open(0xb0, saves);
        r[3] = r[4];
        r[2] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[4] = r[19];
        r[5] = r[3];
        r[6] = r[2];
        if (call.callGuest(8, 0x134a90, 0x1547b0)) // SetTextureInfo
            return;
    L1547b0:
        r[16].ud[0] = sx(r[19].uw[0] + 0x28);
        r[5].ud[0] = r[18].ud[0] << 48;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
        r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[19].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[6].ud[0] = r[2].ud[0] << 48;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
        r[2].ud[0] = half(call, r[19].uw[0] + 0x2a);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[7].ud[0] = r[2].ud[0] << 48;
        r[7].ud[0] = static_cast<uint64_t>(sd(r[7].ud[0]) >> 48);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[8] = {};
        r[9] = {};
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, width, call.ram, r[19].uw[0])));
        r[11].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, height, call.ram, r[19].uw[0])));
        if (call.callGuest(8, 0x1132b0, 0x154800)) // sceGsSetDefLoadImage
            return;
    L154800:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x15480c)) // FlushCache
            return;
    L15480c:
        r[5].ud[0] = sx(DC_FIELD(CTexture, pixels, call.ram, r[19].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1135d8, 0x15481c)) // sceGsExecLoadImage
            return;
    L15481c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[19].uw[0])));
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = r[17].ud[0] << 48;
            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = 1;
            r[7] = {};
            r[8] = {};
            r[9] = {};
            r[10].ud[0] = 8;
            r[11].ud[0] = 2;
            if (call.callGuest(8, 0x1132b0, 0x154854)) // sceGsSetDefLoadImage
                return;
        }
    L154854:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[19].uw[0])));
        r[6].ud[0] = 1;
        if (r[2].ud[0] == r[6].ud[0])
        {
            r[5].ud[0] = r[17].ud[0] << 48;
            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[7] = {};
            r[8] = {};
            r[9] = {};
            r[10].ud[0] = 0x10;
            r[11] = r[10];
            if (call.callGuest(8, 0x1132b0, 0x15488c)) // sceGsSetDefLoadImage
                return;
        }
    L15488c:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x154898)) // FlushCache
            return;
    L154898:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[19].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = sx(DC_FIELD(CTexture, palette, call.ram, r[19].uw[0]));
            r[4].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1135d8, 0x1548b8)) // sceGsExecLoadImage
                return;
        }
    L1548b8:
        r[5].ud[0] = half(call, r[16].uw[0]);
        r[4].ud[0] = r[18].ud[0] & 0x3fff;
        r[3].ud[0] = sx(0xffffc000);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        half(call, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, r[16].uw[0] + 0x4);
        r[4].ud[0] = 0 + 0x4;
        r[3].ud[0] = sx(0xfffffffb);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[16].uw[0] + 0x4) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = r[17].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[6].ud[0] = dword(call, r[16].uw[0]);
        r[3].ud[0] = r[3].ud[0] & 0x3fff;
        r[5].ud[0] = r[3].ud[0] << 37;
        r[3].ud[0] = 0xfffffffffff80000ull;
        r[3].ud[0] = r[3].ud[0] | 0x1f;
        r[4].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = 0xffff;
        r[3].ud[0] = r[3].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        r[3].ud[0] = r[6].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        dword(call, r[16].uw[0]) = r[3].ud[0];
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x154770, 0x1547b0, 0x154800, 0x15480c, 0x15481c, 0x154854, 0x15488c, 0x154898, 0x1548b8);
    DC_REPLACED(0x154770);

    // LoadTexture(TM2_head *, CTexture *, int, int): it calls SetTextureInfo, sceGsSetDefLoadImage, FlushCache,
    // sceGsExecLoadImage.
    DC_ROUTINE(0x154950, "LoadTexture__FP8TM2_headP8CTextureii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x154990: goto L154990;
        case 0x1549e0: goto L1549e0;
        case 0x1549ec: goto L1549ec;
        case 0x1549fc: goto L1549fc;
        case 0x154a34: goto L154a34;
        case 0x154a6c: goto L154a6c;
        case 0x154a78: goto L154a78;
        case 0x154a98: goto L154a98;
        default: break;
        }
        call.open(0xb0, saves);
        r[3] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[4] = r[19];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299bf0;
        r[6] = r[3];
        if (call.callGuest(8, 0x134760, 0x154990)) // SetTextureInfo
            return;
    L154990:
        r[16].ud[0] = sx(r[19].uw[0] + 0x28);
        r[5].ud[0] = r[18].ud[0] << 48;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
        r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[19].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[6].ud[0] = r[2].ud[0] << 48;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
        r[2].ud[0] = half(call, r[19].uw[0] + 0x2a);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[7].ud[0] = r[2].ud[0] << 48;
        r[7].ud[0] = static_cast<uint64_t>(sd(r[7].ud[0]) >> 48);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[8] = {};
        r[9] = {};
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, width, call.ram, r[19].uw[0])));
        r[11].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, height, call.ram, r[19].uw[0])));
        if (call.callGuest(8, 0x1132b0, 0x1549e0)) // sceGsSetDefLoadImage
            return;
    L1549e0:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x1549ec)) // FlushCache
            return;
    L1549ec:
        r[5].ud[0] = sx(DC_FIELD(CTexture, pixels, call.ram, r[19].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1135d8, 0x1549fc)) // sceGsExecLoadImage
            return;
    L1549fc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[19].uw[0])));
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = r[17].ud[0] << 48;
            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = 1;
            r[7] = {};
            r[8] = {};
            r[9] = {};
            r[10].ud[0] = 8;
            r[11].ud[0] = 2;
            if (call.callGuest(8, 0x1132b0, 0x154a34)) // sceGsSetDefLoadImage
                return;
        }
    L154a34:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[19].uw[0])));
        r[6].ud[0] = 1;
        if (r[2].ud[0] == r[6].ud[0])
        {
            r[5].ud[0] = r[17].ud[0] << 48;
            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[7] = {};
            r[8] = {};
            r[9] = {};
            r[10].ud[0] = 0x10;
            r[11] = r[10];
            if (call.callGuest(8, 0x1132b0, 0x154a6c)) // sceGsSetDefLoadImage
                return;
        }
    L154a6c:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x154a78)) // FlushCache
            return;
    L154a78:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[19].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = sx(DC_FIELD(CTexture, palette, call.ram, r[19].uw[0]));
            r[4].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1135d8, 0x154a98)) // sceGsExecLoadImage
                return;
        }
    L154a98:
        r[5].ud[0] = half(call, r[16].uw[0]);
        r[4].ud[0] = r[18].ud[0] & 0x3fff;
        r[3].ud[0] = sx(0xffffc000);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        half(call, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, r[16].uw[0] + 0x4);
        r[4].ud[0] = 0 + 0x4;
        r[3].ud[0] = sx(0xfffffffb);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[16].uw[0] + 0x4) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = r[17].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[6].ud[0] = dword(call, r[16].uw[0]);
        r[3].ud[0] = r[3].ud[0] & 0x3fff;
        r[5].ud[0] = r[3].ud[0] << 37;
        r[3].ud[0] = 0xfffffffffff80000ull;
        r[3].ud[0] = r[3].ud[0] | 0x1f;
        r[4].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = 0xffff;
        r[3].ud[0] = r[3].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        r[3].ud[0] = r[6].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        dword(call, r[16].uw[0]) = r[3].ud[0];
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x154950, 0x154990, 0x1549e0, 0x1549ec, 0x1549fc, 0x154a34, 0x154a6c, 0x154a78, 0x154a98);
    DC_REPLACED(0x154950);
}
