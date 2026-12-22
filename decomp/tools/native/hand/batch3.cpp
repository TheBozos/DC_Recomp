//@ MenuLoop__Fv int ()
        World &w = world();
        constexpr uint32_t kPad = 0x1cbc540, kFont = 0x1ce7340, kNames = 0x251f50, kMarks = 0x2a1e98;
        const auto name = [](int row) { return int(*Pointer<uint32_t>(kNames + 4 * row)); };
        menuDebugFont().textLen = 0;
        if (!w.debugMenuStarted)
        {
            w.debugMenuCursor = 0;
            w.debugMenuStarted = 1;
        }
        int rows = 0;
        while (turn(*Pointer<int8_t>(uint32_t(name(rows))) != 0))
            rows++;
        // The pad: up and down move the cursor; on a row with a value, left and right change it (R1 and L1 by ten).
        const auto pressed = [](auto &value, int button, int change) {
            if (CGamePad_Down(kPad, button))
                value += change;
        };
        pressed(w.debugMenuCursor, 0x4000, 1);
        pressed(w.debugMenuCursor, 0x1000, -1);
        if (w.debugMenuCursor < 0)
            w.debugMenuCursor = 0;
        if (w.debugMenuCursor >= rows)
            w.debugMenuCursor = rows - 1;
        if (w.debugMenuCursor == 1)
        {
            pressed(w.debugMenuTown, 0x2000, 1);
            pressed(w.debugMenuTown, 0x8000, -1);
            if (w.debugMenuTown < 0)
                w.debugMenuTown = 0;
            if (w.debugMenuTown >= 5)
                w.debugMenuTown = 4;
        }
        if (w.debugMenuCursor == 2)
        {
            pressed(w.debugMenuFloor, 0x2000, 1);
            pressed(w.debugMenuFloor, 0x8000, -1);
            pressed(w.debugMenuFloor, 8, 10);
            pressed(w.debugMenuFloor, 4, -10);
            if (w.debugMenuFloor < 0)
                w.debugMenuFloor = 98;
            if (w.debugMenuFloor >= 99)
                w.debugMenuFloor = 0;
        }
        if (w.debugMenuCursor == 6)
        {
            pressed(w.debugMenuEvent, 0x2000, 1);
            pressed(w.debugMenuEvent, 0x8000, -1);
            pressed(w.debugMenuEvent, 8, 10);
            pressed(w.debugMenuEvent, 4, -10);
            if (w.debugMenuEvent < 0)
                w.debugMenuEvent = 2;
            if (w.debugMenuEvent >= 3)
                w.debugMenuEvent = 0;
        }
        if (w.debugMenuCursor == 7)
        {
            pressed(w.saveMenuMode, 0x2000, 1);
            pressed(w.saveMenuMode, 0x8000, -1);
            if (w.saveMenuMode < 0)
                w.saveMenuMode = 3;
            if (w.saveMenuMode >= 4)
                w.saveMenuMode = 0;
        }
        if (w.debugMenuCursor == 8)
        {
            pressed(w.languageCode, 0x2000, 1);
            pressed(w.languageCode, 0x8000, -1);
            if (int(w.languageCode) < 0)
                w.languageCode = 0;
            if (int(w.languageCode) >= 7)
                w.languageCode = 6;
        }
        // The text: the banner, then each row after its mark (the cursor's row has the other one).
        const auto print = [](auto... text) {
            const int count = sprintf(int(kFont + menuDebugFont().textLen + 0x1c), text...);
            menuDebugFont().textLen += count;
        };
        const auto mark = [&](int row) { return int(*Pointer<uint32_t>(kMarks + (row == w.debugMenuCursor ? 4 : 0))); };
        print(int(0x299540)); // "Dark Cloud Ver2.17 2001/05/11\n"
        print(int(0x299560), mark(0), name(0)); // "%s%s\n"
        print(name(1), mark(1), w.debugMenuTown + 1);
        print(name(2), mark(2), w.debugMenuFloor + 1);
        for (int row = 3; turn(row < 6); row++)
            print(int(0x299560), mark(row), name(row));
        print(name(6), mark(6), w.debugMenuEvent);
        print(name(7), mark(7), w.saveMenuMode);
        print(name(8), mark(8), int(w.languageCode));
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        CDebugFont_Draw(kFont);
        // The choice: circle or triangle (which one is noted).
        if (!CGamePad_Down(kPad, 0x20) && !CGamePad_Down(kPad, 0x10))
            return 0;
        w.debugMenuPickedAlt = 0;
        if (CGamePad_Down(kPad, 0x10))
            w.debugMenuPickedAlt = 1;
        w.mainOldMap = -1;
        w.nextMapNo = -1;
        CGamePad_AutoRepeatOff(kPad);
        w.mainDungeon = *Pointer<uint32_t>(0x251f80 + 4 * w.debugMenuCursor);
        w.mainMode = 2;
        if (w.debugMenuCursor == 1)
            w.mainSubMap = w.mainDungeon = w.debugMenuTown;
        if (w.debugMenuCursor == 2)
            w.mainSubMap = w.mainDungeon = w.debugMenuFloor + 11;
        if (w.debugMenuCursor == 6)
        {
            MapJump(*Pointer<uint32_t>(0x251fa8 + 4 * w.debugMenuEvent), *Pointer<uint32_t>(0x251fb8 + 4 * w.debugMenuEvent));
            return 1;
        }
        if (w.debugMenuCursor == 7)
        {
            w.mainMode = 13;
            return 1;
        }
        w.mapNo = w.mainDungeon;
        if (w.mainDungeon == 200)
        {
            w.mainDungeon = 0;
            w.mainMode = 9;
        }
        if (w.mainDungeon == 800)
        {
            w.mapNo++;
            w.mainDungeon = 0;
            strcpy(0x1cbc440, 0x2993e0); // "title"
            w.mainMode = 1;
        }
        if (w.mainDungeon == 400)
        {
            w.mainDungeon = 0;
            w.mainMode = 5;
        }
        return 1;

