//@ PlayTimeCount__Fi void (int)
        if (world().playTimeCounting)
            CSaveData_AddPlayTime(world().saveDataPtr, 1);
//@ run_event_check__Fv int ()
        const World &w = world();
        return w.gotoDungeon || w.gotoMenu || w.edFadeEventPending || w.edEventFlag4 || EdSystemMesCheck() || EdCheckItemOver();
//@ SndInitialize__Fiiii void (int, int, int, int)
        World &w = world();
        w.sndReadBuffer = w.readBuffer;
        SndBgmInit();
        SndAmbientInit();
        SndSeSeqInit();
        w.sndSetNo = -1;
        w.sndVoiceNo = -1;
        w.sndSetDirty = 0;
        w.ambientNo = -1;
        w.ambientVol = -1;
        w.sndSPSeNo = -1;
        w.sndSeMapTable = -1;
        w.sndSeBankTable = -1;
        for (const Bank *bank : {&kBgm, &kSet, &kVoice})
        {
            w.*bank->bgNo = -1;
            w.*bank->bgTo = 0;
            *Pointer<char>(bank->name) = 0;
        }
//@ SetSoundFile__FiPUiPc void (int no, Address pack, Pointer<signed char> name)
        World &w = world();
        const int sound = 0x2a252c;
        CSound_LoadSoundFileFromPack(sound, name, pack);
        for (int channel : {15, 14, 10, 13, 12})
            CSound_SetVol(sound, channel, 256);
        w.sndSetNo = no;
        w.sndSetDirty = 0;
        w.ambientNo = -1;
        SndStopAllSe();
        // The info file's name: the set's, its extension replaced.
        Local<SetSoundFileFrame> frame;
        const uint32_t infoName = (&frame).address + uint32_t(offsetof(SetSoundFileFrame, infoName));
        const uint32_t infoSize = (&frame).address + uint32_t(offsetof(SetSoundFileFrame, infoSize));
        const uint32_t soundInfo = (&frame).address + uint32_t(offsetof(SetSoundFileFrame, info));
        Pointer<signed char> to(infoName);
        while (turn(*name != 0))
        {
            if (*name == '.')
                break;
            *to = *name;
            ++name;
            ++to;
        }
        *to = 0;
        strcat(infoName, 0x299f80);
        const int info = GetPackFile2(pack, infoName, infoSize);
        if (!info)
            return;
        LoadSoundInfo(soundInfo, info, frame->infoSize);
        CSound_SetReverb(sound, 1, frame->info.reverbMode, frame->info.reverbDepth);
        w.sndSeBankTable = frame->info.seBankTable;
        w.sndSeMapTable = frame->info.seMapTable;
//@ Step__13CHitPointMarkFv void (Address self)
        int &shown = *Pointer<int>(self.address + 0x18), &blink = *Pointer<int>(self.address + 0x14);
        int &timer = *Pointer<int>(self.address + 0x10);
        if (!shown)
            return;
        if (timer % 4 == 0)
            blink ^= 1;
        if (timer == 0)
            shown = 0;
        else
            --timer;
//@ GetPos__9CEditAreaFP11CVector3<f>iii void (Address self, Pointer<float> out, int x, int y, int z)
        const Pointer<float> origin(self.address + 0x10), size(self.address + 0x20);
        out[0] = float(Float(origin[0]) + Float(x) * size[0]);
        out[1] = float(Float(origin[1]) + Float(y) * size[1]);
        out[2] = float(Float(origin[2]) + Float(z) * size[0]);
//@ GetPos__9CEditAreaFP11CVector3<i>fff void (Address self, Pointer<int> out, Float x, Float y, Float z)
        // The cell a point is in: across, half a cell over.
        const Pointer<float> origin(self.address + 0x10), size(self.address + 0x20);
        const Float half = 0.1f;
        x = x - origin[0] + half;
        y = y - origin[1];
        z = z - origin[2] + half;
        out[0] = fptosi(x / size[0]);
        out[1] = fptosi(y / size[1]);
        out[2] = fptosi(z / size[0]);
