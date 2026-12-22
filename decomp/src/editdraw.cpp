// The town editor's drawing (MainDraw): the map's two flags, the black frame flag and a word main also clears left
// guest RAM for the native world (world.h: edMapFlag, edBlackFrame, mainClearedWord).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void MainDraw(): one frame of the town editor's drawing. The map's two flags copied (0x1D3D4AC, 0x1D3D4B0:
    // edMapFlag); the sky and the ground (CEditGround: its base, its parts by the altitude, the water, its surface
    // and ripples) unless the first flag is set, the depth of field, the fishing check, the event's back sprites; a
    // word cleared (mainClearedWord); the items, the view mode, the near parts and the characters with their point
    // lights (EdDrawCharacter) unless the second flag is set, their shadows (CEditGround::DrawShadow); the lighting,
    // the wind and the effects (CRunEffect, CEffectGroup, EditEffectStep, EditEffectStep2), the lens flare, the
    // event's sprites, the system graphics (DrawSysGra), the parameters (ParamDraw), the messages, the Atla build
    // count; one black frame when edBlackFrame is set (nothing sets it), then it cleared.
    DC_FUNCTION(0x17b7d0, "MainDraw__Fv", void, MainDraw, ())
    {
        Frame<0x430> frame;
        Pointer<EditMainDrawFrame> editMainDrawFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0xc0);
        Pointer<FVector> pos(frame + 0xd0);
        Pointer<FVector> at2(frame + 0xe0);
        Pointer<FVector> pos2(frame + 0xf0);
        Pointer<FVector> at3(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<FVector> ref(frame + 0x120);
        Pointer<uint32_t> values2(frame + 0x130);
        Pointer<FVector> out(frame + 0x160);
        Pointer<BoxCorners> boxCorners(frame + 0x170);
        Pointer<uint32_t> values3(frame + 0x190);
        Pointer<FVector> position(frame + 0x290);
        Pointer<FVector> out2(frame + 0x2a0);
        Pointer<FMatrix> light2(frame + 0x2b0);
        Pointer<FMatrix> light3(frame + 0x2f0);
        Pointer<FMatrix> color2(frame + 0x330);
        Pointer<FVector> pos3(frame + 0x380);
        Pointer<FVector> pos4(frame + 0x390);
        Pointer<FVector> dir(frame + 0x3a0);
        Pointer<FVector> vector(frame + 0x3b0);
        Pointer<IntRect> intRect2(frame + 0x3c0);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x410);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x418);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x420);
        Pointer<uint8_t> gsZbufReg(frame + 0x420);
        Pointer<uint32_t> values4(frame + 0x428);
        World &w = world();
        if (!w.edDrawOff)
        {
            if (!w.edPaused && uint32_t(w.gameMode - 9) >= 2)
            {
                w.texAnimeStopped = 0;
                if (w.edThunder)
                    EdThunderEffect(w.mapNo, w.editGround);
            }
            else
                w.texAnimeStopped = 1;
            w.edMapFlag[0] = edEventInfo().drawBack;
            w.edMapFlag[1] = edEventInfo().drawShadow;
            if (!w.edMapFlag[0])
            {
                if (w.edDrawSwitches[4])
                    EdDrawSky(w.editNowTime, SkyFrame_2, SunFrame, w.edSky5Frame, w.talkCamera, AddressOf(w.editMapList, skyFollow[0]));
                CTextureManager_ReloadTexture(TexManager, 0, 1);
                CTextureAnime_TexAnime(TexAnime, 1);
                CEditGround_DrawBaseGround(w.editGround);
                copyBytes(values, 0x269400, 16);
                Float f = 2.0f;
                Float f2 = 0.0f;
                Float f3 = 0.0f;
                if (w.edDrawSwitches[0])
                {
                    f = 3.0f;
                    f2 = 3.0f;
                    f3 = 3.0f;
                }
                int n = fptosi(f2);
                int n2 = fptosi(f);
                int n3 = fptosi(f3);
                int n4 = fptosi(f);
                CEditGround_Draw(w.editGround, w.editNowTime, 1, n, n2, n3, n4);
                if (w.edDrawSwitches[0])
                {
                    copyBytes(at2, 0x269410, 16);
                    sceVu0CopyVector(pos, *ECursorFrame + 544);
                    at2->y = w.edAngleNow;
                    pos->y = CEditGround_GetAlt(w.editGround, pos->x, pos->y, pos->z);
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, pos, NowPartsCursorPos, w.edAngle, at2, 1);
                }
                CTextureManager_ReloadTexture(TexManager, 0, 2);
                CTextureAnime_TexAnime(TexAnime, 2);
                int n5 = fptosi(f2);
                int n6 = fptosi(f);
                CEditGround_Draw(w.editGround, w.editNowTime, 2, n5, n6, 0, 3);
                if (w.edDrawSwitches[0])
                {
                    copyBytes(at3, 0x269420, 16);
                    sceVu0CopyVector(pos2, *ECursorFrame + 544);
                    at3->y = w.edAngleNow;
                    pos2->y = CEditGround_GetAlt(w.editGround, pos2->x, pos2->y, pos2->z);
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, pos2, NowPartsCursorPos, w.edAngle, at3, 2);
                }
                if (FishingDrawCheck())
                {
                    FishingDrawFish();
                    FishLineDraw(0);
                }
                CTextureManager_ReloadTexture(TexManager, 0, 21);
                CTextureAnime_TexAnime(TexAnime, 21);
                CEditGround_DrawWater(w.editGround, 21);
                int gameMode = w.gameMode;
                if (gameMode == 10 || gameMode == 5 || gameMode == 7 || gameMode == 9 || !gameMode || gameMode == 3 || gameMode == 14 || gameMode == 2 || gameMode == 4 || gameMode == 16 || gameMode == 1)
                {
                    MGGetFBuffTex(gsTex0Reg);
                    *intRect = {0, 0, 640, 224};
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ab88 /* "water_buff" */, -1);
                    gsTex0Reg2->value = texture->tex0;
                    MGMoveImage(gsTex0Reg, intRect, gsTex0Reg2, 0, 0, 0);
                    CCamera_GetRef(MainCamera, ref);
                    gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
                    gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
                    MGSetGsZBUF(gsZbufReg);
                    CEditGround_DrawWaterSurface(w.editGround, w.talkCamera);
                    MGSetGsZBUF(mgZBuffer);
                }
                CEditGround_DrawRipple(w.editGround, 21);
                copyBytes(values4, 0x2a1f70, 8);
                if (w.edDrawSwitches[2])
                {
                    int n7 = 2;
                    Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
                    if (configData->depthOfField)
                        n7 = 1;
                    EdDrawDOF(n7);
                }
            }
            if (FishingDrawCheck())
                FishLineDraw(1);
            if (w.gameMode == 14)
                EdEventBackSpriteDraw();
            w.mainClearedWord = 0;
            if (w.gameMode == 14)
                EdDrawItem();
            switch (w.gameMode)
            {
            case 7:
            case 9:
            {
                w.charaStepHold = 1;
                Pointer<CMainChara> edChara = w.edChara;
                edChara->chara.vtable->step(edChara);
                Pointer<CMainChara> edChara2 = w.edChara;
                edChara2->chara.vtable->shadowStep(edChara2);
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = EdVillager[i].on && EdVillager[i].homeReady;
                    if (n & 255)
                    {
                        int seqOn = EdVillager[i].seqOn;
                        EdVillager[i].seqOn = 0;
                        EdVillager[i].vtable->step(EdVillager + i);
                        EdVillager[i].vtable->shadowStep(EdVillager + i);
                        EdVillager[i].seqOn = seqOn;
                    }
                }
                w.charaStepHold = 0;
                [[fallthrough]];
            }
            case 11:
            case 3:
            case 14:
            case 2:
            case 16:
            case 1:
            {
                Pointer<EdEventInfo> edEventInfo2(nullptr);
                int flag = 1;
                int n = 3;
                int n2 = values2.address;
                if (w.gameMode == 2 || EdSystemMesCheck())
                    flag = 0;
                if (EdCheckViewMode())
                    n = 0;
                int gameMode = w.gameMode;
                if (gameMode == 11)
                    n2 = 0;
                else
                {
                    for (int i = 0; turn(i < 10); i++)
                        values2[i] = 3;
                }
                if (gameMode == 14)
                    edEventInfo2 = g_EdEventInfo;
                Pointer<CMainChara> edChara = w.edChara;
                edChara->chara.vtable->getPositionPtr(edChara, out);
                out->y += 10.0f;
                Float x = out->x;
                boxCorners->minX = x - 100.0f;
                Float y = out->y;
                boxCorners->minY = y - 100.0f;
                Float z = out->z;
                boxCorners->minZ = z - 100.0f;
                boxCorners->minW = 1.0f;
                boxCorners->maxX = 100.0f + x;
                boxCorners->maxY = 100.0f + y;
                boxCorners->maxZ = 100.0f + z;
                boxCorners->maxW = 1.0f;
                int nearParts = CEditGround_GetNearParts(w.editGround, values3, 64, boxCorners, 0);
                CCharacter_ClearPointLight(w.edChara);
                for (int i = 0; turn(i < nearParts); i++)
                {
                    Pointer<CMapParts> mapParts(values3[i]);
                    Pointer<CFrame> frame2 = mapParts->frames[0];
                    if (frame2)
                    {
                        CMapParts_GetPosition(mapParts, position);
                        CFrame_SetPosition(frame2, position);
                        Pointer<Pointer<int>> words(values3[i]);
                        callAt<void>(words[40][22], words, position);
                        CFrame_SetRotation(frame2, position->x, position->y, position->z);
                        for (int i2 = 0; turn(i2 < 24); i2++)
                        {
                            Pointer<int> words2(values3[i]);
                            Pointer<EditEffectInfo> info(words2[i2 + 142]);
                            if (words2[i2 + 118] && info)
                            {
                                int kind = info->kind;
                                if ((kind == 1 || kind == 3 || kind == 2) && info->frame && CheckEditEffect(info, w.editNowTime))
                                {
                                    CFrame_GetWorldPosition(info->frame, out2, AddressOf(info, gap024[12]));
                                    Float distVector = DistVector2(out, out2);
                                    if (distVector <= 40.0f)
                                    {
                                        Float colorB = 80.0f + Float(rand() % 48);
                                        editMainDrawFrame->lightPos.w = distVector;
                                        CCharacter_SetPointLight(w.edChara, out2, 5.0f, 40.0f, colorB, colorB, colorB, 128.0f);
                                    }
                                }
                            }
                        }
                    }
                }
                EdDrawCharacter(w.edChara, n, 10, EdVillager, n2, flag, edEventInfo2);
                break;
            }
            }
            if (!w.edMapFlag[1] && !w.edMapFlag[0])
            {
                MGGetPLight(light2, color2);
                sceVu0CopyMatrix(light3, light2);
                EdLimitShadowLight(light3, 3.0f);
                MGSetPLight(light3, color2);
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                copyBytes(AddressOf(editMainDrawFrame, shadowDepths[0]), 0x269430, 16);
                Pointer<EditMapInfo> editMapList = w.editMapList;
                editMainDrawFrame->shadowDepths[1] = editMapList->shadowNear;
                editMainDrawFrame->shadowDepths[2] = editMapList->shadowFar;
                if (w.edDrawSwitches[0])
                {
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ab98 /* "shadow_buff" */, -1);
                    MGBeginDrawShadow(int(texture->tex0));
                    CEditGround_DrawShadow(w.editGround, 1, 0.0f, Float(100000));
                    MGEndDrawShadow(32);
                }
                else
                {
                    if (editMapList->shadowLevel > 0)
                    {
                        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ab98 /* "shadow_buff" */, -1);
                        MGBeginDrawShadow(int(texture->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, editMainDrawFrame->shadowDepths[0], editMainDrawFrame->shadowDepths[1]);
                        MGEndDrawShadow(uint8_t(w.editMapList->shadowAlphaNear));
                    }
                    if (w.editMapList->shadowLevel >= 2)
                    {
                        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ab98 /* "shadow_buff" */, -1);
                        MGBeginDrawShadow(int(texture->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, editMainDrawFrame->shadowDepths[1], editMainDrawFrame->shadowDepths[2]);
                        MGEndDrawShadow(uint8_t(w.editMapList->shadowAlphaFar));
                    }
                }
                MGSetPLight(light2, color2);
            }
            for (int i = 0; turn(i < 4); i++)
            {
                CTextureManager_ReloadTexture(TexManager, 0, i + 27);
                CCharacter_TextureAnime(w.edVillagers + i, i + 27);
                Pointer<CCharacter> edVillagers = w.edVillagers;
                edVillagers[i].vtable->draw(edVillagers + i);
            }
            if (!w.edMapFlag[0])
            {
                CTextureManager_ReloadTexture(TexManager, 0, 24);
                CRunEffect_Lighting(RunEffect, 1);
                CRunEffect_Draw(RunEffect);
                int gameMode = w.gameMode;
                if (uint32_t(gameMode) < 17)
                {
                    jumpTable();
                    switch (gameMode)
                    {
                    case 6:
                    case 8:
                    case 12:
                    case 13:
                    case 15:
                        goto L1;
                    case 9:
                    case 10:
                        break;
                    default:
                        if (!w.edPaused)
                        {
                            EditEffectStep();
                            CWind_GetWind(EdWind, pos3);
                            EffectMacroStep(pos3);
                            CRunEffect_Step(RunEffect);
                            CEffectGroup_Step(EdEffectGroup, 1);
                            if (w.edNowMap == 1)
                            {
                                *pos4 = *Pointer<FVector>(0x269440);
                                *dir = *Pointer<FVector>(0x269450);
                                for (int phase = 0; turn(phase < 5); phase++)
                                {
                                    EffectWaterSpray(EdEffectGroup, pos4, dir, 10, phase);
                                    editMainDrawFrame->sprayPos.x += 20.0f;
                                }
                            }
                        }
                        break;
                    }
                    EditEffectStep2();
                    CEditGround_DrawEffect(w.editGround, w.talkCamera, w.editNowTime, EdEffectGroup);
                    CEffectGroup_Draw(EdEffectGroup);
                }
            L1:
                if (!w.edDrawSwitches[0])
                    EdDrawLensFlare(w.editNowTime, SunFrame);
            }
            if (w.gameMode == 14)
            {
                EdEventSpriteDraw();
                EBDraw();
                if (edEventInfo().screenFilter)
                {
                    sceVu0CopyVector(vector, AddressOf(g_EdEventInfo, filterR));
                    *intRect2 = {0, 0, 10240, 3584};
                    int x = fptosi(vector->x) & 255;
                    int y = fptosi(vector->y) & 255;
                    int z = fptosi(vector->z) & 255;
                    MGFillBox(intRect2, x, y, z, fptosi(vector->w) & 255);
                }
            }
            if (w.gameMode != 2)
                DrawSysGra();
            if (w.gameMode == 4)
            {
                ParamDraw();
                CTextureManager_ReloadTexture(TexManager, 0, editMes1().fontTexture);
                ClsMes_Step(EditNameMes);
                ClsMes_DrawMesWin(EditNameMes);
            }
            int gameMode = w.gameMode;
            if (gameMode == 2 || gameMode == 16 || gameMode == 14 || gameMode == 4)
            {
                CTextureManager_ReloadTexture(TexManager, 0, editMes1().fontTexture);
                ClsMes_DrawMesWin(EditMes1);
                if (w.gameMode == 14)
                {
                    ClsMes_DrawMesWin(EditEventMes1);
                    ClsMes_DrawMesWin(EditSystemMes);
                }
            }
            if (w.gameMode == 1)
                MonsterNameDraw();
            else
                MonsterNameMake(-1);
            EdSystemMesStep();
            EdSystemMesDraw();
            if (w.gameMode == 4 && uint32_t(w.editMenuStatus.mode) < 2)
            {
                Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, w.edCursorPart));
                if (partsInfo)
                {
                    int totalCount = partsInfo->totalCount;
                    int placedCount = totalCount - partsInfo->placedCount;
                    int n = placedCount * 5;
                    MGFillBox(Rect(7328, 3064, 1664, 112), 20, 20, 20, 128);
                    MGFillBox(Rect(7360, 3080, 1600, 80), 100, 100, 100, 128);
                    MGFillBox(Rect(7360, 3080, (n * 20 / totalCount) << 4, 80), 180, 100, 40, 128);
                    DrawAtraBuildNum(partsInfo, 460, 385, 128);
                }
            }
            EdFadeInOut();
            if (w.edBlackFrame)
            {
                MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 128);
            }
            w.edBlackFrame = 0;
        }
    }

    // void DrawSysGra(): the town editor's 2D over the frame, unless gp - 0x70BC is set: texture group 0x14 reloaded,
    // the event points' cursor (EdDrawSysCursor, the ground's + 0x23260, 0x100), the clock unless fishing
    // (FishingDrawCheck, EdDrawClock(0, 0)), the day (DrawDay); in event modes 9 and 10 (gameMode), or while paused
    // (edPaused, which EdEventMode sets), a dark box over the screen (MGFillBox, alpha 0x40) and the "pause" sprite
    // (.sdata gp - 0x7878, 128 x 40 at 256, 204) with the filter off. Its texture reload, MGFillBox, GetVif1Packet and
    // set2DSprite are GS-era calls the port runs natively.
    DC_FUNCTION(0x17d9f0, "DrawSysGra__Fv", void, DrawSysGra, ())
    {
        Frame<0x60> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<char> name(frame + 0x58);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        EdDrawSysCursor(AddressOf(w.editMapList, eventPoints[0]), 256);
        if (!FishingDrawCheck())
            EdDrawClock(0, 0);
        DrawDay();
        int n = int16_t(*Pointer<uint16_t>(0x2a1f7c /* "e" */));
        *name.as<uint32_t>() = *Pointer<uint32_t>(0x2a1f78 /* "pause" */);
        *Pointer<uint16_t>(name.address + 4) = n;
        if (uint32_t(w.gameMode - 9) >= 2 && !w.edPaused)
            return;
        MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 64);
        setbilinear(0);
        *intRect2 = {0, 0, 128, 40};
        *intRect = {256, 204, 128, 40};
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, name, -1), intRect, intRect2, 128);
    }

    // void EdDrawOffAll(): the town's drawing off (edDrawOff: MainDraw, the interior's and EditInit's read it).
    DC_FUNCTION(0x178120, "EdDrawOffAll__Fv", void, EdDrawOffAll, ())
    {
        world().edDrawOff = 1;
    }

    // void EdDrawOnAll(): the town's drawing back on.
    DC_FUNCTION(0x178130, "EdDrawOnAll__Fv", void, EdDrawOnAll, ())
    {
        world().edDrawOff = 0;
    }

    // void CheckKeyLock(): an event started by the run check locks the keys (edEventLock): the key mode 0 while an
    // event runs or the town state is 2 and up.
    DC_FUNCTION(0x177f40, "CheckKeyLock__Fv", void, CheckKeyLock, ())
    {
        World &w = world();
        if (run_event_check())
            w.edEventLock = 1;
        if (!w.edEventLock && w.edFrames >= 2)
            return;
        EdSetKeyMode(0);
    }

    // void EdSetFlag(): the town's flags for the frame from its state, the event lock and the menus.
    DC_FUNCTION(0x177fa0, "EdSetFlag__Fv", void, EdSetFlag, ())
    {
        World &w = world();
        w.edEventLock = 0;
        if (run_event_check())
            w.edEventLock = 1;
        if (w.edEventLock)
            EdSetKeyMode(0);
        else
            EdSetKeyMode(65535);
        w.drawNpcCursor = w.gameMode == 1;
        if (w.edEventLock)
            w.drawNpcCursor = 0;
        Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
        w.drawClock = !configData->clockOption;
        if (!w.edEventLock)
            return;
        w.drawClock = 0;
    }

    // void EdDrawSky(float, CFrameVu1 **, CFrame **, CFrameVu1 *, CCamera *, int *): the town's sky drawn by the time
    // of day (its models' place, scale and turn, the sun and the clouds, their ambient light).
    DC_FUNCTION(0x187f90, "EdDrawSky__FfPP9CFrameVu1PP6CFrameP9CFrameVu1P7CCameraPi", void, EdDrawSky, (Float editNowTime, Pointer<int> a1, Pointer<CFrame> frame2, Pointer<CFrameVu1> frame3, Pointer<CCamera> camera2, Pointer<int> a5))
    {
        Frame<0x160> frame;
        Pointer<EdDrawSkyFrame> edDrawSkyFrame(frame + 0x0);
        Pointer<FVector> color2(frame + 0xe0);
        Pointer<FVector> color3(frame + 0xf0);
        Pointer<FMatrix> matrix(frame + 0x100);
        Pointer<FVector> position(frame + 0x140);
        Pointer<FVector> position2(frame + 0x150);
        Float f = editNowTime;
        sceVu0UnitMatrix(matrix);
        matrix->m31 = Float(2100);
        uint32_t n = fptosi(f / 3.0f);
        int n2 = n + 1;
        if (world().editMapList->timeStop)
        {
            f = 0.0f;
            n = 0;
            n2 = 0;
        }
        if (n2 >= 4)
            n2 = 0;
        uint32_t frame4 = a1[int(n)];
        uint32_t frame5 = a1[n2];
        CCamera_GetPos(camera2, position);
        if (!*a5)
            position->x = 0.0f;
        if (!a5[1])
            position->y = 0.0f;
        if (!a5[2])
            position->z = 0.0f;
        sceVu0CopyVector(position2, position);
        position2->y -= 50.0f;
        mgRenderInfo().skyFlag = 1;
        if (frame3)
            CFrame_SetPosition(frame3, position2);
        if (frame3)
            CFrame_SetScale2(frame3, 1.0f, 1.0f, 1.0f);
        MGDraw(frame3);
        if (frame3)
            CFrame_SetPosition(frame3, position2);
        if (frame3)
            CFrame_SetScale2(frame3, 1.0f, -1.0f, 1.0f);
        MGDraw(frame3);
        mgRenderInfo().skyFlag = 0;
        MGGetAmbient(color3);
        sceVu0CopyVector(color2, color3);
        int flag = 0;
        int n3 = 2;
        if (f >= 9.0f && f < 12.0f)
            n3 = 3;
        if (f >= 0.0f && f < 3.5f)
            n3 = 0;
        if (f >= 3.5f && f < 5.5f)
            n3 = 1;
        int n4 = n3 + 1;
        if (n4 >= 4)
            n4 = 0;
        Pointer<CFrame> frame6(*Pointer<uint32_t>(frame2.address + n3 * 4));
        Pointer<CFrame> collisionFlags(*Pointer<uint32_t>(frame2.address + n4 * 4));
        Pointer<CFrame> frame7(*AddressOf(frame2, gap008[0]).as<uint32_t>());
        if (world().editMapList->timeStop)
        {
            n4 = 0;
            n3 = 0;
            collisionFlags = frame2->collisionFlags;
            frame6 = collisionFlags;
            frame7 = collisionFlags;
        }
        if (f > 11.5f && f < 12.0f)
        {
            color2->w = 2.0f * (128.0f * (12.0f - f));
            flag = 1;
        }
        if (f > 3.0f && f < 3.5f)
        {
            color2->w = 2.0f * (128.0f * (3.5f - f));
            flag = 1;
        }
        Float w = color2->w;
        Float f2 = f;
        if (f > 10.0f)
            f2 = f - 12.0f;
        Float z = 3.141592f * ((2.0f + f2) / 6.0f) - 1.5707964f;
        if (z > 3.141592f)
            z -= 6.283184f;
        Float z2 = 1.2f * (3.141592f * ((f - 4.0f) / 6.0f) - 1.5707964f);
        if (n3 != 2)
        {
            Float f3;
            if (z < 0.0f)
                f3 = -z;
            else
                f3 = z;
            if (f3 < 1.57f)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                if (flag)
                {
                    edDrawSkyFrame->ambient.w = 128.0f - w;
                    MGSetAmbient(color2);
                    if (n4 != 2 && collisionFlags)
                    {
                        CFrame_SetTransMatrix(collisionFlags, matrix);
                        CFrame_SetRotation(collisionFlags, 0.0f, 0.0f, z);
                        CFrame_SetPosition(collisionFlags, position);
                        MGDraw(collisionFlags);
                    }
                }
                edDrawSkyFrame->ambient.w = w;
                if (n3 != 2 && frame6)
                {
                    CFrame_SetTransMatrix(frame6, matrix);
                    MGSetAmbient(color2);
                    CFrame_SetRotation(frame6, 0.0f, 0.0f, z);
                    CFrame_SetPosition(frame6, position);
                    MGDraw(frame6);
                }
            }
        }
        mgRenderInfo().skyFlag = 1;
        if (frame3)
            CFrame_SetPosition(frame3, position2);
        if (frame3)
            CFrame_SetScale2(frame3, 1.0f, -1.0f, 1.0f);
        MGDraw(frame3);
        mgRenderInfo().skyFlag = 0;
        edDrawSkyFrame->ambient.w = 128.0f;
        int flag2 = 0;
        if (f > 2.0f && f < 3.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (3.0f - f);
            flag2 = 1;
        }
        if (f > 5.0f && f < 6.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (6.0f - f);
            flag2 = 1;
        }
        if (f > 8.0f && f < 9.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (9.0f - f);
            flag2 = 1;
        }
        if (f > 11.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (12.0f - f);
            flag2 = 1;
        }
        Float w2 = edDrawSkyFrame->ambient.w;
        if (flag2)
        {
            edDrawSkyFrame->ambient.w = 128.0f - w2;
            MGSetAmbient(color2);
            CTextureManager_ReloadTexture(TexManager, 0, n2 + 3);
            Pointer<CFrame> frame8(frame5);
            if (frame8)
                CFrame_SetPosition(frame8, position);
            MGDraw(frame5);
        }
        edDrawSkyFrame->ambient.w = w2;
        MGSetAmbient(color2);
        CTextureManager_ReloadTexture(TexManager, 0, n + 3);
        Pointer<CFrame> frame8(frame4);
        if (frame8)
            CFrame_SetPosition(frame8, position);
        MGDraw(frame4);
        MGSetAmbient(color3);
        if (n3 == 2 && frame7)
        {
            edDrawSkyFrame->ambient.w = 0.0f;
            if (f > 5.5f && game_dpflt(fptodp(f), 0x4022000000000000))
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                edDrawSkyFrame->ambient.w = 128.0f;
                if (f > 5.5f && f < 6.0f)
                    edDrawSkyFrame->ambient.w = 128.0f - 2.0f * (128.0f * (6.0f - f));
                if (f > 8.5f && f < 9.0f)
                    edDrawSkyFrame->ambient.w = 2.0f * (128.0f * (9.0f - f));
                MGSetAmbient(color2);
                CFrame_SetTransMatrix(frame7, matrix);
                CFrame_SetRotation(frame7, 0.0f, 0.0f, z2);
                CFrame_SetPosition(frame7, position);
                MGDraw(frame7);
            }
        }
        MGSetAmbient(color3);
    }

    // void EdDrawClock(int, int): the towns' day clock drawn, top right (its face and its hand).
    DC_FUNCTION(0x17db60, "EdDrawClock__Fii", void, EdDrawClock, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<IntRect> intRect3(frame + 0x70);
        Pointer<IntRect> intRect4(frame + 0x80);
        World &w = world();
        if (!w.drawClock)
            return;
        if (w.editMapList->timeStop)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        setbilinear(0);
        *intRect2 = {0, 0, 88, 80};
        *intRect = {a0 + 520, a1 + 14, 88, 80};
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, 0x29ac18 /* "dayclock" */, -1), intRect, intRect2, 128);
        Float editNowTime = 0.5235987f + (3.141592f - 3.141592f * (2.0f * (w.editNowTime / 12.0f)));
        *intRect4 = {88, 0, 22, 40};
        *intRect3 = {a0 + 564, a1 + 54, 22, 40};
        int vif1Packet2 = GetVif1Packet();
        set2DSpriteRot(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x29ac18 /* "dayclock" */, -1), intRect3, intRect4, 12, 40, editNowTime, 128);
    }

    // EdLimitShadowLight(float (*)[4], float): a leaf (no calls).
    DC_FUNCTION(0x187f50, "EdLimitShadowLight__FPA4_ff", void, EdLimitShadowLight, (Pointer<FMatrix> matrix, Float a1))
    {
        Float m10 = matrix->m10 * a1;
        matrix->m10 = m10;
        if (m10 >= 1.0f)
            return;
        matrix->m10 = 1.0f;
    }

    // EdDrawLensFlare(float, CFrame **): it calls fptosi, EdCheckTime, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // fptoui, MGRotTransPers2D, GetVif1Packet, CTextureManager::ReloadTexture and others.
    DC_FUNCTION(0x188a20, "EdDrawLensFlare__FfPP6CFrame", void, EdDrawLensFlare, (Float now, Pointer<int> a1))
    {
        Frame<0x90> frame;
        Pointer<FVector> out(frame + 0x60);
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<FVector> local(frame + 0x80);
        int n = fptosi(now / 3.0f);
        if (EdCheckTime(now, 10.0f, 4.0f) && a1[n])
        {
            copyBytes(local, 0x269a30, 16);
            Pointer<CFrame> frame2(nullptr);
            if (!n)
                frame2 = CFrame_SearchFrame(a1[n], 0x29b0c8 /* "sun1" */);
            if (n == 1)
                frame2 = CFrame_SearchFrame(a1[n], 0x29b0d0 /* "sun2" */);
            if (n == 3)
                frame2 = CFrame_SearchFrame(a1[n], 0x29b0d8 /* "moon" */);
            if (frame2)
                CFrame_GetWorldPosition(frame2, out, local);
            if (out->y >= -100.0f)
            {
                Float f = now - Float(fptosi(now));
                Float f2 = 1.0f - f;
                int n2 = fptosi(now);
                int n3 = n2 + 1;
                if (n3 >= 12)
                    n3 = 0;
                int red = fptoui(f2 * color[n2].red + f * color[n3].red) & 255;
                int green = fptoui(f2 * color[n2].green + f * color[n3].green) & 255;
                int blue = fptoui(f2 * color[n2].blue + f * color[n3].blue) & 255;
                if (MGRotTransPers2D(intVector, out, 0))
                {
                    mgPickZBuff().on = 1;
                    mgPickZBuff().x = intVector->x;
                    mgPickZBuff().y = intVector->y;
                    int depth2 = mgPickZBuff().depth;
                    if (depth2 >= 0 && intVector->z + 100 >= depth2)
                    {
                        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 23);
                        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b0e0 /* "lensfler" */, 23);
                        if (texture)
                            LensFlare(texture, out, red, green, blue);
                    }
                }
            }
        }
    }

    // EdGetClock(): it calls InvertTime.
    DC_FUNCTION(0x178140, "EdGetClock__Fv", Float, EdGetClock, ())
    {
        return InvertTime(world().editNowTime);
    }

    // EdSetClock(float): it calls ConvertTime.
    DC_FUNCTION(0x178170, "EdSetClock__Ff", void, EdSetClock, (Float hourFrom))
    {
        if (hourFrom < 0.0f)
            return;
        if (hourFrom > 24.0f)
            return;
        world().editNowTime = ConvertTime(hourFrom);
    }

    // EdExitLoop(): a leaf (no calls).
    DC_FUNCTION(0x178110, "EdExitLoop__Fv", void, EdExitLoop, ())
    {
        world().editExitLoop = 1;
    }
}
