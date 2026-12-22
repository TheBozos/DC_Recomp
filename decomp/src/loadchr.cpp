// The event script's character file loads (_LOAD_CHR_FILE, _LOAD_SYNC): the files named on the script's stack read
// in the background one after another into the buffer at readBuffer's, each one's address in the table at
// 0x1D4A4D0 (16 slots, emptied first; each file's size rounded up to 64 bytes); _LOAD_SYNC waits for the reads and
// pushes the result. The "loading" flag between them left guest RAM for the native world (world.h: loadChrPending).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int _LOAD_CHR_FILE(RS_STACKDATA *args, int count): see above; 1 (StartReadBG; each string argument's file name
    // (GetFileName into sp + 0x50) printed (0x29B0F0) and read (0x13EAB0, its size at sp + 0xDC)). s3 the
    // arguments, s2 their count, s1 the file, s0 where the next goes.
    DC_FUNCTION(0x18c350, "_LOAD_CHR_FILE__FP12RS_STACKDATAi", int, _LOAD_CHR_FILE, (Pointer<ScriptStackData> args, int count2))
    {
        Frame<0xe0> frame;
        Pointer<char> fileName(frame + 0x50);
        Pointer<FileSize> fileSize(frame + 0xdc);
        World &w = world();
        Pointer<ScriptStackData> arg = args;
        StartReadBG();
        int readBuffer = w.readBuffer;
        for (int i = 0; turn(i < 16); i++)
            chr_file[i] = 0;
        int i = 0;
        for (;;)
        {
            if (i >= count2)
            {
                w.loadChrPending = 1;
                return 1;
            }
            loopTurned();
            int n = GetStackString(arg++);
            if (n)
            {
                GetFileName(fileName, n);
                printf(0x29b0f0 /* "%s\n" */, fileName);
                chr_file[i] = readBuffer;
                LoadFileBG(fileName, chr_file[i], fileSize);
                readBuffer += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
            }
            i++;
        }
    }

    // int _LOAD_SYNC(RS_STACKDATA *args, int count): 0 without an argument; else the reads waited for (ReadBGSync),
    // the result set into the first (SetStack), the flag cleared, 1.
    DC_FUNCTION(0x18c470, "_LOAD_SYNC__FP12RS_STACKDATAi", int, _LOAD_SYNC, (Pointer<ScriptStackData> args, int count2))
    {
        if (count2 <= 0)
            return 0;
        SetStack(args, ReadBGSync());
        world().loadChrPending = 0;
        return 1;
    }

    // _LOAD_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, get_pack_file, get_buffer,
    // CCharacter::SetMotionCamera, PrintMemory, GetNPC, CFrameAttr::CFrameAttr and others.
    DC_FUNCTION(0x18c4d0, "_LOAD_CHARA__FP12RS_STACKDATAi", int, _LOAD_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xa0> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x40);
        int villagerCount = GetStackInt(args);
        if (villagerCount == -1)
        {
            Pointer<CCharacter> player = edEventInfo().player;
            int n = GetStackString(args + 1);
            if (!n)
                return 0;
            int _pack_file = get_pack_file();
            if (!_pack_file)
                return 0;
            int _buffer = get_buffer();
            int _buffer2 = get_buffer();
            player->vtable->loadPackData2(player, _pack_file, n, _buffer, edEventInfo().playerExtTex, _buffer2, 0);
            CCharacter_SetMotionCamera(player, edEventInfo().camera);
            PrintMemory();
            return 1;
        }
        Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
        if (!nPC)
            return 0;
        int n = GetStackString(args + 1);
        if (!n)
            return 0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int _buffer = get_buffer();
        int _buffer2 = get_buffer();
        nPC.as<CCharacter>()->vtable->loadPackData2(nPC, _pack_file, n, _buffer, edEventInfo().charaBlockBase + villagerCount, _buffer2, 0);
        nPC->textureGroup = edEventInfo().charaBlockBase + villagerCount;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->shown = 1;
        nPC.as<CCharacter>()->ambientAlpha = 128.0f;
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        frameAttributes->renderByte = 1;
        g_EdEventInfo->npcDrawOf[villagerCount] = 1;
        g_EdEventInfo->npcDrawShadowOf[villagerCount] = 1;
        CCharacter_SetMotionCamera(nPC, edEventInfo().camera);
        Pointer<CFrame> rootFrame = nPC.as<CCharacter>()->rootFrame;
        if (rootFrame)
            CFrame_SetAttr(rootFrame, frameAttributes, 1, 4);
        PrintMemory();
        return 1;
    }

    // _LOAD_CHARA_TEXTURE(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, get_pack_file, GetStackString,
    // GetPackFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy and others.
    DC_FUNCTION(0x18c710, "_LOAD_CHARA_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_CHARA_TEXTURE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x160> frame;
        Pointer<LoadCharaTextureScriptFrame> loadCharaTextureScriptFrame(frame + 0x0);
        Pointer<ScriptStackData> arg = args + 1;
        int villagerCount = GetStackInt(args);
        Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
        if (!nPC)
            return 0;
        if (nPC->texName0)
            return 1;
        int slot = edEventInfo().charaBlockBase + villagerCount;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int texture;
        for (texture = 0; turn(texture < argCount - 1); texture++)
        {
            int packFile = GetPackFile2(_pack_file, GetStackString(arg++), AddressOf(loadCharaTextureScriptFrame, fileSize));
            if (packFile)
            {
                Pointer<CDataAlloc2> _buffer(get_buffer());
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (loadCharaTextureScriptFrame->fileSize >> 4) + 1);
                memcpy(n1_Alloc, packFile, loadCharaTextureScriptFrame->fileSize);
                loadCharaTextureScriptFrame->textures[texture].slot = slot;
                loadCharaTextureScriptFrame->textures[texture].value = 0;
                loadCharaTextureScriptFrame->textures[texture].name = n1_Alloc;
            }
        }
        loadCharaTextureScriptFrame->textures[texture].name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, slot);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, slot, AddressOf(loadCharaTextureScriptFrame, textures[0]));
        nPC->textureGroup = slot;
        return 1;
    }

    // _LOAD_SPRITE_TEXTURE(RS_STACKDATA *, int): it calls get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer and others.
    DC_FUNCTION(0x18c8e0, "_LOAD_SPRITE_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_SPRITE_TEXTURE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x140> frame;
        Pointer<LoadSpriteTextureScriptFrame> loadSpriteTextureScriptFrame(frame + 0x0);
        Pointer<ScriptStackData> arg = args;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int texture;
        for (texture = 0; turn(texture < argCount); texture++)
        {
            int packFile = GetPackFile2(_pack_file, GetStackString(arg++), AddressOf(loadSpriteTextureScriptFrame, fileSize));
            if (packFile)
            {
                Pointer<CDataAlloc2> _buffer(get_buffer());
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (loadSpriteTextureScriptFrame->fileSize >> 4) + 1);
                memcpy(n1_Alloc, packFile, loadSpriteTextureScriptFrame->fileSize);
                loadSpriteTextureScriptFrame->textures[texture].slot = 45;
                loadSpriteTextureScriptFrame->textures[texture].value = 0;
                loadSpriteTextureScriptFrame->textures[texture].name = n1_Alloc;
            }
        }
        loadSpriteTextureScriptFrame->textures[texture].name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, 45);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, 45, AddressOf(loadSpriteTextureScriptFrame, textures[0]));
        return 1;
    }

    // _LOAD_BG_SPRITE_TEXTURE(RS_STACKDATA *, int): it calls get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer and others.
    DC_FUNCTION(0x18ca50, "_LOAD_BG_SPRITE_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_BG_SPRITE_TEXTURE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x140> frame;
        Pointer<LoadBgSpriteTextureScriptFrame> loadBgSpriteTextureScriptFrame(frame + 0x0);
        Pointer<ScriptStackData> arg = args;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int texture;
        for (texture = 0; turn(texture < argCount); texture++)
        {
            int packFile = GetPackFile2(_pack_file, GetStackString(arg++), AddressOf(loadBgSpriteTextureScriptFrame, fileSize));
            if (packFile)
            {
                Pointer<CDataAlloc2> _buffer(get_buffer());
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (loadBgSpriteTextureScriptFrame->fileSize >> 4) + 1);
                memcpy(n1_Alloc, packFile, loadBgSpriteTextureScriptFrame->fileSize);
                loadBgSpriteTextureScriptFrame->textures[texture].slot = 46;
                loadBgSpriteTextureScriptFrame->textures[texture].value = 0;
                loadBgSpriteTextureScriptFrame->textures[texture].name = n1_Alloc;
            }
        }
        loadBgSpriteTextureScriptFrame->textures[texture].name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, 46);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, 46, AddressOf(loadBgSpriteTextureScriptFrame, textures[0]));
        return 1;
    }

    // _LOAD_TEXTURE(RS_STACKDATA *, int): it calls GetStackInt, get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock and others.
    DC_FUNCTION(0x18cbc0, "_LOAD_TEXTURE__FP12RS_STACKDATAi", int, _LOAD_TEXTURE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x150> frame;
        Pointer<LoadTextureScriptFrame> loadTextureScriptFrame(frame + 0x0);
        Pointer<ScriptStackData> arg = args + 1;
        int slot = GetStackInt(args) + 45;
        if (slot >= 50 || slot < 45)
            return 0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int texture;
        for (texture = 0; turn(texture < argCount - 1); texture++)
        {
            int packFile = GetPackFile2(_pack_file, GetStackString(arg++), AddressOf(loadTextureScriptFrame, fileSize));
            if (packFile)
            {
                Pointer<CDataAlloc2> _buffer(get_buffer());
                int n1_Alloc = CDataAlloc2_1_Alloc(_buffer, (loadTextureScriptFrame->fileSize >> 4) + 1);
                memcpy(n1_Alloc, packFile, loadTextureScriptFrame->fileSize);
                loadTextureScriptFrame->textures[texture].slot = slot;
                loadTextureScriptFrame->textures[texture].value = 0;
                loadTextureScriptFrame->textures[texture].name = n1_Alloc;
            }
        }
        loadTextureScriptFrame->textures[texture].name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, slot);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, slot, AddressOf(loadTextureScriptFrame, textures[0]));
        return 1;
    }
}
