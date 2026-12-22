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
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<FVector> vector5(frame + 0x160);
        Pointer<BoxCorners> boxCorners(frame + 0x170);
        Pointer<FVector> vector6(frame + 0x290);
        Pointer<FVector> vector7(frame + 0x3b0);
        Pointer<IntRect> intRect2(frame + 0x3c0);
        Pointer<IntRect> intRect3(frame + 0x3d0);
        Pointer<IntRect> intRect4(frame + 0x3e0);
        Pointer<IntRect> intRect5(frame + 0x3f0);
        Pointer<IntRect> intRect6(frame + 0x400);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x418);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x420);
        World &w = world();
        int n, n2, n3, n4, gameMode, nearParts;
        Pointer<CMainChara> edChara;
        Float x4, y4, z;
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
                *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x269400);
                Float f2 = 2.0f;
                Float f3 = 0.0f;
                Float f4 = 0.0f;
                if (w.edDrawSwitches[0])
                {
                    f2 = 3.0f;
                    f3 = 3.0f;
                    f4 = 3.0f;
                }
                int fptosi2 = fptosi(f3);
                int fptosi3 = fptosi(f2);
                int fptosi4 = fptosi(f4);
                int fptosi5 = fptosi(f2);
                CEditGround_Draw(w.editGround, w.editNowTime, 1, fptosi2, fptosi3, fptosi4, fptosi5);
                if (w.edDrawSwitches[0])
                {
                    *Pointer<Quad>(vector2.address) = *Pointer<Quad>(0x269410);
                    sceVu0CopyVector(vector.address, *ECursorFrame + 544);
                    vector2->y = w.edAngleNow;
                    vector->y = CEditGround_GetAlt(w.editGround, vector->x, vector->y, vector->z);
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, vector, NowPartsCursorPos, w.edAngle, vector2, 1);
                }
                CTextureManager_ReloadTexture(TexManager, 0, 2);
                CTextureAnime_TexAnime(TexAnime, 2);
                int fptosi6 = fptosi(f3);
                int fptosi7 = fptosi(f2);
                CEditGround_Draw(w.editGround, w.editNowTime, 2, fptosi6, fptosi7, 0, 3);
                if (w.edDrawSwitches[0])
                {
                    *Pointer<Quad>(vector4.address) = *Pointer<Quad>(0x269420);
                    sceVu0CopyVector(vector3.address, *ECursorFrame + 544);
                    vector4->y = w.edAngleNow;
                    vector3->y = CEditGround_GetAlt(w.editGround, vector3->x, vector3->y, vector3->z);
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, vector3, NowPartsCursorPos, w.edAngle, vector4, 2);
                }
                if (FishingDrawCheck())
                {
                    FishingDrawFish();
                    FishLineDraw(0);
                }
                CTextureManager_ReloadTexture(TexManager, 0, 21);
                CTextureAnime_TexAnime(TexAnime, 21);
                CEditGround_DrawWater(w.editGround, 21);
                int gameMode2 = w.gameMode;
                if (gameMode2 == 10 || gameMode2 == 5 || gameMode2 == 7 || gameMode2 == 9 || !gameMode2 || gameMode2 == 3 || gameMode2 == 14 || gameMode2 == 2 || gameMode2 == 4 || gameMode2 == 16 || gameMode2 == 1)
                {
                    MGGetFBuffTex(frame + 0x410);
                    intRect->x = 0;
                    intRect->y = 0;
                    intRect->w = 640;
                    intRect->h = 224;
                    Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29ab88 /* "water_buff" */, -1));
                    gsTex0Reg->value = texture2->tex0;
                    MGMoveImage(frame + 0x410, intRect, gsTex0Reg, 0, 0, 0);
                    CCamera_GetRef(MainCamera, frame + 0x120);
                    Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
                    gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
                    MGSetGsZBUF(gsZbufFields);
                    CEditGround_DrawWaterSurface(w.editGround, w.talkCamera);
                    MGSetGsZBUF(mgZBuffer);
                }
                CEditGround_DrawRipple(w.editGround, 21);
                *Pointer<uint64_t>(frame + 0x428) = *Pointer<uint64_t>(0x2a1f70);
                if (w.edDrawSwitches[2])
                {
                    int n5 = 2;
                    Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
                    if (configData->depthOfField)
                        n5 = 1;
                    EdDrawDOF(n5);
                }
            }
            if (FishingDrawCheck())
                FishLineDraw(1);
            if (w.gameMode == 14)
                EdEventBackSpriteDraw();
            w.mainClearedWord = 0;
            if (w.gameMode == 14)
                EdDrawItem();
            int gameMode2 = w.gameMode;
            if (gameMode2 != 11 && gameMode2 != 3 && gameMode2 != 14 && gameMode2 != 2 && gameMode2 != 16 && gameMode2 != 1)
            {
                if (gameMode2 != 7 && gameMode2 != 9)
                    goto L1;
                w.charaStepHold = 1;
                Pointer<CMainChara> edChara2 = w.edChara;
                callAt<void>(edChara2->chara.vtable->step, int(edChara2.address));
                Pointer<CMainChara> edChara3 = w.edChara;
                callAt<void>(edChara3->chara.vtable->shadowStep, int(edChara3.address));
                for (int i = 0; turn(i < 10); i++)
                {
                    int n5 = EdVillager[i].on != 0;
                    if (n5)
                        n5 = EdVillager[i].homeReady != 0;
                    if (n5 & 255)
                    {
                        int seqOn = EdVillager[i].seqOn;
                        EdVillager[i].seqOn = 0;
                        callAt<void>(EdVillager[i].vtable->step, int((EdVillager + i).address));
                        callAt<void>(EdVillager[i].vtable->shadowStep, int((EdVillager + i).address));
                        EdVillager[i].seqOn = seqOn;
                    }
                }
                w.charaStepHold = 0;
            }
            n = 0;
            n2 = 1;
            n3 = 3;
            n4 = frame + 0x130;
            if (w.gameMode == 2 || EdSystemMesCheck())
                n2 = 0;
            if (EdCheckViewMode())
                n3 = 0;
            gameMode = w.gameMode;
            if (gameMode == 11)
                n4 = 0;
            else
            {
                for (int i = 0; turn(i < 10); i++)
                    *Pointer<uint32_t>(i * 4 + editMainDrawFrame.address + 304) = 3;
            }
            if (gameMode == 14)
                n = g_EdEventInfo.address;
            edChara = w.edChara;
            callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(vector5.address));
            vector5->y += 10.0f;
            x4 = vector5->x;
            boxCorners->minX = x4 - 100.0f;
            y4 = vector5->y;
            boxCorners->minY = y4 - 100.0f;
            z = vector5->z;
            boxCorners->minZ = z - 100.0f;
            boxCorners->minW = 1.0f;
            boxCorners->maxX = 100.0f + x4;
            boxCorners->maxY = 100.0f + y4;
            boxCorners->maxZ = 100.0f + z;
            boxCorners->maxW = 1.0f;
            nearParts = CEditGround_GetNearParts(w.editGround, frame + 0x190, 64, boxCorners, 0);
            CCharacter_ClearPointLight(w.edChara);
            for (int i = 0; turn(i < nearParts); i++)
            {
                Pointer<CMapParts> mapParts(*Pointer<uint32_t>(i * 4 + editMainDrawFrame.address + 400));
                int frames = mapParts->frames[0].address;
                if (frames)
                {
                    CMapParts_GetPosition(mapParts, vector6);
                    CFrame_SetPosition(frames, vector6);
                    int n5 = *Pointer<uint32_t>(i * 4 + editMainDrawFrame.address + 400);
                    callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n5 + 160) + 88), n5, int(vector6.address));
                    CFrame_SetRotation(frames, vector6->x, vector6->y, vector6->z);
                    for (int i2 = 0; turn(i2 < 24); i2++)
                    {
                        int n6 = (i2 << 2) + *Pointer<uint32_t>(i * 4 + editMainDrawFrame.address + 400);
                        int n7 = *Pointer<uint32_t>(n6 + 568);
                        if (*Pointer<uint32_t>(n6 + 472) && n7)
                        {
                            int n8 = *Pointer<uint32_t>(n7 + 16);
                            if ((n8 == 1 || n8 == 3 || n8 == 2) && *Pointer<uint32_t>(n7 + 32) && CheckEditEffect(n7, w.editNowTime))
                            {
                                CFrame_GetWorldPosition(*Pointer<uint32_t>(n7 + 32), frame + 0x2a0, n7 + 48);
                                Float distVector2 = DistVector2(vector5, frame + 0x2a0);
                                if (distVector2 <= 40.0f)
                                {
                                    Float f2 = 80.0f + Float(rand() % 48);
                                    editMainDrawFrame->lightPos.w = distVector2;
                                    CCharacter_SetPointLight(w.edChara, frame + 0x2a0, 5.0f, 40.0f, f2, f2, f2, 128.0f);
                                }
                            }
                        }
                    }
                }
            }
            EdDrawCharacter(w.edChara, n3, 10, EdVillager, n4, n2, n);
        L1:
            if (!w.edMapFlag[1] && !w.edMapFlag[0])
            {
                MGGetPLight(frame + 0x2b0, frame + 0x330);
                sceVu0CopyMatrix(frame + 0x2f0, frame + 0x2b0);
                EdLimitShadowLight(frame + 0x2f0, 3.0f);
                MGSetPLight(frame + 0x2f0, frame + 0x330);
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<Quad>(frame + 0x370) = *Pointer<Quad>(0x269430);
                Pointer<EditMapInfo> editMapList = w.editMapList;
                editMainDrawFrame->shadowDepths[1] = editMapList->shadowNear;
                editMainDrawFrame->shadowDepths[2] = editMapList->shadowFar;
                if (w.edDrawSwitches[0])
                {
                    Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29ab98 /* "shadow_buff" */, -1));
                    MGBeginDrawShadow(int(texture2->tex0));
                    CEditGround_DrawShadow(w.editGround, 1, 0.0f, Float(100000));
                    MGEndDrawShadow(32);
                }
                else
                {
                    if (editMapList->shadowLevel > 0)
                    {
                        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29ab98 /* "shadow_buff" */, -1));
                        MGBeginDrawShadow(int(texture2->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, editMainDrawFrame->shadowDepths[0], editMainDrawFrame->shadowDepths[1]);
                        MGEndDrawShadow(uint8_t(w.editMapList->shadowAlphaNear));
                    }
                    if (w.editMapList->shadowLevel >= 2)
                    {
                        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29ab98 /* "shadow_buff" */, -1));
                        MGBeginDrawShadow(int(texture2->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, editMainDrawFrame->shadowDepths[1], editMainDrawFrame->shadowDepths[2]);
                        MGEndDrawShadow(uint8_t(w.editMapList->shadowAlphaFar));
                    }
                }
                MGSetPLight(frame + 0x2b0, frame + 0x330);
            }
            for (int i = 0; turn(i < 4); i++)
            {
                CTextureManager_ReloadTexture(TexManager, 0, i + 27);
                int n5 = i * 4528;
                CCharacter_TextureAnime(w.edVillagers + n5, i + 27);
                Pointer<CCharacter> character2(w.edVillagers + n5);
                callAt<void>(character2->vtable->draw, int(character2.address));
            }
            if (!w.edMapFlag[0])
            {
                CTextureManager_ReloadTexture(TexManager, 0, 24);
                CRunEffect_Lighting(RunEffect, 1);
                CRunEffect_Draw(RunEffect);
                int gameMode3 = w.gameMode;
                if (uint32_t(gameMode3) < 17)
                {
                    jumpTable();
                    switch (gameMode3)
                    {
                    case 6:
                    case 8:
                    case 12:
                    case 13:
                    case 15:
                        goto L2;
                    case 9:
                    case 10:
                        break;
                    default:
                        if (!w.edPaused)
                        {
                            EditEffectStep();
                            CWind_GetWind(EdWind, frame + 0x380);
                            EffectMacroStep(frame + 0x380);
                            CRunEffect_Step(RunEffect);
                            CEffectGroup_Step(EdEffectGroup, 1);
                            if (w.edNowMap == 1)
                            {
                                *Pointer<Quad>(frame + 0x390) = *Pointer<Quad>(0x269440);
                                *Pointer<Quad>(frame + 0x3a0) = *Pointer<Quad>(0x269450);
                                for (int i = 0; turn(i < 5); i++)
                                {
                                    EffectWaterSpray(EdEffectGroup, frame + 0x390, frame + 0x3a0, 10, i);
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
            L2:
                if (!w.edDrawSwitches[0])
                    EdDrawLensFlare(w.editNowTime, SunFrame);
            }
            if (w.gameMode == 14)
            {
                EdEventSpriteDraw();
                EBDraw();
                if (edEventInfo().screenFilter)
                {
                    sceVu0CopyVector(vector7.address, 0x1d3d4e0);
                    intRect2->x = 0;
                    intRect2->y = 0;
                    intRect2->w = 10240;
                    intRect2->h = 3584;
                    int n5 = fptosi(vector7->x) & 255;
                    int n6 = fptosi(vector7->y) & 255;
                    int n7 = fptosi(vector7->z) & 255;
                    MGFillBox(intRect2, n5, n6, n7, fptosi(vector7->w) & 255);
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
            int gameMode3 = w.gameMode;
            if (gameMode3 == 2 || gameMode3 == 16 || gameMode3 == 14 || gameMode3 == 4)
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
                    int n5 = totalCount - partsInfo->placedCount;
                    int n6 = n5 * 5;
                    intRect3->x = 7328;
                    intRect3->y = 3064;
                    intRect3->w = 1664;
                    intRect3->h = 112;
                    MGFillBox(intRect3, 20, 20, 20, 128);
                    intRect4->x = 7360;
                    intRect4->y = 3080;
                    intRect4->w = 1600;
                    intRect4->h = 80;
                    MGFillBox(intRect4, 100, 100, 100, 128);
                    intRect5->x = 7360;
                    intRect5->y = 3080;
                    intRect5->w = (n6 * 20 / totalCount) << 4;
                    intRect5->h = 80;
                    MGFillBox(intRect5, 180, 100, 40, 128);
                    DrawAtraBuildNum(partsInfo, 460, 385, 128);
                }
            }
            EdFadeInOut();
            if (w.edBlackFrame)
            {
                intRect6->x = 0;
                intRect6->y = 0;
                intRect6->w = 10240;
                intRect6->h = 3584;
                MGFillBox(intRect6, 0, 0, 0, 128);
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
        Pointer<IntRect> intRect(frame + 0x20);
        Pointer<IntRect> intRect2(frame + 0x30);
        Pointer<IntRect> intRect3(frame + 0x40);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        EdDrawSysCursor(AddressOf(w.editMapList, eventPoints[0]), 256);
        if (!FishingDrawCheck())
            EdDrawClock(0, 0);
        DrawDay();
        int n = int16_t(*Pointer<uint16_t>(0x2a1f7c /* "e" */));
        *Pointer<uint32_t>(frame + 0x58) = *Pointer<uint32_t>(0x2a1f78 /* "pause" */);
        *Pointer<uint16_t>(frame + 0x58 + 4) = n;
        if (uint32_t(w.gameMode - 9) >= 2 && !w.edPaused)
            return;
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 10240;
        intRect->h = 3584;
        MGFillBox(intRect, 0, 0, 0, 64);
        setbilinear(0);
        intRect3->x = 0;
        intRect3->y = 0;
        intRect3->w = 128;
        intRect3->h = 40;
        intRect2->x = 256;
        intRect2->y = 204;
        intRect2->w = 128;
        intRect2->h = 40;
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, frame + 0x58, -1), intRect2, intRect3, 128);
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
        w.drawNpcCursor = uint32_t(w.gameMode ^ 1) < 1;
        if (w.edEventLock)
            w.drawNpcCursor = 0;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        w.drawClock = (configData->clockOption != 0 ^ 1) & 255;
        if (!w.edEventLock)
            return;
        w.drawClock = 0;
    }

    // void EdDrawSky(float, CFrameVu1 **, CFrame **, CFrameVu1 *, CCamera *, int *): the town's sky drawn by the time
    // of day (its models' place, scale and turn, the sun and the clouds, their ambient light).
    DC_FUNCTION(0x187f90, "EdDrawSky__FfPP9CFrameVu1PP6CFrameP9CFrameVu1P7CCameraPi", void, EdDrawSky, (Float a0, int a1, Pointer<CFrame> a2, int a3, int a4, int a5))
    {
        Frame<0x160> frame;
        Pointer<EdDrawSkyFrame> edDrawSkyFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FMatrix> matrix(frame + 0x100);
        Pointer<FVector> vector2(frame + 0x140);
        Pointer<FVector> vector3(frame + 0x150);
        Float f2 = a0;
        sceVu0UnitMatrix(matrix.address);
        matrix->m31 = Float(2100);
        uint32_t fptosi2 = fptosi(f2 / 3.0f);
        int n = fptosi2 + 1;
        if (world().editMapList->timeStop)
        {
            f2 = 0.0f;
            fptosi2 = 0;
            n = 0;
        }
        if (n >= 4)
            n = 0;
        uint32_t n2 = *Pointer<uint32_t>(a1 + fptosi2 * 4);
        uint32_t n3 = *Pointer<uint32_t>(a1 + n * 4);
        CCamera_GetPos(a4, vector2);
        if (!*Pointer<uint32_t>(a5))
            vector2->x = 0.0f;
        if (!*Pointer<uint32_t>(a5 + 4))
            vector2->y = 0.0f;
        if (!*Pointer<uint32_t>(a5 + 8))
            vector2->z = 0.0f;
        sceVu0CopyVector(vector3.address, vector2.address);
        vector3->y -= 50.0f;
        mgRenderInfo().skyFlag = 1;
        if (a3)
            CFrame_SetPosition(a3, vector3);
        if (a3)
            CFrame_SetScale2(a3, 1.0f, 1.0f, 1.0f);
        MGDraw(a3);
        if (a3)
            CFrame_SetPosition(a3, vector3);
        if (a3)
            CFrame_SetScale2(a3, 1.0f, -1.0f, 1.0f);
        MGDraw(a3);
        mgRenderInfo().skyFlag = 0;
        MGGetAmbient(frame + 0xf0);
        sceVu0CopyVector(vector.address, frame + 0xf0);
        int n4 = 0;
        int n5 = 2;
        if (f2 >= 9.0f && f2 < 12.0f)
            n5 = 3;
        if (f2 >= 0.0f && f2 < 3.5f)
            n5 = 0;
        if (f2 >= 3.5f && f2 < 5.5f)
            n5 = 1;
        int n6 = n5 + 1;
        if (n6 >= 4)
            n6 = 0;
        int n7 = *Pointer<uint32_t>(a2.address + n5 * 4);
        int collisionFlags = *Pointer<uint32_t>(a2.address + n6 * 4);
        int n8 = *Pointer<uint32_t>(int(AddressOf(a2, gap008[0]).address));
        if (world().editMapList->timeStop)
        {
            n6 = 0;
            n5 = 0;
            collisionFlags = a2->collisionFlags;
            n7 = collisionFlags;
            n8 = collisionFlags;
        }
        if (f2 > 11.5f && f2 < 12.0f)
        {
            vector->w = 2.0f * (128.0f * (12.0f - f2));
            n4 = 1;
        }
        if (f2 > 3.0f && f2 < 3.5f)
        {
            vector->w = 2.0f * (128.0f * (3.5f - f2));
            n4 = 1;
        }
        Float w = vector->w;
        Float f3 = f2;
        if (f2 > 10.0f)
            f3 = f2 - 12.0f;
        Float f4 = 3.141592f * ((2.0f + f3) / 6.0f) - 1.5707964f;
        if (f4 > 3.141592f)
            f4 -= 6.283184f;
        Float f5 = 1.2f * (3.141592f * ((f2 - 4.0f) / 6.0f) - 1.5707964f);
        if (n5 != 2)
        {
            Float f6;
            if (f4 < 0.0f)
                f6 = -f4;
            else
                f6 = f4;
            if (f6 < 1.57f)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                if (n4)
                {
                    edDrawSkyFrame->ambient.w = 128.0f - w;
                    MGSetAmbient(vector);
                    if (n6 != 2 && collisionFlags)
                    {
                        CFrame_SetTransMatrix(collisionFlags, matrix);
                        CFrame_SetRotation(collisionFlags, 0.0f, 0.0f, f4);
                        CFrame_SetPosition(collisionFlags, vector2);
                        MGDraw(collisionFlags);
                    }
                }
                edDrawSkyFrame->ambient.w = w;
                if (n5 != 2 && n7)
                {
                    CFrame_SetTransMatrix(n7, matrix);
                    MGSetAmbient(vector);
                    CFrame_SetRotation(n7, 0.0f, 0.0f, f4);
                    CFrame_SetPosition(n7, vector2);
                    MGDraw(n7);
                }
            }
        }
        mgRenderInfo().skyFlag = 1;
        if (a3)
            CFrame_SetPosition(a3, vector3);
        if (a3)
            CFrame_SetScale2(a3, 1.0f, -1.0f, 1.0f);
        MGDraw(a3);
        mgRenderInfo().skyFlag = 0;
        edDrawSkyFrame->ambient.w = 128.0f;
        int n9 = 0;
        if (f2 > 2.0f && f2 < 3.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (3.0f - f2);
            n9 = 1;
        }
        if (f2 > 5.0f && f2 < 6.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (6.0f - f2);
            n9 = 1;
        }
        if (f2 > 8.0f && f2 < 9.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (9.0f - f2);
            n9 = 1;
        }
        if (f2 > 11.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (12.0f - f2);
            n9 = 1;
        }
        Float w2 = edDrawSkyFrame->ambient.w;
        if (n9)
        {
            edDrawSkyFrame->ambient.w = 128.0f - w2;
            MGSetAmbient(vector);
            CTextureManager_ReloadTexture(TexManager, 0, n + 3);
            int n10 = n3;
            if (n10)
                CFrame_SetPosition(n10, vector2);
            MGDraw(n3);
        }
        edDrawSkyFrame->ambient.w = w2;
        MGSetAmbient(vector);
        CTextureManager_ReloadTexture(TexManager, 0, fptosi2 + 3);
        int n10 = n2;
        if (n10)
            CFrame_SetPosition(n10, vector2);
        MGDraw(n2);
        MGSetAmbient(frame + 0xf0);
        if (n5 == 2 && n8)
        {
            edDrawSkyFrame->ambient.w = 0.0f;
            if (f2 > 5.5f && game_dpflt(fptodp(f2), 0x4022000000000000))
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                edDrawSkyFrame->ambient.w = 128.0f;
                if (f2 > 5.5f && f2 < 6.0f)
                    edDrawSkyFrame->ambient.w = 128.0f - 2.0f * (128.0f * (6.0f - f2));
                if (f2 > 8.5f && f2 < 9.0f)
                    edDrawSkyFrame->ambient.w = 2.0f * (128.0f * (9.0f - f2));
                MGSetAmbient(vector);
                CFrame_SetTransMatrix(n8, matrix);
                CFrame_SetRotation(n8, 0.0f, 0.0f, f5);
                CFrame_SetPosition(n8, vector2);
                MGDraw(n8);
            }
        }
        MGSetAmbient(frame + 0xf0);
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
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 88;
        intRect2->h = 80;
        intRect->x = a0 + 520;
        intRect->y = a1 + 14;
        intRect->w = 88;
        intRect->h = 80;
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, 0x29ac18 /* "dayclock" */, -1), intRect, intRect2, 128);
        Float f2 = 0.5235987f + (3.141592f - 3.141592f * (2.0f * (w.editNowTime / 12.0f)));
        intRect4->x = 88;
        intRect4->y = 0;
        intRect4->w = 22;
        intRect4->h = 40;
        intRect3->x = a0 + 564;
        intRect3->y = a1 + 54;
        intRect3->w = 22;
        intRect3->h = 40;
        int vif1Packet2 = GetVif1Packet();
        set2DSpriteRot(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x29ac18 /* "dayclock" */, -1), intRect3, intRect4, 12, 40, f2, 128);
    }

    // EdLimitShadowLight(float (*)[4], float): a leaf (no calls).
    DC_FUNCTION(0x187f50, "EdLimitShadowLight__FPA4_ff", void, EdLimitShadowLight, (int a0, Float a1))
    {
        Float f2 = asFloat(*Pointer<uint32_t>(a0 + 16)) * a1;
        *Pointer<uint32_t>(a0 + 16) = f2.bits;
        if (f2 >= 1.0f)
            return;
        *Pointer<uint32_t>(a0 + 16) = 0x3f800000;
    }

    // EdDrawLensFlare(float, CFrame **): it calls fptosi, EdCheckTime, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // fptoui, MGRotTransPers2D, GetVif1Packet, CTextureManager::ReloadTexture and others.
    DC_FUNCTION(0x188a20, "EdDrawLensFlare__FfPP6CFrame", void, EdDrawLensFlare, (Float a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        int fptosi2 = fptosi(a0 / 3.0f);
        if (EdCheckTime(a0, 10.0f, 4.0f) && *Pointer<uint32_t>(a1 + fptosi2 * 4))
        {
            *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x269a30);
            int frame2 = 0;
            if (!fptosi2)
                frame2 = CFrame_SearchFrame(*Pointer<uint32_t>(a1 + fptosi2 * 4), 0x29b0c8 /* "sun1" */);
            if (fptosi2 == 1)
                frame2 = CFrame_SearchFrame(*Pointer<uint32_t>(a1 + fptosi2 * 4), 0x29b0d0 /* "sun2" */);
            if (fptosi2 == 3)
                frame2 = CFrame_SearchFrame(*Pointer<uint32_t>(a1 + fptosi2 * 4), 0x29b0d8 /* "moon" */);
            if (frame2)
                CFrame_GetWorldPosition(frame2, frame + 0x60, frame + 0x80);
            if (asFloat(*Pointer<uint32_t>(frame + 0x64)) >= -100.0f)
            {
                Float f2 = a0 - Float(fptosi(a0));
                Float f3 = 1.0f - f2;
                int fptosi3 = fptosi(a0);
                int n = fptosi3 + 1;
                if (n >= 12)
                    n = 0;
                int n2 = fptoui(f3 * color[fptosi3].red + f2 * color[n].red) & 255;
                int n3 = fptoui(f3 * color[fptosi3].green + f2 * color[n].green) & 255;
                int n4 = fptoui(f3 * color[fptosi3].blue + f2 * color[n].blue) & 255;
                if (MGRotTransPers2D(intVector, frame + 0x60, 0))
                {
                    mgPickZBuff().on = 1;
                    mgPickZBuff().x = intVector->x;
                    mgPickZBuff().y = intVector->y;
                    int depth2 = mgPickZBuff().depth;
                    if (depth2 >= 0 && intVector->z + 100 >= depth2)
                    {
                        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 23);
                        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b0e0 /* "lensfler" */, 23);
                        if (texture2)
                            LensFlare(texture2, frame + 0x60, n2, n3, n4);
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
    DC_FUNCTION(0x178170, "EdSetClock__Ff", void, EdSetClock, (Float a0))
    {
        if (a0 < 0.0f)
            return;
        if (a0 > 24.0f)
            return;
        world().editNowTime = ConvertTime(a0);
    }

    // EdExitLoop(): a leaf (no calls).
    DC_FUNCTION(0x178110, "EdExitLoop__Fv", void, EdExitLoop, ())
    {
        world().editExitLoop = 1;
    }
}