//@ CharaChangeInitToGL__FP1i int (Address buffer, int chara)
        // The path, the texture path, the file's name (each the original's size), the last file's size.
        Frame<0xe0> frame;
        World &w = world();
        const uint32_t path = frame + 0x20, name = frame + 0x60, texture = frame + 0xa0, effect = frame + 0xb0, size = frame + 0xdc;
        constexpr uint32_t kChara = 0x1d9eee0;
        // The buffer past a file read at `start`: aligned after its size.
        const auto past = [&](uint32_t start) { return start + ((int(*Pointer<uint32_t>(size)) >> 4) << 4) + 16; };
        w.charaChangeStart = buffer.address;
        w.charaChangeChara = uint16_t(chara);
        GetCharaChangeReadCharaFilePath(kChara, chara);
        w.charaChangeStart = MenuCalcBufAlignment(w.charaChangeStart);
        w.charaChangeFile = w.charaChangeStart;
        StartReadBG();
        LoadFileBG(kChara, w.charaChangeFile, size);
        w.charaChangeWeapon0 = past(w.charaChangeFile);
        w.charaChangeWeapon0 = MenuCalcBufAlignment(w.charaChangeWeapon0);
        // Its three weapon models, each after the last; the third is the one it holds.
        const auto held = [&](int c) {
            const int slot = Pointer<CDngStatusData>(w.dunStatus)->weaponSlots[c];
            return Pointer<WeaponHave>(w.dunStatus + c * 0xaa8 + int8_t(slot) * 0xf8 + 0x450c);
        };
        const auto load = [&](int weapon, uint32_t from, uint32_t &next) {
            BtGetWeaponNamePath2(name, texture, chara, weapon);
            strcpy(path, 0x29e0b0);
            strcat(path, name);
            LoadFileBG(path, from, size);
            next = past(from);
            next = MenuCalcBufAlignment(next);
        };
        load(0, w.charaChangeWeapon0, w.charaChangeWeapon1);
        load(1, w.charaChangeWeapon1, w.charaChangeWeapon2);
        const int first = *Pointer<uint32_t>(0x293960 + 4 * chara), weapon = int16_t(held(chara)->weaponId) - first;
        load(weapon < 0 ? 0 : weapon, w.charaChangeWeapon2, w.wepEffectBuffer);
        if (!w.dunStatus)
        {
            printf(0x29e120);
            return -1;
        }
        // The held weapon's effect.
        w.wepEffectPointer = Get_Main_EffectPtr(w.charaChangeChara, int8_t(held(w.charaChangeChara)->element)).address;
        sprintf(int(effect), 0x29ddb0, int(w.wepEffectPointer));
        LoadFileBG(effect, w.wepEffectBuffer, size);
        return 1;