//@ RotMatrixY__FPA4_ff void (Pointer<Mat4> m, Float angle)
        *Pointer<Mat4>(m.address & ~15u) = Mat4{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
        const Float cosine = Cosf(angle);
        m->row[2].z = float(cosine);
        m->row[0].x = float(cosine);
        const Float sine = Sinf(angle);
        m->row[2].x = float(sine);
        m->row[0].z = float(-sine);
//@ QuatToMat__FPfPA4_f void (Pointer<float> q, Pointer<float> m)
        const Float w = q[0], x = q[1], y = q[2], z = q[3];
        const Float x2 = x + x, y2 = y + y, z2 = z + z;
        const Float xx = x * x2, xy = x * y2, xz = x * z2, yy = y * y2, yz = y * z2, zz = z * z2;
        const Float wx = w * x2, wy = w * y2, wz = w * z2;
        m[0] = float(1.0f - (yy + zz)), m[4] = float(xy - wz), m[8] = float(xz + wy), m[12] = 0.0f;
        m[1] = float(xy + wz), m[5] = float(1.0f - (xx + zz)), m[9] = float(yz - wx), m[13] = 0.0f;
        m[2] = float(xz - wy), m[6] = float(yz + wx), m[10] = float(1.0f - (xx + yy)), m[14] = 0.0f;
        m[3] = m[7] = m[11] = 0.0f, m[15] = 1.0f;
//@ SearchFrame__6CFrameFPc int (Pointer<decomp::CFrame> self, Address name)
        if (StrCmp(self.address + 0x118, name))
            return self.address;
        for (Pointer<decomp::CFrame> child = self->child; turn(bool(child)); child = child->brother)
            if (int found = CFrame_SearchFrame(child, name).address)
                return found;
        return 0;
//@ EffectMacroStep__FPf void (Address position)
        World &w = world();
        sceVu0CopyVector(0x266920, int(position.address));
        ++w.effectFrame;
        w.effectSmokeTex = CTextureManager_GetTexture2(0x1c75870, 0x29a108, -1).address;
        w.effectSprayTex = CTextureManager_GetTexture2(0x1c75870, 0x29a110, -1).address;
        w.effectHamonTex = CTextureManager_GetTexture2(0x1c75870, 0x29a118, -1).address;
//@ Check_Point_Poly3_XYZ__FPfPfPfPfPf int (int p, int a, int b, int c, int normal)
        // Seen along the normal, the three edges' cross products with p all point its way, or all the other
        // (a zero counts for both).
        Frame<0x100> frame;
        const int fromA = frame + 0x70, fromB = frame + 0x80, fromC = frame + 0x90;
        const int ab = frame + 0xa0, bc = frame + 0xb0, ca = frame + 0xc0;
        const int crossA = frame + 0xd0, crossB = frame + 0xe0, crossC = frame + 0xf0;
        sceVu0SubVector(fromA, p, a);
        sceVu0SubVector(fromB, p, b);
        sceVu0SubVector(fromC, p, c);
        sceVu0SubVector(ab, b, a);
        sceVu0SubVector(bc, c, b);
        sceVu0SubVector(ca, a, c);
        sceVu0OuterProduct(crossA, ab, fromA);
        sceVu0OuterProduct(crossB, bc, fromB);
        sceVu0OuterProduct(crossC, ca, fromC);
        const Float sideA = sceVu0InnerProduct(crossA, normal);
        const Float sideB = sceVu0InnerProduct(crossB, normal);
        const Float sideC = sceVu0InnerProduct(crossC, normal);
        if (!(sideA < 0.0f) && !(sideB < 0.0f) && !(sideC < 0.0f))
            return 1;
        return sideA <= 0.0f && sideB <= 0.0f && sideC <= 0.0f;
//@ IntersectionPoint_line_poly3__FPfPfPfPfPfPfPf int (int p, int q, int a, int b, int c, int normal, int out)
        // out = p + (q - p) * t, where t = n.(a - p) / n.(q - p); a parallel line meets nothing.
        Frame<0xc0> frame;
        const int direction = frame + 0x80, toA = frame + 0x90, toB = frame + 0xa0, toC = frame + 0xb0;
        sceVu0SubVector(direction, q, p);
        sceVu0SubVector(toA, a, p);
        sceVu0SubVector(toB, b, p);
        sceVu0SubVector(toC, c, p);
        const Float toPlane = -sceVu0InnerProduct(normal, toA);
        const Float along = sceVu0InnerProduct(normal, direction);
        if (along == 0.0f)
            return 0;
        sceVu0ScaleVector(out, direction, -toPlane / along);
        sceVu0AddVector(out, out, p);
        return Check_Point_Poly3_XYZ(out, a, b, c, normal);
//@ AtoraTexInfoGet__Fv void ()
        World &w = world();
        const int textures = 0x1c75870, any = -1;
        w.atoraCompleteTexture = CTextureManager_GetTexture2(textures, 0x29ea08, any).address;
        w.atoraPlateTexture = CTextureManager_GetTexture2(textures, 0x29ea18, w.atoraPartsBlock).address;
        w.atoraHoleGray = CTextureManager_GetTexture2(textures, 0x29ea20, w.atoraPartsBlock).address;
        w.atoraHoleGold = CTextureManager_GetTexture2(textures, 0x29ea30, w.atoraPartsBlock).address;
        w.atoraTipTexture = CTextureManager_GetTexture2(textures, 0x29ea40, w.atoraPartsBlock).address;
        w.atoraPersonTexture = CTextureManager_GetTexture2(textures, 0x29ea48, w.atoraPartsBlock).address;
        w.atoraVilTag = CTextureManager_GetTexture2(textures, 0x29ea58, w.atoraVillageBlock).address;
        w.atoraVilName = CTextureManager_GetTexture2(textures, 0x29ea60, w.atoraVillageBlock);
//@ EBInitIntro__Fv void ()
        World &w = world();
        const int textures = 0x1c75870;
        w.editButtonTexture = CTextureManager_GetTexture2(textures, 0x29a1d0, -1).address;
        if (!w.editButtonTexture)
            return;
        w.ebOkTexture = CTextureManager_GetTexture2(textures, 0x29a1d8, -1).address;
        if (!w.ebOkTexture)
            return;
        w.ebIntroFrame = 0;
        w.ebIntro = 1;
        *Pointer<IntRect>(0x1d18f60) = IntRect{640, 0, 0, 448};
//@ FishingLoadFish__FiP14CDataAlloc2<1>i void (int spot, Address alloc, int textureGroup)
        World &w = world();
        w.fishDrawAll = spot != 3;
        w.fishingFish = Pointer<CFish>(game_construct_new_array(operator_new_array(0xd870, CDataAlloc2_1_Alloc(alloc, 0xd8c)), 0x1a8dc0, 0, 0x2410, 6));
        w.fishingTextureGroup = textureGroup;
        w.fishingFishCount = spot == 0 || spot == 4 ? 4 : 5;
        // The rare fish: one draw in so many, by the time of day.
        int rare = 30;
        switch (EdGetTime(CSaveData_GetNowTime(w.saveDataPtr)))
        {
        case 0: rare = 50; break;
        case 1: rare = 20; break;
        case 2: rare = 35; break;
        case 3: rare = 25; break;
        }
        LoadFile(0x29b4a0, w.readBuffer, 0); // "chara/f00s.chr"
        for (int i = 0; turn(i < w.fishingFishCount); ++i)
        {
            int kind = -1;
            const int drawn = rand();
            switch (spot)
            {
            case 0:
                switch (fptosi(Float(3.99999f) * rnd()))
                {
                case 0: kind = 1; break;
                case 1: kind = 2; break;
                case 2: kind = 6; break;
                case 3: kind = 7; break;
                }
                break;
            case 1:
            {
                const int percent = fptosi(100.0f * rnd());
                kind = percent < 35 ? 1 : percent < 70 ? 4 : percent < 80 ? 9 : percent < 100 ? 10 : -1;
                break;
            }
            case 2:
                if (drawn % rare)
                    kind = drawn % 3 == 0 ? 2 : drawn % 3 == 1 ? 4 : 6;
                else
                    kind = rand() % 5 == 0 ? 17 : 5;
                break;
            case 3:
            {
                const int percent = drawn % 100;
                kind = percent < 20 ? 0 : percent < 40 ? 3 : percent < 60 ? 11 : percent < 80 ? 12 : 13;
                break;
            }
            case 4:
                if (drawn % rare)
                {
                    const int percent = drawn % 100;
                    kind = percent < 40 ? 14 : percent < 70 ? 15 : 16;
                }
                else
                    kind = rand() % 5 == 0 ? 17 : 5;
                break;
            }
            LoadFish(w.fishingFish + i, kind, textureGroup, alloc, i > 0);
        }
//@ EdFadeInOut__Fv void ()
        World &w = world();
        if (!w.edFadeDir)
            return;
        const Pointer<float> colour(0x1d3d1c0); // red, green, blue, alpha: 0..128
        const int red = fptosi(colour[0]);
        const int green = fptosi(colour[1]);
        const int blue = fptosi(colour[2]);
        const int alpha = fptosi(colour[3]);
        if (w.edFadeDir > 0)
        {
            colour[3] = float(Float(colour[3]) - w.edFadeStep);
            if (Float(colour[3]) <= 0.0f)
            {
                colour[3] = 0;
                w.edFadeDir = 0;
                w.edFadeDone = 1;
            }
        }
        else
        {
            colour[3] = float(Float(colour[3]) + w.edFadeStep);
            if (!(Float(colour[3]) < 128.0f))
            {
                colour[3] = 128.0f;
                w.edFadeDone = 1;
            }
        }
        // The screen in tiles, 64 x 32 each (in sixteenths of a pixel).
        Local<IntRect> tile;
        for (int x = 0; turn(x < 640); x += 64)
            for (int y = 0; turn(y < 224); y += 32)
            {
                *tile = IntRect{uint32_t(x << 4), uint32_t(y << 4), 1024, 512};
                MGFillBox(&tile, red & 255, green & 255, blue & 255, alpha & 255);
            }
//@ LoadSndTxt__Fv void ()
        const int sound = 0x2a252c;
        Frame<0xbba0> frame;
        const int buffer = (frame + 0x20 + 63) & ~63;
        CSound_LoadSeInf(sound, 0x299360, buffer);
        CSound_LoadSqInf(sound, 0x299380, buffer);
        SndInitSeTable();
//@ EdSaveFrameImage__F8CTexture void (Address texture)
        const Pointer<Quad> from(texture.address), to(0x1d19aa0);
        Quad image[5];
        int i = 0;
        do
            image[i] = from[i];
        while (turn(++i < 5));
        world().saveFrameImage = 1;
        i = 0;
        do
            to[i] = image[i];
        while (turn(++i < 5));
//@ QuatSlerp__FPfPffPf void (Pointer<float> from, Pointer<float> to, Float t, Pointer<float> out)
        // Quaternions are w, x, y, z; both come out of this with w negated.
        from[0] = -from[0];
        to[0] = -to[0];
        Float x = to[1], y = to[2], z = to[3], w = to[0];
        Float cosine = Float(from[3]) * z + (Float(from[1]) * x + Float(from[2]) * y) + Float(from[0]) * w;
        if (cosine < 0.0f) // the short way round
            cosine = -cosine, x = -x, y = -y, z = -z, w = -w;
        Float fromWeight = 1.0f - t, toWeight = t;
        if (!(1.0f - cosine <= 0.001f))
        {
            const Float angle = acosf(cosine);
            const Float scale = 1.0f / sinf(angle);
            fromWeight = scale * sinf((1.0f - t) * angle);
            toWeight = scale * sinf(t * angle);
        }
        out[1] = float(fromWeight * from[1] + toWeight * x);
        out[2] = float(fromWeight * from[2] + toWeight * y);
        out[3] = float(fromWeight * from[3] + toWeight * z);
        out[0] = float(fromWeight * from[0] + toWeight * w);
//@ AtoraTextureEnter__Fv int ()
        World &w = world();
        const int textures = 0x1c75870;
        Frame<0x60> frame;
        // The load record (its two entries' block numbers and the first's data filled in), then the file's name.
        const Pointer<Quad> record(frame + 0x20), from(0x293e70);
        int i = 0;
        do
            record[i] = from[i];
        while (turn(++i < 2));
        *Pointer<uint32_t>(frame + 0x40) = *Pointer<uint32_t>(0x293e90);
        Member(TextureFileEntry, slot, frame + 0x24) = w.atoraPartsBlock;
        Member(TextureFileEntry, slot, frame + 0x30) = w.atoraPartsBlock;
        const Pointer<ReadBGRequest> file(GetReadBGFile(0));
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x293ea0);
        sprintf(int(frame + 0x50), int(frame + 0x50), *Pointer<int16_t>(kTown) + 1);
        Member(TextureFileEntry, name, frame + 0x2c) = GetPackFile2(file->data, frame + 0x50, 0);
        CTextureManager_DeleteTextureBlock(textures, w.atoraPartsBlock);
        CTextureManager_LoadTextureBlockEX(textures, -1, frame + 0x20);
        w.atoraCompleteTexture = CTextureManager_GetTexture2(textures, 0x29ea08, -1).address;
        w.atoraPlateTexture = CTextureManager_GetTexture2(textures, 0x29ea18, w.atoraPartsBlock).address;
        w.atoraHoleGray = CTextureManager_GetTexture2(textures, 0x29ea20, w.atoraPartsBlock).address;
        w.atoraHoleGold = CTextureManager_GetTexture2(textures, 0x29ea30, w.atoraPartsBlock).address;
        w.atoraTipTexture = CTextureManager_GetTexture2(textures, 0x29ea40, w.atoraPartsBlock).address;
        w.atoraPersonTexture = CTextureManager_GetTexture2(textures, 0x29ea48, w.atoraPartsBlock).address;
        return 1;
