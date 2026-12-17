// The Atla parts' textures (the town editor's): AtoraTextureEnter loads the town's part image block and names its
// textures, AtoraTexInfoGet names them again, RetCTexAtora gives a chip's texture and place in it and
// AtoraTipHoleTexInfoGet a hole's texture and colour. The hole (gray, gold) and part-tip (obtip, obperson) textures
// left guest RAM for the native world (world.h: atoraHoleGray..., atoraVilTag, atoraVilName, atoraCompleteTexture);
// the parts plate's (gp - 0x694C) stays, other routines read it.
#include "dc/decomp/routine.h"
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kTextures = 0x1c75870, kGetTexture = 0x1312d0, kTown = 0x1d980dc;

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

    // CTexture *RetCTexAtora(int chip, int &u, int &v): the town's (0x1D980DC, a half) chip data's first word n
    // places it 36 x ((n + 7) % 7) across and 36 x (n / 7) down; chips below 40 are on obtip, the rest on obperson.
    DC_ROUTINE(0x2181e0, "RetCTexAtora__FiRiRi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218218: goto chip;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, kTown}));
        r[5] = r[19];
        if (call.callGuest(8, 0x158e80, 0x218218)) // GetEditAtraChipData
            return;
    chip:
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[5].uw[0] + 7);
        r[4].ud[0] = 7;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        word(call, r[18].uw[0]) = r[2].uw[0];
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[1].ud[0] = static_cast<int64_t>(r[19].ud[0]) < 40 ? 1 : 0;
        r[2].ud[0] = r[1].ud[0];
        r[16].ud[0] = sx(r[1].ud[0] != 0 ? w.atoraTipTexture : w.atoraPersonTexture);
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x2181e0, 0x218218);

    // CTexture *AtoraTipHoleTexInfoGet(int gold, u8 *rgb): a gold hole (140, 128, 80) or a gray one (128, 128, 128).
    DC_ROUTINE(0x2191c0, "AtoraTipHoleTexInfoGet__FiPUc", leaf, v0)
    {
        World &w = world();
        const uint32_t rgb = call.arg(1);
        const bool gold = call.ctx->r[4].ud[0] != 0;
        *Ptr<uint8_t>{call.ram, rgb} = gold ? 0x8c : 0x80;
        *Ptr<uint8_t>{call.ram, rgb + 1} = 0x80;
        *Ptr<uint8_t>{call.ram, rgb + 2} = gold ? 0x50 : 0x80;
        call.ret(gold ? w.atoraHoleGold : w.atoraHoleGray);
    }

    // void AtoraTexInfoGet(): the eight textures named again.
    DC_ROUTINE(0x21a960, "AtoraTexInfoGet__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        static constexpr uint32_t kSites[8] = {0x21a984, 0x21a9a4, 0x21a9c4, 0x21a9e4,
                                               0x21aa04, 0x21aa24, 0x21aa44, 0x21aa64};
        int i = 0;
        switch (call.from)
        {
        case 0x21a984: i = 0; goto named;
        case 0x21a9a4: i = 1; goto named;
        case 0x21a9c4: i = 2; goto named;
        case 0x21a9e4: i = 3; goto named;
        case 0x21aa04: i = 4; goto named;
        case 0x21aa24: i = 5; goto named;
        case 0x21aa44: i = 6; goto named;
        case 0x21aa64: i = 7; goto named;
        default: break;
        }
        call.open(0x10, saves);
    name:
        nameArgs(call, i);
        if (call.callGuest(8, kGetTexture, kSites[i])) // CTextureManager::GetTexture
            return;
    named:
        keep(call, i, r[2].uw[0]);
        if (++i < 8)
            goto name;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x21a960, 0x21a984, 0x21a9a4, 0x21a9c4, 0x21a9e4, 0x21aa04, 0x21aa24, 0x21aa44, 0x21aa64);

    // int AtoraTextureEnter(): the town's part images (a<town + 1>.img in the first BG file's pack, by 0x293E70's
    // load record, into block atoraPartsBlock after it is freed) loaded and the first six textures named: 1.
    DC_ROUTINE(0x21be70, "AtoraTextureEnter__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        static constexpr uint32_t kSites[6] = {0x21bf58, 0x21bf78, 0x21bf98, 0x21bfb8, 0x21bfd8, 0x21bff8};
        int i = 0;
        switch (call.from)
        {
        case 0x21be8c: goto copy;
        case 0x21bec8: goto file;
        case 0x21bef8: goto named;
        case 0x21bf0c: goto packed;
        case 0x21bf24: goto freed;
        case 0x21bf3c: goto loaded;
        case 0x21bf58: i = 0; goto texture;
        case 0x21bf78: i = 1; goto texture;
        case 0x21bf98: i = 2; goto texture;
        case 0x21bfb8: i = 3; goto texture;
        case 0x21bfd8: i = 4; goto texture;
        case 0x21bff8: i = 5; goto texture;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x293e70);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 2;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (static_cast<int64_t>(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x21be8c))
                return;
            goto copy;
        }
        call.ctx->fu[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = call.ctx->fu[2];
        r[2].ud[0] = sx(world().atoraPartsBlock);
        word(call, call.sp() + 0x24) = r[2].uw[0];
        word(call, call.sp() + 0x30) = r[2].uw[0];
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x21bec8)) // GetReadBGFile
            return;
    file:
        r[16] = r[2];
        r[2].ud[0] = sx(0x293ea0);
        r[4].ud[0] = sx(call.sp() + 0x50);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, kTown}));
        r[6].ud[0] = sx(r[2].uw[0] + 1);
        r[5] = r[4];
        if (call.callGuest(8, 0x105058, 0x21bef8)) // sprintf, over its own format
            return;
    named:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x21bf0c)) // GetPackFile
            return;
    packed:
        word(call, call.sp() + 0x2c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(world().atoraPartsBlock);
        if (call.callGuest(8, 0x133700, 0x21bf24)) // CTextureManager::DeleteTextureBlock
            return;
    freed:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffffu);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1340c0, 0x21bf3c)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
    name:
        nameArgs(call, i);
        if (call.callGuest(8, kGetTexture, kSites[i]))
            return;
    texture:
        keep(call, i, r[2].uw[0]);
        if (++i < 6)
            goto name;
        r[2].ud[0] = 1;
        call.close(0x60, saves);
    }
    DC_RESUMES(0x21be70, 0x21be8c, 0x21bec8, 0x21bef8, 0x21bf0c, 0x21bf24, 0x21bf3c, 0x21bf58, 0x21bf78, 0x21bf98,
               0x21bfb8, 0x21bfd8, 0x21bff8);
}
