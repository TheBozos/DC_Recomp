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
    DC_FUNCTION(0x170260, "EdDSetFont__FP10CDebugFont", void, EdDSetFont, (Pointer<CDebugFont> font))
    {
        world().edDebugFont = font;
    }

    // void EdDDrawFont(): with a font, the frame count printed ("%d", 0x29A268) and, with the debug print on, the
    // font's text drawn (0x12E280's packet, 0x133070 at 0x1C75870, 0x13DF40); off, the text dropped.
    DC_FUNCTION(0x170270, "EdDDrawFont__Fv", void, EdDDrawFont, ())
    {
        Frame<0x80> frame;
        Pointer<char> s(frame + 0x10);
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
        sprintf(s, 0x29a268 /* "%d\n" */, edDebugFrame);
        EdDPrint(s);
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
        int sceOpen2 = sceOpen(0x29a270 /* "host0:debug.txt" */, 1538);
        if (sceOpen2 < 0)
            return;
        Pointer<CDebugFont> edDebugFont = w.edDebugFont;
        sceWrite(sceOpen2, int(AddressOf(edDebugFont, gap01C[0]).address), edDebugFont->textLen);
        sceClose(sceOpen2);
    }

    // int AddStr(CDebugFont *font, char *s): s appended to the font's text (+ 0x1C, its length + 0x18); the
    // length added to the debug font's (as the original does, the global's, not the argument's). s's length.
    DC_FUNCTION(0x1703d0, "AddStr__FP10CDebugFontPc", int, AddStr, (Pointer<CDebugFont> font, Pointer<char> s))
    {
        int strlen2 = strlen(s);
        strcpy(font.address + font->textLen + 28, s);
        Pointer<CDebugFont> edDebugFont = world().edDebugFont;
        edDebugFont->textLen += strlen2;
        return strlen2;
    }

    // void EdDPrintVector(char *name, float *v): with the debug print on and a font, "name x y z" (0x29A280) added.
    DC_FUNCTION(0x170450, "EdDPrintVector__FPcPf", void, EdDPrintVector, (Pointer<char> name, Pointer<Float> v))
    {
        Frame<0xd0> frame;
        Pointer<char> s(frame + 0x50);
        World &w = world();
        if (!w.edDebugOn)
            return;
        if (!w.edDebugFont)
            return;
        int fptodp2 = fptodp(*v);
        int fptodp3 = fptodp(v[1]);
        sprintf(s, 0x29a280 /* "%s %7.2f,%7.2f,%7.2f\n" */, name, fptodp2, fptodp3, fptodp(v[2]));
        AddStr(w.edDebugFont, s);
    }

    // void EdDPrint(char *s): with the debug print on and a font, s added.
    DC_FUNCTION(0x170510, "EdDPrint__FPc", void, EdDPrint, (Pointer<char> s))
    {
        World &w = world();
        if (!w.edDebugOn)
            return;
        Pointer<CDebugFont> edDebugFont = w.edDebugFont;
        if (!edDebugFont)
            return;
        AddStr(edDebugFont, s);
    }

    // void EdDMoveCamera(float *eye, float *ref): with the debug print on, the camera moved by the pad around ref
    // (sticks and buttons 8/4: sideways, at the speed 0x2A1A14 times the distance; 0x40: three times as fast;
    // 0x80 without 0xC: ref moved too), the projection by 0x2000/0x8000 (+-1, kept in 100..2000), and ref's bound
    // drawn.
    DC_FUNCTION(0x170550, "EdDMoveCamera__FPfPf", void, EdDMoveCamera, (Pointer<Float> eye, Pointer<Float> ref))
    {
        Frame<0x2f0> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<CFrame> frame2(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x2e8);
        if (world().edDebugOn)
        {
            sceVu0SubVector(delta, ref, eye);
            Float x = delta->x;
            Float z = delta->z;
            Float f = sqrtf(x * x + z * z);
            Float atan2f2 = atan2f(delta->x, delta->z);
            Float lXf = -CGamePad_GetLXf(GamePad);
            if (CGamePad_On(GamePad, 8))
                lXf = 0.02f * f;
            if (CGamePad_On(GamePad, 4))
                lXf = 0.02f * -f;
            Float y = -CGamePad_GetRYf(GamePad);
            Float lYf = -CGamePad_GetLYf(GamePad);
            Float cosf2 = lXf * cosf(atan2f2);
            vector->x = cosf2 + lYf * sinf(atan2f2);
            vector->y = y;
            Float cosf3 = lYf * cosf(atan2f2);
            vector->z = cosf3 - lXf * sinf(atan2f2);
            if (CGamePad_On(GamePad, 64))
                sceVu0ScaleVector(vector, vector, 3.0f);
            sceVu0AddVector(eye, eye, vector);
            if (CGamePad_On(GamePad, 128) && !CGamePad_On(GamePad, 12))
                sceVu0AddVector(ref, ref, vector);
            Float projScaleX = MGGetProjection();
            if (CGamePad_On(GamePad, 8192))
                projScaleX += 1.0f;
            if (CGamePad_On(GamePad, 32768))
                projScaleX -= 1.0f;
            if (projScaleX < 100.0f)
                projScaleX = 100.0f;
            if (projScaleX > 2000.0f)
                projScaleX = 2000.0f;
            MGSetProjection(projScaleX);
            CFrame_construct(AddressOf(frame2, collisionFlags));
            int n = values.address;
            *Pointer<uint64_t>(n) = moveCameraSigns().signs;
            for (int i = 0; turn(i < 8); i++)
            {
                for (uint32_t n2 = 0; n2 < 3; n2++)
                {
                    Float f2 = asFloat(values[(uint64_t(i) & (1 << n2)) != 0]);
                    if (!n2)
                        n = (i << 4) + bytes.address;
                    *Pointer<uint32_t>(n + 176 + n2 * 4) = f2.bits;
                }
                *Pointer<uint32_t>(n + 188) = 0x3f800000;
            }
            CFrame_SetPosition(AddressOf(frame2, collisionFlags), ref);
            DrawBound(AddressOf(frame2, collisionFlags));
        }
    }

    // void EdDMoveCameraRef(float *eye, float *ref): EdDMoveCamera turned around: ref moved (sideways the other
    // way, y unturned), eye with it on 0x80 without 0xC; no projection change; the bound at eye, from 0x2A1F30.
    DC_FUNCTION(0x1708d0, "EdDMoveCameraRef__FPfPf", void, EdDMoveCameraRef, (Pointer<Float> eye, Pointer<Float> ref))
    {
        Frame<0x2f0> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<CFrame> frame2(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x2e8);
        if (world().edDebugOn)
        {
            sceVu0SubVector(delta, ref, eye);
            Float x = delta->x;
            Float z = delta->z;
            Float f = sqrtf(x * x + z * z);
            Float atan2f2 = atan2f(delta->x, delta->z);
            Float lXf = -CGamePad_GetLXf(GamePad);
            if (CGamePad_On(GamePad, 8))
                lXf = 0.02f * -f;
            if (CGamePad_On(GamePad, 4))
                lXf = 0.02f * f;
            Float rYf = CGamePad_GetRYf(GamePad);
            Float lYf = -CGamePad_GetLYf(GamePad);
            Float cosf2 = lXf * cosf(atan2f2);
            vector->x = cosf2 + lYf * sinf(atan2f2);
            vector->y = rYf;
            Float cosf3 = lYf * cosf(atan2f2);
            vector->z = cosf3 - lXf * sinf(atan2f2);
            sceVu0AddVector(ref, ref, vector);
            if (CGamePad_On(GamePad, 128) && !CGamePad_On(GamePad, 12))
                sceVu0AddVector(eye, eye, vector);
            CFrame_construct(AddressOf(frame2, collisionFlags));
            int n = values.address;
            *Pointer<uint64_t>(n) = moveCameraRefSigns().signs;
            for (int i = 0; turn(i < 8); i++)
            {
                for (uint32_t n2 = 0; n2 < 3; n2++)
                {
                    Float f2 = asFloat(values[(uint64_t(i) & (1 << n2)) != 0]);
                    if (!n2)
                        n = (i << 4) + bytes.address;
                    *Pointer<uint32_t>(n + 176 + n2 * 4) = f2.bits;
                }
                *Pointer<uint32_t>(n + 188) = 0x3f800000;
            }
            CFrame_SetPosition(AddressOf(frame2, collisionFlags), ref);
            DrawBound(AddressOf(frame2, collisionFlags));
        }
    }

    // CEditArea::Clear(): a leaf (no calls).
    DC_FUNCTION(0x16ffc0, "Clear__9CEditAreaFv", void, CEditArea_Clear, (Pointer<CEditArea> self))
    {
        int width = 0;
        for (;;)
        {
            if (width >= self->width)
            {
                self->gridChanged = 1;
                self->gridRemakeFrames = 4;
                return;
            }
            loopTurned();
            for (int height = 0; turn(height < self->height); height++)
            {
                self->cells[width * 16 + height].partsNo = -1;
                self->cells[width * 16 + height].alt = 0;
                self->cells[width * 16 + height].word08 = 0;
                self->cells[width * 16 + height].partsId = -1;
                self->cells[width * 16 + height].code = -1;
                self->cells[width * 16 + height].partsExtra = -1;
                self->cells[width * 16 + height].word18 = -1;
            }
            width++;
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
    DC_FUNCTION(0x1700e0, "SetMapInfo__9CEditAreaFii", void, CEditArea_SetMapInfo, (Pointer<CEditArea> self, int mapNo, int areaId))
    {
        self->mapNo = mapNo;
        self->areaId = areaId;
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
    DC_FUNCTION(0x170110, "SetGridFrame__9CEditAreaFP9CFrameVu1", void, CEditArea_SetGridFrame, (Pointer<CEditArea> self, Pointer<CFrameVu1> gridFrame))
    {
        self->gridFrame = gridFrame.as<CFrame>();
    }

    // CEditArea::GetGridFrame(): a leaf (no calls).
    DC_FUNCTION(0x170120, "GetGridFrame__9CEditAreaFv", int, CEditArea_GetGridFrame, (Pointer<CEditArea> self))
    {
        return self->gridFrame.address;
    }

    // CEditArea::SetOffset(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x170130, "SetOffset__9CEditAreaFfff", void, CEditArea_SetOffset, (Pointer<CEditArea> self, Float offsetX, Float offsetY, Float offsetZ))
    {
        self->offsetX = offsetX;
        self->offsetY = offsetY;
        self->offsetZ = offsetZ;
    }

    // CEditArea::GetOffset(float *): a leaf (no calls).
    DC_FUNCTION(0x170150, "GetOffset__9CEditAreaFPf", void, CEditArea_GetOffset, (Pointer<CEditArea> self, Pointer<FVector> vector))
    {
        vector->x = self->offsetX;
        vector->y = self->offsetY;
        vector->z = self->offsetZ;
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
    DC_FUNCTION(0x170190, "AddAlt__9CEditAreaFiii", void, CEditArea_AddAlt, (Pointer<CEditArea> self, int width, int height, int infoData))
    {
        CEditArea_SetAlt(self, width, height, infoData + CEditArea_GetAlt_i(self, width, height));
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
    DC_FUNCTION(0x170b70, "EdDMoveChara__FP10CCharacterP7CCamera", void, EdDMoveChara, (Pointer<CCharacter> character2, Pointer<CCamera> camera2))
    {
        Frame<0x330> frame;
        Pointer<EdDMoveCharaFrame> edDMoveCharaFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> pos(frame + 0x70);
        Pointer<FVector> ref(frame + 0x80);
        Pointer<FVector> xyz(frame + 0x90);
        Pointer<FVector> delta(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<CFrame> frame2(frame + 0xc0);
        if (character2)
        {
            character2->vtable->getPositionPtr(character2, out);
            character2->vtable->getRotationPtr(character2, xyz);
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            sceVu0SubVector(delta, ref, pos);
            Float atan2f2 = atan2f(delta->x, delta->z);
            Float f = 0.5f;
            Float lXf = -CGamePad_GetLXf(GamePad);
            Float y = -CGamePad_GetRYf(GamePad);
            Float lYf = -CGamePad_GetLYf(GamePad);
            if (CGamePad_On(GamePad, 8))
                xyz->y += -0.06f;
            if (CGamePad_On(GamePad, 4))
                xyz->y += 0.06f;
            Float y2 = xyz->y;
            if (y2 > 3.141592f)
                xyz->y = y2 - 6.283184f;
            Float y3 = xyz->y;
            if (y3 < -3.141592f)
                xyz->y = y3 + 6.283184f;
            Float cosf2 = lXf * cosf(atan2f2);
            vector->x = cosf2 + lYf * sinf(atan2f2);
            vector->y = y;
            Float cosf3 = lYf * cosf(atan2f2);
            vector->z = cosf3 - lXf * sinf(atan2f2);
            if (CGamePad_On(GamePad, 128))
                f = 1.0f;
            sceVu0ScaleVector(vector, vector, f);
            sceVu0AddVector(out, out, vector);
            character2->vtable->setPositionPtr(character2, out);
            character2->vtable->setRotationPtr(character2, xyz);
            if (CGamePad_Down(GamePad, 16))
            {
                sceVu0CopyVector(ref, out);
                ref->y += 0.7f * character2->shopTalkScale;
                CCamera_SetRef(camera2, ref);
            }
            Float ambientAddB = character2->ambientAddR;
            if (CGamePad_On(GamePad, 2))
                ambientAddB += 0.1f;
            if (CGamePad_On(GamePad, 1))
                ambientAddB -= 0.1f;
            if (ambientAddB != character2->ambientAddR)
            {
                character2->ambientAddR = ambientAddB;
                character2->ambientAddG = ambientAddB;
                character2->ambientAddB = ambientAddB;
            }
            CFrame_construct(AddressOf(frame2, collisionFlags));
            copyBytes(AddressOf(edDMoveCharaFrame, xzRange[0]), 0x2a1f38, 16);
            for (int corner = 0; turn(corner < 8); corner++)
            {
                edDMoveCharaFrame->corners[corner].x = edDMoveCharaFrame->xzRange[corner & 1];
                edDMoveCharaFrame->corners[corner].y = edDMoveCharaFrame->yRange[(corner & 2) != 0];
                edDMoveCharaFrame->corners[corner].z = edDMoveCharaFrame->xzRange[(corner & 4) != 0];
                edDMoveCharaFrame->corners[corner].w = 1.0f;
            }
            CFrame_SetPosition(AddressOf(frame2, collisionFlags), out);
            CFrame_SetRotation(AddressOf(frame2, collisionFlags), xyz->x, xyz->y, xyz->z);
            DrawBound(AddressOf(frame2, collisionFlags));
        }
    }

    // DrawBound(CFrame *): it calls CFrame::GetLWMatrix, ApplyMatrixN, MGRotTransPers, DrawLine.
    DC_FUNCTION(0x170fa0, "DrawBound__FP6CFrame", void, DrawBound, (Pointer<CFrame> frame2))
    {
        Frame<0x1c0> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<int> intVector(frame + 0x80);
        Pointer<int> intVector2(frame + 0x90);
        Pointer<int> intVector3(frame + 0xa0);
        Pointer<int> intVector4(frame + 0xb0);
        Pointer<int> intVector5(frame + 0xc0);
        Pointer<int> intVector6(frame + 0xd0);
        Pointer<int> intVector7(frame + 0xe0);
        Pointer<int> intVector8(frame + 0xf0);
        Pointer<FMatrix> matrix(frame + 0x100);
        Pointer<FMatrix> lWMatrix(frame + 0x180);
        if (!frame2)
            return;
        CFrame_GetLWMatrix(frame2, lWMatrix);
        int mGRotTransPers = 1;
        ApplyMatrixN(matrix, lWMatrix, AddressOf(frame2, boxCorners[0]), 8);
        for (int i = 0; turn(i < 8); i++)
        {
            int n = (i << 4) + bytes.address;
            mGRotTransPers = mGRotTransPers & MGRotTransPers(n + 128, n + 256, 0);
        }
        if (!mGRotTransPers)
            return;
        DrawLine(intVector, intVector2, 128, 64, 64, 80);
        DrawLine(intVector2, intVector6, 128, 64, 64, 80);
        DrawLine(intVector6, intVector5, 128, 64, 64, 80);
        DrawLine(intVector5, intVector, 128, 64, 64, 80);
        DrawLine(intVector3, intVector4, 128, 64, 64, 80);
        DrawLine(intVector4, intVector8, 128, 64, 64, 80);
        DrawLine(intVector8, intVector7, 128, 64, 64, 80);
        DrawLine(intVector7, intVector3, 128, 64, 64, 80);
        DrawLine(intVector, intVector3, 128, 64, 64, 80);
        DrawLine(intVector5, intVector7, 128, 64, 64, 80);
        DrawLine(intVector6, intVector8, 128, 64, 64, 80);
        DrawLine(intVector2, intVector4, 128, 64, 64, 80);
    }

    // EdSetBgmVol(float): it calls EdCheckTime, SndGetDefaultBgmVol, fptosi, SndBgmCheck, SndSetBgmVol, SndBgmStop,
    // fptodp, _dpfgt and others.
    DC_FUNCTION(0x171480, "EdSetBgmVol__Ff", void, EdSetBgmVol, (Float now))
    {
        Float f = 1.0f;
        if (EdCheckTime(now, 4.0f, 11.0f))
            f = 0.0f;
        if (now >= 3.0f && now < 4.0f)
            f = 4.0f - now;
        int vol = fptosi(f * Float(SndGetDefaultBgmVol()));
        if (vol < 2)
            f = 0.0f;
        if (SndBgmCheck() == 1)
        {
            if (vol > 0)
            {
                SndSetBgmVol(vol);
                return;
            }
            SndBgmStop();
            return;
        }
        if (!game_dpfgt(fptodp(f), 0))
            return;
        SndBgmPlay(0);
        SndSetBgmVol(vol);
    }

    // EdAmbientPlay(float): it calls EdGetTime, SndAmbientPlay.
    DC_FUNCTION(0x1715d0, "EdAmbientPlay__Ff", void, EdAmbientPlay, (Float now))
    {
        int no = EdGetTime(now) + 1;
        if (no >= 4)
            no = 0;
        SndAmbientPlay(no);
    }

    // EdSetAmbientVol(float): it calls SndAmbientSetVolf.
    DC_FUNCTION(0x171610, "EdSetAmbientVol__Ff", void, EdSetAmbientVol, (Float scale))
    {
        SndAmbientSetVolf(scale);
    }

    // CEditArea::CEditArea(): it calls CEditArea::Initialize.
    DC_FUNCTION(0x170220, "__ct__9CEditAreaFv", Pointer<CEditArea>, CEditArea_construct, (Pointer<CEditArea> self))
    {
        CEditArea_Initialize(self);
        return self;
    }

    // DrawLine(int *, int *, unsigned char, unsigned char, unsigned char, unsigned char): it calls GetVif1Packet,
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x171210, "DrawLine__FPiPiUcUcUcUc", void, DrawLine, (Pointer<IntVector> intVector, Pointer<IntVector> intVector2, int a2, int a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x88);
        Pointer<Float> values(frame + 0x90);
        values[3] = 1.0f;
        int vif1Packet = GetVif1Packet();
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        copyBytes(values, mgZBuffer, 8);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 78, *values.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 0, 321);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(values[3].bits) << 32) | ((uint64_t(a5 & 255) << 24) | ((uint64_t(a4 & 255) << 16) | (uint64_t(a2 & 255) | (uint64_t(a3 & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector->z) << 32) | (uint64_t(intVector->x) | (uint64_t(intVector->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector2->z) << 32) | (uint64_t(intVector2->x) | (uint64_t(intVector2->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x171210);
}
