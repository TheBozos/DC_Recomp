// The game's main loop (main): the mode it runs, the map that picks the next one, its ending flag and statics left
// guest RAM for the native world (world.h: mainMode, mainSubMap, saveMenuMode, main...).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // The mode the game runs (world.h: mainMode), one of the tables' 15.
    enum MainMode
    {
        kModeTitle, kModeRush, kModeTown, kModeDungeon, kModeDungeonToo, kModeOpening, kModeNone, kModeRestart,
        kModeNoneToo, kModeLoader, kModeBoot, kModeTrialEnd, kModeStay, kModeSave, kModeLanguage
    };

    namespace
    {
        constexpr uint32_t kMainPad = 0x1cbc540, kMainSave = 0x1cd4140, kConfigKept = 0x1ce7300, kDungeonName = 0x1cbc440;

        Pointer<CSaveData> saveConfig() { return Pointer<CSaveData>(CSaveData_GetConfigData(world().saveDataPtr)); }

        // L1, L2, R1 and R2 held together: read, and nothing done with it (a debug reset, removed).
        void readResetButtons()
        {
            if (CGamePad_On2(kMainPad, 8) && CGamePad_On2(kMainPad, 2) && CGamePad_On2(kMainPad, 4))
                CGamePad_On2(kMainPad, 1);
        }

        // Once, at the boot: the libraries, the pad, an empty save; a second for the pad to answer.
        void startMain()
        {
            World &w = world();
            mwInit();
            if (!w.mainStatic0Set)
            {
                w.mainStatic0 = 0;
                w.mainStatic0Set = 1;
            }
            if (!w.mainStatic1Set)
            {
                w.mainStatic1 = 1;
                w.mainStatic1Set = 1;
            }
            w.mainMode = kModeRestart;
            w.mainDungeon = 0;
            strcpy(kDungeonName, 0x2993d8); // "e01"
            init_all();
            while (turn(sceGsSyncV() == 0))
                ;
            CGamePad_Init(kMainPad);
            w.saveDataPtr = kMainSave;
            w.nextMapNo = -1;
            w.mapNo = -1;
            w.mainOldMap = -1;
            w.startEventNo = -1;
            w.saveMenuConfigRead = 0;
            memset(kMainSave, 0, 0x131c0);
            CSaveData_Initialize(kMainSave);
            GlobalNameInit();
            for (int field = 0; turn(field < 60); field++)
            {
                sceGsSyncV();
                CGamePad_UpDate(kMainPad);
                readResetButtons();
            }
            w.mapNo = -1;
            w.mainMode = kModeBoot;
            CGamePad_KeyLock2(kMainPad, 1);
            if (!w.mainDataInitializedSet)
            {
                w.mainDataInitialized = 0;
                w.mainDataInitializedSet = 1;
            }
        }

        // The mode's overlay loaded, its loading screen shown, its Init run; back once the loading screen has closed.
        void enterMode(int64_t &skipRush, int64_t &titleSeen, int64_t &existData)
        {
            World &w = world();
            if (w.mainMode != kModeStay && !w.mainDataInitialized)
            {
                initialize_data();
                w.mainDataInitialized = 1;
            }
            InitReadBG();
            SndInit();
            if (w.mainMode == kModeRestart)
            {
                w.mapNo = 801;
                w.mainMode = kModeRush;
            }
            LoadOverlay(w.mainMode);
            MGSetRenderInfo(800.0f, 10.0f, 65535.0f);
            if (w.mainMode == kModeLanguage || w.mainMode == kModeBoot || w.mainMode == kModeRestart || w.mainMode == kModeLoader)
            {
                w.mapNo = -1;
                w.mainOldMap = -1;
            }
            if (w.mainMode != kModeStay && int(w.startEventNo) < 0)
                init_now_loading(w.mapNo);
            CGamePad_StopVibration(kMainPad);
            const uint32_t mode = w.mainMode;
            if (mode <= kModeLanguage)
                jumpTable();
            switch (mode)
            {
            case kModeTitle:
                LoadSystemMessage();
                GlobalNameInit();
                SndInitialize(4, 30, 4, 5);
                if (!titleSeen)
                {
                    titleSeen = 1;
                    existData = InitExistData();
                    if (saveConfig()->config14)
                        w.saveMenuConfigRead = 1;
                }
                TitleInit(int(existData));
                break;
            case kModeRush:
                SndInitialize(4, 30, 4, 5);
                RushInit();
                if (CGamePad_On(kMainPad, 0x800)) // start held: straight to the title
                {
                    MapJump(800, -1);
                    skipRush = 1;
                }
                break;
            case kModeTown:
                EditInit(0);
                break;
            case kModeOpening:
                SndInitialize(4, 30, 4, 5);
                OpeningInit();
                break;
            case kModeRestart: // (never: enterMode made it kModeRush)
                MenuInit();
                break;
            case kModeLoader:
                LoaderInit();
                break;
            case kModeBoot:
                MemCheckInit();
                break;
            case kModeTrialEnd:
                TrialEndInit();
                break;
            case kModeSave:
                InitSave();
                break;
            case kModeLanguage:
                LangsetInit();
                break;
            case kModeNone:
            case kModeNoneToo:
            case kModeStay:
                break;
            default:
                GameInit();
                break;
            }
            w.nextMapNo = -1;
            while (turn(check_now_loading() == 0))
                ;
            MGInitVSyncCallBack(0x140f30); // PlayTimeCount
            sceGsSyncV();
            Pointer<CSaveData>(w.saveDataPtr)->mapNo = w.mapNo;
        }

        // The title's answer: 1 a new game (the opening, map 400, from an empty save: the names and the configuration
        // kept), 2 the town with the first dungeon's, 3 the dungeon, 4 the title again, 5 the opening.
        void leaveTitle(int64_t answer, uint32_t names)
        {
            World &w = world();
            if (answer == 1)
            {
                w.mainDungeon = 0;
                strcpy(kDungeonName, 0x2993d8);
                w.mainMode = kModeTown;
            }
            if (answer == 2)
            {
                w.mainDungeon = 1;
                strcpy(kDungeonName, 0x2993d8);
                w.mainMode = kModeTown;
            }
            if (answer == 3)
            {
                w.mainMode = kModeDungeon;
                w.mainDungeon = 0;
            }
            if (answer == 5)
                w.mainMode = kModeOpening;
            if (answer == 1)
            {
                MapJump(400, -1);
                for (int chara = 0; turn(chara < 6); chara++)
                    memcpy(names + 64 * chara, CSaveData_GetCharaName(kMainSave, chara), 64);
                CSaveData_ConvertConfig(kMainSave, kConfigKept);
                memset(kMainSave, 0, 0x131c0);
                CSaveData_Initialize(kMainSave);
                CSaveData_InvertConfig(kMainSave, kConfigKept);
                for (int chara = 0; turn(chara < 6); chara++)
                    memcpy(CSaveData_GetCharaName(kMainSave, chara), names + 64 * chara, 64);
                TrialStart();
            }
            if (answer == 4)
                MapJump(801, -1);
            if (answer == 2)
                SndInitialize(4, 30, 4, 5);
        }

        // One frame of the mode, up to the frame's end: `answer` not 0 ends the mode, mainMode or MapJump saying what
        // follows. `names`: room for the six names.
        void runFrame(int64_t &answer, int64_t &skipRush, uint32_t names)
        {
            World &w = world();
            const int configRead = w.saveMenuConfigRead;
            saveConfig()->config14 = configRead;
            MGBeginFrame();
            SetEnv(0);
            w.mainClearedWord = 0;
            const uint32_t mode = w.mainMode;
            w.mainModeRunning = mode;
            if (mode <= kModeLanguage)
                jumpTable();
            switch (mode)
            {
            case kModeTitle:
                answer = TitleLoop();
                leaveTitle(answer, names);
                break;
            case kModeRush:
                if (skipRush)
                {
                    answer = 1;
                    MapJump(800, -1);
                    skipRush = 0;
                    break;
                }
                answer = RushLoop();
                if (answer)
                    MapJump(800, -1);
                break;
            case kModeTown:
                answer = EditLoop();
                if (answer)
                    w.mainMode = kModeRestart;
                if (answer == 3)
                    w.mainMode = kModeDungeon;
                break;
            case kModeOpening:
                answer = OpeningLoop();
                if (answer)
                {
                    w.mainMode = kModeTitle;
                    MapJump(0, -1);
                }
                break;
            case kModeRestart:
                answer = MenuLoop();
                break;
            case kModeLoader:
                answer = LoaderLoop();
                if (answer)
                    w.mainMode = kModeDungeon;
                break;
            case kModeBoot:
                answer = MemCheckLoop();
                if (answer)
                {
                    w.mapNo = 801;
                    w.mainMode = kModeRush;
                }
                break;
            case kModeTrialEnd:
                answer = TrialEndLoop();
                if (answer)
                {
                    w.mapNo = 800;
                    w.mainMode = kModeTitle;
                }
                break;
            case kModeStay: // (the original answers a value it never sets)
                answer = 0;
                break;
            case kModeSave:
                answer = LoopSave();
                if (answer)
                    w.mainMode = kModeRestart;
                break;
            case kModeLanguage:
                answer = LangsetLoop();
                if (answer)
                {
                    w.mapNo = 801;
                    w.mainMode = kModeRush;
                }
                break;
            case kModeNone:
            case kModeNoneToo:
                break;
            default:
                answer = GameLoop();
                if (answer)
                    w.mainMode = kModeRestart;
                break;
            }
            CGamePad_UpDate(kMainPad);
            CGamePad_VibrationEnable(kMainPad, saveConfig()->vibration == 0);
            CGamePad_Step(kMainPad);
        }

        // The mode the next map (MapJump's: nextMapNo) runs in: below 200 the town, below 300 a dungeon's floor, 400
        // the opening, 800 the title, 801 the rush before it, 1000 the save after the ending. Back once the reads are done.
        void chooseMode()
        {
            World &w = world();
            const int next = w.nextMapNo;
            if (next >= 0)
            {
                w.mainOldMap = w.mapNo;
                if (next < 200)
                {
                    w.mainMode = kModeTown;
                    w.mapNo = next;
                }
                else if (next < 300)
                {
                    w.mainMode = kModeDungeon;
                    w.mapNo = next;
                    w.mainSubMap = next - 200;
                    w.mainDungeon = w.mainSubMap;
                }
                else if (next == 400)
                {
                    w.mainMode = kModeOpening;
                    w.mapNo = next;
                    w.mainSubMap = 0;
                    w.mainDungeon = 0;
                }
                else if (next >= 800)
                {
                    w.mainDungeon = 0;
                    strcpy(kDungeonName, 0x2993e0); // "title"
                    if (w.nextMapNo == 800)
                        w.mainMode = kModeTitle;
                    if (w.nextMapNo == 801)
                        w.mainMode = kModeRush;
                    w.mapNo = w.nextMapNo;
                    w.mainSubMap = 0;
                }
                if (w.nextMapNo == 1000)
                {
                    w.mapNo = -1;
                    w.mainSubMap = 0;
                    w.mainMode = kModeSave;
                    w.saveMenuMode = 2;
                }
            }
            if (CheckTrialEnd())
            {
                w.mainMode = kModeTrialEnd;
                w.mapNo = -1;
                w.mainSubMap = -1;
            }
            while (turn(ReadBGSync() != 0))
                ;
        }
    }

    // int main(): the game's loop. Once: mwInit, two statics, the mode 7 (the boot), the pad and the system's set-up.
    // Then for ever: initialize_data the first time (unless mode 12), the reads and the sound stepped, the boot's mode
    // 7 becomes 1 with map 801; the mode's overlay loaded (LoadOverlay), the render info, the map ids cleared for
    // modes 7, 9, 10 and 14; the mode run by its table (0x299430, modes 0..14: the title, the opening, the town, the
    // dungeon, the editor, the menus...), each returning the next map (gp - 0x7960); the map picks the next mode:
    // below 200 the town (2), below 300 the dungeon (3, its floor - 200: mainSubMap), 400 the opening (5), 800 and
    // 801 the title's two modes (0, 1), 1000 the ending (13, saveMenuMode 2); the trial's end (CheckTrialEnd) gives
    // mode 11; then it waits for the reads (ReadBGSync). The mode, the sub-map, the ending flag and the statics left
    // guest RAM for the native world (world.h: main...). It never returns: DC_WAITS (the check runs it as "on").
    // A frame ends in main, twice: it is the one routine a save state always finds half-way, so it goes on from its two
    // labels, with what it must find again in the registers the original keeps it in (saved with the state).
    DC_ROUTINE(0x1410b0, "main", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        int64_t &answer = r[16].sd[0], &skipRush = r[17].sd[0], &titleSeen = r[18].sd[0], &existData = r[19].sd[0];
        switch (call.from)
        {
        case 0x141b4c: goto frameEnded;
        case 0x141bcc: goto modeEnded;
        default: break;
        }
        call.open(0x1f0, saves);
        answer = skipRush = titleSeen = existData = 0;
        native(call, [] { startMain(); });
        for (;;)
        {
            native(call, [&] { enterMode(skipRush, titleSeen, existData); });
            do
            {
                native(call, [&] { runFrame(answer, skipRush, call.sp() + 0x70); });
                if (call.callGuest(8, 0x12d100, 0x141b4c)) // MGEndFrame
                    return;
            frameEnded:
                native(call, [&] {
                    readResetButtons();
                    turn(answer == 0);
                });
            } while (answer == 0);
            native(call, [] { MGBeginFrame(); });
            if (call.callGuest(8, 0x12d100, 0x141bcc)) // MGEndFrame
                return;
        modeEnded:
            native(call, [] {
                chooseMode();
                turn(true);
            });
        }
    }
    DC_RESUMES(0x1410b0, 0x141b4c, 0x141bcc);
    DC_WAITS(0x1410b0);

    // void MenuInit(): the menus set up (their data read into the read buffer).
    DC_FUNCTION(0x141d40, "MenuInit__Fv", void, MenuInit, ())
    {
        InitializeDataBuffer();
        SetDataBuffer(0x2ab030, 100000);
        SetPacketReadBuffer(10000, 100000);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_EnterTextureFile(0x1c75870, 0x251c50);
        CTextureManager_LoadTextureBlock(0x1c75870, -1, world().readBuffer);
        MGSetBGColor2(0.0f, 0.0f, 128.0f, 128.0f);
        menuDebugFont().texName = 0x2994a0;
        menuDebugFont().x = 16;
        menuDebugFont().y = 16;
        menuDebugFont().boxW = 256;
        menuDebugFont().boxH = 224;
        menuDebugFont().texAlpha = 64;
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 25, 3);
    }

    // void LangsetInit(): the language's set-up (its message files read).
    DC_FUNCTION(0x244b30, "LangsetInit__Fv", void, LangsetInit, ())
    {
        Frame<0x50> frame;
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab010, 200000);
        SetDataBuffer(0x2ab020, 500000);
        SetDataBuffer(0x2ab030, 300000);
        SetPacketReadBuffer(40000, 300000);
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
        int i = 0x296630;
        int i2 = frame + 0x10;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock3(0x1c75870, -1, frame + 0x10, w.readBuffer);
        CGamePad_SetAutoRepeat(0x1cbc540, 20480, 30, 9);
        CGamePad_MenuModeOn(0x1cbc540, 120);
        *Pointer<uint32_t>(0x2a2fd8) = 0;
        w.langsetCursor = 0;
        w.langsetProc = 0;
    }

    // LangsetProc(): it calls CGamePad::Down.
    DC_FUNCTION(0x244d60, "LangsetProc__Fv", int, LangsetProc, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 4096))
            w.langsetCursor--;
        if (CGamePad_Down(0x1cbc540, 16384))
            w.langsetCursor++;
        if (int(w.langsetCursor) < 0)
            w.langsetCursor = 4;
        if (int(w.langsetCursor) >= 5)
            w.langsetCursor = 0;
        if (!CGamePad_Down(0x1cbc540, 2048) && !CGamePad_Down(0x1cbc540, 64))
            return 0;
        return 1;
    }

    // LangsetDraw(): it calls setbilinear, GetVif1Packet, CTextureManager::ReloadTexture, Fader::Get,
    // CTextureManager::GetTexture, set2DSprite.
    DC_FUNCTION(0x244e40, "LangsetDraw__Fv", void, LangsetDraw, ())
    {
        Frame<0x70> frame;
        setbilinear(1);
        for (int i = 0; turn(i < 5); i++)
            *Pointer<uint32_t>((i << 2) + 0x1dabc80) = 64;
        *Pointer<uint32_t>((world().langsetCursor << 2) + 0x1dabc80) = 128;
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        int n = frame + 0x64;
        Member(ScreenRect, y, uint32_t(n)) = 0;
        int n2 = frame + 0x68;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        int n3 = frame + 0x6c;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x5a)).bits;
        int n4 = Fader_Get(0x2a2fd8, 128);
        int vif1Packet = GetVif1Packet();
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n5 = frame + 0x60;
        set2DSprite4(vif1Packet, texture2, n5, n5, n4 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x5f)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n6 = Fader_Get(0x2a2fd8, langsetAlpha().row0Alpha);
        int vif1Packet2 = GetVif1Packet();
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n7 = frame + 0x60;
        set2DSprite4(vif1Packet2, texture22, n7, n7, n6 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x9c)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n8 = Fader_Get(0x2a2fd8, langsetAlpha().row1Alpha);
        int vif1Packet3 = GetVif1Packet();
        int texture23 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n9 = frame + 0x60;
        set2DSprite4(vif1Packet3, texture23, n9, n9, n8 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0xd9)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n10 = Fader_Get(0x2a2fd8, langsetAlpha().row2Alpha);
        int vif1Packet4 = GetVif1Packet();
        int texture24 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n11 = frame + 0x60;
        set2DSprite4(vif1Packet4, texture24, n11, n11, n10 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x116)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n12 = Fader_Get(0x2a2fd8, langsetAlpha().row3Alpha);
        int vif1Packet5 = GetVif1Packet();
        int texture25 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n13 = frame + 0x60;
        set2DSprite4(vif1Packet5, texture25, n13, n13, n12 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x153)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n14 = Fader_Get(0x2a2fd8, langsetAlpha().row4Alpha);
        int vif1Packet6 = GetVif1Packet();
        int texture26 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n15 = frame + 0x60;
        set2DSprite4(vif1Packet6, texture26, n15, n15, n14 & 255);
    }

    // Fader::In(): a leaf (no calls).
    DC_FUNCTION(0x2451f0, "In__5FaderFv", int, Fader_In, (Pointer<Fader> self))
    {
        int level = self->level;
        if (level >= 128)
            return 1;
        self->level = level + 4;
        if (int(self->level) >= 129)
            self->level = 128;
        return 0;
    }

    // Fader::Out(): a leaf (no calls).
    DC_FUNCTION(0x245240, "Out__5FaderFv", int, Fader_Out, (Pointer<Fader> self))
    {
        int level = self->level;
        if (level <= 0)
            return 1;
        self->level = level - 4;
        return 0;
    }

    // Fader::Get(int): it calls fptosi.
    DC_FUNCTION(0x245270, "Get__5FaderFi", int, Fader_Get, (Pointer<Fader> self, int a1))
    {
        return fptosi(Float(int(self->level)) / 128.0f * Float(a1));
    }

    // MapJump(int, int): a leaf (no calls).
    DC_FUNCTION(0x141d30, "MapJump__Fii", void, MapJump, (int a0, int a1))
    {
        World &w = world();
        w.nextMapNo = a0;
        w.startEventNo = a1;
    }

    // LangsetLoop(): it calls sceVif1PkCall, sceVif1PkTerminate, Fader::In, LangsetProc, Fader::Out, LangsetDraw.
    DC_FUNCTION(0x244c70, "LangsetLoop__Fv", int, LangsetLoop, ())
    {
        World &w = world();
        int langsetProc = w.langsetProc;
        if (langsetProc == 2)
        {
            if (Fader_Out(0x2a2fd8))
            {
                w.languageCode = w.langsetCursor + 2;
                return 1;
            }
        }
        else if (langsetProc != 1)
        {
            if (!langsetProc && Fader_In(0x2a2fd8))
                w.langsetProc = 1;
        }
        else if (LangsetProc())
            w.langsetProc = 2;
        LangsetDraw();
        return 0;
    }
}
