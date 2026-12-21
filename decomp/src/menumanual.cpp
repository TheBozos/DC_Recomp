// The in-game manual (the main menu's "manual"): its set-up (InitMenuManual), its message buffer and windows
// (SetManualMsgBuffer), its keys (MenuManualKey), its drawing (DrawManualMsg) and its exit (ExitManualMenu). The
// pointer they keep to the manual's message object (a ClsMes, 0x1DA9080) left guest RAM for the native world
// (world.h: manualMes); these are its only readers and writers. The manual's own state (0x1DAA870.., halfwords and
// words below kB) and the second message object (0x1DA3B10) stay in guest memory.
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
        constexpr uint32_t kA = 0x1da0000, kB = 0x1db0000; // the two upper halves the original loads into at (r1)
        constexpr uint32_t kMes = 0x1da9080, kMes2 = 0x1da3b10, kPad = 0x1cbc540, kTextures = 0x1c75870;
        // The manual's state, as kB's (signed) low halves.
        constexpr uint32_t kLoaded = 0xa876, kWaiting = 0xa878, kTex0 = 0xa870, kTex1 = 0xa872, kTex2 = 0xa874,
                           kCursor = 0xa87a, kStep = 0xa87c, kSavedHeight = 0xa87e, kPart = 0xa880, kPage = 0xa884,
                           kTimer = 0xa888, kImage = 0xa894, kImageCount = 0xa896, kText = 0xa898, kText2 = 0xa89c,
                           kBuffer = 0xa8a0;
        constexpr uint32_t kReadBG = 0x13ece0, kReadBGSync = 0x13ee30, kGetReadBGFile = 0x13ec60, kStartReadBG = 0x13ecc0,
                           kGetPackFile = 0x13f720, kDeleteTextureBlock = 0x133700, kTextureBlockSync = 0x133a60,
                           kLoadTextureBlockEX = 0x1340c0, kMenuCalcBufAlignment = 0x22bc00,
                           kLoadFileBGMenuData = 0x22bab0, kInitMesWinTbl = 0x14f590, kPreset = 0x14da60,
                           kGetMenuLangFlag = 0x22ba00, kGetMenuCommonFontW = 0x22c090, kSetBuff = 0x14da00,
                           kMakeMesWin = 0x150550, kStep_ = 0x14dd90, kDraw = 0x153310, kMenuWindow = 0x22d0e0,
                           kMenuTextureDelete = 0x22d130, kPadPushed = 0x12b870, kSePlay = 0x22cef0,
                           kSetManualMsgBuffer = 0x233f00, kExitManualMenu = 0x234490, kManualImgLoad = 0x2335d0,
                           kManualImgEnter = 0x233780, kGetNowManualPartTgaNum = 0x233520, kState = 0x14e080,
                           kGoNextPage = 0x14e170;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(int16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t lo(uint32_t base, uint32_t low)
        {
            return base + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(low)));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        // A global as the original reaches it: at loaded with its upper half first.
        uint32_t &wA(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kA; return word(call, lo(kA, low)); }
        uint32_t &wB(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kB; return word(call, lo(kB, low)); }
        int16_t &hA(const Call &call, uint32_t low)
        {
            call.ctx->r[1].ud[0] = kA;
            return *Ptr<int16_t>{call.ram, lo(kA, low)};
        }
        int16_t &hB(const Call &call, uint32_t low)
        {
            call.ctx->r[1].ud[0] = kB;
            return *Ptr<int16_t>{call.ram, lo(kB, low)};
        }
        void load128(const Call &call, int n, uint32_t a)
        {
            for (uint32_t i = 0; i < 4; ++i)
                call.ctx->r[n].uw[i] = word(call, a + i * 4);
        }
        void store128(const Call &call, uint32_t a, int n)
        {
            for (uint32_t i = 0; i < 4; ++i)
                word(call, a + i * 4) = call.ctx->r[n].uw[i];
        }
        // The manual message object (gp), into register n.
        void mes(const Call &call, int n) { call.ctx->r[n].ud[0] = sx(world().manualMes); }
        // a0 the pad, as the original makes it (v0 its upper half first).
        void pad(const Call &call, uint32_t buttons)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = buttons;
        }
        void mes2(const Call &call)
        {
            call.ctx->r[2].ud[0] = kA;
            call.ctx->r[4].ud[0] = sx(kMes2);
        }
        // v0 = part * 1000 (as shifts, adds and a subtraction), the message number base.
        void thousand(const Call &call)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = sx(wB(call, kPart));
            r[2].ud[0] = sx(((((r[3].uw[0] << 5) - r[3].uw[0]) << 2) + r[3].uw[0]) << 3);
        }
        // The second object's 10 window entries (0x1DA51F0) cleared to -1, a1 the index.
        bool clearWindows(const Call &call, uint32_t head, bool resumed)
        {
            auto &r = call.ctx->r;
            if (!resumed)
                r[5] = r[0];
            for (;;)
            {
                if (!resumed)
                {
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        return false;
                    if (call.checkpoint(32, head))
                        return true;
                }
                resumed = false;
                r[4].ud[0] = sx(0xffffffff);
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = kA;
                r[2].ud[0] = sx(0x1da51f0u + r[3].uw[0]);
                DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 1);
            }
        }
    }

    // void DrawManualMsg(): with the manual loaded, its frame (0x22D0E0) and its message (at 0x86, 0x46; its alpha
    // 0x80, or 0x50 on the contents, cursor -1) stepped and drawn; then the second window's message: the part's
    // title (1000 * part + 1000, at 0x86, 0xEE) on the contents, the page's text (1000 * part + 1100 + 10 * (page
    // + 1) + image, at 0x78, 0x158) in step 4, made when it changed, hidden for none.
    DC_ROUTINE(0x233be0, "DrawManualMsg__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x233c0c: goto framed;
        case 0x233c68: goto stepped;
        case 0x233c74: goto second;
        case 0x233d88: goto made;
        case 0x233da8: goto stepped2;
        case 0x233db8: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sh(hB(call, kLoaded));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(wA(call, 0x525c));
        if (call.callGuest(8, kMenuWindow, 0x233c0c))
            return;
    framed:
        r[3].ud[0] = 0x86;
        mes(call, 2);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x46;
        mes(call, 2);
        DC_FIELD(ClsMes, y, call.ram, r[2].uw[0]) = r[3].uw[0];
        mes(call, 4);
        r[3].ud[0] = sh(hB(call, kCursor));
        if (sd(r[3].ud[0]) < 0)
        {
            r[2].ud[0] = r[3].ud[0] != sx(0xffffffff) ? 0x80 : 0x50;
            word(call, r[4].uw[0] + 0x16d4) = r[2].uw[0];
            mes(call, 4);
            if (call.callGuest(8, kStep_, 0x233c68))
                return;
        stepped:
            mes(call, 4);
            if (call.callGuest(8, kDraw, 0x233c74))
                return;
        }
    second:
        r[16] = r[0];
        r[3].ud[0] = sh(hB(call, kCursor));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            wA(call, 0x3b64) = r[2].uw[0];
            thousand(call);
            r[16].ud[0] = sx(r[2].uw[0] + 0x3e8);
            r[2].ud[0] = 1;
            wA(call, 0x3ba8) = 1;
            r[2].ud[0] = 0x86;
            wA(call, 0x3b10) = 0x86;
            r[2].ud[0] = 0xee;
            wA(call, 0x3b14) = 0xee;
        }
        r[3].ud[0] = sh(hB(call, kStep));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
            wA(call, 0x3ba8) = 1;
            r[2].ud[0] = 8;
            wA(call, 0x3b64) = 8;
            thousand(call);
            r[4].ud[0] = sx(r[2].uw[0] + 0x44c);
            r[2].ud[0] = sx(wB(call, kPage));
            r[3].ud[0] = sx(r[2].uw[0] + 1);
            r[3].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 1));
            r[2].ud[0] = sh(hB(call, kImage));
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = 0x78;
            wA(call, 0x3b10) = 0x78;
            r[2].ud[0] = 0x158;
            wA(call, 0x3b14) = 0x158;
        }
        r[2].ud[0] = sx(wA(call, 0x51cc));
        if (r[2].ud[0] != r[16].ud[0])
        {
            mes2(call);
            r[5] = r[16];
            if (call.callGuest(8, kMakeMesWin, 0x233d88))
                return;
        }
    made:
        if (sd(r[16].ud[0]) <= 0)
            wA(call, 0x3ba8) = 0;
        mes2(call);
        if (call.callGuest(8, kStep_, 0x233da8))
            return;
    stepped2:
        mes2(call);
        if (call.callGuest(8, kDraw, 0x233db8))
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x233be0, 0x233c0c, 0x233c68, 0x233c74, 0x233d88, 0x233da8, 0x233db8);

    // void InitMenuManual(int *textures, int buffer): the menu buffer placed (aligned), the manual's file read
    // (0x29F330, in the background), its three textures kept, its state cleared (cursor -2), its message object set
    // (0x1DA9080: alpha 0, 16 x 16 characters) and the menu's texts and height kept.
    DC_ROUTINE(0x233dd0, "InitMenuManual__FPiP1", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x233dfc: goto aligned;
        case 0x233e14: goto started;
        case 0x233e28: goto loading;
        case 0x233e30: goto read;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        wB(call, kBuffer) = r[5].uw[0];
        r[4].ud[0] = sx(wB(call, kBuffer));
        if (call.callGuest(8, kMenuCalcBufAlignment, 0x233dfc))
            return;
    aligned:
        wB(call, kBuffer) = r[2].uw[0];
        r[16].ud[0] = sx(wB(call, kBuffer));
        if (call.callGuest(8, kStartReadBG, 0x233e14))
            return;
    started:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29f330);
        r[5] = r[16];
        if (call.callGuest(8, kLoadFileBGMenuData, 0x233e28))
            return;
    loading:
        if (call.callGuest(8, kReadBG, 0x233e30))
            return;
    read:
        hB(call, kLoaded) = 0;
        hB(call, kWaiting) = 0;
        r[3].ud[0] = sh(*Ptr<int16_t>{call.ram, r[17].uw[0]});
        hB(call, kTex0) = static_cast<int16_t>(r[3].uw[0]);
        r[3].ud[0] = sh(*Ptr<int16_t>{call.ram, r[17].uw[0] + 4});
        hB(call, kTex1) = static_cast<int16_t>(r[3].uw[0]);
        r[3].ud[0] = sh(*Ptr<int16_t>{call.ram, r[17].uw[0] + 8});
        hB(call, kTex2) = static_cast<int16_t>(r[3].uw[0]);
        hB(call, kStep) = 0;
        wB(call, kPart) = 0;
        r[3].ud[0] = sx(0xfffffffe);
        hB(call, kCursor) = -2;
        wB(call, kPage) = 0;
        wB(call, kTimer) = 0;
        r[3].ud[0] = kB;
        r[3].ud[0] = sx(kMes);
        world().manualMes = r[3].uw[0];
        mes(call, 3);
        DC_FIELD(ClsMes, alpha, call.ram, r[3].uw[0]) = 0;
        r[4].ud[0] = 0x10;
        mes(call, 3);
        DC_FIELD(ClsMes, word2C, call.ram, r[3].uw[0]) = 0x10;
        mes(call, 3);
        DC_FIELD(ClsMes, word30, call.ram, r[3].uw[0]) = 0x10;
        r[3].ud[0] = sx(wA(call, 0x52b0));
        wB(call, kText) = r[3].uw[0];
        r[3].ud[0] = sx(wA(call, 0x2330));
        wB(call, kText2) = r[3].uw[0];
        r[3].ud[0] = sh(hA(call, 0x3b18));
        hB(call, kSavedHeight) = static_cast<int16_t>(r[3].uw[0]);
        call.close(0x30, saves);
    }
    DC_RESUMES(0x233dd0, 0x233dfc, 0x233e14, 0x233e28, 0x233e30);

    // int SetManualMsgBuffer(): once the manual's file is read, its texture block (the first texture's, from the
    // file's pack) loaded, the menu buffer placed after the file, the manual's message object reset (windows, its
    // font, the "manual" text from the pack, message 100) and the second object's too (its buffer, the menu's
    // height); the manual then loaded. Whether it is.
    DC_ROUTINE(0x233f00, "SetManualMsgBuffer__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto sp = [&] { return call.sp(); };
        switch (call.from)
        {
        case 0x233f28: goto synced;
        case 0x233f3c: goto file;
        case 0x233f50: goto copy;
        case 0x233fb0: goto packed;
        case 0x233fcc: goto deleted;
        case 0x233fdc: goto blockSynced;
        case 0x233ff4: goto loaded;
        case 0x234068: goto tabled;
        case 0x234098: goto windows1;
        case 0x2340c4: goto lines1;
        case 0x234118: goto pairs1;
        case 0x23414c: goto preset1;
        case 0x234154: goto language;
        case 0x234164: goto font;
        case 0x2341a0: goto windows2;
        case 0x2341dc: goto text;
        case 0x2341f0: goto buffered;
        case 0x234218: goto made;
        case 0x2342a4: goto tabled2;
        case 0x2342f0: goto windows3;
        case 0x234324: goto lines2;
        case 0x2343a4: goto pairs2;
        case 0x2343f0: goto preset2;
        case 0x23440c: goto buffered2;
        case 0x234434: goto windows4;
        default: break;
        }
        call.open(0x80, saves);
        r[2].ud[0] = sh(hB(call, kLoaded));
        if (r[2].ud[0] != 0)
            goto out;
        if (call.callGuest(8, kReadBGSync, 0x233f28))
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto out;
        r[4] = r[0];
        if (call.callGuest(8, kGetReadBGFile, 0x233f3c))
            return;
    file:
        // The texture block's description (0x2957A0, 2 quads and a word) to sp + 0x30.
        r[16] = r[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2957a0);
        r[4].ud[0] = sx(sp() + 0x30);
        r[3].ud[0] = 2;
        for (;;)
        {
        copy:
            load128(call, 2, r[5].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            store128(call, r[4].uw[0], 2);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x233f50))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = sh(hB(call, kTex0));
        word(call, sp() + 0x34) = r[2].uw[0];
        word(call, sp() + 0x40) = r[2].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x2957d0);
        r[5].ud[0] = sx(sp() + 0x60);
        load128(call, 3, r[2].uw[0]);
        load128(call, 2, r[2].uw[0] + 0x10);
        store128(call, r[5].uw[0], 3);
        store128(call, r[5].uw[0] + 0x10, 2);
        r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
        r[6] = r[0];
        if (call.callGuest(8, kGetPackFile, 0x233fb0))
            return;
    packed:
        word(call, sp() + 0x3c) = r[2].uw[0];
        r[5].ud[0] = sh(hB(call, kTex0));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, kDeleteTextureBlock, 0x233fcc))
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, kTextureBlockSync, 0x233fdc))
            return;
    blockSynced:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(sp() + 0x30);
        if (call.callGuest(8, kLoadTextureBlockEX, 0x233ff4))
            return;
    loaded:
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ReadBGRequest, size, call.ram, r[16].uw[0])) >> 4) << 4);
        r[2].ud[0] = sx((DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]) + r[3].uw[0]) + 0x10);
        wB(call, kBuffer) = r[2].uw[0];
        mes(call, 17);
        {
            const uint32_t m = r[17].uw[0];
            r[2].ud[0] = 0x46;
            DC_FIELD(ClsMes, cols, call.ram, m) = 0x46;
            r[2].ud[0] = 0xa;
            DC_FIELD(ClsMes, rows, call.ram, m) = 0xa;
            DC_FIELD(ClsMes, lineCount, call.ram, m) = 0;
            DC_FIELD(ClsMes, textWidthPx, call.ram, m) = 0;
            DC_FIELD(ClsMes, textHeightPx, call.ram, m) = 0;
            DC_FIELD(ClsMes, fade, call.ram, m) = 0;
            r[2].ud[0] = 1;
            DC_FIELD(ClsMes, fadeIn, call.ram, m) = 1;
            f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, m);
            DC_FIELD(ClsMes, textSpeed, call.ram, m) = f[0];
            DC_FIELD(ClsMes, pageEnd, call.ram, m) = 0;
            DC_FIELD(ClsMes, shownChars, call.ram, m) = 0;
            DC_FIELD(ClsMes, entriesDone, call.ram, m) = 0;
            DC_FIELD(ClsMes, pageStart, call.ram, m) = 0;
            DC_FIELD(ClsMes, pageLast, call.ram, m) = 0;
        }
        r[4] = r[17];
        if (call.callGuest(8, kInitMesWinTbl, 0x234068))
            return;
    tabled:
        DC_FIELD(ClsMes, clutDefault, call.ram, r[17].uw[0]) = DC_FIELD(ClsMes, clutNow, call.ram, r[17].uw[0]);
        DC_FIELD(ClsMes, waitFrames, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(ClsMes, pageFrames, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(ClsMes, mesId, call.ram, r[17].uw[0]) = 0xffffffff;
        r[2].ud[0] = 0x80;
        DC_FIELD(ClsMes, alpha, call.ram, r[17].uw[0]) = 0x80;
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x234098))
                return;
        windows1:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[17].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        r[3] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x2340c4))
                return;
        lines1:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[17].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0] + 0x1708) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        }
        DC_FIELD(ClsMes, number, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(ClsMes, numberSigned, call.ram, r[17].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(ClsMes, numberZero, call.ram, r[17].uw[0]) = 1;
        DC_FIELD(ClsMes, numberNarrow, call.ram, r[17].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(ClsMes, extraW, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, extraH, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, cursorLine, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, cursorY, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(ClsMes, cursorOnly, call.ram, r[17].uw[0]) = 0;
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x234118))
                return;
        pairs1:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 3) + r[17].uw[0]);
            DC_MEMBER(ClsMes, lines[0].x, call.ram, r[2].uw[0] + 0x1750) = r[3].uw[0];
            DC_MEMBER(ClsMes, lines[0].y, call.ram, r[2].uw[0] + 0x1754) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        mes(call, 4);
        r[5].ud[0] = 4;
        if (call.callGuest(8, kPreset, 0x23414c))
            return;
    preset1:
        if (call.callGuest(8, kGetMenuLangFlag, 0x234154))
            return;
    language:
        r[4] = r[2];
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetMenuCommonFontW, 0x234164))
            return;
    font:
        mes(call, 3);
        DC_FIELD(ClsMes, cellW, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[3].ud[0] = 0x16;
        mes(call, 2);
        DC_FIELD(ClsMes, cellH, call.ram, r[2].uw[0]) = 0x16;
        r[3].ud[0] = 0x1a;
        mes(call, 2);
        DC_FIELD(ClsMes, fontTexture, call.ram, r[2].uw[0]) = 0x1a;
        r[3].ud[0] = sx(wA(call, 0x2340));
        mes(call, 2);
        DC_FIELD(ClsMes, glyphBuf, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x2341a0))
                return;
        windows2:
            mes(call, 5);
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[5].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29f348);
        r[6] = r[0];
        if (call.callGuest(8, kGetPackFile, 0x2341dc))
            return;
    text:
        r[16] = r[2];
        mes(call, 4);
        r[5] = r[16];
        if (call.callGuest(8, kSetBuff, 0x2341f0))
            return;
    buffered:
        r[3].ud[0] = sx(0xffffffff);
        mes(call, 2);
        DC_FIELD(ClsMes, mesId, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 1;
        mes(call, 2);
        DC_FIELD(ClsMes, fitToText, call.ram, r[2].uw[0]) = 1;
        mes(call, 4);
        r[5].ud[0] = 0x64;
        if (call.callGuest(8, kMakeMesWin, 0x234218))
            return;
    made:
        r[2].ud[0] = 0x46;
        wA(call, 0x3b28) = 0x46;
        r[2].ud[0] = 0xa;
        wA(call, 0x3b2c) = 0xa;
        wA(call, 0x3b30) = 0;
        wA(call, 0x3b34) = 0;
        wA(call, 0x3b38) = 0;
        wA(call, 0x3ba0) = 0;
        r[2].ud[0] = 1;
        wA(call, 0x3ba4) = 1;
        f[0] = wA(call, 0x3bb8);
        wA(call, 0x3bb4) = f[0];
        wA(call, 0x3bbc) = 0;
        wA(call, 0x3bc4) = 0;
        wA(call, 0x3bc8) = 0;
        wA(call, 0x3bcc) = 0;
        wA(call, 0x3bd0) = 0;
        mes2(call);
        if (call.callGuest(8, kInitMesWinTbl, 0x2342a4))
            return;
    tabled2:
        r[2].ud[0] = sx(wA(call, 0x51b8));
        wA(call, 0x51bc) = r[2].uw[0];
        wA(call, 0x51c0) = 0;
        wA(call, 0x51c4) = 0;
        wA(call, 0x51c8) = 0;
        wA(call, 0x51cc) = 0xffffffffu;
        r[2].ud[0] = 0x80;
        wA(call, 0x51e4) = 0x80;
        if (clearWindows(call, 0x2342f0, false))
            return;
        goto lines2Start;
    windows3:
        if (clearWindows(call, 0x2342f0, true))
            return;
    lines2Start:
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x234324))
                return;
        lines2:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = kA;
            r[2].ud[0] = sx(0x1da5218u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        wA(call, 0x5238) = 0;
        wA(call, 0x523c) = 0;
        r[2].ud[0] = 1;
        wA(call, 0x5240) = 1;
        wA(call, 0x5244) = 0;
        r[2].ud[0] = sx(0xffffffff);
        wA(call, 0x5248) = r[2].uw[0];
        wA(call, 0x524c) = r[2].uw[0];
        wA(call, 0x5250) = r[2].uw[0];
        wA(call, 0x5254) = 0;
        wA(call, 0x5258) = 0;
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x2343a4))
                return;
        pairs2:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = kA;
            r[2].ud[0] = sx(0x1da5260u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = kA;
            r[2].ud[0] = sx(0x1da5264u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        mes2(call);
        r[5].ud[0] = 4;
        if (call.callGuest(8, kPreset, 0x2343f0))
            return;
    preset2:
        wA(call, 0x51dc) = 0;
        mes2(call);
        r[5] = r[16];
        if (call.callGuest(8, kSetBuff, 0x23440c))
            return;
    buffered2:
        r[2].ud[0] = 3;
        wA(call, 0x3b24) = 3;
        mes(call, 2);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 8));
        wA(call, 0x3b18) = r[2].uw[0];
        if (clearWindows(call, 0x234434, false))
            return;
        goto cleared;
    windows4:
        if (clearWindows(call, 0x234434, true))
            return;
    cleared:
        r[2].ud[0] = 1;
        hB(call, kLoaded) = 1;
    out:
        r[2].ud[0] = sh(hB(call, kLoaded));
        call.close(0x80, saves);
    }
    DC_RESUMES(0x233f00, 0x233f28, 0x233f3c, 0x233f50, 0x233fb0, 0x233fcc, 0x233fdc, 0x233ff4, 0x234068, 0x234098,
        0x2340c4, 0x234118, 0x23414c, 0x234154, 0x234164, 0x2341a0, 0x2341dc, 0x2341f0, 0x234218, 0x2342a4, 0x2342f0,
        0x234324, 0x2343a4, 0x2343f0, 0x23440c, 0x234434);

    // void ExitManualMenu(): the manual's three textures deleted, the second object's window closed and the
    // manual's message hidden.
    DC_ROUTINE(0x234490, "ExitManualMenu__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x2344d8)
            goto deleted;
        call.open(0x20, saves);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x2957f0);
        r[4].ud[0] = sx(call.sp() + 0x10);
        load128(call, 2, r[2].uw[0]);
        store128(call, r[4].uw[0], 2);
        r[2].ud[0] = sh(hB(call, kTex0));
        DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x10) = r[2].uw[0];
        r[2].ud[0] = sh(hB(call, kTex1));
        DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x14) = r[2].uw[0];
        r[2].ud[0] = sh(hB(call, kTex2));
        DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x18) = r[2].uw[0];
        if (call.callGuest(8, kMenuTextureDelete, 0x2344d8))
            return;
    deleted:
        r[3].ud[0] = 1;
        wA(call, 0x51dc) = 1;
        r[3].ud[0] = sx(0xffffffff);
        wA(call, 0x5250) = r[3].uw[0];
        wA(call, 0x3ba8) = 0;
        mes(call, 4);
        DC_FIELD(ClsMes, cursorLine, call.ram, r[4].uw[0]) = r[3].uw[0];
        mes(call, 3);
        DC_FIELD(ClsMes, fitToText, call.ram, r[3].uw[0]) = 0;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x234490, 0x2344d8);

    // int MenuManualKey(): the background reads served, then by step (a jump table at 0x29F360): 0, the message
    // buffer set (then step 2); 1, the exit after 32 frames (1 returned); 2, the contents: the cursor (-2 on the
    // parts, 0..3; -1 on the pages, 0..the part's count from 0x295800) moved by up/down (0x1000/0x4000), o (0x40)
    // in (to the pages, or into the page: its images loaded, step 3), x (0x20) out (to the parts, or step 1 with
    // the menu's texts back); 3, the images entered, step 5 after 32 frames once read; 5, step 4 after 32 frames;
    // 4, the page: o/x/d-pad (0x204A) the next message page or image (past the last, back to the contents), with
    // the image counts of three pages corrected; 0x8085 the previous; 0x20 back to the contents. 0, or 1 when the
    // manual is left.
    DC_ROUTINE(0x234530, "MenuManualKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x234550: goto served;
        case 0x23458c: goto buffered;
        case 0x2345d8: goto exited;
        case 0x234664: goto up;
        case 0x234698: goto down;
        case 0x2346b8: goto moved;
        case 0x234684: goto upPlayed;
        case 0x234750: goto ok;
        case 0x234794: goto entered;
        case 0x2347c8: goto out;
        case 0x2347e4: goto back;
        case 0x234818: goto preset1;
        case 0x234830: goto buffered1;
        case 0x23483c: goto windows;
        case 0x234878: goto preset2;
        case 0x23489c: goto buffered2;
        case 0x2348ac: goto backPlayed;
        case 0x2348dc: goto out;
        case 0x23490c: goto next;
        case 0x234924: goto state1;
        case 0x234940: goto pagePlayed;
        case 0x234958: goto state2;
        case 0x23496c: goto counted;
        case 0x234a7c: goto out;
        case 0x234a98: goto previous;
        case 0x234ba0: goto out;
        case 0x234bbc: goto leave;
        case 0x234be4: goto out;
        case 0x234c1c: goto imagesEntered;
        default: break;
        }
        call.open(0x60, saves);
        if (call.callGuest(8, kReadBG, 0x234550))
            return;
    served:
        r[16] = r[0];
        r[4].ud[0] = sh(hB(call, kStep));
        r[1].ud[0] = r[4].ud[0] < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29f360);
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            switch (target)
            {
            case 0x234584: goto setBuffer;
            case 0x2345a8: goto exiting;
            case 0x2345e4: goto contents;
            case 0x234bec: goto images;
            case 0x2348e4: goto pages;
            case 0x234c5c: goto leaving;
            default: goto out; // the table is the ELF's own (.rodata): these six
            }
        }

    setBuffer:
        if (call.callGuest(8, kSetManualMsgBuffer, 0x23458c))
            return;
    buffered:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = 2;
        hB(call, kStep) = 2;
        goto out;

    exiting:
        r[2].ud[0] = sx(wB(call, kTimer));
        wB(call, kTimer) = r[2].uw[0] + 1;
        r[2].ud[0] = sx(wB(call, kTimer));
        r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        if (call.callGuest(8, kExitManualMenu, 0x2345d8))
            return;
    exited:
        r[16].ud[0] = 1;
        goto out;

    contents:
        // The cursor (s3) and its range (s1..s2): the part (0..3) or the page (0..the part's count).
        r[3].ud[0] = sh(hB(call, kCursor));
        r[2].ud[0] = sx(0xfffffffe);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[17] = r[0];
            r[18].ud[0] = 3;
            r[2].ud[0] = kB;
            r[19].ud[0] = sx(lo(kB, kPart));
        }
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x295800);
            r[3].ud[0] = sx(call.sp() + 0x50);
            load128(call, 2, r[2].uw[0]);
            store128(call, r[3].uw[0], 2);
            r[17] = r[0];
            r[2].ud[0] = sx(wB(call, kPart));
            r[18].ud[0] = sx(DC_ELEMENT(MenuManualKeyFrame, partLimits, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0x50));
            r[2].ud[0] = kB;
            r[19].ud[0] = sx(lo(kB, kPage));
        }
        if (r[19].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xfffffffe);
            hB(call, kCursor) = -2;
            wB(call, kPage) = 0;
        }
        else
        {
            pad(call, 0x1000);
            if (call.callGuest(8, kPadPushed, 0x234664))
                return;
        up:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, r[19].uw[0]) - 1);
                word(call, r[19].uw[0]) = r[2].uw[0];
                r[4] = r[0];
                if (call.callGuest(8, kSePlay, 0x234684))
                    return;
            }
        upPlayed:
            pad(call, 0x4000);
            if (call.callGuest(8, kPadPushed, 0x234698))
                return;
        down:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, r[19].uw[0]) + 1);
                word(call, r[19].uw[0]) = r[2].uw[0];
                r[4] = r[0];
                if (call.callGuest(8, kSePlay, 0x2346b8))
                    return;
            }
        moved:
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                word(call, r[19].uw[0]) = r[18].uw[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                word(call, r[19].uw[0]) = r[17].uw[0];
            r[3].ud[0] = sh(hB(call, kCursor));
            r[2].ud[0] = sx(0xfffffffe);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                mes(call, 3);
                DC_FIELD(ClsMes, cursorLine, call.ram, r[3].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(0xffffffff);
                wA(call, 0x5250) = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                wA(call, 0x5250) = r[2].uw[0];
            }
        }
        pad(call, 0x40);
        if (call.callGuest(8, kPadPushed, 0x234750))
            return;
    ok:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sh(hB(call, kCursor));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                hB(call, kCursor) = static_cast<int16_t>(r[3].uw[0] + 1);
                r[2].ud[0] = 3;
                hB(call, kStep) = 3;
                hB(call, kImage) = 0;
                if (call.callGuest(8, kManualImgLoad, 0x234794))
                    return;
            }
            else
            {
                r[2].ud[0] = sx(0xfffffffe);
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 1);
                    hB(call, kCursor) = static_cast<int16_t>(r[2].uw[0]);
                    wA(call, 0x5250) = 0;
                }
            }
        entered:
            r[4].ud[0] = 1;
            if (call.callGuest(8, kSePlay, 0x2347c8))
                return;
            goto out;
        }
        pad(call, 0x20);
        if (call.callGuest(8, kPadPushed, 0x2347e4))
            return;
    back:
        if (r[2].ud[0] == 0)
            goto out;
        r[3].ud[0] = sh(hB(call, kCursor));
        r[1].ud[0] = sd(r[3].ud[0]) < -1 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = 1;
            hB(call, kStep) = 1;
            mes(call, 4);
            if (call.callGuest(8, kPreset, 0x234818))
                return;
        preset1:
            mes2(call);
            r[5].ud[0] = sx(wB(call, kText));
            if (call.callGuest(8, kSetBuff, 0x234830))
                return;
        buffered1:
            r[5] = r[0];
            for (;;)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x23483c))
                    return;
            windows:
                r[4].ud[0] = sx(0xffffffff);
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = kA;
                r[2].ud[0] = sx(0x1da51f0u + r[3].uw[0]);
                DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 1);
            }
            mes2(call);
            r[5].ud[0] = 4;
            if (call.callGuest(8, kPreset, 0x234878))
                return;
        preset2:
            r[2].ud[0] = sh(hB(call, kSavedHeight));
            wA(call, 0x3b18) = r[2].uw[0];
            mes(call, 4);
            r[5].ud[0] = sx(wB(call, kText2));
            if (call.callGuest(8, kSetBuff, 0x23489c))
                return;
        buffered2:
            mes(call, 4);
            r[5].ud[0] = 1;
            if (call.callGuest(8, kPreset, 0x2348ac))
                return;
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(r[3].uw[0] - 1);
                hB(call, kCursor) = static_cast<int16_t>(r[2].uw[0]);
                word(call, r[19].uw[0]) = 0;
            }
        }
    backPlayed:
        r[4].ud[0] = 2;
        if (call.callGuest(8, kSePlay, 0x2348dc))
            return;
        goto out;

    pages:
        r[2].ud[0] = sx(0xffffffff);
        wA(call, 0x5250) = r[2].uw[0];
        mes(call, 3);
        DC_FIELD(ClsMes, cursorLine, call.ram, r[3].uw[0]) = r[2].uw[0];
        pad(call, 0x204a);
        if (call.callGuest(8, kPadPushed, 0x23490c))
            return;
    next:
        if (r[2].ud[0] != 0)
        {
            mes2(call);
            if (call.callGuest(8, kState, 0x234924))
                return;
        state1:
            r[3].ud[0] = 5;
            if (r[2].ud[0] == r[3].ud[0])
            {
                mes2(call);
                if (call.callGuest(8, kGoNextPage, 0x234940))
                    return;
            }
            else
            {
                mes2(call);
                if (call.callGuest(8, kState, 0x234958))
                    return;
            state2:
                r[3].ud[0] = 3;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    if (call.callGuest(8, kGetNowManualPartTgaNum, 0x23496c))
                        return;
                counted:
                    r[3].ud[0] = sh(hB(call, kImageCount));
                    hB(call, kImageCount) = static_cast<int16_t>(r[3].uw[0] + 1);
                    r[3].ud[0] = sh(hB(call, kImage));
                    r[3].ud[0] = sx(r[3].uw[0] + 1);
                    hB(call, kImage) = static_cast<int16_t>(r[3].uw[0]);
                    r[5].ud[0] = sx(wB(call, kPart));
                    {
                        // The pages whose image count is one less (part 0 page 4 image 1, part 1 page 1 image 5, part 2
                        // page 3 image 1), as the original tests them.
                        bool fewer = false;
                        if (r[5].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(wB(call, kPage));
                            r[3].ud[0] = 4;
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = sh(hB(call, kImage));
                                r[3].ud[0] = 1;
                                fewer = r[4].ud[0] == r[3].ud[0];
                            }
                        }
                        if (!fewer)
                        {
                            r[4].ud[0] = 1;
                            if (r[5].ud[0] == r[4].ud[0])
                            {
                                r[3].ud[0] = sx(wB(call, kPage));
                                if (r[3].ud[0] == r[4].ud[0])
                                {
                                    r[4].ud[0] = sh(hB(call, kImage));
                                    r[3].ud[0] = 5;
                                    fewer = r[4].ud[0] == r[3].ud[0];
                                }
                            }
                        }
                        if (!fewer)
                        {
                            r[3].ud[0] = 2;
                            if (r[5].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = sx(wB(call, kPage));
                                r[3].ud[0] = 3;
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    r[4].ud[0] = sh(hB(call, kImage));
                                    r[3].ud[0] = 1;
                                    fewer = r[4].ud[0] == r[3].ud[0];
                                }
                            }
                        }
                        if (fewer)
                        {
                            r[3].ud[0] = sh(hB(call, kImageCount));
                            r[3].ud[0] = sx(r[3].uw[0] - 1);
                            hB(call, kImageCount) = static_cast<int16_t>(r[3].uw[0]);
                        }
                    }
                    r[3].ud[0] = sh(hB(call, kImageCount));
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 2;
                        hB(call, kStep) = 2;
                        r[2].ud[0] = sx(0xffffffff);
                        hB(call, kCursor) = -1;
                    }
                }
            }
        pagePlayed:
            r[4].ud[0] = 1;
            if (call.callGuest(8, kSePlay, 0x234a7c))
                return;
            goto out;
        }
        pad(call, 0x8085);
        if (call.callGuest(8, kPadPushed, 0x234a98))
            return;
    previous:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(wB(call, kPart));
            {
                bool fewer = false;
                if (r[4].ud[0] == 0)
                {
                    r[3].ud[0] = sx(wB(call, kPage));
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = sh(hB(call, kImage));
                        r[2].ud[0] = 1;
                        fewer = r[3].ud[0] == r[2].ud[0];
                    }
                }
                if (!fewer)
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = sx(wB(call, kPage));
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = sh(hB(call, kImage));
                            r[2].ud[0] = 5;
                            fewer = r[3].ud[0] == r[2].ud[0];
                        }
                    }
                }
                if (!fewer)
                {
                    r[2].ud[0] = 2;
                    if (r[4].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = sx(wB(call, kPage));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[3].ud[0] = sh(hB(call, kImage));
                            r[2].ud[0] = 1;
                            fewer = r[3].ud[0] == r[2].ud[0];
                        }
                    }
                }
                if (fewer)
                {
                    r[2].ud[0] = sh(hB(call, kImage));
                    r[2].ud[0] = sx(r[2].uw[0] - 1);
                    hB(call, kImage) = static_cast<int16_t>(r[2].uw[0]);
                }
                else
                {
                    r[2].ud[0] = sh(hB(call, kImageCount));
                    r[1].ud[0] = 0 < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sh(hB(call, kImage));
                        hB(call, kImage) = static_cast<int16_t>(r[2].uw[0] - 1);
                        r[2].ud[0] = sh(hB(call, kImageCount));
                        r[2].ud[0] = sx(r[2].uw[0] - 1);
                        hB(call, kImageCount) = static_cast<int16_t>(r[2].uw[0]);
                    }
                }
            }
            r[4].ud[0] = 2;
            if (call.callGuest(8, kSePlay, 0x234ba0))
                return;
            goto out;
        }
        pad(call, 0x20);
        if (call.callGuest(8, kPadPushed, 0x234bbc))
            return;
    leave:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(0xffffffff);
        hB(call, kCursor) = -1;
        r[4].ud[0] = 2;
        hB(call, kStep) = 2;
        if (call.callGuest(8, kSePlay, 0x234be4))
            return;
        goto out;

    images:
        r[2].ud[0] = sx(0xffffffff);
        wA(call, 0x5250) = r[2].uw[0];
        mes(call, 3);
        DC_FIELD(ClsMes, cursorLine, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(wB(call, kTimer));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        wB(call, kTimer) = r[2].uw[0];
        if (call.callGuest(8, kManualImgEnter, 0x234c1c))
            return;
    imagesEntered:
        r[2].ud[0] = sh(hB(call, kWaiting));
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(wB(call, kTimer));
        r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        r[2].ud[0] = 5;
        hB(call, kStep) = 5;
        wB(call, kTimer) = 0;
        goto out;

    leaving:
        r[2].ud[0] = sx(0xffffffff);
        wA(call, 0x5250) = r[2].uw[0];
        mes(call, 3);
        DC_FIELD(ClsMes, cursorLine, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(wB(call, kTimer));
        wB(call, kTimer) = r[2].uw[0] + 1;
        r[2].ud[0] = sx(wB(call, kTimer));
        r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        r[2].ud[0] = 4;
        hB(call, kStep) = 4;
    out:
        r[2] = r[16];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x234530, 0x234550, 0x23458c, 0x2345d8, 0x234664, 0x234684, 0x234698, 0x2346b8, 0x234750, 0x234794,
        0x2347c8, 0x2347e4, 0x234818, 0x234830, 0x23483c, 0x234878, 0x23489c, 0x2348ac, 0x2348dc, 0x23490c, 0x234924,
        0x234940, 0x234958, 0x23496c, 0x234a7c, 0x234a98, 0x234ba0, 0x234bbc, 0x234be4, 0x234c1c, 0x234584, 0x2345a8,
        0x2345e4, 0x234bec, 0x2348e4, 0x234c5c);

    // DrawPrevNextCursor(): it calls CTextureManager::GetTexture, GetNowManualPartTgaNum, DrawMenu2DSprite.
    DC_ROUTINE(0x233a90, "DrawPrevNextCursor__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x233acc: goto L233acc;
        case 0x233b10: goto L233b10;
        case 0x233b98: goto L233b98;
        case 0x233b20: goto L233b20;
        default: break;
        }
        call.open(0xa0, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f320;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x233acc)) // CTextureManager::GetTexture
            return;
    L233acc:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0x40;
            r[21].ud[0] = sx(call.sp() + 0x74);
            DC_MEMBER(IntRect, y, call.ram, r[21].uw[0]) = 0;
            r[2].ud[0] = 0x20;
            r[20].ud[0] = sx(call.sp() + 0x78);
            DC_MEMBER(IntRect, w, call.ram, r[20].uw[0]) = r[2].uw[0];
            r[19].ud[0] = sx(call.sp() + 0x7c);
            DC_MEMBER(IntRect, h, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(call.sp() + 0x98);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7630));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            if (call.callGuest(8, 0x233520, 0x233b10)) // GetNowManualPartTgaNum
                return;
        L233b10:
            r[17] = r[2];
            r[18] = {};
            goto L233ba8;
            for (;;)
            {
            L233b20:
                if (r[18].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).pictureIndex));
                    if (r[3].ud[0] == 0)
                        goto L233b98;
                }
                r[3].ud[0] = 1;
                if (r[18].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).pictureIndex));
                    r[3].ud[0] = sx(r[17].uw[0] - 0x1);
                    if (r[4].ud[0] == r[3].ud[0])
                        goto L233bb4;
                }
                r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[19].uw[0]));
                r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[20].uw[0]));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = DC_ELEMENT(DrawPrevNextCursorFrame, cursorXs, call.ram, ((r[18].uw[0] << 2) + call.sp()) + 0x98);
                r[2].ud[0] = 0x106;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[4].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x80);
                r[6].ud[0] = sx(call.sp() + 0x70);
                r[7].ud[0] = 0x80;
                if (call.callGuest(8, 0x22cf20, 0x233b98)) // DrawMenu2DSprite
                    return;
            L233b98:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                r[3].ud[0] = sx(DC_MEMBER(IntRect, y, call.ram, r[21].uw[0]) + 0x20);
                DC_MEMBER(IntRect, y, call.ram, r[21].uw[0]) = r[3].uw[0];
            L233ba8:
                r[3].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x233b20))
                    return;
            }
        }
    L233bb4:
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x233a90, 0x233acc, 0x233b10, 0x233b98, 0x233b20);

    // GetNowManualMenuMode(): a leaf (no calls).
    DC_ROUTINE(0x234520, "GetNowManualMenuMode__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).step));
        return;
    }

    // MenuManualDraw(): it calls MenuTextureReload, GetNowManualPartTgaNum, fptosi, abs, litodp, _dpfle,
    // MenuTextureClip, GetVif1Packet and others.
    DC_ROUTINE(0x234cd0, "MenuManualDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x234d2c: goto L234d2c;
        case 0x234d34: goto L234d34;
        case 0x234d80: goto L234d80;
        case 0x234da0: goto L234da0;
        case 0x234dac: goto L234dac;
        case 0x234db8: goto L234db8;
        case 0x234dcc: goto L234dcc;
        case 0x234e0c: goto L234e0c;
        case 0x234e40: goto L234e40;
        case 0x234ebc: goto L234ebc;
        case 0x234ee4: goto L234ee4;
        case 0x234ef8: goto L234ef8;
        case 0x234f30: goto L234f30;
        case 0x234f58: goto L234f58;
        case 0x234df0: goto L234df0;
        case 0x234f7c: goto L234f7c;
        case 0x234f84: goto L234f84;
        case 0x234fb0: goto L234fb0;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).step));
        r[3].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).imagesEntered));
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock1));
                    if (call.callGuest(8, 0x22d0e0, 0x234d2c)) // MenuTextureReload
                        return;
                L234d2c:
                    if (call.callGuest(8, 0x233520, 0x234d34)) // GetNowManualPartTgaNum
                        return;
                L234d34:
                    r[16] = r[2];
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).pictureIndex));
                    r[17].ud[0] = sx(0 - (((r[3].uw[0] << 2) + r[3].uw[0]) << 7));
                    r[1].ud[0] = 0x1db0000;
                    f[20] = bozo::ps2f::fromInt(r[17].uw[0] - manualMenu(call.ram).imageX);
                    r[2].ud[0] = 0x40800000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[20], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x234d80)) // fptosi
                        return;
                L234d80:
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(manualMenu(call.ram).imageX);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    manualMenu(call.ram).imageX = r[2].uw[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x234da0)) // fptosi
                        return;
                L234da0:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1001c8, 0x234dac)) // abs
                        return;
                L234dac:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1103f0, 0x234db8)) // litodp
                        return;
                L234db8:
                    r[3].ud[0] = 0x40080000;
                    r[5].ud[0] = r[3].ud[0] << 32;
                    r[4] = r[2];
                    if (call.callGuest(8, 0x100130, 0x234dcc)) // _dpfle
                        return;
                L234dcc:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        manualMenu(call.ram).imageX = r[17].uw[0];
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[17].ud[0] = sx(manualMenu(call.ram).imageX);
                    r[18] = {};
                    goto L234f60;
                L234df0:
                    r[2].ud[0] = 3;
                    if (r[18].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock2));
                        if (call.callGuest(8, 0x22d0e0, 0x234e0c)) // MenuTextureReload
                            return;
                    }
                L234e0c:
                    DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x84) = 0;
                    DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0x88) = r[17].uw[0];
                    r[1].ud[0] = sd(r[17].ud[0]) < 641 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[8].ud[0] = 0x280;
                        DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x8c) = r[8].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x88);
                        r[5].ud[0] = sx(call.sp() + 0x84);
                        r[6].ud[0] = sx(call.sp() + 0x8c);
                        r[7] = {};
                        if (call.callGuest(8, 0x22de80, 0x234e40)) // MenuTextureClip
                            return;
                    L234e40:
                        r[2].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x8c));
                        r[1].ud[0] = sd(r[2].ud[0]) < 641 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x280;
                            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x8c) = r[2].uw[0];
                        }
                        r[2].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x8c));
                        if (sd(r[2].ud[0]) < 0)
                        {
                            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x8c) = 0;
                        }
                        r[3].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x8c));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0x88);
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[3].uw[0];
                        r[2].ud[0] = 0x1c0;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x84));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[4].uw[0];
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
                        r[3].ud[0] = sx(r[18].uw[0] << 2);
                        r[2].ud[0] = 0x1db0000;
                        r[2].ud[0] = sx(0x1daa8b0u + r[3].uw[0]);
                        r[19].ud[0] = sx(DC_ELEMENT(ManualTextures, textures, call.ram, r[2].uw[0]));
                        if (r[19].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x12e280, 0x234ebc)) // GetVif1Packet
                                return;
                        L234ebc:
                            r[4] = r[2];
                            r[5] = r[19];
                            r[6].ud[0] = sx(call.sp() + 0x60);
                            r[7].ud[0] = sx(call.sp() + 0x70);
                            r[8].ud[0] = 0x64;
                            r[9] = r[8];
                            r[10] = r[8];
                            r[11].ud[0] = 0x80;
                            if (call.callGuest(8, 0x15c630, 0x234ee4)) // set2DSprite
                                return;
                        L234ee4:
                        }
                        else
                        {
                            r[4].ud[0] = sx(r[18].uw[0] - 0x1);
                            goto L234f04;
                        L234ef8:
                            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                            if (sd(r[4].ud[0]) > 0)
                            {
                            L234f04:
                                r[3].ud[0] = sx(r[4].uw[0] << 2);
                                r[2].ud[0] = 0x1db0000;
                                r[2].ud[0] = sx(0x1daa8b0u + r[3].uw[0]);
                                r[2].ud[0] = sx(DC_ELEMENT(ManualTextures, textures, call.ram, r[2].uw[0]));
                                if (r[2].ud[0] == 0)
                                {
                                    if (call.checkpoint(32, 0x234ef8))
                                        return;
                                    goto L234ef8;
                                }
                            }
                            if (sd(r[4].ud[0]) >= 0)
                            {
                                if (call.callGuest(8, 0x12e280, 0x234f30)) // GetVif1Packet
                                    return;
                            L234f30:
                                r[4] = r[2];
                                r[5] = r[19];
                                r[6].ud[0] = sx(call.sp() + 0x60);
                                r[7].ud[0] = sx(call.sp() + 0x70);
                                r[8].ud[0] = 0x50;
                                r[9] = r[8];
                                r[10] = r[8];
                                r[11].ud[0] = 0x80;
                                if (call.callGuest(8, 0x15c630, 0x234f58)) // set2DSprite
                                    return;
                            }
                        }
                    L234f58:
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                        r[17].ud[0] = sx(r[17].uw[0] + 0x280);
                    L234f60:
                        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x234df0))
                                return;
                            goto L234df0;
                        }
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock0));
                    if (call.callGuest(8, 0x22d0e0, 0x234f7c)) // MenuTextureReload
                        return;
                L234f7c:
                    if (call.callGuest(8, 0x233a90, 0x234f84)) // DrawPrevNextCursor
                        return;
                }
            }
        }
    L234f84:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).loaded));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).step));
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                if (call.callGuest(8, 0x233be0, 0x234fb0)) // DrawManualMsg
                    return;
            }
        }
    L234fb0:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x234cd0, 0x234d2c, 0x234d34, 0x234d80, 0x234da0, 0x234dac, 0x234db8, 0x234dcc, 0x234e0c, 0x234e40,
               0x234ebc, 0x234ee4, 0x234ef8, 0x234f30, 0x234f58, 0x234df0, 0x234f7c, 0x234f84, 0x234fb0);
}
