// The Atla parts' textures (the town editor's): AtoraTextureEnter loads the town's part image block and names its
// textures, AtoraTexInfoGet names them again, RetCTexAtora gives a chip's texture and place in it and
// AtoraTipHoleTexInfoGet a hole's texture and colour. The hole (gray, gold) and part-tip (obtip, obperson) textures
// left guest RAM for the native world (world.h: atoraHoleGray..., atoraVilTag, atoraVilName, atoraCompleteTexture);
// the parts plate's (gp - 0x694C) stays, other routines read it.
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
    {
        constexpr uint32_t kTextures = 0x1c75870, kGetTexture = 0x1312d0, kTown = 0x1da80dc;

    }

    // CTexture *RetCTexAtora(int chip, int &u, int &v): the town's (0x1DA80DC, a half) chip data's first word n
    // places it 36 x ((n + 7) % 7) across and 36 x (n / 7) down; chips below 40 are on obtip, the rest on obperson.
    DC_FUNCTION(0x2181e0, "RetCTexAtora__FiRiRi", int, RetCTexAtora, (int chip, int u, int v))
    {
        World &w = world();
        int editAtraChipData = GetEditAtraChipData(*Pointer<int16_t>(kTown), chip);
        int n = *Pointer<uint32_t>(editAtraChipData);
        int n2 = (n + 7) % 7;
        *Pointer<uint32_t>(u) = n2 * 36;
        int n3 = n / 7;
        *Pointer<uint32_t>(v) = n3 * 36;
        return chip < 40 ? w.atoraTipTexture : w.atoraPersonTexture;
    }

    // CTexture *AtoraTipHoleTexInfoGet(int gold, u8 *rgb): a gold hole (140, 128, 80) or a gray one (128, 128, 128).
    DC_FUNCTION(0x2191c0, "AtoraTipHoleTexInfoGet__FiPUc", int, AtoraTipHoleTexInfoGet, (int gold, int rgb))
    {
        World &w = world();
        bool c = gold;
        *Pointer<uint8_t>(rgb) = c ? 140 : 128;
        *Pointer<uint8_t>(rgb + 1) = 128;
        *Pointer<uint8_t>(rgb + 2) = c ? 80 : 128;
        return c ? w.atoraHoleGold : w.atoraHoleGray;
    }

    // void AtoraTexInfoGet(): the eight textures named again.
    DC_FUNCTION(0x21a960, "AtoraTexInfoGet__Fv", void, AtoraTexInfoGet, ())
    {
        World &w = world();
        const int textures = 0x1c75870, any = -1;
        w.atoraCompleteTexture = CTextureManager_GetTexture2(textures, 0x29ea08, any);
        w.atoraPlateTexture = CTextureManager_GetTexture2(textures, 0x29ea18, w.atoraPartsBlock);
        w.atoraHoleGray = CTextureManager_GetTexture2(textures, 0x29ea20, w.atoraPartsBlock);
        w.atoraHoleGold = CTextureManager_GetTexture2(textures, 0x29ea30, w.atoraPartsBlock);
        w.atoraTipTexture = CTextureManager_GetTexture2(textures, 0x29ea40, w.atoraPartsBlock);
        w.atoraPersonTexture = CTextureManager_GetTexture2(textures, 0x29ea48, w.atoraPartsBlock);
        w.atoraVilTag = CTextureManager_GetTexture2(textures, 0x29ea58, w.atoraVillageBlock);
        w.atoraVilName = CTextureManager_GetTexture2(textures, 0x29ea60, w.atoraVillageBlock);
    }

    // int AtoraTextureEnter(): the town's part images (a<town + 1>.img in the first BG file's pack, by 0x293E70's
    // load record, into block atoraPartsBlock after it is freed) loaded and the first six textures named: 1.
    DC_FUNCTION(0x21be70, "AtoraTextureEnter__Fv", int, AtoraTextureEnter, ())
    {
        World &w = world();
        const int textures = 0x1c75870;
        Frame<0x60> frame;
        // The load record (its two entries' block numbers and the first's data filled in), then the file's name.
        const Pointer<Quad> record(frame + 0x20), from(0x293e70);
        int i = 0;
        do
            record[i] = from[i];
        while (turn(++i < 2));
        *Pointer<uint32_t>(frame + 0x40) = *Pointer<uint32_t>(0x293e90);
        Member(TextureFileEntry, slot, frame + 0x24) = w.atoraPartsBlock;
        Member(TextureFileEntry, slot, frame + 0x30) = w.atoraPartsBlock;
        const Pointer<ReadBGRequest> file(GetReadBGFile(0));
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x293ea0);
        sprintf(int(frame + 0x50), int(frame + 0x50), *Pointer<int16_t>(kTown) + 1);
        Member(TextureFileEntry, name, frame + 0x2c) = GetPackFile2(file->data, frame + 0x50, 0);
        CTextureManager_DeleteTextureBlock(textures, w.atoraPartsBlock);
        CTextureManager_LoadTextureBlockEX(textures, -1, frame + 0x20);
        w.atoraCompleteTexture = CTextureManager_GetTexture2(textures, 0x29ea08, -1);
        w.atoraPlateTexture = CTextureManager_GetTexture2(textures, 0x29ea18, w.atoraPartsBlock);
        w.atoraHoleGray = CTextureManager_GetTexture2(textures, 0x29ea20, w.atoraPartsBlock);
        w.atoraHoleGold = CTextureManager_GetTexture2(textures, 0x29ea30, w.atoraPartsBlock);
        w.atoraTipTexture = CTextureManager_GetTexture2(textures, 0x29ea40, w.atoraPartsBlock);
        w.atoraPersonTexture = CTextureManager_GetTexture2(textures, 0x29ea48, w.atoraPartsBlock);
        return 1;
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, int, int, int): it calls GetNumberKeta, MenuTextureClip,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x217fd0, "DrawMenuNumber__Fiii4RECTP8CTextureiiii", int, DrawMenuNumber2, (int a0, int a1, int a2, Pointer<ScreenRect> a3, int a4, int a5, int a6, int a7, int a8))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<MenuClipY> menuClipY(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        int n = a0;
        int i = a1;
        Float y4 = asFloat(a3->y);
        Float width = asFloat(a3->width);
        Float height = asFloat(a3->height);
        *Pointer<uint32_t>(frame + 0xb0) = a3->x;
        *Pointer<uint32_t>(frame + 0xb0 + 4) = y4.bits;
        *Pointer<uint32_t>(frame + 0xb0 + 8) = width.bits;
        *Pointer<uint32_t>(frame + 0xb0 + 12) = height.bits;
        if (!a4)
            return 0;
        for (int numberKeta = GetNumberKeta(a0); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = a2;
            int n2 = *Pointer<uint32_t>(frame + 0xb8);
            i -= n2 - a5;
            uint32_t n3 = *Pointer<uint32_t>(frame + 0xb0) + n2 * (n % 10);
            menuClipV->v = *Pointer<uint32_t>(frame + 0xb4);
            menuClipHeight->height = *Pointer<uint32_t>(frame + 0xbc);
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a6, a7);
            int height2 = menuClipHeight->height;
            int v = menuClipV->v;
            intRect2->x = n3;
            intRect2->y = v;
            intRect2->w = n2;
            intRect2->h = height2;
            int y5 = menuClipY->y;
            intRect->x = i;
            intRect->y = y5;
            intRect->w = n2;
            intRect->h = height2 - 1;
            DrawMenu2DSprite(a4, intRect, intRect2, a8);
            n = n / 10;
        }
        return i;
    }

    // GetMsgLengthMenu(ClsMes *, int): it calls ClsMes::GetTextLineDataTop_system.
    DC_FUNCTION(0x218170, "GetMsgLengthMenu__FP6ClsMesi", int, GetMsgLengthMenu, (int a0, int a1))
    {
        int i = 0;
        int textLineDataTop_system = ClsMes_GetTextLineDataTop_system(a0, a1);
        if (!textLineDataTop_system)
            return 0;
        do
        {
            int n = int16_t(*Pointer<uint16_t>(textLineDataTop_system));
            textLineDataTop_system += 2;
            if (uint32_t(n + 256) < 2)
                return i;
            if (!textLineDataTop_system)
                return i;
            i++;
        } while (turn(true));
    }

    // DrawAtoraParts(int, int, int, int, int, int): it calls RetCTexAtora, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x2182c0, "DrawAtoraParts__Fiiiiii", void, DrawAtoraParts, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xb0> frame;
        Pointer<ArgSpills> argSpills(frame + 0x68);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        Pointer<IntRect> intRect3(frame + 0x90);
        Pointer<MenuClipV> menuClipV(frame + 0xa8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xac);
        argSpills->r5 = a1;
        if (a0 < 340)
            return;
        if (a0 >= 601)
            return;
        int r5 = argSpills->r5;
        if (r5 < 80)
            return;
        if (r5 >= 301)
            return;
        if (r5 < a3 - 35)
            return;
        if (r5 >= a4)
            return;
        if (a2 < 0)
            return;
        int retCTexAtora = RetCTexAtora(a2, frame + 0xa4, menuClipV);
        if (!retCTexAtora)
            return;
        menuClipHeight->height = 36;
        MenuTextureClip(frame + 0x6c, menuClipV, menuClipHeight, a3, a4);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        intRect->x = *Pointer<uint32_t>(frame + 0xa4);
        intRect->y = v;
        intRect->w = 36;
        intRect->h = height;
        int n = argSpills->r5 + 1;
        intRect2->x = a0 + 2;
        intRect2->y = n;
        intRect2->w = 36;
        intRect2->h = height;
        DrawMenu2DSprite2(retCTexAtora, intRect2, intRect, 0, 0, 0, (a5 * 80) >> 7);
        int height2 = menuClipHeight->height;
        int r52 = argSpills->r5;
        intRect3->x = a0;
        intRect3->y = r52;
        intRect3->w = 36;
        intRect3->h = height2;
        DrawMenu2DSprite(retCTexAtora, intRect3, intRect, a5);
    }

    // AtoraTipGetTexPos(int, int &, int &): it calls GetEditAtraChipData.
    DC_FUNCTION(0x219000, "AtoraTipGetTexPos__FiRiRi", void, AtoraTipGetTexPos, (int a0, int a1, int a2))
    {
        int editAtraChipData = GetEditAtraChipData(menuAtoraSel().village, a0);
        int n = *Pointer<uint32_t>(editAtraChipData);
        if (a0 >= 40)
        {
            *Pointer<uint32_t>(a1) = 144;
            *Pointer<uint32_t>(a2) = 180;
            return;
        }
        if (n < 0)
            return;
        if (n >= 40)
            return;
        int n2 = n % 7;
        *Pointer<uint32_t>(a1) = n2 * 36;
        int n3 = n / 7;
        *Pointer<uint32_t>(a2) = n3 * 36;
    }

    // AtoraTipObjectOrPerson(int, int, int, int, int): it calls RetCTexAtora, DrawMenu2DSprite.
    DC_FUNCTION(0x2190e0, "AtoraTipObjectOrPerson__Fiiiii", void, AtoraTipObjectOrPerson, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        int retCTexAtora = RetCTexAtora(a2, frame + 0x78, frame + 0x7c);
        int n = *Pointer<uint32_t>(frame + 0x7c);
        intRect->x = *Pointer<uint32_t>(frame + 0x78);
        intRect->y = n;
        intRect->w = 36;
        intRect->h = 36;
        int n2 = 128;
        int n3 = 128;
        if (a3)
        {
            n2 = 68;
            n3 = 0;
        }
        intRect2->x = a0;
        intRect2->y = a1;
        intRect2->w = intRect->w;
        intRect2->h = intRect->h - 1;
        DrawMenu2DSprite2(retCTexAtora, intRect2, intRect, 128, n2 & 255, n3 & 255, a4);
    }
}
