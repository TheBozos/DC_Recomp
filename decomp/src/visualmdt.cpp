// CVisualMDTVu1::DrawVu1: a model's draw packet for VU1 (its matrices, its render info, the program;
// CVisualVu1::DrawVu1 builds the rest). The port draws the models natively from their MDT data (VU1 runs nothing);
// these build the same packet bytes the original writes in RAM.
#include "dc/decomp/ps2float.h"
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int CVisualMDTVu1::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built at a buffer.
    DC_ROUTINE(0x1360e0, "DrawVu1__13CVisualMDTVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x136160: goto L136160;
        case 0x136188: goto L136188;
        case 0x1361b0: goto L1361b0;
        default: break;
        }
        call.open(0xa0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[30] = r[11];
        r[23] = {};
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        DC_FIELD(CVisualMDTVu1, vuData, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CVisualMDTVu1, allocEachDraw, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = sx(DC_FIELD(CVisualMDTVu1, vuDataSize, call.ram, r[22].uw[0]));
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            if (call.callGuest(8, 0x127900, 0x136160)) // CDataAlloc2_1_::Alloc64
                return;
        L136160:
            DC_FIELD(CVisualMDTVu1, vuData, call.ram, r[22].uw[0]) = r[2].uw[0];
            goto L136188;
            r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CVisualMDTVu1, vuDataSize, call.ram, r[22].uw[0]));
            r[6].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = sx(DC_FIELD(CVisualMDTVu1, vuData, call.ram, r[22].uw[0]));
            r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
            if (call.callGuest(8, 0x1033b0, 0x136188)) // memcpy
                return;
        }
    L136188:
        r[4] = r[22];
        r[5] = r[21];
        r[6] = r[20];
        r[7] = r[19];
        r[8] = r[18];
        r[9] = r[17];
        r[10] = r[16];
        r[11] = r[30];
        if (call.callGuest(8, 0x135000, 0x1361b0)) // CVisualVu1::DrawVu1
            return;
    L1361b0:
        r[23].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        DC_FIELD(CVisualMDTVu1, vuData, call.ram, r[22].uw[0]) = r[2].uw[0];
        r[2] = r[23];
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1360e0, 0x136160, 0x136188, 0x1361b0);

    // int CVisualMDTVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, ...): the model's packet
    // built in a VIF1 packet.
    DC_ROUTINE(0x136200, "DrawVu1__13CVisualMDTVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x136224: goto L136224;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        DC_FIELD(CVisualMDTVu1, vuData, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x134bc0, 0x136224)) // CVisualVu1::DrawVu1
            return;
    L136224:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x136200, 0x136224);

    // SetVuData(int, P *, unsigned int, P *, P, P, i): a leaf (no calls).
    DC_ROUTINE(0x135970, "SetVuData__FiP1PUiP1P1P1P1i", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x135a00: goto L135a00;
        default: break;
        }
        r[3] = r[5];
        r[2].ud[0] = r[4].ud[0] | 0x8000;
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 4;
        if (r[11].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0x302d0000;
            r[2].ud[0] = r[2].ud[0] | 0xc000;
            word(call, r[3].uw[0] + 0x4) = r[2].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 0x8);
        }
        else
        {
            r[2].ud[0] = 0x302e0000;
            r[2].ud[0] = r[2].ud[0] | 0x4000;
            word(call, r[3].uw[0] + 0x4) = r[2].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 0x8);
        }
        r[2].ud[0] = 0x412;
        word(call, r[3].uw[0]) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x4) = 0;
        word(call, r[3].uw[0] + 0x8) = r[4].uw[0];
        word(call, r[3].uw[0] + 0xc) = r[11].uw[0];
        if (r[10].ud[0] != 0)
        {
            r[2].ud[0] = 0x100;
            word(call, r[3].uw[0] + 0x10) = r[2].uw[0];
        }
        else
        {
            word(call, r[3].uw[0] + 0x10) = 0;
        }
        r[2].ud[0] = sx(r[5].uw[0] + 0x20);
        r[11].ud[0] = sx(r[4].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[11].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + r[11].uw[0]);
        r[11].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
        r[12] = r[4];
        goto L135a74;
    L135a00:
        r[13].ud[0] = sx(word(call, r[6].uw[0]));
        r[13].ud[0] = sx(r[13].uw[0] << 4);
        r[13].ud[0] = sx(r[7].uw[0] + r[13].uw[0]);
        lq(call.ram, r[13].uw[0], &r[13]);
        sq(call.ram, r[2].uw[0], &r[13]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x10);
        r[13].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[13].ud[0] = sx(r[13].uw[0] << 4);
        r[13].ud[0] = sx(r[8].uw[0] + r[13].uw[0]);
        lq(call.ram, r[13].uw[0], &r[13]);
        sq(call.ram, r[3].uw[0], &r[13]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x10);
        r[13].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        r[13].ud[0] = sx(r[13].uw[0] << 4);
        r[13].ud[0] = sx(r[9].uw[0] + r[13].uw[0]);
        lq(call.ram, r[13].uw[0], &r[13]);
        sq(call.ram, r[5].uw[0], &r[13]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[6].ud[0] = sx(r[6].uw[0] + 0xc);
        if (r[10].ud[0] != 0)
        {
            r[13].ud[0] = sx(word(call, r[6].uw[0]));
            r[13].ud[0] = sx(r[13].uw[0] << 4);
            r[13].ud[0] = sx(r[10].uw[0] + r[13].uw[0]);
            lq(call.ram, r[13].uw[0], &r[13]);
            sq(call.ram, r[11].uw[0], &r[13]);
            r[11].ud[0] = sx(r[11].uw[0] + 0x10);
            r[6].ud[0] = sx(r[6].uw[0] + 0x4);
        }
        r[12].ud[0] = sx(r[12].uw[0] - 0x1);
    L135a74:
        if (sd(r[12].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x135a00))
                return;
            goto L135a00;
        }
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        if (r[10].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        }
        return;
    }
    DC_RESUMES(0x135970, 0x135a00);

    // CVisualMDTVu1::RemakeData(unsigned int *): it calls CVisualVu1::CreateVUdataFromMDTRemake.
    DC_ROUTINE(0x136240, "RemakeData__13CVisualMDTVu1FPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13627c: goto L13627c;
        default: break;
        }
        call.open(0x10, saves);
        r[6].ud[0] = sx(DC_FIELD(CVisualMDTVu1, mdtData, call.ram, r[4].uw[0]));
        if (r[6].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(gpWord(call, -0x7440));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
            r[7].ud[0] = 1;
            if (call.callGuest(8, 0x135e50, 0x13627c)) // CVisualVu1::CreateVUdataFromMDTRemake
                return;
        }
    L13627c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x136240, 0x13627c);

    // CVisualShadow::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_ROUTINE(0x1363e0, "DrawVu1__13CVisualShadowFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x136458: goto L136458;
        case 0x136484: goto L136484;
        case 0x136494: goto L136494;
        case 0x1364cc: goto L1364cc;
        case 0x1364f0: goto L1364f0;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[4];
        r[23] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[30] = r[8];
        word(call, call.sp() + 0xac) = r[9].uw[0];
        word(call, call.sp() + 0xa8) = r[10].uw[0];
        word(call, call.sp() + 0xa4) = r[11].uw[0];
        r[19] = {};
        r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x320));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[20].ud[0] = sx(DC_FIELD(CVisualShadow, vuBuffer0, call.ram, r[18].uw[0]));
            r[21].ud[0] = sx(DC_FIELD(CVisualShadow, vuBuffer1, call.ram, r[18].uw[0]));
            r[22].ud[0] = sx(DC_FIELD(CVisualShadow, vuDataSize, call.ram, r[18].uw[0]));
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            if (call.callGuest(8, 0x127980, 0x136458)) // CDataAlloc2_1_::Align64
                return;
        L136458:
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[18];
            r[6].ud[0] = sx(DC_FIELD(CVisualShadow, mdtData, call.ram, r[18].uw[0]));
            r[7] = r[16];
            r[8] = r[17];
            if (call.callGuest(8, 0x136890, 0x136484)) // CVisualShadow::CreateVUdataShadowCLIP
                return;
        L136484:
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            r[5] = r[2];
            if (call.callGuest(8, 0x1278a0, 0x136494)) // CDataAlloc2_1_::Alloc
                return;
        L136494:
            r[2].ud[0] = sx(DC_FIELD(CVisualShadow, vuData, call.ram, r[18].uw[0]));
            DC_FIELD(CVisualShadow, vuBuffer0, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CVisualShadow, vuData, call.ram, r[18].uw[0]));
            DC_FIELD(CVisualShadow, vuBuffer1, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[4] = r[18];
            r[5] = r[23];
            r[6] = r[17];
            r[7] = r[16];
            r[8] = r[30];
            r[9].ud[0] = sx(word(call, call.sp() + 0xac));
            r[10].ud[0] = sx(word(call, call.sp() + 0xa8));
            r[11].ud[0] = sx(word(call, call.sp() + 0xa4));
            if (call.callGuest(8, 0x136200, 0x1364cc)) // CVisualMDTVu1::DrawVu1
                return;
        L1364cc:
            r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            DC_FIELD(CVisualShadow, vuBuffer0, call.ram, r[18].uw[0]) = r[20].uw[0];
            DC_FIELD(CVisualShadow, vuBuffer1, call.ram, r[18].uw[0]) = r[21].uw[0];
            DC_FIELD(CVisualShadow, vuDataSize, call.ram, r[18].uw[0]) = r[22].uw[0];
            r[2] = r[19];
        }
        else
        {
            if (call.callGuest(8, 0x136200, 0x1364f0)) // CVisualMDTVu1::DrawVu1
                return;
        }
    L1364f0:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1363e0, 0x136458, 0x136484, 0x136494, 0x1364cc, 0x1364f0);

    // CVisualShadow::RemakeData(unsigned int *): it calls CVisualShadow::CreateVUdataShadow.
    DC_ROUTINE(0x136840, "RemakeData__13CVisualShadowFPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x136878: goto L136878;
        default: break;
        }
        call.open(0x10, saves);
        r[6].ud[0] = sx(DC_FIELD(CVisualShadow, mdtData, call.ram, r[4].uw[0]));
        if (r[6].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(gpWord(call, -0x7440));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
            if (call.callGuest(8, 0x136530, 0x136878)) // CVisualShadow::CreateVUdataShadow
                return;
        }
    L136878:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x136840, 0x136878);

    // CVisualShadow::CreateVUdataShadowCLIP(unsigned int *, unsigned int *, RenderInfo *, float (*)[4]): it calls
    // sceVu0TransposeMatrix, sceVu0ApplyMatrix, MulMatrix, sceVu0Normalize, sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0DropShadowMatrix, sceVu0CopyMatrix and others.
    DC_ROUTINE(0x136890, "CreateVUdataShadowCLIP__13CVisualShadowFPUiPUiP10RenderInfoPA4_f", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13691c: goto L13691c;
        case 0x136930: goto L136930;
        case 0x136944: goto L136944;
        case 0x136958: goto L136958;
        case 0x13696c: goto L13696c;
        case 0x13697c: goto L13697c;
        case 0x13698c: goto L13698c;
        case 0x13699c: goto L13699c;
        case 0x1369c8: goto L1369c8;
        case 0x136a60: goto L136a60;
        case 0x136a80: goto L136a80;
        case 0x136a94: goto L136a94;
        case 0x136aa8: goto L136aa8;
        case 0x136abc: goto L136abc;
        case 0x136ad0: goto L136ad0;
        case 0x136b08: goto L136b08;
        case 0x136b40: goto L136b40;
        case 0x136b60: goto L136b60;
        case 0x136b70: goto L136b70;
        case 0x136bf8: goto L136bf8;
        case 0x136c10: goto L136c10;
        case 0x136bd8: goto L136bd8;
        case 0x136f4c: goto L136f4c;
        case 0x136f60: goto L136f60;
        case 0x136f74: goto L136f74;
        case 0x136f84: goto L136f84;
        case 0x137074: goto L137074;
        case 0x13708c: goto L13708c;
        case 0x1370a0: goto L1370a0;
        case 0x1370b4: goto L1370b4;
        case 0x1370c8: goto L1370c8;
        case 0x1370dc: goto L1370dc;
        case 0x1370f0: goto L1370f0;
        case 0x137104: goto L137104;
        case 0x136ec4: goto L136ec4;
        case 0x136db8: goto L136db8;
        case 0x136d88: goto L136d88;
        case 0x136c30: goto L136c30;
        default: break;
        }
        call.open(0x560, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        word(call, call.sp() + 0x1bc) = r[4].uw[0];
        r[17] = r[5];
        r[19] = r[6];
        r[16] = r[7];
        r[18] = r[8];
        if (r[19].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            f[0] = word(call, r[16].uw[0] + 0x110);
            word(call, call.sp() + 0x250) = f[0];
            f[0] = word(call, r[16].uw[0] + 0x120);
            word(call, call.sp() + 0x254) = f[0];
            f[0] = word(call, r[16].uw[0] + 0x130);
            word(call, call.sp() + 0x258) = f[0];
            word(call, call.sp() + 0x25c) = 0;
            r[4].ud[0] = sx(call.sp() + 0x2f0);
            r[5] = r[18];
            if (call.callGuest(8, 0x121680, 0x13691c)) // sceVu0TransposeMatrix
                return;
        L13691c:
            r[4].ud[0] = sx(call.sp() + 0x240);
            r[5].ud[0] = sx(call.sp() + 0x2f0);
            r[6].ud[0] = sx(call.sp() + 0x250);
            if (call.callGuest(8, 0x121588, 0x136930)) // sceVu0ApplyMatrix
                return;
        L136930:
            r[4].ud[0] = sx(call.sp() + 0x330);
            r[5].ud[0] = sx(r[16].uw[0] + 0x10);
            r[6] = r[18];
            if (call.callGuest(8, 0x1235d0, 0x136944)) // MulMatrix
                return;
        L136944:
            r[4].ud[0] = sx(call.sp() + 0x260);
            r[5].ud[0] = sx(r[16].uw[0] + 0x10);
            r[6].ud[0] = sx(call.sp() + 0x250);
            if (call.callGuest(8, 0x121588, 0x136958)) // sceVu0ApplyMatrix
                return;
        L136958:
            r[4].ud[0] = sx(call.sp() + 0x2b0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x230);
            r[6].ud[0] = sx(call.sp() + 0x330);
            if (call.callGuest(8, 0x1235d0, 0x13696c)) // MulMatrix
                return;
        L13696c:
            r[4].ud[0] = sx(call.sp() + 0x260);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x13697c)) // sceVu0Normalize
                return;
        L13697c:
            r[4].ud[0] = sx(call.sp() + 0x3b0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x2b0);
            if (call.callGuest(8, 0x121830, 0x13698c)) // sceVu0CopyVector
                return;
        L13698c:
            r[4].ud[0] = sx(call.sp() + 0x3c0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x2c0);
            if (call.callGuest(8, 0x121830, 0x13699c)) // sceVu0CopyVector
                return;
        L13699c:
            f[0] = word(call, r[16].uw[0] + 0x110);
            word(call, call.sp() + 0x3d0) = f[0];
            f[0] = word(call, r[16].uw[0] + 0x120);
            word(call, call.sp() + 0x3d4) = f[0];
            f[0] = word(call, r[16].uw[0] + 0x130);
            word(call, call.sp() + 0x3d8) = f[0];
            word(call, call.sp() + 0x3dc) = 0;
            r[4].ud[0] = sx(call.sp() + 0x3c0);
            r[5].ud[0] = sx(call.sp() + 0x3b0);
            if (call.callGuest(8, 0x121620, 0x1369c8)) // sceVu0InnerProduct
                return;
        L1369c8:
            f[1] = 0;
            {
                const bool c = bozo::ps2f::eq(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L136a28;
            }
            f[1] = word(call, call.sp() + 0x3b0);
            f[2] = gpWord(call, -0x7f80);
            f[0] = word(call, call.sp() + 0x3c0);
            f[0] = bozo::fmul(call.ctx, f[2], f[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x3b0) = f[0];
            f[1] = word(call, call.sp() + 0x3b4);
            f[0] = word(call, call.sp() + 0x3c4);
            f[0] = bozo::fmul(call.ctx, f[2], f[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x3b4) = f[0];
            f[1] = word(call, call.sp() + 0x3b8);
            f[0] = word(call, call.sp() + 0x3c8);
            f[0] = bozo::fmul(call.ctx, f[2], f[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x3b8) = f[0];
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
        L136a28:
            r[2].ud[0] = 0x3f800000;
            f[1] = r[2].uw[0];
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[1] = word(call, call.sp() + 0x3c0);
            f[20] = bozo::fmul(call.ctx, f[1], f[0]);
            f[1] = word(call, call.sp() + 0x3c4);
            f[21] = bozo::fmul(call.ctx, f[1], f[0]);
            f[1] = word(call, call.sp() + 0x3c8);
            f[22] = bozo::fmul(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(call.sp() + 0x3d0);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x136a60)) // sceVu0Normalize
                return;
        L136a60:
            r[4].ud[0] = sx(call.sp() + 0x270);
            r[5].ud[0] = sx(call.sp() + 0x3d0);
            f[12] = f[20];
            f[13] = f[21];
            f[14] = f[22];
            r[6] = {};
            if (call.callGuest(8, 0x121e98, 0x136a80)) // sceVu0DropShadowMatrix
                return;
        L136a80:
            r[4].ud[0] = sx(call.sp() + 0x270);
            r[5] = r[4];
            r[6] = r[18];
            if (call.callGuest(8, 0x1235d0, 0x136a94)) // MulMatrix
                return;
        L136a94:
            r[4].ud[0] = sx(call.sp() + 0x370);
            r[5].ud[0] = sx(r[16].uw[0] + 0x10);
            r[6].ud[0] = sx(call.sp() + 0x270);
            if (call.callGuest(8, 0x1235d0, 0x136aa8)) // MulMatrix
                return;
        L136aa8:
            r[4].ud[0] = sx(call.sp() + 0x270);
            r[5].ud[0] = sx(r[16].uw[0] + 0x230);
            r[6].ud[0] = sx(call.sp() + 0x370);
            if (call.callGuest(8, 0x1235d0, 0x136abc)) // MulMatrix
                return;
        L136abc:
            r[4].ud[0] = sx(call.sp() + 0x1c0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x10);
            r[6] = r[18];
            if (call.callGuest(8, 0x1235d0, 0x136ad0)) // MulMatrix
                return;
        L136ad0:
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250ef0;
            r[4].ud[0] = sx(call.sp() + 0x3f0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250f00;
            r[5].ud[0] = sx(call.sp() + 0x400);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            f[0] = word(call, r[16].uw[0] + 0x1c8);
            word(call, call.sp() + 0x408) = f[0];
            if (call.callGuest(8, 0x121620, 0x136b08)) // sceVu0InnerProduct
                return;
        L136b08:
            r[2].ud[0] = 0x3f800000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[0] = word(call, call.sp() + 0x3f0);
            f[20] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = word(call, call.sp() + 0x3f4);
            f[21] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = word(call, call.sp() + 0x3f8);
            f[22] = bozo::fmul(call.ctx, f[0], f[1]);
            r[4].ud[0] = sx(call.sp() + 0x3e0);
            r[5].ud[0] = sx(call.sp() + 0x260);
            if (call.callGuest(8, 0x121648, 0x136b40)) // sceVu0Normalize
                return;
        L136b40:
            r[4].ud[0] = sx(call.sp() + 0x200);
            r[5].ud[0] = sx(call.sp() + 0x3e0);
            f[12] = f[20];
            f[13] = f[21];
            f[14] = f[22];
            r[6] = {};
            if (call.callGuest(8, 0x121e98, 0x136b60)) // sceVu0DropShadowMatrix
                return;
        L136b60:
            r[4].ud[0] = sx(call.sp() + 0x1c0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x230);
            if (call.callGuest(8, 0x121840, 0x136b70)) // sceVu0CopyMatrix
                return;
        L136b70:
            r[2].ud[0] = 1;
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            r[18] = {};
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250f10;
            r[3].ud[0] = sx(call.sp() + 0x410);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x1bc));
            word(call, r[2].uw[0] + 0x18) = r[17].uw[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x28));
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
            r[23].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[1].ud[0] = 0x70000000;
            r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, call.sp() + 0x100) = r[2].uw[0];
            r[20] = {};
            goto L136c14;
        L136bd8:
            r[21].ud[0] = sx(r[20].uw[0] << 4);
            r[1].ud[0] = 0x70000000;
            r[4].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
            r[22].ud[0] = sx(r[23].uw[0] + r[21].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x330);
            r[6] = r[22];
            if (call.callGuest(8, 0x121588, 0x136bf8)) // sceVu0ApplyMatrix
                return;
        L136bf8:
            r[2].ud[0] = sx(word(call, call.sp() + 0x100));
            r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x370);
            r[6] = r[22];
            if (call.callGuest(8, 0x121588, 0x136c10)) // sceVu0ApplyMatrix
                return;
        L136c10:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L136c14:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
            r[2].ud[0] = r[20].ud[0] < r[2].ud[0] ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x136bd8))
                    return;
                goto L136bd8;
            }
            r[19] = {};
            goto L137378;
        L136c30:
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0x2);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x50000000;
            r[3].ud[0] = r[2].ud[0] | 0x2;
            r[2].ud[0] = sx(r[18].uw[0] + 0x3);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0x8001;
            r[2].ud[0] = sx(r[18].uw[0] + 0x4);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x102e0000;
            r[3].ud[0] = r[2].ud[0] | 0x8000;
            r[2].ud[0] = sx(r[18].uw[0] + 0x5);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0xe;
            r[2].ud[0] = sx(r[18].uw[0] + 0x6);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x7);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            if (r[19].ud[0] == 0)
            {
                r[3].ud[0] = 0x68;
                r[2].ud[0] = sx(r[18].uw[0] + 0x8);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x80;
                r[2].ud[0] = sx(r[18].uw[0] + 0x9);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x42;
                r[2].ud[0] = sx(r[18].uw[0] + 0xa);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[2].ud[0] = sx(r[18].uw[0] + 0xb);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = 0;
                r[18].ud[0] = sx(r[18].uw[0] + 0xc);
            }
            else
            {
                r[3].ud[0] = 0x62;
                r[2].ud[0] = sx(r[18].uw[0] + 0x8);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x80;
                r[2].ud[0] = sx(r[18].uw[0] + 0x9);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x42;
                r[2].ud[0] = sx(r[18].uw[0] + 0xa);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[2].ud[0] = sx(r[18].uw[0] + 0xb);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = 0;
                r[18].ud[0] = sx(r[18].uw[0] + 0xc);
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
            r[20].ud[0] = sx(r[2].uw[0] + 0x10);
            word(call, call.sp() + 0xc0) = 0;
            goto L137360;
        L136d88:
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            word(call, call.sp() + 0x110) = r[2].uw[0];
            r[20].ud[0] = sx(r[20].uw[0] + 0xc);
            word(call, call.sp() + 0x120) = 0;
            word(call, call.sp() + 0x130) = 0;
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250f20;
            r[3].ud[0] = sx(call.sp() + 0x420);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            goto L137328;
        L136db8:
            r[30] = {};
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0x2);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0x3);
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            r[2].ud[0] = 0x6c000000;
            r[3].ud[0] = r[2].ud[0] | 0x8000;
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x4);
            word(call, call.sp() + 0x150) = r[2].uw[0];
            r[3].ud[0] = 0x8000;
            r[2].ud[0] = sx(word(call, call.sp() + 0x150));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x20220000;
            r[3].ud[0] = r[2].ud[0] | 0xc000;
            r[2].ud[0] = sx(r[18].uw[0] + 0x5);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0x41;
            r[2].ud[0] = sx(r[18].uw[0] + 0x6);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x7);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[3].ud[0] = 0 < r[19].ud[0] ? 1 : 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0x8);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x9);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0xa);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[18].uw[0] + 0xb);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[18].ud[0] = sx(r[18].uw[0] + 0xc);
            r[30].ud[0] = sx(r[30].uw[0] + 0x2);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[21].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[22] = {};
            word(call, call.sp() + 0x140) = 0;
            goto L1371f4;
        L136ec4:
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[4].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x18));
            word(call, call.sp() + 0x170) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            word(call, call.sp() + 0x420) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x14));
            word(call, call.sp() + 0x424) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x20));
            word(call, call.sp() + 0x428) = r[2].uw[0];
            r[2].ud[0] = sx(r[3].uw[0] << 4);
            word(call, call.sp() + 0x180) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x180));
            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, (r[21].uw[0] + 0x10), &r[2]);
            r[2].ud[0] = sx(r[4].uw[0] << 4);
            word(call, call.sp() + 0x190) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x190));
            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, (r[21].uw[0] + 0x20), &r[2]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x170));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            word(call, call.sp() + 0x1a0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x1a0));
            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, (r[21].uw[0] + 0x30), &r[2]);
            r[5].ud[0] = sx(r[21].uw[0] + 0x20);
            r[6].ud[0] = sx(r[21].uw[0] + 0x10);
            r[4].ud[0] = sx(call.sp() + 0x440);
            if (call.callGuest(8, 0x1217b8, 0x136f4c)) // sceVu0SubVector
                return;
        L136f4c:
            r[5].ud[0] = sx(r[21].uw[0] + 0x30);
            r[6].ud[0] = sx(r[21].uw[0] + 0x10);
            r[4].ud[0] = sx(call.sp() + 0x450);
            if (call.callGuest(8, 0x1217b8, 0x136f60)) // sceVu0SubVector
                return;
        L136f60:
            r[4].ud[0] = sx(call.sp() + 0x430);
            r[5].ud[0] = sx(call.sp() + 0x440);
            r[6].ud[0] = sx(call.sp() + 0x450);
            if (call.callGuest(8, 0x121600, 0x136f74)) // sceVu0OuterProduct
                return;
        L136f74:
            r[4].ud[0] = sx(call.sp() + 0x430);
            r[5].ud[0] = sx(call.sp() + 0x240);
            if (call.callGuest(8, 0x121620, 0x136f84)) // sceVu0InnerProduct
                return;
        L136f84:
            f[1] = 0;
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1371d8;
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0x170));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, (r[21].uw[0] + 0x40), &r[2]);
            r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            r[2].ud[0] = sx(call.sp() + 0x420);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x180));
            r[1].ud[0] = 0x70000000;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            lq(call.ram, r[4].uw[0], &r[2]);
            r[5].ud[0] = sx(call.sp() + 0x460);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x190));
            r[1].ud[0] = 0x70000000;
            r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(call.sp() + 0x470);
            sq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x1a0));
            r[1].ud[0] = 0x70000000;
            r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(call.sp() + 0x480);
            sq(call.ram, r[2].uw[0], &r[3]);
            lq(call.ram, r[4].uw[0], &r[3]);
            r[2].ud[0] = sx(call.sp() + 0x490);
            sq(call.ram, r[2].uw[0], &r[3]);
            r[3].ud[0] = sx(word(call, call.sp() + 0x100));
            r[2].ud[0] = sx(word(call, call.sp() + 0x180));
            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            lq(call.ram, r[4].uw[0], &r[2]);
            r[6].ud[0] = sx(call.sp() + 0x4f0);
            sq(call.ram, r[6].uw[0], &r[2]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x190));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(call.sp() + 0x500);
            sq(call.ram, r[2].uw[0], &r[3]);
            r[3].ud[0] = sx(word(call, call.sp() + 0x100));
            r[2].ud[0] = sx(word(call, call.sp() + 0x1a0));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(call.sp() + 0x510);
            sq(call.ram, r[2].uw[0], &r[3]);
            lq(call.ram, r[4].uw[0], &r[3]);
            r[2].ud[0] = sx(call.sp() + 0x520);
            sq(call.ram, r[2].uw[0], &r[3]);
            r[4].ud[0] = sx(call.sp() + 0x4a0);
            f[12] = word(call, r[16].uw[0] + 0x1c8);
            if (call.callGuest(8, 0x137440, 0x137074)) // scissior
                return;
        L137074:
            word(call, call.sp() + 0x16c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x530);
            r[5].ud[0] = sx(call.sp() + 0x4b0);
            r[6].ud[0] = sx(call.sp() + 0x4a0);
            if (call.callGuest(8, 0x1217b8, 0x13708c)) // sceVu0SubVector
                return;
        L13708c:
            r[4].ud[0] = sx(call.sp() + 0x540);
            r[5].ud[0] = sx(call.sp() + 0x4c0);
            r[6].ud[0] = sx(call.sp() + 0x4a0);
            if (call.callGuest(8, 0x1217b8, 0x1370a0)) // sceVu0SubVector
                return;
        L1370a0:
            r[6].ud[0] = sx(call.sp() + 0x4a0);
            r[4].ud[0] = sx(call.sp() + 0x460);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x121588, 0x1370b4)) // sceVu0ApplyMatrix
                return;
        L1370b4:
            r[4].ud[0] = sx(call.sp() + 0x470);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            r[6].ud[0] = sx(call.sp() + 0x4b0);
            if (call.callGuest(8, 0x121588, 0x1370c8)) // sceVu0ApplyMatrix
                return;
        L1370c8:
            r[4].ud[0] = sx(call.sp() + 0x480);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            r[6].ud[0] = sx(call.sp() + 0x4c0);
            if (call.callGuest(8, 0x121588, 0x1370dc)) // sceVu0ApplyMatrix
                return;
        L1370dc:
            r[6].ud[0] = sx(call.sp() + 0x4d0);
            r[4].ud[0] = sx(call.sp() + 0x490);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x121588, 0x1370f0)) // sceVu0ApplyMatrix
                return;
        L1370f0:
            r[6].ud[0] = sx(call.sp() + 0x4e0);
            r[4].ud[0] = sx(call.sp() + 0x4a0);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x121588, 0x137104)) // sceVu0ApplyMatrix
                return;
        L137104:
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250f30;
            r[3].ud[0] = sx(call.sp() + 0x550);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = sx(word(call, call.sp() + 0x16c));
            word(call, call.sp() + 0x550) = r[2].uw[0];
            r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 4;
                word(call, call.sp() + 0x550) = r[2].uw[0];
                r[2].ud[0] = 3;
                word(call, call.sp() + 0x554) = r[2].uw[0];
            }
            if (r[19].ud[0] != 0)
            {
                word(call, call.sp() + 0x550) = 0;
                word(call, call.sp() + 0x554) = 0;
            }
            r[2].ud[0] = sx(call.sp() + 0x550);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, (r[21].uw[0] + 0x50), &r[2]);
            if (r[19].ud[0] == 0)
            {
                r[2].ud[0] = sx(call.sp() + 0x4a0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x60), &r[2]);
                r[2].ud[0] = sx(call.sp() + 0x490);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x70), &r[2]);
                r[2].ud[0] = sx(call.sp() + 0x480);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x80), &r[2]);
                r[2].ud[0] = sx(call.sp() + 0x470);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x90), &r[2]);
                r[2].ud[0] = sx(call.sp() + 0x460);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0xa0), &r[2]);
                r[21].ud[0] = sx(r[21].uw[0] + 0xb0);
            }
            else
            {
                r[3].ud[0] = sx(call.sp() + 0x460);
                lq(call.ram, r[3].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x60), &r[2]);
                lq(call.ram, r[3].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x70), &r[2]);
                lq(call.ram, r[3].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x80), &r[2]);
                lq(call.ram, r[3].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0x90), &r[2]);
                lq(call.ram, r[3].uw[0], &r[2]);
                sq(call.ram, (r[21].uw[0] + 0xa0), &r[2]);
                r[21].ud[0] = sx(r[21].uw[0] + 0xb0);
            }
        L1371d8:
            r[2].ud[0] = sx(word(call, call.sp() + 0x140));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, call.sp() + 0x140) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x130));
            r[2].ud[0] = sx(r[2].uw[0] + 0x3);
            word(call, call.sp() + 0x130) = r[2].uw[0];
            r[20].ud[0] = sx(r[20].uw[0] + 0x24);
        L1371f4:
            r[2].ud[0] = sx(word(call, call.sp() + 0x140));
            r[1].ud[0] = sd(r[2].ud[0]) < 12 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0x130));
                r[2].ud[0] = sx(word(call, call.sp() + 0x110));
                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x136ec4))
                        return;
                    goto L136ec4;
                }
            }
            if (sd(r[22].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[22].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[30].ud[0] = sx(r[30].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, call.sp() + 0x150));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                r[2].ud[0] = r[2].ud[0] | r[22].ud[0];
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(r[30].uw[0] << 16);
                r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(r[18].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = 0;
                r[2].ud[0] = sx(r[18].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = 0;
                r[2].ud[0] = sx(r[18].uw[0] + 0x2);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = 0;
                r[2].ud[0] = sx(word(call, call.sp() + 0x120));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x14000000;
                        r[2].ud[0] = sx(r[18].uw[0] + 0x3);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[18].ud[0] = sx(r[18].uw[0] + 0x4);
                        word(call, call.sp() + 0xb0) = 0;
                    }
                    else
                    {
                        r[2].ud[0] = 0x14000000;
                        r[3].ud[0] = r[2].ud[0] | 0x1;
                        r[2].ud[0] = sx(r[18].uw[0] + 0x3);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[18].ud[0] = sx(r[18].uw[0] + 0x4);
                    }
                    r[2].ud[0] = 1;
                    word(call, call.sp() + 0x120) = r[2].uw[0];
                    goto L137328;
                }
                r[3].ud[0] = 0x17000000;
                r[2].ud[0] = sx(r[18].uw[0] + 0x3);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[18].ud[0] = sx(r[18].uw[0] + 0x4);
            }
            else
            {
                r[18].ud[0] = sx(r[18].uw[0] - 0xc);
            }
        L137328:
            r[3].ud[0] = sx(word(call, call.sp() + 0x130));
            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x136db8))
                    return;
                goto L136db8;
            }
            r[2].ud[0] = sx(call.sp() + 0x410);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            sq(call.ram, r[2].uw[0], &r[3]);
            r[18].ud[0] = sx(r[18].uw[0] + 0x4);
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
        L137360:
            r[3].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x136d88))
                    return;
                goto L136d88;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L137378:
            r[2].ud[0] = sd(r[19].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x136c30))
                    return;
                goto L136c30;
            }
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 2));
            r[2].ud[0] = sx(word(call, call.sp() + 0x1bc));
            word(call, r[2].uw[0] + 0x1c) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1c));
        }
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x560, saves);
    }
    DC_RESUMES(0x136890, 0x13691c, 0x136930, 0x136944, 0x136958, 0x13696c, 0x13697c, 0x13698c, 0x13699c, 0x1369c8,
               0x136a60, 0x136a80, 0x136a94, 0x136aa8, 0x136abc, 0x136ad0, 0x136b08, 0x136b40, 0x136b60, 0x136b70,
               0x136bf8, 0x136c10, 0x136bd8, 0x136f4c, 0x136f60, 0x136f74, 0x136f84, 0x137074, 0x13708c, 0x1370a0,
               0x1370b4, 0x1370c8, 0x1370dc, 0x1370f0, 0x137104, 0x136ec4, 0x136db8, 0x136d88, 0x136c30);

    // CVisualVu1::CreateVUdataFromMDT(unsigned int *, unsigned int *, int, int): it calls
    // CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0, SetMaterial, SetVuData.
    DC_ROUTINE(0x135aa0, "CreateVUdataFromMDT__10CVisualVu1FPUiPUiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x135bc4: goto L135bc4;
        case 0x135bdc: goto L135bdc;
        case 0x135bf4: goto L135bf4;
        case 0x135c10: goto L135c10;
        case 0x135c28: goto L135c28;
        case 0x135cd0: goto L135cd0;
        case 0x135c48: goto L135c48;
        case 0x135b7c: goto L135b7c;
        default: break;
        }
        call.open(0x140, saves);
        word(call, call.sp() + 0x12c) = r[4].uw[0];
        r[22] = r[5];
        r[2].ud[0] = 1;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[17] = {};
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250ec0;
        r[3].ud[0] = sx(call.sp() + 0x130);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_FIELD(CVisualVu1, vuData, call.ram, r[4].uw[0]) = r[22].uw[0];
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
        r[3].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x18));
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x30));
        r[2].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        if (sd(r[4].ud[0]) <= 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            word(call, call.sp() + 0xe0) = r[2].uw[0];
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x20));
        r[19].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        if (sd(r[2].ud[0]) <= 0)
        {
            r[18].ud[0] = 3;
            r[19] = {};
        }
        else
        {
            r[18].ud[0] = 4;
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x38));
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0xf0) = r[2].uw[0];
        r[21].ud[0] = sx(r[3].uw[0] + 0x10);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        word(call, call.sp() + 0x100) = r[2].uw[0];
        r[16] = {};
        goto L135df4;
    L135b7c:
        r[20].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        word(call, call.sp() + 0x110) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[21].uw[0] + 0x8));
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
        r[30].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[21].ud[0] = sx(r[21].uw[0] + 0xc);
        r[6].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[6].ud[0])
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(r[30].uw[0] + 0x34);
            if (call.callGuest(8, 0x131250, 0x135bc4)) // CTextureManager::GetTextureHandle
                return;
        L135bc4:
            r[23] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[23];
            if (call.callGuest(8, 0x131290, 0x135bdc)) // CTextureManager::GetTexture
                return;
        L135bdc:
            sq(call.ram, (call.sp() + 0xa0), &r[2]);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[23];
            if (call.callGuest(8, 0x131290, 0x135bf4)) // CTextureManager::GetTexture
                return;
        L135bf4:
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
            lq(call.ram, (call.sp() + 0xa0), &r[3]);
            r[5].ud[0] = dword(call, r[3].uw[0] + 0x28);
            r[6].ud[0] = dword(call, r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x134dc0, 0x135c10)) // SetTEX0
                return;
        L135c10:
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[5] = r[30];
            if (call.callGuest(8, 0x134d40, 0x135c28)) // SetMaterial
                return;
        L135c28:
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        }
        r[23].ud[0] = 0x36;
        if (r[19].ud[0] != 0)
        {
            r[23].ud[0] = 0x21;
        }
        r[24] = {};
        goto L135dd0;
    L135c48:
        r[4] = r[23];
        r[1].ud[0] = sd(r[20].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4] = r[20];
        }
        r[15] = {};
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[14].ud[0] = sx(r[17].uw[0] + 0x3);
        r[2].ud[0] = 0x6c000000;
        r[3].ud[0] = r[2].ud[0] | 0x8000;
        r[2].ud[0] = sx(r[14].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[5].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[6] = r[21];
        r[7].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[8].ud[0] = sx(word(call, call.sp() + 0xd0));
        r[9].ud[0] = sx(word(call, call.sp() + 0xe0));
        r[10] = r[19];
        r[11].ud[0] = sx(word(call, call.sp() + 0x110));
        if (call.callGuest(8, 0x135970, 0x135cd0)) // SetVuData
            return;
    L135cd0:
        r[5].ud[0] = 4;
        r[3].ud[0] = sx(word(call, call.sp() + 0x110));
        if (r[3].ud[0] == r[5].ud[0])
        {
            r[1].ud[0] = sd(r[23].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[18].uw[0] << 3);
                r[21].ud[0] = sx(r[21].uw[0] - r[3].uw[0]);
                r[20].ud[0] = sx(r[20].uw[0] + 0x2);
            }
        }
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[18].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[21].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
        r[15].ud[0] = sx(r[15].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[15].uw[0] << 16);
        r[2].ud[0] = sx(r[14].uw[0] << 2);
        r[3].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(r[17].uw[0] + 0x2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        if (r[24].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = 0x14000000;
                r[2].ud[0] = sx(r[17].uw[0] + 0x3);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x4);
                word(call, call.sp() + 0xb0) = 0;
            }
            else
            {
                r[2].ud[0] = 0x14000000;
                r[3].ud[0] = r[2].ud[0] | 0x1;
                r[2].ud[0] = sx(r[17].uw[0] + 0x3);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x4);
            }
            r[24].ud[0] = 1;
        }
        else
        {
            r[3].ud[0] = 0x17000000;
            r[2].ud[0] = sx(r[17].uw[0] + 0x3);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x4);
        }
        r[20].ud[0] = sx(r[20].uw[0] - r[23].uw[0]);
    L135dd0:
        if (sd(r[20].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x135c48))
                return;
            goto L135c48;
        }
        r[2].ud[0] = sx(call.sp() + 0x130);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        sq(call.ram, r[2].uw[0], &r[3]);
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L135df4:
        r[2].ud[0] = sx(word(call, call.sp() + 0x100));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x135b7c))
                return;
            goto L135b7c;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 2));
        r[2].ud[0] = sx(word(call, call.sp() + 0x12c));
        word(call, r[2].uw[0] + 0x1c) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1c));
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x135aa0, 0x135bc4, 0x135bdc, 0x135bf4, 0x135c10, 0x135c28, 0x135cd0, 0x135c48, 0x135b7c);
    DC_REPLACED(0x135aa0);

    // CVisualVu1::CreateVUdataFromMDTRemake(unsigned int *, unsigned int *, int): it calls SetMaterial.
    DC_ROUTINE(0x135e50, "CreateVUdataFromMDTRemake__10CVisualVu1FPUiPUii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x135f30: goto L135f30;
        case 0x135fa4: goto L135fa4;
        case 0x135fec: goto L135fec;
        case 0x135f4c: goto L135f4c;
        case 0x135ee8: goto L135ee8;
        default: break;
        }
        call.open(0xe0, saves);
        r[23] = r[4];
        r[22] = r[5];
        r[17] = {};
        word(call, call.sp() + 0xa0) = 0;
        DC_FIELD(CVisualVu1, vuData, call.ram, r[4].uw[0]) = r[22].uw[0];
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
        r[3].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
        r[30].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x20));
        r[19].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        if (sd(r[2].ud[0]) <= 0)
        {
            r[18].ud[0] = 3;
            r[19] = {};
        }
        else
        {
            r[18].ud[0] = 4;
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x38));
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[20].ud[0] = sx(r[3].uw[0] + 0x10);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[16] = {};
        goto L136088;
    L135ee8:
        r[21].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[20].ud[0] = sx(r[20].uw[0] + 0xc);
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[2].ud[0])
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x10);
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x134d40, 0x135f30)) // SetMaterial
                return;
        L135f30:
            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        }
        r[3].ud[0] = 0x36;
        if (r[19].ud[0] != 0)
        {
            r[3].ud[0] = 0x21;
        }
        goto L136078;
    L135f4c:
        r[2] = r[3];
        r[1].ud[0] = sd(r[21].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = r[21];
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
        r[6] = r[20];
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[18].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[20].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[17].uw[0] << 2);
        r[4].ud[0] = sx(r[22].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[4].uw[0] + 0x20);
        r[4].ud[0] = sx(r[2].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[8].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        if (r[19].ud[0] == 0)
        {
            r[4] = r[2];
            goto L135fc4;
        L135fa4:
            r[7].ud[0] = sx(word(call, r[6].uw[0]));
            r[7].ud[0] = sx(r[7].uw[0] << 4);
            r[7].ud[0] = sx(r[30].uw[0] + r[7].uw[0]);
            lq(call.ram, r[7].uw[0], &r[7]);
            sq(call.ram, r[5].uw[0], &r[7]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[6].ud[0] = sx(r[6].uw[0] + 0xc);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        L135fc4:
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x135fa4))
                    return;
                goto L135fa4;
            }
            r[4].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] + 0x2);
        }
        else
        {
            r[4] = r[2];
            goto L136024;
        L135fec:
            r[7].ud[0] = sx(word(call, r[6].uw[0]));
            r[7].ud[0] = sx(r[7].uw[0] << 4);
            r[7].ud[0] = sx(r[30].uw[0] + r[7].uw[0]);
            lq(call.ram, r[7].uw[0], &r[7]);
            sq(call.ram, r[5].uw[0], &r[7]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[7].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
            r[7].ud[0] = sx(r[7].uw[0] << 4);
            r[7].ud[0] = sx(r[19].uw[0] + r[7].uw[0]);
            lq(call.ram, r[7].uw[0], &r[7]);
            sq(call.ram, r[8].uw[0], &r[7]);
            r[8].ud[0] = sx(r[8].uw[0] + 0x10);
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        L136024:
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x135fec))
                    return;
                goto L135fec;
            }
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[5].ud[0] = sx(r[2].uw[0] + 0x2);
        }
        r[4].ud[0] = 4;
        r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
        if (r[2].ud[0] == r[4].ud[0])
        {
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[18].uw[0] << 3);
                r[20].ud[0] = sx(r[20].uw[0] - r[2].uw[0]);
                r[21].ud[0] = sx(r[21].uw[0] + 0x2);
            }
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
        r[21].ud[0] = sx(r[21].uw[0] - r[3].uw[0]);
    L136078:
        if (sd(r[21].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x135f4c))
                return;
            goto L135f4c;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x4);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L136088:
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x135ee8))
                return;
            goto L135ee8;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 2));
        DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[23].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[23].uw[0]));
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x135e50, 0x135f30, 0x135fa4, 0x135fec, 0x135f4c, 0x135ee8);
    DC_REPLACED(0x135e50);

    // CVisualShadow::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CDataAlloc2_1_::Align64, CVisualShadow::CreateVUdataShadowCLIP, CDataAlloc2_1_::Alloc, CVisualMDTVu1::DrawVu1.
    DC_ROUTINE(0x136290, "DrawVu1__13CVisualShadowFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x136308: goto L136308;
        case 0x136334: goto L136334;
        case 0x136344: goto L136344;
        case 0x13637c: goto L13637c;
        case 0x1363a0: goto L1363a0;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[4];
        r[23] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[30] = r[8];
        word(call, call.sp() + 0xac) = r[9].uw[0];
        word(call, call.sp() + 0xa8) = r[10].uw[0];
        word(call, call.sp() + 0xa4) = r[11].uw[0];
        r[19] = {};
        r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x320));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[20].ud[0] = sx(DC_FIELD(CVisualShadow, vuBuffer0, call.ram, r[18].uw[0]));
            r[21].ud[0] = sx(DC_FIELD(CVisualShadow, vuBuffer1, call.ram, r[18].uw[0]));
            r[22].ud[0] = sx(DC_FIELD(CVisualShadow, vuDataSize, call.ram, r[18].uw[0]));
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            if (call.callGuest(8, 0x127980, 0x136308)) // CDataAlloc2_1_::Align64
                return;
        L136308:
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[18];
            r[6].ud[0] = sx(DC_FIELD(CVisualShadow, mdtData, call.ram, r[18].uw[0]));
            r[7] = r[16];
            r[8] = r[17];
            if (call.callGuest(8, 0x136890, 0x136334)) // CVisualShadow::CreateVUdataShadowCLIP
                return;
        L136334:
            r[4].ud[0] = sx(gpWord(call, -0x7464));
            r[5] = r[2];
            if (call.callGuest(8, 0x1278a0, 0x136344)) // CDataAlloc2_1_::Alloc
                return;
        L136344:
            r[2].ud[0] = sx(DC_FIELD(CVisualShadow, vuData, call.ram, r[18].uw[0]));
            DC_FIELD(CVisualShadow, vuBuffer0, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CVisualShadow, vuData, call.ram, r[18].uw[0]));
            DC_FIELD(CVisualShadow, vuBuffer1, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[4] = r[18];
            r[5] = r[23];
            r[6] = r[17];
            r[7] = r[16];
            r[8] = r[30];
            r[9].ud[0] = sx(word(call, call.sp() + 0xac));
            r[10].ud[0] = sx(word(call, call.sp() + 0xa8));
            r[11].ud[0] = sx(word(call, call.sp() + 0xa4));
            if (call.callGuest(8, 0x1360e0, 0x13637c)) // CVisualMDTVu1::DrawVu1
                return;
        L13637c:
            r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            DC_FIELD(CVisualShadow, vuBuffer0, call.ram, r[18].uw[0]) = r[20].uw[0];
            DC_FIELD(CVisualShadow, vuBuffer1, call.ram, r[18].uw[0]) = r[21].uw[0];
            DC_FIELD(CVisualShadow, vuDataSize, call.ram, r[18].uw[0]) = r[22].uw[0];
            r[2] = r[19];
        }
        else
        {
            if (call.callGuest(8, 0x1360e0, 0x1363a0)) // CVisualMDTVu1::DrawVu1
                return;
        L1363a0:
            r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[2] = r[19];
        }
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x136290, 0x136308, 0x136334, 0x136344, 0x13637c, 0x1363a0);
    DC_REPLACED(0x136290);

    // CVisualShadow::CreateVUdataShadow(unsigned int *, unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x136530, "CreateVUdataShadow__13CVisualShadowFPUiPUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x136668: goto L136668;
        case 0x1365b0: goto L1365b0;
        case 0x136584: goto L136584;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 1;
        r[7] = {};
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x250ed0;
        r[8].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[8].uw[0], &r[3]);
        DC_FIELD(CVisualShadow, vuData, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
        r[8].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
        r[9].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[11].ud[0] = sx(r[8].uw[0] + 0x10);
        r[10].ud[0] = sx(word(call, r[8].uw[0] + 0x8));
        r[3] = {};
        goto L136804;
    L136584:
        r[12].ud[0] = sx(word(call, r[11].uw[0] + 0x4));
        r[11].ud[0] = sx(r[11].uw[0] + 0xc);
        r[13] = {};
        r[14] = {};
        r[6].ud[0] = 0x250000;
        r[6].ud[0] = 0x250ee0;
        r[8].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[6].uw[0], &r[6]);
        sq(call.ram, r[8].uw[0], &r[6]);
        goto L1367dc;
    L1365b0:
        r[8] = {};
        r[6].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0]) = 0;
        r[6].ud[0] = sx(r[7].uw[0] + 0x1);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0]) = 0;
        r[6].ud[0] = sx(r[7].uw[0] + 0x2);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0]) = 0;
        r[6].ud[0] = sx(r[7].uw[0] + 0x3);
        r[15].ud[0] = 0x6c000000;
        r[16].ud[0] = r[15].ud[0] | 0x8000;
        r[15].ud[0] = sx(r[6].uw[0] << 2);
        r[15].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
        word(call, r[15].uw[0]) = r[16].uw[0];
        r[24].ud[0] = sx(r[7].uw[0] + 0x4);
        r[16].ud[0] = 0x8000;
        r[15].ud[0] = sx(r[24].uw[0] << 2);
        r[15].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
        word(call, r[15].uw[0]) = r[16].uw[0];
        r[15].ud[0] = 0x20220000;
        r[16].ud[0] = r[15].ud[0] | 0xc000;
        r[15].ud[0] = sx(r[7].uw[0] + 0x5);
        r[15].ud[0] = sx(r[15].uw[0] << 2);
        r[15].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
        word(call, r[15].uw[0]) = r[16].uw[0];
        r[16].ud[0] = 0x41;
        r[15].ud[0] = sx(r[7].uw[0] + 0x6);
        r[15].ud[0] = sx(r[15].uw[0] << 2);
        r[15].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
        word(call, r[15].uw[0]) = r[16].uw[0];
        r[15].ud[0] = sx(r[7].uw[0] + 0x7);
        r[15].ud[0] = sx(r[15].uw[0] << 2);
        r[15].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
        word(call, r[15].uw[0]) = 0;
        r[7].ud[0] = sx(r[7].uw[0] + 0x8);
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        r[25] = r[11];
        r[15].ud[0] = sx(r[7].uw[0] << 2);
        r[31].ud[0] = sx(r[5].uw[0] + r[15].uw[0]);
        r[15] = {};
        goto L1366d0;
    L136668:
        r[17].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[17].uw[0], &r[16]);
        sq(call.ram, r[31].uw[0], &r[16]);
        lq(call.ram, r[17].uw[0], &r[16]);
        sq(call.ram, (r[31].uw[0] + 0x10), &r[16]);
        lq(call.ram, r[17].uw[0], &r[16]);
        sq(call.ram, (r[31].uw[0] + 0x20), &r[16]);
        r[16].ud[0] = sx(word(call, r[25].uw[0]));
        r[16].ud[0] = sx(r[16].uw[0] << 4);
        r[16].ud[0] = sx(r[9].uw[0] + r[16].uw[0]);
        lq(call.ram, r[16].uw[0], &r[16]);
        sq(call.ram, (r[31].uw[0] + 0x30), &r[16]);
        r[16].ud[0] = sx(word(call, r[25].uw[0] + 0xc));
        r[16].ud[0] = sx(r[16].uw[0] << 4);
        r[16].ud[0] = sx(r[9].uw[0] + r[16].uw[0]);
        lq(call.ram, r[16].uw[0], &r[16]);
        sq(call.ram, (r[31].uw[0] + 0x40), &r[16]);
        r[16].ud[0] = sx(word(call, r[25].uw[0] + 0x18));
        r[16].ud[0] = sx(r[16].uw[0] << 4);
        r[16].ud[0] = sx(r[9].uw[0] + r[16].uw[0]);
        lq(call.ram, r[16].uw[0], &r[16]);
        sq(call.ram, (r[31].uw[0] + 0x50), &r[16]);
        r[31].ud[0] = sx(r[31].uw[0] + 0x60);
        r[25].ud[0] = sx(r[25].uw[0] + 0x24);
        r[15].ud[0] = sx(r[15].uw[0] + 0x1);
        r[14].ud[0] = sx(r[14].uw[0] + 0x3);
    L1366d0:
        r[1].ud[0] = sd(r[15].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[16].ud[0] = sd(r[14].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
            if (r[16].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x136668))
                    return;
                goto L136668;
            }
        }
        r[25].ud[0] = sx(r[15].uw[0] << 1);
        r[31].ud[0] = sx(r[25].uw[0] + r[15].uw[0]);
        r[25].ud[0] = sx(r[31].uw[0] << 3);
        r[7].ud[0] = sx(r[7].uw[0] + r[25].uw[0]);
        r[25].ud[0] = sx(r[31].uw[0] << 1);
        r[8].ud[0] = sx(r[8].uw[0] + r[25].uw[0]);
        r[25].ud[0] = sx(r[15].uw[0] << 3);
        r[25].ud[0] = sx(r[25].uw[0] + r[15].uw[0]);
        r[25].ud[0] = sx(r[25].uw[0] << 2);
        r[11].ud[0] = sx(r[11].uw[0] + r[25].uw[0]);
        r[24].ud[0] = sx(r[24].uw[0] << 2);
        r[25].ud[0] = sx(r[5].uw[0] + r[24].uw[0]);
        r[24].ud[0] = sx(word(call, r[25].uw[0]));
        r[15].ud[0] = r[24].ud[0] | r[15].ud[0];
        word(call, r[25].uw[0]) = r[15].uw[0];
        r[15].ud[0] = sx(r[8].uw[0] << 16);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[8].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(word(call, r[8].uw[0]));
        r[6].ud[0] = r[6].ud[0] | r[15].ud[0];
        word(call, r[8].uw[0]) = r[6].uw[0];
        r[6].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0]) = 0;
        r[6].ud[0] = sx(r[7].uw[0] + 0x1);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0]) = 0;
        r[6].ud[0] = sx(r[7].uw[0] + 0x2);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0]) = 0;
        if (r[13].ud[0] == 0)
        {
            if (r[2].ud[0] != 0)
            {
                r[6].ud[0] = 0x14000000;
                r[2].ud[0] = sx(r[7].uw[0] + 0x3);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0]) = r[6].uw[0];
                r[7].ud[0] = sx(r[7].uw[0] + 0x4);
                r[2] = {};
            }
            else
            {
                r[6].ud[0] = 0x14000000;
                r[8].ud[0] = r[6].ud[0] | 0x1;
                r[6].ud[0] = sx(r[7].uw[0] + 0x3);
                r[6].ud[0] = sx(r[6].uw[0] << 2);
                r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                word(call, r[6].uw[0]) = r[8].uw[0];
                r[7].ud[0] = sx(r[7].uw[0] + 0x4);
            }
            r[13].ud[0] = 1;
        }
        else
        {
            r[8].ud[0] = 0x17000000;
            r[6].ud[0] = sx(r[7].uw[0] + 0x3);
            r[6].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            word(call, r[6].uw[0]) = r[8].uw[0];
            r[7].ud[0] = sx(r[7].uw[0] + 0x4);
        }
    L1367dc:
        r[6].ud[0] = sd(r[14].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1365b0))
                return;
            goto L1365b0;
        }
        r[6].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[6].uw[0], &r[8]);
        r[6].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        sq(call.ram, r[6].uw[0], &r[8]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x4);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L136804:
        r[6].ud[0] = sd(r[3].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x136584))
                return;
            goto L136584;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 2));
        word(call, r[4].uw[0] + 0x1c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x1c));
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x136530, 0x136668, 0x1365b0, 0x136584);
    DC_REPLACED(0x136530);
}
