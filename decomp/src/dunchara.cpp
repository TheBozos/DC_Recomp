// The dungeon overlay's main character load (LoadChara2): the character's model, textures and texture animations
// read from its pack into the character (0x1EA1D20), Xiao's and Ruby's second model (0x1EA2ED0), its place and
// facing kept when it changes, Osmond's two and Ruby's one effect files copied into the effects' allocator
// (Osmond's texture block 0x46 loaded), then its weapon (LoadWeapon2). MainChara_Effect sets its shot effects up
// (0x1E8DA60, and 0x1E97BC0 with that effect file). The effect file's address left guest RAM for the native world
// (world.h: dunCharaShotData).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

        constexpr uint32_t kTextureManager = 0x1c75870, kDeleteBlock = 0x133700, kCleanBuffer = 0x1337f0,
                           kCleanList = 0x133a60, kAttrCtor = 0x127d40, kSetAttr = 0x128b50,
                           kCharaInit = 0x1399d0, kGetPackFile = 0x13f720, kMemcpy = 0x1033b0, kAlloc = 0x1278a0;
        constexpr uint32_t kChara = 0x1ea1d20, kChara2 = 0x1ea2ed0, kEffects = 0x1f06660, kShotA = 0x1e8da60,
                           kShotB = 0x1e97bc0, kShotAlloc = 0x1f06680;
    }

    // void MainChara_Effect(BT_SHOT_EFFECT *effect, uint *pack, int reload): both shot effects initialised; with an
    // effect, the textures (block 0x10) thrown out first when reloading, the first effect's entry (its pack, 16
    // textures, 6) and its result printed; Osmond's (5) and Ruby's (3) second effect from their tables (0x1DC2214,
    // 0x1DC21FC) with the effect file; the current effect (dunShotEffect) the first.
    DC_OVERLAY_ROUTINE(dun, 0x1dba230, "MainChara_Effect__FP14BT_SHOT_EFFECTPUii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextureManager);
        };
        // CSHOT_EFFECT::Entry2(effect, a1, a2, 16, the allocator, 6).
        const auto entry = [&](uint32_t ret) {
            r[7].ud[0] = 0x10;
            r[2].ud[0] = 0x1f00000;
            r[8].ud[0] = sx(kShotAlloc);
            r[9].ud[0] = 6;
            return call.callGuest(8, 0x1ad260, ret);
        };
        // The second effect for character kind (its table's word), with the effect file.
        const auto second = [&](uint32_t table, uint32_t ret) {
            r[6].ud[0] = sx(w.dunCharaShotData);
            r[2].ud[0] = 0x1e90000;
            r[4].ud[0] = sx(kShotB);
            r[1].ud[0] = 0x1dc0000;
            r[5].ud[0] = sx(word(call, table));
            return entry(ret);
        };
        const auto kind = [&] {
            r[3].ud[0] = sx(world().dunStatus);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 4))));
        };
        switch (call.from)
        {
        case 0x1dba260: goto initA;
        case 0x1dba270: goto initB;
        case 0x1dba294: goto deleted;
        case 0x1dba2a4: goto cleanedBuffer;
        case 0x1dba2b4: goto cleanedList;
        case 0x1dba2e4: goto entered;
        case 0x1dba2fc: goto printed;
        case 0x1dba314: goto printed;
        case 0x1dba354: goto osmond;
        case 0x1dba394: goto ruby;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[18] = r[6];
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = sx(kShotA);
        if (call.callGuest(8, 0x1ae440, 0x1dba260)) // CSHOT_EFFECT::Initialize
            return;
    initA:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = sx(kShotB);
        if (call.callGuest(8, 0x1ae440, 0x1dba270))
            return;
    initB:
        if (r[17].ud[0] == 0)
            goto out;
        if (r[18].ud[0] != 0)
        {
            textures();
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, kDeleteBlock, 0x1dba294)) // CTextureManager::DeleteTextureBlock
                return;
        deleted:
            textures();
            if (call.callGuest(8, kCleanBuffer, 0x1dba2a4)) // CTextureManager::CleanUpBuffer
                return;
        cleanedBuffer:
            textures();
            if (call.callGuest(8, kCleanList, 0x1dba2b4)) // CTextureManager::CleanUpTextureList
                return;
        cleanedList:
            r[1].ud[0] = 0x1f00000;
            wEffectModelBuffer(call.ram).used = 0;
        }
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = sx(kShotA);
        r[5] = r[17];
        r[6] = r[16];
        if (entry(0x1dba2e4))
            return;
    entered:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(0x1dc3130);
            if (call.callGuest(8, 0x104698, 0x1dba2fc)) // printf
                return;
        }
        else
        {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(0x1dc3150);
            if (call.callGuest(8, 0x104698, 0x1dba314))
                return;
        }
    printed:
        kind();
        r[3].ud[0] = 5;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (second(0x1dc2214, 0x1dba354))
                return;
        }
    osmond:
        kind();
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (second(0x1dc21fc, 0x1dba394))
                return;
        }
    ruby:
        r[3].ud[0] = 0x1e90000;
        r[3].ud[0] = sx(kShotA);
        world().dunShotEffect = kShotA;
    out:
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dba230, 0x1dba260, 0x1dba270, 0x1dba294, 0x1dba2a4, 0x1dba2b4, 0x1dba2e4, 0x1dba2fc,
                       0x1dba314, 0x1dba354, 0x1dba394);

    // void LoadChara2(int chara, int keep, uint *pack, uint *weapon, uint *a4, uint *a5): s5 the character, s4 keep
    // (0: its place and facing kept from the old frame), s3 its pack. The textures (blocks 0x11, 0x1D, 0x10) thrown
    // out, the allocator's use cleared; the character and its 64 texture animations initialised; its model read
    // from the pack (LoadPackData2); Xiao's (1) and Ruby's (3) second model with attribute 1; the frame's attribute
    // 4; its place and facing set back; the frame kept (gp - 0x62F0). Osmond (5): his texture file (block 0x46) and
    // effect file copied into the allocator; Ruby (3): her effect file; each size rounded up to 64 bytes and
    // allocated in 16-byte units. The allocator's free part noted (0x1F06670.. to 0x33450 units), then the weapon
    // (LoadWeapon2) and the memory map printed.
    DC_OVERLAY_ROUTINE(dun, 0x1dba3c0, "LoadChara2__FiiPUiPUiPUiPUi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextureManager);
        };
        const auto drop = [&](uint32_t block, uint32_t ret) {
            textures();
            r[5].ud[0] = block;
            return call.callGuest(8, kDeleteBlock, ret);
        };
        // The allocator's next free address (its base + 16 x its use).
        const auto next = [&] {
            r[1].ud[0] = 0x1f00000;
            r[3].ud[0] = sx(charaModelBuffer(call.ram).used);
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[1].ud[0] = 0x1f00000;
            r[3].ud[0] = sx(charaModelBuffer(call.ram).base);
        };
        // The file's size at sp + at rounded up to 64 bytes, in 16-byte units, allocated.
        const auto alloc = [&](uint32_t at, uint32_t ret) {
            r[2].ud[0] = sx(local(at));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            local(at) = r[2].uw[0];
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kEffects);
            r[5].ud[0] = sx(local(at));
            return call.callGuest(8, kAlloc, ret); // CDataAlloc2_1::Alloc
        };
        const auto file = [&](uint32_t name, uint32_t at, uint32_t ret) {
            r[4] = r[19];
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(call.sp() + at);
            return call.callGuest(8, kGetPackFile, ret);
        };
        // The second model's attribute at sp + at (its byte 8 set, 9 cleared) and its pack read.
        const auto second = [&](uint32_t at, uint32_t ret) {
            r[2].ud[0] = 1;
            byte(call, call.sp() + at + 8) = 1;
            byte(call, call.sp() + at + 9) = 0;
            r[2].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(kChara2);
            r[5] = r[19];
            r[2].ud[0] = 0x1dc0000;
            r[6].ud[0] = sx(0x1dc3178);
            r[2].ud[0] = 0x1f00000;
            r[7].ud[0] = sx(kEffects);
            r[2].ud[0] = 0x1f00000;
            r[8].ud[0] = sx(kEffects);
            r[9] = {};
            return call.callGuest(8, 0x139820, ret); // CCharacter::LoadPackData
        };
        const auto secondAttr = [&](uint32_t at, uint32_t ret) {
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaHand(call.ram).rootFrame);
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = 1;
            r[7] = {};
            return call.callGuest(8, kSetAttr, ret);
        };
        const auto facing = [&] {
            f[12] = local(0xf0);
            f[13] = word(call, r[16].uw[0]);
            f[14] = word(call, r[20].uw[0]);
        };
        switch (call.from)
        {
        case 0x1dba408: goto attrMade;
        case 0x1dba434: goto copied;
        case 0x1dba444: goto keep;
        case 0x1dba458: goto drop1d;
        case 0x1dba46c: goto drop10;
        case 0x1dba480: goto dropped;
        case 0x1dba490: goto cleanedBuffer;
        case 0x1dba4a0: goto cleanedList;
        case 0x1dba4b8: goto charaInit;
        case 0x1dba4c4: goto anime;
        case 0x1dba4ec: goto animeInit;
        case 0x1dba518: goto animes;
        case 0x1dba54c: goto packed;
        case 0x1dba560: goto chara2Init;
        case 0x1dba578: goto xiaoAttr;
        case 0x1dba5b4: goto xiaoPacked;
        case 0x1dba5d0: goto xiaoSet;
        case 0x1dba5e8: goto rubyAttr;
        case 0x1dba624: goto rubyPacked;
        case 0x1dba640: goto rubySet;
        case 0x1dba65c: goto attrSet;
        case 0x1dba678: goto framePlaced;
        case 0x1dba69c: goto frameFaced;
        case 0x1dba6b0: goto charaPlaced;
        case 0x1dba6cc: goto charaFaced;
        case 0x1dba718: goto osmondTex;
        case 0x1dba744: goto osmondTexCopied;
        case 0x1dba770: goto osmondTexAlloc;
        case 0x1dba788: goto osmondDropped;
        case 0x1dba7a0: goto osmondLoaded;
        case 0x1dba7b8: goto osmondShot;
        case 0x1dba7e8: goto osmondShotCopied;
        case 0x1dba814: goto osmondDone;
        case 0x1dba838: goto rubyShot;
        case 0x1dba868: goto rubyShotCopied;
        case 0x1dba894: goto rubyDone;
        case 0x1dba8f4: goto weapon;
        case 0x1dba8fc: goto out;
        default: break;
        }
        call.open(0x1e0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[22] = r[9];
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kAttrCtor, 0x1dba408)) // CFrameAttr::CFrameAttr
            return;
    attrMade:
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0x8c) = 1;
        byte(call, call.sp() + 0x88) = 0;
        byte(call, call.sp() + 0x8b) = 0;
        if (r[20].ud[0] == 0)
        {
            r[2].ud[0] = sx(world().dunMainChara);
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
            if (call.callGuest(8, 0x121830, 0x1dba434)) // sceVu0CopyVector
                return;
        copied:
            r[4].ud[0] = sx(world().dunMainChara);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x128e30, 0x1dba444)) // CFrame::GetRotation
                return;
        }
    keep:
        if (drop(0x11, 0x1dba458))
            return;
    drop1d:
        if (drop(0x1d, 0x1dba46c))
            return;
    drop10:
        if (drop(0x10, 0x1dba480))
            return;
    dropped:
        textures();
        if (call.callGuest(8, kCleanBuffer, 0x1dba490)) // CTextureManager::CleanUpBuffer
            return;
    cleanedBuffer:
        textures();
        if (call.callGuest(8, kCleanList, 0x1dba4a0)) // CTextureManager::CleanUpTextureList
            return;
    cleanedList:
        r[1].ud[0] = 0x1f00000;
        charaModelBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kChara);
        if (call.callGuest(8, kCharaInit, 0x1dba4b8)) // CCharacter::Initialize
            return;
    charaInit:
        r[16] = {};
        goto animeTest;
    anime:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(0x1f05040);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1670d0, 0x1dba4ec)) // CTexAnimeData::Initialize
            return;
    animeInit:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    animeTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dba4c4))
                return;
            goto anime;
        }
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kChara);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(0x1f05040);
        r[6].ud[0] = 0x40;
        if (call.callGuest(8, 0x137ff0, 0x1dba518)) // CCharacter::InitializeTexAnime
            return;
    animes:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kChara);
        r[5] = r[19];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = sx(0x1dc3168);
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = sx(kEffects);
        r[8].ud[0] = 0x11;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = sx(kEffects);
        r[10] = {};
        if (call.callGuest(8, 0x139850, 0x1dba54c)) // CCharacter::LoadPackData2
            return;
    packed:
        world().dunPlayerChara = 0;
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kChara2);
        if (call.callGuest(8, kCharaInit, 0x1dba560))
            return;
    chara2Init:
        r[2].ud[0] = 1;
        if (r[21].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x100);
            if (call.callGuest(8, kAttrCtor, 0x1dba578))
                return;
        xiaoAttr:
            if (second(0x100, 0x1dba5b4))
                return;
        xiaoPacked:
            if (secondAttr(0x100, 0x1dba5d0))
                return;
        }
    xiaoSet:
        r[2].ud[0] = 3;
        if (r[21].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x160);
            if (call.callGuest(8, kAttrCtor, 0x1dba5e8))
                return;
        rubyAttr:
            if (second(0x160, 0x1dba624))
                return;
        rubyPacked:
            if (secondAttr(0x160, 0x1dba640))
                return;
        }
    rubySet:
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(word(call, kChara + 0xbc));
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, kSetAttr, 0x1dba65c)) // CFrame::SetAttr
            return;
    attrSet:
        if (r[20].ud[0] == 0)
        {
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(word(call, kChara + 0xbc));
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x127ee0, 0x1dba678)) // CFrame::SetPosition
                return;
        framePlaced:
            r[16].ud[0] = sx(call.sp() + 0xf4);
            r[20].ud[0] = sx(call.sp() + 0xf8);
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(word(call, kChara + 0xbc));
            facing();
            if (call.callGuest(8, 0x128dc0, 0x1dba69c)) // CFrame::SetRotation
                return;
        frameFaced:
            r[2].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(kChara);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x1390e0, 0x1dba6b0)) // CCharacter::SetPosition
                return;
        charaPlaced:
            r[2].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(kChara);
            facing();
            if (call.callGuest(8, 0x139150, 0x1dba6cc)) // CCharacter::SetRotation
                return;
        }
    charaFaced:
        r[1].ud[0] = 0x1ea0000;
        r[2].ud[0] = sx(word(call, kChara + 0xbc));
        world().dunMainChara = r[2].uw[0];
        r[2].ud[0] = 5;
        if (r[21].ud[0] == r[2].ud[0])
        {
            // Osmond's texture file: the texture entry (0x1DC2820) to sp + 0x1C0, the file copied into the allocator.
            r[2].ud[0] = sx(0x1dc2820);
            r[4].ud[0] = sx(call.sp() + 0x1c0);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
            sq(call.ram, r[4].uw[0], &r[3]);
            *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
            if (file(0x1dc3188, 0x1d8, 0x1dba718))
                return;
        osmondTex:
            next();
            r[16].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[6].ud[0] = sx(local(0x1d8));
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, kMemcpy, 0x1dba744))
                return;
        osmondTexCopied:
            if (alloc(0x1d8, 0x1dba770))
                return;
        osmondTexAlloc:
            local(0x1c0) = r[16].uw[0];
            if (drop(0x46, 0x1dba788))
                return;
        osmondDropped:
            textures();
            r[5].ud[0] = 0x46;
            r[6].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x1340c0, 0x1dba7a0)) // CTextureManager::LoadTextureBlockEX
                return;
        osmondLoaded:
            if (file(0x1dc3198, 0x1d8, 0x1dba7b8))
                return;
        osmondShot:
            next();
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            w.dunCharaShotData = r[3].uw[0];
            r[6].ud[0] = sx(local(0x1d8));
            r[4].ud[0] = sx(w.dunCharaShotData);
            r[5] = r[2];
            if (call.callGuest(8, kMemcpy, 0x1dba7e8))
                return;
        osmondShotCopied:
            if (alloc(0x1d8, 0x1dba814))
                return;
        }
    osmondDone:
        r[2].ud[0] = 3;
        if (r[21].ud[0] == r[2].ud[0])
        {
            if (file(0x1dc31a8, 0x1dc, 0x1dba838))
                return;
        rubyShot:
            next();
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            w.dunCharaShotData = r[3].uw[0];
            r[6].ud[0] = sx(local(0x1dc));
            r[4].ud[0] = sx(w.dunCharaShotData);
            r[5] = r[2];
            if (call.callGuest(8, kMemcpy, 0x1dba868))
                return;
        rubyShotCopied:
            if (alloc(0x1dc, 0x1dba894))
                return;
        }
    rubyDone:
        r[1].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(charaModelBuffer(call.ram).used);
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(charaModelBuffer(call.ram).base);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(0x33450 - r[4].uw[0]);
        r[1].ud[0] = 0x1f00000;
        weaponModelBuffer(call.ram).base = r[3].uw[0];
        weaponModelBuffer(call.ram).size = r[2].uw[0];
        weaponModelBuffer(call.ram).used = 0;
        r[4] = r[18];
        r[5] = r[17];
        r[6] = r[22];
        r[7] = r[21];
        r[8] = {};
        if (call.callGuest(8, 0x1db9840, 0x1dba8f4)) // LoadWeapon2
            return;
    weapon:
        if (call.callGuest(8, 0x1dac070, 0x1dba8fc)) // MemoryMapDump
            return;
    out:
        call.close(0x1e0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dba3c0, 0x1dba408, 0x1dba434, 0x1dba444, 0x1dba458, 0x1dba46c, 0x1dba480, 0x1dba490,
                       0x1dba4a0, 0x1dba4b8, 0x1dba4c4, 0x1dba4ec, 0x1dba518, 0x1dba54c, 0x1dba560, 0x1dba578,
                       0x1dba5b4, 0x1dba5d0, 0x1dba5e8, 0x1dba624, 0x1dba640, 0x1dba65c, 0x1dba678, 0x1dba69c,
                       0x1dba6b0, 0x1dba6cc, 0x1dba718, 0x1dba744, 0x1dba770, 0x1dba788, 0x1dba7a0, 0x1dba7b8,
                       0x1dba7e8, 0x1dba814, 0x1dba838, 0x1dba868, 0x1dba894, 0x1dba8f4, 0x1dba8fc);

    // void *Get_Main_EffectPtr(int, int): a character's effect by its kind.
    DC_OVERLAY_ROUTINE(dun, 0x1dba060, "Get_Main_EffectPtr__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1dba088: goto L1dba088;
        case 0x1dba098: goto L1dba098;
        case 0x1dba0a8: goto L1dba0a8;
        case 0x1dba0b8: goto L1dba0b8;
        case 0x1dba0ec: goto L1dba0ec;
        case 0x1dba0fc: goto L1dba0fc;
        default: break;
        }
        r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[3].ud[0] = 0x1dc3110;
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dba088: goto L1dba088;
                case 0x1dba098: goto L1dba098;
                case 0x1dba0a8: goto L1dba0a8;
                case 0x1dba0b8: goto L1dba0b8;
                case 0x1dba0ec: goto L1dba0ec;
                case 0x1dba0fc: goto L1dba0fc;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dba088:
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(myEffectEntryTbl(call.ram).chara0Effect);
            goto L1dba224;
        L1dba098:
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(myEffectEntryTbl(call.ram).chara1Effect);
            goto L1dba224;
        L1dba0a8:
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(myEffectEntryTbl(call.ram).chara2Effect);
            goto L1dba224;
        L1dba0b8:
            if (sd(r[5].ud[0]) < 0)
                goto L1dba0cc;
            r[1].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
            L1dba0cc:
                r[5] = {};
            }
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc21fc;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            goto L1dba224;
        L1dba0ec:
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(myEffectEntryTbl(call.ram).chara4Effect);
            goto L1dba224;
        L1dba0fc:
            r[3].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
            r[2].ud[0] = sx(r[3].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
            r[4] = {};
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).weaponEffectKind = 0;
            r[2].ud[0] = 0x16d;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 3;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
            }
            r[2].ud[0] = 0x170;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = {};
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = r[2].uw[0];
            }
            r[2].ud[0] = 0x171;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = {};
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = r[2].uw[0];
            }
            r[2].ud[0] = 0x172;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 4;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
            }
            r[2].ud[0] = 0x173;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = r[4].uw[0];
            }
            r[2].ud[0] = 0x174;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 5;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
            }
            r[2].ud[0] = 0x175;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 2;
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = r[2].uw[0];
            }
            r[2].ud[0] = 0x176;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 2;
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = r[2].uw[0];
            }
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc2214;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
        }
        else
        {
            r[2] = {};
        }
    L1dba224:
        return;
    }
    DC_OVERLAY_RESUMES(dun, 0x1dba060, 0x1dba088, 0x1dba098, 0x1dba0a8, 0x1dba0b8, 0x1dba0ec, 0x1dba0fc);

    // void SetWeaponColor(): the equipped weapon's colour set (its attribute).
    DC_OVERLAY_ROUTINE(dun, 0x1db9e00, "SetWeaponColor__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db9f78: goto L1db9f78;
        case 0x1db9fd8: goto L1db9fd8;
        case 0x1dba038: goto L1dba038;
        default: break;
        }
        call.open(0x30, saves);
        r[3].ud[0] = sx(w.nowWeaponHave);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[3].uw[0])));
        r[3].ud[0] = 5;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x40;
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorR2 = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorR = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorG2 = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorG = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorB2 = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorB = static_cast<uint8_t>(r[3].uw[0]);
            r[3].ud[0] = 6;
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowR2 = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowR = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowG2 = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowG = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowB2 = static_cast<uint8_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowB = static_cast<uint8_t>(r[3].uw[0]);
        }
        else
        {
            if (sd(r[6].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[6].uw[0] << 1);
                    r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc2812;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = byte(call, r[2].uw[0]);
                    r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                    r[17].ud[0] = r[7].ud[0] & 0xff;
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc2811;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = byte(call, r[2].uw[0]);
                    r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                    r[16].ud[0] = r[6].ud[0] & 0xff;
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc2810;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = byte(call, r[2].uw[0]);
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                    r[2].ud[0] = r[3].ud[0] & 0xff;
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).colorR2 = static_cast<uint8_t>(r[3].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).colorR = static_cast<uint8_t>(r[3].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).colorG2 = static_cast<uint8_t>(r[6].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).colorG = static_cast<uint8_t>(r[6].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).colorB2 = static_cast<uint8_t>(r[7].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).colorB = static_cast<uint8_t>(r[7].uw[0]);
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[2].uw[0] >> 1);
                        r[2].ud[0] = r[2].ud[0] & 0x1;
                        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                        f[0] = r[3].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fadd(call.ctx, f[1], f[1]);
                    }
                    r[2].ud[0] = 0x41200000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x111140, 0x1db9f78)) // fptoui
                        return;
                L1db9f78:
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).glowR2 = static_cast<uint8_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).glowR = static_cast<uint8_t>(r[2].uw[0]);
                    if (sd(r[16].ud[0]) >= 0)
                    {
                        f[0] = r[16].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[16].uw[0] >> 1);
                        r[2].ud[0] = r[16].ud[0] & 0x1;
                        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                        f[0] = r[3].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fadd(call.ctx, f[1], f[1]);
                    }
                    r[2].ud[0] = 0x41200000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x111140, 0x1db9fd8)) // fptoui
                        return;
                L1db9fd8:
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).glowG2 = static_cast<uint8_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).glowG = static_cast<uint8_t>(r[2].uw[0]);
                    if (sd(r[17].ud[0]) >= 0)
                    {
                        f[0] = r[17].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[17].uw[0] >> 1);
                        r[2].ud[0] = r[17].ud[0] & 0x1;
                        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                        f[0] = r[3].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fadd(call.ctx, f[1], f[1]);
                    }
                    r[2].ud[0] = 0x41200000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x111140, 0x1dba038)) // fptoui
                        return;
                L1dba038:
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).glowB2 = static_cast<uint8_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1e60000;
                    weaponFx(call.ram).glowB = static_cast<uint8_t>(r[2].uw[0]);
                }
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9e00, 0x1db9f78, 0x1db9fd8, 0x1dba038);
}
