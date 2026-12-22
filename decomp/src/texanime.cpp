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
    DC_FUNCTION(0x167bc0, "LoadCFGFile__13CTextureAnimeFPci", void, CTextureAnime_LoadCFGFile, (Pointer<CTextureAnime> self, Pointer<char> text, int size))
    {
        Frame<0x8c0> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        Pointer<uint8_t> bytes2(frame + 0x454);
        World &w = world();
        w.texAnime = self;
        w.texAnimeGroup = 0;
        CTextureAnime_DisableAll(self);
        CScriptInterpreter_construct(bytes);
        CScriptInterpreter_SetScript(bytes, text, size);
        CScriptInterpreter_SetTAG(bytes, Command_4, 5);
        do
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(bytes);
            if (nextTAG < 0)
                return;
            callAt<void>(CommandExe_3[nextTAG], bytes2);
        } while (turn(true));
    }

    // TEX_ANIME group on: the group the next data fill; the group's slot enabled or disabled.
    DC_FUNCTION(0x167c80, "CommandTEX_ANIME__FPPv", void, CommandTEX_ANIME, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.texAnimeGroup = **args;
        Pointer<CTextureAnime> texAnime = w.texAnime;
        int texAnimeGroup = w.texAnimeGroup;
        if (*args[1])
            CTextureAnime_Enable(texAnime, texAnimeGroup);
        else
            CTextureAnime_Disable(texAnime, texAnimeGroup);
    }

    // TEX_ANIME_DATA from to k0 k1 k2 k3 ... loop: a texture copied over another (CTexAnimeData at sp + 0x50, kind 0):
    // both textures found (GetTexture(name, -1)), copies of them made at sp + 0x58 and + 0x70 (each cleared, its
    // first half -1), and the data entered in the anime; + 4 is -1 for a looping one. s3/s2 the copies, s1 args then
    // the first texture, s0 the second's name then the texture.
    DC_FUNCTION(0x167ce0, "CommandTEX_ANIME_DATA__FPPv", void, CommandTEX_ANIME_DATA, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<CTexAnimeData> texAnimeData(frame + 0x50);
        World &w = world();
        CTexAnimeData_construct(texAnimeData);
        texAnimeData->kind = 0;
        texAnimeData->group = w.texAnimeGroup;
        int name = args->address;
        texAnimeData->srcX = *args[1].as<uint16_t>();
        texAnimeData->srcY = *args[2].as<uint16_t>();
        texAnimeData->srcW = *args[3].as<uint16_t>();
        texAnimeData->srcH = *args[4].as<uint16_t>();
        int name2 = args[5].address;
        texAnimeData->dstX = *args[6].as<uint16_t>();
        texAnimeData->dstY = *args[7].as<uint16_t>();
        texAnimeData->duration = *args[8].as<uint16_t>();
        if (*args[9])
            texAnimeData->duration = -1;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, name2, -1);
        memset(AddressOf(texAnimeData, srcGroup), 0, 24);
        texAnimeData->srcGroup = -1;
        memset(AddressOf(texAnimeData, dstGroup), 0, 24);
        texAnimeData->dstGroup = -1;
        if (!texture)
            return;
        if (!texture2)
            return;
        CTextureTexAnime_Copy(AddressOf(texAnimeData, srcGroup), texture);
        CTextureTexAnime_Copy(AddressOf(texAnimeData, dstGroup), texture2);
        CTextureAnime_EnterTexAnime(w.texAnime, texAnimeData);
    }

    // TEX_ANIME_DATA2 from to k0 k1 k2 k3 ... loop wait: as TEX_ANIME_DATA (kind 0) with a wait (+ 6), the copies in
    // the data itself.
    DC_FUNCTION(0x167e60, "CommandTEX_ANIME_DATA2__FPPv", void, CommandTEX_ANIME_DATA2, (Pointer<Pointer<int>> args))
    {
        Frame<0x90> frame;
        Pointer<CTexAnimeData> texAnimeData(frame + 0x30);
        World &w = world();
        CTexAnimeData_construct(texAnimeData);
        texAnimeData->kind = 0;
        texAnimeData->group = w.texAnimeGroup;
        int name = args->address;
        texAnimeData->srcX = *args[1].as<uint16_t>();
        texAnimeData->srcY = *args[2].as<uint16_t>();
        texAnimeData->srcW = *args[3].as<uint16_t>();
        texAnimeData->srcH = *args[4].as<uint16_t>();
        int name2 = args[5].address;
        texAnimeData->dstX = *args[6].as<uint16_t>();
        texAnimeData->dstY = *args[7].as<uint16_t>();
        texAnimeData->duration = *args[8].as<uint16_t>();
        int n = *args[9];
        texAnimeData->enableSlot = *args[10].as<uint16_t>();
        if (n)
            texAnimeData->duration = -1;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, name2, -1);
        if (texture && texture2)
        {
            CTextureTexAnime_Copy(AddressOf(texAnimeData, srcGroup), texture);
            CTextureTexAnime_Copy(AddressOf(texAnimeData, dstGroup), texture2);
            CTextureAnime_EnterTexAnime(w.texAnime, texAnimeData);
        }
    }

    // TEX_SCROLL_DATA from to k0 k1 k2 k3 ... u v wait loop: a scroll (kind 1) by (u, v) a frame (+ 0x44, + 0x48).
    DC_FUNCTION(0x167fa0, "CommandTEX_SCROLL_DATA__FPPv", void, CommandTEX_SCROLL_DATA, (Pointer<Pointer<int>> args))
    {
        Frame<0x90> frame;
        Pointer<CTexAnimeData> texAnimeData(frame + 0x30);
        World &w = world();
        CTexAnimeData_construct(texAnimeData);
        texAnimeData->group = w.texAnimeGroup;
        texAnimeData->kind = 1;
        texAnimeData->group = w.texAnimeGroup;
        int name = args->address;
        texAnimeData->srcX = *args[1].as<uint16_t>();
        texAnimeData->srcY = *args[2].as<uint16_t>();
        texAnimeData->srcW = *args[3].as<uint16_t>();
        texAnimeData->srcH = *args[4].as<uint16_t>();
        int name2 = args[5].address;
        texAnimeData->dstX = *args[6].as<uint16_t>();
        texAnimeData->dstY = *args[7].as<uint16_t>();
        texAnimeData->scrollU.bits = *args[8];
        texAnimeData->scrollV.bits = *args[9];
        texAnimeData->duration = *args[10].as<uint16_t>();
        if (*args[11])
            texAnimeData->duration = -1;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, name2, -1);
        if (texture && texture2)
        {
            CTextureTexAnime_Copy(AddressOf(texAnimeData, srcGroup), texture);
            CTextureTexAnime_Copy(AddressOf(texAnimeData, dstGroup), texture2);
            CTextureAnime_EnterTexAnime(w.texAnime, texAnimeData);
        }
    }

    // void CTexAnimeData::Initialize(): a texture animation's data reset.
    DC_FUNCTION(0x1670d0, "Initialize__13CTexAnimeDataFv", void, CTexAnimeData_Initialize, (Pointer<CTexAnimeData> self))
    {
        self->kind = -1;
        self->group = 0;
        self->duration = 0;
        memset(AddressOf(self, srcGroup), 0, 24);
        self->srcGroup = -1;
        memset(AddressOf(self, dstGroup), 0, 24);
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
    DC_FUNCTION(0x167820, "Initialize__13CTextureAnimeFP13CTexAnimeDatai", void, CTextureAnime_Initialize, (Pointer<CTextureAnime> self, Pointer<CTexAnimeData> animeData, int animeDataCount))
    {
        self->animeData = animeData;
        self->animeDataCount = animeDataCount;
        for (int frame2 = 0; turn(frame2 < 24); frame2++)
        {
            self->first[frame2] = nullptr;
            self->current[frame2] = nullptr;
            self->last[frame2] = nullptr;
            self->frames[frame2] = 0;
            self->enabled[frame2] = 0;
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
    DC_FUNCTION(0x167b80, "Disable__13CTextureAnimeFi", void, CTextureAnime_Disable, (Pointer<CTextureAnime> self, int frame2))
    {
        if (frame2 < 0)
            return;
        if (frame2 >= 24)
            return;
        self->enabled[frame2] = 0;
        self->current[frame2] = self->first[frame2].as<CTexAnimeData>();
        self->frames[frame2] = 0;
    }

    // void CTextureAnime::DisableAll(): every slot stopped. (The port's probe hook (DC_PROBE_COPIES) wraps it and runs
    // it as its original.)
    DC_FUNCTION(0x167ae0, "DisableAll__13CTextureAnimeFv", void, CTextureAnime_DisableAll, (Pointer<CTextureAnime> self))
    {
        for (int i = 0; turn(i < 24); i++)
            CTextureAnime_Disable(self, i);
    }

    // CTexAnimeData *CTextureAnime::NewTexAnimeData(): a free texture animation data entry, taken.
    DC_FUNCTION(0x1678a0, "NewTexAnimeData__13CTextureAnimeFv", Pointer<uint16_t>, CTextureAnime_NewTexAnimeData, (Pointer<CTextureAnime> self))
    {
        Pointer<CTexAnimeData> animeData = self->animeData;
        if (!animeData)
            return nullptr;
        int animeDataCount = 0;
        while (turn(animeDataCount < self->animeDataCount))
        {
            if (animeData->kind == -1)
                return animeData.as<uint16_t>();
            animeDataCount++;
            animeData++;
        }
        return nullptr;
    }

    // int CTextureAnime::NewTexAnimeGroupData(int): a group's data, taken.
    DC_FUNCTION(0x167900, "NewTexAnimeGroupData__13CTextureAnimeFi", Pointer<uint16_t>, CTextureAnime_NewTexAnimeGroupData, (Pointer<CTextureAnime> self, int group))
    {
        if (group < 0 || group >= 24)
            return nullptr;
        Pointer<uint16_t> newTexAnimeData = CTextureAnime_NewTexAnimeData(self);
        if (!newTexAnimeData)
            return nullptr;
        CTexAnimeData_Initialize(newTexAnimeData);
        Pointer<CTexAnimeData> last = self->last[group];
        if (last)
            last->next = newTexAnimeData;
        self->last[group] = newTexAnimeData.as<CTexAnimeData>();
        *(newTexAnimeData + 42).as<uint32_t>() = 0;
        if (!self->current[group])
            self->current[group] = newTexAnimeData.as<CTexAnimeData>();
        if (!self->first[group])
            self->first[group] = newTexAnimeData;
        return newTexAnimeData;
    }

    // int CTextureAnime::EnterTexAnime(CTexAnimeData *): an animation entered in its group and slot.
    DC_FUNCTION(0x1679e0, "EnterTexAnime__13CTextureAnimeFP13CTexAnimeData", int, CTextureAnime_EnterTexAnime, (Pointer<CTextureAnime> self, Pointer<CTexAnimeData> texAnimeData))
    {
        Pointer<CTexAnimeData> newTexAnimeGroupData = CTextureAnime_NewTexAnimeGroupData(self, texAnimeData->group).as<CTexAnimeData>();
        if (!newTexAnimeGroupData)
            return 0;
        newTexAnimeGroupData->kind = uint16_t(texAnimeData->kind);
        newTexAnimeGroupData->group = uint16_t(texAnimeData->group);
        newTexAnimeGroupData->duration = uint16_t(texAnimeData->duration);
        newTexAnimeGroupData->enableSlot = uint16_t(texAnimeData->enableSlot);
        uint64_t srcTex0 = texAnimeData->srcTex0;
        uint64_t srcMipTbp1 = texAnimeData->srcMipTbp1;
        *AddressOf(newTexAnimeGroupData, srcGroup).as<uint64_t>() = *AddressOf(texAnimeData, srcGroup).as<uint64_t>();
        newTexAnimeGroupData->srcTex0 = srcTex0;
        newTexAnimeGroupData->srcMipTbp1 = srcMipTbp1;
        uint64_t dstTex0 = texAnimeData->dstTex0;
        uint64_t dstMipTbp1 = texAnimeData->dstMipTbp1;
        *AddressOf(newTexAnimeGroupData, dstGroup).as<uint64_t>() = *AddressOf(texAnimeData, dstGroup).as<uint64_t>();
        newTexAnimeGroupData->dstTex0 = dstTex0;
        newTexAnimeGroupData->dstMipTbp1 = dstMipTbp1;
        newTexAnimeGroupData->srcX = uint16_t(texAnimeData->srcX);
        newTexAnimeGroupData->srcY = newTexAnimeGroupData->srcHeight - texAnimeData->srcY - texAnimeData->srcH;
        newTexAnimeGroupData->srcW = uint16_t(texAnimeData->srcW);
        newTexAnimeGroupData->srcH = uint16_t(texAnimeData->srcH);
        newTexAnimeGroupData->dstX = uint16_t(texAnimeData->dstX);
        newTexAnimeGroupData->dstY = newTexAnimeGroupData->dstHeight - texAnimeData->dstY - texAnimeData->srcH;
        newTexAnimeGroupData->scrollU = texAnimeData->scrollU;
        newTexAnimeGroupData->scrollV = texAnimeData->scrollV;
        return 1;
    }

    // void CTextureAnime::TexAnime(int): the texture animations stepped: each slot's frame moved into its texture's
    // place in GS memory (MGMoveImage; the port moves it natively) and its packet built (sceVif1Pk*: the VIF/GS packet
    // the original writes in RAM).
    DC_FUNCTION(0x167170, "TexAnime__13CTextureAnimeFi", void, CTextureAnime_TexAnime, (Pointer<CTextureAnime> self, int dstGroup))
    {
        Frame<0x100> frame;
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0xf0);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0xf8);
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
        for (int frame2 = 0; turn(frame2 < 24); frame2++)
        {
            if (self->enabled[frame2])
            {
                Pointer<CTexAnimeData> current = self->current[frame2];
                if (current && current->srcGroup == dstGroup && current->dstGroup == dstGroup)
                {
                    do
                    {
                        if (!current->kind)
                        {
                            int srcH = current->srcH;
                            int srcW = current->srcW;
                            int srcY = current->srcY;
                            MGMoveImage(AddressOf(current, srcTex0), Rect(current->srcX, srcY, srcW, srcH), AddressOf(current, dstTex0), current->dstX, current->dstY, 0);
                            if (current->srcW == current->srcWidth && current->srcH == current->srcHeight && current->srcKind == 1)
                            {
                                *gsTex0Reg.as<uint16_t>() = (*gsTex0Reg.as<uint16_t>() & -16384) | (int((current->srcTex0 << 13) >> 50) & 16383);
                                gsTex0Reg->value = (gsTex0Reg->value & 0xfffffffffff03fffull) | 16384;
                                *Pointer<uint16_t>(frame + 0xf2) = (*Pointer<uint16_t>(frame + 0xf2) & -1009) | ((int((uint64_t(*Pointer<uint8_t>(current.address + 22)) << 57) >> 60) & 63) << 4);
                                *gsTex0Reg2.as<uint16_t>() = (*gsTex0Reg2.as<uint16_t>() & -16384) | (int((current->dstTex0 << 13) >> 50) & 16383);
                                gsTex0Reg2->value = (gsTex0Reg2->value & 0xfffffffffff03fffull) | 16384;
                                *Pointer<uint16_t>(frame + 0xfa) = (*Pointer<uint16_t>(frame + 0xfa) & -1009) | ((int((uint64_t(*Pointer<uint8_t>(current.address + 46)) << 57) >> 60) & 63) << 4);
                                MGMoveImage(gsTex0Reg, Rect(0, 0, 16, 16), gsTex0Reg2, 0, 0, 0);
                            }
                        }
                        if (current->kind == 1)
                        {
                            int w = fptosi(current->scrollOffU);
                            int h = fptosi(current->scrollOffV);
                            int x = current->srcX + w;
                            int y = current->srcY + h;
                            int w2 = current->srcW - w;
                            int h2 = current->srcH - h;
                            int dstX = current->dstX;
                            int dstY = current->dstY;
                            if (w2 > 0 && h2 > 0)
                            {
                                MGMoveImage(AddressOf(current, srcTex0), Rect(x, y, w2, h2), AddressOf(current, dstTex0), dstX, dstY, 0);
                            }
                            int x2 = current->srcX + w;
                            int srcY = current->srcY;
                            int w3 = current->srcW - w;
                            int dstX2 = current->dstX;
                            int dstY2 = current->dstY + current->srcH - h;
                            if (w3 > 0 && h > 0)
                            {
                                MGMoveImage(AddressOf(current, srcTex0), Rect(x2, srcY, w3, h), AddressOf(current, dstTex0), dstX2, dstY2, 0);
                            }
                            int srcX = current->srcX;
                            int y2 = current->srcY + h;
                            int h3 = current->srcH - h;
                            int dstX3 = current->dstX + current->srcW - w;
                            int dstY3 = current->dstY;
                            if (w > 0 && h3 > 0)
                            {
                                MGMoveImage(AddressOf(current, srcTex0), Rect(srcX, y2, w, h3), AddressOf(current, dstTex0), dstX3, dstY3, 0);
                            }
                            int srcX2 = current->srcX;
                            int srcY2 = current->srcY;
                            int dstX4 = srcX2 + current->srcW - w;
                            int dstY4 = current->dstY + current->srcH - h;
                            if (w > 0 && h > 0)
                            {
                                MGMoveImage(AddressOf(current, srcTex0), Rect(srcX2, srcY2, w, h), AddressOf(current, dstTex0), dstX4, dstY4, 0);
                            }
                        }
                        if (current->kind == 1 && !world().texAnimeStopped)
                        {
                            Float scrollU = current->scrollU;
                            if (0.0f != scrollU)
                            {
                                Float scrollOffU = current->scrollOffU + scrollU;
                                current->scrollOffU = scrollOffU;
                                Float srcW = Float(current->srcW);
                                if (scrollOffU >= srcW)
                                    current->scrollOffU = scrollOffU - srcW;
                                Float scrollOffU2 = current->scrollOffU;
                                if (scrollOffU2 < 0.0f)
                                    current->scrollOffU = Float(current->srcW) + scrollOffU2;
                            }
                            Float scrollV = current->scrollV;
                            if (0.0f != scrollV)
                            {
                                Float scrollOffV = current->scrollOffV + scrollV;
                                current->scrollOffV = scrollOffV;
                                Float srcH = Float(current->srcH);
                                if (scrollOffV >= srcH)
                                    current->scrollOffV = scrollOffV - srcH;
                                Float scrollOffV2 = current->scrollOffV;
                                if (scrollOffV2 < 0.0f)
                                    current->scrollOffV = Float(current->srcH) + scrollOffV2;
                            }
                        }
                        if (current->duration)
                            break;
                        int next = current->next.address;
                        if (!next)
                            break;
                        current = Pointer<CTexAnimeData>(next);
                    } while (turn(true));
                    if (!world().texAnimeStopped)
                        self->frames[frame2]++;
                    int duration = current->duration;
                    if (duration < 0)
                        self->frames[frame2] = 0;
                    else if (duration < self->frames[frame2])
                    {
                        self->frames[frame2] = 0;
                        self->current[frame2] = self->current[frame2]->next.as<CTexAnimeData>();
                        if (!self->current[frame2])
                            self->current[frame2] = self->first[frame2].as<CTexAnimeData>();
                    }
                }
            }
        }
    }

    // CTexAnimeData::CTexAnimeData(): it calls CTexAnimeData::Initialize.
    DC_FUNCTION(0x1670a0, "__ct__13CTexAnimeDataFv", Pointer<CTexAnimeData>, CTexAnimeData_construct, (Pointer<CTexAnimeData> self))
    {
        CTexAnimeData_Initialize(self);
        return self;
    }

    // CTextureAnime::CTextureAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_FUNCTION(0x167870, "__ct__13CTextureAnimeFP13CTexAnimeDatai", void, CTextureAnime_construct2, (Pointer<CTextureAnime> self, Pointer<CTexAnimeData> texAnimeData, int a2))
    {
        CTextureAnime_Initialize(self, texAnimeData, a2);
    }
}
