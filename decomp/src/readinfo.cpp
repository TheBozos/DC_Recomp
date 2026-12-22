// A character's info file (its pack's script): ReadInfo reads it command by command (SearchCommand, GetArg) through
// its table of 19 (0x250F60: each a name and its 16 argument kinds; the handlers at 0x251470), and the handlers build
// the character: its model and shadow model (LoadMDSFile), each motion's animation data and keys, its cloths
// (InitCloth), its body size, foot sounds and events, the textures' names and block, the texture animations. What
// they share (the character, its pack, the allocators, the motion being read, its keys, the name lists' counts, the
// file) left guest RAM for the native world (world.h: info...), so ReadInfo and every handler that touches it are here,
// written register by register and resumable at each of their calls. The name lists themselves (0x1C7AE70.., four
// lists of eight 16-byte names, and the four texture names at 0x1C7B0B0) stay in guest RAM: LoadMDSFile is handed them.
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
        constexpr uint32_t kGetPackFile = 0x13f720, kPrintf = 0x104698, kMemset = 0x103568, kMemcpy = 0x1033b0,
                           kStrcpy = 0x105568, kAlloc = 0x1278a0, kLoadMDSFile = 0x1262b0,
                           kCreateAnimeDataEX = 0x149090, kAnimeDataInit = 0x149300;
        // The name lists LoadMDSFile is handed (8 names of 16 bytes each): the model's MDT and double-buffer
        // names, the shadow's; and the character's four textures.
        constexpr uint32_t kMdtNames = 0x1c7ae70, kDbuffNames = 0x1c7af00, kShadowMdtNames = 0x1c7af90,
                           kShadowDbuffNames = 0x1c7b020, kTextures = 0x1c7b0b0;
        constexpr uint32_t kNoFile = 0x299048; // "%s not found" (the pack has no such file)

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint64_t v) { return static_cast<int32_t>(static_cast<uint32_t>(v)); }

        // void CommandALLOC_...(void **args): the next of eight names in a list (the count in the world), copied
        // from the argument (strcpy).
        void allocName(const Call &call, int32_t World::*count, uint32_t names, uint32_t site)
        {
            auto &r = call.ctx->r;
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
            if (call.from == site)
                goto out;
            call.open(0x10, saves);
            r[3].ud[0] = get(world().*count);
            r[1].ud[0] = sd(r[3].ud[0]) < 8 ? 1u : 0u;
            if (r[1].ud[0] == 0)
                goto out;
            world().*count = as(sx(r[3].uw[0] + 1));
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[2].ud[0] = sx(names + r[3].uw[0]);
            r[5].ud[0] = sx(word(call, r[4].uw[0]));
            r[4] = r[2];
            if (call.callGuest(8, kStrcpy, site))
                return;
        out:
            call.close(0x10, saves);
        }
    }

    // void ReadInfo(CCharacter *chara, uint *pack, char *name, CDataAlloc2<1> *alloc, CDataAlloc2<1> *motionAlloc,
    // CDataAlloc2<1> *c, int textureBlock, CDataAlloc2<1> *d, int flags, int keepTextures): the info file `name` of
    // the pack read into the character. Every shared word starts afresh (the arguments, the counts 0, the name lists
    // and textures emptied); a missing file is printed. The file is preprocessed (PreProcess, SkipSpace), then each
    // command's arguments are read (GetArg, into 16 buffers of 256 bytes at sp + 0x20, their pointers at sp + 0x1020)
    // and its handler called; an unknown command is skipped, bad arguments printed. s0 name; the input at sp + 0x1068,
    // the file's size at sp + 0x1078, the command's index at sp + 0x107C.
    DC_ROUTINE(0x139d10, "ReadInfo__FP10CCharacterPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>iP14CDataAlloc2<1>ii",
               calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x139db0: goto clear;
        case 0x139df4: goto found;
        case 0x139e10: goto done;
        case 0x139e4c: goto preprocessed;
        case 0x139e58: goto skipped;
        case 0x139e64: goto buffer;
        case 0x139e94: goto command;
        case 0x139ed8: goto read;
        case 0x139f18: goto handle;
        case 0x139f3c: goto next;
        case 0x139f4c: goto searched;
        default: break;
        }
        call.open(0x1080, saves);
        r[16] = r[6];
        r[3].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x1080));
        w.infoFlags = as(r[3].ud[0]);
        w.infoAlloc = as(r[7].ud[0]);
        w.infoMotionAlloc = as(r[8].ud[0]);
        w.infoAllocC = as(r[9].ud[0]);
        w.infoAllocD = as(r[11].ud[0]);
        w.infoChara = as(r[4].ud[0]);
        w.infoPack = as(r[5].ud[0]);
        w.infoVertexAnime = 0;
        w.infoShadowVertexAnime = 0;
        w.infoKeyLast = 0;
        w.infoKeyStart = 0;
        w.infoKeyCount = 0;
        w.infoKeys = 0;
        w.infoClothCount = 0;
        w.infoMotion = 0;
        w.infoShadowMotion = 0;
        w.infoTextureBlock = as(r[10].ud[0]);
        r[1].ud[0] = 0x1c80000;
        for (const uint32_t names : {kMdtNames, kDbuffNames, kShadowMdtNames, kShadowDbuffNames})
            *Ptr<uint8_t>{call.ram, names} = 0;
        w.infoMdtCount = 0;
        w.infoDbuffCount = 0;
        w.infoShadowMdtCount = 0;
        w.infoShadowDbuffCount = 0;
        w.infoUnusedA = 0;
        r[3].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x1088));
        w.infoKeepTextures = as(r[3].ud[0]);
        r[7] = r[0];
        for (;;)
        {
            r[3].ud[0] = sd(r[7].ud[0]) < 4 ? 1u : 0u;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x139db0))
                return;
        clear:
            r[6].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(kTextures + r[6].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[7].ud[0] = sx(r[7].uw[0] + 1);
        }
        w.infoUnusedB = 0;
        if (r[4].ud[0] != 0)
        {
            r[4] = r[5];
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x1078);
            if (call.callGuest(8, kGetPackFile, 0x139df4))
                return;
        found:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = sx(kNoFile);
                r[5] = r[16];
                if (call.callGuest(8, kPrintf, 0x139e10))
                    return;
                goto done;
            }
            w.infoFile = as(r[2].ud[0]);
            r[3].ud[0] = sx(DC_MEMBER(ReadInfoFrame, fileSize, call.ram, call.sp() + 0x1078));
            w.infoFileSize = as(r[3].ud[0]);
            // The input (input_str at sp + 0x1068): the file, its size, the position.
            r[4].ud[0] = sx(call.sp() + 0x106c);
            DC_MEMBER(InputText, size, call.ram, r[4].uw[0]) = 0;
            r[5].ud[0] = sx(call.sp() + 0x1070);
            DC_MEMBER(InputText, pos, call.ram, r[5].uw[0]) = 0;
            DC_MEMBER(InputText, text, call.ram, call.sp() + 0x1068) = r[2].uw[0];
            DC_MEMBER(InputText, size, call.ram, r[4].uw[0]) = r[3].uw[0];
            DC_MEMBER(InputText, pos, call.ram, r[5].uw[0]) = 0;
            r[4].ud[0] = sx(call.sp() + 0x1068);
            if (call.callGuest(8, 0x13b270, 0x139e4c)) // PreProcess
                return;
        preprocessed:
            r[4].ud[0] = sx(call.sp() + 0x1068);
            if (call.callGuest(8, 0x13b170, 0x139e58)) // SkipSpace
                return;
        skipped:
            r[4] = r[0];
            for (;;)
            {
                r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1u : 0u;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x139e64))
                    return;
            buffer:
                r[3].ud[0] = sx(((r[4].uw[0] << 8) + call.sp()) + 0x20);
                r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                DC_ELEMENT(ReadInfoFrame, args, call.ram, r[2].uw[0] + 0x1020) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            }
            goto next;
            for (;;)
            {
            command:
                r[3].ud[0] = sx(DC_MEMBER(ReadInfoFrame, command, call.ram, call.sp() + 0x107c));
                r[1].ud[0] = sd(r[3].ud[0]) < 19 ? 1u : 0u;
                if (!(r[1].ud[0] == 0 || sd(r[3].ud[0]) < 0))
                {
                    r[3].ud[0] = sx(((r[3].uw[0] << 4) + r[3].uw[0]) << 2);
                    r[2].ud[0] = sx(0x250f60 + r[3].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x1020);
                    r[4].ud[0] = sx(call.sp() + 0x1068);
                    r[5].ud[0] = sx(r[2].uw[0] + 4);
                    if (call.callGuest(8, 0x13ace0, 0x139ed8)) // GetArg
                        return;
                read:
                    if (r[2].ud[0] == 0)
                        goto done;
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(ReadInfoFrame, command, call.ram, call.sp() + 0x107c));
                        r[3].ud[0] = sx(0x250f60 + (((r[3].uw[0] << 4) + r[3].uw[0]) << 2));
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = sx(0x299058); // the bad arguments' message, with the command's name
                        r[5].ud[0] = sx(DC_MEMBER(InfoCommandDef, name, call.ram, r[3].uw[0]));
                        if (call.callGuest(8, kPrintf, 0x139f18))
                            return;
                    }
                handle:
                    r[4].ud[0] = sx(call.sp() + 0x1020);
                    r[3].ud[0] = sx(DC_MEMBER(ReadInfoFrame, command, call.ram, call.sp() + 0x107c) << 2);
                    r[2].ud[0] = sx(word(call, 0x251470 + r[3].uw[0]));
                    if (call.callGuest(8, r[2].uw[0], 0x139f3c)) // the command's handler
                        return;
                }
            next:
                r[4].ud[0] = sx(call.sp() + 0x1068);
                r[5].ud[0] = sx(call.sp() + 0x107c);
                if (call.callGuest(8, 0x13b020, 0x139f4c)) // SearchCommand
                    return;
            searched:
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x139e94))
                    return;
            }
        }
    done:
        call.close(0x1080, saves);
    }
    DC_RESUMES(0x139d10, 0x139db0, 0x139df4, 0x139e10, 0x139e4c, 0x139e58, 0x139e64, 0x139e94, 0x139ed8, 0x139f18,
               0x139f3c, 0x139f4c);

    // void CommandVERTEX_ANIME(void **args), CommandSHADOW_VERTEX_ANIME: whether the model (or its shadow) has
    // vertex animation.
    DC_FUNCTION(0x139f70, "CommandVERTEX_ANIME__FPPv", void, CommandVERTEX_ANIME, (Pointer<InfoArgs> args))
    {
        world().infoVertexAnime = *Pointer<uint32_t>(args->args[0]);
    }

    DC_FUNCTION(0x139f90, "CommandSHADOW_VERTEX_ANIME__FPPv", void, CommandSHADOW_VERTEX_ANIME, (Pointer<InfoArgs> a0))
    {
        world().infoShadowVertexAnime = *Pointer<uint32_t>(a0->args[0]);
    }

    // void CommandMODEL(void **args): the character's model. Its virtual 0xC4 first (the old one let go); then the
    // pack's file args[0] loaded (LoadMDSFile, its kind 6 with vertex animation, 0x12 with flag 0x10, else the
    // flags; with the MDT and double-buffer name lists when ALLOC_... gave any) into chara + 0xBC, and the info file
    // copied into the allocator (its size in quadwords + 1) at chara + 0xD4, its size at chara + 0xD8. s1 args,
    // s0 the kind; the name lists' pointers at sp + 0x30 and sp + 0x60.
    DC_FUNCTION(0x139fb0, "CommandMODEL__FPPv", void, CommandMODEL, (Pointer<InfoArgs> args))
    {
        Frame<0x90> frame;
        World &w = world();
        Pointer<CCharacter> infoChara(w.infoChara);
        callAt<void>(Pointer<CCharacterVtbl>(infoChara->vtable)->initialize, int(infoChara.address));
        int infoFlags = w.infoFlags;
        int n = infoFlags;
        if (w.infoVertexAnime)
            n = 6;
        if (infoFlags & 16)
            n = 18;
        int packFile2 = GetPackFile2(w.infoPack, args->args[0], 0);
        if (!packFile2)
        {
            at_104698(0x299048 /* "%s not found" */);
            return;
        }
        int infoDbuffCount = w.infoDbuffCount;
        int loadMDSFile2;
        if (infoDbuffCount <= 0 && w.infoMdtCount <= 0)
            loadMDSFile2 = LoadMDSFile2(packFile2, w.infoAlloc, n, 0, 0);
        else
        {
            int i;
            for (i = 0; turn(i < w.infoMdtCount); i++)
                Pointer<CommandModelFrame>(frame + 0)->mdtNames[i] = (i << 4) + kMdtNames;
            Pointer<CommandModelFrame>(frame + 0)->mdtNames[i] = 0;
            int i2;
            for (i2 = 0; turn(i2 < infoDbuffCount); i2++)
                Pointer<CommandModelFrame>(frame + 0)->dbuffNames[i2] = (i2 << 4) + kDbuffNames;
            Pointer<CommandModelFrame>(frame + 0)->dbuffNames[i2] = 0;
            loadMDSFile2 = LoadMDSFile2(packFile2, w.infoAlloc, 0, frame + 0x60, frame + 0x30);
        }
        Pointer<CCharacter>(w.infoChara)->rootFrame = loadMDSFile2;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.infoAlloc, (w.infoFileSize >> 4) + 1);
        Pointer<CCharacter>(w.infoChara)->infoCopy = n1_Alloc;
        Pointer<CCharacter>(w.infoChara)->infoSize = w.infoFileSize;
        at_1033b0(Pointer<CCharacter>(w.infoChara)->infoCopy, w.infoFile, w.infoFileSize);
    }

    // void CommandSHADOW_MODEL(void **args): the shadow's model, the pack's file args[0] loaded (kind 8, 0xE with
    // vertex animation) into chara + 0xC0. s1 args, s0 the kind.
    DC_FUNCTION(0x13a190, "CommandSHADOW_MODEL__FPPv", void, CommandSHADOW_MODEL, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int n = 8;
        if (w.infoShadowVertexAnime)
            n = 14;
        int packFile2 = GetPackFile2(w.infoPack, args->args[0], 0);
        if (!packFile2)
        {
            at_104698(0x299048 /* "%s not found" */);
            return;
        }
        int loadMDSFile2 = LoadMDSFile2(packFile2, w.infoAlloc, n, 0, 0);
        Pointer<CCharacter>(w.infoChara)->partFrame = loadMDSFile2;
    }

    // void CommandMOTION(void **args): motion args[0] (of 8; with a model): its events cleared, its type (chara +
    // 0xC20 + 4n, motion 0's built in, the others at chara + 0x420 + 0x80n) emptied, and its animation made from the
    // pack's three files args[1..3] (CreateAnimeDataEX: a MOTION_FILE_INFO at sp + 0x90, a name and its file and
    // size for each, a name dropped when its file is missing); the model's frame data the first time
    // (AnimeDataInit, chara + 0x2CC). The keys start afresh. s0 the motion type, s1..s2 the names, s3..s7 the
    // info's words.
    DC_FUNCTION(0x13a230, "CommandMOTION__FPPv", void, CommandMOTION, (Pointer<InfoArgs> args))
    {
        Frame<0xc0> frame;
        World &w = world();
        Pointer<CCharacter> infoChara(w.infoChara);
        if (!infoChara->rootFrame)
            return;
        w.infoMotion = *Pointer<uint32_t>(args->args[0]);
        CCharacter_ClearEvent(infoChara, w.infoMotion);
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        if (infoMotion > 0)
        {
            Pointer<CCharacter> infoChara2(w.infoChara);
            infoChara2->motionTypes[infoMotion] = infoChara2.address + (infoMotion << 7) + 1056;
        }
        Pointer<MotionSlot> motionTypes(Pointer<CCharacter>(w.infoChara)->motionTypes[w.infoMotion]);
        at_103568(motionTypes.address, 0, 128);
        int n = *Pointer<uint32_t>(args.address + 4);
        int n2 = *Pointer<uint32_t>(args.address + 8);
        int n3 = *Pointer<uint32_t>(args.address + 12);
        int n4 = frame + 0x9c;
        Member(MotionFileInfo, motName, uint32_t(n4)) = n;
        Pointer<MotionFileInfo>(frame + 0x90)->bbpName = n2;
        int n5 = frame + 0xa8;
        Member(MotionFileInfo, wgtName, uint32_t(n5)) = n3;
        int n6 = frame + 0x98;
        Member(MotionFileInfo, bbpSize, uint32_t(n6)) = 0;
        int n7 = frame + 0xa4;
        *Pointer<uint32_t>(n7) = 0;
        int n8 = frame + 0xb0;
        *Pointer<uint32_t>(n8) = 0;
        Member(MotionFileInfo, bbpData, frame + 0x94) = GetPackFile2(w.infoPack, n2, n6);
        Member(MotionFileInfo, motData, frame + 0xa0) = GetPackFile2(w.infoPack, n, n7);
        Member(MotionFileInfo, wgtData, frame + 0xac) = GetPackFile2(w.infoPack, n3, n8);
        if (!Member(MotionFileInfo, bbpSize, uint32_t(n6)))
            Pointer<MotionFileInfo>(frame + 0x90)->bbpName = 0;
        if (!*Pointer<uint32_t>(n7))
            Member(MotionFileInfo, motName, uint32_t(n4)) = 0;
        if (!*Pointer<uint32_t>(n8))
            Member(MotionFileInfo, wgtName, uint32_t(n5)) = 0;
        CreateAnimeDataEX(motionTypes, w.infoMotionAlloc, frame + 0x90);
        Pointer<CCharacter> infoChara3(w.infoChara);
        int n9 = infoChara3.address + 716;
        if (!infoChara3->frameData)
            AnimeDataInit(infoChara3->rootFrame, motionTypes, w.infoAlloc, n9);
        motionTypes->frameInf = Pointer<CCharacter>(w.infoChara)->frameData;
        w.infoKeyLast = 0;
        w.infoKeyCount = 0;
        w.infoKeys = 0;
    }

    // void CommandSHADOW_MOTION(void **args): the motion being read, for the shadow (with a shadow model): its type
    // (chara + 0xC40 + 4n, the others at chara + 0x820 + 0x80n) emptied, marked as having a shadow, and its animation
    // made from the pack's files args[0..2] when any is there (a name dropped when empty); the shadow's frame data the
    // first time (chara + 0x2D0). s0 the motion type, s1..s3 the names, then the info's words.
    DC_FUNCTION(0x13a420, "CommandSHADOW_MOTION__FPPv", void, CommandSHADOW_MOTION, (int args))
    {
        Frame<0xc0> frame;
        World &w = world();
        Pointer<CCharacter> infoChara(w.infoChara);
        if (!infoChara->partFrame)
            return;
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        if (infoMotion > 0)
            infoChara->shadowMotionTypes[infoMotion] = infoChara.address + (infoMotion << 7) + 2080;
        Pointer<MotionSlot> shadowMotionTypes(Pointer<CCharacter>(w.infoChara)->shadowMotionTypes[w.infoMotion]);
        at_103568(shadowMotionTypes.address, 0, 128);
        w.infoShadowMotion = 1;
        int n = *Pointer<uint32_t>(args);
        int n2 = *Pointer<uint32_t>(args + 4);
        int n3 = *Pointer<uint32_t>(args + 8);
        int n4 = frame + 0x98;
        Member(MotionFileInfo, bbpSize, uint32_t(n4)) = 0;
        int n5 = frame + 0xa4;
        *Pointer<uint32_t>(n5) = 0;
        int n6 = frame + 0xb0;
        *Pointer<uint32_t>(n6) = 0;
        Member(MotionFileInfo, motName, frame + 0x9c) = n;
        Pointer<MotionFileInfo>(frame + 0x90)->bbpName = n2;
        int n7 = frame + 0xa8;
        Member(MotionFileInfo, wgtName, uint32_t(n7)) = n3;
        int packFile2 = GetPackFile2(w.infoPack, n2, n4);
        int n8 = frame + 0x94;
        Member(MotionFileInfo, bbpData, uint32_t(n8)) = packFile2;
        int packFile22 = GetPackFile2(w.infoPack, n, n5);
        int n9 = frame + 0xa0;
        Member(MotionFileInfo, motData, uint32_t(n9)) = packFile22;
        int packFile23 = GetPackFile2(w.infoPack, n3, n6);
        int n10 = frame + 0xac;
        Member(MotionFileInfo, wgtData, uint32_t(n10)) = packFile23;
        if (!*Pointer<uint8_t>(n2))
            Pointer<MotionFileInfo>(frame + 0x90)->bbpName = 0;
        if (!*Pointer<uint8_t>(n3))
            Member(MotionFileInfo, wgtName, uint32_t(n7)) = 0;
        if (!Member(MotionFileInfo, bbpData, uint32_t(n8)) && !Member(MotionFileInfo, motData, uint32_t(n9)) && !Member(MotionFileInfo, wgtData, uint32_t(n10)))
            return;
        CreateAnimeDataEX(shadowMotionTypes, w.infoMotionAlloc, frame + 0x90);
        Pointer<CCharacter> infoChara2(w.infoChara);
        int n11 = infoChara2.address + 720;
        if (!infoChara2->shadowFrameData)
            AnimeDataInit(infoChara2->partFrame, shadowMotionTypes, w.infoAlloc, n11);
        shadowMotionTypes->frameInf = Pointer<CCharacter>(w.infoChara)->shadowFrameData;
    }

    // void CommandKEY_START(void **args): the motion's first key frame (args[0]), at chara + 0x3E0 + 4n.
    DC_FUNCTION(0x13a610, "CommandKEY_START__FPPv", void, CommandKEY_START, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        w.infoKeyStart = *Pointer<uint32_t>(args->args[0]);
        Pointer<CCharacter>(w.infoChara)->motionKeyStart[infoMotion] = w.infoKeyStart;
    }

    // void CommandKEY(void **args): the motion's next key (two ints and a float, args[0..2]), in 16-byte slots from
    // the motion allocator's free space (its base + its used count * 16, taken at the first key).
    DC_FUNCTION(0x13a660, "CommandKEY__FPPv", void, CommandKEY, (Pointer<InfoArgs> args))
    {
        World &w = world();
        if (!w.infoKeys)
        {
            Pointer<CDataAlloc2> infoMotionAlloc(w.infoMotionAlloc);
            w.infoKeys = infoMotionAlloc->base + (infoMotionAlloc->used << 4);
        }
        int n = w.infoKeys + (w.infoKeyCount << 4);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(args->args[0]);
        *Pointer<uint32_t>(n + 4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4));
        *Pointer<uint32_t>(n + 8) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 8));
        w.infoKeyCount++;
        w.infoKeyLast = w.infoKeyCount;
    }

    // void CommandMOTION_END(void **args): the motion's keys closed (with keys): their space taken from the motion
    // allocator, an end key (-1, -1, -1.0f) after the last, and the motion type (and its shadow's) pointed at them
    // (+0x64; +0x10 the first key's frame as a float, +0x18 the speed 1.0, +0x24..0x2C cleared); the motion's last
    // key frame (first + count) at chara + 0x400 + 4n. s0 the motion type.
    DC_FUNCTION(0x13a6e0, "CommandMOTION_END__FPPv", void, CommandMOTION_END, (int args))
    {
        World &w = world();
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        if (!w.infoKeys)
            return;
        int motionTypes = Pointer<CCharacter>(w.infoChara)->motionTypes[infoMotion];
        CDataAlloc2_1_Alloc(w.infoMotionAlloc, (uint32_t((w.infoKeyLast + 1) << 4) >> 4) + 1);
        *Pointer<uint32_t>(w.infoKeys + (w.infoKeyLast << 4)) = -1;
        *Pointer<uint32_t>((w.infoKeyLast << 4) + w.infoKeys + 4) = -1;
        *Pointer<uint32_t>((w.infoKeyLast << 4) + w.infoKeys + 8) = 0xbf800000;
        uint32_t n = motionTypes;
        *Pointer<uint32_t>(n + 100) = w.infoKeys;
        *Pointer<uint32_t>(n + 16) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(n + 100)))).bits;
        *Pointer<uint32_t>(n + 24) = *Pointer<uint32_t>(0x2a1870);
        *Pointer<uint32_t>(n + 36) = 0;
        *Pointer<uint32_t>(n + 40) = 0;
        *Pointer<uint32_t>(n + 44) = 0;
        if (w.infoShadowMotion)
        {
            uint32_t shadowMotionTypes = Pointer<CCharacter>(w.infoChara)->shadowMotionTypes[w.infoMotion];
            *Pointer<uint32_t>(shadowMotionTypes + 100) = w.infoKeys;
            *Pointer<uint32_t>(shadowMotionTypes + 16) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(shadowMotionTypes + 100)))).bits;
            *Pointer<uint32_t>(shadowMotionTypes + 24) = *Pointer<uint32_t>(0x2a1870);
            *Pointer<uint32_t>(shadowMotionTypes + 36) = 0;
            *Pointer<uint32_t>(shadowMotionTypes + 40) = 0;
            *Pointer<uint32_t>(shadowMotionTypes + 44) = 0;
        }
        Pointer<CCharacter>(w.infoChara)->motionKeyEnd[w.infoMotion] = w.infoKeyStart + w.infoKeyCount;
    }

    // void CommandCLOTH(void **args): a cloth from the pack's file args[0] (InitCloth on the model, in the motion
    // allocator, its input at sp + 0x10), added to the character's cloths (chara + 0xC74).
    DC_FUNCTION(0x13a840, "CommandCLOTH__FPPv", void, CommandCLOTH, (Pointer<InfoArgs> args))
    {
        Frame<0x20> frame;
        World &w = world();
        int packFile2 = GetPackFile2(w.infoPack, args->args[0], frame + 0x1c);
        if (!packFile2)
            return;
        int n = frame + 0x14;
        Member(InputText, size, uint32_t(n)) = 0;
        int n2 = frame + 0x18;
        Member(InputText, pos, uint32_t(n2)) = 0;
        Pointer<InputText>(frame + 0x10)->text = packFile2;
        Member(InputText, size, uint32_t(n)) = *Pointer<uint32_t>(frame + 0x1c);
        Member(InputText, pos, uint32_t(n2)) = 0;
        int initCloth = InitCloth(Pointer<CCharacter>(w.infoChara)->rootFrame, frame + 0x10, w.infoMotionAlloc);
        Pointer<CCharacter>(Pointer<CCharacter>(w.infoChara)->cloths)->clothSlots[w.infoClothCount - 798] = initCloth;
        w.infoClothCount++;
    }

    // void CommandBODY_SIZE(void **args): the character's size (three floats to chara + 0xB4, 0xB0, 0xB8).
    DC_ROUTINE(0x13a8d0, "CommandBODY_SIZE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        for (const auto [arg, at] : {std::pair{0u, 0xb4u}, std::pair{4u, 0xb0u}, std::pair{8u, 0xb8u}})
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + arg));
            call.ctx->fu[0] = word(call, r[3].uw[0]);
            r[3].ud[0] = get(world().infoChara);
            word(call, r[3].uw[0] + at) = call.ctx->fu[0];
        }
    }

    DC_ROUTINE(0x13a910, "CommandALLOC_MDT__FPPv", calls, none) { allocName(call, &World::infoMdtCount, kMdtNames, 0x13a950); }
    DC_RESUMES(0x13a910, 0x13a950);
    DC_ROUTINE(0x13a960, "CommandALLOC_DBUFF__FPPv", calls, none) { allocName(call, &World::infoDbuffCount, kDbuffNames, 0x13a9a0); }
    DC_RESUMES(0x13a960, 0x13a9a0);
    DC_ROUTINE(0x13a9b0, "CommandALLOC_SHADOW_MDT__FPPv", calls, none)
    {
        allocName(call, &World::infoShadowMdtCount, kShadowMdtNames, 0x13a9f0);
    }
    DC_RESUMES(0x13a9b0, 0x13a9f0);
    DC_ROUTINE(0x13aa00, "CommandALLOC_SHADOW_DBUFF__FPPv", calls, none)
    {
        allocName(call, &World::infoShadowDbuffCount, kShadowDbuffNames, 0x13aa40);
    }
    DC_RESUMES(0x13aa00, 0x13aa40);

    // void CommandIMG(void **args): texture args[0] (0..3), the pack's file args[1], copied into allocator d (its
    // size in quadwords + 1) when there is one; the copy's address is the texture's slot at 0x1C7B0B0. s1 the
    // texture, s0 the file; its size at sp + 0x3C.
    DC_FUNCTION(0x13aa50, "CommandIMG__FPPv", void, CommandIMG, (Pointer<InfoArgs> args))
    {
        Frame<0x40> frame;
        World &w = world();
        if (!w.infoAllocD)
            return;
        int n = *Pointer<uint32_t>(args->args[0]);
        if (n < 0)
            return;
        if (n >= 4)
            return;
        int packFile2 = GetPackFile2(w.infoPack, *Pointer<uint32_t>(args.address + 4), frame + 0x3c);
        if (!packFile2)
            return;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.infoAllocD, (int(Member(CommandIMGFrame, fileSize, frame + 0x3c)) >> 4) + 1);
        int n2 = (n << 2) + kTextures;
        *Pointer<uint32_t>(n2) = n1_Alloc;
        at_1033b0(*Pointer<uint32_t>(n2), packFile2, Member(CommandIMGFrame, fileSize, frame + 0x3c));
    }

    // void CommandIMG_END(void **args): the textures named (IMG) loaded. The character's first texture is the
    // first name when none was given; the four names go to chara + 0xC4.., and the given ones, each with the
    // texture block, to a LOADTEXTURE_INFO2 list at sp + 0x10 (12 bytes each, ended by zeros) loaded into the block
    // (CTextureManager at 0x1C75870: LoadTextureBlockEX, the block deleted first unless kept). Then the file's
    // texture animations (CTextureAnime::LoadCFGFile at chara + 0xDC).
    DC_FUNCTION(0x13ab10, "CommandIMG_END__FPPv", void, CommandIMG_END, (int args))
    {
        Frame<0x50> frame;
        World &w = world();
        Member(TextureFileEntry, slot, frame + 0x14) = 0;
        Member(TextureFileEntry, value, frame + 0x18) = 0;
        Pointer<TextureFileEntry>(frame + 0x10)->name = 0;
        int i = 0;
        int texName0 = Pointer<CCharacter>(w.infoChara)->texName0;
        if (texName0 && !*Pointer<uint32_t>(kTextures))
            *Pointer<uint32_t>(kTextures) = texName0;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int n = i2 << 2;
            int n2 = n + kTextures;
            Pointer<CCharacter>(n + w.infoChara)->texName0 = *Pointer<uint32_t>(n2);
            int n3 = *Pointer<uint32_t>(n2);
            if (n3)
            {
                Pointer<CommandIMGEndFrame> commandIMGEndFrame((((i << 1) + i) << 2) + (frame + 0));
                commandIMGEndFrame->textures[0].slot = w.infoTextureBlock;
                commandIMGEndFrame->textures[0].value = 0;
                commandIMGEndFrame->textures[0].name = n3;
                i++;
            }
        }
        Pointer<CommandIMGEndFrame> commandIMGEndFrame2((((i << 1) + i) << 2) + (frame + 0));
        commandIMGEndFrame2->textures[0].slot = 0;
        commandIMGEndFrame2->textures[0].value = 0;
        commandIMGEndFrame2->textures[0].name = 0;
        if (i > 0)
        {
            if (!w.infoKeepTextures)
                CTextureManager_DeleteTextureBlock(0x1c75870, w.infoTextureBlock);
            CTextureManager_LoadTextureBlockEX(0x1c75870, w.infoTextureBlock, frame + 0x10);
        }
        int infoFile = w.infoFile;
        if (!infoFile)
            return;
        CTextureAnime_LoadCFGFile(w.infoChara + 220, infoFile, w.infoFileSize);
    }

    // void CommandFOOT(void **args): a foot sound for the motion being read (CCharacter::SetFootSound(f, f, motion)).
    DC_FUNCTION(0x13ac50, "CommandFOOT__FPPv", void, CommandFOOT, (Pointer<InfoArgs> args))
    {
        World &w = world();
        CCharacter_SetFootSound(w.infoChara, asFloat(*Pointer<uint32_t>(args->args[0])), asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4))), w.infoMotion);
    }

    // void CommandEVENT(void **args): an event for the motion being read (CCharacter::SetEvent(frame, kind, arg,
    // motion)), unless its kind is negative.
    DC_FUNCTION(0x13ac90, "CommandEVENT__FPPv", void, CommandEVENT, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4));
        if (n < 0)
            return;
        CCharacter_SetEvent(w.infoChara, asFloat(*Pointer<uint32_t>(args->args[0])), n, *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 8)), w.infoMotion);
    }

    // CMainChara::Draw(): it calls CCharacter::Draw.
    DC_FUNCTION(0x139ca0, "Draw__10CMainCharaFv", void, CMainChara_Draw, (int self))
    {
        CCharacter_Draw(self);
    }

    // CMainChara::Initialize(): it calls CCharacter::Initialize.
    DC_FUNCTION(0x139cc0, "Initialize__10CMainCharaFv", int, CMainChara_Initialize, (Pointer<CMainChara> self))
    {
        int initialize = CCharacter_Initialize(self);
        self->word11B0 = 0;
        self->word11B4 = 0;
        self->word11B8 = 0;
        self->word11C0 = 0;
        self->word11C4 = 0;
        self->word11C8 = 0;
        self->word11CC = 0;
        return initialize;
    }

    // GetArg(input_str &, int *, void **): it calls SkipSpace, CheckChar, strcpy, atoi, atof, dptofp.
    DC_FUNCTION(0x13ace0, "GetArg__FR9input_strPiPPv", int, GetArg, (Pointer<InputText> a0, int a1, int a2))
    {
        Frame<0x180> frame;
        if (int(*Pointer<uint32_t>(a1)) < 0)
            return 1;
        if (!SkipSpace(a0))
            return 0;
        int i = 0;
        int n;
        do
        {
            n = i;
            i++;
        } while (turn(int(*Pointer<uint32_t>(a1 + (n << 2))) >= 0));
        int i2 = 0;
        int pos;
        int n2;
        int n3;
        int n6;
        int n7;
        int token;
        int n8;
        int token2;
        int n9;
        for (;;)
        {
            if (i2 >= i - 1)
                return 1;
            loopTurned();
            int i3 = 0;
            if (!SkipSpace(a0))
                return 0;
            while (turn(true))
            {
                pos = a0->pos;
                n2 = *Pointer<uint8_t>(a0->text + pos);
                a0->pos = pos + 1;
                n3 = 1;
                if (int(a0->size) < int(a0->pos))
                    n3 = 0;
                if (!n3)
                    return 0;
                if (n2 == 44 || !CheckChar(int8_t(n2)))
                    break;
                Pointer<InfoGetArgFrame>(i3 + (frame + 0))->token[0] = n2;
                i3++;
            }
            Pointer<InfoGetArgFrame>(i3 + (frame + 0))->token[0] = 0;
            int n4 = i2 << 2;
            int n5 = *Pointer<uint32_t>(a1 + n4);
            if (n5 != 2)
            {
                int i4 = 1;
                if (n5 != 1)
                {
                    if (n5)
                        return -1;
                    if (int8_t(Member(InfoGetArgFrame, token[0], frame + 0x80)) != 34)
                        return -1;
                    while (turn(true))
                    {
                        n6 = i4 + (frame + 0) + 128;
                        n7 = int8_t(*Pointer<uint8_t>(n6));
                        if (n7 == 34)
                            break;
                        if (!n7)
                            return -1;
                        i4++;
                    }
                    *Pointer<uint8_t>(n6) = 0;
                    at_105568(*Pointer<uint32_t>(a2 + n4));
                }
                else
                {
                    int i5 = 0;
                    for (;;)
                    {
                        token = int8_t(Pointer<InfoGetArgFrame>(i5 + (frame + 0))->token[0]);
                        if (!token)
                            break;
                        loopTurned();
                        n8 = int8_t(token);
                        if (n8 < 48 || n8 >= 58)
                            return -1;
                        i5++;
                    }
                    int atoi2 = atoi(frame + 0x80);
                    *Pointer<uint32_t>(*Pointer<uint32_t>(a2 + n4)) = atoi2;
                }
            }
            else
            {
                int i6 = 0;
                for (;;)
                {
                    token2 = int8_t(Pointer<InfoGetArgFrame>(i6 + (frame + 0))->token[0]);
                    if (!token2)
                        break;
                    loopTurned();
                    n9 = int8_t(token2);
                    if ((n9 < 48 || n9 >= 58) && n9 != 46 && n9 != 45)
                        return -1;
                    i6++;
                }
                Float dptofp2 = dptofp(atof(frame + 0x80));
                *Pointer<uint32_t>(*Pointer<uint32_t>(a2 + n4)) = dptofp2.bits;
            }
            i2++;
        }
    }
}