//@ setTexScroll__Fv@0x1dc3880 void ()
        World &w = world();
        const Float position = w.titleScroll2;
        w.titleScroll2 = position < 126.0f ? position + 0.5f : Float(0.0f);
        w.titleScroll2Offset = fptosi(w.titleScroll2);
        const Pointer<CTexture> source(CTextureManager_GetTexture2(kTextures, 0x1ddf9d8, -1));
        const Pointer<CTexture> target(CTextureManager_GetTexture2(kTextures, 0x1ddf9e0, -1));
        if (!source || !target)
            return;
        const auto base = [](Pointer<CTexture> t) { return int(t->tex0 & 0x3fff); };
        const auto width = [](Pointer<CTexture> t) { return int(t->tex0 >> 14 & 0x3f); };
        const int fromBase = base(source), fromWidth = width(source), toBase = base(target), toWidth = width(target);
        Local<IntRect> columns;
        if (const uint32_t x = w.titleScroll2Offset; x != 128)
        {
            *columns = {x, 0, 128 - x, 128};
            MoveImageTest(0, toBase, toWidth, 0x13, &columns, fromBase, fromWidth, 0x13, 0, 0, 0);
        }
        if (const uint32_t x = w.titleScroll2Offset; x != 0)
        {
            *columns = {0, 0, x, 128};
            MoveImageTest(0, toBase, toWidth, 0x13, &columns, fromBase, fromWidth, 0x13, 128 - x, 0, 0);
        }
