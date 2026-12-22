// The dungeon's floor definitions (TEIGIAnalyz): a text file ("def" lines) read into the data allocator, its line ends
// cut, then each tag matched against the keyword table at 0x27A4D0 (null-ended) and its arguments read (checkArg) into
// the targets at 0x27A570; keywords 11 and 12 take a number into the current entry of the table at 0x1D6B620 (0x90
// bytes each, 640 at most). Before reading, a random number 0..4 is drawn into dunRubyElement (0 on floor 8 of dungeon
// 2). The table's end mark (0x7E, which the routine sets and checks at its end) left guest RAM for the native world
// (world.h: teigiEndMark): this routine is its only reader and writer. TEIGIMdsLoad turns the table into the floor; its
// counts and colours are native too (world.h: teigi..., dun...Colour).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kRand = 0x1046f8, kFptosi = 0x1110b0, kAlign64 = 0x127980, kAlloc = 0x1278a0,
                           kLoadFile = 0x13f360, kWaitLoading = 0x153f70, kSkipSpace = 0x1cd910, kCheckArg = 0x1cda20,
                           kStrlen = 0x105680, kMemcmp = 0x103318, kPrintf = 0x104698, kExit = 0x101770;
        constexpr uint32_t kAllocator = 0x1f06650; // CDataAlloc2<1>: its base at +0, its used 16-byte blocks at +8
        constexpr uint32_t kKeywords = 0x27a4d0, kTargets = 0x27a570, kEntries = 0x1d6b620;
        constexpr int16_t kSize = -0x6bf0;
        constexpr uint32_t kEndMark = 0x7e;
    }

    // void TEIGIAnalyz(char *name). s0 name, then the read position; s1 the keyword's slot; s2 matched; s3 its
    // length; s4 the text; s5 the slot's address; s6 the slot x 4.
    DC_ROUTINE(0x1ce090, "TEIGIAnalyz__FPc", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                              {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ce0cc: goto drawn;
        case 0x1ce100: goto weather;
        case 0x1ce158: goto aligned;
        case 0x1ce184: goto loaded;
        case 0x1ce194: goto waited;
        case 0x1ce1b0: goto allocated;
        case 0x1ce1c0: goto realigned;
        case 0x1ce1cc: goto cut;
        case 0x1ce21c: goto tag;
        case 0x1ce22c: goto skipped;
        case 0x1ce240: goto keyword;
        case 0x1ce248: goto measured;
        case 0x1ce260: goto compared;
        case 0x1ce288: goto number;
        case 0x1ce2dc: goto argument;
        case 0x1ce300: goto checked;
        case 0x1ce324: goto failed;
        case 0x1ce330: goto read;
        case 0x1ce340: goto next;
        case 0x1ce370: goto full;
        case 0x1ce3c0: goto unknown;
        case 0x1ce3cc: goto matched;
        case 0x1ce3dc: goto after;
        case 0x1ce410: goto bad;
        default: break;
        }
        call.open(0x80, saves);
        r[16] = r[4];
        world().teigiEntry = 0;
        r[2].ud[0] = kEndMark;
        w.teigiEndMark = static_cast<int32_t>(kEndMark);
        if (call.callGuest(8, kRand, 0x1ce0cc))
            return;
    drawn: // (int)(rand() * 5.0f / 2^31)
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = 0x40a00000;
        f[1] = bozo::fmul(call.ctx, 0x40a00000u, f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = 0x4f000000;
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x1ce100))
            return;
    weather:
        w.dunRubyElement = r[2].uw[0];
        r[2].ud[0] = sx(w.dunRubyElement);
        if (sd(r[2].ud[0]) < 0 || (r[2].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0) == 0)
            w.dunRubyElement = 0;
        r[3].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == 2)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(CDngStatusData, floor, call.ram, world().dunStatus + 2)));
            r[2].ud[0] = 8;
            if (r[3].ud[0] == 8)
                w.dunRubyElement = 0;
        }
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = kAllocator;
        if (call.callGuest(8, kAlign64, 0x1ce158))
            return;
    aligned:
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(mapModelBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(mapModelBuffer(call.ram).base);
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[16];
        r[5] = r[20];
        r[6].ud[0] = sx(call.gpRelative(kSize));
        if (call.callGuest(8, kLoadFile, 0x1ce184))
            return;
    loaded:
        if (r[2].ud[0] == 0)
            goto out;
        if (call.callGuest(8, kWaitLoading, 0x1ce194))
            return;
    waited:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(gpWord(call, kSize)) >> 4) + 1);
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = kAllocator;
        if (call.callGuest(8, kAlloc, 0x1ce1b0))
            return;
    allocated:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = kAllocator;
        if (call.callGuest(8, kAlign64, 0x1ce1c0))
            return;
    realigned: // every "\r\n" cut to two zeros
        r[4] = {};
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < sd(sx(gpWord(call, kSize))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ce1cc))
                return;
        cut:
            r[6].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
            r[2].ud[0] = 0xd;
            if (r[3].ud[0] == 0xd)
            {
                r[5].ud[0] = sx(r[6].uw[0] + 1);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + 1)));
                r[2].ud[0] = 0xa;
                if (r[3].ud[0] == 0xa)
                {
                    byte(call, r[5].uw[0]) = 0;
                    byte(call, r[6].uw[0]) = 0;
                }
            }
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        r[16] = {};
        goto more;

        // Each tag: its keyword's slot found (s1), its arguments read.
        for (;;)
        {
        tag:
            r[4] = r[20];
            r[5] = r[16];
            if (call.callGuest(8, kSkipSpace, 0x1ce22c))
                return;
        skipped:
            r[16] = r[2];
            r[17] = {};
            r[18] = {};
            goto slot;
            for (;;)
            {
            keyword:
                if (call.callGuest(8, kStrlen, 0x1ce248))
                    return;
            measured:
                r[19] = r[2];
                r[4].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                r[5].ud[0] = sx(word(call, r[21].uw[0]));
                r[6] = r[19];
                if (call.callGuest(8, kMemcmp, 0x1ce260))
                    return;
            compared:
                if (r[2].ud[0] != 0)
                {
                    r[17].ud[0] = sx(r[17].uw[0] + 1);
                }
                else
                {
                    r[2].ud[0] = sx(r[17].uw[0] - 11);
                    r[1].ud[0] = r[2].ud[0] < 2 ? 1 : 0;
                    if (r[1].ud[0] != 0) // keywords 11 and 12: a number into the entry
                    {
                        r[5].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
                        r[4] = r[20];
                        if (call.callGuest(8, kSkipSpace, 0x1ce288))
                            return;
                    number:
                        r[16] = r[2];
                        r[2].ud[0] = sx(kTargets + r[22].uw[0]);
                        f[0] = bozo::ps2f::fromInt(word(call, word(call, r[2].uw[0])));
                        r[3].ud[0] = sx(world().teigiEntry);
                        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                        r[2].ud[0] = sx(kEntries + r[3].uw[0]);
                        word(call, r[2].uw[0]) = f[0];
                        goto counted;
                    }
                    r[5].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
                    r[4] = r[20];
                    if (call.callGuest(8, kSkipSpace, 0x1ce2dc))
                        return;
                argument:
                    r[16] = r[2];
                    r[2].ud[0] = sx(kTargets + r[22].uw[0]);
                    r[4] = r[20];
                    r[5] = r[16];
                    r[6].ud[0] = sx(word(call, r[2].uw[0]));
                    if (call.callGuest(8, kCheckArg, 0x1ce300))
                        return;
                checked:
                    r[16] = r[2];
                    r[2].ud[0] = ~0ull;
                    if (r[16].ud[0] == ~0ull)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29c220; // "def Error:%s\n"
                        r[5].ud[0] = sx(word(call, r[21].uw[0]));
                        if (call.callGuest(8, kPrintf, 0x1ce324))
                            return;
                    failed:
                        r[4].ud[0] = ~0ull;
                        if (call.callGuest(8, kExit, 0x1ce330))
                            return;
                    }
                read:
                    r[4] = r[20];
                    r[5] = r[16];
                    if (call.callGuest(8, kSkipSpace, 0x1ce340))
                        return;
                next:
                    r[16] = r[2];
                counted:
                    world().teigiEntry = world().teigiEntry + 1;
                    r[2].ud[0] = sd(sx(world().teigiEntry)) < 640 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29c230; // "arg line level err!!\n"
                        if (call.callGuest(8, kPrintf, 0x1ce370))
                            return;
                    full: // the original stops here for good
                        for (;;)
                            if (call.checkpoint(32, 0x1ce370))
                                return;
                    }
                    r[18].ud[0] = 1;
                    goto found;
                }
            slot:
                r[22].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = sx(kKeywords);
                r[21].ud[0] = sx(kKeywords + r[22].uw[0]);
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (r[4].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1ce240))
                    return;
            }
        found:
            if (r[18].ud[0] == 0)
            {
                r[5].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29c250; // "TAG SyntaxError!! >>%s\n"
                if (call.callGuest(8, kPrintf, 0x1ce3c0))
                    return;
            unknown:
                r[4].ud[0] = ~0ull;
                if (call.callGuest(8, kExit, 0x1ce3cc))
                    return;
            }
        matched:
            r[4] = r[20];
            r[5] = r[16];
            if (call.callGuest(8, kSkipSpace, 0x1ce3dc))
                return;
        after:
            r[16] = r[2];
        more:
            r[2].ud[0] = sx(gpWord(call, kSize));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ce21c))
                return;
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(w.teigiEndMark));
        r[3].ud[0] = kEndMark;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29c270; // "TAG MEM ERR2 !!\n"
            if (call.callGuest(8, kPrintf, 0x1ce410))
                return;
        bad: // the original stops here for good
            for (;;)
                if (call.checkpoint(32, 0x1ce410))
                    return;
        }
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ce090, 0x1ce0cc, 0x1ce100, 0x1ce158, 0x1ce184, 0x1ce194, 0x1ce1b0, 0x1ce1c0, 0x1ce1cc, 0x1ce21c,
               0x1ce22c, 0x1ce240, 0x1ce248, 0x1ce260, 0x1ce288, 0x1ce2dc, 0x1ce300, 0x1ce324, 0x1ce330, 0x1ce340,
               0x1ce370, 0x1ce3c0, 0x1ce3cc, 0x1ce3dc, 0x1ce410);
    DC_WAITS(0x1ce090);

    // void TEIGIMdsLoad(unsigned *pack, int floor): the floor's definitions (the table at 0x1D6B620 that TEIGIAnalyz
    // filled, 0x10 bytes a value) turned into the floor: by each entry's keyword (the ids at 0x27A180..) the debug
    // value (teigiDebug, printed), the fog's and the background's colours (dunFogColour, dunFogColour2, dunBgColour,
    // dunBgColour2 from the floats, fptoui; MGSetBGColor with the first background), the parts (their models and
    // collisions from the pack: GetPackFile, LoadMDSFile, LoadCollisionFile; teigiPartsCount, at most 72), the file
    // paths (teigiFilePathCount, 72) and collisions (teigiColCount, 72), the frame animations (teigiFrameAnimCount, 48:
    // InitObjAnime), the heal zones, the NPCs (CDungeonMap::SetNPC), the event slots, the dran map field's model and
    // collision; an overflow printed and exit. It loads files and waits on the loading screen: DC_WAITS.
    DC_ROUTINE(0x1ce9f0, "TEIGIMdsLoad__FPUii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1cea40: goto L1cea40;
        case 0x1cea4c: goto L1cea4c;
        case 0x1cea70: goto L1cea70;
        case 0x1cead0: goto L1cead0;
        case 0x1ceb08: goto L1ceb08;
        case 0x1ceb28: goto L1ceb28;
        case 0x1ceb40: goto L1ceb40;
        case 0x1ceb58: goto L1ceb58;
        case 0x1ceb88: goto L1ceb88;
        case 0x1ceba8: goto L1ceba8;
        case 0x1cec00: goto L1cec00;
        case 0x1cecc0: goto L1cecc0;
        case 0x1ced24: goto L1ced24;
        case 0x1ced44: goto L1ced44;
        case 0x1ced9c: goto L1ced9c;
        case 0x1cee5c: goto L1cee5c;
        case 0x1ceec0: goto L1ceec0;
        case 0x1cef40: goto L1cef40;
        case 0x1cef60: goto L1cef60;
        case 0x1cef80: goto L1cef80;
        case 0x1cefa4: goto L1cefa4;
        case 0x1cefc4: goto L1cefc4;
        case 0x1cefe4: goto L1cefe4;
        case 0x1cf004: goto L1cf004;
        case 0x1cf0dc: goto L1cf0dc;
        case 0x1cf0f4: goto L1cf0f4;
        case 0x1cf114: goto L1cf114;
        case 0x1cf134: goto L1cf134;
        case 0x1cf154: goto L1cf154;
        case 0x1cf170: goto L1cf170;
        case 0x1cf1f0: goto L1cf1f0;
        case 0x1cf210: goto L1cf210;
        case 0x1cf230: goto L1cf230;
        case 0x1cf254: goto L1cf254;
        case 0x1cf284: goto L1cf284;
        case 0x1cf298: goto L1cf298;
        case 0x1cf2cc: goto L1cf2cc;
        case 0x1cf2fc: goto L1cf2fc;
        case 0x1cf31c: goto L1cf31c;
        case 0x1cf33c: goto L1cf33c;
        case 0x1cf380: goto L1cf380;
        case 0x1cf3b0: goto L1cf3b0;
        case 0x1cf3d0: goto L1cf3d0;
        case 0x1cf3f4: goto L1cf3f4;
        case 0x1cf404: goto L1cf404;
        case 0x1cf42c: goto L1cf42c;
        case 0x1cf45c: goto L1cf45c;
        case 0x1cf47c: goto L1cf47c;
        case 0x1cf49c: goto L1cf49c;
        case 0x1cf4b8: goto L1cf4b8;
        case 0x1cf4c8: goto L1cf4c8;
        case 0x1cf508: goto L1cf508;
        case 0x1cf53c: goto L1cf53c;
        case 0x1cf55c: goto L1cf55c;
        case 0x1cf570: goto L1cf570;
        case 0x1cf588: goto L1cf588;
        case 0x1cf59c: goto L1cf59c;
        case 0x1cf5cc: goto L1cf5cc;
        case 0x1cf5ec: goto L1cf5ec;
        case 0x1cf604: goto L1cf604;
        case 0x1cf618: goto L1cf618;
        case 0x1cf634: goto L1cf634;
        case 0x1cf668: goto L1cf668;
        case 0x1cf684: goto L1cf684;
        case 0x1cf6b0: goto L1cf6b0;
        case 0x1cf6d8: goto L1cf6d8;
        case 0x1cf6f4: goto L1cf6f4;
        case 0x1cf718: goto L1cf718;
        case 0x1cf744: goto L1cf744;
        case 0x1cf728: goto L1cf728;
        case 0x1cf7ac: goto L1cf7ac;
        case 0x1cf7b8: goto L1cf7b8;
        case 0x1cf7d4: goto L1cf7d4;
        case 0x1cf7f4: goto L1cf7f4;
        case 0x1cf814: goto L1cf814;
        case 0x1cf834: goto L1cf834;
        case 0x1cf83c: goto L1cf83c;
        case 0x1cf85c: goto L1cf85c;
        case 0x1cf878: goto L1cf878;
        case 0x1cf888: goto L1cf888;
        case 0x1cf8a8: goto L1cf8a8;
        case 0x1cf8e4: goto L1cf8e4;
        case 0x1cf930: goto L1cf930;
        case 0x1cf9d8: goto L1cf9d8;
        case 0x1cfa00: goto L1cfa00;
        case 0x1cfa1c: goto L1cfa1c;
        case 0x1cfa40: goto L1cfa40;
        case 0x1cfa6c: goto L1cfa6c;
        case 0x1cfa50: goto L1cfa50;
        case 0x1cfad4: goto L1cfad4;
        case 0x1cfae0: goto L1cfae0;
        case 0x1cfafc: goto L1cfafc;
        case 0x1cfb1c: goto L1cfb1c;
        case 0x1cfb30: goto L1cfb30;
        case 0x1cfb50: goto L1cfb50;
        case 0x1cfb58: goto L1cfb58;
        case 0x1cfb6c: goto L1cfb6c;
        case 0x1cfb8c: goto L1cfb8c;
        case 0x1cfba4: goto L1cfba4;
        case 0x1cfbc4: goto L1cfbc4;
        case 0x1cfc00: goto L1cfc00;
        case 0x1cfc3c: goto L1cfc3c;
        case 0x1cfc64: goto L1cfc64;
        case 0x1cfc80: goto L1cfc80;
        case 0x1cfca4: goto L1cfca4;
        case 0x1cfcd0: goto L1cfcd0;
        case 0x1cfcb4: goto L1cfcb4;
        case 0x1cfd38: goto L1cfd38;
        case 0x1cfd44: goto L1cfd44;
        case 0x1cfd60: goto L1cfd60;
        case 0x1cfd80: goto L1cfd80;
        case 0x1cfd9c: goto L1cfd9c;
        case 0x1cfdbc: goto L1cfdbc;
        case 0x1cfdc4: goto L1cfdc4;
        case 0x1cfdd8: goto L1cfdd8;
        case 0x1cfe04: goto L1cfe04;
        case 0x1cfe40: goto L1cfe40;
        case 0x1cfe7c: goto L1cfe7c;
        case 0x1cfeac: goto L1cfeac;
        case 0x1cfecc: goto L1cfecc;
        case 0x1cfef0: goto L1cfef0;
        case 0x1cff00: goto L1cff00;
        case 0x1cff28: goto L1cff28;
        case 0x1cff78: goto L1cff78;
        case 0x1cffb8: goto L1cffb8;
        case 0x1d000c: goto L1d000c;
        case 0x1d0038: goto L1d0038;
        case 0x1d0060: goto L1d0060;
        case 0x1d0080: goto L1d0080;
        case 0x1d0144: goto L1d0144;
        case 0x1d01f4: goto L1d01f4;
        case 0x1d0208: goto L1d0208;
        case 0x1d02c4: goto L1d02c4;
        case 0x1d02e0: goto L1d02e0;
        case 0x1d02fc: goto L1d02fc;
        case 0x1d033c: goto L1d033c;
        case 0x1d034c: goto L1d034c;
        case 0x1d035c: goto L1d035c;
        case 0x1d036c: goto L1d036c;
        case 0x1d03ac: goto L1d03ac;
        case 0x1d03d8: goto L1d03d8;
        case 0x1d0400: goto L1d0400;
        case 0x1d041c: goto L1d041c;
        case 0x1d0438: goto L1d0438;
        case 0x1d0454: goto L1d0454;
        case 0x1d0470: goto L1d0470;
        case 0x1d0480: goto L1d0480;
        case 0x1d04ac: goto L1d04ac;
        case 0x1d04d0: goto L1d04d0;
        case 0x1d04ec: goto L1d04ec;
        case 0x1d053c: goto L1d053c;
        case 0x1d0568: goto L1d0568;
        case 0x1d0590: goto L1d0590;
        case 0x1d05ac: goto L1d05ac;
        case 0x1d05c8: goto L1d05c8;
        case 0x1d05f8: goto L1d05f8;
        case 0x1d0614: goto L1d0614;
        case 0x1d0624: goto L1d0624;
        case 0x1d0650: goto L1d0650;
        case 0x1d0674: goto L1d0674;
        case 0x1d0690: goto L1d0690;
        case 0x1d06dc: goto L1d06dc;
        case 0x1d0704: goto L1d0704;
        case 0x1d072c: goto L1d072c;
        case 0x1d0848: goto L1d0848;
        case 0x1d0870: goto L1d0870;
        case 0x1d0890: goto L1d0890;
        case 0x1d08b8: goto L1d08b8;
        case 0x1d08e0: goto L1d08e0;
        case 0x1d0a60: goto L1d0a60;
        case 0x1d0a88: goto L1d0a88;
        case 0x1d0aa8: goto L1d0aa8;
        case 0x1d0ad4: goto L1d0ad4;
        case 0x1d0aec: goto L1d0aec;
        case 0x1d0b7c: goto L1d0b7c;
        case 0x1d0c08: goto L1d0c08;
        case 0x1d0c24: goto L1d0c24;
        case 0x1d0c3c: goto L1d0c3c;
        case 0x1d0c70: goto L1d0c70;
        case 0x1d0c84: goto L1d0c84;
        case 0x1ceadc: goto L1ceadc;
        default: break;
        }
        call.open(0x390, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[18] = r[4];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x12c) = r[5].uw[0];
        r[21] = {};
        r[4].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x127d40, 0x1cea40)) // C::__ct
            return;
    L1cea40:
        r[4].ud[0] = sx(call.sp() + 0x190);
        if (call.callGuest(8, 0x127d40, 0x1cea4c)) // C::__ct
            return;
    L1cea4c:
        DC_MEMBER(FrameAttributes, attrFloat, call.ram, call.sp() + 0x194) = 0x41a00000;
        r[2].ud[0] = 1;
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x198) = static_cast<uint8_t>(r[2].uw[0]);
        DC_MEMBER(FrameAttributes, renderBit, call.ram, call.sp() + 0x19b) = static_cast<uint8_t>(0);
        w.teigiFrameAnimCount = 0;
        r[5] = {};
        goto L1cea94;
        for (;;)
        {
        L1cea70:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(((r[5].uw[0] << 3) + r[5].uw[0]) << 4);
            r[2].ud[0] = 0x1d80000;
            r[2].ud[0] = sx(0x1d81f30u + r[3].uw[0]);
            DC_MEMBER(ObjAnimeSeq, type, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1cea94:
            r[2].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1cea70))
                return;
        }
        w.teigiPartsCount = 0;
        r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x12c));
        if (r[2].ud[0] == 0)
        {
            w.teigiFilePathCount = 0;
            w.teigiColCount = 0;
        }
        r[2].ud[0] = 0x1d80000;
        r[4].ud[0] = 0x1d81e20;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c288;
        if (call.callGuest(8, 0x105568, 0x1cead0)) // strcpy
            return;
    L1cead0:
        r[19] = {};
        goto L1d0d38;
        for (;;)
        {
        L1ceadc:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiDebugFlag(call.ram).tagId);
            r[16].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 4);
            r[2].ud[0] = 0x1d70000;
            r[2].ud[0] = 0x1d6b620;
            r[17].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ceb08)) // fptosi
                return;
        L1ceb08:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1ceb28)) // fptosi
                    return;
            L1ceb28:
                w.teigiDebug = r[2].uw[0];
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29c2d0;
                r[5].ud[0] = sx(w.teigiDebug);
                if (call.callGuest(8, 0x104698, 0x1ceb40)) // printf
                    return;
            }
        L1ceb40:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiRunSpeed(call.ram).tagId);
            f[20] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1ceb58)) // fptosi
                return;
        L1ceb58:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                w.dunMoveScale = f[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiLightC(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1ceb88)) // fptosi
                return;
        L1ceb88:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1ceba8)) // fptosi
                    return;
            L1ceba8:
                r[20] = r[2];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x270) = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                r[30].ud[0] = sx(call.sp() + 0x274);
                DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[23].ud[0] = sx(call.sp() + 0x278);
                DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x270);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1cec00)) // sceVu0Normalize
                    return;
            L1cec00:
                r[3].ud[0] = sx(r[20].uw[0] - 0x1);
                r[6].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df86b0u + r[6].uw[0]);
                DC_ELEMENT(TitleLightSet, dirX, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x270);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df86c0u + r[6].uw[0]);
                DC_ELEMENT(TitleLightSet, dirY, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, r[30].uw[0]);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df86d0u + r[6].uw[0]);
                DC_ELEMENT(TitleLightSet, dirZ, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, z, call.ram, r[23].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df86f0u + r[3].uw[0]);
                DC_MEMBER(TitleLightSet, colours[0].x, call.ram, r[2].uw[0]) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df86f4u + r[3].uw[0]);
                DC_MEMBER(TitleLightSet, colours[0].y, call.ram, r[2].uw[0]) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df86f8u + r[3].uw[0]);
                DC_MEMBER(TitleLightSet, colours[0].z, call.ram, r[2].uw[0]) = f[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiAmbient(call.ram).tagId);
            f[20] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cecc0)) // fptosi
                return;
        L1cecc0:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                r[1].ud[0] = 0x1e00000;
                mainAmbientLight(call.ram).x = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                r[1].ud[0] = 0x1e00000;
                mainAmbientLight(call.ram).y = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[1].ud[0] = 0x1e00000;
                mainAmbientLight(call.ram).z = f[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiUraLightC(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1ced24)) // fptosi
                return;
        L1ced24:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1ced44)) // fptosi
                    return;
            L1ced44:
                r[20] = r[2];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x280) = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                r[30].ud[0] = sx(call.sp() + 0x284);
                DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[23].ud[0] = sx(call.sp() + 0x288);
                DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x280);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1ced9c)) // sceVu0Normalize
                    return;
            L1ced9c:
                r[3].ud[0] = sx(r[20].uw[0] - 0x1);
                r[6].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df8740u + r[6].uw[0]);
                DC_ELEMENT(TitleLightSet, dirX, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x280);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df8750u + r[6].uw[0]);
                DC_ELEMENT(TitleLightSet, dirY, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, r[30].uw[0]);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df8760u + r[6].uw[0]);
                DC_ELEMENT(TitleLightSet, dirZ, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, z, call.ram, r[23].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df8780u + r[3].uw[0]);
                DC_MEMBER(TitleLightSet, colours[0].x, call.ram, r[2].uw[0]) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df8784u + r[3].uw[0]);
                DC_MEMBER(TitleLightSet, colours[0].y, call.ram, r[2].uw[0]) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1e00000;
                r[2].ud[0] = sx(0x1df8788u + r[3].uw[0]);
                DC_MEMBER(TitleLightSet, colours[0].z, call.ram, r[2].uw[0]) = f[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiUraAmbient(call.ram).tagId);
            f[20] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cee5c)) // fptosi
                return;
        L1cee5c:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                r[1].ud[0] = 0x1e00000;
                subAmbientLight(call.ram).x = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                r[1].ud[0] = 0x1e00000;
                subAmbientLight(call.ram).y = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[1].ud[0] = 0x1e00000;
                subAmbientLight(call.ram).z = f[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiFog(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1ceec0)) // fptosi
                return;
        L1ceec0:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                mainFogRate(call.ram).fogNear = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                mainFogRate(call.ram).fogFar = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                mainFogRate(call.ram).fogParam2 = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                mainFogRate(call.ram).fogParam3 = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cef40)) // fptoui
                    return;
            L1cef40:
                r[1].ud[0] = 0x2a0000;
                w.dunFogColour[0] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cef60)) // fptoui
                    return;
            L1cef60:
                r[1].ud[0] = 0x2a0000;
                w.dunFogColour[1] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cef80)) // fptoui
                    return;
            L1cef80:
                r[1].ud[0] = 0x2a0000;
                w.dunFogColour[2] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 1;
                DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x19c) = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiBgCol(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cefa4)) // fptosi
                return;
        L1cefa4:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cefc4)) // fptoui
                    return;
            L1cefc4:
                r[1].ud[0] = 0x2a0000;
                w.dunBgColour[0] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cefe4)) // fptoui
                    return;
            L1cefe4:
                r[1].ud[0] = 0x2a0000;
                w.dunBgColour[1] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf004)) // fptoui
                    return;
            L1cf004:
                r[1].ud[0] = 0x2a0000;
                w.dunBgColour[2] = static_cast<uint8_t>(r[2].uw[0]);
                r[1].ud[0] = 0x2a0000;
                r[2].ud[0] = w.dunBgColour[0];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fadd(call.ctx, f[12], f[12]);
                }
                r[1].ud[0] = 0x2a0000;
                r[2].ud[0] = w.dunBgColour[1];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                    f[13] = bozo::fadd(call.ctx, f[13], f[13]);
                }
                r[1].ud[0] = 0x2a0000;
                r[2].ud[0] = w.dunBgColour[2];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[14] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[14] = bozo::ps2f::fromInt(f[0]);
                    f[14] = bozo::fadd(call.ctx, f[14], f[14]);
                }
                r[2].ud[0] = 0x43000000;
                f[15] = r[2].uw[0];
                if (call.callGuest(8, 0x12e090, 0x1cf0dc)) // MGSetBGColor
                    return;
            }
        L1cf0dc:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiUraBgCol(call.ram).tagId);
            f[20] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cf0f4)) // fptosi
                return;
        L1cf0f4:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf114)) // fptoui
                    return;
            L1cf114:
                r[1].ud[0] = 0x2a0000;
                w.dunBgColour2[0] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf134)) // fptoui
                    return;
            L1cf134:
                r[1].ud[0] = 0x2a0000;
                w.dunBgColour2[1] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf154)) // fptoui
                    return;
            L1cf154:
                r[1].ud[0] = 0x2a0000;
                w.dunBgColour2[2] = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiUraFog(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cf170)) // fptosi
                return;
        L1cf170:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                subFogRate(call.ram).fogNear = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                subFogRate(call.ram).fogFar = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                subFogRate(call.ram).fogParam2 = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                subFogRate(call.ram).fogParam3 = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf1f0)) // fptoui
                    return;
            L1cf1f0:
                r[1].ud[0] = 0x2a0000;
                w.dunFogColour2[0] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf210)) // fptoui
                    return;
            L1cf210:
                r[1].ud[0] = 0x2a0000;
                w.dunFogColour2[1] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1cf230)) // fptoui
                    return;
            L1cf230:
                r[1].ud[0] = 0x2a0000;
                w.dunFogColour2[2] = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 1;
                DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x19c) = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiSetPath(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cf254)) // fptosi
                return;
        L1cf254:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[5].ud[0] = sx(0x1d65c20u + r[3].uw[0]);
                r[2].ud[0] = 0x1d80000;
                r[4].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1cf284)) // strcpy
                    return;
            }
        L1cf284:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiViewLevel(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf298)) // fptosi
                return;
        L1cf298:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[2].ud[0] = sx(world().nowDngMap);
                DC_FIELD(DngMap, viewLevel, call.ram, r[2].uw[0]) = f[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiBgModel(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf2cc)) // fptosi
                return;
        L1cf2cc:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x388);
                if (call.callGuest(8, 0x13f720, 0x1cf2fc)) // GetPackFile
                    return;
            L1cf2fc:
                r[20] = r[2];
                if (r[20].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c2e0;
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x104698, 0x1cf31c)) // printf
                        return;
                }
            L1cf31c:
                r[4] = r[20];
                r[2].ud[0] = 0x1f00000;
                r[5].ud[0] = 0x1f06650;
                r[6] = {};
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1cf33c)) // LoadMDSFile
                    return;
            L1cf33c:
                r[20] = r[2];
                r[3].ud[0] = sx(world().nowDngMap);
                r[2].ud[0] = sx(DC_FIELD(DngMap, bgModelCount, call.ram, r[3].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    DC_ELEMENT(DngMap, bgModels, call.ram, ((r[2].uw[0] << 2) + r[3].uw[0]) + 0x478) = r[20].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(DngMap, bgModelCount, call.ram, r[3].uw[0]) + 0x1);
                    DC_FIELD(DngMap, bgModelCount, call.ram, r[3].uw[0]) = r[2].uw[0];
                }
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiDrawFlag(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf380)) // fptosi
                return;
        L1cf380:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(world().nowDngMap);
                r[5] = r[20];
                if (call.callGuest(8, 0x1c2330, 0x1cf3b0)) // CDungeonMap::GetFrameSearch
                    return;
            L1cf3b0:
                r[23] = r[2];
                if (r[23].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c2f0;
                    r[5] = r[20];
                    if (call.callGuest(8, 0x104698, 0x1cf3d0)) // printf
                        return;
                L1cf3d0:
                    if (call.checkpoint(32, 0x1cf3d0))
                        return;
                    goto L1cf3d0;
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[20] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1cf3f4)) // fptosi
                    return;
            L1cf3f4:
                r[20].ud[0] = 2;
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1cf404)) // fptosi
                    return;
            L1cf404:
                if (r[2].ud[0] != 0)
                {
                    r[20].ud[0] = 1;
                }
                DC_FIELD(CFrame, attr.drawFlags, call.ram, r[23].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
                DC_FIELD(CFrame, collisionFlags, call.ram, r[23].uw[0]) = r[20].uw[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiDummyModel(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf42c)) // fptosi
                return;
        L1cf42c:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x388);
                if (call.callGuest(8, 0x13f720, 0x1cf45c)) // GetPackFile
                    return;
            L1cf45c:
                r[20] = r[2];
                if (r[20].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c2e0;
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x104698, 0x1cf47c)) // printf
                        return;
                }
            L1cf47c:
                r[4] = r[20];
                r[2].ud[0] = 0x1f00000;
                r[5].ud[0] = 0x1f06650;
                r[6] = {};
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1cf49c)) // LoadMDSFile
                    return;
            L1cf49c:
                r[20] = r[2];
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x190);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x128b50, 0x1cf4b8)) // C::SetAttr
                    return;
            L1cf4b8:
                r[4] = r[20];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x125ef0, 0x1cf4c8)) // SetFrameAttr
                    return;
            L1cf4c8:
                r[3].ud[0] = sx(world().nowDngMap);
                r[2].ud[0] = sx(DC_FIELD(DngMap, dummyModelCount, call.ram, r[3].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    DC_ELEMENT(DngMap, dummyModels, call.ram, ((r[2].uw[0] << 2) + r[3].uw[0]) + 0x46c) = r[20].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(DngMap, dummyModelCount, call.ram, r[3].uw[0]) + 0x1);
                    DC_FIELD(DngMap, dummyModelCount, call.ram, r[3].uw[0]) = r[2].uw[0];
                }
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiDranParts(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf508)) // fptosi
                return;
        L1cf508:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[23].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[18];
                r[5] = r[23];
                r[6].ud[0] = sx(call.sp() + 0x388);
                if (call.callGuest(8, 0x13f720, 0x1cf53c)) // GetPackFile
                    return;
            L1cf53c:
                r[20] = r[2];
                if (r[20].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c2e0;
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x104698, 0x1cf55c)) // printf
                        return;
                }
            L1cf55c:
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29c310;
                r[5] = r[23];
                if (call.callGuest(8, 0x104698, 0x1cf570)) // printf
                    return;
            L1cf570:
                r[4].ud[0] = sx(world().nowDranMapField);
                r[5] = r[20];
                r[2].ud[0] = 0x1f00000;
                r[6].ud[0] = 0x1f06650;
                if (call.callGuest(8, 0x1cd3c0, 0x1cf588)) // CDranMapField::LoadModel
                    return;
            }
        L1cf588:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiDranCols(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf59c)) // fptosi
                return;
        L1cf59c:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x388);
                if (call.callGuest(8, 0x13f720, 0x1cf5cc)) // GetPackFile
                    return;
            L1cf5cc:
                r[20] = r[2];
                if (r[20].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c2e0;
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x104698, 0x1cf5ec)) // printf
                        return;
                }
            L1cf5ec:
                r[4].ud[0] = sx(world().nowDranMapField);
                r[5] = r[20];
                r[2].ud[0] = 0x1f00000;
                r[6].ud[0] = 0x1f06650;
                if (call.callGuest(8, 0x1cd610, 0x1cf604)) // CDranMapField::LoadCollision
                    return;
            }
        L1cf604:
            r[20].ud[0] = sx(gpWord(call, -0x7818));
            f[20] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cf618)) // fptosi
                return;
        L1cf618:
            if (r[20].ud[0] == r[2].ud[0])
            {
                DC_MEMBER(TeigiMdsLoadFrame, slot, call.ram, call.sp() + 0xc0) = 0;
            }
            r[20].ud[0] = sx(gpWord(call, -0x7810));
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cf634)) // fptosi
                return;
        L1cf634:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(w.teigiPartsCount);
                w.teigiPartsCount = r[2].uw[0] + 0x1;
                r[2].ud[0] = sd(sx(w.teigiPartsCount)) < 72 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c320;
                    if (call.callGuest(8, 0x104698, 0x1cf668)) // printf
                        return;
                L1cf668:
                    if (call.checkpoint(32, 0x1cf668))
                        return;
                    goto L1cf668;
                }
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtBase(call.ram).tagId);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1cf684)) // fptosi
                return;
        L1cf684:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sd(sx(DC_MEMBER(TeigiMdsLoadFrame, slot, call.ram, call.sp() + 0xc0))) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c330;
                    r[5].ud[0] = sx(w.teigiPartsCount);
                    if (call.callGuest(8, 0x104698, 0x1cf6b0)) // printf
                        return;
                L1cf6b0:
                    if (call.checkpoint(32, 0x1cf6b0))
                        return;
                    goto L1cf6b0;
                }
                r[5].ud[0] = sx(w.teigiFilePathCount);
                r[2].ud[0] = sd(r[5].ud[0]) < 72 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c350;
                    if (call.callGuest(8, 0x104698, 0x1cf6d8)) // printf
                        return;
                L1cf6d8:
                    if (call.checkpoint(32, 0x1cf6d8))
                        return;
                    goto L1cf6d8;
                }
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                r[2].ud[0] = 0x1d80000;
                r[5].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1cf6f4)) // strcpy
                    return;
            L1cf6f4:
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                if (call.callGuest(8, 0x1052f0, 0x1cf718)) // strcat
                    return;
            L1cf718:
                r[22].ud[0] = sx(0xffffffff);
                r[20] = {};
                goto L1cf754;
                for (;;)
                {
                L1cf728:
                    r[3].ud[0] = sx(r[20].uw[0] << 6);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = 0x1d83a20;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x105420, 0x1cf744)) // strcmp
                        return;
                L1cf744:
                    if (r[2].ud[0] == 0)
                    {
                        r[22] = r[20];
                    }
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                L1cf754:
                    r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(w.teigiFilePathCount)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1cf728))
                        return;
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[22].ud[0] != r[2].ud[0])
                {
                    r[3].ud[0] = sx(r[22].uw[0] << 2);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = sx(0x1d84c20u + r[3].uw[0]);
                    r[22].ud[0] = sx(DC_ELEMENT(TeigiLoads, files, call.ram, r[2].uw[0]));
                }
                else
                {
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x12c));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29c368;
                        r[5].ud[0] = sx(call.sp() + 0x1f0);
                        if (call.callGuest(8, 0x104698, 0x1cf7ac)) // printf
                            return;
                    L1cf7ac:
                        r[4].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x101770, 0x1cf7b8)) // exit
                            return;
                    }
                L1cf7b8:
                    if (r[18].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x1f0);
                        r[6].ud[0] = sx(call.sp() + 0x388);
                        if (call.callGuest(8, 0x13f720, 0x1cf7d4)) // GetPackFile
                            return;
                    L1cf7d4:
                        r[20] = r[2];
                        if (r[20].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c2e0;
                            r[5].ud[0] = sx(call.sp() + 0x1f0);
                            if (call.callGuest(8, 0x104698, 0x1cf7f4)) // printf
                                return;
                        }
                    L1cf7f4:
                        r[4] = r[20];
                        r[2].ud[0] = 0x1f00000;
                        r[5].ud[0] = 0x1f06650;
                        r[6] = {};
                        r[7] = {};
                        r[8] = {};
                        if (call.callGuest(8, 0x1262b0, 0x1cf814)) // LoadMDSFile
                            return;
                    L1cf814:
                        r[22] = r[2];
                    }
                    else
                    {
                        r[5].ud[0] = sx(world().readBuffer);
                        r[4].ud[0] = sx(call.sp() + 0x1f0);
                        r[6] = {};
                        if (call.callGuest(8, 0x13f360, 0x1cf834)) // LoadFile
                            return;
                    L1cf834:
                        if (call.callGuest(8, 0x153f70, 0x1cf83c)) // wait_now_loading_vsync
                            return;
                    L1cf83c:
                        r[4].ud[0] = sx(world().readBuffer);
                        r[2].ud[0] = 0x1f00000;
                        r[5].ud[0] = 0x1f06650;
                        r[6] = {};
                        r[7] = {};
                        r[8] = {};
                        if (call.callGuest(8, 0x1262b0, 0x1cf85c)) // LoadMDSFile
                            return;
                    L1cf85c:
                        r[22] = r[2];
                    }
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x190);
                    r[6].ud[0] = 1;
                    r[7].ud[0] = 0x40;
                    if (call.callGuest(8, 0x128b50, 0x1cf878)) // C::SetAttr
                        return;
                L1cf878:
                    r[4] = r[22];
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x125ef0, 0x1cf888)) // SetFrameAttr
                        return;
                L1cf888:
                    r[2].ud[0] = sx(w.teigiFilePathCount);
                    r[3].ud[0] = sx(r[2].uw[0] << 6);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = 0x1d83a20;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x105568, 0x1cf8a8)) // strcpy
                        return;
                L1cf8a8:
                    r[2].ud[0] = sx(w.teigiFilePathCount);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = sx(0x1d84c20u + r[3].uw[0]);
                    DC_ELEMENT(TeigiLoads, files, call.ram, r[2].uw[0]) = r[22].uw[0];
                    r[2].ud[0] = sx(w.teigiFilePathCount);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    w.teigiFilePathCount = r[2].uw[0];
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1cf8e4)) // fptosi
                    return;
            L1cf8e4:
                r[20] = r[2];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[22] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[21] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[20] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1cf930)) // fptosi
                    return;
            L1cf930:
                r[7].ud[0] = sx(w.teigiPartsCount);
                r[6].ud[0] = sx(world().nowDngMap);
                r[1].ud[0] = sd(r[7].ud[0]) < 72 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[8].ud[0] = sx((((((r[7].uw[0] << 3) - r[7].uw[0]) << 2) + r[7].uw[0]) << 4) + r[6].uw[0]);
                    r[7].ud[0] = sx((DC_MEMBER(TeigiMdsLoadFrame, slot, call.ram, call.sp() + 0xc0) << 2) + r[8].uw[0]);
                    DC_MEMBER(DngMap, parts[0].subFrames[0], call.ram, r[7].uw[0] + 0x640) = r[22].uw[0];
                    f[1] = 0x41200000;
                    r[6].ud[0] = sx((DC_MEMBER(TeigiMdsLoadFrame, slot, call.ram, call.sp() + 0xc0) << 4) + r[8].uw[0]);
                    DC_MEMBER(DngMap, parts[0].subOffsets[0].x, call.ram, r[6].uw[0] + 0x5a0) = bozo::fmul(call.ctx, f[1], f[20]);
                    DC_MEMBER(DngMap, parts[0].subOffsets[0].y, call.ram, r[6].uw[0] + 0x5a4) = bozo::fmul(call.ctx, f[1], f[21]);
                    DC_MEMBER(DngMap, parts[0].subOffsets[0].z, call.ram, r[6].uw[0] + 0x5a8) = bozo::fmul(call.ctx, f[1], f[22]);
                    r[3].ud[0] = 0x3f800000;
                    DC_MEMBER(DngMap, parts[0].subOffsets[0].w, call.ram, r[6].uw[0] + 0x5ac) = r[3].uw[0];
                    f[0] = bozo::ps2f::fromInt(r[20].uw[0]);
                    DC_MEMBER(DngMap, parts[0].subTurns[0], call.ram, r[7].uw[0] + 0x600) = f[0];
                    DC_MEMBER(CDungeonParts, half000, call.ram, r[8].uw[0] + 0x490) = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(DC_MEMBER(TeigiMdsLoadFrame, slot, call.ram, call.sp() + 0xc0) + 0x1);
                DC_MEMBER(TeigiMdsLoadFrame, slot, call.ram, call.sp() + 0xc0) = r[2].uw[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtCols(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cf9d8)) // fptosi
                return;
        L1cf9d8:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(w.teigiColCount);
                r[2].ud[0] = sd(r[5].ud[0]) < 72 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c380;
                    if (call.callGuest(8, 0x104698, 0x1cfa00)) // printf
                        return;
                L1cfa00:
                    if (call.checkpoint(32, 0x1cfa00))
                        return;
                    goto L1cfa00;
                }
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                r[2].ud[0] = 0x1d80000;
                r[5].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1cfa1c)) // strcpy
                    return;
            L1cfa1c:
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                if (call.callGuest(8, 0x1052f0, 0x1cfa40)) // strcat
                    return;
            L1cfa40:
                r[21].ud[0] = sx(0xffffffff);
                r[20] = {};
                goto L1cfa7c;
                for (;;)
                {
                L1cfa50:
                    r[3].ud[0] = sx(r[20].uw[0] << 6);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = 0x1d84d40;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x105420, 0x1cfa6c)) // strcmp
                        return;
                L1cfa6c:
                    if (r[2].ud[0] == 0)
                    {
                        r[21] = r[20];
                    }
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                L1cfa7c:
                    r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(w.teigiColCount)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1cfa50))
                        return;
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[21].ud[0] != r[2].ud[0])
                {
                    r[3].ud[0] = sx(r[21].uw[0] << 2);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = sx(0x1d87140u + r[3].uw[0]);
                    r[21].ud[0] = sx(DC_ELEMENT(TeigiLoads, cols, call.ram, r[2].uw[0]));
                }
                else
                {
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x12c));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29c3a0;
                        r[5].ud[0] = sx(call.sp() + 0x1f0);
                        if (call.callGuest(8, 0x104698, 0x1cfad4)) // printf
                            return;
                    L1cfad4:
                        r[4].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x101770, 0x1cfae0)) // exit
                            return;
                    }
                L1cfae0:
                    if (r[18].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x1f0);
                        r[6].ud[0] = sx(call.sp() + 0x388);
                        if (call.callGuest(8, 0x13f720, 0x1cfafc)) // GetPackFile
                            return;
                    L1cfafc:
                        r[20] = r[2];
                        if (r[20].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c2e0;
                            r[5].ud[0] = sx(call.sp() + 0x1f0);
                            if (call.callGuest(8, 0x104698, 0x1cfb1c)) // printf
                                return;
                        }
                    L1cfb1c:
                        r[4] = r[20];
                        r[2].ud[0] = 0x1f00000;
                        r[5].ud[0] = 0x1f06650;
                        if (call.callGuest(8, 0x126f70, 0x1cfb30)) // LoadCollisionFile
                            return;
                    L1cfb30:
                        r[21] = r[2];
                    }
                    else
                    {
                        r[5].ud[0] = sx(world().readBuffer);
                        r[4].ud[0] = sx(call.sp() + 0x1f0);
                        r[6] = {};
                        if (call.callGuest(8, 0x13f360, 0x1cfb50)) // LoadFile
                            return;
                    L1cfb50:
                        if (call.callGuest(8, 0x153f70, 0x1cfb58)) // wait_now_loading_vsync
                            return;
                    L1cfb58:
                        r[4].ud[0] = sx(world().readBuffer);
                        r[2].ud[0] = 0x1f00000;
                        r[5].ud[0] = 0x1f06650;
                        if (call.callGuest(8, 0x126f70, 0x1cfb6c)) // LoadCollisionFile
                            return;
                    L1cfb6c:
                        r[21] = r[2];
                    }
                    DC_FIELD(CFrame, collisionFlags, call.ram, r[21].uw[0]) = 1;
                    r[4] = r[21];
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29c3b8;
                    if (call.callGuest(8, 0x128700, 0x1cfb8c)) // CFrame::SearchFrame
                        return;
                L1cfb8c:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29c3d0;
                        if (call.callGuest(8, 0x104698, 0x1cfba4)) // printf
                            return;
                    }
                L1cfba4:
                    r[2].ud[0] = sx(w.teigiColCount);
                    r[3].ud[0] = sx(r[2].uw[0] << 6);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = 0x1d84d40;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x105568, 0x1cfbc4)) // strcpy
                        return;
                L1cfbc4:
                    r[2].ud[0] = sx(w.teigiColCount);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = sx(0x1d87140u + r[3].uw[0]);
                    DC_ELEMENT(TeigiLoads, cols, call.ram, r[2].uw[0]) = r[21].uw[0];
                    r[2].ud[0] = sx(w.teigiColCount);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    w.teigiColCount = r[2].uw[0];
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1cfc00)) // fptosi
                    return;
            L1cfc00:
                r[6].ud[0] = sx(w.teigiPartsCount);
                r[7].ud[0] = sx(world().nowDngMap);
                r[3].ud[0] = sx((((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[6].uw[0]) << 4) + r[7].uw[0]);
                DC_MEMBER(CDungeonParts, mainFrame, call.ram, r[3].uw[0] + 0x49c) = r[21].uw[0];
                DC_MEMBER(CDungeonParts, mainTurns, call.ram, r[3].uw[0] + 0x4a0) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtCam(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cfc3c)) // fptosi
                return;
        L1cfc3c:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(w.teigiColCount);
                r[2].ud[0] = sd(r[5].ud[0]) < 72 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c380;
                    if (call.callGuest(8, 0x104698, 0x1cfc64)) // printf
                        return;
                L1cfc64:
                    if (call.checkpoint(32, 0x1cfc64))
                        return;
                    goto L1cfc64;
                }
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                r[2].ud[0] = 0x1d80000;
                r[5].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1cfc80)) // strcpy
                    return;
            L1cfc80:
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                if (call.callGuest(8, 0x1052f0, 0x1cfca4)) // strcat
                    return;
            L1cfca4:
                r[23].ud[0] = sx(0xffffffff);
                r[20] = {};
                goto L1cfce0;
                for (;;)
                {
                L1cfcb4:
                    r[3].ud[0] = sx(r[20].uw[0] << 6);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = 0x1d84d40;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x105420, 0x1cfcd0)) // strcmp
                        return;
                L1cfcd0:
                    if (r[2].ud[0] == 0)
                    {
                        r[23] = r[20];
                    }
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                L1cfce0:
                    r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(w.teigiColCount)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1cfcb4))
                        return;
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[23].ud[0] != r[2].ud[0])
                {
                    r[3].ud[0] = sx(r[23].uw[0] << 2);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = sx(0x1d87140u + r[3].uw[0]);
                    r[20].ud[0] = sx(DC_ELEMENT(TeigiLoads, cols, call.ram, r[2].uw[0]));
                }
                else
                {
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x12c));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29c3f0;
                        r[5].ud[0] = sx(call.sp() + 0x1f0);
                        if (call.callGuest(8, 0x104698, 0x1cfd38)) // printf
                            return;
                    L1cfd38:
                        r[4].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x101770, 0x1cfd44)) // exit
                            return;
                    }
                L1cfd44:
                    if (r[18].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x1f0);
                        r[6].ud[0] = sx(call.sp() + 0x388);
                        if (call.callGuest(8, 0x13f720, 0x1cfd60)) // GetPackFile
                            return;
                    L1cfd60:
                        r[20] = r[2];
                        if (r[20].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c2e0;
                            r[5].ud[0] = sx(call.sp() + 0x1f0);
                            if (call.callGuest(8, 0x104698, 0x1cfd80)) // printf
                                return;
                        L1cfd80:
                            if (call.checkpoint(32, 0x1cfd80))
                                return;
                            goto L1cfd80;
                        }
                        r[4] = r[20];
                        r[2].ud[0] = 0x1f00000;
                        r[5].ud[0] = 0x1f06650;
                        if (call.callGuest(8, 0x126f70, 0x1cfd9c)) // LoadCollisionFile
                            return;
                    L1cfd9c:
                        r[20] = r[2];
                    }
                    else
                    {
                        r[5].ud[0] = sx(world().readBuffer);
                        r[4].ud[0] = sx(call.sp() + 0x1f0);
                        r[6] = {};
                        if (call.callGuest(8, 0x13f360, 0x1cfdbc)) // LoadFile
                            return;
                    L1cfdbc:
                        if (call.callGuest(8, 0x153f70, 0x1cfdc4)) // wait_now_loading_vsync
                            return;
                    L1cfdc4:
                        r[4].ud[0] = sx(world().readBuffer);
                        r[2].ud[0] = 0x1f00000;
                        r[5].ud[0] = 0x1f06650;
                        if (call.callGuest(8, 0x126f70, 0x1cfdd8)) // LoadCollisionFile
                            return;
                    L1cfdd8:
                        r[20] = r[2];
                    }
                    word(call, r[20].uw[0]) = 1;
                    r[2].ud[0] = sx(w.teigiColCount);
                    r[3].ud[0] = sx(r[2].uw[0] << 6);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = 0x1d84d40;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    if (call.callGuest(8, 0x105568, 0x1cfe04)) // strcpy
                        return;
                L1cfe04:
                    r[2].ud[0] = sx(w.teigiColCount);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x1d80000;
                    r[2].ud[0] = sx(0x1d87140u + r[3].uw[0]);
                    DC_ELEMENT(TeigiLoads, cols, call.ram, r[2].uw[0]) = r[20].uw[0];
                    r[2].ud[0] = sx(w.teigiColCount);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    w.teigiColCount = r[2].uw[0];
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1cfe40)) // fptosi
                    return;
            L1cfe40:
                r[6].ud[0] = sx(w.teigiPartsCount);
                r[7].ud[0] = sx(world().nowDngMap);
                r[3].ud[0] = sx((((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[6].uw[0]) << 4) + r[7].uw[0]);
                DC_MEMBER(CDungeonParts, extraFrame, call.ram, r[3].uw[0] + 0x494) = r[20].uw[0];
                DC_MEMBER(CDungeonParts, half008, call.ram, r[3].uw[0] + 0x498) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtDrawFlag(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cfe7c)) // fptosi
                return;
        L1cfe7c:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[22];
                r[5] = r[20];
                if (call.callGuest(8, 0x128700, 0x1cfeac)) // CFrame::SearchFrame
                    return;
            L1cfeac:
                r[23] = r[2];
                if (r[23].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c2f0;
                    r[5] = r[20];
                    if (call.callGuest(8, 0x104698, 0x1cfecc)) // printf
                        return;
                L1cfecc:
                    if (call.checkpoint(32, 0x1cfecc))
                        return;
                    goto L1cfecc;
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[20] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1cfef0)) // fptosi
                    return;
            L1cfef0:
                r[20].ud[0] = 2;
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1cff00)) // fptosi
                    return;
            L1cff00:
                if (r[2].ud[0] != 0)
                {
                    r[20].ud[0] = 1;
                }
                DC_FIELD(CFrame, attr.drawFlags, call.ram, r[23].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
                DC_FIELD(CFrame, collisionFlags, call.ram, r[23].uw[0]) = r[20].uw[0];
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtGlight(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cff28)) // fptosi
                return;
        L1cff28:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27a6a0;
                r[3].ud[0] = sx(call.sp() + 0x290);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27a6b0;
                r[3].ud[0] = sx(call.sp() + 0x2a0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c410;
                    if (call.callGuest(8, 0x104698, 0x1cff78)) // printf
                        return;
                L1cff78:
                    goto L1d006c;
                }
                r[2].ud[0] = 0x1d80000;
                r[4].ud[0] = sx(0x1d81f20u + (((r[3].uw[0] << 3) + r[3].uw[0]) << 4));
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x105568, 0x1cffb8)) // strcpy
                    return;
            L1cffb8:
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[5].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = sx(0x1d81f30u + r[5].uw[0]);
                DC_MEMBER(ObjAnimeSeq, type, call.ram, r[2].uw[0]) = 3;
                r[3].ud[0] = 6;
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = sx(0x1d81f34u + r[5].uw[0]);
                DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = sx(0x1d81f20u + r[5].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x20);
                r[5].ud[0] = sx(call.sp() + 0x290);
                if (call.callGuest(8, 0x121830, 0x1d000c)) // sceVu0CopyVector
                    return;
            L1d000c:
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = sx(0x1d81f20u + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x30);
                r[5].ud[0] = sx(call.sp() + 0x2a0);
                if (call.callGuest(8, 0x121830, 0x1d0038)) // sceVu0CopyVector
                    return;
            L1d0038:
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = 0x1d81f20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[22];
                if (call.callGuest(8, 0x165d00, 0x1d0060)) // InitObjAnime
                    return;
            L1d0060:
                r[2].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                w.teigiFrameAnimCount = r[2].uw[0];
            }
        L1d006c:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtLight(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d0080)) // fptosi
                return;
        L1d0080:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(w.teigiPartsCount);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[2] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[1] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[2].uw[0]);
                r[6].ud[0] = sx((((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[3].uw[0]) << 4) + world().nowDngMap);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[6].uw[0] + 0x4a2)));
                r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    DC_MEMBER(FVector, x, call.ram, ((r[2].uw[0] << 4) + r[6].uw[0]) + 0x4b0) = f[0];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[6].uw[0] + 0x4a2)));
                    DC_MEMBER(FVector, y, call.ram, ((r[2].uw[0] << 4) + r[6].uw[0]) + 0x4b4) = f[1];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[6].uw[0] + 0x4a2)));
                    DC_MEMBER(FVector, z, call.ram, ((r[2].uw[0] << 4) + r[6].uw[0]) + 0x4b8) = f[2];
                    r[3].ud[0] = 2;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[6].uw[0] + 0x4a2)));
                    DC_ELEMENT(CDungeonParts, pointKinds, call.ram, (r[2].uw[0] + r[6].uw[0]) + 0x510) = static_cast<uint8_t>(r[3].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[6].uw[0] + 0x4a2)));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    DC_MEMBER(CDungeonParts, pointCount, call.ram, r[6].uw[0] + 0x4a2) = static_cast<uint16_t>(r[2].uw[0]);
                }
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtHealZone(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d0144)) // fptosi
                return;
        L1d0144:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[1] = 0x41200000;
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2b0) = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[1], call.ram, r[3].uw[0]));
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2b4) = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2b8) = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                f[13] = bozo::fmul(call.ctx, f[1], f[0]);
                r[3].ud[0] = sx(w.teigiPartsCount);
                r[3].ud[0] = sx(((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[3].uw[0]) << 4);
                r[2].ud[0] = sx(world().nowDngMap + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x490);
                r[5].ud[0] = sx(call.sp() + 0x2b0);
                if (call.callGuest(8, 0x1c1670, 0x1d01f4)) // CDungeonParts::SetHealZone
                    return;
            }
        L1d01f4:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtWater(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d0208)) // fptosi
                return;
        L1d0208:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[1] = 0x41200000;
                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[1], call.ram, r[3].uw[0]));
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2e0) = f[0];
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2c0) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]));
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2f0) = f[0];
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2d0) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]));
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2f4) = f[0];
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2e4) = f[0];
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2d4) = f[0];
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2c4) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]));
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2d8) = f[0];
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2c8) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]));
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2f8) = f[0];
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2e8) = f[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1d02c4)) // fptoui
                    return;
            L1d02c4:
                DC_MEMBER(TeigiMdsLoadFrame, waterRed, call.ram, call.sp() + 0xd0) = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b640u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[8], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1d02e0)) // fptoui
                    return;
            L1d02e0:
                DC_MEMBER(TeigiMdsLoadFrame, waterGreen, call.ram, call.sp() + 0xe0) = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b644u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[9], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x111140, 0x1d02fc)) // fptoui
                    return;
            L1d02fc:
                DC_MEMBER(TeigiMdsLoadFrame, waterBlue, call.ram, call.sp() + 0xf0) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = sx(w.teigiPartsCount);
                r[30].ud[0] = sx(world().nowDngMap);
                r[3].ud[0] = 1;
                r[23].ud[0] = sx(((((r[4].uw[0] << 3) - r[4].uw[0]) << 2) + r[4].uw[0]) << 4);
                r[2].ud[0] = sx(r[23].uw[0] + r[30].uw[0]);
                DC_MEMBER(CDungeonParts, waterSet, call.ram, r[2].uw[0] + 0x520) = r[3].uw[0];
                r[20].ud[0] = sx(r[2].uw[0] + 0x490);
                r[4].ud[0] = sx(r[20].uw[0] + 0xa0);
                r[5].ud[0] = sx(call.sp() + 0x2c0);
                if (call.callGuest(8, 0x121830, 0x1d033c)) // sceVu0CopyVector
                    return;
            L1d033c:
                r[4].ud[0] = sx(r[20].uw[0] + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0x2d0);
                if (call.callGuest(8, 0x121830, 0x1d034c)) // sceVu0CopyVector
                    return;
            L1d034c:
                r[4].ud[0] = sx(r[20].uw[0] + 0xc0);
                r[5].ud[0] = sx(call.sp() + 0x2e0);
                if (call.callGuest(8, 0x121830, 0x1d035c)) // sceVu0CopyVector
                    return;
            L1d035c:
                r[4].ud[0] = sx(r[20].uw[0] + 0xd0);
                r[5].ud[0] = sx(call.sp() + 0x2f0);
                if (call.callGuest(8, 0x121830, 0x1d036c)) // sceVu0CopyVector
                    return;
            L1d036c:
                r[2].ud[0] = DC_MEMBER(TeigiMdsLoadFrame, waterRed, call.ram, call.sp() + 0xd0);
                r[2] = r[2];
                r[3].ud[0] = sx(r[23].uw[0] + r[30].uw[0]);
                DC_MEMBER(CDungeonParts, waterR, call.ram, r[3].uw[0] + 0x570) = r[2].uw[0];
                r[2].ud[0] = DC_MEMBER(TeigiMdsLoadFrame, waterGreen, call.ram, call.sp() + 0xe0);
                r[2] = r[2];
                DC_MEMBER(CDungeonParts, waterG, call.ram, r[3].uw[0] + 0x574) = r[2].uw[0];
                r[2].ud[0] = DC_MEMBER(TeigiMdsLoadFrame, waterBlue, call.ram, call.sp() + 0xf0);
                r[2] = r[2];
                DC_MEMBER(CDungeonParts, waterB, call.ram, r[3].uw[0] + 0x578) = r[2].uw[0];
                DC_MEMBER(CDungeonParts, wordEC, call.ram, r[3].uw[0] + 0x57c) = 0;
            }
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtMarker(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d03ac)) // fptosi
                return;
        L1d03ac:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x300);
                if (call.callGuest(8, 0x105568, 0x1d03d8)) // strcpy
                    return;
            L1d03d8:
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[20] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0400)) // fptosi
                    return;
            L1d0400:
                DC_MEMBER(TeigiMdsLoadFrame, event1Word20, call.ram, call.sp() + 0x10c) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d041c)) // fptosi
                    return;
            L1d041c:
                DC_MEMBER(TeigiMdsLoadFrame, event1Word28, call.ram, call.sp() + 0x110) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0438)) // fptosi
                    return;
            L1d0438:
                DC_MEMBER(TeigiMdsLoadFrame, event1Word24, call.ram, call.sp() + 0x114) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0454)) // fptosi
                    return;
            L1d0454:
                DC_MEMBER(TeigiMdsLoadFrame, event1Active, call.ram, call.sp() + 0x118) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0470)) // fptosi
                    return;
            L1d0470:
                r[30] = r[2];
                r[4].ud[0] = sx(world().dunEventMan);
                if (call.callGuest(8, 0x1cc940, 0x1d0480)) // CDungeonEventMan::SearchSlot
                    return;
            L1d0480:
                r[20] = r[2];
                if (r[20].ud[0] != 0)
                {
                    r[23].ud[0] = sx(w.teigiPartsCount);
                    if (r[21].ud[0] != 0)
                    {
                        DC_FIELD(CDungeonEvent, frame, call.ram, r[20].uw[0]) = r[21].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(CDungeonEvent, frame, call.ram, r[20].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x300);
                        if (call.callGuest(8, 0x128700, 0x1d04ac)) // CFrame::SearchFrame
                            return;
                    L1d04ac:
                        DC_FIELD(CDungeonEvent, markerFrame, call.ram, r[20].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = sx(DC_FIELD(CDungeonEvent, markerFrame, call.ram, r[20].uw[0]));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c430;
                            r[5].ud[0] = sx(call.sp() + 0x300);
                            if (call.callGuest(8, 0x104698, 0x1d04d0)) // printf
                                return;
                        L1d04d0:
                            goto L1d0528;
                        }
                    }
                    DC_FIELD(CDungeonEvent, partsId, call.ram, r[20].uw[0]) = r[23].uw[0];
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0x300);
                    if (call.callGuest(8, 0x105568, 0x1d04ec)) // strcpy
                        return;
                L1d04ec:
                    DC_FIELD(CDungeonEvent, radius, call.ram, r[20].uw[0]) = f[20];
                    DC_FIELD(CDungeonEvent, word20, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event1Word20, call.ram, call.sp() + 0x10c);
                    DC_FIELD(CDungeonEvent, word28, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event1Word28, call.ram, call.sp() + 0x110);
                    DC_FIELD(CDungeonEvent, word24, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event1Word24, call.ram, call.sp() + 0x114);
                    r[2].ud[0] = sx(0xffffffff);
                    DC_FIELD(CDungeonEvent, hitKind, call.ram, r[20].uw[0]) = r[2].uw[0];
                    DC_FIELD(CDungeonEvent, element, call.ram, r[20].uw[0]) = r[2].uw[0];
                    DC_FIELD(CDungeonEvent, active, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event1Active, call.ram, call.sp() + 0x118);
                    DC_FIELD(CDungeonEvent, word38, call.ram, r[20].uw[0]) = r[30].uw[0];
                    r[2].ud[0] = 1;
                    DC_FIELD(CDungeonEvent, used, call.ram, r[20].uw[0]) = r[2].uw[0];
                }
            }
        L1d0528:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtHitMarker(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d053c)) // fptosi
                return;
        L1d053c:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x320);
                if (call.callGuest(8, 0x105568, 0x1d0568)) // strcpy
                    return;
            L1d0568:
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[20] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0590)) // fptosi
                    return;
            L1d0590:
                DC_MEMBER(TeigiMdsLoadFrame, event2Word20, call.ram, call.sp() + 0x11c) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d05ac)) // fptosi
                    return;
            L1d05ac:
                DC_MEMBER(TeigiMdsLoadFrame, event2HitKind, call.ram, call.sp() + 0x120) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d05c8)) // fptosi
                    return;
            L1d05c8:
                r[23] = r[2];
                r[2].ud[0] = sx(0xfffffffe);
                if (r[23].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = sx(w.dunRubyElement);
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d05f8)) // fptosi
                    return;
            L1d05f8:
                DC_MEMBER(TeigiMdsLoadFrame, event2Active, call.ram, call.sp() + 0x124) = r[2].uw[0];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0614)) // fptosi
                    return;
            L1d0614:
                DC_MEMBER(TeigiMdsLoadFrame, event2Word38, call.ram, call.sp() + 0x128) = r[2].uw[0];
                r[4].ud[0] = sx(world().dunEventMan);
                if (call.callGuest(8, 0x1cc940, 0x1d0624)) // CDungeonEventMan::SearchSlot
                    return;
            L1d0624:
                r[20] = r[2];
                if (r[20].ud[0] != 0)
                {
                    r[30].ud[0] = sx(w.teigiPartsCount);
                    if (r[21].ud[0] != 0)
                    {
                        DC_FIELD(CDungeonEvent, frame, call.ram, r[20].uw[0]) = r[21].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(CDungeonEvent, frame, call.ram, r[20].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x320);
                        if (call.callGuest(8, 0x128700, 0x1d0650)) // CFrame::SearchFrame
                            return;
                    L1d0650:
                        DC_FIELD(CDungeonEvent, markerFrame, call.ram, r[20].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = sx(DC_FIELD(CDungeonEvent, markerFrame, call.ram, r[20].uw[0]));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c430;
                            r[5].ud[0] = sx(call.sp() + 0x320);
                            if (call.callGuest(8, 0x104698, 0x1d0674)) // printf
                                return;
                        L1d0674:
                            goto L1d06c8;
                        }
                    }
                    DC_FIELD(CDungeonEvent, partsId, call.ram, r[20].uw[0]) = r[30].uw[0];
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0x320);
                    if (call.callGuest(8, 0x105568, 0x1d0690)) // strcpy
                        return;
                L1d0690:
                    DC_FIELD(CDungeonEvent, radius, call.ram, r[20].uw[0]) = f[20];
                    DC_FIELD(CDungeonEvent, word20, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event2Word20, call.ram, call.sp() + 0x11c);
                    DC_FIELD(CDungeonEvent, word28, call.ram, r[20].uw[0]) = 0;
                    DC_FIELD(CDungeonEvent, word24, call.ram, r[20].uw[0]) = 0;
                    DC_FIELD(CDungeonEvent, hitKind, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event2HitKind, call.ram, call.sp() + 0x120);
                    DC_FIELD(CDungeonEvent, element, call.ram, r[20].uw[0]) = r[23].uw[0];
                    DC_FIELD(CDungeonEvent, active, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event2Active, call.ram, call.sp() + 0x124);
                    DC_FIELD(CDungeonEvent, word38, call.ram, r[20].uw[0]) = DC_MEMBER(TeigiMdsLoadFrame, event2Word38, call.ram, call.sp() + 0x128);
                    r[2].ud[0] = 1;
                    DC_FIELD(CDungeonEvent, used, call.ram, r[20].uw[0]) = r[2].uw[0];
                }
            }
        L1d06c8:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtRot(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d06dc)) // fptosi
                return;
        L1d06dc:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c410;
                    if (call.callGuest(8, 0x104698, 0x1d0704)) // printf
                        return;
                L1d0704:
                    goto L1d087c;
                }
                r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = 0x1d81f20;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x165c90, 0x1d072c)) // OBJ_ANIME_SEQ::Initialize
                    return;
            L1d072c:
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f30u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, type, call.ram, r[3].uw[0]) = 0;
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f34u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[3].uw[0]) = 0;
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f40u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f44u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, start[1], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f48u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, start[2], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f60u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f64u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, speed[1], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f68u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, speed[2], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d80000;
                r[4].ud[0] = sx(0x1d81f20u + r[2].uw[0]);
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x105568, 0x1d0848)) // strcpy
                    return;
            L1d0848:
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = 0x1d81f20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[22];
                if (call.callGuest(8, 0x165d00, 0x1d0870)) // InitObjAnime
                    return;
            L1d0870:
                r[2].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                w.teigiFrameAnimCount = r[2].uw[0];
            }
        L1d087c:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtScale(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d0890)) // fptosi
                return;
        L1d0890:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29c410;
                    if (call.callGuest(8, 0x104698, 0x1d08b8)) // printf
                        return;
                L1d08b8:
                    goto L1d0a94;
                }
                r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = 0x1d81f20;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x165c90, 0x1d08e0)) // OBJ_ANIME_SEQ::Initialize
                    return;
            L1d08e0:
                r[4].ud[0] = 2;
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f30u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, type, call.ram, r[3].uw[0]) = r[4].uw[0];
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f34u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[3].uw[0]) = r[4].uw[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f40u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f44u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, start[1], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[4], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f48u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, start[2], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[5], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f50u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[6], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f54u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, end[1], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[7], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f58u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, end[2], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b640u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[8], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f60u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b644u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[9], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f64u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, speed[1], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b648u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[10], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d80000;
                r[3].ud[0] = sx(0x1d81f68u + r[2].uw[0]);
                DC_MEMBER(ObjAnimeSeq, speed[2], call.ram, r[3].uw[0]) = f[0];
                r[3].ud[0] = 0x1d80000;
                r[4].ud[0] = sx(0x1d81f20u + r[2].uw[0]);
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x105568, 0x1d0a60)) // strcpy
                    return;
            L1d0a60:
                r[3].ud[0] = sx(w.teigiFrameAnimCount);
                r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = 0x1d81f20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[22];
                if (call.callGuest(8, 0x165d00, 0x1d0a88)) // InitObjAnime
                    return;
            L1d0a88:
                r[2].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                w.teigiFrameAnimCount = r[2].uw[0];
            }
        L1d0a94:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtNpc(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d0aa8)) // fptosi
                return;
        L1d0aa8:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x340);
                if (call.callGuest(8, 0x105568, 0x1d0ad4)) // strcpy
                    return;
            L1d0ad4:
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0aec)) // fptosi
                    return;
            L1d0aec:
                r[30] = r[2];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x360) = DC_MEMBER(TeigiEntry, values[3], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b630u + r[16].uw[0]);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x364) = DC_MEMBER(TeigiEntry, values[4], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b634u + r[16].uw[0]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x368) = DC_MEMBER(TeigiEntry, values[5], call.ram, r[2].uw[0]);
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0x36c) = 0x3f800000;
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b638u + r[16].uw[0]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x370) = DC_MEMBER(TeigiEntry, values[6], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b63cu + r[16].uw[0]);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x374) = DC_MEMBER(TeigiEntry, values[7], call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b640u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[8], call.ram, r[2].uw[0]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x378) = f[0];
                r[3] = {};
                goto L1d0be4;
                for (;;)
                {
                L1d0b7c:
                    r[2].ud[0] = sx(((r[3].uw[0] << 2) + call.sp()) + 0x370);
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e60), word(call, r[2].uw[0]));
                    word(call, r[2].uw[0]) = f[1];
                    f[0] = gpWord(call, -0x7ed8);
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1d0bbc;
                    }
                    f[1] = word(call, r[2].uw[0]);
                    f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7eb4));
                    word(call, r[2].uw[0]) = f[0];
                L1d0bbc:
                    f[1] = word(call, r[2].uw[0]);
                    f[0] = gpWord(call, -0x7e5c);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1d0be0;
                    }
                    f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7e58));
                    word(call, r[2].uw[0]) = f[0];
                L1d0be0:
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L1d0be4:
                    r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1d0b7c))
                        return;
                }
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b644u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[9], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0c08)) // fptosi
                    return;
            L1d0c08:
                r[23] = r[2];
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b648u + r[16].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[10], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d0c24)) // fptosi
                    return;
            L1d0c24:
                r[20] = r[2];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x340);
                r[6].ud[0] = sx(call.sp() + 0x38c);
                if (call.callGuest(8, 0x13f720, 0x1d0c3c)) // GetPackFile
                    return;
            L1d0c3c:
                r[3].ud[0] = 0x1f00000;
                r[3].ud[0] = 0x1f06650;
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
                r[4].ud[0] = sx(world().nowDngMap);
                r[5] = r[30];
                r[6] = r[2];
                r[7].ud[0] = sx(w.teigiPartsCount);
                r[8].ud[0] = sx(call.sp() + 0x360);
                r[9].ud[0] = sx(call.sp() + 0x370);
                r[10] = r[23];
                r[11] = r[20];
                if (call.callGuest(8, 0x1c1c00, 0x1d0c70)) // CDungeonMap::SetNPC
                    return;
            }
        L1d0c70:
            r[1].ud[0] = 0x280000;
            r[20].ud[0] = sx(dunTeigiPtFire(call.ram).tagId);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d0c84)) // fptosi
                return;
        L1d0c84:
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[6].ud[0] = sx(w.teigiPartsCount);
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b62cu + r[16].uw[0]);
                f[2] = DC_MEMBER(TeigiEntry, values[3], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b628u + r[16].uw[0]);
                f[1] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[3].uw[0]);
                r[3].ud[0] = 0x1d70000;
                r[3].ud[0] = sx(0x1d6b624u + r[16].uw[0]);
                f[0] = DC_MEMBER(TeigiEntry, values[1], call.ram, r[3].uw[0]);
                r[7].ud[0] = sx((((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[6].uw[0]) << 4) + world().nowDngMap);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[7].uw[0] + 0x4a2)));
                r[1].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    DC_MEMBER(FVector, x, call.ram, ((r[3].uw[0] << 4) + r[7].uw[0]) + 0x4b0) = f[0];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[7].uw[0] + 0x4a2)));
                    DC_MEMBER(FVector, y, call.ram, ((r[3].uw[0] << 4) + r[7].uw[0]) + 0x4b4) = f[1];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[7].uw[0] + 0x4a2)));
                    DC_MEMBER(FVector, z, call.ram, ((r[3].uw[0] << 4) + r[7].uw[0]) + 0x4b8) = f[2];
                    r[6].ud[0] = 3;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[7].uw[0] + 0x4a2)));
                    DC_ELEMENT(CDungeonParts, pointKinds, call.ram, (r[3].uw[0] + r[7].uw[0]) + 0x510) = static_cast<uint8_t>(r[6].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[7].uw[0] + 0x4a2)));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    DC_MEMBER(CDungeonParts, pointCount, call.ram, r[7].uw[0] + 0x4a2) = static_cast<uint16_t>(r[3].uw[0]);
                }
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1d0d38:
            r[3].ud[0] = sd(r[19].ud[0]) < sd(sx(world().teigiEntry)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ceadc))
                return;
        }
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x390, saves);
    }
    DC_RESUMES(0x1ce9f0, 0x1cea40, 0x1cea4c, 0x1cea70, 0x1cead0, 0x1ceb08, 0x1ceb28, 0x1ceb40, 0x1ceb58, 0x1ceb88,
               0x1ceba8, 0x1cec00, 0x1cecc0, 0x1ced24, 0x1ced44, 0x1ced9c, 0x1cee5c, 0x1ceec0, 0x1cef40, 0x1cef60,
               0x1cef80, 0x1cefa4, 0x1cefc4, 0x1cefe4, 0x1cf004, 0x1cf0dc, 0x1cf0f4, 0x1cf114, 0x1cf134, 0x1cf154,
               0x1cf170, 0x1cf1f0, 0x1cf210, 0x1cf230, 0x1cf254, 0x1cf284, 0x1cf298, 0x1cf2cc, 0x1cf2fc, 0x1cf31c,
               0x1cf33c, 0x1cf380, 0x1cf3b0, 0x1cf3d0, 0x1cf3f4, 0x1cf404, 0x1cf42c, 0x1cf45c, 0x1cf47c, 0x1cf49c,
               0x1cf4b8, 0x1cf4c8, 0x1cf508, 0x1cf53c, 0x1cf55c, 0x1cf570, 0x1cf588, 0x1cf59c, 0x1cf5cc, 0x1cf5ec,
               0x1cf604, 0x1cf618, 0x1cf634, 0x1cf668, 0x1cf684, 0x1cf6b0, 0x1cf6d8, 0x1cf6f4, 0x1cf718, 0x1cf744,
               0x1cf728, 0x1cf7ac, 0x1cf7b8, 0x1cf7d4, 0x1cf7f4, 0x1cf814, 0x1cf834, 0x1cf83c, 0x1cf85c, 0x1cf878,
               0x1cf888, 0x1cf8a8, 0x1cf8e4, 0x1cf930, 0x1cf9d8, 0x1cfa00, 0x1cfa1c, 0x1cfa40, 0x1cfa6c, 0x1cfa50,
               0x1cfad4, 0x1cfae0, 0x1cfafc, 0x1cfb1c, 0x1cfb30, 0x1cfb50, 0x1cfb58, 0x1cfb6c, 0x1cfb8c, 0x1cfba4,
               0x1cfbc4, 0x1cfc00, 0x1cfc3c, 0x1cfc64, 0x1cfc80, 0x1cfca4, 0x1cfcd0, 0x1cfcb4, 0x1cfd38, 0x1cfd44,
               0x1cfd60, 0x1cfd80, 0x1cfd9c, 0x1cfdbc, 0x1cfdc4, 0x1cfdd8, 0x1cfe04, 0x1cfe40, 0x1cfe7c, 0x1cfeac,
               0x1cfecc, 0x1cfef0, 0x1cff00, 0x1cff28, 0x1cff78, 0x1cffb8, 0x1d000c, 0x1d0038, 0x1d0060, 0x1d0080,
               0x1d0144, 0x1d01f4, 0x1d0208, 0x1d02c4, 0x1d02e0, 0x1d02fc, 0x1d033c, 0x1d034c, 0x1d035c, 0x1d036c,
               0x1d03ac, 0x1d03d8, 0x1d0400, 0x1d041c, 0x1d0438, 0x1d0454, 0x1d0470, 0x1d0480, 0x1d04ac, 0x1d04d0,
               0x1d04ec, 0x1d053c, 0x1d0568, 0x1d0590, 0x1d05ac, 0x1d05c8, 0x1d05f8, 0x1d0614, 0x1d0624, 0x1d0650,
               0x1d0674, 0x1d0690, 0x1d06dc, 0x1d0704, 0x1d072c, 0x1d0848, 0x1d0870, 0x1d0890, 0x1d08b8, 0x1d08e0,
               0x1d0a60, 0x1d0a88, 0x1d0aa8, 0x1d0ad4, 0x1d0aec, 0x1d0b7c, 0x1d0c08, 0x1d0c24, 0x1d0c3c, 0x1d0c70,
               0x1d0c84, 0x1ceadc);
    DC_WAITS(0x1ce9f0);

    // int checkArg(char *, int, int *): a definition line's arguments read into the current entry (teigiEntry):
    // numbers, floats and names by the keyword's kinds; the characters read.
    DC_ROUTINE(0x1cda20, "checkArg__FPciPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cdafc: goto L1cdafc;
        case 0x1cdb98: goto L1cdb98;
        case 0x1cdbd4: goto L1cdbd4;
        case 0x1cdbf4: goto L1cdbf4;
        case 0x1cdc40: goto L1cdc40;
        case 0x1cdc64: goto L1cdc64;
        case 0x1cdcac: goto L1cdcac;
        case 0x1cdd0c: goto L1cdd0c;
        case 0x1cdd18: goto L1cdd18;
        case 0x1cdd58: goto L1cdd58;
        case 0x1cdd64: goto L1cdd64;
        case 0x1cde08: goto L1cde08;
        case 0x1cde2c: goto L1cde2c;
        case 0x1cde78: goto L1cde78;
        case 0x1cde9c: goto L1cde9c;
        case 0x1cdee4: goto L1cdee4;
        case 0x1cdf44: goto L1cdf44;
        case 0x1cdf50: goto L1cdf50;
        case 0x1cdf90: goto L1cdf90;
        case 0x1cdf9c: goto L1cdf9c;
        case 0x1ce040: goto L1ce040;
        case 0x1cda70: goto L1cda70;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[19] = r[5];
        r[2].ud[0] = sx(DC_MEMBER(TeigiTag, argCount, call.ram, r[6].uw[0] + 0x4));
        if (r[2].ud[0] == 0)
        {
            r[2] = r[5];
        }
        else
        {
            r[18] = {};
            goto L1ce048;
            for (;;)
            {
            L1cda70:
                f[0] = bozo::ps2f::fromInt(DC_FIELD(TeigiTag, tagId, call.ram, r[16].uw[0]));
                r[3].ud[0] = sx(w.teigiEntry);
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b620u + (((r[3].uw[0] << 3) + r[3].uw[0]) << 4));
                DC_FIELD(TeigiEntry, values[0], call.ram, r[2].uw[0]) = f[0];
                r[20].ud[0] = sx(r[18].uw[0] << 2);
                r[2].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                r[4].ud[0] = sx(DC_ELEMENT(TeigiTag, argKinds, call.ram, r[2].uw[0] + 0x8));
                r[6].ud[0] = 2;
                if (r[4].ud[0] != r[6].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[4].ud[0] != r[2].ud[0])
                    {
                        if (r[4].ud[0] != 0)
                        {
                            goto L1ce044;
                        }
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[2].ud[0] = 0x22;
                        if (r[4].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1ce05c;
                        }
                        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                        r[2] = {};
                        goto L1cdb64;
                    L1cdafc:
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = 0x22;
                        if (r[6].ud[0] == r[4].ud[0])
                        {
                            r[4].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 2);
                            r[3].ud[0] = 0x1d60000;
                            r[3].ud[0] = sx(0x1d65c20u + r[4].uw[0]);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                        }
                        else
                        {
                            r[5].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 2);
                            r[4].ud[0] = 0x1d60000;
                            r[4].ud[0] = sx(0x1d65c20u + r[5].uw[0]);
                            r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        L1cdb64:
                            r[4].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                            if (r[4].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1cdafc))
                                    return;
                                goto L1cdafc;
                            }
                        }
                        r[3].ud[0] = 0x20;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1ce05c;
                        }
                        r[4] = r[17];
                        r[5] = r[19];
                        if (call.callGuest(8, 0x1cd910, 0x1cdb98)) // skipSpace
                            return;
                    L1cdb98:
                        r[19] = r[2];
                        goto L1ce044;
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                    r[2].ud[0] = 0x2c;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L1ce05c;
                    }
                    r[5].ud[0] = sx(r[19].uw[0] + 0x1);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x1cd910, 0x1cdbd4)) // skipSpace
                        return;
                L1cdbd4:
                    r[19] = r[2];
                    r[21].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[4] = r[21];
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29c1f0;
                    r[6].ud[0] = 2;
                    if (call.callGuest(8, 0x103318, 0x1cdbf4)) // memcmp
                        return;
                L1cdbf4:
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 0x3f800000;
                        r[3].ud[0] = sx(w.teigiEntry);
                        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                        r[2].ud[0] = 0x1d70000;
                        r[2].ud[0] = sx(0x1d6b624u + r[3].uw[0]);
                        DC_ELEMENT(TeigiEntry, values, call.ram, r[20].uw[0] + r[2].uw[0]) = r[4].uw[0];
                        r[2].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c200;
                            if (call.callGuest(8, 0x104698, 0x1cdc40)) // printf
                                return;
                        }
                    L1cdc40:
                        r[19].ud[0] = sx(r[19].uw[0] + 0x2);
                    }
                    else
                    {
                        r[4] = r[21];
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = 0x29c218;
                        r[6].ud[0] = 3;
                        if (call.callGuest(8, 0x103318, 0x1cdc64)) // memcmp
                            return;
                    L1cdc64:
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(w.teigiEntry);
                            r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                            r[2].ud[0] = 0x1d70000;
                            r[2].ud[0] = sx(0x1d6b624u + r[3].uw[0]);
                            DC_ELEMENT(TeigiEntry, values, call.ram, r[20].uw[0] + r[2].uw[0]) = 0;
                            r[2].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x2a0000;
                                r[4].ud[0] = 0x29c200;
                                if (call.callGuest(8, 0x104698, 0x1cdcac)) // printf
                                    return;
                            }
                        L1cdcac:
                            r[19].ud[0] = sx(r[19].uw[0] + 0x3);
                            goto L1cddf8;
                        }
                        r[3] = {};
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
                        r[2].ud[0] = 0x2d;
                        if (r[4].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = 1;
                        }
                        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[3].ud[0] = 1;
                            }
                        }
                        if (r[3].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1ce05c;
                        }
                        r[4] = r[21];
                        if (call.callGuest(8, 0x100218, 0x1cdd0c)) // atof
                            return;
                    L1cdd0c:
                        r[4] = r[2];
                        if (call.callGuest(8, 0x110648, 0x1cdd18)) // dptofp
                            return;
                    L1cdd18:
                        r[3].ud[0] = sx(w.teigiEntry);
                        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                        r[2].ud[0] = 0x1d70000;
                        r[2].ud[0] = sx(0x1d6b624u + r[3].uw[0]);
                        DC_ELEMENT(TeigiEntry, values, call.ram, r[20].uw[0] + r[2].uw[0]) = f[0];
                        r[2].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c200;
                            if (call.callGuest(8, 0x104698, 0x1cdd58)) // printf
                                return;
                        }
                    L1cdd58:
                        r[2] = {};
                        goto L1cddd4;
                    L1cdd64:
                        r[3] = {};
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = 0x2d;
                        if (r[5].ud[0] == r[4].ud[0])
                        {
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                            r[3].ud[0] = 1;
                        }
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
                        if (r[4].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[5].ud[0]) < 58 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                r[3].ud[0] = 1;
                            }
                        }
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = 0x2e;
                        if (r[5].ud[0] == r[4].ud[0])
                        {
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                            r[3].ud[0] = 1;
                        }
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        L1cddd4:
                            r[3].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                            if (r[3].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1cdd64))
                                    return;
                                goto L1cdd64;
                            }
                        }
                        r[3].ud[0] = 0x20;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1ce05c;
                        }
                    }
                L1cddf8:
                    r[4] = r[17];
                    r[5] = r[19];
                    if (call.callGuest(8, 0x1cd910, 0x1cde08)) // skipSpace
                        return;
                L1cde08:
                    r[19] = r[2];
                }
                else
                {
                    r[21].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                    r[4] = r[21];
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29c1f0;
                    if (call.callGuest(8, 0x103318, 0x1cde2c)) // memcmp
                        return;
                L1cde2c:
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 0x3f800000;
                        r[3].ud[0] = sx(w.teigiEntry);
                        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                        r[2].ud[0] = 0x1d70000;
                        r[2].ud[0] = sx(0x1d6b624u + r[3].uw[0]);
                        DC_ELEMENT(TeigiEntry, values, call.ram, r[20].uw[0] + r[2].uw[0]) = r[4].uw[0];
                        r[2].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c200;
                            if (call.callGuest(8, 0x104698, 0x1cde78)) // printf
                                return;
                        }
                    L1cde78:
                        r[19].ud[0] = sx(r[19].uw[0] + 0x2);
                    }
                    else
                    {
                        r[4] = r[21];
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = 0x29c218;
                        r[6].ud[0] = 3;
                        if (call.callGuest(8, 0x103318, 0x1cde9c)) // memcmp
                            return;
                    L1cde9c:
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(w.teigiEntry);
                            r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                            r[2].ud[0] = 0x1d70000;
                            r[2].ud[0] = sx(0x1d6b624u + r[3].uw[0]);
                            DC_ELEMENT(TeigiEntry, values, call.ram, r[20].uw[0] + r[2].uw[0]) = 0;
                            r[2].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x2a0000;
                                r[4].ud[0] = 0x29c200;
                                if (call.callGuest(8, 0x104698, 0x1cdee4)) // printf
                                    return;
                            }
                        L1cdee4:
                            r[19].ud[0] = sx(r[19].uw[0] + 0x3);
                            goto L1ce030;
                        }
                        r[3] = {};
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
                        r[2].ud[0] = 0x2d;
                        if (r[4].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = 1;
                        }
                        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[3].ud[0] = 1;
                            }
                        }
                        if (r[3].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1ce05c;
                        }
                        r[4] = r[21];
                        if (call.callGuest(8, 0x100218, 0x1cdf44)) // atof
                            return;
                    L1cdf44:
                        r[4] = r[2];
                        if (call.callGuest(8, 0x110648, 0x1cdf50)) // dptofp
                            return;
                    L1cdf50:
                        r[3].ud[0] = sx(w.teigiEntry);
                        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                        r[2].ud[0] = 0x1d70000;
                        r[2].ud[0] = sx(0x1d6b624u + r[3].uw[0]);
                        DC_ELEMENT(TeigiEntry, values, call.ram, r[20].uw[0] + r[2].uw[0]) = f[0];
                        r[2].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29c200;
                            if (call.callGuest(8, 0x104698, 0x1cdf90)) // printf
                                return;
                        }
                    L1cdf90:
                        r[2] = {};
                        goto L1ce00c;
                    L1cdf9c:
                        r[3] = {};
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = 0x2d;
                        if (r[5].ud[0] == r[4].ud[0])
                        {
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                            r[3].ud[0] = 1;
                        }
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
                        if (r[4].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[5].ud[0]) < 58 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                r[3].ud[0] = 1;
                            }
                        }
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + r[19].uw[0])));
                        r[4].ud[0] = 0x2e;
                        if (r[5].ud[0] == r[4].ud[0])
                        {
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                            r[3].ud[0] = 1;
                        }
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        L1ce00c:
                            r[3].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                            if (r[3].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1cdf9c))
                                    return;
                                goto L1cdf9c;
                            }
                        }
                        r[3].ud[0] = 0x20;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1ce05c;
                        }
                    }
                L1ce030:
                    r[4] = r[17];
                    r[5] = r[19];
                    if (call.callGuest(8, 0x1cd910, 0x1ce040)) // skipSpace
                        return;
                L1ce040:
                    r[19] = r[2];
                }
            L1ce044:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1ce048:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_MEMBER(TeigiTag, argCount, call.ram, r[16].uw[0] + 0x4))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1cda70))
                    return;
            }
            r[2] = r[19];
        }
    L1ce05c:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1cda20, 0x1cdafc, 0x1cdb98, 0x1cdbd4, 0x1cdbf4, 0x1cdc40, 0x1cdc64, 0x1cdcac, 0x1cdd0c, 0x1cdd18,
               0x1cdd58, 0x1cdd64, 0x1cde08, 0x1cde2c, 0x1cde78, 0x1cde9c, 0x1cdee4, 0x1cdf44, 0x1cdf50, 0x1cdf90,
               0x1cdf9c, 0x1ce040, 0x1cda70);

    // void TEIGIImgLoad(unsigned *pack, CDataAlloc2<1> *): the floor definitions' images loaded from the pack.
    DC_ROUTINE(0x1ce450, "TEIGIImgLoad__FPUiP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ce49c: goto L1ce49c;
        case 0x1ce4ac: goto L1ce4ac;
        case 0x1ce4e8: goto L1ce4e8;
        case 0x1ce548: goto L1ce548;
        case 0x1ce534: goto L1ce534;
        case 0x1ce568: goto L1ce568;
        case 0x1ce578: goto L1ce578;
        case 0x1ce5b0: goto L1ce5b0;
        case 0x1ce5e0: goto L1ce5e0;
        case 0x1ce5f4: goto L1ce5f4;
        case 0x1ce610: goto L1ce610;
        case 0x1ce638: goto L1ce638;
        case 0x1ce648: goto L1ce648;
        case 0x1ce66c: goto L1ce66c;
        case 0x1ce690: goto L1ce690;
        case 0x1ce6a4: goto L1ce6a4;
        case 0x1ce6d8: goto L1ce6d8;
        case 0x1ce70c: goto L1ce70c;
        case 0x1ce71c: goto L1ce71c;
        case 0x1ce72c: goto L1ce72c;
        case 0x1ce744: goto L1ce744;
        case 0x1ce760: goto L1ce760;
        case 0x1ce778: goto L1ce778;
        case 0x1ce7b8: goto L1ce7b8;
        case 0x1ce790: goto L1ce790;
        case 0x1ce7e0: goto L1ce7e0;
        case 0x1ce7f4: goto L1ce7f4;
        case 0x1ce810: goto L1ce810;
        case 0x1ce838: goto L1ce838;
        case 0x1ce84c: goto L1ce84c;
        case 0x1ce864: goto L1ce864;
        case 0x1ce884: goto L1ce884;
        case 0x1ce898: goto L1ce898;
        case 0x1ce8a8: goto L1ce8a8;
        case 0x1ce8b8: goto L1ce8b8;
        case 0x1ce8d0: goto L1ce8d0;
        case 0x1ce8e4: goto L1ce8e4;
        case 0x1ce900: goto L1ce900;
        case 0x1ce924: goto L1ce924;
        case 0x1ce938: goto L1ce938;
        case 0x1ce954: goto L1ce954;
        case 0x1ce968: goto L1ce968;
        case 0x1ce978: goto L1ce978;
        case 0x1ce988: goto L1ce988;
        case 0x1ce9a0: goto L1ce9a0;
        case 0x1ce584: goto L1ce584;
        default: break;
        }
        call.open(0x220, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[17] = {};
        r[2].ud[0] = 0x1d80000;
        r[4].ud[0] = 0x1d81e20;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c288;
        if (call.callGuest(8, 0x105568, 0x1ce49c)) // strcpy
            return;
    L1ce49c:
        r[2].ud[0] = 0x280000;
        r[5].ud[0] = 0x27a610;
        r[4].ud[0] = sx(call.sp() + 0x190);
        r[3].ud[0] = 3;
        for (;;)
        {
        L1ce4ac:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1ce4ac))
                return;
        }
        f[2] = word(call, r[5].uw[0] + 0x8);
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        word(call, r[4].uw[0] + 0x8) = f[2];
        r[2].ud[0] = 0x280000;
        r[5].ud[0] = 0x27a650;
        r[4].ud[0] = sx(call.sp() + 0x1d0);
        r[3].ud[0] = 2;
        for (;;)
        {
        L1ce4e8:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1ce4e8))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27a680;
        r[4].ud[0] = sx(call.sp() + 0x200);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = minimapTexInit(call.ram).dword10;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[16] = {};
        goto L1ce54c;
        for (;;)
        {
        L1ce534:
            r[5].ud[0] = sx(r[16].uw[0] + 0x40);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133700, 0x1ce548)) // CTextureManager::DeleteTextureBlock
                return;
        L1ce548:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ce54c:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ce534))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x1ce568)) // CTextureManager::CleanUpTextureList
            return;
    L1ce568:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x1337f0, 0x1ce578)) // CTextureManager::CleanUpBuffer
            return;
    L1ce578:
        r[16] = {};
        goto L1ce9a4;
        for (;;)
        {
        L1ce584:
            r[1].ud[0] = 0x280000;
            r[18].ud[0] = sx(dunTeigiSetPath(call.ram).tagId);
            r[22].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1d70000;
            r[2].ud[0] = 0x1d6b620;
            r[19].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            f[12] = DC_MEMBER(TeigiEntry, values[0], call.ram, r[19].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ce5b0)) // fptosi
                return;
        L1ce5b0:
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[5].ud[0] = sx(0x1d65c20u + r[3].uw[0]);
                r[2].ud[0] = 0x1d80000;
                r[4].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1ce5e0)) // strcpy
                    return;
            }
        L1ce5e0:
            r[1].ud[0] = 0x280000;
            r[18].ud[0] = sx(dunTeigiGrdImg(call.ram).tagId);
            f[12] = DC_FIELD(TeigiEntry, values[0], call.ram, r[19].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ce5f4)) // fptosi
                return;
        L1ce5f4:
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x1d80000;
                r[5].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1ce610)) // strcpy
                    return;
            L1ce610:
                r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[18];
                if (call.callGuest(8, 0x1052f0, 0x1ce638)) // strcat
                    return;
            L1ce638:
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x105568, 0x1ce648)) // strcpy
                    return;
            L1ce648:
                r[3].ud[0] = sx(DC_FIELD(CDataAlloc2, used, call.ram, r[20].uw[0]) << 4);
                r[2].ud[0] = sx(DC_FIELD(CDataAlloc2, base, call.ram, r[20].uw[0]));
                r[23].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[21];
                r[5] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x21c);
                if (call.callGuest(8, 0x13f720, 0x1ce66c)) // GetPackFile
                    return;
            L1ce66c:
                r[18] = r[2];
                r[2].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(TEIGIImgLoadFrame, packSize, call.ram, call.sp() + 0x21c)) >> 6) + 0x1) << 6);
                r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[4] = r[20];
                if (call.callGuest(8, 0x1278a0, 0x1ce690)) // CDataAlloc2_1_::Alloc
                    return;
            L1ce690:
                r[6].ud[0] = sx(DC_MEMBER(TEIGIImgLoadFrame, packSize, call.ram, call.sp() + 0x21c));
                r[4] = r[23];
                r[5] = r[18];
                if (call.callGuest(8, 0x1033b0, 0x1ce6a4)) // memcpy
                    return;
            L1ce6a4:
                r[18].ud[0] = sx(((r[17].uw[0] << 1) + r[17].uw[0]) << 2);
                r[3].ud[0] = sx(r[18].uw[0] + call.sp());
                DC_MEMBER(TEIGIImgLoadFrame, textures[0].name, call.ram, r[3].uw[0] + 0x190) = r[23].uw[0];
                DC_MEMBER(TEIGIImgLoadFrame, textures[0].slot, call.ram, r[3].uw[0] + 0x194) = 3;
                r[2].ud[0] = 0x1d70000;
                r[2].ud[0] = sx(0x1d6b628u + r[22].uw[0]);
                f[12] = DC_MEMBER(TeigiEntry, values[2], call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x1ce6d8)) // fptosi
                    return;
            L1ce6d8:
                r[3].ud[0] = sx(r[18].uw[0] + call.sp());
                DC_MEMBER(TEIGIImgLoadFrame, textures[0].value, call.ram, r[3].uw[0] + 0x198) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                DC_MEMBER(TEIGIImgLoadFrame, textures[0].name, call.ram, ((((r[17].uw[0] << 1) + r[17].uw[0]) << 2) + call.sp()) + 0x190) = 0;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x133700, 0x1ce70c)) // CTextureManager::DeleteTextureBlock
                    return;
            L1ce70c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133a60, 0x1ce71c)) // CTextureManager::CleanUpTextureList
                    return;
            L1ce71c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x1337f0, 0x1ce72c)) // CTextureManager::CleanUpBuffer
                    return;
            L1ce72c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x190);
                if (call.callGuest(8, 0x1340c0, 0x1ce744)) // CTextureManager::LoadTextureBlockEX
                    return;
            L1ce744:
                r[2].ud[0] = 0x1f00000;
                r[4].ud[0] = 0x1f00150;
                r[2].ud[0] = 0x1f00000;
                r[5].ud[0] = 0x1f00340;
                r[6].ud[0] = 0x60;
                if (call.callGuest(8, 0x167820, 0x1ce760)) // CTextureAnime::Initialize
                    return;
            L1ce760:
                r[4] = r[21];
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29c2a8;
                r[6].ud[0] = sx(call.sp() + 0x21c);
                if (call.callGuest(8, 0x13f720, 0x1ce778)) // GetPackFile
                    return;
            L1ce778:
                r[22] = r[2];
                if (r[22].ud[0] != 0)
                {
                    r[18] = {};
                    goto L1ce7bc;
                    for (;;)
                    {
                    L1ce790:
                        r[3].ud[0] = sx(((((r[18].uw[0] << 2) + r[18].uw[0]) << 1) + r[18].uw[0]) << 3);
                        r[2].ud[0] = 0x1f00000;
                        r[2].ud[0] = 0x1f00340;
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        if (call.callGuest(8, 0x1670d0, 0x1ce7b8)) // CTexAnimeData::Initialize
                            return;
                    L1ce7b8:
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    L1ce7bc:
                        r[2].ud[0] = sd(r[18].ud[0]) < 96 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1ce790))
                            return;
                    }
                    r[2].ud[0] = 0x1f00000;
                    r[4].ud[0] = 0x1f00150;
                    r[5] = r[22];
                    r[6].ud[0] = sx(DC_MEMBER(TEIGIImgLoadFrame, packSize, call.ram, call.sp() + 0x21c));
                    if (call.callGuest(8, 0x167bc0, 0x1ce7e0)) // CTextureAnime::LoadCFGFile
                        return;
                }
            }
        L1ce7e0:
            r[1].ud[0] = 0x280000;
            r[18].ud[0] = sx(dunTeigiFireImg(call.ram).tagId);
            f[12] = DC_FIELD(TeigiEntry, values[0], call.ram, r[19].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ce7f4)) // fptosi
                return;
        L1ce7f4:
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x1d80000;
                r[5].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1ce810)) // strcpy
                    return;
            L1ce810:
                r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[18];
                if (call.callGuest(8, 0x1052f0, 0x1ce838)) // strcat
                    return;
            L1ce838:
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29c2b8;
                r[5] = r[18];
                if (call.callGuest(8, 0x104698, 0x1ce84c)) // printf
                    return;
            L1ce84c:
                r[4] = r[21];
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29c2c0;
                r[6].ud[0] = sx(call.sp() + 0x21c);
                if (call.callGuest(8, 0x13f720, 0x1ce864)) // GetPackFile
                    return;
            L1ce864:
                r[3].ud[0] = sx(call.sp() + 0x1dc);
                DC_MEMBER(TEIGIImgLoadFrame, textures2[1].name, call.ram, r[3].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(TEIGIImgLoadFrame, textures2[1].name, call.ram, r[3].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x101770, 0x1ce884)) // exit
                        return;
                }
            L1ce884:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0xe;
                if (call.callGuest(8, 0x133700, 0x1ce898)) // CTextureManager::DeleteTextureBlock
                    return;
            L1ce898:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133a60, 0x1ce8a8)) // CTextureManager::CleanUpTextureList
                    return;
            L1ce8a8:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x1337f0, 0x1ce8b8)) // CTextureManager::CleanUpBuffer
                    return;
            L1ce8b8:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x1d0);
                if (call.callGuest(8, 0x133f20, 0x1ce8d0)) // CTextureManager::LoadTextureBlock
                    return;
            }
        L1ce8d0:
            r[1].ud[0] = 0x280000;
            r[18].ud[0] = sx(dunTeigiMinimapImg(call.ram).tagId);
            f[12] = DC_FIELD(TeigiEntry, values[0], call.ram, r[19].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ce8e4)) // fptosi
                return;
        L1ce8e4:
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x1d80000;
                r[5].ud[0] = 0x1d81e20;
                if (call.callGuest(8, 0x105568, 0x1ce900)) // strcpy
                    return;
            L1ce900:
                r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 2);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65c20;
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x1052f0, 0x1ce924)) // strcat
                    return;
            L1ce924:
                r[4] = r[21];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0x21c);
                if (call.callGuest(8, 0x13f720, 0x1ce938)) // GetPackFile
                    return;
            L1ce938:
                DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x200) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x200));
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x101770, 0x1ce954)) // exit
                        return;
                }
            L1ce954:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0x1f;
                if (call.callGuest(8, 0x133700, 0x1ce968)) // CTextureManager::DeleteTextureBlock
                    return;
            L1ce968:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133a60, 0x1ce978)) // CTextureManager::CleanUpTextureList
                    return;
            L1ce978:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x1337f0, 0x1ce988)) // CTextureManager::CleanUpBuffer
                    return;
            L1ce988:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x200);
                if (call.callGuest(8, 0x133f20, 0x1ce9a0)) // CTextureManager::LoadTextureBlock
                    return;
            }
        L1ce9a0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ce9a4:
            r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(w.teigiEntry)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ce584))
                return;
        }
        call.close(0x220, saves);
    }
    DC_RESUMES(0x1ce450, 0x1ce49c, 0x1ce4ac, 0x1ce4e8, 0x1ce548, 0x1ce534, 0x1ce568, 0x1ce578, 0x1ce5b0, 0x1ce5e0,
               0x1ce5f4, 0x1ce610, 0x1ce638, 0x1ce648, 0x1ce66c, 0x1ce690, 0x1ce6a4, 0x1ce6d8, 0x1ce70c, 0x1ce71c,
               0x1ce72c, 0x1ce744, 0x1ce760, 0x1ce778, 0x1ce7b8, 0x1ce790, 0x1ce7e0, 0x1ce7f4, 0x1ce810, 0x1ce838,
               0x1ce84c, 0x1ce864, 0x1ce884, 0x1ce898, 0x1ce8a8, 0x1ce8b8, 0x1ce8d0, 0x1ce8e4, 0x1ce900, 0x1ce924,
               0x1ce938, 0x1ce954, 0x1ce968, 0x1ce978, 0x1ce988, 0x1ce9a0, 0x1ce584);

    // CDranMapField::AddCollision(CCPoly *, int, CBoxVu0): it calls CFrame::PickUpNearPoly.
    DC_ROUTINE(0x1cd510, "AddCollision__13CDranMapFieldFP6CCPolyi7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1cd5c4: goto L1cd5c4;
        case 0x1cd574: goto L1cd574;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[5].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[7].uw[0], &r[3]);
        lq(call.ram, (r[7].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[2].ud[0] = sx(DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c));
        if (r[2].ud[0] == 0)
        {
            r[2] = r[17];
        }
        else
        {
            r[16] = {};
            goto L1cd5cc;
            for (;;)
            {
            L1cd574:
                r[2].ud[0] = sx((r[16].uw[0] << 2) + r[19].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                r[4].ud[0] = sx(DC_ELEMENT(DranMapField, colFrames, call.ram, r[1].uw[0] - 0x2bc0));
                if (r[4].ud[0] != 0)
                {
                    r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[1].uw[0] - 0x2b90));
                    r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(((r[17].uw[0] << 2) + r[17].uw[0]) << 4);
                        r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[6].ud[0] = sx(call.sp() + 0x50);
                        if (call.callGuest(8, 0x12a390, 0x1cd5c4)) // C::PickUpNearPoly
                            return;
                    L1cd5c4:
                        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1cd5cc:
                r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1cd574))
                    return;
            }
            r[2] = r[17];
        }
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1cd510, 0x1cd5c4, 0x1cd574);

    // CDranMapField::Draw(): a leaf (no calls).
    DC_ROUTINE(0x1cd720, "Draw__13CDranMapFieldFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cd798: goto L1cd798;
        case 0x1cd754: goto L1cd754;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60));
        if (r[3].ud[0] != 0)
        {
            r[16] = {};
            goto L1cd79c;
            for (;;)
            {
            L1cd754:
                r[3].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[4].uw[0] + 0xbc));
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = sx(((r[16].uw[0] << 2) + r[17].uw[0]) + 0x10000u);
                    r[3].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[1].uw[0] - 0x2b90));
                    if (r[3].ud[0] != 0)
                    {
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xac));
                        if (call.callGuest(8, r[25].uw[0], 0x1cd798))
                            return;
                    }
                }
            L1cd798:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1cd79c:
                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1cd754))
                    return;
            }
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1cd720, 0x1cd798, 0x1cd754);

    // CDranMapField::Step(): it calls SndSePlay, CCharacter::GetNowTime.
    DC_ROUTINE(0x1cd7d0, "Step__13CDranMapFieldFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1cd860: goto L1cd860;
        case 0x1cd894: goto L1cd894;
        case 0x1cd8a0: goto L1cd8a0;
        case 0x1cd80c: goto L1cd80c;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60));
        if (r[3].ud[0] != 0)
        {
            r[16] = {};
            goto L1cd8cc;
            for (;;)
            {
            L1cd80c:
                r[3].ud[0] = 0x11b0;
                r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, (r[18].uw[0] + r[19].uw[0]) + 0xbc));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx((r[16].uw[0] << 2) + r[19].uw[0]);
                    r[17].ud[0] = sx((r[3].uw[0] + 0x5478) + 0x7ff8);
                    r[4].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[17].uw[0]));
                    if (sd(r[4].ud[0]) > 0)
                    {
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0x6c9;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1cd860)) // SndSePlay
                                return;
                        L1cd860:
                            r[3].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[17].uw[0]) - 0x1);
                            DC_ELEMENT(DranMapField, pieceStates, call.ram, r[17].uw[0]) = r[3].uw[0];
                        }
                        r[4].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[17].uw[0]));
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[18].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
                            r[4] = r[18];
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0x8));
                            if (call.callGuest(8, r[25].uw[0], 0x1cd894))
                                return;
                        L1cd894:
                            r[4] = r[18];
                            if (call.callGuest(8, 0x1384e0, 0x1cd8a0)) // CCharacter::GetNowTime
                                return;
                        L1cd8a0:
                            r[3].ud[0] = 0x426c0000;
                            f[1] = r[3].uw[0];
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1cd8c8;
                            }
                            r[3].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[17].uw[0]) - 0x1);
                            DC_ELEMENT(DranMapField, pieceStates, call.ram, r[17].uw[0]) = r[3].uw[0];
                        }
                    }
                }
            L1cd8c8:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1cd8cc:
                r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1cd80c))
                    return;
            }
        }
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1cd7d0, 0x1cd860, 0x1cd894, 0x1cd8a0, 0x1cd80c);

    // skipSpace(char *, int): it calls memcmp.
    DC_ROUTINE(0x1cd910, "skipSpace__FPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cd950: goto L1cd950;
        case 0x1cd9b0: goto L1cd9b0;
        case 0x1cd9c0: goto L1cd9c0;
        case 0x1cd934: goto L1cd934;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        goto L1cd9f4;
    L1cd934:
        r[16] = {};
        r[4].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c1e0;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x103318, 0x1cd950)) // memcmp
            return;
    L1cd950:
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[16].ud[0] = 1;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + r[17].uw[0])));
        r[2].ud[0] = 0x20;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[16].ud[0] = 1;
        }
        r[2].ud[0] = 9;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[16].ud[0] = 1;
        }
        if (r[3].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[16].ud[0] = 1;
        }
        r[4].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c1e8;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x103318, 0x1cd9b0)) // memcmp
            return;
    L1cd9b0:
        if (r[2].ud[0] == 0)
        {
            goto L1cd9c4;
            for (;;)
            {
            L1cd9c0:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1cd9c4:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + r[17].uw[0])));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1cd9c0))
                    return;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[16].ud[0] = 1;
        }
        if (r[16].ud[0] == 0)
        {
            r[2] = r[17];
        }
        else
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1cd9f4:
            r[2].ud[0] = sx(gpWord(call, -0x6bf0));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cd934))
                    return;
                goto L1cd934;
            }
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1cd910, 0x1cd950, 0x1cd9b0, 0x1cd9c0, 0x1cd934);

    // CDranMapField::LoadModel(unsigned int *, CDataAlloc2<1> *): it calls printf.
    DC_ROUTINE(0x1cd3c0, "LoadModel__13CDranMapFieldFPUiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cd414: goto L1cd414;
        case 0x1cd450: goto L1cd450;
        case 0x1cd484: goto L1cd484;
        case 0x1cd4bc: goto L1cd4bc;
        case 0x1cd4f0: goto L1cd4f0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60));
        r[1].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x1cd414))
                return;
        L1cd414:
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60));
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[5] = r[17];
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x29bdf8;
            r[7] = r[16];
            r[8] = r[16];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xb4));
            if (call.callGuest(8, r[25].uw[0], 0x1cd450))
                return;
        L1cd450:
            f[13] = 0;
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60));
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            f[12] = f[13];
            f[14] = f[13];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionXyz, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x18));
            if (call.callGuest(8, r[25].uw[0], 0x1cd484))
                return;
        L1cd484:
            f[12] = 0;
            f[13] = f[12];
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60));
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            f[14] = f[12];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x1cd4bc))
                return;
        L1cd4bc:
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60) + 0x1);
            r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
            DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] - 0x2b60) = r[3].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bfd0;
            if (call.callGuest(8, 0x104698, 0x1cd4f0)) // printf
                return;
        }
    L1cd4f0:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1cd3c0, 0x1cd414, 0x1cd450, 0x1cd484, 0x1cd4bc, 0x1cd4f0);

    // CDranMapField::LoadCollision(unsigned int *, CDataAlloc2<1> *): it calls LoadCollisionFile, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_ROUTINE(0x1cd610, "LoadCollision__13CDranMapFieldFPUiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cd648: goto L1cd648;
        case 0x1cd6a0: goto L1cd6a0;
        case 0x1cd6d8: goto L1cd6d8;
        case 0x1cd70c: goto L1cd70c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[2].ud[0] = sx(DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c));
        r[1].ud[0] = sd(r[2].ud[0]) < 12 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4] = r[5];
            r[5] = r[6];
            if (call.callGuest(8, 0x126f70, 0x1cd648)) // LoadCollisionFile
                return;
        L1cd648:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[3].ud[0] = sx((DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c) << 2) + r[16].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(DranMapField, colFrames, call.ram, r[1].uw[0] - 0x2bc0) = r[2].uw[0];
            f[12] = 0;
            f[13] = f[12];
            f[14] = f[12];
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx((DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c) << 2) + r[16].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_ELEMENT(DranMapField, colFrames, call.ram, r[1].uw[0] - 0x2bc0));
            if (call.callGuest(8, 0x127e80, 0x1cd6a0)) // CFrame::SetPosition
                return;
        L1cd6a0:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx((DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c) << 2) + r[16].uw[0]);
            f[12] = 0;
            f[13] = f[12];
            f[14] = f[12];
            r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_ELEMENT(DranMapField, colFrames, call.ram, r[1].uw[0] - 0x2bc0));
            if (call.callGuest(8, 0x128dc0, 0x1cd6d8)) // CFrame::SetRotation
                return;
        L1cd6d8:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c) + 0x1);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] - 0x2b5c) = r[3].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bfd0;
            if (call.callGuest(8, 0x104698, 0x1cd70c)) // printf
                return;
        }
    L1cd70c:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1cd610, 0x1cd648, 0x1cd6a0, 0x1cd6d8, 0x1cd70c);
}
