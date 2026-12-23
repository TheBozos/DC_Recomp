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
        constexpr uint32_t kTextures = 0x1c75870, kGetTexture = CTextureManager_GetTexture2.address, kTown = 0x1da80dc;

    }

    // CTexture *RetCTexAtora(int chip, int &u, int &v): the town's (0x1DA80DC, a half) chip data's first word n
    // places it 36 x ((n + 7) % 7) across and 36 x (n / 7) down; chips below 40 are on obtip, the rest on obperson.
    DC_FUNCTION(0x2181e0, "RetCTexAtora__FiRiRi", Pointer<CTexture>, RetCTexAtora, (int chip, Pointer<int> u, Pointer<int> v))
    {
        World &w = world();
        Pointer<int> editAtraChipData = GetEditAtraChipData(g_MenuAtoraSel->village, chip);
        int chip2 = *editAtraChipData;
        *u = ((chip2 + 7) % 7) * 36;
        *v = (chip2 / 7) * 36;
        return Pointer<CTexture>(chip < 40 ? w.atoraTipTexture : w.atoraPersonTexture);
    }

    // CTexture *AtoraTipHoleTexInfoGet(int gold, u8 *rgb): a gold hole (140, 128, 80) or a gray one (128, 128, 128).
    DC_FUNCTION(0x2191c0, "AtoraTipHoleTexInfoGet__FiPUc", Pointer<CTexture>, AtoraTipHoleTexInfoGet, (int gold, Pointer<char> rgb))
    {
        World &w = world();
        bool c = gold;
        *rgb = c ? 140 : 128;
        rgb[1] = -128;
        rgb[2] = c ? 80 : 128;
        return Pointer<CTexture>(c ? w.atoraHoleGold : w.atoraHoleGray);
    }

    // void AtoraTexInfoGet(): the eight textures named again.
    DC_FUNCTION(0x21a960, "AtoraTexInfoGet__Fv", void, AtoraTexInfoGet, ())
    {
        World &w = world();
        const int textures = 0x1c75870, any = -1;
        w.atoraCompleteTexture = CTextureManager_GetTexture2(textures, 0x29ea08, any).address;
        w.atoraPlateTexture = CTextureManager_GetTexture2(textures, 0x29ea18, w.atoraPartsBlock).address;
        w.atoraHoleGray = CTextureManager_GetTexture2(textures, 0x29ea20, w.atoraPartsBlock).address;
        w.atoraHoleGold = CTextureManager_GetTexture2(textures, 0x29ea30, w.atoraPartsBlock).address;
        w.atoraTipTexture = CTextureManager_GetTexture2(textures, 0x29ea40, w.atoraPartsBlock).address;
        w.atoraPersonTexture = CTextureManager_GetTexture2(textures, 0x29ea48, w.atoraPartsBlock).address;
        w.atoraVilTag = CTextureManager_GetTexture2(textures, 0x29ea58, w.atoraVillageBlock).address;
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
        copyBytes(frame + 0x50, "a%d.img", 16);
        sprintf(int(frame + 0x50), int(frame + 0x50), *Pointer<int16_t>(kTown) + 1);
        Member(TextureFileEntry, name, frame + 0x2c) = GetPackFile2(file->data, frame + 0x50, 0);
        CTextureManager_DeleteTextureBlock(textures, w.atoraPartsBlock);
        CTextureManager_LoadTextureBlockEX(textures, -1, frame + 0x20);
        w.atoraCompleteTexture = CTextureManager_GetTexture2(textures, 0x29ea08, -1).address;
        w.atoraPlateTexture = CTextureManager_GetTexture2(textures, 0x29ea18, w.atoraPartsBlock).address;
        w.atoraHoleGray = CTextureManager_GetTexture2(textures, 0x29ea20, w.atoraPartsBlock).address;
        w.atoraHoleGold = CTextureManager_GetTexture2(textures, 0x29ea30, w.atoraPartsBlock).address;
        w.atoraTipTexture = CTextureManager_GetTexture2(textures, 0x29ea40, w.atoraPartsBlock).address;
        w.atoraPersonTexture = CTextureManager_GetTexture2(textures, 0x29ea48, w.atoraPartsBlock).address;
        return 1;
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, int, int, int): it calls GetNumberKeta, MenuTextureClip,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x217fd0, "DrawMenuNumber__Fiii4RECTP8CTextureiiii", int, DrawMenuNumber2, (int btGetFloorLevel, int dungeon, int y, Pointer<ScreenRect> screenRect, Pointer<CTexture> texture, int right, int top, int bottom, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<IntRect> source(frame + 0xd0);
        Pointer<MenuClipY> menuClipY(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        int rest = btGetFloorLevel;
        int x = dungeon;
        uint32_t y2 = screenRect->y;
        uint32_t width = screenRect->width;
        uint32_t height = screenRect->height;
        values[0] = screenRect->x;
        values[1] = y2;
        values[2] = width;
        values[3] = height;
        if (!texture)
            return 0;
        for (int numberKeta = GetNumberKeta(btGetFloorLevel); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = y;
            int w = values[2];
            x -= w - right;
            uint32_t x2 = values[0] + w * (rest % 10);
            menuClipV->v = values[1];
            menuClipHeight->height = values[3];
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
            int height2 = menuClipHeight->height;
            *source = {x2, menuClipV->v, w, height2};
            DrawMenu2DSprite(texture, Rect(x, menuClipY->y, w, height2 - 1), source, alpha);
            rest /= 10;
        }
        return x;
    }

    // GetMsgLengthMenu(ClsMes *, int): it calls ClsMes::GetTextLineDataTop_system.
    DC_FUNCTION(0x218170, "GetMsgLengthMenu__FP6ClsMesi", int, GetMsgLengthMenu, (Pointer<ClsMes> clsMes, int atraMsgNo))
    {
        int count = 0;
        Pointer<uint16_t> textLineDataTop_system = ClsMes_GetTextLineDataTop_system(clsMes, atraMsgNo);
        if (!textLineDataTop_system)
            return 0;
        for (;; loopTurned())
        {
            int code = int16_t(*textLineDataTop_system);
            textLineDataTop_system++;
            if (uint32_t(code + 256) < 2)
                return count;
            if (!textLineDataTop_system)
                return count;
            count++;
        }
    }

    // DrawAtoraParts(int, int, int, int, int, int): it calls RetCTexAtora, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x2182c0, "DrawAtoraParts__Fiiiiii", void, DrawAtoraParts, (int x, int r5, int chip, int top, int bottom, int scale))
    {
        Frame<0xb0> frame;
        Pointer<ArgSpills> argSpills(frame + 0x68);
        Pointer<IntRect> source(frame + 0x70);
        Pointer<int> u(frame + 0xa4);
        Pointer<MenuClipV> menuClipV(frame + 0xa8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xac);
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        if (x < 340)
            return;
        if (x >= 601)
            return;
        int r = argSpills->r5.address;
        if (r < 80)
            return;
        if (r >= 301)
            return;
        if (r < top - 35)
            return;
        if (r >= bottom)
            return;
        if (chip < 0)
            return;
        Pointer<CTexture> atoraTexture = RetCTexAtora(chip, u, menuClipV);
        if (!atoraTexture)
            return;
        menuClipHeight->height = 36;
        MenuTextureClip(AddressOf(argSpills, r5), menuClipV, menuClipHeight, top, bottom);
        int height = menuClipHeight->height;
        *source = {*u, menuClipV->v, 36, height};
        int y = AddressOf(argSpills->r5, name[1]).address;
        DrawMenu2DSprite2(atoraTexture, Rect(x + 2, y, 36, height), source, 0, 0, 0, (scale * 80) >> 7);
        DrawMenu2DSprite(atoraTexture, Rect(x, argSpills->r5.address, 36, menuClipHeight->height), source, scale);
    }

    // AtoraTipGetTexPos(int, int &, int &): it calls GetEditAtraChipData.
    DC_FUNCTION(0x219000, "AtoraTipGetTexPos__FiRiRi", void, AtoraTipGetTexPos, (int chip, Pointer<int> out, Pointer<int> out2))
    {
        Pointer<int> editAtraChipData = GetEditAtraChipData(menuAtoraSel().village, chip);
        int chip2 = *editAtraChipData;
        if (chip >= 40)
        {
            *out = 144;
            *out2 = 180;
            return;
        }
        if (chip2 < 0)
            return;
        if (chip2 >= 40)
            return;
        *out = (chip2 % 7) * 36;
        *out2 = (chip2 / 7) * 36;
    }

    // AtoraTipObjectOrPerson(int, int, int, int, int): it calls RetCTexAtora, DrawMenu2DSprite.
    DC_FUNCTION(0x2190e0, "AtoraTipObjectOrPerson__Fiiiii", void, AtoraTipObjectOrPerson, (int x, int y, int chip, int atoraAllTipGet, int alpha))
    {
        Frame<0x80> frame;
        Pointer<IntRect> source(frame + 0x50);
        Pointer<int> u(frame + 0x78);
        Pointer<int> v(frame + 0x7c);
        Pointer<CTexture> atoraTexture = RetCTexAtora(chip, u, v);
        *source = {*u, *v, 36, 36};
        int cellValue = 128;
        int blue = 128;
        if (atoraAllTipGet)
        {
            cellValue = 68;
            blue = 0;
        }
        DrawMenu2DSprite2(atoraTexture, Rect(x, y, source->w, source->h - 1), source, 128, cellValue & 255, blue & 255, alpha);
    }
}
