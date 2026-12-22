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
#include "dc/decomp/functions.h"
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
        f[1] = bozo::fadd(call.ctx, f[20], bozo::fmul(call.ctx, f[22], f[0]));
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
        f[1] = bozo::fsub(call.ctx, f[20], bozo::fmul(call.ctx, f[21], f[0]));
        f[0] = local(0x68);
        local(0x78) = bozo::fadd(call.ctx, f[0], f[1]);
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
        DC_FIELD(CMainChara, chara.clothWind, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[16] = {};
        goto villagersTest;
        for (;;)
        {
        villager:
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], 0x11b0);
            r[2].ud[0] = sx(w.edVillagers);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + 8));
            if (call.callGuest(8, r[25].uw[0], 0x17e090)) // the villager's Step
                return;
        villagerStepped:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        villagersTest:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17e070))
                return;
        }
        r[16] = {};
        goto animesTest;
        for (;;)
        {
        anime:
            r[2].ud[0] = sx(r[3].uw[0] + (r[16].uw[0] * 0x90));
            r[1].ud[0] = 0x1a260;
            r[17].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(ObjAnimeSeq, word88, call.ram, r[17].uw[0]));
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
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17e0ac))
                return;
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
        r[2].ud[0] = sx(DC_FIELD(CSaveData, daySpeed, call.ram, r[2].uw[0]));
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
            r[2].ud[0] = sx(w.editModeDayOn) != 0 ? 0 : 1;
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
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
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
        r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, world().editMapList));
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
                r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, world().editMapList));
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
        r[4].ud[0] = (r[2].ud[0] ^ 2) < 1 ? 1 : 0;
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
        for (;;)
        {
        frame:
            r[3].ud[0] = sx(w.edBuildParts + (static_cast<uint32_t>(w.editModeWindow) * 0x2a0));
            r[2].ud[0] = sx((r[16].uw[0] << 2) + r[3].uw[0]);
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
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17e490))
                return;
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
        for (;;)
        {
        timed:
            r[4].ud[0] = sx(w.editModeTimed);
            r[1].ud[0] = sx(world().editMapList + 0x20000u);
            r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4))) ? 1 : 0;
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
                    r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + 0x90));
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
                        DC_FIELD(CFrame, attr.drawFlags, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                }
            }
        timedNext:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
            w.editModeTimed = w.editModeTimed + 1;
            r[3].ud[0] = sx(w.editModeTimed);
        timedTest:
            r[3].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17e548))
                return;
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
            r[2].ud[0] = sx((r[17].uw[0] << 3) + r[17].uw[0]);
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
        r[3].ud[0] = sx(dataBuffer(call.ram).used << 4);
        r[18].ud[0] = sx(dataBuffer(call.ram).base + r[3].uw[0]);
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
        for (;;)
        {
        mesCopy:
            if (!pair())
                break;
            if (call.checkpoint(32, 0x180c74))
                return;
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
        for (;;)
        {
        sysCopy:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x180d34))
                return;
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
        for (;;)
        {
        tableCopy:
            if (!pair())
                break;
            if (call.checkpoint(32, 0x180e0c))
                return;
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
        r[3].ud[0] = sx(edNPCBuffer(call.ram).used << 4);
        r[19].ud[0] = sx(edNPCBuffer(call.ram).base + r[3].uw[0]);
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
        for (;;)
        {
        image:
            r[2].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
            r[4] = r[19];
            r[5].ud[0] = sx(r[2].uw[0] + 0x9e0);
            r[6] = {};
            if (call.callGuest(8, kGetPackFile, 0x181210)) // GetPackFile
                return;
        imageFile:
            r[4].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
            DC_MEMBER(EditLoadTextureFrame, packImages[0].name, call.ram, r[4].uw[0] + 0x100) = r[2].uw[0];
            r[3].ud[0] = sx(r[20].uw[0] + world().editMapList);
            DC_MEMBER(EditLoadTextureFrame, packImages[0].slot, call.ram, r[4].uw[0] + 0x104) = DC_MEMBER(EditMapInfo, images[0].value40, call.ram, r[3].uw[0] + 0xa20);
            r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, images[0].value44, call.ram, r[3].uw[0] + 0xa24));
            DC_MEMBER(EditLoadTextureFrame, packImages[0].value, call.ram, r[4].uw[0] + 0x108) = r[2].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        imageTest:
            entry(20, 3);
            r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x9e0}));
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1811f8))
                return;
        }
        r[2].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
        DC_MEMBER(EditLoadTextureFrame, packImages[0].name, call.ram, r[2].uw[0] + 0x100) = 0;
        DC_MEMBER(EditLoadTextureFrame, packImages[0].slot, call.ram, r[2].uw[0] + 0x104) = 0;
        DC_MEMBER(EditLoadTextureFrame, packImages[0].value, call.ram, r[2].uw[0] + 0x108) = 0;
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
            for (;;)
            {
            slot:
                r[3].ud[0] = sx(((((r[17].uw[0] << 2) + r[17].uw[0]) << 1) + r[17].uw[0]) << 3);
                r[2].ud[0] = 0x1d30000;
                r[2].ud[0] = sx(kAnimeData);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1670d0, 0x18130c)) // CTexAnimeData::Initialize
                    return;
            slotNext:
                r[17].ud[0] = sx(r[17].uw[0] + 1);
            slotTest:
                r[2].ud[0] = sd(r[17].ud[0]) < 64 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1812e4))
                    return;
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
            for (;;)
            {
            bufImage:
                r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[5].uw[0] + 0x9e0);
                r[3].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
                DC_MEMBER(EditLoadTextureFrame, bufferImages[0].name, call.ram, r[3].uw[0] + 0x540) = r[4].uw[0];
                DC_MEMBER(EditLoadTextureFrame, bufferImages[0].slot, call.ram, r[3].uw[0] + 0x544) = DC_MEMBER(EditMapInfo, images[0].value40, call.ram, r[5].uw[0] + 0xa20);
                r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, images[0].value44, call.ram, r[5].uw[0] + 0xa24));
                DC_MEMBER(EditLoadTextureFrame, bufferImages[0].value, call.ram, r[3].uw[0] + 0x548) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 1);
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            bufTest:
                entry(3, 4);
                r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[5].uw[0] + 0x9e0}));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x181364))
                    return;
            }
            r[3].ud[0] = sx((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + call.sp());
            DC_MEMBER(EditLoadTextureFrame, bufferImages[0].name, call.ram, r[3].uw[0] + 0x540) = r[5].uw[0] + 0x9e0;
            DC_MEMBER(EditLoadTextureFrame, bufferImages[0].slot, call.ram, r[3].uw[0] + 0x544) = DC_MEMBER(EditMapInfo, images[0].value40, call.ram, r[5].uw[0] + 0xa20);
            DC_MEMBER(EditLoadTextureFrame, bufferImages[0].value, call.ram, r[3].uw[0] + 0x548) = DC_MEMBER(EditMapInfo, images[0].value44, call.ram, r[5].uw[0] + 0xa24);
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
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>((r[2].uw[0] + r[3].uw[0]) - r[18].uw[0]) >> 4) + 0x10);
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
    DC_FUNCTION(0x17d010, "EdStartDrawDay__Fv", void, EdStartDrawDay, ())
    {
        World &w = world();
        w.edDayTimer = Float(5.0f).bits;
        w.edDayShown = 1;
    }

    // void EdInitDrawDay(): the day's banner hidden.
    DC_FUNCTION(0x17d030, "EdInitDrawDay__Fv", void, EdInitDrawDay, ())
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
    DC_FUNCTION(0x17d040, "DrawDay__Fv", void, DrawDay, ())
    {
        Frame<0x270> frame;
        World &w = world();
        if (!w.edDayShown)
            return;
        Float f = asFloat(w.edDayTimer) - asFloat(*Pointer<uint32_t>(0x2a1b20));
        w.edDayTimer = f.bits;
        if (f < 0.0f)
        {
            w.edDayTimer = 0;
            w.edDayShown = 0;
        }
        int n = CSaveData_GetDay(w.saveDataPtr) + 1;
        int n2 = EdGetTime(asFloat(w.editNowTime)) + 1;
        if (n2 >= 4)
            n2 = 0;
        Float edDayTimer = asFloat(w.edDayTimer);
        int fptosi2;
        if (edDayTimer <= 4.0f)
        {
            if (edDayTimer <= 1.0f)
                fptosi2 = fptosi(128.0f * edDayTimer);
            else
                fptosi2 = 128;
        }
        else
            fptosi2 = fptosi(128.0f * (5.0f - edDayTimer));
        int i = 1;
        *Pointer<uint32_t>(frame + 0xac) = n / 1000;
        *Pointer<uint32_t>(frame + 0xa8) = n % 1000 / 100;
        *Pointer<uint32_t>(frame + 0xa4) = n % 100 / 10;
        *Pointer<uint32_t>(frame + 0xa0) = n % 10;
        int i2 = 168;
        if (n >= 10)
        {
            i2 = 192;
            i = 2;
        }
        if (n >= 100)
        {
            i2 += 24;
            i++;
        }
        if (n >= 1000)
        {
            i2 += 24;
            i++;
        }
        int i3 = 320 - (i2 >> 1);
        setbilinear(0);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29ac08 /* "whatsday" */, -1);
        // The texture's strips (u, v, w, h each).
        *Pointer<uint32_t>(frame + 0xb0) = 48;
        *Pointer<uint32_t>(frame + 0xb4) = 88;
        int n3 = frame + 0xb8;
        *Pointer<uint32_t>(frame + 0xb8) = 48;
        int n4 = frame + 0xbc;
        *Pointer<uint32_t>(frame + 0xbc) = 24;
        *Pointer<uint32_t>(frame + 0xc0) = 100;
        *Pointer<uint32_t>(frame + 0xc4) = 64;
        int n5 = frame + 0xc8;
        *Pointer<uint32_t>(frame + 0xc8) = 16;
        *Pointer<uint32_t>(frame + 0xcc) = 24;
        *Pointer<uint32_t>(frame + 0xd0) = 0;
        *Pointer<uint32_t>(frame + 0xd4) = 64;
        *Pointer<uint32_t>(frame + 0xd8) = 24;
        *Pointer<uint32_t>(frame + 0xdc) = 24;
        *Pointer<uint32_t>(frame + 0xe0) = 0;
        *Pointer<uint32_t>(frame + 0xe4) = 88;
        *Pointer<uint32_t>(frame + 0xe8) = 48;
        *Pointer<uint32_t>(frame + 0xec) = 24;
        *Pointer<uint32_t>(frame + 0xf0) = 0;
        *Pointer<uint32_t>(frame + 0xf4) = 112;
        *Pointer<uint32_t>(frame + 0xf8) = 16;
        *Pointer<uint32_t>(frame + 0xfc) = 16;
        *Pointer<uint32_t>(frame + 0x100) = 16;
        *Pointer<uint32_t>(frame + 0x104) = 112;
        *Pointer<uint32_t>(frame + 0x108) = 16;
        *Pointer<uint32_t>(frame + 0x10c) = 16;
        *Pointer<uint32_t>(frame + 0x110) = 32;
        *Pointer<uint32_t>(frame + 0x114) = 112;
        int n6 = frame + 0x118;
        *Pointer<uint32_t>(frame + 0x118) = 16;
        *Pointer<uint32_t>(frame + 0x11c) = 16;
        *Pointer<uint32_t>(frame + 0x120) = 120;
        *Pointer<uint32_t>(frame + 0x124) = 98;
        *Pointer<uint32_t>(frame + 0x128) = 101;
        int n7 = frame + 0x12c;
        *Pointer<uint32_t>(frame + 0x12c) = 32;
        *Pointer<uint32_t>(frame + 0x130) = 221;
        *Pointer<uint32_t>(frame + 0x134) = 98;
        *Pointer<uint32_t>(frame + 0x138) = 34;
        *Pointer<uint32_t>(frame + 0x13c) = 32;
        for (uint32_t n8 = 320; n8 < 384; n8 += 4)
            *Pointer<uint32_t>(frame + 0 + n8) = 0;
        *Pointer<uint32_t>(frame + 0x140) = 120;
        *Pointer<uint32_t>(frame + 0x144) = 2;
        *Pointer<uint32_t>(frame + 0x148) = 80;
        *Pointer<uint32_t>(frame + 0x14c) = 32;
        *Pointer<uint32_t>(frame + 0x150) = 120;
        *Pointer<uint32_t>(frame + 0x154) = 34;
        *Pointer<uint32_t>(frame + 0x158) = 104;
        *Pointer<uint32_t>(frame + 0x15c) = 32;
        *Pointer<uint32_t>(frame + 0x160) = 120;
        *Pointer<uint32_t>(frame + 0x164) = 66;
        *Pointer<uint32_t>(frame + 0x168) = 56;
        *Pointer<uint32_t>(frame + 0x16c) = 32;
        *Pointer<uint32_t>(frame + 0x170) = 200;
        *Pointer<uint32_t>(frame + 0x174) = 66;
        *Pointer<uint32_t>(frame + 0x178) = 56;
        *Pointer<uint32_t>(frame + 0x17c) = 32;
        *Pointer<uint32_t>(frame + 0x18c) = 0;
        *Pointer<uint32_t>(frame + 0x188) = 0;
        *Pointer<uint32_t>(frame + 0x184) = 0;
        *Pointer<uint32_t>(frame + 0x180) = 0;
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>((n2 << 4) + (frame + 0) + 320);
        // The digits' strip.
        *Pointer<uint32_t>(frame + 0x190) = 0;
        *Pointer<uint32_t>(frame + 0x194) = 0;
        *Pointer<uint32_t>(frame + 0x198) = 24;
        *Pointer<uint32_t>(frame + 0x19c) = 32;
        *Pointer<uint32_t>(frame + 0x1ac) = 0;
        int n9 = frame + 0x1a8;
        *Pointer<uint32_t>(frame + 0x1a8) = 0;
        *Pointer<uint32_t>(frame + 0x1a4) = 0;
        *Pointer<uint32_t>(frame + 0x1a0) = 0;
        if (!texture2)
            return;
        int languageCode = w.languageCode;
        if (languageCode != 1)
        {
            if (!languageCode)
            {
                // "DAY", then the digits.
                uint32_t n10 = *Pointer<uint32_t>(n3);
                uint32_t n11 = *Pointer<uint32_t>(n4);
                *Pointer<uint32_t>(frame + 0x1b0) = i3;
                *Pointer<uint32_t>(frame + 0x1b4) = 212;
                *Pointer<uint32_t>(frame + 0x1b8) = n10;
                *Pointer<uint32_t>(frame + 0x1bc) = n11;
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x1b0, frame + 0xb0, fptosi2 & 255);
                i3 += 48;
            }
        }
        else
        {
            int n12 = *Pointer<uint32_t>(frame + 0x128);
            i2 = *Pointer<uint32_t>(frame + 0x188) + (*Pointer<uint32_t>(frame + 0x138) + (n12 + ((i - 1) << 5)) + 72);
            int n13 = 320 - (i2 >> 1);
            uint32_t n14 = *Pointer<uint32_t>(n7);
            *Pointer<uint32_t>(frame + 0x1c0) = n13;
            *Pointer<uint32_t>(frame + 0x1c4) = 212;
            *Pointer<uint32_t>(frame + 0x1c8) = n12;
            *Pointer<uint32_t>(frame + 0x1cc) = n14;
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1c0, frame + 0x120, fptosi2 & 255);
            int n15 = n13 + (*Pointer<uint32_t>(frame + 0x128) + 12);
            *Pointer<uint32_t>(frame + 0x1d0) = n15;
            *Pointer<uint32_t>(frame + 0x1d4) = 212;
            *Pointer<uint32_t>(frame + 0x1d8) = *Pointer<uint32_t>(frame + 0x138);
            *Pointer<uint32_t>(frame + 0x1dc) = *Pointer<uint32_t>(frame + 0x13c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1d0, frame + 0x130, fptosi2 & 255);
            i3 = n15 + (*Pointer<uint32_t>(frame + 0x138) + 12);
        }
        while (turn(i > 0))
        {
            *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(frame + 0x190);
            int n16 = *Pointer<uint32_t>((i << 2) + (frame + 0) + 156);
            *Pointer<uint32_t>(frame + 0x1a0) += *Pointer<uint32_t>(n9) * (n16 % 5);
            *Pointer<uint32_t>(frame + 0x1a4) += *Pointer<uint32_t>(frame + 0x1ac) * (n16 / 5);
            uint32_t n17 = *Pointer<uint32_t>(n9);
            *Pointer<uint32_t>(frame + 0x1e0) = i3;
            *Pointer<uint32_t>(frame + 0x1e4) = 210;
            *Pointer<uint32_t>(frame + 0x1e8) = n17;
            *Pointer<uint32_t>(frame + 0x1ec) = *Pointer<uint32_t>(frame + 0x1ac);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1e0, frame + 0x1a0, fptosi2 & 255);
            i3 += int(*Pointer<uint32_t>(n9));
            i--;
        }
        int languageCode2 = w.languageCode;
        if (languageCode2 != 1)
        {
            if (!languageCode2)
            {
                *Pointer<uint32_t>(frame + 0x1f0) = i3;
                *Pointer<uint32_t>(frame + 0x1f4) = 212;
                *Pointer<uint32_t>(frame + 0x1f8) = *Pointer<uint32_t>(frame + 0xe8);
                *Pointer<uint32_t>(frame + 0x1fc) = *Pointer<uint32_t>(frame + 0xec);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x1f0, frame + 0xe0, fptosi2 & 255);
                int n18 = i3 + *Pointer<uint32_t>(frame + 0xe8);
                uint32_t n19 = *Pointer<uint32_t>(n5);
                *Pointer<uint32_t>(frame + 0x200) = n18;
                *Pointer<uint32_t>(frame + 0x204) = 212;
                *Pointer<uint32_t>(frame + 0x208) = n19;
                *Pointer<uint32_t>(frame + 0x20c) = *Pointer<uint32_t>(frame + 0xcc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x200, frame + 0xc0, fptosi2 & 255);
                int n20 = n18 + *Pointer<uint32_t>(n5);
                *Pointer<uint32_t>(frame + 0xd0) += ((n2 << 1) + n2) << 3;
                *Pointer<uint32_t>(frame + 0x210) = n20;
                *Pointer<uint32_t>(frame + 0x214) = 212;
                *Pointer<uint32_t>(frame + 0x218) = *Pointer<uint32_t>(frame + 0xd8);
                *Pointer<uint32_t>(frame + 0x21c) = *Pointer<uint32_t>(frame + 0xdc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x210, frame + 0xd0, fptosi2 & 255);
            }
        }
        else
        {
            uint32_t n21 = *Pointer<uint32_t>(n5);
            *Pointer<uint32_t>(frame + 0x220) = i3;
            *Pointer<uint32_t>(frame + 0x224) = 212;
            *Pointer<uint32_t>(frame + 0x228) = n21;
            *Pointer<uint32_t>(frame + 0x22c) = *Pointer<uint32_t>(frame + 0xcc);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x220, frame + 0xc0, fptosi2 & 255);
            *Pointer<uint32_t>(frame + 0x230) = i3 + *Pointer<uint32_t>(n5);
            *Pointer<uint32_t>(frame + 0x234) = 212;
            *Pointer<uint32_t>(frame + 0x238) = *Pointer<uint32_t>(frame + 0x188);
            *Pointer<uint32_t>(frame + 0x23c) = *Pointer<uint32_t>(frame + 0x18c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x230, frame + 0x180, fptosi2 & 255);
        }
        // The second line: the bar's start, its middle repeated to the first line's width, its end.
        int n22 = 316 - (i2 >> 1);
        *Pointer<uint32_t>(frame + 0x240) = n22;
        *Pointer<uint32_t>(frame + 0x244) = 236;
        *Pointer<uint32_t>(frame + 0x248) = *Pointer<uint32_t>(frame + 0xf8);
        *Pointer<uint32_t>(frame + 0x24c) = *Pointer<uint32_t>(frame + 0xfc);
        set2DSprite3(GetVif1Packet(), texture2, frame + 0x240, frame + 0xf0, fptosi2 & 255);
        int n23 = *Pointer<uint32_t>(frame + 0xf8);
        int i4 = n23;
        int i5 = n22 + n23;
        int i6 = i2 - *Pointer<uint32_t>(n6);
        int n24;
        for (;;)
        {
            n24 = *Pointer<uint32_t>(n6);
            if (i4 >= i2 - n24)
                break;
            loopTurned();
            *Pointer<uint32_t>(frame + 0x250) = i5;
            *Pointer<uint32_t>(frame + 0x254) = 236;
            *Pointer<uint32_t>(frame + 0x258) = *Pointer<uint32_t>(frame + 0x108);
            *Pointer<uint32_t>(frame + 0x25c) = *Pointer<uint32_t>(frame + 0x10c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x250, frame + 0x100, fptosi2 & 255);
            int n25 = *Pointer<uint32_t>(frame + 0x108);
            i5 += n25;
            i6 -= n25;
            i4 += n25;
        }
        *Pointer<uint32_t>(frame + 0x110) += n24 - i6;
        *Pointer<uint32_t>(n6) = i6;
        uint32_t n26 = *Pointer<uint32_t>(n6);
        *Pointer<uint32_t>(frame + 0x260) = i5;
        *Pointer<uint32_t>(frame + 0x264) = 236;
        *Pointer<uint32_t>(frame + 0x268) = n26;
        *Pointer<uint32_t>(frame + 0x26c) = *Pointer<uint32_t>(frame + 0x11c);
        set2DSprite3(GetVif1Packet(), texture2, frame + 0x260, frame + 0x110, fptosi2 & 255);
    }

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
            r[2].ud[0] = sx((static_cast<uint32_t>(w.editCursorZoom) << 2) + call.sp());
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
            f[1] = bozo::fmul(call.ctx, gpWord(call, kAngleStep), bozo::ps2f::fromInt(world().edAngle));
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
            f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, kHalf));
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
                r[2].ud[0] = sx((r[19].uw[0] << 2) + r[3].uw[0]);
                r[16].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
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
            f[22] = bozo::fmul(call.ctx, bozo::fmul(call.ctx, f[1], f[22]), f[2]);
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
            f[1] = bozo::fdiv(call.ctx, f[0], r[2].uw[0]);
            f[0] = local(0xb0);
            local(0x90) = bozo::fadd(call.ctx, f[0], f[1]);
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
        f[12] = DC_ELEMENT(MoveEditCursorFrame, zoomDistances, call.ram, r[3].uw[0] + 0xe0);
        if (call.callGuest(8, 0x124b70, 0x180468)) // CCameraFollow::SetDistance
            return;
    distanced:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.editCursorZoom) << 2);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        camera();
        f[12] = DC_ELEMENT(MoveEditCursorFrame, zoomHeights, call.ram, r[3].uw[0] + 0xf0);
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
            f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, kHalf));
            local(0x100) = f[0];
        }
        f[12] = zoomed(0x100);
        r[4].ud[0] = sx(gpWord(call, kCursor));
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x127f50, 0x18051c)) // CFrame::SetScale
            return;
    scaled:
        r[2].ud[0] = sd(sx(static_cast<uint32_t>(w.editCursorZoom))) < 2 ? 1 : 0;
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
                        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[2].uw[0]));
                        if (sd(r[3].ud[0]) <= 0)
                            goto moveMode;
                        r[2].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]));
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
                    f[1] = bozo::fmul(call.ctx, gpWord(call, kAngleStep), bozo::ps2f::fromInt(r[3].uw[0]));
                    r[2].ud[0] = 0x40000000;
                    f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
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
            editNameMes(call.ram).textVars[0] = r[2].uw[0];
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
        world().drawPartsNameCount = r[2].uw[0] - 1;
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
    DC_FUNCTION(0x17f2c0, "MoveCamera__FP13CCameraFollow", void, MoveCamera, (int camera))
    {
        Float rXf = CGamePad_GetRXf(0x1cbc540);
        CCameraFollow_AddHeight(camera, -CGamePad_GetRYf(0x1cbc540));
        if (!world().edDebugCamera && CCameraFollow_GetHeight(camera) > 30.0f)
            CCameraFollow_SetHeight(camera, 30.0f);
        CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a19e0)) * -rXf);
        if (0.0f != rXf)
            return;
        if (CGamePad_On(0x1cbc540, 8))
            CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1a28)));
        if (!CGamePad_On(0x1cbc540, 4))
            return;
        CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1968)));
    }

    // void MoveChara(): the town's frame: the event lock, the main character moved (MoveCharacter) or the debug
    // camera, the follow camera, the villagers.
    DC_FUNCTION(0x17f460, "MoveChara__Fv", void, MoveChara, ())
    {
        Frame<0x100> frame;
        World &w = world();
        edMoveCharaInfo().scale = w.editNowTime;
        edMoveCharaInfo().camera = 0x1d34540;
        CCameraFollow_FollowOff(0x1d35440);
        edMoveCharaInfo().viewCamera = 0x1d35440;
        edMoveCharaInfo().eventLock = w.edEventLock;
        edMoveCharaInfo().chara = w.edChara;
        edMoveCharaInfo().inside = 0;
        edMoveCharaInfo().ground = w.editGround;
        Pointer<EditMapInfo> editMapList(w.editMapList);
        edMoveCharaInfo().eventPoints = editMapList.address + 0x23260;
        edMoveCharaInfo().eventPointsNum = editMapList->eventPointCount;
        edMoveCharaInfo().modeFlag = uint32_t(w.gameMode ^ 16) < 1;
        EdMoveChara();
        int systemEvent = edMoveCharaInfo().systemEvent;
        if (systemEvent > 0)
            RunSystemEvent(systemEvent, 0x1d34540);
        else
        {
            int event = edMoveCharaInfo().event;
            if (event > 0)
                RunEvent(event, 0x1d34540);
            else if (edMoveCharaInfo().eventHit)
            {
                if (Pointer<EdEventParam>(0x1d196a0)->kind == 1)
                {
                    if (!at_105420(edMoveCharaInfo().eventParam.point + 48, 0x29ac80))
                        RunEvent(130, 0x1d34540);
                    else if (EdPadDown(64, 1) && !EdCheckViewMode() && !w.edEventLock)
                    {
                        Pointer<EdEventPoint> point(Pointer<EdEventParam>(0x1d196a0)->point);
                        if (int(point->value24) > 0)
                        {
                            int edInitGotoInterior = EdInitGotoInterior(0x1d3d1d0, 0x1d196a0);
                            RunEvent(edInitGotoInterior, w.talkCamera);
                        }
                        else
                            GotoInterior(point.address + 48, Pointer<EdEventParam>(0x1d196a0)->partsObject, point->side, 0x1d196a0, -1);
                    }
                }
            }
            else
            {
                if (w.edFrames >= 61)
                {
                    Pointer<CMainChara> edChara(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->getPositionPtr, int(edChara.address), int(frame + 0x30));
                    Pointer<CMapParts> parts(CEditGround_GetParts(w.editGround, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, frame + 0x34)), asFloat(Member(FVector, z, frame + 0x38))));
                    if (parts)
                    {
                        int partsNo = parts->partsNo;
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo));
                        if (partsInfo && partsInfo->atla14 == 2 && !(partsInfo->flags & 1) && CEditPartsInfo_CheckComplete(0x1d19bf0, partsNo))
                            FadeOutToEvent(partsNo + 200, 0);
                    }
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    Pointer<CMainChara> edChara2(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->getPositionPtr, int(edChara2.address), int(frame + 0x30));
                    int n = frame + 0x34;
                    Pointer<CMapParts> parts2(CEditGround_GetParts(w.editGround, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, frame + 0x38))));
                    if (parts2)
                    {
                        CMapParts_GetPosition(parts2, frame + 0x50);
                        callAt<void>(Pointer<CObjectFrameVtbl>(parts2->vtable)->getRotationPtr, int(parts2.address), int(frame + 0x40));
                        sceVu0UnitMatrix(frame + 0x60);
                        int n2 = frame + 0x44;
                        int n3 = frame + 0x60;
                        sceVu0RotMatrixY(n3, n3, asFloat(*Pointer<uint32_t>(n2)));
                        sceVu0CopyVector(frame + 0x90, frame + 0x50);
                        Member(FMatrix, m33, frame + 0x9c) = Float(1.0f).bits;
                        sceVu0InversMatrix(frame + 0xa0, frame + 0x60);
                        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
                        int n4 = frame + 0x30;
                        sceVu0ApplyMatrix(n4, frame + 0xa0, n4);
                        Pointer<CMainChara> edChara3(w.edChara);
                        callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->getRotationPtr, int(edChara3.address), int(frame + 0x30), n4);
                        Float f = asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(n2));
                        Member(FVector, y, uint32_t(n)) = f.bits;
                        if (f > asFloat(*Pointer<uint32_t>(0x2a1918)))
                            Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(0x2a1aa0))).bits;
                        Float y = asFloat(Member(FVector, y, uint32_t(n)));
                        if (y < asFloat(*Pointer<uint32_t>(0x2a1b24)))
                            Member(FVector, y, uint32_t(n)) = (y + asFloat(*Pointer<uint32_t>(0x2a1b28))).bits;
                    }
                    else
                    {
                        Pointer<CMainChara> edChara4(w.edChara);
                        callAt<void>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->getRotationPtr, int(edChara4.address), int(frame + 0x30));
                    }
                }
            }
        }
        Float motionTimeA = asFloat(edMoveCharaInfo().motionTimeA);
        Float motionTimeB = asFloat(edMoveCharaInfo().motionTimeB);
        if (CheckMotionTime(motionTimeA, motionTimeB, 74.0f))
        {
            Pointer<CMainChara> edChara5(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara5->chara.vtable)->getPositionPtr, int(edChara5.address), int(frame + 0xe0), Float(motionTimeA), Float(motionTimeB), Float(74.0f));
            CRunEffect_Set(0x1d34460, frame + 0xe0);
        }
        Float motionTimeA2 = asFloat(edMoveCharaInfo().motionTimeA);
        Float motionTimeB2 = asFloat(edMoveCharaInfo().motionTimeB);
        if (CheckMotionTime(motionTimeA2, motionTimeB2, 84.0f))
        {
            Pointer<CMainChara> edChara6(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara6->chara.vtable)->getPositionPtr, int(edChara6.address), int(frame + 0xf0), Float(motionTimeA2), Float(motionTimeB2), Float(84.0f));
            CRunEffect_Set(0x1d34460, frame + 0xf0);
        }
        if (w.gameMode != 1)
            return;
        if (w.mapNo < 10)
        {
            EdMoveVillager(0x1d329d0);
            return;
        }
        EdMoveVillagerSubMap(0x1d329d0);
    }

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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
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
            w.edViewLast = 0xffffffff;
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
                f[12] = 0x44480000;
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
            f[12] = 0x44480000;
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
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.chara = world().edChara;
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word0C = world().editGround;
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word18 = world().talkCamera;
        r[1].ud[0] = 0x1d20000;
        world().edExchangeInfo.word10 = w.edIbox0Model;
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
        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
        DC_MEMBER(CEditGround, focusPart, call.ram, r[1].uw[0] + 0x5f14) = r[2].uw[0];
        r[4].ud[0] = sx(w.saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x179998)) // CSaveData::GetConfigData
            return;
    L179998:
        r[2].ud[0] = sx(DC_FIELD(CSaveData, messageSpeed, call.ram, r[2].uw[0]));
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
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3a0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3a4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3a8) = 0x2800;
                r[2].ud[0] = 0xe00;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3ac) = r[2].uw[0];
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
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3b0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3b4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3b8) = 0x2800;
                r[2].ud[0] = 0xe00;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3bc) = r[2].uw[0];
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
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x179bbc))
                    return;
            L179bbc:
                r[1].ud[0] = 0x1d30000;
                f[0] = gpWord(call, -0x7ed8);
                f[13] = bozo::fadd(call.ctx, fixCharaRot(call.ram).y, f[0]);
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
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x30));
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
                f[1] = 0x41600000;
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
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x94));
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
                world().gameMode = 1;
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
                for (;;)
                {
                L179e40:
                    r[5].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(word(call, gpWord(call, -0x6f20) + r[5].uw[0]));
                    r[2].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(0x1d3b850u + r[5].uw[0]);
                    DC_ELEMENT(EdMapListNames, names, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L179e64:
                    r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x179e40))
                        return;
                }
                r[16] = {};
                goto L179e80;
                for (;;)
                {
                L179e7c:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L179e80:
                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                    r[2].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(0x1d3b850u + r[3].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, DC_ELEMENT(EdMapListNames, names, call.ram, r[2].uw[0]))));
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x179e7c))
                        return;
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
                r[2].ud[0] = sd(sx(w.edMapListCursor)) < sd(r[16].ud[0]) ? 1 : 0;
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
                for (;;)
                {
                L179f70:
                    r[1].ud[0] = 0x1d30000;
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = sx(0x1d32f70u + debugFont(call.ram).textLen);
                    r[2].ud[0] = (r[16].ud[0] ^ sx(w.edMapListCursor)) < 0x1 ? 1 : 0;
                    r[6].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                    r[2].ud[0] = 0x1d40000;
                    r[3].ud[0] = sx(0x1d3b850u + (r[16].uw[0] << 2));
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29aad8;
                    r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x3e8));
                    r[7].ud[0] = sx(DC_ELEMENT(EdMapListNames, names, call.ram, r[3].uw[0]));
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
                    r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(r[2].uw[0] + 0xe)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x179f70))
                        return;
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
                    r[3].ud[0] = sx(0x1d3b850u + r[4].uw[0]);
                    r[4] = r[2];
                    r[5].ud[0] = sx(DC_ELEMENT(EdMapListNames, names, call.ram, r[3].uw[0]));
                    if (call.callGuest(8, 0x184eb0, 0x17a088)) // EdMapJump
                        return;
                L17a088:
                    r[2].ud[0] = 0xc;
                    world().gameMode = r[2].uw[0];
                    for (;;)
                    {
                    L17a090:
                        if (call.callGuest(8, 0x13ee30, 0x17a098)) // ReadBGSync
                            return;
                    L17a098:
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x17a090))
                            return;
                    }
                    r[2].ud[0] = sx(w.edMapListCursor);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x1d40000;
                    r[3].ud[0] = sx(0x1d3b850u + r[3].uw[0]);
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35980;
                    r[5].ud[0] = sx(DC_ELEMENT(EdMapListNames, names, call.ram, r[3].uw[0]));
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
                r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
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
                    r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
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
                        r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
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
                            r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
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
                            r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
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
                            r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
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
                                    r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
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
                                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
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
                                        w.edBgmFade = static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1);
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
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3c0) = 0;
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3c4) = 0;
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3c8) = 0x2800;
                                        r[2].ud[0] = 0xe00;
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3cc) = r[2].uw[0];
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
                                        for (;;)
                                        {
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
                                            if (r[2].ud[0] == 0)
                                                break;
                                            if (call.checkpoint(32, 0x17a5e4))
                                                return;
                                        }
                                        r[2].ud[0] = 0x1c70000;
                                        r[4].ud[0] = 0x1c75870;
                                        if (call.callGuest(8, 0x1337f0, 0x17a618)) // CTextureManager::CleanUpBuffer
                                            return;
                                        for (;;)
                                        {
                                        L17a618:
                                            if (call.callGuest(8, 0x13ee30, 0x17a620)) // ReadBGSync
                                                return;
                                        L17a620:
                                            if (r[2].ud[0] == 0)
                                                break;
                                            if (call.checkpoint(32, 0x17a618))
                                                return;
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
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3d0) = 0;
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3d4) = 0;
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3d8) = 0x2800;
                                        r[2].ud[0] = 0xe00;
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3dc) = r[2].uw[0];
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
                                            world().gameMode = 4;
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
                                                    edEventInfo(call.ram).iArgs[0] = r[2].uw[0];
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
                                                for (;;)
                                                {
                                                L17a82c:
                                                    r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                                                    r[17].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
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
                                                        r[2].ud[0] = sx(0x1d26ffcu + r[17].uw[0]);
                                                        DC_MEMBER(CNPCharacter, on, call.ram, r[2].uw[0]) = 0;
                                                    }
                                                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                                L17a888:
                                                    r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                                    if (r[2].ud[0] == 0)
                                                        break;
                                                    if (call.checkpoint(32, 0x17a82c))
                                                        return;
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
                                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x68));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a908))
                                                    return;
                                            L17a908:
                                                DC_MEMBER(FVector3, y, call.ram, r[2].uw[0] + 0x4) = f[20];
                                                r[3].ud[0] = sx(world().edChara);
                                                DC_FIELD(CMainChara, chara.motionNo, call.ram, r[3].uw[0]) = 0;
                                                DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[3].uw[0]) = 0;
                                                r[2].ud[0] = 0xffffffffbf800000ull;
                                                DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                                                r[4].ud[0] = sx(world().edChara);
                                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x8));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a934))
                                                    return;
                                            L17a934:
                                                r[4].ud[0] = sx(world().edChara);
                                                r[5] = {};
                                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x94));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a94c))
                                                    return;
                                            L17a94c:
                                                r[4].ud[0] = sx(world().edChara);
                                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x90));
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
                                                r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
                                                if (call.callGuest(8, r[25].uw[0], 0x17a98c))
                                                    return;
                                            L17a98c:
                                                r[2].ud[0] = sx(w.edLoadFrames);
                                                if (sd(r[2].ud[0]) < 0)
                                                {
                                                    for (;;)
                                                    {
                                                    L17a998:
                                                        if (call.callGuest(8, 0x13ee30, 0x17a9a0)) // ReadBGSync
                                                            return;
                                                    L17a9a0:
                                                        if (r[2].ud[0] == 0)
                                                            break;
                                                        if (call.checkpoint(32, 0x17a998))
                                                            return;
                                                    }
                                                    r[16].ud[0] = 0x36;
                                                    goto L17a9cc;
                                                    for (;;)
                                                    {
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
                                                        if (r[2].ud[0] == 0)
                                                            break;
                                                        if (call.checkpoint(32, 0x17a9b4))
                                                            return;
                                                    }
                                                    r[2].ud[0] = 0x1c70000;
                                                    r[4].ud[0] = 0x1c75870;
                                                    if (call.callGuest(8, 0x1337f0, 0x17a9e8)) // CTextureManager::CleanUpBuffer
                                                        return;
                                                L17a9e8:
                                                    r[16] = {};
                                                    goto L17aa44;
                                                    for (;;)
                                                    {
                                                    L17a9f4:
                                                        r[4] = r[16];
                                                        if (call.callGuest(8, 0x13ec60, 0x17aa00)) // GetReadBGFile
                                                            return;
                                                    L17aa00:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]));
                                                            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                                                            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                                                            r[2].ud[0] = 0x1d20000;
                                                            r[6].ud[0] = sx(0x1d25b90u + r[3].uw[0]);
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
                                                        if (r[2].ud[0] == 0)
                                                            break;
                                                        if (call.checkpoint(32, 0x17a9f4))
                                                            return;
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
                r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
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
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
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
                            w.edViewTimer = 0x1e;
                            world().gameMode = 4;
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
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x17ad5c))
                                return;
                        L17ad5c:
                            w.edAngle = 0;
                            w.edAngleWas = 0;
                            w.edAngleNow = 0;
                            r[4].ud[0] = sx(world().edChara);
                            r[5].ud[0] = sx(call.sp() + 0x130);
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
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
                                w.edViewTimer = 0x1e;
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
                                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x14));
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
                                        r[2].ud[0] = sx(DC_FIELD(SaveGround, requestEvent, call.ram, r[2].uw[0]));
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[4] = {};
                                            goto L17af44;
                                            for (;;)
                                            {
                                            L17af20:
                                                r[3].ud[0] = sx(r[4].uw[0] << 2);
                                                r[2].ud[0] = 0x1d20000;
                                                r[2].ud[0] = sx(0x1d19bf4u + r[3].uw[0]);
                                                r[2].ud[0] = sx(DC_ELEMENT(EditPartsInfo, requests, call.ram, r[2].uw[0]));
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                                }
                                                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                            L17af44:
                                                r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                    break;
                                                if (call.checkpoint(32, 0x17af20))
                                                    return;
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
                                            r[2].ud[0] = sx(editPartsInfo(call.ram).requests[16]);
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
                f[12] = 0x41200000;
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34840;
                if (call.callGuest(8, 0x124650, 0x17affc)) // CCamera::SetSpeed
                    return;
            L17affc:
            }
            else
            {
                f[12] = 0x41000000;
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
            w.edViewTimer = r[2].uw[0] - 0x1;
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
                        f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
                        f[1] = bozo::ps2f::fromInt(0x226u);
                        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x170) = bozo::fsub(call.ctx, f[2], f[1]);
                        f[3] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144);
                        DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x174) = bozo::fsub(call.ctx, f[3], f[1]);
                        f[4] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148);
                        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x178) = bozo::fsub(call.ctx, f[4], f[1]);
                        r[2].ud[0] = 0x3f800000;
                        DC_MEMBER(BoxCorners, minW, call.ram, call.sp() + 0x17c) = r[2].uw[0];
                        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x160) = bozo::fadd(call.ctx, f[1], f[2]);
                        DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x164) = bozo::fadd(call.ctx, f[1], f[3]);
                        f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x168) = f[0];
                        DC_MEMBER(BoxCorners, maxW, call.ram, call.sp() + 0x16c) = r[2].uw[0];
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
                        for (;;)
                        {
                        L17b2c4:
                            r[6].ud[0] = sx(((r[5].uw[0] << 2) + call.sp()) + 0x180);
                            r[4].ud[0] = sx(word(call, word(call, r[6].uw[0]) + 0x118));
                            r[3].ud[0] = 2;
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                r[1].ud[0] = sx(world().editGround + 0x20000u);
                                r[3].ud[0] = sx(DC_MEMBER(CEditGround, waterOff, call.ram, r[1].uw[0] + 0x95c));
                                if (r[3].ud[0] != 0)
                                {
                                    word(call, r[6].uw[0]) = 0;
                                }
                            }
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                        L17b304:
                            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[3].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x17b2c4))
                                return;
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
            w.edEventClearDelay = r[2].uw[0] - 0x1;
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
                        world().gameMode = 0xe;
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
                        world().gameMode = 2;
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
            w.edExitDelay = r[3].uw[0] - 0x1;
            r[2].ud[0] = sx(w.edExitDelay);
            if (sd(r[2].ud[0]) < 0)
            {
                w.edExitDelay = 0;
            }
            if (call.callGuest(8, 0x159350, 0x17b744)) // SndStep
                return;
        L17b744:
            r[2].ud[0] = sx(w.edFrames);
            w.edFrames = r[2].uw[0] + 0x1;
            r[2].ud[0] = sx(w.edFramesSinceJump);
            w.edFramesSinceJump = r[2].uw[0] + 0x1;
            r[2].ud[0] = sx(world().soundOffCount);
            world().soundOffCount = r[2].uw[0] - 0x1;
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
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
    DC_FUNCTION(0x17dd10, "MainMode__Fv", void, MainMode, ())
    {
        world().edChara = 0x1d331c0;
        MoveChara();
    }

    // void TalkMode(): the town's talk mode: the talk camera, the villager's message, the menu asked for.
    DC_FUNCTION(0x17e770, "TalkMode__Fv", void, TalkMode, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(0x2a292c);
        if (n < 0 || n >= 10)
        {
            w.gameMode = 1;
            return;
        }
        Pointer<CMainChara> edChara(w.edChara);
        edChara->chara.motionNo = 0;
        edChara->chara.motionFlags = 0;
        edChara->chara.motionOverride = Float(-1.0f).bits;
        Pointer<FVector3>(frame + 0x30)->x = 0;
        Member(FVector3, y, frame + 0x34) = 0;
        Member(FVector3, z, frame + 0x38) = 0;
        Pointer<CMainChara> edChara2(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->setVelocity, int(edChara2.address), int(frame + 0x30));
        Pointer<CMainChara> edChara3(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->step, int(edChara3.address));
        Pointer<CMainChara> edChara4(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->shadowStep, int(edChara4.address));
        Pointer<CMainChara> edChara5(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara5->chara.vtable)->clothStep, int(edChara5.address), 0);
        for (int i = 0; turn(i < 10); i++)
        {
            int n2 = (i << 5) + i;
            int n3 = (n2 + (n2 << 2)) << 5;
            Member(CNPCharacter, fadeStepOnce, uint32_t(n3 + 0x1d27018)) = 128;
            Member(CNPCharacter, shown, uint32_t(n3 + 0x1d27004)) = 0;
        }
        int edTalkMode = EdTalkMode(w.edChara, 0x1d34e40, 0, frame + 0x4c);
        if (!edTalkMode)
        {
            int i2 = 0;
            for (;;)
            {
                if (i2 >= 10)
                    return;
                loopTurned();
                int n4 = (i2 << 5) + i2;
                int n5 = ((n4 + (n4 << 2)) << 5) + 0x1d25b90;
                CNPCharacter_Step(n5);
                CCharacter_ClothStep(n5, 0);
                i2++;
            }
        }
        if (edTalkMode == 2)
            w.gotoMenu = 3;
        if (edTalkMode == 3)
            w.gotoMenu = 4;
        if (edTalkMode == 4)
        {
            int n6 = *Pointer<uint32_t>(frame + 0x4c);
            if (n6 > 0)
                RunEvent(n6, w.talkCamera);
        }
        w.gameMode = 1;
        w.talkCamera = 0x1d34540;
    }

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
                r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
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
            w.gameMode = 1;
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).resetCamera);
            if (sd(r[3].ud[0]) > 0)
            {
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x17ea78))
                    return;
            L17ea78:
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x17ea90))
                    return;
            L17ea90:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124b00, 0x17eaa0)) // CCamera::FollowOn
                    return;
            L17eaa0:
                f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44);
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
                f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34), DC_FIELD(CMainChara, chara.shopTalkScale, call.ram, world().edChara));
                f[0] = 0x40400000;
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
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
                f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
                r[16].ud[0] = sx(call.sp() + 0x44);
                f[0] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                if (call.callGuest(8, 0x124bb0, 0x17ebf0)) // CCamera::SetHeight
                    return;
            L17ebf0:
                r[17].ud[0] = sx(call.sp() + 0x48);
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
                if (call.callGuest(8, 0x124ae0, 0x17ec10)) // CCameraFollow::SetFollow
                    return;
            L17ec10:
                f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
                f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x111240, 0x17ec24)) // fptodp
                    return;
            L17ec24:
                r[16] = r[2];
                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
                f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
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
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c) = r[3].uw[0];
        }
    L17ecc4:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x17e970, 0x17e994, 0x17e9c8, 0x17e9f8, 0x17ecc4, 0x17ea48, 0x17ea08, 0x17ea28, 0x17ea18, 0x17ea38,
               0x17e9f0, 0x17ea00, 0x17ea10, 0x17ea20, 0x17ea78, 0x17ea90, 0x17eaa0, 0x17eab8, 0x17eacc, 0x17eb04,
               0x17eb14, 0x17eb28, 0x17eb4c, 0x17eb60, 0x17eb70, 0x17eb84, 0x17eb98, 0x17ebac, 0x17ebc0, 0x17ebd0,
               0x17ebf0, 0x17ec10, 0x17ec24, 0x17ec3c, 0x17ec4c, 0x17ec58, 0x17ec6c, 0x17ec80, 0x17ec94, 0x17ecb0);
    DC_WAITS(0x17e970);

    // void OpenDoorMode(): the town's door mode: a door opened, then the way in.
    DC_FUNCTION(0x17e650, "OpenDoorMode__Fv", void, OpenDoorMode, ())
    {
        Frame<0x20> frame;
        World &w = world();
        Pointer<FVector3>(frame + 0x10)->x = 0;
        Member(FVector3, y, frame + 0x14) = 0;
        Member(FVector3, z, frame + 0x18) = 0;
        Pointer<CMainChara> edChara(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->setVelocity, int(edChara.address), int(frame + 0x10));
        Pointer<CMainChara> edChara2(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->step, int(edChara2.address));
        Pointer<CMainChara> edChara3(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->shadowStep, int(edChara3.address));
        Pointer<CMainChara> edChara4(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->clothStep, int(edChara4.address), 0);
        if (!w.doorOpen)
            return;
        Pointer<CMainChara> edChara5(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara5->chara.vtable)->setPositionPtr, int(edChara5.address), int(0x1d35950));
        Pointer<CMainChara> edChara6(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara6->chara.vtable)->setRotationXyz, int(edChara6.address), Float(asFloat(fixCharaRot().x)), Float(asFloat(fixCharaRot().y)), Float(asFloat(fixCharaRot().z)));
        CCamera_SetPos(0x1d34540, 0x1d35970);
        CCamera_SetRef2(0x1d34540, asFloat(fixCharaPos().x), 14.0f + asFloat(fixCharaPos().y), asFloat(fixCharaPos().z));
    }

    // void EditMode(): the town's edit mode (the ground's).
    DC_FUNCTION(0x17de60, "EditMode__Fv", void, EditMode, ())
    {
        World &w = world();
        CEditGround_EffectTask(w.editGround);
        CEditGround_MakePartsBox(w.editGround);
        MoveEditCursor();
        EditPartsObjectOnOff();
    }

    // int FishingDrawCheck(): whether the fishing is drawn (its game mode kept).
    DC_FUNCTION(0x1775c0, "FishingDrawCheck__Fv", int, FishingDrawCheck, ())
    {
        World &w = world();
        int gameMode = w.gameMode;
        if (gameMode == 16)
            return 1;
        if (gameMode == 9 && w.oldGameMode == 16)
            return 1;
        return 0;
    }

    // int GotoDungeon(): the dungeon asked for.
    DC_FUNCTION(0x17ece0, "GotoDungeon__Fv", int, GotoDungeon, ())
    {
        world().gotoDungeon = 1;
        return 1;
    }

    // void PauseOffCheck(): back from the menu once the pause is off.
    DC_FUNCTION(0x1780e0, "PauseOffCheck__Fv", void, PauseOffCheck, ())
    {
        if (!run_event_check())
            return;
        world().gotoReturnMenu = 0;
    }

    // void EdSetCharaCursor(int): the villagers' cursor on or off.
    DC_FUNCTION(0x17cbe0, "EdSetCharaCursor__Fi", void, EdSetCharaCursor, (int a0))
    {
        world().drawNpcCursor = a0;
    }

    // void EdSetSoundOffCount(int): the sound off count set.
    DC_FUNCTION(0x177760, "EdSetSoundOffCount__Fi", void, EdSetSoundOffCount, (int a0))
    {
        if (a0 >= 11)
            a0 = 10;
        if (a0 < 0)
            a0 = 0;
        world().soundOffCount = a0;
    }

    // void RunEvent(int, CCamera *): an event started (its script, the camera).
    DC_FUNCTION(0x1779f0, "RunEvent__FiP7CCamera", int, RunEvent, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        if (w.startEvent > 0 && !w.simpleEvent)
            return 0;
        if (a1)
        {
            CCamera_GetPos(a1, frame + 0x30);
            CCamera_GetRef(a1, frame + 0x40);
            CCamera_SetPos(0x1d35140, frame + 0x30);
            CCamera_SetRef(0x1d35140, frame + 0x40);
            CCameraFollow_FollowOff(0x1d35140);
            CCamera_SetRoll(0x1d35140, 0.0f);
        }
        w.startEvent = a0;
        return 1;
    }

    // void RunSystemEvent(int, CCamera *): a system event started.
    DC_FUNCTION(0x177ac0, "RunSystemEvent__FiP7CCamera", void, RunSystemEvent, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        w.startEvent = -1;
        if (w.startSystemEvent > 0)
            return;
        if (a1)
        {
            CCamera_GetPos(a1, frame + 0x30);
            CCamera_GetRef(a1, frame + 0x40);
            CCamera_SetPos(0x1d35140, frame + 0x30);
            CCamera_SetRef(0x1d35140, frame + 0x40);
            CCameraFollow_FollowOff(0x1d35140);
        }
        w.startSystemEvent = a0;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the ground's collision polygons near a box.
    DC_FUNCTION(0x17f3f0, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision, (int a0, int a1))
    {
        Frame<0x30> frame;
        sceVu0AddVector(frame + 0x20, a1, a1 + 16);
        int n = frame + 0x20;
        sceVu0ScaleVector(n, n, 0.5f);
        return CEditGround_PickUpPoly2(world().editGround, a0, asFloat(Pointer<FVector>(frame + 0x20)->x), asFloat(Member(FVector, y, frame + 0x24)), asFloat(Member(FVector, z, frame + 0x28)));
    }

    // void VillagerCollision(): the villagers' collisions with the character.
    DC_FUNCTION(0x17f9a0, "VillagerCollision__Fv", void, VillagerCollision, ())
    {
        Frame<0x120> frame;
        World &w = world();
        int i, n, n2, npcCollisionOf, npcFootSoundOf, n1_Alloc, n3, collision, n4;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<CMainChara> edChara, edChara3;
        Float x, z, y;
        Pointer<CCharacter> edChara2;
        i = -1;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            nPCharacter = nullptr;
            if (i >= 0)
            {
                n = (i << 5) + i;
                nPCharacter = Pointer<CNPCharacter>(((n + (n << 2)) << 5) + 0x1d25b90);
                n2 = i << 2;
                npcCollisionOf = Element(EdEventInfo, npcCollisionOf, uint32_t(n2 + 0x1d3d244));
                if (!CNPCharacter_CheckDraw(nPCharacter))
                    goto L1;
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->getPositionPtr, int(nPCharacter.address), int(frame + 0x90));
                npcFootSoundOf = Element(EdEventInfo, npcFootSoundOf, uint32_t(n2 + 0x1d3d304));
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                edChara = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->getPositionPtr, int(edChara.address), int(frame + 0x90));
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x = asFloat(Pointer<FVector>(frame + 0x90)->x);
            Pointer<BoxCorners>(frame + 0xa0)->maxX = (1.0f + x).bits;
            Member(BoxCorners, minX, frame + 0xb0) = (x - 1.0f).bits;
            z = asFloat(Member(FVector, z, frame + 0x98));
            Member(BoxCorners, maxZ, frame + 0xa8) = (1.0f + z).bits;
            Member(BoxCorners, minZ, frame + 0xb8) = (z - 1.0f).bits;
            n3 = frame + 0x94;
            y = asFloat(Member(FVector, y, uint32_t(n3)));
            Member(BoxCorners, maxY, frame + 0xa4) = (10.0f + (1000.0f + y)).bits;
            Member(BoxCorners, minY, frame + 0xb4) = (10.0f + (y - 1000.0f)).bits;
            if (i >= 0)
                edChara2 = Pointer<CCharacter>(nPCharacter.address);
            else
                edChara2 = Pointer<CCharacter>(w.edChara);
            if (npcFootSoundOf == 1)
                CCharacter_FootSoundEnable(edChara2, 0);
            collision = GetCollision(n1_Alloc, frame + 0xa0);
            if (collision >= 201)
                at_104698(0x29ac90);
            if (collision > 0)
            {
                Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) + 20.0f).bits;
                if (GetFootPoly(frame + 0x90, 1000.0f, frame + 0xd0, frame + 0xc0, n1_Alloc, collision, 0))
                {
                    sceVu0CopyVector(frame + 0x90, frame + 0xc0);
                    CCharacter_FootSoundEnable(edChara2, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(edChara2, int16_t(*Pointer<uint16_t>(frame + 0x112)));
                    sceVu0CopyVector(edChara2.address + 3248, w.editMapList + 2464);
                    sceVu0CopyVector(edChara2.address + 3264, w.editMapList + 2480);
                    edChara2->tintTarget = -1;
                    edChara2->lightDim = 0;
                    n4 = int16_t(*Pointer<uint16_t>(frame + 0x114));
                    if (n4 != 4 && n4 != 3)
                    {
                        if (n4 == 2)
                            edChara2->lightDim = 1;
                    }
                    else
                        edChara2->tintTarget = n4 - 3;
                }
                else
                    Member(FVector, y, uint32_t(n3)) = 0;
            }
            else
                Member(FVector, y, uint32_t(n3)) = 0;
            if (npcCollisionOf)
            {
                if (i >= 0)
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setPositionPtr, int(nPCharacter.address), int(frame + 0x90));
                else
                {
                    edChara3 = Pointer<CMainChara>(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->setPositionPtr, int(edChara3.address), int(frame + 0x90));
                }
            }
        L1:
            i++;
        }
    }

    // int CheckEditToWalk(float *): whether a point can be walked to (the ground, the debug move).
    DC_FUNCTION(0x17fd20, "CheckEditToWalk__FPf", int, CheckEditToWalk, (int a0))
    {
        Frame<0x110> frame;
        World &w = world();
        sceVu0CopyVector(frame + 0xb0, *Pointer<uint32_t>(0x2a1f60) + 544);
        Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 1024);
        Float x = asFloat(Pointer<FVector>(frame + 0xb0)->x);
        Pointer<BoxCorners>(frame + 0xc0)->maxX = (100.0f + x).bits;
        Member(BoxCorners, minX, frame + 0xd0) = (x - 100.0f).bits;
        int n = frame + 0xb8;
        Float z = asFloat(Member(FVector, z, uint32_t(n)));
        Member(BoxCorners, maxZ, frame + 0xc8) = (100.0f + z).bits;
        Member(BoxCorners, minZ, frame + 0xd8) = (z - 100.0f).bits;
        Member(BoxCorners, maxY, frame + 0xc4) = Float(20000).bits;
        Member(BoxCorners, minY, frame + 0xd4) = Float(-20000).bits;
        int n2 = frame + 0xb4;
        Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) + 500.0f).bits;
        int pickUpPoly = CEditGround_PickUpPoly(w.editGround, n1_Alloc, frame + 0xc0, 0);
        int n3 = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                sceVu0CopyVector(a0, frame + 0xb0);
                return n3;
            }
            loopTurned();
            sceVu0CopyVector(frame + 0xf0, frame + 0xb0);
            if (i == 1)
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
            if (i == 1)
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) + asFloat(*Pointer<uint32_t>(0x2a1b48))).bits;
            if (i == 2)
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) - asFloat(*Pointer<uint32_t>(0x2a1b4c))).bits;
            if (i == 2)
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) - asFloat(*Pointer<uint32_t>(0x2a1b50))).bits;
            if (i == 3)
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) + asFloat(*Pointer<uint32_t>(0x2a1b54))).bits;
            if (i == 3)
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) - asFloat(*Pointer<uint32_t>(0x2a1b58))).bits;
            sceVu0CopyVector(frame + 0x100, frame + 0xf0);
            Member(FVector, y, frame + 0x104) = (asFloat(Member(FVector, y, frame + 0x104)) - 1000.0f).bits;
            if (CheckHit(n1_Alloc, pickUpPoly, frame + 0xf0, frame + 0x100, frame + 0xe0, 1, 0) < 0)
                n3 = 0;
            else if (w.edDebugMove > 0)
            {
                Member(FVector, y, uint32_t(n2)) = (1.0f + asFloat(*Pointer<uint32_t>(frame + 0xe4))).bits;
                n3 = 1;
            }
            else
            {
                int n4 = frame + 0xf4;
                int n5 = frame + 0xf8;
                Float alt = CEditGround_GetAlt(w.editGround, asFloat(Pointer<FVector>(frame + 0xf0)->x), asFloat(Member(FVector, y, uint32_t(n4))), asFloat(Member(FVector, z, uint32_t(n5))));
                int areaCode = CEditGround_GetAreaCode(w.editGround, asFloat(Pointer<FVector>(frame + 0xf0)->x), asFloat(Member(FVector, y, uint32_t(n4))), asFloat(Member(FVector, z, uint32_t(n5))));
                int n6 = frame + 0xe4;
                Float f = asFloat(*Pointer<uint32_t>(n6));
                Float f2 = f - alt;
                if (f2 < 0.0f)
                    f2 = -f2;
                if (f2 < asFloat(*Pointer<uint32_t>(0x2a1870)) && areaCode >= 0)
                    Member(FVector, y, uint32_t(n2)) = (1.0f + f).bits;
                else
                    n3 = 0;
                Pointer<CMapParts> parts(CEditGround_GetParts(w.editGround, asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, uint32_t(n2))), asFloat(Member(FVector, z, uint32_t(n)))));
                if (parts && parts->partsKind == 1)
                {
                    Member(FVector, y, uint32_t(n2)) = (1.0f + asFloat(*Pointer<uint32_t>(n6))).bits;
                    n3 = 1;
                }
            }
            i++;
        }
    }

    // void ParamDraw(): the part in focus's name drawn.
    DC_FUNCTION(0x17c9b0, "ParamDraw__Fv", void, ParamDraw, ())
    {
        Frame<0x80> frame;
        World &w = world();
        if (*Pointer<uint32_t>(0x2a2734))
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 20);
        VectorInterpolate(0x1d35c40, 0x1d35c40, 0x1d35c50, 4.0f, 1);
        nowCursorPos().w = Float(1.0f).bits;
        MGRotTransPers2D(frame + 0x40, 0x1d35c40, 0);
        int n = frame + 0x44;
        int n2 = *Pointer<uint32_t>(n) - 32;
        Pointer<IntRect>(frame + 0x50)->x = *Pointer<uint32_t>(frame + 0x40) - 10;
        Member(IntRect, y, frame + 0x54) = n2;
        Member(IntRect, w, frame + 0x58) = 32;
        Member(IntRect, h, frame + 0x5c) = 32;
        set2DSprite2(0, CTextureManager_GetTexture2(0x1c75870, 2731000, -1), frame + 0x50, 0, 0);
        *Pointer<uint32_t>(frame + 0x40) = 320;
        *Pointer<uint32_t>(n) = 224;
        if (!w.nowFocusParts)
            return;
        if (w.drawPartsNameCount)
            return;
        int partsNameNum = w.partsNameNum;
        if (partsNameNum <= 0)
            return;
        int n3 = 6;
        int n4 = 9;
        int n5 = 20;
        int n6 = 0;
        if (int(w.languageCode) > 0)
        {
            n3 = 12;
            n4 = 18;
            n5 = 10;
        }
        int n7;
        if (partsNameNum < 7)
        {
            n6 = 48;
            n7 = n5 + ((n5 * (n3 - partsNameNum)) >> 1);
        }
        else
            n7 = n5 + ((n5 * (n4 - partsNameNum)) >> 1);
        setbilinear(0);
        int n8 = *Pointer<uint32_t>(n);
        int n9 = *Pointer<uint32_t>(frame + 0x40);
        editNameMes().lines[0].x = n9 + n7;
        editNameMes().lines[0].y = n8 + 14;
        Pointer<IntRect>(frame + 0x70)->x = 0;
        Member(IntRect, y, frame + 0x74) = n6;
        Member(IntRect, w, frame + 0x78) = 220;
        Member(IntRect, h, frame + 0x7c) = 48;
        Pointer<IntRect>(frame + 0x60)->x = n9;
        Member(IntRect, y, frame + 0x64) = n8;
        Member(IntRect, w, frame + 0x68) = 220;
        Member(IntRect, h, frame + 0x6c) = 48;
        set2DSprite3(0, CTextureManager_GetTexture2(0x1c75870, 0x29ac00, -1), frame + 0x60, frame + 0x70, 96);
    }

    // void LoadScript(): the town's event and system event scripts loaded for the map.
    DC_FUNCTION(0x177800, "LoadScript__Fv", void, LoadScript, ())
    {
        Frame<0xc0> frame;
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        at_105058(frame + 0xa0, 0x29a918);
        GetEditDataDir(frame + 0x20);
        GetEditDataDir(frame + 0x60);
        strcat(frame + 0x20, 0x29a920);
        strcat(frame + 0x60, 0x1d1b4e0);
        strcat(frame + 0x60, frame + 0xa0);
        if (LoadFile2(frame + 0x20, w.edEventData, frame + 0xbc, 0))
        {
            CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0xbc)->size) >> 4) + 1);
            int n = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(frame + 0x60, n, frame + 0xbc, 0))
                CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0xbc)->size) >> 4) + 1);
            else
                n = 0;
            EdSetEventScript(w.edEventData, n, 0x1d1b3a0);
        }
        else
            w.edEventData = 0;
        CDataAlloc2_1_Align64(0x1d1b3a0);
        w.edSystemEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        if (LoadFile2(0x29a930, w.edSystemEventData, frame + 0xbc, 0))
        {
            CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0xbc)->size) >> 4) + 1);
            return;
        }
        w.edSystemEventData = 0;
    }

    // int EdLoadFile(char *): a town file read into the read buffer.
    DC_FUNCTION(0x177610, "EdLoadFile__FPc", int, EdLoadFile, (int a0))
    {
        World &w = world();
        int packFile = GetPackFile(a0, 0);
        if (packFile)
            return packFile;
        if (!LoadFile2(a0, w.readBuffer, 0, 0))
            return 0;
        return w.readBuffer;
    }

    // void InitWorkBuffer(): the town's work buffers set up.
    DC_FUNCTION(0x177e20, "InitWorkBuffer__Fv", void, InitWorkBuffer, ())
    {
        int used = edNPCBuffer().used;
        int n = edNPCBuffer().base + (used << 4);
        int n2 = edNPCBuffer().size - used;
        edVillagerBuffer().base = n;
        edVillagerBuffer().size = n2;
        edVillagerBuffer().used = 0;
        edWorkBuffer().base = ((n >> 6) + 1) << 6;
        edWorkBuffer().size = n2 - 4;
        edWorkBuffer().used = 0;
        edMenuBuffer().base = world().readBuffer - 0x180000;
        edMenuBuffer().size = 0x3a2e0;
        edMenuBuffer().used = 0;
    }

    // CheckMotionTime(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x177690, "CheckMotionTime__Ffff", int, CheckMotionTime, (Float a0, Float a1, Float a2))
    {
        Float f = a0 - a1;
        if (f < 0.0f)
            f = -f;
        if (f > 1.5f)
            return 0;
        int n = 1;
        if (a2 < a0)
            n = 0;
        if (n)
        {
            n = 1;
            if (a2 >= a1)
                n = 0;
        }
        return n & 255;
    }

    // PlayAmbient(float): it calls EdAmbientPlay.
    DC_FUNCTION(0x177720, "PlayAmbient__Ff", void, PlayAmbient, (Float a0))
    {
        if (Pointer<EditMapInfo>(world().editMapList)->ambientOff)
            return;
        EdAmbientPlay(a0);
    }

    // StopAllSound(): a leaf (no calls).
    DC_FUNCTION(0x177750, "StopAllSound__Fv", void, StopAllSound, ())
    {

    }

    // GetLanguageName(char *): it calls sprintf.
    DC_FUNCTION(0x177790, "GetLanguageName__FPc", void, GetLanguageName, (int a0))
    {
        if (int(world().languageCode) > 0)
        {
            at_105058(a0, 0x29a910);
            return;
        }
        *Pointer<uint8_t>(a0) = 0;
    }

    // GetEditDataDir(char *): it calls strcpy.
    DC_FUNCTION(0x1777d0, "GetEditDataDir__FPc", int, GetEditDataDir, (int a0))
    {
        return at_105568(a0);
    }

    // cat_end(): a leaf (no calls).
    DC_FUNCTION(0x1797b0, "cat_end__Fv", int, cat_end, ())
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 10)
                return i;
            loopTurned();
            i += i2;
            i2++;
        }
    }
}
