// The opening's book (OpeningBookKey, a frame of it): its file read, the text window made, the pages faded in and
// out, then the hero's name entered. The menu buffer's place in the book's file left guest RAM for the native world
// (world.h: openingBookBuffer); this routine is its only reader and writer. The book's own state (0x1DABC70..7C,
// halfwords) is the typed record world().openBook (half1 reaches it as the original does); the message object (ClsMes at 0x1DA2350) stays in guest memory.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kBook = 0x1db0000, kMes = 0x1da0000;
        // The book's halfwords, from kBook.
        constexpr int32_t kMade = -0x4390, kFile = -0x438e, kName = -0x438c, kPage = -0x438a, kStep = -0x4388,
                          kTimer = -0x4386, kAlpha = -0x4384;
        constexpr uint32_t kReadBG = 0x13ece0, kReadBGSync = 0x13ee30, kGetReadBGFile = 0x13ec60, kGetPackFile = 0x13f720,
                           kDeleteTextureBlock = 0x133700, kTextureBlockSync = 0x133a60, kLoadTextureBlockEX = 0x1340c0,
                           kMenuCalcBufAlignment = 0x22bc00, kInitMesWinTbl = 0x14f590, kSetMesFukidashi = 0x14dbb0,
                           kGetMenuLangFlag = 0x22ba00, kSetBuff = 0x14da00, kMakeMesWin = 0x150550, kPadPushed = 0x12b870,
                           kInitNameRegist = 0x2384a0, kNameEnterKey = 0x23a840;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(int16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        // A global as the original reaches it: at (r1) loaded with its upper half first.
        uint32_t &word1(const Call &call, uint32_t base, int32_t off)
        {
            call.ctx->r[1].ud[0] = base;
            return word(call, base + static_cast<uint32_t>(off));
        }
        // The book's halfwords (world().openBook) as the original reaches them: at (r1) with r1 = kBook.
        int16_t &half1(const Call &call, int32_t off)
        {
            call.ctx->r[1].ud[0] = kBook;
            OpenBook &b = world().openBook;
            switch (off)
            {
            case kMade: return b.shown;
            case kFile: return b.textureBlock;
            case kName: return b.nameKind;
            case kPage: return b.page;
            case kStep: return b.step;
            case kTimer: return b.fade;
            default: return b.windowWord; // kAlpha
            }
        }
    }

    // int OpeningBookKey(): the background reads served (ReadBG), then by step (0x1DABC78, a jump table at 0x29F720):
    // 0, the book's file once read (its textures loaded, the menu buffer placed after them, the window's message laid
    // out and made: page 0x64), then the fade in (timer 0x80); 1, the page fading in (alpha + 2 up to 0x80); 2,
    // fading out (alpha - 2), then the next page (MakeMesWin(0x64 + page)) and step 1; 3, a button (pad 0x40) for
    // the next page, after the tenth step 4; 4, the last fade out, then the name entry set up (step 5); 5, the name
    // entered (NameEnterKey's answer returned). 0 otherwise.
    DC_ROUTINE(0x23cf10, "OpeningBookKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &wd = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto sp = [&] { return call.sp(); };
        switch (call.from)
        {
        case 0x23cf2c: goto served;
        case 0x23cf60: goto reading;
        case 0x23cf78: goto synced;
        case 0x23cf90: goto copy;
        case 0x23cfd0: goto file;
        case 0x23cfec: goto texture;
        case 0x23d008: goto deleted;
        case 0x23d018: goto synced2;
        case 0x23d030: goto loaded;
        case 0x23d058: goto aligned;
        case 0x23d074: goto message;
        case 0x23d104: goto tabled;
        case 0x23d150: goto clearA;
        case 0x23d184: goto clearB;
        case 0x23d204: goto clearC;
        case 0x23d250: goto bubbled;
        case 0x23d294: goto language;
        case 0x23d2e4: goto buffered;
        case 0x23d35c: goto made;
        case 0x23d3c4: goto fadeIn;
        case 0x23d414: goto fadeOut;
        case 0x23d470: goto turned;
        case 0x23d484: goto waiting;
        case 0x23d498: goto pushed;
        case 0x23d4d4: goto closing;
        case 0x23d534: goto named;
        case 0x23d548: goto naming;
        case 0x23d550: goto entered;
        default: break;
        }
        call.open(0x70, saves);
        if (call.callGuest(8, kReadBG, 0x23cf2c))
            return;
    served:
        r[16] = r[0];
        r[4].ud[0] = sh(half1(call, kStep));
        r[1].ud[0] = r[4].ud[0] < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = sx(0x29f720);
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x23cf60: goto reading;
                case 0x23d3c4: goto fadeIn;
                case 0x23d484: goto waiting;
                case 0x23d414: goto fadeOut;
                case 0x23d4d4: goto closing;
                case 0x23d548: goto naming;
                default: goto done; // the table is the ELF's own (.rodata): these six
                }
            }

        reading:
            r[2].ud[0] = sh(half1(call, kMade));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, kReadBGSync, 0x23cf78))
                    return;
            synced:
                if (r[2].ud[0] == 0)
                {
                    // The texture load's info (36 bytes from 0x295FC0) at sp + 0x40, its file the book's.
                    r[2].ud[0] = 0x290000;
                    r[5].ud[0] = sx(0x295fc0);
                    r[4].ud[0] = sx(sp() + 0x40);
                    r[3].ud[0] = 2;
                copy:
                    lq(call.ram, r[5].uw[0], &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                    r[3].ud[0] = sx(r[3].uw[0] - 1);
                    sq(call.ram, r[4].uw[0], &r[2]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        if (call.checkpoint(32, 0x23cf90))
                            return;
                        goto copy;
                    }
                    fu[2] = word(call, r[5].uw[0]);
                    word(call, r[4].uw[0]) = fu[2];
                    r[2].ud[0] = sh(half1(call, kFile));
                    word(call, sp() + 0x44) = r[2].uw[0];
                    word(call, sp() + 0x50) = r[2].uw[0];
                    r[4] = r[0];
                    if (call.callGuest(8, kGetReadBGFile, 0x23cfd0))
                        return;
                file:
                    r[17] = r[2];
                    r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = sx(0x29f6f8);
                    r[6] = r[0];
                    if (call.callGuest(8, kGetPackFile, 0x23cfec))
                        return;
                texture:
                    word(call, sp() + 0x4c) = r[2].uw[0];
                    r[5].ud[0] = sh(half1(call, kFile));
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(0x1c75870);
                    if (call.callGuest(8, kDeleteTextureBlock, 0x23d008))
                        return;
                deleted:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(0x1c75870);
                    if (call.callGuest(8, kTextureBlockSync, 0x23d018))
                        return;
                synced2:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(0x1c75870);
                    r[5].ud[0] = sx(0xffffffffu);
                    r[6].ud[0] = sx(sp() + 0x40);
                    if (call.callGuest(8, kLoadTextureBlockEX, 0x23d030))
                        return;
                loaded:
                    // The menu buffer: past the file's data (its size rounded down to 16), 16 more, aligned.
                    r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x90));
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8c));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x10);
                    wd.openingBookBuffer = static_cast<int32_t>(r[2].uw[0]);
                    r[4].ud[0] = sx(static_cast<uint32_t>(wd.openingBookBuffer));
                    if (call.callGuest(8, kMenuCalcBufAlignment, 0x23d058))
                        return;
                aligned:
                    wd.openingBookBuffer = static_cast<int32_t>(r[2].uw[0]);
                    r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x8c));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = sx(0x29f708);
                    r[6] = r[0];
                    if (call.callGuest(8, kGetPackFile, 0x23d074))
                        return;
                message:
                    // The message window: its place, size and defaults.
                    r[17] = r[2];
                    r[2].ud[0] = 0x46;
                    word1(call, kMes, 0x2368) = r[2].uw[0];
                    r[2].ud[0] = 0xa;
                    word1(call, kMes, 0x236c) = r[2].uw[0];
                    word1(call, kMes, 0x2370) = 0;
                    word1(call, kMes, 0x2374) = 0;
                    word1(call, kMes, 0x2378) = 0;
                    word1(call, kMes, 0x23e0) = 0;
                    r[2].ud[0] = 1;
                    word1(call, kMes, 0x23e4) = r[2].uw[0];
                    fu[0] = word1(call, kMes, 0x23f8);
                    word1(call, kMes, 0x23f4) = fu[0];
                    word1(call, kMes, 0x23fc) = 0;
                    word1(call, kMes, 0x2404) = 0;
                    word1(call, kMes, 0x2408) = 0;
                    word1(call, kMes, 0x240c) = 0;
                    word1(call, kMes, 0x2410) = 0;
                    r[2].ud[0] = kMes;
                    r[4].ud[0] = sx(kMes + 0x2350);
                    if (call.callGuest(8, kInitMesWinTbl, 0x23d104))
                        return;
                tabled:
                    r[2].ud[0] = sx(word1(call, kMes, 0x39f8));
                    word1(call, kMes, 0x39fc) = r[2].uw[0];
                    word1(call, kMes, 0x3a00) = 0;
                    word1(call, kMes, 0x3a04) = 0;
                    word1(call, kMes, 0x3a08) = 0;
                    r[2].ud[0] = sx(0xffffffffu);
                    word1(call, kMes, 0x3a0c) = r[2].uw[0];
                    r[2].ud[0] = 0x80;
                    word1(call, kMes, 0x3a24) = r[2].uw[0];
                    r[5] = r[0];
                    for (;;)
                    {
                        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x23d150))
                            return;
                    clearA:
                        r[4].ud[0] = sx(0xffffffffu);
                        r[3].ud[0] = sx(r[5].uw[0] << 2);
                        r[2].ud[0] = kMes;
                        r[2].ud[0] = sx(kMes + 0x3a30);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        word(call, r[2].uw[0]) = r[4].uw[0];
                        r[5].ud[0] = sx(r[5].uw[0] + 1);
                    }
                    r[4] = r[0];
                    for (;;)
                    {
                        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x23d184))
                            return;
                    clearB:
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = kMes;
                        r[2].ud[0] = sx(kMes + 0x3a58);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        word(call, r[2].uw[0]) = 0;
                        r[4].ud[0] = sx(r[4].uw[0] + 1);
                    }
                    word1(call, kMes, 0x3a78) = 0;
                    word1(call, kMes, 0x3a7c) = 0;
                    r[2].ud[0] = 1;
                    word1(call, kMes, 0x3a80) = r[2].uw[0];
                    word1(call, kMes, 0x3a84) = 0;
                    r[2].ud[0] = sx(0xffffffffu);
                    word1(call, kMes, 0x3a88) = r[2].uw[0];
                    word1(call, kMes, 0x3a8c) = r[2].uw[0];
                    word1(call, kMes, 0x3a90) = r[2].uw[0];
                    word1(call, kMes, 0x3a94) = 0;
                    word1(call, kMes, 0x3a98) = 0;
                    r[4] = r[0];
                    for (;;)
                    {
                        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x23d204))
                            return;
                    clearC:
                        r[3].ud[0] = sx(0xffffffffu);
                        r[5].ud[0] = sx(r[4].uw[0] << 3);
                        r[2].ud[0] = kMes;
                        r[2].ud[0] = sx(kMes + 0x3aa0);
                        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = kMes;
                        r[2].ud[0] = sx(kMes + 0x3aa4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[4].ud[0] = sx(r[4].uw[0] + 1);
                    }
                    r[2].ud[0] = kMes;
                    r[4].ud[0] = sx(kMes + 0x2350);
                    r[5].ud[0] = 4;
                    if (call.callGuest(8, kSetMesFukidashi, 0x23d250))
                        return;
                bubbled:
                    word1(call, kMes, 0x23f4) = 0;
                    word1(call, kMes, 0x23f8) = 0;
                    r[2].ud[0] = 1;
                    word1(call, kMes, 0x3a14) = r[2].uw[0];
                    word1(call, kMes, 0x3a1c) = r[2].uw[0];
                    r[2].ud[0] = 0x28;
                    word1(call, kMes, 0x2360) = r[2].uw[0];
                    r[2].ud[0] = 3;
                    word1(call, kMes, 0x2364) = r[2].uw[0];
                    if (call.callGuest(8, kGetMenuLangFlag, 0x23d294))
                        return;
                language:
                    r[18] = r[2];
                    if (sd(r[18].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(word1(call, kMes, 0x2358));
                        r[2].ud[0] = sx(r[2].uw[0] - 1);
                        word1(call, kMes, 0x2358) = r[2].uw[0];
                    }
                    r[2].ud[0] = 0x1a;
                    word1(call, kMes, 0x3a9c) = r[2].uw[0];
                    r[2].ud[0] = 0x1d00000;
                    r[2].ud[0] = sx(0x1cf8c40);
                    word1(call, kMes, 0x3b00) = r[2].uw[0];
                    r[2].ud[0] = kMes;
                    r[4].ud[0] = sx(kMes + 0x2350);
                    r[5] = r[17];
                    if (call.callGuest(8, kSetBuff, 0x23d2e4))
                        return;
                buffered:
                    r[2].ud[0] = sh(half1(call, kAlpha));
                    word1(call, kMes, 0x3a24) = r[2].uw[0];
                    r[2].ud[0] = 1;
                    half1(call, kMade) = 1;
                    r[2].ud[0] = 0x80;
                    half1(call, kTimer) = 0x80;
                    // The language's line spacing: a 7-byte table (gp - 0x75E0) on the stack, its entry + 300.
                    r[4].ud[0] = sx(sp() + 0x68);
                    fu[0] = word(call, call.gpRelative(-0x75e0));
                    r[3].ud[0] = sh(*Ptr<int16_t>{call.ram, call.gpRelative(-0x75dc)});
                    r[2].ud[0] = *at(call.ram, call.gpRelative(-0x75da), 1);
                    word(call, r[4].uw[0]) = fu[0];
                    *Ptr<uint16_t>{call.ram, r[4].uw[0] + 4} = static_cast<uint16_t>(r[3].uw[0]);
                    *at(call.ram, r[4].uw[0] + 6, 1) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = sx(r[18].uw[0] + sp());
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*at(call.ram, r[2].uw[0] + 0x68, 1))));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x12c);
                    word1(call, kMes, 0x2354) = r[2].uw[0];
                    r[2].ud[0] = sx(0xffffffffu);
                    word1(call, kMes, 0x3a0c) = r[2].uw[0];
                    r[2].ud[0] = kMes;
                    r[4].ud[0] = sx(kMes + 0x2350);
                    r[5].ud[0] = 0x64;
                    if (call.callGuest(8, kMakeMesWin, 0x23d35c))
                        return;
                }
            }
        made:
            // Made: the timer down to 0, then step 1 (alpha from 0).
            r[2].ud[0] = sh(half1(call, kMade));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sh(half1(call, kTimer));
                r[2].ud[0] = sx(r[2].uw[0] - 1);
                half1(call, kTimer) = static_cast<int16_t>(r[2].uw[0]);
                r[2].ud[0] = sh(half1(call, kTimer));
                if (sd(r[2].ud[0]) <= 0)
                    half1(call, kTimer) = 0;
            }
            r[2].ud[0] = sh(half1(call, kTimer));
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = 1;
                half1(call, kStep) = 1;
                half1(call, kAlpha) = 0;
                goto done;

            fadeIn:
                r[2].ud[0] = sh(half1(call, kAlpha));
                r[2].ud[0] = sx(r[2].uw[0] + 2);
                half1(call, kAlpha) = static_cast<int16_t>(r[2].uw[0]);
                r[2].ud[0] = sh(half1(call, kAlpha));
                r[2].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                    half1(call, kAlpha) = 0x80;
                    r[2].ud[0] = 2;
                    half1(call, kStep) = 2;
                    half1(call, kTimer) = 0;
                    goto done;

                fadeOut:
                    r[2].ud[0] = sh(half1(call, kAlpha));
                    r[2].ud[0] = sx(r[2].uw[0] - 2);
                    half1(call, kAlpha) = static_cast<int16_t>(r[2].uw[0]);
                    r[2].ud[0] = sh(half1(call, kAlpha));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        half1(call, kAlpha) = 0;
                        r[2].ud[0] = sh(half1(call, kPage));
                        r[2].ud[0] = sx(r[2].uw[0] + 1);
                        half1(call, kPage) = static_cast<int16_t>(r[2].uw[0]);
                        r[2].ud[0] = sh(half1(call, kPage));
                        r[5].ud[0] = sx(r[2].uw[0] + 0x64);
                        r[2].ud[0] = kMes;
                        r[4].ud[0] = sx(kMes + 0x2350);
                        if (call.callGuest(8, kMakeMesWin, 0x23d470))
                            return;
                    turned:
                        r[2].ud[0] = 1;
                        half1(call, kStep) = 1;
                        goto done;

                    waiting:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = sx(0x1cbc540);
                        r[5].ud[0] = 0x40;
                        if (call.callGuest(8, kPadPushed, 0x23d498))
                            return;
                    pushed:
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 3;
                            half1(call, kStep) = 3;
                            r[2].ud[0] = sh(half1(call, kPage));
                            r[2].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 4;
                                half1(call, kStep) = 4;
                                goto done;

                            closing:
                                r[2].ud[0] = sh(half1(call, kAlpha));
                                r[2].ud[0] = sx(r[2].uw[0] - 1);
                                half1(call, kAlpha) = static_cast<int16_t>(r[2].uw[0]);
                                r[4].ud[0] = sh(half1(call, kAlpha));
                                if (sd(r[4].ud[0]) <= 0)
                                {
                                    r[3].ud[0] = sh(half1(call, kStep));
                                    r[2].ud[0] = 4;
                                    if (!(r[3].ud[0] != r[2].ud[0] || sd(r[4].ud[0]) > 0))
                                    {
                                        word1(call, kMes, 0x3a14) = 0;
                                        r[5].ud[0] = sh(half1(call, kName));
                                        r[4] = r[0];
                                        r[6].ud[0] = sx(static_cast<uint32_t>(wd.openingBookBuffer));
                                        if (call.callGuest(8, kInitNameRegist, 0x23d534))
                                            return;
                                    named:
                                        r[2].ud[0] = 5;
                                        half1(call, kStep) = 5;
                                        goto done;

                                    naming:
                                        if (call.callGuest(8, kNameEnterKey, 0x23d550))
                                            return;
                                    entered:
                                        r[16] = r[2];
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    done:
        r[2] = r[16];
        call.close(0x70, saves);
    }
    DC_RESUMES(0x23cf10, 0x23cf2c, 0x23cf60, 0x23cf78, 0x23cf90, 0x23cfd0, 0x23cfec, 0x23d008, 0x23d018, 0x23d030,
        0x23d058, 0x23d074, 0x23d104, 0x23d150, 0x23d184, 0x23d204, 0x23d250, 0x23d294, 0x23d2e4, 0x23d35c, 0x23d3c4,
        0x23d414, 0x23d470, 0x23d484, 0x23d498, 0x23d4d4, 0x23d534, 0x23d548, 0x23d550);

    // void InitOpeningBook(...): the opening book set up (its pages read).
    DC_ROUTINE(0x23ce60, "InitOpeningBook__FP1Pi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23ce94: goto L23ce94;
        case 0x23cea0: goto L23cea0;
        case 0x23ceb4: goto L23ceb4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        r[16] = r[4];
        if (r[4].ud[0] == 0)
        {
            r[16].ud[0] = sx(w.readBuffer);
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x22bc00, 0x23ce94)) // MenuCalcBufAlignment
            return;
    L23ce94:
        r[16] = r[2];
        if (call.callGuest(8, 0x13ecc0, 0x23cea0)) // StartReadBG
            return;
    L23cea0:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f6c8;
        r[5] = r[16];
        if (call.callGuest(8, 0x22bab0, 0x23ceb4)) // LoadFileBGMenuData
            return;
    L23ceb4:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[1].ud[0] = 0x1db0000;
        world().openBook.textureBlock = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x4)));
        r[1].ud[0] = 0x1db0000;
        world().openBook.nameKind = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1db0000;
        world().openBook.shown = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1db0000;
        world().openBook.step = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1db0000;
        world().openBook.page = static_cast<uint16_t>(0);
        r[3].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        world().openBook.fade = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1db0000;
        world().openBook.windowWord = static_cast<uint16_t>(0);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x23ce60, 0x23ce94, 0x23cea0, 0x23ceb4);
}
