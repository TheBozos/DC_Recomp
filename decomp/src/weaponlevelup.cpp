// The weapon level-up's frame (CWeaponLevelUp::Step): the effect shown when a weapon levels up, breaks, builds up, is
// recovered or cured, run by its state (this + 0x1314) through a jump table (0x29F500, 32 states). The music volume it
// lowers the jingle's sound to is native (world.h: menuBgmVolume, BattleMenuInit's); the object itself stays in guest
// RAM (its kind at + 0x1302, texture block at + 0x1304, the motion's model at + 0x120 with its virtual table at +
// 0x1C0, the weapon at + 0x12D4, the timer at + 0x1310).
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(*Ptr<uint16_t>{call.ram, a})));
        }
        void setHalf(const Call &call, uint32_t a, uint64_t v)
        {
            *Ptr<uint16_t>{call.ram, a} = static_cast<uint16_t>(v);
        }
    }

    // void CWeaponLevelUp::Step(): nothing for no kind (+ 0x1302 of -1); the motion's state (+ 0xD90, when a model is
    // set at + 0x1DC; 3: done). By state: 1 loads: the effect's background read (ReadBG, ReadBGSync) and the sound's
    // sync counted, the jingle (SetSnd with the music volume, a quarter, 7) unless the kind is 3 to 6 or 9; once both
    // are done, the kind's effect files (".img" and ".cfg" names from 0x295940 and 0x295920 by the kind's index in
    // 0x295908) read from the first background read, the texture block reloaded with the image, the model built after
    // the read (MenuCalcBufAlignment; 0x1DAA8D0's buffer of 0x9100 bytes; the model's virtual 0xC4 and 0xB4), its
    // place (0x295980's, or the object's + 0x1308 / + 0x130C for kinds 4 and 9), scale (1 or 2 for kinds 1 and 2, gp
    // - 0x7CEC's or 2.0) and motion (the level at + 0x12DC, 6, -1.0) set, the kind's sound (0x14 for 7, 8, 10 to 13;
    // 0x1C for 2, 0x15 when the weapon is the last; 0x19 for 0; 0x1A for 1), the four sound slots at 0x1DA2270 (and
    // the ten at 0x1DA22E0) cleared; then the next state. The other states wait on the motion: 2 counts to 140 then
    // jumps to 3; 3 and 5 count and on the motion's end stop (+ 0x1300 0) with the timer at 200 or 12; 4 counts and,
    // on the end, raises the level, restarts the motion and either clears the weapon (a default weapon's level back
    // to 0) or copies it from the list (WepDataListToHaveCopy); 6 raises the level, rebuilds the weapon
    // (SetWeaponBuildValue, its options, menuWeaponModelRead cleared), restarts the motion; 9 plays a sound while the
    // character's value (+ 0x410) is between 52 and gp - 0x7FC8's, then on the end stops, or goes on (Initialize)
    // while + 0x12E2 is under 400; 7, 8 and 11 stop on the end.
    DC_ROUTINE(0x237010, "Step__14CWeaponLevelUpFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kTextures = 0x1c75870, kStrcpy = 0x105568, kStrcat = 0x1052f0, kBuffer = 0x1daa8d0,
                           kFptodp = 0x111240;
        constexpr uint32_t kDone = 3, kMinusOne = 0xbf800000;
        uint32_t target = 0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto field = [&](uint32_t off) -> uint32_t & { return word(call, r[17].uw[0] + off); };
        const auto half = [&](uint32_t off) { return shalf(call, r[17].uw[0] + off); };
        // The model (this + 0x120)'s virtual call at slot.
        const auto virt = [&](uint32_t slot, uint32_t ret) {
            r[25].ud[0] = sx(field(0x1c0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + slot));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        // r[reg] against each value (r3 the last compared), true on a match.
        const auto among = [&](int reg, std::initializer_list<int32_t> values) {
            for (const int32_t v : values)
            {
                r[3].ud[0] = sx(static_cast<uint32_t>(v));
                if (r[reg].ud[0] == r[3].ud[0])
                    return true;
            }
            return false;
        };
        // The timer (+ 0x1310) counted on by 1.0.
        const auto count = [&] {
            f[1] = field(0x1310);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            field(0x1310) = f[0];
        };
        // The motion restarted: the level (+ 0x12DC), 6, -1.0.
        const auto motion = [&] {
            r[2].ud[0] = half(0x12dc);
            field(0xd88) = r[2].uw[0];
            r[2].ud[0] = 6;
            field(0xd84) = r[2].uw[0];
            r[2].ud[0] = sx(kMinusOne);
            field(0xd80) = r[2].uw[0];
        };
        // The next state.
        const auto advance = [&](int reg) {
            r[reg].ud[0] = half(0x1314);
            r[reg].ud[0] = sx(r[reg].uw[0] + 1);
            setHalf(call, r[17].uw[0] + 0x1314, r[reg].ud[0]);
        };
        // A table's quadwords (count of them) from r5 to r4.
        const auto quads = [&] {
            bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            return sd(r[3].ud[0]) > 0;
        };
        switch (call.from)
        {
        case 0x237080: goto out;
        case 0x237088: goto load;
        case 0x237090: goto read;
        case 0x23709c: goto synced;
        case 0x2370b0: goto soundSynced;
        case 0x237114: goto played;
        case 0x237130: goto copy1;
        case 0x2371b4: goto copy2;
        case 0x2371fc: goto image;
        case 0x237210: goto config;
        case 0x237224: goto imageNamed;
        case 0x237238: goto configNamed;
        case 0x237244: goto readFile;
        case 0x23725c: goto packed;
        case 0x237274: goto deleted;
        case 0x237284: goto cleaned;
        case 0x23729c: goto loaded;
        case 0x2372c0: goto aligned;
        case 0x2372d8: goto modelReset;
        case 0x237320: goto modelBuilt;
        case 0x237398: goto place;
        case 0x2373a8: goto placeSet;
        case 0x2373c0: goto placed;
        case 0x23740c: goto scale1;
        case 0x237440: goto scale2;
        case 0x237478: goto scaled;
        case 0x2374a4: goto started;
        case 0x237544: goto lastChecked;
        case 0x237574: goto sounded;
        case 0x237580: goto slot;
        case 0x2375e8: goto state2;
        case 0x23762c: goto state3;
        case 0x237664: goto state4;
        case 0x2376d0: goto defaultChecked;
        case 0x237708: goto cleared;
        case 0x23772c: goto out;
        case 0x237734: goto state5;
        case 0x23776c: goto state6;
        case 0x237794: goto built;
        case 0x2377bc: goto optionsSet;
        case 0x2377d4: goto optionsChecked;
        case 0x237818: goto printed;
        case 0x23782c: case 0x237844: case 0x2378fc: goto stopOnEnd;
        case 0x23785c: goto state9;
        case 0x23786c: goto value1;
        case 0x237880: goto above;
        case 0x237894: goto value2;
        case 0x2378a4: goto below;
        case 0x2378b8: goto state9End;
        case 0x2378f4: goto out;
        default: break;
        }
        call.open(0x150, saves);
        local(0) = f[20];
        r[17] = r[4];
        r[6].ud[0] = shalf(call, r[4].uw[0] + 0x1302);
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[3].ud[0])
            goto out;
        r[16] = {};
        r[3].ud[0] = sx(field(0x1dc));
        if (r[3].ud[0] != 0)
            r[16].ud[0] = sx(field(0xd90));
        r[7].ud[0] = half(0x1314);
        r[1].ud[0] = r[7].ud[0] < 0x20 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29f500);
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
            return;
        switch (target)
        {
        case 0x237080: goto out;
        case 0x237088: goto load;
        case 0x2375e8: goto state2;
        case 0x23762c: goto state3;
        case 0x237664: goto state4;
        case 0x237734: goto state5;
        case 0x23776c: goto state6;
        case 0x23782c: case 0x237844: case 0x2378fc: goto stopOnEnd;
        case 0x23785c: goto state9;
        case 0x2378b8: goto state9End;
        default: break;
        }
        call.callGuest(8, target, 0); // never: the table holds only these
        return;
    load:
        if (call.callGuest(8, 0x13ece0, 0x237090)) // ReadBG
            return;
    read:
        r[16] = {};
        if (call.callGuest(8, 0x13ee30, 0x23709c)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] == 0)
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        if (call.callGuest(8, 0x15b800, 0x2370b0)) // SndSPSeSyncBG
            return;
    soundSynced:
        if (r[2].ud[0] != 0)
            goto played;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[4].ud[0] = half(0x1302);
        if (among(4, {6, 3, 9, 4, 5}))
            goto played;
        r[5].ud[0] = sx(w.menuBgmVolume);
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 2));
        r[4] = r[17];
        r[7].ud[0] = 7;
        if (call.callGuest(8, 0x236eb0, 0x237114)) // CWeaponLevelUp::SetSnd
            return;
    played:
        r[3].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2958e0);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[3].ud[0] = 2;
    copy1:
        if (quads())
        {
            if (call.checkpoint(32, 0x237130))
                return;
            goto copy1;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = half(0x1304);
        local(0x54) = r[2].uw[0];
        r[2].ud[0] = half(0x1304);
        local(0x60) = r[2].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295908);
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0]};
        f[0] = word(call, r[2].uw[0] + 8);
        r[2].ud[0] = shalf(call, r[2].uw[0] + 0xc);
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[3].ud[0];
        word(call, r[4].uw[0] + 8) = f[0];
        setHalf(call, r[4].uw[0] + 0xc, r[2].ud[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295920);
        r[4].ud[0] = sx(call.sp() + 0x80);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
        f[2] = word(call, r[2].uw[0] + 0x10);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
        word(call, r[4].uw[0] + 0x10) = f[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x295940);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[3].ud[0] = 3;
    copy2:
        if (quads())
        {
            if (call.checkpoint(32, 0x2371b4))
                return;
            goto copy2;
        }
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[5].uw[0]};
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        r[2].ud[0] = half(0x1302);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x130}));
        r[16].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
        if (call.callGuest(8, kStrcpy, 0x2371fc))
            return;
    image:
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
        if (call.callGuest(8, kStrcpy, 0x237210))
            return;
    config:
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29f4a0); // ".img"
        if (call.callGuest(8, kStrcat, 0x237224))
            return;
    imageNamed:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29f4a8); // ".cfg"
        if (call.callGuest(8, kStrcat, 0x237238))
            return;
    configNamed:
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x237244)) // GetReadBGFile
            return;
    readFile:
        r[18] = r[2];
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0x14c);
        if (call.callGuest(8, 0x13f720, 0x23725c)) // GetPackFile
            return;
    packed:
        local(0x5c) = r[2].uw[0];
        r[5].ud[0] = half(0x1304);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133700, 0x237274)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x237284)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1340c0, 0x23729c)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        r[16].ud[0] = sx(word(call, r[18].uw[0] + 0x8c));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x90));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0x10);
        r[4] = r[18];
        if (call.callGuest(8, 0x22bc00, 0x2372c0)) // MenuCalcBufAlignment
            return;
    aligned:
        r[18] = r[2];
        r[4].ud[0] = sx(r[17].uw[0] + 0x120);
        if (virt(0xc4, 0x2372d8))
            return;
    modelReset:
        r[1].ud[0] = 0x1db0000;
        word(call, kBuffer) = r[18].uw[0];
        r[2].ud[0] = 0x9100;
        word(call, kBuffer + 0xc) = r[2].uw[0];
        word(call, kBuffer + 8) = 0;
        r[4].ud[0] = sx(r[17].uw[0] + 0x120);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x1db0000;
        r[7].ud[0] = sx(kBuffer);
        r[8].ud[0] = sx(kBuffer);
        if (virt(0xb4, 0x237320))
            return;
    modelBuilt:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, kBuffer + 8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, kBuffer));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        field(0x1328) = r[2].uw[0];
        advance(2);
        field(0x1310) = 0;
        r[2].ud[0] = 1;
        setHalf(call, r[17].uw[0] + 0x1300, 1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295980);
        r[3].ud[0] = sx(call.sp() + 0x120);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        r[2].ud[0] = half(0x1302);
        r[4].ud[0] = sx(r[2].uw[0] - 4);
        r[1].ud[0] = r[4].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto placeSet;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29f4d0);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
        switch (target)
        {
        case 0x237398: goto place;
        case 0x2373a8: goto placeSet;
        default: break;
        }
        call.callGuest(8, target, 0); // never: the table holds only these
        return;
    place:
        f[0] = field(0x1308);
        local(0x120) = f[0];
        f[0] = field(0x130c);
        local(0x124) = f[0];
    placeSet:
        r[4].ud[0] = sx(r[17].uw[0] + 0x120);
        r[5].ud[0] = sx(call.sp() + 0x120);
        if (virt(0x14, 0x2373c0))
            return;
    placed:
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = sx(0x295990);
        r[3].ud[0] = sx(call.sp() + 0x140);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
        f[0] = word(call, r[4].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        word(call, r[3].uw[0] + 8) = f[0];
        r[3].ud[0] = half(0x1302);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4] = {};
            goto scale2Test;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto scaleSet;
        r[3] = {};
        goto scale1Test;
    scale1:
        f[0] = word(call, call.gpRelative(-0x7cec));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x140) = f[0];
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    scale1Test:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23740c))
                return;
            goto scale1;
        }
        goto scaleSet;
    scale2:
        r[3].ud[0] = 0x40000000;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x140) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    scale2Test:
        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x237440))
                return;
            goto scale2;
        }
    scaleSet:
        r[4].ud[0] = sx(r[17].uw[0] + 0x120);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (virt(0x88, 0x237478))
            return;
    scaled:
        motion();
        r[4].ud[0] = sx(r[17].uw[0] + 0x120);
        if (virt(0x8, 0x2374a4))
            return;
    started:
        r[16].ud[0] = sx(0xffffffff);
        r[4].ud[0] = half(0x1302);
        if (among(4, {10, 7, 8, 13, 12, 11}))
        {
            r[16].ud[0] = 0x14;
            goto sound;
        }
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[16].ud[0] = 0x1c;
            r[4].ud[0] = half(0x12de);
            if (call.callGuest(8, 0x235210, 0x237544)) // IsLastWeapon
                return;
            goto lastChecked;
        }
        if (r[4].ud[0] == 0)
        {
            r[16].ud[0] = 0x19;
            goto sound;
        }
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            r[16].ud[0] = 0x1a;
        goto sound;
    lastChecked:
        if (r[2].ud[0] != 0)
            r[16].ud[0] = 0x15;
    sound:
        if (sd(r[16].ud[0]) >= 0)
        {
            r[4] = r[16];
            r[5].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x15b880, 0x237574)) // SndSPSePlay
                return;
        }
    sounded:
        r[6] = {};
        goto slotTest;
    slot:
        r[5].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(0x1da2270);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[5].uw[0];
        if (sd(r[6].ud[0]) < 0)
            goto slotNext;
        r[1].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto slotNext;
        r[4].ud[0] = sx(r[6].uw[0] << 3);
        r[3].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(0x1da22e0);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[5].uw[0];
        r[3].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(0x1da22e4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[5].uw[0];
    slotNext:
        r[6].ud[0] = sx(r[6].uw[0] + 1);
    slotTest:
        r[3].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x237580))
                return;
            goto slot;
        }
        goto out;
    state2:
        f[1] = field(0x1310);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        field(0x1310) = f[1];
        r[3].ud[0] = 0x430c0000; // 140.0
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto out;
        }
        r[3].ud[0] = 3;
        setHalf(call, r[17].uw[0] + 0x1314, 3);
        goto out;
    state3:
        count();
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[3].ud[0] = 0x43480000; // 200.0
        field(0x1310) = r[3].uw[0];
        setHalf(call, r[17].uw[0] + 0x1300, 0);
        goto out;
    state4:
        count();
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = half(0x12dc);
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        setHalf(call, r[17].uw[0] + 0x12dc, r[2].ud[0]);
        motion();
        advance(2);
        field(0x1310) = 0;
        r[16].ud[0] = 1;
        r[2].ud[0] = sx(field(0x12d4));
        r[4].ud[0] = shalf(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1f3dc0, 0x2376d0)) // IsDefaultWeapon
            return;
    defaultChecked:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[16] = {};
            r[2].ud[0] = sx(field(0x12d4));
            setHalf(call, r[2].uw[0] + 2, 0);
            r[2].ud[0] = 1;
            *Ptr<uint8_t>{call.ram, r[17].uw[0] + 0x12e1} = 1;
        }
        if (r[16].ud[0] == 0)
        {
            r[5].ud[0] = sx(field(0x12d4));
            r[4].ud[0] = shalf(call, r[5].uw[0]);
            if (call.callGuest(8, 0x232490, 0x23772c)) // WepDataListToHaveCopy
                return;
            goto out;
        }
        r[4].ud[0] = sx(field(0x12d4));
        r[5] = {};
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x103568, 0x237708)) // memset
            return;
    cleared:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(field(0x12d4));
        setHalf(call, r[3].uw[0], r[4].ud[0]);
        goto out;
    state5:
        count();
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[3].ud[0] = 0x41400000; // 12.0
        field(0x1310) = r[3].uw[0];
        setHalf(call, r[17].uw[0] + 0x1300, 0);
        goto out;
    state6:
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = half(0x12dc);
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        setHalf(call, r[17].uw[0] + 0x12dc, r[2].ud[0]);
        r[5].ud[0] = half(0x12de);
        r[4].ud[0] = sx(field(0x12d4));
        if (call.callGuest(8, 0x235320, 0x237794)) // SetWeaponBuildValue
            return;
    built:
        r[3].ud[0] = half(0x12de);
        r[2].ud[0] = sx(field(0x12d4));
        setHalf(call, r[2].uw[0], r[3].ud[0]);
        r[2].ud[0] = sx(field(0x12d4));
        setHalf(call, r[2].uw[0] + 2, 0);
        r[2].ud[0] = sx(field(0x12d4));
        setHalf(call, r[2].uw[0] + 0x14, 0);
        r[4].ud[0] = half(0x12de);
        if (call.callGuest(8, 0x20f7b0, 0x2377bc)) // DefaultWeaponOptionSet
            return;
    optionsSet:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
            goto optionsDone;
        r[4] = r[2];
        if (call.callGuest(8, 0x20f6e0, 0x2377d4)) // CheckWeaponOptionStatus
            return;
    optionsChecked:
        r[4].ud[0] = sx(field(0x12d4));
        r[3].ud[0] = shalf(call, r[4].uw[0] + 0xee);
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        setHalf(call, r[4].uw[0] + 0xee, r[2].ud[0]);
    optionsDone:
        world().menuWeaponModelRead = 0;
        r[2].ud[0] = 1;
        *Ptr<uint8_t>{call.ram, r[17].uw[0] + 0x12e0} = 1;
        motion();
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29f4b0); // "effect setmotion tuuka \n"
        if (call.callGuest(8, 0x104698, 0x237818)) // printf
            return;
    printed:
        advance(3);
        goto out;
    stopOnEnd:
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        setHalf(call, r[17].uw[0] + 0x1300, 0);
        goto out;
    state9:
        f[20] = field(0x410);
        f[12] = f[20];
        if (call.callGuest(8, kFptodp, 0x23786c))
            return;
    value1:
        r[3].ud[0] = 0x404a0000;
        r[5].ud[0] = r[3].ud[0] << 32; // 52.0
        r[4] = r[2];
        if (call.callGuest(8, 0x100160, 0x237880)) // _dpfgt
            return;
    above:
        if (r[2].ud[0] == 0)
            goto state9End;
        f[12] = f[20];
        if (call.callGuest(8, kFptodp, 0x237894))
            return;
    value2:
        r[5].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7fc8)};
        r[4] = r[2];
        if (call.callGuest(8, 0x100110, 0x2378a4)) // _dpflt
            return;
    below:
        if (r[2].ud[0] == 0)
            goto state9End;
        r[4].ud[0] = 0x13;
        if (call.callGuest(8, 0x22cef0, 0x2378b8)) // ComMenuSePlay
            return;
    state9End:
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[3].ud[0] = half(0x12e2);
        r[3].ud[0] = sd(r[3].ud[0]) < 400 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            setHalf(call, r[17].uw[0] + 0x1300, 0);
            goto out;
        }
        r[2].ud[0] = 1;
        setHalf(call, r[17].uw[0] + 0x1300, 1);
        r[4] = r[17];
        if (call.callGuest(8, 0x2361f0, 0x2378f4)) // CWeaponLevelUp::Initialize
            return;
    out:
        f[20] = local(0);
        call.close(0x150, saves);
    }
    DC_RESUMES(0x237010, 0x237080, 0x237088, 0x237090, 0x23709c, 0x2370b0, 0x237114, 0x237130, 0x2371b4, 0x2371fc,
               0x237210, 0x237224, 0x237238, 0x237244, 0x23725c, 0x237274, 0x237284, 0x23729c, 0x2372c0, 0x2372d8,
               0x237320, 0x237398, 0x2373a8, 0x2373c0, 0x23740c, 0x237440, 0x237478, 0x2374a4, 0x237544, 0x237574,
               0x237580, 0x2375e8, 0x23762c, 0x237664, 0x2376d0, 0x237708, 0x23772c, 0x237734, 0x23776c, 0x237794,
               0x2377bc, 0x2377d4, 0x237818, 0x23782c, 0x237844, 0x23785c, 0x23786c, 0x237880, 0x237894, 0x2378a4,
               0x2378b8, 0x2378f4, 0x2378fc);

    // void CWeaponLevelUp::Draw(): the level-up drawn.
    DC_ROUTINE(0x237930, "Draw__14CWeaponLevelUpFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {21, 0x70}, {20, 0x60}, {19, 0x50},
                                                                    {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x2379b4: goto L2379b4;
        case 0x2379dc: goto L2379dc;
        case 0x237a00: goto L237a00;
        case 0x237a18: goto L237a18;
        case 0x237a2c: goto L237a2c;
        case 0x237a40: goto L237a40;
        case 0x237a4c: goto L237a4c;
        case 0x237a78: goto L237a78;
        case 0x237a80: goto L237a80;
        case 0x237c54: goto L237c54;
        case 0x237a90: goto L237a90;
        case 0x237b3c: goto L237b3c;
        case 0x237b60: goto L237b60;
        case 0x237b90: goto L237b90;
        case 0x237ba0: goto L237ba0;
        case 0x237bd0: goto L237bd0;
        case 0x237bfc: goto L237bfc;
        case 0x237c0c: goto L237c0c;
        case 0x237c1c: goto L237c1c;
        case 0x237c44: goto L237c44;
        case 0x237b6c: goto L237b6c;
        case 0x237c60: goto L237c60;
        default: break;
        }
        call.open(0xb0, saves);
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x1314)));
        if (r[3].ud[0] == 0)
            goto L237c60;
        f[1] = word(call, r[19].uw[0] + 0x1310);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L237c60;
        }
        r[17].ud[0] = 0x80;
        r[2].ud[0] = 6;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2379a8;
        goto L237a00;
    L2379a8:
        r[4].ud[0] = sx(r[19].uw[0] + 0x120);
        if (call.callGuest(8, 0x1384e0, 0x2379b4)) // CCharacter::GetNowTime
            return;
    L2379b4:
        r[2].ud[0] = 0x43060000;
        f[1] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L237a00;
        }
        r[4].ud[0] = sx(w.menuTexBlock);
        if (call.callGuest(8, 0x22d0e0, 0x2379dc)) // MenuTextureReload
            return;
    L2379dc:
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0xfa)));
        r[4].ud[0] = 0x5a;
        r[5].ud[0] = 0x132;
        r[6].ud[0] = 0xd0;
        r[7] = {};
        r[8].ud[0] = 0x280;
        r[9] = r[17];
        if (call.callGuest(8, 0x22d5a0, 0x237a00)) // DrawIconParts
            return;
    L237a00:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x1dc));
        if (r[2].ud[0] == 0)
            goto L237a40;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x1304)));
        if (call.callGuest(8, 0x22d0e0, 0x237a18)) // MenuTextureReload
            return;
    L237a18:
        r[4].ud[0] = sx(r[19].uw[0] + 0x120);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0x1c0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x237a2c))
            return;
    L237a2c:
        r[4].ud[0] = sx(r[19].uw[0] + 0x120);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0x1c0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xac));
        if (call.callGuest(8, r[25].uw[0], 0x237a40))
            return;
    L237a40:
        r[4].ud[0] = sx(gpWord(call, -0x6b20));
        if (call.callGuest(8, 0x22d0e0, 0x237a4c)) // MenuTextureReload
            return;
    L237a4c:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x1314)));
        r[1].ud[0] = r[7].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L237c54;
        r[3].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29f580;
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        {
            const uint32_t target = r[3].uw[0];
            if (call.checkpoint(8, target))
                return;
            switch (target)
            {
            case 0x237a78: goto L237a78;
            case 0x237a80: goto L237a80;
            case 0x237c54: goto L237c54;
            default: break;
            }
            call.callGuest(8, target, 0);
            return;
        }
    L237a78:
        goto L237c60;
    L237a80:
        r[18] = {};
        r[16] = {};
        goto L237ac0;
    L237a90:
        r[6].ud[0] = sx(r[16].uw[0] << 1);
        r[8].ud[0] = sx(r[6].uw[0] + r[19].uw[0]);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[8].uw[0] + 0x12ec)));
        r[3].ud[0] = sd(r[7].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L237acc;
        r[6].ud[0] = sx(r[6].uw[0] + call.sp());
        half(call, r[6].uw[0] + 0x90) = static_cast<uint16_t>(r[7].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[8].uw[0] + 0x12f6)));
        half(call, r[6].uw[0] + 0xa0) = static_cast<uint16_t>(r[3].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L237ac0:
        r[3].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x237a90))
                return;
            goto L237a90;
        }
    L237acc:
        if (sd(r[18].ud[0]) <= 0)
            goto L237c60;
        f[0] = r[18].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7cf4);
        f[20] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x430c0000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fdiv(call.ctx, f[20], f[0]);
        f[2] = word(call, r[19].uw[0] + 0x1310);
        f[0] = bozo::fdiv(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[21] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L237b54;
        }
        f[12] = bozo::fsub(call.ctx, f[2], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x237b3c)) // fptosi
            return;
    L237b3c:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x80;
        r[17].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        if (sd(r[17].ud[0]) >= 0)
            goto L237b54;
        r[17] = {};
    L237b54:
        r[4].ud[0] = sx(w.menuTexBlock);
        if (call.callGuest(8, 0x22d0e0, 0x237b60)) // MenuTextureReload
            return;
    L237b60:
        r[16] = {};
        goto L237c48;
    L237b6c:
        f[0] = word(call, r[19].uw[0] + 0x1310);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[23] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x11d6b0, 0x237b90)) // cosf
            return;
    L237b90:
        f[24] = bozo::fmul(call.ctx, f[21], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x11d8a0, 0x237ba0)) // sinf
            return;
    L237ba0:
        f[23] = bozo::fmul(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x43a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[24]);
        r[2].ud[0] = 0x41400000;
        f[0] = r[2].uw[0];
        f[24] = bozo::fsub(call.ctx, f[1], f[0]);
        f[12] = f[24];
        if (call.callGuest(8, 0x1110b0, 0x237bd0)) // fptosi
            return;
    L237bd0:
        r[2].ud[0] = 0x43600000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[23]);
        r[2].ud[0] = 0x41400000;
        f[0] = r[2].uw[0];
        f[23] = bozo::fsub(call.ctx, f[1], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x237bfc)) // fptosi
            return;
    L237bfc:
        r[21].ud[0] = sx(r[16].uw[0] << 1);
        f[12] = f[24];
        if (call.callGuest(8, 0x1110b0, 0x237c0c)) // fptosi
            return;
    L237c0c:
        r[20] = r[2];
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x237c1c)) // fptosi
            return;
    L237c1c:
        r[3].ud[0] = sx(r[21].uw[0] + call.sp());
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x90)));
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xa0)));
        r[5] = r[20];
        r[6] = r[2];
        r[7] = {};
        r[8].ud[0] = 0x280;
        r[9] = r[17];
        if (call.callGuest(8, 0x22d5a0, 0x237c44)) // DrawIconParts
            return;
    L237c44:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L237c48:
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x237b6c))
                return;
            goto L237b6c;
        }
    L237c54:
        r[4] = r[19];
        if (call.callGuest(8, 0x237ca0, 0x237c60)) // CWeaponLevelUp::DrawMes
            return;
    L237c60:
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x237930, 0x2379b4, 0x2379dc, 0x237a00, 0x237a18, 0x237a2c, 0x237a40, 0x237a4c, 0x237a78, 0x237a80,
               0x237c54, 0x237a90, 0x237b3c, 0x237b60, 0x237b90, 0x237ba0, 0x237bd0, 0x237bfc, 0x237c0c, 0x237c1c,
               0x237c44, 0x237b6c, 0x237c60);

    namespace
    {
        // The game's CSaveData * (0x2A250C, .sdata; written by nothing, so it stays in guest RAM).
        constexpr int16_t kSaveData = -0x72e4;
    }

    // void CWeaponLevelUp::SetStatusBreak(WEAPON_HAVE *, CCharacter *, ...): a weapon's build-up: its values and
    // attachments carried over, its effect loaded.
    DC_ROUTINE(0x2368d0, "SetStatusBreak__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236910: goto L236910;
        case 0x23693c: goto L23693c;
        case 0x236958: goto L236958;
        case 0x2369dc: goto L2369dc;
        case 0x2369b4: goto L2369b4;
        case 0x236a28: goto L236a28;
        case 0x236a00: goto L236a00;
        case 0x236a74: goto L236a74;
        case 0x236a4c: goto L236a4c;
        case 0x236ab8: goto L236ab8;
        case 0x236b20: goto L236b20;
        case 0x236acc: goto L236acc;
        case 0x236b80: goto L236b80;
        case 0x236b90: goto L236b90;
        case 0x236ba4: goto L236ba4;
        case 0x236bb8: goto L236bb8;
        case 0x236bdc: goto L236bdc;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[16] = r[6];
        if (r[19].ud[0] != 0)
            goto L236918;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f3f8;
        if (call.callGuest(8, 0x104698, 0x236910)) // printf
            return;
    L236910:
        goto L236c04;
    L236918:
        half(call, r[20].uw[0] + 0x1304) = static_cast<uint16_t>(r[8].uw[0]);
        r[6].ud[0] = 1;
        half(call, r[20].uw[0] + 0x1302) = static_cast<uint16_t>(r[6].uw[0]);
        r[2].ud[0] = 4;
        half(call, r[20].uw[0] + 0x1314) = static_cast<uint16_t>(r[2].uw[0]);
        half(call, r[20].uw[0] + 0x12dc) = static_cast<uint16_t>(0);
        r[5] = r[7];
        if (call.callGuest(8, 0x236000, 0x23693c)) // CWeaponLevelUp::CMenuEffectDataLoad
            return;
    L23693c:
        word(call, r[20].uw[0] + 0x12d8) = r[16].uw[0];
        word(call, r[20].uw[0] + 0x12d4) = r[19].uw[0];
        r[4].ud[0] = sx(r[20].uw[0] + 0xf8);
        r[5] = {};
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x103568, 0x236958)) // memset
            return;
    L236958:
        r[2].ud[0] = 0x5a;
        half(call, r[20].uw[0] + 0xf8) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        half(call, r[20].uw[0] + 0xfa) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x2)));
        byte(call, r[20].uw[0] + 0xfe) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7618));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4)));
        half(call, call.sp() + 0x80) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
        half(call, call.sp() + 0x82) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        half(call, call.sp() + 0x84) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xa)));
        half(call, call.sp() + 0x86) = static_cast<uint16_t>(r[2].uw[0]);
        r[16] = {};
        goto L2369e8;
    L2369b4:
        r[17].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[17].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x80)));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f60);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x2369dc)) // fptosi
            return;
    L2369dc:
        r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        half(call, r[3].uw[0] + 0x100) = static_cast<uint16_t>(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L2369e8:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2369b4))
                return;
            goto L2369b4;
        }
        r[16] = {};
        goto L236a34;
    L236a00:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f60);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x236a28)) // fptosi
            return;
    L236a28:
        r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
        byte(call, r[3].uw[0] + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L236a34:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x236a00))
                return;
            goto L236a00;
        }
        r[16] = {};
        goto L236a80;
    L236a4c:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1c)));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f60);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x236a74)) // fptosi
            return;
    L236a74:
        r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
        byte(call, r[3].uw[0] + 0x10d) = static_cast<uint8_t>(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L236a80:
        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x236a4c))
                return;
            goto L236a4c;
        }
        r[17] = {};
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xee)));
        r[2].ud[0] = r[17].ud[0] | r[2].ud[0];
        r[17].ud[0] = r[2].ud[0] << 48;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = {};
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x103568, 0x236ab8)) // memset
            return;
    L236ab8:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0xfa)));
        half(call, call.sp() + 0x62) = static_cast<uint16_t>(r[2].uw[0]);
        r[16] = {};
        goto L236b60;
    L236acc:
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[18].ud[0] = sx(r[16].uw[0] << 5);
        r[2].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x28)));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L236b5c;
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xe8)));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L236b0c;
        r[2].ud[0] = 0x40000000;
        f[12] = r[2].uw[0];
    L236b0c:
        r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x235a10, 0x236b20)) // AttachMentValuePlus
            return;
    L236b20:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x28)));
        r[2].ud[0] = 0x5a;
        if (r[3].ud[0] != r[2].ud[0])
            goto L236b5c;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x2c)));
        if (r[3].ud[0] == 0)
            goto L236b5c;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L236b5c;
        r[2].ud[0] = r[17].ud[0] | r[3].ud[0];
        r[17].ud[0] = r[2].ud[0] << 48;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
    L236b5c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L236b60:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x236acc))
                return;
            goto L236acc;
        }
        r[4].ud[0] = sx(r[20].uw[0] + 0xf8);
        r[5].ud[0] = sx(call.sp() + 0x60);
        f[12] = gpWord(call, -0x7f60);
        if (call.callGuest(8, 0x235a10, 0x236b80)) // AttachMentValuePlus
            return;
    L236b80:
        r[4].ud[0] = r[17].ud[0] << 48;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
        if (call.callGuest(8, 0x20f6e0, 0x236b90)) // CheckWeaponOptionStatus
            return;
    L236b90:
        r[17].ud[0] = r[2].ud[0] << 48;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x236ba4)) // CSaveData::GetDngStatus
            return;
    L236ba4:
        r[16] = r[2];
        r[4].ud[0] = 0x5a;
        r[5].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x2315c0, 0x236bb8)) // GetBoardSpace
            return;
    L236bb8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x504);
        r[16].ud[0] = sx(r[16].uw[0] + 0x7ff8);
        r[19].ud[0] = sx(r[2].uw[0] << 5);
        r[18].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
        r[4] = r[18];
        r[5].ud[0] = sx(r[20].uw[0] + 0xf8);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x236bdc)) // memcpy
            return;
    L236bdc:
        r[3].ud[0] = 0x5a;
        half(call, r[18].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x2)));
        r[4] = r[18];
        byte(call, r[4].uw[0] + 0x6) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x12d4));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        half(call, r[4].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[17].uw[0]);
    L236c04:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x2368d0, 0x236910, 0x23693c, 0x236958, 0x2369dc, 0x2369b4, 0x236a28, 0x236a00, 0x236a74, 0x236a4c,
               0x236ab8, 0x236b20, 0x236acc, 0x236b80, 0x236b90, 0x236ba4, 0x236bb8, 0x236bdc);
}
