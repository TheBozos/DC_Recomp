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

    namespace
    { // "%s not found" (the pack has no such file)

    }

    // void ReadInfo(CCharacter *chara, uint *pack, char *name, CDataAlloc2<1> *alloc, CDataAlloc2<1> *motionAlloc,
    // CDataAlloc2<1> *c, int textureBlock, CDataAlloc2<1> *d, int flags, int keepTextures): the info file `name` of
    // the pack read into the character. Every shared word starts afresh (the arguments, the counts 0, the name lists
    // and textures emptied); a missing file is printed. The file is preprocessed (PreProcess, SkipSpace), then each
    // command's arguments are read (GetArg, into 16 buffers of 256 bytes at sp + 0x20, their pointers at sp + 0x1020)
    // and its handler called; an unknown command is skipped, bad arguments printed. s0 name; the input at sp + 0x1068,
    // the file's size at sp + 0x1078, the command's index at sp + 0x107C.
    DC_FUNCTION(0x139d10, "ReadInfo__FP10CCharacterPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>iP14CDataAlloc2<1>ii", void, ReadInfo, (Pointer<CCharacter> chara2, Pointer<int> pack, Pointer<char> name, int alloc, int motionAlloc, int c, int textureBlock, int d, int flags, int keepTextures))
    {
        Frame<0x1080> frame;
        Pointer<ReadInfoFrame> readInfoFrame(frame + 0x0);
        Pointer<InputText> inputText(frame + 0x1068);
        World &w = world();
        w.infoFlags = flags;
        w.infoAlloc = alloc;
        w.infoMotionAlloc = Pointer<CDataAlloc2>(motionAlloc);
        w.infoAllocC = c;
        w.infoAllocD = d;
        w.infoChara = chara2;
        w.infoPack = pack;
        w.infoVertexAnime = 0;
        w.infoShadowVertexAnime = 0;
        w.infoKeyLast = 0;
        w.infoKeyStart = 0;
        w.infoKeyCount = 0;
        w.infoKeys = nullptr;
        w.infoClothCount = 0;
        w.infoMotion = 0;
        w.infoShadowMotion = 0;
        w.infoTextureBlock = textureBlock;
        *alloc_mdt = 0;
        *alloc_dbuff = 0;
        *alloc_smdt = 0;
        *alloc_sdbuff = 0;
        w.infoMdtCount = 0;
        w.infoDbuffCount = 0;
        w.infoShadowMdtCount = 0;
        w.infoShadowDbuffCount = 0;
        w.infoUnusedA = 0;
        w.infoKeepTextures = keepTextures;
        for (int i = 0; turn(i < 4); i++)
            load_img[i] = 0;
        w.infoUnusedB = 0;
        if (!chara2)
            return;
        int packFile = GetPackFile2(pack, name, AddressOf(readInfoFrame, fileSize));
        if (!packFile)
        {
            printf(0x299048 /* "%s not found" */, name);
            return;
        }
        w.infoFile = packFile;
        int fileSize = readInfoFrame->fileSize;
        w.infoFileSize = fileSize;
        inputText->size = 0;
        inputText->pos = 0;
        *inputText = {packFile, fileSize, 0};
        PreProcess(inputText);
        SkipSpace(inputText);
        for (int arg = 0; turn(arg < 16); arg++)
            readInfoFrame->args[arg] = int(AddressOf(readInfoFrame, argBuffers[arg * 256]).address);
        while (turn(SearchCommand(inputText, AddressOf(readInfoFrame, command))))
        {
            int command = readInfoFrame->command;
            if (command < 19 && command >= 0)
            {
                int arg = GetArg(inputText, AddressOf(Command + command, argKinds[0]), AddressOf(readInfoFrame, args[0]));
                if (!arg)
                    return;
                if (arg < 0)
                    printf(0x299058 /* "error!! at %s\n" */, Command[int(readInfoFrame->command)].name);
                callAt<void>(CommandExe[int(readInfoFrame->command)], frame + 0x1020);
            }
        }
    }

    // void CommandVERTEX_ANIME(void **args), CommandSHADOW_VERTEX_ANIME: whether the model (or its shadow) has
    // vertex animation.
    DC_FUNCTION(0x139f70, "CommandVERTEX_ANIME__FPPv", void, CommandVERTEX_ANIME, (Pointer<Pointer<int>> args))
    {
        world().infoVertexAnime = **args;
    }

    DC_FUNCTION(0x139f90, "CommandSHADOW_VERTEX_ANIME__FPPv", void, CommandSHADOW_VERTEX_ANIME, (Pointer<Pointer<int>> args))
    {
        world().infoShadowVertexAnime = **args;
    }

    // void CommandMODEL(void **args): the character's model. Its virtual 0xC4 first (the old one let go); then the
    // pack's file args[0] loaded (LoadMDSFile, its kind 6 with vertex animation, 0x12 with flag 0x10, else the
    // flags; with the MDT and double-buffer name lists when ALLOC_... gave any) into chara + 0xBC, and the info file
    // copied into the allocator (its size in quadwords + 1) at chara + 0xD4, its size at chara + 0xD8. s1 args,
    // s0 the kind; the name lists' pointers at sp + 0x30 and sp + 0x60.
    DC_FUNCTION(0x139fb0, "CommandMODEL__FPPv", void, CommandMODEL, (Pointer<Pointer<int>> args))
    {
        Frame<0x90> frame;
        Pointer<CommandModelFrame> commandModelFrame(frame + 0x0);
        World &w = world();
        Pointer<CCharacter> infoChara = w.infoChara;
        infoChara->vtable->initialize(infoChara);
        int infoFlags = w.infoFlags;
        int attr = infoFlags;
        if (w.infoVertexAnime)
            attr = 6;
        if (infoFlags & 16)
            attr = 18;
        int packFile = GetPackFile2(w.infoPack, *args, 0);
        if (!packFile)
        {
            printf(0x299048 /* "%s not found" */, *args);
            return;
        }
        int infoDbuffCount = w.infoDbuffCount;
        Pointer<CFrameVu1> loadMDSFile;
        if (infoDbuffCount <= 0 && w.infoMdtCount <= 0)
            loadMDSFile = LoadMDSFile2(packFile, w.infoAlloc, attr, 0, 0);
        else
        {
            int mdtName;
            for (mdtName = 0; turn(mdtName < w.infoMdtCount); mdtName++)
                commandModelFrame->mdtNames[mdtName] = (alloc_mdt + mdtName * 16).address;
            commandModelFrame->mdtNames[mdtName] = 0;
            int dbuffName;
            for (dbuffName = 0; turn(dbuffName < infoDbuffCount); dbuffName++)
                commandModelFrame->dbuffNames[dbuffName] = (alloc_dbuff + dbuffName * 16).address;
            commandModelFrame->dbuffNames[dbuffName] = 0;
            loadMDSFile = LoadMDSFile2(packFile, w.infoAlloc, 0, AddressOf(commandModelFrame, dbuffNames[0]), AddressOf(commandModelFrame, mdtNames[0]));
        }
        w.infoChara->rootFrame = loadMDSFile.as<CFrame>();
        int n1_Alloc = CDataAlloc2_1_Alloc(w.infoAlloc, (w.infoFileSize >> 4) + 1);
        w.infoChara->infoCopy = n1_Alloc;
        w.infoChara->infoSize = w.infoFileSize;
        memcpy(w.infoChara->infoCopy, w.infoFile, w.infoFileSize);
    }

    // void CommandSHADOW_MODEL(void **args): the shadow's model, the pack's file args[0] loaded (kind 8, 0xE with
    // vertex animation) into chara + 0xC0. s1 args, s0 the kind.
    DC_FUNCTION(0x13a190, "CommandSHADOW_MODEL__FPPv", void, CommandSHADOW_MODEL, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int attr = 8;
        if (w.infoShadowVertexAnime)
            attr = 14;
        int packFile = GetPackFile2(w.infoPack, *args, 0);
        if (!packFile)
        {
            printf(0x299048 /* "%s not found" */, *args);
            return;
        }
        Pointer<CFrameVu1> loadMDSFile = LoadMDSFile2(packFile, w.infoAlloc, attr, 0, 0);
        w.infoChara->partFrame = loadMDSFile.as<CFrame>();
    }

    // void CommandMOTION(void **args): motion args[0] (of 8; with a model): its events cleared, its type (chara +
    // 0xC20 + 4n, motion 0's built in, the others at chara + 0x420 + 0x80n) emptied, and its animation made from the
    // pack's three files args[1..3] (CreateAnimeDataEX: a MOTION_FILE_INFO at sp + 0x90, a name and its file and
    // size for each, a name dropped when its file is missing); the model's frame data the first time
    // (AnimeDataInit, chara + 0x2CC). The keys start afresh. s0 the motion type, s1..s2 the names, s3..s7 the
    // info's words.
    DC_FUNCTION(0x13a230, "CommandMOTION__FPPv", void, CommandMOTION, (Pointer<Pointer<int>> args))
    {
        Frame<0xc0> frame;
        Pointer<MotionFileInfo> motionFileInfo(frame + 0x90);
        Pointer<int> packFile(frame + 0xa4);
        Pointer<int> packFile2(frame + 0xb0);
        World &w = world();
        Pointer<CCharacter> infoChara = w.infoChara;
        if (!infoChara->rootFrame)
            return;
        w.infoMotion = **args;
        CCharacter_ClearEvent(infoChara, w.infoMotion);
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        if (infoMotion > 0)
        {
            Pointer<CCharacter> infoChara2 = w.infoChara;
            infoChara2->motionTypes[infoMotion] = AddressOf(infoChara2, gap420[infoMotion * 128]).as<MotionSlot>();
        }
        Pointer<MotionSlot> motionTypes = w.infoChara->motionTypes[w.infoMotion];
        memset(motionTypes, 0, 128);
        int motName = args[1].address;
        int bbpName = args[2].address;
        int wgtName = args[3].address;
        motionFileInfo->motName = motName;
        motionFileInfo->bbpName = Pointer<uint8_t>(bbpName);
        motionFileInfo->wgtName = Pointer<uint8_t>(wgtName);
        motionFileInfo->bbpSize = 0;
        *packFile = 0;
        *packFile2 = 0;
        motionFileInfo->bbpData = GetPackFile2(w.infoPack, bbpName, AddressOf(motionFileInfo, bbpSize));
        motionFileInfo->motData = Pointer<MotFileList>(GetPackFile2(w.infoPack, motName, packFile));
        motionFileInfo->wgtData = Pointer<MotFileList>(GetPackFile2(w.infoPack, wgtName, packFile2));
        if (!motionFileInfo->bbpSize)
            motionFileInfo->bbpName = nullptr;
        if (!*packFile)
            motionFileInfo->motName = 0;
        if (!*packFile2)
            motionFileInfo->wgtName = nullptr;
        CreateAnimeDataEX(motionTypes, w.infoMotionAlloc, motionFileInfo);
        Pointer<CCharacter> infoChara2 = w.infoChara;
        int n = int(AddressOf(infoChara2, frameData).address);
        if (!infoChara2->frameData)
            AnimeDataInit(infoChara2->rootFrame, motionTypes, w.infoAlloc, n);
        motionTypes->frameInf = w.infoChara->frameData;
        w.infoKeyLast = 0;
        w.infoKeyCount = 0;
        w.infoKeys = nullptr;
    }

    // void CommandSHADOW_MOTION(void **args): the motion being read, for the shadow (with a shadow model): its type
    // (chara + 0xC40 + 4n, the others at chara + 0x820 + 0x80n) emptied, marked as having a shadow, and its animation
    // made from the pack's files args[0..2] when any is there (a name dropped when empty); the shadow's frame data the
    // first time (chara + 0x2D0). s0 the motion type, s1..s3 the names, then the info's words.
    DC_FUNCTION(0x13a420, "CommandSHADOW_MOTION__FPPv", void, CommandSHADOW_MOTION, (Pointer<Pointer<int>> args))
    {
        Frame<0xc0> frame;
        Pointer<MotionFileInfo> motionFileInfo(frame + 0x90);
        Pointer<int> packFile(frame + 0xa4);
        Pointer<int> packFile2(frame + 0xb0);
        World &w = world();
        Pointer<CCharacter> infoChara = w.infoChara;
        if (!infoChara->partFrame)
            return;
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        if (infoMotion > 0)
            infoChara->shadowMotionTypes[infoMotion] = AddressOf(infoChara, gap420[infoMotion * 128 + 1024]).as<MotionSlot>();
        Pointer<MotionSlot> shadowMotionTypes = w.infoChara->shadowMotionTypes[w.infoMotion];
        memset(shadowMotionTypes, 0, 128);
        w.infoShadowMotion = 1;
        int motName = args->address;
        Pointer<uint8_t> bbpName = args[1].as<uint8_t>();
        Pointer<uint8_t> wgtName = args[2].as<uint8_t>();
        motionFileInfo->bbpSize = 0;
        *packFile = 0;
        *packFile2 = 0;
        motionFileInfo->motName = motName;
        motionFileInfo->bbpName = bbpName;
        motionFileInfo->wgtName = wgtName;
        motionFileInfo->bbpData = GetPackFile2(w.infoPack, bbpName, AddressOf(motionFileInfo, bbpSize));
        motionFileInfo->motData = Pointer<MotFileList>(GetPackFile2(w.infoPack, motName, packFile));
        motionFileInfo->wgtData = Pointer<MotFileList>(GetPackFile2(w.infoPack, wgtName, packFile2));
        if (!*bbpName)
            motionFileInfo->bbpName = nullptr;
        if (!*wgtName)
            motionFileInfo->wgtName = nullptr;
        if (!motionFileInfo->bbpData && !motionFileInfo->motData && !motionFileInfo->wgtData)
            return;
        CreateAnimeDataEX(shadowMotionTypes, w.infoMotionAlloc, motionFileInfo);
        Pointer<CCharacter> infoChara2 = w.infoChara;
        int n = int(AddressOf(infoChara2, shadowFrameData).address);
        if (!infoChara2->shadowFrameData)
            AnimeDataInit(infoChara2->partFrame, shadowMotionTypes, w.infoAlloc, n);
        shadowMotionTypes->frameInf = w.infoChara->shadowFrameData;
    }

    // void CommandKEY_START(void **args): the motion's first key frame (args[0]), at chara + 0x3E0 + 4n.
    DC_FUNCTION(0x13a610, "CommandKEY_START__FPPv", void, CommandKEY_START, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        w.infoKeyStart = **args;
        w.infoChara->motionKeyStart[infoMotion] = w.infoKeyStart;
    }

    // void CommandKEY(void **args): the motion's next key (two ints and a float, args[0..2]), in 16-byte slots from
    // the motion allocator's free space (its base + its used count * 16, taken at the first key).
    DC_FUNCTION(0x13a660, "CommandKEY__FPPv", void, CommandKEY, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        if (!w.infoKeys)
        {
            Pointer<CDataAlloc2> infoMotionAlloc = w.infoMotionAlloc;
            w.infoKeys = Pointer<int>(infoMotionAlloc->base + (infoMotionAlloc->used << 4));
        }
        Pointer<int> infoKeys = w.infoKeys;
        int infoKeyCount = w.infoKeyCount;
        infoKeys[infoKeyCount * 4] = **args;
        infoKeys[infoKeyCount * 4 + 1] = *args[1];
        infoKeys[infoKeyCount * 4 + 2] = *args[2];
        w.infoKeyCount++;
        w.infoKeyLast = w.infoKeyCount;
    }

    // void CommandMOTION_END(void **args): the motion's keys closed (with keys): their space taken from the motion
    // allocator, an end key (-1, -1, -1.0f) after the last, and the motion type (and its shadow's) pointed at them
    // (+0x64; +0x10 the first key's frame as a float, +0x18 the speed 1.0, +0x24..0x2C cleared); the motion's last
    // key frame (first + count) at chara + 0x400 + 4n. s0 the motion type.
    DC_FUNCTION(0x13a6e0, "CommandMOTION_END__FPPv", void, CommandMOTION_END, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        // A motion type pointed at the keys.
        // The key slot past the last one.
        int infoMotion = w.infoMotion;
        if (infoMotion < 0)
            return;
        if (infoMotion >= 8)
            return;
        if (!w.infoKeys)
            return;
        Pointer<MotionSlot> motionTypes = w.infoChara->motionTypes[infoMotion];
        CDataAlloc2_1_Alloc(w.infoMotionAlloc, (uint32_t((w.infoKeyLast + 1) << 4) >> 4) + 1);
        w.infoKeys[w.infoKeyLast * 4] = -1;
        w.infoKeys[w.infoKeyLast * 4 + 1] = -1;
        w.infoKeys[w.infoKeyLast * 4 + 2] = 0xbf800000;
        motionTypes->motionInfo = w.infoKeys.as<MotionInfo>();
        motionTypes->state.time = Float(motionTypes->motionInfo->startFrame);
        motionTypes->state.blendStep = 0.1f;
        motionTypes->state.motion = 0;
        motionTypes->state.motionPlaying = 0;
        motionTypes->state.blending = 0;
        if (w.infoShadowMotion)
        {
            uint32_t shadowMotionTypes = w.infoChara->shadowMotionTypes[w.infoMotion].address;
            *Pointer<uint32_t>(shadowMotionTypes + 100) = w.infoKeys.address;
            *Pointer<uint32_t>(shadowMotionTypes + 16) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(shadowMotionTypes + 100)))).bits;
            *Pointer<uint32_t>(shadowMotionTypes + 24) = 0x3dcccccd;
            *Pointer<uint32_t>(shadowMotionTypes + 36) = 0;
            *Pointer<uint32_t>(shadowMotionTypes + 40) = 0;
            *Pointer<uint32_t>(shadowMotionTypes + 44) = 0;
        }
        w.infoChara->motionKeyEnd[w.infoMotion] = w.infoKeyStart + w.infoKeyCount;
    }

    // void CommandCLOTH(void **args): a cloth from the pack's file args[0] (InitCloth on the model, in the motion
    // allocator, its input at sp + 0x10), added to the character's cloths (chara + 0xC74).
    DC_FUNCTION(0x13a840, "CommandCLOTH__FPPv", void, CommandCLOTH, (Pointer<Pointer<int>> args))
    {
        Frame<0x20> frame;
        Pointer<InputText> inputText(frame + 0x10);
        Pointer<int> packFile2(frame + 0x1c);
        World &w = world();
        int packFile = GetPackFile2(w.infoPack, *args, packFile2);
        if (!packFile)
            return;
        inputText->size = 0;
        inputText->pos = 0;
        *inputText = {packFile, *packFile2, 0};
        int initCloth = InitCloth(w.infoChara->rootFrame, inputText, w.infoMotionAlloc);
        Element(CCharacter, clothSlots, int((w.infoChara->cloths + w.infoClothCount).address)) = Pointer<CCloth>(initCloth);
        w.infoClothCount++;
    }

    // void CommandBODY_SIZE(void **args): the character's size (three floats to chara + 0xB4, 0xB0, 0xB8).
    DC_FUNCTION(0x13a8d0, "CommandBODY_SIZE__FPPv", void, CommandBODY_SIZE, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.infoChara->shopTalkScale.bits = **args;
        w.infoChara->bodyRadius.bits = *args[1];
        w.infoChara->bodySizeC.bits = *args[2];
    }

    DC_FUNCTION(0x13a910, "CommandALLOC_MDT__FPPv", void, CommandALLOC_MDT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int infoMdtCount = w.infoMdtCount;
        if (infoMdtCount >= 8)
            return;
        w.infoMdtCount = infoMdtCount + 1;
        strcpy(alloc_mdt + infoMdtCount * 16, *args);
    }
    DC_FUNCTION(0x13a960, "CommandALLOC_DBUFF__FPPv", void, CommandALLOC_DBUFF, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int infoDbuffCount = w.infoDbuffCount;
        if (infoDbuffCount >= 8)
            return;
        w.infoDbuffCount = infoDbuffCount + 1;
        strcpy(alloc_dbuff + infoDbuffCount * 16, *args);
    }
    DC_FUNCTION(0x13a9b0, "CommandALLOC_SHADOW_MDT__FPPv", void, CommandALLOC_SHADOW_MDT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int infoShadowMdtCount = w.infoShadowMdtCount;
        if (infoShadowMdtCount >= 8)
            return;
        w.infoShadowMdtCount = infoShadowMdtCount + 1;
        strcpy(alloc_smdt + infoShadowMdtCount * 16, *args);
    }
    DC_FUNCTION(0x13aa00, "CommandALLOC_SHADOW_DBUFF__FPPv", void, CommandALLOC_SHADOW_DBUFF, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int infoShadowDbuffCount = w.infoShadowDbuffCount;
        if (infoShadowDbuffCount >= 8)
            return;
        w.infoShadowDbuffCount = infoShadowDbuffCount + 1;
        strcpy(alloc_sdbuff + infoShadowDbuffCount * 16, *args);
    }

    // void CommandIMG(void **args): texture args[0] (0..3), the pack's file args[1], copied into allocator d (its
    // size in quadwords + 1) when there is one; the copy's address is the texture's slot at 0x1C7B0B0. s1 the
    // texture, s0 the file; its size at sp + 0x3C.
    DC_FUNCTION(0x13aa50, "CommandIMG__FPPv", void, CommandIMG, (Pointer<Pointer<int>> args))
    {
        Frame<0x40> frame;
        Pointer<CommandIMGFrame> commandIMGFrame(frame + 0x0);
        World &w = world();
        if (!w.infoAllocD)
            return;
        int n = **args;
        if (n < 0)
            return;
        if (n >= 4)
            return;
        int packFile = GetPackFile2(w.infoPack, args[1], AddressOf(commandIMGFrame, fileSize));
        if (!packFile)
            return;
        load_img[n] = CDataAlloc2_1_Alloc(w.infoAllocD, (commandIMGFrame->fileSize >> 4) + 1);
        memcpy(load_img[n], packFile, commandIMGFrame->fileSize);
    }

    // void CommandIMG_END(void **args): the textures named (IMG) loaded. The character's first texture is the
    // first name when none was given; the four names go to chara + 0xC4.., and the given ones, each with the
    // texture block, to a LOADTEXTURE_INFO2 list at sp + 0x10 (12 bytes each, ended by zeros) loaded into the block
    // (CTextureManager at 0x1C75870: LoadTextureBlockEX, the block deleted first unless kept). Then the file's
    // texture animations (CTextureAnime::LoadCFGFile at chara + 0xDC).
    DC_FUNCTION(0x13ab10, "CommandIMG_END__FPPv", void, CommandIMG_END, (Pointer<Pointer<int>> args))
    {
        Frame<0x50> frame;
        Pointer<CommandIMGEndFrame> commandIMGEndFrame(frame + 0x0);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x10);
        World &w = world();
        textureFileEntry->slot = 0;
        textureFileEntry->value = 0;
        textureFileEntry->name = 0;
        int texture = 0;
        int texName0 = w.infoChara->texName0;
        if (texName0 && !*load_img)
            *load_img = texName0;
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CCharacter>(i * 4 + w.infoChara.address)->texName0 = load_img[i];
            int name = load_img[i];
            if (name)
            {
                commandIMGEndFrame->textures[texture].slot = w.infoTextureBlock;
                commandIMGEndFrame->textures[texture].value = 0;
                commandIMGEndFrame->textures[texture].name = name;
                texture++;
            }
        }
        commandIMGEndFrame->textures[texture].slot = 0;
        commandIMGEndFrame->textures[texture].value = 0;
        commandIMGEndFrame->textures[texture].name = 0;
        if (texture > 0)
        {
            if (!w.infoKeepTextures)
                CTextureManager_DeleteTextureBlock(TexManager, w.infoTextureBlock);
            CTextureManager_LoadTextureBlockEX(TexManager, w.infoTextureBlock, textureFileEntry);
        }
        int infoFile = w.infoFile;
        if (!infoFile)
            return;
        CTextureAnime_LoadCFGFile(AddressOf(w.infoChara, texAnime), infoFile, w.infoFileSize);
    }

    // void CommandFOOT(void **args): a foot sound for the motion being read (CCharacter::SetFootSound(f, f, motion)).
    DC_FUNCTION(0x13ac50, "CommandFOOT__FPPv", void, CommandFOOT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        CCharacter_SetFootSound(w.infoChara, asFloat(**args), asFloat(*args[1]), w.infoMotion);
    }

    // void CommandEVENT(void **args): an event for the motion being read (CCharacter::SetEvent(frame, kind, arg,
    // motion)), unless its kind is negative.
    DC_FUNCTION(0x13ac90, "CommandEVENT__FPPv", void, CommandEVENT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int kind = *args[1];
        if (kind < 0)
            return;
        CCharacter_SetEvent(w.infoChara, asFloat(**args), kind, *args[2], w.infoMotion);
    }

    // CMainChara::Draw(): it calls CCharacter::Draw.
    DC_FUNCTION(0x139ca0, "Draw__10CMainCharaFv", void, CMainChara_Draw, (Pointer<CMainChara> self))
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
    DC_FUNCTION(0x13ace0, "GetArg__FR9input_strPiPPv", int, GetArg, (Pointer<InputText> inputText, Pointer<int> a1, Pointer<Pointer<int>> args))
    {
        Frame<0x180> frame;
        Pointer<InfoGetArgFrame> infoGetArgFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        if (*a1 < 0)
            return 1;
        if (!SkipSpace(inputText))
            return 0;
        int i = 0;
        int n;
        do
        {
            n = i;
            i++;
        } while (turn(a1[n] >= 0));
        for (int i2 = 0; turn(i2 < i - 1); i2++)
        {
            int i3 = 0;
            if (!SkipSpace(inputText))
                return 0;
            do
            {
                int pos = inputText->pos;
                int token = *Pointer<uint8_t>(inputText->text + pos);
                inputText->pos = pos + 1;
                if (inputText->size < inputText->pos)
                    return 0;
                if (token == 44 || !CheckChar(int8_t(token)))
                    break;
                Pointer<InfoGetArgFrame>(i3 + bytes.address)->token[0] = token;
                i3++;
            } while (turn(true));
            Pointer<InfoGetArgFrame>(i3 + bytes.address)->token[0] = 0;
            int n2 = a1[i2];
            if (n2 != 2)
            {
                int i4 = 1;
                if (n2 != 1)
                {
                    if (n2)
                        return -1;
                    if (infoGetArgFrame->token[0] != 34)
                        return -1;
                    do
                    {
                        int token = infoGetArgFrame->token[i4];
                        if (token == 34)
                            break;
                        if (!token)
                            return -1;
                        i4++;
                    } while (turn(true));
                    infoGetArgFrame->token[i4] = 0;
                    strcpy(args[i2], AddressOf(infoGetArgFrame, token[1]));
                }
                else
                {
                    int i5 = 0;
                    for (;;)
                    {
                        int token = Pointer<InfoGetArgFrame>(i5 + bytes.address)->token[0];
                        if (!token)
                            break;
                        loopTurned();
                        int n3 = int8_t(token);
                        if (n3 < 48 || n3 >= 58)
                            return -1;
                        i5++;
                    }
                    int n3 = atoi(AddressOf(infoGetArgFrame, token[0]));
                    *args[i2] = n3;
                }
            }
            else
            {
                int i4 = 0;
                for (;;)
                {
                    int token = Pointer<InfoGetArgFrame>(i4 + bytes.address)->token[0];
                    if (!token)
                        break;
                    loopTurned();
                    int n3 = int8_t(token);
                    if ((n3 < 48 || n3 >= 58) && n3 != 46 && n3 != 45)
                        return -1;
                    i4++;
                }
                Float dptofp2 = dptofp(atof(AddressOf(infoGetArgFrame, token[0])));
                *args[i2] = dptofp2.bits;
            }
        }
        return 1;
    }
}
