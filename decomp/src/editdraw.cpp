// The town editor's drawing (MainDraw): the map's two flags, the black frame flag and a word main also clears left
// guest RAM for the native world (world.h: edMapFlag, edBlackFrame, mainClearedWord).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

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
        World &w = world();
        Float f, f2, f3, x, y, z, distVector2, f4;
        int fptosi2, fptosi3, fptosi4, fptosi5, n, fptosi6, fptosi7, n2, gameMode, n3;
        int gameMode2, i, n4, n5, seqOn, n6, n7, n8, n9, gameMode3;
        int i2, n10, nearParts, i3, n11, frames, n12, i4, n13, n14;
        int n15, i5, n16, gameMode4, i6, n17, n18, n19, gameMode5, totalCount;
        int n20, n21;
        Pointer<CTexture> texture2, texture22, texture23, texture24;
        Pointer<GsTex0Reg> gsTex0Reg;
        Pointer<GsZbufReg> gsZbufReg;
        Pointer<CSaveData> configData;
        Pointer<CMainChara> edChara, edChara2, edChara3;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<CMapParts> mapParts;
        Pointer<EditMapInfo> editMapList;
        Pointer<CCharacter> character;
        Pointer<EditPartRecord> partsInfo;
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
                    EdDrawSky(asFloat(w.editNowTime), 0x1d35730, 0x1d35740, w.edSky5Frame, w.talkCamera, w.editMapList + 7136);
                CTextureManager_ReloadTexture(0x1c75870, 0, 1);
                CTextureAnime_TexAnime(0x1d35c60, 1);
                CEditGround_DrawBaseGround(w.editGround);
                *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x269400);
                f = 2.0f;
                f2 = 0.0f;
                f3 = 0.0f;
                if (w.edDrawSwitches[0])
                {
                    f = 3.0f;
                    f2 = 3.0f;
                    f3 = 3.0f;
                }
                fptosi2 = fptosi(f2);
                fptosi3 = fptosi(f);
                fptosi4 = fptosi(f3);
                fptosi5 = fptosi(f);
                CEditGround_Draw(w.editGround, asFloat(w.editNowTime), 1, fptosi2, fptosi3, fptosi4, fptosi5);
                if (w.edDrawSwitches[0])
                {
                    *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x269410);
                    sceVu0CopyVector(frame + 0xd0, *Pointer<uint32_t>(0x2a1f60) + 544);
                    Member(FVector, y, frame + 0xe4) = w.edAngleNow;
                    n = frame + 0xd4;
                    Member(FVector, y, uint32_t(n)) = CEditGround_GetAlt(w.editGround, asFloat(Pointer<FVector>(frame + 0xd0)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, frame + 0xd8))).bits;
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, frame + 0xd0, 0x1d359c0, w.edAngle, frame + 0xe0, 1);
                }
                CTextureManager_ReloadTexture(0x1c75870, 0, 2);
                CTextureAnime_TexAnime(0x1d35c60, 2);
                fptosi6 = fptosi(f2);
                fptosi7 = fptosi(f);
                CEditGround_Draw(w.editGround, asFloat(w.editNowTime), 2, fptosi6, fptosi7, 0, 3);
                if (w.edDrawSwitches[0])
                {
                    *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x269420);
                    sceVu0CopyVector(frame + 0xf0, *Pointer<uint32_t>(0x2a1f60) + 544);
                    Member(FVector, y, frame + 0x104) = w.edAngleNow;
                    n2 = frame + 0xf4;
                    Member(FVector, y, uint32_t(n2)) = CEditGround_GetAlt(w.editGround, asFloat(Pointer<FVector>(frame + 0xf0)->x), asFloat(Member(FVector, y, uint32_t(n2))), asFloat(Member(FVector, z, frame + 0xf8))).bits;
                    CEditGround_DrawPartsCursor(w.editGround, w.edCursorPart, frame + 0xf0, 0x1d359c0, w.edAngle, frame + 0x100, 2);
                }
                if (FishingDrawCheck())
                {
                    FishingDrawFish();
                    FishLineDraw(0);
                }
                CTextureManager_ReloadTexture(0x1c75870, 0, 21);
                CTextureAnime_TexAnime(0x1d35c60, 21);
                CEditGround_DrawWater(w.editGround, 21);
                gameMode = w.gameMode;
                if (gameMode == 10 || gameMode == 5 || gameMode == 7 || gameMode == 9 || !gameMode || gameMode == 3 || gameMode == 14 || gameMode == 2 || gameMode == 4 || gameMode == 16 || gameMode == 1)
                {
                    MGGetFBuffTex(frame + 0x410);
                    Pointer<IntRect>(frame + 0x110)->x = 0;
                    Member(IntRect, y, frame + 0x114) = 0;
                    Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x280)).bits;
                    Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0xe0)).bits;
                    texture2 = Pointer<CTexture>(CTextureManager_GetTexture2(0x1c75870, 0x29ab88, -1));
                    gsTex0Reg = Pointer<GsTex0Reg>(frame + 0x418);
                    gsTex0Reg->value = texture2->tex0;
                    MGMoveImage(frame + 0x410, frame + 0x110, gsTex0Reg, 0, 0, 0);
                    CCamera_GetRef(0x1d34540, frame + 0x120);
                    gsZbufReg = Pointer<GsZbufReg>(frame + 0x420);
                    gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
                    Member(GsZbufFields, mask, frame + 0x424) = (Member(GsZbufFields, mask, frame + 0x424) & -2) | 1;
                    MGSetGsZBUF(gsZbufReg);
                    CEditGround_DrawWaterSurface(w.editGround, w.talkCamera);
                    MGSetGsZBUF(0x2a23e0);
                }
                CEditGround_DrawRipple(w.editGround, 21);
                *Pointer<uint64_t>(frame + 0x428) = *Pointer<uint64_t>(0x2a1f70);
                if (w.edDrawSwitches[2])
                {
                    n3 = 2;
                    configData = Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr));
                    if (configData->depthOfField)
                        n3 = 1;
                    EdDrawDOF(n3);
                }
            }
            if (FishingDrawCheck())
                FishLineDraw(1);
            if (w.gameMode == 14)
                EdEventBackSpriteDraw();
            w.mainClearedWord = 0;
            if (w.gameMode == 14)
                EdDrawItem();
            gameMode2 = w.gameMode;
            if (gameMode2 != 11 && gameMode2 != 3 && gameMode2 != 14 && gameMode2 != 2 && gameMode2 != 16 && gameMode2 != 1)
            {
                if (gameMode2 != 7 && gameMode2 != 9)
                    goto L1;
                w.charaStepHold = 1;
                edChara = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->step, int(edChara.address));
                edChara2 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->shadowStep, int(edChara2.address));
                for (i = 0; turn(i < 10); i++)
                {
                    n4 = i * 33;
                    nPCharacter = Pointer<CNPCharacter>(n4 * 160 + 0x1d25b90);
                    n5 = nPCharacter->on != 0;
                    if (n5)
                        n5 = nPCharacter->homeReady != 0;
                    if (n5 & 255)
                    {
                        seqOn = nPCharacter->seqOn;
                        nPCharacter->seqOn = 0;
                        callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->step, int(nPCharacter.address));
                        callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->shadowStep, int(nPCharacter.address));
                        nPCharacter->seqOn = seqOn;
                    }
                }
                w.charaStepHold = 0;
            }
            n6 = 0;
            n7 = 1;
            n8 = 3;
            n9 = frame + 0x130;
            if (w.gameMode == 2 || EdSystemMesCheck())
                n7 = 0;
            if (EdCheckViewMode())
                n8 = 0;
            gameMode3 = w.gameMode;
            if (gameMode3 == 11)
                n9 = 0;
            else
            {
                for (i2 = 0; turn(i2 < 10); i2++)
                    *Pointer<uint32_t>((i2 << 2) + (frame + 0) + 304) = 3;
            }
            if (gameMode3 == 14)
                n6 = 0x1d3d1d0;
            edChara3 = Pointer<CMainChara>(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->getPositionPtr, int(edChara3.address), int(frame + 0x160));
            n10 = frame + 0x164;
            Member(FVector, y, uint32_t(n10)) = (asFloat(Member(FVector, y, uint32_t(n10))) + 10.0f).bits;
            x = asFloat(Pointer<FVector>(frame + 0x160)->x);
            Member(BoxCorners, minX, frame + 0x180) = (x - 100.0f).bits;
            y = asFloat(Member(FVector, y, uint32_t(n10)));
            Member(BoxCorners, minY, frame + 0x184) = (y - 100.0f).bits;
            z = asFloat(Member(FVector, z, frame + 0x168));
            Member(BoxCorners, minZ, frame + 0x188) = (z - 100.0f).bits;
            Member(BoxCorners, minW, frame + 0x18c) = 0x3f800000;
            Pointer<BoxCorners>(frame + 0x170)->maxX = (100.0f + x).bits;
            Member(BoxCorners, maxY, frame + 0x174) = (100.0f + y).bits;
            Member(BoxCorners, maxZ, frame + 0x178) = (100.0f + z).bits;
            Member(BoxCorners, maxW, frame + 0x17c) = 0x3f800000;
            nearParts = CEditGround_GetNearParts(w.editGround, frame + 0x190, 64, frame + 0x170, 0);
            CCharacter_ClearPointLight(w.edChara);
            for (i3 = 0; turn(i3 < nearParts); i3++)
            {
                n11 = (i3 << 2) + (frame + 0) + 400;
                mapParts = Pointer<CMapParts>(*Pointer<uint32_t>(n11));
                frames = mapParts->frames[0];
                if (frames)
                {
                    CMapParts_GetPosition(mapParts, frame + 0x290);
                    CFrame_SetPosition(frames, frame + 0x290);
                    n12 = *Pointer<uint32_t>(n11);
                    callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n12 + 160) + 88), n12, int(frame + 0x290));
                    CFrame_SetRotation(frames, asFloat(Pointer<FVector>(frame + 0x290)->x), asFloat(Member(FVector, y, frame + 0x294)), asFloat(Member(FVector, z, frame + 0x298)));
                    for (i4 = 0; turn(i4 < 24); i4++)
                    {
                        n13 = (i4 << 2) + *Pointer<uint32_t>(n11);
                        n14 = *Pointer<uint32_t>(n13 + 568);
                        if (*Pointer<uint32_t>(n13 + 472) && n14)
                        {
                            n15 = *Pointer<uint32_t>(n14 + 16);
                            if ((n15 == 1 || n15 == 3 || n15 == 2) && *Pointer<uint32_t>(n14 + 32) && CheckEditEffect(n14, asFloat(w.editNowTime)))
                            {
                                CFrame_GetWorldPosition(*Pointer<uint32_t>(n14 + 32), frame + 0x2a0, n14 + 48);
                                distVector2 = DistVector2(frame + 0x160, frame + 0x2a0);
                                if (distVector2 <= 40.0f)
                                {
                                    f4 = 80.0f + Float(rand() % 48);
                                    Member(EditMainDrawFrame, lightPos.w, frame + 0x2ac) = distVector2.bits;
                                    CCharacter_SetPointLight(w.edChara, frame + 0x2a0, 5.0f, 40.0f, f4, f4, f4, 128.0f);
                                }
                            }
                        }
                    }
                }
            }
            EdDrawCharacter(w.edChara, n8, 10, 0x1d25b90, n9, n7, n6);
        L1:
            if (!w.edMapFlag[1] && !w.edMapFlag[0])
            {
                MGGetPLight(frame + 0x2b0, frame + 0x330);
                sceVu0CopyMatrix(frame + 0x2f0, frame + 0x2b0);
                EdLimitShadowLight(frame + 0x2f0, 3.0f);
                MGSetPLight(frame + 0x2f0, frame + 0x330);
                CTextureManager_ReloadTexture(0x1c75870, 0, 22);
                *Pointer<Quad>(frame + 0x370) = *Pointer<Quad>(0x269430);
                editMapList = Pointer<EditMapInfo>(w.editMapList);
                Member(EditMainDrawFrame, shadowDepths[1], frame + 0x374) = editMapList->shadowNear;
                Member(EditMainDrawFrame, shadowDepths[2], frame + 0x378) = editMapList->shadowFar;
                if (w.edDrawSwitches[0])
                {
                    texture22 = Pointer<CTexture>(CTextureManager_GetTexture2(0x1c75870, 0x29ab98, -1));
                    MGBeginDrawShadow(int(texture22->tex0));
                    CEditGround_DrawShadow(w.editGround, 1, 0.0f, Float(100000));
                    MGEndDrawShadow(32);
                }
                else
                {
                    if (int(editMapList->shadowLevel) > 0)
                    {
                        texture23 = Pointer<CTexture>(CTextureManager_GetTexture2(0x1c75870, 0x29ab98, -1));
                        MGBeginDrawShadow(int(texture23->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, asFloat(Member(EditMainDrawFrame, shadowDepths[0], frame + 0x370)), asFloat(Member(EditMainDrawFrame, shadowDepths[1], frame + 0x374)));
                        MGEndDrawShadow(uint8_t(Pointer<EditMapInfo>(w.editMapList)->shadowAlphaNear));
                    }
                    if (int(Pointer<EditMapInfo>(w.editMapList)->shadowLevel) >= 2)
                    {
                        texture24 = Pointer<CTexture>(CTextureManager_GetTexture2(0x1c75870, 0x29ab98, -1));
                        MGBeginDrawShadow(int(texture24->tex0));
                        CEditGround_DrawShadow(w.editGround, 0, asFloat(Member(EditMainDrawFrame, shadowDepths[1], frame + 0x374)), asFloat(Member(EditMainDrawFrame, shadowDepths[2], frame + 0x378)));
                        MGEndDrawShadow(uint8_t(Pointer<EditMapInfo>(w.editMapList)->shadowAlphaFar));
                    }
                }
                MGSetPLight(frame + 0x2b0, frame + 0x330);
            }
            for (i5 = 0; turn(i5 < 4); i5++)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, i5 + 27);
                n16 = i5 * 4528;
                CCharacter_TextureAnime(w.edVillagers + n16, i5 + 27);
                character = Pointer<CCharacter>(w.edVillagers + n16);
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->draw, int(character.address));
            }
            if (!w.edMapFlag[0])
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 24);
                CRunEffect_Lighting(0x1d34460, 1);
                CRunEffect_Draw(0x1d34460);
                gameMode4 = w.gameMode;
                if (uint32_t(gameMode4) < 17)
                {
                    jumpTable();
                    switch (gameMode4)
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
                            CWind_GetWind(0x1d1b520, frame + 0x380);
                            EffectMacroStep(frame + 0x380);
                            CRunEffect_Step(0x1d34460);
                            CEffectGroup_Step(0x2a2838, 1);
                            if (w.edNowMap == 1)
                            {
                                *Pointer<Quad>(frame + 0x390) = *Pointer<Quad>(0x269440);
                                *Pointer<Quad>(frame + 0x3a0) = *Pointer<Quad>(0x269450);
                                for (i6 = 0; turn(i6 < 5); i6++)
                                {
                                    EffectWaterSpray(0x2a2838, frame + 0x390, frame + 0x3a0, 10, i6);
                                    Member(EditMainDrawFrame, sprayPos.x, frame + 0x390) = (asFloat(Member(EditMainDrawFrame, sprayPos.x, frame + 0x390)) + 20.0f).bits;
                                }
                            }
                        }
                        break;
                    }
                    EditEffectStep2();
                    CEditGround_DrawEffect(w.editGround, w.talkCamera, asFloat(w.editNowTime), 0x2a2838);
                    CEffectGroup_Draw(0x2a2838);
                }
            L2:
                if (!w.edDrawSwitches[0])
                    EdDrawLensFlare(asFloat(w.editNowTime), 0x1d35740);
            }
            if (w.gameMode == 14)
            {
                EdEventSpriteDraw();
                EBDraw();
                if (edEventInfo().screenFilter)
                {
                    sceVu0CopyVector(frame + 0x3b0, 0x1d3d4e0);
                    Pointer<IntRect>(frame + 0x3c0)->x = 0;
                    Member(IntRect, y, frame + 0x3c4) = 0;
                    Member(IntRect, w, frame + 0x3c8) = Float(Float::raw(0x2800)).bits;
                    Member(IntRect, h, frame + 0x3cc) = Float(Float::raw(0xe00)).bits;
                    n17 = fptosi(asFloat(Pointer<FVector>(frame + 0x3b0)->x)) & 255;
                    n18 = fptosi(asFloat(Member(FVector, y, frame + 0x3b4))) & 255;
                    n19 = fptosi(asFloat(Member(FVector, z, frame + 0x3b8))) & 255;
                    MGFillBox(frame + 0x3c0, n17, n18, n19, fptosi(asFloat(Member(FVector, w, frame + 0x3bc))) & 255);
                }
            }
            if (w.gameMode != 2)
                DrawSysGra();
            if (w.gameMode == 4)
            {
                ParamDraw();
                CTextureManager_ReloadTexture(0x1c75870, 0, editMes1().fontTexture);
                ClsMes_Step(0x1d21450);
                ClsMes_DrawMesWin(0x1d21450);
            }
            gameMode5 = w.gameMode;
            if (gameMode5 == 2 || gameMode5 == 16 || gameMode5 == 14 || gameMode5 == 4)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, editMes1().fontTexture);
                ClsMes_DrawMesWin(0x1d1b550);
                if (w.gameMode == 14)
                {
                    ClsMes_DrawMesWin(0x1d1e4d0);
                    ClsMes_DrawMesWin(0x1d22c10);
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
                partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, w.edCursorPart));
                if (partsInfo)
                {
                    totalCount = partsInfo->totalCount;
                    n20 = totalCount - partsInfo->placedCount;
                    n21 = n20 * 5;
                    Pointer<IntRect>(frame + 0x3d0)->x = Float(Float::raw(0x1ca0)).bits;
                    Member(IntRect, y, frame + 0x3d4) = Float(Float::raw(0xbf8)).bits;
                    Member(IntRect, w, frame + 0x3d8) = Float(Float::raw(0x680)).bits;
                    Member(IntRect, h, frame + 0x3dc) = Float(Float::raw(0x70)).bits;
                    MGFillBox(frame + 0x3d0, 20, 20, 20, 128);
                    Pointer<IntRect>(frame + 0x3e0)->x = Float(Float::raw(0x1cc0)).bits;
                    Member(IntRect, y, frame + 0x3e4) = Float(Float::raw(0xc08)).bits;
                    Member(IntRect, w, frame + 0x3e8) = Float(Float::raw(0x640)).bits;
                    Member(IntRect, h, frame + 0x3ec) = Float(Float::raw(0x50)).bits;
                    MGFillBox(frame + 0x3e0, 100, 100, 100, 128);
                    Pointer<IntRect>(frame + 0x3f0)->x = Float(Float::raw(0x1cc0)).bits;
                    Member(IntRect, y, frame + 0x3f4) = Float(Float::raw(0xc08)).bits;
                    Member(IntRect, w, frame + 0x3f8) = (n21 * 20 / totalCount) << 4;
                    Member(IntRect, h, frame + 0x3fc) = Float(Float::raw(0x50)).bits;
                    MGFillBox(frame + 0x3f0, 180, 100, 40, 128);
                    DrawAtraBuildNum(partsInfo, 460, 385, 128);
                }
            }
            EdFadeInOut();
            if (w.edBlackFrame)
            {
                Pointer<IntRect>(frame + 0x400)->x = 0;
                Member(IntRect, y, frame + 0x404) = 0;
                Member(IntRect, w, frame + 0x408) = Float(Float::raw(0x2800)).bits;
                Member(IntRect, h, frame + 0x40c) = Float(Float::raw(0xe00)).bits;
                MGFillBox(frame + 0x400, 0, 0, 0, 128);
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
        World &w = world();
        if (*Pointer<uint32_t>(0x2a2734))
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 20);
        EdDrawSysCursor(w.editMapList + 0x23260, 256);
        if (!FishingDrawCheck())
            EdDrawClock(0, 0);
        DrawDay();
        int n = frame + 0x58;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a1f7c));
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a1f78);
        *Pointer<uint16_t>(n + 4) = n2;
        if (uint32_t(w.gameMode - 9) >= 2 && !w.edPaused)
            return;
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = 0;
        Member(IntRect, w, frame + 0x28) = Float(Float::raw(0x2800)).bits;
        Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0xe00)).bits;
        MGFillBox(frame + 0x20, 0, 0, 0, 64);
        setbilinear(0);
        Pointer<IntRect>(frame + 0x40)->x = 0;
        Member(IntRect, y, frame + 0x44) = 0;
        Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x28)).bits;
        Pointer<IntRect>(frame + 0x30)->x = Float(Float::raw(0x100)).bits;
        Member(IntRect, y, frame + 0x34) = Float(Float::raw(0xcc)).bits;
        Member(IntRect, w, frame + 0x38) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x3c) = Float(Float::raw(0x28)).bits;
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(0x1c75870, frame + 0x58, -1), frame + 0x30, frame + 0x40, 128);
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
        Float f = a0;
        sceVu0UnitMatrix(frame + 0x100);
        Member(FMatrix, m31, frame + 0x134) = Float(2100).bits;
        uint32_t fptosi2 = fptosi(f / 3.0f);
        int n = fptosi2 + 1;
        if (Pointer<EditMapInfo>(world().editMapList)->timeStop)
        {
            f = 0.0f;
            fptosi2 = 0;
            n = 0;
        }
        if (n >= 4)
            n = 0;
        uint32_t n2 = *Pointer<uint32_t>(a1 + (fptosi2 << 2));
        uint32_t n3 = *Pointer<uint32_t>(a1 + (n << 2));
        CCamera_GetPos(a4, frame + 0x140);
        if (!*Pointer<uint32_t>(a5))
            Pointer<FVector>(frame + 0x140)->x = 0;
        if (!*Pointer<uint32_t>(a5 + 4))
            Member(FVector, y, frame + 0x144) = 0;
        if (!*Pointer<uint32_t>(a5 + 8))
            Member(FVector, z, frame + 0x148) = 0;
        sceVu0CopyVector(frame + 0x150, frame + 0x140);
        Member(FVector, y, frame + 0x154) = (asFloat(Member(FVector, y, frame + 0x154)) - 50.0f).bits;
        mgRenderInfo().skyFlag = 1;
        if (a3)
            CFrame_SetPosition(a3, frame + 0x150);
        if (a3)
            CFrame_SetScale2(a3, 1.0f, 1.0f, 1.0f);
        MGDraw(a3);
        if (a3)
            CFrame_SetPosition(a3, frame + 0x150);
        if (a3)
            CFrame_SetScale2(a3, 1.0f, -1.0f, 1.0f);
        MGDraw(a3);
        mgRenderInfo().skyFlag = 0;
        MGGetAmbient(frame + 0xf0);
        sceVu0CopyVector(frame + 0xe0, frame + 0xf0);
        int n4 = 0;
        int n5 = 2;
        if (f >= 9.0f && f < 12.0f)
            n5 = 3;
        if (f >= 0.0f && f < 3.5f)
            n5 = 0;
        if (f >= 3.5f && f < 5.5f)
            n5 = 1;
        int n6 = n5 + 1;
        if (n6 >= 4)
            n6 = 0;
        int n7 = *Pointer<uint32_t>(a2.address + (n5 << 2));
        int collisionFlags = *Pointer<uint32_t>(a2.address + (n6 << 2));
        int n8 = *Pointer<uint32_t>(a2.address + 8);
        if (Pointer<EditMapInfo>(world().editMapList)->timeStop)
        {
            n6 = 0;
            n5 = 0;
            collisionFlags = a2->collisionFlags;
            n7 = collisionFlags;
            n8 = collisionFlags;
        }
        if (f > 11.5f && f < 12.0f)
        {
            Member(FVector, w, frame + 0xec) = (2.0f * (128.0f * (12.0f - f))).bits;
            n4 = 1;
        }
        if (f > 3.0f && f < 3.5f)
        {
            Member(FVector, w, frame + 0xec) = (2.0f * (128.0f * (3.5f - f))).bits;
            n4 = 1;
        }
        int n9 = frame + 0xec;
        Float w = asFloat(Member(FVector, w, uint32_t(n9)));
        Float f2 = f;
        if (f > 10.0f)
            f2 = f - 12.0f;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2a1918));
        Float f4 = f3 * ((2.0f + f2) / 6.0f) - asFloat(*Pointer<uint32_t>(0x2a18b8));
        if (f4 > f3)
            f4 -= asFloat(*Pointer<uint32_t>(0x2a1b28));
        Float f5 = asFloat(*Pointer<uint32_t>(0x2a1af8)) * (asFloat(*Pointer<uint32_t>(0x2a1918)) * ((f - 4.0f) / 6.0f) - asFloat(*Pointer<uint32_t>(0x2a18b8)));
        if (n5 != 2)
        {
            Float f6;
            if (f4 < 0.0f)
                f6 = -f4;
            else
                f6 = f4;
            if (f6 < asFloat(*Pointer<uint32_t>(0x2a1904)))
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 7);
                if (n4)
                {
                    Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f - w).bits;
                    MGSetAmbient(frame + 0xe0);
                    if (n6 != 2 && collisionFlags)
                    {
                        CFrame_SetTransMatrix(collisionFlags, frame + 0x100);
                        CFrame_SetRotation(collisionFlags, 0.0f, 0.0f, f4);
                        CFrame_SetPosition(collisionFlags, frame + 0x140);
                        MGDraw(collisionFlags);
                    }
                }
                Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = w.bits;
                if (n5 != 2 && n7)
                {
                    CFrame_SetTransMatrix(n7, frame + 0x100);
                    MGSetAmbient(frame + 0xe0);
                    CFrame_SetRotation(n7, 0.0f, 0.0f, f4);
                    CFrame_SetPosition(n7, frame + 0x140);
                    MGDraw(n7);
                }
            }
        }
        mgRenderInfo().skyFlag = 1;
        if (a3)
            CFrame_SetPosition(a3, frame + 0x150);
        if (a3)
            CFrame_SetScale2(a3, 1.0f, -1.0f, 1.0f);
        MGDraw(a3);
        mgRenderInfo().skyFlag = 0;
        Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = Float(128.0f).bits;
        int n10 = 0;
        if (f > 2.0f && f < 3.0f)
        {
            Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f * (3.0f - f)).bits;
            n10 = 1;
        }
        if (f > 5.0f && f < 6.0f)
        {
            Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f * (6.0f - f)).bits;
            n10 = 1;
        }
        if (f > 8.0f && f < 9.0f)
        {
            Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f * (9.0f - f)).bits;
            n10 = 1;
        }
        if (f > 11.0f)
        {
            Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f * (12.0f - f)).bits;
            n10 = 1;
        }
        Float w2 = asFloat(Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)));
        if (n10)
        {
            Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f - w2).bits;
            MGSetAmbient(frame + 0xe0);
            CTextureManager_ReloadTexture(0x1c75870, 0, n + 3);
            int n11 = n3;
            if (n11)
                CFrame_SetPosition(n11, frame + 0x140);
            MGDraw(n3);
        }
        Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = w2.bits;
        MGSetAmbient(frame + 0xe0);
        CTextureManager_ReloadTexture(0x1c75870, 0, fptosi2 + 3);
        int n12 = n2;
        if (n12)
            CFrame_SetPosition(n12, frame + 0x140);
        MGDraw(n2);
        MGSetAmbient(frame + 0xf0);
        if (n5 == 2 && n8)
        {
            Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = 0;
            if (f > 5.5f && game_dpflt(fptodp(f), 0x4022000000000000))
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 7);
                Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = Float(128.0f).bits;
                if (f > 5.5f && f < 6.0f)
                    Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (128.0f - 2.0f * (128.0f * (6.0f - f))).bits;
                if (f > 8.5f && f < 9.0f)
                    Member(EdDrawSkyFrame, ambient.w, uint32_t(n9)) = (2.0f * (128.0f * (9.0f - f))).bits;
                MGSetAmbient(frame + 0xe0);
                CFrame_SetTransMatrix(n8, frame + 0x100);
                CFrame_SetRotation(n8, 0.0f, 0.0f, f5);
                CFrame_SetPosition(n8, frame + 0x140);
                MGDraw(n8);
            }
        }
        MGSetAmbient(frame + 0xf0);
    }

    // void EdDrawClock(int, int): the towns' day clock drawn, top right (its face and its hand).
    DC_FUNCTION(0x17db60, "EdDrawClock__Fii", void, EdDrawClock, (int a0, int a1))
    {
        Frame<0x90> frame;
        World &w = world();
        if (!w.drawClock)
            return;
        if (Pointer<EditMapInfo>(w.editMapList)->timeStop)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 20);
        setbilinear(0);
        Pointer<IntRect>(frame + 0x60)->x = 0;
        Member(IntRect, y, frame + 0x64) = 0;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x58)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x50)).bits;
        Pointer<IntRect>(frame + 0x50)->x = a0 + 520;
        Member(IntRect, y, frame + 0x54) = a1 + 14;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x58)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x50)).bits;
        int vif1Packet = GetVif1Packet();
        set2DSprite3(vif1Packet, CTextureManager_GetTexture2(0x1c75870, 0x29ac18, -1), frame + 0x50, frame + 0x60, 128);
        Float f = asFloat(*Pointer<uint32_t>(0x2a1918));
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1b70)) + (f - f * (2.0f * (asFloat(w.editNowTime) / 12.0f)));
        Pointer<IntRect>(frame + 0x80)->x = Float(Float::raw(0x58)).bits;
        Member(IntRect, y, frame + 0x84) = 0;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x16)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x28)).bits;
        Pointer<IntRect>(frame + 0x70)->x = a0 + 564;
        Member(IntRect, y, frame + 0x74) = a1 + 54;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x16)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x28)).bits;
        int vif1Packet2 = GetVif1Packet();
        set2DSpriteRot(vif1Packet2, CTextureManager_GetTexture2(0x1c75870, 0x29ac18, -1), frame + 0x70, frame + 0x80, 12, 40, f2, 128);
    }

    // EdLimitShadowLight(float (*)[4], float): a leaf (no calls).
    DC_FUNCTION(0x187f50, "EdLimitShadowLight__FPA4_ff", void, EdLimitShadowLight, (int a0, Float a1))
    {
        Float f = asFloat(*Pointer<uint32_t>(a0 + 16)) * a1;
        *Pointer<uint32_t>(a0 + 16) = f.bits;
        if (f >= 1.0f)
            return;
        *Pointer<uint32_t>(a0 + 16) = 0x3f800000;
    }

    // EdDrawLensFlare(float, CFrame **): it calls fptosi, EdCheckTime, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // fptoui, MGRotTransPers2D, GetVif1Packet, CTextureManager::ReloadTexture and others.
    DC_FUNCTION(0x188a20, "EdDrawLensFlare__FfPP6CFrame", void, EdDrawLensFlare, (Float a0, int a1))
    {
        Frame<0x90> frame;
        int fptosi2 = fptosi(a0 / 3.0f);
        if (EdCheckTime(a0, 10.0f, 4.0f))
        {
            int n = a1 + (fptosi2 << 2);
            if (*Pointer<uint32_t>(n))
            {
                *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x269a30);
                int frame2 = 0;
                if (!fptosi2)
                    frame2 = CFrame_SearchFrame(*Pointer<uint32_t>(n), 0x29b0c8);
                if (fptosi2 == 1)
                    frame2 = CFrame_SearchFrame(*Pointer<uint32_t>(n), 0x29b0d0);
                if (fptosi2 == 3)
                    frame2 = CFrame_SearchFrame(*Pointer<uint32_t>(n), 0x29b0d8);
                if (frame2)
                    CFrame_GetWorldPosition(frame2, frame + 0x60, frame + 0x80);
                if (asFloat(*Pointer<uint32_t>(frame + 0x64)) >= -100.0f)
                {
                    Float f = a0 - Float(fptosi(a0));
                    Float f2 = 1.0f - f;
                    int fptosi3 = fptosi(a0);
                    int n2 = fptosi3 + 1;
                    if (n2 >= 12)
                        n2 = 0;
                    int n3 = fptosi3 * 12;
                    int n4 = n2 * 12;
                    int n5 = fptoui(f2 * asFloat(Pointer<LensFlareColor>(n3 + 0x269a40)->red) + f * asFloat(Pointer<LensFlareColor>(n4 + 0x269a40)->red)) & 255;
                    int n6 = fptoui(f2 * asFloat(Member(LensFlareColor, green, uint32_t(n3 + 0x269a44))) + f * asFloat(Member(LensFlareColor, green, uint32_t(n4 + 0x269a44)))) & 255;
                    int n7 = fptoui(f2 * asFloat(Member(LensFlareColor, blue, uint32_t(n3 + 0x269a48))) + f * asFloat(Member(LensFlareColor, blue, uint32_t(n4 + 0x269a48)))) & 255;
                    if (MGRotTransPers2D(frame + 0x70, frame + 0x60, 0))
                    {
                        mgPickZBuff().on = 1;
                        mgPickZBuff().x = Pointer<IntVector>(frame + 0x70)->x;
                        mgPickZBuff().y = Member(IntVector, y, frame + 0x74);
                        int depth = mgPickZBuff().depth;
                        if (depth >= 0 && int(Member(IntVector, z, frame + 0x78) + 100) >= depth)
                        {
                            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 23);
                            int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b0e0, 23);
                            if (texture2)
                                LensFlare(texture2, frame + 0x60, n5, n6, n7);
                        }
                    }
                }
            }
        }
    }

    // EdGetClock(): it calls InvertTime.
    DC_FUNCTION(0x178140, "EdGetClock__Fv", Float, EdGetClock, ())
    {
        return InvertTime(asFloat(world().editNowTime));
    }

    // EdSetClock(float): it calls ConvertTime.
    DC_FUNCTION(0x178170, "EdSetClock__Ff", void, EdSetClock, (Float a0))
    {
        if (a0 < 0.0f)
            return;
        if (a0 > 24.0f)
            return;
        world().editNowTime = ConvertTime(a0).bits;
    }

    // EdExitLoop(): a leaf (no calls).
    DC_FUNCTION(0x178110, "EdExitLoop__Fv", void, EdExitLoop, ())
    {
        world().editExitLoop = 1;
    }
}
