// The Atla parts' textures (the town editor's): AtoraTextureEnter loads the town's part image block and names its
// textures, AtoraTexInfoGet names them again, RetCTexAtora gives a chip's texture and place in it and
// AtoraTipHoleTexInfoGet a hole's texture and colour. The hole (gray, gold) and part-tip (obtip, obperson) textures
// left guest RAM for the native world (world.h: atoraHoleGray..., atoraVilTag, atoraVilName, atoraCompleteTexture);
// the parts plate's (gp - 0x694C) stays, other routines read it.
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
        r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 2);
        word(call, r[18].uw[0]) = r[2].uw[0];
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        word(call, r[17].uw[0]) = ((r[3].uw[0] << 3) + r[3].uw[0]) << 2;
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
        for (;;)
        {
        copy:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (!(static_cast<int64_t>(r[3].ud[0]) > 0))
                break;
            if (call.checkpoint(32, 0x21be8c))
                return;
        }
        call.ctx->fu[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = call.ctx->fu[2];
        r[2].ud[0] = sx(world().atoraPartsBlock);
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x24) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x30) = r[2].uw[0];
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x21bec8)) // GetReadBGFile
            return;
    file:
        r[16] = r[2];
        r[2].ud[0] = sx(0x293ea0);
        r[4].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, kTown}));
        r[6].ud[0] = sx(r[2].uw[0] + 1);
        r[5] = r[4];
        if (call.callGuest(8, 0x105058, 0x21bef8)) // sprintf, over its own format
            return;
    named:
        r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x21bf0c)) // GetPackFile
            return;
    packed:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x2c) = r[2].uw[0];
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

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, int, int, int): it calls GetNumberKeta, MenuTextureClip,
    // DrawMenu2DSprite.
    DC_ROUTINE(0x217fd0, "DrawMenuNumber__Fiii4RECTP8CTextureiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218058: goto L218058;
        case 0x2180c4: goto L2180c4;
        case 0x218110: goto L218110;
        case 0x218064: goto L218064;
        default: break;
        }
        call.open(0xf0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[8];
        r[18] = r[9];
        r[23] = r[10];
        r[30] = r[11];
        r[2].ud[0] = sx(call.sp() + 0xb0);
        f[3] = DC_FIELD(ScreenRect, x, call.ram, r[7].uw[0]);
        f[2] = DC_FIELD(ScreenRect, y, call.ram, r[7].uw[0]);
        f[1] = DC_FIELD(ScreenRect, width, call.ram, r[7].uw[0]);
        f[0] = DC_FIELD(ScreenRect, height, call.ram, r[7].uw[0]);
        word(call, r[2].uw[0]) = f[3];
        word(call, r[2].uw[0] + 0x4) = f[2];
        word(call, r[2].uw[0] + 0x8) = f[1];
        word(call, r[2].uw[0] + 0xc) = f[0];
        if (r[19].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x22df00, 0x218058)) // GetNumberKeta
                return;
        L218058:
            r[16] = r[2];
            goto L21812c;
            for (;;)
            {
            L218064:
                DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe4) = r[20].uw[0];
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                r[3].ud[0] = call.ctx->hi;
                r[17].ud[0] = sx(word(call, call.sp() + 0xb8));
                r[2].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
                r[21].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
                word(call, call.sp() + 0xa0) = word(call, call.sp() + 0xb0) + r[3].uw[0];
                DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8) = word(call, call.sp() + 0xb4);
                r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
                DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xe4);
                r[5].ud[0] = sx(call.sp() + 0xe8);
                r[6].ud[0] = sx(call.sp() + 0xec);
                r[7] = r[23];
                r[8] = r[30];
                if (call.callGuest(8, 0x22de80, 0x2180c4)) // MenuTextureClip
                    return;
            L2180c4:
                r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec));
                r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = word(call, call.sp() + 0xa0);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[17].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[4].uw[0];
                r[3].ud[0] = sx(r[4].uw[0] - 0x1);
                r[2].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe4));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[21].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[17].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[3].uw[0];
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[7].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0xf0));
                if (call.callGuest(8, 0x22cf20, 0x218110)) // DrawMenu2DSprite
                    return;
            L218110:
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x218120; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[22].ud[0] = call.ctx->lo;
                r[16].ud[0] = sx(r[16].uw[0] - 0x1);
            L21812c:
                r[2].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x218064))
                    return;
            }
            r[2] = r[21];
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x217fd0, 0x218058, 0x2180c4, 0x218110, 0x218064);

    // GetMsgLengthMenu(ClsMes *, int): it calls ClsMes::GetTextLineDataTop_system.
    DC_ROUTINE(0x218170, "GetMsgLengthMenu__FP6ClsMesi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218188: goto L218188;
        case 0x218190: goto L218190;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        if (call.callGuest(8, 0x14f520, 0x218188)) // ClsMes::GetTextLineDataTop_system
            return;
    L218188:
        if (r[2].ud[0] != 0)
        {
        L218190:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + 0x2);
            r[3].ud[0] = sx(r[3].uw[0] + 0x100);
            r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    if (call.checkpoint(32, 0x218190))
                        return;
                    goto L218190;
                }
            }
        }
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x218170, 0x218188, 0x218190);

    // DrawAtoraParts(int, int, int, int, int, int): it calls RetCTexAtora, MenuTextureClip, DrawMenu2DSprite.
    DC_ROUTINE(0x2182c0, "DrawAtoraParts__Fiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218374: goto L218374;
        case 0x2183a4: goto L2183a4;
        case 0x218410: goto L218410;
        case 0x218444: goto L218444;
        default: break;
        }
        call.open(0xb0, saves);
        r[20] = r[4];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x6c) = r[5].uw[0];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[3].ud[0] = sd(r[20].ud[0]) < 340 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L218308;
        r[1].ud[0] = sd(r[20].ud[0]) < 601 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L218308:
        }
        else
        {
            r[4].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x6c));
            r[3].ud[0] = sd(r[4].ud[0]) < 80 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L21832c;
            r[1].ud[0] = sd(r[4].ud[0]) < 301 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
            L21832c:
                goto L218444;
            }
            r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(r[19].uw[0] - 0x23)) ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L218350;
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
            L218350:
                goto L218444;
            }
            if (sd(r[6].ud[0]) >= 0)
            {
                r[4] = r[6];
                r[5].ud[0] = sx(call.sp() + 0xa4);
                r[6].ud[0] = sx(call.sp() + 0xa8);
                if (call.callGuest(8, 0x2181e0, 0x218374)) // RetCTexAtora
                    return;
            L218374:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    r[2].ud[0] = 0x24;
                    DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xac) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x6c);
                    r[5].ud[0] = sx(call.sp() + 0xa8);
                    r[6].ud[0] = sx(call.sp() + 0xac);
                    r[7] = r[19];
                    r[8] = r[18];
                    if (call.callGuest(8, 0x22de80, 0x2183a4)) // MenuTextureClip
                        return;
                L2183a4:
                    r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xac));
                    r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xa8));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = word(call, call.sp() + 0xa4);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[3].uw[0];
                    r[3].ud[0] = 0x24;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[4].uw[0];
                    r[5].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x6c) + 0x1);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[20].uw[0] + 0x2;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[5].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[4].uw[0];
                    r[2].ud[0] = sx(((r[17].uw[0] << 2) + r[17].uw[0]) << 4);
                    r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    r[7] = {};
                    r[8] = {};
                    r[9] = {};
                    if (call.callGuest(8, 0x22cf90, 0x218410)) // DrawMenu2DSprite
                        return;
                L218410:
                    r[3].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xac));
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x6c));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[20].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[2].uw[0];
                    r[2].ud[0] = 0x24;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    r[7] = r[17];
                    if (call.callGuest(8, 0x22cf20, 0x218444)) // DrawMenu2DSprite
                        return;
                }
            }
        }
    L218444:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x2182c0, 0x218374, 0x2183a4, 0x218410, 0x218444);

    // AtoraTipGetTexPos(int, int &, int &): it calls GetEditAtraChipData.
    DC_ROUTINE(0x219000, "AtoraTipGetTexPos__FiRiRi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x219034: goto L219034;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
        r[5] = r[18];
        if (call.callGuest(8, 0x158e80, 0x219034)) // GetEditAtraChipData
            return;
    L219034:
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        r[3].ud[0] = sd(r[18].ud[0]) < 40 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            word(call, r[17].uw[0]) = 0x90;
            r[3].ud[0] = 0xb4;
            word(call, r[16].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 40 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = 7;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
                    r[4].ud[0] = call.ctx->hi;
                    r[3].ud[0] = sx(((r[4].uw[0] << 3) + r[4].uw[0]) << 2);
                    word(call, r[17].uw[0]) = r[3].uw[0];
                    bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
                    if (r[5].ud[0] == 0)
                    {
                        call.ctx->pc = 0x2190a4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[4].ud[0] = call.ctx->lo;
                    r[3].ud[0] = sx(((r[4].uw[0] << 3) + r[4].uw[0]) << 2);
                    word(call, r[16].uw[0]) = r[3].uw[0];
                }
            }
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x219000, 0x219034);

    // AtoraTipObjectOrPerson(int, int, int, int, int): it calls RetCTexAtora, DrawMenu2DSprite.
    DC_ROUTINE(0x2190e0, "AtoraTipObjectOrPerson__Fiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x21911c: goto L21911c;
        case 0x21919c: goto L21919c;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[7];
        r[16] = r[8];
        r[4] = r[6];
        r[5].ud[0] = sx(call.sp() + 0x78);
        r[6].ud[0] = sx(call.sp() + 0x7c);
        if (call.callGuest(8, 0x2181e0, 0x21911c)) // RetCTexAtora
            return;
    L21911c:
        r[4].ud[0] = sx(word(call, call.sp() + 0x7c));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = word(call, call.sp() + 0x78);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[4].uw[0];
        r[3].ud[0] = 0x24;
        r[8].ud[0] = sx(call.sp() + 0x58);
        DC_MEMBER(IntRect, w, call.ram, r[8].uw[0]) = r[3].uw[0];
        r[7].ud[0] = sx(call.sp() + 0x5c);
        DC_MEMBER(IntRect, h, call.ram, r[7].uw[0]) = r[3].uw[0];
        r[4].ud[0] = 0x80;
        r[5] = r[4];
        r[6] = r[4];
        if (r[17].ud[0] != 0)
        {
            r[5].ud[0] = 0x44;
            r[6] = {};
        }
        r[7].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[7].uw[0]) - 0x1);
        r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[8].uw[0]));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[18].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[7].uw[0];
        r[7].ud[0] = r[4].ud[0] & 0xff;
        r[8].ud[0] = r[5].ud[0] & 0xff;
        r[9].ud[0] = r[6].ud[0] & 0xff;
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x50);
        r[10] = r[16];
        if (call.callGuest(8, 0x22cf90, 0x21919c)) // DrawMenu2DSprite
            return;
    L21919c:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x2190e0, 0x21911c, 0x21919c);
}
