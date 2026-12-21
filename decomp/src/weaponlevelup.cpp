// The weapon level-up's frame (CWeaponLevelUp::Step): the effect shown when a weapon levels up, breaks, builds up, is
// recovered or cured, run by its state (this + 0x1314) through a jump table (0x29F500, 32 states). The music volume it
// lowers the jingle's sound to is native (world.h: menuBgmVolume, BattleMenuInit's); the object itself stays in guest
// RAM (its kind at + 0x1302, texture block at + 0x1304, the motion's model at + 0x120 with its virtual table at +
// 0x1C0, the weapon at + 0x12D4, the timer at + 0x1310).
#include "dc/decomp/ps2float.h"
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
        // The model (this + 0x120)'s virtual call at slot.
        const auto virt = [&](uint32_t slot, uint32_t ret) {
            r[25].ud[0] = sx(DC_FIELD(CWeaponLevelUp, model.vtable, call.ram, r[17].uw[0]));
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
            f[1] = DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = bozo::fadd(call.ctx, f[1], r[3].uw[0]);
            DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]) = f[0];
        };
        // The motion restarted: the level (+ 0x12DC), 6, -1.0.
        const auto motion = [&] {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[17].uw[0])));
            DC_FIELD(CWeaponLevelUp, model.motionNo, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CWeaponLevelUp, model.motionFlags, call.ram, r[17].uw[0]) = 6u;
            r[2].ud[0] = sx(kMinusOne);
            DC_FIELD(CWeaponLevelUp, model.motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
        };
        // The next state.
        const auto advance = [&](int reg) {
            r[reg].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[17].uw[0])));
            r[reg].ud[0] = sx(r[reg].uw[0] + 1);
            setHalf(call, r[17].uw[0] + 0x1314, r[reg].ud[0]);
        };
        // A table's quadwords (count of them) from r5 to r4.
        const auto quads = [&] {
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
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
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[4].uw[0]))));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[3].ud[0])
            goto out;
        r[16] = {};
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, model.rootFrame, call.ram, r[17].uw[0]));
        if (r[3].ud[0] != 0)
            r[16].ud[0] = sx(DC_FIELD(CWeaponLevelUp, model.motionState, call.ram, r[17].uw[0]));
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[17].uw[0])));
        r[1].ud[0] = r[7].ud[0] < 0x20 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29f500);
        r[3].ud[0] = sx(word(call, (r[7].uw[0] << 2) + r[6].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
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
        call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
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
        if (r[2].ud[0] == 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
            if (!(among(4, {6, 3, 9, 4, 5})))
            {
                r[5].ud[0] = sx(w.menuBgmVolume);
                r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 2));
                r[4] = r[17];
                r[7].ud[0] = 7;
                if (call.callGuest(8, 0x236eb0, 0x237114)) // CWeaponLevelUp::SetSnd
                    return;
            }
        }
    played:
        r[3].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2958e0);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[3].ud[0] = 2;
        for (;;)
        {
        copy1:
            if (!quads())
                break;
            if (call.checkpoint(32, 0x237130))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[17].uw[0])));
        local(0x54) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[17].uw[0])));
        local(0x60) = r[2].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295908);
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0]};
        f[0] = word(call, r[2].uw[0] + 8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc)));
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[3].ud[0];
        word(call, r[4].uw[0] + 8) = f[0];
        setHalf(call, r[4].uw[0] + 0xc, r[2].ud[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295920);
        r[4].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[3]);
        f[2] = word(call, r[2].uw[0] + 0x10);
        sq(call.ram, r[4].uw[0], &r[3]);
        DC_MEMBER(WeaponLevelUpStepFrame, cfgNames[4], call.ram, r[4].uw[0] + 0x10) = f[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x295940);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[3].ud[0] = 3;
        for (;;)
        {
        copy2:
            if (!quads())
                break;
            if (call.checkpoint(32, 0x2371b4))
                return;
        }
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[5].uw[0]};
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x130}));
        r[16].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(DC_ELEMENT(WeaponLevelUpStepFrame, imgNames, call.ram, r[2].uw[0] + 0xa0));
        if (call.callGuest(8, kStrcpy, 0x2371fc))
            return;
    image:
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(DC_ELEMENT(WeaponLevelUpStepFrame, cfgNames, call.ram, r[2].uw[0] + 0x80));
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
        r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0x14c);
        if (call.callGuest(8, 0x13f720, 0x23725c)) // GetPackFile
            return;
    packed:
        local(0x5c) = r[2].uw[0];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[17].uw[0])));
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
        r[16].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[16].uw[0] + (static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ReadBGRequest, size, call.ram, r[18].uw[0])) >> 4) << 4));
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
        menuEffectCashBuffer(call.ram).base = r[18].uw[0];
        menuEffectCashBuffer(call.ram).size = 0x9100;
        menuEffectCashBuffer(call.ram).used = 0;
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
        r[3].ud[0] = sx(menuEffectCashBuffer(call.ram).used << 4);
        r[2].ud[0] = sx(menuEffectCashBuffer(call.ram).base + r[3].uw[0]);
        DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[17].uw[0]) = r[2].uw[0];
        advance(2);
        DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]) = 0;
        r[2].ud[0] = 1;
        setHalf(call, r[17].uw[0] + 0x1300, 1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295980);
        r[3].ud[0] = sx(call.sp() + 0x120);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
        r[4].ud[0] = sx(r[2].uw[0] - 4);
        r[1].ud[0] = r[4].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29f4d0);
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            switch (target)
            {
            case 0x237398: goto place;
            case 0x2373a8: goto placeSet;
            default: break;
            }
            call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
            return;
        place:
            f[0] = DC_FIELD(CWeaponLevelUp, cureX, call.ram, r[17].uw[0]);
            local(0x120) = f[0];
            f[0] = DC_FIELD(CWeaponLevelUp, cureY, call.ram, r[17].uw[0]);
            local(0x124) = f[0];
        }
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
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4] = {};
            goto scale2Test;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[3] = {};
            goto scale1Test;
            for (;;)
            {
            scale1:
                f[0] = word(call, call.gpRelative(-0x7cec));
                r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
                DC_ELEMENT(WeaponLevelUpStepFrame, scale, call.ram, r[2].uw[0] + 0x140) = f[0];
                r[3].ud[0] = sx(r[3].uw[0] + 1);
            scale1Test:
                r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x23740c))
                    return;
            }
            goto scaleSet;
            for (;;)
            {
            scale2:
                r[3].ud[0] = 0x40000000;
                r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                DC_ELEMENT(WeaponLevelUpStepFrame, scale, call.ram, r[2].uw[0] + 0x140) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            scale2Test:
                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x237440))
                    return;
            }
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
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
        if (among(4, {10, 7, 8, 13, 12, 11}))
        {
            r[16].ud[0] = 0x14;
        }
        else
        {
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[16].ud[0] = 0x1c;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[17].uw[0])));
                if (call.callGuest(8, 0x235210, 0x237544)) // IsLastWeapon
                    return;
            }
            else
            {
                if (r[4].ud[0] == 0)
                {
                    r[16].ud[0] = 0x19;
                    goto sound;
                }
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                    r[16].ud[0] = 0x1a;
                goto sound;
            }
        lastChecked:
            if (r[2].ud[0] != 0)
                r[16].ud[0] = 0x15;
        }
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
        for (;;)
        {
        slot:
            r[5].ud[0] = sx(0xffffffff);
            r[4].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(0x1da2270u + r[4].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[3].uw[0]) = r[5].uw[0];
            if (sd(r[6].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[6].uw[0] << 3);
                    r[3].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(0x1da22e0u + r[4].uw[0]);
                    DC_MEMBER(MesLinePos, x, call.ram, r[3].uw[0]) = r[5].uw[0];
                    r[3].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(0x1da22e4u + r[4].uw[0]);
                    DC_MEMBER(MesLinePos, y, call.ram, r[3].uw[0]) = r[5].uw[0];
                }
            }
            r[6].ud[0] = sx(r[6].uw[0] + 1);
        slotTest:
            r[3].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x237580))
                return;
        }
        goto out;
    state2:
        f[1] = DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[1], 0x3f800000u);
        DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]) = f[1];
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
        DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]) = r[3].uw[0];
        setHalf(call, r[17].uw[0] + 0x1300, 0);
        goto out;
    state4:
        count();
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        setHalf(call, r[17].uw[0] + 0x12dc, r[2].ud[0]);
        motion();
        advance(2);
        DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]) = 0;
        r[16].ud[0] = 1;
        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x1f3dc0, 0x2376d0)) // IsDefaultWeapon
            return;
    defaultChecked:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[16] = {};
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
            setHalf(call, r[2].uw[0] + 2, 0);
            r[2].ud[0] = 1;
            DC_FIELD(CWeaponLevelUp, byte12E1, call.ram, r[17].uw[0]) = 1;
        }
        if (r[16].ud[0] == 0)
        {
            r[5].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[5].uw[0])));
            if (call.callGuest(8, 0x232490, 0x23772c)) // WepDataListToHaveCopy
                return;
            goto out;
        }
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        r[5] = {};
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x103568, 0x237708)) // memset
            return;
    cleared:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        setHalf(call, r[3].uw[0], r[4].ud[0]);
        goto out;
    state5:
        count();
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[3].ud[0] = 0x41400000; // 12.0
        DC_FIELD(CWeaponLevelUp, timer, call.ram, r[17].uw[0]) = r[3].uw[0];
        setHalf(call, r[17].uw[0] + 0x1300, 0);
        goto out;
    state6:
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        setHalf(call, r[17].uw[0] + 0x12dc, r[2].ud[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[17].uw[0])));
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        if (call.callGuest(8, 0x235320, 0x237794)) // SetWeaponBuildValue
            return;
    built:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[17].uw[0])));
        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        setHalf(call, r[2].uw[0], r[3].ud[0]);
        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        setHalf(call, r[2].uw[0] + 2, 0);
        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
        setHalf(call, r[2].uw[0] + 0x14, 0);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[17].uw[0])));
        if (call.callGuest(8, 0x20f7b0, 0x2377bc)) // DefaultWeaponOptionSet
            return;
    optionsSet:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x20f6e0, 0x2377d4)) // CheckWeaponOptionStatus
                return;
        optionsChecked:
            r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[4].uw[0])));
            r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
            setHalf(call, r[4].uw[0] + 0xee, r[2].ud[0]);
        }
        world().menuWeaponModelRead = 0;
        r[2].ud[0] = 1;
        DC_FIELD(CWeaponLevelUp, byte12E0, call.ram, r[17].uw[0]) = 1;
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
        f[20] = DC_FIELD(CWeaponLevelUp, model.motionFrame, call.ram, r[17].uw[0]);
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
        if (r[2].ud[0] != 0)
        {
            f[12] = f[20];
            if (call.callGuest(8, kFptodp, 0x237894))
                return;
        value2:
            r[5].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7fc8)};
            r[4] = r[2];
            if (call.callGuest(8, 0x100110, 0x2378a4)) // _dpflt
                return;
        below:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 0x13;
                if (call.callGuest(8, 0x22cef0, 0x2378b8)) // ComMenuSePlay
                    return;
            }
        }
    state9End:
        r[3].ud[0] = kDone;
        if (r[16].ud[0] != r[3].ud[0])
            goto out;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[17].uw[0])));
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
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[4].uw[0])));
        if (r[3].ud[0] != 0)
        {
            f[1] = DC_FIELD(CWeaponLevelUp, timer, call.ram, r[19].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L237c60;
            }
            r[17].ud[0] = 0x80;
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
            }
            else
            {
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
                r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, breakRecord.weaponId, call.ram, r[19].uw[0])));
                r[4].ud[0] = 0x5a;
                r[5].ud[0] = 0x132;
                r[6].ud[0] = 0xd0;
                r[7] = {};
                r[8].ud[0] = 0x280;
                r[9] = r[17];
                if (call.callGuest(8, 0x22d5a0, 0x237a00)) // DrawIconParts
                    return;
            }
        L237a00:
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, model.rootFrame, call.ram, r[19].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[19].uw[0])));
                if (call.callGuest(8, 0x22d0e0, 0x237a18)) // MenuTextureReload
                    return;
            L237a18:
                r[4].ud[0] = sx(r[19].uw[0] + 0x120);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CWeaponLevelUp, model.vtable, call.ram, r[19].uw[0]) + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x237a2c))
                    return;
            L237a2c:
                r[4].ud[0] = sx(r[19].uw[0] + 0x120);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_FIELD(CWeaponLevelUp, model.vtable, call.ram, r[19].uw[0]) + 0xac));
                if (call.callGuest(8, r[25].uw[0], 0x237a40))
                    return;
            }
        L237a40:
            r[4].ud[0] = sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x22d0e0, 0x237a4c)) // MenuTextureReload
                return;
        L237a4c:
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[19].uw[0])));
            r[1].ud[0] = r[7].ud[0] < 0xa ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L237c54;
            r[3].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x29f580;
            r[3].ud[0] = sx(word(call, (r[7].uw[0] << 2) + r[6].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x237a78: goto L237a78;
                case 0x237a80: goto L237a80;
                case 0x237c54: goto L237c54;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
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
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CWeaponLevelUp, attachItems, call.ram, r[8].uw[0] + 0x12ec)));
            r[3].ud[0] = sd(r[7].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[6].ud[0] = sx(r[6].uw[0] + call.sp());
                DC_ELEMENT(WeaponLevelUpDrawFrame, iconItems, call.ram, r[6].uw[0] + 0x90) = static_cast<uint16_t>(r[7].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CWeaponLevelUp, attachValues, call.ram, r[8].uw[0] + 0x12f6)));
                DC_ELEMENT(WeaponLevelUpDrawFrame, iconValues, call.ram, r[6].uw[0] + 0xa0) = static_cast<uint16_t>(r[3].uw[0]);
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
            }
            if (sd(r[18].ud[0]) > 0)
            {
                f[20] = bozo::fdiv(call.ctx, gpWord(call, -0x7cf4), bozo::ps2f::fromInt(r[18].uw[0]));
                f[0] = 0x430c0000;
                f[22] = bozo::fdiv(call.ctx, f[20], f[0]);
                f[2] = DC_FIELD(CWeaponLevelUp, timer, call.ram, r[19].uw[0]);
                f[1] = 0x43000000;
                f[21] = bozo::fsub(call.ctx, f[1], bozo::fmul(call.ctx, f[1], bozo::fdiv(call.ctx, f[2], f[0])));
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
                if (sd(r[17].ud[0]) < 0)
                {
                    r[17] = {};
                }
            L237b54:
                r[4].ud[0] = sx(w.menuTexBlock);
                if (call.callGuest(8, 0x22d0e0, 0x237b60)) // MenuTextureReload
                    return;
            L237b60:
                r[16] = {};
                goto L237c48;
                for (;;)
                {
                L237b6c:
                    f[0] = DC_FIELD(CWeaponLevelUp, timer, call.ram, r[19].uw[0]);
                    call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
                    f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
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
                    f[1] = bozo::fadd(call.ctx, 0x43a00000u, f[24]);
                    r[2].ud[0] = 0x41400000;
                    f[0] = r[2].uw[0];
                    f[24] = bozo::fsub(call.ctx, f[1], f[0]);
                    f[12] = f[24];
                    if (call.callGuest(8, 0x1110b0, 0x237bd0)) // fptosi
                        return;
                L237bd0:
                    f[1] = bozo::fadd(call.ctx, 0x43600000u, f[23]);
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
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponLevelUpDrawFrame, iconItems, call.ram, r[3].uw[0] + 0x90)));
                    r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(WeaponLevelUpDrawFrame, iconValues, call.ram, r[3].uw[0] + 0xa0)));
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
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x237b6c))
                        return;
                }
            L237c54:
                r[4] = r[19];
                if (call.callGuest(8, 0x237ca0, 0x237c60)) // CWeaponLevelUp::DrawMes
                    return;
            }
        }
    L237c60:
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x237930, 0x2379b4, 0x2379dc, 0x237a00, 0x237a18, 0x237a2c, 0x237a40, 0x237a4c, 0x237a78, 0x237a80,
               0x237c54, 0x237a90, 0x237b3c, 0x237b60, 0x237b90, 0x237ba0, 0x237bd0, 0x237bfc, 0x237c0c, 0x237c1c,
               0x237c44, 0x237b6c, 0x237c60);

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
        if (r[19].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f3f8;
            if (call.callGuest(8, 0x104698, 0x236910)) // printf
                return;
        L236910:
        }
        else
        {
            DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[8].uw[0]);
            r[6].ud[0] = 1;
            DC_FIELD(CWeaponLevelUp, kind, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            r[2].ud[0] = 4;
            DC_FIELD(CWeaponLevelUp, scene, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0);
            r[5] = r[7];
            if (call.callGuest(8, 0x236000, 0x23693c)) // CWeaponLevelUp::CMenuEffectDataLoad
                return;
        L23693c:
            DC_FIELD(CWeaponLevelUp, word12D8, call.ram, r[20].uw[0]) = r[16].uw[0];
            DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]) = r[19].uw[0];
            r[4].ud[0] = sx(r[20].uw[0] + 0xf8);
            r[5] = {};
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x103568, 0x236958)) // memset
                return;
        L236958:
            DC_FIELD(CWeaponLevelUp, breakRecord.itemId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0x5a);
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
            DC_FIELD(CWeaponLevelUp, breakRecord.weaponId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(static_cast<uint8_t>(DC_FIELD(WeaponHave, level, call.ram, r[2].uw[0]))));
            DC_FIELD(CWeaponLevelUp, breakRecord.weaponLevel, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            dword(call, call.sp() + 0x80) = dword(call, call.gpRelative(-0x7618));
            r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[3].uw[0])));
            DC_MEMBER(SetStatusBreakFrame, stats[0], call.ram, call.sp() + 0x80) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[3].uw[0])));
            DC_MEMBER(SetStatusBreakFrame, stats[1], call.ram, call.sp() + 0x82) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[3].uw[0])));
            DC_MEMBER(SetStatusBreakFrame, stats[2], call.ram, call.sp() + 0x84) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[3].uw[0])));
            DC_MEMBER(SetStatusBreakFrame, stats[3], call.ram, call.sp() + 0x86) = static_cast<uint16_t>(r[2].uw[0]);
            r[16] = {};
            goto L2369e8;
            for (;;)
            {
            L2369b4:
                r[17].ud[0] = sx(r[16].uw[0] << 1);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(SetStatusBreakFrame, stats, call.ram, (r[17].uw[0] + call.sp()) + 0x80)));
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = gpWord(call, -0x7f60);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x2369dc)) // fptosi
                    return;
            L2369dc:
                r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                DC_ELEMENT(AttachList, values, call.ram, r[3].uw[0] + 0x100) = static_cast<uint16_t>(r[2].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L2369e8:
                r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x2369b4))
                    return;
            }
            r[16] = {};
            goto L236a34;
            for (;;)
            {
            L236a00:
                r[2].ud[0] = sx(r[16].uw[0] + DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, r[2].uw[0] + 0x17)));
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = gpWord(call, -0x7f60);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x236a28)) // fptosi
                    return;
            L236a28:
                r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                DC_ELEMENT(AttachList, elements, call.ram, r[3].uw[0] + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L236a34:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x236a00))
                    return;
            }
            r[16] = {};
            goto L236a80;
            for (;;)
            {
            L236a4c:
                r[2].ud[0] = sx(r[16].uw[0] + DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, vsValues, call.ram, r[2].uw[0] + 0x1c)));
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = gpWord(call, -0x7f60);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x236a74)) // fptosi
                    return;
            L236a74:
                r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                DC_ELEMENT(AttachList, vsValues, call.ram, r[3].uw[0] + 0x10d) = static_cast<uint8_t>(r[2].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L236a80:
                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x236a4c))
                    return;
            }
            r[17] = {};
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[2].ud[0] = r[17].ud[0] | static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
            r[17].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = {};
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x103568, 0x236ab8)) // memset
                return;
        L236ab8:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, breakRecord.weaponId, call.ram, r[20].uw[0])));
            DC_MEMBER(AttachList, weaponId, call.ram, call.sp() + 0x62) = static_cast<uint16_t>(r[2].uw[0]);
            r[16] = {};
            goto L236b60;
            for (;;)
            {
            L236acc:
                r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
                r[18].ud[0] = sx(r[16].uw[0] << 5);
                r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, (r[18].uw[0] + r[3].uw[0]) + 0x28)))) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    f[12] = 0x3f800000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, attachBytes, call.ram, (r[16].uw[0] + r[3].uw[0]) + 0xe8)));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 0x40000000;
                        f[12] = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x28);
                    if (call.callGuest(8, 0x235a10, 0x236b20)) // AttachMentValuePlus
                        return;
                L236b20:
                    r[4].ud[0] = sx(r[18].uw[0] + DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, attach[0].itemId, call.ram, r[4].uw[0] + 0x28)));
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, attach[0].statusFlags, call.ram, r[4].uw[0] + 0x2c)));
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = r[17].ud[0] | r[3].ud[0];
                                r[17].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
                            }
                        }
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L236b60:
                r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x236acc))
                    return;
            }
            r[4].ud[0] = sx(r[20].uw[0] + 0xf8);
            r[5].ud[0] = sx(call.sp() + 0x60);
            f[12] = gpWord(call, -0x7f60);
            if (call.callGuest(8, 0x235a10, 0x236b80)) // AttachMentValuePlus
                return;
        L236b80:
            r[4].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0] << 48) >> 48);
            if (call.callGuest(8, 0x20f6e0, 0x236b90)) // CheckWeaponOptionStatus
                return;
        L236b90:
            r[17].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x236ba4)) // CSaveData::GetDngStatus
                return;
        L236ba4:
            r[16] = r[2];
            r[4].ud[0] = 0x5a;
            r[5].ud[0] = sx(call.sp() + 0x8c);
            if (call.callGuest(8, 0x2315c0, 0x236bb8)) // GetBoardSpace
                return;
        L236bb8:
            r[16].ud[0] = sx((r[16].uw[0] + 0x504) + 0x7ff8);
            r[19].ud[0] = sx(r[2].uw[0] << 5);
            r[18].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
            r[4] = r[18];
            r[5].ud[0] = sx(r[20].uw[0] + 0xf8);
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x1033b0, 0x236bdc)) // memcpy
                return;
        L236bdc:
            DC_MEMBER(AttachList, itemId, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0x5a);
            r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(static_cast<uint8_t>(DC_FIELD(WeaponHave, level, call.ram, r[3].uw[0]))));
            r[4] = r[18];
            DC_MEMBER(AttachList, weaponLevel, call.ram, r[4].uw[0] + 0x6) = static_cast<uint8_t>(r[3].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[3].uw[0])));
            DC_MEMBER(AttachList, weaponId, call.ram, r[4].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
            DC_MEMBER(AttachList, statusFlags, call.ram, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[17].uw[0]);
        }
        call.close(0x90, saves);
    }
    DC_RESUMES(0x2368d0, 0x236910, 0x23693c, 0x236958, 0x2369dc, 0x2369b4, 0x236a28, 0x236a00, 0x236a74, 0x236a4c,
               0x236ab8, 0x236b20, 0x236acc, 0x236b80, 0x236b90, 0x236ba4, 0x236bb8, 0x236bdc);

    // CWeaponLevelUp::CMenuEffectDataLoad(i *): it calls MenuCalcBufAlignment, IsLastWeapon, printf, strcat,
    // StartReadBG, LoadFileBG, SndSPSeLoadBG, ReadBG.
    DC_ROUTINE(0x236000, "CMenuEffectDataLoad__14CWeaponLevelUpFP1i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x236030: goto L236030;
        case 0x236060: goto L236060;
        case 0x2360f0: goto L2360f0;
        case 0x23610c: goto L23610c;
        case 0x236124: goto L236124;
        case 0x23612c: goto L23612c;
        case 0x236140: goto L236140;
        case 0x236174: goto L236174;
        case 0x23618c: goto L23618c;
        case 0x2361a0: goto L2361a0;
        case 0x2361c4: goto L2361c4;
        default: break;
        }
        call.open(0xf0, saves);
        r[19] = r[4];
        r[18] = r[6];
        DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[4].uw[0]));
        if (call.callGuest(8, 0x22bc00, 0x236030)) // MenuCalcBufAlignment
            return;
    L236030:
        DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x295850;
        r[4].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[3]);
        f[2] = levelUpEffectFiles(call.ram).fileName4;
        sq(call.ram, r[4].uw[0], &r[3]);
        word(call, r[4].uw[0] + 0x10) = f[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x295870;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[3].ud[0] = 4;
        for (;;)
        {
        L236060:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x236060))
                return;
        }
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = sx(call.sp() + 0xd8);
        r[3].ud[0] = dword(call, 0x2958b0u);
        f[0] = levelUpEffectFileNo(call.ram).fileNo8To11;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(levelUpEffectFileNo(call.ram).fileNo12To13));
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2958c0;
        r[5].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[2].uw[0], &r[4]);
        r[3].ud[0] = levelUpEffectSeNo(call.ram).seNo8To11;
        f[2] = levelUpEffectSeNo(call.ram).seNo12To13;
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[5].uw[0] + 0x18) = f[2];
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CMenuEffectDataLoadFrame, fileNos, call.ram, (r[18].uw[0] + call.sp()) + 0xd8)));
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CMenuEffectDataLoadFrame, seNos, call.ram, ((r[18].uw[0] << 1) + call.sp()) + 0xb0)));
        r[2].ud[0] = 2;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[19].uw[0])));
            if (call.callGuest(8, 0x235210, 0x2360f0)) // IsLastWeapon
                return;
        L2360f0:
            if (r[2].ud[0] != 0)
            {
                r[17].ud[0] = 0x15;
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f3c8;
                if (call.callGuest(8, 0x104698, 0x23610c)) // printf
                    return;
            }
        }
    L23610c:
        r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
        if (call.callGuest(8, 0x1052f0, 0x236124)) // strcat
            return;
    L236124:
        if (call.callGuest(8, 0x13ecc0, 0x23612c)) // StartReadBG
            return;
    L23612c:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]));
        r[6].ud[0] = sx(call.sp() + 0xec);
        if (call.callGuest(8, 0x13eab0, 0x236140)) // LoadFileBG
            return;
    L236140:
        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(WeaponLevelUpEffectLoadFrame, fileSize, call.ram, call.sp() + 0xec)) >> 4) + 0x1) << 4);
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]) + r[3].uw[0]);
            DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x22bc00, 0x236174)) // MenuCalcBufAlignment
                return;
        L236174:
            DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]));
            r[4] = r[17];
            r[6].ud[0] = sx(call.sp() + 0xec);
            if (call.callGuest(8, 0x15b760, 0x23618c)) // SndSPSeLoadBG
                return;
        L23618c:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f3e0;
            r[5].ud[0] = sx(DC_MEMBER(WeaponLevelUpEffectLoadFrame, fileSize, call.ram, call.sp() + 0xec));
            if (call.callGuest(8, 0x104698, 0x2361a0)) // printf
                return;
        L2361a0:
            r[3].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(WeaponLevelUpEffectLoadFrame, fileSize, call.ram, call.sp() + 0xec)) >> 4) + 0x1) << 4);
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]) + r[3].uw[0]);
            DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[19].uw[0]) = r[2].uw[0];
        }
        if (call.callGuest(8, 0x13ece0, 0x2361c4)) // ReadBG
            return;
    L2361c4:
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x236000, 0x236030, 0x236060, 0x2360f0, 0x23610c, 0x236124, 0x23612c, 0x236140, 0x236174, 0x23618c,
               0x2361a0, 0x2361c4);

    // CWeaponLevelUp::Initialize(): it calls memset.
    DC_ROUTINE(0x2361f0, "Initialize__14CWeaponLevelUpFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236210: goto L236210;
        case 0x236224: goto L236224;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x103568, 0x236210)) // memset
            return;
    L236210:
        r[4].ud[0] = sx(r[16].uw[0] + 0xf8);
        r[5] = {};
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x103568, 0x236224)) // memset
            return;
    L236224:
        DC_FIELD(CWeaponLevelUp, model.rootFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWeaponLevelUp, loadBuffer, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWeaponLevelUp, word12D0, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWeaponLevelUp, busy, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        r[3].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CWeaponLevelUp, timer, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CWeaponLevelUp, scene, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CWeaponLevelUp, kind, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CWeaponLevelUp, word12E4, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWeaponLevelUp, brokenAttachCount, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CWeaponLevelUp, half12EA, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CWeaponLevelUp, byte12E0, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        DC_FIELD(CWeaponLevelUp, byte12E1, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2361f0, 0x236210, 0x236224);

    // CWeaponLevelUp::SetLevelUpValue(WEAPON_HAVE *, CCharacter *, i *): it calls printf,
    // CWeaponLevelUp::CMenuEffectDataLoad, memcpy, GetWeaponData, memset, AttachMentValuePlus, CheckWeaponOptionStatus,
    // rand.
    DC_ROUTINE(0x236280, "SetLevelUpValue__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2362c0: goto L2362c0;
        case 0x2362e4: goto L2362e4;
        case 0x236304: goto L236304;
        case 0x236310: goto L236310;
        case 0x236328: goto L236328;
        case 0x2363a0: goto L2363a0;
        case 0x236340: goto L236340;
        case 0x2363f4: goto L2363f4;
        case 0x2364b0: goto L2364b0;
        case 0x236504: goto L236504;
        case 0x236578: goto L236578;
        case 0x23658c: goto L23658c;
        case 0x23659c: goto L23659c;
        case 0x236648: goto L236648;
        case 0x23665c: goto L23665c;
        case 0x236668: goto L236668;
        case 0x2366d8: goto L2366d8;
        case 0x23669c: goto L23669c;
        case 0x23673c: goto L23673c;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f3f8;
            if (call.callGuest(8, 0x104698, 0x2362c0)) // printf
                return;
        L2362c0:
        }
        else
        {
            DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[8].uw[0]);
            DC_FIELD(CWeaponLevelUp, kind, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0);
            DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0);
            r[5] = r[7];
            r[6] = {};
            if (call.callGuest(8, 0x236000, 0x2362e4)) // CWeaponLevelUp::CMenuEffectDataLoad
                return;
        L2362e4:
            DC_FIELD(CWeaponLevelUp, brokenAttachCount, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0);
            DC_FIELD(CWeaponLevelUp, word12D8, call.ram, r[20].uw[0]) = r[16].uw[0];
            DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]) = r[17].uw[0];
            r[4] = r[20];
            r[5].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x236304)) // memcpy
                return;
        L236304:
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.weaponId, call.ram, r[20].uw[0])));
            if (call.callGuest(8, 0x1d0f50, 0x236310)) // GetWeaponData
                return;
        L236310:
            r[17] = r[2];
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = {};
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x103568, 0x236328)) // memset
                return;
        L236328:
            r[18].ud[0] = 1;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.statusFlags, call.ram, r[20].uw[0])));
            r[18].ud[0] = r[18].ud[0] | r[2].ud[0];
            r[16] = {};
            goto L2363dc;
            for (;;)
            {
            L236340:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponData, slots, call.ram, (r[16].uw[0] + r[17].uw[0]) + 0xb)));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[20].uw[0] + (r[16].uw[0] << 5));
                    r[19].ud[0] = sx(r[2].uw[0] + 0x28);
                    r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CWeaponLevelUp, weapon.attach[0].itemId, call.ram, r[2].uw[0] + 0x28)))) < 81 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        f[12] = 0x3f800000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, attachBytes, call.ram, (r[16].uw[0] + r[20].uw[0]) + 0xe8)));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x40000000;
                            f[12] = r[2].uw[0];
                        }
                        r[4].ud[0] = sx(call.sp() + 0x60);
                        r[5] = r[19];
                        if (call.callGuest(8, 0x235a10, 0x2363a0)) // AttachMentValuePlus
                            return;
                    L2363a0:
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[19].uw[0])));
                        r[2].ud[0] = 0x5a;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, brokenAttachCount, call.ram, r[20].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            DC_FIELD(CWeaponLevelUp, brokenAttachCount, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, statusFlags, call.ram, r[19].uw[0])));
                            if (r[3].ud[0] != 0)
                            {
                                r[2].ud[0] = 1;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[18].ud[0] = r[18].ud[0] | r[3].ud[0];
                                }
                            }
                        }
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L2363dc:
                r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x236340))
                    return;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x20f6e0, 0x2363f4)) // CheckWeaponOptionStatus
                return;
        L2363f4:
            r[18] = r[2];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.statusFlags, call.ram, r[20].uw[0])));
            r[2].ud[0] = r[2].ud[0] | r[18].ud[0];
            DC_FIELD(CWeaponLevelUp, weapon.statusFlags, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.attack, call.ram, r[20].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SetLevelUpValueFrame, summed.values[0], call.ram, call.sp() + 0x68)));
            DC_FIELD(CWeaponLevelUp, weapon.attack, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.attack, call.ram, r[20].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, attackMax, call.ram, r[17].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                DC_FIELD(CWeaponLevelUp, weapon.attack, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.endurance, call.ram, r[20].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SetLevelUpValueFrame, summed.values[1], call.ram, call.sp() + 0x6a)));
            DC_FIELD(CWeaponLevelUp, weapon.endurance, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.endurance, call.ram, r[20].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_FIELD(CWeaponLevelUp, weapon.endurance, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.speed, call.ram, r[20].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SetLevelUpValueFrame, summed.values[2], call.ram, call.sp() + 0x6c)));
            DC_FIELD(CWeaponLevelUp, weapon.speed, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.speed, call.ram, r[20].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_FIELD(CWeaponLevelUp, weapon.speed, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.magic, call.ram, r[20].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SetLevelUpValueFrame, summed.values[3], call.ram, call.sp() + 0x6e)));
            DC_FIELD(CWeaponLevelUp, weapon.magic, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.magic, call.ram, r[20].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, magicMax, call.ram, r[17].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                DC_FIELD(CWeaponLevelUp, weapon.magic, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[5] = {};
            goto L2364ec;
            for (;;)
            {
            L2364b0:
                r[2].ud[0] = sx(r[5].uw[0] + r[20].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x17);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(CWeaponLevelUp, weapon.elementValues[0], call.ram, r[2].uw[0] + 0x17)));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(AttachList, elements, call.ram, (r[5].uw[0] + call.sp()) + 0x70)));
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sd(r[3].ud[0]) < 99 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x63;
                    DC_MEMBER(CWeaponLevelUp, weapon.elementValues[0], call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                }
                else
                {
                    DC_MEMBER(CWeaponLevelUp, weapon.elementValues[0], call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L2364ec:
                r[2].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x2364b0))
                    return;
            }
            r[5] = {};
            goto L236540;
            for (;;)
            {
            L236504:
                r[2].ud[0] = sx(r[5].uw[0] + r[20].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(CWeaponLevelUp, weapon.vsValues[0], call.ram, r[2].uw[0] + 0x1c)));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(AttachList, vsValues, call.ram, (r[5].uw[0] + call.sp()) + 0x75)));
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sd(r[3].ud[0]) < 99 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x63;
                    DC_MEMBER(CWeaponLevelUp, weapon.vsValues[0], call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                }
                else
                {
                    DC_MEMBER(CWeaponLevelUp, weapon.vsValues[0], call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L236540:
                r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x236504))
                    return;
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.maxWhp, call.ram, r[20].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_FIELD(CWeaponLevelUp, weapon.maxWhp, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[4].ud[0] = sx(r[20].uw[0] + 0x12ec);
            r[5] = {};
            r[6].ud[0] = 0xa;
            if (call.callGuest(8, 0x103568, 0x236578)) // memset
                return;
        L236578:
            r[4].ud[0] = sx(r[20].uw[0] + 0x12f6);
            r[5] = {};
            r[6].ud[0] = 0xa;
            if (call.callGuest(8, 0x103568, 0x23658c)) // memset
                return;
        L23658c:
            r[5] = {};
            r[6] = {};
            goto L236624;
            for (;;)
            {
            L23659c:
                r[9].ud[0] = sx(r[6].uw[0] << 5);
                r[4].ud[0] = sx(r[9].uw[0] + r[20].uw[0]);
                r[8].ud[0] = sx(r[4].uw[0] + 0x28);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CWeaponLevelUp, weapon.attach[0].itemId, call.ram, r[4].uw[0] + 0x28)));
                r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx((r[5].uw[0] << 1) + r[20].uw[0]);
                    r[7].ud[0] = sx(r[2].uw[0] + 0x12ec);
                    DC_ELEMENT(CWeaponLevelUp, attachItems, call.ram, r[2].uw[0] + 0x12ec) = static_cast<uint16_t>(r[3].uw[0]);
                    r[10].ud[0] = sx(r[2].uw[0] + 0x12f6);
                    DC_ELEMENT(CWeaponLevelUp, attachValues, call.ram, r[2].uw[0] + 0x12f6) = static_cast<uint16_t>(0);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CWeaponLevelUp, attachItems, call.ram, r[2].uw[0] + 0x12ec)));
                    r[2].ud[0] = sd(r[3].ud[0]) < 91 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < 95 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CWeaponLevelUp, weapon.attach[0].itemId, call.ram, r[8].uw[0])));
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[2].uw[0] << 1) + r[4].uw[0]) - 0x86)));
                            DC_ELEMENT(CWeaponLevelUp, attachValues, call.ram, r[10].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                        }
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CWeaponLevelUp, attachItems, call.ram, r[7].uw[0])));
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CWeaponLevelUp, weapon.attach[0].weaponId, call.ram, (r[9].uw[0] + r[20].uw[0]) + 0x2a)));
                        DC_ELEMENT(CWeaponLevelUp, attachValues, call.ram, r[10].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L236624:
                r[2].ud[0] = sd(r[6].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x23659c))
                    return;
            }
            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[4].ud[0] = sx(r[2].uw[0] + 0x28);
            r[5] = {};
            r[6].ud[0] = 0xc0;
            if (call.callGuest(8, 0x103568, 0x236648)) // memset
                return;
        L236648:
            r[4].ud[0] = sx(r[20].uw[0] + 0x28);
            r[5] = {};
            r[6].ud[0] = 0xc0;
            if (call.callGuest(8, 0x103568, 0x23665c)) // memset
                return;
        L23665c:
            r[5] = {};
            goto L236680;
            for (;;)
            {
            L236668:
                r[4].ud[0] = sx(0xffffffff);
                r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
                r[2].ud[0] = sx((r[5].uw[0] << 5) + r[3].uw[0]);
                DC_MEMBER(AttachList, itemId, call.ram, r[2].uw[0] + 0x28) = static_cast<uint16_t>(r[4].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L236680:
                r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x236668))
                    return;
            }
            r[16] = {};
            r[18] = {};
            goto L23671c;
            for (;;)
            {
            L23669c:
                r[2].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponData, slots, call.ram, r[2].uw[0] + 0xb)));
                if (sd(r[3].ud[0]) > 0)
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[16].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                            DC_MEMBER(CWeaponLevelUp, weapon.attachBytes[0], call.ram, r[2].uw[0] + 0xe8) = static_cast<uint8_t>(0);
                            goto L236718;
                        }
                        if (call.callGuest(8, 0x1046f8, 0x2366d8)) // rand
                            return;
                    L2366d8:
                        r[3].ud[0] = 0x32;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                        r[3].ud[0] = call.ctx->hi;
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = 3;
                            r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                            DC_MEMBER(CWeaponLevelUp, weapon.attachBytes[0], call.ram, r[2].uw[0] + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
                            r[16].ud[0] = 1;
                            goto L236718;
                        }
                        r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                        DC_MEMBER(CWeaponLevelUp, weapon.attachBytes[0], call.ram, r[2].uw[0] + 0xe8) = static_cast<uint8_t>(0);
                    }
                }
            L236718:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L23671c:
                r[2].ud[0] = sd(r[18].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x23669c))
                    return;
            }
            r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[20].uw[0]));
            r[5] = r[20];
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x23673c)) // memcpy
                return;
        L23673c:
            r[3].ud[0] = 1;
            DC_FIELD(CWeaponLevelUp, scene, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x236280, 0x2362c0, 0x2362e4, 0x236304, 0x236310, 0x236328, 0x2363a0, 0x236340, 0x2363f4, 0x2364b0,
               0x236504, 0x236578, 0x23658c, 0x23659c, 0x236648, 0x23665c, 0x236668, 0x2366d8, 0x23669c, 0x23673c);

    // CWeaponLevelUp::SetLevelUpWeaponData(): it calls GetWeaponData, rand.
    DC_ROUTINE(0x236770, "SetLevelUpWeaponData__14CWeaponLevelUpFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236794: goto L236794;
        case 0x236864: goto L236864;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[4].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x236794)) // GetWeaponData
            return;
    L236794:
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[4].uw[0])));
        DC_FIELD(WeaponHave, attack, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x1);
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(r[3].uw[0] + 0x4);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, attack, call.ram, r[3].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, attackMax, call.ram, r[2].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_MEMBER(WeaponHave, attack, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[4].uw[0])));
        DC_FIELD(WeaponHave, endurance, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x1);
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + 0x6);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, endurance, call.ram, r[3].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 100 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x63;
            DC_MEMBER(WeaponHave, endurance, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[4].uw[0])));
        DC_FIELD(WeaponHave, speed, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x1);
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + 0x8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, speed, call.ram, r[3].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 100 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x63;
            DC_MEMBER(WeaponHave, speed, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[4].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[4].uw[0])));
        DC_FIELD(WeaponHave, magic, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x1);
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + 0xa);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, magic, call.ram, r[3].uw[0])));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponData, magicMax, call.ram, r[2].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_MEMBER(WeaponHave, magic, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[17].ud[0] = sx(r[2].uw[0] + 0xc);
        if (call.callGuest(8, 0x1046f8, 0x236864)) // rand
            return;
    L236864:
        r[3].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
        DC_MEMBER(WeaponHave, maxWhp, call.ram, r[17].uw[0]) = static_cast<uint16_t>((r[3].uw[0] + 0x1) + r[4].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + 0xc);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[3].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 100 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x63;
            DC_MEMBER(WeaponHave, maxWhp, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[3].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[16].uw[0]));
        DC_FIELD(WeaponHave, abs, call.ram, r[3].uw[0]) = static_cast<uint16_t>(0);
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x236770, 0x236794, 0x236864);

    // CWeaponLevelUp::SetBuildUp(WEAPON_HAVE *, CCharacter *, i *): it calls CWeaponLevelUp::CMenuEffectDataLoad,
    // memcpy, SetWeaponBuildValue, ClearFishMardanGarayanNum, printf.
    DC_ROUTINE(0x236c30, "SetBuildUp__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236c80: goto L236c80;
        case 0x236c9c: goto L236c9c;
        case 0x236cac: goto L236cac;
        case 0x236cd0: goto L236cd0;
        case 0x236ce0: goto L236ce0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (r[17].ud[0] != 0)
        {
            DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[8].uw[0]);
            DC_FIELD(CWeaponLevelUp, kind, call.ram, r[18].uw[0]) = static_cast<uint16_t>(2);
            r[2].ud[0] = 7;
            DC_FIELD(CWeaponLevelUp, scene, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[18].uw[0])));
            r[5] = r[7];
            if (call.callGuest(8, 0x236000, 0x236c80)) // CWeaponLevelUp::CMenuEffectDataLoad
                return;
        L236c80:
            DC_FIELD(CWeaponLevelUp, word12D8, call.ram, r[18].uw[0]) = r[16].uw[0];
            DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[18].uw[0]) = r[17].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[18].uw[0]));
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x236c9c)) // memcpy
                return;
        L236c9c:
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weaponIndex, call.ram, r[18].uw[0])));
            r[4] = r[18];
            if (call.callGuest(8, 0x235320, 0x236cac)) // SetWeaponBuildValue
                return;
        L236cac:
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
            r[3].ud[0] = 0x116;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x117;
                if (r[4].ud[0] != r[3].ud[0])
                    goto L236ce0;
            }
            if (call.callGuest(8, 0x1f1370, 0x236cd0)) // ClearFishMardanGarayanNum
                return;
        L236cd0:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f410;
            if (call.callGuest(8, 0x104698, 0x236ce0)) // printf
                return;
        }
    L236ce0:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x236c30, 0x236c80, 0x236c9c, 0x236cac, 0x236cd0, 0x236ce0);

    // CWeaponLevelUp::WepRecover(WEAPON_HAVE *, CCharacter *, i *): it calls CWeaponLevelUp::CMenuEffectDataLoad.
    DC_ROUTINE(0x236d00, "WepRecover__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236d68: goto L236d68;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (r[17].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
            {
                if (r[7].ud[0] != 0)
                    goto L236d40;
            }
        }
        goto L236d70;
    L236d40:
        DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[8].uw[0]);
        DC_FIELD(CWeaponLevelUp, kind, call.ram, r[18].uw[0]) = static_cast<uint16_t>(3);
        r[2].ud[0] = 0xa;
        DC_FIELD(CWeaponLevelUp, scene, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[18].uw[0])));
        r[5] = r[7];
        if (call.callGuest(8, 0x236000, 0x236d68)) // CWeaponLevelUp::CMenuEffectDataLoad
            return;
    L236d68:
        DC_FIELD(CWeaponLevelUp, word12D8, call.ram, r[18].uw[0]) = r[16].uw[0];
        DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[18].uw[0]) = r[17].uw[0];
    L236d70:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x236d00, 0x236d68);

    // CWeaponLevelUp::CureEffect(int, int, i *, int): it calls CWeaponLevelUp::CMenuEffectDataLoad.
    DC_ROUTINE(0x236d90, "CureEffect__14CWeaponLevelUpFiiP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236dd0: goto L236dd0;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[20] = r[8];
        r[16] = r[9];
        r[5] = r[7];
        r[6] = r[16];
        if (call.callGuest(8, 0x236000, 0x236dd0)) // CWeaponLevelUp::CMenuEffectDataLoad
            return;
    L236dd0:
        DC_FIELD(CWeaponLevelUp, textureGroup, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
        DC_FIELD(CWeaponLevelUp, kind, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[19].uw[0])));
        DC_FIELD(CWeaponLevelUp, scene, call.ram, r[19].uw[0]) = static_cast<uint16_t>(((r[3].uw[0] - 0x4) << 1) + 0xc);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[19].uw[0])));
        DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[3].uw[0] - 0x4);
        r[3].ud[0] = 0xd;
        if (r[16].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 2;
            DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        else
        {
            r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[19].uw[0])))) < 7 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[19].uw[0])));
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[19].uw[0])));
            r[3].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[19].uw[0])));
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                DC_FIELD(CWeaponLevelUp, motionNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
        }
        DC_FIELD(CWeaponLevelUp, cureX, call.ram, r[19].uw[0]) = bozo::ps2f::fromInt(r[18].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        DC_FIELD(CWeaponLevelUp, cureY, call.ram, r[19].uw[0]) = f[0];
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x236d90, 0x236dd0);

    // CWeaponLevelUp::InitSnd(): a leaf (no calls).
    DC_ROUTINE(0x236e90, "InitSnd__14CWeaponLevelUpFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CWeaponLevelUp, bgmRestore, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CWeaponLevelUp, bgmTarget, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        return;
    }

    // CWeaponLevelUp::SetSnd(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x236eb0, "SetSnd__14CWeaponLevelUpFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CWeaponLevelUp, bgmRestore, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmRestore, call.ram, r[4].uw[0])));
        DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CWeaponLevelUp, bgmTarget, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(0 - r[7].uw[0]);
            DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[7].uw[0]);
        }
        return;
    }

    // CWeaponLevelUp::StepSnd(): it calls SndSetBgmVol.
    DC_ROUTINE(0x236ef0, "StepSnd__14CWeaponLevelUpFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236f24: goto L236f24;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[4].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0])));
            if (call.callGuest(8, 0x159d20, 0x236f24)) // SndSetBgmVol
                return;
        L236f24:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[16].uw[0])));
            if (sd(r[3].ud[0]) > 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmTarget, call.ram, r[16].uw[0])));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0])));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                    DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
                }
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[16].uw[0])));
            if (sd(r[3].ud[0]) < 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmTarget, call.ram, r[16].uw[0])));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0])));
                r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                    DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
                }
            }
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x236ef0, 0x236f24);

    // CWeaponLevelUp::CheckSnd(): it calls printf, SndGetBgmVol, SndSetBgmVol, CWeaponLevelUp::InitSnd.
    DC_ROUTINE(0x236f90, "CheckSnd__14CWeaponLevelUpFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x236fb0: goto L236fb0;
        case 0x236fd0: goto L236fd0;
        case 0x236fe8: goto L236fe8;
        case 0x236ff4: goto L236ff4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f428;
        if (call.callGuest(8, 0x104698, 0x236fb0)) // printf
            return;
    L236fb0:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmRestore, call.ram, r[16].uw[0])));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmStep, call.ram, r[16].uw[0])));
            if (r[2].ud[0] == 0)
                goto L236fe8;
        }
        if (call.callGuest(8, 0x159de0, 0x236fd0)) // SndGetBgmVol
            return;
    L236fd0:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, bgmVolume, call.ram, r[16].uw[0])));
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x159d20, 0x236fe8)) // SndSetBgmVol
                return;
        }
    L236fe8:
        r[4] = r[16];
        if (call.callGuest(8, 0x236e90, 0x236ff4)) // CWeaponLevelUp::InitSnd
            return;
    L236ff4:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x236f90, 0x236fb0, 0x236fd0, 0x236fe8, 0x236ff4);

    // CWeaponLevelUp::DrawMes(): it calls GetCommonItemInfo, ClsMes::MakeMesWin, MenuTextureReload, DrawMenuClsMes.
    DC_ROUTINE(0x237ca0, "DrawMes__14CWeaponLevelUpFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x237cfc: goto L237cfc;
        case 0x237d04: goto L237d04;
        case 0x237db0: goto L237db0;
        case 0x237de0: goto L237de0;
        case 0x237e10: goto L237e10;
        case 0x237e3c: goto L237e3c;
        case 0x237fd0: goto L237fd0;
        case 0x237fec: goto L237fec;
        case 0x23808c: goto L23808c;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, busy, call.ram, r[4].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[17].uw[0])));
                r[1].ud[0] = r[5].ud[0] < 0x8 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29f5b0;
                    r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
                    {
                        const uint32_t target = r[3].uw[0];
                        if (call.checkpoint(8, target))
                            return;
                        if (call.jump(target))
                            return;
                        switch (target)
                        {
                        case 0x237cfc: goto L237cfc;
                        case 0x237d04: goto L237d04;
                        default: break;
                        }
                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                        return;
                    }
                L237cfc:
                    goto L23808c;
                }
            L237d04:
                r[16] = {};
                dword(call, call.sp() + 0x30) = dword(call, call.gpRelative(-0x7610));
                r[3].ud[0] = sx(call.sp() + 0x38);
                dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x7608));
                r[2].ud[0] = 0x19;
                if (r[5].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x1f;
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x1b;
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1d;
                            if (r[5].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x17;
                                if (r[5].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x15;
                                    if (r[5].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0xb;
                                        if (r[5].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 9;
                                            if (r[5].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 6;
                                                if (r[5].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 3;
                                                    if (r[5].ud[0] != r[2].ud[0])
                                                    {
                                                        goto L237edc;
                                                    }
                                                    r[16].ud[0] = 0x190;
                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.weaponId, call.ram, r[17].uw[0])));
                                                    if (call.callGuest(8, 0x1d0dd0, 0x237db0)) // GetCommonItemInfo
                                                        return;
                                                L237db0:
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                                                    DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0] + 0x64;
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, weapon.level, call.ram, r[17].uw[0])));
                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                    DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38) = r[2].uw[0];
                                                    goto L237edc;
                                                }
                                                r[16].ud[0] = 0x191;
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, breakRecord.weaponId, call.ram, r[17].uw[0])));
                                                if (call.callGuest(8, 0x1d0dd0, 0x237de0)) // GetCommonItemInfo
                                                    return;
                                            L237de0:
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                                                DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0] + 0x64;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CWeaponLevelUp, breakRecord.weaponLevel, call.ram, r[17].uw[0])));
                                                DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38) = r[2].uw[0];
                                                goto L237edc;
                                            }
                                            r[16].ud[0] = 0x192;
                                            r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                            if (call.callGuest(8, 0x1d0dd0, 0x237e10)) // GetCommonItemInfo
                                                return;
                                        L237e10:
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                                            r[2].ud[0] = sx(r[2].uw[0] + 0x64);
                                            DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0];
                                            DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38) = 0;
                                            goto L237edc;
                                        }
                                        r[16].ud[0] = 0x193;
                                        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                        if (call.callGuest(8, 0x1d0dd0, 0x237e3c)) // GetCommonItemInfo
                                            return;
                                    L237e3c:
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                                        DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0] + 0x64;
                                        r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, weaponHave, call.ram, r[17].uw[0]));
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[2].uw[0])));
                                        DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38) = r[2].uw[0];
                                        goto L237edc;
                                    }
                                    r[16].ud[0] = 0x194;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[17].uw[0])));
                                    DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0] + 0x32;
                                    r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, word12E4, call.ram, r[17].uw[0]));
                                    DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38) = r[2].uw[0];
                                    goto L237edc;
                                }
                                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[17].uw[0])));
                                goto L237edc;
                            }
                            r[16].ud[0] = 0x195;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[17].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x32);
                            DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0];
                            goto L237edc;
                        }
                        r[16].ud[0] = 0x196;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[17].uw[0])));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x32);
                        DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0];
                        goto L237edc;
                    }
                    r[16].ud[0] = 0x197;
                    r[2].ud[0] = sx(DC_FIELD(CWeaponLevelUp, word12E4, call.ram, r[17].uw[0]));
                    DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38) = r[2].uw[0];
                }
                else
                {
                    r[16].ud[0] = 0x198;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, half12E2, call.ram, r[17].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x32);
                    DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30) = r[2].uw[0];
                }
            L237edc:
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes1(call.ram).mesId);
                if (r[2].ud[0] == r[16].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(commonMenuMes1(call.ram).textVars[0]);
                    r[2].ud[0] = sx(DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30));
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(commonMenuMes1(call.ram).numbers[0]);
                        r[2].ud[0] = sx(DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38));
                        if (r[3].ud[0] == r[2].ud[0])
                            goto L237fd0;
                    }
                }
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).numberSigned = 1;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).numberZero = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).numberNarrow = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).anchorMode = 0;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[17].uw[0])));
                r[2].ud[0] = 0x1d;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x1b;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x1f;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x15;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x17;
                                if (r[3].ud[0] != r[2].ud[0])
                                    goto L237f98;
                            }
                        }
                    }
                }
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).numberSigned = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).numberZero = 1;
                r[2].ud[0] = 5;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).anchorMode = r[2].uw[0];
            L237f98:
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).textVars[0] = DC_MEMBER(WeaponLevelUpDrawMesFrame, textVar, call.ram, call.sp() + 0x30);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).numbers[0] = DC_MEMBER(WeaponLevelUpDrawMesFrame, number, call.ram, call.sp() + 0x38);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).mesId = 0xffffffff;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                r[5] = r[16];
                if (call.callGuest(8, 0x150550, 0x237fd0)) // ClsMes::MakeMesWin
                    return;
            L237fd0:
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).fitToText = r[2].uw[0];
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
                if (call.callGuest(8, 0x22d0e0, 0x237fec)) // MenuTextureReload
                    return;
            L237fec:
                r[5].ud[0] = 0x164;
                r[6].ud[0] = 0x96;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, scene, call.ram, r[17].uw[0])));
                r[2].ud[0] = 0x1d;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x1b;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x1f;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x17;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x15;
                                if (r[3].ud[0] != r[2].ud[0])
                                    goto L23803c;
                            }
                        }
                    }
                }
                r[5].ud[0] = 0x100;
                r[6].ud[0] = 0x96;
            L23803c:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponLevelUp, kind, call.ram, r[17].uw[0])));
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes1(call.ram).numberSigned = 1;
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes1(call.ram).numberZero = 0;
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes1(call.ram).numberNarrow = 0;
                    r[5].ud[0] = 0x100;
                    r[6].ud[0] = 0x96;
                    r[2].ud[0] = 5;
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes1(call.ram).anchorMode = r[2].uw[0];
                }
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x22cea0, 0x23808c)) // DrawMenuClsMes
                    return;
            }
        }
    L23808c:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x237ca0, 0x237cfc, 0x237d04, 0x237db0, 0x237de0, 0x237e10, 0x237e3c, 0x237fd0, 0x237fec, 0x23808c);
}
