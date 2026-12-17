// CVisualMDTVu1::DrawVu1: a model's draw packet for VU1 (its matrices, its render info, the program;
// CVisualVu1::DrawVu1 builds the rest). The port draws the models natively from their MDT data (VU1 runs nothing);
// these build the same packet bytes the original writes in RAM.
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
        word(call, r[4].uw[0] + 0x18) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x24));
        if (r[2].ud[0] == 0)
            goto L136188;
        r[5].ud[0] = sx(word(call, r[22].uw[0] + 0x1c));
        r[4].ud[0] = sx(gpWord(call, -0x7464));
        if (call.callGuest(8, 0x127900, 0x136160)) // CDataAlloc2_1_::Alloc64
            return;
    L136160:
        word(call, r[22].uw[0] + 0x18) = r[2].uw[0];
        goto L136188;
        r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x1c));
        r[6].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = sx(word(call, r[22].uw[0] + 0x18));
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
        if (call.callGuest(8, 0x1033b0, 0x136188)) // memcpy
            return;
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
        word(call, r[22].uw[0] + 0x18) = r[2].uw[0];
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
        word(call, r[4].uw[0] + 0x18) = r[2].uw[0];
        if (call.callGuest(8, 0x134bc0, 0x136224)) // CVisualVu1::DrawVu1
            return;
    L136224:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x136200, 0x136224);
}
