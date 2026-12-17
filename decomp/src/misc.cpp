// Small routines of their own: CBound's direction, the editor's key lock check, the
// texture filter switch, CheckChar.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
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
        if (call.from == 0x1278d4)
            goto hang;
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
    hang:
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
            const uint32_t kind = *Ptr<uint32_t>{call.ram, r[4].uw[0] + 0xe0};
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
        r[4].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[16].uw[0]});
        if (r[4].ud[0] != 0)
        {
            if (call.callSite(8, 0x13dc70, 0x13dcd0))
                return;
            boundUpDate(call, 0);
            if (call.left())
                return;
        }
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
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
        const uint32_t status = *Ptr<uint32_t>{call.ram, call.gpRelative(-0x6388)};
        const int32_t who = *Ptr<int8_t>{call.ram, status + 4};
        const uint64_t bits = sx(*Ptr<uint32_t>{call.ram, status + static_cast<uint32_t>(who << 2) + 0x42c8});
        const uint64_t hit = bits & call.ctx->r[4].ud[0];
        call.leave64(3, hit);
        call.ctx->r[2].ud[0] = hit != 0 ? 1 : 0;
    }

    // int GetMenuLangFlag(): the menu's language (a gp word).
    DC_ROUTINE(0x22ba00, "GetMenuLangFlag__Fv", leaf, v0) { call.ret(*Ptr<uint32_t>{call.ram, call.gpRelative(-0x7968)}); }

    // int EdCheckItemOver(): the save data's "items over" word (GetDngStatus + 0x431C).
    DC_ROUTINE(0x173210, "EdCheckItemOver__Fv", calls, v0)
    {
        if (call.from != 0x173224)
        {
            call.open(0x10, {{31, 0}});
            call.leave(4, *Ptr<uint32_t>{call.ram, call.gpRelative(-0x72e4)});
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
        if (call.from == 0x22df0c)
            goto digit;
        r[2].ud[0] = 1;
        goto test;
    digit:
        r[3].ud[0] = 10;
        {
            const int32_t n = static_cast<int32_t>(r[4].uw[0]);
            call.ctx->lo = sx(static_cast<uint32_t>(n / 10));
            call.ctx->hi = sx(static_cast<uint32_t>(n % 10));
        }
        r[4].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[2].uw[0] + 1);
    test:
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
        if (call.from == 0x17dd80)
            goto found;
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[16] = r[6];
        if (r[4].ud[0] == 0 || r[5].ud[0] == 0)
            goto done;
        if (call.callGuest(8, 0x128700, 0x17dd80))
            return;
    found:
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
        if (call.from == 0x22ddbc)
            goto info;
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(r[4].ud[0])));
        if (call.callGuest(8, 0x1d0dd0, 0x22ddbc)) // GetCommonItemInfo
            return;
    info:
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
}
