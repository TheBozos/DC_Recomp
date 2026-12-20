// CWater::DrawVu1: the water's height field drawn (its rows and columns, its VU1 packet: the port draws the water
// natively from the same data, and the packet bytes are the ones the original writes in RAM).
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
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
            r[25].ud[0] = sx(DC_FIELD(CWater, visualVtable, call.ram, r[18].uw[0]));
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
        }
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x160f20, 0x160f48, 0x160f6c, 0x160f7c, 0x160f94, 0x160fe4, 0x160ff0, 0x160ffc, 0x16100c, 0x16103c,
               0x161070, 0x161084, 0x161094, 0x1610ac, 0x1610c4, 0x1610d0, 0x1610dc);

    // CWater::CheckClip(): it calls CFrame::GetWorldPosition, VectorMaxMin, MGClipBox.
    DC_ROUTINE(0x161100, "CheckClip__6CWaterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x161130: goto L161130;
        case 0x161148: goto L161148;
        case 0x161160: goto L161160;
        case 0x161178: goto L161178;
        case 0x161198: goto L161198;
        case 0x1611a4: goto L1611a4;
        default: break;
        }
        call.open(0xb0, saves);
        r[19] = r[4];
        r[4].ud[0] = sx(r[19].uw[0] + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(r[19].uw[0] + 0x20);
        if (call.callGuest(8, 0x128d60, 0x161130)) // CFrame::GetWorldPosition
            return;
    L161130:
        r[18].ud[0] = sx(call.sp() + 0x80);
        r[4].ud[0] = sx(r[19].uw[0] + 0xb0);
        r[5] = r[18];
        r[6].ud[0] = sx(r[19].uw[0] + 0x30);
        if (call.callGuest(8, 0x128d60, 0x161148)) // CFrame::GetWorldPosition
            return;
    L161148:
        r[17].ud[0] = sx(call.sp() + 0x90);
        r[4].ud[0] = sx(r[19].uw[0] + 0xb0);
        r[5] = r[17];
        r[6].ud[0] = sx(r[19].uw[0] + 0x40);
        if (call.callGuest(8, 0x128d60, 0x161160)) // CFrame::GetWorldPosition
            return;
    L161160:
        r[16].ud[0] = sx(call.sp() + 0xa0);
        r[4].ud[0] = sx(r[19].uw[0] + 0xb0);
        r[5] = r[16];
        r[6].ud[0] = sx(r[19].uw[0] + 0x50);
        if (call.callGuest(8, 0x128d60, 0x161178)) // CFrame::GetWorldPosition
            return;
    L161178:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[18];
        r[8] = r[17];
        r[9] = r[16];
        if (call.callGuest(8, 0x1230c0, 0x161198)) // VectorMaxMin
            return;
    L161198:
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x12ec80, 0x1611a4)) // MGClipBox
            return;
    L1611a4:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x161100, 0x161130, 0x161148, 0x161160, 0x161178, 0x161198, 0x1611a4);

    // CWater::Hamon(): a leaf (no calls).
    DC_ROUTINE(0x1611d0, "Hamon__6CWaterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x161240: goto L161240;
        case 0x161234: goto L161234;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[4].uw[0]));
        r[10].ud[0] = sx(DC_FIELD(CWater, heightsA, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == r[10].ud[0])
        {
            r[7].ud[0] = sx(DC_FIELD(CWater, heightsB, call.ram, r[4].uw[0]));
        }
        else
        {
            r[7] = r[10];
            r[10].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        }
        word(call, r[4].uw[0] + 0x8) = r[7].uw[0];
        f[0] = word(call, r[4].uw[0] + 0x94);
        f[3] = bozo::fmul(call.ctx, f[0], f[0]);
        r[3].ud[0] = 0x3f800000;
        f[2] = r[3].uw[0];
        r[3].ud[0] = 0x40000000;
        f[1] = r[3].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        f[0] = bozo::fsub(call.ctx, f[2], f[0]);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[4] = word(call, r[4].uw[0] + 0x98);
        r[5].ud[0] = 1;
        goto L1612bc;
    L161234:
        r[6].ud[0] = 1;
        goto L1612a4;
    L161240:
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[11].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[8].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        r[9].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
        r[11].ud[0] = sx(r[11].uw[0] << 2);
        f[1] = word(call, r[8].uw[0] - 0x4);
        f[0] = word(call, r[8].uw[0] + 0x4);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        r[3].ud[0] = sx(r[8].uw[0] + r[11].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        r[3].ud[0] = sx(r[8].uw[0] - r[11].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        f[1] = bozo::fmul(call.ctx, f[1], f[3]);
        f[6] = word(call, r[8].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[6]);
        f[5] = word(call, r[9].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[5]);
        call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[6], f[5]);
        f[0] = bozo::fmsub(call.ctx, call.ctx->facc, f[4], f[0]);
        word(call, r[9].uw[0]) = f[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1612a4:
        r[11].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[3].ud[0] = sx(r[11].uw[0] - 0x1);
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x161240))
                return;
            goto L161240;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1612bc:
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x161234))
                return;
            goto L161234;
        }
        return;
    }
    DC_RESUMES(0x1611d0, 0x161240, 0x161234);

    // CWater::SetVertex(float *, float *, float *, float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1612e0, "SetVertex__6CWaterFPfPfPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x161314: goto L161314;
        case 0x161324: goto L161324;
        case 0x161334: goto L161334;
        case 0x161344: goto L161344;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[4].ud[0] = sx(r[19].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x161314)) // sceVu0CopyVector
            return;
    L161314:
        r[4].ud[0] = sx(r[19].uw[0] + 0x30);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x161324)) // sceVu0CopyVector
            return;
    L161324:
        r[4].ud[0] = sx(r[19].uw[0] + 0x40);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x161334)) // sceVu0CopyVector
            return;
    L161334:
        r[4].ud[0] = sx(r[19].uw[0] + 0x50);
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x161344)) // sceVu0CopyVector
            return;
    L161344:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1612e0, 0x161314, 0x161324, 0x161334, 0x161344);

    // CWater::Shake(int, int, float): a leaf (no calls).
    DC_ROUTINE(0x161370, "Shake__6CWaterFiif", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[4].uw[0]));
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x161380; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[5].ud[0] = call.ctx->hi;
        r[7].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
        if (r[7].ud[0] == 0)
        {
            call.ctx->pc = 0x161398; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[6].ud[0] = call.ctx->hi;
        if (sd(r[5].ud[0]) <= 0)
        {
            r[5].ud[0] = 1;
        }
        if (sd(r[6].ud[0]) <= 0)
        {
            r[6].ud[0] = 1;
        }
        r[3].ud[0] = sx(r[3].uw[0] - 0x2);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5] = r[3];
        }
        r[3].ud[0] = sx(r[7].uw[0] - 0x2);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[6] = r[3];
        }
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[4].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[7].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[12]);
        word(call, r[3].uw[0]) = f[0];
        return;
    }

    // CWater::SetSize(int, int, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Align64,
    // CWater::CreateVUData, CDataAlloc2_1_::Alloc64.
    DC_ROUTINE(0x161410, "SetSize__6CWaterFiiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x161468: goto L161468;
        case 0x16147c: goto L16147c;
        case 0x161494: goto L161494;
        case 0x161524: goto L161524;
        case 0x16154c: goto L16154c;
        case 0x161560: goto L161560;
        case 0x161570: goto L161570;
        case 0x161588: goto L161588;
        default: break;
        }
        call.open(0x3b0, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2b0000;
            r[16].ud[0] = 0x2ab040;
        }
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[17].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[20].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4] = r[16];
        r[5] = r[20];
        if (call.callGuest(8, 0x1278a0, 0x161468)) // CDataAlloc2_1_::Alloc
            return;
    L161468:
        DC_FIELD(CWater, heightsA, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[5] = r[20];
        if (call.callGuest(8, 0x1278a0, 0x16147c)) // CDataAlloc2_1_::Alloc
            return;
    L16147c:
        DC_FIELD(CWater, heightsB, call.ram, r[19].uw[0]) = r[2].uw[0];
        DC_FIELD(CWater, rows, call.ram, r[19].uw[0]) = r[18].uw[0];
        DC_FIELD(CWater, columns, call.ram, r[19].uw[0]) = r[17].uw[0];
        r[4] = {};
        goto L1614b4;
    L161494:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(DC_FIELD(CWater, heightsB, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(DC_FIELD(CWater, heightsA, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1614b4:
        r[3].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[19].uw[0]));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x161494))
                return;
            goto L161494;
        }
        r[2].ud[0] = sx(DC_FIELD(CWater, heightsA, call.ram, r[19].uw[0]));
        DC_FIELD(CWater, heights, call.ram, r[19].uw[0]) = r[2].uw[0];
        word(call, call.sp() + 0x374) = 0;
        word(call, call.sp() + 0x370) = 0;
        word(call, call.sp() + 0x378) = 0;
        word(call, call.sp() + 0x37c) = 0;
        word(call, call.sp() + 0x380) = 0;
        word(call, call.sp() + 0x384) = 0;
        word(call, call.sp() + 0x38c) = 0;
        word(call, call.sp() + 0x388) = 0;
        word(call, call.sp() + 0x390) = 0;
        r[2].ud[0] = 0x437f0000;
        word(call, call.sp() + 0x394) = r[2].uw[0];
        r[2].ud[0] = 0xff;
        byte(call, call.sp() + 0x39a) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, call.sp() + 0x399) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, call.sp() + 0x398) = static_cast<uint8_t>(r[2].uw[0]);
        word(call, call.sp() + 0x3a0) = 0;
        DC_FIELD(CWater, vuDataBuilt, call.ram, r[19].uw[0]) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x127980, 0x161524)) // CDataAlloc2_1_::Align64
            return;
    L161524:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        DC_FIELD(CWater, vuDataA, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4] = r[19];
        r[5].ud[0] = sx(DC_FIELD(CWater, vuDataA, call.ram, r[19].uw[0]));
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1607e0, 0x16154c)) // CWater::CreateVUData
            return;
    L16154c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1278a0, 0x161560)) // CDataAlloc2_1_::Alloc
            return;
    L161560:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x127900, 0x161570)) // CDataAlloc2_1_::Alloc64
            return;
    L161570:
        DC_FIELD(CWater, vuDataB, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4] = r[19];
        r[5].ud[0] = sx(DC_FIELD(CWater, vuDataB, call.ram, r[19].uw[0]));
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1607e0, 0x161588)) // CWater::CreateVUData
            return;
    L161588:
        r[3].ud[0] = 1;
        DC_FIELD(CWater, vuDataBuilt, call.ram, r[19].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x3b0, saves);
    }
    DC_RESUMES(0x161410, 0x161468, 0x16147c, 0x161494, 0x161524, 0x16154c, 0x161560, 0x161570, 0x161588);
}
