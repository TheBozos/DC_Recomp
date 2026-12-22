// The in-game manual (the main menu's "manual"): its set-up (InitMenuManual), its message buffer and windows
// (SetManualMsgBuffer), its keys (MenuManualKey), its drawing (DrawManualMsg) and its exit (ExitManualMenu). The
// pointer they keep to the manual's message object (a ClsMes, 0x1DA9080) left guest RAM for the native world
// (world.h: manualMes); these are its only readers and writers. The manual's own state (0x1DAA870.., halfwords and
// words below kB) and the second message object (0x1DA3B10) stay in guest memory.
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
            r[5] = r[0];
            for (;;)
            {
                {
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        return false;
                    if (call.checkpoint(32, head))
                        return true;
                }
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
    DC_FUNCTION(0x233be0, "DrawManualMsg__Fv", void, DrawManualMsg, ())
    {
        World &w = world();
        if (!*Pointer<int16_t>(0x1daa876))
            return;
        MenuTextureReload(*Pointer<uint32_t>(0x1da525c));
        *Pointer<uint32_t>(w.manualMes) = 134;
        Pointer<ClsMes>(w.manualMes)->y = 70;
        int manualMes = w.manualMes;
        int n = *Pointer<int16_t>(0x1daa87a);
        if (n < 0)
        {
            *Pointer<uint32_t>(manualMes + 5844) = n != -1 ? 128 : 80;
            ClsMes_Step(w.manualMes);
            ClsMes_DrawMesWin(w.manualMes);
        }
        int n2 = 0;
        if (*Pointer<int16_t>(0x1daa87a) == -1)
        {
            *Pointer<uint32_t>(0x1da3b64) = -1;
            int n3 = *Pointer<uint32_t>(0x1daa880);
            n2 = n3 * 1000 + 1000;
            *Pointer<uint32_t>(0x1da3ba8) = 1;
            *Pointer<uint32_t>(0x1da3b10) = 134;
            *Pointer<uint32_t>(0x1da3b14) = 238;
        }
        if (*Pointer<int16_t>(0x1daa87c) == 4)
        {
            *Pointer<uint32_t>(0x1da3ba8) = 1;
            *Pointer<uint32_t>(0x1da3b64) = 8;
            int n4 = *Pointer<uint32_t>(0x1daa880);
            int n5 = *Pointer<uint32_t>(0x1daa884) + 1;
            n2 = *Pointer<int16_t>(0x1daa894) + (n4 * 1000 + 1100 + n5 * 10);
            *Pointer<uint32_t>(0x1da3b10) = 120;
            *Pointer<uint32_t>(0x1da3b14) = 344;
        }
        if (*Pointer<uint32_t>(0x1da51cc) != n2)
            ClsMes_MakeMesWin(kMes2, n2);
        if (n2 <= 0)
            *Pointer<uint32_t>(0x1da3ba8) = 0;
        ClsMes_Step(kMes2);
        ClsMes_DrawMesWin(kMes2);
    }

    // void InitMenuManual(int *textures, int buffer): the menu buffer placed (aligned), the manual's file read
    // (0x29F330, in the background), its three textures kept, its state cleared (cursor -2), its message object set
    // (0x1DA9080: alpha 0, 16 x 16 characters) and the menu's texts and height kept.
    DC_FUNCTION(0x233dd0, "InitMenuManual__FPiP1", void, InitMenuManual, (int textures, int buffer))
    {
        World &w = world();
        *Pointer<uint32_t>(0x1daa8a0) = buffer;
        *Pointer<uint32_t>(0x1daa8a0) = MenuCalcBufAlignment(*Pointer<uint32_t>(0x1daa8a0));
        int n = *Pointer<uint32_t>(0x1daa8a0);
        StartReadBG();
        LoadFileBGMenuData(0x29f330, n);
        ReadBG();
        *Pointer<int16_t>(0x1daa876) = 0;
        *Pointer<int16_t>(0x1daa878) = 0;
        *Pointer<int16_t>(0x1daa870) = *Pointer<int16_t>(textures);
        *Pointer<int16_t>(0x1daa872) = *Pointer<int16_t>(textures + 4);
        *Pointer<int16_t>(0x1daa874) = *Pointer<int16_t>(textures + 8);
        *Pointer<int16_t>(0x1daa87c) = 0;
        *Pointer<uint32_t>(0x1daa880) = 0;
        *Pointer<int16_t>(0x1daa87a) = -2;
        *Pointer<uint32_t>(0x1daa884) = 0;
        *Pointer<uint32_t>(0x1daa888) = 0;
        w.manualMes = kMes;
        Pointer<ClsMes>(w.manualMes)->alpha = 0;
        Pointer<ClsMes>(w.manualMes)->word2C = 16;
        Pointer<ClsMes>(w.manualMes)->word30 = 16;
        *Pointer<uint32_t>(0x1daa898) = *Pointer<uint32_t>(0x1da52b0);
        *Pointer<uint32_t>(0x1daa89c) = *Pointer<uint32_t>(0x1da2330);
        *Pointer<int16_t>(0x1daa87e) = *Pointer<int16_t>(0x1da3b18);
    }

    // int SetManualMsgBuffer(): once the manual's file is read, its texture block (the first texture's, from the
    // file's pack) loaded, the menu buffer placed after the file, the manual's message object reset (windows, its
    // font, the "manual" text from the pack, message 100) and the second object's too (its buffer, the menu's
    // height); the manual then loaded. Whether it is.
    DC_FUNCTION(0x233f00, "SetManualMsgBuffer__Fv", int, SetManualMsgBuffer, ())
    {
        Frame<0x80> frame;
        World &w = world();
        if (!*Pointer<int16_t>(0x1daa876) && !ReadBGSync())
        {
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            int i = 0x2957a0;
            int i2 = frame + 0x30;
            int i3 = 2;
            do
            {
                Quad quad = *Pointer<Quad>(i);
                i += 16;
                i3--;
                *Pointer<Quad>(i2) = quad;
                i2 += 16;
            } while (turn(i3 > 0));
            *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
            int n = *Pointer<int16_t>(0x1daa870);
            *Pointer<uint32_t>(frame + 0x34) = n;
            *Pointer<uint32_t>(frame + 0x40) = n;
            int n2 = frame + 0x60;
            Quad quad2 = *Pointer<Quad>(0x2957e0);
            *Pointer<Quad>(n2) = *Pointer<Quad>(0x2957d0);
            *Pointer<Quad>(n2 + 16) = quad2;
            *Pointer<uint32_t>(frame + 0x3c) = GetPackFile2(readBGFile->data, n2, 0);
            CTextureManager_DeleteTextureBlock(kTextures, *Pointer<int16_t>(0x1daa870));
            CTextureManager_CleanUpTextureList(kTextures);
            CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x30);
            *Pointer<uint32_t>(0x1daa8a0) = readBGFile->data + ((int(readBGFile->size) >> 4) << 4) + 16;
            Pointer<ClsMes> manualMes(w.manualMes);
            uint32_t n3 = manualMes.address;
            Pointer<ClsMes>(n3)->cols = 70;
            Pointer<ClsMes>(n3)->rows = 10;
            Pointer<ClsMes>(n3)->lineCount = 0;
            Pointer<ClsMes>(n3)->textWidthPx = 0;
            Pointer<ClsMes>(n3)->textHeightPx = 0;
            Pointer<ClsMes>(n3)->fade = 0;
            Pointer<ClsMes>(n3)->fadeIn = 1;
            Pointer<ClsMes>(n3)->textSpeed = Pointer<ClsMes>(n3)->textSpeedNormal;
            Pointer<ClsMes>(n3)->pageEnd = 0;
            Pointer<ClsMes>(n3)->shownChars = 0;
            Pointer<ClsMes>(n3)->entriesDone = 0;
            Pointer<ClsMes>(n3)->pageStart = 0;
            Pointer<ClsMes>(n3)->pageLast = 0;
            ClsMes_InitMesWinTbl(manualMes);
            manualMes->clutDefault = manualMes->clutNow;
            manualMes->waitFrames = 0;
            manualMes->pageFrames = 0;
            manualMes->pageAutoFrames = 0;
            manualMes->mesId = -1;
            manualMes->alpha = 128;
            for (int i4 = 0; turn(i4 < 10); i4++)
                manualMes->textVars[i4] = -1;
            for (int i5 = 0; turn(i5 < 8); i5++)
                manualMes->numbers[i5] = 0;
            manualMes->number = 0;
            manualMes->numberSigned = 0;
            manualMes->numberZero = 1;
            manualMes->numberNarrow = 0;
            manualMes->extraW = -1;
            manualMes->extraH = -1;
            manualMes->cursorLine = -1;
            manualMes->cursorY = 0;
            manualMes->cursorOnly = 0;
            for (int i6 = 0; turn(i6 < 10); i6++)
            {
                Pointer<ClsMes> clsMes((i6 << 3) + manualMes.address);
                clsMes->lines[0].x = -1;
                clsMes->lines[0].y = -1;
            }
            ClsMes_Preset(w.manualMes, 4);
            int menuCommonFontW = GetMenuCommonFontW(GetMenuLangFlag(), -1);
            Pointer<ClsMes>(w.manualMes)->cellW = menuCommonFontW;
            Pointer<ClsMes>(w.manualMes)->cellH = 22;
            Pointer<ClsMes>(w.manualMes)->fontTexture = 26;
            Pointer<ClsMes>(w.manualMes)->glyphBuf = *Pointer<uint32_t>(0x1da2340);
            for (int i7 = 0; turn(i7 < 10); i7++)
                Pointer<ClsMes>(w.manualMes)->textVars[i7] = -1;
            int packFile2 = GetPackFile2(readBGFile->data, 0x29f348, 0);
            ClsMes_SetBuff(w.manualMes, packFile2);
            Pointer<ClsMes>(w.manualMes)->mesId = -1;
            Pointer<ClsMes>(w.manualMes)->fitToText = 1;
            ClsMes_MakeMesWin(w.manualMes, 100);
            *Pointer<uint32_t>(0x1da3b28) = 70;
            *Pointer<uint32_t>(0x1da3b2c) = 10;
            *Pointer<uint32_t>(0x1da3b30) = 0;
            *Pointer<uint32_t>(0x1da3b34) = 0;
            *Pointer<uint32_t>(0x1da3b38) = 0;
            *Pointer<uint32_t>(0x1da3ba0) = 0;
            *Pointer<uint32_t>(0x1da3ba4) = 1;
            *Pointer<uint32_t>(0x1da3bb4) = *Pointer<uint32_t>(0x1da3bb8);
            *Pointer<uint32_t>(0x1da3bbc) = 0;
            *Pointer<uint32_t>(0x1da3bc4) = 0;
            *Pointer<uint32_t>(0x1da3bc8) = 0;
            *Pointer<uint32_t>(0x1da3bcc) = 0;
            *Pointer<uint32_t>(0x1da3bd0) = 0;
            ClsMes_InitMesWinTbl(kMes2);
            *Pointer<uint32_t>(0x1da51bc) = *Pointer<uint32_t>(0x1da51b8);
            *Pointer<uint32_t>(0x1da51c0) = 0;
            *Pointer<uint32_t>(0x1da51c4) = 0;
            *Pointer<uint32_t>(0x1da51c8) = 0;
            *Pointer<uint32_t>(0x1da51cc) = -1;
            *Pointer<uint32_t>(0x1da51e4) = 128;
            for (int i8 = 0; turn(i8 < 10); i8++)
                Element(ClsMes, textVars, uint32_t((i8 << 2) + 0x1da51f0)) = -1;
            for (int i9 = 0; turn(i9 < 8); i9++)
                Element(ClsMes, numbers, uint32_t((i9 << 2) + 0x1da5218)) = 0;
            *Pointer<uint32_t>(0x1da5238) = 0;
            *Pointer<uint32_t>(0x1da523c) = 0;
            *Pointer<uint32_t>(0x1da5240) = 1;
            *Pointer<uint32_t>(0x1da5244) = 0;
            *Pointer<uint32_t>(0x1da5248) = -1;
            *Pointer<uint32_t>(0x1da524c) = -1;
            *Pointer<uint32_t>(0x1da5250) = -1;
            *Pointer<uint32_t>(0x1da5254) = 0;
            *Pointer<uint32_t>(0x1da5258) = 0;
            for (int i10 = 0; turn(i10 < 10); i10++)
            {
                int n4 = i10 << 3;
                Pointer<MesLinePos>(n4 + 0x1da5260)->x = -1;
                Member(MesLinePos, y, uint32_t(n4 + 0x1da5264)) = -1;
            }
            ClsMes_Preset(kMes2, 4);
            *Pointer<uint32_t>(0x1da51dc) = 0;
            ClsMes_SetBuff(kMes2, packFile2);
            *Pointer<uint32_t>(0x1da3b24) = 3;
            *Pointer<uint32_t>(0x1da3b18) = *Pointer<uint32_t>(w.manualMes + 8);
            for (int i11 = 0; turn(i11 < 10); i11++)
                Element(ClsMes, textVars, uint32_t((i11 << 2) + 0x1da51f0)) = -1;
            *Pointer<int16_t>(0x1daa876) = 1;
        }
        return *Pointer<int16_t>(0x1daa876);
    }

    // void ExitManualMenu(): the manual's three textures deleted, the second object's window closed and the
    // manual's message hidden.
    DC_FUNCTION(0x234490, "ExitManualMenu__Fv", void, ExitManualMenu, ())
    {
        Frame<0x20> frame;
        World &w = world();
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2957f0);
        Pointer<IntVector>(frame + 0x10)->x = *Pointer<int16_t>(0x1daa870);
        Member(IntVector, y, frame + 0x14) = *Pointer<int16_t>(0x1daa872);
        Member(IntVector, z, frame + 0x18) = *Pointer<int16_t>(0x1daa874);
        MenuTextureDelete(n);
        *Pointer<uint32_t>(0x1da51dc) = 1;
        *Pointer<uint32_t>(0x1da5250) = -1;
        *Pointer<uint32_t>(0x1da3ba8) = 0;
        Pointer<ClsMes>(w.manualMes)->cursorLine = -1;
        Pointer<ClsMes>(w.manualMes)->fitToText = 0;
    }

    // int MenuManualKey(): the background reads served, then by step (a jump table at 0x29F360): 0, the message
    // buffer set (then step 2); 1, the exit after 32 frames (1 returned); 2, the contents: the cursor (-2 on the
    // parts, 0..3; -1 on the pages, 0..the part's count from 0x295800) moved by up/down (0x1000/0x4000), o (0x40)
    // in (to the pages, or into the page: its images loaded, step 3), x (0x20) out (to the parts, or step 1 with
    // the menu's texts back); 3, the images entered, step 5 after 32 frames once read; 5, step 4 after 32 frames;
    // 4, the page: o/x/d-pad (0x204A) the next message page or image (past the last, back to the contents), with
    // the image counts of three pages corrected; 0x8085 the previous; 0x20 back to the contents. 0, or 1 when the
    // manual is left.
    DC_FUNCTION(0x234530, "MenuManualKey__Fv", int, MenuManualKey, ())
    {
        Frame<0x60> frame;
        World &w = world();
        ReadBG();
        int n = *Pointer<int16_t>(0x1daa87c);
        if (uint32_t(n) >= 6)
            return 0;
        jumpTable();
        switch (n)
        {
        case 0:
            if (!SetManualMsgBuffer())
                return 0;
            *Pointer<int16_t>(0x1daa87c) = 2;
            return 0;
        case 1:
            ++*Pointer<uint32_t>(0x1daa888);
            if (int(*Pointer<uint32_t>(0x1daa888)) < 33)
                return 0;
            ExitManualMenu();
            return 1;
        case 2:
        {
            int n2 = *Pointer<int16_t>(0x1daa87a);
            int n3 = 0;
            int partLimits = 0;
            int n4 = 0;
            if (n2 == -2)
            {
                n3 = 0;
                partLimits = 3;
                n4 = 0x1daa880;
            }
            if (n2 == -1)
            {
                *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x295800);
                n3 = 0;
                partLimits = Pointer<MenuManualKeyFrame>(frame + 0)->partLimits[int(*Pointer<uint32_t>(0x1daa880))];
                n4 = 0x1daa884;
            }
            if (!n4)
            {
                *Pointer<int16_t>(0x1daa87a) = -2;
                *Pointer<uint32_t>(0x1daa884) = 0;
            }
            else
            {
                if (CGamePad_Down(kPad, 4096))
                {
                    --*Pointer<uint32_t>(n4);
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(kPad, 16384))
                {
                    ++*Pointer<uint32_t>(n4);
                    ComMenuSePlay(0);
                }
                if (int(*Pointer<uint32_t>(n4)) < n3)
                    *Pointer<uint32_t>(n4) = partLimits;
                if (partLimits < int(*Pointer<uint32_t>(n4)))
                    *Pointer<uint32_t>(n4) = n3;
                if (*Pointer<int16_t>(0x1daa87a) == -2)
                {
                    Pointer<ClsMes>(w.manualMes)->cursorLine = *Pointer<uint32_t>(n4);
                    *Pointer<uint32_t>(0x1da5250) = -1;
                }
                else
                    *Pointer<uint32_t>(0x1da5250) = *Pointer<uint32_t>(n4);
            }
            if (CGamePad_Down(kPad, 64))
            {
                int n5 = *Pointer<int16_t>(0x1daa87a);
                if (n5 == -1)
                {
                    *Pointer<int16_t>(0x1daa87a) = n5 + 1;
                    *Pointer<int16_t>(0x1daa87c) = 3;
                    *Pointer<int16_t>(0x1daa894) = 0;
                    ManualImgLoad();
                }
                else if (n5 == -2)
                {
                    *Pointer<int16_t>(0x1daa87a) = n5 + 1;
                    *Pointer<uint32_t>(0x1da5250) = 0;
                }
                ComMenuSePlay(1);
                return 0;
            }
            if (!CGamePad_Down(kPad, 32))
                return 0;
            int n6 = *Pointer<int16_t>(0x1daa87a);
            if (n6 < -1)
            {
                *Pointer<int16_t>(0x1daa87c) = 1;
                ClsMes_Preset(w.manualMes, 1);
                ClsMes_SetBuff(kMes2, *Pointer<uint32_t>(0x1daa898));
                for (int i = 0; turn(i < 10); i++)
                    Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da51f0)) = -1;
                ClsMes_Preset(kMes2, 4);
                *Pointer<uint32_t>(0x1da3b18) = *Pointer<int16_t>(0x1daa87e);
                ClsMes_SetBuff(w.manualMes, *Pointer<uint32_t>(0x1daa89c));
                ClsMes_Preset(w.manualMes, 1);
            }
            else if (n6 == -1)
            {
                *Pointer<int16_t>(0x1daa87a) = n6 - 1;
                *Pointer<uint32_t>(n4) = 0;
            }
            ComMenuSePlay(2);
            return 0;
        }
        case 3:
            *Pointer<uint32_t>(0x1da5250) = -1;
            Pointer<ClsMes>(w.manualMes)->cursorLine = -1;
            ++*Pointer<uint32_t>(0x1daa888);
            ManualImgEnter();
            if (!*Pointer<int16_t>(0x1daa878))
                return 0;
            if (int(*Pointer<uint32_t>(0x1daa888)) < 33)
                return 0;
            *Pointer<int16_t>(0x1daa87c) = 5;
            *Pointer<uint32_t>(0x1daa888) = 0;
            return 0;
        case 4:
            *Pointer<uint32_t>(0x1da5250) = -1;
            Pointer<ClsMes>(w.manualMes)->cursorLine = -1;
            if (!CGamePad_Down(kPad, 8266))
            {
                if (!CGamePad_Down(kPad, 32901))
                {
                    if (!CGamePad_Down(kPad, 32))
                        return 0;
                    *Pointer<int16_t>(0x1daa87a) = -1;
                    *Pointer<int16_t>(0x1daa87c) = 2;
                    ComMenuSePlay(2);
                    return 0;
                }
                int n7 = *Pointer<uint32_t>(0x1daa880);
                bool c = false;
                if (!n7 && *Pointer<uint32_t>(0x1daa884) == 4)
                    c = *Pointer<int16_t>(0x1daa894) == 1;
                if (!c && n7 == 1 && *Pointer<uint32_t>(0x1daa884) == 1)
                    c = *Pointer<int16_t>(0x1daa894) == 5;
                if (!c && n7 == 2 && *Pointer<uint32_t>(0x1daa884) == 3)
                    c = *Pointer<int16_t>(0x1daa894) == 1;
                if (c)
                    --*Pointer<int16_t>(0x1daa894);
                else if (*Pointer<int16_t>(0x1daa896) > 0)
                {
                    --*Pointer<int16_t>(0x1daa894);
                    --*Pointer<int16_t>(0x1daa896);
                }
                ComMenuSePlay(2);
                return 0;
            }
            if (ClsMes_State(kMes2) == 5)
                ClsMes_GoNextPage(kMes2);
            else if (ClsMes_State(kMes2) == 3)
            {
                int nowManualPartTgaNum = GetNowManualPartTgaNum();
                ++*Pointer<int16_t>(0x1daa896);
                ++*Pointer<int16_t>(0x1daa894);
                int n8 = *Pointer<uint32_t>(0x1daa880);
                // The pages whose image count is one less (part 0 page 4 image 1, part 1 page 1 image 5, part 2
                // page 3 image 1), as the original tests them.
                bool c2 = false;
                if (!n8 && *Pointer<uint32_t>(0x1daa884) == 4)
                    c2 = *Pointer<int16_t>(0x1daa894) == 1;
                if (!c2 && n8 == 1 && *Pointer<uint32_t>(0x1daa884) == 1)
                    c2 = *Pointer<int16_t>(0x1daa894) == 5;
                if (!c2 && n8 == 2 && *Pointer<uint32_t>(0x1daa884) == 3)
                    c2 = *Pointer<int16_t>(0x1daa894) == 1;
                if (c2)
                    --*Pointer<int16_t>(0x1daa896);
                if (*Pointer<int16_t>(0x1daa896) >= nowManualPartTgaNum)
                {
                    *Pointer<int16_t>(0x1daa87c) = 2;
                    *Pointer<int16_t>(0x1daa87a) = -1;
                }
            }
            ComMenuSePlay(1);
            return 0;
        default:
            *Pointer<uint32_t>(0x1da5250) = -1;
            Pointer<ClsMes>(w.manualMes)->cursorLine = -1;
            ++*Pointer<uint32_t>(0x1daa888);
            if (int(*Pointer<uint32_t>(0x1daa888)) < 33)
                return 0;
            *Pointer<int16_t>(0x1daa87c) = 4;
            return 0;
        }
    }

    // DrawPrevNextCursor(): it calls CTextureManager::GetTexture, GetNowManualPartTgaNum, DrawMenu2DSprite.
    DC_FUNCTION(0x233a90, "DrawPrevNextCursor__Fv", void, DrawPrevNextCursor, ())
    {
        Frame<0xa0> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29f320, -1);
        if (!texture2)
            return;
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x40)).bits;
        int n = frame + 0x74;
        Member(IntRect, y, uint32_t(n)) = 0;
        int n2 = frame + 0x78;
        Member(IntRect, w, uint32_t(n2)) = Float(Float::raw(0x20)).bits;
        int n3 = frame + 0x7c;
        Member(IntRect, h, uint32_t(n3)) = Float(Float::raw(0x20)).bits;
        *Pointer<uint64_t>(frame + 0x98) = *Pointer<uint64_t>(0x2a21c0);
        int nowManualPartTgaNum = GetNowManualPartTgaNum();
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return;
            loopTurned();
            if (i || manualMenu().pictureIndex)
            {
                if (i == 1 && int16_t(manualMenu().pictureIndex) == nowManualPartTgaNum - 1)
                    return;
                Pointer<IntRect>(frame + 0x80)->x = Pointer<DrawPrevNextCursorFrame>(frame + 0)->cursorXs[i];
                Member(IntRect, y, frame + 0x84) = Float(Float::raw(0x106)).bits;
                Member(IntRect, w, frame + 0x88) = Member(IntRect, w, uint32_t(n2));
                Member(IntRect, h, frame + 0x8c) = Member(IntRect, h, uint32_t(n3));
                DrawMenu2DSprite(texture2, frame + 0x80, frame + 0x70, 128);
            }
            i++;
            Member(IntRect, y, uint32_t(n)) += 32;
        }
    }

    // GetNowManualMenuMode(): a leaf (no calls).
    DC_FUNCTION(0x234520, "GetNowManualMenuMode__Fv", int, GetNowManualMenuMode, ())
    {
        return int16_t(manualMenu().step);
    }

    // MenuManualDraw(): it calls MenuTextureReload, GetNowManualPartTgaNum, fptosi, abs, litodp, _dpfle,
    // MenuTextureClip, GetVif1Packet and others.
    DC_FUNCTION(0x234cd0, "MenuManualDraw__Fv", void, MenuManualDraw, ())
    {
        Frame<0x90> frame;
        int step = int16_t(manualMenu().step);
        if (step >= 3 && step < 6 && manualMenu().imagesEntered)
        {
            MenuTextureReload(int16_t(manualMenu().textureBlock1));
            int nowManualPartTgaNum = GetNowManualPartTgaNum();
            int pictureIndex = int16_t(manualMenu().pictureIndex);
            int n = 0 - pictureIndex * 640;
            Float f = Float(int(n - manualMenu().imageX));
            int fptosi2 = fptosi(f / 4.0f);
            manualMenu().imageX += fptosi2;
            if (game_dpfle(litodp(abs(fptosi(f))), 0x4008000000000000))
                manualMenu().imageX = n;
            int imageX = manualMenu().imageX;
            int i = 0;
            while (turn(i < nowManualPartTgaNum))
            {
                if (i == 3)
                    MenuTextureReload(int16_t(manualMenu().textureBlock2));
                Pointer<MenuClipV>(frame + 0x84)->v = 0;
                Pointer<MenuClipY>(frame + 0x88)->y = imageX;
                if (imageX >= 641)
                    break;
                Pointer<MenuClipHeight>(frame + 0x8c)->height = 640;
                MenuTextureClip(frame + 0x88, frame + 0x84, frame + 0x8c, 0, 640);
                if (int(Pointer<MenuClipHeight>(frame + 0x8c)->height) >= 641)
                    Pointer<MenuClipHeight>(frame + 0x8c)->height = 640;
                if (int(Pointer<MenuClipHeight>(frame + 0x8c)->height) < 0)
                    Pointer<MenuClipHeight>(frame + 0x8c)->height = 0;
                int height = Pointer<MenuClipHeight>(frame + 0x8c)->height;
                Pointer<IntRect>(frame + 0x60)->x = Pointer<MenuClipY>(frame + 0x88)->y;
                Member(IntRect, y, frame + 0x64) = 0;
                Member(IntRect, w, frame + 0x68) = height;
                Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x1c0)).bits;
                Pointer<IntRect>(frame + 0x70)->x = Pointer<MenuClipV>(frame + 0x84)->v;
                Member(IntRect, y, frame + 0x74) = 0;
                Member(IntRect, w, frame + 0x78) = height;
                Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x1c0)).bits;
                int textures = Element(ManualTextures, textures, uint32_t((i << 2) + 0x1daa8b0));
                if (textures)
                    set2DSprite6(GetVif1Packet(), textures, frame + 0x60, frame + 0x70, 100, 100, 100, 128);
                else
                {
                    int i2 = i - 1;
                    do
                    {
                        if (Element(ManualTextures, textures, uint32_t((i2 << 2) + 0x1daa8b0)))
                            break;
                        loopTurned();
                        i2--;
                    } while (i2 > 0);
                    if (i2 >= 0)
                        set2DSprite6(GetVif1Packet(), textures, frame + 0x60, frame + 0x70, 80, 80, 80, 128);
                }
                i++;
                imageX += 640;
            }
            MenuTextureReload(int16_t(manualMenu().textureBlock0));
            DrawPrevNextCursor();
        }
        if (!manualMenu().loaded)
            return;
        if (int16_t(manualMenu().step) == 1)
            return;
        DrawManualMsg();
    }
}
