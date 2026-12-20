// ClsMes, the message window (6080 bytes an object: the town editor's, the common menus', the system message's and the
// others in the .bss, two of them inside native blocks): its buffer, its text lines' widths and lengths, the window's
// size table, its textures made from the font (the gaiji, the special glyphs, included), its frame and balloon, its
// step, its pages and its draw (DrawMesWin: the window, its text and its cursor as sprites; the port draws those
// natively from its set2DSprite hooks, and the VIF/GS packets built here are the ones the original writes in RAM).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void ClsMes::SetBuff_system(short *): the system text's buffer set.
    DC_ROUTINE(0x14da30, "SetBuff_system__6ClsMesFPs", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(ClsMes, systemText, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, systemText, call.ram, r[4].uw[0]));
        DC_FIELD(ClsMes, systemTextData, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, systemText, call.ram, r[4].uw[0]));
        r[5].ud[0] = half(call, r[3].uw[0] + 0x2);
        r[3].ud[0] = sx(DC_FIELD(ClsMes, systemTextData, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        DC_FIELD(ClsMes, systemTextData, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // void ClsMes::Preset(int): a window set up for a message.
    DC_ROUTINE(0x14da60, "Preset__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14dacc: goto L14dacc;
        case 0x14db14: goto L14db14;
        case 0x14db78: goto L14db78;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = 3;
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 4;
            if (r[5].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[5].ud[0] != r[3].ud[0])
                {
                    if (r[5].ud[0] != 0)
                    {
                        r[3].ud[0] = 1;
                        if (r[5].ud[0] != r[3].ud[0])
                        {
                            goto L14db98;
                        }
                        DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
                        DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = 0;
                        DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffff80bf0000ull;
                        r[4].ud[0] = r[2].ud[0] | 0xbfbf;
                        if (call.callGuest(8, 0x14ca10, 0x14dacc)) // Color2Clut
                            return;
                    L14dacc:
                        r[3].ud[0] = r[2].ud[0] & 0xff;
                        DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[3].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
                        DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
                        r[3].ud[0] = 2;
                        DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[3].uw[0];
                        DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = 0;
                        r[3].ud[0] = 1;
                        DC_FIELD(ClsMes, centerText, call.ram, r[16].uw[0]) = r[3].uw[0];
                        DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = 0;
                        goto L14db98;
                    }
                    r[2].ud[0] = 1;
                    DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 0xffffffff80300000ull;
                    r[4].ud[0] = r[2].ud[0] | 0x4045;
                    if (call.callGuest(8, 0x14ca10, 0x14db14)) // Color2Clut
                        return;
                L14db14:
                    r[3].ud[0] = r[2].ud[0] & 0xff;
                    DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
                    DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 1;
                    DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[3].uw[0];
                    DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = r[3].uw[0];
                    DC_FIELD(ClsMes, centerText, call.ram, r[16].uw[0]) = r[3].uw[0];
                    DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = r[3].uw[0];
                    goto L14db98;
                }
                DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = 0;
                DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = 0;
                r[3].ud[0] = 1;
                DC_FIELD(ClsMes, centerText, call.ram, r[16].uw[0]) = r[3].uw[0];
                DC_FIELD(ClsMes, autoPage, call.ram, r[16].uw[0]) = r[3].uw[0];
                goto L14db98;
            }
            DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]) = 0;
            r[2].ud[0] = 0xffffffff80660000ull;
            r[4].ud[0] = r[2].ud[0] | 0xcee7;
            if (call.callGuest(8, 0x14ca10, 0x14db78)) // Color2Clut
                return;
        L14db78:
            r[3].ud[0] = r[2].ud[0] & 0xff;
            DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
            DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 3;
            DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[3].uw[0];
            DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = 0;
        }
    L14db98:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x14da60, 0x14dacc, 0x14db14, 0x14db78);

    // void ClsMes::InitMesWinTbl(): the window size table cleared.
    DC_ROUTINE(0x14f590, "InitMesWinTbl__6ClsMesFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x14f59c: goto L14f59c;
        default: break;
        }
        r[5] = {};
        goto L14f5bc;
    L14f59c:
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        half(call, r[3].uw[0] + 0xc4) = static_cast<uint16_t>(0);
        half(call, r[3].uw[0] + 0xc6) = static_cast<uint16_t>(0);
        half(call, r[3].uw[0] + 0xc8) = static_cast<uint16_t>(0);
        byte(call, r[3].uw[0] + 0xca) = static_cast<uint8_t>(0);
        byte(call, r[3].uw[0] + 0xcb) = static_cast<uint8_t>(0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L14f5bc:
        r[3].ud[0] = sd(r[5].ud[0]) < 700 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14f59c))
                return;
            goto L14f59c;
        }
        word(call, r[4].uw[0] + 0x16a4) = 0;
        return;
    }
    DC_RESUMES(0x14f590, 0x14f59c);

    // int ClsMes::SetMesWinTbl(int, int, short, short): an entry of the window size table set.
    DC_ROUTINE(0x14f5e0, "SetMesWinTbl__6ClsMesFiiss", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sd(r[5].ud[0]) < -512 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < -256 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_FIELD(ClsMes, winTblCount, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x200);
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[2].ud[0] = byte(call, r[3].uw[0] + 0xc3);
                    r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                    byte(call, r[3].uw[0] + 0xc3) = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2] = {};
                goto L14f774;
            }
        }
        r[2].ud[0] = sd(r[5].ud[0]) < -1024 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[5].uw[0] + 0x400);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a8));
                    word(call, r[4].uw[0] + 0x16ac) = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = sx(0xfffffcff);
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 0xff;
                        word(call, r[4].uw[0] + 0x16ac) = r[2].uw[0];
                        goto L14f680;
                    }
                    r[2].ud[0] = sx(r[5].uw[0] + 0x401);
                    word(call, r[4].uw[0] + 0x16ac) = r[2].uw[0];
                }
            L14f680:
                r[2] = {};
                goto L14f774;
            }
        }
        r[2].ud[0] = sd(r[5].ud[0]) < -2560 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < -2304 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[5].uw[0] + 0xa00);
                word(call, r[4].uw[0] + 0x38) = r[2].uw[0];
                r[2] = {};
                goto L14f774;
            }
        }
        r[2].ud[0] = 1;
        if (r[6].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(r[5].uw[0] + 0x1000);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            half(call, r[2].uw[0] + 0xc4) = static_cast<uint16_t>(r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            half(call, r[2].uw[0] + 0xc6) = static_cast<uint16_t>(r[7].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            half(call, r[2].uw[0] + 0xc8) = static_cast<uint16_t>(r[8].uw[0]);
            r[3].ud[0] = byte(call, r[4].uw[0] + 0x16ac);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            byte(call, r[2].uw[0] + 0xca) = static_cast<uint8_t>(r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, r[4].uw[0] + 0x16a4) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            half(call, r[2].uw[0] + 0xc4) = static_cast<uint16_t>(r[5].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            half(call, r[2].uw[0] + 0xc6) = static_cast<uint16_t>(r[7].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            half(call, r[2].uw[0] + 0xc8) = static_cast<uint16_t>(r[8].uw[0]);
            r[3].ud[0] = byte(call, r[4].uw[0] + 0x16ac);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            byte(call, r[2].uw[0] + 0xca) = static_cast<uint8_t>(r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x16a4));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, r[4].uw[0] + 0x16a4) = r[2].uw[0];
        }
        r[2].ud[0] = 1;
    L14f774:
        return;
    }

    // int ClsMes::MakeMesWinTbl(int): the window size table made from a message.
    DC_ROUTINE(0x14f8d0, "MakeMesWinTbl__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14f908: goto L14f908;
        case 0x14f92c: goto L14f92c;
        case 0x14f9b8: goto L14f9b8;
        case 0x14f9e0: goto L14f9e0;
        case 0x14f934: goto L14f934;
        case 0x14fa18: goto L14fa18;
        case 0x14fa44: goto L14fa44;
        case 0x14fac0: goto L14fac0;
        case 0x14fad0: goto L14fad0;
        case 0x14fb28: goto L14fb28;
        case 0x14fbb0: goto L14fbb0;
        case 0x14fbe0: goto L14fbe0;
        case 0x14fbc8: goto L14fbc8;
        case 0x14fc3c: goto L14fc3c;
        case 0x14fc78: goto L14fc78;
        case 0x14fc98: goto L14fc98;
        case 0x14fcbc: goto L14fcbc;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, textBuf, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x14f4b0, 0x14f908)) // ClsMes::GetTextLineDataTop
                return;
        L14f908:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L14fcdc;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x14f590, 0x14f92c)) // ClsMes::InitMesWinTbl
                return;
        L14f92c:
            word(call, call.sp() + 0x48) = 0;
            word(call, call.sp() + 0x4c) = 0;
        L14f934:
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
            r[16].ud[0] = sx(r[16].uw[0] + 0x2);
            r[2].ud[0] = sx(0xffffff03);
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(r[17].uw[0] + 0x100);
                r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L14f964;
            }
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(ClsMes, extraW, call.ram, r[18].uw[0]) = r[2].uw[0];
            DC_FIELD(ClsMes, extraH, call.ram, r[18].uw[0]) = r[2].uw[0];
        L14f964:
            r[2].ud[0] = sx(0xffffff02);
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff03);
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffff00);
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffff01);
                        if (r[17].ud[0] != r[2].ud[0])
                        {
                            goto L14fa8c;
                        }
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
                        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
                        r[4] = r[18];
                        r[5] = r[17];
                        r[6] = {};
                        if (call.callGuest(8, 0x14f5e0, 0x14f9b8)) // ClsMes::SetMesWinTbl
                            return;
                    L14f9b8:
                        r[2].ud[0] = 1;
                        goto L14fcdc;
                    }
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
                    r[4] = r[18];
                    r[5] = r[17];
                    r[6] = {};
                    if (call.callGuest(8, 0x14f5e0, 0x14f9e0)) // ClsMes::SetMesWinTbl
                        return;
                L14f9e0:
                    word(call, call.sp() + 0x48) = 0;
                    r[3].ud[0] = sx(word(call, call.sp() + 0x4c));
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    word(call, call.sp() + 0x4c) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
                r[4] = r[18];
                r[5] = r[17];
                r[6] = {};
                if (call.callGuest(8, 0x14f5e0, 0x14fa18)) // ClsMes::SetMesWinTbl
                    return;
            L14fa18:
                word(call, call.sp() + 0x48) = 0;
                word(call, call.sp() + 0x4c) = 0;
                if (call.checkpoint(32, 0x14f934))
                    return;
                goto L14f934;
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
            r[4] = r[18];
            r[5] = r[17];
            r[6] = {};
            if (call.callGuest(8, 0x14f5e0, 0x14fa44)) // ClsMes::SetMesWinTbl
                return;
        L14fa44:
            r[2].ud[0] = sx(DC_FIELD(ClsMes, extraH, call.ram, r[18].uw[0]));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(DC_FIELD(ClsMes, extraW, call.ram, r[18].uw[0]));
                if (sd(r[2].ud[0]) < 0)
                    goto L14fa74;
            }
            r[3].ud[0] = sx(word(call, call.sp() + 0x48));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, extraW, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x48) = r[2].uw[0];
            if (call.checkpoint(32, 0x14f934))
                return;
            goto L14f934;
        L14fa74:
            r[3].ud[0] = sx(word(call, call.sp() + 0x48));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x48) = r[2].uw[0];
            if (call.checkpoint(32, 0x14f934))
                return;
            goto L14f934;
        L14fa8c:
            r[2].ud[0] = sd(r[17].ud[0]) < -768 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -610 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
                    r[4] = r[18];
                    r[5] = r[17];
                    r[6] = {};
                    if (call.callGuest(8, 0x14f5e0, 0x14fac0)) // ClsMes::SetMesWinTbl
                        return;
                L14fac0:
                    r[4] = r[18];
                    r[5] = r[17];
                    if (call.callGuest(8, 0x14cb30, 0x14fad0)) // ClsMes::GetGaijiW
                        return;
                L14fad0:
                    r[3].ud[0] = r[2].ud[0] << 48;
                    r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
                    r[2].ud[0] = sx(word(call, call.sp() + 0x48));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, call.sp() + 0x48) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < -2304 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -2048 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[17].uw[0] + 0x900);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    DC_FIELD(ClsMes, extraH, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, extraH, call.ram, r[18].uw[0]));
                    r[6].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[18].uw[0]));
                    r[7].ud[0] = sx(r[16].uw[0] - 0x2);
                    if (call.callGuest(8, 0x14f780, 0x14fb28)) // ClsMes::CalcSpaceW
                        return;
                L14fb28:
                    DC_FIELD(ClsMes, extraW, call.ram, r[18].uw[0]) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < -2048 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -1792 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[17].uw[0] + 0x800);
                    DC_FIELD(ClsMes, extraW, call.ram, r[18].uw[0]) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < -1792 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -1536 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[17].uw[0] + 0x700);
                    r[2].ud[0] = sx(word(call, call.sp() + 0x48));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, call.sp() + 0x48) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < -1286 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -1280 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[17].uw[0] + 0x506);
                    if (call.callGuest(8, 0x14e580, 0x14fbb0)) // SetAndGetNameRegistTbl
                        return;
                L14fbb0:
                    r[17] = r[2];
                    if (r[17].ud[0] == 0)
                    {
                        if (call.checkpoint(32, 0x14f934))
                            return;
                        goto L14f934;
                    }
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                    goto L14fbfc;
                L14fbc8:
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
                    r[4] = r[18];
                    r[6] = {};
                    if (call.callGuest(8, 0x14f5e0, 0x14fbe0)) // ClsMes::SetMesWinTbl
                        return;
                L14fbe0:
                    r[3].ud[0] = sx(word(call, call.sp() + 0x48));
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    word(call, call.sp() + 0x48) = r[2].uw[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x2);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                L14fbfc:
                    r[2].ud[0] = sx(0xffffff00);
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x14f934))
                            return;
                        goto L14f934;
                    }
                    r[2].ud[0] = sx(0xffffff01);
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x14fbc8))
                            return;
                        goto L14fbc8;
                    }
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
            }
            r[2].ud[0] = sx(0xfffffbff);
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x48);
                r[6].ud[0] = sx(call.sp() + 0x4c);
                if (call.callGuest(8, 0x14e700, 0x14fc3c)) // ClsMes::MakeMesWinTbl_value
                    return;
            L14fc3c:
                if (call.checkpoint(32, 0x14f934))
                    return;
                goto L14f934;
            }
            r[2].ud[0] = sd(r[17].ud[0]) < -1037 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -1029 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(0xfffffbfa);
                    r[5].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                    r[4] = r[18];
                    r[6].ud[0] = sx(call.sp() + 0x48);
                    r[7].ud[0] = sx(call.sp() + 0x4c);
                    if (call.callGuest(8, 0x14e930, 0x14fc78)) // ClsMes::MakeMesWinTbl_value
                        return;
                L14fc78:
                    if (call.checkpoint(32, 0x14f934))
                        return;
                    goto L14f934;
                }
            }
            r[4] = r[18];
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x48);
            r[7].ud[0] = sx(call.sp() + 0x4c);
            if (call.callGuest(8, 0x14eb70, 0x14fc98)) // ClsMes::MakeMesWinTbl_system
                return;
        L14fc98:
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14f934))
                    return;
                goto L14f934;
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x48)));
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4c)));
            r[4] = r[18];
            r[5] = r[17];
            r[6] = {};
            if (call.callGuest(8, 0x14f5e0, 0x14fcbc)) // ClsMes::SetMesWinTbl
                return;
        L14fcbc:
            if (r[2].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x14f934))
                    return;
                goto L14f934;
            }
            r[3].ud[0] = sx(word(call, call.sp() + 0x48));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x48) = r[2].uw[0];
            if (call.checkpoint(32, 0x14f934))
                return;
            goto L14f934;
        }
    L14fcdc:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x14f8d0, 0x14f908, 0x14f92c, 0x14f9b8, 0x14f9e0, 0x14f934, 0x14fa18, 0x14fa44, 0x14fac0, 0x14fad0,
               0x14fb28, 0x14fbb0, 0x14fbe0, 0x14fbc8, 0x14fc3c, 0x14fc78, 0x14fc98, 0x14fcbc);

    // int ClsMes::MakeMesWinTbl_system(int, int *, int *): the same, for a system text.
    DC_ROUTINE(0x14eb70, "MakeMesWinTbl_system__6ClsMesFiPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14edac: goto L14edac;
        case 0x14edf0: goto L14edf0;
        case 0x14edc4: goto L14edc4;
        case 0x14ee20: goto L14ee20;
        case 0x14ee08: goto L14ee08;
        case 0x14eeb0: goto L14eeb0;
        case 0x14ef14: goto L14ef14;
        case 0x14ef64: goto L14ef64;
        case 0x14ef74: goto L14ef74;
        case 0x14efac: goto L14efac;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[6];
        r[18] = r[7];
        r[2].ud[0] = sd(r[5].ud[0]) < -1280 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L14ed7c;
        r[1].ud[0] = sd(r[5].ud[0]) < -1024 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L14ed7c;
        r[5].ud[0] = sx(r[5].uw[0] + 0x500);
        r[2].ud[0] = 0xff;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0xfa;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf9;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf8;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf7;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf6;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf5;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf4;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xf3;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L14efc4;
            }
            r[2].ud[0] = 0xfe;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar0, call.ram, r[20].uw[0]));
            }
            else
            {
                r[2].ud[0] = 0xfd;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar1, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xfc;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar2, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xfb;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar3, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xf2;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar4, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xf1;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar5, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xf0;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar6, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xef;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar7, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xee;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar8, call.ram, r[20].uw[0]));
                    goto L14ed88;
                }
                r[2].ud[0] = 0xed;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar9, call.ram, r[20].uw[0]));
                    goto L14ed88;
                L14ed7c:
                    r[2] = {};
                    goto L14efc4;
                }
            }
        L14ed88:
            r[2].ud[0] = sx(DC_FIELD(ClsMes, systemText, call.ram, r[20].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L14efc4;
            }
            r[4] = r[20];
            if (call.callGuest(8, 0x14f520, 0x14edac)) // ClsMes::GetTextLineDataTop_system
                return;
        L14edac:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L14efc4;
            }
        L14edc4:
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
            r[16].ud[0] = sx(r[16].uw[0] + 0x2);
            r[2].ud[0] = sd(r[17].ud[0]) < -1286 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -1280 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[17].uw[0] + 0x506);
                    if (call.callGuest(8, 0x14e580, 0x14edf0)) // SetAndGetNameRegistTbl
                        return;
                L14edf0:
                    r[17] = r[2];
                    if (r[17].ud[0] == 0)
                    {
                        if (call.checkpoint(32, 0x14edc4))
                            return;
                        goto L14edc4;
                    }
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                    goto L14ee3c;
                L14ee08:
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                    r[4] = r[20];
                    r[6] = {};
                    if (call.callGuest(8, 0x14f5e0, 0x14ee20)) // ClsMes::SetMesWinTbl
                        return;
                L14ee20:
                    r[3].ud[0] = sx(word(call, r[19].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    word(call, r[19].uw[0]) = r[2].uw[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x2);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                L14ee3c:
                    r[2].ud[0] = sx(0xffffff00);
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x14edc4))
                            return;
                        goto L14edc4;
                    }
                    r[2].ud[0] = sx(0xffffff01);
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x14ee08))
                            return;
                        goto L14ee08;
                    }
                    if (call.checkpoint(32, 0x14edc4))
                        return;
                    goto L14edc4;
                }
            }
            r[2].ud[0] = sx(0xffffff00);
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff02);
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffff01);
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        goto L14ef30;
                    }
                    r[2].ud[0] = 1;
                    goto L14efc4;
                }
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                r[4] = r[20];
                r[5] = r[17];
                r[6] = {};
                if (call.callGuest(8, 0x14f5e0, 0x14eeb0)) // ClsMes::SetMesWinTbl
                    return;
            L14eeb0:
                r[2].ud[0] = sx(DC_FIELD(ClsMes, extraH, call.ram, r[20].uw[0]));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, extraW, call.ram, r[20].uw[0]));
                    if (sd(r[2].ud[0]) < 0)
                        goto L14eee0;
                }
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, extraW, call.ram, r[20].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                word(call, r[19].uw[0]) = r[2].uw[0];
                if (call.checkpoint(32, 0x14edc4))
                    return;
                goto L14edc4;
            L14eee0:
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                word(call, r[19].uw[0]) = r[2].uw[0];
                if (call.checkpoint(32, 0x14edc4))
                    return;
                goto L14edc4;
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
            r[4] = r[20];
            r[5] = r[17];
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x14f5e0, 0x14ef14)) // ClsMes::SetMesWinTbl
                return;
        L14ef14:
            word(call, r[19].uw[0]) = 0;
            r[3].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[20].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, r[18].uw[0]) = r[2].uw[0];
            if (call.checkpoint(32, 0x14edc4))
                return;
            goto L14edc4;
        L14ef30:
            r[2].ud[0] = sd(r[17].ud[0]) < -768 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < -610 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                    r[4] = r[20];
                    r[5] = r[17];
                    r[6] = {};
                    if (call.callGuest(8, 0x14f5e0, 0x14ef64)) // ClsMes::SetMesWinTbl
                        return;
                L14ef64:
                    r[4] = r[20];
                    r[5] = r[17];
                    if (call.callGuest(8, 0x14cb30, 0x14ef74)) // ClsMes::GetGaijiW
                        return;
                L14ef74:
                    r[3].ud[0] = r[2].ud[0] << 48;
                    r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
                    r[2].ud[0] = sx(word(call, r[19].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, r[19].uw[0]) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14edc4))
                        return;
                    goto L14edc4;
                }
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
            r[4] = r[20];
            r[5] = r[17];
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x14f5e0, 0x14efac)) // ClsMes::SetMesWinTbl
                return;
        L14efac:
            r[3].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, r[19].uw[0]) = r[2].uw[0];
            if (call.checkpoint(32, 0x14edc4))
                return;
            goto L14edc4;
        }
    L14efc4:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x14eb70, 0x14edac, 0x14edf0, 0x14edc4, 0x14ee20, 0x14ee08, 0x14eeb0, 0x14ef14, 0x14ef64, 0x14ef74,
               0x14efac);

    // int ClsMes::MakeMesWinTbl_value(int, int *, int *): the same, for a value.
    DC_ROUTINE(0x14e930, "MakeMesWinTbl_value__6ClsMesFiPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14e9ac: goto L14e9ac;
        case 0x14e9d4: goto L14e9d4;
        case 0x14e9e0: goto L14e9e0;
        case 0x14eaec: goto L14eaec;
        case 0x14eb28: goto L14eb28;
        case 0x14e9f0: goto L14e9f0;
        default: break;
        }
        call.open(0xe0, saves);
        r[20] = r[4];
        r[19] = r[6];
        r[18] = r[7];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, numberZero, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x1708));
            if (r[3].ud[0] == 0)
                goto L14eb48;
        }
        r[2].ud[0] = sx(DC_FIELD(ClsMes, numberSigned, call.ram, r[20].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x1708));
            if (sd(r[6].ud[0]) > 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299a68;
                if (call.callGuest(8, 0x105058, 0x14e9ac)) // sprintf
                    return;
            L14e9ac:
                goto L14e9d4;
            }
        }
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299a70;
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x1708));
        if (call.callGuest(8, 0x105058, 0x14e9d4)) // sprintf
            return;
    L14e9d4:
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x105680, 0x14e9e0)) // strlen
            return;
    L14e9e0:
        r[16] = r[2];
        r[17] = {};
        goto L14eb3c;
    L14e9f0:
        r[5].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[17].uw[0] + call.sp());
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x60)));
        r[3].ud[0] = 0x2b;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd5c);
        }
        r[3].ud[0] = 0x2d;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd5d);
        }
        r[3].ud[0] = 0x31;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd70);
        }
        r[3].ud[0] = 0x32;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd71);
        }
        r[3].ud[0] = 0x33;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd72);
        }
        r[3].ud[0] = 0x34;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd73);
        }
        r[3].ud[0] = 0x35;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd74);
        }
        r[3].ud[0] = 0x36;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd75);
        }
        r[3].ud[0] = 0x37;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd76);
        }
        r[3].ud[0] = 0x38;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd77);
        }
        r[3].ud[0] = 0x39;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd78);
        }
        r[3].ud[0] = 0x30;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd6f);
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, numberNarrow, call.ram, r[20].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                r[4] = r[20];
                r[6] = {};
                if (call.callGuest(8, 0x14f5e0, 0x14eaec)) // ClsMes::SetMesWinTbl
                    return;
            L14eaec:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
                r[3].ud[0] = sx(r[4].uw[0] << 1);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[19].uw[0]) = r[3].uw[0];
                goto L14eb38;
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
            r[4] = r[20];
            r[6] = {};
            if (call.callGuest(8, 0x14f5e0, 0x14eb28)) // ClsMes::SetMesWinTbl
                return;
        L14eb28:
            r[4].ud[0] = sx(word(call, r[19].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            word(call, r[19].uw[0]) = r[3].uw[0];
        }
    L14eb38:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L14eb3c:
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14e9f0))
                return;
            goto L14e9f0;
        }
    L14eb48:
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x14e930, 0x14e9ac, 0x14e9d4, 0x14e9e0, 0x14eaec, 0x14eb28, 0x14e9f0);

    // int ClsMes::MakeMesWinTbl_value(int *, int *): the same, for the current value.
    DC_ROUTINE(0x14e700, "MakeMesWinTbl_value__6ClsMesFPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14e76c: goto L14e76c;
        case 0x14e78c: goto L14e78c;
        case 0x14e798: goto L14e798;
        case 0x14e8a4: goto L14e8a4;
        case 0x14e8e0: goto L14e8e0;
        case 0x14e7a8: goto L14e7a8;
        default: break;
        }
        call.open(0xe0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, numberZero, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, number, call.ram, r[20].uw[0]));
            if (r[3].ud[0] == 0)
                goto L14e900;
        }
        r[2].ud[0] = sx(DC_FIELD(ClsMes, numberSigned, call.ram, r[20].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = sx(DC_FIELD(ClsMes, number, call.ram, r[20].uw[0]));
            if (sd(r[6].ud[0]) > 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299a68;
                if (call.callGuest(8, 0x105058, 0x14e76c)) // sprintf
                    return;
            L14e76c:
                goto L14e78c;
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299a70;
        r[6].ud[0] = sx(DC_FIELD(ClsMes, number, call.ram, r[20].uw[0]));
        if (call.callGuest(8, 0x105058, 0x14e78c)) // sprintf
            return;
    L14e78c:
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x105680, 0x14e798)) // strlen
            return;
    L14e798:
        r[16] = r[2];
        r[17] = {};
        goto L14e8f4;
    L14e7a8:
        r[5].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[17].uw[0] + call.sp());
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x60)));
        r[3].ud[0] = 0x2b;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd5c);
        }
        r[3].ud[0] = 0x2d;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd5d);
        }
        r[3].ud[0] = 0x31;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd70);
        }
        r[3].ud[0] = 0x32;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd71);
        }
        r[3].ud[0] = 0x33;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd72);
        }
        r[3].ud[0] = 0x34;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd73);
        }
        r[3].ud[0] = 0x35;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd74);
        }
        r[3].ud[0] = 0x36;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd75);
        }
        r[3].ud[0] = 0x37;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd76);
        }
        r[3].ud[0] = 0x38;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd77);
        }
        r[3].ud[0] = 0x39;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd78);
        }
        r[3].ud[0] = 0x30;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(0xfffffd6f);
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, numberNarrow, call.ram, r[20].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                r[4] = r[20];
                r[6] = {};
                if (call.callGuest(8, 0x14f5e0, 0x14e8a4)) // ClsMes::SetMesWinTbl
                    return;
            L14e8a4:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
                r[3].ud[0] = sx(r[4].uw[0] << 1);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[19].uw[0]) = r[3].uw[0];
                goto L14e8f0;
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
            r[4] = r[20];
            r[6] = {};
            if (call.callGuest(8, 0x14f5e0, 0x14e8e0)) // ClsMes::SetMesWinTbl
                return;
        L14e8e0:
            r[4].ud[0] = sx(word(call, r[19].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[20].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            word(call, r[19].uw[0]) = r[3].uw[0];
        }
    L14e8f0:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L14e8f4:
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14e7a8))
                return;
            goto L14e7a8;
        }
    L14e900:
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x14e700, 0x14e76c, 0x14e78c, 0x14e798, 0x14e8a4, 0x14e8e0, 0x14e7a8);

    // int ClsMes::NeedMesWinWH(int, int *): the width and height a message's window needs.
    DC_ROUTINE(0x14fd60, "NeedMesWinWH__6ClsMesFiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14fda8: goto L14fda8;
        case 0x14fde4: goto L14fde4;
        case 0x14ffbc: goto L14ffbc;
        case 0x1500ac: goto L1500ac;
        case 0x1500cc: goto L1500cc;
        case 0x1500e4: goto L1500e4;
        case 0x150110: goto L150110;
        case 0x150124: goto L150124;
        case 0x150144: goto L150144;
        case 0x1501c8: goto L1501c8;
        case 0x1501f8: goto L1501f8;
        case 0x150210: goto L150210;
        case 0x15023c: goto L15023c;
        case 0x150250: goto L150250;
        case 0x150270: goto L150270;
        case 0x1502a4: goto L1502a4;
        case 0x1502c4: goto L1502c4;
        case 0x1502f4: goto L1502f4;
        case 0x150314: goto L150314;
        case 0x150360: goto L150360;
        case 0x1503cc: goto L1503cc;
        default: break;
        }
        call.open(0x1b0, saves);
        r[22] = r[4];
        r[21] = r[6];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, textBuf, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, 0x14f4b0, 0x14fda8)) // ClsMes::GetTextLineDataTop
                return;
        L14fda8:
            r[16] = r[2];
            if (r[16].ud[0] != 0)
            {
                r[30].ud[0] = sx(r[21].uw[0] + 0x4);
                r[17].ud[0] = sx(r[21].uw[0] + 0x8);
                r[23].ud[0] = sx(r[21].uw[0] + 0xc);
                word(call, r[21].uw[0]) = 0;
                word(call, r[21].uw[0] + 0x4) = 0;
                word(call, r[21].uw[0] + 0x8) = 0;
                word(call, r[21].uw[0] + 0xc) = 0;
                word(call, call.sp() + 0x1a8) = 0;
                r[18] = {};
                word(call, call.sp() + 0x1ac) = 0;
                r[19] = {};
                r[20] = {};
            L14fde4:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                r[16].ud[0] = sx(r[16].uw[0] + 0x2);
                r[3].ud[0] = sx(0xffffff03);
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[5].uw[0] + 0x100);
                    r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L14fe18;
                }
                r[3].ud[0] = sx(0xffffffff);
                DC_FIELD(ClsMes, extraW, call.ram, r[22].uw[0]) = r[3].uw[0];
                DC_FIELD(ClsMes, extraH, call.ram, r[22].uw[0]) = r[3].uw[0];
            L14fe18:
                r[3].ud[0] = sx(0xffffff03);
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = sx(0xffffff00);
                    if (r[5].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = sx(0xffffff02);
                        if (r[5].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = sx(0xffffff01);
                            if (r[5].ud[0] != r[3].ud[0])
                            {
                                goto L14ff38;
                            }
                            goto L1503d4;
                        }
                        r[3].ud[0] = sx(word(call, call.sp() + 0x1a8));
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        word(call, call.sp() + 0x1a8) = r[3].uw[0];
                        r[3].ud[0] = sx(word(call, r[21].uw[0]));
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1a8));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            word(call, r[21].uw[0]) = r[4].uw[0];
                        }
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, extraH, call.ram, r[22].uw[0]));
                        if (sd(r[3].ud[0]) < 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, extraW, call.ram, r[22].uw[0]));
                            if (sd(r[3].ud[0]) < 0)
                                goto L14feac;
                        }
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, extraW, call.ram, r[22].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        word(call, call.sp() + 0x1ac) = r[3].uw[0];
                        goto L14febc;
                    L14feac:
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        word(call, call.sp() + 0x1ac) = r[3].uw[0];
                    L14febc:
                        r[3].ud[0] = sx(word(call, r[17].uw[0]));
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x14fde4))
                                return;
                            goto L14fde4;
                        }
                        word(call, r[17].uw[0]) = r[4].uw[0];
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                    word(call, call.sp() + 0x1a8) = 0;
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    r[3].ud[0] = sx(word(call, r[30].uw[0]));
                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        word(call, r[30].uw[0]) = r[18].uw[0];
                    }
                    word(call, call.sp() + 0x1ac) = 0;
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[22].uw[0]));
                    r[19].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[23].uw[0]));
                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                    word(call, r[23].uw[0]) = r[19].uw[0];
                    if (call.checkpoint(32, 0x14fde4))
                        return;
                    goto L14fde4;
                }
                word(call, call.sp() + 0x1a8) = 0;
                r[18] = {};
                word(call, call.sp() + 0x1ac) = 0;
                r[19] = {};
                if (call.checkpoint(32, 0x14fde4))
                    return;
                goto L14fde4;
            L14ff38:
                r[3].ud[0] = sd(r[5].ud[0]) < -512 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -256 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[3].ud[0] = sd(r[5].ud[0]) < -1024 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[3].ud[0] = sd(r[5].ud[0]) < -2560 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -2304 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[3].ud[0] = sd(r[5].ud[0]) < -2304 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -2048 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[5].uw[0] + 0x900);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        DC_FIELD(ClsMes, extraH, call.ram, r[22].uw[0]) = r[2].uw[0];
                        r[4] = r[22];
                        r[5].ud[0] = sx(DC_FIELD(ClsMes, extraH, call.ram, r[22].uw[0]));
                        r[6].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                        r[7].ud[0] = sx(r[16].uw[0] - 0x2);
                        if (call.callGuest(8, 0x14f780, 0x14ffbc)) // ClsMes::CalcSpaceW
                            return;
                    L14ffbc:
                        DC_FIELD(ClsMes, extraW, call.ram, r[22].uw[0]) = r[2].uw[0];
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[3].ud[0] = sd(r[5].ud[0]) < -2048 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -1792 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[5].uw[0] + 0x800);
                        DC_FIELD(ClsMes, extraW, call.ram, r[22].uw[0]) = r[3].uw[0];
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[3].ud[0] = sd(r[5].ud[0]) < -1792 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -1536 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, call.sp() + 0x1a8));
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        word(call, call.sp() + 0x1a8) = r[3].uw[0];
                        r[3].ud[0] = sx(word(call, r[21].uw[0]));
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1a8));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            word(call, r[21].uw[0]) = r[4].uw[0];
                        }
                        r[4].ud[0] = sx(r[5].uw[0] + 0x700);
                        r[3].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        word(call, call.sp() + 0x1ac) = r[3].uw[0];
                        r[3].ud[0] = sx(word(call, r[17].uw[0]));
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x14fde4))
                                return;
                            goto L14fde4;
                        }
                        word(call, r[17].uw[0]) = r[4].uw[0];
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[3].ud[0] = sx(0xfffffbff);
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, numberZero, call.ram, r[22].uw[0]));
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, number, call.ram, r[22].uw[0]));
                        if (r[3].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x14fde4))
                                return;
                            goto L14fde4;
                        }
                    }
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, numberSigned, call.ram, r[22].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[6].ud[0] = sx(DC_FIELD(ClsMes, number, call.ram, r[22].uw[0]));
                        if (sd(r[6].ud[0]) > 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0xa0);
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x299a68;
                            if (call.callGuest(8, 0x105058, 0x1500ac)) // sprintf
                                return;
                        L1500ac:
                            goto L1500cc;
                        }
                    }
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x299a70;
                    r[6].ud[0] = sx(DC_FIELD(ClsMes, number, call.ram, r[22].uw[0]));
                    if (call.callGuest(8, 0x105058, 0x1500cc)) // sprintf
                        return;
                L1500cc:
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, numberNarrow, call.ram, r[22].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x105680, 0x1500e4)) // strlen
                            return;
                    L1500e4:
                        r[9].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[8].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x1a8);
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x1ac);
                        r[7] = r[17];
                        if (call.callGuest(8, 0x14fd00, 0x150110)) // NeedMesWinWH_sub
                            return;
                    L150110:
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x105680, 0x150124)) // strlen
                        return;
                L150124:
                    r[9].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[4].ud[0] = sx(call.sp() + 0x1a8);
                    r[5] = r[21];
                    r[6].ud[0] = sx(call.sp() + 0x1ac);
                    r[7] = r[17];
                    r[8].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                    if (call.callGuest(8, 0x14fd00, 0x150144)) // NeedMesWinWH_sub
                        return;
                L150144:
                    if (call.checkpoint(32, 0x14fde4))
                        return;
                    goto L14fde4;
                }
                r[3].ud[0] = sd(r[5].ud[0]) < -1037 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -1029 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, numberZero, call.ram, r[22].uw[0]));
                        if (r[3].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(0xfffffbfa);
                            r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
                            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x1708));
                            if (r[3].ud[0] == 0)
                            {
                                if (call.checkpoint(32, 0x14fde4))
                                    return;
                                goto L14fde4;
                            }
                        }
                        r[2].ud[0] = sx(DC_FIELD(ClsMes, numberSigned, call.ram, r[22].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(0xfffffbfa);
                            r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x1708));
                            if (sd(r[6].ud[0]) > 0)
                            {
                                r[4].ud[0] = sx(call.sp() + 0x120);
                                r[2].ud[0] = 0x2a0000;
                                r[5].ud[0] = 0x299a68;
                                if (call.callGuest(8, 0x105058, 0x1501c8)) // sprintf
                                    return;
                            L1501c8:
                                goto L1501f8;
                            }
                        }
                        r[2].ud[0] = sx(0xfffffbfa);
                        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x120);
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = 0x299a70;
                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x1708));
                        if (call.callGuest(8, 0x105058, 0x1501f8)) // sprintf
                            return;
                    L1501f8:
                        r[2].ud[0] = sx(DC_FIELD(ClsMes, numberNarrow, call.ram, r[22].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0x120);
                            if (call.callGuest(8, 0x105680, 0x150210)) // strlen
                                return;
                        L150210:
                            r[9].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                            r[2].ud[0] = sx(r[3].uw[0] << 1);
                            r[8].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = sx(call.sp() + 0x1a8);
                            r[5] = r[21];
                            r[6].ud[0] = sx(call.sp() + 0x1ac);
                            r[7] = r[17];
                            if (call.callGuest(8, 0x14fd00, 0x15023c)) // NeedMesWinWH_sub
                                return;
                        L15023c:
                            if (call.checkpoint(32, 0x14fde4))
                                return;
                            goto L14fde4;
                        }
                        r[4].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x105680, 0x150250)) // strlen
                            return;
                    L150250:
                        r[9].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[4].ud[0] = sx(call.sp() + 0x1a8);
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x1ac);
                        r[7] = r[17];
                        r[8].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                        if (call.callGuest(8, 0x14fd00, 0x150270)) // NeedMesWinWH_sub
                            return;
                    L150270:
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[2].ud[0] = sx(r[5].uw[0] + 0x405);
                r[1].ud[0] = r[2].ud[0] < 0x4 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] + 0x411);
                    r[1].ud[0] = r[2].ud[0] < 0x4 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L1502cc;
                }
                r[4] = r[22];
                if (call.callGuest(8, 0x14eff0, 0x1502a4)) // ClsMes::GetMesLen_system
                    return;
            L1502a4:
                r[4].ud[0] = sx(call.sp() + 0x1a8);
                r[5] = r[21];
                r[6].ud[0] = sx(call.sp() + 0x1ac);
                r[7] = r[17];
                r[8].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                r[9] = r[2];
                if (call.callGuest(8, 0x14fd00, 0x1502c4)) // NeedMesWinWH_sub
                    return;
            L1502c4:
                if (call.checkpoint(32, 0x14fde4))
                    return;
                goto L14fde4;
            L1502cc:
                r[2].ud[0] = sd(r[5].ud[0]) < -1286 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -1280 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x506);
                        r[4] = r[22];
                        if (call.callGuest(8, 0x14cbd0, 0x1502f4)) // ClsMes::GetNameLen
                            return;
                    L1502f4:
                        r[4].ud[0] = sx(call.sp() + 0x1a8);
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x1ac);
                        r[7] = r[17];
                        r[8].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                        r[9] = r[2];
                        if (call.callGuest(8, 0x14fd00, 0x150314)) // NeedMesWinWH_sub
                            return;
                    L150314:
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[2].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < -611 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[5].uw[0] << 5);
                        r[2].ud[0] = 0x260000;
                        r[2].ud[0] = 0x2589ec;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(word(call, call.sp() + 0x1a8));
                        r[2].ud[0] = sx(word(call, r[2].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        word(call, call.sp() + 0x1a8) = r[2].uw[0];
                        r[4] = r[22];
                        if (call.callGuest(8, 0x14cb30, 0x150360)) // ClsMes::GetGaijiW
                            return;
                    L150360:
                        r[4].ud[0] = r[2].ud[0] << 48;
                        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
                        r[3].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        word(call, call.sp() + 0x1ac) = r[3].uw[0];
                        r[3].ud[0] = sx(word(call, r[21].uw[0]));
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1a8));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            word(call, r[21].uw[0]) = r[4].uw[0];
                        }
                        r[3].ud[0] = sx(word(call, r[17].uw[0]));
                        r[4].ud[0] = sx(word(call, call.sp() + 0x1ac));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x14fde4))
                                return;
                            goto L14fde4;
                        }
                        word(call, r[17].uw[0]) = r[4].uw[0];
                        if (call.checkpoint(32, 0x14fde4))
                            return;
                        goto L14fde4;
                    }
                }
                r[4].ud[0] = sx(call.sp() + 0x1a8);
                r[5] = r[21];
                r[6].ud[0] = sx(call.sp() + 0x1ac);
                r[7] = r[17];
                r[8].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[22].uw[0]));
                r[9].ud[0] = 1;
                if (call.callGuest(8, 0x14fd00, 0x1503cc)) // NeedMesWinWH_sub
                    return;
            L1503cc:
                if (call.checkpoint(32, 0x14fde4))
                    return;
                goto L14fde4;
            }
        }
    L1503d4:
        goto out;
    out:
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x14fd60, 0x14fda8, 0x14fde4, 0x14ffbc, 0x1500ac, 0x1500cc, 0x1500e4, 0x150110, 0x150124, 0x150144,
               0x1501c8, 0x1501f8, 0x150210, 0x15023c, 0x150250, 0x150270, 0x1502a4, 0x1502c4, 0x1502f4, 0x150314,
               0x150360, 0x1503cc);

    // int ClsMes::MakeMesWin(int): a message's window made (its size, its page).
    DC_ROUTINE(0x150550, "MakeMesWin__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x150590: goto L150590;
        case 0x1505b8: goto L1505b8;
        case 0x1505d8: goto L1505d8;
        case 0x150604: goto L150604;
        case 0x150628: goto L150628;
        case 0x150638: goto L150638;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == r[5].ud[0])
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, autoPage, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x3f800000;
                DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 1;
                DC_FIELD(ClsMes, fadeIn, call.ram, r[16].uw[0]) = r[2].uw[0];
                if (call.callGuest(8, 0x14e170, 0x150590)) // ClsMes::GoNextPage
                    return;
            }
        L150590:
            r[2] = {};
        }
        else
        {
            DC_FIELD(ClsMes, balloonShape, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, pageStart, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, pageLast, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = 0;
            if (call.callGuest(8, 0x150650, 0x1505b8)) // ClsMes::MakeMesTexture
                return;
        L1505b8:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[16].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x40800000;
                f[13] = r[2].uw[0];
                f[12] = 0;
                if (call.callGuest(8, 0x150410, 0x1505d8)) // MakeRandTbl
                    return;
            L1505d8:
            }
            else
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x40000000;
                    f[12] = r[2].uw[0];
                    r[2].ud[0] = 0x40c00000;
                    f[13] = r[2].uw[0];
                    if (call.callGuest(8, 0x150410, 0x150604)) // MakeRandTbl
                        return;
                L150604:
                    goto L150638;
                }
                r[2].ud[0] = 4;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    f[12] = gpWord(call, -0x7ea0);
                    f[13] = gpWord(call, -0x7e9c);
                    if (call.callGuest(8, 0x150410, 0x150628)) // MakeRandTbl
                        return;
                L150628:
                    f[12] = gpWord(call, -0x7e98);
                    f[13] = gpWord(call, -0x7e94);
                    if (call.callGuest(8, 0x1504b0, 0x150638)) // MakeRandTbl2
                        return;
                }
            }
        L150638:
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x150550, 0x150590, 0x1505b8, 0x1505d8, 0x150604, 0x150628, 0x150638);

    // int ClsMes::GoNextPage(): the next page of the message.
    DC_ROUTINE(0x14e170, "GoNextPage__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14e198: goto L14e198;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, pageEnd, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            DC_FIELD(ClsMes, pageEnd, call.ram, r[16].uw[0]) = 0;
            if (call.callGuest(8, 0x14e130, 0x14e198)) // ClsMes::MyTextureMake_InitAll
                return;
        L14e198:
            DC_FIELD(ClsMes, pageFrames, call.ram, r[16].uw[0]) = 0;
            r[3].ud[0] = sx(DC_FIELD(ClsMes, pageLast, call.ram, r[16].uw[0]));
            DC_FIELD(ClsMes, pageStart, call.ram, r[16].uw[0]) = r[3].uw[0];
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x14e170, 0x14e198);

    // int ClsMes::GetTextLineDataTop(int): where a message's text line starts.
    DC_ROUTINE(0x14f4b0, "GetTextLineDataTop__6ClsMesFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x14f4c8: goto L14f4c8;
        default: break;
        }
        r[2].ud[0] = sx(DC_FIELD(ClsMes, textBuf, call.ram, r[4].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[6].ud[0] = sx(r[2].uw[0] + 0x2);
        r[7] = {};
        goto L14f4fc;
    L14f4c8:
        r[2].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4)));
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[4].uw[0] << 1);
            r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        else
        {
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L14f4fc:
            r[2].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14f4c8))
                    return;
                goto L14f4c8;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x14f4b0, 0x14f4c8);

    // int ClsMes::GetTextLineDataTop_system(int): the same, in the system text.
    DC_ROUTINE(0x14f520, "GetTextLineDataTop_system__6ClsMesFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x14f538: goto L14f538;
        default: break;
        }
        r[2].ud[0] = sx(DC_FIELD(ClsMes, systemText, call.ram, r[4].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[6].ud[0] = sx(r[2].uw[0] + 0x2);
        r[7] = {};
        goto L14f56c;
    L14f538:
        r[2].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4)));
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[4].uw[0] << 1);
            r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        else
        {
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L14f56c:
            r[2].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14f538))
                    return;
                goto L14f538;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x14f520, 0x14f538);

    // int ClsMes::GetMesLen_system(int): a system text line's length.
    DC_ROUTINE(0x14eff0, "GetMesLen_system__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14f21c: goto L14f21c;
        case 0x14f274: goto L14f274;
        case 0x14f244: goto L14f244;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[2].ud[0] = sd(r[5].ud[0]) < -1280 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L14f1ec;
        r[1].ud[0] = sd(r[5].ud[0]) < -1024 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L14f1ec;
        r[5].ud[0] = sx(r[5].uw[0] + 0x500);
        r[2].ud[0] = 0xff;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = 0xfa;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf9;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf8;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf7;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf6;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf5;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf4;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xf3;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[2].ud[0] = 0xfe;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar0, call.ram, r[18].uw[0]));
            }
            else
            {
                r[2].ud[0] = 0xfd;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar1, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xfc;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar2, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xfb;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar3, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xf2;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar4, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xf1;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar5, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xf0;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar6, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xef;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar7, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xee;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar8, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                }
                r[2].ud[0] = 0xed;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = sx(DC_FIELD(ClsMes, textVar9, call.ram, r[18].uw[0]));
                    goto L14f1f8;
                L14f1ec:
                    r[2].ud[0] = sx(0xffffffff);
                    goto L14f300;
                }
            }
        L14f1f8:
            r[2].ud[0] = sx(DC_FIELD(ClsMes, systemText, call.ram, r[18].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x14f520, 0x14f21c)) // ClsMes::GetTextLineDataTop_system
                return;
        L14f21c:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f300;
            }
            r[3].ud[0] = sx(call.sp() + 0x48);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7930));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[17] = {};
        L14f244:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
            r[16].ud[0] = sx(r[16].uw[0] + 0x2);
            r[2].ud[0] = sd(r[3].ud[0]) < -1286 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < -1280 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[3].uw[0] + 0x506);
                    r[4] = r[18];
                    if (call.callGuest(8, 0x14cbd0, 0x14f274)) // ClsMes::GetNameLen
                        return;
                L14f274:
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + call.sp());
                    r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x48));
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    word(call, r[4].uw[0] + 0x48) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f244))
                        return;
                    goto L14f244;
                }
            }
            r[2].ud[0] = sx(0xffffff01);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff00);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L14f2e4;
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                if (call.checkpoint(32, 0x14f244))
                    return;
                goto L14f244;
            }
            r[3].ud[0] = sx(word(call, call.sp() + 0x48));
            r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = r[3];
                goto L14f2dc;
            }
        L14f2dc:
            goto L14f300;
        L14f2e4:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, r[3].uw[0] + 0x48) = r[2].uw[0];
            if (call.checkpoint(32, 0x14f244))
                return;
            goto L14f244;
        }
    L14f300:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x14eff0, 0x14f21c, 0x14f274, 0x14f244);

    // int ClsMes::GetMesWidth_system(int): a system text line's width.
    DC_ROUTINE(0x14f320, "GetMesWidth_system__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14f358: goto L14f358;
        case 0x14f3b0: goto L14f3b0;
        case 0x14f380: goto L14f380;
        case 0x14f444: goto L14f444;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, systemText, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (call.callGuest(8, 0x14f520, 0x14f358)) // ClsMes::GetTextLineDataTop_system
                return;
        L14f358:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14f488;
            }
            r[3].ud[0] = sx(call.sp() + 0x48);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7928));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[17] = {};
        L14f380:
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
            r[16].ud[0] = sx(r[16].uw[0] + 0x2);
            r[2].ud[0] = sd(r[5].ud[0]) < -1286 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < -1280 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x506);
                    r[4] = r[18];
                    if (call.callGuest(8, 0x14cc60, 0x14f3b0)) // ClsMes::GetNameWidth
                        return;
                L14f3b0:
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + call.sp());
                    r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x48));
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    word(call, r[4].uw[0] + 0x48) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f380))
                        return;
                    goto L14f380;
                }
            }
            r[2].ud[0] = sx(0xffffff01);
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff00);
                if (r[5].ud[0] != r[2].ud[0])
                {
                    goto L14f420;
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                if (call.checkpoint(32, 0x14f380))
                    return;
                goto L14f380;
            }
            r[3].ud[0] = sx(word(call, call.sp() + 0x48));
            r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = r[3];
                goto L14f418;
            }
        L14f418:
            goto L14f488;
        L14f420:
            r[2].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < -610 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[18];
                    if (call.callGuest(8, 0x14cb30, 0x14f444)) // ClsMes::GetGaijiW
                        return;
                L14f444:
                    r[4].ud[0] = r[2].ud[0] << 48;
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
                    r[2].ud[0] = sx(r[17].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    word(call, r[3].uw[0] + 0x48) = r[2].uw[0];
                    if (call.checkpoint(32, 0x14f380))
                        return;
                    goto L14f380;
                }
            }
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[2].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x48));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, r[4].uw[0] + 0x48) = r[2].uw[0];
            if (call.checkpoint(32, 0x14f380))
                return;
            goto L14f380;
        }
    L14f488:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x14f320, 0x14f358, 0x14f3b0, 0x14f380, 0x14f444);

    // int ClsMes::GetGaijiW(int): a special glyph's (gaiji's) width.
    DC_ROUTINE(0x14cb30, "GetGaijiW__6ClsMesFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < -611 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_FIELD(ClsMes, shiftPunct, call.ram, r[4].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(0xfffffd43);
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 5;
                        goto L14cbc8;
                    }
                    r[2].ud[0] = sx(0xfffffd46);
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 5;
                        goto L14cbc8;
                    }
                    r[2].ud[0] = sx(0xfffffd55);
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 5;
                        goto L14cbc8;
                    }
                }
                r[3].ud[0] = sx(r[5].uw[0] << 5);
                r[2].ud[0] = 0x260000;
                r[2].ud[0] = 0x2589ec;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x8)));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                goto L14cbc8;
            }
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x8)));
    L14cbc8:
        return;
    }

    // void ClsMes::MyTextureMake_InitAll(): the text textures' state cleared.
    DC_ROUTINE(0x14e130, "MyTextureMake_InitAll__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x14e154: goto L14e154;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(DC_FIELD(ClsMes, glyphBuf, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5] = {};
            r[6].ud[0] = 0x100;
            if (call.callGuest(8, 0x103568, 0x14e154)) // memset
                return;
        }
    L14e154:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x14e130, 0x14e154);

    // int ClsMes::MyTextureMake_sub(): a line of the text texture made.
    DC_ROUTINE(0x14e1c0, "MyTextureMake_sub__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14e288: goto L14e288;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16].ud[0] = sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[16].uw[0] + 0x1);
        DC_FIELD(ClsMes, entriesDone, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[5].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc4)));
        r[2].ud[0] = sd(r[3].ud[0]) < 4096 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L14e1f8;
    L14e1f8:
        r[2].ud[0] = sx(0xffffff02);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(0xffffff01);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff03);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffff00);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L14e2e4;
                    }
                    f[1] = DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]) = f[0];
                    r[2] = {};
                    goto L14e360;
                }
                r[2].ud[0] = 1;
                DC_FIELD(ClsMes, pageEnd, call.ram, r[17].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(DC_FIELD(ClsMes, autoPage, call.ram, r[17].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[17].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[17].uw[0]));
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = r[17];
                        if (call.callGuest(8, 0x14e170, 0x14e288)) // ClsMes::GoNextPage
                            return;
                    L14e288:
                        DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[17].uw[0]) = 0;
                    }
                }
                DC_FIELD(ClsMes, pageLast, call.ram, r[17].uw[0]) = r[16].uw[0];
                r[2].ud[0] = 1;
                goto L14e360;
            }
            f[1] = DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]);
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]) = f[0];
            r[2].ud[0] = 2;
        }
        else
        {
            f[1] = DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]);
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]) = f[0];
            r[2] = {};
            goto L14e360;
        L14e2e4:
            r[2].ud[0] = sd(r[3].ud[0]) < -1792 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < -1536 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L14e32c;
            }
            r[2].ud[0] = sd(r[3].ud[0]) < -2048 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < -1792 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L14e32c;
            }
            r[2].ud[0] = sd(r[3].ud[0]) < -2304 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < -2048 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                L14e32c:
                    f[1] = DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    DC_FIELD(ClsMes, shownChars, call.ram, r[17].uw[0]) = f[0];
                    r[2] = {};
                    goto L14e360;
                }
            }
            r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
            r[2].ud[0] = byte(call, r[2].uw[0] + 0xcb);
            DC_FIELD(ClsMes, waitFrames, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[2] = {};
        }
    L14e360:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x14e1c0, 0x14e288);

    // int ClsMes::MyTextureMake(): the text textures made.
    DC_ROUTINE(0x14e380, "MyTextureMake__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14e3c4: goto L14e3c4;
        case 0x14e480: goto L14e480;
        case 0x14e474: goto L14e474;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, pageEnd, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, autoPage, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[5].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[16].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[16].uw[0]));
                r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x14e170, 0x14e3c4)) // ClsMes::GoNextPage
                        return;
                L14e3c4:
                    DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[16].uw[0]) = 0;
                }
            }
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, waitFrames, call.ram, r[16].uw[0]));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                DC_FIELD(ClsMes, waitFrames, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
            else
            {
                f[1] = DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14e414;
                }
                f[0] = DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = f[0];
            }
        L14e414:
            f[1] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::eq(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L14e444;
            }
            r[4].ud[0] = sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(ClsMes, lineCount, call.ram, r[16].uw[0]));
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            L14e444:
                f[1] = DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, lineCount, call.ram, r[16].uw[0]));
                f[0] = r[3].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14e520;
                }
                DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = f[0];
                goto L14e520;
            L14e474:
                r[4] = r[16];
                if (call.callGuest(8, 0x14e1c0, 0x14e480)) // ClsMes::MyTextureMake_sub
                    return;
            L14e480:
                r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    f[1] = DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L14e4c0;
                    }
                    f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
                    DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = f[0];
                    f[0] = DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]);
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = f[0];
                L14e4c0:
                    goto L14e568;
                }
                r[5].ud[0] = sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]));
                r[4].ud[0] = sx(DC_FIELD(ClsMes, lineCount, call.ram, r[16].uw[0]));
                r[3].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
                    DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = f[0];
                    f[0] = DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]);
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = f[0];
                    goto L14e568;
                }
                f[1] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14e520;
                }
                r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                L14e520:
                    f[1] = DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                        {
                            if (call.checkpoint(32, 0x14e474))
                                return;
                            goto L14e474;
                        }
                    }
                    f[1] = DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]);
                    f[0] = DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]);
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[3].ud[0] = 0x3f800000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                        {
                            if (call.checkpoint(32, 0x14e474))
                                return;
                            goto L14e474;
                        }
                    }
                }
            }
        }
    L14e568:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x14e380, 0x14e3c4, 0x14e480, 0x14e474);

    // int ClsMes::MakeMesTexture(int): a message's texture made.
    DC_ROUTINE(0x150650, "MakeMesTexture__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x150698: goto L150698;
        case 0x1506ac: goto L1506ac;
        case 0x150740: goto L150740;
        case 0x150770: goto L150770;
        case 0x15079c: goto L15079c;
        case 0x1507c8: goto L1507c8;
        case 0x1507e4: goto L1507e4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]) = r[16].uw[0];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, balloon, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(ClsMes, fade, call.ram, r[17].uw[0]) = 0;
            r[2].ud[0] = 1;
            DC_FIELD(ClsMes, fadeIn, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        DC_FIELD(ClsMes, pageEnd, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(ClsMes, pageFrames, call.ram, r[17].uw[0]) = 0;
        r[4] = r[17];
        if (call.callGuest(8, 0x14e130, 0x150698)) // ClsMes::MyTextureMake_InitAll
            return;
    L150698:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x14fd60, 0x1506ac)) // ClsMes::NeedMesWinWH
            return;
    L1506ac:
        r[6].ud[0] = sx(call.sp() + 0x34);
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[6].uw[0]) = r[2].uw[0];
        r[7].ud[0] = sx(call.sp() + 0x3c);
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[7].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x30));
        DC_FIELD(ClsMes, cols, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        DC_FIELD(ClsMes, rows, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x38));
        DC_FIELD(ClsMes, textWidthPx, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[7].uw[0]));
        DC_FIELD(ClsMes, textHeightPx, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[17].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            DC_FIELD(ClsMes, frameWidth, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x40a00000;
            f[1] = r[2].uw[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x150740)) // fptosi
                return;
        L150740:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[17].uw[0]));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            DC_FIELD(ClsMes, frameWidth, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        f[0] = DC_FIELD(ClsMes, rows, call.ram, r[17].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x3fc00000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x150770)) // fptosi
            return;
    L150770:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[17].uw[0]));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        DC_FIELD(ClsMes, frameHeight, call.ram, r[17].uw[0]) = r[2].uw[0];
        f[0] = DC_FIELD(ClsMes, cellW, call.ram, r[17].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x15079c)) // fptosi
            return;
    L15079c:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        DC_FIELD(ClsMes, frameX, call.ram, r[17].uw[0]) = r[2].uw[0];
        f[0] = DC_FIELD(ClsMes, cellH, call.ram, r[17].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x3fc00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1507c8)) // fptosi
            return;
    L1507c8:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        DC_FIELD(ClsMes, frameY, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4] = r[17];
        r[5] = r[16];
        if (call.callGuest(8, 0x14f8d0, 0x1507e4)) // ClsMes::MakeMesWinTbl
            return;
    L1507e4:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, winTblCount, call.ram, r[17].uw[0]));
            DC_FIELD(ClsMes, lineCount, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x150650, 0x150698, 0x1506ac, 0x150740, 0x150770, 0x15079c, 0x1507c8, 0x1507e4);

    // int ClsMes::SetMesFukidashi(int): the speech balloon set.
    DC_ROUTINE(0x14dbb0, "SetMesFukidashi__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14dc64: goto L14dc64;
        case 0x14dcb8: goto L14dcb8;
        case 0x14dd08: goto L14dd08;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[6].ud[0] = 1;
        if (r[5].ud[0] != r[6].ud[0])
        {
            r[4].ud[0] = 2;
            if (r[5].ud[0] != r[4].ud[0])
            {
                r[3].ud[0] = 3;
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 4;
                    if (r[5].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 5;
                        if (r[5].ud[0] != r[3].ud[0])
                        {
                            goto L14dd44;
                        }
                        r[3].ud[0] = 0xd;
                        DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]) = r[3].uw[0];
                        r[3].ud[0] = 0x14;
                        DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]) = r[3].uw[0];
                        DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
                        DC_FIELD(ClsMes, fitToText, call.ram, r[16].uw[0]) = 0;
                        DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[6].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
                        DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
                        DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = r[6].uw[0];
                        DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[4].uw[0];
                        DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = r[6].uw[0];
                        goto L14dd74;
                    }
                    r[2].ud[0] = 0xd;
                    DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 0x14;
                    DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]) = r[2].uw[0];
                    DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
                    DC_FIELD(ClsMes, fitToText, call.ram, r[16].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffff80bf0000ull;
                    r[4].ud[0] = r[2].ud[0] | 0xbfbf;
                    if (call.callGuest(8, 0x14ca10, 0x14dc64)) // Color2Clut
                        return;
                L14dc64:
                    r[3].ud[0] = r[2].ud[0] & 0xff;
                    DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
                    DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
                    r[4].ud[0] = 1;
                    DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = r[4].uw[0];
                    r[3].ud[0] = 3;
                    DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[3].uw[0];
                    DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = r[4].uw[0];
                    goto L14dd74;
                }
                r[2].ud[0] = 0xb;
                DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 0x14;
                DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]) = r[2].uw[0];
                DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
                DC_FIELD(ClsMes, fitToText, call.ram, r[16].uw[0]) = r[6].uw[0];
                r[2].ud[0] = 0xffffffff80bf0000ull;
                r[4].ud[0] = r[2].ud[0] | 0xbfbf;
                if (call.callGuest(8, 0x14ca10, 0x14dcb8)) // Color2Clut
                    return;
            L14dcb8:
                r[3].ud[0] = r[2].ud[0] & 0xff;
                DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[3].uw[0];
                r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
                DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
                DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = 0;
                r[3].ud[0] = 2;
                DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[3].uw[0];
                DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = 0;
                goto L14dd74;
            }
            r[2].ud[0] = 0xb;
            DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 0x14;
            DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, fitToText, call.ram, r[16].uw[0]) = 0;
            r[2].ud[0] = 0xffffffff80bf0000ull;
            r[4].ud[0] = r[2].ud[0] | 0xbfbf;
            if (call.callGuest(8, 0x14ca10, 0x14dd08)) // Color2Clut
                return;
        L14dd08:
            r[3].ud[0] = r[2].ud[0] & 0xff;
            DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
            DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[4].ud[0] = 1;
            DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = r[4].uw[0];
            r[3].ud[0] = 4;
            DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = r[3].uw[0];
            DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = r[4].uw[0];
        }
        else
        {
            DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = 0;
            goto L14dd74;
        L14dd44:
            r[3].ud[0] = 0xb;
            DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0x14;
            DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]) = r[3].uw[0];
            DC_FIELD(ClsMes, balloon, call.ram, r[16].uw[0]) = r[6].uw[0];
            DC_FIELD(ClsMes, fitToText, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]) = r[6].uw[0];
            r[3].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]));
            DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = r[3].uw[0];
            DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = r[6].uw[0];
            DC_FIELD(ClsMes, frameStyle, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(ClsMes, word16D0, call.ram, r[16].uw[0]) = r[6].uw[0];
        }
    L14dd74:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x14dbb0, 0x14dc64, 0x14dcb8, 0x14dd08);

    // int ClsMes::Step(): the window's frame (its text shown on, its wait).
    DC_ROUTINE(0x14dd90, "Step__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14deb8: goto L14deb8;
        case 0x14dedc: goto L14dedc;
        case 0x14deec: goto L14deec;
        case 0x14def8: goto L14def8;
        case 0x14df3c: goto L14df3c;
        case 0x14df48: goto L14df48;
        case 0x14df58: goto L14df58;
        case 0x14df9c: goto L14df9c;
        case 0x14dfa8: goto L14dfa8;
        case 0x14dfb8: goto L14dfb8;
        case 0x14dffc: goto L14dffc;
        case 0x14e008: goto L14e008;
        case 0x14e014: goto L14e014;
        case 0x14e03c: goto L14e03c;
        case 0x14e054: goto L14e054;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, balloon, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 0x3f800000;
            DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, fadeIn, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                f[1] = DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]);
                r[3].ud[0] = 0x3f800000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14de00;
                }
                f[0] = DC_FIELD(ClsMes, fadeStep, call.ram, r[16].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = f[0];
            L14de00:
                f[1] = DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]);
                r[3].ud[0] = 0x3f800000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14de74;
                }
                DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
            else
            {
                f[1] = DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14de54;
                }
                f[0] = DC_FIELD(ClsMes, fadeStep, call.ram, r[16].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = f[0];
            L14de54:
                f[1] = DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14de74;
                }
                DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = 0;
            }
        L14de74:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                f[0] = DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]);
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, call.sp() + 0x48) = f[0];
                f[0] = DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]);
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, call.sp() + 0x4c) = f[0];
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailTargetX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[12] = bozo::ps2f::fromInt(f[0]);
                if (call.callGuest(8, 0x111240, 0x14deb8)) // fptodp
                    return;
            L14deb8:
                r[17] = r[2];
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailTargetY, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[12] = bozo::ps2f::fromInt(f[0]);
                if (call.callGuest(8, 0x111240, 0x14dedc)) // fptodp
                    return;
            L14dedc:
                r[4] = r[17];
                r[5] = r[2];
                if (call.callGuest(8, 0x11da18, 0x14deec)) // atan2
                    return;
            L14deec:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x14def8)) // dptofp
                    return;
            L14def8:
                f[20] = f[0];
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailHalfWidth, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, call.sp() + 0x50) = f[0];
                f[0] = DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]);
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, call.sp() + 0x54) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x48);
                r[5].ud[0] = sx(call.sp() + 0x50);
                f[12] = f[20];
                r[6].ud[0] = sx(call.sp() + 0x58);
                if (call.callGuest(8, 0x14c690, 0x14df3c)) // RollPos
                    return;
            L14df3c:
                f[12] = word(call, call.sp() + 0x58);
                if (call.callGuest(8, 0x1110b0, 0x14df48)) // fptosi
                    return;
            L14df48:
                DC_FIELD(ClsMes, tailCorner0X, call.ram, r[16].uw[0]) = r[2].uw[0];
                f[12] = word(call, call.sp() + 0x5c);
                if (call.callGuest(8, 0x1110b0, 0x14df58)) // fptosi
                    return;
            L14df58:
                DC_FIELD(ClsMes, tailCorner0Y, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailHalfWidth, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, call.sp() + 0x60) = f[0];
                f[0] = DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]);
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, call.sp() + 0x64) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x48);
                r[5].ud[0] = sx(call.sp() + 0x60);
                f[12] = f[20];
                r[6].ud[0] = sx(call.sp() + 0x68);
                if (call.callGuest(8, 0x14c690, 0x14df9c)) // RollPos
                    return;
            L14df9c:
                f[12] = word(call, call.sp() + 0x68);
                if (call.callGuest(8, 0x1110b0, 0x14dfa8)) // fptosi
                    return;
            L14dfa8:
                DC_FIELD(ClsMes, tailCorner1X, call.ram, r[16].uw[0]) = r[2].uw[0];
                f[12] = word(call, call.sp() + 0x6c);
                if (call.callGuest(8, 0x1110b0, 0x14dfb8)) // fptosi
                    return;
            L14dfb8:
                DC_FIELD(ClsMes, tailCorner1Y, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailTargetX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[20] = bozo::ps2f::fromInt(f[0]);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailTargetY, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[21] = bozo::ps2f::fromInt(f[0]);
                call.ctx->facc = bozo::fmul(call.ctx, f[20], f[20]);
                f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[21], f[21]);
                if (call.callGuest(8, 0x111240, 0x14dffc)) // fptodp
                    return;
            L14dffc:
                r[4] = r[2];
                if (call.callGuest(8, 0x11db30, 0x14e008)) // sqrt
                    return;
            L14e008:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x14e014)) // dptofp
                    return;
            L14e014:
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailLength, call.ram, r[16].uw[0]));
                f[1] = r[2].uw[0];
                f[2] = bozo::ps2f::fromInt(f[1]);
                f[1] = bozo::fmul(call.ctx, f[2], f[20]);
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[1] = bozo::fmul(call.ctx, f[2], f[21]);
                f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x14e03c)) // fptosi
                    return;
            L14e03c:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                DC_FIELD(ClsMes, tailTipX, call.ram, r[16].uw[0]) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x14e054)) // fptosi
                    return;
            L14e054:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]));
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                DC_FIELD(ClsMes, tailTipY, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x14dd90, 0x14deb8, 0x14dedc, 0x14deec, 0x14def8, 0x14df3c, 0x14df48, 0x14df58, 0x14df9c, 0x14dfa8,
               0x14dfb8, 0x14dffc, 0x14e008, 0x14e014, 0x14e03c, 0x14e054);

    // int ClsMes::DrawGaijiFont(CTexture *, int, const CRect<int> &, const CRect<int> &, int, int): a special glyph's
    // sprite.
    DC_ROUTINE(0x152ee0, "DrawGaijiFont__6ClsMesFP8CTextureiRC8CRect<i>RC8CRect<i>ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x152f7c: goto L152f7c;
        case 0x1531b8: goto L1531b8;
        case 0x1531e8: goto L1531e8;
        case 0x1531f8: goto L1531f8;
        case 0x153248: goto L153248;
        case 0x153218: goto L153218;
        case 0x153208: goto L153208;
        case 0x153228: goto L153228;
        case 0x153238: goto L153238;
        case 0x1532e0: goto L1532e0;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[22] = r[8];
        r[5].ud[0] = sx(r[6].uw[0] << 3);
        r[2].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[23].ud[0] = sx(r[2].uw[0] + 0xc4);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc4)));
        r[2].ud[0] = sd(r[3].ud[0]) < -768 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[3].ud[0]) < -735 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                }
                else
                {
                    r[3].ud[0] = 0x80;
                }
                r[11].ud[0] = r[3].ud[0] & 0xff;
                r[4].ud[0] = 0;
                r[5] = r[20];
                r[6] = r[22];
                r[8].ud[0] = 0x80;
                r[9] = r[8];
                r[10] = r[8];
                if (call.callGuest(8, 0x14c3c0, 0x152f7c)) // set2DSprite_Core
                    return;
            L152f7c:
                goto L1532e0;
            }
        }
        r[2].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0] + 0xca);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x253d90;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[6].ud[0] = 0xffffffff80bf0000ull;
        r[4].ud[0] = r[6].ud[0] | 0x3fbf;
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[4].ud[0] = 0xffffffff808f0000ull;
            r[4].ud[0] = r[4].ud[0] | 0x8f8f;
            if (r[2].ud[0] != r[4].ud[0])
            {
                r[4].ud[0] = 0xffffffff80660000ull;
                r[4].ud[0] = r[4].ud[0] | 0xcee7;
                if (r[2].ud[0] != r[4].ud[0])
                {
                    r[4].ud[0] = 0xffffffffff300000ull;
                    r[4].ud[0] = r[4].ud[0] | 0x4045;
                    if (r[2].ud[0] != r[4].ud[0])
                    {
                        r[5].ud[0] = 0xffffffff80400000ull;
                        r[4].ud[0] = r[5].ud[0] | 0xbd40;
                        if (r[2].ud[0] != r[4].ud[0])
                        {
                            r[4].ud[0] = 0xffffffff80bd0000ull;
                            r[4].ud[0] = r[4].ud[0] | 0xbd40;
                            if (r[2].ud[0] != r[4].ud[0])
                            {
                                r[4].ud[0] = r[5].ud[0] | 0xbdbd;
                                if (r[2].ud[0] != r[4].ud[0])
                                {
                                    r[4].ud[0] = 0xffffffff80300000ull;
                                    r[4].ud[0] = r[4].ud[0] | 0x4045;
                                    if (r[2].ud[0] != r[4].ud[0])
                                    {
                                        r[4].ud[0] = r[6].ud[0] | 0xbfbf;
                                        if (r[2].ud[0] != r[4].ud[0])
                                        {
                                            goto L153108;
                                        }
                                        r[16].ud[0] = 0 + 0x5f;
                                        r[17] = r[16];
                                        r[18] = r[16];
                                        r[4].ud[0] = 0 + 0x80;
                                        goto L153118;
                                    }
                                    r[16].ud[0] = 0 + 0x22;
                                    r[17].ud[0] = 0 + 0x20;
                                    r[18].ud[0] = 0 + 0x18;
                                    r[4].ud[0] = 0 + 0x80;
                                    goto L153118;
                                }
                                r[16].ud[0] = 0 + 0x5e;
                                r[17] = r[16];
                                r[18].ud[0] = 0 + 0x20;
                                r[4].ud[0] = 0 + 0x80;
                                goto L153118;
                            }
                            r[16].ud[0] = 0 + 0x20;
                            r[17].ud[0] = 0 + 0x5e;
                            r[18] = r[17];
                            r[4].ud[0] = 0 + 0x80;
                            goto L153118;
                        }
                        r[16].ud[0] = 0 + 0x20;
                        r[17].ud[0] = 0 + 0x5e;
                        r[18] = r[16];
                        r[4].ud[0] = 0 + 0x80;
                        goto L153118;
                    }
                    r[16].ud[0] = 0 + 0x22;
                    r[17].ud[0] = 0 + 0x20;
                    r[18].ud[0] = 0 + 0x18;
                    r[4].ud[0] = 0 + 0x80;
                    goto L153118;
                }
                r[16].ud[0] = 0 + 0x73;
                r[17].ud[0] = 0 + 0x67;
                r[18].ud[0] = 0 + 0x33;
                r[4].ud[0] = 0 + 0x80;
                goto L153118;
            }
            r[16].ud[0] = 0 + 0x47;
            r[17] = r[16];
            r[18] = r[16];
            r[4].ud[0] = 0 + 0x80;
        }
        else
        {
            r[16].ud[0] = 0 + 0x5f;
            r[17].ud[0] = 0 + 0x1f;
            r[18] = r[16];
            r[4].ud[0] = 0 + 0x80;
            goto L153118;
        L153108:
            r[16].ud[0] = 0 + 0x28;
            r[17] = r[16];
            r[18].ud[0] = 0 + 0x20;
            r[4].ud[0] = 0 + 0x80;
        }
    L153118:
        r[3].ud[0] = r[3].ud[0] & 0xff;
        r[2].ud[0] = 0xff;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (r[10].ud[0] != 0)
            {
                r[4].ud[0] = 0 + 0x80;
                r[18].ud[0] = 0 + 0x22;
                r[17] = r[18];
                r[16].ud[0] = 0 + 0x7f;
                goto L153158;
            }
            r[4].ud[0] = 0 + 0x80;
            r[18].ud[0] = 0 + 0x11;
            r[17] = r[18];
            r[16].ud[0] = 0 + 0x40;
        }
    L153158:
        r[2].ud[0] = 1;
        if (r[9].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[16].uw[0] << 1);
            r[16].ud[0] = r[2].ud[0] & 0xff;
            r[2].ud[0] = sx(r[17].uw[0] << 1);
            r[17].ud[0] = r[2].ud[0] & 0xff;
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[18].ud[0] = r[2].ud[0] & 0xff;
        }
        r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
        r[19].ud[0] = r[4].ud[0] & 0xff;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0) r[3].ud[0] = r[19].ud[0];
        goto L153194;
    L153194:
        r[11].ud[0] = r[3].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[20];
        r[6] = r[22];
        r[8] = r[16];
        r[9] = r[17];
        r[10] = r[18];
        if (call.callGuest(8, 0x14c3c0, 0x1531b8)) // set2DSprite_Core
            return;
    L1531b8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[23].uw[0])));
        r[5].ud[0] = sx(r[3].uw[0] + 0x284);
        r[1].ud[0] = r[5].ud[0] < 0x21 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299af0;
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
                case 0x1531e8: goto L1531e8;
                case 0x1531f8: goto L1531f8;
                case 0x153248: goto L153248;
                case 0x153218: goto L153218;
                case 0x153208: goto L153208;
                case 0x153228: goto L153228;
                case 0x153238: goto L153238;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1531e8:
            r[3].ud[0] = 0xe2;
            r[4].ud[0] = 0xb4;
            goto L153250;
        L1531f8:
            r[3].ud[0] = 0xaa;
            r[4].ud[0] = 0xc8;
            goto L153250;
        L153208:
            r[3].ud[0] = 0xf0;
            r[4].ud[0] = 0xb4;
            goto L153250;
        L153218:
            r[3].ud[0] = 0x80;
            r[4].ud[0] = 0xc8;
            goto L153250;
        L153228:
            r[3].ud[0] = 0x9c;
            r[4].ud[0] = 0xc8;
            goto L153250;
        L153238:
            r[3].ud[0] = 0x8e;
            r[4].ud[0] = 0xc8;
        }
        else
        {
        L153248:
            goto L1532e0;
        }
    L153250:
        r[5].ud[0] = sx(DC_FIELD(ClsMes, glyphWidthMode, call.ram, r[21].uw[0]));
        r[2].ud[0] = 1;
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(r[3].uw[0] + 0x80);
                goto L15328c;
            }
            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] + 0x80);
            }
        }
    L15328c:
        r[5].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0) r[5].ud[0] = r[19].ud[0];
        goto L1532a0;
    L1532a0:
        word(call, call.sp() + 0x90) = r[3].uw[0];
        word(call, call.sp() + 0x94) = r[4].uw[0];
        r[2].ud[0] = 0xe;
        word(call, call.sp() + 0x98) = r[2].uw[0];
        r[2].ud[0] = 0x14;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[11].ud[0] = r[5].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[20];
        r[6] = r[22];
        r[7].ud[0] = sx(call.sp() + 0x90);
        r[8] = r[16];
        r[9] = r[17];
        r[10] = r[18];
        if (call.callGuest(8, 0x14c3c0, 0x1532e0)) // set2DSprite_Core
            return;
    L1532e0:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x152ee0, 0x152f7c, 0x1531b8, 0x1531e8, 0x1531f8, 0x153248, 0x153218, 0x153208, 0x153228, 0x153238,
               0x1532e0);

    // int ClsMes::Myset2DSprite_Fuchi(sceVif1Packet *, CTexture *, ...): a sprite of the window's frame, into the
    // packet.
    DC_ROUTINE(0x150810, "Myset2DSprite_Fuchi__6ClsMesFP13sceVif1PacketP8CTextureiiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x150910: goto L150910;
        case 0x150990: goto L150990;
        case 0x150a58: goto L150a58;
        case 0x1509a4: goto L1509a4;
        case 0x150b00: goto L150b00;
        case 0x150b78: goto L150b78;
        default: break;
        }
        call.open(0x140, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        r[4].ud[0] = sx(DC_FIELD(ClsMes, frameStyle, call.ram, r[4].uw[0]));
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 3;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L150b78;
                    }
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
                    r[1].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[3].ud[0] = 0x40;
                    }
                    word(call, call.sp() + 0xb0) = r[23].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0x140));
                    word(call, call.sp() + 0xb4) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0x148));
                    word(call, call.sp() + 0xb8) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0x150));
                    word(call, call.sp() + 0xbc) = r[2].uw[0];
                    r[2].ud[0] = sx(r[19].uw[0] + 0x1);
                    word(call, call.sp() + 0xa0) = r[2].uw[0];
                    r[2].ud[0] = sx(r[18].uw[0] + 0x1);
                    word(call, call.sp() + 0xa4) = r[2].uw[0];
                    word(call, call.sp() + 0xa8) = r[17].uw[0];
                    word(call, call.sp() + 0xac) = r[16].uw[0];
                    r[11].ud[0] = r[3].ud[0] & 0xff;
                    r[4] = r[21];
                    r[5] = r[20];
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    r[8].ud[0] = 0xff;
                    r[9] = r[8];
                    r[10] = r[8];
                    if (call.callGuest(8, 0x14c3c0, 0x150910)) // set2DSprite_Core
                        return;
                L150910:
                    goto L150b78;
                }
                r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                }
                else
                {
                    r[3].ud[0] = 0x40;
                }
                word(call, call.sp() + 0xd0) = r[23].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x140));
                word(call, call.sp() + 0xd4) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x148));
                word(call, call.sp() + 0xd8) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x150));
                word(call, call.sp() + 0xdc) = r[2].uw[0];
                r[2].ud[0] = sx(r[19].uw[0] + 0x1);
                word(call, call.sp() + 0xc0) = r[2].uw[0];
                r[2].ud[0] = sx(r[18].uw[0] + 0x1);
                word(call, call.sp() + 0xc4) = r[2].uw[0];
                word(call, call.sp() + 0xc8) = r[17].uw[0];
                word(call, call.sp() + 0xcc) = r[16].uw[0];
                r[11].ud[0] = r[3].ud[0] & 0xff;
                r[4] = r[21];
                r[5] = r[20];
                r[6].ud[0] = sx(call.sp() + 0xc0);
                r[7].ud[0] = sx(call.sp() + 0xd0);
                r[8] = {};
                r[9] = {};
                r[10] = {};
                if (call.callGuest(8, 0x14c3c0, 0x150990)) // set2DSprite_Core
                    return;
            L150990:
                goto L150b78;
            }
            r[30] = {};
            goto L150a5c;
        L1509a4:
            r[2].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0) r[2].ud[0] = r[4].ud[0];
            goto L1509b8;
        L1509b8:
            word(call, call.sp() + 0xf0) = r[23].uw[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0x140));
            word(call, call.sp() + 0xf4) = r[4].uw[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0x148));
            word(call, call.sp() + 0xf8) = r[4].uw[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0x150));
            word(call, call.sp() + 0xfc) = r[4].uw[0];
            r[4].ud[0] = 0x250000;
            r[4].ud[0] = 0x253f24;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[5].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
            r[4].ud[0] = 0x250000;
            r[4].ud[0] = 0x253f20;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[4].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
            word(call, call.sp() + 0xe0) = r[4].uw[0];
            word(call, call.sp() + 0xe4) = r[5].uw[0];
            word(call, call.sp() + 0xe8) = r[17].uw[0];
            word(call, call.sp() + 0xec) = r[16].uw[0];
            r[4].ud[0] = 0x250000;
            r[4].ud[0] = 0x253f28;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[8].ud[0] = byte(call, r[4].uw[0]);
            r[4].ud[0] = 0x250000;
            r[4].ud[0] = 0x253f2c;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[9].ud[0] = byte(call, r[4].uw[0]);
            r[4].ud[0] = 0x250000;
            r[4].ud[0] = 0x253f30;
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[10].ud[0] = byte(call, r[3].uw[0]);
            r[11].ud[0] = r[2].ud[0] & 0xff;
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0xe0);
            r[7].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x14c3c0, 0x150a58)) // set2DSprite_Core
                return;
        L150a58:
            r[30].ud[0] = sx(r[30].uw[0] + 0x1);
        L150a5c:
            r[3].ud[0] = sx(r[30].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[30].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[4].ud[0] = 0x250000;
            r[4].ud[0] = 0x253f34;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1509a4))
                    return;
                goto L1509a4;
            }
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            }
            else
            {
                r[3].ud[0] = 0x80;
            }
            word(call, call.sp() + 0x110) = r[23].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x140));
            word(call, call.sp() + 0x114) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x148));
            word(call, call.sp() + 0x118) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x150));
            word(call, call.sp() + 0x11c) = r[2].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] + 0x1);
            word(call, call.sp() + 0x100) = r[2].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x1);
            word(call, call.sp() + 0x104) = r[2].uw[0];
            word(call, call.sp() + 0x108) = r[17].uw[0];
            word(call, call.sp() + 0x10c) = r[16].uw[0];
            r[11].ud[0] = r[3].ud[0] & 0xff;
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x100);
            r[7].ud[0] = sx(call.sp() + 0x110);
            r[8].ud[0] = 0x40;
            r[9] = r[8];
            r[10] = r[8];
            if (call.callGuest(8, 0x14c3c0, 0x150b00)) // set2DSprite_Core
                return;
        L150b00:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            }
            else
            {
                r[3].ud[0] = 0x80;
            }
            word(call, call.sp() + 0x130) = r[23].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x140));
            word(call, call.sp() + 0x134) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x148));
            word(call, call.sp() + 0x138) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x150));
            word(call, call.sp() + 0x13c) = r[2].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] + 0x2);
            word(call, call.sp() + 0x120) = r[2].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x2);
            word(call, call.sp() + 0x124) = r[2].uw[0];
            word(call, call.sp() + 0x128) = r[17].uw[0];
            word(call, call.sp() + 0x12c) = r[16].uw[0];
            r[11].ud[0] = r[3].ud[0] & 0xff;
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x120);
            r[7].ud[0] = sx(call.sp() + 0x130);
            r[8] = {};
            r[9] = {};
            r[10] = {};
            if (call.callGuest(8, 0x14c3c0, 0x150b78)) // set2DSprite_Core
                return;
        }
    L150b78:
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x150810, 0x150910, 0x150990, 0x150a58, 0x1509a4, 0x150b00, 0x150b78);

    // ClsMes::ClsMes(): a message window set up (its allocator, its tables cleared).
    DC_ROUTINE(0x14d7c0, "__ct__6ClsMesFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x14d920: goto L14d920;
        case 0x14d94c: goto L14d94c;
        case 0x14d9a4: goto L14d9a4;
        default: break;
        }
        r[2].ud[0] = 0x64;
        DC_FIELD(ClsMes, x, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x32;
        DC_FIELD(ClsMes, y, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0xb;
        DC_FIELD(ClsMes, cellW, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x14;
        DC_FIELD(ClsMes, cellH, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[3].ud[0] = 0x46;
        DC_FIELD(ClsMes, maxCols, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0xa;
        DC_FIELD(ClsMes, maxRows, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, cols, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(ClsMes, rows, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, lineCount, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, textWidthPx, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, textHeightPx, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x10;
        DC_FIELD(ClsMes, word2C, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, word30, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[6].ud[0] = 1;
        DC_FIELD(ClsMes, balloon, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(ClsMes, balloonShape, call.ram, r[4].uw[0]) = 0;
        r[5].ud[0] = 0x140;
        DC_FIELD(ClsMes, centerX, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[2].ud[0] = 0xe0;
        DC_FIELD(ClsMes, centerY, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[4].uw[0]));
        DC_FIELD(ClsMes, frameX, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[4].uw[0]));
        DC_FIELD(ClsMes, frameY, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ClsMes, maxCols, call.ram, r[4].uw[0]));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        DC_FIELD(ClsMes, frameWidth, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ClsMes, maxRows, call.ram, r[4].uw[0]));
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[3].uw[0], r[2].uw[0]);
        DC_FIELD(ClsMes, frameHeight, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, anchorMode, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, tailOn, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[2].ud[0] = 0x12c;
        DC_FIELD(ClsMes, tailBaseX, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0xc8;
        DC_FIELD(ClsMes, tailBaseY, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, tailTargetX, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(ClsMes, tailTargetY, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 8;
        DC_FIELD(ClsMes, tailHalfWidth, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x40;
        DC_FIELD(ClsMes, tailLength, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, fitToText, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, minWidth, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, minHeight, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x3f000000;
        DC_FIELD(ClsMes, textSpeed, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, pageEnd, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, autoPage, call.ram, r[4].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f34);
        DC_FIELD(ClsMes, fadeStep, call.ram, r[4].uw[0]) = f[0];
        DC_FIELD(ClsMes, fade, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, fadeIn, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(ClsMes, shownChars, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, entriesDone, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, pageStart, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, pageLast, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, clutNow, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[2].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[4].uw[0]));
        DC_FIELD(ClsMes, clutDefault, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, waitFrames, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, pageFrames, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 4;
        DC_FIELD(ClsMes, frameStyle, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, endCursor, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(ClsMes, bottomMark, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, centerText, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(ClsMes, word16D0, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[2].ud[0] = 0x80;
        DC_FIELD(ClsMes, alpha, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, glyphWidthMode, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(ClsMes, shiftPunct, call.ram, r[4].uw[0]) = 0;
        r[5] = {};
        goto L14d934;
    L14d920:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0] + 0x16e0) = r[3].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L14d934:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14d920))
                return;
            goto L14d920;
        }
        r[3] = {};
        goto L14d95c;
    L14d94c:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0] + 0x1708) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L14d95c:
        r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14d94c))
                return;
            goto L14d94c;
        }
        word(call, r[4].uw[0] + 0x1728) = 0;
        word(call, r[4].uw[0] + 0x172c) = 0;
        r[2].ud[0] = 1;
        word(call, r[4].uw[0] + 0x1730) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x1734) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[4].uw[0] + 0x1738) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x173c) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x1740) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x1744) = 0;
        word(call, r[4].uw[0] + 0x1748) = 0;
        word(call, r[4].uw[0] + 0x174c) = 0;
        r[5] = {};
        goto L14d9bc;
    L14d9a4:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[5].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0] + 0x1750) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x1754) = r[3].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L14d9bc:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14d9a4))
                return;
            goto L14d9a4;
        }
        word(call, r[4].uw[0] + 0x17a0) = 0;
        word(call, r[4].uw[0] + 0x17a4) = 0;
        word(call, r[4].uw[0] + 0x17a8) = 0;
        word(call, r[4].uw[0] + 0x17ac) = 0;
        word(call, r[4].uw[0] + 0x17b0) = 0;
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x2525d0;
        word(call, r[4].uw[0] + 0x17b4) = r[2].uw[0];
        r[2] = r[4];
        return;
    }
    DC_RESUMES(0x14d7c0, 0x14d920, 0x14d94c, 0x14d9a4);

    // void ClsMes::DrawMesWin(): the window drawn: its frame (DrawMesWin_sub), the text line by line (the font's glyphs
    // and the gaiji, DrawGaijiFont), its cursor, the texture reloads it needs.
    DC_ROUTINE(0x153310, "DrawMesWin__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {22, 0x80}, {21, 0x70}, {20, 0x60},
                                                                    {19, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x15335c: goto L15335c;
        case 0x1533d8: goto L1533d8;
        case 0x1533f4: goto L1533f4;
        case 0x153404: goto L153404;
        case 0x153420: goto L153420;
        case 0x15343c: goto L15343c;
        case 0x153458: goto L153458;
        case 0x153474: goto L153474;
        case 0x153490: goto L153490;
        case 0x1534ac: goto L1534ac;
        case 0x153598: goto L153598;
        case 0x1535e0: goto L1535e0;
        case 0x153608: goto L153608;
        case 0x153614: goto L153614;
        case 0x153638: goto L153638;
        case 0x153648: goto L153648;
        case 0x15365c: goto L15365c;
        case 0x153670: goto L153670;
        case 0x15367c: goto L15367c;
        case 0x153688: goto L153688;
        case 0x1536a4: goto L1536a4;
        case 0x15372c: goto L15372c;
        case 0x153754: goto L153754;
        case 0x153764: goto L153764;
        case 0x153774: goto L153774;
        case 0x1539a4: goto L1539a4;
        case 0x1539d4: goto L1539d4;
        case 0x153a14: goto L153a14;
        case 0x153a40: goto L153a40;
        case 0x153a74: goto L153a74;
        case 0x153a9c: goto L153a9c;
        case 0x153b20: goto L153b20;
        case 0x153b50: goto L153b50;
        case 0x153b90: goto L153b90;
        case 0x153bbc: goto L153bbc;
        case 0x153bf0: goto L153bf0;
        case 0x153c18: goto L153c18;
        case 0x153780: goto L153780;
        case 0x153c3c: goto L153c3c;
        case 0x153cb8: goto L153cb8;
        case 0x153d5c: goto L153d5c;
        case 0x153d84: goto L153d84;
        case 0x153e28: goto L153e28;
        case 0x153e50: goto L153e50;
        case 0x153efc: goto L153efc;
        default: break;
        }
        call.open(0x160, saves);
        r[21] = r[4];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = sx(DC_FIELD(ClsMes, fontTexture, call.ram, r[21].uw[0]));
            if (call.callGuest(8, 0x133070, 0x15335c)) // CTextureManager::ReloadTexture
                return;
        L15335c:
            r[22] = {};
            r[4].ud[0] = sx(DC_FIELD(ClsMes, balloon, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 4;
                    r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[22].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                }
            }
            r[17] = {};
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(ClsMes, centerText, call.ram, r[21].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, maxRows, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                }
            }
            if (r[4].ud[0] != 0)
            {
                r[4] = r[21];
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x151ad0, 0x1533d8)) // ClsMes::MakeFukidashi
                    return;
            L1533d8:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299a78;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1533f4)) // CTextureManager::GetTexture
                    return;
            L1533f4:
                r[16] = r[2];
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x15bc10, 0x153404)) // setbilinear
                    return;
            L153404:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = sx(0xffffffff);
                r[7] = r[6];
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153420)) // ClsMes::DrawMesWin_sub
                    return;
            L153420:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = 1;
                r[7].ud[0] = sx(0xffffffff);
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x15343c)) // ClsMes::DrawMesWin_sub
                    return;
            L15343c:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = sx(0xffffffff);
                r[7].ud[0] = 1;
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153458)) // ClsMes::DrawMesWin_sub
                    return;
            L153458:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = 1;
                r[7] = r[6];
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153474)) // ClsMes::DrawMesWin_sub
                    return;
            L153474:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = 5;
                r[7] = r[6];
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153490)) // ClsMes::DrawMesWin_sub
                    return;
            L153490:
                r[4] = r[21];
                r[5] = r[16];
                r[6] = {};
                r[7] = {};
                r[8].ud[0] = 1;
                if (call.callGuest(8, 0x152030, 0x1534ac)) // ClsMes::DrawMesWin_sub
                    return;
            L1534ac:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, fadeIn, call.ram, r[21].uw[0]));
                if (r[3].ud[0] == 0)
                    goto L153608;
                f[1] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                r[3].ud[0] = 0x3f800000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L153608;
                }
                goto L153f08;
            }
            r[2].ud[0] = 0x3f800000;
            DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(ClsMes, fitToText, call.ram, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[16].ud[0] = sx(r[2].uw[0] + 0x20);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[3].uw[0], r[2].uw[0]);
                r[18].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = sx(DC_FIELD(ClsMes, minWidth, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16] = r[2];
                }
                r[2].ud[0] = sx(DC_FIELD(ClsMes, minHeight, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[18] = r[2];
                }
                r[2].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] - 0x10);
                word(call, call.sp() + 0x158) = r[2].uw[0];
                r[2].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] - 0xe);
                word(call, call.sp() + 0x15c) = r[2].uw[0];
                r[10].ud[0] = sx(DC_FIELD(ClsMes, anchorMode, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(call.sp() + 0x15c);
                    dword(call, call.sp()) = r[2].ud[0];
                    r[4].ud[0] = 0x10;
                    r[5] = r[4];
                    r[6].ud[0] = 0x260;
                    r[7].ud[0] = 0x1a0;
                    r[8] = r[16];
                    r[9] = r[18];
                    r[11].ud[0] = sx(call.sp() + 0x158);
                    if (call.callGuest(8, 0x152cb0, 0x153598)) // GetPos_AbsPosSet
                        return;
                L153598:
                    r[2].ud[0] = sx(word(call, call.sp() + 0x158));
                    r[2].ud[0] = sx(r[2].uw[0] - r[22].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x10);
                    DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0x15c));
                    r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + 0xe);
                    DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(world().mesAbsDrawOff);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x299b78;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1535e0)) // CTextureManager::GetTexture
                        return;
                L1535e0:
                    r[4].ud[0] = sx(word(call, call.sp() + 0x158));
                    r[5].ud[0] = sx(word(call, call.sp() + 0x15c));
                    r[6] = r[16];
                    r[7] = r[18];
                    r[8].ud[0] = 0x80;
                    r[9] = {};
                    r[10] = {};
                    r[11] = r[2];
                    if (call.callGuest(8, 0x152930, 0x153608)) // MyMenuHelpWinDraw
                        return;
                }
            }
        L153608:
            r[4] = r[21];
            if (call.callGuest(8, 0x14e380, 0x153614)) // ClsMes::MyTextureMake
                return;
        L153614:
            goto L153688;
            r[3].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x153638)) // sceVif1PkCnt
                return;
        L153638:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x153648)) // sceVif1PkOpenDirectCode
                return;
        L153648:
            r[2].ud[0] = sx(call.sp() + 0xa0);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15365c)) // sceVif1PkOpenGifTag
                return;
        L15365c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x3f;
            r[6] = {};
            if (call.callGuest(8, 0x121028, 0x153670)) // sceVif1PkAddGsAD
                return;
        L153670:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x15367c)) // sceVif1PkCloseGifTag
                return;
        L15367c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x153688)) // sceVif1PkCloseDirectCode
                return;
        L153688:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x299b88;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1536a4)) // CTextureManager::GetTexture
                return;
        L1536a4:
            r[16] = r[2];
            r[4].ud[0] = sx(DC_FIELD(ClsMes, blinkClut, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]));
                r[2].ud[0] = 0x1c;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x1536c8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[2].ud[0] = r[3].ud[0] & 0x1;
                if (sd(r[3].ud[0]) < 0)
                {
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                    }
                }
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0xffffffff80220000ull;
                    r[2].ud[0] = r[2].ud[0] | 0x2280;
                    word(call, r[4].uw[0] + 0x190) = r[2].uw[0];
                    r[18] = {};
                }
                else
                {
                    r[2].ud[0] = 0xffffffff80440000ull;
                    r[2].ud[0] = r[2].ud[0] | 0x44ff;
                    word(call, r[4].uw[0] + 0x190) = r[2].uw[0];
                    r[18].ud[0] = 1;
                }
                r[6].ud[0] = sx(DC_FIELD(ClsMes, blinkClut, call.ram, r[21].uw[0]));
                r[4].ud[0] = 0;
                r[5] = r[16];
                if (call.callGuest(8, 0x14c5a0, 0x15372c)) // SetClut
                    return;
            L15372c:
                r[2].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299b98;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x153754)) // CTextureManager::GetTexture
                    return;
            L153754:
                r[16] = r[2];
                r[4] = {};
                if (call.callGuest(8, 0x15bc10, 0x153764)) // setbilinear
                    return;
            L153764:
                r[4].ud[0] = 0;
                r[5] = r[16];
                if (call.callGuest(8, 0x14c220, 0x153774)) // set2DSprite_Start
                    return;
            L153774:
                r[19].ud[0] = sx(DC_FIELD(ClsMes, pageStart, call.ram, r[21].uw[0]));
                goto L153c1c;
            L153780:
                r[2].ud[0] = sx(world().mesAbsDrawOff);
                if (r[2].ud[0] == 0)
                {
                    r[7].ud[0] = sx(r[19].uw[0] << 3);
                    r[2].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                    r[12].ud[0] = sx(r[2].uw[0] + 0xc4);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc4)));
                    r[2].ud[0] = sd(r[3].ud[0]) < -768 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < -611 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[3].uw[0] + 0x300);
                            r[5].ud[0] = sx(r[2].uw[0] << 5);
                            r[2].ud[0] = 0x250000;
                            r[2].ud[0] = 0x2529d4;
                            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                            r[11].ud[0] = sx(word(call, r[2].uw[0]));
                            r[2].ud[0] = sd(r[3].ud[0]) < -735 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[3].ud[0]) < -611 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[3].ud[0] = sx(DC_FIELD(ClsMes, glyphWidthMode, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[11].ud[0] = sx(r[11].uw[0] + 0x80);
                                            goto L153820;
                                        }
                                        r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                                        r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                                        if (r[1].ud[0] != 0)
                                        {
                                            r[11].ud[0] = sx(r[11].uw[0] + 0x80);
                                        }
                                    }
                                }
                            }
                        L153820:
                            r[2].ud[0] = 0x250000;
                            r[2].ud[0] = 0x2529d8;
                            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                            r[2].ud[0] = sx(word(call, r[2].uw[0]));
                            r[3].ud[0] = 0x250000;
                            r[3].ud[0] = 0x2529dc;
                            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                            r[9].ud[0] = sx(word(call, r[3].uw[0]));
                            r[3].ud[0] = 0x250000;
                            r[3].ud[0] = 0x2529e0;
                            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                            r[10].ud[0] = sx(word(call, r[3].uw[0]));
                            r[3].ud[0] = 0x250000;
                            r[3].ud[0] = 0x2529ec;
                            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                            r[4].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(word(call, r[3].uw[0]));
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] - r[9].uw[0]);
                            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                            r[6].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx(r[6].uw[0] - r[10].uw[0]);
                            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
                            r[8].ud[0] = 0x250000;
                            r[8].ud[0] = 0x2529e4;
                            r[8].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
                            r[8].ud[0] = sx(word(call, r[8].uw[0]));
                            r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
                            r[8].ud[0] = sx(DC_FIELD(ClsMes, shiftPunct, call.ram, r[21].uw[0]));
                            if (r[8].ud[0] != 0)
                            {
                                r[8].ud[0] = 0x250000;
                                r[8].ud[0] = 0x2529d0;
                                r[8].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
                                r[13].ud[0] = sx(word(call, r[8].uw[0]));
                                r[8].ud[0] = sx(0xfffffd43);
                                if (r[13].ud[0] == r[8].ud[0])
                                    goto L1538c4;
                                r[8].ud[0] = sx(0xfffffd46);
                                if (r[13].ud[0] == r[8].ud[0])
                                {
                                L1538c4:
                                    r[3].ud[0] = sx(r[3].uw[0] - 0x3);
                                }
                            }
                            r[8].ud[0] = 0x250000;
                            r[8].ud[0] = 0x2529e8;
                            r[5].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
                            r[5].ud[0] = sx(word(call, r[5].uw[0]));
                            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                            r[5].ud[0] = 0x14;
                            if (r[6].ud[0] == r[5].ud[0])
                            {
                                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                            }
                            r[5].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0xc8)));
                            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[6].uw[0]);
                            if (r[6].ud[0] == 0)
                            {
                                call.ctx->pc = 0x153900; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                            }
                            r[20].ud[0] = call.ctx->lo;
                            r[8].ud[0] = sx(r[20].uw[0] << 3);
                            r[8].ud[0] = sx(r[8].uw[0] + r[21].uw[0]);
                            r[13].ud[0] = sx(word(call, r[8].uw[0] + 0x1750));
                            if (sd(r[13].ud[0]) >= 0)
                            {
                                r[8].ud[0] = sx(word(call, r[8].uw[0] + 0x1754));
                                if (sd(r[8].ud[0]) >= 0)
                                    goto L153aa4;
                            }
                            r[6].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0] + 0xc6)));
                            r[6].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]));
                            r[7].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
                            r[6].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                            r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
                            r[7].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                            word(call, call.sp() + 0xb0) = r[7].uw[0];
                            r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                            r[8].ud[0] = sx(r[3].uw[0] - 0x3);
                            word(call, call.sp() + 0xb4) = r[8].uw[0];
                            word(call, call.sp() + 0xb8) = r[9].uw[0];
                            word(call, call.sp() + 0xbc) = r[10].uw[0];
                            word(call, call.sp() + 0xc0) = r[11].uw[0];
                            word(call, call.sp() + 0xc4) = r[2].uw[0];
                            word(call, call.sp() + 0xc8) = r[9].uw[0];
                            word(call, call.sp() + 0xcc) = r[10].uw[0];
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[12].uw[0])));
                            r[3].ud[0] = sd(r[3].ud[0]) < -735 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                dword(call, call.sp()) = r[2].ud[0];
                                dword(call, call.sp() + 0x8) = r[9].ud[0];
                                dword(call, call.sp() + 0x10) = r[10].ud[0];
                                r[4] = r[21];
                                r[5].ud[0] = 0;
                                r[6] = r[16];
                                if (call.callGuest(8, 0x150810, 0x1539a4)) // ClsMes::Myset2DSprite_Fuchi
                                    return;
                            }
                        L1539a4:
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                            if (sd(r[3].ud[0]) < 0)
                            {
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xc0);
                                r[8].ud[0] = sx(call.sp() + 0xb0);
                                r[9] = {};
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x1539d4)) // ClsMes::DrawGaijiFont
                                    return;
                            L1539d4:
                                goto L153c18;
                            }
                            r[2].ud[0] = sx(DC_FIELD(ClsMes, cursorOnly, call.ram, r[21].uw[0]));
                            r[9].ud[0] = 1;
                            if (r[2].ud[0] == r[9].ud[0])
                            {
                                if (r[20].ud[0] == r[3].ud[0])
                                {
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xc0);
                                    r[8].ud[0] = sx(call.sp() + 0xb0);
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153a14)) // ClsMes::DrawGaijiFont
                                        return;
                                L153a14:
                                    goto L153c18;
                                }
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xc0);
                                r[8].ud[0] = sx(call.sp() + 0xb0);
                                r[9] = {};
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153a40)) // ClsMes::DrawGaijiFont
                                    return;
                            L153a40:
                                goto L153c18;
                            }
                            if (r[20].ud[0] == r[3].ud[0])
                            {
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xc0);
                                r[8].ud[0] = sx(call.sp() + 0xb0);
                                r[9] = {};
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153a74)) // ClsMes::DrawGaijiFont
                                    return;
                            L153a74:
                                goto L153c18;
                            }
                            r[4] = r[21];
                            r[5] = r[16];
                            r[6] = r[19];
                            r[7].ud[0] = sx(call.sp() + 0xc0);
                            r[8].ud[0] = sx(call.sp() + 0xb0);
                            r[10] = r[18];
                            if (call.callGuest(8, 0x152ee0, 0x153a9c)) // ClsMes::DrawGaijiFont
                                return;
                        L153a9c:
                            goto L153c18;
                        L153aa4:
                            r[7].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xc6)));
                            r[7].ud[0] = sx(r[7].uw[0] + r[13].uw[0]);
                            r[5].ud[0] = sx(r[5].uw[0] + r[8].uw[0]);
                            r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[6].uw[0]);
                            r[4].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
                            r[7].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
                            word(call, call.sp() + 0xd0) = r[7].uw[0];
                            word(call, call.sp() + 0xd4) = r[4].uw[0];
                            word(call, call.sp() + 0xd8) = r[9].uw[0];
                            word(call, call.sp() + 0xdc) = r[10].uw[0];
                            word(call, call.sp() + 0xe0) = r[11].uw[0];
                            word(call, call.sp() + 0xe4) = r[2].uw[0];
                            word(call, call.sp() + 0xe8) = r[9].uw[0];
                            word(call, call.sp() + 0xec) = r[10].uw[0];
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[12].uw[0])));
                            r[3].ud[0] = sd(r[3].ud[0]) < -735 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                dword(call, call.sp()) = r[2].ud[0];
                                dword(call, call.sp() + 0x8) = r[9].ud[0];
                                dword(call, call.sp() + 0x10) = r[10].ud[0];
                                r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
                                r[8].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
                                r[4] = r[21];
                                r[5].ud[0] = 0;
                                r[6] = r[16];
                                if (call.callGuest(8, 0x150810, 0x153b20)) // ClsMes::Myset2DSprite_Fuchi
                                    return;
                            }
                        L153b20:
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                            if (sd(r[3].ud[0]) < 0)
                            {
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xe0);
                                r[8].ud[0] = sx(call.sp() + 0xd0);
                                r[9] = {};
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153b50)) // ClsMes::DrawGaijiFont
                                    return;
                            L153b50:
                                goto L153c18;
                            }
                            r[2].ud[0] = sx(DC_FIELD(ClsMes, cursorOnly, call.ram, r[21].uw[0]));
                            r[9].ud[0] = 1;
                            if (r[2].ud[0] == r[9].ud[0])
                            {
                                if (r[20].ud[0] == r[3].ud[0])
                                {
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xe0);
                                    r[8].ud[0] = sx(call.sp() + 0xd0);
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153b90)) // ClsMes::DrawGaijiFont
                                        return;
                                L153b90:
                                    goto L153c18;
                                }
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xe0);
                                r[8].ud[0] = sx(call.sp() + 0xd0);
                                r[9] = {};
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153bbc)) // ClsMes::DrawGaijiFont
                                    return;
                            L153bbc:
                                goto L153c18;
                            }
                            if (r[20].ud[0] == r[3].ud[0])
                            {
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xe0);
                                r[8].ud[0] = sx(call.sp() + 0xd0);
                                r[9] = {};
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153bf0)) // ClsMes::DrawGaijiFont
                                    return;
                            L153bf0:
                                goto L153c18;
                            }
                            r[4] = r[21];
                            r[5] = r[16];
                            r[6] = r[19];
                            r[7].ud[0] = sx(call.sp() + 0xe0);
                            r[8].ud[0] = sx(call.sp() + 0xd0);
                            r[10] = r[18];
                            if (call.callGuest(8, 0x152ee0, 0x153c18)) // ClsMes::DrawGaijiFont
                                return;
                        }
                    }
                }
            L153c18:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L153c1c:
                r[2].ud[0] = sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[21].uw[0]));
                r[2].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x153780))
                        return;
                    goto L153780;
                }
                r[4].ud[0] = 0;
                r[5] = r[16];
                if (call.callGuest(8, 0x14c4f0, 0x153c3c)) // set2DSprite_End
                    return;
            L153c3c:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, endCursor, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, lineCount, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                        if (sd(r[3].ud[0]) < 0)
                            goto L153c74;
                    }
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, pageEnd, call.ram, r[21].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                    L153c74:
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
                        r[3].ud[0] = r[4].ud[0] & 0x1;
                        if (sd(r[4].ud[0]) < 0)
                        {
                            if (r[3].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                            }
                        }
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x299ba0;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x153cb8)) // CTextureManager::GetTexture
                                return;
                        L153cb8:
                            r[16] = r[2];
                            r[4].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[5].ud[0] = sx(r[3].uw[0] - 0x8);
                            r[4].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                            r[4].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[4].uw[0], r[3].uw[0]);
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[5].uw[0] + r[22].uw[0]);
                            word(call, call.sp() + 0xf0) = r[3].uw[0];
                            r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                            word(call, call.sp() + 0xf4) = r[3].uw[0];
                            r[3].ud[0] = 0x10;
                            word(call, call.sp() + 0xf8) = r[3].uw[0];
                            word(call, call.sp() + 0xfc) = r[3].uw[0];
                            word(call, call.sp() + 0x100) = 0;
                            word(call, call.sp() + 0x104) = 0;
                            word(call, call.sp() + 0x108) = r[3].uw[0];
                            word(call, call.sp() + 0x10c) = r[3].uw[0];
                            r[3].ud[0] = sx(world().mesAbsDrawOff);
                            if (r[3].ud[0] == 0)
                            {
                                r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                }
                                else
                                {
                                    r[3].ud[0] = 0x80;
                                }
                                r[8].ud[0] = r[3].ud[0] & 0xff;
                                r[4].ud[0] = 0;
                                r[5] = r[16];
                                r[6].ud[0] = sx(call.sp() + 0xf0);
                                r[7].ud[0] = sx(call.sp() + 0x100);
                                if (call.callGuest(8, 0x15c310, 0x153d5c)) // set2DSprite
                                    return;
                            }
                        }
                    }
                }
            L153d5c:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, bottomMark, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x299ba0;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x153d84)) // CTextureManager::GetTexture
                        return;
                L153d84:
                    r[16] = r[2];
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                    r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[5].ud[0] = sx(r[3].uw[0] - 0x8);
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                    r[4].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[4].uw[0], r[3].uw[0]);
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                    r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[5].uw[0] + r[22].uw[0]);
                    word(call, call.sp() + 0x110) = r[3].uw[0];
                    r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                    word(call, call.sp() + 0x114) = r[3].uw[0];
                    r[3].ud[0] = 0x10;
                    word(call, call.sp() + 0x118) = r[3].uw[0];
                    word(call, call.sp() + 0x11c) = r[3].uw[0];
                    word(call, call.sp() + 0x120) = 0;
                    word(call, call.sp() + 0x124) = 0;
                    word(call, call.sp() + 0x128) = r[3].uw[0];
                    word(call, call.sp() + 0x12c) = r[3].uw[0];
                    r[3].ud[0] = sx(world().mesAbsDrawOff);
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                        }
                        else
                        {
                            r[3].ud[0] = 0x80;
                        }
                        r[8].ud[0] = r[3].ud[0] & 0xff;
                        r[4].ud[0] = 0;
                        r[5] = r[16];
                        r[6].ud[0] = sx(call.sp() + 0x110);
                        r[7].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x15c310, 0x153e28)) // set2DSprite
                            return;
                    }
                }
            L153e28:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                if (sd(r[3].ud[0]) < 0)
                    goto L153f04;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299b98;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x153e50)) // CTextureManager::GetTexture
                    return;
            L153e50:
                r[16] = r[2];
                r[5].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[5].uw[0] - 0x24);
                r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
                word(call, call.sp() + 0x130) = r[3].uw[0];
                r[3].ud[0] = sx(r[4].uw[0] - 0x4);
                r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                word(call, call.sp() + 0x134) = r[3].uw[0];
                r[4].ud[0] = 0x20;
                word(call, call.sp() + 0x138) = r[4].uw[0];
                word(call, call.sp() + 0x13c) = r[4].uw[0];
                r[3].ud[0] = 0x60;
                word(call, call.sp() + 0x140) = r[3].uw[0];
                word(call, call.sp() + 0x144) = r[3].uw[0];
                word(call, call.sp() + 0x148) = r[4].uw[0];
                word(call, call.sp() + 0x14c) = r[4].uw[0];
                r[3].ud[0] = sx(world().mesAbsDrawOff);
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[3].ud[0] = 0x80;
                    }
                    r[8].ud[0] = r[3].ud[0] & 0xff;
                    r[4].ud[0] = 0;
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x130);
                    r[7].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x15c310, 0x153efc)) // set2DSprite
                        return;
                L153efc:
                    goto L153f08;
                L153f04:
                    DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]) = 0;
                }
            }
        }
    L153f08:
        goto out;
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x153310, 0x15335c, 0x1533d8, 0x1533f4, 0x153404, 0x153420, 0x15343c, 0x153458, 0x153474, 0x153490,
               0x1534ac, 0x153598, 0x1535e0, 0x153608, 0x153614, 0x153638, 0x153648, 0x15365c, 0x153670, 0x15367c,
               0x153688, 0x1536a4, 0x15372c, 0x153754, 0x153764, 0x153774, 0x1539a4, 0x1539d4, 0x153a14, 0x153a40,
               0x153a74, 0x153a9c, 0x153b20, 0x153b50, 0x153b90, 0x153bbc, 0x153bf0, 0x153c18, 0x153780, 0x153c3c,
               0x153cb8, 0x153d5c, 0x153d84, 0x153e28, 0x153e50, 0x153efc);

    // LinerInterpolation(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x14c600, "LinerInterpolation__Ffff", leaf, v0)
    {
        auto &f = call.ctx->fu;
        f[0] = bozo::fsub(call.ctx, f[13], f[12]);
        f[0] = bozo::fmul(call.ctx, f[14], f[0]);
        f[0] = bozo::fadd(call.ctx, f[12], f[0]);
        return;
    }

    // AreaAddPos(int *, int *, int *): a leaf (no calls).
    DC_ROUTINE(0x14c620, "AreaAddPos__FPiPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[7].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[8].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[9].ud[0] = sx(word(call, r[5].uw[0]));
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[1].ud[0] = sd(r[9].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3] = r[9];
        }
        r[1].ud[0] = sd(r[8].ud[0]) < sd(r[9].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[8] = r[9];
        }
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[7] = r[5];
        }
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4] = r[5];
        }
        word(call, r[6].uw[0]) = r[3].uw[0];
        word(call, r[6].uw[0] + 0x4) = r[7].uw[0];
        word(call, r[6].uw[0] + 0x8) = r[8].uw[0];
        word(call, r[6].uw[0] + 0xc) = r[4].uw[0];
        return;
    }

    // RollPos(float *, float *, float, float *): it calls fptodp, cos, dpmul, sin, dpsub, dpadd, dptofp.
    DC_ROUTINE(0x14c690, "RollPos__FPfPffPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x14c6dc: goto L14c6dc;
        case 0x14c6e8: goto L14c6e8;
        case 0x14c6fc: goto L14c6fc;
        case 0x14c70c: goto L14c70c;
        case 0x14c71c: goto L14c71c;
        case 0x14c728: goto L14c728;
        case 0x14c73c: goto L14c73c;
        case 0x14c74c: goto L14c74c;
        case 0x14c75c: goto L14c75c;
        case 0x14c76c: goto L14c76c;
        case 0x14c77c: goto L14c77c;
        case 0x14c788: goto L14c788;
        case 0x14c798: goto L14c798;
        case 0x14c7a4: goto L14c7a4;
        case 0x14c7b4: goto L14c7b4;
        case 0x14c7c4: goto L14c7c4;
        case 0x14c7d4: goto L14c7d4;
        case 0x14c7e0: goto L14c7e0;
        case 0x14c7f0: goto L14c7f0;
        case 0x14c800: goto L14c800;
        case 0x14c810: goto L14c810;
        case 0x14c820: goto L14c820;
        case 0x14c830: goto L14c830;
        case 0x14c83c: goto L14c83c;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp() + 0x14) = f[25];
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[25] = f[12];
        r[18] = r[6];
        f[20] = word(call, r[4].uw[0]);
        f[21] = word(call, r[4].uw[0] + 0x4);
        f[22] = word(call, r[5].uw[0]);
        f[23] = word(call, r[5].uw[0] + 0x4);
        if (call.callGuest(8, 0x111240, 0x14c6dc)) // fptodp
            return;
    L14c6dc:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x14c6e8)) // cos
            return;
    L14c6e8:
        r[16] = r[2];
        f[24] = bozo::fsub(call.ctx, f[22], f[20]);
        f[12] = f[24];
        if (call.callGuest(8, 0x111240, 0x14c6fc)) // fptodp
            return;
    L14c6fc:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c70c)) // dpmul
            return;
    L14c70c:
        r[17] = r[2];
        f[12] = f[25];
        if (call.callGuest(8, 0x111240, 0x14c71c)) // fptodp
            return;
    L14c71c:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x14c728)) // sin
            return;
    L14c728:
        r[16] = r[2];
        f[22] = bozo::fsub(call.ctx, f[23], f[21]);
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x14c73c)) // fptodp
            return;
    L14c73c:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c74c)) // dpmul
            return;
    L14c74c:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe10, 0x14c75c)) // dpsub
            return;
    L14c75c:
        r[16] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x14c76c)) // fptodp
            return;
    L14c76c:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fdb8, 0x14c77c)) // dpadd
            return;
    L14c77c:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x14c788)) // dptofp
            return;
    L14c788:
        word(call, r[18].uw[0]) = f[0];
        f[12] = f[25];
        if (call.callGuest(8, 0x111240, 0x14c798)) // fptodp
            return;
    L14c798:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x14c7a4)) // sin
            return;
    L14c7a4:
        r[16] = r[2];
        f[12] = f[24];
        if (call.callGuest(8, 0x111240, 0x14c7b4)) // fptodp
            return;
    L14c7b4:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c7c4)) // dpmul
            return;
    L14c7c4:
        r[17] = r[2];
        f[12] = f[25];
        if (call.callGuest(8, 0x111240, 0x14c7d4)) // fptodp
            return;
    L14c7d4:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x14c7e0)) // cos
            return;
    L14c7e0:
        r[16] = r[2];
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x14c7f0)) // fptodp
            return;
    L14c7f0:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c800)) // dpmul
            return;
    L14c800:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x14c810)) // dpadd
            return;
    L14c810:
        r[16] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x111240, 0x14c820)) // fptodp
            return;
    L14c820:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe10, 0x14c830)) // dpsub
            return;
    L14c830:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x14c83c)) // dptofp
            return;
    L14c83c:
        word(call, r[18].uw[0] + 0x4) = f[0];
        f[25] = word(call, call.sp() + 0x14);
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x14c690, 0x14c6dc, 0x14c6e8, 0x14c6fc, 0x14c70c, 0x14c71c, 0x14c728, 0x14c73c, 0x14c74c, 0x14c75c,
               0x14c76c, 0x14c77c, 0x14c788, 0x14c798, 0x14c7a4, 0x14c7b4, 0x14c7c4, 0x14c7d4, 0x14c7e0, 0x14c7f0,
               0x14c800, 0x14c810, 0x14c820, 0x14c830, 0x14c83c);

    // CheckPosInOutForRect(RECT *, int, int): a leaf (no calls).
    DC_ROUTINE(0x14c880, "CheckPosInOutForRect__FP4RECTii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(ScreenRect, x, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L14c8f4;
            }
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L14c8f4;
            }
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L14c8f4;
        }
    L14c8f4:
        return;
    }

    // GetDisPosToRect(RECT *, int, int): it calls fptodp, sqrt, dptofp.
    DC_ROUTINE(0x14c900, "GetDisPosToRect__FP4RECTii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x14c958: goto L14c958;
        case 0x14c964: goto L14c964;
        case 0x14c970: goto L14c970;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, width, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, x, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, height, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, y, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[1], f[1]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x111240, 0x14c958)) // fptodp
            return;
    L14c958:
        r[4] = r[2];
        if (call.callGuest(8, 0x11db30, 0x14c964)) // sqrt
            return;
    L14c964:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x14c970)) // dptofp
            return;
    L14c970:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x14c900, 0x14c958, 0x14c964, 0x14c970);

    // GetScrPosFromChar(CCharacter *, int *): it calls MGRotTransPers2D.
    DC_ROUTINE(0x14c980, "GetScrPosFromChar__FP10CCharacterPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14c9ac: goto L14c9ac;
        case 0x14c9e0: goto L14c9e0;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x14c9ac))
            return;
    L14c9ac:
        f[1] = gpWord(call, -0x7e90);
        f[0] = DC_FIELD(CCharacter, shopTalkScale, call.ram, r[17].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x34);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x34) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x3c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6] = {};
        if (call.callGuest(8, 0x12e4e0, 0x14c9e0)) // MGRotTransPers2D
            return;
    L14c9e0:
        r[3].ud[0] = sx(word(call, call.sp() + 0x40));
        word(call, r[16].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0x44));
        word(call, r[16].uw[0] + 0x4) = r[3].uw[0];
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x14c980, 0x14c9ac, 0x14c9e0);

    // Color2Clut(unsigned int): a leaf (no calls).
    DC_ROUTINE(0x14ca10, "Color2Clut__FUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x14ca1c: goto L14ca1c;
        default: break;
        }
        r[2] = {};
        goto L14ca44;
    L14ca1c:
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x253d90;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[4].ud[0] == r[3].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L14ca44:
            r[3].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14ca1c))
                    return;
                goto L14ca1c;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x14ca10, 0x14ca1c);

    // NameRegistCodeJtoE(int): a leaf (no calls).
    DC_ROUTINE(0x14ca60, "NameRegistCodeJtoE__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x14ca74: goto L14ca74;
        default: break;
        }
        call.open(0x150, saves);
        r[2].ud[0] = 0x250000;
        r[7].ud[0] = 0x253dd0;
        r[6].ud[0] = sx(call.sp() + 0x0);
        r[5].ud[0] = 0xa;
    L14ca74:
        lq(call.ram, r[7].uw[0], &r[3]);
        lq(call.ram, (r[7].uw[0] + 0x10), &r[2]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        sq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x14ca74))
                return;
            goto L14ca74;
        }
        r[2].ud[0] = dword(call, r[7].uw[0]);
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[2].ud[0] = sd(r[4].ud[0]) < 213 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 258 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(word(call, r[2].uw[0] - 0x354));
                goto L14cb18;
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 161 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 187 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] - 0x380);
                goto L14cb18;
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 187 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 213 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] - 0x380);
                goto L14cb18;
            }
        }
        r[2].ud[0] = sx(0xfffffd59);
    L14cb18:
        goto out;
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x14ca60, 0x14ca74);

    // ClsMes::AbsFukidashiIn(): it calls fptosi.
    DC_ROUTINE(0x14d660, "AbsFukidashiIn__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14d6a8: goto L14d6a8;
        case 0x14d6fc: goto L14d6fc;
        case 0x14d740: goto L14d740;
        case 0x14d794: goto L14d794;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x10;
            DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
            f[0] = DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40a00000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x14d6a8)) // fptosi
                return;
        L14d6a8:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            DC_FIELD(ClsMes, x, call.ram, r[16].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[6].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sd(r[3].ud[0]) < 624 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x270;
                r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
                DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
                f[0] = DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]);
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40a00000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x14d6fc)) // fptosi
                    return;
            L14d6fc:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                DC_FIELD(ClsMes, x, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
        }
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x10;
            DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
            f[0] = DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x3fc00000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x14d740)) // fptosi
                return;
        L14d740:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            DC_FIELD(ClsMes, y, call.ram, r[16].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[6].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sd(r[3].ud[0]) < 432 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x1b0;
                r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
                DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
                f[0] = DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]);
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x3fc00000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x14d794)) // fptosi
                    return;
            L14d794:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                DC_FIELD(ClsMes, y, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x14d660, 0x14d6a8, 0x14d6fc, 0x14d740, 0x14d794);

    // ClsMes::State(): a leaf (no calls).
    DC_ROUTINE(0x14e080, "State__6ClsMesFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = DC_FIELD(ClsMes, fade, call.ram, r[4].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L14e0a8;
        }
        r[2] = {};
        goto L14e128;
    L14e0a8:
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L14e0ec;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L14e0ec;
        }
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x94));
        r[2].ud[0] = 1;
        r[3].ud[0] = 4;
        if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        goto L14e128;
    L14e0ec:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xac));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 5;
        }
        else
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xb8));
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x20));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 3;
                goto L14e128;
            }
            r[2].ud[0] = 2;
        }
    L14e128:
        return;
    }

    // ClsMes::CalcSpaceW(int, int, short *): it calls ClsMes::GetGaijiW.
    DC_ROUTINE(0x14f780, "CalcSpaceW__6ClsMesFiiPs", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14f7b8: goto L14f7b8;
        case 0x14f85c: goto L14f85c;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[16] = r[7];
        r[17] = {};
        r[18] = {};
    L14f7b8:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        r[16].ud[0] = sx(r[16].uw[0] + 0x2);
        r[2].ud[0] = sx(0xffffff02);
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(0xffffff01);
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff03);
                if (r[5].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffff00);
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        goto L14f838;
                    }
                }
            }
            if (sd(r[18].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[20].uw[0] - r[17].uw[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[18].uw[0]);
                if (r[18].ud[0] == 0)
                {
                    call.ctx->pc = 0x14f810; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[2].ud[0] = call.ctx->lo;
            }
            else
            {
                r[2].ud[0] = sx(0xffffffff);
            }
        }
        else
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            if (call.checkpoint(32, 0x14f7b8))
                return;
            goto L14f7b8;
        L14f838:
            r[2].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < -610 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[21];
                    if (call.callGuest(8, 0x14cb30, 0x14f85c)) // ClsMes::GetGaijiW
                        return;
                L14f85c:
                    r[2].ud[0] = r[2].ud[0] << 48;
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
                    r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (call.checkpoint(32, 0x14f7b8))
                        return;
                    goto L14f7b8;
                }
            }
            r[2].ud[0] = sd(r[5].ud[0]) < -1792 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < -1536 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] + 0x700);
                    r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (call.checkpoint(32, 0x14f7b8))
                        return;
                    goto L14f7b8;
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            if (call.checkpoint(32, 0x14f7b8))
                return;
            goto L14f7b8;
        }
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x14f780, 0x14f7b8, 0x14f85c);

    // NeedMesWinWH_sub(int *, int *, int *, int *, int, int): a leaf (no calls).
    DC_ROUTINE(0x14fd00, "NeedMesWinWH_sub__FPiPiPiPiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[9].ud[0]) > 0)
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[5].uw[0]));
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                word(call, r[5].uw[0]) = r[4].uw[0];
            }
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[9].uw[0], r[8].uw[0]);
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[6].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[7].uw[0]));
            r[4].ud[0] = sx(word(call, r[6].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                word(call, r[7].uw[0]) = r[4].uw[0];
            }
        }
        return;
    }

    // MakeRandTbl(float, float): it calls rand.
    DC_ROUTINE(0x150410, "MakeRandTbl__Fff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x150440: goto L150440;
        case 0x150438: goto L150438;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[21] = f[12];
        f[20] = f[13];
        r[16] = {};
        goto L150484;
    L150438:
        if (call.callGuest(8, 0x1046f8, 0x150440)) // rand
            return;
    L150440:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fsub(call.ctx, f[20], f[21]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x4f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = 0x1d00000;
        r[3].ud[0] = 0x1cf8ff0;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[21]);
        word(call, r[3].uw[0]) = f[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L150484:
        r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x150438))
                return;
            goto L150438;
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x150410, 0x150440, 0x150438);

    // MakeRandTbl2(float, float): it calls rand.
    DC_ROUTINE(0x1504b0, "MakeRandTbl2__Fff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1504e0: goto L1504e0;
        case 0x1504d8: goto L1504d8;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[21] = f[12];
        f[20] = f[13];
        r[16] = {};
        goto L150524;
    L1504d8:
        if (call.callGuest(8, 0x1046f8, 0x1504e0)) // rand
            return;
    L1504e0:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fsub(call.ctx, f[20], f[21]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x4f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = 0x1d00000;
        r[3].ud[0] = 0x1cf90f0;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[21]);
        word(call, r[3].uw[0]) = f[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L150524:
        r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1504d8))
                return;
            goto L1504d8;
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1504b0, 0x1504e0, 0x1504d8);

    // GetPos_AbsPosSet(int, int, int, int, int, int, int, int *, int *): a leaf (no calls).
    DC_ROUTINE(0x152cb0, "GetPos_AbsPosSet__FiiiiiiiPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x152dc0: goto L152dc0;
        case 0x152cdc: goto L152cdc;
        case 0x152d3c: goto L152d3c;
        case 0x152d58: goto L152d58;
        case 0x152ecc: goto L152ecc;
        case 0x152de8: goto L152de8;
        case 0x152e48: goto L152e48;
        case 0x152e64: goto L152e64;
        default: break;
        }
        r[3].ud[0] = sx(word(call, call.sp()));
        r[1].ud[0] = r[10].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[12].ud[0] = 0x2a0000;
            r[13].ud[0] = 0x299ac0;
            r[12].ud[0] = sx(r[10].uw[0] << 2);
            r[12].ud[0] = sx(r[12].uw[0] + r[13].uw[0]);
            r[12].ud[0] = sx(word(call, r[12].uw[0]));
            {
                const uint32_t target = r[12].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x152dc0: goto L152dc0;
                case 0x152cdc: goto L152cdc;
                case 0x152d3c: goto L152d3c;
                case 0x152d58: goto L152d58;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L152cdc:
            r[12].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[12].uw[0]);
            if (r[12].ud[0] == 0)
            {
                call.ctx->pc = 0x152cec; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[12].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[8].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[12].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[12].uw[0]);
                if (r[12].ud[0] == 0)
                {
                    call.ctx->pc = 0x152d10; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[6].ud[0] = call.ctx->lo;
                r[6].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
                r[4].ud[0] = sx(r[6].uw[0] - r[4].uw[0]);
                word(call, r[11].uw[0]) = r[4].uw[0];
                goto L152dc0;
            }
            word(call, r[11].uw[0]) = r[4].uw[0];
            goto L152dc0;
        L152d3c:
            r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
            r[6].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
            r[4].ud[0] = sx(r[6].uw[0] - r[4].uw[0]);
            word(call, r[11].uw[0]) = r[4].uw[0];
            goto L152dc0;
        L152d58:
            r[12].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[12].uw[0]);
            if (r[12].ud[0] == 0)
            {
                call.ctx->pc = 0x152d68; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[12].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[8].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[12].ud[0] = sx(r[6].uw[0] << 2);
                r[12].ud[0] = sx(r[12].uw[0] + r[6].uw[0]);
                r[6].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[12].uw[0], r[6].uw[0]);
                if (r[6].ud[0] == 0)
                {
                    call.ctx->pc = 0x152d94; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[6].ud[0] = call.ctx->lo;
                r[6].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
                r[4].ud[0] = sx(r[6].uw[0] - r[4].uw[0]);
                word(call, r[11].uw[0]) = r[4].uw[0];
                goto L152dc0;
            }
            r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] - r[8].uw[0]);
            word(call, r[11].uw[0]) = r[4].uw[0];
        }
    L152dc0:
        r[1].ud[0] = r[10].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x299a90;
            r[4].ud[0] = sx(r[10].uw[0] << 2);
            r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            {
                const uint32_t target = r[4].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x152ecc: goto L152ecc;
                case 0x152de8: goto L152de8;
                case 0x152e48: goto L152e48;
                case 0x152e64: goto L152e64;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L152de8:
            r[4].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x152df8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[9].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x152e1c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
                r[4].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
                word(call, r[3].uw[0]) = r[4].uw[0];
                goto L152ecc;
            }
            word(call, r[3].uw[0]) = r[5].uw[0];
            goto L152ecc;
        L152e48:
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
            r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
            r[4].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
            word(call, r[3].uw[0]) = r[4].uw[0];
            goto L152ecc;
        L152e64:
            r[4].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x152e74; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[9].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[7].uw[0] << 2);
                r[6].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
                r[4].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x152ea0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
                r[4].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
                word(call, r[3].uw[0]) = r[4].uw[0];
                goto L152ecc;
            }
            r[4].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] - r[9].uw[0]);
            word(call, r[3].uw[0]) = r[4].uw[0];
        }
    L152ecc:
        return;
    }
    DC_RESUMES(0x152cb0, 0x152dc0, 0x152cdc, 0x152d3c, 0x152d58, 0x152ecc, 0x152de8, 0x152e48, 0x152e64);

    // DrawMaru(sceVif1Packet *, int, int, int, int, int, int, int, int): it calls sceVif1PkAddGsAD, cosf, sinf, fptosi.
    DC_ROUTINE(0x150bb0, "DrawMaru__FP13sceVif1Packetiiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x150c1c: goto L150c1c;
        case 0x150c40: goto L150c40;
        case 0x150c8c: goto L150c8c;
        case 0x150cc0: goto L150cc0;
        case 0x150cd0: goto L150cd0;
        case 0x150d68: goto L150d68;
        case 0x150d78: goto L150d78;
        case 0x150dbc: goto L150dbc;
        case 0x150c9c: goto L150c9c;
        case 0x150eb8: goto L150eb8;
        case 0x150ec8: goto L150ec8;
        case 0x150f0c: goto L150f0c;
        default: break;
        }
        call.open(0xb0, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[23] = r[9];
        r[30] = r[11];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = r[2].ud[0] << 7;
        r[6].ud[0] = r[2].ud[0] | 0x145;
        r[5] = {};
        if (call.callGuest(8, 0x121028, 0x150c1c)) // sceVif1PkAddGsAD
            return;
    L150c1c:
        r[4] = r[20];
        r[5].ud[0] = 1;
        r[3].ud[0] = r[5].ud[0] << 32;
        r[2].ud[0] = 0x80bf;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0xbfbf;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        if (call.callGuest(8, 0x121028, 0x150c40)) // sceVif1PkAddGsAD
            return;
    L150c40:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1));
        r[21].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
        r[3].ud[0] = sx(r[21].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[20];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x150c8c)) // sceVif1PkAddGsAD
            return;
    L150c8c:
        f[22] = 0;
        r[22] = {};
        goto L150dfc;
    L150c9c:
        f[0] = gpWord(call, -0x7e68);
        f[1] = bozo::fmul(call.ctx, f[0], f[22]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d6b0, 0x150cc0)) // cosf
            return;
    L150cc0:
        f[20] = f[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x11d8a0, 0x150cd0)) // sinf
            return;
    L150cd0:
        f[21] = f[0];
        r[2].ud[0] = 1;
        if (r[30].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = r[22].ud[0] & 0x1;
            if (sd(r[22].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[0] = gpWord(call, -0x7f7c);
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                f[0] = gpWord(call, -0x7e90);
                f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            }
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[20] = bozo::fmul(call.ctx, f[20], f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[21] = bozo::fmul(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
        f[21] = bozo::fdiv(call.ctx, f[21], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x150d68)) // fptosi
            return;
    L150d68:
        r[21] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x150d78)) // fptosi
            return;
    L150d78:
        r[21].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[18].uw[0] - r[23].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[21].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[20];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x150dbc)) // sceVif1PkAddGsAD
            return;
    L150dbc:
        r[2].ud[0] = 1;
        if (r[30].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(r[22].uw[0] << 2);
            r[2].ud[0] = 0x1d00000;
            r[2].ud[0] = 0x1cf8ff0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
        }
        else
        {
            r[2].ud[0] = 0x40800000;
            f[0] = r[2].uw[0];
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
        }
        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
    L150dfc:
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (c)
            {
                if (call.checkpoint(32, 0x150c9c))
                    return;
                goto L150c9c;
            }
        }
        r[2].ud[0] = 0x3f800000;
        f[20] = r[2].uw[0];
        f[21] = 0;
        r[2].ud[0] = 1;
        if (r[30].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = r[22].ud[0] & 0x1;
            if (sd(r[22].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[0] = gpWord(call, -0x7f7c);
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                f[0] = gpWord(call, -0x7e90);
                f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            }
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[20] = bozo::fmul(call.ctx, f[20], f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[21] = bozo::fmul(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
        f[21] = bozo::fdiv(call.ctx, f[21], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x150eb8)) // fptosi
            return;
    L150eb8:
        r[21] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x150ec8)) // fptosi
            return;
    L150ec8:
        r[21].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[18].uw[0] - r[23].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[21].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[20];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x150f0c)) // sceVif1PkAddGsAD
            return;
    L150f0c:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x150bb0, 0x150c1c, 0x150c40, 0x150c8c, 0x150cc0, 0x150cd0, 0x150d68, 0x150d78, 0x150dbc, 0x150c9c,
               0x150eb8, 0x150ec8, 0x150f0c);
    DC_REPLACED(0x150bb0);

    // ClsMes::MakeFukidashi_sub(sceVif1Packet *, int): it calls sceVif1PkAddGsAD, LinerInterpolation, fptosi, DrawMaru,
    // cosf, sinf.
    DC_ROUTINE(0x150f50, "MakeFukidashi_sub__6ClsMesFP13sceVif1Packeti", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x151044: goto L151044;
        case 0x151094: goto L151094;
        case 0x1510b8: goto L1510b8;
        case 0x1510d4: goto L1510d4;
        case 0x1510e0: goto L1510e0;
        case 0x151100: goto L151100;
        case 0x15110c: goto L15110c;
        case 0x151120: goto L151120;
        case 0x151178: goto L151178;
        case 0x15119c: goto L15119c;
        case 0x1511d4: goto L1511d4;
        case 0x1511f8: goto L1511f8;
        case 0x151244: goto L151244;
        case 0x151130: goto L151130;
        case 0x151290: goto L151290;
        case 0x15129c: goto L15129c;
        case 0x1512bc: goto L1512bc;
        case 0x1512c8: goto L1512c8;
        case 0x1512e8: goto L1512e8;
        case 0x1512f8: goto L1512f8;
        case 0x151324: goto L151324;
        case 0x151338: goto L151338;
        case 0x15134c: goto L15134c;
        case 0x151380: goto L151380;
        case 0x1513ac: goto L1513ac;
        case 0x1513e4: goto L1513e4;
        case 0x1513f4: goto L1513f4;
        case 0x151410: goto L151410;
        case 0x15143c: goto L15143c;
        case 0x151460: goto L151460;
        case 0x15146c: goto L15146c;
        case 0x15148c: goto L15148c;
        case 0x151498: goto L151498;
        case 0x1514bc: goto L1514bc;
        case 0x1514e0: goto L1514e0;
        case 0x1514ec: goto L1514ec;
        case 0x1514fc: goto L1514fc;
        case 0x15154c: goto L15154c;
        case 0x151580: goto L151580;
        case 0x151590: goto L151590;
        case 0x1515fc: goto L1515fc;
        case 0x15160c: goto L15160c;
        case 0x151650: goto L151650;
        case 0x15155c: goto L15155c;
        case 0x1516e8: goto L1516e8;
        case 0x1516f8: goto L1516f8;
        case 0x15173c: goto L15173c;
        case 0x151788: goto L151788;
        case 0x151794: goto L151794;
        case 0x1517c8: goto L1517c8;
        case 0x1517d4: goto L1517d4;
        case 0x151804: goto L151804;
        case 0x151820: goto L151820;
        case 0x15182c: goto L15182c;
        case 0x15184c: goto L15184c;
        case 0x151858: goto L151858;
        case 0x151888: goto L151888;
        case 0x1518b0: goto L1518b0;
        case 0x1518d4: goto L1518d4;
        case 0x1518f0: goto L1518f0;
        case 0x1518fc: goto L1518fc;
        case 0x15191c: goto L15191c;
        case 0x151928: goto L151928;
        case 0x151968: goto L151968;
        case 0x151984: goto L151984;
        case 0x151990: goto L151990;
        case 0x1519b0: goto L1519b0;
        case 0x1519bc: goto L1519bc;
        case 0x1519fc: goto L1519fc;
        case 0x151a18: goto L151a18;
        case 0x151a24: goto L151a24;
        case 0x151a44: goto L151a44;
        case 0x151a50: goto L151a50;
        case 0x151a90: goto L151a90;
        default: break;
        }
        call.open(0x160, saves);
        word(call, call.sp() + 0x18) = f[22];
        word(call, call.sp() + 0x14) = f[21];
        word(call, call.sp() + 0x10) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[22] = r[6];
        r[18].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ClsMes, centerY, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[18] = r[2];
        }
        r[2].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[21].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailCorner0Y, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = r[2];
            }
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailCorner1Y, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = r[2];
            }
            r[4].ud[0] = sx(DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = r[4];
            }
            r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(r[4].uw[0] - 0x5);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[18] = r[2];
                }
            }
        }
        f[0] = DC_FIELD(ClsMes, frameWidth, call.ram, r[21].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
        f[20] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = DC_FIELD(ClsMes, frameHeight, call.ram, r[21].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[21] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x253fa0;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[3].ud[0] = 7;
    L151044:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x151044))
                return;
            goto L151044;
        }
        r[2].ud[0] = dword(call, r[5].uw[0]);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = r[22].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 7;
            r[6].ud[0] = r[2].ud[0] | 0x145;
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x121028, 0x151094)) // sceVif1PkAddGsAD
                return;
        L151094:
            r[4] = r[20];
            r[5].ud[0] = 1;
            r[3].ud[0] = r[5].ud[0] << 32;
            r[2].ud[0] = 0x80bf;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0xbfbf;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x1510b8)) // sceVif1PkAddGsAD
                return;
        L1510b8:
            f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1510d4)) // LinerInterpolation
                return;
        L1510d4:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1510e0)) // fptosi
                return;
        L1510e0:
            word(call, call.sp() + 0xc8) = r[2].uw[0];
            f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, frameY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151100)) // LinerInterpolation
                return;
        L151100:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x15110c)) // fptosi
                return;
        L15110c:
            r[30] = r[2];
            r[1].ud[0] = 0x1d00000;
            f[12] = randTbl(call.ram).value0;
            if (call.callGuest(8, 0x1110b0, 0x151120)) // fptosi
                return;
        L151120:
            r[23] = r[2];
            r[19] = {};
            goto L151248;
        L151130:
            r[2].ud[0] = r[23].ud[0] & 0x1;
            if (sd(r[23].ud[0]) < 0)
            {
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                }
            }
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[19].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[1] = word(call, r[2].uw[0] + 0xe0);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                f[12] = bozo::fmul(call.ctx, f[20], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x151178)) // fptosi
                    return;
            L151178:
                r[16] = r[2];
            }
            else
            {
                r[2].ud[0] = sx(r[19].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[0] = word(call, r[2].uw[0] + 0xe0);
                f[12] = bozo::fmul(call.ctx, f[20], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x15119c)) // fptosi
                    return;
            L15119c:
                r[16] = r[2];
            }
            r[1].ud[0] = sd(r[23].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[19].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[1] = word(call, r[2].uw[0] + 0xe4);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                f[12] = bozo::fmul(call.ctx, f[21], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1511d4)) // fptosi
                    return;
            L1511d4:
                r[17] = r[2];
            }
            else
            {
                r[2].ud[0] = sx(r[19].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[0] = word(call, r[2].uw[0] + 0xe4);
                f[12] = bozo::fmul(call.ctx, f[21], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1511f8)) // fptosi
                    return;
            L1511f8:
                r[17] = r[2];
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + r[30].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151244)) // sceVif1PkAddGsAD
                return;
        L151244:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L151248:
            r[3].ud[0] = sd(r[19].ud[0]) < 15 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x151130))
                    return;
                goto L151130;
            }
        }
        else
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L151444;
            }
            f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151290)) // LinerInterpolation
                return;
        L151290:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x15129c)) // fptosi
                return;
        L15129c:
            r[16] = r[2];
            f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, frameY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1512bc)) // LinerInterpolation
                return;
        L1512bc:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1512c8)) // fptosi
                return;
        L1512c8:
            r[17] = r[2];
            r[19].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
            r[2].ud[0] = 1;
            if (r[19].ud[0] == r[2].ud[0])
            {
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1512e8)) // fptosi
                    return;
            L1512e8:
                r[23] = r[2];
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x1512f8)) // fptosi
                    return;
            L1512f8:
                dword(call, call.sp()) = r[22].ud[0];
                r[4] = r[20];
                r[5] = r[16];
                r[6] = r[17];
                r[7] = r[23];
                r[8] = r[2];
                r[9] = r[18];
                r[10].ud[0] = 0x20;
                r[11] = r[19];
                if (call.callGuest(8, 0x150bb0, 0x151324)) // DrawMaru
                    return;
            L151324:
                goto L15173c;
            }
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x151338)) // fptosi
                return;
        L151338:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
            r[23].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x15134c)) // fptosi
                return;
        L15134c:
            r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            f[0] = r[19].uw[0];
            f[2] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x3fc00000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            f[12] = bozo::fadd(call.ctx, f[2], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x151380)) // fptosi
                return;
        L151380:
            dword(call, call.sp()) = r[22].ud[0];
            r[4] = r[20];
            r[5] = r[16];
            r[6] = r[17];
            r[7] = r[23];
            r[8] = r[2];
            r[9] = r[18];
            r[10].ud[0] = 0x20;
            r[11] = {};
            if (call.callGuest(8, 0x150bb0, 0x1513ac)) // DrawMaru
                return;
        L1513ac:
            f[0] = DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x3fc00000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fmul(call.ctx, f[0], f[1]);
            r[23].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fsub(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x1513e4)) // fptosi
                return;
        L1513e4:
            r[17] = r[2];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1513f4)) // fptosi
                return;
        L1513f4:
            r[30].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
            f[0] = r[19].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x151410)) // fptosi
                return;
        L151410:
            dword(call, call.sp()) = r[22].ud[0];
            r[5].ud[0] = sx(r[16].uw[0] + r[23].uw[0]);
            r[4] = r[20];
            r[6] = r[17];
            r[7] = r[30];
            r[8] = r[2];
            r[9] = r[18];
            r[10].ud[0] = 0x20;
            r[11] = {};
            if (call.callGuest(8, 0x150bb0, 0x15143c)) // DrawMaru
                return;
        L15143c:
            goto L15173c;
        L151444:
            f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151460)) // LinerInterpolation
                return;
        L151460:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x15146c)) // fptosi
                return;
        L15146c:
            r[16] = r[2];
            f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, frameY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x15148c)) // LinerInterpolation
                return;
        L15148c:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151498)) // fptosi
                return;
        L151498:
            r[17] = r[2];
            r[2].ud[0] = r[22].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 7;
            r[6].ud[0] = r[2].ud[0] | 0x145;
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x121028, 0x1514bc)) // sceVif1PkAddGsAD
                return;
        L1514bc:
            r[4] = r[20];
            r[5].ud[0] = 1;
            r[3].ud[0] = r[5].ud[0] << 32;
            r[2].ud[0] = 0x80bf;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0xbfbf;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x1514e0)) // sceVif1PkAddGsAD
                return;
        L1514e0:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1514ec)) // fptosi
                return;
        L1514ec:
            r[30] = r[2];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1514fc)) // fptosi
                return;
        L1514fc:
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 1));
            r[19].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
            r[3].ud[0] = sx(r[19].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
            r[3].ud[0] = r[3].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15154c)) // sceVif1PkAddGsAD
                return;
        L15154c:
            f[22] = 0;
            r[23] = {};
            goto L15166c;
        L15155c:
            f[0] = gpWord(call, -0x7e68);
            f[1] = bozo::fmul(call.ctx, f[0], f[22]);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x11d6b0, 0x151580)) // cosf
                return;
        L151580:
            f[20] = f[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x11d8a0, 0x151590)) // sinf
                return;
        L151590:
            f[21] = f[0];
            r[2].ud[0] = sx(r[23].uw[0] << 2);
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            r[2].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cf90f0;
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            f[0] = r[30].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1515fc)) // fptosi
                return;
        L1515fc:
            r[19] = r[2];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x15160c)) // fptosi
                return;
        L15160c:
            r[19].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[19].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
            r[3].ud[0] = r[3].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151650)) // sceVif1PkAddGsAD
                return;
        L151650:
            r[2].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cf8ff0;
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
            r[23].ud[0] = sx(r[23].uw[0] + 0x1);
        L15166c:
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[22], f[0]);
                call.leaveCondition(c);
                if (c)
                {
                    if (call.checkpoint(32, 0x15155c))
                        return;
                    goto L15155c;
                }
            }
            r[2].ud[0] = 0x3f800000;
            f[20] = r[2].uw[0];
            f[21] = 0;
            r[1].ud[0] = 0x1d00000;
            f[0] = randTbl2(call.ram).value0;
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            f[0] = r[30].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1516e8)) // fptosi
                return;
        L1516e8:
            r[19] = r[2];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1516f8)) // fptosi
                return;
        L1516f8:
            r[19].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[19].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
            r[3].ud[0] = r[3].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15173c)) // sceVif1PkAddGsAD
                return;
        }
    L15173c:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[21].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
                f[12] = bozo::ps2f::fromInt(f[0]);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailTipX, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                f[0] = r[2].uw[0];
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x151788)) // LinerInterpolation
                    return;
            L151788:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x151794)) // fptosi
                    return;
            L151794:
                r[16] = r[2];
                f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
                f[12] = bozo::ps2f::fromInt(f[0]);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseY, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                f[0] = r[2].uw[0];
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x1517c8)) // LinerInterpolation
                    return;
            L1517c8:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x1517d4)) // fptosi
                    return;
            L1517d4:
                r[17] = r[2];
                dword(call, call.sp()) = r[22].ud[0];
                r[5].ud[0] = sx(r[16].uw[0] - 0xa);
                r[6].ud[0] = sx(r[17].uw[0] - 0xa);
                r[4] = r[20];
                r[7].ud[0] = 0x14;
                r[8] = r[7];
                r[9] = r[18];
                r[10].ud[0] = 0x20;
                r[11] = {};
                if (call.callGuest(8, 0x150bb0, 0x151804)) // DrawMaru
                    return;
            L151804:
                f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
                f[12] = bozo::ps2f::fromInt(f[0]);
                f[0] = DC_FIELD(ClsMes, tailTipX, call.ram, r[21].uw[0]);
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x151820)) // LinerInterpolation
                    return;
            L151820:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x15182c)) // fptosi
                    return;
            L15182c:
                r[16] = r[2];
                f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
                f[12] = bozo::ps2f::fromInt(f[0]);
                f[0] = DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]);
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x15184c)) // LinerInterpolation
                    return;
            L15184c:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x151858)) // fptosi
                    return;
            L151858:
                r[17] = r[2];
                dword(call, call.sp()) = r[22].ud[0];
                r[5].ud[0] = sx(r[16].uw[0] - 0x5);
                r[6].ud[0] = sx(r[17].uw[0] - 0x5);
                r[4] = r[20];
                r[7].ud[0] = 0xa;
                r[8] = r[7];
                r[9] = r[18];
                r[10].ud[0] = 0x20;
                r[11] = {};
                if (call.callGuest(8, 0x150bb0, 0x151888)) // DrawMaru
                    return;
            L151888:
                goto L151a90;
            }
            r[2].ud[0] = r[22].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 7;
            r[6].ud[0] = r[2].ud[0] | 0x143;
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x121028, 0x1518b0)) // sceVif1PkAddGsAD
                return;
        L1518b0:
            r[4] = r[20];
            r[5].ud[0] = 1;
            r[3].ud[0] = r[5].ud[0] << 32;
            r[2].ud[0] = 0x80bf;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0xbfbf;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x1518d4)) // sceVif1PkAddGsAD
                return;
        L1518d4:
            f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, tailTipX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1518f0)) // LinerInterpolation
                return;
        L1518f0:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1518fc)) // fptosi
                return;
        L1518fc:
            r[16] = r[2];
            f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x15191c)) // LinerInterpolation
                return;
        L15191c:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151928)) // fptosi
                return;
        L151928:
            r[17] = r[2];
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151968)) // sceVif1PkAddGsAD
                return;
        L151968:
            f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, tailCorner0X, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151984)) // LinerInterpolation
                return;
        L151984:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151990)) // fptosi
                return;
        L151990:
            r[16] = r[2];
            f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, tailCorner0Y, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1519b0)) // LinerInterpolation
                return;
        L1519b0:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1519bc)) // fptosi
                return;
        L1519bc:
            r[17] = r[2];
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x1519fc)) // sceVif1PkAddGsAD
                return;
        L1519fc:
            f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, tailCorner1X, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151a18)) // LinerInterpolation
                return;
        L151a18:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151a24)) // fptosi
                return;
        L151a24:
            r[16] = r[2];
            f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]);
            f[12] = bozo::ps2f::fromInt(f[0]);
            f[0] = DC_FIELD(ClsMes, tailCorner1Y, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151a44)) // LinerInterpolation
                return;
        L151a44:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151a50)) // fptosi
                return;
        L151a50:
            r[17] = r[2];
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151a90)) // sceVif1PkAddGsAD
                return;
        }
    L151a90:
        f[22] = word(call, call.sp() + 0x18);
        f[21] = word(call, call.sp() + 0x14);
        f[20] = word(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x150f50, 0x151044, 0x151094, 0x1510b8, 0x1510d4, 0x1510e0, 0x151100, 0x15110c, 0x151120, 0x151178,
               0x15119c, 0x1511d4, 0x1511f8, 0x151244, 0x151130, 0x151290, 0x15129c, 0x1512bc, 0x1512c8, 0x1512e8,
               0x1512f8, 0x151324, 0x151338, 0x15134c, 0x151380, 0x1513ac, 0x1513e4, 0x1513f4, 0x151410, 0x15143c,
               0x151460, 0x15146c, 0x15148c, 0x151498, 0x1514bc, 0x1514e0, 0x1514ec, 0x1514fc, 0x15154c, 0x151580,
               0x151590, 0x1515fc, 0x15160c, 0x151650, 0x15155c, 0x1516e8, 0x1516f8, 0x15173c, 0x151788, 0x151794,
               0x1517c8, 0x1517d4, 0x151804, 0x151820, 0x15182c, 0x15184c, 0x151858, 0x151888, 0x1518b0, 0x1518d4,
               0x1518f0, 0x1518fc, 0x15191c, 0x151928, 0x151968, 0x151984, 0x151990, 0x1519b0, 0x1519bc, 0x1519fc,
               0x151a18, 0x151a24, 0x151a44, 0x151a50, 0x151a90);
    DC_REPLACED(0x150f50);
}
