// Small routines of their own: CBound's direction, the editor's key lock check, the
// texture filter switch, CheckChar.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include "vector.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <tuple>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        constexpr int16_t kBilinear = -0x7908;   // gp: 0x2A1EE8, the sprites' texture filter
    }

    // void CBound::SetDir(float *eye, float *at): its view (+ 0x80, sceVu0CameraMatrix with the up vector at
    // 0x251560, copied to the frame) and that view transposed (+ 0x40). s0 this; v1 and a3 copies of the arguments, v0
    // the up vector, as the original leaves them for the camera routine (guest code).
    DC_ROUTINE(0x13d840, "SetDir__6CBoundFPfPf", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13d87c: goto viewed;
        case 0x13d88c: goto done;
        default: break;
        }
        call.open(0x30, {{31, 0x10}, {16, 0}});
        r[16] = r[4], r[3] = r[5], r[7] = r[6];
        r[2].ud[0] = 0x251560;
        r[5].ud[0] = sx(call.sp() + 0x20);
        std::memcpy(&r[2], at(call.ram, 0x251560, 16), 16);
        std::memcpy(at(call.ram, call.sp() + 0x20, 16), &r[2], 16);
        r[4].ud[0] = sx(r[16].uw[0] + 0x80);
        r[6] = r[3];
        if (call.callGuest(8, 0x121bb8, 0x13d87c))
            return;
    viewed:
        r[4].ud[0] = sx(r[16].uw[0] + 0x40);
        r[5].ud[0] = sx(r[16].uw[0] + 0x80);
        if (call.callGuest(8, 0x121680, 0x13d88c))
            return;
    done:
        call.close(0x30, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x13d840, 0x13d87c, 0x13d88c);

    // int keylock(): the editor's key lock (world.h: edKeyLock), its low two bits.
    DC_ROUTINE(0x1699e0, "keylock__Fv", leaf, v0)
    {
        call.ctx->r[2].ud[0] = sx(static_cast<uint32_t>(world().edKeyLock)) & 3;
    }
    // void setbilinear(int on).
    DC_ROUTINE(0x15bc10, "setbilinear__Fi", leaf, none) { *Ptr<uint32_t>{call.ram, call.gpRelative(kBilinear)} = call.arg(0); }

    // bool CheckChar(char c): false for a blank (space, tab, line feed, carriage return). a0 the char sign-extended,
    // v1 whether it was one, v0 the last of them compared with, then the answer.
    DC_ROUTINE(0x15fdd0, "CheckChar__Fc", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3] = {};
        const int64_t c = static_cast<int8_t>(r[4].ud[0]);
        r[4].ud[0] = static_cast<uint64_t>(c);
        for (int blank : {0x20, 0x9, 0xa, 0xd})
            if (c == blank)
                r[3].ud[0] = 1;
        r[2].ud[0] = r[3].ud[0] == 0 ? 1 : 0;
    }

    // void CWind::GetWindNoise(float *out): the wind's direction (+ 0x10) scaled by its strength (+ 0x00) times its
    // noise (+ 0x20) (sceVu0ScaleVector, guest code). v0 this, f0/f1 the factors.
    DC_ROUTINE(0x13b4f0, "GetWindNoise__5CWindFPf", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x13b518)
        {
            call.open(0x10, {{31, 0}});
            r[2] = r[4];
            const uint32_t self = r[2].uw[0];
            const uint32_t noise = *Ptr<uint32_t>{call.ram, self + 0x20}, strength = *Ptr<uint32_t>{call.ram, self};
            call.leaveFBits(1, noise);
            call.leaveFBits(0, strength);
            call.leaveF(12, ps2::mul(ps2::value(noise), ps2::value(strength)));
            r[4] = r[5];
            r[5].ud[0] = sx(self + 0x10);
            if (call.callGuest(8, 0x1217e8, 0x13b518))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x13b4f0, 0x13b518);

    // void CMapParts::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_ROUTINE(0x19a7b0, "GetPosition__9CMapPartsFPf", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x19a7cc)
        {
            call.open(0x10, {{31, 0}});
            r[2] = r[4], r[4] = r[5];
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            if (call.callSite(8, 0x121830, 0x19a7cc))
                return;
            copyVector(call, r[4].uw[0], r[5].uw[0]);
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x19a7b0, 0x19a7cc);

    // void *CDataAlloc2<1>::Alloc(int n): n 16-byte units from the pool (+ 0x00 its base, + 0x08 used, + 0x0C its
    // size). Past its size the game prints the overflow (guest code) and hangs there, a loop with a checkpoint.
    DC_ROUTINE(0x1278a0, "Alloc__14CDataAlloc2<1>Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x1278d4)
        {
            {
                call.open(0x10, {{31, 0}});
                const uint32_t self = r[4].uw[0];
                const int32_t used = static_cast<int32_t>(*Ptr<uint32_t>{call.ram, self + 8});
                const int32_t want = used + static_cast<int32_t>(r[5].uw[0]);
                const int32_t size = static_cast<int32_t>(*Ptr<uint32_t>{call.ram, self + 0xc});
                r[3].ud[0] = sx(static_cast<uint32_t>(used));
                r[5].ud[0] = sx(static_cast<uint32_t>(want));
                r[6].ud[0] = sx(static_cast<uint32_t>(size));
                r[1].ud[0] = size < want ? 1 : 0;
                if (size >= want)
                {
                    r[3].ud[0] = sx(static_cast<uint32_t>(used) << 4);
                    const uint32_t base = *Ptr<uint32_t>{call.ram, self};
                    r[2].ud[0] = sx(base + (static_cast<uint32_t>(used) << 4));
                    *Ptr<uint32_t>{call.ram, self + 8} = static_cast<uint32_t>(want);
                    call.close(0x10, {{31, 0}});
                    return;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = sx(0x298dd0);
                r[5] = r[3];
                if (call.callGuest(8, 0x104698, 0x1278d4))
                    return;
            }
        }
        for (;;)
            if (call.checkpoint(32, 0x1278d4))
                return;
    }
    DC_RESUMES(0x1278a0, 0x1278d4);

    // ITEM_INFO *GetCommonItemInfo(int item): the common items' table (0x27DE50, 8 bytes each); items 1-80 at
    // 175 on, the others 81 back. 0 (v0 cleared whole) for item <= 0. at and a0 as the original leaves them.
    DC_ROUTINE(0x1d0dd0, "GetCommonItemInfo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        const int32_t item = static_cast<int32_t>(r[4].uw[0]);
        if (item <= 0)
        {
            r[2] = {};
            return;
        }
        r[1].ud[0] = item < 81 ? 1 : 0;
        const uint32_t index = static_cast<uint32_t>(item < 81 ? item + 0xaf : item - 81);
        r[4].ud[0] = sx(index);
        r[3].ud[0] = sx(index << 3);
        r[2].ud[0] = sx(0x27de50 + (index << 3));
    }

    // void CBound::UpDate(): its direction (+ 0xE0: 1 UpDateDir, 2 UpDateDirPos; guest code), then the next bound in
    // its list (+ 0x00), recursively. s0 this; v1 the last kind compared with.
    void boundUpDate(const Call &call, uint32_t from)
    {
        auto &r = call.ctx->r;
        bool recursed = false; // the generated code's (Call::recursedReturn)
        switch (from)
        {
        case 0x13dcac:
        case 0x13dcbc: goto next;
        case 0x13dcd0: goto done;
        default: break;
        }
        {
            call.open(0x20, {{31, 0x10}, {16, 0}});
            r[16] = r[4];
            const uint32_t kind = DC_FIELD(CBound, attached, call.ram, r[4].uw[0]);
            r[5].ud[0] = sx(kind);
            r[3].ud[0] = 2;
            if (kind == 2)
            {
                if (call.callGuest(8, 0x13d9f0, 0x13dcbc))
                    return;
            }
            else
            {
                r[3].ud[0] = 1;
                if (kind == 1 && call.callGuest(8, 0x13d630, 0x13dcac))
                    return;
            }
        }
    next:
        r[4].ud[0] = sx(DC_FIELD(CBound, word00, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            recursed = true;
            if (call.callSite(8, 0x13dc70, 0x13dcd0))
                return;
            boundUpDate(call, 0);
            if (call.left())
                return;
            if (call.recursionReturned(0x13dcd0))
                return;
        }
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
        call.recursedReturn(recursed, {0x13dcd0});
    }
    DC_ROUTINE(0x13dc70, "UpDate__6CBoundFv", calls, none) { boundUpDate(call, call.from); }
    DC_RESUMES(0x13dc70, 0x13dcac, 0x13dcbc, 0x13dcd0);

    // int CNPCharacter::CheckSeq(): whether its sequence changed (+ 0x11B4 against + 0x11B8). v1 the first.
    DC_ROUTINE(0x156450, "CheckSeq__12CNPCharacterFv", leaf, v0)
    {
        const uint32_t self = call.arg(0);
        const uint64_t now = sx(*Ptr<uint32_t>{call.ram, self + 0x11b4}), last = sx(*Ptr<uint32_t>{call.ram, self + 0x11b8});
        call.leave64(3, now);
        call.leave64(2, (now ^ last) != 0 ? 1 : 0);
    }

    // int StatusErrCheck(int mask): the current character's (byte + 4 of the user status) status bits (+ 0x42C8 + 4
    // per character) against the mask: 1, or 0 (the low doubleword only, as MOVZ leaves it). v1 the bits & mask.
    DC_ROUTINE(0x1b1930, "StatusErrCheck__Fi", leaf, v0)
    {
        const uint32_t status = world().dunStatus;
        const int32_t who = *Ptr<int8_t>{call.ram, status + 4};
        const uint64_t bits = sx(*Ptr<uint32_t>{call.ram, status + static_cast<uint32_t>(who << 2) + 0x42c8});
        const uint64_t hit = bits & call.ctx->r[4].ud[0];
        call.leave64(3, hit);
        call.ctx->r[2].ud[0] = hit != 0 ? 1 : 0;
    }

    // int GetMenuLangFlag(): the menu's language (a gp word).
    DC_ROUTINE(0x22ba00, "GetMenuLangFlag__Fv", leaf, v0) { call.ret(world().languageCode); }

    // int EdCheckItemOver(): the save data's "items over" word (GetDngStatus + 0x431C).
    DC_ROUTINE(0x173210, "EdCheckItemOver__Fv", calls, v0)
    {
        if (call.from != 0x173224)
        {
            call.open(0x10, {{31, 0}});
            call.leave(4, world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x173224))
                return;
        }
        call.ret(*Ptr<uint32_t>{call.ram, call.ctx->r[2].uw[0] + 0x431c});
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173210, 0x173224);

    // int EdSystemMesCheck(): SystemMesCheck's answer.
    DC_ROUTINE(0x173640, "EdSystemMesCheck__Fv", calls, v0)
    {
        if (call.from != 0x173650)
        {
            call.open(0x10, {{31, 0}});
            if (call.callGuest(8, 0x160110, 0x173650))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173640, 0x173650);

    // int EdPadDown(int pad, int button): the button's press (the pad's, at 0x1CBC540) unless the editor locks it
    // (0x1697C0 with the button: 0, v0 cleared whole). v1 keeps the pad across the first call, as the original.
    DC_ROUTINE(0x169990, "EdPadDown__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1699a8: goto checked;
        case 0x1699c4: goto done;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3] = r[4], r[4] = r[5];
        if (call.callGuest(8, 0x1697c0, 0x1699a8))
            return;
    checked:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto done;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5] = r[3];
        if (call.callGuest(8, 0x12b870, 0x1699c4))
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x169990, 0x1699a8, 0x1699c4);

    // void MenuTextureReload(int i): the menu texture's file reloaded (0x12E280, then 0x133070 with the menu's texture
    // list at 0x1C75870, the file and i). s0 i.
    DC_ROUTINE(0x22d0e0, "MenuTextureReload__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x22d0f8: goto loaded;
        case 0x22d110: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[16] = r[4];
        if (call.callGuest(8, 0x12e280, 0x22d0f8))
            return;
    loaded:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2], r[6] = r[16];
        if (call.callGuest(8, 0x133070, 0x22d110))
            return;
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x22d0e0, 0x22d0f8, 0x22d110);

    // int CUserStatus::CheckLife(): the current character's (byte + 4) life: alive when its HP (+ 0x12 + 2 per
    // character) is above 0, unless its half-word at + 0x8A68 is set and + 0x8A5C is not above 0. 1, or v0 cleared
    // whole. a1 the
    // character times 2, v1 this plus it, at v1 + 0x10000 (the original's lui).
    DC_ROUTINE(0x1be890, "CheckLife__11CUserStatusFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        const uint32_t self = call.arg(0);
        auto half = [&](uint32_t a) { return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a})); };
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, self + 4}));
        r[5].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[5].uw[0] + self);
        r[1].ud[0] = sx(r[3].uw[0] + 0x10000);
        r[2].ud[0] = half(r[3].uw[0] + 0x8a68);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = half(r[3].uw[0] + 0x8a5c);
            if (static_cast<int64_t>(r[2].ud[0]) <= 0)
            {
                r[2] = {};
                return;
            }
        }
        r[2].ud[0] = half(r[5].uw[0] + self + 0x12);
        if (static_cast<int64_t>(r[2].ud[0]) > 0)
            r[2].ud[0] = 1;
        else
            r[2] = {};
    }

    // CSound::GetMidiState(): its MIDI state's address (0x1CE8240).
    DC_ROUTINE(0x143b50, "GetMidiState__6CSoundFv", leaf, v0) { call.ret(0x1ce8240); }

    // int GetNumberKeta(int n): n's decimal digits (n / 10 until below 10, HI/LO as the last DIV leaves them).
    DC_ROUTINE(0x22df00, "GetNumberKeta__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x22df0c)
        {
            r[2].ud[0] = 1;
        }
        else
        {
        digit:
            r[3].ud[0] = 10;
            {
                const int32_t n = static_cast<int32_t>(r[4].uw[0]);
                call.ctx->lo = sx(static_cast<uint32_t>(n / 10));
                call.ctx->hi = sx(static_cast<uint32_t>(n % 10));
            }
            r[4].ud[0] = call.ctx->lo;
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        }
        r[1].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x22df0c))
                return;
            goto digit;
        }
    }
    DC_RESUMES(0x22df00, 0x22df0c);

    // bool CheckChar(char c) (0x13B210): not a blank (space, tab, line feed, carriage return). v1 1 when blank, a0 c
    // sign-extended, v0 0xD as the last compare leaves it before the answer.
    DC_ROUTINE(0x13b210, "CheckChar__Fc", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(r[4].ud[0] & 0xff)));
        for (uint64_t blank : {0x20ull, 0x9ull, 0xaull, 0xdull})
            if (r[4].ud[0] == blank)
                r[3].ud[0] = 1;
        r[2].ud[0] = r[3].ud[0] != 0 ? 0 : 1;
    }

    // MENU_ICON_INFO *GetMenuIconInfo(int i): the icon's entry (0x28 bytes) in its language's table (0x2945A0, 0x230
    // per language). s0 i; v1 the language's table.
    DC_ROUTINE(0x22df40, "GetMenuIconInfo__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x22df58)
        {
            call.open(0x20, {{31, 0x10}, {16, 0}});
            r[16] = r[4];
            if (call.callGuest(8, 0x22ba00, 0x22df58))
                return;
        }
        const uint32_t lang = r[2].uw[0];
        call.leave(3, 0x2945a0 + lang * 560);
        call.ret(r[16].uw[0] * 40 + r[3].uw[0]);
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x22df40, 0x22df58);

    // CFrame *CMapObject::GetCollisionFrame(): its collision frame (+ 0xD0), when it has collision (+ 0xC4), placed
    // as the object: its matrix (+ 0x10, 0x127EE0), position (+ 0x60, CFrame::SetPosition 0x128DC0... as called),
    // rotation (+ 0x90, 0x127F50). nullptr: v0 cleared whole. s0 this.
    DC_ROUTINE(0x1574f0, "GetCollisionFrame__10CMapObjectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        auto frame = [&] { r[4].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xd0}); };
        auto three = [&](uint32_t o) {
            for (int i = 0; i < 3; ++i)
                fu[12 + i] = *Ptr<uint32_t>{call.ram, r[16].uw[0] + o + 4 * i};
        };
        switch (call.from)
        {
        case 0x15753c: goto matrix;
        case 0x157554: goto position;
        case 0x15756c: goto rotation;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[4].uw[0] + 0xc4});
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto done;
        }
        frame();
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
            goto done;
        }
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x127ee0, 0x15753c))
            return;
    matrix:
        frame(), three(0x60);
        if (call.callGuest(8, 0x128dc0, 0x157554))
            return;
    position:
        frame(), three(0x90);
        if (call.callGuest(8, 0x127f50, 0x15756c))
            return;
    rotation:
        r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xd0});
    done:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1574f0, 0x15753c, 0x157554, 0x15756c);

    // int FrameOnOff(CFrame *root, char *name, int on): the named frame's (SearchFrame) on/off half-word (+ 0xB0).
    // v0 cleared whole either way. s0 on.
    DC_ROUTINE(0x17dd40, "FrameOnOff__FP6CFramePci", calls, v0)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x17dd80)
        {
            call.open(0x20, {{31, 0x10}, {16, 0}});
            r[16] = r[6];
            if (r[4].ud[0] == 0 || r[5].ud[0] == 0)
                goto done;
            if (call.callGuest(8, 0x128700, 0x17dd80))
                return;
        }
        if (r[2].ud[0] != 0)
            *Ptr<uint16_t>{call.ram, r[2].uw[0] + 0xb0} = static_cast<uint16_t>(r[16].uw[0]);
    done:
        r[2] = {};
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x17dd40, 0x17dd80);

    // SE_INFO *GetSeInfo(int se): a sound effect's entry (6 bytes each). 0-99 and 500-2799 from the common table
    // (0x25DFB0); 100-299 from the loaded bank's (sndSeBankTable indexes the bank list at gp - 0x7918, 100 the
    // first); 300-399 and 400-499 from the map's and the voice set's tables (sndSeMapTable into 0x265BA0, sndVoiceNo
    // into 0x266580),
    // when one is loaded; else from the common table. Out of range: v0 cleared whole. Registers as the original's.
    DC_ROUTINE(0x15a0b0, "GetSeInfo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto word = [&](uint32_t a) { return sx(*Ptr<uint32_t>{call.ram, a}); };
        auto lt = [](uint64_t a, int64_t b) { return static_cast<int64_t>(a) < b ? 1ull : 0ull; };
        const uint32_t se = r[4].uw[0];
        // A bank's entry: base + 6 (se - first), the multiply as the original's shifts (v1 se - first, v0 the result).
        auto entry = [&](uint32_t base, uint32_t first) {
            r[3].ud[0] = sx(se - first);
            r[2].ud[0] = sx(r[3].uw[0] * 3);
            r[2].ud[0] = sx(base + r[2].uw[0] * 2);
        };
        if (static_cast<int64_t>(r[4].ud[0]) < 0)
            return void(r[2] = {});
        r[2].ud[0] = lt(r[4].ud[0], 2800);
        if (r[2].ud[0] == 0)
            return void(r[2] = {});
        r[3].ud[0] = sx(static_cast<uint32_t>(world().sndSeBankTable));
        if (static_cast<int64_t>(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = lt(r[4].ud[0], 100);
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = lt(r[4].ud[0], 300);
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(call.gpRelative(-0x7918));
                    r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(se - 100);
                    r[2].ud[0] = sx(r[3].uw[0] * 3);
                    r[3].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = word(r[5].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    return;
                }
            }
        }
        for (const auto [first, last, slot, list] : {std::tuple{300u, 400ll, &World::sndSeMapTable, 0x265ba0u},
                                                     std::tuple{400u, 500ll, &World::sndVoiceNo, 0x266580u}})
        {
            r[2].ud[0] = lt(r[4].ud[0], first);
            if (r[2].ud[0] != 0)
                continue;
            r[1].ud[0] = lt(r[4].ud[0], last);
            if (r[1].ud[0] == 0)
                continue;
            r[2].ud[0] = sx(static_cast<uint32_t>(world().*slot));
            if (static_cast<int64_t>(r[2].ud[0]) < 0)
                continue;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(list + r[3].uw[0]);
            r[5].ud[0] = word(r[2].uw[0]);
            if (r[5].ud[0] == 0)
                continue;
            entry(r[5].uw[0], first);
            return;
        }
        r[2].ud[0] = sx(se * 3);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(0x25dfb0 + r[3].uw[0]);
    }

    // CTexture *RetCTex(short item, int &u, int &v): an item's icon. 0 without its info or with no icon (+ 4 < 0); else
    // its cell's u ((icon + 8) mod 8 x 32) and v (icon / 8 x 32), and the texture by its kind (+ 0: 0 and 2 the weapon
    // icons' (world.h: weaponIconTexture), 1 the item icons' (itemIconTexture); another kind leaves s0 as it was).
    DC_ROUTINE(0x22dd90, "RetCTex__FsRiRi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto word = [&](uint32_t a) -> uint32_t & { return *Ptr<uint32_t>{call.ram, a}; };
        if (call.from != 0x22ddbc)
        {
            call.open(0x40, saves);
            r[18] = r[5];
            r[17] = r[6];
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(r[4].ud[0])));
            if (call.callGuest(8, 0x1d0dd0, 0x22ddbc)) // GetCommonItemInfo
                return;
        }
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 4}));
        if (static_cast<int64_t>(r[5].ud[0]) < 0)
        {
            r[2] = {};
            goto out;
        }
        r[4].ud[0] = sx(r[5].uw[0] + 8);
        r[3].ud[0] = r[4].ud[0] & 7;
        if (static_cast<int64_t>(r[4].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 8);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        word(r[18].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 3));
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        word(r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0]}));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == 2 || r[3].ud[0] == 0)
            r[16].ud[0] = sx(world().weaponIconTexture);
        else
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] == 1)
                r[16].ud[0] = sx(world().itemIconTexture);
        }
        r[2] = r[16];
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22dd90, 0x22ddbc);

    // GetMenuTextureDir(): a leaf (no calls).
    DC_ROUTINE(0x22b9f0, "GetMenuTextureDir__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x294460;
        return;
    }

    // GetNowSelectLanguage(int): a leaf (no calls).
    DC_ROUTINE(0x22ba10, "GetNowSelectLanguage__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L22ba24;
        r[2].ud[0] = sd(r[4].ud[0]) < 7 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L22ba24:
            r[4] = {};
        }
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x294470;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        return;
    }

    // GetPathReadDifferntLang(char *): it calls GetMenuTextureDir, strcpy, GetMenuLangFlag, GetNowSelectLanguage,
    // strcat.
    DC_ROUTINE(0x22ba50, "GetPathReadDifferntLang__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22ba68: goto L22ba68;
        case 0x22ba78: goto L22ba78;
        case 0x22ba80: goto L22ba80;
        case 0x22ba8c: goto L22ba8c;
        case 0x22ba9c: goto L22ba9c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x22b9f0, 0x22ba68)) // GetMenuTextureDir
            return;
    L22ba68:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x105568, 0x22ba78)) // strcpy
            return;
    L22ba78:
        if (call.callGuest(8, 0x22ba00, 0x22ba80)) // GetMenuLangFlag
            return;
    L22ba80:
        r[4] = r[2];
        if (call.callGuest(8, 0x22ba10, 0x22ba8c)) // GetNowSelectLanguage
            return;
    L22ba8c:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x1052f0, 0x22ba9c)) // strcat
            return;
    L22ba9c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22ba50, 0x22ba68, 0x22ba78, 0x22ba80, 0x22ba8c, 0x22ba9c);

    // LoadFileBGMenuData(...): it calls GetPathReadDifferntLang, strcat, LoadFileBG.
    DC_ROUTINE(0x22bab0, "LoadFileBGMenuData__FPcP1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22baf4: goto L22baf4;
        case 0x22bb08: goto L22bb08;
        case 0x22bb20: goto L22bb20;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[17].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
                goto L22bae4;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L22bb28;
    L22bae4:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8fd0;
        if (call.callGuest(8, 0x22ba50, 0x22baf4)) // GetPathReadDifferntLang
            return;
    L22baf4:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8fd0;
        r[5] = r[17];
        if (call.callGuest(8, 0x1052f0, 0x22bb08)) // strcat
            return;
    L22bb08:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8fd0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x3c);
        if (call.callGuest(8, 0x13eab0, 0x22bb20)) // LoadFileBG
            return;
    L22bb20:
        r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
    L22bb28:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22bab0, 0x22baf4, 0x22bb08, 0x22bb20);

    // MenuTextureDelete(int *): it calls CTextureManager::DeleteTextureBlock, printf.
    DC_ROUTINE(0x22d130, "MenuTextureDelete__FPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22d164: goto L22d164;
        case 0x22d178: goto L22d178;
        case 0x22d154: goto L22d154;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16] = {};
        goto L22d17c;
    L22d154:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133700, 0x22d164)) // CTextureManager::DeleteTextureBlock
            return;
    L22d164:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f180;
        r[5].ud[0] = sx(word(call, r[17].uw[0]));
        if (call.callGuest(8, 0x104698, 0x22d178)) // printf
            return;
    L22d178:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L22d17c:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[17].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x22d154))
                return;
            goto L22d154;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22d130, 0x22d164, 0x22d178, 0x22d154);

    // AllFillBoxForMenu(unsigned char, unsigned char, unsigned char, unsigned char): it calls MGFillBox.
    DC_ROUTINE(0x22d1b0, "AllFillBoxForMenu__FUcUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22d268: goto L22d268;
        default: break;
        }
        call.open(0x20, saves);
        r[10] = r[4];
        r[9] = r[5];
        r[3] = r[6];
        r[8] = r[7];
        r[2].ud[0] = r[4].ud[0] & 0xff;
        if (sd(r[2].ud[0]) < 0)
            goto L22d1e0;
        r[1].ud[0] = sd(r[2].ud[0]) < 256 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L22d1e0:
            r[10].ud[0] = 0 + 0x80;
        }
        r[2].ud[0] = r[9].ud[0] & 0xff;
        if (sd(r[2].ud[0]) < 0)
            goto L22d1fc;
        r[1].ud[0] = sd(r[2].ud[0]) < 256 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L22d1fc:
            r[9].ud[0] = 0 + 0x80;
        }
        r[2].ud[0] = r[3].ud[0] & 0xff;
        if (sd(r[2].ud[0]) < 0)
            goto L22d218;
        r[1].ud[0] = sd(r[2].ud[0]) < 256 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L22d218:
            r[3].ud[0] = 0 + 0x80;
        }
        r[2].ud[0] = r[8].ud[0] & 0xff;
        if (sd(r[2].ud[0]) < 0)
            goto L22d234;
        r[1].ud[0] = sd(r[2].ud[0]) < 256 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L22d234:
            r[8].ud[0] = 0 + 0x80;
        }
        word(call, call.sp() + 0x10) = 0;
        word(call, call.sp() + 0x14) = 0;
        r[2].ud[0] = 0x2800;
        word(call, call.sp() + 0x18) = r[2].uw[0];
        r[2].ud[0] = 0x1c00;
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[5] = r[10];
        r[6] = r[9];
        r[7] = r[3];
        if (call.callGuest(8, 0x12fa70, 0x22d268)) // MGFillBox
            return;
    L22d268:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22d1b0, 0x22d268);

    // AllFadeForMenu(int): it calls AllFillBoxForMenu.
    DC_ROUTINE(0x22d280, "AllFadeForMenu__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22d2a0: goto L22d2a0;
        default: break;
        }
        call.open(0x10, saves);
        r[7].ud[0] = r[4].ud[0] & 0xff;
        r[4] = {};
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x22d1b0, 0x22d2a0)) // AllFillBoxForMenu
            return;
    L22d2a0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22d280, 0x22d2a0);

    // FrameImageDraw(int, int): it calls CTextureManager::GetTexture, GetVif1Packet, CTextureManager::ReloadTexture,
    // MGSetGsTEXA, set2DSprite.
    DC_ROUTINE(0x22d2b0, "FrameImageDraw__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22d2e8: goto L22d2e8;
        case 0x22d2fc: goto L22d2fc;
        case 0x22d314: goto L22d314;
        case 0x22d364: goto L22d364;
        case 0x22d36c: goto L22d36c;
        case 0x22d39c: goto L22d39c;
        case 0x22d3a8: goto L22d3a8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f198;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x22d2e8)) // CTextureManager::GetTexture
            return;
    L22d2e8:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x12e280, 0x22d2fc)) // GetVif1Packet
                return;
        L22d2fc:
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[16].uw[0])));
            r[3].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[2];
            if (call.callGuest(8, 0x133070, 0x22d314)) // CTextureManager::ReloadTexture
                return;
        L22d314:
            r[4].ud[0] = byte(call, r[16].uw[0] + 0x2c);
            r[2].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(0xfffffffb);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, r[16].uw[0] + 0x2c) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x48);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7400));
            DC_FIELD(GsTexaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
            r[5].ud[0] = byte(call, call.sp() + 0x49);
            r[3].ud[0] = 0 + 0x80;
            r[2].ud[0] = sx(0xffffff7f);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x49) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0x48) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12f060, 0x22d364)) // MGSetGsTEXA
                return;
        L22d364:
            if (call.callGuest(8, 0x12e280, 0x22d36c)) // GetVif1Packet
                return;
        L22d36c:
            r[8].ud[0] = r[18].ud[0] & 0xff;
            r[9] = r[8];
            r[10] = r[8];
            r[11].ud[0] = r[17].ud[0] & 0xff;
            r[4] = r[2];
            r[5] = r[16];
            r[2].ud[0] = 0x1da0000;
            r[6].ud[0] = 0x1da6a90;
            r[2].ud[0] = 0x1da0000;
            r[7].ud[0] = 0x1da6a90;
            if (call.callGuest(8, 0x15c630, 0x22d39c)) // set2DSprite
                return;
        L22d39c:
            r[4] = {};
            if (call.callGuest(8, 0x12f060, 0x22d3a8)) // MGSetGsTEXA
                return;
        }
    L22d3a8:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x22d2b0, 0x22d2e8, 0x22d2fc, 0x22d314, 0x22d364, 0x22d36c, 0x22d39c, 0x22d3a8);

    // MenuTextureClip(int &, int &, int &, int, int): a leaf (no calls).
    DC_ROUTINE(0x22de80, "MenuTextureClip__FRiRiRiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[9].ud[0] = sx(word(call, r[4].uw[0]));
        r[1].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[3].ud[0] = sx(r[9].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - r[7].uw[0]);
                word(call, r[6].uw[0]) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0]));
                r[9].ud[0] = sx(r[7].uw[0] - r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[5].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
                word(call, r[5].uw[0]) = r[3].uw[0];
                word(call, r[4].uw[0]) = r[7].uw[0];
            }
        }
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[8].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[8].uw[0] - r[4].uw[0]);
                word(call, r[6].uw[0]) = r[3].uw[0];
            }
        }
        return;
    }

    // GetWeaponDataInfo(int): a leaf (no calls).
    DC_ROUTINE(0x1d0d90, "GetWeaponDataInfo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = 0x27a6c0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        return;
    }

    // GetItemTypeInfo(int, char *): it calls GetCommonItemInfo.
    DC_ROUTINE(0x1d0e30, "GetItemTypeInfo__FiPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d0e5c: goto L1d0e5c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        r[2].ud[0] = sx(0xffffffff);
        if (sd(r[4].ud[0]) <= 0)
        {
        }
        else
        {
            if (call.callGuest(8, 0x1d0dd0, 0x1d0e5c)) // GetCommonItemInfo
                return;
        L1d0e5c:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d0e30, 0x1d0e5c);

    // GetItemData(int): it calls GetItemTypeInfo.
    DC_ROUTINE(0x1d0e80, "GetItemData__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1d0e94: goto L1d0e94;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x1d0e30, 0x1d0e94)) // GetItemTypeInfo
            return;
    L1d0e94:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0x1c)));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27d0a0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                goto L1d0ed4;
            }
        }
        r[2] = {};
    L1d0ed4:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d0e80, 0x1d0e94);

    // GetAttachData(int): it calls GetItemTypeInfo.
    DC_ROUTINE(0x1d0ef0, "GetAttachData__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1d0f04: goto L1d0f04;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x1d0e30, 0x1d0f04)) // GetItemTypeInfo
            return;
    L1d0f04:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0x1c)));
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27ca60;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                goto L1d0f38;
            }
        }
        r[2] = {};
    L1d0f38:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d0ef0, 0x1d0f04);

    // CMapParts::SetPosition(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x19a7e0, "SetPosition__9CMapPartsFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x19a7f4: goto L19a7f4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x19a7f4)) // sceVu0CopyVector
            return;
    L19a7f4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x19a7e0, 0x19a7f4);

    // CMapParts::SetPosition(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x19a810, "SetPosition__9CMapPartsFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CMapParts, positionX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CMapParts, positionY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CMapParts, positionZ, call.ram, r[4].uw[0]) = f[14];
        return;
    }

    // CMapParts::SetRotation(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x19a830, "SetRotation__9CMapPartsFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CMapParts, rotationX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CMapParts, rotationY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CMapParts, rotationZ, call.ram, r[4].uw[0]) = f[14];
        return;
    }

    // LoadMDSFile(unsigned int *, int, int): it calls LoadMDSFile.
    DC_ROUTINE(0x1274a0, "LoadMDSFile__FPUiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1274c4: goto L1274c4;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[5];
        r[2].ud[0] = 0x2b0000;
        r[5].ud[0] = 0x2ab010;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1274c4)) // LoadMDSFile
            return;
    L1274c4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1274a0, 0x1274c4);

    // LoadLODData(CFrameVu1 **, char **, unsigned int *, int): a leaf (no calls).
    DC_ROUTINE(0x1277f0, "LoadLODData__FPP9CFrameVu1PPcPUii", leaf, v0)
    {
        return;
    }

    // LoadCollisionFile(unsigned int *): it calls LoadCollisionFile.
    DC_ROUTINE(0x127800, "LoadCollisionFile__FPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x127818: goto L127818;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2b0000;
        r[5].ud[0] = 0x2ab010;
        if (call.callGuest(8, 0x126f70, 0x127818)) // LoadCollisionFile
            return;
    L127818:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x127800, 0x127818);

    // CCollision::GetPolygon(int, float (*)[4], float (*)[4], float (*)[4]): a leaf (no calls).
    DC_ROUTINE(0x127830, "GetPolygon__10CCollisionFiPA4_fPA4_fPA4_f", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollision::GetMaxY(float *): a leaf (no calls).
    DC_ROUTINE(0x127840, "GetMaxY__10CCollisionFPf", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollision::Intersection(float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x127850, "Intersection__10CCollisionFPfPfPf", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollision::PickUpNearPoly(CCPoly *): a leaf (no calls).
    DC_ROUTINE(0x127860, "PickUpNearPoly__10CCollisionFP6CCPoly", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollision::PickUpNearPoly(CCPoly *, const CBoxVu0 &): a leaf (no calls).
    DC_ROUTINE(0x127870, "PickUpNearPoly__10CCollisionFP6CCPolyRC7CBoxVu0", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollision::PickUpNearPoly(CCPoly *, float *, float): a leaf (no calls).
    DC_ROUTINE(0x127880, "PickUpNearPoly__10CCollisionFP6CCPolyPff", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollision::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x127890, "Initialize__10CCollisionFv", leaf, v0)
    {
        return;
    }

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_ROUTINE(0x13b020, "SearchCommand__FR9input_strPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x13b048: goto L13b048;
        case 0x13b0c0: goto L13b0c0;
        case 0x13b060: goto L13b060;
        case 0x13b118: goto L13b118;
        case 0x13b0f0: goto L13b0f0;
        default: break;
        }
        call.open(0x150, saves);
        r[19] = r[4];
        r[18] = r[5];
        if (call.callGuest(8, 0x13b170, 0x13b048)) // SkipSpace
            return;
    L13b048:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
        L13b060:
            r[2].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[19].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(InputText, pos, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[19].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L13b094;
        L13b094:
            if (r[2].ud[0] == 0)
            {
                if (r[16].ud[0] == 0)
                {
                    r[2] = {};
                    goto L13b14c;
                }
            }
            r[4].ud[0] = r[17].ud[0] << 56;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
            if (call.callGuest(8, 0x13b210, 0x13b0c0)) // CheckChar
                return;
        L13b0c0:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x50) = static_cast<uint8_t>(r[17].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                if (call.checkpoint(32, 0x13b060))
                    return;
                goto L13b060;
            }
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x50) = static_cast<uint8_t>(0);
            r[16] = {};
            goto L13b134;
        L13b0f0:
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250f60;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x105420, 0x13b118)) // strcmp
                return;
        L13b118:
            if (r[2].ud[0] == 0)
            {
                word(call, r[18].uw[0]) = r[16].uw[0];
                r[2].ud[0] = 1;
                goto L13b14c;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13b134:
            r[2].ud[0] = sd(r[16].ud[0]) < 19 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13b0f0))
                    return;
                goto L13b0f0;
            }
            r[2].ud[0] = 0x14;
            word(call, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L13b14c:
        goto out;
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x13b020, 0x13b048, 0x13b0c0, 0x13b060, 0x13b118, 0x13b0f0);

    // SkipSpace(input_str &): it calls CheckChar.
    DC_ROUTINE(0x13b170, "SkipSpace__FR9input_str", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13b1a8: goto L13b1a8;
        case 0x13b198: goto L13b198;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[4].uw[0]));
        goto L13b1b4;
    L13b198:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (call.callGuest(8, 0x13b210, 0x13b1a8)) // CheckChar
            return;
    L13b1a8:
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13b1b4:
            r[2].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
            r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13b198))
                    return;
                goto L13b198;
            }
        }
        DC_FIELD(InputText, pos, call.ram, r[18].uw[0]) = r[17].uw[0];
        r[2].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x13b170, 0x13b1a8, 0x13b198);

    // PreProcess(input_str &): a leaf (no calls).
    DC_ROUTINE(0x13b270, "PreProcess__FR9input_str", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13b2a8: goto L13b2a8;
        case 0x13b310: goto L13b310;
        case 0x13b280: goto L13b280;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[4].uw[0]));
        r[5] = {};
        goto L13b374;
    L13b280:
        r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[6].ud[0] = byte(call, r[8].uw[0]);
        r[7].ud[0] = 0x2f;
        if (r[6].ud[0] == r[7].ud[0])
        {
            r[6].ud[0] = byte(call, r[8].uw[0] + 0x1);
            if (r[6].ud[0] == r[7].ud[0])
            {
                goto L13b2d4;
            L13b2a8:
                r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[7].ud[0] = byte(call, r[8].uw[0]);
                r[6].ud[0] = 0xa;
                if (r[7].ud[0] != r[6].ud[0])
                {
                    r[6].ud[0] = 0xd;
                    if (r[7].ud[0] != r[6].ud[0])
                    {
                        r[6].ud[0] = 0x20;
                        byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L13b2d4:
                        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
                        r[6].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                        if (r[6].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x13b2a8))
                                return;
                            goto L13b2a8;
                        }
                    }
                }
            }
        }
        r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[7].ud[0] = byte(call, r[8].uw[0]);
        r[6].ud[0] = 0x2f;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[7].ud[0] = byte(call, r[8].uw[0] + 0x1);
            r[6].ud[0] = 0x2a;
            if (r[7].ud[0] == r[6].ud[0])
            {
                goto L13b358;
            L13b310:
                r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[7].ud[0] = byte(call, r[8].uw[0]);
                r[6].ud[0] = 0x2a;
                if (r[7].ud[0] == r[6].ud[0])
                {
                    r[9].ud[0] = sx(r[8].uw[0] + 0x1);
                    r[7].ud[0] = byte(call, r[8].uw[0] + 0x1);
                    r[6].ud[0] = 0x2f;
                    if (r[7].ud[0] == r[6].ud[0])
                    {
                        r[6].ud[0] = 0x20;
                        byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                        byte(call, r[9].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                        goto L13b374;
                    }
                }
                r[6].ud[0] = 0x20;
                byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L13b358:
                r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
                r[6].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[6].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x13b310))
                        return;
                    goto L13b310;
                }
                goto L13b374;
            }
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L13b374:
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[6].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13b280))
                return;
            goto L13b280;
        }
        return;
    }
    DC_RESUMES(0x13b270, 0x13b2a8, 0x13b310, 0x13b280);

    // CWind::SetVelocity(float): a leaf (no calls).
    DC_ROUTINE(0x13b4b0, "SetVelocity__5CWindFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CWind, velocity, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // CWind::GetWind(float *): it calls sceVu0ScaleVector.
    DC_ROUTINE(0x13b4c0, "GetWind__5CWindFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13b4e0: goto L13b4e0;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[4] = r[5];
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        f[12] = DC_FIELD(CWind, velocity, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1217e8, 0x13b4e0)) // sceVu0ScaleVector
            return;
    L13b4e0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13b4c0, 0x13b4e0);

    // CWind::Step(): it calls rand.
    DC_ROUTINE(0x13b530, "Step__5CWindFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13b548: goto L13b548;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1046f8, 0x13b548)) // rand
            return;
    L13b548:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 0x4f000000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x3f000000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7f64);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = DC_FIELD(CWind, gust, call.ram, r[16].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(CWind, gust, call.ram, r[16].uw[0]) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13b5a4;
        }
        DC_FIELD(CWind, gust, call.ram, r[16].uw[0]) = 0;
    L13b5a4:
        f[1] = DC_FIELD(CWind, gust, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13b5c8;
        }
        DC_FIELD(CWind, gust, call.ram, r[16].uw[0]) = r[3].uw[0];
    L13b5c8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13b530, 0x13b548);

    // CCloth::Draw(): it calls CFrameVu1::CFrameVu1, CFrameVu1::SetVisual, CFrameAttr::CFrameAttr, CFrame::SetAttr,
    // CFrame::SetPosition, MGDraw.
    DC_ROUTINE(0x13b640, "Draw__6CClothFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13b65c: goto L13b65c;
        case 0x13b66c: goto L13b66c;
        case 0x13b6b8: goto L13b6b8;
        case 0x13b740: goto L13b740;
        case 0x13b764: goto L13b764;
        case 0x13b780: goto L13b780;
        case 0x13b78c: goto L13b78c;
        default: break;
        }
        call.open(0x300, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12a260, 0x13b65c)) // C::__ct
            return;
    L13b65c:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        if (call.callGuest(8, 0x12a210, 0x13b66c)) // CFrameVu1::SetVisual
            return;
    L13b66c:
        r[2].ud[0] = 0x2710;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[6].ud[0] = sx(call.sp() + 0x30);
        word(call, r[6].uw[0]) = f[0];
        word(call, call.sp() + 0x34) = f[0];
        word(call, call.sp() + 0x38) = f[0];
        r[2].ud[0] = sx(0xffffd8f0);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        word(call, r[5].uw[0]) = f[0];
        word(call, call.sp() + 0x44) = f[0];
        word(call, call.sp() + 0x48) = f[0];
        r[4] = {};
        goto L13b728;
    L13b6b8:
        word(call, call.sp() + 0x2f8) = r[5].uw[0];
        word(call, call.sp() + 0x2fc) = r[6].uw[0];
        r[2].ud[0] = 0x3f800000;
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x5c) = r[2].uw[0];
        r[2].ud[0] = r[4].ud[0] & 0x1;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2f8));
        f[0] = word(call, r[2].uw[0]);
        word(call, r[3].uw[0] + 0x50) = f[0];
        r[2].ud[0] = r[4].ud[0] & 0x2;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2f8));
        f[0] = word(call, r[2].uw[0] + 0x4);
        word(call, r[3].uw[0] + 0x54) = f[0];
        r[2].ud[0] = r[4].ud[0] & 0x4;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2f8));
        f[0] = word(call, r[2].uw[0] + 0x8);
        word(call, r[3].uw[0] + 0x58) = f[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L13b728:
        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13b6b8))
                return;
            goto L13b6b8;
        }
        r[4].ud[0] = sx(call.sp() + 0x290);
        if (call.callGuest(8, 0x127d40, 0x13b740)) // C::__ct
            return;
    L13b740:
        byte(call, call.sp() + 0x29c) = static_cast<uint8_t>(0);
        byte(call, call.sp() + 0x29b) = static_cast<uint8_t>(0);
        byte(call, call.sp() + 0x298) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x290);
        r[6].ud[0] = 1;
        r[7] = {};
        if (call.callGuest(8, 0x128b50, 0x13b764)) // C::SetAttr
            return;
    L13b764:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x127e80, 0x13b780)) // CFrame::SetPosition
            return;
    L13b780:
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12ed80, 0x13b78c)) // MGDraw
            return;
    L13b78c:
        goto out;
    out:
        call.close(0x300, saves);
    }
    DC_RESUMES(0x13b640, 0x13b65c, 0x13b66c, 0x13b6b8, 0x13b740, 0x13b764, 0x13b780, 0x13b78c);

    // CCloth::Clear(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector.
    DC_ROUTINE(0x13b7a0, "Clear__6CClothFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13b7d8: goto L13b7d8;
        case 0x13b7ec: goto L13b7ec;
        case 0x13b844: goto L13b844;
        case 0x13b854: goto L13b854;
        case 0x13b804: goto L13b804;
        case 0x13b7f8: goto L13b7f8;
        default: break;
        }
        call.open(0xa0, saves);
        r[18] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CCloth, anchorFrame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1281b0, 0x13b7d8)) // C::GetLWMatrix
                return;
        }
    L13b7d8:
        r[4].ud[0] = sx(r[18].uw[0] + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(r[18].uw[0] + 0x100);
        if (call.callGuest(8, 0x121588, 0x13b7ec)) // sceVu0ApplyMatrix
            return;
    L13b7ec:
        r[17] = {};
        goto L13b86c;
    L13b7f8:
        r[16] = {};
        goto L13b858;
    L13b804:
        r[3].ud[0] = sx(r[16].uw[0] << 8);
        r[4].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[17].uw[0] << 4);
        r[19].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[20].ud[0] = sx(r[19].uw[0] + 0x1110);
        word(call, r[19].uw[0] + 0x4110) = 0;
        word(call, r[19].uw[0] + 0x4114) = 0;
        word(call, r[19].uw[0] + 0x4118) = 0;
        r[3].ud[0] = sx(DC_FIELD(CCloth, anchorFrame, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[20];
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(r[19].uw[0] + 0x110);
            if (call.callGuest(8, 0x121588, 0x13b844)) // sceVu0ApplyMatrix
                return;
        L13b844:
            r[4].ud[0] = sx(r[19].uw[0] + 0x2110);
            r[5] = r[20];
            if (call.callGuest(8, 0x121830, 0x13b854)) // sceVu0CopyVector
                return;
        }
    L13b854:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L13b858:
        r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[18].uw[0]));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13b804))
                return;
            goto L13b804;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13b86c:
        r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[18].uw[0]));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13b7f8))
                return;
            goto L13b7f8;
        }
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x13b7a0, 0x13b7d8, 0x13b7ec, 0x13b844, 0x13b854, 0x13b804, 0x13b7f8);

    // CCloth::Step(int): it calls CCloth::Clear, CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0SubVector, vuabs,
    // StretchBind2, sceVu0CopyVector, CBound::UpDate and others.
    DC_ROUTINE(0x13b8a0, "Step__6CClothFi", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x13b8e8: goto L13b8e8;
        case 0x13b918: goto L13b918;
        case 0x13b90c: goto L13b90c;
        case 0x13b97c: goto L13b97c;
        case 0x13b990: goto L13b990;
        case 0x13b9a4: goto L13b9a4;
        case 0x13b9b0: goto L13b9b0;
        case 0x13ba60: goto L13ba60;
        case 0x13ba54: goto L13ba54;
        case 0x13bbcc: goto L13bbcc;
        case 0x13bca8: goto L13bca8;
        case 0x13bcec: goto L13bcec;
        case 0x13bc54: goto L13bc54;
        case 0x13bc48: goto L13bc48;
        case 0x13bd48: goto L13bd48;
        case 0x13bd24: goto L13bd24;
        case 0x13bc3c: goto L13bc3c;
        case 0x13bda4: goto L13bda4;
        case 0x13be34: goto L13be34;
        case 0x13be60: goto L13be60;
        case 0x13bde0: goto L13bde0;
        case 0x13bdbc: goto L13bdbc;
        case 0x13bdb0: goto L13bdb0;
        case 0x13bf48: goto L13bf48;
        case 0x13bf5c: goto L13bf5c;
        case 0x13bfec: goto L13bfec;
        case 0x13c00c: goto L13c00c;
        case 0x13c02c: goto L13c02c;
        case 0x13bf68: goto L13bf68;
        case 0x13bf30: goto L13bf30;
        case 0x13c278: goto L13c278;
        case 0x13c2a0: goto L13c2a0;
        case 0x13c2c4: goto L13c2c4;
        case 0x13c2e8: goto L13c2e8;
        case 0x13c2fc: goto L13c2fc;
        case 0x13c310: goto L13c310;
        case 0x13c324: goto L13c324;
        case 0x13c338: goto L13c338;
        case 0x13c34c: goto L13c34c;
        case 0x13c360: goto L13c360;
        case 0x13c374: goto L13c374;
        case 0x13c388: goto L13c388;
        case 0x13c3a8: goto L13c3a8;
        case 0x13c200: goto L13c200;
        case 0x13c1f4: goto L13c1f4;
        case 0x13c3e8: goto L13c3e8;
        case 0x13c3dc: goto L13c3dc;
        default: break;
        }
        call.open(0x1d0, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        if (sd(r[5].ud[0]) < 0)
        {
            if (call.callGuest(8, 0x13b7a0, 0x13b8e8)) // CCloth::Clear
                return;
        L13b8e8:
        }
        else
        {
            r[22] = {};
            f[20] = DC_FIELD(CCloth, floorY, call.ram, r[21].uw[0]);
            r[18].ud[0] = 0x70000000;
            r[19] = r[18];
            r[16] = {};
            goto L13b950;
        L13b90c:
            r[17] = {};
            goto L13b93c;
        L13b918:
            r[6].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[21].uw[0] + r[6].uw[0]);
            r[5].ud[0] = sx(r[17].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            lq(call.ram, (r[3].uw[0] + 0x1110), &r[4]);
            r[3].ud[0] = sx(r[19].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            sq(call.ram, r[3].uw[0], &r[4]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13b93c:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13b918))
                    return;
                goto L13b918;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13b950:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13b90c))
                    return;
                goto L13b90c;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1000);
            r[4].ud[0] = sx(DC_FIELD(CCloth, anchorFrame, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x1281b0, 0x13b97c)) // C::GetLWMatrix
                    return;
            L13b97c:
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(r[21].uw[0] + 0x100);
                if (call.callGuest(8, 0x121588, 0x13b990)) // sceVu0ApplyMatrix
                    return;
            L13b990:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                r[6].ud[0] = sx(r[21].uw[0] + 0xf0);
                if (call.callGuest(8, 0x1217b8, 0x13b9a4)) // sceVu0SubVector
                    return;
            L13b9a4:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x13b450, 0x13b9b0)) // vuabs
                    return;
            L13b9b0:
                r[3].ud[0] = 0x41200000;
                f[1] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L13b9d8;
                }
                r[3].ud[0] = sx(DC_FIELD(CCloth, followFull, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                L13b9d8:
                    r[22].ud[0] = 1;
                }
                else
                {
                    f[1] = word(call, call.sp() + 0xb0);
                    f[0] = DC_FIELD(CCloth, followX, call.ram, r[21].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xb0) = f[0];
                    f[1] = word(call, call.sp() + 0xb4);
                    f[0] = DC_FIELD(CCloth, followY, call.ram, r[21].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xb4) = f[0];
                    f[1] = word(call, call.sp() + 0xb8);
                    f[0] = DC_FIELD(CCloth, followZ, call.ram, r[21].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xb8) = f[0];
                }
                f[0] = word(call, call.sp() + 0xa0);
                DC_FIELD(CCloth, anchorX, call.ram, r[21].uw[0]) = f[0];
                f[0] = word(call, call.sp() + 0xa4);
                DC_FIELD(CCloth, anchorY, call.ram, r[21].uw[0]) = f[0];
                f[0] = word(call, call.sp() + 0xa8);
                DC_FIELD(CCloth, anchorZ, call.ram, r[21].uw[0]) = f[0];
            }
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[3].ud[0] = sx(r[21].uw[0] + 0xe0);
            lq(call.ram, r[4].uw[0], &vf[1]);
            lq(call.ram, (r[4].uw[0] + 0x10), &vf[2]);
            lq(call.ram, (r[4].uw[0] + 0x20), &vf[3]);
            lq(call.ram, (r[4].uw[0] + 0x30), &vf[4]);
            lq(call.ram, r[3].uw[0], &vf[5]);
            r[17] = {};
            goto L13bb78;
        L13ba54:
            r[16] = {};
            goto L13bb64;
        L13ba60:
            r[5].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(r[17].uw[0] << 4);
            r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[21].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[6].ud[0] = sx(r[4].uw[0] + 0x4110);
            if (r[22].ud[0] != 0)
            {
                f[1] = word(call, r[7].uw[0]);
                f[0] = word(call, call.sp() + 0xb0);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[7].uw[0]) = f[0];
                f[1] = word(call, r[7].uw[0] + 0x4);
                f[0] = word(call, call.sp() + 0xb4);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[7].uw[0] + 0x4) = f[0];
                f[1] = word(call, r[7].uw[0] + 0x8);
                f[0] = word(call, call.sp() + 0xb8);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[7].uw[0] + 0x8) = f[0];
            }
            else
            {
                r[3].ud[0] = sx(DC_FIELD(CCloth, anchorFrame, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[4].uw[0] + 0x7550);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x110);
                    r[3].ud[0] = sx(call.sp() + 0xb0);
                    lq(call.ram, r[4].uw[0], &vf[13]);
                    lq(call.ram, r[7].uw[0], &vf[10]);
                    lq(call.ram, r[6].uw[0], &vf[11]);
                    lq(call.ram, r[3].uw[0], &vf[12]);
                    bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[13], 0), 15);
                    bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[13], 1), 15);
                    bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[13], 2), 15);
                    bozo::vu0::madd(call.ctx, vf[23], acc, vf[4], bozo::vu0::bc(vf[13], 3), 15);
                    bozo::vu0::add(call.ctx, vf[10], vf[0], bozo::vu0::bc(vf[0], 0), 1);
                    bozo::vu0::add(call.ctx, vf[11], vf[0], bozo::vu0::bc(vf[0], 0), 1);
                    sq(call.ram, r[5].uw[0], &vf[23]);
                    bozo::vu0::sub(call.ctx, vf[20], vf[23], vf[10], 15);
                    bozo::vu0::mul(call.ctx, acc, vf[12], bozo::vu0::bc(vf[0], 3), 15);
                    bozo::vu0::madd(call.ctx, vf[26], acc, vf[20], vf[5], 15);
                    bozo::vu0::mul(call.ctx, acc, vf[10], bozo::vu0::bc(vf[0], 3), 15);
                    bozo::vu0::madd(call.ctx, acc, acc, vf[11], bozo::vu0::bc(vf[0], 3), 15);
                    bozo::vu0::madd(call.ctx, vf[10], acc, vf[26], bozo::vu0::bc(vf[0], 3), 14);
                    bozo::vu0::mul(call.ctx, acc, vf[0], bozo::vu0::bc(vf[0], 0), 15);
                    bozo::vu0::msub(call.ctx, vf[11], acc, vf[26], bozo::vu0::bc(vf[0], 3), 14);
                    sq(call.ram, r[7].uw[0], &vf[10]);
                    sq(call.ram, r[6].uw[0], &vf[11]);
                    goto L13bb60;
                }
                f[1] = word(call, r[7].uw[0]);
                f[0] = word(call, r[6].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[7].uw[0]) = f[0];
                f[1] = word(call, r[6].uw[0] + 0x4);
                f[0] = word(call, r[7].uw[0] + 0x4);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[7].uw[0] + 0x4) = f[0];
                f[1] = word(call, r[6].uw[0] + 0x8);
                f[0] = word(call, r[7].uw[0] + 0x8);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[7].uw[0] + 0x8) = f[0];
            }
        L13bb60:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13bb64:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13ba60))
                    return;
                goto L13ba60;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13bb78:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13ba54))
                    return;
                goto L13ba54;
            }
            r[3].ud[0] = 0x250000;
            r[3].ud[0] = 0x2514c0;
            r[4].ud[0] = sx(call.sp() + 0x110);
            lq(call.ram, r[3].uw[0], &r[3]);
            sq(call.ram, r[4].uw[0], &r[3]);
            r[23] = r[18];
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] >> 2);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[18].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[3].ud[0] = 0x3f000000;
            word(call, call.sp() + 0x104) = r[3].uw[0];
            word(call, call.sp() + 0x108) = r[3].uw[0];
            r[17] = {};
            goto L13bc1c;
        L13bbcc:
            f[0] = DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = r[17].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
            f[0] = gpWord(call, -0x7f64);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = gpWord(call, -0x7f84);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[4].ud[0] = sx(r[3].uw[0] + r[23].uw[0]);
            word(call, r[4].uw[0] + 0x4) = f[0];
            f[1] = f[0];
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            word(call, r[4].uw[0] + 0x8) = f[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13bc1c:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bbcc))
                    return;
                goto L13bbcc;
            }
            r[20] = {};
            goto L13bd7c;
        L13bc3c:
            r[17] = {};
            goto L13bd04;
        L13bc48:
            r[16] = {};
            goto L13bcf0;
        L13bc54:
            r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[6].ud[0] = sx(r[16].uw[0] << 8);
                r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                r[5].ud[0] = sx(r[17].uw[0] << 4);
                r[4].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                r[3].ud[0] = 0x40000000;
                f[1] = r[3].uw[0];
                f[0] = word(call, r[4].uw[0] + 0x3110);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x100) = f[0];
                r[3].ud[0] = sx(r[19].uw[0] + r[6].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[3].ud[0] = sx(r[16].uw[0] - 0x2);
                r[3].ud[0] = sx(r[3].uw[0] << 8);
                r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[6].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x13b3e0, 0x13bca8)) // StretchBind2
                    return;
            L13bca8:
            }
            else
            {
                word(call, call.sp() + 0x100) = 0;
            }
            r[5].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(r[17].uw[0] << 4);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            f[0] = word(call, r[3].uw[0] + 0x3114);
            r[6].ud[0] = sx(r[23].uw[0] + r[4].uw[0]);
            word(call, r[6].uw[0]) = f[0];
            r[5].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] + 0x1);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[5].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x13b3e0, 0x13bcec)) // StretchBind2
                return;
        L13bcec:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13bcf0:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bc54))
                    return;
                goto L13bc54;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13bd04:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bc48))
                    return;
                goto L13bc48;
            }
            r[17] = {};
            goto L13bd68;
        L13bd24:
            r[3].ud[0] = sx(DC_FIELD(CCloth, anchorFrame, call.ram, r[21].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] << 8);
                r[4].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[5].ud[0] = sx(r[2].uw[0] + 0x110);
                if (call.callGuest(8, 0x121830, 0x13bd48)) // sceVu0CopyVector
                    return;
            L13bd48:
            }
            else
            {
                r[5].ud[0] = sx(r[17].uw[0] << 8);
                r[3].ud[0] = sx(r[21].uw[0] + r[5].uw[0]);
                lq(call.ram, (r[3].uw[0] + 0x7550), &r[4]);
                r[3].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
                sq(call.ram, r[3].uw[0], &r[4]);
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13bd68:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bd24))
                    return;
                goto L13bd24;
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L13bd7c:
            r[1].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (r[22].ud[0] == 0)
                {
                    if (call.checkpoint(32, 0x13bc3c))
                        return;
                    goto L13bc3c;
                }
            }
            r[4].ud[0] = sx(DC_FIELD(CCloth, bounds, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x13dc70, 0x13bda4)) // CBound::UpDate
                    return;
            }
        L13bda4:
            r[17].ud[0] = 1;
            goto L13bf00;
        L13bdb0:
            r[16] = {};
            goto L13beec;
        L13bdbc:
            r[20].ud[0] = sx(DC_FIELD(CCloth, bounds, call.ram, r[21].uw[0]));
            r[23] = {};
            f[21] = 0;
            word(call, call.sp() + 0x128) = 0;
            word(call, call.sp() + 0x124) = 0;
            word(call, call.sp() + 0x120) = 0;
            f[22] = f[21];
            goto L13be74;
        L13bde0:
            r[3].ud[0] = sx(r[16].uw[0] << 6);
            r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = 1;
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[4].ud[0] = sx(r[4].uw[0] << (r[3].uw[0] & 31));
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x7150));
            r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] << 8);
                r[3].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] << 4);
                r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[4] = r[20];
                r[6] = r[18];
                r[25].ud[0] = sx(word(call, r[20].uw[0] + 0x128));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc));
                if (call.callGuest(8, r[25].uw[0], 0x13be34))
                    return;
            L13be34:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    f[21] = bozo::fadd(call.ctx, f[21], f[0]);
                    r[4].ud[0] = sx(call.sp() + 0x120);
                    r[5] = r[4];
                    r[6] = r[18];
                    if (call.callGuest(8, 0x1217a0, 0x13be60)) // sceVu0AddVector
                        return;
                L13be60:
                    f[0] = word(call, r[20].uw[0] + 0x30);
                    f[22] = bozo::fadd(call.ctx, f[22], f[0]);
                    r[23].ud[0] = 1;
                }
            }
            r[20].ud[0] = sx(word(call, r[20].uw[0]));
        L13be74:
            if (r[20].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bde0))
                    return;
                goto L13bde0;
            }
            if (r[23].ud[0] != 0)
            {
                f[0] = word(call, call.sp() + 0x120);
                f[0] = bozo::fdiv(call.ctx, f[0], f[21]);
                r[5].ud[0] = sx(r[16].uw[0] << 8);
                r[3].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
                r[4].ud[0] = sx(r[17].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0]) = f[0];
                f[0] = word(call, call.sp() + 0x124);
                f[0] = bozo::fdiv(call.ctx, f[0], f[21]);
                word(call, r[3].uw[0] + 0x4) = f[0];
                f[0] = word(call, call.sp() + 0x128);
                f[0] = bozo::fdiv(call.ctx, f[0], f[21]);
                word(call, r[3].uw[0] + 0x8) = f[0];
                f[0] = bozo::fdiv(call.ctx, f[22], f[21]);
                r[3].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                word(call, r[3].uw[0] + 0x311c) = f[0];
            }
            else
            {
                r[5].ud[0] = 0xffffffffbf800000ull;
                r[3].ud[0] = sx(r[16].uw[0] << 8);
                r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(r[17].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0] + 0x311c) = r[5].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13beec:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bdbc))
                    return;
                goto L13bdbc;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13bf00:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bdb0))
                    return;
                goto L13bdb0;
            }
            r[3].ud[0] = 0x250000;
            r[3].ud[0] = 0x2514d0;
            r[4].ud[0] = sx(call.sp() + 0x130);
            lq(call.ram, r[3].uw[0], &r[3]);
            sq(call.ram, r[4].uw[0], &r[3]);
            r[16] = {};
            goto L13c1c8;
        L13bf30:
            r[4].ud[0] = sx(DC_FIELD(CCloth, wind, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x130);
                if (call.callGuest(8, 0x13b4f0, 0x13bf48)) // CWind::GetWindNoise
                    return;
            L13bf48:
                r[4].ud[0] = sx(call.sp() + 0x130);
                r[5] = r[4];
                f[12] = DC_FIELD(CCloth, windScale, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x1217e8, 0x13bf5c)) // sceVu0ScaleVector
                    return;
            }
        L13bf5c:
            r[17] = {};
            goto L13c1b4;
        L13bf68:
            r[4].ud[0] = sx(r[16].uw[0] << 8);
            r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[1] = word(call, r[5].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = word(call, r[2].uw[0] + 0x2110);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            f[0] = DC_FIELD(CCloth, forceX, call.ram, r[21].uw[0]);
            f[1] = bozo::fadd(call.ctx, f[0], f[1]);
            f[0] = word(call, r[2].uw[0] + 0x4110);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[2].uw[0] + 0x4110) = f[0];
            f[1] = word(call, r[5].uw[0] + 0x4);
            f[0] = word(call, r[2].uw[0] + 0x2114);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            f[0] = DC_FIELD(CCloth, forceY, call.ram, r[21].uw[0]);
            f[1] = bozo::fadd(call.ctx, f[0], f[1]);
            f[0] = word(call, r[2].uw[0] + 0x4114);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[2].uw[0] + 0x4114) = f[0];
            f[1] = word(call, r[5].uw[0] + 0x8);
            f[0] = word(call, r[2].uw[0] + 0x2118);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            f[0] = DC_FIELD(CCloth, forceZ, call.ram, r[21].uw[0]);
            f[1] = bozo::fadd(call.ctx, f[0], f[1]);
            f[0] = word(call, r[2].uw[0] + 0x4118);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[2].uw[0] + 0x4118) = f[0];
            r[4].ud[0] = sx(r[2].uw[0] + 0x2110);
            if (call.callGuest(8, 0x121830, 0x13bfec)) // sceVu0CopyVector
                return;
        L13bfec:
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = sx(r[2].uw[0] + 0x4110);
            if (call.callGuest(8, 0x121648, 0x13c00c)) // sceVu0Normalize
                return;
        L13c00c:
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = sx(r[2].uw[0] + 0x5110);
            if (call.callGuest(8, 0x121620, 0x13c02c)) // sceVu0InnerProduct
                return;
        L13c02c:
            f[1] = 0;
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L13c054;
            }
            r[3].ud[0] = 0xffffffffbf800000ull;
            f[1] = r[3].uw[0];
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        L13c054:
            f[3] = gpWord(call, -0x7f60);
            r[3].ud[0] = 0x3f800000;
            f[2] = r[3].uw[0];
            f[1] = bozo::fsub(call.ctx, f[2], f[0]);
            f[3] = bozo::fadd(call.ctx, f[3], f[1]);
            {
                const bool c = bozo::ps2f::le(f[3], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L13c080;
            }
            f[3] = f[2];
        L13c080:
            r[3].ud[0] = sx(r[16].uw[0] << 8);
            r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            f[2] = word(call, r[3].uw[0] + 0x4110);
            f[1] = word(call, call.sp() + 0x130);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            f[1] = bozo::fadd(call.ctx, f[2], f[1]);
            word(call, r[3].uw[0] + 0x4110) = f[1];
            f[2] = word(call, r[3].uw[0] + 0x4114);
            f[1] = word(call, call.sp() + 0x134);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            f[1] = bozo::fadd(call.ctx, f[2], f[1]);
            word(call, r[3].uw[0] + 0x4114) = f[1];
            f[2] = word(call, r[3].uw[0] + 0x4118);
            f[1] = word(call, call.sp() + 0x138);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = bozo::fadd(call.ctx, f[2], f[0]);
            word(call, r[3].uw[0] + 0x4118) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x4110);
            f[0] = bozo::fmul(call.ctx, f[0], f[3]);
            word(call, r[3].uw[0] + 0x4110) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x4114);
            f[0] = bozo::fmul(call.ctx, f[0], f[3]);
            word(call, r[3].uw[0] + 0x4114) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x4118);
            f[0] = bozo::fmul(call.ctx, f[0], f[3]);
            word(call, r[3].uw[0] + 0x4118) = f[0];
            if (r[22].ud[0] != 0)
            {
                word(call, r[3].uw[0] + 0x4110) = 0;
                word(call, r[3].uw[0] + 0x4114) = 0;
                word(call, r[3].uw[0] + 0x4118) = 0;
            }
            else
            {
                f[1] = word(call, r[3].uw[0] + 0x311c);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L13c154;
                }
                f[0] = word(call, r[3].uw[0] + 0x4110);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                word(call, r[3].uw[0] + 0x4110) = f[0];
                f[1] = word(call, r[3].uw[0] + 0x4114);
                f[0] = word(call, r[3].uw[0] + 0x311c);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[3].uw[0] + 0x4114) = f[0];
                f[1] = word(call, r[3].uw[0] + 0x4118);
                f[0] = word(call, r[3].uw[0] + 0x311c);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[3].uw[0] + 0x4118) = f[0];
            L13c154:
                r[6].ud[0] = sx(r[16].uw[0] << 8);
                r[3].ud[0] = sx(r[6].uw[0] + r[19].uw[0]);
                r[5].ud[0] = sx(r[17].uw[0] << 4);
                r[4].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                f[0] = word(call, r[4].uw[0] + 0x4);
                {
                    const bool c = bozo::ps2f::le(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L13c1b0;
                }
                r[3].ud[0] = sx(DC_FIELD(CCloth, floorOn, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    word(call, r[4].uw[0] + 0x4) = f[20];
                    r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                    r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                    f[1] = word(call, r[3].uw[0] + 0x4110);
                    f[0] = gpWord(call, -0x7f78);
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    word(call, r[3].uw[0] + 0x4110) = f[0];
                    f[1] = word(call, r[3].uw[0] + 0x4118);
                    f[0] = gpWord(call, -0x7f78);
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    word(call, r[3].uw[0] + 0x4118) = f[0];
                }
            }
        L13c1b0:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13c1b4:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bf68))
                    return;
                goto L13bf68;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13c1c8:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13bf30))
                    return;
                goto L13bf30;
            }
            word(call, call.sp() + 0x18c) = 0;
            word(call, call.sp() + 0x188) = 0;
            word(call, call.sp() + 0x184) = 0;
            word(call, call.sp() + 0x180) = 0;
            r[17] = {};
            goto L13c3c0;
        L13c1f4:
            r[16] = {};
            goto L13c3ac;
        L13c200:
            r[4].ud[0] = sx(r[16].uw[0] + 0x1);
            r[22].ud[0] = sx(r[16].uw[0] - 0x1);
            r[18].ud[0] = sx(r[17].uw[0] - 0x1);
            r[20].ud[0] = sx(r[17].uw[0] + 0x1);
            if (sd(r[22].ud[0]) < 0)
            {
                r[22] = {};
            }
            if (sd(r[18].ud[0]) < 0)
            {
                r[18] = {};
            }
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(r[3].uw[0] - 0x1);
            }
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[2].ud[0] = sd(r[20].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[20].ud[0] = sx(r[3].uw[0] - 0x1);
            }
            r[2].ud[0] = sx(r[4].uw[0] << 8);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x140);
            if (call.callGuest(8, 0x1217b8, 0x13c278)) // sceVu0SubVector
                return;
        L13c278:
            r[2].ud[0] = sx(r[22].uw[0] << 8);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x1217b8, 0x13c2a0)) // sceVu0SubVector
                return;
        L13c2a0:
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[18].uw[0] << 4);
            r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[6].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x160);
            if (call.callGuest(8, 0x1217b8, 0x13c2c4)) // sceVu0SubVector
                return;
        L13c2c4:
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[20].uw[0] << 4);
            r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[6].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x170);
            if (call.callGuest(8, 0x1217b8, 0x13c2e8)) // sceVu0SubVector
                return;
        L13c2e8:
            r[4].ud[0] = sx(call.sp() + 0x190);
            r[5].ud[0] = sx(call.sp() + 0x170);
            r[6].ud[0] = sx(call.sp() + 0x140);
            if (call.callGuest(8, 0x121600, 0x13c2fc)) // sceVu0OuterProduct
                return;
        L13c2fc:
            r[4].ud[0] = sx(call.sp() + 0x1a0);
            r[5].ud[0] = sx(call.sp() + 0x150);
            r[6].ud[0] = sx(call.sp() + 0x170);
            if (call.callGuest(8, 0x121600, 0x13c310)) // sceVu0OuterProduct
                return;
        L13c310:
            r[4].ud[0] = sx(call.sp() + 0x1b0);
            r[5].ud[0] = sx(call.sp() + 0x160);
            r[6].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x121600, 0x13c324)) // sceVu0OuterProduct
                return;
        L13c324:
            r[4].ud[0] = sx(call.sp() + 0x1c0);
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0x160);
            if (call.callGuest(8, 0x121600, 0x13c338)) // sceVu0OuterProduct
                return;
        L13c338:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5].ud[0] = sx(call.sp() + 0x190);
            r[6].ud[0] = sx(call.sp() + 0x1a0);
            if (call.callGuest(8, 0x1217a0, 0x13c34c)) // sceVu0AddVector
                return;
        L13c34c:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5] = r[4];
            r[6].ud[0] = sx(call.sp() + 0x1b0);
            if (call.callGuest(8, 0x1217a0, 0x13c360)) // sceVu0AddVector
                return;
        L13c360:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5] = r[4];
            r[6].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x1217a0, 0x13c374)) // sceVu0AddVector
                return;
        L13c374:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5] = r[4];
            f[12] = DC_FIELD(CCloth, normalScale, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x1217e8, 0x13c388)) // sceVu0ScaleVector
                return;
        L13c388:
            r[2].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x5110);
            r[5].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x121648, 0x13c3a8)) // sceVu0Normalize
                return;
        L13c3a8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13c3ac:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13c200))
                    return;
                goto L13c200;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13c3c0:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13c1f4))
                    return;
                goto L13c1f4;
            }
            r[16] = {};
            goto L13c420;
        L13c3dc:
            r[17] = {};
            goto L13c40c;
        L13c3e8:
            r[6].ud[0] = sx(r[16].uw[0] << 8);
            r[3].ud[0] = sx(r[19].uw[0] + r[6].uw[0]);
            r[5].ud[0] = sx(r[17].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            lq(call.ram, r[3].uw[0], &r[4]);
            r[3].ud[0] = sx(r[21].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            sq(call.ram, (r[3].uw[0] + 0x1110), &r[4]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13c40c:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13c3e8))
                    return;
                goto L13c3e8;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L13c420:
            r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[21].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13c3dc))
                    return;
                goto L13c3dc;
            }
        }
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x13b8a0, 0x13b8e8, 0x13b918, 0x13b90c, 0x13b97c, 0x13b990, 0x13b9a4, 0x13b9b0, 0x13ba60, 0x13ba54,
               0x13bbcc, 0x13bca8, 0x13bcec, 0x13bc54, 0x13bc48, 0x13bd48, 0x13bd24, 0x13bc3c, 0x13bda4, 0x13be34,
               0x13be60, 0x13bde0, 0x13bdbc, 0x13bdb0, 0x13bf48, 0x13bf5c, 0x13bfec, 0x13c00c, 0x13c02c, 0x13bf68,
               0x13bf30, 0x13c278, 0x13c2a0, 0x13c2c4, 0x13c2e8, 0x13c2fc, 0x13c310, 0x13c324, 0x13c338, 0x13c34c,
               0x13c360, 0x13c374, 0x13c388, 0x13c3a8, 0x13c200, 0x13c1f4, 0x13c3e8, 0x13c3dc);

    // CCloth::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_ROUTINE(0x13c530, "DrawVu1__6CClothFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13c588: goto L13c588;
        case 0x13c5c4: goto L13c5c4;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[11];
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
        if (call.callGuest(8, 0x13c5f0, 0x13c588)) // CCloth::CreateVUData
            return;
    L13c588:
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
        DC_FIELD(CCloth, vuData, call.ram, r[22].uw[0]) = r[2].uw[0];
        r[4] = r[22];
        r[5] = r[21];
        r[6] = r[20];
        r[7] = r[19];
        r[8] = r[18];
        r[9] = r[17];
        r[10] = r[16];
        r[11] = {};
        if (call.callGuest(8, 0x134bc0, 0x13c5c4)) // CVisualVu1::DrawVu1
            return;
    L13c5c4:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x13c530, 0x13c588, 0x13c5c4);

    // CCloth::InitParam(): it calls sceVu0CopyVector.
    DC_ROUTINE(0x13c9b0, "InitParam__6CClothFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x13cac0: goto L13cac0;
        case 0x13cad0: goto L13cad0;
        case 0x13cae0: goto L13cae0;
        case 0x13caf0: goto L13caf0;
        case 0x13cb00: goto L13cb00;
        case 0x13cb10: goto L13cb10;
        case 0x13cb20: goto L13cb20;
        case 0x13ca88: goto L13ca88;
        case 0x13ca7c: goto L13ca7c;
        default: break;
        }
        call.open(0x60, saves);
        r[18] = r[4];
        r[3].ud[0] = 0x10;
        DC_FIELD(CCloth, rows, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCloth, columns, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CCloth, word34, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCloth, word20, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, word28, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, word24, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, anchorFrame, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, word40, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, word00, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, wind, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, windScale, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCloth, floorY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, anchorX, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, anchorY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, anchorZ, call.ram, r[4].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f80);
        DC_FIELD(CCloth, pinPullX, call.ram, r[4].uw[0]) = f[0];
        f[0] = gpWord(call, -0x7f80);
        DC_FIELD(CCloth, pinPullY, call.ram, r[4].uw[0]) = f[0];
        f[0] = gpWord(call, -0x7f80);
        DC_FIELD(CCloth, pinPullZ, call.ram, r[4].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7f7c);
        DC_FIELD(CCloth, followX, call.ram, r[4].uw[0]) = f[1];
        f[0] = gpWord(call, -0x7f78);
        DC_FIELD(CCloth, followY, call.ram, r[4].uw[0]) = f[0];
        DC_FIELD(CCloth, followZ, call.ram, r[4].uw[0]) = f[1];
        DC_FIELD(CCloth, forceX, call.ram, r[4].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f74);
        DC_FIELD(CCloth, forceY, call.ram, r[4].uw[0]) = f[0];
        DC_FIELD(CCloth, forceZ, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCloth, normalScale, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCloth, followFull, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 1;
        DC_FIELD(CCloth, floorOn, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x251530;
        r[4].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[16] = {};
        goto L13cb38;
    L13ca7c:
        r[17] = {};
        goto L13cb24;
    L13ca88:
        r[4].ud[0] = 0xffff;
        r[2].ud[0] = sx(r[16].uw[0] << 6);
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0] + 0x7150) = r[4].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 8);
        r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[19].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[19].uw[0] + 0x110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13cac0)) // sceVu0CopyVector
            return;
    L13cac0:
        r[4].ud[0] = sx(r[19].uw[0] + 0x1110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13cad0)) // sceVu0CopyVector
            return;
    L13cad0:
        r[4].ud[0] = sx(r[19].uw[0] + 0x2110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13cae0)) // sceVu0CopyVector
            return;
    L13cae0:
        r[4].ud[0] = sx(r[19].uw[0] + 0x3110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13caf0)) // sceVu0CopyVector
            return;
    L13caf0:
        r[4].ud[0] = sx(r[19].uw[0] + 0x4110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13cb00)) // sceVu0CopyVector
            return;
    L13cb00:
        r[4].ud[0] = sx(r[19].uw[0] + 0x5110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13cb10)) // sceVu0CopyVector
            return;
    L13cb10:
        r[4].ud[0] = sx(r[19].uw[0] + 0x6110);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x13cb20)) // sceVu0CopyVector
            return;
    L13cb20:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13cb24:
        r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[18].uw[0]));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13ca88))
                return;
            goto L13ca88;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L13cb38:
        r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[18].uw[0]));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13ca7c))
                return;
            goto L13ca7c;
        }
        DC_FIELD(CCloth, bounds, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(CCloth, byte94, call.ram, r[18].uw[0]) = static_cast<uint8_t>(0);
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x13c9b0, 0x13cac0, 0x13cad0, 0x13cae0, 0x13caf0, 0x13cb00, 0x13cb10, 0x13cb20, 0x13ca88, 0x13ca7c);

    // CBound::InCheck(float *, float *): it calls sceVu0ApplyMatrix, vuabs.
    DC_ROUTINE(0x13d250, "InCheck__6CBoundFPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13d2ac: goto L13d2ac;
        case 0x13d3b0: goto L13d3b0;
        case 0x13d458: goto L13d458;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[6];
        f[1] = word(call, r[5].uw[0]);
        f[0] = DC_FIELD(CBound, centerX, call.ram, r[4].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[6].uw[0]) = f[0];
        f[1] = word(call, r[5].uw[0] + 0x4);
        f[0] = DC_FIELD(CBound, centerY, call.ram, r[4].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[6].uw[0] + 0x4) = f[0];
        f[1] = word(call, r[5].uw[0] + 0x8);
        f[0] = DC_FIELD(CBound, centerZ, call.ram, r[4].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[6].uw[0] + 0x8) = f[0];
        word(call, r[6].uw[0] + 0xc) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(r[17].uw[0] + 0x80);
        if (call.callGuest(8, 0x121588, 0x13d2ac)) // sceVu0ApplyMatrix
            return;
    L13d2ac:
        f[1] = word(call, r[16].uw[0]);
        f[0] = DC_FIELD(CBound, sizeX, call.ram, r[17].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d2d0;
        }
        r[2] = {};
        goto L13d4a0;
    L13d2d0:
        f[3] = word(call, r[16].uw[0] + 0x4);
        f[2] = DC_FIELD(CBound, sizeY, call.ram, r[17].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[3], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L13d2f4;
        }
        r[2] = {};
        goto L13d4a0;
    L13d2f4:
        f[5] = word(call, r[16].uw[0] + 0x8);
        f[4] = DC_FIELD(CBound, sizeZ, call.ram, r[17].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[5], f[4]);
            call.leaveCondition(c);
            if (c)
                goto L13d318;
        }
        r[2] = {};
        goto L13d4a0;
    L13d318:
        f[0] = f[0] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13d338;
        }
        r[2] = {};
        goto L13d4a0;
    L13d338:
        f[0] = f[2] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::lt(f[3], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13d358;
        }
        r[2] = {};
        goto L13d4a0;
    L13d358:
        f[0] = f[4] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::lt(f[5], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13d378;
        }
        r[2] = {};
        goto L13d4a0;
    L13d378:
        f[0] = DC_FIELD(CBound, invSizeX, call.ram, r[17].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[16].uw[0] + 0x4);
        f[0] = DC_FIELD(CBound, invSizeY, call.ram, r[17].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0x4) = f[0];
        f[1] = word(call, r[16].uw[0] + 0x8);
        f[0] = DC_FIELD(CBound, invSizeZ, call.ram, r[17].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0x8) = f[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x13b450, 0x13d3b0)) // vuabs
            return;
    L13d3b0:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L13d49c;
        }
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13d404;
        }
        f[0] = DC_FIELD(CBound, sizeX, call.ram, r[17].uw[0]);
        word(call, r[16].uw[0]) = f[0];
        f[0] = DC_FIELD(CBound, sizeY, call.ram, r[17].uw[0]);
        word(call, r[16].uw[0] + 0x4) = f[0];
        f[0] = DC_FIELD(CBound, sizeZ, call.ram, r[17].uw[0]);
        word(call, r[16].uw[0] + 0x8) = f[0];
        goto L13d440;
    L13d404:
        f[2] = word(call, r[16].uw[0]);
        f[1] = DC_FIELD(CBound, sizeX, call.ram, r[17].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[2], f[1]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[1];
        f[2] = word(call, r[16].uw[0] + 0x4);
        f[1] = DC_FIELD(CBound, sizeY, call.ram, r[17].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[2], f[1]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0x4) = f[1];
        f[2] = word(call, r[16].uw[0] + 0x8);
        f[1] = DC_FIELD(CBound, sizeZ, call.ram, r[17].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[2], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0x8) = f[0];
    L13d440:
        word(call, r[16].uw[0] + 0xc) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(r[17].uw[0] + 0x40);
        r[6] = r[16];
        if (call.callGuest(8, 0x121588, 0x13d458)) // sceVu0ApplyMatrix
            return;
    L13d458:
        f[1] = DC_FIELD(CBound, centerX, call.ram, r[17].uw[0]);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = DC_FIELD(CBound, centerY, call.ram, r[17].uw[0]);
        f[0] = word(call, r[16].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x4) = f[0];
        f[1] = DC_FIELD(CBound, centerZ, call.ram, r[17].uw[0]);
        f[0] = word(call, r[16].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x8) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[16].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto L13d4a0;
    L13d49c:
        r[2] = {};
    L13d4a0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x13d250, 0x13d2ac, 0x13d3b0, 0x13d458);

    // CBound::SetDir(CFrame *, float *, float *, float *, float, float): it calls CBound::ChangeDir.
    DC_ROUTINE(0x13d4c0, "SetDir__6CBoundFP6CFramePfPfPfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13d504: goto L13d504;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[21] = f[12];
        f[20] = f[13];
        r[2].ud[0] = 1;
        DC_FIELD(CBound, attached, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CBound, frame, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CBound, frame2, call.ram, r[4].uw[0]) = 0;
        r[5] = r[6];
        r[6] = r[7];
        r[7] = r[8];
        if (call.callGuest(8, 0x13d5c0, 0x13d504)) // CBound::ChangeDir
            return;
    L13d504:
        f[2] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]) = f[21];
        DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]) = f[20];
        DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]) = f[2];
        f[1] = DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d544;
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[21]);
        DC_FIELD(CBound, invSizeX, call.ram, r[16].uw[0]) = f[0];
    L13d544:
        f[1] = DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d574;
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        DC_FIELD(CBound, invSizeY, call.ram, r[16].uw[0]) = f[0];
    L13d574:
        f[1] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d5a4;
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        DC_FIELD(CBound, invSizeZ, call.ram, r[16].uw[0]) = f[0];
    L13d5a4:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x13d4c0, 0x13d504);

    // CBound::ChangeDir(float *, float *, float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x13d5c0, "ChangeDir__6CBoundFPfPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13d5ec: goto L13d5ec;
        case 0x13d5fc: goto L13d5fc;
        case 0x13d60c: goto L13d60c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[6];
        r[16] = r[7];
        r[4].ud[0] = sx(r[18].uw[0] + 0xf0);
        if (call.callGuest(8, 0x121830, 0x13d5ec)) // sceVu0CopyVector
            return;
    L13d5ec:
        r[4].ud[0] = sx(r[18].uw[0] + 0x100);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x13d5fc)) // sceVu0CopyVector
            return;
    L13d5fc:
        r[4].ud[0] = sx(r[18].uw[0] + 0x110);
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x13d60c)) // sceVu0CopyVector
            return;
    L13d60c:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x13d5c0, 0x13d5ec, 0x13d5fc, 0x13d60c);

    // CBound::UpDateDir(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0SubVector, sceVu0CopyVector,
    // CBound::SetDir.
    DC_ROUTINE(0x13d630, "UpDateDir__6CBoundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13d658: goto L13d658;
        case 0x13d66c: goto L13d66c;
        case 0x13d680: goto L13d680;
        case 0x13d698: goto L13d698;
        case 0x13d6ac: goto L13d6ac;
        case 0x13d70c: goto L13d70c;
        case 0x13d720: goto L13d720;
        case 0x13d77c: goto L13d77c;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CBound, frame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1281b0, 0x13d658)) // C::GetLWMatrix
                return;
        L13d658:
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(r[16].uw[0] + 0xf0);
            if (call.callGuest(8, 0x121588, 0x13d66c)) // sceVu0ApplyMatrix
                return;
        L13d66c:
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(r[16].uw[0] + 0x100);
            if (call.callGuest(8, 0x121588, 0x13d680)) // sceVu0ApplyMatrix
                return;
        L13d680:
            DC_FIELD(CBound, upW, call.ram, r[16].uw[0]) = 0;
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(r[16].uw[0] + 0x110);
            if (call.callGuest(8, 0x121588, 0x13d698)) // sceVu0ApplyMatrix
                return;
        L13d698:
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1217b8, 0x13d6ac)) // sceVu0SubVector
                return;
        L13d6ac:
            f[1] = word(call, call.sp() + 0x30);
            f[0] = word(call, call.sp() + 0x40);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x40000000;
            f[2] = r[2].uw[0];
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            DC_FIELD(CBound, centerX, call.ram, r[16].uw[0]) = f[0];
            f[1] = word(call, call.sp() + 0x34);
            f[0] = word(call, call.sp() + 0x44);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            DC_FIELD(CBound, centerY, call.ram, r[16].uw[0]) = f[0];
            f[1] = word(call, call.sp() + 0x38);
            f[0] = word(call, call.sp() + 0x48);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            DC_FIELD(CBound, centerZ, call.ram, r[16].uw[0]) = f[0];
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(r[16].uw[0] + 0x110);
            if (call.callGuest(8, 0x121830, 0x13d70c)) // sceVu0CopyVector
                return;
        L13d70c:
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5].ud[0] = sx(r[16].uw[0] + 0xf0);
            r[6].ud[0] = sx(r[16].uw[0] + 0x100);
            if (call.callGuest(8, 0x1217b8, 0x13d720)) // sceVu0SubVector
                return;
        L13d720:
            f[1] = DC_FIELD(CBound, endAX, call.ram, r[16].uw[0]);
            f[0] = DC_FIELD(CBound, endBX, call.ram, r[16].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x40000000;
            f[2] = r[2].uw[0];
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            DC_FIELD(CBound, centerX, call.ram, r[16].uw[0]) = f[0];
            f[1] = DC_FIELD(CBound, endAY, call.ram, r[16].uw[0]);
            f[0] = DC_FIELD(CBound, endBY, call.ram, r[16].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            DC_FIELD(CBound, centerY, call.ram, r[16].uw[0]) = f[0];
            f[1] = DC_FIELD(CBound, endAZ, call.ram, r[16].uw[0]);
            f[0] = DC_FIELD(CBound, endBZ, call.ram, r[16].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            DC_FIELD(CBound, centerZ, call.ram, r[16].uw[0]) = f[0];
        }
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x13d840, 0x13d77c)) // CBound::SetDir
            return;
    L13d77c:
        f[4] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        f[3] = DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]);
        f[2] = DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]);
        DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]) = f[2];
        DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]) = f[3];
        DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]) = f[4];
        f[1] = DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d7c4;
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        DC_FIELD(CBound, invSizeX, call.ram, r[16].uw[0]) = f[0];
    L13d7c4:
        f[1] = DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d7f4;
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[3]);
        DC_FIELD(CBound, invSizeY, call.ram, r[16].uw[0]) = f[0];
    L13d7f4:
        f[1] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13d824;
        }
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[4]);
        DC_FIELD(CBound, invSizeZ, call.ram, r[16].uw[0]) = f[0];
    L13d824:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x13d630, 0x13d658, 0x13d66c, 0x13d680, 0x13d698, 0x13d6ac, 0x13d70c, 0x13d720, 0x13d77c);

    // CBound::SetDir(float *): it calls sceVu0Normalize, vuabs, sceVu0UnitMatrix, sceVu0TransposeMatrix.
    DC_ROUTINE(0x13d8a0, "SetDir__6CBoundFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13d8cc: goto L13d8cc;
        case 0x13d8d8: goto L13d8d8;
        case 0x13d8ec: goto L13d8ec;
        case 0x13d964: goto L13d964;
        case 0x13d9c4: goto L13d9c4;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0xd0);
        if (call.callGuest(8, 0x121648, 0x13d8cc)) // sceVu0Normalize
            return;
    L13d8cc:
        r[4].ud[0] = sx(r[16].uw[0] + 0xd0);
        if (call.callGuest(8, 0x13b450, 0x13d8d8)) // vuabs
            return;
    L13d8d8:
        f[2] = f[0];
        f[1] = DC_FIELD(CBound, dirY, call.ram, r[16].uw[0]);
        DC_FIELD(CBound, dirY, call.ram, r[16].uw[0]) = 0;
        if (call.callGuest(8, 0x13b450, 0x13d8ec)) // vuabs
            return;
    L13d8ec:
        DC_FIELD(CBound, dirY, call.ram, r[16].uw[0]) = f[1];
        f[21] = 0;
        {
            const bool c = bozo::ps2f::eq(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13d918;
        }
        r[2].ud[0] = 0x3f800000;
        f[20] = r[2].uw[0];
        goto L13d92c;
    L13d918:
        f[1] = DC_FIELD(CBound, dirZ, call.ram, r[16].uw[0]);
        f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[1] = DC_FIELD(CBound, dirX, call.ram, r[16].uw[0]);
        f[1] = f[1] ^ 0x80000000;
        f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
    L13d92c:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L13d94c;
        }
        r[2].ud[0] = 0x3f800000;
        f[2] = r[2].uw[0];
    L13d94c:
        f[22] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = DC_FIELD(CBound, dirY, call.ram, r[16].uw[0]);
        f[23] = bozo::fdiv(call.ctx, f[0], f[2]);
        r[4].ud[0] = sx(r[16].uw[0] + 0x80);
        if (call.callGuest(8, 0x1218a8, 0x13d964)) // sceVu0UnitMatrix
            return;
    L13d964:
        DC_FIELD(CBound, m00, call.ram, r[16].uw[0]) = f[20];
        f[0] = f[21] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[0], f[23]);
        DC_FIELD(CBound, m01, call.ram, r[16].uw[0]) = f[0];
        f[0] = bozo::fmul(call.ctx, f[21], f[22]);
        DC_FIELD(CBound, m02, call.ram, r[16].uw[0]) = f[0];
        DC_FIELD(CBound, m03, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CBound, m10, call.ram, r[16].uw[0]) = 0;
        f[0] = f[22] ^ 0x80000000;
        DC_FIELD(CBound, m11, call.ram, r[16].uw[0]) = f[0];
        f[0] = f[23] ^ 0x80000000;
        DC_FIELD(CBound, m12, call.ram, r[16].uw[0]) = f[0];
        DC_FIELD(CBound, m13, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CBound, m20, call.ram, r[16].uw[0]) = f[21];
        f[0] = bozo::fmul(call.ctx, f[20], f[23]);
        DC_FIELD(CBound, m21, call.ram, r[16].uw[0]) = f[0];
        f[0] = f[20] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[0], f[22]);
        DC_FIELD(CBound, m22, call.ram, r[16].uw[0]) = f[0];
        DC_FIELD(CBound, m23, call.ram, r[16].uw[0]) = 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x40);
        r[5].ud[0] = sx(r[16].uw[0] + 0x80);
        if (call.callGuest(8, 0x121680, 0x13d9c4)) // sceVu0TransposeMatrix
            return;
    L13d9c4:
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x13d8a0, 0x13d8cc, 0x13d8d8, 0x13d8ec, 0x13d964, 0x13d9c4);

    // CBound::UpDateDirPos(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector, sceVu0SubVector,
    // sceVu0ScaleVector, sceVu0AddVector, CBound::SetDir.
    DC_ROUTINE(0x13d9f0, "UpDateDirPos__6CBoundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13da24: goto L13da24;
        case 0x13da38: goto L13da38;
        case 0x13da50: goto L13da50;
        case 0x13da74: goto L13da74;
        case 0x13da88: goto L13da88;
        case 0x13daa0: goto L13daa0;
        case 0x13dafc: goto L13dafc;
        case 0x13db30: goto L13db30;
        case 0x13db64: goto L13db64;
        case 0x13db78: goto L13db78;
        case 0x13db8c: goto L13db8c;
        case 0x13dba0: goto L13dba0;
        case 0x13dc58: goto L13dc58;
        default: break;
        }
        call.open(0xb0, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CBound, frame, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            DC_FIELD(CBound, endAW, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CBound, frame, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x1281b0, 0x13da24)) // C::GetLWMatrix
                return;
        L13da24:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[6].ud[0] = sx(r[16].uw[0] + 0xf0);
            if (call.callGuest(8, 0x121588, 0x13da38)) // sceVu0ApplyMatrix
                return;
        L13da38:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(r[16].uw[0] + 0xf0);
            if (call.callGuest(8, 0x121830, 0x13da50)) // sceVu0CopyVector
                return;
        }
    L13da50:
        r[2].ud[0] = sx(DC_FIELD(CBound, frame2, call.ram, r[16].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            DC_FIELD(CBound, endBW, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CBound, frame2, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x1281b0, 0x13da74)) // C::GetLWMatrix
                return;
        L13da74:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[6].ud[0] = sx(r[16].uw[0] + 0x100);
            if (call.callGuest(8, 0x121588, 0x13da88)) // sceVu0ApplyMatrix
                return;
        L13da88:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(r[16].uw[0] + 0x100);
            if (call.callGuest(8, 0x121830, 0x13daa0)) // sceVu0CopyVector
                return;
        }
    L13daa0:
        f[1] = word(call, call.sp() + 0x60);
        f[0] = word(call, call.sp() + 0x70);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f000000;
        f[2] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        DC_FIELD(CBound, centerX, call.ram, r[16].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x64);
        f[0] = word(call, call.sp() + 0x74);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        DC_FIELD(CBound, centerY, call.ram, r[16].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x68);
        f[0] = word(call, call.sp() + 0x78);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        DC_FIELD(CBound, centerZ, call.ram, r[16].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1217b8, 0x13dafc)) // sceVu0SubVector
            return;
    L13dafc:
        f[1] = DC_FIELD(CBound, stretchA, call.ram, r[16].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1217e8, 0x13db30)) // sceVu0ScaleVector
            return;
    L13db30:
        f[1] = DC_FIELD(CBound, stretchB, call.ram, r[16].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1217e8, 0x13db64)) // sceVu0ScaleVector
            return;
    L13db64:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1217a0, 0x13db78)) // sceVu0AddVector
            return;
    L13db78:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1217b8, 0x13db8c)) // sceVu0SubVector
            return;
    L13db8c:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1217b8, 0x13dba0)) // sceVu0SubVector
            return;
    L13dba0:
        f[4] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        f[3] = DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]);
        f[2] = DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]);
        DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]) = f[2];
        DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]) = f[3];
        DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]) = f[4];
        f[1] = DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13dbe8;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        DC_FIELD(CBound, invSizeX, call.ram, r[16].uw[0]) = f[0];
    L13dbe8:
        f[1] = DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13dc18;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[3]);
        DC_FIELD(CBound, invSizeY, call.ram, r[16].uw[0]) = f[0];
    L13dc18:
        f[1] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13dc48;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[4]);
        DC_FIELD(CBound, invSizeZ, call.ram, r[16].uw[0]) = f[0];
    L13dc48:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x13d8a0, 0x13dc58)) // CBound::SetDir
            return;
    L13dc58:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x13d9f0, 0x13da24, 0x13da38, 0x13da50, 0x13da74, 0x13da88, 0x13daa0, 0x13dafc, 0x13db30, 0x13db64,
               0x13db78, 0x13db8c, 0x13dba0, 0x13dc58);

    // CBound::InitParam(): it calls sceVu0CopyVector.
    DC_ROUTINE(0x13dcf0, "InitParam__6CBoundFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13dd3c: goto L13dd3c;
        case 0x13dd4c: goto L13dd4c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(CBound, centerX, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CBound, centerY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CBound, centerZ, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(CBound, centerW, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CBound, word00, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CBound, word04, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x3f000000;
        DC_FIELD(CBound, word30, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CBound, frame2, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CBound, frame, call.ram, r[4].uw[0]) = 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0xf0);
        r[5].ud[0] = sx(r[16].uw[0] + 0xc0);
        if (call.callGuest(8, 0x121830, 0x13dd3c)) // sceVu0CopyVector
            return;
    L13dd3c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x100);
        r[5].ud[0] = sx(r[16].uw[0] + 0xc0);
        if (call.callGuest(8, 0x121830, 0x13dd4c)) // sceVu0CopyVector
            return;
    L13dd4c:
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CBound, stretchB, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(CBound, stretchA, call.ram, r[16].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13dcf0, 0x13dd3c, 0x13dd4c);

    // CBound::Sizeof(): a leaf (no calls).
    DC_ROUTINE(0x13de90, "Sizeof__6CBoundFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x130;
        return;
    }

    // CMap::SetObject(int, CFrameVu1 *, int, int): it calls CObjectFrame::SetFrame.
    DC_ROUTINE(0x143870, "SetObject__4CMapFiP9CFrameVu1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1438cc: goto L1438cc;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (sd(r[5].ud[0]) >= 0)
                goto L14389c;
        }
        r[2] = {};
        goto L1438d0;
    L14389c:
        r[2].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0] + 0x268) = r[8].uw[0];
        word(call, r[2].uw[0] + 0x264) = r[7].uw[0];
        r[16].ud[0] = sx(r[2].uw[0] + 0x180);
        r[4] = r[16];
        r[5] = r[6];
        r[6] = {};
        if (call.callGuest(8, 0x1570c0, 0x1438cc)) // CObject::SetFrame
            return;
    L1438cc:
        r[2] = r[16];
    L1438d0:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143870, 0x1438cc);

    // CMap::SetObject(CFrameVu1 *, int, int): it calls CMap::SetObject.
    DC_ROUTINE(0x1438f0, "SetObject__4CMapFP9CFrameVu1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x143910: goto L143910;
        case 0x143964: goto L143964;
        default: break;
        }
        call.open(0x10, saves);
        r[9] = r[5];
        r[3] = r[6];
        r[8] = r[7];
        r[5] = {};
        goto L143930;
    L143910:
        r[2].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x268));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L143930:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x143910))
                    return;
                goto L143910;
            }
        }
        r[2].ud[0] = 0xa;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[6] = r[9];
            r[7] = r[3];
            if (call.callGuest(8, 0x143870, 0x143964)) // CMap::SetObject
                return;
        }
    L143964:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1438f0, 0x143910, 0x143964);

    // CMap::GetObject(int): a leaf (no calls).
    DC_ROUTINE(0x143980, "GetObject__4CMapFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (sd(r[5].ud[0]) >= 0)
                goto L1439a0;
        }
        r[2] = {};
        goto L1439b4;
    L1439a0:
        r[2].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x180);
    L1439b4:
        return;
    }

    // CMap::Draw(): a leaf (no calls).
    DC_ROUTINE(0x1439c0, "Draw__4CMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143a54: goto L143a54;
        case 0x143a6c: goto L143a6c;
        case 0x1439e0: goto L1439e0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L143a70;
    L1439e0:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x180);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x264));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[5].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            f[1] = word(call, r[5].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L143a5c;
            }
            r[2].ud[0] = sx(DC_FIELD(CMap, drawFlag, call.ram, r[17].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[6].ud[0] = sx(word(call, r[5].uw[0] + 0x10));
                r[7].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
                r[8] = {};
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x98));
                if (call.callGuest(8, r[25].uw[0], 0x143a54))
                    return;
            L143a54:
                goto L143a6c;
            }
        L143a5c:
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
            if (call.callGuest(8, r[25].uw[0], 0x143a6c))
                return;
        }
    L143a6c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L143a70:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1439e0))
                return;
            goto L1439e0;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1439c0, 0x143a54, 0x143a6c, 0x1439e0);

    // CMap::Initialize(): it calls CMapObject::Initialize.
    DC_ROUTINE(0x143aa0, "Initialize__4CMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143ac0: goto L143ac0;
        case 0x143b1c: goto L143b1c;
        case 0x143b00: goto L143b00;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L143ae8;
    L143ac0:
        r[5].ud[0] = 0xffffffffbf800000ull;
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[4].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        word(call, r[4].uw[0]) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x10) = 0;
        r[3].ud[0] = 3;
        word(call, r[4].uw[0] + 0x14) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L143ae8:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x143ac0))
                return;
            goto L143ac0;
        }
        r[16] = {};
        goto L143b20;
    L143b00:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x180);
        if (call.callGuest(8, 0x157910, 0x143b1c)) // CMapObject::Initialize
            return;
    L143b1c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L143b20:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x143b00))
                return;
            goto L143b00;
        }
        r[3].ud[0] = 1;
        DC_FIELD(CMap, drawFlag, call.ram, r[17].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x143aa0, 0x143ac0, 0x143b1c, 0x143b00);

    // CSound::GetSeInfTbl(): a leaf (no calls).
    DC_ROUTINE(0x143b60, "GetSeInfTbl__6CSoundFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce9f50;
        return;
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_ROUTINE(0x15fd30, "SkipSpace__FR9input_str", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15fd68: goto L15fd68;
        case 0x15fd58: goto L15fd58;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[4].uw[0]));
        goto L15fd74;
    L15fd58:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (call.callGuest(8, 0x15fdd0, 0x15fd68)) // CheckChar
            return;
    L15fd68:
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L15fd74:
            r[2].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
            r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15fd58))
                    return;
                goto L15fd58;
            }
        }
        DC_FIELD(InputText, pos, call.ram, r[18].uw[0]) = r[17].uw[0];
        r[2].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15fd30, 0x15fd68, 0x15fd58);

    // PreProcess(input_str &): a leaf (no calls).
    DC_ROUTINE(0x15fe30, "PreProcess__FR9input_str", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x15fe68: goto L15fe68;
        case 0x15fed0: goto L15fed0;
        case 0x15fe40: goto L15fe40;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[4].uw[0]));
        r[5] = {};
        goto L15ff34;
    L15fe40:
        r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[6].ud[0] = byte(call, r[8].uw[0]);
        r[7].ud[0] = 0x2f;
        if (r[6].ud[0] == r[7].ud[0])
        {
            r[6].ud[0] = byte(call, r[8].uw[0] + 0x1);
            if (r[6].ud[0] == r[7].ud[0])
            {
                goto L15fe94;
            L15fe68:
                r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[7].ud[0] = byte(call, r[8].uw[0]);
                r[6].ud[0] = 0xa;
                if (r[7].ud[0] != r[6].ud[0])
                {
                    r[6].ud[0] = 0xd;
                    if (r[7].ud[0] != r[6].ud[0])
                    {
                        r[6].ud[0] = 0x20;
                        byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L15fe94:
                        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
                        r[6].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                        if (r[6].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x15fe68))
                                return;
                            goto L15fe68;
                        }
                    }
                }
            }
        }
        r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[7].ud[0] = byte(call, r[8].uw[0]);
        r[6].ud[0] = 0x2f;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[7].ud[0] = byte(call, r[8].uw[0] + 0x1);
            r[6].ud[0] = 0x2a;
            if (r[7].ud[0] == r[6].ud[0])
            {
                goto L15ff18;
            L15fed0:
                r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[7].ud[0] = byte(call, r[8].uw[0]);
                r[6].ud[0] = 0x2a;
                if (r[7].ud[0] == r[6].ud[0])
                {
                    r[9].ud[0] = sx(r[8].uw[0] + 0x1);
                    r[7].ud[0] = byte(call, r[8].uw[0] + 0x1);
                    r[6].ud[0] = 0x2f;
                    if (r[7].ud[0] == r[6].ud[0])
                    {
                        r[6].ud[0] = 0x20;
                        byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                        byte(call, r[9].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                        goto L15ff34;
                    }
                }
                r[6].ud[0] = 0x20;
                byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L15ff18:
                r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
                r[6].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[6].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x15fed0))
                        return;
                    goto L15fed0;
                }
                goto L15ff34;
            }
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L15ff34:
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[6].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x15fe40))
                return;
            goto L15fe40;
        }
        return;
    }
    DC_RESUMES(0x15fe30, 0x15fe68, 0x15fed0, 0x15fe40);

    // CNPCharacter::SetWait(int): it calls CNPCharacter::GetNextSeq.
    DC_ROUTINE(0x156410, "SetWait__12CNPCharacterFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x156428: goto L156428;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x156470, 0x156428)) // CNPCharacter::GetNextSeq
            return;
    L156428:
        r[3].ud[0] = 2;
        word(call, r[2].uw[0]) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x4) = r[16].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x156410, 0x156428);

    // CNPCharacter::GetNextSeq(): a leaf (no calls).
    DC_ROUTINE(0x156470, "GetNextSeq__12CNPCharacterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, seqNext, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x11c0);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        DC_FIELD(CNPCharacter, seqNext, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, seqNext, call.ram, r[4].uw[0]));
        r[3].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(CNPCharacter, seqNext, call.ram, r[4].uw[0]) = 0;
        }
        return;
    }

    // CNPCharacter::GetNowSeq(): a leaf (no calls).
    DC_ROUTINE(0x1564b0, "GetNowSeq__12CNPCharacterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, seqNow, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x11c0);
        return;
    }

    // CNPCharacter::NextSeq(): it calls CNPCharacter::GetNowSeq, CNPCharacter::CheckSeq.
    DC_ROUTINE(0x1564d0, "NextSeq__12CNPCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1564e8: goto L1564e8;
        case 0x1564f8: goto L1564f8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1564b0, 0x1564e8)) // CNPCharacter::GetNowSeq
            return;
    L1564e8:
        word(call, r[2].uw[0]) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x156450, 0x1564f8)) // CNPCharacter::CheckSeq
            return;
    L1564f8:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CNPCharacter, seqNow, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CNPCharacter, seqNow, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CNPCharacter, seqNow, call.ram, r[16].uw[0]));
            r[3].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(CNPCharacter, seqNow, call.ram, r[16].uw[0]) = 0;
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1564d0, 0x1564e8, 0x1564f8);

    // CNPCharacter::Draw(): it calls MGGetAmbient, sceVu0CopyVector, MGSetAmbient, CCharacter::Draw.
    DC_ROUTINE(0x156540, "Draw__12CNPCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x156598: goto L156598;
        case 0x1565a8: goto L1565a8;
        case 0x1565ec: goto L1565ec;
        case 0x1565f8: goto L1565f8;
        case 0x156604: goto L156604;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, on, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L156568;
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, rootFrame, call.ram, r[16].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L156568:
        }
        else
        {
            f[1] = DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L156604;
            }
            r[4].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x12dd30, 0x156598)) // MGGetAmbient
                return;
        L156598:
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x121830, 0x1565a8)) // sceVu0CopyVector
                return;
        L1565a8:
            f[1] = DC_FIELD(CNPCharacter, ambientR, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x30);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x30) = f[0];
            f[1] = DC_FIELD(CNPCharacter, ambientG, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x34);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x34) = f[0];
            f[1] = DC_FIELD(CNPCharacter, ambientB, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x38);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x38) = f[0];
            f[0] = DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]);
            word(call, call.sp() + 0x3c) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x12dd00, 0x1565ec)) // MGSetAmbient
                return;
        L1565ec:
            r[4] = r[16];
            if (call.callGuest(8, 0x139310, 0x1565f8)) // CCharacter::Draw
                return;
        L1565f8:
            r[4].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x12dd00, 0x156604)) // MGSetAmbient
                return;
        }
    L156604:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x156540, 0x156598, 0x1565a8, 0x1565ec, 0x1565f8, 0x156604);

    // CMapObject::FrameObjectOnOff(char *, int): it calls CFrame::SearchFrame.
    DC_ROUTINE(0x157590, "FrameObjectOnOff__10CMapObjectFPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1575e8: goto L1575e8;
        case 0x1575c8: goto L1575c8;
        case 0x15761c: goto L15761c;
        case 0x157640: goto L157640;
        case 0x157664: goto L157664;
        case 0x157688: goto L157688;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        if (r[18].ud[0] != 0)
        {
            r[16] = {};
            goto L1575f8;
        L1575c8:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x1575e8)) // CFrame::SearchFrame
                    return;
            L1575e8:
                if (r[2].ud[0] != 0)
                {
                    half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(r[17].uw[0]);
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1575f8:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1575c8))
                    return;
                goto L1575c8;
            }
            r[4].ud[0] = sx(DC_FIELD(CMapObject, shadowFrame, call.ram, r[19].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x15761c)) // CFrame::SearchFrame
                    return;
            L15761c:
                if (r[2].ud[0] != 0)
                {
                    half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(r[17].uw[0]);
                }
            }
            r[4].ud[0] = sx(DC_FIELD(CMapObject, shadeFrame, call.ram, r[19].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x157640)) // CFrame::SearchFrame
                    return;
            L157640:
                if (r[2].ud[0] != 0)
                {
                    half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(r[17].uw[0]);
                }
            }
            r[4].ud[0] = sx(DC_FIELD(CMapObject, collisionFrame, call.ram, r[19].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x157664)) // CFrame::SearchFrame
                    return;
            L157664:
                if (r[2].ud[0] != 0)
                {
                    word(call, r[2].uw[0]) = r[17].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_FIELD(CMapObject, collisionFrame2, call.ram, r[19].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x157688)) // CFrame::SearchFrame
                    return;
            L157688:
                if (r[2].ud[0] != 0)
                {
                    word(call, r[2].uw[0]) = r[17].uw[0];
                }
            }
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x157590, 0x1575e8, 0x1575c8, 0x15761c, 0x157640, 0x157664, 0x157688);

    // CMapObject::Draw(): it calls CObjectFrame::Draw.
    DC_ROUTINE(0x1576c0, "Draw__10CMapObjectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1576e8: goto L1576e8;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(CMapObject, shown, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapObject, index, call.ram, r[4].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                if (call.callGuest(8, 0x157190, 0x1576e8)) // CObject::Draw
                    return;
            }
        }
    L1576e8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1576c0, 0x1576e8);

    // CMapObject::DrawLOD(float *, int, int, int *): it calls CObjectFrame::DrawLOD.
    DC_ROUTINE(0x157700, "DrawLOD__10CMapObjectFPfiiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x157734: goto L157734;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[8];
        r[3].ud[0] = sx(DC_FIELD(CMapObject, shown, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMapObject, index, call.ram, r[4].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[8].ud[0] = sx(call.sp() + 0x2c);
                if (call.callGuest(8, 0x157220, 0x157734)) // CObject::DrawLOD
                    return;
            L157734:
                if (r[16].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, call.sp() + 0x2c));
                    word(call, r[16].uw[0]) = r[3].uw[0];
                }
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x157700, 0x157734);

    // set2DSprite(sceVif1Packet *, CTexture *, RECT *, RECT *, unsigned char): it calls set2DSprite.
    DC_ROUTINE(0x15f090, "set2DSprite__FP13sceVif1PacketP8CTextureP4RECTP4RECTUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15f0e8: goto L15f0e8;
        default: break;
        }
        call.open(0x30, saves);
        r[9].ud[0] = sx(DC_FIELD(ScreenRect, height, call.ram, r[7].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(ScreenRect, width, call.ram, r[7].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, y, call.ram, r[7].uw[0]));
        r[7].ud[0] = sx(DC_FIELD(ScreenRect, x, call.ram, r[7].uw[0]));
        word(call, call.sp() + 0x20) = r[7].uw[0];
        word(call, call.sp() + 0x24) = r[2].uw[0];
        word(call, call.sp() + 0x28) = r[3].uw[0];
        word(call, call.sp() + 0x2c) = r[9].uw[0];
        r[7].ud[0] = sx(DC_FIELD(ScreenRect, height, call.ram, r[6].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(ScreenRect, width, call.ram, r[6].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, y, call.ram, r[6].uw[0]));
        r[6].ud[0] = sx(DC_FIELD(ScreenRect, x, call.ram, r[6].uw[0]));
        word(call, call.sp() + 0x10) = r[6].uw[0];
        word(call, call.sp() + 0x14) = r[2].uw[0];
        word(call, call.sp() + 0x18) = r[3].uw[0];
        word(call, call.sp() + 0x1c) = r[7].uw[0];
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x15c310, 0x15f0e8)) // set2DSprite
            return;
    L15f0e8:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15f090, 0x15f0e8);

    // CScriptInterpreter::GetNextTAG(): it calls CScriptInterpreter::ControlCode, CScriptInterpreter::SearchCommand,
    // CScriptInterpreter::GetArg, printf.
    DC_ROUTINE(0x15f100, "GetNextTAG__18CScriptInterpreterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15f134: goto L15f134;
        case 0x15f158: goto L15f158;
        case 0x15f128: goto L15f128;
        case 0x15f1c0: goto L15f1c0;
        case 0x15f1ec: goto L15f1ec;
        case 0x15f220: goto L15f220;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, tags, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
        L15f128:
            r[4] = r[16];
            if (call.callGuest(8, 0x15f2f0, 0x15f134)) // CScriptInterpreter::ControlCode
                return;
        L15f134:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L15f230;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(r[16].uw[0] + 0xc);
            if (call.callGuest(8, 0x15fb80, 0x15f158)) // CScriptInterpreter::SearchCommand
                return;
        L15f158:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L15f230;
            }
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, command, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, tagCount, call.ram, r[16].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x15f128))
                    return;
                goto L15f128;
            }
            if (sd(r[3].ud[0]) < 0)
            {
                if (call.checkpoint(32, 0x15f128))
                    return;
                goto L15f128;
            }
            r[4].ud[0] = sx(DC_FIELD(CScriptInterpreter, tags, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4] = r[16];
                r[5].ud[0] = sx(r[3].uw[0] + 0x4);
                if (call.callGuest(8, 0x15f790, 0x15f1c0)) // CScriptInterpreter::GetArg
                    return;
            L15f1c0:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L15f230;
                }
                if (sd(r[2].ud[0]) < 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29a028;
                    if (call.callGuest(8, 0x104698, 0x15f1ec)) // printf
                        return;
                L15f1ec:
                    r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, command, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, tags, call.ram, r[16].uw[0]));
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29a038;
                    r[5].ud[0] = sx(word(call, r[3].uw[0]));
                    if (call.callGuest(8, 0x104698, 0x15f220)) // printf
                        return;
                L15f220:
                    if (call.checkpoint(32, 0x15f220))
                        return;
                    goto L15f220;
                }
            }
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, command, call.ram, r[16].uw[0]));
        }
    L15f230:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x15f100, 0x15f134, 0x15f158, 0x15f128, 0x15f1c0, 0x15f1ec, 0x15f220);

    // CScriptInterpreter::SetTAG(TAG_PARAM *, int): a leaf (no calls).
    DC_ROUTINE(0x15f250, "SetTAG__18CScriptInterpreterFP9TAG_PARAMi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CScriptInterpreter, tags, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CScriptInterpreter, tagCount, call.ram, r[4].uw[0]) = r[6].uw[0];
        return;
    }

    // CScriptInterpreter::SetFunction(SPI_FUNC_PARAM *, int): a leaf (no calls).
    DC_ROUTINE(0x15f260, "SetFunction__18CScriptInterpreterFP14SPI_FUNC_PARAMi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CScriptInterpreter, functions, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CScriptInterpreter, functionCount, call.ram, r[4].uw[0]) = r[6].uw[0];
        return;
    }

    // CScriptInterpreter::SetScript(char *, int): it calls PreProcess.
    DC_ROUTINE(0x15f270, "SetScript__18CScriptInterpreterFPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15f298: goto L15f298;
        default: break;
        }
        call.open(0x10, saves);
        DC_FIELD(CScriptInterpreter, script, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(CScriptInterpreter, readPos, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, bufferUsed, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CScriptInterpreter, command, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x15fe30, 0x15f298)) // PreProcess
            return;
    L15f298:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15f270, 0x15f298);

    // CScriptInterpreter::ControlCode(): it calls SkipSpace, memcmp, printf, CScriptInterpreter::CallFunction.
    DC_ROUTINE(0x15f2f0, "ControlCode__18CScriptInterpreterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15f30c: goto L15f30c;
        case 0x15f344: goto L15f344;
        case 0x15f360: goto L15f360;
        case 0x15f374: goto L15f374;
        case 0x15f3d8: goto L15f3d8;
        case 0x15f3f8: goto L15f3f8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x15fd30, 0x15f30c)) // SkipSpace
            return;
    L15f30c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = 1;
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, script, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]));
            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a040;
            r[6].ud[0] = 2;
            if (call.callGuest(8, 0x103318, 0x15f344)) // memcmp
                return;
        L15f344:
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = 2;
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29a048;
                if (call.callGuest(8, 0x104698, 0x15f360)) // printf
                    return;
            }
        L15f360:
            r[2].ud[0] = 1;
            if (r[16].ud[0] == r[2].ud[0])
            {
                goto L15f450;
            }
        L15f374:
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, script, call.ram, r[17].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L15f3a8;
        L15f3a8:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15f450;
            }
            r[2].ud[0] = 0x28;
            if (r[4].ud[0] != r[2].ud[0])
            {
                if (call.checkpoint(32, 0x15f374))
                    return;
                goto L15f374;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x3c);
            if (call.callGuest(8, 0x15f470, 0x15f3d8)) // CScriptInterpreter::CallFunction
                return;
        L15f3d8:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15f450;
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
            if (r[2].ud[0] == 0)
            {
            L15f3f8:
                r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, script, call.ram, r[17].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = byte(call, r[2].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[17].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                r[2].ud[0] = 1;
                if (r[1].ud[0] != 0) r[2].ud[0] = 0;
                goto L15f42c;
            L15f42c:
                if (r[2].ud[0] == 0)
                {
                    r[2] = {};
                    goto L15f450;
                }
                r[2].ud[0] = 0x7d;
                if (r[4].ud[0] != r[2].ud[0])
                {
                    if (call.checkpoint(32, 0x15f3f8))
                        return;
                    goto L15f3f8;
                }
            }
            r[2] = r[16];
        }
    L15f450:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15f2f0, 0x15f30c, 0x15f344, 0x15f360, 0x15f374, 0x15f3d8, 0x15f3f8);

    // CScriptInterpreter::CallFunction(int *): it calls SkipSpace, CheckChar, strcmp, strcpy, strlen, atoi, atof,
    // dptofp.
    DC_ROUTINE(0x15f470, "CallFunction__18CScriptInterpreterFPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15f4a4: goto L15f4a4;
        case 0x15f4c0: goto L15f4c0;
        case 0x15f554: goto L15f554;
        case 0x15f5d0: goto L15f5d0;
        case 0x15f5a4: goto L15f5a4;
        case 0x15f61c: goto L15f61c;
        case 0x15f678: goto L15f678;
        case 0x15f6d8: goto L15f6d8;
        case 0x15f6e4: goto L15f6e4;
        case 0x15f704: goto L15f704;
        case 0x15f720: goto L15f720;
        case 0x15f72c: goto L15f72c;
        case 0x15f674: goto L15f674;
        case 0x15f75c: goto L15f75c;
        default: break;
        }
        call.open(0x2e0, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x15fd30, 0x15f4a4)) // SkipSpace
            return;
    L15f4a4:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[18] = {};
            r[19] = {};
        L15f4c0:
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[20].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            word(call, r[17].uw[0] + 0x8) = r[2].uw[0];
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L15f4f4;
        L15f4f4:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15f764;
            }
            r[2].ud[0] = 0x29;
            if (r[20].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x28;
                if (r[20].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x2c;
                    if (r[20].ud[0] != r[2].ud[0])
                        goto L15f544;
                }
                r[2].ud[0] = sx(r[18].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x80) = static_cast<uint8_t>(0);
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                if (call.checkpoint(32, 0x15f4c0))
                    return;
                goto L15f4c0;
            L15f544:
                r[4].ud[0] = r[20].ud[0] << 56;
                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                if (call.callGuest(8, 0x15fdd0, 0x15f554)) // CheckChar
                    return;
            L15f554:
                if (r[2].ud[0] == 0)
                {
                    if (call.checkpoint(32, 0x15f4c0))
                        return;
                    goto L15f4c0;
                }
                r[2].ud[0] = sx(r[18].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x80) = static_cast<uint8_t>(r[20].uw[0]);
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                if (call.checkpoint(32, 0x15f4c0))
                    return;
                goto L15f4c0;
            }
            r[2].ud[0] = sx(r[18].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x80) = static_cast<uint8_t>(0);
            byte(call, r[2].uw[0] + 0x81) = static_cast<uint8_t>(0);
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x41c));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L15f764;
            }
            r[20] = {};
            r[18] = {};
            goto L15f5ec;
        L15f5a4:
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[21].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x41c));
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x105420, 0x15f5d0)) // strcmp
                return;
        L15f5d0:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x41c));
                r[20].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            }
            else
            {
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L15f5ec:
                r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x420));
                r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x15f5a4))
                        return;
                    goto L15f5a4;
                }
            }
            if (r[20].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L15f764;
            }
            r[18] = {};
            goto L15f620;
        L15f61c:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L15f620:
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            if (sd(r[2].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x15f61c))
                    return;
                goto L15f61c;
            }
            if (r[18].ud[0] == r[19].ud[0])
            {
                r[2].ud[0] = sd(r[19].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L15f654;
            }
            r[2].ud[0] = sx(0xffffffff);
            goto L15f764;
        L15f654:
            r[21] = {};
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] + 0x18);
            r[22].ud[0] = sx(call.sp() + 0x80);
            r[18] = {};
            goto L15f740;
        L15f674:
            r[2] = {};
        L15f678:
            r[3] = r[22];
            r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15f678))
                    return;
                goto L15f678;
            }
            r[4].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0x280) = r[17].uw[0];
            r[3].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        goto L15f734;
                    }
                    r[4] = r[17];
                    r[5] = r[22];
                    if (call.callGuest(8, 0x105568, 0x15f6d8)) // strcpy
                        return;
                L15f6d8:
                    r[4] = r[22];
                    if (call.callGuest(8, 0x105680, 0x15f6e4)) // strlen
                        return;
                L15f6e4:
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    goto L15f734;
                }
                r[4] = r[22];
                if (call.callGuest(8, 0x100238, 0x15f704)) // atoi
                    return;
            L15f704:
                word(call, r[17].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 4;
            }
            else
            {
                r[4] = r[22];
                if (call.callGuest(8, 0x100218, 0x15f720)) // atof
                    return;
            L15f720:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x15f72c)) // dptofp
                    return;
            L15f72c:
                word(call, r[17].uw[0]) = f[0];
                r[2].ud[0] = 4;
            }
        L15f734:
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L15f740:
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15f674))
                    return;
                goto L15f674;
            }
            r[4].ud[0] = sx(call.sp() + 0x280);
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x64));
            if (call.callGuest(8, r[2].uw[0], 0x15f75c))
                return;
        L15f75c:
            word(call, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L15f764:
        goto out;
    out:
        call.close(0x2e0, saves);
    }
    DC_RESUMES(0x15f470, 0x15f4a4, 0x15f4c0, 0x15f554, 0x15f5d0, 0x15f5a4, 0x15f61c, 0x15f678, 0x15f6d8, 0x15f6e4,
               0x15f704, 0x15f720, 0x15f72c, 0x15f674, 0x15f75c);

    // CScriptInterpreter::GetArg(int *): it calls SkipSpace, CheckChar, strcpy, strlen, atoi, atof, dptofp.
    DC_ROUTINE(0x15f790, "GetArg__18CScriptInterpreterFPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15f7cc: goto L15f7cc;
        case 0x15f7ec: goto L15f7ec;
        case 0x15f83c: goto L15f83c;
        case 0x15f8c0: goto L15f8c0;
        case 0x15f938: goto L15f938;
        case 0x15f8d4: goto L15f8d4;
        case 0x15f9a8: goto L15f9a8;
        case 0x15f9fc: goto L15f9fc;
        case 0x15fa08: goto L15fa08;
        case 0x15fa30: goto L15fa30;
        case 0x15fa88: goto L15fa88;
        case 0x15faa8: goto L15faa8;
        case 0x15fb0c: goto L15fb0c;
        case 0x15fb18: goto L15fb18;
        case 0x15f814: goto L15f814;
        default: break;
        }
        call.open(0x1a0, saves);
        r[22] = r[4];
        r[23] = r[5];
        if (call.callGuest(8, 0x15fd30, 0x15f7cc)) // SkipSpace
            return;
    L15f7cc:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            goto L15f7f0;
        L15f7ec:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L15f7f0:
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x15f7ec))
                    return;
                goto L15f7ec;
            }
            r[19] = {};
            r[18] = {};
            goto L15fb3c;
        L15f814:
            r[2].ud[0] = sx(r[22].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x484);
            r[30].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[30].uw[0] + r[22].uw[0]);
            r[21].ud[0] = sx(r[2].uw[0] + 0x424);
            word(call, r[2].uw[0] + 0x424) = r[3].uw[0];
            r[20] = {};
            r[4] = r[22];
            if (call.callGuest(8, 0x15fd30, 0x15f83c)) // SkipSpace
                return;
        L15f83c:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15fb4c;
            }
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, script, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CScriptInterpreter, readPos, call.ram, r[22].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L15f884;
        L15f884:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15fb4c;
            }
            r[2].ud[0] = 0x2c;
            if (r[17].ud[0] != r[2].ud[0])
            {
                byte(call, call.sp() + 0xa0) = static_cast<uint8_t>(r[17].uw[0]);
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            }
            else
            {
                r[4] = r[22];
                if (call.callGuest(8, 0x15fd30, 0x15f8c0)) // SkipSpace
                    return;
            L15f8c0:
                if (r[2].ud[0] == 0)
                {
                    r[2] = {};
                    goto L15fb4c;
                }
            }
        L15f8d4:
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, script, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CScriptInterpreter, readPos, call.ram, r[22].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L15f908;
        L15f908:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15fb4c;
            }
            r[2].ud[0] = 0x2c;
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = r[17].ud[0] << 56;
                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                if (call.callGuest(8, 0x15fdd0, 0x15f938)) // CheckChar
                    return;
            L15f938:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                    byte(call, r[2].uw[0] + 0xa0) = static_cast<uint8_t>(r[17].uw[0]);
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    if (call.checkpoint(32, 0x15f8d4))
                        return;
                    goto L15f8d4;
                }
            }
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0xa0) = static_cast<uint8_t>(0);
            r[2].ud[0] = sx(r[23].uw[0] + r[30].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[20].ud[0] = 1;
                if (r[3].ud[0] != r[20].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L15fb2c;
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0xa0)));
                    r[2].ud[0] = 0x22;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L15fb4c;
                    }
                L15f9a8:
                    r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                    r[4].ud[0] = sx(r[2].uw[0] + 0xa0);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                    r[2].ud[0] = 0x22;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
                    }
                    else
                    {
                        if (r[3].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L15fb4c;
                        }
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                        if (call.checkpoint(32, 0x15f9a8))
                            return;
                        goto L15f9a8;
                    }
                    r[4].ud[0] = sx(word(call, r[21].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0xa1);
                    if (call.callGuest(8, 0x105568, 0x15f9fc)) // strcpy
                        return;
                L15f9fc:
                    r[4].ud[0] = sx(word(call, r[21].uw[0]));
                    if (call.callGuest(8, 0x105680, 0x15fa08)) // strlen
                        return;
                L15fa08:
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    goto L15fb38;
                }
                r[20] = {};
                goto L15fa6c;
            L15fa30:
                r[3].ud[0] = r[2].ud[0] << 56;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L15fa68;
                }
                r[2].ud[0] = 0x2d;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L15fb4c;
                }
            L15fa68:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L15fa6c:
                r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xa0)));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x15fa30))
                        return;
                    goto L15fa30;
                }
                r[4].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x100238, 0x15fa88)) // atoi
                    return;
            L15fa88:
                r[3].ud[0] = sx(word(call, r[21].uw[0]));
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[19].ud[0] = sx(r[19].uw[0] + 0x4);
            }
            else
            {
                r[20] = {};
                goto L15faf0;
            L15faa8:
                r[3].ud[0] = r[2].ud[0] << 56;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L15faec;
                }
                r[2].ud[0] = 0x2e;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x2d;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L15fb4c;
                    }
                }
            L15faec:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L15faf0:
                r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xa0)));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x15faa8))
                        return;
                    goto L15faa8;
                }
                r[4].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x100218, 0x15fb0c)) // atof
                    return;
            L15fb0c:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x15fb18)) // dptofp
                    return;
            L15fb18:
                r[2].ud[0] = sx(word(call, r[21].uw[0]));
                word(call, r[2].uw[0]) = f[0];
                r[19].ud[0] = sx(r[19].uw[0] + 0x4);
                goto L15fb38;
            L15fb2c:
                r[2].ud[0] = sx(0xffffffff);
                goto L15fb4c;
            }
        L15fb38:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L15fb3c:
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15f814))
                    return;
                goto L15f814;
            }
            r[2].ud[0] = 1;
        }
    L15fb4c:
        goto out;
    out:
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x15f790, 0x15f7cc, 0x15f7ec, 0x15f83c, 0x15f8c0, 0x15f938, 0x15f8d4, 0x15f9a8, 0x15f9fc, 0x15fa08,
               0x15fa30, 0x15fa88, 0x15faa8, 0x15fb0c, 0x15fb18, 0x15f814);

    // CScriptInterpreter::SearchCommand(int *): it calls SkipSpace, CheckChar, strcmp.
    DC_ROUTINE(0x15fb80, "SearchCommand__18CScriptInterpreterFPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15fba8: goto L15fba8;
        case 0x15fc18: goto L15fc18;
        case 0x15fbc0: goto L15fbc0;
        case 0x15fca4: goto L15fca4;
        case 0x15fc78: goto L15fc78;
        case 0x15fce4: goto L15fce4;
        default: break;
        }
        call.open(0x150, saves);
        r[19] = r[4];
        r[18] = r[5];
        if (call.callGuest(8, 0x15fd30, 0x15fba8)) // SkipSpace
            return;
    L15fba8:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
        L15fbc0:
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, script, call.ram, r[19].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CScriptInterpreter, readPos, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, readPos, call.ram, r[19].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L15fbf4;
        L15fbf4:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15fd04;
            }
            r[4].ud[0] = r[17].ud[0] << 56;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
            if (call.callGuest(8, 0x15fdd0, 0x15fc18)) // CheckChar
                return;
        L15fc18:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x50) = static_cast<uint8_t>(r[17].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                if (call.checkpoint(32, 0x15fbc0))
                    return;
                goto L15fbc0;
            }
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x50) = static_cast<uint8_t>(0);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0x50)));
            r[2].ud[0] = sd(r[3].ud[0]) < 65 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 91 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L15fc6c;
            }
            r[2].ud[0] = sx(0xffffffff);
            word(call, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
            goto L15fd04;
        L15fc6c:
            r[16] = {};
            goto L15fcc0;
        L15fc78:
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, tags, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x105420, 0x15fca4)) // strcmp
                return;
        L15fca4:
            if (r[2].ud[0] == 0)
            {
                word(call, r[18].uw[0]) = r[16].uw[0];
                r[2].ud[0] = 1;
                goto L15fd04;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L15fcc0:
            r[2].ud[0] = sx(DC_FIELD(CScriptInterpreter, tagCount, call.ram, r[19].uw[0]));
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15fc78))
                    return;
                goto L15fc78;
            }
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a050;
            if (call.callGuest(8, 0x105420, 0x15fce4)) // strcmp
                return;
        L15fce4:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15fd04;
            }
            r[2].ud[0] = sx(0xffffffff);
            word(call, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L15fd04:
        goto out;
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x15fb80, 0x15fba8, 0x15fc18, 0x15fbc0, 0x15fca4, 0x15fc78, 0x15fce4);

    // EdGetLYf(int): it calls check_key_mode, CGamePad::GetLYf.
    DC_ROUTINE(0x1698f0, "EdGetLYf__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169900: goto L169900;
        case 0x169918: goto L169918;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1697c0, 0x169900)) // check_key_mode
            return;
    L169900:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b750, 0x169918)) // CGamePad::GetLYf
                return;
        L169918:
        }
        else
        {
            f[0] = 0;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1698f0, 0x169900, 0x169918);

    // EdPadOn(int, int): it calls check_key_mode, CGamePad::On.
    DC_ROUTINE(0x169940, "EdPadOn__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169958: goto L169958;
        case 0x169974: goto L169974;
        default: break;
        }
        call.open(0x10, saves);
        r[3] = r[4];
        r[4] = r[5];
        if (call.callGuest(8, 0x1697c0, 0x169958)) // check_key_mode
            return;
    L169958:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5] = r[3];
            if (call.callGuest(8, 0x12b810, 0x169974)) // CGamePad::On
                return;
        L169974:
        }
        else
        {
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169940, 0x169958, 0x169974);

    // GetRXf(): it calls keylock, EdGetRXf.
    DC_ROUTINE(0x1699f0, "GetRXf__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169a00: goto L169a00;
        case 0x169a20: goto L169a20;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1699e0, 0x169a00)) // keylock
            return;
    L169a00:
        if (r[2].ud[0] != 0)
        {
            f[0] = 0;
        }
        else
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x169800, 0x169a20)) // EdGetRXf
                return;
        }
    L169a20:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1699f0, 0x169a00, 0x169a20);

    // GetRYf(): it calls keylock, EdGetRYf.
    DC_ROUTINE(0x169a30, "GetRYf__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169a40: goto L169a40;
        case 0x169a60: goto L169a60;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1699e0, 0x169a40)) // keylock
            return;
    L169a40:
        if (r[2].ud[0] != 0)
        {
            f[0] = 0;
        }
        else
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x169850, 0x169a60)) // EdGetRYf
                return;
        }
    L169a60:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169a30, 0x169a40, 0x169a60);

    // GetLXf(): it calls keylock, EdGetLXf.
    DC_ROUTINE(0x169a70, "GetLXf__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169a80: goto L169a80;
        case 0x169aa0: goto L169aa0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1699e0, 0x169a80)) // keylock
            return;
    L169a80:
        if (r[2].ud[0] != 0)
        {
            f[0] = 0;
        }
        else
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1698a0, 0x169aa0)) // EdGetLXf
                return;
        }
    L169aa0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169a70, 0x169a80, 0x169aa0);

    // GetLYf(): it calls keylock, EdGetLYf.
    DC_ROUTINE(0x169ab0, "GetLYf__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169ac0: goto L169ac0;
        case 0x169ae0: goto L169ae0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1699e0, 0x169ac0)) // keylock
            return;
    L169ac0:
        if (r[2].ud[0] != 0)
        {
            f[0] = 0;
        }
        else
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1698f0, 0x169ae0)) // EdGetLYf
                return;
        }
    L169ae0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169ab0, 0x169ac0, 0x169ae0);

    // PadOn(int): it calls keylock, EdPadOn.
    DC_ROUTINE(0x169af0, "PadOn__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169b00: goto L169b00;
        case 0x169b20: goto L169b20;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1699e0, 0x169b00)) // keylock
            return;
    L169b00:
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x169940, 0x169b20)) // EdPadOn
                return;
        }
    L169b20:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169af0, 0x169b00, 0x169b20);

    // PadDown(int): it calls keylock, EdPadDown.
    DC_ROUTINE(0x169b30, "PadDown__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169b40: goto L169b40;
        case 0x169b60: goto L169b60;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1699e0, 0x169b40)) // keylock
            return;
    L169b40:
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x169990, 0x169b60)) // EdPadDown
                return;
        }
    L169b60:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169b30, 0x169b40, 0x169b60);

    // CameraAutoMove(CCameraFollow *, CCPoly *, float *, float, float): it calls CCamera::GetRef, DistVector,
    // CCameraFollow::SetDistance, CCameraFollow::GetDistance, atan2f, CCameraFollow::SetAngle, CCameraFollow::AddAngle,
    // CCameraFollow::AddHeight.
    DC_ROUTINE(0x169b70, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x169ba8: goto L169ba8;
        case 0x169bdc: goto L169bdc;
        case 0x169bf0: goto L169bf0;
        case 0x169c00: goto L169c00;
        case 0x169cc8: goto L169cc8;
        case 0x169cd8: goto L169cd8;
        case 0x169d00: goto L169d00;
        case 0x169d1c: goto L169d1c;
        case 0x169d28: goto L169d28;
        case 0x169d58: goto L169d58;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[17] = r[6];
        f[21] = f[12];
        f[20] = f[13];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1246a0, 0x169ba8)) // CCamera::GetRef
            return;
    L169ba8:
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x50) = f[0];
        f[1] = word(call, r[17].uw[0] + 0x8);
        f[0] = word(call, call.sp() + 0x48);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[17].ud[0] = sx(call.sp() + 0x58);
        word(call, r[17].uw[0]) = f[0];
        word(call, call.sp() + 0x54) = 0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x123560, 0x169bdc)) // DistVector
            return;
    L169bdc:
        f[1] = gpWord(call, -0x7f80);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        r[4] = r[16];
        if (call.callGuest(8, 0x124b70, 0x169bf0)) // CCamera::SetDistance
            return;
    L169bf0:
        f[22] = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x124b80, 0x169c00)) // CCameraFollow::GetDistance
            return;
    L169c00:
        f[1] = gpWord(call, -0x78d8);
        f[2] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = f[22];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L169c30;
        }
        f[1] = f[2] ^ 0x80000000;
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fdiv(call.ctx, f[1], f[0]);
    L169c30:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L169c58;
        }
        r[2].ud[0] = 0x41700000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fdiv(call.ctx, f[2], f[0]);
    L169c58:
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[22], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L169c78;
        }
        f[22] = f[0];
    L169c78:
        f[0] = gpWord(call, -0x7dd0);
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L169c90;
        }
        f[22] = f[0];
    L169c90:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L169cb8;
        }
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fmul(call.ctx, f[22], f[0]);
    L169cb8:
        f[12] = word(call, call.sp() + 0x50);
        f[13] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x11dd40, 0x169cc8)) // atan2f
            return;
    L169cc8:
        r[4] = r[16];
        f[12] = f[0];
        if (call.callGuest(8, 0x124b20, 0x169cd8)) // CCamera::SetAngle
            return;
    L169cd8:
        {
            const bool c = bozo::ps2f::lt(f[21], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L169d08;
        }
        f[1] = f[22] ^ 0x80000000;
        f[0] = gpWord(call, -0x7f64);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4] = r[16];
        if (call.callGuest(8, 0x124b50, 0x169d00)) // CCameraFollow::AddAngle
            return;
    L169d00:
        goto L169d1c;
    L169d08:
        f[0] = gpWord(call, -0x7f64);
        f[12] = bozo::fmul(call.ctx, f[0], f[22]);
        r[4] = r[16];
        if (call.callGuest(8, 0x124b50, 0x169d1c)) // CCameraFollow::AddAngle
            return;
    L169d1c:
        r[4] = r[16];
        if (call.callGuest(8, 0x124b80, 0x169d28)) // CCameraFollow::GetDistance
            return;
    L169d28:
        f[2] = gpWord(call, -0x7e00);
        f[1] = gpWord(call, -0x78d8);
        f[1] = bozo::fmul(call.ctx, f[2], f[1]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L169d58;
        }
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x124bd0, 0x169d58)) // CCameraFollow::AddHeight
            return;
    L169d58:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x169b70, 0x169ba8, 0x169bdc, 0x169bf0, 0x169c00, 0x169cc8, 0x169cd8, 0x169d00, 0x169d1c, 0x169d28,
               0x169d58);

    // CDebugFont::Draw(): it calls CTextureManager::GetTexture, openGiftag, sceVif1PkAddGsAD, MGGetFBuffTex,
    // closeGiftag, set2DSprite.
    DC_ROUTINE(0x13df40, "Draw__10CDebugFontFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13dfa8: goto L13dfa8;
        case 0x13dff0: goto L13dff0;
        case 0x13e024: goto L13e024;
        case 0x13e038: goto L13e038;
        case 0x13e050: goto L13e050;
        case 0x13e090: goto L13e090;
        case 0x13e0c8: goto L13e0c8;
        case 0x13e130: goto L13e130;
        case 0x13e168: goto L13e168;
        case 0x13e184: goto L13e184;
        case 0x13e1b0: goto L13e1b0;
        case 0x13e1c8: goto L13e1c8;
        case 0x13e1f0: goto L13e1f0;
        case 0x13e218: goto L13e218;
        case 0x13e22c: goto L13e22c;
        case 0x13e240: goto L13e240;
        case 0x13e24c: goto L13e24c;
        case 0x13e298: goto L13e298;
        case 0x13e2b0: goto L13e2b0;
        case 0x13e2c8: goto L13e2c8;
        case 0x13e394: goto L13e394;
        case 0x13e3d8: goto L13e3d8;
        case 0x13e3f8: goto L13e3f8;
        case 0x13e40c: goto L13e40c;
        case 0x13e2d8: goto L13e2d8;
        case 0x13e438: goto L13e438;
        case 0x13e444: goto L13e444;
        case 0x13e48c: goto L13e48c;
        case 0x13e4a8: goto L13e4a8;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CDebugFont, x, call.ram, r[4].uw[0]));
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CDebugFont, y, call.ram, r[4].uw[0]));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[22].ud[0] = sx(DC_FIELD(CDebugFont, boxW, call.ram, r[4].uw[0]));
        r[16].ud[0] = sx(DC_FIELD(CDebugFont, boxH, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(r[21].uw[0] + 0x1c);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299068;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13dfa8)) // CTextureManager::GetTexture
            return;
    L13dfa8:
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13dfa8)) // the port's native site
            r[3].ud[0] = sx(call.sp() + 0x110);
        goto L13dfd8;
        r[2].ud[0] = half(call, call.sp() + 0x110);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = dword(call, call.sp() + 0x110);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        word(call, call.sp() + 0xd0) = r[2].uw[0];
    L13dfd8:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(DC_FIELD(CDebugFont, texName, call.ram, r[21].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13dff0)) // CTextureManager::GetTexture
            return;
    L13dff0:
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13dff0)) // the port's native site
            r[3].ud[0] = sx(call.sp() + 0x118);
        goto L13e240;
        r[2].ud[0] = half(call, call.sp() + 0x118);
        r[30].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = dword(call, call.sp() + 0x118);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[18].ud[0] = r[2].ud[0] << 32;
        r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 32);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x13dea0, 0x13e024)) // openGiftag
            return;
    L13e024:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x13e038)) // sceVif1PkAddGsAD
            return;
    L13e038:
        r[2].ud[0] = sx(call.sp() + 0x118);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 6;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e050)) // sceVif1PkAddGsAD
            return;
    L13e050:
        r[2].ud[0] = sx(r[30].uw[0] >> 5);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] >> 32;
        r[23].ud[0] = r[18].ud[0] << 32;
        r[23].ud[0] = r[23].ud[0] >> 32;
        r[2].ud[0] = r[23].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0x11a);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x13e090)) // sceVif1PkAddGsAD
            return;
    L13e090:
        r[4].ud[0] = byte(call, call.gpRelative(-0x73ff));
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = sx(0xffffff7f);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.gpRelative(-0x73ff)) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint8_t>(DC_FIELD(CDebugFont, texAlpha, call.ram, r[21].uw[0]));
        byte(call, call.gpRelative(-0x7400)) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(call.gpRelative(-0x7400));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3b;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e0c8)) // sceVif1PkAddGsAD
            return;
    L13e0c8:
        r[2].ud[0] = sx(call.sp() + 0x120);
        r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x120);
        r[4].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[3].ud[0] = r[3].ud[0] & r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0x120) = static_cast<uint8_t>(r[3].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x122);
        r[3].ud[0] = byte(call, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = r[3].ud[0] & r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x2;
        r[3].ud[0] = sx(0xfffffff9);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e130)) // sceVif1PkAddGsAD
            return;
    L13e130:
        r[6].ud[0] = sx(call.sp() + 0x128);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0x12c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x12c) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e168)) // sceVif1PkAddGsAD
            return;
    L13e168:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x13c) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x13e184)) // sceVif1PkAddGsAD
            return;
    L13e184:
        r[2].ud[0] = sx(call.sp() + 0x13c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8001;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x101;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x13e1b0)) // sceVif1PkAddGsAD
            return;
    L13e1b0:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        r[2].ud[0] = 0x79000000;
        r[6].ud[0] = r[2].ud[0] | 0x6c00;
        if (call.callGuest(8, 0x121028, 0x13e1c8)) // sceVif1PkAddGsAD
            return;
    L13e1c8:
        r[2].ud[0] = sx(r[22].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[19].ud[0] = r[2].ud[0] << 32;
        r[19].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0]) >> 32);
        r[2].ud[0] = 0x79000000;
        r[6].ud[0] = r[19].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x13e1f0)) // sceVif1PkAddGsAD
            return;
    L13e1f0:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[18].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[18].ud[0] | 0x6c00;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x13e218)) // sceVif1PkAddGsAD
            return;
    L13e218:
        r[6].ud[0] = r[19].ud[0] | r[18].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x13e22c)) // sceVif1PkAddGsAD
            return;
    L13e22c:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x13e240)) // sceVif1PkAddGsAD
            return;
    L13e240:
        r[4].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x12f130, 0x13e24c)) // MGGetFBuffTex
            return;
    L13e24c:
        goto L13e2c8;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = dword(call, call.sp() + 0x130);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0x132);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x13e298)) // sceVif1PkAddGsAD
            return;
    L13e298:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e2b0)) // sceVif1PkAddGsAD
            return;
    L13e2b0:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e2c8)) // sceVif1PkAddGsAD
            return;
    L13e2c8:
        r[18] = {};
        r[19] = {};
        goto L13e414;
    L13e2d8:
        r[2].ud[0] = 0x20;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x8);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        }
        else
        {
            r[2].ud[0] = 0xa;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x10);
                r[18] = {};
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                goto L13e414;
            }
            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13e314)) // the port's native site
                r[2].ud[0] = byte(call, r[17].uw[0]);
            goto L13e40c;
            r[20].ud[0] = r[2].ud[0] & 0xf;
            if (sd(r[2].ud[0]) < 0)
            {
                if (r[20].ud[0] != 0)
                {
                    r[20].ud[0] = sx(r[20].uw[0] - 0x10);
                }
            }
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            r[2].ud[0] = word(call, call.sp() + 0xc0);
            r[3] = r[2];
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = r[2].ud[0] >> 32;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4].ud[0] = 0x1000000;
            r[3].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[2].ud[0] = r[30].ud[0] << 32;
            r[2].ud[0] = r[2].ud[0] >> 32;
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = r[23].ud[0] << 48;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = r[4].ud[0] << 32;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x50;
            if (call.callGuest(8, 0x121028, 0x13e394)) // sceVif1PkAddGsAD
                return;
        L13e394:
            r[3].ud[0] = sx(r[20].uw[0] << 3);
            r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[2].ud[0] = r[18].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = r[19].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 48;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x51;
            if (call.callGuest(8, 0x121028, 0x13e3d8)) // sceVif1PkAddGsAD
                return;
        L13e3d8:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x52;
            r[2].ud[0] = 0x10;
            r[3].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = 8;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x13e3f8)) // sceVif1PkAddGsAD
                return;
        L13e3f8:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x53;
            r[6].ud[0] = 2;
            if (call.callGuest(8, 0x121028, 0x13e40c)) // sceVif1PkAddGsAD
                return;
        L13e40c:
            r[18].ud[0] = sx(r[18].uw[0] + 0x8);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        }
    L13e414:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13e2d8))
                return;
            goto L13e2d8;
        }
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13e420)) // the port's native site
            DC_FIELD(CDebugFont, textLen, call.ram, r[21].uw[0]) = 0;
        goto L13e444;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x13e438)) // sceVif1PkAddGsAD
            return;
    L13e438:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x13df00, 0x13e444)) // closeGiftag
            return;
    L13e444:
        word(call, call.sp() + 0x100) = 0;
        word(call, call.sp() + 0x104) = 0;
        word(call, call.sp() + 0x108) = r[22].uw[0];
        word(call, call.sp() + 0x10c) = r[16].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        word(call, call.sp() + 0xf0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        word(call, call.sp() + 0xf4) = r[2].uw[0];
        r[2].ud[0] = sx(r[22].uw[0] - 0x1);
        word(call, call.sp() + 0xf8) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] - 0x1);
        word(call, call.sp() + 0xfc) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(DC_FIELD(CDebugFont, texName, call.ram, r[21].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13e48c)) // CTextureManager::GetTexture
            return;
    L13e48c:
        r[4].ud[0] = 0;
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x15c310, 0x13e4a8)) // set2DSprite
            return;
    L13e4a8:
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x13df40, 0x13dfa8, 0x13dff0, 0x13e024, 0x13e038, 0x13e050, 0x13e090, 0x13e0c8, 0x13e130, 0x13e168,
               0x13e184, 0x13e1b0, 0x13e1c8, 0x13e1f0, 0x13e218, 0x13e22c, 0x13e240, 0x13e24c, 0x13e298, 0x13e2b0,
               0x13e2c8, 0x13e394, 0x13e3d8, 0x13e3f8, 0x13e40c, 0x13e2d8, 0x13e438, 0x13e444, 0x13e48c, 0x13e4a8);

    // CreateCollisionMDT(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc64, memcpy,
    // CDataAlloc2_1_::Alloc, __nw, CCollision::CreateBBox, memset, VectorMaxMin, PlaneNormal.
    DC_ROUTINE(0x127250, "CreateCollisionMDT__FPUiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12729c: goto L12729c;
        case 0x1272b4: goto L1272b4;
        case 0x1272c4: goto L1272c4;
        case 0x1272d4: goto L1272d4;
        case 0x127314: goto L127314;
        case 0x127360: goto L127360;
        case 0x1273f0: goto L1273f0;
        case 0x12742c: goto L12742c;
        case 0x127444: goto L127444;
        case 0x127370: goto L127370;
        default: break;
        }
        call.open(0xc0, saves);
        r[19] = r[5];
        r[17] = r[4];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] >> 4);
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4] = r[19];
        if (call.callGuest(8, 0x127900, 0x12729c)) // CDataAlloc2_1_::Alloc64
            return;
    L12729c:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        if (call.callGuest(8, 0x1033b0, 0x1272b4)) // memcpy
            return;
    L1272b4:
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x1278a0, 0x1272c4)) // CDataAlloc2_1_::Alloc
            return;
    L1272c4:
        r[4].ud[0] = 0x40;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b80, 0x1272d4)) // __nw
            return;
    L1272d4:
        r[20] = r[2];
        if (r[20].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[2].ud[0] = 0x2a1100;
            word(call, r[20].uw[0] + 0x20) = r[2].uw[0];
            r[2].ud[0] = 0x2a0000;
            r[2].ud[0] = 0x2a10d0;
            word(call, r[20].uw[0] + 0x20) = r[2].uw[0];
            word(call, r[20].uw[0] + 0x30) = 0;
            word(call, r[20].uw[0] + 0x34) = 0;
            word(call, r[20].uw[0] + 0x38) = 0;
        }
        word(call, r[20].uw[0] + 0x30) = r[16].uw[0];
        r[4] = r[20];
        if (call.callGuest(8, 0x124d50, 0x127314)) // CCollision::CreateBBox
            return;
    L127314:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
        r[17].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x38));
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
        r[3].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + 0x10);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[18].ud[0] = sx(r[2].uw[0] + 0x8);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[5].ud[0] = sx(r[2].uw[0] >> 4);
        r[4] = r[19];
        if (call.callGuest(8, 0x1278a0, 0x127360)) // CDataAlloc2_1_::Alloc
            return;
    L127360:
        r[30] = r[2];
        r[19] = {};
        goto L127448;
    L127370:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = sx(r[19].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[21].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        sq(call.ram, r[21].uw[0], &r[3]);
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        lq(call.ram, r[2].uw[0], &r[2]);
        r[22].ud[0] = sx(r[21].uw[0] + 0x10);
        sq(call.ram, (r[21].uw[0] + 0x10), &r[2]);
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        lq(call.ram, r[2].uw[0], &r[2]);
        r[23].ud[0] = sx(r[21].uw[0] + 0x20);
        sq(call.ram, (r[21].uw[0] + 0x20), &r[2]);
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x38));
        if (r[2].ud[0] != 0)
        {
            if (sd(r[3].ud[0]) >= 0)
                goto L1273f8;
        }
        r[4].ud[0] = sx(r[21].uw[0] + 0x40);
        r[5] = {};
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x103568, 0x1273f0)) // memset
            return;
    L1273f0:
        goto L12740c;
    L1273f8:
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, (r[21].uw[0] + 0x40), &r[2]);
    L12740c:
        r[18].ud[0] = sx(r[18].uw[0] + 0x14);
        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
        r[5].ud[0] = sx(r[21].uw[0] + 0x60);
        r[6] = r[21];
        r[7] = r[22];
        r[8] = r[23];
        if (call.callGuest(8, 0x123090, 0x12742c)) // VectorMaxMin
            return;
    L12742c:
        r[4].ud[0] = sx(r[21].uw[0] + 0x30);
        r[5] = r[21];
        r[6] = r[22];
        r[7] = r[23];
        if (call.callGuest(8, 0x123100, 0x127444)) // PlaneNormal
            return;
    L127444:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L127448:
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = r[19].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x127370))
                return;
            goto L127370;
        }
        word(call, r[20].uw[0] + 0x34) = r[30].uw[0];
        word(call, r[20].uw[0] + 0x38) = r[3].uw[0];
        r[2] = r[20];
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x127250, 0x12729c, 0x1272b4, 0x1272c4, 0x1272d4, 0x127314, 0x127360, 0x1273f0, 0x12742c, 0x127444,
               0x127370);

    // CreateBBox(CBox3<f> *, float (*)[4], int): a leaf (no calls).
    DC_ROUTINE(0x1274e0, "CreateBBox__FP8CBox3<f>PA4_fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x127544: goto L127544;
        default: break;
        }
        if (r[5].ud[0] == 0)
        {
            word(call, r[4].uw[0] + 0x10) = 0;
            word(call, r[4].uw[0]) = 0;
            word(call, r[4].uw[0] + 0x14) = 0;
            word(call, r[4].uw[0] + 0x4) = 0;
            word(call, r[4].uw[0] + 0x18) = 0;
            word(call, r[4].uw[0] + 0x8) = 0;
        }
        else
        {
            f[0] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0]) = f[0];
            f[0] = word(call, r[5].uw[0] + 0x4);
            word(call, r[4].uw[0] + 0x4) = f[0];
            f[0] = word(call, r[5].uw[0] + 0x8);
            word(call, r[4].uw[0] + 0x8) = f[0];
            f[0] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0] + 0x10) = f[0];
            f[0] = word(call, r[5].uw[0] + 0x4);
            word(call, r[4].uw[0] + 0x14) = f[0];
            f[0] = word(call, r[5].uw[0] + 0x8);
            word(call, r[4].uw[0] + 0x18) = f[0];
            r[7] = {};
            goto L1275f4;
        L127544:
            f[0] = word(call, r[4].uw[0]);
            f[1] = word(call, r[5].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L127560;
            }
            word(call, r[4].uw[0]) = f[1];
        L127560:
            f[0] = word(call, r[4].uw[0] + 0x4);
            f[1] = word(call, r[5].uw[0] + 0x4);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L12757c;
            }
            word(call, r[4].uw[0] + 0x4) = f[1];
        L12757c:
            f[0] = word(call, r[4].uw[0] + 0x8);
            f[1] = word(call, r[5].uw[0] + 0x8);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L127598;
            }
            word(call, r[4].uw[0] + 0x8) = f[1];
        L127598:
            f[0] = word(call, r[4].uw[0] + 0x10);
            f[1] = word(call, r[5].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1275b4;
            }
            word(call, r[4].uw[0] + 0x10) = f[1];
        L1275b4:
            f[0] = word(call, r[4].uw[0] + 0x14);
            f[1] = word(call, r[5].uw[0] + 0x4);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1275d0;
            }
            word(call, r[4].uw[0] + 0x14) = f[1];
        L1275d0:
            f[0] = word(call, r[4].uw[0] + 0x18);
            f[1] = word(call, r[5].uw[0] + 0x8);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1275ec;
            }
            word(call, r[4].uw[0] + 0x18) = f[1];
        L1275ec:
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1275f4:
            r[3].ud[0] = sd(r[7].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x127544))
                    return;
                goto L127544;
            }
        }
        return;
    }
    DC_RESUMES(0x1274e0, 0x127544);

    // CopyFrameVu1(CFrameVu1 *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nw, CFrameVu1::CFrameVu1,
    // CFrameVu1::__as, CopyFrameVu1, CFrame::SetParent.
    DC_ROUTINE(0x127610, "CopyFrameVu1__FP9CFrameVu1P14CDataAlloc2<1>", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x127650: goto L127650;
        case 0x127660: goto L127660;
        case 0x127678: goto L127678;
        case 0x127690: goto L127690;
        case 0x1276a0: goto L1276a0;
        case 0x1276bc: goto L1276bc;
        case 0x1276cc: goto L1276cc;
        case 0x1276ac: goto L1276ac;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffffc0);
        sq(call.ram, (call.sp() + 0x30), &r[31]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[17] = r[4];
        r[18] = r[5];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[5].ud[0] = 0x27;
            if (call.callGuest(8, 0x1278a0, 0x127650)) // CDataAlloc2_1_::Alloc
                return;
        L127650:
            r[4].ud[0] = 0x270;
            r[5] = r[2];
            if (call.callGuest(8, 0x127b80, 0x127660)) // __nw
                return;
        L127660:
            r[16] = r[2];
            if (r[16].ud[0] != 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x12a260, 0x127678)) // C::__ct
                    return;
            L127678:
                r[16] = r[2];
            }
            r[4] = r[16];
            r[25].ud[0] = sx(word(call, r[16].uw[0] + 0x250));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x127690))
                return;
        L127690:
            r[4] = r[16];
            r[5] = r[17];
            if (call.callGuest(8, 0x12a2b0, 0x1276a0)) // C::__as
                return;
        L1276a0:
            r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x138));
            goto L1276d4;
        L1276ac:
            r[4] = r[17];
            r[5] = r[18];
            recursed = true;
            if (call.callGuest(8, 0x127610, 0x1276bc)) // CopyFrameVu1
                return;
            if (call.recursionReturned(0x1276bc))
                return;
        L1276bc:
            r[4] = r[2];
            r[5] = r[16];
            if (call.callGuest(8, 0x128080, 0x1276cc)) // CFrame::SetParent
                return;
        L1276cc:
            r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x13c));
        L1276d4:
            if (r[17].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1276ac))
                    return;
                goto L1276ac;
            }
            r[2] = r[16];
        }
        lq(call.ram, (call.sp() + 0x30), &r[31]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.recursedReturn(recursed, {0x1276bc});
        return;
    }
    DC_RESUMES(0x127610, 0x127650, 0x127660, 0x127678, 0x127690, 0x1276a0, 0x1276bc, 0x1276cc, 0x1276ac);

    // CopyFrame(CFrame *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nw, CFrame::CFrame, CFrame::__as,
    // CopyFrame, CFrame::SetParent.
    DC_ROUTINE(0x127700, "CopyFrame__FP6CFrameP14CDataAlloc2<1>", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x127740: goto L127740;
        case 0x127750: goto L127750;
        case 0x127768: goto L127768;
        case 0x127780: goto L127780;
        case 0x127790: goto L127790;
        case 0x1277ac: goto L1277ac;
        case 0x1277bc: goto L1277bc;
        case 0x12779c: goto L12779c;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffffc0);
        sq(call.ram, (call.sp() + 0x30), &r[31]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[17] = r[4];
        r[18] = r[5];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[5].ud[0] = 0x26;
            if (call.callGuest(8, 0x1278a0, 0x127740)) // CDataAlloc2_1_::Alloc
                return;
        L127740:
            r[4].ud[0] = 0x260;
            r[5] = r[2];
            if (call.callGuest(8, 0x127b80, 0x127750)) // __nw
                return;
        L127750:
            r[16] = r[2];
            if (r[16].ud[0] != 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x12a1c0, 0x127768)) // C::__ct
                    return;
            L127768:
                r[16] = r[2];
            }
            r[4] = r[16];
            r[25].ud[0] = sx(word(call, r[16].uw[0] + 0x250));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x127780))
                return;
        L127780:
            r[4] = r[16];
            r[5] = r[17];
            if (call.callGuest(8, 0x128eb0, 0x127790)) // C::__as
                return;
        L127790:
            r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x138));
            goto L1277c4;
        L12779c:
            r[4] = r[17];
            r[5] = r[18];
            recursed = true;
            if (call.callGuest(8, 0x127700, 0x1277ac)) // CopyFrame
                return;
            if (call.recursionReturned(0x1277ac))
                return;
        L1277ac:
            r[4] = r[2];
            r[5] = r[16];
            if (call.callGuest(8, 0x128080, 0x1277bc)) // CFrame::SetParent
                return;
        L1277bc:
            r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x13c));
        L1277c4:
            if (r[17].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x12779c))
                    return;
                goto L12779c;
            }
            r[2] = r[16];
        }
        lq(call.ram, (call.sp() + 0x30), &r[31]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.recursedReturn(recursed, {0x1277ac});
        return;
    }
    DC_RESUMES(0x127700, 0x127740, 0x127750, 0x127768, 0x127780, 0x127790, 0x1277ac, 0x1277bc, 0x12779c);

    // CDataAlloc2<1>::Alloc64(int): it calls CDataAlloc2_1_::Align64, printf.
    DC_ROUTINE(0x127900, "Alloc64__14CDataAlloc2<1>Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x127920: goto L127920;
        case 0x12795c: goto L12795c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x127980, 0x127920)) // CDataAlloc2_1_::Align64
            return;
    L127920:
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
        word(call, r[17].uw[0] + 0x8) = r[3].uw[0];
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[6].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298dd0;
            if (call.callGuest(8, 0x104698, 0x12795c)) // printf
                return;
        L12795c:
            if (call.checkpoint(32, 0x12795c))
                return;
            goto L12795c;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x127900, 0x127920, 0x12795c);

    // CDataAlloc2<1>::Align64(): it calls printf.
    DC_ROUTINE(0x127980, "Align64__14CDataAlloc2<1>Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1279e4: goto L1279e4;
        default: break;
        }
        call.open(0x10, saves);
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[5].ud[0] = sx(r[6].uw[0] << 4);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[5].ud[0] = r[3].ud[0] & 0x3f;
        if (r[5].ud[0] != 0)
        {
            r[3].ud[0] = 0x40;
            r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            word(call, r[4].uw[0] + 0x8) = r[3].uw[0];
        }
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298dd0;
            if (call.callGuest(8, 0x104698, 0x1279e4)) // printf
                return;
        L1279e4:
            if (call.checkpoint(32, 0x1279e4))
                return;
            goto L1279e4;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x127980, 0x1279e4);

    // CDataAlloc<1,1690000>::Alloc64(int): it calls CDataAlloc_1_1690000_::Align64, printf.
    DC_ROUTINE(0x127a00, "Alloc64__21CDataAlloc<1,1690000>Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x127a20: goto L127a20;
        case 0x127a74: goto L127a74;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x127aa0, 0x127a20)) // CDataAlloc_1_1690000_::Align64
            return;
    L127a20:
        r[1].ud[0] = 0x19d0000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x6700));
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x19d0000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x6700) = r[3].uw[0];
        r[1].ud[0] = 0x19d0000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x6700));
        r[3].ud[0] = 0x190000;
        r[6].ud[0] = r[3].ud[0] | 0xc990;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298dd0;
            if (call.callGuest(8, 0x104698, 0x127a74)) // printf
                return;
        L127a74:
            if (call.checkpoint(32, 0x127a74))
                return;
            goto L127a74;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x127a00, 0x127a20, 0x127a74);

    // CCloth::Initialize(CDataAlloc2<1> *): it calls CDataAlloc2_1_::Align64, CCloth::CreateVUData,
    // CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Alloc64, sceVu0CopyVector, sceVu0AddVector, sceVu0SubVector, vuabs.
    DC_ROUTINE(0x13cbf0, "Initialize__6CClothFP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13cc38: goto L13cc38;
        case 0x13cc5c: goto L13cc5c;
        case 0x13cc70: goto L13cc70;
        case 0x13cc80: goto L13cc80;
        case 0x13cc94: goto L13cc94;
        case 0x13ccec: goto L13ccec;
        case 0x13ccfc: goto L13ccfc;
        case 0x13cd0c: goto L13cd0c;
        case 0x13cd1c: goto L13cd1c;
        case 0x13ccbc: goto L13ccbc;
        case 0x13cca4: goto L13cca4;
        case 0x13cd94: goto L13cd94;
        case 0x13cda4: goto L13cda4;
        case 0x13cd70: goto L13cd70;
        case 0x13cd64: goto L13cd64;
        case 0x13ce08: goto L13ce08;
        case 0x13cdec: goto L13cdec;
        case 0x13cec4: goto L13cec4;
        case 0x13cf08: goto L13cf08;
        case 0x13cf40: goto L13cf40;
        case 0x13cf4c: goto L13cf4c;
        case 0x13cf8c: goto L13cf8c;
        case 0x13cfb8: goto L13cfb8;
        case 0x13cfdc: goto L13cfdc;
        case 0x13cfe8: goto L13cfe8;
        case 0x13ce7c: goto L13ce7c;
        case 0x13ce70: goto L13ce70;
        default: break;
        }
        call.open(0xb0, saves);
        r[16] = r[4];
        r[17] = r[5];
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = 0x2b0000;
            r[17].ud[0] = 0x2ab010;
        }
        r[4] = r[17];
        if (call.callGuest(8, 0x127980, 0x13cc38)) // CDataAlloc2_1_::Align64
            return;
    L13cc38:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        DC_FIELD(CCloth, word24, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(DC_FIELD(CCloth, word24, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x13c5f0, 0x13cc5c)) // CCloth::CreateVUData
            return;
    L13cc5c:
        DC_FIELD(CCloth, vuDataQwords, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[5].ud[0] = sx(DC_FIELD(CCloth, vuDataQwords, call.ram, r[16].uw[0]));
        r[4] = r[17];
        if (call.callGuest(8, 0x1278a0, 0x13cc70)) // CDataAlloc2_1_::Alloc
            return;
    L13cc70:
        r[5].ud[0] = sx(DC_FIELD(CCloth, vuDataQwords, call.ram, r[16].uw[0]));
        r[4] = r[17];
        if (call.callGuest(8, 0x127900, 0x13cc80)) // CDataAlloc2_1_::Alloc64
            return;
    L13cc80:
        DC_FIELD(CCloth, word28, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(DC_FIELD(CCloth, word28, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x13c5f0, 0x13cc94)) // CCloth::CreateVUData
            return;
    L13cc94:
        DC_FIELD(CCloth, vuDataQwords, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[17] = {};
        goto L13cd48;
    L13cca4:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0] + 0x7110) = 0;
        r[18] = {};
        goto L13cd34;
    L13ccbc:
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251540;
        r[5].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[20].ud[0] = sx(r[18].uw[0] << 8);
        r[2].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
        r[19].ud[0] = sx(r[17].uw[0] << 4);
        r[21].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(r[21].uw[0] + 0x2110);
        if (call.callGuest(8, 0x121830, 0x13ccec)) // sceVu0CopyVector
            return;
    L13ccec:
        r[4].ud[0] = sx(r[21].uw[0] + 0x4110);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x13ccfc)) // sceVu0CopyVector
            return;
    L13ccfc:
        r[4].ud[0] = sx(r[21].uw[0] + 0x5110);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x13cd0c)) // sceVu0CopyVector
            return;
    L13cd0c:
        r[4].ud[0] = sx(r[21].uw[0] + 0x3110);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x13cd1c)) // sceVu0CopyVector
            return;
    L13cd1c:
        r[4].ud[0] = 0x3f800000;
        r[3].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0] + 0x111c) = r[4].uw[0];
        word(call, r[3].uw[0] + 0x211c) = r[4].uw[0];
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L13cd34:
        r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13ccbc))
                return;
            goto L13ccbc;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13cd48:
        r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13cca4))
                return;
            goto L13cca4;
        }
        r[17] = {};
        goto L13cdbc;
    L13cd64:
        r[18] = {};
        goto L13cda8;
    L13cd70:
        r[2].ud[0] = sx(r[18].uw[0] << 8);
        r[3].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[19].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[20].ud[0] = sx(r[19].uw[0] + 0x1110);
        r[4].ud[0] = sx(r[19].uw[0] + 0x2110);
        r[5] = r[20];
        if (call.callGuest(8, 0x121830, 0x13cd94)) // sceVu0CopyVector
            return;
    L13cd94:
        r[4].ud[0] = sx(r[19].uw[0] + 0x110);
        r[5] = r[20];
        if (call.callGuest(8, 0x121830, 0x13cda4)) // sceVu0CopyVector
            return;
    L13cda4:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L13cda8:
        r[3].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13cd70))
                return;
            goto L13cd70;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13cdbc:
        r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13cd64))
                return;
            goto L13cd64;
        }
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x251550;
        r[4].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[17] = {};
        goto L13ce0c;
    L13cdec:
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        r[6].ud[0] = sx(r[2].uw[0] + 0x110);
        if (call.callGuest(8, 0x1217a0, 0x13ce08)) // sceVu0AddVector
            return;
    L13ce08:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13ce0c:
        r[4].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13cdec))
                return;
            goto L13cdec;
        }
        f[0] = r[4].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, call.sp() + 0x90);
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x100) = f[0];
        f[0] = DC_FIELD(CCloth, rows, call.ram, r[16].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, call.sp() + 0x94);
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x104) = f[0];
        f[0] = DC_FIELD(CCloth, rows, call.ram, r[16].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, call.sp() + 0x98);
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x108) = f[0];
        r[3].ud[0] = 0x3f800000;
        word(call, r[16].uw[0] + 0x10c) = r[3].uw[0];
        r[17] = {};
        goto L13d00c;
    L13ce70:
        r[18] = {};
        goto L13cff8;
    L13ce7c:
        r[4].ud[0] = sx(r[18].uw[0] + 0x1);
        r[5].ud[0] = sx(r[18].uw[0] - 0x1);
        r[19].ud[0] = sx(r[17].uw[0] - 0x1);
        r[20].ud[0] = sx(r[17].uw[0] + 0x1);
        if (sd(r[5].ud[0]) > 0)
        {
            r[4].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[18].uw[0] << 8);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] << 8);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(r[3].uw[0] + 0x1110);
            r[6].ud[0] = sx(r[2].uw[0] + 0x1110);
            if (call.callGuest(8, 0x1217b8, 0x13cec4)) // sceVu0SubVector
                return;
        L13cec4:
        }
        else
        {
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(r[17].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] << 8);
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[5].uw[0] << 8);
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[3].uw[0] + 0x1110);
                r[6].ud[0] = sx(r[2].uw[0] + 0x1110);
                if (call.callGuest(8, 0x1217b8, 0x13cf08)) // sceVu0SubVector
                    return;
            L13cf08:
                goto L13cf40;
            }
            r[5].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[18].uw[0] << 8);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] << 8);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(r[3].uw[0] + 0x1110);
            r[6].ud[0] = sx(r[2].uw[0] + 0x1110);
            if (call.callGuest(8, 0x1217b8, 0x13cf40)) // sceVu0SubVector
                return;
        }
    L13cf40:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x13b450, 0x13cf4c)) // vuabs
            return;
    L13cf4c:
        r[21].ud[0] = sx(r[18].uw[0] << 8);
        r[4].ud[0] = sx(r[21].uw[0] + r[16].uw[0]);
        r[22].ud[0] = sx(r[17].uw[0] << 4);
        r[3].ud[0] = sx(r[22].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x3110) = f[0];
        r[2].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[16].uw[0]));
        r[2].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[19].uw[0] << 4);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(r[3].uw[0] + 0x1110);
            r[6].ud[0] = sx(r[2].uw[0] + 0x1110);
            if (call.callGuest(8, 0x1217b8, 0x13cf8c)) // sceVu0SubVector
                return;
        L13cf8c:
        }
        else
        {
            if (sd(r[19].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[20].uw[0] << 4);
                r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[3].uw[0] + 0x1110);
                r[6].ud[0] = sx(r[2].uw[0] + 0x1110);
                if (call.callGuest(8, 0x1217b8, 0x13cfb8)) // sceVu0SubVector
                    return;
            L13cfb8:
                goto L13cfdc;
            }
            r[2].ud[0] = sx(r[20].uw[0] << 4);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(r[3].uw[0] + 0x1110);
            r[6].ud[0] = sx(r[2].uw[0] + 0x1110);
            if (call.callGuest(8, 0x1217b8, 0x13cfdc)) // sceVu0SubVector
                return;
        }
    L13cfdc:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x13b450, 0x13cfe8)) // vuabs
            return;
    L13cfe8:
        r[3].ud[0] = sx(r[21].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0] + 0x3114) = f[0];
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L13cff8:
        r[6].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13ce7c))
                return;
            goto L13ce7c;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13d00c:
        r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[16].uw[0]));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13ce70))
                return;
            goto L13ce70;
        }
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x13cbf0, 0x13cc38, 0x13cc5c, 0x13cc70, 0x13cc80, 0x13cc94, 0x13ccec, 0x13ccfc, 0x13cd0c, 0x13cd1c,
               0x13ccbc, 0x13cca4, 0x13cd94, 0x13cda4, 0x13cd70, 0x13cd64, 0x13ce08, 0x13cdec, 0x13cec4, 0x13cf08,
               0x13cf40, 0x13cf4c, 0x13cf8c, 0x13cfb8, 0x13cfdc, 0x13cfe8, 0x13ce7c, 0x13ce70);

    // CCloth::Initialize(MDT_HEADER *, CDataAlloc2<1> *): it calls sceVu0CopyVector, memcpy.
    DC_ROUTINE(0x13d050, "Initialize__6CClothFP10MDT_HEADERP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13d11c: goto L13d11c;
        case 0x13d158: goto L13d158;
        case 0x13d1a4: goto L13d1a4;
        case 0x13d16c: goto L13d16c;
        case 0x13d12c: goto L13d12c;
        case 0x13d0e4: goto L13d0e4;
        case 0x13d0d8: goto L13d0d8;
        case 0x13d21c: goto L13d21c;
        default: break;
        }
        call.open(0x120, saves);
        r[22] = r[4];
        word(call, call.sp() + 0x11c) = r[6].uw[0];
        if (r[5].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MdtHeader, vertexOffset, call.ram, r[5].uw[0]));
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0xa0) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(MdtHeader, vectorTableOffset, call.ram, r[5].uw[0]));
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(MdtHeader, recordTableOffset, call.ram, r[5].uw[0]));
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(MdtHeader, polygonOffset, call.ram, r[5].uw[0]));
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[16].ud[0] = sx(r[2].uw[0] + 0x10);
            word(call, call.sp() + 0xdc) = r[16].uw[0];
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            word(call, call.sp() + 0xf0) = 0;
            r[17] = {};
            goto L13d1f4;
        L13d0d8:
            r[18] = {};
            goto L13d1e0;
        L13d0e4:
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x100) = r[2].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] << 8);
            r[3].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[18].uw[0] << 4);
            r[30].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x100));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[30].uw[0] + 0x1110);
            if (call.callGuest(8, 0x121830, 0x13d11c)) // sceVu0CopyVector
                return;
        L13d11c:
            r[16].ud[0] = sx(word(call, call.sp() + 0xdc));
            r[23] = {};
            goto L13d1cc;
        L13d12c:
            r[19].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[22].uw[0] + 0x60);
            r[6].ud[0] = 0x60;
            if (call.callGuest(8, 0x1033b0, 0x13d158)) // memcpy
                return;
        L13d158:
            r[16].ud[0] = sx(r[16].uw[0] + 0xc);
            r[20] = r[16];
            r[21] = {};
            goto L13d1ac;
        L13d16c:
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(word(call, call.sp() + 0x100));
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                word(call, call.sp() + 0xf0) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[30].uw[0] + 0x6110);
                if (call.callGuest(8, 0x121830, 0x13d1a4)) // sceVu0CopyVector
                    return;
            }
        L13d1a4:
            r[20].ud[0] = sx(r[20].uw[0] + 0xc);
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L13d1ac:
            r[2].ud[0] = sd(r[21].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13d16c))
                    return;
                goto L13d16c;
            }
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[23].ud[0] = sx(r[23].uw[0] + 0x1);
        L13d1cc:
            r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
            r[2].ud[0] = sd(r[23].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13d12c))
                    return;
                goto L13d12c;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L13d1e0:
            r[3].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[22].uw[0]));
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13d0e4))
                    return;
                goto L13d0e4;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13d1f4:
            r[2].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[22].uw[0]));
            r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13d0d8))
                    return;
                goto L13d0d8;
            }
            r[4] = r[22];
            r[5].ud[0] = sx(word(call, call.sp() + 0x11c));
            r[25].ud[0] = sx(DC_FIELD(CCloth, vtable, call.ram, r[22].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x20));
            if (call.callGuest(8, r[25].uw[0], 0x13d21c))
                return;
        }
    L13d21c:
        goto out;
    out:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x13d050, 0x13d11c, 0x13d158, 0x13d1a4, 0x13d16c, 0x13d12c, 0x13d0e4, 0x13d0d8, 0x13d21c);

    // CDataAlloc<1,6000>::Alloc(int): it calls printf.
    DC_ROUTINE(0x143720, "Alloc__18CDataAlloc<1,6000>Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x14375c: goto L14375c;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(word(call, r[1].uw[0] + 0x7700));
        r[3].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[1].ud[0] = sd(r[3].ud[0]) < 6001 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x2996b0;
            r[5] = r[6];
            r[6].ud[0] = 0x1770;
            if (call.callGuest(8, 0x104698, 0x14375c)) // printf
                return;
        L14375c:
            if (call.checkpoint(32, 0x14375c))
                return;
            goto L14375c;
        }
        r[2].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x7700) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x143720, 0x14375c);

    // CDataAlloc<1,6000>::Align64(): it calls printf.
    DC_ROUTINE(0x143790, "Align64__18CDataAlloc<1,6000>Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x143808: goto L143808;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x7700));
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[6].ud[0] = r[3].ud[0] & 0x3f;
        if (r[6].ud[0] != 0)
        {
            r[3].ud[0] = 0x40;
            r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] >> 4);
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x7700) = r[3].uw[0];
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x7700));
        r[3].ud[0] = sd(r[5].ud[0]) < 6000 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x2996b0;
            r[6].ud[0] = 0x1770;
            if (call.callGuest(8, 0x104698, 0x143808)) // printf
                return;
        L143808:
            if (call.checkpoint(32, 0x143808))
                return;
            goto L143808;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x143790, 0x143808);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it calls
    // set3DSprite.
    DC_ROUTINE(0x15d470, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15d494: goto L15d494;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(call.sp() + 0x1c);
        f[0] = gpWord(call, -0x7904);
        word(call, r[2].uw[0]) = f[0];
        byte(call, call.sp() + 0x1f) = static_cast<uint8_t>(r[11].uw[0]);
        r[11] = r[2];
        if (call.callGuest(8, 0x15d4b0, 0x15d494)) // set3DSprite
            return;
    L15d494:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x15d470, 0x15d494);

    // CWind::CWind(): it calls rand.
    DC_ROUTINE(0x13b5e0, "__ct__5CWindFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13b5fc: goto L13b5fc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(CWind, velocity, call.ram, r[4].uw[0]) = 0;
        if (call.callGuest(8, 0x1046f8, 0x13b5fc)) // rand
            return;
    L13b5fc:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        DC_FIELD(CWind, gust, call.ram, r[16].uw[0]) = f[0];
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13b5e0, 0x13b5fc);

    // CCloth::CCloth(int, int, float): it calls CVisualVu1::CVisualVu1, CCloth::InitParam.
    DC_ROUTINE(0x13cb70, "__ct__6CClothFiif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13cba0: goto L13cba0;
        case 0x13cbb8: goto L13cbb8;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        f[20] = f[12];
        if (call.callGuest(8, 0x134f00, 0x13cba0)) // CVisualVu1::__ct
            return;
    L13cba0:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1390;
        DC_FIELD(CCloth, vtable, call.ram, r[18].uw[0]) = r[2].uw[0];
        r[4] = r[18];
        if (call.callGuest(8, 0x13c9b0, 0x13cbb8)) // CCloth::InitParam
            return;
    L13cbb8:
        DC_FIELD(CCloth, rows, call.ram, r[18].uw[0]) = r[17].uw[0];
        DC_FIELD(CCloth, columns, call.ram, r[18].uw[0]) = r[16].uw[0];
        DC_FIELD(CCloth, word34, call.ram, r[18].uw[0]) = f[20];
        r[2] = r[18];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x13cb70, 0x13cba0, 0x13cbb8);

    // CBound::CBound(float, float, float): it calls CBound::InitParam, CBound::SetDir.
    DC_ROUTINE(0x13dd70, "__ct__6CBoundFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13ddac: goto L13ddac;
        case 0x13de68: goto L13de68;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1380;
        DC_FIELD(CBound, vtable, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x13dcf0, 0x13ddac)) // CBound::InitParam
            return;
    L13ddac:
        DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]) = f[22];
        DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]) = f[21];
        DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]) = f[20];
        f[1] = DC_FIELD(CBound, sizeX, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13dde8;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[22]);
        DC_FIELD(CBound, invSizeX, call.ram, r[16].uw[0]) = f[0];
    L13dde8:
        f[1] = DC_FIELD(CBound, sizeY, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13de18;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[21]);
        DC_FIELD(CBound, invSizeY, call.ram, r[16].uw[0]) = f[0];
    L13de18:
        f[1] = DC_FIELD(CBound, sizeZ, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L13de48;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        DC_FIELD(CBound, invSizeZ, call.ram, r[16].uw[0]) = f[0];
    L13de48:
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251570;
        r[5].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[4] = r[16];
        if (call.callGuest(8, 0x13d8a0, 0x13de68)) // CBound::SetDir
            return;
    L13de68:
        r[2] = r[16];
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x13dd70, 0x13ddac, 0x13de68);

    // CObject::CObject(): it calls CObject::CObject.
    DC_ROUTINE(0x143650, "__ct__7CObjectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x143668: goto L143668;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x157010, 0x143668)) // CObject::CObject
            return;
    L143668:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x143650, 0x143668);

    // CSHOT_EFFECT::CSHOT_EFFECT(): it calls CCharacter::CCharacter, __construct_array.
    DC_ROUTINE(0x143680, "__ct__12CSHOT_EFFECTFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14369c: goto L14369c;
        case 0x1436bc: goto L1436bc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x143530, 0x14369c)) // CCharacter::CCharacter
            return;
    L14369c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x11c0);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1436bc)) // __construct_array
            return;
    L1436bc:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143680, 0x14369c, 0x1436bc);

    // CHitMark::CHitMark(): it calls CObject::CObject.
    DC_ROUTINE(0x1436e0, "__ct__8CHitMarkFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1436f8: goto L1436f8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x143650, 0x1436f8)) // CObject::__ct
            return;
    L1436f8:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1720;
        DC_FIELD(CHitMark, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1436e0, 0x1436f8);

    // CDataAlloc2<1>::CDataAlloc2<1>(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_ROUTINE(0x143820, "__ct__14CDataAlloc2<1>Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x143834: goto L143834;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x143834)) // CDataAlloc2_1_::__ct
            return;
    L143834:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x143820, 0x143834);

    // CDataAlloc<1,6000>::CDataAlloc<1,6000>(): a leaf (no calls).
    DC_ROUTINE(0x143850, "__ct__18CDataAlloc<1,6000>Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x7700) = 0;
        r[2] = r[4];
        return;
    }

    // CScriptInterpreter::CScriptInterpreter(): a leaf (no calls).
    DC_ROUTINE(0x15f2b0, "__ct__18CScriptInterpreterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, readPos, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, script, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, script, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, scriptSize, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, readPos, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, bufferUsed, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CScriptInterpreter, command, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CScriptInterpreter, tags, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CScriptInterpreter, functions, call.ram, r[4].uw[0]) = 0;
        r[2] = r[4];
        return;
    }

    // CCloth::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_ROUTINE(0x13c470, "DrawVu1__6CClothFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13c4c8: goto L13c4c8;
        case 0x13c504: goto L13c504;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[11];
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
        if (call.callGuest(8, 0x13c5f0, 0x13c4c8)) // CCloth::CreateVUData
            return;
    L13c4c8:
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
        DC_FIELD(CCloth, vuData, call.ram, r[22].uw[0]) = r[2].uw[0];
        r[4] = r[22];
        r[5] = r[21];
        r[6] = r[20];
        r[7] = r[19];
        r[8] = r[18];
        r[9] = r[17];
        r[10] = r[16];
        r[11] = {};
        if (call.callGuest(8, 0x135000, 0x13c504)) // CVisualVu1::DrawVu1
            return;
    L13c504:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x13c470, 0x13c4c8, 0x13c504);
    DC_REPLACED(0x13c470);

    // CCloth::CreateVUData(unsigned int *): it calls SetMaterial, CTextureManager::GetTexture, SetTEX0.
    DC_ROUTINE(0x13c5f0, "CreateVUData__6CClothFPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x13c6b4: goto L13c6b4;
        case 0x13c6d0: goto L13c6d0;
        case 0x13c6f0: goto L13c6f0;
        case 0x13c714: goto L13c714;
        case 0x13c7d0: goto L13c7d0;
        case 0x13c854: goto L13c854;
        case 0x13c724: goto L13c724;
        default: break;
        }
        call.open(0x100, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[18] = {};
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x2514e0;
        r[3].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x2514f0;
        r[3].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251500;
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251510;
        r[3].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251520;
        r[3].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        f[0] = gpWord(call, -0x7f84);
        word(call, call.sp() + 0xb0) = f[0];
        word(call, call.sp() + 0xb4) = f[0];
        word(call, call.sp() + 0xb8) = f[0];
        word(call, call.sp() + 0xbc) = 0;
        lq(call.ram, r[3].uw[0], &r[2]);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        sq(call.ram, r[5].uw[0], &r[2]);
        lq(call.ram, r[3].uw[0], &r[3]);
        r[2].ud[0] = sx(call.sp() + 0xc0);
        sq(call.ram, r[2].uw[0], &r[3]);
        r[19] = {};
        r[4] = r[16];
        if (call.callGuest(8, 0x134d40, 0x13c6b4)) // SetMaterial
            return;
    L13c6b4:
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(r[17].uw[0] + 0x94);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13c6d0)) // CTextureManager::GetTexture
            return;
    L13c6d0:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[4].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            r[5].ud[0] = dword(call, r[2].uw[0] + 0x28);
            r[6].ud[0] = dword(call, r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x134dc0, 0x13c6f0)) // SetTEX0
                return;
        L13c6f0:
            r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        }
        else
        {
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[4].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x134dc0, 0x13c714)) // SetTEX0
                return;
        L13c714:
            r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        }
        r[3] = {};
        goto L13c934;
    L13c724:
        r[9].ud[0] = sx(DC_FIELD(CCloth, columns, call.ram, r[17].uw[0]));
        r[4].ud[0] = sx(r[9].uw[0] << 1);
        r[5] = {};
        r[2].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[6]);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        sq(call.ram, r[2].uw[0], &r[6]);
        r[6].ud[0] = sx(r[18].uw[0] + 0x3);
        r[8].ud[0] = r[4].ud[0] | 0x8000;
        r[2].ud[0] = sx(r[18].uw[0] + 0x4);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[7].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        word(call, r[7].uw[0]) = r[8].uw[0];
        r[2].ud[0] = 0x302e0000;
        r[2].ud[0] = r[2].ud[0] | 0x4000;
        word(call, r[7].uw[0] + 0x4) = r[2].uw[0];
        r[2].ud[0] = 0x412;
        word(call, r[7].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[7].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx(r[18].uw[0] + 0x8);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[7].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        word(call, r[7].uw[0]) = r[4].uw[0];
        r[2].ud[0] = 4;
        word(call, r[7].uw[0] + 0x4) = r[2].uw[0];
        word(call, r[7].uw[0] + 0x8) = 0;
        word(call, r[7].uw[0] + 0xc) = 0;
        r[18].ud[0] = sx(r[18].uw[0] + 0xc);
        r[5].ud[0] = sx(r[5].uw[0] + 0x2);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[7].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[9].uw[0] << 5);
        r[8].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
        r[9].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x7110));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
            goto L13c830;
        L13c7d0:
            r[10].ud[0] = sx(r[3].uw[0] + 0x1);
            r[10].ud[0] = sx(r[10].uw[0] << 8);
            r[10].ud[0] = sx(r[17].uw[0] + r[10].uw[0]);
            r[12].ud[0] = sx(r[2].uw[0] << 4);
            r[11].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
            lq(call.ram, (r[11].uw[0] + 0x1110), &r[10]);
            sq(call.ram, r[7].uw[0], &r[10]);
            lq(call.ram, (r[11].uw[0] + 0x5110), &r[10]);
            sq(call.ram, r[8].uw[0], &r[10]);
            lq(call.ram, (r[11].uw[0] + 0x6110), &r[10]);
            sq(call.ram, r[9].uw[0], &r[10]);
            r[10].ud[0] = sx(r[3].uw[0] << 8);
            r[10].ud[0] = sx(r[17].uw[0] + r[10].uw[0]);
            r[11].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
            lq(call.ram, (r[11].uw[0] + 0x1110), &r[10]);
            sq(call.ram, (r[7].uw[0] + 0x10), &r[10]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x20);
            lq(call.ram, (r[11].uw[0] + 0x5110), &r[10]);
            sq(call.ram, (r[8].uw[0] + 0x10), &r[10]);
            r[8].ud[0] = sx(r[8].uw[0] + 0x20);
            lq(call.ram, (r[11].uw[0] + 0x6110), &r[10]);
            sq(call.ram, (r[9].uw[0] + 0x10), &r[10]);
            r[9].ud[0] = sx(r[9].uw[0] + 0x20);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L13c830:
            r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
            r[10].ud[0] = sd(r[2].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
            if (r[10].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13c7d0))
                    return;
                goto L13c7d0;
            }
        }
        else
        {
            r[2] = {};
            goto L13c8b4;
        L13c854:
            r[10].ud[0] = sx(r[3].uw[0] << 8);
            r[10].ud[0] = sx(r[17].uw[0] + r[10].uw[0]);
            r[12].ud[0] = sx(r[2].uw[0] << 4);
            r[11].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
            lq(call.ram, (r[11].uw[0] + 0x1110), &r[10]);
            sq(call.ram, r[7].uw[0], &r[10]);
            lq(call.ram, (r[11].uw[0] + 0x5110), &r[10]);
            sq(call.ram, r[8].uw[0], &r[10]);
            lq(call.ram, (r[11].uw[0] + 0x6110), &r[10]);
            sq(call.ram, r[9].uw[0], &r[10]);
            r[10].ud[0] = sx(r[3].uw[0] + 0x1);
            r[10].ud[0] = sx(r[10].uw[0] << 8);
            r[10].ud[0] = sx(r[17].uw[0] + r[10].uw[0]);
            r[11].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
            lq(call.ram, (r[11].uw[0] + 0x1110), &r[10]);
            sq(call.ram, (r[7].uw[0] + 0x10), &r[10]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x20);
            lq(call.ram, (r[11].uw[0] + 0x5110), &r[10]);
            sq(call.ram, (r[8].uw[0] + 0x10), &r[10]);
            r[8].ud[0] = sx(r[8].uw[0] + 0x20);
            lq(call.ram, (r[11].uw[0] + 0x6110), &r[10]);
            sq(call.ram, (r[9].uw[0] + 0x10), &r[10]);
            r[9].ud[0] = sx(r[9].uw[0] + 0x20);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L13c8b4:
            r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
            r[10].ud[0] = sd(r[2].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
            if (r[10].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13c854))
                    return;
                goto L13c854;
            }
        }
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 16);
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[4].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        word(call, r[4].uw[0]) = r[2].uw[0];
        if (r[19].ud[0] == 0)
        {
            r[2].ud[0] = sx(call.sp() + 0x60);
            lq(call.ram, r[2].uw[0], &r[4]);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            sq(call.ram, r[2].uw[0], &r[4]);
            r[19].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = sx(call.sp() + 0x70);
            lq(call.ram, r[2].uw[0], &r[4]);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            sq(call.ram, r[2].uw[0], &r[4]);
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x4);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L13c934:
        r[2].ud[0] = sx(DC_FIELD(CCloth, rows, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13c724))
                return;
            goto L13c724;
        }
        r[2].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        sq(call.ram, r[2].uw[0], &r[3]);
        r[3].ud[0] = sx(r[18].uw[0] + 0x4);
        r[2].ud[0] = r[3].ud[0] & 0x3;
        if (sd(r[3].ud[0]) < 0)
        {
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x4);
            }
        }
        r[3].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[18].uw[0] + 0x4);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x13c5f0, 0x13c6b4, 0x13c6d0, 0x13c6f0, 0x13c714, 0x13c7d0, 0x13c854, 0x13c724);
    DC_REPLACED(0x13c5f0);

    // openGiftag(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag.
    DC_ROUTINE(0x13dea0, "openGiftag__FP13sceVif1Packet", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13debc: goto L13debc;
        case 0x13decc: goto L13decc;
        case 0x13dee4: goto L13dee4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x13debc)) // sceVif1PkCnt
            return;
    L13debc:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x13decc)) // sceVif1PkOpenDirectCode
            return;
    L13decc:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x13dee4)) // sceVif1PkOpenGifTag
            return;
    L13dee4:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13dea0, 0x13debc, 0x13decc, 0x13dee4);
    DC_REPLACED(0x13dea0);

    // closeGiftag(sceVif1Packet *): it calls sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x13df00, "closeGiftag__FP13sceVif1Packet", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13df18: goto L13df18;
        case 0x13df24: goto L13df24;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x120ed8, 0x13df18)) // sceVif1PkCloseGifTag
            return;
    L13df18:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x13df24)) // sceVif1PkCloseDirectCode
            return;
    L13df24:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13df00, 0x13df18, 0x13df24);
    DC_REPLACED(0x13df00);
}
