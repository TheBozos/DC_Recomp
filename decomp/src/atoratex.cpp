// The Atla parts' textures (the town editor's): AtoraTextureEnter loads the town's part image block and names its
// textures, AtoraTexInfoGet names them again, RetCTexAtora gives a chip's texture and place in it and
// AtoraTipHoleTexInfoGet a hole's texture and colour. The hole (gray, gold) and part-tip (obtip, obperson) textures
// left guest RAM for the native world (world.h: atoraHoleGray..., atoraVilTag, atoraVilName, atoraCompleteTexture);
// the parts plate's (gp - 0x694C) stays, other routines read it.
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kTextures = 0x1c75870, kGetTexture = 0x1312d0, kTown = 0x1da80dc;

        // The textures by name ("complete", "sozai", "holegray", "holegold", "obtip", "obperson", "viltag", "vilname"):
        // the name, the block (world.h: atoraPartsBlock or atoraVillageBlock; -1 for any) and where it is kept.
        enum class Block { any, parts, village };
        struct Named
        {
            uint32_t name;
            Block block;
            int16_t gp;
        };
        // Keys only: 0x6948..0x6938's and 0x6934/0x6930's textures are native, which keep() maps (porthomes: keys).
        constexpr Named kNamed[8] = {{0x29ea08, Block::any, -0x6938},    {0x29ea18, Block::parts, -0x694c},
                                     {0x29ea20, Block::parts, -0x6948},  {0x29ea30, Block::parts, -0x6944},
                                     {0x29ea40, Block::parts, -0x6940},  {0x29ea48, Block::parts, -0x693c},
                                     {0x29ea58, Block::village, -0x6934}, {0x29ea60, Block::village, -0x6930}};

        void nameArgs(const Call &call, int i)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(kNamed[i].name);
            r[6].ud[0] = kNamed[i].block == Block::any       ? sx(0xffffffffu)
                         : kNamed[i].block == Block::parts ? sx(world().atoraPartsBlock)
                                                           : sx(world().atoraVillageBlock);
        }
        void keep(const Call &call, int i, uint32_t texture)
        {
            World &w = world();
            switch (kNamed[i].gp)
            {
            case -0x6948: w.atoraHoleGray = texture; break;
            case -0x6944: w.atoraHoleGold = texture; break;
            case -0x6940: w.atoraTipTexture = texture; break;
            case -0x693c: w.atoraPersonTexture = texture; break;
            case -0x6934: w.atoraVilTag = texture; break;
            case -0x6930: w.atoraVilName = texture; break;
            case -0x6938: w.atoraCompleteTexture = texture; break;
            case -0x694c: w.atoraPlateTexture = texture; break;
            default: gpWord(call, kNamed[i].gp) = texture; break;
            }
        }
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
        uint32_t n = rgb;
        bool c = gold;
        *Pointer<uint8_t>(n) = c ? 140 : 128;
        *Pointer<uint8_t>(n + 1) = 128;
        *Pointer<uint8_t>(n + 2) = c ? 80 : 128;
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
        int n = a0;
        int i = a1;
        int n2 = frame + 0xb0;
        Float y = asFloat(a3->y);
        Float width = asFloat(a3->width);
        Float height = asFloat(a3->height);
        *Pointer<uint32_t>(n2) = a3->x;
        *Pointer<uint32_t>(n2 + 4) = y.bits;
        *Pointer<uint32_t>(n2 + 8) = width.bits;
        *Pointer<uint32_t>(n2 + 12) = height.bits;
        if (!a4)
            return 0;
        int numberKeta = GetNumberKeta(a0);
        for (;;)
        {
            if (numberKeta <= 0)
                return i;
            loopTurned();
            Pointer<MenuClipY>(frame + 0xe4)->y = a2;
            int n3 = *Pointer<uint32_t>(frame + 0xb8);
            i -= n3 - a5;
            uint32_t n4 = *Pointer<uint32_t>(frame + 0xb0) + n3 * (n % 10);
            Pointer<MenuClipV>(frame + 0xe8)->v = *Pointer<uint32_t>(frame + 0xb4);
            Pointer<MenuClipHeight>(frame + 0xec)->height = *Pointer<uint32_t>(frame + 0xbc);
            MenuTextureClip(frame + 0xe4, frame + 0xe8, frame + 0xec, a6, a7);
            int height2 = Pointer<MenuClipHeight>(frame + 0xec)->height;
            int v = Pointer<MenuClipV>(frame + 0xe8)->v;
            Pointer<IntRect>(frame + 0xd0)->x = n4;
            Member(IntRect, y, frame + 0xd4) = v;
            Member(IntRect, w, frame + 0xd8) = n3;
            Member(IntRect, h, frame + 0xdc) = height2;
            int y2 = Pointer<MenuClipY>(frame + 0xe4)->y;
            Pointer<IntRect>(frame + 0xc0)->x = i;
            Member(IntRect, y, frame + 0xc4) = y2;
            Member(IntRect, w, frame + 0xc8) = n3;
            Member(IntRect, h, frame + 0xcc) = height2 - 1;
            DrawMenu2DSprite(a4, frame + 0xc0, frame + 0xd0, a8);
            n = n / 10;
            numberKeta--;
        }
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
        Member(ArgSpills, r5, frame + 0x6c) = a1;
        if (a0 < 340)
            return;
        if (a0 >= 601)
            return;
        int r5 = Member(ArgSpills, r5, frame + 0x6c);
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
        int retCTexAtora = RetCTexAtora(a2, frame + 0xa4, frame + 0xa8);
        if (!retCTexAtora)
            return;
        Pointer<MenuClipHeight>(frame + 0xac)->height = 36;
        MenuTextureClip(frame + 0x6c, frame + 0xa8, frame + 0xac, a3, a4);
        int height = Pointer<MenuClipHeight>(frame + 0xac)->height;
        int v = Pointer<MenuClipV>(frame + 0xa8)->v;
        Pointer<IntRect>(frame + 0x70)->x = *Pointer<uint32_t>(frame + 0xa4);
        Member(IntRect, y, frame + 0x74) = v;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x24)).bits;
        Member(IntRect, h, frame + 0x7c) = height;
        int n = Member(ArgSpills, r5, frame + 0x6c) + 1;
        Pointer<IntRect>(frame + 0x80)->x = a0 + 2;
        Member(IntRect, y, frame + 0x84) = n;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x24)).bits;
        Member(IntRect, h, frame + 0x8c) = height;
        DrawMenu2DSprite2(retCTexAtora, frame + 0x80, frame + 0x70, 0, 0, 0, (a5 * 80) >> 7);
        int height2 = Pointer<MenuClipHeight>(frame + 0xac)->height;
        int r52 = Member(ArgSpills, r5, frame + 0x6c);
        Pointer<IntRect>(frame + 0x90)->x = a0;
        Member(IntRect, y, frame + 0x94) = r52;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x24)).bits;
        Member(IntRect, h, frame + 0x9c) = height2;
        DrawMenu2DSprite(retCTexAtora, frame + 0x90, frame + 0x70, a5);
    }

    // AtoraTipGetTexPos(int, int &, int &): it calls GetEditAtraChipData.
    DC_FUNCTION(0x219000, "AtoraTipGetTexPos__FiRiRi", void, AtoraTipGetTexPos, (int a0, int a1, int a2))
    {
        int editAtraChipData = GetEditAtraChipData(int16_t(menuAtoraSel().village), a0);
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
        int retCTexAtora = RetCTexAtora(a2, frame + 0x78, frame + 0x7c);
        int n = *Pointer<uint32_t>(frame + 0x7c);
        Pointer<IntRect>(frame + 0x50)->x = *Pointer<uint32_t>(frame + 0x78);
        Member(IntRect, y, frame + 0x54) = n;
        int n2 = frame + 0x58;
        Member(IntRect, w, uint32_t(n2)) = Float(Float::raw(0x24)).bits;
        int n3 = frame + 0x5c;
        Member(IntRect, h, uint32_t(n3)) = Float(Float::raw(0x24)).bits;
        int n4 = 128;
        int n5 = 128;
        if (a3)
        {
            n4 = 68;
            n5 = 0;
        }
        Pointer<IntRect>(frame + 0x60)->x = a0;
        Member(IntRect, y, frame + 0x64) = a1;
        Member(IntRect, w, frame + 0x68) = Member(IntRect, w, uint32_t(n2));
        Member(IntRect, h, frame + 0x6c) = Member(IntRect, h, uint32_t(n3)) - 1;
        DrawMenu2DSprite2(retCTexAtora, frame + 0x60, frame + 0x50, 128, n4 & 255, n5 & 255, a4);
    }
}