//@ OpC_SoundProcess__Fv void ()
        Frame<0x90> frame;
        World &w = world();
        // A static's first use.
        const auto first = [&](int n, uint32_t value) {
            if (!w.opCSoundStarted[n])
            {
                w.opCSound[n] = value;
                w.opCSoundStarted[n] = 1;
            }
        };
        first(0, Float(40).bits);
        first(1, 0);
        // The dance's music, 63 frames into step 58.
        if (!w.opCMusicStarted)
        {
            w.opCSound[0] = Float(40).bits;
            if (int(opScript().step) >= 58)
                w.opCMusicCount++;
            if (w.opCMusicCount == 63)
            {
                w.opBgmStop = 0;
                OpBgmPlay();
            }
        }
        // Step 70's sequence, once.
        first(2, 0);
        if (opScript().step != 70)
            w.opCSound[2] = 0;
        else if (!w.opCSound[2])
        {
            CSound_SQ_Play(0x2a252c, 1, 0);
            w.opCSound[2] = 1;
        }
        // The fires, until step 69.
        const auto fire = [&](int n, Float near, Float far, int sound) {
            const uint32_t point = frame + 0x20 + 0x10 * n;
            *Pointer<Quad>(point) = *Pointer<Quad>(0x1dda510 + 0x10 * n);
            OpSetVolPanSE(point, near, far, 15, 16, sound);
        };
        if (int(opScript().step) < 69)
        {
            fire(0, 50.0f, 500.0f, 0x15);
            fire(1, 50.0f, 500.0f, 0x16);
            fire(2, 100.0f, 300.0f, 0x18);
        }
        // From step 70, the sounds of a table by the frame: a sound's three numbers, then its frame.
        if (!w.opPause && int(opScript().step) >= 70)
            w.opCSoundFrame++;
        for (int i = 0; turn(i < 43); i++)
        {
            const Pointer<uint32_t> cue(0x1dda540 + 24 * i);
            if (w.opCSoundFrame == cue[3])
                OpPlayVolSE(cue[0], cue[1], cue[2], 1.0f);
        }
        // The steps: a point and its character's motion frame; a foot down between either pair of frames.
        struct Steps
        {
            uint32_t point, motionFrame;
            float left[2], right[2], far;
        };
        static constexpr Steps kSteps[4] = {{0x1dfc180, 0x1dfc460, {73, 75}, {83, 85}, 400},
                                            {0x1dfc180, 0x1dfc460, {258, 260}, {268, 270}, 400},
                                            {0x1dfe4e0, 0x1dfe7c0, {123, 125}, {133, 135}, 300},
                                            {0x1dfd330, 0x1dfd610, {33, 35}, {43, 45}, 300}};
        const auto walk = [&](int n, bool grass) {
            const Steps &s = kSteps[n];
            const uint32_t point = frame + 0x50 + 0x10 * n;
            first(3 + n, 0);
            sceVu0CopyVector(point, s.point);
            const Float now(fptosi(asFloat(*Pointer<uint32_t>(s.motionFrame))));
            uint32_t &wait = w.opCSound[3 + n]; // (four frames between two steps)
            if (wait)
            {
                wait--;
                return;
            }
            if (now > s.left[0] && now < s.left[1])
                OpPlayVolPanSE(point, 10.0f, s.far, 14, 21, grass ? 0x20 : 0x14);
            else if (now > s.right[0] && now < s.right[1])
                OpPlayVolPanSE(point, 10.0f, s.far, 14, 21, grass ? 0x21 : 0x15);
            else
                return;
            wait = 4;
        };
        const auto dancer = [&] { return Member(CCharacter, motionFrame, uint32_t(0x1e09bc0 + 0x11b0 * w.opDancerScene)); };
        bool grass = false;
        if (opScript().step == 58 && dancer() < 80.0f)
            grass = true;
        if (opScript().step == 67 && dancer() > 45.0f)
            grass = true;
        if (opScript().step == 67 && dancer() > 70.0f)
            grass = false;
        if (opScript().actors[11].motion == 2 || opScript().actors[11].motion == 7)
            walk(0, grass);
        if (opScript().actors[11].motion == 5)
            walk(1, false);
        if (opScript().actors[13].on)
            walk(2, false);
        if (opScript().act == 6 && opScript().actors[12].on)
            walk(3, false);

