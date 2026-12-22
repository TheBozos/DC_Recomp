// The weapon level-up's frame (CWeaponLevelUp::Step): the effect shown when a weapon levels up, breaks, builds up, is
// recovered or cured, run by its state (this + 0x1314) through a jump table (0x29F500, 32 states). The music volume it
// lowers the jingle's sound to is native (world.h: menuBgmVolume, BattleMenuInit's); the object itself stays in guest
// RAM (its kind at + 0x1302, texture block at + 0x1304, the motion's model at + 0x120 with its virtual table at +
// 0x1C0, the weapon at + 0x12D4, the timer at + 0x1310).
#include "dc/decomp/ps2float.h"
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
    DC_FUNCTION(0x237930, "Draw__14CWeaponLevelUpFv", void, CWeaponLevelUp_Draw, (Pointer<CWeaponLevelUp> self))
    {
        Frame<0xb0> frame;
        World &w = world();
        int scene, n, scene2, i, i2, n2, attachItems, i3, fptosi2, fptosi3;
        Pointer<CWeaponLevelUp> weaponLevelUp;
        Pointer<WeaponLevelUpDrawFrame> weaponLevelUpDrawFrame, weaponLevelUpDrawFrame2;
        Float f, f2, timer, f3, f4, f5, f6, f7, f8;
        scene = int16_t(self->scene);
        if (scene && asFloat(self->timer) >= 0.0f)
        {
            n = 128;
            if (scene == 6 && CCharacter_GetNowTime(self.address + 288) >= 134.0f)
            {
                MenuTextureReload(w.menuTexBlock);
                DrawIconParts(90, 306, 208, 0, 640, 128, int16_t(self->breakRecord.weaponId));
            }
            if (self->model.rootFrame)
            {
                MenuTextureReload(int16_t(self->textureGroup));
                callAt<void>(Pointer<CCharacterVtbl>(self->model.vtable)->step, int(self.address + 288));
                callAt<void>(Pointer<CCharacterVtbl>(self->model.vtable)->draw, int(self.address + 288));
            }
            MenuTextureReload(w.battleMenuReadBlock);
            scene2 = int16_t(self->scene);
            if (uint32_t(scene2) < 10)
            {
                jumpTable();
                switch (scene2)
                {
                case 0:
                case 1:
                case 4:
                case 7:
                    goto L1;
                case 2:
                    i = 0;
                    for (i2 = 0; turn(i2 < 5); i2++)
                    {
                        n2 = i2 << 1;
                        weaponLevelUp = Pointer<CWeaponLevelUp>(n2 + self.address);
                        attachItems = int16_t(weaponLevelUp->attachItems[0]);
                        if (attachItems < 81)
                            break;
                        weaponLevelUpDrawFrame = Pointer<WeaponLevelUpDrawFrame>(n2 + (frame + 0));
                        weaponLevelUpDrawFrame->iconItems[0] = attachItems;
                        weaponLevelUpDrawFrame->iconValues[0] = weaponLevelUp->attachValues[0];
                        i++;
                    }
                    if (i <= 0)
                        goto L1;
                    f = asFloat(*Pointer<uint32_t>(0x2a1afc)) / Float(i);
                    f2 = f / 140.0f;
                    timer = asFloat(self->timer);
                    f3 = 128.0f - 128.0f * (timer / 140.0f);
                    if (timer >= 100.0f)
                    {
                        n = 128 - (fptosi(timer - 100.0f) << 2);
                        if (n < 0)
                            n = 0;
                    }
                    MenuTextureReload(w.menuTexBlock);
                    for (i3 = 0; turn(i3 < i); i3++)
                    {
                        f4 = f2 * asFloat(self->timer) + f * Float(i3);
                        f5 = f3 * cosf(f4);
                        f6 = f3 * sinf(f4);
                        f7 = 320.0f + f5 - 12.0f;
                        fptosi(f7);
                        f8 = 224.0f + f6 - 12.0f;
                        fptosi(f8);
                        fptosi2 = fptosi(f7);
                        fptosi3 = fptosi(f8);
                        weaponLevelUpDrawFrame2 = Pointer<WeaponLevelUpDrawFrame>((i3 << 1) + (frame + 0));
                        DrawIconParts(int16_t(weaponLevelUpDrawFrame2->iconItems[0]), fptosi2, fptosi3, 0, 640, n, int16_t(weaponLevelUpDrawFrame2->iconValues[0]));
                    }
                    break;
                }
            }
            CWeaponLevelUp_DrawMes(self);
        }
    L1:
    }

    // void CWeaponLevelUp::SetStatusBreak(WEAPON_HAVE *, CCharacter *, ...): a weapon's build-up: its values and
    // attachments carried over, its effect loaded.
    DC_FUNCTION(0x2368d0, "SetStatusBreak__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_SetStatusBreak, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        if (!a1)
        {
            printf(int(0x29f3f8), a1, a2, a3, a4);
            return;
        }
        self->textureGroup = a4;
        self->kind = 1;
        self->scene = 4;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, 1);
        self->word12D8 = a2;
        self->weaponHave = a1;
        memset(self.address + 248, 0, 32);
        self->breakRecord.itemId = 90;
        self->breakRecord.weaponId = Pointer<WeaponHave>(self->weaponHave)->weaponId;
        self->breakRecord.weaponLevel = Pointer<WeaponHave>(self->weaponHave)->level;
        *Pointer<uint64_t>(frame + 0x80) = *Pointer<uint64_t>(0x2a21d8);
        Pointer<WeaponHave> weaponHave(self->weaponHave);
        Member(SetStatusBreakFrame, stats[0], frame + 0x80) = weaponHave->attack;
        Member(SetStatusBreakFrame, stats[1], frame + 0x82) = weaponHave->endurance;
        Member(SetStatusBreakFrame, stats[2], frame + 0x84) = weaponHave->speed;
        Member(SetStatusBreakFrame, stats[3], frame + 0x86) = weaponHave->magic;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = i << 1;
            Pointer<AttachList>(n + self.address)->values[124] = fptosi(asFloat(*Pointer<uint32_t>(0x2a1890)) * Float(int16_t(Pointer<SetStatusBreakFrame>(n + (frame + 0))->stats[0])));
        }
        for (int i2 = 0; turn(i2 < 5); i2++)
            Pointer<AttachList>(i2 + self.address)->elements[248] = fptosi(Float(int8_t(Pointer<WeaponHave>(i2 + self->weaponHave)->elementValues[0])) * asFloat(*Pointer<uint32_t>(0x2a1890)));
        for (int i3 = 0; turn(i3 < 10); i3++)
            Pointer<AttachList>(i3 + self.address)->vsValues[248] = fptosi(Float(int8_t(Pointer<WeaponHave>(i3 + self->weaponHave)->vsValues[0])) * asFloat(*Pointer<uint32_t>(0x2a1890)));
        int statusFlags = int16_t(int16_t(Pointer<WeaponHave>(self->weaponHave)->statusFlags));
        memset(frame + 0x60, 0, 32);
        Member(AttachList, weaponId, frame + 0x62) = self->breakRecord.weaponId;
        for (int i4 = 0; turn(i4 < 6); i4++)
        {
            int weaponHave2 = self->weaponHave;
            int n2 = i4 << 5;
            if (int16_t(Pointer<AttachList>(n2 + weaponHave2 + 40)->itemId) >= 81)
            {
                Float f = 1.0f;
                if (int8_t(Pointer<WeaponHave>(i4 + weaponHave2)->attachBytes[0]) == 3)
                    f = 2.0f;
                AttachMentValuePlus(frame + 0x60, a1 + n2 + 40, f);
                Pointer<WeaponHave> weaponHave3(n2 + self->weaponHave);
                if (int16_t(weaponHave3->attach[0].itemId) == 90)
                {
                    int statusFlags2 = int16_t(weaponHave3->attach[0].statusFlags);
                    if (statusFlags2 && statusFlags2 != 1)
                        statusFlags = int16_t(statusFlags | statusFlags2);
                }
            }
        }
        AttachMentValuePlus(self.address + 248, frame + 0x60, asFloat(*Pointer<uint32_t>(0x2a1890)));
        int weaponOptionStatus = int16_t(CheckWeaponOptionStatus(int16_t(statusFlags)));
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        Pointer<AttachList> attachList(dngStatus + 34044 + (GetBoardSpace(90, frame + 0x8c) << 5));
        memcpy(attachList.address, self.address + 248, 32);
        attachList->itemId = 90;
        attachList->weaponLevel = Pointer<WeaponHave>(self->weaponHave)->level;
        attachList->weaponId = Pointer<WeaponHave>(self->weaponHave)->weaponId;
        attachList->statusFlags = weaponOptionStatus;
    }

    // CWeaponLevelUp::CMenuEffectDataLoad(i *): it calls MenuCalcBufAlignment, IsLastWeapon, printf, strcat,
    // StartReadBG, LoadFileBG, SndSPSeLoadBG, ReadBG.
    DC_FUNCTION(0x236000, "CMenuEffectDataLoad__14CWeaponLevelUpFP1i", void, CWeaponLevelUp_CMenuEffectDataLoad, (Pointer<CWeaponLevelUp> self, int a1, int a2))
    {
        Frame<0xf0> frame;
        self->loadBuffer = a1;
        self->loadBuffer = MenuCalcBufAlignment(self->loadBuffer);
        int n = frame + 0x50;
        Float fileName4 = asFloat(levelUpEffectFiles().fileName4);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x295850);
        *Pointer<uint32_t>(n + 16) = fileName4.bits;
        int i = 0x295870;
        int i2 = frame + 0x70;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int n2 = frame + 0xd8;
        Float fileNo8To11 = asFloat(levelUpEffectFileNo().fileNo8To11);
        int fileNo12To13 = int16_t(levelUpEffectFileNo().fileNo12To13);
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2958b0);
        *Pointer<uint32_t>(n2 + 8) = fileNo8To11.bits;
        *Pointer<uint16_t>(n2 + 12) = fileNo12To13;
        int n3 = frame + 0xb0;
        uint64_t seNo8To11 = levelUpEffectSeNo().seNo8To11;
        Float seNo12To13 = asFloat(levelUpEffectSeNo().seNo12To13);
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x2958c0);
        *Pointer<uint64_t>(n3 + 16) = seNo8To11;
        *Pointer<uint32_t>(n3 + 24) = seNo12To13.bits;
        int fileNos = int8_t(Pointer<CMenuEffectDataLoadFrame>(a2 + (frame + 0))->fileNos[0]);
        int seNos = int16_t(Pointer<CMenuEffectDataLoadFrame>(frame + 0)->seNos[a2]);
        if (a2 == 2 && IsLastWeapon(int16_t(self->weaponIndex)))
        {
            seNos = 21;
            printf(int(0x29f3c8));
        }
        strcat(frame + 0x70, *Pointer<uint32_t>((fileNos << 2) + (frame + 0) + 80));
        StartReadBG();
        LoadFileBG(frame + 0x70, self->loadBuffer, frame + 0xec);
        if (seNos >= 0)
        {
            self->loadBuffer += ((int(Member(WeaponLevelUpEffectLoadFrame, fileSize, frame + 0xec)) >> 4) + 1) << 4;
            self->loadBuffer = MenuCalcBufAlignment(self->loadBuffer);
            SndSPSeLoadBG(seNos, self->loadBuffer, frame + 0xec);
            printf(int(0x29f3e0), int(Member(WeaponLevelUpEffectLoadFrame, fileSize, frame + 0xec)));
            self->loadBuffer += ((int(Member(WeaponLevelUpEffectLoadFrame, fileSize, frame + 0xec)) >> 4) + 1) << 4;
        }
        ReadBG();
    }

    // CWeaponLevelUp::Initialize(): it calls memset.
    DC_FUNCTION(0x2361f0, "Initialize__14CWeaponLevelUpFv", int, CWeaponLevelUp_Initialize, (Pointer<CWeaponLevelUp> self))
    {
        memset(self.address, -1, 248);
        int memset2 = memset(self.address + 248, 0, 32);
        self->model.rootFrame = 0;
        self->loadBuffer = 0;
        self->weaponHave = 0;
        self->word12D0 = 0;
        self->busy = 0;
        self->timer = Float(-1.0f).bits;
        self->scene = 0;
        self->kind = 65535;
        self->textureGroup = 65535;
        self->weaponIndex = 65535;
        self->half12E2 = 0;
        self->word12E4 = 0;
        self->brokenAttachCount = 0;
        self->half12EA = 0;
        self->byte12E0 = 0;
        self->byte12E1 = 0;
        return memset2;
    }

    // CWeaponLevelUp::SetLevelUpValue(WEAPON_HAVE *, CCharacter *, i *): it calls printf,
    // CWeaponLevelUp::CMenuEffectDataLoad, memcpy, GetWeaponData, memset, AttachMentValuePlus, CheckWeaponOptionStatus,
    // rand.
    DC_FUNCTION(0x236280, "SetLevelUpValue__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_SetLevelUpValue, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        if (!a1)
        {
            printf(int(0x29f3f8), a1, a2, a3, a4);
            return;
        }
        self->textureGroup = a4;
        self->kind = 0;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, 0);
        self->brokenAttachCount = 0;
        self->word12D8 = a2;
        self->weaponHave = a1;
        memcpy(self.address, self->weaponHave, 248);
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(self->weapon.weaponId)));
        memset(frame + 0x60, 0, 32);
        int n = 1 | int16_t(self->weapon.statusFlags);
        for (int i = 0; turn(i < 6); i++)
        {
            if (int8_t(Pointer<WeaponData>(i + weaponData.address)->slots[0]) > 0)
            {
                Pointer<CWeaponLevelUp> weaponLevelUp(self.address + (i << 5));
                Pointer<AttachList> attachList(weaponLevelUp.address + 40);
                if (int16_t(weaponLevelUp->weapon.attach[0].itemId) >= 81)
                {
                    Float f = 1.0f;
                    if (int8_t(Pointer<WeaponHave>(i + self.address)->attachBytes[0]) == 3)
                        f = 2.0f;
                    AttachMentValuePlus(frame + 0x60, attachList, f);
                    if (int16_t(attachList->itemId) == 90)
                    {
                        self->brokenAttachCount++;
                        int statusFlags = int16_t(attachList->statusFlags);
                        if (statusFlags && statusFlags != 1)
                            n = n | statusFlags;
                    }
                }
            }
        }
        int weaponOptionStatus = CheckWeaponOptionStatus(n);
        self->weapon.statusFlags |= weaponOptionStatus;
        self->weapon.attack += int16_t(Member(SetLevelUpValueFrame, summed.values[0], frame + 0x68));
        int attackMax = int16_t(weaponData->attackMax);
        if (attackMax < int16_t(self->weapon.attack))
            self->weapon.attack = attackMax;
        self->weapon.endurance += int16_t(Member(SetLevelUpValueFrame, summed.values[1], frame + 0x6a));
        if (int16_t(self->weapon.endurance) >= 100)
            self->weapon.endurance = 99;
        self->weapon.speed += int16_t(Member(SetLevelUpValueFrame, summed.values[2], frame + 0x6c));
        if (int16_t(self->weapon.speed) >= 100)
            self->weapon.speed = 99;
        self->weapon.magic += int16_t(Member(SetLevelUpValueFrame, summed.values[3], frame + 0x6e));
        int magicMax = int16_t(weaponData->magicMax);
        if (magicMax < int16_t(self->weapon.magic))
            self->weapon.magic = magicMax;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<CWeaponLevelUp> weaponLevelUp2(i2 + self.address);
            int n2 = weaponLevelUp2.address + 23;
            int n3 = int8_t(weaponLevelUp2->weapon.elementValues[0]) + int8_t(Pointer<AttachList>(i2 + (frame + 0))->elements[96]);
            if (n3 >= 99)
                Member(CWeaponLevelUp, weapon.elementValues[0], uint32_t(n2)) = 99;
            else
                Member(CWeaponLevelUp, weapon.elementValues[0], uint32_t(n2)) = n3;
        }
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            Pointer<CWeaponLevelUp> weaponLevelUp3(i3 + self.address);
            int n4 = weaponLevelUp3.address + 28;
            int n5 = int8_t(weaponLevelUp3->weapon.vsValues[0]) + int8_t(Pointer<AttachList>(i3 + (frame + 0))->vsValues[96]);
            if (n5 >= 99)
                Member(CWeaponLevelUp, weapon.vsValues[0], uint32_t(n4)) = 99;
            else
                Member(CWeaponLevelUp, weapon.vsValues[0], uint32_t(n4)) = n5;
        }
        if (int16_t(self->weapon.maxWhp) >= 99)
            self->weapon.maxWhp = 99;
        memset(self.address + 4844, 0, 10);
        memset(self.address + 4854, 0, 10);
        int i4 = 0;
        for (int i5 = 0; turn(i5 < 5); i5++)
        {
            int n6 = i5 << 5;
            Pointer<CWeaponLevelUp> weaponLevelUp4(n6 + self.address);
            int n7 = weaponLevelUp4.address + 40;
            int itemId = int16_t(weaponLevelUp4->weapon.attach[0].itemId);
            if (itemId >= 81)
            {
                Pointer<CWeaponLevelUp> weaponLevelUp5((i4 << 1) + self.address);
                int n8 = weaponLevelUp5.address + 4844;
                weaponLevelUp5->attachItems[0] = itemId;
                int n9 = weaponLevelUp5.address + 4854;
                weaponLevelUp5->attachValues[0] = 0;
                int attachItems = int16_t(weaponLevelUp5->attachItems[0]);
                if (attachItems >= 91 && attachItems < 95)
                    Element(CWeaponLevelUp, attachValues, uint32_t(n9)) = *Pointer<uint16_t>((int16_t(Member(CWeaponLevelUp, weapon.attach[0].itemId, uint32_t(n7))) << 1) + weaponLevelUp4.address - 134);
                if (int16_t(Element(CWeaponLevelUp, attachItems, uint32_t(n8))) == 90)
                    Element(CWeaponLevelUp, attachValues, uint32_t(n9)) = Pointer<CWeaponLevelUp>(n6 + self.address)->weapon.attach[0].weaponId;
                i4++;
            }
        }
        memset(self->weaponHave + 40, 0, 192);
        memset(self.address + 40, 0, 192);
        for (int i6 = 0; turn(i6 < 6); i6++)
            Pointer<AttachList>((i6 << 5) + self->weaponHave + 40)->itemId = 65535;
        int n10 = 0;
        int i7 = 0;
        for (;;)
        {
            if (i7 >= 5)
            {
                memcpy(self->weaponHave, self.address, 248);
                self->scene = 1;
                return;
            }
            loopTurned();
            int slots = int8_t(Pointer<WeaponData>(i7 + weaponData.address)->slots[0]);
            if (slots > 0 && slots != 2)
            {
                if (n10)
                    Pointer<CWeaponLevelUp>(i7 + self.address)->weapon.attachBytes[0] = 0;
                else if (rand() % 50 == 5)
                {
                    Pointer<CWeaponLevelUp>(i7 + self.address)->weapon.attachBytes[0] = 3;
                    n10 = 1;
                }
                else
                    Pointer<CWeaponLevelUp>(i7 + self.address)->weapon.attachBytes[0] = 0;
            }
            i7++;
        }
    }

    // CWeaponLevelUp::SetLevelUpWeaponData(): it calls GetWeaponData, rand.
    DC_FUNCTION(0x236770, "SetLevelUpWeaponData__14CWeaponLevelUpFv", void, CWeaponLevelUp_SetLevelUpWeaponData, (Pointer<CWeaponLevelUp> self))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(Pointer<WeaponHave>(self->weaponHave)->weaponId)));
        Pointer<WeaponHave> weaponHave(self->weaponHave);
        weaponHave->attack++;
        Pointer<WeaponHave> weaponHave2(self->weaponHave);
        int n = weaponHave2.address + 4;
        int attackMax = int16_t(weaponData->attackMax);
        if (attackMax < int16_t(weaponHave2->attack))
            Member(WeaponHave, attack, uint32_t(n)) = attackMax;
        Pointer<WeaponHave> weaponHave3(self->weaponHave);
        weaponHave3->endurance++;
        Pointer<WeaponHave> weaponHave4(self->weaponHave);
        int n2 = weaponHave4.address + 6;
        if (int16_t(weaponHave4->endurance) >= 100)
            Member(WeaponHave, endurance, uint32_t(n2)) = 99;
        Pointer<WeaponHave> weaponHave5(self->weaponHave);
        weaponHave5->speed++;
        Pointer<WeaponHave> weaponHave6(self->weaponHave);
        int n3 = weaponHave6.address + 8;
        if (int16_t(weaponHave6->speed) >= 100)
            Member(WeaponHave, speed, uint32_t(n3)) = 99;
        Pointer<WeaponHave> weaponHave7(self->weaponHave);
        weaponHave7->magic++;
        Pointer<WeaponHave> weaponHave8(self->weaponHave);
        int n4 = weaponHave8.address + 10;
        int magicMax = int16_t(weaponData->magicMax);
        if (magicMax < int16_t(weaponHave8->magic))
            Member(WeaponHave, magic, uint32_t(n4)) = magicMax;
        int n5 = self->weaponHave + 12;
        int rand2 = rand();
        Member(WeaponHave, maxWhp, uint32_t(n5)) = int16_t(Member(WeaponHave, maxWhp, uint32_t(n5))) + 1 + rand2 % 3;
        Pointer<WeaponHave> weaponHave9(self->weaponHave);
        int n6 = weaponHave9.address + 12;
        if (int16_t(weaponHave9->maxWhp) >= 100)
            Member(WeaponHave, maxWhp, uint32_t(n6)) = 99;
        Pointer<WeaponHave>(self->weaponHave)->abs = 0;
    }

    // CWeaponLevelUp::SetBuildUp(WEAPON_HAVE *, CCharacter *, i *): it calls CWeaponLevelUp::CMenuEffectDataLoad,
    // memcpy, SetWeaponBuildValue, ClearFishMardanGarayanNum, printf.
    DC_FUNCTION(0x236c30, "SetBuildUp__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_SetBuildUp, (Pointer<CWeaponLevelUp> self, Pointer<WeaponHave> a1, int a2, int a3, int a4))
    {
        if (!a1)
            return;
        self->textureGroup = a4;
        self->kind = 2;
        self->scene = 7;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, int16_t(self->kind));
        self->word12D8 = a2;
        self->weaponHave = a1.address;
        memcpy(self.address, self->weaponHave, 248);
        SetWeaponBuildValue(self, int16_t(self->weaponIndex));
        int weaponId = int16_t(a1->weaponId);
        if (weaponId != 278 && weaponId != 279)
            return;
        ClearFishMardanGarayanNum();
        printf(int(0x29f410));
    }

    // CWeaponLevelUp::WepRecover(WEAPON_HAVE *, CCharacter *, i *): it calls CWeaponLevelUp::CMenuEffectDataLoad.
    DC_FUNCTION(0x236d00, "WepRecover__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_WepRecover, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4))
    {
        if (!a1)
            return;
        if (!a2)
            return;
        if (!a3)
            return;
        self->textureGroup = a4;
        self->kind = 3;
        self->scene = 10;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, int16_t(self->kind));
        self->word12D8 = a2;
        self->weaponHave = a1;
    }

    // CWeaponLevelUp::CureEffect(int, int, i *, int): it calls CWeaponLevelUp::CMenuEffectDataLoad.
    DC_FUNCTION(0x236d90, "CureEffect__14CWeaponLevelUpFiiP1ii", void, CWeaponLevelUp_CureEffect, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4, int a5))
    {
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, a5);
        self->textureGroup = a4;
        self->kind = a5;
        self->scene = ((int16_t(self->kind) - 4) << 1) + 12;
        self->motionNo = int16_t(self->kind) - 4;
        if (a5 == 13)
            self->motionNo = 2;
        else
        {
            if (int16_t(self->kind) >= 7)
                self->motionNo--;
            if (int16_t(self->kind) >= 10)
                self->motionNo--;
        }
        self->cureX = Float(a1).bits;
        self->cureY = Float(a2).bits;
    }

    // CWeaponLevelUp::InitSnd(): a leaf (no calls).
    DC_FUNCTION(0x236e90, "InitSnd__14CWeaponLevelUpFv", void, CWeaponLevelUp_InitSnd, (Pointer<CWeaponLevelUp> self))
    {
        self->bgmRestore = 65535;
        self->bgmVolume = 0;
        self->bgmTarget = 0;
        self->bgmStep = 0;
    }

    // CWeaponLevelUp::SetSnd(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x236eb0, "SetSnd__14CWeaponLevelUpFiii", void, CWeaponLevelUp_SetSnd, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3))
    {
        self->bgmRestore = a1;
        self->bgmVolume = self->bgmRestore;
        self->bgmTarget = a2;
        if (a2 < a1)
            self->bgmStep = 0 - a3;
        if (a1 >= a2)
            return;
        self->bgmStep = a3;
    }

    // CWeaponLevelUp::StepSnd(): it calls SndSetBgmVol.
    DC_FUNCTION(0x236ef0, "StepSnd__14CWeaponLevelUpFv", void, CWeaponLevelUp_StepSnd, (Pointer<CWeaponLevelUp> self))
    {
        int bgmStep = int16_t(self->bgmStep);
        if (!bgmStep)
            return;
        self->bgmVolume += bgmStep;
        SndSetBgmVol(int16_t(self->bgmVolume));
        if (int16_t(self->bgmStep) > 0)
        {
            int bgmTarget = int16_t(self->bgmTarget);
            if (int16_t(self->bgmVolume) >= bgmTarget)
            {
                self->bgmVolume = bgmTarget;
                self->bgmStep = 0;
            }
        }
        if (int16_t(self->bgmStep) >= 0)
            return;
        int bgmTarget2 = int16_t(self->bgmTarget);
        if (bgmTarget2 < int16_t(self->bgmVolume))
            return;
        self->bgmVolume = bgmTarget2;
        self->bgmStep = 0;
    }

    // CWeaponLevelUp::CheckSnd(): it calls printf, SndGetBgmVol, SndSetBgmVol, CWeaponLevelUp::InitSnd.
    DC_FUNCTION(0x236f90, "CheckSnd__14CWeaponLevelUpFv", void, CWeaponLevelUp_CheckSnd, (Pointer<CWeaponLevelUp> self))
    {
        printf(int(0x29f428));
        if (int16_t(self->bgmRestore) > 0 || self->bgmStep)
        {
            int sndGetBgmVol = SndGetBgmVol();
            if (sndGetBgmVol != int16_t(self->bgmVolume))
                SndSetBgmVol(sndGetBgmVol);
        }
        CWeaponLevelUp_InitSnd(self);
    }

    // CWeaponLevelUp::DrawMes(): it calls GetCommonItemInfo, ClsMes::MakeMesWin, MenuTextureReload, DrawMenuClsMes.
    DC_FUNCTION(0x237ca0, "DrawMes__14CWeaponLevelUpFv", void, CWeaponLevelUp_DrawMes, (Pointer<CWeaponLevelUp> self))
    {
        Frame<0x40> frame;
        if (self->busy)
            return;
        if (int16_t(self->kind) == -1)
            return;
        int scene = int16_t(self->scene);
        if (uint32_t(scene) < 8)
        {
            jumpTable();
            switch (scene)
            {
            case 3:
            case 6:
                break;
            default:
                return;
            }
        }
        int half12E2 = 0;
        *Pointer<uint64_t>(frame + 0x30) = *Pointer<uint64_t>(0x2a21e0);
        *Pointer<uint64_t>(frame + 0x38) = *Pointer<uint64_t>(0x2a21e8);
        if (scene != 25)
        {
            if (scene != 31)
            {
                if (scene != 27)
                {
                    if (scene != 29)
                    {
                        if (scene != 23)
                        {
                            if (scene != 21)
                            {
                                if (scene != 11)
                                {
                                    if (scene != 9)
                                    {
                                        if (scene != 6)
                                        {
                                            if (scene == 3)
                                            {
                                                half12E2 = 400;
                                                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(int16_t(self->weapon.weaponId)));
                                                Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(commonItemInfo->message) + 100;
                                                Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38) = int16_t(self->weapon.level) + 1;
                                            }
                                        }
                                        else
                                        {
                                            half12E2 = 401;
                                            Pointer<ItemInfo> commonItemInfo2(GetCommonItemInfo(int16_t(self->breakRecord.weaponId)));
                                            Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(commonItemInfo2->message) + 100;
                                            Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38) = int8_t(self->breakRecord.weaponLevel);
                                        }
                                    }
                                    else
                                    {
                                        half12E2 = 402;
                                        Pointer<ItemInfo> commonItemInfo3(GetCommonItemInfo(int16_t(Pointer<WeaponHave>(self->weaponHave)->weaponId)));
                                        Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(commonItemInfo3->message) + 100;
                                        Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38) = 0;
                                    }
                                }
                                else
                                {
                                    half12E2 = 403;
                                    Pointer<ItemInfo> commonItemInfo4(GetCommonItemInfo(int16_t(Pointer<WeaponHave>(self->weaponHave)->weaponId)));
                                    Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(commonItemInfo4->message) + 100;
                                    Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38) = int16_t(Pointer<WeaponHave>(self->weaponHave)->level);
                                }
                            }
                            else
                            {
                                half12E2 = 404;
                                Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(self->half12E2) + 50;
                                Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38) = self->word12E4;
                            }
                        }
                        else
                            half12E2 = int16_t(self->half12E2);
                    }
                    else
                    {
                        half12E2 = 405;
                        Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(self->half12E2) + 50;
                    }
                }
                else
                {
                    half12E2 = 406;
                    Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(self->half12E2) + 50;
                }
            }
            else
            {
                half12E2 = 407;
                Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38) = self->word12E4;
            }
        }
        else
        {
            half12E2 = 408;
            Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) = int16_t(self->half12E2) + 50;
        }
        if (commonMenuMes1().mesId != half12E2 || commonMenuMes1().textVars[0] != Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30) || commonMenuMes1().numbers[0] != Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38))
        {
            commonMenuMes1().numberSigned = 1;
            commonMenuMes1().numberZero = 0;
            commonMenuMes1().numberNarrow = 0;
            commonMenuMes1().anchorMode = 0;
            int scene2 = int16_t(self->scene);
            if (scene2 == 29 || scene2 == 27 || scene2 == 31 || scene2 == 21 || scene2 == 23)
            {
                commonMenuMes1().numberSigned = 0;
                commonMenuMes1().numberZero = 1;
                commonMenuMes1().anchorMode = 5;
            }
            commonMenuMes1().textVars[0] = Member(WeaponLevelUpDrawMesFrame, textVar, frame + 0x30);
            commonMenuMes1().numbers[0] = Member(WeaponLevelUpDrawMesFrame, number, frame + 0x38);
            commonMenuMes1().mesId = -1;
            ClsMes_MakeMesWin(0x1da0b90, half12E2);
        }
        commonMenuMes1().fitToText = 1;
        MenuTextureReload(commonMenuMes1().fontTexture);
        int n = 356;
        int scene3 = int16_t(self->scene);
        if (scene3 == 29 || scene3 == 27 || scene3 == 31 || scene3 == 23 || scene3 == 21)
            n = 256;
        if (int16_t(self->kind) == 3)
        {
            commonMenuMes1().numberSigned = 1;
            commonMenuMes1().numberZero = 0;
            commonMenuMes1().numberNarrow = 0;
            n = 256;
            commonMenuMes1().anchorMode = 5;
        }
        DrawMenuClsMes(0x1da0b90, n, 150);
    }
}
