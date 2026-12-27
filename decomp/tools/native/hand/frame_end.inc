//= main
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

    //~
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
//= MGEndFrame__Fv
    namespace
    {
        // The horizontal lines a part of the frame took, in hundredths of a field (262 lines): a debug print's, removed.
        void lineTime(int lines)
        {
            Float count = lines;
            if (lines < 0) // (as unsigned)
            {
                const Float half = int(uint32_t(lines) >> 1 | (lines & 1));
                count = half + half;
            }
            fptodp(Float(100.0f) * (count / 262.0f));
        }

        void beforeWait()
        {
            World &w = world();
            if (!w.frameCountInit)
            {
                w.frameCount = 1;
                w.frameCountInit = 1;
            }
            if (!w.oldVCountInit)
            {
                w.oldVCount = 0;
                w.oldVCountInit = 1;
            }
            if (w.frameCount == 0)
                lineTime(-int(w.hCount));
            // (the port's: its visibility queries answered, in place of the original's depth read back from the GS)
            bozo_native_instruction(g_machine.ram, g_machine.ctx, g_machine.rt, 0x12d268);
            Pointer<uint32_t> late(0x2a2404); // a field ended before the frame did
            *late = 0;
            if (w.oldVCount != uint64_t(int64_t(int(w.vcount))))
                *late = 1;
            if (w.mgWaitVSync)
                w.oldVCount = int(w.vcount);
        }

        void afterWait()
        {
            World &w = world();
            w.oldVCount = int(w.vcount);
            if (!w.captureInit)
            {
                w.capture = 0;
                w.captureInit = 1;
            }
            if (!w.captureStartInit)
            {
                w.captureStart = 0;
                w.captureStartInit = 1;
            }
            if (w.capture && *Pointer<uint32_t>(0x2a23c8))
            {
                StoreImage();
                w.capture = 0;
            }
            if (w.frameCount == 0)
                lineTime(0);
            w.frameCount++;
            if (int(w.frameCount) > 60)
                w.frameCount = 0;
            if (!w.captureFrameInit)
            {
                w.captureFrame = 0;
                w.captureFrameInit = 1;
            }
            w.captureFrame++;
            Pointer<uint32_t> field(0x2a23b0); // the buffer drawn next
            *field = *field == 0;
        }
    }

    //~
    // It waits for the field's end, where a save state is taken: it goes on from there, its frame the original's.
    DC_ROUTINE(0x12d100, "MGEndFrame__Fv", calls, none)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        if (call.from != 0x12d494)
        {
            call.open(0x60, saves);
            native(call, beforeWait);
            call.ctx->r[4].sd[0] = static_cast<int32_t>(world().oldVCount);
            if (call.callGuest(8, 0x12d070, 0x12d494)) // WaitVSync
                return;
        }
        native(call, afterWait);
        call.close(0x60, saves);
    }
    DC_RESUMES(0x12d100, 0x12d494);