//@ MotionProc2__FP6CFrameP14tagMOTION_TYPEP12tagFRAME_INFP8Mot_List int (Address frames, Address type, Pointer<FrameInf> inf, Pointer<MotionKeyList> list)
        Frame<0xa0> frame;
        // The bones' matrices made, the parent's matrix and its inverse, the model's.
        constexpr uint32_t kBones = 0x1cecf00, kParent = 0x1cf8a80, kParentInverse = 0x1cf8ac0, kModel = 0x1cf8b00, kModelPos = 0x1cf8b30;
        World &w = world();
        const auto bone = [&](uint32_t n) { return Pointer<FrameInf>(inf.address + n * 0xd0); };
        // A frame's two matrices in its FrameInf: the model's and the parent's at the bind pose.
        const auto modelOf = [&](uint32_t n) { return int(bone(n).address + 0x50); };
        const auto parentOf = [&](uint32_t n) { return int(bone(n).address + 0x90); };
        if (list->kind == 200)
            return list->next.address;
        const uint32_t parentFrame = frames.address + list->parentFrame * 0x270;
        if (list->parentFrame == bone(list->frame)->parent)
        {
            // The skeleton's root: the model's vertices, the bones' matrices, both matrices from one.
            const Pointer<CFrameVu1> root(frames.address + list->frame * 0x270);
            const Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(root));
            const uint32_t data = callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address));
            w.motionBase = data + *Pointer<uint32_t>(data + 0x10);
            if (bone(list->frame)->boneQuads > 3000)
                printf(0x299a40, int(bone(list->frame)->boneQuads), 3000);
            memcpy(kBones, bone(list->frame)->bones, bone(list->frame)->boneQuads << 4);
            sceVu0UnitMatrix(kParent);
            sceVu0UnitMatrix(kModel);
            sceVu0InversMatrix(kParentInverse, bone(list->frame).address + 0x10);
            root->frame.attr.visualDirty = 1;
            sceVu0UnitMatrix(modelOf(list->parentFrame));
            sceVu0UnitMatrix(parentOf(list->parentFrame));
        }
        else
        {
            const uint32_t local = frame + 0x40, position = frame + 0x80;
            const auto parent = [&] { return bone(list->parentFrame)->parent; };
            sceVu0CopyMatrix(local, parentFrame + 0x1d0);
            MulMatrix(kParent, parentOf(parent()), local);
            MulMatrix(kModel, modelOf(parent()), *Pointer<uint32_t>(type.address) + (list->parentFrame << 6));
            sceVu0CopyMatrix(modelOf(list->parentFrame), kModel);
            sceVu0CopyMatrix(parentOf(list->parentFrame), kParent);
            sceVu0CopyVector(position, kModelPos);
            sceVu0InversMatrix(kModel, kModel);
            sceVu0CopyVector(kModelPos, position);
        }
        // A vertex moved, on VU0: `bind`, taken back through the model's matrix and the parent's, less itself, times its
        // weight; then through the parent's inverse to where the model's vertices are.
        const auto move = [&](uint32_t bind, uint32_t weight, uint32_t made, uint32_t to) {
            R5900Context *ctx = g_machine.ctx;
            auto &vf = ctx->vu0_vf;
            auto &acc = ctx->vu0_acc;
            loadVector(vf[4], kModel + 0x30);
            loadVector(vf[10], bind);
            loadVector(vf[1], kModel);
            loadVector(vf[2], kModel + 0x10);
            loadVector(vf[3], kModel + 0x20);
            vu0::sub(ctx, vf[15], vf[10], vf[4], 14);
            vu0::add(ctx, vf[15], vf[0], vu0::bc(vf[0], 0), 1);
            loadVector(vf[5], kParent);
            loadVector(vf[6], kParent + 0x10);
            loadVector(vf[7], kParent + 0x20);
            loadVector(vf[8], kParent + 0x30);
            vu0::mul(ctx, acc, vf[1], vu0::bc(vf[15], 0), 15);
            vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[15], 1), 15);
            vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[15], 2), 15);
            vu0::madd(ctx, acc, acc, vf[4], vu0::bc(vf[15], 3), 15);
            vu0::msub(ctx, vf[15], acc, vf[4], vu0::bc(vf[0], 3), 14);
            vu0::add(ctx, vf[15], vf[0], vu0::bc(vf[0], 0), 1);
            loadVector(vf[9], weight);
            loadVector(vf[11], made);
            vu0::mul(ctx, acc, vf[5], vu0::bc(vf[15], 0), 15);
            vu0::madd(ctx, acc, acc, vf[6], vu0::bc(vf[15], 1), 15);
            vu0::madd(ctx, acc, acc, vf[7], vu0::bc(vf[15], 2), 15);
            vu0::madd(ctx, acc, acc, vf[8], vu0::bc(vf[15], 3), 15);
            vu0::msub(ctx, vf[15], acc, vf[10], vu0::bc(vf[0], 3), 14);
            vu0::mul(ctx, acc, vf[11], vu0::bc(vf[0], 3), 15);
            loadVector(vf[20], kParentInverse);
            loadVector(vf[21], kParentInverse + 0x10);
            loadVector(vf[22], kParentInverse + 0x20);
            loadVector(vf[23], kParentInverse + 0x30);
            vu0::madd(ctx, vf[11], acc, vf[15], vu0::bc(vf[9], 0), 14);
            storeVector(vf[11], made);
            vu0::mul(ctx, acc, vf[20], vu0::bc(vf[11], 0), 15);
            vu0::madd(ctx, acc, acc, vf[21], vu0::bc(vf[11], 1), 15);
            vu0::madd(ctx, acc, acc, vf[22], vu0::bc(vf[11], 2), 15);
            vu0::madd(ctx, vf[16], acc, vf[23], vu0::bc(vf[11], 3), 15);
            storeVector(vf[16], to);
        };
        // Each key: a vertex and its weight, a percentage.
        for (uint32_t i = 0; turn(i < list->keyCount); i++)
        {
            const Pointer<MotionKey> key(list->keys + (i << 5));
            const uint32_t at = key->frame << 4;
            *Pointer<uint32_t>(frame + 0x90) = (0.01f * key->value[0]).bits;
            move(bone(list->frame)->bones + at, frame + 0x90, kBones + at, w.motionBase + at);
        }
        return list->next.address;
