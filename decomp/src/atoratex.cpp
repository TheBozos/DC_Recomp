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
    DC_FUNCTION(0x2181e0, "RetCTexAtora__FiRiRi", Pointer<CTexture>, RetCTexAtora, (int chip, Pointer<int> u, Pointer<int> v))
    {
        World &w = world();
        Pointer<int> editAtraChipData = GetEditAtraChipData(g_MenuAtoraSel->village, chip);
        int n = *editAtraChipData;
        int n2 = (n + 7) % 7;
        *u = n2 * 36;
        int n3 = n / 7;
        *v = n3 * 36;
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
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x293ea0);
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
    DC_FUNCTION(0x217fd0, "DrawMenuNumber__Fiii4RECTP8CTextureiiii", int, DrawMenuNumber2, (int btGetFloorLevel, int dungeon, int y, Pointer<ScreenRect> screenRect, Pointer<CTexture> texture, int a5, int top, int bottom, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<MenuClipY> menuClipY(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        int n = btGetFloorLevel;
        int x = dungeon;
        Float y2 = asFloat(screenRect->y);
        Float width = asFloat(screenRect->width);
        Float height = asFloat(screenRect->height);
        values[0] = screenRect->x;
        values[1] = y2.bits;
        values[2] = width.bits;
        values[3] = height.bits;
        if (!texture)
            return 0;
        for (int numberKeta = GetNumberKeta(btGetFloorLevel); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = y;
            int w = values[2];
            x -= w - a5;
            uint32_t x2 = values[0] + w * (n % 10);
            menuClipV->v = values[1];
            menuClipHeight->height = values[3];
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
            int height2 = menuClipHeight->height;
            int v = menuClipV->v;
            *intRect = {x2, v, w, height2};
            int y3 = menuClipY->y;
            DrawMenu2DSprite(texture, Rect(x, y3, w, height2 - 1), intRect, alpha);
            n = n / 10;
        }
        return x;
    }

    // GetMsgLengthMenu(ClsMes *, int): it calls ClsMes::GetTextLineDataTop_system.
    DC_FUNCTION(0x218170, "GetMsgLengthMenu__FP6ClsMesi", int, GetMsgLengthMenu, (Pointer<ClsMes> clsMes, int atraMsgNo))
    {
        int i = 0;
        Pointer<uint16_t> textLineDataTop_system = ClsMes_GetTextLineDataTop_system(clsMes, atraMsgNo);
        if (!textLineDataTop_system)
            return 0;
        do
        {
            int n = int16_t(*textLineDataTop_system);
            textLineDataTop_system++;
            if (uint32_t(n + 256) < 2)
                return i;
            if (!textLineDataTop_system)
                return i;
            i++;
        } while (turn(true));
    }

    // DrawAtoraParts(int, int, int, int, int, int): it calls RetCTexAtora, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x2182c0, "DrawAtoraParts__Fiiiiii", void, DrawAtoraParts, (int x, int r5, int chip, int top, int bottom, int scale))
    {
        Frame<0xb0> frame;
        Pointer<ArgSpills> argSpills(frame + 0x68);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<int> u(frame + 0xa4);
        Pointer<MenuClipV> menuClipV(frame + 0xa8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xac);
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        if (x < 340)
            return;
        if (x >= 601)
            return;
        int r52 = argSpills->r5.address;
        if (r52 < 80)
            return;
        if (r52 >= 301)
            return;
        if (r52 < top - 35)
            return;
        if (r52 >= bottom)
            return;
        if (chip < 0)
            return;
        Pointer<CTexture> retCTexAtora = RetCTexAtora(chip, u, menuClipV);
        if (!retCTexAtora)
            return;
        menuClipHeight->height = 36;
        MenuTextureClip(AddressOf(argSpills, r5), menuClipV, menuClipHeight, top, bottom);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect = {*u, v, 36, height};
        int y = AddressOf(argSpills->r5, name[1]).address;
        DrawMenu2DSprite2(retCTexAtora, Rect(x + 2, y, 36, height), intRect, 0, 0, 0, (scale * 80) >> 7);
        int height2 = menuClipHeight->height;
        Pointer<VillagerInfo> r53 = argSpills->r5;
        DrawMenu2DSprite(retCTexAtora, Rect(x, r53.address, 36, height2), intRect, scale);
    }

    // AtoraTipGetTexPos(int, int &, int &): it calls GetEditAtraChipData.
    DC_FUNCTION(0x219000, "AtoraTipGetTexPos__FiRiRi", void, AtoraTipGetTexPos, (int chip, Pointer<int> out, Pointer<int> out2))
    {
        Pointer<int> editAtraChipData = GetEditAtraChipData(menuAtoraSel().village, chip);
        int n = *editAtraChipData;
        if (chip >= 40)
        {
            *out = 144;
            *out2 = 180;
            return;
        }
        if (n < 0)
            return;
        if (n >= 40)
            return;
        int n2 = n % 7;
        *out = n2 * 36;
        int n3 = n / 7;
        *out2 = n3 * 36;
    }

    // AtoraTipObjectOrPerson(int, int, int, int, int): it calls RetCTexAtora, DrawMenu2DSprite.
    DC_FUNCTION(0x2190e0, "AtoraTipObjectOrPerson__Fiiiii", void, AtoraTipObjectOrPerson, (int x, int y, int chip, int atoraAllTipGet, int alpha))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<int> u(frame + 0x78);
        Pointer<int> value(frame + 0x7c);
        Pointer<CTexture> retCTexAtora = RetCTexAtora(chip, u, value);
        int y2 = *value;
        *intRect = {*u, y2, 36, 36};
        int n = 128;
        int n2 = 128;
        if (atoraAllTipGet)
        {
            n = 68;
            n2 = 0;
        }
        DrawMenu2DSprite2(retCTexAtora, Rect(x, y, intRect->w, intRect->h - 1), intRect, 128, n & 255, n2 & 255, alpha);
    }
}
