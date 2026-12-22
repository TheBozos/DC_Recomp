// The town editor's debug print and debug camera (EdD...): a debug font's text (AddStr, EdDPrint, EdDPrintVector),
// drawn each frame with a frame count (EdDDrawFont), written out (EdOutPutFile), and the pad-driven camera
// (EdDMoveCamera, EdDMoveCameraRef). What they keep in globals (the debug flag, the font, the frame count and its
// first-call byte) left guest RAM for the native world (world.h: edDebug...); these are its only readers and writers.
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

    // void EdDDebug(int): the debug print off.
    DC_FUNCTION(0x170250, "EdDDebug__Fi", void, EdDDebug, (int a0))
    {
        world().edDebugOn = 0;
    }

    // void EdDSetFont(CDebugFont *font).
    DC_FUNCTION(0x170260, "EdDSetFont__FP10CDebugFont", void, EdDSetFont, (int font))
    {
        world().edDebugFont = Pointer<CDebugFont>(font);
    }

    // void EdDDrawFont(): with a font, the frame count printed ("%d", 0x29A268) and, with the debug print on, the
    // font's text drawn (0x12E280's packet, 0x133070 at 0x1C75870, 0x13DF40); off, the text dropped.
    DC_FUNCTION(0x170270, "EdDDrawFont__Fv", void, EdDDrawFont, ())
    {
        Frame<0x80> frame;
        World &w = world();
        if (!w.edDebugStarted)
        {
            w.edDebugFrame = 0;
            w.edDebugStarted = 1;
        }
        if (!w.edDebugFont)
            return;
        int edDebugFrame = w.edDebugFrame;
        w.edDebugFrame = edDebugFrame + 1;
        sprintf(int(frame + 0x10), int(0x29a268 /* "%d\n" */), edDebugFrame);
        EdDPrint(frame + 0x10);
        if (!w.edDebugOn)
        {
            w.edDebugFont->textLen = 0;
            return;
        }
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 31);
        CDebugFont_Draw(w.edDebugFont);
    }

    // void EdDCheck(): the font's text dropped past 500 characters.
    DC_FUNCTION(0x170320, "EdDCheck__Fv", void, EdDCheck, ())
    {
        Pointer<CDebugFont> edDebugFont = world().edDebugFont;
        if (!edDebugFont)
            return;
        if (edDebugFont->textLen < 501)
            return;
        edDebugFont->textLen = 0;
    }

    // void EdOutPutFile(): with the debug print on and a font, its text written to a file (0x29A270, mode 0x602).
    DC_FUNCTION(0x170350, "EdOutPutFile__Fv", void, EdOutPutFile, ())
    {
        World &w = world();
        if (!w.edDebugOn)
            return;
        if (!w.edDebugFont)
            return;
        int sceOpen2 = sceOpen(int(0x29a270 /* "host0:debug.txt" */), 1538);
        if (sceOpen2 < 0)
            return;
        Pointer<CDebugFont> edDebugFont = w.edDebugFont;
        sceWrite(sceOpen2, int(AddressOf(edDebugFont, gap01C[0]).address), edDebugFont->textLen);
        sceClose(sceOpen2);
    }

    // int AddStr(CDebugFont *font, char *s): s appended to the font's text (+ 0x1C, its length + 0x18); the
    // length added to the debug font's (as the original does, the global's, not the argument's). s's length.
    DC_FUNCTION(0x1703d0, "AddStr__FP10CDebugFontPc", int, AddStr, (int font, int s))
    {
        int strlen2 = strlen(s);
        strcpy(font + *Pointer<uint32_t>(font + 24) + 28, s);
        Pointer<CDebugFont> edDebugFont = world().edDebugFont;
        edDebugFont->textLen += strlen2;
        return strlen2;
    }

    // void EdDPrintVector(char *name, float *v): with the debug print on and a font, "name x y z" (0x29A280) added.
    DC_FUNCTION(0x170450, "EdDPrintVector__FPcPf", void, EdDPrintVector, (int name2, int v))
    {
        Frame<0xd0> frame;
        World &w = world();
        if (!w.edDebugOn)
            return;
        if (!w.edDebugFont)
            return;
        int fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(v)));
        int fptodp3 = fptodp(asFloat(*Pointer<uint32_t>(v + 4)));
        sprintf(int(frame + 0x50), int(0x29a280 /* "%s %7.2f,%7.2f,%7.2f\n" */), name2, fptodp2, fptodp3, int(fptodp(asFloat(*Pointer<uint32_t>(v + 8)))));
        AddStr(w.edDebugFont, frame + 0x50);
    }

    // void EdDPrint(char *s): with the debug print on and a font, s added.
    DC_FUNCTION(0x170510, "EdDPrint__FPc", void, EdDPrint, (int s))
    {
        World &w = world();
        if (!w.edDebugOn)
            return;
        int edDebugFont = w.edDebugFont.address;
        if (!edDebugFont)
            return;
        AddStr(edDebugFont, s);
    }

    // void EdDMoveCamera(float *eye, float *ref): with the debug print on, the camera moved by the pad around ref
    // (sticks and buttons 8/4: sideways, at the speed 0x2A1A14 times the distance; 0x40: three times as fast;
    // 0x80 without 0xC: ref moved too), the projection by 0x2000/0x8000 (+-1, kept in 100..2000), and ref's bound
    // drawn.
    DC_FUNCTION(0x170550, "EdDMoveCamera__FPfPf", void, EdDMoveCamera, (int eye, int ref))
    {
        Frame<0x2f0> frame;
        Pointer<FVector> vector(frame + 0x60);
        if (world().edDebugOn)
        {
            sceVu0SubVector(vector.address, ref, eye);
            Float x4 = vector->x;
            Float z = vector->z;
            Float sqrtf2 = sqrtf(x4 * x4 + z * z);
            Float atan2f2 = atan2f(vector->x, vector->z);
            Float f2 = -CGamePad_GetLXf(GamePad);
            if (CGamePad_On(GamePad, 8))
                f2 = 0.02f * sqrtf2;
            if (CGamePad_On(GamePad, 4))
                f2 = 0.02f * -sqrtf2;
            Float f3 = -CGamePad_GetRYf(GamePad);
            Float f4 = -CGamePad_GetLYf(GamePad);
            Float f5 = f2 * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x70) = (f5 + f4 * sinf(atan2f2)).bits;
            *Pointer<uint32_t>(frame + 0x74) = f3.bits;
            Float f6 = f4 * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x78) = (f6 - f2 * sinf(atan2f2)).bits;
            if (CGamePad_On(GamePad, 64))
                sceVu0ScaleVector(frame + 0x70, frame + 0x70, 3.0f);
            sceVu0AddVector(eye, eye, frame + 0x70);
            if (CGamePad_On(GamePad, 128) && !CGamePad_On(GamePad, 12))
                sceVu0AddVector(ref, ref, frame + 0x70);
            Float mGGetProjection = MGGetProjection();
            if (CGamePad_On(GamePad, 8192))
                mGGetProjection += 1.0f;
            if (CGamePad_On(GamePad, 32768))
                mGGetProjection -= 1.0f;
            if (mGGetProjection < 100.0f)
                mGGetProjection = 100.0f;
            if (mGGetProjection > 2000.0f)
                mGGetProjection = 2000.0f;
            MGSetProjection(mGGetProjection);
            CFrame_construct(frame + 0x80);
            int n = frame + 0x2e8;
            *Pointer<uint64_t>(n) = moveCameraSigns().signs;
            for (int i = 0; turn(i < 8); i++)
            {
                for (uint32_t n2 = 0; n2 < 3; n2++)
                {
                    Float f7 = asFloat(*Pointer<uint32_t>((((uint64_t(i) & (1 << n2)) != 0) << 2) + (frame + 0) + 744));
                    if (!n2)
                        n = (i << 4) + (frame + 0);
                    *Pointer<uint32_t>(n + 176 + n2 * 4) = f7.bits;
                }
                *Pointer<uint32_t>(n + 188) = 0x3f800000;
            }
            CFrame_SetPosition(frame + 0x80, ref);
            DrawBound(frame + 0x80);
        }
    }

    // void EdDMoveCameraRef(float *eye, float *ref): EdDMoveCamera turned around: ref moved (sideways the other
    // way, y unturned), eye with it on 0x80 without 0xC; no projection change; the bound at eye, from 0x2A1F30.
    DC_FUNCTION(0x1708d0, "EdDMoveCameraRef__FPfPf", void, EdDMoveCameraRef, (int eye, int ref))
    {
        Frame<0x2f0> frame;
        Pointer<FVector> vector(frame + 0x60);
        if (world().edDebugOn)
        {
            sceVu0SubVector(vector.address, ref, eye);
            Float x4 = vector->x;
            Float z = vector->z;
            Float sqrtf2 = sqrtf(x4 * x4 + z * z);
            Float atan2f2 = atan2f(vector->x, vector->z);
            Float f2 = -CGamePad_GetLXf(GamePad);
            if (CGamePad_On(GamePad, 8))
                f2 = 0.02f * -sqrtf2;
            if (CGamePad_On(GamePad, 4))
                f2 = 0.02f * sqrtf2;
            Float rYf = CGamePad_GetRYf(GamePad);
            Float f3 = -CGamePad_GetLYf(GamePad);
            Float f4 = f2 * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x70) = (f4 + f3 * sinf(atan2f2)).bits;
            *Pointer<uint32_t>(frame + 0x74) = rYf.bits;
            Float f5 = f3 * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x78) = (f5 - f2 * sinf(atan2f2)).bits;
            sceVu0AddVector(ref, ref, frame + 0x70);
            if (CGamePad_On(GamePad, 128) && !CGamePad_On(GamePad, 12))
                sceVu0AddVector(eye, eye, frame + 0x70);
            CFrame_construct(frame + 0x80);
            int n = frame + 0x2e8;
            *Pointer<uint64_t>(n) = moveCameraRefSigns().signs;
            for (int i = 0; turn(i < 8); i++)
            {
                for (uint32_t n2 = 0; n2 < 3; n2++)
                {
                    Float f6 = asFloat(*Pointer<uint32_t>((((uint64_t(i) & (1 << n2)) != 0) << 2) + (frame + 0) + 744));
                    if (!n2)
                        n = (i << 4) + (frame + 0);
                    *Pointer<uint32_t>(n + 176 + n2 * 4) = f6.bits;
                }
                *Pointer<uint32_t>(n + 188) = 0x3f800000;
            }
            CFrame_SetPosition(frame + 0x80, ref);
            DrawBound(frame + 0x80);
        }
    }

    // CEditArea::Clear(): a leaf (no calls).
    DC_FUNCTION(0x16ffc0, "Clear__9CEditAreaFv", void, CEditArea_Clear, (Pointer<CEditArea> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= self->width)
            {
                self->gridChanged = 1;
                self->gridRemakeFrames = 4;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < self->height); i2++)
            {
                self->cells[i * 16 + i2].partsNo = -1;
                self->cells[i * 16 + i2].alt = 0;
                self->cells[i * 16 + i2].word08 = 0;
                self->cells[i * 16 + i2].partsId = -1;
                self->cells[i * 16 + i2].code = -1;
                self->cells[i * 16 + i2].partsExtra = -1;
                self->cells[i * 16 + i2].word18 = -1;
            }
            i++;
        }
    }

    // CEditArea::Initialize(): it calls CEditArea::SetOffset, CEditArea::SetSize, CEditArea::Clear.
    DC_FUNCTION(0x170060, "Initialize__9CEditAreaFv", void, CEditArea_Initialize, (Pointer<CEditArea> self))
    {
        CEditArea_SetOffset(self, 0.0f, 0.0f, 0.0f);
        CEditArea_SetSize(self, 16, 16, 1.0f, 1.0f);
        self->gridFrame = nullptr;
        CEditArea_Clear(self);
        self->mapNo = 0;
        self->areaId = 0;
    }

    // CEditArea::SetMapInfo(int, int): a leaf (no calls).
    DC_FUNCTION(0x1700e0, "SetMapInfo__9CEditAreaFii", void, CEditArea_SetMapInfo, (Pointer<CEditArea> self, int a1, int a2))
    {
        self->mapNo = a1;
        self->areaId = a2;
    }

    // CEditArea::GetMapNo(): a leaf (no calls).
    DC_FUNCTION(0x1700f0, "GetMapNo__9CEditAreaFv", int, CEditArea_GetMapNo, (Pointer<CEditArea> self))
    {
        return self->mapNo;
    }

    // CEditArea::GetAreaID(): a leaf (no calls).
    DC_FUNCTION(0x170100, "GetAreaID__9CEditAreaFv", int, CEditArea_GetAreaID, (Pointer<CEditArea> self))
    {
        return self->areaId;
    }

    // CEditArea::SetGridFrame(CFrameVu1 *): a leaf (no calls).
    DC_FUNCTION(0x170110, "SetGridFrame__9CEditAreaFP9CFrameVu1", void, CEditArea_SetGridFrame, (Pointer<CEditArea> self, int a1))
    {
        self->gridFrame = Pointer<CFrame>(a1);
    }

    // CEditArea::GetGridFrame(): a leaf (no calls).
    DC_FUNCTION(0x170120, "GetGridFrame__9CEditAreaFv", int, CEditArea_GetGridFrame, (Pointer<CEditArea> self))
    {
        return self->gridFrame.address;
    }

    // CEditArea::SetOffset(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x170130, "SetOffset__9CEditAreaFfff", void, CEditArea_SetOffset, (Pointer<CEditArea> self, Float a1, Float a2, Float a3))
    {
        self->offsetX = a1;
        self->offsetY = a2;
        self->offsetZ = a3;
    }

    // CEditArea::GetOffset(float *): a leaf (no calls).
    DC_FUNCTION(0x170150, "GetOffset__9CEditAreaFPf", void, CEditArea_GetOffset, (Pointer<CEditArea> self, Pointer<FVector> a1))
    {
        a1->x = self->offsetX;
        a1->y = self->offsetY;
        a1->z = self->offsetZ;
    }

    // CEditArea::GetWidth(): a leaf (no calls).
    DC_FUNCTION(0x170170, "GetWidth__9CEditAreaFv", int, CEditArea_GetWidth, (Pointer<CEditArea> self))
    {
        return self->width;
    }

    // CEditArea::GetHeight(): a leaf (no calls).
    DC_FUNCTION(0x170180, "GetHeight__9CEditAreaFv", int, CEditArea_GetHeight, (Pointer<CEditArea> self))
    {
        return self->height;
    }

    // CEditArea::AddAlt(int, int, int): it calls CEditArea::GetAlt_i, CEditArea::SetAlt.
    DC_FUNCTION(0x170190, "AddAlt__9CEditAreaFiii", void, CEditArea_AddAlt, (int self, int a1, int a2, int a3))
    {
        CEditArea_SetAlt(self, a1, a2, a3 + CEditArea_GetAlt_i(self, a1, a2));
    }

    // CEditArea::GetUnitSize(): a leaf (no calls).
    DC_FUNCTION(0x170200, "GetUnitSize__9CEditAreaFv", Float, CEditArea_GetUnitSize, (Pointer<CEditArea> self))
    {
        return self->unitSize;
    }

    // CEditArea::GetUnitAlt(): a leaf (no calls).
    DC_FUNCTION(0x170210, "GetUnitAlt__9CEditAreaFv", Float, CEditArea_GetUnitAlt, (Pointer<CEditArea> self))
    {
        return self->unitAlt;
    }

    // EdDMoveChara(CCharacter *, CCamera *): it calls CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, atan2f,
    // CGamePad::GetLXf, CGamePad::GetRYf, CGamePad::GetLYf, CGamePad::On and others.
    DC_FUNCTION(0x170b70, "EdDMoveChara__FP10CCharacterP7CCamera", void, EdDMoveChara, (Pointer<CCharacter> a0, int a1))
    {
        Frame<0x330> frame;
        Pointer<EdDMoveCharaFrame> edDMoveCharaFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        if (a0)
        {
            callAt<void>(a0->vtable->getPositionPtr, int(a0.address), int(frame + 0x60));
            callAt<void>(a0->vtable->getRotationPtr, int(a0.address), int(vector2.address));
            CCamera_GetPos(a1, frame + 0x70);
            CCamera_GetRef(a1, vector);
            sceVu0SubVector(vector3.address, vector.address, frame + 0x70);
            Float atan2f2 = atan2f(vector3->x, vector3->z);
            Float f2 = 0.5f;
            Float f3 = -CGamePad_GetLXf(GamePad);
            Float f4 = -CGamePad_GetRYf(GamePad);
            Float f5 = -CGamePad_GetLYf(GamePad);
            if (CGamePad_On(GamePad, 8))
                vector2->y += -0.06f;
            if (CGamePad_On(GamePad, 4))
                vector2->y += 0.06f;
            Float y4 = vector2->y;
            if (y4 > 3.141592f)
                vector2->y = y4 - 6.283184f;
            Float y5 = vector2->y;
            if (y5 < -3.141592f)
                vector2->y = y5 + 6.283184f;
            Float f6 = f3 * cosf(atan2f2);
            vector4->x = f6 + f5 * sinf(atan2f2);
            vector4->y = f4;
            Float f7 = f5 * cosf(atan2f2);
            vector4->z = f7 - f3 * sinf(atan2f2);
            if (CGamePad_On(GamePad, 128))
                f2 = 1.0f;
            Float f8 = f2;
            sceVu0ScaleVector(vector4.address, vector4.address, f8);
            sceVu0AddVector(frame + 0x60, frame + 0x60, vector4.address);
            callAt<void>(a0->vtable->setPositionPtr, int(a0.address), int(frame + 0x60), int(vector4.address), Float(f8));
            callAt<void>(a0->vtable->setRotationPtr, int(a0.address), int(vector2.address));
            if (CGamePad_Down(GamePad, 16))
            {
                sceVu0CopyVector(vector.address, frame + 0x60);
                vector->y += 0.7f * a0->shopTalkScale;
                CCamera_SetRef(a1, vector);
            }
            Float ambientAddR = a0->ambientAddR;
            if (CGamePad_On(GamePad, 2))
                ambientAddR += 0.1f;
            if (CGamePad_On(GamePad, 1))
                ambientAddR -= 0.1f;
            if (ambientAddR != a0->ambientAddR)
            {
                a0->ambientAddR = ambientAddR;
                a0->ambientAddG = ambientAddR;
                a0->ambientAddB = ambientAddR;
            }
            CFrame_construct(frame + 0xc0);
            *Pointer<uint64_t>(frame + 0x320) = *Pointer<uint64_t>(0x2a1f38);
            *Pointer<uint64_t>(frame + 0x328) = *Pointer<uint64_t>(0x2a1f40);
            for (int i = 0; turn(i < 8); i++)
            {
                edDMoveCharaFrame->corners[i].x = edDMoveCharaFrame->xzRange[i & 1];
                edDMoveCharaFrame->corners[i].y = edDMoveCharaFrame->yRange[(i & 2) != 0];
                edDMoveCharaFrame->corners[i].z = edDMoveCharaFrame->xzRange[(i & 4) != 0];
                edDMoveCharaFrame->corners[i].w = 1.0f;
            }
            CFrame_SetPosition(frame + 0xc0, frame + 0x60);
            CFrame_SetRotation(frame + 0xc0, vector2->x, vector2->y, vector2->z);
            DrawBound(frame + 0xc0);
        }
    }

    // DrawBound(CFrame *): it calls CFrame::GetLWMatrix, ApplyMatrixN, MGRotTransPers, DrawLine.
    DC_FUNCTION(0x170fa0, "DrawBound__FP6CFrame", void, DrawBound, (int a0))
    {
        Frame<0x1c0> frame;
        if (!a0)
            return;
        CFrame_GetLWMatrix(a0, frame + 0x180);
        int n = 1;
        ApplyMatrixN(frame + 0x100, frame + 0x180, a0 + 48, 8);
        for (int i = 0; turn(i < 8); i++)
        {
            int n2 = (i << 4) + (frame + 0);
            n = n & MGRotTransPers(n2 + 128, n2 + 256, 0);
        }
        if (!n)
            return;
        DrawLine(frame + 0x80, frame + 0x90, 128, 64, 64, 80);
        DrawLine(frame + 0x90, frame + 0xd0, 128, 64, 64, 80);
        DrawLine(frame + 0xd0, frame + 0xc0, 128, 64, 64, 80);
        DrawLine(frame + 0xc0, frame + 0x80, 128, 64, 64, 80);
        DrawLine(frame + 0xa0, frame + 0xb0, 128, 64, 64, 80);
        DrawLine(frame + 0xb0, frame + 0xf0, 128, 64, 64, 80);
        DrawLine(frame + 0xf0, frame + 0xe0, 128, 64, 64, 80);
        DrawLine(frame + 0xe0, frame + 0xa0, 128, 64, 64, 80);
        DrawLine(frame + 0x80, frame + 0xa0, 128, 64, 64, 80);
        DrawLine(frame + 0xc0, frame + 0xe0, 128, 64, 64, 80);
        DrawLine(frame + 0xd0, frame + 0xf0, 128, 64, 64, 80);
        DrawLine(frame + 0x90, frame + 0xb0, 128, 64, 64, 80);
    }

    // EdSetBgmVol(float): it calls EdCheckTime, SndGetDefaultBgmVol, fptosi, SndBgmCheck, SndSetBgmVol, SndBgmStop,
    // fptodp, _dpfgt and others.
    DC_FUNCTION(0x171480, "EdSetBgmVol__Ff", void, EdSetBgmVol, (Float a0))
    {
        Float f2 = 1.0f;
        if (EdCheckTime(a0, 4.0f, 11.0f))
            f2 = 0.0f;
        if (a0 >= 3.0f && a0 < 4.0f)
            f2 = 4.0f - a0;
        int fptosi2 = fptosi(f2 * Float(SndGetDefaultBgmVol()));
        if (fptosi2 < 2)
            f2 = 0.0f;
        if (SndBgmCheck() == 1)
        {
            if (fptosi2 > 0)
            {
                SndSetBgmVol(fptosi2);
                return;
            }
            SndBgmStop();
            return;
        }
        if (!game_dpfgt(fptodp(f2), 0))
            return;
        SndBgmPlay(0);
        SndSetBgmVol(fptosi2);
    }

    // EdAmbientPlay(float): it calls EdGetTime, SndAmbientPlay.
    DC_FUNCTION(0x1715d0, "EdAmbientPlay__Ff", void, EdAmbientPlay, (Float a0))
    {
        int n = EdGetTime(a0) + 1;
        if (n >= 4)
            n = 0;
        SndAmbientPlay(n);
    }

    // EdSetAmbientVol(float): it calls SndAmbientSetVolf.
    DC_FUNCTION(0x171610, "EdSetAmbientVol__Ff", void, EdSetAmbientVol, (Float a0))
    {
        SndAmbientSetVolf(a0);
    }

    // CEditArea::CEditArea(): it calls CEditArea::Initialize.
    DC_FUNCTION(0x170220, "__ct__9CEditAreaFv", int, CEditArea_construct, (int self))
    {
        CEditArea_Initialize(self);
        return self;
    }

    // DrawLine(int *, int *, unsigned char, unsigned char, unsigned char, unsigned char): it calls GetVif1Packet,
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x171210, "DrawLine__FPiPiUcUcUcUc", void, DrawLine, (Pointer<IntVector> a0, Pointer<IntVector> a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x88);
        *Pointer<uint32_t>(frame + 0x9c) = 0x3f800000;
        int vif1Packet = GetVif1Packet();
        *Pointer<uint64_t>(gsTestFields.address) = *mgPixelTest;
        gsTestFields->alphaTest &= -2;
        *Pointer<uint16_t>(gsTestFields.address) &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        *Pointer<uint64_t>(frame + 0x90) = *mgZBuffer;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(gsTestFields.address));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(frame + 0x90));
        sceVif1PkAddGsAD(vif1Packet, 0, 321);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x9c)) << 32) | ((uint64_t(a5 & 255) << 24) | ((uint64_t(a4 & 255) << 16) | (uint64_t(a2 & 255) | (uint64_t(a3 & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a0->z) << 32) | (uint64_t(a0->x) | (uint64_t(a0->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a1->z) << 32) | (uint64_t(a1->x) | (uint64_t(a1->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x171210);
}