//@ AtraLight__Fv void ()
        World &w = world();
        CCharacter &atra = opChara(g_machine.ram, 2);
        if (atra.motionFrame < 40.0f)
            return;
        const Pointer<CFrame> frame(CFrame_SearchFrame(atra.rootFrame, 0x1de0498));
        if (!frame)
            return;
        // The light: Atla's place less the camera's (12 lower), as long as 500 / the distance squared (10 at least).
        Local<FMatrix> placed;
        Local<FVector> own, at, camera, light;
        sceVu0CopyMatrix((&placed).address, frame.address + 0x1d0);
        own->x = placed->m30;
        own->y = placed->m31;
        own->z = placed->m32;
        CFrame_GetWorldPosition(frame.address, &at, &own);
        w.titleCamera = opChara(g_machine.ram, 0).rootFrame.address;
        sceVu0CopyVector((&camera).address, w.titleCamera + 0x220);
        const Float x = at->x - camera->x;
        const Float y = at->y - camera->y - 12.0f;
        const Float z = at->z - camera->z;
        light->x = x;
        light->y = y;
        light->z = z;
        Float distance = dptofp(sqrt(fptodp(x * x + y * y + z * z)));
        if (distance <= 10.0f)
            distance = 10.0f;
        const Float strength = Float(5.0f) * (Float(100.0f) / (distance * distance));
        sceVu0Normalize((&light).address, (&light).address);
        FMatrix &direction = titleLightMatrix();
        direction.m03 = light->x * strength;
        direction.m13 = light->y * strength;
        direction.m23 = light->z * strength;
        direction.m33 = 0.0f;
        // Its colour, pulsing.
        const Float phase = w.atraLightPhase;
        const Pointer<Float> colour(0x251bf0);
        colour[0] = 0.8359375f * phase;
        colour[1] = 0.9765625f * phase;
        colour[2] = 0.66015625f * phase;
        colour[3] = 0.5f * phase;
        w.atraLightPhase = phase + 2.0f;
        MGSetPLight(0x251b80, 0x251bc0);
