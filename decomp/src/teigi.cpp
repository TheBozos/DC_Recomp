// The dungeon's floor definitions (TEIGIAnalyz): a text file ("def" lines) read into the data allocator, its line ends
// cut, then each tag matched against the keyword table at 0x27A4D0 (null-ended) and its arguments read (checkArg) into
// the targets at 0x27A570; keywords 11 and 12 take a number into the current entry of the table at 0x1D6B620 (0x90
// bytes each, 640 at most). Before reading, a random number 0..4 is drawn into dunRubyElement (0 on floor 8 of dungeon
// 2). The table's end mark (0x7E, which the routine sets and checks at its end) left guest RAM for the native world
// (world.h: teigiEndMark): this routine is its only reader and writer. TEIGIMdsLoad turns the table into the floor; its
// counts and colours are native too (world.h: teigi..., dun...Colour).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x1cda20, "checkArg__FPciPi", int, checkArg, (int a0, int a1, Pointer<TeigiTag> a2))
    {
        World &w = world();
        int skipSpace2, i, teigiEntry, n, argKinds, i2, i3, n2, skipSpace3, i4;
        int n3, teigiEntry2, teigiEntry3, n4, n5, teigiEntry4, i5, n6, n7, n8;
        int teigiEntry5, teigiEntry6, n9, n10, teigiEntry7, i6, n11, n12;
        Float dptofp2, dptofp3;
        skipSpace2 = a1;
        if (!a2->argCount)
            return a1;
        i = 0;
        for (;;)
        {
            if (i >= int(a2->argCount))
                return skipSpace2;
            loopTurned();
            teigiEntry = w.teigiEntry;
            Pointer<TeigiEntry>((((teigiEntry << 3) + teigiEntry) << 4) + 0x1d6b620)->values[0] = Float(int(a2->tagId)).bits;
            n = i << 2;
            argKinds = Pointer<TeigiTag>(n + a2.address)->argKinds[0];
            if (argKinds != 2)
            {
                if (argKinds != 1)
                {
                    if (!argKinds)
                    {
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) != 34)
                            return -1;
                        i2 = skipSpace2 + 1;
                        i3 = 0;
                        for (;;)
                        {
                            if (i3 >= 32)
                                goto L1;
                            loopTurned();
                            n2 = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n2 == 34)
                                break;
                            *Pointer<uint8_t>(i3 + ((((teigiEntry << 3) + teigiEntry) << 2) + 0x1d65c20)) = n2;
                            i2++;
                            i3++;
                        }
                        *Pointer<uint8_t>(i3 + ((((teigiEntry << 3) + teigiEntry) << 2) + 0x1d65c20)) = 0;
                        i2++;
                    L1:
                        if (i3 == 32)
                            return -1;
                        skipSpace2 = skipSpace(a0, i2);
                    }
                }
                else
                {
                    if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) != 44)
                        return -1;
                    skipSpace3 = skipSpace(a0, skipSpace2 + 1);
                    i4 = skipSpace3;
                    n3 = a0 + skipSpace3;
                    if (!memcmp(n3, 0x29c1f0, 2))
                    {
                        teigiEntry2 = w.teigiEntry;
                        Element(TeigiEntry, values, uint32_t(n + ((((teigiEntry2 << 3) + teigiEntry2) << 4) + 0x1d6b624))) = Float(1.0f).bits;
                        if (i >= 32)
                            at_104698(0x29c200);
                        i4 += 2;
                    }
                    else if (!memcmp(n3, 0x29c218, 3))
                    {
                        teigiEntry3 = w.teigiEntry;
                        Element(TeigiEntry, values, uint32_t(n + ((((teigiEntry3 << 3) + teigiEntry3) << 4) + 0x1d6b624))) = 0;
                        if (i >= 32)
                            at_104698(0x29c200);
                        i4 += 3;
                    }
                    else
                    {
                        n4 = 0;
                        n5 = int8_t(*Pointer<uint8_t>(n3));
                        if (n5 == 45)
                            n4 = 1;
                        if (n5 >= 48 && n5 < 58)
                            n4 = 1;
                        if (!n4)
                            return -1;
                        dptofp2 = dptofp(atof(n3));
                        teigiEntry4 = w.teigiEntry;
                        Element(TeigiEntry, values, uint32_t(n + ((((teigiEntry4 << 3) + teigiEntry4) << 4) + 0x1d6b624))) = dptofp2.bits;
                        if (i >= 32)
                            at_104698(0x29c200);
                        for (i5 = 0; turn(i5 < 32); i5++)
                        {
                            n6 = 0;
                            if (int8_t(*Pointer<uint8_t>(a0 + i4)) == 45)
                            {
                                i4++;
                                n6 = 1;
                            }
                            n7 = int8_t(*Pointer<uint8_t>(a0 + i4));
                            if (n7 >= 48 && n7 < 58)
                            {
                                i4++;
                                n6 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a0 + i4)) == 46)
                            {
                                i4++;
                                n6 = 1;
                            }
                            if (!n6)
                                break;
                        }
                        if (i5 == 32)
                            return -1;
                    }
                    skipSpace2 = skipSpace(a0, i4);
                }
            }
            else
            {
                n8 = a0 + skipSpace2;
                if (!memcmp(n8, 0x29c1f0, 2))
                {
                    teigiEntry5 = w.teigiEntry;
                    Element(TeigiEntry, values, uint32_t(n + ((((teigiEntry5 << 3) + teigiEntry5) << 4) + 0x1d6b624))) = Float(1.0f).bits;
                    if (i >= 32)
                        at_104698(0x29c200);
                    skipSpace2 += 2;
                }
                else if (!memcmp(n8, 0x29c218, 3))
                {
                    teigiEntry6 = w.teigiEntry;
                    Element(TeigiEntry, values, uint32_t(n + ((((teigiEntry6 << 3) + teigiEntry6) << 4) + 0x1d6b624))) = 0;
                    if (i >= 32)
                        at_104698(0x29c200);
                    skipSpace2 += 3;
                }
                else
                {
                    n9 = 0;
                    n10 = int8_t(*Pointer<uint8_t>(n8));
                    if (n10 == 45)
                        n9 = 1;
                    if (n10 >= 48 && n10 < 58)
                        n9 = 1;
                    if (!n9)
                        return -1;
                    dptofp3 = dptofp(atof(n8));
                    teigiEntry7 = w.teigiEntry;
                    Element(TeigiEntry, values, uint32_t(n + ((((teigiEntry7 << 3) + teigiEntry7) << 4) + 0x1d6b624))) = dptofp3.bits;
                    if (i >= 32)
                        at_104698(0x29c200);
                    for (i6 = 0; turn(i6 < 32); i6++)
                    {
                        n11 = 0;
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) == 45)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        n12 = int8_t(*Pointer<uint8_t>(a0 + skipSpace2));
                        if (n12 >= 48 && n12 < 58)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace2)) == 46)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        if (!n11)
                            break;
                    }
                    if (i6 == 32)
                        return -1;
                }
                skipSpace2 = skipSpace(a0, skipSpace2);
            }
            i++;
        }
    }

    // void TEIGIImgLoad(unsigned *pack, CDataAlloc2<1> *): the floor definitions' images loaded from the pack.
    DC_FUNCTION(0x1ce450, "TEIGIImgLoad__FPUiP14CDataAlloc2<1>", void, TEIGIImgLoad, (int pack, Pointer<CDataAlloc2> a1))
    {
        Frame<0x220> frame;
        int i = 0;
        at_105568(0x1d81e20);
        int i2 = 0x27a610;
        int i3 = frame + 0x190;
        int i4 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i2 + 8));
        *Pointer<uint64_t>(i3) = *Pointer<uint64_t>(i2);
        *Pointer<uint32_t>(i3 + 8) = f.bits;
        int i5 = 0x27a650;
        int i6 = frame + 0x1d0;
        int i7 = 2;
        do
        {
            Quad quad2 = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad2;
            i6 += 16;
        } while (turn(i7 > 0));
        *Pointer<uint32_t>(i6) = *Pointer<uint32_t>(i5);
        int n = frame + 0x200;
        uint64_t dword10 = minimapTexInit().dword10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27a680);
        *Pointer<uint64_t>(n + 16) = dword10;
        for (int i8 = 0; turn(i8 < 4); i8++)
            CTextureManager_DeleteTextureBlock(0x1c75870, i8 + 64);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_CleanUpBuffer(0x1c75870);
        int i9 = 0;
        for (;;)
        {
            if (i9 >= world().teigiEntry)
                return;
            loopTurned();
            int n2 = ((i9 << 3) + i9) << 4;
            Pointer<TeigiEntry> teigiEntry(n2 + 0x1d6b620);
            if (dunTeigiSetPath().tagId == fptosi(asFloat(teigiEntry->values[0])))
                at_105568(0x1d81e20);
            if (dunTeigiGrdImg().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                at_105568(frame + 0x90);
                int n3 = (((i9 << 3) + i9) << 2) + 0x1d65c20;
                strcat(frame + 0x90, n3);
                at_105568(n3);
                int n4 = a1->base + (a1->used << 4);
                int packFile2 = GetPackFile2(pack, n3, frame + 0x21c);
                CDataAlloc2_1_Alloc(a1, (((int(Member(TEIGIImgLoadFrame, packSize, frame + 0x21c)) >> 6) + 1) << 6) >> 4);
                at_1033b0(n4, packFile2, Member(TEIGIImgLoadFrame, packSize, frame + 0x21c));
                int n5 = ((i << 1) + i) << 2;
                Pointer<TEIGIImgLoadFrame> tEIGIImgLoadFrame(n5 + (frame + 0));
                tEIGIImgLoadFrame->textures[0].name = n4;
                tEIGIImgLoadFrame->textures[0].slot = 3;
                Pointer<TEIGIImgLoadFrame>(n5 + (frame + 0))->textures[0].value = fptosi(asFloat(Member(TeigiEntry, values[2], uint32_t(n2 + 0x1d6b628))));
                i++;
                Pointer<TEIGIImgLoadFrame>(frame + 0)->textures[i].name = 0;
                CTextureManager_DeleteTextureBlock(0x1c75870, 3);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_CleanUpBuffer(0x1c75870);
                CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x190);
                CTextureAnime_Initialize(0x1f00150, 0x1f00340, 96);
                int packFile22 = GetPackFile2(pack, 0x29c2a8, frame + 0x21c);
                if (packFile22)
                {
                    for (int i10 = 0; turn(i10 < 96); i10++)
                        CTexAnimeData_Initialize((((((i10 << 2) + i10) << 1) + i10) << 3) + 0x1f00340);
                    CTextureAnime_LoadCFGFile(0x1f00150, packFile22, Member(TEIGIImgLoadFrame, packSize, frame + 0x21c));
                }
            }
            if (dunTeigiFireImg().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                at_105568(frame + 0x90);
                strcat(frame + 0x90, (((i9 << 3) + i9) << 2) + 0x1d65c20);
                at_104698(0x29c2b8);
                int packFile23 = GetPackFile2(pack, 0x29c2c0, frame + 0x21c);
                int n6 = frame + 0x1dc;
                Member(TEIGIImgLoadFrame, textures2[1].name, uint32_t(n6)) = packFile23;
                if (!Member(TEIGIImgLoadFrame, textures2[1].name, uint32_t(n6)))
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(0x1c75870, 14);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_CleanUpBuffer(0x1c75870);
                CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x1d0);
            }
            if (dunTeigiMinimapImg().tagId == fptosi(asFloat(teigiEntry->values[0])))
            {
                at_105568(frame + 0x90);
                strcat(frame + 0x90, (((i9 << 3) + i9) << 2) + 0x1d65c20);
                Pointer<TextureFileEntry>(frame + 0x200)->name = GetPackFile2(pack, frame + 0x90, frame + 0x21c);
                if (!Pointer<TextureFileEntry>(frame + 0x200)->name)
                    game_exit2(-1);
                CTextureManager_DeleteTextureBlock(0x1c75870, 31);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_CleanUpBuffer(0x1c75870);
                CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x200);
            }
            i9++;
        }
    }

    // CDranMapField::AddCollision(CCPoly *, int, CBoxVu0): it calls CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1cd510, "AddCollision__13CDranMapFieldFP6CCPolyi7CBoxVu0", int, CDranMapField_AddCollision, (Pointer<DranMapField> self, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        int i = a2;
        int n = frame + 0x50;
        Quad quad = *Pointer<Quad>(a3 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a3);
        *Pointer<Quad>(n + 16) = quad;
        if (!self->colCount)
            return i;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(self->colCount))
                return i;
            loopTurned();
            Pointer<DranMapField> dranMapField2((i2 << 2) + self.address);
            int colFrames = dranMapField2->colFrames[0];
            if (colFrames && int(dranMapField2->pieceStates[0]) >= 2)
                i += CFrame_PickUpNearPoly(colFrames, a1 + (((i << 2) + i) << 4), frame + 0x50);
            i2++;
        }
    }

    // CDranMapField::Draw(): a leaf (no calls).
    DC_FUNCTION(0x1cd720, "Draw__13CDranMapFieldFv", void, CDranMapField_Draw, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->modelCount))
                return;
            loopTurned();
            Pointer<CCharacter> character(i * 4528 + self.address);
            if (character->rootFrame && self->pieceStates[i])
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->draw, int(character.address));
            i++;
        }
    }

    // CDranMapField::Step(): it calls SndSePlay, CCharacter::GetNowTime.
    DC_FUNCTION(0x1cd7d0, "Step__13CDranMapFieldFv", void, CDranMapField_Step, (Pointer<DranMapField> self))
    {
        if (!self->modelCount)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->modelCount))
                return;
            loopTurned();
            int n = i * 4528;
            if (Pointer<CCharacter>(n + self.address)->rootFrame)
            {
                int n2 = (i << 2) + self.address + 54384;
                int pieceStates = Element(DranMapField, pieceStates, uint32_t(n2));
                if (pieceStates > 0)
                {
                    if (pieceStates == 2)
                    {
                        SndSePlay(1737, -1, 0);
                        Element(DranMapField, pieceStates, uint32_t(n2))--;
                    }
                    if (Element(DranMapField, pieceStates, uint32_t(n2)) == 1)
                    {
                        Pointer<CCharacter> character(self.address + n);
                        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->step, int(character.address));
                        if (CCharacter_GetNowTime(character) >= 59.0f)
                            Element(DranMapField, pieceStates, uint32_t(n2))--;
                    }
                }
            }
            i++;
        }
    }

    // skipSpace(char *, int): it calls memcmp.
    DC_FUNCTION(0x1cd910, "skipSpace__FPci", int, skipSpace, (int a0, int a1))
    {
        int i = a1;
        for (;;)
        {
            int n = *Pointer<uint32_t>(0x2a2c00);
            if (i >= n)
                return n;
            loopTurned();
            int n2 = 0;
            if (!memcmp(a0 + i, 0x29c1e0, 2))
            {
                i++;
                n2 = 1;
            }
            int n3 = int8_t(*Pointer<uint8_t>(a0 + i));
            if (n3 == 32)
                n2 = 1;
            if (n3 == 9)
                n2 = 1;
            if (!n3)
            {
                i++;
                n2 = 1;
            }
            if (!memcmp(a0 + i, 0x29c1e8, 2))
            {
                while (turn(*Pointer<uint8_t>(a0 + i)))
                    i++;
                i++;
                n2 = 1;
            }
            if (!n2)
                return i;
            i++;
        }
    }

    // CDranMapField::LoadModel(unsigned int *, CDataAlloc2<1> *): it calls printf.
    DC_FUNCTION(0x1cd3c0, "LoadModel__13CDranMapFieldFPUiP14CDataAlloc2<1>", int, CDranMapField_LoadModel, (Pointer<DranMapField> self, int a1, int a2))
    {
        int modelCount = self->modelCount;
        if (modelCount >= 12)
            return at_104698(0x29bfd0);
        Pointer<CCharacter> character(self.address + modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->initialize, int(character.address), a1, a2);
        Pointer<CCharacter> character2(self.address + self->modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character2->vtable)->loadPackData, int(character2.address), a1, int(0x29bdf8), a2, a2);
        Pointer<CCharacter> character3(self.address + self->modelCount * 4528);
        callAt<void>(Pointer<CCharacterVtbl>(character3->vtable)->setPositionXyz, int(character3.address), Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CCharacter> character4(self.address + self->modelCount * 4528);
        int n = callAt<int>(Pointer<CCharacterVtbl>(character4->vtable)->setRotationXyz, int(character4.address), Float(0.0f), Float(0.0f), Float(0.0f));
        self->modelCount++;
        return n;
    }

    // CDranMapField::LoadCollision(unsigned int *, CDataAlloc2<1> *): it calls LoadCollisionFile, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1cd610, "LoadCollision__13CDranMapFieldFPUiP14CDataAlloc2<1>", int, CDranMapField_LoadCollision, (Pointer<DranMapField> self, int a1, int a2))
    {
        if (int(self->colCount) >= 12)
            return at_104698(0x29bfd0);
        int loadCollisionFile2 = LoadCollisionFile2(a1, a2);
        self->colFrames[int(self->colCount)] = loadCollisionFile2;
        CFrame_SetPosition2(self->colFrames[int(self->colCount)], 0.0f, 0.0f, 0.0f);
        Pointer<DranMapField> dranMapField2((self->colCount << 2) + self.address);
        CFrame_SetRotation(dranMapField2->colFrames[0], 0.0f, 0.0f, 0.0f);
        self->colCount++;
        return dranMapField2.address;
    }
}
