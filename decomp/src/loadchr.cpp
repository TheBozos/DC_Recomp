// The event script's character file loads (_LOAD_CHR_FILE, _LOAD_SYNC): the files named on the script's stack read
// in the background one after another into the buffer at readBuffer's, each one's address in the table at
// 0x1D4A4D0 (16 slots, emptied first; each file's size rounded up to 64 bytes); _LOAD_SYNC waits for the reads and
// pushes the result. The "loading" flag between them left guest RAM for the native world (world.h: loadChrPending).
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
    DC_ROUTINE(0x18c350, "_LOAD_CHR_FILE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18c378: goto started;
        case 0x18c388: goto clear;
        case 0x18c3b8: goto file;
        case 0x18c3c8: goto string;
        case 0x18c3e0: goto named;
        case 0x18c3f4: goto printed;
        case 0x18c41c: goto read;
        default: break;
        }
        call.open(0xe0, saves);
        r[19] = r[4];
        r[18] = r[5];
        if (call.callGuest(8, 0x13ecc0, 0x18c378)) // StartReadBG
            return;
    started:
        r[16].ud[0] = sx(world().readBuffer);
        r[17] = {};
        goto clearTest;
        for (;;)
        {
        clear:
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(kFiles);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        clearTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18c388))
                return;
        }
        r[17] = {};
        goto fileTest;
        for (;;)
        {
        file:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 8);
            if (call.callGuest(8, 0x18a3d0, 0x18c3c8)) // GetStackString
                return;
        string:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5] = r[2];
                if (call.callGuest(8, 0x18b7b0, 0x18c3e0)) // GetFileName
                    return;
            named:
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = sx(0x29b0f0);
                r[5].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x104698, 0x18c3f4)) // printf
                    return;
            printed:
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(kFiles);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                word(call, r[2].uw[0]) = r[16].uw[0];
                r[5].ud[0] = sx(word(call, r[2].uw[0]));
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[6].ud[0] = sx(call.sp() + 0xdc);
                if (call.callGuest(8, 0x13eab0, 0x18c41c))
                    return;
            read:
                r[2].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0xdc)) >> 6) + 1) << 6);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) << 4);
                r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            }
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        fileTest:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18c3b8))
                return;
        }
        r[2].ud[0] = 1;
        world().loadChrPending = 1;
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x18c350, 0x18c378, 0x18c388, 0x18c3b8, 0x18c3c8, 0x18c3e0, 0x18c3f4, 0x18c41c);

    // int _LOAD_SYNC(RS_STACKDATA *args, int count): 0 without an argument; else the reads waited for (ReadBGSync),
    // the result set into the first (SetStack), the flag cleared, 1.
    DC_ROUTINE(0x18c470, "_LOAD_SYNC__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18c49c: goto synced;
        case 0x18c4ac: goto set;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
            goto out;
        }
        if (call.callGuest(8, 0x13ee30, 0x18c49c)) // ReadBGSync
            return;
    synced:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x18c4ac)) // SetStack
            return;
    set:
        world().loadChrPending = 0;
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18c470, 0x18c49c, 0x18c4ac);

    // _LOAD_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, get_pack_file, get_buffer,
    // CCharacter::SetMotionCamera, PrintMemory, GetNPC, CFrameAttr::CFrameAttr and others.
    DC_ROUTINE(0x18c4d0, "_LOAD_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18c4f0: goto L18c4f0;
        case 0x18c514: goto L18c514;
        case 0x18c534: goto L18c534;
        case 0x18c554: goto L18c554;
        case 0x18c560: goto L18c560;
        case 0x18c584: goto L18c584;
        case 0x18c598: goto L18c598;
        case 0x18c5a0: goto L18c5a0;
        case 0x18c5b8: goto L18c5b8;
        case 0x18c5dc: goto L18c5dc;
        case 0x18c5fc: goto L18c5fc;
        case 0x18c61c: goto L18c61c;
        case 0x18c628: goto L18c628;
        case 0x18c650: goto L18c650;
        case 0x18c684: goto L18c684;
        case 0x18c6c8: goto L18c6c8;
        case 0x18c6e8: goto L18c6e8;
        case 0x18c6f0: goto L18c6f0;
        default: break;
        }
        call.open(0xa0, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18c4f0)) // GetStackInt
            return;
    L18c4f0:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1d40000;
            r[16].ud[0] = sx(edEventInfo(call.ram).player);
            r[4] = r[18];
            if (call.callGuest(8, 0x18a3d0, 0x18c514)) // GetStackString
                return;
        L18c514:
            r[6] = r[2];
            if (r[6].ud[0] == 0)
            {
                r[2] = {};
                goto L18c6f4;
            }
            if (call.callGuest(8, 0x18c2a0, 0x18c534)) // get_pack_file
                return;
        L18c534:
            r[5] = r[2];
            if (r[5].ud[0] == 0)
            {
                r[2] = {};
                goto L18c6f4;
            }
            if (call.callGuest(8, 0x18c2c0, 0x18c554)) // get_buffer
                return;
        L18c554:
            r[7] = r[2];
            if (call.callGuest(8, 0x18c2c0, 0x18c560)) // get_buffer
                return;
        L18c560:
            r[4] = r[16];
            r[1].ud[0] = 0x1d40000;
            r[8].ud[0] = sx(edEventInfo(call.ram).playerExtTex);
            r[9] = r[2];
            r[10] = {};
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData2, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0xbc));
            if (call.callGuest(8, r[25].uw[0], 0x18c584))
                return;
        L18c584:
            r[4] = r[16];
            r[1].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(edEventInfo(call.ram).camera);
            if (call.callGuest(8, 0x138370, 0x18c598)) // CCharacter::SetMotionCamera
                return;
        L18c598:
            if (call.callGuest(8, 0x18a420, 0x18c5a0)) // PrintMemory
                return;
        L18c5a0:
            r[2].ud[0] = 1;
        }
        else
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x18b1c0, 0x18c5b8)) // GetNPC
                return;
        L18c5b8:
            r[17] = r[2];
            if (r[17].ud[0] == 0)
            {
                r[2] = {};
                goto L18c6f4;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x18a3d0, 0x18c5dc)) // GetStackString
                return;
        L18c5dc:
            r[6] = r[2];
            if (r[6].ud[0] == 0)
            {
                r[2] = {};
                goto L18c6f4;
            }
            if (call.callGuest(8, 0x18c2a0, 0x18c5fc)) // get_pack_file
                return;
        L18c5fc:
            r[5] = r[2];
            if (r[5].ud[0] == 0)
            {
                r[2] = {};
                goto L18c6f4;
            }
            if (call.callGuest(8, 0x18c2c0, 0x18c61c)) // get_buffer
                return;
        L18c61c:
            r[7] = r[2];
            if (call.callGuest(8, 0x18c2c0, 0x18c628)) // get_buffer
                return;
        L18c628:
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).charaBlockBase);
            r[8].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[4] = r[17];
            r[9] = r[2];
            r[10] = {};
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData2, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]) + 0xbc));
            if (call.callGuest(8, r[25].uw[0], 0x18c650))
                return;
        L18c650:
            r[1].ud[0] = 0x1d40000;
            DC_FIELD(CNPCharacter, textureGroup, call.ram, r[17].uw[0]) = edEventInfo(call.ram).charaBlockBase + r[16].uw[0];
            r[2].ud[0] = 1;
            DC_FIELD(CNPCharacter, on, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, homeReady, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, shown, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 0x43000000;
            DC_FIELD(CCharacter, ambientAlpha, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x127d40, 0x18c684)) // C::__ct
                return;
        L18c684:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x48) = static_cast<uint8_t>(0);
            r[3].ud[0] = 1;
            DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x4c) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d284u + r[4].uw[0]);
            DC_ELEMENT(EdEventInfo, npcDrawOf, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d2c4u + r[4].uw[0]);
            DC_ELEMENT(EdEventInfo, npcDrawShadowOf, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4] = r[17];
            r[1].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(edEventInfo(call.ram).camera);
            if (call.callGuest(8, 0x138370, 0x18c6c8)) // CCharacter::SetMotionCamera
                return;
        L18c6c8:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6].ud[0] = 1;
                r[7].ud[0] = 4;
                if (call.callGuest(8, 0x128b50, 0x18c6e8)) // C::SetAttr
                    return;
            }
        L18c6e8:
            if (call.callGuest(8, 0x18a420, 0x18c6f0)) // PrintMemory
                return;
        L18c6f0:
            r[2].ud[0] = 1;
        }
    L18c6f4:
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x18c4d0, 0x18c4f0, 0x18c514, 0x18c534, 0x18c554, 0x18c560, 0x18c584, 0x18c598, 0x18c5a0, 0x18c5b8,
               0x18c5dc, 0x18c5fc, 0x18c61c, 0x18c628, 0x18c650, 0x18c684, 0x18c6c8, 0x18c6e8, 0x18c6f0);

    // _LOAD_CHARA_TEXTURE(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, get_pack_file, GetStackString,
    // GetPackFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy and others.
    DC_ROUTINE(0x18c710, "_LOAD_CHARA_TEXTURE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18c748: goto L18c748;
        case 0x18c754: goto L18c754;
        case 0x18c798: goto L18c798;
        case 0x18c7cc: goto L18c7cc;
        case 0x18c7e0: goto L18c7e0;
        case 0x18c7f4: goto L18c7f4;
        case 0x18c80c: goto L18c80c;
        case 0x18c824: goto L18c824;
        case 0x18c7bc: goto L18c7bc;
        case 0x18c87c: goto L18c87c;
        case 0x18c88c: goto L18c88c;
        case 0x18c8a4: goto L18c8a4;
        default: break;
        }
        call.open(0x160, saves);
        r[23] = r[5];
        r[22].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18c748)) // GetStackInt
            return;
    L18c748:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1c0, 0x18c754)) // GetNPC
            return;
    L18c754:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CNPCharacter, texName0, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L18c8ac;
            }
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).charaBlockBase);
            r[17].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            if (call.callGuest(8, 0x18c2a0, 0x18c798)) // get_pack_file
                return;
        L18c798:
            r[19] = r[2];
            if (r[19].ud[0] == 0)
            {
                r[2] = {};
                goto L18c8ac;
            }
            r[18] = {};
            goto L18c844;
            for (;;)
            {
            L18c7bc:
                r[4] = r[22];
                r[22].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3d0, 0x18c7cc)) // GetStackString
                    return;
            L18c7cc:
                r[4] = r[19];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x15c);
                if (call.callGuest(8, 0x13f720, 0x18c7e0)) // GetPackFile
                    return;
            L18c7e0:
                r[20] = r[2];
                if (r[20].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x18c2c0, 0x18c7f4)) // get_buffer
                        return;
                L18c7f4:
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(LoadCharaTextureScriptFrame, fileSize, call.ram, call.sp() + 0x15c)) >> 4));
                    r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1278a0, 0x18c80c)) // CDataAlloc2_1_::Alloc
                        return;
                L18c80c:
                    r[21] = r[2];
                    r[6].ud[0] = sx(DC_MEMBER(LoadCharaTextureScriptFrame, fileSize, call.ram, call.sp() + 0x15c));
                    r[4] = r[21];
                    r[5] = r[20];
                    if (call.callGuest(8, 0x1033b0, 0x18c824)) // memcpy
                        return;
                L18c824:
                    r[2].ud[0] = sx((((r[18].uw[0] << 1) + r[18].uw[0]) << 2) + call.sp());
                    DC_MEMBER(LoadCharaTextureScriptFrame, textures[0].slot, call.ram, r[2].uw[0] + 0x94) = r[17].uw[0];
                    DC_MEMBER(LoadCharaTextureScriptFrame, textures[0].value, call.ram, r[2].uw[0] + 0x98) = 0;
                    DC_MEMBER(LoadCharaTextureScriptFrame, textures[0].name, call.ram, r[2].uw[0] + 0x90) = r[21].uw[0];
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L18c844:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(r[23].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18c7bc))
                    return;
            }
            DC_MEMBER(LoadCharaTextureScriptFrame, textures[0].name, call.ram, ((((r[18].uw[0] << 1) + r[18].uw[0]) << 2) + call.sp()) + 0x90) = 0;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[17];
            if (call.callGuest(8, 0x133700, 0x18c87c)) // CTextureManager::DeleteTextureBlock
                return;
        L18c87c:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1337f0, 0x18c88c)) // CTextureManager::CleanUpBuffer
                return;
        L18c88c:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x1340c0, 0x18c8a4)) // CTextureManager::LoadTextureBlockEX
                return;
        L18c8a4:
            DC_FIELD(CNPCharacter, textureGroup, call.ram, r[16].uw[0]) = r[17].uw[0];
            r[2].ud[0] = 1;
        }
    L18c8ac:
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x18c710, 0x18c748, 0x18c754, 0x18c798, 0x18c7cc, 0x18c7e0, 0x18c7f4, 0x18c80c, 0x18c824, 0x18c7bc,
               0x18c87c, 0x18c88c, 0x18c8a4);

    // _LOAD_SPRITE_TEXTURE(RS_STACKDATA *, int): it calls get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer and others.
    DC_ROUTINE(0x18c8e0, "_LOAD_SPRITE_TEXTURE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18c910: goto L18c910;
        case 0x18c944: goto L18c944;
        case 0x18c958: goto L18c958;
        case 0x18c96c: goto L18c96c;
        case 0x18c984: goto L18c984;
        case 0x18c99c: goto L18c99c;
        case 0x18c934: goto L18c934;
        case 0x18c9f4: goto L18c9f4;
        case 0x18ca04: goto L18ca04;
        case 0x18ca1c: goto L18ca1c;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        r[20] = r[5];
        if (call.callGuest(8, 0x18c2a0, 0x18c910)) // get_pack_file
            return;
    L18c910:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            goto L18c9c0;
            for (;;)
            {
            L18c934:
                r[4] = r[21];
                r[21].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3d0, 0x18c944)) // GetStackString
                    return;
            L18c944:
                r[4] = r[17];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x13c);
                if (call.callGuest(8, 0x13f720, 0x18c958)) // GetPackFile
                    return;
            L18c958:
                r[18] = r[2];
                if (r[18].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x18c2c0, 0x18c96c)) // get_buffer
                        return;
                L18c96c:
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(LoadSpriteTextureScriptFrame, fileSize, call.ram, call.sp() + 0x13c)) >> 4));
                    r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1278a0, 0x18c984)) // CDataAlloc2_1_::Alloc
                        return;
                L18c984:
                    r[19] = r[2];
                    r[6].ud[0] = sx(DC_MEMBER(LoadSpriteTextureScriptFrame, fileSize, call.ram, call.sp() + 0x13c));
                    r[4] = r[19];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x1033b0, 0x18c99c)) // memcpy
                        return;
                L18c99c:
                    r[3].ud[0] = 0x2d;
                    r[2].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
                    DC_MEMBER(LoadSpriteTextureScriptFrame, textures[0].slot, call.ram, r[2].uw[0] + 0x74) = r[3].uw[0];
                    DC_MEMBER(LoadSpriteTextureScriptFrame, textures[0].value, call.ram, r[2].uw[0] + 0x78) = 0;
                    DC_MEMBER(LoadSpriteTextureScriptFrame, textures[0].name, call.ram, r[2].uw[0] + 0x70) = r[19].uw[0];
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L18c9c0:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18c934))
                    return;
            }
            DC_MEMBER(LoadSpriteTextureScriptFrame, textures[0].name, call.ram, ((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp()) + 0x70) = 0;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x2d;
            if (call.callGuest(8, 0x133700, 0x18c9f4)) // CTextureManager::DeleteTextureBlock
                return;
        L18c9f4:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1337f0, 0x18ca04)) // CTextureManager::CleanUpBuffer
                return;
        L18ca04:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x2d;
            r[6].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x1340c0, 0x18ca1c)) // CTextureManager::LoadTextureBlockEX
                return;
        L18ca1c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x18c8e0, 0x18c910, 0x18c944, 0x18c958, 0x18c96c, 0x18c984, 0x18c99c, 0x18c934, 0x18c9f4, 0x18ca04,
               0x18ca1c);

    // _LOAD_BG_SPRITE_TEXTURE(RS_STACKDATA *, int): it calls get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer and others.
    DC_ROUTINE(0x18ca50, "_LOAD_BG_SPRITE_TEXTURE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ca80: goto L18ca80;
        case 0x18cab4: goto L18cab4;
        case 0x18cac8: goto L18cac8;
        case 0x18cadc: goto L18cadc;
        case 0x18caf4: goto L18caf4;
        case 0x18cb0c: goto L18cb0c;
        case 0x18caa4: goto L18caa4;
        case 0x18cb64: goto L18cb64;
        case 0x18cb74: goto L18cb74;
        case 0x18cb8c: goto L18cb8c;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        r[20] = r[5];
        if (call.callGuest(8, 0x18c2a0, 0x18ca80)) // get_pack_file
            return;
    L18ca80:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            goto L18cb30;
            for (;;)
            {
            L18caa4:
                r[4] = r[21];
                r[21].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3d0, 0x18cab4)) // GetStackString
                    return;
            L18cab4:
                r[4] = r[17];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x13c);
                if (call.callGuest(8, 0x13f720, 0x18cac8)) // GetPackFile
                    return;
            L18cac8:
                r[18] = r[2];
                if (r[18].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x18c2c0, 0x18cadc)) // get_buffer
                        return;
                L18cadc:
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(LoadBgSpriteTextureScriptFrame, fileSize, call.ram, call.sp() + 0x13c)) >> 4));
                    r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1278a0, 0x18caf4)) // CDataAlloc2_1_::Alloc
                        return;
                L18caf4:
                    r[19] = r[2];
                    r[6].ud[0] = sx(DC_MEMBER(LoadBgSpriteTextureScriptFrame, fileSize, call.ram, call.sp() + 0x13c));
                    r[4] = r[19];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x1033b0, 0x18cb0c)) // memcpy
                        return;
                L18cb0c:
                    r[3].ud[0] = 0x2e;
                    r[2].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
                    DC_MEMBER(LoadBgSpriteTextureScriptFrame, textures[0].slot, call.ram, r[2].uw[0] + 0x74) = r[3].uw[0];
                    DC_MEMBER(LoadBgSpriteTextureScriptFrame, textures[0].value, call.ram, r[2].uw[0] + 0x78) = 0;
                    DC_MEMBER(LoadBgSpriteTextureScriptFrame, textures[0].name, call.ram, r[2].uw[0] + 0x70) = r[19].uw[0];
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L18cb30:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18caa4))
                    return;
            }
            DC_MEMBER(LoadBgSpriteTextureScriptFrame, textures[0].name, call.ram, ((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp()) + 0x70) = 0;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x2e;
            if (call.callGuest(8, 0x133700, 0x18cb64)) // CTextureManager::DeleteTextureBlock
                return;
        L18cb64:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1337f0, 0x18cb74)) // CTextureManager::CleanUpBuffer
                return;
        L18cb74:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x2e;
            r[6].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x1340c0, 0x18cb8c)) // CTextureManager::LoadTextureBlockEX
                return;
        L18cb8c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x18ca50, 0x18ca80, 0x18cab4, 0x18cac8, 0x18cadc, 0x18caf4, 0x18cb0c, 0x18caa4, 0x18cb64, 0x18cb74,
               0x18cb8c);

    // _LOAD_TEXTURE(RS_STACKDATA *, int): it calls GetStackInt, get_pack_file, GetStackString, GetPackFile, get_buffer,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock and others.
    DC_ROUTINE(0x18cbc0, "_LOAD_TEXTURE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18cbf4: goto L18cbf4;
        case 0x18cc24: goto L18cc24;
        case 0x18cc58: goto L18cc58;
        case 0x18cc6c: goto L18cc6c;
        case 0x18cc80: goto L18cc80;
        case 0x18cc98: goto L18cc98;
        case 0x18ccb0: goto L18ccb0;
        case 0x18cc48: goto L18cc48;
        case 0x18cd08: goto L18cd08;
        case 0x18cd18: goto L18cd18;
        case 0x18cd30: goto L18cd30;
        default: break;
        }
        call.open(0x150, saves);
        r[21] = r[5];
        r[22].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18cbf4)) // GetStackInt
            return;
    L18cbf4:
        r[16].ud[0] = sx(r[2].uw[0] + 0x2d);
        r[1].ud[0] = sd(r[16].ud[0]) < 50 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 45 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L18cc1c;
        }
        r[2] = {};
        goto L18cd34;
    L18cc1c:
        if (call.callGuest(8, 0x18c2a0, 0x18cc24)) // get_pack_file
            return;
    L18cc24:
        r[18] = r[2];
        if (r[18].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17] = {};
            goto L18ccd0;
            for (;;)
            {
            L18cc48:
                r[4] = r[22];
                r[22].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3d0, 0x18cc58)) // GetStackString
                    return;
            L18cc58:
                r[4] = r[18];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x14c);
                if (call.callGuest(8, 0x13f720, 0x18cc6c)) // GetPackFile
                    return;
            L18cc6c:
                r[19] = r[2];
                if (r[19].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x18c2c0, 0x18cc80)) // get_buffer
                        return;
                L18cc80:
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(LoadTextureScriptFrame, fileSize, call.ram, call.sp() + 0x14c)) >> 4));
                    r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1278a0, 0x18cc98)) // CDataAlloc2_1_::Alloc
                        return;
                L18cc98:
                    r[20] = r[2];
                    r[6].ud[0] = sx(DC_MEMBER(LoadTextureScriptFrame, fileSize, call.ram, call.sp() + 0x14c));
                    r[4] = r[20];
                    r[5] = r[19];
                    if (call.callGuest(8, 0x1033b0, 0x18ccb0)) // memcpy
                        return;
                L18ccb0:
                    r[2].ud[0] = sx((((r[17].uw[0] << 1) + r[17].uw[0]) << 2) + call.sp());
                    DC_MEMBER(LoadTextureScriptFrame, textures[0].slot, call.ram, r[2].uw[0] + 0x84) = r[16].uw[0];
                    DC_MEMBER(LoadTextureScriptFrame, textures[0].value, call.ram, r[2].uw[0] + 0x88) = 0;
                    DC_MEMBER(LoadTextureScriptFrame, textures[0].name, call.ram, r[2].uw[0] + 0x80) = r[20].uw[0];
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L18ccd0:
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[21].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18cc48))
                    return;
            }
            DC_MEMBER(LoadTextureScriptFrame, textures[0].name, call.ram, ((((r[17].uw[0] << 1) + r[17].uw[0]) << 2) + call.sp()) + 0x80) = 0;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[16];
            if (call.callGuest(8, 0x133700, 0x18cd08)) // CTextureManager::DeleteTextureBlock
                return;
        L18cd08:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1337f0, 0x18cd18)) // CTextureManager::CleanUpBuffer
                return;
        L18cd18:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x1340c0, 0x18cd30)) // CTextureManager::LoadTextureBlockEX
                return;
        L18cd30:
            r[2].ud[0] = 1;
        }
    L18cd34:
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x18cbc0, 0x18cbf4, 0x18cc24, 0x18cc58, 0x18cc6c, 0x18cc80, 0x18cc98, 0x18ccb0, 0x18cc48, 0x18cd08,
               0x18cd18, 0x18cd30);
}