//@ Setsumei__Fv void ()
        World &w = world();
        const auto start = [](uint8_t &started, auto &field, auto value) {
            if (!started)
            {
                field = value;
                started = 1;
            }
        };
        // A blink clock: count to 31, then the next step of steps.
        const auto blink = [](int32_t &count, int32_t &step, int steps) {
            if (++count >= 31)
            {
                count = 0;
                if (++step >= steps)
                    step = 0;
            }
        };
        const auto fade = [](int32_t &alpha) {
            if (alpha > 0)
                alpha -= 8;
        };
        start(w.setsumeiBlinkAStarted, w.setsumeiBlinkA, 0);
        start(w.setsumeiBlinkAStepStarted, w.setsumeiBlinkAStep, 0);
        blink(w.setsumeiBlinkA, w.setsumeiBlinkAStep, 2);
        start(w.setsumeiBlinkBStarted, w.setsumeiBlinkB, 0);
        start(w.setsumeiBlinkBStepStarted, w.setsumeiBlinkBStep, 0);
        blink(w.setsumeiBlinkB, w.setsumeiBlinkBStep, 3);
        start(w.setsumeiAlphaAStarted, w.setsumeiAlphaA, 128);
        start(w.setsumeiAlphaBStarted, w.setsumeiAlphaB, 0);
        (w.setsumeiBlinkAStep == 0 ? w.setsumeiAlphaA : w.setsumeiAlphaB) = 128;
        fade(w.setsumeiBlinkAStep == 0 ? w.setsumeiAlphaB : w.setsumeiAlphaA);
        start(w.setsumeiAlphaC0Started, w.setsumeiAlphaC0, 128);
        start(w.setsumeiAlphaC1Started, w.setsumeiAlphaC1, 0);
        start(w.setsumeiAlphaC2Started, w.setsumeiAlphaC2, 0);
        int32_t *const group[] = {&w.setsumeiAlphaC0, &w.setsumeiAlphaC1, &w.setsumeiAlphaC2};
        for (int i = 0; i < 3; ++i)
        {
            if (i == w.setsumeiBlinkBStep)
                *group[i] = 128;
            else
                fade(*group[i]);
        }

        // The rectangles: on the screen, and in the texture.
        Local<IntRect> screen, picture;
        const auto draw = [&](uint32_t name, int alpha) {
            const int packet = GetVif1Packet();
            const int texture = CTextureManager_GetTexture2(kTextures, name, -1).address;
            set2DSprite3(packet, texture, &screen, &picture, alpha);
        };
        const auto sprites = [&](int from, int to) {
            const int32_t *const alphas[] = {&w.setsumeiAlphaA, &w.setsumeiAlphaB, group[0], group[1], group[2]};
            for (int i = from; i < to; ++i)
            {
                const Sprite &s = kSprites[i];
                *screen = {s.words[0], s.words[1], s.words[2], s.words[3]};
                *picture = {s.words[4], s.words[5], s.words[6], s.words[7]};
                draw(s.name, s.alpha ? *alphas[s.alpha - 1] & 0xff : 128);
            }
        };
        // The sine or the cosine of an angle, `far` times.
        const auto along = [](auto wave, Float angle, uint64_t far) { return dptofp(dpmul(far, wave(fptodp(angle)))); };
        sprites(0, kEvery);
        if (opScript().cue == 5)
            sprites(kEvery, kPage5);
        else
        {
            start(w.setsumeiX1Started, w.setsumeiX1, 6.0f);
            start(w.setsumeiY1Started, w.setsumeiY1, 229.0f);
            start(w.setsumeiAngle1Started, w.setsumeiAngle1, -1.57f);
            start(w.setsumeiX2Started, w.setsumeiX2, 184.0f);
            start(w.setsumeiY2Started, w.setsumeiY2, 229.0f);
            start(w.setsumeiAngle2Started, w.setsumeiAngle2, 1.57f);
            start(w.setsumeiX3Started, w.setsumeiX3, 362.0f);
            start(w.setsumeiY3Started, w.setsumeiY3, 229.0f);
            start(w.setsumeiAngle3Started, w.setsumeiAngle3, 1.57f);
            for (const Homing &o : kHoming)
            {
                Float &x = w.*o.x, &y = w.*o.y, &angle = w.*o.angle;
                // It turns toward its point by a step, and goes on by 4.
                const Float turned = 0.05f, toward = atan2f(o.target - x, Float(-100.0f) - y);
                if (toward < angle)
                    angle = angle - turned;
                if (toward > angle)
                    angle = angle + turned;
                x = x + along(sin, angle, 0x4010000000000000);
                y = y + along(cos, angle, 0x4010000000000000);
                // Its alpha: down by 4 a line above line 32. Off the top it starts again.
                int alpha = 128;
                if (y < 32.0f)
                    alpha = fptosi(Float(128.0f) - Float(4.0f) * (Float(32.0f) - y));
                if (alpha < 0)
                    alpha = 0;
                if (y <= 0.0f)
                {
                    x = o.start;
                    y = 229.0f;
                }
                const int cut = fptosi((Float(229.0f) - y) / 2.0f);
                *picture = {0xd2, 0, 0xb2, 0xb2};
                fptosi(y);
                fptosi(x);
                screen->x = fptosi(x);
                screen->y = fptosi(y);
                screen->w = screen->h = 0xb2 - cut;
                draw(kSheet, alpha & 0xff);
            }
        }
        start(w.setsumeiX4Started, w.setsumeiX4, 426.0f);
        start(w.setsumeiY4Started, w.setsumeiY4, -206.0f);
        start(w.setsumeiX5Started, w.setsumeiX5, 726.0f);
        start(w.setsumeiY5Started, w.setsumeiY5, -306.0f);
        for (const Flying &o : kFlying)
        {
            Float &x = w.*o.x, &y = w.*o.y;
            const Float angle = atan2f(o.toX - x, o.toY - y);
            x = x + along(sin, angle, 0x4008000000000000); // 3 a frame
            y = y + along(cos, angle, 0x4008000000000000);
            // Its alpha: down by 4 a line below line 148. Past line 178 it starts again.
            int alpha = 128;
            if (y > 148.0f)
                alpha = fptosi(Float(128.0f) - Float(4.0f) * (y - 148.0f));
            if (alpha < 0)
                alpha = 0;
            if (y >= 178.0f)
            {
                x = &o == kFlying ? 426.0f : 726.0f;
                y = &o == kFlying ? -206.0f : -306.0f;
            }
            *picture = {0, 0, 0xd2, 0xce};
            fptosi(y);
            fptosi(x);
            screen->x = fptosi(x);
            screen->y = fptosi(y);
            screen->w = 0xd2;
            screen->h = 0xce;
            draw(kSheet, alpha & 0xff);
        }
        if (opScript().cue == 6)
            sprites(kPage5, kPage6);
