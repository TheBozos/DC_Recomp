// The game's string routines: StrCmp (names up to "__"), search_tree (a NAME_TREE by name).
#include "strings.h"

#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        int8_t at(const Call &call, uint32_t p) { return static_cast<int8_t>(*Ptr<uint8_t>{call.ram, p}); }

        uint64_t sx(int64_t v) { return static_cast<uint64_t>(v); }
        uint64_t sx32(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
    }

    // int StrCmp(char *a, char *b): 1 when the names are the same up to their ends or to "__" (what follows is a
    // suffix StrCmp ignores), else 0. Three loops, each with its checkpoint, in the original's registers so the thread
    // can run on at any of their heads (`from`): a2/t0 the first name's pointer and length, a3/t1 the second's, then
    // a0/a1 the pointers and a2 the index comparing them; v0 the character read (v1 '_').
    void strCmp(const Call &call, uint32_t from)
    {
        auto &r = call.ctx->r;
        auto byte = [&](uint32_t p) { return sx(at(call, p)); };
        switch (from)
        {
        case 0x128608: goto first;
        case 0x128644: goto second;
        case 0x128698: goto compare;
        default: break;
        }
        r[6] = r[4], r[7] = r[5], r[8] = {}, r[9] = {};
        goto firstTest;
        for (;;)
        {
        first:
            r[2].ud[0] = sx(static_cast<int8_t>(r[2].ud[0]));
            r[3].ud[0] = '_';
            if (r[2].ud[0] == '_')
            {
                r[2].ud[0] = byte(r[6].uw[0] + 1);
                if (r[2].ud[0] == '_')
                    goto secondTest;
            }
            r[8].ud[0] = sx32(r[8].uw[0] + 1);
            r[6].ud[0] = sx32(r[6].uw[0] + 1);
        firstTest:
            r[2].ud[0] = byte(r[6].uw[0]);
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x128608))
                return;
        }
        goto secondTest;
        for (;;)
        {
        second:
            r[2].ud[0] = sx(static_cast<int8_t>(r[2].ud[0]));
            r[3].ud[0] = '_';
            if (r[2].ud[0] == '_')
            {
                r[2].ud[0] = byte(r[7].uw[0] + 1);
                if (r[2].ud[0] == '_')
                    goto lengths;
            }
            r[9].ud[0] = sx32(r[9].uw[0] + 1);
            r[7].ud[0] = sx32(r[7].uw[0] + 1);
        secondTest:
            r[2].ud[0] = byte(r[7].uw[0]);
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x128644))
                return;
        }
    lengths:
        if (r[8].ud[0] != r[9].ud[0])
        {
            r[2] = {};
            return;
        }
        r[6] = {};
        goto compareTest;
        for (;;)
        {
        compare:
            r[3].ud[0] = byte(r[4].uw[0]);
            r[2].ud[0] = byte(r[5].uw[0]);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2] = {};
                return;
            }
            r[4].ud[0] = sx32(r[4].uw[0] + 1);
            r[5].ud[0] = sx32(r[5].uw[0] + 1);
            r[6].ud[0] = sx32(r[6].uw[0] + 1);
        compareTest:
            r[2].ud[0] = static_cast<int64_t>(r[6].ud[0]) < static_cast<int64_t>(r[8].ud[0]) ? 1u : 0u;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x128698))
                return;
        }
        r[2].ud[0] = 1;
    }

    DC_FUNCTION(0x1285f0, "StrCmp__FPcPc", int, StrCmp, (int a0, int a1))
    {
        int i = a0;
        int i2 = a1;
        int i3 = 0;
        int i4 = 0;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 95 && int8_t(*Pointer<uint8_t>(i + 1)) == 95)
                break;
            i3++;
            i++;
        }
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(i2));
            if (!n2)
                break;
            loopTurned();
            if (int8_t(n2) == 95 && int8_t(*Pointer<uint8_t>(i2 + 1)) == 95)
                break;
            i4++;
            i2++;
        }
        if (i3 != i4)
            return 0;
        int i5 = 0;
        for (;;)
        {
            if (i5 >= i3)
                return 1;
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(a0)) != int8_t(*Pointer<uint8_t>(a1)))
                return 0;
            a0++;
            a1++;
            i5++;
        }
    }

    namespace
    {
        // NAME_TREE *search_tree(NAME_TREE *, char *), one level of it: the node (+ 0x00 its name, strcasecmp: guest
        // code) or the first of its children (+ 0x08 the first, + 0x0C the next) that has the name. The registers
        // move as the original's: s1 the node, then the child; s0 the name.
        void searchTree(const Call &call, uint32_t from)
        {
            constexpr uint32_t kStrcasecmp = 0x105238;
            auto &r = call.ctx->r;
            bool recursed = false; // the generated code's (Call::recursedReturn)
            switch (from)
            {
            case 0x13ef14: goto compared;
            case 0x13ef34: goto child;
            case 0x13ef44: goto searched;
            default: break;
            }
            call.open(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
            r[17] = r[4], r[16] = r[5];
            r[4].ud[0] = sx32(*Ptr<uint32_t>{call.ram, r[17].uw[0]});
            if (call.callGuest(8, kStrcasecmp, 0x13ef14))
                return;
        compared:
            if (r[2].ud[0] == 0)
            {
                r[2] = r[17];
            }
            else
            {
                r[17].ud[0] = sx32(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0x8});
                while (r[17].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x13ef34))
                        return;
                child:
                    r[4] = r[17], r[5] = r[16];
                    recursed = true;
                    if (call.callSite(8, 0x13eef0, 0x13ef44))
                        return;
                    searchTree(call, 0);
                    if (call.left())
                        return;
                    if (call.recursionReturned(0x13ef44))
                        return;
                searched:
                    if (r[2].ud[0] != 0)
                        goto done;
                    r[17].ud[0] = sx32(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0xc});
                }
                r[2] = {};
            }
        done:
            call.close(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
            call.recursedReturn(recursed, {0x13ef44});
        }
    }

    DC_FUNCTION(0x13eef0, "search_tree__FP9NAME_TREEPc", int, search_tree, (int a0, int a1))
    {
        if (!strcasecmp(*Pointer<uint32_t>(a0), a1))
            return a0;
        int n = *Pointer<uint32_t>(a0 + 8);
        for (;;)
        {
            if (!n)
                return 0;
            loopTurned();
            int search_tree2 = search_tree(n, a1);
            if (search_tree2)
                return search_tree2;
            n = *Pointer<uint32_t>(n + 12);
        }
    }

    // ReadBGSync(): it calls ReadBG.
    DC_FUNCTION(0x13ee30, "ReadBGSync__Fv", int, ReadBGSync, ())
    {
        ReadBG();
        int i = 0x1cbb0c0;
        int i2 = 0;
        while (turn(i2 < 32))
        {
            if (*Pointer<uint32_t>(i) && (!*Pointer<uint32_t>(i + 4) || !*Pointer<uint32_t>(i + 8)))
                break;
            i2++;
            i += 156;
        }
        if (i2 == 32)
            return 0;
        return 1;
    }

    // BreakReadBG(): it calls sceCdBreak, InitReadBG.
    DC_FUNCTION(0x13eec0, "BreakReadBG__Fv", int, BreakReadBG, ())
    {
        int sceCdBreak2 = sceCdBreak();
        InitReadBG();
        return sceCdBreak2;
    }
}
