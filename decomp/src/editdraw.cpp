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
        Pointer<FVector> at(frame + 0xe0);
        Pointer<FVector> pos2(frame + 0xf0);
        Pointer<FVector> at2(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<FVector> ref(frame + 0x120);
        Pointer<uint32_t> values2(frame + 0x130);
        Pointer<FVector> position(frame + 0x160);
        Pointer<BoxCorners> boxCorners(frame + 0x170);
        Pointer<uint32_t> values3(frame + 0x190);
        Pointer<FVector> position2(frame + 0x290);
        Pointer<FVector> worldPos(frame + 0x2a0);
        Pointer<FMatrix> light(frame + 0x2b0);
        Pointer<FMatrix> light2(frame + 0x2f0);
        Pointer<FMatrix> color(frame + 0x330);
        Pointer<FVector> pos3(frame + 0x380);
        Pointer<FVector> pos4(frame + 0x390);
        Pointer<FVector> dir(frame + 0x3a0);
        Pointer<FVector> filter(frame + 0x3b0);
        Pointer<IntRect> box(frame + 0x3c0);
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
                Float lodLevel = 2.0f;
                Float drawMode = 0.0f;
                Float moreDrawMode = 0.0f;
                if (w.edDrawSwitches[0])
                {
                    lodLevel = 3.0f;
                    drawMode = 3.0f;
                    moreDrawMode = 3.0f;
                }
                int drawFlags = fptosi(drawMode);
                int lod = fptosi(lodLevel);
                int moreDrawFlags = fptosi(moreDrawMode);
                int moreLod = fptosi(lodLevel);
                CEditGround_Draw(w.editGround, w.editNowTime, 1, drawFlags, lod, moreDrawFlags, moreLod);
                if (w.edDrawSwitches[0])
                {
                    *at = {0.0f, 0.0f, 0.0f, 0.0f};
                    sceVu0CopyVector(pos, *ECursorFrame + 544);
                    at->y = w.edAngleNow;
                    pos->y = CEditGround_GetAlt(w.editGround, pos->x, pos->y, pos->z);
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, pos, NowPartsCursorPos, w.edAngle, at, 1);
                }
                CTextureManager_ReloadTexture(TexManager, 0, 2);
                CTextureAnime_TexAnime(TexAnime, 2);
                int dofLevel = fptosi(drawMode);
                lod = fptosi(lodLevel);
                CEditGround_Draw(w.editGround, w.editNowTime, 2, dofLevel, lod, 0, 3);
                if (w.edDrawSwitches[0])
                {
                    *at2 = {0.0f, 0.0f, 0.0f, 0.0f};
                    sceVu0CopyVector(pos2, *ECursorFrame + 544);
                    at2->y = w.edAngleNow;
                    pos2->y = CEditGround_GetAlt(w.editGround, pos2->x, pos2->y, pos2->z);
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, pos2, NowPartsCursorPos, w.edAngle, at2, 2);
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
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "water_buff", -1);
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
                    dofLevel = 2;
                    Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
                    if (configData->depthOfField)
                        dofLevel = 1;
                    EdDrawDOF(dofLevel);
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
                edChara->vtable->step(edChara);
                edChara = w.edChara;
                edChara->vtable->shadowStep(edChara);
                for (int i = 0; turn(i < 10); i++)
                {
                    if ((EdVillager[i].on && EdVillager[i].homeReady) & 255)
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
                Pointer<EdEventInfo> edEventInfo(nullptr);
                int flag = 1;
                int drawFlags = 3;
                int npcDrawFlags = values2.address;
                if (w.gameMode == 2 || EdSystemMesCheck())
                    flag = 0;
                if (EdCheckViewMode())
                    drawFlags = 0;
                int gameMode = w.gameMode;
                if (gameMode == 11)
                    npcDrawFlags = 0;
                else
                {
                    for (int i = 0; turn(i < 10); i++)
                        values2[i] = 3;
                }
                if (gameMode == 14)
                    edEventInfo = g_EdEventInfo;
                Pointer<CMainChara> edChara = w.edChara;
                edChara->vtable->getPositionPtr(edChara, position);
                position->y += 10.0f;
                Float x = position->x;
                boxCorners->minX = x - 100.0f;
                Float y = position->y;
                boxCorners->minY = y - 100.0f;
                Float z = position->z;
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
                        CMapParts_GetPosition(mapParts, position2);
                        CFrame_SetPosition(frame2, position2);
                        Pointer<Pointer<int>> words(values3[i]);
                        callAt<void>(words[40][22], words, position2);
                        CFrame_SetRotation(frame2, position2->x, position2->y, position2->z);
                        for (int i2 = 0; turn(i2 < 24); i2++)
                        {
                            Pointer<int> words2(values3[i]);
                            Pointer<EditEffectInfo> info(words2[i2 + 142]);
                            if (words2[i2 + 118] && info)
                            {
                                int kind = info->kind;
                                if ((kind == 1 || kind == 3 || kind == 2) && info->frame && CheckEditEffect(info, w.editNowTime))
                                {
                                    CFrame_GetWorldPosition(info->frame, worldPos, AddressOf(info, position));
                                    Float distance = DistVector2(position, worldPos);
                                    if (distance <= 40.0f)
                                    {
                                        Float colorB = 80.0f + Float(rand() % 48);
                                        editMainDrawFrame->lightPos.w = distance;
                                        CCharacter_SetPointLight(w.edChara, worldPos, 5.0f, 40.0f, colorB, colorB, colorB, 128.0f);
                                    }
                                }
                            }
                        }
                    }
                }
                EdDrawCharacter(w.edChara, drawFlags, 10, EdVillager, npcDrawFlags, flag, edEventInfo);
                break;
            }
            }
            if (!w.edMapFlag[1] && !w.edMapFlag[0])
            {
                MGGetPLight(light, color);
                sceVu0CopyMatrix(light2, light);
                EdLimitShadowLight(light2, 3.0f);
                MGSetPLight(light2, color);
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                copyBytes(AddressOf(editMainDrawFrame, shadowDepths[0]), 0x269430, 16);
                Pointer<EditMapInfo> editMapList = w.editMapList;
                editMainDrawFrame->shadowDepths[1] = editMapList->shadowNear;
                editMainDrawFrame->shadowDepths[2] = editMapList->shadowFar;
                if (w.edDrawSwitches[0])
                {
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "shadow_buff", -1);
                    MGBeginDrawShadow(int(texture->tex0));
                    CEditGround_DrawShadow(w.editGround, 1, 0.0f, Float(100000));
                    MGEndDrawShadow(32);
                }
                else
                {
                    if (editMapList->shadowLevel > 0)
                    {
                        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "shadow_buff", -1);
                        MGBeginDrawShadow(int(texture->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, editMainDrawFrame->shadowDepths[0], editMainDrawFrame->shadowDepths[1]);
                        MGEndDrawShadow(uint8_t(w.editMapList->shadowAlphaNear));
                    }
                    if (w.editMapList->shadowLevel >= 2)
                    {
                        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "shadow_buff", -1);
                        MGBeginDrawShadow(int(texture->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, editMainDrawFrame->shadowDepths[1], editMainDrawFrame->shadowDepths[2]);
                        MGEndDrawShadow(uint8_t(w.editMapList->shadowAlphaFar));
                    }
                }
                MGSetPLight(light, color);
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
                                *pos4 = FVector{800.0f, -20.0f, 1300.0f, 1.0f};
                                *dir = FVector{10.0f, 7.0f, 10.0f, 1.0f};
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
                    sceVu0CopyVector(filter, AddressOf(g_EdEventInfo, filter));
                    *box = {0, 0, 10240, 3584};
                    int x = fptosi(filter->x) & 255;
                    int y = fptosi(filter->y) & 255;
                    int z = fptosi(filter->z) & 255;
                    MGFillBox(box, x, y, z, fptosi(filter->w) & 255);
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
            if (w.gameMode == 2 || w.gameMode == 16 || w.gameMode == 14 || w.gameMode == 4)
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
                    int barWidth = (totalCount - partsInfo->placedCount) * 5;
                    MGFillBox(Rect(7328, 3064, 1664, 112), 20, 20, 20, 128);
                    MGFillBox(Rect(7360, 3080, 1600, 80), 100, 100, 100, 128);
                    MGFillBox(Rect(7360, 3080, (barWidth * 20 / totalCount) << 4, 80), 180, 100, 40, 128);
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
        Pointer<IntRect> dest(frame + 0x30);
        Pointer<IntRect> source(frame + 0x40);
        Pointer<char> name(frame + 0x58);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        EdDrawSysCursor(AddressOf(w.editMapList, eventPoints[0]), 256);
        if (!FishingDrawCheck())
            EdDrawClock(0, 0);
        DrawDay();
        copyBytes(name, "pause", 6);
        if (uint32_t(w.gameMode - 9) >= 2 && !w.edPaused)
            return;
        MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 64);
        setbilinear(0);
        *source = {0, 0, 128, 40};
        *dest = {256, 204, 128, 40};
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, name, -1), dest, source, 128);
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
    DC_FUNCTION(0x187f90, "EdDrawSky__FfPP9CFrameVu1PP6CFrameP9CFrameVu1P7CCameraPi", void, EdDrawSky, (Float editNowTime, Pointer<int> skyFrames, Pointer<CFrame> frame2, Pointer<CFrameVu1> frame3, Pointer<CCamera> camera2, Pointer<int> skyFollow))
    {
        Frame<0x160> frame;
        Pointer<EdDrawSkyFrame> edDrawSkyFrame(frame + 0x0);
        Pointer<FVector> color(frame + 0xe0);
        Pointer<FVector> color2(frame + 0xf0);
        Pointer<FMatrix> transform(frame + 0x100);
        Pointer<FVector> position(frame + 0x140);
        Pointer<FVector> position2(frame + 0x150);
        Float hour = editNowTime;
        sceVu0UnitMatrix(transform);
        transform->m31 = Float(2100);
        uint32_t skyNo = fptosi(hour / 3.0f);
        int nextSky = skyNo + 1;
        if (world().editMapList->timeStop)
        {
            hour = 0.0f;
            skyNo = 0;
            nextSky = 0;
        }
        if (nextSky >= 4)
            nextSky = 0;
        uint32_t frame4 = skyFrames[int(skyNo)];
        uint32_t frame5 = skyFrames[nextSky];
        CCamera_GetPos(camera2, position);
        if (!*skyFollow)
            position->x = 0.0f;
        if (!skyFollow[1])
            position->y = 0.0f;
        if (!skyFollow[2])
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
        MGGetAmbient(color2);
        sceVu0CopyVector(color, color2);
        int flag = 0;
        int layer = 2;
        if (hour >= 9.0f && hour < 12.0f)
            layer = 3;
        if (hour >= 0.0f && hour < 3.5f)
            layer = 0;
        if (hour >= 3.5f && hour < 5.5f)
            layer = 1;
        int nextLayer = layer + 1;
        if (nextLayer >= 4)
            nextLayer = 0;
        Pointer<CFrame> frame6(frame2.as<uint32_t>()[layer]);
        Pointer<CFrame> collisionFlags(frame2.as<uint32_t>()[nextLayer]);
        Pointer<CFrame> frame7(frame2.as<uint32_t>()[2]);
        if (world().editMapList->timeStop)
        {
            nextLayer = 0;
            layer = 0;
            collisionFlags = frame2->collisionFlags;
            frame6 = collisionFlags;
            frame7 = collisionFlags;
        }
        if (hour > 11.5f && hour < 12.0f)
        {
            color->w = 2.0f * (128.0f * (12.0f - hour));
            flag = 1;
        }
        if (hour > 3.0f && hour < 3.5f)
        {
            color->w = 2.0f * (128.0f * (3.5f - hour));
            flag = 1;
        }
        Float w = color->w;
        Float nightHour = hour;
        if (hour > 10.0f)
            nightHour = hour - 12.0f;
        Float z = 3.141592f * ((2.0f + nightHour) / 6.0f) - 1.5707964f;
        if (z > 3.141592f)
            z -= 6.283184f;
        Float z2 = 1.2f * (3.141592f * ((hour - 4.0f) / 6.0f) - 1.5707964f);
        if (layer != 2)
        {
            if (z < 0.0f)
                nightHour = -z;
            else
                nightHour = z;
            if (nightHour < 1.57f)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                if (flag)
                {
                    edDrawSkyFrame->ambient.w = 128.0f - w;
                    MGSetAmbient(color);
                    if (nextLayer != 2 && collisionFlags)
                    {
                        CFrame_SetTransMatrix(collisionFlags, transform);
                        CFrame_SetRotation(collisionFlags, 0.0f, 0.0f, z);
                        CFrame_SetPosition(collisionFlags, position);
                        MGDraw(collisionFlags);
                    }
                }
                edDrawSkyFrame->ambient.w = w;
                if (layer != 2 && frame6)
                {
                    CFrame_SetTransMatrix(frame6, transform);
                    MGSetAmbient(color);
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
        flag = 0;
        if (hour > 2.0f && hour < 3.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (3.0f - hour);
            flag = 1;
        }
        if (hour > 5.0f && hour < 6.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (6.0f - hour);
            flag = 1;
        }
        if (hour > 8.0f && hour < 9.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (9.0f - hour);
            flag = 1;
        }
        if (hour > 11.0f)
        {
            edDrawSkyFrame->ambient.w = 128.0f * (12.0f - hour);
            flag = 1;
        }
        w = edDrawSkyFrame->ambient.w;
        if (flag)
        {
            edDrawSkyFrame->ambient.w = 128.0f - w;
            MGSetAmbient(color);
            CTextureManager_ReloadTexture(TexManager, 0, nextSky + 3);
            frame6 = Pointer<CFrame>(frame5);
            if (frame6)
                CFrame_SetPosition(frame6, position);
            MGDraw(frame5);
        }
        edDrawSkyFrame->ambient.w = w;
        MGSetAmbient(color);
        CTextureManager_ReloadTexture(TexManager, 0, skyNo + 3);
        frame6 = Pointer<CFrame>(frame4);
        if (frame6)
            CFrame_SetPosition(frame6, position);
        MGDraw(frame4);
        MGSetAmbient(color2);
        if (layer == 2 && frame7)
        {
            edDrawSkyFrame->ambient.w = 0.0f;
            if (hour > 5.5f && Double(hour) < 9.0)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                edDrawSkyFrame->ambient.w = 128.0f;
                if (hour > 5.5f && hour < 6.0f)
                    edDrawSkyFrame->ambient.w = 128.0f - 2.0f * (128.0f * (6.0f - hour));
                if (hour > 8.5f && hour < 9.0f)
                    edDrawSkyFrame->ambient.w = 2.0f * (128.0f * (9.0f - hour));
                MGSetAmbient(color);
                CFrame_SetTransMatrix(frame7, transform);
                CFrame_SetRotation(frame7, 0.0f, 0.0f, z2);
                CFrame_SetPosition(frame7, position);
                MGDraw(frame7);
            }
        }
        MGSetAmbient(color2);
    }

    // void EdDrawClock(int, int): the towns' day clock drawn, top right (its face and its hand).
    DC_FUNCTION(0x17db60, "EdDrawClock__Fii", void, EdDrawClock, (int x, int y))
    {
        Frame<0x90> frame;
        Pointer<IntRect> dest(frame + 0x50);
        Pointer<IntRect> source(frame + 0x60);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        World &w = world();
        if (!w.drawClock)
            return;
        if (w.editMapList->timeStop)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        setbilinear(0);
        *source = {0, 0, 88, 80};
        *dest = {x + 520, y + 14, 88, 80};
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, "dayclock", -1), dest, source, 128);
        Float editNowTime = 0.5235987f + (3.141592f - 3.141592f * (2.0f * (w.editNowTime / 12.0f)));
        *intRect2 = {88, 0, 22, 40};
        *intRect = {x + 564, y + 54, 22, 40};
        vif1Packet = GetVif1Packet();
        set2DSpriteRot(vif1Packet, CTextureManager_GetTexture2(TexManager, "dayclock", -1), intRect, intRect2, 12, 40, editNowTime, 128);
    }

    // EdLimitShadowLight(float (*)[4], float): a leaf (no calls).
    DC_FUNCTION(0x187f50, "EdLimitShadowLight__FPA4_ff", void, EdLimitShadowLight, (Pointer<FMatrix> matrix, Float slope))
    {
        Float m = matrix->m10 * slope;
        matrix->m10 = m;
        if (m >= 1.0f)
            return;
        matrix->m10 = 1.0f;
    }

    // EdDrawLensFlare(float, CFrame **): it calls fptosi, EdCheckTime, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // fptoui, MGRotTransPers2D, GetVif1Packet, CTextureManager::ReloadTexture and others.
    DC_FUNCTION(0x188a20, "EdDrawLensFlare__FfPP6CFrame", void, EdDrawLensFlare, (Float now, Pointer<int> frame3))
    {
        Frame<0x90> frame;
        Pointer<FVector> worldPos(frame + 0x60);
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<FVector> local(frame + 0x80);
        int hourNo = fptosi(now / 3.0f);
        if (EdCheckTime(now, 10.0f, 4.0f) && frame3[hourNo])
        {
            *local = {0.0f, 0.0f, 0.0f, 1.0f};
            Pointer<CFrame> frame2(nullptr);
            if (!hourNo)
                frame2 = CFrame_SearchFrame(frame3[hourNo], "sun1");
            if (hourNo == 1)
                frame2 = CFrame_SearchFrame(frame3[hourNo], "sun2");
            if (hourNo == 3)
                frame2 = CFrame_SearchFrame(frame3[hourNo], "moon");
            if (frame2)
                CFrame_GetWorldPosition(frame2, worldPos, local);
            if (worldPos->y >= -100.0f)
            {
                Float blend = now - Float(fptosi(now));
                Float rest = 1.0f - blend;
                hourNo = fptosi(now);
                int nextHour = hourNo + 1;
                if (nextHour >= 12)
                    nextHour = 0;
                int red = fptoui(rest * color[hourNo].red + blend * color[nextHour].red) & 255;
                int green = fptoui(rest * color[hourNo].green + blend * color[nextHour].green) & 255;
                int blue = fptoui(rest * color[hourNo].blue + blend * color[nextHour].blue) & 255;
                if (MGRotTransPers2D(intVector, worldPos, 0))
                {
                    mgPickZBuff().on = 1;
                    mgPickZBuff().x = intVector->x;
                    mgPickZBuff().y = intVector->y;
                    int depth = mgPickZBuff().depth;
                    if (depth >= 0 && intVector->z + 100 >= depth)
                    {
                        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 23);
                        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "lensfler", 23);
                        if (texture)
                            LensFlare(texture, worldPos, red, green, blue);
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
