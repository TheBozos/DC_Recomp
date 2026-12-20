// The menu's character model (the status screen's turning figure): StartLoadCharaMDS starts reading the character's
// pack in the background (or into a slot the caller names), MenuCharaMDSBuild2 makes the CCharacter at 0x1D90480
// from it. The slot left guest RAM for the native world (world.h: menuCharaSlot); these two are its only reader and
// writer. And the battle's character change (CharaChangeInitToGL reads the character and its three weapons,
// BtMenuLoadChara builds them, CharaChangeInitToGL2 reads the rest), with its buffers and character, and the weapon
// model's read (StartReadWepMDS, its buffer), and the weapon effect's (DngWepEffectReadStart, MenuWeaponEffectSet,
// its pointer and buffer).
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
        constexpr uint32_t kPrintf = 0x104698, kSprintf = 0x105058, kStrcpy = 0x105568, kStrcat = 0x1052f0;
        constexpr uint32_t kTextures = 0x1c75870, kChara = 0x1d90480;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        void load(const Call &call, uint32_t a, int reg) { lq(call.ram, a, &call.ctx->r[reg]); }
        void store(const Call &call, uint32_t a, int reg)
        {
            sq(call.ram, a, &call.ctx->r[reg]);
        }
    }

    // int StartLoadCharaMDS(P1 *buffer, int chara, int slot): "<menu texture dir><0x29E050><chara + 1 as 0x29E060>"
    // read into the buffer (aligned as the menu aligns it) by LoadFileBG, after a StartReadBG when no slot is given;
    // the slot kept. 1 when the read started, else 0.
    DC_ROUTINE(0x20e1a0, "StartLoadCharaMDS__FP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20e1c8: goto dir;
        case 0x20e1d8: goto copied;
        case 0x20e1ec: goto joined;
        case 0x20e204: goto numbered;
        case 0x20e214: goto named;
        case 0x20e220: goto aligned;
        case 0x20e238: goto started;
        case 0x20e24c: goto read;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[4], r[17] = r[5], r[16] = r[6];
        if (call.callGuest(8, 0x22b9f0, 0x20e1c8)) // GetMenuTextureDir
            return;
    dir:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[2];
        if (call.callGuest(8, kStrcpy, 0x20e1d8))
            return;
    copied:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e050);
        if (call.callGuest(8, kStrcat, 0x20e1ec))
            return;
    joined:
        r[6].ud[0] = sx(r[17].uw[0] + 1);
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e060);
        if (call.callGuest(8, kSprintf, 0x20e204))
            return;
    numbered:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kStrcat, 0x20e214))
            return;
    named:
        r[4] = r[18];
        if (call.callGuest(8, 0x22bc00, 0x20e220)) // MenuCalcBufAlignment
            return;
    aligned:
        r[18] = r[2];
        world().menuCharaSlot = static_cast<int32_t>(r[16].uw[0]);
        if (r[16].ud[0] == 0)
            if (call.callGuest(8, 0x13ecc0, 0x20e238)) // StartReadBG
                return;
    started:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xac);
        if (call.callGuest(8, 0x13eab0, 0x20e24c)) // LoadFileBG
            return;
    read:
        if (r[2].ud[0] != 0)
            r[2] = r[0];
        else
            r[2].ud[0] = 1;
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x20e1a0, 0x20e1c8, 0x20e1d8, 0x20e1ec, 0x20e204, 0x20e214, 0x20e220, 0x20e238, 0x20e24c);

    // void MenuCharaMDSBuild2(int chara, int motion): the pack read for the slot found, its textures loaded (the
    // block `motion` emptied first), the character made from it (texture base 0xDC00), lit, placed and scaled from
    // the tables at 0x293AE0 and 0x293B40, its motion set, a step taken; the first character's cloth settled twice.
    DC_ROUTINE(0x20e280, "MenuCharaMDSBuild2__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20e2b4: goto named;
        case 0x20e2c4: goto info;
        case 0x20e2fc: goto file;
        case 0x20e314: goto pack;
        case 0x20e32c: goto deleted;
        case 0x20e33c: goto reset;
        case 0x20e354: goto textures;
        case 0x20e384: goto charaNamed;
        case 0x20e394: goto initialized;
        case 0x20e3dc: goto loaded;
        case 0x20e3e8: goto attr;
        case 0x20e418: goto lit;
        case 0x20e428: goto positions;
        case 0x20e45c: goto scales;
        case 0x20e49c: goto placed;
        case 0x20e4a8: goto moving;
        case 0x20e4cc: goto scaled;
        case 0x20e4dc: goto stepped;
        case 0x20e4f8: goto cloth;
        case 0x20e50c: goto done;
        default: break;
        }
        call.open(0x1a0, saves);
        r[17] = r[4], r[16] = r[5];
        r[6].ud[0] = sx(r[17].uw[0] + 1);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e090);
        if (call.callGuest(8, kSprintf, 0x20e2b4))
            return;
    named:
        // The texture load's LOADTEXTURE_INFO2 (36 bytes from 0x293AB0) at sp + 0x60.
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x293ab0);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 2;
        for (;;)
        {
        info:
            load(call, r[5].uw[0], 2);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            store(call, r[4].uw[0], 2);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (static_cast<int64_t>(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x20e2c4))
                return;
        }
        fu[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = fu[2];
        word(call, call.sp() + 0x64) = r[16].uw[0];
        word(call, call.sp() + 0x70) = r[16].uw[0];
        r[4].ud[0] = sx(static_cast<uint32_t>(world().menuCharaSlot));
        if (call.callGuest(8, 0x13ec60, 0x20e2fc)) // GetReadBGFile
            return;
    file:
        r[18] = r[2];
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f720, 0x20e314)) // GetPackFile(data, name, size)
            return;
    pack:
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[16];
        if (call.callGuest(8, 0x133700, 0x20e32c)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x20e33c))
            return;
    reset:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffffu);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1340c0, 0x20e354)) // CTextureManager::LoadTextureBlockEX
            return;
    textures:
        // The character's data follows the pack's (its size rounded down to 16, then 16 more).
        r[16].ud[0] = sx(word(call, r[18].uw[0] + 0x8c));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x90));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0x10);
        r[6].ud[0] = sx(r[17].uw[0] + 1);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e0a0);
        if (call.callGuest(8, kSprintf, 0x20e384))
            return;
    charaNamed:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        if (call.callGuest(8, 0x1399d0, 0x20e394)) // CCharacter::Initialize
            return;
    initialized:
        // The character's allocator (0x1D90410): from the data's end, 0xDC00 bytes, nothing used.
        r[1].ud[0] = 0x1d90000;
        menuExCashBuffer(call.ram).base = r[18].uw[0];
        r[2].ud[0] = 0xdc00;
        menuExCashBuffer(call.ram).size = 0xdc00;
        menuExCashBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1d90000;
        r[7].ud[0] = sx(0x1d90410);
        r[2].ud[0] = 0x1d90000;
        r[8].ud[0] = sx(0x1d90410);
        r[9] = r[0];
        if (call.callGuest(8, 0x139820, 0x20e3dc)) // CCharacter::LoadPackData
            return;
    loaded:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x127d40, 0x20e3e8)) // CFrameAttr::CFrameAttr
            return;
    attr:
        r[6].ud[0] = 1;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x9c} = 1;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x98} = 0;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x9b} = 0;
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(menuCharaFrame(call.ram).rootFrame); // the character's frame
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x20e418)) // CFrame::SetAttr
                return;
        }
    lit:
        // The positions (three characters, 16 bytes each, from 0x293AE0) at sp + 0xF0.
        r[2].ud[0] = 0x290000;
        r[6].ud[0] = sx(0x293ae0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[4].ud[0] = 3;
        for (;;)
        {
        positions:
            load(call, r[6].uw[0], 3);
            load(call, r[6].uw[0] + 0x10, 2);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 1);
            store(call, r[5].uw[0], 3);
            store(call, r[5].uw[0] + 0x10, 2);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (static_cast<int64_t>(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x20e428))
                return;
        }
        // The scales (12 bytes each, 72 from 0x293B40) at sp + 0x150.
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x293b40);
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[3].ud[0] = 4;
        for (;;)
        {
        scales:
            load(call, r[5].uw[0], 2);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            store(call, r[4].uw[0], 2);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (static_cast<int64_t>(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x20e45c))
                return;
        }
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[5].uw[0]};
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        r[5].ud[0] = sx(r[3].uw[0] + 0xf0);
        if (call.callGuest(8, 0x1390e0, 0x20e49c)) // CCharacter::SetPosition(float *)
            return;
    placed:
        r[4] = r[17];
        if (call.callGuest(8, 0x20def0, 0x20e4a8)) // SetNowCharaMotionNo
            return;
    moving:
        r[2].ud[0] = sx(r[17].uw[0] * 12);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        r[5].ud[0] = sx(r[3].uw[0] + 0x150);
        if (call.callGuest(8, 0x1392e0, 0x20e4cc)) // CCharacter::SetScale
            return;
    scaled:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        if (call.callGuest(8, 0x138530, 0x20e4dc)) // CCharacter::Step
            return;
    stepped:
        if (r[17].ud[0] != 0)
            goto done;
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        r[5].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, 0x138e50, 0x20e4f8)) // CCharacter::ClothStep
            return;
    cloth:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kChara);
        r[5] = r[0];
        if (call.callGuest(8, 0x138e50, 0x20e50c))
            return;
    done:
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x20e280, 0x20e2b4, 0x20e2c4, 0x20e2fc, 0x20e314, 0x20e32c, 0x20e33c, 0x20e354, 0x20e384, 0x20e394,
               0x20e3dc, 0x20e3e8, 0x20e418, 0x20e428, 0x20e45c, 0x20e49c, 0x20e4a8, 0x20e4cc, 0x20e4dc, 0x20e4f8,
               0x20e50c);
    // void CharaChangeInitToGL2(int load): the battle's character change (to the second slot). Its buffer starts at
    // CharaChangeInitToGL's; with load, "weapon" (0x29E138) is read into it first (LoadFileBGMenuData, aligned as the
    // menu aligns), the buffer moving past it (its size rounded down to 16 bytes, plus 16). The voice buffer comes next
    // (aligned), the character's voice (CharaChangeInitToGL's character) read there in the background (SndVoiceLoadBG);
    // its failure printed (0x29E150). The two buffers left guest RAM for the native world (world.h: charaChange...);
    // the size read at sp + 0x1C.
    DC_ROUTINE(0x20e8b0, "CharaChangeInitToGL2__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20e8d4: goto aligned;
        case 0x20e8ec: goto read;
        case 0x20e920: goto voice;
        case 0x20e938: goto loading;
        case 0x20e950: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.charaChangeStart);
        w.charaChangeBuffer = r[2].uw[0];
        if (r[4].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.charaChangeBuffer);
            if (call.callGuest(8, 0x22bc00, 0x20e8d4)) // MenuCalcBufAlignment
                return;
        aligned:
            w.charaChangeBuffer = r[2].uw[0];
            r[5].ud[0] = sx(w.charaChangeBuffer);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29e138);
            if (call.callGuest(8, 0x22bab0, 0x20e8ec)) // LoadFileBGMenuData
                return;
        read:
            word(call, call.sp() + 0x1c) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(w.charaChangeBuffer);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x10);
            w.charaChangeBuffer = r[2].uw[0];
        }
        r[2].ud[0] = sx(w.charaChangeBuffer);
        w.charaChangeVoice = r[2].uw[0];
        r[4].ud[0] = sx(w.charaChangeVoice);
        if (call.callGuest(8, 0x22bc00, 0x20e920)) // MenuCalcBufAlignment
            return;
    voice:
        w.charaChangeVoice = r[2].uw[0];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.charaChangeChara));
        r[5].ud[0] = sx(w.charaChangeVoice);
        r[6].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x15b480, 0x20e938)) // SndVoiceLoadBG
            return;
    loading:
        if (r[2].ud[0] != 0)
            goto out;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29e150);
        if (call.callGuest(8, kPrintf, 0x20e950))
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20e8b0, 0x20e8d4, 0x20e8ec, 0x20e920, 0x20e938, 0x20e950);
    // int StartReadWepMDS(P1 *buffer, int chara): any background read finished (or broken off when one runs); the
    // character's weapon model "commenu/c<0x2939D0's name>wtes.chr" read into the buffer (aligned as the menu
    // aligns; kept), then past it "<the language's path><0x2939F0's name>2.img", and, unless menuMode is set,
    // the weapon effect's buffer past that and its read started. 0 when a file is missing, else 1. The name lists
    // copied to sp + 0x70 (6 words) and sp + 0xD0; the paths built at sp + 0x30 (from the 64 bytes at 0x293990) and
    // sp + 0x90; the size at sp + 0xEC. s1 the buffer, s0 the character (times 4).
    DC_ROUTINE(0x20d1d0, "StartReadWepMDS__FP1i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // The 24 bytes of a name list (lq, ld; sq, sd) to sp + to.
        const auto names = [&](uint32_t list, uint32_t to) {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(list);
            r[4].ud[0] = sx(call.sp() + to);
            load(call, r[2].uw[0], 3);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
            store(call, r[4].uw[0], 3);
            *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        };
        // The size read (sp + 0xEC) rounded up to a quadword past s1.
        const auto past = [&] {
            r[2].ud[0] = sx(word(call, call.sp() + 0xec));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        };
        switch (call.from)
        {
        case 0x20d1f0: goto synced;
        case 0x20d204: goto broken;
        case 0x20d214: goto copy;
        case 0x20d264: goto named;
        case 0x20d278: goto model;
        case 0x20d284: goto aligned;
        case 0x20d290: goto started;
        case 0x20d2a4: goto readModel;
        case 0x20d2d8: goto aligned2;
        case 0x20d2e8: goto path;
        case 0x20d318: goto named2;
        case 0x20d32c: goto image;
        case 0x20d340: goto readImage;
        case 0x20d380: goto effect;
        case 0x20d388: goto done;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x13ee30, 0x20d1f0)) // ReadBGSync
            return;
    synced:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == 1 && call.callGuest(8, 0x13eec0, 0x20d204)) // BreakReadBG
            return;
    broken:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x293990);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 4;
        for (;;)
        {
        copy:
            load(call, r[5].uw[0], 2);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            store(call, r[4].uw[0], 2);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (static_cast<int64_t>(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x20d214))
                return;
        }
        names(0x2939d0, 0x70);
        r[16].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x70));
        if (call.callGuest(8, kStrcat, 0x20d264))
            return;
    named:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29de30);
        if (call.callGuest(8, kStrcat, 0x20d278))
            return;
    model:
        r[4] = r[17];
        if (call.callGuest(8, 0x22bc00, 0x20d284)) // MenuCalcBufAlignment
            return;
    aligned:
        world().wepMdsBuffer = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x20d290)) // StartReadBG
            return;
    started:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xec);
        if (call.callGuest(8, 0x13eab0, 0x20d2a4))
            return;
    readModel:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        past();
        r[4] = r[17];
        if (call.callGuest(8, 0x22bc00, 0x20d2d8)) // MenuCalcBufAlignment
            return;
    aligned2:
        r[17] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x22ba50, 0x20d2e8)) // GetPathReadDifferntLang
            return;
    path:
        names(0x2939f0, 0xd0);
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xd0));
        if (call.callGuest(8, kStrcat, 0x20d318))
            return;
    named2:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29de40);
        if (call.callGuest(8, kStrcat, 0x20d32c))
            return;
    image:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xec);
        if (call.callGuest(8, 0x13eab0, 0x20d340))
            return;
    readImage:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        r[2].ud[0] = sx(world().menuMode);
        if (r[2].ud[0] != 0)
            goto done;
        past();
        r[4] = r[17];
        if (call.callGuest(8, 0x20d0a0, 0x20d380)) // SetWepEffectMenuReadBuf
            return;
    effect:
        if (call.callGuest(8, 0x20d0b0, 0x20d388)) // DngWepEffectReadStart
            return;
    done:
        r[2].ud[0] = 1;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x20d1d0, 0x20d1f0, 0x20d204, 0x20d214, 0x20d264, 0x20d278, 0x20d284, 0x20d290, 0x20d2a4, 0x20d2d8,
               0x20d2e8, 0x20d318, 0x20d32c, 0x20d340, 0x20d380, 0x20d388);
    // int CharaChangeInitToGL(P1 *buffer, int chara): the battle's character change. The buffer and character kept;
    // the character's file (GetCharaChangeReadCharaFilePath, at 0x1D9EEE0) read (after a StartReadBG) at the buffer
    // as the menu aligns it, then its three weapons' models ("<0x29E0B0><BtGetWeaponNamePath2's name>": weapons 0, 1
    // and the one it holds, its + 0x450C less 0x293960's first for it, at least 0) each past the last (its size
    // rounded down to 16 bytes, plus 16, aligned); the weapon effect's buffer past the third. Without
    // save data (dunStatus) its message (0x29E120) printed: -1. Else its weapon's effect (Get_Main_EffectPtr, on
    // the held weapon's + 0x16) read there by name (0x29DDB0): 1. The paths at sp + 0x20, sp + 0x60,
    // sp + 0xA0 and sp + 0xB0; the size at sp + 0xDC.
    DC_ROUTINE(0x20e5b0, "CharaChangeInitToGL__FP1i", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kPath = 0x1d9eee0, kAlign = 0x22bc00, kLoad = 0x13eab0, kWeaponPath = 0x1b7250;
        // The three weapons: where each read goes and where the next starts, and its return sites (the name, the
        // strcpy, the strcat, the read, the alignment).
        uint32_t World::*const into[3] = {&World::charaChangeWeapon0, &World::charaChangeWeapon1,
                                          &World::charaChangeWeapon2};
        static constexpr uint32_t kSites[3][5] = {{0x20e654, 0x20e668, 0x20e678, 0x20e68c, 0x20e6b4},
                                                  {0x20e6d0, 0x20e6e4, 0x20e6f4, 0x20e708, 0x20e730},
                                                  {0x20e798, 0x20e7ac, 0x20e7bc, 0x20e7d0, 0x20e7f8}};
        uint32_t weapon = 0;
        // The buffer past the last read: its start plus the size rounded down to 16 bytes, plus 16.
        const auto past = [&](uint32_t start) {
            r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.sp() + 0xdc});
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(start);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x10);
            return r[2].uw[0];
        };
        switch (call.from)
        {
        case 0x20e5d8: goto pathed;
        case 0x20e5e4: goto aligned;
        case 0x20e5f8: goto started;
        case 0x20e610: goto charaRead;
        case 0x20e638: goto weaponAligned;
        case 0x20e654: weapon = 0; goto named;
        case 0x20e668: weapon = 0; goto copied;
        case 0x20e678: weapon = 0; goto joined;
        case 0x20e68c: weapon = 0; goto weaponRead;
        case 0x20e6b4: weapon = 0; goto nextAligned;
        case 0x20e6d0: weapon = 1; goto named;
        case 0x20e6e4: weapon = 1; goto copied;
        case 0x20e6f4: weapon = 1; goto joined;
        case 0x20e708: weapon = 1; goto weaponRead;
        case 0x20e730: weapon = 1; goto nextAligned;
        case 0x20e798: weapon = 2; goto named;
        case 0x20e7ac: weapon = 2; goto copied;
        case 0x20e7bc: weapon = 2; goto joined;
        case 0x20e7d0: weapon = 2; goto weaponRead;
        case 0x20e7f8: weapon = 2; goto nextAligned;
        case 0x20e818: goto noSave;
        case 0x20e85c: goto effect;
        case 0x20e878: goto effectNamed;
        case 0x20e88c: goto effectRead;
        default: break;
        }
        call.open(0xe0, saves);
        r[16] = r[5];
        w.charaChangeStart = r[4].uw[0];
        w.charaChangeChara = static_cast<uint16_t>(r[5].uw[0]);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kPath);
        if (call.callGuest(8, 0x20e530, 0x20e5d8)) // GetCharaChangeReadCharaFilePath
            return;
    pathed:
        r[4].ud[0] = sx(w.charaChangeStart);
        if (call.callGuest(8, kAlign, 0x20e5e4)) // MenuCalcBufAlignment
            return;
    aligned:
        w.charaChangeStart = r[2].uw[0];
        r[2].ud[0] = sx(w.charaChangeStart);
        w.charaChangeFile = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x20e5f8)) // StartReadBG
            return;
    started:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kPath);
        r[5].ud[0] = sx(w.charaChangeFile);
        r[6].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, kLoad, 0x20e610)) // LoadFileBG
            return;
    charaRead:
        w.charaChangeWeapon0 = past(w.charaChangeFile);
        r[4].ud[0] = sx(w.charaChangeWeapon0);
        if (call.callGuest(8, kAlign, 0x20e638))
            return;
    weaponAligned:
        w.charaChangeWeapon0 = r[2].uw[0];
    weaponName:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6] = r[16];
        if (weapon < 2)
            r[7].ud[0] = weapon;
        else
        {
            r[4].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x4340}));
            r[2].ud[0] = sx(r[3].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(0x293960 + r[3].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[4].uw[0] + 0x450c}));
            r[7].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            if (static_cast<int64_t>(r[7].ud[0]) < 0)
                r[7] = {};
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            r[6] = r[16];
        }
        if (call.callGuest(8, kWeaponPath, kSites[weapon][0])) // BtGetWeaponNamePath2
            return;
    named:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e0b0);
        if (call.callGuest(8, kStrcpy, kSites[weapon][1]))
            return;
    copied:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kStrcat, kSites[weapon][2]))
            return;
    joined:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(w.*into[weapon]);
        r[6].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, kLoad, kSites[weapon][3]))
            return;
    weaponRead:
        {
            uint32_t &next = weapon < 2 ? w.*into[weapon + 1] : w.wepEffectBuffer;
            next = past(w.*into[weapon]);
            r[4].ud[0] = sx(next);
        }
        if (call.callGuest(8, kAlign, kSites[weapon][4]))
            return;
    nextAligned:
        if (weapon < 2)
        {
            w.*into[weapon + 1] = r[2].uw[0];
            ++weapon;
            goto weaponName;
        }
        w.wepEffectBuffer = r[2].uw[0];
        r[5].ud[0] = sx(world().dunStatus);
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29e120);
            if (call.callGuest(8, kPrintf, 0x20e818))
                return;
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.charaChangeChara));
            r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x4340}));
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] + 0x450c);
            r[2].ud[0] = sx(r[3].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x16}));
            if (call.callGuest(8, 0x1dba060, 0x20e85c)) // Get_Main_EffectPtr (the dun overlay)
                return;
        effect:
            w.wepEffectPointer = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29ddb0);
            r[6].ud[0] = sx(w.wepEffectPointer);
            if (call.callGuest(8, kSprintf, 0x20e878))
                return;
        effectNamed:
            r[5].ud[0] = sx(w.wepEffectBuffer);
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xdc);
            if (call.callGuest(8, kLoad, 0x20e88c))
                return;
        effectRead:
            r[2].ud[0] = 1;
            goto out;
        }
    noSave:
        r[2].ud[0] = sx(0xffffffffu);
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x20e5b0, 0x20e5d8, 0x20e5e4, 0x20e5f8, 0x20e610, 0x20e638, 0x20e654, 0x20e668, 0x20e678, 0x20e68c,
               0x20e6b4, 0x20e6d0, 0x20e6e4, 0x20e6f4, 0x20e708, 0x20e730, 0x20e798, 0x20e7ac, 0x20e7bc, 0x20e7d0,
               0x20e7f8, 0x20e818, 0x20e85c, 0x20e878, 0x20e88c);

    // void BtMenuLoadChara(): the change's character into the save data's + 4 (its low byte); LoadChara2 (the dun
    // overlay) builds it from CharaChangeInitToGL's file and three weapons; its weapon attached (nowWeaponHave), the
    // weapon effect set on its frame (dunPlayerChara's + 0xBC; 0x1E58F40, names 0x29E168, 0x29E170), the weapon's
    // colour set and its effect loaded from the effect buffer.
    DC_ROUTINE(0x20e960, "BtMenuLoadChara__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20e994: goto built;
        case 0x20e9a0: goto attached;
        case 0x20e9c8: goto effectSet;
        case 0x20e9d0: goto coloured;
        case 0x20e9e4: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.charaChangeChara)));
        r[3].ud[0] = sx(world().dunStatus);
        *Ptr<uint8_t>{call.ram, r[3].uw[0] + 4} = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.charaChangeChara));
        r[6].ud[0] = sx(w.charaChangeFile);
        r[7].ud[0] = sx(w.charaChangeWeapon0);
        r[8].ud[0] = sx(w.charaChangeWeapon1);
        r[9].ud[0] = sx(w.charaChangeWeapon2);
        r[5] = {};
        if (call.callGuest(8, 0x1dba3c0, 0x20e994)) // LoadChara2 (the dun overlay)
            return;
    built:
        r[4].ud[0] = sx(world().nowWeaponHave);
        if (call.callGuest(8, 0x225aa0, 0x20e9a0)) // SetWeaponAttachStatus
            return;
    attached:
        r[3].ud[0] = sx(world().dunPlayerChara);
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = sx(0x1e58f40);
        r[5].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[3].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29e168);
        r[7].ud[0] = sx(0x29e170);
        if (call.callGuest(8, 0x1d65c0, 0x20e9c8)) // CWeaponEffect::InitSet
            return;
    effectSet:
        if (call.callGuest(8, 0x1db9e00, 0x20e9d0)) // SetWeaponColor (the dun overlay)
            return;
    coloured:
        r[5].ud[0] = sx(w.wepEffectBuffer);
        r[4].ud[0] = sx(w.wepEffectPointer);
        r[6] = {};
        if (call.callGuest(8, 0x1dba230, 0x20e9e4)) // MainChara_Effect (the dun overlay)
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20e960, 0x20e994, 0x20e9a0, 0x20e9c8, 0x20e9d0, 0x20e9e4);
    // The weapon effect's pointer (Get_Main_EffectPtr's) and its file's buffer.
    DC_ROUTINE(0x20d070, "GetDngWepEffectPointer__Fv", leaf, v0) { call.ret(world().wepEffectPointer); }
    DC_ROUTINE(0x20d080, "GetWepEffectMenuReadBuf__Fv", leaf, v0) { call.ret(world().wepEffectBuffer); }
    DC_ROUTINE(0x20d0a0, "SetWepEffectMenuReadBuf__FP1", leaf, none) { world().wepEffectBuffer = call.arg(0); }

    // int DngWepEffectReadStart(): the held weapon's effect (Get_Main_EffectPtr on the save data's character, gp -
    // 0x6B2C's + 4) kept; its file (by 0x29DDB0, at sp + 0x10) read in the background into the buffer, aligned as
    // the menu aligns; the menu's effect read flag set. The pointer.
    DC_ROUTINE(0x20d0b0, "DngWepEffectReadStart__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20d0f4: goto found;
        case 0x20d110: goto named;
        case 0x20d118: goto buffer;
        case 0x20d128: goto aligned;
        case 0x20d140: goto reading;
        case 0x20d14c: goto flagged;
        case 0x20d154: goto out;
        default: break;
        }
        call.open(0x60, saves);
        r[5].ud[0] = sx(world().menuUserStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[5].uw[0] + 4}));
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x4340}));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x16}));
        if (call.callGuest(8, 0x1dba060, 0x20d0f4)) // Get_Main_EffectPtr (the dun overlay)
            return;
    found:
        w.wepEffectPointer = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ddb0);
        r[6].ud[0] = sx(w.wepEffectPointer);
        if (call.callGuest(8, kSprintf, 0x20d110))
            return;
    named:
        if (call.callGuest(8, 0x20d080, 0x20d118)) // GetWepEffectMenuReadBuf
            return;
    buffer:
        w.wepEffectBuffer = r[2].uw[0];
        r[4].ud[0] = sx(w.wepEffectBuffer);
        if (call.callGuest(8, 0x22bc00, 0x20d128)) // MenuCalcBufAlignment
            return;
    aligned:
        w.wepEffectBuffer = r[2].uw[0];
        r[5].ud[0] = sx(w.wepEffectBuffer);
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x5c);
        if (call.callGuest(8, 0x13eab0, 0x20d140)) // LoadFileBG
            return;
    reading:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x20d050, 0x20d14c)) // SetMenuCharaEffectReadFlag
            return;
    flagged:
        if (call.callGuest(8, 0x20d070, 0x20d154)) // GetDngWepEffectPointer
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x20d0b0, 0x20d0f4, 0x20d110, 0x20d118, 0x20d128, 0x20d140, 0x20d14c, 0x20d154);

    // void MenuWeaponEffectSet(int arg): the menu's effect read flag cleared; MainChara_Effect (the dun overlay)
    // loads the weapon's effect from its buffer with the argument.
    DC_ROUTINE(0x20d170, "MenuWeaponEffectSet__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20d18c: goto cleared;
        case 0x20d1a0: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4] = {};
        if (call.callGuest(8, 0x20d050, 0x20d18c)) // SetMenuCharaEffectReadFlag
            return;
    cleared:
        r[4].ud[0] = sx(world().wepEffectPointer);
        r[5].ud[0] = sx(world().wepEffectBuffer);
        r[6] = r[16];
        if (call.callGuest(8, 0x1dba230, 0x20d1a0)) // MainChara_Effect
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20d170, 0x20d18c, 0x20d1a0);

    // SetItemMenuOldAmbient(): it calls MGSetAmbient.
    DC_ROUTINE(0x20e170, "SetItemMenuOldAmbient__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20e188: goto L20e188;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1d9eed0;
        if (call.callGuest(8, 0x12dd00, 0x20e188)) // MGSetAmbient
            return;
    L20e188:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20e170, 0x20e188);

    // GetCharaChangeReadCharaFilePath(char *, int): it calls strcpy, strcat.
    DC_ROUTINE(0x20e530, "GetCharaChangeReadCharaFilePath__FPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20e558: goto L20e558;
        case 0x20e578: goto L20e578;
        case 0x20e58c: goto L20e58c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293b90;
        if (call.callGuest(8, 0x105568, 0x20e558)) // strcpy
            return;
    L20e558:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293bd0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[17];
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x1052f0, 0x20e578)) // strcat
            return;
    L20e578:
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29df18;
        if (call.callGuest(8, 0x1052f0, 0x20e58c)) // strcat
            return;
    L20e58c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x20e530, 0x20e558, 0x20e578, 0x20e58c);
}
