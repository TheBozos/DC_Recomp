// A model's texture-animation script (CTextureAnime::LoadCFGFile): its tags (TEX_ANIME, TEX_ANIME_DATA,
// TEX_ANIME_DATA2, TEX_SCROLL_DATA, TEX_ANIME_END; 0x266970, handlers at 0x266B70) run through a CScriptInterpreter
// and enter each animation in the anime. The anime being loaded and the group its tags fill left guest RAM for the
// native world (world.h: texAnime...), so the loader and every handler that reads them are here, written register by
// register and resumable at each of their calls. The anime (CTextureAnime) and the textures stay the original's.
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
        constexpr uint32_t kTexAnimeData = 0x1670a0, kGetTexture = 0x1312d0, kCopy = 0x167060, kEnter = 0x1679e0;
        constexpr uint32_t kTextures = 0x1c75870; // the CTextureManager

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sh(uint16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }

        // The data's head as each handler fills it from args (s1): its group (+ 2, the group's low half), the first
        // texture's name (a1), the keys' four halves (+ 0x38..), the second's name (s0), two more halves (+ 0x40..).
        void head(const Call &call, uint32_t data)
        {
            auto &r = call.ctx->r;
            const uint32_t args = r[17].uw[0];
            auto take = [&](uint32_t arg, uint32_t to) {
                r[2].ud[0] = sh(half(call, word(call, args + arg)));
                half(call, to) = static_cast<uint16_t>(r[2].uw[0]);
            };
            r[2].ud[0] = sh(static_cast<uint16_t>(world().texAnimeGroup));
            half(call, data + 2) = static_cast<uint16_t>(r[2].uw[0]);
            r[5].ud[0] = sx(word(call, args));
            take(4, data + 0x38), take(8, data + 0x3a), take(0xc, data + 0x3c), take(0x10, data + 0x3e);
            r[16].ud[0] = sx(word(call, args + 0x14));
            take(0x18, data + 0x40), take(0x1c, data + 0x42);
        }
    }

    // void CTextureAnime::LoadCFGFile(char *text, int size): every slot disabled (DisableAll), then the text's tags
    // run one by one (GetNextTAG) through their handlers (given the interpreter's arguments at sp + 0x454), the
    // anime and group 0 noted for them. The interpreter at sp + 0x30. s1 text, s0 size.
    DC_FUNCTION(0x167bc0, "LoadCFGFile__13CTextureAnimeFPci", void, CTextureAnime_LoadCFGFile, (int self, int text, int size))
    {
        Frame<0x8c0> frame;
        World &w = world();
        w.texAnime = self;
        w.texAnimeGroup = 0;
        CTextureAnime_DisableAll(self);
        CScriptInterpreter_construct(frame + 0x30);
        CScriptInterpreter_SetScript(frame + 0x30, text, size);
        CScriptInterpreter_SetTAG(frame + 0x30, 0x266970, 5);
        while (turn(true))
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(frame + 0x30);
            if (nextTAG < 0)
                return;
            callAt<void>(*Pointer<uint32_t>((nextTAG << 2) + 0x266b70), int(frame + 0x454));
        }
    }

    // TEX_ANIME group on: the group the next data fill; the group's slot enabled or disabled.
    DC_ROUTINE(0x167c80, "CommandTEX_ANIME__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from)
            goto done;
        call.open(0x10, saves);
        w.texAnimeGroup = as(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        r[2].ud[0] = sx(word(call, word(call, r[4].uw[0] + 4)));
        {
            const bool on = r[2].ud[0] != 0;
            r[4].ud[0] = get(w.texAnime);
            r[5].ud[0] = get(w.texAnimeGroup);
            if (on ? call.callGuest(8, 0x167b40, 0x167cb4)  // Enable
                   : call.callGuest(8, 0x167b80, 0x167ccc)) // Disable
                return;
        }
    done:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x167c80, 0x167cb4, 0x167ccc);

    // TEX_ANIME_DATA from to k0 k1 k2 k3 ... loop: a texture copied over another (CTexAnimeData at sp + 0x50, kind 0):
    // both textures found (GetTexture(name, -1)), copies of them made at sp + 0x58 and + 0x70 (each cleared, its
    // first half -1), and the data entered in the anime; + 4 is -1 for a looping one. s3/s2 the copies, s1 args then
    // the first texture, s0 the second's name then the texture.
    DC_FUNCTION(0x167ce0, "CommandTEX_ANIME_DATA__FPPv", void, CommandTEX_ANIME_DATA, (int a0))
    {
        Frame<0xb0> frame;
        World &w = world();
        CTexAnimeData_construct(frame + 0x50);
        uint32_t n = a0;
        *Pointer<uint16_t>(frame + 0x50) = 0;
        uint32_t n2 = a0;
        *Pointer<uint16_t>(frame + 0x52) = w.texAnimeGroup;
        int n3 = *Pointer<uint32_t>(n2);
        *Pointer<uint16_t>(frame + 0x88) = *Pointer<uint16_t>(*Pointer<uint32_t>(n2 + 4));
        *Pointer<uint16_t>(frame + 0x8a) = *Pointer<uint16_t>(*Pointer<uint32_t>(n2 + 8));
        *Pointer<uint16_t>(frame + 0x8c) = *Pointer<uint16_t>(*Pointer<uint32_t>(n2 + 12));
        *Pointer<uint16_t>(frame + 0x8e) = *Pointer<uint16_t>(*Pointer<uint32_t>(n2 + 16));
        int n4 = *Pointer<uint32_t>(n2 + 20);
        *Pointer<uint16_t>(frame + 0x90) = *Pointer<uint16_t>(*Pointer<uint32_t>(n2 + 24));
        *Pointer<uint16_t>(frame + 0x92) = *Pointer<uint16_t>(*Pointer<uint32_t>(n2 + 28));
        *Pointer<uint16_t>(frame + 0x54) = *Pointer<uint16_t>(*Pointer<uint32_t>(n + 32));
        if (*Pointer<uint32_t>(*Pointer<uint32_t>(n + 36)))
            *Pointer<uint16_t>(frame + 0x54) = 65535;
        int texture2 = CTextureManager_GetTexture2(kTextures, n3, -1);
        int texture22 = CTextureManager_GetTexture2(kTextures, n4, -1);
        int n5 = frame + 0x58;
        at_103568(n5, 0, 24);
        *Pointer<uint16_t>(n5) = 65535;
        int n6 = frame + 0x70;
        at_103568(n6, 0, 24);
        *Pointer<uint16_t>(n6) = 65535;
        if (!texture2)
            return;
        if (!texture22)
            return;
        CTextureTexAnime_Copy(n5, texture2);
        CTextureTexAnime_Copy(n6, texture22);
        CTextureAnime_EnterTexAnime(w.texAnime, frame + 0x50);
    }

    namespace
    {
        // TEX_ANIME_DATA2's and TEX_SCROLL_DATA's end: both textures found, copied into the data (+ 8, + 0x20; the
        // CTexAnimeData at sp + 0x30) and the data entered. site: the five calls' return addresses.
        bool textures(const Call &call, const uint32_t (&site)[5])
        {
            auto &r = call.ctx->r;
            if (call.from == site[0])
                goto first;
            if (call.from == site[1])
                goto second;
            if (call.from == site[2])
                goto copied;
            if (call.from == site[3])
                goto copied2;
            if (call.from == site[4])
                return false;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kGetTexture, site[0]))
                return true;
        first:
            r[17] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = r[16];
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kGetTexture, site[1]))
                return true;
        second:
            r[16] = r[2];
            if (r[17].ud[0] == 0 || r[16].ud[0] == 0)
                return false;
            r[4].ud[0] = sx(call.sp() + 0x38);
            r[5] = r[17];
            if (call.callGuest(8, kCopy, site[2]))
                return true;
        copied:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[16];
            if (call.callGuest(8, kCopy, site[3]))
                return true;
        copied2:
            r[4].ud[0] = get(world().texAnime);
            r[5].ud[0] = sx(call.sp() + 0x30);
            return call.callGuest(8, kEnter, site[4]);
        }
        constexpr std::initializer_list<Call::Save> kSaves = {{31, 0x20}, {17, 0x10}, {16, 0}};
    }

    // TEX_ANIME_DATA2 from to k0 k1 k2 k3 ... loop wait: as TEX_ANIME_DATA (kind 0) with a wait (+ 6), the copies in
    // the data itself.
    DC_ROUTINE(0x167e60, "CommandTEX_ANIME_DATA2__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr uint32_t kSite[5] = {0x167f24, 0x167f40, 0x167f64, 0x167f74, 0x167f84};
        if (call.from == 0x167e80)
            goto made;
        if (call.from)
            goto end;
        call.open(0x90, kSaves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kTexAnimeData, 0x167e80)) // CTexAnimeData::CTexAnimeData
            return;
    made:
    {
        const uint32_t data = call.sp() + 0x30, args = r[17].uw[0];
        half(call, data) = 0;
        head(call, data);
        r[2].ud[0] = sh(half(call, word(call, args + 0x20)));
        r[4].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = sx(word(call, word(call, args + 0x24)));
        r[2].ud[0] = sh(half(call, word(call, args + 0x28)));
        half(call, data + 6) = static_cast<uint16_t>(r[2].uw[0]);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            half(call, data + 4) = 0xffff;
        }
    }
    end:
        if (textures(call, kSite))
            return;
        call.close(0x90, kSaves);
    }
    DC_RESUMES(0x167e60, 0x167e80, 0x167f24, 0x167f40, 0x167f64, 0x167f74, 0x167f84);

    // TEX_SCROLL_DATA from to k0 k1 k2 k3 ... u v wait loop: a scroll (kind 1) by (u, v) a frame (+ 0x44, + 0x48).
    DC_ROUTINE(0x167fa0, "CommandTEX_SCROLL_DATA__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr uint32_t kSite[5] = {0x168074, 0x168090, 0x1680b4, 0x1680c4, 0x1680d4};
        if (call.from == 0x167fc0)
            goto made;
        if (call.from)
            goto end;
        call.open(0x90, kSaves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kTexAnimeData, 0x167fc0)) // CTexAnimeData::CTexAnimeData
            return;
    made:
    {
        const uint32_t data = call.sp() + 0x30, args = r[17].uw[0];
        r[2].ud[0] = sh(static_cast<uint16_t>(world().texAnimeGroup));
        half(call, data + 2) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        half(call, data) = 1;
        head(call, data);
        r[2].ud[0] = sx(word(call, args + 0x20));
        call.ctx->fu[0] = word(call, r[2].uw[0]);
        word(call, data + 0x44) = call.ctx->fu[0];
        r[2].ud[0] = sx(word(call, args + 0x24));
        call.ctx->fu[0] = word(call, r[2].uw[0]);
        word(call, data + 0x48) = call.ctx->fu[0];
        r[2].ud[0] = sh(half(call, word(call, args + 0x28)));
        r[3].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, word(call, args + 0x2c)));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            half(call, data + 4) = 0xffff;
        }
    }
    end:
        if (textures(call, kSite))
            return;
        call.close(0x90, kSaves);
    }
    DC_RESUMES(0x167fa0, 0x167fc0, 0x168074, 0x168090, 0x1680b4, 0x1680c4, 0x1680d4);

    // void CTexAnimeData::Initialize(): a texture animation's data reset.
    DC_FUNCTION(0x1670d0, "Initialize__13CTexAnimeDataFv", void, CTexAnimeData_Initialize, (Pointer<CTexAnimeData> self))
    {
        self->kind = 65535;
        self->group = 0;
        self->duration = 0;
        at_103568(self.address + 8, 0, 24);
        self->srcGroup = 65535;
        at_103568(self.address + 32, 0, 24);
        self->dstGroup = 65535;
        self->srcH = 0;
        self->srcW = 0;
        self->srcY = 0;
        self->srcX = 0;
        self->dstY = 0;
        self->dstX = 0;
        self->scrollOffV = 0;
        self->scrollOffU = 0;
        self->scrollV = 0;
        self->scrollU = 0;
        self->next = 0;
        self->enableSlot = 65535;
    }

    // void CTextureAnime::Initialize(CTexAnimeData *, int): a texture animation bound to its data.
    DC_FUNCTION(0x167820, "Initialize__13CTextureAnimeFP13CTexAnimeDatai", void, CTextureAnime_Initialize, (Pointer<CTextureAnime> self, int a1, int a2))
    {
        self->animeData = a1;
        self->animeDataCount = a2;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            Pointer<CTextureAnime> textureAnime((i << 2) + self.address);
            textureAnime->first[0] = 0;
            textureAnime->current[0] = 0;
            textureAnime->last[0] = 0;
            textureAnime->frames[0] = 0;
            textureAnime->enabled[0] = 0;
            i++;
        }
    }

    // void CTextureAnime::Enable(int): a slot (0..23) on (its flag at + slot x 4). (The port's probe hook
    // (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_FUNCTION(0x167b40, "Enable__13CTextureAnimeFi", void, CTextureAnime_Enable, (Pointer<CTextureAnime> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 24)
            return;
        self->enabled[a1] = 1;
    }

    // void CTextureAnime::Disable(int): a slot (0..23) off: its flag cleared, its current key back to its first (+
    // 0x120 from + 0x60), its frame count (+ 0x180) cleared. (The port's probe hook (DC_PROBE_COPIES) wraps it and runs
    // it as its original.)
    DC_FUNCTION(0x167b80, "Disable__13CTextureAnimeFi", void, CTextureAnime_Disable, (int self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 24)
            return;
        Pointer<CTextureAnime> textureAnime(self + (a1 << 2));
        textureAnime->enabled[0] = 0;
        textureAnime->current[0] = textureAnime->first[0];
        textureAnime->frames[0] = 0;
    }

    // void CTextureAnime::DisableAll(): every slot stopped. (The port's probe hook (DC_PROBE_COPIES) wraps it and runs
    // it as its original.)
    DC_FUNCTION(0x167ae0, "DisableAll__13CTextureAnimeFv", void, CTextureAnime_DisableAll, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            CTextureAnime_Disable(self, i);
            i++;
        }
    }

    // CTexAnimeData *CTextureAnime::NewTexAnimeData(): a free texture animation data entry, taken.
    DC_FUNCTION(0x1678a0, "NewTexAnimeData__13CTextureAnimeFv", int, CTextureAnime_NewTexAnimeData, (Pointer<CTextureAnime> self))
    {
        int animeData = self->animeData;
        if (!animeData)
            return 0;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->animeDataCount))
                return 0;
            loopTurned();
            if (int16_t(*Pointer<uint16_t>(animeData)) == -1)
                return animeData;
            i++;
            animeData += 88;
        }
    }

    // int CTextureAnime::NewTexAnimeGroupData(int): a group's data, taken.
    DC_FUNCTION(0x167900, "NewTexAnimeGroupData__13CTextureAnimeFi", int, CTextureAnime_NewTexAnimeGroupData, (int self, int a1))
    {
        if (a1 < 0 || a1 >= 24)
            return 0;
        int newTexAnimeData = CTextureAnime_NewTexAnimeData(self);
        if (!newTexAnimeData)
            return 0;
        CTexAnimeData_Initialize(newTexAnimeData);
        int n = a1 << 2;
        Pointer<CTextureAnime> textureAnime(n + self);
        int n2 = textureAnime.address + 192;
        Pointer<CTexAnimeData> last(textureAnime->last[0]);
        if (last)
            last->next = newTexAnimeData;
        Element(CTextureAnime, last, uint32_t(n2)) = newTexAnimeData;
        *Pointer<uint32_t>(newTexAnimeData + 84) = 0;
        Pointer<CTextureAnime> textureAnime2(n + self);
        int n3 = textureAnime2.address + 288;
        if (!textureAnime2->current[0])
            Element(CTextureAnime, current, uint32_t(n3)) = newTexAnimeData;
        Pointer<CTextureAnime> textureAnime3(n + self);
        int n4 = textureAnime3.address + 96;
        if (!textureAnime3->first[0])
            Element(CTextureAnime, first, uint32_t(n4)) = newTexAnimeData;
        return newTexAnimeData;
    }

    // int CTextureAnime::EnterTexAnime(CTexAnimeData *): an animation entered in its group and slot.
    DC_FUNCTION(0x1679e0, "EnterTexAnime__13CTextureAnimeFP13CTexAnimeData", int, CTextureAnime_EnterTexAnime, (int self, Pointer<CTexAnimeData> a1))
    {
        Pointer<CTexAnimeData> newTexAnimeGroupData(CTextureAnime_NewTexAnimeGroupData(self, int16_t(a1->group)));
        if (!newTexAnimeGroupData)
            return 0;
        newTexAnimeGroupData->kind = a1->kind;
        newTexAnimeGroupData->group = a1->group;
        newTexAnimeGroupData->duration = a1->duration;
        newTexAnimeGroupData->enableSlot = a1->enableSlot;
        uint64_t srcTex0 = a1->srcTex0;
        uint64_t srcMipTbp1 = a1->srcMipTbp1;
        *Pointer<uint64_t>(newTexAnimeGroupData.address + 8) = *Pointer<uint64_t>(a1.address + 8);
        newTexAnimeGroupData->srcTex0 = srcTex0;
        newTexAnimeGroupData->srcMipTbp1 = srcMipTbp1;
        uint64_t dstTex0 = a1->dstTex0;
        uint64_t dstMipTbp1 = a1->dstMipTbp1;
        *Pointer<uint64_t>(newTexAnimeGroupData.address + 32) = *Pointer<uint64_t>(a1.address + 32);
        newTexAnimeGroupData->dstTex0 = dstTex0;
        newTexAnimeGroupData->dstMipTbp1 = dstMipTbp1;
        newTexAnimeGroupData->srcX = a1->srcX;
        newTexAnimeGroupData->srcY = int16_t(newTexAnimeGroupData->srcHeight) - int16_t(a1->srcY) - int16_t(a1->srcH);
        newTexAnimeGroupData->srcW = a1->srcW;
        newTexAnimeGroupData->srcH = a1->srcH;
        newTexAnimeGroupData->dstX = a1->dstX;
        newTexAnimeGroupData->dstY = int16_t(newTexAnimeGroupData->dstHeight) - int16_t(a1->dstY) - int16_t(a1->srcH);
        newTexAnimeGroupData->scrollU = a1->scrollU;
        newTexAnimeGroupData->scrollV = a1->scrollV;
        return 1;
    }

    // void CTextureAnime::TexAnime(int): the texture animations stepped: each slot's frame moved into its texture's
    // place in GS memory (MGMoveImage; the port moves it natively) and its packet built (sceVif1Pk*: the VIF/GS packet
    // the original writes in RAM).
    DC_FUNCTION(0x167170, "TexAnime__13CTextureAnimeFi", int, CTextureAnime_TexAnime, (int self, int a1))
    {
        Frame<0x100> frame;
        World &w = world();
        for (int i = 0; turn(i < 24); i++)
        {
            Pointer<CTextureAnime> textureAnime(self + (i << 2));
            if (textureAnime->enabled[0])
            {
                Pointer<CTexAnimeData> current(textureAnime->current[0]);
                if (current)
                {
                    int enableSlot = int16_t(current->enableSlot);
                    if (enableSlot >= 0)
                        CTextureAnime_Enable(self, enableSlot);
                }
            }
        }
        int i2 = 0;
        int srcH;
        int srcW;
        int srcY;
        int fptosi2;
        int fptosi3;
        int n4;
        int n5;
        int n6;
        int n7;
        int dstX;
        int dstY;
        int n8;
        int srcY2;
        int n9;
        int dstX2;
        int n10;
        int srcX;
        int n11;
        int n12;
        int n13;
        int dstY2;
        int srcX2;
        int srcY3;
        int n14;
        int n15;
        Float scrollU;
        Float f;
        Float f2;
        Float scrollOffU;
        Float scrollV;
        Float f3;
        Float f4;
        Float scrollOffV;
        int next;
        for (;;)
        {
            int n = i2 < 24;
            if (!n)
                return n;
            loopTurned();
            int n2 = i2 << 2;
            Pointer<CTextureAnime> textureAnime2(self + n2);
            if (textureAnime2->enabled[0])
            {
                int n3 = textureAnime2.address + 288;
                Pointer<CTexAnimeData> current2(textureAnime2->current[0]);
                if (current2 && int16_t(current2->srcGroup) == a1 && int16_t(current2->dstGroup) == a1)
                {
                    while (turn(true))
                    {
                        if (!current2->kind)
                        {
                            srcH = int16_t(current2->srcH);
                            srcW = int16_t(current2->srcW);
                            srcY = int16_t(current2->srcY);
                            Pointer<IntRect>(frame + 0x90)->x = int16_t(current2->srcX);
                            Member(IntRect, y, frame + 0x94) = srcY;
                            Member(IntRect, w, frame + 0x98) = srcW;
                            Member(IntRect, h, frame + 0x9c) = srcH;
                            MGMoveImage(current2.address + 16, frame + 0x90, current2.address + 40, int16_t(current2->dstX), int16_t(current2->dstY), 0);
                            if (int16_t(current2->srcW) == int16_t(current2->srcWidth) && int16_t(current2->srcH) == int16_t(current2->srcHeight) && int16_t(current2->srcKind) == 1)
                            {
                                *Pointer<uint16_t>(frame + 0xf0) = (*Pointer<uint16_t>(frame + 0xf0) & -16384) | (int((current2->srcTex0 << 13) >> 50) & 16383);
                                *Pointer<uint64_t>(frame + 0xf0) = (*Pointer<uint64_t>(frame + 0xf0) & 0xfffffffffff03fffull) | 16384;
                                *Pointer<uint16_t>(frame + 0xf2) = (*Pointer<uint16_t>(frame + 0xf2) & -1009) | ((int((uint64_t(*Pointer<uint8_t>(current2.address + 22)) << 57) >> 60) & 63) << 4);
                                *Pointer<uint16_t>(frame + 0xf8) = (*Pointer<uint16_t>(frame + 0xf8) & -16384) | (int((current2->dstTex0 << 13) >> 50) & 16383);
                                *Pointer<uint64_t>(frame + 0xf8) = (*Pointer<uint64_t>(frame + 0xf8) & 0xfffffffffff03fffull) | 16384;
                                *Pointer<uint16_t>(frame + 0xfa) = (*Pointer<uint16_t>(frame + 0xfa) & -1009) | ((int((uint64_t(*Pointer<uint8_t>(current2.address + 46)) << 57) >> 60) & 63) << 4);
                                Pointer<IntRect>(frame + 0xa0)->x = 0;
                                Member(IntRect, y, frame + 0xa4) = 0;
                                Member(IntRect, w, frame + 0xa8) = 16;
                                Member(IntRect, h, frame + 0xac) = 16;
                                MGMoveImage(frame + 0xf0, frame + 0xa0, frame + 0xf8, 0, 0, 0);
                            }
                        }
                        if (int16_t(current2->kind) == 1)
                        {
                            fptosi2 = fptosi(asFloat(current2->scrollOffU));
                            fptosi3 = fptosi(asFloat(current2->scrollOffV));
                            n4 = int16_t(current2->srcX) + fptosi2;
                            n5 = int16_t(current2->srcY) + fptosi3;
                            n6 = int16_t(current2->srcW) - fptosi2;
                            n7 = int16_t(current2->srcH) - fptosi3;
                            dstX = int16_t(current2->dstX);
                            dstY = int16_t(current2->dstY);
                            if (n6 > 0 && n7 > 0)
                            {
                                Pointer<IntRect>(frame + 0xb0)->x = n4;
                                Member(IntRect, y, frame + 0xb4) = n5;
                                Member(IntRect, w, frame + 0xb8) = n6;
                                Member(IntRect, h, frame + 0xbc) = n7;
                                MGMoveImage(current2.address + 16, frame + 0xb0, current2.address + 40, dstX, dstY, 0);
                            }
                            n8 = int16_t(current2->srcX) + fptosi2;
                            srcY2 = int16_t(current2->srcY);
                            n9 = int16_t(current2->srcW) - fptosi2;
                            dstX2 = int16_t(current2->dstX);
                            n10 = int16_t(current2->dstY) + int16_t(current2->srcH) - fptosi3;
                            if (n9 > 0 && fptosi3 > 0)
                            {
                                Pointer<IntRect>(frame + 0xc0)->x = n8;
                                Member(IntRect, y, frame + 0xc4) = srcY2;
                                Member(IntRect, w, frame + 0xc8) = n9;
                                Member(IntRect, h, frame + 0xcc) = fptosi3;
                                MGMoveImage(current2.address + 16, frame + 0xc0, current2.address + 40, dstX2, n10, 0);
                            }
                            srcX = int16_t(current2->srcX);
                            n11 = int16_t(current2->srcY) + fptosi3;
                            n12 = int16_t(current2->srcH) - fptosi3;
                            n13 = int16_t(current2->dstX) + int16_t(current2->srcW) - fptosi2;
                            dstY2 = int16_t(current2->dstY);
                            if (fptosi2 > 0 && n12 > 0)
                            {
                                Pointer<IntRect>(frame + 0xd0)->x = srcX;
                                Member(IntRect, y, frame + 0xd4) = n11;
                                Member(IntRect, w, frame + 0xd8) = fptosi2;
                                Member(IntRect, h, frame + 0xdc) = n12;
                                MGMoveImage(current2.address + 16, frame + 0xd0, current2.address + 40, n13, dstY2, 0);
                            }
                            srcX2 = int16_t(current2->srcX);
                            srcY3 = int16_t(current2->srcY);
                            n14 = srcX2 + int16_t(current2->srcW) - fptosi2;
                            n15 = int16_t(current2->dstY) + int16_t(current2->srcH) - fptosi3;
                            if (fptosi2 > 0 && fptosi3 > 0)
                            {
                                Pointer<IntRect>(frame + 0xe0)->x = srcX2;
                                Member(IntRect, y, frame + 0xe4) = srcY3;
                                Member(IntRect, w, frame + 0xe8) = fptosi2;
                                Member(IntRect, h, frame + 0xec) = fptosi3;
                                MGMoveImage(current2.address + 16, frame + 0xe0, current2.address + 40, n14, n15, 0);
                            }
                        }
                        if (int16_t(current2->kind) == 1 && !w.texAnimeStopped)
                        {
                            scrollU = asFloat(current2->scrollU);
                            if (0.0f != scrollU)
                            {
                                f = asFloat(current2->scrollOffU) + scrollU;
                                current2->scrollOffU = f.bits;
                                f2 = Float(int16_t(current2->srcW));
                                if (f >= f2)
                                    current2->scrollOffU = (f - f2).bits;
                                scrollOffU = asFloat(current2->scrollOffU);
                                if (scrollOffU < 0.0f)
                                    current2->scrollOffU = (Float(int16_t(current2->srcW)) + scrollOffU).bits;
                            }
                            scrollV = asFloat(current2->scrollV);
                            if (0.0f != scrollV)
                            {
                                f3 = asFloat(current2->scrollOffV) + scrollV;
                                current2->scrollOffV = f3.bits;
                                f4 = Float(int16_t(current2->srcH));
                                if (f3 >= f4)
                                    current2->scrollOffV = (f3 - f4).bits;
                                scrollOffV = asFloat(current2->scrollOffV);
                                if (scrollOffV < 0.0f)
                                    current2->scrollOffV = (Float(int16_t(current2->srcH)) + scrollOffV).bits;
                            }
                        }
                        if (current2->duration)
                            break;
                        next = current2->next;
                        if (!next)
                            break;
                        current2 = Pointer<CTexAnimeData>(next);
                    }
                    if (!w.texAnimeStopped)
                    {
                        Pointer<CTextureAnime> textureAnime3(n2 + self);
                        textureAnime3->frames[0]++;
                    }
                    int duration = int16_t(current2->duration);
                    if (duration < 0)
                        Pointer<CTextureAnime>(n2 + self)->frames[0] = 0;
                    else
                    {
                        Pointer<CTextureAnime> textureAnime4(n2 + self);
                        int n16 = textureAnime4.address + 384;
                        if (duration < int(textureAnime4->frames[0]))
                        {
                            *Pointer<uint32_t>(n16) = 0;
                            *Pointer<uint32_t>(n3) = *Pointer<uint32_t>(*Pointer<uint32_t>(n3) + 84);
                            if (!*Pointer<uint32_t>(n3))
                                *Pointer<uint32_t>(n3) = *Pointer<uint32_t>(textureAnime4.address + 96);
                        }
                    }
                }
            }
            i2++;
        }
    }

    // CTexAnimeData::CTexAnimeData(): it calls CTexAnimeData::Initialize.
    DC_FUNCTION(0x1670a0, "__ct__13CTexAnimeDataFv", int, CTexAnimeData_construct, (int self))
    {
        CTexAnimeData_Initialize(self);
        return self;
    }

    // CTextureAnime::CTextureAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_FUNCTION(0x167870, "__ct__13CTextureAnimeFP13CTexAnimeDatai", int, CTextureAnime_construct2, (int self, int a1, int a2))
    {
        CTextureAnime_Initialize(self, a1, a2);
        return self;
    }
}