//@ OpeningInit__Fv void ()
        constexpr uint32_t kCamera = 0x1e095e0, kFade = 0x1e0e5b0;
        World &w = world();
        wait_now_loading_vsync();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab010, 0x1d4c);
        w.opMessages = CDataAlloc2_1_Alloc(0x2ab010, 0x10d8);
        SetDataBuffer(0x1defe00, 0x3dc48);
        SetDataBuffer(0x1defe40, 0xfde8);
        SetDataBuffer(0x1defe60, 0x4fd58);
        SetDataBuffer(0x1defe80, 0x3a98);
        SetDataBuffer(0x1defe90, 0x3a98);
        SetDataBuffer(0x1defea0, 0x3a98);
        SetDataBuffer(0x1defed0, 0x3a98);
        w.opSceneBuffer = CDataAlloc2_1_Alloc(0x1defed0, 0x3a98);
        SetDataBuffer(0x1defeb0, 0x26f0c);
        SetDataBuffer(0x1defec0, 0x7530);
        SetDataBuffer(0x2ab030, 0x56ab8);
        SetPacketReadBuffer(0x9c40, 0x42a68);
        // The camera, on no frame: at the origin, its target 80 away.
        CCamera_SetRef3(kCamera, 0, 0.0f, 0.0f, 0.0f);
        CCamera_SetPos2(kCamera, 0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_SetDistance(kCamera, 80.0f);
        CCameraFollow_SetHeight(kCamera, 0.0f);
        CCameraFollow_SetFollow(kCamera, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(kCamera, 0);
        CCamera_SetSpeed(kCamera, 0.0f);
        MGSetRenderInfo(800.0f, 6.0f, 65535.0f);
        wait_now_loading_vsync();
        CScript_Load(0x1de1b00, 0x1ddbf90);
        wait_now_loading_vsync();
        LoadMessage();
        wait_now_loading_vsync();
        LoadScene();
        wait_now_loading_vsync();
        OpA_InitProcess();
        w.opMotionPaused = 0;
        w.opDancerScene = 0;
        w.opSceneSlot = 0;
        w.opSceneIndex = 3;
        w.opSceneState = 2;
        w.opSceneRead = 0;
        w.opPause = 0;
        w.opEnding = 0;
        w.opEndFrames = 0;
        w.opBgmMode = 0;
        w.opBgmIndex = 0;
        w.opBgmCue = 127;
        CDispFade_FadeInit(kFade, 128.0f);
        CDispFade_FadeOutStart(kFade, 128.0f, 0);
