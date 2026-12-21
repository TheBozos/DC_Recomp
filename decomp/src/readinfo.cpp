// A character's info file (its pack's script): ReadInfo reads it command by command (SearchCommand, GetArg) through
// its table of 19 (0x250F60: each a name and its 16 argument kinds; the handlers at 0x251470), and the handlers build
// the character: its model and shadow model (LoadMDSFile), each motion's animation data and keys, its cloths
// (InitCloth), its body size, foot sounds and events, the textures' names and block, the texture animations. What
// they share (the character, its pack, the allocators, the motion being read, its keys, the name lists' counts, the
// file) left guest RAM for the native world (world.h: info...), so ReadInfo and every handler that touches it are here,
// written register by register and resumable at each of their calls. The name lists themselves (0x1C7AE70.., four
// lists of eight 16-byte names, and the four texture names at 0x1C7B0B0) stay in guest RAM: LoadMDSFile is handed them.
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
    DC_ROUTINE(0x139f70, "CommandVERTEX_ANIME__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        world().infoVertexAnime = as(r[3].ud[0]);
    }

    DC_ROUTINE(0x139f90, "CommandSHADOW_VERTEX_ANIME__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        world().infoShadowVertexAnime = as(r[3].ud[0]);
    }

    // void CommandMODEL(void **args): the character's model. Its virtual 0xC4 first (the old one let go); then the
    // pack's file args[0] loaded (LoadMDSFile, its kind 6 with vertex animation, 0x12 with flag 0x10, else the
    // flags; with the MDT and double-buffer name lists when ALLOC_... gave any) into chara + 0xBC, and the info file
    // copied into the allocator (its size in quadwords + 1) at chara + 0xD4, its size at chara + 0xD8. s1 args,
    // s0 the kind; the name lists' pointers at sp + 0x30 and sp + 0x60.
    DC_ROUTINE(0x139fb0, "CommandMODEL__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x139fd8: goto released;
        case 0x13a014: goto found;
        case 0x13a030: goto out;
        case 0x13a05c: goto mdtName;
        case 0x13a0a4: goto dbuffName;
        case 0x13a0f8: goto loaded;
        case 0x13a124: goto loaded;
        case 0x13a144: goto allocated;
        case 0x13a170: goto out;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[4];
        r[4].ud[0] = get(w.infoChara);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x139fd8))
            return;
    released:
        r[3].ud[0] = get(w.infoFlags);
        r[16] = r[3];
        r[2].ud[0] = get(w.infoVertexAnime);
        if (r[2].ud[0] != 0)
            r[16].ud[0] = 6;
        r[2].ud[0] = r[3].ud[0] & 0x10;
        if (r[2].ud[0] != 0)
            r[16].ud[0] = 0x12;
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
        r[4].ud[0] = get(w.infoPack);
        r[6] = r[0];
        if (call.callGuest(8, kGetPackFile, 0x13a014))
            return;
    found:
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(kNoFile);
            if (call.callGuest(8, kPrintf, 0x13a030))
                return;
            goto out;
        }
        r[6].ud[0] = get(w.infoDbuffCount);
        if (sd(r[6].ud[0]) <= 0)
        {
            r[3].ud[0] = get(w.infoMdtCount);
            if (sd(r[3].ud[0]) <= 0)
                goto plain;
        }
        r[5] = r[0];
        for (;;)
        {
            r[3].ud[0] = get(w.infoMdtCount);
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1u : 0u;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13a05c))
                return;
        mdtName:
            r[3].ud[0] = sx(kMdtNames);
            r[4].ud[0] = sx(r[3].uw[0] + (r[5].uw[0] << 4));
            r[3].ud[0] = sx((r[5].uw[0] << 2) + call.sp());
            DC_ELEMENT(CommandModelFrame, mdtNames, call.ram, r[3].uw[0] + 0x30) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        }
        r[3].ud[0] = sx((r[5].uw[0] << 2) + call.sp());
        DC_ELEMENT(CommandModelFrame, mdtNames, call.ram, r[3].uw[0] + 0x30) = 0;
        r[5] = r[0];
        for (;;)
        {
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1u : 0u;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13a0a4))
                return;
        dbuffName:
            r[3].ud[0] = sx(kDbuffNames);
            r[4].ud[0] = sx(r[3].uw[0] + (r[5].uw[0] << 4));
            r[3].ud[0] = sx((r[5].uw[0] << 2) + call.sp());
            DC_ELEMENT(CommandModelFrame, dbuffNames, call.ram, r[3].uw[0] + 0x60) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        }
        r[3].ud[0] = sx((r[5].uw[0] << 2) + call.sp());
        DC_ELEMENT(CommandModelFrame, dbuffNames, call.ram, r[3].uw[0] + 0x60) = 0;
        r[4] = r[2];
        r[5].ud[0] = get(w.infoAlloc);
        r[6] = r[0];
        r[7].ud[0] = sx(call.sp() + 0x60);
        r[8].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kLoadMDSFile, 0x13a0f8))
            return;
        goto loaded;
    plain:
        r[4] = r[2];
        r[5].ud[0] = get(w.infoAlloc);
        r[6] = r[16];
        r[7] = r[0];
        r[8] = r[0];
        if (call.callGuest(8, kLoadMDSFile, 0x13a124))
            return;
    loaded:
        r[3].ud[0] = get(w.infoChara);
        DC_FIELD(CCharacter, rootFrame, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = get(w.infoFileSize);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 1);
        r[4].ud[0] = get(w.infoAlloc);
        if (call.callGuest(8, kAlloc, 0x13a144))
            return;
    allocated:
        r[3].ud[0] = get(w.infoChara);
        DC_FIELD(CCharacter, infoCopy, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[3].ud[0] = get(w.infoFileSize);
        r[2].ud[0] = get(w.infoChara);
        DC_FIELD(CCharacter, infoSize, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = get(w.infoChara);
        r[6].ud[0] = get(w.infoFileSize);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, infoCopy, call.ram, r[2].uw[0]));
        r[5].ud[0] = get(w.infoFile);
        if (call.callGuest(8, kMemcpy, 0x13a170))
            return;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x139fb0, 0x139fd8, 0x13a014, 0x13a030, 0x13a05c, 0x13a0a4, 0x13a0f8, 0x13a124, 0x13a144, 0x13a170);

    // void CommandSHADOW_MODEL(void **args): the shadow's model, the pack's file args[0] loaded (kind 8, 0xE with
    // vertex animation) into chara + 0xC0. s1 args, s0 the kind.
    DC_ROUTINE(0x13a190, "CommandSHADOW_MODEL__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13a1cc: goto found;
        case 0x13a1e8: goto out;
        case 0x13a20c: goto loaded;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16].ud[0] = 8;
        r[2].ud[0] = get(w.infoShadowVertexAnime);
        if (r[2].ud[0] != 0)
            r[16].ud[0] = 0xe;
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
        r[4].ud[0] = get(w.infoPack);
        r[6] = r[0];
        if (call.callGuest(8, kGetPackFile, 0x13a1cc))
            return;
    found:
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(kNoFile);
            if (call.callGuest(8, kPrintf, 0x13a1e8))
                return;
            goto out;
        }
        r[4] = r[2];
        r[5].ud[0] = get(w.infoAlloc);
        r[6] = r[16];
        r[7] = r[0];
        r[8] = r[0];
        if (call.callGuest(8, kLoadMDSFile, 0x13a20c))
            return;
    loaded:
        r[3].ud[0] = get(w.infoChara);
        DC_FIELD(CCharacter, partFrame, call.ram, r[3].uw[0]) = r[2].uw[0];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x13a190, 0x13a1cc, 0x13a1e8, 0x13a20c);

    // void CommandMOTION(void **args): motion args[0] (of 8; with a model): its events cleared, its type (chara +
    // 0xC20 + 4n, motion 0's built in, the others at chara + 0x420 + 0x80n) emptied, and its animation made from the
    // pack's three files args[1..3] (CreateAnimeDataEX: a MOTION_FILE_INFO at sp + 0x90, a name and its file and
    // size for each, a name dropped when its file is missing); the model's frame data the first time
    // (AnimeDataInit, chara + 0x2CC). The keys start afresh. s0 the motion type, s1..s2 the names, s3..s7 the
    // info's words.
    DC_ROUTINE(0x13a230, "CommandMOTION__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x13a284: goto cleared;
        case 0x13a2f0: goto emptied;
        case 0x13a338: goto file1;
        case 0x13a350: goto file2;
        case 0x13a368: goto file3;
        case 0x13a3b0: goto created;
        case 0x13a3d8: goto initialised;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4];
        r[4].ud[0] = get(w.infoChara);
        r[3].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[18].uw[0])));
        w.infoMotion = as(r[2].ud[0]);
        r[5].ud[0] = get(w.infoMotion);
        if (call.callGuest(8, 0x138300, 0x13a284)) // CCharacter::ClearEvent
            return;
    cleared:
        r[4].ud[0] = get(w.infoMotion);
        if (sd(r[4].ud[0]) < 0)
            goto out;
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1u : 0u;
        if (r[3].ud[0] == 0)
            goto out;
        if (sd(r[4].ud[0]) > 0)
        {
            r[5].ud[0] = get(w.infoChara);
            r[3].ud[0] = sx((r[5].uw[0] + (r[4].uw[0] << 7)) + 0x420);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[5].uw[0]);
            DC_ELEMENT(CCharacter, motionTypes, call.ram, r[2].uw[0] + 0xc20) = r[3].uw[0];
        }
        r[3].ud[0] = get(w.infoChara);
        r[2].ud[0] = get(w.infoMotion);
        r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
        r[16].ud[0] = sx(DC_ELEMENT(CCharacter, motionTypes, call.ram, r[2].uw[0] + 0xc20));
        r[4] = r[16];
        r[5] = r[0];
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, kMemset, 0x13a2f0))
            return;
    emptied:
        r[17].ud[0] = sx(word(call, r[18].uw[0] + 4));
        r[5].ud[0] = sx(word(call, r[18].uw[0] + 8));
        r[18].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[23].ud[0] = sx(call.sp() + 0x9c);
        DC_MEMBER(MotionFileInfo, motName, call.ram, r[23].uw[0]) = r[17].uw[0];
        DC_MEMBER(MotionFileInfo, bbpName, call.ram, call.sp() + 0x90) = r[5].uw[0];
        r[22].ud[0] = sx(call.sp() + 0xa8);
        DC_MEMBER(MotionFileInfo, wgtName, call.ram, r[22].uw[0]) = r[18].uw[0];
        r[19].ud[0] = sx(call.sp() + 0x98);
        DC_MEMBER(MotionFileInfo, bbpSize, call.ram, r[19].uw[0]) = 0;
        r[20].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[20].uw[0]) = 0;
        r[21].ud[0] = sx(call.sp() + 0xb0);
        word(call, r[21].uw[0]) = 0;
        r[4].ud[0] = get(w.infoPack);
        r[6] = r[19];
        if (call.callGuest(8, kGetPackFile, 0x13a338))
            return;
    file1:
        DC_MEMBER(MotionFileInfo, bbpData, call.ram, call.sp() + 0x94) = r[2].uw[0];
        r[4].ud[0] = get(w.infoPack);
        r[5] = r[17];
        r[6] = r[20];
        if (call.callGuest(8, kGetPackFile, 0x13a350))
            return;
    file2:
        DC_MEMBER(MotionFileInfo, motData, call.ram, call.sp() + 0xa0) = r[2].uw[0];
        r[4].ud[0] = get(w.infoPack);
        r[5] = r[18];
        r[6] = r[21];
        if (call.callGuest(8, kGetPackFile, 0x13a368))
            return;
    file3:
        DC_MEMBER(MotionFileInfo, wgtData, call.ram, call.sp() + 0xac) = r[2].uw[0];
        r[2].ud[0] = sx(DC_MEMBER(MotionFileInfo, bbpSize, call.ram, r[19].uw[0]));
        if (r[2].ud[0] == 0)
            DC_MEMBER(MotionFileInfo, bbpName, call.ram, call.sp() + 0x90) = 0;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        if (r[2].ud[0] == 0)
            DC_MEMBER(MotionFileInfo, motName, call.ram, r[23].uw[0]) = 0;
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        if (r[2].ud[0] == 0)
            DC_MEMBER(MotionFileInfo, wgtName, call.ram, r[22].uw[0]) = 0;
        r[4] = r[16];
        r[5].ud[0] = get(w.infoMotionAlloc);
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, kCreateAnimeDataEX, 0x13a3b0))
            return;
    created:
        r[4].ud[0] = get(w.infoChara);
        r[7].ud[0] = sx(r[4].uw[0] + 0x2cc);
        r[3].ud[0] = sx(DC_FIELD(CCharacter, frameData, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[4].uw[0]));
            r[5] = r[16];
            r[6].ud[0] = get(w.infoAlloc);
            if (call.callGuest(8, kAnimeDataInit, 0x13a3d8))
                return;
        }
    initialised:
        r[3].ud[0] = get(w.infoChara);
        r[3].ud[0] = sx(DC_FIELD(CCharacter, frameData, call.ram, r[3].uw[0]));
        DC_FIELD(MotionSlot, frameInf, call.ram, r[16].uw[0]) = r[3].uw[0];
        w.infoKeyLast = 0;
        w.infoKeyCount = 0;
        w.infoKeys = 0;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x13a230, 0x13a284, 0x13a2f0, 0x13a338, 0x13a350, 0x13a368, 0x13a3b0, 0x13a3d8);

    // void CommandSHADOW_MOTION(void **args): the motion being read, for the shadow (with a shadow model): its type
    // (chara + 0xC40 + 4n, the others at chara + 0x820 + 0x80n) emptied, marked as having a shadow, and its animation
    // made from the pack's files args[0..2] when any is there (a name dropped when empty); the shadow's frame data the
    // first time (chara + 0x2D0). s0 the motion type, s1..s3 the names, then the info's words.
    DC_ROUTINE(0x13a420, "CommandSHADOW_MOTION__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x13a4c4: goto emptied;
        case 0x13a510: goto file1;
        case 0x13a52c: goto file2;
        case 0x13a548: goto file3;
        case 0x13a5a8: goto created;
        case 0x13a5d0: goto initialised;
        default: break;
        }
        call.open(0xc0, saves);
        r[19] = r[4];
        r[5].ud[0] = get(w.infoChara);
        r[3].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[5].uw[0]));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = get(w.infoMotion);
        if (sd(r[4].ud[0]) < 0)
            goto out;
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1u : 0u;
        if (r[3].ud[0] == 0)
            goto out;
        if (sd(r[4].ud[0]) > 0)
        {
            r[3].ud[0] = sx((r[5].uw[0] + (r[4].uw[0] << 7)) + 0x820);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[5].uw[0]);
            DC_ELEMENT(CCharacter, shadowMotionTypes, call.ram, r[2].uw[0] + 0xc40) = r[3].uw[0];
        }
        r[3].ud[0] = get(w.infoChara);
        r[2].ud[0] = get(w.infoMotion);
        r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
        r[16].ud[0] = sx(DC_ELEMENT(CCharacter, shadowMotionTypes, call.ram, r[2].uw[0] + 0xc40));
        r[4] = r[16];
        r[5] = r[0];
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, kMemset, 0x13a4c4))
            return;
    emptied:
        r[2].ud[0] = 1;
        w.infoShadowMotion = 1;
        r[17].ud[0] = sx(word(call, r[19].uw[0]));
        r[18].ud[0] = sx(word(call, r[19].uw[0] + 4));
        r[19].ud[0] = sx(word(call, r[19].uw[0] + 8));
        r[6].ud[0] = sx(call.sp() + 0x98);
        DC_MEMBER(MotionFileInfo, bbpSize, call.ram, r[6].uw[0]) = 0;
        r[22].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[22].uw[0]) = 0;
        r[23].ud[0] = sx(call.sp() + 0xb0);
        word(call, r[23].uw[0]) = 0;
        DC_MEMBER(MotionFileInfo, motName, call.ram, call.sp() + 0x9c) = r[17].uw[0];
        DC_MEMBER(MotionFileInfo, bbpName, call.ram, call.sp() + 0x90) = r[18].uw[0];
        r[20].ud[0] = sx(call.sp() + 0xa8);
        DC_MEMBER(MotionFileInfo, wgtName, call.ram, r[20].uw[0]) = r[19].uw[0];
        r[4].ud[0] = get(w.infoPack);
        r[5] = r[18];
        if (call.callGuest(8, kGetPackFile, 0x13a510))
            return;
    file1:
        r[21].ud[0] = sx(call.sp() + 0x94);
        DC_MEMBER(MotionFileInfo, bbpData, call.ram, r[21].uw[0]) = r[2].uw[0];
        r[4].ud[0] = get(w.infoPack);
        r[5] = r[17];
        r[6] = r[22];
        if (call.callGuest(8, kGetPackFile, 0x13a52c))
            return;
    file2:
        r[17].ud[0] = sx(call.sp() + 0xa0);
        DC_MEMBER(MotionFileInfo, motData, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = get(w.infoPack);
        r[5] = r[19];
        r[6] = r[23];
        if (call.callGuest(8, kGetPackFile, 0x13a548))
            return;
    file3:
        r[4].ud[0] = sx(call.sp() + 0xac);
        DC_MEMBER(MotionFileInfo, wgtData, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
        if (r[3].ud[0] == 0)
            DC_MEMBER(MotionFileInfo, bbpName, call.ram, call.sp() + 0x90) = 0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0])));
        if (r[3].ud[0] == 0)
            DC_MEMBER(MotionFileInfo, wgtName, call.ram, r[20].uw[0]) = 0;
        r[3].ud[0] = sx(DC_MEMBER(MotionFileInfo, bbpData, call.ram, r[21].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(DC_MEMBER(MotionFileInfo, motData, call.ram, r[17].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(MotionFileInfo, wgtData, call.ram, r[4].uw[0]));
                if (r[3].ud[0] == 0)
                    goto out;
            }
        }
        r[4] = r[16];
        r[5].ud[0] = get(w.infoMotionAlloc);
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, kCreateAnimeDataEX, 0x13a5a8))
            return;
    created:
        r[4].ud[0] = get(w.infoChara);
        r[7].ud[0] = sx(r[4].uw[0] + 0x2d0);
        r[3].ud[0] = sx(DC_FIELD(CCharacter, shadowFrameData, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[4].uw[0]));
            r[5] = r[16];
            r[6].ud[0] = get(w.infoAlloc);
            if (call.callGuest(8, kAnimeDataInit, 0x13a5d0))
                return;
        }
    initialised:
        r[3].ud[0] = get(w.infoChara);
        r[3].ud[0] = sx(DC_FIELD(CCharacter, shadowFrameData, call.ram, r[3].uw[0]));
        DC_FIELD(MotionSlot, frameInf, call.ram, r[16].uw[0]) = r[3].uw[0];
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x13a420, 0x13a4c4, 0x13a510, 0x13a52c, 0x13a548, 0x13a5a8, 0x13a5d0);

    // void CommandKEY_START(void **args): the motion's first key frame (args[0]), at chara + 0x3E0 + 4n.
    DC_ROUTINE(0x13a610, "CommandKEY_START__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[6].ud[0] = get(w.infoMotion);
        if (sd(r[6].ud[0]) < 0)
            return;
        r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1u : 0u;
        if (r[3].ud[0] == 0)
            return;
        w.infoKeyStart = as(sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]))));
        r[5].ud[0] = get(w.infoKeyStart);
        r[4].ud[0] = get(w.infoChara);
        r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
        DC_ELEMENT(CCharacter, motionKeyStart, call.ram, r[3].uw[0] + 0x3e0) = r[5].uw[0];
    }

    // void CommandKEY(void **args): the motion's next key (two ints and a float, args[0..2]), in 16-byte slots from
    // the motion allocator's free space (its base + its used count * 16, taken at the first key).
    DC_ROUTINE(0x13a660, "CommandKEY__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = get(w.infoKeys);
        if (r[3].ud[0] == 0)
        {
            r[6].ud[0] = get(w.infoMotionAlloc);
            r[5].ud[0] = sx(DC_FIELD(CDataAlloc2, used, call.ram, r[6].uw[0]) << 4);
            r[3].ud[0] = sx(DC_FIELD(CDataAlloc2, base, call.ram, r[6].uw[0]) + r[5].uw[0]);
            w.infoKeys = as(r[3].ud[0]);
        }
        r[3].ud[0] = get(w.infoKeyCount);
        r[5].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = get(w.infoKeys);
        r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[5].uw[0]) = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        word(call, r[5].uw[0] + 4) = word(call, word(call, r[4].uw[0] + 4));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 8));
        call.ctx->fu[0] = word(call, r[3].uw[0]);
        word(call, r[5].uw[0] + 8) = call.ctx->fu[0];
        w.infoKeyCount = as(sx(static_cast<uint32_t>(w.infoKeyCount) + 1));
        r[3].ud[0] = get(w.infoKeyCount);
        w.infoKeyLast = as(r[3].ud[0]);
    }

    // void CommandMOTION_END(void **args): the motion's keys closed (with keys): their space taken from the motion
    // allocator, an end key (-1, -1, -1.0f) after the last, and the motion type (and its shadow's) pointed at them
    // (+0x64; +0x10 the first key's frame as a float, +0x18 the speed 1.0, +0x24..0x2C cleared); the motion's last
    // key frame (first + count) at chara + 0x400 + 4n. s0 the motion type.
    DC_ROUTINE(0x13a6e0, "CommandMOTION_END__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        // A motion type pointed at the keys.
        const auto point = [&](uint32_t type) {
            r[3].ud[0] = get(w.infoKeys);
            word(call, type + 0x64) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, type + 0x64));
            word(call, type + 0x10) = bozo::ps2f::fromInt(word(call, r[3].uw[0]));
            f[0] = word(call, call.gpRelative(-0x7f80));
            word(call, type + 0x18) = f[0];
            word(call, type + 0x24) = 0;
            word(call, type + 0x28) = 0;
            word(call, type + 0x2c) = 0;
        };
        // The key slot past the last one.
        const auto endKey = [&] {
            r[3].ud[0] = get(w.infoKeyLast);
            r[3].ud[0] = sx((r[3].uw[0] << 4) + r[4].uw[0]);
        };
        if (call.from == 0x13a748)
            goto allocated;
        call.open(0x20, saves);
        r[4].ud[0] = get(w.infoMotion);
        if (sd(r[4].ud[0]) < 0)
            goto out;
        r[1].ud[0] = sd(r[4].ud[0]) < 8 ? 1u : 0u;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = get(w.infoKeys);
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = get(w.infoChara);
        r[16].ud[0] = sx(DC_ELEMENT(CCharacter, motionTypes, call.ram, ((r[4].uw[0] << 2) + r[3].uw[0]) + 0xc20));
        r[2].ud[0] = sx(((static_cast<uint32_t>(w.infoKeyLast) + 1) << 4) >> 4);
        r[5].ud[0] = sx(r[2].uw[0] + 1);
        r[4].ud[0] = get(w.infoMotionAlloc);
        if (call.callGuest(8, kAlloc, 0x13a748))
            return;
    allocated:
        r[5].ud[0] = sx(0xffffffff);
        r[3].ud[0] = get(w.infoKeyLast);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = get(w.infoKeys);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[5].uw[0];
        r[4].ud[0] = get(w.infoKeys);
        endKey();
        word(call, r[3].uw[0] + 4) = r[5].uw[0];
        r[5].ud[0] = sx(0xbf800000); // -1.0f
        r[4].ud[0] = get(w.infoKeys);
        endKey();
        word(call, r[3].uw[0] + 8) = r[5].uw[0];
        point(r[16].uw[0]);
        r[3].ud[0] = get(w.infoShadowMotion);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = get(w.infoChara);
            r[3].ud[0] = get(w.infoMotion);
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[4].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CCharacter, shadowMotionTypes, call.ram, r[3].uw[0] + 0xc40));
            point(r[4].uw[0]);
        }
        r[4].ud[0] = get(w.infoKeyStart);
        r[3].ud[0] = get(w.infoKeyCount);
        r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = get(w.infoChara);
        r[3].ud[0] = get(w.infoMotion);
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[4].uw[0]);
        DC_ELEMENT(CCharacter, motionKeyEnd, call.ram, r[3].uw[0] + 0x400) = r[5].uw[0];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13a6e0, 0x13a748);

    // void CommandCLOTH(void **args): a cloth from the pack's file args[0] (InitCloth on the model, in the motion
    // allocator, its input at sp + 0x10), added to the character's cloths (chara + 0xC74).
    DC_ROUTINE(0x13a840, "CommandCLOTH__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13a85c: goto found;
        case 0x13a89c: goto made;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = get(w.infoPack);
        r[6].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, kGetPackFile, 0x13a85c))
            return;
    found:
        if (r[2].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(call.sp() + 0x14);
        DC_MEMBER(InputText, size, call.ram, r[3].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x18);
        DC_MEMBER(InputText, pos, call.ram, r[4].uw[0]) = 0;
        DC_MEMBER(InputText, text, call.ram, call.sp() + 0x10) = r[2].uw[0];
        DC_MEMBER(InputText, size, call.ram, r[3].uw[0]) = word(call, call.sp() + 0x1c);
        DC_MEMBER(InputText, pos, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = get(w.infoChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = get(w.infoMotionAlloc);
        if (call.callGuest(8, 0x13f9c0, 0x13a89c)) // InitCloth
            return;
    made:
        r[5].ud[0] = get(w.infoChara);
        r[3].ud[0] = get(w.infoClothCount);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        DC_ELEMENT(CCharacter, clothSlots, call.ram, DC_FIELD(CCharacter, cloths, call.ram, r[5].uw[0]) + r[4].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(static_cast<uint32_t>(w.infoClothCount) + 1);
        w.infoClothCount = as(r[3].ud[0]);
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13a840, 0x13a85c, 0x13a89c);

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
    DC_ROUTINE(0x13aa50, "CommandIMG__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13aaa4: goto found;
        case 0x13aac8: goto allocated;
        case 0x13aaf0: goto out;
        default: break;
        }
        call.open(0x40, saves);
        r[3].ud[0] = get(w.infoAllocD);
        if (r[3].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(word(call, r[3].uw[0]));
        if (sd(r[17].ud[0]) < 0)
            goto out;
        r[3].ud[0] = sd(r[17].ud[0]) < 4 ? 1u : 0u;
        if (r[3].ud[0] == 0)
            goto out;
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 4));
        r[4].ud[0] = get(w.infoPack);
        r[6].ud[0] = sx(call.sp() + 0x3c);
        if (call.callGuest(8, kGetPackFile, 0x13aaa4))
            return;
    found:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(CommandIMGFrame, fileSize, call.ram, call.sp() + 0x3c)) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 1);
        r[4].ud[0] = get(w.infoAllocD);
        if (call.callGuest(8, kAlloc, 0x13aac8))
            return;
    allocated:
        r[3].ud[0] = sx(kTextures + (r[17].uw[0] << 2));
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(DC_MEMBER(CommandIMGFrame, fileSize, call.ram, call.sp() + 0x3c));
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[5] = r[16];
        if (call.callGuest(8, kMemcpy, 0x13aaf0))
            return;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x13aa50, 0x13aaa4, 0x13aac8, 0x13aaf0);

    // void CommandIMG_END(void **args): the textures named (IMG) loaded. The character's first texture is the
    // first name when none was given; the four names go to chara + 0xC4.., and the given ones, each with the
    // texture block, to a LOADTEXTURE_INFO2 list at sp + 0x10 (12 bytes each, ended by zeros) loaded into the block
    // (CTextureManager at 0x1C75870: LoadTextureBlockEX, the block deleted first unless kept). Then the file's
    // texture animations (CTextureAnime::LoadCFGFile at chara + 0xDC).
    DC_ROUTINE(0x13ab10, "CommandIMG_END__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13ab5c: goto name;
        case 0x13ac00: goto deleted;
        case 0x13ac18: goto loaded;
        case 0x13ac38: goto out;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x14) = 0;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x18) = 0;
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x10) = 0;
        r[6] = r[0];
        r[3].ud[0] = get(w.infoChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, texName0, call.ram, r[3].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[1].ud[0] = 0x1c80000;
            r[3].ud[0] = sx(word(call, kTextures));
            if (r[3].ud[0] == 0)
                word(call, kTextures) = r[4].uw[0];
        }
        r[5] = r[0];
        for (;;)
        {
            r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1u : 0u;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13ab5c))
                return;
        name:
            r[7].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(kTextures);
            r[8].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[4].ud[0] = sx(word(call, r[8].uw[0]));
            r[3].ud[0] = get(w.infoChara);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            DC_MEMBER(CCharacter, texName0, call.ram, r[3].uw[0] + 0xc4) = r[4].uw[0];
            r[7].ud[0] = sx(word(call, r[8].uw[0]));
            if (r[7].ud[0] != 0)
            {
                r[4].ud[0] = get(w.infoTextureBlock);
                r[3].ud[0] = sx((((r[6].uw[0] << 1) + r[6].uw[0]) << 2) + call.sp());
                DC_MEMBER(CommandIMGEndFrame, textures[0].slot, call.ram, r[3].uw[0] + 0x14) = r[4].uw[0];
                DC_MEMBER(CommandIMGEndFrame, textures[0].value, call.ram, r[3].uw[0] + 0x18) = 0;
                DC_MEMBER(CommandIMGEndFrame, textures[0].name, call.ram, r[3].uw[0] + 0x10) = r[7].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 1);
            }
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        }
        r[3].ud[0] = sx((((r[6].uw[0] << 1) + r[6].uw[0]) << 2) + call.sp());
        DC_MEMBER(CommandIMGEndFrame, textures[0].slot, call.ram, r[3].uw[0] + 0x14) = 0;
        DC_MEMBER(CommandIMGEndFrame, textures[0].value, call.ram, r[3].uw[0] + 0x18) = 0;
        DC_MEMBER(CommandIMGEndFrame, textures[0].name, call.ram, r[3].uw[0] + 0x10) = 0;
        if (sd(r[6].ud[0]) <= 0)
            goto loaded;
        r[2].ud[0] = get(w.infoKeepTextures);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
            r[5].ud[0] = get(w.infoTextureBlock);
            if (call.callGuest(8, 0x133700, 0x13ac00)) // CTextureManager::DeleteTextureBlock
                return;
        }
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = get(w.infoTextureBlock);
        r[6].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x1340c0, 0x13ac18)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        r[5].ud[0] = get(w.infoFile);
        if (r[5].ud[0] == 0)
            goto out;
        r[2].ud[0] = get(w.infoChara);
        r[4].ud[0] = sx(r[2].uw[0] + 0xdc);
        r[6].ud[0] = get(w.infoFileSize);
        if (call.callGuest(8, 0x167bc0, 0x13ac38)) // CTextureAnime::LoadCFGFile
            return;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x13ab10, 0x13ab5c, 0x13ac00, 0x13ac18, 0x13ac38);

    // void CommandFOOT(void **args): a foot sound for the motion being read (CCharacter::SetFootSound(f, f, motion)).
    DC_ROUTINE(0x13ac50, "CommandFOOT__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x13ac78)
            goto out;
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 4));
        r[4].ud[0] = get(world().infoChara);
        call.ctx->fu[12] = word(call, r[3].uw[0]);
        call.ctx->fu[13] = word(call, r[2].uw[0]);
        r[5].ud[0] = get(world().infoMotion);
        if (call.callGuest(8, 0x1380e0, 0x13ac78))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13ac50, 0x13ac78);

    // void CommandEVENT(void **args): an event for the motion being read (CCharacter::SetEvent(frame, kind, arg,
    // motion)), unless its kind is negative.
    DC_ROUTINE(0x13ac90, "CommandEVENT__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x13acc8)
            goto out;
        call.open(0x10, saves);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 4));
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        if (sd(r[5].ud[0]) < 0)
            goto out;
        r[3].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 8));
        r[4].ud[0] = get(world().infoChara);
        call.ctx->fu[12] = word(call, r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        r[7].ud[0] = get(world().infoMotion);
        if (call.callGuest(8, 0x138240, 0x13acc8))
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13ac90, 0x13acc8);

    // CMainChara::Draw(): it calls CCharacter::Draw.
    DC_ROUTINE(0x139ca0, "Draw__10CMainCharaFv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x139cb0: goto L139cb0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x139310, 0x139cb0)) // CCharacter::Draw
            return;
    L139cb0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x139ca0, 0x139cb0);

    // CMainChara::Initialize(): it calls CCharacter::Initialize.
    DC_ROUTINE(0x139cc0, "Initialize__10CMainCharaFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x139cd8: goto L139cd8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1399d0, 0x139cd8)) // CCharacter::Initialize
            return;
    L139cd8:
        DC_FIELD(CMainChara, word11B0, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMainChara, word11B4, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMainChara, word11B8, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMainChara, word11C0, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMainChara, word11C4, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMainChara, word11C8, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMainChara, word11CC, call.ram, r[16].uw[0]) = 0;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x139cc0, 0x139cd8);

    // GetArg(input_str &, int *, void **): it calls SkipSpace, CheckChar, strcpy, atoi, atof, dptofp.
    DC_ROUTINE(0x13ace0, "GetArg__FR9input_strPiPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13ad30: goto L13ad30;
        case 0x13ad48: goto L13ad48;
        case 0x13ad80: goto L13ad80;
        case 0x13adf8: goto L13adf8;
        case 0x13ad94: goto L13ad94;
        case 0x13ae6c: goto L13ae6c;
        case 0x13aec4: goto L13aec4;
        case 0x13aed8: goto L13aed8;
        case 0x13af24: goto L13af24;
        case 0x13af44: goto L13af44;
        case 0x13afa8: goto L13afa8;
        case 0x13afb4: goto L13afb4;
        case 0x13ad70: goto L13ad70;
        default: break;
        }
        call.open(0x180, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[2].ud[0] = sx(word(call, r[5].uw[0]));
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            if (call.callGuest(8, 0x13b170, 0x13ad30)) // SkipSpace
                return;
        L13ad30:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L13afec;
            }
            r[19] = {};
            for (;;)
            {
            L13ad48:
                r[2] = r[19];
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                r[2].ud[0] = sx(word(call, r[17].uw[0] + (r[2].uw[0] << 2)));
                if (sd(r[2].ud[0]) < 0)
                    break;
                if (call.checkpoint(32, 0x13ad48))
                    return;
            }
            r[21] = {};
            goto L13afd8;
            for (;;)
            {
            L13ad70:
                r[22] = {};
                r[4] = r[18];
                if (call.callGuest(8, 0x13b170, 0x13ad80)) // SkipSpace
                    return;
            L13ad80:
                if (r[2].ud[0] == 0)
                {
                    r[2] = {};
                    goto L13afec;
                }
            L13ad94:
                r[3].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[18].uw[0]));
                r[20].ud[0] = byte(call, DC_FIELD(InputText, text, call.ram, r[18].uw[0]) + r[3].uw[0]);
                DC_FIELD(InputText, pos, call.ram, r[18].uw[0]) = r[3].uw[0] + 0x1;
                r[3].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(InputText, pos, call.ram, r[18].uw[0]))) ? 1 : 0;
                r[2].ud[0] = 1;
                if (r[1].ud[0] != 0) r[2].ud[0] = 0;
                if (r[2].ud[0] == 0)
                {
                    r[2] = {};
                    goto L13afec;
                }
                r[2].ud[0] = 0x2c;
                if (r[20].ud[0] != r[2].ud[0])
                {
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[20].ud[0] << 56) >> 56);
                    if (call.callGuest(8, 0x13b210, 0x13adf8)) // CheckChar
                        return;
                L13adf8:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                        DC_ELEMENT(InfoGetArgFrame, token, call.ram, r[2].uw[0] + 0x80) = static_cast<uint8_t>(r[20].uw[0]);
                        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                        if (call.checkpoint(32, 0x13ad94))
                            return;
                        goto L13ad94;
                    }
                }
                DC_ELEMENT(InfoGetArgFrame, token, call.ram, (r[22].uw[0] + call.sp()) + 0x80) = static_cast<uint8_t>(0);
                r[20].ud[0] = sx(r[21].uw[0] << 2);
                r[3].ud[0] = sx(word(call, r[17].uw[0] + r[20].uw[0]));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[22].ud[0] = 1;
                    if (r[3].ud[0] != r[22].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L13afc8;
                        }
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(InfoGetArgFrame, token[0], call.ram, call.sp() + 0x80)));
                        r[2].ud[0] = 0x22;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L13afec;
                        }
                    L13ae6c:
                        r[4].ud[0] = sx((r[22].uw[0] + call.sp()) + 0x80);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                        r[2].ud[0] = 0x22;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
                        }
                        else
                        {
                            if (r[3].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(0xffffffff);
                                goto L13afec;
                            }
                            r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                            if (call.checkpoint(32, 0x13ae6c))
                                return;
                            goto L13ae6c;
                        }
                        r[2].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x81);
                        if (call.callGuest(8, 0x105568, 0x13aec4)) // strcpy
                            return;
                    L13aec4:
                        goto L13afd4;
                    }
                    r[22] = {};
                    goto L13af08;
                    for (;;)
                    {
                    L13aed8:
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
                        r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                                goto L13af04;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        goto L13afec;
                    L13af04:
                        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                    L13af08:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(InfoGetArgFrame, token, call.ram, (r[22].uw[0] + call.sp()) + 0x80)));
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x13aed8))
                            return;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x100238, 0x13af24)) // atoi
                        return;
                L13af24:
                    r[3].ud[0] = sx(word(call, r[16].uw[0] + r[20].uw[0]));
                    word(call, r[3].uw[0]) = r[2].uw[0];
                }
                else
                {
                    r[22] = {};
                    goto L13af8c;
                    for (;;)
                    {
                    L13af44:
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
                        r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                                goto L13af88;
                        }
                        r[2].ud[0] = 0x2e;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x2d;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = sx(0xffffffff);
                                goto L13afec;
                            }
                        }
                    L13af88:
                        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                    L13af8c:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(InfoGetArgFrame, token, call.ram, (r[22].uw[0] + call.sp()) + 0x80)));
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x13af44))
                            return;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x100218, 0x13afa8)) // atof
                        return;
                L13afa8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x13afb4)) // dptofp
                        return;
                L13afb4:
                    r[2].ud[0] = sx(word(call, r[16].uw[0] + r[20].uw[0]));
                    word(call, r[2].uw[0]) = f[0];
                    goto L13afd4;
                L13afc8:
                    r[2].ud[0] = sx(0xffffffff);
                    goto L13afec;
                }
            L13afd4:
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L13afd8:
                r[2].ud[0] = sd(r[21].ud[0]) < sd(sx(r[19].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13ad70))
                    return;
            }
            r[2].ud[0] = 1;
        }
    L13afec:
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x13ace0, 0x13ad30, 0x13ad48, 0x13ad80, 0x13adf8, 0x13ad94, 0x13ae6c, 0x13aec4, 0x13aed8, 0x13af24,
               0x13af44, 0x13afa8, 0x13afb4, 0x13ad70);
}
