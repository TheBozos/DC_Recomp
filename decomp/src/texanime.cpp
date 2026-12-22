// A model's texture-animation script (CTextureAnime::LoadCFGFile): its tags (TEX_ANIME, TEX_ANIME_DATA,
// TEX_ANIME_DATA2, TEX_SCROLL_DATA, TEX_ANIME_END; 0x266970, handlers at 0x266B70) run through a CScriptInterpreter
// and enter each animation in the anime. The anime being loaded and the group its tags fill left guest RAM for the
// native world (world.h: texAnime...), so the loader and every handler that reads them are here, written register by
// register and resumable at each of their calls. The anime (CTextureAnime) and the textures stay the original's.
#include "dc/decomp/ps2float.h"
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

    namespace
    { // the CTextureManager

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
        CScriptInterpreter_SetTAG(frame + 0x30, Command_4, 5);
        do
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(frame + 0x30);
            if (nextTAG < 0)
                return;
            callAt<void>(CommandExe_3[nextTAG], int(frame + 0x454));
        } while (turn(true));
    }

    // TEX_ANIME group on: the group the next data fill; the group's slot enabled or disabled.
    DC_FUNCTION(0x167c80, "CommandTEX_ANIME__FPPv", void, CommandTEX_ANIME, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        w.texAnimeGroup = *Pointer<uint32_t>(a0->args[0]);
        int texAnime = w.texAnime;
        int texAnimeGroup = w.texAnimeGroup;
        if (*Pointer<uint32_t>(a0->args[1]))
            CTextureAnime_Enable(texAnime, texAnimeGroup);
        else
            CTextureAnime_Disable(texAnime, texAnimeGroup);
    }

    // TEX_ANIME_DATA from to k0 k1 k2 k3 ... loop: a texture copied over another (CTexAnimeData at sp + 0x50, kind 0):
    // both textures found (GetTexture(name, -1)), copies of them made at sp + 0x58 and + 0x70 (each cleared, its
    // first half -1), and the data entered in the anime; + 4 is -1 for a looping one. s3/s2 the copies, s1 args then
    // the first texture, s0 the second's name then the texture.
    DC_FUNCTION(0x167ce0, "CommandTEX_ANIME_DATA__FPPv", void, CommandTEX_ANIME_DATA, (int a0))
    {
        Frame<0xb0> frame;
        World &w = world();
        CTexAnimeData_construct(frame + 0x50);
        *Pointer<uint16_t>(frame + 0x50) = 0;
        *Pointer<uint16_t>(frame + 0x52) = w.texAnimeGroup;
        int n = *Pointer<uint32_t>(a0);
        *Pointer<uint16_t>(frame + 0x88) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 4));
        *Pointer<uint16_t>(frame + 0x8a) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 8));
        *Pointer<uint16_t>(frame + 0x8c) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 12));
        *Pointer<uint16_t>(frame + 0x8e) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 16));
        int n2 = *Pointer<uint32_t>(a0 + 20);
        *Pointer<uint16_t>(frame + 0x90) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 24));
        *Pointer<uint16_t>(frame + 0x92) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 28));
        *Pointer<uint16_t>(frame + 0x54) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 32));
        if (*Pointer<uint32_t>(*Pointer<uint32_t>(a0 + 36)))
            *Pointer<uint16_t>(frame + 0x54) = 65535;
        int texture2 = CTextureManager_GetTexture2(TexManager, n, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, n2, -1);
        memset(frame + 0x58, 0, 24);
        *Pointer<uint16_t>(frame + 0x58) = 65535;
        memset(frame + 0x70, 0, 24);
        *Pointer<uint16_t>(frame + 0x70) = 65535;
        if (!texture2)
            return;
        if (!texture22)
            return;
        CTextureTexAnime_Copy(frame + 0x58, texture2);
        CTextureTexAnime_Copy(frame + 0x70, texture22);
        CTextureAnime_EnterTexAnime(w.texAnime, frame + 0x50);
    }

    // TEX_ANIME_DATA2 from to k0 k1 k2 k3 ... loop wait: as TEX_ANIME_DATA (kind 0) with a wait (+ 6), the copies in
    // the data itself.
    DC_FUNCTION(0x167e60, "CommandTEX_ANIME_DATA2__FPPv", void, CommandTEX_ANIME_DATA2, (int a0))
    {
        Frame<0x90> frame;
        World &w = world();
        CTexAnimeData_construct(frame + 0x30);
        *Pointer<uint16_t>(frame + 0x30) = 0;
        *Pointer<uint16_t>(frame + 0x32) = w.texAnimeGroup;
        int n = *Pointer<uint32_t>(a0);
        *Pointer<uint16_t>(frame + 0x68) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 4));
        *Pointer<uint16_t>(frame + 0x6a) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 8));
        *Pointer<uint16_t>(frame + 0x6c) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 12));
        *Pointer<uint16_t>(frame + 0x6e) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 16));
        int n2 = *Pointer<uint32_t>(a0 + 20);
        *Pointer<uint16_t>(frame + 0x70) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 24));
        *Pointer<uint16_t>(frame + 0x72) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 28));
        *Pointer<uint16_t>(frame + 0x34) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 32));
        int n3 = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + 36));
        *Pointer<uint16_t>(frame + 0x36) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 40));
        if (n3)
            *Pointer<uint16_t>(frame + 0x34) = 65535;
        int texture2 = CTextureManager_GetTexture2(TexManager, n, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, n2, -1);
        if (texture2 && texture22)
        {
            CTextureTexAnime_Copy(frame + 0x38, texture2);
            CTextureTexAnime_Copy(frame + 0x50, texture22);
            CTextureAnime_EnterTexAnime(w.texAnime, frame + 0x30);
        }
    }

    // TEX_SCROLL_DATA from to k0 k1 k2 k3 ... u v wait loop: a scroll (kind 1) by (u, v) a frame (+ 0x44, + 0x48).
    DC_FUNCTION(0x167fa0, "CommandTEX_SCROLL_DATA__FPPv", void, CommandTEX_SCROLL_DATA, (int a0))
    {
        Frame<0x90> frame;
        World &w = world();
        CTexAnimeData_construct(frame + 0x30);
        *Pointer<uint16_t>(frame + 0x32) = w.texAnimeGroup;
        *Pointer<uint16_t>(frame + 0x30) = 1;
        *Pointer<uint16_t>(frame + 0x32) = w.texAnimeGroup;
        int n = *Pointer<uint32_t>(a0);
        *Pointer<uint16_t>(frame + 0x68) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 4));
        *Pointer<uint16_t>(frame + 0x6a) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 8));
        *Pointer<uint16_t>(frame + 0x6c) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 12));
        *Pointer<uint16_t>(frame + 0x6e) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 16));
        int n2 = *Pointer<uint32_t>(a0 + 20);
        *Pointer<uint16_t>(frame + 0x70) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 24));
        *Pointer<uint16_t>(frame + 0x72) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 28));
        *Pointer<uint32_t>(frame + 0x74) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + 32));
        *Pointer<uint32_t>(frame + 0x78) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + 36));
        *Pointer<uint16_t>(frame + 0x34) = *Pointer<uint16_t>(*Pointer<uint32_t>(a0 + 40));
        if (*Pointer<uint32_t>(*Pointer<uint32_t>(a0 + 44)))
            *Pointer<uint16_t>(frame + 0x34) = 65535;
        int texture2 = CTextureManager_GetTexture2(TexManager, n, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, n2, -1);
        if (texture2 && texture22)
        {
            CTextureTexAnime_Copy(frame + 0x38, texture2);
            CTextureTexAnime_Copy(frame + 0x50, texture22);
            CTextureAnime_EnterTexAnime(w.texAnime, frame + 0x30);
        }
    }

    // void CTexAnimeData::Initialize(): a texture animation's data reset.
    DC_FUNCTION(0x1670d0, "Initialize__13CTexAnimeDataFv", void, CTexAnimeData_Initialize, (Pointer<CTexAnimeData> self))
    {
        self->kind = -1;
        self->group = 0;
        self->duration = 0;
        memset(int(AddressOf(self, srcGroup).address), 0, 24);
        self->srcGroup = -1;
        memset(int(AddressOf(self, dstGroup).address), 0, 24);
        self->dstGroup = -1;
        self->srcH = 0;
        self->srcW = 0;
        self->srcY = 0;
        self->srcX = 0;
        self->dstY = 0;
        self->dstX = 0;
        self->scrollOffV = 0.0f;
        self->scrollOffU = 0.0f;
        self->scrollV = 0.0f;
        self->scrollU = 0.0f;
        self->next = nullptr;
        self->enableSlot = -1;
    }

    // void CTextureAnime::Initialize(CTexAnimeData *, int): a texture animation bound to its data.
    DC_FUNCTION(0x167820, "Initialize__13CTextureAnimeFP13CTexAnimeDatai", void, CTextureAnime_Initialize, (Pointer<CTextureAnime> self, int a1, int a2))
    {
        self->animeData = a1;
        self->animeDataCount = a2;
        for (int i = 0; turn(i < 24); i++)
        {
            self->first[i] = nullptr;
            self->current[i] = nullptr;
            self->last[i] = nullptr;
            self->frames[i] = 0;
            self->enabled[i] = 0;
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
    DC_FUNCTION(0x167b80, "Disable__13CTextureAnimeFi", void, CTextureAnime_Disable, (Pointer<CTextureAnime> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 24)
            return;
        self->enabled[a1] = 0;
        self->current[a1] = self->first[a1];
        self->frames[a1] = 0;
    }

    // void CTextureAnime::DisableAll(): every slot stopped. (The port's probe hook (DC_PROBE_COPIES) wraps it and runs
    // it as its original.)
    DC_FUNCTION(0x167ae0, "DisableAll__13CTextureAnimeFv", void, CTextureAnime_DisableAll, (int self))
    {
        for (int i = 0; turn(i < 24); i++)
            CTextureAnime_Disable(self, i);
    }

    // CTexAnimeData *CTextureAnime::NewTexAnimeData(): a free texture animation data entry, taken.
    DC_FUNCTION(0x1678a0, "NewTexAnimeData__13CTextureAnimeFv", int, CTextureAnime_NewTexAnimeData, (Pointer<CTextureAnime> self))
    {
        int animeData = self->animeData;
        if (!animeData)
            return 0;
        int i = 0;
        while (turn(i < self->animeDataCount))
        {
            if (int16_t(*Pointer<uint16_t>(animeData)) == -1)
                return animeData;
            i++;
            animeData += 88;
        }
        return 0;
    }

    // int CTextureAnime::NewTexAnimeGroupData(int): a group's data, taken.
    DC_FUNCTION(0x167900, "NewTexAnimeGroupData__13CTextureAnimeFi", int, CTextureAnime_NewTexAnimeGroupData, (Pointer<CTextureAnime> self, int a1))
    {
        if (a1 < 0 || a1 >= 24)
            return 0;
        int newTexAnimeData = CTextureAnime_NewTexAnimeData(self);
        if (!newTexAnimeData)
            return 0;
        CTexAnimeData_Initialize(newTexAnimeData);
        Pointer<CTexAnimeData> last = self->last[a1];
        if (last)
            last->next = Pointer<CTexAnimeData>(newTexAnimeData);
        self->last[a1] = Pointer<CTexAnimeData>(newTexAnimeData);
        *Pointer<uint32_t>(newTexAnimeData + 84) = 0;
        if (!self->current[a1])
            self->current[a1] = Pointer<CTexAnimeData>(newTexAnimeData);
        if (!self->first[a1])
            self->first[a1] = Pointer<CTexAnimeData>(newTexAnimeData);
        return newTexAnimeData;
    }

    // int CTextureAnime::EnterTexAnime(CTexAnimeData *): an animation entered in its group and slot.
    DC_FUNCTION(0x1679e0, "EnterTexAnime__13CTextureAnimeFP13CTexAnimeData", int, CTextureAnime_EnterTexAnime, (int self, Pointer<CTexAnimeData> a1))
    {
        Pointer<CTexAnimeData> newTexAnimeGroupData(CTextureAnime_NewTexAnimeGroupData(self, a1->group));
        if (!newTexAnimeGroupData)
            return 0;
        newTexAnimeGroupData->kind = uint16_t(a1->kind);
        newTexAnimeGroupData->group = uint16_t(a1->group);
        newTexAnimeGroupData->duration = uint16_t(a1->duration);
        newTexAnimeGroupData->enableSlot = uint16_t(a1->enableSlot);
        uint64_t srcTex0 = a1->srcTex0;
        uint64_t srcMipTbp1 = a1->srcMipTbp1;
        *Pointer<uint64_t>(int(AddressOf(newTexAnimeGroupData, srcGroup).address)) = *Pointer<uint64_t>(int(AddressOf(a1, srcGroup).address));
        newTexAnimeGroupData->srcTex0 = srcTex0;
        newTexAnimeGroupData->srcMipTbp1 = srcMipTbp1;
        uint64_t dstTex0 = a1->dstTex0;
        uint64_t dstMipTbp1 = a1->dstMipTbp1;
        *Pointer<uint64_t>(int(AddressOf(newTexAnimeGroupData, dstGroup).address)) = *Pointer<uint64_t>(int(AddressOf(a1, dstGroup).address));
        newTexAnimeGroupData->dstTex0 = dstTex0;
        newTexAnimeGroupData->dstMipTbp1 = dstMipTbp1;
        newTexAnimeGroupData->srcX = uint16_t(a1->srcX);
        newTexAnimeGroupData->srcY = newTexAnimeGroupData->srcHeight - a1->srcY - a1->srcH;
        newTexAnimeGroupData->srcW = uint16_t(a1->srcW);
        newTexAnimeGroupData->srcH = uint16_t(a1->srcH);
        newTexAnimeGroupData->dstX = uint16_t(a1->dstX);
        newTexAnimeGroupData->dstY = newTexAnimeGroupData->dstHeight - a1->dstY - a1->srcH;
        newTexAnimeGroupData->scrollU = a1->scrollU;
        newTexAnimeGroupData->scrollV = a1->scrollV;
        return 1;
    }

    // void CTextureAnime::TexAnime(int): the texture animations stepped: each slot's frame moved into its texture's
    // place in GS memory (MGMoveImage; the port moves it natively) and its packet built (sceVif1Pk*: the VIF/GS packet
    // the original writes in RAM).
    DC_FUNCTION(0x167170, "TexAnime__13CTextureAnimeFi", void, CTextureAnime_TexAnime, (Pointer<CTextureAnime> self, int a1))
    {
        Frame<0x100> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        Pointer<IntRect> intRect6(frame + 0xe0);
        World &w = world();
        for (int i = 0; turn(i < 24); i++)
        {
            if (self->enabled[i])
            {
                Pointer<CTexAnimeData> current = self->current[i];
                if (current)
                {
                    int enableSlot = current->enableSlot;
                    if (enableSlot >= 0)
                        CTextureAnime_Enable(self, enableSlot);
                }
            }
        }
        for (int i = 0; turn(i < 24); i++)
        {
            if (self->enabled[i])
            {
                Pointer<CTexAnimeData> current = self->current[i];
                if (current && current->srcGroup == a1 && current->dstGroup == a1)
                {
                    do
                    {
                        if (!current->kind)
                        {
                            int srcH = current->srcH;
                            int srcW = current->srcW;
                            int srcY = current->srcY;
                            intRect->x = current->srcX;
                            intRect->y = srcY;
                            intRect->w = srcW;
                            intRect->h = srcH;
                            MGMoveImage(AddressOf(current, srcTex0), intRect, AddressOf(current, dstTex0), current->dstX, current->dstY, 0);
                            if (current->srcW == current->srcWidth && current->srcH == current->srcHeight && current->srcKind == 1)
                            {
                                *Pointer<uint16_t>(frame + 0xf0) = (*Pointer<uint16_t>(frame + 0xf0) & -16384) | (int((current->srcTex0 << 13) >> 50) & 16383);
                                *Pointer<uint64_t>(frame + 0xf0) = (*Pointer<uint64_t>(frame + 0xf0) & 0xfffffffffff03fffull) | 16384;
                                *Pointer<uint16_t>(frame + 0xf2) = (*Pointer<uint16_t>(frame + 0xf2) & -1009) | ((int((uint64_t(*Pointer<uint8_t>(current.address + 22)) << 57) >> 60) & 63) << 4);
                                *Pointer<uint16_t>(frame + 0xf8) = (*Pointer<uint16_t>(frame + 0xf8) & -16384) | (int((current->dstTex0 << 13) >> 50) & 16383);
                                *Pointer<uint64_t>(frame + 0xf8) = (*Pointer<uint64_t>(frame + 0xf8) & 0xfffffffffff03fffull) | 16384;
                                *Pointer<uint16_t>(frame + 0xfa) = (*Pointer<uint16_t>(frame + 0xfa) & -1009) | ((int((uint64_t(*Pointer<uint8_t>(current.address + 46)) << 57) >> 60) & 63) << 4);
                                intRect2->x = 0;
                                intRect2->y = 0;
                                intRect2->w = 16;
                                intRect2->h = 16;
                                MGMoveImage(frame + 0xf0, intRect2, frame + 0xf8, 0, 0, 0);
                            }
                        }
                        if (current->kind == 1)
                        {
                            int fptosi2 = fptosi(current->scrollOffU);
                            int fptosi3 = fptosi(current->scrollOffV);
                            int n = current->srcX + fptosi2;
                            int n2 = current->srcY + fptosi3;
                            int n3 = current->srcW - fptosi2;
                            int n4 = current->srcH - fptosi3;
                            int dstX = current->dstX;
                            int dstY = current->dstY;
                            if (n3 > 0 && n4 > 0)
                            {
                                intRect3->x = n;
                                intRect3->y = n2;
                                intRect3->w = n3;
                                intRect3->h = n4;
                                MGMoveImage(AddressOf(current, srcTex0), intRect3, AddressOf(current, dstTex0), dstX, dstY, 0);
                            }
                            int n5 = current->srcX + fptosi2;
                            int srcY = current->srcY;
                            int n6 = current->srcW - fptosi2;
                            int dstX2 = current->dstX;
                            int n7 = current->dstY + current->srcH - fptosi3;
                            if (n6 > 0 && fptosi3 > 0)
                            {
                                intRect4->x = n5;
                                intRect4->y = srcY;
                                intRect4->w = n6;
                                intRect4->h = fptosi3;
                                MGMoveImage(AddressOf(current, srcTex0), intRect4, AddressOf(current, dstTex0), dstX2, n7, 0);
                            }
                            int srcX = current->srcX;
                            int n8 = current->srcY + fptosi3;
                            int n9 = current->srcH - fptosi3;
                            int n10 = current->dstX + current->srcW - fptosi2;
                            int dstY2 = current->dstY;
                            if (fptosi2 > 0 && n9 > 0)
                            {
                                intRect5->x = srcX;
                                intRect5->y = n8;
                                intRect5->w = fptosi2;
                                intRect5->h = n9;
                                MGMoveImage(AddressOf(current, srcTex0), intRect5, AddressOf(current, dstTex0), n10, dstY2, 0);
                            }
                            int srcX2 = current->srcX;
                            int srcY2 = current->srcY;
                            int n11 = srcX2 + current->srcW - fptosi2;
                            int n12 = current->dstY + current->srcH - fptosi3;
                            if (fptosi2 > 0 && fptosi3 > 0)
                            {
                                intRect6->x = srcX2;
                                intRect6->y = srcY2;
                                intRect6->w = fptosi2;
                                intRect6->h = fptosi3;
                                MGMoveImage(AddressOf(current, srcTex0), intRect6, AddressOf(current, dstTex0), n11, n12, 0);
                            }
                        }
                        if (current->kind == 1 && !w.texAnimeStopped)
                        {
                            Float scrollU = current->scrollU;
                            if (0.0f != scrollU)
                            {
                                Float f2 = current->scrollOffU + scrollU;
                                current->scrollOffU = f2;
                                Float f3 = Float(current->srcW);
                                if (f2 >= f3)
                                    current->scrollOffU = f2 - f3;
                                Float scrollOffU = current->scrollOffU;
                                if (scrollOffU < 0.0f)
                                    current->scrollOffU = Float(current->srcW) + scrollOffU;
                            }
                            Float scrollV = current->scrollV;
                            if (0.0f != scrollV)
                            {
                                Float f2 = current->scrollOffV + scrollV;
                                current->scrollOffV = f2;
                                Float f3 = Float(current->srcH);
                                if (f2 >= f3)
                                    current->scrollOffV = f2 - f3;
                                Float scrollOffV = current->scrollOffV;
                                if (scrollOffV < 0.0f)
                                    current->scrollOffV = Float(current->srcH) + scrollOffV;
                            }
                        }
                        if (current->duration)
                            break;
                        int next = current->next.address;
                        if (!next)
                            break;
                        current = Pointer<CTexAnimeData>(next);
                    } while (turn(true));
                    if (!w.texAnimeStopped)
                        self->frames[i]++;
                    int duration = current->duration;
                    if (duration < 0)
                        self->frames[i] = 0;
                    else if (duration < self->frames[i])
                    {
                        self->frames[i] = 0;
                        self->current[i] = self->current[i]->next;
                        if (!self->current[i])
                            self->current[i] = self->first[i];
                    }
                }
            }
        }
    }

    // CTexAnimeData::CTexAnimeData(): it calls CTexAnimeData::Initialize.
    DC_FUNCTION(0x1670a0, "__ct__13CTexAnimeDataFv", int, CTexAnimeData_construct, (int self))
    {
        CTexAnimeData_Initialize(self);
        return self;
    }

    // CTextureAnime::CTextureAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_FUNCTION(0x167870, "__ct__13CTextureAnimeFP13CTexAnimeDatai", void, CTextureAnime_construct2, (int self, int a1, int a2))
    {
        CTextureAnime_Initialize(self, a1, a2);
    }
}
