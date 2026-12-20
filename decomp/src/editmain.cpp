// The town editor's frame (MainEditMode): the map's lights (the debug light's when on, else from the time of day), the
// water, the wind from the left stick turned by the camera's angle, the four villagers' steps, the map's object
// animations (those whose map flag is on), the clock (the day counting on or off by a key, an hour on or back by keys,
// the next whole hour by a key, a stopped clock for an indoor map), a new part of the day's banner (or, on the first
// four maps, the day stopped), the music and ambient sound by the time, each frame one of 24 houses' four frames with
// their "win1"/"win2" windows lit or dark by the night, and two of the map's timed parts each frame shown or hidden by
// the hour. Its three function statics and their guards left guest RAM for the native world (world.h: editModeDayOn,
// editModeWindow, editModeTimed). The town editor's textures and models (LoadTexture). The day's banner
// (EdStartDrawDay, EdInitDrawDay, DrawDay): its timer and shown flag left guest RAM (world.h: edDayTimer, edDayShown).
// The cursor (MoveEditCursor): its two function statics and their guards left guest RAM (world.h: editCursorZoom,
// editCursorStatic).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t sbyte(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }

        constexpr uint32_t kPad = 0x1cbc540, kWind = 0x1d1b520, kGetNowTime = 0x157bd0, kSetNowTime = 0x157bc0,
                           kAddNowTime = 0x157be0, kEdGetTime = 0x187e60, kCos = 0x11d6b0, kSin = 0x11d8a0,
                           kDown2 = 0x12b8b0, kOn2 = 0x12b840, kFrameOnOff = 0x17dd40;
    }

    // void MainEditMode(): sp + 0x60 the map's wind vector, sp + 0x70 the wind's direction, sp + 0x80 / + 0x90 the
    // frame names; s0 the clock unchanged (then the loops' counter), s1 the hour, s2 an hour key pressed.
    DC_ROUTINE(0x17dea0, "MainEditMode__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto saveData = [&] { r[4].ud[0] = sx(world().saveDataPtr); };
        const auto pad = [&](uint32_t target, uint32_t button, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = button;
            return call.callGuest(8, target, ret);
        };
        switch (call.from)
        {
        case 0x17def0: goto ambient;
        case 0x17df00: goto lit;
        case 0x17df20: goto lit;
        case 0x17df2c: goto water;
        case 0x17df40: goto vector;
        case 0x17df74: goto stick;
        case 0x17df84: goto stickX;
        case 0x17df98: goto stickY;
        case 0x17dfac: goto angle;
        case 0x17dfbc: goto cos1;
        case 0x17dfcc: goto sin1;
        case 0x17dfec: goto cos2;
        case 0x17dffc: goto sin2;
        case 0x17e030: goto dirSet;
        case 0x17e044: goto velocitySet;
        case 0x17e054: goto windStepped;
        case 0x17e070: goto villager;
        case 0x17e090: goto villagerStepped;
        case 0x17e0ac: goto anime;
        case 0x17e0dc: goto flag;
        case 0x17e0f0: goto animeNext;
        case 0x17e11c: goto nowTime;
        case 0x17e130: goto hour;
        case 0x17e140: goto nowTime2;
        case 0x17e164: goto timeSet;
        case 0x17e18c: goto config;
        case 0x17e1e4: goto counted;
        case 0x17e1f8: goto dayKey;
        case 0x17e24c: goto hourOn;
        case 0x17e264: goto hourOnAdded;
        case 0x17e278: goto hourBack;
        case 0x17e290: goto hourBackAdded;
        case 0x17e2a8: goto nextKey;
        case 0x17e2bc: goto whole;
        case 0x17e310: goto nextSet;
        case 0x17e31c: goto nowTime3;
        case 0x17e344: goto indoor;
        case 0x17e350: goto newHour;
        case 0x17e39c: goto sound;
        case 0x17e3c0: goto stepped;
        case 0x17e3e8: goto ambientSound;
        case 0x17e3fc: goto ambientSound;
        case 0x17e408: goto window;
        case 0x17e414: goto night;
        case 0x17e490: goto frame;
        case 0x17e4d0: goto frameOn;
        case 0x17e4e4: goto frameNext;
        case 0x17e548: goto timed;
        case 0x17e59c: goto checked;
        case 0x17e5cc: goto timedNext;
        case 0x17e5ec: goto found;
        default: break;
        }
        call.open(0xa0, saves);
        local(0xc) = f[23];
        local(8) = f[22];
        local(4) = f[21];
        local(0) = f[20];
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).lightChanged);
        if (r[2].ud[0] == 0)
        {
            f[12] = world().editNowTime;
            r[4].ud[0] = sx(world().edDrawSwitches[3]);
            r[5].ud[0] = sx(world().editMapList);
            r[6].ud[0] = sx(w.edSky5Frame);
            if (call.callGuest(8, 0x188d50, 0x17df20)) // EdSetLightParam
                return;
        }
        else
        {
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(0x1d3d500);
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(0x1d3d540);
            if (call.callGuest(8, 0x12dc20, 0x17def0)) // MGSetPLight
                return;
        ambient:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(0x1d3d580);
            if (call.callGuest(8, 0x12dd00, 0x17df00)) // MGSetAmbient
                return;
        }
    lit:
        r[4].ud[0] = sx(world().editGround);
        if (call.callGuest(8, 0x1a3150, 0x17df2c)) // CEditGround::StepWater
            return;
    water:
        r[2].ud[0] = sx(world().editMapList);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(r[2].uw[0] + 0x60);
        if (call.callGuest(8, 0x121830, 0x17df40)) // sceVu0CopyVector
            return;
    vector:
        r[1].ud[0] = 0x1d40000;
        f[1] = edEventInfo(call.ram).windW;
        f[0] = 0;
        {
            const bool le = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(le);
            if (le)
                goto stick;
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1d40000;
        r[5].ud[0] = sx(0x1d3d400);
        if (call.callGuest(8, 0x121830, 0x17df74))
            return;
    stick:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b790, 0x17df84)) // CGamePad::GetLXf2
            return;
    stickX:
        f[21] = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b7d0, 0x17df98)) // CGamePad::GetLYf2
            return;
    stickY:
        f[22] = f[0];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = sx(0x1d34540);
        if (call.callGuest(8, 0x124b40, 0x17dfac)) // CCameraFollow::GetAngle
            return;
    angle:
        f[23] = f[0];
        f[12] = f[23];
        if (call.callGuest(8, kCos, 0x17dfbc))
            return;
    cos1:
        f[20] = bozo::fmul(call.ctx, f[21], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, kSin, 0x17dfcc))
            return;
    sin1:
        f[0] = bozo::fmul(call.ctx, f[22], f[0]);
        f[1] = bozo::fadd(call.ctx, f[20], f[0]);
        f[0] = local(0x60);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        local(0x70) = f[0];
        f[12] = f[23];
        if (call.callGuest(8, kCos, 0x17dfec))
            return;
    cos2:
        f[20] = bozo::fmul(call.ctx, f[22], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, kSin, 0x17dffc))
            return;
    sin2:
        f[0] = bozo::fmul(call.ctx, f[21], f[0]);
        f[1] = bozo::fsub(call.ctx, f[20], f[0]);
        f[0] = local(0x68);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        local(0x78) = f[0];
        f[0] = local(0x64);
        local(0x74) = f[0];
        local(0x7c) = 0;
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(kWind);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x13b480, 0x17e030)) // CWind::SetDir
            return;
    dirSet:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(kWind);
        f[12] = local(0x6c);
        if (call.callGuest(8, 0x13b4b0, 0x17e044)) // CWind::SetVelocity
            return;
    velocitySet:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(kWind);
        if (call.callGuest(8, 0x13b530, 0x17e054)) // CWind::Step
            return;
    windStepped:
        r[2].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(kWind);
        r[2].ud[0] = sx(world().edChara);
        DC_FIELD(CMainChara, clothWind, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[16] = {};
        goto villagersTest;
    villager:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], 0x11b0);
        r[2].ud[0] = sx(w.edVillagers);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 8));
        if (call.callGuest(8, r[25].uw[0], 0x17e090)) // the villager's Step
            return;
    villagerStepped:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    villagersTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17e070))
                return;
            goto villager;
        }
        r[16] = {};
        goto animesTest;
    anime:
        r[2].ud[0] = sx(r[16].uw[0] * 0x90);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x1a260;
        r[17].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(DC_FIELD(OBJ_ANIME_SEQ, word88, call.ram, r[17].uw[0]));
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.callGuest(8, 0x178050, 0x17e0dc)) // EdGetMapFlag
                return;
        flag:
            if (r[2].ud[0] != 0)
                goto animeNext;
        }
        r[4] = r[17];
        if (call.callGuest(8, 0x1661e0, 0x17e0f0)) // ObjAnimePlay
            return;
    animeNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    animesTest:
        r[3].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x5dc0));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17e0ac))
                return;
            goto anime;
        }
        saveData();
        if (call.callGuest(8, kGetNowTime, 0x17e11c)) // CSaveData::GetNowTime
            return;
    nowTime:
        f[20] = f[0];
        r[16].ud[0] = 1;
        f[12] = world().editNowTime;
        if (call.callGuest(8, kEdGetTime, 0x17e130))
            return;
    hour:
        r[17] = r[2];
        saveData();
        if (call.callGuest(8, kGetNowTime, 0x17e140))
            return;
    nowTime2:
        f[12] = world().editNowTime;
        {
            const bool eq = bozo::ps2f::eq(f[12], f[0]);
            call.leaveCondition(eq);
            if (!eq)
                r[16] = {};
        }
        saveData();
        if (call.callGuest(8, kSetNowTime, 0x17e164)) // CSaveData::SetNowTime
            return;
    timeSet:
        r[2].ud[0] = sbyte(w.editModeDayOnStarted);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            w.editModeDayOn = 1;
            w.editModeDayOnStarted = 1;
        }
        f[21] = gpWord(call, -0x7cb4);
        saveData();
        if (call.callGuest(8, 0x157b30, 0x17e18c)) // CSaveData::GetConfigData
            return;
    config:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x40000000;
            f[0] = 0x40000000; // 2.0f
            f[21] = bozo::fdiv(call.ctx, f[21], f[0]);
        }
        r[2].ud[0] = sx(world().edStopDay);
        if (r[2].ud[0] != 0)
            f[21] = 0;
        r[2].ud[0] = sx(w.editModeDayOn);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                saveData();
                f[12] = f[21];
                if (call.callGuest(8, kAddNowTime, 0x17e1e4)) // CSaveData::AddNowTime
                    return;
            }
        }
    counted:
        if (pad(kDown2, 0x4000, 0x17e1f8)) // CGamePad::Down2
            return;
    dayKey:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.editModeDayOn);
            r[2].ud[0] = r[2].ud[0] != 0 ? 0 : 1;
            w.editModeDayOn = r[2].uw[0];
        }
        f[1] = world().editNowTime;
        r[2].ud[0] = 0x41400000;
        f[0] = 0x41400000; // 12.0f
        {
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (!lt)
                world().editNowTime = 0;
        }
        if (pad(kOn2, 0x2000, 0x17e24c)) // CGamePad::On2
            return;
    hourOn:
        if (r[2].ud[0] != 0)
        {
            saveData();
            f[12] = gpWord(call, -0x7cb0);
            if (call.callGuest(8, kAddNowTime, 0x17e264))
                return;
        }
    hourOnAdded:
        if (pad(kOn2, 0x8000, 0x17e278))
            return;
    hourBack:
        if (r[2].ud[0] != 0)
        {
            saveData();
            f[12] = gpWord(call, -0x7cac);
            if (call.callGuest(8, kAddNowTime, 0x17e290))
                return;
        }
    hourBackAdded:
        r[18] = {};
        if (pad(kDown2, 0x1000, 0x17e2a8))
            return;
    nextKey:
        if (r[2].ud[0] != 0)
        {
            f[12] = world().editNowTime;
            if (call.callGuest(8, 0x1110b0, 0x17e2bc)) // fptosi
                return;
        whole:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            f[1] = bozo::fadd(call.ctx, f[0], f[1]);
            world().editNowTime = f[1];
            r[2].ud[0] = 0x41400000;
            f[0] = 0x41400000;
            {
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (!lt)
                    world().editNowTime = 0;
            }
            r[18].ud[0] = 1;
            saveData();
            f[12] = world().editNowTime;
            if (call.callGuest(8, kSetNowTime, 0x17e310))
                return;
        }
    nextSet:
        saveData();
        if (call.callGuest(8, kGetNowTime, 0x17e31c))
            return;
    nowTime3:
        world().editNowTime = f[0];
        r[2].ud[0] = sx(world().editMapList);
        r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, r[2].uw[0]));
        if (r[2].ud[0] != 0)
        {
            world().editNowTime = 0;
            saveData();
            f[12] = f[20];
            if (call.callGuest(8, kSetNowTime, 0x17e344))
                return;
        }
    indoor:
        f[12] = world().editNowTime;
        if (call.callGuest(8, kEdGetTime, 0x17e350))
            return;
    newHour:
        if (r[16].ud[0] == 0)
            goto sound;
        r[3].ud[0] = sx(w.editModeDayOn);
        if (r[3].ud[0] == 0 || r[17].ud[0] == r[2].ud[0] || r[18].ud[0] != 0)
            goto sound;
        r[2].ud[0] = sx(world().mapNo);
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            world().edStopDay = 1;
            goto sound;
        }
        if (call.callGuest(8, 0x17d010, 0x17e39c)) // EdStartDrawDay
            return;
    sound:
        r[3].ud[0] = sx(world().gameMode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(0x1dabc10);
            r[5].ud[0] = 0x3c;
            if (call.callGuest(8, 0x2356d0, 0x17e3c0)) // CMenuItemStep::LoopStep
                return;
        stepped:
            r[2].ud[0] = sx(world().soundOffCount);
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = sx(world().editMapList);
                r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, r[2].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    f[12] = world().editNowTime;
                    if (call.callGuest(8, 0x171480, 0x17e3e8)) // EdSetBgmVol
                        return;
                }
                else
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x159b30, 0x17e3fc)) // SndBgmPlay
                        return;
                }
            ambientSound:
                f[12] = world().editNowTime;
                if (call.callGuest(8, 0x177720, 0x17e408)) // PlayAmbient
                    return;
            }
        }
    window:
        f[12] = world().editNowTime;
        if (call.callGuest(8, kEdGetTime, 0x17e414))
            return;
    night:
        r[3].ud[0] = r[2].ud[0] ^ 2;
        r[4].ud[0] = r[3].ud[0] < 1 ? 1 : 0;
        r[3].ud[0] = sbyte(w.editModeWindowStarted);
        if (r[3].ud[0] == 0)
        {
            w.editModeWindow = 0;
            r[3].ud[0] = 1;
            w.editModeWindowStarted = 1;
        }
        r[17].ud[0] = 1;
        r[18].ud[0] = 2;
        if (r[4].ud[0] != 0)
        {
            r[17] = r[18];
            r[18].ud[0] = 1;
        }
        for (const auto [name, at] : {std::pair<uint32_t, uint32_t>{0x269460, 0x80}, {0x269470, 0x90}}) // "win1"
        {
            r[3].ud[0] = 0x270000;
            r[3].ud[0] = sx(name);
            r[5].ud[0] = sx(call.sp() + at);
            r[4].ud[0] = *Ptr<uint64_t>{call.ram, r[3].uw[0]};
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0] + 8}));
            *Ptr<uint64_t>{call.ram, r[5].uw[0]} = r[4].ud[0];
            *Ptr<uint16_t>{call.ram, r[5].uw[0] + 8} = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[16] = {};
        goto framesTest;
    frame:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.editModeWindow) * 0x2a0);
        r[2].ud[0] = sx(w.edBuildParts);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[19].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6] = r[17];
        if (call.callGuest(8, kFrameOnOff, 0x17e4d0)) // FrameOnOff
            return;
    frameOn:
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6] = r[18];
        if (call.callGuest(8, kFrameOnOff, 0x17e4e4))
            return;
    frameNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    framesTest:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17e490))
                return;
            goto frame;
        }
        w.editModeWindow = w.editModeWindow + 1;
        r[3].ud[0] = sd(sx(w.editModeWindow)) < 24 ? 1 : 0;
        if (r[3].ud[0] == 0)
            w.editModeWindow = 0;
        r[3].ud[0] = sbyte(w.editModeTimedStarted);
        if (r[3].ud[0] == 0)
        {
            w.editModeTimed = 0;
            r[3].ud[0] = 1;
            w.editModeTimedStarted = 1;
        }
        r[3].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x22260;
        r[16].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[17] = {};
        goto timedTest;
    timed:
        r[4].ud[0] = sx(w.editModeTimed);
        r[3].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x5db4));
        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
            w.editModeTimed = 0;
        r[3].ud[0] = sx(w.editModeTimed << 5);
        r[18].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sbyte(*Ptr<uint8_t>{call.ram, r[18].uw[0]});
        if (r[3].ud[0] != 0)
        {
            r[19].ud[0] = 1;
            f[12] = world().editNowTime;
            f[13] = word(call, r[18].uw[0] + 0x18);
            f[14] = word(call, r[18].uw[0] + 0x1c);
            if (call.callGuest(8, 0x187dd0, 0x17e59c)) // EdCheckTime
                return;
        checked:
            if (r[2].ud[0] == 0)
                r[19].ud[0] = 2;
            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                r[6] = r[19];
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
                if (call.callGuest(8, r[25].uw[0], 0x17e5cc)) // the model's show / hide
                    return;
                goto timedNext;
            }
            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x17e5ec)) // CFrame::SearchFrame
                    return;
            found:
                if (r[2].ud[0] != 0)
                    *Ptr<uint16_t>{call.ram, r[2].uw[0] + 0xb0} = static_cast<uint16_t>(r[19].uw[0]);
            }
        }
    timedNext:
        r[17].ud[0] = sx(r[17].uw[0] + 1);
        w.editModeTimed = w.editModeTimed + 1;
        r[3].ud[0] = sx(w.editModeTimed);
    timedTest:
        r[3].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17e548))
                return;
            goto timed;
        }
        f[23] = local(0xc);
        f[22] = local(8);
        f[21] = local(4);
        f[20] = local(0);
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x17dea0, 0x17def0, 0x17df00, 0x17df20, 0x17df2c, 0x17df40, 0x17df74, 0x17df84, 0x17df98, 0x17dfac,
               0x17dfbc, 0x17dfcc, 0x17dfec, 0x17dffc, 0x17e030, 0x17e044, 0x17e054, 0x17e070, 0x17e090, 0x17e0ac,
               0x17e0dc, 0x17e0f0, 0x17e11c, 0x17e130, 0x17e140, 0x17e164, 0x17e18c, 0x17e1e4, 0x17e1f8, 0x17e24c,
               0x17e264, 0x17e278, 0x17e290, 0x17e2a8, 0x17e2bc, 0x17e310, 0x17e31c, 0x17e344, 0x17e350, 0x17e39c,
               0x17e3c0, 0x17e3e8, 0x17e3fc, 0x17e408, 0x17e414, 0x17e490, 0x17e4d0, 0x17e4e4, 0x17e548, 0x17e59c,
               0x17e5cc, 0x17e5ec);

    // void LoadTexture(): the town editor's textures and models, put after the edit allocator's (0x1D3A050) used part:
    // CTextureManager::Initialize (0x3FE0 entries) and SetBuffer (320000 bytes there); the message window's pack
    // (meswin/mes_tex.pak: gaiji, fuki256, syst04 into 0x2694E0's 3 entries), the system pack (gedit/system/
    // esys_%d.pak by the language, gp - 0x7968, when not 0: its e01t02 and cursor images entered), the 24 entries at
    // 0x269580 (system, pause, s_eff, whatsday, ankfont); the five models (cursor01, cursor02 at 2.5, bic: attribute
    // 0x200, world.h: edNameMarkModel, edArrowModel, edPointCursorModel; ibox_0 at edIbox0Model and ibox_1
    // (edIbox1Model), attribute 0x44 when loaded) from the edit models' allocator (0x1D3A080); "s_ef01" (0x1D35768, its
    // rect 32 x 32, two words 1); the map's img.pak (GetEditDataDir): "stayframe" (world.h: stayFrameTexture), its
    // images by the map's list (gp - 0x6FA0's names at + 0x9E0, 72 apart) and its texture animations (texanime.cfg, 64
    // slots at 0x1D35E50) - or, without the pack, the list's images from the load buffer and no animations. The
    // textures' used part (0x1C7A6A8..) taken from the edit allocator (aligned to 64). 0.
    DC_ROUTINE(0x180c00, "LoadTexture__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                     {17, 0x10}, {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kGetPackFile = 0x13f720, kLoadFile = 0x13f360, kVsync = 0x153f70,
                           kEnterImg = 0x132ba0, kBlock2 = 0x133f20, kMds = 0x1262b0, kSetAttr = 0x128b50,
                           kGetTexture = 0x1312d0, kAnime = 0x1d35c60, kAnimeData = 0x1d35e50;
        // The pack's files: their names, where their entries' file words are (sp + at) and the call's return.
        static constexpr uint32_t kMes[3][3] = {{0x29ae78, 0x84, 0x180cd0}, {0x29ae88, 0x90, 0x180cec},
                                                {0x29ae98, 0x9c, 0x180d08}};
        static constexpr uint32_t kSys[5][3] = {{0x29aef0, 0x130, 0x180e48}, {0x29af00, 0x13c, 0x180e64},
                                                {0x29ae08, 0x148, 0x180e80}, {0x29ae18, 0x154, 0x180e9c},
                                                {0x29af10, 0x160, 0x180eb8}};
        uint32_t n = 0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
        // GetPackFile(the load buffer, name, 0).
        const auto packFile = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kGetPackFile, ret);
        };
        // One 32-byte step of a table copy (r6 from, r5 to, r4 the pairs left).
        const auto pair = [&] {
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, r[6].uw[0] + 0x10, &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, r[5].uw[0] + 0x10, &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            return sd(r[4].ud[0]) > 0;
        };
        // CTextureManager::EnterIMGFile(the textures, the file in v0, -1, 0, 0).
        const auto enterImg = [&](uint32_t ret) {
            r[3].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = r[2];
            r[6].ud[0] = sx(0xffffffff);
            r[7] = {};
            r[8] = {};
            return call.callGuest(8, kEnterImg, ret);
        };
        // LoadMDSFile(the file in v0, the edit models' allocator, 0, 0, 0).
        const auto mds = [&](uint32_t ret) {
            r[4] = r[2];
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(0x1d3a080);
            r[6] = {};
            r[7] = {};
            r[8] = {};
            return call.callGuest(8, kMds, ret);
        };
        // CFrame::SetAttr(frame, the attribute at sp + 0x400, 1, 0x200).
        const auto hide = [&](uint32_t frame, uint32_t ret) {
            r[4].ud[0] = sx(frame);
            r[5].ud[0] = sx(call.sp() + 0x400);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x200;
            return call.callGuest(8, kSetAttr, ret);
        };
        // CTextureManager::GetTexture(the textures, name, -1).
        const auto texture = [&](uint32_t name, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, kGetTexture, ret);
        };
        // CTextureManager::LoadTextureBlock(the textures, -1, sp + 0x100) (LOADTEXTURE_INFO2).
        const auto block = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0x100);
            return call.callGuest(8, kBlock2, ret);
        };
        // The map's list entry r17 (72 bytes from gp - 0x6FA0's + 0x9E0): r20 / r3 its offset, the list.
        const auto entry = [&](int off, int list) {
            r[list].ud[0] = sx(world().editMapList);
            r[2].ud[0] = sx(r[17].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[off].ud[0] = sx(r[2].uw[0] << 3);
        };
        switch (call.from)
        {
        case 0x180c48: goto initialized;
        case 0x180c64: goto buffered;
        case 0x180c74: goto mesCopy;
        case 0x180cb0: goto mesLoaded;
        case 0x180cb8: goto mesWaited;
        case 0x180cd0: case 0x180cec: case 0x180d08:
            while (kMes[n][2] != call.from)
                ++n;
            goto mesFile;
        case 0x180d24: goto mesBlock;
        case 0x180d34: goto sysCopy;
        case 0x180d70: goto sysNamed;
        case 0x180d84: goto sysLoaded;
        case 0x180d8c: goto sysWaited;
        case 0x180da4: goto e01;
        case 0x180dc4: goto e01Entered;
        case 0x180ddc: goto cursor;
        case 0x180dfc: goto cursorEntered;
        case 0x180e0c: goto tableCopy;
        case 0x180e48: case 0x180e64: case 0x180e80: case 0x180e9c: case 0x180eb8:
            while (kSys[n][2] != call.from)
                ++n;
            goto sysFile;
        case 0x180ed4: goto sysBlock;
        case 0x180edc: goto sysWaited2;
        case 0x180ee8: goto attr;
        case 0x180f08: goto cursor1File;
        case 0x180f28: goto cursor1;
        case 0x180f44: goto cursor1Hidden;
        case 0x180f5c: goto cursor2File;
        case 0x180f7c: goto cursor2;
        case 0x180f98: goto cursor2Hidden;
        case 0x180fb8: goto cursor2Scaled;
        case 0x180fd0: goto bicFile;
        case 0x180ff0: goto bic;
        case 0x18100c: goto bicHidden;
        case 0x181024: goto ibox0File;
        case 0x181044: goto ibox0;
        case 0x181060: goto ibox1File;
        case 0x181080: goto ibox1;
        case 0x181090: goto attr2;
        case 0x1810b8: goto ibox0Set;
        case 0x1810d8: goto ibox1Set;
        case 0x1810f4: goto effect;
        case 0x181144: goto dir;
        case 0x181158: goto named;
        case 0x181184: goto menuData;
        case 0x18118c: goto menuWaited;
        case 0x1811a0: goto fixed;
        case 0x1811bc: goto stay;
        case 0x1811d8: goto imgPak;
        case 0x1811e8: goto imgWaited;
        case 0x1811f8: goto image;
        case 0x181210: goto imageFile;
        case 0x181298: goto imagesLoaded;
        case 0x1812b4: goto animeInit;
        case 0x1812cc: goto cfg;
        case 0x1812e4: goto slot;
        case 0x18130c: goto slotNext;
        case 0x181334: goto done;
        case 0x181354: goto noAnime;
        case 0x181364: goto bufImage;
        case 0x1813fc: goto done;
        case 0x181440: goto taken;
        case 0x181450: goto aligned;
        default: break;
        }
        call.open(0x860, saves);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(dataBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(dataBuffer(call.ram).base);
        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x180c48)) // CTextureManager::Initialize
            return;
    initialized:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[18];
        r[2].ud[0] = 0x40000;
        r[6].ud[0] = 0x4e200;
        if (call.callGuest(8, 0x131130, 0x180c64)) // CTextureManager::SetBuffer
            return;
    buffered:
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = sx(0x2694e0);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[4].ud[0] = 3;
    mesCopy:
        if (pair())
        {
            if (call.checkpoint(32, 0x180c74))
                return;
            goto mesCopy;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29ae60); // "meswin/mes_tex.pak"
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, kLoadFile, 0x180cb0)) // LoadFile
            return;
    mesLoaded:
        if (call.callGuest(8, kVsync, 0x180cb8)) // wait_now_loading_vsync
            return;
    mesWaited:
    mesNext:
        if (packFile(kMes[n][0], kMes[n][2]))
            return;
    mesFile:
        local(kMes[n][1]) = r[2].uw[0];
        if (++n < 3)
            goto mesNext;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kBlock2, 0x180d24)) // CTextureManager::LoadTextureBlock
            return;
    mesBlock:
        r[2].ud[0] = 0x270000;
        r[5].ud[0] = sx(0x269540);
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[3].ud[0] = 4;
    sysCopy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x180d34))
                return;
            goto sysCopy;
        }
        r[6].ud[0] = sx(world().languageCode);
        if (sd(r[6].ud[0]) > 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29aeb0); // "gedit/system/esys_%d.pak"
            if (call.callGuest(8, 0x105058, 0x180d70)) // sprintf
                return;
        }
    sysNamed:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, kLoadFile, 0x180d84))
            return;
    sysLoaded:
        if (call.callGuest(8, kVsync, 0x180d8c))
            return;
    sysWaited:
        if (packFile(0x29aed0, 0x180da4)) // "e01t02.img"
            return;
    e01:
        if (enterImg(0x180dc4))
            return;
    e01Entered:
        if (packFile(0x29aee0, 0x180ddc)) // "cursor.img"
            return;
    cursor:
        if (enterImg(0x180dfc))
            return;
    cursorEntered:
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = sx(0x269580);
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[4].ud[0] = 0x18;
    tableCopy:
        if (pair())
        {
            if (call.checkpoint(32, 0x180e0c))
                return;
            goto tableCopy;
        }
        n = 0;
    sysNext:
        if (packFile(kSys[n][0], kSys[n][2]))
            return;
    sysFile:
        local(kSys[n][1]) = r[2].uw[0];
        if (++n < 5)
            goto sysNext;
        if (block(0x180ed4))
            return;
    sysBlock:
        if (call.callGuest(8, kVsync, 0x180edc))
            return;
    sysWaited2:
        r[4].ud[0] = sx(call.sp() + 0x400);
        if (call.callGuest(8, 0x127d40, 0x180ee8)) // CFrameAttr::CFrameAttr
            return;
    attr:
        r[2].ud[0] = 1;
        byte(call.sp() + 0x414) = 1;
        if (packFile(0x29af20, 0x180f08)) // "cursor01.mds"
            return;
    cursor1File:
        if (mds(0x180f28))
            return;
    cursor1:
        w.edNameMarkModel = r[2].uw[0];
        if (hide(w.edNameMarkModel, 0x180f44))
            return;
    cursor1Hidden:
        if (packFile(0x29af30, 0x180f5c)) // "cursor02.mds"
            return;
    cursor2File:
        if (mds(0x180f7c))
            return;
    cursor2:
        w.edArrowModel = r[2].uw[0];
        if (hide(w.edArrowModel, 0x180f98))
            return;
    cursor2Hidden:
        r[2].ud[0] = 0x40200000;
        f[13] = 0x40200000; // 2.5f
        f[12] = f[13];
        f[14] = f[13];
        r[4].ud[0] = sx(w.edArrowModel);
        if (call.callGuest(8, 0x127f50, 0x180fb8)) // CFrame::SetScale
            return;
    cursor2Scaled:
        if (packFile(0x29af40, 0x180fd0)) // "bic.mds"
            return;
    bicFile:
        if (mds(0x180ff0))
            return;
    bic:
        w.edPointCursorModel = r[2].uw[0];
        if (hide(w.edPointCursorModel, 0x18100c))
            return;
    bicHidden:
        if (packFile(0x29af48, 0x181024)) // "ibox_0.mds"
            return;
    ibox0File:
        if (mds(0x181044))
            return;
    ibox0:
        world().edIbox0Model = r[2].uw[0];
        if (packFile(0x29af58, 0x181060)) // "ibox_1.mds"
            return;
    ibox1File:
        if (mds(0x181080))
            return;
    ibox1:
        w.edIbox1Model = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x460);
        if (call.callGuest(8, 0x127d40, 0x181090))
            return;
    attr2:
        byte(call.sp() + 0x468) = 0;
        r[6].ud[0] = 1;
        byte(call.sp() + 0x46c) = 1;
        r[4].ud[0] = sx(world().edIbox0Model);
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x460);
            r[7].ud[0] = 0x44;
            if (call.callGuest(8, kSetAttr, 0x1810b8))
                return;
        }
    ibox0Set:
        r[4].ud[0] = sx(w.edIbox1Model);
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x460);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x44;
            if (call.callGuest(8, kSetAttr, 0x1810d8))
                return;
        }
    ibox1Set:
        if (texture(0x29af68, 0x1810f4)) // "s_ef01"
            return;
    effect:
        r[1].ud[0] = 0x1d30000;
        systemEffect(call.ram).texture = r[2].uw[0];
        local(0x840) = 0;
        local(0x844) = 0;
        r[2].ud[0] = 0x20;
        local(0x848) = 0x20;
        local(0x84c) = 0x20;
        r[4].ud[0] = sx(call.sp() + 0x840);
        r[2].ud[0] = 0x1d30000;
        r[3].ud[0] = sx(0x1d35770);
        lq(call.ram, r[4].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 1;
        systemEffect(call.ram).alphaBlend = 1;
        systemEffect(call.ram).zMask = 1;
        r[4].ud[0] = sx(call.sp() + 0x4c0);
        if (call.callGuest(8, 0x1777d0, 0x181144)) // GetEditDataDir
            return;
    dir:
        r[4].ud[0] = sx(call.sp() + 0x4c0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29af70); // "img.pak"
        if (call.callGuest(8, 0x1052f0, 0x181158)) // strcat
            return;
    named:
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edNPCBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(edNPCBuffer(call.ram).base);
        r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29af78); // "stayframe.img"
        r[5] = r[19];
        if (call.callGuest(8, 0x22bb40, 0x181184)) // LoadFileMenuData
            return;
    menuData:
        if (call.callGuest(8, kVsync, 0x18118c))
            return;
    menuWaited:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[19];
        if (call.callGuest(8, 0x132930, 0x1811a0)) // CTextureManager::EnterFixTextureZ
            return;
    fixed:
        if (texture(0x29af88, 0x1811bc)) // "stayframe"
            return;
    stay:
        w.stayFrameTexture = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x4c0);
        r[5] = r[19];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x1811d8)) // LoadFile2
            return;
    imgPak:
        if (r[2].ud[0] == 0)
            goto noPak;
        if (call.callGuest(8, kVsync, 0x1811e8))
            return;
    imgWaited:
        r[16] = {};
        r[17] = {};
        goto imageTest;
    image:
        r[2].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[4] = r[19];
        r[5].ud[0] = sx(r[2].uw[0] + 0x9e0);
        r[6] = {};
        if (call.callGuest(8, kGetPackFile, 0x181210)) // GetPackFile
            return;
    imageFile:
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[4].uw[0] + 0x100) = r[2].uw[0];
        r[2].ud[0] = sx(world().editMapList);
        r[3].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xa20));
        word(call, r[4].uw[0] + 0x104) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xa24));
        word(call, r[4].uw[0] + 0x108) = r[2].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    imageTest:
        entry(20, 3);
        r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x9e0}));
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1811f8))
                return;
            goto image;
        }
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x100) = 0;
        word(call, r[2].uw[0] + 0x104) = 0;
        word(call, r[2].uw[0] + 0x108) = 0;
        if (block(0x181298))
            return;
    imagesLoaded:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = sx(kAnime);
        r[2].ud[0] = 0x1d30000;
        r[5].ud[0] = sx(kAnimeData);
        r[6].ud[0] = 0x40;
        if (call.callGuest(8, 0x167820, 0x1812b4)) // CTextureAnime::Initialize
            return;
    animeInit:
        r[4] = r[19];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29af98); // "texanime.cfg"
        r[6].ud[0] = sx(call.sp() + 0x85c);
        if (call.callGuest(8, kGetPackFile, 0x1812cc))
            return;
    cfg:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[17] = {};
            goto slotTest;
        slot:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = 0x1d30000;
            r[2].ud[0] = sx(kAnimeData);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x18130c)) // CTexAnimeData::Initialize
                return;
        slotNext:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        slotTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1812e4))
                    return;
                goto slot;
            }
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = sx(kAnime);
            r[5] = r[16];
            r[6].ud[0] = sx(local(0x85c));
            if (call.callGuest(8, 0x167bc0, 0x181334)) // CTextureAnime::LoadCFGFile
                return;
            goto done;
        noPak:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = sx(kAnime);
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x167820, 0x181354))
                return;
        noAnime:
            r[16] = {};
            r[17] = {};
            goto bufTest;
        bufImage:
            r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[5].uw[0] + 0x9e0);
            r[2].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0x540) = r[4].uw[0];
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0xa20));
            word(call, r[3].uw[0] + 0x544) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0xa24));
            word(call, r[3].uw[0] + 0x548) = r[2].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 1);
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        bufTest:
            entry(3, 4);
            r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[5].uw[0] + 0x9e0}));
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x181364))
                    return;
                goto bufImage;
            }
            r[4].ud[0] = sx(r[5].uw[0] + 0x9e0);
            r[2].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0x540) = r[4].uw[0];
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0xa20));
            word(call, r[3].uw[0] + 0x544) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0xa24));
            word(call, r[3].uw[0] + 0x548) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0x540);
            r[7].ud[0] = sx(world().readBuffer);
            if (call.callGuest(8, 0x133d60, 0x1813fc)) // CTextureManager::LoadTextureBlock (with the buffer)
                return;
        }
    done:
        r[1].ud[0] = 0x1c80000;
        r[2].ud[0] = sx(texManager(call.ram).bufUsed);
        texManager(call.ram).bufSize = r[2].uw[0];
        r[2].ud[0] = sx(texManager(call.ram).bufSize);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(texManager(call.ram).bufBase);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3a050);
        if (call.callGuest(8, 0x1278a0, 0x181440)) // CDataAlloc2_1::Alloc
            return;
    taken:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3a050);
        if (call.callGuest(8, 0x127980, 0x181450)) // CDataAlloc2_1::Align64
            return;
    aligned:
        r[2] = {};
        call.close(0x860, saves);
    }
    DC_RESUMES(0x180c00, 0x180c48, 0x180c64, 0x180c74, 0x180cb0, 0x180cb8, 0x180cd0, 0x180cec, 0x180d08, 0x180d24,
               0x180d34, 0x180d70, 0x180d84, 0x180d8c, 0x180da4, 0x180dc4, 0x180ddc, 0x180dfc, 0x180e0c, 0x180e48,
               0x180e64, 0x180e80, 0x180e9c, 0x180eb8, 0x180ed4, 0x180edc, 0x180ee8, 0x180f08, 0x180f28, 0x180f44,
               0x180f5c, 0x180f7c, 0x180f98, 0x180fb8, 0x180fd0, 0x180ff0, 0x18100c, 0x181024, 0x181044, 0x181060,
               0x181080, 0x181090, 0x1810b8, 0x1810d8, 0x1810f4, 0x181144, 0x181158, 0x181184, 0x18118c, 0x1811a0,
               0x1811bc, 0x1811d8, 0x1811e8, 0x1811f8, 0x181210, 0x181298, 0x1812b4, 0x1812cc, 0x1812e4, 0x18130c,
               0x181334, 0x181354, 0x181364, 0x1813fc, 0x181440, 0x181450);
    DC_WAITS(0x180c00);

    // void EdStartDrawDay(): the day's banner shown (world.h: edDayShown) for 5 seconds (edDayTimer).
    DC_ROUTINE(0x17d010, "EdStartDrawDay__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = 0x40a00000; // 5.0
        w.edDayTimer = r[3].uw[0];
        r[3].ud[0] = 1;
        w.edDayShown = 1;
    }

    // void EdInitDrawDay(): the day's banner hidden.
    DC_ROUTINE(0x17d030, "EdInitDrawDay__Fv", leaf, none)
    {
        World &w = world();
        w.edDayTimer = 0;
        w.edDayShown = 0;
    }

    // void DrawDay(): the town's day banner ("whatsday"): while shown, its timer run down by the frame's 0.02 (gp -
    // 0x7CD0) to 0, faded in over its first second and out over its last (alpha 128). The day (CSaveData::GetDay + 1,
    // up to four digits, its digits at sp + 0xA0..0xAC) and the time of day (EdGetTime + 1, 0 past 3) picked from
    // the texture's strips (the sprite rects built at sp + 0xB0..0x1AC): by the language (gp - 0x7968) "DAY n" or
    // its Japanese order round the digits on the first line (y 212, 210 the digits), the time of day's word on the
    // second (y 236), its bar stretched to the first line's width; each a 2D sprite (GetVif1Packet, set2DSprite).
    DC_ROUTINE(0x17d040, "DrawDay__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
            {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kToInt = 0x1110b0, kPacket = 0x12e280, kSprite = 0x15c310;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto at = [&](uint32_t a) { return sx(word(call, a)); };
        // The rect at sp + dst: x the cursor (s1), y, w, h; then the frame's VIF1 packet.
        const auto packet = [&](uint32_t dst, uint32_t y, uint32_t width, uint32_t height, uint32_t ret) {
            local(dst) = r[17].uw[0];
            r[2].ud[0] = y;
            local(dst + 4) = y;
            local(dst + 8) = width;
            local(dst + 12) = height;
            return call.callGuest(8, kPacket, ret);
        };
        // The texture's strip at sp + src drawn into the rect at sp + dst at the banner's alpha.
        const auto sprite = [&](uint32_t dst, uint32_t src, uint32_t ret) {
            r[8].ud[0] = r[19].ud[0] & 0xff;
            r[4] = r[2];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + dst);
            r[7].ud[0] = sx(call.sp() + src);
            return call.callGuest(8, kSprite, ret);
        };
        switch (call.from)
        {
        case 0x17d0b4: goto day;
        case 0x17d0c4: goto time;
        case 0x17d124: goto fadeIn;
        case 0x17d170: goto fadeOut;
        case 0x17d260: goto bilinear;
        case 0x17d27c: goto texture;
        case 0x17d4d8: goto dayWord;
        case 0x17d4f4: goto dayWordDrawn;
        case 0x17d55c: goto japanese;
        case 0x17d578: goto japaneseDrawn;
        case 0x17d5b4: goto japaneseSecond;
        case 0x17d5d0: goto japaneseSecondDrawn;
        case 0x17d5e8: goto digit;
        case 0x17d688: goto digitPacket;
        case 0x17d6a4: goto digitDrawn;
        case 0x17d704: goto suffix;
        case 0x17d720: goto suffixDrawn;
        case 0x17d754: goto weekday;
        case 0x17d770: goto weekdayDrawn;
        case 0x17d7bc: goto period;
        case 0x17d7d8: goto secondLine;
        case 0x17d808: goto japaneseWeekday;
        case 0x17d824: goto japaneseWeekdayDrawn;
        case 0x17d858: goto japanesePeriod;
        case 0x17d874: goto secondLine;
        case 0x17d8b0: goto barStart;
        case 0x17d8cc: goto barStartDrawn;
        case 0x17d8ec: goto bar;
        case 0x17d918: goto barPacket;
        case 0x17d934: goto barDrawn;
        case 0x17d998: goto barEnd;
        case 0x17d9b4: goto out;
        default: break;
        }
        call.open(0x270, saves);
        r[3].ud[0] = sx(w.edDayShown);
        if (r[3].ud[0] == 0)
            goto out;
        f[1] = w.edDayTimer;
        f[0] = gpWord(call, -0x7cd0); // 0.02
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        w.edDayTimer = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
            {
                w.edDayTimer = 0;
                w.edDayShown = 0;
            }
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157d00, 0x17d0b4)) // CSaveData::GetDay
            return;
    day:
        r[20].ud[0] = sx(r[2].uw[0] + 1);
        f[12] = world().editNowTime;
        if (call.callGuest(8, 0x187e60, 0x17d0c4)) // EdGetTime
            return;
    time:
        r[16] = r[2];
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[16] = {};
        r[17].ud[0] = 0x140;
        f[2] = w.edDayTimer;
        r[2].ud[0] = 0x40800000; // 4.0
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto early;
        }
        r[2].ud[0] = 0x43000000; // 128.0
        f[1] = r[2].uw[0];
        r[2].ud[0] = 0x40a00000; // 5.0
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kToInt, 0x17d124))
            return;
    fadeIn:
        r[19] = r[2];
        goto digits;
    early:
        r[2].ud[0] = 0x3f800000; // 1.0
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
            {
                r[19].ud[0] = 0x80;
                goto digits;
            }
        }
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[2]);
        if (call.callGuest(8, kToInt, 0x17d170))
            return;
    fadeOut:
        r[19] = r[2];
    digits:
        r[21].ud[0] = 1;
        r[2].ud[0] = 1000;
        bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        local(0xac) = r[2].uw[0];
        r[2].ud[0] = 1000;
        bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = 100;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        local(0xa8) = r[2].uw[0];
        r[2].ud[0] = 100;
        bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = 10;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        local(0xa4) = r[2].uw[0];
        r[2].ud[0] = 10;
        bozo::div(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        local(0xa0) = r[2].uw[0];
        r[18].ud[0] = 0xa8;
        for (const int64_t limit : {10, 100, 1000})
        {
            r[2].ud[0] = sd(r[20].ud[0]) < limit ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[18].ud[0] = sx(r[18].uw[0] + 0x18);
                r[21].ud[0] = sx(r[21].uw[0] + 1);
            }
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
        r[17].ud[0] = sx(r[17].uw[0] - r[2].uw[0]);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x17d260)) // setbilinear
            return;
    bilinear:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ac08); // "whatsday"
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x17d27c)) // CTextureManager::GetTexture
            return;
    texture:
        // The texture's strips (u, v, w, h each).
        r[20] = r[2];
        r[10].ud[0] = 0x30;
        local(0xb0) = 0x30;
        r[9].ud[0] = 0x58;
        local(0xb4) = 0x58;
        r[7].ud[0] = sx(call.sp() + 0xb8);
        local(0xb8) = 0x30;
        r[5].ud[0] = 0x18;
        r[6].ud[0] = sx(call.sp() + 0xbc);
        local(0xbc) = 0x18;
        r[3].ud[0] = 0x64;
        local(0xc0) = 0x64;
        r[8].ud[0] = 0x40;
        local(0xc4) = 0x40;
        r[3].ud[0] = 0x10;
        r[23].ud[0] = sx(call.sp() + 0xc8);
        local(0xc8) = 0x10;
        r[4].ud[0] = sx(call.sp() + 0xcc);
        local(0xcc) = 0x18;
        local(0xd0) = 0;
        local(0xd4) = 0x40;
        local(0xd8) = 0x18;
        local(0xdc) = 0x18;
        local(0xe0) = 0;
        local(0xe4) = 0x58;
        local(0xe8) = 0x30;
        r[4].ud[0] = sx(call.sp() + 0xec);
        local(0xec) = 0x18;
        local(0xf0) = 0;
        r[8].ud[0] = 0x70;
        local(0xf4) = 0x70;
        local(0xf8) = 0x10;
        local(0xfc) = 0x10;
        local(0x100) = 0x10;
        local(0x104) = 0x70;
        local(0x108) = 0x10;
        local(0x10c) = 0x10;
        r[4].ud[0] = 0x20;
        local(0x110) = 0x20;
        local(0x114) = 0x70;
        r[22].ud[0] = sx(call.sp() + 0x118);
        local(0x118) = 0x10;
        local(0x11c) = 0x10;
        r[3].ud[0] = 0x78;
        local(0x120) = 0x78;
        r[10].ud[0] = 0x62;
        local(0x124) = 0x62;
        r[9].ud[0] = 0x65;
        local(0x128) = 0x65;
        r[8].ud[0] = sx(call.sp() + 0x12c);
        local(0x12c) = 0x20;
        r[9].ud[0] = 0xdd;
        local(0x130) = 0xdd;
        local(0x134) = 0x62;
        r[10].ud[0] = 0x22;
        local(0x138) = 0x22;
        r[9].ud[0] = sx(call.sp() + 0x13c);
        local(0x13c) = 0x20;
        r[13].ud[0] = sx(call.sp() + 0x14c);
        r[12].ud[0] = sx(call.sp() + 0x148);
        r[11].ud[0] = sx(call.sp() + 0x144);
        for (uint32_t off = 0x140; off < 0x180; off += 4)
            local(off) = 0;
        // The time of day's four words (morning, noon, evening, night).
        local(0x140) = 0x78;
        r[9].ud[0] = 2;
        local(0x144) = 2;
        r[9].ud[0] = 0x50;
        local(0x148) = 0x50;
        local(0x14c) = 0x20;
        local(0x150) = 0x78;
        local(0x154) = 0x22;
        r[9].ud[0] = 0x68;
        local(0x158) = 0x68;
        local(0x15c) = 0x20;
        local(0x160) = 0x78;
        r[10].ud[0] = 0x42;
        local(0x164) = 0x42;
        r[9].ud[0] = 0x38;
        local(0x168) = 0x38;
        local(0x16c) = 0x20;
        r[3].ud[0] = 0xc8;
        local(0x170) = 0xc8;
        local(0x174) = 0x42;
        local(0x178) = 0x38;
        local(0x17c) = 0x20;
        r[3].ud[0] = sx(call.sp() + 0x18c);
        local(0x18c) = 0;
        r[3].ud[0] = sx(call.sp() + 0x188);
        local(0x188) = 0;
        local(0x184) = 0;
        local(0x180) = 0;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(r[3].uw[0] + 0x140);
        r[9].ud[0] = sx(call.sp() + 0x180);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[9].uw[0], &r[3]);
        // The digits' strip.
        local(0x190) = 0;
        local(0x194) = 0;
        local(0x198) = 0x18;
        local(0x19c) = 0x20;
        r[3].ud[0] = sx(call.sp() + 0x1ac);
        local(0x1ac) = 0;
        r[30].ud[0] = sx(call.sp() + 0x1a8);
        local(0x1a8) = 0;
        r[3].ud[0] = sx(call.sp() + 0x1a4);
        local(0x1a4) = 0;
        local(0x1a0) = 0;
        if (r[20].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(world().languageCode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != 1)
        {
            if (r[3].ud[0] != 0)
                goto digitTest;
            // "DAY", then the digits.
            r[4].ud[0] = at(r[6].uw[0]);
            r[3].ud[0] = at(r[7].uw[0]);
            if (packet(0x1b0, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d4d8))
                return;
        dayWord:
            if (sprite(0x1b0, 0xb0, 0x17d4f4))
                return;
        dayWordDrawn:
            r[17].ud[0] = sx(r[17].uw[0] + 0x30);
        }
        else
        {
            // The Japanese order: its first word, the digits' room left between, its second word.
            r[2].ud[0] = sx(call.sp() + 0x128);
            r[4].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(r[21].uw[0] - 1);
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x138);
            r[2].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x48);
            r[2].ud[0] = sx(call.sp() + 0x188);
            r[2].ud[0] = at(r[2].uw[0]);
            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
            r[2].ud[0] = 0x140;
            r[17].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = at(r[8].uw[0]);
            if (packet(0x1c0, 0xd4, r[4].uw[0], r[3].uw[0], 0x17d55c))
                return;
        japanese:
            if (sprite(0x1c0, 0x120, 0x17d578))
                return;
        japaneseDrawn:
            r[2].ud[0] = sx(call.sp() + 0x128);
            r[2].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0xc);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x13c);
            r[4].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x138);
            r[3].ud[0] = at(r[2].uw[0]);
            if (packet(0x1d0, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d5b4))
                return;
        japaneseSecond:
            if (sprite(0x1d0, 0x130, 0x17d5d0))
                return;
        japaneseSecondDrawn:
            r[2].ud[0] = sx(call.sp() + 0x138);
            r[2].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0xc);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            goto digitTest;
        digit:
            // A digit (sp + 0x9C + 4 n, most significant first): its strip five to a row.
            r[2].ud[0] = sx(call.sp() + 0x190);
            r[3].ud[0] = sx(call.sp() + 0x1a0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[5].ud[0] = at(r[2].uw[0] + 0x9c);
            r[4].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = at(r[30].uw[0]);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(local(0x1a0));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            local(0x1a0) = r[2].uw[0];
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[3].ud[0] = call.ctx->lo;
            r[2].ud[0] = sx(call.sp() + 0x1ac);
            r[2].ud[0] = at(r[2].uw[0]);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x1a4);
            r[2].ud[0] = at(r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x1a4);
            local(0x1a4) = r[3].uw[0];
            r[2].ud[0] = sx(call.sp() + 0x1ac);
            r[4].ud[0] = at(r[2].uw[0]);
            r[3].ud[0] = at(r[30].uw[0]);
            if (packet(0x1e0, 0xd2, r[3].uw[0], r[4].uw[0], 0x17d688))
                return;
        digitPacket:
            if (sprite(0x1e0, 0x1a0, 0x17d6a4))
                return;
        digitDrawn:
            r[2].ud[0] = at(r[30].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] - 1);
        }
    digitTest:
        if (sd(r[21].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x17d5e8))
                return;
            goto digit;
        }
        r[3].ud[0] = sx(world().languageCode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != 1)
        {
            if (r[3].ud[0] != 0)
                goto secondLine;
            // The day's suffix, the time of day's word and its period.
            r[2].ud[0] = sx(call.sp() + 0xec);
            r[4].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0xe8);
            r[3].ud[0] = at(r[2].uw[0]);
            if (packet(0x1f0, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d704))
                return;
        suffix:
            if (sprite(0x1f0, 0xe0, 0x17d720))
                return;
        suffixDrawn:
            r[2].ud[0] = sx(call.sp() + 0xe8);
            r[2].ud[0] = at(r[2].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0xcc);
            r[4].ud[0] = at(r[2].uw[0]);
            r[3].ud[0] = at(r[23].uw[0]);
            if (packet(0x200, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d754))
                return;
        weekday:
            if (sprite(0x200, 0xc0, 0x17d770))
                return;
        weekdayDrawn:
            r[2].ud[0] = at(r[23].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(local(0xd0));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            local(0xd0) = r[2].uw[0];
            r[2].ud[0] = sx(call.sp() + 0xdc);
            r[4].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0xd8);
            r[3].ud[0] = at(r[2].uw[0]);
            if (packet(0x210, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d7bc))
                return;
        period:
            if (sprite(0x210, 0xd0, 0x17d7d8))
                return;
        }
        else
        {
            r[2].ud[0] = sx(call.sp() + 0xcc);
            r[4].ud[0] = at(r[2].uw[0]);
            r[3].ud[0] = at(r[23].uw[0]);
            if (packet(0x220, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d808))
                return;
        japaneseWeekday:
            if (sprite(0x220, 0xc0, 0x17d824))
                return;
        japaneseWeekdayDrawn:
            r[2].ud[0] = at(r[23].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x18c);
            r[4].ud[0] = at(r[2].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x188);
            r[3].ud[0] = at(r[2].uw[0]);
            if (packet(0x230, 0xd4, r[3].uw[0], r[4].uw[0], 0x17d858))
                return;
        japanesePeriod:
            if (sprite(0x230, 0x180, 0x17d874))
                return;
        }
    secondLine:
        // The second line: the bar's start, its middle repeated to the first line's width, its end.
        r[16] = {};
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
        r[2].ud[0] = 0x13c;
        r[17].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0xfc);
        r[4].ud[0] = at(r[2].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0xf8);
        r[3].ud[0] = at(r[2].uw[0]);
        if (packet(0x240, 0xec, r[3].uw[0], r[4].uw[0], 0x17d8b0))
            return;
    barStart:
        if (sprite(0x240, 0xf0, 0x17d8cc))
            return;
    barStartDrawn:
        r[2].ud[0] = sx(call.sp() + 0xf8);
        r[2].ud[0] = at(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[2].ud[0] = at(r[22].uw[0]);
        r[21].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        goto barTest;
    bar:
        r[2].ud[0] = sx(call.sp() + 0x10c);
        r[4].ud[0] = at(r[2].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x108);
        r[3].ud[0] = at(r[2].uw[0]);
        if (packet(0x250, 0xec, r[3].uw[0], r[4].uw[0], 0x17d918))
            return;
    barPacket:
        if (sprite(0x250, 0x100, 0x17d934))
            return;
    barDrawn:
        r[2].ud[0] = sx(call.sp() + 0x108);
        r[2].ud[0] = at(r[2].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[21].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
    barTest:
        r[3].ud[0] = at(r[22].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17d8ec))
                return;
            goto bar;
        }
        // The end, its strip cut to the width left.
        r[3].ud[0] = sx(r[3].uw[0] - r[21].uw[0]);
        r[2].ud[0] = sx(local(0x110));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        local(0x110) = r[2].uw[0];
        word(call, r[22].uw[0]) = r[21].uw[0];
        r[2].ud[0] = sx(call.sp() + 0x11c);
        r[4].ud[0] = at(r[2].uw[0]);
        r[3].ud[0] = at(r[22].uw[0]);
        if (packet(0x260, 0xec, r[3].uw[0], r[4].uw[0], 0x17d998))
            return;
    barEnd:
        if (sprite(0x260, 0x110, 0x17d9b4))
            return;
    out:
        call.close(0x270, saves);
    }
    DC_RESUMES(0x17d040, 0x17d0b4, 0x17d0c4, 0x17d124, 0x17d170, 0x17d260, 0x17d27c, 0x17d4d8, 0x17d4f4, 0x17d55c,
               0x17d578, 0x17d5b4, 0x17d5d0, 0x17d5e8, 0x17d688, 0x17d6a4, 0x17d704, 0x17d720, 0x17d754, 0x17d770,
               0x17d7bc, 0x17d7d8, 0x17d808, 0x17d824, 0x17d858, 0x17d874, 0x17d8b0, 0x17d8cc, 0x17d8ec, 0x17d918,
               0x17d934, 0x17d998, 0x17d9b4);

    // void MoveEditCursor(): the town editor's cursor. The left stick (or the d-pad by a part's unit) moves it turned
    // by the camera's angle, on the ground's area or ten times the zoom's speed off it, kept inside the map
    // (LimitEditCursorPos); on a part it snaps to the grid. The camera follows it at the zoom's distance and height
    // (sp + 0xE0 / + 0xF0 / + 0x100: three each, scaled on map 4); the part's angle turns by keys; the editor's mode
    // (0x1D19BD0: 0 / 1 build, 3 move, -1 walk) sets a part (its build effect and sound), deletes or focuses one,
    // picks one up; the ground cleared, saved or loaded by keys; the message window by the part under the cursor.
    // Its two function statics and their guards left guest RAM (world.h: editCursorZoom, editCursorStatic). s0 the
    // part's area (then the next mode), s1 / s2 the cursor's z / y, s3 the area (then the sound), s4 / s5 the focus.
    DC_ROUTINE(0x1800c0, "MoveEditCursor__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {21, 0x70}, {20, 0x60}, {19, 0x50},
                                                                    {18, 0x40}, {17, 0x30}, {16, 0x20}};
        constexpr uint32_t kCamera = 0x1d34840, kMes = 0x1d21450, kCopy = 0x121830,
                           kAreaCode = 0x1a16b0, kPadDown = 0x169990, kUnitSize = 0x170200, kGetAlt = 0x1a1760,
                           kMesWin = 0x150550, kDelete = 0x1a1290, kWidth = 0x19aa20, kHeight = 0x19aa80,
                           kPosition = 0x19a7b0;
        constexpr int16_t kCursor = -0x7890, kHalf = -0x7f60,
                          kAngleStep = -0x7ed8;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto camera = [&] {
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = sx(kCamera);
        };
        const auto mode = [&]() -> int32_t & {
            r[1].ud[0] = 0x1d20000;
            return world().editMenuStatus.mode;
        };
        // The cursor (sp + 0x90, s2, s1) in f12..f14.
        const auto cursor = [&] {
            f[12] = local(0x90);
            f[13] = word(call, r[18].uw[0]);
            f[14] = word(call, r[17].uw[0]);
        };
        const auto groundAt = [&](uint32_t target, uint32_t ret) {
            r[4].ud[0] = sx(world().editGround);
            cursor();
            return call.callGuest(8, target, ret);
        };
        const auto padDown = [&](uint32_t button, uint32_t ret) {
            r[4].ud[0] = button;
            r[5].ud[0] = 2;
            return call.callGuest(8, kPadDown, ret); // EdPadDown
        };
        const auto cursorFrame = [&](uint32_t dst, uint32_t ret) {
            r[2].ud[0] = sx(gpWord(call, kCursor));
            r[4].ud[0] = sx(call.sp() + dst);
            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
            return call.callGuest(8, kCopy, ret); // sceVu0CopyVector
        };
        // The zoom's entry of a table on the stack.
        const auto zoomed = [&](uint32_t table) -> uint32_t & {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.editCursorZoom));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            return word(call, r[2].uw[0] + table);
        };
        const auto table = [&](uint32_t src, uint32_t dst) {
            r[2].ud[0] = 0x270000;
            r[4].ud[0] = sx(src);
            r[3].ud[0] = sx(call.sp() + dst);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
            f[0] = word(call, r[4].uw[0] + 8);
            *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
            word(call, r[3].uw[0] + 8) = f[0];
        };
        // The part's angle: 0x2A2934's steps times the step, halved.
        const auto angle = [&] {
            f[0] = world().edAngle;
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, kAngleStep);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
        };
        const auto mesWin = [&](uint32_t arg, uint32_t ret) {
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(kMes);
            r[5].ud[0] = sx(arg);
            return call.callGuest(8, kMesWin, ret); // ClsMes::MakeMesWin
        };
        switch (call.from)
        {
        case 0x180190: goto cameraAngle;
        case 0x1801a0: goto stickX;
        case 0x1801b0: goto stickY;
        case 0x1801c8: goto copied;
        case 0x1801e8: goto area;
        case 0x180200: goto padArea;
        case 0x180238: goto unit;
        case 0x18024c: goto up;
        case 0x180268: goto down;
        case 0x180284: goto left;
        case 0x1802a0: goto right;
        case 0x1802b8: goto cos1;
        case 0x1802c8: goto sin1;
        case 0x1802dc: goto cos2;
        case 0x1802ec: goto sin2;
        case 0x180308: goto copied2;
        case 0x180330: goto areaNext;
        case 0x1803a0: goto limited;
        case 0x1803f4: goto grid;
        case 0x180400: goto gridUnit;
        case 0x180438: goto placed;
        case 0x180448: goto moved;
        case 0x180468: goto distanced;
        case 0x180488: goto heightened;
        case 0x1804c0: goto distance4;
        case 0x1804e8: goto height4;
        case 0x18051c: goto scaled;
        case 0x180548: goto positioned;
        case 0x18055c: goto partPosition;
        case 0x1805a0: goto turnLeft;
        case 0x1805d0: goto turnRight;
        case 0x18064c: goto interpolated;
        case 0x180678: goto parts;
        case 0x1806b8: goto setKey;
        case 0x1806f8: goto set;
        case 0x180710: goto effect;
        case 0x180724: goto sound;
        case 0x180738: goto info;
        case 0x1807a4: goto deleteKey;
        case 0x1807cc: goto deleted;
        case 0x1807e4: goto focus;
        case 0x180804: goto focused;
        case 0x180814: goto pickKey;
        case 0x180830: goto pickWidth;
        case 0x180840: goto pickHeight;
        case 0x180860: goto pickPos1;
        case 0x180874: goto pickPos2;
        case 0x18088c: goto pickAlt;
        case 0x1808a8: goto pickPos3;
        case 0x1808d4: goto picked;
        case 0x180940: goto clearKey;
        case 0x180954: goto cleared;
        case 0x180968: goto saveKey;
        case 0x180980: goto saved;
        case 0x180994: goto loadKey;
        case 0x1809ac: goto loaded;
        case 0x1809c4: goto areaCode;
        case 0x1809e4: goto alt;
        case 0x180a0c: goto altSet;
        case 0x180a28: goto framePos;
        case 0x180a3c: goto copied3;
        case 0x180a50: goto width;
        case 0x180a68: goto height;
        case 0x180a7c: goto msgNo;
        case 0x180aa8: goto mesNew;
        case 0x180ac8: goto mesMoved;
        case 0x180aec: goto mesShown;
        case 0x180b14: goto mesDone;
        case 0x180b40: goto followOn;
        case 0x180b5c: goto followed;
        case 0x180b7c: goto walk;
        case 0x180b88: goto helpMain;
        case 0x180ba8: goto helpBuild;
        case 0x180bc4: goto out;
        default: break;
        }
        call.open(0x120, saves);
        local(0x10) = f[24];
        local(0xc) = f[23];
        local(8) = f[22];
        local(4) = f[21];
        local(0) = f[20];
        table(0x269498, 0xe0);
        table(0x2694a8, 0xf0);
        r[2].ud[0] = sbyte(w.editCursorZoomStarted);
        if (r[2].ud[0] == 0)
        {
            w.editCursorZoom = 0;
            r[2].ud[0] = 1;
            w.editCursorZoomStarted = 1;
        }
        table(0x2694b8, 0x100);
        r[3].ud[0] = sx(world().mapNo);
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            f[1] = local(0x100);
            f[0] = gpWord(call, kHalf);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            local(0x100) = f[0];
        }
        camera();
        if (call.callGuest(8, 0x124b40, 0x180190)) // CCameraFollow::GetAngle
            return;
    cameraAngle:
        f[21] = f[0];
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x1698a0, 0x1801a0)) // EdGetLXf
            return;
    stickX:
        f[24] = f[0];
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x1698f0, 0x1801b0)) // EdGetLYf
            return;
    stickY:
        f[23] = f[0];
        if (cursorFrame(0x90, 0x1801c8))
            return;
    copied:
        r[18].ud[0] = sx(call.sp() + 0x94);
        r[17].ud[0] = sx(call.sp() + 0x98);
        if (groundAt(kAreaCode, 0x1801e8)) // CEditGround::GetAreaCode
            return;
    area:
        r[19] = r[2];
        r[16] = {};
        if (padDown(0xf000, 0x180200))
            return;
    padArea:
        // The d-pad: the area's part moves by its unit.
        if (r[2].ud[0] != 0)
        {
            if (sd(r[19].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(world().editGround);
                r[2].ud[0] = sx(r[19].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[16].ud[0] = sx(word(call, r[2].uw[0] + 4));
            }
            if (r[16].ud[0] != 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, kUnitSize, 0x180238)) // CEditArea::GetUnitSize
                    return;
            unit:
                f[20] = f[0];
                if (padDown(0x1000, 0x18024c))
                    return;
            up:
                if (r[2].ud[0] != 0)
                    f[23] = f[20] ^ 0x80000000u;
                if (padDown(0x4000, 0x180268))
                    return;
            down:
                if (r[2].ud[0] != 0)
                    f[23] = f[20];
                if (padDown(0x2000, 0x180284))
                    return;
            left:
                if (r[2].ud[0] != 0)
                    f[24] = f[20];
                if (padDown(0x8000, 0x1802a0))
                    return;
            right:
                if (r[2].ud[0] != 0)
                    f[24] = f[20] ^ 0x80000000u;
            }
        }
        // The move turned by the camera's angle: x' = x cos + y sin, z' = y cos - x sin.
        f[12] = f[21];
        if (call.callGuest(8, kCos, 0x1802b8)) // cosf
            return;
    cos1:
        f[20] = bozo::fmul(call.ctx, f[24], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, kSin, 0x1802c8)) // sinf
            return;
    sin1:
        f[0] = bozo::fmul(call.ctx, f[23], f[0]);
        f[22] = bozo::fadd(call.ctx, f[20], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, kCos, 0x1802dc))
            return;
    cos2:
        f[20] = bozo::fmul(call.ctx, f[23], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, kSin, 0x1802ec))
            return;
    sin2:
        f[0] = bozo::fmul(call.ctx, f[24], f[0]);
        f[20] = bozo::fsub(call.ctx, f[20], f[0]);
        if (cursorFrame(0x90, 0x180308))
            return;
    copied2:
        if (r[16].ud[0] != 0)
        {
            // On a part: the move kept only while the next place is on the ground's area.
            f[0] = local(0x90);
            f[12] = bozo::fadd(call.ctx, f[0], f[22]);
            f[0] = word(call, r[17].uw[0]);
            f[14] = bozo::fadd(call.ctx, f[0], f[20]);
            r[4].ud[0] = sx(world().editGround);
            f[13] = word(call, r[18].uw[0]);
            if (call.callGuest(8, kAreaCode, 0x180330))
                return;
        areaNext:
            if (sd(r[2].ud[0]) < 0)
            {
                f[22] = 0;
                f[20] = f[22];
            }
        }
        else
        {
            // Off a part: ten times the zoom's speed.
            f[2] = zoomed(0x100);
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[1], f[22]);
            f[22] = bozo::fmul(call.ctx, f[0], f[2]);
            f[0] = bozo::fmul(call.ctx, f[1], f[20]);
            f[20] = bozo::fmul(call.ctx, f[0], f[2]);
        }
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x2694d0);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        local(0xa0) = f[22];
        local(0xa8) = f[20];
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x189b80, 0x1803a0)) // LimitEditCursorPos
            return;
    limited:
        {
            f[1] = 0;
            f[0] = local(0xa0);
            bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
            {
                f[0] = local(0xa8);
                c = bozo::ps2f::eq(f[1], f[0]);
                call.leaveCondition(c);
            }
            if (!c) // it moved: the message's wait ends
                world().drawPartsNameCount = 0;
        }
        if (r[16].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            cursor();
            if (call.callGuest(8, 0x16ec90, 0x1803f4)) // CEditArea::GetGrid
                return;
        grid:
            r[4] = r[16];
            if (call.callGuest(8, kUnitSize, 0x180400))
                return;
        gridUnit:
            r[2].ud[0] = 0x40000000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
            f[0] = local(0xb0);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            local(0x90) = f[0];
            f[0] = local(0xb8);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[17].uw[0]) = f[0];
            r[4].ud[0] = sx(gpWord(call, kCursor));
            r[5].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x127ee0, 0x180438)) // CFrame::SetPosition(float *)
                return;
        }
    placed:
        camera();
        if (call.callGuest(8, 0x17f2c0, 0x180448)) // MoveCamera
            return;
    moved:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.editCursorZoom) << 2);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        camera();
        f[12] = word(call, r[3].uw[0] + 0xe0);
        if (call.callGuest(8, 0x124b70, 0x180468)) // CCameraFollow::SetDistance
            return;
    distanced:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.editCursorZoom) << 2);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        camera();
        f[12] = word(call, r[3].uw[0] + 0xf0);
        if (call.callGuest(8, 0x124bb0, 0x180488)) // CCameraFollow::SetHeight
            return;
    heightened:
        r[3].ud[0] = sx(world().mapNo);
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            // Map 4: the distance and height scaled, the speed halved.
            {
                uint32_t &d = zoomed(0xe0);
                f[1] = gpWord(call, -0x7d64);
                f[0] = d;
            }
            f[12] = bozo::fmul(call.ctx, f[1], f[0]);
            camera();
            if (call.callGuest(8, 0x124b70, 0x1804c0))
                return;
        distance4:
            {
                uint32_t &h = zoomed(0xf0);
                f[1] = gpWord(call, kHalf);
                f[0] = h;
            }
            f[12] = bozo::fmul(call.ctx, f[1], f[0]);
            camera();
            if (call.callGuest(8, 0x124bb0, 0x1804e8))
                return;
        height4:
            f[1] = local(0x100);
            f[0] = gpWord(call, kHalf);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            local(0x100) = f[0];
        }
        f[12] = zoomed(0x100);
        r[4].ud[0] = sx(gpWord(call, kCursor));
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x127f50, 0x18051c)) // CFrame::SetScale
            return;
    scaled:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.editCursorZoom));
        r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] == 0)
            w.editCursorZoom = 0;
        r[4].ud[0] = sx(gpWord(call, kCursor));
        cursor();
        if (call.callGuest(8, 0x127e80, 0x180548)) // CFrame::SetPosition
            return;
    positioned:
        if (cursorFrame(0xc0, 0x18055c))
            return;
    partPosition:
        // The part's angle turned by keys (2 left, 1 right) once it reached the last one; -1..2, wrapping.
        {
            angle();
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[0] = world().edAngleNow;
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto wrap;
        }
        r[4].ud[0] = 2;
        r[5] = r[4];
        if (call.callGuest(8, kPadDown, 0x1805a0))
            return;
    turnLeft:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().edAngle);
            world().edAngleWas = r[2].uw[0];
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            world().edAngle = r[2].uw[0];
        }
        else
        {
            if (padDown(1, 0x1805d0))
                return;
        turnRight:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(world().edAngle);
                world().edAngleWas = r[2].uw[0];
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                world().edAngle = r[2].uw[0];
            }
        }
    wrap:
        r[2].ud[0] = sx(world().edAngle);
        r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            world().edAngle = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().edAngle);
        r[1].ud[0] = sd(r[2].ud[0]) < -1 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            world().edAngle = 2;
        }
        angle();
        f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = world().edAngleNow;
        f[14] = gpWord(call, -0x7f80);
        r[4] = {};
        if (call.callGuest(8, 0x1239d0, 0x18064c)) // AngleInterpolate
            return;
    interpolated:
        world().edAngleNow = f[0];
        r[16].ud[0] = sx(mode());
        r[2].ud[0] = sx(world().nowFocusParts);
        world().edPartsWas = r[2].uw[0];
        if (groundAt(0x1a1960, 0x180678)) // CEditGround::GetParts
            return;
    parts:
        world().nowFocusParts = r[2].uw[0];
        r[2].ud[0] = sbyte(w.editCursorStaticStarted);
        if (r[2].ud[0] == 0)
        {
            w.editCursorStatic = 0;
            r[2].ud[0] = 1;
            w.editCursorStaticStarted = 1;
        }
        // Build (modes 0 and 1): a key sets the part.
        r[2].ud[0] = sx(mode());
        r[1].ud[0] = r[2].ud[0] < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (padDown(0x40, 0x1806b8))
                return;
        setKey:
            if (r[2].ud[0] != 0)
            {
                r[19].ud[0] = 0xd;
                r[3].ud[0] = sx(world().mapNo);
                r[2].ud[0] = 4;
                if (r[3].ud[0] == r[2].ud[0])
                    r[19].ud[0] = 0x14d;
                r[4].ud[0] = sx(world().editGround);
                r[5].ud[0] = sx(world().edCursorPart);
                f[12] = local(0xc0);
                f[13] = local(0xc4);
                f[14] = local(0xc8);
                r[6].ud[0] = sx(world().edAngle);
                if (call.callGuest(8, 0x1a0470, 0x1806f8)) // CEditGround::SetMapParts
                    return;
            set:
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[4].ud[0] = sx(world().editGround);
                    r[5] = r[2];
                    if (call.callGuest(8, 0x1a19e0, 0x180710)) // CEditGround::SetBuildEffect
                        return;
                effect:
                    r[4] = r[19];
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x180724)) // SndSePlay
                        return;
                sound:
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = sx(0x1d19bf0);
                    r[5].ud[0] = sx(world().edCursorPart);
                    if (call.callGuest(8, 0x199fd0, 0x180738)) // CEditPartsInfo::GetPartsInfo
                        return;
                info:
                    // Mode 1, or the part's last one set: back to the move mode, the part and its angle dropped.
                    r[4].ud[0] = sx(mode());
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        if (r[2].ud[0] == 0)
                            goto moveMode;
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x18));
                        if (sd(r[3].ud[0]) <= 0)
                            goto moveMode;
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                        if (r[2].ud[0] != r[3].ud[0])
                            goto moveMode;
                    }
                    r[16].ud[0] = 3;
                    r[2].ud[0] = sx(0xffffffff);
                    world().edCursorPart = r[2].uw[0];
                    world().edAngle = 0;
                    world().edAngleWas = 0;
                }
            }
        }
    moveMode:
        // Move (mode 3): a key deletes the part under the cursor, the part focused, a key picks one up.
        r[3].ud[0] = sx(mode());
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (padDown(0x80, 0x1807a4))
                return;
        deleteKey:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().editGround);
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[6].ud[0] = sx(call.sp() + 0x114);
                f[12] = local(0xc0);
                f[13] = local(0xc4);
                f[14] = local(0xc8);
                if (call.callGuest(8, kDelete, 0x1807cc)) // CEditGround::DeleteMapParts
                    return;
            deleted:
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[4].ud[0] = 0xe;
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x18a110, 0x1807e4)) // EdSePlay
                        return;
                }
            }
        focus:
            r[20].ud[0] = sx(call.sp() + 0xc4);
            r[19].ud[0] = sx(call.sp() + 0xc8);
            r[4].ud[0] = sx(world().editGround);
            f[12] = local(0xc0);
            f[13] = word(call, r[20].uw[0]);
            f[14] = word(call, r[19].uw[0]);
            if (call.callGuest(8, 0x1a1d00, 0x180804)) // CEditGround::SetFocusParts
                return;
        focused:
            if (padDown(0x40, 0x180814))
                return;
        pickKey:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().nowFocusParts);
                if (r[4].ud[0] != 0)
                {
                    if (call.callGuest(8, kWidth, 0x180830)) // CMapParts::GetWidth
                        return;
                pickWidth:
                    r[21] = r[2];
                    r[4].ud[0] = sx(world().nowFocusParts);
                    if (call.callGuest(8, kHeight, 0x180840)) // CMapParts::GetHeight
                        return;
                pickHeight:
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        // A part with an area: its place kept (0x1D35C40, 0x1D359C0 with the ground's height), the cursor on it.
                        r[4].ud[0] = sx(world().nowFocusParts);
                        r[2].ud[0] = 0x1d30000;
                        r[5].ud[0] = sx(0x1d35c40);
                        if (call.callGuest(8, kPosition, 0x180860)) // CMapParts::GetPosition
                            return;
                    pickPos1:
                        r[4].ud[0] = sx(world().nowFocusParts);
                        r[2].ud[0] = 0x1d30000;
                        r[5].ud[0] = sx(0x1d359c0);
                        if (call.callGuest(8, kPosition, 0x180874))
                            return;
                    pickPos2:
                        if (groundAt(kGetAlt, 0x18088c)) // CEditGround::GetAlt
                            return;
                    pickAlt:
                        r[1].ud[0] = 0x1d30000;
                        nowPartsCursorPos(call.ram).y = f[0];
                        f[20] = word(call, r[18].uw[0]);
                        r[4].ud[0] = sx(world().nowFocusParts);
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, kPosition, 0x1808a8))
                            return;
                    pickPos3:
                        word(call, r[18].uw[0]) = f[20];
                        r[1].ud[0] = 0x1d30000;
                        nowCursorPos(call.ram).y = f[20];
                    }
                }
                r[4].ud[0] = sx(world().editGround);
                r[5].ud[0] = sx(call.sp() + 0x118);
                r[6].ud[0] = sx(call.sp() + 0x11c);
                f[12] = local(0xc0);
                f[13] = word(call, r[20].uw[0]);
                f[14] = word(call, r[19].uw[0]);
                if (call.callGuest(8, kDelete, 0x1808d4))
                    return;
            picked:
                if (sd(r[2].ud[0]) >= 0)
                {
                    // Picked up: build mode 1 with the part and its angle.
                    r[16].ud[0] = 1;
                    r[4].ud[0] = sx(local(0x118));
                    world().edCursorPart = r[4].uw[0];
                    r[3].ud[0] = sx(local(0x11c));
                    world().edAngle = r[3].uw[0];
                    f[0] = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, kAngleStep);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                    world().edAngleNow = f[0];
                    world().edAngleWas = r[3].uw[0];
                    r[1].ud[0] = 0x1d20000;
                    world().editMenuStatus.part = r[4].uw[0];
                }
            }
        }
        mode() = r[16].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, kDown2, 0x180940)) // CGamePad::Down
            return;
    clearKey:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().editGround);
            if (call.callGuest(8, 0x1a5510, 0x180954)) // CEditGround::Clear
                return;
        }
    cleared:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, kDown2, 0x180968))
            return;
    saveKey:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().editGround);
            r[5] = {};
            if (call.callGuest(8, 0x1a4780, 0x180980)) // CEditGround::Save
                return;
        }
    saved:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x10;
        if (call.callGuest(8, kDown2, 0x180994))
            return;
    loadKey:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().editGround);
            r[5] = {};
            if (call.callGuest(8, 0x1a4910, 0x1809ac)) // CEditGround::Load
                return;
        }
    loaded:
        // On the ground's area the cursor stays above the ground.
        if (groundAt(kAreaCode, 0x1809c4))
            return;
    areaCode:
        if (sd(r[2].ud[0]) >= 0)
        {
            if (groundAt(kGetAlt, 0x1809e4))
                return;
        alt:
            {
                f[13] = word(call, r[18].uw[0]);
                const bool c = bozo::ps2f::lt(f[13], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto framed;
            }
            r[4].ud[0] = sx(world().editGround);
            f[12] = local(0x90);
            f[14] = word(call, r[17].uw[0]);
            if (call.callGuest(8, kGetAlt, 0x180a0c))
                return;
        altSet:
            word(call, r[18].uw[0]) = f[0];
        }
    framed:
        r[4].ud[0] = sx(gpWord(call, kCursor));
        cursor();
        if (call.callGuest(8, 0x127e80, 0x180a28))
            return;
    framePos:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = sx(0x1d35c50);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, kCopy, 0x180a3c))
            return;
    copied3:
        // The message window: the part's atora message (a new part closes the old one), held while it moves.
        r[4].ud[0] = sx(world().nowFocusParts);
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, kWidth, 0x180a50))
                return;
        width:
            r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().nowFocusParts);
                if (call.callGuest(8, kHeight, 0x180a68))
                    return;
            }
        height:
            r[2].ud[0] = sx(world().nowFocusParts);
            r[4].ud[0] = sx(world().mapNo);
            r[5].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[2].uw[0]));
            if (call.callGuest(8, 0x218cc0, 0x180a7c)) // GetAtraMsgNo
                return;
        msgNo:
            r[1].ud[0] = 0x1d20000;
            editNameMes(call.ram).textVar0 = r[2].uw[0];
            r[3].ud[0] = sx(world().edPartsWas);
            r[2].ud[0] = sx(world().nowFocusParts);
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (mesWin(0xffffffff, 0x180aa8))
                    return;
            }
        mesNew:
            r[2].ud[0] = sx(world().drawPartsNameCount);
            if (sd(r[2].ud[0]) > 0)
            {
                if (mesWin(0xffffffff, 0x180ac8))
                    return;
            mesMoved:
                r[2].ud[0] = sx(0xffffffff);
                world().partsNameNum = r[2].uw[0];
                goto mesDone;
            }
            if (mesWin(1, 0x180aec))
                return;
        mesShown:
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(editNameMes(call.ram).cols);
            world().partsNameNum = r[2].uw[0];
        }
        else
        {
            if (mesWin(0xffffffff, 0x180b14))
                return;
        }
    mesDone:
        r[2].ud[0] = sx(world().drawPartsNameCount);
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        world().drawPartsNameCount = r[2].uw[0];
        r[2].ud[0] = sx(world().drawPartsNameCount);
        if (sd(r[2].ud[0]) < 0)
            world().drawPartsNameCount = 0;
        camera();
        if (call.callGuest(8, 0x124b00, 0x180b40)) // CCameraFollow::FollowOn
            return;
    followOn:
        camera();
        cursor();
        if (call.callGuest(8, 0x124ae0, 0x180b5c)) // CCameraFollow::SetFollow
            return;
    followed:
        // The help line by the mode: the walk's (-1, with CheckEditToWalk), the build's, the move's.
        r[4].ud[0] = sx(mode());
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x17fd20, 0x180b7c)) // CheckEditToWalk
                return;
        walk:
            r[4] = r[2];
            if (call.callGuest(8, 0x1737c0, 0x180b88)) // EdEditMainHelpMes
                return;
        }
    helpMain:
        r[3].ud[0] = sx(mode());
        r[1].ud[0] = r[3].ud[0] < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().edCursorPart);
            if (call.callGuest(8, 0x173880, 0x180ba8)) // EdEditBuildHelpMes
                return;
        }
    helpBuild:
        r[4].ud[0] = sx(mode());
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x173930, 0x180bc4)) // EdEditMoveHelpMes
                return;
        }
    out:
        f[24] = local(0x10);
        f[23] = local(0xc);
        f[22] = local(8);
        f[21] = local(4);
        f[20] = local(0);
        call.close(0x120, saves);
    }
    DC_RESUMES(0x1800c0, 0x180190, 0x1801a0, 0x1801b0, 0x1801c8, 0x1801e8, 0x180200, 0x180238, 0x18024c, 0x180268,
               0x180284, 0x1802a0, 0x1802b8, 0x1802c8, 0x1802dc, 0x1802ec, 0x180308, 0x180330, 0x1803a0, 0x1803f4,
               0x180400, 0x180438, 0x180448, 0x180468, 0x180488, 0x1804c0, 0x1804e8, 0x18051c, 0x180548, 0x18055c,
               0x1805a0, 0x1805d0, 0x18064c, 0x180678, 0x1806b8, 0x1806f8, 0x180710, 0x180724, 0x180738, 0x1807a4,
               0x1807cc, 0x1807e4, 0x180804, 0x180814, 0x180830, 0x180840, 0x180860, 0x180874, 0x18088c, 0x1808a8,
               0x1808d4, 0x180940, 0x180954, 0x180968, 0x180980, 0x180994, 0x1809ac, 0x1809c4, 0x1809e4, 0x180a0c,
               0x180a28, 0x180a3c, 0x180a50, 0x180a68, 0x180a7c, 0x180aa8, 0x180ac8, 0x180aec, 0x180b14, 0x180b40,
               0x180b5c, 0x180b7c, 0x180b88, 0x180ba8, 0x180bc4);

    // void MoveCamera(CCameraFollow *camera) at 0x17F2C0: the right stick turns and raises the follow camera (its
    // height up to 30, unless edDebugCamera), the shoulder buttons turn it.
    DC_ROUTINE(0x17f2c0, "MoveCamera__FP13CCameraFollow", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x17f2e4: goto L17f2e4;
        case 0x17f2f8: goto L17f2f8;
        case 0x17f308: goto L17f308;
        case 0x17f320: goto L17f320;
        case 0x17f348: goto L17f348;
        case 0x17f360: goto L17f360;
        case 0x17f38c: goto L17f38c;
        case 0x17f3a4: goto L17f3a4;
        case 0x17f3b8: goto L17f3b8;
        case 0x17f3d0: goto L17f3d0;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b690, 0x17f2e4)) // CGamePad::GetRXf
            return;
    L17f2e4:
        f[20] = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b6d0, 0x17f2f8)) // CGamePad::GetRYf
            return;
    L17f2f8:
        f[12] = f[0] ^ 0x80000000;
        r[4] = r[16];
        if (call.callGuest(8, 0x124bd0, 0x17f308)) // CCameraFollow::AddHeight
            return;
    L17f308:
        r[2].ud[0] = sx(w.edDebugCamera);
        if (r[2].ud[0] == 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x124bc0, 0x17f320)) // CCameraFollow::GetHeight
                return;
        L17f320:
            r[2].ud[0] = 0x41f00000;
            f[12] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[0], f[12]);
                call.leaveCondition(c);
                if (c)
                    goto L17f348;
            }
            r[4] = r[16];
            if (call.callGuest(8, 0x124bb0, 0x17f348)) // CCamera::SetHeight
                return;
        }
    L17f348:
        f[1] = f[20] ^ 0x80000000;
        f[0] = gpWord(call, -0x7e10);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4] = r[16];
        if (call.callGuest(8, 0x124b50, 0x17f360)) // CCameraFollow::AddAngle
            return;
    L17f360:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L17f3d0;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 8;
        if (call.callGuest(8, 0x12b810, 0x17f38c)) // CGamePad::On
            return;
    L17f38c:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            f[12] = gpWord(call, -0x7dc8);
            if (call.callGuest(8, 0x124b50, 0x17f3a4)) // CCameraFollow::AddAngle
                return;
        }
    L17f3a4:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x12b810, 0x17f3b8)) // CGamePad::On
            return;
    L17f3b8:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            f[12] = gpWord(call, -0x7e88);
            if (call.callGuest(8, 0x124b50, 0x17f3d0)) // CCameraFollow::AddAngle
                return;
        }
    L17f3d0:
        f[20] = word(call, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x17f2c0, 0x17f2e4, 0x17f2f8, 0x17f308, 0x17f320, 0x17f348, 0x17f360, 0x17f38c, 0x17f3a4, 0x17f3b8,
               0x17f3d0);

    // void MoveChara(): the town's frame: the event lock, the main character moved (MoveCharacter) or the debug
    // camera, the follow camera, the villagers.
    DC_ROUTINE(0x17f460, "MoveChara__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17f49c: goto L17f49c;
        case 0x17f520: goto L17f520;
        case 0x17f540: goto L17f540;
        case 0x17f568: goto L17f568;
        case 0x17f5b0: goto L17f5b0;
        case 0x17f5cc: goto L17f5cc;
        case 0x17f5e4: goto L17f5e4;
        case 0x17f5f4: goto L17f5f4;
        case 0x17f62c: goto L17f62c;
        case 0x17f63c: goto L17f63c;
        case 0x17f660: goto L17f660;
        case 0x17f690: goto L17f690;
        case 0x17f6a8: goto L17f6a8;
        case 0x17f6c8: goto L17f6c8;
        case 0x17f704: goto L17f704;
        case 0x17f71c: goto L17f71c;
        case 0x17f730: goto L17f730;
        case 0x17f750: goto L17f750;
        case 0x17f76c: goto L17f76c;
        case 0x17f788: goto L17f788;
        case 0x17f7a0: goto L17f7a0;
        case 0x17f7ac: goto L17f7ac;
        case 0x17f7c4: goto L17f7c4;
        case 0x17f7d4: goto L17f7d4;
        case 0x17f7ec: goto L17f7ec;
        case 0x17f808: goto L17f808;
        case 0x17f820: goto L17f820;
        case 0x17f898: goto L17f898;
        case 0x17f8b8: goto L17f8b8;
        case 0x17f8d8: goto L17f8d8;
        case 0x17f8ec: goto L17f8ec;
        case 0x17f90c: goto L17f90c;
        case 0x17f92c: goto L17f92c;
        case 0x17f940: goto L17f940;
        case 0x17f970: goto L17f970;
        case 0x17f988: goto L17f988;
        default: break;
        }
        call.open(0x100, saves);
        f[0] = world().editNowTime;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).scale = f[0];
        r[2].ud[0] = 0x1d30000;
        r[2].ud[0] = 0x1d34540;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).camera = r[2].uw[0];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35440;
        if (call.callGuest(8, 0x124b10, 0x17f49c)) // CCamera::FollowOff
            return;
    L17f49c:
        r[2].ud[0] = 0x1d30000;
        r[2].ud[0] = 0x1d35440;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).viewCamera = r[2].uw[0];
        r[2].ud[0] = sx(w.edEventLock);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).eventLock = r[2].uw[0];
        r[2].ud[0] = sx(world().edChara);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).chara = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).inside = 0;
        r[2].ud[0] = sx(world().editGround);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).ground = r[2].uw[0];
        r[3].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x3260;
        r[2].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).eventPoints = r[2].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x5db0));
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).eventPointsNum = r[2].uw[0];
        r[2].ud[0] = sx(world().gameMode);
        r[2].ud[0] = r[2].ud[0] ^ 0x10;
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).modeFlag = r[2].uw[0];
        if (call.callGuest(8, 0x16a160, 0x17f520)) // EdMoveChara
            return;
    L17f520:
        r[1].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(edMoveCharaInfo(call.ram).systemEvent);
        if (sd(r[4].ud[0]) > 0)
        {
            r[2].ud[0] = 0x1d30000;
            r[5].ud[0] = 0x1d34540;
            if (call.callGuest(8, 0x177ac0, 0x17f540)) // RunSystemEvent
                return;
        L17f540:
        }
        else
        {
            r[1].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(edMoveCharaInfo(call.ram).event);
            if (sd(r[4].ud[0]) > 0)
            {
                r[2].ud[0] = 0x1d30000;
                r[5].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x1779f0, 0x17f568)) // RunEvent
                    return;
            L17f568:
                goto L17f898;
            }
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edMoveCharaInfo(call.ram).eventHit);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[16].ud[0] = 0x1d196a0;
                r[3].ud[0] = sx(word(call, r[16].uw[0]));
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L17f898;
                r[2].ud[0] = sx(edMoveCharaInfo(call.ram).eventPoint);
                r[4].ud[0] = sx(r[2].uw[0] + 0x30);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ac80;
                if (call.callGuest(8, 0x105420, 0x17f5b0)) // strcmp
                    return;
            L17f5b0:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 0x82;
                    r[2].ud[0] = 0x1d30000;
                    r[5].ud[0] = 0x1d34540;
                    if (call.callGuest(8, 0x1779f0, 0x17f5cc)) // RunEvent
                        return;
                L17f5cc:
                    goto L17f898;
                }
                r[4].ud[0] = 0x40;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x169990, 0x17f5e4)) // EdPadDown
                    return;
            L17f5e4:
                if (r[2].ud[0] == 0)
                    goto L17f898;
                if (call.callGuest(8, 0x16a120, 0x17f5f4)) // EdCheckViewMode
                    return;
            L17f5f4:
                if (r[2].ud[0] != 0)
                    goto L17f898;
                r[2].ud[0] = sx(w.edEventLock);
                if (r[2].ud[0] != 0)
                    goto L17f898;
                r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x50));
                r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = 0x1d40000;
                    r[4].ud[0] = 0x1d3d1d0;
                    r[5] = r[16];
                    if (call.callGuest(8, 0x16d7f0, 0x17f62c)) // EdInitGotoInterior
                        return;
                L17f62c:
                    r[4] = r[2];
                    r[5].ud[0] = sx(world().talkCamera);
                    if (call.callGuest(8, 0x1779f0, 0x17f63c)) // RunEvent
                        return;
                L17f63c:
                    goto L17f898;
                }
                r[4].ud[0] = sx(r[3].uw[0] + 0x30);
                r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
                r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x1c));
                r[7] = r[16];
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x17ede0, 0x17f660)) // GotoInterior
                    return;
            L17f660:
                goto L17f898;
            }
            r[2].ud[0] = sx(world().edFrames);
            r[1].ud[0] = sd(r[2].ud[0]) < 61 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x17f690))
                    return;
            L17f690:
                r[4].ud[0] = sx(world().editGround);
                f[12] = word(call, call.sp() + 0x30);
                f[13] = word(call, call.sp() + 0x34);
                f[14] = word(call, call.sp() + 0x38);
                if (call.callGuest(8, 0x1a1960, 0x17f6a8)) // CEditGround::GetParts
                    return;
            L17f6a8:
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = sx(word(call, r[2].uw[0] + 0xf0));
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = 0x1d19bf0;
                    r[5] = r[16];
                    if (call.callGuest(8, 0x199fd0, 0x17f6c8)) // CEditPartsInfo::GetPartsInfo
                        return;
                L17f6c8:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                            r[2].ud[0] = r[2].ud[0] & 0x1;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x1d20000;
                                r[4].ud[0] = 0x1d19bf0;
                                r[5] = r[16];
                                if (call.callGuest(8, 0x19a020, 0x17f704)) // CEditPartsInfo::CheckComplete
                                    return;
                            L17f704:
                                if (r[2].ud[0] != 0)
                                {
                                    r[4].ud[0] = sx(r[16].uw[0] + 0xc8);
                                    r[5] = {};
                                    if (call.callGuest(8, 0x177b70, 0x17f71c)) // FadeOutToEvent
                                        return;
                                }
                            }
                        }
                    }
                }
            }
        L17f71c:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x17f730)) // CGamePad::Down
                return;
        L17f730:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x17f750))
                    return;
            L17f750:
                r[17].ud[0] = sx(call.sp() + 0x34);
                r[4].ud[0] = sx(world().editGround);
                f[12] = word(call, call.sp() + 0x30);
                f[13] = word(call, r[17].uw[0]);
                f[14] = word(call, call.sp() + 0x38);
                if (call.callGuest(8, 0x1a1960, 0x17f76c)) // CEditGround::GetParts
                    return;
            L17f76c:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x19a7b0, 0x17f788)) // CMapParts::GetPosition
                        return;
                L17f788:
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[16].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x17f7a0))
                        return;
                L17f7a0:
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x1218a8, 0x17f7ac)) // sceVu0UnitMatrix
                        return;
                L17f7ac:
                    r[16].ud[0] = sx(call.sp() + 0x44);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5] = r[4];
                    f[12] = word(call, r[16].uw[0]);
                    if (call.callGuest(8, 0x121a98, 0x17f7c4)) // sceVu0RotMatrixY
                        return;
                L17f7c4:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x121830, 0x17f7d4)) // sceVu0CopyVector
                        return;
                L17f7d4:
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x9c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x1216c8, 0x17f7ec)) // sceVu0InversMatrix
                        return;
                L17f7ec:
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x3c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x30);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6] = r[4];
                    if (call.callGuest(8, 0x121588, 0x17f808)) // sceVu0ApplyMatrix
                        return;
                L17f808:
                    r[4].ud[0] = sx(world().edChara);
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x17f820))
                        return;
                L17f820:
                    f[1] = word(call, r[17].uw[0]);
                    f[0] = word(call, r[16].uw[0]);
                    f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, r[17].uw[0]) = f[1];
                    f[0] = gpWord(call, -0x7ed8);
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L17f854;
                    }
                    f[1] = word(call, r[17].uw[0]);
                    f[0] = gpWord(call, -0x7d50);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, r[17].uw[0]) = f[0];
                L17f854:
                    f[1] = word(call, r[17].uw[0]);
                    f[0] = gpWord(call, -0x7ccc);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L17f898;
                    }
                    f[0] = gpWord(call, -0x7cc8);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[17].uw[0]) = f[0];
                    goto L17f898;
                }
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x17f898))
                    return;
            }
        }
    L17f898:
        r[2].ud[0] = 0x42940000;
        f[14] = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        f[12] = edMoveCharaInfo(call.ram).motionTimeA;
        r[1].ud[0] = 0x1d20000;
        f[13] = edMoveCharaInfo(call.ram).motionTimeB;
        if (call.callGuest(8, 0x177690, 0x17f8b8)) // CheckMotionTime
            return;
    L17f8b8:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().edChara);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x17f8d8))
                return;
        L17f8d8:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d34460;
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x1638f0, 0x17f8ec)) // CRunEffect::Set
                return;
        }
    L17f8ec:
        r[2].ud[0] = 0x42a80000;
        f[14] = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        f[12] = edMoveCharaInfo(call.ram).motionTimeA;
        r[1].ud[0] = 0x1d20000;
        f[13] = edMoveCharaInfo(call.ram).motionTimeB;
        if (call.callGuest(8, 0x177690, 0x17f90c)) // CheckMotionTime
            return;
    L17f90c:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().edChara);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x17f92c))
                return;
        L17f92c:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d34460;
            r[5].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x1638f0, 0x17f940)) // CRunEffect::Set
                return;
        }
    L17f940:
        r[4].ud[0] = sx(world().gameMode);
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(world().mapNo);
            r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d329d0;
                if (call.callGuest(8, 0x186ef0, 0x17f970)) // EdMoveVillager
                    return;
            L17f970:
                goto L17f988;
            }
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d329d0;
            if (call.callGuest(8, 0x1874b0, 0x17f988)) // EdMoveVillagerSubMap
                return;
        }
    L17f988:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x17f460, 0x17f49c, 0x17f520, 0x17f540, 0x17f568, 0x17f5b0, 0x17f5cc, 0x17f5e4, 0x17f5f4, 0x17f62c,
               0x17f63c, 0x17f660, 0x17f690, 0x17f6a8, 0x17f6c8, 0x17f704, 0x17f71c, 0x17f730, 0x17f750, 0x17f76c,
               0x17f788, 0x17f7a0, 0x17f7ac, 0x17f7c4, 0x17f7d4, 0x17f7ec, 0x17f808, 0x17f820, 0x17f898, 0x17f8b8,
               0x17f8d8, 0x17f8ec, 0x17f90c, 0x17f92c, 0x17f940, 0x17f970, 0x17f988);

    // int EditLoop(): the town's frame by its GameMode: the pad, the view mode, the edit mode (MainEditMode), the
    // events, the menus, the map list, the doors into the interiors (EditInLoop), the fades, the sound, the map jumps;
    // MainDraw. 1 when it leaves for a map jump.
    DC_ROUTINE(0x1797e0, "EditLoop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x17980c: goto L17980c;
        case 0x179858: goto L179858;
        case 0x17988c: goto L17988c;
        case 0x1798c0: goto L1798c0;
        case 0x1798cc: goto L1798cc;
        case 0x179900: goto L179900;
        case 0x17990c: goto L17990c;
        case 0x179964: goto L179964;
        case 0x17996c: goto L17996c;
        case 0x179998: goto L179998;
        case 0x1799e4: goto L1799e4;
        case 0x179a00: goto L179a00;
        case 0x179a18: goto L179a18;
        case 0x179a24: goto L179a24;
        case 0x179a30: goto L179a30;
        case 0x179a3c: goto L179a3c;
        case 0x179a48: goto L179a48;
        case 0x179a7c: goto L179a7c;
        case 0x179a84: goto L179a84;
        case 0x179a98: goto L179a98;
        case 0x179ab0: goto L179ab0;
        case 0x179ac8: goto L179ac8;
        case 0x179ae4: goto L179ae4;
        case 0x179b04: goto L179b04;
        case 0x179b0c: goto L179b0c;
        case 0x179b40: goto L179b40;
        case 0x179b5c: goto L179b5c;
        case 0x179b78: goto L179b78;
        case 0x179b8c: goto L179b8c;
        case 0x179ba0: goto L179ba0;
        case 0x179bbc: goto L179bbc;
        case 0x179c08: goto L179c08;
        case 0x179c18: goto L179c18;
        case 0x179c30: goto L179c30;
        case 0x179c64: goto L179c64;
        case 0x179c78: goto L179c78;
        case 0x179c8c: goto L179c8c;
        case 0x179c9c: goto L179c9c;
        case 0x179cb0: goto L179cb0;
        case 0x179cc4: goto L179cc4;
        case 0x179cdc: goto L179cdc;
        case 0x179ce8: goto L179ce8;
        case 0x179cf4: goto L179cf4;
        case 0x179cfc: goto L179cfc;
        case 0x179d08: goto L179d08;
        case 0x179d18: goto L179d18;
        case 0x179d2c: goto L179d2c;
        case 0x179d38: goto L179d38;
        case 0x179d44: goto L179d44;
        case 0x179d60: goto L179d60;
        case 0x179d84: goto L179d84;
        case 0x179d98: goto L179d98;
        case 0x179db4: goto L179db4;
        case 0x179dd0: goto L179dd0;
        case 0x179e40: goto L179e40;
        case 0x179e7c: goto L179e7c;
        case 0x179ebc: goto L179ebc;
        case 0x179ed0: goto L179ed0;
        case 0x179ef8: goto L179ef8;
        case 0x179fc4: goto L179fc4;
        case 0x179f70: goto L179f70;
        case 0x179ff8: goto L179ff8;
        case 0x17a010: goto L17a010;
        case 0x17a020: goto L17a020;
        case 0x17a034: goto L17a034;
        case 0x17a058: goto L17a058;
        case 0x17a064: goto L17a064;
        case 0x17a088: goto L17a088;
        case 0x17a098: goto L17a098;
        case 0x17a090: goto L17a090;
        case 0x17a0c8: goto L17a0c8;
        case 0x17a0dc: goto L17a0dc;
        case 0x17a0f0: goto L17a0f0;
        case 0x17a10c: goto L17a10c;
        case 0x17aac8: goto L17aac8;
        case 0x17a1c8: goto L17a1c8;
        case 0x17a304: goto L17a304;
        case 0x17a808: goto L17a808;
        case 0x17a348: goto L17a348;
        case 0x17aaa0: goto L17aaa0;
        case 0x17a6b8: goto L17a6b8;
        case 0x17a754: goto L17a754;
        case 0x17a408: goto L17a408;
        case 0x17a2ac: goto L17a2ac;
        case 0x17a154: goto L17a154;
        case 0x17a160: goto L17a160;
        case 0x17a168: goto L17a168;
        case 0x17a170: goto L17a170;
        case 0x17a1a0: goto L17a1a0;
        case 0x17a1c0: goto L17a1c0;
        case 0x17a1dc: goto L17a1dc;
        case 0x17a1e4: goto L17a1e4;
        case 0x17a1ec: goto L17a1ec;
        case 0x17a21c: goto L17a21c;
        case 0x17a23c: goto L17a23c;
        case 0x17a254: goto L17a254;
        case 0x17a270: goto L17a270;
        case 0x17a284: goto L17a284;
        case 0x17a2a0: goto L17a2a0;
        case 0x17a2c0: goto L17a2c0;
        case 0x17a2c8: goto L17a2c8;
        case 0x17a2d0: goto L17a2d0;
        case 0x17a2d8: goto L17a2d8;
        case 0x17a2f0: goto L17a2f0;
        case 0x17a318: goto L17a318;
        case 0x17a320: goto L17a320;
        case 0x17a338: goto L17a338;
        case 0x17a364: goto L17a364;
        case 0x17a378: goto L17a378;
        case 0x17a380: goto L17a380;
        case 0x17a398: goto L17a398;
        case 0x17a3b0: goto L17a3b0;
        case 0x17a3c8: goto L17a3c8;
        case 0x17a3e0: goto L17a3e0;
        case 0x17a3fc: goto L17a3fc;
        case 0x17a424: goto L17a424;
        case 0x17a438: goto L17a438;
        case 0x17a450: goto L17a450;
        case 0x17a470: goto L17a470;
        case 0x17a478: goto L17a478;
        case 0x17a49c: goto L17a49c;
        case 0x17a4d0: goto L17a4d0;
        case 0x17a4e0: goto L17a4e0;
        case 0x17a4f8: goto L17a4f8;
        case 0x17a528: goto L17a528;
        case 0x17a534: goto L17a534;
        case 0x17a53c: goto L17a53c;
        case 0x17a544: goto L17a544;
        case 0x17a594: goto L17a594;
        case 0x17a59c: goto L17a59c;
        case 0x17a5d0: goto L17a5d0;
        case 0x17a5d8: goto L17a5d8;
        case 0x17a5f8: goto L17a5f8;
        case 0x17a5e4: goto L17a5e4;
        case 0x17a618: goto L17a618;
        case 0x17a620: goto L17a620;
        case 0x17a634: goto L17a634;
        case 0x17a64c: goto L17a64c;
        case 0x17a660: goto L17a660;
        case 0x17a668: goto L17a668;
        case 0x17a69c: goto L17a69c;
        case 0x17a6ac: goto L17a6ac;
        case 0x17a6c0: goto L17a6c0;
        case 0x17a740: goto L17a740;
        case 0x17a748: goto L17a748;
        case 0x17a75c: goto L17a75c;
        case 0x17a774: goto L17a774;
        case 0x17a784: goto L17a784;
        case 0x17a78c: goto L17a78c;
        case 0x17a7a4: goto L17a7a4;
        case 0x17a7bc: goto L17a7bc;
        case 0x17a7d8: goto L17a7d8;
        case 0x17a7fc: goto L17a7fc;
        case 0x17a820: goto L17a820;
        case 0x17a858: goto L17a858;
        case 0x17a86c: goto L17a86c;
        case 0x17a82c: goto L17a82c;
        case 0x17a8b4: goto L17a8b4;
        case 0x17a8cc: goto L17a8cc;
        case 0x17a8e4: goto L17a8e4;
        case 0x17a908: goto L17a908;
        case 0x17a934: goto L17a934;
        case 0x17a94c: goto L17a94c;
        case 0x17a960: goto L17a960;
        case 0x17a968: goto L17a968;
        case 0x17a98c: goto L17a98c;
        case 0x17a9a0: goto L17a9a0;
        case 0x17a998: goto L17a998;
        case 0x17a9c8: goto L17a9c8;
        case 0x17a9b4: goto L17a9b4;
        case 0x17a9e8: goto L17a9e8;
        case 0x17aa00: goto L17aa00;
        case 0x17aa40: goto L17aa40;
        case 0x17a9f4: goto L17a9f4;
        case 0x17aa70: goto L17aa70;
        case 0x17aa98: goto L17aa98;
        case 0x17aab0: goto L17aab0;
        case 0x17aad8: goto L17aad8;
        case 0x17aae8: goto L17aae8;
        case 0x17aaf8: goto L17aaf8;
        case 0x17ab44: goto L17ab44;
        case 0x17ab6c: goto L17ab6c;
        case 0x17abc0: goto L17abc0;
        case 0x17abe8: goto L17abe8;
        case 0x17ab98: goto L17ab98;
        case 0x17abf8: goto L17abf8;
        case 0x17ac14: goto L17ac14;
        case 0x17abb8: goto L17abb8;
        case 0x17abf0: goto L17abf0;
        case 0x17ac0c: goto L17ac0c;
        case 0x17ac1c: goto L17ac1c;
        case 0x17ac44: goto L17ac44;
        case 0x17ac60: goto L17ac60;
        case 0x17ac8c: goto L17ac8c;
        case 0x17ac9c: goto L17ac9c;
        case 0x17ace0: goto L17ace0;
        case 0x17acf4: goto L17acf4;
        case 0x17ad08: goto L17ad08;
        case 0x17ad1c: goto L17ad1c;
        case 0x17ad30: goto L17ad30;
        case 0x17ad44: goto L17ad44;
        case 0x17ad5c: goto L17ad5c;
        case 0x17ad80: goto L17ad80;
        case 0x17ad90: goto L17ad90;
        case 0x17ada8: goto L17ada8;
        case 0x17adc0: goto L17adc0;
        case 0x17add8: goto L17add8;
        case 0x17ae24: goto L17ae24;
        case 0x17ae44: goto L17ae44;
        case 0x17ae50: goto L17ae50;
        case 0x17ae78: goto L17ae78;
        case 0x17ae88: goto L17ae88;
        case 0x17ae9c: goto L17ae9c;
        case 0x17aeb0: goto L17aeb0;
        case 0x17aec4: goto L17aec4;
        case 0x17aed8: goto L17aed8;
        case 0x17aeec: goto L17aeec;
        case 0x17af00: goto L17af00;
        case 0x17af20: goto L17af20;
        case 0x17af70: goto L17af70;
        case 0x17af90: goto L17af90;
        case 0x17afb8: goto L17afb8;
        case 0x17afd8: goto L17afd8;
        case 0x17affc: goto L17affc;
        case 0x17b01c: goto L17b01c;
        case 0x17b070: goto L17b070;
        case 0x17b080: goto L17b080;
        case 0x17b094: goto L17b094;
        case 0x17b0ac: goto L17b0ac;
        case 0x17b0bc: goto L17b0bc;
        case 0x17b0d4: goto L17b0d4;
        case 0x17b0e8: goto L17b0e8;
        case 0x17b110: goto L17b110;
        case 0x17b12c: goto L17b12c;
        case 0x17b148: goto L17b148;
        case 0x17b158: goto L17b158;
        case 0x17b180: goto L17b180;
        case 0x17b190: goto L17b190;
        case 0x17b1bc: goto L17b1bc;
        case 0x17b1d8: goto L17b1d8;
        case 0x17b234: goto L17b234;
        case 0x17b244: goto L17b244;
        case 0x17b2b8: goto L17b2b8;
        case 0x17b2c4: goto L17b2c4;
        case 0x17b338: goto L17b338;
        case 0x17b360: goto L17b360;
        case 0x17b398: goto L17b398;
        case 0x17b3b0: goto L17b3b0;
        case 0x17b430: goto L17b430;
        case 0x17b46c: goto L17b46c;
        case 0x17b47c: goto L17b47c;
        case 0x17b48c: goto L17b48c;
        case 0x17b4a0: goto L17b4a0;
        case 0x17b4b4: goto L17b4b4;
        case 0x17b4c8: goto L17b4c8;
        case 0x17b4e8: goto L17b4e8;
        case 0x17b4f8: goto L17b4f8;
        case 0x17b520: goto L17b520;
        case 0x17b530: goto L17b530;
        case 0x17b548: goto L17b548;
        case 0x17b564: goto L17b564;
        case 0x17b580: goto L17b580;
        case 0x17b5a0: goto L17b5a0;
        case 0x17b5c4: goto L17b5c4;
        case 0x17b5e4: goto L17b5e4;
        case 0x17b5f0: goto L17b5f0;
        case 0x17b640: goto L17b640;
        case 0x17b64c: goto L17b64c;
        case 0x17b678: goto L17b678;
        case 0x17b684: goto L17b684;
        case 0x17b6d0: goto L17b6d0;
        case 0x17b6f4: goto L17b6f4;
        case 0x17b718: goto L17b718;
        case 0x17b744: goto L17b744;
        case 0x17b794: goto L17b794;
        case 0x17b7a4: goto L17b7a4;
        default: break;
        }
        call.open(0x3f0, saves);
        word(call, call.sp()) = f[20];
        world().gotoReturnMenu = 0;
        r[4].ud[0] = 0x800;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x169990, 0x17980c)) // EdPadDown
            return;
    L17980c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            world().gotoReturnMenu = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().mapNo);
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(w.edFrames);
            r[2].ud[0] = 0x3c;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(world().gameMode);
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x173830, 0x179858)) // EdWalkToEditMes
                        return;
                }
            }
        }
    L179858:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edViewLastSet));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            w.edViewLast = r[2].uw[0];
            r[2].ud[0] = 1;
            w.edViewLastSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[3].ud[0] = sx(world().gameMode);
        r[2].ud[0] = 0xe;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.callGuest(8, 0x16a120, 0x17988c)) // EdCheckViewMode
                return;
        L17988c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x10000;
                r[2].ud[0] = r[2].ud[0] | 0xfffe;
                f[0] = r[2].uw[0];
                f[14] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x44480000;
                f[12] = r[2].uw[0];
                r[2].ud[0] = 0x40800000;
                f[13] = r[2].uw[0];
                if (call.callGuest(8, 0x12d6e0, 0x1798c0)) // MGSetRenderInfo
                    return;
            L1798c0:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x12e270, 0x1798cc)) // MGScisioringForce
                    return;
            L1798cc:
                goto L17990c;
            }
            r[2].ud[0] = 0x10000;
            r[2].ud[0] = r[2].ud[0] | 0xfffe;
            f[0] = r[2].uw[0];
            f[14] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x44480000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x40a00000;
            f[13] = r[2].uw[0];
            if (call.callGuest(8, 0x12d6e0, 0x179900)) // MGSetRenderInfo
                return;
        L179900:
            r[4] = {};
            if (call.callGuest(8, 0x12e270, 0x17990c)) // MGScisioringForce
                return;
        }
    L17990c:
        r[2].ud[0] = sx(world().edChara);
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.chara = r[2].uw[0];
        r[2].ud[0] = sx(world().editGround);
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word0C = r[2].uw[0];
        r[2].ud[0] = sx(world().talkCamera);
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word18 = r[2].uw[0];
        r[2].ud[0] = sx(w.edIbox0Model);
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word10 = r[2].uw[0];
        r[2].ud[0] = 0x1d30000;
        r[2].ud[0] = 0x1d35750;
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word14 = r[2].uw[0];
        goto L179964;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x179964)) // sceVif1PkCall
            return;
    L179964:
        if (call.callGuest(8, 0x177fa0, 0x17996c)) // EdSetFlag
            return;
    L17996c:
        f[0] = world().editNowTime;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).nowTime = f[0];
        r[3].ud[0] = sx(world().editGround);
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x5f14) = r[2].uw[0];
        r[4].ud[0] = sx(w.saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x179998)) // CSaveData::GetConfigData
            return;
    L179998:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        if (r[2].ud[0] != 0)
        {
            f[0] = gpWord(call, -0x7f60);
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).textSpeedNormal = f[0];
        }
        else
        {
            f[0] = gpWord(call, -0x7f84);
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).textSpeedNormal = f[0];
        }
        r[4].ud[0] = sx(world().gameMode);
        r[2].ud[0] = 0xc;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
            world().edInterior = r[2].uw[0];
            if (call.callGuest(8, 0x19c2b0, 0x1799e4)) // EditInLoop
                return;
        L1799e4:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = 0x63;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    if (call.callGuest(8, 0x177d40, 0x179a00)) // EditExit
                        return;
                L179a00:
                    r[2].ud[0] = 1;
                    goto L17b7a8;
                }
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179a18)) // sceGsSyncV
                    return;
            L179a18:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179a24)) // sceGsSyncV
                    return;
            L179a24:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179a30)) // sceGsSyncV
                    return;
            L179a30:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179a3c)) // sceGsSyncV
                    return;
            L179a3c:
                world().simpleEvent = 0;
                if (call.callGuest(8, 0x177800, 0x179a48)) // LoadScript
                    return;
            L179a48:
                word(call, call.sp() + 0x3a0) = 0;
                word(call, call.sp() + 0x3a4) = 0;
                r[2].ud[0] = 0x2800;
                word(call, call.sp() + 0x3a8) = r[2].uw[0];
                r[2].ud[0] = 0xe00;
                word(call, call.sp() + 0x3ac) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x3a0);
                r[5] = {};
                r[6] = {};
                r[7] = {};
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x12fa70, 0x179a7c)) // MGFillBox
                    return;
            L179a7c:
                if (call.callGuest(8, 0x12d100, 0x179a84)) // MGEndFrame
                    return;
            L179a84:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0xf;
                if (call.callGuest(8, 0x133700, 0x179a98)) // CTextureManager::DeleteTextureBlock
                    return;
            L179a98:
                r[1].ud[0] = 0x1d20000;
                edNPCBuffer(call.ram).used = 0;
                r[1].ud[0] = 0x1d20000;
                edVillagerBuffer(call.ram).used = 0;
                if (call.callGuest(8, 0x177e20, 0x179ab0)) // InitWorkBuffer
                    return;
            L179ab0:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d329d0;
                f[12] = world().editNowTime;
                r[5].ud[0] = sx(world().editMapList);
                if (call.callGuest(8, 0x1857e0, 0x179ac8)) // EdSelectVillager
                    return;
            L179ac8:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d329d0;
                r[1].ud[0] = 0x1d20000;
                r[5].ud[0] = sx(world().edExchangeInfo.word0C);
                r[6] = {};
                if (call.callGuest(8, 0x185f40, 0x179ae4)) // EdInitVilager
                    return;
            L179ae4:
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d25b90;
                r[2].ud[0] = 0x1d30000;
                r[5].ud[0] = 0x1d329d0;
                r[6].ud[0] = sx(world().editGround);
                r[7] = {};
                if (call.callGuest(8, 0x186510, 0x179b04)) // EdInitVilagerPosition
                    return;
            L179b04:
                if (call.callGuest(8, 0x12cd90, 0x179b0c)) // MGBeginFrame
                    return;
            L179b0c:
                word(call, call.sp() + 0x3b0) = 0;
                word(call, call.sp() + 0x3b4) = 0;
                r[2].ud[0] = 0x2800;
                word(call, call.sp() + 0x3b8) = r[2].uw[0];
                r[2].ud[0] = 0xe00;
                word(call, call.sp() + 0x3bc) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x3b0);
                r[5] = {};
                r[6] = {};
                r[7] = {};
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x12fa70, 0x179b40)) // MGFillBox
                    return;
            L179b40:
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = 0x1d1b500;
                r[6].ud[0] = sx(w.edDoorObjects);
                f[12] = world().editNowTime;
                if (call.callGuest(8, 0x184cb0, 0x179b5c)) // EdSearchEvent
                    return;
            L179b5c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35950;
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x121830, 0x179b78)) // sceVu0CopyVector
                        return;
                L179b78:
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35960;
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x121830, 0x179b8c)) // sceVu0CopyVector
                        return;
                L179b8c:
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35970;
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x121830, 0x179ba0)) // sceVu0CopyVector
                        return;
                }
            L179ba0:
                r[4].ud[0] = sx(world().edChara);
                r[2].ud[0] = 0x1d30000;
                r[5].ud[0] = 0x1d35950;
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x179bbc))
                    return;
            L179bbc:
                r[1].ud[0] = 0x1d30000;
                f[13] = fixCharaRot(call.ram).y;
                f[0] = gpWord(call, -0x7ed8);
                f[13] = bozo::fadd(call.ctx, f[13], f[0]);
                {
                    const bool c = bozo::ps2f::le(f[13], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L179be4;
                }
                f[0] = gpWord(call, -0x7d50);
                f[13] = bozo::fsub(call.ctx, f[13], f[0]);
            L179be4:
                r[4].ud[0] = sx(world().edChara);
                r[1].ud[0] = 0x1d30000;
                f[12] = fixCharaRot(call.ram).x;
                r[1].ud[0] = 0x1d30000;
                f[14] = fixCharaRot(call.ram).z;
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x179c08))
                    return;
            L179c08:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b10, 0x179c18)) // CCamera::FollowOff
                    return;
            L179c18:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[2].ud[0] = 0x1d30000;
                r[5].ud[0] = 0x1d35970;
                if (call.callGuest(8, 0x124290, 0x179c30)) // CCamera::SetPos
                    return;
            L179c30:
                r[2].ud[0] = 0x41600000;
                f[1] = r[2].uw[0];
                r[1].ud[0] = 0x1d30000;
                f[0] = fixCharaPos(call.ram).y;
                f[13] = bozo::fadd(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[1].ud[0] = 0x1d30000;
                f[12] = fixCharaPos(call.ram).x;
                r[1].ud[0] = 0x1d30000;
                f[14] = fixCharaPos(call.ram).z;
                if (call.callGuest(8, 0x124350, 0x179c64)) // CCamera::SetRef
                    return;
            L179c64:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1247d0, 0x179c78)) // CCameraFollow::Step
                    return;
            L179c78:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1243a0, 0x179c8c)) // CCamera::GetDir
                    return;
            L179c8c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x1246d0, 0x179c9c)) // CCamera::GetAngleH
                    return;
            L179c9c:
                f[20] = f[0];
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b00, 0x179cb0)) // CCamera::FollowOn
                    return;
            L179cb0:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                f[12] = f[20];
                if (call.callGuest(8, 0x124b30, 0x179cc4)) // CCamera::SetAngleSoon
                    return;
            L179cc4:
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(0xffffffff);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
                if (call.callGuest(8, r[25].uw[0], 0x179cdc))
                    return;
            L179cdc:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179ce8)) // sceGsSyncV
                    return;
            L179ce8:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179cf4)) // sceGsSyncV
                    return;
            L179cf4:
                if (call.callGuest(8, 0x171800, 0x179cfc)) // EdInitSoundSrc
                    return;
            L179cfc:
                f[12] = world().editNowTime;
                if (call.callGuest(8, 0x177720, 0x179d08)) // PlayAmbient
                    return;
            L179d08:
                r[2].ud[0] = 0x3f800000;
                f[12] = r[2].uw[0];
                if (call.callGuest(8, 0x171610, 0x179d18)) // EdSetAmbientVol
                    return;
            L179d18:
                r[4].ud[0] = sx(world().edBeforeInBgm);
                if (sd(r[4].ud[0]) >= 0)
                {
                    if (call.callGuest(8, 0x159960, 0x179d2c)) // SndBgmLoad
                        return;
                }
            L179d2c:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179d38)) // sceGsSyncV
                    return;
            L179d38:
                r[4] = {};
                if (call.callGuest(8, 0x112f00, 0x179d44)) // sceGsSyncV
                    return;
            L179d44:
                f[12] = 0;
                f[13] = f[12];
                f[14] = f[12];
                r[4].ud[0] = 0x40;
                if (call.callGuest(8, 0x189710, 0x179d60)) // EdFadeIn
                    return;
            L179d60:
                r[2].ud[0] = 1;
                world().gameMode = r[2].uw[0];
                r[2].ud[0] = sx(gpWord(call, -0x6fc8));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d34540;
                    if (call.callGuest(8, 0x1596f0, 0x179d84)) // SndSetCamera
                        return;
                L179d84:
                    r[4].ud[0] = sx(gpWord(call, -0x6fc8));
                    r[2].ud[0] = 0x1d30000;
                    r[5].ud[0] = 0x1d35950;
                    if (call.callGuest(8, 0x172160, 0x179d98)) // EdDoorCloseSe
                        return;
                }
            L179d98:
                r[2].ud[0] = sx(world().mapNo);
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = 0x3c;
                    if (call.callGuest(8, 0x173830, 0x179db4)) // EdWalkToEditMes
                        return;
                }
            L179db4:
                r[1].ud[0] = 0x1d40000;
                r[4].ud[0] = sx(edEventInfo(call.ram).outsideNo);
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[5] = {};
                    if (call.callGuest(8, 0x1779f0, 0x179dd0)) // RunEvent
                        return;
                }
            }
        L179dd0:
            r[2] = {};
        }
        else
        {
            world().edInterior = 0;
            r[2].ud[0] = sx(w.edMapNoFlag);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edMapListTopSet));
                if (r[2].ud[0] == 0)
                {
                    w.edMapListTop = 0;
                    r[2].ud[0] = 1;
                    w.edMapListTopSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edMapListCursorSet));
                if (r[2].ud[0] == 0)
                {
                    w.edMapListCursor = 0;
                    r[2].ud[0] = 1;
                    w.edMapListCursorSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edListUnusedSet));
                if (r[2].ud[0] == 0)
                {
                    w.edListUnused = 0;
                    r[2].ud[0] = 1;
                    w.edListUnusedSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[4] = {};
                goto L179e64;
            L179e40:
                r[5].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(gpWord(call, -0x6f20));
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[3].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = 0x1d3b850;
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L179e64:
                r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x179e40))
                        return;
                    goto L179e40;
                }
                r[16] = {};
                goto L179e80;
            L179e7c:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L179e80:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = 0x1d3b850;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x179e7c))
                        return;
                    goto L179e7c;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x5000;
                r[6].ud[0] = 0x14;
                r[7].ud[0] = 5;
                if (call.callGuest(8, 0x12b560, 0x179ebc)) // CGamePad::SetAutoRepeat
                    return;
            L179ebc:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x4000;
                if (call.callGuest(8, 0x12b870, 0x179ed0)) // CGamePad::Down
                    return;
            L179ed0:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.edMapListCursor);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    w.edMapListCursor = r[2].uw[0];
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x1000;
                if (call.callGuest(8, 0x12b870, 0x179ef8)) // CGamePad::Down
                    return;
            L179ef8:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.edMapListCursor);
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    w.edMapListCursor = r[2].uw[0];
                }
                r[2].ud[0] = sx(w.edMapListCursor);
                if (sd(r[2].ud[0]) < 0)
                {
                    w.edMapListCursor = 0;
                }
                r[2].ud[0] = sx(w.edMapListCursor);
                r[2].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                    w.edMapListCursor = r[2].uw[0];
                }
                w.edMapListTop = 0;
                r[3].ud[0] = sx(w.edMapListCursor);
                r[2].ud[0] = sd(r[3].ud[0]) < 14 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] - 0xd);
                    w.edMapListTop = r[2].uw[0];
                }
                r[3].ud[0] = sx(call.sp() + 0x3e8);
                r[2].ud[0] = dword(call, call.gpRelative(-0x7888));
                dword(call, r[3].uw[0]) = r[2].ud[0];
                r[1].ud[0] = 0x1d30000;
                debugFont(call.ram).textLen = 0;
                r[16].ud[0] = sx(w.edMapListTop);
                goto L179fdc;
            L179f70:
                r[1].ud[0] = 0x1d30000;
                r[3].ud[0] = sx(debugFont(call.ram).textLen);
                r[2].ud[0] = 0x1d30000;
                r[2].ud[0] = 0x1d32f70;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(w.edMapListCursor);
                r[2].ud[0] = r[16].ud[0] ^ r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[6].ud[0] = sx(r[2].uw[0] + call.sp());
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = 0x1d3b850;
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29aad8;
                r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x3e8));
                r[7].ud[0] = sx(word(call, r[3].uw[0]));
                if (call.callGuest(8, 0x105058, 0x179fc4)) // sprintf
                    return;
            L179fc4:
                r[1].ud[0] = 0x1d30000;
                r[3].ud[0] = sx(debugFont(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1d30000;
                debugFont(call.ram).textLen = r[2].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L179fdc:
                r[2].ud[0] = sx(w.edMapListTop);
                r[2].ud[0] = sx(r[2].uw[0] + 0xe);
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x179f70))
                        return;
                    goto L179f70;
                }
                if (call.callGuest(8, 0x12e280, 0x179ff8)) // GetVif1Packet
                    return;
            L179ff8:
                r[3].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[2];
                r[6].ud[0] = 0x1f;
                if (call.callGuest(8, 0x133070, 0x17a010)) // CTextureManager::ReloadTexture
                    return;
            L17a010:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d32f70;
                if (call.callGuest(8, 0x13df40, 0x17a020)) // CDebugFont::Draw
                    return;
            L17a020:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b870, 0x17a034)) // CGamePad::Down
                    return;
            L17a034:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x40400000;
                    f[1] = r[2].uw[0];
                    f[0] = world().editNowTime;
                    f[20] = bozo::fdiv(call.ctx, f[0], f[1]);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x17a058)) // fptosi
                        return;
                L17a058:
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x17a064)) // fptosi
                        return;
                L17a064:
                    r[3].ud[0] = sx(w.edMapListCursor);
                    r[4].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = 0x1d40000;
                    r[3].ud[0] = 0x1d3b850;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[4] = r[2];
                    r[5].ud[0] = sx(word(call, r[3].uw[0]));
                    if (call.callGuest(8, 0x184eb0, 0x17a088)) // EdMapJump
                        return;
                L17a088:
                    r[2].ud[0] = 0xc;
                    world().gameMode = r[2].uw[0];
                L17a090:
                    if (call.callGuest(8, 0x13ee30, 0x17a098)) // ReadBGSync
                        return;
                L17a098:
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x17a090))
                            return;
                        goto L17a090;
                    }
                    r[2].ud[0] = sx(w.edMapListCursor);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x1d40000;
                    r[2].ud[0] = 0x1d3b850;
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35980;
                    r[5].ud[0] = sx(word(call, r[3].uw[0]));
                    if (call.callGuest(8, 0x105568, 0x17a0c8)) // strcpy
                        return;
                L17a0c8:
                    f[12] = world().editNowTime;
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35980;
                    if (call.callGuest(8, 0x19be30, 0x17a0dc)) // EditInInit
                        return;
                }
            L17a0dc:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x100;
                if (call.callGuest(8, 0x12b810, 0x17a0f0)) // CGamePad::On
                    return;
            L17a0f0:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x800;
                    if (call.callGuest(8, 0x12b810, 0x17a10c)) // CGamePad::On
                        return;
                L17a10c:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 1;
                        goto L17b7a8;
                    }
                }
                r[2] = {};
                goto L17b7a8;
            }
            r[1].ud[0] = r[4].ud[0] < 0x11 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29ab40;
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
                    case 0x17aac8: goto L17aac8;
                    case 0x17a1c8: goto L17a1c8;
                    case 0x17a304: goto L17a304;
                    case 0x17a808: goto L17a808;
                    case 0x17a348: goto L17a348;
                    case 0x17aaa0: goto L17aaa0;
                    case 0x17a6b8: goto L17a6b8;
                    case 0x17a754: goto L17a754;
                    case 0x17a408: goto L17a408;
                    case 0x17a2ac: goto L17a2ac;
                    case 0x17a154: goto L17a154;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L17a154:
                world().drawClock = 0;
                if (call.callGuest(8, 0x17dd10, 0x17a160)) // MainMode
                    return;
            L17a160:
                if (call.callGuest(8, 0x17dea0, 0x17a168)) // MainEditMode
                    return;
            L17a168:
                if (call.callGuest(8, 0x16a120, 0x17a170)) // EdCheckViewMode
                    return;
            L17a170:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1d30000;
                    r[2].ud[0] = 0x1d34540;
                    world().talkCamera = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = 0x1d30000;
                    r[2].ud[0] = 0x1d35440;
                    world().talkCamera = r[2].uw[0];
                }
                if (call.callGuest(8, 0x16a120, 0x17a1a0)) // EdCheckViewMode
                    return;
            L17a1a0:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().talkCamera);
                    r[5].ud[0] = 1;
                    r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x17a1c0))
                        return;
                L17a1c0:
                    goto L17aac8;
                L17a1c8:
                    r[2].ud[0] = sx(w.edFrames);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        if (call.callGuest(8, 0x17dd10, 0x17a1dc)) // MainMode
                            return;
                    }
                L17a1dc:
                    if (call.callGuest(8, 0x17dea0, 0x17a1e4)) // MainEditMode
                        return;
                L17a1e4:
                    if (call.callGuest(8, 0x16a120, 0x17a1ec)) // EdCheckViewMode
                        return;
                L17a1ec:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1d30000;
                        r[2].ud[0] = 0x1d34540;
                        world().talkCamera = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = 0x1d30000;
                        r[2].ud[0] = 0x1d35440;
                        world().talkCamera = r[2].uw[0];
                    }
                    if (call.callGuest(8, 0x16a120, 0x17a21c)) // EdCheckViewMode
                        return;
                L17a21c:
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().talkCamera);
                        r[5].ud[0] = 1;
                        r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                        if (call.callGuest(8, r[25].uw[0], 0x17a23c))
                            return;
                    }
                L17a23c:
                    r[2].ud[0] = sx(w.edFadeEventPending);
                    if (r[2].ud[0] != 0)
                    {
                        world().gotoReturnMenu = 0;
                        if (call.callGuest(8, 0x189810, 0x17a254)) // EdFadeOutCheck
                            return;
                    L17a254:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(w.edFadeEventPending);
                            if (sd(r[4].ud[0]) < 0)
                            {
                                if (call.callGuest(8, 0x178110, 0x17a270)) // EdExitLoop
                                    return;
                            L17a270:
                            }
                            else
                            {
                                r[5] = {};
                                if (call.callGuest(8, 0x1779f0, 0x17a284)) // RunEvent
                                    return;
                            L17a284:
                                f[12] = 0;
                                f[13] = f[12];
                                f[14] = f[12];
                                r[4].ud[0] = 0x3c;
                                if (call.callGuest(8, 0x189710, 0x17a2a0)) // EdFadeIn
                                    return;
                            }
                        L17a2a0:
                            w.edFadeEventPending = 0;
                            goto L17aac8;
                        L17a2ac:
                            r[2].ud[0] = 0x1d30000;
                            r[2].ud[0] = 0x1d35140;
                            world().talkCamera = r[2].uw[0];
                            if (call.callGuest(8, 0x17dea0, 0x17a2c0)) // MainEditMode
                                return;
                        L17a2c0:
                            if (call.callGuest(8, 0x17e970, 0x17a2c8)) // EventMode
                                return;
                        L17a2c8:
                            if (call.callGuest(8, 0x17f9a0, 0x17a2d0)) // VillagerCollision
                                return;
                        L17a2d0:
                            if (call.callGuest(8, 0x1987d0, 0x17a2d8)) // EdEventNPCStep
                                return;
                        L17a2d8:
                            r[4].ud[0] = sx(world().talkCamera);
                            r[5].ud[0] = 1;
                            r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                            if (call.callGuest(8, r[25].uw[0], 0x17a2f0))
                                return;
                        L17a2f0:
                            world().drawNpcCursor = 0;
                            world().drawClock = 0;
                            world().gotoReturnMenu = 0;
                            goto L17aac8;
                        L17a304:
                            r[2].ud[0] = 0x1d30000;
                            r[2].ud[0] = 0x1d34e40;
                            world().talkCamera = r[2].uw[0];
                            if (call.callGuest(8, 0x17e770, 0x17a318)) // TalkMode
                                return;
                        L17a318:
                            if (call.callGuest(8, 0x17dea0, 0x17a320)) // MainEditMode
                                return;
                        L17a320:
                            r[4].ud[0] = sx(world().talkCamera);
                            r[5].ud[0] = 1;
                            r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                            if (call.callGuest(8, r[25].uw[0], 0x17a338))
                                return;
                        L17a338:
                            world().drawNpcCursor = 0;
                            world().drawClock = 0;
                            goto L17aac8;
                        L17a348:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0xf000;
                            r[6].ud[0] = 0x14;
                            r[7].ud[0] = 5;
                            if (call.callGuest(8, 0x12b560, 0x17a364)) // CGamePad::SetAutoRepeat
                                return;
                        L17a364:
                            r[2].ud[0] = 0x1d30000;
                            r[2].ud[0] = 0x1d34840;
                            world().talkCamera = r[2].uw[0];
                            if (call.callGuest(8, 0x17dea0, 0x17a378)) // MainEditMode
                                return;
                        L17a378:
                            if (call.callGuest(8, 0x17de60, 0x17a380)) // EditMode
                                return;
                        L17a380:
                            r[4].ud[0] = sx(world().talkCamera);
                            r[5].ud[0] = 1;
                            r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                            if (call.callGuest(8, r[25].uw[0], 0x17a398))
                                return;
                        L17a398:
                            r[2].ud[0] = 0xffffffffbf800000ull;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = sx(world().editGround);
                            r[5].ud[0] = sx(world().talkCamera);
                            if (call.callGuest(8, 0x1a1e30, 0x17a3b0)) // CEditGround::EditAreaClip
                                return;
                        L17a3b0:
                            r[2].ud[0] = sx(w.edFadeEventPending);
                            if (r[2].ud[0] != 0)
                            {
                                world().gotoReturnMenu = 0;
                                if (call.callGuest(8, 0x189810, 0x17a3c8)) // EdFadeOutCheck
                                    return;
                            L17a3c8:
                                if (r[2].ud[0] != 0)
                                {
                                    r[4].ud[0] = sx(w.edFadeEventPending);
                                    r[5] = {};
                                    if (call.callGuest(8, 0x1779f0, 0x17a3e0)) // RunEvent
                                        return;
                                L17a3e0:
                                    f[12] = 0;
                                    f[13] = f[12];
                                    f[14] = f[12];
                                    r[4].ud[0] = 0x3c;
                                    if (call.callGuest(8, 0x189710, 0x17a3fc)) // EdFadeIn
                                        return;
                                L17a3fc:
                                    w.edFadeEventPending = 0;
                                    goto L17aac8;
                                L17a408:
                                    r[3].ud[0] = sx(w.edFadeFrames);
                                    r[2].ud[0] = 0x9c;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        f[12] = world().editNowTime;
                                        if (call.callGuest(8, 0x187e60, 0x17a424)) // EdGetTime
                                            return;
                                    L17a424:
                                        r[4] = r[2];
                                        r[2].ud[0] = 0x1d30000;
                                        r[5].ud[0] = 0x1d35980;
                                        if (call.callGuest(8, 0x184eb0, 0x17a438)) // EdMapJump
                                            return;
                                    }
                                L17a438:
                                    r[2].ud[0] = sx(w.edFadeFrames);
                                    r[1].ud[0] = sd(r[2].ud[0]) < 156 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        if (call.callGuest(8, 0x13ece0, 0x17a450)) // ReadBG
                                            return;
                                    }
                                L17a450:
                                    r[2].ud[0] = sx(world().doorOpen);
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0x1d30000;
                                        r[2].ud[0] = 0x1d34540;
                                        world().talkCamera = r[2].uw[0];
                                    }
                                    if (call.callGuest(8, 0x17e650, 0x17a470)) // OpenDoorMode
                                        return;
                                L17a470:
                                    if (call.callGuest(8, 0x17dea0, 0x17a478)) // MainEditMode
                                        return;
                                L17a478:
                                    r[2].ud[0] = sx(w.edFadeFrames);
                                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                    w.edFadeFrames = r[2].uw[0];
                                    r[4].ud[0] = sx(world().talkCamera);
                                    r[5].ud[0] = 1;
                                    r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                                    if (call.callGuest(8, r[25].uw[0], 0x17a49c))
                                        return;
                                L17a49c:
                                    r[3].ud[0] = sx(w.edFadeFrames);
                                    r[2].ud[0] = 0x64;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[2].ud[0] = sx(gpWord(call, -0x6fc8));
                                        if (sd(r[2].ud[0]) >= 0)
                                        {
                                            r[4].ud[0] = sx(world().edChara);
                                            r[5].ud[0] = sx(call.sp() + 0xc0);
                                            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                                            if (call.callGuest(8, r[25].uw[0], 0x17a4d0))
                                                return;
                                        L17a4d0:
                                            r[4].ud[0] = sx(gpWord(call, -0x6fc8));
                                            r[5].ud[0] = sx(call.sp() + 0xc0);
                                            if (call.callGuest(8, 0x172100, 0x17a4e0)) // EdDoorOpenSe
                                                return;
                                        }
                                    }
                                L17a4e0:
                                    r[2].ud[0] = sx(w.edFadeFrames);
                                    r[1].ud[0] = sd(r[2].ud[0]) < 150 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        if (call.callGuest(8, 0x189810, 0x17a4f8)) // EdFadeOutCheck
                                            return;
                                    L17a4f8:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[2].ud[0] = sx(0xffffffff);
                                            w.edFadeFrames = r[2].uw[0];
                                        }
                                    }
                                    r[2].ud[0] = sx(w.edFadeFrames);
                                    if (sd(r[2].ud[0]) < 0)
                                    {
                                        w.edFadeFrames = 0;
                                        r[2].ud[0] = 0xc;
                                        world().gameMode = r[2].uw[0];
                                        if (call.callGuest(8, 0x171ad0, 0x17a528)) // EdStopSoundSrc
                                            return;
                                    L17a528:
                                        f[12] = gpWord(call, -0x7d70);
                                        if (call.callGuest(8, 0x171610, 0x17a534)) // EdSetAmbientVol
                                            return;
                                    L17a534:
                                        if (call.callGuest(8, 0x159350, 0x17a53c)) // SndStep
                                            return;
                                    L17a53c:
                                        if (call.callGuest(8, 0x159d10, 0x17a544)) // SndGetBgmNo
                                            return;
                                    L17a544:
                                        world().edBeforeInBgm = r[2].uw[0];
                                        r[3].ud[0] = sx(w.mainModeRunning);
                                        r[2].ud[0] = 5;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            world().edBeforeInBgm = 0;
                                        }
                                        r[2].ud[0] = sx(w.edBgmFade);
                                        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                                        w.edBgmFade = r[2].uw[0];
                                        r[2].ud[0] = sx(w.edBgmFade);
                                        if (sd(r[2].ud[0]) <= 0)
                                        {
                                            r[2].ud[0] = 1;
                                            w.edBgmFade = r[2].uw[0];
                                        }
                                        r[1].ud[0] = 0x1d40000;
                                        r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmStop);
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.callGuest(8, 0x159c50, 0x17a594)) // SndBgmFadeOutStop
                                                return;
                                        }
                                    L17a594:
                                        if (call.callGuest(8, 0x159350, 0x17a59c)) // SndStep
                                            return;
                                    L17a59c:
                                        word(call, call.sp() + 0x3c0) = 0;
                                        word(call, call.sp() + 0x3c4) = 0;
                                        r[2].ud[0] = 0x2800;
                                        word(call, call.sp() + 0x3c8) = r[2].uw[0];
                                        r[2].ud[0] = 0xe00;
                                        word(call, call.sp() + 0x3cc) = r[2].uw[0];
                                        r[4].ud[0] = sx(call.sp() + 0x3c0);
                                        r[5] = {};
                                        r[6] = {};
                                        r[7] = {};
                                        r[8].ud[0] = 0x80;
                                        if (call.callGuest(8, 0x12fa70, 0x17a5d0)) // MGFillBox
                                            return;
                                    L17a5d0:
                                        if (call.callGuest(8, 0x12d100, 0x17a5d8)) // MGEndFrame
                                            return;
                                    L17a5d8:
                                        r[16] = {};
                                        goto L17a5fc;
                                    L17a5e4:
                                        r[5].ud[0] = sx(r[16].uw[0] + 0x36);
                                        r[2].ud[0] = 0x1c70000;
                                        r[4].ud[0] = 0x1c75870;
                                        if (call.callGuest(8, 0x133700, 0x17a5f8)) // CTextureManager::DeleteTextureBlock
                                            return;
                                    L17a5f8:
                                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                    L17a5fc:
                                        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.checkpoint(32, 0x17a5e4))
                                                return;
                                            goto L17a5e4;
                                        }
                                        r[2].ud[0] = 0x1c70000;
                                        r[4].ud[0] = 0x1c75870;
                                        if (call.callGuest(8, 0x1337f0, 0x17a618)) // CTextureManager::CleanUpBuffer
                                            return;
                                    L17a618:
                                        if (call.callGuest(8, 0x13ee30, 0x17a620)) // ReadBGSync
                                            return;
                                    L17a620:
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.checkpoint(32, 0x17a618))
                                                return;
                                            goto L17a618;
                                        }
                                        r[4] = {};
                                        if (call.callGuest(8, 0x112f00, 0x17a634)) // sceGsSyncV
                                            return;
                                    L17a634:
                                        r[2].ud[0] = 0x1d30000;
                                        r[4].ud[0] = 0x1d329d0;
                                        f[12] = world().editNowTime;
                                        r[5].ud[0] = sx(world().editMapList);
                                        if (call.callGuest(8, 0x1857e0, 0x17a64c)) // EdSelectVillager
                                            return;
                                    L17a64c:
                                        f[12] = world().editNowTime;
                                        r[2].ud[0] = 0x1d30000;
                                        r[4].ud[0] = 0x1d35980;
                                        if (call.callGuest(8, 0x19be30, 0x17a660)) // EditInInit
                                            return;
                                    L17a660:
                                        if (call.callGuest(8, 0x12cd90, 0x17a668)) // MGBeginFrame
                                            return;
                                    L17a668:
                                        word(call, call.sp() + 0x3d0) = 0;
                                        word(call, call.sp() + 0x3d4) = 0;
                                        r[2].ud[0] = 0x2800;
                                        word(call, call.sp() + 0x3d8) = r[2].uw[0];
                                        r[2].ud[0] = 0xe00;
                                        word(call, call.sp() + 0x3dc) = r[2].uw[0];
                                        r[4].ud[0] = sx(call.sp() + 0x3d0);
                                        r[5] = {};
                                        r[6] = {};
                                        r[7] = {};
                                        r[8].ud[0] = 0x80;
                                        if (call.callGuest(8, 0x12fa70, 0x17a69c)) // MGFillBox
                                            return;
                                    L17a69c:
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1dabc10;
                                        if (call.callGuest(8, 0x235720, 0x17a6ac)) // CMenuItemStep::CheckItemVolume
                                            return;
                                    L17a6ac:
                                        r[2] = {};
                                        goto L17b7a8;
                                    L17a6b8:
                                        if (call.callGuest(8, 0x210ea0, 0x17a6c0)) // EditMenuLoop
                                            return;
                                    L17a6c0:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[2].ud[0] = 4;
                                            world().gameMode = r[2].uw[0];
                                            r[4].ud[0] = sx(0xffffffff);
                                            w.edCursorPart = r[4].uw[0];
                                            r[1].ud[0] = 0x1d20000;
                                            r[3].ud[0] = sx(world().editMenuStatus.mode);
                                            r[2].ud[0] = 5;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 3;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    if (r[3].ud[0] != 0)
                                                    {
                                                        goto L17a740;
                                                    }
                                                    r[1].ud[0] = 0x1d20000;
                                                    r[2].ud[0] = sx(world().editMenuStatus.part);
                                                    w.edCursorPart = r[2].uw[0];
                                                    goto L17a740;
                                                }
                                                w.edCursorPart = r[4].uw[0];
                                            }
                                            else
                                            {
                                                r[1].ud[0] = 0x1d20000;
                                                r[2].ud[0] = sx(world().editMenuStatus.atla);
                                                r[4].ud[0] = sx(r[2].uw[0] + 0xc8);
                                                r[5] = {};
                                                if (call.callGuest(8, 0x177b70, 0x17a740)) // FadeOutToEvent
                                                    return;
                                            }
                                        L17a740:
                                            if (call.callGuest(8, 0x172f30, 0x17a748)) // EdExitMenu
                                                return;
                                        L17a748:
                                            r[2] = {};
                                            goto L17b7a8;
                                        L17a754:
                                            if (call.callGuest(8, 0x12e280, 0x17a75c)) // GetVif1Packet
                                                return;
                                        L17a75c:
                                            r[3].ud[0] = 0x1c70000;
                                            r[4].ud[0] = 0x1c75870;
                                            r[5] = r[2];
                                            r[6].ud[0] = 0x10;
                                            if (call.callGuest(8, 0x133070, 0x17a774)) // CTextureManager::ReloadTexture
                                                return;
                                        L17a774:
                                            r[2].ud[0] = sx(0xffffffff);
                                            w.mapEscape = r[2].uw[0];
                                            if (call.callGuest(8, 0x17ddb0, 0x17a784)) // EditPartsObjectOnOff
                                                return;
                                        L17a784:
                                            if (call.callGuest(8, 0x172f80, 0x17a78c)) // EdMenuMode
                                                return;
                                        L17a78c:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[2].ud[0] = 1;
                                                world().gameMode = r[2].uw[0];
                                                if (call.callGuest(8, 0x172f30, 0x17a7a4)) // EdExitMenu
                                                    return;
                                            L17a7a4:
                                                r[4].ud[0] = sx(w.mapEscape);
                                                if (sd(r[4].ud[0]) >= 0)
                                                {
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    if (call.callGuest(8, 0x141d30, 0x17a7bc)) // MapJump
                                                        return;
                                                L17a7bc:
                                                    r[2].ud[0] = sx(w.mapEscape);
                                                    r[1].ud[0] = 0x1d40000;
                                                    edEventInfo(call.ram).iArg = r[2].uw[0];
                                                    r[4].ud[0] = 2;
                                                    r[5].ud[0] = sx(world().talkCamera);
                                                    if (call.callGuest(8, 0x177ac0, 0x17a7d8)) // RunSystemEvent
                                                        return;
                                                L17a7d8:
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    w.mapEscape = r[2].uw[0];
                                                }
                                                r[2].ud[0] = 0x1d20000;
                                                r[4].ud[0] = 0x1d25b90;
                                                r[2].ud[0] = 0x1d30000;
                                                r[5].ud[0] = 0x1d329d0;
                                                r[6].ud[0] = sx(world().editGround);
                                                if (call.callGuest(8, 0x186360, 0x17a7fc)) // EdInitVillagerOnOff
                                                    return;
                                            L17a7fc:
                                                r[2] = {};
                                                goto L17b7a8;
                                            L17a808:
                                                r[2].ud[0] = sx(w.edLoadFrames);
                                                r[1].ud[0] = sd(r[2].ud[0]) < 140 ? 1 : 0;
                                                if (r[1].ud[0] != 0)
                                                {
                                                    if (call.callGuest(8, 0x13ece0, 0x17a820)) // ReadBG
                                                        return;
                                                }
                                            L17a820:
                                                r[16] = {};
                                                goto L17a888;
                                            L17a82c:
                                                r[2].ud[0] = sx(r[16].uw[0] << 5);
                                                r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                r[17].ud[0] = sx(r[2].uw[0] << 5);
                                                r[2].ud[0] = 0x1d20000;
                                                r[2].ud[0] = 0x1d25b90;
                                                r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                                r[4] = r[18];
                                                if (call.callGuest(8, 0x156670, 0x17a858)) // CNPCharacter::CheckDraw
                                                    return;
                                            L17a858:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[4] = r[18];
                                                    if (call.callGuest(8, 0x155fb0, 0x17a86c)) // CNPCharacter::Step
                                                        return;
                                                L17a86c:
                                                }
                                                else
                                                {
                                                    r[2].ud[0] = 0x1d20000;
                                                    r[2].ud[0] = 0x1d26ffc;
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                                    word(call, r[2].uw[0]) = 0;
                                                }
                                                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                            L17a888:
                                                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                                if (r[2].ud[0] != 0)
                                                {
                                                    if (call.checkpoint(32, 0x17a82c))
                                                        return;
                                                    goto L17a82c;
                                                }
                                                r[3].ud[0] = sx(w.edLoadFrames);
                                                r[2].ud[0] = 0x8c;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[1].ud[0] = 0x1d20000;
                                                    edVillagerBuffer(call.ram).used = 0;
                                                    if (call.callGuest(8, 0x13ecc0, 0x17a8b4)) // StartReadBG
                                                        return;
                                                L17a8b4:
                                                    r[2].ud[0] = 0x1d30000;
                                                    r[4].ud[0] = 0x1d329d0;
                                                    f[12] = world().editNowTime;
                                                    r[5].ud[0] = sx(world().editMapList);
                                                    if (call.callGuest(8, 0x1857e0, 0x17a8cc)) // EdSelectVillager
                                                        return;
                                                L17a8cc:
                                                    r[2].ud[0] = 0x1d30000;
                                                    r[4].ud[0] = 0x1d329d0;
                                                    r[5].ud[0] = sx(world().editGround);
                                                    r[6].ud[0] = sx(w.edVillagerPick);
                                                    if (call.callGuest(8, 0x185f40, 0x17a8e4)) // EdInitVilager
                                                        return;
                                                }
                                            L17a8e4:
                                                r[2].ud[0] = 0x1d30000;
                                                r[2].ud[0] = 0x1d34540;
                                                world().talkCamera = r[2].uw[0];
                                                f[20] = 0;
                                                r[4].ud[0] = sx(world().edChara);
                                                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x68));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a908))
                                                    return;
                                            L17a908:
                                                word(call, r[2].uw[0] + 0x4) = f[20];
                                                r[3].ud[0] = sx(world().edChara);
                                                DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]) = 0;
                                                DC_FIELD(CMainChara, motionFlags, call.ram, r[3].uw[0]) = 0;
                                                r[2].ud[0] = 0xffffffffbf800000ull;
                                                DC_FIELD(CMainChara, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                                                r[4].ud[0] = sx(world().edChara);
                                                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a934))
                                                    return;
                                            L17a934:
                                                r[4].ud[0] = sx(world().edChara);
                                                r[5] = {};
                                                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a94c))
                                                    return;
                                            L17a94c:
                                                r[4].ud[0] = sx(world().edChara);
                                                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a960))
                                                    return;
                                            L17a960:
                                                if (call.callGuest(8, 0x17dea0, 0x17a968)) // MainEditMode
                                                    return;
                                            L17a968:
                                                r[2].ud[0] = sx(w.edLoadFrames);
                                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                w.edLoadFrames = r[2].uw[0];
                                                r[4].ud[0] = sx(world().talkCamera);
                                                r[5].ud[0] = 1;
                                                r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a98c))
                                                    return;
                                            L17a98c:
                                                r[2].ud[0] = sx(w.edLoadFrames);
                                                if (sd(r[2].ud[0]) < 0)
                                                {
                                                L17a998:
                                                    if (call.callGuest(8, 0x13ee30, 0x17a9a0)) // ReadBGSync
                                                        return;
                                                L17a9a0:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        if (call.checkpoint(32, 0x17a998))
                                                            return;
                                                        goto L17a998;
                                                    }
                                                    r[16].ud[0] = 0x36;
                                                    goto L17a9cc;
                                                L17a9b4:
                                                    r[2].ud[0] = 0x1c70000;
                                                    r[4].ud[0] = 0x1c75870;
                                                    r[5] = r[16];
                                                    if (call.callGuest(8, 0x133700, 0x17a9c8)) // CTextureManager::DeleteTextureBlock
                                                        return;
                                                L17a9c8:
                                                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                                L17a9cc:
                                                    r[2].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        if (call.checkpoint(32, 0x17a9b4))
                                                            return;
                                                        goto L17a9b4;
                                                    }
                                                    r[2].ud[0] = 0x1c70000;
                                                    r[4].ud[0] = 0x1c75870;
                                                    if (call.callGuest(8, 0x1337f0, 0x17a9e8)) // CTextureManager::CleanUpBuffer
                                                        return;
                                                L17a9e8:
                                                    r[16] = {};
                                                    goto L17aa44;
                                                L17a9f4:
                                                    r[4] = r[16];
                                                    if (call.callGuest(8, 0x13ec60, 0x17aa00)) // GetReadBGFile
                                                        return;
                                                L17aa00:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
                                                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                                                        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                                                        r[2].ud[0] = 0x1d20000;
                                                        r[2].ud[0] = 0x1d25b90;
                                                        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[5].ud[0] = sx(r[6].uw[0] + 0x1448);
                                                        r[2].ud[0] = 0x1d20000;
                                                        r[7].ud[0] = 0x1d1b360;
                                                        if (call.callGuest(8, 0x1860c0, 0x17aa40)) // EdLoadVillager
                                                            return;
                                                    }
                                                L17aa40:
                                                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                                L17aa44:
                                                    r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        if (call.checkpoint(32, 0x17a9f4))
                                                            return;
                                                        goto L17a9f4;
                                                    }
                                                    r[2].ud[0] = 0x1d20000;
                                                    r[4].ud[0] = 0x1d25b90;
                                                    r[2].ud[0] = 0x1d30000;
                                                    r[5].ud[0] = 0x1d329d0;
                                                    r[6].ud[0] = sx(world().editGround);
                                                    r[7] = {};
                                                    if (call.callGuest(8, 0x186510, 0x17aa70)) // EdInitVilagerPosition
                                                        return;
                                                L17aa70:
                                                    w.edLoadFrames = 0;
                                                    r[2].ud[0] = 1;
                                                    world().gameMode = r[2].uw[0];
                                                    f[12] = 0;
                                                    f[13] = f[12];
                                                    f[14] = f[12];
                                                    r[4].ud[0] = 0x40;
                                                    if (call.callGuest(8, 0x189710, 0x17aa98)) // EdFadeIn
                                                        return;
                                                L17aa98:
                                                    goto L17aac8;
                                                L17aaa0:
                                                    world().drawClock = 0;
                                                    r[4].ud[0] = 1;
                                                    if (call.callGuest(8, 0x12d6d0, 0x17aab0)) // MGFlipWaitVSync
                                                        return;
                                                L17aab0:
                                                    r[2].ud[0] = 0xffffffffbf800000ull;
                                                    f[12] = r[2].uw[0];
                                                    r[4].ud[0] = sx(world().editGround);
                                                    r[5].ud[0] = sx(world().talkCamera);
                                                    if (call.callGuest(8, 0x1a1e30, 0x17aac8)) // CEditGround::EditAreaClip
                                                        return;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        L17aac8:
            r[4].ud[0] = sx(world().talkCamera);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x1243e0, 0x17aad8)) // CCamera::GetCameraMatrix
                return;
        L17aad8:
            r[4].ud[0] = sx(world().talkCamera);
            r[5].ud[0] = sx(call.sp() + 0x110);
            if (call.callGuest(8, 0x124670, 0x17aae8)) // CCamera::GetPos
                return;
        L17aae8:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0x110);
            if (call.callGuest(8, 0x12dfa0, 0x17aaf8)) // MGSetViewMatrix
                return;
        L17aaf8:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 4;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(w.edViewTimer);
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = 0xffffffffbf800000ull;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = sx(world().editGround);
                            r[5].ud[0] = sx(world().talkCamera);
                            if (call.callGuest(8, 0x1a1e30, 0x17ab44)) // CEditGround::EditAreaClip
                                return;
                        L17ab44:
                            goto L17ab6c;
                        }
                        r[2].ud[0] = 0x4e20;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::ps2f::fromInt(f[0]);
                        r[4].ud[0] = sx(world().editGround);
                        r[5].ud[0] = sx(world().talkCamera);
                        if (call.callGuest(8, 0x1a1e30, 0x17ab6c)) // CEditGround::EditAreaClip
                            return;
                    }
                }
            }
        L17ab6c:
            r[4].ud[0] = sx(world().gameMode);
            r[1].ud[0] = r[4].ud[0] < 0x11 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29aaf0;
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
                    case 0x17abc0: goto L17abc0;
                    case 0x17abe8: goto L17abe8;
                    case 0x17ab98: goto L17ab98;
                    case 0x17abf8: goto L17abf8;
                    case 0x17ac14: goto L17ac14;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L17ab98:
                w.edDrawSwitches[2] = 0;
                r[2].ud[0] = 1;
                w.edDrawSwitches[3] = r[2].uw[0];
                w.edDrawSwitches[4] = 0;
                w.edDrawSwitches[0] = r[2].uw[0];
                w.edDrawSwitches[1] = r[2].uw[0];
                if (call.callGuest(8, 0x17b7d0, 0x17abb8)) // MainDraw
                    return;
            L17abb8:
                goto L17ac14;
            L17abc0:
                r[2].ud[0] = 1;
                w.edDrawSwitches[2] = r[2].uw[0];
                w.edDrawSwitches[3] = 0;
                w.edDrawSwitches[4] = r[2].uw[0];
                w.edDrawSwitches[0] = 0;
                r[2].ud[0] = sx(w.edViewTimer);
                r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    w.edDrawSwitches[1] = 0;
                }
            L17abe8:
                if (call.callGuest(8, 0x17b7d0, 0x17abf0)) // MainDraw
                    return;
            L17abf0:
                goto L17ac14;
            L17abf8:
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d21450;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x150550, 0x17ac0c)) // ClsMes::MakeMesWin
                    return;
            L17ac0c:
                if (call.callGuest(8, 0x189860, 0x17ac14)) // EdFadeInOut
                    return;
            }
        L17ac14:
            if (call.callGuest(8, 0x177f40, 0x17ac1c)) // CheckKeyLock
                return;
        L17ac1c:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x17ac44))
                    return;
            L17ac44:
            }
            else
            {
                r[2].ud[0] = sx(gpWord(call, -0x7890));
                r[4].ud[0] = sx(call.sp() + 0x120);
                r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x17ac60)) // sceVu0CopyVector
                    return;
            }
        L17ac60:
            r[2].ud[0] = sx(world().edDebugMove);
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = sx(world().mapNo);
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L17afd8;
            }
            r[4].ud[0] = 0x100;
            r[5].ud[0] = 2;
            if (call.callGuest(8, 0x169990, 0x17ac8c)) // EdPadDown
                return;
        L17ac8c:
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x16a120, 0x17ac9c)) // EdCheckViewMode
                    return;
            L17ac9c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(w.edStopDay);
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(world().gameMode);
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1e;
                            w.edViewTimer = r[2].uw[0];
                            r[2].ud[0] = 4;
                            world().gameMode = r[2].uw[0];
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d34540;
                            if (call.callGuest(8, 0x124b40, 0x17ace0)) // CCameraFollow::GetAngle
                                return;
                        L17ace0:
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d34840;
                            f[12] = f[0];
                            if (call.callGuest(8, 0x124b30, 0x17acf4)) // CCamera::SetAngleSoon
                                return;
                        L17acf4:
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d34540;
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            if (call.callGuest(8, 0x124670, 0x17ad08)) // CCamera::GetPos
                                return;
                        L17ad08:
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d34840;
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            if (call.callGuest(8, 0x124290, 0x17ad1c)) // CCamera::SetPos
                                return;
                        L17ad1c:
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d34540;
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            if (call.callGuest(8, 0x1246a0, 0x17ad30)) // CCamera::GetRef
                                return;
                        L17ad30:
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d34840;
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            if (call.callGuest(8, 0x124310, 0x17ad44)) // CCamera::SetRef
                                return;
                        L17ad44:
                            r[4].ud[0] = sx(world().edChara);
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x17ad5c))
                                return;
                        L17ad5c:
                            w.edAngle = 0;
                            w.edAngleWas = 0;
                            w.edAngleNow = 0;
                            r[4].ud[0] = sx(world().edChara);
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x17ad80))
                                return;
                        L17ad80:
                            r[4].ud[0] = sx(gpWord(call, -0x7890));
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            if (call.callGuest(8, 0x127ee0, 0x17ad90)) // CFrame::SetPosition
                                return;
                        L17ad90:
                            r[3].ud[0] = sx(gpWord(call, -0x7890));
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d359c0;
                            r[5].ud[0] = sx(r[3].uw[0] + 0x220);
                            if (call.callGuest(8, 0x121830, 0x17ada8)) // sceVu0CopyVector
                                return;
                        L17ada8:
                            r[3].ud[0] = sx(gpWord(call, -0x7890));
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d35c40;
                            r[5].ud[0] = sx(r[3].uw[0] + 0x220);
                            if (call.callGuest(8, 0x121830, 0x17adc0)) // sceVu0CopyVector
                                return;
                        L17adc0:
                            r[3].ud[0] = sx(gpWord(call, -0x7890));
                            r[2].ud[0] = 0x1d30000;
                            r[4].ud[0] = 0x1d35c50;
                            r[5].ud[0] = sx(r[3].uw[0] + 0x220);
                            if (call.callGuest(8, 0x121830, 0x17add8)) // sceVu0CopyVector
                                return;
                        L17add8:
                            world().nowFocusParts = 0;
                            w.edPartsWas = 0;
                            r[3].ud[0] = sx(0xffffffff);
                            world().partsNameNum = r[3].uw[0];
                            r[2].ud[0] = 0x1e;
                            world().drawPartsNameCount = r[2].uw[0];
                            r[1].ud[0] = 0x1d20000;
                            world().editMenuStatus.mode = r[3].uw[0];
                            r[1].ud[0] = 0x1d20000;
                            world().editMenuStatus.part = r[3].uw[0];
                            w.edCursorPart = r[3].uw[0];
                            goto L17afd8;
                        }
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[4].ud[0] = sx(world().editGround);
                            if (call.callGuest(8, 0x1a19c0, 0x17ae24)) // CEditGround::CheckEffect
                                return;
                        L17ae24:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x1e;
                                w.edViewTimer = r[2].uw[0];
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b8f0, 0x17ae44)) // CGamePad::AutoRepeatOff
                                    return;
                            L17ae44:
                                r[4].ud[0] = sx(call.sp() + 0x130);
                                if (call.callGuest(8, 0x17fd20, 0x17ae50)) // CheckEditToWalk
                                    return;
                            L17ae50:
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = 1;
                                    world().gameMode = r[2].uw[0];
                                    r[4].ud[0] = sx(world().edChara);
                                    r[5].ud[0] = sx(call.sp() + 0x130);
                                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                                    if (call.callGuest(8, r[25].uw[0], 0x17ae78))
                                        return;
                                L17ae78:
                                    r[2].ud[0] = 0x1d30000;
                                    r[4].ud[0] = 0x1d34840;
                                    if (call.callGuest(8, 0x124b40, 0x17ae88)) // CCameraFollow::GetAngle
                                        return;
                                L17ae88:
                                    r[2].ud[0] = 0x1d30000;
                                    r[4].ud[0] = 0x1d34540;
                                    f[12] = f[0];
                                    if (call.callGuest(8, 0x124b30, 0x17ae9c)) // CCamera::SetAngleSoon
                                        return;
                                L17ae9c:
                                    r[2].ud[0] = 0x1d30000;
                                    r[4].ud[0] = 0x1d34840;
                                    r[5].ud[0] = sx(call.sp() + 0x130);
                                    if (call.callGuest(8, 0x124670, 0x17aeb0)) // CCamera::GetPos
                                        return;
                                L17aeb0:
                                    r[2].ud[0] = 0x1d30000;
                                    r[4].ud[0] = 0x1d34540;
                                    r[5].ud[0] = sx(call.sp() + 0x130);
                                    if (call.callGuest(8, 0x124290, 0x17aec4)) // CCamera::SetPos
                                        return;
                                L17aec4:
                                    r[2].ud[0] = 0x1d30000;
                                    r[4].ud[0] = 0x1d34840;
                                    r[5].ud[0] = sx(call.sp() + 0x130);
                                    if (call.callGuest(8, 0x1246a0, 0x17aed8)) // CCamera::GetRef
                                        return;
                                L17aed8:
                                    r[2].ud[0] = 0x1d30000;
                                    r[4].ud[0] = 0x1d34540;
                                    r[5].ud[0] = sx(call.sp() + 0x130);
                                    if (call.callGuest(8, 0x124310, 0x17aeec)) // CCamera::SetRef
                                        return;
                                L17aeec:
                                    r[16] = {};
                                    r[4].ud[0] = sx(w.saveDataPtr);
                                    r[5].ud[0] = sx(world().mapNo);
                                    if (call.callGuest(8, 0x157fb0, 0x17af00)) // CSaveData::GetGrdData
                                        return;
                                L17af00:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x64));
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[4] = {};
                                            goto L17af44;
                                        L17af20:
                                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                                            r[2].ud[0] = 0x1d20000;
                                            r[2].ud[0] = 0x1d19bf4;
                                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                            }
                                            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                        L17af44:
                                            r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                                            if (r[2].ud[0] != 0)
                                            {
                                                if (call.checkpoint(32, 0x17af20))
                                                    return;
                                                goto L17af20;
                                            }
                                            r[1].ud[0] = 0x1d20000;
                                            r[2].ud[0] = sx(editPartsInfo(call.ram).goalCount);
                                            if (r[16].ud[0] == r[2].ud[0])
                                            {
                                                r[4].ud[0] = 0x83;
                                                r[5].ud[0] = 9;
                                                if (call.callGuest(8, 0x177b70, 0x17af70)) // FadeOutToEvent
                                                    return;
                                            }
                                        }
                                    }
                                L17af70:
                                    r[3].ud[0] = sx(world().mapNo);
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[4].ud[0] = sx(w.saveDataPtr);
                                        r[5].ud[0] = 0x14;
                                        if (call.callGuest(8, 0x158200, 0x17af90)) // CSaveData::GetGameFlag
                                            return;
                                    L17af90:
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[1].ud[0] = 0x1d20000;
                                            r[2].ud[0] = sx(editPartsInfo(call.ram).flag16);
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[4].ud[0] = 0xb;
                                                r[5].ud[0] = 0xa;
                                                if (call.callGuest(8, 0x177b70, 0x17afb8)) // FadeOutToEvent
                                                    return;
                                            }
                                        }
                                    }
                                }
                            L17afb8:
                                r[2].ud[0] = 0x1d20000;
                                r[4].ud[0] = 0x1d25b90;
                                r[2].ud[0] = 0x1d30000;
                                r[5].ud[0] = 0x1d329d0;
                                r[6].ud[0] = sx(world().editGround);
                                r[7].ud[0] = sx(call.sp() + 0x130);
                                if (call.callGuest(8, 0x186510, 0x17afd8)) // EdInitVilagerPosition
                                    return;
                            }
                        }
                    }
                }
            }
        L17afd8:
            r[2].ud[0] = sx(w.edViewTimer);
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 0x41200000;
                f[12] = r[2].uw[0];
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34840;
                if (call.callGuest(8, 0x124650, 0x17affc)) // CCamera::SetSpeed
                    return;
            L17affc:
            }
            else
            {
                r[2].ud[0] = 0x41000000;
                f[12] = r[2].uw[0];
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34840;
                if (call.callGuest(8, 0x124650, 0x17b01c)) // CCamera::SetSpeed
                    return;
            }
        L17b01c:
            r[2].ud[0] = sx(w.edViewTimer);
            if (sd(r[2].ud[0]) < 0)
            {
                w.edViewTimer = 0;
            }
            r[2].ud[0] = sx(w.edViewTimer);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            w.edViewTimer = r[2].uw[0];
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 7;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L17b08c;
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29aae0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x17b070)) // CTextureManager::GetTexture
                return;
        L17b070:
            r[4].ud[0] = sx(world().talkCamera);
            r[5] = r[2];
            if (call.callGuest(8, 0x172d30, 0x17b080)) // EdInitModeFinish
                return;
        L17b080:
            if (r[2].ud[0] != 0)
            {
                world().gameMode = r[2].uw[0];
            }
        L17b08c:
            if (call.callGuest(8, 0x173e70, 0x17b094)) // EdSaveFrameImageTask
                return;
        L17b094:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x171ad0, 0x17b0ac)) // EdStopSoundSrc
                    return;
            L17b0ac:
                r[4].ud[0] = 0x10;
                r[5].ud[0] = 2;
                if (call.callGuest(8, 0x169990, 0x17b0bc)) // EdPadDown
                    return;
            L17b0bc:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 0x20;
                    r[5].ud[0] = 2;
                    if (call.callGuest(8, 0x169990, 0x17b0d4)) // EdPadDown
                        return;
                L17b0d4:
                    if (r[2].ud[0] == 0)
                        goto L17b110;
                }
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x172cd0, 0x17b0e8)) // EdInitMenu
                    return;
            L17b0e8:
                if (r[2].ud[0] != 0)
                {
                    r[5].ud[0] = sx(0xffffffff);
                    w.edCursorPart = r[5].uw[0];
                    r[2].ud[0] = 5;
                    world().gameMode = r[2].uw[0];
                    r[4].ud[0] = 1;
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x17b110)) // SndSePlay
                        return;
                }
            }
        L17b110:
            r[2].ud[0] = sx(world().gameMode);
            r[5].ud[0] = 1;
            if (r[2].ud[0] == r[5].ud[0])
            {
                r[4].ud[0] = 0x10;
                if (call.callGuest(8, 0x169990, 0x17b12c)) // EdPadDown
                    return;
            L17b12c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(world().gotoMenu);
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x160110, 0x17b148)) // SystemMesCheck
                            return;
                    L17b148:
                        if (r[2].ud[0] != 0)
                            goto L17b1e0;
                        if (call.callGuest(8, 0x173210, 0x17b158)) // EdCheckItemOver
                            return;
                    L17b158:
                        if (r[2].ud[0] == 0)
                            goto L17b1e0;
                    }
                }
                r[4].ud[0] = 2;
                r[2].ud[0] = sx(world().gotoMenu);
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    world().gotoMenu = 0;
                }
                if (call.callGuest(8, 0x172cd0, 0x17b180)) // EdInitMenu
                    return;
            L17b180:
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x173210, 0x17b190)) // EdCheckItemOver
                        return;
                L17b190:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(w.edFrames);
                        r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            goto L17b1d8;
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x17b1bc)) // SndSePlay
                            return;
                    L17b1bc:
                    }
                    else
                    {
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x17b1d8)) // SndSePlay
                            return;
                    }
                L17b1d8:
                    r[2].ud[0] = 7;
                    world().gameMode = r[2].uw[0];
                }
            }
        L17b1e0:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edModeUnusedSet));
            if (r[2].ud[0] == 0)
            {
                w.edModeUnused = 0;
                r[2].ud[0] = 1;
                w.edModeUnusedSet = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 4;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(w.edFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().talkCamera);
                        r[5].ud[0] = sx(call.sp() + 0x140);
                        if (call.callGuest(8, 0x124670, 0x17b234)) // CCamera::GetPos
                            return;
                    L17b234:
                        r[4].ud[0] = sx(world().talkCamera);
                        r[5].ud[0] = sx(call.sp() + 0x150);
                        if (call.callGuest(8, 0x1243a0, 0x17b244)) // CCamera::GetDir
                            return;
                    L17b244:
                        f[2] = word(call, call.sp() + 0x140);
                        r[2].ud[0] = 0x226;
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                        word(call, call.sp() + 0x170) = f[0];
                        f[3] = word(call, call.sp() + 0x144);
                        f[0] = bozo::fsub(call.ctx, f[3], f[1]);
                        word(call, call.sp() + 0x174) = f[0];
                        f[4] = word(call, call.sp() + 0x148);
                        f[0] = bozo::fsub(call.ctx, f[4], f[1]);
                        word(call, call.sp() + 0x178) = f[0];
                        r[2].ud[0] = 0x3f800000;
                        word(call, call.sp() + 0x17c) = r[2].uw[0];
                        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
                        word(call, call.sp() + 0x160) = f[0];
                        f[0] = bozo::fadd(call.ctx, f[1], f[3]);
                        word(call, call.sp() + 0x164) = f[0];
                        f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                        word(call, call.sp() + 0x168) = f[0];
                        word(call, call.sp() + 0x16c) = r[2].uw[0];
                        r[4].ud[0] = sx(world().editGround);
                        r[5].ud[0] = sx(call.sp() + 0x180);
                        r[6].ud[0] = 0x40;
                        r[7].ud[0] = sx(call.sp() + 0x160);
                        r[8] = {};
                        if (call.callGuest(8, 0x1a2a90, 0x17b2b8)) // CEditGround::GetNearParts
                            return;
                    L17b2b8:
                        r[5] = {};
                        goto L17b304;
                    L17b2c4:
                        r[3].ud[0] = sx(r[5].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
                        r[6].ud[0] = sx(r[3].uw[0] + 0x180);
                        r[3].ud[0] = sx(word(call, r[6].uw[0]));
                        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x118));
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = sx(world().editGround);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x95c));
                            if (r[3].ud[0] != 0)
                            {
                                word(call, r[6].uw[0]) = 0;
                            }
                        }
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L17b304:
                        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[3].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x17b2c4))
                                return;
                            goto L17b2c4;
                        }
                        r[3].ud[0] = sx(world().soundOffCount);
                        if (sd(r[3].ud[0]) <= 0)
                        {
                            f[12] = world().editNowTime;
                            r[4].ud[0] = sx(call.sp() + 0x180);
                            r[5] = r[2];
                            r[6].ud[0] = sx(call.sp() + 0x140);
                            r[7].ud[0] = sx(call.sp() + 0x150);
                            if (call.callGuest(8, 0x171d20, 0x17b338)) // EdSetSoundSrcVol
                                return;
                        }
                    }
                }
            }
        L17b338:
            r[2].ud[0] = sx(w.edStopDay);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edViewTimer);
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[4].ud[0] = 0x84;
                    r[5].ud[0] = sx(world().talkCamera);
                    if (call.callGuest(8, 0x1779f0, 0x17b360)) // RunEvent
                        return;
                L17b360:
                    if (r[2].ud[0] != 0)
                    {
                        w.edStopDay = 0;
                    }
                }
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edEventClearDelaySet));
            if (r[2].ud[0] == 0)
            {
                w.edEventClearDelay = 0;
                r[2].ud[0] = 1;
                w.edEventClearDelaySet = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x12b8b0, 0x17b398)) // CGamePad::Down2
                return;
        L17b398:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 4;
                w.edEventClearDelay = r[2].uw[0];
                if (call.callGuest(8, 0x197810, 0x17b3b0)) // EdEventAllClear
                    return;
            L17b3b0:
                world().simpleEvent = 0;
            }
            r[2].ud[0] = sx(w.edEventClearDelay);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            w.edEventClearDelay = r[2].uw[0];
            r[2].ud[0] = sx(w.edEventClearDelay);
            if (sd(r[2].ud[0]) < 0)
            {
                w.edEventClearDelay = 0;
            }
            r[3].ud[0] = sx(w.edEventClearDelay);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x96;
                world().startEvent = r[2].uw[0];
            }
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[3].ud[0] = sx(world().edChara);
                r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[3].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.edFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, eventNo, call.ram, r[3].uw[0])));
                        if (sd(r[4].ud[0]) > 0)
                        {
                            r[5].ud[0] = sx(world().talkCamera);
                            if (call.callGuest(8, 0x1779f0, 0x17b430)) // RunEvent
                                return;
                        L17b430:
                            r[2].ud[0] = sx(world().edChara);
                            DC_FIELD(CMainChara, eventNo, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
                        }
                    }
                }
            }
            r[2].ud[0] = sx(gpWord(call, -0x78d0));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(world().startEvent);
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2].ud[0] = sx(world().startSystemEvent);
                    if (sd(r[2].ud[0]) <= 0)
                        goto L17b594;
                }
                r[4].ud[0] = sx(world().talkCamera);
                r[5].ud[0] = sx(call.sp() + 0x380);
                if (call.callGuest(8, 0x124670, 0x17b46c)) // CCamera::GetPos
                    return;
            L17b46c:
                r[4].ud[0] = sx(world().talkCamera);
                r[5].ud[0] = sx(call.sp() + 0x390);
                if (call.callGuest(8, 0x1246a0, 0x17b47c)) // CCamera::GetRef
                    return;
            L17b47c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                if (call.callGuest(8, 0x124b10, 0x17b48c)) // CCamera::FollowOff
                    return;
            L17b48c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(call.sp() + 0x380);
                if (call.callGuest(8, 0x124290, 0x17b4a0)) // CCamera::SetPos
                    return;
            L17b4a0:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(call.sp() + 0x390);
                if (call.callGuest(8, 0x124310, 0x17b4b4)) // CCamera::SetRef
                    return;
            L17b4b4:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1247d0, 0x17b4c8)) // CCameraFollow::Step
                    return;
            L17b4c8:
                r[4].ud[0] = sx(world().startSystemEvent);
                if (sd(r[4].ud[0]) > 0)
                {
                    r[6].ud[0] = sx(world().edSystemEventData);
                    r[2].ud[0] = 0x1d20000;
                    r[5].ud[0] = 0x1d1b3c0;
                    if (call.callGuest(8, 0x1973b0, 0x17b4e8)) // EdEventInit
                        return;
                L17b4e8:
                    if (r[2].ud[0] == 0)
                        goto L17b580;
                    if (call.callGuest(8, 0x1781d0, 0x17b4f8)) // EdInitMesParam
                        return;
                L17b4f8:
                    r[2].ud[0] = 0xe;
                    world().gameMode = r[2].uw[0];
                }
                else
                {
                    r[6].ud[0] = sx(world().edEventData);
                    r[4].ud[0] = sx(world().startEvent);
                    r[2].ud[0] = 0x1d20000;
                    r[5].ud[0] = 0x1d1b3c0;
                    if (call.callGuest(8, 0x1973b0, 0x17b520)) // EdEventInit
                        return;
                L17b520:
                    if (r[2].ud[0] != 0)
                    {
                        if (call.callGuest(8, 0x1781d0, 0x17b530)) // EdInitMesParam
                            return;
                    L17b530:
                        r[2].ud[0] = 0xe;
                        world().gameMode = r[2].uw[0];
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1dabc10;
                        if (call.callGuest(8, 0x235720, 0x17b548)) // CMenuItemStep::CheckItemVolume
                            return;
                    }
                L17b548:
                    r[1].ud[0] = 0x1d40000;
                    r[3].ud[0] = sx(edEventInfo(call.ram).result);
                    r[2].ud[0] = 9;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        if (call.callGuest(8, 0x1781d0, 0x17b564)) // EdInitMesParam
                            return;
                    L17b564:
                        r[2].ud[0] = 2;
                        world().gameMode = r[2].uw[0];
                        world().simpleEvent = 0;
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1dabc10;
                        if (call.callGuest(8, 0x235720, 0x17b580)) // CMenuItemStep::CheckItemVolume
                            return;
                    }
                }
            L17b580:
                r[2].ud[0] = sx(0xffffffff);
                world().startEvent = r[2].uw[0];
                world().startSystemEvent = r[2].uw[0];
            }
            else
            {
            L17b594:
                world().simpleEvent = 0;
            }
            if (call.callGuest(8, 0x1780e0, 0x17b5a0)) // PauseOffCheck
                return;
        L17b5a0:
            r[2].ud[0] = sx(world().gameMode);
            r[2].ud[0] = sx(r[2].uw[0] - 0x9);
            r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = 0x800;
                r[5].ud[0] = 0xffff;
                if (call.callGuest(8, 0x169990, 0x17b5c4)) // EdPadDown
                    return;
            L17b5c4:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.edReturnMode);
                    world().gameMode = r[2].uw[0];
                    r[4].ud[0] = 2;
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x18a110, 0x17b5e4)) // EdSePlay
                        return;
                L17b5e4:
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x140f20, 0x17b5f0)) // PlayTimeCountFlag
                        return;
                L17b5f0:
                    goto L17b684;
                }
            }
            r[2].ud[0] = sx(world().gotoReturnMenu);
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(world().gameMode);
                r[4].ud[0] = 1;
                if (r[3].ud[0] != r[4].ud[0])
                {
                    r[2].ud[0] = 0x10;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L17b654;
                }
                w.edReturnMode = r[3].uw[0];
                world().oldGameMode = r[3].uw[0];
                r[2].ud[0] = 9;
                world().gameMode = r[2].uw[0];
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x18a110, 0x17b640)) // EdSePlay
                    return;
            L17b640:
                r[4] = {};
                if (call.callGuest(8, 0x140f20, 0x17b64c)) // PlayTimeCountFlag
                    return;
            L17b64c:
                goto L17b684;
            L17b654:
                r[2].ud[0] = 4;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    w.edReturnMode = r[3].uw[0];
                    r[2].ud[0] = 0xa;
                    world().gameMode = r[2].uw[0];
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x18a110, 0x17b678)) // EdSePlay
                        return;
                L17b678:
                    r[4] = {};
                    if (call.callGuest(8, 0x140f20, 0x17b684)) // PlayTimeCountFlag
                        return;
                }
            }
        L17b684:
            world().gotoReturnMenu = 0;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.edJumpResultSet));
            if (r[2].ud[0] == 0)
            {
                w.edJumpResult = 0;
                r[2].ud[0] = 1;
                w.edJumpResultSet = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[2].ud[0] = sx(world().gotoDungeon);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edExitDelay);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(w.edNowMap);
                    w.mainDungeon = r[2].uw[0];
                    r[4].ud[0] = sx(r[2].uw[0] + 0xc8);
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x141d30, 0x17b6d0)) // MapJump
                        return;
                L17b6d0:
                    r[2].ud[0] = 1;
                    w.edExitDelay = r[2].uw[0];
                    w.edJumpResult = r[2].uw[0];
                }
            }
            w.edFramesSinceJump = 0;
            r[2].ud[0] = sx(world().editExitLoop);
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x177d40, 0x17b6f4)) // EditExit
                    return;
            L17b6f4:
                r[2].ud[0] = 1;
                goto L17b7a8;
            }
            r[3].ud[0] = sx(w.edExitDelay);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x177d40, 0x17b718)) // EditExit
                    return;
            L17b718:
                r[2].ud[0] = sx(w.edJumpResult);
                goto L17b7a8;
            }
            r[2].ud[0] = sx(r[3].uw[0] - 0x1);
            w.edExitDelay = r[2].uw[0];
            r[2].ud[0] = sx(w.edExitDelay);
            if (sd(r[2].ud[0]) < 0)
            {
                w.edExitDelay = 0;
            }
            if (call.callGuest(8, 0x159350, 0x17b744)) // SndStep
                return;
        L17b744:
            r[2].ud[0] = sx(w.edFrames);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.edFrames = r[2].uw[0];
            r[2].ud[0] = sx(w.edFramesSinceJump);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.edFramesSinceJump = r[2].uw[0];
            r[2].ud[0] = sx(world().soundOffCount);
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            world().soundOffCount = r[2].uw[0];
            r[2].ud[0] = sx(world().soundOffCount);
            if (sd(r[2].ud[0]) < 0)
            {
                world().soundOffCount = 0;
            }
            r[1].ud[0] = 0x1d30000;
            debugFont(call.ram).textLen = 0;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b810, 0x17b794)) // CGamePad::On
                return;
        L17b794:
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1797b0, 0x17b7a4)) // cat_end
                    return;
            }
        L17b7a4:
            r[2] = {};
        }
    L17b7a8:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x3f0, saves);
    }
    DC_RESUMES(0x1797e0, 0x17980c, 0x179858, 0x17988c, 0x1798c0, 0x1798cc, 0x179900, 0x17990c, 0x179964, 0x17996c,
               0x179998, 0x1799e4, 0x179a00, 0x179a18, 0x179a24, 0x179a30, 0x179a3c, 0x179a48, 0x179a7c, 0x179a84,
               0x179a98, 0x179ab0, 0x179ac8, 0x179ae4, 0x179b04, 0x179b0c, 0x179b40, 0x179b5c, 0x179b78, 0x179b8c,
               0x179ba0, 0x179bbc, 0x179c08, 0x179c18, 0x179c30, 0x179c64, 0x179c78, 0x179c8c, 0x179c9c, 0x179cb0,
               0x179cc4, 0x179cdc, 0x179ce8, 0x179cf4, 0x179cfc, 0x179d08, 0x179d18, 0x179d2c, 0x179d38, 0x179d44,
               0x179d60, 0x179d84, 0x179d98, 0x179db4, 0x179dd0, 0x179e40, 0x179e7c, 0x179ebc, 0x179ed0, 0x179ef8,
               0x179fc4, 0x179f70, 0x179ff8, 0x17a010, 0x17a020, 0x17a034, 0x17a058, 0x17a064, 0x17a088, 0x17a098,
               0x17a090, 0x17a0c8, 0x17a0dc, 0x17a0f0, 0x17a10c, 0x17aac8, 0x17a1c8, 0x17a304, 0x17a808, 0x17a348,
               0x17aaa0, 0x17a6b8, 0x17a754, 0x17a408, 0x17a2ac, 0x17a154, 0x17a160, 0x17a168, 0x17a170, 0x17a1a0,
               0x17a1c0, 0x17a1dc, 0x17a1e4, 0x17a1ec, 0x17a21c, 0x17a23c, 0x17a254, 0x17a270, 0x17a284, 0x17a2a0,
               0x17a2c0, 0x17a2c8, 0x17a2d0, 0x17a2d8, 0x17a2f0, 0x17a318, 0x17a320, 0x17a338, 0x17a364, 0x17a378,
               0x17a380, 0x17a398, 0x17a3b0, 0x17a3c8, 0x17a3e0, 0x17a3fc, 0x17a424, 0x17a438, 0x17a450, 0x17a470,
               0x17a478, 0x17a49c, 0x17a4d0, 0x17a4e0, 0x17a4f8, 0x17a528, 0x17a534, 0x17a53c, 0x17a544, 0x17a594,
               0x17a59c, 0x17a5d0, 0x17a5d8, 0x17a5f8, 0x17a5e4, 0x17a618, 0x17a620, 0x17a634, 0x17a64c, 0x17a660,
               0x17a668, 0x17a69c, 0x17a6ac, 0x17a6c0, 0x17a740, 0x17a748, 0x17a75c, 0x17a774, 0x17a784, 0x17a78c,
               0x17a7a4, 0x17a7bc, 0x17a7d8, 0x17a7fc, 0x17a820, 0x17a858, 0x17a86c, 0x17a82c, 0x17a8b4, 0x17a8cc,
               0x17a8e4, 0x17a908, 0x17a934, 0x17a94c, 0x17a960, 0x17a968, 0x17a98c, 0x17a9a0, 0x17a998, 0x17a9c8,
               0x17a9b4, 0x17a9e8, 0x17aa00, 0x17aa40, 0x17a9f4, 0x17aa70, 0x17aa98, 0x17aab0, 0x17aad8, 0x17aae8,
               0x17aaf8, 0x17ab44, 0x17ab6c, 0x17abc0, 0x17abe8, 0x17ab98, 0x17abf8, 0x17ac14, 0x17abb8, 0x17abf0,
               0x17ac0c, 0x17ac1c, 0x17ac44, 0x17ac60, 0x17ac8c, 0x17ac9c, 0x17ace0, 0x17acf4, 0x17ad08, 0x17ad1c,
               0x17ad30, 0x17ad44, 0x17ad5c, 0x17ad80, 0x17ad90, 0x17ada8, 0x17adc0, 0x17add8, 0x17ae24, 0x17ae44,
               0x17ae50, 0x17ae78, 0x17ae88, 0x17ae9c, 0x17aeb0, 0x17aec4, 0x17aed8, 0x17aeec, 0x17af00, 0x17af20,
               0x17af70, 0x17af90, 0x17afb8, 0x17afd8, 0x17affc, 0x17b01c, 0x17b070, 0x17b080, 0x17b094, 0x17b0ac,
               0x17b0bc, 0x17b0d4, 0x17b0e8, 0x17b110, 0x17b12c, 0x17b148, 0x17b158, 0x17b180, 0x17b190, 0x17b1bc,
               0x17b1d8, 0x17b234, 0x17b244, 0x17b2b8, 0x17b2c4, 0x17b338, 0x17b360, 0x17b398, 0x17b3b0, 0x17b430,
               0x17b46c, 0x17b47c, 0x17b48c, 0x17b4a0, 0x17b4b4, 0x17b4c8, 0x17b4e8, 0x17b4f8, 0x17b520, 0x17b530,
               0x17b548, 0x17b564, 0x17b580, 0x17b5a0, 0x17b5c4, 0x17b5e4, 0x17b5f0, 0x17b640, 0x17b64c, 0x17b678,
               0x17b684, 0x17b6d0, 0x17b6f4, 0x17b718, 0x17b744, 0x17b794, 0x17b7a4);
    DC_WAITS(0x1797e0);

    // void MainMode(): the town's walk mode set (gameMode) and run.
    DC_ROUTINE(0x17dd10, "MainMode__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x17dd2c: goto L17dd2c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d30000;
        r[2].ud[0] = 0x1d331c0;
        world().edChara = r[2].uw[0];
        if (call.callGuest(8, 0x17f460, 0x17dd2c)) // MoveChara
            return;
    L17dd2c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x17dd10, 0x17dd2c);

    // void TalkMode(): the town's talk mode: the talk camera, the villager's message, the menu asked for.
    DC_ROUTINE(0x17e770, "TalkMode__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17e7e0: goto L17e7e0;
        case 0x17e7f4: goto L17e7f4;
        case 0x17e808: goto L17e808;
        case 0x17e820: goto L17e820;
        case 0x17e82c: goto L17e82c;
        case 0x17e890: goto L17e890;
        case 0x17e8e4: goto L17e8e4;
        case 0x17e938: goto L17e938;
        case 0x17e948: goto L17e948;
        case 0x17e90c: goto L17e90c;
        default: break;
        }
        call.open(0x50, saves);
        r[3].ud[0] = sx(gpWord(call, -0x6ec4));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L17e7a8;
        }
        r[3].ud[0] = 1;
        w.gameMode = r[3].uw[0];
        goto L17e958;
    L17e7a8:
        r[3].ud[0] = sx(world().edChara);
        DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]) = 0;
        DC_FIELD(CMainChara, motionFlags, call.ram, r[3].uw[0]) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CMainChara, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
        word(call, call.sp() + 0x30) = 0;
        word(call, call.sp() + 0x34) = 0;
        word(call, call.sp() + 0x38) = 0;
        r[4].ud[0] = sx(world().edChara);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
        if (call.callGuest(8, r[25].uw[0], 0x17e7e0))
            return;
    L17e7e0:
        r[4].ud[0] = sx(world().edChara);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x17e7f4))
            return;
    L17e7f4:
        r[4].ud[0] = sx(world().edChara);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x17e808))
            return;
    L17e808:
        r[4].ud[0] = sx(world().edChara);
        r[5] = {};
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x17e820))
            return;
    L17e820:
        r[16] = {};
        goto L17e868;
    L17e82c:
        r[4].ud[0] = 0x80;
        r[2].ud[0] = sx(r[16].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = 0x1d27018;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = 0x1d27004;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L17e868:
        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17e82c))
                return;
            goto L17e82c;
        }
        r[4].ud[0] = sx(world().edChara);
        r[2].ud[0] = 0x1d30000;
        r[5].ud[0] = 0x1d34e40;
        r[6] = {};
        r[7].ud[0] = sx(call.sp() + 0x4c);
        if (call.callGuest(8, 0x199090, 0x17e890)) // EdTalkMode
            return;
    L17e890:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 2;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 3;
                w.gotoMenu = r[3].uw[0];
            }
            r[3].ud[0] = 3;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 4;
                w.gotoMenu = r[3].uw[0];
            }
            r[3].ud[0] = 4;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = sx(word(call, call.sp() + 0x4c));
                if (sd(r[4].ud[0]) > 0)
                {
                    r[5].ud[0] = sx(w.talkCamera);
                    if (call.callGuest(8, 0x1779f0, 0x17e8e4)) // RunEvent
                        return;
                }
            }
        L17e8e4:
            r[3].ud[0] = 1;
            w.gameMode = r[3].uw[0];
            r[3].ud[0] = 0x1d30000;
            r[3].ud[0] = 0x1d34540;
            w.talkCamera = r[3].uw[0];
        }
        else
        {
            r[16] = {};
            goto L17e94c;
        L17e90c:
            r[2].ud[0] = sx(r[16].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x155fb0, 0x17e938)) // CNPCharacter::Step
                return;
        L17e938:
            r[4] = r[17];
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x17e948)) // CCharacter::ClothStep
                return;
        L17e948:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L17e94c:
            r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x17e90c))
                    return;
                goto L17e90c;
            }
        }
    L17e958:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x17e770, 0x17e7e0, 0x17e7f4, 0x17e808, 0x17e820, 0x17e82c, 0x17e890, 0x17e8e4, 0x17e938, 0x17e948,
               0x17e90c);

    // void EventMode(): the town's event mode: the event script run, then back to the walk.
    DC_ROUTINE(0x17e970, "EventMode__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17e994: goto L17e994;
        case 0x17e9c8: goto L17e9c8;
        case 0x17e9f8: goto L17e9f8;
        case 0x17ecc4: goto L17ecc4;
        case 0x17ea48: goto L17ea48;
        case 0x17ea08: goto L17ea08;
        case 0x17ea28: goto L17ea28;
        case 0x17ea18: goto L17ea18;
        case 0x17ea38: goto L17ea38;
        case 0x17e9f0: goto L17e9f0;
        case 0x17ea00: goto L17ea00;
        case 0x17ea10: goto L17ea10;
        case 0x17ea20: goto L17ea20;
        case 0x17ea78: goto L17ea78;
        case 0x17ea90: goto L17ea90;
        case 0x17eaa0: goto L17eaa0;
        case 0x17eab8: goto L17eab8;
        case 0x17eacc: goto L17eacc;
        case 0x17eb04: goto L17eb04;
        case 0x17eb14: goto L17eb14;
        case 0x17eb28: goto L17eb28;
        case 0x17eb4c: goto L17eb4c;
        case 0x17eb60: goto L17eb60;
        case 0x17eb70: goto L17eb70;
        case 0x17eb84: goto L17eb84;
        case 0x17eb98: goto L17eb98;
        case 0x17ebac: goto L17ebac;
        case 0x17ebc0: goto L17ebc0;
        case 0x17ebd0: goto L17ebd0;
        case 0x17ebf0: goto L17ebf0;
        case 0x17ec10: goto L17ec10;
        case 0x17ec24: goto L17ec24;
        case 0x17ec3c: goto L17ec3c;
        case 0x17ec4c: goto L17ec4c;
        case 0x17ec58: goto L17ec58;
        case 0x17ec6c: goto L17ec6c;
        case 0x17ec80: goto L17ec80;
        case 0x17ec94: goto L17ec94;
        case 0x17ecb0: goto L17ecb0;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35140;
        r[5] = {};
        if (call.callGuest(8, 0x197ad0, 0x17e994)) // EdEventMode
            return;
    L17e994:
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = sx(r[2].uw[0] - 0x4);
            r[1].ud[0] = r[5].ud[0] < 0x8 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29ac30;
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                {
                    const uint32_t target = r[3].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x17e9c8: goto L17e9c8;
                    case 0x17e9f8: goto L17e9f8;
                    case 0x17ecc4: goto L17ecc4;
                    case 0x17ea48: goto L17ea48;
                    case 0x17ea08: goto L17ea08;
                    case 0x17ea28: goto L17ea28;
                    case 0x17ea18: goto L17ea18;
                    case 0x17ea38: goto L17ea38;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L17e9c8:
                r[2].ud[0] = 0x1d40000;
                r[4].ud[0] = 0x1d3d480;
                r[1].ud[0] = 0x1d40000;
                r[5].ud[0] = sx(edEventInfo(call.ram).interiorNo);
                r[6] = {};
                r[7] = {};
                r[1].ud[0] = 0x1d40000;
                r[8].ud[0] = sx(edEventInfo(call.ram).interiorArg);
                if (call.callGuest(8, 0x17ede0, 0x17e9f0)) // GotoInterior
                    return;
            L17e9f0:
                goto L17ecc4;
            L17e9f8:
                if (call.callGuest(8, 0x17ece0, 0x17ea00)) // GotoDungeon
                    return;
            L17ea00:
                goto L17ecc4;
            L17ea08:
                if (call.callGuest(8, 0x178110, 0x17ea10)) // EdExitLoop
                    return;
            L17ea10:
                goto L17ecc4;
            L17ea18:
                if (call.callGuest(8, 0x178110, 0x17ea20)) // EdExitLoop
                    return;
            L17ea20:
                goto L17ecc4;
            L17ea28:
                r[3].ud[0] = 2;
                w.gameMode = r[3].uw[0];
                goto L17ecc4;
            L17ea38:
                r[3].ud[0] = 0x10;
                w.gameMode = r[3].uw[0];
                goto L17ecc4;
            }
        L17ea48:
            r[3].ud[0] = 1;
            w.gameMode = r[3].uw[0];
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).resetCamera);
            if (sd(r[3].ud[0]) > 0)
            {
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x17ea78))
                    return;
            L17ea78:
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x17ea90))
                    return;
            L17ea90:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b00, 0x17eaa0)) // CCamera::FollowOn
                    return;
            L17eaa0:
                f[1] = word(call, call.sp() + 0x44);
                r[1].ud[0] = 0x1d40000;
                f[0] = edEventInfo(call.ram).resetCameraAngle;
                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x123be0, 0x17eab8)) // AngleLimit
                    return;
            L17eab8:
                f[12] = f[0];
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b30, 0x17eacc)) // CCamera::SetAngleSoon
                    return;
            L17eacc:
                r[2].ud[0] = sx(world().edChara);
                f[1] = DC_FIELD(CMainChara, wordB4, call.ram, r[2].uw[0]);
                f[0] = word(call, call.sp() + 0x34);
                f[1] = bozo::fadd(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x40400000;
                f[0] = r[2].uw[0];
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                f[12] = word(call, call.sp() + 0x30);
                f[14] = word(call, call.sp() + 0x38);
                if (call.callGuest(8, 0x124ae0, 0x17eb04)) // CCameraFollow::SetFollow
                    return;
            L17eb04:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x169f80, 0x17eb14)) // EdInitCameraParam
                    return;
            L17eb14:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1247d0, 0x17eb28)) // CCameraFollow::Step
                    return;
            }
        L17eb28:
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).resetCamera);
            if (sd(r[3].ud[0]) < 0)
            {
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124670, 0x17eb4c)) // CCamera::GetPos
                    return;
            L17eb4c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1246a0, 0x17eb60)) // CCamera::GetRef
                    return;
            L17eb60:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b10, 0x17eb70)) // CCamera::FollowOff
                    return;
            L17eb70:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124290, 0x17eb84)) // CCamera::SetPos
                    return;
            L17eb84:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x124310, 0x17eb98)) // CCamera::SetRef
                    return;
            L17eb98:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1247d0, 0x17ebac)) // CCameraFollow::Step
                    return;
            L17ebac:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x1247d0, 0x17ebc0)) // CCameraFollow::Step
                    return;
            L17ebc0:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b00, 0x17ebd0)) // CCamera::FollowOn
                    return;
            L17ebd0:
                f[1] = word(call, call.sp() + 0x34);
                r[16].ud[0] = sx(call.sp() + 0x44);
                f[0] = word(call, r[16].uw[0]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124bb0, 0x17ebf0)) // CCamera::SetHeight
                    return;
            L17ebf0:
                r[17].ud[0] = sx(call.sp() + 0x48);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                f[12] = word(call, call.sp() + 0x40);
                f[13] = word(call, r[16].uw[0]);
                f[14] = word(call, r[17].uw[0]);
                if (call.callGuest(8, 0x124ae0, 0x17ec10)) // CCameraFollow::SetFollow
                    return;
            L17ec10:
                f[1] = word(call, call.sp() + 0x30);
                f[0] = word(call, call.sp() + 0x40);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x111240, 0x17ec24)) // fptodp
                    return;
            L17ec24:
                r[16] = r[2];
                f[1] = word(call, call.sp() + 0x38);
                f[0] = word(call, r[17].uw[0]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x111240, 0x17ec3c)) // fptodp
                    return;
            L17ec3c:
                r[4] = r[16];
                r[5] = r[2];
                if (call.callGuest(8, 0x11da18, 0x17ec4c)) // atan2
                    return;
            L17ec4c:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x17ec58)) // dptofp
                    return;
            L17ec58:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                f[12] = f[0];
                if (call.callGuest(8, 0x124b30, 0x17ec6c)) // CCamera::SetAngleSoon
                    return;
            L17ec6c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1247d0, 0x17ec80)) // CCameraFollow::Step
                    return;
            L17ec80:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x1247d0, 0x17ec94)) // CCameraFollow::Step
                    return;
            }
        L17ec94:
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).fadeoutEvent);
            if (sd(r[4].ud[0]) >= 0)
            {
                r[5] = {};
                if (call.callGuest(8, 0x177b70, 0x17ecb0)) // FadeOutToEvent
                    return;
            }
        L17ecb0:
            r[4].ud[0] = sx(w.editGround);
            r[3].ud[0] = 0xffffffffbf800000ull;
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x5f2c) = r[3].uw[0];
        }
    L17ecc4:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x17e970, 0x17e994, 0x17e9c8, 0x17e9f8, 0x17ecc4, 0x17ea48, 0x17ea08, 0x17ea28, 0x17ea18, 0x17ea38,
               0x17e9f0, 0x17ea00, 0x17ea10, 0x17ea20, 0x17ea78, 0x17ea90, 0x17eaa0, 0x17eab8, 0x17eacc, 0x17eb04,
               0x17eb14, 0x17eb28, 0x17eb4c, 0x17eb60, 0x17eb70, 0x17eb84, 0x17eb98, 0x17ebac, 0x17ebc0, 0x17ebd0,
               0x17ebf0, 0x17ec10, 0x17ec24, 0x17ec3c, 0x17ec4c, 0x17ec58, 0x17ec6c, 0x17ec80, 0x17ec94, 0x17ecb0);

    // void OpenDoorMode(): the town's door mode: a door opened, then the way in.
    DC_ROUTINE(0x17e650, "OpenDoorMode__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x17e67c: goto L17e67c;
        case 0x17e690: goto L17e690;
        case 0x17e6a4: goto L17e6a4;
        case 0x17e6bc: goto L17e6bc;
        case 0x17e6e4: goto L17e6e4;
        case 0x17e710: goto L17e710;
        case 0x17e728: goto L17e728;
        case 0x17e75c: goto L17e75c;
        default: break;
        }
        call.open(0x20, saves);
        word(call, call.sp() + 0x10) = 0;
        word(call, call.sp() + 0x14) = 0;
        word(call, call.sp() + 0x18) = 0;
        r[4].ud[0] = sx(world().edChara);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
        if (call.callGuest(8, r[25].uw[0], 0x17e67c))
            return;
    L17e67c:
        r[4].ud[0] = sx(world().edChara);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x17e690))
            return;
    L17e690:
        r[4].ud[0] = sx(world().edChara);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x17e6a4))
            return;
    L17e6a4:
        r[4].ud[0] = sx(world().edChara);
        r[5] = {};
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x17e6bc))
            return;
    L17e6bc:
        r[3].ud[0] = sx(w.doorOpen);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().edChara);
            r[2].ud[0] = 0x1d30000;
            r[5].ud[0] = 0x1d35950;
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x17e6e4))
                return;
        L17e6e4:
            r[4].ud[0] = sx(world().edChara);
            r[1].ud[0] = 0x1d30000;
            f[12] = fixCharaRot(call.ram).x;
            r[1].ud[0] = 0x1d30000;
            f[13] = fixCharaRot(call.ram).y;
            r[1].ud[0] = 0x1d30000;
            f[14] = fixCharaRot(call.ram).z;
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x17e710))
                return;
        L17e710:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d34540;
            r[2].ud[0] = 0x1d30000;
            r[5].ud[0] = 0x1d35970;
            if (call.callGuest(8, 0x124290, 0x17e728)) // CCamera::SetPos
                return;
        L17e728:
            r[2].ud[0] = 0x41600000;
            f[1] = r[2].uw[0];
            r[1].ud[0] = 0x1d30000;
            f[0] = fixCharaPos(call.ram).y;
            f[13] = bozo::fadd(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d34540;
            r[1].ud[0] = 0x1d30000;
            f[12] = fixCharaPos(call.ram).x;
            r[1].ud[0] = 0x1d30000;
            f[14] = fixCharaPos(call.ram).z;
            if (call.callGuest(8, 0x124350, 0x17e75c)) // CCamera::SetRef
                return;
        }
    L17e75c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x17e650, 0x17e67c, 0x17e690, 0x17e6a4, 0x17e6bc, 0x17e6e4, 0x17e710, 0x17e728, 0x17e75c);

    // void EditMode(): the town's edit mode (the ground's).
    DC_ROUTINE(0x17de60, "EditMode__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x17de74: goto L17de74;
        case 0x17de80: goto L17de80;
        case 0x17de88: goto L17de88;
        case 0x17de90: goto L17de90;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(w.editGround);
        if (call.callGuest(8, 0x1a1b20, 0x17de74)) // CEditGround::EffectTask
            return;
    L17de74:
        r[4].ud[0] = sx(w.editGround);
        if (call.callGuest(8, 0x1a2c10, 0x17de80)) // CEditGround::MakePartsBox
            return;
    L17de80:
        if (call.callGuest(8, 0x1800c0, 0x17de88)) // MoveEditCursor
            return;
    L17de88:
        if (call.callGuest(8, 0x17ddb0, 0x17de90)) // EditPartsObjectOnOff
            return;
    L17de90:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x17de60, 0x17de74, 0x17de80, 0x17de88, 0x17de90);

    // int FishingDrawCheck(): whether the fishing is drawn (its game mode kept).
    DC_ROUTINE(0x1775c0, "FishingDrawCheck__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[4].ud[0] = sx(w.gameMode);
        r[3].ud[0] = 0x10;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 9;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(w.oldGameMode);
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 1;
                    goto L177604;
                }
            }
            r[2] = {};
        }
    L177604:
        return;
    }

    // int GotoDungeon(): the dungeon asked for.
    DC_ROUTINE(0x17ece0, "GotoDungeon__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[2].ud[0] = 1;
        w.gotoDungeon = r[2].uw[0];
        return;
    }

    // void PauseOffCheck(): back from the menu once the pause is off.
    DC_ROUTINE(0x1780e0, "PauseOffCheck__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1780f0: goto L1780f0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x177ec0, 0x1780f0)) // run_event_check
            return;
    L1780f0:
        if (r[2].ud[0] != 0)
        {
            w.gotoReturnMenu = 0;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1780e0, 0x1780f0);

    // void EdSetCharaCursor(int): the villagers' cursor on or off.
    DC_ROUTINE(0x17cbe0, "EdSetCharaCursor__Fi", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        w.drawNpcCursor = r[4].uw[0];
        return;
    }

    // void EdSetSoundOffCount(int): the sound off count set.
    DC_ROUTINE(0x177760, "EdSetSoundOffCount__Fi", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = sd(r[4].ud[0]) < 11 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0xa;
        }
        if (sd(r[4].ud[0]) < 0)
        {
            r[4] = {};
        }
        w.soundOffCount = r[4].uw[0];
        return;
    }

    // void RunEvent(int, CCamera *): an event started (its script, the camera).
    DC_ROUTINE(0x1779f0, "RunEvent__FiP7CCamera", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x177a44: goto L177a44;
        case 0x177a54: goto L177a54;
        case 0x177a68: goto L177a68;
        case 0x177a7c: goto L177a7c;
        case 0x177a8c: goto L177a8c;
        case 0x177aa0: goto L177aa0;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        r[17] = r[5];
        r[2].ud[0] = sx(world().startEvent);
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(world().simpleEvent);
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L177aa8;
            }
        }
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x124670, 0x177a44)) // CCamera::GetPos
                return;
        L177a44:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1246a0, 0x177a54)) // CCamera::GetRef
                return;
        L177a54:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d35140;
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x124290, 0x177a68)) // CCamera::SetPos
                return;
        L177a68:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d35140;
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x124310, 0x177a7c)) // CCamera::SetRef
                return;
        L177a7c:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d35140;
            if (call.callGuest(8, 0x124b10, 0x177a8c)) // CCamera::FollowOff
                return;
        L177a8c:
            f[12] = 0;
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d35140;
            if (call.callGuest(8, 0x124660, 0x177aa0)) // CCamera::SetRoll
                return;
        }
    L177aa0:
        world().startEvent = r[16].uw[0];
        r[2].ud[0] = 1;
    L177aa8:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1779f0, 0x177a44, 0x177a54, 0x177a68, 0x177a7c, 0x177a8c, 0x177aa0);

    // void RunSystemEvent(int, CCamera *): a system event started.
    DC_ROUTINE(0x177ac0, "RunSystemEvent__FiP7CCamera", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x177b04: goto L177b04;
        case 0x177b14: goto L177b14;
        case 0x177b28: goto L177b28;
        case 0x177b3c: goto L177b3c;
        case 0x177b4c: goto L177b4c;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        r[17] = r[5];
        r[3].ud[0] = sx(0xffffffff);
        world().startEvent = r[3].uw[0];
        r[3].ud[0] = sx(w.startSystemEvent);
        if (sd(r[3].ud[0]) <= 0)
        {
            if (r[17].ud[0] != 0)
            {
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124670, 0x177b04)) // CCamera::GetPos
                    return;
            L177b04:
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1246a0, 0x177b14)) // CCamera::GetRef
                    return;
            L177b14:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124290, 0x177b28)) // CCamera::SetPos
                    return;
            L177b28:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x124310, 0x177b3c)) // CCamera::SetRef
                    return;
            L177b3c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35140;
                if (call.callGuest(8, 0x124b10, 0x177b4c)) // CCamera::FollowOff
                    return;
            }
        L177b4c:
            w.startSystemEvent = r[16].uw[0];
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x177ac0, 0x177b04, 0x177b14, 0x177b28, 0x177b3c, 0x177b4c);

    // int GetCollision(CCPoly *, CBoxVu0 *): the ground's collision polygons near a box.
    DC_ROUTINE(0x17f3f0, "GetCollision__FP6CCPolyP7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17f410: goto L17f410;
        case 0x17f428: goto L17f428;
        case 0x17f444: goto L17f444;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = sx(r[5].uw[0] + 0x10);
        if (call.callGuest(8, 0x1217a0, 0x17f410)) // sceVu0AddVector
            return;
    L17f410:
        r[2].ud[0] = 0x3f000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[4];
        if (call.callGuest(8, 0x1217e8, 0x17f428)) // sceVu0ScaleVector
            return;
    L17f428:
        r[4].ud[0] = sx(w.editGround);
        r[5] = r[16];
        f[12] = word(call, call.sp() + 0x20);
        f[13] = word(call, call.sp() + 0x24);
        f[14] = word(call, call.sp() + 0x28);
        if (call.callGuest(8, 0x1a4ee0, 0x17f444)) // CEditGround::PickUpPoly
            return;
    L17f444:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x17f3f0, 0x17f410, 0x17f428, 0x17f444);

    // void VillagerCollision(): the villagers' collisions with the character.
    DC_ROUTINE(0x17f9a0, "VillagerCollision__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x17fa20: goto L17fa20;
        case 0x17fa40: goto L17fa40;
        case 0x17fa78: goto L17fa78;
        case 0x17fa9c: goto L17fa9c;
        case 0x17fb40: goto L17fb40;
        case 0x17fb50: goto L17fb50;
        case 0x17fb74: goto L17fb74;
        case 0x17fbbc: goto L17fbbc;
        case 0x17fbd4: goto L17fbd4;
        case 0x17fbe4: goto L17fbe4;
        case 0x17fc00: goto L17fc00;
        case 0x17fc14: goto L17fc14;
        case 0x17fc28: goto L17fc28;
        case 0x17fcbc: goto L17fcbc;
        case 0x17fcdc: goto L17fcdc;
        case 0x17f9d4: goto L17f9d4;
        default: break;
        }
        call.open(0x120, saves);
        r[16].ud[0] = sx(0xffffffff);
        goto L17fce0;
    L17f9d4:
        r[18] = {};
        if (sd(r[16].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(r[16].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = 0x1d3d244;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[23].ud[0] = sx(word(call, r[2].uw[0]));
            r[4] = r[18];
            if (call.callGuest(8, 0x156670, 0x17fa20)) // CNPCharacter::CheckDraw
                return;
        L17fa20:
            if (r[2].ud[0] == 0)
                goto L17fcdc;
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CNPCharacter, vtable, call.ram, r[18].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x17fa40))
                return;
        L17fa40:
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = 0x1d3d304;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[19].ud[0] = sx(word(call, r[2].uw[0]));
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[23].ud[0] = sx(edEventInfo(call.ram).npcCollision);
            r[4].ud[0] = sx(world().edChara);
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x17fa78))
                return;
        L17fa78:
            r[1].ud[0] = 0x1d40000;
            r[19].ud[0] = sx(edEventInfo(call.ram).npcFootSound);
        }
        r[2].ud[0] = sx(world().workBuffer);
        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(world().workBuffer);
        r[5].ud[0] = 0x7d0;
        if (call.callGuest(8, 0x1278a0, 0x17fa9c)) // CDataAlloc2_1_::Alloc
            return;
    L17fa9c:
        r[22] = r[2];
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[2] = word(call, call.sp() + 0x90);
        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        word(call, call.sp() + 0xb0) = f[0];
        f[2] = word(call, call.sp() + 0x98);
        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
        word(call, call.sp() + 0xa8) = f[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        word(call, call.sp() + 0xb8) = f[0];
        r[21].ud[0] = sx(call.sp() + 0x94);
        f[3] = word(call, r[21].uw[0]);
        r[2].ud[0] = 0x447a0000;
        f[2] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[2], f[3]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xa4) = f[0];
        f[0] = bozo::fsub(call.ctx, f[3], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xb4) = f[0];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[17] = r[18];
        }
        else
        {
            r[17].ud[0] = sx(world().edChara);
        }
        r[2].ud[0] = 1;
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[5] = {};
            if (call.callGuest(8, 0x138220, 0x17fb40)) // CCharacter::FootSoundEnable
                return;
        }
    L17fb40:
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x17f3f0, 0x17fb50)) // GetCollision
            return;
    L17fb50:
        r[20] = r[2];
        r[1].ud[0] = sd(r[20].ud[0]) < 201 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29ac90;
            r[5] = r[20];
            if (call.callGuest(8, 0x104698, 0x17fb74)) // printf
                return;
        }
    L17fb74:
        if (sd(r[20].ud[0]) > 0)
        {
            f[1] = word(call, r[21].uw[0]);
            r[2].ud[0] = 0x41a00000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[21].uw[0]) = f[0];
            r[2].ud[0] = 0x447a0000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7] = r[22];
            r[8] = r[20];
            r[9] = {};
            if (call.callGuest(8, 0x14abb0, 0x17fbbc)) // GetFootPoly
                return;
        L17fbbc:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x121830, 0x17fbd4)) // sceVu0CopyVector
                    return;
            L17fbd4:
                r[4] = r[17];
                r[5] = r[19];
                if (call.callGuest(8, 0x138220, 0x17fbe4)) // CCharacter::FootSoundEnable
                    return;
            L17fbe4:
                r[2].ud[0] = 1;
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x112)));
                    r[4] = r[17];
                    if (call.callGuest(8, 0x138210, 0x17fc00)) // CCharacter::SetFootSoundID
                        return;
                }
            L17fc00:
                r[2].ud[0] = sx(world().editMapList);
                r[4].ud[0] = sx(r[17].uw[0] + 0xcb0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x9a0);
                if (call.callGuest(8, 0x121830, 0x17fc14)) // sceVu0CopyVector
                    return;
            L17fc14:
                r[2].ud[0] = sx(world().editMapList);
                r[4].ud[0] = sx(r[17].uw[0] + 0xcc0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x9b0);
                if (call.callGuest(8, 0x121830, 0x17fc28)) // sceVu0CopyVector
                    return;
            L17fc28:
                r[3].ud[0] = sx(0xffffffff);
                word(call, r[17].uw[0] + 0xca0) = r[3].uw[0];
                word(call, r[17].uw[0] + 0xc9c) = 0;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x114)));
                r[3].ud[0] = 4;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L17fc94;
                        }
                        r[3].ud[0] = 1;
                        word(call, r[17].uw[0] + 0xc9c) = r[3].uw[0];
                        goto L17fc94;
                    }
                }
                r[3].ud[0] = sx(r[4].uw[0] - 0x3);
                word(call, r[17].uw[0] + 0xca0) = r[3].uw[0];
                goto L17fc94;
            }
            word(call, r[21].uw[0]) = 0;
        }
        else
        {
            word(call, r[21].uw[0]) = 0;
        }
    L17fc94:
        if (r[23].ud[0] != 0)
        {
            if (sd(r[16].ud[0]) >= 0)
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[25].ud[0] = sx(word(call, r[18].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x17fcbc))
                    return;
            L17fcbc:
                goto L17fcdc;
            }
            r[4].ud[0] = sx(world().edChara);
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x17fcdc))
                return;
        }
    L17fcdc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L17fce0:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17f9d4))
                return;
            goto L17f9d4;
        }
        goto out;
    out:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x17f9a0, 0x17fa20, 0x17fa40, 0x17fa78, 0x17fa9c, 0x17fb40, 0x17fb50, 0x17fb74, 0x17fbbc, 0x17fbd4,
               0x17fbe4, 0x17fc00, 0x17fc14, 0x17fc28, 0x17fcbc, 0x17fcdc, 0x17f9d4);

    // int CheckEditToWalk(float *): whether a point can be walked to (the ground, the debug move).
    DC_ROUTINE(0x17fd20, "CheckEditToWalk__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x17fd68: goto L17fd68;
        case 0x17fd88: goto L17fd88;
        case 0x17fe1c: goto L17fe1c;
        case 0x17fe40: goto L17fe40;
        case 0x17fef8: goto L17fef8;
        case 0x17ff34: goto L17ff34;
        case 0x17ff68: goto L17ff68;
        case 0x17ff84: goto L17ff84;
        case 0x180008: goto L180008;
        case 0x17fe30: goto L17fe30;
        case 0x180084: goto L180084;
        default: break;
        }
        call.open(0x110, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[2].ud[0] = sx(gpWord(call, -0x7890));
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x17fd68)) // sceVu0CopyVector
            return;
    L17fd68:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = sx(world().workBuffer);
        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(world().workBuffer);
        r[5].ud[0] = 0x400;
        if (call.callGuest(8, 0x1278a0, 0x17fd88)) // CDataAlloc2_1_::Alloc
            return;
    L17fd88:
        r[16] = r[2];
        r[2].ud[0] = 0x42c80000;
        f[1] = r[2].uw[0];
        f[2] = word(call, call.sp() + 0xb0);
        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
        word(call, call.sp() + 0xc0) = f[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        word(call, call.sp() + 0xd0) = f[0];
        r[30].ud[0] = sx(call.sp() + 0xb8);
        f[2] = word(call, r[30].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
        word(call, call.sp() + 0xc8) = f[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        word(call, call.sp() + 0xd8) = f[0];
        r[2].ud[0] = 0x4e20;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, call.sp() + 0xc4) = f[0];
        r[2].ud[0] = sx(0xffffb1e0);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, call.sp() + 0xd4) = f[0];
        r[20].ud[0] = sx(call.sp() + 0xb4);
        f[1] = word(call, r[20].uw[0]);
        r[2].ud[0] = 0x43fa0000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        r[4].ud[0] = sx(w.editGround);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = {};
        if (call.callGuest(8, 0x1a4f50, 0x17fe1c)) // CEditGround::PickUpPoly
            return;
    L17fe1c:
        r[17] = r[2];
        r[18].ud[0] = 1;
        r[19] = {};
        goto L180068;
    L17fe30:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x17fe40)) // sceVu0CopyVector
            return;
    L17fe40:
        r[2].ud[0] = 1;
        if (r[19].ud[0] == r[2].ud[0])
        {
            f[1] = word(call, call.sp() + 0xf0);
            f[0] = gpWord(call, -0x7f80);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xf0) = f[0];
        }
        r[2].ud[0] = 1;
        if (r[19].ud[0] == r[2].ud[0])
        {
            f[1] = word(call, call.sp() + 0xf8);
            f[0] = gpWord(call, -0x7ca8);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xf8) = f[0];
        }
        r[2].ud[0] = 2;
        if (r[19].ud[0] == r[2].ud[0])
        {
            f[1] = word(call, call.sp() + 0xf0);
            f[0] = gpWord(call, -0x7ca4);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xf0) = f[0];
        }
        r[2].ud[0] = 2;
        if (r[19].ud[0] == r[2].ud[0])
        {
            f[1] = word(call, call.sp() + 0xf8);
            f[0] = gpWord(call, -0x7ca0);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xf8) = f[0];
        }
        r[2].ud[0] = 3;
        if (r[19].ud[0] == r[2].ud[0])
        {
            f[1] = word(call, call.sp() + 0xf0);
            f[0] = gpWord(call, -0x7c9c);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xf0) = f[0];
        }
        r[2].ud[0] = 3;
        if (r[19].ud[0] == r[2].ud[0])
        {
            f[1] = word(call, call.sp() + 0xf8);
            f[0] = gpWord(call, -0x7c98);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xf8) = f[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x121830, 0x17fef8)) // sceVu0CopyVector
            return;
    L17fef8:
        f[1] = word(call, call.sp() + 0x104);
        r[2].ud[0] = 0x447a0000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x104) = f[0];
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(call.sp() + 0xe0);
        r[9].ud[0] = 1;
        r[10] = {};
        if (call.callGuest(8, 0x149d50, 0x17ff34)) // CheckHit
            return;
    L17ff34:
        if (sd(r[2].ud[0]) < 0)
            goto L180060;
        r[2].ud[0] = sx(w.edDebugMove);
        if (sd(r[2].ud[0]) > 0)
            goto L180040;
        r[22].ud[0] = sx(call.sp() + 0xf4);
        r[23].ud[0] = sx(call.sp() + 0xf8);
        r[4].ud[0] = sx(w.editGround);
        f[12] = word(call, call.sp() + 0xf0);
        f[13] = word(call, r[22].uw[0]);
        f[14] = word(call, r[23].uw[0]);
        if (call.callGuest(8, 0x1a1760, 0x17ff68)) // CEditGround::GetAlt
            return;
    L17ff68:
        f[20] = f[0];
        r[4].ud[0] = sx(w.editGround);
        f[12] = word(call, call.sp() + 0xf0);
        f[13] = word(call, r[22].uw[0]);
        f[14] = word(call, r[23].uw[0]);
        if (call.callGuest(8, 0x1a16b0, 0x17ff84)) // CEditGround::GetAreaCode
            return;
    L17ff84:
        r[22].ud[0] = sx(call.sp() + 0xe4);
        f[2] = word(call, r[22].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[2], f[20]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L17ffb4;
        }
        f[1] = f[1] ^ 0x80000000;
        goto L17ffb4;
    L17ffb4:
        f[0] = gpWord(call, -0x7f80);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L17ffec;
        }
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[0], f[2]);
            word(call, r[20].uw[0]) = f[0];
        }
        else
        {
        L17ffec:
            r[18] = {};
        }
        r[4].ud[0] = sx(w.editGround);
        f[12] = word(call, call.sp() + 0xb0);
        f[13] = word(call, r[20].uw[0]);
        f[14] = word(call, r[30].uw[0]);
        if (call.callGuest(8, 0x1a1960, 0x180008)) // CEditGround::GetParts
            return;
    L180008:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x118));
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x3f800000;
                f[1] = r[2].uw[0];
                f[0] = word(call, r[22].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[20].uw[0]) = f[0];
                r[18] = r[3];
                goto L180064;
            L180040:
                r[2].ud[0] = 0x3f800000;
                f[1] = r[2].uw[0];
                f[0] = word(call, call.sp() + 0xe4);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[20].uw[0]) = f[0];
                r[18].ud[0] = 1;
                goto L180064;
            L180060:
                r[18] = {};
            }
        }
    L180064:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L180068:
        r[2].ud[0] = sd(r[19].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17fe30))
                return;
            goto L17fe30;
        }
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x180084)) // sceVu0CopyVector
            return;
    L180084:
        r[2] = r[18];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x17fd20, 0x17fd68, 0x17fd88, 0x17fe1c, 0x17fe40, 0x17fef8, 0x17ff34, 0x17ff68, 0x17ff84, 0x180008,
               0x17fe30, 0x180084);

    // void ParamDraw(): the part in focus's name drawn.
    DC_ROUTINE(0x17c9b0, "ParamDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17c9e8: goto L17c9e8;
        case 0x17ca14: goto L17ca14;
        case 0x17ca38: goto L17ca38;
        case 0x17ca7c: goto L17ca7c;
        case 0x17ca98: goto L17ca98;
        case 0x17cb38: goto L17cb38;
        case 0x17cb9c: goto L17cb9c;
        case 0x17cbb8: goto L17cbb8;
        default: break;
        }
        call.open(0x80, saves);
        r[3].ud[0] = sx(gpWord(call, -0x70bc));
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 0x14;
            if (call.callGuest(8, 0x133070, 0x17c9e8)) // CTextureManager::ReloadTexture
                return;
        L17c9e8:
            r[2].ud[0] = 0x40800000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = 0x1d35c40;
            r[2].ud[0] = 0x1d30000;
            r[5].ud[0] = 0x1d35c40;
            r[2].ud[0] = 0x1d30000;
            r[6].ud[0] = 0x1d35c50;
            r[7].ud[0] = 1;
            if (call.callGuest(8, 0x123840, 0x17ca14)) // VectorInterpolate
                return;
        L17ca14:
            r[2].ud[0] = 0x3f800000;
            r[1].ud[0] = 0x1d30000;
            nowCursorPos(call.ram).w = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[2].ud[0] = 0x1d30000;
            r[5].ud[0] = 0x1d35c40;
            r[6] = {};
            if (call.callGuest(8, 0x12e4e0, 0x17ca38)) // MGRotTransPers2D
                return;
        L17ca38:
            r[18].ud[0] = sx(call.sp() + 0x44);
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[3].ud[0] = sx(r[2].uw[0] - 0x20);
            r[2].ud[0] = sx(word(call, call.sp() + 0x40));
            r[2].ud[0] = sx(r[2].uw[0] - 0xa);
            word(call, call.sp() + 0x50) = r[2].uw[0];
            word(call, call.sp() + 0x54) = r[3].uw[0];
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0x58) = r[2].uw[0];
            word(call, call.sp() + 0x5c) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29abf8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x17ca7c)) // CTextureManager::GetTexture
                return;
        L17ca7c:
            r[4].ud[0] = 0;
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + 0x50);
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x15bd00, 0x17ca98)) // set2DSprite
                return;
        L17ca98:
            r[3].ud[0] = 0x140;
            word(call, call.sp() + 0x40) = r[3].uw[0];
            r[3].ud[0] = 0xe0;
            word(call, r[18].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(w.nowFocusParts);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(w.drawPartsNameCount);
                if (r[3].ud[0] == 0)
                {
                    r[5].ud[0] = sx(w.partsNameNum);
                    if (sd(r[5].ud[0]) > 0)
                    {
                        r[3].ud[0] = 6;
                        r[4].ud[0] = 9;
                        r[17].ud[0] = 0x14;
                        r[16] = {};
                        r[2].ud[0] = sx(world().languageCode);
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[3].ud[0] = 0xc;
                            r[4].ud[0] = 0x12;
                            r[17].ud[0] = 0xa;
                        }
                        r[1].ud[0] = sd(r[5].ud[0]) < 7 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[16].ud[0] = sx(r[16].uw[0] + 0x30);
                            r[2].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        }
                        else
                        {
                            r[2].ud[0] = sx(r[4].uw[0] - r[5].uw[0]);
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        }
                        r[4] = {};
                        if (call.callGuest(8, 0x15bc10, 0x17cb38)) // setbilinear
                            return;
                    L17cb38:
                        r[4].ud[0] = sx(word(call, r[18].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] + 0xe);
                        r[5].ud[0] = sx(word(call, call.sp() + 0x40));
                        r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                        r[1].ud[0] = 0x1d20000;
                        editNameMes(call.ram).line0X = r[2].uw[0];
                        r[1].ud[0] = 0x1d20000;
                        editNameMes(call.ram).line0Y = r[3].uw[0];
                        word(call, call.sp() + 0x70) = 0;
                        word(call, call.sp() + 0x74) = r[16].uw[0];
                        r[3].ud[0] = 0xdc;
                        word(call, call.sp() + 0x78) = r[3].uw[0];
                        r[2].ud[0] = 0x30;
                        word(call, call.sp() + 0x7c) = r[2].uw[0];
                        word(call, call.sp() + 0x60) = r[5].uw[0];
                        word(call, call.sp() + 0x64) = r[4].uw[0];
                        word(call, call.sp() + 0x68) = r[3].uw[0];
                        word(call, call.sp() + 0x6c) = r[2].uw[0];
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = 0x29ac00;
                        r[6].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1312d0, 0x17cb9c)) // CTextureManager::GetTexture
                            return;
                    L17cb9c:
                        r[4].ud[0] = 0;
                        r[5] = r[2];
                        r[6].ud[0] = sx(call.sp() + 0x60);
                        r[7].ud[0] = sx(call.sp() + 0x70);
                        r[8].ud[0] = 0x60;
                        if (call.callGuest(8, 0x15c310, 0x17cbb8)) // set2DSprite
                            return;
                    }
                }
            }
        }
    L17cbb8:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x17c9b0, 0x17c9e8, 0x17ca14, 0x17ca38, 0x17ca7c, 0x17ca98, 0x17cb38, 0x17cb9c, 0x17cbb8);

    // void LoadScript(): the town's event and system event scripts loaded for the map.
    DC_ROUTINE(0x177800, "LoadScript__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x177848: goto L177848;
        case 0x177854: goto L177854;
        case 0x177860: goto L177860;
        case 0x177874: goto L177874;
        case 0x177888: goto L177888;
        case 0x177898: goto L177898;
        case 0x1778b0: goto L1778b0;
        case 0x1778d4: goto L1778d4;
        case 0x177904: goto L177904;
        case 0x177928: goto L177928;
        case 0x17794c: goto L17794c;
        case 0x177968: goto L177968;
        case 0x1779a0: goto L1779a0;
        case 0x1779c4: goto L1779c4;
        default: break;
        }
        call.open(0xc0, saves);
        r[1].ud[0] = 0x1d20000;
        edScriptBuffer(call.ram).used = 0;
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).base);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.edEventData = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a918;
        r[6].ud[0] = sx(world().languageCode);
        if (call.callGuest(8, 0x105058, 0x177848)) // sprintf
            return;
    L177848:
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1777d0, 0x177854)) // GetEditDataDir
            return;
    L177854:
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1777d0, 0x177860)) // GetEditDataDir
            return;
    L177860:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a920;
        if (call.callGuest(8, 0x1052f0, 0x177874)) // strcat
            return;
    L177874:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d1b4e0;
        if (call.callGuest(8, 0x1052f0, 0x177888)) // strcat
            return;
    L177888:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1052f0, 0x177898)) // strcat
            return;
    L177898:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(w.edEventData);
        r[6].ud[0] = sx(call.sp() + 0xbc);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x1778b0)) // LoadFile2
            return;
    L1778b0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x1278a0, 0x1778d4)) // CDataAlloc2_1_::Alloc
                return;
        L1778d4:
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edScriptBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edScriptBuffer(call.ram).base);
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0xbc);
            r[7] = {};
            if (call.callGuest(8, 0x13f3d0, 0x177904)) // LoadFile2
                return;
        L177904:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[5].ud[0] = sx(r[2].uw[0] + 0x1);
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b3a0;
                if (call.callGuest(8, 0x1278a0, 0x177928)) // CDataAlloc2_1_::Alloc
                    return;
            L177928:
            }
            else
            {
                r[16] = {};
            }
            r[4].ud[0] = sx(w.edEventData);
            r[5] = r[16];
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x196cf0, 0x17794c)) // EdSetEventScript
                return;
        L17794c:
        }
        else
        {
            w.edEventData = 0;
        }
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3a0;
        if (call.callGuest(8, 0x127980, 0x177968)) // CDataAlloc2_1_::Align64
            return;
    L177968:
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).base);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.edSystemEventData = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29a930;
        r[5].ud[0] = sx(w.edSystemEventData);
        r[6].ud[0] = sx(call.sp() + 0xbc);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x1779a0)) // LoadFile2
            return;
    L1779a0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x1278a0, 0x1779c4)) // CDataAlloc2_1_::Alloc
                return;
        L1779c4:
        }
        else
        {
            w.edSystemEventData = 0;
        }
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x177800, 0x177848, 0x177854, 0x177860, 0x177874, 0x177888, 0x177898, 0x1778b0, 0x1778d4, 0x177904,
               0x177928, 0x17794c, 0x177968, 0x1779a0, 0x1779c4);

    // int EdLoadFile(char *): a town file read into the read buffer.
    DC_ROUTINE(0x177610, "EdLoadFile__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17762c: goto L17762c;
        case 0x177654: goto L177654;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        if (call.callGuest(8, 0x13f6f0, 0x17762c)) // GetPackFile
            return;
    L17762c:
        if (r[2].ud[0] != 0)
        {
        }
        else
        {
            r[4] = r[16];
            r[5].ud[0] = sx(w.readBuffer);
            r[6] = {};
            r[7] = {};
            if (call.callGuest(8, 0x13f3d0, 0x177654)) // LoadFile2
                return;
        L177654:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L177670;
            }
            r[2].ud[0] = sx(w.readBuffer);
        }
    L177670:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x177610, 0x17762c, 0x177654);

    // void InitWorkBuffer(): the town's work buffers set up.
    DC_ROUTINE(0x177e20, "InitWorkBuffer__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(edNPCBuffer(call.ram).used);
        r[4].ud[0] = sx(r[5].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edNPCBuffer(call.ram).base);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edNPCBuffer(call.ram).size);
        r[5].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).base = r[4].uw[0];
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).size = r[5].uw[0];
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).used = 0;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 6));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[4].ud[0] = sx(r[3].uw[0] << 6);
        r[1].ud[0] = 0x1d20000;
        edWorkBuffer(call.ram).base = r[4].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] - 0x4);
        r[1].ud[0] = 0x1d20000;
        edWorkBuffer(call.ram).size = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        edWorkBuffer(call.ram).used = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[1].ud[0] = 0xffffffffffe80000ull;
        r[3].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edMenuBuffer(call.ram).base = r[3].uw[0];
        r[3].ud[0] = 0x30000;
        r[3].ud[0] = r[3].ud[0] | 0xa2e0;
        r[1].ud[0] = 0x1d20000;
        edMenuBuffer(call.ram).size = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        edMenuBuffer(call.ram).used = 0;
        return;
    }

    // CheckMotionTime(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x177690, "CheckMotionTime__Ffff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = bozo::fsub(call.ctx, f[12], f[13]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1776b8;
        }
        f[1] = f[1] ^ 0x80000000;
        goto L1776b8;
    L1776b8:
        r[2].ud[0] = 0x3fc00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1776e0;
        }
        r[2] = {};
        goto L177714;
    L1776e0:
        r[2].ud[0] = 1;
        {
            const bool c = bozo::ps2f::lt(f[14], f[12]);
            call.leaveCondition(c);
            if (!c)
                goto L1776f4;
        }
        r[2] = {};
    L1776f4:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            {
                const bool c = bozo::ps2f::lt(f[14], f[13]);
                call.leaveCondition(c);
                if (c)
                    goto L177710;
            }
            r[2] = {};
        }
    L177710:
        r[2].ud[0] = r[2].ud[0] & 0xff;
    L177714:
        return;
    }

    // PlayAmbient(float): it calls EdAmbientPlay.
    DC_ROUTINE(0x177720, "PlayAmbient__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177740: goto L177740;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(world().editMapList);
        r[3].ud[0] = sx(DC_FIELD(EditMapInfo, ambientOff, call.ram, r[3].uw[0]));
        if (r[3].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1715d0, 0x177740)) // EdAmbientPlay
                return;
        }
    L177740:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177720, 0x177740);

    // StopAllSound(): a leaf (no calls).
    DC_ROUTINE(0x177750, "StopAllSound__Fv", leaf, v0)
    {
        return;
    }

    // GetLanguageName(char *): it calls sprintf.
    DC_ROUTINE(0x177790, "GetLanguageName__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1777b4: goto L1777b4;
        default: break;
        }
        call.open(0x10, saves);
        r[6].ud[0] = sx(world().languageCode);
        if (sd(r[6].ud[0]) > 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a910;
            if (call.callGuest(8, 0x105058, 0x1777b4)) // sprintf
                return;
        L1777b4:
        }
        else
        {
            byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177790, 0x1777b4);

    // GetEditDataDir(char *): it calls strcpy.
    DC_ROUTINE(0x1777d0, "GetEditDataDir__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1777e8: goto L1777e8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d1b3e0;
        if (call.callGuest(8, 0x105568, 0x1777e8)) // strcpy
            return;
    L1777e8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1777d0, 0x1777e8);

    // cat_end(): a leaf (no calls).
    DC_ROUTINE(0x1797b0, "cat_end__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1797c0: goto L1797c0;
        default: break;
        }
        r[2] = {};
        r[4] = {};
        goto L1797c8;
    L1797c0:
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1797c8:
        r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1797c0))
                return;
            goto L1797c0;
        }
        return;
    }
    DC_RESUMES(0x1797b0, 0x1797c0);
}
