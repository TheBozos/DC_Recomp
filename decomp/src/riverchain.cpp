// The town editor's river check (CEditArea::CheckRiverChain): whether a square's water (river parts) reaches the
// target square, by a flood over the 16x16 grid. The kind of part last looked at (and its first-call flag) left guest
// RAM for the native world (world.h: riverPartExtra...); this routine is their only reader and writer. The grid's
// visited marks (this + 0x1C28, a word a square) stay in guest memory.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kSelf = 0x16fd00, kGetPartsExtra = 0x16de90;
        constexpr std::initializer_list<Call::Save> kSaves = {
            {31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // int CEditArea::CheckRiverChain(int x, int z, int toX, int toZ), one level: 0 off the grid or already
        // visited; the square marked; its part's kind (GetPartsExtra) a river's (2, 3 or 5), else 0; 1 at the target;
        // else whether a neighbour (x - 1, x + 1, z - 1, z + 1, in that order) reaches it. s4 this, s3 x, s2 z, s1 toX,
        // s0 toZ.
        void riverChain(const Call &call, uint32_t from)
        {
            auto &r = call.ctx->r;
            World &w = world();
            switch (from)
            {
            case 0x16fdc0: goto got;
            case 0x16fe30: goto left;
            case 0x16fe60: goto right;
            case 0x16fe90: goto up;
            case 0x16fec0: goto down;
            default: break;
            }
            call.open(0x60, kSaves);
            r[20] = r[4], r[19] = r[5], r[18] = r[6], r[17] = r[7], r[16] = r[8];
            if (sd(r[19].ud[0]) < 0 || sd(r[18].ud[0]) < 0)
                goto none;
            r[1].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto none;
            r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                goto none;
            r[2].ud[0] = sx(r[19].uw[0] << 6);
            r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x1c28);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1c28));
            if (r[2].ud[0] != 0)
                goto none;
            r[3].ud[0] = 1;
            word(call, r[4].uw[0]) = 1;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.riverPartStarted)));
            if (r[2].ud[0] == 0)
            {
                w.riverPartExtra = 0;
                w.riverPartStarted = 1;
            }
            r[4] = r[20], r[5] = r[19], r[6] = r[18];
            if (call.callGuest(8, kGetPartsExtra, 0x16fdc0))
                return;
        got:
            w.riverPartExtra = static_cast<int32_t>(r[2].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(w.riverPartExtra));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != 2)
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != 3)
                {
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != 5)
                        goto none;
                }
            }
            if (r[19].ud[0] == r[17].ud[0] && r[18].ud[0] == r[16].ud[0])
                goto one;

            r[5].ud[0] = sx(r[19].uw[0] - 1);
            r[4] = r[20], r[6] = r[18], r[7] = r[17], r[8] = r[16];
            if (call.callSite(8, kSelf, 0x16fe30))
                return;
            riverChain(call, 0);
            if (call.left())
                return;
        left:
            if (r[2].ud[0] != 0)
                goto one;
            r[5].ud[0] = sx(r[19].uw[0] + 1);
            r[4] = r[20], r[6] = r[18], r[7] = r[17], r[8] = r[16];
            if (call.callSite(8, kSelf, 0x16fe60))
                return;
            riverChain(call, 0);
            if (call.left())
                return;
        right:
            if (r[2].ud[0] != 0)
                goto one;
            r[6].ud[0] = sx(r[18].uw[0] - 1);
            r[4] = r[20], r[5] = r[19], r[7] = r[17], r[8] = r[16];
            if (call.callSite(8, kSelf, 0x16fe90))
                return;
            riverChain(call, 0);
            if (call.left())
                return;
        up:
            if (r[2].ud[0] != 0)
                goto one;
            r[6].ud[0] = sx(r[18].uw[0] + 1);
            r[4] = r[20], r[5] = r[19], r[7] = r[17], r[8] = r[16];
            if (call.callSite(8, kSelf, 0x16fec0))
                return;
            riverChain(call, 0);
            if (call.left())
                return;
        down:
            r[3].ud[0] = r[2].ud[0] == 0 ? 0 : 1;
            r[2] = r[3];
            goto out;
        none:
            r[2] = r[0];
            goto out;
        one:
            r[2].ud[0] = 1;
        out:
            call.close(0x60, kSaves);
        }
    }

    DC_ROUTINE(0x16fd00, "CheckRiverChain__9CEditAreaFiiii", calls, v0) { riverChain(call, call.from); }
    DC_RESUMES(0x16fd00, 0x16fdc0, 0x16fe30, 0x16fe60, 0x16fe90, 0x16fec0);
}
