// The event script's character file loads (_LOAD_CHR_FILE, _LOAD_SYNC): the files named on the script's stack read
// in the background one after another into the buffer at readBuffer's, each one's address in the table at
// 0x1D4A4D0 (16 slots, emptied first; each file's size rounded up to 64 bytes); _LOAD_SYNC waits for the reads and
// pushes the result. The "loading" flag between them left guest RAM for the native world (world.h: loadChrPending).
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
        constexpr uint32_t kFiles = 0x1d4a4d0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // int _LOAD_CHR_FILE(RS_STACKDATA *args, int count): see above; 1 (StartReadBG; each string argument's file name
    // (GetFileName into sp + 0x50) printed (0x29B0F0) and read (0x13EAB0, its size at sp + 0xDC)). s3 the
    // arguments, s2 their count, s1 the file, s0 where the next goes.
    DC_FUNCTION(0x18c350, "_LOAD_CHR_FILE__FP12RS_STACKDATAi", int, _LOAD_CHR_FILE, (int args, int count))
    {
        Frame<0xe0> frame;
        World &w = world();
        int n = args;
        StartReadBG();
        int readBuffer = w.readBuffer;
        for (int i = 0; turn(i < 16); i++)
            *Pointer<uint32_t>((i << 2) + kFiles) = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= count)
            {
                w.loadChrPending = 1;
                return 1;
            }
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackString = GetStackString(n2);
            if (stackString)
            {
                GetFileName(frame + 0x50, stackString);
                at_104698(0x29b0f0);
                int n3 = (i2 << 2) + kFiles;
                *Pointer<uint32_t>(n3) = readBuffer;
                LoadFileBG(frame + 0x50, *Pointer<uint32_t>(n3), frame + 0xdc);
                readBuffer += ((((int(Pointer<FileSize>(frame + 0xdc)->size) >> 6) + 1) << 6) >> 4) << 4;
            }
            i2++;
        }
    }

    // int _LOAD_SYNC(RS_STACKDATA *args, int count): 0 without an argument; else the reads waited for (ReadBGSync),
    // the result set into the first (SetStack), the flag cleared, 1.
    DC_FUNCTION(0x18c470, "_LOAD_SYNC__FP12RS_STACKDATAi", int, _LOAD_SYNC, (int args, int count))
    {
        if (count <= 0)
            return 0;
        SetStack(args, ReadBGSync());
        world().loadChrPending = 0;
        return 1;
    }

    // _LOAD_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, get_pack_file, get_buffer,
    // CCharacter::SetMotionCamera, PrintMemory, GetNPC, CFrameAttr::CFrameAttr and others.
    DC_FUNCTION(0x18c4d0, "_LOAD_CHARA__FP12RS_STACKDATAi", int, _LOAD_CHARA, (int a0, int a1))
    {
        Frame<0xa0> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt == -1)
        {
            Pointer<CCharacter> player(edEventInfo().player);
            int stackString = GetStackString(n);
            if (!stackString)
                return 0;
            int _pack_file = get_pack_file();
            if (!_pack_file)
                return 0;
            int _buffer = get_buffer();
            int _buffer2 = get_buffer();
            callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->loadPackData2, int(player.address), _pack_file, stackString, _buffer, int(edEventInfo().playerExtTex), _buffer2, 0);
            CCharacter_SetMotionCamera(player, edEventInfo().camera);
            PrintMemory();
            return 1;
        }
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int stackString2 = GetStackString(n);
        if (!stackString2)
            return 0;
        int _pack_file2 = get_pack_file();
        if (!_pack_file2)
            return 0;
        int _buffer3 = get_buffer();
        int _buffer4 = get_buffer();
        callAt<void>(Pointer<CCharacterVtbl>(Pointer<CCharacter>(nPC.address)->vtable)->loadPackData2, int(nPC.address), _pack_file2, stackString2, _buffer3, int(edEventInfo().charaBlockBase + stackInt), _buffer4, 0);
        nPC->textureGroup = edEventInfo().charaBlockBase + stackInt;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->shown = 1;
        Pointer<CCharacter>(nPC.address)->ambientAlpha = Float(128.0f).bits;
        CFrameAttr_construct(frame + 0x40);
        Member(FrameAttributes, scissor, frame + 0x48) = 0;
        Member(FrameAttributes, renderByte, frame + 0x4c) = 1;
        int n2 = stackInt << 2;
        Element(EdEventInfo, npcDrawOf, uint32_t(n2 + 0x1d3d284)) = 1;
        Element(EdEventInfo, npcDrawShadowOf, uint32_t(n2 + 0x1d3d2c4)) = 1;
        CCharacter_SetMotionCamera(nPC, edEventInfo().camera);
        int rootFrame = Pointer<CCharacter>(nPC.address)->rootFrame;
        if (rootFrame)
            CFrame_SetAttr(rootFrame, frame + 0x40, 1, 4);
        PrintMemory();
        return 1;
    }

    // _LOAD_CHARA_TEXTURE(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, get_pack_file, GetStackString,
    // GetPackFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy and others.
    DC_FUNCTION(0x18c710, "_LOAD_CHARA_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_CHARA_TEXTURE, (int a0, int a1))
    {
        Frame<0x160> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        if (nPC->texName0)
            return 1;
        int n2 = edEventInfo().charaBlockBase + stackInt;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int i;
        for (i = 0; turn(i < a1 - 1); i++)
        {
            int n3 = n;
            n = n3 + 8;
            int packFile2 = GetPackFile2(_pack_file, GetStackString(n3), frame + 0x15c);
            if (packFile2)
            {
                int _buffer = get_buffer();
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (int(Member(LoadCharaTextureScriptFrame, fileSize, frame + 0x15c)) >> 4) + 1);
                at_1033b0(n1_Alloc, packFile2, Member(LoadCharaTextureScriptFrame, fileSize, frame + 0x15c));
                Pointer<LoadCharaTextureScriptFrame> loadCharaTextureScriptFrame((((i << 1) + i) << 2) + (frame + 0));
                loadCharaTextureScriptFrame->textures[0].slot = n2;
                loadCharaTextureScriptFrame->textures[0].value = 0;
                loadCharaTextureScriptFrame->textures[0].name = n1_Alloc;
            }
        }
        Pointer<LoadCharaTextureScriptFrame>(frame + 0)->textures[i].name = 0;
        CTextureManager_DeleteTextureBlock(0x1c75870, n2);
        CTextureManager_CleanUpBuffer(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, n2, frame + 0x90);
        nPC->textureGroup = n2;
        return 1;
    }

    // _LOAD_SPRITE_TEXTURE(RS_STACKDATA *, int): it calls get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer and others.
    DC_FUNCTION(0x18c8e0, "_LOAD_SPRITE_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_SPRITE_TEXTURE, (int a0, int a1))
    {
        Frame<0x140> frame;
        int n = a0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int i;
        for (i = 0; turn(i < a1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int packFile2 = GetPackFile2(_pack_file, GetStackString(n2), frame + 0x13c);
            if (packFile2)
            {
                int _buffer = get_buffer();
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (int(Member(LoadSpriteTextureScriptFrame, fileSize, frame + 0x13c)) >> 4) + 1);
                at_1033b0(n1_Alloc, packFile2, Member(LoadSpriteTextureScriptFrame, fileSize, frame + 0x13c));
                Pointer<LoadSpriteTextureScriptFrame> loadSpriteTextureScriptFrame((((i << 1) + i) << 2) + (frame + 0));
                loadSpriteTextureScriptFrame->textures[0].slot = 45;
                loadSpriteTextureScriptFrame->textures[0].value = 0;
                loadSpriteTextureScriptFrame->textures[0].name = n1_Alloc;
            }
        }
        Pointer<LoadSpriteTextureScriptFrame>(frame + 0)->textures[i].name = 0;
        CTextureManager_DeleteTextureBlock(0x1c75870, 45);
        CTextureManager_CleanUpBuffer(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, 45, frame + 0x70);
        return 1;
    }

    // _LOAD_BG_SPRITE_TEXTURE(RS_STACKDATA *, int): it calls get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer and others.
    DC_FUNCTION(0x18ca50, "_LOAD_BG_SPRITE_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_BG_SPRITE_TEXTURE, (int a0, int a1))
    {
        Frame<0x140> frame;
        int n = a0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int i;
        for (i = 0; turn(i < a1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int packFile2 = GetPackFile2(_pack_file, GetStackString(n2), frame + 0x13c);
            if (packFile2)
            {
                int _buffer = get_buffer();
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (int(Member(LoadBgSpriteTextureScriptFrame, fileSize, frame + 0x13c)) >> 4) + 1);
                at_1033b0(n1_Alloc, packFile2, Member(LoadBgSpriteTextureScriptFrame, fileSize, frame + 0x13c));
                Pointer<LoadBgSpriteTextureScriptFrame> loadBgSpriteTextureScriptFrame((((i << 1) + i) << 2) + (frame + 0));
                loadBgSpriteTextureScriptFrame->textures[0].slot = 46;
                loadBgSpriteTextureScriptFrame->textures[0].value = 0;
                loadBgSpriteTextureScriptFrame->textures[0].name = n1_Alloc;
            }
        }
        Pointer<LoadBgSpriteTextureScriptFrame>(frame + 0)->textures[i].name = 0;
        CTextureManager_DeleteTextureBlock(0x1c75870, 46);
        CTextureManager_CleanUpBuffer(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, 46, frame + 0x70);
        return 1;
    }

    // _LOAD_TEXTURE(RS_STACKDATA *, int): it calls GetStackInt, get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock and others.
    DC_FUNCTION(0x18cbc0, "_LOAD_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_TEXTURE, (int a0, int a1))
    {
        Frame<0x150> frame;
        int n = a0 + 8;
        int n2 = GetStackInt(a0) + 45;
        if (n2 >= 50 || n2 < 45)
            return 0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int i;
        for (i = 0; turn(i < a1 - 1); i++)
        {
            int n3 = n;
            n = n3 + 8;
            int packFile2 = GetPackFile2(_pack_file, GetStackString(n3), frame + 0x14c);
            if (packFile2)
            {
                int _buffer = get_buffer();
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (int(Member(LoadTextureScriptFrame, fileSize, frame + 0x14c)) >> 4) + 1);
                at_1033b0(n1_Alloc, packFile2, Member(LoadTextureScriptFrame, fileSize, frame + 0x14c));
                Pointer<LoadTextureScriptFrame> loadTextureScriptFrame((((i << 1) + i) << 2) + (frame + 0));
                loadTextureScriptFrame->textures[0].slot = n2;
                loadTextureScriptFrame->textures[0].value = 0;
                loadTextureScriptFrame->textures[0].name = n1_Alloc;
            }
        }
        Pointer<LoadTextureScriptFrame>(frame + 0)->textures[i].name = 0;
        CTextureManager_DeleteTextureBlock(0x1c75870, n2);
        CTextureManager_CleanUpBuffer(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, n2, frame + 0x80);
        return 1;
    }
}
