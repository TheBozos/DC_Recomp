// CWater::DrawVu1: the water's height field drawn (its rows and columns, its VU1 packet: the port draws the water
// natively from the same data, and the packet bytes are the ones the original writes in RAM).
#include "dc/decomp/routine.h"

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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CWater::DrawVu1(RenderInfo *, sceVif1Packet *, ...): the water's packet built.
    DC_ROUTINE(0x160f20, "DrawVu1__6CWaterFP10RenderInfoP13sceVif1PacketP1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x160f48: goto L160f48;
        case 0x160f6c: goto L160f6c;
        case 0x160f7c: goto L160f7c;
        case 0x160f94: goto L160f94;
        case 0x160fe4: goto L160fe4;
        case 0x160ff0: goto L160ff0;
        case 0x160ffc: goto L160ffc;
        case 0x16100c: goto L16100c;
        case 0x16103c: goto L16103c;
        case 0x161070: goto L161070;
        case 0x161084: goto L161084;
        case 0x161094: goto L161094;
        case 0x1610ac: goto L1610ac;
        case 0x1610c4: goto L1610c4;
        case 0x1610d0: goto L1610d0;
        case 0x1610dc: goto L1610dc;
        default: break;
        }
        call.open(0x90, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (call.callGuest(8, 0x161100, 0x160f48)) // CWater::CheckClip
            return;
    L160f48:
        if (r[2].ud[0] == 0)
            goto L160f5c;
        r[2] = {};
        goto L1610e0;
    L160f5c:
        r[5] = {};
        goto L160ffc;
        if (call.callGuest(8, 0x120c80, 0x160f6c)) // sceVif1PkCnt
            return;
    L160f6c:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x160f7c)) // sceVif1PkOpenDirectCode
            return;
    L160f7c:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x160f94)) // sceVif1PkOpenGifTag
            return;
    L160f94:
        r[6].ud[0] = sx(call.sp() + 0x88);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0x88);
        r[3].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x89);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x89) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x160fe4)) // sceVif1PkAddGsAD
            return;
    L160fe4:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x160ff0)) // sceVif1PkCloseGifTag
            return;
    L160ff0:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x160ffc)) // sceVif1PkCloseDirectCode
            return;
    L160ffc:
        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1281b0, 0x16100c)) // C::GetLWMatrix
            return;
    L16100c:
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x64));
        r[4] = r[18];
        r[2].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c75520;
        if (call.callGuest(8, 0x1607e0, 0x16103c)) // CWater::CreateVUData
            return;
    L16103c:
        word(call, r[17].uw[0] + 0x324) = 0;
        r[4].ud[0] = sx(r[18].uw[0] + 0x70);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[7] = r[17];
        r[8].ud[0] = 0xf;
        r[9] = {};
        r[10] = {};
        r[11] = {};
        r[25].ud[0] = sx(word(call, r[18].uw[0] + 0x78));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
        if (call.callGuest(8, r[25].uw[0], 0x161070))
            return;
    L161070:
        r[17] = r[2];
        r[5] = {};
        goto L1610dc;
        if (call.callGuest(8, 0x120c80, 0x161084)) // sceVif1PkCnt
            return;
    L161084:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x161094)) // sceVif1PkOpenDirectCode
            return;
    L161094:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1610ac)) // sceVif1PkOpenGifTag
            return;
    L1610ac:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1610c4)) // sceVif1PkAddGsAD
            return;
    L1610c4:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x1610d0)) // sceVif1PkCloseGifTag
            return;
    L1610d0:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x1610dc)) // sceVif1PkCloseDirectCode
            return;
    L1610dc:
        r[2] = r[17];
    L1610e0:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x160f20, 0x160f48, 0x160f6c, 0x160f7c, 0x160f94, 0x160fe4, 0x160ff0, 0x160ffc, 0x16100c, 0x16103c,
               0x161070, 0x161084, 0x161094, 0x1610ac, 0x1610c4, 0x1610d0, 0x1610dc);
}
